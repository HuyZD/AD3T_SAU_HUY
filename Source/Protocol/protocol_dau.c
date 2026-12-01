/*
 * AD3T DAU protocol master-side receive functions.
 *
 * IMPORTANT:
 * - CRC is intentionally reused from Protocol/protocol.c via Generate_CRC().
 * - This file does not update Shared Memory.
 * - The DAU MAIN response field decoder is kept separate until the
 *   Table 47 1120-byte total is reconciled with its listed field sizes.
 */


#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <pthread.h>
#include <limits.h>
#include <math.h>

#include "repeater.h"
#include "uart.h"
#include "protocol_private_sau.h"
#include "protocol.h"
#include "protocol_dau.h"

#define DAU_READ_INTERVAL_MS    2000U

/* Bounded FIFO for DAU MAIN Control WRITE requests. */
#define DAU_WRITE_QUEUE_SIZE   32U

/* Protocol addressing and packet layout. */
#define DAU_TYPE                    0x11U
#define SAU_TYPE                    0x12U
#define SAU_PRIMARY                 0x00U
#define ID_UNUSED                   0xFFU

#define DAU_PACKET_HEADER_SIZE      11U
#define DAU_PACKET_CRC_SIZE         2U


static struct timespec dau_last_read_time;
static int dau_first_read = 1;

/* Static allocation: queue memory is bounded and never malloc'ed. */
static DAU_WRITE_QUEUE_ITEM dau_write_queue[DAU_WRITE_QUEUE_SIZE];
static size_t dau_write_queue_head;
static size_t dau_write_queue_tail;
static size_t dau_write_queue_count;
static size_t dau_write_queue_max_count;
static uint32_t dau_write_queue_overflow_count;
static pthread_mutex_t dau_write_queue_mutex = PTHREAD_MUTEX_INITIALIZER;



/* Local aliases retained to keep the existing transaction code readable. */
#define DAU_SAU_TYPE         SAU_TYPE
#define DAU_SAU_PRIMARY      SAU_PRIMARY
#define UNUSED               ID_UNUSED
#define DAU_HEADER_SIZE      DAU_PACKET_HEADER_SIZE
#define CRC_SIZE             DAU_PACKET_CRC_SIZE
#define DAU_MAX_RX_BODY      AD3T_PROTOCOL_MAX_BODY
#define DAU_TX_OVERHEAD      17U

/* Private functions: intentionally not exported through protocol_dau.h. */
static int DAU_CheckPeriodicRead(void);
static void DAU_UpdatePeriodicReadTime(void);
static int DAU_CheckWriteQueue(void);
static void DAU_ProcessWriteQueue(void);
static void DAU_ProcessReadTransaction(uint8_t dau_index);
static void *protocol_DAU(void *arg);
static int ad3t_dau_read_main(uint8_t dau_index, uint8_t *body, size_t body_capacity, size_t *body_len);
static int ad3t_dau_read_topology(uint8_t dau_index, uint8_t *body_out, size_t body_capacity, size_t *body_len_out);
static int ad3t_dau_read_device_id(uint8_t dau_index, uint8_t *body_out, size_t body_capacity, size_t *body_len_out);
static int ad3t_dau_read_table(uint8_t dau_index, uint8_t band, uint8_t table_type, uint8_t *body_out, size_t body_capacity, size_t *body_len_out);
static int ad3t_dau_read_adc_value(uint8_t dau_index, uint8_t band, uint8_t *body_out, size_t body_capacity, size_t *body_len_out);
static int ad3t_dau_read_ags_status(uint8_t dau_index, uint8_t band, uint8_t *body_out, size_t body_capacity, size_t *body_len_out);
/* ========================================================================
 * 1. MAIN CONTROL BODY ENCODER
 * ======================================================================== */
/* -------------------------------------------------------------------------
 * MAIN Control field encoder
 * Offsets below are offsets from Body[0], not from the complete frame.
 * ------------------------------------------------------------------------- */
int DAU_MainControl_Set(uint8_t *body,
                        DAU_MAIN_FIELD field,
                        const void *values)
{
    size_t i;
    int rc;

    if (body == NULL || values == NULL)
        return -EINVAL;

    switch (field)
    {
        /* =====================================================
         * MASK 1 - Body[0]
         * ===================================================== */

        case DAU_FIELD_BOOT_INITIALIZATION:
        {
            const uint8_t *value = (const uint8_t *)values;

            rc = write_u8(&body[12], *value, 0, 1);
            if (rc != 0)
                return rc;

            set_control_mask(body, 0, 0x80);
            return 0;
        }

        /* =====================================================
         * MASK 2 - Body[1]
         * ===================================================== */

        case DAU_FIELD_DL_ALC_LEVEL:
        {
            const double *value = (const double *)values;

            for (i = 0; i < 4; i++)
            {
                if (!isfinite(value[i]) ||
                    value[i] < 0.0 || value[i] > 30.0)
                    return -ERANGE;
            }

            for (i = 0; i < 4; i++)
            {
                rc = write_s16_x100(&body[33 + i * 2],
                                    value[i], 0, 30);
                if (rc != 0)
                    return rc;
            }

            set_control_mask(body, 1, 0x80);
            return 0;
        }

        case DAU_FIELD_DL_ALC_OFFSET:
        {
            const double *value = (const double *)values;

            for (i = 0; i < 4; i++)
            {
                if (!isfinite(value[i]) ||
                    value[i] < 0.0 || value[i] > 30.0)
                    return -ERANGE;
            }

            for (i = 0; i < 4; i++)
            {
                rc = write_s16_x100(&body[41 + i * 2],
                                    value[i], 0, 30);
                if (rc != 0)
                    return rc;
            }

            set_control_mask(body, 1, 0x40);
            return 0;
        }

        case DAU_FIELD_DL_ALC_ON_OFF:
        {
            const uint8_t *value = (const uint8_t *)values;

            for (i = 0; i < 4; i++)
            {
                if (value[i] > 1)
                    return -ERANGE;
            }

            memcpy(&body[49], value, 4);

            set_control_mask(body, 1, 0x20);
            return 0;
        }

        case DAU_FIELD_UL_AGC_ON_OFF:
        {
            const uint8_t *value = (const uint8_t *)values;

            for (i = 0; i < 4; i++)
            {
                if (value[i] > 1)
                    return -ERANGE;
            }

            memcpy(&body[53], value, 4);

            /*
             * Protocol Mask 2, bit 0x10:
             * UL AGC On/Off 700M.
             *
             * Protocol document does not clearly confirm
             * whether this bit controls all four array items.
             */
            set_control_mask(body, 1, 0x10);
            return 0;
        }

        case DAU_FIELD_UL_AGC_OFFSET:
        {
            const double *value = (const double *)values;

            for (i = 0; i < 4; i++)
            {
                if (!isfinite(value[i]) ||
                    value[i] < 0.0 || value[i] > 30.0)
                    return -ERANGE;
            }

            for (i = 0; i < 4; i++)
            {
                rc = write_s16_x100(&body[57 + i * 2],
                                    value[i], 0, 30);
                if (rc != 0)
                    return rc;
            }

            set_control_mask(body, 1, 0x08);
            return 0;
        }

        case DAU_FIELD_DL_INPUT_LOW_LEVEL:
        {
            const int16_t *value = (const int16_t *)values;

            for (i = 0; i < 4; i++)
            {
                uint16_t raw = (uint16_t)value[i];

                body[127 + i * 2] =
                    (uint8_t)(raw >> 8);

                body[128 + i * 2] =
                    (uint8_t)(raw & 0xFF);
            }

            set_control_mask(body, 1, 0x04);
            return 0;
        }

        /* =====================================================
         * MASK 3 - Body[2]
         * DL / UL AMP ON/OFF
         * ===================================================== */

        case DAU_FIELD_DL_AMP_ON_OFF_700M:
        case DAU_FIELD_DL_AMP_ON_OFF_800M:
        case DAU_FIELD_DL_AMP_ON_OFF_1900M:
        case DAU_FIELD_DL_AMP_ON_OFF_2100M:
        case DAU_FIELD_UL_AMP_ON_OFF_700M:
        case DAU_FIELD_UL_AMP_ON_OFF_800M:
        case DAU_FIELD_UL_AMP_ON_OFF_1900M:
        case DAU_FIELD_UL_AMP_ON_OFF_2100M:
        {
            const uint8_t *value = (const uint8_t *)values;
            uint16_t offset;
            uint8_t mask;

            if (*value > 1)
                return -ERANGE;

            switch (field)
            {
                case DAU_FIELD_DL_AMP_ON_OFF_700M:
                    offset = 65;
                    mask = 0x80;
                    break;

                case DAU_FIELD_DL_AMP_ON_OFF_800M:
                    offset = 66;
                    mask = 0x40;
                    break;

                case DAU_FIELD_DL_AMP_ON_OFF_1900M:
                    offset = 67;
                    mask = 0x20;
                    break;

                case DAU_FIELD_DL_AMP_ON_OFF_2100M:
                    offset = 68;
                    mask = 0x10;
                    break;

                case DAU_FIELD_UL_AMP_ON_OFF_700M:
                    offset = 69;
                    mask = 0x08;
                    break;

                case DAU_FIELD_UL_AMP_ON_OFF_800M:
                    offset = 70;
                    mask = 0x04;
                    break;

                case DAU_FIELD_UL_AMP_ON_OFF_1900M:
                    offset = 71;
                    mask = 0x02;
                    break;

                default:
                    offset = 72;
                    mask = 0x01;
                    break;
            }

            body[offset] = *value;

            set_control_mask(body, 2, mask);
            return 0;
        }

        /* =====================================================
         * MASK 4 - Body[3]
         * DL ATT / UL ATT
         * ===================================================== */

        case DAU_FIELD_DL_ATT_700M:
        case DAU_FIELD_DL_ATT_800M:
        case DAU_FIELD_DL_ATT_1900M:
        case DAU_FIELD_DL_ATT_2100M:
        case DAU_FIELD_UL_ATT_700M_B12:
        case DAU_FIELD_UL_ATT_700M_B13:
        case DAU_FIELD_UL_ATT_800M:
        case DAU_FIELD_UL_ATT_1900M:
        {
            const double *value = (const double *)values;
            uint16_t offset;
            uint8_t mask;

            switch (field)
            {
                case DAU_FIELD_DL_ATT_700M:
                    offset = 73;
                    mask = 0x80;
                    break;

                case DAU_FIELD_DL_ATT_800M:
                    offset = 75;
                    mask = 0x40;
                    break;

                case DAU_FIELD_DL_ATT_1900M:
                    offset = 77;
                    mask = 0x20;
                    break;

                case DAU_FIELD_DL_ATT_2100M:
                    offset = 79;
                    mask = 0x10;
                    break;

                case DAU_FIELD_UL_ATT_700M_B12:
                    offset = 81;
                    mask = 0x08;
                    break;

                case DAU_FIELD_UL_ATT_700M_B13:
                    offset = 83;
                    mask = 0x04;
                    break;

                case DAU_FIELD_UL_ATT_800M:
                    offset = 85;
                    mask = 0x02;
                    break;

                default:
                    offset = 87;
                    mask = 0x01;
                    break;
            }

            rc = write_s16_x100(&body[offset],
                                *value, -327.68, 327.67);
            if (rc != 0)
                return rc;

            set_control_mask(body, 3, mask);
            return 0;
        }

        /* =====================================================
         * MASK 5 - Body[4]
         * UL ATT 2100M
         * ===================================================== */

        case DAU_FIELD_UL_ATT_2100M:
        {
            const double *value = (const double *)values;

            rc = write_s16_x100(&body[89],
                                *value, -327.68, 327.67);
            if (rc != 0)
                return rc;

            set_control_mask(body, 4, 0x80);
            return 0;
        }

        /* =====================================================
         * MASK 6 - Body[5]
         * DL ATT OFFSET / UL ATT OFFSET
         * ===================================================== */

        case DAU_FIELD_DL_ATT_OFFSET_700M:
        case DAU_FIELD_DL_ATT_OFFSET_800M:
        case DAU_FIELD_DL_ATT_OFFSET_1900M:
        case DAU_FIELD_DL_ATT_OFFSET_2100M:
        case DAU_FIELD_UL_ATT_OFFSET_700M_B12:
        case DAU_FIELD_UL_ATT_OFFSET_700M_B13:
        case DAU_FIELD_UL_ATT_OFFSET_800M:
        case DAU_FIELD_UL_ATT_OFFSET_1900M:
        {
            const double *value = (const double *)values;
            uint16_t offset;
            uint8_t mask;

            switch (field)
            {
                case DAU_FIELD_DL_ATT_OFFSET_700M:
                    offset = 91;
                    mask = 0x80;
                    break;

                case DAU_FIELD_DL_ATT_OFFSET_800M:
                    offset = 93;
                    mask = 0x40;
                    break;

                case DAU_FIELD_DL_ATT_OFFSET_1900M:
                    offset = 95;
                    mask = 0x20;
                    break;

                case DAU_FIELD_DL_ATT_OFFSET_2100M:
                    offset = 97;
                    mask = 0x10;
                    break;

                case DAU_FIELD_UL_ATT_OFFSET_700M_B12:
                    offset = 99;
                    mask = 0x08;
                    break;

                case DAU_FIELD_UL_ATT_OFFSET_700M_B13:
                    offset = 101;
                    mask = 0x04;
                    break;

                case DAU_FIELD_UL_ATT_OFFSET_800M:
                    offset = 103;
                    mask = 0x02;
                    break;

                default:
                    offset = 105;
                    mask = 0x01;
                    break;
            }

            rc = write_s16_x100(&body[offset],
                                *value, -327.68, 327.67);
            if (rc != 0)
                return rc;

            set_control_mask(body, 5, mask);
            return 0;
        }

        /* =====================================================
         * MASK 7 - Body[6]
         * UL ATT OFFSET 2100M
         * ===================================================== */

        case DAU_FIELD_UL_ATT_OFFSET_2100M:
        {
            const double *value = (const double *)values;

            rc = write_s16_x100(&body[107],
                                *value, -327.68, 327.67);
            if (rc != 0)
                return rc;

            set_control_mask(body, 6, 0x80);
            return 0;
        }

        /* =====================================================
         * MASK 8 - Body[7]
         * AGS / Temperature / Band Use
         * ===================================================== */

        case DAU_FIELD_DL_AGS_LOW_ATT:
        case DAU_FIELD_DL_AGS_HIGH_ATT:
        case DAU_FIELD_TEMP_HIGH:
        case DAU_FIELD_TEMP_OFFSET:
        {
            const double *value = (const double *)values;
            uint16_t offset;
            uint8_t mask;
            double min_value;
            double max_value;

            switch (field)
            {
                case DAU_FIELD_DL_AGS_LOW_ATT:
                    offset = 109;
                    mask = 0x80;
                    min_value = -327.68;
                    max_value = 327.67;
                    break;

                case DAU_FIELD_DL_AGS_HIGH_ATT:
                    offset = 111;
                    mask = 0x40;
                    min_value = -327.68;
                    max_value = 327.67;
                    break;

                case DAU_FIELD_TEMP_HIGH:
                    offset = 113;
                    mask = 0x20;
                    min_value = -10;
                    max_value = 80;
                    break;

                default:
                    offset = 115;
                    mask = 0x10;
                    min_value = 0;
                    max_value = 20;
                    break;
            }

            rc = write_s16_x100(&body[offset],
                                *value, min_value, max_value);
            if (rc != 0)
                return rc;

            set_control_mask(body, 7, mask);
            return 0;
        }

        case DAU_FIELD_BAND_USE_700M:
        case DAU_FIELD_BAND_USE_800M:
        case DAU_FIELD_BAND_USE_1900M:
        case DAU_FIELD_BAND_USE_2100M:
        {
            const uint8_t *value = (const uint8_t *)values;
            uint16_t offset;
            uint8_t mask;

            if (*value > 1)
                return -ERANGE;

            switch (field)
            {
                case DAU_FIELD_BAND_USE_700M:
                    offset = 117;
                    mask = 0x08;
                    break;

                case DAU_FIELD_BAND_USE_800M:
                    offset = 118;
                    mask = 0x04;
                    break;

                case DAU_FIELD_BAND_USE_1900M:
                    offset = 119;
                    mask = 0x02;
                    break;

                default:
                    offset = 120;
                    mask = 0x01;
                    break;
            }

            body[offset] = *value;

            set_control_mask(body, 7, mask);
            return 0;
        }

        /* =====================================================
         * MASK 9 - Body[8]
         * Alarm / IR / LED
         * ===================================================== */

        case DAU_FIELD_ALARM_DURATION:
        {
            const uint16_t *value = (const uint16_t *)values;

            rc = write_u16(&body[121], *value, 0, 65535);
            if (rc != 0)
                return rc;

            set_control_mask(body, 8, 0x80);
            return 0;
        }

        case DAU_FIELD_IR_PWM:
        {
            const uint16_t *value = (const uint16_t *)values;

            rc = write_u16(&body[123], *value, 0, 3);
            if (rc != 0)
                return rc;

            set_control_mask(body, 8, 0x40);
            return 0;
        }

        case DAU_FIELD_IR_SEL:
        {
            const uint8_t *value = (const uint8_t *)values;

            rc = write_u8(&body[125], *value, 0, 1);
            if (rc != 0)
                return rc;

            set_control_mask(body, 8, 0x20);
            return 0;
        }

        case DAU_FIELD_LED_TEST:
        {
            const uint8_t *value = (const uint8_t *)values;

            rc = write_u8(&body[126], *value, 0, 3);
            if (rc != 0)
                return rc;

            set_control_mask(body, 8, 0x10);
            return 0;
        }

        default:
            return -EINVAL;
    }
}

int DAU_MainControl_SetSerialNumber(uint8_t *body,
                                    const char *serial_number)
{
    size_t len;

    if (body == NULL || serial_number == NULL)
        return -EINVAL;

    len = strlen(serial_number);
    if (len > DAU_MAIN_CTRL_SERIAL_SIZE)
        return -ERANGE;

    memset(&body[13], 0, DAU_MAIN_CTRL_SERIAL_SIZE);
    memcpy(&body[13], serial_number, len);
    body[0] |= 0x40U; /* Mask 1: Serial Number */
    return 0;
}

/* ========================================================================
 * 2. MAIN CONTROL FRAME / UART TRANSACTION
 * ======================================================================== */
/* -------------------------------------------------------------------------
 * Frame construction and synchronous exchange
 * Frame: SYNC(4) + IDs(8) + Command(1) + Length(2) + Body + CRC(2).
 * getPacket() returns packet without the 4-byte SYNC and validates CRC.
 * ------------------------------------------------------------------------- */
static int build_request_frame(uint8_t dau_index,
                               const uint8_t *body,
                               uint8_t *frame,
                               size_t capacity)
{
    size_t pos = 0;
    const uint16_t body_len = DAU_MAIN_CTRL_BODY_SIZE;
    const size_t required = DAU_TX_OVERHEAD + DAU_MAIN_CTRL_BODY_SIZE;
    uint16_t crc;

    if (dau_index >= MAX_DAU || body == NULL || frame == NULL)
        return -EINVAL;

    if (capacity < required)
        return -ENOSPC;

    frame[pos++] = SYNC;
    frame[pos++] = SYNC;
    frame[pos++] = SYNC;
    frame[pos++] = SYNC;

    /* Source ID: SAU Primary = 12 00 FF FF */
    frame[pos++] = DAU_SAU_TYPE;
    frame[pos++] = DAU_SAU_PRIMARY;
    frame[pos++] = UNUSED;
    frame[pos++] = UNUSED;

    /* Destination ID: DAU[dau_index] = 11 index FF FF */
    frame[pos++] = DAU_TYPE;
    frame[pos++] = dau_index;
    frame[pos++] = UNUSED;
    frame[pos++] = UNUSED;

    frame[pos++] = DAU_MAIN_CTRL_REQUEST_CMD;
    frame[pos++] = (uint8_t)(body_len >> 8);
    frame[pos++] = (uint8_t)(body_len & 0xFFU);

    memcpy(&frame[pos], body, body_len);
    pos += body_len;

    /* Match CRC coverage and byte order used by existing protocol_dau.c. */
    crc = (uint16_t)Generate_CRC((char *)&frame[4], (int)(pos - 4U));
    frame[pos++] = (uint8_t)(crc >> 8);
    frame[pos++] = (uint8_t)(crc & 0xFFU);

    return (int)pos;
}

static int DAU_MainControl_Send(uint8_t dau_index, const uint8_t *body)
{
    UART_TYPE uart_index;
    uint8_t tx_frame[DAU_TX_OVERHEAD + DAU_MAIN_CTRL_BODY_SIZE];
    uint8_t rx_packet[DAU_HEADER_SIZE + DAU_MAX_RX_BODY + CRC_SIZE];
    frame_info rx_info;
    char command = 0;
    char err_msg[] = "getPacket error: %s\n";
    uint16_t rx_body_len;
    int tx_len;
    int rx_len;

    if (body == NULL || dau_index >= MAX_DAU)
        return -EINVAL;

    /* Project UART mapping: DAU1, DAU2, DAU3 are consecutive enum values. */
    uart_index = (UART_TYPE)(UART_DAU_1 + dau_index);

    tx_len = build_request_frame(dau_index, body, tx_frame, sizeof(tx_frame));
    if (tx_len < 0)
        return tx_len;

    if (uartWrites(uart_index, tx_frame, tx_len) != 0)
        return -EIO;

    memset(&rx_info, 0, sizeof(rx_info));
    memset(rx_packet, 0, sizeof(rx_packet));

    rx_len = getPacket(uart_index, &command, (char *)rx_packet,
                       err_msg, &rx_info);
    if (rx_len <= 0)
        return -EIO;

    if (rx_len < (int)(DAU_HEADER_SIZE + CRC_SIZE))
        return -EMSGSIZE;

    if ((uint8_t)command != DAU_MAIN_CTRL_RESPONSE_CMD)
        return -ENOMSG;

    /* Response Source ID: DAU -> SAU */
    if ((uint8_t)rx_info.srcID_type != DAU_TYPE ||
        (uint8_t)rx_info.srcID_branch != dau_index ||
        (uint8_t)rx_info.srcID_port != UNUSED ||
        (uint8_t)rx_info.srcID_id != UNUSED)
        return -EHOSTUNREACH;

    /* Response Destination ID: SAU Primary */
    if ((uint8_t)rx_info.destID_type != DAU_SAU_TYPE ||
        (uint8_t)rx_info.destID_branch != DAU_SAU_PRIMARY ||
        (uint8_t)rx_info.destID_port != UNUSED ||
        (uint8_t)rx_info.destID_id != UNUSED)
        return -EHOSTUNREACH;

    rx_body_len = ((uint16_t)(uint8_t)rx_packet[9] << 8) |
                  (uint16_t)(uint8_t)rx_packet[10];

    if (rx_body_len > DAU_MAX_RX_BODY)
        return -EMSGSIZE;

    if ((size_t)rx_len != DAU_HEADER_SIZE +
                          (size_t)rx_body_len + CRC_SIZE)
        return -EMSGSIZE;

    /* Response Body status is not interpreted until its response table is
     * confirmed from the Protocol document. getPacket() has checked CRC.
     */
    return 0;
}


/* ========================================================================
 * 3. PERIODIC READ TIMER AND WRITE QUEUE
 * ======================================================================== */
static int DAU_CheckPeriodicRead(void)
{
    struct timespec current_time;
    time_t sec_diff;
    long nsec_diff;
    unsigned long elapsed_ms;

    if (clock_gettime(CLOCK_MONOTONIC, &current_time) != 0)
        return 0;

    if (dau_first_read)
        return 1;

    sec_diff = current_time.tv_sec - dau_last_read_time.tv_sec;
    nsec_diff = current_time.tv_nsec - dau_last_read_time.tv_nsec;

    if (nsec_diff < 0)
    {
        sec_diff--;
        nsec_diff += 1000000000L;
    }

    elapsed_ms = (unsigned long)sec_diff * 1000UL +
                 (unsigned long)nsec_diff / 1000000UL;

    return (elapsed_ms >= DAU_READ_INTERVAL_MS);
}

static void DAU_UpdatePeriodicReadTime(void)
{
    if (clock_gettime(CLOCK_MONOTONIC, &dau_last_read_time) == 0)
        dau_first_read = 0;
}

/*
 * Enqueue one complete MAIN Control Body.
 * The caller may release/reuse its Body after this function returns.
 * Returns 0 on success, -EINVAL for invalid arguments, or -ENOSPC
 * when all 32 queue slots are occupied.
 */
int DAU_EnqueueWrite(const DAU_WRITE_QUEUE_ITEM *request)
{
    int rc;

    if (request == NULL)
        return -EINVAL;

    if (request->dau_index >= MAX_DAU)
        return -EINVAL;

    rc = pthread_mutex_lock(&dau_write_queue_mutex);
    if (rc != 0)
        return -rc;

    if (dau_write_queue_count >= DAU_WRITE_QUEUE_SIZE)
    {
        if (dau_write_queue_overflow_count < UINT32_MAX)
            dau_write_queue_overflow_count++;

        pthread_mutex_unlock(&dau_write_queue_mutex);
        return -ENOSPC;
    }

    /* Copy toàn bộ request có kích thước cố định */
    dau_write_queue[dau_write_queue_tail] = *request;

    dau_write_queue_tail =
        (dau_write_queue_tail + 1U) % DAU_WRITE_QUEUE_SIZE;

    dau_write_queue_count++;

    if (dau_write_queue_count > dau_write_queue_max_count)
        dau_write_queue_max_count = dau_write_queue_count;

    pthread_mutex_unlock(&dau_write_queue_mutex);

    return 0;
}

static int DAU_CheckWriteQueue(void)
{
    int has_items;

    if (pthread_mutex_lock(&dau_write_queue_mutex) != 0)
        return 0;

    has_items = (dau_write_queue_count > 0U) ? 1 : 0;
    (void)pthread_mutex_unlock(&dau_write_queue_mutex);

    return has_items;
}

/*
 * Pop and process exactly one request. The queue mutex is released before
 * UART I/O, so producers are never blocked while the response is pending.
 */
static void DAU_ProcessWriteQueue(void)
{
    DAU_WRITE_QUEUE_ITEM request;
    int rc;

    rc = pthread_mutex_lock(&dau_write_queue_mutex);
    if (rc != 0)
    {
        printf("DAU WRITE Queue: mutex lock failed (%d)\n", rc);
        return;
    }

    if (dau_write_queue_count == 0U)
    {
        (void)pthread_mutex_unlock(&dau_write_queue_mutex);
        return;
    }

    memcpy(&request, &dau_write_queue[dau_write_queue_head],
           sizeof(request));

    dau_write_queue_head++;
    if (dau_write_queue_head >= DAU_WRITE_QUEUE_SIZE)
        dau_write_queue_head = 0U;

    dau_write_queue_count--;

    rc = pthread_mutex_unlock(&dau_write_queue_mutex);
    if (rc != 0)
    {
        printf("DAU WRITE Queue: mutex unlock failed (%d)\n", rc);
        return;
    }

    /* Only the protocol thread calls DAU_MainControl_Send(). */
    rc = DAU_MainControl_Send(request.dau_index, request.body);
    if (rc != 0)
    {
        printf("DAU%u MAIN Control WRITE failed: %d\n",
               (unsigned int)(request.dau_index + 1U), rc);
    }
    else
    {
        printf("DAU%u MAIN Control WRITE completed\n",
               (unsigned int)(request.dau_index + 1U));
    }
}

/*
 * Process READ transaction for one DAU.
 *
 * Only execute:
 *   1. TOPOLOGY READ
 *   2. MAIN READ
 *
 * No other DAU commands are called here.
 */
/* ========================================================================
 * 4. DAU READ TRANSACTION DISPATCH
 * ======================================================================== */
static void DAU_ProcessReadTransaction(uint8_t dau_index)
{
    uint8_t topology_body[AD3T_PROTOCOL_MAX_BODY];
    uint8_t main_body[AD3T_PROTOCOL_MAX_BODY];

    size_t topology_len = 0U;
    size_t main_len = 0U;

    int topology_rc;
    int main_rc;

    if (dau_index >= MAX_DAU)
        return;

    memset(topology_body, 0, sizeof(topology_body));
    memset(main_body, 0, sizeof(main_body));

    // printf("\n========== DAU%u READ START ==========\n",
    //        dau_index);

    /*
     * 1. Read TOPOLOGY
     */
    topology_rc = ad3t_dau_read_topology(
        dau_index,
        topology_body,
        sizeof(topology_body),
        &topology_len);

    if (topology_rc == 0)
    {
        printf("[DAU%u] TOPOLOGY READ SUCCESS: %zu bytes\n",
               dau_index, topology_len);
    }
    else
    {
        // printf("[DAU%u] TOPOLOGY READ FAILED: %d\n",
        //        dau_index, topology_rc);
    }

    /*
     * 2. Read MAIN
     */
    main_rc = ad3t_dau_read_main(
        dau_index,
        main_body,
        sizeof(main_body),
        &main_len);

    if (main_rc == 0)
    {
        printf("[DAU%u] MAIN READ SUCCESS: %zu bytes\n",
               dau_index, main_len);
    }
    else
    {
        // printf("[DAU%u] MAIN READ FAILED: %d\n",
        //        dau_index, main_rc);
    }

    // printf("========== DAU%u READ END ==========\n",
    //        dau_index);
}

/*
 * Build MAIN READ request:
 * SAU Primary -> DAU[dau_index]
 */
/* ========================================================================
 * 5. MAIN READ
 * ======================================================================== */
static int ad3t_dau_build_main_read_request(uint8_t dau_index,
                                     uint8_t *frame,
                                     size_t frame_capacity)
{
    unsigned short len = 0;
    unsigned short data_len;
    unsigned short crc;

    if (dau_index >= MAX_DAU || frame == NULL)
        return -EINVAL;

    /* Total frame size:
     * SYNC(4) + Source ID(4) + Destination ID(4)
     * + CMD(1) + Length(2) + Body(1) + CRC(2)
     * = 18 bytes
     */
    if (frame_capacity < 18U)
        return -ENOSPC;

    /* 1. SYNC */
    frame[len++] = 0x16;
    frame[len++] = 0x16;
    frame[len++] = 0x16;
    frame[len++] = 0x16;

    /* 2. Source ID: SAU Primary */
    frame[len++] = 0x12;
    frame[len++] = 0x00;
    frame[len++] = 0xFF;
    frame[len++] = 0xFF;

    /* 3. Destination ID: DAU[dau_index] */
    frame[len++] = 0x11;
    frame[len++] = dau_index;
    frame[len++] = 0xFF;
    frame[len++] = 0xFF;

    /* 4. Command: MAIN Status Request */
    frame[len++] = AD3T_DAU_MAIN_READ_REQ;

    /* 5. Body Length = 1 */
    data_len = swap2(1);
    memcpy(&frame[len], &data_len, 2);
    len += 2;

    /* 6. Body */
    frame[len++] = 0x00;

    /* 7. CRC */
    crc = Generate_CRC((char *)&frame[4], len - 4);
    crc = swap2(crc);

    memcpy(&frame[len], &crc, 2);
    len += 2;

    return len;
}

/*
 * Read MAIN Status from one DAU.
 *
 * body_out: receives 240-byte MAIN response Body.
 * Return 0 on success, negative errno on error.
 */
static int ad3t_dau_read_main(uint8_t dau_index,
                       uint8_t *body,
                       size_t body_capacity,
                       size_t *body_len)
{
    UART_TYPE uart_index;
    uint8_t tx_frame[AD3T_PROTOCOL_MAX_BODY + 32];
    char rx_packet[AD3T_PROTOCOL_MAX_BODY + 32];
    char rx_cmd = 0;
    char err_msg[] = "getPacket error: %s\n";

    frame_info rx_info;
    int tx_len;
    int rx_len;
    unsigned int rx_body_len;

    if (dau_index >= MAX_DAU ||
        body == NULL ||
        body_len == NULL)
    {
        return -1;
    }

    *body_len = 0;

    /*
     * 1. Select logical UART for DAU.
     *
     * UART_DAU_1 = 6
     * UART_DAU_2 = 7
     * UART_DAU_3 = 8
     */
    uart_index = (UART_TYPE)(UART_DAU_1 + dau_index);

    /*
     * 2. Build MAIN READ Request.
     */
    tx_len = ad3t_dau_build_main_read_request(
        dau_index,
        tx_frame,
        sizeof(tx_frame));

    if (tx_len <= 0)
    {
        printf("[DAU%u] Build MAIN READ Request failed\n",
               dau_index);
        return -1;
    }

    /*
     * 3. Send Request.
     */
    if (uartWrites(uart_index, tx_frame, tx_len) != 0)
    {
        // printf("[DAU%u] Send MAIN READ Request failed\n",
        //        dau_index);
        return -1;
    }

    /*
     * 4. Receive Response.
     *
     * getPacket() returns packet without 4-byte SYNC:
     * Source ID       : offset 0 - 3
     * Destination ID  : offset 4 - 7
     * Command         : offset 8
     * Length          : offset 9 - 10
     * Body            : offset 11
     * CRC             : after Body
     */
    memset(&rx_info, 0, sizeof(rx_info));
    memset(rx_packet, 0, sizeof(rx_packet));

    rx_len = getPacket(
        uart_index,
        &rx_cmd,
        rx_packet,
        err_msg,
        &rx_info);

    if (rx_len <= 0)
    {
        printf("[DAU%u] Receive MAIN READ Response failed: %d\n",
               dau_index, rx_len);
        return -1;
    }

    /*
     * 5. Check Response Command.
     */
    if ((uint8_t)rx_cmd != AD3T_DAU_MAIN_READ_ACK)
    {
        printf("[DAU%u] Invalid Response Command: 0x%02X\n",
               dau_index, (uint8_t)rx_cmd);
        return -1;
    }

    /*
     * 6. Check Source ID: DAU -> SAU.
     */
    if (rx_info.srcID_type != 0x11 ||
        rx_info.srcID_branch != dau_index)
    {
        printf("[DAU%u] Invalid Response Source ID: "
               "%02X %02X %02X %02X\n",
               dau_index,
               (uint8_t)rx_info.srcID_type,
               (uint8_t)rx_info.srcID_branch,
               (uint8_t)rx_info.srcID_port,
               (uint8_t)rx_info.srcID_id);
        return -1;
    }

    /*
     * 7. Check Destination ID: SAU Primary.
     */
    if (rx_info.destID_type != 0x12 ||
        rx_info.destID_branch != 0x00)
    {
        printf("[DAU%u] Invalid Response Destination ID\n",
               dau_index);
        return -1;
    }

    /*
     * 8. Get Response Body Length.
     *
     * Length is Big-endian.
     */
    rx_body_len =
        (((unsigned int)(uint8_t)rx_packet[9]) << 8) |
        ((unsigned int)(uint8_t)rx_packet[10]);

    /*
     * 9. Check received packet length.
     *
     * 11-byte header + Body + 2-byte CRC.
     */
    if (rx_len != (int)(11U + rx_body_len + 2U))
    {
        printf("[DAU%u] Invalid packet length: "
               "packet=%d body=%u\n",
               dau_index, rx_len, rx_body_len);
        return -1;
    }

    if (rx_body_len > body_capacity)
    {
        printf("[DAU%u] Response Body too large: "
               "%u > %zu\n",
               dau_index, rx_body_len, body_capacity);
        return -1;
    }

    /*
     * 10. Copy Response Body.
     */
    memcpy(body, &rx_packet[11], rx_body_len);
    *body_len = rx_body_len;

    printf("[DAU%u] MAIN READ completed. Body Length = %u\n",
           dau_index, rx_body_len);

    return 0;
}

/*
 * Build TOPOLOGY READ request:
 * SAU Primary -> DAU[dau_index]
 *
 * Command : 0x60
 * Body    : No Sub Data
 */
/* ========================================================================
 * 6. TOPOLOGY READ
 * ======================================================================== */
static int ad3t_dau_build_topology_read_request(uint8_t dau_index,
                                         uint8_t *frame,
                                         size_t frame_capacity)
{
    unsigned short len = 0;
    unsigned short data_len;
    unsigned short crc;

    /* 1. Validate parameters */
    if (dau_index >= MAX_DAU || frame == NULL)
        return -EINVAL;

    /*
     * Total frame size:
     * SYNC(4) + Source ID(4) + Destination ID(4)
     * + CMD(1) + Length(2) + CRC(2)
     * = 17 bytes
     */
    if (frame_capacity < 17U)
        return -ENOSPC;

    /* 2. SYNC */
    frame[len++] = 0x16;
    frame[len++] = 0x16;
    frame[len++] = 0x16;
    frame[len++] = 0x16;

    /* 3. Source ID: SAU Primary */
    frame[len++] = 0x12;
    frame[len++] = 0x00;
    frame[len++] = 0xFF;
    frame[len++] = 0xFF;

    /* 4. Destination ID: DAU[dau_index] */
    frame[len++] = 0x11;
    frame[len++] = dau_index;
    frame[len++] = 0xFF;
    frame[len++] = 0xFF;

    /* 5. Command: Tree Lookup Request */
    frame[len++] = AD3T_DAU_TOPOLOGY_READ_REQ;

    /* 6. Body Length = 0 (No Sub Data) */
    data_len = swap2(0);
    memcpy(&frame[len], &data_len, 2);
    len += 2;

    /* 7. CRC: Source ID through Length */
    crc = Generate_CRC((char *)&frame[4], len - 4);
    crc = swap2(crc);

    memcpy(&frame[len], &crc, 2);
    len += 2;

    return len;
}

/*
 * Read Topology from one DAU.
 *
 * body_out:
 *     Receives 93-byte Topology response Body.
 *
 * body_len_out:
 *     Receives actual Body length.
 *
 * Return:
 *     0          : Success
 *     Negative   : Error
 */
static int ad3t_dau_read_topology(uint8_t dau_index,
                           uint8_t *body_out,
                           size_t body_capacity,
                           size_t *body_len_out)
{
    UART_TYPE uart_index;

    uint8_t tx_frame[17];
    char rx_packet[AD3T_PROTOCOL_MAX_BODY + 32];

    char rx_cmd = 0;
    char err_msg[] = "getPacket error: %s\n";

    frame_info rx_info;

    int tx_len;
    int rx_len;

    unsigned int rx_body_len;

    /* 1. Validate parameters */
    if (dau_index >= MAX_DAU ||
        body_out == NULL ||
        body_len_out == NULL)
    {
        return -EINVAL;
    }

    *body_len_out = 0;

    if (body_capacity < AD3T_DAU_TOPOLOGY_BODY_SIZE)
        return -ENOSPC;

    /* 2. Select logical UART for DAU */
    uart_index = (UART_TYPE)(UART_DAU_1 + dau_index);

    /*
     * 3. Build TOPOLOGY READ Request
     */
    tx_len = ad3t_dau_build_topology_read_request(
        dau_index,
        tx_frame,
        sizeof(tx_frame));

    if (tx_len <= 0)
    {
        // printf("[DAU%u] Build TOPOLOGY READ Request failed\n", dau_index);
        return tx_len;
    }

    /*
     * 4. Send Request
     */
    if (uartWrites(uart_index, tx_frame, tx_len) != 0)
    {
        // printf("[DAU%u] Send TOPOLOGY READ Request failed\n", dau_index);
        return -EIO;
    }

    /*
     * 5. Receive Response
     *
     * getPacket() returns packet without 4-byte SYNC:
     *
     * Source ID       : offset 0 - 3
     * Destination ID  : offset 4 - 7
     * Command         : offset 8
     * Length          : offset 9 - 10
     * Body            : offset 11
     * CRC             : after Body
     */
    memset(&rx_info, 0, sizeof(rx_info));
    memset(rx_packet, 0, sizeof(rx_packet));

    rx_len = getPacket(
        (int)uart_index,
        &rx_cmd,
        rx_packet,
        err_msg,
        &rx_info);

    if (rx_len <= 0)
    {
        // printf("[DAU%u] Receive TOPOLOGY READ Response failed: %d\n", dau_index, rx_len);
        return -EIO;
    }

    /*
     * 6. Check Response Command
     */
    if ((uint8_t)rx_cmd != AD3T_DAU_TOPOLOGY_READ_RSP)
    {
        printf("[DAU%u] Invalid TOPOLOGY Response Command: 0x%02X\n",
               dau_index, (uint8_t)rx_cmd);

        return -EPROTO;
    }

    /*
     * 7. Check Response Source ID: DAU -> SAU
     */
    if (rx_info.srcID_type != 0x11 ||
        rx_info.srcID_branch != dau_index ||
        (uint8_t)rx_info.srcID_port != 0xFF ||
        (uint8_t)rx_info.srcID_id != 0xFF)
    {
        printf("[DAU%u] Invalid TOPOLOGY Response Source ID\n",
               dau_index);

        return -EPROTO;
    }

    /*
     * 8. Check Response Destination ID: SAU Primary
     */
    if (rx_info.destID_type != 0x12 ||
        rx_info.destID_branch != 0x00 ||
        (uint8_t)rx_info.destID_port != 0xFF ||
        (uint8_t)rx_info.destID_id != 0xFF)
    {
        printf("[DAU%u] Invalid TOPOLOGY Response Destination ID\n",
               dau_index);

        return -EPROTO;
    }

    /*
     * 9. Get Response Body Length
     *
     * Length is Big-endian.
     */
    rx_body_len =
        (((unsigned int)(uint8_t)rx_packet[9]) << 8) |
        ((unsigned int)(uint8_t)rx_packet[10]);

    /*
     * 10. Check packet length
     *
     * 11-byte header + Body + 2-byte CRC.
     */
    if (rx_len != (int)(11U + rx_body_len + 2U))
    {
        printf("[DAU%u] Invalid TOPOLOGY packet length: "
               "packet=%d body=%u\n",
               dau_index, rx_len, rx_body_len);

        return -EPROTO;
    }

    /*
     * 11. Check expected Topology Body size
     */
    if (rx_body_len != AD3T_DAU_TOPOLOGY_BODY_SIZE)
    {
        printf("[DAU%u] Invalid TOPOLOGY Body size: "
               "%u (expected %u)\n",
               dau_index,
               rx_body_len,
               AD3T_DAU_TOPOLOGY_BODY_SIZE);

        return -EMSGSIZE;
    }

    /*
     * 12. Copy Topology Body
     */
    memcpy(body_out, &rx_packet[11], rx_body_len);

    *body_len_out = rx_body_len;

    printf("[DAU%u] TOPOLOGY READ completed. Body Length = %u\n",
           dau_index, rx_body_len);

    return 0;
}

/*
 * Build Device ID Lookup Request.
 *
 * SAU Primary -> DAU[dau_index]
 *
 * Command : 0x0A
 * Body    : No Sub Data
 *
 * Frame size:
 * SYNC(4) + Source ID(4) + Destination ID(4)
 * + CMD(1) + Length(2) + CRC(2) = 17 bytes
 */
/* ========================================================================
 * 7. DEVICE ID LOOKUP
 * ======================================================================== */
static int ad3t_dau_build_device_id_request(uint8_t dau_index,
                                     uint8_t *frame,
                                     size_t frame_capacity)
{
    size_t pos = 0U;
    uint16_t crc;

    if (dau_index >= MAX_DAU || frame == NULL)
        return -EINVAL;

    if (frame_capacity < 17U)
        return -ENOSPC;

    /* 1. SYNC */
    frame[pos++] = 0x16U;
    frame[pos++] = 0x16U;
    frame[pos++] = 0x16U;
    frame[pos++] = 0x16U;

    /* 2. Source ID: SAU Primary */
    frame[pos++] = SAU_TYPE;
    frame[pos++] = SAU_PRIMARY;
    frame[pos++] = ID_UNUSED;
    frame[pos++] = ID_UNUSED;

    /* 3. Destination ID: DAU */
    frame[pos++] = DAU_TYPE;
    frame[pos++] = dau_index;
    frame[pos++] = ID_UNUSED;
    frame[pos++] = ID_UNUSED;

    /* 4. Device ID Lookup Command */
    frame[pos++] = AD3T_DAU_DEVICE_ID_LOOKUP_REQ;

    /* 5. Body Length = 0 */
    frame[pos++] = 0x00U;
    frame[pos++] = 0x00U;

    /* 6. CRC: Source ID through Body */
    crc = Generate_CRC((char *)&frame[4], (int)(pos - 4U));

    frame[pos++] = (uint8_t)((crc >> 8) & 0xFFU);
    frame[pos++] = (uint8_t)(crc & 0xFFU);

    return (int)pos;
}

/*
 * Read Device ID from one DAU.
 *
 * Response Body:
 *   Repeater ID : 2 bytes
 *   Reserved    : 10 bytes
 *
 * body_out receives all 12 bytes.
 */
static int ad3t_dau_read_device_id(uint8_t dau_index,
                            uint8_t *body_out,
                            size_t body_capacity,
                            size_t *body_len_out)
{
    UART_TYPE uart_index;

    uint8_t tx_frame[17];
    uint8_t rx_packet[DAU_PACKET_HEADER_SIZE +
                      AD3T_PROTOCOL_MAX_BODY +
                      DAU_PACKET_CRC_SIZE];

    frame_info fr_info;

    char command = 0;
    char err[128] = {0};

    uint16_t body_len;

    int tx_len;
    int packet_len;
    int rc;

    if (dau_index >= MAX_DAU ||
        body_out == NULL ||
        body_len_out == NULL)
    {
        return -EINVAL;
    }

    *body_len_out = 0U;

    if (body_capacity < AD3T_DAU_DEVICE_ID_BODY_SIZE)
        return -ENOSPC;

    /* 1. Select UART for target DAU */
    uart_index = (UART_TYPE)(UART_DAU_1 + dau_index);

    /* 2. Build Request */
    tx_len = ad3t_dau_build_device_id_request(
        dau_index,
        tx_frame,
        sizeof(tx_frame));

    if (tx_len < 0)
        return tx_len;

    /* 3. Send Request */
    rc = uartWrites(uart_index, tx_frame, tx_len);

    if (rc != 0)
        return -EIO;

    /* 4. Receive Response */
    memset(&fr_info, 0, sizeof(fr_info));
    memset(rx_packet, 0, sizeof(rx_packet));

    packet_len = getPacket(
        uart_index,
        &command,
        (char *)rx_packet,
        err,
        &fr_info);

    if (packet_len <= 0)
        return -EIO;

    /* 5. Check minimum packet length */
    if (packet_len <
        (DAU_PACKET_HEADER_SIZE + DAU_PACKET_CRC_SIZE))
    {
        return -EMSGSIZE;
    }

    /* 6. Check Response Command */
    if ((uint8_t)command != AD3T_DAU_DEVICE_ID_LOOKUP_RSP)
        return -ENOMSG;

    /* 7. Check Response Source ID: DAU -> SAU */
    if (fr_info.srcID_type != DAU_TYPE ||
        fr_info.srcID_branch != dau_index ||
        fr_info.srcID_port != ID_UNUSED ||
        fr_info.srcID_id != ID_UNUSED)
    {
        return -EHOSTUNREACH;
    }

    /* 8. Check Response Destination ID: SAU Primary */
    if (fr_info.destID_type != SAU_TYPE ||
        fr_info.destID_branch != SAU_PRIMARY ||
        fr_info.destID_port != ID_UNUSED ||
        fr_info.destID_id != ID_UNUSED)
    {
        return -EHOSTUNREACH;
    }

    /* 9. Get Body Length */
    body_len = ((uint16_t)(uint8_t)rx_packet[9] << 8) |
                (uint16_t)(uint8_t)rx_packet[10];

    /* 10. Check Body Length */
    if (body_len != AD3T_DAU_DEVICE_ID_BODY_SIZE)
        return -EMSGSIZE;

    /* 11. Check complete packet length */
    if ((size_t)packet_len !=
        (DAU_PACKET_HEADER_SIZE +
         body_len +
         DAU_PACKET_CRC_SIZE))
    {
        return -EMSGSIZE;
    }

    /* 12. Copy Response Body */
    memcpy(body_out, &rx_packet[DAU_PACKET_HEADER_SIZE], body_len);

    *body_len_out = body_len;

    return 0;
}

/* ========================================================================
 * 8. COMMON REQUEST / RESPONSE TRANSACTION
 * ======================================================================== */
/* =========================================================
 * Build DAU Request Frame
 * ========================================================= */
static int ad3t_dau_build_request_frame(
    uint8_t dau_index,
    uint8_t command,
    const uint8_t *body,
    uint16_t body_len,
    uint8_t *frame,
    size_t frame_capacity)
{
    size_t pos = 0U;
    uint16_t crc;
    size_t frame_size;

    frame_size = 17U + (size_t)body_len;

    if (dau_index >= MAX_DAU || frame == NULL)
        return -EINVAL;

    if (body_len > 0U && body == NULL)
        return -EINVAL;

    if (frame_capacity < frame_size)
        return -ENOSPC;

    /* SYNC */
    frame[pos++] = 0x16U;
    frame[pos++] = 0x16U;
    frame[pos++] = 0x16U;
    frame[pos++] = 0x16U;

    /* Source ID: SAU Primary */
    frame[pos++] = SAU_TYPE;
    frame[pos++] = SAU_PRIMARY;
    frame[pos++] = ID_UNUSED;
    frame[pos++] = ID_UNUSED;

    /* Destination ID: DAU */
    frame[pos++] = DAU_TYPE;
    frame[pos++] = dau_index;
    frame[pos++] = ID_UNUSED;
    frame[pos++] = ID_UNUSED;

    /* Command */
    frame[pos++] = command;

    /* Body Length: Big Endian */
    frame[pos++] = (uint8_t)((body_len >> 8) & 0xFFU);
    frame[pos++] = (uint8_t)(body_len & 0xFFU);

    /* Body */
    if (body_len > 0U)
    {
        memcpy(&frame[pos], body, body_len);
        pos += body_len;
    }

    /* CRC: Source ID through Body */
    crc = Generate_CRC((char *)&frame[4], (int)(pos - 4U));

    frame[pos++] = (uint8_t)((crc >> 8) & 0xFFU);
    frame[pos++] = (uint8_t)(crc & 0xFFU);

    return (int)pos;
}


/* =========================================================
 * Send DAU Request and Receive Response
 *
 * expected_body_len:
 *   > 0 : response body must have exact length
 *   = 0 : variable response body length
 *
 * body_out receives response body only.
 * ========================================================= */
static int ad3t_dau_exchange(
    uint8_t dau_index,
    uint8_t request_command,
    uint8_t response_command,
    const uint8_t *request_body,
    uint16_t request_body_len,
    uint8_t *body_out,
    size_t body_capacity,
    size_t expected_body_len,
    size_t *body_len_out)
{
    UART_TYPE uart_index;

    uint8_t tx_frame[17U + AD3T_PROTOCOL_MAX_BODY];

    uint8_t rx_packet[DAU_PACKET_HEADER_SIZE +
                      AD3T_PROTOCOL_MAX_BODY +
                      DAU_PACKET_CRC_SIZE];

    frame_info fr_info;

    char command = 0;
    char err[128] = {0};

    uint16_t response_body_len;

    int tx_len;
    int packet_len;
    int rc;

    if (dau_index >= MAX_DAU ||
        body_out == NULL ||
        body_len_out == NULL)
    {
        return -EINVAL;
    }

    *body_len_out = 0U;

    uart_index = (UART_TYPE)(UART_DAU_1 + dau_index);

    /* Build request */
    tx_len = ad3t_dau_build_request_frame(
        dau_index,
        request_command,
        request_body,
        request_body_len,
        tx_frame,
        sizeof(tx_frame));

    if (tx_len < 0)
        return tx_len;

    /* Send request */
    rc = uartWrites(uart_index, tx_frame, tx_len);

    if (rc != 0)
        return -EIO;

    /* Receive response */
    memset(&fr_info, 0, sizeof(fr_info));
    memset(rx_packet, 0, sizeof(rx_packet));

    packet_len = getPacket(
        uart_index,
        &command,
        (char *)rx_packet,
        err,
        &fr_info);

    if (packet_len <= 0)
        return -EIO;

    /* Check minimum packet length */
    if (packet_len <
        (DAU_PACKET_HEADER_SIZE + DAU_PACKET_CRC_SIZE))
    {
        return -EMSGSIZE;
    }

    /* Check response command */
    if ((uint8_t)command != response_command)
        return -ENOMSG;

    /* Check response Source ID: DAU */
    if (fr_info.srcID_type != DAU_TYPE ||
        fr_info.srcID_branch != dau_index ||
        fr_info.srcID_port != ID_UNUSED ||
        fr_info.srcID_id != ID_UNUSED)
    {
        return -EHOSTUNREACH;
    }

    /* Check response Destination ID: SAU Primary */
    if (fr_info.destID_type != SAU_TYPE ||
        fr_info.destID_branch != SAU_PRIMARY ||
        fr_info.destID_port != ID_UNUSED ||
        fr_info.destID_id != ID_UNUSED)
    {
        return -EHOSTUNREACH;
    }

    /* Get response body length */
    response_body_len =
        ((uint16_t)(uint8_t)rx_packet[9] << 8) |
         (uint16_t)(uint8_t)rx_packet[10];

    /* Check complete packet length */
    if ((size_t)packet_len !=
        (DAU_PACKET_HEADER_SIZE +
         (size_t)response_body_len +
         DAU_PACKET_CRC_SIZE))
    {
        return -EMSGSIZE;
    }

    /* Check expected response body length */
    if (expected_body_len > 0U &&
        response_body_len != expected_body_len)
    {
        return -EMSGSIZE;
    }

    /* Check caller buffer capacity */
    if ((size_t)response_body_len > body_capacity)
        return -ENOSPC;

    /* Copy response body */
    memcpy(body_out,
           &rx_packet[DAU_PACKET_HEADER_SIZE],
           response_body_len);

    *body_len_out = response_body_len;

    return 0;
}

/* ========================================================================
 * 9. TABLE QUERY
 * ======================================================================== */
/* =========================================================
 * Build TABLE Query Request
 * ========================================================= */
static int ad3t_dau_build_table_query_request(
    uint8_t dau_index,
    uint8_t band,
    uint8_t table_type,
    uint8_t *frame,
    size_t frame_capacity)
{
    uint8_t body[AD3T_DAU_TABLE_REQ_BODY_SIZE];

    if (band > AD3T_BAND_2100M ||
        table_type > AD3T_TABLE_UL_TEMP_ATT)
    {
        return -EINVAL;
    }

    body[0] = band;
    body[1] = table_type;

    return ad3t_dau_build_request_frame(
        dau_index,
        AD3T_DAU_TABLE_QUERY_REQ,
        body,
        sizeof(body),
        frame,
        frame_capacity);
}


/* =========================================================
 * Read TABLE Response
 * ========================================================= */
static int ad3t_dau_read_table(
    uint8_t dau_index,
    uint8_t band,
    uint8_t table_type,
    uint8_t *body_out,
    size_t body_capacity,
    size_t *body_len_out)
{
    uint8_t request_body[AD3T_DAU_TABLE_REQ_BODY_SIZE];

    size_t body_len = 0U;
    size_t expected_len;

    int rc;

    if (band > AD3T_BAND_2100M ||
        table_type > AD3T_TABLE_UL_TEMP_ATT ||
        body_out == NULL ||
        body_len_out == NULL)
    {
        return -EINVAL;
    }

    *body_len_out = 0U;

    request_body[0] = band;
    request_body[1] = table_type;

    rc = ad3t_dau_exchange(
        dau_index,
        AD3T_DAU_TABLE_QUERY_REQ,
        AD3T_DAU_TABLE_QUERY_RSP,
        request_body,
        sizeof(request_body),
        body_out,
        body_capacity,
        0U,                 /* Variable response length */
        &body_len);

    if (rc != 0)
        return rc;

    /* Minimum response:
     * Table Type (1) + Table Size (1)
     */
    if (body_len < AD3T_DAU_TABLE_RSP_HEADER_SIZE)
        return -EMSGSIZE;

    /* Check returned Table Type */
    if (body_out[0] != table_type)
        return -EPROTO;

    /* Calculate expected response body length */
    expected_len = AD3T_DAU_TABLE_RSP_HEADER_SIZE +
                   ((size_t)body_out[1] *
                    AD3T_DAU_TABLE_ENTRY_SIZE);

    if (body_len != expected_len)
        return -EMSGSIZE;

    *body_len_out = body_len;

    return 0;
}

/* ========================================================================
 * 10. ADC VALUE LOOKUP
 * ======================================================================== */
/* =========================================================
 * Build ADC Lookup Request
 * ========================================================= */
static int ad3t_dau_build_adc_lookup_request(
    uint8_t dau_index,
    uint8_t band,
    uint8_t *frame,
    size_t frame_capacity)
{
    uint8_t body[AD3T_DAU_ADC_REQ_BODY_SIZE];

    if (band > AD3T_BAND_2100M)
        return -EINVAL;

    body[0] = band;

    return ad3t_dau_build_request_frame(
        dau_index,
        AD3T_DAU_ADC_LOOKUP_REQ,
        body,
        sizeof(body),
        frame,
        frame_capacity);
}


/* =========================================================
 * Read ADC VALUE Response
 * ========================================================= */
static int ad3t_dau_read_adc_value(
    uint8_t dau_index,
    uint8_t band,
    uint8_t *body_out,
    size_t body_capacity,
    size_t *body_len_out)
{
    uint8_t request_body[AD3T_DAU_ADC_REQ_BODY_SIZE];

    if (band > AD3T_BAND_2100M)
        return -EINVAL;

    request_body[0] = band;

    return ad3t_dau_exchange(
        dau_index,
        AD3T_DAU_ADC_LOOKUP_REQ,
        AD3T_DAU_ADC_LOOKUP_RSP,
        request_body,
        sizeof(request_body),
        body_out,
        body_capacity,
        AD3T_DAU_ADC_RSP_BODY_SIZE,
        body_len_out);
}

/* ========================================================================
 * 11. AGS STATUS LOOKUP
 * ======================================================================== */
/* =========================================================
 * Build AGS Status Request
 * ========================================================= */
static int ad3t_dau_build_ags_status_request(
    uint8_t dau_index,
    uint8_t band,
    uint8_t *frame,
    size_t frame_capacity)
{
    uint8_t body[AD3T_DAU_AGS_STATUS_REQ_BODY_SIZE];

    if (band > AD3T_BAND_2100M)
        return -EINVAL;

    body[0] = band;

    return ad3t_dau_build_request_frame(
        dau_index,
        AD3T_DAU_AGS_STATUS_REQ,
        body,
        sizeof(body),
        frame,
        frame_capacity);
}


/* =========================================================
 * Read AGS Status Response
 * ========================================================= */
static int ad3t_dau_read_ags_status(
    uint8_t dau_index,
    uint8_t band,
    uint8_t *body_out,
    size_t body_capacity,
    size_t *body_len_out)
{
    uint8_t request_body[AD3T_DAU_AGS_STATUS_REQ_BODY_SIZE];

    if (band > AD3T_BAND_2100M)
        return -EINVAL;

    request_body[0] = band;

    return ad3t_dau_exchange(
        dau_index,
        AD3T_DAU_AGS_STATUS_REQ,
        AD3T_DAU_AGS_STATUS_RSP,
        request_body,
        sizeof(request_body),
        body_out,
        body_capacity,
        AD3T_DAU_AGS_STATUS_RSP_BODY_SIZE,
        body_len_out);
}

/* ========================================================================
 * 12. DAU PROTOCOL THREAD / INITIALIZATION
 * ======================================================================== */
static void *protocol_DAU(void *arg)
{
    ad3t_topology *topology;
    unsigned int dau_index;

    while (1)
    {
        /* 1. Check WRITE Queue first */
        if (DAU_CheckWriteQueue())
        {
            DAU_ProcessWriteQueue();
            continue;
        }

        /* 2. Check periodic READ */
        if (!DAU_CheckPeriodicRead())
        {
            usleep(10000);
            continue;
        }

        /* 3. Get current topology */
        topology = getRptDev_Top();

        if (topology == NULL)
        {
            usleep(10000);
            continue;
        }

        /* 4. Update READ period */
        DAU_UpdatePeriodicReadTime();

        /* 5. Read all present DAUs sequentially */
        for (dau_index = 0; dau_index < MAX_DAU; dau_index++)
        {
            /* Check WRITE again before next DAU */
            if (DAU_CheckWriteQueue())
                break;

            /* Skip DAU that is not present */
            if (topology->dau[dau_index] == 0U)
                continue;

            /* Process one DAU transaction */
            DAU_ProcessReadTransaction((uint8_t)dau_index);
        }
    }
}

void init_common_dau(void) {
	pthread_t	p_thread;
	int			thr_id;
	char msg[] = "DAU Thread";

    /*dau  Thread*/
	thr_id = pthread_create(&p_thread, NULL, protocol_DAU, NULL);

	if(thr_id == 0)
	{
		pthread_detach(p_thread);
	}
	else
	{
		printf("core: DAU Thread Create Error\n");
	}

}

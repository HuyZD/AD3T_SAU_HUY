/*
 * AD3T DAU protocol master-side receive functions.
 *
 * IMPORTANT:
 * - CRC is intentionally reused from Protocol/protocol.c via Generate_CRC().
 * - This file does not update Shared Memory.
 * - The DAU MAIN response field decoder is kept separate until the
 *   Table 47 1120-byte total is reconciled with its listed field sizes.
 */

#include "protocol_dau.h"

#include <errno.h>
#include <string.h>
#include <time.h>

#include "repeater.h"
#include "uart.h"
#include "protocol_private_sau.h"

#define DAU_READ_INTERVAL_MS    2000U

#define DAU_TYPE                    0x11U
#define SAU_TYPE                    0x12U
#define SAU_PRIMARY                 0x00U
#define ID_UNUSED                   0xFFU

#define DAU_PACKET_HEADER_SIZE      11U
#define DAU_PACKET_CRC_SIZE         2U
#define AD3T_PROTOCOL_MAX_BODY    1500U

// extern unsigned short Generate_CRC(char *buf_ptr, int len);

static struct timespec dau_last_read_time;
static int dau_first_read = 1;

int DAU_CheckPeriodicRead(void)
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

void DAU_UpdatePeriodicReadTime(void)
{
    if (clock_gettime(CLOCK_MONOTONIC, &dau_last_read_time) == 0)
        dau_first_read = 0;
}

int DAU_CheckWriteQueue(void)
{
    return 0;
}

void DAU_ProcessWriteQueue(void)
{
}

void DAU_ProcessReadTransaction(uint8_t dau_index)
{
    uint8_t tx_frame[18];
    uint8_t rx_packet[DAU_PACKET_HEADER_SIZE +
                      AD3T_PROTOCOL_MAX_BODY +
                      DAU_PACKET_CRC_SIZE];

    size_t pos = 0U;
    uint16_t crc;
    uint16_t body_len;

    UART_TYPE uart_index;
    frame_info fr_info;

    char command = 0;
    char err[128] = {0};

    int packet_len;
    int rc;

    /* 1. Check DAU index */
    if (dau_index >= MAX_DAU)
        return;

    /* 2. Select UART logical index for target DAU */
    uart_index = (UART_TYPE)(UART_DAU_1 + dau_index);

    /* 3. Build MAIN READ Request */

    /* SYNC */
    tx_frame[pos++] = 0x16U;
    tx_frame[pos++] = 0x16U;
    tx_frame[pos++] = 0x16U;
    tx_frame[pos++] = 0x16U;

    /* Source ID: SAU Primary */
    tx_frame[pos++] = SAU_TYPE;
    tx_frame[pos++] = SAU_PRIMARY;
    tx_frame[pos++] = ID_UNUSED;
    tx_frame[pos++] = ID_UNUSED;

    /* Destination ID: DAU */
    tx_frame[pos++] = DAU_TYPE;
    tx_frame[pos++] = dau_index;
    tx_frame[pos++] = ID_UNUSED;
    tx_frame[pos++] = ID_UNUSED;

    /* MAIN READ Request */
    tx_frame[pos++] = 0x00U;

    /* Body Length: 2 bytes, Big-Endian */
    tx_frame[pos++] = 0x00U;
    tx_frame[pos++] = 0x01U;

    /* Body Data */
    tx_frame[pos++] = 0x00U;

    /* CRC: Source ID through Body */
    crc = Generate_CRC((char *)&tx_frame[4], (int)(pos - 4U));

    tx_frame[pos++] = (uint8_t)((crc >> 8) & 0xFFU);
    tx_frame[pos++] = (uint8_t)(crc & 0xFFU);

    /* 4. Send Request */
    rc = uartWrites(uart_index, tx_frame, (int)pos);

    if (rc != 0)
        return;

    /* 5. Receive Response */
    packet_len = getPacket((int)uart_index, &command, (char *)rx_packet, err, &fr_info);
    
    if (packet_len <= 0)
        return;

    /* 6. Check minimum packet length */
    if (packet_len < (DAU_PACKET_HEADER_SIZE + DAU_PACKET_CRC_SIZE))
        return;

    /* 7. Check Response Source ID */
    if (fr_info.srcID_type != DAU_TYPE ||
        fr_info.srcID_branch != dau_index ||
        fr_info.srcID_port != ID_UNUSED ||
        fr_info.srcID_id != ID_UNUSED)
        return;

    /* 8. Check Response Destination ID */
    if (fr_info.destID_type != SAU_TYPE ||
        fr_info.destID_branch != SAU_PRIMARY ||
        fr_info.destID_port != ID_UNUSED ||
        fr_info.destID_id != ID_UNUSED)
        return;

    /* 9. Check Response Command */
    if ((uint8_t)command != 0x80U)
        return;

    /* 10. Get Body Length */
    body_len = ((uint16_t)rx_packet[9] << 8) |
                (uint16_t)rx_packet[10];

    if (body_len > AD3T_PROTOCOL_MAX_BODY)
        return;

    /* 11. Check packet length */
    if ((size_t)packet_len !=
        (DAU_PACKET_HEADER_SIZE + body_len + DAU_PACKET_CRC_SIZE))
        return;

    /*
     * 12. MAIN READ Response received successfully.
     *
     * Body starts at rx_packet[11].
     * Field decoding and Shared Memory update
     * will be implemented separately.
     */
}

void protocol_DAU(void)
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
            continue;

        /* 3. Get current topology */
        topology = getRptDev_Top();

        if (topology == NULL)
            continue;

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
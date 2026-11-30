/*
 * AD3T MU/RU protocol master-side transactions.
 *
 * - MU and all RU transactions use UART_MU (UART1).
 * - The UART is half-duplex: only one READ or WRITE transaction is active.
 * - WRITE requests are serialized through one bounded FIFO.
 * - This module intentionally does NOT read or update Shared Memory.
 *
 * Protocol reference: eng_AD3T_Protocol_v0_0_2_261116.docx
 *   MAIN request/response: 0x00 / 0x80
 *   MAIN control request/response: 0x01 / 0x81
 *   MU response Body: 310 bytes
 *   MU control Body: 90 bytes
 *   RU response Body: 180 bytes
 *   RU control Body: 100 bytes
 */

#include <errno.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#include "uart.h"
#include "protocol_private_sau.h"
#include "protocol.h"
#include "protocol_mu.h"

#define MU_UART                         UART_MU

#define MU_DEVICE_TYPE                  0x13U
#define RU_DEVICE_TYPE                  0x14U
#define SAU_DEVICE_TYPE                 0x12U
#define SAU_PRIMARY_ID                  0x00U
#define DEVICE_ID_UNUSED                0xFFU

#define MU_PACKET_HEADER_SIZE           11U
#define MU_PACKET_CRC_SIZE              2U
#define MU_FRAME_OVERHEAD               17U
#define MU_MAX_RX_BODY                  1500U

#define MU_READ_INTERVAL_MS             2000U
#define MU_RU_CONNECTION_STATE_OFFSET   64U
#define MU_RU_CONNECTION_STATE_SIZE     4U

typedef struct
{
    uint8_t type;
    uint8_t branch;
    uint8_t port;
    uint8_t id;
} MU_DEVICE_ADDRESS;

static MU_WRITE_QUEUE_ITEM mu_write_queue[AD3T_MU_WRITE_QUEUE_SIZE];
static size_t mu_write_queue_head;
static size_t mu_write_queue_tail;
static size_t mu_write_queue_count;
static size_t mu_write_queue_max_count;
static uint32_t mu_write_queue_overflow_count;
static pthread_mutex_t mu_write_queue_mutex = PTHREAD_MUTEX_INITIALIZER;

static struct timespec mu_last_read_time;
static int mu_first_read = 1;

/* Private functions */
static int MU_CheckPeriodicRead(void);
static void MU_UpdatePeriodicReadTime(void);
static int MU_CheckWriteQueue(void);
static void MU_ProcessWriteQueue(void);
static void MU_ProcessReadCycle(void);

static int MU_BuildRequestFrame(const MU_DEVICE_ADDRESS *destination,
                                uint8_t command,
                                const uint8_t *body,
                                size_t body_len,
                                uint8_t *frame,
                                size_t frame_capacity);

static int MU_Exchange(const MU_DEVICE_ADDRESS *destination,
                       uint8_t request_command,
                       uint8_t response_command,
                       const uint8_t *request_body,
                       size_t request_body_len,
                       uint8_t *response_body,
                       size_t response_body_capacity,
                       size_t expected_response_body_len,
                       size_t *response_body_len);

static int MU_ReadMain(uint8_t *body,
                       size_t body_capacity,
                       size_t *body_len);

static int RU_ReadMain(uint8_t ru_index,
                       uint8_t *body,
                       size_t body_capacity,
                       size_t *body_len);

static int MU_SendControl(const MU_WRITE_QUEUE_ITEM *request);
static int MU_CheckResponseAddress(const frame_info *response_info,
                                   const MU_DEVICE_ADDRESS *destination);

/* -------------------------------------------------------------------------
 * Address helpers
 * ------------------------------------------------------------------------- */

static void MU_GetAddress(MU_DEVICE_ADDRESS *address)
{
    address->type = MU_DEVICE_TYPE;
    address->branch = DEVICE_ID_UNUSED;
    address->port = DEVICE_ID_UNUSED;
    address->id = DEVICE_ID_UNUSED;
}

static int RU_GetAddress(uint8_t ru_index, MU_DEVICE_ADDRESS *address)
{
    if (address == NULL || ru_index >= AD3T_MU_MAX_RU)
        return -EINVAL;

    /*
     * Protocol addressing example:
     * RU1-1 = 14 00 00 00
     * RU1-2 = 14 00 00 01
     *
     * Four RUs are addressed on each BR/port.
     */
    address->type = RU_DEVICE_TYPE;
    address->branch = 0x00U;
    address->port = (uint8_t)(ru_index / 4U);
    address->id = (uint8_t)(ru_index % 4U);

    return 0;
}

/* -------------------------------------------------------------------------
 * Frame construction
 * Frame: SYNC(4) + IDs(8) + Type(1) + Length(2) + Body + CRC(2).
 * getPacket() returns the packet without the four SYNC bytes and validates
 * CRC, matching the existing DAU transaction implementation.
 * ------------------------------------------------------------------------- */

static int MU_BuildRequestFrame(const MU_DEVICE_ADDRESS *destination,
                                uint8_t command,
                                const uint8_t *body,
                                size_t body_len,
                                uint8_t *frame,
                                size_t frame_capacity)
{
    size_t pos = 0U;
    size_t required;
    uint16_t crc;

    if (destination == NULL || frame == NULL ||
        (body_len > 0U && body == NULL) ||
        body_len > MU_MAX_RX_BODY)
        return -EINVAL;

    required = MU_FRAME_OVERHEAD + body_len;
    if (frame_capacity < required)
        return -ENOSPC;

    frame[pos++] = SYNC;
    frame[pos++] = SYNC;
    frame[pos++] = SYNC;
    frame[pos++] = SYNC;

    /* Source ID: SAU Primary = 12 00 FF FF */
    frame[pos++] = SAU_DEVICE_TYPE;
    frame[pos++] = SAU_PRIMARY_ID;
    frame[pos++] = DEVICE_ID_UNUSED;
    frame[pos++] = DEVICE_ID_UNUSED;

    frame[pos++] = destination->type;
    frame[pos++] = destination->branch;
    frame[pos++] = destination->port;
    frame[pos++] = destination->id;

    frame[pos++] = command;
    frame[pos++] = (uint8_t)((body_len >> 8) & 0xFFU);
    frame[pos++] = (uint8_t)(body_len & 0xFFU);

    if (body_len > 0U)
    {
        memcpy(&frame[pos], body, body_len);
        pos += body_len;
    }

    crc = (uint16_t)Generate_CRC((char *)&frame[4], (int)(pos - 4U));
    frame[pos++] = (uint8_t)(crc >> 8);
    frame[pos++] = (uint8_t)(crc & 0xFFU);

    return (int)pos;
}

/* -------------------------------------------------------------------------
 * Response address validation
 * ------------------------------------------------------------------------- */

static int MU_CheckResponseAddress(const frame_info *response_info,
                                   const MU_DEVICE_ADDRESS *destination)
{
    if (response_info == NULL || destination == NULL)
        return -EINVAL;

    if ((uint8_t)response_info->destID_type != SAU_DEVICE_TYPE ||
        (uint8_t)response_info->destID_branch != SAU_PRIMARY_ID ||
        (uint8_t)response_info->destID_port != DEVICE_ID_UNUSED ||
        (uint8_t)response_info->destID_id != DEVICE_ID_UNUSED)
        return -EHOSTUNREACH;

    if ((uint8_t)response_info->srcID_type != destination->type)
        return -EHOSTUNREACH;

    if ((uint8_t)response_info->srcID_branch != destination->branch ||
        (uint8_t)response_info->srcID_port != destination->port ||
        (uint8_t)response_info->srcID_id != destination->id)
        return -EHOSTUNREACH;

    return 0;
}

/* -------------------------------------------------------------------------
 * Common synchronous request/response transaction
 * ------------------------------------------------------------------------- */

static int MU_Exchange(const MU_DEVICE_ADDRESS *destination,
                       uint8_t request_command,
                       uint8_t response_command,
                       const uint8_t *request_body,
                       size_t request_body_len,
                       uint8_t *response_body,
                       size_t response_body_capacity,
                       size_t expected_response_body_len,
                       size_t *response_body_len)
{
    uint8_t tx_frame[MU_MAX_RX_BODY + MU_FRAME_OVERHEAD];
    uint8_t rx_packet[MU_PACKET_HEADER_SIZE +
                      MU_MAX_RX_BODY +
                      MU_PACKET_CRC_SIZE];

    frame_info response_info;
    char response_type = 0;
    char error_message[] = "getPacket error: %s\n";
    uint16_t received_body_len;
    int tx_len;
    int rx_len;
    int rc;

    if (destination == NULL || response_body_len == NULL)
        return -EINVAL;

    if (expected_response_body_len != (size_t)-1 &&
        expected_response_body_len > 0U && response_body == NULL)
        return -EINVAL;

    *response_body_len = 0U;

    if (expected_response_body_len != (size_t)-1 &&
        response_body_capacity < expected_response_body_len)
        return -ENOSPC;

    tx_len = MU_BuildRequestFrame(destination,
                                  request_command,
                                  request_body,
                                  request_body_len,
                                  tx_frame,
                                  sizeof(tx_frame));
    if (tx_len < 0)
        return tx_len;

    if (uartWrites(MU_UART, tx_frame, tx_len) != 0)
        return -EIO;

    memset(&response_info, 0, sizeof(response_info));
    memset(rx_packet, 0, sizeof(rx_packet));

    rx_len = getPacket(MU_UART,
                       &response_type,
                       (char *)rx_packet,
                       error_message,
                       &response_info);
    if (rx_len <= 0)
        return -EIO;

    if (rx_len < (int)(MU_PACKET_HEADER_SIZE + MU_PACKET_CRC_SIZE))
        return -EMSGSIZE;

    if ((uint8_t)response_type != response_command)
        return -ENOMSG;

    rc = MU_CheckResponseAddress(&response_info, destination);
    if (rc != 0)
        return rc;

    received_body_len =
        (uint16_t)(((uint16_t)(uint8_t)rx_packet[9] << 8) |
                   (uint16_t)(uint8_t)rx_packet[10]);

    if ((size_t)received_body_len > MU_MAX_RX_BODY)
        return -EMSGSIZE;

    if ((size_t)rx_len != MU_PACKET_HEADER_SIZE +
                          (size_t)received_body_len +
                          MU_PACKET_CRC_SIZE)
        return -EMSGSIZE;

    if (expected_response_body_len != (size_t)-1 &&
        (size_t)received_body_len != expected_response_body_len)
        return -EMSGSIZE;

    if (received_body_len > 0U && response_body != NULL)
    {
        if ((size_t)received_body_len > response_body_capacity)
            return -ENOSPC;

        memcpy(response_body, &rx_packet[MU_PACKET_HEADER_SIZE],
               received_body_len);
    }

    *response_body_len = received_body_len;
    return 0;
}

/* -------------------------------------------------------------------------
 * MU MAIN READ
 * Request: 0x00, no Body.
 * Response: 0x80, 310-byte Body.
 * ------------------------------------------------------------------------- */

static int MU_ReadMain(uint8_t *body,
                       size_t body_capacity,
                       size_t *body_len)
{
    MU_DEVICE_ADDRESS destination;

    if (body == NULL || body_len == NULL)
        return -EINVAL;

    if (body_capacity < AD3T_MU_MAIN_RESPONSE_BODY_SIZE)
        return -ENOSPC;

    MU_GetAddress(&destination);

    return MU_Exchange(&destination,
                       AD3T_MU_MAIN_READ_REQ,
                       AD3T_MU_MAIN_READ_RSP,
                       NULL,
                       0U,
                       body,
                       body_capacity,
                       AD3T_MU_MAIN_RESPONSE_BODY_SIZE,
                       body_len);
}

/* -------------------------------------------------------------------------
 * RU MAIN READ through MU.
 * Request: 0x00, no Body.
 * Response: 0x80, 180-byte Body.
 * ------------------------------------------------------------------------- */

static int RU_ReadMain(uint8_t ru_index,
                       uint8_t *body,
                       size_t body_capacity,
                       size_t *body_len)
{
    MU_DEVICE_ADDRESS destination;
    int rc;

    if (body == NULL || body_len == NULL)
        return -EINVAL;

    if (body_capacity < AD3T_RU_MAIN_RESPONSE_BODY_SIZE)
        return -ENOSPC;

    rc = RU_GetAddress(ru_index, &destination);
    if (rc != 0)
        return rc;

    return MU_Exchange(&destination,
                       AD3T_MU_MAIN_READ_REQ,
                       AD3T_MU_MAIN_READ_RSP,
                       NULL,
                       0U,
                       body,
                       body_capacity,
                       AD3T_RU_MAIN_RESPONSE_BODY_SIZE,
                       body_len);
}

/* -------------------------------------------------------------------------
 * MU/RU MAIN CONTROL WRITE
 * MU: 0x01 + 90-byte Body.
 * RU: 0x01 + 100-byte Body.
 * ------------------------------------------------------------------------- */

static int MU_SendControl(const MU_WRITE_QUEUE_ITEM *request)
{
    MU_DEVICE_ADDRESS destination;
    size_t response_len = 0U;
    int rc;

    if (request == NULL)
        return -EINVAL;

    if (request->target == MU_WRITE_TARGET_MU)
    {
        if (request->body_len != AD3T_MU_MAIN_CONTROL_BODY_SIZE)
            return -EMSGSIZE;

        MU_GetAddress(&destination);
    }
    else if (request->target == MU_WRITE_TARGET_RU)
    {
        if (request->body_len != AD3T_RU_MAIN_CONTROL_BODY_SIZE)
            return -EMSGSIZE;

        rc = RU_GetAddress(request->ru_index, &destination);
        if (rc != 0)
            return rc;
    }
    else
    {
        return -EINVAL;
    }

    /*
     * The protocol defines response command 0x81, but the control ACK Body
     * length/content is not separately specified in the MU/RU control table.
     * Accept a CRC/address/command-valid ACK with any Body length up to the
     * protocol receive limit. Do not interpret an undocumented ACK payload.
     */
    rc = MU_Exchange(&destination,
                     AD3T_MU_MAIN_CONTROL_REQ,
                     AD3T_MU_MAIN_CONTROL_RSP,
                     request->body,
                     request->body_len,
                     NULL,
                     0U,
                     (size_t)-1,
                     &response_len);

    return rc;
}

/* -------------------------------------------------------------------------
 * WRITE queue
 * ------------------------------------------------------------------------- */

int MU_EnqueueWrite(const MU_WRITE_QUEUE_ITEM *request)
{
    int rc;

    if (request == NULL)
        return -EINVAL;

    if (request->target == MU_WRITE_TARGET_MU)
    {
        if (request->body_len != AD3T_MU_MAIN_CONTROL_BODY_SIZE)
            return -EINVAL;
    }
    else if (request->target == MU_WRITE_TARGET_RU)
    {
        if (request->ru_index >= AD3T_MU_MAX_RU ||
            request->body_len != AD3T_RU_MAIN_CONTROL_BODY_SIZE)
            return -EINVAL;
    }
    else
    {
        return -EINVAL;
    }

    rc = pthread_mutex_lock(&mu_write_queue_mutex);
    if (rc != 0)
        return -rc;

    if (mu_write_queue_count >= AD3T_MU_WRITE_QUEUE_SIZE)
    {
        if (mu_write_queue_overflow_count < UINT32_MAX)
            mu_write_queue_overflow_count++;

        (void)pthread_mutex_unlock(&mu_write_queue_mutex);
        return -ENOSPC;
    }

    mu_write_queue[mu_write_queue_tail] = *request;
    mu_write_queue_tail =
        (mu_write_queue_tail + 1U) % AD3T_MU_WRITE_QUEUE_SIZE;
    mu_write_queue_count++;

    if (mu_write_queue_count > mu_write_queue_max_count)
        mu_write_queue_max_count = mu_write_queue_count;

    (void)pthread_mutex_unlock(&mu_write_queue_mutex);
    return 0;
}

static int MU_CheckWriteQueue(void)
{
    int has_items;

    if (pthread_mutex_lock(&mu_write_queue_mutex) != 0)
        return 0;

    has_items = (mu_write_queue_count > 0U) ? 1 : 0;
    (void)pthread_mutex_unlock(&mu_write_queue_mutex);

    return has_items;
}

static void MU_ProcessWriteQueue(void)
{
    MU_WRITE_QUEUE_ITEM request;
    int rc;

    rc = pthread_mutex_lock(&mu_write_queue_mutex);
    if (rc != 0)
    {
        printf("[MU] WRITE Queue mutex lock failed: %d\n", rc);
        return;
    }

    if (mu_write_queue_count == 0U)
    {
        (void)pthread_mutex_unlock(&mu_write_queue_mutex);
        return;
    }

    request = mu_write_queue[mu_write_queue_head];
    mu_write_queue_head =
        (mu_write_queue_head + 1U) % AD3T_MU_WRITE_QUEUE_SIZE;
    mu_write_queue_count--;

    (void)pthread_mutex_unlock(&mu_write_queue_mutex);

    rc = MU_SendControl(&request);
    if (rc != 0)
    {
        if (request.target == MU_WRITE_TARGET_MU)
            printf("[MU] MAIN CONTROL WRITE failed: %d\n", rc);
        else
            printf("[MU] RU%u MAIN CONTROL WRITE failed: %d\n",
                   (unsigned int)(request.ru_index + 1U), rc);
    }
    else
    {
        if (request.target == MU_WRITE_TARGET_MU)
            printf("[MU] MAIN CONTROL WRITE completed\n");
        else
            printf("[MU] RU%u MAIN CONTROL WRITE completed\n",
                   (unsigned int)(request.ru_index + 1U));
    }
}

/* -------------------------------------------------------------------------
 * Periodic READ scheduler
 * ------------------------------------------------------------------------- */

static int MU_CheckPeriodicRead(void)
{
    struct timespec now;
    time_t sec_diff;
    long nsec_diff;
    unsigned long elapsed_ms;

    if (clock_gettime(CLOCK_MONOTONIC, &now) != 0)
        return 0;

    if (mu_first_read)
        return 1;

    sec_diff = now.tv_sec - mu_last_read_time.tv_sec;
    nsec_diff = now.tv_nsec - mu_last_read_time.tv_nsec;

    if (nsec_diff < 0)
    {
        sec_diff--;
        nsec_diff += 1000000000L;
    }

    elapsed_ms = (unsigned long)sec_diff * 1000UL +
                 (unsigned long)nsec_diff / 1000000UL;

    return (elapsed_ms >= MU_READ_INTERVAL_MS);
}

static void MU_UpdatePeriodicReadTime(void)
{
    if (clock_gettime(CLOCK_MONOTONIC, &mu_last_read_time) == 0)
        mu_first_read = 0;
}

/* -------------------------------------------------------------------------
 * READ cycle
 *
 * 1. Read MU MAIN.
 * 2. Use MU response RU_Connection_State[4] to determine installed RUs.
 * 3. Read each installed RU sequentially.
 *
 * No Shared Memory access/update is performed in this module.
 * ------------------------------------------------------------------------- */

static void MU_ProcessReadCycle(void)
{
    uint8_t mu_body[AD3T_MU_MAIN_RESPONSE_BODY_SIZE];
    uint8_t ru_body[AD3T_RU_MAIN_RESPONSE_BODY_SIZE];
    size_t mu_body_len = 0U;
    size_t ru_body_len = 0U;
    unsigned int ru_index;
    int rc;

    memset(mu_body, 0, sizeof(mu_body));

    printf("\n========== MU READ START ==========\n");

    rc = MU_ReadMain(mu_body, sizeof(mu_body), &mu_body_len);
    if (rc != 0)
    {
        printf("[MU] MAIN READ failed: %d\n", rc);
        printf("========== MU READ END ==========\n");
        return;
    }

    printf("[MU] MAIN READ success: %zu bytes\n", mu_body_len);

    /*
     * MU MAIN response:
     * RU_Connection_State[4] follows the fields through Temperature.
     * Body offset 64..67; each byte describes one BR and bits 0..3 map
     * to the four RU slots on that BR. Bit value 1 means installed.
     */
    if (mu_body_len < (MU_RU_CONNECTION_STATE_OFFSET +
                       MU_RU_CONNECTION_STATE_SIZE))
    {
        printf("[MU] MAIN response too short for RU connection state\n");
        printf("========== MU READ END ==========\n");
        return;
    }

    for (ru_index = 0U; ru_index < AD3T_MU_MAX_RU; ru_index++)
    {
        unsigned int branch_index = ru_index / 4U;
        unsigned int ru_bit = ru_index % 4U;
        uint8_t connection_state =
            mu_body[MU_RU_CONNECTION_STATE_OFFSET + branch_index];

        if (MU_CheckWriteQueue())
        {
            printf("[MU] READ cycle paused: WRITE request pending\n");
            break;
        }

        if ((connection_state & (uint8_t)(1U << ru_bit)) == 0U)
            continue;

        memset(ru_body, 0, sizeof(ru_body));
        ru_body_len = 0U;

        rc = RU_ReadMain((uint8_t)ru_index,
                         ru_body,
                         sizeof(ru_body),
                         &ru_body_len);

        if (rc == 0)
        {
            printf("[MU] RU%u READ success: %zu bytes\n",
                   ru_index + 1U, ru_body_len);
        }
        else
        {
            printf("[MU] RU%u READ failed: %d\n",
                   ru_index + 1U, rc);
        }
    }

    printf("========== MU READ END ==========\n");
}

/* -------------------------------------------------------------------------
 * MU protocol thread / initialization
 * ------------------------------------------------------------------------- */

static void *protocol_MU(void *arg)
{
    for (;;)
    {
        /* WRITE always has priority at transaction boundaries. */
        if (MU_CheckWriteQueue())
        {
            MU_ProcessWriteQueue();
            continue;
        }

        if (!MU_CheckPeriodicRead())
        {
            usleep(10000);
            continue;
        }

        MU_UpdatePeriodicReadTime();
        MU_ProcessReadCycle();
    }

    return NULL;
}

void init_common_mu(void)
{
    pthread_t thread;
    int rc;

    rc = pthread_create(&thread, NULL, protocol_MU, NULL);
    if (rc == 0)
    {
        (void)pthread_detach(thread);
        printf("[MU] Protocol thread started\n");
    }
    else
    {
        printf("[MU] Protocol thread create failed: %d\n", rc);
    }
}

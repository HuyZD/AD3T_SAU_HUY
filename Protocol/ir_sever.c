#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <poll.h>
#include <time.h>

#include "stddefs.h"
// #include "genlib.h"
#include "protocol_private_sau.h"
#include "uart.h"
#include "device.h"

#define IR_RX_BUFFER_SIZE   2500

#define TOPO_TIMEOUT_MS     2000ULL
#define UART_READ_CHUNK     512

extern mu_dev_info mu_info;

static char rx_buf[2500];
static char tx_buf[2500];


extern unsigned short Generate_CRC(char *buf_ptr, int len);
extern void TreeReq(char *buf, int *source_id, int *dest_id);
extern int TreeAck(char *buf, int source_id, int dest_id, unsigned cmd);
extern void DeviceIDLookupReq(char *buf, int *source_id, int *dest_id);
extern int DeviceIDLookupAck(char *buf, int source_id, int dest_id,
                             unsigned cmd);
extern void MainStatReq(char *buf, int *source_id, int *dest_id, short *band);
extern int MainStatAck(char *buf, int source_id, int dest_id, short band,
                       unsigned cmd);
extern void SysStatReq(char *buf, int *source_id, int *dest_id, short *band);
extern int SysStatAck(char *buf, int source_id, int dest_id, short band,
                      unsigned cmd);
extern void PsaStatReq(char *buf, int *source_id, int *dest_id, short *band,
                       short *Chan);
extern int PsaStatAck(char *buf, int source_id, int dest_id, short band,
                      short chan, char cmd);
extern unsigned short swap2(unsigned short sval_in);
extern void UART_Puts(int idx, u8 *buf, int len);
extern int UART_ReturnChar(int idx);
extern void Protocol_Handle_Local_Command(int uart_idx, char *pkt_ptr);
extern int UART_clear(int idx);
extern void resetUartFifo(int branch);
extern void UART_PutChar(int idx, char data);

extern int UART_GetFd(int idx);
extern void TopoAckReceived(uint32_t source_id);
extern void UpdateMuTopology(unsigned char *buf);
extern void UpdateDauTopology(unsigned char *buf);
extern void PrintTopology(void);

static const uint32_t g_uart_device_id[UART_NUM] =
{
    DAU1,
    DAU2,
    DAU3,
    MU,
    SAU_S1,
    SAU_S2,
    SAU_S3,
    SAU_S4
};

static uint64_t get_time_ms(void)
{
    struct timespec ts;

    if (clock_gettime(CLOCK_MONOTONIC, &ts) != 0)
    {
        return 0;
    }

    return ((uint64_t)ts.tv_sec * 1000ULL) +
           ((uint64_t)ts.tv_nsec / 1000000ULL);
}

typedef enum
{
    RX_WAIT_SYNC = 0,
    RX_SOURCE,
    RX_DEST,
    RX_CMD,
    RX_LENGTH,
    RX_PAYLOAD,
    RX_CRC

} rx_state_t;


typedef struct
{
    rx_state_t state;

    uint8_t buf[IR_RX_BUFFER_SIZE];

    int pos;

    int sync_count;

    uint16_t payload_len;

    uint16_t payload_pos;

    uint8_t crc_hi;
    uint8_t crc_lo;

} packet_parser_t;

static packet_parser_t g_parser[UART_NUM + 1];

static struct pollfd g_poll_fds[UART_NUM + 1];

static void ForwardPacketToLMT(char *packet, int len)
{
    if (packet == NULL || len <= 0)
        return;

    UART_Puts(0, (u8 *)packet, len);

}

static uint32_t GetPacketSourceID(const char *packet)
{
    return ((uint32_t)(unsigned char)packet[4])       |
           ((uint32_t)(unsigned char)packet[5] << 8)  |
           ((uint32_t)(unsigned char)packet[6] << 16) |
           ((uint32_t)(unsigned char)packet[7] << 24);
}

static uint32_t GetPacketDestID(const char *packet)
{
    return ((uint32_t)(unsigned char)packet[8])        |
           ((uint32_t)(unsigned char)packet[9] << 8)   |
           ((uint32_t)(unsigned char)packet[10] << 16) |
           ((uint32_t)(unsigned char)packet[11] << 24);
}

static unsigned char GetPacketCmd(const char *packet)
{
    return (unsigned char)packet[12];
}

static void ParserReset(packet_parser_t *p)
{
    if (p == NULL)
        return;

    memset(p, 0, sizeof(*p));

    p->state = RX_WAIT_SYNC;
}

static void ParserInitAll(void)
{
    int i;

    for (i = 1; i <= UART_NUM; i++)
    {
        ParserReset(&g_parser[i]);
    }
}



static uint16_t read_u16_be(const uint8_t *p)
{
    return ((uint16_t)p[0] << 8) |
           ((uint16_t)p[1]);
}


static int ParserCheckCRC(packet_parser_t *p)
{
    uint16_t received_crc;
    uint16_t calculated_crc;

    if (p == NULL)
        return -1;

    /*
     * Packet currently contains:
     *
     *   SYNC      4
     *   Source    4
     *   Dest      4
     *   CMD       1
     *   Length    2
     *   Payload   N
     *
     * Total before CRC = 15 + N
     */
    if (p->pos < 17)
        return -1;

    received_crc =
        ((uint16_t)p->crc_hi << 8) |
        ((uint16_t)p->crc_lo);

    calculated_crc =
        Generate_CRC((char *)&p->buf[4],
                     p->pos - 4);

    /*
     * TopoReq() currently does:
     *
     *     crc = Generate_CRC(...);
     *     crc = swap2(crc);
     *
     * Therefore reverse here before comparison if necessary.
     *
     * If your Generate_CRC() already returns protocol byte order,
     * remove this swap.
     */
    calculated_crc = swap2(calculated_crc);

    if (calculated_crc != received_crc)
    {
        printf("[IR] CRC ERROR: calculated=0x%04X "
               "received=0x%04X len=%d\n",
               calculated_crc,
               received_crc,
               p->pos);

        return -1;
    }

    return 0;
}

static void HandlePacket(int uart_idx, char *packet, int packet_len)
{
    uint32_t source_id;
    uint32_t dest_id;
    unsigned char cmd;

    source_id = GetPacketSourceID(packet);
    dest_id   = GetPacketDestID(packet);
    cmd       = GetPacketCmd(packet);

    if (dest_id == LMT)
    {
        ForwardPacketToLMT(packet, packet_len);
        return;
    }

    if (dest_id == SAU_M)
    {

        if (cmd == TOPO_ACK)
        {
            if (source_id == MU)
            {
                UpdateMuTopology(
                    (unsigned char *)&packet[15]);

                PrintTopology();

                TopoAckReceived(source_id);
            }
            else if (source_id == DAU1 ||
                     source_id == DAU2 ||
                     source_id == DAU3)
            {
                UpdateDauTopology(
                    (unsigned char *)&packet[15]);

                PrintTopology();

                TopoAckReceived(source_id);
            }
        }

        Protocol_Handle_Local_Command(
            uart_idx,
            &packet[4]);

        return;
    }

}

static int ParserFeedByte(packet_parser_t *p,
                          uint8_t ch)
{
    if (p == NULL)
        return -1;


    switch (p->state)
    {
        /* ====================================================
         * Waiting for 4 SYNC bytes
         * ==================================================== */

        case RX_WAIT_SYNC:

            if (ch == SYNC)
            {
                p->buf[p->pos++] = ch;

                p->sync_count++;

                if (p->sync_count == 4)
                {
                    p->state = RX_SOURCE;
                }
            }
            else
            {
                /*
                 * Not SYNC.
                 *
                 * Restart search.
                 */
                p->pos = 0;
                p->sync_count = 0;
            }

            break;


        /* ====================================================
         * Source ID
         * ==================================================== */

        case RX_SOURCE:

            if (p->pos >= IR_RX_BUFFER_SIZE)
                return -1;

            p->buf[p->pos++] = ch;

            if (p->pos == 8)
            {
                p->state = RX_DEST;
            }

            break;


        /* ====================================================
         * Destination ID
         * ==================================================== */

        case RX_DEST:

            if (p->pos >= IR_RX_BUFFER_SIZE)
                return -1;

            p->buf[p->pos++] = ch;

            if (p->pos == 12)
            {
                p->state = RX_CMD;
            }

            break;


        /* ====================================================
         * Command
         * ==================================================== */

        case RX_CMD:

            if (p->pos >= IR_RX_BUFFER_SIZE)
                return -1;

            p->buf[p->pos++] = ch;

            if (p->pos == 13)
            {
                p->state = RX_LENGTH;
            }

            break;


        /* ====================================================
         * Length
         * ==================================================== */

        case RX_LENGTH:

            if (p->pos >= IR_RX_BUFFER_SIZE)
                return -1;

            p->buf[p->pos++] = ch;

            /*
             * Need two bytes:
             *
             * buf[13] = Length High
             * buf[14] = Length Low
             */
            if (p->pos == 15)
            {
                p->payload_len =
                    read_u16_be(&p->buf[13]);

                /*
                 * Protect buffer.
                 *
                 * Packet total:
                 *
                 * 15 + payload + 2 CRC
                 */
                if ((uint32_t)p->payload_len +
                    17 >
                    IR_RX_BUFFER_SIZE)
                {
                    printf("[IR] Packet too large: "
                           "payload=%u\n",
                           p->payload_len);

                    return -1;
                }

                p->payload_pos = 0;

                if (p->payload_len == 0)
                {
                    p->state = RX_CRC;
                }
                else
                {
                    p->state = RX_PAYLOAD;
                }
            }

            break;


        /* ====================================================
         * Payload
         * ==================================================== */

        case RX_PAYLOAD:

            if (p->pos >= IR_RX_BUFFER_SIZE)
                return -1;

            p->buf[p->pos++] = ch;

            p->payload_pos++;

            if (p->payload_pos >= p->payload_len)
            {
                p->state = RX_CRC;
            }

            break;


        /* ====================================================
         * CRC
         * ==================================================== */

        case RX_CRC:

            /*
             * CRC high byte
             */
            if (p->pos >= IR_RX_BUFFER_SIZE)
                return -1;

            p->buf[p->pos++] = ch;

            p->crc_hi = ch;

            /*
             * We need another byte.
             *
             * Use payload_pos as temporary marker is ugly,
             * so determine from packet position.
             */
            if (p->pos == (15 + p->payload_len + 1))
            {
                /*
                 * Still waiting CRC low byte.
                 */
                return 0;
            }

            break;

        default:
            return -1;
    }


    /*
     * Special handling for CRC low byte.
     *
     * Packet size:
     *
     *     15 + payload + 2
     */
    if (p->state == RX_CRC &&
        p->pos == (15 + p->payload_len + 2))
    {
        p->crc_lo = ch;

        /*
         * Check CRC.
         */
        if (ParserCheckCRC(p) != 0)
        {
            return -1;
        }

        return 1;
    }

    return 0;
}


static void HandleUartRx(int uart_idx)
{
    int ch;

    if (uart_idx < 1 || uart_idx > UART_NUM)
        return;


    while (1)
    {
        ch = UART_ReturnChar(uart_idx );

        if (ch < 0)
            break;

        if (ParserFeedByte(&g_parser[uart_idx],
                           (uint8_t)ch) > 0)
        {

            HandlePacket(
                uart_idx ,
                (char *)g_parser[uart_idx].buf,
                g_parser[uart_idx].pos
            );

            /*
             * Reset parser để nhận packet tiếp theo.
             */
            ParserReset(&g_parser[uart_idx]);
        }
    }
}


static int IrServerPollInit(void)
{
    int i;
    int fd;

    for (i = 1; i <= UART_NUM; i++)
    {
        /*
         * UART index in project is 1..8.
         */
        fd = UART_GetFd(i);

        if (fd < 0)
        {
            printf("[IR] ERROR: UART%d invalid fd=%d\n",
                   i,
                   fd);

            return -1;
        }

        g_poll_fds[i].fd = fd;
        g_poll_fds[i].events = POLLIN;
        g_poll_fds[i].revents = 0;

        printf("[IR] UART%d fd=%d device=0x%08X\n",
               i,
               fd,
               g_uart_device_id[i]);
    }

    return 0;
}

static void HandlePollEvents(void)
{
    int i;

    for (i = 1; i <= UART_NUM; i++)
    {
        short revents = g_poll_fds[i].revents;

        if (revents == 0)
            continue;


        /*
         * Invalid FD
         */
        if (revents & POLLNVAL)
        {
            printf("[IR] UART%d POLLNVAL\n",
                   i);

            ParserReset(&g_parser[i]);

            continue;
        }


        /*
         * Error
         */
        if (revents & POLLERR)
        {
            printf("[IR] UART%d POLLERR\n",
                   i);

            ParserReset(&g_parser[i]);
        }


        /*
         * Hangup
         */
        if (revents & POLLHUP)
        {
            printf("[IR] UART%d POLLHUP\n",
                   i);

            ParserReset(&g_parser[i]);
        }


        /*
         * Data available
         */
        if (revents & POLLIN)
        {
            HandleUartRx(i);
        }
    }
}


void IrServerRun(void)
{
    int ret;

    ParserInitAll();


    /*
     * Reset UART state.
     *
     * Keep your existing project behavior.
     */
    for (int i = 1; i <= UART_NUM; i++)
    {
        resetUartFifo(i);
        UART_clear(i);
    }


    /*
     * Initialize poll FD.
     */
    if (IrServerPollInit() != 0)
    {
        printf("[IR] poll initialization failed\n");
        return;
    }


    printf("\n");
    printf("========================================\n");
    printf("       IR SERVER STARTED\n");
    printf("========================================\n");
    printf("UART1 -> DAU1  0x%08X\n", DAU1);
    printf("UART2 -> DAU2  0x%08X\n", DAU2);
    printf("UART3 -> DAU3  0x%08X\n", DAU3);
    printf("UART4 -> MU    0x%08X\n", MU);
    printf("UART5 -> SAU1  0x%08X\n", SAU_S1);
    printf("UART6 -> SAU2  0x%08X\n", SAU_S2);
    printf("UART7 -> SAU3  0x%08X\n", SAU_S3);
    printf("UART8 -> SAU4  0x%08X\n", SAU_S4);
    printf("========================================\n");


    while (1)
    {
        /*
         * 100 ms poll interval.
         *
         * This also determines the maximum timeout
         * detection granularity.
         */
        ret = poll(&g_poll_fds[1],
                   UART_NUM,
                   100);

        if (ret < 0)
        {
            if (errno == EINTR)
            {
                continue;
            }

            perror("[IR] poll");

            break;
        }


        /*
         * Process UART events.
         */
        if (ret > 0)
        {
            HandlePollEvents();
        }


        /*
         * IMPORTANT:
         *
         * Timeout belongs to ir_client.
         *
         * ir_server only receives ACK and calls:
         *
         *     TopoAckReceived()
         *
         * Therefore we DO NOT call CheckTopoTimeout()
         * here.
         */
    }


    printf("[IR] server stopped\n");
}


void *IrServerThread(void *arg)
{
    (void)arg;

    IrServerRun();

    return NULL;
}




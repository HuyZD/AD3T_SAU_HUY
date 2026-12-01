/*
 * ir_client.c
 */
 #include <stdio.h>
 #include <stdint.h>
#include <time.h>
#include "stddefs.h"
#include "genlib.h"
#include "protocol_private_sau.h"
#include "device.h"
#include "uart.h"

#define DAU_BAND 		0
#define TOPO_TIMEOUT_MS 2000

static char ir_tx_buf[2500];
static char rx_buf[2500];
extern mu_dev_info mu_info;


typedef enum
{
    TOPO_IDLE,
    TOPO_WAIT_ACK,
    TOPO_ACK_OK,
    TOPO_TIMEOUT
} topo_state_t;

typedef struct
{
    int uart_idx;

    uint32_t device_id;

    topo_state_t state;

    uint64_t start_time;

} topo_port_t;

static topo_port_t topo_ports[UART_NUM] =
{
    [0] = {UART_CLI, 0,	  TOPO_IDLE, 0},
    [1] = {UART_MU, MU,	  TOPO_IDLE, 0},
    [2] = {UART_SAU_SL1, SAU_S1,   TOPO_IDLE, 0},
    [3] = {UART_SAU_SL2, SAU_S2,   TOPO_IDLE, 0},
    [4] = {UART_SAU_SL3, SAU_S3,   TOPO_IDLE, 0},
    [5] = {UART_SAU_SL4, SAU_S4,     TOPO_IDLE, 0},
    [6] = {UART_DAU_1, DAU1, TOPO_IDLE, 0},
    [7] = {UART_DAU_2, DAU2, TOPO_IDLE, 0},
    [8] = {UART_DAU_3, DAU3, TOPO_IDLE, 0},
    [9] = {UART_MODEM, MODEM, TOPO_IDLE, 0},
    [10] = {UART_MODEM_AT, MODEM_AT, TOPO_IDLE, 0}
};


static uint64_t get_time_ms(void)
{
    struct timespec ts;

    clock_gettime(CLOCK_MONOTONIC, &ts);

    return (uint64_t)ts.tv_sec * 1000ULL +
           (uint64_t)ts.tv_nsec / 1000000ULL;
}

int TopoReq(char *buf, uint32_t source_id, uint32_t dest_id, unsigned cmd)
{
	int len = 0;
	unsigned int 						dlen;
	unsigned short					swap;
	unsigned short 					crc,swap16;

	/* 4-byte Sync */
	for (int i = 0; i < 4; i++)
	        buf[len++] = SYNC;

    /* Source ID (3 byte, Big Endian) */
	buf[len++] = (source_id) & 0xFF;
	buf[len++] = (source_id >> 8) & 0xFF;
	buf[len++] = (source_id >> 16) & 0xFF;
	buf[len++] = (source_id >> 24) & 0xFF;

	/* Dest ID */
	buf[len++] = (dest_id) & 0xFF;
	buf[len++] = (dest_id >> 8) & 0xFF;
	buf[len++] = (dest_id >> 16) & 0xFF;
	buf[len++] = (dest_id >> 24) & 0xFF;

	buf[len++] = cmd;

	/* lengh */
	len+=2;
	dlen = len-15;
	swap = swap2(dlen);
	memcpy((void *)&buf[13], (void *)&swap, 2);
	crc=Generate_CRC((char *)&buf[4],len-4);
	crc = swap2(crc);
	memcpy((void *)&buf[len], (void *)&crc, 2); len+=2;

	return len;
}


void SendTopoReq(void)
{
	uint32_t start_tick = get_time_ms();

    for (int i = 1; i <= UART_DAU_3; i++)
    {
        int len;

        len = TopoReq(ir_tx_buf,
                      SAU_M,
                      topo_ports[i].device_id,
                      TOPO_REQ);

        uartWrites(topo_ports[i].uart_idx,
                  (u8 *)ir_tx_buf,
                  len);
		topo_ports[i].state = TOPO_WAIT_ACK;
		topo_ports[i].start_time = start_tick;	  

        // printf("TopoReq -> UART%d, ID=0x%08X\n",
        //        topo_ports[i].uart_idx,
        //        topo_ports[i].device_id);
    }
}

void CheckTopoTimeout(void)
{
    uint64_t now = get_time_ms();

    for (int i = 1; i <= UART_NUM; i++)
    {
        if (topo_ports[i].state != TOPO_WAIT_ACK)
            continue;

        if ((now - topo_ports[i].start_time) >= TOPO_TIMEOUT_MS)
        {
            topo_ports[i].state = TOPO_TIMEOUT;

            printf("[TOPO] UART%d ID=0x%08X TIMEOUT\n",
                   topo_ports[i].uart_idx,
                   topo_ports[i].device_id);
        }
    }
}

void TopoAckReceived(uint32_t source_id)
{
    for (int i = 1; i <= UART_NUM; i++)
    {
        if (topo_ports[i].device_id == source_id)
        {
            if (topo_ports[i].state == TOPO_WAIT_ACK)
            {
                topo_ports[i].state = TOPO_ACK_OK;

                printf("[TOPO] UART%d ID=0x%08X ACK OK\n",
                       topo_ports[i].uart_idx,
                       topo_ports[i].device_id);
            }

            return;
        }
    }

    printf("[TOPO] Unknown ACK source=0x%08X\n",
           source_id);
}

void TestLoopback()
{
    int len;
    char buf[16];
    UART_TYPE uart_index = UART_DAU_1;
    int index = 0;

    while (true)
    {
        sprintf(buf, "[%d] - AA", index++);
        uartWrites(uart_index, buf, strlen(buf));
        len = uartReads(uart_index, buf, 16);  

        sleep(3);

        if (index > 10)
        {
            index = 0;
        }
    };

}

/* 1. declare extern functions to be used here. 
 * 2. declare extern variables to be used here. 
 */

/* ir_client()
 * 1. reqTopology : request topology for DAU1
 * 2. ackTopology : acknowledge topology from DAU1
 * 3. reqTopology : request topology for DAU2
 * 4. ackTopology : acknowledge topology from DAU2
 * 5. reqTopology : request topology for DAU3
 * 6. ackTopology : acknowledge topology from DAU3
 * 7. reqTopology : request topology for Server(MU)
 * 8. ackTopology : acknowledge topology from Server(MU)
 */
/* 
 */
int isMnoInserted(int id)
{
}
int isMnoPwrOn(int id)
{
}
int isMnoPwrGood(int id)
{
}
int isDnrPwrOn(int id)
{
}
int isDnrPwrGood(int id)
{
}
int isSvrPwrOn(int id)
{
}
int isSvrPwrGood(int id)
{
}


void *TopologyLoop(void *arg)
{
    int				i;
    
    while (true)
    {
        // For DAU1,2,3
        for (i=0;i<3;i++) {
        	if (isMnoInserted(i)) {
        		if (isMnoPwrOn(i)) {
        			if (isMnoPwrGood(i)) {
        				//putPacket();
        				//getPacket();
        			}
        		}
        	}
        }

        // For Donor(DAU0)
        if (isDnrPwrOn(i)) {
        	if (isDnrPwrGood(i)) {
        		//putPacket();
        		//getPacket();
        	}
        }

        // For Server(MU)
        if (isSvrPwrOn(i)) {
        	if (isSvrPwrGood(i)) {
        		//putPacket();
        		//getPacket();
        	}
        }
        // For RU : No need to ask. 
        SendTopoReq();
        
        /* every single sec */
        sleep(20);
    }
}


void TopoThread(void)
{
    pthread_t 	p_thread;
    int 		thr_id;
    char 		msg[] = "Topology thread";

    thr_id = pthread_create(&p_thread, NULL, TopologyLoop, (void *)msg);
    if (thr_id < 0) {
        printf("pthread topology create fail!\n");
        exit(0);
    }
    else {
        pthread_detach(p_thread);
        printf("Topology Task start... [%d]\n", thr_id);
    }
}
#ifndef __UART_H__
#define __UART_H__

#include <stdint.h>
#include "stddefs.h"

typedef enum
{
    //UART_DEV_CLI = 0,         // UART0
    UART_DEV_MU_SAU  = 0,     // UART_MU - UART1
    UART_DEV_DAU = 1,         // UART_DAU - UART2
    UART_DEV_MODEM = 2,       // UART_MODEM - UART4
    UART_DEV_MODEM_AT = 3,    // UART_MODEM_AT - UART5
    UART_DEV_MAX = 4,     
} UART_DEVICE_TYPE;

typedef enum
{
    UART_CLI = 0,             // UART_CLI -> UART0
    UART_MU  = 1,             // UART_MU -> UART1
    UART_SAU_SL1 = 2,         // UART_SAU_1 -> UART1
    UART_SAU_SL2 = 3,         // UART_SAU_1 -> UART1
    UART_SAU_SL3 = 4,         // UART_SAU_1 -> UART1
    UART_SAU_SL4 = 5,         // UART_SAU_1 -> UART1
    
    UART_DAU_1 = 6,           // UART_DAU_1 - UART2
    UART_DAU_2 = 7,           // UART_DAU_1 - UART2
    UART_DAU_3 = 8,           // UART_DAU_1 - UART2
    UART_MODEM = 9,           // UART_MODEM - UART4
    UART_MODEM_AT = 10,       // UART_MODEM_AT - UART5
    UART_NUM = 11,     
} UART_TYPE;



#define CTLC 0x03
#define SYNC 0x16

typedef char UART_DEV_NAME[16];

int init_Uart(void);


int UART_GetFd(UART_TYPE idx);


int uartWrites(UART_TYPE uart_index, u8 *buf, int len);
int uartReads(UART_TYPE uart_index, u8 *buf, int len);

/*
    Read one character from UART
*/
char uartRead(UART_TYPE uart_index);

/*
    Return name of the UART index
*/
char* uartName(UART_TYPE uart_index);

#endif
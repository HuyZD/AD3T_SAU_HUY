#ifndef __UART_H__
#define __UART_H__

#include <stdint.h>
#include "stddefs.h"

#define UART_NUM 8

#define CTLC 0x03
#define SYNC 0x16

int init_Uart(void);
int init_Uart_DEBUG(void);

int UART_GetFd(int idx);

void UART_PutChar(int idx, char data);
void UART_Puts(int idx, u8 *buf, int len);

int UART_ReturnChar(int idx);
int UART_ReturnCharWithBlock(int idx, char *ch);

int UART_empty(int idx);
int UART_clear(int idx);

void resetUartFifo(int branch);

void UART0_PutChar(char data);
void UART0_Puts(u8 *buf, int len);
int UART0_ReturnChar(void);
int UART0_empty(void);

#endif
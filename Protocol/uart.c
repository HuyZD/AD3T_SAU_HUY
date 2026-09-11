#include <stdint.h>
#include "stddefs.h"
#include "uart.h"

/*
0: CLI
1: DAU1
2: DAU2
3: DAU3
4: MU
5: SAU1
6: SAU2
7: SAU3
8: SAU4
*/

static int uart_fd[UART_NUM + 1];

int UART_GetFd(int idx)
{
    if (idx < 1 || idx > UART_NUM)
        return -1;

    return uart_fd[idx];
}

void SendHandler();
void RecvHandler();

int getbytes(char *buf, int cnt) {
  int i;

  for (i = 0; i < cnt; i++) {
    buf[i] = (char)getchar();
  }
  return (i);
}

int getchar(void){

}

int init_Uart(void) {
  
}

void resetUartFifo(int branch) { 

 }


void UART_PutChar(int idx, char data) {

}
  
void UART_Puts(int idx, u8 *buf, int len) {
 
}

int UART_ReturnChar(int idx) {
  int ch;

  return ch;
}

int UART_ReturnCharWithBlock(int idx, char *ch) {
 
  return 1;
}

int UART_empty(int idx) {
 
}

int UART_clear(int idx) {
  
}

int init_Uart_DEBUG(void) {
  
}



void SendHandler() {
 
}


void RecvHandler()
{
   
}

void UART0_PutChar(char data) { 

 }

void UART0_Puts(u8 *buf, int len) {
 
}

int UART0_ReturnChar(void) {
  int ch;

  return ch;
}

int UART0_empty(void) {
 
}

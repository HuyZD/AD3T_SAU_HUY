#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/stat.h>

#include <math.h>
#include "config.h"
#include "genlib.h"
#include "repeater.h"
#include "tbl.h"
#include "fpga.h"
#include "psa.h"
#include "uart.h"

#define UART_REGR_SEL			0x00       // UART selection register

#define VERBOSE  				1

#if VERBOSE
    #define DEBUG_PRINT(...)  printf(__VA_ARGS__)
#else
    #define DEBUG_PRINT(...)  ((void)0)
#endif

typedef enum
{
	UART_UNDEFINED = -1,
	UART_PORT_MU = 0,
	UART_PORT_MNO_0 = 1,
	UART_PORT_MNO_1 = 2,
	UART_PORT_MNO_2 = 3,
	UART_PORT_PVT = 4,
	MAX_UART_PORT = 5
} UART_PORT;

typedef enum
{
	UART_RX = 0,
	UART_TX = 1,
} UART_DIRECTION;


static char *uartPortNames[MAX_UART_PORT] = {"MU", "MNO_0", "MNO_1", "MNO_2", "PVT"};
static char *uartDir[2] = {"RX", "TX"};
/*	
	Enable or disable ATT for the MNO and band
	onoff : true = enable ATT
	        false = disable ATT
*/
static void uartSel(UART_PORT uart_id, UART_DIRECTION dir)
{
	struct psa_struct 	*ppsa;
	uint16_t 			data_val;

	ppsa = getPsaDev();

	// 1) Read the current UART register	
	data_val = FPGA_inw(ppsa->psa_reg_base + UART_REGR_SEL);
	DEBUG_PRINT("current uart regr 0x%x=0x%x \r\n", UART_REGR_SEL, data_val);
	
	if (uart_id == UART_PORT_MU)
	{
		// 2) For MU, set the direction bit	for BIT_8
		if (dir == UART_RX)
		{
			data_val &= ~(1 << 8);  // enable RX
		}
		else
		{
			data_val |= (1 << 8);   // enable TX
		}

		DEBUG_PRINT("%s[%s] => regr 0x%x=0x%x \r\n", uartPortNames[uart_id], uartDir[dir], UART_REGR_SEL, data_val);
		FPGA_outw(ppsa->psa_reg_base + UART_REGR_SEL, data_val);
	}	
	else
	{
		// 3) For MNO and PVT, first set the selection bit.
		data_val &= ~(3 << 9);  // clear bits 9 and 10
		data_val |= ((uart_id - 1) << 9); 
		
		// 4) Then set the direction bit.
		if (dir == UART_RX)
		{
			data_val &= ~(1 << (uart_id + 3));  // enable RX
		}
		else
		{
			data_val |= (1 << (uart_id + 3));   // enable TX
		}

		DEBUG_PRINT("%s[%s] => regr 0x%x=0x%x \r\n", uartPortNames[uart_id], uartDir[dir], UART_REGR_SEL, data_val);
		FPGA_outw(ppsa->psa_reg_base + UART_REGR_SEL, data_val);
	}
}


///////////////////////////////////////////////////////////////////////////////////////////
char *UartHelp[] = {
    "Uart",	
    "-p <uart_port> -d <direction>",
	"",
	"Options:",
	"-p <uart_port>   => select UART port (0:MU, 1:MNO_0, 2:MNO_1, 3:MNO_2, 4:PVT)",
	"-d <direction>   => select direction (0:RX, 1:TX)",
	"",
    "Example:",	
	"uart -p 0 -d 1   => enable TX of MU UART",    
    "",
    0
};

extern int init_Uart(void);
extern int uartWriteStr(UART_TYPE uart_index, u8 *buf, int len);
extern int uartWrites(UART_TYPE uart_index, u8 *buf, int len);

int Uart(int argc, char *argv[])
{
    char 		*arg1;
    int 		opt;	
	UART_PORT		uart_port = UART_UNDEFINED;
	UART_DIRECTION direction = UART_TX;
	
	if (argc < 5) 
	{
		printf("Missing arguments, exiting... use help\n");
		return (0);
	}

	while ((opt=getopt(argc,argv,"p:d:")) != -1) 
	{
        switch (opt) {
            case 'p':					/* UART port */
				uart_port = (UART_PORT) atoi(optarg);		
                break;

            case 'd':					/* Direction */
				direction = (UART_DIRECTION) atoi(optarg);
                break;
     
            default:
                return(0);
        }
    }
       
	if (uart_port >= MAX_UART_PORT)
	{
		printf("Invalid UART port value %d, must be 0, 1, 2, 3, or 4\n", uart_port);
		return (0);
	}
	if (direction >= 2)
	{
		printf("Invalid direction value %d, must be 0 or 1\n", direction);
		return (0);
	}	

	if (uart_port == UART_UNDEFINED)
	{
		printf("Missing UART port value\r\n");
		return (0);
	}

	if (direction == UART_UNDEFINED)
	{
		printf("Missing direction value\r\n");
		return (0);
	}

	// Select UARt port and direction
	uartSel(uart_port, direction);

	// In case of TX, send some test string to the selected UART port
	if (direction == UART_TX)
	{
		char test_str[64];
		UART_TYPE uartType = UART_UNDEFINED;

		// Init UART
		//init_Uart();

		//sprintf(test_str, "%s[%s]_Test\r\n", uartPortNames[uart_port], uartDir[direction]);
		switch (uart_port)
		{
			case UART_PORT_MU:
				uartType = UART_MU;
				break;

			case UART_PORT_MNO_0:
				uartType = UART_DAU_1;
				break;

			case UART_PORT_MNO_1:
				uartType = UART_DAU_2;
				break;

			case UART_PORT_MNO_2:
				uartType = UART_DAU_3;
				break;

			case UART_PORT_PVT:
				uartType = UART_DAU_1;  // to be checked
				break;

			default:
				printf("Invalid UART port %d\n", uart_port);
				return (0);
		}

		//test_str[0] = 0x55;
		test_str[0] = 'a';
		int i = 0;
		while (true)
		{
			uartWrites(uartType, (u8 *)test_str, 1);
			usleep(10000);  // sleep for 100ms
			if (i++ == 1000)
			{
				break;
			}
		}
	}

	return (0);
}


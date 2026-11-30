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


static char *uartPortNames[MAX_UART_PORT] = {"MU", "MNO_0", "MNO_1", "MNO_2", "PVT"};
static char *uartDir[2] = {"RX", "TX"};

/*	
	Enable or disable ATT for the MNO and band
	onoff : true = enable ATT
	        false = disable ATT
*/
void uartSel(UART_PORT uart_id, UART_DIRECTION dir)
{
	struct psa_struct 	*ppsa;
	uint16_t 			data_val;

	ppsa = getPsaDev();

	// 1) Read the current UART register	
	data_val = FPGA_inw(ppsa->psa_reg_base + UART_REGR_SEL);
	DEBUG_PRINT("\r\n[SEL] current uart regr 0x%x=0x%x \r\n", UART_REGR_SEL, data_val);
	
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

		DEBUG_PRINT("[SEL] %s[%s] => regr 0x%x=0x%x \r\n", uartPortNames[uart_id], uartDir[dir], UART_REGR_SEL, data_val);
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

		DEBUG_PRINT("[SEL] %s[%s] => regr 0x%x=0x%x \r\n", uartPortNames[uart_id], uartDir[dir], UART_REGR_SEL, data_val);
		FPGA_outw(ppsa->psa_reg_base + UART_REGR_SEL, data_val);
	}
}


///////////////////////////////////////////////////////////////////////////////////////////
char *UartHelp[] = {
    "Uart",	
    "-p <uart_port> -d <direction> [-t <test_option>] [-x]",
	"",
	"Options:",
	"-p <uart_port>   => select UART port (0:MU, 1:MNO_0, 2:MNO_1, 3:MNO_2, 4:PVT)",
	"-d <direction>   => select direction (0:RX, 1:TX, 2: loopback)",
	"-t <test_option> => specify test option ",
	"                      1: send 0x55 once,",
	"                      2: send 0x55 continously for 10000 times",
	"                      3: send 0x55 endless",
	"-x               => send topology message"
	"",
    "Example:",	
	"uart -p 0 -d 1        => enable TX of MU UART",  
	"uart -p 0 -d 1 -t 1   => enable TX of MU UART and sends 0x55 once", 
    "",
    0
};

extern int init_Uart(void);
extern int uartWriteStr(UART_TYPE uart_index, u8 *buf, int len);
extern int uartWrites(UART_TYPE uart_index, u8 *buf, int len);

#define TOPO_REQ 0xBA

int Uart(int argc, char *argv[])
{
    int 		    opt;	
	UART_PORT		uart_port = UART_UNDEFINED;
	UART_DIRECTION  direction = UART_TX;
	int 	        test_option = 0;
	int             len = 0;
	bool			topoMsg = false;
	
	if (argc < 5) {
		printf("Missing arguments, exiting... use help\n");
		return (0);
	}
	
	if (argc < 5) 
	{
		printf("Missing arguments, exiting... use help\n");
		return (0);
	}

	while ((opt=getopt(argc,argv,"p:d:t:x")) != -1) 
	{
        switch (opt) {
            case 'p':					/* UART port */
				uart_port = (UART_PORT) atoi(optarg);		
                break;

            case 'd':					/* Direction */
				direction = (UART_DIRECTION) atoi(optarg);
                break;

            case 't':					/* Test option */
				test_option = atoi(optarg);
                break;

			case 'x':
				topoMsg = true;
				break;

            default:
				printf("Invalid option '%s'\r\n", opt);
                return(0);
        }
    }
       
	if (uart_port >= MAX_UART_PORT)
	{
		printf("Invalid UART port value %d, must be 0, 1, 2, 3, or 4\n", uart_port);
		return (0);
	}
	if (direction > UART_LOOPBACK)
	{
		printf("Invalid direction value %d, must be >0 and <%d\n", direction, UART_LOOPBACK);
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
	// uartSel(uart_port, direction);

	
	if (test_option > 0)
	{
		char test_str[64];
		char rev_str[64];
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
				uartType = UART_PVT;  
				break;

			default:
				printf("Invalid UART port %d\n", uart_port);
				return (0);
		}

		test_str[0] = 0x55;
		int i = 0;
		int len = 1;
		// test_str[0] = 'a';

		if (topoMsg)
		{
			// Fill the test string with topology message
			len = TopoReq(test_str, DEV_TYPE_SAU, DEV_TYPE_MU, TOPO_REQ);      
		}

		// In case of TX test, 
		if (direction == UART_TX)
		{
			while (true)
			{
				uartWrites(uartType, (u8 *)test_str, len);
				if (test_option == 1)
				{
					break;
				}

				usleep(10000);  // sleep for 100ms
				if (test_option == 2 && i++ == 10000)
				{
					break;
				}
			}
		}
		else if (direction == UART_RX)
		{
			// RX test
			while (true)
			{
				len = uartReads(uartType, (u8 *)test_str, 64);
				
				if (test_option == 1)
				{
					break;
				}

				
				if (i++ == 10000)
				{
					break;
				}
			}
		}
		else
		{
			// Loopback test

			while (true)
			{
				uartWrites(uartType, (u8 *)test_str, len);
				uartReads(uartType, (u8 *)rev_str, 64);
				if (test_option == 1)
				{
					break;
				}

				printf("\r\n");

				sleep(2);  // sleep for 2s
				if (test_option == 2 && i++ == 10000)
				{
					break;
				}
			}

		}
	}

	return (0);
}


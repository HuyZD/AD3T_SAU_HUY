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

// PWM register from PSA register map
int pwm_regr[MAX_UART_PORT] = { 0x26, 0x1E, 0x20, 0x22, 0x26};

static char *uartPortNames[MAX_UART_PORT] = {"MU", "MNO_0", "MNO_1", "MNO_2", "PVT"};

/*	
	Write PWM value to register
*/
static void uartPwmSet(UART_PORT uart_id, uint16_t val)
{
	struct psa_struct 	*ppsa;
	uint16_t			dac;

	ppsa = getPsaDev();

	// calculate DAC value
	dac = (uint16_t) ((val * 65535) / 3300);

	// Write
	DEBUG_PRINT("%s => val =%d, write dac = %d\r\n", uartPortNames[uart_id], val, dac);
	FPGA_outw(ppsa->psa_reg_base + pwm_regr[uart_id], dac);
}

/*	
	Read PWM value from register
*/
static void uartPwmGet(UART_PORT uart_id)
{
	struct psa_struct 	*ppsa;
	uint16_t			dac;
	uint16_t			val;

	ppsa = getPsaDev();

	// Read DAC value
	dac = FPGA_inw(ppsa->psa_reg_base + pwm_regr[uart_id]);

	// Calculate value
	val = (dac * 3300)/65535;


	// calculate DAC value
	dac = (val * 65535) / 3300;
	DEBUG_PRINT("%s => read dac=%d, val = %d\r\n", uartPortNames[uart_id], dac, val);
}


///////////////////////////////////////////////////////////////////////////////////////////
char *UartPwmHelp[] = {
    "UartPwm : Set/Get PWM for reading UART from coax cable",	
    "[get/set] -p <uart_port> -v <value>",
	"",
	"Options:",
	"-p <uart_port>   => select UART port (0:MU, 1:MNO_0, 2:MNO_1, 3:MNO_2, 4:PVT)",
	"-v <value>       => set value ",
	"",
    "Example:",	
	"uartpwm get -p 0         => get PWM value for MU",  
	"uartpwm set -p 0 -v 100  => set PWM value for MU to 100", 
    "",
    0
};



int UartPwm(int argc, char *argv[])
{
    int 		    opt;	
	UART_PORT		uart_port = UART_UNDEFINED;
	int            val = 0;
	int 	        test_option = 0;
	int             len = 0;
	char 	     	*arg1;
	
	if (argc < 3) {
		printf("Missing arguments, exiting... use help\n");
		return (0);
	}

	arg1 = argv[1];

    /*
     * Start getopt() after the command.
     */
    optind = 2;

	while ((opt=getopt(argc,argv,"p:v:")) != -1) 
	{
        switch (opt) {
            case 'p':					/* UART port */
				uart_port = (UART_PORT) atoi(optarg);		
                break;

            case 'v':					/* Direction */				
				val = (int) atoi(optarg);				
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

	if (uart_port == UART_UNDEFINED)
	{
		printf("Missing UART port value\r\n");
		return (0);
	}

	if (strcmp(arg1, "get") == 0)
	{
		uartPwmGet(uart_port);
	}
	else if (strcmp(arg1, "set") == 0)
	{
		printf("set 1\r\n");
		uartPwmSet(uart_port, val);
	}

	return (0);
}


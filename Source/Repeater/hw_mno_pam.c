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

// AD3T MNO PAM exists only for UL, not for DL

#define UART_REGR_SEL			0x28       // PSA ATT_ONOFF register

	typedef enum
{
	BAND_UNDEFINED = -1,
	BAND_700_12 = 0,    // UL Center frequency 707,5 Mhz
	BAND_700_13 = 1,	// UL Center frequency 782 Mhz
	BAND_800 = 2,
	BAND_1700 = 3,
	BAND_2100 = 4,
	BAND_MAX  = 5
} BAND_ID;

static char *bandType[BAND_MAX] = {"700-12M", "700-13M", "800M", "1.7G", "2.1G"};


/*	
	Enable or disable ATT for the MNO and band
	onoff : true = enable ATT
	        false = disable ATT
*/
static void pamOnOff(MNO_TYPE mno, BAND_ID band, bool onoff)
{
	struct psa_struct 	*ppsa;
	uint16_t 			data_val;

	ppsa = getPsaDev();

	// 1) Read the current ATT On/Off register	
	data_val = FPGA_inw(ppsa->psa_reg_base + UART_REGR_SEL);
	//printf("current att onoff regr 0x%x=0x%x \r\n", ATT_REGR_ONOFF, data_val);

	// 3) Set on/off
	//    On register 0x28, 0 means enabled and 1 means disabled
	if (onoff)
	{
		data_val &= ~(1 << (band + 5 * mno));  // enable ATT
	}
	else
	{
		data_val |= (1 << (band + 5 * mno));   // disable ATT
	}
	
	//printf("new att onoff regr 0x%x=0x%x \r\n", ATT_REGR_ONOFF, data_val);
	FPGA_outw(ppsa->psa_reg_base + UART_REGR_SEL, data_val);

	printf("done !\r\n");
}


///////////////////////////////////////////////////////////////////////////////////////////
char *PamHelp[] = {
    "Pam",	
    "[on/off] -m <mno> -b <band>",
	"",
    "Example:",	
	"pam on -m 0 -b 0          => enable AMP of MNO 0 band 0",
    "pam off -m 0 -b 0         => disable AMP of MNO 0 band 0",
    "",
    0
};

int 
Pam(int argc, char *argv[])
{
    char 		*arg1;
    int 		opt;	
	MNO_TYPE	mno = MNO_UNDEFINED;
	BAND_ID     band = BAND_UNDEFINED;
	int         att;
	bool        onoff;
	
    if (argc < 6) {
        printf("Missing arguments, exiting... use help\n");
        return (0);
    }

	arg1 = argv[1];

    /*
     * Start getopt() after the command.
     */
    optind = 2;

    while ((opt=getopt(argc,argv,"m:b:")) != -1) {
        switch (opt) {
            case 'm':					/* MNO */
				mno =  (MNO_TYPE) atoi(optarg); //(MNO_TYPE)strtoul(optarg,0,0);
                break;

            case 'b':					/* Band  	*/
				band = (BAND_ID)strtoul(optarg,0,0);
                break;
     
            default:
                return(0);
        }
    }
       
	if (mno >= MAX_MNO)
	{
		printf("Invalid MNO value %d, must be 0, 1, or 2\n", mno);
		return (0);
	}

	if (mno == MNO_UNDEFINED)
	{
		printf("Missing MNO value\r\n");
		return (0);
	}

	if (band >= BAND_MAX)
	{
		printf("Invalid BAND value %d, must be 0, 1, 2, 3, or 4\n", band);
		return (0);
	}

	if (band == BAND_UNDEFINED)
	{
		printf("Missing BAND value\r\n");
		return (0);
	}


	if (strcmp(arg1, "on") == 0 || strcmp(arg1, "off") == 0) 
	{
		onoff = (strcmp(arg1, "on") == 0) ? true : false;
		pamOnOff(mno, band, onoff);
	}
	else
	{
		printf("Invalid operation %s\r\n", arg1);
		return (0);
	}

	return (0);
}


#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <stdint.h>
#include "stddefs.h"

#include <math.h>
#include "config.h"
#include "genlib.h"
#include "repeater.h"
#include "tbl.h"
#include "fpga.h"
#include "psa.h"


// AD3T MNO ATT exists only for DL, not for UL

#define	ATT_REGR_CTL			0x02       // PSA control register
#define	ATT_REGR_SEL			0x04       // PSA ATT_SEL register

#define ATT_REGR_ONOFF			0x28       // PSA ATT_ONOFF register


typedef enum
{
	BAND_UNDEFINED = -1,
	BAND_700 = 0,
	BAND_800 = 1,
	BAND_1700 = 2,
	BAND_2100 = 3,
	BAND_MAX  = 4
} BAND_ID;

static char *bandType[BAND_MAX] = {"700M", "800M", "1.7G", "2.1G"};

static uint8_t ATT_REGR_DATA[MAX_MNO][2] = {
	{ 0x08, 0x0A },      // MNO_0
	{ 0x0c, 0x0E },      // MNO_1
	{ 0x10, 0x12 },      // MNO_2      
};

static uint8_t ATT_CTRL_BIT[MAX_MNO] = {  0x01, 0x02, 0x04 };

/*
	Set ATT value for the MNO and band (ATT value is 5 bits, max value is 63)
*/
static void setAtt(MNO_TYPE mno, BAND_ID band, uchar att)
{
    struct psa_struct 	*ppsa;
	uint8_t 			regr_data;
	uint16_t			data_val;
	uint16_t			orig_sel_val;
	uint16_t			orig_ctrl_val;
	uint16_t			temp_sel_val;
	uint16_t			temp_val;
	
    ppsa = getPsaDev();
	
	// in ATT, 2 means 1 db 
	att = att * 2;

	// ATT value is 5 bit so the max value is 63
	if (att > 63)
	{
		att = 63;
		printf("Warning: Set ATT to maximum as 31.5 db\r\n");
	}

	// 1) Read the current ATT data value for the MNO
	regr_data = ATT_REGR_DATA[mno][band/2];
	data_val = FPGA_inw(ppsa->psa_reg_base + regr_data);
	//printf("att mno=%d band=%d[%s] att=%d, MNO_ATT_DATA register 0x%x=0x%x \r\n", mno, band, bandType[band], att, regr_data, data_val);
	
	// 2) Create new ATT data value for the MNO
	// Due to AD3T SAU register map, band 0 and 2 will use first byte (bit0 - bit7)
	// and 1 and 3 will use second byte (bit8 - 15)
	if (band % 2 == 0)
	{
		// Band 0 and 2
		data_val &= (data_val & 0xFFC0);  // clear the first 6 bits
		data_val |= (att & 0x3F);
	}
	else
	{
		// Band 1 and 3
		data_val &= (data_val & 0xC0FF);  // clear the last 6 bits
		data_val |=  (att & 0x3F) <<  8;
	}

	// 3) Write new data value to ATT data register
	//printf("write new ATT regr=0x%x val=0x%x\r\n", regr_data, data_val);
	FPGA_outw(ppsa->psa_reg_base + regr_data, data_val);

	data_val = FPGA_inw(ppsa->psa_reg_base + regr_data);
	//printf("read new ATT value regr=0x%x val=0x%x\r\n", regr_data, data_val);
	
	// 4) Read the current value of ATT_SEL register and
	// set current ATT_SEL register for MNO but keep ATT_SEL for other MNOs
	orig_sel_val = FPGA_inw(ppsa->psa_reg_base + ATT_REGR_SEL);	
	//printf("read current SEL regr=0x%x val=0x%x\r\n", ATT_REGR_SEL, orig_sel_val);
	if (mno == MNO0)
	{
		temp_sel_val = (orig_sel_val & 0xFFF0);
	}
	else if (mno == MNO1)
	{
		temp_sel_val = (orig_sel_val & 0xFF0F);
	}
	else if (mno == MNO2)
	{
		temp_sel_val = (orig_sel_val & 0xF0FF);
	}	

	// Set ATT_SEL register for the MNO
	temp_sel_val |= (band << 4 * mno);

	// 5) Write ATT_SEL register
	//printf("write new SEL regr=0x%x val=0x%x\r\n", ATT_REGR_SEL, temp_sel_val);
	FPGA_outw(ppsa->psa_reg_base + ATT_REGR_SEL, temp_sel_val);

	// 6) Read current CTRL register and set ATT_CTRL bit for MNO and clear DONE bit
	temp_val = FPGA_inw(ppsa->psa_reg_base + ATT_REGR_CTL);
	//printf("read current CTRL regr=0x%x val=0x%x\r\n", ATT_REGR_CTL, temp_val);
	temp_val |= (1 << mno);              // set ATT_CTRL bit for MNO
	//temp_val &= ~(1 << (mno + 5));       // clear DONE bit for MNO

	// 7) Write ATT_CTRL with INIT = 1 for the MNO
	//printf("write new CTRL regr=0x%x val=0x%x\r\n", ATT_REGR_CTL, temp_val);
	FPGA_outw(ppsa->psa_reg_base + ATT_REGR_CTL, temp_val);

	// 8) Wait until done
	for (int i = 0; i < 16; i++)
	{
		temp_val = FPGA_inw(ppsa->psa_reg_base + ATT_REGR_CTL);
		if (temp_val & (1 << (mno + 5)))
		{
			break;
		}
	}

	// 9) Reset to original ATT SEL
	//FPGA_outw(ppsa->psa_reg_base + ATT_REGR_SEL, orig_sel_val);

	// 10) Reset to original CTRL by clear INIT bit
	orig_ctrl_val &= (0 << mno);
	FPGA_outw(ppsa->psa_reg_base + ATT_REGR_CTL, orig_ctrl_val);
	printf("done (mno=%d band=%d[%s] MNO_ATT_DATA register 0x%x, val=%d)\r\n", mno, band, bandType[band], regr_data, (int) (att/2)); 
}

/*	
	Get ATT value for the MNO and band 
*/
static void getAtt(MNO_TYPE mno, BAND_ID band)
{
    struct psa_struct 	*ppsa;
	uint8_t 			regr_data;
	uint16_t			data_val;
		
    ppsa = getPsaDev();

	regr_data = ATT_REGR_DATA[mno][band/2];
	data_val = FPGA_inw(ppsa->psa_reg_base + regr_data);
	//printf("reg val (0x%x)\r\n",  data_val);

	// Due to AD3T SAU register map, band 0 and 2 will use first byte (bit0 - bit7)
	// and 1 and 3 will use second byte (bit8 - 15)
	if (band % 2 == 0)
	{
		// Band 0 and 2
		data_val &= (data_val & 0x003F);
	}
	else
	{
		// Band 1 and 3
		data_val = (data_val & 0x3F00) >> 8;
	}

	// 2 means 1 db, so we need to divide the value
	data_val = (int) (data_val/2);
	printf("===> %d db (0x%x)\r\n", data_val, data_val);

	printf("(mno=%d band=%d[%s] MNO_ATT_DATA register 0x%x)\r\n", mno, band, bandType[band], regr_data);
}

///////////////////////////////////////////////////////////////////////////////////////////
char *AttHelp[] = {
    "Att",	
    "[get/set] -m <mno> -b <band> -v <value in db>",
	"",
    "Example:",
	"att get -m 0 -b 0         => get att of MNO 0 band 0",
    "att set -m 0 -b 0 -v 30   => set att of MNO 0 band 0 to 30 ",
    "",
    0
};

int 
Att(int argc, char *argv[])
{
    char 		*arg1;
    int 		opt;
	int 		val = -1;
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

    while ((opt=getopt(argc,argv,"m:b:v:")) != -1) {
        switch (opt) {
            case 'm':					/* MNO */
				mno =  (MNO_TYPE) atoi(optarg); //(MNO_TYPE)strtoul(optarg,0,0);
                break;

            case 'b':					/* Band  	*/
				band = (BAND_ID)strtoul(optarg,0,0);
                break;

            case 'v':					/* ATT value */
				val = (int)strtoul(optarg,0,0);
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
		printf("Invalid BAND value %d, must be 0, 1, 2, or 3\n", band);
		return (0);
	}

	if (band == BAND_UNDEFINED)
	{
		printf("Missing BAND value\r\n");
		return (0);
	}

	if (strcmp(arg1, "get") == 0) 
	{
		getAtt(mno, band);
	}
    else if (strcmp(arg1, "set") == 0) 
	{			
		if (val == -1)
		{
			printf("Missing ATT value\r\n");
			return (0);
		}

		setAtt(mno, band, val);	
	}
	else
	{
		printf("Invalid operation %s\r\n", arg1);
		return (0);
	}

	return (0);
}


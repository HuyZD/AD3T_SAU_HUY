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


// AD3T MNO ATT exists only for DL, not for UL

#define	ATT_REGR_CTL			0x02       // PSA control register
#define	ATT_REGR_SEL			0x04       // PSA ATT_SEL register

#define ATT_SEL_VAL				0x0F

typedef enum
{
	MNO_0 = 0,
	MNO_1 = 1,
	MNO_2 = 2,
	MAX_MNO = 3
} MNO_ID;

typedef enum
{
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


static void setAtt(MNO_ID mno, BAND_ID band, uchar att)
{
    struct psa_struct 	*ppsa;
	uint8_t 			regr_data;
	uint16_t			data_val;
	uint16_t			orig_sel_val;
	uint16_t			orig_ctrl_val;
	uint16_t			temp_sel_val;
	uint16_t			temp_val;
	
	printf("att mno=%d band=%d[%s] att =%d\r\n", mno, band, bandType[band], att);

    ppsa = getPsaDev();
	
	// ATT value is 5 bit so the max value is 63
	if (att > 63)
	{
		att = 63;
	}

	// 1) Read the current ATT data value for the MNO
	regr_data = ATT_REGR_DATA[MAX_MNO][band/2];
	data_val = FPGA_inw(ppsa->psa_reg_base + regr_data);
	printf("read current ATT regr=0x%x val=0x%x\r\n", regr_data, data_val);
	
	// 2) Create new ATT data value for the MNO
	// Due to AD3T SAU register map, band 0 and 2 will use first byte (bit0 - bit7)
	// and 1 and 3 will use second byte (bit8 - 15)
	if (band/2 == 0)
	{
		// Band 0 and 1
		data_val = (data_val & 0xFF00) | (att & 0xFF);
	}
	else
	{
		// Band 2 and 3
		data_val =  (data_val & 0x00FF) | ((att & 0xFF) << 8);
	}

	// 3) Write new data value to ATT data register
	printf("write new ATT regr=0x%x val=0x%x\r\n", regr_data, data_val);
	FPGA_outw(ppsa->psa_reg_base + regr_data, data_val);
	
	// 4) Read the current value of ATT_SEL register and
	// clear ATT_SEL register for MNO but keep ATT_SEL for other MNOs
	orig_sel_val = FPGA_inw(ppsa->psa_reg_base + ATT_REGR_SEL);
	printf("read current SEL regr=0x%x val=0x%x\r\n", ATT_REGR_SEL, orig_sel_val);
	if (mno == MNO_0)
	{
		temp_sel_val = (orig_sel_val & 0xFFF0);
	}
	else if (mno == MNO_1)
	{
		temp_sel_val = (orig_sel_val & 0xFF0F);
	}
	else if (mno == MNO_2)
	{
		temp_sel_val = (orig_sel_val & 0xF0FF);
	}

	// 5) Write ATT_SEL register
	printf("write new SEL regr=0x%x val=0x%x\r\n", ATT_REGR_SEL, temp_sel_val);
	FPGA_outw(ppsa->psa_reg_base + ATT_REGR_SEL, temp_sel_val);

	// 6) Read current CTRL register and set ATT_CTRL bit for MNO and clear DONE bit
	temp_val = FPGA_inw(ppsa->psa_reg_base + ATT_REGR_CTL);
	printf("read current CTRL regr=0x%x val=0x%x\r\n", ATT_REGR_CTL, temp_val);
	temp_val |= (1 << mno);
	temp_val &= (0 << (mno + 5));

	// 7) Write ATT_CTRL with INIT = 1 for the MNO
	printf("write new CTRL regr=0x%x val=0x%x\r\n", ATT_REGR_CTL, temp_val);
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
	FPGA_outw(ppsa->psa_reg_base + ATT_REGR_SEL, orig_sel_val);

	// 10) Reset to original CTRL by clear INIT bit
	orig_ctrl_val &= (0 << mno);
	FPGA_outw(ppsa->psa_reg_base + ATT_REGR_CTL, orig_ctrl_val);
}


///////////////////////////////////////////////////////////////////////////////////////////
char *AttHelp[] = {
    "Att",
    "[get/set] -[mbv:]",
    "",
    "Operations:",
    "att [get/set] -m <mno> -b <band> -v <value>",
	"",
    "Example:",
	"att get -m 0 -b 0         => get att of MNO 0 band 0",
    "att set -m 0 -b 0 -v 30   => set att of MNO 0 band 0 to 30 ",
    "",
    "NOTE: none",
    0
};

int 
Att(int argc, char *argv[])
{
    char 					*arg1,*arg2;
    int 					opt;
	int 					val;
	int						downup=0,path=0;
	int						sel=0;
	struct repeater_struct 	*prpt;

	MNO_ID		mno;
	BAND_ID     band;
	int         att;
	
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
				mno =  (MNO_ID) atoi(optarg); //(MNO_ID)strtoul(optarg,0,0);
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
       
	if (strcmp(arg1, "get") == 0) 
	{
	}
    else if (strcmp(arg1, "set") == 0) 
	{
		printf("set att mno=%d band=%d[%s] att =%d\r\n", mno, band, bandType[band], val);
		setAtt(mno, band, val);	
	}

	return (0);
}


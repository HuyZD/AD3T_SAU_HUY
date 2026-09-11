#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <linux/spi/spidev.h>
#include "genlib.h"
#include "stddefs.h"
#include "psa.h"
#include "cli.h"
#include "adc_blk.h"
#include "fpga.h"

#define	NUM_ADC			2

static int CurrentDev = 0;
static char *AdcName[NUM_ADC] = {"ADS4246-160MSPS","ADS4246-160MSPS"};

struct adc_struct adc[NUM_ADC];
	
struct adc_struct *getAdcDev(int id)
{
	return (&adc[id]);
}

//void init_adc(void) 
int init_adc(void) 
{
	int status = 0;
	int i;
	int ret[2] = {0,};
	for (i=0;i<NUM_ADC;i++) {
		adc[i].adc_name = AdcName[i];
		adc[i].adc_id = i;

		ret[i] = init_ads4246(&adc[i]);
	}
	status = ret[0] + ret[1];
	if((ret[0] + ret[1]) == 2) status = 1;
	
//	printf("0 init_adc [%d][%d]:[%d]\n",ret[0],ret[1],status);
	return status;
};

int run_adc(void) 
{
	//int i;
	//
	//for (i=0;i<NUM_ADC;i++) {
	//		adc[i].rxAdc(&adc[i]);
	//}	
	return adc[0].rxAdc(&adc[0]);
};

char *AdcHelp[] = {                                                       
	"ADS4246",
	"[application_info]",
	0,                                                                    
};                                                                            

int
Adc(int argc, char *argv[])
{                                                                             
    char 			*arg1;
    char			*arg2;
    int 			opt;
	int 			i;
	int 			val=0;

    while((opt=getopt(argc,argv,"v:")) != -1) {
        switch (opt) {
            //case 'v':
            //	val = (int)strtoul(optarg,0,0);
            //    break;
            default:
                return(0);
        }
    }

    arg1 = argv[optind];
    arg2 = argv[optind+1];
	if (strcmp(arg1, "init") == 0) {
		if (strcmp(arg2, "all") == 0) {
			for (i=0;i<NUM_ADC;i++) {
				adc[i].init_adc(&adc[i],1);
			}
		}
		else {
			adc[CurrentDev].init_adc(&adc[CurrentDev],1);
		}
	}
	else if (strcmp(arg1, "dev") == 0) {
        int tmpdev;
        if (argc == 3) {
            tmpdev = atoi(argv[2]);
            if (tmpdev < NUM_ADC) {
                CurrentDev = tmpdev;
			}
            printf("Subsequent ADC ops apply to dev %d\n",CurrentDev);
        }
        else 
            printf("Current ADC dev: %d\n",CurrentDev);
	}
	else if (strcmp(arg1, "reg") == 0) {
		if (strcmp(arg2, "all") == 0) {
			for (i=0;i<NUM_ADC;i++) {
				adc[i].showRegInfo(&adc[i]);
			}
		}
		else {
			adc[CurrentDev].showRegInfo(&adc[CurrentDev]);
		}
	}
	else if (strcmp(arg1, "info") == 0) {
		adc[CurrentDev].showAdcInfo(&adc[CurrentDev]);
	}
	else if (strcmp(arg1, "reset") == 0) {
		adc[CurrentDev].reset_adc(&adc[CurrentDev]);
	}
    //else if (!strcmp(arg1,"gain0")) {
	//}
    //else if (!strcmp(arg1,"test")) {
	//	if (strcmp(arg2, "on") == 0) {
	//		setAdcOutMode(0x8);
	//	}
	//	else if (strcmp(arg2, "off") == 0) {
	//		setAdcOutMode(0x0);
	//	}
	//}
    //else if (!strcmp(arg1,"dcb")) {
	//	if (strcmp(arg2, "on") == 0) {
	//		dcb_on(1);
	//	}
	//	else if (strcmp(arg2, "off") == 0) {
	//		dcb_on(0);
	//	}
	//}
    else if (!strcmp(arg1,"psc")) {
		ushort adc_data[4];
		if (strcmp(arg2, "+") == 0) {
			val = adc[CurrentDev].setClkPsc(&adc[CurrentDev],1,adc_data);
			printf("PSC Value[%3d] = 0x%04x:0x%04x:0x%04x:0x%04x\n", val,adc_data[0],adc_data[1],adc_data[2],adc_data[3]);
		}
		else if (strcmp(arg2, "-") == 0) {
			val = adc[CurrentDev].setClkPsc(&adc[CurrentDev],0,adc_data);
			printf("PSC Value[%3d] = 0x%04x:0x%04x:0x%04x:0x%04x\n", val,adc_data[0],adc_data[1],adc_data[2],adc_data[3]);
		}
    }
	//else {
	//	showAdcReg();
	//}

    return(CMD_SUCCESS);
}

//#endif

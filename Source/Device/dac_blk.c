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
#include "dac_blk.h"
#include "fpga.h"

#define	NUM_DAC			1

static int CurrentDev = 0;
static char *DacName[NUM_DAC] = {"DAC3484"};

struct dac_struct dac[NUM_DAC];

//void init_dac(void) 
int init_dac(void) 
{
	int i;
	
	int status = 0;
	int ret[2] = {0,};
	for (i=0;i<NUM_DAC;i++) {
		dac[i].dac_name = DacName[i];
		dac[i].dac_id = i;

		ret[i]= init_dac3484(&dac[i]);
	}

	status = ret[0];
//	printf("0 init_dac [%d][%d]:[%d]\n",ret[0],ret[1],status);
	return status;
};
char *DacHelp[] = {
    "DAC",
    "-[c:] -[v:] -[p:]",
    "",
    "Options:",
    "-c channel  specifiy fa 1 ~ 4",
    "-v value    specifiy value",
    "-p port     gpio port number",
    "",
    "Operations:",
    "argv[1] : help, adc, dac, lmk, pl_conf, gpio, temp",
    "argv[2] : info, rd, wd, auto_wd, set, clear, get, free",
    "NOTE: none",
    0
};

int 
Dac(int argc, char *argv[])
{
    char *arg1, *arg2, *arg3, *arg4, *pl_name;
	int argv_3, argv_4;
	int ret;
    int opt; 
    int val=0;
    int rval=0;
	int port=0;
	unsigned int	temp;
	int	i;

    if (argc < 2) {
        printf("No arguments, exiting... use help\n");
		//title_Info();
        return(0);
    }

    while((opt=getopt(argc,argv,"v:p:fr")) != -1) {
        switch (opt) {;
            case 'p':					/* Port Number */
				port = (int)strtoul(optarg,0,0);
                break;
            case 'v':
            	val = (int)strtoul(optarg,0,0);
                break;
            default:				
				//free_Memory(); //munmap
                return(0);
        }
    }
    
    arg1 = argv[optind];
    arg2 = argv[optind+1];  
    
	usleep(100 * 1000); 
	
	if (strcmp(arg1, "init") == 0) {
		if (strcmp(arg2, "all") == 0) {
			for (i=0;i<NUM_DAC;i++) {
				dac[i].init_dac(&dac[i],1);
			}
		}
		else {
			dac[CurrentDev].init_dac(&dac[CurrentDev],1);
		}
	}
	else if (strcmp(arg1, "reset") == 0) {
		if(arg2) {
			if (strcmp(arg2, "on") == 0) {
				DAC_RESET(ON);
			}
			else if (strcmp(arg2, "off") == 0) {
				DAC_RESET(OFF);
			}
		}
	}
	else if (strcmp(arg1, "reg") == 0) {
		if (strcmp(arg2, "all") == 0) {
			for (i=0;i<NUM_DAC;i++) {
				dac[i].showRegInfo(&dac[i]);
			}
		}
		else {
			dac[CurrentDev].showRegInfo(&dac[CurrentDev]);
		}
	}	
	//else if (strcmp(arg1, "dac") == 0) {
	//	if(arg2!=NULL) {
    //
	//		//init_PSR();
	//		//usleep(100 * 1000); 
	//		
	//		if (strcmp(arg2, "reg") == 0) {
	//			showDacReg();
	//		}
	//		else if (strcmp(arg2, "reset") == 0) {
	//			arg3 = argv[optind+2];
    //
	//			if (strcmp(arg3, "on") == 0) {
	//				DAC_RESET(ON);
	//			}
	//			else if (strcmp(arg3, "off") == 0) {
	//				DAC_RESET(OFF);
	//			}				
	//		}			
	//		else if (strcmp(arg2, "tx") == 0) {
	//			arg3 = argv[optind+2];
	//		
	//			if (strcmp(arg3, "on") == 0) {
	//				DAC_TXEN(ON);
	//			}
	//			else if (strcmp(arg3, "off") == 0) {
	//				DAC_TXEN(OFF);
	//			}				
	//		}			
	//		else if (strcmp(arg2, "sleep") == 0) {
	//			arg3 = argv[optind+2];
	//		
	//			if (strcmp(arg3, "on") == 0) {
	//				DAC_SLEEP(ON);
	//			}
	//			else if (strcmp(arg3, "off") == 0) {
	//				DAC_SLEEP(OFF);
	//			}				
	//		}			
	//		else if (strcmp(arg2, "clk") == 0) {
	//			arg3 = argv[optind+2];
	//		
	//			if (strcmp(arg3, "on") == 0) {
	//				ATT_CLK(ON);
	//			}
	//			else if (strcmp(arg3, "off") == 0) {
	//				ATT_CLK(OFF);
	//			}				
	//		}			
    //
	//	}		
	//}
    //else if (strcmp(arg1, "reg") == 0) {
	//	if(arg2!=NULL) {
	//		if (strcmp(arg2, "md") == 0 && argc == 5) {
	//			argv_3 = strtoul(argv[3], NULL, 16);
	//			argv_4 = strtoul(argv[4], NULL, 16);
    //
	//			api_memInit((unsigned int)argv_3);
	//			usleep(10*1000);
	//			api_memDisp(mVirtAddr, (unsigned int)argv_4);
	//		}
	//		else if (strcmp(arg2, "mw") == 0 && argc == 5) {
	//			argv_3 = strtoul(argv[3], NULL, 16);
	//			argv_4 = strtoul(argv[4], NULL, 16);
    //
	//			api_memInit((unsigned int)argv_3);
	//			usleep(10*1000);
	//			api_memWrite(mVirtAddr, (unsigned int)argv_4);
	//		}			
	//	}	
    //}
	
    return(rval);
}
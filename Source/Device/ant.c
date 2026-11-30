#include <stdio.h>
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>

#include <stdlib.h>
#include <string.h>
//#include <sys/fcntl.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/time.h>

#include <sys/types.h>
#include <sys/stat.h>
#include <sys/signal.h>
#include <sys/poll.h>

#include <sys/wait.h>
#include <pthread.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#include <net/if.h>
#include "config.h"
//#include "genlib.h"
#include "fpga.h"
#include "ics.h"

#if INCLUDE_ICS
static int CurrentBand = 0;
static int CurrentSB = 0;
static int verbose = 0;	

static void showPwrInfo(struct lte_struct *pdev, uchar path, int verbose);
static void showIsoInfo(struct lte_struct *pdev, int verbose);
static void showGainInfo(struct lte_struct *pdev, uchar path, int verbose);

static char *onoff[2] = {"On","Off"};

short hi[100],hq[100];


/* showRegInfo()
 * To read internal fpga register contents with the size specified by reg_size
 */
void showRegInfo(const char *desc[], unsigned int reg_base, unsigned int reg_size)
{
    int i;
	 
    for (i=0;i<reg_size;i++) {
    	if (i%8 == 0) {
    		printf("0x%04X: ", (reg_base+i*2));
    		//printf("0x%08X: ", (reg_base+i*4));
    	}

	    printf("%04x ", *((unsigned short *)(reg_base+i*2)));
	    //printf("%08x ", *((unsigned int *)(reg_base+i*4)));

    	if (i%8 == 7) {
    		printf("\n");
    	}
    }
}

char *DnrHelp[] = {
    "Dnr Dac",
    "-[c:] -[v:] -[p:]",
    "",
    "Options:",
    "-a address  specifiy register address 0~?? ",
    "-v value    specifiy value",
    "-p path     fwd or rvs path",
    "",
    "Operations:",
    "ics init",
    "ics reg",
    "",
    "NOTE: none",
    0
};

int 
Dnr(int argc, char *argv[])
{
    char 				*arg1,*arg2;
    int 				opt;
    int 				rval=0;
	int 				val=0;
	struct psa_struct 	*pdev;
	static int 			dac = 0x8000;

    //if (argc < 2) {
    //    printf("No arguments, exiting... use help\n");
    //    return(0);
    //}

	pdev = getPsaDev();

    while((opt=getopt(argc,argv,"v:")) != -1) {
        switch (opt) {
            case 'v':
            	val = (int)strtoul(optarg,0,0);
                break;
            default:
                return(0);
        }
    }
    
    arg1 = argv[optind];
    arg2 = argv[optind+1];
    
    if (strcmp(arg1, "pwr") == 0) {
		if (arg2 && strcmp(arg2, "on") == 0) {
			//pdev->dnr_onoff[path] = 1;					
			//setDnrPwrOnOff(pdev,path,pdev->alc_onoff[path]);
		}
		else if (arg2 && strcmp(arg2, "off") == 0) {
			//pdev->dnr_onoff[path] = 0;					
			//setDnrPwrOnOff(pdev,path,pdev->alc_onoff[path]);
		}
	}
	else if (strcmp(arg1, "pwm") == 0) {
		if (arg2 && strcmp(arg2, "set") == 0) {
			setPwmDac((unsigned short)val);
		}
		else if (arg2 && strcmp(arg2, "+") == 0) {
			dac += 0x1000;
			setPwmDac(dac);
		}
		else if (arg2 && strcmp(arg2, "-") == 0) {
			dac -= 0x1000;
			setPwmDac(dac);
		}
		printf("PWM DAC = 0x%04X\n",getPwmDac());
	}
	else if (strcmp(arg1, "info") == 0) {
	}
    return(rval);
}

char *SvrHelp[] = {
    "Svr Dac",
    "-[c:] -[v:] -[p:]",
    "",
    "Options:",
    "-a address  specifiy register address 0~?? ",
    "-v value    specifiy value",
    "-p path     fwd or rvs path",
    "",
    "Operations:",
    "ics init",
    "ics reg",
    "",
    "NOTE: none",
    0
};

int 
Svr(int argc, char *argv[])
{
    char 				*arg1,*arg2;
    int 				opt;
    int 				rval=0;
	int 				val=0;
	struct psa_struct 	*pdev;
	static int 			dac = 0x8000;

    //if (argc < 2) {
    //    printf("No arguments, exiting... use help\n");
    //    return(0);
    //}

	pdev = getPsaDev();

    while((opt=getopt(argc,argv,"v:")) != -1) {
        switch (opt) {
            case 'v':
            	val = (int)strtoul(optarg,0,0);
                break;
            default:
                return(0);
        }
    }
    
    arg1 = argv[optind];
    arg2 = argv[optind+1];
    
    if (strcmp(arg1, "pwr") == 0) {
		if (arg2 && strcmp(arg2, "on") == 0) {
			//pdev->dnr_onoff[path] = 1;					
			//setDnrPwrOnOff(pdev,path,pdev->alc_onoff[path]);
		}
		else if (arg2 && strcmp(arg2, "off") == 0) {
			//pdev->dnr_onoff[path] = 0;					
			//setDnrPwrOnOff(pdev,path,pdev->alc_onoff[path]);
		}
	}
	else if (strcmp(arg1, "pwm") == 0) {
		if (arg2 && strcmp(arg2, "set") == 0) {
			setPwmDac((unsigned short)val);
		}
		else if (arg2 && strcmp(arg2, "+") == 0) {
			dac += 0x1000;
			setPwmDac(dac);
		}
		else if (arg2 && strcmp(arg2, "-") == 0) {
			dac -= 0x1000;
			setPwmDac(dac);
		}
		printf("PWM DAC = 0x%04X\n",getPwmDac());
	}
	else if (strcmp(arg1, "info") == 0) {
	}
    return(rval);
}

#endif

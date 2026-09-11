#include <stdio.h>
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>

#include <stdlib.h>
#include <string.h>
#include <sys/fcntl.h>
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
#include "fpga.h"
#include "plmn.h"
//#include "genlib.h"

#define	VERBOSE_ALL		0xFFFF
#define	VERBOSE_ALC		0x0001
#define	VERBOSE_ATT		0x0004

static char *onoff[2] = {"On","Off"};
static char *band_name[3] = {"800M","1.7G","2.1G"};
static char *fir_bw[4] = {"5M","10M","15M","20M"};

static void showBandInfo(struct plmn_struct *pdev)
{
	printf("%10s"," ");
	printf("%26s|","---------------------------");
	printf("\n");
	printf("%10s","band");
	printf("  %21s    |\n",band_name[getPlmnBandSel(pdev,0)]);
}

static void showFirInfo(struct plmn_struct *pdev)
{
	printf("%10s"," ");
	printf("%26s|","---------------------------");
	printf("\n");
	printf("%10s","fir bw");
	printf("  %21s    |\n",fir_bw[getPlmnFirSel(pdev,0)]);
}

static void show4gPlmnInfo(struct plmn_struct *pdev, int verbose)
{
	int i;
	char buf[32];

	if (verbose == VERBOSE_ALL) {
		printf("%10s"," ");
		printf("%26s|","---------------------------");
		printf("\n");
	}
	if (verbose & VERBOSE_ALC) {
		printf("%10s","PSS Status");
		printf("%21s|",showfloat(buf,getPlmn4gPssStatus(pdev)));
		printf("\n");
	}
	if (verbose & VERBOSE_ALC) {
		printf("%10s","SSS Status");
		printf("%21s|",showfloat(buf,getPlmn4gSssStatus(pdev)));
		printf("\n");
	}
	if (verbose & VERBOSE_ALC) {
		printf("%10s","MIB Status");
		printf("%21s|",showfloat(buf,getPlmn4gMibStatus(pdev)));
		printf("\n");
	}
	if (verbose & VERBOSE_ALC) {
		printf("%10s","CFI Status");
		printf("%21s|",showfloat(buf,getPlmn4gCfiStatus(pdev)));
		printf("\n");
	}
	if (verbose & VERBOSE_ALC) {
		printf("%10s","SCH Status");
		printf("%21s|",showfloat(buf,getPlmn4gSchStatus(pdev)));
		printf("\n");
	}
	if (verbose & VERBOSE_ALC) {
		printf("%10s","DCI Status");
		printf("%21s|",showfloat(buf,getPlmn4gDciStatus(pdev)));
		printf("\n");
	}
	if (verbose & VERBOSE_ALC) {
		printf("%10s","CRS PWR");
		printf("%21s|",showfloat(buf,getPlmn4gCrsPwr(pdev)));
		printf("\n");
	}
	if (verbose & VERBOSE_ALC) {
		printf("%10s","NI PWR");
		printf("%21s|",showfloat(buf,getPlmn4gNiPwr(pdev)));
		printf("\n");
	}
	if (verbose & VERBOSE_ALC) {
		printf("%10s","RSSI");
		printf("%21s|",showfloat(buf,getPlmn4gRssi(pdev)));
		printf("\n");
	}
	if (verbose & VERBOSE_ALC) {
		printf("%10s","SIB1 DATA");
		printf("%21s|",showfloat(buf,getPlmn4gSib1Data(pdev)));
		printf("\n");
	}
}

static void showGainInfo(struct plmn_struct *pdev, int verbose)
{
	int i;
	char buf[32];

	//if (!isLteBandAlive(pdev)) {
	//	return;
	//}

	if (verbose == VERBOSE_ALL) {
		printf("%10s"," ");
		printf("%26s|","---------------------------");
		printf("\n");
	}
	if (verbose & VERBOSE_ALC) {
		printf("%10s","alc setp");
		printf("%12s |", getPlmnAlcOnOff(pdev) ? onoff[0]:onoff[1]);
		printf("  %s dB |",showfloat(buf,getPlmnAlcSetp(pdev)));
		printf("\n");
	}
	if (verbose & VERBOSE_ALC) {
		printf("%10s","alc gain");
		printf("  %21s dB |",showfloat(buf,getPlmnAlcGain(pdev)));
		printf("\n");
	}
	if (verbose & VERBOSE_ALC) {
		printf("%10s"," ");
		printf("%26s|","---------------------------");
		printf("\n");

		printf("%10s","Power");
		for (i=0;i<1;i++) {
			printf("%12s |","Peak");
			printf("%12s |","RMS");
		}
		printf("\n");
		printf("%10s","ddc");
		printf("  %s dBm|",showfloat(buf,getPlmnDdcPk(pdev)));
		printf("  %s dBm|",showfloat(buf,getPlmnDdcPwr(pdev)));
		printf("\n");

		printf("%10s","fir");
		printf("  %s dBm|",showfloat(buf,getPlmnFirPk(pdev)));
		printf("  %s dBm|",showfloat(buf,getPlmnFirPwr(pdev)));
		printf("\n");

		printf("%10s","att");
		printf("  %s dBm|",showfloat(buf,getPlmnAttPk(pdev)));
		printf("  %s dBm|",showfloat(buf,getPlmnAttPwr(pdev)));
		printf("\n");

		printf("%10s","alc");
		printf("  %s dBm|",showfloat(buf,getPlmnAlcPk(pdev)));
		printf("  %s dBm|",showfloat(buf,getPlmnAlcPwr(pdev)));
		printf("\n");
	}
	if (verbose == VERBOSE_ALL) {
		printf("%10s"," ");
		printf("%26s|","---------------------------");
		printf("\n");
	}
	if (verbose & VERBOSE_ATT) {
		printf("%10s","att 800M");
		printf("  %21s dB |\n",showfloat(buf,getPlmnAttGain(pdev, BAND0)));
		printf("%10s","att 1.7G");
		printf("  %21s dB |\n",showfloat(buf,getPlmnAttGain(pdev, BAND1)));
		printf("%10s","att 2.1G");
		printf("  %21s dB |\n",showfloat(buf,getPlmnAttGain(pdev, BAND2)));
	}
}

/* showRegInfo()
 * To read internal fpga register contents with the size specified by reg_size
 */
static void showRegInfo(const char *desc[], unsigned int reg_base, unsigned int reg_size)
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

char *PlmnHelp[] = {
    "Plmn",
    "-[c:] -[v:] -[p:]",
    "",
    "Options:",
    "-v value    specifiy value",
    "",
    "Operations:",
    "dev, on, off, fa, coe, atn, alc, info, reg",
    "NOTE: none",
    0
};

int bandflag = 0;
int plmnband = 0;
u8 plmnbw = 0;

extern int flagPLMNDecodeAutomatic;
int 
Plmn(int argc, char *argv[])
{
    char *arg1,*arg2;
    int opt;
    int rval=0, index = 0, temp = 0, numCellDetected = 0;
	int idx,val=0,band=0;
    unsigned int ioaddr;
    unsigned int iodata;
	
	struct plmn_struct *pdev;

	int ival,fval;
	char buf[32];
	
	pdev = getPlmnDev();
	
    if (argc < 2) {
        printf("No arguments, exiting... use help\n");
        return(0);
    }

	optind = 1;

    while((opt=getopt(argc,argv,"v:b:c:du")) != -1) {
        switch (opt) {
            case 'v':
            	val = (int)strtoul(optarg,0,0);
                break;
            case 'b':
            	band = (int)strtoul(optarg,0,0);
                break;
            default:
                return(0);
        }
    }
    
    arg1 = argv[optind];
    arg2 = argv[optind+1];
    
    if (arg1==NULL) {
        printf("No arguments, exiting... use help!\n");
        return ;
    }    
    
	if (strcmp(arg1, "init") == 0) {		
		init_plmn();
		bandflag = 0;
	}
	else if(strcmp(arg1, "reg")== 0) {
		showRegInfo(0/*reg_desc*/,pdev->plmn_reg_base,pdev->plmn_reg_size);
	}
	else if (strcmp(arg1, "on") == 0) {
   	    setPlmnOnOff(pdev,1);
    }
	else if (strcmp(arg1, "off") == 0) {
   	    setPlmnOnOff(pdev,0);
    }

    else if (strcmp(arg1, "bw") == 0) {
		plmnbw = (short)val;
		printf("Current bw : %s\n",plmnbw);
	}
    else if (strcmp(arg1, "band") == 0) {
        int tmpdev;
        if (argc == 3) {
            tmpdev = atoi(argv[2]);
            if (tmpdev < MAX_BAND) {
				pdev->band_sel = (short)tmpdev;
				setPlmnBandSel(pdev,pdev->band_sel);
				bandflag = 1;
				plmnband = pdev->band_sel;
			}
            printf("Subsequent PLMN ops apply to Band[%s]\n",band_name[pdev->band_sel]);
        }
       	else {
       	     printf("Current Band : %s\n",band_name[pdev->band_sel]);
		}
	}
    else if (strcmp(arg1, "fir") == 0) {
		if (arg2 && strcmp(arg2, "set") == 0) {
			pdev->fir_sel = (short)val;
			setPlmnFirSel(pdev,val);
		}
		showFirInfo(pdev);
	}
    else if (strcmp(arg1, "fc") == 0) {
		static int step = 100;
		if (arg2 && strcmp(arg2, "set") == 0) {
			pdev->fc = val;
			setPlmnFreqCenter(pdev, pdev->fc);
		}
		else if (arg2 && strcmp(arg2, "+") == 0) {
			pdev->fc += step;
			setPlmnFreqCenter(pdev, pdev->fc);
		}
		else if (arg2 && strcmp(arg2, "-") == 0) {
			pdev->fc -= step;
			setPlmnFreqCenter(pdev, pdev->fc);
		}
		else if (arg2 && strcmp(arg2, "step") == 0) {
			step = val;
		}
		else if (arg2 && strcmp(arg2, "ram") == 0) {
    		int	i, ram_base, ram_size;
    		
    		ram_base = pdev->plmn_nco_base;
    		ram_size = pdev->plmn_nco_size;
    		for (i=0;i<2048;i++) {
    			if (i%8 == 0) {
    				printf("0x%08X: ", (ram_base+i*4));
    			}
    		
			    printf("%08x ", FPGA_inl(ram_base+i*4));
    		
    			if (i%8 == 7) {
    				printf("\n");
    			}
    		}
		}
		printf("fco : [%d][%d]\n",step,pdev->fc);
	}
    else if (strcmp(arg1, "att") == 0) {
		if (arg2 && strcmp(arg2, "set") == 0) {
			pdev->att_gain[band] = (short)val;
			setPlmnAttGain(pdev,band,val);
		}
		else if (arg2 && strcmp(arg2, "all") == 0) {
			pdev->att_gain[BAND0] = (short)val;
			setPlmnAttGain(pdev,BAND0,pdev->att_gain[BAND0]);
			pdev->att_gain[BAND1] = (short)val;
			setPlmnAttGain(pdev,BAND1,pdev->att_gain[BAND1]);
			pdev->att_gain[BAND2] = (short)val;
			setPlmnAttGain(pdev,BAND2,pdev->att_gain[BAND2]);
		}
		showGainInfo(pdev,VERBOSE_ATT);
    }
    else if (strcmp(arg1, "alc") == 0) {
		if (arg2 && strcmp(arg2, "on") == 0) {
			pdev->alc_onoff = 1;					
			setPlmnAlcOnOff(pdev,pdev->alc_onoff);
		}
		else if (arg2 && strcmp(arg2, "off") == 0) {
			pdev->alc_onoff = 0;					
			setPlmnAlcOnOff(pdev,pdev->alc_onoff);
		}
		else if (arg2 && strcmp(arg2, "set") == 0) {
			pdev->alc_setp = (short)val;
			setPlmnAlcSetp(pdev,val);
		}
		showGainInfo(pdev,VERBOSE_ALC);
	}
	else if(strcmp(arg1, "info")== 0) {
		printf("DFE Information..!!\n");
		showBandInfo(pdev);
		showFirInfo(pdev);
		showGainInfo(pdev,VERBOSE_ALL);
		printf("PLMN Information..!!\n");
	}
	else if(strcmp(arg1, "4gAuto")== 0) {
		flagPLMNDecodeAutomatic = 1;
		printf("4G PLMN Decode Automatic Mode..!!\n");
	}
	else if(strcmp(arg1, "4gManual")== 0) {
		flagPLMNDecodeAutomatic = 0;
		printf("4G PLMN Decode Manually Mode..!!\n");
	}
	else if(strcmp(arg1, "log")== 0) {
		PLMN_LOG_DEBGUG = val;
		printf("PLMN Decode Log Mode: %d!!\n",val);
	}
	else if(strcmp(arg1, "4g")== 0) {
		printf("4G PLMN Information..!!\n");
		// show4gPlmnInfo(pdev,VERBOSE_ALL);
		// runPlmn4gCellsearch(pdev,0);
		printf("Decode SIB1 for CellId[%d]..!!\n",val);
		runPlmn4gSib1(pdev,val); //val: CellId, cli: plmn -v 368 4g
	

		/****** loop test for counter detected *****/
		// numCellDetected = 0;
		// for(index = 0; index < 100; index++)
		// {
		// 	sleep(0.1);
		// 	temp = runPlmn4gCellsearch(pdev);
		// 	if(temp > 0)
		// 		numCellDetected++;
		// }
		// printf("Total Time detected all 3Cells 4G successfully: %d/100 \n", numCellDetected);
		/****************************************/
	}
	else if(strcmp(arg1, "4gPci")== 0) {
		printf("4G Cell Search Information..!!\n");
		// show4gPlmnInfo(pdev,VERBOSE_ALL);
		runPlmn4gCellsearch(pdev,0);
		// printf("Decode SIB1 for CellId[%d]..!!\n",val);
		// runPlmn4gSib1(pdev,val); //val: CellId, cli: plmn -v 368 4g
	}
	else if(strcmp(arg1, "5g")== 0) {
		printf("5G PLMN Information..!!\n");
		// show4gPlmnInfo(pdev,VERBOSE_ALL);
		runPlmn5gCellsearch(pdev,0,0);

		/****** loop test for counter detected *****/
		// numCellDetected = 0;
		// for(index = 0; index < 100; index++)
		// {
		// 	sleep(0.1);
		// 	temp = runPlmn5gCellsearch(pdev);
		// 	if(temp > 0)
		// 	{
		// 		numCellDetected++;
		// 	}
		// }
		// printf("Total Time detected all 3Cells 5G successfully: %d/100 \n", numCellDetected);
		/****************************************/
	}
	
    return(rval);
}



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

void findCoePeak(struct lte_struct *pdev, uchar path)
{
	unsigned int ioaddr;
	unsigned int iodata;
	int i,j;
	int numb_tap;
	int unit_tap,offset;
	int real,imag;
	int	max=0,idx=0;
	int pwr;
	
	offset = getLteOffset(pdev);
	numb_tap = getLteNumbTap(pdev);
	unit_tap = getLteUnitTap(pdev);
	
	ioaddr = pdev->coe_reg_base;
    for (i=0;i<numb_tap;i++) {
        for (j=0;j<unit_tap;j++) {  
            iodata = FPGA_inl(ioaddr | ((i*offset+j)<<2));
			real = (iodata & 0xffff);
			real = (real & 0x8000) ? (real | 0xffff0000) : (real & 0xffff);
			imag = (iodata >> 16) & 0xffff;
			imag = (imag & 0x8000) ? (imag | 0xffff0000) : (imag & 0xffff);
        	pwr = real*real+imag*imag;
        	if (pwr > max) {
        		max = pwr;
        		idx = i*unit_tap+j;
        	}
        	hi[i*unit_tap+j]=real;
        	hq[i*unit_tap+j]=imag;
        }
    }
    max = (hi[idx-1]*hi[idx-1]+hq[idx-1]*hq[idx-1]) - (hi[idx+1]*hi[idx+1]+hq[idx+1]*hq[idx+1]);
    if (max > 0) {
    	/* + �����̸� ����*/
    }
    else if (max < 0) {
    	/* - �����̸� ����*/
    }
    printf("%02d>> [%6d,%6d][%6d,%6d][%6d,%6d] (%d)\n",idx,hi[idx-1],hq[idx-1],hi[idx],hq[idx],hi[idx+1],hq[idx+1],max);
} 

static void showCoeInfo(struct lte_struct *pdev, uchar path)
{
	unsigned int ioaddr;
	unsigned int iodata;
	int i,j,k;
	int numb_tap;
	int unit_tap,offset;
	int real,imag;
	
	offset = getLteOffset(pdev)+1;
	numb_tap = getLteNumbTap(pdev)+1;
	unit_tap = getLteUnitTap(pdev)+1;
	
	printf("OFFSET   : %2d\n",offset);
	printf("NUMB_TAP : %2d\n",numb_tap);
	printf("UNIT_TAP : %2d\n",unit_tap);
	
	printf("\n%5s"," ");
	printf("%s\n","|<--Downlink->|<---Uplink-->|\n");
    for (i=0;i<numb_tap;i++) {
        for (j=0;j<unit_tap;j++) {  
        	printf("%4d |",i*unit_tap+j);
        	for (k=0;k<2;k++) {  
				ioaddr = pdev->coe_reg_base[k];

            	iodata = FPGA_inl(ioaddr + ((i*unit_tap+j)<<2));
				real = (iodata & 0xffff);
				real = (real & 0x8000) ? (real | 0xffff0000) : (real & 0xffff);
				imag = (iodata >> 16) & 0xffff;
				imag = (imag & 0x8000) ? (imag | 0xffff0000) : (imag & 0xffff);
				if (real) {
					printf("%6d ",real);
				}
				else {
					printf("%6s ","-");
				}
				if (imag) {
					printf("%6d|",imag);
				}
				else {
					printf("%6s|","-");
				}
			}
			printf("\n");
        }   
    }
	printf("\n");
}   

static void showFaLvl(void)
{
//	struct lte_struct *pdev;
//	char buf[32];
//
//	printf("\n%10s","FaLvl");
//	printf("%11s %d|","level");
//	printf("\n");
//	pdev = getLteDev(0);
//	printf("%10s","sb1 lvl");
//	printf("  %s dBm|",showfloat(buf,getLteFaThrLvl(pdev, DL)));
//	printf("  %s dBm|",showfloat(buf,getLteFaThrLvl(pdev, UL)));
//	printf("\n");
//	
//	pdev = getLteDev(1);
//	printf("%10s","sb2 lvl");
//	printf("  %s dBm|",showfloat(buf,getLteFaThrLvl(pdev, DL)));
//	printf("  %s dBm|",showfloat(buf,getLteFaThrLvl(pdev, UL)));
//	printf("\n");
//	
//	pdev = getLteDev(2);
//	printf("%10s","sb3 lvl");
//	printf("  %s dBm|",showfloat(buf,getLteFaThrLvl(pdev, DL)));
//	printf("  %s dBm|",showfloat(buf,getLteFaThrLvl(pdev, UL)));
//	printf("\n");
}

static void showPwrInfo(struct lte_struct *pdev, uchar path, int verbose)
{
	unsigned int i;
	char buf[32];

	if (!isLteBandAlive(pdev)) {
		return;
	}
	
	if (verbose) {
		printf("\n%10s","Power");
		for (i=0;i<1;i++) {
			printf("%12s |","RMS");
			printf("%12s |","Peak");
		}
		printf("\n");
        
		printf("%10s","adc");
		printf("  %s dBm|",showfloat(buf,getLteAdcPwr(path)));
		printf("\n");

		printf("%10s","ddc");
		printf("  %s dBm|",showfloat(buf,getLteDdcPwr(pdev, path)));
		printf("  %s dBm|",showfloat(buf,getLteDdcPk(pdev, path)));
		printf("\n");
		
		printf("%10s","lms");
		printf("  %s dBm|",showfloat(buf,getLteLmsPwr(pdev, path)));
		printf("  %s dBm|",showfloat(buf,getLteLmsPk(pdev, path)));
		printf("\n");
     
		printf("%10s","att");
		printf("  %s dBm|",showfloat(buf,getLteAttPwr(pdev, path)));
		printf("  %s dBm|",showfloat(buf,getLteAttPk(pdev, path)));
		printf("\n");

		printf("%10s","alc");
		printf("  %s dBm|",showfloat(buf,getLteAlcPwr(pdev, path)));
		printf("  %s dBm|",showfloat(buf,getLteAlcPk(pdev, path)));
		printf("\n");

		//printf("%10s","lim");
		//printf("  %s dBm|",showfloat(buf,getLteLimPwr(pdev, path)));
		//printf("  %s dBm|",showfloat(buf,getLteLimPk(pdev, path)));
		//printf("\n");

		printf("%10s","fbk");
		printf("  %s dBm|",showfloat(buf,getLteAgcPwr(pdev, path)));
		printf("  %s dBm|",showfloat(buf,getLteAgcPk(pdev, path)));
		printf("\n");
	}
}

static void showIsoInfo(struct lte_struct *pdev, int verbose)
{
	char buf[32];
	
	if (!isLteBandAlive(pdev)) {
		return;
	}

	if (verbose) {
		printf("\n%10s","Isolation");
		printf("  %s dB |",showfloat(buf,getLteIso(pdev)));
		printf("\n");
	}
}

static void showGainInfo(struct lte_struct *pdev, uchar path, int verbose)
{
	char buf[32];

	if (!isLteBandAlive(pdev)) {
		return;
	}

	if (verbose) {
		printf("\n");
		printf("%10s","alc");
		printf("  %s dB |",showfloat(buf,getLteAlcGain(pdev, path)));
		printf("\n");
		//printf("%10s","man");
		//printf("  %s dB |",showfloat(buf,getLteManGain(pdev, path)));
		//printf("\n");
		//printf("%10s","ref");
		//printf("  %s dB |",showfloat(buf,getLteRefGain(pdev, path)));
		//printf("\n");
		printf("%10s","att");
		printf("  %s dB |",showfloat(buf,getLteAttGain(pdev, path)));
		printf("\n");
		printf("%10s","usr");
		printf("  %s dB |",showfloat(buf,getLteUsrGain(pdev, path)));
		printf("\n");
		//printf("%10s","lim");
		//printf("  %s dB |",showfloat(buf,getLteLimGain(pdev, path)));
		//printf("\n");
		//printf("%10s","ilc");
		//printf("  %s dB |",showfloat(buf,getLteIlcGain(pdev, path)));
		//printf("\n");
		printf("%10s","xth");
		printf("  %s dB |",showfloat(buf,getLteIlcXth(pdev, path)));
		printf("\n");
		printf("%10s","tatt");
		printf("  %s dB |",showfloat(buf,getLteIlcTatt(pdev, path)));
		printf("\n");
		printf("%10s","setp");
		printf("  %s dB |",showfloat(buf,getLteIlcSetp(pdev, path)));
		printf("\n");
	}
}

static void showPwrInfoTot(struct lte_struct *pdev)
{
	unsigned int i;
	char buf[64];

	if (!isLteBandAlive(pdev)) {
		return;
	}
	
	if (1) {
		printf("%10s"," ");
		printf("%26s|","---------------------------");
		printf("%26s|","---------------------------");
		printf("\n");
    	
		printf("%10s"," ");
		printf("%26s |","DownLink");
		printf("%26s |","UpLink");
		printf("\n");
    	
		printf("%10s"," ");
		printf("%26s|","---------------------------");
		printf("%26s|","---------------------------");
		printf("\n");
    	
		printf("%10s","Power");
		for (i=0;i<2;i++) {
			printf("%12s |","Peak");
			printf("%12s |","RMS");
		}
		printf("\n");
    	
		printf("%10s"," ");
		printf("%26s|","---------------------------");
		printf("%26s|","---------------------------");
		printf("\n");
    	
		printf("%10s","adj");
		printf("  %21s dBm|",showfloat(buf,getLteAdjPwr(pdev, DL)));
		printf("  %21s dBm|",showfloat(buf,getLteAdjPwr(pdev, UL)));
		printf("\n");
    	
		printf("%10s","ddc");      
		printf("  %s dBm|",showfloat(buf,getLteDdcPk(pdev, DL)));
		printf("  %s dBm|",showfloat(buf,getLteDdcPwr(pdev, DL)));
		printf("  %s dBm|",showfloat(buf,getLteDdcPk(pdev, UL)));
		printf("  %s dBm|",showfloat(buf,getLteDdcPwr(pdev, UL)));
		printf("\n");
		
		printf("%10s","lms");
		printf("  %s dBm|",showfloat(buf,getLteLmsPk(pdev, DL)));
		printf("  %s dBm|",showfloat(buf,getLteLmsPwr(pdev, DL)));
		printf("  %s dBm|",showfloat(buf,getLteLmsPk(pdev, UL)));
		printf("  %s dBm|",showfloat(buf,getLteLmsPwr(pdev, UL)));
		printf("\n");
    	
		printf("%10s","att");
		printf("  %s dBm|",showfloat(buf,getLteAttPk(pdev, DL)));
		printf("  %s dBm|",showfloat(buf,getLteAttPwr(pdev, DL)));
		printf("  %s dBm|",showfloat(buf,getLteAttPk(pdev, UL)));
		printf("  %s dBm|",showfloat(buf,getLteAttPwr(pdev, UL)));
		printf("\n");
    	
		printf("%10s","alc");
		printf("  %s dBm|",showfloat(buf,getLteAlcPk(pdev, DL)));
		printf("  %s dBm|",showfloat(buf,getLteAlcPwr(pdev, DL)));
		printf("  %s dBm|",showfloat(buf,getLteAlcPk(pdev, UL)));
		printf("  %s dBm|",showfloat(buf,getLteAlcPwr(pdev, UL)));
		printf("\n");

		printf("%10s","papr");
		printf("                %s dBm|",showfloat(buf,getLtePapr(pdev,DL)));
		printf("                %s dBm|",showfloat(buf,getLtePapr(pdev,UL)));
		printf("\n");

#if 0
		printf("%10s","papr");
		printf("%14s"," ");
		printf("  %s dB |",showfloat(buf,getLtePapr(pdev,DL)));
		printf("\n");
#endif

		
	}
}
static void showIsoInfoTot(struct lte_struct *pdev)
{
	char buf[32];
	
	if (!isLteBandAlive(pdev)) {
		return;
	}

	printf("%10s"," ");
	printf("%26s|","---------------------------");
	printf("%26s|","---------------------------");
	printf("\n");
    
	printf("%10s","err");
	printf("%14s"," ");
	printf("  %s dBm|",showfloat(buf,getLteErrPwr(pdev, DL)));
	printf("\n");
	/* Iso = 10*log(Ref-Err/Err) */
	printf("%10s","fbk");
	printf("%14s"," ");
	printf("  %s dBm|",showfloat(buf,getLteFbkPwr(pdev, DL)));
	printf("\n");
	printf("%10s","fir");
	printf("%14s"," ");
	printf("  %s dBm|",showfloat(buf,getLteLmsPwr(pdev, DL)));
	printf("\n");
	printf("%10s","isolation");
	printf("%14s"," ");
	printf("  %s dB |",showfloat(buf,getLteIso(pdev)));
	printf("\n");
#if 0
	printf("%10s","papr");
	printf("%14s"," ");
	printf("  %s dB |",showfloat(buf,getLtePapr(pdev,DL)));
	printf("\n");
#endif
}

#define	VERBOSE_ALL		0xFFFF
#define	VERBOSE_ALC		0x0001
#define	VERBOSE_AGC		0x0002
#define	VERBOSE_ATT		0x0004
#define	VERBOSE_USR		0x0008
#define	VERBOSE_LIM		0x0010
#define	VERBOSE_ILC		0x0020
#define	VERBOSE_FCO		0x0040
#define	VERBOSE_DAC		0x0080

static void showCfgInfoTot(struct lte_struct *pdev, int verbose)
{
//	char buf[32];
//	
//	if (!isLteBandAlive(pdev)) {
//		return;
//	}
//	if (pdev->band_info.type == 't') {
//	}
//	else {
//		if (verbose == VERBOSE_ALL) {
//			printf("%10s"," ");
//			printf("%26s|","---------------------------");
//			printf("%26s|","---------------------------");
//			printf("\n");
//		}
//		if (verbose & VERBOSE_FCO) {
//			printf("%10s","freq offs");
//			//printf("  %21s Mhz|",showfloat(buf,getLteFcoType(pdev)));
//			//printf("  %21s Mhz|",showfloat(buf,getLteFcoType(pdev)));
//			printf("\n");
//		}
//		if (verbose & VERBOSE_DAC) {
//			printf("%10s","dac out");
//			printf("%26s |", getLteDacOnOff(pdev,DL) ? onoff[0]:onoff[1]);
//			printf("%26s |", getLteDacOnOff(pdev,UL) ? onoff[0]:onoff[1]);
//			printf("\n");
//		}
//	}
}

static void showGainInfoTot(struct lte_struct *pdev, int verbose)
{
	int i;
	char buf[32];

	if (!isLteBandAlive(pdev)) {
		return;
	}

	if (verbose == VERBOSE_ALL) {
		printf("%10s"," ");
		printf("%26s|","---------------------------");
		printf("%26s|","---------------------------");
		printf("\n");
	}
	if (verbose & VERBOSE_ALC) {
		printf("%10s","alc setp");
		printf("%12s |", getLteAlcOnOff(pdev,DL) ? onoff[0]:onoff[1]);
		printf("  %s dB |",showfloat(buf,getLteAlcSetp(pdev, DL)));
		printf("%12s |", getLteAlcOnOff(pdev,UL) ? onoff[0]:onoff[1]);
		printf("  %s dB |",showfloat(buf,getLteAlcSetp(pdev, UL)));
		printf("\n");
	}
	//if (verbose & VERBOSE_AGC) {
	//	printf("%10s","agc setp");
	//	printf("%12s |", getLteAgcOnOff(pdev,DL) ? onoff[0]:onoff[1]);
	//	printf("  %s dB |",showfloat(buf,getLteManSetp(pdev, DL)));
	//	printf("%12s |", getLteAgcOnOff(pdev,UL) ? onoff[0]:onoff[1]);
	//	printf("  %s dB |",showfloat(buf,getLteManSetp(pdev, UL)));
	//	printf("\n");
	//}
	if (verbose & VERBOSE_ALC) {
		printf("%10s","alc gain");
		printf("  %21s dB |",showfloat(buf,getLteAlcGain(pdev, DL)));
		printf("  %21s dB |",showfloat(buf,getLteAlcGain(pdev, UL)));
		printf("\n");
	}
    
	//	printf("%10s","man gain");
	//	ival = getLteManGain(pdev,DL);
	//	fval = abs(ival)%100;
	//	ival = ival/100;
	//	printf("%6d.%02d dB |",ival,fval);
	//	ival = getLteManGain(pdev,UL);
	//	fval = abs(ival)%100;
	//	ival = ival/100;
	//	printf("%6d.%02d dB |",ival,fval);
	//	printf("\n");
    
	//if (verbose & VERBOSE_AGC) {
	//	printf("%10s","man gain");
	//	printf("  %21s dB |",showfloat(buf,getLteManGain(pdev, DL)));
	//	printf("  %21s dB |",showfloat(buf,getLteManGain(pdev, UL)));
	//	printf("\n");
    //	
	//	printf("%10s","ref gain");
	//	printf("  %21s dB |",showfloat(buf,getLteRefGain(pdev, DL)));
	//	printf("  %21s dB |",showfloat(buf,getLteRefGain(pdev, UL)));
	//	printf("\n");
	//}
	if (verbose & VERBOSE_ATT) {
		printf("%10s","att gain");
		printf("  %21s dB |",showfloat(buf,getLteAttGain(pdev, DL)));
		printf("  %21s dB |",showfloat(buf,getLteAttGain(pdev, UL)));
		printf("\n");
	}
	if (verbose & VERBOSE_USR) {
		printf("%10s","usr gain");
		printf("  %21s dB |",showfloat(buf,getLteUsrGain(pdev, DL)));
		printf("  %21s dB |",showfloat(buf,getLteUsrGain(pdev, UL)));
		printf("\n");
	}
	//if (verbose & VERBOSE_LIM) {
	//	printf("%10s","lim gain");
	//	printf("  %21s dB |",showfloat(buf,getLteLimGain(pdev, DL)));
	//	printf("  %21s dB |",showfloat(buf,getLteLimGain(pdev, UL)));
	//	printf("\n");
	//}
	//if (verbose & VERBOSE_ILC) {
	//	printf("%10s","ilc gain");
	//	printf("  %21s dB |",showfloat(buf,getLteIlcGain(pdev, DL)));
	//	printf("  %21s dB |",showfloat(buf,getLteIlcGain(pdev, UL)));
	//	printf("\n");
	//}
	//if (verbose == VERBOSE_ALL) {
	//	printf("%10s","xth");
	//	printf("  %21s dB |",showfloat(buf,getLteIlcXth(pdev, DL)));
	//	printf("\n");
	//	printf("%10s","tatt");
	//	printf("  %21s dB |",showfloat(buf,getLteIlcTatt(pdev, DL)));
	//	printf("\n");
	//	printf("%10s","setp");
	//	printf("  %21s dB |",showfloat(buf,getLteIlcSetp(pdev, DL)));
	//	printf("\n");
	//}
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

char *LteHelp[] = {
    "Lte",
    "-[c:] -[v:] -[p:]",
    "",
    "Options:",
    "-v value    specifiy value",
    "",
    "Operations:",
    "dev, on, off, fa, coe, atn, alc, info, reg",
    "lte loop on",
    "lte psc +",
    "NOTE: none",
    0
};

int 
Lte(int argc, char *argv[])
{
    char *arg1,*arg2;
    int opt;
    int rval=0;
	int idx,val=0,path=0,chan=0,ch,band;
    unsigned int ioaddr;
    unsigned int iodata;
	
	struct lte_struct *pdev;

	int ival,fval;
	//int ret;
	char buf[32];
	
    if (argc < 2) {
        printf("No arguments, exiting... use help\n");
        return(0);
    }

	pdev = getLteDev(CurrentBand, CurrentSB);
	
	//init_GetFpgaReg();

    while((opt=getopt(argc,argv,"v:p:c:du")) != -1) {
        switch (opt) {
            case 'v':
            	val = (int)strtoul(optarg,0,0);
                break;
            case 'p':
            	path = (int)strtoul(optarg,0,0);
                break;
            case 'c':
            	chan = (int)strtoul(optarg,0,0);
                break;
            case 'd':
            	path = DL;
                break;
            case 'u':
            	path = UL;
                break;
            default:
                return(0);
        }
    }
    
    arg1 = argv[optind];
    arg2 = argv[optind+1];
    
//	printf("val : %d\n",val);
    if (arg1==NULL) {
        printf("No arguments, exiting... use help!\n");
        return ;
    }    
    
	if (strcmp(arg1, "init") == 0) {		
		init_ics();
	}
    else if (strcmp(arg1, "ver") == 0) {
//		getLteVersion(pdev);
		printf("ver  %x\n",getLteVersion(pdev));
    }	
	else if (strcmp(arg1, "band") == 0) {
        int tmpdev;
        if (argc == 3) {
            tmpdev = atoi(argv[2]);
            if (tmpdev < MAX_BAND) {
                CurrentBand = tmpdev;
			}
            printf("Subsequent ics ops apply to SB[%d] for Band[%d]\n",CurrentSB,CurrentBand);
        }
        else 
            printf("Current SB[%d] for Band[%d]\n",CurrentSB,CurrentBand);
	}
	else if (strcmp(arg1, "dev") == 0 || strcmp(arg1, "sb") == 0) {
        int tmpdev;
        if (argc == 3) {
            tmpdev = atoi(argv[2]);
            if (tmpdev < NUMB_SB) {
                CurrentSB = tmpdev;
			}
            printf("Subsequent ics ops apply to SB[%d] for Band[%d]\n",CurrentSB,CurrentBand);
        }
        else 
            printf("Current SB[%d] for Band[%d]\n",CurrentSB,CurrentBand);
	}
	else if (strcmp(arg1, "ver") == 0) {
        if (argc == 3) {
            verbose = atoi(argv[2]);
            printf("Subsequent verbose level apply to %d\n",verbose);
        }
        else 
            printf("Current verbose level: %d\n",verbose);
	}
    //else if (strcmp(arg1, "auto") == 0) {
	//	unsigned int ioaddr,iodata;
	//	if (strcmp(arg2, "on") == 0) {
	//		ioaddr = pdev->lte_reg_base[DL] + LTE_CONFIG1;
	//		iodata = FPGA_inw(ioaddr);
	//		iodata |= 0x10;
	//		FPGA_outw(ioaddr,iodata);
	//	}
	//	else if (strcmp(arg2, "off") == 0) {
	//		ioaddr = pdev->lte_reg_base[DL] + LTE_CONFIG1;
	//		iodata = FPGA_inw(ioaddr);
	//		iodata &= ~0x10;
	//		FPGA_outw(ioaddr,iodata);
	//	}
    //}
	else if (strcmp(arg1, "on") == 0) {
	    for(band=0;band<4;band++) {    
	        if(!isLteBandAlive(pdev)) {
	            continue;
	        }    
    	    setLteOnOff(pdev,DL,1);//setLteMask(pdev,DL,1);
    	    setLteOnOff(pdev,UL,1);//setLteMask(pdev,UL,1);
    	}
    }
	else if (strcmp(arg1, "off") == 0) {
	    for(band=0;band<4;band++) {    
	        if(!isLteBandAlive(pdev)) {
	            continue;
	        }    
    	    setLteOnOff(pdev,DL,0);//setLteMask(pdev,DL,0);
    	    setLteOnOff(pdev,UL,0);//setLteMask(pdev,UL,0);  
        }   	
    }
	else if (strcmp(arg1, "cw") == 0) {
		if (arg2 && strcmp(arg2, "set") == 0) {
		    ioaddr = pdev->lte_reg_base[DL] + 0xA;
		
		    iodata = FPGA_inw(ioaddr);
			iodata &= ~0xff00;
			iodata |= (val << 8);

		    FPGA_outw(ioaddr,iodata);
		}
	    ioaddr = pdev->lte_reg_base[DL] + 0xA;
    	iodata = FPGA_inw(ioaddr);
    	printf("iodata : 0x%04X\n",iodata);
    }
	else if (strcmp(arg1, "coe") == 0) {
	    if(!isLteBandAlive(pdev)) {
	        printf("Not Alive\n");
	        return;
	    }
		showCoeInfo(pdev, path);
    }
	else if (strcmp(arg1, "alm") == 0) {
		if (arg2 && strcmp(arg2, "clr") == 0) {
			clrLteAlarm(pdev, path);
		}
		else {
			ival = getLteAlarm(pdev, path);
			printf("%6d\n",ival);
		}
    }
	else if (strcmp(arg1, "bw") == 0) {
		pdev->bwsel = val;
		if (arg2 && strcmp(arg2, "set") == 0) {
    		setLteFaAlloc(pdev,val);
		}
		else {
			ival = getLteFaAlloc(pdev);
			printf("%6d\n",ival);
		}
	}
	else if (strcmp(arg1, "nco") == 0) {
		if (arg2 && strcmp(arg2, "set") == 0) {
			pdev->nco_type = val;
    		setNcoType(pdev,pdev->nco_type);
		}
		else if (arg2 && strcmp(arg2, "+") == 0) {
			pdev->nco_type += 1;
    		setNcoType(pdev,pdev->nco_type);
		}
		else if (arg2 && strcmp(arg2, "-") == 0) {
			pdev->nco_type -= 1;
    		setNcoType(pdev,pdev->nco_type);
		}
		else if (arg2 && strcmp(arg2, "ram") == 0) {
    		int	i, ram_base, ram_size;
    		
    		ram_base = pdev->lte_nco_base;
    		ram_size = pdev->lte_nco_size;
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
		else {
			ival = getNcoType(pdev);
			printf("NCO : %d\n",ival);
		}
	}
    else if (strcmp(arg1, "fco") == 0) {
		static int step = 100;
		if (arg2 && strcmp(arg2, "set") == 0) {
			//if (val >= 19325 && val <= 19925) {
				pdev->fco = val;
				setLteFcoType(pdev, pdev->fco);
			//}
		}
		else if (arg2 && strcmp(arg2, "+") == 0) {
			pdev->fco += step;
			setLteFcoType(pdev, pdev->fco);
		}
		else if (arg2 && strcmp(arg2, "-") == 0) {
			pdev->fco -= step;
			setLteFcoType(pdev, pdev->fco);
		}
		else if (arg2 && strcmp(arg2, "step") == 0) {
			step = val;
		}
		//showCfgInfoTot(pdev,VERBOSE_FCO);
		
		printf("fco : [%d][%d]\n",step,pdev->fco);
	}
	else if (strcmp(arg1, "dly") == 0) {
		printf("Delay1 : %d\n",getLteDelay1(pdev));
		printf("Delay2 : %d\n",getLteDelay2(pdev));
	}
	else if (strcmp(arg1, "dly1") == 0) {
		if (arg2 && strcmp(arg2, "set") == 0) {
			pdev->delay1 = val;
			setLteDelay1(pdev,val);
		}
		printf("Delay1 : %d\n",getLteDelay1(pdev));
		printf("Delay2 : %d\n",getLteDelay2(pdev));
	}
	else if (strcmp(arg1, "dly2") == 0) {
		if (arg2 && strcmp(arg2, "set") == 0) {
			pdev->delay2 = val;
			setLteDelay2(pdev,pdev->delay2);
		}
		else if (arg2 && strcmp(arg2, "+") == 0) {
			pdev->delay2 += 1;
			setLteDelay2(pdev,pdev->delay2);
		}
		else if (arg2 && strcmp(arg2, "-") == 0) {
			pdev->delay2 -= 1;
			setLteDelay2(pdev,pdev->delay2);
		}
		printf("Delay1 : %d\n",getLteDelay1(pdev));
		printf("Delay2 : %d\n",getLteDelay2(pdev));
	}
    else if (strcmp(arg1, "tget") == 0) {
		if (arg2 && strcmp(arg2, "set") == 0) {
			pdev->lms_tget[path] = val;
			setLmsTget(pdev, path, pdev->lms_tget[path]);
		}
		else if (arg2 && strcmp(arg2, "run") == 0) {
			pdev->lms_tget_run = val;
		}
		else if (arg2 && strcmp(arg2, "def") == 0) {
			pdev->lms_tget_def = val;
		}
		printf("%10s%6d \n","lms_tget", getLmsTget(pdev,DL));
		printf("%10s%6d \n","lms_def", pdev->lms_tget_def);
		printf("%10s%6d \n","lms_run", pdev->lms_tget_run);
	}
    else if (strcmp(arg1, "step") == 0) {
		if (arg2 && strcmp(arg2, "set") == 0) {
			pdev->lms_step[path] = val;
			setLmsStep(pdev, path, pdev->lms_step[path]);
		}
		else if (arg2 && strcmp(arg2, "run") == 0) {
			pdev->lms_step_run = val;
		}
		else if (arg2 && strcmp(arg2, "def") == 0) {
			pdev->lms_step_def = val;
		}
		printf("%10s%6x\n","step",getLmsStep(pdev,DL));
		printf("%10s%6x\n","def",pdev->lms_step_def);
		printf("%10s%6x\n","run",pdev->lms_step_run);
	}
    else if (strcmp(arg1, "usr") == 0) {
		if (arg2 && strcmp(arg2, "set") == 0) {
			setLteUsrGain(pdev,path,val);
		}
		else if (arg2 && strcmp(arg2, "all") == 0) {
//			pdev->usr_gain[DL][0] = (short)val;
//			setLteUsrGain(pdev,DL,pdev->usr_gain[DL][0]);
//			pdev->usr_gain[UL][0] = (short)val;
//			setLteUsrGain(pdev,UL,pdev->usr_gain[UL][0]);
		}
		showGainInfoTot(pdev,VERBOSE_USR);
	}
    else if (strcmp(arg1, "alc") == 0) {
		if (arg2 && strcmp(arg2, "on") == 0) {
			pdev->alc_onoff[path] = 1;					
			setLteAlcOnOff(pdev,path,pdev->alc_onoff[path]);
			//setLteAlcMask(pdev,path,pdev->alc_onoff[path]);
		}
		else if (arg2 && strcmp(arg2, "off") == 0) {
			pdev->alc_onoff[path] = 0;					
			setLteAlcOnOff(pdev,path,pdev->alc_onoff[path]);
		}
		else if (arg2 && strcmp(arg2, "set") == 0) {
			pdev->alc_setp[path] = (short)val;
			setLteAlcSetp(pdev,path,val);
		}
		else if (arg2 && strcmp(arg2, "all") == 0) {
			pdev->alc_setp[DL] = (short)val;
			setLteAlcSetp(pdev,DL,pdev->alc_setp[DL]);
			pdev->alc_setp[UL] = (short)val;
			setLteAlcSetp(pdev,UL,pdev->alc_setp[UL]);
		}
		showGainInfoTot(pdev,VERBOSE_ALC);
	}
    else if (strcmp(arg1, "att") == 0) {
		if (arg2 && strcmp(arg2, "set") == 0) {
			pdev->att_gain[path] = (short)val;
			setLteAttGain(pdev,path,val);
		}
		else if (arg2 && strcmp(arg2, "all") == 0) {
			pdev->att_gain[DL] = (short)val;
			setLteAttGain(pdev,DL,pdev->att_gain[DL]);
			pdev->att_gain[UL] = (short)val;
			setLteAttGain(pdev,UL,pdev->att_gain[UL]);
		}
		showGainInfoTot(pdev,VERBOSE_ATT);
    }
    else if (strcmp(arg1, "lim") == 0) {
		if (arg2 && strcmp(arg2, "on") == 0) {
			//pdev->alc_onoff[path] = 1;					
			//setLteAlcOnOff(pdev,path,pdev->alc_onoff[path]);
			setLteAlcMask(pdev,path,1);
		}
		else if (arg2 && strcmp(arg2, "off") == 0) {
			//pdev->alc_onoff[path] = 0;					
			setLteAlcOnOff(pdev,path,0/*pdev->alc_onoff[path]*/);
		}
		else if (strcmp(arg2, "mask") == 0) {
			setLteAlcMask(pdev,path,0);
		}
		else if (arg2 && strcmp(arg2, "set") == 0) {
			pdev->lim_setp[path] = (short)val;
			setLteLimSetp(pdev,path,val);
		}
		else if (arg2 && strcmp(arg2, "all") == 0) {
			pdev->lim_setp[DL] = (short)val;
			setLteLimSetp(pdev,DL,pdev->lim_setp[DL]);
			pdev->lim_setp[UL] = (short)val;
			setLteLimSetp(pdev,UL,pdev->lim_setp[UL]);
		}
		showGainInfoTot(pdev,VERBOSE_LIM);
		//printf("%10s","onoff");
		//printf("%12s |", getLteAlcOnOff(pdev,DL) ? "On":"Off");
		//printf("%12s |", getLteAlcOnOff(pdev,UL) ? "On":"Off");
		//printf("\n");

		//printf("%10s","setp");
		//ival = getLteLimSetp(pdev,DL);
		//fval = abs(ival)%100;
		//ival = ival/100;
		//printf("%6d.%02d dB |",ival,fval);
		//ival = getLteLimSetp(pdev,UL);
		//fval = abs(ival)%100;
		//ival = ival/100;
		//printf("%6d.%02d dB |",ival,fval);
		//printf("\n");

		//printf("%10s","gain");
		//ival = getLteAlcGain(pdev,DL);
		//fval = abs(ival)%100;
		//ival = ival/100;
		//printf("%6d.%02d dB |",ival,fval);
		//ival = getLteAlcGain(pdev,UL);
		//fval = abs(ival)%100;
		//ival = ival/100;
		//printf("%6d.%02d dB |",ival,fval);
		//printf("\n");
	}
    else if (strcmp(arg1, "sleep") == 0) {
		if (arg2 && strcmp(arg2, "on") == 0) {
			setLteFaMode(pdev,UL, 1);
		}
		else if (arg2 && strcmp(arg2, "off") == 0) {
			setLteFaMode(pdev,UL, 0);
		}
		else if (arg2 && strcmp(arg2, "lvl") == 0) {
    		setLteFaThrLvl(pdev,UL, (int)val);
    	}
    }
    
    else if (strcmp(arg1, "fa") == 0) {
		static ushort fa_sel = 0;
		//calCoefAndUpdate(pdev, fa_sel, 1);
		//printf("fa_sel->%4d,0x%04x\n",fa_sel,fa_sel);
		if (arg2 && strcmp(arg2, "set") == 0) {
			fa_sel = val;
			//printf("ch:%d bw:%d\n",chan,fa_sel);
			setLteFaType(pdev,chan,fa_sel);
		}
		else if (arg2 && strcmp(arg2, "+") == 0) {
			fa_sel++;
			setLteFaType(pdev,chan,fa_sel);
		}
		else if (arg2 && strcmp(arg2, "-") == 0) {
			fa_sel--;
			setLteFaType(pdev,chan,fa_sel);
		}
		/* FA ������ Ȯ���ϱ� ���� 
		 * FA Level ������ �߰�� �Է��� �������� �ϳ�, ���⼭�� ICS �Է� �������� ��. 
		 */
		else if (arg2 && strcmp(arg2, "lvl") == 0) {
			setLteFaThrLvl(pdev, DL, val);			/* �ڵ� ���۽� FA �Ӱ谪 */
		}
		//printf("  %s dBm|",showfloat(buf,getLteFaThrLvl(pdev, DL)));
		//printf("\n");
	}
    else if (strcmp(arg1, "agc") == 0) {
		if (arg2 && strcmp(arg2, "on") == 0) {
			pdev->agc_onoff[path] = 1;					
			setLteAgcOnOff(pdev,path,pdev->agc_onoff[path]);
		}
		else if (arg2 && strcmp(arg2, "off") == 0) {
			pdev->agc_onoff[path] = 0;
			setLteAgcOnOff(pdev,path,pdev->agc_onoff[path]);
		}
		else if (arg2 && strcmp(arg2, "set") == 0) {
			pdev->agc_setp[path] = val;
			setLteManSetp(pdev,path,pdev->agc_setp[path]);
		}
		//else if (strcmp(arg2, "ref") == 0) {
		//	pdev->ref_setp[path] = val;
		//	setLteRefSetp(pdev,path,pdev->ref_setp[path]);
		//}
		else if (arg2 && strcmp(arg2, "all") == 0) {
			pdev->agc_setp[DL] = val;
			pdev->agc_setp[UL] = val;
			setLteManSetp(pdev,DL,pdev->agc_setp[DL]);
			setLteManSetp(pdev,UL,pdev->agc_setp[UL]);
		}
		showGainInfoTot(pdev,VERBOSE_AGC);
		//printf("%10s","onoff");
		//printf("%12s |", getLteAgcOnOff(pdev,DL) ? onoff[0]:onoff[1]);
		//printf("%12s |", getLteAgcOnOff(pdev,UL) ? onoff[0]:onoff[1]);
		//printf("\n");
        //
		//printf("%10s","man setp");
		//ival = getLteManSetp(pdev,DL);
		//fval = abs(ival)%100;
		//ival = ival/100;
		//printf("%6d.%02d dB |",ival,fval);
		//ival = getLteManSetp(pdev,UL);
		//fval = abs(ival)%100;
		//ival = ival/100;
		//printf("%6d.%02d dB |",ival,fval);
		//printf("\n");

		//printf("%10s","ref setp");
		//ival = getLteRefSetp(pdev,path);
		//fval = abs(ival)%100;
		//ival = ival/100;
		//printf("%6d.%02d dB |",ival,fval);
		//printf("\n");
	}
    else if (strcmp(arg1, "dac") == 0) {
		if (arg2 && strcmp(arg2, "on") == 0) {
			pdev->dac_on = 1;
			setLteDacOnOff(pdev,path,pdev->dac_on);
			printf("path:%d onoff:%d\n",path,pdev->dac_on);
		}
		else if (arg2 && strcmp(arg2, "off") == 0) {
			pdev->dac_on = 0;
			setLteDacOnOff(pdev,path,pdev->dac_on);  
			printf("path:%d onoff:%d\n",path,pdev->dac_on);
		}
		showCfgInfoTot(pdev, VERBOSE_DAC);
	}
    else if (strcmp(arg1, "ps800") == 0) {
        setBandwidth(pdev, val);
        printf("ps800 B.W:%d\n",val);
	}
	else if (strcmp(arg1, "mask") == 0) {
		if (arg2 && strcmp(arg2, "on") == 0) {
			pdev->lte_mask = 1;
			setLteMask(pdev,DL,pdev->lte_mask);
			setLteMask(pdev,UL,pdev->lte_mask);
		}
		else if (arg2 && strcmp(arg2, "off") == 0) {
			pdev->lte_mask = 0;
			setLteMask(pdev,DL,pdev->lte_mask);
			setLteMask(pdev,UL,pdev->lte_mask);
		}
	}
	else if (strcmp(arg1, "save") == 0) {
		saveLteInfo(pdev);
	}
    else if (strcmp(arg1, "info") == 0) {
		if (isLteBandAlive(pdev)) {
			printf("%10s %s\n",pdev->band_info.band, pdev->band_info.desc);
			//showFaLvl();
			//showPwrInfo(pdev,DL,1);
			//showIsoInfo(pdev,DL,1);
			//showGainInfo(pdev,DL,1);
			//showPwrInfo(pdev,UL,1);
			//showIsoInfo(pdev,UL,1);
			//showGainInfo(pdev,UL,1);
			
			showPwrInfoTot(pdev);
			showIsoInfoTot(pdev);
			showCfgInfoTot(pdev,VERBOSE_ALL);
			showGainInfoTot(pdev,VERBOSE_ALL);
		}
		else {
			printf("SB #%d is Dead !!\n",CurrentSB);
		}
	}
    else if (strcmp(arg1, "reg") == 0) {
		showRegInfo(0/*lte_reg_desc*/,pdev->lte_reg_base[DL],pdev->lte_reg_size);
		showRegInfo(0/*lte_reg_desc*/,pdev->lte_reg_base[UL],pdev->lte_reg_size);
		showRegInfo(0/*lte_reg_desc*/,pdev->lte_pwr_base[DL],pdev->lte_pwr_size);
		showRegInfo(0/*lte_reg_desc*/,pdev->lte_pwr_base[UL],pdev->lte_pwr_size);
	}
    else if (strcmp(arg1, "loop1") == 0) {
 		if (arg2 && strcmp(arg2, "on") == 0) {
			setLteLoop1OnOff(1);
		}
		else if (arg2 && strcmp(arg2, "off") == 0) {
			setLteLoop1OnOff(0);
		}
    }
    else if (strcmp(arg1, "loop2") == 0) {
 		if (arg2 && strcmp(arg2, "on") == 0) {
			setLteLoop2OnOff(1);
		}
		else if (arg2 && strcmp(arg2, "off") == 0) {
			setLteLoop2OnOff(0);
		}
    }
    else if (strcmp(arg1, "psc") == 0) {
		if (arg2 && strcmp(arg2, "+") == 0) {
			setAdcPsc();
		}
    }
	else if (strcmp(arg1, "ilc") == 0) {
		if (arg2 && strcmp(arg2, "on") == 0) {
    		setIlcOnOff(pdev,DL,1);
    		setIlcOnOff(pdev,UL,1);
    	}
		else if (arg2 && strcmp(arg2, "off") == 0) {
    		setIlcOnOff(pdev,DL,0);
    		setIlcOnOff(pdev,UL,0);
		}
		else if (arg2 && strcmp(arg2, "set") == 0) {
			pdev->ilc_tget[path] = val;
			setLteIlcTget(pdev,path,pdev->ilc_tget[path]);
		}
		else if (arg2 && strcmp(arg2, "xth") == 0) {
			pdev->ilc_xth[path] = (short)val;
			setLteIlcXth(pdev,path,val);
		}
    }
    else if (strcmp(arg1, "blk") == 0) {
		/* LTE NCO�� ���ϸ޸𸮿� CPU�� sin/cos ���̺��� Writing�ϴ� ������. �� �޸� ������ 2048,32bit Size �̴�. */
		showRegInfo(0/*lte_reg_desc*/,pdev->lte_reg_base[DL]+0x8000,1024);
    }
    else if (strcmp(arg1, "pwr") == 0) {
		//showRegInfo(0/*lte_reg_desc*/,pdev->lte_pwr_base[DL],64);
		//showRegInfo(0/*lte_reg_desc*/,pdev->lte_pwr_base[UL],64);
    }
    else if (strcmp(arg1, "papr") == 0) {


    }

    return(rval);
}

char *FirHelp[] = {
    "Fir",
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
Fir(int argc, char *argv[])
{
    char 				*arg1,*arg2;
    int 				opt;
    int 				rval=0;
	int 				val=0;
	struct lte_struct 	*pdev;
	static int 			fa_sel = 0;

    //if (argc < 2) {
    //    printf("No arguments, exiting... use help\n");
    //    return(0);
    //}

	pdev = getLteDev(CurrentBand, CurrentSB);

    while((opt=getopt(argc,argv,"f:v:")) != -1) {
        switch (opt) {
            case 'f':
            	val = (int)strtoul(optarg,0,0);
                break;
            case 'v':
            	val = (int)strtoul(optarg,0,0);
                break;
            default:
                return(0);
        }
    }
    
    arg1 = argv[optind];
    arg2 = argv[optind+1];
    
	if (strcmp(arg1, "set") == 0) {
		fa_sel = val;
		setLteFirType(pdev, fa_sel);
	}
	else if (strcmp(arg1, "+") == 0) {
		fa_sel++;
		setLteFirType(pdev, fa_sel);
	}
	else if (strcmp(arg1, "-") == 0) {
		fa_sel--;
		setLteFirType(pdev, fa_sel);
	}
	getLteFirType(pdev, &val);
	printf("Fir Type = %d\n",val);
    return(rval);
}

char *PwmHelp[] = {
    "Pwm Dac",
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
Pwm(int argc, char *argv[])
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
    
	if (strcmp(arg1, "set") == 0) {
		setPwmDac((unsigned short)val);
	}
	else if (strcmp(arg1, "+") == 0) {
		dac += 0x1000;
		setPwmDac(dac);
	}
	else if (strcmp(arg1, "-") == 0) {
		dac -= 0x1000;
		setPwmDac(dac);
	}
	printf("PWM DAC = 0x%04X\n",getPwmDac());
    return(rval);
}

#endif

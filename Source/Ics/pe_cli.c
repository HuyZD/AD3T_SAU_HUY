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

static char *onoff[2] = {"On","Off"};

short hi[100],hq[100];

unsigned int getPeUnitTap(struct lte_struct *pdev)
{
    unsigned int ioaddr, iodata;
    
    ioaddr = pdev->lte_reg_base[DL] + LTE_CONFIG3;
    iodata = FPGA_inw(ioaddr);
    iodata = ((iodata >> 0) & 0x1f);
    if (!iodata) 
    	iodata = 32;
    return (iodata);
}
unsigned int getPeNumbTap(struct lte_struct *pdev)
{
    unsigned int ioaddr, iodata;
    
    ioaddr = pdev->lte_reg_base[DL] + LTE_CONFIG3;
    iodata = FPGA_inw(ioaddr);
    iodata = ((iodata >> 5) & 0x3f);
    return (iodata);
}
unsigned int getPeOffset(struct lte_struct *pdev)
{
    unsigned int ioaddr, iodata;
    
    ioaddr = pdev->lte_reg_base[DL] + LTE_CONFIG3;
    iodata = FPGA_inw(ioaddr);
    iodata = ((iodata >> 11) & 0x1f);
    if (!iodata) 
    	iodata = 32;
    return (iodata);
}

static void showCoeInfo(struct lte_struct *pdev, uchar path)
{
	unsigned int ioaddr;
	unsigned int iodata;
	int i,j,k;
	int numb_tap;
	int unit_tap,offset;
	int real,imag;
	
	offset = getPeOffset(pdev)+1;
	numb_tap = getPeNumbTap(pdev)+1;
	unit_tap = getPeUnitTap(pdev)+1;
	offset = unit_tap;
	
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
				
            	iodata = FPGA_inw(ioaddr + (i*offset+j)*4 + 0);
				real = (iodata & 0xffff);
				real = (real & 0x8000) ? (real | 0xffff0000) : (real & 0xffff);
            	iodata = FPGA_inw(ioaddr + (i*offset+j)*4 + 2);
				imag = (iodata & 0xffff);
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

//static void showFaLvl(void)
//{
////	struct lte_struct *pdev;
////	char buf[32];
////
////	printf("\n%10s","FaLvl");
////	printf("%11s %d|","level");
////	printf("\n");
////	pdev = getLteDev(0);
////	printf("%10s","sb1 lvl");
////	printf("  %s dBm|",showfloat(buf,getLteFaThrLvl(pdev, DL)));
////	printf("  %s dBm|",showfloat(buf,getLteFaThrLvl(pdev, UL)));
////	printf("\n");
////	
////	pdev = getLteDev(1);
////	printf("%10s","sb2 lvl");
////	printf("  %s dBm|",showfloat(buf,getLteFaThrLvl(pdev, DL)));
////	printf("  %s dBm|",showfloat(buf,getLteFaThrLvl(pdev, UL)));
////	printf("\n");
////	
////	pdev = getLteDev(2);
////	printf("%10s","sb3 lvl");
////	printf("  %s dBm|",showfloat(buf,getLteFaThrLvl(pdev, DL)));
////	printf("  %s dBm|",showfloat(buf,getLteFaThrLvl(pdev, UL)));
////	printf("\n");
//}
//
//static void showPwrInfo(struct lte_struct *pdev, uchar path, int verbose)
//{
//	unsigned int i;
//	char buf[32];
//
//	if (!isLteBandAlive(pdev)) {
//		return;
//	}
//	
//	if (verbose) {
//		printf("\n%10s","Power");
//		for (i=0;i<1;i++) {
//			printf("%12s |","RMS");
//			printf("%12s |","Peak");
//		}
//		printf("\n");
//        
//		printf("%10s","adc");
//		printf("  %s dBm|",showfloat(buf,getLteAdcPwr(path)));
//		printf("\n");
//
//		printf("%10s","ddc");
//		printf("  %s dBm|",showfloat(buf,getLteDdcPwr(pdev, path)));
//		printf("  %s dBm|",showfloat(buf,getLteDdcPk(pdev, path)));
//		printf("\n");
//		
//		printf("%10s","lms");
//		printf("  %s dBm|",showfloat(buf,getLteLmsPwr(pdev, path)));
//		printf("  %s dBm|",showfloat(buf,getLteLmsPk(pdev, path)));
//		printf("\n");
//     
//		printf("%10s","att");
//		printf("  %s dBm|",showfloat(buf,getLteAttPwr(pdev, path)));
//		printf("  %s dBm|",showfloat(buf,getLteAttPk(pdev, path)));
//		printf("\n");
//
//		printf("%10s","alc");
//		printf("  %s dBm|",showfloat(buf,getLteAlcPwr(pdev, path)));
//		printf("  %s dBm|",showfloat(buf,getLteAlcPk(pdev, path)));
//		printf("\n");
//
//		//printf("%10s","lim");
//		//printf("  %s dBm|",showfloat(buf,getLteLimPwr(pdev, path)));
//		//printf("  %s dBm|",showfloat(buf,getLteLimPk(pdev, path)));
//		//printf("\n");
//
//		printf("%10s","fbk");
//		printf("  %s dBm|",showfloat(buf,getLteAgcPwr(pdev, path)));
//		printf("  %s dBm|",showfloat(buf,getLteAgcPk(pdev, path)));
//		printf("\n");
//	}
//}
//
//static void showIsoInfo(struct lte_struct *pdev, int verbose)
//{
//	char buf[32];
//	
//	if (!isLteBandAlive(pdev)) {
//		return;
//	}
//
//	if (verbose) {
//		printf("\n%10s","Isolation");
//		printf("  %s dB |",showfloat(buf,getLteIso(pdev)));
//		printf("\n");
//	}
//}

void setPeOnOff(struct lte_struct *pdev, uchar path, int onoff)
{
    unsigned int iodata;
    unsigned int ioaddr;
    
    ioaddr = pdev->lte_reg_base[path] + LTE_CONFIG1;
    iodata = FPGA_inw(ioaddr);
	iodata = (onoff == 0) ? (iodata & ~ICS_ON) : (iodata | ICS_ON);
    
    FPGA_outw(ioaddr,iodata);
}
void setPeDelay1(struct lte_struct *pdev, unsigned int delay)
{
    unsigned int 		ioaddr, iodata;
 
    ioaddr = pdev->lte_reg_base[DL] + LTE_DELAY1;
    iodata = FPGA_inw(ioaddr);
    iodata = (iodata & ~0xff);
    iodata |= delay;
    FPGA_outw(ioaddr,iodata);
}
void setPeDelay2(struct lte_struct *pdev, unsigned int delay)
{
    unsigned int 		ioaddr, iodata;
    
   	ioaddr = pdev->lte_reg_base[DL] + LTE_DELAY2;
    iodata = FPGA_inw(ioaddr);
    iodata = (iodata & ~0xff);
    iodata |= delay;
    FPGA_outw(ioaddr,iodata);
}
unsigned int getPeDelay1(struct lte_struct *pdev)
{
    unsigned int 		ioaddr, iodata;
    
    ioaddr = pdev->lte_reg_base[DL] + LTE_DELAY1;
    iodata = FPGA_inw(ioaddr);
    iodata = (iodata & 0xff);
    return (iodata);
}
unsigned int getPeDelay2(struct lte_struct *pdev)
{
    unsigned int 		ioaddr, iodata;

    ioaddr = pdev->lte_reg_base[DL] + LTE_DELAY2;
    iodata = FPGA_inw(ioaddr);
    iodata = (iodata & 0xff);
    return (iodata);
}
void setPeStep(struct lte_struct *pdev, uchar path, short set)
{          
    unsigned int ioaddr;
    unsigned int iodata;
           
    ioaddr = pdev->lte_reg_base[path] + LMS_STEP;
	iodata = FPGA_inw(ioaddr);
	iodata &= ~0x00ff;
	iodata |= (set << 0);
    FPGA_outw(ioaddr, iodata);
}          
ushort getPeStep(struct lte_struct *pdev, uchar path)
{          
    unsigned int ioaddr;
    unsigned int iodata;
           
    ioaddr = pdev->lte_reg_base[path] + LMS_STEP;
	iodata = FPGA_inw(ioaddr);
    iodata = (iodata >> 0) & 0xff;
    return (iodata);
}          

void setPeAgcOnOff(struct lte_struct *pdev, uchar path, int onoff)
{
    unsigned int iodata;
    unsigned int ioaddr;
    
    ioaddr = pdev->lte_reg_base[path] + LTE_CONFIG1;
    iodata = FPGA_inw(ioaddr);
	iodata = (onoff == 0) ? (iodata & ~AGC_ON) : (iodata | AGC_ON);
    FPGA_outw(ioaddr,iodata);
}
int getPeAgcOnOff(struct lte_struct *pdev, uchar path)
{
    unsigned int iodata;
    unsigned int ioaddr;
    
    ioaddr = pdev->lte_reg_base[path] + LTE_CONFIG1;

    iodata = FPGA_inw(ioaddr);
	return (iodata & AGC_ON) ? 1:0;
}
void setPeAgcSetp(struct lte_struct *pdev, uchar path, short set)
{          
    double set_point;
    unsigned int set_word;
    unsigned int ioaddr;
           
    ioaddr = pdev->lte_reg_base[path] + LTE_AGC_SETP;			/* C_REG2, 0x24 */
		   
    set_point = ((double)set/2000.0);
    set_word = (unsigned int)(pow(10.0,set_point) * 32767);
           
    FPGA_outl(ioaddr, set_word*set_word);
}          
int getPeAgcSetp(struct lte_struct *pdev, uchar path)
{        
    double target;
    unsigned int ioaddr;
         
    ioaddr = pdev->lte_reg_base[path] + LTE_AGC_SETP;
         
    target = (double)FPGA_inl(ioaddr);
    target = sqrt(target);
    target = target / 32767.0;
         
    target = 20*log10(target);
    return (int)(target * 100);
}        

int getPeMgcGain(struct lte_struct *pdev, uchar path)
{          
    double gain;
    unsigned int ioaddr;
    unsigned int iodata=0;
       
    ioaddr = pdev->lte_reg_base[path] + LTE_MAN_GAIN;

    iodata = FPGA_inw(ioaddr);
    if (!iodata) {
    	gain = 0.0001;
    }
    else {
    	gain = (double)iodata;
    	
    	//gain = gain / (2047.0);		//AGC 30dB Gain
    	//gain = gain / (4095.0);		//AGC 24dB Gain
    	//gain = gain / (8191.0);		//AGC 18dB Gain
    	gain = gain / (16383.0);		//AGC 12dB Gain
    	//gain = gain / (32767.0);		//AGC 6dB Gain
    	//gain = gain / (65535.0);		//AGC 0dB Gain    
	}

    gain = 20*log10(gain);

    return (int)(gain * 100);
}

int getPeRgcGain(struct lte_struct *pdev, uchar path)
{          
    double gain;
    unsigned int ioaddr;
    unsigned int iodata=0;
       
    ioaddr = pdev->lte_reg_base[path] + LTE_REF_GAIN;

    iodata = FPGA_inw(ioaddr);
    if (!iodata) {
    	gain = 0.0001;
    }
    else {
    	gain = (double)iodata;
    	
    	//gain = gain / (2047.0);		//AGC 30dB Gain
    	//gain = gain / (4095.0);		//AGC 24dB Gain
    	//gain = gain / (8191.0);		//AGC 18dB Gain
    	gain = gain / (16383.0);		//AGC 12dB Gain
    	//gain = gain / (32767.0);		//AGC 6dB Gain
    	//gain = gain / (65535.0);		//AGC 0dB Gain    
	}

    gain = 20*log10(gain);

    return (int)(gain * 100);
}

int getPeMgcPwr(struct lte_struct *pdev,uchar path)
{
    unsigned int ioaddr, iodata;
    int pwr;
    
    ioaddr = pdev->lte_pwr_base[path] + LTE_ATT_PWR;
    iodata = FPGA_inl(ioaddr);
    pwr = cal_power(iodata);
    return (pwr);
}
int getPeMgcPk(struct lte_struct *pdev,uchar path)
{
    unsigned int ioaddr, iodata;
    int pwr;
    
    ioaddr = pdev->lte_pwr_base[path] + LTE_ATT_PK;
    iodata = FPGA_inl(ioaddr);
    pwr = cal_power(iodata);
    return (pwr);
}
int getPeRgcPwr(struct lte_struct *pdev, uchar path)
{
    unsigned int ioaddr, iodata;
    int pwr;
    
    ioaddr = pdev->lte_pwr_base[path] + LTE_ALC_PWR;
    iodata = FPGA_inl(ioaddr);
    pwr = cal_power(iodata);
    return (pwr);
}
int getPeRgcPk(struct lte_struct *pdev, uchar path)
{
    unsigned int ioaddr, iodata;
    int pwr;
    
    ioaddr = pdev->lte_pwr_base[path] + LTE_ALC_PK;
    iodata = FPGA_inl(ioaddr);
    pwr = cal_power(iodata);
    return (pwr);
}
int getPePngPwr(struct lte_struct *pdev, uchar path)
{
    unsigned int ioaddr, iodata;
    int pwr;
    
    ioaddr = pdev->lte_pwr_base[path] + LTE_LIM_PWR;
    iodata = FPGA_inl(ioaddr);
    pwr = cal_power(iodata);
    return (pwr);
}
int getPePngPk(struct lte_struct *pdev, uchar path)
{
    unsigned int ioaddr, iodata;
    int pwr;
    
    ioaddr = pdev->lte_pwr_base[path] + LTE_LIM_PK;
    iodata = FPGA_inl(ioaddr);
    pwr = cal_power(iodata);
    return (pwr);
}
int getPeDucPwr(struct lte_struct *pdev, uchar path)
{
    unsigned int ioaddr, iodata;
    int pwr;
    
    ioaddr = pdev->lte_pwr_base[path] + LTE_AGC_PWR;
    iodata = FPGA_inl(ioaddr);
    pwr = cal_power(iodata);
    return (pwr);
}
int getPeDucPk(struct lte_struct *pdev, uchar path)
{
    unsigned int ioaddr, iodata;
    int pwr;
    
    ioaddr = pdev->lte_pwr_base[path] + LTE_AGC_PK;
    iodata = FPGA_inl(ioaddr);
    pwr = cal_power(iodata);
    return (pwr);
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
    	
		printf("%10s","adc");
		printf("  %21s dBm|",showfloat(buf,getLteAdcPwr(DL)));
		printf("  %21s dBm|",showfloat(buf,getLteAdcPwr(UL)));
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
    	
		printf("%10s","Mgc");
		printf("  %s dBm|",showfloat(buf,getPeMgcPk(pdev, DL)));
		printf("  %s dBm|",showfloat(buf,getPeMgcPwr(pdev, DL)));
		printf("  %s dBm|",showfloat(buf,getPeMgcPk(pdev, UL)));
		printf("  %s dBm|",showfloat(buf,getPeMgcPwr(pdev, UL)));
		printf("\n");
    	
		printf("%10s","Rgc");
		printf("  %s dBm|",showfloat(buf,getPeRgcPk(pdev, DL)));
		printf("  %s dBm|",showfloat(buf,getPeRgcPwr(pdev, DL)));
		printf("  %s dBm|",showfloat(buf,getPeRgcPk(pdev, UL)));
		printf("  %s dBm|",showfloat(buf,getPeRgcPwr(pdev, UL)));
		printf("\n");

		printf("%10s","PNG");
		printf("  %s dBm|",showfloat(buf,getPePngPk(pdev, DL)));
		printf("  %s dBm|",showfloat(buf,getPePngPwr(pdev, DL)));
		printf("  %s dBm|",showfloat(buf,getPePngPk(pdev, UL)));
		printf("  %s dBm|",showfloat(buf,getPePngPwr(pdev, UL)));
		printf("\n");

		printf("%10s","Duc");
		printf("  %s dBm|",showfloat(buf,getPeDucPk(pdev, DL)));
		printf("  %s dBm|",showfloat(buf,getPeDucPwr(pdev, DL)));
		printf("  %s dBm|",showfloat(buf,getPeDucPk(pdev, UL)));
		printf("  %s dBm|",showfloat(buf,getPeDucPwr(pdev, UL)));
		printf("\n");
	}
}

static void showGainInfo(struct lte_struct *pdev)
{
	int i;
	char buf[32];

	if (!isLteBandAlive(pdev)) {
		return;
	}

	printf("%10s"," ");
	printf("%26s|","---------------------------");
	printf("%26s|","---------------------------");
	printf("\n");

	printf("%10s","agc setp");
	printf("%12s |", getPeAgcOnOff(pdev,DL) ? onoff[0]:onoff[1]);
	printf("  %s dB |",showfloat(buf,getPeAgcSetp(pdev, DL)));
	printf("%12s |", getPeAgcOnOff(pdev,UL) ? onoff[0]:onoff[1]);
	printf("  %s dB |",showfloat(buf,getPeAgcSetp(pdev, UL)));
	printf("\n");

	printf("%10s","Mgc gain");
	printf("  %21s dB |",showfloat(buf,getPeMgcGain(pdev, DL)));
	printf("  %21s dB |",showfloat(buf,getPeMgcGain(pdev, UL)));
	printf("\n");

	printf("%10s","Rgc gain");
	printf("  %21s dB |",showfloat(buf,getPeRgcGain(pdev, DL)));
	printf("  %21s dB |",showfloat(buf,getPeRgcGain(pdev, UL)));
	printf("\n");
}

///* showRegInfo()
// * To read internal fpga register contents with the size specified by reg_size
// */
//void showRegInfo(const char *desc[], unsigned int reg_base, unsigned int reg_size)
//{
//    int i;
//	 
//    for (i=0;i<reg_size;i++) {
//    	if (i%8 == 0) {
//    		printf("0x%04X: ", (reg_base+i*2));
//    		//printf("0x%08X: ", (reg_base+i*4));
//    	}
//
//	    printf("%04x ", *((unsigned short *)(reg_base+i*2)));
//	    //printf("%08x ", *((unsigned int *)(reg_base+i*4)));
//
//    	if (i%8 == 7) {
//    		printf("\n");
//    	}
//    }
//}

char *PeHelp[] = {
    "Pe",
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
Pe(int argc, char *argv[])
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
    
    if (arg1==NULL) {
        printf("No arguments, exiting... use help!\n");
        return ;
    }    
    
	if (strcmp(arg1, "init") == 0) {		
		//init_lte();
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
	else if (strcmp(arg1, "on") == 0) {
		setPeOnOff(pdev,DL,1);
		setPeOnOff(pdev,UL,1);
    }
	else if (strcmp(arg1, "off") == 0) {
   	    setLteOnOff(pdev,DL,0);
   	    setLteOnOff(pdev,UL,0);
    }
//	else if (strcmp(arg1, "cw") == 0) {
//		if (arg2 && strcmp(arg2, "set") == 0) {
//		    ioaddr = pdev->lte_reg_base[DL] + 0xA;
//		
//		    iodata = FPGA_inw(ioaddr);
//			iodata &= ~0xff00;
//			iodata |= (val << 8);
//
//		    FPGA_outw(ioaddr,iodata);
//		}
//	    ioaddr = pdev->lte_reg_base[DL] + 0xA;
//    	iodata = FPGA_inw(ioaddr);
//    	printf("iodata : 0x%04X\n",iodata);
//    }
	else if (strcmp(arg1, "coe") == 0) {
	    if(!isLteBandAlive(pdev)) {
	        printf("Not Alive\n");
	        return;
	    }
		showCoeInfo(pdev, path);
    }
//	else if (strcmp(arg1, "bw") == 0) {
//		pdev->bwsel = val;
//		if (arg2 && strcmp(arg2, "set") == 0) {
//    		setLteFaAlloc(pdev,val);
//		}
//		else {
//			ival = getLteFaAlloc(pdev);
//			printf("%6d\n",ival);
//		}
//	}
//	else if (strcmp(arg1, "nco") == 0) {
//		if (arg2 && strcmp(arg2, "set") == 0) {
//			pdev->nco_type = val;
//    		setNcoType(pdev,pdev->nco_type);
//		}
//		else if (arg2 && strcmp(arg2, "+") == 0) {
//			pdev->nco_type += 1;
//    		setNcoType(pdev,pdev->nco_type);
//		}
//		else if (arg2 && strcmp(arg2, "-") == 0) {
//			pdev->nco_type -= 1;
//    		setNcoType(pdev,pdev->nco_type);
//		}
//		else if (arg2 && strcmp(arg2, "ram") == 0) {
//    		int	i, ram_base, ram_size;
//    		
//    		ram_base = pdev->lte_nco_base;
//    		ram_size = pdev->lte_nco_size;
//    		for (i=0;i<2048;i++) {
//    			if (i%8 == 0) {
//    				printf("0x%08X: ", (ram_base+i*4));
//    			}
//			    printf("%08x ", FPGA_inl(ram_base+i*4));
//    		
//    			if (i%8 == 7) {
//    				printf("\n");
//    			}
//    		}
//		}
//		else {
//			ival = getNcoType(pdev);
//			printf("NCO : %d\n",ival);
//		}
//	}
	else if (strcmp(arg1, "dly") == 0) {
		printf("Delay1 : %d\n",getPeDelay1(pdev));
		printf("Delay2 : %d\n",getPeDelay2(pdev));
	}
	else if (strcmp(arg1, "dly1") == 0) {
		if (arg2 && strcmp(arg2, "set") == 0) {
			pdev->delay1 = val;
			setPeDelay1(pdev,pdev->delay1);
		}
		else if (arg2 && strcmp(arg2, "+") == 0) {
			pdev->delay1 += 1;
			setPeDelay1(pdev,pdev->delay1);
		}
		else if (arg2 && strcmp(arg2, "-") == 0) {
			pdev->delay1 -= 1;
			setPeDelay1(pdev,pdev->delay1);
		}
		printf("Delay1 : %d\n",getPeDelay1(pdev));
		printf("Delay2 : %d\n",getPeDelay2(pdev));
	}
	else if (strcmp(arg1, "dly2") == 0) {
		if (arg2 && strcmp(arg2, "set") == 0) {
			pdev->delay2 = val;
			setPeDelay2(pdev,pdev->delay2);
		}
		else if (arg2 && strcmp(arg2, "+") == 0) {
			pdev->delay2 += 1;
			setPeDelay2(pdev,pdev->delay2);
		}
		else if (arg2 && strcmp(arg2, "-") == 0) {
			pdev->delay2 -= 1;
			setPeDelay2(pdev,pdev->delay2);
		}
		printf("Delay1 : %d\n",getPeDelay1(pdev));
		printf("Delay2 : %d\n",getPeDelay2(pdev));
	}
//    else if (strcmp(arg1, "tget") == 0) {
//		if (arg2 && strcmp(arg2, "set") == 0) {
//			pdev->lms_tget[path] = val;
//			setLmsTget(pdev, path, pdev->lms_tget[path]);
//		}
//		else if (arg2 && strcmp(arg2, "run") == 0) {
//			pdev->lms_tget_run = val;
//		}
//		else if (arg2 && strcmp(arg2, "def") == 0) {
//			pdev->lms_tget_def = val;
//		}
//		printf("%10s%6d \n","lms_tget", getLmsTget(pdev,path));
//		printf("%10s%6d \n","lms_def", pdev->lms_tget_def);
//		printf("%10s%6d \n","lms_run", pdev->lms_tget_run);
//	}
    else if (strcmp(arg1, "step") == 0) {
		if (arg2 && strcmp(arg2, "set") == 0) {
			pdev->lms_step[DL] = val;
			setPeStep(pdev, DL, pdev->lms_step[DL]);
		}
		//else if (arg2 && strcmp(arg2, "run") == 0) {
		//	pdev->lms_step_run = val;
		//}
		//else if (arg2 && strcmp(arg2, "def") == 0) {
		//	pdev->lms_step_def = val;
		//}
		printf("%10s%6d\n","step",getPeStep(pdev,DL));
		//printf("%10s%6x\n","def",pdev->lms_step_def);
		//printf("%10s%6x\n","run",pdev->lms_step_run);
	}
    else if (strcmp(arg1, "usr") == 0) {
		//if (arg2 && strcmp(arg2, "set") == 0) {
		//	setLteUsrGain(pdev,path,val);
		//}
		//else if (arg2 && strcmp(arg2, "all") == 0) {
		//	//pdev->usr_gain[DL][0] = (short)val;
		//	//setLteUsrGain(pdev,DL,pdev->usr_gain[DL][0]);
		//	//pdev->usr_gain[UL][0] = (short)val;
		//	//setLteUsrGain(pdev,UL,pdev->usr_gain[UL][0]);
		//}
		//showGainInfoTot(pdev,VERBOSE_USR);
	}
    else if (strcmp(arg1, "agc") == 0) {
		if (arg2 && strcmp(arg2, "on") == 0) {
			pdev->agc_onoff[path] = 1;					
			setPeAgcOnOff(pdev,path,pdev->agc_onoff[path]);
		}
		else if (arg2 && strcmp(arg2, "off") == 0) {
			pdev->agc_onoff[path] = 0;
			setPeAgcOnOff(pdev,path,pdev->agc_onoff[path]);
		}
		else if (arg2 && strcmp(arg2, "set") == 0) {
			pdev->agc_setp[path] = val;
			setPeAgcSetp(pdev,path,pdev->agc_setp[path]);
		}
		else if (arg2 && strcmp(arg2, "all") == 0) {
			pdev->agc_setp[DL] = val;
			pdev->agc_setp[UL] = val;
			setPeAgcSetp(pdev,DL,pdev->agc_setp[DL]);
			setPeAgcSetp(pdev,UL,pdev->agc_setp[UL]);
		}
		showGainInfo(pdev);
		printf("%10s","onoff");
		printf("%12s |", getPeAgcOnOff(pdev,DL) ? onoff[0]:onoff[1]);
		printf("%12s |", getPeAgcOnOff(pdev,UL) ? onoff[0]:onoff[1]);
		printf("\n");
        
		printf("%10s","agc setp");
		ival = getPeAgcSetp(pdev,DL);
		fval = abs(ival)%100;
		ival = ival/100;
		printf("%6d.%02d dB |",ival,fval);
		ival = getPeAgcSetp(pdev,UL);
		fval = abs(ival)%100;
		ival = ival/100;
		printf("%6d.%02d dB |",ival,fval);
		printf("\n");
	}
//    else if (strcmp(arg1, "dac") == 0) {
//		if (arg2 && strcmp(arg2, "on") == 0) {
//			pdev->dac_on = 1;
//			setLteDacOnOff(pdev,path,pdev->dac_on);
//			printf("path:%d onoff:%d\n",path,pdev->dac_on);
//		}
//		else if (arg2 && strcmp(arg2, "off") == 0) {
//			pdev->dac_on = 0;
//			setLteDacOnOff(pdev,path,pdev->dac_on);  
//			printf("path:%d onoff:%d\n",path,pdev->dac_on);
//		}
//		showCfgInfoTot(pdev, VERBOSE_DAC);
//	}
//    else if (strcmp(arg1, "ps800") == 0) {
//        setBandwidth(pdev, val);
//        printf("ps800 B.W:%d\n",val);
//	}
//	else if (strcmp(arg1, "mask") == 0) {
//		if (arg2 && strcmp(arg2, "on") == 0) {
//			pdev->lte_mask = 1;
//			setLteMask(pdev,DL,pdev->lte_mask);
//			setLteMask(pdev,UL,pdev->lte_mask);
//		}
//		else if (arg2 && strcmp(arg2, "off") == 0) {
//			pdev->lte_mask = 0;
//			setLteMask(pdev,DL,pdev->lte_mask);
//			setLteMask(pdev,UL,pdev->lte_mask);
//		}
//	}
//	else if (strcmp(arg1, "save") == 0) {
//		saveLteInfo(pdev);
//	}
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
			showGainInfo(pdev);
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
//    else if (strcmp(arg1, "loop1") == 0) {
// 		if (arg2 && strcmp(arg2, "on") == 0) {
//			setLteLoop1OnOff(1);
//		}
//		else if (arg2 && strcmp(arg2, "off") == 0) {
//			setLteLoop1OnOff(0);
//		}
//    }
//    else if (strcmp(arg1, "loop2") == 0) {
// 		if (arg2 && strcmp(arg2, "on") == 0) {
//			setLteLoop2OnOff(1);
//		}
//		else if (arg2 && strcmp(arg2, "off") == 0) {
//			setLteLoop2OnOff(0);
//		}
//    }
//    else if (strcmp(arg1, "psc") == 0) {
//		if (arg2 && strcmp(arg2, "+") == 0) {
//			setAdcPsc();
//		}
//    }
//	else if (strcmp(arg1, "ilc") == 0) {
//		if (arg2 && strcmp(arg2, "on") == 0) {
//    		setIlcOnOff(pdev,DL,1);
//    		setIlcOnOff(pdev,UL,1);
//    	}
//		else if (arg2 && strcmp(arg2, "off") == 0) {
//    		setIlcOnOff(pdev,DL,0);
//    		setIlcOnOff(pdev,UL,0);
//		}
//		else if (arg2 && strcmp(arg2, "set") == 0) {
//			pdev->ilc_tget[path] = val;
//			setLteIlcTget(pdev,path,pdev->ilc_tget[path]);
//		}
//		else if (arg2 && strcmp(arg2, "xth") == 0) {
//			pdev->ilc_xth[path] = (short)val;
//			setLteIlcXth(pdev,path,val);
//		}
//    }
//    else if (strcmp(arg1, "blk") == 0) {
//		/* LTE NCO�� ���ϸ޸𸮿� CPU�� sin/cos ���̺��� Writing�ϴ� ������. �� �޸� ������ 2048,32bit Size �̴�. */
//		showRegInfo(0/*lte_reg_desc*/,pdev->lte_reg_base[DL]+0x8000,1024);
//    }
//    else if (strcmp(arg1, "pwr") == 0) {
//		//showRegInfo(0/*lte_reg_desc*/,pdev->lte_pwr_base[DL],64);
//		//showRegInfo(0/*lte_reg_desc*/,pdev->lte_pwr_base[UL],64);
//    }
    return(rval);
}

#endif

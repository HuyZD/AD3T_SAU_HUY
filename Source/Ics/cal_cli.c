#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include "cal.h"

static unsigned int cal_reg_base[2] = {0x88000,0x88040};
static unsigned int cal_pwr_base[2] = {0x88080,0x880A0};
static unsigned int cal_coe_base[2] = {0x89000,0x8A000};

int CurrentCal = BAND2;

/* 4개의 밴드를 지원한다. 각 밴드는 최대 4개의 SB(Service Block)를 가지고 있다.  */
static struct cal_struct cal_dev[4];

struct cal_struct *getCalDev(int band)
{
	return (&cal_dev[band]);
}

void init_cal(void)
{
	struct cal_struct 	*pdev;
	unsigned int 		path;

	pdev = getCalDev(BAND2);
	for (path=0;path<2;path++) {
		pdev->cal_reg_base[path] 	= cal_reg_base[path];
		pdev->cal_reg_size 	= 16;
		
		pdev->cal_pwr_base[path] 	= cal_pwr_base[path];
		pdev->cal_pwr_size 	=  8;
		
		pdev->cal_coe_base[path] 	= cal_coe_base[path];
		pdev->cal_coe_size 	= 16;
	}
	pdev->psa_reg_base = 0xF8000;
	pdev->psa_reg_size = 32;

	//loadCalCoe(pdev);
}

static void showPwrInfo(struct cal_struct *pdev, int verbose)
{
	char buf[32];
	int path;

	if (verbose) {
		printf("%10s","|");
		for (path=0;path<2;path++) {
			printf("%10s","-------------------------|");
		}
		printf("\n");
		printf("%10s","Path |");
		for (path=0;path<2;path++) {
			printf("%17s        |",(path == DL) ? "DownLink":"UpLink");
		}
		printf("\n");
		printf("%10s","|");
		for (path=0;path<2;path++) {
			printf("%10s","-------------------------|");
		}
		printf("\n");
		printf("%10s","Power |");
		for (path=0;path<2;path++) {
			printf("%13s%13s","Peak |","RMS |");
		}
		printf("\n");
		//printf("%10s","adc |");
		//for (path=0;path<2;path++) {
		//	printf("%20s dBm |",showfloat(buf,getLteAdcPwr(pdev,path)));	
		//}
		//printf("\n");
		printf("%10s","ddc |");
		for (path=0;path<2;path++) {
			printf("%20s dBm |",showfloat(buf,getCalDdcPwr(pdev,path)));		
		}
		printf("\n");
		printf("%10s","lms |");
		for (path=0;path<2;path++) {
			printf("%20s dBm |",showfloat(buf,getCalLmsPwr(pdev,path)));
		}
		printf("\n");
		printf("%10s","man |");
		for (path=0;path<2;path++) {
			printf("%20s dBm |",showfloat(buf,getCalManPwr(pdev,path)));
		}
		printf("\n");
		printf("%10s","ref |");
		for (path=0;path<2;path++) {
			printf("%20s dBm |",showfloat(buf,getCalRefPwr(pdev,path)));
		}
		printf("\n");
	}
}

//int signext(short val)
//{
//	int ret;
//	
//	ret = val;
//	
//	ret = (ret & 0x8000) ? (ret | 0xffff0000) : ret;
//	return (ret);
//}
//
static void showGainInfo(struct cal_struct *pdev, int verbose)
{
	char 	buf[32];   
	int		path;

	if (verbose) {
		printf("\n");
		printf("%10s","err |");
		for (path=0;path<2;path++) {
			printf(" %20s dB |",showfloat(buf,getCalManGain(pdev,path)));
		}
		printf("\n");
		
		printf("%10s","cnj |");
		for (path=0;path<2;path++) {
			printf(" %20s dB |",showfloat(buf,getCalRefGain(pdev,path)));
		}
		printf("\n");

		printf("%10s","mgc |");
		for (path=0;path<2;path++) {
			printf(" %20s dB |",showfloat(buf,getCalMgcGain(pdev,path)));
		}
		printf("\n");
		
		printf("%10s","rgc |");
		for (path=0;path<2;path++) {
			printf(" %20s dB |",showfloat(buf,getCalRgcGain(pdev,path)));
		}
		printf("\n");
	}
}

void showCalInfo(struct cal_struct *pdev)
{
	//printf("LMS Tget Def: %7d | %7d |\n",getCalTgetDef(pdev,DL),getCalTgetDef(pdev,UL));
	//printf("LMS Tget Run: %7d | %7d |\n",getCalTgetRun(pdev,DL),getCalTgetRun(pdev,UL));
	printf("LMS Step Def: %7d | %7d |\n",getCalStepDef(pdev,DL),getCalStepDef(pdev,UL));
	printf("LMS Step Run: %7d | %7d |\n",getCalStepRun(pdev,DL),getCalStepRun(pdev,UL));
	printf("\n");
	//printf("LMS Tget Now: %7d | %7d |\n",getCalTgetNow(pdev,DL),getCalTgetNow(pdev,UL));
	printf("LMS Step Now: %7d | %7d |\n",getCalStepNow(pdev,DL),getCalStepNow(pdev,UL));
}

///* showRegInfo()
// * fpga 내부의 레지스터 값들을 읽는다. 
// */
//void showRegInfo(const char *desc[], unsigned int reg_base, unsigned int reg_size)
//{
//    //int i;
//	//
//    //for (i=0;i<reg_size;i++) {
//	//    printf("  %x:  %x\r\n", i, *(unsigned char *)(reg_base+i));
//    //}
//    int i;
//	
//    for (i=0;i<reg_size;i++) {
//    	if (i%8 == 0) {
//    		printf("0x%04X: ", (reg_base+i*2));
//    	}
//
//	    printf("%04x ", *(unsigned short *)(reg_base+i*2));
//
//    	if (i%8 == 7) {
//    		printf("\n");
//    	}
//    }
//}
//

char *_CalHelp[] = {
    "Cal",
    "-[c:] -[v:] -[p:]",
    "",
    "Options:",
    "-c channel  specifiy fa 1 ~ 4",
    "-v value    specifiy value",
    "-p path     fwd or rvs path",
    "",
    "Operations:",
    "band,dev,sb,coe",
	"on/off,coe", 
	"info", 
	"dly1,dly2,dly", 
	"load,save", 
    "",
    "NOTE: none",
    0
};

int 
_Cal(int argc, char *argv[])
{
    char 				*arg1,*arg2;
    int 				opt;
    int 				rval=0;
    int 				i;
	int 				path=0,val=0;
    struct stat 		sb;
	FILE    			*pFile;
    char    			*fname=NULL;
	long				fsize = 0;
	char    			*f_buffer;
	struct cal_struct 	*pdev;
	
	/* File Save */
	int					fd;

	int ival,fval;
	
    if (argc < 2) {
        printf("No arguments, exiting... use help\n");
        return(0);
    }

	pdev = getCalDev(CurrentCal);

    while((opt=getopt(argc,argv,"duc:v:F:")) != -1) {
        switch (opt) {
        case 'F':
            fname = optarg;
            break;
        case 'd':
            path = DL;
            break;
        case 'u':
            path = UL;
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
    
    if (strcmp(arg1, "band") == 0 || strcmp(arg1, "dev") == 0) {
        int tmpdev;
        if (argc == 3) {
            tmpdev = atoi(argv[2]);
            if (tmpdev < 2) {
                CurrentCal = tmpdev;
			}
            printf("Subsequent ics ops apply to dev %d\n",CurrentCal);
        }
        else 
            printf("Current ics dev: %d\n",CurrentCal);
	}
    else if (strcmp(arg1, "reg") == 0) {
		showRegInfo(0/*ics_reg_desc*/,pdev->cal_reg_base[DL],pdev->cal_reg_size);
		showRegInfo(0/*ics_reg_desc*/,pdev->cal_reg_base[UL],pdev->cal_reg_size);
		printf("\n");
		showRegInfo(0/*ics_reg_desc*/,pdev->cal_pwr_base[DL],pdev->cal_pwr_size);
		showRegInfo(0/*ics_reg_desc*/,pdev->cal_pwr_base[UL],pdev->cal_pwr_size);
	}
	else if (strcmp(arg1, "on") == 0) {
    	setCalOnOff(pdev,DL,1);   
    	setCalOnOff(pdev,UL,1);   
    }
	else if (strcmp(arg1, "off") == 0) {
    	setCalOnOff(pdev,DL,0);  
    	setCalOnOff(pdev,UL,0);  
    }
    else if (strcmp(arg1, "step") == 0) {
		if (strcmp(arg2, "run") == 0) {
			pdev->lms_step_run[DL] = val;
			pdev->lms_step_run[UL] = val;
			setCalStepNow(pdev, DL, pdev->lms_step_run[DL]);   
			setCalStepNow(pdev, UL, pdev->lms_step_run[UL]);
		}
		else if (strcmp(arg2, "def") == 0) {
			pdev->lms_step_def[DL] = val;
			pdev->lms_step_def[UL] = val;
			setCalStepNow(pdev, DL, pdev->lms_step_def[DL]);   
			setCalStepNow(pdev, UL, pdev->lms_step_def[UL]);
		}
		showCalInfo(pdev);
	}
	else if (strcmp(arg1, "coe") == 0) {
		showCalCoe(pdev);
    }
	else if (strcmp(arg1, "dly") == 0) {
		printf("delay1 = %4d\n",getCalDelay1(pdev));
		printf("delay2 = %4d\n",getCalDelay2(pdev));
    }
	else if (strcmp(arg1, "dly1") == 0) {
		static short delay1=0;
		if (strcmp(arg2, "set") == 0) {
			delay1 = val;
			setCalDelay1(pdev,delay1);
		}
		else if (strcmp(arg2, "+") == 0) {
			delay1 += 1;
			setCalDelay1(pdev,delay1);
		}
		else if (strcmp(arg2, "-") == 0) {
			delay1 -= 1;
			setCalDelay1(pdev,delay1);
		}
		printf("delay1 = %4d\n",getCalDelay1(pdev));
		printf("delay2 = %4d\n",getCalDelay2(pdev));
    }
    else if (strcmp(arg1, "agc") == 0) {
		if (strcmp(arg2, "on") == 0) {
			setCalAgcOnOff(pdev,DL,1);
			setCalAgcOnOff(pdev,UL,1);
		}
		else if (strcmp(arg2, "off") == 0) {
			setCalAgcOnOff(pdev,DL,0);
			setCalAgcOnOff(pdev,UL,0);
		}
		else if (strcmp(arg2, "set") == 0) {
			setCalAgcSetp(pdev,DL,val);
			setCalAgcSetp(pdev,UL,val);
		}
		printf("%10s","On/Off");
		ival = getCalAgcOnOff(pdev,DL);
		printf("%12s |",ival ? "On" : "Off");
		ival = getCalAgcOnOff(pdev,UL);
		printf("%12s |",ival ? "On" : "Off");
		printf("\n");
		printf("%10s","agc setp");
		ival = getCalAgcSetp(pdev,DL);
		fval = abs(ival)%100;
		ival = ival/100;
		printf("%6d.%02d dB |",ival,fval);
		ival = getCalAgcSetp(pdev,UL);
		fval = abs(ival)%100;
		ival = ival/100;
		printf("%6d.%02d dB |",ival,fval);
		printf("\n\n");
	}
    else if (strcmp(arg1, "info") == 0) {
		//showFaLvl();
    
    	//if (pdev->band_info[CurrentSB].type == 'w') {
		//	showPwrInfo(pdev,1);
		//	showGainInfo(pdev,1);
		//	showPwrInfo(pdev,1);
		//	showGainInfo(pdev,1);
		//}
    	//else if (pdev->band_info[CurrentSB].type == 'l') {
			showPwrInfo(pdev,1);
			showGainInfo(pdev,1);
    	//}
	}
	else if (strcmp(arg1, "load") == 0) {
		struct cal_file coe;
    	
		fd = open("/data/app/cal.coe",O_RDWR|O_SYNC|O_CREAT,777);
		if(fd > 0) {
    		fsize=read(fd,(void *)&coe,sizeof(struct cal_file));
			close(fd);
    		
			printf("Nco : %2d\n",(int)coe.nco);
			printf("Size : %2d\n",(int)coe.size);
			for (i=0;i<coe.size;i++) {
				printf("%4d> %6d %6d|%6d %6d|\n",i,coe.hi[DL][i],coe.hq[DL][i],coe.hi[UL][i],coe.hq[UL][i]);
			}
    	}
    	else {
			printf( "read() open cal.coe fail\n");
    	}
	}
 	else if (strcmp(arg1, "save") == 0) {
		char 			buf[32];
		int 			num;
		struct cal_file coe;
        
		num = getCalCoe(pdev,&coe);
		printf("\n%5s"," ");
		printf("%s\n","|<--Downlink-->|<---Uplink-->|");
		printf("\n");
		for (i=0;i<num;i++) {
			printf("%4d> %6d %6d|%6d %6d|\n",i,coe.hi[DL][i],coe.hq[DL][i],coe.hi[UL][i],coe.hq[UL][i]);
		}
  		
  		/* Store To File System */
		fd = open("/data/app/cal.coe",O_RDWR|O_SYNC|O_CREAT,777);
		
		if(fd > 0) {
			write(fd,(void *)&coe,sizeof(struct cal_file));
			close(fd);
    	}
    	else {
			printf("write() open cal.coe fail\n");
    	}
	}
	else if (strcmp(arg1, "def") == 0) {
		pdev = getCalDev(CurrentCal);
		loadCalCoeDef(pdev);
	}
	else if (strcmp(arg1, "force") == 0) {
		pdev = getCalDev(CurrentCal);
		loadCalCoe(pdev);
	}
	//else if (strcmp(arg1, "force") == 0) {
	//	static short hi[16] = {  338,-1299, 2638,-3108,    0, 9966,-12869,    2, 7232,-2260,  192, 1716,-2429, 2043,-1191,  475};
	//	static short hq[16] = {  113,    0, -819, 2449,-4465,    0, 31532,    0, 1564,   -1,-1234, 1282, -785,  389,   47,   95};
  	//	//int band;
  	//	//
  	//	//for (band=0;band<2;band++) {
	//		
	//		pdev = getIcsDev(BAND2);
	//		loadCalCoeForce(pdev,DL,hi,hq);
	//		//loadCalCoeDef(pdev,UL);
	//	//}
	//}
	else if (strcmp(arg1, "init") == 0) {
		//startCal(pdev, path, 1);
	}
    return(rval);
}

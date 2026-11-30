/*	cal_api.c
 *	Repeater API
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <time.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <netinet/in.h>
#include <ifaddrs.h>
#include <sys/time.h>
#include <time.h>
#include <pthread.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <math.h>
#include "cal.h"
#include "fpga.h"

void setCalOnOff(struct cal_struct *pdev, int path, int onoff)
{
    unsigned int ctrl;
    unsigned int ioaddr;
    
	ioaddr = pdev->cal_reg_base[path] + CAL_CONFIG0;
	ctrl = FPGA_inl(ioaddr);
	ctrl = (onoff == 0) ? (ctrl & ~ICS_ON) : (ctrl | ICS_ON);
	
	FPGA_outl(ioaddr,ctrl);
}
void setCalStepNow(struct cal_struct *pdev, int path, int set)
{          
    unsigned int 	ioaddr;
    unsigned int	iodata;	
           
    ioaddr = pdev->cal_reg_base[path] + CAL_LMS_NOW;
    iodata = FPGA_inl(ioaddr);
    iodata &= ~0x00ff0000;
    iodata |= (set << 16);
    FPGA_outl(ioaddr, iodata);
}          
int getCalStepDef(struct cal_struct *pdev, int path)					/* 실험에 의해 결정된 LMS_STEP 디폴트 값을 일거온다. ISO 확보시 Step 값 		*/
{          																/* ISO 확보시에는 Step 값을 키워서 Coef를 거의 0에 가깝게 바꿔놔야 EVM이 좋다.	*/
    unsigned int 	ioaddr;
    unsigned int	iodata;	
           
    ioaddr = pdev->cal_reg_base[path] + CAL_LMS_STEP;
    iodata = FPGA_inl(ioaddr);
    iodata = (iodata >>  0) & 0xff;
    return iodata;
}          
int getCalStepRun(struct cal_struct *pdev, int path)					/* 실험에 의해 결정된 LMS_STEP RUN 값을 일거온다. G=ISO+15 Step 값 		*/
{          
    unsigned int 	ioaddr;
    unsigned int	iodata;	
           
    ioaddr = pdev->cal_reg_base[path] + CAL_LMS_STEP;
    iodata = FPGA_inl(ioaddr);
    iodata = (iodata >> 16) & 0xff;
    return iodata;
}          
int getCalStepNow(struct cal_struct *pdev, int path)
{          
    unsigned int 	ioaddr;
    unsigned int	iodata;	
           
    ioaddr = pdev->cal_reg_base[path] + CAL_LMS_NOW;
    iodata = FPGA_inl(ioaddr);
    iodata = (iodata >> 16) & 0xff;
    return iodata;
}          

////////////////////////////////////////////////////////////////////////////////////////
////	AGC API
////////////////////////////////////////////////////////////////////////////////////////
void setCalAgcOnOff(struct cal_struct *pdev, int path, int onoff)
{
    unsigned short ctrl;
    unsigned int ioaddr;
    
    ioaddr = pdev->cal_reg_base[path] + CAL_CONFIG0;
    ctrl = FPGA_inl(ioaddr);
	ctrl = (onoff == 0) ? (ctrl & ~AGC_ON) : (ctrl | AGC_ON);
    FPGA_outl(ioaddr,ctrl);
}
int getCalAgcOnOff(struct cal_struct *pdev, int path)
{
    unsigned int ctrl;
    unsigned int ioaddr;
    
    ioaddr = pdev->cal_reg_base[path] + CAL_CONFIG0;
    ctrl = FPGA_inl(ioaddr);

	return (ctrl & AGC_ON) ? 1:0;
}
void setCalAgcSetp(struct cal_struct *pdev, int path, int set)
{          
    double set_point;
    unsigned int set_word;
    unsigned int ioaddr;
    
    ioaddr = pdev->cal_reg_base[path] + CAL_AGC_SETP;  
    set_point = ((double)set/2000.0);
   	set_word = (unsigned int)(pow(10.0,set_point) * 32767);
       
    FPGA_outl(ioaddr, set_word*set_word);
}          
int getCalAgcSetp(struct cal_struct *pdev, int path)
{        
    double target;
    unsigned int ioaddr;
           
   	ioaddr = pdev->cal_reg_base[path] + CAL_AGC_SETP;
         
    target = (double)FPGA_inl(ioaddr);
    target = sqrt(target);
    target = target / 32767.0;
         
    target = 20*log10(target);
    return (int)(target * 100);
}        
//////////////////////////////////////////////////////////////////////////////////////
//	Power Meter API
//////////////////////////////////////////////////////////////////////////////////////
int getCalDdcPwr(struct cal_struct *pdev, int path)
{
    unsigned int ioaddr, iodata;
    int pwr;
    
    ioaddr = pdev->cal_pwr_base[path] + CAL_DDC_PWR;
    iodata = FPGA_inl(ioaddr);
    pwr = cal_power(iodata);
    return (pwr);
}
int getCalLmsPwr(struct cal_struct *pdev, int path)
{
    unsigned int ioaddr, iodata;
    int pwr;
    
    ioaddr = pdev->cal_pwr_base[path] + CAL_LMS_PWR;
    iodata = FPGA_inl(ioaddr);
    pwr = cal_power(iodata);
    return (pwr);
}
int getCalManPwr(struct cal_struct *pdev, int path)
{
    unsigned int ioaddr, iodata;
    int pwr = 0;
    
    ioaddr = pdev->cal_pwr_base[path] + CAL_MAN_PWR;
    iodata = FPGA_inl(ioaddr);
    pwr = cal_power(iodata);

    return (pwr);
}
int getCalRefPwr(struct cal_struct *pdev, int path)
{
    unsigned int ioaddr, iodata;
    int pwr = 0;
    
    ioaddr = pdev->cal_pwr_base[path] + CAL_REF_PWR;
    iodata = FPGA_inl(ioaddr);
    pwr = cal_power(iodata);

    return (pwr);
}
//////////////////////////////////////////////////////////////////////////////////////
//	Delay1,2 API
//////////////////////////////////////////////////////////////////////////////////////
void setCalDelay1(struct cal_struct *pdev, int delay)
{
    unsigned int ioaddr, iodata;
    
   	ioaddr = pdev->cal_reg_base[DL] + CAL_DELAY1;
    iodata = FPGA_inl(ioaddr);
    iodata &= ~0x00000fff;
    iodata |= (delay << 0);
    FPGA_outl(ioaddr,iodata);
}
int getCalDelay1(struct cal_struct *pdev)
{
    unsigned int ioaddr, iodata;
    
   	ioaddr = pdev->cal_reg_base[DL] + CAL_DELAY1;
   	iodata = FPGA_inl(ioaddr);
    iodata = (iodata >> 0) & 0xfff;
    
    return (iodata);
}
void setCalDelay2(struct cal_struct *pdev, int delay)
{
    unsigned int ioaddr, iodata;
    
   	ioaddr = pdev->cal_reg_base[DL] + CAL_DELAY2;
    iodata = FPGA_inl(ioaddr);
    iodata &= ~0x0fff0000;
    iodata |= (delay << 16);
    FPGA_outl(ioaddr,iodata);
}

int getCalDelay2(struct cal_struct *pdev)
{
    unsigned int ioaddr, iodata;
    
   	ioaddr = pdev->cal_reg_base[DL] + CAL_DELAY2;
   	iodata = FPGA_inl(ioaddr);
    iodata = (iodata >> 16) & 0xfff;
    return (iodata);
}
//////////////////////////////////////////////////////////////////////////////////////
//	Gain API
//////////////////////////////////////////////////////////////////////////////////////
/* 	getCalManGain()
 *	현재 각 FA의 DSP ALC의 이득값을 구한다. 
 *	ALC의 최대 이득은 0dB이다.
 */
int getCalManGain(struct cal_struct *pdev, int path)
{          
    double gain;
    unsigned int ioaddr;
    unsigned int iodata=0;
           
    ioaddr = pdev->cal_reg_base[path] + CAL_MAN_GAIN;
    iodata = FPGA_inl(ioaddr);
    iodata = (iodata >>  0)& 0xffff;
    if (!iodata) {
    	gain = 0xffff;
		gain = gain / (2047.0);		//ALC 0dB Gain
    }
    else {
    	gain = (double)iodata;
		
		gain = gain / (2047.0);		//ALC 30dB Gain
		//gain = gain / (4095.0);		//ALC 24dB Gain
		//gain = gain / (8191.0);			//ALC 18dB Gain
		//gain = gain / (16383.0);		//ALC 12dB Gain
		//gain = gain / (32767.0);		//ALC 6dB Gain
		//gain = gain / (65535.0);		//ALC 0dB Gain
    }
    
    gain = 20*log10(gain);
    	
    return (int)(gain * 100);
}
int getCalRefGain(struct cal_struct *pdev, int path)
{          
    double gain;
    unsigned int ioaddr;
    unsigned int iodata=0;
           
    ioaddr = pdev->cal_reg_base[path] + CAL_REF_GAIN;
    iodata = FPGA_inl(ioaddr);
    iodata = (iodata >> 16)& 0xffff;
    if (!iodata) {
    	gain = 0xffff;
		gain = gain / (2047.0);			//ALC 0dB Gain
    }
    else {
    	gain = (double)iodata;
		
		gain = gain / (2047.0);			// 30dB Gain
		//gain = gain / (4095.0);		// 24dB Gain
		//gain = gain / (8191.0);		// 18dB Gain
		//gain = gain / (16383.0);		// 12dB Gain
		//gain = gain / (32767.0);		// 6dB Gain
		//gain = gain / (65535.0);		// 0dB Gain
    }
    
    gain = 20*log10(gain);
    	
    return (int)(gain * 100);
}
int getCalMgcGain(struct cal_struct *pdev, int path)
{          
    double gain;
    unsigned int ioaddr;
    unsigned int iodata=0;
       
	ioaddr = pdev->cal_reg_base[path] + CAL_MGC_GAIN;
    iodata = FPGA_inl(ioaddr);
    iodata = (iodata >>  0)& 0xffff;

    if (!iodata) {
    	gain = 0.0001;
    }
    else {
    	gain = (double)iodata;
    	
    	gain = gain / (2047.0);		//AGC 30dB Gain
    	//gain = gain / (4095.0);		//AGC 24dB Gain
    	//gain = gain / (8191.0);		//AGC 18dB Gain
    	//gain = gain / (16383.0);		//AGC 12dB Gain
    	//gain = gain / (32767.0);		//AGC 6dB Gain
    	//gain = gain / (65535.0);		//AGC 0dB Gain    
	}

    gain = 20*log10(gain);

    return (int)(gain * 100);
}
int getCalRgcGain(struct cal_struct *pdev, int path)
{          
    double gain;
    unsigned int ioaddr;
    unsigned int iodata=0;
       
    ioaddr = pdev->cal_reg_base[path] + CAL_RGC_GAIN;
    
    iodata = FPGA_inl(ioaddr);
    iodata = (iodata >> 16)& 0xffff;
    if (!iodata) {
    	gain = 0.0001;
    }
    else {
    	gain = (double)iodata;
    	
    	gain = gain / (2047.0);		//AGC 30dB Gain
    	//gain = gain / (4095.0);		//AGC 24dB Gain
    	//gain = gain / (8191.0);		//AGC 18dB Gain
    	//gain = gain / (16383.0);		//AGC 12dB Gain
    	//gain = gain / (32767.0);		//AGC 6dB Gain
    	//gain = gain / (65535.0);		//AGC 0dB Gain    
	}

    gain = 20*log10(gain);

    return (int)(gain * 100);
}

static unsigned int coef_up[4][2]={{0x000001,0x000002},{0x000004,0x000008},{0x000010,0x000020},{0x000040,0x000080}};
static unsigned int coef_ld[4][2]={{0x000100,0x000200},{0x000400,0x000800},{0x001000,0x002000},{0x004000,0x008000}};
static unsigned int coef_we[4][2]={{0x010000,0x020000},{0x040000,0x080000},{0x100000,0x200000},{0x400000,0x800000}};

static void COEF_WE(struct cal_struct *pdev, int path)
{
    unsigned int ioaddr;
    unsigned int iodata;

    ioaddr = pdev->psa_reg_base + 0x50;
	iodata = FPGA_inl(ioaddr);
	iodata = (path==DL) ? (iodata | coef_we[0][DL]) : (iodata | coef_we[0][UL]);
    FPGA_outl(ioaddr, iodata);
	iodata = (path==DL) ? (iodata & ~coef_we[0][DL]) : (iodata & ~coef_we[0][UL]);
    FPGA_outl(ioaddr, iodata);
}
static void COEF_LD(struct cal_struct *pdev, int path)
{
    unsigned int ioaddr;
    unsigned int iodata;

    ioaddr = pdev->psa_reg_base + 0x50;
	iodata = FPGA_inl(ioaddr);
	iodata = (path==DL) ? (iodata | coef_ld[0][DL]) : (iodata | coef_ld[0][UL]);
    FPGA_outl(ioaddr, iodata);
	iodata = (path==DL) ? (iodata & ~coef_ld[0][DL]) : (iodata & ~coef_ld[0][UL]);
    FPGA_outl(ioaddr, iodata);
}
static void COEF_UP(struct cal_struct *pdev, int path)
{
    unsigned int ioaddr;
    unsigned int iodata;

    ioaddr = pdev->psa_reg_base + 0x50;
	iodata = FPGA_inl(ioaddr);
	iodata = (path==DL) ? (iodata | coef_up[0][DL]) : (iodata | coef_up[0][UL]);
    FPGA_outl(ioaddr, iodata);
	iodata = (path==DL) ? (iodata & ~coef_up[0][DL]) : (iodata & ~coef_up[0][UL]);
    FPGA_outl(ioaddr, iodata);
}

/* loadCalCoeDef()
 * Coef 값이 저장되어 있는 파일이 없으면 초기 값으로 Coef값을 설정해줘야 입력으로 신호가 들어온다. 
 * 초기값은 첫번째 Tap에 1을 설정하고, 다른 Tap에는 0을 설정한다. 
 */
int loadCalCoeDef(struct cal_struct *pdev)
{
    int 			i=0,j=0,path=0;
	unsigned int 	iodata;
	int 			numb_tap;
	int 			unit_tap;
	int				offset;
	int				coef;
	
	iodata = FPGA_inl(pdev->psa_reg_base + 0x54);  	//	C_REG5
	offset = (iodata >> 10) & 0x3f;
	numb_tap = (iodata >> 5) & 0x1f;
	unit_tap = (iodata >> 0) & 0x1f;
#if 1
	printf("NUMB_TAP : %d\n",numb_tap);
	printf("UNIT_TAP : %d\n",unit_tap);
	printf("OFFSET   : %d\n",offset);
#endif
    for(path=0;path<2;path++) {
    	for(i=0;i<numb_tap;i++) {
    		for(j=0;j<unit_tap;j++) {
    			if (i==0 && j==0) {
    				/* 첫번째 Coef 는 1을 넣음.*/
    				coef = (0 << 16) | 32767;
    				FPGA_outl(pdev->psa_reg_base + 0x58, coef);
    				COEF_WE(pdev,path);
    			}
    			else if (i==numb_tap-1 && j==unit_tap-1) {
    				/* 마지막 Coef 는 LD */
    				coef = (0 << 16) | 0;
    				FPGA_outl(pdev->psa_reg_base + 0x58, coef);
    				COEF_LD(pdev,path);
    			}
    			else if (j==unit_tap-1) {
    				/* 마지막 UNIT_TAP에는 Wrap */
    				coef = (0 << 16) | 0;
    				FPGA_outl(pdev->psa_reg_base + 0x58, coef);
					COEF_UP(pdev,path);
    			}
    			else {
    				coef = (0 << 16) | 0;
    				FPGA_outl(pdev->psa_reg_base + 0x58, coef);
    				COEF_WE(pdev,path);
    			}
    		}
    	}
    }
    return (0);
}

///* loadCalCoeForce()
// * Coef 값이 저장되어 있는 파일이 없으면 초기 값으로 Coef값을 설정해줘야 입력으로 신호가 들어온다. 
// * 초기값은 첫번째 Tap에 1을 설정하고, 다른 Tap에는 0을 설정한다. 
// */
//int loadCalCoeForce(struct cal_struct *pdev, int path, short hi[], short hq[])
//{
//    int 			i=0,j=0;
//	unsigned int 	iodata;
//	int 			numb_tap;
//	int 			unit_tap;
//	int				offset;
//	
//	iodata = FPGA_inl(pdev->psa_reg_base + B_REG5);
//	offset = (iodata >> 10) & 0x3f;
//	numb_tap = (iodata >> 5) & 0x1f;
//	unit_tap = (iodata >> 0) & 0x1f;
//#if 1
//	printf("NUMB_TAP : %d\n",numb_tap);
//	printf("UNIT_TAP : %d\n",unit_tap);
//	printf("OFFSET   : %d\n",offset);
//#endif
//    for(i=0;i<numb_tap;i++) {
//    	for(j=0;j<unit_tap;j++) {
//    		if (i==0 && j==0) {
//    			/* 첫번째 Coef 는 1을 넣음.*/
//    			FPGA_outl(pdev->psa_reg_base + B_REG6, hi[i*unit_tap+j]);
//    			FPGA_outl(pdev->psa_reg_base + B_REG7, hq[i*unit_tap+j]);
//    			COEF_WE(pdev,path);
//    		}
//    		else if (i==numb_tap-1 && j==unit_tap-1) {
//    			/* 마지막 Coef 는 LD */
//    			FPGA_outl(pdev->psa_reg_base + B_REG6, hi[i*unit_tap+j]);
//    			FPGA_outl(pdev->psa_reg_base + B_REG7, hq[i*unit_tap+j]);
//    			COEF_LD(pdev,path);
//    		}
//    		else if (j==unit_tap-1) {
//    			/* 마지막 UNIT_TAP에는 Wrap */
//    			FPGA_outl(pdev->psa_reg_base + B_REG6, hi[i*unit_tap+j]);
//    			FPGA_outl(pdev->psa_reg_base + B_REG7, hq[i*unit_tap+j]);
//				COEF_UP(pdev,path);
//    		}
//    		else {
//    			FPGA_outl(pdev->psa_reg_base + B_REG6, hi[i*unit_tap+j]);
//    			FPGA_outl(pdev->psa_reg_base + B_REG7, hq[i*unit_tap+j]);
//    			COEF_WE(pdev,path);
//    		}
//    		printf("%2d \n",i*numb_tap+j);
//    	}
//    }
//    printf("\n");
//    return (0);
//}

/* loadCalCoe()
 * 해당 Band의 DL/UL 경로에 파일로 저장되어 있는 coef 값을 설정한다. 
 * Full Band인 경우 SB는 항상 0이어야 한다. 이때 NCO값은 의미가 없음. 
 */
char *fname[2] = {"Downlink","Uplink"};

int loadCalCoe(struct cal_struct *pdev)
{
	char 				buf[32];
	int					fd,fsize;
	int					i,j,path;
	unsigned int 		iodata;
	int 				numb_tap;
	int 				unit_tap;
	int					offset;
	unsigned int		hi,hq,coef;
	struct cal_file 	coe;

	fd = open("/data/app/cal.coe",O_RDWR|O_SYNC|O_CREAT,777);
	if(fd > 0) {
    	fsize=read(fd,(void *)&coe,sizeof(struct cal_file));
		close(fd);
		for (i=0;i<coe.size;i++) {
			printf("%4d> %6d %6d|%6d %6d|\n",i,coe.hi[DL][i],coe.hq[DL][i],coe.hi[UL][i],coe.hq[UL][i]);
		}

		iodata = FPGA_inl(pdev->psa_reg_base + 0x54);  	//	C_REG5
		offset = (iodata >> 10) & 0x3f;
		numb_tap = (iodata >> 5) & 0x1f;
		unit_tap = (iodata >> 0) & 0x1f;
		
    	for(path=0;path<2;path++) {
    		for(i=0;i<numb_tap;i++) {
    			for(j=0;j<unit_tap;j++) {
    				if (i==numb_tap-1 && j==unit_tap-1) {
    					/* 마지막 Coef 는 LD */
    					hi = coe.hi[path][i*unit_tap+j];
    					hq = coe.hq[path][i*unit_tap+j];
						coef = (hq << 16) | hi;
    					FPGA_outl(pdev->psa_reg_base + 0x58, coef);
    					COEF_LD(pdev,path);
    				}
    				else if (j==unit_tap-1) {
    					/* 마지막 UNIT_TAP에는 Wrap */
    					hi = coe.hi[path][i*unit_tap+j];
    					hq = coe.hq[path][i*unit_tap+j];
						coef = (hq << 16) | hi;
    					FPGA_outl(pdev->psa_reg_base + 0x58, coef);
						COEF_UP(pdev,path);
    				}
    				else {
    					hi = coe.hi[path][i*unit_tap+j];
    					hq = coe.hq[path][i*unit_tap+j];
						coef = (hq << 16) | hi;
    					FPGA_outl(pdev->psa_reg_base + 0x58, coef);
    					COEF_WE(pdev,path);
    				}
    			}
    		}
    	}
	}
    else {
		printf( "There is no cal.coe file, Now force coe to defaut..\n");
    	loadCalCoeDef(pdev);
    }
    return (0);
}

void putCoeKey(struct cal_struct *pdev)
{
	unsigned int iodata,ioaddr;

	ioaddr = pdev->cal_reg_base[DL] + CAL_CONFIG1;
	iodata = FPGA_inl(ioaddr);
	iodata &= ~0x08000000;
	FPGA_outl(ioaddr,iodata);
}
void getCoeKey(struct cal_struct *pdev)
{
	unsigned int iodata,ioaddr;

	ioaddr = pdev->cal_reg_base[DL] + CAL_CONFIG1;
	iodata = FPGA_inl(ioaddr);
	iodata |= 0x08000000;
	FPGA_outl(ioaddr,iodata);
}

/* showCalCoe()
 * 이 API는 Coef를 추출하기 위한것으로 PE_TEST FPGA파일에서만 기동됨. 
 * 단순 Coef를 컨솔에서 뿌려주기 위함. 
 * 반드시 SB=0에서만 기동되어야 함. 
 */
void showCalCoe(struct cal_struct *pdev)
{
	unsigned int d_addr,u_addr;
	unsigned int iodata,ioaddr;
	int i,j;
	int numb_tap;
	int unit_tap,offset;
	int real,imag;
	
	ioaddr   = pdev->cal_reg_base[DL] + CAL_CONFIG1;
	iodata   = FPGA_inl(ioaddr);
	offset 	 = (iodata >> 26) & 0x3f;
	numb_tap = (iodata >> 21) & 0x1f;
	unit_tap = (iodata >> 16) & 0x1f;
    
	printf("NUMB_TAP : %d\n",numb_tap);
	printf("UNIT_TAP : %d\n",unit_tap);
	printf("OFFSET   : %d\n",offset);
    
	getCoeKey(pdev);
	
	d_addr = pdev->cal_coe_base[DL];
	u_addr = pdev->cal_coe_base[UL];
	
	printf("\n%5s"," ");
	printf("%s\n","|<--Downlink-->|<---Uplink-->|");
	printf("\n");
    for (i=0;i<numb_tap;i++) {
        for (j=0;j<unit_tap;j++) {  
			printf("%4d > ",i*unit_tap+j);
            iodata = FPGA_inl(d_addr | ((i*offset+j)<<2));		/* 8 -> 8FA */
			real = (iodata & 0xffff);
			real = (real & 0x8000) ? (real | 0xffff0000) : (real & 0xffff);
			imag = (iodata >> 16) & 0xffff;
			imag = (imag & 0x8000) ? (imag | 0xffff0000) : (imag & 0xffff);
			printf("%6d %6d|",real,imag);
            iodata = FPGA_inl(u_addr | ((i*offset+j)<<2));		/* 8 -> 8FA */
			real = (iodata & 0xffff);
			real = (real & 0x8000) ? (real | 0xffff0000) : (real & 0xffff);
			imag = (iodata >> 16) & 0xffff;
			imag = (imag & 0x8000) ? (imag | 0xffff0000) : (imag & 0xffff);
			printf("%6d %6d|",real,imag);
			printf("\n");
        }
    }
	printf("\n");
	putCoeKey(pdev);
}   

/* getCalCoe()
 * 이 API는 Coef를 추출하기 위한 것으로 PE_TEST FPGA파일에서만 기동됨. 
 * Coef를 파일로 저장하기 위함. 
 * 반드시 SB=0에서만 기동되어야 함. 
 */
int getCalCoe(struct cal_struct *pdev, struct cal_file *pfile)
{
	unsigned int ioaddr;
	unsigned int iodata;
	int i,j;
	int numb_tap;
	int unit_tap,offset;
	
	ioaddr   = pdev->cal_reg_base[DL] + CAL_CONFIG1;
	iodata   = FPGA_inl(ioaddr);
	offset 	 = (iodata >> 26) & 0x3f;
	numb_tap = (iodata >> 21) & 0x1f;
	unit_tap = (iodata >> 16) & 0x1f;

	//pfile->nco = getCalNco(pdev,0);
	pfile->size = numb_tap*unit_tap;
	//printf("Nco : %2d\n",(int)pfile->nco);
	//printf("Size : %2d\n",(int)pfile->size);
	getCoeKey(pdev);
	ioaddr = pdev->cal_coe_base[DL];
    for (i=0;i<numb_tap;i++) {
        for (j=0;j<unit_tap;j++) {  
            iodata = FPGA_inl(ioaddr | ((i*offset+j)<<2));
			pfile->hi[DL][i*unit_tap+j] = (iodata >>  0) & 0xffff;
			pfile->hq[DL][i*unit_tap+j] = (iodata >> 16) & 0xffff;
        }   
    }
	ioaddr = pdev->cal_coe_base[UL];
    for (i=0;i<numb_tap;i++) {
        for (j=0;j<unit_tap;j++) {  
            iodata = FPGA_inl(ioaddr | ((i*offset+j)<<2));
			pfile->hi[UL][i*unit_tap+j] = (iodata >>  0) & 0xffff;
			pfile->hq[UL][i*unit_tap+j] = (iodata >> 16) & 0xffff;
        }   
    }
	putCoeKey(pdev);
	return (numb_tap*unit_tap);
}   

///* startCal()
// * 이 API는 Coef를 추출하기 위한 것으로 PE_TEST FPGA파일에서만 기동됨. 
// * Calibration을 수행함. 
// * 1. 입력파워 레벨이 적정한지 확인
// * 2. Delay1 값은 이미 FPGA에 설정되어 있다고 가정함. 
// * 3. LMS파워가 최소화 될때까지 기다렸다가 이때 Coef 값들을 파일로 저장함.
// */
//void startCal(struct cal_struct *pdev, int path, int verbose)
//{
//	struct cal_file 	*pbuf;
//	int					i;
//	int					ddc_pwr,lms_pwr;
//	char 				buf[32];
//
//	/* Initiate Calibration */
//	printf("Checking input power.");
//	for (i=0;i<10;i++) {
//		ddc_pwr = getCalDdcPwr(pdev,path);
//		if (-4500 < ddc_pwr && ddc_pwr < -2000) {
//			break;
//		}
//		OSTimeDly(1000);
//		printf("%d ",ddc_pwr);
//	}
//	if (i==10) {
//		printf("Input Power is too low..\n");
//		return;
//	}
//	else {
//		printf("OK\n");
//	}
//	
//	pbuf = (struct cal_file *)malloc(sizeof(struct cal_file));
//	if (pbuf == NULL) {
//		printf("malloc fail\n");
//		return;
//	}
//	
//	setCalOnOff(pdev,path,0);
//	setCalOnOff(pdev,path,1);
//    
//	printf("Cal @%d",path);
//	ddc_pwr = 0;
//	while (1) {
//		printf(".");
//		OSTimeDly(1000);
//		lms_pwr = getCalLmsPwr(pdev,path);
//		if (lms_pwr < ddc_pwr) {
//			ddc_pwr = lms_pwr;
//			continue;
//		}
//		break;
//	}
//	printf("is done..[%d]\n",ddc_pwr);
//	getCalCoe(pdev,pbuf);
//    
//	if (verbose) {
//		showCalCoe(pdev);
//	}
//
//	sprintf(buf,"%s",fname[path]);
//	mon_tfsadd(buf, NULL, NULL, (int *)pbuf, sizeof(struct cal_file));
//	free(pbuf);
//}
//

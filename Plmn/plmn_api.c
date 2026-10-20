/*	plmn_api.c
 *	Repeater PLMN API
 */

#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "config.h"
#include "fpga.h"
#include "plmn.h"
#include <inttypes.h>
#include "repeater.h"
#include <time.h>
#include <stdarg.h>
#include <sys/stat.h>
#include <errno.h>

#define PI              3.1415926535897932
#define TAPS 			1536
#define fs 				(double)(30.72)
#define SECOND_MUL 		(double)360.0/fs		/* 360/fs */

int PLMN_LOG_DEBGUG = 0 ;//0: no log, 1: log, 2: more log

//#define Duong_Test_Freq_Offset   // Dương add define để thử test frequency offset trong 4G Cell Search

static struct plmn_info 		pinfo;
int loadPlmnInfo(struct plmn_struct *pdev);
void savePlmnInfo(struct plmn_struct *pdev);

/* 
 * loadPlmnInfo() Filesystem
 */
int loadPlmnInfo(struct plmn_struct *pdev)
{
	int						i,j,fd;
	struct plmn_info 		pinfo;
	char					fname[128];

    printf("Load PLMN Info..!!\n");
}

/* 
 * savePlmnInfo() Filesystem
 */
void savePlmnInfo(struct plmn_struct *pdev)
{
	int						i,j,fd;
	struct 	plmn_info 		pinfo;
	char					fname[128];

	printf("Save PLMN Info..!!\n");
}

#define PLMN_CONFIG1			0x02
#define PLMN_DDC_PWR			0x10
#define PLMN_DDC_PKK			0x14
#define PLMN_FIR_PWR			0x18
#define PLMN_FIR_PKK			0x1C
#define PLMN_ATT_GAIN			0x20
#define PLMN_ALC_GAIN			0x26
#define PLMN_ALC_SETP			0x28
#define PLMN_ATT_PWR			0x30
#define PLMN_ATT_PKK			0x34
#define PLMN_ALC_PWR			0x38
#define PLMN_ALC_PKK			0x3C

/* define for 4G Cell Search*/
#define PLMN_4G_PSS_STATUS      0x40
#define PLMN_4G_SSS_STATUS      0x44
#define PLMN_4G_MIB_STATUS      0x48
#define PLMN_4G_CFI_STATUS      0x4C
#define PLMN_4G_DCI_STATUS      0x50
#define PLMN_4G_SCH_STATUS      0x54
#define PLMN_4G_DONE_STATUS     0x5C
#define PLMN_4G_CRS_PWR         0x60
#define PLMN_4G_NI_PWR          0x64
#define PLMN_4G_RSSI            0x68
#define PLMN_4G_SIB1_DATA       0x6C
#define PLMN_4G_FREQ_OFFSET     0x6E
#define PLMN_4G_CTRL            0x70
// #define PLMN_4G_SSS_THRES_SCALE 0x74
#define PLMN_4G_PSS_THRES_LIMIT 0x76
// #define PLMN_4G_SSS_COR         0x78
// #define PLMN_4G_SSS_THRES       0x7C
// #define PLMN_4G_PSS_IDX         0x04
// #define PLMN_4G_PCI_IDX         0x06
#define PLMN_4G_PSS_SCALE       0x78
#define PLMN_4G_PSS_THRES       0x7C
#define PLMN_4G_PSS_COR0        0x04
#define PLMN_4G_PSS_COR1        0x08
#define PLMN_4G_PSS_COR2        0x0C
#define PLMN_4G_SSS_SCALE       0x7A
#define PLMN_4G_PCI_IDX         0x74
#define PLMN_4G_PCI_COR         0x2C
#define PLMN_4G_CTRL_STR_PSS    0
#define PLMN_4G_CTRL_PSS_IDX    1
#define PLMN_4G_CTRL_STR_SSS    5
#define PLMN_4G_CTRL_SSS_IDX    6
// #define PLMN_4G_CTRL_START_MIB  10
// #define PLMN_4G_CTRL_MODE       11
// #define PLMN_4G_CTRL_FO_ENA     13
// #define PLMN_4G_CTRL_SIB1       14
#define PLMN_4G_CTRL_START_MIB  12
#define PLMN_4G_CTRL_MODE       13
#define PLMN_4G_CTRL_FO_ENA     15
#define PLMN_4G_CTRL_SIB1       16
#define PLMN_4G_CTRL_NDLRB_MAN  17
#define PLMN_4G_CTRL_MAN_RSRP   20
/* define for 5G Cell Search*/
#define PLMN_5G_SSB_PERIOD      0xB8
#define PLMN_5G_PSS_STATUS      0xC4
#define PLMN_5G_SSS_STATUS      0xC8
#define PLMN_5G_MIB_STATUS      0xCC
#define PLMN_5G_CORSET_STATUS   0xD0
#define PLMN_5G_DCI_STATUS      0xD4
#define PLMN_5G_SCH_STATUS      0xD8
#define PLMN_5G_SSS_PWR         0xE0
#define PLMN_5G_RSSI            0xE4
#define PLMN_5G_NI_PWR          0xE8

#define PLMN_5G_CTRL            0xBC
#define PLMN_5G_CTRL_STR_PSS    0
#define PLMN_5G_CTRL_PSS_IDX    1
#define PLMN_5G_CTRL_STR_SSS    5
#define PLMN_5G_CTRL_SSS_IDX    6
#define PLMN_5G_CTRL_START_MIB  10
#define PLMN_5G_CTRL_MODE       11
#define PLMN_5G_CTRL_SCALE      13
#define PLMN_5G_CTRL_FO_ENA     16
#define PLMN_5G_CTRL_AGC        17
#define PLMN_5G_CTRL_LMAX       18
/* Definition of Fields*/
#define BAND_SEL				0x0003
#define FIR_SEL					0x0030
#define ALC_ON					0x0100
#define START					0x1000

#define LOG_FILE_PLMN "/firmware/logs/plmn.log"

//static void log_print_to_file(const char *format, ...) {
void log_print_to_file(const char *format, ...) {
    FILE *fp;
    time_t rawtime;
    struct tm *info;
    char time_str[20];
    va_list args;

    fp = fopen(LOG_FILE_PLMN, "a");
    if (fp == NULL) {
        perror("Can not open file log");
        return;
    }

//    time(&rawtime);
//   info = localtime(&rawtime);

//    strftime(time_str, sizeof(time_str), "%y-%m-%d %H:%M:%S", info);

//    fprintf(fp, "%s ", time_str);

    va_start(args, format);
    vfprintf(fp, format, args);
    va_end(args);
    // fprintf(fp, "\n");
    fclose(fp);
}

// void setPlmn4gPSSThreshold(struct plmn_struct *pdev, unsigned short val)
// {          
//     double target;
//     unsigned int ioaddr, iodata;
//     ioaddr = pdev->plmn_reg_base + PLMN_4G_PSS_THRESHOLD;
//     FPGA_outw(ioaddr, val);
// }
// void setPlmn4gSSSThreshold(struct plmn_struct *pdev, unsigned short val)
// {          
//     double target;
//     unsigned int ioaddr, iodata;
//     ioaddr = pdev->plmn_reg_base + PLMN_4G_SSS_THRESHOLD;
//     FPGA_outw(ioaddr, val);
// }

// void getPlmn4gPSSIDX(struct plmn_struct *pdev)
// {   
//     double target;
//     unsigned int ioaddr;
//     unsigned short iodata;
           
//     ioaddr = pdev->plmn_reg_base + PLMN_4G_PSS_IDX;
//     iodata = FPGA_inw(ioaddr);
//     printf("PSS IDX: %d, 0x%x\n", iodata, iodata);
//     return (iodata);
// }

// void getPlmn4gPCIIDX(struct plmn_struct *pdev)
// {   
//     double target;
//     unsigned int ioaddr;
//     unsigned short iodata;
           
//     ioaddr = pdev->plmn_reg_base + PLMN_4G_PCI_IDX;
//     iodata = FPGA_inw(ioaddr);
//     printf("PCI IDX: %d, 0x%x\n", iodata, iodata);
//     return (iodata);
// }
// ===============================================================================================================================
// Monitoring PSS CORRELATION and PSS THRESHOLD

int getPlmn4gPSSCor0(struct plmn_struct *pdev)
{   
    double target;
    unsigned int ioaddr, iodata;
           
    ioaddr = pdev->plmn_reg_base + PLMN_4G_PSS_COR0;
    iodata = FPGA_inl(ioaddr);
    printf("PSS COR0: %d, 0x%x\n", iodata, iodata);
    return (iodata);
}

int getPlmn4gPSSCor1(struct plmn_struct *pdev)
{   
    double target;
    unsigned int ioaddr, iodata;
           
    ioaddr = pdev->plmn_reg_base + PLMN_4G_PSS_COR1;
    iodata = FPGA_inl(ioaddr);
    printf("PSS COR1: %d, 0x%x\n", iodata, iodata);
    return (iodata);
}

int getPlmn4gPSSCor2(struct plmn_struct *pdev)
{   
    double target;
    unsigned int ioaddr, iodata;
           
    ioaddr = pdev->plmn_reg_base + PLMN_4G_PSS_COR2;
    iodata = FPGA_inl(ioaddr);
    printf("PSS COR2: %d, 0x%x\n", iodata, iodata);
    return (iodata);
}

int getPlmn4gPSSThreshold(struct plmn_struct *pdev)
{   
    double target;
    unsigned int ioaddr, iodata;
           
    ioaddr = pdev->plmn_reg_base + PLMN_4G_PSS_THRES;
    iodata = FPGA_inl(ioaddr);
    // printf("PSS Threshold: %d, 0x%x\n", iodata, iodata);
    return (iodata);
}

int getPlmn4gPCIIndex(struct plmn_struct *pdev)
{          
    double target;
    unsigned int ioaddr;
    unsigned short int iodata;
           
    ioaddr = pdev->plmn_reg_base + PLMN_4G_PCI_IDX;
    iodata = FPGA_inl(ioaddr);
    // printf("PCI INDEX: %d, 0x%x\n", iodata, iodata);
    return (iodata);
}

int getPlmn4gPCICor(struct plmn_struct *pdev)
{   
    double target;
    unsigned int ioaddr, iodata;
           
    ioaddr = pdev->plmn_reg_base + PLMN_4G_PCI_COR;
    iodata = FPGA_inl(ioaddr);
    // printf("PCI Correlation value: %d, 0x%x\n", iodata, iodata);
    return (iodata);
}

// ===============================================================================================================================

// void getPlmn4gSSSThres(struct plmn_struct *pdev)
// {          
//     double target;
//     unsigned int ioaddr, iodata;
           
//     ioaddr = pdev->plmn_reg_base + PLMN_4G_SSS_THRES;
//     iodata = FPGA_inl(ioaddr);
//     printf("SSS THRES: %d, 0x%x\n", iodata, iodata);
//     return (iodata);
// }

void getPlmn4gPSSThresLimit(struct plmn_struct *pdev)
{          
    double target;
    unsigned int ioaddr;
    unsigned short int iodata;
           
    ioaddr = pdev->plmn_reg_base + PLMN_4G_PSS_THRES_LIMIT;
    iodata = FPGA_inl(ioaddr);
    printf("PSS THRES LIMIT: %d, 0x%x\n", iodata, iodata);
    return (iodata);
}

void setPlmn4gPSSThresLimit(struct plmn_struct *pdev, unsigned short val)
{          
    double target;
    unsigned int ioaddr;
    unsigned short int iodata;

    ioaddr = pdev->plmn_reg_base + PLMN_4G_PSS_THRES_LIMIT;
    FPGA_outw(ioaddr, val);
}

void getPlmn4gPSSThresScale(struct plmn_struct *pdev)
{          
    double target;
    unsigned int ioaddr;
    unsigned short int iodata;
           
    ioaddr = pdev->plmn_reg_base + PLMN_4G_PSS_SCALE;
    iodata = FPGA_inl(ioaddr);
    printf("PSS THRES Scale: %d, 0x%x\n", iodata, iodata);
    return (iodata);
}

void setPlmn4gPSSThresScale(struct plmn_struct *pdev, unsigned short val)
{          
    double target;
    unsigned int ioaddr;
    unsigned short int iodata;

    ioaddr = pdev->plmn_reg_base + PLMN_4G_PSS_SCALE;
    FPGA_outw(ioaddr, val);
}

void getPlmn4gSSSThresScale(struct plmn_struct *pdev)
{          
    double target;
    unsigned int ioaddr;
    unsigned short int iodata;
           
    ioaddr = pdev->plmn_reg_base + PLMN_4G_SSS_SCALE;
    iodata = FPGA_inl(ioaddr);
    printf("SSS THRES Scale: %d, 0x%x\n", iodata, iodata);
    return (iodata);
}

void setPlmn4gSSSThresScale(struct plmn_struct *pdev, unsigned short val)
{          
    double target;
    unsigned int ioaddr;
    unsigned short int iodata;

    ioaddr = pdev->plmn_reg_base + PLMN_4G_SSS_SCALE;
    FPGA_outw(ioaddr, val);
}


// void getPlmn4gSSSThresScale(struct plmn_struct *pdev)
// {          
//     double target;
//     unsigned int ioaddr;
//     unsigned short int iodata;
           
//     ioaddr = pdev->plmn_reg_base + PLMN_4G_SSS_THRES_SCALE;
//     iodata = FPGA_inl(ioaddr);
//     printf("SSS THRES SCALE: %d, 0x%x\n", iodata, iodata);
//     return (iodata);
// }

// void setPlmn4gSSSThresScale(struct plmn_struct *pdev, unsigned short val)
// {          
//     double target;
//     unsigned int ioaddr;
//     unsigned short int iodata;

//     ioaddr = pdev->plmn_reg_base + PLMN_4G_SSS_THRES_SCALE;
//     FPGA_outw(ioaddr, val);
// }


void setPlmnOnOff(struct plmn_struct *pdev, int onoff)
{
    unsigned int iodata;
    unsigned int ioaddr;
    
    ioaddr = pdev->plmn_reg_base + PLMN_CONFIG1;
    iodata = FPGA_inw(ioaddr);
	iodata = (onoff == 0) ? (iodata & ~START) : (iodata | START);
    
    FPGA_outw(ioaddr,iodata);
}

void setPlmnBandSel(struct plmn_struct *pdev, unsigned short type)
{
    unsigned int ctrl;
    unsigned int ioaddr;
    
    ioaddr = pdev->plmn_reg_base + PLMN_CONFIG1;
    ctrl = FPGA_inw(ioaddr);
    ctrl &= ~BAND_SEL;
	ctrl = (type == 1) ? (ctrl | 0x0001) : (ctrl | 0x0000);
	ctrl = (type == 2) ? (ctrl | 0x0002) : (ctrl | 0x0000);
    
    FPGA_outw(ioaddr,ctrl);
}
int getPlmnBandSel(struct plmn_struct *pdev, int *type)
{
    unsigned short ctrl;
    unsigned int ioaddr;
    
    ioaddr = pdev->plmn_reg_base + PLMN_CONFIG1;
    ctrl = FPGA_inw(ioaddr);
    ctrl = (ctrl >> 0) & 0x03;
	
    if (type) {
    	*type = (int)ctrl;
    }
    return (int)ctrl;
}

void setPlmnFirSel(struct plmn_struct *pdev, unsigned short type)
{
    unsigned int ctrl;
    unsigned int ioaddr;
    
    ioaddr = pdev->plmn_reg_base + PLMN_CONFIG1;
    ctrl = FPGA_inw(ioaddr);
    ctrl &= ~FIR_SEL;
	ctrl = (type == 1) ? (ctrl | 0x0010) : (ctrl | 0x0000);
	ctrl = (type == 2) ? (ctrl | 0x0020) : (ctrl | 0x0000);
	ctrl = (type == 3) ? (ctrl | 0x0030) : (ctrl | 0x0000);
    
    FPGA_outw(ioaddr,ctrl);
}
int getPlmnFirSel(struct plmn_struct *pdev, int *type)
{
    unsigned short ctrl;
    unsigned int ioaddr;
    
    ioaddr = pdev->plmn_reg_base + PLMN_CONFIG1;
    ctrl = FPGA_inw(ioaddr);
    ctrl = (ctrl >> 4) & 0x03;
	
    if (type) {
    	*type = (int)ctrl;
    }
    return (int)ctrl;
}

/* 	setPlmnAttGain()
 */
void setPlmnAttGain(struct plmn_struct *pdev, uchar path, short gain)
{
    double set_gain;
    unsigned short init_gain;
    unsigned int ioaddr; 
    //unsigned int iodata;

    ioaddr = pdev->plmn_reg_base + PLMN_ATT_GAIN + path*2;
	
    set_gain = ((double)gain/2000.0);
    //init_gain = (unsigned int)(pow(10.0,set_gain) * 65535);	//  0dB
	//init_gain = (unsigned int)(pow(10.0,set_gain) * 32767);	//  6dB
    //init_gain = (unsigned int)(pow(10.0,set_gain) * 16383);	// 12dB
	init_gain = (unsigned int)(pow(10.0,set_gain) * 8191);	// 18dB
	//init_gain = (unsigned int)(pow(10.0,set_gain) * 4095);	// 24dB    	
	
    FPGA_outw(ioaddr, init_gain);
    //*(unsigned short *)(ioaddr) = init_gain;
    //printf("%04x\n",init_gain);
}

/* 	getPlmnAttGain()
 */
int getPlmnAttGain(struct plmn_struct *pdev, uchar path)
{          
    double gain;
    unsigned int ioaddr;
    unsigned int iodata=0;
           
    ioaddr = pdev->plmn_reg_base + PLMN_ATT_GAIN + path*2;
    iodata = FPGA_inw(ioaddr);

//  iodata = (iodata >> 16);
    if (!iodata) {
    	gain = 0.0001;
    }
    else {
    	gain = (double)iodata;
		
		//gain = gain / (2047.0);		//ATC 30dB Gain
		//gain = gain / (4095.0);		//ATC 24dB Gain
		gain = gain / (8191.0);		//ATC 18dB Gain
		//gain = gain / (16383.0);		//ATC 12dB Gain
		//gain = gain / (32768.0);		//ATC 6dB Gain
		//gain = gain / (65535.0);		//ATC 0dB Gain
    }
    gain = 20*log10(gain);
    return (int)(gain * 100);
}

void setPlmnAlcOnOff(struct plmn_struct *pdev, int onoff)
{
    unsigned int iodata;
    unsigned int ioaddr;
    
    ioaddr = pdev->plmn_reg_base + PLMN_CONFIG1;
    
    iodata = FPGA_inw(ioaddr);
	iodata = (onoff == 0) ? (iodata & ~ALC_ON) : (iodata | ALC_ON);
    FPGA_outw(ioaddr,iodata);
}
int getPlmnAlcOnOff(struct plmn_struct *pdev)
{
    unsigned int iodata;
    unsigned int ioaddr;
    
    ioaddr = pdev->plmn_reg_base + PLMN_CONFIG1;
    
    iodata = FPGA_inw(ioaddr);
	return (iodata & ALC_ON) ? 1:0;
}

void setPlmnAlcSetp(struct plmn_struct *pdev, short set)
{          
    double set_point;
    unsigned int set_word;
    unsigned int ioaddr;
           
    ioaddr = pdev->plmn_reg_base + PLMN_ALC_SETP;
    
    set_point = ((double)set/2000.0);
    set_word = (unsigned int)(pow(10.0,set_point) * 32767);   
    
    FPGA_outl(ioaddr, set_word*set_word);
}          

int getPlmnAlcSetp(struct plmn_struct *pdev)
{          
    double target;
    unsigned int ioaddr;
           
    ioaddr = pdev->plmn_reg_base + PLMN_ALC_SETP;
           
    target = (double)FPGA_inl(ioaddr);
    target = sqrt(target);
    target = target / 32767.0;
           
    target = 20*log10(target);
    return (int)(target * 100);
}          
/* 	getPlmnAlcGain()
 *	
 */
int getPlmnAlcGain(struct plmn_struct *pdev)
{          
    double gain;
    unsigned int ioaddr;
    unsigned int iodata=0;
           
    ioaddr = pdev->plmn_reg_base + PLMN_ALC_GAIN;
    
    iodata = FPGA_inw(ioaddr);
//	iodata &= 0x0000FFFF;
    if (!iodata) {
    	gain = 0xffff;
		gain = gain / (4095.0);		//ALC 24dB Gain
    }
    else {
    	gain = (double)iodata;
		
		//gain = gain / (2047.0);		//ALC 30dB Gain
		//gain = gain / (4095.0);		//ALC 24dB Gain
		//gain = gain / (8191.0);			//ALC 18dB Gain
		gain = gain / (16383.0);		//ALC 12dB Gain
		//gain = gain / (32767.0);		//ALC 6dB Gain
		//gain = gain / (65535.0);		//ALC 0dB Gain
    }
    gain = 20*log10(gain);
    return (int)(gain * 100);
}
int getPlmnDdcPwr(struct plmn_struct *pdev)
{
    unsigned int ioaddr, iodata;
    int pwr;
    
    ioaddr = pdev->plmn_reg_base + PLMN_DDC_PWR;
    iodata = FPGA_inl(ioaddr);
    pwr = cal_power(iodata);
    return (pwr);
}
int getPlmnDdcPk(struct plmn_struct *pdev)
{
    unsigned int ioaddr, iodata;
    int pwr;
    
    ioaddr = pdev->plmn_reg_base + PLMN_DDC_PKK;
    iodata = FPGA_inl(ioaddr);
    pwr = cal_power(iodata);
    return (pwr);
}
int getPlmnFirPwr(struct plmn_struct *pdev)
{
    unsigned int ioaddr, iodata;
    int pwr;
    
    ioaddr = pdev->plmn_reg_base + PLMN_FIR_PWR;
    iodata = FPGA_inl(ioaddr);
    pwr = cal_power(iodata);
    return (pwr);
}
int getPlmnFirPk(struct plmn_struct *pdev)
{
    unsigned int ioaddr, iodata;
    int pwr;
    
    ioaddr = pdev->plmn_reg_base + PLMN_FIR_PKK;
    iodata = FPGA_inl(ioaddr);
    pwr = cal_power(iodata);
    return (pwr);
}
int getPlmnAttPwr(struct plmn_struct *pdev)
{
    unsigned int ioaddr, iodata;
    int pwr;
    
    ioaddr = pdev->plmn_reg_base + PLMN_ATT_PWR;
    iodata = FPGA_inl(ioaddr);
    pwr = cal_power(iodata);
    return (pwr);
}
int getPlmnAttPk(struct plmn_struct *pdev)
{
    unsigned int ioaddr, iodata;
    int pwr;
    
    ioaddr = pdev->plmn_reg_base + PLMN_ATT_PKK;
    iodata = FPGA_inl(ioaddr);
    pwr = cal_power(iodata);
    return (pwr);
}
int getPlmnAlcPwr(struct plmn_struct *pdev)
{
    unsigned int ioaddr, iodata;
    int pwr;
    
    ioaddr = pdev->plmn_reg_base + PLMN_ALC_PWR;
    iodata = FPGA_inl(ioaddr);
    pwr = cal_power(iodata);
    return (pwr);
}
int getPlmnAlcPk(struct plmn_struct *pdev)
{
    unsigned int ioaddr, iodata;
    int pwr;
    
    ioaddr = pdev->plmn_reg_base + PLMN_ALC_PKK;
    iodata = FPGA_inl(ioaddr);
    pwr = cal_power(iodata);
    return (pwr);
}

/*----------------------------------------------------------------------
 *	setPlmnFreqCenter()
 * 	Description : 
 * 		 SB21/NB21 FCO Range : -7.9M ~ +7.9M
 * 	Return      : 
 *---------------------------------------------------------------------*/
#define PI   3.1415926535897932

#define TAPS 			1536
#define fs 				(double)(30.72)
#define SECOND_MUL 		(double)360.0/fs		/* 360/fs */

void setPlmnFreqCenter(struct plmn_struct *pdev, int set)
{
	int				x;
	short			i,q;
	double			fc;
	double 			ctime=0;                 
    unsigned int 	iodata;
    unsigned int 	ioaddr;

	/* Block Memory Type : LTE, Fs=30.72M */
    ioaddr = pdev->plmn_nco_base;
    
	fc = (double)set/100.0f;
	ctime = (double)(fc * SECOND_MUL);
	for(x=0;x<TAPS;x++) {
		i = (short)(+cos((ctime*x)*PI/180)*32767);
		q = (short)(-sin((ctime*x)*PI/180)*32767);
    	iodata = (i & 0xffff);
    	iodata|= (q & 0xffff)<<16;
    	FPGA_outl(ioaddr+x*4,iodata);
    	// printf("setPlmnFreqCenter: 0x%08X\n", iodata);
    }
}

/*----------------------------------------------------------------------
 *	4G Cell Search Functions
 *---------------------------------------------------------------------*/
int getPlmn4gCtrlReg(struct plmn_struct *pdev)
{          
    double target;
    unsigned int ioaddr, iodata;
           
    ioaddr = pdev->plmn_reg_base + PLMN_4G_CTRL;
    iodata = FPGA_inl(ioaddr);

    return (iodata);
}

int getPlmn4gPssStatus(struct plmn_struct *pdev)
{          
    double target;
    unsigned int ioaddr, iodata;
           
    ioaddr = pdev->plmn_reg_base + PLMN_4G_PSS_STATUS;
    iodata = FPGA_inl(ioaddr);

    return (iodata);
}
int getPlmn4gSssStatus(struct plmn_struct *pdev)
{          
    double target;
    unsigned int ioaddr, iodata;

    ioaddr = pdev->plmn_reg_base + PLMN_4G_SSS_STATUS;
    iodata = FPGA_inl(ioaddr);

    return (iodata);
}
int getPlmn4gMibStatus(struct plmn_struct *pdev)
{          
    double target;
    unsigned int ioaddr, iodata;
           
    ioaddr = pdev->plmn_reg_base + PLMN_4G_MIB_STATUS;
    iodata = FPGA_inl(ioaddr);

    return (iodata);
}
int getPlmn4gCfiStatus(struct plmn_struct *pdev)
{          
    double target;
    unsigned int ioaddr, iodata;
           
    ioaddr = pdev->plmn_reg_base + PLMN_4G_CFI_STATUS;
    iodata = FPGA_inl(ioaddr);

    return (iodata);
}
long long int  getPlmn4gSchStatus(struct plmn_struct *pdev)
{          
    double target;
    unsigned int ioaddr, iodata1,iodata2;
           
    ioaddr = pdev->plmn_reg_base + PLMN_4G_SCH_STATUS;
    iodata1 = FPGA_inl(ioaddr);
    iodata2 = FPGA_inl(ioaddr+4);

    return ((long long int)(iodata2) << 32 | iodata1);

}

int  getPlmn4gSch1Status(struct plmn_struct *pdev)
{
    double target;
    unsigned int ioaddr, iodata;

    ioaddr = pdev->plmn_reg_base + PLMN_4G_SCH_STATUS;
    iodata = FPGA_inl(ioaddr);

    return (iodata);
}
int  getPlmn4gSch2Status(struct plmn_struct *pdev)
{
    double target;
    unsigned int ioaddr, iodata;

    ioaddr = pdev->plmn_reg_base + (PLMN_4G_SCH_STATUS + 4);
    iodata = FPGA_inl(ioaddr);

    return (iodata);
}

int getPlmn4gDciStatus(struct plmn_struct *pdev)
{          
    double target;
    unsigned int ioaddr, iodata;
           
    ioaddr = pdev->plmn_reg_base + PLMN_4G_DCI_STATUS;
    iodata = FPGA_inl(ioaddr);

    return (iodata);
}
int getPlmn4gCrsPwr(struct plmn_struct *pdev)
{          
    double target;
    unsigned int ioaddr, iodata;
           
    ioaddr = pdev->plmn_reg_base + PLMN_4G_CRS_PWR;
    iodata = FPGA_inl(ioaddr);

    return (iodata);
}
int getPlmn4gNiPwr(struct plmn_struct *pdev)
{          
    double target;
    unsigned int ioaddr, iodata;
           
    ioaddr = pdev->plmn_reg_base + PLMN_4G_NI_PWR;
    iodata = FPGA_inl(ioaddr);

    return (iodata);
}
int getPlmn4gRssi(struct plmn_struct *pdev)
{          
    double target;
    unsigned int ioaddr, iodata;
           
    ioaddr = pdev->plmn_reg_base + PLMN_4G_RSSI;
    iodata = FPGA_inl(ioaddr);

    return (iodata);
}
int getPlmn4gSib1Data(struct plmn_struct *pdev)
{          
    double target;
    unsigned int ioaddr, iodata;
           
    ioaddr = pdev->plmn_reg_base + PLMN_4G_SIB1_DATA;
    iodata = FPGA_inl(ioaddr);

    return (iodata);
}

//=============================================================
int getPlmn4gFreqOffset(struct plmn_struct *pdev)
{          
    double target;
    unsigned int ioaddr, iodata;
           
    ioaddr = pdev->plmn_reg_base + PLMN_4G_FREQ_OFFSET;
    iodata = FPGA_inw(ioaddr);
    return (iodata);    
}
//=============================================================


int getPlmn4gDoneStatus(struct plmn_struct *pdev)
{          
    double target;
    unsigned int ioaddr, iodata;
           
    ioaddr = pdev->plmn_reg_base + PLMN_4G_DONE_STATUS;
    iodata = FPGA_inl(ioaddr);

    return (iodata);
}

int gIdx3CellDectedted = 0;
int lshow_cell_info(lcellinfo_t *cellPtr,int ncell, int plmnCenterFrequency)
{
	float crs_pwr;
	float rssi;
    float ni;
    float rsrq;
    float sinr;

	unsigned short SFN;
	unsigned short SFN_h;
	unsigned short Ng;
	unsigned short PHICHDuration;
	unsigned short bw_idx;
    unsigned short NDLRB;
    unsigned short bandwidth;



    int i, cntCell = 0;
    struct repeater_struct	    	*prpt;
	prpt = getRptDev();  
    struct plmn_struct *pdev;
	pdev = getPlmnDev();
	int bandIdx = 0;
    bandIdx = pdev->band_sel;

    //The loss from the donor input to the ADC + The loss from the ADC to the FPGA - DNC Gain Total + 6dB offset
    int offset_donorAnt_to_PLMN = prpt->dlDncGain[bandIdx] - prpt->sys_dl_dnc_gain_offset[bandIdx]  - prpt->sys_dl_dnc_tot[bandIdx] + 600;
    int plmnAlcGain = getPlmnAlcGain(pdev); //update ALC Gain for PLMN
    offset_donorAnt_to_PLMN = (offset_donorAnt_to_PLMN + plmnAlcGain)/100;
    
    if(PLMN_LOG_DEBGUG > 0)
    {
        printf("\n:-------------------------------:\n");
    }

	for(i = 0 ; i < ncell ; i++){
        // printf("i %d: mib %d \n", i,cellPtr[i].bch.mib);
        if(cellPtr[i].bch.mib != 0)
        {
            SFN_h = (cellPtr[i].bch.mib >> 10) & ((1<<8) - 1);
            SFN = (SFN_h << 2) + cellPtr[i].bch.nfmod4;
            Ng =   (cellPtr[i].bch.mib >> 18) & ((1<<2) - 1);
            PHICHDuration = (cellPtr[i].bch.mib >> 20) & ((1<<1) - 1);
            bw_idx = (cellPtr[i].bch.mib >> 21) & ((1<<3) - 1);
        }else
        {
            bw_idx = cellPtr[i].idxBwMan;
        }
        switch(bw_idx){
            case 0:
                NDLRB = 6;
                bandwidth = 1;
                break;
            case 1:
                NDLRB = 15;
                bandwidth = 3;
                break;
            case 2:
                NDLRB = 25;
                bandwidth = 5;
                break;
            case 3:
                NDLRB = 50;
                bandwidth = 10;
                break;
            case 4:
                NDLRB = 75;
                bandwidth = 15;
                break;
            case 5:
                NDLRB = 100;
                bandwidth = 20;
                break;
        }
        
        crs_pwr = 10*log10((float)cellPtr[i].pwr.crs_pwr/4194304) - 10*log10(2048) - offset_donorAnt_to_PLMN ;// 47.07;
        rssi = 10*log10((float)cellPtr[i].pwr.rssi/4096) -  10*log10(2048) - offset_donorAnt_to_PLMN;// 47.07; 
		ni 	= 10*log10((float)cellPtr[i].pwr.ni_pwr/4194304) - 10*log10(2048) - offset_donorAnt_to_PLMN;//47.07;

		rsrq = crs_pwr - rssi + 10*log10(NDLRB);
		sinr = crs_pwr - ni;
#if 1
        // if( ( rsrq < -28 || sinr < -15) || NDLRB  == 6)
        if(NDLRB  == 6)
        {
            continue; //ignore invalid cell
        }
#endif

        if(PLMN_LOG_DEBGUG > 0)
        {
			float offset;

			printf("==>LTE CELL INFO:[%d]\n",plmnCenterFrequency);
            log_print_to_file("==>LTE CELL INFO:[%d]\n",plmnCenterFrequency);
            printf("[CELLID    ] = %d\n",cellPtr[i].sss.ncellid);
            log_print_to_file("[CELLID    ] = %d\n",cellPtr[i].sss.ncellid);
            // if(cellPtr[i].sss.duplexmode)
            // 	printf("[DUPLEX MODE     ] = TDD\n");
            // else
            // 	printf("[DUPLEX MODE     ] = FDD\n");

            printf("[Frequency Offset] =  %.2f Hz \n",(float)(cellPtr[i].fo)*7500/8192);
            log_print_to_file("[Frequency Offset] =  %.2f Hz \n",(float)(cellPtr[i].fo)*7500/8192);    

            // printf("==> MIB INFO: \n");
            printf("[Number of CRS Ports ] = %d\n",cellPtr[i].bch.ncrs_ports);
            printf("[System Frame Number ] = %d\n",SFN);
            printf("[Ng                  ] = %d\n",Ng);
            printf("[PHICH Duration      ] = %d\n",PHICHDuration);
            printf("[NDLRB     ] = %d\n",NDLRB);
            log_print_to_file("[Number of CRS Ports ] = %d\n",cellPtr[i].bch.ncrs_ports);
            log_print_to_file("[System Frame Number ] = %d\n",SFN);
            log_print_to_file("[Ng                  ] = %d\n",Ng);
            log_print_to_file("[PHICH Duration      ] = %d\n",PHICHDuration);
            log_print_to_file("[NDLRB     ] = %d\n",NDLRB);

            // printf("==> POWER INFO: \n");
            printf("[RSRP      ] = %.2f\n",crs_pwr);
            printf("[RSSI      ] = %.2f\n",rssi);
            printf("[RSRQ      ] = %.2f\n",rsrq);
            printf("[SINR      ] = %.2f\n",sinr);
            log_print_to_file("[RSRP      ] = %.2f\n",crs_pwr);
            log_print_to_file("[RSSI      ] = %.2f\n",rssi);
            log_print_to_file("[RSRQ      ] = %.2f\n",rsrq);
            log_print_to_file("[SINR      ] = %.2f\n",sinr);            

            printf(":-------------------------------:\n");
        //    log_print_to_file(":-------------------------------:\n");
        }
		
        if(gIdx3CellDectedted < 3 && NDLRB > 6 && crs_pwr > -130) //ignore cells with NDLRB <= 6, only 3 cells are stored
        {
            finalCellInfo.pci[gIdx3CellDectedted] = cellPtr[i].sss.ncellid;
            finalCellInfo.rb[gIdx3CellDectedted] = bandwidth; //using bandwidth as rb
            finalCellInfo.rsrp[gIdx3CellDectedted] = (short)roundf(crs_pwr);
            finalCellInfo.rsrq[gIdx3CellDectedted] = (short)roundf(rsrq);
            finalCellInfo.rssi[gIdx3CellDectedted] = (short)roundf(rssi);
            finalCellInfo.sinr[gIdx3CellDectedted] = (short)roundf(sinr);
            finalCellInfo.plmnCenterFrequency[gIdx3CellDectedted] = plmnCenterFrequency;
            finalCellInfo.sss_idx[gIdx3CellDectedted]= i;
            gIdx3CellDectedted = gIdx3CellDectedted + 1;
            // printf("hau %d_%d_%f",i,finalCellInfo.rsrp[i],roundf(crs_pwr));
			finalCellInfo.FreqOffset[gIdx3CellDectedted] = (int)(cellPtr[i].fo)*7500/8192;
            prpt->FreqOffset[bandIdx]= finalCellInfo.FreqOffset[gIdx3CellDectedted];
//			printf("0 [Frequency Offset][%d][%d]\n",gIdx3CellDectedted,finalCellInfo.FreqOffset[gIdx3CellDectedted]);
        }
       
    }
    return gIdx3CellDectedted;
}

struct strPssSssFilter
{
    int pss_idx;
    int sss_idx;
    int pci;
    int sssCorr;
};

#define MAX_PSS_SSS_THREAHOLD  64
struct strPssSssFilter pssSssFilter[MAX_PSS_SSS_THREAHOLD];

int compareThresholds(const void *a, const void *b)
{
    const struct strPssSssFilter *filterA = (const struct strPssSssFilter *)a;
    const struct strPssSssFilter *filterB = (const struct strPssSssFilter *)b;

    return (filterB->sssCorr - filterA->sssCorr);
}

int centerFreqToBw(int centerFreq)
{
    int bw = 0;
    if(centerFreq == 2112500)
        bw = 2; //5MHz
    else if(centerFreq == 2125000 || centerFreq == 865000)
        bw = 3; //10MHz
    else if(centerFreq == 2122500 || centerFreq == 867500)
        bw = 4; //15MHz
    else if(centerFreq == 2120000 || centerFreq == 1815000)
        bw = 5; //20MHz       
    else
        bw = 5; //20MHz
    return bw;
}
#define PLMN_NUMBER_WATIING_STATUS 1000
int runPlmn4gCellsearch(struct plmn_struct *pdev, int plmnCenterFrequency)
{
    unsigned int ioaddr, iodata, i;
    int donests, test; 
    int cntFilter = 0;
    /* Duong define for test freq offset*/
    short int freqOffset;
    if(PLMN_LOG_DEBGUG > 0)
    {
        printf("======> START PLMN 4G CELL SEARCH CENTER Freq %d<======\n",plmnCenterFrequency);
    }
	
    if(PLMN_LOG_DEBGUG > 0)
    {
        log_print_to_file("======> START PLMN 4G CELL SEARCH CENTER Freq %d<======\n",plmnCenterFrequency);
    }
    /************************************/

    int *datasts = calloc(1,sizeof(int)); //phuong test
    lpss_t *pss = calloc(1, sizeof(lpss_t)); 
    lsss_t *sss = calloc(1,sizeof(lsss_t));
    lbch_t *bch = calloc(1,sizeof(lbch_t));
    lpwr_t *pwr = calloc(1,sizeof(lpwr_t));
    lcellinfo_t cellTable[32] = {0};

    int cell_detected = 0, counter = 0;
    int acturalCellDected = 0;

    ioaddr = pdev->plmn_reg_base + PLMN_4G_CTRL;

    //set mode 0 and freq compensation enable
    iodata = (0 << PLMN_4G_CTRL_MODE) | (1 << PLMN_4G_CTRL_FO_ENA);
    FPGA_outl(ioaddr,iodata);

    // start pss
    iodata |=  (1 << PLMN_4G_CTRL_STR_PSS);
    FPGA_outl(ioaddr,iodata);
    iodata &=  ~(1 << PLMN_4G_CTRL_STR_PSS);
    FPGA_outl(ioaddr,iodata);

    // wait pss done
    donests = getPlmn4gDoneStatus(pdev);
    for (i = 0; i < PLMN_NUMBER_WATIING_STATUS; ++i)
    {
        donests = getPlmn4gDoneStatus(pdev);
        if(donests & 1<<0)
        {
           break;
            //TODO: chạy loop decode Cell Search liên tục có thể gặp lỗi ở trong vòng while này mãi!!!
        }
        // printf("eeee\n");
        //milliseconds_sleep(1);
        usleep(100); // sleep 0.1ms
    }
    // printf("pss done\n");
    *datasts = getPlmn4gPssStatus(pdev);
    memcpy((void *) pss,(void *) datasts,sizeof(lpss_t));
    //printf("pss detected %d, pss count %d\n",pss->detected, pss->count);
    
    if(pss->count > 0)
    {
        int pss_idx;
        for(pss_idx=0; pss_idx<pss->count; pss_idx++)
        {
            // // start sss
            iodata = getPlmn4gCtrlReg(pdev);
        
            iodata &= ~(15 << PLMN_4G_CTRL_PSS_IDX);
            FPGA_outl(ioaddr,iodata);
            iodata |= (pss_idx << PLMN_4G_CTRL_PSS_IDX);
            FPGA_outl(ioaddr,iodata);
            iodata |=  (1 << PLMN_4G_CTRL_STR_SSS) ;
            // printf("pss idx %d iodata %x\n",pss_idx,iodata);
            FPGA_outl(ioaddr,iodata);
            iodata &=  ~(1 << PLMN_4G_CTRL_STR_SSS);
            // printf("pss idx %d iodata %x\n",pss_idx,iodata);
            FPGA_outl(ioaddr,iodata);  
            
            // wait sss done
            donests = getPlmn4gDoneStatus(pdev);
            for (i = 0; i < PLMN_NUMBER_WATIING_STATUS; ++i)
            {
                donests = getPlmn4gDoneStatus(pdev);
                if((donests & 1<<1))
                {
                    break; 
                }
                // printf("qqqq\n");
                //milliseconds_sleep(1);
                 usleep(100); // sleep 0.1ms
            }
            //printf("sss done\n");   

            *datasts = getPlmn4gSssStatus(pdev);            
            memcpy((void *) sss,(void *) datasts,sizeof(lsss_t));
            //printf("sss detected %d, sss count: %d\n",sss->detected,sss->count);

            
            if(sss->count > 0)
            {
                int sss_idx,sss_count;
                sss_count = sss->count;
                //===============Store and short to filter array====================
                cntFilter = 0;
                memset(pssSssFilter,0,sizeof(pssSssFilter));
                for(sss_idx=0; sss_idx < sss_count; sss_idx++)
                {
                    // start sss
                    iodata = getPlmn4gCtrlReg(pdev);
                    iodata &= ~(63 << PLMN_4G_CTRL_SSS_IDX);
                    FPGA_outl(ioaddr,iodata);
                    iodata |= (sss_idx << PLMN_4G_CTRL_SSS_IDX);
                    FPGA_outl(ioaddr,iodata);

                    
                    pssSssFilter[cntFilter].pci = getPlmn4gPCIIndex(pdev);
                    pssSssFilter[cntFilter].sssCorr = getPlmn4gPCICor(pdev);
                    pssSssFilter[cntFilter].pss_idx = pss_idx;
                    pssSssFilter[cntFilter].sss_idx = sss_idx;
                #if 0   
                    if(PLMN_LOG_DEBGUG > 1)
                    {
                        printf("==> pssIdx %d_sssIdx %d_pci %d_sssCor %d\n",pss_idx, sss_idx, pssSssFilter[cntFilter].pci, pssSssFilter[cntFilter].sssCorr);
                        log_print_to_file("==> pssIdx %d_sssIdx %d_pci %d_sssCor %d\n",pss_idx, sss_idx, pssSssFilter[cntFilter].pci, pssSssFilter[cntFilter].sssCorr);
                    }
                #endif
                    cntFilter++;
                    if(cntFilter >= MAX_PSS_SSS_THREAHOLD)
                        break;    
                }
                qsort(pssSssFilter, MAX_PSS_SSS_THREAHOLD, sizeof(struct strPssSssFilter), compareThresholds);
                //===============Store and short to filter array====================

                for(sss_idx=0; sss_idx < sss_count; sss_idx++)
                {
                    
                    if((pssSssFilter[0].pss_idx == pss_idx && pssSssFilter[0].sss_idx == sss_idx && pssSssFilter[0].sssCorr > 0 ) || (pssSssFilter[1].pss_idx == pss_idx && pssSssFilter[1].sss_idx == sss_idx && pssSssFilter[1].sssCorr > 0) || (pssSssFilter[2].pss_idx == pss_idx && pssSssFilter[2].sss_idx == sss_idx && pssSssFilter[2].sssCorr > 0))
                    {
                    #if 0 
                        if((pssSssFilter[0].pss_idx == pss_idx && pssSssFilter[0].sss_idx == sss_idx && pssSssFilter[0].sssCorr > 0 ))
                        {
                            if(PLMN_LOG_DEBGUG > 1)
                            {
                                printf("==> Trying with PSS index: %d, SSS index: %d, PCI: %d, sssCorr: %d\n", pss_idx, sss_idx, pssSssFilter[0].pci, pssSssFilter[0].sssCorr);
                                log_print_to_file("==> Trying with PSS index: %d, SSS index: %d, PCI: %d, sssCorr: %d\n", pss_idx, sss_idx, pssSssFilter[0].pci, pssSssFilter[0].sssCorr);          
                            }
                        }
                        else if((pssSssFilter[1].pss_idx == pss_idx && pssSssFilter[1].sss_idx == sss_idx && pssSssFilter[1].sssCorr > 0))
                        {
                            if(PLMN_LOG_DEBGUG > 1)
                            {
                                printf("==> Trying with PSS index: %d, SSS index: %d, PCI: %d, sssCorr: %d\n", pss_idx, sss_idx, pssSssFilter[1].pci, pssSssFilter[1].sssCorr);
                                log_print_to_file("==> Trying with PSS index: %d, SSS index: %d, PCI: %d, sssCorr: %d\n", pss_idx, sss_idx, pssSssFilter[1].pci, pssSssFilter[1].sssCorr);          
                            }
                        }
                        else if((pssSssFilter[2].pss_idx == pss_idx && pssSssFilter[2].sss_idx == sss_idx && pssSssFilter[2].sssCorr > 0))
                        {
                            if(PLMN_LOG_DEBGUG > 1)
                            {
                                printf("==> Trying with PSS index: %d, SSS index: %d, PCI: %d, sssCorr: %d\n", pss_idx, sss_idx, pssSssFilter[2].pci, pssSssFilter[2].sssCorr);          
                                log_print_to_file("==> Trying with PSS index: %d, SSS index: %d, PCI: %d, sssCorr: %d\n", pss_idx, sss_idx, pssSssFilter[2].pci, pssSssFilter[2].sssCorr);
                            }
                        }
                    #endif
                        // printf("==> Trying with PSS index: %d, SSS index: %d, PCI: %d, sssCorr: %d\n", pss_idx, sss_idx, pssSssFilter[0].pci, pssSssFilter[0].sssCorr);          
                        iodata = getPlmn4gCtrlReg(pdev);
                        iodata &= ~(63 << PLMN_4G_CTRL_SSS_IDX);
                        FPGA_outl(ioaddr,iodata);
                        iodata |= (sss_idx << PLMN_4G_CTRL_SSS_IDX);
                        FPGA_outl(ioaddr,iodata);
                        iodata |=  (1 << PLMN_4G_CTRL_START_MIB);
                        
                        FPGA_outl(ioaddr,iodata);
                        //printf("sss idx 1 %d iodata %x\n",sss_idx, getPlmn4gCtrlReg(pdev));
                        iodata &=  ~(1 << PLMN_4G_CTRL_START_MIB);
                        
                        FPGA_outl(ioaddr,iodata);  
                        //printf("sss idx 2 %d iodata %x\n",sss_idx, getPlmn4gCtrlReg(pdev));
                        // wait sss done
                        donests = getPlmn4gDoneStatus(pdev);
                        for (i = 0; i < PLMN_NUMBER_WATIING_STATUS; ++i)
                        {
                            donests = getPlmn4gDoneStatus(pdev);
                            if((donests & 1<<1))
                            {
                                break;
                                //sleep(1);
                            }
                            //milliseconds_sleep(1);
                            usleep(100); // sleep 0.1ms
                        }

                        *datasts = getPlmn4gSssStatus(pdev);
                        memcpy((void *) sss,(void *) datasts,sizeof(lsss_t));
                        //printf("sss done 2, sss cell: %d\n",sss->ncellid);

                        cellTable[cell_detected].fo = (int) getPlmn4gFreqOffset(pdev);

                        cellTable[cell_detected].sss = *sss;
                        // wait mib done
                        donests = getPlmn4gDoneStatus(pdev);
                        for (i = 0; i < PLMN_NUMBER_WATIING_STATUS; ++i)
                        {
                            donests = getPlmn4gDoneStatus(pdev);
                            if((donests & 1<<2))
                            {
                                break;
                            // sleep(1);
                            }
                            //milliseconds_sleep(1);
                            usleep(100); // sleep 0.1ms
                        }
                        
                        *datasts = getPlmn4gMibStatus(pdev); 
                        memcpy((void *) bch,(void *) datasts,sizeof(lbch_t));  
                        //printf("mib done, mib: %d\n",bch->detected);

                        //MIB Decoding 
                        if(bch->detected)
                        {
                            cellTable[cell_detected].bch = *bch;
                            // printf("MIB decoded successfully\n");
                        }
#if 0                       
                        else
                        {
                            // Manual RSRP running
                            int bwIdx = centerFreqToBw(plmnCenterFrequency);
                            iodata = getPlmn4gCtrlReg(pdev);
                            
                            iodata &= ~(7 << PLMN_4G_CTRL_NDLRB_MAN);
                            FPGA_outl(ioaddr,iodata);
                            iodata |= (bwIdx << PLMN_4G_CTRL_NDLRB_MAN);
                            FPGA_outl(ioaddr,iodata);

                            iodata = getPlmn4gCtrlReg(pdev); 
                            iodata |=  (1 << PLMN_4G_CTRL_MAN_RSRP);
                            FPGA_outl(ioaddr,iodata);   
                            iodata &=  ~(1 << PLMN_4G_CTRL_MAN_RSRP);                   
                            FPGA_outl(ioaddr,iodata);

                            cellTable[cell_detected].bch.mib = 0;

                            // printf("plmnCenterFrequency %d bwIdx %d mib %d\n",plmnCenterFrequency, bwIdx,cellTable[cell_detected].bch.mib);
                            cellTable[cell_detected].idxBwMan = bwIdx;
                        }
#endif
                        // wait power done
                        donests = getPlmn4gDoneStatus(pdev);
                        for (i = 0; i < PLMN_NUMBER_WATIING_STATUS; ++i)
                        {
                            donests = getPlmn4gDoneStatus(pdev);
                            if((donests & 1<<3))
                            {
                                break;
                            //  printf("cccc\n");
                            }
                            //milliseconds_sleep(1);
                            usleep(100); // sleep 0.1ms
                        }
                        pwr->crs_pwr = getPlmn4gCrsPwr(pdev);   
                        pwr->rssi =getPlmn4gRssi (pdev);   
                        pwr->ni_pwr = getPlmn4gNiPwr(pdev);  
                        cellTable[cell_detected].pwr = *pwr;  
                        cell_detected++;
                    }
                }
            }
        }
    }
//    printf("Number 4G cells detected: %d cells\n", cell_detected);

    if(cell_detected > 0)
       acturalCellDected =  lshow_cell_info(cellTable,cell_detected,plmnCenterFrequency);
    else
    {
        if(PLMN_LOG_DEBGUG > 0)
        {
            printf("LTE: NO CELL FOUND!\n");
        //    log_print_to_file("LTE: NO CELL FOUND!\n");
        }
    }
    if(PLMN_LOG_DEBGUG > 0)
    {
    //    log_print_to_file("======> END PLMN 4G CELL SEARCH CENTER Freq %d<======\n",plmnCenterFrequency);
    }    
    // /* summary detected all 3cells successfully*/
    // if(cell_detected == 3)
    //     counter++;
    /******************************************/

    //free memory
    free(datasts);
    free(pss);
    free(sss);
    free(bch);
    free(pwr);

    return acturalCellDected;
}




// get_bits function
uint64_t get_bits(const unsigned char* buffer, size_t buffer_len, int* bit_offset, int num_bits_to_read) {
    if (num_bits_to_read > 64 || num_bits_to_read < 0) { return 0; }
    uint64_t result = 0, i;
    for (i = 0; i < num_bits_to_read; ++i) {
        int current_bit_pos = *bit_offset + i;
        int byte_index = current_bit_pos / 8;
        int bit_in_byte = current_bit_pos % 8;
        if (byte_index >= buffer_len) { return 0; }
        result <<= 1;
        if ((buffer[byte_index] >> (7 - bit_in_byte)) & 1) { result |= 1; }
    }
    *bit_offset += num_bits_to_read;
    return result;
}

/**
 * Decodes the SIB1 payload 
 */
void decode_sib1_validated(const unsigned char* payload, size_t payload_len, SIB1_Info* info) {
    int bit_offset = 0, i;
    memset(info, 0, sizeof(SIB1_Info));

    // --- Common Configure and PLMN Info (32 bits / 4 bytes) ---
    get_bits(payload, payload_len, &bit_offset, 5); // Skip flags
    int num_plmn = get_bits(payload, payload_len, &bit_offset, 4) + 1;

	if(PLMN_LOG_DEBGUG > 1)
	{
		printf("\n num_plmn: %d\n", num_plmn);
	}

    for ( i = 0; i < num_plmn; ++i) {
        int mcc_present = get_bits(payload, payload_len, &bit_offset, 1);
        if (mcc_present) {
            uint64_t mcc_raw = get_bits(payload, payload_len, &bit_offset, 12);
			if(PLMN_LOG_DEBGUG > 1)
			{
				printf("MCC: %d%d%d\n", (int)(mcc_raw>>8)&0xF, (int)(mcc_raw>>4)&0xF, (int)(mcc_raw)&0xF);
		        log_print_to_file("MCC: %d%d%d\n", (int)(mcc_raw>>8)&0xF, (int)(mcc_raw>>4)&0xF, (int)(mcc_raw)&0xF);
			}
			if (i == 0) snprintf(info->mcc, sizeof(info->mcc), "%d%d%d", (int)(mcc_raw>>8)&0xF, (int)(mcc_raw>>4)&0xF, (int)(mcc_raw)&0xF);
			if (i == 1) snprintf(info->mcc_2, sizeof(info->mcc_2), "%d%d%d", (int)(mcc_raw>>8)&0xF, (int)(mcc_raw>>4)&0xF, (int)(mcc_raw)&0xF);
			if (i == 2) snprintf(info->mcc_3, sizeof(info->mcc_3), "%d%d%d", (int)(mcc_raw>>8)&0xF, (int)(mcc_raw>>4)&0xF, (int)(mcc_raw)&0xF);

        } else {
            if (i == 0) snprintf(info->mcc, sizeof(info->mcc), "N/A");
        }
        int mnc_len_flag = get_bits(payload, payload_len, &bit_offset, 1);
		int mnc_digits = mnc_len_flag == 0 ? 2 : 3;
        uint64_t mnc_raw = get_bits(payload, payload_len, &bit_offset, mnc_digits * 4);

		if(PLMN_LOG_DEBGUG > 1)
		{
		//	printf("\n mnc_digits: %d[%d]\n", mnc_digits,mnc_len_flag);
		}

		if (i == 0) {
            if (mnc_digits == 2) snprintf(info->mnc, sizeof(info->mnc), "%02d", (int)(((mnc_raw>>4)&0xF)*10 + (mnc_raw&0xF)));
            else snprintf(info->mnc, sizeof(info->mnc), "%d%d%d", (int)(mnc_raw>>8)&0xF, (int)(mnc_raw>>4)&0xF, (int)(mnc_raw)&0xF);
        }

		if (i == 1) {
            if (mnc_digits == 2) snprintf(info->mnc_2, sizeof(info->mnc_2), "%02d", (int)(((mnc_raw>>4)&0xF)*10 + (mnc_raw&0xF)));
            else snprintf(info->mnc_2, sizeof(info->mnc_2), "%d%d%d", (int)(mnc_raw>>8)&0xF, (int)(mnc_raw>>4)&0xF, (int)(mnc_raw)&0xF);
        }
		if (i == 2) {
            if (mnc_digits == 2) snprintf(info->mnc_3, sizeof(info->mnc_3), "%02d", (int)(((mnc_raw>>4)&0xF)*10 + (mnc_raw&0xF)));
            else snprintf(info->mnc_3, sizeof(info->mnc_3), "%d%d%d", (int)(mnc_raw>>8)&0xF, (int)(mnc_raw>>4)&0xF, (int)(mnc_raw)&0xF);
        }

		
		if(PLMN_LOG_DEBGUG > 1)
		{
		    printf("MNC: %02d\n", (int)(((mnc_raw>>4)&0xF)*10 + (mnc_raw&0xF)));
		    log_print_to_file("MNC: %02d\n", (int)(((mnc_raw>>4)&0xF)*10 + (mnc_raw&0xF)));
		}
        get_bits(payload, payload_len, &bit_offset, 1); // Skip reservedForOperatorUse
      //  break;
    }

    // --- The structure is now simple and confirmed ---
    // trackingAreaCode (16 bits) comes right after.
    info->tracking_area_code = (uint32_t)get_bits(payload, payload_len, &bit_offset, 16);
    
    // cellIdentity (28 bits) comes right after that.
    info->cell_identity = (uint32_t)get_bits(payload, payload_len, &bit_offset, 28);
    // cellIdentity (20 bits)
    info->cell_identity = info->cell_identity/256; // The last 8 bits are padding, so we shift right by 8 bits.

	if(PLMN_LOG_DEBGUG > 1)
	{
		printf("NEID (Cell Identity): %u\n", info->cell_identity);
		log_print_to_file("NEID (Cell Identity): %u\n", info->cell_identity);
	}

}

//bit reversal
unsigned char reverse_byte_bits(unsigned char b) {
    b = ((b & 0xF0) >> 4) | ((b & 0x0F) << 4);
    b = ((b & 0xCC) >> 2) | ((b & 0x33) << 2);
    b = ((b & 0xAA) >> 1) | ((b & 0x55) << 1);
    return b;
}

void reverse_payload_bits(const unsigned char* input_payload, unsigned char* output_payload, size_t len) {
    int i = 0;
    for (i = 0; i < len; ++i) {
        output_payload[i] = reverse_byte_bits(input_payload[i]);
    }
}

////
SIB1_Info resultsSib1; 

//Phuong
int runPlmn4gSib1(struct plmn_struct *pdev,unsigned int tcell)
{
    unsigned int ioaddr, iodata;
    int donests, test; 
    unsigned int tidx;
    int i = 0;

    int *datasts = calloc(1,sizeof(int));
    int *datapdsch1 = calloc(1,sizeof(int));
    int *datapdsch2 = calloc(1,sizeof(int));
    lpss_t *pss = calloc(1,sizeof(lpss_t));
    lsss_t *sss = calloc(1,sizeof(lsss_t));;
    lbch_t *bch = calloc(1,sizeof(lbch_t));
    lpwr_t *pwr = calloc(1,sizeof(lpwr_t));
    lcfi_t *cfi = calloc(1,sizeof(lcfi_t));;
    ldlcch_t *dci = calloc(1,sizeof(ldlcch_t));
    ldlsch_t *sch = calloc(1,sizeof(ldlsch_t));
    ldlsch1_t *sch1 = calloc(1,sizeof(ldlsch1_t));
    ldlsch2_t *sch2 = calloc(1,sizeof(ldlsch2_t));
    lcellinfo_t cellTable[32] = {0};
    char *sib1;
    char *sib1Reverse;
    char sib1data[47] = {0};
    int cell_detected = 0;
    int cntFilter = 0;

    // waiting for completing DCI detection
    uint16_t dci_fmt;
    uint16_t fmt1A_flag;
    uint16_t allocationType;
    uint16_t NGap;
    uint16_t RIV;
    uint16_t mcs;
    uint16_t harqProc;
    uint16_t nDI;
    uint16_t RV;
    uint16_t tpcPUCCH;

    if(PLMN_LOG_DEBGUG > 1)
    {
       log_print_to_file("====================> START PLMN 4G SIB1<====================\n");
    }

    ioaddr = pdev->plmn_reg_base + PLMN_4G_CTRL;

    //set mode 0 and freq compensation enable
    iodata = (0 << PLMN_4G_CTRL_MODE) | (1 << PLMN_4G_CTRL_FO_ENA);
    FPGA_outl(ioaddr,iodata);

    // start pss
    iodata |=  (1 << PLMN_4G_CTRL_STR_PSS);
    FPGA_outl(ioaddr,iodata);
    iodata &=  ~(1 << PLMN_4G_CTRL_STR_PSS);
    FPGA_outl(ioaddr,iodata);

    // wait pss done
    donests = getPlmn4gDoneStatus(pdev);
    for (i = 0; i < PLMN_NUMBER_WATIING_STATUS; ++i)
    {
        donests = getPlmn4gDoneStatus(pdev);
        if(donests & 1<<0)
        {
           break;
        }
        usleep(100); // sleep 0.1ms
    }

    *datasts = getPlmn4gPssStatus(pdev);
    memcpy((void *) pss,(void *) datasts,sizeof(lpss_t));
    //printf("pss detected %d, pss count %d\n",pss->detected, pss->count);

    if(pss->count > 0)
    {
        int pss_idx;
        for(pss_idx=0; pss_idx<pss->count; pss_idx++)
        {
            // start sss
            iodata = getPlmn4gCtrlReg(pdev);
            iodata &= ~(15 << PLMN_4G_CTRL_PSS_IDX);
            FPGA_outl(ioaddr,iodata);
            iodata |= (pss_idx << PLMN_4G_CTRL_PSS_IDX);
            FPGA_outl(ioaddr,iodata);
            iodata |=  (1 << PLMN_4G_CTRL_STR_SSS) ;
            // printf("pss idx %d iodata %x\n",pss_idx,iodata);
            FPGA_outl(ioaddr,iodata);
            iodata &=  ~(1 << PLMN_4G_CTRL_STR_SSS);
            // printf("pss idx %d iodata %x\n",pss_idx,iodata);
            FPGA_outl(ioaddr,iodata);  
            
            // wait sss done
            donests = getPlmn4gDoneStatus(pdev);
            for (i = 0; i < PLMN_NUMBER_WATIING_STATUS; ++i)
            {
                donests = getPlmn4gDoneStatus(pdev);
                if(donests & 1<<1)
                {
                break;
                }
                usleep(100); // sleep 0.1ms
            }

            *datasts = getPlmn4gSssStatus(pdev);            
            memcpy((void *) sss,(void *) datasts,sizeof(lsss_t));
            // printf("sss detected %d, sss count: %d\n",sss->detected,sss->count);

            if(sss->count > 0)
            {
                int sss_idx, sss_count;
                sss_count = sss->count;
                //===============Store and short to filter array====================
                cntFilter = 0;
                memset(pssSssFilter,0,sizeof(pssSssFilter));
                for(sss_idx=0; sss_idx < sss_count; sss_idx++)
                {
                    // start sss
                    iodata = getPlmn4gCtrlReg(pdev);
                    iodata &= ~(63 << PLMN_4G_CTRL_SSS_IDX);
                    FPGA_outl(ioaddr,iodata);
                    iodata |= (sss_idx << PLMN_4G_CTRL_SSS_IDX);
                    FPGA_outl(ioaddr,iodata);

                    // printf("==> sss idx %d \n",sss_idx);
                    pssSssFilter[cntFilter].pci = getPlmn4gPCIIndex(pdev);
                    pssSssFilter[cntFilter].sssCorr = getPlmn4gPCICor(pdev);
                    pssSssFilter[cntFilter].pss_idx = pss_idx;
                    pssSssFilter[cntFilter].sss_idx = sss_idx;
                    #if 0
                    if(PLMN_LOG_DEBGUG > 1)
                    {
                        printf("==> pssIdx %d_sssIdx %d_pci %d_sssCor %d\n",pss_idx, sss_idx, pssSssFilter[cntFilter].pci, pssSssFilter[cntFilter].sssCorr);
                        log_print_to_file("==> pssIdx %d_sssIdx %d_pci %d_sssCor %d\n",pss_idx, sss_idx, pssSssFilter[cntFilter].pci, pssSssFilter[cntFilter].sssCorr);
                    }
                    #endif

                    cntFilter++;
                    if(cntFilter >= MAX_PSS_SSS_THREAHOLD)
                        break;    
                }
                qsort(pssSssFilter, MAX_PSS_SSS_THREAHOLD, sizeof(struct strPssSssFilter), compareThresholds);
                //===============Store and short to filter array====================

                for(sss_idx=0; sss_idx < sss->count; sss_idx++)
                {
                    #if 0
                    if((pssSssFilter[0].pss_idx == pss_idx && pssSssFilter[0].sss_idx == sss_idx && pssSssFilter[0].sssCorr > 0 ))
                    {
                        if(PLMN_LOG_DEBGUG > 1)
                        {
                            printf("==> Trying with PSS index: %d, SSS index: %d, PCI: %d, sssCorr: %d\n", pss_idx, sss_idx, pssSssFilter[0].pci, pssSssFilter[0].sssCorr);
                            log_print_to_file("==> Trying with PSS index: %d, SSS index: %d, PCI: %d, sssCorr: %d\n", pss_idx, sss_idx, pssSssFilter[0].pci, pssSssFilter[0].sssCorr);          
                        }
                    }
                    else if((pssSssFilter[1].pss_idx == pss_idx && pssSssFilter[1].sss_idx == sss_idx && pssSssFilter[1].sssCorr > 0))
                    {
                        if(PLMN_LOG_DEBGUG > 1)
                        {
                            printf("==> Trying with PSS index: %d, SSS index: %d, PCI: %d, sssCorr: %d\n", pss_idx, sss_idx, pssSssFilter[1].pci, pssSssFilter[1].sssCorr);
                            log_print_to_file("==> Trying with PSS index: %d, SSS index: %d, PCI: %d, sssCorr: %d\n", pss_idx, sss_idx, pssSssFilter[1].pci, pssSssFilter[1].sssCorr);          
                        }
                    }
                    else if((pssSssFilter[2].pss_idx == pss_idx && pssSssFilter[2].sss_idx == sss_idx && pssSssFilter[2].sssCorr > 0))
                    {
                        if(PLMN_LOG_DEBGUG > 1)
                        {
                            printf("==> Trying with PSS index: %d, SSS index: %d, PCI: %d, sssCorr: %d\n", pss_idx, sss_idx, pssSssFilter[2].pci, pssSssFilter[2].sssCorr);          
                            log_print_to_file("==> Trying with PSS index: %d, SSS index: %d, PCI: %d, sssCorr: %d\n", pss_idx, sss_idx, pssSssFilter[2].pci, pssSssFilter[2].sssCorr);
                        }
                    }
                    #endif

                    if((pssSssFilter[0].pss_idx == pss_idx && pssSssFilter[0].sss_idx == sss_idx && pssSssFilter[0].sssCorr > 0 ) || (pssSssFilter[1].pss_idx == pss_idx && pssSssFilter[1].sss_idx == sss_idx && pssSssFilter[1].sssCorr > 0) || (pssSssFilter[2].pss_idx == pss_idx && pssSssFilter[2].sss_idx == sss_idx && pssSssFilter[2].sssCorr > 0))
                    {
                        // start mib
                        iodata = getPlmn4gCtrlReg(pdev);
                        iodata &= ~(63 << PLMN_4G_CTRL_SSS_IDX);
                        FPGA_outl(ioaddr,iodata);
                        iodata |= (sss_idx << PLMN_4G_CTRL_SSS_IDX);
                        FPGA_outl(ioaddr,iodata);
                        iodata |=  (1 << PLMN_4G_CTRL_START_MIB);
                        FPGA_outl(ioaddr,iodata);
                        iodata &=  ~(1 << PLMN_4G_CTRL_START_MIB);
                        FPGA_outl(ioaddr,iodata);  
                        
                        // wait sss done
                        donests = getPlmn4gDoneStatus(pdev);
                        for (i = 0; i < PLMN_NUMBER_WATIING_STATUS; ++i)
                        {
                            donests = getPlmn4gDoneStatus(pdev);
                            if(donests & 1<<1)
                            {
                                break;
                            }
                            //milliseconds_sleep(1);
                            usleep(100); // sleep 0.1ms
                        }

                        *datasts = getPlmn4gSssStatus(pdev);
                        memcpy((void *) sss,(void *) datasts,sizeof(lsss_t));
                        //printf("sss done 2, sss count: %d, cell %d\n",sss->count,sss->ncellid);

                        if (sss->ncellid == tcell)
                        {
                            tidx = sss_idx;
                            cellTable[tidx].sss = *sss;
                            cell_detected = 1;
                            break;
                        }

                        // wait mib done
                        donests = getPlmn4gDoneStatus(pdev);
                        for (i = 0; i < PLMN_NUMBER_WATIING_STATUS; ++i)
                        {
                            donests = getPlmn4gDoneStatus(pdev);
                            if(donests & 1<<2)
                            {
                            break;
                            }
                            usleep(100); // sleep 0.1ms
                        }
                        
                        *datasts = getPlmn4gMibStatus(pdev); 
                        memcpy((void *) bch,(void *) datasts,sizeof(lbch_t));  
                        //printf("mib done, mib: %d\n",bch->detected);

                        if(bch->detected == 0)
                            continue;

                        // wait power done
                        donests = getPlmn4gDoneStatus(pdev);
                        for (i = 0; i < PLMN_NUMBER_WATIING_STATUS; ++i)
                        {
                            donests = getPlmn4gDoneStatus(pdev);
                            if(donests & 1<<3)
                            {
                            break;
                            }
                            usleep(100); // sleep 0.1ms
                        }
                    }
                }
            }
            
            if(cell_detected)
                break;
        }
    }

    if(cell_detected == 0)
    {
        if(PLMN_LOG_DEBGUG > 1)
        {
            printf("CELL %d IS NOT FOUND!\n",tcell);
           log_print_to_file("CELL %d IS NOT FOUND!\n",tcell);
        }
        return 0;
    }
    // printf("s1\n");
    // set mode 2 to decode sib1
    iodata |= (2 << PLMN_4G_CTRL_MODE);
    FPGA_outl(ioaddr,iodata);
    // start mib
    iodata &= ~(63 << PLMN_4G_CTRL_SSS_IDX);
    FPGA_outl(ioaddr,iodata);
    iodata |= (tidx << PLMN_4G_CTRL_SSS_IDX);
    FPGA_outl(ioaddr,iodata);
    iodata |=  (1 << PLMN_4G_CTRL_START_MIB);
    FPGA_outl(ioaddr,iodata);
    iodata &=  ~(1 << PLMN_4G_CTRL_START_MIB);
    FPGA_outl(ioaddr,iodata); 

    // wait mib done
    donests = getPlmn4gDoneStatus(pdev);
    // while(!(donests & 1<<2))
    // {
    //     donests = getPlmn4gDoneStatus(pdev);
    // }
    for (i = 0; i < PLMN_NUMBER_WATIING_STATUS; ++i)
    {
        donests = getPlmn4gDoneStatus(pdev);
        if(donests & 1<<2)
        {
           break;
        }
        //milliseconds_sleep(1);
        usleep(100); // sleep 0.1ms
    }
    
    *datasts = getPlmn4gMibStatus(pdev); 
    memcpy((void *) bch,(void *) datasts,sizeof(lbch_t));  
    // printf("mib done, mib: %d\n",bch->detected);
    
    if(bch->detected)
	    cellTable[tidx].bch = *bch;
    else
    {
        if(PLMN_LOG_DEBGUG > 1)
        {
            printf("MIB IS NOT DETECTED Cell %d\n",tcell);
            log_print_to_file("MIB IS NOT DETECTED Cell %d\n",tcell);
        }
        return 0;
    }

    // wait power done
    donests = getPlmn4gDoneStatus(pdev);
    // while(!(donests & 1<<3))
    // {
    //     donests = getPlmn4gDoneStatus(pdev);
    // }
    for (i = 0; i < PLMN_NUMBER_WATIING_STATUS; ++i)
    {
        donests = getPlmn4gDoneStatus(pdev);
        if(donests & 1<<3)
        {
           break;
        }
        //milliseconds_sleep(1);
        usleep(100); // sleep 0.1ms
    }

    pwr->crs_pwr = getPlmn4gCrsPwr(pdev);   
    pwr->rssi =getPlmn4gRssi (pdev);   
    pwr->ni_pwr = getPlmn4gNiPwr(pdev);  
    cellTable[tidx].pwr = *pwr; 
    // show cell info
    // lshow_cell_info(&cellTable[tidx],cell_detected);

    //wait cfi done
    donests = getPlmn4gDoneStatus(pdev);
    // while(!(donests & 1<<4))
    // {
    //     donests = getPlmn4gDoneStatus(pdev);
    // }
    for (i = 0; i < PLMN_NUMBER_WATIING_STATUS; ++i)
    {
        donests = getPlmn4gDoneStatus(pdev);
        if(donests & 1<<4)
        {
           break;
        }
        //milliseconds_sleep(1);
        usleep(100); // sleep 0.1ms
    }
    *datasts = getPlmn4gCfiStatus(pdev);
    memcpy((void *) cfi,(void *) datasts,sizeof(lcfi_t));
    if(PLMN_LOG_DEBGUG > 1)
    {
        printf("CFI done, cfi: %d\n",cfi->cfi);
        log_print_to_file("CFI done, cfi: %d\n",cfi->cfi);
    }

    //wait dci done
    donests = getPlmn4gDoneStatus(pdev);
    // while(!(donests & 1<<5))
    // {
    //     donests = getPlmn4gDoneStatus(pdev);
    // }
    for (i = 0; i < PLMN_NUMBER_WATIING_STATUS; ++i)
    {
        donests = getPlmn4gDoneStatus(pdev);
        if(donests & 1<<5)
        {
           break;
        }
        //milliseconds_sleep(1);
        usleep(100); // sleep 0.1ms
    }
    *datasts = getPlmn4gDciStatus(pdev);
    memcpy((void *) dci,(void *) datasts,sizeof(ldlcch_t));
    if(PLMN_LOG_DEBGUG > 1)
    {
        printf("dci done, dci: %d\n",dci->detected);
        log_print_to_file("dci done, dci: %d\n",dci->detected);
    }

    if(dci->detected)
    {
        //DCIParser(plmnAdrr->dlcch.dci,bw_idx,plmnAdrr->sss.duplexmode,&dci_fmt,&fmt1A_flag,&allocationType,&NGap,&RIV,&mcs,&harqProc,&nDI,&RV,&tpcPUCCH);
        // printf("bw_id: %d\n", cellTable[tidx].bch.mib >> 21 &((1<<3)-1));
        dci4G_Parser(dci->dci, cellTable[tidx].bch.mib >> 21 &((1<<3)-1), sss->duplexmode, &dci_fmt, &fmt1A_flag, &allocationType, &NGap, &RIV, &mcs, &harqProc, &nDI, &RV, &tpcPUCCH);

        if(PLMN_LOG_DEBGUG > 1)
        {
            printf("========> DCI IS DETECTED <===========\n");
            log_print_to_file("========> DCI IS DETECTED <===========\n");
            printf("DCI INFO: \n");
            log_print_to_file("DCI INFO: \n");

            if(dci_fmt)
            {
                printf("[DCI format type   ] = 1C\n");
                log_print_to_file("[DCI format type   ] = 1C\n");
                if(allocationType)
            	{
	                printf("[Allocation type   ] = Distributed\n");
	                log_print_to_file("[Allocation type   ] = Distributed\n");
            	}
                else
                {
                    printf("[Allocation type   ] = Localized\n");
                    printf("[RIV		   ] = %d\n",RIV);
                    printf("[mcs		   ] = %d\n",mcs);
                    printf("[NGap		   ] = %d\n",NGap);

				    log_print_to_file("[Allocation type   ] = Localized\n");
                    log_print_to_file("[RIV		   ] = %d\n",RIV);
                    log_print_to_file("[mcs		   ] = %d\n",mcs);
                    log_print_to_file("[NGap		   ] = %d\n",NGap);
                }
            }
            else
            {
                if(fmt1A_flag)
            	{
	                printf("[DCI format type   ] = 1A\n");
	                log_print_to_file("[DCI format type   ] = 1A\n");
				
            	}
                else
            	{
	                printf("[DCI format type   ] = 0\n");
					log_print_to_file("[DCI format type   ] = 0\n");
            	}

                if(allocationType)
            	{
	                printf("[Allocation type   ] = Distributed\n");
	                log_print_to_file("[Allocation type   ] = Distributed\n");
            	}
                else
                {
                    printf("[Allocation type   ] = Localized\n");
                    printf("[RIV               ] = %d\n",RIV);
                    printf("[mcs               ] = %d\n",mcs);
                    printf("[harq Process Num  ] = %d\n",harqProc);
                    printf("[nDI               ] = %d\n",nDI);
                    printf("[RV                ] = %d\n",RV);
                    printf("[tpcPUCCH          ] = %d\n",tpcPUCCH);

					log_print_to_file("[Allocation type   ] = Localized\n");
                    log_print_to_file("[RIV               ] = %d\n",RIV);
                    log_print_to_file("[mcs               ] = %d\n",mcs);
                    log_print_to_file("[harq Process Num  ] = %d\n",harqProc);
                    log_print_to_file("[nDI               ] = %d\n",nDI);
                    log_print_to_file("[RV                ] = %d\n",RV);
                    log_print_to_file("[tpcPUCCH          ] = %d\n",tpcPUCCH);
                }
            }
        }
    }
    else
    {
        if(PLMN_LOG_DEBGUG > 1)
        {
            printf("DCI IS NOT DETECTED!\n");
            log_print_to_file("========> DCI IS NOT DETECTED <===========\n");
        }
        return 0;
    }

    //wait sch done
    donests = getPlmn4gDoneStatus(pdev);
    // while(!(donests & 1<<6))
    // {
    //     donests = getPlmn4gDoneStatus(pdev);
    // }
    for (i = 0; i < PLMN_NUMBER_WATIING_STATUS; ++i)
    {
        donests = getPlmn4gDoneStatus(pdev);
        if(donests & 1<<6)
        {
           break;
        }
        //milliseconds_sleep(1);
        usleep(100); // sleep 0.1ms
    }
    // *datasts = getPlmn4gSchStatus(pdev);
    // printf("data: %x\n", *datasts);
    // memcpy((void *) sch, (void *) datasts, sizeof(ldlsch_t));

    *datapdsch1 = getPlmn4gSch1Status(pdev);
    // printf("datapdsch1: %x\n", *datapdsch1);
    memcpy((void *) sch1, (void *) datapdsch1, sizeof(ldlsch1_t));

    *datapdsch2 = getPlmn4gSch2Status(pdev);
    // printf("datapdsch2: %x\n", *datapdsch2);
    memcpy((void *) sch2, (void *) datapdsch2, sizeof(ldlsch2_t));

    // read sib1
    if(sch2->crc_err == 0)
    {
        if(PLMN_LOG_DEBGUG > 1)
        {
            printf("SIB1 IS DETECTED!\n");
            printf("PDSCH CONFIGURATION: \n");
            printf("[Number of VRBs   ] = %d\n", sch1->nRB);
            printf("[Start VRB        ] = %d\n", sch1->startRB);
            printf("[TB size          ] = %d\n", sch2->tbs);
            printf("[Modulation       ] = QPSK\n");
            printf("[RV               ] = %d\n", sch1->rv);
            log_print_to_file("========> SIB1 IS DETECTED <===========\n");
            log_print_to_file("[Number of VRBs   ] = %d\n", sch1->nRB);
            log_print_to_file("[Start VRB        ] = %d\n", sch1->startRB);
            log_print_to_file("[TB size          ] = %d\n", sch2->tbs);
        }
            sib1 = malloc(sch2->tbs/8);
            if(PLMN_LOG_DEBGUG > 1)
            {
                printf("SIB1 DATA: \n");
                log_print_to_file("SIB1 DATA: \n");
            }
            for(i=0;i<sch2->tbs/8;i++)
            {
 		        ioaddr = pdev->plmn_reg_base + PLMN_4G_CTRL;
            	// set ctrl sib1 = 1
            	iodata = (0 << PLMN_4G_CTRL_SIB1);  // iodata = 0
            	FPGA_outl(ioaddr,iodata);
            	usleep(100); // sleep 0.1ms
            	iodata = (1 << PLMN_4G_CTRL_SIB1);  // iodata = 1
            	FPGA_outl(ioaddr,iodata);
            	usleep(100); // sleep 0.1ms
            	iodata = (0 << PLMN_4G_CTRL_SIB1);  // iodata = 0
            	FPGA_outl(ioaddr,iodata);
            	usleep(100); // sleep 0.1ms
            	sib1[i] = (char) getPlmn4gSib1Data(pdev);
                if(PLMN_LOG_DEBGUG > 1)
                {
            	    printf("%x ", sib1[i]);
                }

                if(PLMN_LOG_DEBGUG > 1)
                {
                    log_print_to_file("%x ", sib1[i]);
                }

            	// set ctrl sib1 = 0
            	usleep(100); // sleep 0.1ms
            }
            if(PLMN_LOG_DEBGUG > 1)
            {
                printf("\n");
            }
            if(PLMN_LOG_DEBGUG > 1)
            {
                log_print_to_file("\n");
            }

        //Hardcode SIB1 payload for testing
        // unsigned char hardcoded_payload[] = {
        //     0x2c, 0x56, 0xb1, 0x21, 0xb1, 0x0c, 0x88, 0x60, 0x40, 0x61, 0x0a, 0xf8,
        //     0x1d, 0x0e, 0xaa, 0x12, 0xad, 0x4c, 0x90, 0x12, 0x8a, 0x16
        // };
        // sch2->tbs = sizeof(hardcoded_payload) * 8; // Assuming hardcoded_payload is the correct size for SIB1  

        //end Hardcode SIB1 payload for testing


        sib1Reverse = malloc(sch2->tbs/8);
        reverse_payload_bits((const unsigned char*)sib1, (unsigned char*)sib1Reverse, sch2->tbs/8);

        if(PLMN_LOG_DEBGUG > 0)
        {
            printf("SIB1 Reverse DATA: \n");
            for ( i = 0; i < sch2->tbs/8; ++i) {
                printf("%02x", sib1Reverse[i]);
            }
			printf("\n");

			log_print_to_file("SIB1 Reverse DATA: \n");
            for ( i = 0; i < sch2->tbs/8; ++i) {
                log_print_to_file("%02x", sib1Reverse[i]);
            }
			log_print_to_file("\n");
        }

        // SIB1_Info resultsSib1;
        decode_sib1_validated(sib1Reverse, sch2->tbs/8, &resultsSib1);
        strcpy(resultsSib1.plmn, resultsSib1.mcc);
        strcat(resultsSib1.plmn, resultsSib1.mnc);

        strcpy(resultsSib1.subplmn_1, resultsSib1.mcc);
        strcat(resultsSib1.subplmn_1, resultsSib1.mnc);

        strcpy(resultsSib1.subplmn_2, resultsSib1.mcc_2);
        strcat(resultsSib1.subplmn_2, resultsSib1.mnc_2);

        strcpy(resultsSib1.subplmn_3, resultsSib1.mcc_3);
        strcat(resultsSib1.subplmn_3, resultsSib1.mnc_3);

        if(PLMN_LOG_DEBGUG > 0)
        {
            printf("\n--- FINAL VALIDATED DECODE RESULTS ---\n");
            printf("MCC: %s\n", resultsSib1.mcc);
            printf("MNC: %s\n", resultsSib1.mnc);
            printf("PLMN: %s\n",resultsSib1.plmn);
            printf("Tracking Area Code: %u\n", resultsSib1.tracking_area_code);
            printf("Cell Identity: %u (Hex: %#x)\n", resultsSib1.cell_identity, resultsSib1.cell_identity);
            printf("\n");

            log_print_to_file("\n--- FINAL VALIDATED DECODE RESULTS ---\n");
            log_print_to_file("MCC: %s\n", resultsSib1.mcc);
            log_print_to_file("MNC: %s\n", resultsSib1.mnc);
            log_print_to_file("PLMN: %s\n",resultsSib1.plmn);
            // log_print_to_file("Tracking Area Code: %u\n", resultsSib1.tracking_area_code);
            log_print_to_file("NEID: %u (Hex: %#x)\n", resultsSib1.cell_identity, resultsSib1.cell_identity);
        }

    }
    else
    {
        if(PLMN_LOG_DEBGUG > 0)
        {
            printf("SIB1 IS NOT DETECTED!\n");
            log_print_to_file("========> SIB1 IS NOT DETECTED <===========\n");
        }
    }

    if(PLMN_LOG_DEBGUG > 1)
    {
        log_print_to_file("====================> END PLMN 4G SIB1<====================\n");
    }
    //free memory
    free(datasts);
    free(datapdsch1);
    free(datapdsch2);
    free(pss);
    free(sss);
    free(bch);
    free(pwr);
    free(cfi);
    free(dci);
    free(sch);
}

int freqCenteToBandwidth(int freqCenter)
{
    int bandwidth = 0;
    switch(freqCenter)
    {
        case 1815000:
        case 2120000:
            bandwidth = 20;
            break;
        case 867500:
        case 2122500:
            bandwidth = 15;
            break;
        case 865000:
        case 2125000:
            bandwidth = 10;
            break;
        case 2112500:
            bandwidth = 5;
            break;
        default:
            bandwidth = 20;
            break;
    }
    return bandwidth;
}

#define MAX_COUNT_FAIL 20 // Number of consecutive decode fails to reset the buffer for that cell 
struct strFullPlmnTable plmn4gFullTable[MAX_CELL] = {0};

int runPlmn4gSib1AllCell(struct plmn_struct *pdev, int plmnCenterFrequency)
{
    unsigned int ioaddr, iodata;
    int donests, test; 
    int i = 0;
    int gIdxCell0 = 0; //index Cell 0
    int gIdxCell1 = 0; //index Cell 1   
    int gIdxCell2 = 0; //index Cell 2

    int *datasts = calloc(1,sizeof(int));
    int *datapdsch1 = calloc(1,sizeof(int));
    int *datapdsch2 = calloc(1,sizeof(int));
    lpss_t *pss = calloc(1,sizeof(lpss_t));
    lsss_t *sss = calloc(1,sizeof(lsss_t));;
    lbch_t *bch = calloc(1,sizeof(lbch_t));
    lpwr_t *pwr = calloc(1,sizeof(lpwr_t));
    lcfi_t *cfi = calloc(1,sizeof(lcfi_t));;
    ldlcch_t *dci = calloc(1,sizeof(ldlcch_t));
    ldlsch_t *sch = calloc(1,sizeof(ldlsch_t));
    ldlsch1_t *sch1 = calloc(1,sizeof(ldlsch1_t));
    ldlsch2_t *sch2 = calloc(1,sizeof(ldlsch2_t));
    lcellinfo_t cellTable = {0};
    char *sib1;
    char *sib1Reverse;
    char sib1data[47] = {0};
    int cell_detected = 0;
    int cntFilter = 0;
	int status = 1;

    // waiting for completing DCI detection
    uint16_t dci_fmt;
    uint16_t fmt1A_flag;
    uint16_t allocationType;
    uint16_t NGap;
    uint16_t RIV;
    uint16_t mcs;
    uint16_t harqProc;
    uint16_t nDI;
    uint16_t RV;
    uint16_t tpcPUCCH;

    if(PLMN_LOG_DEBGUG > 1)
    {
		printf("====================> START PLMN 4G SIB1<====================[%d]\n",plmnCenterFrequency);

       	log_print_to_file("====================> START PLMN 4G SIB1<====================[%d]\n",plmnCenterFrequency);
    }

    ioaddr = pdev->plmn_reg_base + PLMN_4G_CTRL;

    //set mode 0 and freq compensation enable
    iodata = (2 << PLMN_4G_CTRL_MODE) | (1 << PLMN_4G_CTRL_FO_ENA);
    FPGA_outl(ioaddr,iodata);

    // start pss
    iodata |=  (1 << PLMN_4G_CTRL_STR_PSS);
    FPGA_outl(ioaddr,iodata);
    iodata &=  ~(1 << PLMN_4G_CTRL_STR_PSS);
    FPGA_outl(ioaddr,iodata);

    // wait pss done
    donests = getPlmn4gDoneStatus(pdev);
    for (i = 0; i < PLMN_NUMBER_WATIING_STATUS; ++i)
    {
        donests = getPlmn4gDoneStatus(pdev);
        if(donests & 1<<0)
        {
           break;
        }
        usleep(100); // sleep 0.1ms
    }

    *datasts = getPlmn4gPssStatus(pdev);
    memcpy((void *) pss,(void *) datasts,sizeof(lpss_t));
//    printf("pss detected %d, pss count %d\n",pss->detected, pss->count);

    if(pss->count > 0)
    {
        int pss_idx;
        for(pss_idx=0; pss_idx<pss->count; pss_idx++)
        {
            // start sss
            iodata = getPlmn4gCtrlReg(pdev);
            iodata &= ~(15 << PLMN_4G_CTRL_PSS_IDX);
            FPGA_outl(ioaddr,iodata);
            iodata |= (pss_idx << PLMN_4G_CTRL_PSS_IDX);
            FPGA_outl(ioaddr,iodata);
            iodata |=  (1 << PLMN_4G_CTRL_STR_SSS) ;
            // printf("pss idx %d iodata %x\n",pss_idx,iodata);
            FPGA_outl(ioaddr,iodata);
            iodata &=  ~(1 << PLMN_4G_CTRL_STR_SSS);
            // printf("pss idx %d iodata %x\n",pss_idx,iodata);
            FPGA_outl(ioaddr,iodata);  
            
            // wait sss done
            donests = getPlmn4gDoneStatus(pdev);
            for (i = 0; i < PLMN_NUMBER_WATIING_STATUS; ++i)
            {
                donests = getPlmn4gDoneStatus(pdev);
                if(donests & 1<<1)
                {
                    break;
                }
                usleep(100); // sleep 0.1ms
            }

            *datasts = getPlmn4gSssStatus(pdev);            
            memcpy((void *) sss,(void *) datasts,sizeof(lsss_t));
            // printf("sss detected %d, sss count: %d\n",sss->detected,sss->count);

            if(sss->count > 0)
            {
                int sss_idx, sss_count;
                sss_count = sss->count;
                // //===============Store and short to filter array====================
                cntFilter = 0;
                memset(pssSssFilter,0,sizeof(pssSssFilter));
                for(sss_idx=0; sss_idx < sss_count; sss_idx++)
                {
                    // start sss
                    iodata = getPlmn4gCtrlReg(pdev);
                    iodata &= ~(63 << PLMN_4G_CTRL_SSS_IDX);
                    FPGA_outl(ioaddr,iodata);
                    iodata |= (sss_idx << PLMN_4G_CTRL_SSS_IDX);
                    FPGA_outl(ioaddr,iodata);

                    // printf("==> sss idx %d \n",sss_idx);
                    pssSssFilter[cntFilter].pci = getPlmn4gPCIIndex(pdev);
                    pssSssFilter[cntFilter].sssCorr = getPlmn4gPCICor(pdev);
                    pssSssFilter[cntFilter].pss_idx = pss_idx;
                    pssSssFilter[cntFilter].sss_idx = sss_idx;
                    #if 0
                    if(PLMN_LOG_DEBGUG > 1)
                    {
                        printf("==> pssIdx %d_sssIdx %d_pci %d_sssCor %d\n",pss_idx, sss_idx, pssSssFilter[cntFilter].pci, pssSssFilter[cntFilter].sssCorr);
                        log_print_to_file("==> pssIdx %d_sssIdx %d_pci %d_sssCor %d\n",pss_idx, sss_idx, pssSssFilter[cntFilter].pci, pssSssFilter[cntFilter].sssCorr);
                    }
                    #endif

                    cntFilter++;
                    if(cntFilter >= MAX_PSS_SSS_THREAHOLD)
                        break;    
                }
                qsort(pssSssFilter, MAX_PSS_SSS_THREAHOLD, sizeof(struct strPssSssFilter), compareThresholds);
                //===============Store and short to filter array====================

                for(sss_idx=0; sss_idx < sss->count; sss_idx++)
                {
                    if((pssSssFilter[0].pss_idx == pss_idx && pssSssFilter[0].sss_idx == sss_idx && pssSssFilter[0].sssCorr > 0 ) || (pssSssFilter[1].pss_idx == pss_idx && pssSssFilter[1].sss_idx == sss_idx && pssSssFilter[1].sssCorr > 0) || (pssSssFilter[2].pss_idx == pss_idx && pssSssFilter[2].sss_idx == sss_idx && pssSssFilter[2].sssCorr > 0))
                    {
                        memset(&cellTable,0, sizeof(cellTable));
                        memset(bch,0, sizeof(lbch_t));
                        memset(pwr,0, sizeof(lpwr_t));
                        memset(cfi,0, sizeof(lcfi_t));
                        memset(dci,0, sizeof(ldlcch_t));
                        memset(sch,0, sizeof(ldlsch_t));
                        memset(sch1,0, sizeof(ldlsch1_t));
                        memset(sch2,0, sizeof(ldlsch2_t));
                        memset(datapdsch1,0,sizeof(int));
                        memset(datapdsch2,0,sizeof(int));
 
                        // start mib
                        iodata = getPlmn4gCtrlReg(pdev);
                        iodata &= ~(63 << PLMN_4G_CTRL_SSS_IDX);
                        FPGA_outl(ioaddr,iodata);
                        iodata |= (sss_idx << PLMN_4G_CTRL_SSS_IDX);
                        FPGA_outl(ioaddr,iodata);
                        iodata |=  (1 << PLMN_4G_CTRL_START_MIB);
                        FPGA_outl(ioaddr,iodata);
                        iodata &=  ~(1 << PLMN_4G_CTRL_START_MIB);
                        FPGA_outl(ioaddr,iodata);  
                        
                        // wait sss done
                        donests = getPlmn4gDoneStatus(pdev);
                        for (i = 0; i < PLMN_NUMBER_WATIING_STATUS; ++i)
                        {
                            donests = getPlmn4gDoneStatus(pdev);
                            if(donests & 1<<1)
                            {
                                break;
                            }
                            //milliseconds_sleep(1);
                            usleep(100); // sleep 0.1ms
                        }

                        *datasts = getPlmn4gSssStatus(pdev);
                        memcpy((void *) sss,(void *) datasts,sizeof(lsss_t));
                        
                        cellTable.fo = (int) getPlmn4gFreqOffset(pdev);

                        cellTable.sss = *sss;
                        
                        // wait mib done
                        donests = getPlmn4gDoneStatus(pdev);
                        for (i = 0; i < PLMN_NUMBER_WATIING_STATUS; ++i)
                        {
                            donests = getPlmn4gDoneStatus(pdev);
                            if(donests & 1<<2)
                            {
                                break;
                            }
                            usleep(100); // sleep 0.1ms
                        }
                        
                        *datasts = getPlmn4gMibStatus(pdev); 
                        memcpy((void *) bch,(void *) datasts,sizeof(lbch_t));  
                        //printf("mib done, mib: %d\n",bch->detected);

                        //MIB Decoding 
                        if(bch->detected)
                        {
                            cellTable.bch = *bch;
                            // printf("MIB decoded successfully\n");
                        }

                        // wait power done
                        donests = getPlmn4gDoneStatus(pdev);
                        for (i = 0; i < PLMN_NUMBER_WATIING_STATUS; ++i)
                        {
                            donests = getPlmn4gDoneStatus(pdev);
                            if(donests & 1<<3)
                            {
                                break;
                            }
                            usleep(100); // sleep 0.1ms
                        }

                        pwr->crs_pwr = getPlmn4gCrsPwr(pdev);   
                        pwr->rssi =getPlmn4gRssi (pdev);   
                        pwr->ni_pwr = getPlmn4gNiPwr(pdev);  
                        cellTable.pwr = *pwr;  

                        // lshow_cell_info(cellTable,1,plmnCenterFrequency);

                        //=================Store Cell Info into Table======================//
                            
                        float crs_pwr;
                        float rssi;
                        float ni;
                        float rsrq;
                        float sinr;

                        unsigned short SFN;
                        unsigned short SFN_h;
                        unsigned short Ng;
                        unsigned short PHICHDuration;
                        unsigned short bw_idx;
                        unsigned short NDLRB;
                        unsigned short bandwidth;



                        int i, cntCell = 0;
                        struct repeater_struct	    	*prpt;
                        prpt = getRptDev();  
                        struct plmn_struct *pdev;
                        pdev = getPlmnDev();
                        int bandIdx = 0;
                        bandIdx = pdev->band_sel;
                        int bwIdxStore = 0;
                        //The loss from the donor input to the ADC + The loss from the ADC to the FPGA - DNC Gain Total + 6dB offset
                        int offset_donorAnt_to_PLMN = prpt->dlDncGain[bandIdx] - prpt->sys_dl_dnc_gain_offset[bandIdx]  - prpt->sys_dl_dnc_tot[bandIdx] + 600;
                        int plmnAlcGain = getPlmnAlcGain(pdev); //update ALC Gain for PLMN
                        offset_donorAnt_to_PLMN = (offset_donorAnt_to_PLMN + plmnAlcGain)/100;
                        
                        if(PLMN_LOG_DEBGUG > 0)
                        {
                            printf("\n:-------------------------------:\n");
                        }

                        {
                            // printf("i %d: mib %d \n", i,cellPtr[i].bch.mib);
                            if(cellTable.bch.mib != 0)
                            {
                                SFN_h = (cellTable.bch.mib >> 10) & ((1<<8) - 1);
                                SFN = (SFN_h << 2) + cellTable.bch.nfmod4;
                                Ng =   (cellTable.bch.mib >> 18) & ((1<<2) - 1);
                                PHICHDuration = (cellTable.bch.mib >> 20) & ((1<<1) - 1);
                                bw_idx = (cellTable.bch.mib >> 21) & ((1<<3) - 1);
                            }else
                            {
                                bw_idx = cellTable.idxBwMan;
                            }
                            switch(bw_idx){
                                case 0:
                                    NDLRB = 6;
                                    bandwidth = 1;
                                    break;
                                case 1:
                                    NDLRB = 15;
                                    bandwidth = 3;
                                    break;
                                case 2:
                                    NDLRB = 25;
                                    bandwidth = 5;
                                    break;
                                case 3:
                                    NDLRB = 50;
                                    bandwidth = 10;
                                    break;
                                case 4:
                                    NDLRB = 75;
                                    bandwidth = 15;
                                    break;
                                case 5:
                                    NDLRB = 100;
                                    bandwidth = 20;
                                    break;
                            }
                            
                            crs_pwr = 10*log10((float)cellTable.pwr.crs_pwr/4194304) - 10*log10(2048) - offset_donorAnt_to_PLMN ;// 47.07;
                            rssi = 10*log10((float)cellTable.pwr.rssi/4096) -  10*log10(2048) - offset_donorAnt_to_PLMN;// 47.07; 
                            ni 	= 10*log10((float)cellTable.pwr.ni_pwr/4194304) - 10*log10(2048) - offset_donorAnt_to_PLMN;//47.07;

                            rsrq = crs_pwr - rssi + 10*log10(NDLRB);
                            sinr = crs_pwr - ni;

                            
                    #if 1
                            // if( ( rsrq < -28 || sinr < -15) || NDLRB  == 6)
                            if(NDLRB  == 6)
                            {
                                continue; //ignore invalid cell
                            }
                    #endif

                            if(PLMN_LOG_DEBGUG > 0)
                            {
                                float offset;

                                printf("==>LTE CELL INFO:\n");
                                log_print_to_file("==>LTE CELL INFO:[%d]\n",plmnCenterFrequency);
                                printf("[CELLID    ] = %d\n",cellTable.sss.ncellid);
                                log_print_to_file("[CELLID    ] = %d\n",cellTable.sss.ncellid);
                                // if(cellTable.sss.duplexmode)
                                // 	printf("[DUPLEX MODE     ] = TDD\n");
                                // else
                                // 	printf("[DUPLEX MODE     ] = FDD\n");

                                printf("[Frequency Offset] =  %.2f Hz \n",(float)(cellTable.fo)*7500/8192);
                                log_print_to_file("[Frequency Offset] =  %.2f Hz \n",(float)(cellTable.fo)*7500/8192);    

                                // printf("==> MIB INFO: \n");
                                printf("[Number of CRS Ports ] = %d\n",cellTable.bch.ncrs_ports);
                                printf("[System Frame Number ] = %d\n",SFN);
                                printf("[Ng                  ] = %d\n",Ng);
                                printf("[PHICH Duration      ] = %d\n",PHICHDuration);
                                printf("[NDLRB     ] = %d\n",NDLRB);
                                log_print_to_file("[Number of CRS Ports ] = %d\n",cellTable.bch.ncrs_ports);
                                log_print_to_file("[System Frame Number ] = %d\n",SFN);
                                log_print_to_file("[Ng                  ] = %d\n",Ng);
                                log_print_to_file("[PHICH Duration      ] = %d\n",PHICHDuration);
                                log_print_to_file("[NDLRB     ] = %d\n",NDLRB);

                                // printf("==> POWER INFO: \n");
                                printf("[RSRP      ] = %.2f\n",crs_pwr);
                                printf("[RSSI      ] = %.2f\n",rssi);
                                printf("[RSRQ      ] = %.2f\n",rsrq);
                                printf("[SINR      ] = %.2f\n",sinr);
                                log_print_to_file("[RSRP      ] = %.2f\n",crs_pwr);
                                log_print_to_file("[RSSI      ] = %.2f\n",rssi);
                                log_print_to_file("[RSRQ      ] = %.2f\n",rsrq);
                                log_print_to_file("[SINR      ] = %.2f\n",sinr);            

                                printf(":-------------------------------:\n");
                            //    log_print_to_file(":-------------------------------:\n");
                            }
                            bwIdxStore = bandwidthToIndex(bandwidth);
                            if(NDLRB > 6 && crs_pwr > -130 && cellTable.bch.ncrs_ports > 0) //ignore cells with NDLRB <= 6, only 3 cells are stored
                            {
                                prpt->FreqOffset[bandIdx]= (float)(cellTable.fo)*7500/8192;

                                int flagUpdated = 0, k =0;
                                for( k = 0; k < MAX_CELL; k++)
                                {
                                    if(plmn4gFullTable[k].pci[bandIdx][bwIdxStore] == cellTable.sss.ncellid)
                                    {
                                        float newSinr = sinr;

                                        // --- calculate average SINR ---
                                        unsigned int count = plmn4gFullTable[k].sinrSampleCount[bandIdx][bwIdxStore];
                                        float currentAvgF = plmn4gFullTable[k].sinrAvg[bandIdx][bwIdxStore];

                                         if (count == 0) {
                                            count = 1;
                                            currentAvgF = newSinr;
                                         }
                                        else if (count < 30) //limit to 30 samples for average
                                            count++;
                                        
                                        float updatedAvgF = currentAvgF + (newSinr - currentAvgF) / (float)count; //newAvg=((count−1)x oldAvg+newValue)​/count
                                        // printf("final %d Update CellID %d: Old SINR Avg = %.2f, New SINR = %.2f, Updated SINR Avg = %.2f, Sample Count = %u\n",(short)roundf(updatedAvgF),
                                        // cellTable.sss.ncellid, (double)currentAvgF, (double)newSinr, (double)updatedAvgF, count);
                                        
                                        plmn4gFullTable[k].sinrSampleCount[bandIdx][bwIdxStore] = count;
                                        plmn4gFullTable[k].sinrAvg[bandIdx][bwIdxStore] = updatedAvgF;

                                        plmn4gFullTable[k].rsrp[bandIdx][bwIdxStore] = (short)roundf(crs_pwr);
                                        plmn4gFullTable[k].rsrq[bandIdx][bwIdxStore] = (short)roundf(rsrq);
                                        plmn4gFullTable[k].rssi[bandIdx][bwIdxStore] = (short)roundf(rssi);
                                        plmn4gFullTable[k].sinr[bandIdx][bwIdxStore] = (short)roundf(sinr);
                                        plmn4gFullTable[k].freqCenter[bandIdx][bwIdxStore] = plmnCenterFrequency;
                                        plmn4gFullTable[k].cntMiBDetected[bandIdx][bwIdxStore] += 1;
                                        // Reset miss counter
                                        plmn4gFullTable[k].missCount[bandIdx][bwIdxStore] = 0;
                                        flagUpdated = 1;
                                        break;
                                    }
                                }
                                if(flagUpdated == 0)
                                {
                                    for(k = 0; k < MAX_CELL; k++)
                                    {
                                        if(plmn4gFullTable[k].pci[bandIdx][bwIdxStore] == 0)
                                        {
                                            plmn4gFullTable[k].pci[bandIdx][bwIdxStore] = cellTable.sss.ncellid;
                                            plmn4gFullTable[k].rsrp[bandIdx][bwIdxStore] = (short)roundf(crs_pwr);
                                            plmn4gFullTable[k].rsrq[bandIdx][bwIdxStore] = (short)roundf(rsrq);
                                            plmn4gFullTable[k].rssi[bandIdx][bwIdxStore] = (short)roundf(rssi);
                                            plmn4gFullTable[k].sinr[bandIdx][bwIdxStore] = (short)roundf(sinr);
                                            plmn4gFullTable[k].freqCenter[bandIdx][bwIdxStore] = plmnCenterFrequency;
                                            plmn4gFullTable[k].cntMiBDetected[bandIdx][bwIdxStore] += 1;
                                            plmn4gFullTable[k].sinrSampleCount[bandIdx][bwIdxStore] = 1;
                                            plmn4gFullTable[k].sinrAvg[bandIdx][bwIdxStore] = (short)roundf(sinr);
                                            plmn4gFullTable[k].missCount[bandIdx][bwIdxStore] = 0; // reset counter
                                            break;
                                        }
                                            
                                    }
                                }

                                for (k = 0; k < MAX_CELL; k++)
                                {
                                    if (plmn4gFullTable[k].pci[bandIdx][bwIdxStore] != 0)
                                    {
                                        // increase missCount if can not detect cell
                                        if (plmn4gFullTable[k].pci[bandIdx][bwIdxStore] != cellTable.sss.ncellid)
                                        {
                                            plmn4gFullTable[k].missCount[bandIdx][bwIdxStore]++;

                                            // reset cell when reach max fail count
                                            if (plmn4gFullTable[k].missCount[bandIdx][bwIdxStore] >= MAX_COUNT_FAIL)
                                            {
                                                plmn4gFullTable[k].pci[bandIdx][bwIdxStore]        = 0;
                                                plmn4gFullTable[k].rsrp[bandIdx][bwIdxStore]       = 0;
                                                plmn4gFullTable[k].rsrq[bandIdx][bwIdxStore]       = 0;
                                                plmn4gFullTable[k].rssi[bandIdx][bwIdxStore]       = 0;
                                                plmn4gFullTable[k].sinr[bandIdx][bwIdxStore]       = 0;
                                                plmn4gFullTable[k].sinrAvg[bandIdx][bwIdxStore]    = 0;
                                                plmn4gFullTable[k].sinrSampleCount[bandIdx][bwIdxStore] = 0;
                                                plmn4gFullTable[k].cntMiBDetected[bandIdx][bwIdxStore]  = 0;
                                                plmn4gFullTable[k].cntDciDetected[bandIdx][bwIdxStore]  = 0;
                                                plmn4gFullTable[k].cntSib1Detected[bandIdx][bwIdxStore] = 0;
                                                plmn4gFullTable[k].freqCenter[bandIdx][bwIdxStore] = 0;
                                                plmn4gFullTable[k].plmn[bandIdx][bwIdxStore]       = 0;
                                                plmn4gFullTable[k].eNbId[bandIdx][bwIdxStore]      = 0;
                                                plmn4gFullTable[k].missCount[bandIdx][bwIdxStore] = 0;


                                            }
                                        }
                                    }
                                }

                            }else
                            {
                                continue; //ignore invalid cell
                            }

                            //=================End Store Cell Info into Table======================//
                        
                        }

                        if(cellTable.sss.ncellid != 0)
                        {
                            //wait cfi done
                            if(PLMN_LOG_DEBGUG > 1 )
                            {
                                printf("decode dci, sib for cellid %d\n",cellTable.sss.ncellid);
                                log_print_to_file("decode dci, sib for cellid %d\n",cellTable.sss.ncellid);
                            }
                            donests = getPlmn4gDoneStatus(pdev);
                            for (i = 0; i < PLMN_NUMBER_WATIING_STATUS; ++i)
                            {
                                donests = getPlmn4gDoneStatus(pdev);
                                if(donests & 1<<4)
                                {
                                break;
                                }
                                usleep(100); // sleep 0.1ms
                            }
                            *datasts = getPlmn4gCfiStatus(pdev);
                            memcpy((void *) cfi,(void *) datasts,sizeof(lcfi_t));
                            if(PLMN_LOG_DEBGUG > 1)
                            {
                                printf("CFI done, cfi: %d\n",cfi->cfi);
                                log_print_to_file("CFI done, cfi: %d\n",cfi->cfi);
                            }

                            //wait dci done
                            donests = getPlmn4gDoneStatus(pdev);
                            for (i = 0; i < PLMN_NUMBER_WATIING_STATUS; ++i)
                            {
                                donests = getPlmn4gDoneStatus(pdev);
                                if(donests & 1<<5)
                                {
                                    break;
                                }
                                usleep(100); // sleep 0.1ms
                            }
                            *datasts = getPlmn4gDciStatus(pdev);
                            memcpy((void *) dci,(void *) datasts,sizeof(ldlcch_t));
                            if(PLMN_LOG_DEBGUG > 1)
                            {
                                printf("dci done, dci: %d\n",dci->detected);
                                log_print_to_file("dci done, dci: %d\n",dci->detected);
                            }

                            if(dci->detected)
                            {
                                //DCI Parser 
                                dci4G_Parser(dci->dci, cellTable.bch.mib >> 21 &((1<<3)-1), sss->duplexmode, &dci_fmt, &fmt1A_flag, &allocationType, &NGap, &RIV, &mcs, &harqProc, &nDI, &RV, &tpcPUCCH);
                                
                                int k = 0; 
                                for( k = 0; k < MAX_CELL; k++)
                                {
                                    if(plmn4gFullTable[k].pci[bandIdx][bwIdxStore] == cellTable.sss.ncellid)
                                    {
                                        plmn4gFullTable[k].cntDciDetected[bandIdx][bwIdxStore] += 1;
                                        break;
                                    }
                                }

                                if(PLMN_LOG_DEBGUG > 1)
                                {
                                    printf("========> DCI IS DETECTED <===========\n");
                                    log_print_to_file("========> DCI IS DETECTED <===========\n");
                                    printf("DCI INFO: \n");
                                    log_print_to_file("DCI INFO: \n");

                                    if(dci_fmt)
                                    {
                                        printf("[DCI format type   ] = 1C\n");
                                        log_print_to_file("[DCI format type   ] = 1C\n");
                                        if(allocationType)
                                        {
                                            printf("[Allocation type   ] = Distributed\n");
                                            log_print_to_file("[Allocation type   ] = Distributed\n");
                                        }
                                        else
                                        {
                                            printf("[Allocation type   ] = Localized\n");
                                            printf("[RIV		   ] = %d\n",RIV);
                                            printf("[mcs		   ] = %d\n",mcs);
                                            printf("[NGap		   ] = %d\n",NGap);

                                            log_print_to_file("[Allocation type   ] = Localized\n");
                                            log_print_to_file("[RIV		   ] = %d\n",RIV);
                                            log_print_to_file("[mcs		   ] = %d\n",mcs);
                                            log_print_to_file("[NGap		   ] = %d\n",NGap);
                                        }
                                    }
                                    else
                                    {
                                        if(fmt1A_flag)
                                        {
                                            printf("[DCI format type   ] = 1A\n");
                                            log_print_to_file("[DCI format type   ] = 1A\n");
                                        
                                        }
                                        else
                                        {
                                            printf("[DCI format type   ] = 0\n");
                                            log_print_to_file("[DCI format type   ] = 0\n");
                                        }

                                        if(allocationType)
                                        {
                                            printf("[Allocation type   ] = Distributed\n");
                                            log_print_to_file("[Allocation type   ] = Distributed\n");
                                        }
                                        else
                                        {
                                            printf("[Allocation type   ] = Localized\n");
                                            printf("[RIV               ] = %d\n",RIV);
                                            printf("[mcs               ] = %d\n",mcs);
                                            printf("[harq Process Num  ] = %d\n",harqProc);
                                            printf("[nDI               ] = %d\n",nDI);
                                            printf("[RV                ] = %d\n",RV);
                                            printf("[tpcPUCCH          ] = %d\n",tpcPUCCH);

                                            log_print_to_file("[Allocation type   ] = Localized\n");
                                            log_print_to_file("[RIV               ] = %d\n",RIV);
                                            log_print_to_file("[mcs               ] = %d\n",mcs);
                                            log_print_to_file("[harq Process Num  ] = %d\n",harqProc);
                                            log_print_to_file("[nDI               ] = %d\n",nDI);
                                            log_print_to_file("[RV                ] = %d\n",RV);
                                            log_print_to_file("[tpcPUCCH          ] = %d\n",tpcPUCCH);
                                        }
                                    }
                                }


                                //==============Process PDSCH SIB1=============//
                                //wait sch done
                                donests = getPlmn4gDoneStatus(pdev);
                                for (i = 0; i < PLMN_NUMBER_WATIING_STATUS; ++i)
                                {
                                    donests = getPlmn4gDoneStatus(pdev);
                                    if(donests & 1<<6)
                                    {
                                    break;
                                    }
                                    usleep(100); // sleep 0.1ms
                                }

                                *datapdsch1 = getPlmn4gSch1Status(pdev);
                                memcpy((void *) sch1, (void *) datapdsch1, sizeof(ldlsch1_t));

                                *datapdsch2 = getPlmn4gSch2Status(pdev);
                                memcpy((void *) sch2, (void *) datapdsch2, sizeof(ldlsch2_t));

                                // read sib1
                                if(sch2->crc_err == 0)
                                {
                                    if(PLMN_LOG_DEBGUG > 1)
                                    {
                                        printf("SIB1 IS DETECTED!\n");
                                        printf("PDSCH CONFIGURATION: \n");
                                        printf("[Number of VRBs   ] = %d\n", sch1->nRB);
                                        printf("[Start VRB        ] = %d\n", sch1->startRB);
                                        printf("[TB size          ] = %d\n", sch2->tbs);
                                        printf("[Modulation       ] = QPSK\n");
                                        printf("[RV               ] = %d\n", sch1->rv);
                                        log_print_to_file("========> SIB1 IS DETECTED <===========\n");
                                        log_print_to_file("[Number of VRBs   ] = %d\n", sch1->nRB);
                                        log_print_to_file("[Start VRB        ] = %d\n", sch1->startRB);
                                        log_print_to_file("[TB size          ] = %d\n", sch2->tbs);
                                    }
                                    sib1 = malloc(sch2->tbs/8);
                                    if(PLMN_LOG_DEBGUG > 1)
                                    {
                                        printf("SIB1 DATA: \n");
                                        log_print_to_file("SIB1 DATA: \n");
                                    }
                                    for(i=0;i<sch2->tbs/8;i++)
                                    {
                                        ioaddr = pdev->plmn_reg_base + PLMN_4G_CTRL;
                                        // set ctrl sib1 = 1
                                        iodata = (0 << PLMN_4G_CTRL_SIB1);  // iodata = 0
                                        FPGA_outl(ioaddr,iodata);
                                        usleep(100); // sleep 0.1ms
                                        iodata = (1 << PLMN_4G_CTRL_SIB1);  // iodata = 1
                                        FPGA_outl(ioaddr,iodata);
                                        usleep(100); // sleep 0.1ms
                                        iodata = (0 << PLMN_4G_CTRL_SIB1);  // iodata = 0
                                        FPGA_outl(ioaddr,iodata);
                                        usleep(100); // sleep 0.1ms
                                        sib1[i] = (char) getPlmn4gSib1Data(pdev);
                                        if(PLMN_LOG_DEBGUG > 1)
                                        {
                                            printf("%x ", sib1[i]);
                                        }

                                        if(PLMN_LOG_DEBGUG > 1)
                                        {
                                            log_print_to_file("%x ", sib1[i]);
                                        }

                                        // set ctrl sib1 = 0
                                        usleep(100); // sleep 0.1ms
                                    }
                                    if(PLMN_LOG_DEBGUG > 1)
                                    {
                                        printf("\n");
                                    }
                                    if(PLMN_LOG_DEBGUG > 1)
                                    {
                                        log_print_to_file("\n");
                                    }

                                    sib1Reverse = malloc(sch2->tbs/8);
                                    reverse_payload_bits((const unsigned char*)sib1, (unsigned char*)sib1Reverse, sch2->tbs/8);

                                    if(PLMN_LOG_DEBGUG > 0)
                                    {
                                        printf("SIB1 Reverse DATA: \n");
                                        for ( i = 0; i < sch2->tbs/8; ++i) {
                                            printf("%02x", sib1Reverse[i]);
                                        }
										printf("\n");

                                        log_print_to_file("SIB1 Reverse DATA: \n");
                                        for ( i = 0; i < sch2->tbs/8; ++i) {
                                            log_print_to_file("%02x", sib1Reverse[i]);
                                        }
										log_print_to_file("\n");
                                    }

                                    // SIB1_Info resultsSib1;
                                    // decode_sib1_validated(sib1Reverse, sch2->tbs/8, &resultsSib1);
                                    //============Parse SIB1==================//
                                    {
                                        
                                        int bit_offset = 0, i;
                                        int payload_len = sch2->tbs/8;
                                        get_bits(sib1Reverse, payload_len, &bit_offset, 5); // Skip flags
                                        int num_plmn = get_bits(sib1Reverse, payload_len, &bit_offset, 4) + 1;

                                        if(PLMN_LOG_DEBGUG > 1)
                                        {
                                            printf("\n num_plmn: %d\n", num_plmn);
                                        }

                                        char mcc[4] = {0};
                                        char mnc[4] = {0};
                                        for ( i = 0; i < num_plmn; ++i) {
                                            int mcc_present = get_bits(sib1Reverse, payload_len, &bit_offset, 1);
                                            if (mcc_present) {
                                                uint64_t mcc_raw = get_bits(sib1Reverse, payload_len, &bit_offset, 12);
                                                if(PLMN_LOG_DEBGUG > 1)
                                                {
                                                    printf("MCC: %d%d%d\n", (int)(mcc_raw>>8)&0xF, (int)(mcc_raw>>4)&0xF, (int)(mcc_raw)&0xF);
                                                    log_print_to_file("MCC: %d%d%d\n", (int)(mcc_raw>>8)&0xF, (int)(mcc_raw>>4)&0xF, (int)(mcc_raw)&0xF);
                                                }
                                                if (i == 0) snprintf(mcc, sizeof(mcc), "%d%d%d", (int)(mcc_raw>>8)&0xF, (int)(mcc_raw>>4)&0xF, (int)(mcc_raw)&0xF);
                                                
                                                if (i == 0) snprintf(resultsSib1.mcc, sizeof(resultsSib1.mcc), "%d%d%d", (int)(mcc_raw>>8)&0xF, (int)(mcc_raw>>4)&0xF, (int)(mcc_raw)&0xF);
                                                if (i == 1) snprintf(resultsSib1.mcc_2, sizeof(resultsSib1.mcc_2), "%d%d%d", (int)(mcc_raw>>8)&0xF, (int)(mcc_raw>>4)&0xF, (int)(mcc_raw)&0xF);
			                                    if (i == 2) snprintf(resultsSib1.mcc_3, sizeof(resultsSib1.mcc_3), "%d%d%d", (int)(mcc_raw>>8)&0xF, (int)(mcc_raw>>4)&0xF, (int)(mcc_raw)&0xF);

                                            } else {
                                                if (i == 0) snprintf(mcc, sizeof(mcc), "N/A");
                                            }
                                            int mnc_len_flag = get_bits(sib1Reverse, payload_len, &bit_offset, 1);
                                            int mnc_digits = mnc_len_flag == 0 ? 2 : 3;
                                            uint64_t mnc_raw = get_bits(sib1Reverse, payload_len, &bit_offset, mnc_digits * 4);

                                            if(PLMN_LOG_DEBGUG > 1)
                                            {
                                            //	printf("\n mnc_digits: %d[%d]\n", mnc_digits,mnc_len_flag);
                                            }

                                            if (i == 0) {
                                                if (mnc_digits == 2) snprintf(mnc, sizeof(mnc), "%02d", (int)(((mnc_raw>>4)&0xF)*10 + (mnc_raw&0xF)));
                                                else snprintf(mnc, sizeof(mnc), "%d%d%d", (int)(mnc_raw>>8)&0xF, (int)(mnc_raw>>4)&0xF, (int)(mnc_raw)&0xF);
                                            }

                                            if (i == 0) {
                                                if (mnc_digits == 2) snprintf(resultsSib1.mnc, sizeof(resultsSib1.mnc), "%02d", (int)(((mnc_raw>>4)&0xF)*10 + (mnc_raw&0xF)));
                                                else snprintf(resultsSib1.mnc, sizeof(resultsSib1.mnc), "%d%d%d", (int)(mnc_raw>>8)&0xF, (int)(mnc_raw>>4)&0xF, (int)(mnc_raw)&0xF);
                                            }

                                            if (i == 1) {
                                                if (mnc_digits == 2) snprintf(resultsSib1.mnc_2, sizeof(resultsSib1.mnc_2), "%02d", (int)(((mnc_raw>>4)&0xF)*10 + (mnc_raw&0xF)));
                                                else snprintf(resultsSib1.mnc_2, sizeof(resultsSib1.mnc_2), "%d%d%d", (int)(mnc_raw>>8)&0xF, (int)(mnc_raw>>4)&0xF, (int)(mnc_raw)&0xF);
                                            }
                                            if (i == 2) {
                                                if (mnc_digits == 2) snprintf(resultsSib1.mnc_3, sizeof(resultsSib1.mnc_3), "%02d", (int)(((mnc_raw>>4)&0xF)*10 + (mnc_raw&0xF)));
                                                else snprintf(resultsSib1.mnc_3, sizeof(resultsSib1.mnc_3), "%d%d%d", (int)(mnc_raw>>8)&0xF, (int)(mnc_raw>>4)&0xF, (int)(mnc_raw)&0xF);
                                            }

                                            
                                            if(PLMN_LOG_DEBGUG > 1)
                                            {
                                                printf("MNC: %02d\n", (int)(((mnc_raw>>4)&0xF)*10 + (mnc_raw&0xF)));
                                                log_print_to_file("MNC: %02d\n", (int)(((mnc_raw>>4)&0xF)*10 + (mnc_raw&0xF)));
                                            }
                                            get_bits(sib1Reverse, payload_len, &bit_offset, 1); // Skip reservedForOperatorUse
                                        //  break;
                                        }

                                        // --- The structure is now simple and confirmed ---
                                        // trackingAreaCode (16 bits) comes right after.
                                        int tracking_area_code = (uint32_t)get_bits(sib1Reverse, payload_len, &bit_offset, 16);
                                        
                                        // cellIdentity (28 bits) comes right after that.
                                        int cell_identity = (uint32_t)get_bits(sib1Reverse, payload_len, &bit_offset, 28);
                                        // cellIdentity (20 bits)
                                        cell_identity = cell_identity/256; // The last 8 bits are padding, so we shift right by 8 bits.

                                        if(PLMN_LOG_DEBGUG > 1)
                                        {
                                            printf("NEID (Cell Identity): %u\n", cell_identity);
                                            log_print_to_file("NEID (Cell Identity): %u\n",cell_identity);
                                        }

                                        char plmn[10] = {0};
                                        snprintf(plmn, sizeof(plmn), "%s%s", mcc, mnc); 
                                        int k = 0; 
                                        for( k = 0; k < MAX_CELL; k++)
                                        {
                                            if(plmn4gFullTable[k].pci[bandIdx][bwIdxStore] == cellTable.sss.ncellid)
                                            {
                                                unsigned int plmn_value = (uint32_t)strtoul(plmn,NULL,10);
                                                if(PLMN_LOG_DEBGUG > 1)
                                                {
                                                    printf("plmn4gFullTable %d_%d_%d before update: %u, now %u\n",k,bandIdx,bwIdxStore,plmn4gFullTable[k].plmn[bandIdx][bwIdxStore],plmn_value);
                                                    log_print_to_file("plmn4gFullTable %d_%d_%d before update: %u, now %u\n",k,bandIdx,bwIdxStore,plmn4gFullTable[k].plmn[bandIdx][bwIdxStore],plmn_value);
                                                }
                                                if(cell_identity != 0 && plmn_value > 1)
                                                {
                                                    plmn4gFullTable[k].plmn[bandIdx][bwIdxStore] = plmn_value;
                                                    plmn4gFullTable[k].eNbId[bandIdx][bwIdxStore] = cell_identity;
                                                    plmn4gFullTable[k].cntSib1Detected[bandIdx][bwIdxStore] += 1;
                                                    break;
                                                }
                                            }
                                        }
                                        
                                        // decode_sib1_validated(sib1Reverse, sch2->tbs/8, &resultsSib1);
                                        strcpy(resultsSib1.plmn, resultsSib1.mcc);
                                        strcat(resultsSib1.plmn, resultsSib1.mnc);

                                        strcpy(resultsSib1.subplmn_1, resultsSib1.mcc);
                                        strcat(resultsSib1.subplmn_1, resultsSib1.mnc);

                                        strcpy(resultsSib1.subplmn_2, resultsSib1.mcc_2);
                                        strcat(resultsSib1.subplmn_2, resultsSib1.mnc_2);

                                        strcpy(resultsSib1.subplmn_3, resultsSib1.mcc_3);
                                        strcat(resultsSib1.subplmn_3, resultsSib1.mnc_3);

                                        if(PLMN_LOG_DEBGUG > 0)
                                        {
                                            printf("\n--- FINAL VALIDATED DECODE RESULTS ---\n");
                                            printf("MCC: %s\n", mcc);
                                            printf("MNC: %s\n", mnc);
                                            printf("PLMN: %s\n",plmn);
                                            printf("Tracking Area Code: %u\n", tracking_area_code);
                                            printf("Cell Identity: %u (Hex: %#x)\n", cell_identity, cell_identity);
                                            printf("\n");

                                            log_print_to_file("\n--- FINAL VALIDATED DECODE RESULTS ---\n");
                                            log_print_to_file("MCC: %s\n", mcc);
                                            log_print_to_file("MNC: %s\n", mnc);
                                            log_print_to_file("PLMN: %s\n",plmn);
                                            log_print_to_file("NEID: %u (Hex: %#x)\n", cell_identity, cell_identity);
                                            
                                        }
                                    }

                                    
                                    //============End Parse SIB1==================//
                                }
                                else
                                {
                                    if(PLMN_LOG_DEBGUG > 0)
                                    {
                                        printf("SIB1 IS NOT DETECTED!\n");
                                        log_print_to_file("========> SIB1 IS NOT DETECTED <===========\n");
                                    }
                                }

                                if(PLMN_LOG_DEBGUG > 1)
                                {
                                    log_print_to_file("====================> END PLMN 4G SIB1<====================\n");
                                }

                            }
                        }
                    }
                }
            }
            else
            {
                int k ;
                struct plmn_struct *pdev;
                pdev = getPlmnDev();
                int bandIdx = 0;
                bandIdx = pdev->band_sel;
                for (k = 0; k < MAX_CELL; k++)
                {
                    int bw = freqCenteToBandwidth(plmnCenterFrequency);
                    int bwIdxStore = bandwidthToIndex(bw);
                    if (plmn4gFullTable[k].pci[bandIdx][bwIdxStore] != 0)
                    {
                        // increase missCount if can not detect cell
                        //if (plmn4gFullTable[k].pci[bandIdx][bwIdxStore] != cellTable.sss.ncellid)
                        {
                            plmn4gFullTable[k].missCount[bandIdx][bwIdxStore]++;

                            // reset cell when reach max fail count
                            if (plmn4gFullTable[k].missCount[bandIdx][bwIdxStore] >= MAX_COUNT_FAIL)
                            {
                                plmn4gFullTable[k].pci[bandIdx][bwIdxStore]        = 0;
                                plmn4gFullTable[k].rsrp[bandIdx][bwIdxStore]       = 0;
                                plmn4gFullTable[k].rsrq[bandIdx][bwIdxStore]       = 0;
                                plmn4gFullTable[k].rssi[bandIdx][bwIdxStore]       = 0;
                                plmn4gFullTable[k].sinr[bandIdx][bwIdxStore]       = 0;
                                plmn4gFullTable[k].sinrAvg[bandIdx][bwIdxStore]    = 0;
                                plmn4gFullTable[k].sinrSampleCount[bandIdx][bwIdxStore] = 0;
                                plmn4gFullTable[k].cntMiBDetected[bandIdx][bwIdxStore]  = 0;
                                plmn4gFullTable[k].cntDciDetected[bandIdx][bwIdxStore]  = 0;
                                plmn4gFullTable[k].cntSib1Detected[bandIdx][bwIdxStore] = 0;
                                plmn4gFullTable[k].freqCenter[bandIdx][bwIdxStore] = 0;
                                plmn4gFullTable[k].plmn[bandIdx][bwIdxStore]       = 0;
                                plmn4gFullTable[k].eNbId[bandIdx][bwIdxStore]      = 0;
                                plmn4gFullTable[k].missCount[bandIdx][bwIdxStore] = 0;


                            }
                        }
                    }
                }
            }

        }
    }else
    {
        int k ;
        struct plmn_struct *pdev;
        pdev = getPlmnDev();
        int bandIdx = 0;
        bandIdx = pdev->band_sel;
        for (k = 0; k < MAX_CELL; k++)
        {
            int bw = freqCenteToBandwidth(plmnCenterFrequency);
            int bwIdxStore = bandwidthToIndex(bw);
            if (plmn4gFullTable[k].pci[bandIdx][bwIdxStore] != 0)
            {
                // increase missCount if can not detect cell
                //if (plmn4gFullTable[k].pci[bandIdx][bwIdxStore] != cellTable.sss.ncellid)
                {
                    plmn4gFullTable[k].missCount[bandIdx][bwIdxStore]++;

                    // reset cell when reach max fail count
                    if (plmn4gFullTable[k].missCount[bandIdx][bwIdxStore] >= MAX_COUNT_FAIL)
                    {
                        plmn4gFullTable[k].pci[bandIdx][bwIdxStore]        = 0;
                        plmn4gFullTable[k].rsrp[bandIdx][bwIdxStore]       = 0;
                        plmn4gFullTable[k].rsrq[bandIdx][bwIdxStore]       = 0;
                        plmn4gFullTable[k].rssi[bandIdx][bwIdxStore]       = 0;
                        plmn4gFullTable[k].sinr[bandIdx][bwIdxStore]       = 0;
                        plmn4gFullTable[k].sinrAvg[bandIdx][bwIdxStore]    = 0;
                        plmn4gFullTable[k].sinrSampleCount[bandIdx][bwIdxStore] = 0;
                        plmn4gFullTable[k].cntMiBDetected[bandIdx][bwIdxStore]  = 0;
                        plmn4gFullTable[k].cntDciDetected[bandIdx][bwIdxStore]  = 0;
                        plmn4gFullTable[k].cntSib1Detected[bandIdx][bwIdxStore] = 0;
                        plmn4gFullTable[k].freqCenter[bandIdx][bwIdxStore] = 0;
                        plmn4gFullTable[k].plmn[bandIdx][bwIdxStore]       = 0;
                        plmn4gFullTable[k].eNbId[bandIdx][bwIdxStore]      = 0;
                        plmn4gFullTable[k].missCount[bandIdx][bwIdxStore] = 0;


                    }
                }
            }
        }
    }
    
    //free memory
    free(datasts);
    free(datapdsch1);
    free(datapdsch2);
    free(pss);
    free(sss);
    free(bch);
    free(pwr);
    free(cfi);
    free(dci);
    free(sch);
}


void dci4G_Parser(
    uint32_t dci,
    uint8_t bw_idx,
    uint8_t duplexmode,
    uint16_t *dci_fmt,
    uint16_t* fmt1A_flag,
    uint16_t* allocationType,
    uint16_t *NGap,
    uint16_t* RIV,
    uint16_t* mcs,
    uint16_t* harqProc,
    uint16_t* nDI,
    uint16_t* RV,
    uint16_t* tpcPUCCH)
{
    // dci parser
	*dci_fmt = (dci >> 0) & ((1<<1) - 1);
    if(*dci_fmt)
    {
        switch(bw_idx)
        {
            case 0:
            {
                *fmt1A_flag     =   0;
                *allocationType =   1;
                *RIV            =   (dci >> 28) & ((1<<3) - 1);
                *mcs            =   (dci >> 23) & ((1<<5) - 1);
                *NGap			=   0;
                *harqProc       =   0;
                *nDI            =   0;
                *RV             =   0;
                *tpcPUCCH       =   0;
                break;
            }
            case 1:
            {
                *fmt1A_flag     =   0;
                *allocationType =   1;
                *RIV            =   (dci >> 26) & ((1<<5) - 1);
                *mcs            =   (dci >> 21) & ((1<<5) - 1);
                *NGap		    =   0;
                *harqProc       =   0;
                *nDI            =   0;
                *RV             =   0;
                *tpcPUCCH       =   0;
                break;
            }
            case 2:
            {
                *fmt1A_flag     =   0;
                *allocationType =   1;
                *RIV            =   (dci >> 24) & ((1<<7) - 1);
                *mcs            =   (dci >> 19) & ((1<<5) - 1);
                *NGap			=   0;
                *harqProc       =   0;
                *nDI            =   0;
                *RV             =   0;
                *tpcPUCCH       =   0;
                break;
            }
            case 3:
            {
                *fmt1A_flag     =   0;
                *allocationType =   1;
                *RIV            =   (dci >> 23) & ((1<<7) - 1);
                *mcs            =   (dci >> 17) & ((1<<5) - 1);
                *NGap			=   (dci >> 30) & ((1<<1) - 1);
                *harqProc       =   0;
                *nDI            =   0;
                *RV             =   0;
                *tpcPUCCH       =   0;
                break;
            }

            case 4:
            {
                *fmt1A_flag     =   0;
                *allocationType =   1;
                *RIV            =   (dci >> 22) & ((1<<8) - 1);
                *mcs            =   (dci >> 16) & ((1<<5) - 1);
                *NGap			=   (dci >> 30) & ((1<<1) - 1);
                *harqProc       =   0;
                *nDI            =   0;
                *RV             =   0;
                *tpcPUCCH       =   0;
                break;
            }
            case 5:
            {
                *fmt1A_flag     =   0;
                *allocationType =   1;
                *RIV            =   (dci >> 21) & ((1<<9) - 1);
                *mcs            =   (dci >> 16) & ((1<<5) - 1);
                *NGap			=   (dci >> 30) & ((1<<1) - 1);
                *harqProc       =   0;
                *nDI            =   0;
                *RV             =   0;
                *tpcPUCCH       =   0;
                break;
            }
        }
    }
    else 
    {
        switch(bw_idx)
        {
            case 0:
            {
                *fmt1A_flag     =   (dci >> 30) & ((1<<1) - 1);
                *allocationType =   (dci >> 29) & ((1<<1) - 1);
                *RIV            =   (dci >> 24) & ((1<<5) - 1);
                *mcs            =   (dci >> 19) & ((1<<5) - 1);
                *harqProc       =   (dci >> (16-duplexmode)) & ((1<<4) - 1);
                *nDI            =   (dci >> (15-duplexmode)) & ((1<<1) - 1);
                *RV             =   (dci >> (13-duplexmode)) & ((1<<2) - 1);
                *tpcPUCCH       =   (dci >> (11-duplexmode)) & ((1<<2) - 1);
                break;
            }
            case 1:
            {
                *fmt1A_flag     =   (dci >> 30) & ((1<<1) - 1);
                *allocationType =   (dci >> 29) & ((1<<1) - 1);
                *RIV            =   (dci >> 22) & ((1<<7) - 1);
                *mcs            =   (dci >> 17) & ((1<<5) - 1);
                *harqProc       =   (dci >> (14-duplexmode)) & ((1<<4) - 1);
                *nDI            =   (dci >> (13-duplexmode)) & ((1<<1) - 1);
                *RV             =   (dci >> (11-duplexmode)) & ((1<<2) - 1);
                *tpcPUCCH       =   (dci >> (9-duplexmode)) & ((1<<2) - 1);
                break;
            }
            case 2:
            {
                *fmt1A_flag     =   (dci >> 30) & ((1<<1) - 1);
                *allocationType =   (dci >> 29) & ((1<<1) - 1);
                *RIV            =   (dci >> 20) & ((1<<9) - 1);
                *mcs            =   (dci >> 15) & ((1<<5) - 1);
                *harqProc       =   (dci >> (12-duplexmode)) & ((1<<4) - 1);
                *nDI            =   (dci >> (11-duplexmode)) & ((1<<1) - 1);
                *RV             =   (dci >> (9-duplexmode)) & ((1<<2) - 1);
                *tpcPUCCH       =   (dci >> (7-duplexmode)) & ((1<<2) - 1);
                break;
            }
            case 3:
            {
                *fmt1A_flag     =   (dci >> 30) & ((1<<1) - 1);
                *allocationType =   (dci >> 29) & ((1<<1) - 1);
                *RIV            =   (dci >> 18) & ((1<<11) - 1);
                *mcs            =   (dci >> 13) & ((1<<5) - 1);
                *harqProc       =   (dci >> (10-duplexmode)) & ((1<<4) - 1);
                *nDI            =   (dci >> (9-duplexmode)) & ((1<<1) - 1);
                *RV             =   (dci >> (7-duplexmode)) & ((1<<2) - 1);
                *tpcPUCCH       =   (dci >> (5-duplexmode)) & ((1<<2) - 1);
                break;
            }

            case 4:
            {
                *fmt1A_flag     =   (dci >> 30) & ((1<<1) - 1);
                *allocationType =   (dci >> 29) & ((1<<1) - 1);
                *RIV            =   (dci >> 17) & ((1<<12) - 1);
                *mcs            =   (dci >> 12) & ((1<<5) - 1);
                *harqProc       =   (dci >> (9-duplexmode)) & ((1<<4) - 1);
                *nDI            =   (dci >> (8-duplexmode)) & ((1<<1) - 1);
                *RV             =   (dci >> (6-duplexmode)) & ((1<<2) - 1);
                *tpcPUCCH       =   (dci >> (4-duplexmode)) & ((1<<2) - 1);
                break;
            }
            case 5:
            {
                *fmt1A_flag     =   (dci >> 30) & ((1<<1) - 1);
                *allocationType =   (dci >> 29) & ((1<<1) - 1);
                *RIV            =   (dci >> 16) & ((1<<13) - 1);
                *mcs            =   (dci >> 11) & ((1<<5) - 1);
                *harqProc       =   (dci >> (8-duplexmode)) & ((1<<4) - 1);
                *nDI            =   (dci >> (7-duplexmode)) & ((1<<1) - 1);
                *RV             =   (dci >> (5-duplexmode)) & ((1<<2) - 1);
                *tpcPUCCH       =   (dci >> (3-duplexmode)) & ((1<<2) - 1);
                break;
            }
        }
    }
}

/*----------------------------------------------------------------------
 *	5G Cell Search Functions
 *---------------------------------------------------------------------*/
int setPlmn5gSSBPeriod(struct plmn_struct *pdev, int SP)
{          
    double target;
    unsigned int ioaddr, iodata;
    unsigned int period;

    period = SP * 3840;
    ioaddr = pdev->plmn_reg_base + PLMN_5G_SSB_PERIOD;
    FPGA_outw(ioaddr, period);

}

int getPlmn5gPssStatus(struct plmn_struct *pdev)
{          
    double target;
    unsigned int ioaddr, iodata;
           
    ioaddr = pdev->plmn_reg_base + PLMN_5G_PSS_STATUS;
    iodata = FPGA_inl(ioaddr);

    return (iodata);
}
int getPlmn5gSssStatus(struct plmn_struct *pdev)
{          
    double target;
    unsigned int ioaddr, iodata;
           
    ioaddr = pdev->plmn_reg_base + PLMN_5G_SSS_STATUS;
    iodata = FPGA_inl(ioaddr);

    return (iodata);
}
int getPlmn5gMibStatus(struct plmn_struct *pdev)
{          
    double target;
    unsigned int ioaddr, iodata;
           
    ioaddr = pdev->plmn_reg_base + PLMN_5G_MIB_STATUS;
    iodata = FPGA_inl(ioaddr);

    return (iodata);
}

int getPlmn5gCoresetStatus(struct plmn_struct *pdev)
{          
    double target;
    unsigned int ioaddr, iodata;
           
    ioaddr = pdev->plmn_reg_base + PLMN_5G_CORSET_STATUS;
    iodata = FPGA_inl(ioaddr);

    return (iodata);
}
int getPlmn5gDciStatus(struct plmn_struct *pdev)
{          
    double target;
    unsigned int ioaddr, iodata;
           
    ioaddr = pdev->plmn_reg_base + PLMN_5G_DCI_STATUS;
    iodata = FPGA_inl(ioaddr);

    return (iodata);
}
int getPlmn5gSssPwr(struct plmn_struct *pdev)
{          
    double target;
    unsigned int ioaddr, iodata;
           
    ioaddr = pdev->plmn_reg_base + PLMN_5G_SSS_PWR;
    iodata = FPGA_inl(ioaddr);

    return (iodata);
}
int getPlmn5gNiPwr(struct plmn_struct *pdev)
{          
    double target;
    unsigned int ioaddr, iodata;
           
    ioaddr = pdev->plmn_reg_base + PLMN_5G_NI_PWR;
    iodata = FPGA_inl(ioaddr);

    return (iodata);
}
int getPlmn5gRssi(struct plmn_struct *pdev)
{          
    double target;
    unsigned int ioaddr, iodata;
           
    ioaddr = pdev->plmn_reg_base + PLMN_5G_RSSI;
    iodata = FPGA_inl(ioaddr);

    return (iodata);
}

long long int getPlmn5gSchStatus(struct plmn_struct *pdev)
{          
    double target;
    unsigned int ioaddr, iodata1,iodata2;
           
    ioaddr = pdev->plmn_reg_base + PLMN_5G_SCH_STATUS;
    iodata1 = FPGA_inl(ioaddr);
    iodata2 = FPGA_inl(ioaddr+4);

    return ((long long int)(iodata2) << 32 | iodata1);
}

int nshow_cell_info(ncellinfo_t *cellPtr,int ncell, int plmnCenterFrequency, int bandwidth)
{
    float sss_pwr;
	float rssi;
    float sss_ni;
    float ss_rsrq;
    float ss_sinr;

    unsigned int cellbarred;
	unsigned int sib1Config;
	unsigned int scsCommon;
	unsigned int typeAPos;
	unsigned int issb;
	unsigned int kssb;
	unsigned int sfn;

    int i;

    printf("\n:-------------------------------:\n");
    for(i = 0 ; i < ncell ; i++){
    
        printf("==> NR CELL INFO:\n");
        printf("[CELLID      ] = %d\n",cellPtr[i].sss.ncellid);

        cellbarred = cellPtr[i].bch.cellbarred;
        sib1Config = cellPtr[i].bch.sib1Config;
        scsCommon = cellPtr[i].bch.scsCommon;
        typeAPos = cellPtr[i].bch.typeAPos;
        issb = cellPtr[i].bch.issb;
        kssb = cellPtr[i].bch.kssb;
        sfn = cellPtr[i].bch.sfn;

        // printf("==> MIB INFO: \n");
        // printf("[System Frame Number ] = %d\n",sfn);
        // printf("[kssb                ] = %d\n",kssb);
        // printf("[Type A Position     ] = %d\n",typeAPos);
        // printf("[scsCommon           ] = %d\n",scsCommon);
        // printf("[sib1Config          ] = %d\n",sib1Config);
        // printf("[issb                ] = %d\n",issb);
        // printf("[cellBarred          ] = %d\n",cellbarred);    

        /* Duong Question */
        /* 419430 = 2^22 su dung de convert sss_pwr tu fpga sang floating point */            //==> yes
        /* 43.63 la gi? tai sao lai dung con so nay, anh Bang giai thich cho em voi */        // ==> do lech cong suat qua board 9009, tren board nay do lech nay se khac
        /*    - do lech cong suat qua board 9009 duoc tinh toan nhu the nao anh nhi, anh Bang giai thich cho em voi ạ*/
    
        /* 24 la gi? tai sao lai dung con so nay, anh Bang giai thich cho em voi */           // ==> scale tin hieu sau FFT (256)
        /*    - chỗ scale tín hiệu sau FFT(256), em tìm hiểu trên mạng thì có chỗ nói về Parseval's Theorem là
                tổng công suất miền tần số tăng (N = number of FFT) lần so với miền thời gian, 
                nên em đang hiểu chỗ -10log(nFFT) là để convert công suất từ miền tần số sang miền thời gian
                anh Bằng ơi em hiểu chỗ này như vậy có đúng không ạ?  */ //==> dung

    

        sss_pwr = 10*log10((float)cellPtr[i].pwr.sss_pwr/4194304) - 43.63 - 24;
        rssi = 10*log10((float)cellPtr[i].pwr.rssi/65536) - 43.63 - 24;
        sss_ni 	= 10*log10((float)cellPtr[i].pwr.ni_pwr/4194304) - 43.63 - 24;

        ss_rsrq = sss_pwr - rssi + 10*log10(20);
        ss_sinr = sss_pwr - sss_ni;

        // printf("==> POWER INFO: \n");
        printf("[RSRP      ] = %.2f\n",sss_pwr);
        // printf("[RSSI      ] = %.2f\n",rssi);
        printf("[RSRQ      ] = %.2f\n",ss_rsrq);
        printf("[SINR      ] = %.2f\n",ss_sinr);
       // printf(":-------------------------------:\n");

        if(gIdx3CellDectedted < 3 && ss_rsrq > -130)
        {
            finalCellInfo.pci[gIdx3CellDectedted] = cellPtr[i].sss.ncellid;
            finalCellInfo.rb[i] = bandwidth; //using bandwidth as rb
            finalCellInfo.rsrp[gIdx3CellDectedted] = (short)roundf(sss_pwr);
            finalCellInfo.rsrq[gIdx3CellDectedted] = (short)roundf(ss_rsrq);
            finalCellInfo.rssi[gIdx3CellDectedted] = (short)roundf(rssi);
            finalCellInfo.sinr[gIdx3CellDectedted] = (short)roundf(ss_sinr);
             finalCellInfo.plmnCenterFrequency[gIdx3CellDectedted] = plmnCenterFrequency;
			 
            gIdx3CellDectedted = gIdx3CellDectedted + 1;
           // printf("hau %d_%d",i,finalCellInfo.pci[i],finalCellInfo.rsrq[i]);
        }
    }
    return gIdx3CellDectedted;
    

}
int runPlmn5gCellsearch(struct plmn_struct *pdev,int plmnCenterFrequency, int bandwidth)
{
    unsigned int ioaddr, iodata, i;
    int donests, test; 

    int *datasts = malloc(sizeof(int)); 
    npss_t *pss = malloc(sizeof(npss_t));
    nsss_t *sss = malloc(sizeof(nsss_t));;
    nbch_t *bch = malloc(sizeof(nbch_t));
    npwr_t *pwr = malloc(sizeof(npwr_t));

    ncellinfo_t cellTable[16];
    int cell_detected = 0, counter = 0;
    int acturalCellDected = 0;

    ioaddr = pdev->plmn_reg_base + PLMN_5G_CTRL;

    // set ssb period
    int ssb_period;
    ssb_period = 5; // 5ms

    setPlmn5gSSBPeriod(pdev, ssb_period);
    //set mode 0 and freq compensation enable
    int Lmax;
    Lmax = 4;
    iodata = (0 << PLMN_5G_CTRL_MODE) | (1 << PLMN_5G_CTRL_FO_ENA) | (1 << PLMN_5G_CTRL_AGC) | (Lmax << PLMN_5G_CTRL_LMAX);
    FPGA_outl(ioaddr,iodata);
   
    // start pss
    iodata |=  (1 << PLMN_5G_CTRL_STR_PSS);
    FPGA_outl(ioaddr,iodata);
    iodata &=  ~(1 << PLMN_5G_CTRL_STR_PSS);
    FPGA_outl(ioaddr,iodata);

    // wait pss done
    donests = getPlmn5gPssStatus(pdev);
    for (i = 0; i < PLMN_NUMBER_WATIING_STATUS; ++i)
    {
        donests = getPlmn5gPssStatus(pdev);
        if((donests & 0x1))
        {
            break;
        }
        //milliseconds_sleep(1);
         usleep(100); // sleep 0.1ms
    }
    // while(!(donests & 0x1))
    // {
    //     donests = getPlmn5gPssStatus(pdev);
    // }

    *datasts = getPlmn5gPssStatus(pdev);
    memcpy((void *) pss,(void *) datasts,sizeof(npss_t));
    // printf("pss count %d\n",pss->count);
    if(pss->count > 0)
    {
        int pss_idx;
        for(pss_idx=0; pss_idx<pss->count; pss_idx++)
        {
            // start sss
            iodata &= ~(15 << PLMN_5G_CTRL_PSS_IDX);
            FPGA_outl(ioaddr,iodata);
            iodata |= (pss_idx << PLMN_5G_CTRL_PSS_IDX);
            FPGA_outl(ioaddr,iodata);
            iodata |=  (1 << PLMN_5G_CTRL_STR_SSS) ;
            // printf("pss idx %d iodata %x\n",pss_idx,iodata);
            FPGA_outl(ioaddr,iodata);
            iodata &=  ~(1 << PLMN_5G_CTRL_STR_SSS);
            // printf("pss idx %d iodata %x\n",pss_idx,iodata);
            FPGA_outl(ioaddr,iodata);
            
            // wait sss done
            donests = getPlmn5gSssStatus(pdev);
            for (i = 0; i < PLMN_NUMBER_WATIING_STATUS; ++i)
            {
                donests = getPlmn5gSssStatus(pdev);
                if((donests & 0x1))
                {
                    break;
                }
                //milliseconds_sleep(1);
                 usleep(100); // sleep 0.1ms
            }
            // while(!(donests & 0x1))
            // {
            //     donests = getPlmn5gSssStatus(pdev);
            // }

            *datasts = getPlmn5gSssStatus(pdev);
            memcpy((void *) sss,(void *) datasts,sizeof(nsss_t));
            // printf("sss detected %d cell %d \n",sss->detected,sss->ncellid);
            if(sss->detected == 0)
                continue;

            // wait mib done
            donests = getPlmn5gMibStatus(pdev);
            for (i = 0; i < PLMN_NUMBER_WATIING_STATUS; ++i)
            {
                donests = getPlmn5gMibStatus(pdev);
                if((donests & 0x1))
                {
                    break;
                }
                //milliseconds_sleep(1);
                 usleep(100); // sleep 0.1ms
            }
            // while(!(donests & 0x1))
            // {
            //     donests = getPlmn5gMibStatus(pdev);
            // }

            *datasts = getPlmn5gMibStatus(pdev);
            memcpy((void *) bch,(void *) datasts,sizeof(nbch_t));

            pwr->sss_pwr = getPlmn5gSssPwr(pdev);   
            pwr->rssi = getPlmn5gRssi (pdev);   
            pwr->ni_pwr = getPlmn5gNiPwr(pdev); 

            cellTable[cell_detected].sss = *sss;
            cellTable[cell_detected].bch = *bch;
            cellTable[cell_detected].pwr = *pwr;
            cell_detected++;
        }
    }
    // printf("Number 5G cells detected: %d cells\n", cell_detected);

    if(cell_detected > 0)
       acturalCellDected =  nshow_cell_info(cellTable,cell_detected,plmnCenterFrequency, bandwidth);
    else
        printf("NR: NO CELL FOUND!\n");

    //free memory
    free(datasts);
    free(pss);
    free(sss);
    free(bch);
    free(pwr);

    // /* summary detected all 3cells successfully*/
    // if(cell_detected == 3)
    //     counter++;
    /******************************************/

    return acturalCellDected;
}


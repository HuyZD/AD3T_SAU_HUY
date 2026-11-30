/*	lte_api.c
 *	Repeater API
 */
//#include <includes.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <math.h>
//#include "genlib.h"
#include "config.h"
#include "fpga.h"
#include "ics.h"
#include "psa.h"

static struct lte_info 		pinfo;

int loadLteInfo(struct lte_struct *pdev);
void saveLteInfo(struct lte_struct *pdev);
void saveLteInfoDef(struct lte_struct *pdev);

#if INCLUDE_ICS

char *showfloat(char *buf, short val)
{
	int 	ival,fval;
	char 	isNeg;
	char	sign[2]={'+','-'};
	char 	*str;
	
	str = buf;
	
	isNeg = (val&0x8000) ? 1 : 0;
	
	ival = (int)val;												/* -0.0~-0.9���� Display�ϴµ� ������ �־���. */
	fval = abs(ival)%100;
	ival = abs(ival)/100;
	sprintf(buf, " %c%2d.%02d",sign[isNeg],ival,fval);
	
	return (str);
}

short cal_power(int val)
{
    double	pwr1, pwr2;
    short 	pwr;

	pwr1 = (float)(sqrt((double)val)/32767.0);
    if (pwr1 < 0.000016)
        pwr1 = 0.000016;
    
    pwr2 = 20*log10(pwr1);
    pwr = (int)(pwr2 * 100);
    
    return (pwr);
}


void setLpcOnOff(struct lte_struct *pdev, uchar path, int onoff)
{
    unsigned int iodata;
    unsigned int ioaddr;
    
    ioaddr = pdev->lte_reg_base[path] + LTE_CONFIG1;
    iodata = FPGA_inw(ioaddr);
	iodata = (onoff == 0) ? (iodata & ~LPC_ON) : (iodata | LPC_ON);
    
    FPGA_outw(ioaddr,iodata);
}


////////////////////
short cal_papr(int peak,int mean);

ushort getLteVersion(struct lte_struct *pdev)
{
	unsigned int 		ioaddr;
	unsigned int 		iodata;
		
	ioaddr = pdev->lte_reg_base[DL] + LTE_VERSION;
	iodata = FPGA_inw(ioaddr);
	
	return (iodata & 0xFFFF);
}

static struct band_info band_info[128] = {
//	index	band	 type	desc	  firsel fa nco  rname	
	{ 1,	"700M",	 'l', "   LTE05M", 0x0001, 0, 0,"700M_L05M"},      		//	1
	{ 2,	"700M",	 'l', "   LTE10M", 0x0003, 0,10,"700M_L10M"},     		//	2
	{ 3,	"700M",	 'l', "   LTE15M", 0x0007, 0,11,"700M_L15M"},     		//	3
	{ 4,	"700M",	 'l', "   LTE20M", 0x000F, 0,12,"700M_L20M"},     		//	4
	{11,	"800M",	 'l', "   LTE05M", 0x0001, 0, 0,"800M_L05M"},      		//	5
	{12,	"800M",	 'l', "   LTE10M", 0x0003, 0,10,"800M_L10M"},     		//	6
	{13,	"800M",	 'l', "   LTE15M", 0x0007, 0,11,"800M_L15M"},     		//	7
	{14,	"800M",	 'l', "   LTE20M", 0x000F, 0,12,"800M_L20M"},     		//	8
	{21,	"900M",	 'l', "   LTE05M", 0x0001, 0, 0,"900M_L05M"},      		//	9
	{22,	"900M",	 'l', "   LTE10M", 0x0003, 0,10,"900M_L10M"},     		//	10
	{23,	"900M",	 'l', "   LTE15M", 0x0007, 0,11,"900M_L15M"},     		//	11
	{24,	"900M",	 'l', "   LTE20M", 0x000F, 0,12,"900M_L20M"},     		//	12
	{25,	"900M",	 'w', " WCDMA1FA", 0x0008, 1, 0,"900M_W1FA"},      		//	13 /*SBM & Left:W RightL*/  
	{26,	"900M",	 'w', " WCDMA2FA", 0x000C, 2, 0,"900M_W2FA"},      		//	14 /*SBM & Left:W RightL*/  
	{27,	"900M",	 'w', " WCDMA3FA", 0x0007, 3, 0,"900M_W3FA"},      		//	15 /*SBM & Left:W RightL*/  
	{28,	"900M",	 'w', " WCDMA4FA", 0x000F, 4, 0,"900M_W4FA"},      		//	16 /*SBM & Left:W RightL*/  
	{31,	"1.8G",	 'l', "   LTE05M", 0x0001, 0, 0,"1.8G_L05M"},      		//	17
	{32,	"1.8G",	 'l', "   LTE10M", 0x0003, 0,10,"1.8G_L10M"},     		//	18
	{33,	"1.8G",	 'l', "   LTE15M", 0x0007, 0,11,"1.8G_L15M"},     		//	19
	{34,	"1.8G",	 'l', "   LTE20M", 0x000F, 0,12,"1.8G_L20M"},     		//	20
	{39,	"1.8G",	 'l', "   FULL75", 0x000F, 0,12,"2.1G_F75M"},     		//	25
	{41,	"2.1G",	 'l', "   LTE05M", 0x0001, 0, 0,"2.1G_L05M"},      		//	21
	{42,	"2.1G",	 'l', "   LTE10M", 0x0003, 0,10,"2.1G_L10M"},     		//	22
	{43,	"2.1G",	 'l', "   LTE15M", 0x0007, 0,11,"2.1G_L15M"},     		//	23
	{44,	"2.1G",	 'l', "   LTE20M", 0x000F, 0,12,"2.1G_L20M"},     		//	24
	{45,	"2.1G",	 'l', "   LTE25M", 0x000F, 0,12,"2.1G_L25M"},     		//	25
	{49,	"2.1G",	 'l', "   FULL60", 0x000F, 0,12,"2.1G_F60M"},     		//	25

//	{45,	"2.1G",	 'w', " WCDMA1FA", 0x0001, 1, 0,"2.1G_W1FA"},     		//	25
//	{46,	"2.1G",	 'w', " WCDMA2FA", 0x0003, 2, 0,"2.1G_W2FA"},     		//	26
//	{47,	"2.1G",	 'w', " WCDMA3FA", 0x0007, 3, 0,"2.1G_W3FA"},     		//	27
//	{48,	"2.1G",	 'w', " WCDMA4FA", 0x000F, 4, 0,"2.1G_W4FA"},     		//	28
	{51,	"1.9G",	 'l', "   LTE05M", 0x0001, 0, 0,"1.9G_L05M"},      		//	29
	{52,	"1.9G",	 'l', "   LTE10M", 0x0003, 0, 0,"1.9G_L10M"},     		//	30
	{53,	"1.9G",	 'l', "   LTE15M", 0x0007, 0, 0,"1.9G_L15M"},     		//	31
	{54,	"1.9G",	 'l', "   LTE20M", 0x000F, 0, 0,"1.9G_L20M"},     		//	32
	{55,	"1.9G",	 'p', "   PCS05M", 0x0007, 0, 0,"1.9G_P05M"},      		// 	33
	{56,	"1.9G",	 'p', "   PCS10M", 0x007F, 0, 0,"1.9G_P10M"},     		//	34
	{57,	"1.9G",	 'p', "   PCS15M", 0x07FF, 0, 0,"1.9G_P15M"},     		//	35
	{58,	"1.9G",	 'p', "   PCS20M", 0x7FFF, 0, 0,"1.9G_P20M"},     		//	36
	{61,	"AWS21", 'l', "   LTE05M", 0x0001, 0, 0,"AWS21_L05"},      		//	37
	{62,	"AWS21", 'l', "   LTE10M", 0x0003, 0,10,"AWS21_L10"},     		//	38
	{63,	"AWS21", 'l', "   LTE15M", 0x0007, 0,11,"AWS21_L15"},     		//	39
	{64,	"AWS21", 'l', "   LTE20M", 0x000F, 0,12,"AWS21_L20"},     		//	40
	{71,	"AWS70", 'l', "   LTE05M", 0x0001, 0, 0,"AWS70_L05"},      		//	41
	{72,	"AWS70", 'l', "   LTE10M", 0x0003, 0,10,"AWS70_L10"},     		//	42
	{73,	"AWS70", 'l', "   LTE15M", 0x0007, 0,11,"AWS70_L15"},     		//	43
	{74,	"AWS70", 'l', "   LTE20M", 0x000F, 0,12,"AWS70_L20"},     		//	44
	{81,	"TDD35", 'n', "   NR100M", 0x0001, 0, 0,"3.5G_N100"},      		//	45
	{82,	"TDD35", 'n', "   NR_90M", 0x0001, 0, 0,"3.5G_N_90"},      		//	46
	{83,	"TDD35", 'n', "   NR_80M", 0x0001, 0, 0,"3.5G_N_80"},      		//	47
	{84,	"TDD35", 'n', "   NR_60M", 0x0001, 0, 0,"3.5G_N_60"},      		//	48
	{85,	"TDD35", 'n', "   NR_50M", 0x0001, 0, 0,"3.5G_N_50"},      		//	49
	{86,	"TDD35", 'n', "   NR_40M", 0x0001, 0, 0,"3.5G_N_40"},      		//	50
};

#define	N	sizeof(band_info)/sizeof(struct band_info)

/*----------------------------------------------------------------------
 *	isLteBandAlive()
 * 	Description : 
 * 	Return : 
 * 			0 -> Dead, 	1->	Alive
 *---------------------------------------------------------------------*/
uchar isLteBandAlive(struct lte_struct *pdev)
{
	unsigned int ioaddr;
	unsigned short iodata;

	ioaddr = pdev->lte_reg_base[DL] + LTE_VERSION;
	iodata = FPGA_inw(ioaddr);
	iodata &= 0xffff;

	return ((iodata == 0xdead) ? 0:1);
}

uchar getLteBandType(struct lte_struct *pdev, int *index, char **band, char *type, char **desc, ushort *firsel, uchar *fa, uchar *nco, char **name)
{
	unsigned int 	ioaddr;
	unsigned short 	iodata;
	int 			x;
	
	ioaddr = pdev->lte_reg_base[UL] + LTE_VERSION;
	iodata = FPGA_inw(ioaddr);
	iodata &= 0xff;
	
	for (x=0;x<N;x++) {
		if (iodata == band_info[x].index) {
			*index = band_info[x].index;
			break;
		}
	}
	//printf("x:%d\n",x);	
	if (x == N) {
		//*name = band_info[N-1].rname;		
//		printf("name:%s\n",*name);	
		return (0);
	}
	if (band) {
		*band = band_info[x].band;
	}
	if (type) {
		*type = band_info[x].type;
	}
	if (desc) {
		*desc = band_info[x].desc;
	}
	if (firsel) {
		*firsel = band_info[x].firsel;
	}
	if (fa) {
		*fa = band_info[x].fa;
	}
	if (nco) {
		*nco = band_info[x].nco;
	}
	if(name) {
		*name = band_info[x].rname;	
	}	
	return (1);
}



uchar getLteType(void)
{
	unsigned int 		ioaddr;
	unsigned short 		iodata;
	struct lte_struct 	*pdev;
	
	pdev = getLteDev(0,0);
	ioaddr = pdev->lte_reg_base[UL] + LTE_VERSION;
	iodata = FPGA_inw(ioaddr);
	
	return (iodata);
}

void setCW(int val)
{
	unsigned int 		ioaddr;
	unsigned short 		iodata;
	struct lte_struct *pdev;
	
	pdev = getLteDev(0,0);
	ioaddr = pdev->lte_reg_base[DL] + 0xA;
	
	iodata = FPGA_inw(ioaddr);
	iodata &= ~0xff00;
	iodata |= (val << 8);

	FPGA_outw(ioaddr,iodata);
}

void setLteMask(struct lte_struct *pdev,uchar path, int onoff)
{
    unsigned short ctrl;
    unsigned int ioaddr;
    
    ioaddr = pdev->lte_reg_base[path] + LTE_CONFIG1;

    ctrl = FPGA_inw(ioaddr);
	ctrl = (onoff == 0) ? (ctrl & ~LTE_MASK) : (ctrl | LTE_MASK);
    FPGA_outw(ioaddr,ctrl);
}

/* 	setLteTempGain()
 */
void setLteTempGain(struct lte_struct *pdev,uchar path, short gain)
{
    double set_gain;
    unsigned short init_gain;
    unsigned int ioaddr;

    ioaddr = pdev->lte_reg_base[path] + LTE_TMP_ATT;

    set_gain = ((double)gain/2000.0);
    init_gain = (unsigned int)(pow(10.0,set_gain) * 32768);
    FPGA_outw(ioaddr, init_gain);
}

/* 	setLteAttGain()
 */
void setLteAttGain(struct lte_struct *pdev, uchar path, short gain)
{
    double set_gain;
    unsigned short init_gain;
    unsigned int ioaddr;
    //unsigned int iodata;

    ioaddr = pdev->lte_reg_base[path] + LTE_ATT_GAIN;
	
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

/* 	getLteAttGain()
 *	ATT�� �ִ� �̵��� 18dB�̴�.
 */
int getLteAttGain(struct lte_struct *pdev, uchar path)
{          
    double gain;
    unsigned int ioaddr;
    unsigned int iodata=0;
           
    ioaddr = pdev->lte_reg_base[path] + LTE_ATT_GAIN;    	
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

/* 	setLteUsrGain()
 */
void setLteUsrGain(struct lte_struct *pdev, uchar path, short gain)
{
    double set_gain;
    unsigned short init_gain;
    unsigned int ioaddr;
    //unsigned int iodata;


    ioaddr = pdev->lte_reg_base[path] + LTE_USR_GAIN;
	
    set_gain = ((double)gain/2000.0);
    //init_gain = (unsigned int)(pow(10.0,set_gain) * 65535);	//  0dB
	//init_gain = (unsigned int)(pow(10.0,set_gain) * 32767);	//  6dB
    //init_gain = (unsigned int)(pow(10.0,set_gain) * 16383);	// 12dB
	init_gain = (unsigned int)(pow(10.0,set_gain) * 8191);		// 18dB
	//init_gain = (unsigned int)(pow(10.0,set_gain) * 4095);	// 24dB
    
    FPGA_outw(ioaddr, init_gain);
    //*(unsigned short *)(ioaddr) = init_gain;
//    printf("%04x\n",init_gain);
}

/* 	getLteUsrGain()
 *	ATT�� �ִ� �̵��� 6dB�̴�.
 */
int getLteUsrGain(struct lte_struct *pdev, uchar path)
{          
    double 				gain;
    unsigned int 		ioaddr;
    unsigned int 		iodata=0;
           
    ioaddr 	= pdev->lte_reg_base[path] + LTE_USR_GAIN;
    
    iodata = FPGA_inw(ioaddr);
//	iodata &= 0x0000FFFF;
    if (!iodata) {
    	gain = 0.0001;
    }
    else {
    	gain = (double)iodata;
		
		//gain = gain / (2047.0);		//ATC 30dB Gain
		//gain = gain / (4095.0);		//ATC 24dB Gain
		gain = gain / (8191.0);		    //ATC 18dB Gain
		//gain = gain / (16383.0);		//ATC 12dB Gain
		//gain = gain / (32768.0);		//ATC 6dB Gain
		//gain = gain / (65535.0);		//ATC 0dB Gain
    }
    gain = 20*log10(gain);
    return (int)(gain * 100);
}

/* 	getAlcGain()
 *	
 */
int getLteAlcGain(struct lte_struct *pdev, uchar path)
{          
    double gain;
    unsigned int ioaddr;
    unsigned int iodata=0;
           
    ioaddr = pdev->lte_reg_base[path] + LTE_ALC_GAIN;
    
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
          
int getLteManGain(struct lte_struct *pdev, uchar path)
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

int getLteRefGain(struct lte_struct *pdev, uchar path)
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

int getLteLimGain(struct lte_struct *pdev, uchar path)
{          
    double gain;
    unsigned int ioaddr;
    unsigned int iodata=0;
           
    ioaddr = pdev->lte_reg_base[path] + LTE_LIM_GAIN;

    iodata = FPGA_inw(ioaddr);
    if (!iodata) {
    	gain = 0xffff;
		gain = gain / (16383.0);		//ALC 0dB Gain
    }
    else {
    	gain = (double)iodata;
		
		//gain = gain / (2047.0);		//ALC 30dB Gain
		//gain = gain / (4095.0);		//ALC 24dB Gain
		//gain = gain / (8191.0);		//ALC 18dB Gain
		//gain = gain / (16383.0);		//ALC 12dB Gain
		//gain = gain / (32767.0);		//ALC 6dB Gain
		gain = gain / (65535.0);		//ALC 0dB Gain
    }
    
    gain = 20*log10(gain);
    	
    return (int)(gain * 100);
}

/* 	setLteIlcXth()
 */
void setLteIlcXth(struct lte_struct *pdev, uchar path, short gain)
{
    double set_gain;
    unsigned short init_gain;
    unsigned int ioaddr;

    ioaddr = pdev->lte_reg_base[path] + LTE_ILC_XTH;

    set_gain = ((double)gain/2000.0);

	init_gain = (unsigned int)(pow(10.0,set_gain) * 4095);	// 24dB

    FPGA_outw(ioaddr, init_gain);
}
int getLteIlcXth(struct lte_struct *pdev, uchar path)
{          
    double gain;
    unsigned int ioaddr;
    unsigned int iodata=0;
           
    ioaddr = pdev->lte_reg_base[path] + LTE_ILC_XTH;

    iodata = FPGA_inw(ioaddr);
    if (!iodata) {
    	gain = 0xffff;
		gain = gain / (16383.0);		//ALC 0dB Gain
    }
    else {
    	gain = (double)iodata;
		
		//gain = gain / (2047.0);		//ALC 30dB Gain
		gain = gain / (4095.0);		//ALC 24dB Gain
		//gain = gain / (8191.0);		//ALC 18dB Gain
		//gain = gain / (16383.0);		//ALC 12dB Gain
		//gain = gain / (32767.0);		//ALC 6dB Gain
		//gain = gain / (65535.0);		//ALC 0dB Gain
    }
    
    gain = 20*log10(gain);
    	
    return (int)(gain * 100);
}
int getLteIlcGain(struct lte_struct *pdev, uchar path)
{          
    double gain;
    unsigned int ioaddr;
    unsigned int iodata=0;
           
    ioaddr = pdev->lte_reg_base[path] + LTE_ILC_GAIN;

    iodata = FPGA_inw(ioaddr);
    if (!iodata) {
    	gain = 0xffff;
		gain = gain / (16383.0);		//ALC 0dB Gain
    }
    else {
    	gain = (double)iodata;
		
		//gain = gain / (2047.0);		//ALC 30dB Gain
		//gain = gain / (4095.0);		//ALC 24dB Gain
		//gain = gain / (8191.0);		//ALC 18dB Gain
		//gain = gain / (16383.0);		//ALC 12dB Gain
		//gain = gain / (32767.0);		//ALC 6dB Gain
		gain = gain / (65535.0);		//ALC 0dB Gain
    }
    
    gain = 20*log10(gain);
    	
    return (int)(gain * 100);
}
int getLteIlcTatt(struct lte_struct *pdev, uchar path)
{          
    double gain;
    unsigned int ioaddr;
    unsigned int iodata=0;
           
    ioaddr = pdev->lte_reg_base[path] + LTE_ILC_TATT;

    iodata = FPGA_inw(ioaddr);
    if (!iodata) {
    	gain = 0xffff;
		gain = gain / (16383.0);		//ALC 0dB Gain
    }
    else {
    	gain = (double)iodata;
		
		gain = gain / (2047.0);		//ALC 30dB Gain
		//gain = gain / (4095.0);		//ALC 24dB Gain
		//gain = gain / (8191.0);		//ALC 18dB Gain
		//gain = gain / (16383.0);		//ALC 12dB Gain
		//gain = gain / (32767.0);		//ALC 6dB Gain
		//gain = gain / (65535.0);		//ALC 0dB Gain
    }
    
    gain = 20*log10(gain);
    	
    return (int)(gain * 100);
}
void setLteAlcSetp(struct lte_struct *pdev, uchar path, short set)
{          
    double set_point;
    unsigned int set_word;
    unsigned int ioaddr;
           
    ioaddr = pdev->lte_reg_base[path] + LTE_ALC_SETP;
    
    set_point = ((double)set/2000.0);
    set_word = (unsigned int)(pow(10.0,set_point) * 32767);   
    
    FPGA_outl(ioaddr, set_word*set_word);
}          

void setLteLimSetp(struct lte_struct *pdev, uchar path, short set)
{          
    //double set_point;
    //unsigned int set_word;
    //unsigned int ioaddr;
    //       
    //ioaddr = pdev->lte_reg_base[path] + LTE_LIM_SETP;
    //
    //set_point = ((double)set/2000.0);
    //set_word = (unsigned int)(pow(10.0,set_point) * 32767);   
    //
    //FPGA_outl(ioaddr, set_word*set_word);
}          

void setLteManSetp(struct lte_struct *pdev, uchar path, short set)
{          
    double set_point;
    unsigned int set_word;
    unsigned int ioaddr;
           
    ioaddr = pdev->lte_reg_base[path] + LTE_AGC_SETP;			/* C_REG2, 0x24 */
		   
    set_point = ((double)set/2000.0);
    set_word = (unsigned int)(pow(10.0,set_point) * 32767);
           
    FPGA_outl(ioaddr, set_word*set_word);
}          

void setLteIlcTget(struct lte_struct *pdev, uchar path, short set)
{          
    double set_point;
    unsigned int set_word;
    unsigned int ioaddr;
           
    ioaddr = pdev->lte_reg_base[path] + LTE_ILC_TGET;
		   
    set_point = ((double)set/2000.0);
    set_word = (unsigned int)(pow(10.0,set_point) * 32767);
           
    FPGA_outl(ioaddr, set_word*set_word);
}          

int getLteIlcSetp(struct lte_struct *pdev, uchar path)
{          
    double target;
    unsigned int ioaddr;
         
    ioaddr = pdev->lte_reg_base[path] + LTE_ILC_TGET;
         
    target = (double)FPGA_inl(ioaddr);
    target = sqrt(target);
    target = target / 32767.0;
         
    target = 20*log10(target);
    return (int)(target * 100);
}          

int getLteManSetp(struct lte_struct *pdev, uchar path)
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
           
//int getLteRefSetp(struct lte_struct *pdev, uchar path)
//{        
//    double target;
//    unsigned int ioaddr;
//         
//    ioaddr = pdev->lte_reg_base[path] + LTE_REF_SETP;
//         
//    target = (double)FPGA_inl(ioaddr);
//    target = sqrt(target);
//    target = target / 32767.0;
//         
//    target = 20*log10(target);
//    return (int)(target * 100);
//}        

int getLteAlcSetp(struct lte_struct *pdev, uchar path)
{          
    double target;
    unsigned int ioaddr;
           
    ioaddr = pdev->lte_reg_base[path] + LTE_ALC_SETP;
           
    target = (double)FPGA_inl(ioaddr);
    target = sqrt(target);
    target = target / 32767.0;
           
    target = 20*log10(target);
    return (int)(target * 100);
}          
int getLteLimSetp(struct lte_struct *pdev, uchar path)
{          
    double target;
    unsigned int ioaddr;
           
    ioaddr = pdev->lte_reg_base[path] + LTE_LIM_SETP;
           
    target = (double)FPGA_inl(ioaddr);
    target = sqrt(target);
    target = target / 32767.0;
           
    target = 20*log10(target);
    return (int)(target * 100);
}          
////////////////////////////////////////////////////////////////////////////////////////////////
void setLmsTget(struct lte_struct *pdev, uchar path, short set)
{          
    unsigned int ioaddr;
    unsigned int iodata;
           
    ioaddr = pdev->lte_reg_base[path] + LMS_TGET;
    FPGA_outw(ioaddr, set);
}          
ushort getLmsTget(struct lte_struct *pdev, uchar path)
{          
    unsigned int ioaddr;
    unsigned int iodata;
           
    ioaddr = pdev->lte_reg_base[path] + LMS_TGET;
	iodata = FPGA_inw(ioaddr);
    iodata = (iodata >> 0) & 0xffff;
    return (iodata);
}          
void setLmsStep(struct lte_struct *pdev, uchar path, short set)
{          
    unsigned int ioaddr;
    unsigned int iodata;
           
    ioaddr = pdev->lte_reg_base[path] + LMS_STEP;
	iodata = FPGA_inw(ioaddr);
	iodata &= ~0x00ff;
	iodata |= (set << 0);
    FPGA_outw(ioaddr, iodata);
}          
void setLpcStep(struct lte_struct *pdev, uchar path, short set)
{          
    unsigned int ioaddr;
    unsigned int iodata;
           
    ioaddr = pdev->lte_reg_base[path] + LMS_STEP;
	iodata = FPGA_inw(ioaddr);
	iodata &= ~0xff00;
	iodata |= (set << 8);
    FPGA_outw(ioaddr, iodata);
}          
ushort getLmsStep(struct lte_struct *pdev, uchar path)
{          
    unsigned int ioaddr;
    unsigned int iodata;
           
    ioaddr = pdev->lte_reg_base[path] + LMS_STEP;
	iodata = FPGA_inw(ioaddr);
    iodata = (iodata >> 0) & 0xff;
    return (iodata);
}          
ushort getLpcStep(struct lte_struct *pdev, uchar path)
{          
    unsigned int ioaddr;
    unsigned int iodata;
           
    ioaddr = pdev->lte_reg_base[path] + LMS_STEP;
	iodata = FPGA_inw(ioaddr);
    iodata = (iodata >> 8) & 0xff;
    return (iodata);
}                    
                                    
/* setLteFaMode()
 * FA_MODE 0x100
 * '1'->������ Auto On, ������ Sleep On
 * '0'->������ Manual, ������ Sleep Off
 */
void setLteFaMode(struct lte_struct *pdev,uchar path, int onoff)
{
    unsigned short ctrl;
    unsigned int ioaddr;

	ioaddr = pdev->lte_reg_base[path] + LTE_CONFIG1;	
	ctrl = FPGA_inw(ioaddr);
	ctrl = (onoff == 0) ? (ctrl & ~FA_MODE) : (ctrl | FA_MODE);
	FPGA_outw(ioaddr,ctrl);
}

///* FA Threshold Level ���� */
void setLteFaThrLvl(struct lte_struct *pdev, uchar path, int target)
{          
    double set_point;
    unsigned int ioaddr;
    unsigned int set_word;
    unsigned int set_long;
           
	ioaddr = pdev->lte_reg_base[path] + FA_THR_LVL;
	set_point = ((double)target/2000.0);	
	set_word = (unsigned int)(pow(10.0,set_point) * 32767);
	set_long = (set_word*set_word);
	FPGA_outl(ioaddr, set_long); 
	//printf("%08x\n", set_long);
}          

int getLteFaThrLvl(struct lte_struct *pdev, uchar path)
{          
    unsigned int ioaddr;
    int		lvll;
    double	lvlf;
    int 	lvli;
           
    ioaddr = pdev->lte_reg_base[path] + FA_THR_LVL;
	lvll = FPGA_inl(ioaddr);
	lvlf = (float)(sqrt((double)lvll)/32767.0);

    lvlf = 20*log10(lvlf);
    lvli = (int)(lvlf * 100);

    return (lvli);
}          


/* set "00" -> FA OFF
 * set "01" -> BW 5M
 * set "10" -> Don't Care
 * set "11" -> BW 10M
 */
void setLteFaAlloc(struct lte_struct *pdev, unsigned short set)
{
    unsigned short ctrl;
    unsigned int ioaddr;
    
    ioaddr = pdev->lte_reg_base[DL] + LTE_CONFIG2;
    ctrl = FPGA_inw(ioaddr);
    ctrl &= ~0xF00;
    ctrl |= (set << 8);
    FPGA_outw(ioaddr,ctrl);
}

unsigned int getLteFaAlloc(struct lte_struct *pdev)
{
    unsigned int ioaddr,iodata;
    
    ioaddr = pdev->lte_reg_base[DL] + LTE_CONFIG2;
    iodata = FPGA_inw(ioaddr);
    iodata = (iodata >> 8) & 0xF;
    return (iodata);
}

void setLteFaType(struct lte_struct *pdev, uchar ch, uchar type)
{
    unsigned int iodata;
    unsigned int ioaddr;
}

void setLteAlcMask(struct lte_struct *pdev, uchar path, int onoff)
{
    unsigned int ctrl;
    unsigned int ioaddr;
    
    ioaddr = pdev->lte_reg_base[path] + LTE_CONFIG1;    	
    ctrl = FPGA_inw(ioaddr);
	ctrl = (onoff == 0) ? (ctrl & ~LTE_MASK) : (ctrl | LTE_MASK);
    FPGA_outw(ioaddr,ctrl);
}
int getLteAlcMask(struct lte_struct *pdev, uchar path)
{
    unsigned int iodata;
    unsigned int ioaddr;
    
    ioaddr = pdev->lte_reg_base[path] + LTE_CONFIG1;
    iodata = FPGA_inw(ioaddr);
	return (iodata & LTE_MASK) ? 1:0;
}
void setLteAlcOnOff(struct lte_struct *pdev, uchar path, int onoff)
{
    unsigned int iodata;
    unsigned int ioaddr;
    
    ioaddr = pdev->lte_reg_base[path] + LTE_CONFIG1;
    
    iodata = FPGA_inw(ioaddr);
	iodata = (onoff == 0) ? (iodata & ~ALC_ON) : (iodata | ALC_ON);
    FPGA_outw(ioaddr,iodata);
}
int getLteAlcOnOff(struct lte_struct *pdev, uchar path)
{
    unsigned int iodata;
    unsigned int ioaddr;
    
    ioaddr = pdev->lte_reg_base[path] + LTE_CONFIG1;
    
    iodata = FPGA_inw(ioaddr);
	return (iodata & ALC_ON) ? 1:0;
}

/***********************************************************************************
 * AGC
 * setLteAgcOnOff()
 * 
 **********************************************************************************/
void setLteAgcOnOff(struct lte_struct *pdev, uchar path, int onoff)
{
    unsigned int iodata;
    unsigned int ioaddr;
    
    ioaddr = pdev->lte_reg_base[path] + LTE_CONFIG1;
    iodata = FPGA_inw(ioaddr);
	iodata = (onoff == 0) ? (iodata & ~AGC_ON) : (iodata | AGC_ON);
    FPGA_outw(ioaddr,iodata);
}
int getLteAgcOnOff(struct lte_struct *pdev, uchar path)
{
    unsigned int iodata;
    unsigned int ioaddr;
    
    ioaddr = pdev->lte_reg_base[path] + LTE_CONFIG1;

    iodata = FPGA_inw(ioaddr);
	return (iodata & AGC_ON) ? 1:0;
}

void setLteOnOff(struct lte_struct *pdev, uchar path, int onoff)
{
    unsigned int iodata;
    unsigned int ioaddr;
    
    ioaddr = pdev->lte_reg_base[path] + LTE_CONFIG1;
    iodata = FPGA_inw(ioaddr);
	iodata = (onoff == 0) ? (iodata & ~ICS_ON) : (iodata | ICS_ON);
    
    FPGA_outw(ioaddr,iodata);
}

void setIlcOnOff(struct lte_struct *pdev, uchar path, int onoff)
{
    unsigned int iodata;
    unsigned int ioaddr;
    
    ioaddr = pdev->lte_reg_base[path] + LTE_CONFIG1;
    iodata = FPGA_inw(ioaddr);
	iodata = (onoff == 0) ? (iodata & ~ILC_ON) : (iodata | ILC_ON);
    
    FPGA_outw(ioaddr,iodata);
}

/*
	800M, SB:3 ���� �ش�
	"00"->18M,"01"->10M,
	"10"->9M,,"11"->3M
*/
void setBandwidth(struct lte_struct *pdev, unsigned short sel)
{
    unsigned int iodata;
    unsigned int ioaddr;
    
    ioaddr = pdev->lte_reg_base[DL] + 0x04;
    iodata = FPGA_inw(ioaddr);
	iodata &= ~0x0F00;
    
	iodata |= ((sel << 8) & 0x0F00);
    
    FPGA_outw(ioaddr,iodata);
}

//void confFaAlloc(unsigned char fa_mode, unsigned char fa_stat, short fa_alloc_lvl, 
//					short dnc_gain, short dnc_gain_offset, short dnc_attn)
//{
//	struct ics_struct 	*pdev;
//	short 				alloc_lvl;
//	
//	pdev = getIcsDev(0);
//
//	alloc_lvl = fa_alloc_lvl + dnc_gain + dnc_gain_offset - dnc_attn - 477;
//	setFaMode(pdev, fa_mode);			/* FA �ڵ�/���� ���� */
//	setFaAlloc(pdev, fa_stat);			/* ���� ���۽� FA ������ */
//	setFaThrLvl(pdev, alloc_lvl);		/* �ڵ� ���۽� FA �Ӱ谪 */
//}

/*	confSleepOn()
 *	sleep_lvl : input power ����
 *	
 */
void confLteSleepOn(struct lte_struct *pdev, unsigned char sleep_on, short sleep_lvl, 
					short dnc_gain, short dnc_gain_offset, short dnc_attn)
{
//	struct lte_struct 	*pdev;
	short 				alloc_lvl;
	
//	if(sb == 0)
//		pdev = getLteDev(0,0);
//	else if(sb == 1)
//		pdev = getLteDev(0,0);

	alloc_lvl = sleep_lvl + dnc_gain + dnc_gain_offset - dnc_attn;// +200;
	setLteFaMode(pdev, UL, sleep_on);				/* FA Sleep ���� On/Off */
	setLteFaThrLvl(pdev, UL, (int)alloc_lvl);		/* Sleep On�� FA �Ӱ谪 */
}


/* setPwmDac()
 *	FPGA => low : Alarm, high : Normal
 *	return : '1'(Alarm), '0'(Normal)
 */
void setPwmDac(unsigned short dac)
{
    struct psa_struct 	*pdev;
    unsigned int 		ioaddr, iodata;

   	pdev = getPsaDev();
    FPGA_outw(pdev->psa_reg_base + 0x3A, dac);
}

/* getPwmDac()  */
int getPwmDac(void)
{
    struct psa_struct 	*pdev;
    unsigned int 		ioaddr;

   	pdev = getPsaDev();
    return (int)(FPGA_inw(pdev->psa_reg_base + 0x3A));
}

/* 
	FPGA => low : Alarm, high : Normal
	return : '1'(Alarm), '0'(Normal)
*/
int getDcAlarm(void)
{
    struct psa_struct 	*pdev;
    unsigned int 		ioaddr, iodata;

   	pdev = getPsaDev();
    ioaddr = pdev->psa_reg_base + 0x22;
    iodata = FPGA_inw(ioaddr);
    return (iodata & 0x1000) ? 0 : 1;	
}

/* 
	FPGA => low : Alarm, high : Normal
	return : '1'(Alarm), '0'(Normal)
*/
int getAcAlarm(void)
{
    struct psa_struct 	*pdev;
    unsigned int 		ioaddr, iodata;

   	pdev = getPsaDev();
    ioaddr = pdev->psa_reg_base + 0x22;
    iodata = FPGA_inw(ioaddr);
    return (iodata & 0x2000) ? 0 : 1;
}

/* 
	FPGA => low : Alarm, high : Normal
	return : '1'(Alarm), '0'(Normal)
*/
int getBatLowAlarm(void)
{
    struct psa_struct 	*pdev;
    unsigned int 		ioaddr, iodata;

   	pdev = getPsaDev();
    ioaddr = pdev->psa_reg_base + 0x22;
    iodata = FPGA_inw(ioaddr);
    return (iodata & 0x4000) ? 0 : 1;
}

/* 
	FPGA => low : Alarm, high : Normal
	return : '1'(Alarm), '0'(Normal)
*/
int getChargerAlarm(void)
{
    struct psa_struct 	*pdev;
    unsigned int 		ioaddr, iodata;

   	pdev = getPsaDev();
    ioaddr = pdev->psa_reg_base + 0x22;
    iodata = FPGA_inw(ioaddr);
    return (iodata & 0x8000) ? 0 : 1;
}


/*	Door Alarm

	FPGA => low : Normal, high : Alarm
	return : '1'(Alarm), '0'(Normal)
*/
int getDoorAlarm(void)
{
    struct psa_struct 	*pdev;
    unsigned int 		ioaddr, iodata;

   	pdev = getPsaDev();
    ioaddr = pdev->psa_reg_base + 0x32;
    iodata = FPGA_inw(ioaddr);
    return (iodata & 0x1000) ? 1 : 0;	
}

////////////////////////////////////

int getRemoteSDAlarm(void)
{
    struct psa_struct 	*pdev;
    unsigned int 		ioaddr, iodata;

   	pdev = getPsaDev();
    ioaddr = pdev->psa_reg_base + 0x22;
    iodata = FPGA_inw(ioaddr);
    return (iodata & 0x8000) ? 1 : 0;
}

int getUpsAlarm(void)
{
    struct psa_struct 	*pdev;
    unsigned int 		ioaddr, iodata;

   	pdev = getPsaDev();
    ioaddr = pdev->psa_reg_base + 0x10;
    iodata = FPGA_inw(ioaddr);
    
    return ((iodata >> 11) & 0x1f); //10 ->11
}
int getHpaAlarm(uchar idx)
{
    struct psa_struct 	*pdev;
    unsigned int 		ioaddr, iodata;
	static uint			HPA_ALM[3] = {16,22,28};

	if (idx > 3) {
		printf("3 HPAs available..\n");
		return 0;
	}
   	pdev = getPsaDev();
    ioaddr = pdev->psa_reg_base + 0x04;
    
    iodata = FPGA_inl(ioaddr);
	iodata = (iodata >> HPA_ALM[idx]) & 0xf;
    return iodata;
}
void setHpaReset(uchar idx, uchar onoff)
{
//    struct psa_struct 	*pdev;
//    unsigned int 		ioaddr, iodata;
//	static uint			HPA_RST[3] = {0x00004000,0x00100000,0x04000000};
//
//	if (idx > 3) {
//		printf("3 HPAs available..\n");
//		return;
//	}
//   	pdev = getPsaDev();
//    ioaddr = pdev->psa_reg_base + 0x04;
//    
//    iodata = FPGA_inl(ioaddr);
//	iodata = (onoff == 0) ? (iodata & ~HPA_RST[idx]) : (iodata | HPA_RST[idx]);
//    FPGA_outw(ioaddr, iodata);
}

void setOptSwOnOff(uchar onoff)
{
    struct psa_struct 	*pdev;
    unsigned int 		ioaddr, iodata;

   	pdev = getPsaDev();
    ioaddr = pdev->psa_reg_base + 0x1C;
    
    iodata = FPGA_inw(ioaddr);
	iodata = (onoff == 0) ? (iodata & ~0x0001) : (iodata | 0x0001);
    FPGA_outw(ioaddr, iodata);
}

void setAmpOnOff(uchar idx, uchar onoff)
{
    struct psa_struct 	*pdev;
    unsigned int 		ioaddr, iodata;
	static uint			HPA_EN[3] = {0x00008000,0x00200000,0x08000000};

	if (idx > 3) {
		printf("3 HPAs available..\n");
		return;
	}
   	pdev = getPsaDev();
    ioaddr = pdev->psa_reg_base + 0x04;
    
    iodata = FPGA_inw(ioaddr);
	iodata = (onoff == 0) ? (iodata & ~HPA_EN[idx]) : (iodata | HPA_EN[idx]);
    FPGA_outw(ioaddr, iodata);
}

void setLedOnOff(uchar idx, uchar onoff)
{
    struct psa_struct 	*pdev;
    unsigned int 		ioaddr, iodata;
	static uint			LED_MASK[8] = {0x0001,0x0002,0x0004,0x0008,0x0010,0x0020,0x0040,0x0080};

	if (idx > 8) {
		printf("8 LEDs available..\n");
		return;
	}
   	pdev = getPsaDev();
    ioaddr = pdev->psa_reg_base + 0x1E;
    
    iodata = FPGA_inw(ioaddr);
	iodata = (onoff == 0) ? (iodata & ~LED_MASK[idx]) : (iodata | LED_MASK[idx]);
    FPGA_outw(ioaddr, iodata);
}

void setDryContactOnOff(uchar idx, uchar onoff)
{
    struct psa_struct 	*pdev;
    unsigned int 		ioaddr, iodata;
	static short		DRY_MASK[8] = {0x0100,0x0200,0x0400,0x0800,0x1000,0x2000,0x4000,0x8000};

	if (idx > 8) {
		printf("8 Dry Alarm available..\n");
		return;
	}
   	pdev = getPsaDev();
    ioaddr = pdev->psa_reg_base + 0x1E;
    
    iodata = FPGA_inw(ioaddr);
	iodata = (onoff == 0) ? (iodata & ~DRY_MASK[idx]) : (iodata | DRY_MASK[idx]);
    FPGA_outw(ioaddr, iodata);
}

void setModemPowerKey(uchar onoff)
{
    struct psa_struct 	*pdev;
    unsigned int 		ioaddr, iodata;
	static short		MODEM_MASK[2] = {0x0002,0x0004};

   	pdev = getPsaDev();
    ioaddr = pdev->psa_reg_base + 0x1C;
    
    iodata = FPGA_inw(ioaddr);
	iodata = (onoff == 0) ? (iodata & ~MODEM_MASK[0]) : (iodata | MODEM_MASK[0]);
    FPGA_outw(ioaddr, iodata);
}

void setModemResetKey(uchar onoff)
{
    struct psa_struct 	*pdev;
    unsigned int 		ioaddr, iodata;
	static short		MODEM_MASK[2] = {0x0002,0x0004};

   	pdev = getPsaDev();
    ioaddr = pdev->psa_reg_base + 0x1C;
    
    iodata = FPGA_inw(ioaddr);
	iodata = (onoff == 0) ? (iodata & ~MODEM_MASK[1]) : (iodata | MODEM_MASK[1]);
    FPGA_outw(ioaddr, iodata);
}

// '1' ; Output mode
// '0' ; Input mode
void setRs485Direction(uchar dir)
{
    struct psa_struct 	*pdev;
    unsigned int 		ioaddr, iodata;

   	pdev = getPsaDev();
    ioaddr = pdev->psa_reg_base + 0x1C;
    
    iodata = FPGA_inw(ioaddr);
	iodata = (dir == 0) ? (iodata & ~0x0008) : (iodata | 0x0008);
    FPGA_outw(ioaddr, iodata);
}

int getRs485Direction(void)
{
    struct psa_struct 	*pdev;
    unsigned int 		ioaddr, iodata;

   	pdev = getPsaDev();
    ioaddr = pdev->psa_reg_base + 0x1C;
    
    iodata = FPGA_inw(ioaddr);
	return (iodata & 0x0008) ? 1:0;
}

void setLteIsoLed(struct lte_struct *pdev, uchar path, unsigned short level)
{
    //unsigned int ioaddr;
    //
    //ioaddr = pdev->lte_reg_base[path] + LED_ISO;
    ////ctrl = FPGA_inw(ioaddr);
	////ctrl = (onoff == 0) ? (ctrl & ~ALARM_DL_INPUT) : (ctrl | ALARM_DL_INPUT);
	////ctrl = (level == 0) ? 0xffff : 0x0000;
    //
    //FPGA_outw(ioaddr,level);
}
////
void setLteSleepOnOff(struct lte_struct *pdev,uchar path, int onoff)
{
    unsigned int iodata;
    unsigned int ioaddr;
    
    ioaddr = pdev->lte_reg_base[path] + LTE_CONFIG1;

    iodata = FPGA_inw(ioaddr);
	iodata = (onoff == 0) ? (iodata & ~FA_MODE) : (iodata | FA_MODE);
    FPGA_outw(ioaddr,iodata);
}
int getLteSleepOnOff(struct lte_struct *pdev, uchar path)
{
    unsigned int iodata;
    unsigned int ioaddr;
    
    ioaddr = pdev->lte_reg_base[path] + LTE_CONFIG1;
    iodata = FPGA_inw(ioaddr);

	return (iodata & FA_MODE) ? 1:0;
}
void setLteSleepSetup(struct lte_struct *pdev, int setup)     // s
{
    unsigned short ctrl;
    unsigned int ioaddr;

	    
    ioaddr = pdev->lte_reg_base[UL] + LTE_SLEEP_PERIOD;
    ctrl = setup / 100;
    
    if(ctrl == 0)
	    ctrl = 5;    // �ּ� 5s, 0 �ԷµǸ� ������ ����

    FPGA_outw(ioaddr,ctrl);
}
void setLteSleepTurnOnOffLvl(struct lte_struct *pdev, uchar path, int target)
{          
    double set_point;
    unsigned int ioaddr;
    unsigned int set_word;
    unsigned int set_long;
           
    ioaddr = pdev->lte_reg_base[path] + FA_THR_LVL;
	set_point = ((double)target/2000.0);	
	set_word = (unsigned int)(pow(10.0,set_point) * 32767);
	set_long = (set_word*set_word);
	FPGA_outl(ioaddr, set_long); 
} 
int isLteSleeping(struct lte_struct *pdev)
{
    unsigned int ioaddr;
    unsigned short lo;
    //unsigned short hi;
           
    ioaddr = pdev->lte_reg_base[UL] + LTE_CONFIG1;
	lo = FPGA_inw(ioaddr);

	return (lo & 0x1000) ? 1:0;
}

//
//void confFwdIcsOn(unsigned char onoff)
//{
//	struct ics_struct *pdev;
//
//	pdev = getIcsDev(0);
//	setIcsOnOff(pdev, onoff);
//}
//
//void confRvsIcsOn(unsigned char onoff)
//{
//	struct ics_struct *pdev;
//
//	pdev = getIcsDev(1);
//	setIcsOnOff(pdev, onoff);
//}
//
//short cal_power(int val)
//{
//    double	pwr1, pwr2;
//    short 	pwr;
//
//	pwr1 = (float)(sqrt((double)val)/32767.0);
//    if (pwr1 < 0.000016)
//        pwr1 = 0.000016;
//    
//    pwr2 = 20*log10(pwr1);
//    pwr = (int)(pwr2 * 100);
//    
//    return (pwr);
//}
//
/* cal_iso()
 * isollation�� ����Ѵ�. 
 */
static short cal_iso(int fbk,int man)
{
    double 	iso1;
    short 	iso;
    int 	lms;

	/* Iso = 10*log((DDC-LMS)/LMS = (FBK/LMS) 
	 * Iso = 10*log(Ref-Err/Err) 
	 */
	lms = man - fbk;
    if (lms) {
    	iso1 = ((double)fbk/(double)lms);
    }
    else {
    	iso1 = 0.0001;
    }

    //if (fbk) {
    //	iso1 = ((double)fbk/(double)man);
    //}
    //else {
    //	iso1 = 0.0001;
    //}

    if (iso1 < 0.0001)
        iso1 = 0.0001;
    
    iso1 = 10*log10(iso1);
    iso = (short)(iso1 * 100);
	
    return (iso);
}

short cal_papr(int peak,int mean)
{
    double	pwrf,peakf,meanf;
    short 	pwrw;
    
    peakf = (double)(sqrt((double)peak)/32767.0);
    meanf = (double)(sqrt((double)mean)/32767.0);
    
    pwrf = 20*log10(peakf/meanf);
    pwrw = (short)(pwrf * 100);
    
    return (pwrw);
}

int getLtePapr(struct lte_struct *pdev, uchar path)
{
    unsigned int ioaddr;
    unsigned int peak,mean;
    int papr;
    
//	ioaddr = pdev->lte_pwr_base[path] + LTE_ALC_PK;
    ioaddr = pdev->lte_pwr_base[path] + LTE_LMS_PK;
    peak = FPGA_inl(ioaddr);
//	ioaddr = pdev->lte_pwr_base[path] + LTE_ALC_PWR;
    ioaddr = pdev->lte_pwr_base[path] + LTE_LMS_PWR;
    mean = FPGA_inl(ioaddr);	 
	if(mean == 0)  mean = 1;	///mean�� �� 0�� ������ ����߻��Ͽ� ó��

    papr = cal_papr(peak, mean);
    return (papr);
}


int getLteErrPwr(struct lte_struct *pdev, uchar path)
{
    unsigned int ioaddr, iodata;
    int pwr;
    
    ioaddr = pdev->lte_pwr_base[path] + LTE_ERR_PWR;
    iodata = FPGA_inl(ioaddr);
    pwr = cal_power(iodata);
    
    return (pwr);
}

int getLteFbkPwr(struct lte_struct *pdev, uchar path)
{
    unsigned int ioaddr, iodata;
    int pwr;
    
    ioaddr = pdev->lte_pwr_base[path] + LTE_FBK_PWR;
    iodata = FPGA_inl(ioaddr);
    pwr = cal_power(iodata);
    
    return (pwr);
}
/* getLteIso()
 */
int getLteIso(struct lte_struct *pdev)
{
    unsigned int ioaddr;
    unsigned int fbk,err;
    int iso;
    
    /* Iso = 10*log((DDC-LMS)/LMS = (FBK/LMS) = (FBK/FIR))
	 * Iso = 10*log(Ref-Err/Err) */
    ioaddr = pdev->lte_pwr_base[DL] + LTE_FBK_PWR;
    fbk = FPGA_inl(ioaddr);
    ioaddr = pdev->lte_pwr_base[DL] + LTE_ALC_PWR;
    err = FPGA_inl(ioaddr);
    iso = cal_iso(fbk, err);
    return (iso);
}
int getLteAdjPwr(struct lte_struct *pdev, uchar path)
{
    unsigned int ioaddr;
    int ddc,lms;
    int pwr;
    int curr = 0;
 
    ioaddr = pdev->lte_pwr_base[path] + LTE_DDC_PWR;
    ddc = FPGA_inl(ioaddr);
    ioaddr = pdev->lte_pwr_base[path] + LTE_LMS_PWR;
    lms = FPGA_inl(ioaddr);
//   	pwr = cal_power(ddc-lms);
	if(ddc >= lms)curr = ddc-lms;

   pwr = cal_power(curr);
    return (pwr);
}
int getLteDdcPwr(struct lte_struct *pdev, uchar path)
{
    unsigned int ioaddr, iodata;
    int pwr;
    
    ioaddr = pdev->lte_pwr_base[path] + LTE_DDC_PWR;
    iodata = FPGA_inl(ioaddr);
    //printf("%08x:%08x\n",ioaddr,iodata);
    pwr = cal_power(iodata);
    
    return (pwr);
}
int getLteDdcPk(struct lte_struct *pdev, uchar path)
{
    unsigned int ioaddr, iodata;
    int pwr;
    
    ioaddr = pdev->lte_pwr_base[path] + LTE_DDC_PK;
    iodata = FPGA_inl(ioaddr);
    pwr = cal_power(iodata);
    return (pwr);
}
int getLteLmsPwr(struct lte_struct *pdev, uchar path)
{
    unsigned int ioaddr, iodata;
    int pwr;
 
    ioaddr = pdev->lte_pwr_base[path] + LTE_LMS_PWR;
    iodata = FPGA_inl(ioaddr);
    pwr = cal_power(iodata);
 	//pthread_mutex_unlock(&mutex_lock);   
    return (pwr);
}
int getLteDlTotLmsPwr(uchar band)
{
    unsigned int        ioaddr, iodata;
    int                 pwr;
    int                 ch; 
    struct lte_struct   *pdev;
    
    if(band==0) { 
    	/*700MHz*/
    	
        /*firstnet*/
        pdev=getLteDev(0,0);
        ioaddr = pdev->lte_pwr_base[DL] + LTE_LMS_PWR;
        iodata = FPGA_inl(ioaddr);
        
        pdev=getLteDev(0,0);
        if(isLteBandAlive(pdev)) {
            ioaddr = pdev->lte_pwr_base[DL] + LTE_LMS_PWR;
            iodata += FPGA_inl(ioaddr);        
        }
        
        /*ps700*/
        pdev=getLteDev(0,0);
        ioaddr = pdev->lte_pwr_base[DL] + LTE_LMS_PWR;
        iodata += FPGA_inl(ioaddr);            
    }
    else {
        /*ps800*/
        pdev=getLteDev(0,0);
        ioaddr = pdev->lte_pwr_base[DL] + LTE_LMS_PWR;
        iodata = FPGA_inl(ioaddr);            
    }
    pwr = cal_power(iodata);
    return (pwr);
}

int getLteUlTotLmsPwr(uchar band)
{
    unsigned int        ioaddr, iodata;
    int                 pwr;
    int                 ch; 
    struct lte_struct   *pdev;
    
    /*firstnet*/
    pdev=getLteDev(0,0);
    ioaddr = pdev->lte_pwr_base[UL] + LTE_LMS_PWR;
    iodata = FPGA_inl(ioaddr);
    if(band==0) {
	    pdev=getLteDev(0,0);
	    if(isLteBandAlive(pdev)) {
	        ioaddr = pdev->lte_pwr_base[UL] + LTE_LMS_PWR;
	        iodata += FPGA_inl(ioaddr);        
	    }
	    
	    /*ps700*/
	    pdev=getLteDev(0,0);
	    ioaddr = pdev->lte_pwr_base[UL] + LTE_LMS_PWR;
	    iodata += FPGA_inl(ioaddr);            
    }
    else if(band==1) {
    /*ps800*/
    pdev=getLteDev(0,0);
	    ioaddr = pdev->lte_pwr_base[UL] + LTE_LMS_PWR;
	    iodata += FPGA_inl(ioaddr);            
    }     
    pwr = cal_power(iodata);
    return (pwr);
}


int getLteLmsPk(struct lte_struct *pdev, uchar path)
{
    unsigned int ioaddr, iodata;
    int pwr;
    
    ioaddr = pdev->lte_pwr_base[path] + LTE_LMS_PK;
    iodata = FPGA_inl(ioaddr);
    pwr = cal_power(iodata);
    return (pwr);
}
int getLteAttPwr(struct lte_struct *pdev,uchar path)
{
    unsigned int ioaddr, iodata;
    int pwr;
    
    ioaddr = pdev->lte_pwr_base[path] + LTE_ATT_PWR;
    iodata = FPGA_inl(ioaddr);
    pwr = cal_power(iodata);
    return (pwr);
}
int getLteAttPk(struct lte_struct *pdev,uchar path)
{
    unsigned int ioaddr, iodata;
    int pwr;
    
    ioaddr = pdev->lte_pwr_base[path] + LTE_ATT_PK;
    iodata = FPGA_inl(ioaddr);
    pwr = cal_power(iodata);
    return (pwr);
}
int getTrsUsrTotPwr(struct lte_struct *pdev, uchar path)
{

    unsigned int        ioaddr, iodata=0;
    int                 pwr;
    int                 ch; 
    
    //pthread_mutex_lock(&mutex_lock);
    ioaddr = pdev->lte_pwr_base[path] + LTE_LIM_PWR;
    iodata += FPGA_inl(ioaddr);            

    //pthread_mutex_unlock(&mutex_lock);
    pwr = cal_power(iodata);
    return (pwr);
}

int getLteDlTotUsrPwr(uchar band)
{
    unsigned int        ioaddr, iodata;
    int                 pwr;
    int                 ch; 
    struct lte_struct   *pdev;
    
    if(band==0) { /*700MHz*/
        /*firstnet*/
        pdev=getLteDev(0,0);
        ioaddr = pdev->lte_pwr_base[DL] + LTE_LIM_PWR;
        iodata = FPGA_inl(ioaddr);
        
        pdev=getLteDev(0,0);
        if(isLteBandAlive(pdev)) {
            ioaddr = pdev->lte_pwr_base[DL] + LTE_LIM_PWR;
            iodata += FPGA_inl(ioaddr);        
        }
        
        /*ps700*/
        pdev=getLteDev(0,0);
        ioaddr = pdev->lte_pwr_base[DL] + LTE_LIM_PWR;
        iodata += FPGA_inl(ioaddr);            
    }
    else {
        /*ps800*/
        pdev=getLteDev(0,0);
        ioaddr = pdev->lte_pwr_base[DL] + LTE_LIM_PWR;
        iodata = FPGA_inl(ioaddr);            
    }
    pwr = cal_power(iodata);
    return (pwr);
}

int getLteUlTotUsrPwr(uchar band)
{
    unsigned int        ioaddr, iodata;
    int                 pwr;
    int                 ch; 
    struct lte_struct   *pdev;
    
    /*firstnet*/
    pdev=getLteDev(0,0);
    ioaddr = pdev->lte_pwr_base[UL] + LTE_LIM_PWR;
    iodata = FPGA_inl(ioaddr);
    
    pdev=getLteDev(0,0);
    if(isLteBandAlive(pdev)) {
        ioaddr = pdev->lte_pwr_base[UL] + LTE_LIM_PWR;
        iodata += FPGA_inl(ioaddr);        
    }
    
    /*ps700*/
    pdev=getLteDev(0,0);
    ioaddr = pdev->lte_pwr_base[UL] + LTE_LIM_PWR;
    iodata += FPGA_inl(ioaddr);            
    /*ps800*/
    pdev=getLteDev(0,0);
    ioaddr = pdev->lte_pwr_base[UL] + LTE_LIM_PWR;
    iodata += FPGA_inl(ioaddr);            
    pwr = cal_power(iodata);
    return (pwr);
}

int getLteUsrPk(struct lte_struct *pdev, uchar path)
{
    unsigned int ioaddr, iodata;
    int pwr;
    
    ioaddr = pdev->lte_pwr_base[path] + LTE_LIM_PK;
    iodata = FPGA_inl(ioaddr);
    pwr = cal_power(iodata);
    return (pwr);
}
int getLteAlcPwr(struct lte_struct *pdev, uchar path)
{
    unsigned int ioaddr, iodata;
    int pwr;
    
    ioaddr = pdev->lte_pwr_base[path] + LTE_ALC_PWR;
    iodata = FPGA_inl(ioaddr);
    pwr = cal_power(iodata);
    return (pwr);
}
int getLteAlcPk(struct lte_struct *pdev, uchar path)
{
    unsigned int ioaddr, iodata;
    int pwr;
    
    ioaddr = pdev->lte_pwr_base[path] + LTE_ALC_PK;
    iodata = FPGA_inl(ioaddr);
    pwr = cal_power(iodata);
    return (pwr);
}
int getLteLimPwr(struct lte_struct *pdev, uchar path)
{
    unsigned int ioaddr, iodata;
    int pwr;
    
    ioaddr = pdev->lte_pwr_base[path] + LTE_LIM_PWR;
    iodata = FPGA_inl(ioaddr);
    pwr = cal_power(iodata);
    return (pwr);
}

int getLteLimPk(struct lte_struct *pdev, uchar path)
{
    unsigned int ioaddr, iodata;
    int pwr;
    
    ioaddr = pdev->lte_pwr_base[path] + LTE_LIM_PK;
    iodata = FPGA_inl(ioaddr);
    pwr = cal_power(iodata);
    return (pwr);
}
int getLteAgcPwr(struct lte_struct *pdev, uchar path, uchar ch)
{
    unsigned int ioaddr, iodata;
    int pwr;
    
    ioaddr = pdev->lte_pwr_base[path] + LTE_AGC_PWR;
    iodata = FPGA_inl(ioaddr);
    pwr = cal_power(iodata);

    return (pwr);
}
int getLteAgcPk(struct lte_struct *pdev, uchar path)
{
    unsigned int ioaddr, iodata;
    int pwr;
    
    ioaddr = pdev->lte_pwr_base[path] + LTE_AGC_PK;
    iodata = FPGA_inl(ioaddr);
    pwr = cal_power(iodata);
    return (pwr);
}

/* getLteLmsTotal()
 * channel : 0 -> 4non�� ���� total lms power
 * channel : 1 -> CDMA Band�� ���� total lms power
 * channel : 2 -> LTE Band�� ���� total lms power
 */
int getLteLmsTotal(uchar path,uchar chan)
{
	struct lte_struct *pdev;
    unsigned int ioaddr, iodata;
    int i, pwr;

	if(chan == 0){
		for (i=0,iodata=0;i<4;i++) {
			pdev = getLteDev(0,i);
    		ioaddr = pdev->lte_pwr_base[path] + LTE_LMS_PWR;
    		iodata += FPGA_inl(ioaddr);
		}    
    	pwr = cal_power(iodata);
    	return (pwr);
    }  
   	else if(chan == 1){
		for (i=0,iodata=0;i<4;i++) {
			pdev = getLteDev(0,i);
			if(pdev->band_info.type =='p'){		
    			ioaddr = pdev->lte_pwr_base[path] + LTE_LMS_PWR;
    			iodata += FPGA_inl(ioaddr);
    		}
		}    
    	pwr = cal_power(iodata);
    	return (pwr);
    }  
   	else if(chan == 2){
		for (i=0,iodata=0;i<4;i++) {
			pdev = getLteDev(0,i);
			if(pdev->band_info.type =='l'){		
    			ioaddr = pdev->lte_pwr_base[path] + LTE_LMS_PWR;
    			iodata += FPGA_inl(ioaddr);
    		}
		}    
    	pwr = cal_power(iodata);
    	return (pwr);
    }  
    else
    	return 0;      
}

/* getLteUsrTotal()
 * channel : 0 -> 4non�� ���� total usr power
 * channel : 1 -> CDMA Band�� ���� total usr power
 * channel : 2 -> LTE Band�� ���� total usr power
 */
int getLteUsrTotal(uchar path,uchar chan)
{
	struct lte_struct *pdev;
    unsigned int ioaddr, iodata;
    int i, pwr;

	if(chan == 0){
		for (i=0,iodata=0;i<4;i++) {
			pdev = getLteDev(0,i);
    		ioaddr = pdev->lte_pwr_base[path] + LTE_LIM_PWR;
    		iodata += FPGA_inl(ioaddr);
		}    
    	pwr = cal_power(iodata);
    	return (pwr);
    }  
   	else if(chan == 1){
		for (i=0,iodata=0;i<4;i++) {
			pdev = getLteDev(0,i);
			if(pdev->band_info.type =='p'){		
    			ioaddr = pdev->lte_pwr_base[path] + LTE_LIM_PWR;
    			iodata += FPGA_inl(ioaddr);
    		}
		}    
    	pwr = cal_power(iodata);
    	return (pwr);
    }  
   	else if(chan == 2){
		for (i=0,iodata=0;i<4;i++) {
			pdev = getLteDev(0,i);
			if(pdev->band_info.type =='l'){				
    			ioaddr = pdev->lte_pwr_base[path] + LTE_LIM_PWR;
    			iodata += FPGA_inl(ioaddr);
    		}
		}    
    	pwr = cal_power(iodata);
    	return (pwr);
    }  
    else
    	return 0;      
}

/* getLteAgcTotal()
 * channel : 0 -> 4non�� ���� total Iso
 * channel : 1 -> CDMA Band�� ���� total Iso
 * channel : 2 -> LTE Band�� ���� total Iso
 */
int getLteIsoTotal(uchar path,uchar chan)
{
	struct lte_struct *pdev;
    unsigned int ioaddr;
    unsigned int man,lms;
    int i, iso;

	//for (i=0,man=0,lms=0;i<4;i++) {
	//	pdev = getLteDev(0,i);
    //	ioaddr = pdev->lte_pwr_base[path] + LTE_AGC_PWR;
    //	man += FPGA_inl(ioaddr);
    //	ioaddr = pdev->lte_pwr_base[path] + LTE_LMS_PWR;
   	//	lms += FPGA_inl(ioaddr);
	//}    
    //iso = cal_iso(man, lms);
    return (iso);
}
int getLteAdcPwr(uchar path)
{
	struct lte_struct 	*pdev;
    unsigned int ioaddr, iodata;
    int pwr;
    
	/* Total Power Input�� SB0���� ����. */
	pdev = getLteDev(0,0);

    ioaddr = pdev->lte_reg_base[path] + LTE_ADC_PWR;
    iodata = FPGA_inl(ioaddr);
    pwr = cal_power(iodata);
    return (pwr);
}
int getLteOutBandPwr(uchar path)
{
	struct lte_struct *pdev;
    unsigned int ioaddr, iodata;
    int i, pwr;

	pdev = getLteDev(0,2);
    ioaddr = pdev->lte_reg_base[path] + LTE_ADC_PWR;
    iodata = FPGA_inl(ioaddr);

	for (i=0;i<3;i++) {
		pdev = getLteDev(0,i);
    	ioaddr = pdev->lte_pwr_base[path] + LTE_LMS_PWR;
    	iodata -= FPGA_inl(ioaddr);
	}    
    pwr = cal_power(iodata);
    return (pwr);
}

void setLteDacOnOff(struct lte_struct *pdev,uchar path, uchar onoff)
{
    unsigned int iodata;
    unsigned int ioaddr;
    
    ioaddr = pdev->lte_reg_base[path] + LTE_CONFIG1;
    
    iodata = FPGA_inw(ioaddr);
	iodata = (onoff == 0) ? (iodata & ~DAC_ON) : (iodata | DAC_ON);
    FPGA_outw(ioaddr,iodata);
}
unsigned char getLteDacOnOff(struct lte_struct *pdev, uchar path)
{
    unsigned int iodata;
    unsigned int ioaddr;
    
    ioaddr = pdev->lte_reg_base[path] + LTE_CONFIG1;

    iodata = FPGA_inw(ioaddr);
	return (iodata & DAC_ON) ? 1:0;
}

/* getLteNumbTap() 
 * A_REG3[ 4: 0] : UNIT_TAP
 * A_REG3[ 9: 5] : NUMB_TAP
 * A_REG3[15:10] : OFFSET
 */
unsigned int getLteUnitTap(struct lte_struct *pdev)
{
    unsigned int ioaddr, iodata;
    
    ioaddr = pdev->lte_reg_base[DL] + LTE_CONFIG3;
    iodata = FPGA_inw(ioaddr);
    iodata = ((iodata >> 0) & 0x1f);
    if (!iodata) 
    	iodata = 32;
    return (iodata);
}
unsigned int getLteNumbTap(struct lte_struct *pdev)
{
    unsigned int ioaddr, iodata;
    
    ioaddr = pdev->lte_reg_base[DL] + LTE_CONFIG3;
    iodata = FPGA_inw(ioaddr);
    iodata = ((iodata >> 5) & 0x3f);
    return (iodata);
}
unsigned int getLteOffset(struct lte_struct *pdev)
{
    unsigned int ioaddr, iodata;
    
    ioaddr = pdev->lte_reg_base[DL] + LTE_CONFIG3;
    iodata = FPGA_inw(ioaddr);
    iodata = ((iodata >> 11) & 0x1f);
    if (!iodata) 
    	iodata = 32;
    return (iodata);
}
unsigned int getLteNumbFa(struct lte_struct *pdev)
{
    unsigned int ioaddr, iodata;
    
    ioaddr = pdev->lte_reg_base[DL] + LTE_CONFIG3;
    iodata = FPGA_inw(ioaddr);
    iodata = ((iodata >> 12) & 0xf);
    return (iodata);
}
unsigned int getLpcOffset(struct lte_struct *pdev)
{
    unsigned int ioaddr, iodata;
    
    ioaddr = pdev->lte_reg_base[UL] + LTE_CONFIG3;
    iodata = FPGA_inw(ioaddr);
    iodata = ((iodata >> 11) & 0x1f);
    return (iodata);
}
unsigned int getLpcUnitTap(struct lte_struct *pdev)
{
    unsigned int ioaddr, iodata;
    
    ioaddr = pdev->lte_reg_base[UL] + LTE_CONFIG3;
    iodata = FPGA_inw(ioaddr);
    iodata = ((iodata >> 0) & 0x1f);
    return (iodata);
}
unsigned int getLpcNumbTap(struct lte_struct *pdev)
{
    unsigned int ioaddr, iodata;
    
    ioaddr = pdev->lte_reg_base[UL] + LTE_CONFIG3;
    iodata = FPGA_inw(ioaddr);
    iodata = ((iodata >> 5) & 0x3f);
    return (iodata);
}

void setLteDelay1(struct lte_struct *pdev, unsigned int delay)
{
    unsigned int 		ioaddr, iodata;
 
    ioaddr = pdev->lte_reg_base[DL] + LTE_DELAY1;
    iodata = FPGA_inw(ioaddr);
    iodata = (iodata & ~0xff);
    iodata |= delay;
    FPGA_outw(ioaddr,iodata);
}
void setLteDelay2(struct lte_struct *pdev, unsigned int delay)
{
    unsigned int 		ioaddr, iodata;
    
   	ioaddr = pdev->lte_reg_base[DL] + LTE_DELAY2;
    iodata = FPGA_inw(ioaddr);
    iodata = (iodata & ~0xff);
    iodata |= delay;
    FPGA_outw(ioaddr,iodata);
}
unsigned int getLteDelay1(struct lte_struct *pdev)
{
    unsigned int 		ioaddr, iodata;
    
    ioaddr = pdev->lte_reg_base[DL] + LTE_DELAY1;
    iodata = FPGA_inl(ioaddr);
    iodata = (iodata & 0xff);
    return (iodata);
}
unsigned int getLteDelay2(struct lte_struct *pdev)
{
    unsigned int 		ioaddr, iodata;

    ioaddr = pdev->lte_reg_base[DL] + LTE_DELAY2;
    iodata = FPGA_inl(ioaddr);
    iodata = (iodata & 0xff);
    return (iodata);
}
void setLteLoop1OnOff(uchar val)
{
	ushort	iodata;
	
	iodata = *(ushort *)(0x6c078000);
	iodata = (val) ? (iodata | 0x4) : (iodata & ~0x4);
	*(ushort *)(0x6c078000) = iodata;
}
void setLteLoop2OnOff(uchar val)
{
	ushort	iodata;
	
	iodata = *(ushort *)(0x6c078000);
	iodata = (val) ? (iodata | 0x8) : (iodata & ~0x8);
	*(ushort *)(0x6c078000) = iodata;
}
void setAdcPsc(void)
{
	struct lte_struct 	*pdev;
    unsigned int 		ioaddr;
    unsigned int 		i,iodata;

	pdev = getLteDev(0,2);
    
   	ioaddr = pdev->lte_reg_base[DL] + LTE_CONFIG2;
    iodata = FPGA_inw(ioaddr);
    iodata &= ~0x1;
    FPGA_outw(ioaddr,iodata);
    iodata |= 0x1;
    FPGA_outw(ioaddr,iodata);
    for(i=0;i<100;i++) {
    	iodata = FPGA_inw(ioaddr);
    	if (iodata & 0x2) {
    		break;
    	}
    }
}

void clrLteAlarm(struct lte_struct *pdev, uchar path)
{
    unsigned int ioaddr, iodata;
    
    ioaddr = pdev->lte_reg_base[path] + LTE_CONFIG2;
    iodata = FPGA_inw(ioaddr);
    iodata = (iodata & 0xf);
    FPGA_outw(ioaddr,iodata);
}

unsigned int getLteAlarm(struct lte_struct *pdev, uchar path)
{
    unsigned int ioaddr, iodata;
    
    ioaddr = pdev->lte_reg_base[path] + LTE_CONFIG2;
    iodata = FPGA_inw(ioaddr);
    iodata = (iodata & 0xf);
    return (iodata);
}
void setLteFirType(struct lte_struct *pdev, unsigned short type)
{
    unsigned int ctrl;
    unsigned int ioaddr;
    
    ioaddr = pdev->lte_reg_base[DL] + LTE_CONFIG2;
    ctrl = FPGA_inw(ioaddr);
    ctrl &= ~0x0F00;
	ctrl = (type == 1) ? (ctrl | 0x0100) : (ctrl | 0x0000);
	ctrl = (type == 2) ? (ctrl | 0x0200) : (ctrl | 0x0000);
	ctrl = (type == 3) ? (ctrl | 0x0300) : (ctrl | 0x0000);
	ctrl = (type == 4) ? (ctrl | 0x0400) : (ctrl | 0x0000);
    
    FPGA_outw(ioaddr,ctrl);
}
int getLteFirType(struct lte_struct *pdev, int *type)
{
    unsigned short ctrl;
    unsigned int ioaddr;
    
    ioaddr = pdev->lte_reg_base[DL] + LTE_CONFIG2;
    ctrl = FPGA_inw(ioaddr);
    ctrl = (ctrl >> 8) & 0x0F;
	
    if (type) {
    	*type = (int)ctrl;
    }
    return (int)ctrl;
}
void setNcoType(struct lte_struct *pdev, unsigned char type)
{
    unsigned int ctrl;
    unsigned int ioaddr;
    
    ioaddr = pdev->lte_reg_base[DL] + LTE_CONFIG1;
    ctrl = FPGA_inw(ioaddr);
    ctrl &= ~0xF800;
	ctrl |= (type << 11);
    
    FPGA_outw(ioaddr,ctrl);
}
int getNcoType(struct lte_struct *pdev)
{
    unsigned int ioaddr, iodata;
    
    ioaddr = pdev->lte_reg_base[DL] + LTE_CONFIG1;
    iodata = FPGA_inw(ioaddr);
    iodata = (iodata >> 11) & 0x1f;
    return (iodata);
}

#define	DL_FC	0
/*----------------------------------------------------------------------
 *	setLteFcoType()
 * 	Description : 
 * 		 SB21/NB21 FCO Range : -7.9M ~ +7.9M
 * 	Return      : 
 *---------------------------------------------------------------------*/
#define PI   3.1415926535897932

#define TAPS 			1536
#define fs 				(double)(30.72)
#define SECOND_MUL 		(double)360.0/fs		/* 360/fs */

void setLteNco(struct lte_struct *pdev, uchar path, int set)
{
	short			i;
    unsigned int 	iodata;
    unsigned int 	ioaddr;

	if (pdev->band_info.type == 'p') {
        printf("path:%d set:0x%08x \n",path,set);
    	ioaddr = pdev->lte_reg_base[path] + LTE_IF_NCO;

    	FPGA_outl(ioaddr,set);

    	ioaddr = pdev->lte_reg_base[DL] + LTE_IF_NCO;
    	iodata = FPGA_inl(ioaddr);
    	iodata &= ~0x40000000;
    	FPGA_outl(ioaddr,iodata);
    	iodata |= 0x40000000;
    	FPGA_outl(ioaddr,iodata);
    	iodata = FPGA_inl(ioaddr);
    	for(i=0;i<200;i++) {
    		if (iodata & 0x80000000) {
    			break;
    		}
    	}
    	if (i==32) 
    		printf("Failed!!\n");

    }

}
void setLteFcoType(struct lte_struct *pdev, int set)
{
	int				x;
	short			i,q;
	double			fc;
	double 			ctime=0;                 
    unsigned int 	iodata;
    unsigned int 	ioaddr;

	/* Block Memory Type : LTE, Fs=30.72M */
    ioaddr = pdev->lte_nco_base;
    
	fc = (double)set/100.0f;
	ctime = (double)(fc * SECOND_MUL);
	for(x=0;x<TAPS;x++) {
		i = (short)(+cos((ctime*x)*PI/180)*32767);
		q = (short)(-sin((ctime*x)*PI/180)*32767);
    	iodata = (i & 0xffff);
    	iodata|= (q & 0xffff)<<16;
    	FPGA_outl(ioaddr+x*4,iodata);
    	//printf("0x%08X\n", iodata);
    }
}



/* 
 * loadLteInfo()
 * Filesystem
 */
int loadLteInfo(struct lte_struct *pdev)
{
	int						i,j,fd;
	struct lte_info 		pinfo;
	char					fname[128];

	memset((void *)fname, 0, sizeof(fname));
	sprintf(fname, "/firmware/data/%s", pdev->lte_name);
	fd = open(fname, O_RDONLY);

	if (fd > 0) {
		read(fd, (char *)&pinfo, sizeof(struct lte_info));
		close(fd);
	}
	else {
		printf("[load] failed to open %s\n",pdev->lte_name);
		return -1;
	}
	
    /* Load from File System */
    for(i=0; i<2; i++) {
		pdev->alc_onoff[i] 	= pinfo.alc_onoff[i];
		pdev->agc_onoff[i] 	= pinfo.agc_onoff[i];
		
		pdev->att_gain[i] 	= pinfo.att_gain[i];
		pdev->alc_setp[i] 	= pinfo.alc_setp[i];
		pdev->agc_setp[i] 	= pinfo.agc_setp[i];
		pdev->lim_setp[i] 	= pinfo.lim_setp[i];
		pdev->usr_gain[i] 	= pinfo.usr_gain[i];

//		printf("usr_gain [%d][%d]\n",i,pdev->usr_gain[i]);

	}
    pdev->delay1			= pinfo.delay1;
    pdev->delay2 			= pinfo.delay2;

    pdev->bwsel 			= pinfo.bwsel;    
    pdev->nco_type 			= pinfo.nco_type;
    pdev->fir_type 			= pinfo.fir_type;
    pdev->fco 				= pinfo.fco;
                        	
    pdev->dac_on 			= pinfo.dac_on;

    return (1);
}

/* 
 * saveIcsInfo()
 * Filesystem
 */
void saveLteInfo(struct lte_struct *pdev)
{
	int						i,j,fd;
	struct lte_info 		pinfo;
	char					fname[128];

	for(i=0; i<2; i++) {
		pinfo.alc_onoff[i] 		= pdev->alc_onoff[i];
		pinfo.agc_onoff[i] 		= pdev->agc_onoff[i];

		pinfo.att_gain[i] 		= pdev->att_gain[i];
		pinfo.alc_setp[i] 		= pdev->alc_setp[i];
		pinfo.agc_setp[i] 		= pdev->agc_setp[i];
		pinfo.lim_setp[i] 		= pdev->lim_setp[i];
		pinfo.usr_gain[i] 		= pdev->usr_gain[i]; 
	}
    pinfo.delay1				= pdev->delay1;
    pinfo.delay2 				= pdev->delay2;

    pinfo.bwsel 				= pdev->bwsel;    
    pinfo.nco_type 				= pdev->nco_type;
    pinfo.fir_type 				= pdev->fir_type;
    pinfo.fco 					= pdev->fco;                            	
    pinfo.dac_on 				= pdev->dac_on;


    /* Store To File System */
	memset((void *)fname, 0, sizeof(fname));
	sprintf(fname, "/firmware/data/%s", pdev->lte_name);

	/* Store To File System */
	fd = open(fname, O_WRONLY | O_SYNC | O_CREAT, 777);

	if (0 < fd) {
		write(fd, (char *)&pinfo, sizeof(struct lte_info));
	}
	else {
		printf("[save] %s open file fail\n",pdev->lte_name);
	}
	close(fd);
	
}

/* 
 * saveLteInfoDef()
 * Filesystem
 */
void saveLteInfoDef(struct lte_struct *pdev)
{
	int p;
	for(p=0; p<2; p++) {  
		pdev->alc_onoff[p] 		= 1;
		pdev->agc_onoff[p] 		= 1;
		pdev->att_gain[p] 		= 0;
		pdev->alc_setp[p] 		= -2000;
		pdev->agc_setp[p] 		= -3000;
		pdev->lim_setp[p] 		= -1800;
		pdev->usr_gain[p] 		=  0;
	}	
    pdev->delay1				=  40;
    pdev->delay2 				=  2;
    
    pdev->bwsel 				= 1;                            	
    pdev->nco_type 				= 4;
    pdev->fir_type 				= 3;
    pdev->fco 					= DL_FC;
    pdev->dac_on 				= 1;

	saveLteInfo(pdev);
}

///* */
//void setLedRank(unsigned short rank)
//{
//	struct ics_struct	*pdev;
//    unsigned int 		iodata;
//    unsigned int 		ioaddr;
//
//	pdev = getIcsDev(0);
//	
//	ioaddr = pdev->ics_reg_base + LTE_CONFIG2;
//	iodata = FPGA_inw(ioaddr);
//	iodata &= ~0x7ff;
//	iodata |= (rank & 0x7ff);
//	iodata ^= 0x7ff;
//	FPGA_outw(ioaddr, iodata);
//}
#else
/////////////////////////////////////////////////////////////////////////
//	Public �Լ�
//	�Ʒ� �Լ����� Public���� ���� �͵��̱� ������ 
//	������ �Ǿ� ���� �ʴ��� Body�� �ݵ�� NULL�̶� �����Ǿ�� ��. 
/////////////////////////////////////////////////////////////////////////
//void setLteAlcSetp(struct lte_struct *pdev, short set)
//{
//	return;
//}
//void setLteAgcOnOff(struct lte_struct *pdev, int onoff)
//{
//	return;
//}
//void setLteAlcOnOff(struct lte_struct *pdev, int onoff)
//{
//	return;
//}
//void setLteAttGain(struct lte_struct *pdev,uchar path, short gain)
//{
//	return;
//}
//void setLteFaAlloc(struct lte_struct *pdev, unsigned short set)
//{
//	return;
//}
//void setLteOnOff(struct lte_struct *pdev, int onoff)
//{
//	return;
//}
void saveLteInfo(struct lte_struct *pdev)
{
}
//void confLteSleepOn(int sb, unsigned char sleep_on, short sleep_lvl, 
//					short dnc_gain, short dnc_gain_offset, short dnc_attn)
//{
//}
ushort getLteVersion(struct lte_struct *pdev)
{
	return (0);
}
//unsigned int getLteFaAlloc(struct lte_struct *pdev)
//{
//    return (0);
//}
#endif

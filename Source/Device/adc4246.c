#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/stat.h>
// #include <sys/unistd.h>
#include <linux/spi/spidev.h>
#include "genlib.h"
#include "stddefs.h"
#include "psa.h"
#include "fpga.h"

#include "adc_blk.h"
#include "adc4246.h"

#if 1
#define	ADC_CTL		0x0000
#define	ADC_DIN		0x000C
#define	ADC_DOUT	0x0010

#define	ADC_INIT	0x0010
#define	ADC_DONE	0x0200
#define	ADC_NWR		0x0400
#define	ADC_SEL		0xF000

/* ADS4246 I/F
 */
static int spiWriteAdcDev(ushort id, ushort addr, ushort data, int verbose)
{
    struct psa_struct 	*ppsa;
	unsigned int 		ctrl=0,i;

    ppsa = getPsaDev();

	ctrl = ((addr << 8) | data);
	FPGA_outw(ppsa->psa_reg_base + ADC_DIN, ctrl);
	ctrl = FPGA_inw(ppsa->psa_reg_base + ADC_CTL);
	ctrl &= ~ADC_SEL;
	ctrl |= (id << 12);
	ctrl &= ~ADC_INIT;
	FPGA_outw(ppsa->psa_reg_base + ADC_CTL, ctrl);
	for (i = 0;i < 16; i++) {										/* wait until ADC_DONE cleared */
		ctrl = FPGA_inw(ppsa->psa_reg_base + ADC_CTL);
		if (!(ctrl & ADC_DONE)) {
			break;
		}
	}
	if (i == 16) {
		printf("ADC_DONE is not cleared\n");
		return (-1);
	}

	ctrl &= ~ADC_SEL;
	ctrl |= (id << 12);
	ctrl |= ADC_INIT;
	ctrl &= ~ADC_NWR;
	FPGA_outw(ppsa->psa_reg_base + ADC_CTL, ctrl);
	for (i = 0;i < 16; i++) {
		ctrl = FPGA_inw(ppsa->psa_reg_base + ADC_CTL);
		if (ctrl & ADC_DONE) {
			break;
		}
	}
	ctrl &= ~ADC_INIT;
	FPGA_outw(ppsa->psa_reg_base + ADC_CTL, ctrl);
	if (i == 16) {
		printf("ADC Write Failed\n");
		return (-1);
	}
	
	if (verbose) {
		printf("ADC[%d] @0x%02x <- %02x\n",id, addr, data);
	}
	return (0);
}
static int spiReadAdcDev(ushort id, ushort addr)
{
	struct psa_struct 		*ppsa;
	unsigned int 			ctrl=0,i;
	unsigned int 			data = 0;

	spiWriteAdcDev(id, 0x00, 0x01,0);

    ppsa = getPsaDev();
	ctrl = (addr << 8);
	FPGA_outw(ppsa->psa_reg_base + ADC_DIN, ctrl);
	ctrl = FPGA_inw(ppsa->psa_reg_base + ADC_CTL);
	ctrl &= ~ADC_SEL;
	ctrl |= (id << 12);
	ctrl &= ~ADC_INIT;
	FPGA_outw(ppsa->psa_reg_base + ADC_CTL, ctrl);
	for (i = 0;i < 16; i++) {										/* wait until ADC_DONE cleared */
		ctrl = FPGA_inw(ppsa->psa_reg_base + ADC_CTL);
		if (!(ctrl & ADC_DONE)) {
			break;
		}
	}
	if (i == 16) {
		printf("ADC_DONE is not cleared\n");
		return (-1);
	}

	ctrl &= ~ADC_SEL;
	ctrl |= (id << 12);
	ctrl |= ADC_INIT;
	ctrl |= ADC_NWR;
	FPGA_outw(ppsa->psa_reg_base + ADC_CTL, ctrl);
	for (i = 0;i < 16; i++) {
		ctrl = FPGA_inw(ppsa->psa_reg_base + ADC_CTL);
		if (ctrl & ADC_DONE) {
			data = FPGA_inw(ppsa->psa_reg_base + ADC_DOUT);
			data = (data & 0xff);
			break;
		}
	}
	ctrl &= ~ADC_INIT;												//	
	FPGA_outw(ppsa->psa_reg_base + ADC_CTL, ctrl);
	spiWriteAdcDev(id, 0x00, 0x00, 0);
	if (i == 16) {
		printf("ADC Read Failed\n");
		return (-1);
	}

	return (int)data;
}

/*	cal_adc()
 * 	Analog ADCs
 *	id		: 0,1,2 -> ADC 0,1,2
 *	clkdiv	: "000"->Pin Control, "001"->div by 2, "010"->div by 3, "011"->div by 4
 *	outmode	: "000"->LVDS 3mA (Default), "001"->LVDS 2mA, "100"->LVCMOS
 *	format	: "000"->2��s Complement (Default), "010"->Gray Code, "100"->Offset Binary
 *	dco		: '1'->invert,'0'->normal
 *	dcodly	: '1'->invert,'0'->normal
 */
void cal_adc(struct adc_struct *padc)
{
}

static struct ads4246_struct ads4246[4];

static char gainA=ADC_GAIN_0_0;		//	UL
static char gainB=ADC_GAIN_0_0;		//	DL
static char freqA=1;
static char freqB=1;
static char format=0;
static char dco=0;
static char dcodly=16;

static void init_adc(struct adc_struct *padc, int verbose)
{
	struct ads4246_struct	*pdev;
	
	pdev = (struct ads4246_struct *)padc->adc_type;

	pdev->REG00._bitval.READOUT					= 0;
	pdev->REG00._bitval.RESET					= 0;
	pdev->REG00._bitval.RSVD					= 0;
	spiWriteAdcDev(padc->adc_id, 0x00, pdev->REG00._intval, verbose);

	pdev->REG01._bitval.RSVD					= 0;
	pdev->REG01._bitval.LVDS_SWING				= 0;
	spiWriteAdcDev(padc->adc_id, 0x01, pdev->REG01._intval, verbose);
    
	pdev->REG02._bitval.RSVD					= 0;
	pdev->REG02._bitval.HIGH_PERF_MODE_3		= 1;
	pdev->REG02._bitval.RSVD2					= 0;
	spiWriteAdcDev(padc->adc_id, 0x02, pdev->REG02._intval, verbose);
    
	pdev->REG03._bitval.HIGH_PERF_MODE_1		= 1;
	pdev->REG03._bitval.HIGH_PERF_MODE_2		= 1;
	pdev->REG03._bitval.RSVD					= 0;
	spiWriteAdcDev(padc->adc_id, 0x03, pdev->REG03._intval, verbose);

	pdev->REG25._bitval.CH_A_TEST_PATTERNS		= 3;		/* 0->Normal, 1->All '0', 2->All '1', 3->Toggle, 5->Custom Pattern*/
	pdev->REG25._bitval.RSVD					= 0;
	pdev->REG25._bitval.CH_A_GAIN				= gainA;	/* "0000"-> 0dB, "0001"->0.5dB, */
	spiWriteAdcDev(padc->adc_id, 0x25, pdev->REG25._intval, verbose);

	pdev->REG29._bitval.RSVD					= 0;
	pdev->REG29._bitval.DATA_FORMAT				= format;	/* "00"->2's complement, "11"->Offset Binary */
	pdev->REG29._bitval.RSVD2					= 0;
	spiWriteAdcDev(padc->adc_id, 0x29, pdev->REG29._intval, verbose);

	pdev->REG2B._bitval.CH_B_TEST_PATTERNS		= 3;
	pdev->REG2B._bitval.RSVD					= 0;
	pdev->REG2B._bitval.CH_B_GAIN				= gainB;	/* "0000"-> 0dB, "0001"->0.5dB, */
	spiWriteAdcDev(padc->adc_id, 0x2B, pdev->REG2B._intval, verbose);

	pdev->REG3D._bitval.RSVD					= 0;
	pdev->REG3D._bitval.ENABLE_OFFSET_CORR		= 1;		/* This bit enables the offset correction. */
	pdev->REG3D._bitval.RSVD2					= 0;
	spiWriteAdcDev(padc->adc_id, 0x3D, pdev->REG3D._intval, verbose);

	pdev->REG3F._bitval.CUSTOM_PATTERN_D		= 0x2A;
	pdev->REG3F._bitval.RSVD					= 0;
	spiWriteAdcDev(padc->adc_id, 0x3F, pdev->REG3F._intval, verbose);
    
	pdev->REG40._bitval.CUSTOM_PATTERN_D		= 0xAA;
	spiWriteAdcDev(padc->adc_id, 0x40, pdev->REG40._intval, verbose);

	pdev->REG41._bitval.DIS_OBUF				= 0;
	pdev->REG41._bitval.RSVD					= 0;
	pdev->REG41._bitval.CMOS_CLKOUT_STRENGTH	= 0;
	pdev->REG41._bitval.LVDS_CMOS				= 0x2;		/* "00","01","10"->LVDS, "11"->CMOS */
	spiWriteAdcDev(padc->adc_id, 0x41, pdev->REG41._intval, verbose);

	pdev->REG42._bitval.RSVD					= 0;
	pdev->REG42._bitval.EN_DIGITAL				= 1;		/* 1 = All digital functions (such as test patterns, gain, and offset correction) enabled */
	pdev->REG42._bitval.CLKOUT_RISE_POSN		= 0;                                                                                      
	pdev->REG42._bitval.CLKOUT_FALL_POSN		= 0;
	spiWriteAdcDev(padc->adc_id, 0x42, pdev->REG42._intval, verbose);

	pdev->REG45._bitval.RSVD					= 0;
	pdev->REG45._bitval.PDN_GLOBAL				= 0;
	pdev->REG45._bitval.RSVD2					= 0;
	pdev->REG45._bitval.LVDS_DATA_STRENGTH		= 0;
	pdev->REG45._bitval.LVDS_CLKOUT_STRENGTH	= 0;
	pdev->REG45._bitval.STBY					= 0;
	spiWriteAdcDev(padc->adc_id, 0x45, pdev->REG45._intval, verbose);

	pdev->REG4A._bitval.HIGH_FREQ_MODE_CH_B	= freqB;
	pdev->REG4A._bitval.RSVD					= 0;
	spiWriteAdcDev(padc->adc_id, 0x4A, pdev->REG4A._intval, verbose);

	pdev->REG58._bitval.HIGH_FREQ_MODE_CH_A	= freqA;
	pdev->REG58._bitval.RSVD					= 0;
	spiWriteAdcDev(padc->adc_id, 0x58, pdev->REG58._intval, verbose);

	pdev->REGBF._bitval.RSVD					= 0;
	pdev->REGBF._bitval.CH_A_OFFSET_PEDESTAL	= 0;
	spiWriteAdcDev(padc->adc_id, 0xBF, pdev->REGBF._intval, verbose);

	pdev->REGC1._bitval.RSVD					= 0;
	pdev->REGC1._bitval.CH_B_OFFSET_PEDESTAL	= 0;
	spiWriteAdcDev(padc->adc_id, 0xC1, pdev->REGC1._intval, verbose);

	pdev->REGCF._bitval.RSVD					= 0;
	pdev->REGCF._bitval.OFFSET_CORR_TIME_CONSTANT	= 0;
	pdev->REGCF._bitval.RSVD2					= 0;
	pdev->REGCF._bitval.FREEZE_OFFSET_CORR	= 0;
	spiWriteAdcDev(padc->adc_id, 0xCF, pdev->REGCF._intval, verbose);

	pdev->REGEF._bitval.RSVD					= 0;
	pdev->REGEF._bitval.EN_LOW_SPEED_MODE		= 0;
	pdev->REGEF._bitval.RSVD2					= 0;
	spiWriteAdcDev(padc->adc_id, 0xEF, pdev->REGEF._intval, verbose);

	pdev->REGF1._bitval.EN_LVDS_SWING			= 0;
	pdev->REGF1._bitval.RSVD					= 0;
	spiWriteAdcDev(padc->adc_id, 0xF1, pdev->REGF1._intval, verbose);

	pdev->REGF2._bitval.RSVD					= 0;
	pdev->REGF2._bitval.LOW_SPEED_MODE_CH_A		= 0;
	pdev->REGF2._bitval.RSVD2					= 0;
	spiWriteAdcDev(padc->adc_id, 0xF2, pdev->REGF2._intval, verbose);

	pdev->REGD5._bitval.RSVD					= 0;
	pdev->REGD5._bitval.HIGH_PERF_MODE_5		= 1;
	pdev->REGD5._bitval.HIGH_PERF_MODE_4		= 1;
	pdev->REGD5._bitval.RSVD2					= 0;
	spiWriteAdcDev(padc->adc_id, 0xD5, pdev->REGD5._intval, verbose);

	pdev->REGD7._bitval.RSVD					= 0;
	pdev->REGD7._bitval.HIGH_PERF_MODE_7		= 1;
	pdev->REGD7._bitval.HIGH_PERF_MODE_6		= 1;
	pdev->REGD7._bitval.RSVD2					= 0;
	spiWriteAdcDev(padc->adc_id, 0xD7, pdev->REGD7._intval, verbose);

	pdev->REGDB._bitval.LOW_SPEED_MODE_CH_B		= 0;
	pdev->REGDB._bitval.RSVD					= 0;
	pdev->REGDB._bitval.HIGH_PERF_MODE_8		= 1;
	pdev->REGDB._bitval.RSVD2					= 0;
	spiWriteAdcDev(padc->adc_id, 0xDB, pdev->REGDB._intval, verbose);
}

static void setAdcPwrDown(uchar id, uchar pd)
{
	ads4246[id].REG45._bitval.RSVD					= 0;
	ads4246[id].REG45._bitval.PDN_GLOBAL			= pd;
	ads4246[id].REG45._bitval.RSVD2					= 0;
	ads4246[id].REG45._bitval.LVDS_DATA_STRENGTH	= 0;
	ads4246[id].REG45._bitval.LVDS_CLKOUT_STRENGTH	= 0;
	ads4246[id].REG45._bitval.STBY					= 0;
	spiWriteAdcDev(id, 0x45, ads4246[id].REG45._intval,0);
}
static void setAdcOutMode(uchar id, uchar outmode)
{
	ads4246[id].REG25._bitval.CH_A_TEST_PATTERNS	= 0;			/* 0->Normal, 1->All '0', 2->All '1', 3->Toggle, 5->Custom Pattern*/
	ads4246[id].REG25._bitval.RSVD					= 0;
	ads4246[id].REG25._bitval.CH_A_GAIN				= gainA;		/* "0000"-> 0dB, "0001"->0.5dB, */
	spiWriteAdcDev(id, 0x25, ads4246[id].REG25._intval,0);

	ads4246[id].REG2B._bitval.CH_B_TEST_PATTERNS	= 0;
	ads4246[id].REG2B._bitval.RSVD					= 0;
	ads4246[id].REG2B._bitval.CH_B_GAIN				= gainB;		/* "0000"-> 0dB, "0001"->0.5dB, */
	spiWriteAdcDev(id, 0x2B, ads4246[id].REG2B._intval,0);
}

#define	DCB_ON		0x0400
#define	PS_INIT		0x0001
#define	PS_INC		0x0002
#define	PS_DONE		0x0004

static int			psc[2] = {0x0000, 0x0000, 0x0000, 0x0000};

static int setClkPsc(struct adc_struct *padc, uchar inc, short adc[4])
{
	struct psa_struct 	*ppsa;
    unsigned int 		ioaddr;
    unsigned int 		i,iodata;

	ppsa = getPsaDev();
	if (padc->adc_id == 0) {
		ioaddr = ppsa->psa_reg_base + 0x2;
	}
	else if (padc->adc_id == 1) {
		ioaddr = ppsa->psa_reg_base + 0x4;
	}
	
	if (inc) {
    	iodata = FPGA_inw(ioaddr);
    	/* PS_INIT */
    	iodata &= ~PS_INIT;
    	FPGA_outw(ioaddr,iodata);
    	iodata |= PS_INIT;
    	iodata |= PS_INC;
    	FPGA_outw(ioaddr,iodata);
    	/* PS_DONE */
    	for(i=0;i<16;i++) {
    		iodata = FPGA_inw(ioaddr);
    		if (iodata & PS_DONE) {
    			break;
    		}
    	}
    	psc[padc->adc_id] += 1;
    }
    else {
    	iodata = FPGA_inw(ioaddr);
    	iodata &= ~PS_INIT;
    	FPGA_outw(ioaddr,iodata);
    	iodata |= PS_INIT;
    	iodata &= ~PS_INC;
    	FPGA_outw(ioaddr,iodata);
    	for(i=0;i<16;i++) {
    		iodata = FPGA_inw(ioaddr);
    		if (iodata & PS_DONE) {
    			break;
    		}
    	}
    	psc[padc->adc_id] -= 1;
    }
    if (adc != 0) {
    	adc[0] = FPGA_inw(ppsa->psa_reg_base+0x30+0x0);
    	adc[1] = FPGA_inw(ppsa->psa_reg_base+0x30+0x2);
    	adc[2] = FPGA_inw(ppsa->psa_reg_base+0x30+0x4);
    	adc[3] = FPGA_inw(ppsa->psa_reg_base+0x30+0x6);
    }
    return psc[padc->adc_id];
}
/* 0 0 1 1 */
/* 1 0 0 1 */
/* 1 1 0 0 */
/* 0 1 1 0 */
static ushort mask[2][2] = {
	{0xaaa8,0x5554},
	{0x5554,0xaaa8},
};

static void dcb_on(struct adc_struct *padc, int onoff)
{
	struct psa_struct 	*ppsa;
	unsigned int 		ctrl;

	ppsa = getPsaDev();
	if (padc->adc_id == 0) {
		ctrl = FPGA_inw(ppsa->psa_reg_base+0x2);
		ctrl = (onoff == 1) ? (ctrl | DCB_ON) : (ctrl & ~DCB_ON);
		FPGA_outw(ppsa->psa_reg_base + 0x2, ctrl);
	}
	else if (padc->adc_id == 1) {
		ctrl = FPGA_inw(ppsa->psa_reg_base+0x4);
		ctrl = (onoff == 1) ? (ctrl | DCB_ON) : (ctrl & ~DCB_ON);
		FPGA_outw(ppsa->psa_reg_base + 0x4, ctrl);
	}
}

/* ADC ä�� A�� 1/0 Toggle ����� ������ ��������, 
 * ä�� A�� All 0s, All 1s �� ������ ���ϸ�Ī �Ϸ��� �Ǵ���. 
 * LVDS �̸�, ���� ä�θ� �����ص� �ǰ�����, LVCMOS�̸� ��ä�� ��� �����ؾ� ��. 
 */
static int isPatternMatched(struct adc_struct *padc)
{
	struct psa_struct 	*ppsa;
	unsigned int 		pattern[2];
	int					i;

	ppsa = getPsaDev();
	for (i=0;i<32;i++) { 
		pattern[0] = FPGA_inl(ppsa->psa_reg_base+0x30);
		pattern[1] = FPGA_inl(ppsa->psa_reg_base+0x34);
		if (memcmp((void *)&pattern[0], (void *)&mask[0][0], 4) != 0 && 
			memcmp((void *)&pattern[0], (void *)&mask[1][0], 4) != 0) {
			/* Pattern1�� �ƴϰ�, Pattern2 �� �ƴϸ� ���� ��Ī �ȸ´� ������ ���� */
			//printf("%08x %08x \n",pattern[0],pattern[1]);
			return (0);
		}
	}
	//printf("pattern >> %04x%04x\n", pattern[0],pattern[1]);
	/* Pattern1,2 ���߿� �ϳ��� �¾Ƶ�, ���� ��Ī �� ������ ���� */

	return (1);
}

static int rxAdc(struct adc_struct *padc) 
{
	int		center=0;
	int		idx=0;
	int		start=0,end=0;
	int		timeout;
	int 	redge = 0, fedge=0;

	printf("rxAdc(%d)\n", padc->adc_id);
	if (isPatternMatched(padc)) {
		/*	1. 
		 *  2. 
		 *  3. 
		 */ 
		for (timeout=0;timeout<512;timeout++) { 
			idx = setClkPsc(padc,1,0);							// phase�� ������Ų��.
			if (isPatternMatched(padc)) {
				continue;
			}
			else {
				end = idx;
				break;
			}
		}
		if (timeout==512) {
			printf("+matched at every phase[%2d] !!\n", idx);
			end = idx;
		}
		else {
			setClkPsc(padc,0,0);								// 1 additional phase decreament.
		}

		for (timeout=0;timeout<512;timeout++) { 
			idx = setClkPsc(padc,0,0);							// phase�� ���ҽ�Ų��.
			if (isPatternMatched(padc)) {
				continue;
			}
			else {
				if (++redge==4) {
					start = idx;
					break;
				}
			}
			if (idx==0) {
				start = idx;
				break;
			}
		}
		center = (start + end)/2;
		printf("+ %3d<-->%3d<-->%3d\n",start,center,end);
		while (1) {
			if (center == idx) {
				break;
			}
			idx = setClkPsc(padc,1,0);
			printf("+");
		}
		printf("\n");
	}
	else {
		for (timeout=0;timeout<512;timeout++) { 
			idx = setClkPsc(padc,1,0);							// phase�� ������Ų��.
			if (!isPatternMatched(padc)) {
				redge = 0;
				continue;
			}
			else {
				if (++redge==4) {
					start = idx;
					break;
				}
			}
		}
		if (timeout==512) {
			printf("- err step1\n");
			return (0);
		}

		for (;timeout<512;timeout++) { 
			idx = setClkPsc(padc,1,0);							// phase�� ���ҽ�Ų��.
			if (isPatternMatched(padc)) {
				fedge = 0;
				continue;
			}
			else {
				if (++fedge==4) {
					end = idx;
					break;
				}
			}
		}
		if (timeout==512) {
			//printf("- err step2\n");
			//return (0);
			printf("-matched at the end of phase[%2d] !!\n", idx);
			end = idx;
		}
		center = (start + end)/2;
		printf("- %3d<-->%3d<-->%3d\n",start,center,end);
		while (1) {
			if (center == idx) {
				break;
			}
			idx = setClkPsc(padc,0,0);
			printf("-");
		}
		printf("\n");
	}
	
	setAdcOutMode(padc->adc_id,0);
	dcb_on(padc,1);

	return (1);
}

static void showRegInfo(struct adc_struct *padc)
{
	int i,j,data;
	
	printf("[%s]\n", padc->adc_name);
	printf("%7s"," ");
	for (i=0;i<16;i++) {
		printf("%02x ",i);
	}
	printf("\n");
    for (i=0;i<16;i++) {
   		printf("0x%04x:", i*16);
   		for (j=0;j<16;j++) {
   			//if ((i*16+j)==0) {
   			//	printf("xx ");
   			//}
   			//else {
   				data = spiReadAdcDev(padc->adc_id, i*16+j);
   				if (data == -1) {
   					return;
   				}
   				printf("%02x ", data);
   			//}
   		}
		printf("\n");
    }
	printf("\n");
}
static void showAdcInfo(struct adc_struct *padc)
{
}

//void init_ads4246(struct adc_struct *padc)
int init_ads4246(struct adc_struct *padc)
{
	int status = 1;
	padc->init_adc = (void(*)())init_adc;
    padc->setClkPsc = (int(*)())setClkPsc;
    padc->showRegInfo = (void(*)())showRegInfo;
    padc->showAdcInfo = (void(*)())showAdcInfo;
    padc->rxAdc = (int(*)())rxAdc;

	padc->adc_type = (void *)&ads4246[padc->adc_id];
    
	cal_adc(padc);
    init_adc(padc,0);
    status = rxAdc(padc);
	showRegInfo(padc);
    showAdcInfo(padc);
	return status;
};

#endif

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/stat.h>
//#include <sys/unistd.h>
#include <linux/spi/spidev.h>
#include "genlib.h"

//#include "config.h"
#include "stddefs.h"
#include "fpga.h"
#include "cli.h"

#include "clk_blk.h"
#include "lmk0490x.h"
#include "psa.h"

/************************************************************************** 
 *	LMK0480x ���� �Լ�
 *
 **************************************************************************/
static struct lmk0490x_struct 	lmk0480x;

#define	LMK_CTL		0x0000
#define	LMK_STAT	0x0002
#define	LMK_RESET	0x0004
#define	LMK_DIN		0x000C
#define	LMK_DOUT	0x0010

#define	LMK_INIT	0x0040
#define	LMK_DONE	0x0800
#define	LMK_NWR		0x0400
#define	LMK_SYNC	0x2000
#define	LMK_LOCK	0x8000

static int spiWriteClkDev(unsigned int val, int verbose, uchar special)
{
	int					i;
	unsigned int 		ctrl;
    struct psa_struct 	*ppsa;
	
    ppsa = getPsaDev();
	ctrl = FPGA_inw(ppsa->psa_reg_base + LMK_CTL);
	ctrl &= ~LMK_INIT;
	FPGA_outw(ppsa->psa_reg_base + LMK_CTL, ctrl);
	FPGA_outl(ppsa->psa_reg_base + LMK_DIN, val);
	ctrl &= ~LMK_NWR;
	ctrl |= LMK_INIT;
	FPGA_outl(ppsa->psa_reg_base + LMK_CTL, ctrl);
	for (i = 0; i < 16; i++) {
		ctrl = FPGA_inl(ppsa->psa_reg_base + LMK_CTL);
		if (ctrl & LMK_DONE) {
			break;
		}
	}
	ctrl &= ~LMK_INIT;
	FPGA_outw(ppsa->psa_reg_base + LMK_CTL, ctrl);
	if (i == 16) {
		printf("LMK Write Failed\n");
		return (-1);
	}
	if (verbose) {
		printf("0x%02x:%08x\n",val&0x1f,val);
	}
	return (0);
}
static int spiReadClkDev(unsigned int addr)
{
	int						i;
	unsigned int 			ctrl;
	int 					data = 0;
    struct psa_struct 		*ppsa;

	lmk0480x.REG31._bitval.Address				= 0x1F;
	lmk0480x.REG31._bitval.uWire_LOCK			= 0x0;
	lmk0480x.REG31._bitval.RSVD1				= 0x0;
	lmk0480x.REG31._bitval.READBACK_ADDR		= addr;
	lmk0480x.REG31._bitval.READBACK_LE			= 0x0;
	lmk0480x.REG31._bitval.RSVD2				= 0x0;		/* 0x001F001F */

    ppsa = getPsaDev();
	ctrl = FPGA_inw(ppsa->psa_reg_base + LMK_CTL);
	ctrl &= ~LMK_INIT;
	FPGA_outw(ppsa->psa_reg_base + LMK_CTL, ctrl);
	FPGA_outl(ppsa->psa_reg_base + LMK_DIN, lmk0480x.REG31._intval);
	ctrl |= LMK_NWR;
	ctrl |= LMK_INIT;
	FPGA_outw(ppsa->psa_reg_base + LMK_CTL, ctrl);

	for (i = 0; i < 16; i++) {
		ctrl = FPGA_inw(ppsa->psa_reg_base + LMK_CTL);
		if (ctrl & LMK_DONE) {
			data = FPGA_inl(ppsa->psa_reg_base + LMK_DOUT);
			break;
		}
	}
	ctrl &= ~LMK_INIT;
	FPGA_outw(ppsa->psa_reg_base + LMK_CTL, ctrl);
	if (i == 16) {
		printf("LMK Read Failed\n");
		return (0);
	}

	return data;
}

int CLK_LOCKED(void)
{	
    struct psa_struct 		*ppsa;
	unsigned int 			ctrl,i;
	
    ppsa = getPsaDev();
	for (i = 0; i < 16; i++) {
		ctrl = FPGA_inw(ppsa->psa_reg_base + LMK_STAT);
		if (ctrl & LMK_LOCK) {
			break;
		}
	}
	if (i == 16) {
		return (-1);
	}
	return (1);
}

void reset_lmk(uchar onoff)
{
	if (onoff) {
		spiWriteClkDev(0x80160140,1,0);
	}
	else {
		spiWriteClkDev(0x00140280,1,0);
	}
}

static void showRegInfo(struct clk_struct *pclk)
{
	int i,j;
	
	printf("[%s]\n", pclk->clk_name);
	printf("%7s"," ");
	for (i=0;i<8;i++) {
		printf("%8x ",i);
	}
	printf("\n");
    for (i=0;i<4;i++) {
   		printf("0x%04x:", i*8);
   		for (j=0;j<8;j++) {
   			printf("%08x ", spiReadClkDev(i*8+j));
   		}
		printf("\n");
    }
	printf("\n");
}

static int init_clk(struct clk_struct *pclk, int verbose)
{
	struct lmk0490x_struct	*pdev;
    struct psa_struct 		*ppsa;
	static int 				init = 0;
	unsigned int 			ctrl;
	int						i;
	
	pdev = (struct lmk0490x_struct *)pclk->clk_type;

	spiWriteClkDev(0x80160200,0,0);
	spiWriteClkDev(0x00140200,0,0);
	spiWriteClkDev(0x00140041,0,0);
	spiWriteClkDev(0x00140802,0,0);
	spiWriteClkDev(0x00140103,0,0);
	spiWriteClkDev(0x00140104,0,0);
	spiWriteClkDev(0x00140105,0,0);
	spiWriteClkDev(0x04840006,0,0);
	spiWriteClkDev(0x01410007,0,0);
	spiWriteClkDev(0x04010008,0,0);
	spiWriteClkDev(0x55555549,0,0);
	spiWriteClkDev(0x9142410A,0,0);
	spiWriteClkDev(0x3400100B,0,0);
	spiWriteClkDev(0x138C006C,0,0);
	spiWriteClkDev(0x1303E02D,0,0);
	spiWriteClkDev(0x0200000E,0,0);
	spiWriteClkDev(0x8000800F,0,0);
	spiWriteClkDev(0xC1550410,0,0);
	spiWriteClkDev(0x000000D8,0,0);
	spiWriteClkDev(0x02C9C419,0,0);
	spiWriteClkDev(0xAFA8001A,0,0);
	spiWriteClkDev(0x18000F1B,0,0);
	spiWriteClkDev(0x00100F1C,0,0);
	spiWriteClkDev(0x0080029D,0,0);
	spiWriteClkDev(0x0200029E,0,0);
	spiWriteClkDev(0x001F001F,0,0);

	for (i=1024;i>0;i--) {
		if (CLK_LOCKED() == 1) {
			break;
		}
	}
	if (i <= 0) {
		printf("Clock Unlock  ......................................!!\n");
		return (-1);
	}

	// �Ʒ��� ���� SYNC ��ȣ�� �ǵ�� LMK���� VCO ����� ��� �ȳ����� ������ �ִ�. �Ϸ� ����. 
	//CLK_SYNC(0);
	//CLK_SYNC(1);

    ppsa = getPsaDev();
	ctrl = FPGA_inw(ppsa->psa_reg_base + LMK_RESET);
	ctrl &= ~0x8000;
	FPGA_outw(ppsa->psa_reg_base + LMK_RESET, ctrl);

	return (1);
}

void init_lmk0490x(struct clk_struct *pclk)
{
    pclk->init_clk = (void(*)())init_clk;
    pclk->showRegInfo = (void(*)())showRegInfo;
    pclk->spiWriteClkDev = (int(*)())spiWriteClkDev;
    pclk->spiReadClkDev = (int(*)())spiReadClkDev;
	pclk->clk_type = (void *)&lmk0480x;
    
    init_clk(pclk,0);
	showRegInfo(pclk);
};

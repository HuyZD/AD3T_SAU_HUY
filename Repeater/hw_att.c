#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/stat.h>

#include <math.h>
#include "config.h"
#include "genlib.h"
#include "repeater.h"
#include "tbl.h"
#include "fpga.h"
#include "psa.h"

#define	ATT_CTL			0x0000
#define	ATT_DIN			0x000C
#define	ATT_DOUT		0x0010
                    	
#define	ATT_INIT		0x0080
#define	ATT_DONE		0x0200
#define	ATT_NWR			0x0400
#define	ATT_SEL			0xF000

#define DL_ATT_REG 		0x0008//0x70008/4
#define UL_ATT_REG 		0x000C//0x7000C/4
#define ATT_CLK_0 		0x01	// DL
#define ATT_CLK_1 		0x02	// UL

#define ATT_DATA_0 		0x04	// DL
#define ATT_DATA_1 		0x08	// UL

#define ATT_EN0 		0x10	//800M DL
#define ATT_EN1 		0x20	//800M UL
#define ATT_EN2 		0x40	//1700M DL
#define ATT_EN3 		0x80	//1700M UL
#define ATT_EN4 		0x100   //2100M DL
#define ATT_EN5 		0x200   //2100M UL

#define DNC_ATT			0x0
#define UPC_ATT			0x1    


unsigned int 			tVirtAddr;
extern int 				CurrentBand;

#if INCLUDE_HW_ATT

static pthread_mutex_t mutex_lock;
static char *bandType[3] = {"800M","1.7G","2.1G"};
static char *pathType[2] = {"DL","UL"};


static int _confAttn(uchar band, uchar path, uchar att, int verbose)
{
	int 				i;
	char 				idx;
	static 	uchar		pre=255;
    struct psa_struct 	*ppsa;
	unsigned int 		ctrl;
	
//	if (pre == att) {
//		return;
//	}
	pre = att;

    ppsa = getPsaDev();
	
	/* idx
	 * 0 : 800M DL
	 * 1 : 800M UL
	 * 2 : 1.7G DL
	 * 3 : 1.7G UL
	 * 4 : 2.1G DL
	 * 5 : 2.1G UL
	 */
	idx = band*2+path;
	
//	pthread_mutex_lock(&mutex_lock);
//	pthread_mutex_unlock(&mutex_lock);

	FPGA_outw(ppsa->psa_reg_base + ATT_DIN, att);
	ctrl = FPGA_inw(ppsa->psa_reg_base + ATT_CTL);
	ctrl &= ~ATT_SEL;
	ctrl |= (idx << 12);
	ctrl |= ATT_INIT;
	FPGA_outw(ppsa->psa_reg_base + ATT_CTL, ctrl);
	for (i=0;i<16;i++) {
		ctrl = FPGA_inw(ppsa->psa_reg_base + ATT_CTL);
		if (ctrl & ATT_DONE) {
			break;
		}
	}
	ctrl &= ~ATT_INIT;
	FPGA_outw(ppsa->psa_reg_base + ATT_CTL, ctrl);
	if (i == 16) {
		printf("ATT Write Failed\n");
		return (-1);
	}
	if (verbose) {
//		printf("ATT[%d] <- %02x\n", idx, att);
//		printf("ATT[%s][%s] [%d] <- %02x\n",bandType[band],pathType[path],idx, att);
//		printf("ATT[%s][%s] [%d] <- %02d\n",bandType[band],pathType[path],idx, att);
	}

	return (0);
}

void setRfAttn(uchar band, uchar id, short att, uchar thru)
{
	int 			val;
	static	int		pre=0xffff;

	if (att <= 0)	att = 0;

	if (pre == att) {
		return;
	}

//	printf("setRfAttn[%d][%d]:[%d][%d]\n",band,id,pre,att);
	pre = att;

	if (!thru) {

	}
	else {
		val = att;
		val = val/50;
	}
	
	
	if (val > 63)
		val = 63;
	
	val &= 0x3f;

	_confAttn(band, id, (short)val, 1);
}


void confdlDncRfAttn_B18(uchar band, uchar id, short att, uchar thru)
{
	int 			val;
	static	int		pre=0xffff;

	if (att <= 0)	att = 0;

	if (pre == att) {
		return;
	}
	
//	printf("confdlDncRfAttn_B18[%d][%d]:[%d][%d]\n",band,id,pre,att);
	pre = att;

	if (!thru) {

	}
	else {
		val = att;
		val = val/50;
	}
	
	if (val > 63)
		val = 63;
	
	val &= 0x3f;

	_confAttn(band, id, (short)val, 1);
}



void confdlDncRfAttn_B3(uchar band, uchar id, short att, uchar thru)
{
	int 			val;
	static	int		pre=0xffff;


	if (att <= 0)	att = 0;

	if (pre == att) {
		return;
	}
	
//	printf("confdlDncRfAttn_B3[%d][%d]:[%d][%d]\n",band,id,pre,att);
	pre = att;

	if (!thru) {

	}
	else {
		val = att;
		val = val/50;
	}
	
	
	if (val > 63)
		val = 63;
	
	val &= 0x3f;

	_confAttn(band, id, (short)val, 1);
}



void confdlDncRfAttn_B1(uchar band, uchar id, short att, uchar thru)
{
	int 			val;
	static	int		pre=0xffff;

	if (att <= 0)	att = 0;

	if (pre == att) {
		return;
	}
	
//	printf("confdlDncRfAttn_B1[%d][%d]:[%d][%d]\n",band,id,pre,att);
	pre = att;

	if (!thru) {

	}
	else {
		val = att;
		val = val/50;
	}
	
	
	if (val > 63)
		val = 63;
	
	val &= 0x3f;

	_confAttn(band, id, (short)val, 1);
}


void confulDncRfAttn_B18(uchar band, uchar id, short att, uchar thru)
{
	int 			val;
	static	int		pre=0xffff;


	if (att <= 0)	att = 0;

	if (pre == att) {
		return;
	}
	
//	printf("confulDncRfAttn_B18[%d][%d]:[%d][%d]\n",band,id,pre,att);
	pre = att;

	if (!thru) {

	}
	else {
		val = att;
		val = val/50;
	}
	
	
	if (val > 63)
		val = 63;
	
	val &= 0x3f;

	_confAttn(band, id, (short)val, 1);
}

void confulDncRfAttn_B3(uchar band, uchar id, short att, uchar thru)
{
	int 			val;
	static	int		pre=0xffff;

	if (att <= 0)	att = 0;
	
	if (pre == att) {
		return;
	}
	
//	printf("confulDncRfAttn_B3[%d][%d]:[%d][%d]\n",band,id,pre,att);
	pre = att;

	if (!thru) {

	}
	else {
		val = att;
		val = val/50;
	}
	
	
	if (val > 63)
		val = 63;
	
	val &= 0x3f;

	_confAttn(band, id, (short)val, 1);
}



void confulDncRfAttn_B1(uchar band, uchar id, short att, uchar thru)
{
	int 			val;
	static	int		pre=0xffff;

	if (att <= 0)	att = 0;

	if (pre == att) {
		return;
	}
	
//	printf("confulDncRfAttn_B1[%d][%d]:[%d][%d]\n",band,id,pre,att);
	pre = att;

	if (!thru) {

	}
	else {
		val = att;
		val = val/50;
	}
	
	if (val > 63)
		val = 63;
	
	val &= 0x3f;

	_confAttn(band, id, (short)val, 1);
}


void confdlDncRfAttn(uchar band, uchar id, short att, uchar thru)
{
	if(band == B18)
	{
		confdlDncRfAttn_B18(band, id, att, 1);
	}
	else if(band == B3)
	{
		confdlDncRfAttn_B3(band, id, att, 1);
	}
	else if(band == B1)
	{
		confdlDncRfAttn_B1(band, id, att, 1);
	}
	
//	printf("confdlDncRfAttn[%d][%d]:[%d]\n",band,id,att);

}



void confulDncRfAttn(uchar band, uchar id, short att, uchar thru)
{
	if(band == B18)
	{
		confulDncRfAttn_B18(band, id, att, 1);
	}
	else if(band == B3)
	{
		confulDncRfAttn_B3(band, id, att, 1);
	}
	else if(band == B1)
	{
		confulDncRfAttn_B1(band, id, att, 1);
	}
//	printf("confulDncRfAttn[%d][%d]:[%d]\n",band,id,att);	
}
//===================================
//	Downlink Atten Control
//====================================


void init_att(void)
{
	int i;
	int 			val;
	val = 3000;
	_confAttn(B18, DL, val, 1);
	_confAttn(B18, UL, val, 1);

	_confAttn(B3, DL, val, 1);
	_confAttn(B3, UL, val, 1);

	_confAttn(B1, DL, val, 1);
	_confAttn(B1, UL, val, 1);
}

///////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////
char *AttHelp[] = {
    "Att",
    "-[v:] -[frduk]",
    "",
    "Options:",
    "-f forward path",
    "-r reverse path",
    "-d down converter",
    "-u up converter",
    "-k feedback",
    "-v value",
    "",
    "Operations:",
    "att -fd -v 60 set -> dl,down,30dB,attn",
    "att -ru -v 60 set -> ul,up,30dB,attn",
    "att save",
    "",
    "NOTE: none",
    0
};

int 
Att(int argc, char *argv[])
{
    char 					*arg1,*arg2;
    int 					opt;
	int 					val;
	int						downup=0,path=0;
	int						sel=0;
	struct repeater_struct 	*prpt;
	
    if (argc < 2) {
        printf("No arguments, exiting... use help\n");
        return(0);
    }

    while((opt=getopt(argc,argv,"v:dufr")) != -1) {
        switch (opt) {
            case 'd':					/* down */
				downup = 0;
                break;
            case 'u':					/* up  	*/
				downup = 1;
                break;
            case 'f':					/* foward */
				downup = 0;
                break;
            case 'r':					/* reverse*/
				downup = 1;
                break;
            case 'v':
            	val = (int)strtoul(optarg,0,0);
                break;
            default:
                return(0);
        }
    }

    prpt = getRptDev();
    
    arg1 = argv[optind];
    arg2 = argv[optind+1];
    
	if (strcmp(arg1, "band") == 0) {
        int tmpdev;
        if (argc == 3) {
            tmpdev = atoi(argv[2]);
			
            printf("tmpdev: %d\n",tmpdev);
            if (tmpdev < MAX_BAND) {
                CurrentBand = tmpdev;
			}
            printf("Subsequent rpt ops apply to Band[%s]\n",bandType[CurrentBand]);
        }
        else 
            printf("Current Band dev[%s]\n",bandType[CurrentBand]);
	}
    else if (strcmp(arg1, "set") == 0) {
		_confAttn(CurrentBand, downup, (short)val, 1);
	}

	return (0);
}

#else
/////////////////////////////////////////////////////////////////////////
//	Public �Լ�
//	�Ʒ� �Լ����� Public���� ���� �͵��̱� ������ 
//	������ �Ǿ� ���� �ʴ��� Body�� �ݵ�� NULL�̶� �����Ǿ�� ��. 
/////////////////////////////////////////////////////////////////////////
void init_att(void)
{
}

#endif

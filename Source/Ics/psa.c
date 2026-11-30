/*	psa.c
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <linux/spi/spidev.h>
#include "genlib.h"
#include "psa.h"
#include "fpga.h"
#include "repeater.h"


static ushort 	Ch =   0;
static ushort 	Xs =   0;
static ushort 	Xe = 1023;
extern struct repeater_struct *rpt_ptr;

struct psa_struct psa_dev;

struct psa_struct *getPsaDev(void)
{
	return (&psa_dev);
}

/* psaChpwr()
 * 
 */
short psaChpwr(ushort Xs, ushort Xe)
{
	unsigned short 	Xstart,Xend;
	unsigned int 	ioaddr,iodata;
	short			chpwr;
	short			i;
	
//	Xstart = Xs + 112;
//	Xend = Xe + 112;
	Xstart = Xs;
	Xend = Xe;
	
	ioaddr = psa_dev.psa_ram_base;
	for (i=Xstart,iodata=0;i<Xend;i++) {
		iodata += FPGA_inl(ioaddr + i*4);
	}
	chpwr = cal_power(iodata);
	chpwr += psa_dev.offset[Ch];
	return chpwr;
}

short psaPapr(void)
{
	unsigned int	ioaddr;
	int 			mean,peak;
	
	//ioaddr = psa_dev.psa_reg_base + PEAK_PWR;
	//peak = FPGA_inl(ioaddr);
	//ioaddr = psa_dev.psa_reg_base + MEAN_PWR;
	//mean = FPGA_inl(ioaddr);
	return (cal_papr(peak,mean));
}

int init_psa(void)
{
    struct psa_struct 	*pdev;

	pdev = getPsaDev();
	pdev->psa_reg_base = 0xF8000;
	pdev->psa_reg_size = 32;
	pdev->psa_ram_base = 0xF0000;
	pdev->psa_ram_size = 1024;
	
	////////////////// ���Ͽ��� �о�鿩�� �ϴ� �͵� //////////////////
	//if (loadPsaInfo(&psa_dev) < 0) {
	//	savePsaInfoDef(&psa_dev);
	//}
	return 0;
}

/* confPsaChpwr()
 * 1. Path     	: Tx/Rx
 * 2. Channel	: In/Out
 * 3. Xstart	: 
 * 4. Xend		: 
 */
void confPsaChpwr(unsigned char Channel, short Xstart, short Xend)
{
	unsigned int ioaddr,iodata;
	
	//if (Channel < 0 || Channel > MAX_PSA_CHAN)
	//	return;
	//if (Xstart < 0 || Xstart > 799)
	//	return;
	//if (Xend < 0 || Xend > 799 || Xend < Xstart)
	//	return;
	//	
	//Xs = Xstart;
	//Xe = Xend;
	Ch = Channel%16;
	ioaddr = psa_dev.psa_reg_base;
	iodata = FPGA_inl(ioaddr);
	iodata &= ~0xf;
	iodata |= Ch;
	FPGA_outl(ioaddr, iodata);
	//return 0;
}

int getPsa(char *buf)
{
// 	int				band;
// 	int				len=0;
// 	int				sa;
// 	int				i;
// //	unsigned short	swap;
// 	signed short	swap;
// 	unsigned int 	ioaddr,iodata;

// 	struct repeater_struct	    	*prpt;
// 	prpt = getRptDev();  

// 	memcpy((void *)&buf[len], &Ch, 1); len+=1;					/* Channel             	*/
// //	printf("Channel [%02x]\n", Ch);

// 	//swap = swap2(Fs);
// 	//memcpy((void *)&buf[len], (void *)&swap, 2); len+=2;		/* Fs : Sampling Rate	*/

// 	//swap = swap2(Xs);
// 	//memcpy((void *)&buf[len], (void *)&swap, 2); len+=2;		/* Xs					*/
//     //
// 	//swap = swap2(Xe);
// 	//memcpy((void *)&buf[len], (void *)&swap, 2); len+=2;		/* Xe					*/
	
// 	swap = swap2(psa_dev.offset[Ch]);
// //	swap = 0x0102;
// //	printf("offset [%d][%02x]\n", swap,swap);

// 	memcpy((void *)&buf[len], (void *)&swap, 2); len+=2;		/* Offset				*/
    
// //	swap = swap2(psaPapr());
// 	swap = prpt->papr_sts[Ch];;
// //	swap = 0x0304;
// 	memcpy((void *)&buf[len], (void *)&swap, 2); len+=2;		/* Papr					*/
// //	printf("papr_sts : %0d \n", swap);
// //	printf("papr_sts [%d][%02x]\n", swap,swap);

// //	swap = swap2(psaChpwr(Xs,Xe));
// 	swap = prpt->LmsPwr[0][Ch];;
// //	swap = 0x0506;
// 	memcpy((void *)&buf[len], (void *)&swap, 2); len+=2;		/* Channel Power		*/
// //	printf("LmsPwr : [%02x] \n", swap);
// //	printf("LmsPwr : %0d \n", swap);
// //	printf("LmsPwr [%d][%02x]\n", swap,swap);

	
// 	ioaddr = psa_dev.psa_ram_base;
// 	for (i=0;i<1024;i++) {
// 		iodata = FPGA_inl(ioaddr + i*4);		
// 		sa = cal_power(iodata);
// //		sa += psa_dev.offset[Ch];
// 		swap = swap2(sa);
// 		memcpy((void *)&buf[len], (void *)&swap, 2); len+=2;	/* SA Data				*/
// 	}
// 	return len;
}

#if 0
ioaddr = pdev->psa_ram_base;
for (i=0;i<1024;i++) {
	iodata = FPGA_inl(ioaddr + i*4);
	ival = cal_power(iodata);// - 5419 + offset;		/*20log(2^9)=54.185*/
	fval = abs(ival)%100;
	ival = ival/100;

	printf("%4d.%02d ",ival,fval);
}
#endif

static void showPsaReg(unsigned int reg_base, unsigned int reg_size)
{
    int i;
	
    for (i=0;i<reg_size;i++) {
    	if (i%16 == 0) {
    		printf("0x%05X: ", (reg_base+i*2));
    	}

	    printf("%04x ", FPGA_inw(reg_base+i*2));

    	if (i%16 == 15) {
    		printf("\n");
    	}
    }
}
static void showPsaRam(unsigned int ram_base, unsigned int ram_size)
{
    int i;
	
    for (i=0;i<ram_size;i++) {
    	if (i%8 == 0) {
    		printf("0x%08X: ", (ram_base+i*4));
    	}

	    printf("%08x ", FPGA_inl(ram_base+i*4));

    	if (i%8 == 7) {
    		printf("\n");
    	}
    }
}


int getPsaBW_Test(int _Band)
{
// 	float			psa[1024], psa_span;  
// 	float			Curr_LmsPwr;
// 	int 			Count = 0;
// 	float			BW = 0;
// 	float			BW_Cal = 0;
// 	float			Start_Freg = 0;
// 	float			Stop_Freg = 0;
	
// 	int 		lowCount = 0,midCount = 0,HighCount = 0;
// 	int 		Start_Val = 0;
// 	int 		Stop_Val = 0;
// 	int 		_10M_Val = 0;
// 	int 		_15M_Val = 0;
// 	int ival,fval;
//     int i;
// 	unsigned int ioaddr,iodata;

// 	struct psa_struct *pdev;
// 	struct repeater_struct	    	*prpt;
	
// 	prpt = getRptDev();  
// 	printf("0 tp\n");

// 	ioaddr = pdev->psa_ram_base;
// 	for (i=0;i<1024;i++) {
// 		iodata = FPGA_inl(ioaddr + i*4);
// 		ival = cal_power(iodata);// - 5419 + offset;		/*20log(2^9)=54.185*/
// 		fval = abs(ival)%100;
// 		ival = ival/100;
// 		psa[i] = ival;
// 		printf("%4d.%02d ",ival,fval);
// 	}
// 	printf("\n");
// 	printf("1 tp\n");

// 	Curr_LmsPwr = (float)(prpt->LmsPwr[0][0])/100.0;

// 	for(i=0; i<1024; i++) {
// 		if(psa[i] >  Curr_LmsPwr)
// 		{
// 			Count++;
// //			printf("[%d][%.01f]\n",i,psa[i]) ;
// 		}
// 	}
	
// 	Start_Val = 35*(1024/85);
// 	Stop_Val = 45*(1024/85);
// 	_10M_Val = 45*(1024/85);
// 	_15M_Val = 50*(1024/85);

// 	for(i=Start_Val; i<(Start_Val+20); i++) {
// 		if(psa[i] >  Curr_LmsPwr)
// 		{
// 			lowCount++;
// //			printf("[%d][%.01f]\n",i,psa[i]) ;
// 		}
// 	}
// 	for(i=(_10M_Val-20); i<_10M_Val; i++) {
// 		if(psa[i] >  Curr_LmsPwr)
// 		{
// 			midCount++;
// //			printf("[%d][%.01f]\n",i,psa[i]) ;
// 		}
// 	}

// 	for(i=(_15M_Val-20); i<_15M_Val; i++) {
// 		if(psa[i] >  Curr_LmsPwr)
// 		{
// 			HighCount++;
// //			printf("[%d][%.01f]\n",i,psa[i]) ;
// 		}
// 	}

// 	BW = ((85000000/1024)*Count)/1000000;
// 	BW_Cal = ((85000000/1024)*(Stop_Val - Start_Val))/1000000;
// 	Start_Freg = ((85000000/1024)*385)/1000000;
// 	Stop_Freg = ((85000000/1024)*572)/1000000;

// 	printf("LmsPwr [%.01f]: [%d][%d][%d][%d]> [%.01f][%.01f]:[%.01f][%.01f] \n", Curr_LmsPwr,Count,lowCount,midCount,HighCount,BW,BW_Cal,Start_Freg,Stop_Freg) ;
}


int getPsaBW(void)
{
// 	int 			band;
// 	int 			len=0;
// 	int 			sa;
// 	int 			i;
// 	signed short	swap;
// 	unsigned int	ioaddr,iodata;
// 	char buf[2048];  ///1500 
// 	float 					psa[1024], psa_span;  
// 	float			Curr_LmsPwr;
// 	int				Count = 0;
// 	float			BW = 0;

// 	struct repeater_struct			*prpt;
// 	prpt = getRptDev();  
	
// 	ioaddr = psa_dev.psa_ram_base;
// 	for (i=0;i<1024;i++) {
// 		iodata = FPGA_inl(ioaddr + i*4);		
// 		sa = cal_power(iodata);
// 		swap = swap2(sa);
// 		psa[i] = swap;
// 		len+=2;	/* SA Data				*/	
// //		memcpy((void *)&buf[len], (void *)&swap, 2); len+=2;	/* SA Data				*/

// //		printf("%x ",psa[i]);

	// }

#if 1
//	Curr_LmsPwr = (float)(prpt->LmsPwr[0][2])/100.0;
//	Curr_LmsPwr = (float)(psa_ch_pwr)/100.0;
// 	// Curr_LmsPwr = (float)(-6000)/100.0;

// //	printf("LmsPwr [%.01f] \n", Curr_LmsPwr) ;

// 	for(i=0; i<1024; i++) {
// 		if(psa[i] >  Curr_LmsPwr)
// 			Count++;
// //		printf("[%d][%.01f], ",i,psa[i]) ;
// 	}
// //	printf("\n") ;

// 	BW = ((100000000/1024)*Count)/1000000;
// 	printf("LmsPwr [%.01f] [%d]> [%.01f]\n", Curr_LmsPwr,Count,BW) ;
#endif
}


char *PsaHelp[] = {
    "Psa",
    "-[c:] -[v:] -[p:]",
    "",
    "Options:",
    "-c channel  specifiy fa 1 ~ 4",
    "-v value    specifiy value",
    "",
    "Operations:",
    "init, on, off, fa, coe, atn, alc, info, reg",
    "",
    "NOTE: none",
    0
};

int 
Psa(int argc, char *argv[])
{
//     char *arg1,*arg2;
//     int opt;
//     int rval=0;
// 	int ival,fval;
//     int i;
// 	unsigned int ioaddr,iodata;
// 	struct psa_struct *pdev;
// 	struct repeater_struct	    	*prpt;
// 	prpt = getRptDev();  
	
// 	int val=0;

//     while((opt=getopt(argc,argv,"a:c:v:p:")) != -1) {
//         switch (opt) {
//             case 'a':
//                 ioaddr = (int)strtoul(optarg,0,0);
//                 break;
//             case 'v':
//                 val = (int)strtoul(optarg,0,0);
//                 break;
//             default:
//                 return(0);
//         }
//     }
    
//     arg1 = argv[optind];
//     arg2 = argv[optind+1];

// 	pdev = getPsaDev();
    
// 	if (strcmp(arg1, "init") == 0) {
// 	}
//     else if (strcmp(arg1, "reg") == 0) {
// 		showPsaReg(pdev->psa_reg_base,pdev->psa_reg_size);
// 	}
//     else if (strcmp(arg1, "get") == 0) {
// 		printf("getPsaBW_Test\n");
		
// //		confPsaChpwr(0, 0, 1023);
// //		getPsaBW_Test(0);
// 	}
//     else if (strcmp(arg1, "set") == 0) {
// 		FPGA_outw(pdev->psa_reg_base+ioaddr,val);
// 	}
//     else if (strcmp(arg1, "ram") == 0) {
// 		showPsaRam(pdev->psa_ram_base,pdev->psa_ram_size);
// 	}
//     else if (strcmp(arg1, "chan") == 0) {
//         int tmpchan;
//         if (argc == 3) {
//             tmpchan = atoi(arg2);
//             if (tmpchan < 16) {
//                 Ch = tmpchan;
// 				ioaddr = pdev->psa_reg_base + PSA_CFG0;
// 				iodata = FPGA_inw(ioaddr);
// 				iodata &= ~0xf;
// 				iodata |= Ch;
// 				FPGA_outw(ioaddr,iodata);
// 			}
//             printf("Subsequent psa ops apply to channel #%d\n",Ch);
//         }
//         else {
//             printf("Current psa channel: %d\n",Ch);
//         }
// 	}
//     else if (strcmp(arg1, "plot") == 0) {
// 		float					psa[1024], psa_span;  
// 		float			Curr_LmsPwr;
// 		int 			Count = 0;
// 		float			BW = 0;
// 		float			BW_Cal = 0;
// 		float			Start_Freg = 0;
// 		float			Stop_Freg = 0;
		
// 		int 			lowCount = 0,midCount = 0,HighCount = 0;
// 		int 		Start_Val = 0;
// 		int 		Stop_Val = 0;
// 		int 		_10M_Val = 0;
// 		int 		_15M_Val = 0;

// 		ioaddr = pdev->psa_ram_base;
// 		for (i=0;i<1024;i++) {
// 			iodata = FPGA_inl(ioaddr + i*4);
// 			ival = cal_power(iodata);// - 5419 + offset;		/*20log(2^9)=54.185*/
// 			fval = abs(ival)%100;
// 			ival = ival/100;
// 		    psa[i] = ival;
// 			printf("%4d.%02d ",ival,fval);
// 		}
// 		printf("\n");

// 		Curr_LmsPwr = (float)(prpt->LmsPwr[0][0])/100.0;

// 		for(i=0; i<1024; i++) {
// 			if(psa[i] >  Curr_LmsPwr)
// 			{
// 				Count++;
// 	//			printf("[%d][%.01f]\n",i,psa[i]) ;
// 			}
// 		}
		
// 		Start_Val = 35*(1024/85);
// 		Stop_Val = 45*(1024/85);
// 		_10M_Val = 45*(1024/85);
// 		_15M_Val = 50*(1024/85);

// 		for(i=Start_Val; i<(Start_Val+20); i++) {
// 			if(psa[i] >  Curr_LmsPwr)
// 			{
// 				lowCount++;
// 	//			printf("[%d][%.01f]\n",i,psa[i]) ;
// 			}
// 		}
// 		for(i=(_10M_Val-20); i<_10M_Val; i++) {
// 			if(psa[i] >  Curr_LmsPwr)
// 			{
// 				midCount++;
// 	//			printf("[%d][%.01f]\n",i,psa[i]) ;
// 			}
// 		}

// 		for(i=(_15M_Val-20); i<_15M_Val; i++) {
// 			if(psa[i] >  Curr_LmsPwr)
// 			{
// 				HighCount++;
// 	//			printf("[%d][%.01f]\n",i,psa[i]) ;
// 			}
// 		}

// 		BW = ((85000000/1024)*Count)/1000000;
// 		BW_Cal = ((85000000/1024)*(Stop_Val - Start_Val))/1000000;
// 		Start_Freg = ((85000000/1024)*385)/1000000;
// 		Stop_Freg = ((85000000/1024)*572)/1000000;

// 		printf("LmsPwr [%.01f]: [%d][%d][%d][%d]> [%.01f][%.01f]:[%.01f][%.01f] \n", Curr_LmsPwr,Count,lowCount,midCount,HighCount,BW,BW_Cal,Start_Freg,Stop_Freg) ;
// #if 0
// 	Curr_LmsPwr = (float)(-6000)/100.0;
// 	for(i=0; i<1024; i++) {
// 		if(psa[i] >  Curr_LmsPwr)
// 			Count++;
// 	}

// 	BW = ((85000000/1024)*Count)/1000000;
// 	printf("LmsPwr [%.01f] [%d]> [%.01f]\n", Curr_LmsPwr,Count,BW) ;
// #endif

// //	375    380 
// //  570    590

// 	}
//     else if (strcmp(arg1, "start") == 0) {
//     	FPGA_outw(pdev->psa_reg_base + 0x0a, val);
//     }
//     else if (strcmp(arg1, "step") == 0) {
// 		ioaddr = pdev->psa_reg_base + 0x08;
// 		iodata = FPGA_inw(ioaddr);
// 		iodata &= ~0xFF00;
// 		iodata |= (val << 8);
//     	FPGA_outw(pdev->psa_reg_base + 0x08, iodata);
//     }
//     else if (strcmp(arg1, "info") == 0) {
// 		char buf[32];
    
//     	printf("Channel     : %d\n",    ((FPGA_inw(pdev->psa_reg_base+0x00) & 0x000f) >> 0));
//     	printf("Sweep Start : 0x%04x\n",((FPGA_inw(pdev->psa_reg_base+0x0a) & 0xffff) >> 0));
//     	printf("Sweep Step  : 0x%04x\n",((FPGA_inw(pdev->psa_reg_base+0x08) & 0xff00) >> 8));
//     	//printf("PSA Xs      : %d\n",Xs);
//     	//printf("PSA Xe      : %d\n",Xe);
//     	//printf("PSA Chpwr   : %sdBm\n",showfloat(buf, psaChpwr(Xs,Xe)));
//     	//printf("Ch0 Offset  : %sdBm\n",showfloat(buf, pdev->offset[0]));
//     	//printf("Ch1 Offset  : %sdBm\n",showfloat(buf, pdev->offset[1]));
//     	//printf("Ch2 Offset  : %sdBm\n",showfloat(buf, pdev->offset[2]));
//     	//printf("Ch3 Offset  : %sdBm\n",showfloat(buf, pdev->offset[3]));
//     }
    
//     return (rval);
}



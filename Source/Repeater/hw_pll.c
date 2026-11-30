#include <math.h>
#include "config.h"
#include "genlib.h"
#include "repeater.h"
#include "adf4153.h"
#include "adf4153_1.h"
#include "adf4106.h"

//#include "adf4106.h"
#include "fpga.h"
#include "psa.h"

#if INCLUDE_HW_PLL

static char *bandType[3] = {"800M","1.7G","2.1G"};
static char *pathType[2] = {"DL","UL"};


struct pll_struct LOCAL;
////////////////////////////////////////////////
#define __RFRVAL_12		12  ////10
#define __RFRVAL_8		8  ////10

#define RefFreq_245M		245760			// 245.76MHz

#define RefFreq_153M		153600			// 153.6MHz
#define RefFreq_61M			61440			// 61.44MHz

#define FreqStep_10K		10L				// 0.1MHz = 100KHz

#define FreqStep_40K		40L				// 0.1MHz = 100KHz
#define FreqStep_50K		50L				// 0.1MHz = 100KHz

#define FreqStep_60K		60L				// 0.1MHz = 100KHz
#define FreqStep_20K		20L				// 0.1MHz = 100KHz
#define FreqStep_80K		80L				// 0.1MHz = 100KHz
#define FreqStep_100K		100L			// 0.1MHz = 100KHz
#define FreqStep_240K		240L			// 0.1MHz = 100KHz

#define	__PRE_32			32
#define	__PRE_16			16


#define	PreScl_8			8				// 0 : 8/9
#define	PreScl_16			16				// 1 : 16/17
#define	PreScl_32			32				// 2 : 32/33
#define	PreScl_64			64				// 3 : 64/65

///////////////////////////////////////////////////////////
#define DL_EN				0x00
#define UL_EN				0x01


#define PLL_ALARM_BASE 		0x00000
#define PLL_REG_BASE 		0x00004

#define	PLL_CTRL			0x0000
#define	PLL_STAT			0x0004
#define	PLL_DIN				0x000C
                        	
#define	PLL_INIT			0x0100
#define	PLL_DONE			0x0200
#define	PLL_NWR				0x0400
#define	PLL_SEL				0xF000

unsigned int isPllLocked(unsigned char band)
{
	struct psa_struct 	        *ppsa;
	unsigned int 				ctrl;
	int 						ret;
	
	ppsa = getPsaDev(); 
    ctrl = FPGA_inw(ppsa->psa_reg_base + PLL_STAT);	
	printf("--> register val = 0x%x\r\n", ctrl);
	ret = (ctrl & (0x1000 << band)) ? 1 : 0;
	return ret;
}

static void spiWritePllDev(unsigned int band,unsigned int data)
{
	int 				i;
	unsigned int 		ctrl;
    struct psa_struct 	*ppsa;
    
    ppsa = getPsaDev();

	FPGA_outl(ppsa->psa_reg_base + PLL_DIN, data);
	ctrl = FPGA_inw(ppsa->psa_reg_base + PLL_CTRL);
	ctrl &= ~PLL_SEL;
	ctrl |= (band << 12);
	ctrl |= PLL_INIT;
	FPGA_outw(ppsa->psa_reg_base + PLL_CTRL, ctrl);
	for (i=0;i<16;i++) {
		ctrl = FPGA_inw(ppsa->psa_reg_base + PLL_CTRL);
		if (!(ctrl & PLL_DONE)) {
			break;
		}
	}
	for (i=0;i<16;i++) {
		ctrl = FPGA_inw(ppsa->psa_reg_base + PLL_CTRL);
		if (ctrl & PLL_DONE) {
			break;
		}
	}
	ctrl &= ~PLL_INIT;
	FPGA_outw(ppsa->psa_reg_base + PLL_CTRL, ctrl);
//	printf("PLL [%d][%06x][%06x]\n",band,data,ctrl);
	if (i == 16) {
		printf("PLL Write Failed\n");
		return;
	}

	return;
}


void Pll4153_Output(unsigned band, unsigned int fvco, unsigned int ref, unsigned int Fres,unsigned char _RFCPCURSet,unsigned char __RFRVAL)
{	
	static 	int 	init = 0;

	{
		_RFNDividerReg	RFNDivider;
		_RFRDividerReg	RFRDivider;
		_RFControlReg   RFControl;
		_RFNoiseReg     RFNoise;

		RFNDivider.Data = __RFNDividerRegSel;
		RFRDivider.Data = __RFRDividerRegSel;
		RFControl.Data  = __RFControlRegSel;
		RFNoise.Data 	= __RFNoiseSpurRegSet;


		if (!init) {
			printf("\n ADF4153 init\n");
		}

		{
			unsigned int R 		= __RFRVAL;				// RF reference division factor
			unsigned int D 		= __DISABLE;			// Doubler disable
			unsigned int Fpfd 	= (ref/R)*((1+D));		//
			unsigned int MOD 	= Fpfd/Fres;			//  
      
///// Fpfd = [REFin x(1+D)/R]
///// D is the RF REFIN doubler bit. 
///// R is the RF reference division factor.
///// MOD 256
////  R :12 , ref 153600, Fpfd 12800
			// N Divider Set 
			RFNDivider.Bit.INTVAL = fvco/Fpfd;

			printf("Fpfd	: [%d][%d][%d][%d][%d][%f] \n", R,ref,Fpfd,Fres,MOD,fvco/Fpfd,fvco/Fpfd);


			//RFNDivider.Bit.FRACVAL = (((((INT64U)fvco*100L)/Fpfd)%100L)*MOD)/100L;
			#if 1
			{
				double tmp;
				tmp = (double)fvco/(double)Fpfd - (double)RFNDivider.Bit.INTVAL;
				tmp = tmp*MOD*10L;
				RFNDivider.Bit.FRACVAL = ((unsigned int)tmp + 1)/10L;
			}
			#endif
			RFNDivider.Bit.FL = __NOR;

			// R Divider Set
			RFRDivider.Bit.MODVAL = MOD;
			RFRDivider.Bit.r_count = R;

			// prescaler ��� 2G�� �Ѿ�� 8/9(1)�� �����Ѵ�.
			if(fvco > 2000000L)
				RFRDivider.Bit.RFPRESCALER  = __RF_PR8;
			else RFRDivider.Bit.RFPRESCALER = __RF_PR4;

			RFRDivider.Bit.MUXOUT = __DIGLock;
			RFRDivider.Bit.LOADCTRL = __NOR;

			RFControl.Bit.RFCOUNTERRst = __DISABLE;
			RFControl.Bit.RFCPThreeSts = __DISABLE;
			RFControl.Bit.RFPWRDN = __DISABLE;
			RFControl.Bit.LDP = __24PFD;
			RFControl.Bit.RFPDPOL = __POS;

			RFControl.Bit.RFCPCURSet = _RFCPCURSet;		//__ICP5_1K_1_25mA;
//			printf("RFCPCURSet	: [%d][%d] \n", _RFCPCURSet,RFControl.Bit.RFCPCURSet);

			RFControl.Bit.RFDOUBLER = __DISABLE;
			RFControl.Bit.RFRYNC = 1;


			if((band == 0)||(band == 1))
			{
				RFNoise.Bit.NOISEMODE_DB2 = 0;
				RFNoise.Bit.NOISEMODE_DB6 = 0xE;		///7
			}
			else if(band == 2)
			{
				RFNoise.Bit.NOISEMODE_DB2 = 1;
				RFNoise.Bit.NOISEMODE_DB6 = 0xf;		///7
			}

			spiWritePllDev(band,RFNoise.Grp.tot);	
			spiWritePllDev(band,RFControl.Grp.tot); 
			spiWritePllDev(band,RFRDivider.Grp.tot); 
			spiWritePllDev(band,RFNDivider.Grp.tot);   
   

#if 0
				spiWritePllDev(RFNoise.Grp.tot);	
				spiWritePllDev(RFControl.Grp.tot);	
				spiWritePllDev(RFRDivider.Grp.tot); 
				spiWritePllDev(RFNDivider.Grp.tot);   

				//RFNoise.Bit.NOISEMODE_DB2 = 1;
				//RFNoise.Bit.NOISEMODE_DB6 = 0xf;		///7

				//spiWritePllDev(band, RFNoise.Grp.tot);	
				//spiWritePllDev(band, RFControl.Grp.tot);	
				//spiWritePllDev(band, RFRDivider.Grp.tot); 
				//spiWritePllDev(band, RFNDivider.Grp.tot);   
#endif
//			#ifdef ADF4153_debug
			{
				printf("VCO[%d] : %d [kHz]\n", band,fvco);
				printf("RF ref  : %d, Fpfd: %d, MOD: %06x \n",  ref,	Fpfd, MOD & 0xffffff);
				printf("INTVAL  : %d, FRACVAL: %d \n",  RFNDivider.Bit.INTVAL,  RFNDivider.Bit.FRACVAL);
				printf("RF N Divider : %06x \n", RFNDivider.Grp.tot & 0xffffff);
				printf("RF R Counter : %05x \n", RFRDivider.Grp.tot & 0xffffff);
				printf("RF CONTROL   : %04x \n", RFControl.Grp.tot & 0xffffff);
				printf("RF NOISE     : %03x \n", RFNoise.Grp.tot & 0xffffff);
			}
//			#endif

		//	if(!nfullCtrl) return Reg;
		}
	}

	////////////////////////////////////////////////////////////
}



void Pll4106_Output(unsigned band, unsigned int fvco, unsigned int ref, unsigned int _Step, unsigned char _PRE_Val)
{

	static 	int 	init = 0;
	unsigned int CurrFreg = 0;
//	unsigned int CurrTmp = 0;

//	printf("\n ADF4113 fvco[%d], dStep[%d], dPre[%d]", fvco,_Step,ref/_Step);

	if (!init) {
//		printf("\n ADF4106 init\n");
	}
	
	fvco = fvco/_Step;	// 1.8Ghz = 18000 -> 1800000000

	{
		_RCounterReg RCounter;
		_NCounterReg NCounter;
		_FUNCReg 	Func;

		RCounter.Data = 0;				// init
		NCounter.Data = 0;				// init
		Func.Data = 0;

		// Reference Counter
		RCounter.Bit.control = __RCounter;

	
		RCounter.Bit.r_count = ref/_Step;	// RefFreq / FreqStep
		RCounter.Bit.DLY = 0;				// RCounter.Bit.DLY = 1;
//		RCounter.Bit.DLY = 1;				// RCounter.Bit.DLY = 1;

		// AB Counter
		NCounter.Bit.control = __NCounter;
		NCounter.Bit.a_count = fvco%_PRE_Val;
		NCounter.Bit.b_count = fvco/_PRE_Val;
//		NCounter.Bit.a_count = fvco%8;
//		NCounter.Bit.b_count = fvco/8;

		NCounter.Bit.cp_gain = 0;			// NCounter.Bit.CPGAIN = 1;

		// Function
		Func.Bit.control = __FUNCSet;
		Func.Bit.mux_sel = __LDDIG;
		Func.Bit.pd_pol = __POS;
		Func.Bit.CUR1SET = 7;
		Func.Bit.CUR2SET = 7;
//		Func.Bit.PLVALUE = PreScl;


		if(_PRE_Val == PreScl_8)
		{
			Func.Bit.PLVALUE = 0;
		}
		else if(_PRE_Val == PreScl_16)
		{
			Func.Bit.PLVALUE = 1;
		}
		else if(_PRE_Val == PreScl_32)
		{
			Func.Bit.PLVALUE = 2;
		}
		else if(_PRE_Val == PreScl_64)
		{
			Func.Bit.PLVALUE = 2;
		}
		{
//			printf("\n B [%d] P [%d] A[%d] PFD[%d]\n", NCounter.Bit.b_count,_PRE_Val,NCounter.Bit.a_count,_Step);
			CurrFreg  = (NCounter.Bit.b_count*_PRE_Val+NCounter.Bit.a_count)*_Step;
//			printf("\n fvco[%d], CurrFreg[%d]\n", fvco*_Step,CurrFreg);
//			printf("R Counter: %03x \n", RCounter.Grp.tot & 0xffffff);
//			printf("N Counter: %03x \n", NCounter.Grp.tot & 0xffffff);
//			printf("F Counter: %03x \n", Func.Grp.tot & 0xffffff);
		}
		spiWritePllDev(band,RCounter.Grp.tot);	
		spiWritePllDev(band,NCounter.Grp.tot); 
		spiWritePllDev(band,Func.Grp.tot); 
	}
}

// void PLL_Control(struct repeater_struct *pdev)
// {
// 	u32 				pll_val1;			//


//	pll_val1 = 784100+ pdev->pllOffset[B80]*50;
//	Pll4153_Output(pll_val1,RefFreq_153M, FreqStep_50K, __ICP5_1K_2_50_1mA,__RFRVAL_12,0);
//	pdev->pll_val1 = 1545300+ pdev->band_Offset_1700M*50;
//	Pll4153_Output(pdev->pll_val1,RefFreq_153M, FreqStep_50K, __ICP5_1K_2_50_1mA,__RFRVAL_12,1);

//	pdev->pll_val1 = 2196800+ pdev->band_Offset_2100M*50;
//	Pll4153_Output(pdev->pll_val1,RefFreq_153M, FreqStep_50K, __ICP5_1K_2_50_1mA,__RFRVAL_12,2);
// #if 0
// 	pll_val1 = 784100;	///800M
// 	Pll4106_Output(0,pll_val1,RefFreq_153M, FreqStep_50K, PreScl_8);

// 	pll_val1 = 1545400; ///1700M update 1545300 -> 1545400 change 0.1Mhz LO
// 	Pll4106_Output(1,pll_val1,RefFreq_153M, FreqStep_50K, PreScl_16);
// 	pll_val1 = 2198600; ///800M
// 	Pll4106_Output(2,pll_val1,RefFreq_153M, FreqStep_50K, PreScl_16);
// #endif	
// #if 1

	// // TBD: check correct PLL index of sb + mnoID
	// for (uint8_t sb = 0; sb < MAX_SB; sb++) 
	// {

			// pll_val1 = pdev->CenterFrequency[B700M][sb];	///800M
			// Pll4106_Output(0,pll_val1,RefFreq_153M, FreqStep_50K, PreScl_8);

			// pll_val1 = pdev->CenterFrequency[B800M][sb]; ///800M
			// Pll4106_Output(1,pll_val1,RefFreq_153M, FreqStep_50K, PreScl_16);
			// pll_val1 = pdev->CenterFrequency[B1900M][sb]; ///800M
			// Pll4106_Output(2,pll_val1,RefFreq_153M, FreqStep_50K, PreScl_16);

// 	}
// #endif	

// }


// void PLL_Control_Test(struct repeater_struct *pdev,int CurrBand,u32 CurrFreg)
// {
// 	u32 				pll_val1;			//

// 	if( CurrBand == 0)
// 	{
// 		pll_val1 = CurrFreg - 83400;
// 		Pll4106_Output(0,pll_val1,RefFreq_153M, FreqStep_50K, PreScl_8);
// 	}

// 	else if( CurrBand == 1)
// 	{
// 		pll_val1 = CurrFreg - 269700;
// 		Pll4106_Output(1,pll_val1,RefFreq_153M, FreqStep_50K, PreScl_16);
// 	}

// 	else if( CurrBand == 2)
// 	{
// 		pll_val1 = CurrFreg + 78600;
// 		Pll4106_Output(2,pll_val1,RefFreq_153M, FreqStep_50K, PreScl_16);
// 	}

// 	printf("PLL_Control_Test[%d][%d][%d]\n",CurrBand,CurrFreg,pll_val1);

// }

void init_pll_unlock(void)
{
	// struct repeater_struct 		*prpt;
	// prpt = getRptDev();  

	// u32 				pll_val1;			//
	// pll_val1 = 0;	///800M
	// Pll4106_Output(0,pll_val1,RefFreq_153M, FreqStep_50K, PreScl_8);

	// pll_val1 = 0; ///1700M update 1545300 -> 1545400 change 0.1Mhz LO
	
	// Pll4106_Output(1,pll_val1,RefFreq_153M, FreqStep_50K, PreScl_16);

	// pll_val1 = 0; ///2100M
	// Pll4106_Output(2,pll_val1,RefFreq_153M, FreqStep_50K, PreScl_16);
}




extern int	CurrentBand;


char *PllHelp[] = {
    "Pll",
    "pll : 15dB,0.5dB",
	"pll -v 784100 set",
	"pll -v 1545400 set",		///1545300
	"pll -v 2196800 set",
    0
};

int
Pll(int argc, char *argv[])
{
    char 				*arg1, *arg2;
    int 				opt;
	unsigned int 		val;
 	unsigned char 		path=DL;
 	// struct repeater_struct 	*prpt;
//     int 				i;
    
//     if (argc < 2) {
//         printf("No arguments, exiting... use help\n");
//         return(0);
//     }
    
//     while((opt=getopt(argc,argv,"v:du")) != -1) {
//         switch (opt) {
//             case 'v':
//             	val = (unsigned int)strtoul(optarg,0,0);
//                 break;
//             case 'd':
//             	path = DL;	
//                 break;
//             case 'u':
//             	path = UL;	
//                 break;
//             default:
//                 return(0);
//         }
//     }
//     // prpt = getRptDev();
    
//     arg1 = argv[optind];
//     arg2 = argv[optind+1];
    
// 	if (strcmp(arg1, "band") == 0) {
//         int tmpdev;
//         if (argc == 3) {
//             tmpdev = atoi(argv[2]);
//             if (tmpdev < MAX_BAND) {
//                 CurrentBand = tmpdev;
// 			}
//             printf("Subsequent Ops apply to dev %d\n",CurrentBand);
//         }
//         else 
//             printf("Current Band dev: %d\n",CurrentBand);
// 	}
// 	else if (strcmp(arg1, "info") == 0) {
// 		if (strcmp(arg2, "all") == 0) {
// 			for (i=0;i<MAX_BAND;i++) {
// 				printf("Band[%d] : %s\n", i, isPllLocked(i) ? "Locked":"Unlock");
// 			}
// 		}
// 		else {
// 			printf("Band[%d] : %s\n", CurrentBand, isPllLocked(CurrentBand) ? "Locked":"Unlock");
// 		}
// 	}
// 	else if (strcmp(arg1, "set") == 0) {
// 		u32 				pll_val1;			//

// 		//prpt->sys_dl_local = val;
// 		//spiWritePllDev(0, 0x123456);

// 		pll_val1 = val;
		
// 		if(CurrentBand == 0)
// 		{
// //			pll_val1 = 784100;	///800M
// 			Pll4106_Output(CurrentBand,pll_val1,RefFreq_153M, FreqStep_50K, PreScl_8);
// 		}
// 		else if(CurrentBand == 1)
// 		{
// //			pll_val1 = 1545300;	///1.7G
// 			Pll4106_Output(CurrentBand,pll_val1,RefFreq_153M, FreqStep_50K, PreScl_16);
// 		}
// 		else if(CurrentBand == 2)
// 		{
// //			pll_val1 = 2198600+val*100;	///2.1G
// 			Pll4106_Output(CurrentBand,pll_val1,RefFreq_153M, FreqStep_50K, PreScl_16);
// 		}
// 		sleep(1);

// 		printf("Band[%d] : %s\n", CurrentBand, isPllLocked(CurrentBand) ? "Locked":"Unlock");
		
// 	}

	return 0;
}




//void init_pll(void)
int init_pll(void)
{
// 	int			status;
// 	struct repeater_struct 		*prpt;
// 	prpt = getRptDev();  

// 	u32 				pll_val1;			//

// 	sleep(2);

// 	pll_val1 = 2198600; ///2100M
// 	Pll4106_Output(2,pll_val1,RefFreq_153M, FreqStep_50K, PreScl_16);
// 	status = isPllLocked(2);

// 	if(status == 0)
// 	{
// 		sleep(1);
// 		Pll4106_Output(2,pll_val1,RefFreq_153M, FreqStep_50K, PreScl_16);
// 	}
// 	sleep(1);
// 	status = isPllLocked(2);
// 	printf("Band[%d] : %s[%d]\n", 2, status ? "Locked":"Unlock",status);

// //	pll_val1 = 1545300; ///1700M
// 	pll_val1 = 1545400; ///1700M update 1545300 -> 1545400 change 0.1Mhz LO
// 	Pll4106_Output(1,pll_val1,RefFreq_153M, FreqStep_50K, PreScl_16);
// 	status = isPllLocked(1);
// 	if(status == 0)
// 	{
// 		sleep(1);
// 		Pll4106_Output(1,pll_val1,RefFreq_153M, FreqStep_50K, PreScl_16);
// 	}
// 	sleep(1);
// 	status = isPllLocked(1);
// 	printf("Band[%d] : %s[%d]\n", 1, status ? "Locked":"Unlock",status);
// //	if(status < 1)return status;

	
// 	pll_val1 = 784100;	///800M
// 	Pll4106_Output(0,pll_val1,RefFreq_153M, FreqStep_50K, PreScl_8);
// 	status = isPllLocked(0);
// 	if(status == 0)
// 	{
// 		sleep(1);
// 		Pll4106_Output(0,pll_val1,RefFreq_153M, FreqStep_50K, PreScl_8);
// 	}
// 	sleep(1);
// 	status = isPllLocked(0);
// 	printf("Band[%d] : %s[%d]\n", 0, status ? "Locked":"Unlock",status);
// //	if(status < 1)return status;





// 	printf("isPllLocked[%d][%d][%d]\n", isPllLocked(0), isPllLocked(1),isPllLocked(2));

// 	status = isPllLocked(0)+ isPllLocked(1)+isPllLocked(2);


// 	if(status != 3)return 0;


// //	if(status < 1)return status;

// 	return status;

}


int init_pll_1(void)
{
// 	int			status;
// 	struct repeater_struct 		*prpt;
// 	prpt = getRptDev();  

// 	u32 				pll_val1;			//
// 	sleep(2);
// 	pll_val1 = 784100;	///800M
// 	Pll4106_Output(0,pll_val1,RefFreq_153M, FreqStep_50K, PreScl_8);
// 	status = isPllLocked(0);
// 	if(status == 0)
// 	{
// 		sleep(1);
// 		Pll4106_Output(0,pll_val1,RefFreq_153M, FreqStep_50K, PreScl_8);
// 	}
// 	sleep(1);
// 	status = isPllLocked(0);
// 	printf("Band[%d] : %s[%d]\n", 0, status ? "Locked":"Unlock",status);
// //	if(status < 1)return status;

// //	pll_val1 = 1545300; ///1700M
// 	pll_val1 = 1545400; ///1700M update 1545300 -> 1545400 change 0.1Mhz LO
//  	Pll4106_Output(1,pll_val1,RefFreq_153M, FreqStep_50K, PreScl_16);
// 	status = isPllLocked(1);
// 	if(status == 0)
// 	{
// 		sleep(1);
// 		Pll4106_Output(1,pll_val1,RefFreq_153M, FreqStep_50K, PreScl_16);
// 	}
// 	sleep(1);
// 	status = isPllLocked(1);
// 	printf("Band[%d] : %s[%d]\n", 1, status ? "Locked":"Unlock",status);
// //	if(status < 1)return status;

// 	pll_val1 = 2198600; ///2100M
// 	Pll4106_Output(2,pll_val1,RefFreq_153M, FreqStep_50K, PreScl_16);
// 	status = isPllLocked(2);

// 	if(status == 0)
// 	{
// 		sleep(1);
// 		Pll4106_Output(2,pll_val1,RefFreq_153M, FreqStep_50K, PreScl_16);
// 	}
// 	sleep(1);
// 	status = isPllLocked(2);
// 	printf("Band[%d] : %s[%d]\n", 2, status ? "Locked":"Unlock",status);

// 	printf("isPllLocked[%d][%d][%d]\n", isPllLocked(0), isPllLocked(1),isPllLocked(2));

// 	status = isPllLocked(0)+ isPllLocked(1)+isPllLocked(2);


// 	if(status != 3)return 0;


// //	if(status < 1)return status;

// 	return status;

}



#else
void init_pll(void)
{
}
#endif

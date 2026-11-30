// /*	repeater_cli.c
//  *	Repeater API
//  */
// #include <stdio.h>
// #include <stdlib.h>
// #include <ctype.h>
// #include <string.h>
// #include <math.h>
// #include <unistd.h>
// #include <fcntl.h>
// #include <sys/types.h>
// #include <sys/mman.h>
// #include <sys/poll.h>
// #include <sys/ipc.h>
// #include <sys/msg.h>
// #include <sys/stat.h>
// #include <signal.h>
// #include <semaphore.h>

// #include "stddefs.h"
// #include "config.h"
// #include "lte.h"
// #include "repeater.h"
// #include "psa.h"
// #include "fpga.h"

// #if INCLUDE_REPEATER

// int CurrentBand = 0;


// #define AC_ALARM_PIN			49  /* */
// #define EXT_ALMOUT_PIN_0		50  /* */
// #define EXT_ALMOUT_PIN_1		51  /* */
// #define EXT_ALMOUT_PIN_2		52  /* */
// #define EXT_ALMOUT_PIN_3		53  /* */
// #define EXT_ALMOUT_PIN_4		54  /* */
// #define PMIC_PGOOD				41  /* */

// #define VCC_5V_PG				98  /* */

// #define RESERVED_0				55  /* */
// #define RESERVED_1				58  /* */


// char *OnOff[2] = {"Off","On"};


// static void FPGA_DEAD(void)
// {
// 	struct pld_struct 	*ppld;
// 	unsigned short 		ioctl;

// // 	ppld = getPldDev();
	

// // //	printf("\n### CPLD TP1 ###\r\n");	
// // 	ioctl =	FPGA_inw(ppld->pld_reg_base+PLD_CONFIG0);
// // 	ioctl &= ~0x1;
// // //	printf("\n### CPLD TP2 ###\r\n");	
// // 	FPGA_outw(ppld->pld_reg_base+PLD_CONFIG0,ioctl);
// // 	ioctl |= 0x1;
// // //	printf("\n### CPLD TP3 ###\r\n");	
// // 	FPGA_outw(ppld->pld_reg_base+PLD_CONFIG0,ioctl);


// }

// void showRptInfo(struct repeater_struct *prpt, int verbose)
// {
// 	char fwd[32],rvs[32];
// 	int	 band;
// #if 0
// 	printf("%16s"," ");
// 	printf("%26s","band 2.1GHz");
// 	printf("\n");
// 	printf("%16s"," ");
// 	printf("%s"," -------------------------------------\n");   
// 	printf("%16s"," ");
// 	printf("|                     	              |\n"); 
// 	printf("%16s"," ");
// 	printf("%s","|<----Downlink---->|<-----Uplink----->|\n");
// 	printf("%16s"," ");
// 	printf("%s","|      LTE    WCDMA|      LTE    WCDMA|\n");
// 	printf("%16s|","Alive");
// //	printf("%9d%9d", isLteBandAlive(), isIcsBandAlive());		printf("|");
// 	printf("%9d%9d", prpt->bandAlive[0], prpt->bandAlive[1]);		printf("|\n");	
// 	printf("%16s|","FA Select");
// 	printf("   0x%04x   0x%04x", prpt->lte_fa_ctrl, prpt->ics_fa_ctrl);		printf("|");
// 	printf("   0x%04x   0x%04x", prpt->lte_fa_ctrl, prpt->ics_fa_ctrl);		printf("|\n");	
// 	printf("%16s|","Input ");
// 	for (band=0;band<2;band++) printf("%9s", showfloat(fwd,prpt->sys_dl_input_pwr[band]));	printf("|");
// 	for (band=0;band<2;band++) printf("%9s", showfloat(rvs,prpt->sys_ul_input_pwr[band]));	printf("|\n");
// 	printf("%16s|","Output(RMS) ");
// 	for (band=0;band<2;band++) printf("%9s", showfloat(fwd,prpt->sys_dl_output_pwr[band]));	printf("|");
// 	for (band=0;band<2;band++) printf("%9s", showfloat(rvs,prpt->sys_ul_output_pwr[band]));	printf("|\n");
// 	//printf("%16s|","Output(Peak)");
// 	//for (sb=0;sb<3;sb++) printf("%9s", showfloat(fwd,prpt->sys_dl_output_pk[0][sb]));	printf("|");
// 	//for (sb=0;sb<3;sb++) printf("%9s", showfloat(rvs,prpt->sys_ul_output_pk[0][sb]));	printf("|\n");
// 	printf("%16s|","Gain ");
// 	for (band=0;band<2;band++) printf("%9s", showfloat(fwd,prpt->sys_dl_gain[band])); printf("|");
// 	for (band=0;band<2;band++) printf("%9s", showfloat(rvs,prpt->sys_ul_gain[band])); printf("|\n");
// 	printf("%16s|","Iso ");
// 	for (band=0;band<2;band++) printf("%9s", showfloat(fwd,prpt->sys_dl_iso[band]));	printf("|");
// 	for (band=0;band<2;band++) printf("%9s", showfloat(rvs,prpt->sys_ul_iso[band]));	printf("|\n");
// 	printf("%16s"," ");
// 	printf("%s","|------------------|------------------|\n");
// 	printf("%16s|","Input Total ");
// 	printf("%18s", showfloat(fwd,prpt->sys_dl_input_pwr_tot[0]));	printf("|");
// 	printf("%18s", showfloat(rvs,prpt->sys_ul_input_pwr_tot));	printf("|\n");
// 	printf("%16s|","RF Output Total ");
// 	printf("%18s", showfloat(fwd,prpt->sys_dl_rf_output_pwr_tot));	printf("|");
// 	printf("%18s", showfloat(rvs,prpt->sys_ul_rf_output_pwr_tot));	printf("|\n");	
// 	printf("%16s|","DSP Output Total");
// 	printf("%18s", showfloat(fwd,prpt->sys_dl_dsp_output_pwr_tot));	printf("|");
// 	printf("%18s", showfloat(rvs,prpt->sys_ul_dsp_output_pwr_tot));	printf("|\n");
// 	printf("%16s|","Outband Pwr ");
// 	printf("%18s", showfloat(fwd,prpt->sys_dl_outband));	printf("|");
// 	printf("%18s", showfloat(rvs,prpt->sys_ul_outband));	printf("|\n");
// 	printf("%16s"," ");
// 	printf("%s","|------------------|------------------|\n");
// 	printf("%16s|","HPA OnOff ");   
// //	printf("%18s", OnOff[prpt->sys_dl_hpa_onoff]);	printf("|");
// 	printf("%18s", OnOff[prpt->sys_hpa_onoff[2]]);	printf("|\n");
// 	printf("%16s|","Shutdown onoff ");
// 	printf("%18s", OnOff[prpt->sys_dl_shutdown_onoff]);	printf("|");
// 	printf("%18s", OnOff[prpt->sys_ul_shutdown_onoff]);	printf("|\n");
// 	printf("%16s|","Shutdown Level ");
// 	printf("%18s", showfloat(fwd,prpt->sys_dl_shutdown_level_tot));	printf("|");
// 	printf("%18s", showfloat(rvs,prpt->sys_ul_shutdown_level_tot));	printf("|\n");
// 	printf("%16s"," ");
// 	printf("%s","|------------------|------------------|\n");
// 	printf("%16s|","ALC OnOff ");
// 	printf("%18s", OnOff[prpt->sys_dl_alc_onoff]);	printf("|");
// 	printf("%18s", OnOff[prpt->sys_ul_alc_onoff]);	printf("|\n");
// 	printf("%16s|","ALC Level ");
// 	for (band=0;band<2;band++) printf("%9s", showfloat(fwd,prpt->sys_dl_alc_level[band]));	printf("|");
// 	for (band=0;band<2;band++) printf("%9s", showfloat(rvs,prpt->sys_ul_alc_level[band]));	printf("|\n");
//    	printf("%16s|","Total ALC Level ");
// 	printf("%18s|", showfloat(fwd,prpt->sys_dl_alc_level_tot));
// 	printf("%18s|", showfloat(rvs,prpt->sys_ul_alc_level_tot)); 	printf("\n");   
// 	printf("%16s|","ALC Offset ");
// 	for (band=0;band<2;band++) printf("%9s", showfloat(fwd,prpt->sys_dl_alc_offset[band]));	printf("|");
// 	for (band=0;band<2;band++) printf("%9s", showfloat(rvs,prpt->sys_ul_alc_offset[band]));	printf("|\n");
// 	printf("%16s"," ");
// 	printf("%s","|------------------|------------------|\n");
// 	printf("%16s|","sleep onoff ");
// 	printf("%18s|"," ");
// 	printf("%18s|", OnOff[prpt->sys_ul_sleep_onoff]);  printf("\n");
// 	printf("%16s|","Level total ");
// 	printf("%18s|"," ");
// 	printf("%18s|", showfloat(fwd,prpt->sys_sleep_level_tot));  printf("\n");
// 	printf("%16s|","sleep level ");
// 	printf("%18s|"," ");
// 	for (band=0;band<2;band++) printf("%9s", showfloat(rvs,prpt->sys_sleep_level[band]));	printf("|\n");
// 	printf("%16s|","agc onoff ");
// 	printf("%18s|"," ");
// 	printf("%18s|", OnOff[prpt->sys_ul_agc_onoff]);printf("\n");
// 	printf("%16s|","agc offset ");
// 	printf("%18s|"," ");
// 	printf("%18s|", showfloat(fwd,prpt->sys_ul_agc_offset)); printf("\n");
// 	printf("%16s|","ilc onoff ");
// 	printf("%18s|", OnOff[prpt->ilcOnoff]);
// 	printf("%18s|", OnOff[prpt->ilcOnoff]);  printf("\n");
// 	printf("%16s|","ILC xth ");
// 	printf("%18s|", showfloat(fwd,prpt->sys_xth));	
// 	printf("%18s|", showfloat(fwd,prpt->sys_xth));	printf("\n");
// 	printf("%16s"," ");
// 	printf("%s","|------------------|------------------|\n");
// 	printf("%16s"," ");
// 	printf("|            Attn Control	      |\n");
// 	printf("%16s"," ");
// 	printf("%s","|------------------|------------------|\n");
// 	printf("%16s|","SYS Attn ");
// 	printf("%18s", showfloat(fwd,prpt->sys_dl_sys_attn));	printf("|");
// 	printf("%18s", showfloat(rvs,prpt->sys_ul_sys_attn));	printf("|\n");
// 	printf("%16s|","DNC Attn1 ");	
// //	printf("%18s", showfloat(fwd,prpt->sys_dl_dnc_attn1));	printf("|");
// //	printf("%18s", showfloat(rvs,prpt->sys_ul_dnc_attn1));	printf("|\n");
// 	printf("%16s|","In Agc ");	
// 	printf("%18s", showfloat(fwd,prpt->sys_dl_in_agc_attn));	printf("|");
// 	printf("%18s", showfloat(rvs,prpt->sys_ul_in_agc_attn));	printf("|\n");
// 	printf("%16s|","DNC Attn2 ");	
// 	printf("%18s", showfloat(fwd,prpt->sys_dl_dnc_attn2));	printf("|");
// 	printf("%18s", showfloat(rvs,prpt->sys_ul_dnc_attn2));	printf("|\n");
// 	printf("%16s|","DNC ALC Attn ");	
// 	printf("%18s", showfloat(fwd,prpt->sys_dl_dnc_alc_attn));	printf("|");
// 	printf("%18s", showfloat(rvs,prpt->sys_ul_dnc_alc_attn));	printf("|\n");
// 	printf("%16s|","DSP ALC Attn ");	
// 	for (band=0;band<2;band++) printf("%9s", showfloat(fwd,prpt->sys_dl_dsp_alc_attn[band]));	printf("|");
// 	for (band=0;band<2;band++) printf("%9s", showfloat(rvs,prpt->sys_ul_dsp_alc_attn[band]));	printf("|\n");
// 	printf("%16s|","DSP SYS Attn ");	
// 	for (band=0;band<2;band++) printf("%9s", showfloat(fwd,prpt->sys_dl_dsp_sys_attn[band]));	printf("|");
// 	for (band=0;band<2;band++) printf("%9s", showfloat(rvs,prpt->sys_ul_dsp_sys_attn[band]));	printf("|\n");
// 	printf("%16s|","DSP SYS1 Attn ");	
// 	for (band=0;band<2;band++) printf("%9s", showfloat(fwd,prpt->sys_dl_sys_att1[band]));	printf("|");
// 	for (band=0;band<2;band++) printf("%9s", showfloat(rvs,prpt->sys_ul_sys_att1[band]));	printf("|\n");
// 	printf("%16s|","DSP SYS2 Attn ");	
// 	for (band=0;band<2;band++) printf("%9s", showfloat(fwd,prpt->sys_dl_sys_att2[band]));	printf("|");
// 	for (band=0;band<2;band++) printf("%9s", showfloat(rvs,prpt->sys_ul_sys_att2[band]));	printf("|\n");
// 	printf("%16s|","DSP SSAW Attn ");	
// 	for (band=0;band<2;band++) printf("%9s", showfloat(fwd,prpt->sys_dl_dsp_ssaw_attn[band]));	printf("|");
// 	for (band=0;band<2;band++) printf("%9s", showfloat(rvs,prpt->sys_dl_dsp_ssaw_attn[band]));	printf("|\n");
	
// 	printf("%16s"," ");
// 	printf("%s","|------------------|------------------|\n");
// 	printf("%16s"," ");
// 	printf("|            Gain Offset	      |\n");
// 	printf("%16s"," ");
// 	printf("%s","|------------------|------------------|\n");
// 	printf("%16s|","DNC Gain ");	
// 	printf("%18s", showfloat(fwd,prpt->sys_dl_dnc_gain));	printf("|");
// 	printf("%18s", showfloat(rvs,prpt->sys_ul_dnc_gain));	printf("|\n");
// 	printf("%16s|","DNC Gain offset ");	
// 	for (band=0;band<2;band++) printf("%9s", showfloat(fwd,prpt->sys_dl_dnc_gain_offset[band]));	printf("|");
// 	for (band=0;band<2;band++) printf("%9s", showfloat(rvs,prpt->sys_ul_dnc_gain_offset[band]));	printf("|\n");
// 	printf("%16s|","UPC Gain ");	
// 	printf("%18s", showfloat(fwd,prpt->sys_dl_upc_gain));	printf("|");
// 	printf("%18s", showfloat(rvs,prpt->sys_ul_upc_gain));	printf("|\n");
// 	printf("%16s|","UPC Gain offset ");	
// 	for (band=0;band<2;band++) printf("%9s", showfloat(fwd,prpt->sys_dl_upc_gain_offset[band]));	printf("|");
// 	for (band=0;band<2;band++) printf("%9s", showfloat(rvs,prpt->sys_ul_upc_gain_offset[band]));	printf("|\n");
// 	printf("%16s"," ");
// 	printf("%s"," -------------------------------------\n");  
// #endif
// } 

// static char *bandType[3] = {"800M","1.7G","2.1G"};
// static char *pathType[2] = {"DL","UL"};
// static char *downType[2] = {"DNC","UPC"};  

// char *RptHelp[] = {
//     "Rpt",
//     "-[v:] -[frduk]",
//     "",
//     "Options:",
//     "-f forward path",
//     "-r reverse path",
//     "-d down converter",
//     "-u up converter",
//     "-k feedback",
//     "-v value    specifiy value",
//     "",
//     "Operations:",
//     "gain, offset, info",
//     "",
//     "NOTE: none",
//     0
// };
// extern u16 		psu_reset_init;
// extern u16 		debug_init;
// extern int OneDayMax;

// extern u16 		ilcdbg;
// extern void runRSRPAlc(struct repeater_struct *prpt);
// extern void runLteDlInAgc(struct repeater_struct *prpt);
// extern void runLteUlInAgc(struct repeater_struct *prpt);
// extern void runOtherDLInputPaprAlc(struct repeater_struct *prpt);


// extern int getPsaBW(void);

// int 
// Rpt(int argc, char *argv[])
// {
// 	char *arg1,*arg2;
//     int opt;
// 	int val =0;
// 	int band =0;
// 	int	path=0;
// 	int	downup=0;
// 	int sb = 0;
// 	char fwd[32],rvs[32];
// 	struct repeater_struct *prpt;
// 	struct lte_struct 	*ldev;
// 	struct ics_struct 	*idev;
// 	int    det0,det1,det2;	
	
// 	prpt = getRptDev();
// //	idev = getIcsDev();
// 	ldev = getLteDev(0,0);
	
	
//     if (argc < 2) {
//         printf("No arguments, exiting... use help\n");
//         return(0);
//     }

//     while((opt=getopt(argc,argv,"v:dufr")) != -1)  {
//         switch (opt) {
//               case 'd':					/* DNC */
// 				downup = 0;
//                 break;
//             case 'u':					/* UPC 	*/
// 				downup = 1;
//                 break;
//             case 'f':					/* Forward 	*/
// 				path = 0;
//                 break;
//             case 'r':					/* Reverse 	*/
// 				path = 1;
//                 break;    
//             case 'v':
//             	val = (int)strtoul(optarg,0,0);
//                 break;
//             default:
//                 return(0);
//         }
//     }
    
//     arg1 = argv[optind];
//     arg2 = argv[optind+1];

//     if (arg1==NULL) {
//         printf("No arguments, exiting... use help!\n");
//         return ;
//     }    
    
//    if (strcmp(arg1, "band") == 0) {
//         int tmpband;
//         if (argc == 3) {
//             tmpband = atoi(argv[2]);
//             if (tmpband < 2) {
//                 CurrentBand = tmpband;
// 			}
//             printf("Subsequent rpt ops apply to Band[%s]\n",bandType[CurrentBand]);
//         }
//         else 
//             printf("Current rpt Band[%s]\n",bandType[CurrentBand]);
// 	}
	
// 	if (strcmp(arg1, "init") == 0) {
// 		init_Main();

// //		psu_reset_init = 1;
//         printf("psu_reset_init\n");
// 	}
// 	else if (strcmp(arg1, "dbg") == 0) {
// 		debug_init = 1;
//         printf("debug_init\n");
// 	}
// 	else if (strcmp(arg1, "info") == 0) {
// 		showRptInfo(prpt, CurrentBand);
// 	}
// 	else if (strcmp(arg1, "rf") == 0) {
// //		printf("\n");
// //		printf("%12s"," ");
// //		printf("%s","|<--Downlink-->|<---Uplink--->|\n");
// //		printf("%12s|","PLL DATA");
// //		printf("%14d|", prpt->sys_dl_local);
// //		printf("%14d\n", prpt->sys_ul_local);
// //		printf("%12s|","DNC ATT1");
// //		printf("%14d|", prpt->sys_dl_dnc_attn1[0]);
// //		printf("%14d|", prpt->sys_dl_dnc_attn1[1]);
// //		printf("%14d\n",prpt->sys_ul_dnc_attn1[0]);
// //		printf("%12s|","DNC ATT2");
// //		printf("%14d|", prpt->sys_dl_dnc_attn2[0]);
// //		printf("%14d|", prpt->sys_dl_dnc_attn2[1]);
// //		printf("%14d\n",prpt->sys_ul_dnc_attn2[0]);
// //		printf("%12s|","UPC ATT1");
// //		printf("%14d|", prpt->sys_dl_upc_attn1[0]);
// //		printf("%14d|", prpt->sys_dl_upc_attn1[1]);
// //		printf("%14d\n",prpt->sys_ul_upc_attn1[0]);
// 	}
// 	else if (strcmp(arg1, "att1") == 0) {	
// 	//	prpt->sys_dl_dnc_attn1[0]=val;
// 	//	prpt->sys_dl_dnc_attn1[1]=val;
// 	//	prpt->sys_ul_dnc_attn1[0]=val;
// 	}
// 	else if (strcmp(arg1, "att2") == 0) {	
// //		prpt->sys_dl_dnc_attn2[0]=val;
// //		prpt->sys_dl_dnc_attn2[1]=val;
// //		prpt->sys_ul_dnc_attn2[0]=val;
// 	}
// 	else if (strcmp(arg1, "att3") == 0) {	
// 	//	prpt->sys_dl_upc_attn1[0]=val;
// 	//	prpt->sys_dl_upc_attn1[1]=val;
// 	//	prpt->sys_ul_upc_attn1[0]=val;
// 	}
// 	else if (strcmp(arg1, "save") == 0) {
// 		saveRepeaterInfo(prpt);
// 	}
// 	else if (strcmp(arg1, "temp") == 0) {
// 		int i;
// 		short			temp;
// 		for(i = 1; i <= 3; i++) {
		
// 			temp= getTempSensor(i); 
// 			printf("PORT-%d: %12d \n", i, (int)temp);
// 		}
// //		prpt->temperature = val;
// //		printf("Temperature   : %d \n",prpt->temperature);
// 	}
// 	else if (strcmp(arg1, "progb") == 0) {
// 		FPGA_DEAD();
// 	}	
// 	else if (strcmp(arg1, "ilc") == 0) {
// 		ilcdbg = val;
// //		if (arg2 && strcmp(arg2, "on") == 0) {
// //			prpt->ilcOnoff = 1;
// //		}
// //		else if (arg2 && strcmp(arg2, "off") == 0) {
// //			prpt->ilcOnoff = 0;
// //		}
// //		printf("%8s","ilc ");
// //		printf("%8s", prpt->ilcOnoff ? "On":"Off");
// //		printf("\n");
//     }
// 	else if (strcmp(arg1, "psa") == 0) {

// 		getPsaBW();	
// 		printf("getPsaBW\n");
		
// //		prpt->sys_xth = val;
		
// //		printf("%8s","xth ");
// //		printf("%8s", showfloat(fwd,prpt->sys_xth));
// //		printf("\n");
// 	}
// 	else if (strcmp(arg1, "xth") == 0) {
// //		prpt->sys_xth = val;
		
// //		printf("%8s","xth ");
// //		printf("%8s", showfloat(fwd,prpt->sys_xth));
// //		printf("\n");
// 	}
// 	else if (strcmp(arg1, "alarm") == 0) {

// 		api_initGpio(AC_ALARM_PIN,0);			// Input Mode
// 		api_initGpio(EXT_ALMOUT_PIN_0,0);		// Input Mode
// 		api_initGpio(EXT_ALMOUT_PIN_1,0);		// Input Mode
// 		api_initGpio(EXT_ALMOUT_PIN_2,0);		// Input Mode
// 		api_initGpio(EXT_ALMOUT_PIN_3,0);		// Input Mode
// 		api_initGpio(EXT_ALMOUT_PIN_4,0);		// Input Mode
// 		api_initGpio(VCC_5V_PG,0);				// Input Mode
// 		api_initGpio(RESERVED_0,0);				// Input Mode
// 		api_initGpio(RESERVED_1,0);				// Input Mode

// 		if (api_getGpio(AC_ALARM_PIN) == 1) {
// 			printf("AC_ALARM_PIN 1 \n");
// 		}
// 		else
// 		{
// 			printf("AC_ALARM_PIN 0 \n");
// 		}
		
// 		if (api_getGpio(EXT_ALMOUT_PIN_0) == 1) {
// 			printf("EXT_ALMOUT_PIN_0 1 \n");
// 		}
// 		else
// 		{
// 			printf("EXT_ALMOUT_PIN_0 0 \n");
// 		}

// 		if (api_getGpio(EXT_ALMOUT_PIN_1) == 1) {
// 			printf("EXT_ALMOUT_PIN_1 1 \n");
// 		}
// 		else
// 		{
// 			printf("EXT_ALMOUT_PIN_1 0 \n");
// 		}
		
// 		if (api_getGpio(EXT_ALMOUT_PIN_2) == 1) {
// 			printf("EXT_ALMOUT_PIN_2 1 \n");
// 		}
// 		else
// 		{
// 			printf("EXT_ALMOUT_PIN_2 0 \n");
// 		}

// 		if (api_getGpio(EXT_ALMOUT_PIN_3) == 1) {
// 			printf("EXT_ALMOUT_PIN_3 1 \n");
// 		}
// 		else
// 		{
// 			printf("EXT_ALMOUT_PIN_3 0 \n");
// 		}

// 		if (api_getGpio(EXT_ALMOUT_PIN_4) == 1) {
// 			printf("EXT_ALMOUT_PIN_4 1 \n");
// 		}
// 		else
// 		{
// 			printf("EXT_ALMOUT_PIN_4 0 \n");
// 		}

// 		if (api_getGpio(VCC_5V_PG) == 1) {
// 			printf("VCC_5V_PG 1 \n");
// 		}
// 		else
// 		{
// 			printf("VCC_5V_PG 0 \n");
// 		}

// 		if (api_getGpio(RESERVED_0) == 1) {
// 			printf("RESERVED_0 1 \n");
// 		}
// 		else
// 		{
// 			printf("RESERVED_0 0 \n");
// 		}

// 		if (api_getGpio(RESERVED_1) == 1) {
// 			printf("RESERVED_1 1 \n");
// 		}
// 		else
// 		{
// 			printf("RESERVED_1 0 \n");
// 		}
// 	}
// 	else if (strcmp(arg1, "modem") == 0) {
// 		if (arg2 && strcmp(arg2, "on") == 0) {
// 			if(val==0) {
// 			    setModemPowerKey(1);
// 			}
// 			else {
// 			    setModemResetKey(1);			    
// 			}
// 			printf("modem %d | on \n", val);
// 		}
// 		else if (arg2 && strcmp(arg2, "off") == 0) {
// 			if(val==0) {
// 			    setModemPowerKey(0);
// 			}
// 			else {
// 			    setModemResetKey(0);			    
// 			}
// 			printf("modem %d | off \n", val);
// 		}
// 		else if (arg2 && strcmp(arg2, "start") == 0) {
// 		    printf("modem start\n");
//             setModemPowerKey(0);//Power Key => low
//             setModemResetKey(1);//Power Key => low
//             sleep(5);
            
//             setModemPowerKey(1);//Power Key => low
//             sleep(1);
//             setModemResetKey(0);// Reset N(active low) '1' => Low, ��� 5�� ����,DSP HW v0.2�� Reset�� �� '1'=>high�� �ΰ��ؾߵǳ�, DSP HW v0.3�� Reset�� �� '0'=>high�� �ΰ��ؾߵ� 
//             sleep(6);
//             setModemPowerKey(0);//Power Key => High		
            		
//             sleep(8);
//             printf("Modem Main Power On..\n");	
// 		}
// 		else if (arg2 && strcmp(arg2, "end") == 0) {
// 		    printf("modem end\n");
//             setModemPowerKey(0);//Power Key => low
//             setModemResetKey(0);//Power Key => low
//             sleep(5);
            
//             setModemPowerKey(1);//Power Key => low
//             sleep(2);
//             setModemPowerKey(0);//Power Key => low
//             sleep(5);
//             setModemResetKey(1);// Reset N(active low) '1' => Low, ��� 5�� ����,DSP HW v0.2�� Reset�� �� '1'=>high�� �ΰ��ؾߵǳ�, DSP HW v0.3�� Reset�� �� '0'=>high�� �ΰ��ؾߵ� 
//             sleep(6);
//             printf("Modem Main Power Off..\n");	
// 		}
// 	}
// 	else if (strcmp(arg1, "led") == 0) {
// 		if (arg2 && strcmp(arg2, "on") == 0) {
// 			setLedOnOff(val, 1);
// 		}
// 		else if (arg2 && strcmp(arg2, "off") == 0) {
// 			setLedOnOff(val, 0);
// 		}
// 	}
// 	else if (strcmp(arg1, "det") == 0) {
// 		if (arg2 && strcmp(arg2, "dl1") == 0) {
// 		    printf("DL0_OUT_DET: ");
// 			system("cat /sys/bus/iio/devices/iio\:device0/in_voltage0_raw");
// 		}
// 		else if (arg2 && strcmp(arg2, "dl2") == 0) {
// 		    printf("DL1_OUT_DET: ");
// 			system("cat /sys/bus/iio/devices/iio\:device0/in_voltage1_raw");
// 		}
// 		else if (arg2 && strcmp(arg2, "ul") == 0) {
// 		    printf("UL_OUT_DET: ");
// 			system("cat /sys/bus/iio/devices/iio\:device0/in_voltage2_raw");
// 		}
// 		else if (arg2 && strcmp(arg2, "all") == 0) {   
// 		    printf("Det0:%d[%d]\n", getAdcValue(0),(getAdcValue(0)*1800)/4095);
// 		    printf("Det1:%d[%d]\n", getAdcValue(1),(getAdcValue(1)*1800)/4095);
// 		    printf("Det2:%d[%d]\n", getAdcValue(2),(getAdcValue(2)*1800)/4095);
// 		    printf("Det3:%d[%d]\n", getAdcValue(3),(getAdcValue(3)*1800)/4095);
// 		    printf("Det4:%d[%d]\n", getAdcValue(4),(getAdcValue(4)*1800)/4095);
// 		    printf("Det5:%d[%d]\n", getAdcValue(5),(getAdcValue(5)*1800)/4095);
// 		    printf("Det6:%d[%d]\n", getAdcValue(6),(getAdcValue(6)*1800)/4095);
// 		    printf("Det7:%d[%d]\n", getAdcValue(7),(getAdcValue(7)*1800)/4095);
			
// 		}
// 	}
// 	else if (strcmp(arg1, "pwr") == 0) {

// 		prpt->dlRfOutputPower[B700M][sb] = getDLOutPwr_B700M();
// 		printf("getDLOutPwr_B700M:[%d]\n", prpt->dlRfOutputPower[B700M][sb]);
// 	}
// 	else if (strcmp(arg1, "bw") == 0) {

// //		bandwidthIdx = 4; //1: 5Mhz, 2: 10Mhz, 3: 15Mhz, 4: 20Mhz
// //		finalCellInfo.rb[0] = 20;

// //		prpt->MainRB[B700M] = val;
// //		prpt->MainRB[B800M] = val;
// //		prpt->MainRB[B1900M] = val;
// //		OneDayMax = 60;
// 		printf("bw:[%d]\n", val);
// 	}		
// 	else if (strcmp(arg1, "plmn") == 0) {
// 		printf("plmn:[%d]\n", val);
// 	}

// 	else if (strcmp(arg1, "rsrp") == 0) {
// 		printf("rsrp:[%d]\n", val);
// 		runRSRPAlc(prpt);

// 	}
// 	else if (strcmp(arg1, "inagc") == 0) {
// 		printf("other:[%d]\n", val);
// 		runLteDlInAgc(prpt);
// 		runLteUlInAgc(prpt);
// 	}
// 	else if (strcmp(arg1, "papr") == 0) {
// 		printf("papr:[%d]\n", val);
// 		runOtherDLInputPaprAlc(prpt);
// 	}
// 	else if (strcmp(arg1, "ver") == 0) {
// //		printf("ver:[%d]\n", val);
// // 	    AtCommand("ver");

// //		getVer();
// 		WebVerInfo();

// 	}
	
// 	return (0);
// }
// #endif

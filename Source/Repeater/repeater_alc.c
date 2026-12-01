// #include <stdio.h>
// #include <stdlib.h>
// #include <ctype.h>
// #include <string.h>
// #include <math.h>
// #include <fcntl.h>
// #include <pthread.h>
// #include <semaphore.h>
// #include <mqueue.h>   
// #include <sys/mman.h>
// #include <sys/types.h>
// #include <sys/ipc.h>
// #include <sys/msg.h>
// #include <sys/stat.h>
// #include <sys/poll.h>
// #include <signal.h>
// #include <time.h>

// #include "stddefs.h"
// #include "repeater.h"
// #include "config.h"
// #include "genlib.h"
// #include "ics.h"
// #include "tbl.h"
// #include "psa.h"
// #include "cal.h"    
// #include "sanity.h"   

// #if 1
// void runSysAlc(struct repeater_struct *prpt);

// #define		DSP_ALC_RANGE	500 // 5dB
// #define		SYS_ALC_RANGE	3000

// short		sys_dl_alc_over_attn[3]={0,0,0};
// short		sys_ul_alc_over_attn[3]={0,0,0};




// #if 1
// void runOtherDLInputPaprAlc(struct repeater_struct *prpt)
// {
// 	int 				band = 0;
// 	s16 alc_level;
// 	struct lte_struct 	*ldev;
// 	int 				err = 0;
// 	short				Curr_pwr = 0;
// 	short				Curr_pwr1 = 0;
// 	static short		attn[3]={0,0,0};
// 	short	 			tmp_gain;
// //	pdev->alc_pk[i]  

// 	for (band=0;band<MAX_BAND;band++) {
// 		ldev = getLteDev(band,SB0);
		

// 		attn[band] = prpt->AdjAtt[DL][band];

// //		if((prpt->papr_sts[band] > 2000)&&(prpt->LmsPwr[DL][band] > -6000))
// 		if((prpt->papr_sts[band] > 2000)&&(ldev->alc_pk[DL] > -2000))
// 		{
// 			attn[band] -= -100;
// 		}
// 		if( attn[band]> 1000)attn[band] = 1000;
// 		prpt->AdjAtt[DL][band] = attn[band];

// 		printf("0 runOtherDLInputPaprAlc[%d]:[%d][%d]>[%d][%d][%d]\n\r",band,prpt->papr_sts[band],ldev->alc_pk[DL],prpt->DdcPwr[DL][band],prpt->LmsPwr[DL][band] ,attn[band]);
// 	}

// 	for (band=0;band<MAX_BAND;band++) {
// 		ldev = getLteDev(band,SB0);

// 		attn[band] = prpt->AdjAtt[UL][band];

// //		if((prpt->ulpapr_sts[band] > 2000)&&(prpt->LmsPwr[UL][band] > -6000))
// 		if((prpt->ulpapr_sts[band] > 2000)&&(ldev->alc_pk[UL] > -2000))
// 		{
// 			attn[band] -= -100;
// 		}

// 		if( attn[band]> 1000)attn[band] = 1000;
// 		prpt->AdjAtt[UL][band] = attn[band];
// 		printf("0 runOtherULInputPaprAlc[%d]:[%d][%d]>[%d][%d][%d]\n\r",band,prpt->ulpapr_sts[band],ldev->alc_pk[UL],prpt->DdcPwr[UL][band],prpt->LmsPwr[UL][band] ,attn[band]);
// 	}

// }


// extern s16 dlpaprMax[3];
// extern s16 ulpaprMax[3];
// #define	SYS_INAGC_RANGE	1200	///1200


// //static void runLteDlInAgc(struct repeater_struct *prpt);
// //static void runLteUlInAgc(struct repeater_struct *prpt);

// void runLteDlInAgc(struct repeater_struct *prpt)
// {
// 	int 				band = 0;
// 	s16 alc_level;
// 	struct lte_struct 	*ldev;
// 	int 				err = 0;
// //	static short		attn[3]={0,0,0};
// 	short		in_attn[3]={0,0,0};
// 	short	 			tmp_gain;

// 	static int 			timeout = 0;
// 	short				Curr_pwr = 0;
// 	short				tmp_limit = 0;
	
// //	static int 			Clearflag = 1;
// 	static short		Clearflag[3]={1,1,1};
// 	static short		init_pwr[3]={0,0,0};

// 	for (band=0;band<MAX_BAND;band++) {
// 		ldev = getLteDev(band,SB0);

// 	 if(prpt->InAlcOnoff == _On)
// 	 {
// 		 if (!(timeout % 5)) 
// 		 {	 //1s
// 			 Curr_pwr = ldev->ddc_pwr[DL] - ldev->lms_pwr[DL];
// 			 in_attn[band] =  prpt->AdjAtt[DL][band];

// 			//if(band == B1900M)
// 			//	 printf("0 tp[%d]:[%d][%d][%d]>[%d]->[%d] \n\r ",band,ldev->ddc_pwr[DL],ldev->lms_pwr[DL],Curr_pwr,ldev->alc_pk[DL],dlpaprMax[band]);

// //			 else if( Curr_pwr1 > 2000)   	 /// Ÿ �� �� �ڻ� �Է� �� 15 dB �� �� �� �� 
// 			 if(( dlpaprMax[band] > 20)&&( ldev->ddc_pwr[DL]> -6000)) 	 /// Ÿ �� �� �ڻ� �Է� �� 15 dB �� �� �� �� 
// 			 {
// 				 in_attn[band] += 100; 
// 			//	 if(band == B1900M)
// 			//		 printf("2 tp[%d]:[%d] \n\r ",band,in_attn[band]);
// 				 if(Clearflag[band] == 1)
// 				 {
// 					 init_pwr[band] = Curr_pwr; 
// 					 Clearflag[band] = 0;
// 				//	 if(band == B1900M)
// 				//		 printf("0 init_pwr[%d]:[%d][%d]\n\r ",band,init_pwr[band] ,Curr_pwr1);
				 
// 				 }
// 			 }
// 			 else if((ldev->alc_pk[DL] > -1000))  /// ALC Peak -10dBm �� �� ADC �� ȣ , ADC ��ȭ �� PAPR�� 20  �� �� �߻� , 
// 			{
// 			  in_attn[band] += 200; 
// 			//   if(band == B1900M)
// 			// 	  printf("1 tp[%d]:[%d] \n\r ",band,in_attn[band]);
// 			}
// //			 else if((ldev->alc_pk[DL] < -1500)&&(prpt->papr_sts[band] < 2000))
// //			 else if( Curr_pwr1 < 1500) 
// 			 else if( (Curr_pwr-200) < init_pwr[band]) 
// 			 {
// ///  UDC ATT������ �� ADC �Է� ���� PAPR -20 ���� �� �� 
// 				 in_attn[band] -= 50;
// 			//	if(band == B1900M)
// 			//		 printf("3 tp[%d]:[%d] \n\r ",band,in_attn[band]);
// 			 }

			 
// 			 if (in_attn[band] > SYS_INAGC_RANGE) {
// 				 in_attn[band] = SYS_INAGC_RANGE;
// 			 }
			 
// 			 if (in_attn[band] < 0) {
// 				 in_attn[band] = 0;
// 			 }
// 			 prpt->AdjAtt[DL][band] = in_attn[band];
// // 			 printf("timeout[%d]:\n\r ",timeout);
// 		 }		 
// 	 }
// 	 else 
// 		 prpt->AdjAtt[DL][band] = 0;
// 		 in_attn[band] = 0;
// 	}
	
// 	timeout++;
// }


// void runLteUlInAgc(struct repeater_struct *prpt)
// {
// 	int 				band = 0;
// 	s16 alc_level;
// 	struct lte_struct 	*ldev;
// 	int 				err = 0;
// //	static short		attn[3]={0,0,0};
// 	short				in_attn[3]={0,0,0};
// 	short	 			tmp_gain;

// 	static int 			timeout = 0;
// 	short				Curr_pwr = 0;
// 	short				tmp_limit = 0;
// 	static short		Clearflag[3]={1,1,1};
// 	static short		init_pwr[3]={0,0,0};


// 	for (band=0;band<MAX_BAND;band++) {
// 		ldev = getLteDev(band,SB0);

// 		if(prpt->InAlcOnoff== _On)
// 		{
// 		if (!(timeout % 2)) 
// 		{	 //1s
// 			Curr_pwr = ldev->ddc_pwr[UL] - ldev->lms_pwr[UL];
// 			in_attn[band] =  prpt->AdjAtt[UL][band];

// //			if(band == B1900M)
// //				printf("0 UL tp[%d]:[%d][%d][%d]>[%d]->[%d][%d] \n\r ",band,ldev->ddc_pwr[UL],ldev->lms_pwr[UL],Curr_pwr,ldev->alc_pk[UL],ulpaprMax[band],init_pwr[band]);


// 			if(( ulpaprMax[band] > 20)&&( ldev->ddc_pwr[UL]> -6000)) 	 /// Ÿ �� �� �ڻ� �Է� �� 15 dB �� �� �� �� 
// 			{
// 				in_attn[band] += 100; 
// //				if(band == B1900M)
// //					printf("2 tp[%d]:[%d] \n\r ",band,in_attn[band]);

// 				if(Clearflag[band] == 1)
// 				{
// 					init_pwr[band] = Curr_pwr; 
// 					Clearflag[band] = 0;
// //					if(band == B1900M)
// //						printf("0 init_pwr[%d]:[%d][%d]\n\r ",band,init_pwr[band] ,Curr_pwr);
// 				}
// 			}
// 			else if((ldev->alc_pk[UL] > -1000)) /// ALC Peak -10dBm �� �� ADC �� ȣ , ADC ��ȭ �� PAPR�� 20  �� �� �߻� ,  
// 			{
// 				in_attn[band] += 200; 
// //				if(band == B1900M)
// //					printf("1 tp[%d]:[%d] \n\r ",band,in_attn[band]);
// 			}

// 			/*
// 			else if( Curr_pwr1 > 1500)   /// Ÿ �� �� �ڻ� �Է� �� 15 dB �� �� �� �� 
// 			{
// 			in_attn[band] += 200; 
// 			// 				 if(band == 1)
// 			// 					 printf("2 tp[%d]:[%d] \n\r ",band,in_attn[band]);
// 			}
// 			*/
// 			//			 else if((ldev->alc_pk[UL] < -1500)&&(prpt->ulpapr_sts[band] < 2000))
// //			else if( Curr_pwr1 < 1500) 
				
// 			else if( (Curr_pwr-400) < init_pwr[band]) 
// 			{
// 			///  UDC ATT������ �� ADC �Է� ���� PAPR -20 ���� �� �� 

// 				in_attn[band] -= 50;
// //				if(band == B1900M)
// //					printf("3 tp[%d]:[%d] \n\r ",band,in_attn[band]);
// 			}

// 			if (in_attn[band] > SYS_INAGC_RANGE) {
// 				in_attn[band] = SYS_INAGC_RANGE;
// 			}

// 			if (in_attn[band] < 0) {
// 				in_attn[band] = 0;
// 			}

// 			prpt->AdjAtt[UL][band] = in_attn[band];
// 			// 			 printf("timeout[%d]:\n\r ",timeout);
// 			}		 
// 		}
// 		else 
// 		{
// 			 prpt->AdjAtt[UL][band] = 0;
// //			 in_attn[band] = 0;
// 		}
// 	}
	
// 	timeout++;
// }
// #endif

// void runRSRPAlc(struct repeater_struct *prpt)
// {
// 	short		attn[3]={0,0,0};

// 	int 				band = 0;
// 	s16 RSRPTargetpwr;
// 	s16 alc_level_pk;
// 	int 				err = 0;
// 	short	 			tmp_gain;
	
// 	RSRPTargetpwr = 2300;
	
// 	for (band=0;band<MAX_BAND;band++) {
// 		for (int sb = 0; sb < MAX_SB; sb++) {
// 				if(band == B700M) {
// 					tmp_gain = MAX_GAIN_60dB;
				
// 				} else {
// 					tmp_gain = MAX_GAIN_70dB;
// 				}
// 				if( prpt->MainRSRP[band] != 0)
// 				{
// 					alc_level_pk = prpt->dlOutputOverLevelTarget[band][sb] - tmp_gain;
// 					err = alc_level_pk - (prpt->MainRSRP[band]*100 + RSRPTargetpwr);
// 					if (err < 0) {
// 						attn[band] -= err;
// 					}
// 					prpt->rsrpAlc_Att[band] = attn[band];
// 				}
// 				else prpt->rsrpAlc_Att[band] = 0;

// 				printf("sys_dl_dnc_tot[%d]:[%d][%d][%d]\n\r",band,prpt->dlOutputOverLevelTarget[band][sb],tmp_gain,alc_level_pk);
// 				printf("err[%d]:[%d][%d][%d][%d][%d]\n\r",band,alc_level_pk,prpt->MainRSRP[band]*100,RSRPTargetpwr,err,prpt->rsrpAlc_Att[band]);

// 		}
// 	}
// }

// /* DL ALC 
//  */
// static void runSysDLAlc(struct repeater_struct *prpt)
// {
// 	static short		attn[3]={0,0,0};
// //	static short		in_attn[3]={0,0,0};
	
// 	int 				err=0;
// 	int 				band;
// 	short	 			tmp_gain, alc_step[3]={0,0,0};
// 	struct lte_struct 	*ldev;
// 	int 				attnMax;

// 	static int 					timeout = 0;
// 	short				Curr_pwr = 0;
// 	short				tmp_limit = 0;

// 	for (band=0;band<MAX_BAND;band++) {
// 		if(prpt->bandAlive[band]) 
// 		{
// 			for (int sb = 0; sb < MAX_SB; sb++) {

// 					/*	ALC Level is the dlOutputOverLevelTarget variable.
// 						We convert this ALC Level variable to an input reference.
// 						For the Downlink Path,  the ALC function is implemented using the Peak power method obtained from Digital.		
// 					*/		
// 					prpt->sys_dl_alc_level_pk[band] = prpt->dlOutputOverLevelTarget[band][sb] + prpt->sys_dl_alc_papr[band];
// 			//		if(band == 0)
// 			//			printf("sys_dl_dnc_tot[%d]:[%d][%d]: [%d] \n\r ",band,prpt->dlOutputOverLevelTarget[band],prpt->sys_dl_alc_papr[band],prpt->sys_dl_alc_level_pk[band]);
// 					if(band == B700M) {
// 						tmp_gain = MAX_GAIN_60dB;
// 					//	tmp_gain = prpt->dlSetGain[band];

// 					} else {
// 						tmp_gain = MAX_GAIN_70dB;
// 					}
// 			//		tmp_gain = prpt->dlSetGain[band];

// 			//		if(band == 0)
// 			//			printf("dlAlcOnoff[%d]:[%d][%d]: [%d] \n\r ",band,prpt->dlAlcOnoff[band],prpt->bandAlive[band],prpt->dlAmpOnoff[band]);

// 					/*	If alc off or not supported by FPGA, the variable is initialized to '0'.
// 					*/		
// 					//	0: OFF, 1: ON 
// 					if (!prpt->dlAlcOnoff[band][sb] || !prpt->bandAlive[band]) {
// 						prpt->sys_dl_dsp_alc_attn[band] = 0;
// 						sys_dl_alc_over_attn[band] = 0;
// 						prpt->sys_dl_dnc_alc_attn[band] = 0;
// 						attn[band] = 0;
						
// 						prpt->sys_dl_Alc_Att[band] = 0;
// 						continue;
// 					}

// 					/*	Even if HPA is Off, ALC should operate according to the input conditions.
// 					*	This is because when HPA is turned on and ALC operation starts, overoutput continues until ALC operation converges.
// 					*/
// 					//if(!prpt->dlAmpOnoff[band]) {
// 					//	continue;	
// 					//}

// 					/*	Input reference operation: alc level - MAX_GAIN = Threshold of input intensity
// 						alc_pwr is located at the rear of dsp att.
// 					*/
// 					ldev = getLteDev(band,SB0);
// 					prpt->sys_dl_dsp_alc_gain[band] = getLteAlcGain(ldev, DL);

// 					err = (prpt->sys_dl_alc_level_pk[band] - tmp_gain + prpt->sys_dl_dsp_alc_gain[band]) - prpt->sys_dl_alc_pk_pwr[band];

// 		//			if(band == 1)
// 		//				printf("err[%d]:[%d]:[%d][%d][%d][%d] \n\r ",band,err,prpt->sys_dl_alc_level_pk[band],tmp_gain,prpt->sys_dl_dsp_alc_gain[band],prpt->sys_dl_alc_pk_pwr[band]);

// 					/* Negative Err : The input power is stronger than the threshold. */
// 					if (err < 0) {
// 						//attn[band] -= err;
// 						attn[band] -= -100;
// 					}

// 		//			attn[band] = prpt->sys_dl_Alc_Att[band];

// 					err = (prpt->sys_dl_alc_level_pk[band] - tmp_gain + prpt->sys_dl_dsp_alc_gain[band] - prpt->sys_dl_alc_offset[band]) - prpt->sys_dl_alc_pk_pwr[band];

// 					/* Positive Err : Less input power than threshold. */
// 					if (err > 0) {
// 						attn[band] -= 50;
// 					}

// 					attnMax = SYS_ALC_RANGE;

// 					if (attn[band] > attnMax) {
// 						attn[band] = attnMax;
// 					}

// 		#if 0
// 					attnMax = 3000 - prpt->sys_dl_dsp_ilc_attn[band];
// 					if (attn[band] > attnMax)
// 						attn[band] = attnMax;
// 		#endif			

// 					if (attn[band] < 0) {
// 						attn[band] = 0;
// 					}

// 		//			if (attn[band] < prpt->rsrpAlc_Att) {
// 		//			    attn[band] = prpt->rsrpAlc_Att;
// 		//			}


// 		//			prpt->sys_dl_Alc_Att[band] = +attn[band];
// 					prpt->sys_dl_Alc_Att[band] = attn[band];



// 					if (prpt->sys_dl_Alc_Att[band] < prpt->rsrpAlc_Att[band]) {
// 						prpt->sys_dl_Alc_Att[band] = prpt->rsrpAlc_Att[band];
// 					}

// 		#if 0
// 					if (attn[band] >= DSP_ALC_RANGE) {
// 						prpt->sys_dl_dsp_alc_attn[band] = DSP_ALC_RANGE + attn[band]%50;
// 						prpt->sys_dl_dnc_alc_attn[band] = attn[band] - prpt->sys_dl_dsp_alc_attn[band];
// 					} else {
// 						prpt->sys_dl_dsp_alc_attn[band] = attn[band];
// 						prpt->sys_dl_dnc_alc_attn[band] = 0;				
// 					}
// 		#endif		

// 					if(attn[band]>= (attnMax - prpt->sys_dl_dnc_attn_offset[band] + prpt->sys_dl_sys_att1[band]))
// 					{
// 						prpt->sys_dl_dnc_alc_attn[band] = (attnMax - prpt->sys_dl_dnc_attn_offset[band]+ prpt->sys_dl_sys_att1[band]);
// 						prpt->sys_dl_dsp_alc_attn[band] = prpt->sys_dl_dnc_attn_offset[band];
// 					}
// 					else
// 					{
// 						prpt->sys_dl_dnc_alc_attn[band] = attn[band];
// 						prpt->sys_dl_dsp_alc_attn[band] = 0;
// 					}

// 			}
// 		}
// 	}
// 	return;	
// }

// static void runSysULAlc(struct repeater_struct *prpt)
// {
// 	static short		attn[3]={0,0,0};
// //	static short		in_attn[3]={0,0,0};

// 	int 				err=0;
// 	int 				err_test=0;

// 	int 				band;
// 	short	 			tmp_gain, alc_step[3]={0,0,0};
// 	struct lte_struct 	*ldev;
// 	static int 					timeout = 0;
// 	short				Curr_pwr = 0;
// 	static short		Curr_pwr1 = 0;
// 	short				tmp_limit = 0;
// 	int 				attnMax;

// 	for (band=0;band<MAX_BAND;band++) {

// 		if(prpt->bandAlive[band]) 
// 		{
// 			for (uint8_t sb = 0; sb < MAX_SB; sb++) {	

// 					/*	ALC Level is the ulOutputOverLevelTarget variable.
// 						We convert this ALC Level variable to an input reference.
// 						For the Uplink Path,  the ALC function is implemented using the Peak power method obtained from Digital.		
// 					*/		

// 					prpt->sys_ul_alc_level[band] = prpt->ulOutputOverLevelTarget[band][sb]+ prpt->sys_ul_alc_papr[band];;  ///800M 8.5dB  7.5

// 					if(band == B700M) {
// 						tmp_gain = MAX_GAIN_60dB;
// 					} else {
// 						tmp_gain = MAX_GAIN_70dB;
// 					}

// 					/*	If alc off or not supported by FPGA, the variable is initialized to '0'.
// 					*/					 
// 					//	0: OFF, 1: ON 
// 					if (!prpt->ulAlcOnoff[band] || !prpt->bandAlive[band]) {
// 						prpt->sys_ul_dsp_alc_attn[band] = 0;
// 						sys_ul_alc_over_attn[band] = 0;
// 						attn[band] = 0;
// 						prpt->sys_ul_dnc_alc_attn[band] = 0;
// 						prpt->sys_ul_Alc_Att[band] = 0;
// 						continue;
// 					}

// 					/*	Even if HPA is Off, ALC should operate according to the input conditions.
// 					*	This is because when HPA is turned on and ALC operation starts, overoutput continues until ALC operation converges.
// 					*/
// 					//if(!prpt->ulAmpOnoff[band]) {
// 					//	continue;	
// 					//}

// 			///		printf("runSysULAlc[%d]\n\r ",band);

// 					/*	Input reference operation: alc level - MAX_GAIN = Threshold of input intensity
// 						alc_pwr is located at the rear of dsp att.
// 					*/
// 					ldev = getLteDev(band,SB0);			
// 					prpt->sys_ul_dsp_alc_gain[band] = getLteAlcGain(ldev, UL);

// 					err = (prpt->sys_ul_alc_level[band] - tmp_gain + prpt->sys_ul_dsp_alc_gain[band]) - prpt->sys_ul_alc_pwr[band];
// 			//		err = (prpt->sys_ul_alc_level[band] - tmp_gain + prpt->sys_ul_dsp_alc_gain[band]) - prpt->LmsPwr[UL][band] + 200;



// 			//		if(band == 1)
// 			//		printf("err[%d]:[%d]:[%d][%d][%d]:[%d][%d] \n\r ",band,err,prpt->sys_ul_alc_level[band],tmp_gain,prpt->sys_ul_dsp_alc_gain[band],prpt->sys_ul_alc_pwr[band],prpt->LmsPwr[UL][band]);

// 					/* Negative Err : The input power is stronger than the threshold. */
// 					if (err < 0) {
// 						//attn[band] -= err;
// 						attn[band] -= -100;
// 					}
// 		//			if(band == 1)
// 		//				printf("err[%d]:[%d]:[%d][%d][%d]:[%d][%d]>[%d][%d][%d][%d][%d] \n\r ",band,err,prpt->sys_ul_alc_level[band],tmp_gain,prpt->sys_ul_dsp_alc_gain[band],prpt->sys_ul_alc_pwr[band],ldev->alc_pk[UL],err_test,attn[band],in_attn[band],prpt->ulpapr_sts[band],Curr_pwr1);

// 					err = (prpt->sys_ul_alc_level[band] - tmp_gain + prpt->sys_ul_dsp_alc_gain[band] - prpt->sys_ul_alc_offset[band]) - prpt->sys_ul_alc_pwr[band];
// 			//		err = (prpt->sys_ul_alc_level[band] - tmp_gain + prpt->sys_ul_dsp_alc_gain[band] - prpt->sys_ul_alc_offset[band]) - prpt->LmsPwr[UL][band];

// 					/* Positive Err : Less input power than threshold. */
// 					if (err > 0) {
// 						attn[band] -= 50;
// 					}


// 					if (attn[band] > 3000) {
// 						attn[band] = 3000;
// 					}

// 					if (attn[band] < 0) {
// 						attn[band] = 0;
// 					}

// 			//		printf("err[%d]:[%d]:[%d][%d][%d]:[%d][%d]->[%d] \n\r ",band,err,prpt->sys_ul_alc_level[band],tmp_gain,prpt->sys_ul_dsp_alc_gain[band],prpt->sys_ul_alc_pwr[band],prpt->LmsPwr[UL][band],attn[band]);
// 		//			prpt->sys_ul_Alc_Att[band] = attn[band];




// 					if (attn[band] >= prpt->sys_ul_sys_att1[band]) {
// 						prpt->sys_ul_Alc_Att[band] = attn[band];
// 					}
// 					else
// 					{
// 						prpt->sys_ul_Alc_Att[band] = 0;

// 					}
// 		//			if(band == 0)
// 		//					printf("sys_ul_sys_att1[%d]:[%d]:[%d][%d]\n\r ",band,prpt->sys_ul_sys_att1[band],prpt->sys_ul_Alc_Att[band]);

// 		//			if (prpt->sys_dl_Alc_Att[band] < prpt->rsrpAlc_Att[band]) {
// 		//			    prpt->sys_dl_Alc_Att[band] = prpt->rsrpAlc_Att[band];
// 		//			}
				
// 		//			attn[band] = attn[band] + in_attn[band];

// 					if(attn[band]>= (SYS_ALC_RANGE - prpt->sys_ul_dnc_attn_offset[band]))
// 					{
// 						prpt->sys_ul_dnc_alc_attn[band] = (SYS_ALC_RANGE - prpt->sys_ul_dnc_attn_offset[band]);
// 						prpt->sys_ul_dsp_alc_attn[band] = prpt->sys_ul_dnc_attn_offset[band];
// 					}
// 					else
// 					{
// 						prpt->sys_ul_dnc_alc_attn[band] = attn[band];
// 						prpt->sys_ul_dsp_alc_attn[band] = 0;
// 					}
// 			}
// 		}
// 	}
// 	timeout++;
// 	return;	
// }

// void runSysAlc(struct repeater_struct *prpt)
// {
// 	int			band;

// // 		runRSRPAlc(prpt);

// 	/* Other Iput ALC */

// //	runOtherDLInputPaprAlc(prpt);

// 	/* DL ALC */
// 	runSysDLAlc(prpt);
	
// 	/* UL ALC */
// 	runSysULAlc(prpt);

// 	runLteDlInAgc(prpt);
// 	runLteUlInAgc(prpt);

// }
// #else 
// /*	
// void runSysAlc(struct repeater_struct *prpt)
// {	
// 	return;
// }
// */

// #endif

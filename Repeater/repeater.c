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
#include <sys/signal.h>

#include <time.h>
#include <pthread.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <linux/sched.h>
#include <unistd.h>
#include "repeater.h"
#include "config.h"
// #include "tbl.h"

#include <sys/ipc.h>
#include <sys/shm.h>
#include <dirent.h>
#include <errno.h>
#include "lte.h"
#include "tbl.h"

#include "kSnmpMain.h"
#include "protocol_private.h"
#include "plmn.h"

// #include "web_sv_udp.h"

unsigned int totalTimes = 1;
int flagTrigerStart  =  0;

/*
 *	Operating Time
 */
FILE *fp_uptime;


#define SHMKEY	  2222
#define FW_SAU_VERSION	  "0.02"

//#define SHMKEY	  3333

int shmid;
int	LICENSE_TYPE;

u16 PLMN_TxCount_B700M[4]= {0,};
u16 PLMN_RxCount_B700M[4]= {0,};

u16 PLMN_TxCount_B800M[4]= {0,};
u16 PLMN_RxCount_B800M[4]= {0,};

u16 PLMN_TxCount_B1900M[4]= {0,};
u16 PLMN_RxCount_B1900M[4]= {0,};

//static s16 Init_sys_dl_dnc_alc_attn[3] = {3000,3000,3000};;
//static s16 Init_sys_ul_dnc_alc_attn[3] = {3000,3000,3000};;
s16 Init_sys_dl_dnc_alc_attn[3] = {3000,3000,3000};
s16 Init_sys_ul_dnc_alc_attn[3] = {3000,3000,3000};
int flagPLMNDecodeAutomatic= 0; //0: manual, 1: automatic

extern getFpgaVerInt(uint8_t buf[3]);

/*
 *	Declaring a repeater structure To get the shared memory address, assign it to a pointer variable.
 */
struct repeater_struct *rpt_ptr;

/*
 * repeater structure variable acquisition function
 */
struct repeater_struct *getRptDev(void)
{	
	return rpt_ptr;
}

/*
 * System call to attach shared memory to a process's address space in Linux
 */
void openSharedDeviceMem(void)
{
	void *shmaddr = (void *)0;

	printf("repeater_struct Size : %d \n", sizeof(struct repeater_struct));
	shmid = shmget((key_t)SHMKEY, sizeof(struct repeater_struct), 0666 | IPC_CREAT);
//	shmid = shmget((key_t)SHMKEY, sizeof(struct repeater_struct), 0666 | IPC_CREAT | IPC_EXCL);
	if (shmid < 0) {
		printf("shmget failed[%d]\n",shmid);
		//shmctl(shmid, IPC_RMID, NULL);  // 기존 메모�? ??�거
		exit(1);
	}
	
	shmaddr = shmat(shmid, (void *)0, 0);
	if (shmaddr == (void *)-1) {
		printf("shmat failed : -1");
		exit(-1);
	}
	
	rpt_ptr = (struct repeater_struct *)shmaddr;
}

extern int getDLOutPwr_B700M(void);
extern int getULOutPwr_B700M(void);
extern int getDLOutPwr_B3(void);
extern int getULOutPwr_B3(void);
extern int getDLOutPwr_B1(void);
extern int getULOutPwr_B1(void);

extern int			CurrAlarmCnt[44];
short				paprsts[3];
int cntClear = 0;

void AdcRead_Buffer(struct repeater_struct *pdev)
{
	for (uint8_t sb = 0; sb < MAX_SB; sb++) {
		
			// tbd: check sb and mnoId
			pdev->dlOutputVolt[B700M][sb] = (getAdcValue(0)*1800)/4095;
			pdev->dlOutputVolt[B800M][sb] = (getAdcValue(1)*1800)/4095;
			pdev->dlOutputVolt[B1900M][sb]	= (getAdcValue(2)*1800)/4095;

			pdev->ulOutputVolt[B700M][sb] = (getAdcValue(3)*1800)/4095;	///2440  1.3V
			pdev->ulOutputVolt[B800M][sb]	= (getAdcValue(4)*1800)/4095;	 
			pdev->ulOutputVolt[B1900M][sb]	= (getAdcValue(5)*1800)/4095;	///749	 0.88V
		//	pdev->SuperCapVolt		= ((getAdcValue(6)*1800)/4095);	///*1.8
			pdev->SuperCapVolt		= ((getAdcValue(6)*5000)/4095);	///*1.8

			pdev->dlRfOutputPower[B700M][sb] = getDLOutPwr_B700M() + pdev->dlOutputOffset[B700M][sb];
			pdev->ulRfOutputPower[B700M][sb] = getULOutPwr_B700M() + pdev->ulOutputOffset[B700M][sb];
			
			pdev->dlRfOutputPower[B800M][sb] = getDLOutPwr_B3() + pdev->dlOutputOffset[B800M][sb];
			pdev->ulRfOutputPower[B800M][sb] = getULOutPwr_B3() + pdev->ulOutputOffset[B800M][sb];
			
			pdev->dlRfOutputPower[B1900M][sb] = getDLOutPwr_B1() + pdev->dlOutputOffset[B1900M][sb];
			pdev->ulRfOutputPower[B1900M][sb] = getULOutPwr_B1() + pdev->ulOutputOffset[B1900M][sb];

	}
}

u16 Peak_Det(u16 *aptr,u16 nlen)
{
    int i= 0;
	u16 ret;
	
	ret = aptr[0];
	for(i = 0; i < nlen; i++)
	{
		if(ret < aptr[i])
		{
			ret = aptr[i];
		}
	}
	return ret;
}

s16 dlpaprMax[3];
s16 ulpaprMax[3];

void papr_rpt(struct repeater_struct *pdev)
{
	int					 band;  		
	struct lte_struct 	*ldev;

	int 				 j; 		

	static s16 dlpaprsts[3][5];
	static s16 ulpaprsts[3][5];
	static s16 papr_cnt = 0;
	s16 pwr[3] = {0,};
//	printf("Tp :[%d] \n",papr_cnt);

	for(band=0;band<MAX_BAND;band++) {
		/*	Check whether FPGA supports 800/1.7G/2.1G respectively.
			MAX_BAND[3]
			B80(0), B17(1), B21(2)
		*/
		ldev = getLteDev(band,SB0);

//		paprsts[band] = ldev->papr[DL]/100 - 13;	///100RB 13�� ���� 
//		if(paprsts[band] <= 0 )
//			paprsts[band] = 0;
		
//		if(paprsts[band] >= 7 )
//			paprsts[band] = 7;

//		pdev->papriso[band] = paprsts[band];		///Isolation Offset

		pdev->papr_sts[band] = ldev->papr[DL];		///Isolation value		
		pdev->ulpapr_sts[band] = ldev->papr[UL];	///Isolation value

		dlpaprsts[band][papr_cnt] = ldev->papr[DL]/100;
		ulpaprsts[band][papr_cnt] = ldev->papr[UL]/100;
	}


	if( papr_cnt >= 5)
	{
//		{
//			printf("PAPR 0 : ");
//	
//			for(j = 0 ; j < 5;j++)
//				printf("[%d]",ulpaprsts[B800M][j]);
//		}
//		
//		printf("\n");
		papr_cnt = 0;
		pwr[0] = Peak_Det(dlpaprsts[B700M],5);
		pwr[1] = Peak_Det(dlpaprsts[B800M],5);
		pwr[2] = Peak_Det(dlpaprsts[B1900M],5);
		dlpaprMax[0] = pwr[0];
		dlpaprMax[1] = pwr[1];
		dlpaprMax[2] = pwr[2];

		ulpaprMax[0] = Peak_Det(ulpaprsts[B700M],5);
		ulpaprMax[1] = Peak_Det(ulpaprsts[B800M],5);
		ulpaprMax[2] = Peak_Det(ulpaprsts[B1900M],5);
	
//		printf("ulpaprMax 0 :[%d][%d][%d] \n",ulpaprMax[0],ulpaprMax[1],ulpaprMax[2]);
	}

	papr_cnt++;
	

}




void run_rpt(struct repeater_struct *pdev)
{
	int					 band;
	struct lte_struct 	*ldev;
	time_t 				t;
	int LteVersion;
	double uptime = 0.0;
	double init_uptime = 0.0;
	static u32 init_minutes = 0;
	static u32 save_minutes;
	static int time_init = 1;
	static u8 powerOffAlarm_init = 1;
	int					 i;  		
	s16 dsp_alc_attn;
	static double uptimeCurr = 0.0;
	int					 c_timer;  		
	s16 CurrIso;


	/* Current Operating Time */
    if (fp_uptime != NULL) {
		u32 Time_temp;

		rewind(fp_uptime);
    	fflush(fp_uptime);

        fscanf(fp_uptime, "%lf", &uptime);
        u32 minutes = ((u32)uptime / 60);
		if(time_init)
		{
			init_minutes = minutes;
			time_init = 0;
			pdev->OperatingTime_clean = 0;

			if (loadRepeaterInfo(pdev)) {
				save_minutes = (u32)strtoul(pdev->OperatingTime, NULL, 10); // base 10
			}
		}
		Time_temp = (save_minutes + minutes - init_minutes - pdev->OperatingTime_clean);		
		sprintf(pdev->OperatingTime, "%d", Time_temp);	

		if (pdev->powerOffAlarm == 1)
		{ 
			if (powerOffAlarm_init)
			{
				saveRepeaterInfo(pdev);
				powerOffAlarm_init = 0;
				uptimeCurr = uptime;
				
			//	printf("0 powerOffAlarm_init[%d]\n",powerOffAlarm_init);
			}
			c_timer = (uptime - uptimeCurr);
			if(c_timer > 200) c_timer = 200;
				
//			if( pdev->Reserved_109[0] <= 200)
			{
				pdev->Reserved_109[0] = (u8)c_timer;
			}
			
			if( pdev->Reserved_109[0] > 200) pdev->Reserved_109[0]= 200;
//			printf("1 uptime[%lf][%lf][%d]\n",uptime,uptime - uptimeCurr,pdev->Reserved_109[0]);
		}

//		printf("0 uptime[%lf][%d]\n",uptime,powerOffAlarm_init);

//      printf("OperatingTime[%lf][%d][%d][%d]\n",uptime,minutes,init_minutes,(minutes - init_minutes));
    } else {
        printf("Unable to open /proc/uptime\n");
    }

	/*Current Time(Real Time) (R) */
	time(&t);
	strftime(rpt_ptr->RealTime,20,"%y-%m-%d %T",localtime(&t));

	/* System Temperture,*/
	// pdev->temperature  = getTempSensor() + pdev->TempOffset;

	for(band=0;band<MAX_BAND;band++) {
		for (uint8_t sb = 0; sb < MAX_SB; sb++) {			
			/*	Check whether FPGA supports 800/1.7G/2.1G respectively.
				MAX_BAND[3]
				B80(0), B17(1), B21(2)
			*/
			ldev = getLteDev(band,SB0);
			pdev->bandAlive[band] = isLteBandAlive(ldev);
			if( pdev->Bandwidth[band][sb]== BAND_Off)
				pdev->bandAlive[band] = 0;

			/* 800M MaxGain 60dB, 1.7Ghz/2.1Ghz Max Gain 70dB
			*/
			if(pdev->bandAlive[band]) {
				if(band == B700M) {
					pdev->dlGain[band][sb] 	= MAX_GAIN_60dB;			
					pdev->ulGain[band][sb] 	= MAX_GAIN_60dB;			
				} else {
					pdev->dlGain[band][sb]	= MAX_GAIN_70dB;		
					pdev->ulGain[band][sb]	= MAX_GAIN_70dB;			
				}			

				/*	Get the system DL input signal level
					pdev->sys_dl_input_pwr[band] (average Power)  => Used SNMP, GUI Display
				*/


				
				pdev->dlInputPwr[band][sb]	= ldev->lms_pwr[DL];
				pdev->dlInputPwr[band][sb]	-= pdev->dlDncGain[band];
				pdev->dlInputPwr[band][sb]	-= pdev->sys_dl_dnc_gain_offset[band];
				pdev->dlInputPwr[band][sb]	+= pdev->sys_dl_dsp_alc_attn[band];
				pdev->dlInputPwr[band][sb]	+= pdev->sys_dl_Alc_Att[band];
				pdev->dlInputPwr[band][sb]	+= pdev->sys_dl_sys_att1[band];
				pdev->dlInputPwr[band][sb]	+= pdev->AdjAtt[DL][band];		// other signal Atten
				if( pdev->dlInputPwr[band][sb] <= -8500)
				      pdev->dlInputPwr[band][sb] = -8500;

				/*	Get the DL system Output signal level
					pdev->sys_dl_output_pwr[band] (average Power) : Monitoring purposes
				*/
				if(pdev->AmpOnoff[band] == _Off)
				{
					pdev->dlOutputPwr[band][sb] = N0_Signal;	// N0_Signal
				} else {
					pdev->dlOutputPwr[band][sb] = ldev->alc_pwr[DL];
					pdev->dlOutputPwr[band][sb] += pdev->dlUpcGain[band];
					pdev->dlOutputPwr[band][sb] += pdev->sys_dl_upc_gain_offset[band];
					pdev->dlOutputPwr[band][sb] -= pdev->sys_dl_dsp_ilc_attn[band];	
					
					pdev->dlOutputPwr[band][sb]	+= pdev->AdjAtt[DL][band];		// other signal Atten
				}
									
				/*	Get the system UL input signal level
					pdev->sys_ul_input_pk_pwr[band] (peak Power) : Monitoring purposes
				*/		
	//				ldev->alc_setp[i]
	///				ldev->alc_gain[i]
				dsp_alc_attn = 1204 - ldev->alc_gain[UL];
	//			if(band == B700M)printf("0 dsp_alc_attn[%d][%d][%d] \n\r ",band,ldev->alc_gain[UL],dsp_alc_attn);

				
				pdev->ulInputPwr[band]	= ldev->lms_pwr[UL];
				pdev->ulInputPwr[band]	-= pdev->ulDncGain[band];
				pdev->ulInputPwr[band]	-= pdev->sys_ul_dnc_gain_offset[band];
				pdev->ulInputPwr[band]	+= pdev->sys_ul_dsp_alc_attn[band];
				pdev->ulInputPwr[band]	+= pdev->sys_ul_Alc_Att[band];
				
	//			pdev->ulInputPwr[band]	+= pdev->sys_ul_sys_att1[band];
				pdev->ulInputPwr[band]	+= pdev->AdjAtt[UL][band]; 		// other signal Atten
				pdev->ulInputPwr[band]	+= dsp_alc_attn; 				// other signal Atten
				if(pdev->sys_ul_Alc_Att[band] != 3000)
					pdev->ulInputPwr[band]	+= pdev->sys_ul_sys_att1[band];

				if( pdev->ulInputPwr[band] <= -8500)pdev->ulInputPwr[band] = -8500;


				/*	Get the UL FPGA ALC Block signal level
					pdev->sys_dl_alc_pwr[band] (average Power) : Monitoring purposes
				*/
				if(pdev->AmpOnoff[band] == _Off)
				{
					pdev->ulOutputPwr[band][sb] = N0_Signal;
				} else {
					pdev->ulOutputPwr[band][sb]	= ldev->alc_pwr[UL];
					pdev->ulOutputPwr[band][sb]	+= pdev->ulUpcGain[band];
					pdev->ulOutputPwr[band][sb]	+= pdev->sys_ul_upc_gain_offset[band];
					pdev->ulOutputPwr[band][sb] -= pdev->sys_dl_dsp_ilc_attn[band];
					pdev->ulOutputPwr[band][sb]	+= pdev->AdjAtt[UL][band];		// other signal Atten
				}

				paprsts[band] = ldev->papr[DL]/100 - 13;	///100RB 13ÀÌ ±âÁØ 
				if(paprsts[band] <= 0 )
					paprsts[band] = 0;
				
				if(paprsts[band] >= 7 )
					paprsts[band] = 7;

				pdev->papriso[band] = paprsts[band];		///Isolation Offset
	//			pdev->papriso[band] = (dlpaprMax[band]-13);		///Isolation Offset

		
				pdev->papr_sts[band] = ldev->papr[DL];		///Isolation value		
				pdev->ulpapr_sts[band] = ldev->papr[UL];	///Isolation value
	//			if(band == B1900M)printf("0 dlpaprMax[%d][%d][%d] \n\r ",band,(dlpaprMax[2]-13),paprsts[band]);

				if(pdev->AmpoffReason[band] == _Off)ldev->iso[DL] = -4000;
	//			if(band == 2)
	//				printf("iso[%d][%d]>[%d]\n",band,ldev->iso[DL],pdev->ISO[DL][band]);


				/* Down Link Gain */
				if(pdev->AmpOnoff[band] == _On) {
					/*	Get the system DL/UL Gain
					*/
					pdev->dlGain[band][sb]  -= MAX(pdev->sys_dl_sys_att1[band], pdev->sys_dl_Alc_Att[band]);
					pdev->dlGain[band][sb]  -= pdev->sys_dl_dsp_ilc_attn[band];		//// ILC ATT
					
					pdev->ulGain[band][sb]  -= MAX(pdev->sys_ul_sys_att1[band], pdev->sys_ul_Alc_Att[band]);
					pdev->ulGain[band][sb]  -= pdev->sys_dl_dsp_ilc_attn[band];		//// ILC ATT

					if(band == B700M) {
						if( pdev->dlGain[band][sb] <= 3000)
							pdev->dlGain[band][sb]  = 3000;	// Min Gain
						
						if( pdev->ulGain[band][sb] <= 3000)
							pdev->ulGain[band][sb]  = 3000;	// Min Gain
					} else {

						if( pdev->dlGain[band][sb] <= 4000)
							pdev->dlGain[band][sb] = 4000;	// Min Gain
						
						if( pdev->ulGain[band][sb] <= 4000)
							pdev->ulGain[band][sb]  = 4000;	// Min Gain
					}

					/* display Only */
					pdev->ISO[DL][band] = ldev->iso[DL];
	#if 0
					if((ldev->papr[DL] < 1700)&&(ldev->lms_pwr[DL] > -6500))
					{
						pdev->ISO[UL][band] = ldev->iso[DL];
					}
	//				else 
	//					pdev->ISO[UL][band] = -4000;

	#endif
	//				if( pdev->IsoLimit[band] > pdev->ISO[DL][band]) CurrIso = 0;
	//				else CurrIso = pdev->ISO[DL][band] - pdev->IsoLimit[band];

					
	#if 1
					pdev->Isolation[band] = pdev->dlGain[band][sb];
					pdev->Isolation[band] -= ldev->iso[DL];
	//				pdev->Isolation[band] -= pdev->ISO[UL][band];
	#endif

	#if 0
					if(band == B700M) {
						pdev->Isolation[band] = pdev->dlGain[band];
						pdev->Isolation[band] += 4000 - CurrIso;
					}
					else
					{
						pdev->Isolation[band] = pdev->dlGain[band];
						pdev->Isolation[band] += 4000 - CurrIso;
					}

	#endif
					if(pdev->papriso[band] > 2)	// PARR�� 15dB���� ũ��, 
						pdev->Isolation[band] += pdev->papriso[band]*100; ///PAPR 1�� 3dB ����
				//	if(pdev->papriso[band] > 2)	// PARR�� 15dB���� ũ��, 
				//		pdev->Isolation[band] -= pdev->papriso[band]*100; ///PAPR 1�� 3dB ����
					
					if(band == B700M) {
						if(pdev->Isolation[band]>= 10000)
							pdev->Isolation[band]= 10000;
						
						if(pdev->Isolation[band]<= 4000)
							pdev->Isolation[band]= 4000;
					}
					else
					{
						if(pdev->Isolation[band]>= 11000)
							pdev->Isolation[band]= 11000;

						if(pdev->Isolation[band]<= 5000)
							pdev->Isolation[band]= 5000;
					}

				}
				else {
					if(band == B700M) {
						pdev->dlGain[band][sb] = 3000;	// Min Gain
						pdev->ulGain[band][sb]  = 3000;	// Min Gain
					} else {
						pdev->dlGain[band][sb]  = 4000;	// Min Gain
						pdev->ulGain[band][sb]  = 4000;	// Min Gain
					}
				}

				pdev->DdcPwr[DL][band]			= ldev->ddc_pwr[DL]; //Web UI  Display purpose, transferred to shared memory.
				pdev->DdcPwr[UL][band]			= ldev->ddc_pwr[UL]; //Web UI  Display purpose, transferred to shared memory.

				pdev->LmsPwr[DL][band]			= ldev->lms_pwr[DL]; //Web UI  Display purpose, transferred to shared memory.
				pdev->LmsPwr[UL][band]			= ldev->lms_pwr[UL]; //Web UI  Display purpose, transferred to shared memory.

				pdev->sys_dl_alc_pwr[band]		= ldev->alc_pwr[DL]; //Web UI  Display purpose, transferred to shared memory.
				pdev->sys_ul_alc_pwr[band]		= ldev->alc_pwr[UL]; //Web UI  Display purpose, transferred to shared memory.

				pdev->sys_dl_alc_pk_pwr[band]	= ldev->att_pk[DL];  //Web UI  Display purpose, transferred to shared memory.

				pdev->sys_dl_dsp_alc_gain[band]	= ldev->alc_gain[DL]; //Web UI  Display purpose, transferred to shared memory.
				pdev->sys_ul_dsp_alc_gain[band]	= ldev->alc_gain[UL]; //Web UI  Display purpose, transferred to shared memory.

				//if(band == 0)
				//	printf("sys_ul_dsp_alc_gain[%d]\n",pdev->sys_ul_dsp_alc_gain[band]);
				pdev->AlcSetp[DL][band] 		= ldev->alc_setp[DL]; //Web UI	Display purpose, transferred to shared memory.
				pdev->AlcSetp[UL][band] 		= ldev->alc_setp[UL]; //Web UI	Display purpose, transferred to shared memory.

				pdev->AdjPwr[DL][band] 		= ldev->AdjPwr[DL]; 
				pdev->AdjPwr[UL][band] 		= ldev->AdjPwr[UL]; 

			}
		}
	}

#if 0
	pdev->dlOutputVolt[B700M] = (getAdcValue(0)*1800)/4095;
	pdev->dlOutputVolt[B800M]  = (getAdcValue(1)*1800)/4095;;
	pdev->dlOutputVolt[B1900M] 	= (getAdcValue(2)*1800)/4095;;

	pdev->ulOutputVolt[B700M] = (getAdcValue(3)*1800)/4095;;  ///2440  1.3V
	pdev->ulOutputVolt[B800M] 	= (getAdcValue(4)*1800)/4095;;   
	pdev->ulOutputVolt[B1900M] 	= (getAdcValue(5)*1800)/4095;;  ///749   0.88V

	pdev->dlRfOutputPower[B700M] = getDLOutPwr_B700M() + pdev->dlOutputOffset[B700M];
	pdev->ulRfOutputPower[B700M] = getULOutPwr_B700M() + pdev->ulOutputOffset[B700M];
	
	pdev->dlRfOutputPower[B800M] = getDLOutPwr_B3() + pdev->dlOutputOffset[B800M];
	pdev->ulRfOutputPower[B800M] = getULOutPwr_B3() + pdev->ulOutputOffset[B800M];
	
	pdev->dlRfOutputPower[B1900M] = getDLOutPwr_B1() + pdev->dlOutputOffset[B1900M];
	pdev->ulRfOutputPower[B1900M] = getULOutPwr_B1() + pdev->ulOutputOffset[B1900M];
#endif
// PLMN ����� �뵵, �ý��ۿ� ������ ����.
#if 1
	if(cntClear)
	{
		for(i=0;i<4;i++)
		{
			PLMN_TxCount_B700M[i] = 0;
			PLMN_RxCount_B700M[i] = 0;
			PLMN_TxCount_B1900M[i] = 0;
			PLMN_RxCount_B1900M[i] = 0;
			PLMN_TxCount_B800M[i] = 0;
			PLMN_RxCount_B800M[i] = 0;
		}
		cntClear= 0;
	}

	for(i=0;i<4;i++)
	{
		pdev->PLMN_TxCount_B700M[i] = PLMN_TxCount_B700M[i];
		pdev->PLMN_RxCount_B700M[i] = PLMN_RxCount_B700M[i];
		pdev->PLMN_TxCount_B1900M[i] = PLMN_TxCount_B1900M[i];
		pdev->PLMN_RxCount_B1900M[i] = PLMN_RxCount_B1900M[i];
		pdev->PLMN_TxCount_B800M[i] = PLMN_TxCount_B800M[i];
		pdev->PLMN_RxCount_B800M[i] = PLMN_RxCount_B800M[i];
	}
#endif
}

/* setLteDspAttn()
 * DL/UL LTE Dsp Att �? Usr Att ??�어
 * DSp Att :att gain, dsp alc attn, ssaw attn, in agc attn 보상
 * USR ATT: sys attn1,sys attn2, temp reward
 */
//static void setIcsDspAttn_new(struct repeater_struct *prpt)
static void setIcsDspAttn(struct repeater_struct *prpt)
{
    int 						band,sb;
    int							i;
	struct  lte_struct			*ldev; 
	struct 	tbl_list 			*ptbl;
    short						dsp_att=0; 			
    short						dsp_usr=0;
    static 	short				cal_temp=0,pre_temp=0;
    static 	short				usr_def[2] ={3000,3000}; 	

	for (band=0;band<MAX_BAND;band++) {
		if(prpt->bandAlive[band])
		{
///		Downlink	/////
			// DL DSP Atten
			ldev = getLteDev(band,0);
			dsp_att	 = ldev->att_gain[DL];					/* 0dB */
			dsp_att -= prpt->sys_dl_dsp_alc_attn[band];		/* dB  */

			setLteAttGain(ldev,DL,dsp_att);

			// DL USER Atten
			/*	System Atten is applied to Usr Block.
				It is applied to ALC's Digital Atten ATT Block.
				System Atten must be canceled in proportion to the operation of Digital ALC.
				The system cancels only the amount set in Atten.
			*/
			dsp_usr  = prpt->sys_dl_Alc_Att[band];		/* alc DSP attn */ 
	//		dsp_usr -= prpt->sys_dl_sys_att1[band];   	/* System attn */ 
			if (dsp_usr > 0)
				dsp_usr = 0;

			dsp_usr += prpt->dl_dsp_att_user_init[band]; 				/* ??�득 ??�어??? => user_init */
			dsp_usr -= prpt->sys_dl_dsp_ilc_attn[band];		/* dB  */  //// ILC ATT
			dsp_usr += prpt->AdjAtt[DL][band];


			cal_temp = prpt->temperature;
			
			if(prpt->temperature > pre_temp-2 && prpt->temperature < pre_temp)
				cal_temp = pre_temp;		
			pre_temp = cal_temp;	

			if(band == B700M)
				ptbl = dlTempAtt_B18;	
			else if(band == B800M)
					ptbl = dlTempAtt_B3;	
			else if(band == B1900M)
					ptbl = dlTempAtt_B1;	

			{
				for(i=0;i<ptbl->header.size;i++) {
					if (cal_temp < ptbl->idx[i]/1) {
						break;
					}
				}
				if (i == 0) {
					prpt->dlTempAttn[band] = ptbl->val[0] * 1;
				}
				else if (i == ptbl->header.size) {
					prpt->dlTempAttn[band] = ptbl->val[ptbl->header.size - 1] * 1;
				}
				else {
					prpt->dlTempAttn[band] = ptbl->val[i] * 1;
				}
	//			if(band == B700M)
	//				printf("1 cal_temp[%d][%d][%d]>[%d] \n\r",i,cal_temp,ptbl->idx[i],prpt->dlTempAttn[band]);
			}

			dsp_usr -= prpt->dlTempAttn[band]; 				/* Temperature Atten*/

			if(dsp_usr >2400)
				dsp_usr =2400;

			setLteUsrGain(ldev,DL,dsp_usr);     
	//		printf("1 setLteUsrGain[%d][%d] \n\r",band,dsp_usr);

	/////////////////////////
	///		Uplink		/////
	/////////////////////////

			// UL DSP Atten
			dsp_att  = ldev->att_gain[UL];					/* 0dB */
			dsp_att -= prpt->sys_ul_dsp_alc_attn[band];		/* dB  */
			setLteAttGain(ldev,UL,dsp_att);

			// DL USER Atten
			dsp_usr  = prpt->sys_ul_Alc_Att[band];		/* alc attn??? 감긴만큼 ??�해준???.*/ 
	//		dsp_usr -= prpt->sys_ul_sys_att1[band];   		/* System attn */ 

			if (dsp_usr > 0)                                  			
				dsp_usr = 0;    

			dsp_usr += prpt->ul_dsp_att_user_init[band];				/* ??�득 ??�어??? */
			dsp_usr -= prpt->sys_dl_dsp_ilc_attn[band];					/* dB  */  //// ILC ATT
//			if(band == B1900M)printf("0 setLteUsrGain[%d][%d][%d] \n\r ",band,dsp_usr,prpt->AdjAtt[UL][band]);
			dsp_usr += prpt->AdjAtt[UL][band];


			if(band == B700M)
				ptbl = ulTempAtt_B18;	
			else if(band == B800M)
					ptbl = ulTempAtt_B3;	
			else if(band == B1900M)
					ptbl = ulTempAtt_B1;	
			
			for(i=0;i<ptbl->header.size;i++) {
				if (cal_temp < ptbl->idx[i]/1) {
	//					printf("1 cal_temp[%d][%d][%d] \n\r",i,cal_temp,ptbl->idx[i]);
					break;
				}
			}
			if (i == 0) {
				prpt->ulTempAttn[band] = ptbl->val[0] * 1;
			}
			else if (i == ptbl->header.size) {
				prpt->ulTempAttn[band] = ptbl->val[ptbl->header.size - 1] * 1;
			}
			else {
				prpt->ulTempAttn[band] = ptbl->val[i] * 1;
			}
	//		printf("1 cal_temp[%d][%d][%d]>[%d] \n\r",i,cal_temp,ptbl->idx[i],prpt->dlTempAttn[band]);
			dsp_usr -= prpt->ulTempAttn[band];				/* temperature */

//			if(band == B1900M)printf("1 setLteUsrGain[%d][%d] \n\r ",band,dsp_usr);
			if(dsp_usr >2400)
				dsp_usr =2400;

			setLteUsrGain(ldev,UL,dsp_usr);
		}
	}
}

/* setSysAttn()
 * DL/UL DNC Atten ??�용
 * DNC Atten : dnc alc atten, dnc attn, dnc attn offset , in agc attn
 */
//static void setSysAttn_new(struct repeater_struct *prpt)

static void setSysAttn(struct repeater_struct *prpt)
{
    int							i,band;
    short						dnc_tot=0; 	

    static 	short				dnc_def[MAX_BAND][2] ={3000,3000,3000,3000,3000,3000};
//    static 	short				pre_att[MAX_BAND][2] ={0,0,0,0,0,0};
    static 	short				pre_att[MAX_BAND][2] ={3100,3100,3100,3100,3100,3100};
	
	
	for (band=0; band<MAX_BAND; band++) {
		if(prpt->bandAlive[band]) 
		{
	/////////////////////////////////////////////////
	// DownLink
	/////////////////////////////////////////////////
#if 0
			if((prpt->AmpOnoff[band]==_Off)&&(prpt->AmpoffReason[band]== _Off)) {
				confdlDncRfAttn(band, DL, 3000, 1);
				confulDncRfAttn(band, UL, 3000, 1);
				continue;	
			}
#endif
	
			dnc_tot  = prpt->sys_dl_dnc_alc_attn[band];		/* SYS ALC ??�작??? ??�한 RF DNC ATT�?  */
			dnc_tot += prpt->sys_dl_dnc_attn_offset[band];	/* DNC Gain 보상??? */
			dnc_tot += prpt->sys_dl_sys_att1[band];   		/* System attn */ 
			dnc_tot += prpt->AdjAtt[DL][band];		/* DNC Gain 보상??? */

			//dnc_def[band][DL]-= 50;		// initial Atten 30 => 0dB
			
			//if (dnc_def[band][DL] < 0)
			//	dnc_def[band][DL] = 0;
			
			if (dnc_tot > 3000)
				dnc_tot = 3000;
		
			prpt->sys_dl_dnc_tot[band] = dnc_tot;   			/* CLI??�서 �? attn ??�마??? 먹었??��?? ??�인??�기 ??�한 변???  */

//			printf("sys_dl_dnc_tot[%d][%d][%d] \n\r ",band,prpt->sys_dl_dnc_tot[band],dnc_tot);
				
			/* ??�꺼번에 RF ATT??? ??�정??�다. */		
			if (dnc_tot != pre_att[band][DL]) {		
//				printf("sys_dl_dnc_tot[%d][%d][%d] \n\r ",band,prpt->sys_dl_dnc_tot[band],dnc_tot);
			//	confdlDncRfAttn(band, DL, dnc_tot, 1);
			}


			
			pre_att[band][DL] = dnc_tot;
				
	/////////////////////////////////////////////////
	// UpLink
	/////////////////////////////////////////////////
			dnc_tot  = prpt->sys_ul_dnc_alc_attn[band];			/* SYS ALC ??�작??? ??�한 DNC ATT�? 0~10 dB 범위 */
			dnc_tot += prpt->sys_ul_dnc_attn_offset[band];		/* DNC Gain 보상??? */ 
			dnc_tot += prpt->sys_ul_sys_att1[band];   	/* System attn */ 
			dnc_tot += prpt->AdjAtt[UL][band];		/* DNC Gain 보상??? */

			//dnc_tot += dnc_def[1];			
			//dnc_def[band][UL]-= 50;
			
			//if (dnc_def[band][UL] < 0)
			//	dnc_def[band][UL] = 0;
				
				
			if (dnc_tot > 3000)
				dnc_tot = 3000;
				
			prpt->sys_ul_dnc_tot[band] = dnc_tot;   			    /* CLI??�서 �? attn ??�마??? 먹었??��?? ??�인??�기 ??�한 변???  */

//			printf("sys_dl_dnc_tot[%d][%d][%d] \n\r ",band,prpt->sys_ul_dnc_tot[band],dnc_tot);
			
			/* ??�꺼번에 RF ATT??? ??�정??�다. */
			if (dnc_tot != pre_att[band][UL]) {		
				//confulDncRfAttn(band, UL, dnc_tot, 1);
			}
			
			pre_att[band][UL] = dnc_tot;
		}		
	}
}

/*
	seconds_sleep
*/
void seconds_sleep(unsigned seconds)
{ 
  
    int err; 
    struct timeval tv; 
  
    tv.tv_sec=seconds; 
  
    tv.tv_usec=0; 
    
    do{   
		err=select(0,NULL,NULL,NULL,&tv); 
    }while(err<0 && errno==EINTR); 
} 

/*
Because PLMN decode rate is not 100%, 
so if decode correctly, it will save that value, when each time decode successfully, the value will be updated.
If after 10 consecutive times it fails to decode, it will reset that value to 0.
*/
#define MAX_PLMN_NOT_DECODE_CONTINUE 20

int cntMainCellB700M = 0;
int cntSub1CellB700M = 0;
int cntSub2CellB700M = 0;

int cntMainCellB3 = 0;
int cntSub1CellB3 = 0;
int cntSub2CellB3 = 0;

int cntMainCellB1 = 0;
int cntSub1CellB1 = 0;
int cntSub2CellB1 = 0;

//#define MAX_SINR_AVARAGE 50
#define MAX_SINR_AVARAGE 30		//50

int MainSINRArray[MAX_BAND][MAX_SINR_AVARAGE] = {0};
int cntMainSINRArray[MAX_BAND] = {0};
int enMainSINRAvg[MAX_BAND] = {0};

int sub1SINRArray[MAX_BAND][MAX_SINR_AVARAGE] = {0};
int cntSub1SINRArray[MAX_BAND] = {0};
int enSub1SINRAvg[MAX_BAND] = {0};

int sub2SINRArray[MAX_BAND][MAX_SINR_AVARAGE] = {0};
int cntSub2SINRArray[MAX_BAND] = {0};
int enSub2SINRAvg[MAX_BAND] = {0};

#define OFFSET_SINR_B700M 3 //800M
#define OFFSET_SINR_B3 4 //1.7G
#define OFFSET_SINR_B1 4 //2.1G
void plmnRepeaterInfo_1(int bandIdx, int numCelId)
{
	//cell0
	int idxMainCell = 0;
	int idxSub1Cell = -1;
	int idxSub2Cell = 0;
	int i = 0;
	if(numCelId == 3)
	{
		for (i = 1; i < 3; i++) {
			if (finalCellInfo.rb[i] > finalCellInfo.rb[idxMainCell] || (finalCellInfo.rb[i] == finalCellInfo.rb[idxMainCell] && finalCellInfo.rsrp[i] > finalCellInfo.rsrp[idxMainCell]))
			{
				idxMainCell = i;
			}
		}
		for (i = 1; i < 3; i++) {
			if (finalCellInfo.rb[i] < finalCellInfo.rb[idxSub2Cell] || (finalCellInfo.rb[i] == finalCellInfo.rb[idxSub2Cell] && finalCellInfo.rsrp[i] < finalCellInfo.rsrp[idxSub2Cell]))
			{
				idxSub2Cell = i;
			}
		}

		for (i = 0; i < 3; i++) {
			if (i != idxMainCell && i != idxSub2Cell) {
				idxSub1Cell = i;
				break;
			}
		}
	}
	else if(numCelId == 2)
	{
		if (finalCellInfo.rb[0] > finalCellInfo.rb[1] || (finalCellInfo.rb[0] == finalCellInfo.rb[1] && finalCellInfo.rsrp[0] > finalCellInfo.rsrp[1] )) 
		{
			idxMainCell = 0;
			idxSub1Cell = 1;
			idxSub2Cell = 2;
		}else
		{
			idxMainCell = 1;
			idxSub1Cell = 0;
			idxSub2Cell = 2;
		}
	}
	else if(numCelId == 1)
	{
		idxMainCell = 0;
		idxSub1Cell = 1;
		idxSub2Cell = 2;
		if(finalCellInfo.pci[idxMainCell] == rpt_ptr->Sub1PCI[bandIdx])
		{
			rpt_ptr->Sub1PCI[bandIdx] = 0;
			rpt_ptr->Sub1RB[bandIdx] = 0;
			rpt_ptr->Sub1RSRP[bandIdx] = 0;
			rpt_ptr->Sub1RSRQ[bandIdx] = 0;
			rpt_ptr->Sub1SINR[bandIdx] = 0;
		}

	}else
	{
		finalCellInfo.pci[idxMainCell] = 0;
	}

//	printf("0 band [%d][%d][%d][%d]>[%d]\n",bandIdx,finalCellInfo.rsrp[idxMainCell],rpt_ptr->dlDncGain[bandIdx],rpt_ptr->sys_dl_dnc_gain_offset[bandIdx],rpt_ptr->MainRSRP[bandIdx]);
//	printf("0 band [%d]: [%d]>[%d]\n",bandIdx,finalCellInfo.rsrp[idxMainCell],rpt_ptr->MainRSRP[bandIdx]);

	// printf("band %d_cellMain: %d _idxMainCell %d\n",bandIdx,finalCellInfo.pci[idxMainCell],idxMainCell);
	if(finalCellInfo.pci[idxMainCell] != 0 && finalCellInfo.rsrp[idxMainCell] != 0)
	{
		rpt_ptr->MainPCI[bandIdx] = finalCellInfo.pci[idxMainCell];
		rpt_ptr->MainRB[bandIdx] = finalCellInfo.rb[idxMainCell];

		rpt_ptr->MainRSRP[bandIdx] = finalCellInfo.rsrp[idxMainCell];

		rpt_ptr->MainRSRQ[bandIdx] = finalCellInfo.rsrq[idxMainCell];
		// rpt_ptr->MainRSSI[bandIdx] = finalCellInfo.rssi[idxMainCell];
		#if 0
		rpt_ptr->MainSINR[bandIdx] = finalCellInfo.sinr[idxMainCell];
		#else //Calculate SINR average
		if(enMainSINRAvg[bandIdx] == 0)
		{
			if(cntMainSINRArray[bandIdx] == 0)
			{
				rpt_ptr->MainSINR[bandIdx] = finalCellInfo.sinr[idxMainCell];
			}else
			{
				int sum = 0;
				for(i = 0; i < cntMainSINRArray[bandIdx]; i++)
				{
					sum += MainSINRArray[bandIdx][i];
					// printf("%d,",MainSINRArray[bandIdx][i]);
				}
				rpt_ptr->MainSINR[bandIdx] =  (sum / cntMainSINRArray[bandIdx]);
				// printf("band %d MainSINR AVG: %d\n", bandIdx,  (sum / cntMainSINRArray[bandIdx]));
			}
		}
		else // Calculate the average of SINR
		{
			int sum = 0;
			for(i = 0; i < MAX_SINR_AVARAGE; i++)
			{
				sum += MainSINRArray[bandIdx][i];
				// printf("%d,",MainSINRArray[bandIdx][i]);
			}
			rpt_ptr->MainSINR[bandIdx] =  (sum / MAX_SINR_AVARAGE);
			// printf("band %d MainSINR AVG: %d\n", bandIdx,  (sum / MAX_SINR_AVARAGE));
		}
		#if 1
			if(rpt_ptr->MainSINR[bandIdx]!=0)
				rpt_ptr->MainSINR[bandIdx] += 3; 
		#endif

		// Store SINR value to array
		MainSINRArray[bandIdx][cntMainSINRArray[bandIdx]] = finalCellInfo.sinr[idxMainCell];
		cntMainSINRArray[bandIdx]++;
		if(cntMainSINRArray[bandIdx] >= MAX_SINR_AVARAGE)
		{
			enMainSINRAvg[bandIdx] = 1;
			cntMainSINRArray[bandIdx] = 0;
		}
		#endif

		//Update PLMN and NEID
		if(finalCellInfo.plmn != 0)
		{
			rpt_ptr->MainPlmn[bandIdx] = finalCellInfo.plmn;
			rpt_ptr->MainNeid[bandIdx] = finalCellInfo.eNbId;

			rpt_ptr->SubPlmn[bandIdx][0] = finalCellInfo.SubPlmn[0];
			rpt_ptr->SubPlmn[bandIdx][1] = finalCellInfo.SubPlmn[1];
			rpt_ptr->SubPlmn[bandIdx][2] = finalCellInfo.SubPlmn[2];

			
//			rpt_ptr->FreqOffset[bandIdx] = finalCellInfo.FreqOffset[bandIdx];
//			printf("FreqOffset [%d]:[%d]\n", bandIdx,rpt_ptr->FreqOffset[bandIdx]);
		}
		
		// rpt_ptr->PLMNFrequency[bandIdx] = finalCellInfo.plmnCenterFrequency[bandIdx];
		rpt_ptr->PLMNFrequency[bandIdx] = finalCellInfo.plmnCenterFrequency[idxMainCell];
		
		finalCellInfo.sss_main_idx = finalCellInfo.sss_idx[idxMainCell];
		finalCellInfo.cell_main = finalCellInfo.pci[idxMainCell];
		
		if(bandIdx == B700M)
		{
			cntMainCellB700M = 0;
		}
		else if(bandIdx == B800M)
		{
			cntMainCellB3 = 0;
		}
		else if(bandIdx == B1900M)
		{
			cntMainCellB1 = 0;
		}
	}else
	{
		
		if(bandIdx == B700M)
		{
			//printf("cntMainCellB700M %d\n", cntMainCellB700M);
			if((cntMainCellB700M > MAX_PLMN_NOT_DECODE_CONTINUE) )
			{
				rpt_ptr->MainPCI[bandIdx] = 0;
				rpt_ptr->MainRB[bandIdx] = 0;
				rpt_ptr->MainRSRP[bandIdx] = 0;
				rpt_ptr->MainRSRQ[bandIdx] = 0;
				// rpt_ptr->MainRSSI[bandIdx] = 0;
				rpt_ptr->MainSINR[bandIdx] = 0;
				rpt_ptr->MainPlmn[bandIdx] = 0;
				rpt_ptr->MainNeid[bandIdx] = 0;
				rpt_ptr->PLMNFrequency[bandIdx] =0;
				cntMainCellB700M = 0;
			}
			else
			{
				cntMainCellB700M++;
			}
		}

		if(bandIdx == B800M)
		{
			if(cntMainCellB3 > MAX_PLMN_NOT_DECODE_CONTINUE)
			{
				rpt_ptr->MainPCI[bandIdx] = 0;
				rpt_ptr->MainRB[bandIdx] = 0;
				rpt_ptr->MainRSRP[bandIdx] = 0;
				rpt_ptr->MainRSRQ[bandIdx] = 0;
				// rpt_ptr->MainRSSI[bandIdx] = 0;
				rpt_ptr->MainSINR[bandIdx] = 0;
				rpt_ptr->MainPlmn[bandIdx] = 0;
				rpt_ptr->MainNeid[bandIdx] = 0;
				rpt_ptr->PLMNFrequency[bandIdx] = 0;
				cntMainCellB3 = 0;
			}
			else
			{
				cntMainCellB3++;
			}
		}
		if(bandIdx == B1900M)
		{
			if(cntMainCellB1 > MAX_PLMN_NOT_DECODE_CONTINUE)
			{
				rpt_ptr->MainPCI[bandIdx] = 0;
				rpt_ptr->MainRB[bandIdx] = 0;
				rpt_ptr->MainRSRP[bandIdx] = 0;
				rpt_ptr->MainRSRQ[bandIdx] = 0;
				// rpt_ptr->MainRSSI[bandIdx] = 0;
				rpt_ptr->MainSINR[bandIdx] = 0;
				rpt_ptr->MainPlmn[bandIdx] = 0;
				rpt_ptr->MainNeid[bandIdx] = 0;
				rpt_ptr->PLMNFrequency[bandIdx] = 0;
				cntMainCellB1 = 0;
			}
			else
			{
				cntMainCellB1++;
			}
		}
		
//		printf("2 band [%d]: [%d]>[%d] :[%d][%d][%d]\n",bandIdx,finalCellInfo.rsrp[idxMainCell],rpt_ptr->MainRSRP[bandIdx],cntMainCellB700M,cntMainCellB3,cntMainCellB1);
		
//		printf("2 band [%d][%d][%d][%d]>[%d]\n",bandIdx,finalCellInfo.rsrp[idxMainCell],rpt_ptr->dlDncGain[bandIdx],rpt_ptr->sys_dl_dnc_gain_offset[bandIdx],rpt_ptr->MainRSRP[bandIdx]);
	}

	//cell1
	if(finalCellInfo.pci[idxSub1Cell] != 0 && finalCellInfo.rsrp[idxSub1Cell] != 0 && finalCellInfo.pci[idxMainCell] != finalCellInfo.pci[idxSub1Cell])
	{
		rpt_ptr->Sub1PCI[bandIdx] = finalCellInfo.pci[idxSub1Cell];
		rpt_ptr->Sub1RB[bandIdx] = finalCellInfo.rb[idxSub1Cell];
		rpt_ptr->Sub1RSRP[bandIdx] = finalCellInfo.rsrp[idxSub1Cell];
		rpt_ptr->Sub1RSRQ[bandIdx] = finalCellInfo.rsrq[idxSub1Cell];
		// rpt_ptr->Sub1RSSI[bandIdx] = finalCellInfo.rssi[idxSub1Cell];
		#if 0
		rpt_ptr->Sub1SINR[bandIdx] = finalCellInfo.sinr[idxSub1Cell];
		#else //Calculate SINR average
		if(enSub1SINRAvg[bandIdx] == 0)
		{
			if(cntSub1SINRArray[bandIdx] == 0)
			{
				rpt_ptr->Sub1SINR[bandIdx] = finalCellInfo.sinr[idxSub1Cell];
			}else
			{
				int sum = 0;
				for(i = 0; i < cntSub1SINRArray[bandIdx]; i++)
				{
					sum += sub1SINRArray[bandIdx][i];
					// printf("%d,",sub1SINRArray[bandIdx][i]);
				}
				rpt_ptr->Sub1SINR[bandIdx] =  (sum / cntSub1SINRArray[bandIdx]);
			}
		}
		else // Calculate the average of SINR
		{
			int sum = 0;
			for(i = 0; i < MAX_SINR_AVARAGE; i++)
			{
				sum += sub1SINRArray[bandIdx][i];
				// printf("%d,",sub1SINRArray[bandIdx][i]);
			}
			rpt_ptr->Sub1SINR[bandIdx] =  (sum / MAX_SINR_AVARAGE);
			// printf("band %d Sub1SINR AVG: %d\n", bandIdx,  (sum / MAX_SINR_AVARAGE));
		}

		#if 1
			if(rpt_ptr->Sub1SINR[bandIdx]!=0)
				rpt_ptr->Sub1SINR[bandIdx] += 3; 
		#endif	

		// Store SINR value to array
		sub1SINRArray[bandIdx][cntSub1SINRArray[bandIdx]] = finalCellInfo.sinr[idxSub1Cell];
		cntSub1SINRArray[bandIdx]++;
		if(cntSub1SINRArray[bandIdx] >= MAX_SINR_AVARAGE)
		{
			enSub1SINRAvg[bandIdx] = 1;
			cntSub1SINRArray[bandIdx] = 0;
		}

		#endif
		// rpt_ptr->PLMNFrequency[bandIdx] = finalCellInfo.plmnCenterFrequency[idxSub1Cell];

		if(bandIdx == B700M)
		{
			cntSub1CellB700M = 0;
		}
		else if(bandIdx == B800M)
		{
			cntSub1CellB3 = 0;
		}
		else if(bandIdx == B1900M)
		{
			cntSub1CellB1 = 0;
		}
	}else
	{
		if(bandIdx == B700M)
		{
			if(cntSub1CellB700M > MAX_PLMN_NOT_DECODE_CONTINUE)
			{
				rpt_ptr->Sub1PCI[bandIdx] = 0;
				rpt_ptr->Sub1RB[bandIdx] = 0;
				rpt_ptr->Sub1RSRP[bandIdx] = 0;
				rpt_ptr->Sub1RSRQ[bandIdx] = 0;
				// rpt_ptr->Sub1RSSI[bandIdx] = 0;
				rpt_ptr->Sub1SINR[bandIdx] = 0;
				// rpt_ptr->PLMNFrequency[bandIdx] = 0;
				cntSub1CellB700M = 0;
			}
			else
			{
				cntSub1CellB700M++;
			}
		}
		if(bandIdx == B800M)
		{
			if(cntSub1CellB3 > MAX_PLMN_NOT_DECODE_CONTINUE)
			{
				rpt_ptr->Sub1PCI[bandIdx] = 0;
				rpt_ptr->Sub1RB[bandIdx] = 0;
				rpt_ptr->Sub1RSRP[bandIdx] = 0;
				rpt_ptr->Sub1RSRQ[bandIdx] = 0;
				// rpt_ptr->Sub1RSSI[bandIdx] = 0;
				rpt_ptr->Sub1SINR[bandIdx] = 0;
				// rpt_ptr->PLMNFrequency[bandIdx] = 0;
				cntSub1CellB3 = 0;
			}
			else
			{
				cntSub1CellB3++;
			}
		}
		if(bandIdx == B1900M)
		{
			if((cntSub1CellB1 > MAX_PLMN_NOT_DECODE_CONTINUE) && (bandIdx == B1900M))
			{
				rpt_ptr->Sub1PCI[bandIdx] = 0;
				rpt_ptr->Sub1RB[bandIdx] = 0;
				rpt_ptr->Sub1RSRP[bandIdx] = 0;
				rpt_ptr->Sub1RSRQ[bandIdx] = 0;
				// rpt_ptr->Sub1RSSI[bandIdx] = 0;
				rpt_ptr->Sub1SINR[bandIdx] = 0;
				// rpt_ptr->PLMNFrequency[bandIdx] = 0;
				cntSub1CellB1 = 0;
			}
			else
			{
				cntSub1CellB1++;
			}
		}
	}

	//cell2
	if(finalCellInfo.pci[idxSub2Cell] != 0 && finalCellInfo.rsrp[idxSub2Cell] != 0 && finalCellInfo.pci[idxMainCell] != finalCellInfo.pci[idxSub2Cell])
	{
		rpt_ptr->Sub2PCI[bandIdx] = finalCellInfo.pci[idxSub2Cell];
		rpt_ptr->Sub2RB[bandIdx] = finalCellInfo.rb[idxSub2Cell];
		rpt_ptr->Sub2RSRP[bandIdx] = finalCellInfo.rsrp[idxSub2Cell];
		rpt_ptr->Sub2RSRQ[bandIdx] = finalCellInfo.rsrq[idxSub2Cell];
		// rpt_ptr->Sub2RSSI[bandIdx] = finalCellInfo.rssi[idxSub2Cell];
		#if 0
		rpt_ptr->Sub2SINR[bandIdx] = finalCellInfo.sinr[idxSub2Cell];
		#else //Calculate SINR average
		if(enSub2SINRAvg[bandIdx] == 0)
		{
			if(cntSub2SINRArray[bandIdx] == 0)
			{
				rpt_ptr->Sub2SINR[bandIdx] = finalCellInfo.sinr[idxSub2Cell];
			}else
			{
				int sum = 0;
				for(i = 0; i < cntSub2SINRArray[bandIdx]; i++)
				{
					sum += sub2SINRArray[bandIdx][i];
					// printf("%d,",sub1SINRArray[bandIdx][i]);
				}
				rpt_ptr->Sub2SINR[bandIdx] =  (sum / cntSub2SINRArray[bandIdx]);
			}
		}
		else // Calculate the average of SINR
		{
			int sum = 0;
			for(i = 0; i < MAX_SINR_AVARAGE; i++)
			{
				sum += sub2SINRArray[bandIdx][i];
				// printf("%d,",sub2SINRArray[bandIdx][i]);
			}
			rpt_ptr->Sub2SINR[bandIdx] =  (sum / MAX_SINR_AVARAGE);
			// printf("band %d Sub2SINR AVG: %d\n", bandIdx,  (sum / MAX_SINR_AVARAGE));
		}

		// Store SINR value to array
		sub2SINRArray[bandIdx][cntSub2SINRArray[bandIdx]] = finalCellInfo.sinr[idxSub2Cell];
		cntSub2SINRArray[bandIdx]++;
		if(cntSub2SINRArray[bandIdx] >= MAX_SINR_AVARAGE)
		{
			enSub2SINRAvg[bandIdx] = 1;
			cntSub2SINRArray[bandIdx] = 0;
		}

		#endif
		// rpt_ptr->PLMNFrequency[bandIdx] = finalCellInfo.plmnCenterFrequency[idxSub2Cell];

		if(bandIdx == B700M)
		{
			cntSub2CellB700M = 0;
		}
		else if(bandIdx == B800M)
		{
			cntSub2CellB3 = 0;
		}
		else if(bandIdx == B1900M)
		{
			cntSub2CellB1 = 0;
		}
	}else
	{
		if(bandIdx == B700M)
		{
			if(cntSub2CellB700M > MAX_PLMN_NOT_DECODE_CONTINUE)
			{
				rpt_ptr->Sub2PCI[bandIdx] = 0;
				rpt_ptr->Sub2RB[bandIdx] = 0;
				rpt_ptr->Sub2RSRP[bandIdx] = 0;
				rpt_ptr->Sub2RSRQ[bandIdx] = 0;
				// rpt_ptr->Sub2RSSI[bandIdx] = 0;
				rpt_ptr->Sub2SINR[bandIdx] = 0;
				cntSub2CellB700M = 0;
				// rpt_ptr->PLMNFrequency[bandIdx] = 0;
			}
			else
			{
				cntSub2CellB700M++;
			}
		}
		if(bandIdx == B800M)
		{
			if(cntSub2CellB3 > MAX_PLMN_NOT_DECODE_CONTINUE)
			{
				rpt_ptr->Sub2PCI[bandIdx] = 0;
				rpt_ptr->Sub2RB[bandIdx] = 0;
				rpt_ptr->Sub2RSRP[bandIdx] = 0;
				rpt_ptr->Sub2RSRQ[bandIdx] = 0;
				// rpt_ptr->Sub2RSSI[bandIdx] = 0;
				rpt_ptr->Sub2SINR[bandIdx] = 0;
				cntSub2CellB3 = 0;
				// rpt_ptr->PLMNFrequency[bandIdx] = 0;
			}
			else
			{
				cntSub2CellB3++;
			}
		}
		if(bandIdx == B1900M)
		{
			if(cntSub2CellB1 > MAX_PLMN_NOT_DECODE_CONTINUE)
			{
				rpt_ptr->Sub2PCI[bandIdx] = 0;
				rpt_ptr->Sub2RB[bandIdx] = 0;
				rpt_ptr->Sub2RSRP[bandIdx] = 0;
				rpt_ptr->Sub2RSRQ[bandIdx] = 0;
				// rpt_ptr->Sub2RSSI[bandIdx] = 0;
				rpt_ptr->Sub2SINR[bandIdx] = 0;
				cntSub2CellB1 = 0;
				// rpt_ptr->PLMNFrequency[bandIdx] = 0;
			}
			else
			{
				cntSub2CellB1++;
			}
		}
	}
}


int bandwidthToIndex(int bandwidth)
{
	int idx = 0;
	switch(bandwidth)
	{
		case 5:
			idx = 0;
			break;
		case 10:
			idx = 1;
			break;
		case 15:
			idx = 2;
			break;
		case 20:
			idx = 3;
			break;
		default:
			idx = 0;
			break;
	}
	return idx;
}

int IndexToBW(int idx)
{
	int bw = 0;
	switch(idx)
	{
		case 0:
			bw = 5;
			break;
		case 1:
			bw = 10;
			break;
		case 2:
			bw = 15;
			break;
		case 3:
			bw = 20;
			break;
		default:
			bw = 20;
			break;
	}
	return bw;
}
/*
	milliseconds_sleep
*/
#if 1
void milliseconds_sleep(unsigned long mSec) // 200
{ 
  
    int err; 
    struct timeval tv; 
  
    tv.tv_sec=mSec/1000;   
    tv.tv_usec=(mSec%1000)*1000; 
    
    do{
       err=select(0,NULL,NULL,NULL,&tv); 
  
    }while(err<0 && errno==EINTR); 
  
}
#endif


#if 0
void milliseconds_sleep(unsigned long mSec) // 200
{ 
  
    int err; 
    struct timeval tv; 
//	struct timespec start, end;
//  clock_gettime(CLOCK_MONOTONIC, &start); // ���� �ð� ���
    
    do{
		tv.tv_sec=mSec/1000;   
		tv.tv_usec=(mSec%1000)*1000; 
		
		if (tv.tv_usec >= 1000000) {			
			tv.tv_sec += tv.tv_usec / 1000000;			  
			tv.tv_usec %= 1000000;		
		}

		err=select(0,NULL,NULL,NULL,&tv); 
		if (err < 0 && errno != EINTR) {			
//			perror("select failed");			
			break;		  
		}
    }while(err<0 && errno==EINTR); 
//   clock_gettime(CLOCK_MONOTONIC, &end); // ���� �ð� ���    
//   double elapsed = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;   
//   printf("Start : %lu ms, real: %.3f ms\n", mSec, elapsed * 1000);
}
#endif


#if 0
void milliseconds_sleep(unsigned long mSec) // 200
{ 
  
    int err; 
 //   struct timeval tv; 
    struct timespec ts;
    ts.tv_sec=mSec/1000;   
//    tv.tv_usec=(mSec%1000)*1000; 
	ts.tv_nsec = (mSec % 1000) * 1000000;

	while (nanosleep(&ts, &ts) == -1 && errno == EINTR);
}
#endif

static int InitBw[3];
static int BwCnt[3];

/*
	decode�� ���� ���� �ð��� 5�ʿ� 1����, ��, 15�ʿ� ������Ʈ �Ѵ�.
	repeater Task���� AutoFilterFunction( ) �� 15�ʿ� �ѹ��� ���� ��Ų��.
*/
int OneDayMax = 86400/15;	// 1s , 60s x 60 x 24
void AutoFilterFunction(struct repeater_struct *prpt)
{
	int InitRB[3] = {0,};
 	int i = 0;
	u8 CurrMainRB[3] = {0,};	

//	printf("1 AutoFilterFunction\n\r");
	
	// ���⼭ ����ϴ� prpt->MainRB[i], 
	// ���� Resouce Block ���� �ƴ϶�, PLMN_API.C���� Bandwidth�� ��ȯ�� ���Դϴ�.
	// CurrMainRB�� 0 �̶�� ��, � �ǹ��ϱ��?, Detect �ȵǾ���??
	for(i=0;i<MAX_BAND;i++)
	{
		if( prpt->MainRB[i] == 5) 		CurrMainRB[i] = 1; 
		else if( prpt->MainRB[i] == 10) CurrMainRB[i] = 2; 
		else if( prpt->MainRB[i] == 15) CurrMainRB[i] = 3; 
		else if( prpt->MainRB[i] == 20) CurrMainRB[i] = 4; 
	}


	// prpt->Bandwidth[] , �� ������ �߰�⿡ ���� ����Ǿ� �ִ� ���� filter Bandwidth ��
	//
	for (uint8_t sb = 0; sb < MAX_SB; sb++)
	{	
			if(prpt->AutoFilterOnOff[B700M] == 1)
			{
			
		//		printf("1 AutoFilterOnOff B700M[%d]:[%d][%d][%d]>[%d][%d]\n\r",prpt->AutoFilterOnOff[B700M],prpt->Bandwidth[B700M],prpt->MainRB[B700M],CurrMainRB[B700M],OneDayMax,BwCnt[B700M]);

				// Decoding Bandwidth�� ���� ����� Bandwidth ���� Ŭ ���, �ٷ� ���� ����
				if( prpt->Bandwidth[B700M][sb] < CurrMainRB[B700M] )
				{
		#if 1
					if( CurrMainRB[B700M] <= 2) CurrMainRB[B700M] = 2;
					if( CurrMainRB[B700M] >= 3) CurrMainRB[B700M] = 3;

		#endif
					prpt->Bandwidth[B700M][sb]  = CurrMainRB[B700M] ;
					rpt_Ctrl(prpt);
					saveRepeaterInfo(prpt);
					BwCnt[B700M] = 0;
				}
				// Decoding �� �Ǿ���, ���� �����Ǿ� �ִ� Filter ����, ���� Bandwidth�� �ν��� �ȴٸ�,
				// Decoding �� Bandwidth�� �Ϸ� ���� ������ �ȴٸ�, �׶� ����.
				else if((prpt->Bandwidth[B700M][sb]> CurrMainRB[B700M])&&(CurrMainRB[B700M] != 0))
				{

					BwCnt[B700M] +=1;
					if(BwCnt[B700M]  >= OneDayMax) 
					{
		#if 0
						if( CurrMainRB[B700M] <= 2) CurrMainRB[B700M] = 2;
						if( CurrMainRB[B700M] >= 3) CurrMainRB[B700M] = 3;
		#endif

						prpt->Bandwidth[B700M][sb]  = CurrMainRB[B700M] ;

						rpt_Ctrl(prpt);
						saveRepeaterInfo(prpt);
					}
				}
				else
				{
					BwCnt[B700M] = 0;
				}
			}

			if(prpt->AutoFilterOnOff[B1900M] == 1)
			{
		//		printf("1 AutoFilterOnOff B1900M[%d]:[%d][%d][%d]>[%d][%d]\n\r",prpt->AutoFilterOnOff[B1900M],prpt->Bandwidth[B1900M],prpt->MainRB[B1900M],CurrMainRB[B1900M],OneDayMax,BwCnt[B1900M]);

				if( prpt->Bandwidth[B1900M][sb] < CurrMainRB[B1900M] )
				{
					prpt->Bandwidth[B1900M][sb] = CurrMainRB[B1900M] ;
					rpt_Ctrl(prpt);
					saveRepeaterInfo(prpt);
					
					BwCnt[B1900M] = 0;
				}
				else if((prpt->Bandwidth[B1900M][sb]> CurrMainRB[B1900M])&&(CurrMainRB[B1900M] != 0))
				{

					BwCnt[B1900M] +=1;
					if(BwCnt[B1900M]  >= OneDayMax) 
					{
						prpt->Bandwidth[B1900M][sb] = CurrMainRB[B1900M] ;

						rpt_Ctrl(prpt);
						saveRepeaterInfo(prpt);
					}
				}
				else
				{
					BwCnt[B1900M] = 0;
				}
			}
	}
}



extern int 	psuAlarmflag;
extern int	reset_flag;
extern u16	rpt_task;
#define AC_ALARM_PIN			49  /* */
extern int psu_alarm_check(int cnt);
int	__AC_ALARM;

extern int RepeatAlive(void);

extern int getACAlarm(void);
extern int getPsuAlarm(void);
int psuflag = 0;
int psu_flag = 0;
extern u16 debug_init;
extern int init_dsp(void);

extern int getFPGA_Done(void);

/// Alarm Duration 10 -> 12Sec Alarm �߻� milliseconds_sleep(200)
/// timeout 5 -> 1Sec

static void *repeater(void *p_arg)
{
	struct ics_struct 			*idev;
	static int 					timeout = 0;
	static char 				INIT_ALC = 0; 
	int							led_speed;
	static char 				INIT_Flag = 1; 
	static char 				CurrAlarm; 
	static int 					psutime = 0;
	static char bootcnt = 0;
	static int 					init_Led = 1;
	static int 					initFpga = 1;
	static int CurrPsuAlarm = 0;
	static int CurrAcAlarm = 0;

	usleep(1000000);

	for(;;) {
		/* 200ms*/
		rpt_task = 0;

//		milliseconds_sleep(100);	///200 400mSec Delay  10
		milliseconds_sleep(200);	///200mSec

//		printf("1 psuAlarmflag[%d][%d]>[%d]\n\r",psuAlarmflag,rpt_ptr->psuAlarm,rpt_ptr->Is_Booted);
//		timeout 5 1.5Sec , timeout 3 1.0Sec 

		if (init_Led) 
		{
			if (!(timeout % 5)) 
			{	//1s
				if(bootcnt++ < 10)
				{
					/* �ʱ� Led ����*/
					setInitLed(0);
				}
				else
				{
					init_Led = 0;

					loadRepeaterInfo(rpt_ptr);
					rpt_Ctrl(rpt_ptr);
					flagPLMNDecodeAutomatic = 1;
				}
			 }	
		}

		rpt_ptr->RptAlive = getFPGA_Done();
		CurrPsuAlarm = getPsuAlarm();
		CurrAcAlarm = getACAlarm();
		// if(rpt_ptr->psuAlarmDummy == _On)
		// {
		// 	CurrPsuAlarm = 0;
		// }

		// ���� ���� momentary power outage 
		// Return after getPsuAlarm occurs 
		// ���� ���� Complete blackout
		// After getACAlarm is generated, it remains for 5 seconds and then reports the alarm.� 

		if(debug_init) printf("0 getPsuAlarm[%d],RptAlive[%d],AC Alarm[%d]\n\r",CurrPsuAlarm,rpt_ptr->RptAlive,CurrAcAlarm);
//		printf("0 getPsuAlarm[%d],RptAlive[%d],AC Alarm[%d]\n\r",CurrPsuAlarm,rpt_ptr->RptAlive,CurrAcAlarm);
		if(CurrPsuAlarm == 0) ///CurrPsuAlarm 0�̸� PSU Alarm 
		{
			if(psu_flag == 0) //// PSU Alarm�� �߻� �ϸ� psu_flag�� 1�� ����, ������ �Ǹ� repeter reset
			{
				psu_flag = 1;
				rpt_ptr->AmpOnoff[B700M] = _Off;
				rpt_ptr->AmpOnoff[B800M] = _Off;
				rpt_ptr->AmpOnoff[B1900M] = _Off;

				
				rpt_ptr->AmpoffReason[B700M] = 1;
				rpt_ptr->AmpoffReason[B800M] = 1;
				rpt_ptr->AmpoffReason[B1900M] = 1;

			}	

			if(debug_init) printf("1 getPsuAlarm[%d][%d]>[%d]\n\r",CurrPsuAlarm,psu_flag,rpt_ptr->RptAlive);
		}
		else
		{
			if(psu_flag == 1)
			{
				saveRepeaterInfo(rpt_ptr);

				if(debug_init)printf("2 getPsuAlarm[%d][%d]>[%d]\n\r",CurrPsuAlarm,psu_flag,rpt_ptr->RptAlive);

				system("reboot -f");
				
			}
		}
#if 0
		// DONE_PIN�� 0�̸� FPGA Error,  DONE_PIN�� 1�̸� PGA ���� 
		// FPGA Error(DONE_PIN�� 0) �߻� �� init_dsp(Main.c)�� �Ͽ� FPGA Done Pin�� 1�� �Ǹ� Repeat Reset�� �Ѵ� 
		if( rpt_ptr->RptAlive == 0x0000)
		{
			printf("3 getPsuAlarm[%d],RptAlive[%d],AC Alarm[%d]\n\r",CurrPsuAlarm,rpt_ptr->RptAlive,CurrAcAlarm);
			init_dsp();
			//rpt_ptr->RptAlive = RepeatAlive();
			rpt_ptr->RptAlive = getFPGA_Done();
			
			if( rpt_ptr->RptAlive != 0x0000)
				psu_flag = 1;
		}
#endif		

		/* ---------------------------------------------------------------------*/
		/*		ICS System 
		/* ---------------------------------------------------------------------*/
		// run_ics();	
		run_lte(2000);
		if( init_Led == 0)
		{
			run_rpt(rpt_ptr);
			papr_rpt(rpt_ptr);
		}
		/* System Temperture,*/
//		rpt_ptr->temperature  = getTempSensor() + rpt_ptr->TempOffset;

		/* ----------------------------------------------------------------------
		 * Run Algorithm
		 *	1.  runSysAttn
		 *	2.  runSysAlc  
		 *	3.  runSysInAgc
		 *	4.  setIcsDspAttn 
		 *	5.  setLteDspAttn
		 *	5. 	setSysAttn
		 *	6.  runShutDown 
		 *	7.  OverTempShutdown 
		 *	8.  UnLockPllShutdown
		 *	9. 
		 * ----------------------------------------------------------------------*/ 
		
		/* ----------------------------------------------------------------------
		 *	SYS-ATT 
		 * ----------------------------------------------------------------------*/
		runSysAttn(rpt_ptr);
		/* ----------------------------------------------------------------------
		 *	ALC 
		 * ----------------------------------------------------------------------*/
		 runSysAlc(rpt_ptr); 

		/* ----------------------------------------------------------------------
		 *	ILC  timeout 5 1.0Sec
		 * ----------------------------------------------------------------------*/ 	
		if (!(timeout % 5))  {
			runSysilc(rpt_ptr);  //FPGA�� Fast ILC�� ��ü 
	    }

		/* ----------------------------------------------------------------------
		*	DSP RF ATTN (AGC ����)
		* ----------------------------------------------------------------------*/	
		setIcsDspAttn(rpt_ptr); 
		setSysAttn(rpt_ptr);

		/* ----------------------------------------------------------------------
		 *	LED timeout 5 1.0Sec
		 * ----------------------------------------------------------------------*/
		if (!(timeout % 5))  {
			if( init_Led == 0)
				runLedAlarm(rpt_ptr);
		}	 

		/////ADC ó�� �� ���� �߻� timeout 5 1.0Sec
		if (!(timeout % 5))  {
			AdcRead_Buffer(rpt_ptr);
		}

		if (!(timeout % 5))  { // timeout 5 1.0Sec 
			if( init_Led == 0)
			 	run_alarm_rpt(rpt_ptr);
		}

		/* Shut Down */ // timeout 5 1.5Sec
		if (!(timeout % 5)) {   //1s
		 	runShutDown(rpt_ptr);
		 }		

		if (!(timeout % 60))  { 
		 	AutoFilterFunction(rpt_ptr);
		}
		
		//runFlatCtrl(rpt_ptr);
		// setAntCtrl(rpt_ptr); 

		if(!INIT_ALC){					
			// setAmpOnOff(2,0,rpt_ptr->sys_dl_hpa_onoff);
			// setAmpOnOff(2,1,rpt_ptr->sys_ul_hpa_onoff);		

			// setIcsDacOnOff(idev,DL,rpt_ptr->sys_dl_hpa_onoff);	
			// setIcsDacOnOff(idev,UL,rpt_ptr->sys_ul_hpa_onoff);
									
			INIT_ALC = 1;		 	
		}
		
		if (!(timeout % 300))  { // 300
			//printf("Repeat Task[%d][%d][%d]\n",timeout,CurrAlarmCnt[psuAlarmCnt],psuAlarmflag);
		}
		
        timeout++;

        continue;
	}
}

extern int bandflag;
extern int plmnband;
extern u8 plmnbw;

extern int gIdx3CellDectedted;
extern SIB1_Info resultsSib1; 


extern void log_print_to_file(const char *format, ...);

int PwmDacFlag = 1;
#define AfcCntMax			30		// 5 second

void AFC_Func(int _Band_Index)
{
	static int Band = B1900M;
	static int initAfcFunc= 1;
	static int initAfcCnt = 0;

//	if(Band== B1900M)
//		printf("0 AFC_Func B1900M[%d][%d]:[%d]\n", rpt_ptr->FreqOffset[B1900M],initAfcFunc,initAfcCnt);
	if((rpt_ptr->FreqOffset[B1900M] >= 2000) ||( rpt_ptr->FreqOffset[B1900M] <= -2000))
	{
		if(initAfcFunc == 1)
		{
		//	initAfcFunc = 0;
			rpt_ptr->AFCOnOff[B1900M] = _On;
			Band = B1900M;
		}
		printf("1[%d] AFC_Func B1900M[%d][%d]:[%d]>[%d]\n",Band,rpt_ptr->FreqOffset[B1900M],initAfcFunc,initAfcCnt,rpt_ptr->AFCOnOff[B1900M]);
	}

	if((Band == B700M)&&(rpt_ptr->AFCOnOff[B700M] == _On))
	{
		printf("AFCOnOff B700M [%d][%d]>[%x][%d]\n", Band,rpt_ptr->FreqOffset[B700M],rpt_ptr->PwmDac,initAfcCnt);

		if((( rpt_ptr->FreqOffset[B700M] > -200)&&( rpt_ptr->FreqOffset[B700M] < 200))||(initAfcCnt > AfcCntMax))
		{
			printf("0 AFCOnOff B700M [%d][%d]>[%x]\n", Band,rpt_ptr->FreqOffset[B700M],rpt_ptr->PwmDac);
			rpt_ptr->AFCOnOff[B700M] = _Off;
			bandflag = 0;
			initAfcFunc = 1;
			initAfcCnt = 0;
		}
		else if( rpt_ptr->FreqOffset[B700M] > 1000)
		{
			if( PwmDacFlag == 1)
			{
				rpt_ptr->PwmDac +=0x100;
				PwmDacFlag = 0;
				setPwmDac(rpt_ptr->PwmDac);
				printf("1 AFCOnOff B700M [%d][%d]>[%x]\n", Band,rpt_ptr->FreqOffset[B700M],rpt_ptr->PwmDac);
			}
		}
		else if( rpt_ptr->FreqOffset[B700M] > 500)
		{
			if( PwmDacFlag == 1)
			{
				rpt_ptr->PwmDac +=0x50;
				PwmDacFlag = 0;
				
				setPwmDac(rpt_ptr->PwmDac);
				printf("2 AFCOnOff B700M [%d][%d]>[%x]\n", Band,rpt_ptr->FreqOffset[B700M],rpt_ptr->PwmDac);
			}
		}	
		else if( rpt_ptr->FreqOffset[B700M] > 100)
		{
			if( PwmDacFlag == 1)
			{
				rpt_ptr->PwmDac +=0x10;
				PwmDacFlag = 0;
				
				setPwmDac(rpt_ptr->PwmDac);
				printf("3 AFCOnOff B700M [%d][%d]>[%x]\n", Band,rpt_ptr->FreqOffset[B700M],rpt_ptr->PwmDac);
			}
		}		
		else if( rpt_ptr->FreqOffset[B700M] < -1000)
		{
			if( PwmDacFlag == 1)
			{
				rpt_ptr->PwmDac -=0x100;
				PwmDacFlag = 0;
				
				setPwmDac(rpt_ptr->PwmDac);
				printf("4 AFCOnOff B700M [%d][%d]>[%x]\n", Band,rpt_ptr->FreqOffset[B700M],rpt_ptr->PwmDac);
			}
		}
		else if( rpt_ptr->FreqOffset[B700M] < -500)
		{
			if( PwmDacFlag == 1)
			{
				rpt_ptr->PwmDac -=0x50;
				PwmDacFlag = 0;
				
				setPwmDac(rpt_ptr->PwmDac);
				printf("5 AFCOnOff B700M [%d][%d]>[%x]\n", Band,rpt_ptr->FreqOffset[B700M],rpt_ptr->PwmDac);
			}
		}	
		else if( rpt_ptr->FreqOffset[B700M] < -100)
		{
			if( PwmDacFlag == 1)
			{
				rpt_ptr->PwmDac -=0x10;
				PwmDacFlag = 0;
				
				setPwmDac(rpt_ptr->PwmDac);
				printf("6 AFCOnOff B700M [%d][%d]>[%x]\n", Band,rpt_ptr->FreqOffset[B700M],rpt_ptr->PwmDac);
			}
		}
	}

	if((Band == B1900M)&&(rpt_ptr->AFCOnOff[B1900M] == _On))
	{
		initAfcCnt++;

		printf("AFCOnOff B1900M [%d][%d]>[%x][%d]\n", Band,rpt_ptr->FreqOffset[B1900M],rpt_ptr->PwmDac,initAfcCnt);

		if((( rpt_ptr->FreqOffset[B1900M] > -200)&&( rpt_ptr->FreqOffset[B1900M] < 200))||(initAfcCnt > AfcCntMax))
		{
			printf("0 AFCOnOff B1900M [%d][%d]>[%x]\n", Band,rpt_ptr->FreqOffset[B1900M],rpt_ptr->PwmDac);
			rpt_ptr->AFCOnOff[B1900M] = _Off;
			bandflag = 0;
			initAfcFunc = 1;
			initAfcCnt = 0;
		}
		else if( rpt_ptr->FreqOffset[B1900M] > 1000)
		{
			if( PwmDacFlag == 1)
			{
				rpt_ptr->PwmDac +=0x100;
				PwmDacFlag = 0;
				
				setPwmDac(rpt_ptr->PwmDac);
				printf("1 AFCOnOff B1900M [%d][%d]>[%x]\n", Band,rpt_ptr->FreqOffset[B1900M],rpt_ptr->PwmDac);
			}
		}
		else if( rpt_ptr->FreqOffset[B1900M] > 500)
		{
			if( PwmDacFlag == 1)
			{
				rpt_ptr->PwmDac +=0x50;
				PwmDacFlag = 0;
				
				setPwmDac(rpt_ptr->PwmDac);
				printf("2 AFCOnOff B1900M [%d][%d]>[%x]\n", Band,rpt_ptr->FreqOffset[B1900M],rpt_ptr->PwmDac);
			}
		}	

		else if( rpt_ptr->FreqOffset[B1900M] > 100)
		{
			if( PwmDacFlag == 1)
			{
				rpt_ptr->PwmDac +=0x10;
				PwmDacFlag = 0;
				
				setPwmDac(rpt_ptr->PwmDac);
				printf("3 AFCOnOff B1900M [%d][%d]>[%x]\n", Band,rpt_ptr->FreqOffset[B1900M],rpt_ptr->PwmDac);
			}
		}		
		else if( rpt_ptr->FreqOffset[B1900M] < -1000)
		{
			if( PwmDacFlag == 1)
			{
				rpt_ptr->PwmDac -=0x100;
				PwmDacFlag = 0;
				
				setPwmDac(rpt_ptr->PwmDac);
				printf("4 AFCOnOff B1900M [%d][%d]>[%x]\n", Band,rpt_ptr->FreqOffset[B1900M],rpt_ptr->PwmDac);
			}
		}
		else if( rpt_ptr->FreqOffset[B1900M] < -500)
		{
			if( PwmDacFlag == 1)
			{
				rpt_ptr->PwmDac -=0x50;
				PwmDacFlag = 0;
				
				setPwmDac(rpt_ptr->PwmDac);
				printf("5 AFCOnOff B1900M [%d][%d]>[%x]\n", Band,rpt_ptr->FreqOffset[B1900M],rpt_ptr->PwmDac);
			}
		}	
		else if( rpt_ptr->FreqOffset[B1900M] < -100)
		{
			if( PwmDacFlag == 1)
			{
				rpt_ptr->PwmDac -=0x10;
				PwmDacFlag = 0;
				
				setPwmDac(rpt_ptr->PwmDac);
				printf("6 AFCOnOff B1900M [%d][%d]>[%x]\n", Band,rpt_ptr->FreqOffset[B1900M],rpt_ptr->PwmDac);
			}
		}
	}
	
	if((Band == B800M)&&(rpt_ptr->AFCOnOff[B800M] == _On))
	{
		printf("AFCOnOff B800M [%d][%d]>[%x][%d]\n", Band,rpt_ptr->FreqOffset[B800M],rpt_ptr->PwmDac,initAfcCnt);

		if((( rpt_ptr->FreqOffset[B800M] > -200)&&( rpt_ptr->FreqOffset[B800M] < 200))||(initAfcCnt > AfcCntMax))
		{
			printf("7 AFCOnOff B800M [%d][%d]>[%x]\n", Band,rpt_ptr->FreqOffset[B800M],rpt_ptr->PwmDac);
			rpt_ptr->AFCOnOff[B800M] = _Off;
			bandflag = 0;
			initAfcFunc = 1;
			initAfcCnt = 0;
		}
		else if( rpt_ptr->FreqOffset[B800M] > 1000)
		{
			if( PwmDacFlag == 1)
			{
				rpt_ptr->PwmDac +=0x100;
				PwmDacFlag = 0;
				
				setPwmDac(rpt_ptr->PwmDac);
				printf("1 AFCOnOff B800M [%d][%d]>[%x]\n", Band,rpt_ptr->FreqOffset[B800M],rpt_ptr->PwmDac);
			}
		}
		else if( rpt_ptr->FreqOffset[B800M] > 500)
		{
			if( PwmDacFlag == 1)
			{
				rpt_ptr->PwmDac +=0x50;
				PwmDacFlag = 0;
				
				setPwmDac(rpt_ptr->PwmDac);
				printf("2 AFCOnOff B800M [%d][%d]>[%x]\n", Band,rpt_ptr->FreqOffset[B800M],rpt_ptr->PwmDac);
			}
		}	

		else if( rpt_ptr->FreqOffset[B800M] > 100)
		{
			if( PwmDacFlag == 1)
			{
				rpt_ptr->PwmDac +=0x10;
				PwmDacFlag = 0;
				
				setPwmDac(rpt_ptr->PwmDac);
				printf("3 AFCOnOff B800M [%d][%d]>[%x]\n", Band,rpt_ptr->FreqOffset[B800M],rpt_ptr->PwmDac);
			}
		}		
		else if( rpt_ptr->FreqOffset[B800M] < -1000)
		{
			if( PwmDacFlag == 1)
			{
				rpt_ptr->PwmDac -=0x100;
				PwmDacFlag = 0;
				
				setPwmDac(rpt_ptr->PwmDac);
				printf("4 AFCOnOff B800M [%d][%d]>[%x]\n", Band,rpt_ptr->FreqOffset[B800M],rpt_ptr->PwmDac);
			}
		}
		else if( rpt_ptr->FreqOffset[B1900M] < -500)
		{
			if( PwmDacFlag == 1)
			{
				rpt_ptr->PwmDac -=0x50;
				PwmDacFlag = 0;
				
				setPwmDac(rpt_ptr->PwmDac);
				printf("5 AFCOnOff B700M [%d][%d]>[%x]\n", Band,rpt_ptr->FreqOffset[B800M],rpt_ptr->PwmDac);
			}
		}	
		else if( rpt_ptr->FreqOffset[B800M] < -100)
		{
			if( PwmDacFlag == 1)
			{
				rpt_ptr->PwmDac -=0x10;
				PwmDacFlag = 0;
				
				setPwmDac(rpt_ptr->PwmDac);
				printf("6 AFCOnOff B800M [%d][%d]>[%x]\n", Band,rpt_ptr->FreqOffset[B800M],rpt_ptr->PwmDac);
			}
		}
	}
}

extern struct strFullPlmnTable plmn4gFullTable[MAX_CELL];
void print_plmn4gFullTable()
{
    const char *band_names[] = {"Band 0.8G", "Band 1.7G", "Band 2.1G"};
    const char *bw_names[] = {"05Mhz", "10Mhz", "15Mhz", "20Mhz"};
    printf("==================================================================================================================================================\n");
    printf("| Cell |  Band     |  BW   |   PCI  |   RSRP |   RSRQ |   SINR |   SINRA |   FREQ  |    PLMN    |   ENBID  | MIB_CNT | SIB1_CNT | DCI_CNT | Totals\n");
    printf("==================================================================================================================================================\n");
	log_print_to_file("==================================================================================================================================================\n");
    log_print_to_file("| Cell |  Band     |  BW   |   PCI  |   RSRP |   RSRQ |   SINR |   SINRA |   FREQ  |    PLMN    |   ENBID  | MIB_CNT | SIB1_CNT | DCI_CNT | Totals\n");
    log_print_to_file("==================================================================================================================================================\n");
	int cell, band, bw;
    for (cell = 0; cell < MAX_CELL; cell++)
    {
        for (band = 0; band < MAX_BAND; band++)
        {
            for ( bw = 0; bw < MAX_BW; bw++)
            {
				// Giữ cùng logic bỏ qua một số tổ hợp như trong hàm trước (nếu cần)
				if ((band == 0 && (bw == 0 || bw == 3)) ||
					(band == 1 && bw != 3))
				{
					continue;
				}

                printf("| %-4d | %-9s | %-5s | %-6d | %-6d | %-6d | %-6d | %-7d | %-7d | %-10u | %-8u | %-7u | %-8u | %-7u | %-6u|\n",
                       cell,
                       band_names[band],
                       bw_names[bw],
                       plmn4gFullTable[cell].pci[band][bw],
                       plmn4gFullTable[cell].rsrp[band][bw],
                       plmn4gFullTable[cell].rsrq[band][bw],
                       plmn4gFullTable[cell].sinr[band][bw],
                       (short)roundf(plmn4gFullTable[cell].sinrAvg[band][bw]),
                       plmn4gFullTable[cell].freqCenter[band][bw],
                       plmn4gFullTable[cell].plmn[band][bw],
                       plmn4gFullTable[cell].eNbId[band][bw],
                       plmn4gFullTable[cell].cntMiBDetected[band][bw],
                       plmn4gFullTable[cell].cntSib1Detected[band][bw],
						plmn4gFullTable[cell].cntDciDetected[band][bw], totalTimes);
				log_print_to_file("| %-4d | %-9s | %-5s | %-6d | %-6d | %-6d | %-6d | %-6d | %-7d | %-10u | %-8u | %-7u | %-8u | %-7u | %-6u|\n",
					   cell,
					   band_names[band],
					   bw_names[bw],
					   plmn4gFullTable[cell].pci[band][bw],
					   plmn4gFullTable[cell].rsrp[band][bw],
					   plmn4gFullTable[cell].rsrq[band][bw],
					   plmn4gFullTable[cell].sinr[band][bw],
					   plmn4gFullTable[cell].sinrAvg[band][bw],
					   plmn4gFullTable[cell].freqCenter[band][bw],
					   plmn4gFullTable[cell].plmn[band][bw],
					   plmn4gFullTable[cell].eNbId[band][bw],
					   plmn4gFullTable[cell].cntMiBDetected[band][bw],
					   plmn4gFullTable[cell].cntSib1Detected[band][bw],
						plmn4gFullTable[cell].cntDciDetected[band][bw], totalTimes);		
					   
            }
        }
        printf("--------------------------------------------------------------------------------------------------------------------------------------------------\n");
		log_print_to_file("--------------------------------------------------------------------------------------------------------------------------------------------------\n");
    }
}



typedef struct {
	int cellIdx;
	int bwIdx;
	short rsrp;
	short rsrq;
	short sinr;
	unsigned int plmn;
	unsigned int eNbId;
	short pci;
	int freqCenter;
} SelectedCell;

typedef struct {
	SelectedCell main;
	SelectedCell sub1;
	SelectedCell sub2;
} BandCells;

BandCells selectedBands[MAX_BAND];



static u32 CurrMainPlmn[MAX_BAND]= {0,};
static u32 CurrMainNeid[MAX_BAND]= {0,};

#if 0
// ---------------------- Select main/sub CELL -----------------------
void select_main_sub_cells0()
{
	int band = 0;
	for (band = 0; band < MAX_BAND; band++) {
		SelectedCell candidates[MAX_CELL * MAX_BW];
		int count = 0, cell = 0, i, j, bw;

		// check cell with PLMN != 0
		for (cell = 0; cell < MAX_CELL; cell++) {
			for (bw = 0; bw < MAX_BW; bw++) {
				if (plmn4gFullTable[cell].plmn[band][bw] != 0) {
					candidates[count].cellIdx = cell;
					candidates[count].bwIdx   = bw;
					candidates[count].rsrp    = plmn4gFullTable[cell].rsrp[band][bw];
					candidates[count].rsrq    = plmn4gFullTable[cell].rsrq[band][bw];
					candidates[count].sinr    = (short)roundf(plmn4gFullTable[cell].sinrAvg[band][bw]);
					candidates[count].freqCenter = plmn4gFullTable[cell].freqCenter[band][bw];
					candidates[count].plmn    = plmn4gFullTable[cell].plmn[band][bw];
					candidates[count].eNbId   = plmn4gFullTable[cell].eNbId[band][bw];
					candidates[count].pci     = plmn4gFullTable[cell].pci[band][bw];
					
					count++;
				}
			}
		}

		// Sort descending by BW, if BW equal then by RSRP descending
		for (i = 0; i < count - 1; i++) {
			for ( j = i + 1; j < count; j++) {
				if ( (candidates[j].bwIdx > candidates[i].bwIdx) ||
					 (candidates[j].bwIdx == candidates[i].bwIdx &&
					  candidates[j].rsrp > candidates[i].rsrp) )
				{
					SelectedCell tmp = candidates[i];
					candidates[i] = candidates[j];
					candidates[j] = tmp;
				}
			}
		}

		// main / sub1 / sub2
		selectedBands[band].main = (count > 0) ? candidates[0] : (SelectedCell){0, 0, 0, 0, 0, 0,0,0,0};
		selectedBands[band].sub1 = (count > 1) ? candidates[1] : (SelectedCell){0, 0, 0, 0, 0, 0,0,0,0};
		selectedBands[band].sub2 = (count > 2) ? candidates[2] : (SelectedCell){0, 0, 0, 0, 0, 0,0,0,0};

		rpt_ptr->MainPCI[band] = selectedBands[band].main.pci;
		rpt_ptr->MainRB[band] = IndexToBW(selectedBands[band].main.bwIdx);
		rpt_ptr->PLMNFrequency[band] = selectedBands[band].main.freqCenter;
		rpt_ptr->MainRSRP[band] = selectedBands[band].main.rsrp;
		rpt_ptr->MainRSRQ[band] = selectedBands[band].main.rsrq;
		rpt_ptr->MainSINR[band] = selectedBands[band].main.sinr;
		rpt_ptr->MainPlmn[band] = selectedBands[band].main.plmn;
		rpt_ptr->MainNeid[band] = selectedBands[band].main.eNbId;

//		printf("MainPlmn [%x]:[%x]\n", rpt_ptr->MainPlmn[band],selectedBands[band].main.plmn);

		rpt_ptr->Sub1PCI[band] = selectedBands[band].sub1.pci;
		rpt_ptr->Sub1RB[band] = IndexToBW(selectedBands[band].sub1.bwIdx);
		rpt_ptr->Sub1RSRP[band] = selectedBands[band].sub1.rsrp;
		rpt_ptr->Sub1RSRQ[band] = selectedBands[band].sub1.rsrq;
		rpt_ptr->Sub1SINR[band] = selectedBands[band].sub1.sinr;

		rpt_ptr->Sub2PCI[band] = selectedBands[band].sub2.pci;
		rpt_ptr->Sub2RB[band] = IndexToBW(selectedBands[band].sub2.bwIdx);
		rpt_ptr->Sub2RSRP[band] = selectedBands[band].sub2.rsrp;
		rpt_ptr->Sub2RSRQ[band] = selectedBands[band].sub2.rsrq;
		rpt_ptr->Sub2SINR[band] = selectedBands[band].sub2.sinr;
	}
}
#endif

// PLMN �Ǻ� �Լ�
const char* getNetworkName(int plmn) {
	int Status = 1;
	int mcc = plmn / 100;
    int mnc = plmn % 100;

	if(PLMN_LOG_DEBGUG > 1)
	{
		printf("getNetworkName [%d],[%d],[%d]\n",plmn,mcc,plmn);
//		log_print_to_file("plmn4gFullTable %d_%d_%d before update: %u, now %u\n",k,bandIdx,bwIdxStore,plmn4gFullTable[k].plmn[bandIdx][bwIdxStore],plmn_value);
	}


    if (mcc != 440) {
		return -1;
//        return "Invalid MCC (not Japan)";
    }

    // KDDI �⺻ ��Ʈ��ũ (44050 ~ 44054)
    if (mnc >= 50 && mnc <= 54) {
		Status = 1;
//		return "KDDI";
    }

    // KDDI ���뿪/Ư�� ��Ʈ��ũ (44070 ~ 44076)
    if (mnc >= 70 && mnc <= 76) {
		Status = 1;
 //       return "au by KDDI (High Band / Special)";
    }

    return Status;
}


void select_main_sub_cells()
{
	int staus = 0;
	int band = 0;
	for (band = 0; band < MAX_BAND; band++) {

		SelectedCell candidates[MAX_CELL * MAX_BW];
		int count = 0, cell,bw,i,j;

		// Step 1: collect all detected cells (with or without PLMN)
		for ( cell = 0; cell < MAX_CELL; cell++) {
			for ( bw = 0; bw < MAX_BW; bw++) {
				// Skip empty cells (no PCI)
				if (plmn4gFullTable[cell].pci[band][bw] == 0)
					continue;

				candidates[count].cellIdx = cell;
				candidates[count].bwIdx = bw;
				candidates[count].rsrp = plmn4gFullTable[cell].rsrp[band][bw];
				candidates[count].rsrq = plmn4gFullTable[cell].rsrq[band][bw];
				candidates[count].sinr = (short)roundf(plmn4gFullTable[cell].sinrAvg[band][bw]);
				candidates[count].freqCenter = plmn4gFullTable[cell].freqCenter[band][bw];
				candidates[count].plmn = plmn4gFullTable[cell].plmn[band][bw];
				candidates[count].eNbId = plmn4gFullTable[cell].eNbId[band][bw];
				candidates[count].pci = plmn4gFullTable[cell].pci[band][bw];
				count++;
				flagTrigerStart = 1;	
				
			}
		}
//		if(band == 2)
//			printf("select_main_sub_cells[%d]\n", count);

		if (count == 0) {
			// No cells detected in this band
			memset(&selectedBands[band], 0, sizeof(selectedBands[band]));
			rpt_ptr->MainPCI[band] = 0;
			rpt_ptr->MainRB[band] = 0;
			rpt_ptr->PLMNFrequency[band] = 0;
			rpt_ptr->MainRSRP[band] = 0;
			rpt_ptr->MainRSRQ[band] = 0;
			rpt_ptr->MainSINR[band] = 0;
			rpt_ptr->MainPlmn[band] = 0;
			rpt_ptr->MainNeid[band] = 0;

			rpt_ptr->Sub1PCI[band] = 0;
			rpt_ptr->Sub1RB[band] = 0;
			rpt_ptr->Sub1RSRP[band] = 0;
			rpt_ptr->Sub1RSRQ[band] = 0;
			rpt_ptr->Sub1SINR[band] = 0;

			rpt_ptr->Sub2PCI[band] = 0;
			rpt_ptr->Sub2RB[band] = 0;
			rpt_ptr->Sub2RSRP[band] = 0;
			rpt_ptr->Sub2RSRQ[band] = 0;
			rpt_ptr->Sub2SINR[band] = 0;
			continue;
		}

		// Step 2: sort by BW (descending), then by RSRP (descending)
		for ( i = 0; i < count - 1; i++) {
			for ( j = i + 1; j < count; j++) {
				if ((candidates[j].bwIdx > candidates[i].bwIdx) ||
					(candidates[j].bwIdx == candidates[i].bwIdx &&
					 candidates[j].rsrp > candidates[i].rsrp))
				{
					SelectedCell tmp = candidates[i];
					candidates[i] = candidates[j];
					candidates[j] = tmp;
				}
			}
		}

		// Step 3: select main, sub1, and sub2
		SelectedCell mainCell = {0};
		SelectedCell sub1Cell = {0};
		SelectedCell sub2Cell = {0};

		// Step 3a: find the first cell that has PLMN as the main cell
		for ( i = 0; i < count; i++) {
			if (candidates[i].plmn != 0) {
				mainCell = candidates[i];
				break;
			}
		}

		// Step 3b: if no PLMN found → use the top cell in the sorted list as main
		if (mainCell.pci == 0) {
			mainCell = candidates[0];
		}

		// Step 3c: select sub1 and sub2 from the remaining cells
		int subCount = 0;
		for ( i = 0; i < count; i++) {
			// Skip the same cell as the main one (same PCI and frequency)
			if (candidates[i].pci == mainCell.pci &&
			    candidates[i].freqCenter == mainCell.freqCenter)
				continue;

			if (subCount == 0)
				sub1Cell = candidates[i];
			else if (subCount == 1)
				sub2Cell = candidates[i];

			subCount++;
			if (subCount >= 2)
				break;
		}

		static u32 CurrMainPlmn[MAX_BAND]= {0,};
		static u32 CurrMainNeid[MAX_BAND]= {0,};

		// Step 4: save selection results
		selectedBands[band].main = mainCell;
		selectedBands[band].sub1 = sub1Cell;
		selectedBands[band].sub2 = sub2Cell;

		// Step 5: export to report structure
		rpt_ptr->MainPCI[band] = mainCell.pci;
		rpt_ptr->MainRB[band] = IndexToBW(mainCell.bwIdx);
		rpt_ptr->PLMNFrequency[band] = mainCell.freqCenter;
		rpt_ptr->MainRSRP[band] = mainCell.rsrp;
		rpt_ptr->MainRSRQ[band] = mainCell.rsrq;
		rpt_ptr->MainSINR[band] = mainCell.sinr;
//		rpt_ptr->MainPlmn[band] = mainCell.plmn;
//		rpt_ptr->MainNeid[band] = mainCell.eNbId;


		rpt_ptr->CurrMainPlmn[band] = mainCell.plmn;
		rpt_ptr->CurrMainNeid[band] = mainCell.eNbId;
		
		staus = getNetworkName(rpt_ptr->CurrMainPlmn[band]); 
		if(PLMN_LOG_DEBGUG > 1)
		{
			printf("0 MainPlmn [%x]:[%x][%x][%x][%x]> [%d]\n", band,rpt_ptr->CurrMainPlmn[band],rpt_ptr->MainPlmn[band],rpt_ptr->CurrMainNeid[band],rpt_ptr->MainNeid[band],staus);
	//		log_print_to_file("plmn4gFullTable %d_%d_%d before update: %u, now %u\n",k,bandIdx,bwIdxStore,plmn4gFullTable[k].plmn[bandIdx][bwIdxStore],plmn_value);
		}


		if(staus == 1)
		{
			rpt_ptr->MainPlmn[band] = rpt_ptr->CurrMainPlmn[band];
			rpt_ptr->MainNeid[band] = rpt_ptr->CurrMainNeid[band];
		}

		if(PLMN_LOG_DEBGUG > 1)
		{
			printf("1 MainPlmn [%x]:[%x][%x][%x][%x]> [%d]\n", band,rpt_ptr->CurrMainPlmn[band],rpt_ptr->MainPlmn[band],rpt_ptr->CurrMainNeid[band],rpt_ptr->MainNeid[band],staus);
	//		log_print_to_file("plmn4gFullTable %d_%d_%d before update: %u, now %u\n",k,bandIdx,bwIdxStore,plmn4gFullTable[k].plmn[bandIdx][bwIdxStore],plmn_value);
		}



		rpt_ptr->Sub1PCI[band] = sub1Cell.pci;
		rpt_ptr->Sub1RB[band] = IndexToBW(sub1Cell.bwIdx);
		if(rpt_ptr->Sub1RB[band] == 1)rpt_ptr->Sub1RB[band] = 0;
		rpt_ptr->Sub1RSRP[band] = sub1Cell.rsrp;
		rpt_ptr->Sub1RSRQ[band] = sub1Cell.rsrq;
		rpt_ptr->Sub1SINR[band] = sub1Cell.sinr;

		rpt_ptr->Sub2PCI[band] = sub2Cell.pci;
		rpt_ptr->Sub2RB[band] = IndexToBW(sub2Cell.bwIdx);
		if(rpt_ptr->Sub2RB[band] == 1)rpt_ptr->Sub2RB[band] = 0;
		
		rpt_ptr->Sub2RSRP[band] = sub2Cell.rsrp;
		rpt_ptr->Sub2RSRQ[band] = sub2Cell.rsrq;
		rpt_ptr->Sub2SINR[band] = sub2Cell.sinr;
	}
}



// ---------------------- Print Band Result-----------------------
void print_selectedBands()
{
	const char *band_names[] = {"Band 0.8G", "Band 1.7G", "Band 2.1G"};
	const char *bw_names[] = {"05Mhz", "10Mhz", "15Mhz", "20Mhz"};

	printf("=====================================================================================\n");
	printf("| Band       | Type | Cell |  BW   |  PCI  |  RSRP |   PLMN   |   eNbID  |\n");
	printf("=====================================================================================\n");

	log_print_to_file("=====================================================================================\n");
	log_print_to_file("| Band       | Type | Cell |  BW   |  PCI  |  RSRP |   PLMN   |   eNbID  |\n");
	log_print_to_file("=====================================================================================\n");

	int band;
	for ( band = 0; band < MAX_BAND; band++) {
		BandCells *b = &selectedBands[band];
		SelectedCell list[3] = {b->main, b->sub1, b->sub2};
		const char *names[3] = {"main", "sub1", "sub2"};
		int i;
		for (i = 0; i < 3; i++) {
			printf("| %-9s | %-4s | %-4d | %-5s | %-5d | %-5d | %-8u | %-8u |\n",
				band_names[band],
				names[i],
				list[i].cellIdx,
				bw_names[list[i].bwIdx],
				list[i].pci,
				list[i].rsrp,
				list[i].plmn,
				list[i].eNbId);
			log_print_to_file("| %-9s | %-4s | %-4d | %-5s | %-5d | %-5d | %-8u | %-8u |\n",
				band_names[band],
				names[i],
				list[i].cellIdx,
				bw_names[list[i].bwIdx],
				list[i].pci,
				list[i].rsrp,
				list[i].plmn,
				list[i].eNbId);
		}
		printf("-------------------------------------------------------------------------------------\n");
		log_print_to_file("-------------------------------------------------------------------------------------\n");
	}
}



static void *decodePlmn(void *p_arg)
{
	struct plmn_struct *pdev;
	pdev = getPlmnDev();
	int bandIdx = 0;
	int numCell = 0;
	int i = 0, bwId = 0;
	short fc_shift = 0;
	int bandwidthIdx = 0;
	int bandwidth = 0;
	int plmnCenterFrequency = 0;
	
	
	for(;;) {
		if(flagPLMNDecodeAutomatic == 0)
		{
			sleep(1);
			continue;
		}
		sleep(1); // each 2s decode 1 band

		if(pdev->band_sel >= MAX_BAND)
		{
			pdev->band_sel = 0;
		}
		bandIdx = pdev->band_sel;
		if(bandflag == 1)
		{
			bandIdx = plmnband;
//			AFC_Func(0);
		}

			AFC_Func(0);

		if(PLMN_LOG_DEBGUG > 0){
			printf("---------------------------------------------------PLMN Decode bandIdx: %d-------------------------------\n",bandIdx);
		}
		if(bandIdx == 0) //Band 800Mhz
		{
			if(flagTrigerStart == 1)
			{
				totalTimes += 1; //count total decode times
			}
			gIdx3CellDectedted = 0;
			memset(&finalCellInfo, 0, sizeof(finalCellInfo));
			memset(&resultsSib1, 0, sizeof(resultsSib1));
			if(PLMN_LOG_DEBGUG > 0){
				printf("================================PLMN Decode bandIdx: %d ============================================\n", bandIdx);
				log_print_to_file("===========PLMN Decode bandIdx: %d ==========\n", bandIdx);
			}
			for(i = 0; i < 2; i++)
			{
				if(PLMN_LOG_DEBGUG > 0){
					printf("===========PLMN Count[%d][%d]: [%d][%d] ==========\n", bandIdx,i,PLMN_TxCount_B700M[i],PLMN_RxCount_B700M[i]);

					log_print_to_file("===========PLMN Count[%d][%d]: [%d][%d] ==========\n", bandIdx,i,PLMN_TxCount_B700M[i],PLMN_RxCount_B700M[i]);
				}
				PLMN_TxCount_B700M[i] += 1;

				if(i == 0)
				{
					fc_shift = 0; // 867.5Mhz (15Mhz)
					bandwidth = 15;
					bandwidthIdx = 2; // 15Mhz
					plmnCenterFrequency = 867500; // 867.5Mhz
				}
				else if(i == 1)
				{
					fc_shift = -250; // 865Mhz (10Mhz)
					bandwidth = 10;
					bandwidthIdx = 1; // 10Mhz
					plmnCenterFrequency = 865000; // 865Mhz
				}
				setPlmnBandSel(pdev, bandIdx);
				milliseconds_sleep(100);
				setPlmnFreqCenter(pdev,fc_shift);
				milliseconds_sleep(100);
				setPlmnFirSel(pdev,bandwidthIdx); //PLMN: 0: 5Mhz, 1: 10Mhz, 2: 15Mhz, 3: 20Mhz |   //ICS 1: 5Mhz, 2: 10Mhz, 3: 15Mhz, 4: 20Mhz
				milliseconds_sleep(100);
		
				// printf("===========PLMN Decode bandIdx: %d fc_shift %d ==========\n", bandIdx,fc_shift);
				#if 0
				numCell = runPlmn4gCellsearch(pdev,plmnCenterFrequency);
				if(PLMN_LOG_DEBGUG > 0){
					printf("===========1 PLMN Decode bandIdx: %d -> [%d][%d]>[%d] ==========\n", bandIdx,numCell,i,plmnCenterFrequency);
					log_print_to_file("===========1 PLMN Decode bandIdx: %d -> [%d][%d] ==========\n", bandIdx,numCell,i);
				}				
				{
					plmnRepeaterInfo(bandIdx, numCell);					
					runPlmn4gSib1(pdev, finalCellInfo.cell_main);//, finalCellInfo.sss_main_idx);
					finalCellInfo.plmn = (uint32_t)strtoul(resultsSib1.plmn,NULL,10);
					finalCellInfo.SubPlmn[0] = (uint32_t)strtoul(resultsSib1.subplmn_1,NULL,10);
					finalCellInfo.SubPlmn[1] = (uint32_t)strtoul(resultsSib1.subplmn_2,NULL,10);
					finalCellInfo.SubPlmn[2] = (uint32_t)strtoul(resultsSib1.subplmn_3,NULL,10);
					
					finalCellInfo.eNbId = resultsSib1.cell_identity;
					plmnRepeaterInfo(bandIdx, numCell);
				}

				if(numCell > 0)
				{
					PLMN_RxCount_B700M[i] += 1;
					PwmDacFlag = 1;
				}
				#else
					numCell = runPlmn4gSib1AllCell(pdev,plmnCenterFrequency);
//					PwmDacFlag = 1;
					if(numCell > 0)
					{
						PLMN_RxCount_B700M[i] += 1;
						PwmDacFlag = 1;
					}

					if(PLMN_LOG_DEBGUG > 0){
					printf("===========1 PLMN Decode bandIdx: %d -> [%d]>[%d] ==========\n", bandIdx,numCell,plmnCenterFrequency);
					log_print_to_file("===========1 PLMN Decode bandIdx: %d -> [%d]>[%d] ==========\n", bandIdx,numCell,plmnCenterFrequency);
					}				
				#endif
			}
		}

		if(bandIdx == 1) //Band 1700Mhz
		{
			gIdx3CellDectedted = 0;
			if(PLMN_LOG_DEBGUG > 0){
				printf("========================================PLMN Decode bandIdx: %d ======================================\n", bandIdx);
				log_print_to_file("===========PLMN Decode bandIdx: %d ==========\n", bandIdx);
				log_print_to_file("===========PLMN Count[%d][%d]: [%d][%d] ==========\n", bandIdx,0,PLMN_TxCount_B1900M[i],PLMN_RxCount_B1900M[i]);
			}
			{
				memset(&finalCellInfo, 0, sizeof(finalCellInfo));
				memset(&resultsSib1, 0, sizeof(resultsSib1));
				PLMN_TxCount_B1900M[0] += 1;

				fc_shift = 0; // 1700Mhz (20Mhz)
				bandwidth = 20;
				bandwidthIdx = 3; //PLMN: 0: 5Mhz, 1: 10Mhz, 2: 15Mhz, 3: 20Mhz |   //ICS 1: 5Mhz, 2: 10Mhz, 3: 15Mhz, 4: 20Mhz
				plmnCenterFrequency = 1815000; // 1815Mhz
				setPlmnBandSel(pdev, bandIdx);
				milliseconds_sleep(100);
				setPlmnFreqCenter(pdev,fc_shift);
				milliseconds_sleep(100);
				setPlmnFirSel(pdev,bandwidthIdx); //PLMN: 0: 5Mhz, 1: 10Mhz, 2: 15Mhz, 3: 20Mhz |   //ICS 1: 5Mhz, 2: 10Mhz, 3: 15Mhz, 4: 20Mhz
				milliseconds_sleep(100);
		
				// printf("===========PLMN Decode bandIdx: %d fc_shift %d ==========\n", bandIdx,fc_shift);
				#if 0
				numCell = runPlmn4gCellsearch(pdev,plmnCenterFrequency);
				if(PLMN_LOG_DEBGUG > 0){
					printf("===========1 PLMN Decode bandIdx: %d -> [%d][%d]>[%d] ==========\n", bandIdx,numCell,i,plmnCenterFrequency);
					log_print_to_file("===========1 PLMN Decode bandIdx: %d -> [%d][%d] ==========\n", bandIdx,numCell,i);
				}
				{
					plmnRepeaterInfo(bandIdx, numCell);
					runPlmn4gSib1(pdev, finalCellInfo.cell_main);//, finalCellInfo.sss_main_idx);
					finalCellInfo.plmn = (uint32_t)strtoul(resultsSib1.plmn,NULL,10);
					finalCellInfo.SubPlmn[0] = (uint32_t)strtoul(resultsSib1.subplmn_1,NULL,10);
					finalCellInfo.SubPlmn[1] = (uint32_t)strtoul(resultsSib1.subplmn_2,NULL,10);
					finalCellInfo.SubPlmn[2] = (uint32_t)strtoul(resultsSib1.subplmn_3,NULL,10);
					finalCellInfo.eNbId = resultsSib1.cell_identity;
					plmnRepeaterInfo(bandIdx, numCell);
				}

				if(numCell > 0)
				{
					PLMN_RxCount_B1900M[0] += 1;
					PwmDacFlag = 1;
				}
				#else
					numCell = runPlmn4gSib1AllCell(pdev,plmnCenterFrequency);
//					PwmDacFlag = 1;
					if(numCell > 0)
					{
						PLMN_RxCount_B1900M[i] += 1;
						PwmDacFlag = 1;
					}
					if(PLMN_LOG_DEBGUG > 0){
					printf("===========1 PLMN Decode bandIdx: %d -> [%d]>[%d] ==========\n", bandIdx,numCell,plmnCenterFrequency);
					log_print_to_file("===========1 PLMN Decode bandIdx: %d -> [%d]>[%d] ==========\n", bandIdx,numCell,plmnCenterFrequency);
					}				
					
				#endif
				
			}
		}
		if(bandIdx == 2) //Band 2100Mhz
		{
			gIdx3CellDectedted = 0;
			if(PLMN_LOG_DEBGUG > 0){
				printf("=====================================PLMN Decode bandIdx: %d =========================================\n", bandIdx);
				log_print_to_file("===========PLMN Decode bandIdx: %d ==========\n", bandIdx);
			}
			memset(&finalCellInfo, 0, sizeof(finalCellInfo));
			memset(&resultsSib1, 0, sizeof(resultsSib1));
//			for(i = 0; i < 4; i++)
			for(i = 0; i < 3; i++)
			{
				if(PLMN_LOG_DEBGUG > 0){
					printf("===========PLMN Count[%d][%d]: [%d][%d] ==========\n", bandIdx,i,PLMN_TxCount_B800M[i],PLMN_RxCount_B800M[i]);
					log_print_to_file("===========PLMN Count[%d][%d]: [%d][%d] ==========\n", bandIdx,i,PLMN_TxCount_B800M[i],PLMN_RxCount_B800M[i]);
				}
				PLMN_TxCount_B800M[i] += 1;

				if(i == 0)
				{
					fc_shift = 0; // 2120Mhz (20Mhz)
					bandwidth = 20;
					bandwidthIdx = 3; //PLMN: 0: 5Mhz, 1: 10Mhz, 2: 15Mhz, 3: 20Mhz |   //ICS 1: 5Mhz, 2: 10Mhz, 3: 15Mhz, 4: 20Mhz
					plmnCenterFrequency = 2120000; // 2120Mhz
				}
				else if(i == 1)
				{
					fc_shift = 250; // 2122.5Mhz (15Mhz)
					bandwidth = 15;
					bandwidthIdx = 2; //PLMN: 0: 5Mhz, 1: 10Mhz, 2: 15Mhz, 3: 20Mhz |   //ICS 1: 5Mhz, 2: 10Mhz, 3: 15Mhz, 4: 20Mhz
					plmnCenterFrequency = 2122500; // 2122.5Mhz
				}
				else if(i == 2)
				{
					fc_shift = 500; // 2125Mhz (10Mhz)
					bandwidth = 10;
					bandwidthIdx = 1; //PLMN: 0: 5Mhz, 1: 10Mhz, 2: 15Mhz, 3: 20Mhz |   //ICS 1: 5Mhz, 2: 10Mhz, 3: 15Mhz, 4: 20Mhz
					plmnCenterFrequency = 2125000; // 2125Mhz
				}

				else if(i == 3)
				{
					fc_shift = -750; // 2112.5Mhz (5Mhz)
					bandwidth = 5;
					bandwidthIdx = 0; //PLMN: 0: 5Mhz, 1: 10Mhz, 2: 15Mhz, 3: 20Mhz |   //ICS 1: 5Mhz, 2: 10Mhz, 3: 15Mhz, 4: 20Mhz
					plmnCenterFrequency = 2112500; // 2112.5Mhz
				}

				setPlmnBandSel(pdev, bandIdx);
				milliseconds_sleep(100);
				setPlmnFreqCenter(pdev,fc_shift);
				milliseconds_sleep(100);
				setPlmnFirSel(pdev,bandwidthIdx); //PLMN: 0: 5Mhz, 1: 10Mhz, 2: 15Mhz, 3: 20Mhz |   //ICS 1: 5Mhz, 2: 10Mhz, 3: 15Mhz, 4: 20Mhz
				milliseconds_sleep(100);
				
				// printf("===========PLMN Decode bandIdx: %d fc_shift %d ==========\n", bandIdx,fc_shift);
				#if 0
				numCell = runPlmn4gCellsearch(pdev, plmnCenterFrequency);
				if(PLMN_LOG_DEBGUG > 0){
					printf("===========1 PLMN Decode bandIdx: %d -> [%d][%d]>[%d] ==========\n", bandIdx,numCell,i,plmnCenterFrequency);
					log_print_to_file("===========1 PLMN Decode bandIdx: %d -> [%d][%d] ==========\n", bandIdx,numCell,i);
				}
				{
					plmnRepeaterInfo(bandIdx, numCell);
					runPlmn4gSib1(pdev, finalCellInfo.cell_main);//, finalCellInfo.sss_main_idx);
					finalCellInfo.plmn = (uint32_t)strtoul(resultsSib1.plmn,NULL,10);
					finalCellInfo.SubPlmn[0] = (uint32_t)strtoul(resultsSib1.subplmn_1,NULL,10);
					finalCellInfo.SubPlmn[1] = (uint32_t)strtoul(resultsSib1.subplmn_2,NULL,10);
					finalCellInfo.SubPlmn[2] = (uint32_t)strtoul(resultsSib1.subplmn_3,NULL,10);
					finalCellInfo.eNbId = resultsSib1.cell_identity;
					plmnRepeaterInfo(bandIdx, numCell);
				}

				if(numCell > 0)
				{
					PLMN_RxCount_B800M[i] += 1;
					PwmDacFlag = 1;
				}

				#else
					numCell = runPlmn4gSib1AllCell(pdev,plmnCenterFrequency);
//					PwmDacFlag = 1;
					if(numCell > 0)
					{
						PLMN_RxCount_B800M[i] += 1;
						PwmDacFlag = 1;
					}
									
					if(PLMN_LOG_DEBGUG > 0){
					printf("===========1 PLMN Decode bandIdx: %d -> [%d]>[%d] ==========\n", bandIdx,numCell,plmnCenterFrequency);
					log_print_to_file("===========1 PLMN Decode bandIdx: %d -> [%d]>[%d] ==========\n", bandIdx,numCell,plmnCenterFrequency);
					}				
					
				#endif

			}
		}

		pdev->band_sel++; //Loop for each band(3 bands)

		if(pdev->band_sel == MAX_BAND){
			// After all bands are processed, select main and sub cells
			select_main_sub_cells();

			if(PLMN_LOG_DEBGUG > 1){
				printf("===========PLMN Decode Full Info ==========\n");
				print_plmn4gFullTable();
				print_selectedBands();
			}

		}
	}
}


#define MAX_BUFFER 1024

int WebVerInfo(void)
{
	int i ;
	FILE *file = fopen("/arm_das/httpd-2.4.23/htdocs/config/global.php", "r");
    if (file == NULL) {
        printf("Failed to open file\n");
        return 1;
    }

    // ���� ������ ���� ����
    char content[MAX_BUFFER];
    size_t n = 0;
    int c;

    // ���� ���� �б�
    while ((c = fgetc(file)) != EOF && n < MAX_BUFFER - 1) {
        content[n++] = (char)c;
    }
    content[n] = '\0';
    fclose(file);

    // 'version' Ű�� ã�� ���� �˻� ����
    const char *key = "'version' => '";
    char *start = strstr(content, key);
    
    if (start == NULL) {
        printf("Version not found\n");
        return 1;
    }

    // 'version' => ' ������ ���ڿ��� �̵�
    start += strlen(key);
    
    // ���� ������ ���� ã��
    char *end = strchr(start, '\'');
    if (end == NULL) {
        printf("Invalid format\n");
        return 1;
    }
    // ���� ���ڿ� ����
    char version[32];
    strncpy(version, start, end - start);
    version[end - start] = '\0';
	for(i = 0; i< sizeof(rpt_ptr->WebVer);i++)
		rpt_ptr->WebVer[i] = version[i];

	return 1;
}

extern void run_rpt_init(void);
extern void rpt_Ctrl(struct repeater_struct *pdev);
extern void B700M_Led(unsigned char val);
extern void B3_Led(unsigned char val);
extern void B1_Led(unsigned char val);
extern void PwrLed(unsigned char val);
extern void ALMLed(unsigned char val);
extern void ModemLed(unsigned char val);
extern int write_rf_config(struct repeater_struct *prpt);
extern int read_rf_config(struct repeater_struct *prpt);
extern void PLL_Control(struct repeater_struct *pdev);
void initGpio(struct repeater_struct *pdev);
extern void DefaultBackup(struct repeater_struct *pdev);
extern int WebVerInfo(void);
extern void getFpgaVerStr(char *buf);



void init_repeater(void)
{
	pthread_t				p_thread;
	int						thr_id;
	pthread_t				plmn_thread;
	int						plmnThr_id;
	char 					msg[] = "repeater thread";
	_Mask mask;

	/*Shared Memory Create*/
	openSharedDeviceMem();
	memset((void *)rpt_ptr, 0, sizeof(struct repeater_struct));

	/*	File System	*/
	if (loadRepeaterInfo(rpt_ptr) < 0) {
		DefaultBackup(rpt_ptr);
		printf("create a new repeater file..\n");
	}
#if 1
	if (loadApnIDInfo(rpt_ptr) < 0) {
		saveApnIDInfoDef(rpt_ptr);
		printf("create a new ApnID file..\n");
	}
#endif
/* Initialize SAU Master hardcode*/
	rpt_ptr->sau_info.sau.type      = DEV_TYPE_SAU;
	rpt_ptr->sau_info.sau.device_id = 0;
	rpt_ptr->sau_info.sau.active    = 1;
	
	printf("SAU Master: type=%u, id=%u, active=%u\n",
       rpt_ptr->sau_info.sau.type,
       rpt_ptr->sau_info.sau.device_id,
       rpt_ptr->sau_info.sau.active);

	/* Initialize MU of SAU Master */
	rpt_ptr->sau_info.mu.mu.type      = DEV_TYPE_MU;
	rpt_ptr->sau_info.mu.mu.device_id = 1;
	rpt_ptr->sau_info.mu.mu.active    = 1;

	/* Number of RU children in each branch */
	rpt_ptr->sau_info.mu.br1_ru_number = 2;
	rpt_ptr->sau_info.mu.br2_ru_number = 1;
	rpt_ptr->sau_info.mu.br3_ru_number = 1;
	rpt_ptr->sau_info.mu.br4_ru_number = 0;

	/* RU children - Branch 1 */
	rpt_ptr->sau_info.mu.ru_br1[0].type      = DEV_TYPE_RU;
	rpt_ptr->sau_info.mu.ru_br1[0].device_id = 1;
	rpt_ptr->sau_info.mu.ru_br1[0].active    = 1;

	rpt_ptr->sau_info.mu.ru_br1[1].type      = DEV_TYPE_RU;
	rpt_ptr->sau_info.mu.ru_br1[1].device_id = 2;
	rpt_ptr->sau_info.mu.ru_br1[1].active    = 1;

	/* RU children - Branch 2 */
	rpt_ptr->sau_info.mu.ru_br2[0].type      = DEV_TYPE_RU;
	rpt_ptr->sau_info.mu.ru_br2[0].device_id = 1;
	rpt_ptr->sau_info.mu.ru_br2[0].active    = 1;

	/* RU children - Branch 3 */
	rpt_ptr->sau_info.mu.ru_br3[0].type      = DEV_TYPE_RU;
	rpt_ptr->sau_info.mu.ru_br3[0].device_id = 1;
	rpt_ptr->sau_info.mu.ru_br3[0].active    = 1;

	/* Initialize DAU devices */
	rpt_ptr->sau_info.dau[0].type      = DEV_TYPE_DAU;
	rpt_ptr->sau_info.dau[0].device_id = 1;
	rpt_ptr->sau_info.dau[0].active    = 1;

	rpt_ptr->sau_info.dau[1].type      = DEV_TYPE_DAU;
	rpt_ptr->sau_info.dau[1].device_id = 2;
	rpt_ptr->sau_info.dau[1].active    = 1;

	rpt_ptr->sau_info.dau[2].type      = DEV_TYPE_DAU;
	rpt_ptr->sau_info.dau[2].device_id = 3;
	rpt_ptr->sau_info.dau[2].active    = 1;

	/* Initialize SAU Slave 1 */
	rpt_ptr->sau_info.sau_sl[0].sau.type      = DEV_TYPE_SAU;
	rpt_ptr->sau_info.sau_sl[0].sau.device_id = 1;
	rpt_ptr->sau_info.sau_sl[0].sau.active    = 1;

	rpt_ptr->sau_info.sau_sl[0].mu.mu.type      = DEV_TYPE_MU;
	rpt_ptr->sau_info.sau_sl[0].mu.mu.device_id = 1;
	rpt_ptr->sau_info.sau_sl[0].mu.mu.active    = 1;

	/* Initialize SAU Slave 2 */
	rpt_ptr->sau_info.sau_sl[1].sau.type      = DEV_TYPE_SAU;
	rpt_ptr->sau_info.sau_sl[1].sau.device_id = 2;
	rpt_ptr->sau_info.sau_sl[1].sau.active    = 1;

	/* Initialize SAU Slave 3 */
	rpt_ptr->sau_info.sau_sl[2].sau.type      = DEV_TYPE_SAU;
	rpt_ptr->sau_info.sau_sl[2].sau.device_id = 3;
	rpt_ptr->sau_info.sau_sl[2].sau.active    = 0;

	/* Initialize SAU Slave 4 */
	rpt_ptr->sau_info.sau_sl[3].sau.type      = DEV_TYPE_SAU;
	rpt_ptr->sau_info.sau_sl[3].sau.device_id = 4;
	rpt_ptr->sau_info.sau_sl[3].sau.active    = 0;
	rpt_ptr->sau_info.sau_sl[3].sau.active    = 0;

	snprintf(rpt_ptr->fwVer, sizeof(rpt_ptr->fwVer), "%s", FW_SAU_VERSION);
	snprintf(rpt_ptr->fpgaVer, sizeof(rpt_ptr->fpgaVer), "%s", "1.023333");

	printf("data: %s\n", rpt_ptr->fpgaVer);

	printf("FPGA HEX: %02X %02X %02X %02X\n",
       rpt_ptr->fpgaVer[0],
       rpt_ptr->fpgaVer[1],
       rpt_ptr->fpgaVer[2],
       rpt_ptr->fpgaVer[3]);


	// getFpgaVerStr((char *)rpt_ptr->fpgaVer);
	/* Initialize SAU Master hardcode*/

	// rpt_ptr->cpuVer[0]	= CPU_FIRMWARE_VERSION;
	// rpt_ptr->cpuVer[1]	= CPU_ETC_VERSION;

	// rpt_ptr->dlLnaOnoff[B700M] 	= _On;
	// rpt_ptr->dlLnaOnoff[B800M] 	= _On;
	// rpt_ptr->dlLnaOnoff[B1900M] 	= _On;

	// rpt_ptr->ulLnaOnoff[B700M] 	= _On;
	// rpt_ptr->ulLnaOnoff[B800M] 	= _On;
	// rpt_ptr->ulLnaOnoff[B1900M] 	= _On;
	
	// rpt_ptr->Is_Booted = 0;
	// rpt_ptr->AmpOnoff[B700M]	= _Off;
	// rpt_ptr->AmpOnoff[B800M]	= _Off;
	// rpt_ptr->AmpOnoff[B1900M]	= _Off;
	
	initGpio(rpt_ptr);
	rpt_Ctrl(rpt_ptr);

	//init_att();

	
//	rpt_ptr->sys_dl_Alc_Att[B700M] = 3000;
//	rpt_ptr->sys_dl_Alc_Att[B800M] = 3000;
//	rpt_ptr->sys_dl_Alc_Att[B1900M] = 3000;
	WebVerInfo();
	
	getFpgaVerInt(rpt_ptr->fpgaVer);
	printf("FPGA ver [%01x.%01x.%01x]  Web Ver[%s] Alarm Duration[%d] PwmDac [%x]\n",
			rpt_ptr->fpgaVer[0],rpt_ptr->fpgaVer[1], rpt_ptr->fpgaVer[2], rpt_ptr->WebVer,rpt_ptr->alarmDuration,rpt_ptr->PwmDac);
	

	strcpy((char *)rpt_ptr->repeaterModelName, RPT_TYPE);
	strcpy((char *)rpt_ptr->repeaterType, RPT_TYPE);
	strcpy((char *)rpt_ptr->repeaterMaker, RPT_MAKER);

	fp_uptime = fopen("/proc/uptime", "r");

	rpt_ptr->Isolation[B700M] = 10000;
	rpt_ptr->Isolation[B800M]  = 11000;
	rpt_ptr->Isolation[B1900M]  = 11000;


	rpt_ptr->GainAlarmSetting[B700M] = _Off;
	rpt_ptr->GainAlarmSetting[B800M] = _Off;		/// RSRP OnOff
	rpt_ptr->GainAlarmSetting[B1900M] = _Off;
//	rpt_ptr->isoOnOff = _On;


	////  0 : NOCONN  1: LIMSRV  2: SEARCH 3 : CONNECT
//	rpt_ptr->Reserved_62[0] = 1;  ///LIMSRV : 1�� ���� 

//	rpt_ptr->PwmDac = 0x6000;

//	printf("PwmDac  [%x]\n",rpt_ptr->PwmDac);

//	setPwmDac(0x7000);
//	setPwmDac(rpt_ptr->PwmDac);

	//rpt_ptr->ShutdownOnOff[0] = _On;

//	rpt_ptr->InAlcOnoff = _Off;

	/* Repeater Pthread Create */
	thr_id = pthread_create(&p_thread, NULL, repeater, (void *)msg);
	if (thr_id < 0) {
		printf("repeater pthread create fail!\n");
		exit(0);
	}
	else { 
		pthread_detach(p_thread);
		printf("[Task] repeater start[%d]\n",thr_id);	  
	}
#if 1
	/* PLMN Pthread Create */
	plmnThr_id = pthread_create(&plmn_thread, NULL,decodePlmn, (void *)msg);
	if (plmnThr_id < 0) {
		printf("PLMN pthread create fail!\n");
		exit(0);
	}
	else { 
		pthread_detach(plmnThr_id);
		printf("[Task] PLMN thread start[%d]\n",plmnThr_id);	   
	} 
#endif	
}

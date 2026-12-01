#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <fcntl.h>
#include <math.h>
#include <unistd.h>
#include <time.h>

#include "config.h"
#include "repeater.h"
#include "ics.h"
#include "fpga.h"

//#include "web.h"

#define AC_ALARM_PIN			49  /* */
#define EXT_ALMOUT_PIN_0		50  /* */
#define EXT_ALMOUT_PIN_1		51  /* */
#define EXT_ALMOUT_PIN_2		52  /* */
#define EXT_ALMOUT_PIN_3		53  /* */
#define EXT_ALMOUT_PIN_4		54  /* */
#define VCC_5V_PG				98  /* */
#define RESERVED_0				55  /* */
#define RESERVED_1				58  /* */


unsigned char getCurAlarm(unsigned char idx);
extern int	reset_flag;

extern void rpt_Ctrl(struct repeater_struct *pdev);
int			CurrAlarmCnt[44]= {0,};
u16 		alarm_max_cnt= 0;
int psuAlarmflag = 0;
//u16 		psu_alarm_max_cnt = 5;	////7
u16 		psu_alarm_max_cnt = 10;	////7
u16 		ac_alarm_max_cnt = 3;	////7

u16 		psu_reset_init = 1;
u16 		debug_init = 0;
static char buf[20];  ///1500 
static int	psutime = 0;

char boot_mode = 0;

int psu_alarm_check(int cnt)
{
	static char 				 CurrAlarm; 
	int i;
//	int sum = 0;
	CurrAlarm = api_getGpio(AC_ALARM_PIN);
#if 0	
	buf[cnt] = CurrAlarm;
	if(cnt>= 5)
	{
		for(i=1;i<=5;i++) {
			if(buf[i] == 1)
			{
				sum++;
			}
			if(debug_init)printf("AC_ALARM_PIN[%d][%d][%d]\n",i,buf[i],sum);
		}
	}
#endif	
	return CurrAlarm;
}

int getACAlarm(void)
{
	int val = 0;

	val = api_getGpio(AC_ALARM_PIN);
	return val;
}


int getPsuAlarm(void)
{
	int val = 0;

	val = api_getGpio(VCC_5V_PG);

	return val;
}

extern int	__AC_ALARM;
void initGpio(struct repeater_struct *pdev)
{
	api_initGpio(AC_ALARM_PIN,0);			// Input Mode
	api_initGpio(EXT_ALMOUT_PIN_0,0);		// Input Mode
	api_initGpio(EXT_ALMOUT_PIN_1,0);		// Input Mode
	api_initGpio(EXT_ALMOUT_PIN_2,0);		// Input Mode
	api_initGpio(EXT_ALMOUT_PIN_3,0);		// Input Mode
	api_initGpio(EXT_ALMOUT_PIN_4,0);		// Input Mode
	api_initGpio(VCC_5V_PG,0);				// Input Mode
	
	api_initGpio(RESERVED_0,0); 			// Input Mode
	api_initGpio(RESERVED_1,0); 			// Input Mode
}

extern short paprsts[3];

void run_alarm_rpt(struct repeater_struct *pdev)
{
// //	u16	 				alarm_max_cnt;
// 	int 				i,j;
// //	static int 			CurrAlarmCnt[40]= {0,};

// 	static int init_flag =1;
// 	char CurrAlarmSum[MAX_BAND]= {0,};;
// 	char CurrAlarmTotal = 0;
// 	static int psu_flag = 0;

// 	if(init_flag) {
// 		api_initGpio(AC_ALARM_PIN,0);			// Input Mode
// 		api_initGpio(EXT_ALMOUT_PIN_0,0);		// Input Mode
// 		api_initGpio(EXT_ALMOUT_PIN_1,0);		// Input Mode
// 		api_initGpio(EXT_ALMOUT_PIN_2,0);		// Input Mode
// 		api_initGpio(EXT_ALMOUT_PIN_3,0);		// Input Mode
// 		api_initGpio(EXT_ALMOUT_PIN_4,0);		// Input Mode
// 		api_initGpio(VCC_5V_PG,0);				// Input Mode
		
// 		api_initGpio(RESERVED_0,0);				// Input Mode
// 		api_initGpio(RESERVED_1,0);				// Input Mode
// 		init_flag = 0;
// 	}

// 	if(pdev->alarmDuration == 0)
// 	{
// 		alarm_max_cnt = 1;
// 	}
// 	else
// 	{
// //		alarm_max_cnt = (char)((pdev->alarmDuration >> 8) & 0xFF)*60*1 + (char)((pdev->alarmDuration >> 0) & 0xFF)*1;
// 		alarm_max_cnt = pdev->alarmDuration ;
// 	}

// //	printf("alarm_max_cnt[%d][%d]\n\r",pdev->alarmDuration,alarm_max_cnt);

// 	for(i = 0; i < MAX_BAND; i++)
// 	{
// 		if (pdev->bandAlive[i]) 
// 		{
// 			for (uint8_t sb = 0; sb < MAX_SB; sb++)	
// 			{				
// 					/*110. DL Input Low Alarm State   (R/A)*/
// 					if(pdev->dlInputLowerAlarmDummy[i]== _On) 			//	If Dummy 1, then Alarm 
// 						pdev->dlInputLowerAlarm[i] = 1;
// 					else if(pdev->dlInputLowerAlarmMask[i] == _Off)			// Alarm Mask		
// 						pdev->dlInputLowerAlarm[i] = 0;
// 					else {													// v°ǿ¡ µ�larm °⁤ 
// 						if((pdev->dlInputPwr[i][sb] < pdev->dlInputLowLevel[i][sb])&&((pdev->AmpOnoff[i] == _On)))
// 						{
// 							CurrAlarmCnt[dlInputLowerAlarmCnt_B18+i] += 1;
// 						}
// 						else
// 						{
// 							CurrAlarmCnt[dlInputLowerAlarmCnt_B18+i] -= 1;
// 						}
				
// 						if(CurrAlarmCnt[dlInputLowerAlarmCnt_B18+i] > alarm_max_cnt)	CurrAlarmCnt[dlInputLowerAlarmCnt_B18+i] = alarm_max_cnt;
// 						if(CurrAlarmCnt[dlInputLowerAlarmCnt_B18+i] < 0)				CurrAlarmCnt[dlInputLowerAlarmCnt_B18+i] = 0;
				
				
// 						if(CurrAlarmCnt[dlInputLowerAlarmCnt_B18+i] >= alarm_max_cnt) 		// When the alarm continues to occur for the alarm duration
// 							pdev->dlInputLowerAlarm[i] = 1;
// 						else if(CurrAlarmCnt[dlInputLowerAlarmCnt_B18+i] == 0) 
// 							pdev->dlInputLowerAlarm[i] = 0;	
// 						//		printf("dlInputLowerAlarmCnt_B18[%d][%d]>[%d][%d][%d]\n\r",pdev->dlInputPwr[B700M],pdev->dlInputLowLevel[B700M],CurrAlarmCnt[dlInputLowerAlarmCnt_B18],alarm_max_cnt,pdev->dlInputLowerAlarm[B700M]);
// 					}	

// 					/*111. DL Input Over(Spec) Alarm State   (R/A)*/
// 					if(pdev->dlInputOverSpecAlarmDummy[i]== _On)
// 					{
// 						pdev->dlInputOverSpecAlarm[i] = 1;
// 					}
// 					else if(pdev->dlInputOverSpecAlarmMask[i]== _Off) 
// 						pdev->dlInputOverSpecAlarm[i] = 0;
// 					else {	
// 						//				if(pdev->AmpOnoff[i] == _On)
// 						if(pdev->AmpoffReason[i] == _On)
// 						{
// 							if((pdev->dlInputPwr[i][sb] > pdev->dlInputOverLevelSpec[i][sb]))
// 							{
// 								CurrAlarmCnt[dlInputOverSpecAlarmCnt_B18+i] += 1;
// 							}
// 							else
// 							{
// 								CurrAlarmCnt[dlInputOverSpecAlarmCnt_B18+i] -= 1;
// 							}
// 						}
// 						if(CurrAlarmCnt[dlInputOverSpecAlarmCnt_B18+i] > alarm_max_cnt) 	CurrAlarmCnt[dlInputOverSpecAlarmCnt_B18+i] = alarm_max_cnt;
// 						if(CurrAlarmCnt[dlInputOverSpecAlarmCnt_B18+i] < 0) 				CurrAlarmCnt[dlInputOverSpecAlarmCnt_B18+i] = 0;

// 						if(CurrAlarmCnt[dlInputOverSpecAlarmCnt_B18+i] >= alarm_max_cnt)
// 							pdev->dlInputOverSpecAlarm[i] = 1;
// 						else if(CurrAlarmCnt[dlInputOverSpecAlarmCnt_B18+i] == 0) 
// 							pdev->dlInputOverSpecAlarm[i] = 0;	

// 						if(i == 2)
// 						{
// 						//	printf("AmpOnoff[%d][%d]>[%d][%d][%d]\n\r",pdev->AmpOnoff[i],pdev->AmpoffReason[i]);
// 						//	printf("dlInputOverSpecAlarmCnt [%d][%d]>[%d][%d][%d]\n\r",pdev->dlInputPwr[i],pdev->dlInputOverLevelSpec[i],CurrAlarmCnt[dlInputOverSpecAlarmCnt_B18+i],alarm_max_cnt,pdev->dlInputOverSpecAlarm[i]);
// 						}
// 					}	

// 					/*112. DL Output Over(Target) Alarm  State   (R/A)*/
// 					if(pdev->dlOutputOverTargetAlarmDummy[i]== _On)	
// 						pdev->dlOutputOverTargetAlarm[i] = 1;
// 					else if(pdev->dlOutputOverTargetAlarmMask[i]== _Off) 			
// 						pdev->dlOutputOverTargetAlarm[i] = 0;
// 					else {	
// 						if(pdev->AmpOnoff[i] == _On)
// 						{
// 							if((pdev->dlOutputPwr[i][sb] > pdev->dlOutputOverLevelTarget[i][sb])&&(pdev->sys_dl_Alc_Att[i] >= 3000))
// 							{
// 								CurrAlarmCnt[dlOutputOverTargetAlarmCnt_B18+i] += 1;
// 							}
// 							else
// 							{
// 								CurrAlarmCnt[dlOutputOverTargetAlarmCnt_B18+i] -= 1;
// 							}
// 						}
// 						if(CurrAlarmCnt[dlOutputOverTargetAlarmCnt_B18+i] > alarm_max_cnt) 	CurrAlarmCnt[dlOutputOverTargetAlarmCnt_B18+i] = alarm_max_cnt;
// 						if(CurrAlarmCnt[dlOutputOverTargetAlarmCnt_B18+i] < 0) 				CurrAlarmCnt[dlOutputOverTargetAlarmCnt_B18+i] = 0;

// 						if(CurrAlarmCnt[dlOutputOverTargetAlarmCnt_B18+i] >= alarm_max_cnt) 	
// 							pdev->dlOutputOverTargetAlarm[i] = 1;
// 						else if(CurrAlarmCnt[dlOutputOverTargetAlarmCnt_B18+i] == 0) 
// 							pdev->dlOutputOverTargetAlarm[i] = 0;	
// 					}	

// 					if(pdev->dlOutputOverSpecAlarmDummy[i]== _On)	
// 						pdev->dlOutputOverSpecAlarm[i] = 1;
// 					else if(pdev->dlOutputOverSpecAlarmMask[B700M]== _Off) 			
// 						pdev->dlOutputOverSpecAlarm[i] = 0;
// 					else {											
// 						if(pdev->AmpOnoff[i] == _On)
// 						{
// 							if(pdev->dlOutputPwr[i][sb] > pdev->dlOutputOverLevelSpec[i][sb])
// 							{
// 								CurrAlarmCnt[dlOutputOverSpecAlarmCnt_B18+i] += 1;
// 							}
// 							else
// 							{
// 								CurrAlarmCnt[dlOutputOverSpecAlarmCnt_B18+i] -= 1;
// 							}
// 						}
						
// 						if(CurrAlarmCnt[dlOutputOverSpecAlarmCnt_B18+i] > alarm_max_cnt) 	CurrAlarmCnt[dlOutputOverSpecAlarmCnt_B18+i] = alarm_max_cnt;
// 						if(CurrAlarmCnt[dlOutputOverSpecAlarmCnt_B18+i] < 0) 				CurrAlarmCnt[dlOutputOverSpecAlarmCnt_B18+i] = 0;

// 						if(CurrAlarmCnt[dlOutputOverSpecAlarmCnt_B18+i] >= alarm_max_cnt) 	
// 							pdev->dlOutputOverSpecAlarm[i] = 1;
// 						else if(CurrAlarmCnt[dlOutputOverSpecAlarmCnt_B18+i] == 0) 
// 							pdev->dlOutputOverSpecAlarm[i] = 0;	
// 					}

// 						//			printf("[%d]papr[%d][%d][%d]>[%d] \n", band,ldev->lms_pwr[DL],ldev->lms_pk[DL],ldev->papr[DL],paprsts[band]);

// 					if(pdev->dlGainAlarmDummy[i]== _On)	
// 						pdev->dlGainAlarm[i] = 1;
// 					else if(pdev->dlGainAlarmMask[i]== _Off) 			
// 						pdev->dlGainAlarm[i] = 0;
// 					else {		
// 							int curr = 0;
// 							int currMax;
// 							currMax = 500 + paprsts[i]*100;

// 							//					printf("[%d]papr[%d][%d]\n", i,paprsts[i],currMax);

// 							if(pdev->AmpOnoff[i] == _On)
// 							{
// 								curr = pdev->dlOutputPwr[i][sb] - pdev->dlRfOutputPower[i][sb];
// 								if((abs(curr) > currMax)&&(pdev->dlOutputPwr[i][sb] >= 0)) //5dB deviation
// 								{
// 									CurrAlarmCnt[dlGainAlarmCnt_B18+i] += 1;
// 								}
// 								else
// 								{
// 									CurrAlarmCnt[dlGainAlarmCnt_B18+i] -= 1;
// 								}
// 							}
// 						if(CurrAlarmCnt[dlGainAlarmCnt_B18+i] > alarm_max_cnt) 	CurrAlarmCnt[dlGainAlarmCnt_B18+i] = alarm_max_cnt;
// 						if(CurrAlarmCnt[dlGainAlarmCnt_B18+i] < 0) 				CurrAlarmCnt[dlGainAlarmCnt_B18+i] = 0;

// 						if(CurrAlarmCnt[dlGainAlarmCnt_B18+i] >= alarm_max_cnt) 	
// 							pdev->dlGainAlarm[i] = 1;
// 						else if(CurrAlarmCnt[dlGainAlarmCnt_B18+i] == 0) 
// 							pdev->dlGainAlarm[i] = 0;	
// 					}

// 					if(pdev->ulInputOverSpecAlarmDummy[i]== _On)	
// 					{
// 						pdev->ulInputOverSpecAlarm[i] = 1;
// 					}
// 					else if(pdev->ulInputOverSpecAlarmMask[i]== _Off) 			
// 						pdev->ulInputOverSpecAlarm[i] = 0;
// 					else {
// 		//				if(pdev->AmpOnoff[i] == _On)
// 						if(pdev->AmpoffReason[i] == _On)
// 						{
// 							if((pdev->ulInputPwr[i] > pdev->ulInputOverLevelSpec[i]))
// 							{
// 								CurrAlarmCnt[ulInputOverSpecAlarmCnt_B18+i] += 1;
// 							}
// 							else
// 							{
// 								CurrAlarmCnt[ulInputOverSpecAlarmCnt_B18+i] -= 1;
// 							}
// 						}
// 						if(CurrAlarmCnt[ulInputOverSpecAlarmCnt_B18+i] > alarm_max_cnt) 	CurrAlarmCnt[ulInputOverSpecAlarmCnt_B18+i] = alarm_max_cnt;
// 						if(CurrAlarmCnt[ulInputOverSpecAlarmCnt_B18+i] < 0) 				CurrAlarmCnt[ulInputOverSpecAlarmCnt_B18+i] = 0;

// 						if(CurrAlarmCnt[ulInputOverSpecAlarmCnt_B18+i] >= alarm_max_cnt) 	
// 							pdev->ulInputOverSpecAlarm[i] = 1;
// 						else if(CurrAlarmCnt[ulInputOverSpecAlarmCnt_B18+i] == 0) 
// 							pdev->ulInputOverSpecAlarm[i] = 0;	
// 					}

// 					if(pdev->ulOutputOverTargetAlarmDummy[i]== _On)	
// 						pdev->ulOutputOverTargetAlarm[i] = 1;
// 					else if(pdev->ulOutputOverTargetAlarmMask[i]== _Off)			
// 						pdev->ulOutputOverTargetAlarm[i] = 0;
// 					else {	
						
// 						if(pdev->AmpOnoff[i] == _On)
// 						{
// 							if((pdev->ulInputPwr[i] > pdev->ulOutputOverLevelTarget[i][sb])&&(pdev->sys_ul_Alc_Att[i] >= 3000))
// 							{
// 								CurrAlarmCnt[ulOutputOverTargetAlarmCnt_B18+i] += 1;
// 							}
// 							else
// 							{
// 								CurrAlarmCnt[ulOutputOverTargetAlarmCnt_B18+i] -= 1;
// 							}
// 						}
					
// 						if(CurrAlarmCnt[ulOutputOverTargetAlarmCnt_B18+i] > alarm_max_cnt)	CurrAlarmCnt[ulOutputOverTargetAlarmCnt_B18+i] = alarm_max_cnt;
// 						if(CurrAlarmCnt[ulOutputOverTargetAlarmCnt_B18+i] < 0)				CurrAlarmCnt[ulOutputOverTargetAlarmCnt_B18+i] = 0;
					
// 						if(CurrAlarmCnt[ulOutputOverTargetAlarmCnt_B18+i] >= alarm_max_cnt)	
// 							pdev->ulOutputOverTargetAlarm[i] = 1;
// 						else if(CurrAlarmCnt[ulOutputOverTargetAlarmCnt_B18+i] == 0) 
// 							pdev->ulOutputOverTargetAlarm[i] = 0; 
// 					}

// 					if(pdev->ulOutputOverSpecAlarmDummy[i]== _On)	
// 						pdev->ulOutputOverSpecAlarm[i] = 1;
// 					else if(pdev->ulOutputOverSpecAlarmMask[i]== _Off) 			
// 						pdev->ulOutputOverSpecAlarm[i] = 0;
// 					else {		
// 						if(pdev->AmpOnoff[i] == _On)
// 						{
// 							if(pdev->ulOutputPwr[i][sb] > pdev->ulOutputOverLevelSpec[i])
// 							{
// 								CurrAlarmCnt[ulOutputOverSpecAlarmCnt_B18+i] += 1;
// 							}
// 							else
// 							{
// 								CurrAlarmCnt[ulOutputOverSpecAlarmCnt_B18+i] -= 1;
// 							}
// 						}
// 						if(CurrAlarmCnt[ulOutputOverSpecAlarmCnt_B18+i] > alarm_max_cnt) 	CurrAlarmCnt[ulOutputOverSpecAlarmCnt_B18+i] = alarm_max_cnt;
// 						if(CurrAlarmCnt[ulOutputOverSpecAlarmCnt_B18+i] < 0) 				CurrAlarmCnt[ulOutputOverSpecAlarmCnt_B18+i] = 0;

// 						if(CurrAlarmCnt[ulOutputOverSpecAlarmCnt_B18+i] >= alarm_max_cnt) 	
// 							pdev->ulOutputOverSpecAlarm[i] = 1;
// 						else if(CurrAlarmCnt[ulOutputOverSpecAlarmCnt_B18+i] == 0) 
// 							pdev->ulOutputOverSpecAlarm[i] = 0;	
// 					}

// 					if(pdev->ulGainAlarmDummy[i]== _On)	
// 						pdev->ulGainAlarm[i] = 1;
// 					else if(pdev->ulGainAlarmMask[i]== _Off) 			
// 						pdev->ulGainAlarm[i] = 0;
// 					else {				
// 						int curr = 0;
// 						int currMax;
// 						currMax = 500;
						
// 						if(pdev->AmpOnoff[i] == _On)
// 						{
// 							curr = pdev->ulOutputPwr[i][sb] - pdev->ulRfOutputPower[i][sb];
// 							if((abs(curr) > currMax)&&(pdev->ulOutputPwr[i][sb] >= 0)) //5dB deviation
// 							{
// 								CurrAlarmCnt[ulGainAlarmCnt_B18+i] += 1;
// 							}
// 							else
// 							{
// 								CurrAlarmCnt[ulGainAlarmCnt_B18+i] -= 1;
// 							}
// 						}

// 						if(CurrAlarmCnt[ulGainAlarmCnt_B18+i] > alarm_max_cnt) 	CurrAlarmCnt[ulGainAlarmCnt_B18+i] = alarm_max_cnt;
// 						if(CurrAlarmCnt[ulGainAlarmCnt_B18+i] < 0) 				CurrAlarmCnt[ulGainAlarmCnt_B18+i] = 0;


// 						if(CurrAlarmCnt[ulGainAlarmCnt_B18+i] >= alarm_max_cnt) 	
// 							pdev->ulGainAlarm[i] = 1;
// 						else if(CurrAlarmCnt[ulGainAlarmCnt_B18+i] == 0) 
// 							pdev->ulGainAlarm[i] = 0;	
// 					}

// 					if(pdev->lowIsolationAlarmDummy[i]== _On)	
// 						pdev->lowIsolationAlarm[i] = 1;
// 					else if(pdev->lowIsolationAlarmMask[i]== _Off) 			
// 						pdev->lowIsolationAlarm[i] = 0;
// 					else {	
						
// 		//				if(pdev->AmpOnoff[i] == _On)
// 						if(pdev->AmpoffReason[i] == _On)
// 						{
// 							if(pdev->Isolation[i] <= pdev->LowIsolationLevel[i])
// 							{
// 								CurrAlarmCnt[lowIsolationAlarmCnt_B18+i] += 1;
// 							}
// 							else
// 							{
// 								CurrAlarmCnt[lowIsolationAlarmCnt_B18+i] -= 1;
// 							}
// 						}
						
// 						if(CurrAlarmCnt[lowIsolationAlarmCnt_B18+i] > alarm_max_cnt) 	CurrAlarmCnt[lowIsolationAlarmCnt_B18+i] = alarm_max_cnt;
// 						if(CurrAlarmCnt[lowIsolationAlarmCnt_B18+i] < 0) 				CurrAlarmCnt[lowIsolationAlarmCnt_B18+i] = 0;

// 						if(CurrAlarmCnt[lowIsolationAlarmCnt_B18+i] >= alarm_max_cnt) 	
// 							pdev->lowIsolationAlarm[i] = 1;
// 						else if(CurrAlarmCnt[lowIsolationAlarmCnt_B18+i] == 0) 
// 							pdev->lowIsolationAlarm[i] = 0;	
// 					}

// 					if(pdev->isolationSDAlarmDummy[i]== _On)	
// 					{
// 						pdev->isolationSDAlarm[i] = 1;
// 					}
// 					else if(pdev->isolationSDAlarmMask[i]== _Off) 			
// 						pdev->isolationSDAlarm[i] = 0;
// 					else {	
						
// 						if(pdev->AmpOnoff[i] == _On)
// 						{
// 							if(pdev->Isolation[i] <= pdev->IsolationSDLevel[i])
// 							{
// 								CurrAlarmCnt[isolationSDAlarmCnt_B18+i] += 1;
// 							}
// 							else
// 							{
// 								CurrAlarmCnt[isolationSDAlarmCnt_B18+i] -= 1;
// 							}
// 						}
// 						if(CurrAlarmCnt[isolationSDAlarmCnt_B18+i] > alarm_max_cnt) 	CurrAlarmCnt[isolationSDAlarmCnt_B18+i] = alarm_max_cnt;
// 						if(CurrAlarmCnt[isolationSDAlarmCnt_B18+i] < 0) 				CurrAlarmCnt[isolationSDAlarmCnt_B18+i] = 0;

// 						if(CurrAlarmCnt[isolationSDAlarmCnt_B18+i] >= alarm_max_cnt) 	
// 							pdev->isolationSDAlarm[i] = 1;
// 						else if(CurrAlarmCnt[isolationSDAlarmCnt_B18+i] == 0) 
// 							pdev->isolationSDAlarm[i] = 0;	
						
// 		//				if(i== 0)
// 		//					printf("isolationSDAlarm[%d][%d]\n\r",CurrAlarmCnt[isolationSDAlarmCnt_B18],pdev->isolationSDAlarm[0]);
// 					}

// 					if(pdev->pllAlarmDummy[i]== _On)		
// 					{
// 						pdev->pllAlarm[i] = 1;
// 					}	
// 					else if(pdev->pllAlarmMask[i] == _Off)
// 						pdev->pllAlarm[i] = 0;
// 					else {	
// 		/*
// 						if ((isPllLocked(i) == 0)&&((pdev->AmpOnoff[i] == _On))) {
// 							CurrAlarmCnt[pllAlarmCnt_B18+i] += 1;
// 						}
// 						else
// 						{
// 							CurrAlarmCnt[pllAlarmCnt_B18+i] -= 1;
// 						}
// 		*/				
// 						if(pdev->AmpoffReason[i] == _On)
// 						{
// 							if ((isPllLocked(i) == 0)) {
// 								CurrAlarmCnt[pllAlarmCnt_B18+i] += 1;
// 							}
// 							else
// 							{
// 								CurrAlarmCnt[pllAlarmCnt_B18+i] -= 1;
// 							}
// 						}

// 						if(CurrAlarmCnt[pllAlarmCnt_B18+i] > alarm_max_cnt) 	CurrAlarmCnt[pllAlarmCnt_B18+i] = alarm_max_cnt;
// 						if(CurrAlarmCnt[pllAlarmCnt_B18+i] < 0) 				CurrAlarmCnt[pllAlarmCnt_B18+i] = 0;

// 						if(CurrAlarmCnt[pllAlarmCnt_B18+i] >= alarm_max_cnt) 		
// 							pdev->pllAlarm[i] = 1;
// 						else if(CurrAlarmCnt[pllAlarmCnt_B18+i] == 0) 
// 							pdev->pllAlarm[i] = 0;	
// 					}
// 			}
// 		}
// 		else
// 		{
// 			CurrAlarmCnt[dlInputLowerAlarmCnt_B18+i] = 0;
// 			CurrAlarmCnt[dlInputOverSpecAlarmCnt_B18+i] = 0;
// 			CurrAlarmCnt[dlOutputOverTargetAlarmCnt_B18+i] = 0;
// 			CurrAlarmCnt[dlOutputOverSpecAlarmCnt_B18+i] = 0;
// 			CurrAlarmCnt[dlGainAlarmCnt_B18+i] = 0;
// 			CurrAlarmCnt[ulInputOverSpecAlarmCnt_B18+i] = 0;
// 			CurrAlarmCnt[ulOutputOverTargetAlarmCnt_B18+i] = 0;
// 			CurrAlarmCnt[ulOutputOverSpecAlarmCnt_B18+i] = 0;
// 			CurrAlarmCnt[ulGainAlarmCnt_B18+i] = 0;
// 			CurrAlarmCnt[lowIsolationAlarmCnt_B18+i] = 0;
// 			CurrAlarmCnt[isolationSDAlarmCnt_B18+i] = 0;
// 			CurrAlarmCnt[pllAlarmCnt_B18+i] = 0;

// 			pdev->dlInputLowerAlarm[i] = 0; 
// 			pdev->dlInputOverSpecAlarm[i] = 0;	
// 			pdev->dlOutputOverTargetAlarm[i] = 0;	
// 			pdev->dlOutputOverSpecAlarm[i] = 0; 
// 			pdev->dlGainAlarm[i] = 0;	
// 			pdev->ulInputOverSpecAlarm[i] = 0;	
// 			pdev->ulOutputOverTargetAlarm[i] = 0; 
// 			pdev->ulOutputOverSpecAlarm[i] = 0; 
// 			pdev->ulGainAlarm[i] = 0;	
// 			pdev->lowIsolationAlarm[i] = 0; 
// 			pdev->isolationSDAlarm[i] = 0;	
// 			pdev->pllAlarm[i] = 0;	
// 		}
// 	}


// 	//// temperatureAlarm
// 	if(pdev->temperatureAlarmDummy== _On)							// If Dummy 1, then Alarm 
// 	{
// 		pdev->temperatureAlarm = 1;
// 	}		
// 	else if(pdev->temperatureAlarmMask== _Off) 						// Alarm Mask		
// 		pdev->temperatureAlarm = 0;
// 	else {		
// 		if( pdev->temperature > pdev->tempHighLimit)
// 			CurrAlarmCnt[temperatureAlarmCnt] += 1;
// 		else 			
// 			CurrAlarmCnt[temperatureAlarmCnt] -= 1;

// 		if(CurrAlarmCnt[temperatureAlarmCnt] > alarm_max_cnt) 	CurrAlarmCnt[temperatureAlarmCnt] = alarm_max_cnt;
// 		if(CurrAlarmCnt[temperatureAlarmCnt] < 0) 				CurrAlarmCnt[temperatureAlarmCnt] = 0;
// //		printf("temperature[%d][%d]>[%d][%d]\n\r",pdev->temperature,pdev->tempHighLimit,CurrAlarmCnt[temperatureAlarmCnt],alarm_max_cnt);
// 		if(CurrAlarmCnt[temperatureAlarmCnt] >= alarm_max_cnt) // When the alarm continues to occur for the alarm duration
// 			pdev->temperatureAlarm = 1;
// 		else if(CurrAlarmCnt[temperatureAlarmCnt] == 0) 
// 			pdev->temperatureAlarm = 0;	
// 	}
	
// 	if(pdev->ext1AlarmDummy== _On)		
// 		pdev->ext1Alarm = 1;
// 	else if(pdev->ext1AlarmMask == _Off)
// 		pdev->ext1Alarm = 0;
// 	else {		
// 		if(pdev->ext1_alarm_type == 0)		// 0:open, 1 :closed
// 		{
// 			if (api_getGpio(EXT_ALMOUT_PIN_0) == 0) {
// 				CurrAlarmCnt[ext1AlarmCnt] += 1;
// 			}
// 			else
// 			{
// 				CurrAlarmCnt[ext1AlarmCnt] -= 1;
// 			}
// 		}
// 		else
// 		{
// 			if (api_getGpio(EXT_ALMOUT_PIN_0) == 1) {
// 				CurrAlarmCnt[ext1AlarmCnt] += 1;
// 			}
// 			else
// 			{
// 				CurrAlarmCnt[ext1AlarmCnt] -= 1;
// 			}
// 		}
// 		if(CurrAlarmCnt[ext1AlarmCnt] > alarm_max_cnt) 	CurrAlarmCnt[ext1AlarmCnt] = alarm_max_cnt;
// 		if(CurrAlarmCnt[ext1AlarmCnt] < 0) 				CurrAlarmCnt[ext1AlarmCnt] = 0;


// 		if(CurrAlarmCnt[ext1AlarmCnt] >= alarm_max_cnt) 		
// 			pdev->ext1Alarm = 1;
// 		else if(CurrAlarmCnt[ext1AlarmCnt] == 0) 
// 			pdev->ext1Alarm = 0;	
// 	}			

// 	if(pdev->ext2AlarmDummy == _On)		
// 		pdev->ext2Alarm = 1;
// //	else if(pdev->ext1AlarmMask == _Off)
// 	else if(pdev->ext2AlarmMask == _Off) ////20260107 correction
// 		pdev->ext2Alarm = 0;
// 	else {														
// 		if(pdev->ext2_alarm_type == 0)		// 0:open, 1 :closed
// 		{
// 			if (api_getGpio(EXT_ALMOUT_PIN_1) == 0) {
// 				CurrAlarmCnt[ext2AlarmCnt] += 1;
// 			}
// 			else
// 			{
// 				CurrAlarmCnt[ext2AlarmCnt] -= 1;
// 			}
// 		}
// 		else
// 		{
// 			if (api_getGpio(EXT_ALMOUT_PIN_1) == 1) {
// 				CurrAlarmCnt[ext2AlarmCnt] += 1;
// 			}
// 			else
// 			{
// 				CurrAlarmCnt[ext2AlarmCnt] -= 1;
// 			}
// 		}
// 		if(CurrAlarmCnt[ext2AlarmCnt] > alarm_max_cnt) 	CurrAlarmCnt[ext2AlarmCnt] = alarm_max_cnt;
// 		if(CurrAlarmCnt[ext2AlarmCnt] < 0) 				CurrAlarmCnt[ext2AlarmCnt] = 0;


// 		if(CurrAlarmCnt[ext2AlarmCnt] >= alarm_max_cnt) 		
// 			pdev->ext2Alarm = 1;
// 		else if(CurrAlarmCnt[ext2AlarmCnt] == 0) 
// 			pdev->ext2Alarm = 0;	
// 	}			

// 	if(pdev->ext3AlarmDummy== _On)		
// 		pdev->ext3Alarm = 1;
// 	else if(pdev->ext3AlarmMask == _Off)
// 		pdev->ext3Alarm = 0;
// 	else {														
// 		if(pdev->ext3_alarm_type == 0)		// 0:open, 1 :closed
// 		{
// 			if (api_getGpio(EXT_ALMOUT_PIN_2) == 0) {
// 				CurrAlarmCnt[ext3AlarmCnt] += 1;
// 			}
// 			else
// 			{
// 				CurrAlarmCnt[ext3AlarmCnt] -= 1;
// 			}
// 		}
// 		else
// 		{
// 			if (api_getGpio(EXT_ALMOUT_PIN_2) == 1) {
// 				CurrAlarmCnt[ext3AlarmCnt] += 1;
// 			}
// 			else
// 			{
// 				CurrAlarmCnt[ext3AlarmCnt] -= 1;
// 			}
// 		}
// 		if(CurrAlarmCnt[ext3AlarmCnt] > alarm_max_cnt) 	CurrAlarmCnt[ext3AlarmCnt] = alarm_max_cnt;
// 		if(CurrAlarmCnt[ext3AlarmCnt] < 0) 				CurrAlarmCnt[ext3AlarmCnt] = 0;

// 		if(CurrAlarmCnt[ext3AlarmCnt] >= alarm_max_cnt) 		
// 			pdev->ext3Alarm = 1;
// 		else if(CurrAlarmCnt[ext3AlarmCnt] == 0) 
// 			pdev->ext3Alarm = 0;	
// 	}			

// 	if(pdev->ext4AlarmDummy== _On)		
// 		pdev->ext4Alarm = 1;
// 	else if(pdev->ext4AlarmMask == _Off)
// 		pdev->ext4Alarm = 0;
// 	else {			

// 		if(pdev->ext4_alarm_type == 0)		// 0:open, 1 :closed
// 		{
// 			if (api_getGpio(EXT_ALMOUT_PIN_3) == 0) {
// 				CurrAlarmCnt[ext4AlarmCnt] += 1;
// 			}
// 			else
// 			{
// 				CurrAlarmCnt[ext4AlarmCnt] -= 1;
// 			}
// 		}
// 		else
// 		{
// 			if (api_getGpio(EXT_ALMOUT_PIN_3) == 1) {
// 				CurrAlarmCnt[ext4AlarmCnt] += 1;
// 			}
// 			else
// 			{
// 				CurrAlarmCnt[ext4AlarmCnt] -= 1;
// 			}
// 		}
// 		if(CurrAlarmCnt[ext4AlarmCnt] > alarm_max_cnt) 	CurrAlarmCnt[ext4AlarmCnt] = alarm_max_cnt;
// 		if(CurrAlarmCnt[ext4AlarmCnt] < 0) 				CurrAlarmCnt[ext4AlarmCnt] = 0;

		
// 		if(CurrAlarmCnt[ext4AlarmCnt] >= alarm_max_cnt) 		
// 			pdev->ext4Alarm = 1;
// 		else if(CurrAlarmCnt[ext4AlarmCnt] == 0) 
// 			pdev->ext4Alarm = 0;	
// //			printf("ext4Alarm [%d]:[%d]\n",CurrAlarmCnt[ext4AlarmCnt],pdev->ext4Alarm);
// 	}		
	
// 	if(pdev->ext5AlarmDummy== _On)		
// 		pdev->ext5Alarm = 1;
// 	else if(pdev->ext5AlarmMask == _Off)
// 		pdev->ext5Alarm = 0;
// 	else {														

// 		if(pdev->ext5_alarm_type == 0)		// 0:open, 1 :closed
// 		{
// 			if (api_getGpio(EXT_ALMOUT_PIN_4) == 0) {
// 				CurrAlarmCnt[ext5AlarmCnt] += 1;
// 			}
// 			else
// 			{
// 				CurrAlarmCnt[ext5AlarmCnt] -= 1;
// 			}
// 		}
// 		else
// 		{
// 			if (api_getGpio(EXT_ALMOUT_PIN_4) == 1) {
// 				CurrAlarmCnt[ext5AlarmCnt] += 1;
// 			}
// 			else
// 			{
// 				CurrAlarmCnt[ext5AlarmCnt] -= 1;
// 			}
// 		}
// 		if(CurrAlarmCnt[ext5AlarmCnt] > alarm_max_cnt) 	CurrAlarmCnt[ext5AlarmCnt] = alarm_max_cnt;
// 		if(CurrAlarmCnt[ext5AlarmCnt] < 0) 				CurrAlarmCnt[ext5AlarmCnt] = 0;

// 		if(CurrAlarmCnt[ext5AlarmCnt] >= alarm_max_cnt) 		
// 			pdev->ext5Alarm = 1;
// 		else if(CurrAlarmCnt[ext5AlarmCnt] == 0) 
// 			pdev->ext5Alarm = 0;	

//		printf("ext5Alarm[%d][%d]\n",CurrAlarmCnt[ext5AlarmCnt] ,pdev->ext5Alarm);
//	}			

//	printf("ext1Alarm[%d][%d][%d][%d][%d]\n",pdev->ext1Alarm,pdev->ext2Alarm,pdev->ext3Alarm,pdev->ext4Alarm,pdev->ext5Alarm);
// #if 1

// #if 0
// 	if(pdev->psuAlarmDummy== _On)		
// 		pdev->psuAlarm = 1;
// 	else if(pdev->psuAlarmMask == _Off)
// 	{
// 		pdev->psuAlarm = 0;
// 	}
// 	else {		
// 		if(getPsuAlarm() == 0)
// 		{
// 			pdev->psuAlarm = 1;
// 		}
// 		else
// 		{
// 			pdev->psuAlarm = 0; 
// 		}
// //		if(debug_init) printf("psuAlarm[%d]\n",pdev->psuAlarm);
// 	}	
// #endif

// #if 1
// 	if(pdev->psuAlarmDummy== _On)		
// 		pdev->psuAlarm = 1;
// 	else if(pdev->psuAlarmMask == _Off)
// 	{
// 		pdev->psuAlarm = 0;
// 	}
// 	else {	
// #if 0		
// 		if(getPsuAlarm() == 0)
// 		{
// 			pdev->psuAlarm = 1;
// 		}
// 		else
// 		{
// 			pdev->psuAlarm = 0; 
// 		}
// #endif
// 		if(getPsuAlarm() == 0)
// 		{
// 			CurrAlarmCnt[psuAlarmCnt] += 1;
// 		}
// 		else
// 		{
// 			CurrAlarmCnt[psuAlarmCnt] -= 1;
// 		}
// 		if(CurrAlarmCnt[psuAlarmCnt] > psu_alarm_max_cnt)		CurrAlarmCnt[psuAlarmCnt] = psu_alarm_max_cnt;
// 		if(CurrAlarmCnt[psuAlarmCnt] < 0)						CurrAlarmCnt[psuAlarmCnt] = 0;

// 		if(CurrAlarmCnt[psuAlarmCnt] >= psu_alarm_max_cnt)
// 		{
// 			pdev->psuAlarm = 1;
// 		}
// 		else if(CurrAlarmCnt[psuAlarmCnt] ==  0) 
// 		{
// 			pdev->psuAlarm = 0; 
// 		}
// 	}	
// #endif


	// if(pdev->powerOffAlarmDummy == _On)		
	// 	pdev->powerOffAlarm = 1;
	// else if(pdev->powerOffAlarmMask == _Off)
	// 	pdev->powerOffAlarm = 0;
	// else {								
	// 	if (getACAlarm() == 0) {
	// 		CurrAlarmCnt[powerOffAlarm_Cnt] += 1;
	// 	}
	// 	else
	// 	{
	// 		CurrAlarmCnt[powerOffAlarm_Cnt] -= 1;
	// 	}
		
	// 	if(CurrAlarmCnt[powerOffAlarm_Cnt] > ac_alarm_max_cnt) 	CurrAlarmCnt[powerOffAlarm_Cnt] = ac_alarm_max_cnt;
	// 	if(CurrAlarmCnt[powerOffAlarm_Cnt] < 0) 					CurrAlarmCnt[powerOffAlarm_Cnt] = 0;


	// 	if(CurrAlarmCnt[powerOffAlarm_Cnt] >= ac_alarm_max_cnt)
	// 	{
	// 		pdev->powerOffAlarm = 1;
	// 		pdev->psuAlarm = 0; 
			
	// 		if(debug_init) printf("0 powerOffAlarm[%d]\n\r",pdev->powerOffAlarm);
	// 	}
	// 	else if(CurrAlarmCnt[powerOffAlarm_Cnt] == 0) 
	// 	{
	// 		pdev->powerOffAlarm = 0;	
	// 	}
		
	// }
//#endif	


// if((pdev->powerOffAlarm == 1)||(pdev->psuAlarm == 1))
// {

// 	pdev->ext1Alarm = 0;	
// 	pdev->ext2Alarm = 0;	
// 	pdev->ext3Alarm = 0;	
// 	pdev->ext4Alarm = 0;	
// 	pdev->ext5Alarm = 0;	
// 	for(i = 0; i < MAX_BAND; i++)
// 	{
// 		pdev->dlInputOverSpecAlarm[i] = 0;	
// 		pdev->ulInputOverSpecAlarm[i] = 0;	
// 		pdev->pllAlarm[i] = 0;	
// 	}
// }


#if 0
	if(pdev->psuAlarmDummy== _On)		
		pdev->psuAlarm = 1;
	else if(pdev->psuAlarmMask == _Off)
	{
		pdev->psuAlarm = 0;
	}
	else {		
			if (api_getGpio(VCC_5V_PG) == 0) {
				CurrAlarmCnt[psuAlarmCnt] += 1;
			}
			else
			{
				CurrAlarmCnt[psuAlarmCnt] -= 1;
			}
			if(CurrAlarmCnt[psuAlarmCnt] > psu_alarm_max_cnt)		CurrAlarmCnt[psuAlarmCnt] = psu_alarm_max_cnt;
			if(CurrAlarmCnt[psuAlarmCnt] < 0)						CurrAlarmCnt[psuAlarmCnt] = 0;

			if(CurrAlarmCnt[psuAlarmCnt] >= psu_alarm_max_cnt)
			{
				pdev->psuAlarm = 1;
				
				if(psu_reset_init)
				{
					psu_flag = 1;
					psuAlarmflag = 1;
				}
			}
//			else if(CurrAlarmCnt[psuAlarmCnt] < 2) 
			else if(CurrAlarmCnt[psuAlarmCnt] ==  0) 
			{
				pdev->psuAlarm = 0; 
				if(psu_flag == 1)
				{
					psu_flag = 0;
					if(psu_reset_init)
					{
						reset_flag =1;
						rpt_Ctrl(pdev);
					}
				}		
			}
			if(debug_init)
				printf("1 psuAlarmCnt[%d][%d]>[%d]:[%d]\n\r",CurrAlarmCnt[psuAlarmCnt],psu_alarm_max_cnt,pdev->psuAlarm,psuAlarmflag);
	}	

	if(pdev->powerOffAlarmDummy == _On)		
		pdev->powerOffAlarm = 1;
	else if(pdev->powerOffAlarmMask == _Off)
		pdev->powerOffAlarm = 0;
	else {								
//		if (__AC_ALARM == 0) {
		if (api_getGpio(VCC_5V_PG) == 0) {
			CurrAlarmCnt[powerOffAlarm_Cnt] += 1;
		}
		else
		{
			CurrAlarmCnt[powerOffAlarm_Cnt] -= 1;
		}
		
		if(CurrAlarmCnt[powerOffAlarm_Cnt] > psu_alarm_max_cnt) 	CurrAlarmCnt[powerOffAlarm_Cnt] = psu_alarm_max_cnt;
		if(CurrAlarmCnt[powerOffAlarm_Cnt] < 0) 					CurrAlarmCnt[powerOffAlarm_Cnt] = 0;

		if(CurrAlarmCnt[powerOffAlarm_Cnt] >= psu_alarm_max_cnt)
		{
			pdev->powerOffAlarm = 1;
			if(psu_reset_init)
			{
				psu_flag = 1;
				psuAlarmflag = 1;
			}			
		}
		else if(CurrAlarmCnt[powerOffAlarm_Cnt] == 0) 
		{
			pdev->powerOffAlarm = 0;	
			if(psu_flag == 1)
			{
				psu_flag = 0;
				if(psu_reset_init)
				{
					reset_flag =1;
					rpt_Ctrl(pdev);
				}
			}	
		}

		if(debug_init)
			printf("1 powerOffAlarm_Cnt[%d][%d]>[%d]:[%d]\n\r",CurrAlarmCnt[powerOffAlarm_Cnt],psu_alarm_max_cnt,pdev->powerOffAlarm,psuAlarmflag);
	}
#endif	

	// if(pdev->ShipDefaultSetting == _On)		
	// 	pdev->testAlarm = 1;
	// else 
	// {	
	// 	pdev->testAlarm = 0;
	// }

	// for(i=0;i<MAX_BAND;i++)
	// {
	// 	pdev->AlarmLed[i] = 	pdev->dlInputLowerAlarm[i] +
	// 						pdev->dlInputOverSpecAlarm[i] +
	// 						pdev->dlOutputOverTargetAlarm[i] +
	// 						pdev->dlOutputOverSpecAlarm[i] +
	// 						pdev->dlGainAlarm[i] +
	// 						pdev->ulInputOverSpecAlarm[i] +
	// 						pdev->ulOutputOverTargetAlarm[i] +
	// 						pdev->ulOutputOverSpecAlarm[i] +
	// 						pdev->ulGainAlarm[i] +
	// 						pdev->lowIsolationAlarm[i] +
	// 						pdev->isolationSDAlarm[i] +
	// 						pdev->pllAlarm[i];
		
	// }

//	printf("1 dlInputLowerAlarm[%d][%d][%d]\n\r",pdev->dlInputLowerAlarm[0],pdev->dlInputLowerAlarm[1],pdev->dlInputLowerAlarm[2]);

	// for(i=0;i<MAX_BAND;i++)
	// {
	// 	CurrAlarmSum[i] =	pdev->dlInputOverSpecAlarm[i] +
	// 						pdev->ulInputOverSpecAlarm[i] +
	// 						pdev->isolationSDAlarm[i] +
	// 						pdev->pllAlarm[i];
	// }

	// pdev->totalAlarm 	= 	CurrAlarmSum[0] +
	// 					 	CurrAlarmSum[1] +
	// 						CurrAlarmSum[2] +
	// 						pdev->psuAlarm +
	// 						pdev->temperatureAlarm;

//	printf("totalAlarm[%d][%d][%d][%d][%d]\n\r ",CurrAlarmSum[0],CurrAlarmSum[1],CurrAlarmSum[2],pdev->psuAlarm,pdev->temperatureAlarm);


//if(((pdev->modemLocalIp[0]== 0)&&(pdev->modemLocalIp[1]== 0)&&(pdev->modemLocalIp[2]== 0)&&(pdev->modemLocalIp[3]== 0)))
//// rpt_ptr->Reserved_62[0] +QENG: "servingcell","NOCONN" check 3 CONNECT
////  0 : NOCONN  1: LIMSRV  2: SEARCH 3 : CONNECT
	// if((pdev->Reserved_62[0] == 0)||(pdev->Reserved_62[0] == 3))
	// {
	// 	pdev->ModemAlarmLed  = 0;
	// 	pdev->HeartbeatAlarm  = 0;
	// }
	// else
	// {
	// 	pdev->ModemAlarmLed  = 1;
	// 	pdev->HeartbeatAlarm = 1;
	// }

#if 0
	if(((pdev->modemLocalIp[0]== 0)&&(pdev->modemLocalIp[1]== 0)&&(pdev->modemLocalIp[2]== 0)&&(pdev->modemLocalIp[3]== 0))
		||(pdev->Reserved_62[0] != 3))
	{
		pdev->ModemAlarmLed  = 1;
		pdev->HeartbeatAlarm = 1;
	}
	else
	{
		pdev->ModemAlarmLed  = 0;
		pdev->HeartbeatAlarm  = 0;
	}
#endif

//	printf("servingcell : [%d]\n\r ",pdev->Reserved_62[0]);

	boot_mode = api_getGpio(RESERVED_1);

//	printf("runLedAlarm[%d][%d][%d]>[%d] : [%d][%d]\n\r ",pdev->AlarmLed[B700M],pdev->AlarmLed[B800M],pdev->AlarmLed[B1900M],pdev->totalAlarm,pdev->psuAlarm,pdev->temperatureAlarm);

}


#define EVENT_OCCUR           0x01
#define EVENT_NOT             0x00
    
void syncAlarmUpdate(unsigned char idx) {
    // struct repeater_struct *prpt;    

    // prpt = getRptDev();
}

int getAlarmStatus(uchar idx) {
    // struct repeater_struct *prpt;    

    // prpt = getRptDev();
    return 1;    
//    return alarmsyncs[idx].sts;    
}

void alarm_history(void) 
{
    // int        idx;
    // for(idx=0;idx<MAX_ALARM_IDX;idx++) {
    // }
}

extern void B18_Led(unsigned char val);
extern void B3_Led(unsigned char val);
extern void B1_Led(unsigned char val);
extern void PwrLed(unsigned char val);
extern void ALMLed(unsigned char val);
extern void ModemLed(unsigned char val);

// void runLedAlarm(struct repeater_struct *prpt) {

// //	printf("runLedAlarm[%d][%d][%d]>[%d] \n\r ",prpt->AlarmLed[B700M],prpt->AlarmLed[B800M],prpt->AlarmLed[B1900M],prpt->totalAlarm);

// 	if((prpt->psuAlarm == 1)||(prpt->powerOffAlarm == 1))
// 	{
// 		PwrLed(LED_Alarm);
// 		prpt->LED_Status[0] = LED_Alarm;

// /*		
// 		prpt->LED_Status[2] = LED_Alarm;
// 		prpt->LED_Status[3] = LED_Alarm;
// 		prpt->LED_Status[4] = LED_Alarm;
// 		prpt->LED_Status[5] = LED_Alarm;

		
// 		B18_Led(LED_Alarm);
// 		B3_Led(LED_Alarm);
// 		B1_Led(LED_Alarm);
// 		ALMLed(LED_Alarm);
// */

// 		if(((prpt->AmpOnoff[B700M] == _Off)&&(prpt->AmpoffReason[B700M] == _Off))&&
// 			((prpt->AmpOnoff[B800M] == _Off)&&(prpt->AmpoffReason[B800M] == _Off))&&
// 			((prpt->AmpOnoff[B1900M] == _Off)&&(prpt->AmpoffReason[B1900M] == _Off)))			
// 			{
// 				ALMLed(LED_Off);
// 				prpt->LED_Status[2] = LED_Off;
// 			}
// 		else
// 		{
// 			ALMLed(LED_Alarm);
// 			prpt->LED_Status[2] = LED_Alarm;
// 		}

// 		if((prpt->AmpOnoff[B700M] == _Off)&&(prpt->AmpoffReason[B700M] == _Off))
// 		{
// 			B18_Led(LED_Off);
// 			prpt->LED_Status[3] = LED_Off;
// 		}
// 		else 
// 		{
// 			B18_Led(LED_Alarm);
// 			prpt->LED_Status[3] = LED_Alarm;
// 		}		

// 		if((prpt->AmpOnoff[B800M] == _Off)&&(prpt->AmpoffReason[B800M] == _Off))
// 		{
// 			B3_Led(LED_Off);
// 			prpt->LED_Status[4] = LED_Off;
// 		}
// 		else 
// 		{
// 			B3_Led(LED_Alarm);
// 			prpt->LED_Status[4] = LED_Alarm;
// 		}

// 		if((prpt->AmpOnoff[B1900M] == _Off)&&(prpt->AmpoffReason[B1900M] == _Off))
// 		{
// 			B1_Led(LED_Off);
// 			prpt->LED_Status[5] = LED_Off;
// 		}
// 		else 
// 		{
// 			B1_Led(LED_Alarm);
// 			prpt->LED_Status[5] = LED_Alarm;
// 		}		
// 	}
// 	else
// 	{
// 		PwrLed(LED_Normal);
// 		prpt->LED_Status[0] = LED_Normal;


// 		if((prpt->AmpOnoff[B700M] == _Off)&&(prpt->AmpoffReason[B700M] == _Off))
// 		{
// 			B18_Led(LED_Off);
// 			prpt->LED_Status[3] = LED_Off;
// 		}
// 		else if(prpt->AlarmLed[B700M] > 0)
// 		{
// 			B18_Led(LED_Alarm);
// 			prpt->LED_Status[3] = LED_Alarm;
// 		}
// 		else
// 		{
// 			B18_Led(LED_Normal);
// 			prpt->LED_Status[3] = LED_Normal;
// 		}

// 		if((prpt->AmpOnoff[B800M] == _Off)&&(prpt->AmpoffReason[B800M] == _Off))
// 		{
// 			B3_Led(LED_Off);
// 			prpt->LED_Status[4] = LED_Off;
// 		}
// 		else if(prpt->AlarmLed[B800M] > 0)
// 		{
// 			B3_Led(LED_Alarm);
// 			prpt->LED_Status[4] = LED_Alarm;
// 		}
// 		else
// 		{
// 			B3_Led(LED_Normal);
// 			prpt->LED_Status[4] = LED_Normal;
// 		}

// 		if((prpt->AmpOnoff[B1900M] == _Off)&&(prpt->AmpoffReason[B1900M] == _Off))
// 		{
// 			B1_Led(LED_Off);
// 			prpt->LED_Status[5] = LED_Off;
// 		}
// 		else if(prpt->AlarmLed[B1900M] > 0)
// 		{
// 			B1_Led(LED_Alarm);
// 			prpt->LED_Status[5] = LED_Alarm;
// 		}
// 		else
// 		{
// 			B1_Led(LED_Normal);
// 			prpt->LED_Status[5] = LED_Normal;
// 		}

// 		if(prpt->totalAlarm > 0)
// 		{
// 			ALMLed(LED_Alarm);
// 			prpt->LED_Status[2] = LED_Alarm;
// 		}
// 		else
// 		{
// 			ALMLed(LED_Normal);
// 			prpt->LED_Status[2] = LED_Normal;
// 		}


		
// 	}




// 	// if(prpt->ModemAlarmLed == 1)
// 	// {
// 	// 	ModemLed(LED_Alarm);
// 	// 	prpt->LED_Status[1] = LED_Alarm;
// 	// }
// 	// else
// 	// {
// 	// 	ModemLed(LED_Normal);
// 	// 	prpt->LED_Status[1] = LED_Normal;
// 	// }
// //	if(debug_init) printf("1 psuAlarm[%d]\n",prpt->psuAlarm);

// //	if(prpt->psuAlarm == 1)

// }

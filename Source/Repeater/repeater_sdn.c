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
// #include "lte.h"
// #include "tbl.h"
// #include "psa.h"
// #include "cal.h"    
// #include "sanity.h"   


// #define	SDN_NORMAL			0
// #define SDN_RETRY1			1
// #define	SDN_RETRY2_START	2 
// #define	SDN_RETRY2			3
// #define	SDN_RETRY3_START	4
// #define	SDN_RETRY3			5
// #define	SDN_RETRY4_START	6
// #define SDN_RETRY4			7
// #define	SDN_RETRY5_START	8
// #define	SDN_RETRY5  		9
// #define SHUTDOWN			10
// #define SDN_PERIOD			1					/* 1->1��, 2->0.5�� */


// struct sdn_fsm {
// 	unsigned int	state;
// 	unsigned int	timer;
// 	unsigned int	recovery_timer;
// 	u8				counter;    				//shutdown counter (0~4) 4�϶� ���� shutdown
// 	s16				outpwr;
// 	s16				sdnlvl;
// //	u8				_Alarm;
// };

// extern int			CurrAlarmCnt[44];
// extern u16 			alarm_max_cnt;
// extern void rpt_Ctrl(struct repeater_struct *pdev);


// static struct sdn_fsm sdn_fsm[2][3] = 				/* 2Path (������/������) 4SB(SB0, SB1, SB2, SB3)Finite State Machine */
// {	
// 	{ // DL 
// 		{
// 			SDN_NORMAL,
// 			0,
// 			0,
// 			0,
// 			0,
// 			0,
// 		},
// 		{
// 			SDN_NORMAL,
// 			0,
// 			0,
// 			0,
// 			0,
// 			0,
			
// 		},
// 		{
// 			SDN_NORMAL,
// 			0,
// 			0,
// 			0,
// 			0,
// 			0,
// 		},
// 	},
	
// 	{ // UL
// 		{
// 			SDN_NORMAL,
// 			0,
// 			0,
// 			0,
// 			0,
// 			0,
// 		},
// 		{
// 			SDN_NORMAL,
// 			0,
// 			0,
// 			0,
// 			0,
// 			0,
// 		},
// 		{
// 			SDN_NORMAL,
// 			0,
// 			0,
// 			0,
// 			0,
// 			0,
// 		},
// 	},	
	
// };			

// void init_sdn(struct sdn_fsm *psdn)
// {
// 	psdn->state	=	SDN_NORMAL;
// 	psdn->timer	=	0;
// 	psdn->recovery_timer	=	0;
// }


// uchar sdnState(uchar path, uchar sb)
// {
// 	return ((uchar)sdn_fsm[path][sb].state);
// }

// uchar sdnStatus(uchar path, uchar sb)
// {
// 	uchar	retval;
	
// 	switch (sdn_fsm[path][sb].state) {
// 	case SDN_NORMAL : 
// 		retval = 0;
// 		break;
// 	case SDN_RETRY1 : 
// 	case SDN_RETRY2 : 
// 	case SDN_RETRY3 :
// 	case SDN_RETRY4 :
// 		retval = 2;
// 		break;
// 	case SDN_RETRY2_START : 
// 	case SDN_RETRY3_START : 
// 	case SDN_RETRY4_START : 
// 		retval = 1;
// 		break;
// 	case SHUTDOWN : 
// 		retval = 2;
// 		break;
// 	default:
// 		break;
// 	}
// 	return (retval);
// }

// // Type : 1, Temperature SD, PLL SD, DL/UL Input SD : 
// // Type : 2, Isolation SD :
// static int runShutFsm(struct sdn_fsm *psdn, char hpa_onoff, char _CurrAlarm,char Type)
// {
// 	int retval=0;  	
// //	printf("1 runShutFsm[%d][%d][%d][%d]\n\r",psdn->state,hpa_onoff,_CurrAlarm,Type);

// 	switch(psdn->state) {
// 	case SDN_NORMAL: 											/* ���� ����					*/
// 		if(!hpa_onoff) {			
// 			psdn->state = SDN_NORMAL;
// 			break;
// 		}		
// 		//else if(psdn->outpwr >= psdn->sdnlvl) {		
// 		else if(_CurrAlarm == 1) { 	
// 			psdn->state = SDN_RETRY1;
					
// 			if(Type == 1)
// 			{
// 				psdn->state = SDN_RETRY2;
// 				retval	= -1;
// 			}
// 			else
// 			{
// 				retval	= -1;
// 			}
// 			break;
// 		}
// 		psdn->timer = 0;
// 		psdn->recovery_timer = 0;
// 		psdn->counter = 0;
		
// 		break;

// 	case SDN_RETRY1:	///Retry
// 		if(_CurrAlarm == 1) 
// 		{			
// 			if(psdn->timer >= (SDN_PERIOD*10)) {		
// 				retval 		= 1;
// 				//psdn->state = SDN_RETRY2_START;
// 				psdn->state = SDN_NORMAL;
// 				psdn->timer = 0;
// 			//	printf("4 tp \n\r");
// 				break;
// 			}
// 		//	retval 		= 5;
			
// 			psdn->recovery_timer = 0;
// 			psdn->timer++;
// 			// printf("5 tp [%d]\n\r",psdn->timer);
			
// 		} else {
// 			if(psdn->recovery_timer >= (SDN_PERIOD*10)) {				// �������� ���� �Ǿ��� ���,
// 				retval 		= 2;										// 1�� �� ���� �����̸� Shut down Ƚ�� �ʱ�ȭ
// 				psdn->state = SDN_NORMAL;
// 				psdn->recovery_timer = 0;
// 				break;
// 			}
// 		//	retval 		= 5;
// 			psdn->timer = 0;
// 			psdn->recovery_timer++;
// 		}				
// 		break;

// 	case SDN_RETRY2:  												//
// 		if(_CurrAlarm == 1) {			
// 			retval		= -1;
// 			psdn->recovery_timer = 0;
// 			psdn->timer++;
// 		} else {
// 			psdn->state = SDN_NORMAL;
// 			retval		= 2;
// 			psdn->timer = 0;
// 			psdn->recovery_timer++;
// 		}
// 		break;

// //	case SDN_RETRY3_START:											/* retry2�� shutdown �� ���� �ܰ�. 5��  ���� HPA ON �� �ٽ� �˻� */ //56*5
// //		break;
// //
// //	case SDN_RETRY3:  												// ����° ���� 3�ʰ� ��������, ����° Shut down
// //		break;
// //		
// //	case SDN_RETRY4_START:											/* retry3�� shutdown �� ���� �ܰ�. 1�ð� ���� HPA ON �� �ٽ� �˻� */
// //		break;
// //
// //	case SDN_RETRY4:  												// �׹�°  ���� 10�ʰ� ��������, �׹�°(����) Shut down
// //		break;		
// //
// //	case SHUTDOWN:
// //		psdn->counter 	=  4;
// //		retval 			= -1;
// //		break;


// 	default:
// 		break;
// 	}
// 	//printf("retval:%d\n",retval);
// 	return (retval);
// }



// void runShutDown(struct repeater_struct *pdev)
// {
// 	static int status_DL[3] = {0,};
// 	static int status_UL[3] = {0,};
	
// 	int Currstatus[3] = {0,};
// 	int comAlarm = 0;
// 	int CurrIsoSDAlarm[3] = {0,};
// 	int CurrAlarm[3] = {0,};

// 	int i;
//     static int init_flag[2][3] = {{0,},{0,}};
// 	static unsigned int	state[4] = {0,};
// 	static unsigned int	timer[4] = {0,};
	
// 	static char Type = 0;

// 	for(i = 0; i < MAX_BAND; i++)
// 	{
// 		if(pdev->isolationSDAlarm[i])
// 		{
// 			CurrIsoSDAlarm[i]  = 1;
// 			Type = 2; ///Retry
// 		}
// 		else 
// 			CurrIsoSDAlarm[i]  = 0;

// 		if((pdev->pllAlarm[i])||(pdev->dlInputOverSpecAlarm[i])||(pdev->ulInputOverSpecAlarm[i]))
// 		{
// 			Currstatus[i] = 1;
// 			Type = 1; ///ShutDown
// 		}
// 		else 
// 			Currstatus[i] = 0;
// 	}

// 	for(i = 0; i < MAX_BAND; i++)
// 	{
// 		sdn_fsm[DL][i].state = state[i];

// //		if( pdev->ShutdownOnOff == _On)
// 		{
// 			if(CurrIsoSDAlarm[i] == 1)
// 				CurrAlarm[i] = 1;
// 		}
		
// 		if(Currstatus[i] == 1)
// 			CurrAlarm[i] = 1;

// 		//printf("6 tp [%d][%d]:[%d][%d][%d]\n\r",i,Type,Currstatus[i], CurrAlarm[i],sdn_fsm[DL][i].state);
// 		status_DL[i] = runShutFsm(&sdn_fsm[DL][i], 1,CurrAlarm[i], Type);
// 		state[i] = sdn_fsm[DL][i].state;
		
// 		//printf("7 tp [%d][%d]:[%d][%d][%d]>[%d]\n\r",i,Type,Currstatus[i], CurrAlarm[i],sdn_fsm[DL][i].state,status_DL[i]);
// 		if(Type == 1)///ShutDown
// 		{
// 			if (status_DL[i] == -1) {		// 
// 			//	printf("3 AmpOff\n\r");
// 				pdev->AmpOnoff[B700M+i] = _Off;
// 				rpt_Ctrl(pdev);
// 			}
// 			else if (status_DL[i] == 2) {		// 
// 			//	printf("4 Ampon\n\r");
//  				pdev->AmpOnoff[B700M+i] = _On;
// 				rpt_Ctrl(pdev);
// 			}
// 		}
// 		else if(Type == 2)///Isolation SD Retry
// 		{
// 			if (status_DL[i] == -1) {		// 
// 				pdev->AmpOnoff[B700M+i] = _Off;
// 				rpt_Ctrl(pdev);
// 			}		
// 		//	else if (status_DL[i] == 5) {		// 
// 		//		pdev->AmpOnoff[B700M+i] = _Off;
// 		//		rpt_Ctrl(pdev);
// 		//	}		
// 			else if (status_DL[i] == 1) {		// 
// 				pdev->AmpOnoff[B700M+i] = _On;
// 				rpt_Ctrl(pdev);
				
// 				CurrAlarmCnt[isolationSDAlarmCnt_B18+i] = 0;
// 				pdev->isolationSDAlarm[i] = 0;		
// 			}		
// 		}
// 	}

// // Common SD 처리
// 	#if 1
// 	if(pdev->temperatureAlarm)
// 	{
// 		comAlarm = 1;
// 		Type = 1;		//ShutDown
// 	}
// 	else
// 	{
// 		comAlarm = 0;
// 	}

// 	sdn_fsm[UL][0].state = state[3];
// 	status_UL[0] = runShutFsm(&sdn_fsm[UL][0], 1,comAlarm,Type);
//  	state[3] = sdn_fsm[UL][0].state;

// 	if (status_UL[0] == -1) {		// 
// 		pdev->AmpOnoff[B700M] = _Off;
// 		pdev->AmpOnoff[B800M] = _Off;
// 		pdev->AmpOnoff[B1900M] = _Off;
// 		rpt_Ctrl(pdev);
// 	}
// 	else if (status_UL[0] == 2) { 		// 
// 		pdev->AmpOnoff[B700M] = _On;
// 		pdev->AmpOnoff[B800M] = _On;
// 		pdev->AmpOnoff[B1900M] = _On;
// 		rpt_Ctrl(pdev);
// 	}		
//   #endif
//  //	printf("temperature[%d][%d]>[%d][%d]:[%d]\n\r",pdev->temperature,pdev->tempHighLimit,CurrAlarmCnt[temperatureAlarmCnt],alarm_max_cnt,com_flag);
// }



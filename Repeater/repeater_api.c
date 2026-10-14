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
#include <time.h>
#include <pthread.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <math.h>
#include "repeater.h"
#include "config.h"
#include "lte.h"
#include "protocol_private.h"
#include "tbl.h"
#include "lte.h"

//#include <configuration.h>

/* 
 * Declared as a global variable to avoid exhausting the stack of the Task calling this function.
 */
static struct repeater_info 		pinfo;
int loadRepeaterInfo(struct repeater_struct *pdev);
void saveRepeaterInfo(struct repeater_struct *pdev);
void saveRepeaterInfoDef(void);

/*
 * loadRepeaterInfo()
 *	/firmware/data/
 
 */

// extern s8 AmpoffFlag[MAX_BAND];
// extern s8 PwmFlag;




int loadRepeaterInfo(struct repeater_struct *pdev)
{
// 	int i, j, fd;
// 	char fname[128];

// 	memset((void *)fname, 0, sizeof(fname));
// 	sprintf(fname, "/firmware/data/%s", "repeater");
// 	fd = open(fname, O_RDONLY);

// 	if (fd > 0)
// 	{
// 		read(fd, (char *)&pinfo, sizeof(struct repeater_info));
// 		close(fd);
// 	}
// 	else
// 	{
// 		printf("[load] failed to open file repeater\n");
// 		return -1;
// 	}

// 	printf("load %s file done..\n", "repeater");

// 	for (j = 0; j < 20; j++)
// 	{
// 		pdev->serialNumber[j] 	= pinfo.serialNumber[j];
// 	}

// 	for (j = 0; j < 4; j++)
// 	{
// 		pdev->ems1Ip[j] 	= pinfo.ems1Ip[j];
// 		pdev->ems2Ip[j] 	= pinfo.ems2Ip[j];
// 	}

//     printf("ems1Ip: [%d][%d][%d][%d]\n", pdev->ems1Ip[0], pdev->ems1Ip[1], pdev->ems1Ip[2], pdev->ems1Ip[3]);
//     printf("ems2Ip: [%d][%d][%d][%d]\n", pdev->ems2Ip[0], pdev->ems2Ip[1], pdev->ems2Ip[2], pdev->ems2Ip[3]);

	
// 	for (j = 0; j < 20; j++)
// 	{
// 		pdev->ApnAddress[j] 	= pinfo.ApnAddress[j];
// 		pdev->ApnPassword[j] 	= pinfo.ApnPassword[j];
// 	}
// //	for (j = 0; j < 25; j++)
// 	for (j = 0; j < 30; j++)
// 	{
// //		pdev->ApnId[j] 			= pinfo.ApnId[j];
// 	}

// 	for (j = 0; j < 50; j++)
// 	{
// //		pdev->ApnId_New[j] 			= pinfo.ApnId_New[j];
// 	}

// 	pdev->tempHighLimit			= pinfo.tempHighLimit;
// 	for (j = 0; j < 2; j++) 
// 	{
// 		pdev->HeartbeatTime[j] 	= pinfo.HeartbeatTime[j];
// 	}

// 	for (j = 0; j < 11; j++) 
// 	{
// 		pdev->OperatingTime[j] 	= pinfo.OperatingTime[j];
// 	}

// 	pdev->alarmDuration			= pinfo.alarmDuration;
// 	pdev->ext1_alarm_type		= pinfo.ext1_alarm_type;
// 	pdev->ext2_alarm_type		= pinfo.ext2_alarm_type;
// 	pdev->ext3_alarm_type		= pinfo.ext3_alarm_type;
// 	pdev->ext4_alarm_type		= pinfo.ext4_alarm_type;
// 	pdev->ext5_alarm_type		= pinfo.ext5_alarm_type;

// 	for (j = 0; j < 42; j++)
// 	{
// 		pdev->ext1_alarm_name[j] 	= pinfo.ext1_alarm_name[j];
// 		pdev->ext2_alarm_name[j] 	= pinfo.ext2_alarm_name[j];
// 		pdev->ext3_alarm_name[j] 	= pinfo.ext3_alarm_name[j];
// 		pdev->ext4_alarm_name[j] 	= pinfo.ext4_alarm_name[j];
// 		pdev->ext5_alarm_name[j] 	= pinfo.ext5_alarm_name[j];
// 	}
// 	pdev->FwDownload		= 0; //pinfo.FwDownload;

// 	for (j = 0; j < 4; j++)
// 	{
// 		pdev->FwDownloadSvrIP[j] 	= pinfo.FwDownloadSvrIP[j];
// 	}

// 	for (j = 0; j < 50; j++)
// 	{
// 		pdev->FwDownloadFilePath[j] 	= pinfo.FwDownloadFilePath[j];
// 		pdev->FwName1[j] 	= pinfo.FwName1[j];
// 		pdev->FwName2[j] 	= pinfo.FwName2[j];

// 	}

// 	for (j = 0; j < 20; j++)
// 	{
// 		pdev->FwDownloadUserID[j]	= pinfo.FwDownloadUserID[j];
// 		pdev->FwDownloadPassword[j]	= pinfo.FwDownloadPassword[j];

// 	}

// 	for (j = 0; j < 2048; j++)
// 	{
// 		pdev->AuthenticationKey[j] 	= pinfo.AuthenticationKey[j];
// 	}

// 	for (j = 0; j < 4; j++)
// 	{
// 		pdev->LogFileUpload[j] 	= pinfo.LogFileUpload[j];
// 	}

// 	for (j = 0; j < 50; j++)
// 	{
// 		pdev->LogFilePath[j] 	= pinfo.LogFilePath[j];
// 	}

// 	for (j = 0; j < 20; j++)
// 	{
// 		pdev->LogFileName1[j] 	= pinfo.LogFileName1[j];
// 		pdev->LogFileName2[j] 	= pinfo.LogFileName2[j];
// 	}

// 	for (i = 0; i < MAX_BAND; i++)
// 	{
// 		pdev->dlSetGain[i]		= pinfo.dlSetGain[i];

// 		pdev->dlInputLowLevel[i]			= pinfo.dlInputLowLevel[i];
// 		pdev->dlInputOverLevelSpec[i]		= pinfo.dlInputOverLevelSpec[i];
// 		pdev->dlOutputOverLevelTarget[i]	= pinfo.dlOutputOverLevelTarget[i];
// 		pdev->dlOutputOverLevelSpec[i]		= pinfo.dlOutputOverLevelSpec[i];
// 		pdev->dlAlcOnoff[i]					= pinfo.dlAlcOnoff[i];
// 		pdev->AmpOnoff[i]					= pinfo.AmpOnoff[i];
// 		pdev->ulSetGain[i]					= pinfo.ulSetGain[i];
// 		pdev->ulInputOverLevelSpec[i]		= pinfo.ulInputOverLevelSpec[i];
// 		pdev->ulOutputOverLevelTarget[i]	= pinfo.ulOutputOverLevelTarget[i];
// 		pdev->ulOutputOverLevelSpec[i]		= pinfo.ulOutputOverLevelSpec[i];
// 		pdev->ulAlcOnoff[i]					= pinfo.ulAlcOnoff[i];
// 		pdev->LinkBalancedOnOff[i]			= pinfo.LinkBalancedOnOff[i];
// 		pdev->ulGainoffset[i]				= pinfo.ulGainoffset[i];
// 		pdev->LowIsolationLevel[i]			= pinfo.LowIsolationLevel[i];
// 		pdev->IsolationSDLevel[i]			= pinfo.IsolationSDLevel[i];
// 		pdev->AutoFilterOnOff[i]			= pinfo.AutoFilterOnOff[i];
// 		pdev->Bandwdith[i]					= pinfo.Bandwdith[i];
// //		pdev->EARFCN[i]						= pinfo.EARFCN[i];
// 		pdev->ShutdownOnOff[i]				= pinfo.ShutdownOnOff[i];
// 		pdev->CenterFrequency[i]			= pinfo.CenterFrequency[i];
// //		printf("0 CenterFrequency[%d][%d]\n",i,pdev->CenterFrequency[i]);

// #if 0
// 		if((pdev->CenterFrequency[0] == 0))
// 		{
// 			pdev->CenterFrequency[0]= 784100;
// 		}
			
// 		if(pdev->CenterFrequency[1] == 0)
// 		{
// 			pdev->CenterFrequency[1]= 1545400;	///// 1545300
// 		}			
// 		if(pdev->CenterFrequency[2] == 0)
// 		{
// 			pdev->CenterFrequency[2]= 2198600;
// 		}	
// #endif
		
// //		printf("1 CenterFrequency[%d][%d]\n",i,pdev->CenterFrequency[i]);
// ////////Mask
// 		pdev->dlInputLowerAlarmMask[i]		= pinfo.dlInputLowerAlarmMask[i];
// 		pdev->dlInputOverSpecAlarmMask[i]	= pinfo.dlInputOverSpecAlarmMask[i];
// 		pdev->dlOutputOverTargetAlarmMask[i]= pinfo.dlOutputOverTargetAlarmMask[i];
// 		pdev->dlOutputOverSpecAlarmMask[i]	= pinfo.dlOutputOverSpecAlarmMask[i];
// 		pdev->dlGainAlarmMask[i]			= pinfo.dlGainAlarmMask[i];
// 		pdev->ulInputOverSpecAlarmMask[i]	= pinfo.ulInputOverSpecAlarmMask[i];
// 		pdev->ulOutputOverTargetAlarmMask[i]= pinfo.ulOutputOverTargetAlarmMask[i];
// 		pdev->ulOutputOverSpecAlarmMask[i]	= pinfo.ulOutputOverSpecAlarmMask[i];
// 		pdev->ulGainAlarmMask[i]			= pinfo.ulGainAlarmMask[i];
// 		pdev->lowIsolationAlarmMask[i]		= pinfo.lowIsolationAlarmMask[i];
// 		pdev->isolationSDAlarmMask[i]		= pinfo.isolationSDAlarmMask[i];
// 		pdev->pllAlarmMask[i]				= pinfo.pllAlarmMask[i];
// 		pdev->GainAlarmSetting[i]			= pinfo.GainAlarmSetting[i];
// 		pdev->dlOutputOffset[i]				= pinfo.dlOutputOffset[i];
// 		pdev->ulOutputOffset[i]				= pinfo.ulOutputOffset[i];
// 		pdev->dl_dsp_att_user_init[i]		= pinfo.AttGain[DL][i];
// 		pdev->ul_dsp_att_user_init[i]		= pinfo.AttGain[UL][i];
// 		pdev->pllOffset[i]					= pinfo.pllOffset[i];

// 		pdev->dlDncGain[i]					= pinfo.dlDncGain[i];
// 		pdev->ulDncGain[i]					= pinfo.ulDncGain[i];
// 		pdev->dlUpcGain[i]					= pinfo.dlUpcGain[i];
// 		pdev->ulUpcGain[i]					= pinfo.ulUpcGain[i];

// 		pdev->sys_dl_dnc_gain_offset[i]		= pinfo.dlDncGainOffset[i];
// 		pdev->sys_ul_dnc_gain_offset[i]		= pinfo.ulDncGainOffset[i];

// 		pdev->sys_dl_upc_gain_offset[i]		= pinfo.dlUpcGainOffset[i];
// 		pdev->sys_ul_upc_gain_offset[i]		= pinfo.ulUpcGainOffset[i];

// 		pdev->sys_dl_alc_papr[i] 			= pinfo.sys_dl_alc_papr[i];
// 		pdev->sys_dl_alc_offset[i] 			= pinfo.sys_dl_alc_offset[i];
// 		pdev->sys_ul_alc_offset[i] 			= pinfo.sys_ul_alc_offset[i];

// 		pdev->sys_dl_dnc_attn_offset[i]		= pinfo.sys_dl_dnc_attn_offset[i];
// 		pdev->sys_ul_dnc_attn_offset[i]		= pinfo.sys_ul_dnc_attn_offset[i];
		
	
// 		pdev->sys_ul_alc_papr[i]			= pinfo.sys_ul_alc_papr[i];

// 		pdev->AmpoffReason[i]				= pinfo.AmpoffReason[i];
// 		pdev->Xth[i]						= pinfo.__Xth[i];
// 		pdev->IsoLimit[i]					= pinfo.IsoLimit[i];
// 		if(pinfo.IsoLimit[i] == 0) 			pdev->IsoLimit[i] = -3000;
// 	}


	
// //	if((pdev->Xth[0] >= 0)||(pdev->Xth[0] <= -2000)) pdev->Xth[0] = -1500;
// //	if((pdev->Xth[1] <= 0)||(pdev->Xth[1] >= 300)) pdev->Xth[1] = 100;
// 	if(pdev->Xth[0] <= -1500)  pdev->Xth[0] = -1500;
// 	if(pdev->Xth[1] <= 300)    pdev->Xth[1] = 500;


	
// 	pdev->temperatureAlarmMask	= pinfo.temperatureAlarmMask;
// 	pdev->ext1AlarmMask			= pinfo.ext1AlarmMask;
// 	pdev->ext2AlarmMask 		= pinfo.ext2AlarmMask;
// 	pdev->ext3AlarmMask 		= pinfo.ext3AlarmMask;
// 	pdev->ext4AlarmMask 		= pinfo.ext4AlarmMask;
// 	pdev->ext5AlarmMask 		= pinfo.ext5AlarmMask;
// 	pdev->powerOffAlarmMask 	= pinfo.powerOffAlarmMask;
// 	pdev->psuAlarmMask 			= pinfo.psuAlarmMask;
// 	pdev->TempOffset 			= pinfo.TempOffset;
// 	pdev->ilcOnoff 				= pinfo.ilcOnoff;
// //	pdev->Xth[0] 				= pinfo.Xth;

// 	pdev->ModemBandSelect 		= pinfo.ModemBandSelect;

// 	if(pdev->ModemBandSelect  > 6)
// 	{
// 		pdev->ModemBandSelect= 0;
// 	}	
// 	pdev->PwmDac 				= pinfo.PwmDac;
// 	if(pdev->PwmDac ==0 )		pdev->PwmDac = 0x7000;

// 	pdev->InAlcOnoff 			= pinfo.InAlcOnoff;


	return (1);
}

/*
 * saveRepeaterInfo()
 * Filesystem
 */
void saveRepeaterInfo(struct repeater_struct *pdev)
{
// 	char fname[128];
// 	int i,j,fd;

// 	/* Store To File System */
// 	memset((void *)fname, 0, sizeof(fname));
// 	sprintf(fname, "/firmware/data/%s", "repeater");


// 	for (j = 0; j < 20; j++)
// 	{
// 		pinfo.serialNumber[j] 	= pdev->serialNumber[j];
// 	}

// 	for (j = 0; j < 4; j++)
// 	{
// 		pinfo.ems1Ip[j] 	= pdev->ems1Ip[j];
// 		pinfo.ems2Ip[j] 	= pdev->ems2Ip[j];
// 	}
	
// 	for (j = 0; j < 20; j++)
// 	{
// 		pinfo.ApnAddress[j] 	= pdev->ApnAddress[j];
// 		pinfo.ApnPassword[j] 	= pdev->ApnPassword[j];
// 	}

// //	for (j = 0; j < 25; j++)
// 	for (j = 0; j < 30; j++)
// 	{	
// //		pinfo.ApnId[j] 			= pdev->ApnId[j];
// 	}

// 	for (j = 0; j < 50; j++)
// 	{	
// //		pinfo.ApnId_New[j] 		= pdev->ApnId_New[j];
// 	}

// 	pinfo.tempHighLimit			= pdev->tempHighLimit;
// 	for (j = 0; j < 2; j++)
// 	{
// 		pinfo.HeartbeatTime[j] 	= pdev->HeartbeatTime[j];
// 	}

// 	for (j = 0; j < 11; j++) 
// 	{
// 		pinfo.OperatingTime[j] 	= pdev->OperatingTime[j];
// 	}

// 	pinfo.alarmDuration			= pdev->alarmDuration;
// 	pinfo.ext1_alarm_type		= pdev->ext1_alarm_type;
// 	pinfo.ext2_alarm_type		= pdev->ext2_alarm_type;
// 	pinfo.ext3_alarm_type		= pdev->ext3_alarm_type;
// 	pinfo.ext4_alarm_type		= pdev->ext4_alarm_type;
// 	pinfo.ext5_alarm_type		= pdev->ext5_alarm_type;

// 	for (j = 0; j < 42; j++)
// 	{
// 		pinfo.ext1_alarm_name[j] 	= pdev->ext1_alarm_name[j];
// 		pinfo.ext2_alarm_name[j] 	= pdev->ext2_alarm_name[j];
// 		pinfo.ext3_alarm_name[j] 	= pdev->ext3_alarm_name[j];
// 		pinfo.ext4_alarm_name[j] 	= pdev->ext4_alarm_name[j];
// 		pinfo.ext5_alarm_name[j] 	= pdev->ext5_alarm_name[j];
// 	}
// 	pinfo.FwDownload				= 0; //pdev->FwDownload;

// 	for (j = 0; j < 4; j++)
// 	{
// 		pinfo.FwDownloadSvrIP[j] 	= pdev->FwDownloadSvrIP[j];
// 	}

// 	for (j = 0; j < 50; j++)
// 	{
// 		pinfo.FwDownloadFilePath[j] = pdev->FwDownloadFilePath[j];
// 		pinfo.FwName1[j] 	= pdev->FwName1[j];
// 		pinfo.FwName2[j] 	= pdev->FwName2[j];
// 	}

// 	for (j = 0; j < 20; j++)
// 	{

// 		pinfo.FwDownloadUserID[j]	= pdev->FwDownloadUserID[j];
// 		pinfo.FwDownloadPassword[j]	= pdev->FwDownloadPassword[j];

// 	}
// 	for (j = 0; j < 2048; j++)
// 	{
// 		pinfo.AuthenticationKey[j] 	= pdev->AuthenticationKey[j];
// 	}

// 	for (j = 0; j < 4; j++)
// 	{
// 		pinfo.LogFileUpload[j] 	= pdev->LogFileUpload[j];
// 	}

// 	for (j = 0; j < 50; j++)
// 	{
// 		pinfo.LogFilePath[j] 		= pdev->LogFilePath[j];
// 	}

// 	for (j = 0; j < 20; j++)
// 	{
// 		pinfo.LogFileName1[j] 	= pdev->LogFileName1[j];
// 		pinfo.LogFileName2[j] 	= pdev->LogFileName2[j];
// 	}

// 	for (i = 0; i < MAX_BAND; i++)
// 	{
// 		pinfo.dlSetGain[i]				= pdev->dlSetGain[i];

// 		pinfo.dlInputLowLevel[i]		= pdev->dlInputLowLevel[i];
// 		pinfo.dlInputOverLevelSpec[i]	= pdev->dlInputOverLevelSpec[i];
// 		pinfo.dlOutputOverLevelTarget[i]= pdev->dlOutputOverLevelTarget[i];
// 		pinfo.dlOutputOverLevelSpec[i]	= pdev->dlOutputOverLevelSpec[i];
// 		pinfo.dlAlcOnoff[i]				= pdev->dlAlcOnoff[i];

// 		// if( AmpoffFlag[i])
// 		// {
// 		// 	pinfo.AmpOnoff[i]				= pdev->AmpOnoff[i];
// 		// 	pinfo.AmpoffReason[i]			= pdev->AmpoffReason[i];
// 		// 	AmpoffFlag[i] = 0;
// 		// }
		
// 		pinfo.ulSetGain[i]				= pdev->ulSetGain[i];
// 		pinfo.ulInputOverLevelSpec[i]		= pdev->ulInputOverLevelSpec[i];
// 		pinfo.ulOutputOverLevelTarget[i]	= pdev->ulOutputOverLevelTarget[i];
// 		pinfo.ulOutputOverLevelSpec[i]	= pdev->ulOutputOverLevelSpec[i];
// 		pinfo.ulAlcOnoff[i]				= pdev->ulAlcOnoff[i];
// 		pinfo.LinkBalancedOnOff[i]		= pdev->LinkBalancedOnOff[i];
// 		pinfo.ulGainoffset[i]			= pdev->ulGainoffset[i];
// 		pinfo.LowIsolationLevel[i]		= pdev->LowIsolationLevel[i];
// 		pinfo.IsolationSDLevel[i]		= pdev->IsolationSDLevel[i];
// 		pinfo.AutoFilterOnOff[i]		= pdev->AutoFilterOnOff[i];
// 		pinfo.Bandwdith[i]				= pdev->Bandwdith[i];
// //		pinfo.EARFCN[i]					= pdev->EARFCN[i];
// 		pinfo.ShutdownOnOff[i]			= pdev->ShutdownOnOff[i];
// 		pinfo.CenterFrequency[i]		= pdev->CenterFrequency[i];
// ////////Mask
// 		pinfo.dlInputLowerAlarmMask[i]		= pdev->dlInputLowerAlarmMask[i];
// 		pinfo.dlInputOverSpecAlarmMask[i]		= pdev->dlInputOverSpecAlarmMask[i];
// 		pinfo.dlOutputOverTargetAlarmMask[i]	= pdev->dlOutputOverTargetAlarmMask[i];
// 		pinfo.dlOutputOverSpecAlarmMask[i]		= pdev->dlOutputOverSpecAlarmMask[i];
// 		pinfo.dlGainAlarmMask[i]				= pdev->dlGainAlarmMask[i];
// 		pinfo.ulInputOverSpecAlarmMask[i]		= pdev->ulInputOverSpecAlarmMask[i];
// 		pinfo.ulOutputOverTargetAlarmMask[i]	= pdev->ulOutputOverTargetAlarmMask[i];
// 		pinfo.ulOutputOverSpecAlarmMask[i]	= pdev->ulOutputOverSpecAlarmMask[i];
// 		pinfo.ulGainAlarmMask[i]			= pdev->ulGainAlarmMask[i];
// 		pinfo.lowIsolationAlarmMask[i]		= pdev->lowIsolationAlarmMask[i];
// 		pinfo.isolationSDAlarmMask[i]		= pdev->isolationSDAlarmMask[i];
// 		pinfo.pllAlarmMask[i]				= pdev->pllAlarmMask[i];
// 		pinfo.GainAlarmSetting[i]			= pdev->GainAlarmSetting[i];
// 		pinfo.dlOutputOffset[i]				= pdev->dlOutputOffset[i];
// 		pinfo.ulOutputOffset[i]				= pdev->ulOutputOffset[i];
// 		pinfo.AttGain[DL][i]				= pdev->dl_dsp_att_user_init[i];
// 		pinfo.AttGain[UL][i]				= pdev->ul_dsp_att_user_init[i];
// 		pinfo.pllOffset[i]					= pdev->pllOffset[i];

// 		pinfo.dlDncGain[i]					= pdev->dlDncGain[i];
// 		pinfo.ulDncGain[i]					= pdev->ulDncGain[i];
// 		pinfo.dlUpcGain[i]					= pdev->dlUpcGain[i];
// 		pinfo.ulUpcGain[i]					= pdev->ulUpcGain[i];

// 		pinfo.dlDncGainOffset[i]			= pdev->sys_dl_dnc_gain_offset[i];
// 		pinfo.ulDncGainOffset[i]			= pdev->sys_ul_dnc_gain_offset[i];

// 		pinfo.dlUpcGainOffset[i]			= pdev->sys_dl_upc_gain_offset[i];
// 		pinfo.ulUpcGainOffset[i]			= pdev->sys_ul_upc_gain_offset[i];

// 		pinfo.AlcSetp[DL][i]				= pdev->AlcSetp[DL][i];
// 		pinfo.AlcSetp[UL][i]				= pdev->AlcSetp[UL][i];

// 		pinfo.sys_dl_alc_papr[i]			= pdev->sys_dl_alc_papr[i];
// 		pinfo.sys_dl_alc_offset[i]			= pdev->sys_dl_alc_offset[i];
// 		pinfo.sys_ul_alc_offset[i]			= pdev->sys_ul_alc_offset[i];

// 		pinfo.sys_dl_dnc_attn_offset[i]		= pdev->sys_dl_dnc_attn_offset[i];
// 		pinfo.sys_ul_dnc_attn_offset[i]		= pdev->sys_ul_dnc_attn_offset[i];
		
// 		pinfo.sys_ul_alc_papr[i]			= pdev->sys_ul_alc_papr[i];
// //		pinfo.AmpoffReason[i]				= pdev->AmpoffReason[i];
// 		pinfo.__Xth[i]						= pdev->Xth[i];
// 		pinfo.IsoLimit[i]						= pdev->IsoLimit[i];
// 	}

// 	pinfo.temperatureAlarmMask				= pdev->temperatureAlarmMask;
// 	pinfo.ext1AlarmMask			= pdev->ext1AlarmMask;
// 	pinfo.ext2AlarmMask 		= pdev->ext2AlarmMask;
// 	pinfo.ext3AlarmMask 		= pdev->ext3AlarmMask;
// 	pinfo.ext4AlarmMask 		= pdev->ext4AlarmMask;
// 	pinfo.ext5AlarmMask 		= pdev->ext5AlarmMask;
// 	pinfo.powerOffAlarmMask		= pdev->powerOffAlarmMask;
// 	pinfo.psuAlarmMask 			= pdev->psuAlarmMask;
// 	pinfo.TempOffset 			= pdev->TempOffset;
// 	pinfo.ilcOnoff 				= pdev->ilcOnoff;
// //	pinfo.Xth 					= pdev->Xth;
// 	pinfo.ModemBandSelect 		= pdev->ModemBandSelect;
// 	// if(PwmFlag)
// 	// {
// 	// 	pinfo.PwmDac 				= pdev->PwmDac;
// 	// 	PwmFlag = 0;
// 	// }
// 	pinfo.InAlcOnoff 			= pdev->InAlcOnoff;

	
// 	/* Store To File System */
// 	fd = open(fname, O_WRONLY | O_SYNC | O_CREAT, 777);

// 	if (0 < fd)
// 	{
// 		write(fd, (char *)&pinfo, sizeof(struct repeater_info));
// 	}
// 	else
// 	{
// 		printf("[save] repeater open file fail\n");
// 	}
// 	close(fd);

	
// 	saveApnIDInfo(pdev);
}

/*
 * saveRepeaterInfoDef()
 * Filesystem
 */

void saveRepeaterInfoDef(void)
{
	int	i,j;

	struct repeater_struct	    	*pdev;
	pdev = getRptDev();

// 	pdev->alarmDuration			= 180;

// 	for (j = 0; j < 30; j++) {
// 	//	pdev->ApnId[j] 			= 0;
// 	}
// 	snprintf(pdev->ApnId_New, sizeof(pdev->ApnId_New), "%s","@reimonskc0");
// 	snprintf(pdev->ApnPassword, sizeof(pdev->ApnPassword), "%s","rbln");
// 	snprintf(pdev->ApnAddress, sizeof(pdev->ApnAddress), "%s","reimonskc0");

// 	pdev->ems1Ip[0] = 10;
// 	pdev->ems1Ip[1] = 244;
// 	pdev->ems1Ip[2] = 0;
// 	pdev->ems1Ip[3] = 132;

// 	pdev->ems2Ip[0] = 10;
// 	pdev->ems2Ip[1] = 244;
// 	pdev->ems2Ip[2] = 0;
// 	pdev->ems2Ip[3] = 164;

// 	pdev->HeartbeatTime[0]	= 0x00;
// 	pdev->HeartbeatTime[1]	= 0x05;


// 	pdev->dlSetGain[0] = 6000;
// 	pdev->dlSetGain[1] = 7000;
// 	pdev->dlSetGain[2] = 7000;
	
// 	pdev->ulSetGain[0] = 6000;
// 	pdev->ulSetGain[1] = 7000;
// 	pdev->ulSetGain[2] = 7000;

// 	pdev->dlOutputOverLevelTarget[0] = 1280;
// 	pdev->dlOutputOverLevelTarget[1] = 2400;
// 	pdev->dlOutputOverLevelTarget[2] = 2400;

// 	pdev->ulOutputOverLevelTarget[0] = 2640;
// 	pdev->ulOutputOverLevelTarget[1] = 2750;
// 	pdev->ulOutputOverLevelTarget[2] = 2750;
	
// 	pdev->ulGainoffset[0] = 0;
// 	pdev->ulGainoffset[1] = 0;
// 	pdev->ulGainoffset[2] = 0;


// 	pdev->dlInputLowLevel[0] = -7000;
// 	pdev->dlInputLowLevel[1] = -6900;
// 	pdev->dlInputLowLevel[2] = -6900;

// 	pdev->dlInputOverLevelSpec[0] = -1400;
// 	pdev->dlInputOverLevelSpec[1] = -1300;
// 	pdev->dlInputOverLevelSpec[2] = -1300;

// 	pdev->dlOutputOverLevelSpec[0] = 1500;
// 	pdev->dlOutputOverLevelSpec[1] = 2600;
// 	pdev->dlOutputOverLevelSpec[2] = 2600;

// 	pdev->LowIsolationLevel[0] = 5500;
// 	pdev->LowIsolationLevel[1] = 6500;
// 	pdev->LowIsolationLevel[2] = 6500;

// 	pdev->IsolationSDLevel[0] = 4500;
// 	pdev->IsolationSDLevel[1] = 5500;
// 	pdev->IsolationSDLevel[2] = 5500;

// 	pdev->ulInputOverLevelSpec[0] = -60;
// 	pdev->ulInputOverLevelSpec[1] = -950;
// 	pdev->ulInputOverLevelSpec[2] = -950;

// 	pdev->ulOutputOverLevelSpec[0] = 2940;
// 	pdev->ulOutputOverLevelSpec[1] = 3000;
// 	pdev->ulOutputOverLevelSpec[2] = 3000;

// 	pdev->tempHighLimit = 80;

// #if 0
// 	pdev->AmpOnoff[0] = _On;
// 	pdev->AmpOnoff[1] = _On;
// 	pdev->AmpOnoff[2] = _On;
// #endif
// 	pdev->AmpOnoff[0] = _Off;
// 	pdev->AmpOnoff[1] = _Off;
// 	pdev->AmpOnoff[2] = _Off;
// 	pdev->sys_dl_alc_offset[1]	= 400;
// 	pdev->sys_ul_alc_offset[1]	= 400;
// 	pdev->sys_dl_alc_offset[2]	= 400;
// 	pdev->sys_ul_alc_offset[2]	= 400;

// /////////////////20260109 correction
// 	pdev->dlAlcOnoff[0] = _On;
// 	pdev->dlAlcOnoff[1] = _On;
// 	pdev->dlAlcOnoff[2] = _On;

// 	pdev->ulAlcOnoff[0] = _On;
// 	pdev->ulAlcOnoff[1] = _On;
// 	pdev->ulAlcOnoff[2] = _On;

// 	pdev->LinkBalancedOnOff[0] = _On;
// 	pdev->LinkBalancedOnOff[1] = _On;
// 	pdev->LinkBalancedOnOff[2] = _On;
// 	pdev->Bandwdith[0] = 2;
// 	pdev->Bandwdith[1] = 3;
// 	pdev->Bandwdith[2] = 3;	

// 	pdev->ext1_alarm_type = 0;
// 	pdev->ext2_alarm_type = 0;
// 	pdev->ext3_alarm_type = 0;
// 	pdev->ext4_alarm_type = 0;
// 	pdev->ext5_alarm_type = 0;
// 	pdev->ModemBandSelect = 0;		///	0x0000 : 800M & 2.1G & 1.7G

// 	pdev->ilcOnoff = _On;

// 	for (i = 0; i < MAX_BAND; i++)
// 	{
// ////////Mask
// 		pdev->dlInputLowerAlarmMask[i]		= _On;
// 		pdev->dlInputOverSpecAlarmMask[i]	= _On;
// 		pdev->dlOutputOverTargetAlarmMask[i]= _On;
// 		pdev->dlOutputOverSpecAlarmMask[i]	= _On;
// 		pdev->dlGainAlarmMask[i]			= _On;
// 		pdev->ulInputOverSpecAlarmMask[i]	= _On;
// 		pdev->ulOutputOverTargetAlarmMask[i]= _On;
// 		pdev->ulOutputOverSpecAlarmMask[i]	= _On;
// 		pdev->ulGainAlarmMask[i]			= _On;
// 		pdev->lowIsolationAlarmMask[i]		= _On;
// 		pdev->isolationSDAlarmMask[i]		= _On;
// 		pdev->pllAlarmMask[i]				= _On;
// 	}
		
// 	pdev->temperatureAlarmMask	= _On;
// 	pdev->ext1AlarmMask 		= _On;
// 	pdev->ext2AlarmMask 		= _On;
// 	pdev->ext3AlarmMask 		= _On;
// 	pdev->ext4AlarmMask 		= _On;
// 	pdev->ext5AlarmMask 		= _On;
// 	pdev->powerOffAlarmMask 	= _On;
// 	pdev->psuAlarmMask			= _On;

// 	pdev->Bandwdith[0] = BAND_15M;
// 	pdev->Bandwdith[1] = BAND_20M;
// 	pdev->Bandwdith[2] = BAND_20M; 


// 	pdev->CenterFrequency[B18] = 867500;
// 	pdev->CenterFrequency[B3] = 1815000;
// 	pdev->CenterFrequency[B1] = 2120000;
	

// 	for (j = 0; j < 11; j++) 
// 	{
// 		pdev->OperatingTime[j] 	= 0;
// 	}

// 	pdev->TempOffset = -6;
// 	pdev->Xth[0] = -1500;
// 	pdev->Xth[1] = 500;


	
// #if 0	
// 	pdev->sys_dl_alc_papr[0]	= 1000;
// 	pdev->sys_ul_alc_papr[0]	= 750;


// 	pdev->sys_dl_alc_papr[1]	= 900;
// 	pdev->sys_ul_alc_papr[1]	= 1150;

// 	pdev->sys_dl_alc_papr[2]	= 850;
// 	pdev->sys_ul_alc_papr[2]	= 1200;

// #endif

	system("rm /firmware/logs/*");
}



void DefaultBackup(struct repeater_struct *pdev)
{
	int i,j;
	printf("DefaultBackup\n");

// 	pdev->alarmDuration 		= 180;

// 	for (j = 0; j < 30; j++) {
// 		pdev->ApnId[j]			= 0;
// 	}
// 	snprintf(pdev->ApnId, sizeof(pdev->ApnId), "%s","@reimonskc0");

// 	pdev->HeartbeatTime[0]	= 0x00;
// 	pdev->HeartbeatTime[1]	= 0x05;

// 	pdev->dlSetGain[0] = 6000;
// 	pdev->dlSetGain[1] = 7000;
// 	pdev->dlSetGain[2] = 7000;
// 	pdev->ulSetGain[0] = 6000;
// 	pdev->ulSetGain[1] = 7000;
// 	pdev->ulSetGain[2] = 7000;

// 	pdev->dlOutputOverLevelTarget[0] = 1280;
// 	pdev->dlOutputOverLevelTarget[1] = 2400;
// 	pdev->dlOutputOverLevelTarget[2] = 2400;

// 	pdev->ulOutputOverLevelTarget[0] = 2640;
// 	pdev->ulOutputOverLevelTarget[1] = 2750;
// 	pdev->ulOutputOverLevelTarget[2] = 2750;
	
// 	pdev->ulGainoffset[0] = 0;
// 	pdev->ulGainoffset[1] = 0;
// 	pdev->ulGainoffset[2] = 0;

// 	pdev->dlInputLowLevel[0] = -7000;
// 	pdev->dlInputLowLevel[1] = -6900;
// 	pdev->dlInputLowLevel[2] = -6900;

// 	pdev->dlInputOverLevelSpec[0] = -1400;
// 	pdev->dlInputOverLevelSpec[1] = -1300;
// 	pdev->dlInputOverLevelSpec[2] = -1300;

// 	pdev->dlOutputOverLevelSpec[0] = 1500;
// 	pdev->dlOutputOverLevelSpec[1] = 2600;
// 	pdev->dlOutputOverLevelSpec[2] = 2600;

// 	pdev->LowIsolationLevel[0] = 5500;
// 	pdev->LowIsolationLevel[1] = 6500;
// 	pdev->LowIsolationLevel[2] = 6500;

// 	pdev->IsolationSDLevel[0] = 4500;
// 	pdev->IsolationSDLevel[1] = 5500;
// 	pdev->IsolationSDLevel[2] = 5500;

// 	pdev->ulInputOverLevelSpec[0] = -60;
// 	pdev->ulInputOverLevelSpec[1] = -950;
// 	pdev->ulInputOverLevelSpec[2] = -950;

// 	pdev->ulOutputOverLevelSpec[0] = 2940;
// 	pdev->ulOutputOverLevelSpec[1] = 3000;
// 	pdev->ulOutputOverLevelSpec[2] = 3000;

// 	pdev->tempHighLimit = 80;
// 	pdev->TempOffset = -6;
// 	pdev->Xth[0] = -1500;
// 	pdev->Xth[1] = 500;

// 	pdev->dlAlcOnoff[0] = _Off;
// 	pdev->dlAlcOnoff[1] = _Off;
// 	pdev->dlAlcOnoff[2] = _Off;

// 	pdev->ulAlcOnoff[0] = _Off;
// 	pdev->ulAlcOnoff[1] = _Off;
// 	pdev->ulAlcOnoff[2] = _Off;

// 	pdev->LinkBalancedOnOff[0] = _Off;
// 	pdev->LinkBalancedOnOff[1] = _Off;
// 	pdev->LinkBalancedOnOff[2] = _Off;
// 	pdev->Bandwdith[0] = BAND_15M;
// 	pdev->Bandwdith[1] = BAND_20M;
// 	pdev->Bandwdith[2] = BAND_20M; 


// 	pdev->CenterFrequency[B18] = 867500;
// 	pdev->CenterFrequency[B3] = 1815000;
// 	pdev->CenterFrequency[B1] = 2120000;
	

// 	pdev->ext1_alarm_type = 0;
// 	pdev->ext2_alarm_type = 0;
// 	pdev->ext3_alarm_type = 0;
// 	pdev->ext4_alarm_type = 0;
// 	pdev->ext5_alarm_type = 0;
// 	pdev->ModemBandSelect = 0;		/// 0x0000 : 800M & 2.1G & 1.7G


// 	for (i = 0; i < MAX_BAND; i++)
// 	{
// ////////Mask
// 		pdev->dlInputLowerAlarmMask[i]		= _Off;
// 		pdev->dlInputOverSpecAlarmMask[i]	= _Off;
// 		pdev->dlOutputOverTargetAlarmMask[i]= _Off;
// 		pdev->dlOutputOverSpecAlarmMask[i]	= _Off;
// 		pdev->dlGainAlarmMask[i]			= _Off;
// 		pdev->ulInputOverSpecAlarmMask[i]	= _Off;
// 		pdev->ulOutputOverTargetAlarmMask[i]= _Off;
// 		pdev->ulOutputOverSpecAlarmMask[i]	= _Off;
// 		pdev->ulGainAlarmMask[i]			= _Off;
// 		pdev->lowIsolationAlarmMask[i]		= _Off;
// 		pdev->isolationSDAlarmMask[i]		= _Off;
// 		pdev->pllAlarmMask[i]				= _Off;
// 	}
		
// 	pdev->temperatureAlarmMask	= _Off;
// 	pdev->ext1AlarmMask 		= _Off;
// 	pdev->ext2AlarmMask 		= _Off;
// 	pdev->ext3AlarmMask 		= _Off;
// 	pdev->ext4AlarmMask 		= _Off;
// 	pdev->ext5AlarmMask 		= _Off;
// 	pdev->powerOffAlarmMask 	= _Off;
// 	pdev->psuAlarmMask			= _Off;

// 	pdev->dlDncGain[0] = 2220;
// 	pdev->dlDncGain[1] = 2100;
// 	pdev->dlDncGain[2] = 2100;

// 	pdev->sys_dl_dnc_gain_offset[0] = -1320;
// 	pdev->sys_dl_dnc_gain_offset[1] = -1320;
// 	pdev->sys_dl_dnc_gain_offset[2] = -1320;	
	
// 	pdev->ulDncGain[0] = 2100;
// 	pdev->ulDncGain[1] = 2450;
// 	pdev->ulDncGain[2] = 2450;
// 	pdev->sys_ul_dnc_gain_offset[0] = -1400;
// 	pdev->sys_ul_dnc_gain_offset[1] = -1680;
// 	pdev->sys_ul_dnc_gain_offset[2] = -1480;	

// 	pdev->dlUpcGain[0] = 3200;
// 	pdev->dlUpcGain[1] = 4400;
// 	pdev->dlUpcGain[2] = 4350;

// 	pdev->sys_dl_upc_gain_offset[0] = 760;
// 	pdev->sys_dl_upc_gain_offset[1] = 630;
// 	pdev->sys_dl_upc_gain_offset[2] = 600;	
	
// 	pdev->ulUpcGain[0] = 3600;
// 	pdev->ulUpcGain[1] = 3900;
// 	pdev->ulUpcGain[2] = 3950;

// 	pdev->sys_ul_upc_gain_offset[0] = 500;
// 	pdev->sys_ul_upc_gain_offset[1] = 110;
// 	pdev->sys_ul_upc_gain_offset[2] = 900;	


// 	pdev->sys_dl_alc_offset[0]	= 400;
// 	pdev->sys_ul_alc_offset[0]	= 400;


// 	pdev->sys_dl_alc_offset[1]	= 400;
// 	pdev->sys_ul_alc_offset[1]	= 400;


// 	pdev->sys_dl_alc_offset[2]	= 400;
// 	pdev->sys_ul_alc_offset[2]	= 400;

// ///////////////////////
// 	pdev->sys_dl_alc_papr[0]	= 1000;
// 	pdev->sys_ul_alc_papr[0]	= 750;
// 	pdev->sys_dl_alc_papr[1]	= 900;
// 	pdev->sys_ul_alc_papr[1]	= 1150;
// 	pdev->sys_dl_alc_papr[2]	= 850;
// 	pdev->sys_ul_alc_papr[2]	= 1200;



	saveRepeaterInfo(pdev);
}


/*
 * loadApnInfo()
 * Filesystem
 */
int loadApnIDInfo(struct repeater_struct *pdev)
{
	int i, fd;
	char fname[128];
	struct ApnID_info sinfo;

	memset((void *)fname, 0, sizeof(fname));
	sprintf(fname, "/firmware/data/%s", "ApnID");
	
	fd = open(fname, O_RDONLY);
	if (0 < fd)
	{
		read(fd, (char *)&sinfo, sizeof(struct ApnID_info));
		close(fd);
	}
	else
	{
		printf("[load] failed to open file ApnID\n");
		return -1;
	}

	printf("load %s file done..\n", "ApnID");

//	printf("\n");
	for (i = 0; i < 50; i++)
	{
		pdev->ApnId_New[i] = sinfo.ApnId_New[i];
//		printf("[%x]",pdev->ApnId_New[i]);
	}

	
	for (i = 0; i < 40; i++)
	{
		pdev->ApnAddress_New[i] = sinfo.ApnAddress_New[i];
	}
//	printf("\n");


	return (1);
}

/*
 * saveSnInfo()
 * Filesystem���� ���� repeater_sn ������ �����Ѵ�.
 */
void saveApnIDInfo(struct repeater_struct *pdev)
{
	char fname[128];
	struct ApnID_info sinfo;

	int i, fd;

	/* Store To File System */
	memset((void *)fname, 0, sizeof(fname));
	sprintf(fname, "/firmware/data/%s", "ApnID");

	for (i = 0; i < 50; i++)
	{
		sinfo.ApnId_New[i] = pdev->ApnId_New[i];
	}

	for (i = 0; i < 40; i++)
	{
		sinfo.ApnAddress_New[i] = pdev->ApnAddress_New[i];
	}	

	/* Store To File System */
	fd = open(fname, O_WRONLY | O_SYNC | O_CREAT, 777);

	if (0 < fd)
	{
		write(fd, (char *)&sinfo, sizeof(struct ApnID_info));
	}
	else
	{
		printf("[save] ApnId open file fail\n");
	}
	close(fd);
}

/*
 * saveRepeaterInfoDef()
 * Filesystem�� ������ �������� ���� ��� �߰�� ������ �⺻���� �����Ѵ� .
 */
void saveApnIDInfoDef(struct repeater_struct *pdev)
{
	int i;

	for (i = 0; i < 50; i++)
	{
		pdev->ApnId_New[i] = 0;
	}

	for (i = 0; i < 40; i++)
	{
		pdev->ApnAddress_New[i] = 0;
	}

	saveApnIDInfo(pdev);
}


/*
 * loadSnInfo()
 * Filesystem
 */
int loadSnInfo(struct repeater_struct *pdev)
{
	int i, fd;
	char fname[128];
	struct sn_info sinfo;

	memset((void *)fname, 0, sizeof(fname));
	sprintf(fname, "/firmware/data/%s", "serial_number");
	fd = open(fname, O_RDONLY);
	if (0 < fd)
	{
		read(fd, (char *)&sinfo, sizeof(struct sn_info));
		close(fd);
	}
	else
	{
		printf("[load] failed to open file serial_number\n");
		return -1;
	}

	printf("load %s file done..\n", "serial_number");

	for (i = 0; i < 20; i++)
	{
		pdev->serialNumber[i] = sinfo.serialNumber[i];
	}

	return (1);
}

/*
 * saveSnInfo()
 * Filesystem���� ���� repeater_sn ������ �����Ѵ�.
 */
void saveSnInfo(struct repeater_struct *pdev)
{
	char fname[128];
	struct sn_info sinfo;

	int i, fd;

	/* Store To File System */
	memset((void *)fname, 0, sizeof(fname));
	sprintf(fname, "/data/app/%s", "serial_number");

	for (i = 0; i < 20; i++)
	{
		sinfo.serialNumber[i] = pdev->serialNumber[i];
	}

	/* Store To File System */
	fd = open(fname, O_WRONLY | O_SYNC | O_CREAT, 777);

	if (0 < fd)
	{
		write(fd, (char *)&sinfo, sizeof(struct sn_info));
	}
	else
	{
		printf("[save] serial_number open file fail\n");
	}
	close(fd);
}

/*
 * saveRepeaterInfoDef()
 * Filesystem�� ������ �������� ���� ��� �߰�� ������ �⺻���� �����Ѵ� .
 */
void saveSnInfoDef(struct repeater_struct *pdev)
{
	pdev->serialNumber[0] = 0;

	saveSnInfo(pdev);
}

extern int	reset_flag;
extern void PLL_Control_Test(struct repeater_struct *pdev,int CurrBand,u32 CurrFreg);


void rpt_Ctrl(struct repeater_struct *pdev)
{
	static s8 CurrAmpOnoff[MAX_BAND] = {0xff,0xff,0xff};
	static s8 CurrBandwdith[MAX_BAND] = {0xff,0xff,0xff};
	static s32 CurrCenterFrequency[MAX_BAND]= {0,};
	static s8 CurrdlLnaOnoff[MAX_BAND] = {1,1,1};
	static s8 CurrulLnaOnoff[MAX_BAND] = {1,1,1};
	static s8 CurrAmpReset[MAX_BAND] = {0,0,0};
	static s8 BW_Flag[MAX_BAND] = {0xff,0xff,0xff};

//	printf("0 rpt_Ctrl[%d]\n\r",reset_flag);
	if(reset_flag) {
//		char *path_file = "/firmware/data/reboot.sh";
		char *path_file = "/data/app/reboot.sh";
	
		reset_flag = 0;
		if(!access(path_file, F_OK)) {
			printf("Repeater Reboot.....\n");
			execl("/data/app/reboot.sh","sh", NULL);
//			execl("/firmware/data/reboot.sh","sh", NULL);
		}
		else {
			printf("Not Exist Update Script File!\n");				   
		}	
		
//		printf("0 tp1\n\r");
	}
//	printf("0 tp2\n\r");

	if(pdev->AmpReset[B18] != CurrAmpReset[B18])
	{
		CurrAmpReset[B18] = pdev->AmpReset[B18];

		if(pdev->AmpReset[B18] == _On)
		{
			_resetHPA(B18, _On);
			printf("1 AmpReset B18 [%d][%d]\n\r",pdev->AmpReset[B18],CurrAmpReset[B18]);
		}
		pdev->AmpReset[B18] = _Off;
		CurrAmpReset[B18] = _Off;
	}



	if(pdev->AmpReset[B3] != CurrAmpReset[B3])
	{
		CurrAmpReset[B3] = pdev->AmpReset[B3];

		if(pdev->AmpReset[B3] == _On)
		{
			_resetHPA(B3, _On);
			printf("1 AmpReset B3 [%d]\n\r",pdev->AmpReset[B3],CurrAmpReset[B3]);
		}
		pdev->AmpReset[B3] = _Off;
		CurrAmpReset[B3] = _Off;
	}

	if(pdev->AmpReset[B1] != CurrAmpReset[B1])
	{
		CurrAmpReset[B1] = pdev->AmpReset[B1];

		if(pdev->AmpReset[B1] == _On)
		{
			_resetHPA(B1, _On);
			printf("1 AmpReset B1 [%d][%d]\n\r",pdev->AmpReset[B1],CurrAmpReset[B1]);
		}
		pdev->AmpReset[B1] = _Off;
		CurrAmpReset[B1] = _Off;
	}

	if(pdev->AmpOnoff[B18] != CurrAmpOnoff[B18])
	{
		CurrAmpOnoff[B18] = pdev->AmpOnoff[B18];
		printf("AmpOnoff B18[%d]:[%d][%d] \n",pdev->AmpOnoff[B18],pdev->dlAmpOnoff[B18],pdev->ulAmpOnoff[B18]);
		if(pdev->AmpOnoff[B18] == _Off)
		{
			pdev->dlAmpOnoff[B18] = _Off;
			pdev->ulAmpOnoff[B18] = _Off;
		}
		else
		{
			pdev->dlAmpOnoff[B18] = _On;
			pdev->ulAmpOnoff[B18] = _On;
		}	
		
		if( pdev->AmpOnoff[B18] == _On)
		{
			confHpaOn(B18, DL,1);
			confHpaOn(B18, UL,1);
		}
		else
		{

			confHpaOn(B18, DL,0);
			confHpaOn(B18, UL,0);
//			confdlDncRfAttn(B18, DL, 3000, 1);
//			confulDncRfAttn(B18, UL, 3000, 1);
		}		
	}



	if(pdev->AmpOnoff[B3] != CurrAmpOnoff[B3])
	{
		CurrAmpOnoff[B3] = pdev->AmpOnoff[B3];
		printf("AmpOnoff B3[%d]:[%d][%d] \n",pdev->AmpOnoff[B3],pdev->dlAmpOnoff[B3],pdev->ulAmpOnoff[B3]);
		
		if(pdev->AmpOnoff[B3] == _Off)
		{
			pdev->dlAmpOnoff[B3] = _Off;
			pdev->ulAmpOnoff[B3] = _Off;
		}
		else
		{
			pdev->dlAmpOnoff[B3] = _On;
			pdev->ulAmpOnoff[B3] = _On;
		}		
		
		if( pdev->AmpOnoff[B3] == _On)
		{
			confHpaOn(B3, DL,1);
			confHpaOn(B3, UL,1);
		}
		else
		{
			confHpaOn(B3, DL,0);
			confHpaOn(B3, UL,0);
//			confdlDncRfAttn(B3, DL, 3000, 1);
//			confulDncRfAttn(B3, UL, 3000, 1);	
		}		
	}

	if(pdev->AmpOnoff[B1] != CurrAmpOnoff[B1])
	{
		CurrAmpOnoff[B1] = pdev->AmpOnoff[B1];
		printf("AmpOnoff B1[%d]:[%d][%d] \n",pdev->AmpOnoff[B1],pdev->dlAmpOnoff[B1],pdev->ulAmpOnoff[B1]);
		
		if(pdev->AmpOnoff[B1] == _Off)
		{
			pdev->dlAmpOnoff[B1] = _Off;
			pdev->ulAmpOnoff[B1] = _Off;
		}
		else
		{
			pdev->dlAmpOnoff[B1] = _On;
			pdev->ulAmpOnoff[B1] = _On;
		}		
		
		if( pdev->AmpOnoff[B1] == _On)
		{
			confHpaOn(B1, DL,1);
			confHpaOn(B1, UL,1);
		}
		else
		{
			confHpaOn(B1, DL,0);
			confHpaOn(B1, UL,0);
//			confdlDncRfAttn(B1, DL, 3000, 1);
//			confulDncRfAttn(B1, UL, 3000, 1);			
		}		
	}
#if 1	
	if(pdev->Bandwdith[B18] != CurrBandwdith[B18])
	{
		CurrBandwdith[B18] = pdev->Bandwdith[B18];

		if(pdev->Bandwdith[B18] == BAND_20M)
			pdev->Bandwdith[B18] = BAND_15M;
		
		BW_Flag[B18] = 1;
		
		if(pdev->Bandwdith[B18] == BAND_5M)
		{
			pdev->EARFCN[B18] = 5925;
			pdev->CenterFrequency[B18] = 867500;
		}
		else if(pdev->Bandwdith[B18] == BAND_10M) 
		{
			pdev->EARFCN[B18] = 5900;
			pdev->CenterFrequency[B18] = 865000;
		}
		else if(pdev->Bandwdith[B18] == BAND_15M) 
		{
			pdev->EARFCN[B18] = 5925;
			pdev->CenterFrequency[B18] = 867500;
		}
		else if(pdev->Bandwdith[B18] == BAND_20M) 
		{
			pdev->EARFCN[B18] = 5925;
			pdev->CenterFrequency[B18] = 867500;
		}	
	}


	if(pdev->Bandwdith[B3] != CurrBandwdith[B3])
	{
		CurrBandwdith[B3] = pdev->Bandwdith[B3];
		BW_Flag[B3] = 1;
		
		if(pdev->Bandwdith[B3] == BAND_5M)
		{
			pdev->EARFCN[B3] = 1300;
			pdev->CenterFrequency[B3] = 1815000;			
		}
		else if(pdev->Bandwdith[B3] == BAND_10M) 
		{
			pdev->EARFCN[B3] = 1300;
			pdev->CenterFrequency[B3] = 1815000;			
		}
		else if(pdev->Bandwdith[B3] == BAND_15M) 
		{
			pdev->EARFCN[B3] = 1300;
			pdev->CenterFrequency[B3] = 1815000;			
		}
		else if(pdev->Bandwdith[B3] == BAND_20M) 
		{
			pdev->EARFCN[B3] = 1300;
			pdev->CenterFrequency[B3] = 1815000;
		}	
	}

	if(pdev->Bandwdith[B1] != CurrBandwdith[B1])
	{
		CurrBandwdith[B1] = pdev->Bandwdith[B1];
		BW_Flag[B1] = 1;
		if(pdev->Bandwdith[B1] == BAND_5M)
		{
			pdev->EARFCN[B1] = 25;
			pdev->CenterFrequency[B1] = 2112500;
		}
		else if(pdev->Bandwdith[B1] == BAND_10M) 
		{
			pdev->EARFCN[B1] = 150;
			pdev->CenterFrequency[B1] = 2125000;
		}
		else if(pdev->Bandwdith[B1] == BAND_15M) 
		{
			pdev->EARFCN[B1] = 125;
			pdev->CenterFrequency[B1] = 2122500;
		}
		else if(pdev->Bandwdith[B1] == BAND_20M) 
		{
			pdev->EARFCN[B1] = 100;
			pdev->CenterFrequency[B1] = 2120000;
		}
	}

	if(pdev->CenterFrequency[B18] != CurrCenterFrequency[B18])
	{
		CurrCenterFrequency[B18] = pdev->CenterFrequency[B18];
		BW_Flag[B18] = 1;
	}

	if(pdev->CenterFrequency[B3] != CurrCenterFrequency[B3])
	{
		CurrCenterFrequency[B3] = pdev->CenterFrequency[B3];
		BW_Flag[B3] = 1;
	}
	
	if(pdev->CenterFrequency[B1] != CurrCenterFrequency[B1])
	{
		CurrCenterFrequency[B1] = pdev->CenterFrequency[B1];
		BW_Flag[B1] = 1;
	}
	
///860 ~ 875
///2100 ~ 2130
///1805 ~ 1825
	if(BW_Flag[B18] == 1)
	{
		BW_Flag[B18] = 0;

//		if(pdev->Bandwdith[B18] != BAND_Off)
//		if( pdev->CenterFrequency[B18] >= 860000) 
		{
			struct lte_struct 	*ldev;
			ldev = getLteDev(B18,0);
			// ldev->fco = Freg_to_Fco(B18)/10;
//			setLteFirType(ldev, pdev->Bandwdith[B18]-1);
			setLteFaAlloc(ldev, pdev->Bandwdith[B18]);
			setLteFcoType(ldev, ldev->fco);

			printf("Bandwdith B18[%d][%d][%d]\n",pdev->Bandwdith[B18],pdev->CenterFrequency[B18],ldev->fco);
//			PLL_Control_Test(pdev,B18,pdev->CenterFrequency[B18]-(ldev->fco*10) );
//			init_pll();
		}
	}
	
	if(BW_Flag[B3] == 1)
	{
		BW_Flag[B3] = 0;

//		if( pdev->CenterFrequency[B3] >= 1805000) 
		{
			struct lte_struct	*ldev;
			ldev = getLteDev(B3,0);
			// ldev->fco = Freg_to_Fco(B3)/10;
//			setLteFirType(ldev, pdev->Bandwdith[B3]-1);
			setLteFaAlloc(ldev, pdev->Bandwdith[B3]);
			setLteFcoType(ldev, ldev->fco);
			printf("Bandwdith B3[%d][%d][%d]\n",pdev->Bandwdith[B3],pdev->CenterFrequency[B3],ldev->fco);
//			PLL_Control_Test(pdev,B3,pdev->CenterFrequency[B3]-(ldev->fco*10) );
//			init_pll();
		}
	}

	if(BW_Flag[B1] == 1)
	{
		BW_Flag[B1] = 0;

//		if( pdev->CenterFrequency[B1] >= 2110000) 
		{
			struct lte_struct	*ldev;
			ldev = getLteDev(B1,0);
			// ldev->fco = Freg_to_Fco(B1)/10;
//			setLteFirType(ldev, pdev->Bandwdith[B1]-1);
			setLteFaAlloc(ldev, pdev->Bandwdith[B1]);
			setLteFcoType(ldev, ldev->fco);
			printf("Bandwdith B1[%d][%d][%d]\n",pdev->Bandwdith[B1],pdev->CenterFrequency[B1],ldev->fco*10);
//			PLL_Control_Test(pdev,B1,pdev->CenterFrequency[B1]-(ldev->fco*10) );
//			init_pll();
		}
	}
#endif	

	if(pdev->dlLnaOnoff[B18] != CurrdlLnaOnoff[B18])
	{
		CurrdlLnaOnoff[B18] = pdev->dlLnaOnoff[B18];
		if( pdev->dlLnaOnoff[B18] == _On)	confLnaOn(B18, DL,1);
		else								confLnaOn(B18, DL,0);		
	}

	if(pdev->dlLnaOnoff[B3] != CurrdlLnaOnoff[B3])
	{
		CurrdlLnaOnoff[B3] = pdev->dlLnaOnoff[B3];
		if( pdev->dlLnaOnoff[B3] == _On)	confLnaOn(B3, DL,1);
		else								confLnaOn(B3, DL,0);		
	}
	if(pdev->dlLnaOnoff[B1] != CurrdlLnaOnoff[B1])
	{
		CurrdlLnaOnoff[B1] = pdev->dlLnaOnoff[B1];
		if( pdev->dlLnaOnoff[B1] == _On)	confLnaOn(B1, DL,1);
		else								confLnaOn(B1, DL,0);		
	}

	if(pdev->ulLnaOnoff[B18] != CurrulLnaOnoff[B18])
	{
		CurrulLnaOnoff[B18] = pdev->ulLnaOnoff[B18];
		if( pdev->ulLnaOnoff[B18] == _On)	confLnaOn(B18, UL,1);
		else								confLnaOn(B18, UL,0);		
	}

	if(pdev->ulLnaOnoff[B3] != CurrdlLnaOnoff[B3])
	{
		CurrulLnaOnoff[B3] = pdev->ulLnaOnoff[B3];
		if( pdev->ulLnaOnoff[B3] == _On)	confLnaOn(B3, UL,1);
		else								confLnaOn(B3, UL,0);		
	}
	if(pdev->ulLnaOnoff[B1] != CurrdlLnaOnoff[B1])
	{
		CurrulLnaOnoff[B1] = pdev->ulLnaOnoff[B1];
		if( pdev->ulLnaOnoff[B1] == _On)	confLnaOn(B1, UL,1);
		else								confLnaOn(B1, UL,0);		
	}

//	printf("1 rpt_Ctrl\n\r");
//sleep(1);

}

int getDetPwr(struct tbl_list *ptbl, unsigned short det)
{
	int min,max,unit,i;
	short pwr;
  	int offset = 0;
	short curr_start;

	curr_start = ptbl->header.start *50;

//	printf("0 : calc_table_value[%d][%d][%d]>[%d]\n",ptbl->header.size,curr_start,ptbl->header.end,det);
	for (i=0;i<ptbl->header.size;i++) {
//		printf("1 : calc_table_value[%d][%d][%d]\n\r",i,det,ptbl->_val[i]);
		if (det > ptbl->val[i]) {
			break;
		}
	}

	if (i == 0) {
		if(ptbl->val[i] == 0)  //table ���� 0�ΰ�� ���� ���� �� 
			pwr	= ptbl->header.end;
		else
			pwr = curr_start;  // detect���� ���̺��� ���� ū ������ ū ��� 
	}
	else if (i ==ptbl->header.size) {
		pwr = ptbl->header.end;
//		offset = (det /(ptbl->_val[i - 2] - ptbl->_val[i - 1]));
//		if(offset >= 5) offset = 5;
//		pwr = ptbl->header.end - (offset*100);
//	printf("0 : pwr[%d]\n\r",pwr);	

	}
	else {
		max	= ptbl->val[i];
		min	= ptbl->val[i-1];
		unit = min - max;
		
		pwr = (int)curr_start - (ptbl->header.step * i);
		pwr += (int)(det-max)*100/unit;
	}
//	printf("1 : pwr[%d]\n\r",pwr);	
	return pwr;
}

int getDLOutPwr_B18(void)
{
	struct repeater_struct 	*prpt;
	struct tbl_list *ptbl;
	prpt = getRptDev();

//	prpt->dlOutputVolt[B18] = 1300;

	ptbl = &dlPwrTbl_B18;
	return (getDetPwr(ptbl,(prpt->dlOutputVolt[B18] )));
}

int getULOutPwr_B18(void)
{
	struct repeater_struct 	*prpt;
	struct tbl_list *ptbl;
	prpt = getRptDev();

//	prpt->ulOutputVolt[B18] = 1300;

	ptbl = &ulPwrTbl_B18;
	return (getDetPwr(ptbl,(prpt->ulOutputVolt[B18])));
}

int getDLOutPwr_B3(void)
{
	struct repeater_struct 	*prpt;
	struct tbl_list *ptbl;
	prpt = getRptDev();

//	prpt->dlOutputVolt[B3] = 1300;

	ptbl = &dlPwrTbl_B3;
	return (getDetPwr(ptbl,(prpt->dlOutputVolt[B3] )));
}

int getULOutPwr_B3(void)
{
	struct repeater_struct 	*prpt;
	struct tbl_list *ptbl;
	prpt = getRptDev();

//	prpt->ulOutputVolt[B3] = 1300;

	ptbl = &ulPwrTbl_B3;
	return (getDetPwr(ptbl,(prpt->ulOutputVolt[B3])));
}

	
int getDLOutPwr_B1(void)
{
	struct repeater_struct 	*prpt;
	struct tbl_list *ptbl;
	prpt = getRptDev();

//	prpt->dlOutputVolt[B1] = 1300;
	ptbl = &dlPwrTbl_B1;
	return (getDetPwr(ptbl,(prpt->dlOutputVolt[B1] )));
}

int getULOutPwr_B1(void)
{
	struct repeater_struct 	*prpt;
	struct tbl_list *ptbl;
	prpt = getRptDev();

//	prpt->ulOutputVolt[B1] = 1300;

	ptbl = &ulPwrTbl_B1;
	return (getDetPwr(ptbl,(prpt->ulOutputVolt[B1])));
}


int RepeatAlive(void)
{
	struct lte_struct	*ldev;
	ldev = getLteDev(B1,0);

	return (getLteVersion(ldev) & 0x0fff);
}

#if 0
800M  / 2.1G / 1.7G 
0x0000 : 800M & 2.1G & 1.7G
0x0001 : 800M Only
0x0002 : 1.7G Only
0x0003 : 2.1G Only
0x0004 : 800M & 2.1G
0x0005 : 800M & 1.7G
0x0006 : 2.1G  & 1.7G 
#endif

int ModemBandCheck(int band)
{
	int Curr;
	int CurrBand;
	struct repeater_struct 	*prpt;
	prpt = getRptDev();
	if(prpt->ModemBandSelect== 0) 		CurrBand = 0x20005;
	else if(prpt->ModemBandSelect== 1) 	CurrBand = 0x20000;
	else if(prpt->ModemBandSelect== 2) 	CurrBand = 0x00001;
	else if(prpt->ModemBandSelect== 3) 	CurrBand = 0x00004;
	else if(prpt->ModemBandSelect== 4) 	CurrBand = 0x20004;
	else if(prpt->ModemBandSelect== 5) 	CurrBand = 0x20001;
	else if(prpt->ModemBandSelect== 6) 	CurrBand = 0x20005;

	if(CurrBand != band) return 0;

	return 1;
}




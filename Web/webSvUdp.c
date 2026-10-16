#include <stdio.h>
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>

#include <stdlib.h>
#include <string.h>
#include <sys/fcntl.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/time.h>
#include <sys/select.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/signal.h>
#include <sys/poll.h>
#include <sys/wait.h>
#include <pthread.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <dlfcn.h>
#include <semaphore.h>
#include <mqueue.h>   
#include <sys/epoll.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#include "lte.h"
#include "psa.h"
#include "tbl.h"
//#include "console.h"
#include "protocol_private.h"

#include "config.h"
#include "repeater.h"
#include "log.h"
#include "webSvUdp.h"

const char *dirlog_control= "/firmware/logs/WebControl.log";

int udpsock;
struct sockaddr_in server, cliaddr;
socklen_t	clnt_client_sz;

extern void reInitSNMP_Trap();
extern void updateAPN();
extern void init_snmp_ems_again();
extern void updateHeartbeatTime();
extern void setCGDCONT();
extern void setQCPDPP();

Quectel_S s_web = {0};

extern int PLMN_LOG_DEBGUG;
extern void setup_modem_band_config(int select_mode);
extern void monitor_band_scanning();

int RptInfoAck_Web(char *buf, unsigned cmd)
{
	unsigned short 	len = 0;
	unsigned short 	dlen;	
	unsigned short 	swap16;

	/* CMD */
	buf[len] = cmd;
	len++;
	/* lengh */
	len+=2;
	
	/* Repeater Id*/
	swap16 =swap2(40);	//ICS_TYPE_MOT_L_v2 : 40
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;  

	/* Band Type */
	buf[len++] = 2;	// 1: CDMA  2: PCS
	
	/* length */
	dlen = len-8;
	dlen = swap2(dlen);
	memcpy((void *)&buf[6], (void *)&dlen, 2);                     

	return len;
}

void PsaStatReq_Web(char *buf, short *band, short *Chan)
{
	unsigned int 	len = 0;
	unsigned int	ch=0,bd=0;
	
	/*	1Byte : CMD	*/
	len+=1;
	/* 	2Byte : Frame Len	*/
	len+=2;

	memcpy((void *)&bd, &buf[len], 1);	len+=1;  	/* PSA configuration information */
	*band = bd;
	
	memcpy((void *)&ch, &buf[len], 1);	len+=1;  	/*	PSA configuration information */
	*Chan = ch;
} 

int PsaStatAck_Web(char *buf, short band, short chan, char cmd)
{
	unsigned short 	len = 0;
	unsigned short 	dlen;	

	/* CMD */
	buf[len] = cmd;
	len++;
	/* lengh */
	len+=2;

	/* PSA Freq */
	buf[len++] = band;
	
	/* PSA ( configuration info + channel offset+ PAPR + Power + DATA) */
	len += getPsa((char *)&buf[len]);

	/* length */
	dlen = len-8;
	dlen = swap2(dlen);
	memcpy((void *)&buf[6], (void *)&dlen, 2);                     
	
	return len;
}

void MainStatReq_Web(char *buf, short *band)
{
	unsigned int 	len = 0;
	unsigned int	bd=0;
	
	/* CMD */
	len+=1;
	/* 	2Byte : Frame Len	*/
	len+=2;
	
	memcpy((void *)&bd, &buf[len], 1);	len+=1;  	/*	band select 0 : cdma 1 : pcs */
	*band = bd;
}

int DownloadStatAck_Web(char *buf, short band, unsigned cmd)
{
	unsigned short 	len = 0;
	/* CMD */
	buf[len] = cmd;
	len++;

	return len;	
}

int extract_filename(char *json, char *key, char *output)
{
    char *start = strstr(json, key);                                                                           
                                                                       
    if (start) {                                                       
        start += strlen(key);
        char value[100] = {0};                                         
        int i = 0;                                                     
                                                                          
        while (*start != '"' && *start != '\0' && i < sizeof(value) - 1) {
            value[i++] = *start++;                                        
        }                                                                 
        value[i] = '\0';
		strcpy(output, value);

        return 1;    
    } else {                                        
        return 0; 
    } 
}

/* DownloadCtrlReq()
 */
void DownloadCtrlReq_Web(char *buf, unsigned int leng)
{
	unsigned int 			len = 0;
	unsigned char			index;
	char name_fw[] = "\"firmware\"";
	char name_fpga[] = "\"fpga\"";
	char name_web[] = "\"webui\"";
	char location_file[] = "\"path\":\"/firmware/upload/";
	char name_file[128] = {0};
	char	tx_buf[32];
	int len_ack;
	memset(tx_buf,0,32);


	struct repeater_struct	    	*prpt;
	prpt = getRptDev();

	/*	1Byte : CMD 	*/
	len+=1;
	/*	2Byte : Length	*/
	len+=2;

	/*	1Byte : Index	*/
	index = buf[len];
	len++;
 
	if (strstr(&buf[len], name_fw) != NULL) {
        printf("Upgrade Firmware\n");
		if(extract_filename(&buf[len], location_file, name_file))
		{
			char path_fw[] = "/data/app/fw_update.sh";
			printf("Exit app\n");
			len_ack = DownloadStatAck_Web(tx_buf, 0, ACK_PASS);
			sendPacket(tx_buf, len_ack);

			execl("/bin/sh", "sh", path_fw, name_file, (char *)NULL);
		}
    }
	
	if (strstr(&buf[len], name_fpga) != NULL) {
        printf("Upgrade FPGA\n");
		if(extract_filename(&buf[len], location_file, name_file))
		{
			char path_fpga[] = "/data/app/fpga_update.sh";
			printf("Exit app\n");
			len_ack = DownloadStatAck_Web(tx_buf, 0, ACK_PASS);
			sendPacket(tx_buf, len_ack);

			execl("/bin/sh", "sh", path_fpga, name_file, (char *)NULL);
		}
    }

	if (strstr(&buf[len], name_web) != NULL) {
        printf("Upgrade WEB_UI\n");
		if(extract_filename(&buf[len], location_file, name_file))
		{
			char path_webui[] = "/data/app/webui_update.sh";
			printf("Exit app\n");

			len_ack = DownloadStatAck_Web(tx_buf, 0, ACK_PASS);
			sendPacket(tx_buf, len_ack);

			execl("/bin/sh", "sh", path_webui, name_file, (char *)NULL);
		}
    }

	switch (index)
	{
		case PLMN_Log:
			// if (buf[len] == 1)
			// {
			// 	PLMN_LOG_DEBGUG = 2;
			// 	prpt->Plmn_log = 1;
			// }
			// else
			// {
			// 	PLMN_LOG_DEBGUG = 0;
			// 	prpt->Plmn_log = 0;
			// }	
			break;
			
		default:
			break;
		
	}

	len_ack = DownloadStatAck_Web(tx_buf, 0, ACK_PASS);
	sendPacket(tx_buf, len_ack);
	
}

int AlarmStatAck_Web(char *buf, short band, unsigned cmd)
{
	unsigned short 	len = 0;
	/* CMD */
	buf[len] = cmd;
	len++;

	return len;
}

/* AlarmCtrlReq()
 */
void AlarmCtrlReq_Web(char *buf, unsigned int leng)
{
	unsigned int 			len = 0;
	unsigned char			swap8;
	unsigned char			index, save_flag = 0;
	char buff_log[128] = {0};

	struct repeater_struct	    	*prpt;
	prpt = getRptDev();

	/*	1Byte : CMD 	*/
	len+=1;
	/*	2Byte : Length	*/
	len+=2;

	/*	1Byte : Index	*/
	index = buf[len];
	len++;

	switch (index)
	{
		case A_DL_Input_Low_800:
			memcpy((void *)&swap8, (void *)&buf[len], 1);
			prpt->dlInputLowerAlarmMask[B700M] =  swap8;

			if (prpt->dlInputOverSpecAlarmMask[B700M])
				snprintf(buff_log, sizeof(buff_log), "%s","800M DL Input Low Alarm Mask ON");
			else
				snprintf(buff_log, sizeof(buff_log), "%s","800M DL Input LowAlarm Mask OFF");

			save_flag = 1;
			break;

		case A_DL_Input_Low_2000:
			memcpy((void *)&swap8, (void *)&buf[len], 1);
			prpt->dlInputLowerAlarmMask[B1900M] =  swap8;

			if (prpt->dlInputOverSpecAlarmMask[B1900M])
				snprintf(buff_log, sizeof(buff_log), "%s","2000M DL Input Low Alarm Mask ON");
			else
				snprintf(buff_log, sizeof(buff_log), "%s","2000M DL Input LowAlarm Mask OFF");

			save_flag = 1;
			break;

		case A_DL_Input_Low_1700:
			memcpy((void *)&swap8, (void *)&buf[len], 1);
			prpt->dlInputLowerAlarmMask[B800M] =  swap8;

			if (prpt->dlInputOverSpecAlarmMask[B800M])
				snprintf(buff_log, sizeof(buff_log), "%s","1700M DL Input Low Alarm Mask ON");
			else
				snprintf(buff_log, sizeof(buff_log), "%s","1700M DL Input LowAlarm Mask OFF");

			save_flag = 1;

			break;

		case A_DL_Input_Over_800:
			memcpy((void *)&swap8, (void *)&buf[len], 1);
			prpt->dlInputOverSpecAlarmMask[B700M] =  swap8;

			if (prpt->dlInputOverSpecAlarmMask[B700M])
				snprintf(buff_log, sizeof(buff_log), "%s","800M DL Input Over(Spec) Alarm Mask ON");
			else
				snprintf(buff_log, sizeof(buff_log), "%s","800M DL Input Over(Spec) Alarm Mask OFF");

			save_flag = 1;
			break;

		case A_DL_Input_Over_2000:
			memcpy((void *)&swap8, (void *)&buf[len], 1);
			prpt->dlInputOverSpecAlarmMask[B1900M] =  swap8;

			if (prpt->dlInputOverSpecAlarmMask[B1900M])
				snprintf(buff_log, sizeof(buff_log), "%s","2000M DL Input Over(Spec) Alarm Mask ON");
			else
				snprintf(buff_log, sizeof(buff_log), "%s","2000M DL Input Over(Spec) Alarm Mask OFF");

			save_flag = 1;
			break;

		case A_DL_Input_Over_1700:
			memcpy((void *)&swap8, (void *)&buf[len], 1);
			prpt->dlInputOverSpecAlarmMask[B800M] =  swap8;

			if (prpt->dlInputOverSpecAlarmMask[B800M])
				snprintf(buff_log, sizeof(buff_log), "%s","1700M DL Input Over(Spec) Alarm Mask ON");
			else
				snprintf(buff_log, sizeof(buff_log), "%s","1700M DL Input Over(Spec) Alarm Mask OFF");

			save_flag = 1;
			break;

		case A_DL_Output_Over_T_800:
			memcpy((void *)&swap8, (void *)&buf[len], 1);
			prpt->dlOutputOverTargetAlarmMask[B700M] =  swap8;

			if (prpt->dlOutputOverTargetAlarmMask[B700M])
				snprintf(buff_log, sizeof(buff_log), "%s","800M DL Output Over(Target) Alarm Mask ON");
			else
				snprintf(buff_log, sizeof(buff_log), "%s","800M DL Output Over(Target) Alarm Mask OFF");

			save_flag = 1;
			break;

		case A_DL_Output_Over_T_2000:
			memcpy((void *)&swap8, (void *)&buf[len], 1);
			prpt->dlOutputOverTargetAlarmMask[B1900M] =  swap8;

			if (prpt->dlOutputOverTargetAlarmMask[B1900M])
				snprintf(buff_log, sizeof(buff_log), "%s","2000M DL Output Over(Target) Alarm Mask ON");
			else
				snprintf(buff_log, sizeof(buff_log), "%s","2000M DL Output Over(Target) Alarm Mask OFF");

			save_flag = 1;
			break;

		case A_DL_Output_Over_T_1700:
			memcpy((void *)&swap8, (void *)&buf[len], 1);
			prpt->dlOutputOverTargetAlarmMask[B800M] =  swap8;

			if (prpt->dlOutputOverTargetAlarmMask[B800M])
				snprintf(buff_log, sizeof(buff_log), "%s","1700M DL Output Over(Target) Alarm Mask ON");
			else
				snprintf(buff_log, sizeof(buff_log), "%s","1700M DL Output Over(Target) Alarm Mask OFF");

			save_flag = 1;
			break;

		case A_DL_Output_Over_S_800:
			memcpy((void *)&swap8, (void *)&buf[len], 1);
			prpt->dlOutputOverSpecAlarmMask[B700M] =  swap8;
		
			if (prpt->dlOutputOverSpecAlarmMask[B700M])
				snprintf(buff_log, sizeof(buff_log), "%s","800M DL Output Over(Spec) Alarm Mask ON");
			else
				snprintf(buff_log, sizeof(buff_log), "%s","800M DL Output Over(Spec) Alarm Mask OFF");

			save_flag = 1;
			break;

		case A_DL_Output_Over_S_2000:
			memcpy((void *)&swap8, (void *)&buf[len], 1);
			prpt->dlOutputOverSpecAlarmMask[B1900M] =  swap8;
	
			if (prpt->dlOutputOverSpecAlarmMask[B1900M])
				snprintf(buff_log, sizeof(buff_log), "%s","2000M DL Output Over(Spec) Alarm Mask ON");
			else
				snprintf(buff_log, sizeof(buff_log), "%s","2000M DL Output Over(Spec) Alarm Mask OFF");

			save_flag = 1;
			break;

		case A_DL_Output_Over_S_1700:
			memcpy((void *)&swap8, (void *)&buf[len], 1);
			prpt->dlOutputOverSpecAlarmMask[B800M] =  swap8;

			if (prpt->dlOutputOverSpecAlarmMask[B800M])
				snprintf(buff_log, sizeof(buff_log), "%s","1700M DL Output Over(Spec) Alarm Mask ON");
			else
				snprintf(buff_log, sizeof(buff_log), "%s","1700M DL Output Over(Spec) Alarm Mask OFF");

			save_flag = 1;
			break;

		case A_DL_Gain_800:
			memcpy((void *)&swap8, (void *)&buf[len], 1);
			prpt->dlGainAlarmMask[B700M] =  swap8;

			if (prpt->dlGainAlarmMask[B700M])
				snprintf(buff_log, sizeof(buff_log), "%s","800M DL Gain Alarm Mask ON");
			else
				snprintf(buff_log, sizeof(buff_log), "%s","800M DL Gain Alarm Mask OFF");

			save_flag = 1;
			break;

		case A_DL_Gain_2000:
			memcpy((void *)&swap8, (void *)&buf[len], 1);
			prpt->dlGainAlarmMask[B1900M] =  swap8;
		
			if (prpt->dlGainAlarmMask[B1900M])
				snprintf(buff_log, sizeof(buff_log), "%s","2000M DL Gain Alarm Mask ON");
			else
				snprintf(buff_log, sizeof(buff_log), "%s","2000M DL Gain Alarm Mask OFF");

			save_flag = 1;
			break;

		case A_DL_Gain_1700: 
			memcpy((void *)&swap8, (void *)&buf[len], 1);
			prpt->dlGainAlarmMask[B800M] =  swap8;

			if (prpt->dlGainAlarmMask[B800M])
				snprintf(buff_log, sizeof(buff_log), "%s","1700M DL Gain Alarm Mask ON");
			else
				snprintf(buff_log, sizeof(buff_log), "%s","1700M DL Gain Alarm Mask OFF");

			save_flag = 1;
			break;

		case A_Low_Isolation_800:
			memcpy((void *)&swap8, (void *)&buf[len], 1);
			prpt->lowIsolationAlarmMask[B700M] =  swap8;
		
			if (prpt->lowIsolationAlarmMask[B700M])
				snprintf(buff_log, sizeof(buff_log), "%s","800M Low Isolation Alarm Mask ON");
			else
				snprintf(buff_log, sizeof(buff_log), "%s","800M Low Isolation Alarm Mask OFF");

			save_flag = 1;
			break;
			
		case A_Low_Isolation_2000:
			memcpy((void *)&swap8, (void *)&buf[len], 1);
			prpt->lowIsolationAlarmMask[B1900M] =  swap8;

			if (prpt->lowIsolationAlarmMask[B1900M])
				snprintf(buff_log, sizeof(buff_log), "%s","2000M Low Isolation Alarm Mask ON");
			else
				snprintf(buff_log, sizeof(buff_log), "%s","2000M Low Isolation Alarm Mask OFF");

			save_flag = 1;
			break;

		case A_Low_Isolation_1700:
			memcpy((void *)&swap8, (void *)&buf[len], 1);
			prpt->lowIsolationAlarmMask[B800M] =  swap8;

			if (prpt->lowIsolationAlarmMask[B800M])
				snprintf(buff_log, sizeof(buff_log), "%s","1700M Low Isolation Alarm Mask ON");
			else
				snprintf(buff_log, sizeof(buff_log), "%s","1700M Low Isolation Alarm Mask OFF");

			save_flag = 1;
			break;

		case A_Isolation_SD_800:
			memcpy((void *)&swap8, (void *)&buf[len], 1);
			prpt->isolationSDAlarmMask[B700M] =  swap8;

			if (prpt->isolationSDAlarmMask[B700M])
				snprintf(buff_log, sizeof(buff_log), "%s","800M Isolation SD Alarm Mask ON");
			else
				snprintf(buff_log, sizeof(buff_log), "%s","800M Isolation SD Alarm Mask OFF");

			save_flag = 1;
			break;

		case A_Isolation_SD_2000:
			memcpy((void *)&swap8, (void *)&buf[len], 1);
			prpt->isolationSDAlarmMask[B1900M] =  swap8;
	
			if (prpt->isolationSDAlarmMask[B1900M])
				snprintf(buff_log, sizeof(buff_log), "%s","2000M Isolation SD Alarm Mask ON");
			else
				snprintf(buff_log, sizeof(buff_log), "%s","2000M Isolation SD Alarm Mask OFF");

			save_flag = 1;
			break;

		case A_Isolation_SD_1700:
			memcpy((void *)&swap8, (void *)&buf[len], 1);
			prpt->isolationSDAlarmMask[B800M] =  swap8;

			if (prpt->isolationSDAlarmMask[B800M])
				snprintf(buff_log, sizeof(buff_log), "%s","1700M Isolation SD Alarm Mask ON");
			else
				snprintf(buff_log, sizeof(buff_log), "%s","1700M Isolation SD Alarm Mask OFF");

			save_flag = 1;
			break;

		case A_PLL_800:
			memcpy((void *)&swap8, (void *)&buf[len], 1);
			prpt->pllAlarmMask[B700M] =  swap8;

			if (prpt->pllAlarmMask[B700M])
				snprintf(buff_log, sizeof(buff_log), "%s","800M PLL Alarm Mask ON");
			else
				snprintf(buff_log, sizeof(buff_log), "%s","800M PLL Alarm Mask OFF");

			save_flag = 1;
			break;

		case A_PLL_2000:
			memcpy((void *)&swap8, (void *)&buf[len], 1);
			prpt->pllAlarmMask[B1900M] =  swap8;

			if (prpt->pllAlarmMask[B1900M])
				snprintf(buff_log, sizeof(buff_log), "%s","2000M PLL Alarm Mask ON");
			else
				snprintf(buff_log, sizeof(buff_log), "%s","2000M PLL Alarm Mask OFF");

			save_flag = 1;
			break;

		case A_PLL_1700:
			memcpy((void *)&swap8, (void *)&buf[len], 1);
			prpt->pllAlarmMask[B800M] =  swap8;

			if (prpt->pllAlarmMask[B800M])
				snprintf(buff_log, sizeof(buff_log), "%s","1700M PLL Alarm Mask ON");
			else
				snprintf(buff_log, sizeof(buff_log), "%s","1700M PLL Alarm Mask OFF");
				
			save_flag = 1;
			break;

		case A_UL_Input_Over_800:
			memcpy((void *)&swap8, (void *)&buf[len], 1);
			prpt->ulInputOverSpecAlarmMask[B700M] =  swap8;

			if (prpt->ulInputOverSpecAlarmMask[B700M])
				snprintf(buff_log, sizeof(buff_log), "%s","800M UL Input Over(Spec) Alarm Mask ON");
			else
				snprintf(buff_log, sizeof(buff_log), "%s","800M UL Input Over(Spec) Alarm Mask OFF");

			save_flag = 1;
			break;

		case A_UL_Input_Over_2000:
			memcpy((void *)&swap8, (void *)&buf[len], 1);
			prpt->ulInputOverSpecAlarmMask[B1900M] =  swap8;

			if (prpt->ulInputOverSpecAlarmMask[B1900M])
				snprintf(buff_log, sizeof(buff_log), "%s","2000M UL Input Over(Spec) Alarm Mask ON");
			else
				snprintf(buff_log, sizeof(buff_log), "%s","2000M UL Input Over(Spec) Alarm Mask OFF");

			save_flag = 1;
			break;

		case A_UL_Input_Over_1700:
			memcpy((void *)&swap8, (void *)&buf[len], 1);
			prpt->ulInputOverSpecAlarmMask[B800M] =  swap8;

			if (prpt->ulInputOverSpecAlarmMask[B800M])
				snprintf(buff_log, sizeof(buff_log), "%s","1700M UL Input Over(Spec) Alarm Mask ON");
			else
				snprintf(buff_log, sizeof(buff_log), "%s","1700M UL Input Over(Spec) Alarm Mask OFF");

			save_flag = 1;
			break;

		case A_UL_Output_Over_T_800:
			memcpy((void *)&swap8, (void *)&buf[len], 1);
			prpt->ulOutputOverTargetAlarmMask[B700M] =  swap8;

			if (prpt->ulOutputOverTargetAlarmMask[B700M])
				snprintf(buff_log, sizeof(buff_log), "%s","800M UL Output Over(Target) Alarm Mask ON");
			else
				snprintf(buff_log, sizeof(buff_log), "%s","800M UL Output Over(Target) Alarm Mask OFF");

			save_flag = 1;
			break;

		case A_UL_Output_Over_T_2000:
			memcpy((void *)&swap8, (void *)&buf[len], 1);
			prpt->ulOutputOverTargetAlarmMask[B1900M] =  swap8;
	
			if (prpt->ulOutputOverTargetAlarmMask[B1900M])
				snprintf(buff_log, sizeof(buff_log), "%s","2000M MUL Output Over(Target) Alarm Mask ON");
			else
				snprintf(buff_log, sizeof(buff_log), "%s","2000M UL Output Over(Target) Alarm Mask OFF");

			save_flag = 1;
			break;

		case A_UL_Output_Over_T_1700:
			memcpy((void *)&swap8, (void *)&buf[len], 1);
			prpt->ulOutputOverTargetAlarmMask[B800M] =  swap8;

			if (prpt->ulOutputOverTargetAlarmMask[B800M])
				snprintf(buff_log, sizeof(buff_log), "%s","1700M UL Output Over(Target) Alarm Mask ON");
			else
				snprintf(buff_log, sizeof(buff_log), "%s","1700M UL Output Over(Target) Alarm Mask OFF");

			save_flag = 1;
			break;

		case A_UL_Output_Over_S_800:
			memcpy((void *)&swap8, (void *)&buf[len], 1);
			prpt->ulOutputOverSpecAlarmMask[B700M] =  swap8;

			if (prpt->ulOutputOverSpecAlarmMask[B700M])
				snprintf(buff_log, sizeof(buff_log), "%s","800M UL Output Over(Spec) Alarm Mask ON");
			else
				snprintf(buff_log, sizeof(buff_log), "%s","800M UL Output Over(Spec) Alarm Mask OFF");

			save_flag = 1;
			break;

		case A_UL_Output_Over_S_2000:
			memcpy((void *)&swap8, (void *)&buf[len], 1);
			prpt->ulOutputOverSpecAlarmMask[B1900M] =  swap8;

			if (prpt->ulOutputOverSpecAlarmMask[B1900M])
				snprintf(buff_log, sizeof(buff_log), "%s","2000M UL Output Over(Spec) Alarm Mask ON");
			else
				snprintf(buff_log, sizeof(buff_log), "%s","2000M UL Output Over(Spec) Alarm Mask OFF");

			save_flag = 1;
			break;

		case A_UL_Output_Over_S_1700:
			memcpy((void *)&swap8, (void *)&buf[len], 1);
			prpt->ulOutputOverSpecAlarmMask[B800M] =  swap8;
		
			if (prpt->ulOutputOverSpecAlarmMask[B800M])
				snprintf(buff_log, sizeof(buff_log), "%s","1700M UL Output Over(Spec) Alarm Mask ON");
			else
				snprintf(buff_log, sizeof(buff_log), "%s","1700M UL Output Over(Spec) Alarm Mask OFF");

			save_flag = 1;
			break;

		case A_UL_Gain_800:
			memcpy((void *)&swap8, (void *)&buf[len], 1);
			prpt->ulGainAlarmMask[B700M] =  swap8;
		
			if (prpt->ulGainAlarmMask[B700M])
				snprintf(buff_log, sizeof(buff_log), "%s","800M UL Gain Alarm Mask ON");
			else
				snprintf(buff_log, sizeof(buff_log), "%s","800M UL Gain Alarm Mask OFF");

			save_flag = 1;
			break;

		case A_UL_Gain_2000:
			memcpy((void *)&swap8, (void *)&buf[len], 1);
			prpt->ulGainAlarmMask[B1900M] =  swap8;

			if (prpt->ulGainAlarmMask[B1900M])
				snprintf(buff_log, sizeof(buff_log), "%s","2000M UL Gain Alarm Mask ON");
			else
				snprintf(buff_log, sizeof(buff_log), "%s","2000M UL Gain Alarm Mask OFF");

			save_flag = 1;
			break;

		case A_UL_Gain_1700:
			memcpy((void *)&swap8, (void *)&buf[len], 1);
			prpt->ulGainAlarmMask[B800M] =  swap8;

			if (prpt->ulGainAlarmMask[B800M])
				snprintf(buff_log, sizeof(buff_log), "%s","1700M UL Gain Alarm Mask ON");
			else
				snprintf(buff_log, sizeof(buff_log), "%s","1700M UL Gain Alarm Mask OFF");
			
			save_flag = 1;
			break;

		case A_TemperatureAlarm:
			memcpy((void *)&swap8, (void *)&buf[len], 1);
			prpt->temperatureAlarmMask =  swap8;
		
			if (prpt->temperatureAlarmMask)
				snprintf(buff_log, sizeof(buff_log), "%s","Temperature Alarm ON");
			else
				snprintf(buff_log, sizeof(buff_log), "%s","Temperature Alarm OFF");

			save_flag = 1;
			break;

		case A_Power_Off_Alarm:
			memcpy((void *)&swap8, (void *)&buf[len], 1);
			prpt->powerOffAlarmMask =  swap8;
		
			if (prpt->powerOffAlarmMask)
				snprintf(buff_log, sizeof(buff_log), "%s","Power Off Alarm ON");
			else
				snprintf(buff_log, sizeof(buff_log), "%s","Power Off Alarm OFF");

			save_flag = 1;
			break;

		case A_PSU_Alarm:
			memcpy((void *)&swap8, (void *)&buf[len], 1);
			prpt->psuAlarmMask =  swap8;

			if (prpt->psuAlarmMask)
				snprintf(buff_log, sizeof(buff_log), "%s","PSU Alarm ON");
			else
				snprintf(buff_log, sizeof(buff_log), "%s","PSU Alarm OFF");

			save_flag = 1;
			break;

		case A_External_Alarm1:
			memcpy((void *)&swap8, (void *)&buf[len], 1);
			prpt->ext1AlarmMask =  swap8;

			if (prpt->ext1AlarmMask)
				snprintf(buff_log, sizeof(buff_log), "%s","External Alarm1 ON");
			else
				snprintf(buff_log, sizeof(buff_log), "%s","External Alarm1 OFF");

			save_flag = 1;
			break;

		case A_External_Alarm2:
			memcpy((void *)&swap8, (void *)&buf[len], 1);
			prpt->ext2AlarmMask =  swap8;

			if (prpt->ext2AlarmMask)
				snprintf(buff_log, sizeof(buff_log), "%s","External Alarm2 ON");
			else
				snprintf(buff_log, sizeof(buff_log), "%s","External Alarm2 OFF");

			save_flag = 1;
			break;

		case A_External_Alarm3:
			memcpy((void *)&swap8, (void *)&buf[len], 1);
			prpt->ext3AlarmMask =  swap8;

			if (prpt->ext4AlarmMask)
				snprintf(buff_log, sizeof(buff_log), "%s","External Alarm3 ON");
			else
				snprintf(buff_log, sizeof(buff_log), "%s","External Alarm3 OFF");

			save_flag = 1;
			break;

		case A_External_Alarm4:
			memcpy((void *)&swap8, (void *)&buf[len], 1);
			prpt->ext4AlarmMask =  swap8;

			if (prpt->ext4AlarmMask)
				snprintf(buff_log, sizeof(buff_log), "%s","External Alarm4 ON");
			else
				snprintf(buff_log, sizeof(buff_log), "%s","External Alarm4 OFF");

			save_flag = 1;
			break;

		case A_External_Alarm5:
			memcpy((void *)&swap8, (void *)&buf[len], 1);
			prpt->ext5AlarmMask =  swap8;

			if (prpt->ext5AlarmMask)
				snprintf(buff_log, sizeof(buff_log), "%s","External Alarm5 ON");
			else
				snprintf(buff_log, sizeof(buff_log), "%s","External Alarm5 OFF");

			save_flag = 1;
			break;

		case A_Test_Alarm:
			memcpy((void *)&swap8, (void *)&buf[len], 1);
			//makeprpt->ShipDefaultSetting =  swap8;
			prpt->testAlarm = swap8;
			if (prpt->testAlarm)
				snprintf(buff_log, sizeof(buff_log), "%s","Test Alarm ON");
			else
				snprintf(buff_log, sizeof(buff_log), "%s","Test Alarm OFF");

//			if(prpt->testAlarm == 1) 	PLMN_LOG_DEBGUG = 2;
//			else 						PLMN_LOG_DEBGUG = 0;

//			save_flag = 1;
			
			break;

		default:
		break;
	}

	rpt_Ctrl(prpt);

	if(save_flag)
		saveRepeaterInfo(prpt);

	FILE *fp = fopen(dirlog_control, "a");
    if (fp == NULL) {
        perror("Not open file log");
        return;
    }
	fprintf(fp, "[%s] %s\n", prpt->RealTime, buff_log);
    fclose(fp);

}

int SysStatAck_Web(char *buf, short band, unsigned cmd)
{
	unsigned short 	len = 0;
	/* CMD */
	buf[len] = cmd;
	len++;

	return len;
}

/* SysCtrlReq()
 */
void SysCtrlReq_Web(char *buf, unsigned int leng)
{
	unsigned int 			len = 0, temp;
	float f_starget;
	s16 			dlSetGain[3];
	s16 			ulSetGain[3];
	unsigned short			swap16;
	unsigned char			swap8;
	short curr_att;
	unsigned char			index, save_flag = 0;
	char buff_log[128] = {0};
	MNO_TYPE mnoId = MNO0;  // TBD: set correct mnoID
	uint8_t sb = SB0;       // TBD: set correct sb

	struct repeater_struct	    	*prpt;
	prpt = getRptDev();

	/*	1Byte : CMD 	*/
	len+=1;
	/*	2Byte : Length	*/
	len+=2;

	/*	1Byte : Index	*/
	index = buf[len];
	len++;

	switch (index)
	{
	case DL_Input_Low_800:
		f_starget = atof(&buf[len]);
		prpt->dlInputLowLevel[B700M][sb][mnoId] =  (f_starget * 100);
		snprintf(buff_log, sizeof(buff_log), "%s%d%s","800M DL Input Low ", prpt->dlInputLowLevel[B700M], " (dBm)");

		save_flag = 1;		
		break;
	
	case DL_Input_Low_2000:
		f_starget = atof(&buf[len]);
		prpt->dlInputLowLevel[B1900M][sb][mnoId] =  (f_starget * 100);
		snprintf(buff_log, sizeof(buff_log), "%s%d%s","2000M DL Input Low ", prpt->dlInputLowLevel[B1900M], " (dBm)");

		save_flag = 1;		
		break;

	case DL_Input_Low_1700:
		f_starget = atof(&buf[len]);
		prpt->dlInputLowLevel[B800M][sb][mnoId] =  (f_starget * 100);
		snprintf(buff_log, sizeof(buff_log), "%s%d%s","1700M DL Input Low ", prpt->dlInputLowLevel[B700M], " (dBm)");

		save_flag = 1;
		break;

	case DL_Input_Over_800:
		f_starget = atof(&buf[len]);
		prpt->dlInputOverLevelSpec[B700M][sb][mnoId] =  (f_starget * 100);
		snprintf(buff_log, sizeof(buff_log), "%s%d%s","800M DL Input Over ", prpt->dlInputOverLevelSpec[B700M], " (dBm)");

		save_flag = 1;

		break;

	case DL_Input_Over_2000:
		f_starget = atof(&buf[len]);
		prpt->dlInputOverLevelSpec[B1900M][sb][mnoId] =  (f_starget * 100);
		snprintf(buff_log, sizeof(buff_log), "%s%d%s","2000M DL Input Over ", prpt->dlInputOverLevelSpec[B1900M], " (dBm)");

		save_flag = 1;
		break;

	case DL_Input_Over_1700:
		f_starget = atof(&buf[len]);
		prpt->dlInputOverLevelSpec[B800M][sb][mnoId] =  (f_starget * 100);
		snprintf(buff_log, sizeof(buff_log), "%s%d%s","1700M DL Input Over ", prpt->dlInputOverLevelSpec[B800M], " (dBm)");


		save_flag = 1;
		break;

	case DL_Output_Over_800:
		f_starget = atof(&buf[len]);
		prpt->dlOutputOverLevelSpec[B700M][sb][mnoId] =  (f_starget * 100);
		snprintf(buff_log, sizeof(buff_log), "%s%d%s","800M DL Output Over ", prpt->dlOutputOverLevelSpec[B700M], " (dBm)");

		save_flag = 1;
		break;

    case DL_Output_Over_2000:
		f_starget = atof(&buf[len]);
		prpt->dlOutputOverLevelSpec[B1900M][sb][mnoId] =  (f_starget * 100);
		snprintf(buff_log, sizeof(buff_log), "%s%d%s","2000M DL Output Over ", prpt->dlOutputOverLevelSpec[B1900M], " (dBm)");

		save_flag = 1;
		break;

    case DL_Output_Over_1700:
		f_starget = atof(&buf[len]);
		prpt->dlOutputOverLevelSpec[B800M][sb][mnoId] =  (f_starget * 100);
		snprintf(buff_log, sizeof(buff_log), "%s%d%s","1700M DL Output Over ", prpt->dlOutputOverLevelSpec[B800M], " (dBm)");

		save_flag = 1;
		break;

    case DL_ALC_800:
		memcpy((void *)&swap8, (void *)&buf[len], 1);
		prpt->dlAlcOnoff[B700M][sb][mnoId] =  swap8;

		if (prpt->dlAlcOnoff[B700M][sb][mnoId])
			snprintf(buff_log, sizeof(buff_log), "%s","800M DL ALC ON");
		else
			snprintf(buff_log, sizeof(buff_log), "%s","800M DL ALC OFF");

		save_flag = 1;
		break;

    case DL_ALC_2000:
		memcpy((void *)&swap8, (void *)&buf[len], 1);
		prpt->dlAlcOnoff[B1900M][sb][mnoId] =  swap8;

		if (prpt->dlAlcOnoff[B1900M][sb][mnoId])
			snprintf(buff_log, sizeof(buff_log), "%s","2000M DL ALC ON");
		else
			snprintf(buff_log, sizeof(buff_log), "%s","2000M DL ALC OFF");

		save_flag = 1;
		break;

    case DL_ALC_1700:
		memcpy((void *)&swap8, (void *)&buf[len], 1);
		prpt->dlAlcOnoff[B800M][sb][mnoId] =  swap8;

		if (prpt->dlAlcOnoff[B800M][sb][mnoId])
			snprintf(buff_log, sizeof(buff_log), "%s","1700M DL ALC ON");
		else
			snprintf(buff_log, sizeof(buff_log), "%s","1700M DL ALC OFF");

		save_flag = 1;
		break;

    case Low_Isolation_800:
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->LowIsolationLevel[B700M] =  (swap16 * 100);
		snprintf(buff_log, sizeof(buff_log), "%s%d%s","800M Low Isolation ", prpt->LowIsolationLevel[B700M], " (dB)");

		save_flag = 1;
		break;

    case Low_Isolation_2000:
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->LowIsolationLevel[B1900M] =  (swap16 * 100);
		snprintf(buff_log, sizeof(buff_log), "%s%d%s","2000M Low Isolation ", prpt->LowIsolationLevel[B1900M], " (dB)");

		save_flag = 1;
		break;

    case Low_Isolation_1700:
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->LowIsolationLevel[B800M] =  (swap16 * 100);
		snprintf(buff_log, sizeof(buff_log), "%s%d%s","1700M Low Isolation ", prpt->LowIsolationLevel[B800M], " (dB)");

		save_flag = 1;
		break;

    case Isolation_SD_800:
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->IsolationSDLevel[B700M] =  (swap16 * 100);
		snprintf(buff_log, sizeof(buff_log), "%s%d%s","800M Isolation SD ", prpt->IsolationSDLevel[B700M], " (dB)");

		save_flag = 1;
		break;

    case Isolation_SD_2000:
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->IsolationSDLevel[B1900M] =  (swap16 * 100);
		snprintf(buff_log, sizeof(buff_log), "%s%d%s","2000M Isolation SD ", prpt->IsolationSDLevel[B1900M], " (dB)");

		save_flag = 1;
		break;

    case Isolation_SD_1700:
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->IsolationSDLevel[B800M] =  (swap16 * 100);
		snprintf(buff_log, sizeof(buff_log), "%s%d%s","1700M Isolation SD ", prpt->IsolationSDLevel[B800M], " (dB)");

		save_flag = 1;
		break;

    case Link_Balanced_800:
		memcpy((void *)&swap8, (void *)&buf[len], 1);
		prpt->LinkBalancedOnOff[B700M] =  swap8;

		if (prpt->LinkBalancedOnOff[B700M])
			snprintf(buff_log, sizeof(buff_log), "%s","800M Link Balanced ON");
		else
			snprintf(buff_log, sizeof(buff_log), "%s","800M Link Balanced OFF");

		save_flag = 1;
		break;

    case Link_Balanced_2000:
		memcpy((void *)&swap8, (void *)&buf[len], 1);
		prpt->LinkBalancedOnOff[B1900M] =  swap8;

		if (prpt->LinkBalancedOnOff[B1900M])
			snprintf(buff_log, sizeof(buff_log), "%s","2000M Link Balanced ON");
		else
			snprintf(buff_log, sizeof(buff_log), "%s","2000M Link Balanced OFF");

		save_flag = 1;
		break;

    case Link_Balanced_1700:
		memcpy((void *)&swap8, (void *)&buf[len], 1);
		prpt->LinkBalancedOnOff[B800M] =  swap8;

		if (prpt->LinkBalancedOnOff[B800M])
			snprintf(buff_log, sizeof(buff_log), "%s","1700M Link Balanced ON");
		else
			snprintf(buff_log, sizeof(buff_log), "%s","1700M Link Balanced OFF");

		save_flag = 1;
		break;

    case UL_Input_Over_800:
		f_starget = atof(&buf[len]);
		prpt->ulInputOverLevelSpec[B700M] =  (f_starget * 100);
		snprintf(buff_log, sizeof(buff_log), "%s%d%s","800M UL Input Ovev ", prpt->ulInputOverLevelSpec[B700M], " (dBm)");


		save_flag = 1;
		break;

    case UL_Input_Over_2000:
		f_starget = atof(&buf[len]);
		prpt->ulInputOverLevelSpec[B1900M] =  (f_starget * 100);
		snprintf(buff_log, sizeof(buff_log), "%s%d%s","2000M UL Input Ovev ", prpt->ulInputOverLevelSpec[B1900M], " (dBm)");

		save_flag = 1;
		break;

    case UL_Input_Over_1700:
		f_starget = atof(&buf[len]);
		prpt->ulInputOverLevelSpec[B800M] =  (f_starget * 100);
		snprintf(buff_log, sizeof(buff_log), "%s%d%s","1700M UL Input Ovev ", prpt->ulInputOverLevelSpec[B800M], " (dBm)");

		save_flag = 1;
		break;
		
    case UL_ALC_800:
		memcpy((void *)&swap8, (void *)&buf[len], 1);
		prpt->ulAlcOnoff[B700M] =  swap8;

		if (prpt->ulAlcOnoff[B700M])
			snprintf(buff_log, sizeof(buff_log), "%s","800M UL ALC ON");
		else
			snprintf(buff_log, sizeof(buff_log), "%s","800M UL ALC OFF");

		save_flag = 1;
		break;

    case UL_ALC_2000:
		memcpy((void *)&swap8, (void *)&buf[len], 1);
		prpt->ulAlcOnoff[B1900M] =  swap8;

		if (prpt->ulAlcOnoff[B1900M])
			snprintf(buff_log, sizeof(buff_log), "%s","2000M UL ALC ON");
		else
			snprintf(buff_log, sizeof(buff_log), "%s","2000M UL ALC OFF");

		save_flag = 1;
		break;

    case UL_ALC_1700:
		memcpy((void *)&swap8, (void *)&buf[len], 1);
		prpt->ulAlcOnoff[B800M] =  swap8;

		if (prpt->ulAlcOnoff[B800M])
			snprintf(buff_log, sizeof(buff_log), "%s","1700M UL ALC ON");
		else
			snprintf(buff_log, sizeof(buff_log), "%s","1700M UL ALC OFF");

		save_flag = 1;
		break;

    case UL_Output_Over_800:
		f_starget = atof(&buf[len]);
		prpt->ulOutputOverLevelSpec[B700M][sb][mnoId] =  (f_starget * 100);
		snprintf(buff_log, sizeof(buff_log), "%s%d%s","800M UL Output Over ", prpt->ulOutputOverLevelSpec[B700M], " (dBm)");

		save_flag = 1;
		break;

    case UL_Output_Over_2000:
		f_starget = atof(&buf[len]);
		prpt->ulOutputOverLevelSpec[B1900M][sb][mnoId] =  (f_starget * 100);
		snprintf(buff_log, sizeof(buff_log), "%s%d%s","2000M UL Output Over ", prpt->ulOutputOverLevelSpec[B1900M], " (dBm)");

		save_flag = 1;
		break;

    case UL_Output_Over_1700:
		f_starget = atof(&buf[len]);
		prpt->ulOutputOverLevelSpec[B800M][sb][mnoId] =  (f_starget * 100);
		snprintf(buff_log, sizeof(buff_log), "%s%d%s","1700M UL Output Over ", prpt->ulOutputOverLevelSpec[B800M], " (dBm)");

		save_flag = 1;
		break;

    case Auto_Filter_800:
		memcpy((void *)&swap8, (void *)&buf[len], 1);
		prpt->AutoFilterOnOff[B700M] =  swap8;

		if (prpt->AutoFilterOnOff[B700M])
			snprintf(buff_log, sizeof(buff_log), "%s","800M Auto Filter Auto");
		else
			snprintf(buff_log, sizeof(buff_log), "%s","800M Auto Filter Manual");

		save_flag = 1;
		break;

    case Auto_Filter_2000:
		memcpy((void *)&swap8, (void *)&buf[len], 1);
		prpt->AutoFilterOnOff[B1900M] =  swap8;
		
		if (prpt->AutoFilterOnOff[B1900M])
			snprintf(buff_log, sizeof(buff_log), "%s","2000M Auto Filter Auto");
		else
			snprintf(buff_log, sizeof(buff_log), "%s","2000M Auto Filter Manual");

		save_flag = 1;
		break;

    case Auto_Filter_1700:
		memcpy((void *)&swap8, (void *)&buf[len], 1);
		prpt->AutoFilterOnOff[B800M] =  swap8;

		if (prpt->AutoFilterOnOff[B800M])
			snprintf(buff_log, sizeof(buff_log), "%s","1700M Auto Filter Auto");
		else
			snprintf(buff_log, sizeof(buff_log), "%s","1700M Auto Filter Manual");

		save_flag = 1;
		break;

    case Filter_BW_800:
		memcpy((void *)&swap8, (void *)&buf[len], 1);
		prpt->Bandwidth[B700M][sb][mnoId] =  swap8;

		switch (prpt->Bandwidth[B700M][sb][mnoId])
		{
		case 0:
			snprintf(buff_log, sizeof(buff_log), "%s","800M Filter BW OFF");
			break;

		case 2:
			snprintf(buff_log, sizeof(buff_log), "%s","800M Filter BW 10M");
			break;

		case 3:
			snprintf(buff_log, sizeof(buff_log), "%s","800M Filter BW 15M");
			break;
		default:
			break;
		}
		save_flag = 1;

		break;

    case Filter_BW_2000:
		memcpy((void *)&swap8, (void *)&buf[len], 1);
		prpt->Bandwidth[B1900M][sb][mnoId] =  swap8;

		switch (prpt->Bandwidth[B1900M][sb][mnoId])
		{
		case 0:
			snprintf(buff_log, sizeof(buff_log), "%s","2000M Filter BW OFF");
			break;

		case 1:
			snprintf(buff_log, sizeof(buff_log), "%s","2000M Filter BW 5M");
			break;

		case 2:
			snprintf(buff_log, sizeof(buff_log), "%s","2000M Filter BW 10M");
			break;

		case 3:
			snprintf(buff_log, sizeof(buff_log), "%s","2000M Filter BW 15M");
			break;

		case 4:
			snprintf(buff_log, sizeof(buff_log), "%s","2000M Filter BW 20M");
			break;
		default:
			break;
		}

		save_flag = 1;

		break;

    case Filter_BW_1700:
		memcpy((void *)&swap8, (void *)&buf[len], 1);
		prpt->Bandwidth[B800M][sb][mnoId] =  swap8;
		save_flag = 1;

		switch (prpt->Bandwidth[B800M][sb][mnoId])
		{
		case 0:
			snprintf(buff_log, sizeof(buff_log), "%s","1700M Filter BW OFF");
			break;

		case 4:
			snprintf(buff_log, sizeof(buff_log), "%s","1700M Filter BW 20M");
			break;
		default:
			break;
		}

		break;

    case HighTemperature:
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->tempHighLimit =  swap16;
		snprintf(buff_log, sizeof(buff_log), "%s%d%s","High Temperature ", prpt->tempHighLimit, " (C)");

		save_flag = 1;
		break;

    case Alram_Duration:
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->alarmDuration =  swap16;
		snprintf(buff_log, sizeof(buff_log), "%s%d%s","Alarm Duration ", prpt->alarmDuration, " (S)");

		save_flag = 1;
		break;

    case External_Alarm1:
		memcpy((void *)&swap8, (void *)&buf[len], 1);
		// prpt->ext1_alarm_type =  swap8;

		// if (prpt->ext1_alarm_type)
		// 	snprintf(buff_log, sizeof(buff_log), "%s","External Alarm1 ON");
		// else
		// 	snprintf(buff_log, sizeof(buff_log), "%s","External Alarm1 OFF");

		save_flag = 1;
		break;

    case External_Alarm2:
		memcpy((void *)&swap8, (void *)&buf[len], 1);
		// prpt->ext2_alarm_type =  swap8;

		// if (prpt->ext2_alarm_type)
		// 	snprintf(buff_log, sizeof(buff_log), "%s","External Alarm2 ON");
		// else
		// 	snprintf(buff_log, sizeof(buff_log), "%s","External Alarm2 OFF");

		save_flag = 1;
		break;

    case External_Alarm3:
		memcpy((void *)&swap8, (void *)&buf[len], 1);
		// prpt->ext3_alarm_type =  swap8;

		// if (prpt->ext3_alarm_type)
		// 	snprintf(buff_log, sizeof(buff_log), "%s","External Alarm3 ON");
		// else
		// 	snprintf(buff_log, sizeof(buff_log), "%s","External Alarm3 OFF");

		save_flag = 1;
		break;

    case External_Alarm4:
		memcpy((void *)&swap8, (void *)&buf[len], 1);
		// prpt->ext4_alarm_type =  swap8;

		// if (prpt->ext4_alarm_type)
		// 	snprintf(buff_log, sizeof(buff_log), "%s","External Alarm4 ON");
		// else
		// 	snprintf(buff_log, sizeof(buff_log), "%s","External Alarm4 OFF");

		save_flag = 1;
		break;

    case External_Alarm5:
		memcpy((void *)&swap8, (void *)&buf[len], 1);
		//prpt->ext5_alarm_type =  swap8;

		// if (prpt->ext5_alarm_type)
		// 	snprintf(buff_log, sizeof(buff_log), "%s","External Alarm5 ON");
		// else
		// 	snprintf(buff_log, sizeof(buff_log), "%s","External Alarm5 OFF");

		save_flag = 1;
		break;

    case External_Alarm1_Name:
		// memcpy(prpt->ext1_alarm_name, &buf[len], (leng - len));
		// snprintf(buff_log, sizeof(buff_log), "%s%s","External Alarm1 Name", prpt->ext1_alarm_name);
		
		save_flag = 1;
		break;

    case External_Alarm2_Name:
		// memcpy(prpt->ext2_alarm_name, &buf[len], (leng - len));
		// snprintf(buff_log, sizeof(buff_log), "%s%s","External Alarm2 Name", prpt->ext2_alarm_name);

		// save_flag = 1;

		break;

    case External_Alarm3_Name:
		// memcpy(prpt->ext3_alarm_name, &buf[len], (leng - len));
		// snprintf(buff_log, sizeof(buff_log), "%s%s","External Alarm3 Name", prpt->ext3_alarm_name);

		// save_flag = 1;

		break;

    case External_Alarm4_Name:
		// memcpy(prpt->ext4_alarm_name, &buf[len], (leng - len));
		// snprintf(buff_log, sizeof(buff_log), "%s%s","External Alarm4 Name", prpt->ext4_alarm_name);

		// save_flag = 1;

		break;

    case External_Alarm5_Name:
		// memcpy(prpt->ext5_alarm_name, &buf[len], (leng - len));
		// snprintf(buff_log, sizeof(buff_log), "%s%s","External Alarm5 Name", prpt->ext5_alarm_name);

		// save_flag = 1;

		break;

    case APN_Address:
		// memcpy(prpt->ApnAddress, &buf[len], (leng - len));
		// snprintf(buff_log, sizeof(buff_log), "%s%s","APN Address", prpt->ApnAddress);

		// s_web.anp_add = 1;
		// save_flag = 1;

		break;

    case APN_ID:
		// memcpy(prpt->ApnId_New, &buf[len], (leng - len));
		// snprintf(buff_log, sizeof(buff_log), "%s%s","APN ID", prpt->ApnId_New);

		// s_web.anp_id = 1;
		// save_flag = 1;

		break;

    case APN_PW:
		// memcpy(prpt->ApnPassword, &buf[len], (leng - len));
		// snprintf(buff_log, sizeof(buff_log), "%s%s","APN PW", prpt->ApnPassword);
		
		// s_web.app_pw = 1;
		// save_flag = 1;
		break;

    case EMS_1_IP:
		memcpy(prpt->ems1Ip, &buf[len], (leng - len));
		snprintf(buff_log, sizeof(buff_log), "%s%s","EMS-1 IP", prpt->ems1Ip);
		
		s_web.ems_ip = 1;
		save_flag = 1;
		break;

    case EMS_2_IP:
		memcpy(prpt->ems2Ip, &buf[len], (leng - len));
		snprintf(buff_log, sizeof(buff_log), "%s%s","EMS-2 IP", prpt->ems2Ip);

		s_web.ems_ip = 1;
		save_flag = 1;
		break;

    case Heartbeat_Time:
		memcpy(prpt->HeartbeatTime, &buf[len], 2);
		snprintf(buff_log, sizeof(buff_log), "%s%s","Heartbeat_Time", prpt->HeartbeatTime);

		save_flag = 1;
		break;

	case Modem_Reset:
		//prpt->ModemReset = 1;
		break;

	case Modem_Band:
		memcpy((void *)&swap8, (void *)&buf[len], 1);
		//prpt->ModemBandSelect =  swap8;
		save_flag = 1;
		break;

	case Reset_OperatingTime:
		prpt->OperatingTime_clean += (u32)strtoul(prpt->OperatingTime, NULL, 10); // base 10;
	    memset(prpt->OperatingTime, 0, sizeof(prpt->OperatingTime));
		sprintf(prpt->OperatingTime, "%d", 0);

		save_flag = 1;
		break;

	default:
		break;
	}

	rpt_Ctrl(prpt);

	if(save_flag)
		saveRepeaterInfo(prpt);

	FILE *fp = fopen(dirlog_control, "a");
    if (fp == NULL) {
        perror("Not open file log");
        return;
    }
	fprintf(fp, "[%s] %s\n", prpt->RealTime, buff_log);
    fclose(fp);

}

// extern s8 AmpoffFlag[MAX_BAND];

/* MainCtrlReq()
 */
void MainCtrlReq_Web(char *buf, unsigned int leng)
{
	unsigned int 			len = 0, temp;
	s16 			dlSetGain[3];
	s16 			ulSetGain[3];
	float f_target;
	unsigned short			swap16;
	short curr_att;
	unsigned char			index, save_flag = 0;
	char buff_log[128] = {0};
	MNO_TYPE				mnoId;
	uint8_t					sb;

	struct repeater_struct	    	*prpt;
	prpt = getRptDev();

	/*	1Byte : CMD 	*/
	len+=1;
	/*	2Byte : Length	*/
	len+=2;

	/*	1Byte : Index	*/
	index = buf[len];
	len++;

	switch (index)
	{
	case Serial_Number:
		temp = leng - len;
		if (temp < 20)
			strncpy((char *)prpt->serialNumber, &buf[len], temp); 
		else
			strncpy((char *)prpt->serialNumber, &buf[len], 20); 
		save_flag = 1;

		snprintf(buff_log, sizeof(buff_log), "%s%s", "SN ", prpt->serialNumber);

		break;

	case DL_Gain_Set_800:
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->dlSetGain[B700M] =  (swap16 * 100);
//		curr_att = MAX_Gain_B18 - prpt->dlSetGain[B700M];    ///20250929 Mask
//		prpt->sys_dl_dnc_attn_offset[B700M] = curr_att;	   ///20250929 Mask
		save_flag = 1;
		
		snprintf(buff_log, sizeof(buff_log), "%s%d%s","800M DL Target Gain ", prpt->dlSetGain[B700M], "dB");

		break;
	
	case DL_Gain_Set_2000:
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->dlSetGain[B1900M] =  (swap16 * 100);
//		curr_att = MAX_Gain_B1 - prpt->dlSetGain[B1900M];	///20250929 Mask
//		prpt->sys_dl_dnc_attn_offset[B1900M] = curr_att;	///20250929 Mask
		save_flag = 1;	

		snprintf(buff_log, sizeof(buff_log), "%s%d%s","2000M DL Target Gain ", prpt->dlSetGain[B1900M], "dB");

		break;
	
	case DL_Gain_Set_1700:
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->dlSetGain[B800M] =  (swap16 * 100);
//		curr_att = MAX_Gain_B3 - prpt->dlSetGain[B800M];	///20250929 Mask
//		prpt->sys_dl_dnc_attn_offset[B800M] = curr_att;	///20250929 Mask
		save_flag = 1;
		
		snprintf(buff_log, sizeof(buff_log), "%s%d%s","1700M DL Target Gain ", prpt->dlSetGain[B800M], "dB");

		break;

	case DL_Output_Over_Level_800:
		/*69. DL Output Over Level(Target)[3]  (R/W)*/
		f_target = atof(&buf[len]);
		prpt->dlOutputOverLevelTarget[B700M][sb][mnoId] = (f_target * 100);
		save_flag = 1;	

		snprintf(buff_log, sizeof(buff_log), "%s%d%s","800M DL targrtPWR ", prpt->dlOutputOverLevelTarget[B700M][sb][mnoId], "dBm");

		break;	

	case DL_Output_Over_Level_2000:
		/*69. DL Output Over Level(Target)[3]  (R/W)*/
		f_target = atof(&buf[len]);
		prpt->dlOutputOverLevelTarget[B1900M][sb][mnoId] = (f_target * 100);	
		save_flag = 1;

		snprintf(buff_log, sizeof(buff_log), "%s%d%s","2000M DL targrtPWR ", prpt->dlOutputOverLevelTarget[B1900M][sb][mnoId], "dBm");
			  
		break;

	case DL_Output_Over_Level_1700:
		/*69. DL Output Over Level(Target)[3]  (R/W)*/
		f_target = atof(&buf[len]);
		prpt->dlOutputOverLevelTarget[B800M][sb][mnoId] = (f_target * 100);
		save_flag = 1;
		
		snprintf(buff_log, sizeof(buff_log), "%s%d%s","1700M DL targrtPWR ", prpt->dlOutputOverLevelTarget[B800M][sb][mnoId], "dBm");

		break;	

    case UL_Gain_SET_800:
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->ulSetGain[B700M] =  (swap16 * 100);
		curr_att = MAX_Gain_B18 - prpt->ulSetGain[B700M];
		prpt->sys_ul_dnc_attn_offset[B700M] = curr_att;
		save_flag = 1;
		snprintf(buff_log, sizeof(buff_log), "%s%d%s","800M UL Target Gain ", prpt->ulSetGain[B700M], "dB");

		break;
    case UL_Gain_SET_2000:
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->ulSetGain[B1900M] =  (swap16 * 100);
		curr_att = MAX_Gain_B1 - prpt->ulSetGain[B1900M];
		prpt->sys_ul_dnc_attn_offset[B1900M] = curr_att;
		save_flag = 1;
		
		snprintf(buff_log, sizeof(buff_log), "%s%d%s","2000M UL Target Gain ", prpt->ulSetGain[B1900M], "dB");

		break;

    case UL_Gain_SET_1700:
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->ulSetGain[B800M] =  (swap16 * 100);
		curr_att = MAX_Gain_B3 - prpt->ulSetGain[B800M];
		prpt->sys_ul_dnc_attn_offset[B800M] = curr_att;		
		save_flag = 1;

		snprintf(buff_log, sizeof(buff_log), "%s%d%s","1700M UL Target Gain ", prpt->ulSetGain[B800M], "dBM");

		break;

	case UL_Output_Over_Level_800:
		f_target = atof(&buf[len]);
		prpt->ulOutputOverLevelTarget[B700M][sb][mnoId] = (f_target * 100);
		save_flag = 1;

		snprintf(buff_log, sizeof(buff_log), "%s%d%s","800M UL targrtPWR ", prpt->ulOutputOverLevelTarget[B700M], "dBM");

		break;

	case UL_Output_Over_Level_2000:
		f_target = atof(&buf[len]);
		prpt->ulOutputOverLevelTarget[B1900M][sb][mnoId] = (f_target * 100);
		save_flag = 1;

		snprintf(buff_log, sizeof(buff_log), "%s%d%s","2000M UL targrtPWR ", prpt->ulOutputOverLevelTarget[B1900M], "dBM");

		break;

	case UL_Output_Over_Level_1700:
		f_target = atof(&buf[len]);
		prpt->ulOutputOverLevelTarget[B800M][sb][mnoId] = (f_target * 100);
		save_flag = 1;

		snprintf(buff_log, sizeof(buff_log), "%s%d%s","1700M UL targrtPWR ", prpt->ulOutputOverLevelTarget[B800M], "dB");

		break;

	case UL_Gain_offset_800:
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->ulGainoffset[B700M] = (swap16 * 100);
		save_flag = 1;

		snprintf(buff_log, sizeof(buff_log), "%s%d%s","800M UL Gain offset ", prpt->ulGainoffset[B700M], "dB");

		break;

	case UL_Gain_offset_2000:
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->ulGainoffset[B1900M] = (swap16 * 100);
		save_flag = 1;

		snprintf(buff_log, sizeof(buff_log), "%s%d%s","2000M UL Gain offset ", prpt->ulGainoffset[B1900M], "dB");

		break;

	case UL_Gain_offset_1700:
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->ulGainoffset[B800M] = (swap16 * 100);
		save_flag = 1;

		snprintf(buff_log, sizeof(buff_log), "%s%d%s","1700M UL Gain offset ", prpt->ulGainoffset[B800M], "dB");

		break;

    case Amp_On_Off_800:
		prpt->AmpOnoff[B700M] =  buf[len];
		prpt->AmpoffReason[B700M] =  buf[len];
		
		// AmpoffFlag[B700M]	= 1;
		save_flag = 1;

		if (prpt->AmpOnoff[B700M])
			snprintf(buff_log, sizeof(buff_log), "%s","800M AMP ON");
		else
			snprintf(buff_log, sizeof(buff_log), "%s","800M AMP OFF");

		break;

    case Amp_On_Off_2000:
		prpt->AmpOnoff[B1900M] =  buf[len];
		prpt->AmpoffReason[B1900M] =  buf[len];
		
		// AmpoffFlag[B1900M]	= 1;
		save_flag = 1;

		if (prpt->AmpOnoff[B1900M])
			snprintf(buff_log, sizeof(buff_log), "%s","2000M AMP ON");
		else
			snprintf(buff_log, sizeof(buff_log), "%s","2000M AMP OFF");

		break;
		
    case Amp_On_Off_1700:
		prpt->AmpOnoff[B800M] =  buf[len];
		prpt->AmpoffReason[B800M] =  buf[len];
		// AmpoffFlag[B800M]	= 1;
		
		save_flag = 1;

		if (prpt->AmpOnoff[B800M])
			snprintf(buff_log, sizeof(buff_log), "%s","1700M AMP ON");
		else
			snprintf(buff_log, sizeof(buff_log), "%s","1700M AMP OFF");

		break;

	case Repeater_Reset:
		// prpt->RepeaterReset = 1;
		// save_flag = 1;   ///20251009
		break;

	case Amp_Reset_800:
		prpt->AmpReset[B700M] =  buf[len];
		break;

	case Amp_Reset_2000:
		prpt->AmpReset[B1900M] =  buf[len];
		break;

	case Amp_Reset_1700:
		prpt->AmpReset[B800M] =  buf[len];
		break;

	default:
		break;
	}

	rpt_Ctrl(prpt);

	if(save_flag)
	{
		saveRepeaterInfo(prpt);
	}

	FILE *fp = fopen(dirlog_control, "a");
    if (fp == NULL) {
        perror("Not open file log");
        return;
    }
	fprintf(fp, "[%s] %s\n", prpt->RealTime, buff_log);
    fclose(fp);
 
}

int MainStatAck_Web(char *buf, short band, unsigned cmd)
{
	unsigned short 								len = 0;
	/* CMD */
	buf[len] = cmd;
	len++;

	return len;
#if 0
	unsigned short 								len = 0;
	unsigned short 								dlen = 0;	
	unsigned short 								swap16;
	int 										i,j;
	short 										index;
	unsigned int 								swap32;

	struct repeater_struct	    	*prpt;
	prpt = getRptDev();  

	/* CMD */
	buf[len] = cmd;
	len++;

	/* lengh */
	len+=2;

	/*1. Repeater Model Name (R)*/
	for(i=0;i<10;i++)
		buf[len++] = prpt->repeaterModelName[i];
	/*2. repeater type,  (R)*/
	for(i=0;i<10;i++)
		buf[len++] = prpt->repeaterType[i];

	/*3. repeater maker, 16byte (RD)*/
	for(i=0;i<10;i++)
		buf[len++] = prpt->repeaterMaker[i];

	/*4. serial number,(S/N) (R/W)*/
	for(i=0;i<20;i++)
		buf[len++] = prpt->serialNumber[i];

	/*5. CPU version,  (R)*/
	for(i=0;i<2;i++)
		buf[len++] = prpt->cpuVer[i];

	/*6. fpga version, (R)*/
	for(i=0;i<2;i++)
		buf[len++] = prpt->fpgaVer[i];

	/*7. modem type,	(R)*/
	for(i=0;i<10;i++)
		buf[len++] = prpt->modemType[i];

	/*8. modem maker (R)*/
	for(i=0;i<15;i++)
		buf[len++] = prpt->modemMaker[i];

	/*9. modem version (R)*/
	for(i=0;i<20;i++)
		buf[len++] = prpt->modemVer[i];

	/*10. USIM Number(Modem MSN Number) (R)*/
	for(i=0;i<20;i++)
		buf[len++] = prpt->usimNnumber[i];

	/*11. USIM ICCID(Modem_ICCID) (R)*/
	for(i=0;i<25;i++)
		buf[len++] = prpt->usimICCID[i];

	/*12. Modem IMEI (R)*/
	for(i=0;i<25;i++)
		buf[len++] = prpt->modemImei[i];

	/*13. Modem Local IP Address(R)*/
	for(i=0;i<4;i++)
		buf[len++] = prpt->modemLocalIp[i];

	/*14. EMS IP Address 1(R/W)*/
	for(i=0;i<4;i++)
		buf[len++] = prpt->ems1Ip[i];

	/*15. EMS IP Address 2(R/W)*/
	for(i=0;i<4;i++)
		buf[len++] = prpt->ems2Ip[i];

	/*16. APN Address (R/W)*/
	for(i=0;i<20;i++)
		buf[len++] = prpt->ApnAddress[i];

	/*17. APN  ID (R/W)*/
	for(i=0;i<20;i++)
		buf[len++] = prpt->ApnId[i];

	/*18. APN Password (R/W)*/
	for(i=0;i<20;i++)
		buf[len++] = prpt->ApnPassword[i];

	
	/*19. Temperature, (R)*/
	swap16 = swap2(prpt->temperature);                    
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;      
		
	/*20.temp high limit,(R/W)*/
	swap16 = swap2(prpt->tempHighLimit);					  
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;		

	/*21.Heartbeat Time,(R/W)*/
	for(i=0;i<2;i++)
		buf[len++] = prpt->HeartbeatTime[i];

	/*22.Alarm Duration,(R/W)*/
	swap16 = swap2(prpt->alarmDuration);					  
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;		


	/*23. Boot Time (R) */
	for(i=0;i<20;i++)
		buf[len++] = prpt->BootTime[i];

	/*24. Current Time(Real Time) (R) */
	for(i=0;i<20;i++)
		buf[len++] = prpt->RealTime[i];

	/*25. Operating Time (R) */
	for(i=0;i<10;i++)
		buf[len++] = prpt->OperatingTime[i];

	/*26.External-1 Alarm Type (R/W)*/
	buf[len++] = prpt->ext1_alarm_type;

	/*27.External-2 Alarm Type (R/W)*/
	buf[len++] = prpt->ext2_alarm_type;

	/*28.External-3 Alarm Type (R/W)*/
	buf[len++] = prpt->ext3_alarm_type;

	/*29.External-4 Alarm Type (R/W)*/
	buf[len++] = prpt->ext4_alarm_type;

	/*30.External-5 Alarm Type (R/W)*/
	buf[len++] = prpt->ext5_alarm_type;

	/*31.External-1 Alarm Name (R/W)*/
	for(i=0;i<10;i++)
		buf[len++] = prpt->ext1_alarm_name[i];

	/*32.External-2 Alarm Name (R/W)*/
	for(i=0;i<10;i++)
		buf[len++] = prpt->ext2_alarm_name[i];

	/*33.External-3 Alarm Name (R/W)*/
	for(i=0;i<10;i++)
		buf[len++] = prpt->ext3_alarm_name[i];

	/*34.External-4 Alarm Name (R/W)*/
	for(i=0;i<10;i++)
		buf[len++] = prpt->ext4_alarm_name[i];

	/*35.External-5 Alarm Name (R/W)*/
	for(i=0;i<10;i++)
		buf[len++] = prpt->ext5_alarm_name[i];

	/*36.Repeater Reset (R/W)*/
	buf[len++] = prpt->RepeaterReset;

	/*37.Modem Rese (R/W)*/
	buf[len++] = prpt->ModemReset;

	/*38.FW Download (R/W)*/
	buf[len++] = prpt->FwDownload;

	/*39.FW Download Result(R)*/
	buf[len++] = prpt->FwDownloadResult;

	/*40.FW Download Server IP Address(R/W)*/
	for(i=0;i<4;i++)
		buf[len++] = prpt->FwDownloadSvrIP[i];

	/*41.FW Download File Path(R/W)*/
	for(i=0;i<50;i++)
		buf[len++] = prpt->FwDownloadFilePath[i];

	/*42.FW Name1(R/W)*/
	for(i=0;i<20;i++)
		buf[len++] = prpt->FwName1[i];

	/*43.FW Name2(R/W)*/
	for(i=0;i<20;i++)
		buf[len++] = prpt->FwName2[i];

	/*44.FW Download Server User ID(R/W)*/
	for(i=0;i<4;i++)
		buf[len++] = prpt->FwDownloadSvrIP[i];

	/*45.FW Download Server Password(R/W)*/
	for(i=0;i<20;i++)
		buf[len++] = prpt->FwDownloadPassword[i];

	/*46.Authentication key(R/W)*/
	for(i=0;i<100;i++)
		buf[len++] = prpt->AuthenticationKey[i];

	/*47.Log File Upload(R/W)*/
	for(i=0;i<4;i++)
		buf[len++] = prpt->LogFileUpload[i];

	/*48.Log File Result(R)*/
	for(i=0;i<4;i++)
		buf[len++] = prpt->LogFileResult[i];

	/*49.Log File Path(R/W)*/
	for(i=0;i<50;i++)
		buf[len++] = prpt->LogFilePath[i];

	/*50.Log File Name1(R/W)*/
	for(i=0;i<20;i++)
		buf[len++] = prpt->LogFileName1[i];

	/*51.Log File Name2(R/W)*/
	for(i=0;i<20;i++)
		buf[len++] = prpt->LogFileName2[i];

	/*52.PLMN (R) */
	for(i=0;i<10;i++)
		buf[len++] = prpt->Plmn[i];
	/*53.MEID[3] (eNBID(CELL_ID)) (R)*/
	for(i=0;i<4;i++)
		buf[len++] = prpt->Neid[i];

	/*54.Channel Information (R)*/
	swap16 = swap2(prpt->ChannelInformation);					  
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;		

	/*55.PCI (R)*/
	swap16 = swap2(prpt->ModemPCI);					  
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;		

	/*56.RSRP (R)*/
	swap16 = swap2(prpt->ModemRSRP);					  
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;		

	/*57.RSRQ (R)*/
	swap16 = swap2(prpt->ModemRSRQ);					  
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;		

	/*58.SINR (R)*/
	swap16 = swap2(prpt->ModemSINR);					  
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;		

	/*59.RSSI (R)*/
	swap16 = swap2(prpt->ModemRSSI);					  
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;		

	/*60.TX Power (R)*/
	swap16 = swap2(prpt->TxPower);					  
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;		

	/*61.Modem Band Select (R/W) */
	buf[len++] = prpt->ModemBandSelect;

	/*62.Reserved_62 (R)*/	 
	for(i=0;i<30;i++)
		buf[len++] = prpt->Reserved_62[i];

	/*63. DL Gain[3]   (R)*/
	for(i=0;i<MAX_BAND;i++)
	{
		swap16 = swap2(prpt->dlGain[i]);					  
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;		
	}
	/*64. DL Gain Set[3]   (R/W)*/
	for(i=0;i<MAX_BAND;i++)
	{
		swap16 = swap2(prpt->dlSetGain[i]);					  
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;		
	}

	/*65. DL Input Power[3]   (R)*/
	for(i=0;i<MAX_BAND;i++)
	{
		swap16 = swap2(prpt->dlInputPwr[i]);					  
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;		
	}

	/*66. DL Input Low Level[3]   (R/W)*/
	for(i=0;i<MAX_BAND;i++)
	{
		swap16 = swap2(prpt->dlInputLowLevel[i]);					  
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;		
	}

	/*67. DL Input Over Level(Spec)[3]	 (R/W)*/
	for(i=0;i<MAX_BAND;i++)
	{
		swap16 = swap2(prpt->dlInputOverLevelSpec[i]);					  
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;		
	}

	/*68. DL Output Power[3]   (R)*/
	for(i=0;i<MAX_BAND;i++)
	{
		swap16 = swap2(prpt->dlOutputPwr[i]);					  
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;		
	}

	/*69. DL Output Over Level(Target)[3]  (R/W)*/
	for(i=0;i<MAX_BAND;i++)
	{
		swap16 = swap2(prpt->dlOutputOverLevelTarget[i]);					  
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;		
	}

	/*70. DL Output Over Level(Spec)[3]   (R/W)*/
	for(i=0;i<MAX_BAND;i++)
	{
		swap16 = swap2(prpt->dlOutputOverLevelSpec[i]); 				  
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;		
	}

	/*71. DL ALC On/Off[3]	 (R/W)*/
	for(i=0;i<3;i++)
		buf[len++] = prpt->dlAlcOnoff[i];

	/*72. Amp On/Off[3]  (R/W)*/
	for(i=0;i<3;i++)
		buf[len++] = prpt->AmpOnoff[i];


	/*73. UL Gain[3]   (R)*/
	for(i=0;i<MAX_BAND;i++)
	{
		swap16 = swap2(prpt->ulGain[i]);					  
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;		
	}

	/*74. UL Gain SET[3]   (R/W)*/
	for(i=0;i<MAX_BAND;i++)
	{
		swap16 = swap2(prpt->ulSetGain[i]); 				  
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;		
	}
	/*75. UL Input Power[3]   (R)*/
	for(i=0;i<MAX_BAND;i++)
	{
		swap16 = swap2(prpt->ulInputPwr[i]); 				  
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;		
	}

	/*76. UL Input Over Level(Spec)[3]	(R/W)*/
	for(i=0;i<MAX_BAND;i++)
	{
		swap16 = swap2(prpt->ulInputOverLevelSpec[i]); 				  
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;		
	}

	/*77. UL Output Power[3]   (R)*/
	for(i=0;i<MAX_BAND;i++)
	{
		swap16 = swap2(prpt->ulOutputPwr[i]); 				  
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;		
	}

	/*78. UL Output Over Level(Target)[3]	(R/W)*/
	for(i=0;i<MAX_BAND;i++)
	{
		swap16 = swap2(prpt->ulOutputOverLevelTarget[i]); 				  
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;		
	}

	/*79. UL Output Over Level(Spec)[3]   (R/W)*/
	for(i=0;i<MAX_BAND;i++)
	{
		swap16 = swap2(prpt->ulOutputOverLevelSpec[i]); 				  
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;		
	}

	/*80. UL ALC On/Off[3]	 (R/W)*/
	for(i=0;i<3;i++)
		buf[len++] = prpt->ulAlcOnoff[i];

	

	/* length */
	dlen = len-8;
//	printf("dlen[%d][%d]\n",len,dlen);
	dlen = swap2(dlen);

	memcpy((void *)&buf[6], (void *)&dlen, 2);                     

	return len;
#endif
}

void IcsStatReq_Web(char *buf, short *Chan, short *band)
{
	unsigned int 	len = 0;
	unsigned short	bd=0,ch=0;
		
	/* 	1Byte : CMD 	*/
	len+=1;
	/* 	2Byte : Frame Len	*/
	len+=2;

	
	memcpy((void *)&ch, &buf[len], 1);	len+=1;  	 /*	cancel channel (DL/UL) */
	*Chan = ch;
	
	memcpy((void *)&bd, &buf[len], 1);	len+=1;  	 /*	band select (CDMA/PCS) 1byte*/
	*band = bd;
}

int IcsStatAck_Web(char *buf, short Freq, short band, short fa_type, unsigned char cmd)
{
	unsigned int 	len = 0;
}

void IcsCtrlReq_Web(char *buf, short *band, short *fa_type)
{

}

//int TblStatReq_Web(char *buf, short *index, uchar *tblType, struct tbl_desc **pdesc)
//{
//	int 	len = 0;
//	uchar	type;
//	uchar	idx;
//	
//	/* 	1Byte : CMD	*/
//	len+=1;
//	/* 	2Byte : Frame Len	*/
//	len+=2;
//	
//	memcpy((void *)&type, &buf[len], 1);	len+=1;
//	
//	if (type >= NUMB_TBL) {
//		*tblType = 0;
//		*pdesc = 0;
//		return (-1);
//	}
//	
//	memcpy((void *)&idx, &buf[len], 1);	len+=1;   
//	
//	*index = idx;
//	*tblType = type;
////	*pdesc = getTblDesc(type);
//	
//	(*pdesc)->Cal((*pdesc)->fname, idx, (*pdesc)->table);
//	return (0);
//
//}
//
//int TblStatAck_Web(char *buf, short index, uchar cmd, uchar tblType, struct tbl_desc *pdesc, uchar retval)
//{
//	unsigned int 	len = 0;
//	unsigned int 	dlen;
//	unsigned char 	null = 0x0;
//	unsigned short	swap;
//	unsigned short 	swap16;    
//	unsigned short sys_dl_input_cal;
//	unsigned short sys_ul_input_cal; 
//	
//	struct repeater_struct	*prpt;
//	int				i;
//
//	return len;
//}
//
//int TblCtrlReq_Web(char *buf, uchar *tblType, struct tbl_desc **pdesc)
//{
//	unsigned int 		len = 0;
//	unsigned int		swap;
//	int	 				i;
//	uchar 				type;
//	uchar 				size;
//
//	/* 	1Byte : CMD 	*/
//	len+=1;
//	/* 	2Byte : Frame Len	*/
//	len+=2;
//	
//	type = buf[len++];						/* 	1Byte : Table Type	*/
//	size = buf[len++];						/* 	1Byte : Table Size	*/
//
//	if (type >= NUMB_TBL) {
//		*tblType = 0;
//		*pdesc = 0;
//		return (-1);
//	}
//	if (size != (*pdesc)->size) {
//		*tblType = 0;
//		*pdesc = 0;
//	}
//
//	*tblType = type;
////	*pdesc = getTblDesc(type);
//	
//		
//	for (i=0;i<size;i++) {
//		//memcpy((void *)&swap, &buf[len], 2);	len+=2;
//		//(*pdesc)->table[i].idx = swap2(swap);
//		memcpy((void *)&swap, &buf[len], 2);	len+=2;
//		(*pdesc)->table[i].val = swap2(swap);
//	}
//	
//	(*pdesc)->Save((*pdesc)->fname, (*pdesc)->table);
//	return (0);
//}
//
//int TblOfsCtrlReq_Web(char *buf, uchar *tblType, struct tbl_desc **pdesc)
//{
//	unsigned int 		len = 0;
//	unsigned int		swap;
//	int	 				i;
//	uchar 				type;
//	uchar 				size;
//
//	/* 	1Byte : CMD 	*/
//	len+=1;
//	/* 	2Byte : Frame Len	*/
//	len+=2;
//	
//	type = buf[len++];						/* 	1Byte : Table Type	*/
//	size = buf[len++];						/* 	1Byte : Table Size	*/
//
//	if (type >= NUMB_TBL) {
//		*tblType = 0;
//		*pdesc = 0;
//		return (-1);
//	}
//	if (size != (*pdesc)->size) {
//		*tblType = 0;
//		*pdesc = 0;
//	}
//
//	*tblType = type;
////	*pdesc = getTblDesc(type);
//		
//	(*pdesc)->Save((*pdesc)->fname, (*pdesc)->table);
//	return (0);
//}
//
//void AdcStatReq_Web(void)
//{
//}
//
///* AdcStatAck_Web()
// * Configuration info for fwd_hpa_det and rvs_hpa_det is applied in hw_Adc.c.
// * Save this information to the PC.
// */
//int AdcStatAck_Web(char *buf, unsigned char cmd)
//{
//	unsigned int 	len = 0;
//	unsigned short	swap;
//	struct repeater_struct	*prpt;
//	prpt = getRptDev();
//
//	/* 	1Byte : CMD 	*/
//	len+=1;
//	/* 	2Byte : Frame Len	*/
//	len+=2;
//	
//	buf[len++] = 0;
//
//	//swap = swap2(fwd_hpa_det); 
//	swap = swap2(0); 
//	memcpy((void *)&buf[len], (void *)&swap, 2); len+=2;						/* FWD_HPA_DET	*/
//	//swap = swap2(rvs_hpa_det);
//	swap = swap2(0); 
//	memcpy((void *)&buf[len], (void *)&swap, 2); len+=2;						/* RVS_HPA_DET	*/
//		
//	/*  Sensor temperature, 2byte */
////	swap = swap2(prpt->temperature*100);
//	memcpy((void *)&buf[len], (void *)&swap, 2); len+=2;
//
//	return len;
//}   

int DownKickReq_Web(char *buf, struct downDesc *pdesc, struct downParam *param)
{
	unsigned int 	len = 0;
	unsigned int	swap;
	int				i;
	
	/*cmd	*/
	len+=1;
	/* length 	*/
	len+=2;
	
	memset((void *)pdesc, 0, sizeof(struct downDesc));

	memcpy((void *)pdesc->filename, &buf[len], 20);len+=20;		/*	File Name , Composed of 20 bytes  */
	
	memcpy((void *)&swap, &buf[len], 4);	len+=4;				/*	File Size   */	
	pdesc->filesize = swap4(swap);
	
	memcpy((void *)&pdesc->filetype, &buf[len], 1);	len+=1;		/*	File Type   */
	
	memcpy((void *)&pdesc->compress, &buf[len], 1);	len+=1;		/*	Compress    */
	
	memcpy((void *)&swap, &buf[len], 2);	len+=2;				/*	Year   		*/	
	pdesc->year = swap2(swap);
	memcpy((void *)&swap, &buf[len], 2);	len+=2;				/*	Month   	*/	
	pdesc->month = swap2(swap);
	memcpy((void *)&swap, &buf[len], 2);	len+=2;				/*	Day   		*/
	pdesc->day = swap2(swap);
	memcpy((void *)&swap, &buf[len], 2);	len+=2;				/*	Hours  		*/
	pdesc->hous = swap2(swap);
	memcpy((void *)&swap, &buf[len], 2);	len+=2;				/*	Minutes		*/
	pdesc->minutes = swap2(swap);
	memcpy((void *)&swap, &buf[len], 2);	len+=2;				/*	Seconds		*/
	pdesc->seconds = swap2(swap);
	
	memcpy((void *)&swap, &buf[len], 2);	len+=2;				/*	Total Frame   */
	param->totFrame = swap2(swap);
	param->max_size = sysLmtMaxBuffSize();

	/* �ٿ�ε� ������ ���� �غ� �� */
	pdesc->down_status = 0;
	param->f_offset = 0;
	return 0;
}

int DownKickAck_Web(char *buf, unsigned char cmd, struct downDesc *pdesc, struct downParam *param, int ack)
{
	unsigned int 	len = 0;
	unsigned short 	dlen;
	unsigned short	swap16;

	/* CMD */
	buf[len] = cmd;
	len++;

	/* Length */
	len+=2;

	/* SUB DATA: Download and configuration values, etc. */
	swap16 = swap2(param->totFrame);
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
	swap16 = swap2(param->max_size);
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
	buf[len++] = pdesc->filetype;
	buf[len++] = ack;

	return len;
}

int DownDataReq_Web(char *buf, struct downDesc *pdesc, struct downParam *param)
{
	unsigned int 	len = 0;
	unsigned int	swap;
	short			realsize;
	short 			totFrame;
	short 			curFrame;
	short			fileReset, share, rest, i;
	unsigned char		download_pool[1024*1024*7];

	len+=1;		/* cmd */
	
	len+=2;		/* length */
	
	memcpy((void *)&swap, &buf[len], 2);	len+=2;		/*buf[4]	Total Frame   */
	totFrame = swap2(swap);
	memcpy((void *)&swap, &buf[len], 2);	len+=2;		/*buf[6]	Current Frame */
	curFrame = swap2(swap);
	memcpy((void *)&swap, &buf[len], 2);	len+=2;		/*buf[8]	Length */
	realsize = swap2(swap);
	
	fileReset = pdesc->filesize % 1024;

	if (totFrame != param->totFrame) {
		return (1);
	}
	if (curFrame > param->totFrame) {
		return (1);
	}
	if (realsize > param->max_size) {
		/* Input data size may exceed the configured MAX Frame Size. */
		return (1);
	}
	param->totFrame = totFrame;
	param->curFrame = curFrame;
	
	param->f_offset = param->curFrame*realsize;
	memcpy((void *)&download_pool[param->f_offset], &buf[len], realsize);	len+=realsize;
	return 0;
}

int DownDataAck_Web(char *buf, unsigned char cmd, struct downDesc *pdesc, struct downParam *param, int ack)
{
	unsigned int 	len = 0;
	unsigned short 	dlen;
	unsigned short	swap16;

	/* CMD */
	buf[len] = cmd;
	len++;
	/* Length */
	len+=2;
	swap16 = swap2(param->totFrame);
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
	/* SUB DATA :Password related to configuration download */
	swap16 = swap2(param->curFrame);
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
	/* ACK */
	buf[len++] = ack;		//0:ACK, 1:NACK, 2:Ready

	return	len;
}

int DownTermReq_Web(char *buf, struct downDesc *pdesc, struct downParam *param)
{
	unsigned int			len = 0;
	unsigned int			swap;
	char					fname[128];          
	char					mode[]="0777";
	int						i,fd;
	unsigned char		download_pool[1024*1024*7];
	
	/* cmd */
	len+=1;
	/* length */
	len+=2;
	
	memcpy((void *)&swap, &buf[len], 2);	len+=2;		/*	Total Frame   */

	memcpy((void *)&swap, &buf[len], 2);	len+=2;		/*	Current Frame   */

	memset((void *)fname, 0, sizeof(fname));
	sprintf(pdesc->path, "/data/app/%s", pdesc->filename);
			
	printf("__download file name:[%s] file size:[%d] \n",pdesc->path,pdesc->filesize);

	if(0<(fd=open(pdesc->path,O_WRONLY | O_SYNC | O_CREAT,777)))
    {
		printf("___*download file write success\n");
     	write(fd,(char *)&download_pool,pdesc->filesize);     	
		close(fd);
		
		// dateConvert(pdesc);  		
		//if(unlink("/firmware/firm") == -1) {
		//	printf( "unlink fail\n");			
		//}
        //
		//if (symlink(pdesc->path, "/firmware/firm") == -1)
		//	printf( "symbolic link fail\n");
    }
    else
    {
		printf("___*download write error[%s]\n",pdesc->path);	
		close(fd);
		return -1;
    }
	
	return 0;
}

int DownTermAck_Web(char *buf, short totFrame, short curFrame, unsigned char cmd, int ack)
{
	unsigned int 	len = 0;
	unsigned short 	dlen;
	unsigned short	swap16;

	/* CMD */
	buf[len] = cmd;
	len++;
	/* Length */
	len+=2;

	/* SUB DATA : Download and configuration values, etc.*/
	swap16 = swap2(totFrame);
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
	/* SUB DATA : Password related to configuration download */
	swap16 = swap2(curFrame);
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/* ACK */
	buf[len++] = 0;//ack;//0:ACK, 1:NACK, 2:Ready
	
	return	len;
}

int ModemStatAck_Web(char *buf, short band, unsigned cmd)
{
	unsigned short 								len = 0;
	unsigned short 								dlen;	
	unsigned char 								sync = 0x16;
	int 										i;
	short 										index;
	unsigned int 								swap32;
	struct repeater_struct						*prpt;
	
	prpt = getRptDev();

	/* CMD */
	buf[len] = cmd;
	len++;
	/* lengh */
	len+=2;
	buf[len++] = 0x01;
	buf[len++] = 0x02;
	buf[len++] = 0x03;
	buf[len++] = 0x04;
	buf[len++] = 0x05;
		/* length */
	dlen = len-8;
	dlen = swap2(dlen);
	memcpy((void *)&buf[6], (void *)&dlen, 2);                     
	
	return	len;
}

void ModemCtrlReq_Web(char *buf, short *band)
{

}

int FactoCtrlReq_Web(char *buf, short *band)
{

}

int FactoLoadAck_Web(char *buf,unsigned cmd)
{
	unsigned int 			 len = 0;
}

extern gBandSelectInit;
void messageProc(char *data, unsigned int length)
{
	int						len=0;
	char					tx_buf[1500];
	short					Band_sel=0;
	char					cmd;
	int	retval = 0;
	short					totFrame,curFrame;
	unsigned char		tblFreq, tblType;
	struct tbl_desc		*pdesc;
	struct downDesc			downDesc;
	struct downParam 		param;

	static	short	PSA_Chan=0;
	static	short	FA_Type=0;
	static	short	PSA_Freq=0;
	static	short	table_index=0;

	struct repeater_struct	    	*prpt;
	prpt = getRptDev();

	if (data == NULL) {
		return;
	}

	cmd = data[0];
	memset(tx_buf,0,1500);

	switch(cmd)
	{
		case RPT_INFO_REQ :	/* Not Used */
			len = RptInfoAck_Web(tx_buf, RPT_INFO_ACK);
			sendPacket(tx_buf, len);
			break;

		case PSA_STAT_REQ :	/* Not Used */
			PsaStatReq_Web(data, &Band_sel, &PSA_Chan);
			confPsaChpwr(PSA_Chan, 0, 1023);

			len = PsaStatAck_Web(tx_buf, Band_sel, PSA_Chan, PSA_STAT_ACK);
			sendPacket(tx_buf,len);
			break;

		case MAIN_STAT_REQ : /* Not Used */
			MainStatReq_Web(data, &Band_sel);

			len = MainStatAck_Web(tx_buf, Band_sel, MAIN_STAT_ACK);
			sendPacket(tx_buf,len);
			
			break;
		case MAIN_CTRL_WEB : /*Main control*/
			MainCtrlReq_Web(data, length);

			len = MainStatAck_Web(tx_buf, Band_sel, ACK_PASS);
			sendPacket(tx_buf, len);

			// if(prpt->RepeaterReset) {
			// 	char *path_file = "/data/app/reboot.sh";

			// 	prpt->RepeaterReset = 0;
			// 	if(!access(path_file, F_OK)) {
			// 		//printf("S/W File Update.....\n");
			// 		execl("/data/app/reboot.sh","sh", NULL);
			// 	}
			// 	else {
			// 		printf("Not Exist Update Script File!\n");	               
			// 	}    										    			    			
	    	// }

			break;

		case SYSTEM_CTRL_WEB : /* Sys control */ 
			SysCtrlReq_Web(data, length);

			len = SysStatAck_Web(tx_buf, Band_sel, ACK_PASS);
			sendPacket(tx_buf, len);

			break;

		case ALARM_CTRL_WEB :		/* Alarm control */
			AlarmCtrlReq_Web(data, length);

			len = AlarmStatAck_Web(tx_buf, Band_sel, ACK_PASS);
			sendPacket(tx_buf, len);		
			break;

		case FILE_DOWNLOAD_WEB :		/* Download Firmware*/		
			saveRepeaterInfo(prpt);	 ///20251009
			DownloadCtrlReq_Web(data, length);
			
			break;

		case DOWN_DATA_REQ :		/* Not Used */
			printf("DOWN_DATA_REQ\n");
			retval = DownDataReq_Web(data, &downDesc, &param);  
			DownDataAck_Web(tx_buf, DOWN_DATA_ACK, &downDesc, &param, retval);
			sendPacket(tx_buf,len);		
			break;

		case DOWN_END_REQ :			/* Not Used */
			printf("DOWN_END_REQ\n");
			retval =DownTermReq_Web(data, &downDesc, &param);
			len = DownTermAck_Web(tx_buf, totFrame, curFrame, DOWN_END_ACK, retval);
			sendPacket(tx_buf,len);		
			if(retval == 0) {

				char *path_file = "/data/app/update.sh";

				if(!access(path_file, F_OK)) {
					//printf("S/W File Update.....\n");
					execl("/data/app/update.sh","sh", downDesc.filename,NULL);
				}
				else {
					printf("Not Exist Update Script File!\n");	               
				}    										
			}
			break;

		case MODEM_STAT_REQ :		/* Not Used */
			len = ModemStatAck_Web(tx_buf, Band_sel, MODEM_STAT_ACK);
			sendPacket(tx_buf,len);
			break;
		
		case MODEM_CTRL_REQ :		/* Not Used */
			ModemCtrlReq_Web(data, &Band_sel);
			len = ModemStatAck_Web(tx_buf, Band_sel, MODEM_CTRL_ACK);
			sendPacket(tx_buf,len);
			
			// if(prpt->RepeaterReset) {
			// 	char *path_file = "/data/app/reboot.sh";

			// 	prpt->RepeaterReset = 0;
			// 	if(!access(path_file, F_OK)) {
			// 		//printf("S/W File Update.....\n");
			// 		execl("/data/app/reboot.sh","sh", NULL);
			// 	}
			// 	else {
			// 		printf("Not Exist Update Script File!\n");	               
			// 	}    										    			    			
			// }
			break;		
			
		case FACTO_CTRL_REQ :		/* Not Used */
			FactoCtrlReq_Web(data, &Band_sel);
			len = FactoLoadAck_Web(tx_buf,FACTO_CTRL_ACK);
			sendPacket(tx_buf,len);
			{
				char *path_file = "/data/app/reboot.sh";

				//prpt->RepeaterReset = 0;
				if(!access(path_file, F_OK)) {
					//printf("S/W File Update.....\n");
					execl("/data/app/reboot.sh","sh", NULL);
				}
				else {
					printf("Not Exist Update Script File!\n");	               
				}    										    			    			
			}
			//Reboot();
			break;	
		
		case FACTO_LOAD_REQ :		/* Not Used */
			len = FactoLoadAck_Web(tx_buf,FACTO_LOAD_ACK);
			sendPacket(tx_buf,len);
			break;

		default :
			break;
	}

}

int openUDPSocket(void)
{
	int yes;
	
	if ((udpsock = socket(AF_INET, SOCK_DGRAM, 0)) == -1)
	{
		perror("sock create error");
		return -1;
	}

	server.sin_family = AF_INET;
	server.sin_port   = htons(LOCAL_COMMUNITY_PORT);
	server.sin_addr.s_addr = htonl(INADDR_ANY);
	
	yes = 1;
	setsockopt(udpsock, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));

	while(1)
	{
		if (bind(udpsock, (struct sockaddr *)&server, sizeof(server)) == -1)
		{
			perror("bind fail");
			sleep(1);
		}
		else
		{
			break;
		}
	}
	
	return 0;
}

void closeUDPSocket(void)
{
	close(udpsock);
	udpsock= -1;
}

void *recvThread(void * arg)
{
	int length, maxfd, fd_num, fds;
	char buff[BUFFER_SIZE];
	clnt_client_sz = sizeof(cliaddr);

	fd_set				 		readfds,tmpfds;   
	struct timeval 				timeout;

	FD_ZERO(&readfds);
	FD_SET(udpsock,&readfds);
	maxfd=udpsock;

	while(udpsock != -1)
	{
		tmpfds = readfds;
		timeout.tv_sec = 2;
		timeout.tv_usec = 0;
		fd_num = select(maxfd+1, &tmpfds, 0, 0, &timeout);

		//check_update();
		if(fd_num<=0) {
			continue;  		
		}

		for(fds=0; fds<maxfd+1; fds++) { 
			if(FD_ISSET(fds, &tmpfds))
			{
				memset(buff,0x0,sizeof(buff));
				length = recvfrom(udpsock, buff, BUFFER_SIZE,  0, (struct sockaddr *)&cliaddr, &clnt_client_sz);

				if(length == 0) {
					FD_CLR(fds,&readfds);
					close(fds);
					printf("closed udp clinet fd: %d \n",fds);
				} 
				else {
					messageProc(buff, length);
				}
			}
		}
	}
	close(udpsock);

	return NULL;
}

int sendPacket(void *data, unsigned int length)
{
	int result;

	result = sendto(udpsock, data, length, 0, (struct sockaddr *)&cliaddr, clnt_client_sz); 
	return result;
}

extern initBandFlag;
void *funcThreadUPD(void * arg)
{
	struct repeater_struct	    	*prpt;
	prpt = getRptDev();

	// while (1)
	// {
	// 	milliseconds_sleep(500); // 0.5s

	// 	//=====Check Modem registered Status=====//
	// 	if(initBandFlag == 1)
	// 	{
	// 		static uint32_t last_cereg_time = 0;
	// 		uint32_t now = get_tick_count();
			
	// 		//==Check Modem Status===//
	// 		if (now - last_cereg_time >= 10000) { // 10(s)Check the status of the modem registered
	// 			AtCommand("cereg?"); 
	// 			last_cereg_time = now;
	// 		}

	// 		//Monitor and Scanning Band
	// 		monitor_band_scanning();
	// 	}
	// 	//=========================================//

	// 	/*Process for Setting MODEM*/
	// 	if (s_web.anp_add)
	// 	{
	// 		setCGDCONT();
	// 		s_web.anp_add = 0;
	// 		milliseconds_sleep(3000); // At least 3s
	// 	}
	// 	if (s_web.anp_id)
	// 	{
	// 		setQCPDPP();
	// 		s_web.anp_id = 0;
	// 		milliseconds_sleep(3000); // At least 3s
	// 	}
	// 	if (s_web.app_pw)
	// 	{
	// 		setQCPDPP();
	// 		s_web.app_pw = 0;
	// 		milliseconds_sleep(3000); // At least 3s
	// 	}
	// 	if (s_web.ems_ip)
	// 	{
	// 		reInitSNMP_Trap();
	// 		s_web.ems_ip = 0;

	// 	}

	// 	//Process for Band Select
	// 	#if 0
	// 	if(gBandSelectInit != prpt->ModemBandSelect)
	// 	{
	// 		gBandSelectInit = prpt->ModemBandSelect;
	// 		printf("Webui Modem Band Select: %d\n", gBandSelectInit);
	// 		int res = 0;
	// 		switch (gBandSelectInit)
	// 		{
	// 			case 0:
	// 				res = AtCommand("band1318"); // Set Band Select to 0
	// 				break;
	// 			case 1:
	// 				res = AtCommand("band18"); // Set Band Select to 1
	// 				break;
	// 			case 2:
	// 				res = AtCommand("band3"); // Set Band Select to 2
	// 				break;
	// 			case 3:
	// 				res = AtCommand("band1"); // Set Band Select to 3
	// 				break;
	// 			case 4:
	// 				res = AtCommand("band118"); // Set Band Select to 4
	// 				break;
	// 			case 5:
	// 				res = AtCommand("band318"); // Set Band Select to 5
	// 				break;
	// 			case 6:
	// 				res = AtCommand("band13"); // Set Band Select to 6
	// 				break;    
	// 			default:
	// 				res = AtCommand("initband"); // Set All Band
	// 				break;
	// 		}

	// 		milliseconds_sleep(3000); // At least 3s

	// 	}
	// 	#else
	// 	if(initBandFlag == 1) //waiting completed modem init 
	// 	{
	// 		if(gBandSelectInit != prpt->ModemBandSelect) {
	// 			printf("gBandSelectInit %d,ModemBandSelect %d\n",gBandSelectInit,prpt->ModemBandSelect);
	// 			gBandSelectInit = prpt->ModemBandSelect;
	// 			setup_modem_band_config(gBandSelectInit);
	// 		}
	// 	}
	// 	#endif 
		
	// 	if (prpt->ModemReset)	/*Process for RESET MODEM*/
	// 	{
	// 		prpt->ModemReset = 0;
	// 		//Should update APN when there is a change before reseting
	// 		updateAPN();
	// 		//Reset Modem
	// 		// AtCommand("modemReset"); // Software Reset, Only Send Command Reset Modem
	// 		init_modem(); // Hardware Reset	
	// 		init_snmp_ems_again(); // Re-initialize SNMP EMS
	// 	}

	//}
}

void init_webUdp(void) {
	pthread_t	p_thread, p_thread_upd;
	int			thr_id, thr_udp;
	char msg[] = "Web UDP Server Thread";	
    
    int status;                             
    
/*UDP Socket Create*/             
    openUDPSocket();

/*UDP RX Thread*/ 
	thr_id = pthread_create(&p_thread, NULL, recvThread, NULL);
	
	if(thr_id == 0)
	{
		pthread_detach(p_thread);
	}
	else
	{
		printf("core: UDP Recv Thread Create Error\n");
	}

/*Func Thread*/ 
	thr_udp = pthread_create(&p_thread_upd, NULL, funcThreadUPD, NULL);	
	if(thr_udp == 0)
	{
		pthread_detach(p_thread_upd);
	}
	else
	{
		printf("core: UDP Recv Thread Create Error\n");
	}

    //getNetworkInfo();

	

}	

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

#include "ics.h"
#include "psa.h"
#include "tbl.h"
#include "protocol_private.h"

#include "config.h"
#include "repeater.h"
#include "webSvUdp.h"

const char *dirlog_control= "/firmware/logs/WebControl.log";

int udpsock;
struct sockaddr_in server, cliaddr;
socklen_t	clnt_client_sz;


int StatAck_Web(char *buf, short band, unsigned cmd)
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
void trimUpdateFilename(char *filename)
{
    char *p;

    p = strcasestr(filename, ".bin");
    if (p != NULL) {
        p[4] = '\0';
        return;
    }

    p = strcasestr(filename, ".tar");
    if (p != NULL) {
        p[4] = '\0';
    }
}

/* DownloadCtrlReq()
 */
void DownloadCtrlReq_Web(char *buf, unsigned int leng)
{
	unsigned int 			len = 0;
	unsigned char			index;
	char name_fw[] = "AD3T_SAU";
	char name_fpga[] = "FPGA_AD3T_DFE_US";
	char name_web[] = "WEBUI";
	// char location_file[] = "\"path\":\"/firmware/upload/";
	char name_file[128] = {0};
	char	tx_buf[32];
	int len_ack;
	memset(tx_buf,0,32);


	// struct repeater_struct	    	*prpt;
	// prpt = getRptDev();

	/*	1Byte : CMD 	*/
	len+=1;
	/*	2Byte : Length	*/
	len+=2;

	/*	1Byte : Index	*/
	index = buf[len];
	len++;
	snprintf(name_file, sizeof(name_file), "%s", &buf[len]);
	trimUpdateFilename(name_file);
    printf("data: %s\n", name_file);

	if (strcasestr(name_file, name_fw) != NULL) {
        printf("Upgrade Firmware\n");

		char path_fw[] = "/data/app/fw_update.sh";
		len_ack = StatAck_Web(tx_buf, 0, ACK_PASS);
		sendPacket(tx_buf, len_ack);

		execl("/bin/sh", "sh", path_fw, name_file, (char *)NULL);
		
    }
	
	else if (strcasestr(name_file, name_fpga) != NULL) {
        printf("Upgrade FPGA\n");

		char path_fpga[] = "/data/app/fpga_update.sh";
		len_ack = StatAck_Web(tx_buf, 0, ACK_PASS);
		sendPacket(tx_buf, len_ack);

		execl("/bin/sh", "sh", path_fpga, name_file, (char *)NULL);
		
    }

	else if (strcasestr(name_file, name_web) != NULL) {
        printf("Upgrade WEB_UI\n");
		char path_webui[] = "/data/app/webui_update.sh";

		len_ack = StatAck_Web(tx_buf, 0, ACK_PASS);
		sendPacket(tx_buf, len_ack);

		execl("/bin/sh", "sh", path_webui, name_file, (char *)NULL);
		
    }
	else {
		return;

	}
	
}


void MainCtrl_Sau(char *buf, unsigned int leng)
{
    unsigned int len = 0;
    unsigned short swap16;
    unsigned char swap8;
    unsigned char index_device;
    unsigned char sb_index;
    unsigned char band_index;
    unsigned short index_item;
    char buff_log[128] = {0};
    FILE *fp;

    sau_struct *prpt;

    if (buf == NULL || leng < 6)
        return;

    prpt = getRptDev_Sau();
    if (prpt == NULL)
        return;

    /* 1Byte : ID Main */
    len += 1;

    /* 1Byte : ID Sub */
    len += 1;

    /* 1Byte : Index device */
    index_device = (unsigned char)buf[len];
    len += 1;

    /* 1Byte : Index SB */
    sb_index = (unsigned char)buf[len];
    len += 1;

    /* 2Byte : Index Item */
    index_item = (unsigned char)buf[len];
    len += 2;

    if (index_device >= MAX_SAU)
        return;
    printf ("index_item: %d\n",index_item);

    switch (index_item)
    {
        /* ==================== COMMON CONTROL ==================== */

        case SAU_MAIN_Serial_Number:
            if (len + 20 > leng) break;
            memcpy(prpt->controls[index_device].serial_number_sn,
                   &buf[len], 20);
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] Serial Number", index_device);
            printf ("SERIAL: %s\n",prpt->controls[index_device].serial_number_sn);
            break;

        case SAU_MAIN_Topology:
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].topology = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] Topology: %u", index_device, swap8);
            break;

        case SAU_MAIN_AGS:
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].ags = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] AGS: %u", index_device, swap8);
            break;

        case SAU_MAIN_ISO:
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].iso = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] ISO: %u", index_device, swap8);
            break;

        case SAU_MAIN_RU_Install:
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].ru_install = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] RU Install: %u", index_device, swap8);
            break;

        case SAU_MAIN_PVT:
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].pvt_onoff = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] PVT: %u", index_device, swap8);
            break;

        case SAU_MAIN_CW:
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].cw_onoff = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] CW: %u", index_device, swap8);
            break;

        case SAU_MAIN_Band_Scan_On_Off:
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].band_scan_on_off = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] Band Scan On/Off: %u", index_device, swap8);
            break;

        case SAU_MAIN_Temp_High:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].temp_high = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] Temp High: %d",
                     index_device, (int16_t)swap16);
            break;

        case SAU_MAIN_Alarm_Duration:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].alarm_duration = swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] Alarm Duration: %u", index_device, swap16);
            break;


        /* ==================== 700M ==================== */

        case SAU_MAIN_BAND_700M_Uplink_SYS_ATT_UL_ATT:
            if (sb_index >= MAX_SB) break;
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].ul_att[0][sb_index] = swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 700M UL ATT: %u", index_device, swap16);
            break;

        case SAU_MAIN_BAND_700M_Uplink_ALC_Level:
            if (sb_index >= MAX_SB) break;
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].ul_alc_level[0][sb_index] = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 700M UL ALC Level: %d",
                     index_device, (int16_t)swap16);
            break;

        case SAU_MAIN_BAND_700M_Uplink_ALC_Offset:
            if (sb_index >= MAX_SB) break;
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].ul_alc_offset[0][sb_index] = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 700M UL ALC Offset: %d",
                     index_device, (int16_t)swap16);
            break;

        case SAU_MAIN_BAND_700M_Uplink_ALC_On_Off:
            if (sb_index >= MAX_SB) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].ul_alc_on_off[0] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 700M UL ALC On/Off: %u", index_device, swap8);
            break;

        case SAU_MAIN_BAND_700M_Uplink_AGC_On_Off:
            if (sb_index >= MAX_SB) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].ul_agc_on_off[0][sb_index] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 700M UL AGC On/Off: %u", index_device, swap8);
            break;

        case SAU_MAIN_BAND_700M_Uplink_AGC_Offset:
            if (sb_index >= MAX_SB) break;
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].ul_agc_offset[0][sb_index] = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 700M UL AGC Offset: %d",
                     index_device, (int16_t)swap16);
            break;

        case SAU_MAIN_BAND_700M_Uplink_PAM_On_Off:
            if (sb_index >= MAX_SB) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].ul_pam_on_off[0][sb_index] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 700M UL PAM On/Off: %u", index_device, swap8);
            break;

        case SAU_MAIN_BAND_700M_Uplink_Amp_On_Off:
            if (sb_index >= MAX_SB) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].ul_amp_on_off[0][sb_index] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 700M UL Amp On/Off: %u", index_device, swap8);
            break;

        case SAU_MAIN_BAND_700M_Uplink_Sleep_Level:
            if (sb_index >= MAX_SB) break;
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].ul_sleep_level[0] = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 700M UL Sleep Level: %d",
                     index_device, (int16_t)swap16);
            break;

        case SAU_MAIN_BAND_700M_Uplink_Sleep_On_Off:
            if (sb_index >= MAX_SB) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].ul_sleep_onoff[0] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 700M UL Sleep On/Off: %u", index_device, swap8);
            break;

        case SAU_MAIN_BAND_700M_Uplink_Shutdown:
            if (sb_index >= MAX_SB) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].shutdown_on_off[0] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 700M Shutdown: %u", index_device, swap8);
            break;

        case SAU_MAIN_BAND_700M_Downlink_SYS_ATT_DL_ATT2:
            if (sb_index >= MAX_SB) break;
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].dl_att2[0][sb_index] = swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 700M DL ATT2: %u", index_device, swap16);
            break;

        case SAU_MAIN_BAND_700M_Downlink_ALC_Level:
            if (sb_index >= MAX_SB) break;
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].dl_alc_level[0][sb_index] = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 700M DL ALC Level: %d",
                     index_device, (int16_t)swap16);
            break;

        case SAU_MAIN_BAND_700M_Downlink_ALC_Offset:
            if (sb_index >= MAX_SB) break;
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].dl_alc_offset[0][sb_index] = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 700M DL ALC Offset: %d",
                     index_device, (int16_t)swap16);
            break;

        case SAU_MAIN_BAND_700M_Downlink_ALC_On_Off:
            if (sb_index >= MAX_SB) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].dl_alc_on_off[0] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 700M DL ALC On/Off: %u", index_device, swap8);
            break;

        case SAU_MAIN_BAND_700M_Downlink_Path_On_Off:
            if (sb_index >= MAX_SB) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].dl_path_on_off[0][sb_index] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 700M DL Path On/Off: %u", index_device, swap8);
            break;

        case SAU_MAIN_BAND_700M_Downlink_PAM_On_Off_DL_Amp:
            if (sb_index >= MAX_SB) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].dl_amp_on_off[0][sb_index] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 700M DL PAM On/Off: %u", index_device, swap8);
            break;

        case SAU_MAIN_BAND_700M_Downlink_Isolation:
            if (sb_index >= MAX_SB) break;
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].dl_isolation[0][sb_index] = swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 700M DL Isolation: %u", index_device, swap16);
            break;

        case SAU_MAIN_BAND_700M_Downlink_Location:
            if (sb_index >= MAX_SB) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->band_info[index_device].mno_location[0][sb_index] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 700M Location: %u", index_device, swap8);
            break;

        case SAU_MAIN_BAND_700M_Downlink_BW:
            if (sb_index >= MAX_SB) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->band_info[index_device].bw_rbs[0][sb_index] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 700M BW: %u", index_device, swap8);
            break;


        /* ==================== 800M ==================== */

        case SAU_MAIN_BAND_800M_Uplink_SYS_ATT_UL_ATT:
            if (sb_index >= MAX_SB) break;
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].ul_att[1][sb_index] = swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 800M UL ATT: %u", index_device, swap16);
            break;

        case SAU_MAIN_BAND_800M_Uplink_ALC_Level:
            if (sb_index >= MAX_SB) break;
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].ul_alc_level[1][sb_index] = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 800M UL ALC Level: %d",
                     index_device, (int16_t)swap16);
            break;

        case SAU_MAIN_BAND_800M_Uplink_ALC_Offset:
            if (sb_index >= MAX_SB) break;
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].ul_alc_offset[1][sb_index] = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 800M UL ALC Offset: %d",
                     index_device, (int16_t)swap16);
            break;

        case SAU_MAIN_BAND_800M_Uplink_ALC_On_Off:
            if (sb_index >= MAX_SB) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].ul_alc_on_off[1] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 800M UL ALC On/Off: %u", index_device, swap8);
            break;

        case SAU_MAIN_BAND_800M_Uplink_AGC_On_Off:
            if (sb_index >= MAX_SB) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].ul_agc_on_off[1][sb_index] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 800M UL AGC On/Off: %u", index_device, swap8);
            break;

        case SAU_MAIN_BAND_800M_Uplink_AGC_Offset:
            if (sb_index >= MAX_SB) break;
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].ul_agc_offset[1][sb_index] = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 800M UL AGC Offset: %d",
                     index_device, (int16_t)swap16);
            break;

        case SAU_MAIN_BAND_800M_Uplink_PAM_On_Off:
            if (sb_index >= MAX_SB) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].ul_pam_on_off[1][sb_index] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 800M UL PAM On/Off: %u", index_device, swap8);
            break;

        case SAU_MAIN_BAND_800M_Uplink_Amp_On_Off:
            if (sb_index >= MAX_SB) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].ul_amp_on_off[1][sb_index] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 800M UL Amp On/Off: %u", index_device, swap8);
            break;

        case SAU_MAIN_BAND_800M_Uplink_Sleep_Level:
            if (sb_index >= MAX_SB) break;
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].ul_sleep_level[1] = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 800M UL Sleep Level: %d",
                     index_device, (int16_t)swap16);
            break;

        case SAU_MAIN_BAND_800M_Uplink_Sleep_On_Off:
            if (sb_index >= MAX_SB) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].ul_sleep_onoff[1] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 800M UL Sleep On/Off: %u", index_device, swap8);
            break;

        case SAU_MAIN_BAND_800M_Uplink_Shutdown:
            if (sb_index >= MAX_SB) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].shutdown_on_off[1] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 800M Shutdown: %u", index_device, swap8);
            break;

        case SAU_MAIN_BAND_800M_Downlink_SYS_ATT_DL_ATT2:
            if (sb_index >= MAX_SB) break;
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].dl_att2[1][sb_index] = swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 800M DL ATT2: %u", index_device, swap16);
            break;

        case SAU_MAIN_BAND_800M_Downlink_ALC_Level:
            if (sb_index >= MAX_SB) break;
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].dl_alc_level[1][sb_index] = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 800M DL ALC Level: %d",
                     index_device, (int16_t)swap16);
            break;

        case SAU_MAIN_BAND_800M_Downlink_ALC_Offset:
            if (sb_index >= MAX_SB) break;
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].dl_alc_offset[1][sb_index] = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 800M DL ALC Offset: %d",
                     index_device, (int16_t)swap16);
            break;

        case SAU_MAIN_BAND_800M_Downlink_ALC_On_Off:
            if (sb_index >= MAX_SB) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].dl_alc_on_off[1] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 800M DL ALC On/Off: %u", index_device, swap8);
            break;

        case SAU_MAIN_BAND_800M_Downlink_Path_On_Off:
            if (sb_index >= MAX_SB) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].dl_path_on_off[1][sb_index] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 800M DL Path On/Off: %u", index_device, swap8);
            break;

        case SAU_MAIN_BAND_800M_Downlink_PAM_On_Off_DL_Amp:
            if (sb_index >= MAX_SB) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].dl_amp_on_off[1][sb_index] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 800M DL PAM On/Off: %u", index_device, swap8);
            break;

        case SAU_MAIN_BAND_800M_Downlink_Location:
            if (sb_index >= MAX_SB) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->band_info[index_device].mno_location[1][sb_index] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 800M Location: %u", index_device, swap8);
            break;

        case SAU_MAIN_BAND_800M_Downlink_BW:
            if (sb_index >= MAX_SB) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->band_info[index_device].bw_rbs[1][sb_index] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 800M BW: %u", index_device, swap8);
            break;


        /* ==================== 1.9G / 1700M ==================== */

        case SAU_MAIN_BAND_1_9G_1700M_Uplink_SYS_ATT_UL_ATT:
            if (sb_index >= MAX_SB) break;
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].ul_att[2][sb_index] = swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 1700M UL ATT: %u", index_device, swap16);
            break;

        case SAU_MAIN_BAND_1_9G_1700M_Uplink_ALC_Level:
            if (sb_index >= MAX_SB) break;
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].ul_alc_level[2][sb_index] = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 1700M UL ALC Level: %d",
                     index_device, (int16_t)swap16);
            break;

        case SAU_MAIN_BAND_1_9G_1700M_Uplink_ALC_Offset:
            if (sb_index >= MAX_SB) break;
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].ul_alc_offset[2][sb_index] = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 1700M UL ALC Offset: %d",
                     index_device, (int16_t)swap16);
            break;

        case SAU_MAIN_BAND_1_9G_1700M_Uplink_ALC_On_Off:
            if (sb_index >= MAX_SB) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].ul_alc_on_off[2] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 1700M UL ALC On/Off: %u", index_device, swap8);
            break;

        case SAU_MAIN_BAND_1_9G_1700M_Uplink_AGC_On_Off:
            if (sb_index >= MAX_SB) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].ul_agc_on_off[2][sb_index] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 1700M UL AGC On/Off: %u", index_device, swap8);
            break;

        case SAU_MAIN_BAND_1_9G_1700M_Uplink_AGC_Offset:
            if (sb_index >= MAX_SB) break;
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].ul_agc_offset[2][sb_index] = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 1700M UL AGC Offset: %d",
                     index_device, (int16_t)swap16);
            break;

        case SAU_MAIN_BAND_1_9G_1700M_Uplink_PAM_On_Off:
            if (sb_index >= MAX_SB) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].ul_pam_on_off[2][sb_index] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 1700M UL PAM On/Off: %u", index_device, swap8);
            break;

        case SAU_MAIN_BAND_1_9G_1700M_Uplink_Amp_On_Off:
            if (sb_index >= MAX_SB) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].ul_amp_on_off[2][sb_index] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 1700M UL Amp On/Off: %u", index_device, swap8);
            break;

        case SAU_MAIN_BAND_1_9G_1700M_Uplink_Sleep_Level:
            if (sb_index >= MAX_SB) break;
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].ul_sleep_level[2] = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 1700M UL Sleep Level: %d",
                     index_device, (int16_t)swap16);
            break;

        case SAU_MAIN_BAND_1_9G_1700M_Uplink_Sleep_On_Off:
            if (sb_index >= MAX_SB) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].ul_sleep_onoff[2] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 1700M UL Sleep On/Off: %u", index_device, swap8);
            break;

        case SAU_MAIN_BAND_1_9G_1700M_Uplink_Shutdown:
            if (sb_index >= MAX_SB) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].shutdown_on_off[2] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 1700M Shutdown: %u", index_device, swap8);
            break;

        case SAU_MAIN_BAND_1_9G_1700M_Downlink_SYS_ATT_DL_ATT2:
            if (sb_index >= MAX_SB) break;
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].dl_att2[2][sb_index] = swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 1700M DL ATT2: %u", index_device, swap16);
            break;

        case SAU_MAIN_BAND_1_9G_1700M_Downlink_ALC_Level:
            if (sb_index >= MAX_SB) break;
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].dl_alc_level[2][sb_index] = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 1700M DL ALC Level: %d",
                     index_device, (int16_t)swap16);
            break;

        case SAU_MAIN_BAND_1_9G_1700M_Downlink_ALC_Offset:
            if (sb_index >= MAX_SB) break;
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].dl_alc_offset[2][sb_index] = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 1700M DL ALC Offset: %d",
                     index_device, (int16_t)swap16);
            break;

        case SAU_MAIN_BAND_1_9G_1700M_Downlink_ALC_On_Off:
            if (sb_index >= MAX_SB) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].dl_alc_on_off[2] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 1700M DL ALC On/Off: %u", index_device, swap8);
            break;

        case SAU_MAIN_BAND_1_9G_1700M_Downlink_Path_On_Off:
            if (sb_index >= MAX_SB) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].dl_path_on_off[2][sb_index] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 1700M DL Path On/Off: %u", index_device, swap8);
            break;

        case SAU_MAIN_BAND_1_9G_1700M_Downlink_PAM_On_Off_DL_Amp:
            if (sb_index >= MAX_SB) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].dl_amp_on_off[2][sb_index] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 1700M DL PAM On/Off: %u", index_device, swap8);
            break;

        case SAU_MAIN_BAND_1_9G_1700M_Downlink_Location:
            if (sb_index >= MAX_SB) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->band_info[index_device].mno_location[2][sb_index] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 1700M Location: %u", index_device, swap8);
            break;

        case SAU_MAIN_BAND_1_9G_1700M_Downlink_BW:
            if (sb_index >= MAX_SB) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->band_info[index_device].bw_rbs[2][sb_index] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 1700M BW: %u", index_device, swap8);
            break;


        /* ==================== 2.1G / 2100M ==================== */

        case SAU_MAIN_BAND_2_1G_2100M_Uplink_SYS_ATT_UL_ATT:
            if (sb_index >= MAX_SB) break;
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].ul_att[3][sb_index] = swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 2100M UL ATT: %u", index_device, swap16);
            break;

        case SAU_MAIN_BAND_2_1G_2100M_Uplink_ALC_Level:
            if (sb_index >= MAX_SB) break;
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].ul_alc_level[3][sb_index] = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 2100M UL ALC Level: %d",
                     index_device, (int16_t)swap16);
            break;

        case SAU_MAIN_BAND_2_1G_2100M_Uplink_ALC_Offset:
            if (sb_index >= MAX_SB) break;
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].ul_alc_offset[3][sb_index] = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 2100M UL ALC Offset: %d",
                     index_device, (int16_t)swap16);
            break;

        case SAU_MAIN_BAND_2_1G_2100M_Uplink_ALC_On_Off:
            if (sb_index >= MAX_SB) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].ul_alc_on_off[3] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 2100M UL ALC On/Off: %u", index_device, swap8);
            break;

        case SAU_MAIN_BAND_2_1G_2100M_Uplink_AGC_On_Off:
            if (sb_index >= MAX_SB) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].ul_agc_on_off[3][sb_index] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 2100M UL AGC On/Off: %u", index_device, swap8);
            break;

        case SAU_MAIN_BAND_2_1G_2100M_Uplink_AGC_Offset:
            if (sb_index >= MAX_SB) break;
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].ul_agc_offset[3][sb_index] = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 2100M UL AGC Offset: %d",
                     index_device, (int16_t)swap16);
            break;

        case SAU_MAIN_BAND_2_1G_2100M_Uplink_PAM_On_Off:
            if (sb_index >= MAX_SB) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].ul_pam_on_off[3][sb_index] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 2100M UL PAM On/Off: %u", index_device, swap8);
            break;

        case SAU_MAIN_BAND_2_1G_2100M_Uplink_Amp_On_Off:
            if (sb_index >= MAX_SB) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].ul_amp_on_off[3][sb_index] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 2100M UL Amp On/Off: %u", index_device, swap8);
            break;

        case SAU_MAIN_BAND_2_1G_2100M_Uplink_Sleep_Level:
            if (sb_index >= MAX_SB) break;
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].ul_sleep_level[3] = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 2100M UL Sleep Level: %d",
                     index_device, (int16_t)swap16);
            break;

        case SAU_MAIN_BAND_2_1G_2100M_Uplink_Sleep_On_Off:
            if (sb_index >= MAX_SB) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].ul_sleep_onoff[3] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 2100M UL Sleep On/Off: %u", index_device, swap8);
            break;

        case SAU_MAIN_BAND_2_1G_2100M_Uplink_Shutdown:
            if (sb_index >= MAX_SB) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].shutdown_on_off[3] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 2100M Shutdown: %u", index_device, swap8);
            break;

        case SAU_MAIN_BAND_2_1G_2100M_Downlink_SYS_ATT_DL_ATT2:
            if (sb_index >= MAX_SB) break;
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].dl_att2[3][sb_index] = swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 2100M DL ATT2: %u", index_device, swap16);
            break;

        case SAU_MAIN_BAND_2_1G_2100M_Downlink_ALC_Level:
            if (sb_index >= MAX_SB) break;
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].dl_alc_level[3][sb_index] = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 2100M DL ALC Level: %d",
                     index_device, (int16_t)swap16);
            break;

        case SAU_MAIN_BAND_2_1G_2100M_Downlink_ALC_Offset:
            if (sb_index >= MAX_SB) break;
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].dl_alc_offset[3][sb_index] = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 2100M DL ALC Offset: %d",
                     index_device, (int16_t)swap16);
            break;

        case SAU_MAIN_BAND_2_1G_2100M_Downlink_ALC_On_Off:
            if (sb_index >= MAX_SB) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].dl_alc_on_off[3] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 2100M DL ALC On/Off: %u", index_device, swap8);
            break;

        case SAU_MAIN_BAND_2_1G_2100M_Downlink_Path_On_Off:
            if (sb_index >= MAX_SB) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].dl_path_on_off[3][sb_index] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 2100M DL Path On/Off: %u", index_device, swap8);
            break;

        case SAU_MAIN_BAND_2_1G_2100M_Downlink_PAM_On_Off_DL_Amp:
            if (sb_index >= MAX_SB) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].dl_amp_on_off[3][sb_index] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 2100M DL PAM On/Off: %u", index_device, swap8);
            break;

        case SAU_MAIN_BAND_2_1G_2100M_Downlink_Location:
            if (sb_index >= MAX_SB) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->band_info[index_device].mno_location[3][sb_index] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 2100M Location: %u", index_device, swap8);
            break;

        case SAU_MAIN_BAND_2_1G_2100M_Downlink_BW:
            if (sb_index >= MAX_SB) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->band_info[index_device].bw_rbs[3][sb_index] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] 2100M BW: %u", index_device, swap8);
            break;


        /* ==================== PVT ==================== */

        case SAU_MAIN_DL_Path_PVT:
            band_index = sb_index;
            if (band_index >= MAX_BAND) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].dl_path_on_off[band_index][3] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] DL Path PVT: %u", index_device, swap8);
            break;

        case SAU_MAIN_DL_PAM_PVT:
            band_index = sb_index;
            if (band_index >= MAX_BAND) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].dl_amp_on_off[band_index][3] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] DL PAM PVT: %u", index_device, swap8);
            break;

        case SAU_MAIN_UL_PAM_PVT:
            band_index = sb_index;
            if (band_index >= MAX_BAND) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].ul_pam_on_off[band_index][3] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] UL PAM PVT: %u", index_device, swap8);
            break;

        case SAU_MAIN_UL_Amp_PVT:
            band_index = sb_index;
            if (band_index >= MAX_BAND) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[index_device].ul_amp_on_off[band_index][3] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "SAU[%u] UL Amp PVT: %u", index_device, swap8);
            break;

        default:
            break;
    }

    /* Write Web Control Log */
    if (buff_log[0] != '\0')
    {
        fp = fopen(dirlog_control, "a");
        if (fp == NULL)
        {
            perror("Cannot open WebControl.log");
            return;
        }

        fprintf(fp, "%s\n", buff_log);
        fclose(fp);
    }
}


void Sau_Control(char *buf, unsigned int leng)
{
	unsigned char	id;
	id = buf[1];

	switch (id)
	{
		case MAIN_CONTROL_SAU:
			MainCtrl_Sau(buf, leng);
			break;

		default :
			break;

	}
}


void Rfi_Ctrl_Dau(char *buf, unsigned int leng)
{
    unsigned int len = 0;
    unsigned short swap16;
    unsigned char swap8;
    unsigned char index_device;
    unsigned short index_item;
    char buff_log[128] = {0};
    FILE *fp;

    dau_struct *prpt;

    if (buf == NULL || leng < 5)
        return;

    prpt = getRptDev_Dau();
    if (prpt == NULL)
        return;

    /* 1Byte : ID Main */
    len += 1;

    /* 1Byte : ID Sub */
    len += 1;

    /* 1Byte : Index device */
    index_device = buf[len];
    len += 1;

    /* 2Byte : Index Item */
    index_item = (unsigned char)buf[len];
    len += 2;

    if (index_device >= MAX_DAU)
        return;

    switch (index_item)
    {
        /* ==================== 700M ==================== */

        case DAU_700M_SYS_ATT_DL:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].dl_att[BAND0] = swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] 700M DL System ATT: %u",
                     index_device, swap16);
            break;

        case DAU_700M_SYS_ATT_UL:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].ul_att[BAND0] = swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] 700M UL System ATT: %u",
                     index_device, swap16);
            break;

        case DAU_700M_ALC_LEVEL_DL:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].dl_alc_level[BAND0] = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] 700M DL ALC Level: %d",
                     index_device, (int16_t)swap16);
            break;

        case DAU_700M_ALC_OFFSET_DL:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].dl_alc_offset[BAND0] = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] 700M DL ALC Offset: %d",
                     index_device, (int16_t)swap16);
            break;

        case DAU_700M_ALC_ON_OFF_DL:
            if (len + 1 > leng) break;
            memcpy(&swap8, &buf[len], 1);
            prpt->controls[index_device].dl_alc_on_off[BAND0] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] 700M DL ALC: %s",
                     index_device, swap8 ? "ON" : "OFF");
            break;

        case DAU_700M_AMP_ON_OFF_UL:
            if (len + 1 > leng) break;
            memcpy(&swap8, &buf[len], 1);
            prpt->controls[index_device].ul_amp_on_off[BAND0] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] 700M UL AMP: %s",
                     index_device, swap8 ? "ON" : "OFF");
            break;


        /* ==================== 800M ==================== */

        case DAU_800M_SYS_ATT_DL:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].dl_att[BAND1] = swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] 800M DL System ATT: %u",
                     index_device, swap16);
            break;

        case DAU_800M_SYS_ATT_UL:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].ul_att[BAND1] = swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] 800M UL System ATT: %u",
                     index_device, swap16);
            break;

        case DAU_800M_ALC_LEVEL_DL:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].dl_alc_level[BAND1] = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] 800M DL ALC Level: %d",
                     index_device, (int16_t)swap16);
            break;

        case DAU_800M_ALC_OFFSET_DL:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].dl_alc_offset[BAND1] = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] 800M DL ALC Offset: %d",
                     index_device, (int16_t)swap16);
            break;

        case DAU_800M_ALC_ON_OFF_DL:
            if (len + 1 > leng) break;
            memcpy(&swap8, &buf[len], 1);
            prpt->controls[index_device].dl_alc_on_off[BAND1] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] 800M DL ALC: %s",
                     index_device, swap8 ? "ON" : "OFF");
            break;

        case DAU_800M_AMP_ON_OFF_UL:
            if (len + 1 > leng) break;
            memcpy(&swap8, &buf[len], 1);
            prpt->controls[index_device].ul_amp_on_off[BAND1] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] 800M UL AMP: %s",
                     index_device, swap8 ? "ON" : "OFF");
            break;


        /* ==================== 1900M ==================== */

        case DAU_1900M_SYS_ATT_DL:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].dl_att[BAND2] = swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] 1900M DL System ATT: %u",
                     index_device, swap16);
            break;

        case DAU_1900M_SYS_ATT_UL:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].ul_att[BAND2] = swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] 1900M UL System ATT: %u",
                     index_device, swap16);
            break;

        case DAU_1900M_ALC_LEVEL_DL:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].dl_alc_level[BAND2] = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] 1900M DL ALC Level: %d",
                     index_device, (int16_t)swap16);
            break;

        case DAU_1900M_ALC_OFFSET_DL:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].dl_alc_offset[BAND2] = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] 1900M DL ALC Offset: %d",
                     index_device, (int16_t)swap16);
            break;

        case DAU_1900M_ALC_ON_OFF_DL:
            if (len + 1 > leng) break;
            memcpy(&swap8, &buf[len], 1);
            prpt->controls[index_device].dl_alc_on_off[BAND2] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] 1900M DL ALC: %s",
                     index_device, swap8 ? "ON" : "OFF");
            break;

        case DAU_1900M_AMP_ON_OFF_UL:
            if (len + 1 > leng) break;
            memcpy(&swap8, &buf[len], 1);
            prpt->controls[index_device].ul_amp_on_off[BAND2] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] 1900M UL AMP: %s",
                     index_device, swap8 ? "ON" : "OFF");
            break;


        /* ==================== 2100M ==================== */

        case DAU_2100M_SYS_ATT_DL:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].dl_att[BAND3] = swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] 2100M DL System ATT: %u",
                     index_device, swap16);
            break;

        case DAU_2100M_SYS_ATT_UL:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].ul_att[BAND3] = swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] 2100M UL System ATT: %u",
                     index_device, swap16);
            break;

        case DAU_2100M_ALC_LEVEL_DL:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].dl_alc_level[BAND3] = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] 2100M DL ALC Level: %d",
                     index_device, (int16_t)swap16);
            break;

        case DAU_2100M_ALC_OFFSET_DL:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].dl_alc_offset[BAND3] = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] 2100M DL ALC Offset: %d",
                     index_device, (int16_t)swap16);
            break;

        case DAU_2100M_ALC_ON_OFF_DL:
            if (len + 1 > leng) break;
            memcpy(&swap8, &buf[len], 1);
            prpt->controls[index_device].dl_alc_on_off[BAND3] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] 2100M DL ALC: %s",
                     index_device, swap8 ? "ON" : "OFF");
            break;

        default:
            break;
    }

    /* Write Web Control Log */
    if (buff_log[0] != '\0')
    {
        fp = fopen(dirlog_control, "a");
        if (fp == NULL)
        {
            perror("Cannot open WebControl.log");
            return;
        }

        fprintf(fp, "%s\n", buff_log);
        fclose(fp);
    }
}


void Config_Ctrl_Dau(char *buf, unsigned int leng)
{
    unsigned int len = 0;
    unsigned short swap16;
    unsigned char swap8;
    unsigned char index_device;
    unsigned short index_item;
    char buff_log[128] = {0};
    FILE *fp;

    dau_struct *prpt;

    if (buf == NULL || leng < 5)
        return;

    prpt = getRptDev_Dau();
    if (prpt == NULL)
        return;

    /* 1Byte : ID Main */
    len += 1;

    /* 1Byte : ID Sub */
    len += 1;

    /* 1Byte : Index device */
    index_device = buf[len];
    len += 1;

    /* 2Byte : Index Item */
    index_item = (unsigned char)buf[len];
    len += 2;

    if (index_device >= MAX_DAU)
        return;

    switch (index_item)
    {
        /* ==================== DAU Common ==================== */

        case DAU_SERIAL:
            if (len + sizeof(prpt->controls[index_device].serial_number_sn) > leng)
                break;

            memcpy(prpt->controls[index_device].serial_number_sn,
                   &buf[len],
                   sizeof(prpt->controls[index_device].serial_number_sn));

            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] Serial Number: %.20s",
                     index_device,
                     prpt->controls[index_device].serial_number_sn);
            break;

        case DAU_TEMPERATIRE:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].temperature = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] Temperature: %d",
                     index_device, (int16_t)swap16);
            break;

        case DAU_BOOT_INIT:
            if (len + 1 > leng) break;
            memcpy(&swap8, &buf[len], 1);
            prpt->controls[index_device].boot_initialization = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] Boot Initialization: %u",
                     index_device, swap8);
            break;

        case DAU_TEMP_OFFSET:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].temp_offset = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] Temperature Offset: %d",
                     index_device, (int16_t)swap16);
            break;

        case DAU_LED_TEST:
            if (len + 1 > leng) break;
            memcpy(&swap8, &buf[len], 1);
            prpt->controls[index_device].led_test = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] LED Test: %u",
                     index_device, swap8);
            break;


        /* ==================== 700M ==================== */

        case DAU_700M_DL_ATT_OFFSET:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].dl_att_offset[BAND0] = swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] 700M DL ATT Offset: %u",
                     index_device, swap16);
            break;

        case DAU_700M_UL_ATT_OFFSET:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].ul_att_offset[BAND0] = swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] 700M UL ATT Offset: %u",
                     index_device, swap16);
            break;

        case DAU_700M_DL_TEMP_ATT:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].dl_temp_att[BAND0] = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] 700M DL Temperature ATT: %d",
                     index_device, (int16_t)swap16);
            break;

        case DAU_700M_UL_TEMP_ATT:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].ul_temp_att[BAND0] = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] 700M UL Temperature ATT: %d",
                     index_device, (int16_t)swap16);
            break;


        /* ==================== 800M ==================== */

        case DAU_800M_DL_ATT_OFFSET:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].dl_att_offset[BAND1] = swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] 800M DL ATT Offset: %u",
                     index_device, swap16);
            break;

        case DAU_800M_UL_ATT_OFFSET:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].ul_att_offset[BAND1] = swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] 800M UL ATT Offset: %u",
                     index_device, swap16);
            break;

        case DAU_800M_DL_TEMP_ATT:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].dl_temp_att[BAND1] = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] 800M DL Temperature ATT: %d",
                     index_device, (int16_t)swap16);
            break;

        case DAU_800M_UL_TEMP_ATT:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].ul_temp_att[BAND1] = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] 800M UL Temperature ATT: %d",
                     index_device, (int16_t)swap16);
            break;


        /* ==================== 1900M ==================== */

        case DAU_1900M_DL_ATT_OFFSET:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].dl_att_offset[BAND2] = swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] 1900M DL ATT Offset: %u",
                     index_device, swap16);
            break;

        case DAU_1900M_UL_ATT_OFFSET:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].ul_att_offset[BAND2] = swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] 1900M UL ATT Offset: %u",
                     index_device, swap16);
            break;

        case DAU_1900M_DL_TEMP_ATT:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].dl_temp_att[BAND2] = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] 1900M DL Temperature ATT: %d",
                     index_device, (int16_t)swap16);
            break;

        case DAU_1900M_UL_TEMP_ATT:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].ul_temp_att[BAND2] = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] 1900M UL Temperature ATT: %d",
                     index_device, (int16_t)swap16);
            break;


        /* ==================== 2100M ==================== */

        case DAU_2100M_DL_ATT_OFFSET:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].dl_att_offset[BAND3] = swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] 2100M DL ATT Offset: %u",
                     index_device, swap16);
            break;

        case DAU_2100M_UL_ATT_OFFSET:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].ul_att_offset[BAND3] = swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] 2100M UL ATT Offset: %u",
                     index_device, swap16);
            break;

        case DAU_2100M_DL_TEMP_ATT:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].dl_temp_att[BAND3] = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] 2100M DL Temperature ATT: %d",
                     index_device, (int16_t)swap16);
            break;

        case DAU_2100M_UL_TEMP_ATT:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].ul_temp_att[BAND3] = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] 2100M UL Temperature ATT: %d",
                     index_device, (int16_t)swap16);
            break;


        /* ==================== AGS ==================== */

        case DAU_LOW_AGS_ATT:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].dl_ags_low_att_ags_1_700_800_ags_atten = swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] Low AGS ATT: %u",
                     index_device, swap16);
            break;

        case DAU_HIGH_AGS_ATT:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].dl_ags_high_att_ags_2_ags_1_1900_2100_ags_atten = swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] High AGS ATT: %u",
                     index_device, swap16);
            break;


        /* ==================== Temperature Alarm ==================== */

        case DAU_TEMP_HIGH:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].temp_high = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] Temperature High: %d",
                     index_device, (int16_t)swap16);
            break;

        case DAU_TEMPERATURE_ALARM:
            if (len + 1 > leng) break;
            memcpy(&swap8, &buf[len], 1);
            prpt->controls[index_device].high_temperature_alarm = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "DAU[%u] High Temperature Alarm: %s",
                     index_device, swap8 ? "ON" : "OFF");
            break;

        default:
            break;
    }

    /* Write Web Control Log */
    if (buff_log[0] != '\0')
    {
        fp = fopen(dirlog_control, "a");
        if (fp == NULL)
        {
            perror("Cannot open WebControl.log");
            return;
        }

        fprintf(fp, "%s\n", buff_log);
        fclose(fp);
    }
}


void Dau_Control(char *buf, unsigned int leng)
{
	unsigned char	id;
	id = buf[1];

	switch (id)
	{
		case RFI_CONTROL_DAU:
			Rfi_Ctrl_Dau(buf, leng);
			break;

		case CONFIG_CONTROL_DAU:
			Config_Ctrl_Dau(buf, leng);
			break;

		default :
			break;

	}
}

/*
 * MU Main / Common Control
 *
 * Packet layout:
 *   1 Byte : ID Main
 *   1 Byte : ID Sub
 *   1 Byte : Index Device (MU index: 0..MAX_MU-1)
 *   2 Byte : Index Item
 *   N Byte : Value
 */
void MainCtrl_Mu(char *buf, unsigned int leng)
{
    unsigned int len = 0;
    unsigned char index_device;
    unsigned char swap8;
    unsigned short index_item;
    char buff_log[128] = {0};
    FILE *fp;
    mu_struct *prpt;

    if (buf == NULL || leng < 5)
        return;

    prpt = getRptDev_Mu();
    if (prpt == NULL)
        return;

    /* 1Byte : ID Main */
    len += 1;

    /* 1Byte : ID Sub */
    len += 1;

    /* 1Byte : Index device */
    index_device = (unsigned char)buf[len];
    len += 1;

    /* 2Byte : Index Item */
    index_item = (unsigned char)buf[len];
    len += 2;

    if (index_device >= MAX_MU)
        return;

    switch (index_item)
    {
        case MU_MAIN_BR1_On_Off:
            if (len + 1 > leng) break;
            memcpy(&swap8, &buf[len], 1);
            prpt->controls[index_device].br1_onoff = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "MU[%u] BR1 Status: %s",
                     index_device, swap8 ? "ON" : "OFF");
            break;

        case MU_MAIN_BR2_On_Off:
            if (len + 1 > leng) break;
            memcpy(&swap8, &buf[len], 1);
            prpt->controls[index_device].br2_onoff = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "MU[%u] BR2 Status: %s",
                     index_device, swap8 ? "ON" : "OFF");
            break;

        case MU_MAIN_BR3_On_Off:
            if (len + 1 > leng) break;
            memcpy(&swap8, &buf[len], 1);
            prpt->controls[index_device].br3_onoff = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "MU[%u] BR3 Status: %s",
                     index_device, swap8 ? "ON" : "OFF");
            break;

        case MU_MAIN_BR4_On_Off:
            if (len + 1 > leng) break;
            memcpy(&swap8, &buf[len], 1);
            prpt->controls[index_device].br4_onoff = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "MU[%u] BR4 Status: %s",
                     index_device, swap8 ? "ON" : "OFF");
            break;

        default:
            break;
    }

    /* Write Web Control Log */
    if (buff_log[0] != '\0')
    {
        fp = fopen(dirlog_control, "a");
        if (fp == NULL)
        {
            perror("Cannot open WebControl.log");
            return;
        }

        fprintf(fp, "%s\n", buff_log);
        fclose(fp);
    }
}


/*
 * MU Main / Offset Control
 *
 * Packet layout:
 *   1 Byte : ID Main
 *   1 Byte : ID Sub
 *   1 Byte : Index Device (MU index: 0..MAX_MU-1)
 *   2 Byte : Index Item
 *   N Byte : Value
 */
void OffsetCtrl_Mu(char *buf, unsigned int leng)
{
    unsigned int len = 0;
    unsigned short swap16;
    unsigned char swap8;
    unsigned char index_device;
    unsigned short index_item;
    char buff_log[128] = {0};
    FILE *fp;
    mu_struct *prpt;

    if (buf == NULL || leng < 5)
        return;

    prpt = getRptDev_Mu();
    if (prpt == NULL)
        return;

    /* 1Byte : ID Main */
    len += 1;

    /* 1Byte : ID Sub */
    len += 1;

    /* 1Byte : Index device */
    index_device = (unsigned char)buf[len];
    len += 1;

    /* 2Byte : Index Item */
    index_item = (unsigned char)buf[len];
    len += 2;

    if (index_device >= MAX_MU)
        return;

    switch (index_item)
    {
        case MU_OFFSET_TR_PWM:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].tr_pwm = swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "MU[%u] TR PWM: %u", index_device, swap16);
            break;

        case MU_OFFSET_IR_PWM_BR1:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].ir_pwm_br1 = swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "MU[%u] IR PWM BR1: %u", index_device, swap16);
            break;

        case MU_OFFSET_IR_PWM_BR2:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].ir_pwm_br2 = swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "MU[%u] IR PWM BR2: %u", index_device, swap16);
            break;

        case MU_OFFSET_IR_PWM_BR3:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].ir_pwm_br3 = swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "MU[%u] IR PWM BR3: %u", index_device, swap16);
            break;

        case MU_OFFSET_IR_PWM_BR4:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].ir_pwm_br4 = swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "MU[%u] IR PWM BR4: %u", index_device, swap16);
            break;

        case MU_OFFSET_Alarm_Duration:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].alarm_duration = swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "MU[%u] Alarm Duration: %u", index_device, swap16);
            break;

        case MU_OFFSET_Temperature:
            if (len + 2 > leng) break;
            memcpy(prpt->controls[index_device].temperature, &buf[len], 2);
            memcpy(&swap16, &buf[len], 2);
            snprintf(buff_log, sizeof(buff_log),
                     "MU[%u] Temperature: %u", index_device, swap16);
            break;

        case MU_OFFSET_Temperature_Offset:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].temp_offset = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "MU[%u] Temperature Offset: %d",
                     index_device, (int16_t)swap16);
            break;

        case MU_OFFSET_Temperature_High:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[index_device].temp_high = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "MU[%u] Temperature High: %d",
                     index_device, (int16_t)swap16);
            break;

        case MU_OFFSET_LED_Test:
            if (len + 1 > leng) break;
            memcpy(&swap8, &buf[len], 1);
            prpt->controls[index_device].led_test = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "MU[%u] LED Test: %s",
                     index_device, swap8 ? "ON" : "OFF");
            break;

        /* Read-only items are intentionally not handled here. */

        default:
            break;
    }

    /* Write Web Control Log */
    if (buff_log[0] != '\0')
    {
        fp = fopen(dirlog_control, "a");
        if (fp == NULL)
        {
            perror("Cannot open WebControl.log");
            return;
        }

        fprintf(fp, "%s\n", buff_log);
        fclose(fp);
    }
}


void Mu_Control(char *buf, unsigned int leng)
{
    unsigned char id;

    if (buf == NULL || leng < 2)
        return;

    id = (unsigned char)buf[1];

    switch (id)
    {
        case MAIN_CONTROL_MU:
            MainCtrl_Mu(buf, leng);
            break;

        case OFFSET_CONTROL_MU:
            OffsetCtrl_Mu(buf, leng);
            break;

        default:
            break;
    }
}

/*
 * Convert the WebUI RU sequence (0..79) to Shared Memory indices.
 * RU sequence = mu_index * MAX_RU_PER_MU + ru_index.
 */
static int getRuIndex(unsigned char ru_sequence,
                      unsigned int *mu_index,
                      unsigned int *ru_index)
{
    if (mu_index == NULL || ru_index == NULL)
        return -1;

    if (ru_sequence >= (MAX_MU * MAX_RU_PER_MU))
        return -1;

    *mu_index = ru_sequence / MAX_RU_PER_MU;
    *ru_index = ru_sequence % MAX_RU_PER_MU;

    return 0;
}


/*
 * RU Main / Common Control
 *
 * Packet layout follows the existing SAU band-card packet:
 *   ID Main, ID Sub, RU sequence, Band index, Index Item (2 bytes), Value
 *
 * RU sequence 0..79 is converted to controls[mu_index][ru_index].
 */
void MainCtrl_Ru(char *buf, unsigned int leng)
{
    unsigned int len = 0;
    unsigned int mu_index;
    unsigned int ru_index;
    unsigned char ru_sequence;
    unsigned char band_index;
    unsigned char swap8;
    unsigned short swap16;
    unsigned short index_item;
    char buff_log[160] = {0};
    FILE *fp;
    ru_struct *prpt;

    if (buf == NULL || leng < 6)
        return;

    prpt = getRptDev_Ru();
    if (prpt == NULL)
        return;

    /* ID Main + ID Sub */
    len += 2;

    /* RU sequence (0..79) */
    ru_sequence = (unsigned char)buf[len++];
    if (getRuIndex(ru_sequence, &mu_index, &ru_index) != 0)
        return;

    /* Band index: 0=700M, 1=800M, 2=1.7G, 3=2.1G */
    band_index = (unsigned char)buf[len++];

    /* Index Item (2 bytes; follow existing SAU/DAU parser convention) */
    index_item = (unsigned char)buf[len];
    len += 2;

    switch (index_item)
    {
        case RU_MAIN_Serial_Number:
            if (len + sizeof(prpt->controls[mu_index][ru_index].serial_number_sn) > leng) break;
            memcpy(prpt->controls[mu_index][ru_index].serial_number_sn,
                   &buf[len],
                   sizeof(prpt->controls[mu_index][ru_index].serial_number_sn));
            snprintf(buff_log, sizeof(buff_log),
                     "RU[%u] Serial Number", ru_sequence);
            break;

        case RU_MAIN_Band_Use:
            if (band_index >= MAX_BAND) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[mu_index][ru_index].band_use[band_index] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "RU[%u] Band[%u] Use: %u",
                     ru_sequence, band_index, swap8);
            break;

        case RU_MAIN_DL_AMP_On_Off:
            if (band_index >= MAX_BAND) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[mu_index][ru_index].dl_amp_onoff[band_index] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "RU[%u] Band[%u] DL AMP: %s",
                     ru_sequence, band_index, swap8 ? "ON" : "OFF");
            break;

        case RU_MAIN_UL_AMP_On_Off:
            if (band_index >= MAX_BAND) break;
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[mu_index][ru_index].ul_amp_onoff[band_index] = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "RU[%u] Band[%u] UL AMP: %s",
                     ru_sequence, band_index, swap8 ? "ON" : "OFF");
            break;

        case RU_MAIN_Output_Power_Offset_Low:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[mu_index][ru_index].dl_output_power_offset_lowband = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "RU[%u] DL Output Power Offset Low: %d",
                     ru_sequence, (int16_t)swap16);
            break;

        case RU_MAIN_Output_Power_Offset_High:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[mu_index][ru_index].dl_output_power_offset_highband = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "RU[%u] DL Output Power Offset High: %d",
                     ru_sequence, (int16_t)swap16);
            break;

        case RU_MAIN_DL_Gain_Offset_Low:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[mu_index][ru_index].dl_att_gain_offset_lowband = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "RU[%u] DL Gain Offset Low: %d",
                     ru_sequence, (int16_t)swap16);
            break;

        case RU_MAIN_UL_Gain_Offset_High:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[mu_index][ru_index].ul_att_gain_offset_highband = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "RU[%u] UL Gain Offset High: %d",
                     ru_sequence, (int16_t)swap16);
            break;

        /* Remaining Common items are read-only. */
        default:
            break;
    }

    if (buff_log[0] != '\0')
    {
        fp = fopen(dirlog_control, "a");
        if (fp == NULL)
        {
            perror("Cannot open WebControl.log");
            return;
        }

        fprintf(fp, "%s\n", buff_log);
        fclose(fp);
    }
}


/*
 * RU Main / Offset Control
 *
 * The RU sequence and Band index header are parsed in the same way as
 * MainCtrl_Ru(). Band index is not used by the fixed Low/High parameters.
 */
void OffsetCtrl_Ru(char *buf, unsigned int leng)
{
    unsigned int len = 0;
    unsigned int mu_index;
    unsigned int ru_index;
    unsigned char ru_sequence;
    unsigned char band_index;
    unsigned char swap8;
    unsigned short swap16;
    unsigned short index_item;
    char buff_log[160] = {0};
    FILE *fp;
    ru_struct *prpt;

    if (buf == NULL || leng < 6)
        return;

    prpt = getRptDev_Ru();
    if (prpt == NULL)
        return;

    /* ID Main + ID Sub */
    len += 2;

    /* RU sequence (0..79) */
    ru_sequence = (unsigned char)buf[len++];
    if (getRuIndex(ru_sequence, &mu_index, &ru_index) != 0)
        return;

    /* Band index is present in the common packet header. */
    band_index = (unsigned char)buf[len++];
    (void)band_index;

    /* Index Item (2 bytes; follow existing SAU/DAU parser convention) */
    index_item = (unsigned char)buf[len];
    len += 2;

    switch (index_item)
    {
        case RU_OFFSET_TR_PWM:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            /* WebUI item is 2 bytes; use the first uint16_t slot. */
            prpt->controls[mu_index][ru_index].tr_pwm[0] = swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "RU[%u] TR PWM: %u", ru_sequence, swap16);
            break;

        case RU_OFFSET_IR_PWM:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            /* WebUI item is 2 bytes; use the first uint16_t slot. */
            prpt->controls[mu_index][ru_index].ir_pwm[0] = swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "RU[%u] IR PWM: %u", ru_sequence, swap16);
            break;

        case RU_OFFSET_Output_Power_Offset_Low:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[mu_index][ru_index].dl_output_power_offset_lowband = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "RU[%u] DL Output Power Offset Low: %d",
                     ru_sequence, (int16_t)swap16);
            break;

        case RU_OFFSET_Output_Power_Offset_High:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[mu_index][ru_index].dl_output_power_offset_highband = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "RU[%u] DL Output Power Offset High: %d",
                     ru_sequence, (int16_t)swap16);
            break;

        case RU_OFFSET_DL_Gain_Offset_Low:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[mu_index][ru_index].dl_att_gain_offset_lowband = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "RU[%u] DL Gain Offset Low: %d",
                     ru_sequence, (int16_t)swap16);
            break;

        case RU_OFFSET_UL_Gain_Offset_High:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[mu_index][ru_index].ul_att_gain_offset_highband = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "RU[%u] UL Gain Offset High: %d",
                     ru_sequence, (int16_t)swap16);
            break;

        case RU_OFFSET_Temperature_High:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[mu_index][ru_index].temp_high = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "RU[%u] Temperature High: %d",
                     ru_sequence, (int16_t)swap16);
            break;

        case RU_OFFSET_Temperature_Offset:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[mu_index][ru_index].temp_offset = (int16_t)swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "RU[%u] Temperature Offset: %d",
                     ru_sequence, (int16_t)swap16);
            break;

        case RU_OFFSET_Alarm_Duration:
            if (len + 2 > leng) break;
            memcpy(&swap16, &buf[len], 2);
            prpt->controls[mu_index][ru_index].alarm_duration = swap16;
            snprintf(buff_log, sizeof(buff_log),
                     "RU[%u] Alarm Duration: %u", ru_sequence, swap16);
            break;

        case RU_OFFSET_LED_Test:
            if (len + 1 > leng) break;
            swap8 = (unsigned char)buf[len];
            prpt->controls[mu_index][ru_index].led_test = swap8;
            snprintf(buff_log, sizeof(buff_log),
                     "RU[%u] LED Test: %s",
                     ru_sequence, swap8 ? "ON" : "OFF");
            break;

        /* Remaining Offset items are read-only. */
        default:
            break;
    }

    if (buff_log[0] != '\0')
    {
        fp = fopen(dirlog_control, "a");
        if (fp == NULL)
        {
            perror("Cannot open WebControl.log");
            return;
        }

        fprintf(fp, "%s\n", buff_log);
        fclose(fp);
    }
}


void Ru_Control(char *buf, unsigned int leng)
{
    unsigned char id;

    if (buf == NULL || leng < 2)
        return;

    id = (unsigned char)buf[1];

    switch (id)
    {
        case MAIN_CONTROL_RU:
            MainCtrl_Ru(buf, leng);
            break;

        case OFFSET_CONTROL_RU:
            OffsetCtrl_Ru(buf, leng);
            break;

        default:
            break;
    }
}


void messageProc(char *data, unsigned int length)
{
	int						len=0;
	char					tx_buf[1500];
	short					Band_sel=0;
	char					Id_Main;

	if (data == NULL) {
		return;
	}

	Id_Main = data[0];
	memset(tx_buf,0,1500);

	switch(Id_Main)
	{
		case SAU_COTRL_WEB : /*SAU control*/
			Sau_Control(data, length);

			len = StatAck_Web(tx_buf, Band_sel, ACK_PASS);
			sendPacket(tx_buf, len);

			break;

		case DAU_COTRL_WEB : /* DAU control */ 
			Dau_Control(data, length);

			len = StatAck_Web(tx_buf, Band_sel, ACK_PASS);
			sendPacket(tx_buf, len);

			break;

		case MU_COTRL_WEB :		/* MU control */
			Mu_Control(data, length);

			len = StatAck_Web(tx_buf, Band_sel, ACK_PASS);
			sendPacket(tx_buf, len);		
			break;

		case RU_COTRL_WEB :		/*RU control  */
			Ru_Control(data, length);

			len = StatAck_Web(tx_buf, Band_sel, ACK_PASS);
			sendPacket(tx_buf, len);		
			break;

		case FILE_DOWNLOAD_WEB :		/* Download Firmware*/		
			// saveRepeaterInfo(prpt);	 ///20251009
			DownloadCtrlReq_Web(data, length);
			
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

}	

#ifndef _WEBUDP_H
#define _WEBUDP_H

#define LOCAL_COMMUNITY_PORT			9001
#define BUFFER_SIZE						16384
#define MAIN_SYSTEM 					0x02


int openUDPSocket(void);
void *recvThread(void * arg);
void closeUDPSocket(void);
int sendPacket(void *data, unsigned int length);
void startRecvThread(void);

#define ACK_PASS            1
#define ACK_NOT             0


#define SAU_COTRL_WEB           0x01
#define DAU_COTRL_WEB           0x02
#define MU_COTRL_WEB            0x03
#define FILE_DOWNLOAD_WEB       0x04
#define RU_COTRL_WEB            0x05

typedef enum {
    Main_Ctrl = 1,
    Alarm_Ctrl
}SAU_CtrlReq;

typedef enum
{
    SAU_MAIN_Serial_Number = 1, /* Main row 6: Serial Number */
    SAU_MAIN_Topology = 2, /* Main row 9: Topology */
    SAU_MAIN_AGS = 3, /* Main row 10: AGS */
    SAU_MAIN_ISO = 4, /* Main row 11: ISO */
    SAU_MAIN_RU_Install = 5, /* Main row 12: RU Install */
    SAU_MAIN_PVT = 6, /* Main row 13: PVT */
    SAU_MAIN_CW = 7, /* Main row 14: CW */
    SAU_MAIN_Band_Scan_On_Off = 8, /* Main row 15: Band Scan On/Off */
    SAU_MAIN_Temp_High = 9, /* Main row 16: Temp High */
    SAU_MAIN_Alarm_Duration = 10, /* Main row 17: Alarm Duration */
    SAU_MAIN_BAND_700M_Uplink_SYS_ATT_UL_ATT = 11, /* Main row 22: 700M - Uplink - SYS ATT / UL ATT */
    SAU_MAIN_BAND_700M_Uplink_ALC_Level = 12, /* Main row 23: 700M - Uplink - ALC Level */
    SAU_MAIN_BAND_700M_Uplink_ALC_Offset = 13, /* Main row 24: 700M - Uplink - ALC Offset */
    SAU_MAIN_BAND_700M_Uplink_ALC_On_Off = 14, /* Main row 25: 700M - Uplink - ALC On/Off */
    SAU_MAIN_BAND_700M_Uplink_AGC_On_Off = 15, /* Main row 26: 700M - Uplink - AGC On/Off */
    SAU_MAIN_BAND_700M_Uplink_AGC_Offset = 16, /* Main row 27: 700M - Uplink - AGC Offset */
    SAU_MAIN_BAND_700M_Uplink_PAM_On_Off = 17, /* Main row 28: 700M - Uplink - PAM On/Off */
    SAU_MAIN_BAND_700M_Uplink_Amp_On_Off = 18, /* Main row 29: 700M - Uplink - Amp On/Off */
    SAU_MAIN_BAND_700M_Uplink_Sleep_Level = 19, /* Main row 30: 700M - Uplink - Sleep Level */
    SAU_MAIN_BAND_700M_Uplink_Sleep_On_Off = 20, /* Main row 31: 700M - Uplink - Sleep On/Off */
    SAU_MAIN_BAND_700M_Uplink_Shutdown = 21, /* Main row 32: 700M - Uplink - Shutdown */
    SAU_MAIN_BAND_700M_Downlink_SYS_ATT_DL_ATT2 = 22, /* Main row 36: 700M - Downlink - SYS ATT / DL ATT2 */
    SAU_MAIN_BAND_700M_Downlink_ALC_Level = 23, /* Main row 37: 700M - Downlink - ALC Level */
    SAU_MAIN_BAND_700M_Downlink_ALC_Offset = 24, /* Main row 38: 700M - Downlink - ALC Offset */
    SAU_MAIN_BAND_700M_Downlink_ALC_On_Off = 25, /* Main row 39: 700M - Downlink - ALC On/Off */
    SAU_MAIN_BAND_700M_Downlink_Path_On_Off = 26, /* Main row 40: 700M - Downlink - Path On/Off */
    SAU_MAIN_BAND_700M_Downlink_PAM_On_Off_DL_Amp = 27, /* Main row 41: 700M - Downlink - PAM On/Off (DL Amp) */
    SAU_MAIN_BAND_700M_Downlink_Isolation = 28, /* Main row 42: 700M - Downlink - Isolation */
    SAU_MAIN_BAND_700M_Downlink_Location = 29, /* Main row 43: 700M - Downlink - Location */
    SAU_MAIN_BAND_700M_Downlink_BW = 30, /* Main row 44: 700M - Downlink - BW */
    SAU_MAIN_BAND_800M_Uplink_SYS_ATT_UL_ATT = 31, /* Main row 48: 800M - Uplink - SYS ATT / UL ATT */
    SAU_MAIN_BAND_800M_Uplink_ALC_Level = 32, /* Main row 49: 800M - Uplink - ALC Level */
    SAU_MAIN_BAND_800M_Uplink_ALC_Offset = 33, /* Main row 50: 800M - Uplink - ALC Offset */
    SAU_MAIN_BAND_800M_Uplink_ALC_On_Off = 34, /* Main row 51: 800M - Uplink - ALC On/Off */
    SAU_MAIN_BAND_800M_Uplink_AGC_On_Off = 35, /* Main row 52: 800M - Uplink - AGC On/Off */
    SAU_MAIN_BAND_800M_Uplink_AGC_Offset = 36, /* Main row 53: 800M - Uplink - AGC Offset */
    SAU_MAIN_BAND_800M_Uplink_PAM_On_Off = 37, /* Main row 54: 800M - Uplink - PAM On/Off */
    SAU_MAIN_BAND_800M_Uplink_Amp_On_Off = 38, /* Main row 55: 800M - Uplink - Amp On/Off */
    SAU_MAIN_BAND_800M_Uplink_Sleep_Level = 39, /* Main row 56: 800M - Uplink - Sleep Level */
    SAU_MAIN_BAND_800M_Uplink_Sleep_On_Off = 40, /* Main row 57: 800M - Uplink - Sleep On/Off */
    SAU_MAIN_BAND_800M_Uplink_Shutdown = 41, /* Main row 58: 800M - Uplink - Shutdown */
    SAU_MAIN_BAND_800M_Downlink_SYS_ATT_DL_ATT2 = 42, /* Main row 62: 800M - Downlink - SYS ATT / DL ATT2 */
    SAU_MAIN_BAND_800M_Downlink_ALC_Level = 43, /* Main row 63: 800M - Downlink - ALC Level */
    SAU_MAIN_BAND_800M_Downlink_ALC_Offset = 44, /* Main row 64: 800M - Downlink - ALC Offset */
    SAU_MAIN_BAND_800M_Downlink_ALC_On_Off = 45, /* Main row 65: 800M - Downlink - ALC On/Off */
    SAU_MAIN_BAND_800M_Downlink_Path_On_Off = 46, /* Main row 66: 800M - Downlink - Path On/Off */
    SAU_MAIN_BAND_800M_Downlink_PAM_On_Off_DL_Amp = 47, /* Main row 67: 800M - Downlink - PAM On/Off (DL Amp) */
    SAU_MAIN_BAND_800M_Downlink_Location = 48, /* Main row 69: 800M - Downlink - Location */
    SAU_MAIN_BAND_800M_Downlink_BW = 49, /* Main row 70: 800M - Downlink - BW */
    SAU_MAIN_BAND_1_9G_1700M_Uplink_SYS_ATT_UL_ATT = 50, /* Main row 74: 1.9G (1700M) - Uplink - SYS ATT / UL ATT */
    SAU_MAIN_BAND_1_9G_1700M_Uplink_ALC_Level = 51, /* Main row 75: 1.9G (1700M) - Uplink - ALC Level */
    SAU_MAIN_BAND_1_9G_1700M_Uplink_ALC_Offset = 52, /* Main row 76: 1.9G (1700M) - Uplink - ALC Offset */
    SAU_MAIN_BAND_1_9G_1700M_Uplink_ALC_On_Off = 53, /* Main row 77: 1.9G (1700M) - Uplink - ALC On/Off */
    SAU_MAIN_BAND_1_9G_1700M_Uplink_AGC_On_Off = 54, /* Main row 78: 1.9G (1700M) - Uplink - AGC On/Off */
    SAU_MAIN_BAND_1_9G_1700M_Uplink_AGC_Offset = 55, /* Main row 79: 1.9G (1700M) - Uplink - AGC Offset */
    SAU_MAIN_BAND_1_9G_1700M_Uplink_PAM_On_Off = 56, /* Main row 80: 1.9G (1700M) - Uplink - PAM On/Off */
    SAU_MAIN_BAND_1_9G_1700M_Uplink_Amp_On_Off = 57, /* Main row 81: 1.9G (1700M) - Uplink - Amp On/Off */
    SAU_MAIN_BAND_1_9G_1700M_Uplink_Sleep_Level = 58, /* Main row 82: 1.9G (1700M) - Uplink - Sleep Level */
    SAU_MAIN_BAND_1_9G_1700M_Uplink_Sleep_On_Off = 59, /* Main row 83: 1.9G (1700M) - Uplink - Sleep On/Off */
    SAU_MAIN_BAND_1_9G_1700M_Uplink_Shutdown = 60, /* Main row 84: 1.9G (1700M) - Uplink - Shutdown */
    SAU_MAIN_BAND_1_9G_1700M_Downlink_SYS_ATT_DL_ATT2 = 61, /* Main row 88: 1.9G (1700M) - Downlink - SYS ATT / DL ATT2 */
    SAU_MAIN_BAND_1_9G_1700M_Downlink_ALC_Level = 62, /* Main row 89: 1.9G (1700M) - Downlink - ALC Level */
    SAU_MAIN_BAND_1_9G_1700M_Downlink_ALC_Offset = 63, /* Main row 90: 1.9G (1700M) - Downlink - ALC Offset */
    SAU_MAIN_BAND_1_9G_1700M_Downlink_ALC_On_Off = 64, /* Main row 91: 1.9G (1700M) - Downlink - ALC On/Off */
    SAU_MAIN_BAND_1_9G_1700M_Downlink_Path_On_Off = 65, /* Main row 92: 1.9G (1700M) - Downlink - Path On/Off */
    SAU_MAIN_BAND_1_9G_1700M_Downlink_PAM_On_Off_DL_Amp = 66, /* Main row 93: 1.9G (1700M) - Downlink - PAM On/Off (DL Amp) */
    SAU_MAIN_BAND_1_9G_1700M_Downlink_Location = 67, /* Main row 95: 1.9G (1700M) - Downlink - Location */
    SAU_MAIN_BAND_1_9G_1700M_Downlink_BW = 68, /* Main row 96: 1.9G (1700M) - Downlink - BW */
    SAU_MAIN_BAND_2_1G_2100M_Uplink_SYS_ATT_UL_ATT = 69, /* Main row 100: 2.1G (2100M) - Uplink - SYS ATT / UL ATT */
    SAU_MAIN_BAND_2_1G_2100M_Uplink_ALC_Level = 70, /* Main row 101: 2.1G (2100M) - Uplink - ALC Level */
    SAU_MAIN_BAND_2_1G_2100M_Uplink_ALC_Offset = 71, /* Main row 102: 2.1G (2100M) - Uplink - ALC Offset */
    SAU_MAIN_BAND_2_1G_2100M_Uplink_ALC_On_Off = 72, /* Main row 103: 2.1G (2100M) - Uplink - ALC On/Off */
    SAU_MAIN_BAND_2_1G_2100M_Uplink_AGC_On_Off = 73, /* Main row 104: 2.1G (2100M) - Uplink - AGC On/Off */
    SAU_MAIN_BAND_2_1G_2100M_Uplink_AGC_Offset = 74, /* Main row 105: 2.1G (2100M) - Uplink - AGC Offset */
    SAU_MAIN_BAND_2_1G_2100M_Uplink_PAM_On_Off = 75, /* Main row 106: 2.1G (2100M) - Uplink - PAM On/Off */
    SAU_MAIN_BAND_2_1G_2100M_Uplink_Amp_On_Off = 76, /* Main row 107: 2.1G (2100M) - Uplink - Amp On/Off */
    SAU_MAIN_BAND_2_1G_2100M_Uplink_Sleep_Level = 77, /* Main row 108: 2.1G (2100M) - Uplink - Sleep Level */
    SAU_MAIN_BAND_2_1G_2100M_Uplink_Sleep_On_Off = 78, /* Main row 109: 2.1G (2100M) - Uplink - Sleep On/Off */
    SAU_MAIN_BAND_2_1G_2100M_Uplink_Shutdown = 79, /* Main row 110: 2.1G (2100M) - Uplink - Shutdown */
    SAU_MAIN_BAND_2_1G_2100M_Downlink_SYS_ATT_DL_ATT2 = 80, /* Main row 114: 2.1G (2100M) - Downlink - SYS ATT / DL ATT2 */
    SAU_MAIN_BAND_2_1G_2100M_Downlink_ALC_Level = 81, /* Main row 115: 2.1G (2100M) - Downlink - ALC Level */
    SAU_MAIN_BAND_2_1G_2100M_Downlink_ALC_Offset = 82, /* Main row 116: 2.1G (2100M) - Downlink - ALC Offset */
    SAU_MAIN_BAND_2_1G_2100M_Downlink_ALC_On_Off = 83, /* Main row 117: 2.1G (2100M) - Downlink - ALC On/Off */
    SAU_MAIN_BAND_2_1G_2100M_Downlink_Path_On_Off = 84, /* Main row 118: 2.1G (2100M) - Downlink - Path On/Off */
    SAU_MAIN_BAND_2_1G_2100M_Downlink_PAM_On_Off_DL_Amp = 85, /* Main row 119: 2.1G (2100M) - Downlink - PAM On/Off (DL Amp) */
    SAU_MAIN_BAND_2_1G_2100M_Downlink_Location = 86, /* Main row 121: 2.1G (2100M) - Downlink - Location */
    SAU_MAIN_BAND_2_1G_2100M_Downlink_BW = 87, /* Main row 122: 2.1G (2100M) - Downlink - BW */
    SAU_MAIN_DL_Path_PVT = 88, /* Main row 123: DL Path - PVT */
    SAU_MAIN_DL_PAM_PVT = 89, /* Main row 124: DL PAM - PVT */
    SAU_MAIN_UL_PAM_PVT = 90, /* Main row 125: UL PAM - PVT */
    SAU_MAIN_UL_Amp_PVT = 91, /* Main row 126: UL Amp - PVT */
} Index_MainCtrlReq;


#endif
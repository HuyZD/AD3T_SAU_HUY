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


#define MAIN_CTRL_WEB           0x01
#define SYSTEM_CTRL_WEB         0x02
#define ALARM_CTRL_WEB          0x03
#define FILE_DOWNLOAD_WEB       0x04

typedef enum {
    Serial_Number = 1,
    DL_Gain_Set_800,
    DL_Gain_Set_1700,
    DL_Gain_Set_2000,
    DL_Output_Over_Level_800,
    DL_Output_Over_Level_1700,
    DL_Output_Over_Level_2000,
    Amp_On_Off_800,
    Amp_On_Off_1700,
    Amp_On_Off_2000,
    UL_Gain_SET_800,
    UL_Gain_SET_1700,
    UL_Gain_SET_2000,
    UL_Output_Over_Level_800,
    UL_Output_Over_Level_1700,
    UL_Output_Over_Level_2000,
    UL_Gain_offset_800,
    UL_Gain_offset_1700,
    UL_Gain_offset_2000,
    Repeater_Reset,
    Amp_Reset_800,
    Amp_Reset_1700,
    Amp_Reset_2000
}Index_MainCtrlReq;

typedef enum {
    DL_Input_Low_800  = 1,
    DL_Input_Low_1700,
    DL_Input_Low_2000,
    DL_Input_Over_800,
    DL_Input_Over_1700,
    DL_Input_Over_2000,
    DL_Output_Over_800,
    DL_Output_Over_1700,
    DL_Output_Over_2000,
    DL_ALC_800,
    DL_ALC_1700,
    DL_ALC_2000,
    Low_Isolation_800,
    Low_Isolation_1700,
    Low_Isolation_2000,
    Isolation_SD_800,
    Isolation_SD_1700,
    Isolation_SD_2000,
    Link_Balanced_800,
    Link_Balanced_1700,
    Link_Balanced_2000,
    UL_Input_Over_800,
    UL_Input_Over_1700,
    UL_Input_Over_2000,
    UL_ALC_800,
    UL_ALC_1700,
    UL_ALC_2000,
    UL_Output_Over_800,
    UL_Output_Over_1700,
    UL_Output_Over_2000,
    Auto_Filter_800,
    Auto_Filter_1700,
    Auto_Filter_2000,
    Filter_BW_800,
    Filter_BW_1700,
    Filter_BW_2000,
    HighTemperature,
    Alram_Duration,
    External_Alarm1,
    External_Alarm2,
    External_Alarm3,
    External_Alarm4,
    External_Alarm5,
    External_Alarm1_Name,
    External_Alarm2_Name,
    External_Alarm3_Name,
    External_Alarm4_Name,
    External_Alarm5_Name,
    APN_Address,
    APN_ID,
    APN_PW,
    EMS_1_IP,
    EMS_2_IP,
    Heartbeat_Time,
    Modem_Reset,
    Modem_Band,
    Reset_OperatingTime
}Index_SysCtrlReq;


typedef enum {
    A_DL_Input_Low_800  = 1,
    A_DL_Input_Low_1700,
    A_DL_Input_Low_2000,
    A_DL_Input_Over_800,
    A_DL_Input_Over_1700,
    A_DL_Input_Over_2000,
    A_DL_Output_Over_T_800,
    A_DL_Output_Over_T_1700,
    A_DL_Output_Over_T_2000,
    A_DL_Output_Over_S_800,
    A_DL_Output_Over_S_1700,
    A_DL_Output_Over_S_2000,
    A_DL_Gain_800,
    A_DL_Gain_1700,
    A_DL_Gain_2000,  
    A_Low_Isolation_800,
    A_Low_Isolation_1700,
    A_Low_Isolation_2000,
    A_Isolation_SD_800,
    A_Isolation_SD_1700,
    A_Isolation_SD_2000,
    A_PLL_800,
    A_PLL_1700,
    A_PLL_2000,
    A_UL_Input_Over_800,
    A_UL_Input_Over_1700,
    A_UL_Input_Over_2000,
    A_UL_Output_Over_T_800,
    A_UL_Output_Over_T_1700,
    A_UL_Output_Over_T_2000,
    A_UL_Output_Over_S_800,
    A_UL_Output_Over_S_1700,
    A_UL_Output_Over_S_2000,
    A_UL_Gain_800,
    A_UL_Gain_1700,
    A_UL_Gain_2000,
    A_TemperatureAlarm,
    A_Power_Off_Alarm,
    A_PSU_Alarm,   
    A_External_Alarm1,
    A_External_Alarm2,
    A_External_Alarm3,
    A_External_Alarm4,
    A_External_Alarm5,
    A_Test_Alarm
}Index_AlarmCtrlReq;

typedef enum {
    Name_FW = 1,
    Type_FW,
    PLMN_Log
}Index_DownloadCtrlReq;

typedef struct {
    u8 anp_add;
    u8 anp_id;
    u8 app_pw;
    u8 ems_ip;
} Quectel_S;
#endif
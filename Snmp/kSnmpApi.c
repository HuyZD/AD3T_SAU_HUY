/*
    kSnmpApi.c
*/
#include <stdio.h>
#include <termios.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/fcntl.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/signal.h>
#include <sys/poll.h>
#include <sys/wait.h>
#include <pthread.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/shm.h>
#include <ctype.h>
#include <net/if.h>
#include <arpa/inet.h>
#include <net-snmp/net-snmp-config.h>
#include <net-snmp/net-snmp-includes.h>
#include <net-snmp/agent/net-snmp-agent-includes.h>
#include <ifaddrs.h>  
#include "repeater.h"
#include "kSnmpApi.h"
#include "kSubAgent.h"
#include "kSnmpMain.h"
#include "cli.h"
#include "kTrap.h"
#include "sftpApp.h"
#include "quectel_cm_mgr.h"

#include <unistd.h>      // close()
#include <sys/ioctl.h>   // ioctl() and SIOCSIFADDR, etc.
#include <sys/socket.h>  // socket() and AF_INET
#include <net/if.h>      // struct ifreq và IFF_UP, IFNAMSIZ
#include <errno.h>       // errno và perror()
#include "Quectel.h"
#include <syslog.h>

#include <linux/rtc.h>  // For struct rtc_time



// === QMI/RMNET + quectel-CM 설정 ===
#define CM_PATH     "/usr/bin/quectel-CM"  // quectel-CM 실제 경로
#define WWAN_IFACE  "wwan0"

// APN/인증 (auth: 0=none, 1=PAP, 2=CHAP)
#define APN_NAME    ""//"test.reimons"
#define APN_USER    ""//"02065249732@test.reimons"
#define APN_PASS    ""//"module"
#define APN_AUTH    2

// ensure_wwan_ready_and_route() 에서 기다리는 시간(초)
#define WWAN_WAIT_SECS  60

// #include "console.h"
// #include "sanity.h"

#define MAX_STR_LEN 300 // ���ڿ��� �ִ� ����
extern int AtCommand(const char *command_name) ;
extern void register_trap(char *trapstr);
extern void netsnmp_close_fds(int fd);
extern void setCGATT();
extern void getCGATT();
extern void setQIACT();

int gBandSelectInit = 0;
int initBandFlag = 0;

void init_modem(void);
int check_connection_with_ping();
// --- NTP Server List Definition (File Scope) ---
static const char *rtc_dev = "/dev/rtc0"; // Change if necessary 
static const char *ntp_servers_to_try[] = {
    "time.google.com",
    "jp.pool.ntp.org",    // Primary server
    "time.windows.com",    // Secondary server
    "asia.pool.ntp.org"   // Tertiary server
    // You can add more fallback servers here
};
// Calculate the number of servers in the list
static const int num_ntp_servers = sizeof(ntp_servers_to_try) / sizeof(ntp_servers_to_try[0]);
// --- End NTP Server List Definition ---


timer_t	snmpEms_timerID;
static void timerHandler(int sig, siginfo_t *si, void *uc);



char LteStatusError, UsimError, ModemSignalError, ModemLinkFail, LteNetworkFail;
char lte_status, ModemSignalErrorCnt = 0;
int APN_Start = 0, APN_Connect = 0;
int trap1 = 0;
int trap2 = 0;
double Auto_Reset_Duration;

int heartbeat_cnt = 0;
int modem_reset;
extern int download_request, downloading;

int Timer_Count = 0;
int Timer_Count_Ntp = 0;
int Timer_Count_Modem = 0;
pthread_t thread_t;
time_t start_t = 0, end_t, start_autoreset, end_autoreset, t, t1, t2, t3;
double diff_t, diff_autoreset_t;
int send_boot = 0;
int rssi, plusrssi;
lte_rf_status_s *ptr;
extern struct repeater_struct *rpt_ptr;
extern int update_time_from_ntp_and_set_rtc(const char *ntp_server_host, const char *rtc_device_path);

unsigned int keepalive_timer_Count = 0;


extern int	init_apn_flag1;
extern int	init_apn_flag2;
/* Testing SNMP with ethernet port*/
void snmp_test(void)
{
    printf("SNMP agentx_subagent Started !!\n");  

    pthread_create(&thread_t, NULL, (void *)&snmp_main, NULL); // snmp

}

/*
	reset
*/
int ModemReset()
{
    // At_Cmd(8);
    if (modem_reset)
        return 1;
    else
        return -1;
}

//
//  repeater reset
//  reboot.sh �����Ͽ� reset ó���Ѵ� .
//
int RepeaterReset()
{
    char *path_file = "/data/app/reboot.sh";

    if (!access(path_file, F_OK))
    {
        netsnmp_close_fds(2);
        // spi_fpga_close();
        printf("Exit app\n");
        execl("/data/app/reboot.sh", "sh", NULL);
        return 1;
    }
    else
    {
        printf("Not Exist reboot Script File!\n");
        return -1;
    }
    
}

char *TrapHelp[] = {
    "Trap",
    "Trap2 IpAddress",
    0};

//  int TrapIp(int argc, char *argv[])
//  TrapIp : Cli ������ �޾� TrapIP �ּҸ� �����Ѵ�.
//  TrapIP ������ configuration ���濡 �ش��ϹǷ� ��õ��ؾ� ���� �����Ѵ�,
//

void updateHeartbeatTime()
{
    unsigned char low, high;
    memcpy(&strMibData.heartbeatTime,rpt_ptr->HeartbeatTime,sizeof(rpt_ptr->HeartbeatTime));
    high = (unsigned char)(strMibData.heartbeatTime & 0xff);
    low = (unsigned char)(strMibData.heartbeatTime >> 8 & 0xff);
    heartbeatDuration = high * 60 * 60 + low * 60;
    // printf("heartbeatDuration updated: %d\n",heartbeatDuration);
}
int TrapIp(int argc, char *argv[])
{
    char *StrIP;
    char *s1 = "1";
    char *s2 = "2";
    // struct in_addr ipv4num;

    if (strcmp(argv[1], s1) == 0)
    {
        strMibData.emsIPAddress1 = inet_addr(argv[2]);
        struct in_addr ip_addr;
        ip_addr.s_addr = strMibData.emsIPAddress1;
        StrIP = inet_ntoa(ip_addr);
        // printf("emsIPAddress1 = %s\n", StrIP);
        strcat(StrIP, SNMP_PORT_COMMUNITY);
        // printf("Trap Register emsIPAddress1: %s\n", StrIP);
        snmp_reinint(); // 22-07-26

        // Kddi DR Server trap IP Address ��� //
        ip_addr.s_addr = strMibData.emsIPAddress2;
        StrIP = inet_ntoa(ip_addr);
        strcat(StrIP, SNMP_PORT_COMMUNITY);
        printf("set emsIPAddress2 : %s\n", StrIP);
        register_trap(StrIP);

        // Kddi Network�κ��� ���� target IP �ּ�  //
        ip_addr.s_addr = strMibData.emsIPAddress1;
        StrIP = inet_ntoa(ip_addr);
        strcat(StrIP, SNMP_PORT_COMMUNITY);
        printf("set emsIPAddress1: %s\n", StrIP);
        register_trap(StrIP);

        saveSnmpInfo();
    }
    else if (strcmp(argv[1], s2) == 0)
    {
        strMibData.emsIPAddress2 = inet_addr(argv[2]);
        struct in_addr ip_addr;
        ip_addr.s_addr = strMibData.emsIPAddress2;
        StrIP = inet_ntoa(ip_addr);
        // printf("emsIPAddress2 = %s\n", StrIP);
        strcat(StrIP, SNMP_PORT_COMMUNITY);
        // printf("Trap Register emsIPAddress2: %s\n", StrIP);
        snmp_reinint(); // 22-07-26

        // Kddi DR Server trap IP Address ��� //
        ip_addr.s_addr = strMibData.emsIPAddress2;
        StrIP = inet_ntoa(ip_addr);
        strcat(StrIP, SNMP_PORT_COMMUNITY);
        printf("set emsIPAddress2 : %s\n", StrIP);
        register_trap(StrIP);

        // Kddi Network�κ��� ���� target IP �ּ�  //
        ip_addr.s_addr = strMibData.emsIPAddress1;
        StrIP = inet_ntoa(ip_addr);
        strcat(StrIP, SNMP_PORT_COMMUNITY);
        printf("set emsIPAddress1: %s\n", StrIP);
        register_trap(StrIP);

        saveSnmpInfo();
    }
    else
    {
        printf("Command not found !!\n");
    }

    return 0;
}


int get_smem_exist(int key, int size)
{
    int id;
    if ((id = shmget((key_t)key, size, 0)) < 0)
    {
        return -1;
    }
    return id;
}

void *make_smem_ptr(int key, int size)
{
    int id;
    void *ptr = (void *)NULL;
    if ((id = shmget((key_t)key, size, IPC_CREAT | 0666)) < 0)
    {
        return NULL;
    }
    if ((ptr = (void *)shmat(id, (void *)0, 0)) == NULL)
    {
        return NULL;
    }

    return (ptr);
}

void *get_smem_ptr(int key, int size)
{
    int id;
    void *ptr = (void *)NULL;
    if ((id = shmget((key_t)key, size, 0)) < 0)
    {
        return NULL;
    }
    if ((ptr = (void *)shmat(id, (void *)0, 0)) == NULL)
    {
        return NULL;
    }

    return (ptr);
}

lte_rf_status_s *get_shm_rfsts_ptr()
{
    static lte_rf_status_s *sp = NULL;

    if (sp)
    {
        // printf("sp OK!!\n");
        return sp;
    }

    if (get_smem_exist(SHM_RF_STATUS_KEYID, sizeof(lte_rf_status_s)) > 0)
    {
        sp = (lte_rf_status_s *)make_smem_ptr(SHM_RF_STATUS_KEYID, sizeof(lte_rf_status_s));
        printf("make_smem_ptr\n");
    }
    else
    {
        sp = (lte_rf_status_s *)get_smem_ptr(SHM_RF_STATUS_KEYID, sizeof(lte_rf_status_s));
        printf("get_smem_ptr %ld\n",(long int)&sp);
    }
    if (!sp)
    {
        printf("sp Null!!\n");
        return NULL;
    }
    return (lte_rf_status_s *)sp;
}

//	void getRepeaterInfo()
//  �߰�� ������ MIB ������ copy�ϴ� ���α׷�
//

uint16_t seconds_to_mmss(int total_seconds) {
    if (total_seconds < 0) {
        return 0;
    }
    uint8_t total_minutes = total_seconds / 60;

    uint8_t seconds = total_seconds - total_minutes*60;
    // uint16_t result_hhmm = (total_minutes << 8) | seconds;
    uint16_t result_mmss = (total_minutes << 8) | seconds;// swap 

    
    return result_mmss;
}

//Update all value from Repeater struct to SNMP struct, except Alarm status Update, Alarm status will process in Ktrap.c
void getRepeaterInfo()
{
    //  printf("getRepeaterInfo\n");
    int i;
    // char buf[4];

    memcpy(strMibData.repeaterModelName,rpt_ptr->repeaterModelName,sizeof(rpt_ptr->repeaterModelName));
    memcpy(strMibData.repeaterType,rpt_ptr->repeaterType,sizeof(rpt_ptr->repeaterType));
    memcpy(strMibData.repeaterMaker,rpt_ptr->repeaterMaker,sizeof(rpt_ptr->repeaterMaker));
    memcpy(strMibData.serialNumber,rpt_ptr->serialNumber,sizeof(rpt_ptr->serialNumber));
    //snprintf(strMibData.firmwareVersion, sizeof(strMibData.firmwareVersion), "%x.%x%x",(rpt_ptr->cpuVer[0]) & 0xf, (rpt_ptr->cpuVer[1] >>4) & 0xf, (rpt_ptr->cpuVer[1]) & 0xf); 
   // printf("firmwareVersion %s",strMibData.firmwareVersion);
    //printf("DEBUG: fpgaVer[0] = 0x%x, fpgaVer[1] = 0x%x\n", rpt_ptr->fpgaVer[0], rpt_ptr->fpgaVer[1]);
    snprintf(strMibData.fpgaVersion, sizeof(strMibData.fpgaVersion), "%x.%02x", rpt_ptr->fpgaVer[0] & 0xf, rpt_ptr->fpgaVer[1]);
    //printf("DEBUG: strMibData.fpgaVersion = %s\n", strMibData.fpgaVersion);
    //memcpy(strMibData.modemType,rpt_ptr->modemType,sizeof(rpt_ptr->modemType));
    //memcpy(strMibData.modemMaker,rpt_ptr->modemMaker,sizeof(rpt_ptr->modemMaker));
    // memcpy(strMibData.modemVersion,rpt_ptr->modemVer,sizeof(rpt_ptr->modemVer));
    // memcpy(strMibData.modemMSNNumber,rpt_ptr->usimNnumber,sizeof(rpt_ptr->usimNnumber));
    // memcpy(strMibData.modemIMEI,rpt_ptr->modemImei,sizeof(rpt_ptr->modemImei));
    // memcpy(&strMibData.modemLocalIPAddress,rpt_ptr->modemLocalIp,sizeof(rpt_ptr->modemLocalIp));
    // memcpy(&strMibData.emsIPAddress1,rpt_ptr->ems1Ip,sizeof(rpt_ptr->ems1Ip));
    // memcpy(&strMibData.emsIPAddress2,rpt_ptr->ems2Ip,sizeof(rpt_ptr->ems2Ip));
    // memcpy(strMibData.gwAPNNumber,rpt_ptr->ApnAddress, sizeof(rpt_ptr->ApnAddress));
    // memcpy(strMibData.gwUserID,rpt_ptr->ApnId_New, sizeof(rpt_ptr->ApnId_New));
    // memcpy(strMibData.gwPassword,rpt_ptr->ApnPassword, sizeof(rpt_ptr->ApnPassword));
    strMibData.temperature = rpt_ptr->temperature;
    strMibData.tempHigh = rpt_ptr->tempHighLimit;
    //memcpy(&strMibData.heartbeatTime,rpt_ptr->HeartbeatTime, sizeof(rpt_ptr->HeartbeatTime));
    strMibData.alarmDuration = rpt_ptr->alarmDuration;
    //memcpy(strMibData.bootTime, rpt_ptr->BootTime, sizeof(rpt_ptr->BootTime));
    memcpy(strMibData.currentTime, rpt_ptr->RealTime, sizeof(rpt_ptr->RealTime));
    memcpy(strMibData.operatingTime, rpt_ptr->OperatingTime, sizeof(rpt_ptr->OperatingTime));
    // strMibData.external1AlarmType = rpt_ptr->ext1_alarm_type;
    // strMibData.external2AlarmType = rpt_ptr->ext2_alarm_type;
    // strMibData.external3AlarmType = rpt_ptr->ext3_alarm_type;
    // strMibData.external4AlarmType = rpt_ptr->ext4_alarm_type;
    // strMibData.external5AlarmType = rpt_ptr->ext5_alarm_type;
    // memcpy(strMibData.external1AlarmName, rpt_ptr->ext1_alarm_name, sizeof(rpt_ptr->ext1_alarm_name));
    // memcpy(strMibData.external2AlarmName, rpt_ptr->ext2_alarm_name, sizeof(rpt_ptr->ext2_alarm_name));
    // memcpy(strMibData.external3AlarmName, rpt_ptr->ext3_alarm_name, sizeof(rpt_ptr->ext3_alarm_name));
    // memcpy(strMibData.external4AlarmName, rpt_ptr->ext4_alarm_name, sizeof(rpt_ptr->ext4_alarm_name));
    // memcpy(strMibData.external5AlarmName, rpt_ptr->ext5_alarm_name, sizeof(rpt_ptr->ext5_alarm_name));
    // strMibData.repeaterReset = rpt_ptr->RepeaterReset;
    // strMibData.modemReset = rpt_ptr->ModemReset;
    // strMibData.fwDownload = rpt_ptr->FwDownload;
    // strMibData.fwDownloadResult = rpt_ptr->FwDownloadResult;
    // memcpy(&strMibData.fwDownloadServerIPAddress, rpt_ptr->FwDownloadSvrIP, sizeof(rpt_ptr->FwDownloadSvrIP));
    // memcpy(strMibData.fwDownloadFilePath, rpt_ptr->FwDownloadFilePath, sizeof(rpt_ptr->FwDownloadFilePath));
    // memcpy(strMibData.fwName1, rpt_ptr->FwName1, sizeof(rpt_ptr->FwName1));
    // memcpy(strMibData.fwName2, rpt_ptr->FwName2, sizeof(rpt_ptr->FwName2));
    // memcpy(strMibData.fwDownloadServerUserID, rpt_ptr->FwDownloadUserID, sizeof(rpt_ptr->FwDownloadUserID));
    // memcpy(strMibData.fwDownloadServerPassword, rpt_ptr->FwDownloadPassword, sizeof(rpt_ptr->FwDownloadPassword));
    // memcpy(strMibData.authenticationKey, rpt_ptr->AuthenticationKey, sizeof(rpt_ptr->AuthenticationKey));
    // memcpy(&strMibData.logFileUpload, rpt_ptr->LogFileUpload, sizeof(rpt_ptr->LogFileUpload));
    // memcpy(&strMibData.logFileResult, rpt_ptr->LogFileResult, sizeof(rpt_ptr->LogFileResult));
    // memcpy(&strMibData.logFilePath, rpt_ptr->LogFilePath, sizeof(rpt_ptr->LogFilePath));
    // memcpy(&strMibData.logFileName1, rpt_ptr->LogFileName1, sizeof(rpt_ptr->LogFileName1));
    // memcpy(&strMibData.logFileName2, rpt_ptr->LogFileName2, sizeof(rpt_ptr->LogFileName2));
    // memcpy(&strMibData.usimICCID, rpt_ptr->usimICCID, sizeof(rpt_ptr->usimICCID));
    //
    //Modem Info
    // memcpy(strMibData.plmn,rpt_ptr->Plmn,sizeof(rpt_ptr->Plmn));
    // memcpy(strMibData.eNBID,rpt_ptr->Neid,sizeof(rpt_ptr->Neid));
    // snprintf(strMibData.channelInformation,sizeof(strMibData.channelInformation),"%d",rpt_ptr->ChannelInformation);
    // snprintf(strMibData.pci,sizeof(strMibData.pci),"%d",rpt_ptr->ModemPCI);
    // snprintf(strMibData.rsrp,sizeof(strMibData.rsrp),"%d",rpt_ptr->ModemRSRP);
    // snprintf(strMibData.rsrq,sizeof(strMibData.rsrq),"%d",rpt_ptr->ModemRSRQ);
    // snprintf(strMibData.sinr,sizeof(strMibData.sinr),"%d",rpt_ptr->ModemSINR);
    // snprintf(strMibData.rssi,sizeof(strMibData.rssi),"%d",rpt_ptr->ModemRSSI);
    // snprintf(strMibData.txPower,sizeof(strMibData.txPower),"%d",rpt_ptr->TxPower);
    // strMibData.modemBandSelect = rpt_ptr->ModemBandSelect;
    //end Modem Info
    
    for(i = 0; i < MAX_BAND_RF ; i++)
    {
        
        for (uint8_t sb = 0; sb < MAX_SB; sb++) 
        {
            for (MNO_TYPE mnoId = MNO0; mnoId < MAX_MNO; mnoId++)
            {
                strMibData.rFAnalysis[i].dlGain = (int)rpt_ptr->dlGain[i][sb][mnoId];
                strMibData.rFAnalysis[i].bandwidth= (int)rpt_ptr->Bandwidth[i][sb][mnoId];

                // TBD set correct sb and mno for mib data
                strMibData.rFAnalysis[i].dlInputPower = (int)rpt_ptr->dlInputPwr[i][sb][mnoId];
                strMibData.rFAnalysis[i].dlInputLowLevel = (int)rpt_ptr->dlInputLowLevel[i][sb][mnoId];
                strMibData.rFAnalysis[i].dlInputOverLevel = (int)rpt_ptr->dlInputOverLevelSpec[i][sb][mnoId];

                strMibData.rFAnalysis[i].dlOutputPower = (int)rpt_ptr->dlOutputPwr[i][sb][mnoId];
                strMibData.rFAnalysis[i].dlOutputOverLevelTarget= (int)rpt_ptr->dlOutputOverLevelTarget[i][sb][mnoId];
                strMibData.rFAnalysis[i].dlOutputOverLevelSpec= (int)rpt_ptr->dlOutputOverLevelSpec[i][sb][mnoId];
                strMibData.rFAnalysis[i].ulOutputPower= (int)rpt_ptr->ulOutputPwr[i][sb][mnoId];

                strMibData.rFAnalysis[i].ulGain= (int)rpt_ptr->ulGain[i][sb][mnoId];

                strMibData.rFAnalysis[i].dlALCOnOff= (int)rpt_ptr->dlAlcOnoff[i][sb][mnoId];
            }
        }

        strMibData.rFAnalysis[i].dlGainSet = (int)rpt_ptr->dlSetGain[i];
        
        
        
        
  
      
        strMibData.rFAnalysis[i].ampOnOff= (int)rpt_ptr->AmpOnoff[i];
    
        strMibData.rFAnalysis[i].ulGainSet= (int)rpt_ptr->ulSetGain[i];
        strMibData.rFAnalysis[i].ulInputPower= (int)rpt_ptr->ulInputPwr[i];
        strMibData.rFAnalysis[i].ulInputOverLevel= (int)rpt_ptr->ulInputOverLevelSpec[i];
       
        strMibData.rFAnalysis[i].ulOutputOverLevelTarget= (int)rpt_ptr->ulOutputOverLevelTarget[i];
        strMibData.rFAnalysis[i].ulOutputOverLevelSpec= (int)rpt_ptr->ulOutputOverLevelSpec[i];
        strMibData.rFAnalysis[i].ulALCOnOff= (int)rpt_ptr->ulAlcOnoff[i];
        strMibData.rFAnalysis[i].linkBalancedOnOff= (int)rpt_ptr->LinkBalancedOnOff[i];
        strMibData.rFAnalysis[i].ulGainOffset= (int)rpt_ptr->ulGainoffset[i];

        strMibData.rFAnalysis[i].isolation= (int)rpt_ptr->Isolation[i];
        strMibData.rFAnalysis[i].lowIsolationLevel= (int)rpt_ptr->LowIsolationLevel[i];
        strMibData.rFAnalysis[i].isolationSDLevel = (int)rpt_ptr->IsolationSDLevel[i];

        strMibData.rFAnalysis[i].autoFilterOnOff= (int)rpt_ptr->AutoFilterOnOff[i];

       
        
        strMibData.rFAnalysis[i].ampReset= (int)rpt_ptr->AmpReset[i];

        // snprintf(strMibData.rFAnalysis[i].earfcn, sizeof(strMibData.rFAnalysis[i].earfcn), "%u", rpt_ptr->EARFCN[i]);
        snprintf(strMibData.rFAnalysis[i].earfcn, sizeof(strMibData.rFAnalysis[i].earfcn), "%d", rpt_ptr->PLMNFrequency[i]);

        snprintf(strMibData.rFAnalysis[i].mainPlmn, sizeof(strMibData.rFAnalysis[i].mainPlmn), "%d", rpt_ptr->MainPlmn[i]);
        snprintf(strMibData.rFAnalysis[i].mainEnbId,sizeof(strMibData.rFAnalysis[i].mainEnbId),"%d", rpt_ptr->MainNeid[i]);
        snprintf(strMibData.rFAnalysis[i].mainRB   ,sizeof(strMibData.rFAnalysis[i].mainRB   ),"%d", rpt_ptr->MainRB[i]);
        snprintf(strMibData.rFAnalysis[i].mainPci  ,sizeof(strMibData.rFAnalysis[i].mainPci  ),"%d", rpt_ptr->MainPCI[i]);
        snprintf(strMibData.rFAnalysis[i].mainRsrp ,sizeof(strMibData.rFAnalysis[i].mainRsrp ),"%d", rpt_ptr->MainRSRP[i]);
        snprintf(strMibData.rFAnalysis[i].mainRsrq ,sizeof(strMibData.rFAnalysis[i].mainRsrq ),"%d", rpt_ptr->MainRSRQ[i]);
        snprintf(strMibData.rFAnalysis[i].mainSinr ,sizeof(strMibData.rFAnalysis[i].mainSinr ),"%d", rpt_ptr->MainSINR[i]);

        snprintf(strMibData.rFAnalysis[i].sub1RB   ,sizeof(strMibData.rFAnalysis[i].sub1RB   ),"%d", rpt_ptr->Sub1RB[i]);
        snprintf(strMibData.rFAnalysis[i].sub1Pci  ,sizeof(strMibData.rFAnalysis[i].sub1Pci  ),"%d", rpt_ptr->Sub1PCI[i]);
        snprintf(strMibData.rFAnalysis[i].sub1Rsrp ,sizeof(strMibData.rFAnalysis[i].sub1Rsrp ),"%d", rpt_ptr->Sub1RSRP[i]);
        snprintf(strMibData.rFAnalysis[i].sub1Rsrq ,sizeof(strMibData.rFAnalysis[i].sub1Rsrq ),"%d", rpt_ptr->Sub1RSRQ[i]);
        snprintf(strMibData.rFAnalysis[i].sub1Sinr ,sizeof(strMibData.rFAnalysis[i].sub1Sinr ),"%d", rpt_ptr->Sub1SINR[i]);

        snprintf(strMibData.rFAnalysis[i].sub2RB   ,sizeof(strMibData.rFAnalysis[i].sub2RB   ),"%d", rpt_ptr->Sub2RB[i]);
        snprintf(strMibData.rFAnalysis[i].sub2Pci  ,sizeof(strMibData.rFAnalysis[i].sub2Pci  ),"%d", rpt_ptr->Sub2PCI[i]);
        snprintf(strMibData.rFAnalysis[i].sub2Rsrp ,sizeof(strMibData.rFAnalysis[i].sub2Rsrp ),"%d", rpt_ptr->Sub2RSRP[i]);
        snprintf(strMibData.rFAnalysis[i].sub2Rsrq ,sizeof(strMibData.rFAnalysis[i].sub2Rsrq ),"%d", rpt_ptr->Sub2RSRQ[i]);
        snprintf(strMibData.rFAnalysis[i].sub2Sinr ,sizeof(strMibData.rFAnalysis[i].sub2Sinr ),"%d", rpt_ptr->Sub2SINR[i]);
       
    }

   // Update only Mask, not update Alarm status
   ///Alarm
	for(i = 0; i < MAX_BAND;i++)
	{
		strMibData.tempHighAlarmState = rpt_ptr->temperatureAlarm;
		strMibData.external1AlarmState = rpt_ptr->ext1Alarm;
		strMibData.external2AlarmState = rpt_ptr->ext2Alarm;
		strMibData.external3AlarmState = rpt_ptr->ext3Alarm;
		strMibData.external4AlarmState = rpt_ptr->ext4Alarm;
		strMibData.external5AlarmState = rpt_ptr->ext5Alarm;
		strMibData.powerOffAlarmState = rpt_ptr->powerOffAlarm;
		strMibData.psuAlarmState = rpt_ptr->psuAlarm;
		strMibData.testAlarmState = rpt_ptr->testAlarm;

		strMibData.rFAnalysis[i].dlInputLowerAlarmState = rpt_ptr->dlInputLowerAlarm[i];
		strMibData.rFAnalysis[i].dlInputOverSpecAlarmState = rpt_ptr->dlInputOverSpecAlarm[i];
		strMibData.rFAnalysis[i].dlOutputOverTargetAlarmState  = rpt_ptr->dlOutputOverTargetAlarm[i];
		strMibData.rFAnalysis[i].dlOutputOverSpecAlarmState  = rpt_ptr->dlOutputOverSpecAlarm[i];
		strMibData.rFAnalysis[i].dlGainAlarmState  = rpt_ptr->dlGainAlarm[i];
		strMibData.rFAnalysis[i].ulInputOverSpecAlarmState = rpt_ptr->ulInputOverSpecAlarm[i];
		strMibData.rFAnalysis[i].ulOutputOverTargetAlarmState = rpt_ptr->ulOutputOverTargetAlarm[i];
		strMibData.rFAnalysis[i].ulOutputOverSpecAlarmState = rpt_ptr->ulOutputOverSpecAlarm[i];
		strMibData.rFAnalysis[i].ulGainAlarmState = rpt_ptr->ulGainAlarm[i];
		strMibData.rFAnalysis[i].lowIsolationAlarmState = rpt_ptr->lowIsolationAlarm[i];
		strMibData.rFAnalysis[i].isolationSDAlarmState = rpt_ptr->isolationSDAlarm[i];
		strMibData.rFAnalysis[i].pLLAlarmState = rpt_ptr->pllAlarm[i];
	}

	///Mask
	for(i = 0; i < MAX_BAND;i++)
	{
		strMibData.alarmMask.tempHighAlarmMask = rpt_ptr->temperatureAlarmMask;
		strMibData.alarmMask.external1AlarmMask = rpt_ptr->ext1AlarmMask;
		strMibData.alarmMask.external2AlarmMask = rpt_ptr->ext2AlarmMask;
		strMibData.alarmMask.external3AlarmMask = rpt_ptr->ext3AlarmMask;
		strMibData.alarmMask.external4AlarmMask = rpt_ptr->ext4AlarmMask;
		strMibData.alarmMask.external5AlarmMask = rpt_ptr->ext5AlarmMask;
		strMibData.alarmMask.powerOffAlarmMask = rpt_ptr->powerOffAlarmMask;
		strMibData.alarmMask.pSUAlarmMask = rpt_ptr->psuAlarmMask;
		strMibData.alarmMask.bandAlarmMask[i].dlInputLowerAlarmMask = rpt_ptr->dlInputLowerAlarmMask[i];
		strMibData.alarmMask.bandAlarmMask[i].dlInputOverSpecAlarmMask = rpt_ptr->dlInputOverSpecAlarmMask[i];
		strMibData.alarmMask.bandAlarmMask[i].dlOutputOverTargetAlarmMask	= rpt_ptr->dlOutputOverTargetAlarmMask[i];
		strMibData.alarmMask.bandAlarmMask[i].dlOutputOverSpecAlarmMask  = rpt_ptr->dlOutputOverSpecAlarmMask[i];
		strMibData.alarmMask.bandAlarmMask[i].dlGainAlarmMask	= rpt_ptr->dlGainAlarmMask[i];
		strMibData.alarmMask.bandAlarmMask[i].ulInputOverSpecAlarmMask = rpt_ptr->ulInputOverSpecAlarmMask[i];
		strMibData.alarmMask.bandAlarmMask[i].ulOutputOverTargetAlarmMask = rpt_ptr->ulOutputOverTargetAlarmMask[i];
		strMibData.alarmMask.bandAlarmMask[i].ulOutputOverSpecAlarmMask = rpt_ptr->ulOutputOverSpecAlarmMask[i];
		strMibData.alarmMask.bandAlarmMask[i].ulGainAlarmMask = rpt_ptr->ulGainAlarmMask[i];
		strMibData.alarmMask.bandAlarmMask[i].lowIsolationAlarmMask = rpt_ptr->lowIsolationAlarmMask[i];
		strMibData.alarmMask.bandAlarmMask[i].isolationSDAlarmMask = rpt_ptr->isolationSDAlarmMask[i];
		strMibData.alarmMask.bandAlarmMask[i].pLLAlarmMask = rpt_ptr->pllAlarmMask[i];
	}
}

//update all value from SNMP Set to Repeater struct
void updateRepeaterInfo()
{
    int i;
    // unsigned char low, high;
	// char buf[4];

	memcpy(rpt_ptr->repeaterModelName,strMibData.repeaterModelName,sizeof(rpt_ptr->repeaterModelName));
	memcpy(rpt_ptr->repeaterType,strMibData.repeaterType,sizeof(rpt_ptr->repeaterType));
	memcpy(rpt_ptr->repeaterMaker,strMibData.repeaterMaker,sizeof(rpt_ptr->repeaterMaker));
	memcpy(rpt_ptr->serialNumber,strMibData.serialNumber,sizeof(rpt_ptr->serialNumber));
    memcpy(rpt_ptr->ems1Ip,&strMibData.emsIPAddress1,sizeof(strMibData.emsIPAddress1));
    memcpy(rpt_ptr->ems2Ip,&strMibData.emsIPAddress2,sizeof(strMibData.emsIPAddress2));
    // memcpy(rpt_ptr->ApnAddress,&strMibData.gwAPNNumber,sizeof(strMibData.gwAPNNumber));
    // memcpy(rpt_ptr->ApnId_New,&strMibData.gwUserID,sizeof(strMibData.gwUserID));
    // memcpy(rpt_ptr->ApnPassword,&strMibData.gwPassword,sizeof(strMibData.gwPassword));

	rpt_ptr->tempHighLimit = strMibData.tempHigh;
    //memcpy(rpt_ptr->HeartbeatTime,&strMibData.heartbeatTime,sizeof(strMibData.heartbeatTime));

    rpt_ptr->alarmDuration = strMibData.alarmDuration;

    // rpt_ptr->RepeaterReset = strMibData.repeaterReset;
    // rpt_ptr->ModemReset = strMibData.modemReset;
    // rpt_ptr->FwDownload = strMibData.fwDownload;
    // memcpy(rpt_ptr->FwDownloadSvrIP,&strMibData.fwDownloadServerIPAddress,sizeof(strMibData.fwDownloadServerIPAddress));
    // memcpy(rpt_ptr->FwDownloadFilePath,strMibData.fwDownloadFilePath,sizeof(strMibData.fwDownloadFilePath));
    // memcpy(rpt_ptr->FwName1,strMibData.fwName1,sizeof(strMibData.fwName1));
    // memcpy(rpt_ptr->FwName2,strMibData.fwName2,sizeof(strMibData.fwName2));
    // memcpy(rpt_ptr->FwDownloadUserID,strMibData.fwDownloadServerUserID,sizeof(strMibData.fwDownloadServerUserID));
    // memcpy(rpt_ptr->FwDownloadPassword,strMibData.fwDownloadServerPassword,sizeof(strMibData.fwDownloadServerPassword));
    // memcpy(rpt_ptr->AuthenticationKey,strMibData.authenticationKey,sizeof(strMibData.authenticationKey));
    // memcpy(rpt_ptr->LogFileUpload,&strMibData.logFileUpload,sizeof(strMibData.logFileUpload));
    // memcpy(rpt_ptr->LogFilePath,&strMibData.logFilePath,sizeof(strMibData.logFilePath));
    // memcpy(rpt_ptr->LogFileName1,&strMibData.logFileName1,sizeof(strMibData.logFileName1));
    // memcpy(rpt_ptr->LogFileName2,&strMibData.logFileName2,sizeof(strMibData.logFileName2));

	// rpt_ptr->ModemBandSelect = strMibData.modemBandSelect;

 	// //end Modem Info
	// rpt_ptr->ext1_alarm_type = strMibData.external1AlarmType;
	// rpt_ptr->ext2_alarm_type = strMibData.external2AlarmType;
	// rpt_ptr->ext3_alarm_type = strMibData.external3AlarmType;
	// rpt_ptr->ext4_alarm_type = strMibData.external4AlarmType;
	// rpt_ptr->ext5_alarm_type = strMibData.external5AlarmType;

	// memcpy(rpt_ptr->ext1_alarm_name,strMibData.external1AlarmName,sizeof(rpt_ptr->ext1_alarm_name));
	// memcpy(rpt_ptr->ext2_alarm_name,strMibData.external2AlarmName,sizeof(rpt_ptr->ext2_alarm_name));
	// memcpy(rpt_ptr->ext3_alarm_name,strMibData.external3AlarmName,sizeof(rpt_ptr->ext3_alarm_name));
	// memcpy(rpt_ptr->ext4_alarm_name,strMibData.external4AlarmName,sizeof(rpt_ptr->ext4_alarm_name));
	// memcpy(rpt_ptr->ext5_alarm_name,strMibData.external5AlarmName,sizeof(rpt_ptr->ext5_alarm_name));
	// memcpy(rpt_ptr->ext5_alarm_name,strMibData.external5AlarmName,sizeof(rpt_ptr->ext5_alarm_name));

	for(i = 0; i < MAX_BAND_RF ; i++)
	{
        for (uint8_t sb = 0; sb < MAX_SB; sb++) 
        {
            for (MNO_TYPE mnoId = MNO0; mnoId < MAX_MNO; mnoId++)
            {
                rpt_ptr->dlSetGain[i]				= strMibData.rFAnalysis[i].dlGainSet;
                rpt_ptr->dlInputLowLevel[i][sb][mnoId]			= strMibData.rFAnalysis[i].dlInputLowLevel;
                rpt_ptr->dlInputOverLevelSpec[i][sb][mnoId]	    = strMibData.rFAnalysis[i].dlInputOverLevel;
                rpt_ptr->dlOutputOverLevelTarget[i][sb][mnoId]	= strMibData.rFAnalysis[i].dlOutputOverLevelTarget;
                rpt_ptr->dlOutputOverLevelSpec[i][sb][mnoId]	= strMibData.rFAnalysis[i].dlOutputOverLevelSpec;
                rpt_ptr->dlAlcOnoff[i][sb][mnoId]				= strMibData.rFAnalysis[i].dlALCOnOff;	
                rpt_ptr->AmpOnoff[i]				= strMibData.rFAnalysis[i].ampOnOff;		
                rpt_ptr->ulSetGain[i]				= strMibData.rFAnalysis[i].ulGainSet;
                rpt_ptr->ulInputOverLevelSpec[i]	= strMibData.rFAnalysis[i].ulInputOverLevel;
                rpt_ptr->ulOutputOverLevelTarget[i][sb][mnoId]	= strMibData.rFAnalysis[i].ulOutputOverLevelTarget;
                rpt_ptr->ulOutputOverLevelSpec[i][sb][mnoId]	= strMibData.rFAnalysis[i].ulOutputOverLevelSpec;
                rpt_ptr->ulAlcOnoff[i]				= strMibData.rFAnalysis[i].ulALCOnOff;	
                rpt_ptr->LinkBalancedOnOff[i]		= strMibData.rFAnalysis[i].linkBalancedOnOff;
                rpt_ptr->ulGainoffset[i]			= strMibData.rFAnalysis[i].ulGainOffset;	 

                rpt_ptr->LowIsolationLevel[i]		= strMibData.rFAnalysis[i].lowIsolationLevel;
                rpt_ptr->IsolationSDLevel[i]		= strMibData.rFAnalysis[i].isolationSDLevel;		
                rpt_ptr->AutoFilterOnOff[i]			= strMibData.rFAnalysis[i].autoFilterOnOff;	
                rpt_ptr->Bandwidth[i][sb][mnoId]		= strMibData.rFAnalysis[i].bandwidth;	
                rpt_ptr->AmpReset[i]				= strMibData.rFAnalysis[i].ampReset;		
            } 
        }
	}

	// Update only Mask, not update Alarm status
	for(i = 0; i < MAX_BAND;i++)
	{
		rpt_ptr->temperatureAlarmMask 	= strMibData.alarmMask.tempHighAlarmMask;
		rpt_ptr->ext1AlarmMask 			= strMibData.alarmMask.external1AlarmMask;
		rpt_ptr->ext2AlarmMask 			= strMibData.alarmMask.external2AlarmMask;
		rpt_ptr->ext3AlarmMask			= strMibData.alarmMask.external3AlarmMask;
		rpt_ptr->ext4AlarmMask 			= strMibData.alarmMask.external4AlarmMask;
		rpt_ptr->ext5AlarmMask 			= strMibData.alarmMask.external5AlarmMask;
		rpt_ptr->powerOffAlarmMask 		= strMibData.alarmMask.powerOffAlarmMask;
		rpt_ptr->psuAlarmMask 			= strMibData.alarmMask.pSUAlarmMask;	

		rpt_ptr->dlInputLowerAlarmMask[i] 		= strMibData.alarmMask.bandAlarmMask[i].dlInputLowerAlarmMask;
		rpt_ptr->dlInputOverSpecAlarmMask[i] 	= strMibData.alarmMask.bandAlarmMask[i].dlInputOverSpecAlarmMask;
		rpt_ptr->dlOutputOverTargetAlarmMask[i] = strMibData.alarmMask.bandAlarmMask[i].dlOutputOverTargetAlarmMask;
		rpt_ptr->dlOutputOverSpecAlarmMask[i]	= strMibData.alarmMask.bandAlarmMask[i].dlOutputOverSpecAlarmMask;
		rpt_ptr->dlGainAlarmMask[i]		 		= strMibData.alarmMask.bandAlarmMask[i].dlGainAlarmMask;
		rpt_ptr->ulInputOverSpecAlarmMask[i] 	= strMibData.alarmMask.bandAlarmMask[i].ulInputOverSpecAlarmMask;
		rpt_ptr->ulOutputOverTargetAlarmMask[i] = strMibData.alarmMask.bandAlarmMask[i].ulOutputOverTargetAlarmMask;
		rpt_ptr->ulOutputOverSpecAlarmMask[i] 	= strMibData.alarmMask.bandAlarmMask[i].ulOutputOverSpecAlarmMask;
		rpt_ptr->ulGainAlarmMask[i] 			= strMibData.alarmMask.bandAlarmMask[i].ulGainAlarmMask;
		rpt_ptr->lowIsolationAlarmMask[i]		= strMibData.alarmMask.bandAlarmMask[i].lowIsolationAlarmMask;
		rpt_ptr->isolationSDAlarmMask[i]		= strMibData.alarmMask.bandAlarmMask[i].isolationSDAlarmMask;		
		rpt_ptr->pllAlarmMask[i]				= strMibData.alarmMask.bandAlarmMask[i].pLLAlarmMask; 		
	}
	
	saveRepeaterInfo(rpt_ptr);
}



// This function parses the time string from AT+CCLK? and converts it to a Unix timestamp.
//
// @param cclk_response The full response string containing the +CCLK line,
//                      e.g., "+CCLK: \"24/07/31,15:30:00+28\""
// @param unix_time_out A pointer to a time_t variable to store the resulting
//                      Unix timestamp (in UTC).
// @return 0 on success, -1 on failure.
int parse_cclk_to_unix_time(const char *cclk_response, time_t *unix_time_out) {
    if (cclk_response == NULL || unix_time_out == NULL) {
        return -1; // Invalid input parameters
    }

    // Find the line starting with "+CCLK: "
    const char *prefix = "+CCLK: ";
    const char *time_str_start = strstr(cclk_response, prefix);
    if (time_str_start == NULL) {
        fprintf(stderr, "Parser Error: '+CCLK: ' line not found in response.\n");
        return -1;
    }
    
    // Move the pointer past the prefix and the opening quote
    time_str_start += strlen(prefix) + 1;

    struct tm time_components = {0};
    int timezone_quarters = 0;

    // Parse the string according to the "yy/MM/dd,hh:mm:ss±zz" format
    int items_scanned = sscanf(time_str_start, "%d/%d/%d,%d:%d:%d%d",
                               &time_components.tm_year,
                               &time_components.tm_mon,
                               &time_components.tm_mday,
                               &time_components.tm_hour,
                               &time_components.tm_min,
                               &time_components.tm_sec,
                               &timezone_quarters);

    if (items_scanned < 7) {
        fprintf(stderr, "Parser Error: Invalid time string format from CCLK.\n");
        return -1;
    }

    // Adjust values for the struct tm
    time_components.tm_year += 100; // Year is from 1900 (yy=24 -> 2024 -> 124)
    time_components.tm_mon -= 1;    // Month is from 0-11
    time_components.tm_isdst = -1;  // Let mktime determine DST

    // Convert the broken-down time into a Unix timestamp.
    // mktime() interprets struct tm as local time. To get a correct UTC timestamp,
    // we must first convert the modem's local time to a UTC-based struct tm.
    // The safest way is to calculate the UTC time manually.
    
    // First, convert the components to a preliminary timestamp, assuming it's UTC
    // We use a trick: temporarily set the process timezone to UTC
    char *original_tz = getenv("TZ");
    setenv("TZ", "", 1);
    tzset();
    time_t local_as_utc_ts = mktime(&time_components); // Get timestamp as if it were UTC
    
    // Restore the original timezone
    if (original_tz) {
        setenv("TZ", original_tz, 1);
    } else {
        unsetenv("TZ");
    }
    tzset();

    if (local_as_utc_ts == -1) {
        fprintf(stderr, "Parser Error: mktime could not convert the time components.\n");
        return -1;
    }

    // Now, adjust for the timezone provided by the modem
    long timezone_offset_seconds = (long)timezone_quarters * 15 * 60;
    *unix_time_out = local_as_utc_ts - timezone_offset_seconds;


    if (*unix_time_out < 0) { // Basic sanity check
        fprintf(stderr, "Parser Error: Resulting Unix time is invalid.\n");
        return -1;
    }

    return 0; // Success
}


// New function: Gets time from the modem and sets the AM3352 RTC.
//
// @param rtc_device_path Path to the RTC device (e.g., "/dev/rtc0").
// @return 0 on success, -1 on failure.

extern char at_rx_buf[MODEM_CMDLINESIZE];

int update_time_from_modem_and_set_rtc(const char *rtc_device_path) {
    // printf("Attempting to get time from modem via AT+CCLK?...\n");

    // // 1. Send the AT+CCLK? command
    // // Assumes "cclk" is the user command for "AT+CCLK?" in your dispatch table
    // int i; 
    // for(i = 0; i < 10 ; i++)
    // {
    //     if (AtCommand("time?") < 0) {
    //         fprintf(stderr, "Failed to send AT+CCLK? command to modem.\n");
    //         sleep(1); // Wait a bit before retrying
    //         //return -1;
    //     }else
    //     {
    //         break;
    //     }
    // }
    // printf("Modem time? response: %s\n", at_rx_buf);
    // // The response is now in the global buffer at_rx_buf

    // // 2. Parse the response to get a Unix timestamp
    // time_t unix_time_sec;
    // if (parse_cclk_to_unix_time(at_rx_buf, &unix_time_sec) != 0) {
    //     fprintf(stderr, "Failed to parse time from modem response.\n");
    //     return -1;
    // }

    // char time_buf[100];
    // struct tm ptm_utc;
    // gmtime_r(&unix_time_sec, &ptm_utc);
    // strftime(time_buf, sizeof(time_buf), "%Y-%m-%d %H:%M:%S UTC", &ptm_utc);
    // printf("Modem time parsed successfully: %s\n", time_buf);

    // // 3. Set the system clock (software clock) of the AM3352
    // // Requires root privileges
    // struct timeval tv_system;
    // tv_system.tv_sec = unix_time_sec;
    // tv_system.tv_usec = 0;
    // if (settimeofday(&tv_system, NULL) < 0) {
    //     perror("ERROR: settimeofday failed (Are you root?)");
    //     // Continue anyway to try setting the RTC
    // } else {
    //     printf("System time set successfully.\n");
    // }

    // // 4. Set the hardware clock (RTC) of the AM3352
    // int rtc_fd = open(rtc_device_path, O_RDWR);
    // if (rtc_fd < 0) {
    //     perror("ERROR: opening RTC device");
    //     return -1;
    // }

    // // The rtc_time struct uses fields from struct tm
    // struct rtc_time rt_kernel;
    // rt_kernel.tm_sec  = ptm_utc.tm_sec;
    // rt_kernel.tm_min  = ptm_utc.tm_min;
    // rt_kernel.tm_hour = ptm_utc.tm_hour;
    // rt_kernel.tm_mday = ptm_utc.tm_mday;
    // rt_kernel.tm_mon  = ptm_utc.tm_mon;
    // rt_kernel.tm_year = ptm_utc.tm_year;
    // rt_kernel.tm_wday = ptm_utc.tm_wday;
    // rt_kernel.tm_yday = ptm_utc.tm_yday;
    // rt_kernel.tm_isdst = ptm_utc.tm_isdst;

    // if (ioctl(rtc_fd, RTC_SET_TIME, &rt_kernel) < 0) {
    //     perror("ERROR: ioctl RTC_SET_TIME failed");
    //     close(rtc_fd);
    //     return -1;
    // }

    // close(rtc_fd);
    // printf("RTC time set successfully.\n");

    return 0; // Success
}



void getModemInfo()
{
    return;
}


/*  init_modeminfo()
 *   modem and system information Initination
 */
//int init_modem_varable()
//{
//    memset(&strMibData, 0, sizeof(strMibData));
//    strcpy(strMibData.plmn, "KDDI");
//}

void check_InService()
{
    // At_Cmd(15);
    strMibData.in_svc = 1;
    // printf("In Srv: [%d]\n", strMibData.in_svc);
    
}

/*	run_modem_timer()
	
	What Function run_modem_timer()  does.
	
	1. Modem information update via modem Uart AT command communication.
	2. From Repeater_structure to Repeater information update.
	3. Update time information from RTC.
	4. Send boot trap 
		- (However, you must be connected to the network to send it.)
		- When the device is initially powered up, send a Boot Trap after connecting to the network.
		- After updating the repeater firmware and FPGA, send a Boot Trap.

	5. Send heartbeat trap  
		- (However, you must be connected to the network to send it.)
 
 	6. After checking the alarm, send an alarm trap.  
 		- (However, you must be connected to the network to send it.)

 	7. Firmware updates and FPGA updates.
  
	EMS Get/Set response processing is handled by the snmp_agent Task.
	*Note
	- For Heartbeat/alarm cases, time information must be converted to int type in order to use the algorithm.
 */
typedef enum {
    MODEM_OK,
    MODEM_REBOOT_IN_PROGRESS
} ModemRebootState;
static ModemRebootState g_reboot_state = MODEM_OK;
static time_t g_reboot_timer_start = 0;

int cntModem = 0;
void run_modem_timer()
{
//     int i = 0, res = 0;
//     time_t t1;
//     int fw_type;
//     char path_file[128] = {0};

//     //char *strIP = "000.000.000.000";
//     // struct in_addr ipv4num;
//     // unsigned char low, high;
//     getRepeaterInfo(); // 

//     #if 0
//     if(gBandSelectInit != strMibData.modemBandSelect)
//     {
//         gBandSelectInit = strMibData.modemBandSelect;
//         printf("Modem Band Select: %d\n", gBandSelectInit);
//         int res = 0;
//         switch (gBandSelectInit)
//         {
//             case 0:
//                 res = AtCommand("band1318"); // Set Band Select to 0
//                 break;
//             case 1:
//                 res = AtCommand("band18"); // Set Band Select to 1
//                 break;
//             case 2:
//                 res = AtCommand("band3"); // Set Band Select to 2
//                 break;
//             case 3:
//                 res = AtCommand("band1"); // Set Band Select to 3
//                 break;
//             case 4:
//                 res = AtCommand("band118"); // Set Band Select to 4
//                 break;
//             case 5:
//                 res = AtCommand("band318"); // Set Band Select to 5
//                 break;
//             case 6:
//                 res = AtCommand("band13"); // Set Band Select to 6
//                 break;    
//             default:
//                 res = AtCommand("initband"); // Set All Band
//                 break;
//         }

//     }
//     #else
//     if(initBandFlag == 1) //waiting completed modem init 
//     {
//         if(gBandSelectInit != strMibData.modemBandSelect)
//         {
//             gBandSelectInit = strMibData.modemBandSelect;
//             setup_modem_band_config(gBandSelectInit);
//         }
//     }
//     #endif 

//     // printf("Modem run_modem_timer\n");
//     /*Process for RESET MODEM*/
// 	if(strMibData.ready_trap == 1)
// 	{
//             time(&t);
//             strftime(strMibData.bootTime,20,"%y-%m-%d %T",localtime(&t));
// 	    	printf("Keep Alive(boot)\n");
// 			send_keepalive_trap();


//             send_bootNotification_trap();
//             printf("send boot trap %s \n",strMibData.bootTime);
//             memcpy(rpt_ptr->BootTime,strMibData.bootTime,sizeof(strMibData.bootTime));
//             send_heartbeatNotification_trap();
//             time(&start_t);
//             strMibData.ready_trap = 0; // Reset flag for boot notification trap
// 	}



//     if (Timer_Count < 200) 
//     {
//         Timer_Count++;
//         //switch (strMibData.fwDownload)
//         //{
//         //case 1:
//         //    if (!downloading)
//         //    {
//         //
//         //    }
//         //
//         //    break;
//         //
//         //default:
//         //    break;
//         //}

//         if ((strMibData.fwDownload) && !downloading)
//         {
//             printf("Download Start\n");
//             fw_type = strMibData.fwDownload;
//             downloading = 1;
//             strMibData.fwDownloadResult = DOWNLOAD_START;
//             send_downloadNotification_trap();
//             sleep(1); // download trap 
//             if (sftp_app() < 0)
//             {
//                 downloading = 0;
//                 strMibData.fwDownload = 0;
//                 send_downloadNotification_trap();
//                 printf("Not Access SFTP Server\n");
//             }
//             else
//             {
//                 sleep(1); // download trap 
//                 send_downloadNotification_trap();
//                 if (strMibData.fwDownloadResult == 0)
//                 {
//                     if (strMibData.fwDownload == 0x0000)
//                     {
//                         switch (fw_type)
//                         {
//                         case FW_DOWNLOAD:
//                                 printf("Exit app update FIRMWARE\n");
//                                 strcpy(path_file, "/data/app/fw_update.sh");
//                             break;

//                         case FPGA_DOWNLOAD:
//                                 printf("Exit app update FPGA\n");
//                                 strcpy(path_file, "/data/app/fpga_update.sh");
//                             break;

//                         default:
//                             break;
//                         }

//                         sleep(2); // download trap
//                         if (!access(path_file, F_OK))
//                         {
//                             netsnmp_close_fds(2); // snmp close
//                             // spi_fpga_close(); //TODO: Haupd
//                             // execl("/data/app/all_update.sh", "sh", NULL);
//                             execl("/bin/sh", "sh", path_file, strMibData.fwName1, (char *)NULL);

//                         }
//                         else
//                         {
//                             printf("Not Exist all_update.sh Script File!\n");
//                         }
//                     }
//                 }
//             }
//         }
//     }

//     //Send Heartbeat and check Alarm
//     time(&t1);
//     strftime(strMibData.currentTime, 20, "%y:%m:%d:%T", localtime(&t1));

// 	// To send a Keepalive trap once per minute, since the task is called every second, it sends one trap every 60 seconds.
// 	keepalive_timer_Count++;		

// 	if((keepalive_timer_Count%120) == 0) {
// 		send_keepalive_trap();
// 		//printf("Keep Alive(every 60s)\n");
// 	}

//     time(&end_t);
//     diff_t = difftime(end_t, start_t); //start_t start time at init_modem
    
//     //2. From Repeater_structure to Repeater information update.
//     getRepeaterInfo(); // 
//     updateHeartbeatTime();// reCalculate heartbeatDuration
//     if ((diff_t >= heartbeatDuration) && start_t != 0)
//     {
//         if ((strMibData.heartbeatTime != 0x000))
//         {
//             // trap1 = 1;
//             time(&start_t);
//             send_heartbeatNotification_trap();
//             //printf("send_heartbeatNotification_trap1\n");
//             //send_heartbeatNotification_trap();
//             //printf("send_heartbeatNotification_trap2\n");
//             // strftime(strMibData.heartbeatTxTime, 20, "%y:%m:%d:%T", localtime(&t1));
//         }
//     }
//     AlarmCheck();
//     if (Timer_Count == 200) 
//     {
//         Timer_Count = 0;
//     }

//     //3. Update time information from RTC.
//     /*NTP and RTC updates*/
//     Timer_Count_Ntp++;
//     if(Timer_Count_Ntp == 86400) // 86400(s) = 24*60*60 : Get daily NTP and RTC updates
//     {
//         //***********get NTP and update RTC**********//
//         // for (i = 0; i < num_ntp_servers; ++i) {
//         //     if (update_time_from_ntp_and_set_rtc(ntp_servers_to_try[i], rtc_dev) == 0) {
//         //         printf("Time synchronization successful with %s.\n", ntp_servers_to_try[i]);
//         //         break; // Exit loop on first successful sync
//         //     } else {
//         //         printf("\nFailed to synchronize with %s.\n", ntp_servers_to_try[i]);
//         //     }
//         // }
//         if (update_time_from_modem_and_set_rtc(rtc_dev) != 0) {
//             printf("Warning: Failed to synchronize time from modem.\n");
//             // Decide how to handle this failure (e.g., retry later, use last known time)
//         }
//         /*******End NTP and RTC*********/
//         Timer_Count_Ntp = 0;
//     }

// /* Get PLMN, RSRP, RSRQ... every 10s time*/
//     if(Timer_Count_Modem == 10)
//     {
// 		//printf("TP2\n" );
//         AtCommand("info");
//         // AtCommand("txpower"); //TODO: need to enable when release
//         Timer_Count_Modem = 0;
        
//     }else
//     {
//         Timer_Count_Modem++;
//     }
}

void* periodic_task_thread(void* arg) {
    while (1) {
        sleep(1); 
        run_modem_timer(); 
    }
    return NULL;
}

/*
 * loadSnmpInfo
 * Filesystem : /firmware/data/snmpinfo
 */

int loadSnmpInfo()
{
    int i, fd;
    char fname[128];
    // unsigned short swap16;

    memset((void *)fname, 0, sizeof(fname));
    sprintf(fname, "/firmware/data/%s", "snmpinfo");
    fd = open(fname, O_RDONLY);

    if (0 < fd)
    {
        read(fd, (char *)&strSnmpInfo, sizeof(strSnmpInfo));
        close(fd);
    }
    else
    {
        printf("[load] failed to open file snmpinfo\n");
        return -1;
    }

    printf("load %s file done..\n", "snmp");

    memcpy(strMibData.repeaterModelName,strSnmpInfo.repeaterModelName,sizeof(strMibData.repeaterModelName));
    memcpy(strMibData.repeaterType, strSnmpInfo.repeaterType,sizeof(strMibData.repeaterType));
    memcpy(strMibData.repeaterMaker,strSnmpInfo.repeaterMaker,sizeof(strMibData.repeaterMaker));
    memcpy(strMibData.serialNumber,strSnmpInfo.serialNumber,sizeof(strMibData.serialNumber));
    memcpy(strMibData.firmwareVersion,strSnmpInfo.firmwareVersion,sizeof(strMibData.firmwareVersion));
    memcpy(strMibData.fpgaVersion,strSnmpInfo.fpgaVersion,sizeof(strMibData.fpgaVersion));
    memcpy(strMibData.modemType,strSnmpInfo.modemType,sizeof(strMibData.modemType));
    memcpy(strMibData.modemMaker,strSnmpInfo.modemMaker,sizeof(strMibData.modemMaker));
    memcpy(strMibData.modemVersion,strSnmpInfo.modemVersion,sizeof(strMibData.modemVersion));

    // strMibData.modemLocalIpAddress   	=	strSnmpInfo.modemLocalIpAddress;
    strMibData.emsIPAddress1 = strSnmpInfo.emsIPAddress1;
    strMibData.emsIPAddress2 = strSnmpInfo.emsIPAddress2;
    //Store to Repeater
    // strMibData.emsIPAddress2 = inet_addr("106.243.250.69");
    // snprintf(rpt_ptr->ems1Ip,sizeof(rpt_ptr->ems1Ip),"%x",strMibData.emsIPAddress1);
    // snprintf(rpt_ptr->ems2Ip,sizeof(rpt_ptr->ems2Ip),"%x",strMibData.emsIPAddress1);
    memcpy(rpt_ptr->ems1Ip, &strMibData.emsIPAddress1, sizeof(strMibData.emsIPAddress1));
    memcpy(rpt_ptr->ems2Ip, &strMibData.emsIPAddress2, sizeof(strMibData.emsIPAddress2));
    
    printf("emsIPAddress2_: %x\n", strSnmpInfo.emsIPAddress2);
    memcpy(strMibData.gwAPNNumber, strSnmpInfo.gwAPNNumber, sizeof(strSnmpInfo.gwAPNNumber));
    memcpy(strMibData.gwUserID, strSnmpInfo.gwUserID, sizeof(strSnmpInfo.gwUserID));
    memcpy(strMibData.gwPassword, strSnmpInfo.gwPassword, sizeof(strSnmpInfo.gwPassword));

    // memcpy(rpt_ptr->ApnAddress,strMibData.gwAPNNumber,sizeof(strMibData.gwAPNNumber));
    // memcpy(rpt_ptr->ApnId_New,strMibData.gwUserID,sizeof(strMibData.gwUserID));
    // memcpy(rpt_ptr->ApnPassword,strMibData.gwPassword,sizeof(strMibData.gwPassword));

    // strMibData.heartbeatTime = strSnmpInfo.heartbeatTime;
    // memcpy(rpt_ptr->HeartbeatTime, &strMibData.heartbeatTime, sizeof(strMibData.heartbeatTime));

    // strMibData.heartbeatControl = strSnmpInfo.heartbeatControl;
    // strMibData.autoResetTime = strSnmpInfo.autoResetTime;
    strMibData.alarmDuration = strSnmpInfo.alarmDuration;
    strMibData.fwDownloadServerIPAddress = strSnmpInfo.fwDownloadServerIPAddress;
    memcpy(strMibData.fwDownloadFilePath, strSnmpInfo.fwDownloadFilePath, sizeof(strSnmpInfo.fwDownloadFilePath));
    memcpy(strMibData.fwName1, strSnmpInfo.fwName1, sizeof(strSnmpInfo.fwName1));
    memcpy(strMibData.fwDownloadServerUserID, strSnmpInfo.fwDownloadServerUserID, sizeof(strSnmpInfo.fwDownloadServerUserID));
    memcpy(strMibData.fwDownloadServerPassword, strSnmpInfo.fwDownloadServerPassword, sizeof(strSnmpInfo.fwDownloadServerPassword));
    strMibData.alarmMask.tempHighAlarmMask = strSnmpInfo.tempHighAlarmMask;
    // strMibData.alarmMask.IsolationAlarmMask  	  = strSnmpInfo.rfMaskInfo[0].IsolationAlarmMask;
    for (i = 0; i < 3; i++)
    {
        strMibData.alarmMask.bandAlarmMask[i].lowIsolationAlarmMask = strSnmpInfo.rfMaskInfo[i].lowIsolationAlarmMask;
        strMibData.alarmMask.bandAlarmMask[i].isolationSDAlarmMask 	    = strSnmpInfo.rfMaskInfo[i].isolationSDAlarmMask;
        strMibData.alarmMask.bandAlarmMask[i].pLLAlarmMask = strSnmpInfo.rfMaskInfo[i].pLLAlarmMask;
        strMibData.alarmMask.bandAlarmMask[i].dlOutputOverTargetAlarmMask     = strSnmpInfo.rfMaskInfo[i].dlOutputOverTargetAlarmMask;
        strMibData.alarmMask.bandAlarmMask[i].ulOutputOverTargetAlarmMask = strSnmpInfo.rfMaskInfo[i].ulOutputOverTargetAlarmMask; //
        strMibData.alarmMask.bandAlarmMask[i].dlInputOverSpecAlarmMask = strSnmpInfo.rfMaskInfo[i].dlInputOverSpecAlarmMask;
    }
    return (1);
}

/*
 * savesNMPInfo()
 * Filesystem
 */

void saveSnmpInfo()
{
    int i, fd;
    char fname[128];
    // FILE *fp;

    // Store To File System //
    printf("start save snmp data\n");
    printf("\n");

    memcpy(strSnmpInfo.repeaterModelName,strMibData.repeaterModelName,sizeof(strMibData.repeaterModelName));
    memcpy(strSnmpInfo.repeaterType, strMibData.repeaterType,sizeof(strMibData.repeaterType));
    memcpy(strSnmpInfo.repeaterMaker,strMibData.repeaterMaker,sizeof(strMibData.repeaterMaker));
    memcpy(strSnmpInfo.serialNumber,strMibData.serialNumber,sizeof(strMibData.serialNumber));
    memcpy(strSnmpInfo.firmwareVersion,strMibData.firmwareVersion,sizeof(strMibData.firmwareVersion));
    memcpy(strSnmpInfo.fpgaVersion,strMibData.fpgaVersion,sizeof(strMibData.fpgaVersion));
    memcpy(strSnmpInfo.modemType,strMibData.modemType,sizeof(strMibData.modemType));
    memcpy(strSnmpInfo.modemMaker,strMibData.modemMaker,sizeof(strMibData.modemMaker));
    memcpy(strSnmpInfo.modemVersion,strMibData.modemVersion,sizeof(strMibData.modemVersion));

    strSnmpInfo.emsIPAddress1 = strMibData.emsIPAddress1;
    strSnmpInfo.emsIPAddress2 = strMibData.emsIPAddress2;
    memcpy(strSnmpInfo.gwAPNNumber, strMibData.gwAPNNumber, sizeof(strMibData.gwAPNNumber));
    memcpy(strSnmpInfo.gwUserID, strMibData.gwUserID, sizeof(strMibData.gwUserID));
    memcpy(strSnmpInfo.gwPassword, strMibData.gwPassword, sizeof(strMibData.gwPassword));
    strSnmpInfo.tempHigh = strMibData.tempHigh;
    // strSnmpInfo.bandSelectStatus = strMibData.bandSelectStatus;
    strSnmpInfo.heartbeatTime = strMibData.heartbeatTime;
    // strSnmpInfo.heartbeatControl = strMibData.heartbeatControl;
    // strSnmpInfo.autoResetTime = strMibData.autoResetTime;
    strSnmpInfo.alarmDuration = strMibData.alarmDuration;
    strSnmpInfo.repeaterReset = strMibData.repeaterReset;
    strSnmpInfo.modemReset = strMibData.modemReset;
    //strSnmpInfo.fwDownload = strMibData.fwDownload;
    strSnmpInfo.fwDownloadServerIPAddress = strMibData.fwDownloadServerIPAddress;
    memcpy(strSnmpInfo.fwDownloadFilePath, strMibData.fwDownloadFilePath, sizeof(strMibData.fwDownloadFilePath));
    memcpy(strSnmpInfo.fwName1, strMibData.fwName1, sizeof(strMibData.fwName1));
    memcpy(strSnmpInfo.fwName2, strMibData.fwName2, sizeof(strMibData.fwName2));
    memcpy(strSnmpInfo.fwDownloadServerUserID, strMibData.fwDownloadServerUserID, sizeof(strMibData.fwDownloadServerUserID));
    memcpy(strSnmpInfo.fwDownloadServerPassword, strMibData.fwDownloadServerPassword, sizeof(strMibData.fwDownloadServerPassword));
    // strSnmpInfo.logFileDownload = strMibData.logFileDownload;
    strSnmpInfo.logFileUpload = strMibData.logFileUpload;
    memcpy(strSnmpInfo.logFilePath, strMibData.logFilePath, sizeof(strMibData.logFilePath));
    memcpy(strSnmpInfo.logFileName1, strMibData.logFileName1, sizeof(strMibData.logFileName1));
    memcpy(strSnmpInfo.logFileName2, strMibData.logFileName2, sizeof(strMibData.logFileName2));

    for (i = 0; i < 3; i++)
    {
        strSnmpInfo.rfMaskInfo[i].lowIsolationAlarmMask = strMibData.alarmMask.bandAlarmMask[i].lowIsolationAlarmMask;
        strSnmpInfo.rfMaskInfo[i].isolationSDAlarmMask =  strMibData.alarmMask.bandAlarmMask[i].isolationSDAlarmMask 	   ;
        strSnmpInfo.rfMaskInfo[i].pLLAlarmMask = strMibData.alarmMask.bandAlarmMask[i].pLLAlarmMask;
        strSnmpInfo.rfMaskInfo[i].dlOutputOverTargetAlarmMask =  strMibData.alarmMask.bandAlarmMask[i].dlOutputOverTargetAlarmMask ;
        strSnmpInfo.rfMaskInfo[i].ulOutputOverTargetAlarmMask = strMibData.alarmMask.bandAlarmMask[i].ulOutputOverTargetAlarmMask;
        strSnmpInfo.rfMaskInfo[i].dlInputOverSpecAlarmMask = strMibData.alarmMask.bandAlarmMask[i].dlInputOverSpecAlarmMask;
    }

    // Store
    memset((void *)fname, 0, sizeof(fname));
    sprintf(fname, "/firmware/data/%s", "snmpinfo");

    // Store To File System //
    fd = open(fname, O_WRONLY | O_SYNC | O_CREAT, 777);
    if (0 < fd)
    {
        write(fd, (char *)&strSnmpInfo, sizeof(strSnmpInfo));
    }
    else
    {
        printf("[save] snmpinfo open file fail\n");
    }
    close(fd);
}

/*
 * saveSnmpInfoDef()
 * Filesystem
 */
void saveSnmpInfoDef()
{
    int i;

    // Kddi Lakers IP,  DR Server IP
    // TODO: Hau

    strcpy(strMibData.repeaterModelName,"RBLN");
    strcpy(strMibData.repeaterType,"");
    strcpy(strMibData.repeaterMaker,"TJ");
    strcpy(strMibData.serialNumber,"SN");
    memcpy(strMibData.firmwareVersion,"1.00",sizeof(strMibData.firmwareVersion));
    memcpy(strMibData.fpgaVersion,"1.00",sizeof(strMibData.fpgaVersion));
    strcpy(strMibData.modemType,"EC25");
    strcpy(strMibData.modemMaker,"Quectel");
    strcpy(strMibData.modemVersion,"EC25JFAR06A06M4G");

    strMibData.emsIPAddress1 = inet_addr("13.125.147.26");//0x2401A8C0; // 192.168.1.36 
    strMibData.emsIPAddress2 = inet_addr("106.243.250.69"); // 192.168.1.107 
    printf("pass emsIPAddress2: %x\n", strSnmpInfo.emsIPAddress2);

    memset(strMibData.gwAPNNumber, 0, 20);
    strncpy(strMibData.gwAPNNumber, APN_MODEM, sizeof(APN_MODEM));
    // strncpy(strMibData.gwAPNNumber, "au.au-net.ne.jp", sizeof("au.au-net.ne.jp"));

    memset(strMibData.gwUserID, 0, 50);
    strncpy(strMibData.gwUserID, ID_USERNAME_MODEM, sizeof(ID_USERNAME_MODEM));

    memset(strMibData.gwPassword, 0, 20);
    strncpy(strMibData.gwPassword, ID_PASSWORD_MODEM, sizeof(ID_PASSWORD_MODEM));

    
    strMibData.heartbeatTime = 0x0100; //  0x0001 -> swap 0x0100 (1h)


    memcpy(rpt_ptr->ems1Ip, &strMibData.emsIPAddress1, sizeof(strMibData.emsIPAddress1));
    memcpy(rpt_ptr->ems2Ip, &strMibData.emsIPAddress2, sizeof(strMibData.emsIPAddress2));
    
    // memcpy(rpt_ptr->ApnAddress,strMibData.gwAPNNumber,sizeof(strMibData.gwAPNNumber));
    // memcpy(rpt_ptr->ApnId_New,strMibData.gwUserID,sizeof(strMibData.gwUserID));
    // memcpy(rpt_ptr->ApnPassword,strMibData.gwPassword,sizeof(strMibData.gwPassword));

    // memcpy(rpt_ptr->HeartbeatTime, &strMibData.heartbeatTime, sizeof(strMibData.heartbeatTime));

    // strMibData.heartbeatControl = 1;   // On : 1, off :0
    // strMibData.autoResetTime = 24;     // 24�ð��� �⺻���� ���Դϴ�. 24
    strMibData.alarmDuration = 1; // (1s)

    strMibData.fwDownloadServerIPAddress = 0;
    memset(strMibData.fwDownloadFilePath, 0, sizeof(strMibData.fwDownloadFilePath));
    memset(strMibData.fwName1, 0, sizeof(strMibData.fwName1));
    memset(strMibData.fwDownloadServerUserID, 0, sizeof(strMibData.fwDownloadServerUserID));
    memset(strMibData.fwDownloadServerPassword, 0, sizeof(strMibData.fwDownloadServerPassword));

    strSnmpInfo.tempHighAlarmMask = 0;
    for (i = 0; i < 3; i++)
    {
        strSnmpInfo.rfMaskInfo[i].lowIsolationAlarmMask = 0;
        strSnmpInfo.rfMaskInfo[i].isolationSDAlarmMask    = 0;
        strSnmpInfo.rfMaskInfo[i].pLLAlarmMask = 0;
        strSnmpInfo.rfMaskInfo[i].dlOutputOverTargetAlarmMask = 0;
        strSnmpInfo.rfMaskInfo[i].ulOutputOverTargetAlarmMask = 0;
        strSnmpInfo.rfMaskInfo[i].dlInputOverSpecAlarmMask = 0;
    }
    //Other Init Ready Trap
    strMibData.ready_trap = 0;

    saveSnmpInfo();
}



/* createTimer()
*/
int createTimer(timer_t *timerID, int sec, int msec )
{
     struct sigevent         te;
     struct itimerspec       its;
     struct sigaction        sa;
     int                     sigNo = SIGRTMIN;

      memset(&te, 0, sizeof(struct sigevent));

      /* Set up signal handler. */
      memset(&sa, 0, sizeof(struct sigaction));
      memset(&its, 0, sizeof(struct itimerspec));

     /* Set up signal handler. */
     sa.sa_flags = SA_SIGINFO;
     sa.sa_sigaction = timerHandler;
     sigemptyset(&sa.sa_mask);

     if (sigaction(sigNo, &sa, NULL) == -1) {
         printf("sigaction error\n");
         return -1;
     }

     /* Set and enable alarm */
     te.sigev_notify = SIGEV_SIGNAL;
     te.sigev_signo = sigNo;
     te.sigev_value.sival_ptr = timerID;
     if(timer_create(CLOCK_REALTIME, &te, timerID) == 0)
		printf("Modem Timer ID : %d \n",(int)*timerID);
	else
		printf("Modem Timer ID fail\n");

     its.it_interval.tv_sec = sec;
     its.it_interval.tv_nsec = msec * 1000000;  //50,000,000 = 50ms    , 1000ms

     its.it_value.tv_sec = sec;
     its.it_value.tv_nsec = msec * 1000000;
     timer_settime(*timerID, 0, &its, NULL);
     return 0;
 }

static void timerHandler(int sig, siginfo_t *si, void *uc )
{
    timer_t *tidp;

    tidp = (void**)(si->si_value.sival_ptr);

    if (*tidp == snmpEms_timerID )
        run_modem_timer();
//	if (*tidp == led_timerID )
//	    run_led_timer();
//	else 

}

int set_ipAddress_interface(const char *if_name, const char *ip_addr_str, const char *netmask_str, const char *gateway_str,int metric_val, int timeout_seconds ) {
    int sockfd;
    struct ifreq ifr;
    struct sockaddr_in *addr;
    time_t start_time = time(NULL);
    int interface_found = 0;
    // Loop in x seconds(timeout_seconds) to check active interface(usb2)
    while ((time(NULL) - start_time) < timeout_seconds) {
        sockfd = socket(AF_INET, SOCK_DGRAM, 0);
        if (sockfd < 0) {
            perror("socket creation failed in loop");
            return -1;
        }

        memset(&ifr, 0, sizeof(ifr));
        strncpy(ifr.ifr_name, if_name, IFNAMSIZ - 1);
        ifr.ifr_name[IFNAMSIZ - 1] = '\0';

        if (ioctl(sockfd, SIOCGIFFLAGS, &ifr) == 0) {
            printf("Interface '%s' found.\n", if_name);
            interface_found = 1;
            break; 
        } else {
            if (errno == ENODEV) {
                // "No such device", interface
                // printf("Interface '%s' not found yet (ENODEV), retrying...\n", if_name);
            } else {
                fprintf(stderr, "ioctl SIOCGIFFLAGS for '%s' failed with unexpected error during check\n", if_name);
                perror("SIOCGIFFLAGS details");
                close(sockfd);
                return -1; 
            }
        }
        close(sockfd); 
        sockfd = -1;   
        sleep(1);      // wait 1(s) for next loop
    }

    if (!interface_found) {
        printf("Timeout: Interface '%s' not found within %d seconds.\n", if_name, timeout_seconds);
        if (sockfd >= 0) close(sockfd); // Đảm bảo socket được đóng nếu vòng lặp thoát bất thường
        return -2; // Lỗi timeout
    }


    // --- Set IP address ---
    addr = (struct sockaddr_in *)&ifr.ifr_addr;
    addr->sin_family = AF_INET; // IPv4
    if (inet_pton(AF_INET, ip_addr_str, &addr->sin_addr) <= 0) {
        perror("inet_pton for IP address failed");
        close(sockfd);
        return -1;
    }

    if (ioctl(sockfd, SIOCSIFADDR, &ifr) < 0) {
        perror("ioctl SIOCSIFADDR failed");
        close(sockfd);
        return -1;
    }
    printf("Successfully set IP address %s for %s\n", ip_addr_str, if_name);

    // --- set Netmask ---
    addr = (struct sockaddr_in *)&ifr.ifr_netmask;
    addr->sin_family = AF_INET;
    if (inet_pton(AF_INET, netmask_str, &addr->sin_addr) <= 0) {
        perror("inet_pton for netmask failed");
        close(sockfd);
        return -1;
    }

    if (ioctl(sockfd, SIOCSIFNETMASK, &ifr) < 0) {
        perror("ioctl SIOCSIFNETMASK failed");
        close(sockfd);
        return -1;
    }
    printf("Successfully set netmask %s for %s\n", netmask_str, if_name);

    // (UP) interface ---
    if (ioctl(sockfd, SIOCGIFFLAGS, &ifr) < 0) {
        perror("ioctl SIOCGIFFLAGS failed");
        close(sockfd);
        return -1;
    }

    // 2. add IFF_UP to active interface
    ifr.ifr_flags |= IFF_UP;
    // ifr.ifr_flags |= (IFF_UP | IFF_RUNNING);

    // 3. 
    if (ioctl(sockfd, SIOCSIFFLAGS, &ifr) < 0) {
        perror("ioctl SIOCSIFFLAGS to bring up interface failed");
        close(sockfd);
        return -1;
    }
    printf("Successfully brought up interface %s\n", if_name);

     // ---Add Default Gateway ---
    if (gateway_str != NULL && *gateway_str != '\0') {
        printf("Adding default gateway %s via %s with metric %d...\n", gateway_str, if_name, metric_val);
        char command_buffer[256];
        snprintf(command_buffer, sizeof(command_buffer), "ip route add default via %s dev %s metric %d", gateway_str, if_name, metric_val);
        
        int result = system(command_buffer);
        if (result != 0) {
            fprintf(stderr, "Failed to add default gateway. Command was: '%s'\n", command_buffer);
        } else {
            printf("Successfully added default gateway.\n");
        }
    }

    close(sockfd); // close socket
    return 0;
}

int set_ipAddress_with_ifconfig(const char *if_name, const char *ip_addr, const char *netmask_addr) {
    char command[256];
    int status;
    snprintf(command, sizeof(command), "ifconfig %s down", if_name);
    status = system(command);
    if (status != 0) {
        fprintf(stderr, "Warning: Command '%s' returned status %d. Attempting to continue...\n", command, status);
    } else {
        printf("Interface %s brought down.\n", if_name);
    }

    snprintf(command, sizeof(command), "ifconfig %s %s netmask %s",
             if_name, ip_addr, netmask_addr);
    printf("Executing: %s\n", command);
    status = system(command);
    if (status != 0) {
        fprintf(stderr, "Error: Command '%s' failed (status: %d).\n", command, status);
        fprintf(stderr, "Failed to set IP address and netmask for %s.\n", if_name);
        return -1; 
    }
    printf("Successfully set IP: %s, Netmask: %s for %s.\n", ip_addr, netmask_addr, if_name);

    snprintf(command, sizeof(command), "ifconfig %s up", if_name);
    printf("Executing: %s\n", command);
    status = system(command);
    if (status != 0) {
        fprintf(stderr, "Error: Command '%s' failed (status: %d).\n", command, status);
        fprintf(stderr, "Failed to bring up interface %s.\n", if_name);
        return -2; 
    }
    printf("Interface %s brought up successfully.\n", if_name);
    printf("--- Configuration for %s finished ---\n", if_name);


    return 0; 
}

//DHCP
#define DHCP_SERVER_PORT 67
#define DHCP_CLIENT_PORT 68

// DHCP struct
// based on RFC 2131
struct dhcp_packet {
    uint8_t op;      // Message op code / message type. 1 = BOOTREQUEST, 2 = BOOTREPLY
    uint8_t htype;   // Hardware address type, see ARP section in "Assigned Numbers" RFC; e.g., '1' = 10mb ethernet.
    uint8_t hlen;    // Hardware address length (e.g. '6' for 10mb ethernet).
    uint8_t hops;    // Client sets to zero, optionally used by relay agents.
    uint32_t xid;    // Transaction ID, a random number.
    uint16_t secs;   // Filled in by client, seconds elapsed since client began address acquisition or renewal process.
    uint16_t flags;  // Flags.
    uint32_t ciaddr; // Client IP address; only filled in if client is in BOUND, RENEW or REBINDING state.
    uint32_t yiaddr; // 'your' (client) IP address.
    uint32_t siaddr; // IP address of next server to use in bootstrap; returned in DHCPOFFER, DHCPACK by server.
    uint32_t giaddr; // Relay agent IP address, used in booting via a relay agent.
    uint8_t chaddr[16]; // Client hardware address.
    uint8_t sname[64];  // Optional server host name, null terminated string.
    uint8_t file[128];  // Boot file name, null terminated string;
    uint32_t magic_cookie; // Magic cookie
    uint8_t options[308]; // Optional parameters field.
};

// Main function to detect a DHCP server
// interface_name: Name of the network interface to check (e.g., "eth0")
// timeout_seconds: Maximum waiting time (seconds)
// Returns:
//   1 if a server is detected
//   0 if no server is detected (timeout)
//  -1 if an error occurred
int detect_dhcp_server(const char *interface_name, int timeout_seconds) {
    int sockfd;
    struct sockaddr_in servaddr, cliaddr;
    struct dhcp_packet discover_packet;
    int broadcast_on = 1;
    int dhcp_server_found = 0;

    // --- Create UDP socket ---
    if ((sockfd = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP)) < 0) {
        perror("socket creation failed");
        return -1;
    }

    // --- Enable broadcast ---
    if (setsockopt(sockfd, SOL_SOCKET, SO_BROADCAST, &broadcast_on, sizeof(broadcast_on)) < 0) {
        perror("setsockopt SO_BROADCAST failed");
        close(sockfd);
        return -1;
    }

    // --- Bind socket to a specific network interface ---
    // This ensures packets only go out from this interface.
    if (setsockopt(sockfd, SOL_SOCKET, SO_BINDTODEVICE, interface_name, strlen(interface_name)) < 0) {
        perror("setsockopt SO_BINDTODEVICE failed");
        fprintf(stderr, "Error: Could not bind to interface '%s'. Please run as root.\n", interface_name);
        close(sockfd);
        return -1;
    }

    // --- Configure client address for binding ---
    // Listen on any IP, at the DHCP client port
    memset(&cliaddr, 0, sizeof(cliaddr));
    cliaddr.sin_family = AF_INET;
    cliaddr.sin_addr.s_addr = INADDR_ANY;
    cliaddr.sin_port = htons(DHCP_CLIENT_PORT);

    if (bind(sockfd, (const struct sockaddr *)&cliaddr, sizeof(cliaddr)) < 0) {
        perror("bind failed");
        close(sockfd);
        return -1;
    }

    // --- Create DHCPDISCOVER packet ---
    memset(&discover_packet, 0, sizeof(discover_packet));
    discover_packet.op = 1; // BOOTREQUEST
    discover_packet.htype = 1; // Ethernet
    discover_packet.hlen = 6;  // 6-byte MAC address
    discover_packet.xid = htonl(rand()); // Random Transaction ID
    discover_packet.flags = htons(0x8000); // Broadcast flag
    // Simulate a MAC address (you can get the real MAC address of the interface)
    // 00:01:02:03:04:05
    discover_packet.chaddr[0] = 0x00;
    discover_packet.chaddr[1] = 0x01;
    discover_packet.chaddr[2] = 0x02;
    discover_packet.chaddr[3] = 0x03;
    discover_packet.chaddr[4] = 0x04;
    discover_packet.chaddr[5] = 0x05;
    
    discover_packet.magic_cookie = htonl(0x63825363); // Magic cookie
    
    // Add necessary options
    int option_idx = 0;
    // Option 53: DHCP Message Type = DHCPDISCOVER
    discover_packet.options[option_idx++] = 53;
    discover_packet.options[option_idx++] = 1; // length
    discover_packet.options[option_idx++] = 1; // 1 = DHCPDISCOVER
    
    // Option 255: End
    discover_packet.options[option_idx++] = 255;

    // --- Configure broadcast address to send the packet ---
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(DHCP_SERVER_PORT);
    servaddr.sin_addr.s_addr = INADDR_BROADCAST; // Send to 255.255.255.255

    // --- Send DHCPDISCOVER packet ---
    printf("Sending DHCPDISCOVER on interface %s...\n", interface_name);
    if (sendto(sockfd, &discover_packet, sizeof(discover_packet), 0,
               (const struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("sendto failed");
        close(sockfd);
        return -1;
    }

    // --- Wait for DHCPOFFER response ---
    // Set timeout for receiving data
    struct timeval tv;
    tv.tv_sec = timeout_seconds;
    tv.tv_usec = 0;
    if (setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, (const char *)&tv, sizeof(tv)) < 0) {
        perror("setsockopt SO_RCVTIMEO failed");
        close(sockfd);
        return -1;
    }

    printf("Waiting for DHCPOFFER for %d seconds...\n", timeout_seconds);
    char recv_buf[1500];
    int n = recvfrom(sockfd, recv_buf, sizeof(recv_buf), 0, NULL, NULL);

    if (n < 0) {
        if (errno == EAGAIN || errno == EWOULDBLOCK) {
            // This is a timeout error, meaning no server replied
            dhcp_server_found = 0;
        } else {
            // Other error
            perror("recvfrom failed");
            dhcp_server_found = -1;
        }
    } else {
        // A packet was received! Need to check if it's a DHCPOFFER.
        struct dhcp_packet *offer_packet = (struct dhcp_packet *)recv_buf;
        if (offer_packet->op == 2) { // BOOTREPLY
            // Check option 53 to confirm it's a DHCPOFFER
            // (Option parsing code is more complex, here we assume any BOOTREPLY means a server exists)
            printf("Received a BOOTREPLY packet! DHCP server found.\n");
            dhcp_server_found = 1;
        }
    }

    close(sockfd);
    return dhcp_server_found;
}


#define LINK_STATUS_ERROR -1
#define LINK_STATUS_DOWN   0
#define LINK_STATUS_UP     1

int check_eth0_link_status(void) {
    FILE *fp;
    const char *carrier_path = "/sys/class/net/eth0/carrier";
    // int status;
    char status_char;

    fp = fopen(carrier_path, "r");
    if (fp == NULL) {
        perror("can not open /sys/class/net/eth0/carrier");
        return LINK_STATUS_ERROR;
    }

    if (fread(&status_char, 1, 1, fp) != 1) {
        fprintf(stderr, "Error read status eth0.\n");
        fclose(fp);
        return LINK_STATUS_ERROR;
    }

    fclose(fp);

    if (status_char == '1') {
        return LINK_STATUS_UP;
    } else {
        return LINK_STATUS_DOWN;
    }
}

int previous_status = LINK_STATUS_ERROR; 
void start_stop_dhcp_dns()
{
    int current_status = 0;
    if (current_status != previous_status) {
        if (current_status == LINK_STATUS_UP) {
            printf("eth0 up\n");
            int resDHCPStatus = detect_dhcp_server("eth0",5);
            if(resDHCPStatus == 0) //no dhcp
            {
                system("/etc/init.d/start_dhcpd_dns.sh &");
            }
        } else if (current_status == LINK_STATUS_DOWN) {
            printf("eth0 down\n");
            system("/etc/init.d/stop_dhcpd_dns.sh &");
        } else {
            fprintf(stderr, "error eth0 status...\n");
            return;
        }
        previous_status = current_status;
    }
}

// int check_connection_with_ping() {
//     // printf("Checking network connection by pinging 8.8.8.8...\n");
//     // Ping 1 packet and wait maximum 5s, try to ping 5 times
//     int i = 0;
//     for(i = 0; i < 5; i++)
//     {
//         syslog(LOG_INFO, "Thread %ld:  Connection check: system time %d", pthread_self(),i);
//         int result = system("ping -c 1 -W 5 8.8.8.8 > /dev/null 2>&1");
        
//         if (result == 0) {
//             syslog(LOG_INFO, "Thread %ld:  Connection check: SUCCESS", pthread_self());
//             // printf("Connection check: SUCCESS\n");
//             return 1;
//         } else {
//             sleep(1);
//         }
//     }
//     syslog(LOG_INFO, "Thread %ld:  check_connection_with_ping Connection check: FAILED", pthread_self());
//     printf("Connection check: FAILED\n");
//     return -1;
// }


int check_connection_with_ping() {
    int i;
    for (i = 0; i < 3; i++) {
        pid_t pid = fork();

        if (pid == -1) {
           // syslog(LOG_ERR, "fork() failed: %m");
            return -1;
        }

        if (pid == 0) {
            int fd_null = open("/dev/null", O_WRONLY);
            if (fd_null != -1) {
                dup2(fd_null, STDOUT_FILENO); 
                dup2(fd_null, STDERR_FILENO); 
                close(fd_null);
            }
            
            execlp("ping", "ping", "-c", "1", "-W", "5", "8.8.8.8", (char*)NULL);
            
            _exit(127); 
        }

        int status;
        if (waitpid(pid, &status, 0) == pid) {
            if (WIFEXITED(status)) {
                int exit_status = WEXITSTATUS(status);
                if (exit_status == 0) {
                    //syslog(LOG_INFO, "Thread %ld: Connection check: SUCCESS", pthread_self());
                    return 1; // Ping successful
                }
            }
        }
        
        // ping failed
        sleep(1);
    }
    
 //   syslog(LOG_WARNING, "Thread %ld: Connection check: FAILED after 5 attempts", pthread_self());
    return -1;
}

extern is_modem_registered;
void run_AtCmd(void) 
{
/*	1. AT+QENG="servingcell"		( Modem Attached PCI/channel/PLMN/RSSI/RSRP/SINR/RSRQ)
	In the case of LTE mode:
	+QENG: "servingcell",<state>,"LTE",<is_tdd>,<mcc>,<m
	nc>,<cellID>,<pcid>,<earfcn>,<freq_band_ind>,<ul_band
	width>,<dl_bandwidth>,<tac>,<rsrp>,<rsrq>,<rssi>,<sin
	r>,<srxlev>
	OK
                  
RBLN>
AT CMD:AT+QENG="servingcell"
+QENG: "servingcell","NOCONN","LTE","FDD",<mcc>452,<mnc>04,<cellID>50EC401,<pcid>122,<earfcn>1700,<freq_band_ind>3,<ul_band
	width>5,<dl_bandwidth>5,<tac>32ED,<rsrp>-99,<rsrq>-11,<rssi>-67,<sin
	r>7,<srxlev>26                  
                                    
*/	

/*	2. xxxx		(Read Tx Power, However, this is possible in version 01.008.) 

For Modem TX Power, a separate command is used.
The reason is that the existing AT command for reading Tx power does not provide an accurate Tx power value, so we requested Quectel to provide the value we need separately.

	
*/	
	
	
}


void init_AtCmd(void) 
{
//     int res = 0, i;	
// /*	1. AT  (
// 	 If the response is OK, the modem is operating normally. Proceed to the next command. 
// 	 If not, issue the AT command again. Up to 10 times.
// 	Response time 300ms
// */
//     for(i = 0; i < 10; i++)
//     { 
//         res = AtCommand("at");
        
//         if(res > 0) break;
//         else
//         {
//             sleep(1);
//         }
//     }

// /*	2. ATE1 (Set to ECHO mode. Set to 1 to distinguish AT command responses in the API.)
// 	Response time 300ms
// */

//     res = AtCommand("ate1");

// /*	2. AT+QCFG ="usbnet" (Read RNDIS Modem)
// 		AT+QCFG ="usbnet",3 (write RNDIS Modem)

// 	When this command is executed, it is saved in the modem.
// 		First, check the value already set in the modem.
// 		If it is the same as the value you want to set, do not set it.
					
// 	Response time 300ms
// */
//     printf("Check and Init USBNET\n");
//     for(i = 0; i < 10; i++)
//     { 
//         res = AtCommand("rwusbnet"); //Read, check and update RNDIS into USBNET() function
//         if(res > 0)
//         {
//             printf("=>Init USBNET Successful\n");
//             break;
//         }
//         else
//         {
//             sleep(2);
//         }
//     }

// /*	11.  xxxxx (Modem usage band settings.)
// 	This is related to the Amp settings for each band of the repeater.
// 	When RF User Amp is On for a band, enable the modem to use that band.
// 	Conversely, when it is Off, disable its use.

// 	Please use this command with caution.
// 	It plays a very important role in network connection. This is because it affects the network connection time.

// 	When this command is executed, it is saved in the modem.
// 		First, check the value already set in the modem.
// 		If it is the same as the value you want to set, do not set it.
// 	Response time ?? ms
//     [Hau]=> default will check and active 3 bands(band1(2.1), band3(1.7) and Band18(800M))
// */
//     res = AtCommand("rwband");  //Read, check and update band into BAND() function
// 	sleep(8);
//     initBandFlag = 1;

//     printf("Waiting for network registration ...\n");
//     while(1)
//     {
//         if(is_modem_registered == 1)
//         {
//             printf("=> SUCCESS: Modem registered!\n");
//             break;
//         }else
//         {
//             sleep(1);
//         }
//     }
// /*	3. AT+GMI	(Read manufacturer information )
// 	Response time 300ms
// */
//     for(i = 0; i < 10; i++)
//     {
//         res = AtCommand("gmi");
//         if(res > 0)
//         {
//             printf("=>AT+GMI Successful\n");
//             break;
//         }
//         else
//         {
//             sleep(2);
//         }
//     }

// /*	4. AT+GMM	(Read Model  name )
// 	Response time 300ms
// */
//     res = AtCommand("gmm");
// 	sleep(1);

// /*	5. AT+GMR	(Read Model  version )
// 	Response time 300ms
// */
//     res = AtCommand("gmr");
// 	sleep(1);
	
//     res = AtCommand("ver");
// 	sleep(1);
// /*	6. AT+GSN	(Read IMEI )
// 	Response time 300ms
// */
//     res = AtCommand("imei");
// 	sleep(1);
// /*	7. AT+CNUM	(Read USIM number )
// 	Response time 300ms
// */
//     res = AtCommand("cnum");
// 	sleep(1);

// /*	8. AT+QCCID	(Read USIM ICCID )
// 	Response time 300ms
// */
//     res = AtCommand("iccid");
// 	sleep(1);
// /*	9. AT+CGDCONT?	(Read APN Address)
// 		AT+CGDCONT=1,\"IPV4V6\",\"m2m4biz.softbank\"   ( Write APN Address)
// 	Please use this command with caution.
// 	It plays a very important role in network connection. This is because it affects the network connection time.

// 	When this command is executed, it is saved in the modem.
// 		First, check the value already set in the modem.
// 		If it is the same as the value you want to set, do not set it.
	
// 	Response time ?? ms
// */
// 	res = AtCommand("rwapnip"); //Read, check and update APN into CGDCONT() function
// 	sleep(1);

// 	if(init_apn_flag1 == 1) {
// 		setCGDCONT();
// 		sleep(3);
// 	}

// /*	10. xxxxx	(Read APN ID/PW) and 
// 				(Write APN ID/PW)
// 	Please use this command with caution.
// 	It plays a very important role in network connection. This is because it affects the network connection time.

// 	When this command is executed, it is saved in the modem.
// 		First, check the value already set in the modem.
// 		If it is the same as the value you want to set, do not set it.
// 	Response time ?? ms
// */
//  	res = AtCommand("rwapnid");  //Read, check and update APN into QCPDPP() function
// 	sleep(1);
// 	if(init_apn_flag2 == 1) {
// 		setQCPDPP();
// 		sleep(3);
// 	}

// 	getCREG();
// 	sleep(2);

// 	getCGATT();
// 	sleep(2);
// 	setCGATT();
// 	sleep(3);

// 	setQIACT();	// RMNET+ Q-CM 방식에서 이걸 사용하지 말라,라고 Quectel에서 내용옴.
// 	sleep(3);

// /* Read Modem IP address*/   
// 	res = AtCommand("qiact?"); 	// RMNET+ Q-CM 방식에서 이걸 사용하지 말라,라고 Quectel에서 내용옴.
// 	sleep(2);
	
// /* 12 LTE info */
//     res = AtCommand("info");
// 	sleep(2);

}

void reConnect_modem(void) 
{
// 	getCGATT();
// 	sleep(2);
// 	setCGATT();
// 	sleep(2);
// 	getCGATT();
// 	sleep(2);
// 	setQIACT();	// RMNET+ Q-CM 방식에서 이걸 사용하지 말라,라고 Quectel에서 내용옴.
// 	sleep(2);

// 	AtCommand("qiact?"); 	// RMNET+ Q-CM 방식에서 이걸 사용하지 말라,라고 Quectel에서 내용옴.
// 	sleep(2);
	
// /* 12 LTE info */
//     AtCommand("info");
// 	sleep(2);
}

// QMI + quectel-CM 환경에서는 IP/넷마스크를 직접 설정하지 않습니다.
// quectel-CM이 wwan0에 IP/라우트/DNS를 넣어주고, 이 함수는 그 상태를 기다려 확인만 합니다.
int ensure_wwan_ready_and_route(const char *if_name,
                                const char *gateway_str, // NULL이면 라우트 보정 생략
                                int metric_val,
                                int timeout_seconds)
{
    int sockfd = -1;
    struct ifreq ifr;
    time_t start = time(NULL);
    int iface_found = 0;
	struct ifaddrs *ifa;

    // 0) 인터페이스 등장 대기 (예: wwan0)
    while ((time(NULL) - start) < timeout_seconds) {
        sockfd = socket(AF_INET, SOCK_DGRAM, 0);
        if (sockfd < 0) {
            perror("socket");
            return -1;
        }
        memset(&ifr, 0, sizeof(ifr));
        strncpy(ifr.ifr_name, if_name, IFNAMSIZ - 1);

        if (ioctl(sockfd, SIOCGIFFLAGS, &ifr) == 0) {
            iface_found = 1;
            break;
        } else if (errno != ENODEV) {
            perror("SIOCGIFFLAGS");
            close(sockfd);
            return -1;
        }
        close(sockfd);
        sockfd = -1;
        sleep(1);
    }
    if (!iface_found) {
        fprintf(stderr, "Timeout: interface '%s' not found within %d sec\n", if_name, timeout_seconds);
        if (sockfd >= 0) close(sockfd);
        return -2;
    }

    // 1) 인터페이스 UP 보장
    if (ioctl(sockfd, SIOCGIFFLAGS, &ifr) < 0) {
        perror("SIOCGIFFLAGS(up)");
        close(sockfd);
        return -1;
    }
    if (!(ifr.ifr_flags & IFF_UP)) {
        ifr.ifr_flags |= IFF_UP;
        if (ioctl(sockfd, SIOCSIFFLAGS, &ifr) < 0) {
            perror("SIOCSIFFLAGS(up)");
            close(sockfd);
            return -1;
        }
    }
    close(sockfd);

    // 2) quectel-CM이 부여한 IPv4가 붙을 때까지 대기
    start = time(NULL);
    char ip_str[INET_ADDRSTRLEN] = {0};
    while ((time(NULL) - start) < timeout_seconds) {
        struct ifaddrs *ifaddr = NULL;
        if (getifaddrs(&ifaddr) == 0) {
            for (ifa = ifaddr; ifa; ifa = ifa->ifa_next) {
                if (!ifa->ifa_name || !ifa->ifa_addr) continue;
                if (strcmp(ifa->ifa_name, if_name) != 0) continue;
                if (ifa->ifa_addr->sa_family == AF_INET) {
                    struct sockaddr_in *sin = (struct sockaddr_in *)ifa->ifa_addr;
                    if (inet_ntop(AF_INET, &sin->sin_addr, ip_str, sizeof(ip_str))) {
                        // 0.0.0.0이 아닌 유효 IPv4만 인정
                        if (strcmp(ip_str, "0.0.0.0") != 0) {
                            // OK
                            break;
                        }
                    }
                }
            }
            freeifaddrs(ifaddr);
        }
        if (ip_str[0] != '\0') break;
        sleep(1);
    }
    if (ip_str[0] == '\0') {
        fprintf(stderr, "Timeout: no IPv4 on %s within %d sec\n", if_name, timeout_seconds);
        return -3;
    }
    printf("wwan ready: %s has IPv4 %s\n", if_name, ip_str);

    // 3) (선택) 기본 라우트 보정
    if (gateway_str && *gateway_str) {
        char cmd[256];
        // 이미 라우트가 있을 수 있으니 replace 사용
        snprintf(cmd, sizeof(cmd),
                 "ip route replace default via %s dev %s metric %d",
                 gateway_str, if_name, metric_val);
        int rc = system(cmd);
        if (rc != 0) {
            fprintf(stderr, "WARN: route replace failed (cmd: %s, rc=%d)\n", cmd, rc);
            // 치명적 에러로 보진 않음
        } else {
            printf("default route via %s set on %s (metric %d)\n", gateway_str, if_name, metric_val);
        }
    }

    return 0;
}

////////////////////////////////////////////////////////
////////////////////////////////////////////////////////
////////////////////////////////////////////////////////

static int wait_for_wwan_device_present(const char *ifname, int timeout_secs) {
    const char *fmt = "/sys/class/net/%s";
    char path[128];
    snprintf(path, sizeof(path), fmt, ifname);

    time_t start = time(NULL);
    while (access(path, F_OK) != 0) {
        if ((int)(time(NULL) - start) >= timeout_secs) {
            return -1; // not present within timeout
        }
        usleep(200 * 1000); // 200ms
    }
    return 0;
}

static int set_if_up(const char *ifname) {
    int fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (fd < 0) return -1;

    struct ifreq ifr;
    memset(&ifr, 0, sizeof(ifr));
    strncpy(ifr.ifr_name, ifname, IFNAMSIZ - 1);

    if (ioctl(fd, SIOCGIFFLAGS, &ifr) < 0) {
        close(fd);
        return -1;
    }
    ifr.ifr_flags |= IFF_UP | IFF_RUNNING;

    if (ioctl(fd, SIOCSIFFLAGS, &ifr) < 0) {
        close(fd);
        return -1;
    }
    close(fd);
    return 0;
}

/* 필요 시: MTU를 미리 맞춰두고 싶다면 */
static int set_if_mtu(const char *ifname, int mtu) {
    int fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (fd < 0) return -1;

    struct ifreq ifr;
    memset(&ifr, 0, sizeof(ifr));
    strncpy(ifr.ifr_name, ifname, IFNAMSIZ - 1);
    ifr.ifr_mtu = mtu;

    int rc = ioctl(fd, SIOCSIFMTU, &ifr);
    close(fd);
    return rc;
}


/*  init_snmp_ems(void)
@@@ The reason for configuring AT first is to configure RNDIS. SNMP can only be used if RNDIS is configured.

 0. Setting Quectel Modem AT Commands
 	- Important note.
		1. Do not configure the Modem items under any circumstances. First, read the values already configured in the Modem. If the values are the same as those you want to configure, do not configure them.
		- Band configuration command
		- APN configuration command
		- RNDIS configuration command

 1.	Set to USB2 Ethernet and assign an IP address.

 2. Read stored values

 3. Convert SNMP values that cannot be used directly as string values to int type.(For example, heartbeat period, alarm check period, etc.)

 4. Create snmp_main thread.

 5. SNMP Function Timer
	- 5s Reason for setting 5 seconds: 
		A: AT commands must be processed periodically.

	- Unlike IP3, the reason for executing Timer without checking Network Attach is as follows:
		A: The timing of RBLN alarm generation and cancellation is the same for alarms generated by LMT and traps sent by SNMP.
		A: To handle alarm checks in one place without separating them into Repeater Task and SNMP task. Modified because alarms must operate separately from Modem.

*/
extern getCurrentBandIndex(void);
void init_snmp_ems(void)
{
//     unsigned char low, high;
//     int  i;
//     int flagCheckPing = 0;
//     int	reinit_flag = 0;

// 	strMibData.ready_trap = 2; //init value

//     /* Init data emsIP, APN
//     */	
// 	getRepeaterInfo();

//     /* 3 Convert SNMP values that cannot be used directly as string values to int type.
// 	*/
// 	// convert HeartBeat duration 
// 	high = (unsigned char)(strMibData.heartbeatTime & 0xff);
// 	low = (unsigned char)(strMibData.heartbeatTime >> 8 & 0xff);
// 	heartbeatDuration = high * 60 * 60 + low * 60;
//     memcpy(rpt_ptr->HeartbeatTime, &strMibData.heartbeatTime, sizeof(strMibData.heartbeatTime));
// 	printf("heartbeatDuration %d\n",heartbeatDuration);

// #if (USBNET_TYPE == 0)        // RMNET
// 	printf("Firmware RMnet Mode\n");
// #elif (USBNET_TYPE == 3)      // RNDIS
// 	printf("Firmware RNDIS Mode\n");
// 	/* 0. Set to USB2 Ethernet and assign an IP address.
// 	*/
// 	const char *interface_name = "usb2";         // modem interface
// 	const char *ip_address     = "192.168.225.38"; // modem Ip address
// 	const char *netmask_address= "255.255.255.0"; // modem netmask
// 	const char *default_gateway= "192.168.225.1"; // modem netmask
// 	const int metric_val = 200; // Metric value
// #else      // 
// 	printf("Firmware RNDIS Mode\n");
// 	/* 0. Set to USB2 Ethernet and assign an IP address.
// 	*/
// 	const char *interface_name = "usb2";         // modem interface
// 	const char *ip_address     = "192.168.225.38"; // modem Ip address
// 	const char *netmask_address= "255.255.255.0"; // modem netmask
// 	const char *default_gateway= "192.168.225.1"; // modem netmask
// 	const int metric_val = 200; // Metric value
// #endif

//     /* 
//     1. Setting Quectel Modem AT Commands	
// 	*/
//     //Notes: Waiting time >= 15s to active Modem
//    /* - When starting RBLN.bin, the LTE modem has been reset by MODEM_POWERKEY_PIN
//       - Before the modem reset is complete, we have to wait for the modem to boot
//       - The set_ipAddress_interface() function will use a timer to check when the Usb2 interface is available, it will start configuring the IP address and exit the function 
//       - I tested the LTE modem, it took about 15 seconds to boot up. 
//     */
//     printf("Wait 20 seconds to start the LTE Modem ...\n");
//     sleep(20); // Waiting time >= 15s to active Modem
//     init_AtCmd();

//     gBandSelectInit = rpt_ptr->ModemBandSelect;
//     // int resIdx = getCurrentBandIndex();
//     // gBandSelectInit = resIdx;
//     // printf("Current Band Index getCurrentBandIndex %d\n",resIdx);

// reconnect:
// 	if (reinit_flag) {
// 		reConnect_modem();
// 		reinit_flag = 0;
// 	}

// #if (USBNET_TYPE == 0)        // RMNET
//     // 3) quectel-CM 실행 (QMI/RMNET; wwan0에 IP/Route/DNS를 quectel-CM이 적용)
// 	if (qcm_start_ex(CM_PATH, APN_NAME, APN_USER, APN_PASS, APN_AUTH, WWAN_IFACE, /*wait_dev_secs*/WWAN_WAIT_SECS, 2) != 0) {
// 		fprintf(stderr, "ERROR: qcm_start() failed\n");
// 		reinit_flag = 1;
// 		goto	reconnect;
// 	}	
// 	// 4) wwan0이 실제 IPv4를 가질 때까지 대기 (gateway는 NULL 권장: quectel-CM이 이미 설정)
// 	if (ensure_wwan_ready_and_route(WWAN_IFACE, /*gateway_str*/NULL, /*metric*/10, /*timeout*/WWAN_WAIT_SECS) != 0) {
// 		fprintf(stderr, "ERROR: WWAN not ready on %s\n", WWAN_IFACE);
// 		qcm_stop();   // CM 실행을 되돌림
// 		reinit_flag = 1;
// 		goto	reconnect;
// 	}
// 	printf("Network interface %s is ready.\n", WWAN_IFACE);
// #elif (USBNET_TYPE == 3)      // RNDIS
// 	if (set_ipAddress_interface(interface_name, ip_address, netmask_address,default_gateway,metric_val,50) != 0) {
// 		fprintf(stderr, "Failed to configure network interface %s.\n", interface_name);
// 		reinit_flag = 1;
// 		goto	reconnect;
// 	}
// 	printf("Network interface %s configured successfully.\n", interface_name);
// #else      // 
// 	if (set_ipAddress_interface(interface_name, ip_address, netmask_address,default_gateway,metric_val,50) != 0) {
// 		fprintf(stderr, "Failed to configure network interface %s.\n", interface_name);
// 		reinit_flag = 1;
// 		goto	reconnect;
// 	}
// 	printf("Network interface %s configured successfully.\n", interface_name);
// #endif

//     sleep(2);
//     /*
//     1.1 Check internet connection until internet is available
//     */
//     // while (1)
//     // {
//     //    if(check_connection_with_ping() == 1)
//     //    {
//     //     printf("Internet Network is up.\n\n");
//     //     break;
//     //    }else
//     //    {
//     //     sleep(1);
//     //     if(flagCheckPing == 0)
//     //     {
//     //         printf("Waiting Internet Network...\n\n");
//     //         flagCheckPing = 1;
//     //     }
//     //    }
//     // }

//     //***********get NTP and update RTC**********//
//     // for (i = 0; i < num_ntp_servers; ++i) {
//     //     if (update_time_from_ntp_and_set_rtc(ntp_servers_to_try[i], rtc_dev) == 0) {
//     //         printf("Time synchronization successful with %s.\n\n", ntp_servers_to_try[i]);
//     //         break; // Exit loop on first successful sync
//     //     } else {
//     //         printf("\nFailed to synchronize with %s.\n\n", ntp_servers_to_try[i]);
//     //     }
//     // }
//     if (update_time_from_modem_and_set_rtc(rtc_dev) != 0) {
//         printf("Warning: Failed to synchronize time from modem.\n");
//         // Decide how to handle this failure (e.g., retry later, use last known time)
//     }

//     /*******End NTP and RTC*********/
// 	/* 4. Create snmp_main thread.
// 	*/	 
// 	pthread_create(&thread_t, NULL, (void *)&snmp_main, NULL); // snmp

// 	/* 5. SNMP Function Timer
// 		- 5s Reason for setting 5 seconds: 
// 	  		=> AT commands must be processed periodically.

// 	 	- Unlike IP3, the reason for executing Timer without checking Network Attach is as follows:
// 	  		=> The timing of RBLN alarm generation and cancellation is the same for alarms generated by LMT and traps sent by SNMP.
// 	  		=> To handle alarm checks in one place without separating them into Repeater Task and SNMP task. Modified because alarms must operate separately from Modem.	  		
// 	*/     
//     // printf("createTimer \n");
//     // createTimer(&snmpEms_timerID, 5, 0);   
//     pthread_t timer_thread_id;
//     printf("Creating dedicated periodic task thread...\n");
//     if (pthread_create(&timer_thread_id, NULL, periodic_task_thread, NULL) != 0) {
//         perror("Failed to create periodic task thread");
//         // quectel-CM도 같이 정리
// #if (USBNET_TYPE == 0)        // RMNET
// 		qcm_stop();
// 		exit(EXIT_FAILURE);        
// #elif (USBNET_TYPE == 3)      // RNDIS

// #else      // 

// #endif

//    }
}


void init_snmp_ems_again(void)
{
//     unsigned char low, high;
//     int  i;
//     int flagCheckPing = 0;
//     /* Init data emsIP, APN
//     */	
// 	getRepeaterInfo();

//     /* 3 Convert SNMP values that cannot be used directly as string values to int type.
// 	*/
// 	// convert HeartBeat duration 
// 	high = (unsigned char)(strMibData.heartbeatTime & 0xff);
// 	low = (unsigned char)(strMibData.heartbeatTime >> 8 & 0xff);
// 	heartbeatDuration = high * 60 * 60 + low * 60;
//     memcpy(rpt_ptr->HeartbeatTime, &strMibData.heartbeatTime, sizeof(strMibData.heartbeatTime));
// 	printf("heartbeatDuration %d\n",heartbeatDuration);

// #if (USBNET_TYPE == 0)        // RMNET
// 	printf("Firmware RMnet Mode\n");
// #elif (USBNET_TYPE == 3)      // RNDIS
// 	printf("Firmware RNDIS Mode\n");
// 	/* 0. Set to USB2 Ethernet and assign an IP address.
// 	*/
// 	const char *interface_name = "usb2";         // modem interface
// 	const char *ip_address     = "192.168.225.38"; // modem Ip address
// 	const char *netmask_address= "255.255.255.0"; // modem netmask
// 	const char *default_gateway= "192.168.225.1"; // modem netmask
// 	const int metric_val = 200; // Metric value
// #else      // 
// 	printf("Firmware RNDIS Mode\n");
// 	/* 0. Set to USB2 Ethernet and assign an IP address.
// 	*/
// 	const char *interface_name = "usb2";         // modem interface
// 	const char *ip_address     = "192.168.225.38"; // modem Ip address
// 	const char *netmask_address= "255.255.255.0"; // modem netmask
// 	const char *default_gateway= "192.168.225.1"; // modem netmask
// 	const int metric_val = 200; // Metric value
// #endif

//     /* 
//     1. Setting Quectel Modem AT Commands	
// 	*/
//     //Notes: Waiting time >= 15s to active Modem
//    /* - When starting RBLN.bin, the LTE modem has been reset by MODEM_POWERKEY_PIN
//       - Before the modem reset is complete, we have to wait for the modem to boot
//       - The set_ipAddress_interface() function will use a timer to check when the Usb2 interface is available, it will start configuring the IP address and exit the function 
//       - I tested the LTE modem, it took about 15 seconds to boot up. 
//     */
//     printf("Wait 20 seconds to start the LTE Modem ...\n");
//     sleep(20); // Waiting time >= 15s to active Modem
//     init_AtCmd();

//     #if 0
//     gBandSelectInit = 0;
//     int resIdx = getCurrentBandIndex();
//     gBandSelectInit = resIdx;
//     printf("Current Band Index getCurrentBandIndex %d\n",resIdx);
//     #else
//     gBandSelectInit = rpt_ptr->ModemBandSelect;
//     #endif

// #if (USBNET_TYPE == 0)        // RMNET
//     // 3) quectel-CM 실행 (QMI/RMNET; wwan0에 IP/Route/DNS를 quectel-CM이 적용)
//     //kill existing quectel-cm first
//     qcm_stop();
//     //start quectel-cm
// 	if (qcm_start_ex(CM_PATH, APN_NAME, APN_USER, APN_PASS, APN_AUTH, WWAN_IFACE, /*wait_dev_secs*/WWAN_WAIT_SECS, 2) != 0) {
// 		fprintf(stderr, "ERROR: qcm_start() failed\n");
// 		return;
// 	}	
// 	// 4) wwan0이 실제 IPv4를 가질 때까지 대기 (gateway는 NULL 권장: quectel-CM이 이미 설정)
// 	if (ensure_wwan_ready_and_route(WWAN_IFACE, /*gateway_str*/NULL, /*metric*/10, /*timeout*/WWAN_WAIT_SECS) != 0) {
// 		fprintf(stderr, "ERROR: WWAN not ready on %s\n", WWAN_IFACE);
// 		qcm_stop();   // CM 실행을 되돌림
// 		return;
// 	}
// 	printf("Network interface %s is ready.\n", WWAN_IFACE);
// #elif (USBNET_TYPE == 3)      // RNDIS
// 	if (set_ipAddress_interface(interface_name, ip_address, netmask_address,default_gateway,metric_val,50) != 0) {
// 		fprintf(stderr, "Failed to configure network interface %s.\n", interface_name);
// 		return ; 
// 	}
// 	printf("Network interface %s configured successfully.\n", interface_name);
// #else      // 
// 	if (set_ipAddress_interface(interface_name, ip_address, netmask_address,default_gateway,metric_val,50) != 0) {
// 		fprintf(stderr, "Failed to configure network interface %s.\n", interface_name);
// 		return ; 
// 	}
// 	printf("Network interface %s configured successfully.\n", interface_name);
// #endif

//     sleep(2);
//     //***********get NTP and update RTC**********//
//     if (update_time_from_modem_and_set_rtc(rtc_dev) != 0) {
//         printf("Warning: Failed to synchronize time from modem.\n");
//         // Decide how to handle this failure (e.g., retry later, use last known time)
//     }

}

void restartQcmModem()
{
// {
// #if (USBNET_TYPE == 0)        // RMNET
//     // 3) quectel-CM 실행 (QMI/RMNET; wwan0에 IP/Route/DNS를 quectel-CM이 적용)
//     //kill existing quectel-cm first
//     qcm_stop();
//     //start quectel-cm
// 	if (qcm_start_ex(CM_PATH, APN_NAME, APN_USER, APN_PASS, APN_AUTH, WWAN_IFACE, /*wait_dev_secs*/WWAN_WAIT_SECS, 2) != 0) {
// 		fprintf(stderr, "ERROR: qcm_start() failed\n");
// 		return;
// 	}	
// 	// 4) wwan0이 실제 IPv4를 가질 때까지 대기 (gateway는 NULL 권장: quectel-CM이 이미 설정)
// 	if (ensure_wwan_ready_and_route(WWAN_IFACE, /*gateway_str*/NULL, /*metric*/10, /*timeout*/WWAN_WAIT_SECS) != 0) {
// 		fprintf(stderr, "ERROR: WWAN not ready on %s\n", WWAN_IFACE);
// 		qcm_stop();   // CM 실행을 되돌림
// 		return;
// 	}
// 	printf("Network interface %s is ready.\n", WWAN_IFACE);
// #elif (USBNET_TYPE == 3)      // RNDIS
// 	if (set_ipAddress_interface(interface_name, ip_address, netmask_address,default_gateway,metric_val,50) != 0) {
// 		fprintf(stderr, "Failed to configure network interface %s.\n", interface_name);
// 		return ; 
// 	}
// 	printf("Network interface %s configured successfully.\n", interface_name);
// #else      // 
// 	if (set_ipAddress_interface(interface_name, ip_address, netmask_address,default_gateway,metric_val,50) != 0) {
// 		fprintf(stderr, "Failed to configure network interface %s.\n", interface_name);
// 		return ; 
// 	}
// 	printf("Network interface %s configured successfully.\n", interface_name);
// #endif
}
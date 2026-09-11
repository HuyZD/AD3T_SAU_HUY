
/*===============================================================
 * File: kSnmpMain.h
 * Author: Hau Pham
 * Date: 2025-01
 * Description:  Main SNMP Process
 *===============================================================
 */

 #define MAX_BAND_RF 3 ///// Reserver, 800, 2.1, 1.7


extern unsigned int AlarmCheckCnt , heartbeatDuration ;

/*
 Main SNMP Process
*/
void snmp_main();

/*
 Main SNMP Re-Init
*/
void snmp_reinint();


#define SNMP_PORT_COMMUNITY   ":162"  // 162 for trap
struct __attribute__((__packed__)) strRFAnalysis {
    int dlGain; // Integer32 (30..60)
    int dlGainSet; // Integer32 (30..60)
    int dlInputPower; // Integer32 (-9000..-1000)
    int dlInputLowLevel;
    int dlInputOverLevel;
    int dlOutputPower; // Integer32 (-1500..3000)
    int dlOutputOverLevelTarget;
    int dlOutputOverLevelSpec;
    int dlALCOnOff; // Integer32 (0..1)
    int ampOnOff; // Integer32 (0..1)

    int ulGain; // Integer32 (35..75)
    int ulGainSet; // Integer32 (35..75)
    int ulInputPower; // Integer32 (-9000..-2500)
    int ulInputOverLevel;
    int ulOutputPower; // Integer32 (-1500..2000)
    int ulOutputOverLevelTarget;
    int ulOutputOverLevelSpec;
    int ulALCOnOff; // Integer32 (0..1)
    int linkBalancedOnOff; 
    int ulGainOffset;
    int isolation;
    int lowIsolationLevel;
    int isolationSDLevel;

    int dlInputLowerAlarmState; // Integer32 (0..1)
    int dlInputOverSpecAlarmState; // Integer32 (0..1)
    int dlOutputOverTargetAlarmState;
    int dlOutputOverSpecAlarmState;
    int dlGainAlarmState;

    int ulInputOverSpecAlarmState; // Integer32 (0..1)
    int ulOutputOverTargetAlarmState; // Integer32 (0..1)
    int ulOutputOverSpecAlarmState; // Integer32 (0..1)
    int ulGainAlarmState; // Integer32 (0..1)
    int lowIsolationAlarmState; // Integer32 (0..1)
    int isolationSDAlarmState;
    int pLLAlarmState; // Integer32 (0..1)
    int autoFilterOnOff;
    int bandwidth;
    char earfcn[10]; // Added field for earfcn, assumed max length
    int ampReset; // Integer32 (0..1)

    char mainPlmn[10]; // Added field for plmn, assumed max length
    char mainEnbId[10]; // Added field for enbId, assumed max length
    char mainRB[10]; // Added field for gnbId, assumed max length
    char mainPci[5]; // Added field for pci, assumed max length
    char mainRsrp[5]; // Added field for rsrp, assumed max length
    char mainRsrq[5]; // Added field for rsrq, assumed max length
    char mainSinr[5]; // Added field for sinr, assumed max length

    char sub1Plmn[10]; // Added field for plmn, assumed max length
    char sub1EnbId[10]; // Added field for enbId, assumed max length
    char sub1RB[10]; // Added field for gnbId, assumed max length
    char sub1Pci[5]; // Added field for pci, assumed max length
    char sub1Rsrp[5]; // Added field for rsrp, assumed max length
    char sub1Rsrq[5]; // Added field for rsrq, assumed max length
    char sub1Sinr[5]; // Added field for sinr, assumed max length

    char sub2Plmn[10]; // Added field for plmn, assumed max length
    char sub2EnbId[10]; // Added field for enbId, assumed max length
    char sub2RB[10]; // Added field for gnbId, assumed max length
    char sub2Pci[5]; // Added field for pci, assumed max length
    char sub2Rsrp[5]; // Added field for rsrp, assumed max length
    char sub2Rsrq[5]; // Added field for rsrq, assumed max length
    char sub2Sinr[5]; // Added field for sinr, assumed max length

//////
	int curr_dlInputLowerAlarmState; // Integer32 (0..1)
	int curr_dlInputOverSpecAlarmState; // Integer32 (0..1)
	int curr_dlOutputOverTargetAlarmState;
	int curr_dlOutputOverSpecAlarmState;
	int curr_dlGainAlarmState;

	int curr_ulInputOverSpecAlarmState; // Integer32 (0..1)
	int curr_ulOutputOverTargetAlarmState; // Integer32 (0..1)
	int curr_ulOutputOverSpecAlarmState; // Integer32 (0..1)
	int curr_ulGainAlarmState; // Integer32 (0..1)
	int curr_lowIsolationAlarmState; // Integer32 (0..1)
	int curr_isolationSDAlarmState;
	int curr_pLLAlarmState; // Integer32 (0..1)

	
};


struct __attribute__((__packed__)) strBandAlarmMask {
    int dlInputLowerAlarmMask;
    int dlInputOverSpecAlarmMask;
    int dlOutputOverTargetAlarmMask;
    int dlOutputOverSpecAlarmMask;
    int dlGainAlarmMask;
    int ulInputOverSpecAlarmMask;
    int ulOutputOverTargetAlarmMask;
    int ulOutputOverSpecAlarmMask;
    int ulGainAlarmMask;
    int lowIsolationAlarmMask;
    int isolationSDAlarmMask;
    int pLLAlarmMask;
};

struct __attribute__((__packed__)) strAlarmMask {
    int tempHighAlarmMask; // Integer32 (0..1)
    int external1AlarmMask; // Integer32 (0..1)
    int external2AlarmMask; // Integer32 (0..1)
    int external3AlarmMask; // Integer32 (0..1)
    int external4AlarmMask; // Integer32 (0..1)
    int external5AlarmMask; // Integer32 (0..1)
    int powerOffAlarmMask; // Integer32 (0..1)
    int pSUAlarmMask; // Integer32 (0..1)
    // int underConstructionAlarmMask;
    // int workAlarmMask; // Integer32 (0..1)s
    struct strBandAlarmMask bandAlarmMask[MAX_BAND_RF]; //Band 800M, 1900M, 1700M
};

struct __attribute__((__packed__)) strBandAlarmRating {
    int dlInputLowerAlarmRating; // Integer32 (0..1)
    int dlInputUpperAlarmRating; // Integer32 (0..1)
    int dlOutputLowerAlarmRating; // Integer32 (0..1)
    int dlOutputUpperAlarmRating; // Integer32 (0..1)
    int dlOutputLevelExcessiveAlarmRating; // Integer32 (0..1)
    int dlIsolationLimitAlarmRating; // Integer32 (0..1)
    int dlGainAnomalyAlarmRating; // Integer32 (0..1)
    int dlAmpAlarmRating; // Integer32 (0..1)
    int dlPllAlarmRating; // Integer32 (0..1)
    int dlShutdownAlarmRating; // Integer32 (0..1)
    int ulInputUpperAlarmRating; // Integer32 (0..1)
    int ulOutputUpperAlarmRating; // Integer32 (0..1)
    int ulOutputLevelExcessiveAlarmRating; // Integer32 (0..1)
    int ulGainAnomalyAlarmRating; // Integer32 (0..1)
    int ulAmpAlarmRating; // Integer32 (0..1)
    int ulPllAlarmRating; // Integer32 (0..1)
};



//This is Main Struct for MIB
struct  __attribute__((__packed__))  MIB_DATA {
    //System
    char repeaterModelName[10];
    char repeaterType[10];
    char repeaterMaker[10];
    char serialNumber[20];
    char firmwareVersion[5];
    char fpgaVersion[5];
    char modemType[10];
    char modemMaker[15];
    char modemVersion[20];
    char modemMSNNumber[20];
    char modemIMEI[25];
    uint32_t modemLocalIPAddress; // IP Address
    uint32_t emsIPAddress1;
    uint32_t emsIPAddress2;
    char gwAPNNumber[20];
    char gwUserID[50];
    char gwPassword[20];
    int temperature; // Integer32 (-10..70)
    int tempHigh; // Integer32 (-10..90)
    unsigned short heartbeatTime;
    unsigned short alarmDuration; // OCTET STRING (2) 
    int tempHighAlarmState; // Integer32 (0..1)
    int external1AlarmState;
    int external2AlarmState;
    int external3AlarmState;
    int external4AlarmState;
    int external5AlarmState;
    int powerOffAlarmState;
    int psuAlarmState;
    int testAlarmState;
    // int underConstructionAlarmState;
    // int workAlarmState;
    char bootTime[20];
    char currentTime[20];
    char operatingTime[11];

    int external1AlarmType;
    int external2AlarmType;
    int external3AlarmType;
    int external4AlarmType;
    int external5AlarmType;

    char external1AlarmName[42];
    char external2AlarmName[42];
    char external3AlarmName[42];
    char external4AlarmName[42];
    char external5AlarmName[42];
    
    int repeaterReset; // Integer32 (0..1)
    int modemReset; // Integer32 (0..1)
    int fwDownload; // Integer32 (0..7)
    int fwDownloadResult; // Integer32 (0..524287)
    uint32_t fwDownloadServerIPAddress; // IP Address
    char fwDownloadFilePath[50]; // SIZE (0..50) 
    char fwName1[50];
    char fwName2[50];
    char fwDownloadServerUserID[20];
    char fwDownloadServerPassword[20];
    char authenticationKey[2048];

    int logFileUpload; // Integer32 (0..7)
    int logFileResult; // Integer32 (0..524287)
    char logFilePath[50]; // SIZE (0..50) 
    char logFileName1[20];
    char logFileName2[20];
    char usimICCID[25];

    //Modem
    char plmn[10]; // SIZE (0..10) 
    char eNBID[10];
    char channelInformation[5];
    char pci[5];
    char rsrp[5];
    char rsrq[5];
    char sinr[5];
    char rssi[5];
    char txPower[5];
    int modemBandSelect; // 800M  / 2.1G / 1.7G 0x0000 : 800M & 2.1G & 1.7G 0x0001 : 800M Only 0x0002 : 1.7G Only 0x0003 : 2.1G Only 0x0004 : 800M & 2.1G 0x0005 : 800M & 1.7G 0x0006 : 2.1G  & 1.7G 

    //RFAnalysis
    struct strRFAnalysis rFAnalysis[MAX_BAND_RF];// 3 bands: 800M, 2.1G, 1.7G
    //AlarmMask
    struct strAlarmMask alarmMask;
    //Other
    int		in_svc;
    int     ready_trap;
    char    lastAlarmTime[20];      	        // last Alarm Time


	int curr_tempHighAlarmState; // Integer32 (0..1)
	int curr_external1AlarmState;
	int curr_external2AlarmState;
	int curr_external3AlarmState;
	int curr_external4AlarmState;
	int curr_external5AlarmState;
	int curr_powerOffAlarmState;
	int curr_psuAlarmState;
	int curr_testAlarmState;

	
}strMibData;



struct strRfMaskInfo{
    int 	lowIsolationAlarmMask;			
	int 	isolationSDAlarmMask;			
	int 	pLLAlarmMask;			
	int 	dlOutputOverTargetAlarmMask; 			
	int 	ulOutputOverTargetAlarmMask;		
	int 	dlInputOverSpecAlarmMask; 	
	int 	ulInputOverSpecAlarmMask;
};

struct k_snmp_info{
    //Systerm
    char repeaterModelName[10];
    char repeaterType[10];
    char repeaterMaker[10];
    char serialNumber[20];
    char firmwareVersion[4];
    char fpgaVersion[4];
    char modemType[10];
    char modemMaker[15];
    char modemVersion[20];
    char modemMSNNumber[20];

    uint32_t emsIPAddress1;         
    uint32_t emsIPAddress2;        
    char gwAPNNumber[20];              
    char gwUserID[30];                 
    char gwPassword[20];               
    int32_t tempHigh;                  
    unsigned short heartbeatTime;               
    unsigned short alarmDuration;      
    int32_t repeaterReset;             
    int32_t modemReset;                
    int32_t fwDownload;                
    uint32_t fwDownloadServerIPAddress;
    char fwDownloadFilePath[50];       
    char fwName1[50];                  
    char fwName2[50];                  
    char fwDownloadServerUserID[20];   
    char fwDownloadServerPassword[20]; 
    // int32_t logFileDownload;           
    int32_t logFileUpload;             
    char logFilePath[50];              
    char logFileName1[20];             
    char logFileName2[20];  
    //Others
    int tempHighAlarmMask;
    struct strRfMaskInfo rfMaskInfo[MAX_BAND_RF]; //3 bands           
} strSnmpInfo;

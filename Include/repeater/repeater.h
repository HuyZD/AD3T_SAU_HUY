#include <stdint.h>
#include "stddefs.h"  
#include "config.h"

//#define MAX_BAND 3 ///// Reserver, 800, 2.1, 1.7

#define DL						0
#define UL						1

#define MAX_GAIN_60dB			6000
#define MAX_GAIN_70dB			7000

//#define	MAX_GAIN_B18			6000
//#define	MAX_GAIN_B3				7000
//#define	MAX_GAIN_B1				7000


#define B18 0
#define B3 	1
#define B1 	2

#define MODEM_TIMER_PERIOD			5		// 5 second

#define CPU_FIRMWARE_VERSION		0x00	// 
//#define CPU_ETC_VERSION				0x05	/// 20250704
//#define CPU_ETC_VERSION				0x24	/// 20250924
//#define CPU_ETC_VERSION				0x29	/// 20250925
//#define CPU_ETC_VERSION				0x30	/// 20251015
//#define CPU_ETC_VERSION				0x31	/// 20251016 SINR Offset
//#define CPU_ETC_VERSION				0x32	/// 20251020 PLMN Debug
//#define CPU_ETC_VERSION				0x37 	/// 20251020 PLMN Debug
#define CPU_ETC_VERSION					0x38 	/// 20260107 External Alarm Mask 2 correction
												/// AmpOnoff Off Alc Offset 4dB Set
////20260107 correction


#define FPGA_FIRMWARE_VERSION		0x02	// 
#define FPGA_ETC_VERSION			3  		///0 ~7

#define MAX_PATH					3
#define MAX_ALARM_IDX				24

#define Min_Input_B18			-4720
#define Min_Input_B3			-4600
#define Min_Input_B1			-4600



#pragma pack(1) // 1byte�� ����
#define	MAX(att1, att2) (att1 > att2) ? att1:att2

typedef struct _alarm_sync {
	unsigned short idx;
    unsigned char  band;
    unsigned char  sts;    
    unsigned char  pre_alarm;
    unsigned char  cur_alarm;    
    char 		   alarmid[20];
    unsigned int   referTime;
    unsigned char  timeMeasure;
    unsigned char  rmm_idx;    
} alarmsync;

extern alarmsync alarmsyncs[MAX_ALARM_IDX];

struct repeater_desc
{
	char rname[16];			/* Rpt Name */
	char bname[16];			/* Band  Name */
	char sname[MAX_SB][16]; /* SB0,1 Name */
	char type[MAX_SB];		/* 'l'->LTE, 'w'->WCDMA, 'c'->CDMA, 'p'->PCS    */
	char alive;				/* 0x00->Dead, 0x01->SB0 Alive, 0x02->SB1 Alive */
	char rsvd0;				/* 0x00->Dead, 0x01->SB0 Alive, 0x02->SB1 Alive */
	char fa_sel[MAX_SB];	/* 0x01->5M, 0x03->10M, 0x07->15M, 0x0F->20M    */
	int (*confDlDncAttn)(short att);
	int (*confDlUpcAttn)(short att);
	int (*confUlDncAttn)(short att);
	int (*confUlUpcAttn)(short att);
};


typedef struct  {
	union {
			u8 Data[2];
			struct {

				u8 dlHpaOnoff_B18		:1; // 2.1G System 3
				u8 ulHpaOnoff_B18		:1; 
				u8 dlHpaOnoff_B3		:1;
				u8 ulHpaOnoff_B3		:1;
				u8 dlHpaOnoff_B1		:1;
				u8 ulHpaOnoff_B1		:1;
				u8 						:1;   //32
				u8 						:1;

				u8 						:8; // 2.1G System 3

				
			} Bit;
		};
} _Mask;



typedef struct  {
	union {
			u8 Data[35];
			struct {
				u8 serialNumber	:1;		//1
				u8 ems1Ip		:1;
				u8 ems2Ip		:1;
				u8 ApnAddress	:1;
				u8 ApnId 		:1;
				u8 ApnPassword	:1;
				u8 tempHighLimit :1; 
				u8 HeartbeatTime :1; 	// EMS1


				u8 alarmDuration   :1;	//2
				u8 ext1_alarm_type :1;
				u8 ext2_alarm_type :1;
				u8 ext3_alarm_type :1;
				u8 ext4_alarm_type :1;
				u8 ext5_alarm_type :1;
				u8				  :1; 
				u8				  :1;	// EMS2

				u8 ext1_alarm_name :1;	//3
				u8 ext2_alarm_name :1;
				u8 ext3_alarm_name :1;
				u8 ext4_alarm_name :1;
				u8 ext5_alarm_name :1;
				u8 RepeaterReset   :1;
				u8 ModemReset	  :1; 
				u8				  :1;	// EMS3

				u8 FwDownload			:1;	//4
				u8 FwDownloadSvrIP		:1;
				u8 FwDownloadFilePath	:1;
				u8 FwName1				:1;
				u8 FwName2				:1;
				u8 FwDownloadUserID		:1;
				u8 FwDownloadPassword	:1; 
				u8 AuthenticationKey 	:1; // EMS4

				u8 LogFileUpload 		:1;	//5
				u8 LogFilePath			:1;
				u8 LogFileName1			:1;
				u8 LogFileName2			:1;
				u8 ModemBandSelect		:1;
				u8 testAlarm			:1;
				u8 AFCOnOff				:1; 
				u8 IsoLimit				:1; // EMS5

				u8 dlSetGain_B18 				:1;	//6
				u8 dlInputLowLevel_B18			:1;
				u8 dlInputOverLevelSpec_B18		:1;
				u8 dlOutputOverLevelTarget_B18	:1;
				u8 dlOutputOverLevelSpec_B18 	:1;
				u8 dlAlcOnoff_B18				:1;
				u8 AmpOnoff_B18					:1; 
				u8								:1; // 800M System 1

				u8 ulSetGain_B18 				:1;	//7
				u8 ulInputOverLevelSpec_B18		:1;
				u8 ulOutputOverLevelTarget_B18	:1;
				u8 ulOutputOverLevelSpec_B18 	:1;
				u8 ulAlcOnoff_B18				:1;
				u8 LinkBalancedOnOff_B18 		:1;
				u8 ulGainoffset_B18				:1; 
				u8								:1; // 800M System 2

				u8 LowIsolationLevel_B18 :1;	//8
				u8 IsolationSDLevel_B18	:1;
				u8 AutoFilterOnOff_B18	:1;
				u8 Bandwdith_B18 		:1;
				u8 EARFCN_B18			:1;
				u8 AmpReset_B18			:1;
				u8 ShutdownOnOff_B18 	:1; 
				u8 CenterFrequency_B18	:1; // 800M System 3

				u8 dlSetGain_B3					:1;		//9
				u8 dlInputLowLevel_B3			:1;
				u8 dlInputOverLevelSpec_B3		:1;
				u8 dlOutputOverLevelTarget_B3	:1;
				u8 dlOutputOverLevelSpec_B3		:1;
				u8 dlAlcOnoff_B3 				:1;
				u8 AmpOnoff_B3					:1; 
				u8								:1; // 1.7G System 1

				u8 ulSetGain_B3					:1;		//10
				u8 ulInputOverLevelSpec_B3		:1;
				u8 ulOutputOverLevelTarget_B3	:1;
				u8 ulOutputOverLevelSpec_B3		:1;
				u8 ulAlcOnoff_B3 				:1;
				u8 LinkBalancedOnOff_B3			:1;
				u8 ulGainoffset_B3				:1; 
				u8								:1; // 1.7G System 2

				u8 LowIsolationLevel_B3	:1;		//11
				u8 IsolationSDLevel_B3	:1;
				u8 AutoFilterOnOff_B3	:1;
				u8 Bandwdith_B3			:1;
				u8 EARFCN_B3 			:1;
				u8 AmpReset_B3			:1;
				u8 ShutdownOnOff_B3		:1; 
				u8 CenterFrequency_B3	:1; // 1.7G System 3


				u8 dlSetGain_B1 				:1;		//12
				u8 dlInputLowLevel_B1			:1;
				u8 dlInputOverLevelSpec_B1		:1;
				u8 dlOutputOverLevelTarget_B1	:1;
				u8 dlOutputOverLevelSpec_B1 	:1;
				u8 dlAlcOnoff_B1				:1;
				u8 AmpOnoff_B1					:1; 
				u8								:1; // 2.1G System 1

				u8 ulSetGain_B1 				:1;		//13
				u8 ulInputOverLevelSpec_B1		:1;
				u8 ulOutputOverLevelTarget_B1	:1;
				u8 ulOutputOverLevelSpec_B1 	:1;
				u8 ulAlcOnoff_B1				:1;
				u8 LinkBalancedOnOff_B1 		:1;
				u8 ulGainoffset_B1				:1; 
				u8							:1; // 2.1G System 2

				u8 LowIsolationLevel_B1	:1;			//14
				u8 IsolationSDLevel_B1	:1;
				u8 AutoFilterOnOff_B1	:1;
				u8 Bandwdith_B1			:1;
				u8 EARFCN_B1 			:1;
				u8 AmpReset_B1			:1;
				u8 ShutdownOnOff_B1		:1; 
				u8 CenterFrequency_B1	:1; // 2.1G System 3


				u8 dlInputLowerAlarmMask_B18 		:1;		//15
				u8 dlInputOverSpecAlarmMask_B18		:1;
				u8 dlOutputOverTargetAlarmMask_B18	:1;
				u8 dlOutputOverSpecAlarmMask_B18 	:1;
				u8 dlGainAlarmMask_B18				:1;
				u8 ulInputOverSpecAlarmMask_B18		:1;
				u8 ulOutputOverTargetAlarmMask_B18	:1; 
				u8 ulOutputOverSpecAlarmMask_B18 	:1; // 800M Alarm mask 1


				u8 ulGainAlarmMask_B18			:1;			//16
				u8 lowIsolationAlarmMask_B18 	:1;
				u8 isolationSDAlarmMask_B18		:1;
				u8 pllAlarmMask_B18				:1;
				u8								:1;
				u8								:1;
				u8								:1; 
				u8								:1; // 800M Alarm mask 2

				u8 dlInputLowerAlarmMask_B3			:1;		//17
				u8 dlInputOverSpecAlarmMask_B3		:1;
				u8 dlOutputOverTargetAlarmMask_B3	:1;
				u8 dlOutputOverSpecAlarmMask_B3		:1;
				u8 dlGainAlarmMask_B3				:1;
				u8 ulInputOverSpecAlarmMask_B3		:1;
				u8 ulOutputOverTargetAlarmMask_B3	:1; 
				u8 ulOutputOverSpecAlarmMask_B3		:1; // 1.7G Alarm mask 1


				u8 ulGainAlarmMask_B3			:1;		//18
				u8 lowIsolationAlarmMask_B3		:1;
				u8 isolationSDAlarmMask_B3		:1;
				u8 pllAlarmMask_B3				:1;
				u8								:1;
				u8								:1;
				u8								:1; 
				u8								:1; // 1.7G Alarm mask 2

				u8 dlInputLowerAlarmMask_B1			:1;		//19
				u8 dlInputOverSpecAlarmMask_B1		:1;
				u8 dlOutputOverTargetAlarmMask_B1	:1;
				u8 dlOutputOverSpecAlarmMask_B1		:1;
				u8 dlGainAlarmMask_B1				:1;
				u8 ulInputOverSpecAlarmMask_B1		:1;
				u8 ulOutputOverTargetAlarmMask_B1	:1; 
				u8 ulOutputOverSpecAlarmMask_B1		:1; // 2.1G Alarm mask 1

				u8 ulGainAlarmMask_B1			:1;		//20
				u8 lowIsolationAlarmMask_B1		:1;
				u8 isolationSDAlarmMask_B1		:1;
				u8 pllAlarmMask_B1				:1;
				u8 DummyAlarm					:1;
				u8 FullBandAlcOnoff				:1;
				u8 DebugMode					:1; 
				u8 PwmDac						:1; // 2.1G Alarm mask 2

				u8 temperatureAlarmMask	:1;		//21
				u8 ext1AlarmMask 		:1;
				u8 ext2AlarmMask 		:1;
				u8 ext3AlarmMask 		:1;
				u8 ext4AlarmMask 		:1;
				u8 ext5AlarmMask 		:1;
				u8 powerOffAlarmMask 	:1; 
				u8 psuAlarmMask			:1; // External  Alarm Mask

				u8 ShipDefaultSetting	:1;		//22
				u8 GainAlarmSetting_B18	:1;
				u8 GainAlarmSetting_B3	:1;
				u8 GainAlarmSetting_B1	:1;
				u8 TempOffset			:1;
				u8 ilcOnoff				:1;
				u8 Xth					:1; 
				u8 isoOnOff				:1; // System Common Mask DefaultSetting

				u8 dlOutputOffset_B18	:1;		//23
				u8 ulOutputOffset_B18	:1;
				u8 dlMgcAtt_B18			:1;
				u8 ulMgcAtt_B18			:1;
				u8 dlDncGain_B18 		:1;
				u8 dlUpcGain_B18 		:1;
				u8 ulDncGain_B18 		:1; 
				u8 ulUpcGain_B18 		:1; // 800M System 3

				u8 dlDncGainOffset_B18	:1;		//24
				u8 dlUpcGainOffset_B18	:1;
				u8 ulDncGainOffset_B18	:1;
				u8 ulUpcGainOffset_B18	:1;
				u8 dlDncAttnOffset_B18	:1;
				u8 dlDncRfAttn_B18		:1;
				u8 ulDncRfAttnOffset_B18 :1; 
				u8 ulDncRfAttn_B18		:1; //800M System 3

				u8 AttGain_B18			:1;		//25
				u8 UsrGain_B18			:1;
				u8 AlcGain_B18			:1;
				u8 dlAmpOnoff_B18		:1;
				u8 ulAmpOnoff_B18		:1;
				u8 dlLnaOnoff_B18		:1;
				u8 ulLnaOnoff_B18		:1; 
				u8 pllOffset_B18 		:1; // 800M System 3

				u8 dlOutputOffset_B3 	:1;		//26
				u8 ulOutputOffset_B3 	:1;
				u8 dlMgcAtt_B3			:1;
				u8 ulMgcAtt_B3			:1;
				u8 dlDncGain_B3			:1;
				u8 dlUpcGain_B3			:1;
				u8 ulDncGain_B3			:1; 
				u8 ulUpcGain_B3			:1; // 1.7G System 3

				u8 dlDncGainOffset_B3	:1;		//27
				u8 dlUpcGainOffset_B3	:1;
				u8 ulDncGainOffset_B3	:1;
				u8 ulUpcGainOffset_B3	:1;
				u8 dlDncAttnOffset_B3	:1;
				u8 dlDncRfAttn_B3		:1;
				u8 ulDncRfAttnOffset_B3	:1; 
				u8 ulDncRfAttn_B3		:1; //1.7G System 3

				u8 AttGain_B3			:1;		//28
				u8 UsrGain_B3			:1;
				u8 AlcGain_B3			:1;
				u8 dlAmpOnoff_B3 		:1;
				u8 ulAmpOnoff_B3 		:1;
				u8 dlLnaOnoff_B3 		:1;
				u8 ulLnaOnoff_B3 		:1;
				u8 pllOffset_B3			:1; // 1.7G System 3

				u8 dlOutputOffset_B1 	:1;		//29
				u8 ulOutputOffset_B1 	:1;
				u8 dlMgcAtt_B1			:1;
				u8 ulMgcAtt_B1			:1;
				u8 dlDncGain_B1			:1;
				u8 dlUpcGain_B1			:1;
				u8 ulDncGain_B1			:1; 
				u8 ulUpcGain_B1			:1; // 2.1G System 3

				u8 dlDncGainOffset_B1	:1;		//30
				u8 dlUpcGainOffset_B1	:1;
				u8 ulDncGainOffset_B1	:1;
				u8 ulUpcGainOffset_B1	:1;
				u8 dlDncAttnOffset_B1	:1;
				u8 dlDncRfAttn_B1		:1;
				u8 ulDncRfAttnOffset_B1	:1; 
				u8 ulDncRfAttn_B1		:1; //2.1G System 3


				u8 AttGain_B1			:1;		//31
				u8 UsrGain_B1			:1;
				u8 AlcGain_B1			:1;
				u8 dlAmpOnoff_B1 		:1;
				u8 ulAmpOnoff_B1 		:1;
				u8 dlLnaOnoff_B1 		:1;
				u8 ulLnaOnoff_B1 		:1; 
				u8 pllOffset_B1			:1; // 2.1G System 3

//////			
				u8 AlcSetp_B18			:1;   //32
				u8 AlcSetp_B3			:1;
				u8 AlcSetp_B1			:1;
				u8 sys_dl_alc_papr 		:1;
				u8 sys_dl_alc_offset	:1;
				u8 sys_ul_alc_offset	:1;
				u8 sys_ul_alc_papr 		:1; 
				u8 PllTest				:1; // 2.1G System 3

				u8 						:1;   //33
				u8 						:1;
				u8 ulHpaOnoff_B1		:1;
				u8 dlHpaOnoff_B1		:1;
				u8 ulHpaOnoff_B3		:1;
				u8 dlHpaOnoff_B3		:1;
				u8 ulHpaOnoff_B18		:1; 
				u8 dlHpaOnoff_B18		:1; // 2.1G System 3


				
			} Bit;
		};
} RblnMask;

typedef struct _Alarm_sts {
	u8 dlInputLowerAlarm[MAX_BAND];
	/*111. DL Input Over(Spec) Alarm State   (R/A)*/
	u8 dlInputOverSpecAlarm[MAX_BAND];
	/*112. DL Output Over(Target) Alarm  State   (R/A)*/
	u8 dlOutputOverTargetAlarm[MAX_BAND];
	/*113. DL Output Over(Spec) Alarm  State  (R/A)*/
	u8 dlOutputOverSpecAlarm[MAX_BAND];
	/*114. DL Gain Alarm State   (R/A)*/
	u8 dlGainAlarm[MAX_BAND];
	/*115. UL Input Over(Spec) Alarm State   (R/A)*/
	u8 ulInputOverSpecAlarm[MAX_BAND];
	/*116. UL Output Over(Target) Alarm State   (R/A)*/
	u8 ulOutputOverTargetAlarm[MAX_BAND];
	/*117. UL Output Over(Spec) Alarm State   (R/A)*/
	u8 ulOutputOverSpecAlarm[MAX_BAND];
	/*118. UL Gain  Alarm State   (R/A)*/
	u8 ulGainAlarm[MAX_BAND];
	/*119. Low Isolation Alarm State   (R/A)*/
	u8 lowIsolationAlarm[MAX_BAND];
	/*120. Isolation SD Alarm State   (R/A)*/
	u8 isolationSDAlarm[MAX_BAND];
	/*121. PLL Alarm State   (R/A)*/
	u8 pllAlarm[MAX_BAND];
	/*122.High Temperature Alarm State,(R/A)*/
	u8 temperatureAlarm;
	/*123. External-1 Alarm State (R/A) */
	u8 ext1Alarm;
	/*124. External-2 Alarm State (R/A) */
	u8 ext2Alarm;
	/*125. External-3 Alarm State (R/A) */
	u8 ext3Alarm;
	/*126. External-4 Alarm State (R/A) */
	u8 ext4Alarm;
	/*127. External-5 Alarm State (R/A) */
	u8 ext5Alarm;
	/*128. Power off Alarm State 1byte (R/A) */
	u8 powerOffAlarm;
	/*129. PSU Alarm State (R/A) */
	u8 psuAlarm;
	/*130. Test Alarm State (R/W) */
} AlarmSts;

// //////////////// RD, WR
struct repeater_struct{
//  Total  2048Byte
	/*1. Repeater Model Name (R)*/
	u8 repeaterModelName[10];
	/*2. repeater type,  (R)*/
	u8 repeaterType[10];
	/*3. repeater maker, 16byte (RD)*/
	uint8_t repeaterMaker[10];
	/*4. serial number,(S/N) (R/W)*/
	u8 serialNumber[20];
	/*5. CPU version,  (R)*/
	u8 cpuVer[2];	
	/*6. fpga version, (R)*/
	u8 fpgaVer[2]; 
	/*7. modem type,    (R)*/
	u8 modemType[10];
	/*8. modem maker (R)*/
	u8 modemMaker[15];
	/*9. modem version (R)*/
	u8 modemVer[20];
	/*10. USIM Number(Modem MSN Number) (R)*/
	u8 usimNnumber[20];
	/*11. USIM ICCID(Modem_ICCID) (R)*/
//	u8 usimICCID[20];
	u8 usimICCID[25];
	/*12. Modem IMEI (R)*/
	u8 modemImei[25];
	/*13. Modem Local IP Address(R)*/
	u8 modemLocalIp[4];
	/*14. EMS IP Address 1(R/W)*/
	u8 ems1Ip[4];
	/*15. EMS IP Address 2(R/W)*/
	u8 ems2Ip[4];
	/*16. APN Address (R/W)*/
	u8 ApnAddress[20];
	/*17. APN  ID (R/W) Not Use*/
//	u8 ApnId[20];
//	u8 ApnId[25];
 	u8 ApnId[30];
	/*18. APN Password (R/W)*/
	u8 ApnPassword[20];
	/*19. Temperature, (R)*/
	s16 temperature;
	/*20.temp high limit,(R/W)*/
	s16 tempHighLimit;
	/*21.Heartbeat Time,(R/W)*/
	u8 HeartbeatTime[2];
	/*22.Alarm Duration,(R/W)*/
	u16 alarmDuration;
	/*23. Boot Time (R) */
	u8 BootTime[20];
	/*24. Current Time(Real Time) (R) */
	u8 RealTime[20];
	/*25. Operating Time (R) */
//	u8 OperatingTime[10];
	u8 OperatingTime[11];
	/*26.External-1 Alarm Type (R/W)*/
	u8 ext1_alarm_type;
	/*27.External-2 Alarm Type (R/W)*/
	u8 ext2_alarm_type;
	/*28.External-3 Alarm Type (R/W)*/
	u8 ext3_alarm_type;
	/*29.External-4 Alarm Type (R/W)*/
	u8 ext4_alarm_type;
	/*30.External-5 Alarm Type (R/W)*/
	u8 ext5_alarm_type;
	/*31.External-1 Alarm Name (R/W)*/
	u8 ext1_alarm_name[42];
	/*32.External-2 Alarm Name (R/W)*/
	u8 ext2_alarm_name[42];
	/*33.External-3 Alarm Name (R/W)*/
	u8 ext3_alarm_name[42];
	/*34.External-4 Alarm Name (R/W)*/
	u8 ext4_alarm_name[42];
	/*35.External-5 Alarm Name (R/W)*/
	u8 ext5_alarm_name[42];
	/*36.Repeater Reset (R/W)*/
	u8 RepeaterReset;
	/*37.Modem Reset (R/W)*/
	u8 ModemReset;
	/*38.FW Download (R/W)*/
	u8 FwDownload;
	/*39.FW Download Result(R)*/
	u8 FwDownloadResult;
	/*40.FW Download Server IP Address(R/W)*/
	u8 FwDownloadSvrIP[4];
	/*41.FW Download File Path(R/W)*/
	u8 FwDownloadFilePath[50];
	/*42.FW Name1(R/W)*/
	u8 FwName1[50];
	/*43.FW Name2(R/W)*/
	u8 FwName2[50];
	/*44.FW Download Server User ID(R/W)*/
	u8 FwDownloadUserID[20];
	/*45.FW Download Server Password(R/W)*/
	u8 FwDownloadPassword[20];
	/*46.Authentication key(R/W)*/
	u8 AuthenticationKey[2048];
	/*47.Log File Upload(R/W)*/
	u8 LogFileUpload[4];
	/*48.Log File Result(R)*/
	u8 LogFileResult[4];	
	/*49.Log File Path(R/W)*/
	u8 LogFilePath[50];
	/*50.Log File Name1(R/W)*/
	u8 LogFileName1[20];
	/*51.Log File Name2(R/W)*/
	u8 LogFileName2[20];
	/*52.PLMN (R) */
	u8 Plmn[10];
	/*53.MEID[3] (eNBID(CELL_ID)) (R)*/
	u8 Neid[10];
	/*54.Channel Information (R)*/
	s16 ChannelInformation;
	/*55.PCI (R)*/
	s16 ModemPCI;
	/*56.RSRP (R)*/
	s16 ModemRSRP;
	/*57.RSRQ (R)*/
	s16 ModemRSRQ;
	/*58.SINR (R)*/
	s16 ModemSINR;
	/*59.RSSI (R)*/
	s16 ModemRSSI;
	/*60.TX Power (R)*/
	s16 TxPower;
	/*61.Modem Band Select (R/W) */
	u8 ModemBandSelect;
	/*62.Reserved_62 (R)*/	 
//	u8 Reserved_62[30];
	/*62. PLMN Frequency   */
	s32 PLMNFrequency[MAX_BAND];
	u8 WebVer[6]; 
	u8 Reserved_62[12]; 

//	u8 Reserved_62[18];  ///Modem NOCONN ,CONNECT

	////////////RF Config
	/*63. DL Gain[3]   (R)*/
	s16 dlGain[MAX_BAND];
	/*64. DL Gain Set[3]   (R/W)*/
	s16 dlSetGain[MAX_BAND];
	/*65. DL Input Power[3]   (R)*/
	s16 dlInputPwr[MAX_BAND];
	/*66. DL Input Low Level[3]   (R/W)*/
	s16 dlInputLowLevel[MAX_BAND];
	/*67. DL Input Over Level(Spec)[3]   (R/W)*/
	s16 dlInputOverLevelSpec[MAX_BAND];
	/*68. DL Output Power[3]   (R)*/
	s16 dlOutputPwr[MAX_BAND];
	/*69. DL Output Over Level(Target)[3]  (R/W)*/
	s16 dlOutputOverLevelTarget[MAX_BAND];
	/*70. DL Output Over Level(Spec)[3]   (R/W)*/
	s16 dlOutputOverLevelSpec[MAX_BAND];
	/*71. DL ALC On/Off[3]   (R/W)*/
	s8 dlAlcOnoff[MAX_BAND];
	/*72. Amp On/Off[3]  (R/W)*/
	s8 AmpOnoff[MAX_BAND];
	/*73. UL Gain[3]   (R)*/
	s16 ulGain[MAX_BAND];
	/*74. UL Gain SET[3]   (R/W)*/
	s16 ulSetGain[MAX_BAND];
	/*75. UL Input Power[3]   (R)*/
	s16 ulInputPwr[MAX_BAND];
	/*76. UL Input Over Level(Spec)[3]  (R/W)*/
	s16 ulInputOverLevelSpec[MAX_BAND];
	/*77. UL Output Power[3]   (R)*/
	s16 ulOutputPwr[MAX_BAND];
	/*78. UL Output Over Level(Target)[3]   (R/W)*/
	s16 ulOutputOverLevelTarget[MAX_BAND];
	/*79. UL Output Over Level(Spec)[3]   (R/W)*/
	s16 ulOutputOverLevelSpec[MAX_BAND];
	/*80. UL ALC On/Off[3]   (R/W)*/
	s8 ulAlcOnoff[MAX_BAND];
	/*81. Link Balanced On/Off[3]   (R/W)*/
	s8 LinkBalancedOnOff[MAX_BAND];
	/*82. UL Gain offset[3]   (R/W)*/
	s16 ulGainoffset[MAX_BAND];
	/*83. Isolation[3]   (R)*/
	s16 Isolation[MAX_BAND];
	/*84. Low Isolation Level[3]   (R/W)*/
	s16 LowIsolationLevel[MAX_BAND];
	/*85. Isolation SD Level[3]   (R/W)*/
	s16 IsolationSDLevel[MAX_BAND];
	/*86. Auto Filter On/Off   (R/W)*/
	u8 AutoFilterOnOff[MAX_BAND];
	/*87. Bandwdith   (R/W)*/
	u8 Bandwdith[MAX_BAND];
	/*88. EARFCN   (R/W)*/
	u32 EARFCN[MAX_BAND];
	/*89. Amp Reset   (R/W)*/
	u8 AmpReset[MAX_BAND];
	/*90. Shutdown On/Off (R/W)*/
	s8 ShutdownOnOff[MAX_BAND];
	/*91. Center Frequency   (R/W)*/
	s32 CenterFrequency[MAX_BAND];
	/*92. Main PLMN   (R)*/
	u32 MainPlmn[MAX_BAND];
	/*93. Main MEID[3] (eNBID(CELL_ID))  (R)*/
	u32 MainNeid[MAX_BAND];
	/*94. Main RB   (R)*/
	u8 MainRB[MAX_BAND];
	/*95. Main PCI   (R)*/
	s16 MainPCI[MAX_BAND];
	/*96. Main RSRP   (R)*/
	s16 MainRSRP[MAX_BAND];
	/*97. Main RSRQ   (R)*/
	s16 MainRSRQ[MAX_BAND];
	/*98. Main SINR   (R)*/
	s16 MainSINR[MAX_BAND];
	/*99. Sub1 RB   (R)*/
	u8 Sub1RB[MAX_BAND];
	/*100. Sub1 PCI   (R)*/
	s16 Sub1PCI[MAX_BAND];
	/*101. Sub1 RSRP   (R)*/
	s16 Sub1RSRP[MAX_BAND];
	/*102. Sub1 RSRQ   (R)*/
	s16 Sub1RSRQ[MAX_BAND];
	/*103. Sub1 SINR   (R)*/
	s16 Sub1SINR[MAX_BAND];
	/*104. Sub2 RB   (R)*/
	u8 Sub2RB[MAX_BAND];
	/*105. Sub2 PCI   (R)*/
	s16 Sub2PCI[MAX_BAND];
	/*106. Sub2 RSRP   (R)*/
	s16 Sub2RSRP[MAX_BAND];
	/*107. Sub2 RSRQ   (R)*/
	s16 Sub2RSRQ[MAX_BAND];
	/*108. Sub2 SINR   (R)*/
	s16 Sub2SINR[MAX_BAND];
	/*109.Reserved_109 (R)*/   
//	u8 Reserved_109[23];
	u8 Reserved_109[3];
	u8 modemVer_1[20];
	
	/*110. DL Input Low Alarm State   (R/A)*/
	u8 dlInputLowerAlarm[MAX_BAND];
	/*111. DL Input Over(Spec) Alarm State   (R/A)*/
	u8 dlInputOverSpecAlarm[MAX_BAND];
	/*112. DL Output Over(Target) Alarm  State   (R/A)*/
	u8 dlOutputOverTargetAlarm[MAX_BAND];
	/*113. DL Output Over(Spec) Alarm  State  (R/A)*/
	u8 dlOutputOverSpecAlarm[MAX_BAND];
	/*114. DL Gain Alarm State   (R/A)*/
	u8 dlGainAlarm[MAX_BAND];
	/*115. UL Input Over(Spec) Alarm State   (R/A)*/
	u8 ulInputOverSpecAlarm[MAX_BAND];
	/*116. UL Output Over(Target) Alarm State   (R/A)*/
	u8 ulOutputOverTargetAlarm[MAX_BAND];
	/*117. UL Output Over(Spec) Alarm State   (R/A)*/
	u8 ulOutputOverSpecAlarm[MAX_BAND];
	/*118. UL Gain  Alarm State   (R/A)*/
	u8 ulGainAlarm[MAX_BAND];
	/*119. Low Isolation Alarm State   (R/A)*/
	u8 lowIsolationAlarm[MAX_BAND];
	/*120. Isolation SD Alarm State   (R/A)*/
	u8 isolationSDAlarm[MAX_BAND];
	/*121. PLL Alarm State   (R/A)*/
	u8 pllAlarm[MAX_BAND];
	/*122.High Temperature Alarm State,(R/A)*/
	u8 temperatureAlarm;
	/*123. External-1 Alarm State (R/A) */
	u8 ext1Alarm;
	/*124. External-2 Alarm State (R/A) */
	u8 ext2Alarm;
	/*125. External-3 Alarm State (R/A) */
	u8 ext3Alarm;
	/*126. External-4 Alarm State (R/A) */
	u8 ext4Alarm;
	/*127. External-5 Alarm State (R/A) */
	u8 ext5Alarm;
	/*128. Power off Alarm State 1byte (R/A) */
	u8 powerOffAlarm;
	/*129. PSU Alarm State (R/A) */
	u8 psuAlarm;
	/*130. Test Alarm State (R/W) */
	u8 testAlarm;
	/*131.Heartbeat Alarm (R)*/
	u8 HeartbeatAlarm;
	/*132. DL Input Alarm State   (R/A)*/
	u8 Reserved_132[6];


//	u8 dlInputAlarm[MAX_BAND];
//	/*133. Amp Alarm State   (R/A)*/
//	u8 AmpAlarm[MAX_BAND];

	/*134. DL Input Low Alarm (R/W)*/
	u8 dlInputLowerAlarmMask[MAX_BAND];
	/*135. DL Input Over(Spec) Alarm Mask   (R/W)*/
	u8 dlInputOverSpecAlarmMask[MAX_BAND];
	/*136. DL Output Over(Target) Alarm Mask   (R/W)*/
	u8 dlOutputOverTargetAlarmMask[MAX_BAND];
	/*137. DL Output Over(Spec) Alarm Mask   (R/W)*/
	u8 dlOutputOverSpecAlarmMask[MAX_BAND];
	/*138. DL Gain Alarm Mask   (R/W)*/
	u8 dlGainAlarmMask[MAX_BAND];
	/*139. UL Input Over(Spec) Alarm Mask   (R/W)*/
	u8 ulInputOverSpecAlarmMask[MAX_BAND];
	/*140. UL Output Over(Target) Alarm Mask   (R/W)*/
	u8 ulOutputOverTargetAlarmMask[MAX_BAND];
	/*141. UL Output Over(Spec) Alarm  Mask   (R/W)*/
	u8 ulOutputOverSpecAlarmMask[MAX_BAND];
	/*142. UL Gain  Alarm Mask   (R/W)*/
	u8 ulGainAlarmMask[MAX_BAND];
	/*143. Low Isolation Alarm Mask  (R/W)*/
	u8 lowIsolationAlarmMask[MAX_BAND];
	/*144. Isolation SD Alarm Mask   (R/W)*/
	u8 isolationSDAlarmMask[MAX_BAND];
	/*145. PLL Alarm Mask   (R/W)*/
	u8 pllAlarmMask[MAX_BAND];
	/*146. High Temperature Alarm Mask   (R/W)*/
	u8 temperatureAlarmMask;
	/*147.External-1 Alarm Mask    (R/W)*/
	u8 ext1AlarmMask;
	/*148.External-2 Alarm Mask    (R/W)*/
	u8 ext2AlarmMask;
	/*149.External-3 Alarm Mask    (R/W)*/
	u8 ext3AlarmMask;
	/*150.External-4 Alarm Mask    (R/W)*/
	u8 ext4AlarmMask;
	/*151.External-5 Alarm Mask    (R/W)*/
	u8 ext5AlarmMask;
	/*152.Power off Alarm Mask    (R/W)*/
	u8 powerOffAlarmMask;
	/*153.PSU Alarm Mask    (R/W)*/
	u8 psuAlarmMask;

	/*154.Ship_Default_Setting (R/W)*/
	u8 ShipDefaultSetting;
	/*155.Gain Alarm Setting (R/W)*/
	u16 GainAlarmSetting[MAX_BAND];
	/*156.Reserved_156 (R)*/   
	// u8 Reserved_156[37];
	// u8 Reserved_156[88];
#if 0
	////////////////////////////////////
	/*157.Sub RB (R)*/
	u8 SubRB[MAX_BAND];  
//	u16 SubRB[MAX_BAND];  
	/*158.Sub PCI (R)*/	
	u16 SubPCI[MAX_BAND]; 	
	/*159.Sub RSRP (R)*/	
	u16 SubRSRP[MAX_BAND];
	/*160.Sub RSRQ (R)*/	
	u16 SubRSRQ[MAX_BAND];	
	/*161.Sub SINR (R)*/	
	u16 SubSINR[MAX_BAND];
	/*162.Sub PLMN (R)*/	
	u32 SUBPLMN[MAX_BAND];
	/*163.Sub eNBID (R)*/	
	u32 SubeNBID[MAX_BAND];
#endif
#if 1
	/*92. Main PLMN   (R)*/
	u32 SubPlmn[MAX_BAND][3];
	s32 FreqOffset[3];
	u32 PwmDac;
	u8 AFCOnOff[3];

//	u8 Reserved_156[33];
#if 1
	s16 IsoLimit[MAX_BAND];
	u8 Reserved_156[27];
#endif
//	u8 Reserved_156[52];
	
#endif
	
	/*164.Temp Offset (R/W)*/   
	s16 TempOffset;
	/*165.ILC On/Off (R/W)*/   
	u8 ilcOnoff;

	/*166 Xth,	(R/W)*/
//	s16 Xth;
	s16 Xth[MAX_BAND];  //// Xth[0]: Xth, ilc_offset,Xth[1] ilc_offset
	/*167 DL Output Power Offset  ,	(R/W)*/
	s16 dlOutputOffset[MAX_BAND];
	/*168 UL Output Power Offset ,	(R/W)*/
	s16 ulOutputOffset[MAX_BAND];
	/*169. DL MGC ATT[3]   (R)*/  	//// dlMgcAtt
	s16 sys_dl_dnc_attn_offset[MAX_BAND];
	/*170. DL ALC ATT[3]   (R)*/	/// sys_dl_dsp_alc_attn
	s16 sys_dl_dsp_alc_attn[MAX_BAND];	/// dlAlcAtt
	/*171. UL MGC ATT[3]   (R)*/  	////ulMgcAtt
	s16 sys_ul_dnc_attn_offset[MAX_BAND];		  /// 2
	/*172. UL ALC ATT[3]   (R)*/	/// sys_ul_dsp_alc_attn
	s16 sys_ul_dsp_alc_attn[MAX_BAND];			
	/*173. ISO ATT(ILC)   (R)*/
	s16 sys_dl_dsp_ilc_attn[MAX_BAND];			/// IsoAtt
	/*174 DL DNC Gain ,	(R/W)*/
	s16 dlDncGain[MAX_BAND];
	/*175 DL UPC Gain ,	(R/W)*/
	s16 dlUpcGain[MAX_BAND];
	/*176 UL DNC Gain ,	(R/W)*/
	s16 ulDncGain[MAX_BAND];
	/*177 UL UPC Gain ,	(R/W)*/
	s16 ulUpcGain[MAX_BAND];
	/*178 DL DNC Offset ,	(R/W)*/		///sys_dl_dnc_gain_offset
	s16 sys_dl_dnc_gain_offset[MAX_BAND];
	/*179 DL UPC Offset ,	(R/W)*/		/// sys_dl_upc_gain_offset
	s16 sys_dl_upc_gain_offset[MAX_BAND];
	/*180 UL DNC Offset ,	(R/W)*/
	s16 sys_ul_dnc_gain_offset[MAX_BAND];	/// sys_ul_dnc_gain_offset
	/*181 UL UPC Offset ,	(R/W)*/			/// sys_ul_upc_gain_offset
	s16 sys_ul_upc_gain_offset[MAX_BAND];
	/*182 DL DNC RF ATTN Offset ,	(R/W)*/
	s16 dlDncAttnOffset[MAX_BAND];
	/*183 DL DNC RF ATTN ,	(R/W)*/    	/// sys_dl_sys_att1
	s16 sys_dl_sys_att1[MAX_BAND];
	/*184 UL DNC RF ATTN Offset  ,	(R/W)*/
	s16 ulDncRfAttnOffset[MAX_BAND];
	/*185 UL DNC RF ATTN ,	(R/W)*/		/// sys_ul_sys_att1
	s16 sys_ul_sys_att1[MAX_BAND]; 
////
	/*186 ATT GAIN ,	(R/W)*/   ///user_init
	s16 dl_dsp_att_user_init[MAX_BAND];
	s16 ul_dsp_att_user_init[MAX_BAND];
//	s16 AttGain[2][MAX_BAND];

	/*187 USR Gain ,	(R/W)*/
	s16 UsrGain[2][MAX_BAND];
	/*188 ALC GAIN ,	(R/W)*/
//	s16 AlcGain[2][MAX_BAND];	///// sys_ul_dsp_alc_gain
	s16 sys_dl_dsp_alc_gain[MAX_BAND];	///// sys_dl_dsp_alc_gain
	s16 sys_ul_dsp_alc_gain[MAX_BAND];	///// sys_ul_dsp_alc_gain

	/*189 DDC PWR ,	(R)*/
	s16 DdcPwr[2][MAX_BAND];
	/*190 LMS PWR ,	(R)*/
	s16 LmsPwr[2][MAX_BAND];
	/*191 ALC PWR ,	(R)*/		/// sys_dl_alc_pwr (RMS) 
	s16 sys_dl_alc_pwr[MAX_BAND];
	s16 sys_ul_alc_pwr[MAX_BAND];

	/*192 DUC PWR ,	(R)*/    	/// sys_dl_alc_pk_pwr (Peak) 	
//	s16 DucPwr[2][MAX_BAND];
	s16 sys_dl_alc_pk_pwr[MAX_BAND];
	s16 sys_ul_alc_pk_pwr[MAX_BAND];

	/*193 ISO ,	(R)*/
	s16 ISO[2][MAX_BAND];
	/*194 DL RF Output Power,	(R)*/
	s16 dlRfOutputPower[MAX_BAND];
	/*195 UL RF Output Power,	(R)*/
	s16 ulRfOutputPower[MAX_BAND];
	/*196 DL Amp On/Off,	(R/W)*/
	u8 dlAmpOnoff[MAX_BAND];
	/*197 UL Amp On/Off,	(R/W)*/
	u8 ulAmpOnoff[MAX_BAND];
	/*198 DL LNA On/Off,	(R/W)*/
	u8 dlLnaOnoff[MAX_BAND];
	/*199 UL LNA On/Off,	(R/W)*/
	u8 ulLnaOnoff[MAX_BAND];
	/*200 PLL Offset,	(R/W)*/
	s8 pllOffset[MAX_BAND];
	/*201 DL Temp ATTN ,	(R)*/
	s16 dlTempAttn[MAX_BAND]; 
	/*202 uL Temp ATTN ,	(R)*/
	s16 ulTempAttn[MAX_BAND]; 
	/*203.Modem Inservices (R)*/
	u8 ModemInservices;
	/*204.Is_Booted (R)*/
	u8 Is_Booted;
	/*205.LED Status (R)*/
	u8 LED_Status[6];
	/*206. Modem Temperature, (R)*/
	s16 Modem_temperature;
	/*207.Modem Hidden Version (R)*/
//	u8 Modem_Hidden_Version[5];
	u8 Reserved_207[5];
	
	/*208. DL_Output_Volt   (R)*/
	s16 dlOutputVolt[MAX_BAND];
	/*209. UL_Output_Volt   (R)*/
	s16 ulOutputVolt[MAX_BAND];

	/*210 ALC Setp ,	(R/W)*/
	s16 AlcSetp[2][MAX_BAND];

	/*210 ALC Setp ,	(R/W)*/
	s16 sys_dl_alc_papr[MAX_BAND];
	s16 sys_dl_alc_offset[MAX_BAND];
	s16 sys_ul_alc_offset[MAX_BAND];
	s16 sys_dl_Alc_Att[MAX_BAND];
	s16 sys_ul_Alc_Att[MAX_BAND];
	s16 sys_dl_dnc_tot[MAX_BAND];
	s16 sys_ul_dnc_tot[MAX_BAND];
	
	/*211Dummy Alarm Control Mask ,	(RW)*/
//	u8 Dummy_Alarm_Mask;
	/*212 Dummy Alarm Control Mask ,	(RW)*/
//	u8 DummyAlarm[43];
#if 1
	/*134. DL Input Low Alarm (R/W)*/
	u8 dlInputLowerAlarmDummy[MAX_BAND];
	/*135. DL Input Over(Spec) Alarm Mask	(R/W)*/
	u8 dlInputOverSpecAlarmDummy[MAX_BAND];
	/*136. DL Output Over(Target) Alarm Mask   (R/W)*/
	u8 dlOutputOverTargetAlarmDummy[MAX_BAND];
	/*137. DL Output Over(Spec) Alarm Mask	 (R/W)*/
	u8 dlOutputOverSpecAlarmDummy[MAX_BAND];
	/*138. DL Gain Alarm Mask	(R/W)*/
	u8 dlGainAlarmDummy[MAX_BAND];
	/*139. UL Input Over(Spec) Alarm Mask	(R/W)*/
	u8 ulInputOverSpecAlarmDummy[MAX_BAND];
	/*140. UL Output Over(Target) Alarm Mask   (R/W)*/
	u8 ulOutputOverTargetAlarmDummy[MAX_BAND];
	/*141. UL Output Over(Spec) Alarm  Mask   (R/W)*/
	u8 ulOutputOverSpecAlarmDummy[MAX_BAND];
	/*142. UL Gain	Alarm Mask	 (R/W)*/
	u8 ulGainAlarmDummy[MAX_BAND];
	/*143. Low Isolation Alarm Mask  (R/W)*/
	u8 lowIsolationAlarmDummy[MAX_BAND];
	/*144. Isolation SD Alarm Mask	 (R/W)*/
	u8 isolationSDAlarmDummy[MAX_BAND];
	/*145. PLL Alarm Mask	(R/W)*/
	u8 pllAlarmDummy[MAX_BAND];
	/*146. High Temperature Alarm Mask	 (R/W)*/
	u8 temperatureAlarmDummy;
	/*147.External-1 Alarm Mask    (R/W)*/
	u8 ext1AlarmDummy;
	/*148.External-2 Alarm Mask    (R/W)*/
	u8 ext2AlarmDummy;
	/*149.External-3 Alarm Mask    (R/W)*/
	u8 ext3AlarmDummy;
	/*150.External-4 Alarm Mask    (R/W)*/
	u8 ext4AlarmDummy;
	/*151.External-5 Alarm Mask    (R/W)*/
	u8 ext5AlarmDummy;
	/*152.Power off Alarm Mask	  (R/W)*/
	u8 powerOffAlarmDummy;
	/*153.PSU Alarm Mask	(R/W)*/
	u8 psuAlarmDummy;
	u8 testAlarmCtrl;
#endif
	
	/*213.Reserved_212 (R)*/   
	u8 Reserved_212[326];

//////////////////////////////////
	char            web_ver[32];
	unsigned char   periodical_report;

	u32 			pll_val1;			//
	u32 			pll_val2;			//

	u8	bandAlive[MAX_BAND];
	s16 sys_dl_dnc_alc_attn[MAX_BAND];
	s16 sys_ul_dnc_alc_attn[MAX_BAND];
	s16 sys_dl_alc_level_pk[MAX_BAND];
	s16 sys_ul_alc_level[MAX_BAND];
	char	target_local_ip_addr1[20];
	char totalAlarm;
	char AlarmLed[MAX_BAND];
	s16 sys_ul_alc_papr[MAX_BAND];
	char ModemAlarmLed;
	int	RptAlive;
	s8 AmpoffReason[MAX_BAND];
	u8 ApnId_New[50];
	/*16. APN Address (R/W)Not Use*/
	u8 ApnAddress_New[40];
	
#if 1
	u16 PLMN_TxCount_B18[4];
	u16 PLMN_RxCount_B18[4];

	u16 PLMN_TxCount_B1[4];
	u16 PLMN_RxCount_B1[4];

	u16 PLMN_TxCount_B3[4];
	u16 PLMN_RxCount_B3[4];
	s16 papr_sts[MAX_BAND];
	s16 rsrpAlc_Att[MAX_BAND];
	s16 papriso[MAX_BAND];

	/*189 AdjPwr , (R)*/
	s16 AdjPwr[2][MAX_BAND];
	s16 AdjAtt[2][MAX_BAND];
	s16 SuperCapVolt;
	s16 SuperCapTime;
	u8 isoOnOff;
	u8 InAlcOnoff;
	u8 PllTest;

	s16 ulpapr_sts[MAX_BAND];

#endif

#if 1
	u32 OperatingTime_clean;
	u8 Plmn_log;

#endif
	u32 CurrMainPlmn[MAX_BAND];
 	u32 CurrMainNeid[MAX_BAND];
};




struct repeater_struct_new
{
    /* No. 1 - Repeater Model Name (10 bytes total) */
    char Repeater_Model_Name[10];

    /* No. 2 - Repeater Type (10 bytes total) */
    uint8_t Repeater_Type[10];

    /* No. 3 - Repeater Maker (10 bytes total) */
    char Repeater_Maker[10];

    /* No. 4 - Repeater ID (2 bytes total) */
    uint8_t Repeater_ID[2];

    /* No. 5 - MU ID (1 byte total) */
    uint8_t MU_ID;

    /* No. 6 - Boot Initialization (1 byte total) */
    uint8_t Boot_Initialization;

    /* No. 7 - Is Booted (1 byte total) */
    uint8_t Is_Booted;

    /* No. 8 - Topology Set (1 byte total) */
    uint8_t Topology_Set;

    /* No. 9 - AGS OnOFF (1 byte total) */
    uint8_t AGS_OnOFF;

    /* No. 10 - ISO OnOFF (1 byte total) */
    uint8_t ISO_OnOFF;

    /* No. 11 - Topology 진행율 (1 byte total) */
    uint8_t Topology_Progress;

    /* No. 12 - AGS 진행율 (1 byte total) */
    uint8_t AGS_Progress;

    /* No. 13 - ISO 진행율 (1 byte total) */
    uint8_t ISO_Progress;

    /* No. 14 - RU Install (1 byte total) */
    uint8_t RU_Install;

    /* No. 15 - PVT_OnOff (1 byte total) */
    uint8_t PVT_OnOff;

    /* No. 16 - Serial Number(S/N) (20 bytes total) */
    char Serial_NumberS_N[20];

    /* No. 17 - Firmware Version (2 bytes total) */
    uint16_t Firmware_Version;

    /* No. 18 - FPGA Version (2 bytes total) */
    uint16_t FPGA_Version;

    /* No. 21 - MNO Insert[4] (4 bytes total) */
    uint8_t MNO_Insert[MAX_BAND][MAX_MNO_TYPE];

    /* No. 22 - MNO Type[4] (4 bytes total) */
    uint8_t MNO_Type[MAX_BAND][MAX_MNO_TYPE];

    /* No. 23 - MNO_EN[4] (table says 1 byte; conflicts with [4]) */
    uint8_t MNO_EN[MAX_BAND][MAX_MNO_TYPE];

    /* No. 24 - Type[4] (4 bytes total) */
    uint8_t Type[MAX_BAND][MAX_MNO_TYPE];

    /* No. 25 - BW[4] (4 bytes total) */
    uint8_t BW[MAX_BAND][MAX_MNO_TYPE];

    /* No. 26 - DL Input power[4] (8 bytes total) */
    uint16_t DL_Input_power[MAX_BAND][MAX_MNO_TYPE];

    /* No. 27 - DL Output power[4] (8 bytes total) */
    uint16_t DL_Output_power[MAX_BAND][MAX_MNO_TYPE];

    /* No. 28 - DL Gain[4] (8 bytes total) */
    uint16_t DL_Gain[MAX_BAND][MAX_MNO_TYPE];

    /* No. 29 - DL ATT1[4] (8 bytes total) */
    uint16_t DL_ATT1[MAX_BAND][MAX_MNO_TYPE];

    /* No. 30 - DL ATT2[4] (8 bytes total) */
    uint16_t DL_ATT2[MAX_BAND][MAX_MNO_TYPE];

    /* No. 31 - DL ALC Level[4] (8 bytes total) */
    uint16_t DL_ALC_Level[MAX_BAND][MAX_MNO_TYPE];

    /* No. 32 - DL ALC Offset[4] (8 bytes total) */
    uint16_t DL_ALC_Offset[MAX_BAND][MAX_MNO_TYPE];

    /* No. 33 - DL ALC On Off (1 byte total) */
    uint8_t DL_ALC_On_Off[MAX_BAND][MAX_MNO_TYPE];

    /* No. 34 - DL Path On Off[4] (4 bytes total) */
    uint8_t DL_Path_On_Off[MAX_BAND][MAX_MNO_TYPE];

    /* No. 35 - DL Amp On Off[4] (4 bytes total) */
    uint8_t DL_Amp_On_Off[MAX_BAND][MAX_MNO_TYPE];

    /* No. 36 - DL Isolation[4] (8 bytes total) */
    uint16_t DL_Isolation[MAX_BAND][MAX_MNO_TYPE];

    /* No. 37 - UL AGC On/Off (4 bytes total) */
    uint8_t UL_AGC_On_Off[MAX_BAND][MAX_MNO_TYPE];

    /* No. 38 - UL AGC Offset (8 bytes total) */
    uint16_t UL_AGC_Offset[MAX_BAND][MAX_MNO_TYPE];

    /* No. 39 - UL Input power[4] (8 bytes total) */
    uint16_t UL_Input_power[MAX_BAND][MAX_MNO_TYPE];

    /* No. 40 - UL Output power[4] (8 bytes total) */
    uint16_t UL_Output_power[MAX_BAND][MAX_MNO_TYPE];

    /* No. 41 - UL Gain[4] (8 bytes total) */
    uint16_t UL_Gain[MAX_BAND][MAX_MNO_TYPE];

    /* No. 42 - UL ATT[4] (8 bytes total) */
    uint16_t UL_ATT[MAX_BAND][MAX_MNO_TYPE];

    /* No. 43 - UL ALC Level[4] (8 bytes total) */
    uint16_t UL_ALC_Level[MAX_BAND][MAX_MNO_TYPE];

    /* No. 44 - UL ALC Offset[4] (8 bytes total) */
    uint16_t UL_ALC_Offset[MAX_BAND][MAX_MNO_TYPE];

    /* No. 45 - UL ALC On Off (1 byte total) */
    uint8_t UL_ALC_On_Off[MAX_BAND];

    /* No. 46 - UL Pam On/Off[4] (4 bytes total) */
    uint8_t UL_Pam_On_Off[MAX_BAND][MAX_MNO_TYPE];

    /* No. 47 - UL Amp On Off[4] (4 bytes total) */
    uint8_t UL_Amp_On_Off[MAX_BAND][MAX_MNO_TYPE];

    /* No. 48 - UL Sleep Level (2 bytes total) */
    uint16_t UL_Sleep_Level[MAX_BAND];

    /* No. 49 - UL Sleep OnOff (1 byte total) */
    uint8_t UL_Sleep_OnOff[MAX_BAND];

    /* No. 50 - Sleep Mode Staus (1 byte total) */
    uint8_t Sleep_Mode_Staus[MAX_BAND];

    /* No. 51 - Shutdown On/Off (1 byte total) */
    uint8_t Shutdown_On_Off[MAX_BAND];

 
	
	

    /* No. 136 - Band SCAN On/Off (1 byte total) */
    uint8_t Band_SCAN_On_Off;

    /* No. 137 - CW_OnOff (1 byte total) */
    uint8_t CW_OnOff;

    /* No. 138 - Temp High (2 bytes total) */
    uint16_t Temp_High;

    /* No. 139 - DL Input Low Level[4] (8 bytes total) */
    uint16_t DL_Input_Low_Level[4];

    /* No. 140 - DL Input Over Level[4] (8 bytes total) */
    uint16_t DL_Input_Over_Level[4];

    /* No. 141 - DL Output Over SD[4] (8 bytes total) */
    uint16_t DL_Output_Over_SD[4];

    /* No. 142 - Low Isolation Level[4] (8 bytes total) */
    uint16_t Low_Isolation_Level[4];

    /* No. 143 - Isolation SD Level[4] (8 bytes total) */
    uint16_t Isolation_SD_Level[4];

    /* No. 144 - UL Input Over Level[4] (8 bytes total) */
    uint16_t UL_Input_Over_Level[4];

    /* No. 145 - UL Output Over SD Level[4] (8 bytes total) */
    uint16_t UL_Output_Over_SD_Level[4];

    /* No. 146 - RU Isolation Value[16] (32 bytes total) */
    uint16_t RU_Isolation_Value[16];

    /* No. 147 - SFP Insert[4] (4 bytes total) */
    uint8_t SFP_Insert[4];

    /* No. 148 - PD Power[4] (8 bytes total) */
    uint16_t PD_Power[4];

    /* No. 149 - LD Power[4] (8 bytes total) */
    uint16_t LD_Power[4];

    /* No. 150 - Total Alarm (1 byte total) */
    uint8_t Total_Alarm;

    /* No. 151 - BAND Use 700M (1 byte total) */
    uint8_t BAND_Use_700M;

    /* No. 152 - BAND Use 800M (1 byte total) */
    uint8_t BAND_Use_800M;
	
	

    /* No. 153 - BAND Use 1700M (1 byte total) */
    uint8_t BAND_Use_1700M;

    /* No. 154 - BAND Use 2100M (1 byte total) */
    uint8_t BAND_Use_2100M;

    /* No. 155 - External-1 Alarm Type (1 byte total) */
    uint8_t External_1_Alarm_Type;

    /* No. 156 - External-2 Alarm Type (1 byte total) */
    uint8_t External_2_Alarm_Type;

    /* No. 157 - External-3 Alarm Type (1 byte total) */
    uint8_t External_3_Alarm_Type;

    /* No. 158 - External-4 Alarm Type (1 byte total) */
    uint8_t External_4_Alarm_Type;

    /* No. 159 - External-5 Alarm Type (1 byte total) */
    uint8_t External_5_Alarm_Type;

    /* No. 160 - Site Name (30 bytes total) */
    char Site_Name[30];

    /* No. 161 - Address (30 bytes total) */
    char Address[30];

    /* No. 162 - Latitude (30 bytes total) */
    char Latitude[30];

    /* No. 163 - Longitude (30 bytes total) */
    char Longitude[30];

    /* No. 164 - Install Company (30 bytes total) */
    char Install_Company[30];

    /* No. 165 - Installer Name (30 bytes total) */
    char Installer_Name[30];

    /* No. 166 - Phone (30 bytes total) */
    char Phone[30];

    /* No. 167 - Email (30 bytes total) */
    char Email[30];

    /* No. 168 - Reserved (10 bytes total) */
    //char Reserved[10];

    /* No. 19 - Alarm Duration (2 bytes total) */
    uint16_t Alarm_Duration;

    /* No. 169 - Temp Offset (2 bytes total) */
    uint16_t Temp_Offset;

    /* No. 170 - VC_PWM (2 bytes total) */
    uint16_t VC_PWM;

    /* No. 171 - MNO0_PWM (2 bytes total) */
    uint16_t MNO0_PWM;

    /* No. 172 - MNO0_SEL (1 byte total) */
    uint8_t MNO0_SEL;

    /* No. 173 - MNO1_PWM (2 bytes total) */
    uint16_t MNO1_PWM;

    /* No. 174 - MNO1_SEL (1 byte total) */
    uint8_t MNO1_SEL;

    /* No. 175 - MNO2_PWM (2 bytes total) */
    uint16_t MNO2_PWM;

    /* No. 176 - MNO2_SEL (1 byte total) */
    uint8_t MNO2_SEL;

    /* No. 177 - IR_PWM (2 bytes total) */
    uint16_t IR_PWM;

    /* No. 178 - IR_SEL (1 byte total) */
    uint8_t IR_SEL[1];

    /* No. 179 - LED Status (7 bytes total) */
    uint8_t LED_Status[7];

    /* No. 180 - LED_Test (1 byte total) */
    uint8_t LED_Test;

   	s16 papr_sts[MAX_BAND];
	s16 LmsPwr[2][MAX_BAND];

};


struct repeater_info {
//	Total  2048Byte
	/*4. serial number,(S/N) (R/W)*/
	u8 serialNumber[20];
	/*14. EMS IP Address 1(R/W)*/
	u8 ems1Ip[4];
	/*15. EMS IP Address 2(R/W)*/
	u8 ems2Ip[4];
	/*16. APN Address (R/W)*/
	u8 ApnAddress[20];
	/*17. APN  ID (R/W)*/
//	u8 ApnId[20];
//	u8 ApnId[25];
	u8 ApnId[30];
	/*18. APN Password (R/W)*/
	u8 ApnPassword[20];
	/*20.temp high limit,(R/W)*/
	s16 tempHighLimit;
	/*21.Heartbeat Time,(R/W)*/
	u8 HeartbeatTime[2];
//	/*25. Operating Time (R) */
//	u8 OperatingTime[11];
	/*22.Alarm Duration,(R/W)*/
	u16 alarmDuration;
	/*26.External-1 Alarm Type (R/W)*/
	u8 ext1_alarm_type;
	/*27.External-2 Alarm Type (R/W)*/
	u8 ext2_alarm_type;
	/*28.External-3 Alarm Type (R/W)*/
	u8 ext3_alarm_type;
	/*29.External-4 Alarm Type (R/W)*/
	u8 ext4_alarm_type;
	/*30.External-5 Alarm Type (R/W)*/
	u8 ext5_alarm_type;
	/*31.External-1 Alarm Name (R/W)*/
	u8 ext1_alarm_name[42];
	/*32.External-2 Alarm Name (R/W)*/
	u8 ext2_alarm_name[42];
	/*33.External-3 Alarm Name (R/W)*/
	u8 ext3_alarm_name[42];
	/*34.External-4 Alarm Name (R/W)*/
	u8 ext4_alarm_name[42];
	/*35.External-5 Alarm Name (R/W)*/
	u8 ext5_alarm_name[42];
	/*38.FW Download (R/W)*/
	u8 FwDownload;
	/*40.FW Download Server IP Address(R/W)*/
	u8 FwDownloadSvrIP[4];
	/*41.FW Download File Path(R/W)*/
	u8 FwDownloadFilePath[50];
	/*42.FW Name1(R/W)*/
//	u8 FwName1[50];
	u8 Reseved_1[20];
	/*43.FW Name2(R/W)*/
//	u8 FwName2[50];
	u8 Reseved_2[20];

	/*44.FW Download Server User ID(R/W)*/
	u8 FwDownloadUserID[20];
	/*45.FW Download Server Password(R/W)*/
	u8 FwDownloadPassword[20];
	/*46.Authentication key(R/W)*/
	u8 AuthenticationKey[2048];
	/*47.Log File Upload(R/W)*/
	u8 LogFileUpload[4];
	/*49.Log File Path(R/W)*/
	u8 LogFilePath[50];
	/*50.Log File Name1(R/W)*/
	u8 LogFileName1[20];
	/*51.Log File Name2(R/W)*/
	u8 LogFileName2[20];

	////////////RF Config
	/*64. DL Gain Set[3]   (R/W)*/
	s16 dlSetGain[MAX_BAND];
	/*66. DL Input Low Level[3]   (R/W)*/
	s16 dlInputLowLevel[MAX_BAND];
	/*67. DL Input Over Level(Spec)[3]	 (R/W)*/
	s16 dlInputOverLevelSpec[MAX_BAND];
	/*69. DL Output Over Level(Target)[3]  (R/W)*/
	s16 dlOutputOverLevelTarget[MAX_BAND];
	/*70. DL Output Over Level(Spec)[3]   (R/W)*/
	s16 dlOutputOverLevelSpec[MAX_BAND];
	/*71. DL ALC On/Off[3]	 (R/W)*/
	s8 dlAlcOnoff[MAX_BAND];
	/*72. Amp On/Off[3]  (R/W)*/
	s8 AmpOnoff[MAX_BAND];
	/*74. UL Gain SET[3]   (R/W)*/
	s16 ulSetGain[MAX_BAND];
	/*76. UL Input Over Level(Spec)[3]	(R/W)*/
	s16 ulInputOverLevelSpec[MAX_BAND];
	/*78. UL Output Over Level(Target)[3]	(R/W)*/
	s16 ulOutputOverLevelTarget[MAX_BAND];
	/*79. UL Output Over Level(Spec)[3]   (R/W)*/
	s16 ulOutputOverLevelSpec[MAX_BAND];
	/*80. UL ALC On/Off[3]	 (R/W)*/
	s8 ulAlcOnoff[MAX_BAND];
	/*81. Link Balanced On/Off[3]	(R/W)*/
	s8 LinkBalancedOnOff[MAX_BAND];
	/*82. UL Gain offset[3]   (R/W)*/
	s16 ulGainoffset[MAX_BAND];
	/*84. Low Isolation Level[3]   (R/W)*/
	s16 LowIsolationLevel[MAX_BAND];
	/*85. Isolation SD Level[3]   (R/W)*/
	s16 IsolationSDLevel[MAX_BAND];
	/*86. Auto Filter On/Off   (R/W)*/
	u8 AutoFilterOnOff[MAX_BAND];
	/*87. Bandwdith   (R/W)*/
	u8 Bandwdith[MAX_BAND];
	/*88. EARFCN   (R/W)*/
	u32 EARFCN[MAX_BAND];
	/*89. Amp Reset   (R/W)*/
	u8 AmpReset[MAX_BAND];
	/*90. Shutdown On/Off (R/W)*/
	s8 ShutdownOnOff[MAX_BAND];
	/*91. Center Frequency	 (R/W)*/
	s32 CenterFrequency[MAX_BAND];

	/*134. DL Input Low Alarm (R/W)*/
	u8 dlInputLowerAlarmMask[MAX_BAND];
	/*135. DL Input Over(Spec) Alarm Mask	(R/W)*/
	u8 dlInputOverSpecAlarmMask[MAX_BAND];
	/*136. DL Output Over(Target) Alarm Mask   (R/W)*/
	u8 dlOutputOverTargetAlarmMask[MAX_BAND];
	/*137. DL Output Over(Spec) Alarm Mask	 (R/W)*/
	u8 dlOutputOverSpecAlarmMask[MAX_BAND];
	/*138. DL Gain Alarm Mask	(R/W)*/
	u8 dlGainAlarmMask[MAX_BAND];
	/*139. UL Input Over(Spec) Alarm Mask	(R/W)*/
	u8 ulInputOverSpecAlarmMask[MAX_BAND];
	/*140. UL Output Over(Target) Alarm Mask   (R/W)*/
	u8 ulOutputOverTargetAlarmMask[MAX_BAND];
	/*141. UL Output Over(Spec) Alarm  Mask   (R/W)*/
	u8 ulOutputOverSpecAlarmMask[MAX_BAND];
	/*142. UL Gain	Alarm Mask	 (R/W)*/
	u8 ulGainAlarmMask[MAX_BAND];
	/*143. Low Isolation Alarm Mask  (R/W)*/
	u8 lowIsolationAlarmMask[MAX_BAND];
	/*144. Isolation SD Alarm Mask	 (R/W)*/
	u8 isolationSDAlarmMask[MAX_BAND];
	/*145. PLL Alarm Mask	(R/W)*/
	u8 pllAlarmMask[MAX_BAND];
	/*146. High Temperature Alarm Mask	 (R/W)*/
	u8 temperatureAlarmMask;
	/*147.External-1 Alarm Mask    (R/W)*/
	u8 ext1AlarmMask;
	/*148.External-2 Alarm Mask    (R/W)*/
	u8 ext2AlarmMask;
	/*149.External-3 Alarm Mask    (R/W)*/
	u8 ext3AlarmMask;
	/*150.External-4 Alarm Mask    (R/W)*/
	u8 ext4AlarmMask;
	/*151.External-5 Alarm Mask    (R/W)*/
	u8 ext5AlarmMask;
	/*152.Power off Alarm Mask	  (R/W)*/
	u8 powerOffAlarmMask;
	/*153.PSU Alarm Mask	(R/W)*/
	u8 psuAlarmMask;

	/*155.Gain Alarm Setting (R/W)*/
	u16 GainAlarmSetting[MAX_BAND];
	////////////////////////////////////
	/*164.Temp Offset (R/W)*/	
	s16 TempOffset;
	/*165.ILC On/Off (R/W)*/   
	u8 ilcOnoff;

	/*166 Xth,	(R/W)*/
	s16 Xth;
	/*167 DL Output Power Offset  , (R/W)*/
	s16 dlOutputOffset[MAX_BAND];
	/*168 UL Output Power Offset ,	(R/W)*/
	s16 ulOutputOffset[MAX_BAND];
	/*174 DL DNC Gain , (R/W)*/
	s16 dlDncGain[MAX_BAND];
	/*175 DL UPC Gain , (R/W)*/
	s16 dlUpcGain[MAX_BAND];
	/*176 UL DNC Gain , (R/W)*/
	s16 ulDncGain[MAX_BAND];
	/*177 UL UPC Gain , (R/W)*/
	s16 ulUpcGain[MAX_BAND];
	/*178 DL DNC Offset ,	(R/W)*/
	s16 dlDncGainOffset[MAX_BAND];
	/*179 DL UPC Offset ,	(R/W)*/
	s16 dlUpcGainOffset[MAX_BAND];
	/*180 UL DNC Offset ,	(R/W)*/
	s16 ulDncGainOffset[MAX_BAND];
	/*181 UL UPC Offset ,	(R/W)*/
	s16 ulUpcGainOffset[MAX_BAND];
	/*182 DL DNC RF ATTN Offset ,	(R/W)*/
	s16 dlDncAttnOffset[MAX_BAND];
	/*183 DL DNC RF ATTN ,	(R/W)*/
	s16 dlDncRfAttn[MAX_BAND];
	/*184 UL DNC RF ATTN Offset  ,	(R/W)*/
	s16 ulDncRfAttnOffset[MAX_BAND];
	/*185 UL DNC RF ATTN ,	(R/W)*/
	s16 ulDncRfAttn[MAX_BAND]; 
////
	/*186 ATT GAIN ,	(R/W)*/
	s16 AttGain[2][MAX_BAND];
	/*187 USR Gain ,	(R/W)*/
	s16 UsrGain[2][MAX_BAND];
	/*188 ALC GAIN ,	(R/W)*/
	s16 AlcGain[2][MAX_BAND];

	/*200 PLL Offset,	(R/W)*/
	s8 pllOffset[MAX_BAND];
	s16 AlcSetp[2][MAX_BAND];	

	s16 sys_dl_dnc_attn_offset[MAX_BAND];
	s16 sys_ul_dnc_attn_offset[MAX_BAND];

	s16 sys_dl_alc_papr[MAX_BAND];
	s16 sys_dl_alc_offset[MAX_BAND];
	s16 sys_ul_alc_offset[MAX_BAND];

	/*42.FW Name1(R/W)*/
	u8 FwName1[50];
	/*43.FW Name2(R/W)*/
	u8 FwName2[50];
	
	s16 sys_ul_alc_papr[MAX_BAND];
	s8 AmpoffReason[MAX_BAND];
	/*61.Modem Band Select (R/W) */
	u8 ModemBandSelect;
	s16 __Xth[3];
	u8 ApnId_New[50];
	u8 ApnAddress_New[40];
	/*25. Operating Time (R) */
	u8 OperatingTime[11];	
	
	u32 PwmDac;
	s16 IsoLimit[MAX_BAND];
	u8 InAlcOnoff;
};


typedef enum {
	dlInputLowerAlarmCnt_B18 = 0,		//0
	dlInputLowerAlarmCnt_B3,			//1
	dlInputLowerAlarmCnt_B1,			//2
	dlInputOverSpecAlarmCnt_B18,		//3
	dlInputOverSpecAlarmCnt_B3,			//4
	dlInputOverSpecAlarmCnt_B1,			//5
	dlOutputOverTargetAlarmCnt_B18,		//6
	dlOutputOverTargetAlarmCnt_B3,		//7
	dlOutputOverTargetAlarmCnt_B1,		//8
	dlOutputOverSpecAlarmCnt_B18,		//9
	dlOutputOverSpecAlarmCnt_B3,		//10
	dlOutputOverSpecAlarmCnt_B1,		//11
	dlGainAlarmCnt_B18,					//12
	dlGainAlarmCnt_B3,					//13
	dlGainAlarmCnt_B1,					//14
	ulInputOverSpecAlarmCnt_B18,		//15
	ulInputOverSpecAlarmCnt_B3,			//16
	ulInputOverSpecAlarmCnt_B1,			//17
	ulOutputOverTargetAlarmCnt_B18,		//18
	ulOutputOverTargetAlarmCnt_B3,		//19
	ulOutputOverTargetAlarmCnt_B1,		//20
	ulOutputOverSpecAlarmCnt_B18,		//21
	ulOutputOverSpecAlarmCnt_B3,		//22
	ulOutputOverSpecAlarmCnt_B1,		//23
	ulGainAlarmCnt_B18,					//24
	ulGainAlarmCnt_B3,					//25
	ulGainAlarmCnt_B1,					//26
	lowIsolationAlarmCnt_B18,			//27
	lowIsolationAlarmCnt_B3,			//28
	lowIsolationAlarmCnt_B1,			//29
	isolationSDAlarmCnt_B18,			//30
	isolationSDAlarmCnt_B3,				//31
	isolationSDAlarmCnt_B1,				//32
	pllAlarmCnt_B18,					//33
	pllAlarmCnt_B3,						//34
	pllAlarmCnt_B1,						//35
	temperatureAlarmCnt,				//36
	ext1AlarmCnt,						//37
	ext2AlarmCnt,						//38
	ext3AlarmCnt,						//39
	ext4AlarmCnt,						//40
	ext5AlarmCnt,						//41
	powerOffAlarm_Cnt,					//42
	psuAlarmCnt,						//43

} rf_alarm_t;			

#if 1


u8 powerOffAlarm;
u8 psuAlarm;


#endif

struct faInfo
{
	uint8_t lteFaCtrl;
	uint8_t icsFaCtrl;

	uint8_t sysDlPathOnoff[2];
	uint8_t sysUlPathOnoff[2];
};

struct ampInfo
{
	uint8_t sysDlHpaOnoff;
	uint8_t sysUlHpaOnoff;
};

/* �ø��� ���� ���Ͻý��ۿ� ����Ǵ� ������ ����
 */
struct sn_info
{
	uint8_t 	serialNumber[20];
	char  		repeater_sn[16];                    //ascii

};

struct fpga_struct
{
	unsigned char fpga;
	u32 psa_base;
	u32 reg_base;
};

struct fpga_info
{
	unsigned char fpga;
};

struct fpga_desc
{
	char name[32];		/* Bank Name                        	*/
	unsigned int start; /* Start Address of this fpga bank		*/
	unsigned int end;	/* End Address of this fpga bank		*/
	unsigned int size;	/* Size of Configuration Image			*/
};

struct hpa_info {
	unsigned char 			sys_hpa_onoff[3];
};


struct ApnID_info {
	u8 ApnId_New[50];
	u8 ApnAddress_New[40];
};


#pragma pack()





/* APIs */
// extern struct repeater_struct *getRptDev(void);
//extern short sys_dl_alc_over_attn[2];
//extern short sys_ul_alc_over_attn[2];

extern unsigned short dl_shutdown_alarm[2];
extern unsigned short ul_shutdown_alarm[2];

extern int loadRepeaterInfo(struct repeater_struct *pdev);
extern void saveRepeaterInfo(struct repeater_struct *pdev);
extern void saveRepeaterInfoDef(void);

extern int loadApnIDInfo(struct repeater_struct *pdev);
extern void saveApnIDInfo(struct repeater_struct *pdev);
extern void saveApnIDInfoDef(struct repeater_struct *pdev);

extern int loadFwdHpaInfo(struct repeater_struct *pdev);
extern void saveFwdHpaInfo(struct repeater_struct *pdev);
extern void saveFwdHpaInfoDef(struct repeater_struct *pdev);
extern int loadRvsHpaInfo(struct repeater_struct *pdev);
extern void saveRvsHpaInfo(struct repeater_struct *pdev);
extern void saveRvsHpaInfoDef(struct repeater_struct *pdev);

extern void seconds_sleep(unsigned seconds);
extern void milliseconds_sleep(unsigned long mSec);

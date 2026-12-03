
#ifndef __PROTOCOL_PRIVATE_SAU__
#define __PROTOCOL_PRIVATE_SAU__
#include <stdint.h>
#include "stddefs.h"

/*	
 *	Frame info
 */
typedef struct  {
	uint8_t    			srcID_type;
	uint8_t    			srcID_branch;
	uint8_t    			srcID_port;
	uint8_t    			srcID_id;
	
	uint8_t    			destID_type;
	uint8_t    			destID_branch;
	uint8_t    			destID_port;
	uint8_t    			destID_id;
} frame_info;
#define AD3T_SAU_Type 514
#define TRY_NO 0x30

#define SerBuffNo 4096

#define DEBUG_PORT 0
#define RCPU_PORT 1

/*FPGA File Select */
#define BAND_5M 0
#define BAND_10M 1
#define BAND_15M 2
#define BAND_20M 3

/*WCDMA FA */
#define FA1 1
#define FA2 2
#define FA3 3

#define SAU_ID						 0x0202

/* Protocol ëª…ë ¹́–´ ́ •́�˜ */
#define PSA_STAT_REQ 0x09
#define PSA_STAT_ACK 0x89

#define DEVICE_ID_LOOKUP_REQ 0x0A
#define DEVICE_ID_LOOKUP_ACK 0x8A

#define MAIN_STAT_REQ 0x00
#define MAIN_STAT_ACK 0x80
#define MAIN_CTRL_REQ 0x01
#define MAIN_CTRL_ACK 0x81

#define TREE_REQ 0x60
#define TREE_ACK 0x61

#define TOPO_REQ 0xBA
#define TOPO_ACK 0xBB

#define SYS_STAT_REQ 0x20
#define SYS_STAT_ACK 0xA0
#define SYS_CTRL_REQ 0x21
#define SYS_CTRL_ACK 0xA1

#define MODEM_STAT_REQ 0x30
#define MODEM_STAT_ACK 0xB0
#define MODEM_CTRL_REQ 0x31
#define MODEM_CTRL_ACK 0xB1

#define ICS_STAT_REQ 0x02
#define ICS_STAT_ACK 0x82
#define ICS_CTRL_REQ 0x03
#define ICS_CTRL_ACK 0x83

#define TABLE_STAT_REQ 0x04
#define TABLE_STAT_ACK 0x84
#define TABLE_CTRL_REQ 0x05
#define TABLE_CTRL_ACK 0x85

#define TABLE_OFS_CTRL_REQ 0x22
#define TABLE_OFS_CTRL_ACK 0xA2

#define ADC_REQ 0x06
#define ADC_ACK 0x86

#define UNINSTALL_REQ 0x07
#define UNINSTALL_ACK 0x87

#define MODEM_STAT_REQ 0x30
#define MODEM_STAT_ACK 0xB0
#define MODEM_CTRL_REQ 0x31
#define MODEM_CTRL_ACK 0xB1

#define M_MODEM_REQ 0x08
#define M_MODEM_ACK 0x88

#define DN_FIRM_START_REQ 0x10
#define DN_FIRM_START_ACK 0x90

#define DN_FIRM_DATA_REQ 0x11
#define DN_FIRM_DATA_ACK 0x91

#define DN_FIRM_END_REQ 0x12
#define DN_FIRM_END_ACK 0x92

#define DN_FPGA_START_REQ 0x13
#define DN_FPGA_START_ACK 0x93

#define DN_FPGA_DATA_REQ 0x14
#define DN_FPGA_DATA_ACK 0x94

#define DN_FPGA_END_REQ 0x15
#define DN_FPGA_END_ACK 0x95

#define LOG_LOAD_REQ 0x16
#define LOG_LOAD_ACK 0x96

#define LOG_ERASE_REQ 0x17
#define LOG_ERASE_ACK 0x97

#define LOG_CNT_REQ 0x18
#define LOG_CNT_ACK 0x98

#define SYS_RST_REQ 0x19
#define SYS_RST_ACK 0x99

/* Protocol-Ex ́ •́�˜ */
#define FIRM_DOWN_START_REQ 0x10
#define FIRM_DOWN_START_ACK 0x90
#define FPGA_DOWN_START_REQ 0x13
#define FPGA_DOWN_START_ACK 0x93

#define FIRM_DOWN_DATA_REQ 0x11
#define FIRM_DOWN_DATA_ACK 0x91
#define FPGA_DOWN_DATA_REQ 0x14
#define FPGA_DOWN_DATA_ACK 0x94

#define FIRM_DOWN_END_REQ 0x12
#define FIRM_DOWN_END_ACK 0x92
#define FPGA_DOWN_END_REQ 0x15
#define FPGA_DOWN_END_ACK 0x95


#define ERROR_STATUS 0xDA
#define LOG_LOAD_REQ 0x16
#define LOG_LOAD_ACK 0x96

#define LOG_ERASE_REQ 0x17
#define LOG_ERASE_ACK 0x97

#define LOG_CNT_REQ 0x18
#define LOG_CNT_ACK 0x98

#define SYS_RST_REQ 0x19
#define SYS_RST_ACK 0x99

#define FACTO_CTRL_REQ 0x33
#define FACTO_CTRL_ACK 0xB3

#define FACTO_LOAD_REQ 0x34
#define FACTO_LOAD_ACK 0xB4

#define LED_CTRL_REQ 0x35
#define LED_CTRL_ACK 0xB5

#define MODEM_OFF_CTRL_REQ 0x36
#define MODEM_OFF_CTRL_ACK 0xB6

// #define GUI_MAIN_STATUS_CMD				0x00
// #define GUI_MAIN_CONTROL_CMD			0x01

#define GUI_HID_STATUS_CMD 0xF0
#define GUI_HID_CONTROL_CMD 0xF1

// Table
#define GUI_TBL_STATUS_CMD 0x76
#define GUI_TBL_CONTROL_CMD 0x75

// Spectrum
#define GUI_DL_SPT_800M_IN_CMD 0x20
#define GUI_DL_SPT_800M_OUT_CMD 0x21
#define GUI_DL_SPT_1800M_IN_CMD 0x22
#define GUI_DL_SPT_1800M_OUT_CMD 0x23
#define GUI_DL_SPT_2100M_IN_CMD 0x24
#define GUI_DL_SPT_2100M_OUT_CMD 0x25

#define GUI_UL_SPT_800M_IN_CMD 0x26
#define GUI_UL_SPT_800M_OUT_CMD 0x27
#define GUI_UL_SPT_1800M_IN_CMD 0x28
#define GUI_UL_SPT_1800M_OUT_CMD 0x29
#define GUI_UL_SPT_2100M_IN_CMD 0x2A
#define GUI_UL_SPT_2100M_OUT_CMD 0x2B

#define GUI_DIG_CPU_START_CMD 0x0B
#define GUI_DIG_CPU_START2_CMD 0x0C
#define GUI_DIG_CPU_DATA_CMD 0x0D
#define GUI_DIG_CPU_END_CMD 0x0E

#define GUI_DIG_FPGA_START_CMD 0xD0
#define GUI_DIG_FPGA_START2_CMD 0xD1
#define GUI_DIG_FPGA_DATA_CMD 0xD2
#define GUI_DIG_FPGA_END_CMD 0xD3

#define StatusCMD 0x00              // ́¤‘ê³„ê¸° Staus
#define ControlCMD 0x01             // ́¤‘ê³„ê¸° Control
#define AlarmCMD 0x02               // ́¤‘ê³„ê¸° Alarm
#define DownloadCMD 0x0B            // ́¤‘ê³„ê¸° ë‹¤́�´ë¡œë“œ 1,2́°¨ í†µë³´
#define DownloadCMDConfirm 0x0C     // ́¤‘ê³„ê¸° ë‹¤́�´ë¡œë“œ í†µë³´ í™•́�¸
#define DownloadDataCMD 0x0D        // ́¤‘ê³„ê¸° ë‹¤́�´ë¡œë“œ Data
#define DownloadDataCMDConfirm 0x0E // ́¤‘ê³„ê¸° ë‹¤́�´ë¡œë“œ í™•́�¸
// #define TableControlCMD				0x75	// Table ́„¤́ •
// #define TableStatusCMD				0x76	// Table ́¡°í�Œ
#define TableControlCMD 0xF0  // Table ́„¤́ •
#define TableStatusCMD 0xF1   // Table ́¡°í�Œ
#define Conection_Report 0x05 // ́¤‘ê³„ê¸° ́—°ê²°́ƒ�íƒœ ë³´ê³ 
#define AutoReportSCODE 0x04

// #define GUI_MAIN_STATUS_CMD			0x60
// #define GUI_MAIN_CONTROL_CMD		0x61
#define GUI_ICS_STATUS_CMD 0x62
#define GUI_ICS_CONTROL_CMD 0x63

#define NMSDownloadCMD 0x50     // ́¤‘ê³„ê¸° ë‹¤́�´ë¡œë“œ
#define NMSDownloadConfirm 0x51 // ́¤‘ê³„ê¸° ë‹¤́�´ë¡œë“œ


////////////////////////////////////////////////////////////////
//	Download ê´€ë ¨ ́��ë£Œêµ¬́¡°
////////////////////////////////////////////////////////////////

struct __downParam {
  short totFrame;
  short curFrame;
  short max_size;

  ////////////////////////////////////////////
  int f_len;
  unsigned short totCRC;
  unsigned char version;
};

struct downParam {
	short 				totFrame;
	short 				curFrame;
	short 				max_size;
	short 				filetype;
	unsigned long       filesize;

	char down_status;
	int f_offset;
	int f_start;
	////
	int f_len;
	unsigned short totCRC;
	unsigned char version;
};


struct downDesc {
  char filename[16];
  int filesize;
  char filetype;
  char compress;
  short year;
  short month;
  short day;
  short hous;
  short minutes;
  short seconds;
  char down_status;
};

struct psaStruct {
  short psa_chan_offset;
  short psa_papr;
  short psa_chan_pwr;
  short psa_data[1024];
};
#define _local_B1 231820000
#define _local_B3 135400000
#define _local_N78 368640000

extern unsigned short Generate_CRC(char *buf_ptr, int len);

/* Protocol Requirement (Req) and Acknowledge (Ack) Functions */
extern int TreeAck(char *buf, const frame_info* fr_info);

extern void PsaStatReq(char *buf, short *band,
                       short *Chan);
extern int PsaStatAck(char *buf, const frame_info *fr_info, short band,
                      short chan, char cmd);


extern int MainStatAck(char *buf,  const frame_info *fr_info, unsigned char cmd);
extern void MainCtrlReq(char *buf);

extern void SysStatReq(char *buf, int *source_id, int *dest_id, short *band);
extern int SysStatAck(char *buf, int source_id, int dest_id, short band,
                      unsigned cmd);

// extern int TblStatReq(char *buf, int *source_id, int *dest_id, short *band, uchar *tblType, struct tbl_desc **pdesc);
// extern int TblStatAck(char *buf, int source_id, int dest_id, short band, uchar tblType, struct tbl_desc *pdesc, unsigned cmd);

// extern int TblCtrlReq(char *buf, short *band, unsigned char *tblType, struct
// tbl_desc **pdesc); extern int TblOfsCtrlReq(char *buf, short *band, unsigned
// char *tblType, struct tbl_desc **pdesc);

extern void IcsStatReq(char *buf, int *source_id, int *dest_id, short *band,
                       short *Chan);
extern int IcsStatAck(char *buf, int source_id, int dest_id, short band, unsigned char cmd);
extern void IcsCtrlReq(char *buf, int *source_id, int *dest_id, short *band,
                       short *fa_type);

extern void AdcStatReq(char *buf, int *source_id, int *dest_id, short *band);
extern int AdcStatAck(char *buf, int source_id, int dest_id, short band,
                      unsigned char cmd);

extern int DeviceIDLookupAck(char *buf);

// extern void ModemStatAck(char *buf, short band, unsigned cmd);
// extern void ModemCtrlReq(char *buf, short *band);

extern int getPacket(int idx, char *cmd, char *tmppkt, char *err, frame_info *fr_info);
extern void protocolHandleCmd(char cmd, char *rx_buf, const frame_info *fr_info);

// extern struct fpga_desc	fpga_list[4];

extern unsigned char AnalyzeAidData(char *buf, unsigned char Type);

extern int NR1821_SystemStatAck(char *buf, short band);
int NR1821_SystemStatAck_Type(char *buf, short band);

extern void NR1821_SystemStatusReq(char *buf, short *band);
extern void NR1821_SystemCtrlReq(char *buf, short *band);
extern void NR1821_SystemCtrlReq_Type(char *buf, short *band);

// extern struct repeater_struct *getRptDev(void);

extern void NR1821_IcsStatusReq(char *buf, short *band);
extern int NR1821_IcsStatAck(char *buf, short band);

extern void getRepeaterInfo_AID();

///////////////////////AID NR1821

struct __WRCS_Format {
  // Head
  unsigned char Sync[4]; // Sync = 0x16
  // Information
  unsigned char TryNo;      // Try Number
  unsigned char BodyLen[2]; // Body Length
  unsigned char CheckSum;   // Try No ́™€ Length́�˜ Check Sum

  /////////////////////////////////////////
  unsigned char SubID[3];  // 0: Dest
  unsigned char Command;   // Command
  unsigned char RCode;     // Repeater Code
  unsigned char SubLen[2]; // SUB_DATA filed length
  unsigned char SubData[SerBuffNo];
  //////////////////////////////////////////////////
  unsigned int SubLength;
  unsigned int Crc; // SIO CRC
  unsigned char IsItError;
  unsigned char ErrCode;
  unsigned char CrcOK;
  unsigned int BodyLength;
};

extern struct __WRCS_Format *getWRCSRecv(void);
extern struct __WRCS_Format *getWRCSSend(void);
#endif
#define TRY_NO	0x30

#define DEBUG_PORT	0
#define RCPU_PORT	1

/*FPGA File Select */
#define BAND_Off		0
#define BAND_5M			1
#define BAND_10M		2
#define BAND_15M		3
#define BAND_20M		4 	

/*WCDMA FA */
#define FA1				1
#define FA2				2
#define FA3				3

/* Protocol ���ɾ� ���� */
#define	PSA_STAT_REQ			0x09
#define PSA_STAT_ACK			0x89

#define	RPT_INFO_REQ			0x0A
#define RPT_INFO_ACK			0x8A

#define	MAIN_STAT_REQ			0x00
#define MAIN_STAT_ACK			0x80
#define MAIN_CTRL_REQ			0x01
#define MAIN_CTRL_ACK			0x81

#define ICS_STAT_REQ			0x02
#define ICS_STAT_ACK			0x82
#define ICS_CTRL_REQ			0x03
#define ICS_CTRL_ACK			0x83

#define TABLE_STAT_REQ			0x04
#define TABLE_STAT_ACK			0x84
#define TABLE_CTRL_REQ			0x05
#define TABLE_CTRL_ACK			0x85

#define TABLE_OFS_CTRL_REQ		0x22
#define TABLE_OFS_CTRL_ACK		0xA2

#define ADC_REQ					0x06
#define ADC_ACK					0x86

#define UNINSTALL_REQ			0x07
#define UNINSTALL_ACK			0x87

#define	MODEM_STAT_REQ			0x30
#define MODEM_STAT_ACK			0xB0
#define MODEM_CTRL_REQ			0x31
#define MODEM_CTRL_ACK			0xB1

#define M_MODEM_REQ				0x08
#define M_MODEM_ACK				0x88

#define DN_FIRM_START_REQ		0x10
#define DN_FIRM_START_ACK		0x90

#define DN_FIRM_DATA_REQ		0x11
#define DN_FIRM_DATA_ACK		0x91

#define DN_FIRM_END_REQ			0x12
#define DN_FIRM_END_ACK			0x92

#define DN_FPGA_START_REQ		0x13
#define DN_FPGA_START_ACK		0x93

#define DN_FPGA_DATA_REQ		0x14
#define DN_FPGA_DATA_ACK		0x94

#define DN_FPGA_END_REQ			0x15
#define DN_FPGA_END_ACK			0x95

#define LOG_LOAD_REQ			0x16
#define LOG_LOAD_ACK			0x96

#define LOG_ERASE_REQ			0x17
#define LOG_ERASE_ACK			0x97

#define LOG_CNT_REQ				0x18
#define LOG_CNT_ACK				0x98

#define SYS_RST_REQ				0x19
#define SYS_RST_ACK				0x99

/* Protocol-Ex ���� */
#define DOWN_START_REQ			0x10
#define DOWN_START_ACK			0x90

#define DOWN_DATA_REQ			0x11
#define DOWN_DATA_ACK			0x91

#define DOWN_END_REQ			0x12
#define DOWN_END_ACK			0x92

#define LOG_LOAD_REQ			0x16
#define LOG_LOAD_ACK			0x96

#define LOG_ERASE_REQ			0x17
#define LOG_ERASE_ACK			0x97

#define LOG_CNT_REQ				0x18
#define LOG_CNT_ACK				0x98

#define SYS_RST_REQ				0x19
#define SYS_RST_ACK				0x99

#define FACTO_CTRL_REQ			0x33
#define FACTO_CTRL_ACK			0xB3

#define FACTO_LOAD_REQ			0x34
#define FACTO_LOAD_ACK			0xB4

#define LED_CTRL_REQ			0x35
#define LED_CTRL_ACK			0xB5

#define MODEM_OFF_CTRL_REQ		0x36
#define MODEM_OFF_CTRL_ACK		0xB6

#define GUI_MAIN_STATUS_CMD				0x00
#define GUI_MAIN_CONTROL_CMD			0x01

#define GUI_HID_STATUS_CMD				0xF0
#define GUI_HID_CONTROL_CMD				0xF1

// Table
#define GUI_TBL_STATUS_CMD				0x76
#define GUI_TBL_CONTROL_CMD				0x75

// Spectrum
#define GUI_DL_SPT_800M_IN_CMD			0x20
#define GUI_DL_SPT_800M_OUT_CMD			0x21
#define GUI_DL_SPT_1800M_IN_CMD			0x22
#define GUI_DL_SPT_1800M_OUT_CMD		0x23
#define GUI_DL_SPT_2100M_IN_CMD			0x24
#define GUI_DL_SPT_2100M_OUT_CMD		0x25

#define GUI_UL_SPT_800M_IN_CMD			0x26
#define GUI_UL_SPT_800M_OUT_CMD			0x27
#define GUI_UL_SPT_1800M_IN_CMD			0x28
#define GUI_UL_SPT_1800M_OUT_CMD		0x29
#define GUI_UL_SPT_2100M_IN_CMD			0x2A
#define GUI_UL_SPT_2100M_OUT_CMD		0x2B

#define GUI_DIG_CPU_START_CMD			0x0B
#define GUI_DIG_CPU_START2_CMD			0x0C
#define GUI_DIG_CPU_DATA_CMD			0x0D
#define GUI_DIG_CPU_END_CMD				0x0E

#define GUI_DIG_FPGA_START_CMD			0xD0
#define GUI_DIG_FPGA_START2_CMD			0xD1
#define GUI_DIG_FPGA_DATA_CMD			0xD2
#define GUI_DIG_FPGA_END_CMD			0xD3


#define DownloadCMD						0x0B	// �߰�� �ٿ�ε� 1,2�� �뺸
#define DownloadCMDConfirm				0x0C	// �߰�� �ٿ�ε� �뺸 Ȯ��
#define DownloadDataCMD					0x0D	// �߰�� �ٿ�ε� Data
#define DownloadDataCMDConfirm			0x0E	// �߰�� �ٿ�ε� Ȯ��


#define TableControlCMD				0xF0	// Table ����
#define TableStatusCMD				0xF1	// Table ��ȸ

////////////////////////////////////////////////////////////////
//	Download ���� �ڷᱸ��
////////////////////////////////////////////////////////////////
#define	FIRM_MAX_SIZE		1024*1024			/* 512KB */
#define	FPGA_MAX_SIZE		7*1024*1024			/*   7MB */

// struct downParam {
// 	short				totFrame;
// 	short				curFrame;
// 	short				max_size;
	        			
// 	int					f_offset;
// 	int 				f_start;
// ////////////////////////////////////////////	
// 	int 				f_len;
// 	unsigned short		totCRC;
// 	unsigned char		version;	
// };

// struct downDesc {
// 	char				filename[20];
// 	int					filesize;
// 	char				filetype;
// 	char				compress;
// 	short				year;
// 	short				month;
// 	short				day;
// 	short				hous;
// 	short				minutes;
// 	short				seconds;
// 	char				path[30];
// 	char				date[20];
// 	char				down_status;
// };



extern int  DownKickReq(char *buf, struct downDesc *pdesc, struct downParam *param);
extern int DownKickAck(char *buf, unsigned char cmd, struct downDesc *pdesc, struct downParam *param, int ack);
extern int  DownDataReq(char *buf, struct downDesc *pdesc, struct downParam *param);
extern int DownDataAck(char *buf, unsigned char cmd, struct downDesc *pdesc, struct downParam *param, int ack);
extern int  DownTermReq(char *buf, struct downDesc *pdesc, struct downParam *param);
extern int DownTermAck(char *buf, short totFrame, short curFrame, unsigned char cmd, int ack);
extern int FactoCtrlReq(char *buf, short *band);
extern int FactoLoadAck(char *buf,unsigned cmd);



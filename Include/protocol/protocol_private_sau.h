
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

// #define	RF_CONTROL_ACK                  0x89

// #define   CRC_16_POLYNOMIAL 	0x1021
// #define   CRC_16_SEED			0x0000
// #define   CRC_16_STEP_SEED		(~((unsigned short) CRC_16_SEED))
// #define   CRC_TAB_SIZE			256

//////////////////////////////// AID

#define B3 1
#define B1 2
#define N78 3

#define Aid_RepeaterAlarm 0x0001
#define Aid_Vendor 0x0101         ////1	S
#define Aid_Supplier 0x0102       ////1	S
#define Aid_Model 0x0103          ////2	S
#define Aid_FW_Ver 0x0104         ////2	S
#define Aid_FW_ReleaseDate 0x0105 ////6	S
#define Aid_FPGA_Ver 0x0106       ////2	S
#define Aid_SerialNumber 0x0108   ////20	S,C
#define Aid_HW_ReleaseDate 0x0109 ////6	S,C
#define Aid_HW_Ver 0x010A         ////2	S,C
#define Aid_ModemVendor 0x0201    ////1	S
#define Aid_ModemModel 0x0202     ////1	S
#define Aid_ModemVersion 0x0203   ////30	S
#define Aid_IMEICODE 0x0204       ////15	S
#define Aid_IMSICODE 0x0205       ////15	S
#define Aid_ActiveBand 0x0206     ////1	S
#define Aid_PCI 0x0207            ////2	S
#define Aid_RSRP 0x0208           ////2	S
#define Aid_RSRQ 0x020A           ////2	S

#define Aid_RSSNR 0x020C ////2	S

#define Aid_ICCID 0x020D                 ////20	S
#define Aid_ICCID_Checksum 0x020E        ////2	-
#define Aid_Cell_ID 0x020F               ////4	S
#define Aid_Reset 0x0301                 ////1	C
#define Aid_Reset_Reason 0x0302          ////1	S
#define Aid_CurrentTime 0x0304           ////6	S
#define Aid_Report_Period 0x0306         ////1	S,C
#define Aid_ReportTime 0x0308            ////6	S
#define Aid_Temp 0x030A                  ////1	S
#define Aid_Temp_Offset 0x030B           ////1	S,C
#define Aid_Temp_UpperLimit 0x030C       ////1	S,C,A
#define Aid_TDD_Sync_Alarm_Reason 0x030F ////1	S,A
#define Aid_Alarm_Reporting 0x0310       ////1	S,C
#define Aid_Iso_Shutdown_OnOff 0x0311    ////1	S,C
#define Aid_IP_Type 0x0316               ////	S,C
#define Aid_CurrentAPN 0x0319            ////30	S
#define Aid_BOOT_TIME 0x031C             ////6	S
#define Aid_ICS_ONOFF 0x031D             ////6	S
#define Aid_Installation_Address 0x0401  ////30	S,C
#define Aid_Installation_Date 0x0402     ////6	S,C

#define Aid_Shutdown_OnOff_B1 0x1101        ////1	S,C
#define Aid_DL_AMP_OnOff_B1 0x1102          ////1	S,C,A
#define Aid_UL_AMP_OnOff_B1 0x1103          ////1	S,C,A
#define Aid_AMP_Off_Reason_B1 0x1104        ////1	S
#define Aid_DL_Center_Frequency_B1 0x1105   ////4	S,A
#define Aid_BW_Select_B1 0x1107             ////1	S,C
#define Aid_Band_Activation_OnOff_B1 0x1108 ////1	S,C
#define Aid_DL_Gain_B1 0x1201               ////1	S
#define Aid_DL_Set_Gain_B1 0x1202           ////1	S,C
#define Aid_UL_Gain_B1 0x1203               ////1	S
#define Aid_UL_Set_Gain_B1 0x1204           ////1	S,C
#define Aid_UL_Balance_Attn_B1 0x1206       ////1	S,C
#define Aid_DL_Input_B1 0x1501              ////2	S
#define Aid_DL_InputOffset_B1 0x1502        ////2	S,C
#define Aid_DL_Output_B1 0x1504             ////2	S
#define Aid_DL_OutputOffset_B1 0x1505       ////2	S,C
#define Aid_DL_OutUpperLmt_B1 0x1506        ////2	S,C,A
#define Aid_DL_OutLowerLmt_B1 0x1507        ////2	S,C,A
#define Aid_UL_Input_B1 0x1601              ////2	S
#define Aid_UL_InputOffset_B1 0x1602        ////2	S,C
#define Aid_UL_Output_B1 0x1604             ////2	S
#define Aid_UL_OutputOffset_B1 0x1605       ////2	S,C
#define Aid_UL_OutUpperLmt_B1 0x1606        ////2	S,C,A

#define Aid_AGC_OnOff_B1 0x1802 ////1	S,C
#define Aid_Iso_Value_B1 0x1903 ////2	S
#define Aid_Iso_Atten_B1 0x1904 ////2	S,C
#define Aid_Iso_Alarm_B1 0x1907 ////1	A

#define Aid_Shutdown_OnOff_B3 0x2101        ////1	S,C
#define Aid_DL_AMP_OnOff_B3 0x2102          ////1	S,C,A
#define Aid_UL_AMP_OnOff_B3 0x2103          ////1	S,C
#define Aid_AMP_Off_Reason_B3 0x2104        ////1	S,A
#define Aid_DL_Center_Frequency_B3 0x2105   ////4	S,A
#define Aid_BW_Select_B3 0x2107             ////1	S,C
#define Aid_Band_Activation_OnOff_B3 0x2108 ////1	S,C
#define Aid_DL_Gain_B3 0x2201               ////1	S
#define Aid_DL_Set_Gain_B3 0x2202           ////1	S,C
#define Aid_UL_Gain_B3 0x2203               ////1	S
#define Aid_UL_Set_Gain_B3 0x2204           ////1	S, C
#define Aid_UL_Balance_Attn_B3 0x2206       ////1	S,C
#define Aid_DL_Input_B3 0x2501              ////2	S
#define Aid_DL_InputOffset_B3 0x2502        ////2	S,C
#define Aid_DL_Output_B3 0x2504             ////2	S
#define Aid_DL_OutputOffset_B3 0x2505       ////2	S,C
#define Aid_DL_OutUpperLmt_B3 0x2506        ////2	S,C,A
#define Aid_DL_OutLowerLmt_B3 0x2507        ////2	S,C,A
#define Aid_UL_Input_B3 0x2601              ////2	S
#define Aid_UL_InputOffset_B3 0x2602        ////2	S,C
#define Aid_UL_Output_B3 0x2604             ////2	S
#define Aid_UL_OutputOffset_B3 0x2605       ////2	S,C
#define Aid_UL_OutUpperLmt_B3 0x2606        ////2	S,C,A

#define Aid_UL_Balance_OnOff_B3 0x270C ////1	S,C
#define Aid_AGC_OnOff_B3 0x2802        ////1	S,C
#define Aid_Iso_Value_B3 0x2903        ////2	S
#define Aid_Iso_Atten_B3 0x2904        ////2	S
#define Aid_Iso_Alarm_B3 0x2907        ////1	A
#define Aid_Iso_OnOff 0x290B           ////1	S,C

#define Aid_Shutdown_OnOff_N78 0x4101        ////1	S,C
#define Aid_DL_AMP_OnOff_N78 0x4102          ////1	S,C,A
#define Aid_UL_AMP_OnOff_N78 0x4103          ////1	S,C,A
#define Aid_AMP_Off_Reason_N78 0x4104        ////1	S,A
#define Aid_DL_Center_Frequency_N78 0x4105   ////4	S,C,A
#define Aid_BW_Select_N78 0x4107             ////1	S,C
#define Aid_Band_Activation_OnOff_N78 0x4108 ////1	S,C
#define Aid_DL_Gain_N78 0x4201               ////1	S
#define Aid_DL_Set_Gain_N78 0x4202           ////1	S,C
#define Aid_UL_Gain_N78 0x4203               ////1	S
#define Aid_UL_Set_Gain_N78 0x4204           ////1	S, C
#define Aid_UL_Balance_Attn_N78 0x4206       ////1	S,C
#define Aid_DL_Input_N78 0x4501              ////2	S
#define Aid_DL_InputOffset_N78 0x4502        ////2	S,C
#define Aid_DL_Output_N78 0x4504             ////2	S
#define Aid_DL_OutputOffset_N78 0x4505       ////2	S,C
#define Aid_DL_OutUpperLmt_N78 0x4506        ////2	S,C,A
#define Aid_DL_OutLowerLmt_N78 0x4507        ////2	S,C,A
#define Aid_UL_Input_N78 0x4601              ////2	S
#define Aid_UL_InputOffset_N78 0x4602        ////2	S,C
#define Aid_UL_Output_N78 0x4604             ////2	S
#define Aid_UL_OutputOffset_N78 0x4605       ////2	S,C
#define Aid_UL_OutUpperLmt_N78 0x4606        ////2	S,C,A
#define Aid_AGC_OnOff_N78 0x4802             ////1	S,C
#define Aid_AGC_Level_N78 0x4803             ////2	S,C
#define Aid_Iso_Value_N78 0x4903             ////2	S
#define Aid_Iso_Atten_N78 0x4904             ////2	S,C
#define Aid_Iso_Alarm_N78 0x4907             ////1	A

#define Aid_TDD_Mode 0x4A01            ////1	S,C
#define Aid_TDD_DetectMode 0x4A02      ////1	S,C
#define Aid_TDD_SyncPath 0x4A03        ////1	S,C
#define Aid_NR_ARFCN 0x4A04            ////4	S,C
#define Aid_DL_OnGuardTime 0x4A05      ////1	S,C
#define Aid_DL_OFFGuardTime 0x4A06     ////1	S,C
#define Aid_DLtoULGuardTime 0x4A07     ////1	S,C
#define Aid_ULtoDLGuardTime 0x4A08     ////1	S,C
#define Aid_HoldoverTime 0x4A09        ////1	S,C
#define Aid_RefSubcarrSpacing 0x4A0A   ////1	S,C
#define Aid_Trans_Period 0x4A0B        ////1	S,C
#define Aid_nrofDLSlots 0x4A0C         ////1	S,C
#define Aid_nrofDLSym 0x4A0D           ////1	S,C
#define Aid_rofULSlots 0x4A0E          ////1	S,C
#define Aid_nrofULSym 0x4A0F           ////1	S,C
#define Aid_GP_SymLeng 0x4A10          ////1	S,C
#define Aid_GP_SymLoc 0x4A11           ////1	S,C
#define Aid_Pat2_OnOff 0x4A12          ////1	S,C
#define Aid_TransPeriodPat2 0x4A13     ////1	S,C
#define Aid_nrofDLSlotsPat2 0x4A14     ////1	S,C
#define Aid_nrofDLSymPat2 0x4A15       ////1	S,C
#define Aid_nrofULSlotsPat2 0x4A16     ////1	S,C
#define Aid_nrofULSymPat2 0x4A17       ////1	S,C
#define Aid_GP_SymLenPat2 0x4A18       ////1	S,C
#define Aid_GP_SymLocPat2 0x4A19       ////1	S,C
#define Aid_DLUL_ConfChangeTime 0x4A1A ////5	S,C

#define Aid_Temp_OnOff 0xF000       ////1	S,C
#define Aid_Ant_Select 0xF001       ////1	S,C
#define Aid_LED_Test 0xF002         ////1	S,C
#define Aid_ASD_Test 0xF003         ////1	S,C
#define Aid_Band_Type 0xF004        ////1	S,C
#define Aid_Ship_Default 0xF005     ////1	S,C
#define Aid_Ant_Mode 0xF006         ////1	S,C
#define Aid_AGC_Type 0xF007         ////1	S,C
#define Aid_DL_ssb_Input_N78 0xF008 ////2	S

#define Aid_Sys_ETC1 0xF00A     ////2	S
#define Aid_Sever_IpAddr 0xF00B ////2	S
#define Aid_Port 0xF00C         ////2	S
#define Aid_Local_IpAddr 0xF00D ////2	S

#if 1
#define Aid_DL_Input_B1_sb1 0xE000             ////2	S
#define Aid_DL_Output_B1_sb1 0xE001            ////2	S
#define Aid_DL_Input_B1_tot 0xE002             ////2	S
#define Aid_DL_Output_B1_tot 0xE003            ////2	S
#define Aid_UL_Input_B1_sb1 0xE004             ////2	S
#define Aid_UL_Output_B1_sb1 0xE005            ////2	S
#define Aid_UL_Input_B1_tot 0xE006             ////2	S
#define Aid_UL_Output_B1_tot 0xE007            ////2	S
#define Aid_DL_Gain_B1_sb1 0xE008              ////1	S
#define Aid_UL_Gain_B1_sb1 0xE009              ////1	S
#define Aid_Iso_Value_B1_sb1 0xE00A            ////1	S,C
#define Aid_DL_Center_Frequency_B1_sb1 0xE00B  ////4	S,A
#define Aid_BW_Select_B1_sb1 0xE00C            ////1	S,C
#define Aid_Band_Act_OnOff_B1_sb1 0xE00D       ////1	S,C
#define Aid_DL_Input_B3_sb1 0xE00E             ////2	S
#define Aid_DL_Output_B3_sb1 0xE010            ////2	S
#define Aid_DL_Input_B3_tot 0xE011             ////2	S
#define Aid_DL_Output_B3_tot 0xE012            ////2	S
#define Aid_UL_Input_B3_sb1 0xE013             ////2	S
#define Aid_UL_Input_B3_tot 0xE014             ////2	S
#define Aid_UL_Output_B3_sb1 0xE015            ////2	S
#define Aid_UL_Output_B3_tot 0xE016            ////2	S
#define Aid_DL_Gain_B3_sb1 0xE017              ////1	S
#define Aid_UL_Gain_B3_sb1 0xE018              ////1	S
#define Aid_Iso_Value_B3_sb1 0xE019            ////1	S,C
#define Aid_DL_Center_Frequency_B3_sb1 0xE01A  ////4	S,A
#define Aid_BW_Select_B3_sb1 0xE01B            ////1	S,C
#define Aid_Band_Act_OnOff_B3_sb1 0xE01C       ////1	S,C
#define Aid_DL_Input_N78_sb1 0xE01D            ////2	S
#define Aid_DL_Output_N78_sb1 0xE01E           ////2	S
#define Aid_DL_Input_N78_tot 0xE01F            ////2	S
#define Aid_DL_Output_N78_tot 0xE020           ////2	S
#define Aid_UL_Input_N78_sb1 0xE021            ////2	S
#define Aid_UL_Input_N78_tot 0xE022            ////2	S
#define Aid_UL_Output_N78_sb1 0xE023           ////2	S
#define Aid_UL_Output_N78_tot 0xE024           ////2	S
#define Aid_DL_Gain_N78_sb1 0xE025             ////1	S
#define Aid_UL_Gain_N78_sb1 0xE026             ////1	S
#define Aid_Iso_Value_N78_sb1 0xE027           ////1	S,C
#define Aid_DL_Center_Frequency_N78_sb1 0xE028 ////4	S,A
#define Aid_BW_Select_N78_sb1 0xE029           ////1	S,C
#define Aid_Band_Act_OnOff_N78_sb1 0xE02a      ////1	S,C
#define Aid_Filter_Type 0xE02b                 ////1	S,C
#define Aid_Filter_Type_B1 0xE02c              ////1	S,C
#define Aid_Filter_Type_B3 0xE02d              ////1	S,C
#define Aid_Filter_Type_N78 0xE02e             ////1	S,C
#define Aid_SSB_Center_Frequency 0xE02f        ////4	S
#define Aid_SSB_PCI 0xE030                     ////4	S

#define Aid_System_B3 0xE031  ////4	S,C
#define Aid_System_B1 0xE032  ////4	S,C
#define Aid_System_N78 0xE033 ////4	S,C

#define Aid_NR_ARFCN_1 0xE034       ////4	S,C
#define Aid_NR_ARFCN_2 0xE035       ////4	S,C
#define Aid_NR_ARFCN_3 0xE036       ////4	S,C
#define Aid_NR_ARFCN_4 0xE037       ////4	S,C
#define Aid_BW_Select_B3_sb0 0xE038 ////1	S,C

#define Aid_is_booted 0xE039    ////1	S,C
#define Aid_tdd_progress 0xE03a ////1	S,C

#define FW_DOWNLOAD_IP_Port 0xE03b
#define FW_DOWNLOAD_IP_ADDR 0xE03c
#define FW_DOWNLOAD_USER_ID 0xE03d
#define FW_DOWNLOAD_PASSWORD 0xE03e
#define FW_DOWNLOAD_FILE_PATH 0xE03f
#define FW_NAME 0xE040
#define FW_DOWNLOAD_TIME 0xE041

// firmwareName

#endif

// Amp Reason
#define CASE_User 0x00          // ́‚¬́�©́��́—� ́�˜í•¨.
#define CASE_DeviceAutoSD 0x01  // Device Auto Shutdown
#define CASE_RvsFail 0x02       // ́—­ë°©í–¥ ́�¥́• 
#define CASE_TempHigh 0x03      // ́˜¨ë�„ ́ƒ�í•œ
#define CASE_OverPwr 0x04       // Over Power
#define CASE_PSU_SWOFF 0x05     // ́ „́›� Switch OFF
#define CASE_AmpLinkFail 0x06   // AMP Link Fail
#define CASE_VSWRFail 0x07      // VSWR Fail
#define CASE_LoopFail 0x08      // Loop Fail
#define CASE_DCFail 0x09        // DC Fail
#define CASE_SubPSU_SWOFF 0x0A  // SUB ́ „́›� Switch OFF
#define CASE_SwitchingFail 0x0B // Switching ́�´́ƒ�
#define CASE_PLL_UNLOCK 0x0C    // PLL UNLOCK ́�´́ƒ�
#define CASE_PwrFail 0x0D       // ́ „́›�́�´́ƒ�
#define CASE_DgBdErr 0x0E       // Digital Board ́�´́ƒ�
#define CASE_Unknown 0x0F       // Unknow
#define CASE_PDFail 0x10        // PD Fail
#define CASE_OverInPwr 0x14     // Over Power
#define CASE_SyncFail 0x17      // Sync  Fail
#define CASE_ISOFail 0x18       // ISO  Fail

#define CASE_ETC 0x19 // ISO  Fail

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
  short totFrame;
  short curFrame;
  short max_size;
  // unsigned long       filesize;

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

#define _local_B1 231820000
#define _local_B3 135400000
#define _local_N78 368640000

extern unsigned short Generate_CRC(char *buf_ptr, int len);

/* Protocol Requirement (Req) and Acknowledge (Ack) Functions */
extern void TreeReq(char *buf, int *source_id, int *dest_id);
extern int TreeAck(char *buf, int source_id, int dest_id, unsigned cmd);

extern void PsaStatReq(char *buf, int *source_id, int *dest_id, short *band,
                       short *Chan);
extern int PsaStatAck(char *buf, int source_id, int dest_id, short band,
                      short chan, char cmd);

extern void MainStatReq(char *buf, int *source_id, int *dest_id, short *band);
extern int MainStatAck(char *buf, int source_id, int dest_id, short band,
                       unsigned cmd);

extern void SysStatReq(char *buf, int *source_id, int *dest_id, short *band);
extern int SysStatAck(char *buf, int source_id, int dest_id, short band,
                      unsigned cmd);

extern int TblStatReq(char *buf, int *source_id, int *dest_id, short *band, uchar *tblType, struct tbl_desc **pdesc);
extern int TblStatAck(char *buf, int source_id, int dest_id, short band, uchar tblType, struct tbl_desc *pdesc, unsigned cmd);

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

extern void DeviceIDLookupReq(char *buf, int *source_id, int *dest_id);
extern int DeviceIDLookupAck(char *buf, int source_id, int dest_id,
                             unsigned cmd);

// extern void ModemStatAck(char *buf, short band, unsigned cmd);
// extern void ModemCtrlReq(char *buf, short *band);

extern int getPacketFromUART(int uart_idx, char *tmppkt);
extern void Protocol_Handle_Local_Command(int uart_idx, char *pkt_ptr);

// extern struct fpga_desc	fpga_list[4];

extern unsigned char AnalyzeAidData(char *buf, unsigned char Type);

extern int NR1821_SystemStatAck(char *buf, short band);
int NR1821_SystemStatAck_Type(char *buf, short band);

extern void NR1821_SystemStatusReq(char *buf, short *band);
extern void NR1821_SystemCtrlReq(char *buf, short *band);
extern void NR1821_SystemCtrlReq_Type(char *buf, short *band);

extern struct repeater_struct *getRptDev(void);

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

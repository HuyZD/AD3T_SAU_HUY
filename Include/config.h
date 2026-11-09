/*===============================================================
 * File: config.h
 * Author: Hau Pham
 * Date: 2025-01-07
 * Description: Configuration
 *===============================================================
 */
/* config.h
 * Configuration file.
 */
#ifndef __CONFIG_H__
#define __CONFIG_H__

#define __DEBUG 0 /* */

/////////////////////////////////////////////////////////////////////////////////////////
//	��� Ÿ�� ����
// 	�����|ICS or Names|Capacity */
/////////////////////////////////////////////////////////////////////////////////////////
#define REPEATER_TYPE ICS_TYPE_RD708_SB
#define PROMPT "AD3T>"
#define RPT_MAKER "TJ Japan"
#define RPT_TYPE "RBLN"
#define RPT_OPERATOR "KDDI"
#define RPT_CAPACITY_800M "800M 20W"
#define RPT_CAPACITY_1700M "1.7G 10dBm"
#define RPT_CAPACITY_2100M "2.1G 30W"
#define RPT_SN "012345678"

// WEB UI MODEM
// #define REPEATER_MODEL					"IP3"
// #define REPEATER_OPERATOR				"SOFTBANK"
#define REPEATER_CAPACITY				"10dBm"
// #define PROMPT   						"IP3>"
// #define RPT_MAKER 						"TJ INNOVATION"
// #define MODEM_TYPE "WM-N500JS"
// #define MODEM_MAKER "Woorinet"
// #define MODEM_VERSION "v2300"
// #define MODEM_MSN_NUM "01093203405"
// #define MODEM_IMEI "12849823944"
// #define GW_APN_NUM ""
// #define FW_DOWNLOAD_RESET ""
// #define BOOT_TIME ""
// #define TX_POWER "-60"
// #define RSSI "-78"
// #define SINR "-10"
// #define PLMN "40100"
// #define RAT "LTE"
// #define CHANNEL_INFO "1284"
// #define BLOCK_ERROR_RATE "123"
// #define PCI "234"
// #define PSC "145"
// #define RSRP "-60"
// #define RSCP "-70"
// #define RSRQ "-10"
// #define EC_IO "-10"
// #define ICCID "123456"
#define CURRENT_TIME ""

/////////////////////////////////////////////////////////////////////////////////////////
//	�ϵ���� ��� ����
//	1. GPIO ����
//	2. �µ����� ����
/////////////////////////////////////////////////////////////////////////////////////////
#define HW_TEMP_LM74 0


/////////////////////////////////////////////////////////////////////////////////////////
//	��� ���� ����
/////////////////////////////////////////////////////////////////////////////////////////
#define INCLUDE_ICS	 	1 	/* ICS Function 						*/
#define INCLUDE_LMT 	0 	/* Local GUI 							*/
#define INCLUDE_NMS 	0 	/* Modem 								*/
#define INCLUDE_SNMP 	0
#define INCLUDE_HTTP 	0  /* Web GUI 				a				*/
#define INCLUDE_ENET 	0  /* Local TCP GUI 						*/
#define INCLUDE_APP 	0   /* USB Device I/F For Smart App(Android)*/
#define INCLUDE_FAT32 	0 /* USB Device I/F for USB Stick Memory 	*/
#define INCLUDE_REPEATER 	1
#define BEAGLE_BONE_USE 	1
#define INCLUDE_REPEATER_LOG 0
#define INCLUDE_REPEATER_SDN 0
#define INCLUDE_REPEATER_ALC 1
#define INCLUDE_REPEATER_ILC 1
#define INCLUDE_HW_ADC 	1
#define INCLUDE_HW_TEMP 0
#define INCLUDE_HW_ATT 	1
#define INCLUDE_HW_PLL 	1
#define INCLUDE_HW_HPA 	1
#define INCLUDE_HW_LED 	0
#define INCLUDE_HW_ANT 	0

#define INCLUDE_REPEATER_ATT 1


typedef enum
{
	BAND_700M = 0,
	BAND_800M = 1,
	BAND_1900M = 2,
	BAND_2100M = 3,
	MAX_BAND = 4,
} BAND_TYPE;


#define BAND0					0    // 700Mhz
#define BAND1					1    // 800Mhz
#define BAND2					2    // 1900Mhz
#define BAND3					3    // 2100Mhz



#define DL						0
#define UL						1

#define MAX_SB					4
#define SB0						0
#define SB1						1
#define SB2						2

#define DEBUG                       0   



#define _Off				0
#define _On 				1
#define _USE				0x01
#define _NOTUSE				0x00
#define _Enable 			0
#define _Disable 			1


#define _Install			1
#define _Uninstall			0


#define _Manual 			0
#define _Auto 				1

#define _ACK				0
#define _NACK 				1


#define MAX_Gain_B18 		6000
#define MAX_Gain_B3			7000
#define MAX_Gain_B1 		7000

#define LED_Normal 			0
#define LED_Alarm			1
#define LED_Off				2
#define LED_All				3

#define N0_Signal 			-4000
#define UL_N0_Signal 		-10000


#define _FPGA_Type 			0

typedef enum
{
    MNO_UNDEFINED = -1,
    MNO0 = 0,       // VZW Verizon
    MNO1 = 1,       // TMO T-Mobile
    MNO2 = 2,       // ATT AT&T
    PVT  = 3,       // PVT Private
    MAX_MNO = 4
} MNO_TYPE;


#endif

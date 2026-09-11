/* config.h 
 * Configuration file. 
 */
#ifndef __CONFIG_H__
#define __CONFIG_H__

//#include "repeater_id.h"
//extern void pthread_free(void);

#define GOLDEN_IMAGE		0

#define CHT_ICS_DUO			1
#define SKT_RF_DUO			0

#define MAX_BAND				4	///// Reserver, 1.8, 2.1, 3.5
#define BAND0					0
#define BAND1					1
#define BAND2					2
#define BAND3					3

#define MAX_SB					2
#define SB0						0
#define SB1						1
#define SB2						2

#define DL						0
#define UL						1

#define FLASHBANKS 				1

extern char *band_name[MAX_BAND];
extern int	CurrentBand;
#define DEBUG_PRINT			1

/* Specify CPU/PLATFORM type and name so that common code can be used
 *  for a similar cpu, on different platforms.
 *  The 'TYPE' definition is used for ifdefs in the code and the 'NAME'
 *  is used for printfs in the code. 
 */
#if SKT_RF_DUO

#define DSP6713					1
#define CPU_NAME        		"MicroBlaze @XCAU15(Artix UltraScale+) "
#define PLATFORM_NAME   		"RF_Duo 5G Repeater"
#define VERSION_NAME			"RF-Duo_V0.1"
#define CPU_LE  				1

#endif

#if CHT_ICS_DUO

#define DSP6713					1
#define CPU_NAME        		"MicroBlaze @XC7A (Artix 7) "
#define PLATFORM_NAME   		"AD4T DAU"
#define VERSION_NAME			"AD4T_DAU_V0.1"
#define CPU_LE  				1

#endif




#define __DEBUG							0		/* */  

#define AD4T_SAU_ANKER					1
#define AD4T_SAU_ADDON					0
#define AD4T_MU_ANKER					0
#define AD4T_MU_ADDON					0



#define PLATFORM_RF_DUO_V0_1			1		/*	0x01 -> */
#define PLATFORM_ICS_DUO_V0_1			0		/*	0x01 -> */
#define PLATFORM_SPEED_DUO_V0_1			0		/*	0x01 -> */

/////////////////////////////////////////////////////////////////////////////////////////
//	장비 타입 정의
// 	사업자|ICS or Names|Capacity */
/////////////////////////////////////////////////////////////////////////////////////////


/////////////////////////////////////////////////////////////////////////////////////////
//	하드웨어 사양 정의
//	1. GPIO 설정
//	2. 온도센서 정의
/////////////////////////////////////////////////////////////////////////////////////////
#define HW_TEMP_LM74   						0


/////////////////////////////////////////////////////////////////////////////////////////
//	기능 포함 정의
/////////////////////////////////////////////////////////////////////////////////////////
#define INCLUDE_ICS         				1			/* ICS Function 						*/
#define INCLUDE_LMT    						0			/* Local GUI 							*/
#define INCLUDE_NMS    						0			/* Modem 								*/
#define INCLUDE_SNMP    					0
#define INCLUDE_HTTP    					0			/* Web GUI 								*/
#define INCLUDE_ENET    					0			/* Local TCP GUI 						*/
#define INCLUDE_APP    						0			/* USB Device I/F For Smart App(Android)*/
#define INCLUDE_FAT32    					0			/* USB Device I/F for USB Stick Memory 	*/
#define INCLUDE_REPEATER    				1
#define BEAGLE_BONE_USE    				    1
#define INCLUDE_REPEATER_LOG   				0
#define INCLUDE_REPEATER_SDN   				0
#define INCLUDE_REPEATER_ALC   				1
#define INCLUDE_REPEATER_ILC   				1
#define INCLUDE_HW_ADC    					0
#define INCLUDE_HW_TEMP    					0
#define INCLUDE_HW_ATT						1
#define INCLUDE_HW_PLL						1
#define INCLUDE_HW_HPA						1
#define INCLUDE_HW_LED    					0
#define INCLUDE_HW_ANT						0	
#define INCLUDE_FLASH						1

#define INCLUDE_DAS_MU						1
#define	INCLUDE_MU_TASK						1
#define INCLUDE_POSIX_MSG_QUE               1
#define INCLUDE_MU_REPEATER                 1
#define	INCLUDE_IR_TASK						1
//#define INCLUDE_SANITY_TEST					1
#define INCLUDE_FPGA_TEST					0
#define INCLUDE_LMK_TEST					0
#define INCLUDE_ADC_TEST					0
#define INCLUDE_DAC_TEST					0

#define CONFIG_DAS_SDCARD_FILE				0
#define CONFIG_DAS_EMMC_FILE				1
#define SINGLE_FLASH_DEVICE 1
#define FLASH_BANK0_WIDTH 2
#define FLASH_BANK0_BASE_ADDR 0x68000000
#define FLASH_PROTECT_RANGE "0-191"
#define FLASH_LARGEST_SECTOR 0x20000
#define FLASH_LOOP_TIMEOUT 10000000

#define INCLUDE_IR_CLIENT   1
#define INCLUDE_IR_SERVER   1



/* PSR, PS-DAS, Commercial DAS에서 사용하는 디바이스
 * CLK : LMK04806 (TI)
 * ADC : ADS54J69 (TI)
 * DAC : DAC38J84 (TI)
 */
#define CONFIG_DAS_HW_INIT_LMK04828			0

#define CONFIG_DAS_HW_INIT_ADC32J45			0
#define CONFIG_DAS_HW_INIT_ADS54J69			0	//1

#define CONFIG_DAS_HW_INIT_DAC37J84			0
#define CONFIG_DAS_HW_INIT_DAC38J84			0	//1

#define CONFIG_DAS_HW_INIT_GPIO				1	//1
#define CONFIG_DAS_HW_INIT_FPGA				1
#define CONFIG_DAS_MEMORY_TEST_DRIVING		1	//1

#define CONFIG_DAS_POLLDEV					1
#define CONFIG_TEMP_MSGBOX					1

#define MU_NCC_TRANSFER_TEST                0
#define INCLUDE_JSON_WEB                    1

#define INCLUDE_CPRI						1	//1
#define INCLUDE_OPTIC						1	//1

#define INCLUDE_LINUX_TMP         				0			/* 리눅스 포팅 시 에러를 잡기 위함 						*/

#define FLASH_BANK0_WIDTH						 2

#define INCLUDE_SANITY_TEST						1			/* Sanity Test					*/
#define APP_KERNEL_DRIVING						0 			/* Application Kernel Code Driving 		*/
#define TEMP_SENSOR_DRIVING						0			/* Temperature Sensor Driving 	*/
#define MEMORY_TEST_DRIVING						1			/* Physical memory test Driving 	*/
#define PSR_HW_INIT_LMK04806					0			/* PSR HW Init.(PLL, ADC, DAC)      */
#define PSR_HW_INIT_AD9652						0			/* PSR HW Init.(PLL, ADC, DAC)      */
#define PSR_HW_INIT_DAC3484						1			/* PSR HW Init.(PLL, ADC, DAC)      */
#define PSR_HW_INIT_ICS							0			/* PSR HW Init.(PLL, ADC, DAC)      */
#define PSR_HW_INIT_RTC							0
#define	CONFIG_PSR_LTE							0
#define PSR_HW_INIT_GPIO						0
#define PSR_HW_MODEM_UART						0
#define PSR_HW_INIT_MODEM						0
#define PSR_EEPROM_TEST							0

//#define INCLUDE_LMT    						1			/* Local GUI 							*/
//#define INCLUDE_REPEATER    					1
//#define INCLUDE_REPEATER_ILC					1
//#define INCLUDE_REPEATER_ALC   				0
//#define INCLUDE_REPEATER_ALARM				1
//#define INCLUDE_REPEATER_ATT					0

#define INCLUDE_REPEATER_API   					0

#define INCLUDE_SNMP    						0
#define INCLUDE_HTTP    						0			/* Web GUI 								*/
#define INCLUDE_ENET    						0			/* Local TCP GUI 						*/
#define INCLUDE_APP    							0			/* USB Device I/F For Smart App(Android)*/
#define INCLUDE_FAT32    						0			/* USB Device I/F for USB Stick Memory 	*/
#define INCLUDE_BLUETOOTH    					0			/* Bluetooth Communication				*/
#define PLATFORM_TRIO_D							0			/* Trio_dyne Platform					*/
#define PLATFORM_MOT_D							0			/* Mot_Dual Platform					*/
#define INCLUDE_HW								0			/* HardWare Interface					*/
//#define INCLUDE_HW_TEMP						0



#define Off					1
#define On 					0


#define _RESET				0
#define _SET 				1


#define _Off				0
#define _On 				1

#define _Alarm				1

#define _Normal				0
#define _Sleep				1

#define _USE				0x01
#define _NOTUSE				0x00

#define _link_fail			0
#define _Connected			1
///0 : link_fail, 1 : Connected

#define _Enable 			0
#define _Disable 			1

#define _Install			1
#define _Uninstall			0

#define _Manual 			0
#define _Auto 				1

#define _Normal 			0
#define _Bypass 			1

#define _NR_PLL 			0
#define _ALC_Mode 			0
#define _NR_ALC 			1

#define _Att_tbl 			1



#define _ACK				0
#define _NACK 				1

#define _Orb_Offset			1100



//#define FALSE 0
//#define TRUE 1


#define _OnOff_Reversal		1

#define _sb_max				1

#define _Modem_init				0

#define _SingTel_Type			0




#define _5MHz				0
#define _10MHz				1
#define _15MHz				2
#define _20MHz				3



#endif


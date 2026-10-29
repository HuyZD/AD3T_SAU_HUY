/*
 * task_config.h
 *
 *  Created on: 2023. 6. 8.
 *      Author: LJH
 */

#ifndef SRC_TASK_CONFIG_H_
#define SRC_TASK_CONFIG_H_

#define  APP_TASK_START_PRIO					6u

//#define  OS_TASK_TMR_PRIO						(OS_LOWEST_PRIO - 2)
//
//#define  APP_HIGH_PRIORITY						OS_REPEATER_END_PRIO + 1
//
//#define  ETHERNET_DRV_PRIO						APP_HIGH_PRIORITY + 4
//#define  ETHERNET_TSK_PRIO						APP_HIGH_PRIORITY + 5
//#define  LWIP_TSK_PRIO							APP_HIGH_PRIORITY + 6


//configMAX_PRIORITIES 8

#define OS_TASK_CONSOLE_PRIO			6

//#define OS_TASK_GUI_PRIO				7

//#define	OS_TASK_RFU_SERVER_PRIO			1
//#define	OS_TASK_RFU_CLIENT_PRIO			4
//#define OS_TASK_REPEATER_PRIO			5
//#define  OS_TASK_DOWNLOAD_PRIO			7
#define  APP_TASK_CLK_INIT_PRIO			7

//#define OS_TASK_TRDCC_PRIO			6
//#define	OS_TASK_IR_PRIO					5
//#define	OS_TASK_TR_PRIO					6

//#define  OS_TASK_DEV_PRIO					5
//#define  OS_TASK_DOWNLOAD_PRIO				7
//#define  OS_TASK_STATUS_REQ_PRIO			8

//#define OS_REPEATER_END_PRIO				OS_TASK_STATUS_REQ_PRIO


//////8을 넘기면 안됨 





#define	APP_TASK_CLK_INIT_STK_SIZE			1024
#define	APP_TASK_START_STK_SIZE				4096
//#define	OS_TASK_RFU_SERVER_STK_SIZE			512
//#define	OS_TASK_REPEATER_STK_SIZE			256
#define	OS_TASK_CONSOLE_STK_SIZE          	4096      // max size 8192, need to increase when expand more Task

//#define  TASK_STK_SIZE						2048
//#define	OS_TASK_DOWNLOAD_STK_SIZE			2048
//
//#define OS_TASK_DEV_STK_SIZE				128
//#define  TR_TASK_START_STK_SIZE				1024
//#define  IR_TASK_START_STK_SIZE				1024
//#define  DEV_TASK_START_STK_SIZE			1024


#endif /* SRC_TASK_CONFIG_H_ */

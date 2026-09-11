#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <math.h>
#include <termios.h>
#include <fcntl.h>         // O_WRONLY
#include <unistd.h>        // write(), close()#include <pthread.h>
#include <sys/stat.h>
#include "Quectel.h"

#define MODEM_POWERKEY_PIN		57	/* 	*/
#define MODEM_RESET_PIN			56	/*   */

int ttyO4=0;


static MODEM_CTRL(int Pin_num, int onoff)
{
	if(onoff == 1)
		api_setGpio(Pin_num, 1);
	else
		api_setGpio(Pin_num, 0);	
}


int open_ttyO4(char *dev_name)
{
	int	ret;

	struct termios newtio;
	                                             
//	ret = open(dev_name, O_RDWR | O_NOCTTY | O_SYNC | 0x8000); //| O_NONBLOCK  
	ret = open(dev_name, O_RDWR | O_NOCTTY);

	if(ret<0) {
	     printf("Error: ttyO4 err: %d\n", ret);
	}
	else {
		printf("ttyO4 fd: %d\n", ret);    
		memset(&newtio, 0, sizeof(newtio) );

		newtio.c_cflag = B115200 | CS8 | CLOCAL | CREAD;
		
		// IGNPAR: Ignore parity errors.
		// ICRNL : Convert CR to NL on input. (\r → \n )
		//newtio.c_iflag = IGNPAR | ICRNL;
		/*	Points to note
			When processing AT commands
			Do not set ICRNL. This is because CR is automatically converted to LF.
			In AT commands, CR/LF occur consecutively to indicate the end of the command.		
		*/
		newtio.c_iflag = IGNPAR;
		newtio.c_oflag = 0;
		newtio.c_lflag = 0;	
		newtio.c_cc[VMIN] = 0;
		newtio.c_cc[VTIME] = 50;//Timeout 5s(50*0.1s)

		
		tcflush(ret, TCIFLUSH);
		tcsetattr(ret, TCSANOW, &newtio);   //
	}     

	return ret; 
}

//void  CalLocalTimePro(RTC_DateTypeDef* RTC_Date, RTC_TimeTypeDef* RTC_Time, u8 dAddTimeHour)
//{
//	u16 dYear;
//	RTC_Time->RTC_Hours += dAddTimeHour;
//	if(RTC_Time->RTC_Hours >= 24) {
//		RTC_Time->RTC_Hours -= 24;
//		RTC_Date->RTC_Date += 1;
//		if(RTC_Date->RTC_Date > 30){
//			if((RTC_Date->RTC_Month == 1)||(RTC_Date->RTC_Month == 3)||(RTC_Date->RTC_Month == 5)||(RTC_Date->RTC_Month == 7)||(RTC_Date->RTC_Month == 8)||(RTC_Date->RTC_Month == 10)||(RTC_Date->RTC_Month == 12)) {
//				if(RTC_Date->RTC_Date > 31) { 
//					RTC_Date->RTC_Date -= 31;    
//					RTC_Date->RTC_Month += 1;
//					if(RTC_Date->RTC_Month > 12) { 
//						RTC_Date->RTC_Month -= 12;  
//						RTC_Date->RTC_Year += 1;
//					}  
//				}
//			} else if((RTC_Date->RTC_Month == 4)||(RTC_Date->RTC_Month == 6)||(RTC_Date->RTC_Month == 9)||(RTC_Date->RTC_Month == 11)) {
//				if(RTC_Date->RTC_Date > 30) { 
//					RTC_Date->RTC_Date -= 30;
//					RTC_Date->RTC_Month += 1;
//					if(RTC_Date->RTC_Month > 12) { 
//						RTC_Date->RTC_Month -= 12;
//						RTC_Date->RTC_Year += 1;
//					}  
//				}
//			}
//		} else if((RTC_Date->RTC_Date > 28)&&(RTC_Date->RTC_Month == 2)) {
//			dYear=RTC_Date->RTC_Year + 2000;
//			if(((dYear%4 == 0)&&(dYear%100 != 0))||((dYear%100 == 0)&&(dYear%400 == 0))) {  // 윤년 
//				if(RTC_Date->RTC_Date > 29) {
//					RTC_Date->RTC_Date -= 29;  
//					RTC_Date->RTC_Month += 1;                                                          
//				}
//			} else {                                // 평년                             
//				if(RTC_Date->RTC_Date > 28) {
//					RTC_Date->RTC_Date -= 28;  
//					RTC_Date->RTC_Month += 1;                                                          
//				}
//			}
//		}
//	}
//
//	mon_printf(" Local %02d/%02d/%02d,%02d:%02d:%02d\n",RTC_Date->RTC_Year,RTC_Date->RTC_Month,RTC_Date->RTC_Date,RTC_Time->RTC_Hours,RTC_Time->RTC_Minutes,RTC_Time->RTC_Seconds);
//	//RTC_SetDate(RTC_Format_BIN, RTC_Date);
//	//RTC_SetTime(RTC_Format_BIN, RTC_Time);
//	if(RTC_Configuration(RTC_Date->RTC_Year,RTC_Date->RTC_Month,RTC_Date->RTC_Date,RTC_Time->RTC_Hours,RTC_Time->RTC_Minutes,RTC_Time->RTC_Seconds) != 0) {
//		mon_printf("RTC Clock Setting  1 fail...\n");
//		if(RTC_Configuration(RTC_Date->RTC_Year,RTC_Date->RTC_Month,RTC_Date->RTC_Date,RTC_Time->RTC_Hours,RTC_Time->RTC_Minutes,RTC_Time->RTC_Seconds) != 0) {
//			mon_printf("RTC Clock Setting 2 fail...\n");
//			if(RTC_Configuration(RTC_Date->RTC_Year,RTC_Date->RTC_Month,RTC_Date->RTC_Date,RTC_Time->RTC_Hours,RTC_Time->RTC_Minutes,RTC_Time->RTC_Seconds) != 0) {
//				mon_printf("RTC Clock Setting 3 fail...\n");
//			}
//		}
//	}
//}




void turnOff_modem(void) //
{
	MODEM_CTRL(MODEM_POWERKEY_PIN,	1);
	usleep(500*1000); // setup time
	MODEM_CTRL(MODEM_POWERKEY_PIN,	0);
	usleep(1000*1000); // > 650ms, hold time	
	MODEM_CTRL(MODEM_POWERKEY_PIN,	1);
	printf("Turn Off Modem..!!\n");			
}

void turnOn_modem(void) //
{

	turnOff_modem();

	usleep(3000*1000); // 3s waiting
	
	MODEM_CTRL(MODEM_POWERKEY_PIN,	0);
	MODEM_CTRL(MODEM_RESET_PIN, 	0);
	usleep(100000); // > 30ms

	MODEM_CTRL(MODEM_POWERKEY_PIN,	1);
	MODEM_CTRL(MODEM_RESET_PIN, 	1);
	usleep(100000); // > 30ms

	MODEM_CTRL(MODEM_POWERKEY_PIN,	0);
	usleep(1000000); // > 500ms
	MODEM_CTRL(MODEM_POWERKEY_PIN,	1);

	printf("Turn On Modem..!!\n");			
}

void reset_modem(void) // emergency
{
	MODEM_CTRL(MODEM_RESET_PIN, 0);
	usleep(1000*1000); // > 500ms	
	MODEM_CTRL(MODEM_RESET_PIN, 1);
	printf("Reset Modem..!!\n");			
}

void init_modem(void)
{
	api_initGpio(MODEM_POWERKEY_PIN, 1); //output mode
	api_initGpio(MODEM_RESET_PIN, 1); //output mode
	turnOn_modem();
}

void init_uart4(void)
{
	ttyO4 = open_ttyO4("/dev/ttyO4");
}


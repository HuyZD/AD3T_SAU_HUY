#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <math.h>
#include "config.h"
#include "genlib.h"
#include "repeater.h"

#define LED_INIT    	0 
#define LED_OFF     	1
#define LED_PERIOD  	1


char Init_Sts =1;
char Led_Sts =0;

unsigned short dl_level=0;
unsigned short iso_level=0; 
unsigned short sd_alarm=0;
unsigned short func_alarm=0; 
int Led_Cnt =0; 
	

void run_led (struct repeater_struct *prpt) 
{
	static int init_toggle=0;
	static int alarm_toggle=0;

//	printf("Led_Sts : %d\n",Led_Sts);


//#if INCLUDE_LINUX_TMP
#if INCLUDE_LINUX_TMP

	if(Led_Sts == 0) {		// 부팅 후 초기 동작  Green 점멸

		init_toggle ^= 1;
		
		carrier_Green_onoff(init_toggle);
		carrier_Red_onoff(0);
		
		if(!prpt->self_diagnosis_result)
			Led_Sts = 1;
		
	} else if(Led_Sts == 1) {		// 정상 동작 상태 Green 점등
		carrier_Green_onoff(1);
		carrier_Red_onoff(0);
		
		if(!prpt->sys_dl_hpa_onoff || !prpt->sys_ul_hpa_onoff)
			Led_Sts = 3;		// 정상 상태에서, HPA가 꺼지면, Red 점등 상태로
		else if(prpt->self_diagnosis_result)
			Led_Sts = 2;		// 정상 상태에서, 알람이 발생하면, Red 점멸 상태로
		
	} else if(Led_Sts == 2) {		// 알람 발생 시, Red 점멸
		alarm_toggle ^= 1;
		carrier_Green_onoff(0);
		carrier_Red_onoff(alarm_toggle);

		if(!prpt->self_diagnosis_result)
			Led_Sts = 1;		// Red 점멸 상태에서, 알람이 해지 되면, Green 점등 상태로
		else if(!prpt->sys_dl_hpa_onoff || !prpt->sys_ul_hpa_onoff)
			Led_Sts = 3;		// Red 점멸 상태에서, 알람이 해지 되면, Red 점등 상태로

	} else if(Led_Sts == 3) {		// SD 이던 User 끄던 HPA DL/UL 꺼지면, Red 점등
		carrier_Green_onoff(0);
		carrier_Red_onoff(1);

		if(!prpt->sys_dl_hpa_onoff || !prpt->sys_ul_hpa_onoff)
			Led_Sts = 3;		// Red 점멸 상태에서, 알람이 해지 되면, Red 점등 상태로
		else if(prpt->sys_dl_hpa_onoff && prpt->sys_ul_hpa_onoff)
			Led_Sts = 2;		// Red 점등 상태에서, 알람이 발생 되면, Red 점멸 상태로
		else if(!prpt->self_diagnosis_result)
			Led_Sts = 1;		// Red 점멸 상태에서, 알람이 해지 되면, Green 점등 상태로
	}

#endif
//#endif INCLUDE_LINUX_TMP

}	
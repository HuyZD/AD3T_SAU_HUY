//#include <includes.h>
#if 0
#include <math.h>
#include "stddefs.h"
#include "config.h"
#include "genlib.h"
#include "repeater.h"
#endif

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <linux/spi/spidev.h>
#include "stddefs.h"
#include "config.h"
#include "genlib.h"
#include "repeater.h"


//unsigned short volt_30v_det = 0;
//unsigned short volt_6v_det = 0; 

//unsigned short rvs_hpa_det = 0; 
//unsigned short fwd_hpa_det = 0; 
//unsigned short amp_ul_output_det = 0; 

/* 
 */
#if INCLUDE_HW_ADC
/***************************************************************/
/** 
*	Voltage ADC Driver Read Value display
*
****************************************************************/

int getAdcValue(int type) 
{
	FILE 	*fp;
	char 	buff[256] = {0, };
	char 	rBuff[10] = {0, };
	int     temp;
	
 	if(type==0) {		// amp det, DL 700
        fp = popen("cat /sys/bus/iio/devices/iio:device0/in_voltage0_raw","r"); 	// �����
        fgets(rBuff, sizeof(rBuff), fp); 
        //printf("volt:%s\n",rBuff);
        fclose(fp);

	    temp = atoi(rBuff);
    }
 	else if(type==1) {	// amp det, DL 800
        fp = popen("cat /sys/bus/iio/devices/iio:device0/in_voltage1_raw","r"); 	// ����� 
        fgets(rBuff, sizeof(rBuff), fp);
        fclose(fp);

	    temp = atoi(rBuff);
    }
 	else if(type==2) {	// amp det, UL
        fp = popen("cat /sys/bus/iio/devices/iio:device0/in_voltage2_raw","r"); 
        fgets(rBuff, sizeof(rBuff), fp);
        fclose(fp);

	    temp = atoi(rBuff);
    }
 	else if(type==3) {	// vswr det, UL
        fp = popen("cat /sys/bus/iio/devices/iio:device0/in_voltage3_raw","r");
        fgets(rBuff, sizeof(rBuff), fp); 
        fclose(fp);

	    temp = atoi(rBuff);
    }
 	else if(type==4) {	// vswr det, DL 700
        fp = popen("cat /sys/bus/iio/devices/iio:device0/in_voltage4_raw","r"); 
        fgets(rBuff, sizeof(rBuff), fp);
        fclose(fp);

	    temp = atoi(rBuff);
    }
 	else if(type==5) {	// vswr det, DL 800
        fp = popen("cat /sys/bus/iio/devices/iio:device0/in_voltage5_raw","r"); 
        fgets(rBuff, sizeof(rBuff), fp);
        fclose(fp);

	    temp = atoi(rBuff);
    } 
 	else if(type==6) {	// vswr det, DL 800
        fp = popen("cat /sys/bus/iio/devices/iio:device0/in_voltage6_raw","r"); 
        fgets(rBuff, sizeof(rBuff), fp);
        fclose(fp);

	    temp = atoi(rBuff);
    }  
 	else if(type==7) {	// Super Cap Volt
        fp = popen("cat /sys/bus/iio/devices/iio:device0/in_voltage7_raw","r"); 
        fgets(rBuff, sizeof(rBuff), fp);
        fclose(fp);

	    temp = atoi(rBuff);
    } 
	else {
    	
		return 0;
    }
    
    //temp = atoi(rBuff);
    //printf("ADC[%d] :%d \n",type,temp);
//	temp = rescaleDet((unsigned short)temp);  
	return temp;
}

;
#else
//void init_adc(void)
//{
//}
#endif

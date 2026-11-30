/* temprature.c
 * Local Func
 * - getTemprature()
 * ----------------------
 * API Func
 * - getTemprature()
 * ----------------------
 * Global Func
 * - getTemprature()
 */

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <unistd.h>
#include <fcntl.h>
#include "config.h"
#include "stddefs.h"

//////////// Log Func ////////////////
#define TAG                         "Device"
#define DEV_LOG                     0x0080
#define printd(fmt,args...)         printf( "[%s]%s(%d): " fmt, TAG, __FUNCTION__, __LINE__, ##args)
extern unsigned int debug_log;
//////////////////////////////////////

//////////// Local Func ////////////////
#define LM73_SYSFS                  "/sys/class/hwmon/hwmon0/temp1_input"
#define AD7414_SYSFS                "/sys/class/hwmon/hwmon1/temp1_input"
#define REG_ID_SYSFS                "/sys/class/hwmon/hwmon0/temp1_reg_id"

int devTemperature = 0;
char rBuff[10] = {0, };

/***************************************************************/
/**
*    Temperature Sensor(LM73 / AD7414A) Device Select
*
****************************************************************/
void getTemperatureDev(void)
{
    char buff[256] = {0, };
    FILE *fp;
    int  temp;

    // 1. checked REG_ID
    snprintf(buff, sizeof(buff), "%s", REG_ID_SYSFS);
    fp = fopen(buff, "r");
    if(fp == NULL) {
        printd("file(%s) open fail!!\r\n", REG_ID_SYSFS);
    }
    fscanf(fp, "%s", &rBuff);
    fclose(fp);

    temp = atoi(rBuff);

    if(temp == 9001) {
        devTemperature = 1;
        printd("LM73 Temperature Sensor Select :%d\n", devTemperature);
    }
    else {
        devTemperature = 0;
        printd("AD7414A Temperature Sensor Select :%d\n", devTemperature);
    }
}

/***************************************************************/
/**
*    Temperature Sensor(LM73 / AD7414A) Read Value display
*
****************************************************************/
int getTemperature(void)
{
    char buff[256] = {0, };
    FILE *fp;
    int  exist=0;
    int  temp;
    int  sts =0;

    // 2. execute temperature driver
    if(devTemperature == 1) { //LM73 Drivers
        snprintf(buff, sizeof(buff), "%s", LM73_SYSFS);
        fp = fopen(buff, "r");
        if(fp == NULL) {
            printd("file(%s) open fail!!\r\n", LM73_SYSFS);
            sts =1;
        }
        if ((debug_log & DEV_LOG) == DEV_LOG)
            printd("LM73 Device Path : %s\r\n", LM73_SYSFS);
    }
    else { //AD7414A Drivers
		printf("TP1\n");
        snprintf(buff, sizeof(buff), "%s", AD7414_SYSFS);
        fp = fopen(buff, "r");
        if(fp == NULL) {
            printd("file(%s) open fail!!\r\n", AD7414_SYSFS);
            sts = 1;
        }
        if ((debug_log & DEV_LOG) == DEV_LOG)
            printd("AD7414A Device Path : %s\r\n", LM73_SYSFS);
    }
    if(sts==0) {
        fscanf(fp, "%s", &rBuff);
    }    
    fclose(fp);
    
    if(sts) {
        return 0;
    }
    temp = atoi(rBuff);

    //printd("### TEMP = [%d] ###\n", temp);

    return temp;
}

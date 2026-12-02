/*	repeater_cli.c
 *	Repeater API
 */
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include "stddefs.h"
#include "gpio.h"
#include "cli.h"
#include "config.h"
#include "console.h"
#include "fpga.h"

///////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////
//int conf_flag=0;
//sem_t conf_sem;
//struct timespec              ts;
//pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
//pthread_cond_t thread_cond = PTHREAD_COND_INITIALIZER;
extern void spi_fpga_close(void);

#define		SYS_GPIO_DIR 		"/sys/class/gpio"
#define		GPIO_HIGH  			1

int 		api_initGpio(unsigned int port_num, unsigned int input);
int 		api_setGpio(unsigned int port_num, unsigned int val);
int 		api_getGpio(unsigned int port_num);
int 		api_freeGpio(unsigned int port_num);
int 		api_checkGpioFree(unsigned int port_num);//challi_20180903

/***************************************************************/
/** 
*	GPIO Set API, '1':output, '0':Input
*
****************************************************************/	
int api_initGpio(unsigned int port_num, unsigned int input)
{
	char buff[256];
	FILE *fp;
	
	snprintf(buff, sizeof(buff), "%s/export", SYS_GPIO_DIR);
	fp = fopen(buff, "w");
	if(fp == NULL) {
		printf("gpio_%d_pin export fail!!\r\n", port_num);
		return -1;
	}
	fprintf(fp, "%d\n", port_num);
	fclose(fp);

	snprintf(buff, sizeof(buff), "%s/gpio%d/direction", SYS_GPIO_DIR, port_num);
	if(input == 0) {
		fp = fopen(buff, "r");
		if(fp == NULL) {
			printf("gpio_%d_pin IN direction fail!!\r\n", port_num);
			return -1;
		}
		setvbuf(fp, NULL, _IONBF, 0);
		fprintf(fp, "in\n");
	}
	else {
		fp = fopen(buff, "w");
		if(fp == NULL) {
			printf("gpio_%d_pin OUT direction fail!!\r\n", port_num);
			return -1;
		}
		setvbuf(fp, NULL, _IONBF, 0);
		fprintf(fp, "out\n");
	}
	
	fclose(fp);
	
	return 0;	
}
	

int api_setGpio(unsigned int port_num, unsigned int val)
{
	char buff[256];
	FILE *fp;
	
	snprintf(buff, sizeof(buff), "%s/gpio%d/value", SYS_GPIO_DIR, port_num);
	fp = fopen(buff, "w");
	if(fp == NULL) {
		// printf("[SET]gpio_%d_pin value fail!!\r\n", port_num);
		return -1;
	}
	setvbuf(fp, NULL, _IONBF, 0);
	fprintf(fp, "%d\n", val);
	fclose(fp);

	return 0;	
}



/***************************************************************/
/** 
*	GPIO Get API
*
****************************************************************/	
int api_getGpio(unsigned int port_num)
{
	char buff[256] = {0, };
	char rBuff[2] = {0, };
	FILE *fp;
	
	snprintf(buff, sizeof(buff), "%s/gpio%d/value", SYS_GPIO_DIR, port_num);
	fp = fopen(buff, "r");
	if(fp == NULL) {
		// printf("[GET]gpio_%d_pin value fail!!\r\n", port_num);
		return -1;
	}
	//setvbuf(fp, NULL, _IONBF, 0);
	//rewind(fp);
	fscanf(fp, "%s", &rBuff);	
	fclose(fp);

	return atoi(rBuff);
}



/***************************************************************/
/** 
*	GPIO Free(Clear) API
*
****************************************************************/	
int api_freeGpio(unsigned int port_num)
{
	char buff[256];
	FILE *fp;
	
	snprintf(buff, sizeof(buff), "%s/unexport", SYS_GPIO_DIR);
	fp = fopen(buff, "w");
	if(fp == NULL) {
		printf("gpio_%d_pin unexport fail!!\r\n", port_num);
		return -1;
		
	}
	fprintf(fp, "%d\n", port_num);
	fclose(fp);	

	return 0;	
}

//challi_20180903
/***************************************************************/
/** 
*	GPIO Free Status Check API
*
****************************************************************/	
int api_checkGpioFree(unsigned int port_num)
{
	char 	buff[256];
	int		result;
	
	snprintf(buff, sizeof(buff), "%s/export", SYS_GPIO_DIR);

	result = access(buff, 0);
	if(result == 0) {
		//printf("gpio_%d_pin export file exist!!\r\n", port_num);		
		return 0;
	}
	else if(result == -1) {
		printf("gpio_%d_pin export file not exist!!\r\n", port_num);		
		return -1;
	}
}

char *SanityHelp[] = {
    "Dfe",
    "-[c:] -[v:] -[p:]",
    "",
    "Options:",
    "-c channel  specifiy fa 1 ~ 4",
    "-v value    specifiy value",
    "-p port     gpio port number",
    "",
    "Operations:",
    "argv[1] : help, init, adc, dac, lmk, pl_conf, temp, rtc, eeprom, modem",
    "argv[2] : reg, rd, wd, auto_wd, set, get, pwr, rst, uart, pwr, rst",
	"argv[3] : on, off",
    "NOTE: none",
    0
};


#define _Modem_Rst_PIN			58  /*U18, GPIO1_25, KDDI */
#define MODEM_PWRKEY_PIN		59  /*R13, GPIO1_26, KDDI */


int 
Sanity(int argc, char *argv[])
{
    char 	*arg1, *arg2;
	int 	argv_3, argv_4;
    int 	opt; 
    int 	val			= 0;
    int 	rval		= 0;
	int 	port		= 0;
	uint	temp;
	int		i;

	ulong	addr;
	uint	writeval;


    if (argc < 2) {
        printf("No arguments, exiting... use help\n");
        return(0);
    }

    while((opt=getopt(argc,argv,"v:c")) != -1) {
        switch (opt) {
            case 'c':					/* Port Number */
                break;
            case 'v':
            	val = (int)strtoul(optarg,0,0);
                break;
            default:				
                return(0);
        }
    }
	
    arg1 = argv[optind];
    arg2 = argv[optind+1];  

	if (strcmp(arg1, "init") == 0) {
		//api_initGpio(26, 1); //output mode		
		//api_initGpio(75, 1); //output mode			
	}
	else if (strcmp(arg1, "exit") == 0) {
//		spi_fpga_close();
		printf("Exit app\n");
		exit(5);
	}
	else if (strcmp(arg1, "gp26") == 0) {		
		printf("Begin Gpio26 Clk\n");
		//for(i=0;i<1000;i++)
		//	api_setGpio(26, i%2);

		if ((strcmp(argv[2], "hi") == 0) ) {
			api_setGpio(26, 1); //1
			printf("High\r\n");
		}
		else if ((strcmp(argv[2], "lo") == 0)) {
			api_setGpio(26, 0); //0
			printf("LOW\r\n");
		}
		printf("End Gpio Clk\n");
	}
	else if (strcmp(arg1, "gp75") == 0) {		
		printf("Begin Gpio75 Clk\n");
		for(i=0;i<1000;i++)
			api_setGpio(75, i%2);
		printf("End Gpio Clk\n");
	}
	else if (strcmp(arg1, "test2") == 0) {		
		char buff[256];
		FILE *fp;
	
		printf("Begin Gpio Clk2\n");
		snprintf(buff, sizeof(buff), "%s/gpio%d/value", SYS_GPIO_DIR, 79);
		fp = fopen(buff, "w");
		if(fp == NULL) {
			// printf("[SET]gpio_%d_pin value fail!!\r\n", 79);
			return -1;
		}
		setvbuf(fp, NULL, _IONBF, 0);
		for(i=0;i<100000;i++)
			fprintf(fp, "%d\n", i%2);

		fclose(fp);
		printf("End Gpio Clk2\n");

	}
	else if (strcmp(arg1, "spi") == 0) {		
		extern int spi_init();
		printf("Begin spi\n");
//		spi_fpga_open();
//		spi_fpga_close();
		printf("End spi\n");
	}
	else if (strcmp(arg1, "at") == 0) {		
		system("shellat at");
	}
	else if (strcmp(arg1, "conf") == 0) {
		init_fpga(FPGA_IMAGE_NAME);
	}
	else if (strcmp(arg1, "i2c") == 0) {		
		
		// extern int i2c_init(void);
		// extern void i2c_close(void);		
		char buf[2];
		i2c_init();
		i2c_read(0x48, 0x00, buf);
		printf("0 Temp:0x%02x%02x\n",buf[0],buf[1]);
		printf("1 Temp: %d\n",buf[0]);
		i2c_read(0x48, 0x01, buf);
		printf("2 Temp:0x%02x%02x\n",buf[0],buf[1]);
		i2c_read(0x48, 0x02, buf);
		printf("3 Temp:0x%02x%02x\n",buf[0],buf[1]);
		i2c_read(0x48, 0x03, buf);
		printf("4 Temp:0x%02x%02x\n",buf[0],buf[1]);
		i2c_close();
	}
#if 0	
	/// MODEM_RST
	else if (strcmp(arg1, "rst") == 0) {
		/* example : sanity cpld reset on/off */
		if (argc == 3) {
			if ((strcmp(argv[2], "on") == 0) ) {
				api_initGpio(Modem_Rst_PIN, 1); //output mode
				api_setGpio(Modem_Rst_PIN, 1);	
				printf("modem Rst STATE = %s\r\n",api_getGpio(Modem_Rst_PIN) == 1 ? "HIGH" : "LOW");
				//api_freeGpio(GPIO_CPLD_RESET);
			}
			else if ((strcmp(argv[2], "off") == 0)) {
				api_initGpio(Modem_Rst_PIN, 1); //output mode
				api_setGpio(Modem_Rst_PIN, 0);	
				printf("modem Rst STATE = %s\r\n",api_getGpio(Modem_Rst_PIN) == 1 ? "HIGH" : "LOW");
				//api_freeGpio(GPIO_CPLD_RESET);
			}
		}
	}	
	/// MODEM_RST
	else if (strcmp(arg1, "key") == 0) {
		/* example : sanity cpld reset on/off */
		if (argc == 3) {
			if ((strcmp(argv[2], "on") == 0) ) {
				api_initGpio(MODEM_PWRKEY_PIN, 1); //output mode
				api_setGpio(MODEM_PWRKEY_PIN, 1);	
				printf("Modem PWRKEY STATE = %s\r\n",api_getGpio(MODEM_PWRKEY_PIN) == 1 ? "HIGH" : "LOW");
				//api_freeGpio(GPIO_CPLD_RESET);
			}
			else if ((strcmp(argv[2], "off") == 0)) {
				api_initGpio(MODEM_PWRKEY_PIN, 1); //output mode
				api_setGpio(MODEM_PWRKEY_PIN, 0);	
				printf("Modem PWRKEY STATE = %s\r\n",api_getGpio(MODEM_PWRKEY_PIN) == 1 ? "HIGH" : "LOW");
				//api_freeGpio(GPIO_CPLD_RESET);
			}
		}
	}	
#endif	
	else if (strcmp(arg1, "rsv0") == 0) {
		if (argc == 3) {
			if ((strcmp(argv[2], "on") == 0) ) {
				api_initGpio(55, 1); //output mode
				api_setGpio(55, 1); 
				printf("Reserved0 STATE = %s\r\n",api_getGpio(55) == 1 ? "HIGH" : "LOW");
			}
			else if ((strcmp(argv[2], "off") == 0)) {
				api_initGpio(55, 1); //output mode
				api_setGpio(55, 0); 
				printf("Reserved0 STATE = %s\r\n",api_getGpio(55) == 1 ? "HIGH" : "LOW");
			}
		}
	}
	else if (strcmp(arg1, "rsv1") == 0) {
		if (argc == 3) {
			if ((strcmp(argv[2], "on") == 0) ) {
				api_initGpio(58, 1); //output mode
				api_setGpio(58, 1); 
				printf("Reserved1 STATE = %s\r\n",api_getGpio(58) == 1 ? "HIGH" : "LOW");
			}
			else if ((strcmp(argv[2], "off") == 0)) {
				api_initGpio(58, 1); //output mode
				api_setGpio(58, 0); 
				printf("Reserved1 STATE = %s\r\n",api_getGpio(58) == 1 ? "HIGH" : "LOW");
			}
		}
	}
	else if (strcmp(arg1, "mdmrst") == 0) {
		if (argc == 3) {
			if ((strcmp(argv[2], "on") == 0) ) {
				api_initGpio(56, 1); //output mode
				api_setGpio(56, 1); 
				printf("modemReset STATE = %s\r\n",api_getGpio(56) == 1 ? "HIGH" : "LOW");
			}
			else if ((strcmp(argv[2], "off") == 0)) {
				api_initGpio(56, 1); //output mode
				api_setGpio(56, 0); 
				printf("modemReset STATE = %s\r\n",api_getGpio(56) == 1 ? "HIGH" : "LOW");
			}
		}
	}
	else if (strcmp(arg1, "mdmkey") == 0) {
		if (argc == 3) {
			if ((strcmp(argv[2], "on") == 0) ) {
				api_initGpio(57, 1); //output mode
				api_setGpio(57, 1); 
				printf("mdmkey STATE = %s\r\n",api_getGpio(57) == 1 ? "HIGH" : "LOW");
			}
			else if ((strcmp(argv[2], "off") == 0)) {
				api_initGpio(57, 1); //output mode
				api_setGpio(57, 0); 
				printf("mdmkey STATE = %s\r\n",api_getGpio(57) == 1 ? "HIGH" : "LOW");
			}
		}
	}
	else if (strcmp(arg1, "temp") == 0) {
		/* example : sanity cpld reset on/off */
				//if(ret != -1)
		getTemperatureDev();
		printf("### Temperature is [%d] celsius ###\r\n", (signed short)(getTemperature()>>7));
	}	
	else if (strcmp(arg1, "adc") == 0) {
		// Read and print all 5 ADC detections:
		// "PVT_CURRENT", "MU_CURRENT", "MNO(0)_CURRENT", "MNO(1)_CURRENT", "MNO(2)_CURRENT"
		getAdcValue(0);
		getAdcValue(1);
		getAdcValue(2);
		getAdcValue(3);
		getAdcValue(4);
	}

	
//	else if (strcmp(arg1, "dir") == 0) {
//		if ((strcmp(argv[2], "out") == 0) ) {
//			api_freeGpio(60);
//			api_freeGpio(88);
//			api_initGpio(60, 1); //output mode
//			api_initGpio(88, 1); //output mode
//			printf("GPIO DIR = Out\r\n");
//			//printf("GPIO STATE = %s\r\n",api_getGpio(50) == 1 ? "HIGH" : "LOW");
//		}
//		else if ((strcmp(argv[2], "in") == 0)) {
//			api_freeGpio(60);
//			api_freeGpio(88);
//			api_initGpio(60, 0); //input mode
//			api_initGpio(88, 0); //input mode
//			printf("GPIO DIR = In\r\n");
//		}
//	}
//	else if (strcmp(arg1, "out") == 0) {
//		if ((strcmp(argv[2], "hi") == 0) ) {
//			api_setGpio(60, 1);	
//			api_setGpio(88, 1);	
//			printf("GPIO STATE = high\r\n");
//		}
//		else if ((strcmp(argv[2], "lo") == 0)) {
//			api_setGpio(60, 0);	
//			api_setGpio(88, 0);	
//			printf("GPIO STATE = low\r\n");
//		}
//	}

    return(rval);
}


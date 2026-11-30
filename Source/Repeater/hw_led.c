/*	led.c
 *	Repeater API
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <time.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <netinet/in.h>
#include <ifaddrs.h>
#include <sys/time.h>
#include <time.h>
#include <pthread.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <poll.h>
#include "repeater.h"
//#include "ics.h"
#include "config.h"
#include "fpga.h"

extern int 		api_initGpio(unsigned int port_num, unsigned int input);
extern int 		api_setGpio(unsigned int port_num, unsigned int val);
extern int 		api_getGpio(unsigned int port_num);
extern int 		api_freeGpio(unsigned int port_num);
extern int 		api_checkGpioFree(unsigned int port_num);
extern int CurrentBand;
#if 0
#define LED_PWR_ALM_PIN		7	/* GPIO0_7_V6	7 [C18] */
#define LED_DC_ALM_PIN		96	/* GPIO2_25_V6  89[R6]  */
#define SYS_ALM_RED_PIN		29	/* GPIO3_0_V5   96[H16] */
#define SYS_ALM_GREEN_PIN	89	/* GPIO0_29_V5  29[H18] */

#define LED80_RED_PIN		110	/* GPIO3_21_V6 117[A14] */
#define LED80_GREEN_PIN		117	/* GPIO3_22_V6 110[A13] */
#define LED17_RED_PIN		112	/* GPIO3_23_V6 111[B13] */
#define LED17_GREEN_PIN		111	/* GPIO3_24_V6 112[D12] */
#define LED21_RED_PIN		114	/* GPIO3_25_V6 113[C12] */
#define LED21_GREEN_PIN		113	/* GPIO3_26_V6 114[B12] */
#define MODEM_RED_PIN		116	/* GPIO3_21_V6 115[C13] */
#define MODEM_GREEN_PIN		115	/* GPIO3_21_V6 116[D13] */
#endif

#if 1
#define LED_DC_ALM_PIN		7	/* GPIO0_7_V6	7 [C18] */
#define LED_PWR_ALM_PIN		89	/* GPIO2_25_V6  89[R6]  */

//#define SYS_ALM_GREEN_PIN	29	/* GPIO3_0_V5   96[H16] */
//#define SYS_ALM_RED_PIN		96	/* GPIO0_29_V5  29[H18] */

#define LED80_GREEN_PIN		110	/* GPIO3_21_V6 117[A14] */
#define LED80_RED_PIN		117	/* GPIO3_22_V6 110[A13] */

#define LED17_GREEN_PIN		112	/* GPIO3_23_V6 111[B13] */
#define LED17_RED_PIN		111	/* GPIO3_24_V6 112[D12] */

#define LED21_GREEN_PIN		114	/* GPIO3_25_V6 113[C12] */
#define LED21_RED_PIN		113	/* GPIO3_26_V6 114[B12] */

#if 0
#define MODEM_GREEN_PIN		29	/* GPIO3_21_V6 115[C13] */
#define MODEM_RED_PIN		96	/* GPIO3_21_V6 116[D13] */

#define SYS_ALM_GREEN_PIN	116	/* GPIO3_0_V5   96[H16] */
#define SYS_ALM_RED_PIN		115	/* GPIO0_29_V5  29[H18] */
#endif

#if 1
#define MODEM_GREEN_PIN		116	/* GPIO3_21_V6 115[C13] */
#define MODEM_RED_PIN		115	/* GPIO3_21_V6 116[D13] */

#define SYS_ALM_GREEN_PIN	29	/* GPIO3_0_V5   96[H16] */
#define SYS_ALM_RED_PIN		96	/* GPIO0_29_V5  29[H18] */
#endif

#endif


#define	BLINKING_PERIOD		1	//0.8s

void ctrl_led(unsigned short led);

short led_status = 0;
int		init_led_flag=1;


static void LED_PWR_LED(char val)
{
	if (val == 0)
		api_setGpio(LED_PWR_ALM_PIN,1);
	else if (val == 1)
		api_setGpio(LED_PWR_ALM_PIN,0);
}

static void LED_DC_LED(char val)
{
	if (val == 0)
		api_setGpio(LED_DC_ALM_PIN,1);
	else if (val == 1)
		api_setGpio(LED_DC_ALM_PIN,0);
}

static void SYS_ALM_RED_LED(char val)
{
	if (val == 0)
		api_setGpio(SYS_ALM_RED_PIN,1);
	else if (val == 1)
		api_setGpio(SYS_ALM_RED_PIN,0);
}

static void SYS_ALM_GREEN_LED(char val)
{
	if (val == 0)
		api_setGpio(SYS_ALM_GREEN_PIN,1);
	else if (val == 1)
		api_setGpio(SYS_ALM_GREEN_PIN,0);
}

static void LED80_RED(char val)
{
	if (val == 0)
		api_setGpio(LED80_RED_PIN,1);
	else if (val == 1)
		api_setGpio(LED80_RED_PIN,0);
}

static void LED80_GREEN(char val)
{
	if (val == 0)
		api_setGpio(LED80_GREEN_PIN,1);
	else if (val == 1)
		api_setGpio(LED80_GREEN_PIN,0);
}

static void LED21_RED(char val)
{
	if (val == 0)
		api_setGpio(LED21_RED_PIN,1);
	else if (val == 1)
		api_setGpio(LED21_RED_PIN,0);
}

static void LED21_GREEN(char val)
{
	if (val == 0)
		api_setGpio(LED21_GREEN_PIN,1);
	else if (val == 1)
		api_setGpio(LED21_GREEN_PIN,0);
}

static void LED17_RED(char val)
{
	if (val == 0)
		api_setGpio(LED17_RED_PIN,1);
	else if (val == 1)
		api_setGpio(LED17_RED_PIN,0);
}

static void LED17_GREEN(char val)
{
	if (val == 0)
		api_setGpio(LED17_GREEN_PIN,1);
	else if (val == 1)
		api_setGpio(LED17_GREEN_PIN,0);
}

static void Modem_RED(char val)
{

	if (val == 0)
		api_setGpio(MODEM_RED_PIN,1);
	else if (val == 1)
		api_setGpio(MODEM_RED_PIN,0);
}

static void Modem_GREEN(char val)
{
	if (val == 0)
		api_setGpio(MODEM_GREEN_PIN,1);
	else if (val == 1)
		api_setGpio(MODEM_GREEN_PIN,0);
}

/// 0 Normal 1 Alarm 2 off
void B18_Led(unsigned char val)
{
	if(val == LED_Normal)		
	{
		LED80_GREEN(0);
		LED80_RED(1);
	}
	else if(val == LED_Alarm)
	{
		LED80_GREEN(1);
		LED80_RED(0);

	}
	else if(val == LED_Off)
	{
		LED80_GREEN(1);
		LED80_RED(1);
	}
	else if(val == LED_All)
	{
		LED80_GREEN(0);
		LED80_RED(0);
	}	
}

void B3_Led(unsigned char val)
{
	if(val == LED_Normal)		
	{
		LED17_GREEN(0);
		LED17_RED(1);

	}
	else if(val == LED_Alarm)
	{
		LED17_GREEN(1);
		LED17_RED(0);
	}
	else if(val == LED_Off)
	{
		LED17_GREEN(1);
		LED17_RED(1);
	}
	else if(val == LED_All)
	{
		LED17_GREEN(0);
		LED17_RED(0);
	}		
}

void B1_Led(unsigned char val)
{
	if(val == LED_Normal)		
	{
		LED21_GREEN(0);
		LED21_RED(1);
	}
	else if(val == LED_Alarm)
	{
		LED21_GREEN(1);
		LED21_RED(0);
	}
	else if(val == LED_Off)
	{
		LED21_GREEN(1);
		LED21_RED(1);
	}
	else if(val == LED_All)
	{
		LED21_GREEN(0);
		LED21_RED(0);
	}			
}

void PwrLed(unsigned char val)
{
	if(val == LED_Normal)		
	{
		LED_DC_LED(0);
		LED_PWR_LED(1);
	}
	else if(val == LED_Alarm)
	{
		LED_DC_LED(1);
		LED_PWR_LED(0);
	}
	else if(val == LED_Off)
	{
		LED_DC_LED(1);
		LED_PWR_LED(1);
	}
	else if(val == LED_All)
	{
		LED_DC_LED(0);
		LED_PWR_LED(0);
	}		
}
void ALMLed(unsigned char val)
{
	if(val == LED_Normal)		
	{
		SYS_ALM_GREEN_LED(0);
		SYS_ALM_RED_LED(1);

	}
	else if(val == LED_Alarm)
	{
		SYS_ALM_GREEN_LED(1);
		SYS_ALM_RED_LED(0);
	}
	else if(val == LED_Off)
	{
		SYS_ALM_GREEN_LED(1);
		SYS_ALM_RED_LED(1);
	}
	else if(val == LED_All)
	{
		SYS_ALM_GREEN_LED(0);
		SYS_ALM_RED_LED(0);
	}		
}

void ModemLed(unsigned char val)
{
	if(val == LED_Normal)		
	{
		Modem_GREEN(0);
		Modem_RED(1);
	}
	else if(val == LED_Alarm)
	{
		Modem_GREEN(1);
		Modem_RED(0);
	}
	else if(val == LED_Off)
	{
		Modem_GREEN(1);
		Modem_RED(1);
	}
	else if(val == LED_All)
	{
		Modem_GREEN(0);
		Modem_RED(0);
	}

}


void runLed(unsigned char val)
{
//	RUN_LED(val);
}

void fskLed(unsigned char val)
{
//	FSK_RUN_LED(val);
}




void setInitLed(void)
{
    static int LedFlag = 0;

	if (LedFlag) 
	{
		LedFlag = 0;

		LED_PWR_LED(1);
		LED_DC_LED(0);
		
		SYS_ALM_GREEN_LED(0);
		SYS_ALM_RED_LED(1);
		
		LED80_GREEN(0);
		LED80_RED(1);
		
		LED21_GREEN(0);
		LED21_RED(1);
		
		LED17_GREEN(0);
		LED17_RED(1);
		
		Modem_GREEN(0);
		Modem_RED(1);
	}
	else
	{
		LedFlag = 1;

		LED_PWR_LED(1);
		LED_DC_LED(1);
		
		SYS_ALM_GREEN_LED(1);
		SYS_ALM_RED_LED(1);
		
		LED80_GREEN(1);
		LED80_RED(1);
		
		LED21_GREEN(1);
		LED21_RED(1);
		
		LED17_GREEN(1);
		LED17_RED(1);
		
		Modem_GREEN(1);
		Modem_RED(1);		
	}
}



void init_LedGpio(void)
{
	api_initGpio(LED_PWR_ALM_PIN,	1);
	api_initGpio(LED_DC_ALM_PIN,	1);
	api_initGpio(SYS_ALM_RED_PIN,	1);
	api_initGpio(SYS_ALM_GREEN_PIN,	1);
	api_initGpio(LED80_RED_PIN,		1);
	api_initGpio(LED80_GREEN_PIN,	1);
	api_initGpio(LED21_RED_PIN,		1);
	api_initGpio(LED21_GREEN_PIN,	1);
	api_initGpio(LED17_RED_PIN,		1);
	api_initGpio(LED17_GREEN_PIN,	1);
	api_initGpio(MODEM_RED_PIN,		1);
	api_initGpio(MODEM_GREEN_PIN,	1);



	api_setGpio(LED_PWR_ALM_PIN,	0);
	api_setGpio(LED_DC_ALM_PIN,	    1);

	api_setGpio(SYS_ALM_RED_PIN,	0);
	api_setGpio(SYS_ALM_GREEN_PIN,	1);

	api_setGpio(LED80_RED_PIN,		0);
	api_setGpio(LED80_GREEN_PIN,	1);

	api_setGpio(LED21_RED_PIN,		0);
	api_setGpio(LED21_GREEN_PIN,	1);

	api_setGpio(LED17_RED_PIN,		0);
	api_setGpio(LED17_GREEN_PIN,	1);

	api_setGpio(MODEM_RED_PIN,		0);
	api_setGpio(MODEM_GREEN_PIN,	1);
}

void ctrl_led(unsigned short led)
{
	LED17_GREEN(led); /// 
	LED17_RED(1);

	LED21_GREEN(led);
	LED21_RED(1);

	LED80_GREEN(led);
	LED80_RED(1);

	Modem_GREEN(led);
	Modem_RED(1);

	SYS_ALM_GREEN_LED(led);   	// Pwr Green
	LED_PWR_LED(1);				// Pwr RED
	
	LED_DC_LED(led);    		// Green
	SYS_ALM_RED_LED(1);			// Red

//	Modem_GREEN(led);
//	Modem_RED(led);

}

char *LedHelp[] = {
    "Led",
    "-[fr]",
    "",
    "Options:",
    "",
    "Operations:",
    "init",
	"green on/off",
	"red on/off",
	"orange on/off",

    "NOTE: none",
    0
};

int 
Led(int argc, char *argv[])
{
    char	*arg1,*arg2;
    int 	opt;
    int 	val;
    int 	led_val;
	int		downup=0,path=0;

    if (argc < 2) {
        printf("No arguments, exiting... use help\n");
        return(0);
    }

	while((opt=getopt(argc,argv,"i:dufr")) != -1) {
        switch (opt) {
            case 'd':					/* down */
				downup = 0;
                break;
            case 'u':					/* up  	*/
				downup = 1;
                break;

            case 'f':					/* Forward 	*/
				path = 0;
                break;
            case 'r':					/* Reverse 	*/
				path = 1;
                break;
            case 'i':
            	val = (int)strtoul(optarg,0,0);
                break;			
            default:
                return(0);
        }
    }
    
    arg1 = argv[optind];
    arg2 = argv[optind+1];
	
//	printf("led val :%d\n",val);
	if (strcmp(arg1, "mode") == 0) {
		printf("Led Mode\n");

		if (strcmp(arg2, "auto") == 0) {

			printf("Led Mode auto\n");
		}
		else if (strcmp(arg2, "test") == 0) {

			printf("Led Mode test\n");
		}	
	}
	else if (strcmp(arg1, "init") == 0) {
        printf("int Led\n");
//		init_LedGpio();
	}
	else if (strcmp(arg1, "set") == 0) {
//		printf("set led :0x%04x\n",val);
//		ctrl_led(val);
	}
	else if (strcmp(arg1, "green") == 0) {
//		printf("green led\n");
		if (strcmp(arg2, "on") == 0) {
			printf("green on\n");

			LED17_GREEN(0); /// 
			LED17_RED(1);
			
			LED21_GREEN(0);
			LED21_RED(1);
			
			LED80_GREEN(0);
			LED80_RED(1);
			
			Modem_GREEN(0);
			Modem_RED(1);
			
			SYS_ALM_GREEN_LED(0);	// Pwr Green
			LED_PWR_LED(1); 			// Pwr RED
			
			LED_DC_LED(0);			// Green
			SYS_ALM_RED_LED(1); 		// Red
		}
		else if (strcmp(arg2, "off") == 0) {
			printf("green off\n");
			
			LED17_GREEN(1); /// 
			LED17_RED(1);
			
			LED21_GREEN(1);
			LED21_RED(1);
			
			LED80_GREEN(1);
			LED80_RED(1);
			
			Modem_GREEN(1);
			Modem_RED(1);
			
			SYS_ALM_GREEN_LED(1);	// Pwr Green
			LED_PWR_LED(1); 			// Pwr RED
			
			LED_DC_LED(1);			// Green
			SYS_ALM_RED_LED(1); 		// Red
		}			
	}
	else if (strcmp(arg1, "red") == 0) {
//		printf("red led :%d\n",val);
		if (strcmp(arg2, "on") == 0) {
			printf("red on\n");

			LED17_GREEN(1); /// 
			LED17_RED(0);
			
			LED21_GREEN(1);
			LED21_RED(0);
			
			LED80_GREEN(1);
			LED80_RED(0);
			
			Modem_GREEN(1);
			Modem_RED(0);
			
			SYS_ALM_GREEN_LED(1);	// Pwr Green
			LED_PWR_LED(0); 			// Pwr RED
			
			LED_DC_LED(1);			// Green
			SYS_ALM_RED_LED(0); 		// Red
		}
		else if (strcmp(arg2, "off") == 0) {
			LED17_GREEN(1); /// 
			LED17_RED(1);
			
			LED21_GREEN(1);
			LED21_RED(1);
			
			LED80_GREEN(1);
			LED80_RED(1);
			
			Modem_GREEN(1);
			Modem_RED(1);
			
			SYS_ALM_GREEN_LED(1);	// Pwr Green
			LED_PWR_LED(1); 			// Pwr RED
			
			LED_DC_LED(1);			// Green
			SYS_ALM_RED_LED(1); 		// Red

			printf("red off\n");
		}		
	}
	else if (strcmp(arg1, "orange") == 0) {
        printf("orange led :%d\n",val);
		if (strcmp(arg2, "on") == 0) {
			printf("red on\n");

			LED17_GREEN(0); /// 
			LED17_RED(0);
			
			LED21_GREEN(0);
			LED21_RED(0);
			
			LED80_GREEN(0);
			LED80_RED(0);
			
			Modem_GREEN(0);
			Modem_RED(0);
			
			SYS_ALM_GREEN_LED(0);	// Pwr Green
			LED_PWR_LED(0); 			// Pwr RED
			
			LED_DC_LED(0);			// Green
			SYS_ALM_RED_LED(0); 		// Red
		}
		else if (strcmp(arg2, "off") == 0) {
			LED17_GREEN(1); /// 
			LED17_RED(1);
			
			LED21_GREEN(1);
			LED21_RED(1);
			
			LED80_GREEN(1);
			LED80_RED(1);
			
			Modem_GREEN(1);
			Modem_RED(1);
			
			SYS_ALM_GREEN_LED(1);	// Pwr Green
			LED_PWR_LED(1); 			// Pwr RED
			
			LED_DC_LED(1);			// Green
			SYS_ALM_RED_LED(1); 		// Red

			printf("orange off\n");
		}		
	}	
	return 0;
}

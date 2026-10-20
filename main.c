/*===============================================================
 * File: main.c
 * Author: Hau Pham
 * Date: 2025-01
 * Description: main
 *===============================================================
 */
#include <stdio.h>
#include <termios.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/fcntl.h>
#include <sys/ioctl.h>
#include <sys/mman.h>

#include <sys/time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/signal.h>
#include <sys/poll.h>
#include <sys/wait.h>
#include <pthread.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#include <time.h>
#include <sys/time.h>
#include <sys/signal.h>
#include "kSnmpApi.h"
#include "repeater.h"
#include "webSvUdp.h"
#include "config.h"
#include "sib1_decoder_util.h"

#ifdef DEBUG
#define DPRINT(fmt, args...) printf(fmt,args)
//#define DPRINT(fmt, args...) printf("%s:%s:%d: "fmt, __FILE__, __FUNCTION__, __LINE__, args)
#else
#define DPRINT(fmt, args...)
#endif


extern void TopoThread(void);

//timer_t	led_timerID;	
//timer_t	modem_timerID;
//
//static void timerHandler( int sig, siginfo_t *si, void *uc )
//{
//    timer_t *tidp;
//
//    tidp = (void**)(si->si_value.sival_ptr);
//	// printf("timerHandler %d\n",*tidp);
//    if (*tidp == led_timerID )
//    {
//        // printf("Process led Timer\n");
//        // run_led_timer();
//    }
//    else if (*tidp == modem_timerID )
//        run_modem_timer();
//}
//
//static int makeTimer(timer_t *timerID, int sec, int msec )
//{
//    struct sigevent	te;
//    struct itimerspec	its;
//    struct sigaction	sa;
//    int sigNo = SIGRTMIN;
//
//    /* Set up signal handler. */
//    sa.sa_flags = SA_SIGINFO;
//    sa.sa_sigaction = timerHandler;
//    sigemptyset(&sa.sa_mask);
//    if (sigaction(sigNo, &sa, NULL) == -1) {
//        perror("sigaction");
//    }
//
//    /* Set and enable alarm */
//    te.sigev_notify = SIGEV_SIGNAL;
//    te.sigev_signo = sigNo;
//    te.sigev_value.sival_ptr = timerID;
//	// printf("timer_create\n");
//    timer_create(CLOCK_REALTIME, &te, timerID);
//
//    its.it_interval.tv_sec = sec;
//    its.it_interval.tv_nsec = msec * 1000000;
//    its.it_value.tv_sec = sec;
//    its.it_value.tv_nsec = msec * 1000000;
//    timer_settime(*timerID, 0, &its, NULL);
//    return 1;
//}

void init_fds(void) {
    int fd;
    /*fd 0,1,2�� stdin,out ���� fd*/
    for(fd=3; fd<30; fd++) {
        close(fd);   
    }    
}
extern int init_tbl(void);
u16	rpt_task = 0;
extern int psu_flag;
int init_dsp(void)
{
	int			status;
	
	status = init_fpga_config_mem();	
	status = init_fpga_mem();

	return 0;
}

void init_Main(void)
{
	int			status;

	init_clk();
	status = init_adc();

	printf("init_adc [%d]\n",status);

	init_dac();
	init_pll();
	init_lte();

}

#define Max_Count 			10

int main()
{
	int	 pid;
	static int 						 timeout = 0;
	int			status;
	int tmp = 0;
	static s16 init_cnt = 0;

	init_fds();		
	printf("\n");  

	printf("[AD3T SAU] Firmware Ver_[%02x][%02x] \n", CPU_FIRMWARE_VERSION,CPU_ETC_VERSION);  

    /*process command line interface(CLI)*/

// //	/* Memory Map */ 	
	// Config FPGA shared memory for access and control

	status = init_fpga_config_mem();
	status = init_fpga_mem();

	    /*
     * Initialize LMK04828.
     *
     * This will:
     *
     *   1. Open /dev/spidev1.0
     *   2. Configure SPI
     *   3. Configure LMK SPI readback
     *   4. Read LMK Device ID
     */
    if (lmk_init() < 0)
        printf("LMK initialization failed\n");

 
    if (AFE7728DBringup() != 0)
        printf("AFE initialization failed\n");
    printf("AFE initialization Success\n");

// 	init_clk();
// 	status = init_adc();
// 	if(status < 0 )
// 	{
// 		init_cnt = init_cnt + 1;

// //		goto SERVICE;
// 		printf("1 init_adc [%d]\n",status);
// 	}
// 	status = init_dac();
// 	if(status < 0 )
// 	{
// 		printf("1 init_dac [%d]\n",status);
// 	}
// INITPLL:
// 	status = init_pll();
// 	if(status <= 0 )
// 	{
// 		printf("1 init_pll [%d][%d]\n",status,init_cnt);
// 		init_cnt++;
// 		if(	init_cnt < Max_Count)
// 		{
// 			sleep(1);
// 			goto INITPLL;
// 		}
// 	}	
// 	init_lte();
// 	init_LedGpio();

	
// 	init_tbl();
// 	init_repeater();

// 	// init_modem();

// 	init_udp();

	// Start Topology thread
	int res = init_Uart();
	if (res == 0)
	{
		printf("UART init done successfully\r\n");
		//TopoThread();
	}
	else
	{
		printf("UART init failed\r\n");
	}	

	// snmp_test();	/* Testing SNMP via ethernet*/
	init_console();



	// printf("------- Starting UART test --------------\r\n");

	// UART Loopback test
	//TestLoopback();

//  	/* Web UI */
// 	init_webUdp();
// 	/*init snmp for ems*/
// 	init_snmp_ems();

	//Tesing TDD sib parsing
// uint8_t sib1_payload[] = {
//     0x7C, 0x07, 0x95, 0x01, 0x1A, 0x41, 0x85, 0x10, 0x0A, 0x10, 
//     0x00, 0x00, 0x21, 0x30, 0x00, 0x00, 0x00, 0x00, 0x02, 0xC1, 
//     0x94, 0x02, 0x0C, 0x0A, 0x3D, 0xFE, 0x80, 0x14, 0x00, 0x54, 
//     0xE8, 0x30, 0xC8, 0x60, 0x00, 0x00, 0x05, 0x61, 0x80, 0x62, 
//     0x0A, 0x00, 0xA0, 0x00, 0x03, 0x20, 0x07, 0x00, 0x02, 0x37, 
//     0xFD, 0x3D, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0xA2, 
//     0x00, 0x00, 0x1F, 0xC0, 0x03, 0xFF, 0xFE, 0x47, 0xE0, 0x1A, 
//     0x70, 0x00, 0x80, 0x04, 0x12, 0x43, 0xE2, 0x22, 0x40, 0x84, 
//     0x18, 0x94, 0x21, 0xFF, 0x05, 0x7C, 0x40, 0x00, 0x4F, 0x18, 
//     0x02, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x48, 0x04, 
//     0x07, 0x80, 0x00, 0x01, 0xBD, 0xBF, 0xC0, 0x00, 0x78, 0x00, 
//     0x30, 0x18, 0x40, 0x82, 0x3F, 0x80, 0xA2, 0xDE, 0x10, 0xFF, 
//     0xC0, 0x05, 0xFD, 0x02, 0x80, 0x89, 0x40, 0x20, 0x21, 0x50, 
//     0x19, 0x80, 0x68, 0x00
// };
// 	uint8_t sib1_payload[] = {
//     0x6C, 0x81, 0x16, 0x90, 0x10, 0x51, 0x48, 0x08, 0x03, 0xF0, 
//     0xC0, 0x56, 0x71, 0x78, 0x1A, 0x70, 0x01, 0x86, 0x00, 0x61, 
//     0x80, 0x96, 0x10, 0x50, 0x04, 0x40, 0x00, 0x05, 0x42, 0xCF, 
//     0x71, 0x06, 0x1F, 0x37, 0x04, 0x02, 0x00, 0x00, 0x01, 0x08, 
//     0x00, 0x04, 0x10, 0x69, 0x40, 0x28, 0x80, 0x73, 0x00, 0x74, 
//     0x28, 0x88, 0x04, 0x00, 0x00, 0x01, 0x50, 0xB9, 0xEE, 0x20, 
//     0xCA, 0x41, 0x20, 0x0F, 0x17, 0x1A, 0x8F, 0x08, 0x03, 0xAE, 
//     0x5E, 0xF0, 0x46, 0xE1, 0x0D, 0xC3, 0x1B, 0x88, 0x37, 0x14, 
//     0x6E, 0x30, 0xDC, 0x81, 0xB9, 0x23, 0x7D, 0x92, 0xF8, 0xED, 
//     0xCA, 0xDE, 0x10, 0x24, 0xC0, 0x0D, 0x80, 0x48, 0x02, 0x03, 
//     0x00, 0x80, 0x40, 0x00, 0x05, 0x45, 0x7B, 0x90, 0xC0, 0x00, 
//     0x00
// };
	// uint8_t sib1_payload[] = {
	// 	0x44, 0x00, 0x00, 0x28, 0x80, 0x50, 0x80, 0x00, 0x00, 0x00, 
	// 	0x10, 0x40, 0x00, 0xA0, 0x00, 0x12, 0x03, 0x00, 0x00, 0x12, 
	// 	0x41, 0xF0, 0x80, 0x42, 0xA0, 0x36, 0x01, 0x40, 0x00
	// };

    // int payload_size = sizeof(sib1_payload);

    // printf("---  TEST DECODE SIB1 (STATIC ARRAY) ---\n");
    // printf("Payload Size: %d bytes\n", payload_size);
    // printf("-----------------------------------------------\n");

    // decode_and_print_sib1(sib1_payload, payload_size);

    // printf("-----------------------------------------------\n");
    // printf("--- end TEST ---\n");

    while(1)
    {       
		usleep(1000000);
//		printf(".");  
//        if (!(timeout % 60))  {
//			printf("Main Task[%d]\n",timeout);
//    	}
//        timeout++;


#if 0
		rpt_task++;
		if(rpt_task > 10)
			printf("rpt_task[%d]\n",rpt_task);

#endif
	}
	
    return 0;
}

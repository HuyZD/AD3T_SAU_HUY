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
#include "repeater.h"
#include "webSvUdp.h"
#include "config.h"
#include "afe.h"

#ifdef DEBUG
#define DPRINT(fmt, args...) printf(fmt,args)
//#define DPRINT(fmt, args...) printf("%s:%s:%d: "fmt, __FILE__, __FUNCTION__, __LINE__, args)
#else
#define DPRINT(fmt, args...)
#endif


extern void TopoThread(void);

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
	char  fpgaVer[16];

	init_fds();		
	printf("\n");  	

	// Config FPGA shared memory for access and control
	status = init_fpga_config_mem();
	status = init_fpga_mem();

    if (lmk_init() < 0)
        printf("LMK initialization failed\n");

    bringup_affe7920(CONFIG_AFE);

	init_repeater();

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
	/* Control DAU */
	init_common_dau ();

 	/* Web UI */
	init_webUdp();

	init_console();

    while(1)
    {       
		usleep(1000000);
#if 0
		rpt_task++;
		if(rpt_task > 10)
			printf("rpt_task[%d]\n",rpt_task);

#endif
	}
	
    return 0;
}

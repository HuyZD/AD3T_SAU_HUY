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
#include "sib1_decoder_util.h"
#include "plmn.h"

#ifdef DEBUG
#define DPRINT(fmt, args...) printf(fmt,args)
//#define DPRINT(fmt, args...) printf("%s:%s:%d: "fmt, __FILE__, __FUNCTION__, __LINE__, args)
#else
#define DPRINT(fmt, args...)
#endif


extern void TopoThread(void);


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


#define Max_Count 			10


int main()
{	
	int			status;
	
	printf("=== Initialization ===\r\n");
	
    /* Step 1 : Clock Initialization
     * designed by Van 
     */
    if (init_lmk() < 0)
        printf("LMK initialization failed\n");

	/* Step 1 : FPGA dedicated to AGS configuration
	 * FPGA Configuration with FPGA.bin which is dedicated to AGS
	 * Configure FPGA with a name with FPGA_AGS.bin
	 */
	//init_fpga("FPGA_AGS.bin");

	/* Config FPGA shared memory for access and control
	 * Virtual<->Physical
	 */
	status = init_fpga_config_mem();
	status = init_fpga_mem();

    /* init_afe()
     * AFE : Analog Front End
     */
    init_afe();

	// Step 2 : Creation of protocol() thread 
	int res = init_Uart();

	if (res == 0) {
		printf("UART init done successfully\r\n");
		TopoThread();
	}
	else {
		printf("UART init failed\r\n");
	}

	/* Control DAU */
	init_common_dau ();

 	/* Web UI */
	init_webUdp();


	init_console();

	/* Step 3 : Creation of IR Client 
	 * init_ir()
	 * Create ir_client() thread
	 * 
	 */
	//init_ir();

    /* Step 4 : initialization AGS
     * init_ags()
     */
	init_ags();

    /* Step 5 : initialization of ICS structure and configuration of FPGA dedicated to ICS
     * init_ics()
     */
	//init_ics();
	
    /* Step 6 : Creation of repeater() thread
     * init_repeater()
     */
	//init_repeater();

    /* Step 7 : Creation of plmn() thread
     * init_plmn()
     */
	init_plmn();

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

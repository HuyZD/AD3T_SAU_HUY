/*
*	FPGA.c
*/
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <linux/spi/spidev.h>
#include <sys/mman.h>

#include "config.h"
#include "repeater.h"
#include "genlib.h"
#include "stddefs.h"
#include "cli.h"
#include "psa.h"
#include "fpga.h"
#include "ics.h"
#include "plmn.h"

////RBLN
#define PROGRAM_B_PIN	64  /*T13, gpio2_0*/
#define INIT_B_PIN		60  /*U18, gpio1_28, KDDI */
#define DONE_PIN		65  /*V12, gpio2_1, AD3T */
#define FPGA_RESET_PIN	61  /*V6, gpio1_29, KDDI*/

uint    *FPGA_ADDR_V;
int		Memfpga_fd;
//#define SB0						0
//#define SB1						1
//#define SB2						2
//#define SB3						3
//#define DL						0
//#define UL						1
//static char *lte_name[4] = {"SB0","SB1","SB2","SB3"};

extern int 		api_initGpio(unsigned int port_num, unsigned int input);
extern int 		api_setGpio(unsigned int port_num, unsigned int val);
extern int 		api_getGpio(unsigned int port_num);
extern int 		api_freeGpio(unsigned int port_num);
extern int 		api_checkGpioFree(unsigned int port_num);

static struct fpga_config_struct config_dev;

struct fpga_config_struct *getConfigDev(void)
{
	return (&config_dev);
}

static void FPGA_RESET_HIGH(void)
{    
	api_initGpio(FPGA_RESET_PIN,1);
	api_setGpio(FPGA_RESET_PIN,1);
}

static void FPGA_RESET_LOW(void)
{    
	api_initGpio(FPGA_RESET_PIN,1);
	api_setGpio(FPGA_RESET_PIN,0);
}

int getFPGA_Done(void)
{
	return api_getGpio(DONE_PIN);
}

 
/*
 ************************************************
 * _configFpga Function:
 * fpga program(write) start api
 ************************************************
*/
static int configFpga(uint *buf, int size)
{
	struct fpga_config_struct	*pconfig;
	unsigned int		ioctl,i;
	unsigned short		*ptr = (unsigned short *)buf;
	unsigned short		cfg;
	int 				timeout;

	/* FPGA Address */
	pconfig = getConfigDev();


	FPGA_RESET_HIGH();

  	/* Set GPIO MUX Pin (prog_b, init_b, Done) */
	api_initGpio(PROGRAM_B_PIN,1);	// Output Mode
	usleep(100000);
	api_initGpio(INIT_B_PIN,0);		// Input Mode
	usleep(100000);
	api_initGpio(DONE_PIN,0);		// Input Mode

	/* Set Prog_b High */
	api_setGpio(PROGRAM_B_PIN,1);
	usleep(100000);
	/* Set Prog_b Low */
	api_setGpio(PROGRAM_B_PIN,0);

// 	timeout = INIT_LATENCY*1000;
	timeout = INIT_LATENCY*6;//60s
	while(timeout--) {
		usleep(10000);
		if(api_getGpio(INIT_B_PIN)==0) {
			printf("FPGA INIT_B Low!\n");
			break;
		}
	}	
	if (timeout < 0) {
		printf("timeout.. INIT_B did not low\n");
		return (-1);
	}

	usleep(1000000);
	api_setGpio(PROGRAM_B_PIN,1);

	timeout = INIT_LATENCY*6;//60s
	while(timeout--) {
		usleep(10000);
		if(api_getGpio(INIT_B_PIN)==1) {
			printf("FPGA INIT_B High!\n");
			break;
		}
	}	
	
	if (timeout < 0) {
		printf("timeout.. INIT_B did not high\n");
		return (-1);
	}
	
	printf("Programming xlnx fpga..\n");
	for (i=0;i<size/2;i++) {
		cfg = *(ptr+i);
		FPGA_outw(pconfig->config_reg_base,cfg);
	}
	
/* Clock the FPGA to finish the initialization */
/* Wait for INIT to go high */
//	timeout = INIT_LATENCY*1000;
	timeout = INIT_LATENCY*6;//60s

	printf("Waiting FPGA Done..\n");
	while (timeout--) {
		// usleep(10000);
		usleep(10);

		if (api_getGpio(DONE_PIN) == 1) {
			printf("### fpga Configuration success !! [FPGA_DONE = 1] ###\n");
			break;
		}
		FPGA_outw(pconfig->config_reg_base,0);
	}

	if (timeout < 0) {
		printf("timeout.. Done did not go high\n");
		//return (-1);
	}
	
	for (i=0;i<64;i++) {
		FPGA_outw(pconfig->config_reg_base,0);
	}

	printf("FPGA Reset... \n");
	FPGA_RESET_LOW();	
}
 
int	init_fpga(char *image_name)
{
	char		f_name[FPGA_PATH_LEN];
	FILE    	*pFile;
	uint32_t	*fpga_buf;
	uint32_t	f_size	= 0;
	char    	*f_buffer;

	sprintf(f_name,"/firmware/%s", image_name);
	pFile = fopen(f_name, "rb");

	if(pFile == NULL) {
		printf("FPGA File(%s) Open Error..\n", f_name);
    	return(-1);
	}

	fseek(pFile, 0, SEEK_END);
	f_size = ftell(pFile);
	rewind(pFile);
	printf("FPGA f_buffer Size = [0x%x]\n", f_size);

	f_buffer = (char *)malloc(sizeof(char)*f_size);
	if(f_buffer == NULL) {
		printf("FPGA f_buffer Malloc Error\n");
    	return(-1);
	}

	if(fread(f_buffer, 1, f_size, pFile) < 0) {
		printf("### FPGA f_buffer Fread Error ###\n");
    	return(-1);
	}
	else {								
		fpga_buf = (volatile uint32_t *)f_buffer;
		printf("### FPGA config... %s,%d ###\n",f_name,f_size);     
		configFpga((volatile uint32_t *)f_buffer, (int)f_size);
	}

	fclose(pFile);
	free(f_buffer);

    /*	FPGA Reset High->Low	*/
	FPGA_RESET_LOW();
	printf("FPGA configuration done!\n");
}
 

int init_fpga_config_mem(void)
{
	int			MemDev_fd;
	uint		PhyAddr,*FPGA_CONFIG_ADDR_V;
    struct		fpga_config_struct 	*pconfig;

	/* mmap CPLD */
	MemDev_fd = open("/dev/mem", O_RDWR | O_SYNC);
	if (MemDev_fd == -1) {
		printf("Can't open /dev/mem.\n");
		return -1;
	}

	PhyAddr = FPGA_CONFIG_BASE_ADDR;
	FPGA_CONFIG_ADDR_V = (unsigned int *)mmap( NULL, FPGA_CONFIG_ADDR_SIZE, PROT_WRITE | PROT_READ , MAP_SHARED, MemDev_fd, PhyAddr);

	printf("##### FPGA CONFIG Adrress PHY=[0x%08x], Virt=[0x%08x]\n", PhyAddr,FPGA_CONFIG_ADDR_V);
	if (FPGA_CONFIG_ADDR_V == (void *)-1){
		printf(" Device BASE mmap_icom_ctrl FAIL \n");
		FPGA_CONFIG_ADDR_V = 0;
		return -1;
	}
	else {
		msync((void *)FPGA_CONFIG_ADDR_V, FPGA_CONFIG_ADDR_SIZE, MS_SYNC);
	}

	/* FPGA Config Memory Mapping */
	pconfig = getConfigDev();
	pconfig->config_reg_base = (uint)FPGA_CONFIG_ADDR_V + 0x00000;
	pconfig->config_reg_size = 1;
}

int init_fpga_mem(void)
{
	uint				PhyAddr;
   	int					i;

    struct lte_struct 	*plte;
    struct psa_struct 	*ppsa;
//	struct jsd_struct 	*pjsd;
//	struct opt_struct 	*popt;
	struct plmn_struct 	*pplmn;
    struct psa_struct 	*pdev;

	unsigned int 		band;

	/* mmap FPGA */
	Memfpga_fd = open("/dev/mem", O_RDWR | O_SYNC);
	if (Memfpga_fd == -1) {
		printf("Can't open /dev/mem.\n");
		return -1;
	}
    
	PhyAddr = FPGA_BASE_ADDR;
	FPGA_ADDR_V = (unsigned int *)mmap( NULL, FPGA_ADDR_SIZE, PROT_WRITE | PROT_READ , MAP_SHARED, Memfpga_fd, PhyAddr);
	printf("##### FPGA DATA Adrress PHY=[0x%08x], Virt=[0x%08x]\n", PhyAddr,FPGA_ADDR_V);
	if (FPGA_ADDR_V == (void *)-1){
		printf(" Device FPGA_BASE mmap_icom_ctrl FAIL \n");
		FPGA_ADDR_V = 0;
		return -1;
	}
	else {
		msync((void *)FPGA_ADDR_V, FPGA_ADDR_SIZE, MS_SYNC);
	}

	/* Set FPGA Memory */
	plte = getLteDev(BAND0,SB0);
 	plte->lte_reg_base[DL] = (uint)FPGA_ADDR_V + 0x008000;
 	plte->lte_reg_base[UL] = (uint)FPGA_ADDR_V + 0x008100;
 	plte->lte_reg_size     = 128;
 	plte->lte_pwr_base[DL] = (uint)FPGA_ADDR_V + 0x008200;
 	plte->lte_pwr_base[UL] = (uint)FPGA_ADDR_V + 0x008240;
 	plte->lte_pwr_size     = 32;
 	plte->lte_nco_base 	   = (uint)FPGA_ADDR_V + 0x000000;
 	plte->lte_nco_size 	   = 2048;
	plte->coe_reg_base[DL] = (uint)FPGA_ADDR_V + 0x008060;
	plte->coe_reg_base[UL] = (uint)FPGA_ADDR_V + 0x008160;
	
	plte = getLteDev(BAND1,SB0);
 	plte->lte_reg_base[DL] = (uint)FPGA_ADDR_V + 0x048000;
 	plte->lte_reg_base[UL] = (uint)FPGA_ADDR_V + 0x048100;
 	plte->lte_reg_size 	   = 128;
 	plte->lte_pwr_base[DL] = (uint)FPGA_ADDR_V + 0x048200;
 	plte->lte_pwr_base[UL] = (uint)FPGA_ADDR_V + 0x048240;
 	plte->lte_pwr_size     = 32;
 	plte->lte_nco_base 	   = (uint)FPGA_ADDR_V + 0x040000;
 	plte->lte_nco_size 	   = 2048;
	plte->coe_reg_base[DL] = (uint)FPGA_ADDR_V + 0x048060;
	plte->coe_reg_base[UL] = (uint)FPGA_ADDR_V + 0x048160;

	plte = getLteDev(BAND2,SB0);
 	plte->lte_reg_base[DL] = (uint)FPGA_ADDR_V + 0x088000;
 	plte->lte_reg_base[UL] = (uint)FPGA_ADDR_V + 0x088100;
 	plte->lte_reg_size 	   = 128;
 	plte->lte_pwr_base[DL] = (uint)FPGA_ADDR_V + 0x088200;
 	plte->lte_pwr_base[UL] = (uint)FPGA_ADDR_V + 0x088240;
 	plte->lte_pwr_size     = 32;
 	plte->lte_nco_base 	   = (uint)FPGA_ADDR_V + 0x080000;
 	plte->lte_nco_size 	   = 2048;
	plte->coe_reg_base[DL] = (uint)FPGA_ADDR_V + 0x088060;
	plte->coe_reg_base[UL] = (uint)FPGA_ADDR_V + 0x088160;

	plte = getLteDev(BAND0, SB0);
 	plte->ics_reg_base = (uint)FPGA_ADDR_V + ICS_REG_BASE;
 	//plte->lte_reg_size = 64;

	pplmn = getPlmnDev();
	pplmn->plmn_reg_base = (unsigned int)FPGA_ADDR_V + 0x0C8000;
	pplmn->plmn_reg_size = 128;
 	pplmn->plmn_nco_base = (uint)FPGA_ADDR_V + 0x0C0000;
 	pplmn->plmn_nco_size = 2048;

	pdev = getPsaDev();
	pdev->psa_reg_base = (unsigned int)FPGA_ADDR_V + 0x3C0000;
	pdev->psa_reg_size = 32;
	pdev->psa_ram_base = pdev->psa_reg_base + 0x8000;
	pdev->psa_ram_size = 1024;



}

/* showRegInfo()
 * fpga
 */
static void showRegInfo(const char *desc[], unsigned int reg_base, unsigned int reg_size)
{
    int i;
	
    for (i=0;i<reg_size;i++) {
    	if (i%16 == 0) {
    		printf("0x%05X: ", (reg_base+i*2));
    	}

	    printf("%04x ", FPGA_inw(reg_base+i*2));

    	if (i%16 == 15) {
    		printf("\n");
    	}
    }
}




/* MNO*/


/* MNO*/

///////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////
char *FpgaHelp[] = {
    "fpga",
    "-[c:] -[v:] -[p:]",
    "",
    "Options:",
    "-c channel  specifiy fa 1 ~ 4",
    "-v value    specifiy value",
    "-p port     gpio port number",
    "",
    "Operations:",
    "argv[1] : fpga_file(tor_mdtu.rbf)",
    "argv[2] : prog",
    "NOTE: none",
    0
};

int 
Fpga(int argc, char *argv[])
{
    char	*arg1=0, *arg2=0, *arg3=0;
	int 	argv_3, argv_4;
    int 	opt; 
    int 	val			= 0;
    int 	rval		= 0;
	struct lte_struct 	*pdev;

	pdev = getLteDev(0,0);

    if (argc < 2) {
        printf("No arguments, exiting... use help\n");
		//title_Info();
        return(0);
    }

    while((opt=getopt(argc,argv,"v:c")) != -1) {
        switch (opt) {
            case 'c':					/* Port Number */
				printf("\n### Compressed Mode ###\r\n");				
                break;
            case 'v':
            	val = (int)strtoul(optarg,0,0);
                break;
            default:				
				//free_Memory(); //munmap
                return(0);
        }
    }

    arg1 = argv[optind];
    arg2 = argv[optind+1];  
    arg3 = argv[optind+2]; 

	if (!strcmp(arg1,"reg")) {
		showRegInfo(0, pdev->lte_reg_base[DL]+val, pdev->lte_reg_size);		
	}
	else if (!strcmp(arg1,"config")) {
		struct fpga_config_struct 	*pconfig;
		int i;
		int timeout;
		pconfig = getConfigDev();

		api_initGpio(PROGRAM_B_PIN,1);
		api_initGpio(INIT_B_PIN,0);
		api_initGpio(DONE_PIN,0);
				
		for(i=0; i<1000000000; i++) {
			if(i%2==0) {
				FPGA_outw(pconfig->config_reg_base,0xAAAA);
				// printf("Test FPGA Cofnig addr[0x%08x]:0xAAAA\n",pconfig->config_reg_base);
			} else {
				FPGA_outw(pconfig->config_reg_base,0x5555);
				//printf("Test FPGA Cofnig addr[0x%08x]:0x5555\n",pconfig->config_reg_base);
			}
		}
	}
	else if (!strcmp(arg1,"reset")) {
		if (argc == 3) {
			if ((strcmp(argv[2], "on") == 0) ) {
				FPGA_RESET_HIGH();
				printf("STATE = %s\r\n",api_getGpio(FPGA_RESET_PIN) == 1 ? "HIGH" : "LOW");
			}
			else if ((strcmp(argv[2], "off") == 0)) {
				FPGA_RESET_LOW();
				printf("STATE = %s\r\n",api_getGpio(FPGA_RESET_PIN) == 1 ? "HIGH" : "LOW");
			}
		}
	}
	else if (!strcmp(arg1, "write")) {
		struct fpga_config_struct *pconfig;
		unsigned int offset;
		unsigned int value;

		if (argc < 4) {
			printf("Usage: fpga write <offset> <value>\n");
			return -1;
		}

		pconfig = getConfigDev();

		offset = strtoul(argv[2], NULL, 0);
		value  = strtoul(argv[3], NULL, 0);

		FPGA_outw(pconfig->config_reg_base + offset, value);

		printf("FPGA WRITE: addr=0x%08x, value=0x%04x\n",
			pconfig->config_reg_base + offset,
			value & 0xFFFF);
	}
	else if (!strcmp(arg1, "read")) {
		struct fpga_config_struct *pconfig;
		unsigned int offset;
		unsigned int value;

		if (argc < 3) {
			printf("Usage: fpga read <offset>\n");
			return -1;
		}

		pconfig = getConfigDev();

		offset = strtoul(argv[2], NULL, 0);

		value = FPGA_inw(pconfig->config_reg_base + offset);

		printf("FPGA READ: addr=0x%08x, value=0x%04x\n",
			pconfig->config_reg_base + offset,
			value & 0xFFFF);
	}


    return(rval);
}

void getFpgaVerStr(char *buf)
{
	uint16_t			data_val;
	struct lte_struct 	*plte;

	plte = getLteDev(BAND0, SB0); 

	data_val = FPGA_inw(plte->ics_reg_base  + ICS_REG_VER);

	// Version has 3 parts:
	//      | 4 bytes | 4 bytes | 4 bytes |
	//  =>      x.x.x
	sprintf(buf, "%d.%d.%d", (data_val >> 8) & 0x0F, (data_val >> 4) & 0x0F, data_val & 0x0F);
	//printf("---- log version %s\r\n", buf);
}

void getFpgaVerInt(u8 buf[3])
{
	uint16_t data_val;
	struct lte_struct 	*plte;

	plte = getLteDev(BAND0, SB0);

	data_val = FPGA_inw(plte->ics_reg_base + ICS_REG_VER);

	// Version has 3 parts:
	//      | 4 bytes | 4 bytes | 4 bytes |
	//  =>      x.x.x
	buf[0] = (data_val >> 8) & 0x0F;
	buf[1] = (data_val >> 4) & 0x0F;
	buf[2] = data_val  & 0x0F;

	//printf("-- log 0x%x\r\n", data_val);
}
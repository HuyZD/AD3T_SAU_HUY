//#ifndef _TJ_MAIN_H
//#define _TJ_MAIN_H
#include <semaphore.h>
#include "stddefs.h"

#define 		ON					1
#define 		OFF					0

#define 		_mDELAY_TIME		10 //10ms
#define 		_uDELAY_TIME		(10*1000) //10ms

#define 		DAS_PHY_BASE_ADDR	0x09000000
#define 		DAS_PHY_ADDR_SIZE	(1024*1024) //0x200000  //2MByte

#define 		ADC_REG_BASE_ADDR	0x87000000 //0x080f0000
#define 		DAC_REG_BASE_ADDR	0x87000000 //0x080f0000

#define			ADC_BASE_OFFSET 	0x0100
#define			DAC_BASE_OFFSET 	0x0200
#define			FPGA_BASE_OFFSET 	0x0000

//challi_20180903
#define 		GPIO_LMK_CSN  		96
#define 		GPIO_LMK_SCK  		99
#define 		GPIO_LMK_SDIO 		100
#define 		GPIO_LMK_SDO 		111
#define 		GPIO_CPLD_RESET		79

#if CONFIG_DAS_HW_INIT_FPGA
#define 		INIT_LATENCY		1 //100

//uchar			fClockhand[] 		= { '|', '/', '-', '\\' };
static int 		fCompress 			= 0;
#endif	//  CONFIG_DAS_HW_INIT_FPGA


static	int		MemDev_fd 			= -1;
uint			PhyAddr;
uint			*VirtAddr;
uint			comVirtAddr;

#if CONFIG_DAS_MEMORY_TEST_DRIVING
static	int		mMemDev_fd = -1;
unsigned int	*mVirtAddr;

extern void 	api_memInit(unsigned int phy_addr);
extern void 	api_memDisp(unsigned int *addr, unsigned int offset);
extern void 	api_memWrite(unsigned int *addr, unsigned int value);
extern int 		free_mMemory(void);
#endif	// CONFIG_DAS_MEMORY_TEST_DRIVING

#if CONFIG_DAS_HW_INIT_GPIO
#define 		SYS_GPIO_DIR 		"/sys/class/gpio"

extern int 		api_initGpio(unsigned int port_num, unsigned int input);
extern int 		api_setGpio(unsigned int port_num, unsigned int val);
extern int 		api_getGpio(unsigned int port_num);
extern int 		api_freeGpio(unsigned int port_num);
extern int 		api_checkGpioFree(unsigned int port_num);//challi_20180903

#endif	//	CONFIG_DAS_HW_INIT_GPIO

#if CONFIG_DAS_HW_INIT_LMK04828
extern void 	init_lmk(int verbose);
extern void 	lmk_close(void);
#endif	//	CONFIG_DAS_HW_INIT_LMK04828

#if CONFIG_DAS_HW_INIT_ADC32J45
extern uint 	_DoneCheck(void);
extern void 	_WriteAdcDev(uchar id, uchar rw_type, uchar ad_type, ulong addr, uint writeval);
extern void 	_ReadAdcDev(uchar id, uchar rw_type, uchar ad_type, ulong addr);
#endif	//	CONFIG_DAS_HW_INIT_ADC32J45

#if CONFIG_DAS_HW_INIT_DAC37J84
extern void 	_WriteDacDev(uchar id, uchar rw_type, uchar da_type, ulong addr, uint writeval);
extern void 	_ReadDacDev(uchar id, uchar rw_type, uchar da_type, ulong addr);
#endif	//	CONFIG_DAS_HW_INIT_DAC37J84

#if CONFIG_DAS_HW_INIT_FPGA
extern void 	_FPGA_CCLK(uchar val);
extern void 	_FPGA_PROGB(uchar val);
extern void 	_FPGA_RESET(uchar val);
extern ushort 	_FPGA_INIT(void);
extern uint 	_FPGA_DONE(void);
extern uint 	_FPGA_INIT_DONE(void);

extern int 		_fpga_mem_clean(void);
extern void 	_fpga_init(void);
extern int 		_init_Fpga(void);
extern int 		_prog_Fpga(uint *buf,int size);
extern int 		config_Fpga(uint *buf, int size);

extern void 	_WriteFpgaDev(uchar data);
//extern void 	_WriteFpgaDev(uint data);
extern void 	_ReadFpgaDev(void);
#endif // CONFIG_DAS_HW_INIT_FPGA

extern void 	com_titleInfo(void);
extern int 		com_freeMemory(void);
extern int 		com_initGetVirt(void);


//extern void 	init_setDAS(void);
extern void 	com_initDAS(void);


extern void 	_FPGA_outl(uint p, uint d);
extern void 	_FPGA_outw(uint p, ushort d);
extern void 	_FPGA_outb(uint p, char d);
extern ulong 	_FPGA_inl(uint p);
extern uint 	_FPGA_inw(uint p); 
extern uchar 	_FPGA_inb(uint p);

extern int              conf_flag;
extern                  sem_t conf_sem;
extern struct timespec  ts;
extern pthread_mutex_t mutex;
extern pthread_cond_t thread_cond;



//#endif

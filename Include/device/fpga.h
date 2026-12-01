/* fpga.h  */
#ifndef __FPGA_H__
#define __FPGA_H__

#include "stddefs.h"

#define 		INIT_LATENCY		100 //100 //

#define 		FPGA_BASE_ADDR	0x08000000			//(CS0=>0x08000000), (CS1=>0x09000000), (CS2=>0x0A000000)
#define 		FPGA_ADDR_SIZE	(16*1024*1024) 		//0x100000  //16 MByte

//#define 		CPLD_BASE_ADDR	0x09000000
//#define 		CPLD_ADDR_SIZE	(16*1024*1024) 		//0x100000  //16 MByte

#define 		FPGA_CONFIG_BASE_ADDR	0x0A000000
#define 		FPGA_CONFIG_ADDR_SIZE	(1*1024*1024) 		//0x100000  //16 MByte

struct fpga_config_struct {
    unsigned int    config_reg_base;
    unsigned int    config_reg_size;
};
inline static unsigned long FPGA_inl(unsigned int p)
{
    unsigned char *__p = (unsigned char *)p;
    unsigned long __r = 0;
    
    __r = *( unsigned char *)(__p+3);
    __r <<= 8;
    __r |= *( unsigned char *)(__p+2);
    __r <<= 8;
    __r |= *( unsigned char *)(__p+1);
    __r <<= 8;
    __r |= *( unsigned char *)(__p);
    
    return (__r); 
}

inline static unsigned int FPGA_inw(unsigned int p) 
{
    //unsigned int __r = 0;
    
    //__r |= (*(volatile unsigned char *)(p) << 0);
    //__r |= (*(volatile unsigned char *)(p+1) << 8);
    
    return *(volatile unsigned short *)(p);
    //return (unsigned int)(__r); 
}

inline static unsigned char FPGA_inb(unsigned int p)
{
    return *(volatile unsigned char *)(p);
}

inline static void FPGA_outl(unsigned int r, unsigned int d)
{
    //unsigned long __d = d;
    //
    //*((volatile unsigned char *)(r)) = __d & 0xff; 
    //__d >>= 8;
    //*((volatile unsigned char *)(r+1)) = __d & 0xff;
    //__d >>= 8;
    //*((volatile unsigned char *)(r+2)) = __d & 0xff;
    //__d >>= 8;
    //*((volatile unsigned char *)(r+3)) = __d & 0xff;
	*((unsigned int *)((r)&~3)) = d;
}

inline static void FPGA_outw(unsigned int r, unsigned short d)
{
	//*((volatile unsigned char *)(r)) = d & 0xff;
	//*((volatile unsigned char *)(r+1)) = (d >> 8) & 0xff;
	//*((volatile unsigned short *)(r)) = d;
	//*((unsigned short *)(r)) = d;
	*((unsigned short *)((r)&~1)) = d;
}

inline static void FPGA_outb(int r, unsigned char d)   
{
	unsigned short __d = (unsigned char)(d);
	unsigned short __w = FPGA_inw((r)&~1);
	__w &= ((r)&1) ? 0x00FF : 0xFF00;
	__w |= ((r)&1) ? __d<<8 : __d;
	FPGA_outw((r)&~1, __w);
}


#endif



#if 1
#define ICS_REG_BASE	0x000C0000
#define ICS_REG_SIZE	0x100000

#define ICS_REG_VER     0x0   // Register for FPGA version 

#define A_REG0			0x00
#define A_REG1			0x04
#define A_REG2			0x08
#define A_REG3			0x0C
#define A_REG4			0x10
#define A_REG5			0x14
#define A_REG6			0x18
#define A_REG7			0x1C

#define B_REG0			0x20
#define B_REG1			0x24
#define B_REG2			0x28
#define B_REG3			0x2C
#define B_REG4			0x30
#define B_REG5			0x34
#define B_REG6			0x38
#define B_REG7			0x3C

#define ADC_INIT		0x00010000
#define ADC_DONE		0x00020000
#define CLK_INIT		0x00100000
#define CLK_DONE		0x00200000

#define DAC_MASK_SYNC	0x00001000
#define DAC_MASK_TXEN	0x00002000
#define DAC_MASK_RSTB	0x01000000
#define DAC_MASK_SLEEP	0x04000000
#define DAC_MASK_ALARM	0x08000000

#define ON				1
#define OFF				0

extern int FPGA_DONE(void);

void getFpgaVerInt(u8 buf[3]);

/* 
    Length of FPGA file name include path like
    /firmware/top_AD3T_AFE_US.bin
*/
#define FPGA_PATH_LEN               64

#define FPGA_IMAGE_NAME             "top_AD3T_AFE_US.bin"
#define FPGA_IMAGE_AGS              "top_AD3T_AGS.bin"

/*
    Load FPGA with name image_name, this image file has to be located at /firwmare
    folder.
    After loading FPGA will automatically run
*/
int init_fpga(char *image_name);

#endif

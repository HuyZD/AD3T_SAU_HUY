#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/stat.h>

#include <math.h>
#include "config.h"
#include "genlib.h"
#include "repeater.h"
#include "tbl.h"
#include "fpga.h"
#include "psa.h"







// static pthread_mutex_t mutex_lock;
// static char *bandType[3] = {"800M","1.7G","2.1G"};
// static char *pathType[2] = {"DL","UL"};


// static unsigned int readPsa(unsigned int address )
// {
// 	int 				i;
// 	char 				idx;
// 	static 	uchar		pre=255;
//     struct psa_struct 	*ppsa;
// 	unsigned int 		ctrl;
	
// 	printf(" att band %d path %d att =%d\r\n", band, path, att);

// //	if (pre == att) {
// //		return;
// //	}
// 	pre = att;

//     ppsa = getPsaDev();
	
// 	/* idx
// 	 * 0 : 800M DL
// 	 * 1 : 800M UL
// 	 * 2 : 1.7G DL
// 	 * 3 : 1.7G UL
// 	 * 4 : 2.1G DL
// 	 * 5 : 2.1G UL
// 	 */
// 	idx = band*2+path;
	
// //	pthread_mutex_lock(&mutex_lock);
// //	pthread_mutex_unlock(&mutex_lock);

// 	printf(" att 2\r\n");

// 	FPGA_outw(ppsa->psa_reg_base + ATT_DIN, att);
// 	printf(" att 3\r\n");
// 	ctrl = FPGA_inw(ppsa->psa_reg_base + ATT_CTL);
// 	printf(" att 4\r\n");
// 	ctrl &= ~ATT_SEL;
// 	ctrl |= (idx << 12);
// 	ctrl |= ATT_INIT;
// 	FPGA_outw(ppsa->psa_reg_base + ATT_CTL, ctrl);
// 	for (i=0;i<16;i++) {
// 		ctrl = FPGA_inw(ppsa->psa_reg_base + ATT_CTL);
// 		if (ctrl & ATT_DONE) {
// 			break;
// 		}
// 	}
// 	ctrl &= ~ATT_INIT;
// 	FPGA_outw(ppsa->psa_reg_base + ATT_CTL, ctrl);
// 	if (i == 16) {
// 		printf("ATT Write Failed\n");
// 		return (-1);
// 	}

// 	return (0);
// }






/*
	Convert the last 5 bit to binary
*/
char* conv_addr(uint32_t value)
{
	static char str[6];
	int index = 4;
	
    while (index >= 0)
	{
        str[4 - index] = ((value >> index) & 1) == 1?'1':'0';
		
		index--;
	}

	str[6] = '\0';

	return str;
}

/*
	Convert the last 16 bit to binary
*/
char* conv_val(uint32_t value)
{
	static char str[17];
	int index = 15;
	
    while (index >= 0)
	{
        str[15 - index] = ((value >> index) & 1) == 1?'1':'0';
		
		index--;
	}

	str[16] = '\0';

	return str;
}

///////////////////////////////////////////////////////////////////////////////////////////
char *PsaRegHelp[] = {
	"PsaReg",
	"",
    "get <addr>",
	"getall <addr>",
    "set <addr> <value>",
	"conf => config fpga",
    0
};


int PsaReg(int argc, char *argv[])
{
    char 					*op;
	struct psa_struct 		*ppsa;
	unsigned int			addr_offset;
	unsigned int			val;
	
	//printf("psreg 3\r\n");

	// if (argc < 3) {
    //     printf("No arguments, exiting... use help\n");
    //     return (1);
    // }

    ppsa = getPsaDev();

    op = argv[1];
	addr_offset = strtol(argv[2], NULL, 0);

	if (strcmp(op, "get") == 0)
	{
		// Get register address
		val = FPGA_inw(ppsa->psa_reg_base + addr_offset);
		printf("psareg get addr offset=0x%x [%s] => val = 0x%x [%s]\r\n",  addr_offset, conv_addr(addr_offset), val, conv_val(val));
	}
	else if (strcmp(op, "getall") == 0)
	{
		// Get register address endless
		while (true)
		{
			val = FPGA_inw(ppsa->psa_reg_base + addr_offset);
			printf("psareg get addr offset=0x%x [%s] => val = 0x%x [%s]\r\n",  addr_offset, conv_addr(addr_offset), val, conv_val(val));
		}
	}
	else if (strcmp(op, "conf") == 0)
	{
		printf("Start to configure FPGA ...\r\n");
		init_fpga(FPGA_IMAGE_NAME);
	}
	else if (strcmp(op, "set") == 0)
	{
		if (argc < 4) 
		{
			printf("Missing addr value\r\n");
        	return (1);
		}

		// Set register
		val = strtol(argv[3], NULL, 0);
		FPGA_outw(ppsa->psa_reg_base + addr_offset, val);
		printf("psareg set addr offset=0x%x [%s] => val = 0x%x [%s]\r\n",  addr_offset, conv_addr(addr_offset), val, conv_val(val));

	}
	else
	{
		printf("Invalid operation %s\r\n", op);
        return (1);
	}
	
	return (0);
}




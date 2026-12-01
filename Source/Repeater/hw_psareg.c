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




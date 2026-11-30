#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <math.h>
#include "genlib.h"
#include "stddefs.h"
#include "fpga.h"
//#include "ics.h"
#include "ics.h"
//#include <includes.h>
//#include "monlib.h"
//#include "tfs.h"

#define TAPS 			30

#define DL						0
#define UL						1

static short flat[2][31];// = {
//{
//       -9,    -62,    -18,     -4,     38,    219,     34,    301,     19,
//     -449,   -181,   -788,     24,    350,     87,  17237,     87,    350,
//       24,   -788,   -181,   -449,     19,    301,     34,    219,     38,
//       -4,    -18,    -62,     -9
//},
//{
//       -2,     -8,    -19,    -10,      7,     40,    -16,    178,     22,
//     -152,   -126,   -417,    -10,     45,   -104,  16445,   -104,     45,
//      -10,   -417,   -126,   -152,     22,    178,    -16,     40,      7,
//      -10,    -19,     -8,     -2
//},
//{   -33,   -83,   -44,    15,   102,   344,   106,   414,    13, -1069,  -493, -1691,   -43,   569,   166, 32767,   166,   569,   -43, -1691,  -493, -1069,    13,   414,   106,   344,   102,    15,   -44,   -83,   -33},
//{   -33,   -83,   -44,    15,   102,   344,   106,   414,    13, -1069,  -493, -1691,   -43,   569,   166, 32767,   166,   569,   -43, -1691,  -493, -1069,    13,   414,   106,   344,   102,    15,   -44,   -83,   -33},
//};

static void COEF_WE(uchar path)
{
    unsigned int ioaddr;
    unsigned int iodata;

    ioaddr = 0x6c078000 + 0x8;
	iodata = FPGA_inw(ioaddr);
	iodata = (path==DL) ? (iodata |  0x0010):(iodata |  0x0020);
    FPGA_outw(ioaddr, iodata);
	iodata = (path==DL) ? (iodata & ~0x0010):(iodata & ~0x0020);
    FPGA_outw(ioaddr, iodata);
}
static void COEF_LD(uchar path)
{
    unsigned int ioaddr;
    unsigned int iodata;

    ioaddr = 0x6c078000 + 0x8;
	iodata = FPGA_inw(ioaddr);
	iodata = (path==DL) ? (iodata |  0x0014):(iodata |  0x0028);
    FPGA_outw(ioaddr, iodata);
	iodata = (path==DL) ? (iodata & ~0x0014):(iodata & ~0x0028);
    FPGA_outw(ioaddr, iodata);
}
static void COEF_UP(uchar path)
{
    unsigned int ioaddr;
    unsigned int iodata;

    ioaddr = 0x6c078000 + 0x8;
	iodata = FPGA_inw(ioaddr);
	iodata = (path==DL) ? (iodata |  0x0001):(iodata |  0x0002);
    FPGA_outw(ioaddr, iodata);
	iodata = (path==DL) ? (iodata & ~0x0001):(iodata & ~0x0002);
    FPGA_outw(ioaddr, iodata);
}

int loadEQCoef(char *file, short *coef, int verbose)
{

//#if INCLUDE_LINUX_TMP
#if INCLUDE_LINUX_TMP

	int 	tfd;
    int 	len,k=0;
	char	buff[128];
	char	str[16];
	
	tfd = mon_tfsopen(file,TFS_RDONLY,0);
	if (tfd < 0) {
		//printf("%s: %s\n",file,(char *)mon_tfsctrl(TFS_ERRMSG,tfd,0));
		return(-1);
	}		
	while((len = mon_tfsgetline(tfd, buff, 128)) > 0) {
		//printf("len=%d\n",len);
		coef[k] = (int)strtoul(buff,0,0);
		//printf("%5d\n",coef[k]);
		k++;
	}
	mon_tfsclose(tfd, 0);

#endif
//#endif INCLUDE_LINUX_TMP

	return (0);
}

int init_eq(void)
{
	int		path,i;
	
	if (loadEQCoef("eq_fir_dl", &flat[DL][0],0) < 0) {
		if (loadEQCoef("//256-1/eq_fir_dl", &flat[DL][0],0) < 0) {
			printf("DL E.Q Coef File Not exist!!\n");
			return 0;
		}
	}
	if (loadEQCoef("eq_fir_ul", &flat[UL][0],0) < 0) {
		if (loadEQCoef("//256-1/eq_fir_ul", &flat[UL][0],0) < 0) {
			printf("UL E.Q Coef File Not exist!!\n");
			return 0;
		}
	}

    for(i=0;i<=TAPS/2;i++) {
    	FPGA_outw(0x6c078000 + (6<<1), (int)flat[DL][i]);
    	if (i==TAPS/2) {
    		COEF_LD(DL);
    	}
    	else {
    		COEF_WE(DL);
    	}
    }
    COEF_UP(DL);
 
    for(i=0;i<=TAPS/2;i++) {
    	FPGA_outw(0x6c078000 + (7<<1), (int)flat[UL][i]);
    	if (i==TAPS/2) {
    		COEF_LD(UL);
    	}
    	else {
    		COEF_WE(UL);
    	}
    }
    COEF_UP(UL);
	return 1;
}

char *EqHelp[] = {
    "Fir",
    "-[c:] -[v:] -[p:]",
    "",
    "Options:",
    "-a address  specifiy register address 0~?? ",
    "-v value    specifiy value",
    "-p path     fwd or rvs path",
    "",
    "Operations:",
    "ics init",
    "ics reg",
    "",
    "NOTE: none",
    0
};


int 
Eq(int argc, char *argv[])
{
    char 				*arg1,*arg2;
    int 				opt;
    int 				rval=0;
	int 				val=0,path=0;
    int 				i;

    if (argc < 2) {
        printf("No arguments, exiting... use help\n");
        return(0);
    }

    while((opt=getopt(argc,argv,"p:v:du")) != -1) {
        switch (opt) {
            case 'p':
            	path = (int)strtoul(optarg,0,0);
                break;
            case 'd':
            	path = DL;
                break;
            case 'u':
            	path = UL;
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
    	for(i=0;i<=TAPS/2;i++) {
    		if (i==TAPS/2) {
    			FPGA_outw(0x6c078000 + (6<<1), 32767);
    			COEF_LD(path);
    		}
    		else {
    			FPGA_outw(0x6c078000 + (6<<1), 0);
    			COEF_WE(path);
    		}
    	}
    	COEF_UP(path);
	}
    else if (strcmp(arg1, "coef") == 0) {
    	for(i=0;i<=TAPS/2;i++) {
    		FPGA_outw(0x6c078000 + (6<<1), (int)flat[DL][i]);
    		if (i==TAPS/2) {
    			COEF_LD(DL);
    		}
    		else {
    			COEF_WE(DL);
    		}
    	}
    	COEF_UP(DL);
    	for(i=0;i<=TAPS/2;i++) {
    		FPGA_outw(0x6c078000 + (7<<1), (int)flat[UL][i]);
    		if (i==TAPS/2) {
    			COEF_LD(UL);
    		}
    		else {
    			COEF_WE(UL);
    		}
    	}
    	COEF_UP(UL);
	}
	else if (strcmp(arg1, "load") == 0) {
		if (loadEQCoef("eq_fir_dl", &flat[DL][0],0) < 0) {
			if (loadEQCoef("//256-1/eq_fir_dl", &flat[DL][0],0) < 0) {
				printf("E.Q Init Error.. DL E.Q Coefficient File Not exist!!\n");
			}
		}
		if (loadEQCoef("eq_fir_ul", &flat[UL][0],0) < 0) {
			if (loadEQCoef("//256-1/eq_fir_ul", &flat[UL][0],0) < 0) {
				printf("E.Q Init Error.. UL E.Q Coefficient File Not exist!!\n");
			}
		}
		for (i=0;i<=TAPS;i++) {
			printf("%5d",flat[DL][i]);
			if (i==TAPS)
				printf("\n");
			else
				printf(",");
		}
		for (i=0;i<=TAPS;i++) {
			printf("%5d",flat[UL][i]);
			if (i==TAPS)
				printf("\n");
			else
				printf(",");
		}
	}
    return(rval);
}

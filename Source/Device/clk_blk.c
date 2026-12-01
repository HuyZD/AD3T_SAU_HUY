
// #include "common.h"
#include "genlib.h"
#include "config.h"
#include "stddefs.h"
#include "fpga.h"
#include "cli.h"
#include "clk_blk.h"
#include "lmk0490x.h"
#include "repeater.h"

#define	NUM_CLK			1	// Always be 1

static int CurrentDev = 0;
static char *ClkName[NUM_CLK] = {"LMK04906"};

struct clk_struct clk[NUM_CLK];
	
struct clk_struct *getClkDev(void)
{
	return (&clk[0]);
}

void init_clk(void) 
{
	int i;
	
	for (i=0;i<NUM_CLK;i++) {
		clk[i].clk_name = ClkName[i];
		clk[i].clk_id = i;

		init_lmk0490x(&clk[i]);
	}
};
                                                          
char *ClkHelp[] = {                                                       
	"CLK ",
	"[application_info]",
	0,                                                                    
};                                                                            
int
Clk(int argc, char *argv[])
{                                                                             
    char 			*arg1;
    //char			*arg2;
    int 			opt;
	//int 			val=0;
	
    while((opt=getopt(argc,argv,"v:")) != -1) {
        switch (opt) {
            //case 'v':
            //	val = (int)strtoul(optarg,0,0);
            //    break;
            default:
                return(0);
        }
    }

    arg1 = argv[optind];
    //arg2 = argv[optind+1];

    if (!strcmp(arg1,"init")) {
		init_clk();
	}
    else if (!strcmp(arg1,"reg")) {
		clk[0].showRegInfo(&clk[0]);
	}
	//else {
    //	struct fpga_struct 	*pdev;
	//	int 				locked;
	//	int					band,sb;
	//	
	//	locked = isPllLocked();
    //
   	//	for (band=0;band<2;band++) {
    //		pdev = getFpgaDev(band);
    //		for (sb=0;sb<2;sb++) {
	//			if (isBandAlive(pdev,sb)) {
	//				printf("%s PLL is %s\n",pdev->band_info[sb].band,(locked&0x1)? "Locked":"UnLocked");
	//				break;
	//			}
	//		}
	//	}
	//}

    return(CMD_SUCCESS);
}

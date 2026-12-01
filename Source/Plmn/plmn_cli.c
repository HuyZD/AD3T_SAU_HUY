// #include "FreeRTOS.h"
// #include <semphr.h>
// #include "task.h"
// #include "queue.h"
// #include "task_config.h"
// #include "timers.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//#include <termios.h>
//#include <unistd.h>
//#include <fcntl.h>
//#include <sys/termios.h>

//#include "sleep.h"
//#include "genlib.h"
// #include "adi_hal.h"
// #include "no_os_spi.h"
// #include "no_os_error.h"
// #include "no_os_delay.h"
// #include "parameters.h"
// #include "no_os_util.h"
// #include "axi_dac_core.h"
// #include "axi_adc_core.h"
// #include "axi_dmac.h"
// #include "axi_adxcvr.h"
// #include "no_os_gpio.h"
// #include "xilinx_gpio.h"
// #include "headless.h"
// #ifndef ALTERA_PLATFORM
// #include "xil_cache.h"
// #include "xilinx_gpio.h"
// #include "xilinx_spi.h"
// #else
// #include "altera_spi.h"
// #include "altera_gpio.h"
// #endif
// #include "talise.h"
// #include "talise_config.h"
// #include "app_config.h"
// #include "app_clocking.h"
// #include "app_jesd.h"
// #include "app_transceiver.h"
// #include "app_talise.h"
// #include "ad9528.h"
// #include "xdma.h"


#include "plmn.h"
#include "fpga.h"
#include "lte_sib1_parsing.h"

int current_band_idx;
//static taliseDevice_t tal[TALISE_DEVICE_ID_MAX];

#define	VERBOSE_ALL		0xFFFF
#define	VERBOSE_ALC		0x0001
#define	VERBOSE_ATT		0x0004
#define PLMN_4G_BAND_LTE_SEL	0x04C

//static char *onoff[2] = {"On","Off"};
//static char *band_name[3] = {"800M","1.7G","2.1G"};
//static char *fir_bw[4] = {"5M","10M","15M","20M"};

int pss_cell_not_found = 0;
int sss_cell_not_found = 0;
int num_4g_pss_success = 0;
int num_4g_sss_success = 0;
int num_4g_pci_success = 0;
int num_4g_mib_success = 0;
int num_4g_dci_success = 0;
int num_4g_sib1_success = 0;

int num_5g_pss_success = 0;
int num_5g_sss_success = 0;
int num_5g_pci_success = 0;
int num_5g_mib_success = 0;
int num_5g_dci_success = 0;
int num_5g_sib1_success = 0;

int freqCenter1 = 0;
extern int nrFreqOffset;
//int freqCenter;

char *PlmnHelp[] = {
        "PLMN command set",
        "[commandname]",
        "Options:",
		" 4g              run PLMN SIB1 demod for 4G only    CLI: plmn 4g",
		" 5g              run PLMN SIB1 demod for 5G only    CLI: plmn 5g",
		" lteband set 	  select band for PLMN 4G Demodulation (band idex 0 -> 3)",
		"         	      - CLI:  plmn lteband set 0   --> select LTE band 2.1G",
		"         	      - CLI:  plmn lteband set 1   --> select LTE band 1.9G",
		"         	      - CLI:  plmn lteband set 2   --> select LTE band 800M",
		"         	      - CLI:  plmn lteband set 3   --> select LTE band 700M",
		" nrband set 	  select band for PLMN 5G Demodulation (band idex 0 -> 1)",
		"         	      - CLI:  plmn nrband set 0   --> select NR band 2.1G",
		"         	      - CLI:  plmn nrband set 1   --> select NR band 1.9G",

//		" view <band_index>  show PLMN decode parameters of band index (1-10) ",
        0,
};




int Plmn(int argc, char *argv[])
{
    char *arg1,*arg2;
    int opt;
    int rval=0, index = 0;
	int val=0,band=0;
	int optind;		// Add basic from Hau
	char    *optarg;	// Add basic from Hau
//    unsigned int ioaddr;
//    unsigned int iodata;

	struct plmn_struct *pdev;
	pdev->plmn_reg_base = 0x86038000;

//	int ival,fval;
//	char buf[32];

//	pdev = getPlmnDev();

    if (argc < 2) {
        printf("No arguments, exiting... use help\n");
        return(0);
    }

	optind = 1;

    while((opt=getopt(argc,argv,"v:b:c:du")) != -1) {
        switch (opt) {
            case 'v':
            	val = (int)strtoul(optarg,0,0);
                break;
            case 'b':
            	band = (int)strtoul(optarg,0,0);
                break;
            default:
                return(0);
        }
    }

    arg1 = argv[optind];
    arg2 = argv[optind+1];

    if (arg1==NULL) {
        printf("No arguments, exiting... use help!\n");
//        return ;
    }

	if (strcmp(arg1, "init") == 0)
	{
//		init_plmn();
//		bandflag = 0;
	}

	if (strcmp(arg1, "info") == 0)
	{
		getDataAllRegister(pdev);
	}
//	else if(strcmp(arg1, "reg")== 0) {
//		showRegInfo(0/*reg_desc*/,pdev->plmn_reg_base,pdev->plmn_reg_size);
//	}
//	else if (strcmp(arg1, "on") == 0) {
//   	    setPlmnOnOff(pdev,1);
//    }
//	else if (strcmp(arg1, "off") == 0) {
//   	    setPlmnOnOff(pdev,0);
//    }
    else if (strcmp(arg1, "lteband") == 0)
    {
      	if (arg2 && strcmp(arg2, "set") == 0)
      	{
			int tmpdev;
			unsigned short lte_band_sel = 0;
			if (argc == 4) {
				tmpdev = atoi(argv[3]);
				if (tmpdev < 4) {
					lte_band_sel = (unsigned short)tmpdev;
					setPlmn4gBandLTE(pdev,lte_band_sel);
				}
				if (lte_band_sel == 0)
				{
					printf("Selected Band 2.1G for LTE PLMN Demodulation ...\n");
				}
				else if(lte_band_sel == 1)
				{
					printf("Selected Band 1.9G for LTE PLMN Demodulation ...\n");
				}
				else if(lte_band_sel == 2)
				{
					printf("Selected Band 800M for LTE PLMN Demodulation ...\n");
				}
				else if(lte_band_sel == 3)
				{
					printf("Selected Band 700M for LTE PLMN Demodulation ...\n");
				}
			}
			else {
				 printf("LTE Band select NOT valid!!! Valid value 1-4. \n");
			}
      	}
	}

    else if (strcmp(arg1, "nrband") == 0)
    {
      	if (arg2 && strcmp(arg2, "set") == 0)
      	{
			int nr_tmpdev;
			unsigned short nr_band_sel = 0;
			if (argc == 4)
			{
				nr_tmpdev = atoi(argv[3]);
				if (nr_tmpdev < 4)
				{
					nr_band_sel = (unsigned short)nr_tmpdev;
					setPlmn5gBandNR(pdev,nr_band_sel);
				}
				if (nr_band_sel == 0)
				{
					printf("Selected Band 2.1G for NR PLMN Demodulation ...\n");
				}
				else if(nr_band_sel == 1)
				{
					printf("Selected Band 1.9G for NR PLMN Demodulation ...\n");
				}
				else if(nr_band_sel == 2)
				{
					printf("Selected Band 800M for NR PLMN Demodulation ...\n");
				}
				else if(nr_band_sel == 3)
				{
					printf("Selected Band 700M for NR PLMN Demodulation ...\n");
				}
			}
			else
			{
				 printf("NR Band select NOT valid!!! Valid value 1-4. \n");
			}
      	}
	}

	else if (strcmp(arg1, "lteSearch") == 0)
	{
		if (arg2 && strcmp(arg2, "set") == 0){
			int lteFreqOffset;
//			lteFreqOffset = val;
			lteFreqOffset = atoi(argv[3]);
			setPlmn4gFreqShift(pdev,lteFreqOffset);
			printf("BandFrequencyCenter: %d [kHz] \n", freqCenter1);
			printf("LTE Frequency Offset searching: %d [kHz] \n",lteFreqOffset);
			printf("LTE Frequency Center currently: %d [kHz] \n",(int)(freqCenter1-lteFreqOffset));
		}
		else if (arg2 && strcmp(arg2, "get") == 0){
			int lteFreqOff;
//			lteFreqOffset = val;
			lteFreqOff = getPlmn4gFreqShift(pdev);
//			printf("BandFrequencyCenter: %d [kHz] \n", freqCenter1);
			printf("LTE Frequency Offset searching read: %d [kHz] \n",lteFreqOff);
		}
	}


	else if (strcmp(arg1, "nrSearch") == 0)
	{
		if (arg2 && strcmp(arg2, "set") == 0){
//			nrFreqOffset = val;
			nrFreqOffset = atoi(argv[3]);
			setPlmn5gFreqShift(pdev,nrFreqOffset);
			printf("NR Frequency Offset searching: %d [kHz] \n",nrFreqOffset);
			printf("NR Frequency Center currently: %d [kHz] \n",(int)(freqCenter1-nrFreqOffset));
		}
	}



//    else if (strcmp(arg1, "fir") == 0) {
//		if (arg2 && strcmp(arg2, "set") == 0) {
//			pdev->fir_sel = (short)val;
//			setPlmnFirSel(pdev,val);
//		}
//		showFirInfo(pdev);
//	}
//    else if (strcmp(arg1, "fc") == 0) {
//		static int step = 100;
//		if (arg2 && strcmp(arg2, "set") == 0) {
//			pdev->fc = val;
//			setPlmnFreqCenter(pdev, pdev->fc);
//		}
//		else if (arg2 && strcmp(arg2, "+") == 0) {
//			pdev->fc += step;
//			setPlmnFreqCenter(pdev, pdev->fc);
//		}
//		else if (arg2 && strcmp(arg2, "-") == 0) {
//			pdev->fc -= step;
//			setPlmnFreqCenter(pdev, pdev->fc);
//		}
//		else if (arg2 && strcmp(arg2, "step") == 0) {
//			step = val;
//		}
//		else if (arg2 && strcmp(arg2, "ram") == 0) {
//    		int	i, ram_base, ram_size;
//
//    		ram_base = pdev->plmn_nco_base;
//    		ram_size = pdev->plmn_nco_size;
//    		for (i=0;i<2048;i++) {
//    			if (i%8 == 0) {
//    				printf("0x%08X: ", (ram_base+i*4));
//    			}
//
//			    printf("%08x ", FPGA_inl(ram_base+i*4));
//
//    			if (i%8 == 7) {
//    				printf("\n");
//    			}
//    		}
//		}
//		printf("fco : [%d][%d]\n",step,pdev->fc);
//	}
//    else if (strcmp(arg1, "att") == 0) {
//		if (arg2 && strcmp(arg2, "set") == 0) {
//			pdev->att_gain[band] = (short)val;
//			setPlmnAttGain(pdev,band,val);
//		}
//		else if (arg2 && strcmp(arg2, "all") == 0) {
//			pdev->att_gain[BAND0] = (short)val;
//			setPlmnAttGain(pdev,BAND0,pdev->att_gain[BAND0]);
//			pdev->att_gain[BAND1] = (short)val;
//			setPlmnAttGain(pdev,BAND1,pdev->att_gain[BAND1]);
//			pdev->att_gain[BAND2] = (short)val;
//			setPlmnAttGain(pdev,BAND2,pdev->att_gain[BAND2]);
//		}
//		showGainInfo(pdev,VERBOSE_ATT);
//    }
//    else if (strcmp(arg1, "alc") == 0) {
//		if (arg2 && strcmp(arg2, "on") == 0) {
//			pdev->alc_onoff = 1;
//			setPlmnAlcOnOff(pdev,pdev->alc_onoff);
//		}
//		else if (arg2 && strcmp(arg2, "off") == 0) {
//			pdev->alc_onoff = 0;
//			setPlmnAlcOnOff(pdev,pdev->alc_onoff);
//		}
//		else if (arg2 && strcmp(arg2, "set") == 0) {
//			pdev->alc_setp = (short)val;
//			setPlmnAlcSetp(pdev,val);
//		}
//		showGainInfo(pdev,VERBOSE_ALC);
//	}
//	else if(strcmp(arg1, "info")== 0) {
//		printf("DFE Information..!!\n");
//		showBandInfo(pdev);
//		showFirInfo(pdev);
//		showGainInfo(pdev,VERBOSE_ALL);
//		printf("PLMN Information..!!\n");
//	}
//	else if(strcmp(arg1, "4gAuto")== 0) {
//		flagPLMNDecodeAutomatic = 1;
//		printf("4G PLMN Decode Automatic Mode..!!\n");
//	}
//	else if(strcmp(arg1, "4gManual")== 0) {
//		flagPLMNDecodeAutomatic = 0;
//		printf("4G PLMN Decode Manually Mode..!!\n");
//	}
//	else if(strcmp(arg1, "log")== 0) {
//		PLMN_LOG_DEBGUG = val;
//		printf("PLMN Decode Log Mode: %d!!\n",val);
//	}
	else if(strcmp(arg1, "4g")== 0) {
		printf("4G PLMN Information..!!\n");
		// show4gPlmnInfo(pdev,VERBOSE_ALL);
		// runPlmn4gCellsearch(pdev,0);
//		printf("Decode SIB1 for CellId[%d]..!!\n",val);
		 //val: CellId, cli: plmn -v 368 4g


		/****** loop test for counter detected *****/
//		numCellDetected = 0;
//		for(index = 0; index < 100; index++)
		{
			sleep(0.1);
			runPlmn4gSIB1(pdev,current_band_idx);
		}

//		printf("Total 4G PSS decode successfully: %d/100 \n", num_4g_pss_success);
//		printf("Total 4G SSS decode successfully: %d/100 \n", num_4g_sss_success);
//		printf("Total 4G PCI decode successfully: %d/100 \n", num_4g_pci_success);
//		printf("Total 4G MIB decode successfully: %d/100 \n", num_4g_mib_success);
//		printf("Total 4G DCI decode successfully: %d/100 \n", num_4g_dci_success);
//		printf("Total 4G SIB1 decode successfully: %d/100 \n", num_4g_sib1_success);

		num_4g_pss_success = 0;
		num_4g_sss_success = 0;
		num_4g_pci_success = 0;
		num_4g_mib_success = 0;
		num_4g_dci_success = 0;
		num_4g_sib1_success = 0;
	}

	else if(strcmp(arg1, "4gMode1")== 0) {
		printf("4G PLMN Information..!!\n");
		// show4gPlmnInfo(pdev,VERBOSE_ALL);
		// runPlmn4gCellsearch(pdev,0);
		printf("Decode SIB1 for CellId[%d]..!!\n",val);
		 //val: CellId, cli: plmn -v 368 4g

		/****** loop test for counter detected *****/
//		numCellDetected = 0;
		for(index = 0; index < 100; index++)
		{
			sleep(0.1);
//			runPlmn4gSib1_Mode1(pdev);
		}
	}

	else if(strcmp(arg1, "5g")== 0) {
		printf("5G PLMN Information..!!\n");
		// show4gPlmnInfo(pdev,VERBOSE_ALL);
		// runPlmn4gCellsearch(pdev,0);
		printf("Decode NR5G FDD SIB1 for Freq Band %d [kHz]..!!\n",val); // val is freq band [kHz]
		// runPlmn5gSib1(pdev,val); //val: CellId, cli: plmn -v 1875000 5g


		/****** loop test for counter detected *****/
		// numCellDetected = 0;
//		for(index = 0; index < 100; index++)
		{
			sleep(0.1);
			runPlmn5gSIB1(pdev,current_band_idx);  //val: CellId, cli: plmn -v 1875000 5g
		}
		// printf("Total Time detected all 3Cells 4G successfully: %d/100 \n", numCellDetected);
		/****************************************/
//		printf("Total 5G PSS decode successfully: %d/100 \n", num_5g_pss_success);
//		printf("Total 5G SSS decode successfully: %d/100 \n", num_5g_sss_success);
//		printf("Total 5G PCI decode successfully: %d/100 \n", num_5g_pci_success);
//		printf("Total 5G MIB decode successfully: %d/100 \n", num_5g_mib_success);
//		printf("Total 5G DCI decode successfully: %d/100 \n", num_5g_dci_success);
//		printf("Total 5G SIB1 decode successfully: %d/100 \n", num_5g_sib1_success);

		num_5g_pss_success = 0;
		num_5g_sss_success = 0;
		num_5g_pci_success = 0;
		num_5g_mib_success = 0;
		num_5g_dci_success = 0;
		num_5g_sib1_success = 0;
	}

	else if (strcmp(arg1, "list") == 0) {
		list_plmn_lte_cache_all();
	}

	else
	{
		printf("Unknown command '%s', use help\n", arg1);
	}


    return(rval);
}



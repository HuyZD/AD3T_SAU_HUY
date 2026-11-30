#include <stdio.h>
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>

#include <stdlib.h>
#include <string.h>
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
#include <net/if.h>
#include "stddefs.h"	
#include "config.h"
#include "ics.h"
#include "repeater.h"


static struct lte_struct lte_dev[MAX_BAND][MAX_SB];

struct lte_struct *getLteDev(int band, int sb)
{
	return (&lte_dev[band][sb]);
}

#if INCLUDE_ICS

void run_lte(short xth)
{
	int 				band;
	int 				i;
	struct lte_struct 	*pdev;
	static int 			timer=0;
	int 				pwr;
	
	for (band=0;band<MAX_BAND;band++) {
		//printf(".");
		pdev = getLteDev(band,SB0);
		// LTE �� ��쿡�� �����ϵ��� ����
		if (pdev->band_info.type != 'l') {
			//printf("SB:%d, %c\n",p,pdev->band_info.type);
			continue;
		}
		/* ---------------------------------------------------------------------
		 * 	Path(DL/UL)�� POWER ����.
		 * -------------------------------------------------------------------*/
		for (i=0;i<2;i++) {
				//setLteIlcXth(pdev,i,xth+50);
			
		     /* DDC �Ŀ� ������Ʈ */                                      
		    pdev->ddc_pwr[i] = getLteDdcPwr(pdev, i);
		                                                                  

		     /* LMS �Ŀ� ������Ʈ */                                      
		     pdev->lms_pwr[i] = getLteLmsPwr(pdev, i);
		     pdev->lms_pk[i] = getLteLmsPk(pdev,i);

		     /* ATT RMS&Peak �Ŀ� ������Ʈ */                                      
		     pdev->att_pwr[i] = getLteAttPwr(pdev, i);
		     pdev->att_pk[i]  = getLteAttPk(pdev, i); 

		     /* ALC RMS&Peak �Ŀ� ������Ʈ */                                      
		     pdev->alc_pwr[i] = getLteAlcPwr(pdev, i);
		     pdev->alc_pk[i]  = getLteAlcPk(pdev, i); 

		     /* ALC gain ������Ʈ */                                      
		     pdev->alc_gain[i] = getLteAlcGain(pdev, i);
		     
		     /* DUC �Ŀ� ������Ʈ */                                      
		     //pdev->usr_pwr[i] = getLteUsrPwr(pdev, i);
		     pdev->usr_pk[i]  = getLteUsrPk(pdev, i);
		     
		     /* LIM �Ŀ� ������Ʈ */                                      
		     pdev->lim_pwr[i] = getLteLimPwr(pdev, i);
		     pdev->lim_pk[i]  = getLteLimPk(pdev, i); 

		     /* AGC gain ������Ʈ */ 
		     pdev->man_gain[i] = getLteManGain(pdev, i);
		     pdev->ref_gain[i] = getLteRefGain(pdev, i);
		     
		     pdev->iso[i] = getLteIso(pdev, i);
			 pdev->papr[i] = getLtePapr(pdev,i);

			 pdev->ilc_gain[i] = getLteIlcGain(pdev,i);

////////20250926
//			pdev->AdjPwr[i] = getLteAdjPwr(pdev,i);
			pwr = getLteAdjPwr(pdev,i);
			if(pwr != 0)pdev->AdjPwr[i] = pwr;

#if 0
			/* ISO ���� Gain-20 �����̸� Cancel�� �ϴ� ���� �ǹ̰� ����. 
			 * �̷� ���� StepSize�� Ű���� Default EVM�� ���� ������. */
			if (pdev->iso[i] < -2000) {
				setLmsStep(pdev, i, pdev->lms_step_def);
				setLmsTget(pdev, i, pdev->lms_tget_def);
				setLpcStep(pdev, i, pdev->lpc_step_def);
			}
			else if (pdev->iso[i] >= -2000 & pdev->iso[i] < -1000) {
				setLmsStep(pdev, i, pdev->lms_step_run);
				setLmsTget(pdev, i, pdev->lms_tget_run);
				setLpcStep(pdev, i, pdev->lpc_step_run);
			}
			else {
				setLmsStep(pdev, i, pdev->lms_step_run);
				setLmsTget(pdev, i, pdev->lms_tget_run);
				setLpcStep(pdev, i, pdev->lpc_step_run);
			}
#endif			
		}

//		printf("[%d]papr>[%d] \n", band,pdev->papr[0]);


		
		//if (!(timer % 10)) {
		//	findCoePeak(pdev, DL); 
		//}
		timer++;
	}
}

#if CONFIG_PSR_LTE
//#define LTE_REG_BASE_ADDR			0x22000000
#define LTE_REG_BASE_ADDR			0x48000000
//#define ICS_REG_BASE			0x8000
//#define ICS_REG_SIZE			128

#endif

static int nco_freq[4] = {-3000,-1000,+1000,+3000};

char *band_name[MAX_BAND] = {"BAND8 800M","BAND3 1.7G","BAND1 2.1G"};
char *sb_name[MAX_SB] = {"SB0","SB1"};

void init_ics(void)
{
    struct lte_struct 	*pdev;
	unsigned int 		band,sb,path;

	/* *********************************************************************************
	 * FPGA�� Ž���Ͽ� �����Ǵ� Band�� SB�� ã�Ƴ���. �׸��� �̸� �� lte_dev�� ����Ѵ�.
	 *  2�� FPGA ���� ȹ��. 
	 *  1. �� ��� Ÿ��. 
	 ***********************************************************************************/
	for (band=0;band<MAX_BAND;band++) {
		for (sb=0;sb<MAX_SB;sb++) {
			pdev = getLteDev(band,sb);
		 	pdev->bd_name = (char *)0;
		 	pdev->sb_name = (char *)0;
		 	pdev->bd_id = band;
		 	pdev->sb_id = sb;
    		pdev->supported = 0;			

		 	//if (!isBandSupport(band)) {
		 	//	continue;
		 	//}
		 	if (isLteBandAlive(pdev)) {
		 		pdev->bd_name = band_name[band];
		 		pdev->lte_name = band_name[band];
		 		pdev->sb_name = sb_name[sb];
		 		pdev->supported = 1;
  				getLteBandType(pdev,&pdev->band_info.index, 
  									&pdev->band_info.band, 
  									&pdev->band_info.type, 
  									&pdev->band_info.desc, 
  									&pdev->band_info.firsel, 
  									&pdev->band_info.fa, 
  									&pdev->band_info.nco,
  									&pdev->band_info.rname);
			}

		}
	}

	printf("%8s|"," ");
	for (band=0;band<MAX_BAND;band++) {
		for (sb=0;sb<MAX_SB;sb++) {
			pdev = getLteDev(band,sb);
			if (!pdev->supported) {
				continue;
			}
  			printf("%10s|",pdev->bd_name);
  		}
	}
	printf("\n");

	printf("%8s|"," ");
	for (band=0;band<MAX_BAND;band++) {
		for (sb=0;sb<MAX_SB;sb++) {
			pdev = getLteDev(band,sb);
			if (!pdev->supported) {
				continue;
			}
			printf("%10s|",pdev->sb_name);
		}
	}
	printf("\n");

	printf("%8s|","index");
	for (band=0;band<MAX_BAND;band++) {
		for (sb=0;sb<MAX_SB;sb++) {
			pdev = getLteDev(band,sb);
			if (!pdev->supported) {
				continue;
			}
			printf("%10d|",pdev->band_info.index);
  		}
#if 0
		band_index[band]= pdev->band_info.index;

#endif
  	}
	printf("\n");

	printf("%8s|","band");
	for (band=0;band<MAX_BAND;band++) {
		for (sb=0;sb<MAX_SB;sb++) {
			pdev = getLteDev(band,sb);
			if (!pdev->supported) {
				continue;
			}
			printf("%10s|",pdev->band_info.band);
  		}
  	}
	printf("\n");
	  
	printf("%8s|","type");
  	for (band=0;band<MAX_BAND;band++) {
  		for (sb=0;sb<MAX_SB;sb++) {
			pdev = getLteDev(band,sb);
			if (!pdev->supported) {
				continue;
			}
			printf("%9s%c|"," ", pdev->band_info.type);
  		}
  	}
	printf("\n");
    
	printf("%8s|","desc");
  	for (band=0;band<MAX_BAND;band++) {
  		for (sb=0;sb<MAX_SB;sb++) {
			pdev = getLteDev(band,sb);
			if (!pdev->supported) {
				continue;
			}
			printf("%10s|",pdev->band_info.desc);
  			//printf("desc  -> %s\n",pdev->band_info.firsel);
  			//printf("desc  -> %s\n",pdev->band_info.fa);
  			//printf("desc  -> %s\n",pdev->band_info.nco);
  		}
  	}
	printf("\n");

    for (band=0;band<MAX_BAND;band++) {
    	for (sb=0;sb<MAX_SB;sb++) {
    		pdev = getLteDev(band,sb);
			//////////////// ���Ͽ��� �о�鿩�� �ϴ� �͵� //////////////////
			if (loadLteInfo(pdev) < 0) {
				saveLteInfoDef(pdev);
			}
		
			//////////////////////////// ICS ���� /////////////////////////////
    		for (path=0;path<2;path++) {   		
				setLteAttGain(pdev, path, pdev->att_gain[path]);
				setLteAlcSetp(pdev, path, pdev->alc_setp[path]);
				setLteUsrGain(pdev, path, pdev->usr_gain[path]);
				setLteAlcOnOff(pdev, path, pdev->alc_onoff[path]);


///////////////////////				
//				setLteOnOff(pdev,DL,0);//setLteMask(pdev,DL,0);
//				setLteOnOff(pdev,UL,0);//setLteMask(pdev,UL,0);  

			} 
			pdev->fco = 0;	// -10 -> 0.1M, -100 -> -1M, +1000 -> +10M
    		setLteFcoType(pdev, pdev->fco);
    	}
    }
//	printf("ver  %x\n",getLteVersion(pdev));

	
//	getLteVersion(pdev);
    //for (band=0;band<MAX_SB;band++) {
    //	pdev = getLteDev(band);
	//	if (!isLteBandAlive(pdev)) {
	//		continue;
	//	}
	//	if (pdev->band_info.type == 'l') {
	//		setLteFcoType(pdev, 0, nco_freq[band]);
	//	}
	//	else if (pdev->band_info.type == 't') {
	//		printf("FCO Config..\n");
	//		int idx;
	//		int freq;
	//		static int	fco[5][36] = {
	//			{-8750000,-8250000,-7750000,-7250000,-6750000,-6250000,-5750000,-5250000,-4750000,-4250000,-3750000, -3250000, -2750000,-1750000,-1250000,-750000,-250000,250000, 750000, 1250000,1750000,2250000,2750000,3250000,3750000,4250000,4750000,5250000,5750000,6250000, 6750000, 7250000, 7750000, 8250000, 8750000},
	//			{-1162500,-1087500,-1012500,-937500,-862500,-787500,-712500,-637500,-562500,-487500,-412500,-337500,-263500,-187500,-112500,-37500,37500,112500,187500,262500,337500,412500,487500,562500,637500,712500,787500,862500,937500,1012500,1087500,1162500,1237500,1312500,1387500,1462500},
	//		};
	//		for (idx=0,freq=-8750000;idx<36/*pdev->trs_numb_ch*/;idx++) {
	//			setLteFcoType(pdev, idx, freq/*fco[0][idx]*/);
	//			freq += 500000;
	//		}
	//	}
    //}
 
 
	
	printf("LTE Initialized..!!\n");
}

#endif




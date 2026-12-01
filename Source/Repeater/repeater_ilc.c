// #include <stdio.h>
// #include <stdlib.h>
// #include <unistd.h>
// #include <fcntl.h>
// #include <errno.h>
// #include <time.h>
// #include <string.h>
// #include <sys/types.h>
// #include <sys/stat.h>
// #include <sys/socket.h>
// #include <sys/un.h>
// #include <netinet/in.h>
// #include <ifaddrs.h>
// #include <sys/time.h>
// #include <time.h>
// #include <pthread.h>
// #include <fcntl.h>
// #include <termios.h>
// #include <sys/types.h>
// #include <sys/stat.h>
// #include <unistd.h>
// #include "config.h"
// #include "repeater.h"
// #include "lte.h"

// #define	SYS_ILC_RANGE	3000	///3000
// #define	DSP_ILC_RANGE	3000	
 
// #if INCLUDE_REPEATER_ILC

// static	short		sys_dl_ilc_over_attn[2]={0,0};
// static	short		sys_ul_ilc_over_attn[2]={0,0};

// u16 		ilcdbg = 0;

// static void runSysDLIlc(struct repeater_struct *prpt)
// {
// #if 1
// 	int 				G,I,X;
// 	int 				err=0;
// 	int 				band;
// //	static short		attn[2]={0,0};
// 	static short		attn[3]={0,};
	
// 	int 				attnMax;
// 	struct lte_struct 	*ldev;
// //	struct ics_struct 	*idev;
// //	idev = getIcsDev(BAND3);	
// /// 800M 65dB -->Xth[0]
// /// 800M 60dB -->Xth[0]


// 	for (band=0;band<3;band++) {
// 		if(!prpt->ilcOnoff){ 
// 			attn[band] = 0;	
// 			prpt->sys_dl_dsp_ilc_attn[band] = 0;
// 			sys_dl_ilc_over_attn[band] = 0;
// 			continue;	
// 		}

// 		if(!prpt->AmpOnoff[band]) {
// 			continue;		
// 		}

// 		attn[band]= prpt->sys_dl_dsp_ilc_attn[band];		

// 		G = prpt->dlGain[band];
		
// 		I = prpt->Isolation[band];
// //		I = prpt->ISO[DL][band];
// 		X = prpt->Xth[0]; ///Xth[0] ; Xth  Xth[1] ; ilc offset
		

// //		printf("Band[%d] G  : %4d   I  : %4d   iso[DL]: %4d   \n",band, G, I, prpt->ISO[DL][band],err);
		
// //		if(X <=0 )
// //			X=0;

// 		err = (I + X - G);                
// 		//err = (X - idev->iso[DL][0]); I =  G - idev->iso[DL][0]; 		  
// //		err = (I + (X - prpt->sys_dl_dsp_alc_attn[band]) - G); 
// 		if(ilcdbg) printf("Band[%d] G : %4d I : %4d  X : %4d iso[DL]: %4d > %4d \n",band, G, I,X, prpt->ISO[DL][band],err);

// //		printf("Negative Err : %4d   ", err);
		
// 		if (err < 0) {						/* Negative Err */
// //			attn[band] -= err;	
// //			attn[band] -= -50;	
// 			attn[band] -= -100;	
// 		} 
		
// //		err = (I + X - prpt->ilc_offset - G);       
// 		err = (I + X - prpt->Xth[1] - G);       

// 		if(ilcdbg) 	printf("Positive Err : %4d \n", err);
	
// 		if (err > 0) {					/* Positive Err */	
// 			attn[band] -= 50;	
// 		}


// 		if (attn[band] < 0)
// 			attn[band] = 0;
			    
// 		if (attn[band] > SYS_ILC_RANGE)
// 			attn[band] = SYS_ILC_RANGE;
// #if 1
// //		attnMax = 3000 - prpt->sys_dl_sys_att1[band];
// 		attnMax = 3000 - prpt->sys_dl_Alc_Att[band];

// 		if (attn[band] > attnMax)
// 			attn[band] = attnMax;
// #endif
		
// 		if (attn[band] >= DSP_ILC_RANGE) {
// 			prpt->sys_dl_dsp_ilc_attn[band] = DSP_ILC_RANGE;
// 		} 
// 		else {
// 			prpt->sys_dl_dsp_ilc_attn[band] = attn[band];		
// 		}

// 	if(ilcdbg)	printf("attn Err : [%d][%d][%d] \n", attnMax,attn[band],prpt->sys_dl_dsp_ilc_attn[band]);


// //		prpt->sys_dl_sys_att1[band]

// //		printf("sys_dl_dsp_ilc_attn [%d]: %4d \n", band,attn[band]);	  
		
// 		//printf("sys_dl_dsp_ilc_attn : %4d \n", attn[band]);	  
// 		//printf("iso_gain[0] : %4d \n", idev->iso_gain[0]);	  
// 		//printf("usr_gain[0] : %4d \n", idev->usr_gain[0]);	
// 		//setIcsUsrGain(idev,DL,0-prpt->sys_dl_dsp_ilc_attn[band]); 
// 	}
	
// 	return;
// #endif	
// }

// static void runSysULIlc(struct repeater_struct *prpt)
// {
// #if 0
// 	int 				G,I,X;
// 	int 				band;
// 	int 				err=0;
// 	static short		attn[2]={0,0};

// 	for (band=0;band<2;band++) {
// 		if(!prpt->ilcOnoff){ 
// 			attn[band] = 0;	
// 			prpt->sys_ul_dsp_ilc_attn[band] = 0;
// 			sys_ul_ilc_over_attn[band] = 0;
// 			continue;	
// 		}
		
// 		//printf("band%d attn : %d\n",band,attn[band]);
// 		//printf("band%d issleeping : %d\n",band,isIcsSleeping(band));
// 		//printf("total issleeping : %d\n",isIcsSleeping(0xFF));
// 		//if(isIcsSleeping(band)) {
// 		//	continue;		
// 		//} 	
    	
// 		if(!prpt->sys_ul_hpa_onoff) {
// 			continue;		
// 		}
		
// 		if(!prpt->sys_ul_path_onoff[band]) {
// 			continue;	
// 		}
			
// 		G = prpt->sys_ul_gain[band];
// 		I = prpt->sys_ul_iso[band]; 
// 		X = prpt->sys_xth;			
    	
// 		if(X <=0 )
// 			X=0;
		
// 		err = (I + X - G); 
// //		err = (I + (X - prpt->sys_ul_dsp_alc_attn[band]) - G); 
		
// //		printf("I:%d, G:%d\n",I,G);
		
// 		if (err < 0) {						/* Negative Err */
// //			attn[band] -= err;	
// 			attn[band] -= -50;	
// 		} 
		
// 		err = (I + X - prpt->ilc_offset - G); 
// //		err = (I + (X - prpt->sys_ul_dsp_alc_attn[band]) - prpt->ilc_offset - G); 
		
// 		if (err > 0) {					/* Positive Err */	
// 			attn[band] -= 50;	
// 		}
		
// 		if (attn[band] < 0)
// 			attn[band] = 0;
			    
// 		if (attn[band] > SYS_ILC_RANGE)
// 			attn[band] = SYS_ILC_RANGE;
	
		
// 		if (attn[band] >= DSP_ILC_RANGE) {
// 			prpt->sys_ul_dsp_ilc_attn[band] = DSP_ILC_RANGE;
// 		} 
// 		else {
// 			prpt->sys_ul_dsp_ilc_attn[band] = attn[band];			
// 		}
// 	}
// 	return;
// #endif	
// }

// void runSysilc(struct repeater_struct *prpt)
// {
// 	/* DL ILC - 2Band �� ���� ILC�� ������ */
// 	runSysDLIlc(prpt);
// 	/* UL ILC */
// //	runSysULIlc(prpt);    
// }
// #endif


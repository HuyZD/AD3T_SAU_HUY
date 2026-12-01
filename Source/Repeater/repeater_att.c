// #include <stdlib.h>
// #include <ctype.h>
// #include <string.h>
// #include <math.h>
// #include "config.h"
// #include "genlib.h"
// #include "repeater.h"

// #if 1//INCLUDE_REPEATER_ATT
// #define	SYS_ALC_RANGE	3000

// static void runSysDlAttn(struct repeater_struct *prpt)
// {
// 	short 			attn = 0;   
// 	int				band;
// 	short 			tmp_gain;

// 	for (band=0;band<MAX_BAND;band++) {
// 		if(band == B700M) {
// 			tmp_gain = MAX_GAIN_60dB;
// 		} else {
// 			tmp_gain = MAX_GAIN_70dB;
// 		}

// 		attn = tmp_gain - prpt->dlSetGain[band];
		
// 		// Sys Atten�� �ִ� 30dB
// 		if(attn >= SYS_ALC_RANGE)
// 			attn = SYS_ALC_RANGE;
		
// 		prpt->sys_dl_sys_att1[band] = attn;
// //		printf("sys_dl_sys_att1[%d][%d]\n",band,prpt->sys_dl_sys_att1[band]);
// 	}
// }
	
// static void runSysUlAttn(struct repeater_struct *prpt)
// {
// 	short 			attn = 0;   
// 	int				band;
// 	short 			tmp_gain;

// 	for (band=0;band<MAX_BAND;band++) {

// 		/*	AGC On
// 		*/
// 		if(prpt->LinkBalancedOnOff[band]) {
// 			prpt->sys_ul_sys_att1[band] = MAX(prpt->sys_dl_sys_att1[band], prpt->sys_dl_Alc_Att[band]);
// 			prpt->sys_ul_sys_att1[band]-= prpt->ulGainoffset[band];

// 			if(prpt->sys_ul_sys_att1[band]<0)
// 				prpt->sys_ul_sys_att1[band]=0;   
							
// 			if (prpt->sys_ul_sys_att1[band]>SYS_ALC_RANGE)
// 				prpt->sys_ul_sys_att1[band]=SYS_ALC_RANGE;
				
// 		} else {
// 			if(band == B700M) {
// 				tmp_gain = MAX_GAIN_60dB;
// 			} else {
// 				tmp_gain = MAX_GAIN_70dB;
// 			}
	
// 			attn = tmp_gain - prpt->ulSetGain[band];
			
// 			// Sys Atten�� �ִ� 30dB
// 			if(attn >= SYS_ALC_RANGE)
// 				attn = SYS_ALC_RANGE;
			
// 			prpt->sys_ul_sys_att1[band] = attn;	

// 		}
// 	}
// }

// void runSysAttn(struct repeater_struct *prpt)
// {
// 	runSysDlAttn(prpt);
// 	runSysUlAttn(prpt);
// }
// #else

// static void runSysDlAttn(struct repeater_struct *prpt)
// {
// }

// static void runSysUlAttn(struct repeater_struct *prpt)
// {
// }

// void runSysAttn(struct repeater_struct *prpt)
// {
// }
// #endif

/* protocol.c
 */
 #include <stdio.h>
 #include <stdint.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <math.h>
#include "config.h"
#include "genlib.h"
#include "stddefs.h"
#include "repeater.h"
// #include "repeater_id.h"
// #include "ics.h"
// #include "psa.h"
#include "tbl.h"
#include "protocol_private_sau.h"
// #include "history.h"
#include "device.h"
#include "topology.h"

#define DAU_ID						 257

// extern struct tbl_temp_info_struct			tinfo;

int errorStatus(char *buf, char *errMsg);

////////////////////////////////////////////////////////////////////////
// 	Test
////////////////////////////////////////////////////////////////////////
#define PHASE0					0

// struct nms_struct nms_dev;
// struct nms_struct* getNmsDev()
// {
// 	return &nms_dev;
// }


void TreeReq(char *buf, int *source_id, int *dest_id)
{
	unsigned int len = 0;

	/* 3 Bytes : Source Id */
	*source_id = ((unsigned char)buf[len]) | ((unsigned char)buf[len + 1] << 8) |
	             ((unsigned char)buf[len + 2] << 16);
	len += 3;

	/* 3 Bytes : Destination ID */
	*dest_id = ((unsigned char)buf[len]) | ((unsigned char)buf[len + 1] << 8) |
	           ((unsigned char)buf[len + 2] << 16);
	len += 3;

	/* 	1 Byte : Command	*/
	len += 1;

		/* 	2 Byte : Length	*/
		len += 2;
}

int TreeAck(char *buf, int source_id, int dest_id, unsigned cmd)
{
    unsigned short len = 0;
    unsigned short dlen;
    unsigned short crc;
    unsigned short temp;

    if (buf == NULL)
        return -1;


    /* SYNC */
    buf[len++] = 0x16;
    buf[len++] = 0x16;
    buf[len++] = 0x16;
    buf[len++] = 0x16;

    /* Source ID = Request Destination */
    buf[len++] = (dest_id >> 0)  & 0xFF;
    buf[len++] = (dest_id >> 8)  & 0xFF;
    buf[len++] = (dest_id >> 16) & 0xFF;

    /* Destination ID = Request Source */
    buf[len++] = (source_id >> 0)  & 0xFF;
    buf[len++] = (source_id >> 8)  & 0xFF;
    buf[len++] = (source_id >> 16) & 0xFF;

    /* Command */
    buf[len++] = cmd;

    /* Length  */
    len += 2;

    buf[len++] = (sau_info.p_dau1 != NULL) ? 0x01 : 0x00;
    buf[len++] = (sau_info.p_dau2 != NULL) ? 0x01 : 0x00;
    buf[len++] = (sau_info.p_dau3 != NULL) ? 0x01 : 0x00;

    buf[len++] = (sau_info.sau.type == DEV_TYPE_SAU_M) ? 0x01 : 0x00;
    AddMuTree(buf, &len, &sau_info);


    buf[len++] = (sau_info.p_sau_s1 != NULL) ? 0x01 : 0x00;
    AddMuTree(buf, &len, sau_info.p_sau_s1);

    buf[len++] = (sau_info.p_sau_s2 != NULL) ? 0x01 : 0x00;
    AddMuTree(buf, &len, sau_info.p_sau_s2);


    buf[len++] = (sau_info.p_sau_s3 != NULL) ? 0x01 : 0x00;
    AddMuTree(buf, &len, sau_info.p_sau_s3);

    buf[len++] = (sau_info.p_sau_s4 != NULL) ? 0x01 : 0x00;
    AddMuTree(buf, &len, sau_info.p_sau_s4);

    dlen = len - 15;

    temp = swap2(dlen);
    memcpy(&buf[13], &temp, 2);


    crc = Generate_CRC(&buf[4], len - 4);
    crc = swap2(crc);

    memcpy(&buf[len], &crc, 2);
    len += 2;


    return len;
}

void DeviceIDLookupReq(char *buf, int *source_id, int *dest_id)
{
	unsigned int len = 0;

	/* 3 Bytes : Source Id */
	*source_id = ((unsigned char)buf[len]) | ((unsigned char)buf[len + 1] << 8) |
	             ((unsigned char)buf[len + 2] << 16);
	len += 3;

	/* 3 Bytes : Destination ID */
	*dest_id = ((unsigned char)buf[len]) | ((unsigned char)buf[len + 1] << 8) |
	           ((unsigned char)buf[len + 2] << 16);
	len += 3;

		/* 	1 Byte : Command	*/
		len += 1;

		/* 	2 Byte : Length	*/
		len += 2;
}
int DeviceIDLookupAck(char *buf, int source_id, int dest_id, unsigned cmd)
{
	unsigned short len = 0;
	unsigned short dlen;
	unsigned char sync = 0x16;
	unsigned short crc, swap16;

	memcpy((void *)&buf[len], (void *)&sync, 1); len += 1;
	memcpy((void *)&buf[len], (void *)&sync, 1); len += 1;
	memcpy((void *)&buf[len], (void *)&sync, 1); len += 1;
	memcpy((void *)&buf[len], (void *)&sync, 1); len += 1;

	/* Source ID (Response Source = Request Dest) */
	buf[len++] = (dest_id) & 0xFF;
	buf[len++] = (dest_id >> 8) & 0xFF;
	buf[len++] = (dest_id >> 16) & 0xFF;

	/* Dest ID (Response Dest = Request Source) */
	buf[len++] = (source_id) & 0xFF;
	buf[len++] = (source_id >> 8) & 0xFF;
	buf[len++] = (source_id >> 16) & 0xFF;

		/* Command type */
		buf[len++] = cmd;
		/* lengh */
		len+=2;


	/* Repeater Id*/
	swap16 =swap2(DAU_ID);
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/* Band Type */
//	buf[len++] = 2;	// 1: CDMA  2: PCS

	/*
	  1st Band
	*/
	//Sevice Type
	buf[len++] = 0;

	//first FA index
	buf[len++] = 0;
	//second FA index
	buf[len++] = 0;
	/*
	  2st Band
	*/
	//Sevice Type
	buf[len++] = 0;
	//first FA index
	buf[len++] = 0;
	//second FA index
	buf[len++] = 0;
	/*
	  3st Band
	*/
	//Sevice Type
	buf[len++] = 0;
	//first FA index
	buf[len++] = 0;
	//second FA index
	buf[len++] = 0;

	/* Modem Type */
	buf[len++] = 0;

	/* length */
	dlen = len-8-5;
	dlen = swap2(dlen);
	memcpy((void *)&buf[11], (void *)&dlen, 2);

	crc=Generate_CRC((char *)&buf[4],len-4);
	crc = swap2(crc);
	memcpy((void *)&buf[len], (void *)&crc, 2); len+=2;		// CRC

	return (len);
}

void PsaStatReq(char *buf, int *source_id, int *dest_id, short *band, short *Chan)
{
	unsigned int len = 0;
	unsigned int ch=0,bd=0;

	/* 3 Bytes : Source Id */
	*source_id = ((unsigned char)buf[len]) | ((unsigned char)buf[len + 1] << 8) |
	             ((unsigned char)buf[len + 2] << 16);
	len += 3;

	/* 3 Bytes : Destination ID */
	*dest_id = ((unsigned char)buf[len]) | ((unsigned char)buf[len + 1] << 8) |
	           ((unsigned char)buf[len + 2] << 16);
	len += 3;

	/* 	1 Byte : Command	*/
	len += 1;

	/* 	2 Byte : Length	*/
	len += 2;

	memcpy((void *)&bd, &buf[len], 1);	len+=1;
	*band = bd;

	memcpy((void *)&ch, &buf[len], 1);	len+=1;
	*Chan = ch;
}

int PsaStatAck(char *buf, int source_id, int dest_id, short band, short chan, char cmd)
{
	unsigned short 	len = 0;
	unsigned short 	dlen;
	unsigned char 	sync = 0x16;
	unsigned short 	crc;

	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
	/* 	Source ID (Response Source = Request Dest) */
	buf[len++] = (dest_id) & 0xFF;
	buf[len++] = (dest_id >> 8) & 0xFF;
	buf[len++] = (dest_id >> 16) & 0xFF;

	/* Dest ID (Response Dest = Request Source) */
	buf[len++] = (source_id) & 0xFF;
	buf[len++] = (source_id >> 8) & 0xFF;
	buf[len++] = (source_id >> 16) & 0xFF;

		/* Command type */
		buf[len++] = cmd;
		/* lengh */
		len+=2;

	/* PSA Band */
	buf[len++] = band;


	/* PSA Chan */
	buf[len++] = chan;

	/* PSA */
	// len += getPsa((char *)&buf[len]);


	/* length */
	dlen = len-8 -5;
	dlen = swap2(dlen);
	memcpy((void *)&buf[11], (void *)&dlen, 2);

	crc=Generate_CRC((char *)&buf[4],len-4);
	crc = swap2(crc);
	memcpy((void *)&buf[len], (void *)&crc, 2); len+=2;		// CRC

	return (len);
}

/*
 * Protocol
 */
void MainStatReq(char *buf, int *source_id, int *dest_id, short *band)
{
	unsigned int 	len = 0;
	unsigned int	bd=0;

	/* 3 Bytes : Source Id */
	*source_id = ((unsigned char)buf[len]) | ((unsigned char)buf[len + 1] << 8) |
	             ((unsigned char)buf[len + 2] << 16);
	len += 3;

	/* 3 Bytes : Destination ID */
	*dest_id = ((unsigned char)buf[len]) | ((unsigned char)buf[len + 1] << 8) |
	           ((unsigned char)buf[len + 2] << 16);
	len += 3;

	/* 	1 Byte : Command	*/
	len += 1;

	/* 	2 Byte : Length	*/
	len += 2;

	/* Payload data: 1 byte band */
	memcpy((void *)&bd, &buf[len], 1);	len+=1;
	*band = bd;
}

// void TestRrpt(struct repeater_struct *prpt)
// {
// 	strcpy(prpt->repeater_operator, "TJ-OP");
// 	strcpy(prpt->repeater_maker, "TJ-Maker");
// 	strcpy(prpt->repeater_type, "LPR");
// 	strcpy(prpt->repeater_capacity, "16dBm");

// 	prpt->firmware_version = 0x10;
// 	prpt->fpga_version = 0x10;
// }

int MainStatAck(char *buf, int source_id, int dest_id, short band,
                unsigned cmd)
{
	unsigned short 					len = 0;
	unsigned short 					dlen;
	unsigned char 					sync = 0x16;
	unsigned short 					crc,swap16;
	int 							i;
	unsigned int 					swap32;
	// struct repeater_struct			*prpt;

//	lock_repeater();
	// prpt = getRptDev();

	// Fill test data
	// TestRrpt(prpt); // Disabled to prevent race conditions on global state

	// Sync (4 bytes)
	for(i=0; i<4; i++) buf[len++] = sync;

	/* 	Source ID (Response Source = Request Dest) */
	buf[len++] = (dest_id) & 0xFF;
	buf[len++] = (dest_id >> 8) & 0xFF;
	buf[len++] = (dest_id >> 16) & 0xFF;

	/* Dest ID (Response Dest = Request Source) */
	buf[len++] = (source_id) & 0xFF;
	buf[len++] = (source_id >> 8) & 0xFF;
	buf[len++] = (source_id >> 16) & 0xFF;

	/* Command type (1 byte) */
	buf[len++] = cmd;

	/* length (2 bytes) - placeholder */
	len+=2;

	/*	Body */

// 	/*1. Repeater Operator, 16byte */
// 	for(i=0;i<16;i++)
// 		buf[len++] = prpt->repeater_operator[i];

// 	/*2. Repeater manufacturers, 16byte */
// 	for(i=0;i<16;i++)
// 		buf[len++] = prpt->repeater_maker[i];

// 	/*3. Repeater type, 16byte */
// 	for(i=0;i<16;i++)
// 		buf[len++] = prpt->repeater_type[i];

// 	/*4. Repeater Capacity, 16byte */
// 	for(i=0;i<16;i++)
// 		buf[len++] = prpt->repeater_capacity[i];

// 	/*5. Firmware version, 2byte */
// 	buf[len++] = (prpt->firmware_version >> 8) & 0xFF;
// 	buf[len++] = prpt->firmware_version & 0xFF;

// 	/*6. FPGA version, 2byte */
// 	buf[len++] = (prpt->fpga_version >> 8) & 0xFF;
// 	buf[len++] = prpt->fpga_version & 0xFF;

// 	/*7. Modem manufacturers, 16byte */
// 	for(i=0;i<16;i++)
// 		buf[len++] = prpt->modem_maker[i];

// 	/*8. Modem version, 1byte */
// 	buf[len++] = prpt->modem_version_stat;

// 	/* 9. Band Information, 1byte */
// 	buf[len++] = prpt->band_info_stat;


// 	/* --- SB1 (Index 0) --- */

// 	/*10. SB1 DL input power, 2byte */
// #if PHASE0
// 	swap16 = swap2(1000);
// #else
// 	swap16 = swap2(prpt->sys_dl_input_pwr[band][0]);
// #endif
// 	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

// 	/*11. Reserved (UL Input Pwr?), 2byte */
// #if PHASE0
// 	swap16 = swap2(1100);
// #else
// 	swap16 = swap2(prpt->sys_ul_input_pwr[band][0]);
// #endif
// 	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

// 	/*12. SB1 DL Gain, 2byte */
// #if PHASE0
// 	swap16 = swap2(1200);
// #else
// 	swap16 = swap2(prpt->sys_dl_gain[band][0]);
// #endif
// 	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

// 	/*13. Reserved (UL Gain?), 2byte */
// #if PHASE0
// 	swap16 = swap2(1300);
// #else
// 	swap16 = swap2(prpt->sys_ul_gain[band][0]);
// #endif
// 	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

// 	/*14. SB1 DL ALC Level, 2byte */
// #if PHASE0
// 	swap16 = swap2(1400);
// #else
// 	swap16 = swap2(prpt->sys_dl_alc_level[band][0]);
// #endif
// 	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

// 	/*15. SB1 DL ALC OFFSET , 2byte */
// #if PHASE0
// 	swap16 = swap2(1500);
// #else
// 	swap16 = swap2(prpt->sys_dl_alc_offset[band][0]);
// #endif
// 	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

// 	/*16. SB1 DL ALC On Off, 1byte */
// #if PHASE0
// 	buf[len++] = 1;
// #else
// 	buf[len++] = prpt->sys_dl_alc_onoff[band][0];
// #endif

// 	/*17. SB1 DL HPA On Off, 1byte */
// #if PHASE0
// 	buf[len++] = 1;
// #else
// 	buf[len++] = prpt->sys_dl_hpa_onoff[band][0];
// #endif

// 	/*18. SB1 DL SD On Off, 1byte */
// #if PHASE0
// 	buf[len++] = 1;
// #else
// 	buf[len++] = prpt->sys_dl_shutdown_onoff[band][0];
// #endif

// 	/*19. SB1 DL SD Level, 2byte */
// #if PHASE0
// 	swap16 = swap2(1900);
// #else
// 	swap16 = swap2(prpt->sys_dl_shutdown_level[band][0]);
// #endif
// 	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

// 	/*20. SB1 DL SYS Atten, 2byte */
// #if PHASE0
// 	swap16 = swap2(2000);
// #else
// 	swap16 = swap2(prpt->sys_dl_sys_attn[band][0]);
// #endif
// 	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

// 	/* 21. SB1 DL AGS Atten, 2byte*/
// #if PHASE0
// 	swap16 = swap2(2100);
// #else
// 	swap16 = swap2(prpt->sys_ags_attn[band][0]);
// #endif
// 	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

// 	/* 22. SB1 AGS Level, 2byte*/
// #if PHASE0
// 	swap16 = swap2(2200);
// #else
// 	swap16 = swap2(prpt->sys_ags_level[band][0]);
// #endif
// 	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

// 	/*23. SB1 UL input power, 2byte */
// #if PHASE0
// 	swap16 = swap2(2300);
// #else
// 	swap16 = swap2(prpt->sys_ul_input_pwr[band][0]);
// #endif
// 	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

// 	/*24. Reserved, 2byte */
// 	swap16 = swap2(2400);
// 	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

// 	/*25. SB1 UL Gain, 2byte */
// #if PHASE0
// 	swap16 = swap2(2500);
// #else
// 	swap16 = swap2(prpt->sys_ul_gain[band][0]);
// #endif
// 	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

// 	/*26. Reserved, 2byte */
// 	swap16 = swap2(2600);
// 	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

// 	/*27. SB1 UL ALC Level, 2byte */
// #if PHASE0
// 	swap16 = swap2(2700);
// #else
// 	swap16 = swap2(prpt->sys_ul_alc_level[band][0]);
// #endif
// 	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

// 	/*28. SB1 UL ALC Offset, 2byte */
// #if PHASE0
// 	swap16 = swap2(2800);
// #else
// 	swap16 = swap2(prpt->sys_ul_alc_offset[band][0]);
// #endif
// 	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

// 	/*29. SB1 UL ALC On/Off, 1byte */
// #if PHASE0
// 	buf[len++] = 1;
// #else
// 	buf[len++] = prpt->sys_ul_alc_onoff[band][0];
// #endif

// 	/*30. SB1 UL HPA On Off, 1byte */
// #if PHASE0
// 	buf[len++] = 1;
// #else
// 	buf[len++] = prpt->sys_ul_hpa_onoff[band][0];
// #endif

// 	/*31. SB1 UL SD On Off, 1byte */
// #if PHASE0
// 	buf[len++] = 1;
// #else
// 	buf[len++] = prpt->sys_ul_shutdown_onoff[band][0];
// #endif

// 	/*32. SB1 UL SD Level, 2byte */
// #if PHASE0
// 	swap16 = swap2(3200);
// #else
// 	swap16 = swap2(prpt->sys_ul_shutdown_level[band][0]);
// #endif
// 	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

// 	/*33. SB1 UL SYS Atten, 2byte */
// #if PHASE0
// 	swap16 = swap2(3300);
// #else
// 	swap16 = swap2(prpt->sys_ul_sys_attn[band][0]);
// #endif
// 	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

// 	/*34. SB1 UL_Sleep_Power, 2byte */
// #if PHASE0
// 	swap16 = swap2(3400);
// #else
// 	swap16 = swap2(prpt->sys_ul_sleep_pwr[band][0]);
// #endif
// 	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

// 	/*35. SB1 UL_Sleep_Limit, 2byte */
// #if PHASE0
// 	swap16 = swap2(3500);
// #else
// 	swap16 = swap2(prpt->sys_sleep_level[band][0]);
// #endif
// 	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;


// 	/* --- SB2 (Index 1) --- */

// 	/*36. SB2 DL input power, 2byte */
// #if PHASE0
// 	swap16 = swap2(3600);
// #else
// 	swap16 = swap2(prpt->sys_dl_input_pwr[band][1]);
// #endif
// 	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

// 	/*37. Reserved, 2byte */
// 	swap16 = swap2(3700);
// 	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

// 	/*38. SB2 DL Gain, 2byte */
// #if PHASE0
// 	swap16 = swap2(3800);
// #else
// 	swap16 = swap2(prpt->sys_dl_gain[band][1]);
// #endif
// 	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

// 	/*39. Reserved, 2byte */
// 	swap16 = swap2(3900);
// 	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

// 	/*40. SB2 DL ALC Level, 2byte */
// #if PHASE0
// 	swap16 = swap2(4000);
// #else
// 	swap16 = swap2(prpt->sys_dl_alc_level[band][1]);
// #endif
// 	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

// 	/*41. SB2 DL ALC Offset, 2byte */
// #if PHASE0
// 	swap16 = swap2(4100);
// #else
// 	swap16 = swap2(prpt->sys_dl_alc_offset[band][1]);
// #endif
// 	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

// 	/*42. SB2 DL ALC On Off, 1byte */
// #if PHASE0
// 	buf[len++] = 1;
// #else
// 	buf[len++] = prpt->sys_dl_alc_onoff[band][1];
// #endif

// 	/*43. SB2 DL HPA On Off, 1byte */
// #if PHASE0
// 	buf[len++] = 1;
// #else
// 	buf[len++] = prpt->sys_dl_hpa_onoff[band][1];
// #endif

// 	/*44. SB2 DL SD On Off, 1byte */
// #if PHASE0
// 	buf[len++] = 1;
// #else
// 	buf[len++] = prpt->sys_dl_shutdown_onoff[band][1];
// #endif

// 	/*45. SB2 DL SD Level, 2byte */
// #if PHASE0
// 	swap16 = swap2(4500);
// #else
// 	swap16 = swap2(prpt->sys_dl_shutdown_level[band][1]);
// #endif
// 	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

// 	/*46. SB2 DL SYS Atten, 2byte */
// #if PHASE0
// 	swap16 = swap2(4600);
// #else
// 	swap16 = swap2(prpt->sys_dl_sys_attn[band][1]);
// #endif
// 	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

// 	/* 47. SB2 DL AGS Atten, 2byte */
// #if PHASE0
// 	swap16 = swap2(4700);
// #else
// 	swap16 = swap2(prpt->sys_ags_attn[band][1]);
// #endif
// 	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

// 	/* 48. SB1 AGS Level, 2byte */
// #if PHASE0
// 	swap16 = swap2(4800);
// #else
// 	swap16 = swap2(prpt->sys_ags_level[band][1]);
// #endif
// 	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

// 	/*49. SB2 UL input power, 2byte */
// #if PHASE0
// 	swap16 = swap2(4900);
// #else
// 	swap16 = swap2(prpt->sys_ul_input_pwr[band][1]);
// #endif
// 	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

// 	/*50. Reserved, 2byte */
// 	swap16 = swap2(5000);
// 	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

// 	/*51. SB2 UL Gain, 2byte */
// #if PHASE0
// 	swap16 = swap2(5100);
// #else
// 	swap16 = swap2(prpt->sys_ul_gain[band][1]);
// #endif
// 	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

// 	/*52. Reserved, 2byte */
// 	swap16 = swap2(5200);
// 	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

// 	/*53. SB2 UL ALC Level, 2byte */
// #if PHASE0
// 	swap16 = swap2(5300);
// #else
// 	swap16 = swap2(prpt->sys_ul_alc_level[band][1]);
// #endif
// 	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

// 	/*54. SB2 UL ALC Offset, 2byte */
// #if PHASE0
// 	swap16 = swap2(5400);
// #else
// 	swap16 = swap2(prpt->sys_ul_alc_offset[band][1]);
// #endif
// 	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

// 	/*55. SB2 UL ALC On/Off, 1byte */
// #if PHASE0
// 	buf[len++] = 1;
// #else
// 	buf[len++] = prpt->sys_ul_alc_onoff[band][1];
// #endif

// 	/*56. SB2 UL HPA On Off, 1byte */
// #if PHASE0
// 	buf[len++] = 1;
// #else
// 	buf[len++] = prpt->sys_ul_hpa_onoff[band][1];
// #endif

// 	/*57. SB2 UL SD On Off, 1byte */
// #if PHASE0
// 	buf[len++] = 1;
// #else
// 	buf[len++] = prpt->sys_ul_shutdown_onoff[band][1];
// #endif

// 	/*58. SB2 UL SD Level, 2byte */
// #if PHASE0
// 	swap16 = swap2(5800);
// #else
// 	swap16 = swap2(prpt->sys_ul_shutdown_level[band][1]);
// #endif
// 	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

// 	/*59. SB2 UL SYS Atten, 2byte */
// #if PHASE0
// 	swap16 = swap2(5900);
// #else
// 	swap16 = swap2(prpt->sys_ul_sys_attn[band][1]);
// #endif
// 	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

// 	/*60. SB2 UL_Sleep_Power, 2byte */
// #if PHASE0
// 	swap16 = swap2(6000);
// #else
// 	swap16 = swap2(prpt->sys_ul_sleep_pwr[band][1]);
// #endif
// 	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

// 	/*61. SB2 Sleep Level, 2byte */
// #if PHASE0
// 	swap16 = swap2(6100);
// #else
// 	swap16 = swap2(prpt->sys_sleep_level[band][1]);
// #endif
// 	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

// 	/* 62. AGS Manual On/Off, 1byte */
// #if PHASE0
// 	buf[len++] = 0;
// #else
// 	buf[len++] = prpt->ags_manual_onoff[band];
// #endif

// 	/*63. TDD Sync Path, 1byte */
// #if PHASE0
// 	buf[len++] = 0;
// #else
// 	buf[len++] = prpt->TDD_Sync_Path[band];
// #endif

// 	/*64. DL On Guard Time, 1byte */
// #if PHASE0
// 	buf[len++] = 0;
// #else
// 	buf[len++] = prpt->DL_On_Guard_Time[band];
// #endif

// 	/*65. DL to UL Guard Time, 1byte */
// #if PHASE0
// 	buf[len++] = 0;
// #else
// 	buf[len++] = prpt->DL_to_UL_Guard_Time[band];
// #endif

// 	/*66. DL Off Guard Time, 1byte */
// #if PHASE0
// 	buf[len++] = 0;
// #else
// 	buf[len++] = prpt->DL_Off_Guard_Time[band];
// #endif

// 	/*67. UL to DL Guard Time, 1byte */
// #if PHASE0
// 	buf[len++] = 0;
// #else
// 	buf[len++] = prpt->UL_to_DL_Guard_Time[band];
// #endif

// 	/*68. UART Ref PWM, 2byte */
// #if PHASE0
// 	swap16 = swap2(6800);
// #else
// 	swap16 = swap2(prpt->uart_ref_pwm[band]);
// #endif
// 	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

// 	/*69. T_SYNC_0, 2byte */
// #if PHASE0
// 	swap16 = swap2(6900);
// #else
// 	swap16 = swap2(prpt->t_sync_0[band][0]);
// #endif
// 	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

// 	/*70. T_SYNC_0, 2byte */
// #if PHASE0
// 	swap16 = swap2(7000);
// #else
// 	swap16 = swap2(prpt->t_sync_0[band][1]);
// #endif
// 	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

// 	/* 71. Port Select, 1byte */
// #if PHASE0
// 	buf[len++] = 0;
// #else
// 	buf[len++] = prpt->port_select[band];
// #endif

// 	/*72. Alarm Duration, 2byte */
// #if PHASE0
// 	swap16 = swap2(7200);
// #else
// 	swap16 = swap2(prpt->alarm_duration[band]);
// #endif
// 	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

// 	/* 73. Boot Initialization, 1byte */
// #if PHASE0
// 	buf[len++] = 0;
// #else
// 	buf[len++] = prpt->boot_initialization[band];
// #endif

// 	/* 74. Is Booted, 1byte */
// #if PHASE0
// 	buf[len++] = 0;
// #else
// 	buf[len++] = prpt->is_booted[band];
// #endif

// 	/* 75. AGS_Status, 1byte */
// #if PHASE0
// 	buf[len++] = 0;
// #else
// 	buf[len++] = prpt->ags_status[band];
// #endif

// 	/* 76. AGS On/Off, 1byte */
// #if PHASE0
// 	buf[len++] = 0;
// #else
// 	buf[len++] = prpt->ags_onoff_stat[band];
// #endif

// 	/* 77. Service Availability, 1byte */
// #if PHASE0
// 	buf[len++] = 0;
// #else
// 	buf[len++] = prpt->service_availability[band];
// #endif

// 	/* 78. Sleep Mode On/Off, 1byte */
// #if PHASE0
// 	buf[len++] = 0;
// #else
// 	buf[len++] = prpt->sleep_mode_onoff[band];
// #endif

// 	/* 79. Gain Offset On/Off, 1byte */
// #if PHASE0
// 	buf[len++] = 0;
// #else
// 	buf[len++] = prpt->gain_offset_onoff[band];
// #endif

	/* length calculation */
	dlen = len - 13;
	dlen = swap2(dlen);
	memcpy((void *)&buf[11], (void *)&dlen, 2);

	crc=Generate_CRC((char *)&buf[4],len-4);
	crc = swap2(crc);
	memcpy((void *)&buf[len], (void *)&crc, 2); len+=2;		// CRC

//	unlock_repeater();
	return len;
}


/* MainCtrlReq()
 */
void MainCtrlReq(char *buf, short *source_id, short *dest_id, short *band)
{
	int						i;
	unsigned int 			len = 0;
	unsigned char 			mask[10];
	unsigned short			swap16;
	struct repeater_struct	*prpt;

//	lock_repeater();
	prpt = getRptDev();

	memcpy((void *)source_id, &buf[len], 3);
	len += 3;

	memcpy((void *)dest_id, &buf[len], 3);
	len += 3;

	/* 	1 Byte : Command	*/
	len += 1;

	/* 	2 Byte : Length	*/
	len += 2;

	/* Mask 1-10 : 10byte */
	for(i=0;i<10;i++)
		mask[i] = buf[len++];

	/*	Item 11: 1Byte : Reserved 	*/
	len+=1;

	/*	Item 12: 1. band select : 1Byte */
	*band = buf[len++];

	/* SB1 (Index 0) */

	// /* 13. SB1 DL HPA On/Off, 1byte */
	// if (mask[1] & 0x01) prpt->sys_dl_hpa_onoff[*band][0] = buf[len];
	// len+=1;

	// /* 14. SB1 DL S/D On/Off, 1byte */
	// if (mask[1] & 0x02) prpt->sys_dl_shutdown_onoff[*band][0] = buf[len];
	// len+=1;

	// /* 15. SB1 DL S/D Level, 2byte */
	// if (mask[1] & 0x04) {
	// 	memcpy((void *)&swap16, (void *)&buf[len], 2);
	// 	prpt->sys_dl_shutdown_level[*band][0] = (s16)swap2(swap16);
	// }
	// len+=2;

	// /* 16. SB1 DL ALC On/Off, 1byte */
	// if (mask[1] & 0x08) prpt->sys_dl_alc_onoff[*band][0] = buf[len];
	// len+=1;

	// /* 17. SB1 DL ALC Level, 2byte */
	// if (mask[1] & 0x10) {
	// 	memcpy((void *)&swap16, (void *)&buf[len], 2);
	// 	prpt->sys_dl_alc_level[*band][0] = (s16)swap2(swap16);
	// }
	// len+=2;

	// /* 18. SB1 DL ALC offset, 2byte */
	// if (mask[1] & 0x20) {
	// 	memcpy((void *)&swap16, (void *)&buf[len], 2);
	// 	prpt->sys_dl_alc_offset[*band][0] = (s16)swap2(swap16);
	// }
	// len+=2;

	// /* 19. SB1 DL SYS ATTN, 2byte */
	// if (mask[3] & 0x01) {
	// 	memcpy((void *)&swap16, (void *)&buf[len], 2);
	// 	prpt->sys_dl_sys_attn[*band][0] = (s16)swap2(swap16);
	// }
	// len+=2;

	// /* 20. SB1 DL AGS Atten, 2byte */
	// if (mask[3] & 0x04) {
	// 	memcpy((void *)&swap16, (void *)&buf[len], 2);
	// 	prpt->sys_ags_attn[*band][0] = (s16)swap2(swap16);
	// }
	// len+=2;

	// /* 21. SB1 AGS Level, 2byte */
	// if (mask[3] & 0x10) {
	// 	memcpy((void *)&swap16, (void *)&buf[len], 2);
	// 	prpt->sys_ags_level[*band][0] = (s16)swap2(swap16);
	// }
	// len+=2;

	// /* 22. SB1 UL HPA On/Off, 1byte */
	// if (mask[2] & 0x01) prpt->sys_ul_hpa_onoff[*band][0] = buf[len];
	// len+=1;

	// /* 23. SB1 UL S/D On/Off, 1byte */
	// if (mask[2] & 0x02) prpt->sys_ul_shutdown_onoff[*band][0] = buf[len];
	// len+=1;

	// /* 24. SB1 UL S/D Level, 2byte */
	// if (mask[2] & 0x04) {
	// 	memcpy((void *)&swap16, (void *)&buf[len], 2);
	// 	prpt->sys_ul_shutdown_level[*band][0] = (s16)swap2(swap16);
	// }
	// len+=2;

	// /* 25. SB1 UL ALC On/Off, 1byte */
	// if (mask[2] & 0x08) prpt->sys_ul_alc_onoff[*band][0] = buf[len];
	// len+=1;

	// /* 26. SB1 UL ALC Level, 2byte */
	// if (mask[2] & 0x10) {
	// 	memcpy((void *)&swap16, (void *)&buf[len], 2);
	// 	prpt->sys_ul_alc_level[*band][0] = (s16)swap2(swap16);
	// }
	// len+=2;

	// /* 27. SB1 UL ALC offset, 2byte */
	// if (mask[2] & 0x20) {
	// 	memcpy((void *)&swap16, (void *)&buf[len], 2);
	// 	prpt->sys_ul_alc_offset[*band][0] = (s16)swap2(swap16);
	// }
	// len+=2;

	// /* 28. SB1 UL SYS ATTN, 2byte */
	// if (mask[3] & 0x02) {
	// 	memcpy((void *)&swap16, (void *)&buf[len], 2);
	// 	prpt->sys_ul_sys_attn[*band][0] = (s16)swap2(swap16);
	// }
	// len+=2;

	// /* 29. SB1 UL_Sleep_Power, 2byte */
	// // No mask bit defined in user table
	// len+=2;

	// /* 30. SB1 Sleep Level, 2byte */
	// if (mask[9] & 0x01) {
	// 	memcpy((void *)&swap16, (void *)&buf[len], 2);
	// 	prpt->sys_sleep_level[*band][0] = (s16)swap2(swap16);
	// }
	// len+=2;


	// /* SB2 (Index 1) */

	// /* 31. SB2 DL HPA On/Off, 1byte */
	// if (mask[5] & 0x01) prpt->sys_dl_hpa_onoff[*band][1] = buf[len];
	// len+=1;

	// /* 32. SB2 DL S/D On/Off, 1byte */
	// if (mask[5] & 0x02) prpt->sys_dl_shutdown_onoff[*band][1] = buf[len];
	// len+=1;

	// /* 33. SB2 DL S/D Level, 2byte */
	// if (mask[5] & 0x04) {
	// 	memcpy((void *)&swap16, (void *)&buf[len], 2);
	// 	prpt->sys_dl_shutdown_level[*band][1] = (s16)swap2(swap16);
	// }
	// len+=2;

	// /* 34. SB2 DL ALC On/Off, 1byte */
	// if (mask[5] & 0x08) prpt->sys_dl_alc_onoff[*band][1] = buf[len];
	// len+=1;

	// /* 35. SB2 DL ALC Level, 2byte */
	// if (mask[5] & 0x10) {
	// 	memcpy((void *)&swap16, (void *)&buf[len], 2);
	// 	prpt->sys_dl_alc_level[*band][1] = (s16)swap2(swap16);
	// }
	// len+=2;

	// /* 36. SB2 DL ALC offset, 2byte */
	// if (mask[5] & 0x20) {
	// 	memcpy((void *)&swap16, (void *)&buf[len], 2);
	// 	prpt->sys_dl_alc_offset[*band][1] = (s16)swap2(swap16);
	// }
	// len+=2;

	// /* 37. SB2 DL SYS ATTN, 2byte */
	// if (mask[7] & 0x01) {
	// 	memcpy((void *)&swap16, (void *)&buf[len], 2);
	// 	prpt->sys_dl_sys_attn[*band][1] = (s16)swap2(swap16);
	// }
	// len+=2;

	// /* 38. SB2 DL AGS Atten, 2byte */
	// if (mask[3] & 0x08) {
	// 	memcpy((void *)&swap16, (void *)&buf[len], 2);
	// 	prpt->sys_ags_attn[*band][1] = (s16)swap2(swap16);
	// }
	// len+=2;

	// /* 39. SB2 AGS Level, 2byte */
	// if (mask[3] & 0x20) {
	// 	memcpy((void *)&swap16, (void *)&buf[len], 2);
	// 	prpt->sys_ags_level[*band][1] = (s16)swap2(swap16);
	// }
	// len+=2;

	// /* 40. SB2 UL HPA On/Off, 1byte */
	// if (mask[6] & 0x01) prpt->sys_ul_hpa_onoff[*band][1] = buf[len];
	// len+=1;

	// /* 41. SB2 UL S/D On/Off, 1byte */
	// if (mask[6] & 0x02) prpt->sys_ul_shutdown_onoff[*band][1] = buf[len];
	// len+=1;

	// /* 42. SB2 UL S/D Level, 2byte */
	// if (mask[6] & 0x04) {
	// 	memcpy((void *)&swap16, (void *)&buf[len], 2);
	// 	prpt->sys_ul_shutdown_level[*band][1] = (s16)swap2(swap16);
	// }
	// len+=2;

	// /* 43. SB2 UL ALC On/Off, 1byte */
	// if (mask[6] & 0x08) prpt->sys_ul_alc_onoff[*band][1] = buf[len];
	// len+=1;

	// /* 44. SB2 UL ALC Level, 2byte */
	// if (mask[6] & 0x10) {
	// 	memcpy((void *)&swap16, (void *)&buf[len], 2);
	// 	prpt->sys_ul_alc_level[*band][1] = (s16)swap2(swap16);
	// }
	// len+=2;

	// /* 45. SB2 UL ALC offset, 2byte */
	// if (mask[6] & 0x20) {
	// 	memcpy((void *)&swap16, (void *)&buf[len], 2);
	// 	prpt->sys_ul_alc_offset[*band][1] = (s16)swap2(swap16);
	// }
	// len+=2;

	// /* 46. SB2 UL SYS ATTN, 2byte */
	// if (mask[7] & 0x02) {
	// 	memcpy((void *)&swap16, (void *)&buf[len], 2);
	// 	prpt->sys_ul_sys_attn[*band][1] = (s16)swap2(swap16);
	// }
	// len+=2;

	// /* 47. SB1 Sleep Level (User says SB1 again?), 2byte */
	// if (mask[9] & 0x02) {
	// 	memcpy((void *)&swap16, (void *)&buf[len], 2);
	// 	prpt->sys_sleep_level[*band][1] = (s16)swap2(swap16); // Assuming this is for SB2
	// }
	// len+=2;

	// /* 48. AGS Manual On/Off, 1byte */
	// // No mask bit
	// len+=1;

	// /* 49. TDD Sync Path, 1byte */
	// if (mask[8] & 0x10) prpt->TDD_Sync_Path[*band] = buf[len];
	// len+=1;

	// /* 50. DL On Guard Time, 1byte */
	// if (mask[8] & 0x08) prpt->DL_On_Guard_Time[*band] = buf[len];
	// len+=1;

	// /* 51. DL to UL Guard Time, 1byte */
	// if (mask[8] & 0x04) prpt->DL_to_UL_Guard_Time[*band] = buf[len];
	// len+=1;

	// /* 52. DL Off Guard Time, 1byte */
	// if (mask[8] & 0x02) prpt->DL_Off_Guard_Time[*band] = buf[len];
	// len+=1;

	// /* 53. UL to DL Guard Time, 1byte */
	// if (mask[8] & 0x01) prpt->UL_to_DL_Guard_Time[*band] = buf[len];
	// len+=1;

	// /* 54. UART Ref PWM, 2byte */
	// if (mask[9] & 0x10) {
	// 	memcpy((void *)&swap16, (void *)&buf[len], 2);
	// 	prpt->uart_ref_pwm[*band] = swap2(swap16);
	// }
	// len+=2;

	// /* 55. T_SYNC_0, 2byte */
	// if (mask[9] & 0x04) {
	// 	memcpy((void *)&swap16, (void *)&buf[len], 2);
	// 	prpt->t_sync_0[*band][0] = swap2(swap16);
	// }
	// len+=2;

	// /* 56. T_SYNC_0, 2byte */
	// if (mask[9] & 0x08) {
	// 	memcpy((void *)&swap16, (void *)&buf[len], 2);
	// 	prpt->t_sync_0[*band][1] = swap2(swap16);
	// }
	// len+=2;

	// /* 57. Port Select, 1byte */
	// if (mask[9] & 0x20) prpt->port_select[*band] = buf[len];
	// len+=1;

	// /* Path On/Off (Mask 5) */
	// if (mask[4] & 0x01) prpt->sys_dl_path_onoff[*band][0] = 1; else if (mask[4] & 0x01) prpt->sys_dl_path_onoff[*band][0] = 0; // Logic needs care if bits imply ON or OFF.
	// // The user table says "1: Control, 0: Hold" for mask.
	// // But mask[4] bit 0x01 is "DL Path On/Off SB1".
	// // This usually means if bit is 1, take the value from somewhere?
	// // But there is no Item for Path On/Off in the 13-57 list.
	// // Maybe it's directly in the mask? No, that's unusual.
	// // Ah, I'll ignore Mask 5 for now as there are no corresponding Items.

	// /* Save Control Info */
	// if (mask[0] != 0 || mask[1] != 0 || mask[2] != 0 || mask[3] != 0 ||
	//     mask[4] != 0 || mask[5] != 0 || mask[6] != 0 || mask[7] != 0  || mask[8] != 0 || mask[9] != 0) {
	// 	saveRepeaterInfo(prpt);
	// }
//	unlock_repeater();
}
void SysStatReq(char *buf, int *source_id, int *dest_id, short *band)
{
	unsigned int len = 0;

	/* 3 Bytes : Source Id */
	*source_id = ((unsigned char)buf[len]) | ((unsigned char)buf[len + 1] << 8) |
	             ((unsigned char)buf[len + 2] << 16);
	len += 3;

	/* 3 Bytes : Destination ID */
	*dest_id = ((unsigned char)buf[len]) | ((unsigned char)buf[len + 1] << 8) |
	           ((unsigned char)buf[len + 2] << 16);
	len += 3;

	/* 1 Byte : Command */
	len += 1;

	/* 2 Byte : Length */
	len += 2;

	/* Band */
	*band = (unsigned char)buf[len++];
	if (*band >= MAX_BAND) *band = 0;
}

int SysStatAck(char *buf, int source_id, int dest_id, short band, unsigned cmd)
{
	unsigned short len = 0;
	unsigned short dlen;
	unsigned char sync = 0x16;
	unsigned short crc, swap16;
	int i;
	struct repeater_struct *prpt;
	// struct ics_struct		*idev;
	unsigned int swap32;

	// prpt = getRptDev();
	// idev = getIcsDev(band, 0);

	for (i = 0; i < 4; i++) buf[len++] = sync;

	/* Source ID (Response Source = Request Dest) */
	buf[len++] = (dest_id) & 0xFF;
	buf[len++] = (dest_id >> 8) & 0xFF;
	buf[len++] = (dest_id >> 16) & 0xFF;

	/* Dest ID (Response Dest = Request Source) */
	buf[len++] = (source_id) & 0xFF;
	buf[len++] = (source_id >> 8) & 0xFF;
	buf[len++] = (source_id >> 16) & 0xFF;

	/* Command type (1 byte) */
	buf[len++] = cmd;

	/* length (2 bytes) - placeholder */
	len += 2;

#if 0
	/*	Body */

	/*1. BAND0 Alive, 1byte */
	buf[len++] = 1; // prpt->repeater_desc[0].alive;

	/*2. BAND1 Alive, 1byte */
	buf[len++] = 1; // prpt->repeater_desc[1].alive;

	/*3. BAND2 Alive, 1byte */
	buf[len++] = 1; // prpt->repeater_desc[2].alive;

	/*4. BAND0 Name, 16byte */
	for(i=0;i<16;i++)
		buf[len++] = 0x0; //prpt->repeater_desc[0].bname[i];

	/*5. BAND1 Name, 16byte */
	for(i=0;i<16;i++)
		buf[len++] = 0x0; //prpt->repeater_desc[1].bname[i];

	/*6. BAND2 Name, 16byte */
	for(i=0;i<16;i++)
		buf[len++] = 0x0; //prpt->repeater_desc[2].bname[i];

	/*7. BAND0 SB0 Type, 1byte */
	buf[len++] = 1; // prpt->repeater_desc[0].type[0];

	/*8. BAND0 SB1 Type, 1byte */
	buf[len++] = 1; // prpt->repeater_desc[0].type[1];

	/*9. BAND1 SB0 Type, 1byte */
	buf[len++] = 1; // prpt->repeater_desc[1].type[0];

	/*10. BAND1 SB1 Type, 1byte */
	buf[len++] = 1; // prpt->repeater_desc[1].type[1];

	/*11. BAND2 SB0 Type, 1byte */
	buf[len++] = 1; // prpt->repeater_desc[2].type[0];

	/*12. BAND2 SB1 Type, 1byte */
	buf[len++] = 1; // prpt->repeater_desc[2].type[1];

	/*13. BAND0 SB0 Name, 16byte */
	for(i=0;i<16;i++)
		buf[len++] = 0x0; //prpt->repeater_desc[0].sname[0][i];

	/*14. BAND0 SB1 Name, 16byte */
	for(i=0;i<16;i++)
		buf[len++] = 0x0; //prpt->repeater_desc[0].sname[1][i];

	/*15. BAND1 SB0 Name, 16byte */
	for(i=0;i<16;i++)
		buf[len++] = 0x0; //prpt->repeater_desc[1].sname[0][i];

	/*16. BAND1 SB1 Name, 16byte */
	for(i=0;i<16;i++)
		buf[len++] = 0x0; //prpt->repeater_desc[1].sname[1][i];

	/*17. BAND2 SB0 Name, 16byte */
	for(i=0;i<16;i++)
		buf[len++] = 0x0; //prpt->repeater_desc[2].sname[0][i];

	/*18. BAND2 SB1 Name, 16byte */
	for(i=0;i<16;i++)
		buf[len++] = 0x0; //prpt->repeater_desc[2].sname[1][i];

	/*19. BAND dl_output_upper, 2byte */
#if PHASE0
	swap16 = swap2(1900);
#else
	swap16 = swap2(prpt->sys_dl_output_upper[band]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*20. BAND dl_output_lower, 2byte */
#if PHASE0
	swap16 = swap2(2000);
#else
	swap16 = swap2(prpt->sys_dl_output_lower[band]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*21. BAND dl_input_upper, 2byte */
#if PHASE0
	swap16 = swap2(2100);
#else
	swap16 = swap2(prpt->sys_dl_input_upper[band]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*22. BAND dl input_lower, 2byte */
#if PHASE0
	swap16 = swap2(2200);
#else
	swap16 = swap2(prpt->sys_dl_input_lower[band]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*23. BAND dl_iso_limit, 2byte */
#if PHASE0
	swap16 = swap2(2300);
#else
	swap16 = swap2(prpt->sys_dl_iso_limit[band]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*24. BAND  ul_output_upper, 2byte */
#if PHASE0
	swap16 = swap2(2400);
#else
	swap16 = swap2(prpt->sys_ul_output_upper[band]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*25. BAND ul_input_upper, 2byte */
#if PHASE0
	swap16 = swap2(2500);
#else
	swap16 = swap2(prpt->sys_ul_input_upper[band]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*26. BAND SB1 ul_iso_limit, 2byte */
#if PHASE0
	swap16 = swap2(2600);
#else
	swap16 = swap2(prpt->sys_ul_iso_limit[band]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;


	/*27. BAND SB1 dl_output_upper_alarm, 1byte */
	buf[len++] = prpt->sys_dl_output_upper_alarm[band];

	/*28. BAND SB1 dl_output_lower_alarm, 1byte */
	buf[len++] = prpt->sys_dl_output_lower_alarm[band];

	/*29. BAND SB1 dl_input_upper_alarm, 1byte */
	buf[len++] = prpt->sys_dl_input_upper_alarm[band];

	/*30. BAND SB1 dl_input_lower_alarm, 1byte */
	buf[len++] = prpt->sys_dl_input_lower_alarm[band];

	/*31. BAND SB1 dl_iso_alarm, 1byte */
	buf[len++] = prpt->sys_dl_iso_alarm[band];

	/*32. BAND SB1 ul_output_upper_alarm, 1byte */
	buf[len++] = prpt->sys_ul_output_upper_alarm[band];

	/*33. BAND SB1 ul_input_lower_alarm, 1byte */
	buf[len++] = prpt->sys_ul_input_upper_alarm[band];

	/*34. BAND SB1 ul_iso_alarm, 1byte */
	buf[len++] = prpt->sys_ul_iso_alarm[band];

	/*35. BAND dl_dnc_gain, 2byte */
#if PHASE0
	swap16 = swap2(3500);
#else
	swap16 = swap2(prpt->sys_dl_dnc_gain[band]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*36. BAND dl_upc_gain, 2byte */
#if PHASE0
	swap16 = swap2(3600);
#else
	swap16 = swap2(prpt->sys_dl_upc_gain[band]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*37. BAND SB0 dl_dnc_gain_offset, 2byte */
#if PHASE0
	swap16 = swap2(3700);
#else
	swap16 = swap2(prpt->sys_dl_dnc_gain_offset[band][0]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*38. BAND SB1 dl_dnc_gain_offset, 2byte */
#if PHASE0
	swap16 = swap2(3800);
#else
	swap16 = swap2(prpt->sys_dl_dnc_gain_offset[band][1]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*39. BAND SB0 dl_upc_gain_offset, 2byte */
#if PHASE0
	swap16 = swap2(3900);
#else
	swap16 = swap2(prpt->sys_dl_upc_gain_offset[band][0]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*40. BAND SB1 dl_upc_gain_offset, 2byte */
#if PHASE0
	swap16 = swap2(4000);
#else
	swap16 = swap2(prpt->sys_dl_upc_gain_offset[band][1]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*41. BAND ul_dnc_gain, 2byte */
#if PHASE0
	swap16 = swap2(4100);
#else
	swap16 = swap2(prpt->sys_ul_dnc_gain[band]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*42. BAND ul_upc_gain, 2byte */
#if PHASE0
	swap16 = swap2(4200);
#else
	swap16 = swap2(prpt->sys_ul_upc_gain[band]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*43. BAND ul_dnc_gain_offset, 2byte */
#if PHASE0
	swap16 = swap2(4300);
#else
	swap16 = swap2(prpt->sys_ul_dnc_gain_offset[band][0]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*44. BAND ul_dnc_gain_offset, 2byte */
#if PHASE0
	swap16 = swap2(4300);
#else
	swap16 = swap2(prpt->sys_ul_dnc_gain_offset[band][1]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*45. BAND ul_upc_gain_offset, 2byte */
#if PHASE0
	swap16 = swap2(4500);
#else
	swap16 = swap2(prpt->sys_ul_upc_gain_offset[band][0]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*46. BAND ul_upc_gain_offset, 2byte */
#if PHASE0
	swap16 = swap2(4600);
#else
	swap16 = swap2(prpt->sys_ul_upc_gain_offset[band][1]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*47. BAND dl DNC ATTN OFFSET, 2byte */
#if PHASE0
	swap16 = swap2(4700);
#else
	swap16 = swap2(prpt->sys_dl_dnc_attn_offset[band][SB0]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*48. BAND dl_dnc_attn_fixed, 2byte */
#if PHASE0
	swap16 = swap2(4800);
#else
	swap16 = swap2(prpt->sys_dl_dnc_attn[band][0]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*49. BAND DL DNC ALC ATTN, 2byte */
#if PHASE0
	swap16 = swap2(4900);
#else
	swap16 = swap2(prpt->sys_dl_dnc_alc_attn[band]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*50. BAND DL UPC SYS ATTN, 2byte */
#if PHASE0
	swap16 = swap2(5000);
#else
	swap16 = swap2(prpt->sys_dl_upc_sys_attn[band]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*51. BAND DL UPC SYS ATTN, 2byte */
#if PHASE0
	swap16 = swap2(5100);
#else
	swap16 = swap2(prpt->sys_dl_upc_ilc_attn[band]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*52. BAND dl_upc_attn_fixed, 2byte */
#if PHASE0
	swap16 = swap2(5200);
#else
	swap16 = swap2(prpt->sys_dl_upc_attn[band]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*53. BAND DL UPC ATTN OFFSET, 2byte */
#if PHASE0
	swap16 = swap2(5300);
#else
	swap16 = swap2(prpt->sys_dl_upc_attn_offset[band]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*54. BAND SB0 DL DSP ALC ATTN, 2byte */
#if PHASE0
	swap16 = swap2(5400);
#else
	swap16 = swap2(prpt->sys_dl_dsp_alc_attn[band][0]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*55. BAND SB0 DL DSP ILC, 2byte */
#if PHASE0
	swap16 = swap2(5500);
#else
	swap16 = swap2(prpt->sys_dl_dsp_ilc_attn[band][0]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2);
	len+=2;

	/*56. BAND SB0 DL DSP SYS ATTN, 2byte */
#if PHASE0
	swap16 = swap2(5600);
#else
	swap16 = swap2(prpt->sys_dl_dsp_sys_attn[band][0]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*57. BAND SB0 DL DSP SSAW ATTN, 2byte */
#if PHASE0
	swap16 = swap2(5700);
#else
	swap16 = swap2(prpt->sys_dl_dsp_ssaw_attn[band][0]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*58. BAND SB1 DL DSP ALC ATTN, 2byte */
#if PHASE0
	swap16 = swap2(5800);
#else
	swap16 = swap2(prpt->sys_dl_dsp_alc_attn[band][1]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*59. BAND SB1 DL DSP ILC, 2byte */
#if PHASE0
	swap16 = swap2(5900);
#else
	swap16 = swap2(prpt->sys_dl_dsp_ilc_attn[band][1]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2);
	len+=2;

	/*60. BAND SB1 DL DSP SYS ATTN, 2byte */
#if PHASE0
	swap16 = swap2(6000);
#else
	swap16 = swap2(prpt->sys_dl_dsp_sys_attn[band][1]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*61. BAND SB1 DL DSP SSAW ATTN, 2byte */
#if PHASE0
	swap16 = swap2(6100);
#else
	swap16 = swap2(prpt->sys_dl_dsp_ssaw_attn[band][1]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*62. BAND ul DNC ATTN OFFSET, 2byte */
#if PHASE0
	swap16 = swap2(6200);
#else
	swap16 = swap2(prpt->sys_ul_dnc_attn_offset[band][0]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*63. BAND ul_dnc_attn_fixed, 2byte */
#if PHASE0
	swap16 = swap2(6300);
#else
	swap16 = swap2(prpt->sys_ul_dnc_attn[band][0]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*64. BAND ul DNC ALC ATTN, 2byte */
#if PHASE0
	swap16 = swap2(6400);
#else
	swap16 = swap2(prpt->sys_ul_dnc_alc_attn[band]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*65. BAND ul UPC SYS ATTN, 2byte */
#if PHASE0
	swap16 = swap2(6500);
#else
	swap16 = swap2(prpt->sys_ul_upc_sys_attn[band]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*66. BAND ul UPC ILC ATTN, 2byte */
#if PHASE0
	swap16 = swap2(6600);
#else
	swap16 = swap2(prpt->sys_ul_upc_ilc_attn[band]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*67. BAND ul_upc_attn_fixed, 2byte */
#if PHASE0
	swap16 = swap2(6700);
#else
	swap16 = swap2(prpt->sys_ul_upc_attn[band]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*68. BAND ul UPC ATTN OFFSET, 2byte */
#if PHASE0
	swap16 = swap2(6800);
#else
	swap16 = swap2(prpt->sys_ul_upc_attn_offset[band]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;


	/*69. BAND SB0 ul DSP ALC ATTN, 2byte */
#if PHASE0
	swap16 = swap2(6900);
#else
	swap16 = swap2(prpt->sys_ul_dsp_alc_attn[band][0]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*70. BAND SB0 ul DSP ILC, 2byte */
#if PHASE0
	swap16 = swap2(7000);
#else
	swap16 = swap2(prpt->sys_ul_dsp_ilc_attn[band][0]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2);
	len+=2;

	/*71. BAND SB0 ul DSP SYS ATTN, 2byte */
#if PHASE0
	swap16 = swap2(7100);
#else
	swap16 = swap2(prpt->sys_ul_dsp_sys_attn[band][0]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*72. BAND SB0 ul DSP SSAW ATTN, 2byte */
#if PHASE0
	swap16 = swap2(7200);
#else
	swap16 = swap2(prpt->sys_ul_dsp_ssaw_attn[band][0]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*73. BAND SB1 ul DSP ALC ATTN, 2byte */
#if PHASE0
	swap16 = swap2(7300);
#else
	swap16 = swap2(prpt->sys_ul_dsp_alc_attn[band][1]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*74. BAND SB1 ul DSP ILC, 2byte */
#if PHASE0
	swap16 = swap2(7400);
#else
	swap16 = swap2(prpt->sys_ul_dsp_ilc_attn[band][1]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2);
	len+=2;

	/*75. BAND SB1 ul DSP SYS ATTN, 2byte */
#if PHASE0
	swap16 = swap2(7500);
#else
	swap16 = swap2(prpt->sys_ul_dsp_sys_attn[band][1]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*76. BAND SB1 ul DSP SSAW ATTN, 2byte */
#if PHASE0
	swap16 = swap2(7600);
#else
	swap16 = swap2(prpt->sys_ul_dsp_ssaw_attn[band][1]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;


	/*77. BAND DL PLL Control , 4byte*/
#if PHASE0
	swap32 = swap4(77000);
#else
	swap32 = swap4(prpt->sys_dl_local[band]);
#endif
	memcpy((void *)&buf[len], (void *)&swap32, 4); len+=4;

	/*78. BAND UL PLL Control , 4byte*/
#if PHASE0
	swap32 = swap4(78000);
#else
	swap32 = swap4(prpt->sys_ul_local[band]);
#endif
	memcpy((void *)&buf[len], (void *)&swap32, 4); len+=4;

	/*79. BAND ICS On/Off, 1byte */
	buf[len++] = prpt->sys_ics_onoff[band];

	/*80. BAND ILC On/Off, 1byte */
	buf[len++] = prpt->sys_ilc_onoff[band];

	/*81. BAND Xth, 2byte */
#if PHASE0
	swap16 = swap2(8100);
#else
	swap16 = swap2(prpt->sys_xth[band]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*82. BAND Delay, 2byte */
#if PHASE0
	swap16 = swap2(8200);
#else
	swap16 = swap2(prpt->sys_delay[band]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*83. BAND TOTAL DL SB0 ALC PAPR Control , 2byte */
#if PHASE0
	swap16 = swap2(8300);
#else
	swap16 = swap2(prpt->sys_dl_alc_papr[band][0]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*84. BAND TOTAL DL SB1 ALC PAPR Control , 2byte */
#if PHASE0
	swap16 = swap2(8400);
#else
	swap16 = swap2(prpt->sys_dl_alc_papr[band][1]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*85. DL SB0 PAPR, 2byte */
#if PHASE0
	swap16 = swap2(8500);
#else
	swap16 = swap2(idev->dl_papr[0]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*86. DL SB1 PAPR, 2byte */
#if PHASE0
	swap16 = swap2(8600);
#else
	swap16 = swap2(idev->dl_papr[1]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*87. DL Total output power offset, 2byte */
#if PHASE0
	swap16 = swap2(8700);
#else
	swap16 = swap2(prpt->sys_dl_output_pwr_tot_offset[band]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*88. UL Total output power offset, 2byte */
#if PHASE0
	swap16 = swap2(8800);
#else
	swap16 = swap2(prpt->sys_ul_output_pwr_tot_offset[band]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;


	/*89. DL Out Band Limit, 2byte */
#if PHASE0
	swap16 = swap2(8900);
#else
	swap16 = swap2(prpt->sys_dl_outband_limit[band]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*90. UL Out Band Limit, 2byte */
#if PHASE0
	swap16 = swap2(9000);
#else
	swap16 = swap2(prpt->sys_ul_outband_limit[band]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*91. BAND DL Out Band alarm, 1byte */
	buf[len++] = prpt->sys_dl_outband_alarm[band];

	/*92. BAND UL Out Band alarm, 1byte */
	buf[len++] = prpt->sys_ul_outband_alarm[band];

	/*93. 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓 책占승졗�힋쨔챘�쑣맡��쒋꽓 (-12 책占승졗э옙�꽓챙�쒋꽓 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗�쩔쩍 책占승졗�힋쨔챘�쑣맡��쒋꽓책占승졗э옙�꽓챙�쒋꽓 책占승졗�힋쨔챘�쑣맡��쒋꽓 책占승졗р�뮤�챘占승걘��쒋꽓 챙짼�쑦ο옙혻챙占썩꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓 책占승졗э옙�꽓챙�쒋꽓책占승졗�흸�씳р�≤시��쒋꽓책占승졗э옙�꽓챙�쒋꽓), 2byte */
#if PHASE0
	swap16 = swap2(9300);
#else
	swap16 = swap2((prpt->temperature - TEMP_ALARM_OFFSET)*100);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	//94. 책占승졗�힋쨔챘�쑣맡��쒋꽓 High, 2byte */
#if PHASE0
	swap16 = swap2(9400);
#else
	swap16 = swap2(prpt->temp_high*100);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*95. 책占승졗�힋쨔챘�쑣맡��쒋꽓 Alarm, 1byte */
	buf[len++] = prpt->temperature_alarm;

	/*96. Sleep Period, 2byte */
#if PHASE0
	swap16 = swap2(9600);
#else
	swap16 = swap2(prpt->sleep_period[band]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*97. DL SB0 ALC Level offset, 2byte */
#if PHASE0
	swap16 = swap2(9700);
#else
	//swap16 = swap2(prpt->sys_dl_alc_level_offset[band][SB0]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*98. DL SB1 ALC Level offset, 2byte */
#if PHASE0
	swap16 = swap2(9800);
#else
	//swap16 = swap2(prpt->sys_dl_alc_level_offset[band][SB1]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*99. UL SB0 ALC Level offset, 2byte */
#if PHASE0
	swap16 = swap2(9900);
#else
	//swap16 = swap2(prpt->sys_ul_alc_level_offset[band][SB0]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*100. UL SB1 ALC Level offset, 2byte */
#if PHASE0
	swap16 = swap2(10000);
#else
	//swap16 = swap2(prpt->sys_ul_alc_level_offset[band][SB1]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*101. Temp offset, 2byte */
#if PHASE0
	swap16 = swap2(10000);
#else
	swap16 = swap2(prpt->temp_offset);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*102. ILC Window, 2byte */
#if PHASE0
	swap16 = swap2(10000);
#else
	swap16 = swap2(prpt->ilc_window[band]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*103. Doppler Delay SB0, 2byte */
#if PHASE0
	swap16 = swap2(10000);
#else
	swap16 = swap2(prpt->doppler_delay[band][SB0]*100);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*104. Doppler Delay SB1, 2byte */
#if PHASE0
	swap16 = swap2(10000);
#else
	swap16 = swap2(prpt->doppler_delay[band][SB1]*100);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*105. DL DNC Temp Offset, 2byte */
#if PHASE0
	swap16 = swap2(10000);
#else
	//swap16 = swap2(prpt->dl_dnc_temp_offest[band]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*106. UL DNC Temp Offset, 2byte */
#if PHASE0
	swap16 = swap2(10000);
#else
	//swap16 = swap2(prpt->ul_dnc_temp_offest[band]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*107. Alarm Mask, 2byte */
#if PHASE0
	swap16 = swap2(10000);
#else
	//swap16 = swap2(prpt->alarm_mask1[band]);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/*108. 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓 책占승졗�힋쨔챘�쑣맡��쒋꽓 ( 책占승졗�힋쨔챘�쑣맡��쒋꽓책占승졗р�뮤�챘占승걘��쒋꽓책占승졗э옙�꽓챙�쒋꽓 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓 책占승졗�힋쨔챘�쑣맡��쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓 책占승졗э옙�꽓챙�쒋꽓책占승졗р�뮤맡ヂ뜯�왗�큄쨍챙�쒋꽓 책占승졗�흸짤챗쨀짚챙�쒋꽓책占승졗р�뮤ㅓヂ㈑늘р�왙�, 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓 책占승졗р�뮤셌ぢ꼲㉲モ�졻�싀��쒋꽓 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓), 2byte */
#if PHASE0
	swap16 = swap2(3000);
#else
	swap16 = swap2(prpt->temperature*100);
#endif
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
#endif
	/* length */
	dlen = len-8-5;
	dlen = swap2(dlen);
	memcpy((void *)&buf[11], (void *)&dlen, 2);

	crc=Generate_CRC((char *)&buf[4],len-4);
	crc = swap2(crc);
	memcpy((void *)&buf[len], (void *)&crc, 2); len+=2;		// CRC

	return (len);
}




/* SysCtrlReq()
 */
void SysCtrlReq(char *buf, int *source_id, int *dest_id, short *band)
{
	int						i;
	unsigned int 			swap32;
	unsigned int 			len = 0;
	unsigned char 			mask[10];
	unsigned short			swap16;
	struct repeater_struct	*prpt;
	struct ics_struct		*idev;
	int 					delay;
	static char 			flag =0;
	char				fname[23];
	char				flink[23];
	char				ftype[23];

	prpt = getRptDev();

	/* 3 Bytes : Source Id */
	*source_id = ((unsigned char)buf[len]) | ((unsigned char)buf[len + 1] << 8) |
	             ((unsigned char)buf[len + 2] << 16);
	len += 3;

	/* 3 Bytes : Destination ID */
	*dest_id = ((unsigned char)buf[len]) | ((unsigned char)buf[len + 1] << 8) |
	           ((unsigned char)buf[len + 2] << 16);
	len += 3;

	/* 	1 Byte : Command	*/
	len += 1;

	/* 	2 Byte : Length	*/
	len += 2;
#if 0

	/*	band select : 1Byte */
	*band = buf[len++];
	idev = getIcsDev(*band,0);


	/* Mask : 16byte */
	for(i=0;i<8;i++)
		mask[i] = buf[len++];

	/* 10. Temp High limit					 2byte */
	if (mask[3] & 0x80) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->temp_high = (s16)swap2(swap16);
		prpt->temp_high /= 100;
	}
	len+=2;
	/* 11. DL Output upper                   2byte */
	if (mask[2] & 0x01) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->sys_dl_output_upper[*band] = (s16)swap2(swap16);
	}
	len+=2;
	/* 12. DL Output Lower                   2byte */
	if (mask[2] & 0x02) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->sys_dl_output_lower[*band] = (s16)swap2(swap16);
	}
	len+=2;
	/* 13. DL Input upper                    2byte */
	if (mask[2] & 0x04) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->sys_dl_input_upper[*band] = (s16)swap2(swap16);
	}
	len+=2;
	/* 14. DL Input Lower                    2byte */
	if (mask[2] & 0x08) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->sys_dl_input_lower[*band] = (s16)swap2(swap16);
	}
	len+=2;
	/* 15. DL Isolation limit                2byte */
	if (mask[2] & 0x10) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->sys_dl_iso_limit[*band] = (s16)swap2(swap16);
	}
	len+=2;
	/* 16. UL Output upper                   2byte */
	if (mask[2] & 0x20) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->sys_ul_output_upper[*band] = (s16)swap2(swap16);
	}
	len+=2;
	/* 17. UL Input upper                    2byte */
	if (mask[2] & 0x40) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->sys_ul_input_upper[*band] = (s16)swap2(swap16);
	}
	len+=2;
	/* 18. UL Isolation limit                2byte */
	if (mask[2] & 0x80) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->sys_ul_iso_limit[*band] = (s16)swap2(swap16);
	}
	len+=2;
	/* 19. DL Out Band Limit                 2byte */
	if (mask[1] & 0x40) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->sys_dl_outband_limit[*band] = (s16)swap2(swap16);
	}
	len+=2;
	/* 20. UL Out Band Limit                 2byte */
	if (mask[1] & 0x80) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->sys_ul_outband_limit[*band] = (s16)swap2(swap16);
	}
	len+=2;
	/* 21. ICS On/Off                        1byte */
	if (mask[0] & 0x04) {
		prpt->sys_ics_onoff[*band] = buf[len];
//		setIcsOnOff(idev, SB0, DL, prpt->sys_ics_onoff[*band]);
//	  setIcsOnOff(idev, SB1, DL, prpt->sys_ics_onoff[*band]);
//	  setIcsOnOff(idev, SB0, UL, prpt->sys_ics_onoff[*band]);
//		setIcsOnOff(idev, SB1, UL, prpt->sys_ics_onoff[*band]);
	}
	len+=1;
	/* 22. ILC On/Off                        1byte */
	if (mask[0] & 0x08) {
		prpt->sys_ilc_onoff[*band] = buf[len];

	}
	len+=1;
	/* 23. Xth                               2byte */
	if (mask[0] & 0x10) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->sys_xth[*band] = (s16)swap2(swap16);
	}
	len+=2;
	/* 24. Delay                             2byte */
	if (mask[0] & 0x20) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->sys_delay[*band] = swap2(swap16);
//		prpt->sys_delay[*band] = prpt->sys_delay[*band]*10; // 3.5=>350=> 350*10
//		prpt->sys_delay[*band] /= 33; // 3500/33	=
		//setLteDelay1(lfdev, lfdev->delay1 + delay);
	}
	len+=2;
	/* 25. SB1/SB2 DL DNC RF ATT OFFSET      2byte */
	if (mask[1] & 0x01) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		//if((s16)swap2(swap16) > 500)
		//	prpt->sys_dl_dnc_attn_offset = 500;
		//else
		prpt->sys_dl_dnc_attn_offset[*band][SB0] = (s16)swap2(swap16);
		//confFwdDncAttn(*band,1);
	}
	len+=2;
	/* 26. SB1/SB2 DL UPC RF ATT OFFSET      2byte */
	if (mask[1] & 0x02) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		//if((s16)swap2(swap16) > 500)
		//	prpt->sys_dl_upc_attn_offset = 500;
		//else
		prpt->sys_dl_upc_attn_offset[*band] = (s16)swap2(swap16);
		//confFwdUpcAttn(*band,1);
	}
	len+=2;
	/* 27. SB1/SB2 UL DNC RF ATT OFFSET      2byte */
	if (mask[1] & 0x04) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		//if((s16)swap2(swap16) > 500)
		//	prpt->sys_ul_dnc_attn_offset = 500;
		//else
		prpt->sys_ul_dnc_attn_offset[*band][0] = (s16)swap2(swap16);
		//confRvsDncAttn(*band,1);
	}
	len+=2;
	/* 28. SB1/SB2 UL UPC RF ATT OFFSET      2byte */
	if (mask[1] & 0x08) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		//if((s16)swap2(swap16) > 500)
		//	prpt->sys_ul_upc_attn_offset = 500;
		//else
		prpt->sys_ul_upc_attn_offset[*band] = (s16)swap2(swap16);
		//confRvsUpcAttn(*band,1);
	}
	len+=2;
	/* 29. DL DNC RF Fixed ATTN(System챙째쩍)    2byte */
	if (mask[3] & 0x01) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);

		if((s16)swap2(swap16) > 3000)
			prpt->sys_dl_dnc_attn[*band][0] = 3000;
		else
			prpt->sys_dl_dnc_attn[*band][0] = (s16)swap2(swap16);
		//mon_setRfAttn(*band,DL,prpt->sys_dl_dnc_attn[*band]);
	}
	len+=2;
	/* 30. DL UPC RF Fixed ATTN(System챙째쩍)    2byte */
	if (mask[3] & 0x02) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		if((s16)swap2(swap16) > 3000)
			prpt->sys_dl_upc_attn[*band]=3000;
		else
			prpt->sys_dl_upc_attn[*band] = (s16)swap2(swap16);
		//confFwdUpcAttn(*band,1);
	}
	len+=2;
	/* 31. UL DNC RF Fixed ATTN(System챙째쩍)    2byte */
	if (mask[3] & 0x04) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		if((s16)swap2(swap16) > 3000)
			prpt->sys_ul_dnc_attn[*band][0]=3000;
		else
			prpt->sys_ul_dnc_attn[*band][0] = (s16)swap2(swap16);
//		confIcsSleepOn(*band, SB0, prpt->sys_ul_sleep_onoff[*band], prpt->sys_sleep_level[*band][SB0], prpt->sys_ul_dnc_gain[*band], prpt->sys_ul_dnc_gain_offset[*band][SB0], prpt->sys_ul_dnc_attn[*band]);
//		confIcsSleepOn(*band, SB1, prpt->sys_ul_sleep_onoff[*band], prpt->sys_sleep_level[*band][SB1], prpt->sys_ul_dnc_gain[*band], prpt->sys_ul_dnc_gain_offset[*band][SB1], prpt->sys_ul_dnc_attn[*band]);

	}
	len+=2;
	/* 32. UL UPC RF Fixed ATTN(System챙째쩍)    2byte */
	if (mask[3] & 0x08) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		if((s16)swap2(swap16) > 3000)
			prpt->sys_ul_upc_attn[*band]=3000;
		else
			prpt->sys_ul_upc_attn[*band] = (s16)swap2(swap16);
		//confRvsUpcAttn(*band,1);
	}
	len+=2;
	/* 33. DL DNC Gain                       2byte */
	if (mask[4] & 0x01) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->sys_dl_dnc_gain[*band][0] = (s16)swap2(swap16);
	}
	len+=2;
	/* 34. DL UPC Gain                       2byte */
	if (mask[4] & 0x02) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->sys_dl_upc_gain[*band][0] = (s16)swap2(swap16);
	}
	len+=2;
	/* 35. UL DNC Gain                       2byte */
	if (mask[4] & 0x04) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->sys_ul_dnc_gain[*band][0] = (s16)swap2(swap16);
//		confIcsSleepOn(*band, SB0, prpt->sys_ul_sleep_onoff[*band], prpt->sys_sleep_level[*band][SB0], prpt->sys_ul_dnc_gain[*band], prpt->sys_ul_dnc_gain_offset[*band][SB0], prpt->sys_ul_dnc_attn[*band]);
//		confIcsSleepOn(*band, SB1, prpt->sys_ul_sleep_onoff[*band], prpt->sys_sleep_level[*band][SB1], prpt->sys_ul_dnc_gain[*band], prpt->sys_ul_dnc_gain_offset[*band][SB1], prpt->sys_ul_dnc_attn[*band]);
	}
	len+=2;
	/* 36. UL UPC Gain                       2byte */
	if (mask[4] & 0x08) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->sys_ul_upc_gain[*band][0] = (s16)swap2(swap16);
	}
	len+=2;
	/* 37. SB1 DL DNC Offset                 2byte */
	if (mask[5] & 0x01) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->sys_dl_dnc_gain_offset[*band][0] = (s16)swap2(swap16);
	}
	len+=2;
	/* 38. SB1 DL UPC Offset                 2byte */
	if (mask[5] & 0x02) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->sys_dl_upc_gain_offset[*band][0] = (s16)swap2(swap16);
	}
	len+=2;
	/* 39. SB1 UL DNC Offset                 2byte */
	if (mask[5] & 0x04) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->sys_ul_dnc_gain_offset[*band][0] = (s16)swap2(swap16);
//		confIcsSleepOn(*band, SB0, prpt->sys_ul_sleep_onoff[*band], prpt->sys_sleep_level[*band][SB0], prpt->sys_ul_dnc_gain[*band], prpt->sys_ul_dnc_gain_offset[*band][SB0], prpt->sys_ul_dnc_attn[*band]);
//		confIcsSleepOn(*band, SB1, prpt->sys_ul_sleep_onoff[*band], prpt->sys_sleep_level[*band][SB1], prpt->sys_ul_dnc_gain[*band], prpt->sys_ul_dnc_gain_offset[*band][SB1], prpt->sys_ul_dnc_attn[*band]);
	}
	len+=2;
  	/* 40. SB1 UL UPC Offset                 2byte */
	if (mask[5] & 0x08) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->sys_ul_upc_gain_offset[*band][0] = (s16)swap2(swap16);
	}
	len+=2;
	/* 41. SB2 DL DNC Offset                 2byte */
	if (mask[5] & 0x10) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->sys_dl_dnc_gain_offset[*band][1] = (s16)swap2(swap16);
	}
	len+=2;
	/* 42. SB2 DL UPC Offset                 2byte */
	if (mask[5] & 0x20) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->sys_dl_upc_gain_offset[*band][1] = (s16)swap2(swap16);
	}
	len+=2;
	/* 43. SB2 UL DNC Offset                 2byte */
	if (mask[5] & 0x40) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->sys_ul_dnc_gain_offset[*band][1] = (s16)swap2(swap16);
//		confIcsSleepOn(*band, SB0, prpt->sys_ul_sleep_onoff[*band], prpt->sys_sleep_level[*band][SB0], prpt->sys_ul_dnc_gain[*band], prpt->sys_ul_dnc_gain_offset[*band][SB0], prpt->sys_ul_dnc_attn[*band]);
//		confIcsSleepOn(*band, SB1, prpt->sys_ul_sleep_onoff[*band], prpt->sys_sleep_level[*band][SB1], prpt->sys_ul_dnc_gain[*band], prpt->sys_ul_dnc_gain_offset[*band][SB1], prpt->sys_ul_dnc_attn[*band]);
	}
	len+=2;
	/* 44. SB2 UL UPC Offset                 2byte */
	if (mask[5] & 0x80) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->sys_ul_upc_gain_offset[*band][1] = (s16)swap2(swap16);
	}
	len+=2;
	/* 45. DL PLL                            4byte */
	if (mask[3] & 0x20) {
		memcpy((void *)&swap32, (void *)&buf[len], 4);
		prpt->sys_dl_local[*band] = swap4(swap32);
//		confFwdPll(*band, prpt->sys_dl_local[*band]);
	}
	len+=4;
	/* 46. UL PLL                            4byte */
	if (mask[3] & 0x40) {
		memcpy((void *)&swap32, (void *)&buf[len], 4);
//		prpt->sys_ul_local[*band] = swap4(swap32);
		//confRvsPll(*band, prpt->sys_dl_local[*band]);
	}
	len+=4;

	/* 47. DL SB0 PAPR                  	 2byte */
	if (mask[0] & 0x01) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->sys_dl_alc_papr[*band][SB0] = (s16)swap2(swap16);
		//getAlcTarget(prpt, *band);
	}
	len+=2;
	/* 48. DL SB1 PAPR                  	 2byte */
	if (mask[0] & 0x02) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->sys_dl_alc_papr[*band][SB1] = (s16)swap2(swap16);
		//getAlcTarget(prpt, *band);
	}
	len+=2;
	/* 49. DL Total Power Offset             2byte */
	if (mask[0] & 0x40) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->sys_dl_output_pwr_tot_offset[*band] = (s16)swap2(swap16);
//		saveRptSysInfo(prpt);
	}
	len+=2;
	/* 50. UL Total Power Offset             2byte */
	if (mask[0] & 0x80) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->sys_ul_output_pwr_tot_offset[*band] = (s16)swap2(swap16);
//		saveRptSysInfo(prpt);
	}
	len+=2;

	/* 51. Sleep Period             		2byte */
	if (mask[3] & 0x10) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->sleep_period[*band] = (s16)swap2(swap16);
		setIcsSleepPeriod(idev, prpt->sleep_period[*band]);
		setIcsSleepPeriod(idev, prpt->sleep_period[*band]);
	}
	len+=2;

	/* 52. DL SB0 ALC Level Offset          2byte */
	if (mask[6] & 0x01) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);
//		prpt->sys_dl_alc_level_offset[*band][SB0] = (s16)swap2(swap16);
	}
	len+=2;

	/* 53. DL SB1 ALC Level Offset          2byte */
	if (mask[6] & 0x02) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);
//		prpt->sys_dl_alc_level_offset[*band][SB1] = (s16)swap2(swap16);
	}
	len+=2;

	/* 54. UL SB0 ALC Level Offset          2byte */
	if (mask[6] & 0x04) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);
//		prpt->sys_ul_alc_level_offset[*band][SB0] = (s16)swap2(swap16);
	}
	len+=2;

	/* 55. UL SB1 ALC Level Offset          2byte */
	if (mask[6] & 0x08) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);
//		prpt->sys_ul_alc_level_offset[*band][SB1] = (s16)swap2(swap16);
	}
	len+=2;

	/* 56. Temp Offset            2byte */
	if (mask[4] & 0x10) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->temp_offset = (s16)swap2(swap16);
	}
	len+=2;

	/* 57. ilc window             2byte */
	if (mask[4] & 0x20) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->ilc_window[*band] = (s16)swap2(swap16);
	}
	len+=2;

	/* 58. Doppler Delay SB0      2byte */
	if (mask[1] & 0x10) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->doppler_delay[*band][SB0] = (s16)swap2(swap16);
		prpt->doppler_delay[*band][SB0] /=100;
//		setIcsDelay1(idev,SB0,prpt->doppler_delay[*band][SB0]);
	}
	len+=2;
	/* 59. Doppler Delay SB1      2byte */
	if (mask[1] & 0x20) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);
		prpt->doppler_delay[*band][SB1] = (s16)swap2(swap16);
		prpt->doppler_delay[*band][SB1] /=100;
//		setIcsDelay1(idev,SB1,prpt->doppler_delay[*band][SB1]);
	}
	len+=2;
	/* 60. Alarm Mask      2byte */
	if (mask[7] & 0x01) {
		memcpy((void *)&swap16, (void *)&buf[len], 2);
//		prpt->alarm_mask1[*band] = (u16)swap2(swap16);
	}
	len+=2;
#endif
	/* Save Control Info */
	// if (mask[0] != 0 || mask[1] != 0 || mask[2] != 0 || mask[3] != 0 ||
	// 	mask[4] != 0 || mask[5] != 0 || mask[6] != 0 || mask[7] != 0 ||
	// 	mask[8] != 0) {
	// 	saveRepeaterInfo(prpt);
	// }
}
///////////////////////////////////


int FactoCtrlReq(char *buf, short *band)
{
	int						i,j;
	unsigned int 			swap32;
	unsigned int 			len = 0;
	unsigned short			swap16;
	struct repeater_struct	*prpt;
	struct ics_struct		*idev;
	char					mask[10];
	char					mask1[10];
	uchar					fpga_sel;

	struct nms_struct		*pnms;

//	pnms = getNmsDev();


	for(i=0;i<10;i++){
		mask[i]=0xff;
		mask1[i]=0xff;
	}

	prpt = getRptDev();

	/* reserved */
	len+=1;
	/*	1Byte : CMD 	*/
	len+=1;
	/* 	2Byte : Length	*/
	len+=2;

#if 0	
	for(j=0;j<2;j++){
		/*	band select : 1Byte */
		*band = buf[len++];
		idev = getIcsDev(*band); 
		      
		/*Main Control Item*/
		/*1. BAND DL SD level , 2byte */
		if (mask[0] & 0x04) {
			memcpy((void *)&swap16, (void *)&buf[len], 2);
			prpt->sys_dl_shutdown_level[*band] = (s16)swap2(swap16);
		}
		len+=2;
	
		/*2. BAND DL Total ALC level , 2byte */
		if (mask[0] & 0x10) {
			memcpy((void *)&swap16, (void *)&buf[len], 2);
			prpt->sys_dl_alc_level_tot[*band] = (s16)swap2(swap16);
			//_getAlcTarget(prpt, *band, DL);
		}
		len+=2;
		/*3. BAND DL SYS ATTN , 2byte */
		if (mask[2] & 0x01) {
			memcpy((void *)&swap16, (void *)&buf[len], 2);
			if ((s16)swap2(swap16) > 3500) 
				prpt->sys_dl_sys_attn[*band][0] =3500;
			else	
				prpt->sys_dl_sys_attn[*band][0] = (s16)swap2(swap16);	
		}
		len+=2;
		/*4. BAND SB0 DL ALC Offset , 2byte */
		if (mask[0] & 0x20) {
			memcpy((void *)&swap16, (void *)&buf[len], 2);			
//			prpt->sys_dl_alc_offset[*band][0] = (s16)swap2(swap16);
		}
		len+=2;
		/*5. BAND SB1 DL ALC Offset , 2byte */
		if (mask[0] & 0x20) {
			memcpy((void *)&swap16, (void *)&buf[len], 2);			
//			prpt->sys_dl_alc_offset[*band][1] = (s16)swap2(swap16);
		}
		len+=2;
		/*6. BAND UL SD level , 2byte */
		if (mask[0] & 0x04) {
			memcpy((void *)&swap16, (void *)&buf[len], 2);
			prpt->sys_ul_shutdown_level[*band] = (s16)swap2(swap16);
		}
		len+=2;
	
		/*7. BAND UL Total ALC level , 2byte */
		if (mask[0] & 0x10) {
			memcpy((void *)&swap16, (void *)&buf[len], 2);
			prpt->sys_ul_alc_level_tot[*band] = (s16)swap2(swap16);
			//_getAlcTarget(prpt, *band, UL);
		}
		len+=2;
		/*8. BAND UL SYS ATTN , 2byte */
		if (mask[2] & 0x01) {
			memcpy((void *)&swap16, (void *)&buf[len], 2);
			if ((s16)swap2(swap16) > 3500) 
				prpt->sys_ul_sys_attn[*band][0] =3500;
			else	
				prpt->sys_ul_sys_attn[*band][0] = (s16)swap2(swap16);	
		}
		len+=2;
		/*9. BAND SB0 UL ALC Offset , 2byte */
		if (mask[0] & 0x20) {
			memcpy((void *)&swap16, (void *)&buf[len], 2);			
//			prpt->sys_ul_alc_offset[*band][0] = (s16)swap2(swap16);
		}
		len+=2;
		/*10. BAND SB1 UL ALC Offset , 2byte */
		if (mask[0] & 0x20) {
			memcpy((void *)&swap16, (void *)&buf[len], 2);			
//			prpt->sys_ul_alc_offset[*band][1] = (s16)swap2(swap16);
		}
		len+=2;
		/*11. BAND SB0 Sleep Level , 2byte */
		if (mask[8] & 0x10) {
			memcpy((void *)&swap16, (void *)&buf[len], 2);
			prpt->sys_sleep_level[*band][SB0] = (s16)swap2(swap16);	
			confIcsSleepOn(*band, SB0, prpt->sys_ul_sleep_onoff[*band], prpt->sys_sleep_level[*band][SB0], prpt->sys_ul_dnc_gain[*band], prpt->sys_ul_dnc_gain_offset[*band][SB0], prpt->sys_ul_dnc_attn[*band]);  
		}
		len+=2;		
		/*12. BAND SB1 Sleep Level , 2byte */
		if (mask[8] & 0x20) {
			memcpy((void *)&swap16, (void *)&buf[len], 2);
			prpt->sys_sleep_level[*band][SB1] = (s16)swap2(swap16);	
			confIcsSleepOn(*band, SB1, prpt->sys_ul_sleep_onoff[*band], prpt->sys_sleep_level[*band][SB1], prpt->sys_ul_dnc_gain[*band], prpt->sys_ul_dnc_gain_offset[*band][SB1], prpt->sys_ul_dnc_attn[*band]);  
		}
		len+=2;		
		/*13. BAND UL AGC offset , 2byte */
		if (mask[6] & 0x02) {
			memcpy((void *)&swap16, (void *)&buf[len], 2);
			if ((s16)swap2(swap16) > 500) {
				prpt->sys_ul_agc_offset[*band] =500;
			}	
			else if((s16)swap2(swap16) < -500) {		
				prpt->sys_ul_agc_offset[*band] =-500;
			}	
			else {	
				prpt->sys_ul_agc_offset[*band] = (s16)swap2(swap16);
			}	
		}
		len+=2;
		/*16. BAND DL HPA On Off , 1byte */
		if (mask[1] & 0x01) {
			prpt->sys_dl_hpa_onoff[*band][0] = buf[len];
//			mon_setHpaOnOff(*band,DL, prpt->sys_dl_hpa_onoff[*band][0]);
		}
		len+=1;
		/*17. BAND UL HPA On Off , 1byte */
		if (mask[1] & 0x01) {
			prpt->sys_ul_hpa_onoff[*band][0] = buf[len];
//			mon_setHpaOnOff(*band,UL,prpt->sys_ul_hpa_onoff[*band][0]);
		}
		len+=1;   
		/*15. BAND DL SD onoff , 1byte */
		if (mask[0] & 0x02) {
			prpt->sys_dl_shutdown_onoff[*band] = buf[len];
		}
		len+=1;
		/*16. BAND DL ALC onoff , 1byte */
		if (mask[0] & 0x08) {
//			prpt->sys_dl_alc_onoff[*band] = buf[len];
		}
		len+=1;    
		/*17. BAND DL SB0 PATH ONOFF, 1byte */
		if (mask[3] & 0x01) {
			prpt->sys_dl_path_onoff[*band][0] = buf[len];	
//			prpt->sys_dl_path_user_onoff[*band][0] = buf[len];
//			setIcsDacOnOff(idev,0,DL,prpt->sys_dl_path_onoff[*band][0]);
			//getAlcTarget(prpt, *band);
		}
		len+=1;	
		/*18. BAND DL SB1 PATH ONOFF, 1byte */
		if (mask[3] & 0x02) {
			prpt->sys_dl_path_onoff[*band][1] = buf[len];	
//			prpt->sys_dl_path_user_onoff[*band][1] = buf[len];
//			setIcsDacOnOff(idev,1,DL,prpt->sys_dl_path_onoff[*band][1]);
			//getAlcTarget(prpt, *band);
		}
		len+=1;
		/*20. BAND UL SD onoff , 1byte */
		if (mask[0] & 0x02) {
			prpt->sys_ul_shutdown_onoff[*band] = buf[len];
		}
		len+=1;
		/*21. BAND UL ALC onoff , 1byte */
		if (mask[0] & 0x08) {
//			prpt->sys_ul_alc_onoff[*band] = buf[len];
		}
		len+=1;    
		/*22. BAND UL SB0 PATH ONOFF, 1byte */
		if (mask[3] & 0x01) {
			prpt->sys_ul_path_onoff[*band][0] = buf[len];	
//			prpt->sys_ul_path_user_onoff[*band][0] = buf[len];
//			setIcsDacOnOff(idev,0,UL,prpt->sys_ul_path_onoff[*band][0]);
			//getAlcTarget(prpt, *band);
		}
		len+=1;	
		/*23. BAND UL SB1 PATH ONOFF, 1byte */
		if (mask[3] & 0x02) {
			prpt->sys_ul_path_onoff[*band][1] = buf[len];	
//			prpt->sys_ul_path_user_onoff[*band][1] = buf[len];
//			setIcsDacOnOff(idev,1,UL,prpt->sys_ul_path_onoff[*band][1]);
			//getAlcTarget(prpt, *band);
		}
		len+=1;		
		/*24. BAND UL AGC onoff , 1byte */
		if (mask[6] & 0x01) {
//			prpt->sys_ul_agc_onoff[*band] = buf[len];
		}
		len+=1;		
		/*25. BAND UL sleep onoff , 1byte */
		if (mask[6] & 0x04) {
			prpt->sys_ul_sleep_onoff[*band] = buf[len];
			confIcsSleepOn(*band, SB0, prpt->sys_ul_sleep_onoff[*band], prpt->sys_sleep_level[*band][SB0], prpt->sys_ul_dnc_gain[*band], prpt->sys_ul_dnc_gain_offset[*band][SB0], prpt->sys_ul_dnc_attn[*band]);  
			confIcsSleepOn(*band, SB1, prpt->sys_ul_sleep_onoff[*band], prpt->sys_sleep_level[*band][SB1], prpt->sys_ul_dnc_gain[*band], prpt->sys_ul_dnc_gain_offset[*band][SB1], prpt->sys_ul_dnc_attn[*band]); 
		}
		len+=1;
		/*System Control Item*/
		/* 1. DL Output upper                   2byte */
		if (mask1[2] & 0x01) {
			memcpy((void *)&swap16, (void *)&buf[len], 2);
			prpt->sys_dl_output_upper[*band] = (s16)swap2(swap16);
		}
		len+=2;
		/* 2. DL Output Lower                   2byte */
		if (mask1[2] & 0x02) {
			memcpy((void *)&swap16, (void *)&buf[len], 2);
			prpt->sys_dl_output_lower[*band] = (s16)swap2(swap16);
		}
		len+=2;
		/* 3. DL Input upper                    2byte */
		if (mask1[2] & 0x04) {
			memcpy((void *)&swap16, (void *)&buf[len], 2);
			prpt->sys_dl_input_upper[*band] = (s16)swap2(swap16);
		}
		len+=2;
		/* 4. DL Input Lower                    2byte */
		if (mask1[2] & 0x08) {
			memcpy((void *)&swap16, (void *)&buf[len], 2);
			prpt->sys_dl_input_lower[*band] = (s16)swap2(swap16);
		}
		len+=2;
		/* 5. DL Isolation limit                2byte */
		if (mask1[2] & 0x10) {
			memcpy((void *)&swap16, (void *)&buf[len], 2);
			prpt->sys_dl_iso_limit[*band] = (s16)swap2(swap16);
		}
		len+=2;
		/* 6. DL Out Band Limit                 2byte */
		if (mask1[1] & 0x40) {
			memcpy((void *)&swap16, (void *)&buf[len], 2);			
			prpt->sys_dl_outband_limit[*band] = (s16)swap2(swap16);
		}
		len+=2;			
		/* 7. UL Output upper                   2byte */
		if (mask1[2] & 0x20) {
			memcpy((void *)&swap16, (void *)&buf[len], 2);
			prpt->sys_ul_output_upper[*band] = (s16)swap2(swap16);
		}
		len+=2;
		/* 8. UL Input upper                    2byte */
		if (mask1[2] & 0x40) {
			memcpy((void *)&swap16, (void *)&buf[len], 2);
			prpt->sys_ul_input_upper[*band] = (s16)swap2(swap16);
		}
		len+=2;
		/* 9. UL Isolation limit                2byte */
		if (mask1[2] & 0x80) {
			memcpy((void *)&swap16, (void *)&buf[len], 2);
			prpt->sys_ul_iso_limit[*band] = (s16)swap2(swap16);
		}
		len+=2;
		/* 10. UL Out Band Limit                 2byte */
		if (mask1[1] & 0x80) {
			memcpy((void *)&swap16, (void *)&buf[len], 2);			
			prpt->sys_ul_outband_limit[*band] = (s16)swap2(swap16);
		}
		len+=2;
		/* 17. Xth                               2byte */
		if (mask1[0] & 0x10) {
			memcpy((void *)&swap16, (void *)&buf[len], 2);
			prpt->sys_xth[*band] = (s16)swap2(swap16);
		}
		len+=2;
		/* 18. Temp High limit					 2byte */
		if (mask1[3] & 0x80) {
			memcpy((void *)&swap16, (void *)&buf[len], 2);
			prpt->temp_high = (s16)swap2(swap16);
			prpt->temp_high /=100;
		}
		len+=2;
		/* 19. DL SB0 PAPR                  	 2byte */
		if (mask1[0] & 0x01) {
			memcpy((void *)&swap16, (void *)&buf[len], 2);
			prpt->sys_dl_alc_papr[*band][SB0] = (s16)swap2(swap16);
			//getAlcTarget(prpt, *band);
		}
		len+=2;	
		/* 20. DL SB1 PAPR                  	 2byte */
		if (mask1[0] & 0x02) {
			memcpy((void *)&swap16, (void *)&buf[len], 2);
			prpt->sys_dl_alc_papr[*band][SB1] = (s16)swap2(swap16);
			//getAlcTarget(prpt, *band);
		}
		len+=2;	

		/* 25. DL DNC RF Fixed ATTN(System챙째쩍)    2byte */
		if (mask1[3] & 0x01) {
			memcpy((void *)&swap16, (void *)&buf[len], 2);
			
//			if((s16)swap2(swap16) > 3000)
//				prpt->sys_dl_dnc_attn[*band] = 3000;
//			else
//				prpt->sys_dl_dnc_attn[*band] = (s16)swap2(swap16);
			//mon_setRfAttn(*band,DL,prpt->sys_dl_dnc_attn[*band]);
		}
		len+=2;
		/* 26. DL UPC RF Fixed ATTN(System챙째쩍)    2byte */
		if (mask1[3] & 0x02) {
			memcpy((void *)&swap16, (void *)&buf[len], 2);
			if((s16)swap2(swap16) > 3000)
				prpt->sys_dl_upc_attn[*band]=3000;
			else			
				prpt->sys_dl_upc_attn[*band] = (s16)swap2(swap16);	
			//confFwdUpcAttn(*band,1);		
		}
		len+=2;
		/* 27. UL DNC RF Fixed ATTN(System챙째쩍)    2byte */
		if (mask1[3] & 0x04) {
			memcpy((void *)&swap16, (void *)&buf[len], 2);
//			if((s16)swap2(swap16) > 3000)
//				prpt->sys_ul_dnc_attn[*band]=3000;
//			else
//				prpt->sys_ul_dnc_attn[*band] = (s16)swap2(swap16);
			confIcsSleepOn(*band, SB0, prpt->sys_ul_sleep_onoff[*band], prpt->sys_sleep_level[*band][SB0], prpt->sys_ul_dnc_gain[*band], prpt->sys_ul_dnc_gain_offset[*band][SB0], prpt->sys_ul_dnc_attn[*band]);  
			confIcsSleepOn(*band, SB1, prpt->sys_ul_sleep_onoff[*band], prpt->sys_sleep_level[*band][SB1], prpt->sys_ul_dnc_gain[*band], prpt->sys_ul_dnc_gain_offset[*band][SB1], prpt->sys_ul_dnc_attn[*band]);  
		
		}
		len+=2;
		/* 28. UL UPC RF Fixed ATTN(System챙째쩍)    2byte */
		if (mask1[3] & 0x08) {			
			memcpy((void *)&swap16, (void *)&buf[len], 2);
			if((s16)swap2(swap16) > 3000)
				prpt->sys_ul_upc_attn[*band]=3000;
			else
				prpt->sys_ul_upc_attn[*band] = (s16)swap2(swap16);
			//confRvsUpcAttn(*band,1);	
		}
		len+=2;    			
		///* 29. Temp Offset            2byte */
		//if (mask1[4] & 0x10) {
		//	//memcpy((void *)&swap16, (void *)&buf[len], 2);			
		//	//prpt->temp_offset = (s16)swap2(swap16);
		//}
		//len+=2;	
		/* 30. ilc window             2byte */
		if (mask1[4] & 0x20) {
			memcpy((void *)&swap16, (void *)&buf[len], 2);			
//			prpt->ilc_window[*band] = (s16)swap2(swap16);
		}
		len+=2;
		/* 31. ICS On/Off                        1byte */
		if (mask1[0] & 0x04) {
			prpt->sys_ics_onoff[*band] = buf[len];  
//			setIcsOnOff(idev, SB0, DL, prpt->sys_ics_onoff[*band]);
//		  	setIcsOnOff(idev, SB1, DL, prpt->sys_ics_onoff[*band]);
//		  	setIcsOnOff(idev, SB0, UL, prpt->sys_ics_onoff[*band]);
//			setIcsOnOff(idev, SB1, UL, prpt->sys_ics_onoff[*band]);
		}
		len+=1;
		/* 32. ILC On/Off                        1byte */
		if (mask1[0] & 0x08) {
			prpt->sys_ilc_onoff[*band] = buf[len];  		
		}
		len+=1;
	}     
	/* Save Control Info */	
	saveRepeaterInfo(prpt); 
//	saveHpaInfo(prpt);
	
	/* Save Fa Info*/
//	prpt->sys_fa_ctrl[BAND0][0]	= buf[len]; len += 1;
//	prpt->sys_fa_ctrl[BAND0][1]	= buf[len]; len += 1;
//	saveFaInfo("900M_L10M",BAND0,prpt);
//
//	prpt->sys_fa_ctrl[BAND0][0]	= buf[len]; len += 1;
//	prpt->sys_fa_ctrl[BAND0][1]	= buf[len]; len += 1;
//	saveFaInfo("900M_L15M",BAND0,prpt);
//
//	prpt->sys_fa_ctrl[BAND1][0] = buf[len]; len += 1;
//	prpt->sys_fa_ctrl[BAND1][1] = buf[len]; len += 1;
//	saveFaInfo("2.1G_L10M",BAND1,prpt);
//
//	prpt->sys_fa_ctrl[BAND1][0] = buf[len]; len += 1;
//	prpt->sys_fa_ctrl[BAND1][1] = buf[len]; len += 1;
//	saveFaInfo("2.1G_L15M",BAND1,prpt);
//
//	prpt->sys_fa_ctrl[BAND1][0] =buf[len]; len += 1;
//	prpt->sys_fa_ctrl[BAND1][1] =buf[len]; len += 1;
//	saveFaInfo("2.1G_L20M",BAND1,prpt);
		

	/*FPGA Type Selection*/
	fpga_sel=buf[len]; len +=1;
	if(fpga_sel >5)
		fpga_sel =5;
	

	//mon_tfsadd("FPGA", NULL, NULL, (uchar *)fpga_list[fpga_sel].name,6);


	/* Host phone number 16byte */
	for(i=0;i<16;i++)
		pnms->host_phone_no[i]=buf[len++];			

	/* SMSC number 16byte */
	for(i=0;i<16;i++)
		pnms->smsc_no[i]=buf[len++];			

	/* Heartbeat 3byte */
	for(i=0;i<3;i++)
		pnms->heartbeat_time[i]=buf[len++];			
		
	/* alarm Duration 1byte */
		pnms->alarm_duration=buf[len++];

	/* auto Reset time 1byte */
		pnms->auto_reset_time=buf[len++];

	/* Tx upper 1byte */
		pnms->tx_upper=buf[len++];

	/* Tx lower 1byte */
		pnms->tx_lower=buf[len++];

	/* RSCP/RSRP upper 1byte */
		pnms->rscp_rsrp_upper=buf[len++];

	/* RSCP/RSRP lower 1byte */
		pnms->rscp_rsrp_lower=buf[len++];

	/* Ec/Io(WCDMA) RSRQ(LTE) Lower 1byte */
//		pnms->eclo_rsrq_lower=buf[len++];
//
//	/* alarm mask- system 1byte */
//		pnms->sys_alarm_mask = buf[len++];
//
//
//	/* alarm mask- rf basic 1byte */
//		pnms->rf_basic_alarm_mask = buf[len++];
//
//
//	/* alarm mask- psc 1byte */
//		pnms->psc_alarm_mask = buf[len++];
//
//
//	/* alarm mask- 900m dsp&rf DL 1byte */
//		pnms->rf_dl_alarm_mask[0] = buf[len++];
//
//
//	/* alarm mask- 900m dsp&rf UL 1byte */
//		pnms->rf_ul_alarm_mask[0] = buf[len++];
//
//
//	/* alarm mask- 2100m dsp&rf DL 1byte */
//		pnms->rf_dl_alarm_mask[1] = buf[len++];
//
//
//	/* alarm mask- 2100m dsp&rf UL 1byte */
//		pnms->rf_ul_alarm_mask[1] = buf[len++];


//	saveNmsInfo(pnms);
#endif
}



int FactoLoadAck(char *buf,unsigned char cmd)
{
	int						 i,band;
	unsigned int 			 swap32;
	unsigned int 			 len = 0;
	unsigned short			 swap16;
	struct repeater_struct	 *prpt;
	// struct ics_struct		 *idev;
	uchar					 fpga_sel;
//	TFILE					 *tfp;
	int						 fpga_type;
	unsigned short 			 dlen;
	unsigned char 			 sync = 0x16;
	unsigned short 			 crc;
	// struct nms_struct		*pnms;

	// pnms = getNmsDev();


	// prpt = getRptDev();

	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;

	/* reserved */
	len+=1;
	/* CMD */
	buf[len++] = cmd;
	/* lengh */
	len+=2;

#if 0
	/*	band select : 1Byte */
	for(band=0;band<2;band++)   {
		idev = getIcsDev(band); 		      
		/*Main Control Item*/
		/*1. BAND DL SD level , 2byte */
		swap16 = swap2(prpt->sys_dl_shutdown_level[band]);
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
		/*2. BAND DL Total ALC level , 2byte */
		swap16 = swap2(prpt->sys_dl_alc_level_tot[band]);
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
		/*3. BAND DL SYS ATTN , 2byte */
		swap16 = swap2(prpt->sys_dl_sys_attn[band][0]);
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
		/*4. BAND SB0 DL ALC Offset , 2byte */
//		swap16 = swap2(prpt->sys_dl_alc_offset[band][SB0]);
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
		/*5. BAND SB1 DL ALC Offset , 2byte */
//		swap16 = swap2(prpt->sys_dl_alc_offset[band][SB1]);
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
		/*6. BAND UL SD level , 2byte */
		swap16 = swap2(prpt->sys_ul_shutdown_level[band]);
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
		/*7. BAND UL Total ALC level , 2byte */
		swap16 = swap2(prpt->sys_ul_alc_level_tot[band]);
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;			
		/*8. BAND UL SYS ATTN , 2byte */
		swap16 = swap2(prpt->sys_ul_sys_attn[band][0]);
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;			
		/*16. BAND DL HPA On Off , 1byte */
		buf[len++] = prpt->sys_dl_hpa_onoff[band][0]; 
		/*17. BAND UL HPA On Off , 1byte */
		buf[len++] = prpt->sys_ul_hpa_onoff[band][0];
		/*9. BAND SB0 UL ALC Offset , 2byte */
//		swap16 = swap2(prpt->sys_ul_alc_offset[band][SB0]);
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;			
		/*10. BAND SB1 UL ALC Offset , 2byte */
//		swap16 = swap2(prpt->sys_ul_alc_offset[band][SB1]);
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;			
		/*11. BAND SB0 Sleep Level , 2byte */
		swap16 = swap2(prpt->sys_sleep_level[band][SB0]);
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;			
		/*12. BAND SB1 Sleep Level , 2byte */
		swap16 = swap2(prpt->sys_sleep_level[band][SB1]);
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;			
		/*13. BAND UL AGC offset , 2byte */
		swap16 = swap2(prpt->sys_ul_agc_offset[band]);
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;			
		/*14. BAND DL HPA onoff , 1byte */
		buf[len++] = prpt->sys_dl_hpa_onoff[band]; 
		/*15. BAND DL SD onoff , 1byte */
		buf[len++] = prpt->sys_dl_shutdown_onoff[band];
		/*16. BAND DL ALC onoff , 1byte */
//		buf[len++] = prpt->sys_dl_alc_onoff[band];
		/*17. BAND DL SB0 PATH ONOFF, 1byte */
		buf[len++] = prpt->sys_dl_path_onoff[band][SB0];
		/*18. BAND DL SB1 PATH ONOFF, 1byte */
		buf[len++] = prpt->sys_dl_path_onoff[band][SB1];
		/*19. BAND UL HPA onoff , 1byte */
		buf[len++] = prpt->sys_ul_hpa_onoff[band];
		/*20. BAND UL SD onoff , 1byte */
		buf[len++] = prpt->sys_ul_shutdown_onoff[band];
		/*21. BAND UL ALC onoff , 1byte */
//		buf[len++] = prpt->sys_ul_alc_onoff[band];
		/*22. BAND UL SB0 PATH ONOFF, 1byte */
		buf[len++] = prpt->sys_ul_path_onoff[band][SB0];
		/*23. BAND UL SB1 PATH ONOFF, 1byte */
		buf[len++] = prpt->sys_ul_path_onoff[band][SB1];
		/*24. BAND UL AGC onoff , 1byte */
//		buf[len++] = prpt->sys_ul_agc_onoff[band];
		/*25. BAND UL sleep onoff , 1byte */
		buf[len++] = prpt->sys_ul_sleep_onoff[band];
		/*System Control Item*/
		/* 1. DL Output upper                   2byte */
		swap16 = swap2(prpt->sys_dl_output_upper[band]);
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
		/* 2. DL Output Lower                   2byte */
		swap16 = swap2(prpt->sys_dl_output_lower[band]);
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
		/* 3. DL Input upper                    2byte */
		swap16 = swap2(prpt->sys_dl_input_upper[band]);
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
		/* 4. DL Input Lower                    2byte */
		swap16 = swap2(prpt->sys_dl_input_lower[band]);
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
		/* 5. DL Isolation limit                2byte */
		swap16 = swap2(prpt->sys_dl_iso_limit[band]);
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
		/* 6. DL Out Band Limit                 2byte */
		swap16 = swap2(prpt->sys_dl_outband_limit[band]);
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
		/* 7. UL Output upper                   2byte */
		swap16 = swap2(prpt->sys_ul_output_upper[band]);
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
		/* 8. UL Input upper                    2byte */
		swap16 = swap2(prpt->sys_ul_input_upper[band]);
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
		/* 9. UL Isolation limit                2byte */
		swap16 = swap2(prpt->sys_ul_iso_limit[band]);
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
		/* 10. UL Out Band Limit                 2byte */
		swap16 = swap2(prpt->sys_ul_outband_limit[band]);
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
		/* 17. Xth                               2byte */
		swap16 = swap2(prpt->sys_xth[band]);
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
		/* 18. Temp High limit					 2byte */
		swap16 = swap2(prpt->temp_high*100);
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
		/* 19. DL SB0 PAPR                  	 2byte */
		swap16 = swap2(prpt->sys_dl_alc_papr[band][SB0]);
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
		/* 20. DL SB1 PAPR                  	 2byte */
		swap16 = swap2(prpt->sys_dl_alc_papr[band][SB1]);
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
		/* 25. DL DNC RF Fixed ATTN(System챙째쩍)    2byte */
		swap16 = swap2(prpt->sys_dl_dnc_attn[band]);
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
		/* 26. DL UPC RF Fixed ATTN(System챙째쩍)    2byte */
		swap16 = swap2(prpt->sys_dl_upc_attn[band]);
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
		/* 27. UL DNC RF Fixed ATTN(System챙째쩍)    2byte */
		swap16 = swap2(prpt->sys_ul_dnc_attn[band]);
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
		/* 28. UL UPC RF Fixed ATTN(System챙째쩍)    2byte */
		swap16 = swap2(prpt->sys_ul_upc_attn[band]);
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
		///* 29. Temp Offset            2byte */
		//swap16 = swap2(prpt->temp_offset);
		//memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
		/* 30. ilc window             2byte */
//		swap16 = swap2(prpt->ilc_window[band]);
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
		/* 31. ICS On/Off                        1byte */
		buf[len++] = prpt->sys_ics_onoff[band]; 
		/* 32. ILC On/Off                        1byte */
		buf[len++] = prpt->sys_ilc_onoff[band]; 
	}     

  	if(fpga_type>5)
  		fpga_type=5;		
	buf[len++]=fpga_type;



	/* Host phone number 16byte */
	for(i=0;i<16;i++)
		buf[len++] = pnms->host_phone_no[i];

	/* SMSC number 16byte */
	for(i=0;i<16;i++)
		buf[len++] = pnms->smsc_no[i];			

	/* Heartbeat 3byte */
	for(i=0;i<3;i++)
		buf[len++] = pnms->heartbeat_time[i];			
		
	/* alarm Duration 1byte */
		buf[len++] = pnms->alarm_duration;

	/* auto Reset time 1byte */
		buf[len++] = pnms->auto_reset_time;

	/* Tx upper 1byte */
		buf[len++] = pnms->tx_upper;

	/* Tx lower 1byte */
		buf[len++] = pnms->tx_lower;

	/* RSCP/RSRP upper 1byte */
		buf[len++] = pnms->rscp_rsrp_upper;

	/* RSCP/RSRP lower 1byte */
		buf[len++] = pnms->rscp_rsrp_lower;

#endif
	/* length */
	dlen = len-8;
	dlen = swap2(dlen);
	memcpy((void *)&buf[6], (void *)&dlen, 2);

	crc=Generate_CRC((char *)&buf[4],len-4);
	crc = swap2(crc);
	memcpy((void *)&buf[len], (void *)&crc, 2); len+=2;		// CRC

	return(len);

}

////////////////
void ModemStatReq(char *buf, short *band)
{
	unsigned int 	len = 0;
//	unsigned int	swap;
	unsigned int	bd=0;

	/*	1Byte : Reserved 	*/
	len+=1;
	/* 	1Byte : Frame Type 	*/
	len+=1;
	/* 	2Byte : Frame Len	*/
	len+=2;

	memcpy((void *)&bd, &buf[len], 1);	len+=1;
	*band = bd;
}

int ModemStatAck(char *buf, short band, unsigned cmd)
{
	unsigned short 			len = 0;
	unsigned short 			dlen;
	unsigned char 			sync = 0x16;
	unsigned short 			crc,swap16;
	int 					i;
	unsigned int 			swap32;
	struct repeater_struct	*pdev;
 	struct ics_struct 		*idev;
//	struct tbl_desc 		*pdesc;
//	struct nms_struct		*pnms;

    pdev = getRptDev();
// 	idev = getIcsDev(band);

	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;

	/* reserved */
	len+=1;
	/* CMD */
	buf[len++] = cmd;
	/* lengh */
	len+=2;
#if 0
/*1. Repeater No	16byte                          */
//	for(i=0;i<16;i++)
//		buf[len++] = pdev->rpt_sn[i];
/*2. ICCID Number (USIM ID)	22byte              */
	for(i=0;i<22;i++)
		buf[len++] = pnms->iccid[i];
/*3. Modem S/N	16byte                  */
	for(i=0;i<9;i++)
		buf[len++] = pnms->modem_sn[i];
/*4. Modem IMEI 16byte                  */
	for(i=0;i<22;i++)
	buf[len++] = pnms->imei[i];
/*5. Modem Phone Number	16byte                  */
	for(i=0;i<16;i++)
		buf[len++] = pnms->modem_phone_no[i];
/*6. Host Phone Number	16byte                  */
	for(i=0;i<16;i++)
		buf[len++] = pnms->host_phone_no[i];
/*7. Repeater Maker	2byte                       */
	buf[len++] = SMS_RPT_MAKER_MSB;
	buf[len++] = SMS_RPT_MAKER_LSB;
	//swap16 = swap2(pnms->rpt_maker);
	//memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;	
/*8. Repeater Version	1byte                       */
	buf[len++] = 1; // pdev->cpu_version;
/*9. PLNM	10byte                                  */
	for(i=0;i<10;i++)
		buf[len++] = pnms->plnm[i];
/*10. SMSC	16byte                                  */
	for(i=0;i<16;i++)
		buf[len++] = pnms->smsc_no[i];
/*11. Modem Maker	2byte 							*/
	swap16 = swap2(pnms->modem_maker);
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;	
/*12. Modem version	2byte                           */
	buf[len++] = pnms->modem_ver[1];
	buf[len++] = pnms->modem_ver[0];
	//swap16 = swap2(prpt->modem_ver);
	//memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;	
/*13. RAT	1byte                               */
	buf[len++] = pnms->rat;
/*15. TX Power	1byte                               */
	buf[len++] = pnms->tx_power;
/*17. RSSI	1byte                                   */
	buf[len++] = pnms->rssi;
/*18. SINR	1byte                                   */
	buf[len++] = pnms->sinr;
/*19. Channel Information(LTE)	2byte               */
	swap16 = swap2(pnms->chan_information);
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;	
/*20. Block Error Rate	2byte                       */
//	swap16 = swap2(pnms->ber);
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;	
/*21. PSC(WCDMA)/PCI(LTE)	2byte           */
	swap16 = swap2(pnms->psc_pci);
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;	
/*22. RSCP(WCDMA)/RSRP(LTE)	1byte               */
	buf[len++] = pnms->rscp_rsrp;
/*23.Ec/Io(Wcdma) / RSRQ(LTE)	1byte       */
	buf[len++] = pnms->eclo_rsrq;
/*24.Local Time	6byte                           */
//	memcpy((void *)&buf[len], (void *)&pnms->local_time_bcd[0], 6); len+=6;
/*25.Heartbeat Time	3byte                       */
	memcpy((void *)&buf[len], (void *)&pnms->heartbeat_time[0], 3); len+=3;	
/*26.Auto Reset Time	1byte                       */
	buf[len++] = pnms->auto_reset_time;
/*27.TX Upper	1byte                               */
	buf[len++] = pnms->tx_upper;
/*28.TX Lower	1byte                               */
	buf[len++] = pnms->tx_lower;
/*29.RSCP(WCDMA)/RSRP(LTE) Upper 	1byte           */
	buf[len++] = pnms->rscp_rsrp_upper;
/*30.RSCP(WCDMA)/RSRP(LTE) Lower 	1byte           */
	buf[len++] = pnms->rscp_rsrp_lower;
/*31.PSC Ec/Io(WCDMA) PCI RSRQ(LTE) Lower	1byte   */
//	buf[len++] = pnms->eclo_rsrq_lower;
/*32.Service Type	1byte                           */
//	buf[len++] = pnms->band_filter;
	buf[len++] = pnms->service_type;
/*32.ALLOC	1byte                           */
	buf[len++] = pnms->fa_alloc;
/*33.Alarm Duration	1byte                       	*/
	buf[len++] = pnms->alarm_duration;
/* boot Time	6byte                           */
//	memcpy((void *)&buf[len], (void *)&pnms->boot_time_bcd[0], 6); len+=6;
/* modem Install	1byte                       	*/
	buf[len++] = pnms->modem_install;
/* ant_level	1byte                       	*/
//	buf[len++] = pnms->antenna_level;
///* system alarm	1byte                       	*/
//	buf[len++] = pnms->sys_alarm;
///* RF BASIC alarm	1byte                       	*/
//	buf[len++] = pnms->rf_basic_alarm;
///* PSC alarm	1byte                       	*/
//	buf[len++] = pnms->psc_alarm;
///* 900 DL alarm	1byte                       	*/
//	buf[len++] = pnms->rf_dl_alarm[0];
///* 900 UL alarm	1byte                       	*/
//	buf[len++] = pnms->rf_ul_alarm[0];
///* 2100 DL alarm	1byte                       	*/
//	buf[len++] = pnms->rf_dl_alarm[1];
///* 2100 UL alarm	1byte                       	*/
//	buf[len++] = pnms->rf_ul_alarm[1];
///* reserved	1byte                       	*/
//	buf[len++] = 0;
//
///* system alarm	mask 1byte                       	*/
//	buf[len++] = pnms->sys_alarm_mask;
///* RF BASIC alarm mask 	1byte                       	*/
//	buf[len++] = pnms->rf_basic_alarm_mask;
///* PSC alarm mask1byte                       	*/
//	buf[len++] = pnms->psc_alarm_mask;
///* 900 DL alarm mask1byte                       	*/
//	buf[len++] = pnms->rf_dl_alarm_mask[0];
///* 900 UL alarm mask1byte                       	*/
//	buf[len++] = pnms->rf_ul_alarm_mask[0];
///* 2100 DL alarm mask1byte                       	*/
//	buf[len++] = pnms->rf_dl_alarm_mask[1];
///* 2100 UL alarm mask1byte                       	*/
//	buf[len++] = pnms->rf_ul_alarm_mask[1];
///* reserved	1byte                       	*/
//	buf[len++] = 0;
///* Reset Status                       	*/
//	if(pnms->system_reset == 1 )
//		buf[len++] = 1;
//	else if(pnms->modem_reset == 1 )
//		buf[len++] = 2;
//	else
//		buf[len++] = 0;
//
///* 900M 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓 lte 책占승졗�탐�녍р�붋�책占승졗э옙�꽓챙�쒋꽓 1byte                       	*/
//	buf[len++] = pnms->modem_900m_lte_band;
///* 2.1G	책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓 lte 책占승졗�탐�녍р�붋�책占승졗э옙�꽓챙�쒋꽓  1byte                       	*/
//	buf[len++] = pnms->modem_2100m_lte_band;
#endif
	/* length */
	dlen = len-8;
	dlen = swap2(dlen);
	memcpy((void *)&buf[6], (void *)&dlen, 2);

	crc=Generate_CRC((char *)&buf[4],len-4);
	crc = swap2(crc);
	memcpy((void *)&buf[len], (void *)&crc, 2); len+=2;		// CRC

	return (len);
}

/*modem ctrl*/
void ModemCtrlReq(char *buf, short *band)
{
	int						i;
	unsigned int 			swap32;
	unsigned int 			len = 0;
	unsigned char 			mask[10];
	unsigned short			swap16;
	struct repeater_struct	*pdev;
	// struct ics_struct		*idev;
	// struct nms_struct		*pnms;

	// pdev = getRptDev();
	// pnms = getNmsDev();

	/* reserved */
	len+=1;
	/*	1Byte : CMD 	*/
	len+=1;
	/* 	2Byte : Length	*/
	len+=2;
#if 0	
	/* Mask : 4byte */
	for(i=0;i<10;i++)
		mask[i] = buf[len++];

	/* Repeater S/N					 16byte */
	if (mask[0] & 0x10) {
//		for(i=0;i<16;i++)
//			pdev->rpt_sn[i]=buf[len++];
			
		saveRepeaterInfo(pdev);		
	}
	else {
		len+=16;
	}	
	/* Host Phone Number    16byte */
	if (mask[1] & 0x01) {
		for(i=0;i<16;i++)
			pnms->host_phone_no[i]=buf[len++];			
	}
	else {
		len+=16;
	}
	/* SMSC   16byte */
	if (mask[1] & 0x02) {
		for(i=0;i<16;i++)
			pnms->smsc_no[i]=buf[len++];			
	}
	else {
		len+=16;
	}
	
	/* Heartbeat Time					 3byte */
	if (mask[1] & 0x04) {
		for(i=0;i<3;i++)
			pnms->heartbeat_time[i]=buf[len++];			
	}
	else {
		len+=3;
	}
	/* Auto Reset Time                   1byte */
	if (mask[1] & 0x08) {
		pnms->auto_reset_time=buf[len];
	}
	len+=1;
	/* Tx Upper                   1byte */
	if (mask[1] & 0x10) {
		pnms->tx_upper=buf[len];
	}
	len+=1;
	/* Tx Lower                    1byte */
	if (mask[1] & 0x20) {
		pnms->tx_lower=buf[len];
	}
	len+=1;
	/* RSCP(WCDMA)/RSRP(LTE) Upper                   1byte */
	if (mask[2] & 0x01) {
		pnms->rscp_rsrp_upper=buf[len];
	}
	len+=1;
	/* RSCP(WCDMA)/RSRP(LTE) Lower                1byte */
	if (mask[2] & 0x02) {
		pnms->rscp_rsrp_lower=buf[len];
	}
	len+=1;
#endif
}

int sysLmtMaxBuffSize(void)
{
	return (1024);
}

struct fpga_desc	fpga_list[6] = {
	{"FPGA_X",0x0      , 0x0600000,0x00600000,'X'},
	{"FPGA_Y",0x0600000, 0x0C00000,0x00600000,'Y'},
	{"FPGA_Z",0x0C00000, 0x1200000,0x00600000,'Z'},
	{"FPGA_U",0x1200000, 0x1800000,0x00600000,'U'},
	{"FPGA_V",0x1800000, 0x2000000,0x00600000,'V'},
	{"FPGA_W",0x2000000, 0x2400000,0x00600000,'W'},
};

int DownKickReq(char *buf, int *source_id, int *dest_id, struct downParam *param)
{
	unsigned int 	len = 0;
	unsigned int	swap;
	int				i;
//	TFILE		*tfp;

	/* 3 Bytes : Source Id */
	*source_id = ((unsigned char)buf[len]) | ((unsigned char)buf[len + 1] << 8) |
	             ((unsigned char)buf[len + 2] << 16);
	len += 3;

	/* 3 Bytes : Destination ID */
	*dest_id = ((unsigned char)buf[len]) | ((unsigned char)buf[len + 1] << 8) |
	           ((unsigned char)buf[len + 2] << 16);
	len += 3;

			/* 	1 Byte : Command	*/
			len += 1;

			/* 	2 Byte : Length	*/
			len += 2;

//	memset((void *)pdesc, 0, sizeof(struct downDesc));

	memcpy((void *)&swap, &buf[len], 2);	len+=2;				/*	Total Frame   */
	param->totFrame = swap2(swap);

	len += 1;

//	param->max_size = sysLmtMaxBuffSize();

	// memcpy((void *)&swap, &buf[len], 4);	len+=4;				/*	File Size   */
	// pdesc->filesize = swap4(swap);
	//param->filesize = pdesc->filesize;

//	memcpy((void *)&pdesc->filetype, &buf[len], 1);	len+=1;		/*	File Type   */

//	param->down_status = 0;
//	param->f_offset = 0;

	return 0;
}

int DownKickAck(char *buf, int source_id, int dest_id, unsigned char cmd, struct downParam *param, int ack)
{
	unsigned int 	len = 0;
	unsigned short 	dlen;
	unsigned char 	sync = 0x16;
	unsigned short	swap16;
	unsigned int 	crc;
	unsigned long 	swap32;

	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;

	/* Source ID (Response Source = Request Dest) */
	buf[len++] = (dest_id) & 0xFF;
	buf[len++] = (dest_id >> 8) & 0xFF;
	buf[len++] = (dest_id >> 16) & 0xFF;

	/* Dest ID (Response Dest = Request Source) */
	buf[len++] = (source_id) & 0xFF;
	buf[len++] = (source_id >> 8) & 0xFF;
	buf[len++] = (source_id >> 16) & 0xFF;

		/* Command type */
		buf[len++] = cmd;
		/* lengh */
		len+=2;


	/* SUB DATA : 책占승졗�흸�▣�큄쨍챙�쒋꽓챌占승�책占승졗�쩔쩍 책占승졗э옙�꽓챙�쒋꽓 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓 책占승졗э옙�꽓챙�쒋꽓 */
	swap16 = swap2(param->totFrame);
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	// swap32 = swap4(param->filesize);
	// memcpy((void *)&buf[len], (void *)&swap32, 4); len+=4;

	//buf[len++] = pdesc->filetype;
	buf[len++] = ack;

	/* CRC Insertion */
	dlen = len-8-5;
	dlen = swap2(dlen);
	memcpy((void *)&buf[11], (void *)&dlen, 2);

	crc=Generate_CRC((char *)&buf[4],len-4);
	crc = swap2(crc);
	memcpy((void *)&buf[len], (void *)&crc, 2); len+=2;

	return(len);
}

int DownDataReq(char *buf, int *source_id, int *dest_id, struct downParam *param)
{
	unsigned int 	len = 0;
	unsigned int	swap;
	short			realsize;
	short 			totFrame;
	short 			curFrame;
	short			fileReset, share, rest, i;

	/* 3 Bytes : Source Id */
	*source_id = ((unsigned char)buf[len]) | ((unsigned char)buf[len + 1] << 8) |
	             ((unsigned char)buf[len + 2] << 16);
	len += 3;

	/* 3 Bytes : Destination ID */
	*dest_id = ((unsigned char)buf[len]) | ((unsigned char)buf[len + 1] << 8) |
	           ((unsigned char)buf[len + 2] << 16);
	len += 3;

			/* 	1 Byte : Command	*/
			len += 1;

			/* 	2 Byte : Length	*/
			len += 2;

	memcpy((void *)&swap, &buf[len], 2);	len+=2;		/*buf[4]	Total Frame   */
	totFrame = swap2(swap);

	param->totFrame = totFrame;

	memcpy((void *)&swap, &buf[len], 2);	len+=2;		/*buf[6]	Current Frame */
	curFrame = swap2(swap);

	param->curFrame = curFrame;

	// TbD: calculation of real frame size and save to flash memory


	//param->f_offset = param->curFrame*realsize;	//	2018-07-06 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓 2:37:31
//
//	if(((param->f_start+param->f_offset) % 0x10000) == 0) {//0x10000->blk 0x1000->sector
//		m25p16_block_erase((unsigned int)(param->f_start+param->f_offset));
//		while (m25p16_check_busy());
//	}
//
//	//	2018-07-06 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓 2:38:07
//	m25p16_write_data(param->f_start+param->f_offset + 0,(unsigned char *)&buf[len], 256, 1); len+=256;
//	m25p16_write_data(param->f_start+param->f_offset + 256,(unsigned char *)&buf[len], 256, 1); len+=256;
//	m25p16_write_data(param->f_start+param->f_offset + 512,(unsigned char *)&buf[len], 256, 1); len+=256;
//	m25p16_write_data(param->f_start+param->f_offset + 768,(unsigned char *)&buf[len], 256, 1); len+=256;

//	m25p16_write_data(param->f_start+param->f_offset,(unsigned char *)&buf[len], 256, 1); param->f_offset += 256; len+=256;
//	m25p16_write_data(param->f_start+param->f_offset,(unsigned char *)&buf[len], 256, 1); param->f_offset += 256; len+=256;
//	m25p16_write_data(param->f_start+param->f_offset,(unsigned char *)&buf[len], 256, 1); param->f_offset += 256; len+=256;
//	m25p16_write_data(param->f_start+param->f_offset,(unsigned char *)&buf[len], 256, 1); param->f_offset += 256; len+=256;

	return 0;
}

int DownDataAck(char *buf, int source_id, int dest_id, unsigned char cmd, struct downParam *param, int ack)
{
	unsigned int 	len = 0;
	unsigned short 	dlen;
	unsigned char 	sync = 0x16;
	unsigned short	swap16;
	unsigned int 	crc;

	/* SYNC */
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;

	/* Source ID (Response Source = Request Dest) */
	buf[len++] = (dest_id) & 0xFF;
	buf[len++] = (dest_id >> 8) & 0xFF;
	buf[len++] = (dest_id >> 16) & 0xFF;

	/* Dest ID (Response Dest = Request Source) */
	buf[len++] = (source_id) & 0xFF;
	buf[len++] = (source_id >> 8) & 0xFF;
	buf[len++] = (source_id >> 16) & 0xFF;

		/* Command type */
		buf[len++] = cmd;
		/* lengh */
		len+=2;
	swap16 = swap2(param->totFrame);
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
	/* SUB DATA : 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓 책占승졗�흸�▣�큄쨍챙�쒋꽓챌占승�책占승졗�쩔쩍 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓 책占승졗э옙�꽓챙�쒋꽓챠�쑣� */
	swap16 = swap2(param->curFrame);
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
	/* ACK */
	buf[len++] = ack;		//0:ACK, 1:NACK, 2:Ready

	/* CRC Insertion */
	dlen = len-8-5;
	dlen = swap2(dlen);
	memcpy((void *)&buf[11], (void *)&dlen, 2);

	crc=Generate_CRC((char *)&buf[4],len-4);
	crc = swap2(crc);
	memcpy((void *)&buf[len], (void *)&crc, 2); len+=2;

	return(len);
}

int DownTermReq(char *buf, int *source_id, int *dest_id, struct downParam *param)
{
	unsigned int 			 len = 0;
	unsigned int			 swap;
	short 			totFrame;
	short 			curFrame;

//	char					 finfo[23];
//	char					 fname[30];
//	char					 flags[23];
//	char					 flink[23];
//	char					 ftype[23];
//	int						 i;
//	TFILE					 *tfp;
//
//#if OS_CRITICAL_METHOD == 3
//    OS_CPU_SR  cpu_sr = 0;
//#endif
//
	/* 3 Bytes : Source Id */
	*source_id = ((unsigned char)buf[len]) | ((unsigned char)buf[len + 1] << 8) |
	             ((unsigned char)buf[len + 2] << 16);
	len += 3;

	/* 3 Bytes : Destination ID */
	*dest_id = ((unsigned char)buf[len]) | ((unsigned char)buf[len + 1] << 8) |
	           ((unsigned char)buf[len + 2] << 16);
	len += 3;

			/* 	1 Byte : Command	*/
			len += 1;

			/* 	2 Byte : Length	*/
			len += 2;

			memcpy((void *)&swap, &buf[len], 2);	len+=2;		/*buf[4]	Total Frame   */
			totFrame = swap2(swap);
			param->totFrame = totFrame;

			memcpy((void *)&swap, &buf[len], 2);	len+=2;		/*buf[6]	Current Frame */
			curFrame = swap2(swap);
			param->curFrame = curFrame;
//
//	memcpy((void *)&swap, &buf[len], 2);	len+=2;		/*	Total Frame   */
//
//	memcpy((void *)&swap, &buf[len], 2);	len+=2;		/*	Current Frame   */
//
//#if 0
//	len, "curFrame:[%d:%d]\n", curFrame,param->curFrame);
//		mon_tfsadd("term", NULL, NULL, buf, len);
//	}
//#endif
//
//	memset((void *)finfo, 0, 23);
//	memset((void *)flags, 0, 23);
//	memset((void *)flink, 0, 23);
//
//	sprintf(fname, "%s", pdesc->filename);
//	sprintf(finfo, "%02d.%02d.%02d-%02d:%02d:%02d", pdesc->year%1000,pdesc->month,pdesc->day,pdesc->hous,pdesc->minutes,pdesc->seconds);
//
//	/* 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗р�뮤ㅓヅ믭옙챙�쒋꽓 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓 챠�믠궗책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓 책占승졗р�뮤Ｃヂㅲ�왗��쒋꽓 3책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓 책占승졗э옙�꽓챙�쒋꽓책占승졗�쩔쩍 책占승졗�흸흹챙큄쨍챙�쒋꽓 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓. */
//	if(pdesc->filetype == 'b') {
//		int tmp, status;
//		int	dst,src,size,i;
//		/* Load bootloader Image..*/
//    	FLASH_Unlock();
//    	/* 책占승졗э옙�꽓챙�쒋꽓챠힋쨍책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓 책占승졗э옙�꽓챙�쒋꽓챙짼쨈 128KB책占승졗э옙�꽓챙�쒋꽓 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓 책占승졗р�뮤셌ヅ믭옙챙�쒋꽓. */
//    	status = FLASH_EraseSector(FLASH_Sector_0,VoltageRange_3);	/* 16KB */
//    	status = FLASH_EraseSector(FLASH_Sector_1,VoltageRange_3);	/* 16KB */
//    	status = FLASH_EraseSector(FLASH_Sector_2,VoltageRange_3);	/* 16KB */
//    	status = FLASH_EraseSector(FLASH_Sector_3,VoltageRange_3);	/* 16KB */
//    	status = FLASH_EraseSector(FLASH_Sector_4,VoltageRange_3);	/* 64KB */
//    	dst = 0x08000000;
//    	src = 0xFC0000;
//    	size = pdesc->filesize;
//    	OS_ENTER_CRITICAL();
//		for (i=0;i<size;i+=2,dst+=2,src+=2) {
//			m25p16_read_data(src, (char *)&tmp, 2);
//			FLASH_ProgramHalfWord((uint32_t)dst, tmp);
//    }
//    OS_EXIT_CRITICAL();
//   	FLASH_Lock();
//	}
//	else if(pdesc->filetype == 'c') {
//		sprintf(flink, "%s", "firmware");
//		mon_tfsadd(flink, NULL, NULL, (uchar *)pdesc, sizeof(struct downDesc));
//	}
//	else if(pdesc->filetype == 'X' || 'Y' || 'Z' || 'U' || 'V'|| 'W'|| 'f') {
//		sprintf(flink, "%s", "update");
//		mon_tfsadd(flink, NULL, NULL, (uchar *)pdesc, sizeof(struct downDesc));
//	}
//  책占승졗э옙꽓챙쒋꽓챠힋쨍책占승졗э옙꽓챙쒋꽓책占승졗э옙꽓챙쒋꽓 책占승졗э옙꽓챙쒋꽓책占승졗э옙꽓챙쒋꽓
//	else if(pdesc->filetype == 'f')  {
//  	tfp = mon_tfsstat("FPGA");
//  	if (tfp) {
//			char 	fname[8];
//			memcpy((void *)fname,(void *)TFS_BASE(tfp),8);
//  		for (i=0;i<7;i++) {
//  			if (!strncmp(fname,fpga_list[i].name,6)) {
//  				break;
//  			}
//  		}
//  	}
//  	if (i!=7) {
//			pdesc->filetype = fpga_list[i].filetype;
//  		sprintf(flink, "%s", "update");
//			mon_tfsadd(flink, NULL, NULL, (uchar *)pdesc, sizeof(struct downDesc));
//		}
//	}

	return 0;
}

int DownTermAck(char *buf, int source_id, int dest_id, unsigned char cmd,struct downParam *param, int ack)
{
	unsigned int 	len = 0;
	unsigned short 	dlen;
	unsigned char 	sync = 0x16;
	unsigned short	swap16;
	unsigned int 	crc;
	extern 	int Reboot();

	/* SYNC */
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;

	/* Source ID (Response Source = Request Dest) */
	buf[len++] = (dest_id) & 0xFF;
	buf[len++] = (dest_id >> 8) & 0xFF;
	buf[len++] = (dest_id >> 16) & 0xFF;

	/* Dest ID (Response Dest = Request Source) */
	buf[len++] = (source_id) & 0xFF;
	buf[len++] = (source_id >> 8) & 0xFF;
	buf[len++] = (source_id >> 16) & 0xFF;

		/* Command type */
		buf[len++] = cmd;
		/* lengh */
		len+=2;

		swap16 = swap2(param->totFrame);
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
		/* SUB DATA : 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓 책占승졗�흸�▣�큄쨍챙�쒋꽓챌占승�책占승졗�쩔쩍 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓 책占승졗э옙�꽓챙�쒋꽓챠�쑣� */
		swap16 = swap2(param->curFrame);
		memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
	/* SUB DATA : 책占승졗흸▣큄쨍챙쒋꽓챌占승책占승졗쩔쩍 책占승졗э옙꽓챙쒋꽓 책占승졗э옙꽓챙쒋꽓책占승졗э옙꽓챙쒋꽓책占승졗э옙꽓챙쒋꽓 책占승졗э옙꽓챙쒋꽓 */
//	swap16 = swap2(totFrame);
//	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
//	/* SUB DATA : 책占승졗э옙꽓챙쒋꽓책占승졗э옙꽓챙쒋꽓 책占승졗흸▣큄쨍챙쒋꽓챌占승책占승졗쩔쩍 책占승졗э옙꽓챙쒋꽓책占승졗э옙꽓챙쒋꽓책占승졗э옙꽓챙쒋꽓 책占승졗э옙꽓챙쒋꽓챠쑣 */
//	swap16 = swap2(curFrame);
//	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

	/* ACK */
	buf[len++] = ack;//0:ACK, 1:NACK, 2:Ready

	/* CRC Insertion */
	dlen = len-8-5;
	dlen = swap2(dlen);
	memcpy((void *)&buf[11], (void *)&dlen, 2);

	crc=Generate_CRC((char *)&buf[4],len-4);
	crc = swap2(crc);
	memcpy((void *)&buf[len], (void *)&crc, 2); len+=2;


	return(len);
}
int TblStatReq(char *buf, int *source_id, int *dest_id, short *band, uchar *tblType, struct tbl_desc **pdesc)
{
//	unsigned int len = 0;
	int 	len = 0;
		uchar	type;
		uchar	idx;
		unsigned short	bd=0;
	/* 3 Bytes : Source Id */
	*source_id = ((unsigned char)buf[len]) | ((unsigned char)buf[len + 1] << 8) |
	             ((unsigned char)buf[len + 2] << 16);
	len += 3;

	/* 3 Bytes : Destination ID */
	*dest_id = ((unsigned char)buf[len]) | ((unsigned char)buf[len + 1] << 8) |
	           ((unsigned char)buf[len + 2] << 16);
	len += 3;

	/* 	1 Byte : Command	*/
	len += 1;

	/* 	2 Byte : Length	*/
	len += 2;


	memcpy((void *)&bd, &buf[len], 1);	len+=1;  	 /*	band select 1byte*/
	*band = bd;

	memcpy((void *)&type, &buf[len], 1);	len+=1;
	*tblType = type;
	// *pdesc = getTblDesc(*band, *tblType);
//
//	if (type >= NUMB_TBL) {
//		*tblType = 0;
//		*pdesc = 0;
//		return (-1);
//	}
//	type += bd *20;
//
//	memcpy((void *)&idx, &buf[len], 1);	len+=1;
//
//	*index = idx;
//	*tblType = type;
//	*pdesc = getTblDesc(type);
//
//	(*pdesc)->Cal((*pdesc)->fname, idx, (*pdesc)->table);
//#endif
	return (0);

}
int TblStatAck(char *buf, int source_id, int dest_id, short band, uchar tblType, struct tbl_desc *pdesc, unsigned cmd)
{


	int											i;
	unsigned int 						len = 0;
	unsigned int 						dlen;
	unsigned char 					sync = 0x16;
	unsigned char 					null = 0x0;
	unsigned short					swap;
	unsigned short 					crc,swap16;
	unsigned short 					sys_dl_input_cal;
	unsigned short 					sys_ul_input_cal;
#if 0

	struct repeater_struct	*prpt;

  	prpt = getRptDev();
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
//	memcpy((void *)&buf[len], (void *)&null, 1); len+=1;
//	memcpy((void *)&buf[len], (void *)&cmd,  1); len+=1;


	/* Source ID (Response Source = Request Dest) */
	buf[len++] = (dest_id) & 0xFF;
	buf[len++] = (dest_id >> 8) & 0xFF;
	buf[len++] = (dest_id >> 16) & 0xFF;

	/* Dest ID (Response Dest = Request Source) */
	buf[len++] = (source_id) & 0xFF;
	buf[len++] = (source_id >> 8) & 0xFF;
	buf[len++] = (source_id >> 16) & 0xFF;

		/* Command type */
		buf[len++] = cmd;
		/* lengh */
		len+=2;
//	len+=2;  //len
	//buf[len++] = retval;
	buf[len++] = tblType;

	/* 1byte : Table Size */
	buf[len++] = pdesc->table->header.size;
//	buf[len++] = pdesc->table->header.tblRange;
//	buf[len++] = 1;
	/*1. BAND0 Alive, 1byte */
	buf[len++] =  prpt->repeater_desc[0].alive;

	/*2. BAND1 Alive, 1byte */
	buf[len++] =  prpt->repeater_desc[1].alive;

	/*3. BAND2 Alive, 1byte */
	buf[len++] =  prpt->repeater_desc[2].alive;

	/*4. BAND0 Name, 16byte */
	for(i=0;i<16;i++)
		buf[len++] =   prpt->repeater_desc[0].bname[i];

	/*5. BAND1 Name, 16byte */
	for(i=0;i<16;i++)
		buf[len++] =   prpt->repeater_desc[1].bname[i];

	/*6. BAND2 Name, 16byte */
	for(i=0;i<16;i++)
		buf[len++] =   prpt->repeater_desc[2].bname[i];


	/* 7. Band NCO*/
	buf[len++] = 0x0;

	if(band == 0){

			/* DL input total power, 2byte */
			//sys_dl_input_cal = prpt->sys_dl_input_pwr[band] + prpt->sys_dl_dnc_gain_offset[band][SB0] - pdesc->table->val[index]*10;
			sys_dl_input_cal = 0;
			swap16 = swap2(sys_dl_input_cal);
			memcpy((void *)&buf[len], (void *)&swap16, 2);
			len+=2;

			/* DL input target power, 2byte */
			swap16 = swap2(prpt->sys_dl_input_pwr_target[band]);
			memcpy((void *)&buf[len], (void *)&swap16, 2);
			len+=2;

			/* UL input total power, 2byte */
			//sys_ul_input_cal = prpt->sys_ul_input_pwr[band] + prpt->sys_ul_dnc_gain_offset[band][SB0] - pdesc->table->val[index]*10;
			sys_ul_input_cal = 0;
			swap16 = swap2(sys_ul_input_cal);
			memcpy((void *)&buf[len], (void *)&swap16, 2);
			len+=2;

			/* UL input target power, 2byte */
	//		swap16 = swap2(prpt->sys_ul_input_pwr_target[band]);
			memcpy((void *)&buf[len], (void *)&swap16, 2);
			len+=2;

	}

	else if(band == 1){

			/* DL input total power, 2byte */
			//sys_dl_input_cal = prpt->sys_dl_input_pwr[band] + prpt->sys_dl_dnc_gain_offset[band][SB0] - pdesc->table->val[index]*10;
			sys_dl_input_cal = 0;
			swap16 = swap2(sys_dl_input_cal);
			memcpy((void *)&buf[len], (void *)&swap16, 2);
			len+=2;

			/* DL input target power, 2byte */
			swap16 = swap2(prpt->sys_dl_input_pwr_target[band]);
			memcpy((void *)&buf[len], (void *)&swap16, 2);
			len+=2;

			/* UL input total power, 2byte */
			//sys_ul_input_cal = prpt->sys_ul_input_pwr[band] + prpt->sys_ul_dnc_gain_offset[band][SB0] - pdesc->table->val[index]*10;
			sys_ul_input_cal = 0;
			swap16 = swap2(sys_ul_input_cal);
			memcpy((void *)&buf[len], (void *)&swap16, 2);
			len+=2;

			/* UL input target power, 2byte */
		//	swap16 = swap2(prpt->sys_ul_input_pwr_target[band]);
			memcpy((void *)&buf[len], (void *)&swap16, 2);
			len+=2;
	}


//	/*7. BAND0 SB0 Type, 1byte */
//	buf[len++] = 1; // prpt->repeater_desc[0].type[0];
//
//	/*8. BAND0 SB1 Type, 1byte */
//	buf[len++] =  1; //prpt->repeater_desc[0].type[1];
//
//	/*9. BAND1 SB0 Type, 1byte */
//	buf[len++] = 1; // prpt->repeater_desc[1].type[0];
//
//	/*10. BAND1 SB1 Type, 1byte */
//	buf[len++] = 1; // prpt->repeater_desc[1].type[1];
//
//	/*11. BAND2 SB0 Type, 1byte */
//	buf[len++] = 1; // prpt->repeater_desc[2].type[0];
//
//	/*12. BAND2 SB1 Type, 1byte */
//	buf[len++] = 1; // prpt->repeater_desc[2].type[1];
//
//	/*13. BAND0 SB0 Name, 16byte */
//	for(i=0;i<16;i++)
//		buf[len++] = 0x0; //  prpt->repeater_desc[0].sname[0][i];
//
//	/*14. BAND0 SB1 Name, 16byte */
//	for(i=0;i<16;i++)
//		buf[len++] = 0x0; //  prpt->repeater_desc[0].sname[1][i];
//
//	/*15. BAND1 SB0 Name, 16byte */
//	for(i=0;i<16;i++)
//		buf[len++] = 0x0; //  prpt->repeater_desc[1].sname[0][i];
//
//	/*16. BAND1 SB1 Name, 16byte */
//	for(i=0;i<16;i++)
//		buf[len++] = 0x0; //  prpt->repeater_desc[1].sname[1][i];
//
//	/*17. BAND2 SB0 Name, 16byte */
//	for(i=0;i<16;i++)
//		buf[len++] = 0x0; //  prpt->repeater_desc[2].sname[0][i];
//
//	/*18. BAND2 SB1 Name, 16byte */
//	for(i=0;i<16;i++)
//		buf[len++] = 0x0; // prpt->repeater_desc[2].sname[1][i];
//
//	if(band == 0){
//		if(index == 0 ){
//			/* DL input total power, 2byte */
//			sys_dl_input_cal = prpt->sys_dl_input_pwr[band][SB0] + prpt->sys_dl_dnc_gain_offset[band][SB0] - pdesc->table->val[index]*10;
//			swap16 = swap2(sys_dl_input_cal);
//			memcpy((void *)&buf[len], (void *)&swap16, 2);
//			len+=2;
//
//			/* DL input target power, 2byte */
//			swap16 = swap2(prpt->sys_dl_input_pwr_target[band]);
//			memcpy((void *)&buf[len], (void *)&swap16, 2);
//			len+=2;
//
//			/* UL input total power, 2byte */
//			sys_ul_input_cal = prpt->sys_ul_input_pwr[band][SB0] + prpt->sys_ul_dnc_gain_offset[band][SB0] - pdesc->table->val[index]*10;
//			swap16 = swap2(sys_ul_input_cal);
//			memcpy((void *)&buf[len], (void *)&swap16, 2);
//			len+=2;
//
//			/* UL input target power, 2byte */
//	//		swap16 = swap2(prpt->sys_ul_input_pwr_target[band]);
//			memcpy((void *)&buf[len], (void *)&swap16, 2);
//			len+=2;
//		}
//		else if(index == 1 || index == 2 ){
//			/* DL input total power, 2byte */
//			sys_dl_input_cal = prpt->sys_dl_input_pwr[band][SB1] + prpt->sys_dl_dnc_gain_offset[band][SB1] - pdesc->table->val[index]*10;
//			swap16 = swap2(sys_dl_input_cal);
//			memcpy((void *)&buf[len], (void *)&swap16, 2);
//			len+=2;
//
//			/* DL input target power, 2byte */
//			swap16 = swap2(prpt->sys_dl_input_pwr_target[band]);
//			memcpy((void *)&buf[len], (void *)&swap16, 2);
//			len+=2;
//
//			/* UL input total power, 2byte */
//			sys_ul_input_cal = prpt->sys_ul_input_pwr[band][SB1] + prpt->sys_ul_dnc_gain_offset[band][SB1] - pdesc->table->val[index]*10;
//			swap16 = swap2(sys_ul_input_cal);
//			memcpy((void *)&buf[len], (void *)&swap16, 2);
//			len+=2;
//
//			/* UL input target power, 2byte */
//		//	swap16 = swap2(prpt->sys_ul_input_pwr_target[band]);
//			memcpy((void *)&buf[len], (void *)&swap16, 2);
//			len+=2;
//		}
//	}
//
//	else if(band == 1){
//		if(index == 0 || index == 1 || index == 2 ){
//			/* DL input total power, 2byte */
//			sys_dl_input_cal = prpt->sys_dl_input_pwr[band][SB0] + prpt->sys_dl_dnc_gain_offset[band][SB0] - pdesc->table->val[index]*10;
//			swap16 = swap2(sys_dl_input_cal);
//			memcpy((void *)&buf[len], (void *)&swap16, 2);
//			len+=2;
//
//			/* DL input target power, 2byte */
//			swap16 = swap2(prpt->sys_dl_input_pwr_target[band]);
//			memcpy((void *)&buf[len], (void *)&swap16, 2);
//			len+=2;
//
//			/* UL input total power, 2byte */
//			sys_ul_input_cal = prpt->sys_ul_input_pwr[band][SB0] + prpt->sys_ul_dnc_gain_offset[band][SB0] - pdesc->table->val[index]*10;
//			swap16 = swap2(sys_ul_input_cal);
//			memcpy((void *)&buf[len], (void *)&swap16, 2);
//			len+=2;
//
//			/* UL input target power, 2byte */
//		//	swap16 = swap2(prpt->sys_ul_input_pwr_target[band]);
//			memcpy((void *)&buf[len], (void *)&swap16, 2);
//			len+=2;
//		}
//		else if(index == 3 || index == 4 ){
//			/* DL input total power, 2byte */
//			sys_dl_input_cal = prpt->sys_dl_input_pwr[band][SB1] + prpt->sys_dl_dnc_gain_offset[band][SB1] - pdesc->table->val[index]*10;
//			swap16 = swap2(sys_dl_input_cal);
//			memcpy((void *)&buf[len], (void *)&swap16, 2);
//			len+=2;
//
//			/* DL input target power, 2byte */
//			swap16 = swap2(prpt->sys_dl_input_pwr_target[band]);
//			memcpy((void *)&buf[len], (void *)&swap16, 2);
//			len+=2;
//
//			/* UL input total power, 2byte */
//			sys_ul_input_cal = prpt->sys_ul_input_pwr[band][SB1] + prpt->sys_ul_dnc_gain_offset[band][SB1] - pdesc->table->val[index]*10;
//			swap16 = swap2(sys_ul_input_cal);
//			memcpy((void *)&buf[len], (void *)&swap16, 2);
//			len+=2;
//
//			/* UL input target power, 2byte */
//		//	swap16 = swap2(prpt->sys_ul_input_pwr_target[band]);
//			memcpy((void *)&buf[len], (void *)&swap16, 2);
//			len+=2;
//		}
//	}
//
//	if(index == 0xFF){
//		/* DL input total power, 2byte */
//		swap16 = swap2(prpt->sys_dl_input_pwr_tot[band]);
//		memcpy((void *)&buf[len], (void *)&swap16, 2);
//		len+=2;
//
//		/* DL input target power, 2byte */
//		swap16 = swap2(prpt->sys_dl_input_pwr_target[band]);
//		memcpy((void *)&buf[len], (void *)&swap16, 2);
//		len+=2;
//
//		/* UL input total power, 2byte */
//		swap16 = swap2(prpt->sys_ul_input_pwr_tot[band]);
//		memcpy((void *)&buf[len], (void *)&swap16, 2);
//		len+=2;
//
//		/* DL input target power, 2byte */
//		//swap16 = swap2(prpt->sys_ul_input_pwr_target[band]);
//		memcpy((void *)&buf[len], (void *)&swap16, 2);
//		len+=2;
//	}
//
//

	for (i=0;i<pdesc->table->header.size;i++) {
		swap = swap2(pdesc->table->idx[i]);
		memcpy((void *)&buf[len], (void *)&swap, 2); len+=2;
		swap = swap2(pdesc->table->val[i]);
		memcpy((void *)&buf[len], (void *)&swap, 2); len+=2;
	}

	/* CRC Insertion */
	dlen = len-8-5;
	swap = swap2(dlen);
	memcpy((void *)&buf[11], (void *)&swap, 2);
	crc=Generate_CRC((char *)&buf[4],len-4);
	crc = swap2(crc);
	memcpy((void *)&buf[len], (void *)&crc, 2); len+=2;
#endif

	//putbytes(buf,len);
	return(len);
}

int TblCtrlReq(char *buf, int *source_id, int *dest_id, short *band, uchar *tblType, struct tbl_desc **pdesc)
{
#if 0
	unsigned int 			len = 0;
	unsigned int			swap;
	unsigned char			mask;
	int	 					i;
//	uchar 					type;
	uchar 					size;
	struct repeater_struct	*prpt;
	struct ics_struct 		*idev;

	prpt = getRptDev();

	*source_id = ((unsigned char)buf[len]) | ((unsigned char)buf[len + 1] << 8) |
	             ((unsigned char)buf[len + 2] << 16);
	len += 3;

	/* 3 Bytes : Destination ID */
	*dest_id = ((unsigned char)buf[len]) | ((unsigned char)buf[len + 1] << 8) |
	           ((unsigned char)buf[len + 2] << 16);
	len += 3;

	/* 	1 Byte : Command	*/
	len += 1;

	/* 	2 Byte : Length	*/
	len += 2;

	
	/*	band select : 1Byte */
	*band = buf[len++];
	idev = getIcsDev(*band, 0);
		
	len++;

	/* 	Table Type	: 1Byte */
	*tblType = buf[len++];
	

	/* 	Table Size	: 1Byte */
	size = buf[len++];						

	
	*pdesc = getTblDesc(*band, *tblType);

	if (size != (*pdesc)->table->header.size)
	{
		return -1;
	}
//	if (type >= NUMB_TBL) {
//		*tblType = 0;
//		*pdesc = 0;
//		return (-1);
//	}
//	type += (*band)*20;
//	*tblType = type;
//	*pdesc = getTblDesc(type);
	
	for (i=0;i<(*pdesc)->table->header.size;i++) {
		memcpy((void *)&swap, &buf[len], 2);	len+=2;
		(*pdesc)->table->idx[i] = swap;
		memcpy((void *)&swap, &buf[len], 2);	len+=2;
		(*pdesc)->table->val[i] = swap;
	}
	
	for(int i = 0; i< TMP_TBL_SIZE;i++)
	{

		if((*band == 0x01)&&(*tblType == 0x06))
		{
			tinfo.tbl_dl_temp_struct_B3.idx[i]= (*pdesc)->table->idx[i];
			tinfo.tbl_dl_temp_struct_B3.val[i]= (*pdesc)->table->val[i] ;
		}

		else if((*band == 0x01)&&(*tblType == 0x07))
		{
			tinfo.tbl_ul_temp_struct_B3.idx[i]= (*pdesc)->table->idx[i];
			tinfo.tbl_ul_temp_struct_B3.val[i]= (*pdesc)->table->val[i] ;
		}
		else if((*band == 0x00)&&(*tblType == 0x06))
		{
			tinfo.tbl_dl_temp_struct_B28.idx[i]= (*pdesc)->table->idx[i];
			tinfo.tbl_dl_temp_struct_B28.val[i]= (*pdesc)->table->val[i] ;
		}

		else if((*band == 0x00)&&(*tblType == 0x07))
		{
			tinfo.tbl_ul_temp_struct_B28.idx[i]= (*pdesc)->table->idx[i];
			tinfo.tbl_ul_temp_struct_B28.val[i]= (*pdesc)->table->val[i] ;
		}


	}
	saveTempTbl(&tinfo);
	(*pdesc)->Save((*pdesc)->fname, (*pdesc)->table);
#endif


	return (0);
}

int TblOfsCtrlReq(char *buf, short *band, uchar *tblType, struct tbl_desc **pdesc)
{
#if 0
	unsigned int 		len = 0;
	unsigned int		swap;
	int	 				i;
	uchar 				type;
	uchar 				size;

	/*	1Byte : Reserved 	*/
	len+=1;
	/* 	1Byte : Frame Type 	*/
	len+=1;
	/* 	2Byte : Frame Len	*/
	len+=2;
	
	/*	band select : 1Byte */
	*band = buf[len++];
		
	/* 	Table Type	: 1Byte */
	type = buf[len++];		
	
		
	if (type >= NUMB_TBL) {
		*tblType = 0;
		*pdesc = 0;
		return (-1);
	}

	type += (*band)*20;
	*tblType = type;
	*pdesc = getTblDesc(type);
		
	(*pdesc)->Save((*pdesc)->fname, (*pdesc)->table);
#endif
	return (0);
}

void IcsStatReq(char *buf, int *source_id, int *dest_id, short *band, short *Chan)
{
	unsigned int 	len = 0;
//	unsigned int	swap;
	unsigned short	bd=0,ch=0;


	/* 3 Bytes : Source Id */
	*source_id = ((unsigned char)buf[len]) | ((unsigned char)buf[len + 1] << 8) |
	             ((unsigned char)buf[len + 2] << 16);
	len += 3;

	/* 3 Bytes : Destination ID */
	*dest_id = ((unsigned char)buf[len]) | ((unsigned char)buf[len + 1] << 8) |
	           ((unsigned char)buf[len + 2] << 16);
	len += 3;

	/* 	1 Byte : Command	*/
	len += 1;

	/* 	2 Byte : Length	*/
	len += 2;

	memcpy((void *)&bd, &buf[len], 1);	len+=1;  	 /*	band select (CDMA/PCS) 1byte*/
	*band = bd;

	memcpy((void *)&ch, &buf[len], 1);	len+=1;  	 /*	cancel channel (DL/UL) */
	*Chan = ch;


}

int IcsStatAck(char *buf, int source_id, int dest_id, short band, unsigned char cmd)
{
	unsigned int  	i = 0;
	unsigned int 	len = 0;
	unsigned int 	dlen,path,fa;
	unsigned char 	sync = 0x16;
	unsigned char 	null = 0x0;
	unsigned short	swap;
	unsigned int 	crc;

#if 0
	struct repeater_struct	*prpt;
	struct ics_struct 		*idev;
	struct ics_struct       *idev_sb0;
	struct ics_struct       *idev_sb1;

    prpt = getRptDev();

	/* get sub-block devices for the requested band */
	idev_sb0 = getIcsDev(band, 0);
	idev_sb1 = getIcsDev(band, 1);

	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
//	memcpy((void *)&buf[len], (void *)&null, 1); len+=1;
//	memcpy((void *)&buf[len], (void *)&cmd, 1); len+=1;

	/* Source ID (Response Source = Request Dest) */
	buf[len++] = (dest_id) & 0xFF;
	buf[len++] = (dest_id >> 8) & 0xFF;
	buf[len++] = (dest_id >> 16) & 0xFF;

	/* Dest ID (Response Dest = Request Source) */
	buf[len++] = (source_id) & 0xFF;
	buf[len++] = (source_id >> 8) & 0xFF;
	buf[len++] = (source_id >> 16) & 0xFF;

		/* Command type */
		buf[len++] = cmd;
		/* lengh */
		len+=2;


//   /* len, 2byte*/
//	len+=2;
//
//   /* 1. Reserved, 1byte*/
//	len+=1;

	/*2.  BAND0 Alive, 1byte */
	buf[len++] =  prpt->repeater_desc[0].alive;

	/*3. BAND1 Alive, 1byte */
	buf[len++] =  prpt->repeater_desc[1].alive;

	/*4. BAND2 Alive, 1byte */
	buf[len++] =  prpt->repeater_desc[2].alive;

	/*5. BAND0 Name, 16byte */
	for(i=0;i<16;i++)
		buf[len++] = prpt->repeater_desc[0].bname[i];

	/*6. BAND1 Name, 16byte */
	for(i=0;i<16;i++)
		buf[len++] = prpt->repeater_desc[1].bname[i];

	/*7. BAND2 Name, 16byte */
	for(i=0;i<16;i++)
		buf[len++] =  prpt->repeater_desc[2].bname[i];

	for(path=0; path<2; path++) {  /* path: 0=DL, 1=UL */
			/* SB1 (idev_sb0) */
			swap = swap2((short)idev_sb0->fbk_pwr[path]); memcpy((void *)&buf[len], (void *)&swap, 2); len+=2;
			swap = swap2((short)idev_sb0->lms_pwr[path]); memcpy((void *)&buf[len], (void *)&swap, 2); len+=2;
			swap = swap2((short)idev_sb0->att_gain[path]); memcpy((void *)&buf[len], (void *)&swap, 2); len+=2;
			swap = swap2((short)idev_sb0->alc_setp[path]); memcpy((void *)&buf[len], (void *)&swap, 2); len+=2;
			swap = swap2((short)idev_sb0->alc_gain[path]); memcpy((void *)&buf[len], (void *)&swap, 2); len+=2;
			swap = swap2((short)idev_sb0->man_gain[path]); memcpy((void *)&buf[len], (void *)&swap, 2); len+=2;
			swap = swap2((short)idev_sb0->ref_gain[path]); memcpy((void *)&buf[len], (void *)&swap, 2); len+=2;
			swap = swap2((short)idev_sb0->att_pwr[path]); memcpy((void *)&buf[len], (void *)&swap, 2); len+=2;
			swap = swap2((short)idev_sb0->usr_gain[path]); memcpy((void *)&buf[len], (void *)&swap, 2); len+=2;
			swap = swap2((short)idev_sb0->duc_pwr[path]); memcpy((void *)&buf[len], (void *)&swap, 2); len+=2;
			swap = swap2((short)idev_sb0->iso[path]); memcpy((void *)&buf[len], (void *)&swap, 2); len+=2;

			/* SB2 (idev_sb1) */
			swap = swap2((short)idev_sb1->fbk_pwr[path]); memcpy((void *)&buf[len], (void *)&swap, 2); len+=2;
			swap = swap2((short)idev_sb1->lms_pwr[path]); memcpy((void *)&buf[len], (void *)&swap, 2); len+=2;
			swap = swap2((short)idev_sb1->att_gain[path]); memcpy((void *)&buf[len], (void *)&swap, 2); len+=2;
			swap = swap2((short)idev_sb1->alc_setp[path]); memcpy((void *)&buf[len], (void *)&swap, 2); len+=2;
			swap = swap2((short)idev_sb1->alc_gain[path]); memcpy((void *)&buf[len], (void *)&swap, 2); len+=2;
			swap = swap2((short)idev_sb1->man_gain[path]); memcpy((void *)&buf[len], (void *)&swap, 2); len+=2;
			swap = swap2((short)idev_sb1->ref_gain[path]); memcpy((void *)&buf[len], (void *)&swap, 2); len+=2;
			swap = swap2((short)idev_sb1->att_pwr[path]); memcpy((void *)&buf[len], (void *)&swap, 2); len+=2;
			swap = swap2((short)idev_sb1->usr_gain[path]); memcpy((void *)&buf[len], (void *)&swap, 2); len+=2;
			swap = swap2((short)idev_sb1->duc_pwr[path]); memcpy((void *)&buf[len], (void *)&swap, 2); len+=2;
			swap = swap2((short)idev_sb1->iso[path]); memcpy((void *)&buf[len], (void *)&swap, 2); len+=2;
		}

	/* DL ALC OnOff */
	buf[len++] = idev_sb0->alc_onoff[DL];

	/* DL AGC OnOff */
	buf[len++] = idev_sb0->agc_onoff[DL];

	/* DL ICS OnOff */
	buf[len++] = idev_sb0->ics_onoff[DL];

	/* UL ALC OnOff */
	buf[len++] = idev_sb0->alc_onoff[UL];

	/* UL AGC OnOff */
	buf[len++] = idev_sb0->agc_onoff[UL];

	/* UL ICS OnOff */
	buf[len++] = idev_sb0->ics_onoff[UL];

	/* CRC Insertion */
	dlen = len-8-5;
	//dlen = 100;
	swap = swap2(dlen);
	memcpy((void *)&buf[11], (void *)&swap, 2);
	crc=Generate_CRC((char *)&buf[4],len-4);
	crc = swap2(crc);
	memcpy((void *)&buf[len], (void *)&crc, 2); len+=2;		// CRC
#endif
	return (len);
	//putbytes(buf,len);
}



void IcsCtrlReq(char *buf, int *source_id, int *dest_id, short *band, short *Chan)
{
	int	i;
	unsigned int 	len = 0;
	unsigned char 	tx_flag[2];
	unsigned char 	rx_flag[2];
	unsigned short	swap;

	struct ics_struct *idev_sb0;
	struct ics_struct *idev_sb1;

	/* 3 Bytes : Source Id */
	*source_id = ((unsigned char)buf[len]) | ((unsigned char)buf[len + 1] << 8) |
	             ((unsigned char)buf[len + 2] << 16);
	len += 3;

	/* 3 Bytes : Destination ID */
	*dest_id = ((unsigned char)buf[len]) | ((unsigned char)buf[len + 1] << 8) |
	           ((unsigned char)buf[len + 2] << 16);
	len += 3;

	/* 	1 Byte : Command	*/
	len += 1;

	/* 	2 Byte : Length	*/
	len += 2;
#if 0
	/*	band select : 1Byte */
	*band = buf[len++];
	idev_sb0 = getIcsDev(*band, 0);
	idev_sb1 = getIcsDev(*band, 1);

	/*1.~4. 4Byte : TX / RX masks	*/
	for(i=0;i<2;i++)
		tx_flag[i] = buf[len++];

	for(i=0;i<2;i++)
		rx_flag[i] = buf[len++];

	/*6. DL AGC_On/Off */
	if (tx_flag[0] & 0x08) {
		memcpy((void *)&idev_sb0->agc_onoff[DL], &buf[len], 1);
		setIcsAgcOnOff(idev_sb0, DL, idev_sb0->agc_onoff[DL]);
		memcpy((void *)&idev_sb1->agc_onoff[DL], &buf[len], 1);
		setIcsAgcOnOff(idev_sb1, DL, idev_sb1->agc_onoff[DL]);
	}
	len+=1;

	/*7. DL ALC_On/Off */
	if (tx_flag[0] & 0x02) {
		memcpy((void *)&idev_sb0->alc_onoff[DL], &buf[len], 1);
		memcpy((void *)&idev_sb1->alc_onoff[DL], &buf[len], 1);
		setIcsAlcOnOff(idev_sb0, DL, idev_sb0->alc_onoff[DL]);
		setIcsAlcOnOff(idev_sb1, DL, idev_sb1->alc_onoff[DL]);
	}
	len+=1;

	/*8. DL ICS_On/Off (Unconditional read) */
	memcpy((void *)&idev_sb0->ics_onoff[DL], &buf[len], 1);
	memcpy((void *)&idev_sb1->ics_onoff[DL], &buf[len], 1);
	len+=1;

	/*9. UL AGC_On/Off */
	if (rx_flag[0] & 0x08) {
		memcpy((void *)&idev_sb0->agc_onoff[UL], &buf[len], 1);
		memcpy((void *)&idev_sb1->agc_onoff[UL], &buf[len], 1);
		setIcsAgcOnOff(idev_sb0, UL, idev_sb0->agc_onoff[UL]);
		setIcsAgcOnOff(idev_sb1, UL, idev_sb1->agc_onoff[UL]);
	}
	len+=1;

	/*10. UL ALC_On/Off */
	if (rx_flag[0] & 0x02) {
		memcpy((void *)&idev_sb0->alc_onoff[UL], &buf[len], 1);
		memcpy((void *)&idev_sb1->alc_onoff[UL], &buf[len], 1);
		setIcsAlcOnOff(idev_sb0, UL, idev_sb0->alc_onoff[UL]);
		setIcsAlcOnOff(idev_sb1, UL, idev_sb1->alc_onoff[UL]);
	}
	len+=1;

	/*11. UL ICS_On/Off (Unconditional read) */
	memcpy((void *)&idev_sb0->ics_onoff[UL], &buf[len], 1);
	memcpy((void *)&idev_sb1->ics_onoff[UL], &buf[len], 1);
	len+=1;

/*LTE*/
	/*12. LTE DL ATT_GAIN */
	if (tx_flag[0] & 0x01) {
		memcpy((void *)&swap, &buf[len], 2);
		idev_sb0->att_gain[DL] = swap2(swap);
		idev_sb1->att_gain[DL] = swap2(swap);
		setIcsAttGain(idev_sb0, DL, 0, idev_sb0->att_gain[DL]);
		setIcsAttGain(idev_sb1, DL, 0, idev_sb0->att_gain[DL]);
	}
	len+=2;

	/*13. LTE DL ALC_SETP */
	if (tx_flag[0] & 0x04) {
		memcpy((void *)&swap, &buf[len], 2);
		idev_sb0->alc_setp[DL] = swap2(swap);
		setIcsAlcSetp(idev_sb0, DL,  idev_sb0->alc_setp[DL]);
		idev_sb1->alc_setp[DL] = swap2(swap);
		setIcsAlcSetp(idev_sb1, DL,  idev_sb1->alc_setp[DL]);
	}
	len+=2;

	/*14. LTE DL Man Gain (Unconditional read) */
	memcpy((void *)&swap, &buf[len], 2);
	idev_sb0->man_gain[DL] = swap2(swap);
	idev_sb1->man_gain[DL] = swap2(swap);
	len+=2;

	/*15. LTE DL User Gain */
	if (tx_flag[0] & 0x10) {
		memcpy((void *)&swap, &buf[len], 2);
		idev_sb0->init_gain[DL] = swap2(swap);
		setIcsUsrGain(idev_sb0, DL, idev_sb0->init_gain[DL]);
		idev_sb1->init_gain[DL] = swap2(swap);
		setIcsUsrGain(idev_sb1, DL, idev_sb1->init_gain[DL]);
	}
	len+=2;

	/*16. LTE UL ATT_GAIN */
	if (rx_flag[0] & 0x01) {
		memcpy((void *)&swap, &buf[len], 2);
		idev_sb0->att_gain[UL] = swap2(swap);
		idev_sb1->att_gain[UL] = swap2(swap);
		setIcsAttGain(idev_sb0, UL, 0, idev_sb0->att_gain[UL]);
		setIcsAttGain(idev_sb1, UL, 0, idev_sb1->att_gain[UL]);
	}
	len+=2;

	/*17. LTE UL ALC_SETP */
	if (rx_flag[0] & 0x04) {
		memcpy((void *)&swap, &buf[len], 2);
		idev_sb0->alc_setp[UL] = swap2(swap);
		setIcsAlcSetp(idev_sb0, UL,  idev_sb0->alc_setp[UL]);
		idev_sb1->alc_setp[UL] = swap2(swap);
		setIcsAlcSetp(idev_sb1, UL,  idev_sb1->alc_setp[UL]);
	}
	len+=2;

	/*18. LTE UL Man Gain (Unconditional read) */
	memcpy((void *)&swap, &buf[len], 2);
	idev_sb0->man_gain[UL] = swap2(swap);
	idev_sb1->man_gain[UL] = swap2(swap);
	len+=2;

	/*19. LTE UL User Gain */
	if (rx_flag[0] & 0x10) {
		memcpy((void *)&swap, &buf[len], 2);
		idev_sb0->init_gain[UL] = swap2(swap);
		idev_sb1->init_gain[UL] = swap2(swap);
		setIcsUsrGain(idev_sb0, UL, idev_sb0->init_gain[UL]);
		setIcsUsrGain(idev_sb1, UL, idev_sb1->init_gain[UL]);
	}
	len+=2;

	/* Save Ics/Control Info */
	if (tx_flag[0] != 0 || tx_flag[1] != 0
		||rx_flag[0] != 0 || rx_flag[1] != 0 ) {
		saveIcsInfo(idev_sb0);
		saveIcsInfo(idev_sb1);
	}
#endif
}
void AdcStatReq(char *buf, int *source_id, int *dest_id, short *band)
{
	unsigned int len = 0;
	unsigned int bd=0;

	/* 3 Bytes : Source Id */
	*source_id = ((unsigned char)buf[len]) | ((unsigned char)buf[len + 1] << 8) |
	             ((unsigned char)buf[len + 2] << 16);
	len += 3;

	/* 3 Bytes : Destination ID */
	*dest_id = ((unsigned char)buf[len]) | ((unsigned char)buf[len + 1] << 8) |
	           ((unsigned char)buf[len + 2] << 16);
	len += 3;

			/* 	1 Byte : Command	*/
			len += 1;

			/* 	2 Byte : Length	*/
			len += 2;

	memcpy((void *)&bd, &buf[len], 1);	len+=1;
	*band = bd;
}

///* AdcStatAck()
// * fwd_hpa_det, rvs_hpa_det 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓, hw_Adc.c책占승졗э옙�꽓챙�쒋꽓 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓챠�쑣맡ο옙혻챦쩔쩍 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓.
// * 책占승졗э옙�꽓챙�쒋꽓 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓 책占승졗э옙�꽓챙�쒋꽓책占승졗�흸�녍р�벬돤��쒋꽓책占승졗э옙�꽓챙�쒋꽓 PC책占승졗э옙�꽓챙�쒋꽓 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗р�뮤뮨ヂづ뮼��쒋꽓 책占승졗э옙�꽓챙�쒋꽓.
// */
int AdcStatAck(char *buf, int source_id, int dest_id, short band, unsigned char cmd)
{
	unsigned int 	len = 0;
	unsigned int 	dlen;
	unsigned char 	sync = 0x16;
	unsigned char 	null = 0x0;
	unsigned short	swap;
	unsigned int 	crc, swap16;


	// struct repeater_struct	*prpt;
	// prpt = getRptDev();

	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;

	/* Source ID (Response Source = Request Dest) */
	buf[len++] = (dest_id) & 0xFF;
	buf[len++] = (dest_id >> 8) & 0xFF;
	buf[len++] = (dest_id >> 16) & 0xFF;

	/* Dest ID (Response Dest = Request Source) */
	buf[len++] = (source_id) & 0xFF;
	buf[len++] = (source_id >> 8) & 0xFF;
	buf[len++] = (source_id >> 16) & 0xFF;

		/* Command type */
		buf[len++] = cmd;
		/* lengh */
		len+=2;



//
//	memcpy((void *)&buf[len], (void *)&null, 1); len+=1;
//	memcpy((void *)&buf[len], (void *)&cmd, 1); len+=1;
//	len+=2;
//
//	buf[len++] = 0;

//	swap = swap2(fwd_hpa_det[band]);
	swap = swap2(1500);
	memcpy((void *)&buf[len], (void *)&swap, 2); len+=2;						/* FWD_HPA_DET	*/
//	swap = swap2(rvs_hpa_det[band]);
	swap = swap2(1900);
	memcpy((void *)&buf[len], (void *)&swap, 2); len+=2;						/* RVS_HPA_DET	*/

	/* 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓 책占승졗�힋쨔챘�쑣맡��쒋꽓, 2byte */
	// swap = swap2(prpt->temperature*100);	// TEMP_ALARM_OFFSET 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓 책占승졗р�뮤ッモ�쑣맡��쒋꽓  책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓 책占승졗р�뮴벭ヂㅲ�왗��쒋꽓책占승졗�흸�씳ヅ믭옙챙�쒋꽓,
	memcpy((void *)&buf[len], (void *)&swap, 2); len+=2;

	/*20. BAND SB0 DL input power, 2byte */
	//if((prpt->repeater_desc[band].alive == 0x01) || (prpt->repeater_desc[band].alive == 0x03)){
//		swap16 = swap2(prpt->sys_dl_input_pwr[band][0]);
//		memcpy((void *)&buf[len], (void *)&swap16, 2);
	//}
	//else if((prpt->repeater_desc[band].alive == 0x02)){
	//	swap16 = swap2(prpt->sys_dl_input_pwr[band][1]);
	//	memcpy((void *)&buf[len], (void *)&swap16, 2);
	//}
//	len+=2;

	/*21. BAND SB0 DL output power, 2byte */
	//if((prpt->repeater_desc[band].alive == 0x01) || (prpt->repeater_desc[band].alive == 0x03)){
//		swap16 = swap2(prpt->sys_dl_output_pwr[band][0]);
//		memcpy((void *)&buf[len], (void *)&swap16, 2);
	//}
	//else if((prpt->repeater_desc[band].alive == 0x02)){
	//	swap16 = swap2(prpt->sys_dl_output_pwr[band][1]);
	//	memcpy((void *)&buf[len], (void *)&swap16, 2);
	//}
//	len+=2;


	/*22. BAND SB0 UL input power, 2byte */
	//if((prpt->repeater_desc[band].alive == 0x01) || (prpt->repeater_desc[band].alive == 0x03)){
//		swap16 = swap2(prpt->sys_ul_input_pwr[band][0]);
//		memcpy((void *)&buf[len], (void *)&swap16, 2);
	//}
	//else if((prpt->repeater_desc[band].alive == 0x02)){
	//	swap16 = swap2(prpt->sys_ul_input_pwr[band][1]);
	//	memcpy((void *)&buf[len], (void *)&swap16, 2);
	//}
//	len+=2;

	/*22. BAND SB0 UL output power, 2byte */
	//if((prpt->repeater_desc[band].alive == 0x01) || (prpt->repeater_desc[band].alive == 0x03)){
//		swap16 = swap2(prpt->sys_ul_output_pwr[band][0]);
//		memcpy((void *)&buf[len], (void *)&swap16, 2);
	//}
	//else if((prpt->repeater_desc[band].alive == 0x02)){
	//	swap16 = swap2(prpt->sys_ul_output_pwr[band][1]);
	//	memcpy((void *)&buf[len], (void *)&swap16, 2);
	//}
//	len+=2;

	/* CRC Insertion */
	dlen = len-8-5;
	swap = swap2(dlen);
	memcpy((void *)&buf[11], (void *)&swap, 2);
	crc=Generate_CRC((char *)&buf[4],len-4);
	crc = swap2(crc);
	memcpy((void *)&buf[len], (void *)&crc, 2); len+=2;		// CRC

//	/* ST USB Tx 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓 64byte 책占승졗э옙�꽓챙�쒋꽓 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗р�뮤뮨ぢ뱄옙챙�쒋꽓 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓, 64책占승졗э옙�꽓챙�쒋꽓 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗�쩔쩍 padding 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗�흸�씳ヅ믭옙챙�쒋꽓.
//	*/
//	while(len%64 != 0 ) {
//		buf[len++] = 0;
//	}
//
//	/* 책占승졗�흸占시ヅ믭옙챙�쒋꽓 buffer size 책占승졗э옙�꽓챙�쒋꽓 2048책占승졗э옙�꽓챙�쒋꽓
//	*/
//	if(len > 2048)
//		len = 2048;

	//putbytes(buf,len);
	return (len);
}

int LogDataDelAck(char *buf, unsigned char cmd)
{
//	unsigned int 	len = 0;
//	unsigned short 	dlen;
//	unsigned char 	sync = 0x16;
//	unsigned short	swap16;
//	unsigned int 	crc;
//	struct history_info *hdev;
//
//	hdev = getHfoDev();
//
//
//	/* Erased */
//	//logDataAllErase(hdev);
//
//	/* SYNC */
//	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
//	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
//	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
//	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
//
//	/* reserved */
//	len+=1;
//
//	/* CMD */
//	buf[len++] = cmd;
//
//	/* Length */
//	len+=2;
//
//	/* CRC Insertion */
//	dlen = len-8;
//	dlen = swap2(dlen);
//	memcpy((void *)&buf[6], (void *)&dlen, 2);
//
//	crc=Generate_CRC((char *)&buf[4],len-4);
//	crc = swap2(crc);
//	memcpy((void *)&buf[len], (void *)&crc, 2); len+=2;

//	/* ST USB Tx 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓 64byte 책占승졗э옙�꽓챙�쒋꽓 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗р�뮤뮨ぢ뱄옙챙�쒋꽓 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓, 64책占승졗э옙�꽓챙�쒋꽓 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗�쩔쩍 padding 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗�흸�씳ヅ믭옙챙�쒋꽓.
//	*/
//	while(len%64 != 0 ) {
//		buf[len++] = 0;
//	}
//
//	/* 책占승졗�흸占시ヅ믭옙챙�쒋꽓 buffer size 책占승졗э옙�꽓챙�쒋꽓 2048책占승졗э옙�꽓챙�쒋꽓
//	*/
//	if(len > 2048)
//		len = 2048;

	return (0);
}

void LogDataLoadReq(char *buf, short *count)
{
	unsigned int 		len = 0;
	unsigned short		swap16;

	/*	reserved 	*/
	len+=1;
	/*	cmd 	*/
	len+=1;
	/*	Length 	*/
	len+=2;

	memcpy((void *)&swap16, (void *)&buf[len], 2);
	*count = swap2(swap16);
}

int LogDataLoadAck(char *buf, short count, unsigned char cmd)
{
//	unsigned int 			len = 0;
//	unsigned short 			dlen;
//	unsigned char 			sync = 0x16;
//	unsigned short			swap16;
//	unsigned int 			swap32;
//	unsigned int 			crc;
//	struct repeater_struct	*prpt;
//	struct history_info 	*hdev;
//
//	hdev = getHfoDev();
//
//	prpt = getRptDev();
//
//	loadHistory(hdev,count);
//
//	/* SYNC */
//	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
//	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
//	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
//	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
//
//	/* reserved */
//	len+=1;
//	/* CMD */
//	buf[len++] = cmd;
//	/* Length */
//	len+=2;
//
//	/* 1. Log Data Point, 2byte  */
//	swap16 = swap2(count);
//	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
//
//	/* 2. Log year, 1byte */
//	buf[len++] = hdev->year;
//
//	/* 3. Log month, 1byte */
//	buf[len++] = hdev->month;
//
//	/* 4. Log date, 1byte */
//	buf[len++] = hdev->date;
//
//	/* 5. Log hour, 1byte */
//	buf[len++] = hdev->hour;
//
//	/* 6. Log min, 1byte */
//	buf[len++] = hdev->min;
//
//	/* 7. Log sec, 1byte */
//	buf[len++] = hdev->sec;
//
//	/* 8. 900M SB0 dl_input_pwr, 2byte  */
//	swap16 = swap2(hdev->sys_dl_input_pwr[0][0]);
//	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
//
//
//	/* 9. 900M SB0 dl_output_pwr, 2byte  */
//	swap16 = swap2(hdev->sys_dl_output_pwr[0][0]);
//	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
//
//
//	/* 10. 900M SB0 dl_gain, 2byte  */
//	swap16 = swap2(hdev->sys_dl_gain[0][0]);
//	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
//
//
//	/* 11. 900M SB0 dl_iso, 2byte  */
//	swap16 = swap2(hdev->sys_dl_iso[0][0]);
//	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
//
//	/* 12. 900M SB1 dl_input_pwr, 2byte  */
//	swap16 = swap2(hdev->sys_dl_input_pwr[0][1]);
//	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
//
//
//	/* 13. 900M SB1 dl_output_pwr, 2byte  */
//	swap16 = swap2(hdev->sys_dl_output_pwr[0][1]);
//	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
//
//
//	/* 14. 900M SB1 dl_gain, 2byte  */
//	swap16 = swap2(hdev->sys_dl_gain[0][1]);
//	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
//
//
//	/* 15. 900M SB1 dl_iso, 2byte  */
//	swap16 = swap2(hdev->sys_dl_iso[0][1]);
//	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
//
//	/* 16. 900M Total dl_output power , 2byte  */
//	swap16 = swap2(hdev->sys_dl_output_pwr[0]);
//	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
//
//	/* 17. 900M SB0 ul_input_pwr, 2byte  */
//	swap16 = swap2(hdev->sys_ul_input_pwr[0][0]);
//	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
//
//
//	/* 18. 900M SB0 ul_output_pwr, 2byte  */
//	swap16 = swap2(hdev->sys_ul_output_pwr[0][0]);
//	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
//
//
//	/* 19. 900M SB0 ul_gain, 2byte  */
//	swap16 = swap2(hdev->sys_ul_gain[0][0]);
//	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
//
//
//	/* 20. 900M SB0 ul_iso, 2byte  */
//	swap16 = swap2(hdev->sys_ul_iso[0][0]);
//	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
//
//	/* 21. 900M SB1 ul_input_pwr, 2byte  */
//	swap16 = swap2(hdev->sys_ul_input_pwr[0][1]);
//	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
//
//
//	/* 22. 900M SB1 ul_output_pwr, 2byte  */
//	swap16 = swap2(hdev->sys_ul_output_pwr[0][1]);
//	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
//
//
//	/* 23. 900M SB1 ul_gain, 2byte  */
//	swap16 = swap2(hdev->sys_ul_gain[0][1]);
//	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
//
//
//	/* 24. 900M SB1 ul_iso, 2byte  */
//	swap16 = swap2(hdev->sys_ul_iso[0][1]);
//	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
//
//	/* 25. 900M Total ul_output power , 2byte  */
//	swap16 = swap2(hdev->sys_ul_output_pwr_tot[0]);
//	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
//
//	/* 26. 2.1G SB0 dl_input_pwr, 2byte  */
//	swap16 = swap2(hdev->sys_dl_input_pwr[1][0]);
//	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
//
//
//	/* 27. 2.1G SB0 dl_output_pwr, 2byte  */
//	swap16 = swap2(hdev->sys_dl_output_pwr[1][0]);
//	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
//
//
//	/* 28. 2.1G SB0 dl_gain, 2byte  */
//	swap16 = swap2(hdev->sys_dl_gain[1][0]);
//	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
//
//
//	/* 29. 2.1G SB0 dl_iso, 2byte  */
//	swap16 = swap2(hdev->sys_dl_iso[1][0]);
//	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
//
//	/* 30. 2.1G SB1 dl_input_pwr, 2byte  */
//	swap16 = swap2(hdev->sys_dl_input_pwr[1][1]);
//	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
//
//
//	/* 31. 2.1G SB1 dl_output_pwr, 2byte  */
//	swap16 = swap2(hdev->sys_dl_output_pwr[1][1]);
//	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
//
//
//	/* 32. 2.1G SB1 dl_gain, 2byte  */
//	swap16 = swap2(hdev->sys_dl_gain[1][1]);
//	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
//
//
//	/* 33. 2.1G SB1 dl_iso, 2byte  */
//	swap16 = swap2(hdev->sys_dl_iso[1][1]);
//	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
//
//	/* 34. 2.1G Total dl_output power , 2byte  */
//	swap16 = swap2(hdev->sys_dl_output_pwr[1]);
//	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
//
//	/* 35. 2.1G SB0 ul_input_pwr, 2byte  */
//	swap16 = swap2(hdev->sys_ul_input_pwr[1][0]);
//	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
//
//
//	/* 36. 2.1G SB0 ul_output_pwr, 2byte  */
//	swap16 = swap2(hdev->sys_ul_output_pwr[1][0]);
//	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
//
//
//	/* 37. 2.1G SB0 ul_gain, 2byte  */
//	swap16 = swap2(hdev->sys_ul_gain[1][0]);
//	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
//
//
//	/* 38. 2.1G SB0 ul_iso, 2byte  */
//	swap16 = swap2(hdev->sys_ul_iso[1][0]);
//	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
//
//	/* 39. 2.1G SB1 ul_input_pwr, 2byte  */
//	swap16 = swap2(hdev->sys_ul_input_pwr[1][1]);
//	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
//
//
//	/* 40. 2.1G SB1 ul_output_pwr, 2byte  */
//	swap16 = swap2(hdev->sys_ul_output_pwr[1][1]);
//	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
//
//
//	/* 41. 2.1G SB1 ul_gain, 2byte  */
//	swap16 = swap2(hdev->sys_ul_gain[1][1]);
//	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
//
//
//	/* 42. 2.1G SB1 ul_iso, 2byte  */
//	swap16 = swap2(hdev->sys_ul_iso[1][1]);
//	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;
//
//	/* 43. 2.1G Total ul_output power , 2byte  */
//	swap16 = swap2(hdev->sys_ul_output_pwr_tot[1]);
//	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

//	/* 44. 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓 책占승졗�힋쨔챘�쑣맡��쒋꽓, 2byte */
//
//	swap16 = swap2(hdev->temperature*100);
//	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;

//	/* 45. 900M SB0 FA Select , 1byte */
//	buf[len++] = hdev->sys_fa_ctrl[0][0];
//
//	/* 46. 900M SB1 FA Select , 1byte */
//	buf[len++] = hdev->sys_fa_ctrl[0][1];
//
//	/* 47. 2.1G SB0 FA Select , 1byte */
//	buf[len++] = hdev->sys_fa_ctrl[1][0];
//
//	/* 48. 2.1G SB1 FA Select , 1byte */
//	buf[len++] = hdev->sys_fa_ctrl[1][1];

//	/* 29. Alarm , 4byte*/
//	swap32 = swap4(hdev->alarm_flag);
//	memcpy((void *)&buf[len], (void *)&swap32, 4); len+=4;
//
//	/* CRC Insertion */
//	dlen = len-8;
//	dlen = swap2(dlen);
//	memcpy((void *)&buf[6], (void *)&dlen, 2);
//
//	crc=Generate_CRC((char *)&buf[4],len-4);
//	crc = swap2(crc);
//	memcpy((void *)&buf[len], (void *)&crc, 2); len+=2;

//	/* ST USB Tx 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓 64byte 책占승졗э옙�꽓챙�쒋꽓 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗р�뮤뮨ぢ뱄옙챙�쒋꽓 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓, 64책占승졗э옙�꽓챙�쒋꽓 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗�쩔쩍 padding 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗�흸�씳ヅ믭옙챙�쒋꽓.
//	*/
//	while(len%64 != 0 ) {
//		buf[len++] = 0;
//	}
//
//	/* 책占승졗�흸占시ヅ믭옙챙�쒋꽓 buffer size 책占승졗э옙�꽓챙�쒋꽓 2048책占승졗э옙�꽓챙�쒋꽓
//	*/
//	if(len > 2048)
//		len = 2048;

	return (0);
}

int LogDataCntAck(char *buf, unsigned char cmd)
{
	unsigned int 	len = 0;
	unsigned short 	dlen;
	unsigned char 	sync = 0x16;
	unsigned short	swap16;
	unsigned int 	crc;
	struct repeater_struct	*prpt;

	prpt = getRptDev();

	/* SYNC */
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;

	/* reserved */
	len+=1;
	/* CMD */
	buf[len++] = cmd;
	/* Length */
	len+=2;

	// swap16 = logDataCnt();
	swap16 = swap2(swap16);
	memcpy((void *)&buf[len], (void *)&swap16, 2); len+=2;


	/* CRC Insertion */
	dlen = len-8;
	dlen = swap2(dlen);
	memcpy((void *)&buf[6], (void *)&dlen, 2);

	crc=Generate_CRC((char *)&buf[4],len-4);
	crc = swap2(crc);
	memcpy((void *)&buf[len], (void *)&crc, 2); len+=2;

//	/* ST USB Tx 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓 64byte 책占승졗э옙�꽓챙�쒋꽓 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗р�뮤뮨ぢ뱄옙챙�쒋꽓 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓, 64책占승졗э옙�꽓챙�쒋꽓 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗�쩔쩍 padding 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗�흸�씳ヅ믭옙챙�쒋꽓.
//	*/
//	while(len%64 != 0 ) {
//		buf[len++] = 0;
//	}
//
//	/* 책占승졗�흸占시ヅ믭옙챙�쒋꽓 buffer size 책占승졗э옙�꽓챙�쒋꽓 2048책占승졗э옙�꽓챙�쒋꽓
//	*/
//	if(len > 2048)
//		len = 2048;

	return (len);
}

int UnInstallAck(char *buf, unsigned char cmd)
{
	unsigned int 	len = 0;
	unsigned short 	dlen;
	unsigned char 	sync = 0x16;
	unsigned int 	crc;
	struct repeater_struct	*prpt;
	// struct nms_struct		*pnms;

	// prpt = getRptDev();
	// pnms = getNmsDev();

//	prpt->modem_installed = 1;

//	pnms->antenna_check_flag = 1;
//	pnms->antenna_check_cnt = 0;


	/* SYNC */
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;

	/* reserved */
	len+=1;

	/* CMD */
	buf[len++] = cmd;

	/* Length */
	len+=2;

	/* CRC Insertion */
	dlen = len-8;
	dlen = swap2(dlen);
	memcpy((void *)&buf[6], (void *)&dlen, 2);

	crc=Generate_CRC((char *)&buf[4],len-4);
	crc = swap2(crc);
	memcpy((void *)&buf[len], (void *)&crc, 2); len+=2;

//	/* ST USB Tx 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓 64byte 책占승졗э옙�꽓챙�쒋꽓 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗р�뮤뮨ぢ뱄옙챙�쒋꽓 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓, 64책占승졗э옙�꽓챙�쒋꽓 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗�쩔쩍 padding 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗�흸�씳ヅ믭옙챙�쒋꽓.
//	*/
//	while(len%64 != 0 ) {
//		buf[len++] = 0;
//	}
//
//	/* 책占승졗�흸占시ヅ믭옙챙�쒋꽓 buffer size 책占승졗э옙�꽓챙�쒋꽓 2048책占승졗э옙�꽓챙�쒋꽓
//	*/
//	if(len > 2048)
//		len = 2048;

	return(len);
}

//void ManualModemAck(char *buf, unsigned char cmd)
//{
////	unsigned int 	len = 0;
////	unsigned short 	dlen;
////	unsigned char 	sync = 0x16;
////	unsigned short	swap16;
////	unsigned int 	crc;
////	char	data;
//////	struct repeater_struct	*prpt;
//////	prpt = getRptDev();
////
////	data = 1;
////	setModemPara(MODEM_SERVICE_STATUS_MODE,data,&data);
////
////
////	/* SYNC */
////	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
////	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
////	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
////	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
////
////	/* reserved */
////	len+=1;
////
////	/* CMD */
////	buf[len++] = cmd;
////
////	/* Length */
////	len+=2;
////
////	/* CRC Insertion */
////	dlen = len-8;
////	dlen = swap2(dlen);
////	memcpy((void *)&buf[6], (void *)&dlen, 2);
////
////	crc=Generate_CRC((char *)&buf[4],len-4);
////	crc = swap2(crc);
////	memcpy((void *)&buf[len], (void *)&crc, 2); len+=2;
////
//////	/* ST USB Tx 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓 64byte 책占승졗э옙�꽓챙�쒋꽓 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗р�뮤뮨ぢ뱄옙챙�쒋꽓 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓, 64책占승졗э옙�꽓챙�쒋꽓 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗�쩔쩍 padding 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗�흸�씳ヅ믭옙챙�쒋꽓.
//////	*/
//////	while(len%64 != 0 ) {
//////		buf[len++] = 0;
//////	}
//////
//////	/* 책占승졗�흸占시ヅ믭옙챙�쒋꽓 buffer size 책占승졗э옙�꽓챙�쒋꽓 2048책占승졗э옙�꽓챙�쒋꽓
//////	*/
//////	if(len > 2048)
//////		len = 2048;
////
////	putbytes(buf,len);
//}
//
//
void SysResetAck(char *buf, unsigned char cmd , char chan)
{
	unsigned int 	len = 0;
	unsigned short 	dlen;
	unsigned char 	sync = 0x16;
	unsigned int 	crc;

	// extern 	int Reboot();

	/* SYNC */
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;

	/* reserved */
	len+=1;

	/* CMD */
	buf[len++] = cmd;

	/* Length */
	len+=2;

	/* CRC Insertion */
	dlen = len-8;
	dlen = swap2(dlen);
	memcpy((void *)&buf[6], (void *)&dlen, 2);

	crc=Generate_CRC((char *)&buf[4],len-4);
	crc = swap2(crc);
	memcpy((void *)&buf[len], (void *)&crc, 2); len+=2;

	// if(!chan)
	// 	putbytes(buf,len);
	//else
	//	putbytes2(buf,len);

	//OSTimeDly(1000);
	Reboot();

}

int BtStatAck(char *buf, unsigned char cmd)
{
	int 			i;
	unsigned int 	len = 0;
	unsigned short 	dlen;
	unsigned char 	sync = 0x16;
	unsigned int 	crc;
	// struct bluetooth_struct	*prpt;

	// prpt = getBtDev();

	/* SYNC */
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;

	/* reserved */
	len+=1;

	/* CMD */
	buf[len++] = cmd;

	/* Length */
	len+=2;

	/*	Body */

	/*1. Bluetooth_name , 15byte */
//	for(i=0;i<16;i++){
//		buf[len++] = prpt->bluetooth_name[i];
//	}
//
//	/*2. bluetooth_password, 8byte */
//	for(i=0;i<9;i++){
//		buf[len++] = prpt->bluetooth_password[i];
//	}

	/* CRC Insertion */
	dlen = len-8;
	dlen = swap2(dlen);
	memcpy((void *)&buf[6], (void *)&dlen, 2);

	crc=Generate_CRC((char *)&buf[4],len-4);
	crc = swap2(crc);
	memcpy((void *)&buf[len], (void *)&crc, 2); len+=2;

	return (len);

}

void BtCtrlReq(char *buf)
{
	int 			i;
	unsigned char 	mask[1];
	unsigned int 	len = 0;
	unsigned short 	dlen;
	unsigned char 	sync = 0x16;
	unsigned int 	crc;
	// struct bluetooth_struct	*prpt;

	// prpt = getBtDev();

/* reserved */
	len+=1;
	/*	1Byte : CMD 	*/
	len+=1;
	/* 	2Byte : Length	*/
	len+=2;

	/*1. Bluetooth_name, 15byte */

//	for(i=0;i<16;i++){
//		prpt->bluetooth_name[i] = buf[len++];
//	}
//
//	/*2. bluetooth_password, 8byte */
//	for(i=0;i<9;i++){
//		prpt->bluetooth_password[i] = buf[len++];
//	}

	/* Save Control Info */
	// saveBluetoothInfo(prpt);

}

void BtNameSend(char *buf)
{
	unsigned int 	len = 0;
	unsigned short 	dlen;
	// struct bluetooth_struct	*prpt;

	// prpt = getBtDev();

//	len = sprintf(buf,"AT+BTNAME=%c%s%c",'"',prpt->bluetooth_name,'"');

    //mon_printf("%s \n",buf);
	// putbytes2(buf,len);
//	UART6_PutChar(0x0D);

}

void BtPassSend(char *buf)
{

	unsigned int 	len = 0;

	// struct bluetooth_struct	*prpt;

	// prpt = getBtDev();

//	len = sprintf(buf,"AT+CHPASS=%s",prpt->bluetooth_password);

    //mon_printf("%s \n",buf);
	// putbytes2(buf,len);
//	UART6_PutChar(0x0D);

}

void BtCmdSend(char *buf)
{

	unsigned int 	len = 0;

	// struct bluetooth_struct	*prpt;

	// prpt = getBtDev();

	len = sprintf(buf,"+++");

    //mon_printf("%s\n",buf);
	// putbytes2(buf,len);
//	UART6_PutChar(0x0D);
}

void BtMode3Send(char *buf)
{

	unsigned int 	len = 0;

	// struct bluetooth_struct	*prpt;

	// prpt = getBtDev();

	len = sprintf(buf,"AT+BTMODE,3");

    //mon_printf("%s \n",buf);
	// putbytes2(buf,len);
//	UART6_PutChar(0x0D);
}

uint16_t logDataCnt()
{
	return 0;
}

int errorStatus(char *buf, char *errMsg)
{
	unsigned int 	len = 0;
	unsigned short 	dlen;
	unsigned char 	sync = 0x16;
	unsigned short	swap16;
	unsigned int 	crc;
	unsigned long 	swap32;
	unsigned short  msgLen = strlen(errMsg);

	/* SYNC */
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;
	memcpy((void *)&buf[len], (void *)&sync, 1); len+=1;

	/* reserved */
	len+=1;

	/* CMD */
	buf[len++] = ERROR_STATUS;

	/* Length */
	len+=2;

	/* Error Message */
	memcpy((void *)&buf[len], (void *) errMsg, msgLen); len+=msgLen;

	// Msg data length calculation
	dlen = len-8;
	dlen = swap2(dlen);
	memcpy((void *)&buf[6], (void *)&dlen, 2);

	/* CRC Insertion */
	crc=Generate_CRC((char *)&buf[4],len-4);
	crc = swap2(crc);
	memcpy((void *)&buf[len], (void *)&crc, 2); len+=2;

	return(len);
}


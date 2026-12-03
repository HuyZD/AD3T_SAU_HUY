/* protocol.c
 */
#include "config.h"
#include "genlib.h"
#include "repeater.h"
#include "stddefs.h"
#include <ctype.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// #include "repeater_id.h"
// #include "ics.h"
// #include "psa.h"
#include "protocol_private_sau.h"
#include "tbl.h"

// #include "history.h"
#include "config.h"
#include "device.h"
#include "protocol.h"
#include "topology.h"
#include "uart.h"

sau_status_control_t sau_rpt;

struct sau_status_control_t *getSauDev(void) { return &sau_rpt; }
// extern struct tbl_temp_info_struct			tinfo;

int errorStatus(char *buf, char *errMsg);
extern UART_DEV_NAME uart_names[UART_NUM];
static void FillTestData(sau_status_control_t *prpt);
extern sau_dev_info *p_sau_info;
void logPackage(char *msg, int len, bool logSync);

////////////////////////////////////////////////////////////////////////
// 	Test
////////////////////////////////////////////////////////////////////////
#define PHASE0 0

// struct nms_struct nms_dev;
// struct nms_struct* getNmsDev()
// {
// 	return &nms_dev;
// }

// int TreeAck(char *buf, const frame_info* fr_info)
// {
//     unsigned short len = 0;
//     unsigned short dlen;
//     unsigned short crc;
//     unsigned short temp;

// 	len = MsgHeaderCommon2(buf, fr_info, TREE_ACK);

// 	for (int i = 0; i < DAU_NUM_MAX; i++)
// 	{
// 		if (p_sau_info->dau[i].active)
// 		{
// 			buf[len++] = 0x01;
// 		}
// 		else
// 		{
// 			buf[len++] = 0x00;
// 		}
// 	}

//     buf[len++] = (p_sau_info->sau.type == DEV_TYPE_SAU) ? 0x01 : 0x00;
//     AddMuTree(buf, &len, &p_sau_info->mu);

// 	for (int i = 0; i < SAU_S_NUM_MAX; i++)
// 	{
// 		AddSauSlTree(buf, len, &p_sau_info->sau_sl[i]);
// 	}

//     dlen = len - 15;

//     temp = swap2(dlen);
//     memcpy(&buf[13], &temp, 2);

//     crc = Generate_CRC(&buf[4], len - 4);
//     crc = swap2(crc);

//     memcpy(&buf[len], &crc, 2);
//     len += 2;

//     return len;
// }


int CheckAck(char *buf, unsigned cmd) {
  unsigned short len = 0;
  unsigned short dlen;
  unsigned char sync = 0x16;
  unsigned short crc, swap16;

  memcpy((void *)&buf[len], (void *)&sync, 1);
  len += 1;
  memcpy((void *)&buf[len], (void *)&sync, 1);
  len += 1;
  memcpy((void *)&buf[len], (void *)&sync, 1);
  len += 1;
  memcpy((void *)&buf[len], (void *)&sync, 1);
  len += 1;

  /* Reserved */
  buf[len++] = 0x08;

  /* CMD */
  buf[len++] = cmd;

  /* lengh */
  len += 2;

  /* Repeater Id*/
  swap16 = swap2(AD3T_SAU_Type);
  memcpy((void *)&buf[len], (void *)&swap16, 2);
  len += 2;

  for (int i = 0; i < 10; i++) {
    buf[len++] = 0;
  }

  /* length */
  dlen = len - 8;
  dlen = swap2(dlen);
  memcpy((void *)&buf[6], (void *)&dlen, 2);

  crc = Generate_CRC((char *)&buf[4], len - 4);
  crc = swap2(crc);
  memcpy((void *)&buf[len], (void *)&crc, 2);
  len += 2; // CRC

  return (len);
}
int __TreeAck(char *buf, const frame_info *fr_info, unsigned char cmd) {
  unsigned short len = 0;
  unsigned short dlen;
  unsigned char sync = 0x16;
  unsigned short crc, swap16;
  unsigned char i, j;

  ad3t_topology *prpt = getRptDev_Top();

  len = MsgHeaderCommon2(buf, fr_info, cmd);

  /* DAU 0,1,2 */

  memcpy((void *)&buf[len], (void *)prpt->dau, 3);
  len += 3;
  prpt->sau[0] = 1;
  /* SAU Pri + MU Pri + 16 RU + SAU Sec 1..4 + MU Sec 1..4 + 16 RU */
  for (i = 0; i < MAX_SAU; i++) {
    /* SAU[i] Tree */
    buf[len++] = prpt->sau[i];

    /* MU[i] Tree */
    buf[len++] = prpt->mu[i];

    /* 16 RUs of MU[i] */
    for (j = 0; j < MAX_RU_PER_MU; j++) {
      buf[len++] = prpt->ru[i][j];
    }
  }

  dlen = len - 15;
  dlen = swap2(dlen);
  memcpy((void *)&buf[13], (void *)&dlen, 2);

  crc = Generate_CRC((char *)&buf[4], len - 4);
  crc = swap2(crc);
  memcpy((void *)&buf[len], (void *)&crc, 2);
  len += 2; // CRC

  return (len);
}

void PsaStatReq(char *buf, short *band,short *Chan) {
  unsigned int len = 0;
  unsigned int ch = 0, bd = 0;

  /* 4 Bytes : Source Id */

  len += 4;

  /* 4 Bytes : Destination ID */

  len += 4;

  /* 	1 Byte : Command	*/
  len += 1;

  /* 	2 Byte : Length	*/
  len += 2;

  memcpy((void *)&bd, &buf[len], 1);
  len += 1;
  *band = bd;

  memcpy((void *)&ch, &buf[len], 1);
  len += 1;
  *Chan = ch;
}

int PsaStatAck(char *buf,   const frame_info *fr_info, short band, short chan,
               char cmd) {
  unsigned short len = 0;
  unsigned short dlen;
  unsigned char sync = 0x16;
  unsigned short crc;

 len = MsgHeaderCommon2(buf, fr_info, cmd);

  /* PSA Band */
  buf[len++] = band;

  /* PSA Chan */
  buf[len++] = chan;

  /* PSA */
  len += TestPsa((char *)&buf[len]);

  /* length */
  dlen = len - 15;
  dlen = swap2(dlen);
  memcpy((void *)&buf[13], (void *)&dlen, 2);

  crc = Generate_CRC((char *)&buf[4], len - 4);
  crc = swap2(crc);
  memcpy((void *)&buf[len], (void *)&crc, 2);
  len += 2; // CRC

  return (len);
}

int MainStatAck(char *buf, const frame_info *fr_info, unsigned char cmd) {
  unsigned short len = 0;
  unsigned short dlen;
  unsigned short crc;
  int i;
  unsigned int swap16;
  static bool is_fill = false;
  sau_status_control_t *prpt;

  prpt = getSauDev();

  if(!is_fill){
  // Fill test data
  FillTestData(prpt);
  is_fill = true;  
  }


  len = MsgHeaderCommon2(buf, fr_info, cmd);

  /*	Body */
  /*1. Repeater Model Name, 10byte */
  for (i = 0; i < 10; i++) {
    buf[len++] = prpt->repeater_model_name[i];
  }

  /*2. Repeater type, 10byte */
  for (i = 0; i < 10; i++) {
    buf[len++] = prpt->repeater_type[i];
  }

  /*3. Repeater Maker, 10 byte */
  for (i = 0; i < 10; i++) {
    buf[len++] = prpt->repeater_maker[i];
  }

  /*4. Repeater ID, 2byte */
  //swap16 = swap2(prpt->repeater_id);
  memcpy((void *)&buf[len], (void *)prpt->repeater_id, 2);
  len += 2;

  /*5. MU ID, 1byte */
  buf[len++] = prpt->mu_id;

  /* 6. Boot initialization 1 byte*/
  buf[len++] = prpt->boot_initialization;

  /* 7. is_booted 1 byte*/
  buf[len++] = prpt->is_booted;

  /* No. 8 - Topology Set (1 byte total) */
  buf[len++] = prpt->topology_set;

  /* No. 9 - AGS OnOFF (1 byte total) */
  buf[len++] = prpt->ags_onoff;

  /* No. 10 - ISO OnOFF (1 byte total) */
  buf[len++] = prpt->iso_onoff;

  /* No. 11 - Topology 진행율 (1 byte total) */
  buf[len++] = prpt->topology;

  /* No. 12 - AGS 진행율 (1 byte total) */
  buf[len++] = prpt->ags;

  /* No. 13 - ISO 진행율 (1 byte total) */
  buf[len++] = prpt->iso;

  /* No. 14 - RU Install (1 byte total) */
  buf[len++] = prpt->ru_install;

  /* No. 15 - PVT_OnOff (1 byte total) */
  buf[len++] = prpt->pvt_onoff;

  /* No. 16 - Serial Number(S/N) (20 bytes total) */
  for (i = 0; i < 20; i++) {
    buf[len++] = prpt->serial_number_sn[i];
  }

  /* 17. Firmware version, 2byte */
//  swap16 = swap2(prpt->firmware_version);
  memcpy((void *)&buf[len], (void *)prpt->firmware_version, 2);
  len += 2;

  /* 18. FPGA version, 2byte */
  //swap16 = swap2(prpt->fpga_version);
  memcpy((void *)&buf[len], (void *)prpt->fpga_version, 2);
  len += 2;

  /* 21. mno_insert */
  for (i = 0; i < MAX_MNO; i++) {
    buf[len++] = prpt->mno_insert[i];
  }

  /* 22. mno_type */
  for (i = 0; i < MAX_MNO; i++) {
    buf[len++] = prpt->mno_type[i];
  }

  /* 23. mno_en */
  for (i = 0; i < MAX_MNO; i++) {
    buf[len++] = prpt->mno_en[i];
  }

  //////////////////////////////////////////////////////
  //// 700M Band
  //////////////////////////////////////////////////////

  /* 24. 700M type */
  for (i = 0; i < MAX_SB; i++) {
    buf[len++] = prpt->type_mno[BAND_700M][i];
  }

  /* 25. 700M bw */
  for (i = 0; i < MAX_SB; i++) {
    buf[len++] = prpt->bw[BAND_700M][i];
  }

  /* 26. dl_input_power */
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->dl_input_power[BAND_700M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 27. dl_input_power */
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->dl_output_power[BAND_700M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 28 dl_gain*/
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->dl_gain[BAND_700M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 29. dl_att1*/
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->dl_att1[BAND_700M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 30. dl_att2*/
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->dl_att2[BAND_700M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 31. dl_alc_level */
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->dl_alc_level[BAND_700M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 32. dl_alc_offset */
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->dl_alc_offset[BAND_700M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 33. dl_alc_on_off */
  buf[len++] = prpt->dl_alc_on_off[BAND_700M];

  /* 34. dl_path_on_off */
  for (i = 0; i < MAX_SB; i++) {
    buf[len++] = prpt->dl_path_on_off[BAND_700M][i];
  }

  /* 35. dl_amp_on_off*/
  for (i = 0; i < MAX_SB; i++) {
    buf[len++] = prpt->dl_amp_on_off[BAND_700M][i];
  }

  /* 36. dl_isolation*/
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->dl_isolation[BAND_700M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 37. ul_agc_on_off */
  for (i = 0; i < MAX_SB; i++) {
    buf[len++] = prpt->ul_agc_on_off[BAND_700M][i];
  }

  /* 38. ul_agc_offset*/
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->ul_agc_offset[BAND_700M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 39. ul_input_power */
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->ul_input_power[BAND_700M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 40. ul_output_power */
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->ul_output_power[BAND_700M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 41. ul_gain */
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->ul_gain[BAND_700M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 42. ul_att*/
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->ul_att[BAND_700M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 43. ul_alc_level*/
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->ul_alc_level[BAND_700M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 44. ul_alc_offset*/
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->ul_alc_offset[BAND_700M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 45. ul_alc_on_off*/
  buf[len++] = prpt->ul_alc_on_off[BAND_700M];

  /* 46. ul_pam_on_off*/
  for (i = 0; i < MAX_SB; i++) {
    buf[len++] = prpt->ul_pam_on_off[BAND_700M][i];
  }

  /* 47. ul_amp_on_off*/
  for (i = 0; i < MAX_SB; i++) {
    buf[len++] = prpt->ul_amp_on_off[BAND_700M][i];
  }

  /* 48. ul_sleep_level.*/
  swap16 = swap2(prpt->ul_sleep_level[BAND_700M]);
  memcpy((void *)&buf[len], (void *)&swap16, 2);
  len += 2;

  /* 49. ul_sleep_onoff*/
  buf[len++] = prpt->ul_sleep_onoff[BAND_700M];

  /* 50. sleep_mode_status*/
  buf[len++] = prpt->sleep_mode_status[BAND_700M];

  /* 51. sleep_mode_status*/
  buf[len++] = prpt->shutdown_on_off[BAND_700M];

  //////////////////////////////////////////////////////
  //// 800M Band
  //////////////////////////////////////////////////////

  /* 24. 800M type */
  for (i = 0; i < MAX_SB; i++) {
    buf[len++] = prpt->type_mno[BAND_800M][i];
  }

  /* 25. 800M bw */
  for (i = 0; i < MAX_SB; i++) {
    buf[len++] = prpt->bw[BAND_800M][i];
  }

  /* 26. dl_input_power */
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->dl_input_power[BAND_800M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 27. dl_output_power */
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->dl_output_power[BAND_800M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 28 dl_gain*/
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->dl_gain[BAND_800M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 29. dl_att1*/
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->dl_att1[BAND_800M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 30. dl_att2*/
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->dl_att2[BAND_800M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 31. dl_alc_level */
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->dl_alc_level[BAND_800M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 32. dl_alc_offset */
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->dl_alc_offset[BAND_800M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 33. dl_alc_on_off */
  buf[len++] = prpt->dl_alc_on_off[BAND_800M];

  /* 34. dl_path_on_off */
  for (i = 0; i < MAX_SB; i++) {
    buf[len++] = prpt->dl_path_on_off[BAND_800M][i];
  }

  /* 35. dl_amp_on_off*/
  for (i = 0; i < MAX_SB; i++) {
    buf[len++] = prpt->dl_amp_on_off[BAND_800M][i];
  }

  /* 36. dl_isolation*/
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->dl_isolation[BAND_800M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 37. ul_agc_on_off */
  for (i = 0; i < MAX_SB; i++) {
    buf[len++] = prpt->ul_agc_on_off[BAND_800M][i];
  }

  /* 38. ul_agc_offset*/
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->ul_agc_offset[BAND_800M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 39. ul_input_power */
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->ul_input_power[BAND_800M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 40. ul_output_power */
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->ul_output_power[BAND_800M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 41. ul_gain */
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->ul_gain[BAND_800M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 42. ul_att*/
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->ul_att[BAND_800M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 43. ul_alc_level*/
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->ul_alc_level[BAND_800M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 44. ul_alc_offset*/
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->ul_alc_offset[BAND_800M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 45. ul_alc_on_off*/
  buf[len++] = prpt->ul_alc_on_off[BAND_800M];

  /* 46. ul_pam_on_off*/
  for (i = 0; i < MAX_SB; i++) {
    buf[len++] = prpt->ul_pam_on_off[BAND_800M][i];
  }

  /* 47. ul_amp_on_off*/
  for (i = 0; i < MAX_SB; i++) {
    buf[len++] = prpt->ul_amp_on_off[BAND_800M][i];
  }

  /* 48. ul_sleep_level.*/
  swap16 = swap2(prpt->ul_sleep_level[BAND_800M]);
  memcpy((void *)&buf[len], (void *)&swap16, 2);
  len += 2;

  /* 49. ul_sleep_onoff*/
  buf[len++] = prpt->ul_sleep_onoff[BAND_800M];

  /* 50. sleep_mode_status*/
  buf[len++] = prpt->sleep_mode_status[BAND_800M];

  /* 51. sleep_mode_status*/
  buf[len++] = prpt->shutdown_on_off[BAND_800M];

  //////////////////////////////////////////////////////
  //// 1900M Band
  //////////////////////////////////////////////////////

  /* 24. 1900M type */
  for (i = 0; i < MAX_SB; i++) {
    buf[len++] = prpt->type_mno[BAND_1900M][i];
  }

  /* 25. 1900M bw */
  for (i = 0; i < MAX_SB; i++) {
    buf[len++] = prpt->bw[BAND_1900M][i];
  }

  /* 26. dl_input_power */
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->dl_input_power[BAND_1900M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 27. dl_output_power */
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->dl_output_power[BAND_1900M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 28 dl_gain*/
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->dl_gain[BAND_1900M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 29. dl_att1*/
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->dl_att1[BAND_1900M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 30. dl_att2*/
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->dl_att2[BAND_1900M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 31. dl_alc_level */
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->dl_alc_level[BAND_1900M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 32. dl_alc_offset */
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->dl_alc_offset[BAND_1900M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 33. dl_alc_on_off */
  buf[len++] = prpt->dl_alc_on_off[BAND_1900M];

  /* 34. dl_path_on_off */
  for (i = 0; i < MAX_SB; i++) {
    buf[len++] = prpt->dl_path_on_off[BAND_1900M][i];
  }

  /* 35. dl_amp_on_off*/
  for (i = 0; i < MAX_SB; i++) {
    buf[len++] = prpt->dl_amp_on_off[BAND_1900M][i];
  }

  /* 36. dl_isolation*/
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->dl_isolation[BAND_1900M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 37. ul_agc_on_off */
  for (i = 0; i < MAX_SB; i++) {
    buf[len++] = prpt->ul_agc_on_off[BAND_1900M][i];
  }

  /* 38. ul_agc_offset*/
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->ul_agc_offset[BAND_1900M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 39. ul_input_power */
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->ul_input_power[BAND_1900M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 40. ul_output_power */
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->ul_output_power[BAND_1900M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 41. ul_gain */
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->ul_gain[BAND_1900M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 42. ul_att*/
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->ul_att[BAND_1900M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 43. ul_alc_level*/
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->ul_alc_level[BAND_1900M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 44. ul_alc_offset*/
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->ul_alc_offset[BAND_1900M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 45. ul_alc_on_off*/
  buf[len++] = prpt->ul_alc_on_off[BAND_1900M];

  /* 46. ul_pam_on_off*/
  for (i = 0; i < MAX_SB; i++) {
    buf[len++] = prpt->ul_pam_on_off[BAND_1900M][i];
  }

  /* 47. ul_amp_on_off*/
  for (i = 0; i < MAX_SB; i++) {
    buf[len++] = prpt->ul_amp_on_off[BAND_1900M][i];
  }

  /* 48. ul_sleep_level.*/
  swap16 = swap2(prpt->ul_sleep_level[BAND_1900M]);
  memcpy((void *)&buf[len], (void *)&swap16, 2);
  len += 2;

  /* 49. ul_sleep_onoff*/
  buf[len++] = prpt->ul_sleep_onoff[BAND_1900M];

  /* 50. sleep_mode_status*/
  buf[len++] = prpt->sleep_mode_status[BAND_1900M];

  /* 51. sleep_mode_status*/
  buf[len++] = prpt->shutdown_on_off[BAND_1900M];

  //////////////////////////////////////////////////////
  //// 2100M Band
  //////////////////////////////////////////////////////

  /* 24. 2100M type */
  for (i = 0; i < MAX_SB; i++) {
    buf[len++] = prpt->type_mno[BAND_2100M][i];
  }

  /* 25. 2100M bw */
  for (i = 0; i < MAX_SB; i++) {
    buf[len++] = prpt->bw[BAND_2100M][i];
  }

  /* 26. dl_input_power */
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->dl_input_power[BAND_2100M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 27. dl_output_power */
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->dl_output_power[BAND_2100M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 28 dl_gain*/
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->dl_gain[BAND_2100M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 29. dl_att1*/
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->dl_att1[BAND_2100M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 30. dl_att2*/
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->dl_att2[BAND_2100M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 31. dl_alc_level */
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->dl_alc_level[BAND_2100M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 32. dl_alc_offset */
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->dl_alc_offset[BAND_2100M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 33. dl_alc_on_off */
  buf[len++] = prpt->dl_alc_on_off[BAND_2100M];

  /* 34. dl_path_on_off */
  for (i = 0; i < MAX_SB; i++) {
    buf[len++] = prpt->dl_path_on_off[BAND_2100M][i];
  }

  /* 35. dl_amp_on_off*/
  for (i = 0; i < MAX_SB; i++) {
    buf[len++] = prpt->dl_amp_on_off[BAND_2100M][i];
  }

  /* 36. dl_isolation*/
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->dl_isolation[BAND_2100M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 37. ul_agc_on_off */
  for (i = 0; i < MAX_SB; i++) {
    buf[len++] = prpt->ul_agc_on_off[BAND_2100M][i];
  }

  /* 38. ul_agc_offset*/
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->ul_agc_offset[BAND_2100M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 39. ul_input_power */
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->ul_input_power[BAND_2100M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 40. ul_output_power */
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->ul_output_power[BAND_2100M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 41. ul_gain */
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->ul_gain[BAND_2100M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 42. ul_att*/
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->ul_att[BAND_2100M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 43. ul_alc_level*/
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->ul_alc_level[BAND_2100M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 44. ul_alc_offset*/
  for (i = 0; i < MAX_SB; i++) {
    swap16 = swap2(prpt->ul_alc_offset[BAND_2100M][i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 45. ul_alc_on_off*/
  buf[len++] = prpt->ul_alc_on_off[BAND_2100M];

  /* 46. ul_pam_on_off*/
  for (i = 0; i < MAX_SB; i++) {
    buf[len++] = prpt->ul_pam_on_off[BAND_2100M][i];
  }

  /* 47. ul_amp_on_off*/
  for (i = 0; i < MAX_SB; i++) {
    buf[len++] = prpt->ul_amp_on_off[BAND_2100M][i];
  }

  /* 48. ul_sleep_level.*/
  swap16 = swap2(prpt->ul_sleep_level[BAND_2100M]);
  memcpy((void *)&buf[len], (void *)&swap16, 2);
  len += 2;

  /* 49. ul_sleep_onoff*/
  buf[len++] = prpt->ul_sleep_onoff[BAND_2100M];

  /* 50. sleep_mode_status*/
  buf[len++] = prpt->sleep_mode_status[BAND_2100M];

  /* 51. sleep_mode_status*/
  buf[len++] = prpt->shutdown_on_off[BAND_2100M];

  /* 136. band_scan_on_off */
  buf[len++] = prpt->band_scan_on_off;

  /* 137. cw_onoff */
  buf[len++] = prpt->cw_onoff;

  /* 138. temp_high.*/
  swap16 = swap2(prpt->temp_high);
  memcpy((void *)&buf[len], (void *)&swap16, 2);
  len += 2;

  /* 139. dl_input_low_level*/
  for (i = 0; i < MAX_BAND; i++) {
    swap16 = swap2(prpt->dl_input_low_level[i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 140. dl_input_over_level*/
  for (i = 0; i < MAX_BAND; i++) {
    swap16 = swap2(prpt->dl_input_over_level[i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 141. dl_output_over_sd */
  for (i = 0; i < MAX_BAND; i++) {
    swap16 = swap2(prpt->dl_output_over_sd[i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 142. low_isolation_level*/
  for (i = 0; i < MAX_BAND; i++) {
    swap16 = swap2(prpt->low_isolation_level[i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 143. isolation_sd_level */
  for (i = 0; i < MAX_BAND; i++) {
    swap16 = swap2(prpt->isolation_sd_level[i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 144. ul_input_over_level */
  for (i = 0; i < MAX_BAND; i++) {
    swap16 = swap2(prpt->ul_input_over_level[i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 145. ul_output_over_sd_level */
  for (i = 0; i < MAX_BAND; i++) {
    swap16 = swap2(prpt->ul_output_over_sd_level[i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 146. ru_isolation_value */
  for (i = 0; i < MAX_RU_PER_MU; i++) {
    swap16 = swap2(prpt->ru_isolation_value[i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 147. sfp_insert */
  for (i = 0; i < MAX_SFP; i++) {
    buf[len++] = prpt->ru_isolation_value[i];
  }

  /* 148. pd_power*/
  for (i = 0; i < MAX_SFP; i++) {
    swap16 = swap2(prpt->pd_power[i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 149. ld_power */
  for (i = 0; i < MAX_SFP; i++) {
    swap16 = swap2(prpt->ld_power[i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }

  /* 150. Total alarm */
  buf[len++] = prpt->total_alarm;

  /* 151 - 154. band_use*/
  for (i = 0; i < MAX_BAND; i++) {
    buf[len++] = prpt->band_use[i];
  }

  /* 155. external_1_alarm_type */
  buf[len++] = prpt->external_1_alarm_type;

  /* 156. external_2_alarm_type */
  buf[len++] = prpt->external_2_alarm_type;

  /* 157. external_3_alarm_type */
  buf[len++] = prpt->external_3_alarm_type;

  /* 158. external_4_alarm_type */
  buf[len++] = prpt->external_4_alarm_type;

  /* 159. external_5_alarm_type */
  buf[len++] = prpt->external_5_alarm_type;

  /* 160. site name */
  for (i = 0; i < 30; i++) {
    buf[len++] = prpt->site_name[i];
  }

  /* 161. address */
  for (i = 0; i < 30; i++) {
    buf[len++] = prpt->address[i];
  }

  /* 162. latitude */
  for (i = 0; i < 30; i++) {
    buf[len++] = prpt->latitude[i];
  }

  /* 163. longitude */
  for (i = 0; i < 30; i++) {
    buf[len++] = prpt->longitude[i];
  }

  /* 164. install_company */
  for (i = 0; i < 30; i++) {
    buf[len++] = prpt->install_company[i];
  }

  /* 165. installer_name */
  for (i = 0; i < 30; i++) {
    buf[len++] = prpt->installer_name[i];
  }

  /* 166. phone */
  for (i = 0; i < 30; i++) {
    buf[len++] = prpt->phone[i];
  }

  /* 167. email */
  for (i = 0; i < 30; i++) {
    buf[len++] = prpt->email[i];
  }

  /* 168. reserved */
  for (i = 0; i < 10; i++) {
    // buf[len++] = prpt->reserved[i];
    buf[len++] = 0;
  }

  /* 169. alarm_duration*/
  swap16 = swap2(prpt->alarm_duration);
  memcpy((void *)&buf[len], (void *)&swap16, 2);
  len += 2;

  /* 170. temp_offset*/
  swap16 = swap2(prpt->temp_offset);
  memcpy((void *)&buf[len], (void *)&swap16, 2);
  len += 2;

  /* 171. vc_pwm */
  swap16 = swap2(prpt->vc_pwm);
  memcpy((void *)&buf[len], (void *)&swap16, 2);
  len += 2;

  /* 172. mno0_pwm */
  swap16 = swap2(prpt->mno0_pwm);
  memcpy((void *)&buf[len], (void *)&swap16, 2);
  len += 2;

  /* 173. mno0_sel */
  buf[len++] = prpt->mno0_sel;

  /* 174. mno1_pwm */
  swap16 = swap2(prpt->mno1_pwm);
  memcpy((void *)&buf[len], (void *)&swap16, 2);
  len += 2;

  /* 175. mno1_sel */
  buf[len++] = prpt->mno1_sel;

  /* 176. mno2_pwm */
  swap16 = swap2(prpt->mno2_pwm);
  memcpy((void *)&buf[len], (void *)&swap16, 2);
  len += 2;

  /* 177. mno2_sel */
  buf[len++] = prpt->mno2_sel;

  /* 178. ir_pwm */
  swap16 = swap2(prpt->ir_pwm);
  memcpy((void *)&buf[len], (void *)&swap16, 2);
  len += 2;

  /* 179. ir_sel */
  buf[len++] = prpt->ir_sel;

  /* 180. led_status */
  for (i = 0; i < 8; i++) {
    buf[len++] = prpt->led_status[i];
  }

  /* 181. led_test */
  buf[len++] = prpt->led_test;

  /* 182. cable_lost_alarm */
  for (i = 0; i < 4; i++) {
    buf[len++] = prpt->cable_lost_alarm[i];
  }

  /* 183. ask_fail */
  for (i = 0; i < 4; i++) {
    buf[len++] = prpt->ask_fail[i];
  }

  /* 184. rf_low_input */
  for (i = 0; i < 4; i++) {
    buf[len++] = prpt->rf_low_input[i];
  }

  /* 185. dc_low */
  buf[len++] = prpt->dc_low;

  /* 186. sfp_sts */
  for (i = 0; i < 4; i++) {
    buf[len++] = prpt->sfp_sts[i];
  }

  /* 187. wan_sts */
  buf[len++] = prpt->wan_sts;

  /* 188. lan_sts */
  buf[len++] = prpt->lan_sts;

  /* 189. reserved */
  for (i = 0; i < 3; i++) {
    buf[len++] = 0;
  }

  /* length calculation */
  dlen = len - 15;
  dlen = swap2(dlen);
  memcpy((void *)&buf[13], (void *)&dlen, 2);

  crc = Generate_CRC((char *)&buf[4], len - 4);
  crc = swap2(crc);
  memcpy((void *)&buf[len], (void *)&crc, 2);
  len += 2; // CRC

  //	unlock_repeater();
  return len;
}

/* MainCtrlReq()
 */
void MainCtrlReq(char *buf) {
  int i;
  unsigned int len = 0;
  unsigned char mask[20];
  unsigned short swap16;
  sau_status_control_t *prpt;


  //	lock_repeater();
  prpt = getSauDev();

  /*Source id + Dest id*/
  len+=8;

  /*cmd */
  len +=1;

  /*length*/
  len+=2;

 
  /* Mask 1-20 : 20byte */
  for (i = 0; i < 20; i++) {
    mask[i] = buf[len++];
  }

  /* 21. Reserved 5 bytes*/
  len += 5;

  /* 22. boot_initialization*/
  if (mask[0] & 0x80) {
    prpt->boot_initialization = buf[len];
  }
  len += 1;

  /* 23. topology_set */
  if (mask[0] & 0x40) {
    prpt->topology_set = buf[len];
  }
  len += 1;

  /* 24. ags_onoff */
  if (mask[0] & 0x20) {
    prpt->ags_onoff = buf[len];
  }
  len += 1;

  /* 25. iso_onoff */
  if (mask[0] & 0x10) {
    prpt->iso_onoff = buf[len];
  }
  len += 1;

  /* 26. ru_install */
  if (mask[0] & 0x08) {
    prpt->ru_install = buf[len];
  }
  len += 1;

  /* 27. pvt_onoff */
  if (mask[0] & 0x04) {
    prpt->pvt_onoff = buf[len];
  }
  len += 1;

  /* 28. serial_number_sn */
  if (mask[0] & 0x02) {
    memcpy((void *)&prpt->serial_number_sn, (void *)&buf[len], 20);
  }
  len += 20;

  /* 29. mno_insert */
  if (mask[1] & 0x80) {
    for (i = 0; i < MAX_MNO; i++) {
      prpt->mno_insert[i] = buf[len++];
    }
  } else {
    len += 4;
  }

  /* 30. mno_type */
  if (mask[1] & 0x40) {
    for (i = 0; i < MAX_MNO; i++) {
      prpt->mno_type[i] = buf[len++];
    }
  } else {
    len += 4;
  }

  /* 31. mno_en */
  if (mask[1] & 0x20) {
    for (i = 0; i < MAX_MNO; i++) {
      prpt->mno_en[i] = buf[len++];
    }
  } else {
    len += 4;
  }

  ///////////////////////////////////////////////
  // 700M Band
  ///////////////////////////////////////////////

  /* 32. 700M type_mno*/
  if (mask[2] & 0x80) {
    for (i = 0; i < MAX_SB; i++) {
      prpt->type_mno[BAND_700M][i] = buf[len++];
    }
  } else {
    len += 6;
  }

  /* 33. 700M bw */
  if (mask[2] & 0x40) {
    for (i = 0; i < MAX_SB; i++) {
      prpt->bw[BAND_700M][i] = buf[len++];
    }
  } else {
    len += 6;
  }

  /* 34. 700M dl_att1 */
  if (mask[2] & 0x20) {
    for (i = 0; i < MAX_SB; i++) {
      memcpy((void *)&swap16, (void *)&buf[len], 2);
      prpt->dl_att1[BAND_700M][i] = (s16)swap2(swap16);
      len += 2;
    }
  } else {
    len += 12;
  }

  /* 35. 700M dl_att2 */
  if (mask[2] & 0x10) {
    for (i = 0; i < MAX_SB; i++) {
      memcpy((void *)&swap16, (void *)&buf[len], 2);
      prpt->dl_att2[BAND_700M][i] = (s16)swap2(swap16);
      len += 2;
    }
  } else {
    len += 12;
  }

  /* 36. 700M dl_alc_level */
  if (mask[2] & 0x08) {
    for (i = 0; i < MAX_SB; i++) {
      memcpy((void *)&swap16, (void *)&buf[len], 2);
      prpt->dl_alc_level[BAND_700M][i] = (s16)swap2(swap16);
      len += 2;
    }
  } else {
    len += 12;
  }

  /* 37. 700M dl_alc_offset */
  if (mask[2] & 0x04) {
    for (i = 0; i < MAX_SB; i++) {
      memcpy((void *)&swap16, (void *)&buf[len], 2);
      prpt->dl_alc_offset[BAND_700M][i] = (s16)swap2(swap16);
      len += 2;
    }
  } else {
    len += 12;
  }

  /* 38. 700M dl_alc_on_off */
  if (mask[2] & 0x02) {
    prpt->dl_alc_on_off[BAND_700M] = buf[len];
  }
  len += 1;

  /* 39. 700M dl_path_on_off */
  if (mask[2] & 0x01) {
    for (i = 0; i < MAX_SB; i++) {
      prpt->dl_path_on_off[BAND_700M][i] = buf[len++];
    }
  } else {
    len += 6;
  }

  /* 40. 700M dl_amp_on_off */
  if (mask[3] & 0x80) {
    for (i = 0; i < MAX_SB; i++) {
      prpt->dl_amp_on_off[BAND_700M][i] = buf[len++];
    }
  } else {
    len += 6;
  }

  /* 41. 700M ul_agc_on_off */
  if (mask[3] & 0x40) {
    for (i = 0; i < MAX_SB; i++) {
      prpt->ul_agc_on_off[BAND_700M][i] = buf[len++];
    }
  } else {
    len += 6;
  }

  /* 42. 700M ul_agc_offset */
  if (mask[3] & 0x20) {
    for (i = 0; i < MAX_SB; i++) {
      memcpy((void *)&swap16, (void *)&buf[len], 2);
      prpt->ul_agc_offset[BAND_700M][i] = (s16)swap2(swap16);
      len += 2;
    }
  } else {
    len += 12;
  }

  /* 43. 700M ul_att */
  if (mask[3] & 0x10) {
    for (i = 0; i < MAX_SB; i++) {
      memcpy((void *)&swap16, (void *)&buf[len], 2);
      prpt->ul_att[BAND_700M][i] = (s16)swap2(swap16);
      len += 2;
    }
  } else {
    len += 12;
  }

  /* 44. 700M ul_alc_level */
  if (mask[3] & 0x08) {
    for (i = 0; i < MAX_SB; i++) {
      memcpy((void *)&swap16, (void *)&buf[len], 2);
      prpt->ul_alc_level[BAND_700M][i] = (s16)swap2(swap16);
      len += 2;
    }
  } else {
    len += 12;
  }

  /* 45. 700M ul_alc_offset*/
  if (mask[3] & 0x04) {
    for (i = 0; i < MAX_SB; i++) {
      memcpy((void *)&swap16, (void *)&buf[len], 2);
      prpt->ul_alc_offset[BAND_700M][i] = (s16)swap2(swap16);
      len += 2;
    }
  } else {
    len += 12;
  }

  /* 46. ul_alc_on_off */
  if (mask[3] & 0x02) {
    prpt->ul_alc_on_off[BAND_700M] = buf[len];
  }
  len += 1;

  /* 47. 700M ul_pam_on_off */
  if (mask[3] & 0x01) {
    for (i = 0; i < MAX_SB; i++) {
      prpt->ul_pam_on_off[BAND_700M][i] = buf[len++];
    }
  } else {
    len += 6;
  }

  /* 48. 700M ul_amp_on_off */
  if (mask[4] & 0x80) {
    for (i = 0; i < MAX_SB; i++) {
      prpt->ul_amp_on_off[BAND_700M][i] = buf[len++];
    }
  } else {
    len += 6;
  }

  /* 49. 700M ul_sleep_level */
  if (mask[4] & 0x40) {
    memcpy((void *)&swap16, (void *)&buf[len], 2);
    prpt->ul_sleep_level[BAND_700M] = (s16)swap2(swap16);
  }
  len += 2;

  /* 50. 700M ul_sleep_onoff */
  if (mask[4] & 0x20) {
    prpt->ul_sleep_onoff[BAND_700M] = buf[len];
  }
  len += 1;

  /* 51. 700M shutdown_on_off */
  if (mask[4] & 0x10) {
    prpt->shutdown_on_off[BAND_700M] = buf[len];
  }
  len += 1;

  /////////////////////////////////////////////////////
  // 800M Band
  /////////////////////////////////////////////////////

  /* 52. 800M type_mno*/
  if (mask[5] & 0x80) {
    for (i = 0; i < MAX_SB; i++) {
      prpt->type_mno[BAND_800M][i] = buf[len++];
    }
  } else {
    len += 6;
  }

  /* 53. 800M bw */
  if (mask[5] & 0x40) {
    for (i = 0; i < MAX_SB; i++) {
      prpt->bw[BAND_800M][i] = buf[len++];
    }
  } else {
    len += 6;
  }

  /* 54. 800M dl_att1 */
  if (mask[5] & 0x20) {
    for (i = 0; i < MAX_SB; i++) {
      memcpy((void *)&swap16, (void *)&buf[len], 2);
      prpt->dl_att1[BAND_800M][i] = (s16)swap2(swap16);
      len += 2;
    }
  } else {
    len += 12;
  }

  /* 55. 800M dl_att2 */
  if (mask[5] & 0x10) {
    for (i = 0; i < MAX_SB; i++) {
      memcpy((void *)&swap16, (void *)&buf[len], 2);
      prpt->dl_att2[BAND_800M][i] = (s16)swap2(swap16);
      len += 2;
    }
  } else {
    len += 12;
  }

  /* 56. 800M dl_alc_level */
  if (mask[5] & 0x08) {
    for (i = 0; i < MAX_SB; i++) {
      memcpy((void *)&swap16, (void *)&buf[len], 2);
      prpt->dl_alc_level[BAND_800M][i] = (s16)swap2(swap16);
      len += 2;
    }
  } else {
    len += 12;
  }

  /* 57. 800M dl_alc_offset */
  if (mask[5] & 0x04) {
    for (i = 0; i < MAX_SB; i++) {
      memcpy((void *)&swap16, (void *)&buf[len], 2);
      prpt->dl_alc_offset[BAND_800M][i] = (s16)swap2(swap16);
      len += 2;
    }
  } else {
    len += 12;
  }

  /* 58. 800M dl_alc_on_off */
  if (mask[5] & 0x02) {
    prpt->dl_alc_on_off[BAND_800M] = buf[len];
  }
  len += 1;

  /* 59. 800M dl_path_on_off */
  if (mask[5] & 0x01) {
    for (i = 0; i < MAX_SB; i++) {
      prpt->dl_path_on_off[BAND_800M][i] = buf[len++];
    }
  } else {
    len += 6;
  }

  /* 60. 800M dl_amp_on_off */
  if (mask[6] & 0x80) {
    for (i = 0; i < MAX_SB; i++) {
      prpt->dl_amp_on_off[BAND_800M][i] = buf[len++];
    }
  } else {
    len += 6;
  }

  /* 61. 800M ul_agc_on_off */
  if (mask[6] & 0x40) {
    for (i = 0; i < MAX_SB; i++) {
      prpt->ul_agc_on_off[BAND_800M][i] = buf[len++];
    }
  } else {
    len += 6;
  }

  /* 62. 800M ul_agc_offset */
  if (mask[6] & 0x20) {
    for (i = 0; i < MAX_SB; i++) {
      memcpy((void *)&swap16, (void *)&buf[len], 2);
      prpt->ul_agc_offset[BAND_800M][i] = (s16)swap2(swap16);
      len += 2;
    }
  } else {
    len += 12;
  }

  /* 63. 800M ul_att */
  if (mask[6] & 0x10) {
    for (i = 0; i < MAX_SB; i++) {
      memcpy((void *)&swap16, (void *)&buf[len], 2);
      prpt->ul_att[BAND_800M][i] = (s16)swap2(swap16);
      len += 2;
    }
  } else {
    len += 12;
  }

  /* 64. 800M ul_alc_level */
  if (mask[6] & 0x08) {
    for (i = 0; i < MAX_SB; i++) {
      memcpy((void *)&swap16, (void *)&buf[len], 2);
      prpt->ul_alc_level[BAND_800M][i] = (s16)swap2(swap16);
      len += 2;
    }
  } else {
    len += 12;
  }

  /* 65. 800M ul_alc_offset*/
  if (mask[6] & 0x04) {
    for (i = 0; i < MAX_SB; i++) {
      memcpy((void *)&swap16, (void *)&buf[len], 2);
      prpt->ul_alc_offset[BAND_800M][i] = (s16)swap2(swap16);
      len += 2;
    }
  } else {
    len += 12;
  }

  /* 66. 800M ul_alc_on_off */
  if (mask[6] & 0x02) {
    prpt->ul_alc_on_off[BAND_800M] = buf[len];
  }
  len += 1;

  /* 67. 800M ul_pam_on_off */
  if (mask[6] & 0x01) {
    for (i = 0; i < MAX_SB; i++) {
      prpt->ul_pam_on_off[BAND_800M][i] = buf[len++];
    }
  } else {
    len += 6;
  }

  /* 68. 800M ul_amp_on_off */
  if (mask[7] & 0x80) {
    for (i = 0; i < MAX_SB; i++) {
      prpt->ul_amp_on_off[BAND_800M][i] = buf[len++];
    }
  } else {
    len += 6;
  }

  /* 69. 800M ul_sleep_level */
  if (mask[7] & 0x40) {
    memcpy((void *)&swap16, (void *)&buf[len], 2);
    prpt->ul_sleep_level[BAND_800M] = (s16)swap2(swap16);
  }
  len += 2;

  /* 70. 800M ul_sleep_onoff */
  if (mask[7] & 0x20) {
    prpt->ul_sleep_onoff[BAND_800M] = buf[len];
  }
  len += 1;

  /* 71. 800M shutdown_on_off */
  if (mask[7] & 0x10) {
    prpt->shutdown_on_off[BAND_800M] = buf[len];
  }
  len += 1;

  //////////////////////////////////////////////////////////////////
  // 1900M Band
  //////////////////////////////////////////////////////////////////

  /* 72. 1900M type_mno*/
  if (mask[8] & 0x80) {
    for (i = 0; i < MAX_SB; i++) {
      prpt->type_mno[BAND_1900M][i] = buf[len++];
    }
  } else {
    len += 6;
  }

  /* 73. 1900M bw */
  if (mask[8] & 0x40) {
    for (i = 0; i < MAX_SB; i++) {
      prpt->bw[BAND_1900M][i] = buf[len++];
    }
  } else {
    len += 6;
  }

  /* 74. 1900M dl_att1 */
  if (mask[8] & 0x20) {
    for (i = 0; i < MAX_SB; i++) {
      memcpy((void *)&swap16, (void *)&buf[len], 2);
      prpt->dl_att1[BAND_1900M][i] = (s16)swap2(swap16);
      len += 2;
    }
  } else {
    len += 12;
  }

  /* 75. 1900M dl_att2 */
  if (mask[8] & 0x10) {
    for (i = 0; i < MAX_SB; i++) {
      memcpy((void *)&swap16, (void *)&buf[len], 2);
      prpt->dl_att2[BAND_1900M][i] = (s16)swap2(swap16);
      len += 2;
    }
  } else {
    len += 12;
  }

  /* 76. 1900M dl_alc_level */
  if (mask[8] & 0x08) {
    for (i = 0; i < MAX_SB; i++) {
      memcpy((void *)&swap16, (void *)&buf[len], 2);
      prpt->dl_alc_level[BAND_1900M][i] = (s16)swap2(swap16);
      len += 2;
    }
  } else {
    len += 12;
  }

  /* 77. 1900M dl_alc_offset */
  if (mask[8] & 0x04) {
    for (i = 0; i < MAX_SB; i++) {
      memcpy((void *)&swap16, (void *)&buf[len], 2);
      prpt->dl_alc_offset[BAND_1900M][i] = (s16)swap2(swap16);
      len += 2;
    }
  } else {
    len += 12;
  }

  /* 78. 1900M dl_alc_on_off */
  if (mask[8] & 0x02) {
    prpt->dl_alc_on_off[BAND_1900M] = buf[len];
  }
  len += 1;

  /* 79. 1900M dl_path_on_off */
  if (mask[8] & 0x01) {
    for (i = 0; i < MAX_SB; i++) {
      prpt->dl_path_on_off[BAND_1900M][i] = buf[len++];
    }
  } else {
    len += 6;
  }

  /* 80. 1900M dl_amp_on_off */
  if (mask[9] & 0x80) {
    for (i = 0; i < MAX_SB; i++) {
      prpt->dl_amp_on_off[BAND_1900M][i] = buf[len++];
    }
  } else {
    len += 6;
  }

  /* 81. 1900M ul_agc_on_off */
  if (mask[9] & 0x40) {
    for (i = 0; i < MAX_SB; i++) {
      prpt->ul_agc_on_off[BAND_1900M][i] = buf[len++];
    }
  } else {
    len += 6;
  }

  /* 82. 1900M ul_agc_offset */
  if (mask[9] & 0x20) {
    for (i = 0; i < MAX_SB; i++) {
      memcpy((void *)&swap16, (void *)&buf[len], 2);
      prpt->ul_agc_offset[BAND_1900M][i] = (s16)swap2(swap16);
      len += 2;
    }
  } else {
    len += 12;
  }

  /* 83. 1900M ul_att */
  if (mask[9] & 0x10) {
    for (i = 0; i < MAX_SB; i++) {
      memcpy((void *)&swap16, (void *)&buf[len], 2);
      prpt->ul_att[BAND_1900M][i] = (s16)swap2(swap16);
      len += 2;
    }
  } else {
    len += 12;
  }

  /* 84. 1900M ul_alc_level */
  if (mask[9] & 0x08) {
    for (i = 0; i < MAX_SB; i++) {
      memcpy((void *)&swap16, (void *)&buf[len], 2);
      prpt->ul_alc_level[BAND_1900M][i] = (s16)swap2(swap16);
      len += 2;
    }
  } else {
    len += 12;
  }

  /* 85. 1900M ul_alc_offset*/
  if (mask[9] & 0x04) {
    for (i = 0; i < MAX_SB; i++) {
      memcpy((void *)&swap16, (void *)&buf[len], 2);
      prpt->ul_alc_offset[BAND_1900M][i] = (s16)swap2(swap16);
      len += 2;
    }
  } else {
    len += 12;
  }

  /* 86. 1900M ul_alc_on_off */
  if (mask[9] & 0x02) {
    prpt->ul_alc_on_off[BAND_1900M] = buf[len];
  }
  len += 1;

  /* 87. 1900M ul_pam_on_off */
  if (mask[9] & 0x01) {
    for (i = 0; i < MAX_SB; i++) {
      prpt->ul_pam_on_off[BAND_1900M][i] = buf[len++];
    }
  } else {
    len += 6;
  }

  /* 88. 1900M ul_amp_on_off */
  if (mask[10] & 0x80) {
    for (i = 0; i < MAX_SB; i++) {
      prpt->ul_amp_on_off[BAND_1900M][i] = buf[len++];
    }
  } else {
    len += 6;
  }

  /* 89. 1900M ul_sleep_level */
  if (mask[10] & 0x40) {
    memcpy((void *)&swap16, (void *)&buf[len], 2);
    prpt->ul_sleep_level[BAND_1900M] = (s16)swap2(swap16);
  }
  len += 2;

  /* 90. 1900M ul_sleep_onoff */
  if (mask[10] & 0x20) {
    prpt->ul_sleep_onoff[BAND_1900M] = buf[len];
  }
  len += 1;

  /* 91. 1900M shutdown_on_off */
  if (mask[10] & 0x10) {
    prpt->shutdown_on_off[BAND_1900M] = buf[len];
  }
  len += 1;

  //////////////////////////////////////////////////////////////////
  // 2100M Band
  //////////////////////////////////////////////////////////////////

  /* 92. 2100M type_mno*/
  if (mask[11] & 0x80) {
    for (i = 0; i < MAX_SB; i++) {
      prpt->type_mno[BAND_2100M][i] = buf[len++];
    }
  } else {
    len += 6;
  }

  /* 93. 2100M bw */
  if (mask[11] & 0x40) {
    for (i = 0; i < MAX_SB; i++) {
      prpt->bw[BAND_2100M][i] = buf[len++];
    }
  } else {
    len += 6;
  }

  /* 94. 2100M dl_att1 */
  if (mask[11] & 0x20) {
    for (i = 0; i < MAX_SB; i++) {
      memcpy((void *)&swap16, (void *)&buf[len], 2);
      prpt->dl_att1[BAND_2100M][i] = (s16)swap2(swap16);
      len += 2;
    }
  } else {
    len += 12;
  }

  /* 95. 2100M dl_att2 */
  if (mask[11] & 0x10) {
    for (i = 0; i < MAX_SB; i++) {
      memcpy((void *)&swap16, (void *)&buf[len], 2);
      prpt->dl_att2[BAND_2100M][i] = (s16)swap2(swap16);
      len += 2;
    }
  } else {
    len += 12;
  }

  /* 96. 2100M dl_alc_level */
  if (mask[11] & 0x08) {
    for (i = 0; i < MAX_SB; i++) {
      memcpy((void *)&swap16, (void *)&buf[len], 2);
      prpt->dl_alc_level[BAND_2100M][i] = (s16)swap2(swap16);
      len += 2;
    }
  } else {
    len += 12;
  }

  /* 97. 2100M dl_alc_offset */
  if (mask[11] & 0x04) {
    for (i = 0; i < MAX_SB; i++) {
      memcpy((void *)&swap16, (void *)&buf[len], 2);
      prpt->dl_alc_offset[BAND_2100M][i] = (s16)swap2(swap16);
      len += 2;
    }
  } else {
    len += 12;
  }

  /* 98. 2100M dl_alc_on_off */
  if (mask[11] & 0x02) {
    prpt->dl_alc_on_off[BAND_2100M] = buf[len];
  }
  len += 1;

  /* 99. 2100M dl_path_on_off */
  if (mask[11] & 0x01) {
    for (i = 0; i < MAX_SB; i++) {
      prpt->dl_path_on_off[BAND_2100M][i] = buf[len++];
    }
  } else {
    len += 6;
  }

  /* 100. 2100M dl_amp_on_off */
  if (mask[12] & 0x80) {
    for (i = 0; i < MAX_SB; i++) {
      prpt->dl_amp_on_off[BAND_2100M][i] = buf[len++];
    }
  } else {
    len += 6;
  }

  /* 101. 2100M ul_agc_on_off */
  if (mask[12] & 0x40) {
    for (i = 0; i < MAX_SB; i++) {
      prpt->ul_agc_on_off[BAND_2100M][i] = buf[len++];
    }
  } else {
    len += 6;
  }

  /* 102. 2100M ul_agc_offset */
  if (mask[12] & 0x20) {
    for (i = 0; i < MAX_SB; i++) {
      memcpy((void *)&swap16, (void *)&buf[len], 2);
      prpt->ul_agc_offset[BAND_2100M][i] = (s16)swap2(swap16);
      len += 2;
    }
  } else {
    len += 12;
  }

  /* 103. 2100M ul_att */
  if (mask[12] & 0x10) {
    for (i = 0; i < MAX_SB; i++) {
      memcpy((void *)&swap16, (void *)&buf[len], 2);
      prpt->ul_att[BAND_2100M][i] = (s16)swap2(swap16);
      len += 2;
    }
  } else {
    len += 12;
  }

  /* 104. 2100M ul_alc_level */
  if (mask[12] & 0x08) {
    for (i = 0; i < MAX_SB; i++) {
      memcpy((void *)&swap16, (void *)&buf[len], 2);
      prpt->ul_alc_level[BAND_2100M][i] = (s16)swap2(swap16);
      len += 2;
    }
  } else {
    len += 12;
  }

  /* 105. 2100M ul_alc_offset*/
  if (mask[12] & 0x04) {
    for (i = 0; i < MAX_SB; i++) {
      memcpy((void *)&swap16, (void *)&buf[len], 2);
      prpt->ul_alc_offset[BAND_2100M][i] = (s16)swap2(swap16);
      len += 2;
    }
  } else {
    len += 12;
  }

  /* 106. 2100M ul_alc_on_off */
  if (mask[12] & 0x02) {
    prpt->ul_alc_on_off[BAND_2100M] = buf[len];
  }
  len += 1;

  /* 107. 2100M ul_pam_on_off */
  if (mask[12] & 0x01) {
    for (i = 0; i < MAX_SB; i++) {
      prpt->ul_pam_on_off[BAND_2100M][i] = buf[len++];
    }
  } else {
    len += 6;
  }

  /* 108. 2100M ul_amp_on_off */
  if (mask[13] & 0x80) {
    for (i = 0; i < MAX_SB; i++) {
      prpt->ul_amp_on_off[BAND_2100M][i] = buf[len++];
    }
  } else {
    len += 6;
  }

  /* 109. 2100M ul_sleep_level */
  if (mask[13] & 0x40) {
    memcpy((void *)&swap16, (void *)&buf[len], 2);
    prpt->ul_sleep_level[BAND_2100M] = (s16)swap2(swap16);
  }
  len += 2;

  /* 110. 2100M ul_sleep_onoff */
  if (mask[13] & 0x20) {
    prpt->ul_sleep_onoff[BAND_2100M] = buf[len];
  }
  len += 1;

  /* 111. 2100M shutdown_on_off */
  if (mask[13] & 0x10) {
    prpt->shutdown_on_off[BAND_2100M] = buf[len];
  }
  len += 1;

  /* 112. band_scan_on_off */
  if (mask[14] & 0x80) {
    prpt->band_scan_on_off = buf[len];
  }
  len += 1;

  /* 113. cw_onoff*/
  if (mask[14] & 0x40) {
    prpt->cw_onoff = buf[len];
  }
  len += 1;

  /* 114. temp_high */
  if (mask[14] & 0x20) {
    memcpy((void *)&swap16, (void *)&buf[len], 2);
    prpt->temp_high = (s16)swap2(swap16);
  }
  len += 2;

  /* 115. dl_input_low_level */
  if (mask[14] & 0x10) {
    for (i = 0; i < MAX_BAND; i++) {
      memcpy((void *)&swap16, (void *)&buf[len], 2);
      prpt->dl_input_low_level[i] = (s16)swap2(swap16);
      len += 2;
    }
  } else {
    len += 8;
  }

  /* 116. dl_input_over_level */
  if (mask[14] & 0x08) {
    for (i = 0; i < MAX_BAND; i++) {
      memcpy((void *)&swap16, (void *)&buf[len], 2);
      prpt->dl_input_over_level[i] = (s16)swap2(swap16);
      len += 2;
    }
  } else {
    len += 8;
  }

  /* 117. dl_output_over_sd */
  if (mask[14] & 0x04) {
    for (i = 0; i < MAX_BAND; i++) {
      memcpy((void *)&swap16, (void *)&buf[len], 2);
      prpt->dl_output_over_sd[i] = (s16)swap2(swap16);
      len += 2;
    }
  } else {
    len += 8;
  }

  /* 118. low_isolation_level*/
  if (mask[14] & 0x02) {
    for (i = 0; i < MAX_BAND; i++) {
      memcpy((void *)&swap16, (void *)&buf[len], 2);
      prpt->low_isolation_level[i] = (s16)swap2(swap16);
      len += 2;
    }
  } else {
    len += 8;
  }

  /* 119. isolation_sd_level */
  if (mask[14] & 0x01) {
    for (i = 0; i < MAX_BAND; i++) {
      memcpy((void *)&swap16, (void *)&buf[len], 2);
      prpt->isolation_sd_level[i] = (s16)swap2(swap16);
      len += 2;
    }
  } else {
    len += 8;
  }

  /* 120. ul_input_over_level */
  if (mask[15] & 0x80) {
    for (i = 0; i < MAX_BAND; i++) {
      memcpy((void *)&swap16, (void *)&buf[len], 2);
      prpt->ul_input_over_level[i] = (s16)swap2(swap16);
      len += 2;
    }
  } else {
    len += 8;
  }

  /* 121. ul_output_over_sd_level */
  if (mask[15] & 0x40) {
    for (i = 0; i < MAX_BAND; i++) {
      memcpy((void *)&swap16, (void *)&buf[len], 2);
      prpt->ul_output_over_sd_level[i] = (s16)swap2(swap16);
      len += 2;
    }
  } else {
    len += 8;
  }

  /* 122. band use 700M*/
  if (mask[15] & 0x20) {
    prpt->band_use[BAND_700M] = buf[len];
  }
  len += 1;

  /* 123. band used 800M*/
  if (mask[15] & 0x10) {
    prpt->band_use[BAND_800M] = buf[len];
  }
  len += 1;

  /* 124. band use 1900M */
  if (mask[15] & 0x08) {
    prpt->band_use[BAND_1900M] = buf[len];
  }
  len += 1;

  /* 125. band use 2100M */
  if (mask[15] & 0x04) {
    prpt->band_use[BAND_2100M] = buf[len];
  }
  len += 1;

  /* 126.external_1_alarm_type */
  if (mask[16] & 0x80) {
    prpt->external_1_alarm_type = buf[len];
  }
  len += 1;

  /* 127.external_2_alarm_type */
  if (mask[16] & 0x40) {
    prpt->external_2_alarm_type = buf[len];
  }
  len += 1;

  /* 128.external_3_alarm_type */
  if (mask[16] & 0x20) {
    prpt->external_3_alarm_type = buf[len];
  }
  len += 1;

  /* 129.external_4_alarm_type */
  if (mask[16] & 0x10) {
    prpt->external_4_alarm_type = buf[len];
  }
  len += 1;

  /* 130. external_5_alarm_type */
  if (mask[16] & 0x08) {
    prpt->external_5_alarm_type = buf[len];
  }
  len += 1;

  /* 131. site_name */
  if (mask[17] & 0x80) {
    memcpy(prpt->site_name, &buf[len], 30);
  }
  len += 30;

  /* 132. address */
  if (mask[17] & 0x40) {
    memcpy(prpt->address, &buf[len], 30);
  }
  len += 30;

  /* 133. latitude */
  if (mask[17] & 0x20) {
    memcpy(prpt->latitude, &buf[len], 30);
  }
  len += 30;

  /* 134. longitude */
  if (mask[17] & 0x10) {
    memcpy(prpt->longitude, &buf[len], 30);
  }
  len += 30;

  /* 135. install_company */
  if (mask[17] & 0x08) {
    memcpy(prpt->install_company, &buf[len], 30);
  }
  len += 30;

  /* 136. installer_name */
  if (mask[17] & 0x04) {
    memcpy(prpt->installer_name, &buf[len], 30);
  }
  len += 30;

  /* 137. phone */
  if (mask[17] & 0x02) {
    memcpy(prpt->phone, &buf[len], 30);
  }
  len += 30;

  /* 138. email */
  if (mask[17] & 0x01) {
    memcpy(prpt->email, &buf[len], 30);
  }
  len += 30;

  /* 139. reserved */
  len += 10;

  /* 140. alarm_duration */
  if (mask[18] & 0x80) {
    memcpy((void *)&swap16, (void *)&buf[len], 2);
    prpt->alarm_duration = (s16)swap2(swap16);
  }
  len += 2;

  /* 141. temp_offset */
  if (mask[18] & 0x40) {
    memcpy((void *)&swap16, (void *)&buf[len], 2);
    prpt->temp_offset = (s16)swap2(swap16);
  }
  len += 2;

  /* 142. vc_pwm */
  if (mask[18] & 0x20) {
    memcpy((void *)&swap16, (void *)&buf[len], 2);
    prpt->vc_pwm = (s16)swap2(swap16);
  }
  len += 2;

  /* 143. mno0_pwm */
  if (mask[18] & 0x10) {
    memcpy((void *)&swap16, (void *)&buf[len], 2);
    prpt->mno0_pwm = (s16)swap2(swap16);
  }
  len += 2;

  /* 144. mno0_sel */
  if (mask[18] & 0x08) {
    prpt->mno0_sel = buf[len];
  }
  len += 1;

  /* 145. mno1_pwm */
  if (mask[18] & 0x04) {
    memcpy((void *)&swap16, (void *)&buf[len], 2);
    prpt->mno1_pwm = (s16)swap2(swap16);
  }
  len += 2;

  /* 146. mno1_sel */
  if (mask[18] & 0x02) {
    prpt->mno1_sel = buf[len];
  }
  len += 1;

  /* 147. mno2_pwm */
  if (mask[18] & 0x01) {
    memcpy((void *)&swap16, (void *)&buf[len], 2);
    prpt->mno2_pwm = (s16)swap2(swap16);
  }
  len += 2;

  /* 148. mno2_sel */
  if (mask[19] & 0x80) {
    prpt->mno2_sel = buf[len];
  }
  len += 1;

  /* 149. ir_pwm */
  if (mask[19] & 0x40) {
    memcpy((void *)&swap16, (void *)&buf[len], 2);
    prpt->ir_pwm = (s16)swap2(swap16);
  }
  len += 2;

  /* 150. ir_sel */
  if (mask[19] & 0x20) {
    prpt->ir_sel = buf[len];
  }
  len += 1;

  /* 151. led_test */
  if (mask[19] & 0x10) {
    prpt->led_test = buf[len];
  }
  len += 1;
  /*Reserved */
  for (int i = 0; i < 17; i++) {
    len++;
  }

  //	unlock_repeater();
}

void SysStatReq(char *buf, short *band) {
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
  if (*band >= MAX_BAND)
    *band = 0;
}

int SysStatAck(char *buf, const struct frame_info *fr_info, short band,
               unsigned cmd) {
  unsigned short len = 0;
  unsigned short dlen;
  unsigned char sync = 0x16;
  unsigned short crc, swap16;
  int i;
  // struct repeater_struct *prpt;
  // struct ics_struct		*idev;
  unsigned int swap32;

  // prpt = getRptDev();
  // idev = getIcsDev(band, 0);

  for (i = 0; i < 4; i++)
    buf[len++] = sync;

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
  dlen = len - 8 - 5;
  dlen = swap2(dlen);
  memcpy((void *)&buf[11], (void *)&dlen, 2);

  crc = Generate_CRC((char *)&buf[4], len - 4);
  crc = swap2(crc);
  memcpy((void *)&buf[len], (void *)&crc, 2);
  len += 2; // CRC

  return (len);
}

/* SysCtrlReq()
 */
void SysCtrlReq(char *buf, int *source_id, int *dest_id, short *band) {
  int i;
  unsigned int swap32;
  unsigned int len = 0;
  unsigned char mask[10];
  unsigned short swap16;
  // struct repeater_struct	*prpt;
  struct ics_struct *idev;
  int delay;
  static char flag = 0;
  char fname[23];
  char flink[23];
  char ftype[23];

  // prpt = getRptDev();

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

int FactoCtrlReq(char *buf, short *band) {
  int i, j;
  unsigned int swap32;
  unsigned int len = 0;
  unsigned short swap16;
  // struct repeater_struct	*prpt;
  struct ics_struct *idev;
  char mask[10];
  char mask1[10];
  uchar fpga_sel;

  struct nms_struct *pnms;

  //	pnms = getNmsDev();

  for (i = 0; i < 10; i++) {
    mask[i] = 0xff;
    mask1[i] = 0xff;
  }

  // prpt = getRptDev();

  /* reserved */
  len += 1;
  /*	1Byte : CMD 	*/
  len += 1;
  /* 	2Byte : Length	*/
  len += 2;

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

int FactoLoadAck(char *buf, unsigned char cmd) {
  int i, band;
  unsigned int swap32;
  unsigned int len = 0;
  unsigned short swap16;
  // struct repeater_struct	 *prpt;
  // struct ics_struct		 *idev;
  uchar fpga_sel;
  //	TFILE					 *tfp;
  int fpga_type;
  unsigned short dlen;
  unsigned char sync = 0x16;
  unsigned short crc;
  // struct nms_struct		*pnms;

  // pnms = getNmsDev();

  // prpt = getRptDev();

  memcpy((void *)&buf[len], (void *)&sync, 1);
  len += 1;
  memcpy((void *)&buf[len], (void *)&sync, 1);
  len += 1;
  memcpy((void *)&buf[len], (void *)&sync, 1);
  len += 1;
  memcpy((void *)&buf[len], (void *)&sync, 1);
  len += 1;

  /* reserved */
  len += 1;
  /* CMD */
  buf[len++] = cmd;
  /* lengh */
  len += 2;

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
  dlen = len - 8;
  dlen = swap2(dlen);
  memcpy((void *)&buf[6], (void *)&dlen, 2);

  crc = Generate_CRC((char *)&buf[4], len - 4);
  crc = swap2(crc);
  memcpy((void *)&buf[len], (void *)&crc, 2);
  len += 2; // CRC

  return (len);
}

////////////////
void ModemStatReq(char *buf, short *band) {
  unsigned int len = 0;
  //	unsigned int	swap;
  unsigned int bd = 0;

  /*	1Byte : Reserved 	*/
  len += 1;
  /* 	1Byte : Frame Type 	*/
  len += 1;
  /* 	2Byte : Frame Len	*/
  len += 2;

  memcpy((void *)&bd, &buf[len], 1);
  len += 1;
  *band = bd;
}

int ModemStatAck(char *buf, short band, unsigned cmd) {
  unsigned short len = 0;
  unsigned short dlen;
  unsigned char sync = 0x16;
  unsigned short crc, swap16;
  int i;
  unsigned int swap32;
  // struct repeater_struct	*pdev;
  struct ics_struct *idev;
  //	struct tbl_desc 		*pdesc;
  //	struct nms_struct		*pnms;

  // pdev = getRptDev();
  // 	idev = getIcsDev(band);

  memcpy((void *)&buf[len], (void *)&sync, 1);
  len += 1;
  memcpy((void *)&buf[len], (void *)&sync, 1);
  len += 1;
  memcpy((void *)&buf[len], (void *)&sync, 1);
  len += 1;
  memcpy((void *)&buf[len], (void *)&sync, 1);
  len += 1;

  /* reserved */
  len += 1;
  /* CMD */
  buf[len++] = cmd;
  /* lengh */
  len += 2;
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
  dlen = len - 8;
  dlen = swap2(dlen);
  memcpy((void *)&buf[6], (void *)&dlen, 2);

  crc = Generate_CRC((char *)&buf[4], len - 4);
  crc = swap2(crc);
  memcpy((void *)&buf[len], (void *)&crc, 2);
  len += 2; // CRC

  return (len);
}

/*modem ctrl*/
void ModemCtrlReq(char *buf, short *band) {
  int i;
  unsigned int swap32;
  unsigned int len = 0;
  unsigned char mask[10];
  unsigned short swap16;
  struct repeater_struct *pdev;
  // struct ics_struct		*idev;
  // struct nms_struct		*pnms;

  // pdev = getRptDev();
  // pnms = getNmsDev();

  /* reserved */
  len += 1;
  /*	1Byte : CMD 	*/
  len += 1;
  /* 	2Byte : Length	*/
  len += 2;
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

int sysLmtMaxBuffSize(void) { return (1024); }

int DownKickReq(char *buf, struct downParam *param) {
  unsigned int len = 0;
  unsigned int swap;
  int i;

  /*	Total Frame   */
  memcpy((void *)&swap, &buf[len], 2);
  param->totFrame = swap2(swap);
  len += 2;

  /*	File Type   */
  param->filetype = buf[len++];

  /*	File Size   */
  memcpy((void *)&swap, &buf[len], 4);
  param->filesize = swap4(swap);
  len += 4;

  /* total_crc */
  memcpy((void *)&swap, &buf[len], 2);
  param->totCRC = swap2(swap);
  len += 2;

  return 0;
}

int DownKickAck(char *buf, frame_info *fr_info, struct downParam *param,
                int ack) {
  unsigned int len = 0;
  unsigned short dlen;
  unsigned short swap16;
  unsigned int crc;

  len = MsgHeaderCommon2(buf, fr_info, FIRM_DOWN_START_ACK);

  /* Total frame */
  swap16 = swap2(param->totFrame);
  memcpy((void *)&buf[len], (void *)&swap16, 2);
  len += 2;

  /* ACK */
  buf[len++] = ack;

  /* CRC Insertion */
  dlen = len - 15;
  dlen = swap2(dlen);
  memcpy((void *)&buf[13], (void *)&dlen, 2);

  crc = Generate_CRC((char *)&buf[4], len - 4);
  crc = swap2(crc);
  memcpy((void *)&buf[len], (void *)&crc, 2);
  len += 2;

  return (len);
}

int DownDataReq(char *buf, struct downParam *param) {
  unsigned int len = 0;
  unsigned int swap;

  /*	Total Frame   */
  memcpy((void *)&swap, &buf[len], 2);
  param->totFrame = swap2(swap);
  len += 2;

  /*	Current Frame   */
  memcpy((void *)&swap, &buf[len], 2);
  param->curFrame = swap2(swap);
  len += 2;

  // TbD: save data

  return 0;
}

int DownDataAck(char *buf, frame_info *fr_info, struct downParam *param,
                int ack) {
  unsigned int len = 0;
  unsigned short dlen;
  unsigned char sync = 0x16;
  unsigned short swap16;
  unsigned int crc;

  len = MsgHeaderCommon2(buf, fr_info, FIRM_DOWN_DATA_ACK);

  /* Total frame */
  swap16 = swap2(param->totFrame);
  memcpy((void *)&buf[len], (void *)&swap16, 2);
  len += 2;

  /* Current frame */
  swap16 = swap2(param->curFrame);
  memcpy((void *)&buf[len], (void *)&swap16, 2);
  len += 2;

  /* ACK */
  buf[len++] = ack; // 0:ACK, 1:NACK, 2:Ready

  /* CRC Insertion */
  dlen = len - 15;
  dlen = swap2(dlen);
  memcpy((void *)&buf[13], (void *)&dlen, 2);

  crc = Generate_CRC((char *)&buf[4], len - 4);
  crc = swap2(crc);
  memcpy((void *)&buf[len], (void *)&crc, 2);
  len += 2;

  return (len);
}

int DownTermReq(char *buf, struct downParam *param) {
  unsigned int len = 0;
  unsigned int swap;

  /*	Total Frame   */
  memcpy((void *)&swap, &buf[len], 2);
  param->totFrame = swap2(swap);
  len += 2;

  /*	Transmitted Frame   */
  memcpy((void *)&swap, &buf[len], 2);
  param->curFrame = swap2(swap);
  len += 2;

  return 0;
}

int DownTermAck(char *buf, frame_info *fr_info, struct downParam *param,
                int ack) {
  unsigned int len = 0;
  unsigned short dlen;
  unsigned short swap16;
  unsigned int crc;

  len = MsgHeaderCommon2(buf, fr_info, FIRM_DOWN_END_ACK);

  /* Total frame */
  swap16 = swap2(param->totFrame);
  memcpy((void *)&buf[len], (void *)&swap16, 2);
  len += 2;

  /* Current frame */
  swap16 = swap2(param->curFrame);
  memcpy((void *)&buf[len], (void *)&swap16, 2);
  len += 2;

  /* ACK */
  buf[len++] = ack; // 0:ACK, 1:NACK, 2:Ready

  /* CRC Insertion */
  dlen = len - 15;
  dlen = swap2(dlen);
  memcpy((void *)&buf[13], (void *)&dlen, 2);

  crc = Generate_CRC((char *)&buf[4], len - 4);
  crc = swap2(crc);
  memcpy((void *)&buf[len], (void *)&crc, 2);
  len += 2;

  return (len);
}

int TblStatReq(char *buf, int *source_id, int *dest_id, short *band,
               uchar *tblType, struct tbl_desc **pdesc) {
  //	unsigned int len = 0;
  int len = 0;
  uchar type;
  uchar idx;
  unsigned short bd = 0;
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

  memcpy((void *)&bd, &buf[len], 1);
  len += 1; /*	band select 1byte*/
  *band = bd;

  memcpy((void *)&type, &buf[len], 1);
  len += 1;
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
  // #endif
  return (0);
}
int TblStatAck(char *buf, int source_id, int dest_id, short band, uchar tblType,
               struct tbl_desc *pdesc, unsigned cmd) {

  int i;
  unsigned int len = 0;
  unsigned int dlen;
  unsigned char sync = 0x16;
  unsigned char null = 0x0;
  unsigned short swap;
  unsigned short crc, swap16;
  unsigned short sys_dl_input_cal;
  unsigned short sys_ul_input_cal;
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

  // putbytes(buf,len);
  return (len);
}

int TblCtrlReq(char *buf, int *source_id, int *dest_id, short *band,
               uchar *tblType, struct tbl_desc **pdesc) {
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

int TblOfsCtrlReq(char *buf, short *band, uchar *tblType,
                  struct tbl_desc **pdesc) {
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

void IcsStatReq(char *buf, int *source_id, int *dest_id, short *band,
                short *Chan) {
  unsigned int len = 0;
  //	unsigned int	swap;
  unsigned short bd = 0, ch = 0;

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

  memcpy((void *)&bd, &buf[len], 1);
  len += 1; /*	band select (CDMA/PCS) 1byte*/
  *band = bd;

  memcpy((void *)&ch, &buf[len], 1);
  len += 1; /*	cancel channel (DL/UL) */
  *Chan = ch;
}

int IcsStatAck(char *buf, int source_id, int dest_id, short band,
               unsigned char cmd) {
  unsigned int i = 0;
  unsigned int len = 0;
  unsigned int dlen, path, fa;
  unsigned char sync = 0x16;
  unsigned char null = 0x0;
  unsigned short swap;
  unsigned int crc;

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
  // putbytes(buf,len);
}

void IcsCtrlReq(char *buf, int *source_id, int *dest_id, short *band,
                short *Chan) {
  int i;
  unsigned int len = 0;
  unsigned char tx_flag[2];
  unsigned char rx_flag[2];
  unsigned short swap;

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
void AdcStatReq(char *buf, int *source_id, int *dest_id, short *band) {
  unsigned int len = 0;
  unsigned int bd = 0;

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

  memcpy((void *)&bd, &buf[len], 1);
  len += 1;
  *band = bd;
}

///* AdcStatAck()
// * fwd_hpa_det, rvs_hpa_det 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓
// 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓,
// hw_Adc.c책占승졗э옙�꽓챙�쒋꽓
// 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓챠�쑣맡ο옙혻챦쩔쩍
// 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓.
// * 책占승졗э옙�꽓챙�쒋꽓 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓
// 책占승졗э옙�꽓챙�쒋꽓책占승졗�흸�녍р�벬돤��쒋꽓책占승졗э옙�꽓챙�쒋꽓
// PC책占승졗э옙�꽓챙�쒋꽓
// 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗р�뮤뮨ヂづ뮼��쒋꽓
// 책占승졗э옙�꽓챙�쒋꽓.
// */
int AdcStatAck(char *buf, int source_id, int dest_id, short band,
               unsigned char cmd) {
  unsigned int len = 0;
  unsigned int dlen;
  unsigned char sync = 0x16;
  unsigned char null = 0x0;
  unsigned short swap;
  unsigned int crc, swap16;

  // struct repeater_struct	*prpt;
  // prpt = getRptDev();

  memcpy((void *)&buf[len], (void *)&sync, 1);
  len += 1;
  memcpy((void *)&buf[len], (void *)&sync, 1);
  len += 1;
  memcpy((void *)&buf[len], (void *)&sync, 1);
  len += 1;
  memcpy((void *)&buf[len], (void *)&sync, 1);
  len += 1;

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
  len += 2;

  //
  //	memcpy((void *)&buf[len], (void *)&null, 1); len+=1;
  //	memcpy((void *)&buf[len], (void *)&cmd, 1); len+=1;
  //	len+=2;
  //
  //	buf[len++] = 0;

  //	swap = swap2(fwd_hpa_det[band]);
  swap = swap2(1500);
  memcpy((void *)&buf[len], (void *)&swap, 2);
  len += 2; /* FWD_HPA_DET	*/
            //	swap = swap2(rvs_hpa_det[band]);
  swap = swap2(1900);
  memcpy((void *)&buf[len], (void *)&swap, 2);
  len += 2; /* RVS_HPA_DET	*/

  /* 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓 책占승졗�힋쨔챘�쑣맡��쒋꽓,
   * 2byte */
  // swap = swap2(prpt->temperature*100);	// TEMP_ALARM_OFFSET
  // 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓
  // 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓 책占승졗р�뮤ッモ�쑣맡��쒋꽓
  // 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓
  // 책占승졗р�뮴벭ヂㅲ�왗��쒋꽓책占승졗�흸�씳ヅ믭옙챙�쒋꽓,
  memcpy((void *)&buf[len], (void *)&swap, 2);
  len += 2;

  /*20. BAND SB0 DL input power, 2byte */
  // if((prpt->repeater_desc[band].alive == 0x01) ||
  // (prpt->repeater_desc[band].alive == 0x03)){
  //		swap16 = swap2(prpt->sys_dl_input_pwr[band][0]);
  //		memcpy((void *)&buf[len], (void *)&swap16, 2);
  //}
  // else if((prpt->repeater_desc[band].alive == 0x02)){
  //	swap16 = swap2(prpt->sys_dl_input_pwr[band][1]);
  //	memcpy((void *)&buf[len], (void *)&swap16, 2);
  //}
  //	len+=2;

  /*21. BAND SB0 DL output power, 2byte */
  // if((prpt->repeater_desc[band].alive == 0x01) ||
  // (prpt->repeater_desc[band].alive == 0x03)){
  //		swap16 = swap2(prpt->sys_dl_output_pwr[band][0]);
  //		memcpy((void *)&buf[len], (void *)&swap16, 2);
  //}
  // else if((prpt->repeater_desc[band].alive == 0x02)){
  //	swap16 = swap2(prpt->sys_dl_output_pwr[band][1]);
  //	memcpy((void *)&buf[len], (void *)&swap16, 2);
  //}
  //	len+=2;

  /*22. BAND SB0 UL input power, 2byte */
  // if((prpt->repeater_desc[band].alive == 0x01) ||
  // (prpt->repeater_desc[band].alive == 0x03)){
  //		swap16 = swap2(prpt->sys_ul_input_pwr[band][0]);
  //		memcpy((void *)&buf[len], (void *)&swap16, 2);
  //}
  // else if((prpt->repeater_desc[band].alive == 0x02)){
  //	swap16 = swap2(prpt->sys_ul_input_pwr[band][1]);
  //	memcpy((void *)&buf[len], (void *)&swap16, 2);
  //}
  //	len+=2;

  /*22. BAND SB0 UL output power, 2byte */
  // if((prpt->repeater_desc[band].alive == 0x01) ||
  // (prpt->repeater_desc[band].alive == 0x03)){
  //		swap16 = swap2(prpt->sys_ul_output_pwr[band][0]);
  //		memcpy((void *)&buf[len], (void *)&swap16, 2);
  //}
  // else if((prpt->repeater_desc[band].alive == 0x02)){
  //	swap16 = swap2(prpt->sys_ul_output_pwr[band][1]);
  //	memcpy((void *)&buf[len], (void *)&swap16, 2);
  //}
  //	len+=2;

  /* CRC Insertion */
  dlen = len - 8 - 5;
  swap = swap2(dlen);
  memcpy((void *)&buf[11], (void *)&swap, 2);
  crc = Generate_CRC((char *)&buf[4], len - 4);
  crc = swap2(crc);
  memcpy((void *)&buf[len], (void *)&crc, 2);
  len += 2; // CRC

  //	/* ST USB Tx
  // 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓 64byte
  // 책占승졗э옙�꽓챙�쒋꽓
  // 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗р�뮤뮨ぢ뱄옙챙�쒋꽓
  // 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓,
  // 64책占승졗э옙�꽓챙�쒋꽓
  // 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗�쩔쩍 padding
  // 책占승졗э옙�꽓챙�쒋꽓책占승졗э옙�꽓챙�쒋꽓책占승졗�흸�씳ヅ믭옙챙�쒋꽓.
  //	*/
  //	while(len%64 != 0 ) {
  //		buf[len++] = 0;
  //	}
  //
  //	/* 책占승졗�흸占시ヅ믭옙챙�쒋꽓 buffer size 책占승졗э옙�꽓챙�쒋꽓
  // 2048책占승졗э옙�꽓챙�쒋꽓
  //	*/
  //	if(len > 2048)
  //		len = 2048;

  // putbytes(buf,len);
  return (len);
}

void SysResetAck(char *buf, unsigned char cmd, char chan) {
  unsigned int len = 0;
  unsigned short dlen;
  unsigned char sync = 0x16;
  unsigned int crc;

  // extern 	int Reboot();

  /* SYNC */
  memcpy((void *)&buf[len], (void *)&sync, 1);
  len += 1;
  memcpy((void *)&buf[len], (void *)&sync, 1);
  len += 1;
  memcpy((void *)&buf[len], (void *)&sync, 1);
  len += 1;
  memcpy((void *)&buf[len], (void *)&sync, 1);
  len += 1;

  /* reserved */
  len += 1;

  /* CMD */
  buf[len++] = cmd;

  /* Length */
  len += 2;

  /* CRC Insertion */
  dlen = len - 8;
  dlen = swap2(dlen);
  memcpy((void *)&buf[6], (void *)&dlen, 2);

  crc = Generate_CRC((char *)&buf[4], len - 4);
  crc = swap2(crc);
  memcpy((void *)&buf[len], (void *)&crc, 2);
  len += 2;

  // if(!chan)
  // 	putbytes(buf,len);
  // else
  //	putbytes2(buf,len);

  // OSTimeDly(1000);
  Reboot();
}

int errorStatus(char *buf, char *errMsg) {
  unsigned int len = 0;
  unsigned short dlen;
  unsigned char sync = 0x16;
  unsigned short swap16;
  unsigned int crc;
  unsigned long swap32;
  unsigned short msgLen = strlen(errMsg);

  /* SYNC */
  memcpy((void *)&buf[len], (void *)&sync, 1);
  len += 1;
  memcpy((void *)&buf[len], (void *)&sync, 1);
  len += 1;
  memcpy((void *)&buf[len], (void *)&sync, 1);
  len += 1;
  memcpy((void *)&buf[len], (void *)&sync, 1);
  len += 1;

  /* reserved */
  len += 1;

  /* CMD */
  buf[len++] = ERROR_STATUS;

  /* Length */
  len += 2;

  /* Error Message */
  memcpy((void *)&buf[len], (void *)errMsg, msgLen);
  len += msgLen;

  // Msg data length calculation
  dlen = len - 8;
  dlen = swap2(dlen);
  memcpy((void *)&buf[6], (void *)&dlen, 2);

  /* CRC Insertion */
  crc = Generate_CRC((char *)&buf[4], len - 4);
  crc = swap2(crc);
  memcpy((void *)&buf[len], (void *)&crc, 2);
  len += 2;

  return (len);
}

int DeviceIDLookupAck(char *buf) {
  unsigned int len = 0;
  unsigned short dlen;
  unsigned char sync = 0x16;
  unsigned short swap16;
  unsigned int crc;
  unsigned long swap32;

  /* SYNC */
  memcpy((void *)&buf[len], (void *)&sync, 1);
  len += 1;
  memcpy((void *)&buf[len], (void *)&sync, 1);
  len += 1;
  memcpy((void *)&buf[len], (void *)&sync, 1);
  len += 1;
  memcpy((void *)&buf[len], (void *)&sync, 1);
  len += 1;

  /* reserved */
  buf[len] = 0x08;
  len += 1;

  /* CMD */
  buf[len++] = DEVICE_ID_LOOKUP_ACK;

  /* Length */
  len += 2;

  /* Device ID Message */
  swap16 = swap2(SAU_ID);
  memcpy((void *)&buf[len], (void *)&swap16, 2);
  len += 2;

  // Msg data length calculation
  dlen = len - 8;
  dlen = swap2(dlen);
  memcpy((void *)&buf[6], (void *)&dlen, 2);

  /* CRC Insertion */
  crc = Generate_CRC((char *)&buf[4], len - 4);
  crc = swap2(crc);
  memcpy((void *)&buf[len], (void *)&crc, 2);
  len += 2;

  return (len);
}

int MsgHeaderCommon(char *buf, frame_info *fr_info, int cmd) {
  unsigned short len = 0;
  unsigned char sync = 0x16;

  // 4bytes SYNC
  memcpy((void *)&buf[len], (void *)&sync, 1);
  len += 1;
  memcpy((void *)&buf[len], (void *)&sync, 1);
  len += 1;
  memcpy((void *)&buf[len], (void *)&sync, 1);
  len += 1;
  memcpy((void *)&buf[len], (void *)&sync, 1);
  len += 1;

  // 4 bytes source ID
  buf[len++] = fr_info->srcID_type;
  buf[len++] = fr_info->srcID_branch;
  buf[len++] = fr_info->srcID_port;
  buf[len++] = fr_info->srcID_id;

  // 4 bytes destination ID
  buf[len++] = fr_info->destID_type;
  buf[len++] = fr_info->destID_branch;
  buf[len++] = fr_info->destID_port;
  buf[len++] = fr_info->destID_id;

  // 1 byte command
  buf[len++] = cmd;

  // 2 byte length as place holder
  len += 2;

  return len; // 13 bytes header length
}

int MsgHeaderCommon2(char *buf, frame_info *rx_fr_info, int cmd) {
  unsigned short len = 0;
  unsigned char sync = 0x16;

  // 4bytes SYNC
  memcpy((void *)&buf[len], (void *)&sync, 1);
  len += 1;
  memcpy((void *)&buf[len], (void *)&sync, 1);
  len += 1;
  memcpy((void *)&buf[len], (void *)&sync, 1);
  len += 1;
  memcpy((void *)&buf[len], (void *)&sync, 1);
  len += 1;

  // 4 bytes source ID = destId from rx
  buf[len++] = rx_fr_info->destID_type;
  buf[len++] = rx_fr_info->destID_branch;
  buf[len++] = rx_fr_info->destID_port;
  buf[len++] = rx_fr_info->destID_id;

  // 4 bytes destination ID = sourceId from rx
  buf[len++] = rx_fr_info->srcID_type;
  buf[len++] = rx_fr_info->srcID_branch;
  buf[len++] = rx_fr_info->srcID_port;
  buf[len++] = rx_fr_info->srcID_id;

  // 1 byte command
  buf[len++] = cmd;

  // 2 byte length as place holder
  len += 2;

  return len; // 13 bytes header length
}

int getsync(int idx) {
  u8 sync[4] = {0, 0, 0, 0};
  u8 value;
  int i;
  int rc;

  if (idx < 0 || idx >= UART_NUM)
    return -1;

  while (1) {
    /* Read 1 byte */
    rc = uartReads((UART_TYPE)idx, &value, 1);

    if (rc != 1)
      return -1; /* UART timeout or error */

    /* Shift sync buffer */
    for (i = 3; i > 0; i--)
      sync[i] = sync[i - 1];

    sync[0] = value;

    /* Check sync pattern */
    if (sync[0] == SYNC && sync[1] == SYNC && sync[2] == SYNC &&
        sync[3] == SYNC)
      return 1;
  }
}

int getPacket(int idx, char *cmd, char *tmppkt, char *err,
              frame_info *fr_info) {
  char *pkt;
  unsigned char pkt_cmd;
  unsigned short pkt_len;
  unsigned short len;
  unsigned short crc, pkt_crc = 0;
  char crc_h, crc_l;
  char check_1;
  char check_2;

  /*	4Byte : SYNC (0x16,0x16,0x16,0x16) */
  int rc = getsync(idx);
  if (rc < 0) {
    printf(err, "getsync failed");
    return rc;
  }
  pkt = tmppkt;
  len = 0;

  /* After Sync, it can be 2 cases:
          1) 0x8 0x0A  => this message is device detection in old protocol
     format. 2) 4 bytes source id and so on: New protocol format.
  */
  check_1 = uartRead(idx);
  check_2 = uartRead(idx);

  if (check_1 == 0x08 && check_2 == 0x0A) {
    // Case 1
    return -5;
  }

  // Continue to with case 2
  /* 4 bytes Source ID */
  fr_info->srcID_type = *(pkt + len++) = check_1;   // (char)uartRead(idx);
  fr_info->srcID_branch = *(pkt + len++) = check_2; // (char)uartRead(idx);
  fr_info->srcID_port = *(pkt + len++) = (char)uartRead(idx);
  fr_info->srcID_id = *(pkt + len++) = (char)uartRead(idx);

  /* reserved	Destination  ID */
  fr_info->destID_type = *(pkt + len++) = (char)uartRead(idx);
  fr_info->destID_branch = *(pkt + len++) = (char)uartRead(idx);
  fr_info->destID_port = *(pkt + len++) = (char)uartRead(idx);
  fr_info->destID_id = *(pkt + len++) = (char)uartRead(idx);

  /* cmd */
  pkt_cmd = *(pkt + len++) = (char)uartRead(idx);

  /* length */
  *(pkt + len++) = uartRead(idx) & 0xFF;
  *(pkt + len++) = uartRead(idx) & 0xFF;

  pkt_len = pkt[len - 2] & 0xFF;
  pkt_len <<= 8;
  pkt_len |= pkt[len - 1] & 0xFF;

  if (pkt_len > 1500) {
    printf("pkg len too high : max %d, current %d (0x%x)", 1500, pkt_len,
           pkt_len);
    return (-2);
  }

  uartReads(idx, pkt + len, pkt_len);
  len += pkt_len;

  crc_h = (char)uartRead(idx);
  crc_l = (char)uartRead(idx);

  /* get CRC */
  pkt_crc = crc_h;
  pkt_crc <<= 8;
  pkt_crc |= crc_l & 0xFF;

  // CRC calculation based on received data
  crc = Generate_CRC((char *)(pkt), len);
  if (crc != pkt_crc) {
    printf("1 crc error, calculated 0x%04X, current read 0x%04X, msg len %d\n",
           crc, pkt_crc, len);
    return (-2);
  }
  *(pkt + len++) = crc_h;
  *(pkt + len++) = crc_l;

  *cmd = pkt_cmd;

  // Log incomming package
  printf("--> [%s] len %d  : ", uart_names[idx], len + 4);
  logPackage(pkt, len, true);

  return (len);
}

void logPackage(char *msg, int len, bool logSync) {
  if (logSync) {
    printf(" 0x16 0x16 0x16 0x16");
  }

  for (int index = 0; index < len; index++) {
    printf(" 0x%x", msg[index]);
  }
  printf(" \r\n");
}

static void FillTestData(sau_status_control_t *prpt) {
//   static int count = 0;

//   if (count > 8) {
//     count = 0;
//   }

  memset(prpt, 1, sizeof(sau_status_control_t));

  strcpy(prpt->repeater_model_name, "SAU_100");
  strcpy(prpt->repeater_type, "SAU");
  strcpy(prpt->repeater_maker, "TJI");
  prpt->repeater_id[0] = 0x02;
  prpt->repeater_id[1] = 0x00;

  strcpy(prpt->serial_number_sn, "TJ_SAU_00001");
  prpt->firmware_version[0] = 0x02;
  prpt->firmware_version[1] = 0x00;
  prpt->fpga_version[0] = 0x02;
  prpt->fpga_version[1] = 0x00;

  for(int i = 0; i< MAX_BAND; i++){
	for(int j = 0; j< MAX_SB; j++){
		prpt->dl_input_power[i][j] = i;
		prpt->dl_output_power[i][j] = j;
		prpt->dl_gain[i][j] = 10 * i;
	}
  }

}

int TestPsa(char *buf){
    static const short test_psa_data[1024] = {
    (short)0xE152, (short)0xE188, (short)0xE152, (short)0xE16E, (short)0xE16E, (short)0xE152, (short)0xE114, (short)0xE188,
    (short)0xE188, (short)0xE114, (short)0xE16E, (short)0xE134, (short)0xE134, (short)0xE152, (short)0xE188, (short)0xE1A1,
    (short)0xE152, (short)0xE134, (short)0xE16E, (short)0xE152, (short)0xE152, (short)0xE16E, (short)0xE1A1, (short)0xE134,
    (short)0xE1B8, (short)0xE16E, (short)0xE1A1, (short)0xE16E, (short)0xE152, (short)0xE152, (short)0xE152, (short)0xE152,
    (short)0xE16E, (short)0xE188, (short)0xE188, (short)0xE114, (short)0xE16E, (short)0xE16E, (short)0xE152, (short)0xE152,
    (short)0xE188, (short)0xE152, (short)0xE1A1, (short)0xE134, (short)0xE16E, (short)0xE134, (short)0xE134, (short)0xE16E,
    (short)0xE16E, (short)0xE114, (short)0xE152, (short)0xE134, (short)0xE188, (short)0xE188, (short)0xE16E, (short)0xE188,
    (short)0xE1A1, (short)0xE1A1, (short)0xE16E, (short)0xE188, (short)0xE152, (short)0xE152, (short)0xE16E, (short)0xE152,
    (short)0xE134, (short)0xE152, (short)0xE134, (short)0xE152, (short)0xE16E, (short)0xE1A1, (short)0xE152, (short)0xE16E,
    (short)0xE16E, (short)0xE152, (short)0xE16E, (short)0xE152, (short)0xE16E, (short)0xE152, (short)0xE134, (short)0xE1CF,
    (short)0xE0F1, (short)0xE188, (short)0xE152, (short)0xE152, (short)0xE152, (short)0xE16E, (short)0xE134, (short)0xE188,
    (short)0xE16E, (short)0xE152, (short)0xE134, (short)0xE188, (short)0xE152, (short)0xE16E, (short)0xE16E, (short)0xE16E,
    (short)0xE114, (short)0xE16E, (short)0xE152, (short)0xE188, (short)0xE188, (short)0xE188, (short)0xE152, (short)0xE152,
    (short)0xE1B8, (short)0xE1A1, (short)0xE1A1, (short)0xE152, (short)0xE134, (short)0xE16E, (short)0xE1A1, (short)0xE16E,
    (short)0xE16E, (short)0xE152, (short)0xE188, (short)0xE16E, (short)0xE16E, (short)0xE152, (short)0xE16E, (short)0xE152,
    (short)0xE152, (short)0xE16E, (short)0xE188, (short)0xE16E, (short)0xE16E, (short)0xE134, (short)0xE1A1, (short)0xE16E,
    (short)0xE16E, (short)0xE152, (short)0xE188, (short)0xE16E, (short)0xE1A1, (short)0xE16E, (short)0xE16E, (short)0xE188,
    (short)0xE152, (short)0xE152, (short)0xE16E, (short)0xE16E, (short)0xE16E, (short)0xE188, (short)0xE16E, (short)0xE152,
    (short)0xE114, (short)0xE134, (short)0xE16E, (short)0xE152, (short)0xE152, (short)0xE188, (short)0xE152, (short)0xE188,
    (short)0xE16E, (short)0xE114, (short)0xE0F1, (short)0xE16E, (short)0xE114, (short)0xE16E, (short)0xE16E, (short)0xE152,
    (short)0xE152, (short)0xE134, (short)0xE152, (short)0xE16E, (short)0xE16E, (short)0xE134, (short)0xE16E, (short)0xE134,
    (short)0xE16E, (short)0xE16E, (short)0xE16E, (short)0xE152, (short)0xE152, (short)0xE188, (short)0xE16E, (short)0xE134,
    (short)0xE188, (short)0xE188, (short)0xE114, (short)0xE16E, (short)0xE134, (short)0xE1B8, (short)0xE16E, (short)0xE114,
    (short)0xE152, (short)0xE152, (short)0xE1A1, (short)0xE188, (short)0xE16E, (short)0xE16E, (short)0xE152, (short)0xE134,
    (short)0xE114, (short)0xE152, (short)0xE188, (short)0xE1A1, (short)0xE134, (short)0xE152, (short)0xE1A1, (short)0xE152,
    (short)0xE1A1, (short)0xE0F1, (short)0xE16E, (short)0xE134, (short)0xE16E, (short)0xE152, (short)0xE16E, (short)0xE16E,
    (short)0xE188, (short)0xE134, (short)0xE188, (short)0xE134, (short)0xE114, (short)0xE16E, (short)0xE152, (short)0xE134,
    (short)0xE152, (short)0xE188, (short)0xE114, (short)0xE16E, (short)0xE16E, (short)0xE16E, (short)0xE152, (short)0xE152,
    (short)0xE188, (short)0xE152, (short)0xE1B8, (short)0xE114, (short)0xE1B8, (short)0xE16E, (short)0xE1B8, (short)0xE0A2,
    (short)0xE16E, (short)0xE16E, (short)0xE152, (short)0xE16E, (short)0xE152, (short)0xE152, (short)0xE134, (short)0xE152,
    (short)0xE1A1, (short)0xE152, (short)0xE1A1, (short)0xE1A1, (short)0xE134, (short)0xE152, (short)0xE134, (short)0xE134,
    (short)0xE188, (short)0xE188, (short)0xE188, (short)0xE188, (short)0xE1A1, (short)0xE16E, (short)0xE114, (short)0xE134,
    (short)0xE16E, (short)0xE16E, (short)0xE16E, (short)0xE16E, (short)0xE16E, (short)0xE188, (short)0xE188, (short)0xE16E,
    (short)0xE1A1, (short)0xE16E, (short)0xE16E, (short)0xE134, (short)0xE134, (short)0xE152, (short)0xE16E, (short)0xE188,
    (short)0xE152, (short)0xE16E, (short)0xE134, (short)0xE188, (short)0xE152, (short)0xE16E, (short)0xE152, (short)0xE188,
    (short)0xE1B8, (short)0xE152, (short)0xE152, (short)0xE188, (short)0xE152, (short)0xE152, (short)0xE16E, (short)0xE188,
    (short)0xE188, (short)0xE134, (short)0xE188, (short)0xE16E, (short)0xE16E, (short)0xE16E, (short)0xE16E, (short)0xE134,
    (short)0xE16E, (short)0xE188, (short)0xE188, (short)0xE134, (short)0xE152, (short)0xE188, (short)0xE134, (short)0xE134,
    (short)0xE134, (short)0xE152, (short)0xE152, (short)0xE188, (short)0xE188, (short)0xE16E, (short)0xE1B8, (short)0xE152,
    (short)0xE152, (short)0xE16E, (short)0xE16E, (short)0xE16E, (short)0xE188, (short)0xE16E, (short)0xE16E, (short)0xE134,
    (short)0xE1B8, (short)0xE16E, (short)0xE152, (short)0xE134, (short)0xE0F1, (short)0xE114, (short)0xE134, (short)0xE1A1,
    (short)0xE114, (short)0xE16E, (short)0xE188, (short)0xE114, (short)0xE188, (short)0xE134, (short)0xE16E, (short)0xE152,
    (short)0xE188, (short)0xE16E, (short)0xE134, (short)0xE152, (short)0xE134, (short)0xE188, (short)0xE1A1, (short)0xE188,
    (short)0xE188, (short)0xE134, (short)0xE152, (short)0xE16E, (short)0xE1B8, (short)0xE152, (short)0xE1B8, (short)0xE188,
    (short)0xE1A1, (short)0xE1B8, (short)0xE1A1, (short)0xE152, (short)0xE152, (short)0xE152, (short)0xE152, (short)0xE16E,
    (short)0xE134, (short)0xE152, (short)0xE152, (short)0xE188, (short)0xE188, (short)0xE16E, (short)0xE1A1, (short)0xE188,
    (short)0xE152, (short)0xE188, (short)0xE152, (short)0xE134, (short)0xE188, (short)0xE16E, (short)0xE114, (short)0xE134,
    (short)0xE188, (short)0xE1A1, (short)0xE16E, (short)0xE134, (short)0xE188, (short)0xE16E, (short)0xE1A1, (short)0xE16E,
    (short)0xE1B8, (short)0xE188, (short)0xE152, (short)0xE16E, (short)0xE152, (short)0xE188, (short)0xE134, (short)0xE0F1,
    (short)0xE16E, (short)0xE152, (short)0xE188, (short)0xE188, (short)0xE134, (short)0xE16E, (short)0xE1A1, (short)0xE1A1,
    (short)0xE1A1, (short)0xE188, (short)0xE188, (short)0xE1A1, (short)0xE16E, (short)0xE134, (short)0xE152, (short)0xE16E,
    (short)0xE188, (short)0xE270, (short)0xE2E5, (short)0xE3FB, (short)0xE5AE, (short)0xE65E, (short)0xE7F1, (short)0xEA32,
    (short)0xEACF, (short)0xECCD, (short)0xED1B, (short)0xED19, (short)0xEEE3, (short)0xF092, (short)0xF1A3, (short)0xF2E5,
    (short)0xF40F, (short)0xF4BA, (short)0xF579, (short)0xF5FB, (short)0xF627, (short)0xF685, (short)0xF675, (short)0xF6D5,
    (short)0xF6A5, (short)0xF6BA, (short)0xF6C5, (short)0xF6C0, (short)0xF6E1, (short)0xF6A1, (short)0xF6F6, (short)0xF6E7,
    (short)0xF6B2, (short)0xF65E, (short)0xF6F2, (short)0xF6A6, (short)0xF6AA, (short)0xF6D8, (short)0xF691, (short)0xF6B5,
    (short)0xF68B, (short)0xF6DD, (short)0xF673, (short)0xF6EC, (short)0xF6D1, (short)0xF704, (short)0xF6D4, (short)0xF699,
    (short)0xF6DF, (short)0xF6B3, (short)0xF6F4, (short)0xF6DC, (short)0xF6B3, (short)0xF6DE, (short)0xF6DA, (short)0xF6BB,
    (short)0xF6D6, (short)0xF6F1, (short)0xF691, (short)0xF69A, (short)0xF6F5, (short)0xF6E7, (short)0xF6AB, (short)0xF6DD,
    (short)0xF6E5, (short)0xF6E9, (short)0xF6F4, (short)0xF6CD, (short)0xF6E1, (short)0xF703, (short)0xF670, (short)0xF6D6,
    (short)0xF6C6, (short)0xF711, (short)0xF6B2, (short)0xF68B, (short)0xF6FE, (short)0xF705, (short)0xF6C0, (short)0xF6FB,
    (short)0xF6F3, (short)0xF6D4, (short)0xF6FC, (short)0xF68B, (short)0xF6CA, (short)0xF6ED, (short)0xF670, (short)0xF6EC,
    (short)0xF6CA, (short)0xF6AA, (short)0xF6CD, (short)0xF6D6, (short)0xF6B2, (short)0xF720, (short)0xF6E1, (short)0xF697,
    (short)0xF6C8, (short)0xF6AF, (short)0xF673, (short)0xF6F8, (short)0xF6E9, (short)0xF711, (short)0xF71A, (short)0xF70D,
    (short)0xF6EF, (short)0xF6B5, (short)0xF6BE, (short)0xF681, (short)0xF6B9, (short)0xF696, (short)0xF695, (short)0xF6B3,
    (short)0xF6EA, (short)0xF6B2, (short)0xF6FE, (short)0xF707, (short)0xF6F6, (short)0xF6E6, (short)0xF709, (short)0xF682,
    (short)0xF6E6, (short)0xF708, (short)0xF70E, (short)0xF6F4, (short)0xF6F3, (short)0xF6D0, (short)0xF701, (short)0xF706,
    (short)0xF6BE, (short)0xF6D4, (short)0xF701, (short)0xF710, (short)0xF706, (short)0xF71D, (short)0xF72E, (short)0xF6DA,
    (short)0xF6C1, (short)0xF6FB, (short)0xF72B, (short)0xF6D6, (short)0xF6D4, (short)0xF71D, (short)0xF71F, (short)0xF6F0,
    (short)0xF6AE, (short)0xF707, (short)0xF6F3, (short)0xF6D7, (short)0xF718, (short)0xF705, (short)0xF6DB, (short)0xF74E,
    (short)0xF6D8, (short)0xF733, (short)0xF71F, (short)0xF715, (short)0xF6FC, (short)0xF6D4, (short)0xF6FB, (short)0xF723,
    (short)0xF724, (short)0xF6D4, (short)0xF703, (short)0xF72D, (short)0xF6E3, (short)0xF71F, (short)0xF6EC, (short)0xF718,
    (short)0xF765, (short)0xF6E2, (short)0xF6F6, (short)0xF725, (short)0xF765, (short)0xF6E3, (short)0xF6F0, (short)0xF6F1,
    (short)0xF732, (short)0xF710, (short)0xF73D, (short)0xF6E9, (short)0xF731, (short)0xF71F, (short)0xF72E, (short)0xF729,
    (short)0xF74A, (short)0xF705, (short)0xF733, (short)0xF744, (short)0xF718, (short)0xF714, (short)0xF74A, (short)0xF73C,
    (short)0xF71A, (short)0xF72E, (short)0xF6CC, (short)0xF6ED, (short)0xF6B4, (short)0xF614, (short)0xF5DE, (short)0xF578,
    (short)0xF4C3, (short)0xF400, (short)0xF318, (short)0xF1C8, (short)0xF082, (short)0xEF28, (short)0xED4D, (short)0xEB19,
    (short)0xEB7B, (short)0xE9E1, (short)0xE9CC, (short)0xE7BF, (short)0xE56E, (short)0xE4D2, (short)0xE36E, (short)0xE270,
    (short)0xE1B8, (short)0xE188, (short)0xE16E, (short)0xE188, (short)0xE188, (short)0xE152, (short)0xE16E, (short)0xE152,
    (short)0xE16E, (short)0xE188, (short)0xE152, (short)0xE152, (short)0xE134, (short)0xE134, (short)0xE16E, (short)0xE16E,
    (short)0xE114, (short)0xE16E, (short)0xE16E, (short)0xE152, (short)0xE134, (short)0xE134, (short)0xE134, (short)0xE1A1,
    (short)0xE16E, (short)0xE0F1, (short)0xE114, (short)0xE188, (short)0xE188, (short)0xE188, (short)0xE16E, (short)0xE152,
    (short)0xE152, (short)0xE152, (short)0xE16E, (short)0xE134, (short)0xE134, (short)0xE134, (short)0xE16E, (short)0xE16E,
    (short)0xE152, (short)0xE16E, (short)0xE16E, (short)0xE152, (short)0xE152, (short)0xE114, (short)0xE1B8, (short)0xE134,
    (short)0xE152, (short)0xE16E, (short)0xE188, (short)0xE188, (short)0xE16E, (short)0xE134, (short)0xE188, (short)0xE134,
    (short)0xE134, (short)0xE16E, (short)0xE152, (short)0xE188, (short)0xE1A1, (short)0xE152, (short)0xE134, (short)0xE16E,
    (short)0xE134, (short)0xE152, (short)0xE152, (short)0xE134, (short)0xE16E, (short)0xE152, (short)0xE152, (short)0xE16E,
    (short)0xE134, (short)0xE16E, (short)0xE134, (short)0xE114, (short)0xE188, (short)0xE188, (short)0xE16E, (short)0xE152,
    (short)0xE16E, (short)0xE152, (short)0xE152, (short)0xE188, (short)0xE188, (short)0xE1A1, (short)0xE16E, (short)0xE152,
    (short)0xE188, (short)0xE1A1, (short)0xE188, (short)0xE16E, (short)0xE16E, (short)0xE114, (short)0xE16E, (short)0xE134,
    (short)0xE134, (short)0xE1A1, (short)0xE134, (short)0xE134, (short)0xE152, (short)0xE152, (short)0xE152, (short)0xE134,
    (short)0xE16E, (short)0xE16E, (short)0xE16E, (short)0xE134, (short)0xE152, (short)0xE188, (short)0xE134, (short)0xE1B8,
    (short)0xE16E, (short)0xE152, (short)0xE134, (short)0xE152, (short)0xE114, (short)0xE16E, (short)0xE134, (short)0xE134,
    (short)0xE152, (short)0xE152, (short)0xE152, (short)0xE134, (short)0xE1B8, (short)0xE16E, (short)0xE16E, (short)0xE1B8,
    (short)0xE152, (short)0xE114, (short)0xE188, (short)0xE16E, (short)0xE152, (short)0xE114, (short)0xE16E, (short)0xE188,
    (short)0xE152, (short)0xE188, (short)0xE152, (short)0xE134, (short)0xE188, (short)0xE134, (short)0xE16E, (short)0xE1A1,
    (short)0xE134, (short)0xE16E, (short)0xE114, (short)0xE16E, (short)0xE134, (short)0xE134, (short)0xE16E, (short)0xE152,
    (short)0xE134, (short)0xE1B8, (short)0xE134, (short)0xE152, (short)0xE16E, (short)0xE188, (short)0xE16E, (short)0xE1A1,
    (short)0xE188, (short)0xE134, (short)0xE114, (short)0xE134, (short)0xE1A1, (short)0xE152, (short)0xE188, (short)0xE134,
    (short)0xE188, (short)0xE16E, (short)0xE134, (short)0xE152, (short)0xE16E, (short)0xE16E, (short)0xE16E, (short)0xE152,
    (short)0xE152, (short)0xE152, (short)0xE152, (short)0xE152, (short)0xE16E, (short)0xE188, (short)0xE134, (short)0xE134,
    (short)0xE16E, (short)0xE152, (short)0xE16E, (short)0xE152, (short)0xE134, (short)0xE134, (short)0xE152, (short)0xE114,
    (short)0xE134, (short)0xE188, (short)0xE16E, (short)0xE188, (short)0xE16E, (short)0xE152, (short)0xE16E, (short)0xE188,
    (short)0xE16E, (short)0xE134, (short)0xE16E, (short)0xE152, (short)0xE16E, (short)0xE188, (short)0xE0F1, (short)0xE16E,
    (short)0xE188, (short)0xE1A1, (short)0xE152, (short)0xE16E, (short)0xE188, (short)0xE134, (short)0xE1A1, (short)0xE16E,
    (short)0xE152, (short)0xE16E, (short)0xE0F1, (short)0xE152, (short)0xE152, (short)0xE16E, (short)0xE16E, (short)0xE16E,
    (short)0xE152, (short)0xE188, (short)0xE16E, (short)0xE16E, (short)0xE152, (short)0xE16E, (short)0xE152, (short)0xE16E,
    (short)0xE188, (short)0xE134, (short)0xE152, (short)0xE152, (short)0xE1A1, (short)0xE134, (short)0xE16E, (short)0xE152,
    (short)0xE114, (short)0xE152, (short)0xE134, (short)0xE152, (short)0xE1A1, (short)0xE152, (short)0xE152, (short)0xE1A1,
    (short)0xE16E, (short)0xE1B8, (short)0xE16E, (short)0xE16E, (short)0xE1A1, (short)0xE152, (short)0xE188, (short)0xE134,
    (short)0xE16E, (short)0xE152, (short)0xE1A1, (short)0xE152, (short)0xE188, (short)0xE152, (short)0xE152, (short)0xE134,
    (short)0xE16E, (short)0xE152, (short)0xE114, (short)0xE152, (short)0xE1A1, (short)0xE16E, (short)0xE152, (short)0xE134,
    (short)0xE1A1, (short)0xE134, (short)0xE152, (short)0xE134, (short)0xE16E, (short)0xE1A1, (short)0xE152, (short)0xE152,
    (short)0xE16E, (short)0xE188, (short)0xE152, (short)0xE134, (short)0xE134, (short)0xE114, (short)0xE16E, (short)0xE1A1,
    (short)0xE16E, (short)0xE134, (short)0xE188, (short)0xE16E, (short)0xE16E, (short)0xE134, (short)0xE152, (short)0xE16E,
    (short)0xE16E, (short)0xE134, (short)0xE134, (short)0xE188, (short)0xE152, (short)0xE188, (short)0xE16E, (short)0xE152,
    (short)0xE188, (short)0xE152, (short)0xE134, (short)0xE152, (short)0xE16E, (short)0xE152, (short)0xE16E, (short)0xE152,
    (short)0xE134, (short)0xE114, (short)0xE16E, (short)0xE16E, (short)0xE152, (short)0xE134, (short)0xE16E, (short)0xE16E,
    (short)0xE134, (short)0xE16E, (short)0xE152, (short)0xE152, (short)0xE114, (short)0xE188, (short)0xE16E, (short)0xE152,
    (short)0xE16E, (short)0xE134, (short)0xE134, (short)0xE152, (short)0xE16E, (short)0xE134, (short)0xE152, (short)0xE16E,
    (short)0xE1A1, (short)0xE1A1, (short)0xE114, (short)0xE16E, (short)0xE16E, (short)0xE188, (short)0xE134, (short)0xE1A1,
    (short)0xE16E, (short)0xE152, (short)0xE152, (short)0xE152, (short)0xE134, (short)0xE152, (short)0xE188, (short)0xE152,
    (short)0xE152, (short)0xE1A1, (short)0xE188, (short)0xE152, (short)0xE152, (short)0xE152, (short)0xE1A1, (short)0xE188,
    (short)0xE16E, (short)0xE134, (short)0xE16E, (short)0xE152, (short)0xE134, (short)0xE16E, (short)0xE152, (short)0xE152,
    (short)0xE1A1, (short)0xE152, (short)0xE16E, (short)0xE188, (short)0xE16E, (short)0xE16E, (short)0xE16E, (short)0xE152,
    (short)0xE188, (short)0xE152, (short)0xE134, (short)0xE188, (short)0xE16E, (short)0xE114, (short)0xE188, (short)0xE114,
    (short)0xE134, (short)0xE188, (short)0xE134, (short)0xE16E, (short)0xE188, (short)0xE188, (short)0xE1A1, (short)0xE1A1,
    (short)0xE152, (short)0xE114, (short)0xE152, (short)0xE16E, (short)0xE16E, (short)0xE152, (short)0xE134, (short)0xE152
  };
  int len  = 0;
  short swap16;
	struct psaStruct psa;
  psa.psa_chan_offset = 0x0000 ;
  swap16 = swap2( psa.psa_chan_offset);
  memcpy((void*)&buf[len], (void *)&swap16, 2);
  len+=2;
  psa.psa_papr = 0x0000;
  swap16 = swap2( psa.psa_papr);
  memcpy((void*)&buf[len], (void *)&swap16, 2);
  len+=2;
  psa.psa_chan_pwr = 0xB9FF;
  swap16 = swap2( psa.psa_chan_pwr);
  memcpy((void*)&buf[len], (void *)&swap16, 2);
  len+=2;
  for(int i = 0; i<1024; i++){
    psa.psa_data[i] = test_psa_data[i];
    swap16 = swap2((unsigned short)psa.psa_data[i]);
    memcpy((void *)&buf[len], (void *)&swap16, 2);
    len += 2;
  }
  return len;
}
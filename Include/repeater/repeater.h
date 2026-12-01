/*
 * AD3T Repeater structures - base header generated from
 * eng_AD3T Protocol_v0_0_1_261007.docx, Version 0.0.1.
 *
 * LMT response payload fields are represented as byte arrays/scalars
 * to preserve the exact byte sizes and field order in the protocol.
 * Parse multi-byte values with explicit endian/sign handling; do not
 * assume these C structs can be memcpy-cast directly from a UART frame.
 *
 * The protocol-defined Reserved fields are included. Additional 2^N
 * region padding is intentionally not added because the shared-memory
 * region sizes are to be determined separately.
 */
#ifndef AD3T_REPEATER_STRUCT_H
#define AD3T_REPEATER_STRUCT_H

#include <stdint.h>
#include "stddefs.h"  
#include "config.h"
#include "device.h"

#define MAX_DAU             3
#define MAX_SAU             5
#define MAX_MU              5
#define MAX_RU_PER_MU       16
#define MAX_BAND            4
#define MAX_MNO             4   /* VZW, TMO, AT&T, PVT */
#define MAX_BR              4
#define MAX_SB	            6
#define MAX_SFP	            4

#define BAND0					0    // 700Mhz
#define BAND1					1    // 800Mhz
#define BAND2					2    // 1900Mhz
#define BAND3					3    // 2100Mhz

#define SB0						0
#define SB1						1
#define SB2						2
#define SB3 					3
#define SB4						4
#define SB5						5
/*
 * AD3T Topology Structure
 *
 * This structure represents the physical device topology of the AD3T system.
 * Each array element indicates whether the corresponding device exists.
 *
 * Device hierarchy:
 *
 *   DAU (3 devices)
 *
 *   SAU (5 devices):
 *     - SAU[0]: Primary SAU
 *     - SAU[1] ~ SAU[4]: Secondary SAU 1 ~ 4
 *
 *   MU (5 devices):
 *     - MU[0]: Primary MU
 *     - MU[1] ~ MU[4]: Secondary MU 1 ~ 4
 *
 *   RU (16 devices per MU):
 *     - Each MU manages a group of up to 16 RUs.
 *     - RU[m][n] represents RU index n managed by MU index m.
 *
 * Array element values:
 *     0: Device does not exist.
 *     1: Device exists.
 *
 * Maximum system capacity:
 *     - 3 DAUs
 *     - 5 SAUs
 *     - 5 MUs
 *     - 80 RUs (5 MUs x 16 RUs)
 *
 * Total topology information size: 93 bytes.
 * 3.2.2 Tree Lookup Response
 */
typedef struct
{
    uint8_t dau[MAX_DAU];
    uint8_t sau[MAX_SAU];
    uint8_t mu[MAX_MU];
    uint8_t ru[MAX_MU][MAX_RU_PER_MU];
} ad3t_topology;

/* 3.4.3.1 DAU Status / Control Response (Type: 0x80/0x81) */
typedef struct
{
    /* 1. Repeater Information */
    uint8_t repeater_model_name[10];
    uint8_t repeater_type[10];
    uint8_t repeater_maker[10];
    uint8_t repeater_id[2];
    uint8_t id;
    uint8_t boot_initialization;
    uint8_t is_booted;
    uint8_t serial_number_sn[20];
    uint8_t firmware_version[2];
    uint8_t fpga_version[2];
    int16_t temperature;

    /* 2. DL/UL Power and AGC - Total Power 700M,800M,1.9G,2.1G */
    int16_t dl_input_power[MAX_BAND];
    int16_t dl_alc_level[MAX_BAND];
    int16_t dl_alc_offset[MAX_BAND];
    uint8_t dl_alc_on_off[MAX_BAND];
    int16_t ul_output_power[MAX_BAND];
    uint8_t ul_agc_on_off[MAX_BAND];
    int16_t ul_agc_offset[MAX_BAND];

    /* 3. Amplifier On/Off - 4 System Bands */
    uint8_t dl_amp_on_off[MAX_BAND];
    uint8_t ul_amp_on_off[MAX_BAND];

    /* 4. DL ATT - 4 System Bands */
    uint16_t dl_att[MAX_BAND];

    /*
     * 5. UL ATT
     * System uses 4 Bands: 700M, 800M, 1700M and 2100M.
     * Original Protocol defines 5 fields:
     *   UL ATT 700M_B12, UL ATT 700M_B13, 800M, 1700M, 2100M.
     * This structure uses one common 700M field for B12/B13.
     * The additional 2 bytes originally assigned to B13 are reserved.
     * Total size: 10 bytes (4 Bands x 2 bytes + 2 Reserved bytes).
     */
    uint16_t ul_att[MAX_BAND+1];

    /* 6. DL ATT Offset - 4 System Bands */
    uint16_t dl_att_offset[MAX_BAND+1];

    /*
     * 7. UL ATT Offset
     * System uses 4 Bands: 700M, 800M, 1700M and 2100M.
     * Original Protocol defines separate B12 and B13 fields for 700M.
     * This structure uses one common 700M field for B12/B13.
     * The additional 2 bytes originally assigned to B13 are reserved.
     * Total size: 10 bytes (4 Bands x 2 bytes + 2 Reserved bytes).
     */
    uint16_t ul_att_offset[MAX_BAND+1];

    /* 8. AGS Attenuation */
    uint16_t dl_ags_low_att_ags_1_700_800_ags_atten;
    uint16_t dl_ags_high_att_ags_2_ags_1_1900_2100_ags_atten;

    /* 9. UL Output Power and ADC */
    int16_t ul_output_power_lowband;
    int16_t ul_output_power_highband;
    uint16_t ul_800m_adc;
    uint16_t ul_2100m_adc;
    uint16_t dc_det_adc;

    /* 10. Temperature */
    int16_t temp_high;
    int16_t temp_offset;
    uint8_t high_temperature_alarm;

    /* 11. Band Configuration - 4 System Bands */
    uint8_t band_use[MAX_BAND];

    /* 12. DL Temp ATT - 4 System Bands */
    int16_t dl_temp_att[MAX_BAND];

    /*
     * 13. UL Temp ATT
     * System uses 4 Bands: 700M, 800M, 1700M and 2100M.
     * Original Protocol defines separate B12 and B13 fields for 700M.
     * This structure uses one common 700M field for B12/B13.
     * The additional 2 bytes originally assigned to B13 are reserved.
     * Total size: 10 bytes (4 Bands x 2 bytes + 2 Reserved bytes).
     */
    int16_t ul_temp_att[MAX_BAND+1];

    /* 14. Alarm and IR Control */
    uint16_t alarm_duration;
    uint16_t ir_pwm;
    uint8_t ir_sel;
    uint16_t ir_txcount;
    uint16_t ir_rxcount;

    /* 15. LED Status and Test */
    uint8_t led_status[8];
    uint8_t led_test;

    /* 16. Reserved */
    uint16_t dl_input_low_level[MAX_BAND];
    uint8_t dl_input_low_alarm[MAX_BAND];

    uint8_t plmn_fail_alarm;
    uint8_t ask_fail_alarm;
    uint8_t cable_loss_alarm;
    uint8_t dc_low_alarm;

} dau_status_control_t;

/* 3.4.3.2 SAU Status / Control Response (Type: 0x80/0x81) */
typedef struct
{	
    uint8_t repeater_model_name[10];
    uint8_t repeater_type[10];
    uint8_t repeater_maker[10];
    uint8_t repeater_id[2];
    uint8_t mu_id;
    uint8_t boot_initialization;
    uint8_t is_booted;
    uint8_t topology_set;
    uint8_t ags_onoff;
    uint8_t iso_onoff;
    uint8_t topology;
    uint8_t ags;
    uint8_t iso;
    uint8_t ru_install;
    uint8_t pvt_onoff;
    uint8_t serial_number_sn[20];
    uint8_t firmware_version[2];
    uint8_t fpga_version[2];
    
    uint8_t mno_insert[MAX_MNO];
    uint8_t mno_type[MAX_MNO];
    uint8_t mno_en[MAX_MNO];

    uint8_t type_mno[MAX_BAND][MAX_SB];
    uint8_t bw[MAX_MNO][MAX_SB];
    
    int16_t dl_input_power[MAX_BAND][MAX_SB];
    int16_t dl_output_power[MAX_BAND][MAX_SB];
    uint16_t dl_gain[MAX_BAND][MAX_SB];
    uint16_t dl_att1[MAX_BAND][MAX_SB];
    uint16_t dl_att2[MAX_BAND][MAX_SB];
    int16_t dl_alc_level[MAX_BAND][MAX_SB];
    int16_t dl_alc_offset[MAX_BAND][MAX_SB];
    uint8_t dl_alc_on_off[MAX_BAND];
    uint8_t dl_path_on_off[MAX_BAND][MAX_SB];
    uint8_t dl_amp_on_off[MAX_BAND][MAX_SB];
    uint16_t dl_isolation[MAX_BAND][MAX_SB];
    uint8_t ul_agc_on_off[MAX_BAND][MAX_SB];
    int16_t ul_agc_offset[MAX_BAND][MAX_SB];
    int16_t ul_input_power[MAX_BAND][MAX_SB];
    int16_t ul_output_power[MAX_BAND][MAX_SB];
    uint16_t ul_gain[MAX_BAND][MAX_SB];
    uint16_t ul_att[MAX_BAND][MAX_SB];
    int16_t ul_alc_level[MAX_BAND][MAX_SB];
    int16_t ul_alc_offset[MAX_BAND][MAX_SB];
    uint8_t ul_alc_on_off[MAX_BAND];
    uint8_t ul_pam_on_off[MAX_BAND][MAX_SB];
    uint8_t ul_amp_on_off[MAX_BAND][MAX_SB];
    int16_t ul_sleep_level[MAX_BAND];
    uint8_t ul_sleep_onoff[MAX_BAND];
    uint8_t sleep_mode_status[MAX_BAND];
    uint8_t shutdown_on_off[MAX_BAND];

    
    uint8_t band_scan_on_off;
    uint8_t cw_onoff;
    int16_t temp_high;
    
    int16_t dl_input_low_level[MAX_BAND];
    int16_t dl_input_over_level[MAX_BAND];
    int16_t dl_output_over_sd[MAX_BAND];
    int16_t low_isolation_level[MAX_BAND];
    int16_t isolation_sd_level[MAX_BAND];
    int16_t ul_input_over_level[MAX_BAND];
    int16_t ul_output_over_sd_level[MAX_BAND];
    
    uint16_t ru_isolation_value[MAX_RU_PER_MU];
    
    uint8_t sfp_insert[MAX_SFP];
    int16_t pd_power[MAX_SFP];
    int16_t ld_power[MAX_SFP];
    uint8_t total_alarm;
    uint8_t band_use[MAX_BAND];
    
    uint8_t external_1_alarm_type;
    uint8_t external_2_alarm_type;
    uint8_t external_3_alarm_type;
    uint8_t external_4_alarm_type;
    uint8_t external_5_alarm_type;
    
    uint8_t site_name[30];
    uint8_t address[30];
    uint8_t latitude[30];
    uint8_t longitude[30];
    uint8_t install_company[30];
    uint8_t installer_name[30];
    uint8_t phone[30];
    uint8_t email[30];
    uint8_t reserved[10];
    
    uint16_t alarm_duration;
    int16_t temp_offset;
    uint16_t vc_pwm;
    uint16_t mno0_pwm;
    uint8_t mno0_sel;
    uint16_t mno1_pwm;
    uint8_t mno1_sel;
    uint16_t mno2_pwm;
    uint8_t mno2_sel;
    uint16_t ir_pwm;
    
    uint8_t ir_sel;
    uint8_t led_status[7];
    uint8_t led_test;

	uint8_t cable_lost_alarm[4];
	uint8_t ask_fail[4];
	uint8_t rf_low_input[4];
	uint8_t dc_low[4];
	uint8_t sfp_sts[4];
	uint8_t wan_sts;
	uint8_t lan_sts;

    uint8_t reserved_2[3];

    
	/* =========================================================
     * 3.5.3 System Status / Control Response
     * Type: 0xA0 / 0xA1
     * SAU only
     * ========================================================= */

    /* DL/UL Gain and Gain Offset */
    int16_t dl_dnc_gain[MAX_BAND][MAX_SB];
    int16_t dl_dnc_gain_offset[MAX_BAND][MAX_SB];
    int16_t dl_upc_gain[MAX_BAND][MAX_SB];
    int16_t dl_upc_gain_offset[MAX_BAND][MAX_SB];

    int16_t ul_dnc_gain[MAX_BAND][MAX_SB];
    int16_t ul_dnc_gain_offset[MAX_BAND][MAX_SB];
    int16_t ul_upc_gain[MAX_BAND][MAX_SB];
    int16_t ul_upc_gain_offset[MAX_BAND][MAX_SB];

    /* DL Control Parameters */
    int16_t dl_dnc_offset[MAX_BAND][MAX_SB];
    int16_t dl_dnc_attn[MAX_BAND][MAX_SB];
    int16_t dl_dnc_alc[MAX_BAND][MAX_SB];
    int16_t dl_dsp_alc[MAX_BAND][MAX_SB];
    int16_t dl_dsp_ilc[MAX_BAND][MAX_SB];
    int16_t dl_dsp_sys[MAX_BAND][MAX_SB];
    int16_t dl_dsp_ssaw[MAX_BAND][MAX_SB];
    int16_t dl_upc_sys[MAX_BAND][MAX_SB];
    int16_t dl_upc_att[MAX_BAND][MAX_SB];
    int16_t dl_upc_offset[MAX_BAND][MAX_SB];

    /* UL Control Parameters */
    int16_t ul_dnc_offset[MAX_BAND][MAX_SB];
    int16_t ul_dnc_attn[MAX_BAND][MAX_SB];
    int16_t ul_dnc_alc[MAX_BAND][MAX_SB];
    int16_t ul_dsp_alc[MAX_BAND][MAX_SB];
    int16_t ul_dsp_ilc[MAX_BAND][MAX_SB];
    int16_t ul_dsp_sys[MAX_BAND][MAX_SB];
    int16_t ul_dsp_ssaw[MAX_BAND][MAX_SB];
    int16_t ul_upc_sys[MAX_BAND][MAX_SB];

    /* Protocol No. 35: Size = 24 bytes => 32Byte */
    int16_t ul_upc_att[MAX_BAND][MAX_SB];

    int16_t ul_upc_offset[MAX_BAND][MAX_SB];

    /* ALC PAPR */
    int16_t dl_alc_papr[MAX_BAND][MAX_SB];
    int16_t ul_alc_papr[MAX_BAND][MAX_SB];

    /* Xth and System On/Off */
    int16_t xth[MAX_BAND];
    uint8_t ics_on_off[MAX_BAND];
    uint8_t ilc_on_off[MAX_BAND];

    /* System Configuration */
    uint8_t default_on_off;
    uint8_t shipment_on_off;
    uint8_t app_ver_change;
    uint8_t pl_ver_change;

    /* System Control Reserved */
    uint8_t system_reserved[19];

	/* =========================================================
     * ICS Control fields (Protocol 3.6.3 - Type: 0x03)
     *
     * These control values also appear in the ICS Response
     * (Protocol 3.6.3), so each field is declared only once.
     *
     * Matrix dimensions: [MNO][Band]
     * Each signed parameter is stored as 2 raw bytes.
     * Decode signedness, endianness and Value * 100 explicitly.
     * ========================================================= */

    /* DL Control Parameters */
    int16_t ics_dl_att[MAX_BAND][MAX_SB];
    int16_t ics_dl_alc_setpoint[MAX_BAND][MAX_SB];
    int16_t ics_dl_man_gain[MAX_BAND][MAX_SB];
    int16_t ics_dl_ref_gain[MAX_BAND][MAX_SB];
    int16_t ics_dl_user_gain[MAX_BAND][MAX_SB];

    uint8_t ics_dl_ics_on_off[MAX_BAND];
    uint8_t ics_dl_agc_on_off[MAX_BAND];
    uint8_t ics_dl_alc_on_off[MAX_BAND];
    uint8_t ics_dl_ilc_on_off[MAX_BAND];

    /* UL Control Parameters */
    int16_t ics_ul_att[MAX_BAND][MAX_SB];
    int16_t ics_ul_alc_setpoint[MAX_BAND][MAX_SB];
    int16_t ics_ul_main_gain[MAX_BAND][MAX_SB];
    int16_t ics_ul_ref_gain[MAX_BAND][MAX_SB];
    int16_t ics_ul_user_gain[MAX_BAND][MAX_SB];

    uint8_t ics_ul_ics_on_off[MAX_BAND];
    uint8_t ics_ul_agc_on_off[MAX_BAND];
    uint8_t ics_ul_alc_on_off[MAX_BAND];
    uint8_t ics_ul_ilc_on_off[MAX_BAND];

    /* DL Measurement Parameters */
    int16_t ics_dl_adc_rms[MAX_BAND][MAX_SB];
    int16_t ics_dl_adc_peak[MAX_BAND][MAX_SB];
    int16_t ics_dl_ddc_rms[MAX_BAND][MAX_SB];
    int16_t ics_dl_ddc_peak[MAX_BAND][MAX_SB];
    int16_t ics_dl_lms_rms_pwr[MAX_BAND][MAX_SB];
    int16_t ics_dl_lms_peak_pwr[MAX_BAND][MAX_SB];
    int16_t ics_dl_fbk_pwr[MAX_BAND][MAX_SB];
    int16_t ics_dl_att_pwr[MAX_BAND][MAX_SB];
    int16_t ics_dl_duc_pwr[MAX_BAND][MAX_SB];
    int16_t ics_dl_iso[MAX_BAND][MAX_SB];

    /* UL Measurement Parameters */
    int16_t ics_ul_adc_rms[MAX_BAND][MAX_SB];
    int16_t ics_ul_adc_peak[MAX_BAND][MAX_SB];
    int16_t ics_ul_ddc_rms[MAX_BAND][MAX_SB];
    int16_t ics_ul_ddc_peak[MAX_BAND][MAX_SB];
    int16_t ics_ul_lms_rms_pwr[MAX_BAND][MAX_SB];
    int16_t ics_ul_lms_peak_pwr[MAX_BAND][MAX_SB];
    int16_t ics_ul_fbk_pwr[MAX_BAND][MAX_SB];
    int16_t ics_ul_att_pwr[MAX_BAND][MAX_SB];
    int16_t ics_ul_duc_pwr[MAX_BAND][MAX_SB];
    int16_t ics_ul_iso[MAX_BAND][MAX_SB];

	/* =========================================================
     * 3.7 Alarm View / Control
     * SAU only: Alarm Control Request (0xCB) / Alarm Response (0xCC)
     * Control Variable Masks and Reserved Header are not stored.
     * ========================================================= */

    /* 3.7.3 Alarm Status (Response only) */
    uint8_t pvt_dc_mon_alarm;
    uint8_t mno0_dc_mon_alarm;
    uint8_t mno1_dc_mon_alarm;
    uint8_t mno2_dc_mon_alarm;
    uint8_t dl_input_low_alarm[MAX_BAND];
    uint8_t dl_input_over_alarm[MAX_BAND];
    uint8_t dl_output_over_sd_alarm[MAX_BAND];
    uint8_t low_isolation_alarm[MAX_BAND];
    uint8_t isolation_sd_alarm[MAX_BAND];
    uint8_t ul_input_over_alarm[MAX_BAND];
    uint8_t ul_output_over_sd_alarm[MAX_BAND];
    uint8_t high_temperature_alarm;
    uint8_t external_1_alarm;
    uint8_t external_2_alarm;
    uint8_t external_3_alarm;
    uint8_t external_4_alarm;
    uint8_t external_5_alarm;
    uint8_t power_off_alarm;
    uint8_t psu_alarm;
    uint8_t ru_low_isolation_alarm;
    uint8_t pd_alarm[MAX_SFP];
    uint8_t ld_alarm[MAX_SFP];
    uint8_t pd_lower_alarm[MAX_SFP];
    uint8_t ld_lower_alarm[MAX_SFP];
    
    uint8_t sau_secondary_link_fail[MAX_SAU-1];
    
    uint8_t mno_link_fail[MAX_MNO];  //4:pvt_link_fail
    uint8_t mu_link_fail;
    uint8_t ru_link_fail;
    uint8_t ru_isolation_alarm[MAX_RU_PER_MU];

    /* 3.7.2 Request / 3.7.3 Response: Alarm Mask */
    uint8_t pvt_dc_mon_alarm_mask;
    uint8_t mno0_dc_mon_alarm_mask;
    uint8_t mno1_dc_mon_alarm_mask;
    uint8_t mno2_dc_mon_alarm_mask;
    uint8_t dl_input_low_alarm_mask[MAX_BAND];
    uint8_t dl_input_over_alarm_mask[MAX_BAND];
    uint8_t dl_output_over_sd_alarm_mask[MAX_BAND];
    uint8_t low_isolation_alarm_mask[MAX_BAND];
    uint8_t isolation_sd_alarm_mask[MAX_BAND];
    uint8_t ul_input_over_alarm_mask[MAX_BAND];
    uint8_t ul_output_over_sd_alarm_mask[MAX_BAND];
    uint8_t high_temperature_alarm_mask;
    uint8_t external_1_alarm_mask;
    uint8_t external_2_alarm_mask;
    uint8_t external_3_alarm_mask;
    uint8_t external_4_alarm_mask;
    uint8_t external_5_alarm_mask;
    uint8_t power_off_alarm_mask;
    uint8_t psu_alarm_mask;
    uint8_t ru_low_isolation_alarm_mask;
    uint8_t pd_alarm_mask[MAX_SFP];
    uint8_t ld_alarm_mask[MAX_SFP];
    uint8_t pd_lower_mask[MAX_SFP];
    uint8_t ld_lower_mask[MAX_SFP];
    uint8_t sau_secondary_link_fail_mask[MAX_SAU-1];
    uint8_t mno_link_fail_mask[MAX_MNO]; //4:pvt_link_fail

    uint8_t mu_link_fail_mask;
    uint8_t ru_link_fail_mask;
    uint8_t ru_isolation_alarm_mask[MAX_RU_PER_MU];

    /* 3.7.2 Request / 3.7.3 Response: Alarm Dummy */
    uint8_t pvt_dc_mon_alarm_dummy;
    uint8_t mno0_dc_mon_alarm_dummy;
    uint8_t mno1_dc_mon_alarm_dummy;
    uint8_t mno2_dc_mon_alarm_dummy;
    uint8_t dl_input_low_alarm_dummy[MAX_BAND];
    uint8_t dl_input_over_alarm_dummy[MAX_BAND];
    uint8_t dl_output_over_sd_alarm_dummy[MAX_BAND];
    uint8_t low_isolation_alarm_dummy[MAX_BAND];
    uint8_t isolation_sd_alarm_dummy[MAX_BAND];
    uint8_t ul_input_over_alarm_dummy[MAX_BAND];
    uint8_t ul_output_over_sd_alarm_dummy[MAX_BAND];
    uint8_t high_temperature_alarm_dummy;
    uint8_t external_1_alarm_dummy;
    uint8_t external_2_alarm_dummy;
    uint8_t external_3_alarm_dummy;
    uint8_t external_4_alarm_dummy;
    uint8_t external_5_alarm_dummy;
    uint8_t power_off_alarm_dummy;
    uint8_t psu_alarm_dummy;
    uint8_t ru_low_isolation_alarm_dummy;
    uint8_t pd_alarm_dummy[MAX_SFP];
    uint8_t ld_alarm_dummy[MAX_SFP];
    uint8_t pd_lower_dummy[MAX_SFP];
    uint8_t ld_lower_dummy[MAX_SFP];
    uint8_t sau_secondary_link_fail_dummy[MAX_SAU-1];
    uint8_t mno_link_fail_dummy[MAX_MNO]; //4:pvt_link_fail
    uint8_t mu_link_fail_dummy;
    uint8_t ru_link_fail_dummy;
    uint8_t ru_isolation_alarm_dummy[MAX_RU_PER_MU];

    /* =========================================================
    * 3.11 AGS Start / Status
    * SAU - LMT AGS/ISO operation
    * ========================================================= */
	
	uint8_t ags_status;
	uint8_t ags_iso_select[2];
	
	uint8_t dau_progress[MAX_DAU];
	uint8_t br_progress[MAX_BR];
	
	int16_t low_band_dl_output_power;
	int16_t high_band_dl_output_power;

	int16_t low_band_att;
	int16_t high_band_att;

	uint8_t cable_loss_alarm;
	
} sau_status_control_t;


/* 3.4.3.3 MU Status / Control Response (Type: 0x80/0x81) */
typedef struct
{
    uint8_t repeater_model_name[10];
    uint8_t repeater_type[10];
    uint8_t repeater_maker[10];
    uint8_t repeater_id[2];
    uint8_t mu_id;
    uint8_t boot_initialization;
    uint8_t is_booted;
    uint8_t topology_set;
    uint8_t ags_onoff;
    uint8_t iso_onoff;
    uint8_t serial_number_sn[20];
    uint8_t firmware_version[2];
    uint8_t fpga_version[2];
    uint8_t temperature[2];
    uint8_t ru_connection_state[4];
    uint8_t dc_volt[2];
    uint8_t br1_onoff;
    uint8_t br2_onoff;
    uint8_t br3_onoff;
    uint8_t br4_onoff;
    uint8_t number_of_rus;
    uint8_t number_of_br1;
    uint8_t number_of_br2;
    uint8_t number_of_br3;
    uint8_t number_of_br4;
    uint8_t number_of_rus_alarm;
    uint8_t high_temperature_alarm;
    uint8_t br1_pwr_alarm;
    uint8_t br1_pwr_alarm_2;
    uint8_t br1_pwr_alarm_3;
    uint8_t br1_pwr_alarm_4;
    uint8_t ru1_1_link_fail;
    uint8_t ru1_2_link_fail;
    uint8_t ru1_3_link_fail;
    uint8_t ru1_4_link_fail;
    uint8_t ru2_1_link_fail;
    uint8_t ru2_2_link_fail;
    uint8_t ru2_3_link_fail;
    uint8_t ru2_4_link_fail;
    uint8_t ru3_1_link_fail;
    uint8_t ru3_2_link_fail;
    uint8_t ru3_3_link_fail;
    uint8_t ru3_4_link_fail;
    uint8_t ru4_1_link_fail;
    uint8_t ru4_2_link_fail;
    uint8_t ru4_3_link_fail;
    uint8_t ru4_4_link_fail;
    
    uint16_t ru_isolation[MAX_RU_PER_MU];
    uint8_t band_use[MAX_BAND];
    int16_t temp_high;
    int16_t temp_offset;
    uint16_t alarm_duration;
    uint16_t tr_pwm;
    uint8_t tr_sel;
    uint16_t ir_pwm_br1;
    uint16_t ir_pwm_br2;
    uint16_t ir_pwm_br3;
    uint16_t ir_pwm_br4;
    uint8_t ir_sel_br1;
    uint8_t ir_sel_br2;
    uint8_t ir_sel_br3;
    uint8_t ir_sel_br4;
    uint16_t tr_txcount;
    uint16_t tr_rxcount;
    uint16_t ir_br1_txcount;
    uint16_t ir_br1_rxcount;
    uint16_t ir_br2_txcount;
    uint16_t ir_br2_rxcount;
    uint16_t ir_br3_txcount;
    uint16_t ir_br3_rxcount;
    uint16_t ir_br4_txcount;
    uint16_t ir_br4_rxcount;
    uint8_t psu_status;
    uint8_t led_status[20];
    uint8_t led_test;
    uint8_t reserved[20];

    /* 3.10.2 ADC VALUE Response */
    uint16_t dc_det_adc;

} mu_status_control_t;

/* 3.4.3.4 RU Status / Control Response (Type: 0x80/0x81) */
typedef struct
{
    uint8_t repeater_model_name[10];
    uint8_t repeater_type[10];
    uint8_t repeater_maker[10];
    uint8_t repeater_id[2];
    uint8_t ru_id;
    uint8_t boot_initialization;
    uint8_t is_booted;
    uint8_t topology_set;
    uint8_t ags_onoff;
    uint8_t iso_onoff;
    uint8_t serial_number_sn[20];
    uint8_t firmware_version[2];
    uint8_t fpga_version[2];
    
    int16_t temperature;
    int16_t dl_output_power[MAX_BAND];
    int16_t iso_value[MAX_BAND];
    uint8_t dl_amp_onoff[MAX_BAND];
    uint8_t ul_amp_onoff[MAX_BAND];
    uint8_t ags_status;
    int16_t ags_level_lowband;
    int16_t ags_level_highband;
    int16_t dl_output_power_lowband;
    int16_t dl_output_power_highband;
    int16_t dl_output_power_offset_lowband;
    int16_t dl_output_power_offset_highband;
    int16_t dl_ags_att_lowband;
    int16_t dl_ags_att_highband;
    uint8_t distance;
    int16_t dl_att_gain_offset_lowband;
    int16_t ul_att_gain_offset_highband;
    int16_t dl_adc_lowband;
    int16_t dl_adc_highband;
    int16_t dc_det_adc;
    uint8_t ir_link_fail_alarm;
    uint8_t high_temperature_alarm;
    int16_t temp_high;
    int16_t temp_offset;
    uint8_t band_use[MAX_BAND];
    uint16_t alarm_duration;
    uint16_t tr_pwm[2];
    uint8_t tr_sel;
    uint16_t ir_pwm[2];
    uint8_t ir_sel;
    uint8_t led_status;
    uint8_t led_test;
    uint16_t tr_txcount;
    uint16_t tr_rxcount;
    uint16_t ir_txcount;
    uint16_t ir_rxcount;
    uint8_t reserved[12];
} ru_status_control_t;

/* 3.8.3.1 Individual DAU / SAU Band Info Response (Type: 0xCF).
 * Field byte sizes correspond to the [4][6] dimensions in the LMT.
 */
typedef struct
{
    uint8_t mno_carrier[MAX_BAND][MAX_SB];  //[MAX_BAND][MAX_SB]  : 4x6
    uint8_t mno_location[MAX_BAND][MAX_SB];
    uint32_t mcc_mnc[MAX_BAND][MAX_SB];
    uint32_t earfcn[MAX_BAND][MAX_SB];
    uint32_t freq[MAX_BAND][MAX_SB];
    uint32_t rat[MAX_BAND][MAX_SB];
    uint32_t pci[MAX_BAND][MAX_SB];
    uint32_t gnbid_enbid[MAX_BAND][MAX_SB];
    int16_t rsrp[MAX_BAND][MAX_SB];
    int16_t rsrq[MAX_BAND][MAX_SB];
    int16_t snnr[MAX_BAND][MAX_SB];
    uint8_t bw_rbs[MAX_BAND][MAX_SB];
    uint8_t enable[MAX_BAND][MAX_SB];
    uint8_t manual_scan_on_off[MAX_BAND];
    uint8_t lte_progress[MAX_BAND];
    uint8_t nr_progress[MAX_BAND];
    uint8_t scan_mode;
} ad3t_band_info_t;

/* Device-specific structures */

/* SAU: 5 devices */
typedef struct
{
    sau_status_control_t	controls[MAX_SAU];
    ad3t_band_info_t		band_info[MAX_SAU];
} sau_struct;

/* DAU: 3 devices */
typedef struct
{
    dau_status_control_t	controls[MAX_DAU];
    ad3t_band_info_t		band_info[MAX_DAU];
} dau_struct;

/* MU: 5 devices */
typedef struct
{
    mu_status_control_t controls[MAX_MU];

} mu_struct;


/* RU: 16 RUs per MU, 80 RUs total */
typedef struct
{
    ru_status_control_t controls[MAX_MU][MAX_RU_PER_MU];

} ru_struct;

ad3t_topology *getRptDev_Top(void);
dau_struct *getRptDev_Dau(void);
sau_struct *getRptDev_Sau(void);
mu_struct *getRptDev_Mu(void);
ru_struct *getRptDev_Ru(void);

#endif /* AD3T_REPEATER_STRUCT_H */



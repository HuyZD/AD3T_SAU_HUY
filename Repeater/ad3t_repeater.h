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

#define MAX_DAU             3
#define MAX_SAU             5
#define MAX_MU              5
#define MAX_RU_PER_MU       16
#define MAX_BAND            4
#define MAX_MNO             4   /* VZW, TMO, AT&T, PVT */
#define MAX_BR              4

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
    uint8_t serial_number_s_n[20];
    uint8_t firmware_version[2];
    uint8_t fpga_version[2];
    uint8_t temperature[2];

    /* 2. DL/UL Power and AGC - 4 MNOs: VZW, TMO, AT&T, PVT */
    uint8_t dl_input_power[MAX_MNO][2];
    uint8_t dl_alc_level[MAX_MNO][2];
    uint8_t dl_alc_offset[MAX_MNO][2];
    uint8_t dl_alc_on_off[MAX_MNO];
    uint8_t ul_output_power[MAX_MNO][2];
    uint8_t ul_agc_on_off[MAX_MNO];
    uint8_t ul_agc_offset[MAX_MNO][2];

    /* 3. Amplifier On/Off - 4 System Bands */
    uint8_t dl_amp_on_off[MAX_BAND];
    uint8_t ul_amp_on_off[MAX_BAND];

    /* 4. DL ATT - 4 System Bands */
    uint8_t dl_att[MAX_BAND][2];

    /*
     * 5. UL ATT
     * System uses 4 Bands: 700M, 800M, 1700M and 2100M.
     * Original Protocol defines 5 fields:
     *   UL ATT 700M_B12, UL ATT 700M_B13, 800M, 1700M, 2100M.
     * This structure uses one common 700M field for B12/B13.
     * The additional 2 bytes originally assigned to B13 are reserved.
     * Total size: 10 bytes (4 Bands x 2 bytes + 2 Reserved bytes).
     */
    uint8_t ul_att[MAX_BAND][2];
    uint8_t ul_att_reserved[2];

    /* 6. DL ATT Offset - 4 System Bands */
    uint8_t dl_att_offset[MAX_BAND][2];

    /*
     * 7. UL ATT Offset
     * System uses 4 Bands: 700M, 800M, 1700M and 2100M.
     * Original Protocol defines separate B12 and B13 fields for 700M.
     * This structure uses one common 700M field for B12/B13.
     * The additional 2 bytes originally assigned to B13 are reserved.
     * Total size: 10 bytes (4 Bands x 2 bytes + 2 Reserved bytes).
     */
    uint8_t ul_att_offset[MAX_BAND][2];
    uint8_t ul_att_offset_reserved[2];

    /* 8. AGS Attenuation */
    uint8_t dl_ags_low_att_ags_1_700_800_ags_atten[2];
    uint8_t dl_ags_high_att_ags_2_ags_1_1900_2100_ags_atten[2];

    /* 9. UL Output Power and ADC */
    uint8_t ul_output_power_lowband[2];
    uint8_t ul_output_power_highband[2];
    uint8_t ul_800m_adc[2];
    uint8_t ul_2100m_adc[2];
    uint8_t dc_det_adc[2];

    /* 10. Temperature */
    uint8_t temp_high[2];
    uint8_t temp_offset[2];
    uint8_t high_temperature_alarm;

    /* 11. Band Configuration - 4 System Bands */
    uint8_t band_use[MAX_BAND];

    /* 12. DL Temp ATT - 4 System Bands */
    uint8_t dl_temp_att[MAX_BAND][2];

    /*
     * 13. UL Temp ATT
     * System uses 4 Bands: 700M, 800M, 1700M and 2100M.
     * Original Protocol defines separate B12 and B13 fields for 700M.
     * This structure uses one common 700M field for B12/B13.
     * The additional 2 bytes originally assigned to B13 are reserved.
     * Total size: 10 bytes (4 Bands x 2 bytes + 2 Reserved bytes).
     */
    uint8_t ul_temp_att[MAX_BAND][2];
    uint8_t ul_temp_att_reserved[2];

    /* 14. Alarm and IR Control */
    uint8_t alarm_duration[2];
    uint8_t ir_pwm[2];
    uint8_t ir_sel;
    uint8_t ir_txcount[2];
    uint8_t ir_rxcount[2];

    /* 15. LED Status and Test */
    uint8_t led_status[8];
    uint8_t led_test;

    /* 16. Reserved */
    uint8_t reserved[8];

} dau_control_t;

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
    uint8_t serial_number_s_n[20];
    uint8_t firmware_version[2];
    uint8_t fpga_version[2];
    uint8_t mno_insert[4];
    uint8_t mno_type[4];
    uint8_t mno_en;
    uint8_t type_mno[MAX_BAND][4];
    uint8_t bw[MAX_BAND][4];
    uint8_t dl_input_power[MAX_BAND][8];
    uint8_t dl_output_power[MAX_BAND][8];
    uint8_t dl_gain[MAX_BAND][8];
    uint8_t dl_att1[MAX_BAND][8];
    uint8_t dl_att2[MAX_BAND][8];
    uint8_t dl_alc_level[MAX_BAND][8];
    uint8_t dl_alc_offset[MAX_BAND][8];
    uint8_t dl_alc_on_off[MAX_BAND];
    uint8_t dl_path_on_off[MAX_BAND][4];
    uint8_t dl_amp_on_off[MAX_BAND][4];
    uint8_t dl_isolation[MAX_BAND][8];
    uint8_t ul_agc_on_off[MAX_BAND][4];
    uint8_t ul_agc_offset[MAX_BAND][8];
    uint8_t ul_input_power[MAX_BAND][8];
    uint8_t ul_output_power[MAX_BAND][8];
    uint8_t ul_gain[MAX_BAND][8];
    uint8_t ul_att[MAX_BAND][8];
    uint8_t ul_alc_level[MAX_BAND][8];
    uint8_t ul_alc_offset[MAX_BAND][8];
    uint8_t ul_alc_on_off[MAX_BAND];
    uint8_t ul_pam_on_off[MAX_BAND][4];
    uint8_t ul_amp_on_off[MAX_BAND][4];
    uint8_t ul_sleep_level[MAX_BAND][2];
    uint8_t ul_sleep_onoff[MAX_BAND];
    uint8_t sleep_mode_status[MAX_BAND];
    uint8_t shutdown_on_off[MAX_BAND];
    uint8_t band_scan_on_off;
    uint8_t cw_onoff;
    uint8_t temp_high[2];
    uint8_t dl_input_low_level[8];
    uint8_t dl_input_over_level[8];
    uint8_t dl_output_over_sd[8];
    uint8_t low_isolation_level[8];
    uint8_t isolation_sd_level[8];
    uint8_t ul_input_over_level[8];
    uint8_t ul_output_over_sd_level[8];
    uint8_t ru_isolation_value[32];
    uint8_t sfp_insert[4];
    uint8_t pd_power[8];
    uint8_t ld_power[8];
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
    uint8_t alarm_duration[2];
    uint8_t temp_offset[2];
    uint8_t vc_pwm[2];
    uint8_t mno0_pwm[2];
    uint8_t mno0_sel;
    uint8_t mno1_pwm[2];
    uint8_t mno1_sel;
    uint8_t mno2_pwm[2];
    uint8_t mno2_sel;
    uint8_t ir_pwm[2];
    uint8_t ir_sel;
    uint8_t led_status[7];
    uint8_t led_test;
    uint8_t reserved_2[26];

    
    /* =========================================================
     * System Control fields (Protocol 3.5.2 - Type: 0x21)
     *
     * MNO index according to System Protocol:
     *   0 = AT&T
     *   1 = T-Mobile
     *   2 = Verizon
     *   3 = Total
     *
     * Band index:
     *   0 = 700M
     *   1 = 800M
     *   2 = 1700M
     *   3 = 2100M
     *
     * Each gain/offset/attenuation value occupies 2 bytes.
     * ========================================================= */

    /* DL/UL Gain and Gain Offset */
    uint8_t dl_dnc_gain[MAX_MNO][MAX_BAND][2];
    uint8_t dl_dnc_gain_offset[MAX_MNO][MAX_BAND][2];
    uint8_t dl_upc_gain[MAX_MNO][MAX_BAND][2];
    uint8_t dl_upc_gain_offset[MAX_MNO][MAX_BAND][2];

    uint8_t ul_dnc_gain[MAX_MNO][MAX_BAND][2];
    uint8_t ul_dnc_gain_offset[MAX_MNO][MAX_BAND][2];
    uint8_t ul_upc_gain[MAX_MNO][MAX_BAND][2];
    uint8_t ul_upc_gain_offset[MAX_MNO][MAX_BAND][2];

    /* DL Control Parameters */
    uint8_t dl_dnc_offset[MAX_MNO][MAX_BAND][2];
    uint8_t dl_dnc_attn[MAX_MNO][MAX_BAND][2];
    uint8_t dl_dnc_alc[MAX_MNO][MAX_BAND][2];
    uint8_t dl_dsp_alc[MAX_MNO][MAX_BAND][2];
    uint8_t dl_dsp_ilc[MAX_MNO][MAX_BAND][2];
    uint8_t dl_dsp_sys[MAX_MNO][MAX_BAND][2];
    uint8_t dl_dsp_ssaw[MAX_MNO][MAX_BAND][2];
    uint8_t dl_upc_sys[MAX_MNO][MAX_BAND][2];
    uint8_t dl_upc_att[MAX_MNO][MAX_BAND][2];
    uint8_t dl_upc_offset[MAX_MNO][MAX_BAND][2];

    /* UL Control Parameters */
    uint8_t ul_dnc_offset[MAX_MNO][MAX_BAND][2];
    uint8_t ul_dnc_attn[MAX_MNO][MAX_BAND][2];
    uint8_t ul_dnc_alc[MAX_MNO][MAX_BAND][2];
    uint8_t ul_dsp_alc[MAX_MNO][MAX_BAND][2];
    uint8_t ul_dsp_ilc[MAX_MNO][MAX_BAND][2];
    uint8_t ul_dsp_sys[MAX_MNO][MAX_BAND][2];
    uint8_t ul_dsp_ssaw[MAX_MNO][MAX_BAND][2];
    uint8_t ul_upc_sys[MAX_MNO][MAX_BAND][2];

    /* Protocol No. 35: Size = 24 bytes */
    uint8_t ul_upc_att[24];

    uint8_t ul_upc_offset[MAX_MNO][MAX_BAND][2];

    /* ALC PAPR */
    uint8_t dl_alc_papr[MAX_MNO][MAX_BAND][2];
    uint8_t ul_alc_papr[MAX_MNO][MAX_BAND][2];

    /* Xth and System On/Off */
    uint8_t xth[MAX_BAND][2];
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
     * 3.5.3 System Status / Control Response
     * Type: 0xA0 / 0xA1
     * SAU only
     * ========================================================= */

    /* DL Temperature Attenuation */
    uint8_t dl_temp_att[MAX_MNO][MAX_BAND][2];

    /* UL Temperature Attenuation */
    uint8_t ul_temp_att[MAX_MNO][MAX_BAND][2];

    /* System Response Reserved */
    uint8_t system_response_reserved[24];

/* =========================================================
     * ICS Control fields (Protocol 3.6.2 - Type: 0x03)
     *
     * These control values also appear in the ICS Response
     * (Protocol 3.6.3), so each field is declared only once.
     *
     * Matrix dimensions: [MNO][Band]
     * Each signed parameter is stored as 2 raw bytes.
     * Decode signedness, endianness and Value * 100 explicitly.
     * ========================================================= */

    /* DL Control Parameters */
    uint8_t ics_dl_att[MAX_MNO][MAX_BAND][2];
    uint8_t ics_dl_alc_setpoint[MAX_MNO][MAX_BAND][2];
    uint8_t ics_dl_man_gain[MAX_MNO][MAX_BAND][2];
    uint8_t ics_dl_ref_gain[MAX_MNO][MAX_BAND][2];
    uint8_t ics_dl_user_gain[MAX_MNO][MAX_BAND][2];

    uint8_t ics_dl_ics_on_off[MAX_BAND];
    uint8_t ics_dl_agc_on_off[MAX_BAND];
    uint8_t ics_dl_alc_on_off[MAX_BAND];
    uint8_t ics_dl_ilc_on_off[MAX_BAND];

    /* UL Control Parameters */
    uint8_t ics_ul_att[MAX_MNO][MAX_BAND][2];
    uint8_t ics_ul_alc_setpoint[MAX_MNO][MAX_BAND][2];
    uint8_t ics_ul_main_gain[MAX_MNO][MAX_BAND][2];
    uint8_t ics_ul_ref_gain[MAX_MNO][MAX_BAND][2];
    uint8_t ics_ul_user_gain[MAX_MNO][MAX_BAND][2];

    uint8_t ics_ul_ics_on_off[MAX_BAND];
    uint8_t ics_ul_agc_on_off[MAX_BAND];
    uint8_t ics_ul_alc_on_off[MAX_BAND];
    uint8_t ics_ul_ilc_on_off[MAX_BAND];

    /* ICS Control Request Reserved: 32 bytes */
    uint8_t ics_control_reserved[32];

    /* =========================================================
     * ICS Status / Control Response (Protocol 3.6.3)
     * Type: 0x82 / 0x83
     *
     * The 18 control fields above are shared with the Request;
     * they are intentionally NOT declared again here.
     * ========================================================= */

    /* DL Measurement Parameters */
    uint8_t ics_dl_adc_rms[MAX_MNO][MAX_BAND][2];
    uint8_t ics_dl_adc_peak[MAX_MNO][MAX_BAND][2];
    uint8_t ics_dl_ddc_rms[MAX_MNO][MAX_BAND][2];
    uint8_t ics_dl_ddc_peak[MAX_MNO][MAX_BAND][2];
    uint8_t ics_dl_lms_rms_pwr[MAX_MNO][MAX_BAND][2];
    uint8_t ics_dl_lms_peak_pwr[MAX_MNO][MAX_BAND][2];
    uint8_t ics_dl_fbk_pwr[MAX_MNO][MAX_BAND][2];
    uint8_t ics_dl_att_pwr[MAX_MNO][MAX_BAND][2];
    uint8_t ics_dl_duc_pwr[MAX_MNO][MAX_BAND][2];
    uint8_t ics_dl_iso[MAX_MNO][MAX_BAND][2];

    /* UL Measurement Parameters */
    uint8_t ics_ul_adc_rms[MAX_MNO][MAX_BAND][2];
    uint8_t ics_ul_adc_peak[MAX_MNO][MAX_BAND][2];
    uint8_t ics_ul_ddc_rms[MAX_MNO][MAX_BAND][2];
    uint8_t ics_ul_ddc_peak[MAX_MNO][MAX_BAND][2];
    uint8_t ics_ul_lms_rms_pwr[MAX_MNO][MAX_BAND][2];
    uint8_t ics_ul_lms_peak_pwr[MAX_MNO][MAX_BAND][2];
    uint8_t ics_ul_fbk_pwr[MAX_MNO][MAX_BAND][2];
    uint8_t ics_ul_att_pwr[MAX_MNO][MAX_BAND][2];
    uint8_t ics_ul_duc_pwr[MAX_MNO][MAX_BAND][2];
    uint8_t ics_ul_iso[MAX_MNO][MAX_BAND][2];

    /* ICS Response Reserved: 18 bytes */
    uint8_t ics_response_reserved[18];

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
    uint8_t dl_input_low_alarm[4];
    uint8_t dl_input_over_alarm[4];
    uint8_t dl_output_over_sd_alarm[4];
    uint8_t low_isolation_alarm[4];
    uint8_t isolation_sd_alarm[4];
    uint8_t ul_input_over_alarm[4];
    uint8_t ul_output_over_sd_alarm[4];
    uint8_t high_temperature_alarm;
    uint8_t external_1_alarm;
    uint8_t external_2_alarm;
    uint8_t external_3_alarm;
    uint8_t external_4_alarm;
    uint8_t external_5_alarm;
    uint8_t power_off_alarm;
    uint8_t psu_alarm;
    uint8_t ru_low_isolation_alarm;
    uint8_t pd_alarm[4];
    uint8_t ld_alarm[4];
    uint8_t pd_lower_alarm[4];
    uint8_t ld_lower_alarm[4];
    uint8_t sau_secondary_link_fail[4];
    uint8_t mno_link_fail[3];
    uint8_t pvt_link_fail;
    uint8_t mu_link_fail;
    uint8_t ru_link_fail;
    uint8_t ru_isolation_alarm[16];

    /* 3.7.2 Request / 3.7.3 Response: Alarm Mask */
    uint8_t pvt_dc_mon_alarm_mask;
    uint8_t mno0_dc_mon_alarm_mask;
    uint8_t mno1_dc_mon_alarm_mask;
    uint8_t mno2_dc_mon_alarm_mask;
    uint8_t dl_input_low_alarm_mask[4];
    uint8_t dl_input_over_alarm_mask[4];
    uint8_t dl_output_over_sd_alarm_mask[4];
    uint8_t low_isolation_alarm_mask[4];
    uint8_t isolation_sd_alarm_mask[4];
    uint8_t ul_input_over_alarm_mask[4];
    uint8_t ul_output_over_sd_alarm_mask[4];
    uint8_t high_temperature_alarm_mask;
    uint8_t external_1_alarm_mask;
    uint8_t external_2_alarm_mask;
    uint8_t external_3_alarm_mask;
    uint8_t external_4_alarm_mask;
    uint8_t external_5_alarm_mask;
    uint8_t power_off_alarm_mask;
    uint8_t psu_alarm_mask;
    uint8_t ru_low_isolation_alarm_mask;
    uint8_t pd_alarm_mask[4];
    uint8_t ld_alarm_mask[4];
    uint8_t pd_lower_mask[4];
    uint8_t ld_lower_mask[4];
    uint8_t sau_secondary_link_fail_mask[4];
    uint8_t mno_link_fail_mask[3];
    uint8_t pvt_link_fail_mask;
    uint8_t mu_link_fail_mask;
    uint8_t ru_link_fail_mask;
    uint8_t ru_isolation_alarm_mask[16];

    /* 3.7.2 Request / 3.7.3 Response: Alarm Dummy */
    uint8_t pvt_dc_mon_alarm_dummy;
    uint8_t mno0_dc_mon_alarm_dummy;
    uint8_t mno1_dc_mon_alarm_dummy;
    uint8_t mno2_dc_mon_alarm_dummy;
    uint8_t dl_input_low_alarm_dummy[4];
    uint8_t dl_input_over_alarm_dummy[4];
    uint8_t dl_output_over_sd_alarm_dummy[4];
    uint8_t low_isolation_alarm_dummy[4];
    uint8_t isolation_sd_alarm_dummy[4];
    uint8_t ul_input_over_alarm_dummy[4];
    uint8_t ul_output_over_sd_alarm_dummy[4];
    uint8_t high_temperature_alarm_dummy;
    uint8_t external_1_alarm_dummy;
    uint8_t external_2_alarm_dummy;
    uint8_t external_3_alarm_dummy;
    uint8_t external_4_alarm_dummy;
    uint8_t external_5_alarm_dummy;
    uint8_t power_off_alarm_dummy;
    uint8_t psu_alarm_dummy;
    uint8_t ru_low_isolation_alarm_dummy;
    uint8_t pd_alarm_dummy[4];
    uint8_t ld_alarm_dummy[4];
    uint8_t pd_lower_dummy[4];
    uint8_t ld_lower_dummy[4];
    uint8_t sau_secondary_link_fail_dummy[4];
    uint8_t mno_link_fail_dummy[3];
    uint8_t pvt_link_fail_dummy;
    uint8_t mu_link_fail_dummy;
    uint8_t ru_link_fail_dummy;
    uint8_t ru_isolation_alarm_dummy[16];

    /* 3.7.2 Alarm Control Request Reserved / 3.7.3 Response Reserved */
    uint8_t alarm_control_reserved[40];
    uint8_t alarm_response_reserved[41];

    /* 3.8.2 Band Info Control Request (Type: 0xCE).
     * band_scan_on_off is already declared in the Main SAU fields above.
     * These three fields are request payload fields and are not the
     * same as the display strings in ad3t_band_info_t.
     */
    uint8_t mno_location_type[4];
    uint8_t mno_location_select[4][6];
    uint8_t band_control_reserved[10];

    /* 3.10.2 ADC VALUE Response */
    uint8_t ul_det_high_band[2];
    uint8_t ul_det_low_band[2];

    /* =========================================================
    * 3.11 AGS Start / Status
    * SAU - LMT AGS/ISO operation
    * ========================================================= */

    /* 3.11.1 AGS Start Request (Type: 0xAA) */
    uint8_t ags_start_current_band;

    /* 3.11.2 AGS Start Response (Type: 0xAB)
    * Protocol defines 1 byte but does not specify its name/meaning.
    */
    uint8_t ags_start_response_data;

    /* 3.11.3.1 AGS Status Request (Type: 0xAC) */
    uint8_t ags_status_current_band;

    /* 3.11.3.2 AGS Status Response (Type: 0xAD) */
    uint8_t ags_status;
    uint8_t ags_iso_select;

    uint8_t dau_progress[MAX_DAU][2];


    uint8_t br_progress[MAX_BR][4];

    uint8_t low_band_att[2];
    uint8_t high_band_att[2];
    uint8_t low_band_dl_output_power[2];
    uint8_t high_band_dl_output_power[2];
} sau_control_t;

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
    uint8_t serial_number_s_n[20];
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
    uint8_t ru_isolation[32];
    uint8_t band_use[MAX_BAND];
    uint8_t temp_high[2];
    uint8_t temp_offset[2];
    uint8_t alarm_duration[2];
    uint8_t tr_pwm[2];
    uint8_t tr_sel;
    uint8_t ir_pwm_br1[2];
    uint8_t ir_pwm_br2[2];
    uint8_t ir_pwm_br3[2];
    uint8_t ir_pwm_br4[2];
    uint8_t ir_sel_br1;
    uint8_t ir_sel_br2;
    uint8_t ir_sel_br3;
    uint8_t ir_sel_br4;
    uint8_t tr_txcount[2];
    uint8_t tr_rxcount[2];
    uint8_t ir_br1_txcount[2];
    uint8_t ir_br1_rxcount[2];
    uint8_t ir_br2_txcount[2];
    uint8_t ir_br2_rxcount[2];
    uint8_t ir_br3_txcount[2];
    uint8_t ir_br3_rxcount[2];
    uint8_t ir_br4_txcount[2];
    uint8_t ir_br4_rxcount[2];
    uint8_t psu_status;
    uint8_t led_status[20];
    uint8_t led_test;
    uint8_t reserved[20];

    /* 3.10.2 ADC VALUE Response */
    uint8_t dc_det_adc[2];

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
    uint8_t serial_number_s_n[20];
    uint8_t firmware_version[2];
    uint8_t fpga_version[2];
    uint8_t temperature[2];
    uint8_t dl_output_power[MAX_BAND][8];
    uint8_t iso_value[8];
    uint8_t dl_amp_onoff[MAX_BAND];
    uint8_t ul_amp_onoff[MAX_BAND];
    uint8_t ags_status;
    uint8_t ags_level_lowband[2];
    uint8_t ags_level_highband[2];
    uint8_t dl_output_power_lowband[2];
    uint8_t dl_output_power_highband[2];
    uint8_t dl_output_power_offset_lowband[2];
    uint8_t dl_output_power_offset_highband[2];
    uint8_t dl_ags_att_lowband[2];
    uint8_t dl_ags_att_highband[2];
    uint8_t distance;
    uint8_t dl_att_gain_offset_lowband[2];
    uint8_t ul_att_gain_offset_highband[2];
    uint8_t dl_adc_lowband[2];
    uint8_t dl_adc_highband[2];
    uint8_t dc_det_adc[2];
    uint8_t ir_link_fail;
    uint8_t high_temperature_alarm;
    uint8_t temp_high[2];
    uint8_t temp_offset[2];
    uint8_t band_use[MAX_BAND];
    uint8_t alarm_duration[2];
    uint8_t tr_pwm[2];
    uint8_t tr_sel;
    uint8_t ir_pwm[2];
    uint8_t ir_sel;
    uint8_t led_status;
    uint8_t led_test;
    uint8_t tr_txcount[2];
    uint8_t tr_rxcount[2];
    uint8_t ir_txcount[2];
    uint8_t ir_rxcount[2];
    uint8_t reserved[12];
} ru_status_control_t;

/* 3.8.3.1 Individual DAU / SAU Band Info Response (Type: 0xCF).
 * Field byte sizes correspond to the [4][6] dimensions in the LMT.
 */
typedef struct
{
    uint8_t mno_carrier[24];
    uint8_t mno_location[24];
    uint8_t mcc_mnc[96];
    uint8_t earfcn[96];
    uint8_t freq[96];
    uint8_t rat[96];
    uint8_t pci[96];
    uint8_t gnbid_enbid[96];
    uint8_t rsrp[48];
    uint8_t rsrq[48];
    uint8_t snnr[48];
    uint8_t bw_rbs[24];
    uint8_t enable[24];
    uint8_t band_scan_on_off;
    uint8_t reserved[13];
} ad3t_band_info_t;

/* 3.8.3.2 DAU Band Info Response (Type: 0xCF). */
typedef struct
{
    uint8_t mno_carrier[96];
    uint8_t mno_location[96];
    uint8_t mcc_mnc[384];
    uint8_t earfcn[384];
    uint8_t freq[384];
    uint8_t rat[384];
    uint8_t pci[384];
    uint8_t gnbid_enbid[384];
    uint8_t rsrp[192];
    uint8_t rsrq[192];
    uint8_t snnr[192];
    uint8_t bw_rbs[96];
    uint8_t enable[96];
    uint8_t band_scan_on_off;
    uint8_t reserved[15];
} dau_band_info_t;


/* Device-specific structures */
typedef struct
{
    sau_control_t        controls[MAX_SAU];
    ad3t_band_info_t     band_info[MAX_SAU];

} sau_struct;

typedef struct
{
    dau_control_t        controls[MAX_DAU];
    dau_band_info_t      band_info[MAX_DAU];
} dau_struct;


typedef struct
{
    /* System topology */
    ad3t_topology topology;

    /* DAU: 3 devices */
    dau_struct dau;

    /* SAU: 5 devices */
    sau_struct sau;

    /* MU: 5 devices */
    mu_status_control_t mu[MAX_MU];

    /* RU: 16 RUs per MU */
    ru_status_control_t ru[MAX_MU][MAX_RU_PER_MU];

} repeater_struct;

#endif /* AD3T_REPEATER_STRUCT_H */


#Here is an example of openSharedDeviceMem
/*
 * System call to attach shared memory to a process's address space in Linux
 */
void openSharedDeviceMem(void)
{
    void *shmaddr = (void *)0;
    size_t shm_size = sizeof(struct repeater_struct);

    printf("repeater_struct Size : %d \n", (int)shm_size);

    // 1. 먼저 공유 메모리 접근을 시도
    shmid = shmget((key_t)SHMKEY, shm_size, 0666 | IPC_CREAT);

    // 2. 만약 에러가 발생했고, 원인이 사이즈 불일치(EINVAL)라면 기존 메모리 삭제
    if (shmid < 0) {
        if (errno == EINVAL) {
            printf("Size mismatch! Removing existing shared memory...\n");
            
            // 기존 메모리 ID를 가져오기 위해 사이즈 0으로 접근
            int old_shmid = shmget((key_t)SHMKEY, 0, 0);
            if (old_shmid != -1) {
                shmctl(old_shmid, IPC_RMID, NULL); // 기존 메모리 파괴
                // 파괴 후 다시 생성 시도
                shmid = shmget((key_t)SHMKEY, shm_size, 0666 | IPC_CREAT);
            }
        }
    }

    // 3. 최종 체크
    if (shmid < 0) {
        perror("shmget failed");
        exit(1);
    }
    
    shmaddr = shmat(shmid, (void *)0, 0);
    if (shmaddr == (void *)-1) {
        perror("shmat failed");
        exit(-1);
    }
    
    rpt_dev = (struct repeater_struct *)shmaddr;
    printf("Shared memory attached successfully.\n");
}

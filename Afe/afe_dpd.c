#include "afe_dpd.h"
#include <string.h>

#define AFE_DPD_NUM_CHANNELS 4U

static afe77DpdSystemParamsStruct_t afe_dpd_params;

int set_dpd_dpdEn(uint8_t val)
{
    
    afe_dpd_params.dpdEn = val;
    return AFE_RET_OK;
}
int get_dpd_dpdEn(uint8_t *val)
{
    
    *val = afe_dpd_params.dpdEn;
    return AFE_RET_OK;
}
int set_dpd_dpdEstimMode(uint8_t val)
{
    
    afe_dpd_params.dpdEstimMode = val;
    return AFE_RET_OK;
}
int get_dpd_dpdEstimMode(uint8_t *val)
{
    
    *val = afe_dpd_params.dpdEstimMode;
    return AFE_RET_OK;
}
int set_dpd_dpdCaptureTriggerMode(uint8_t val)
{
    
    afe_dpd_params.dpdCaptureTriggerMode = val;
    return AFE_RET_OK;
}
int get_dpd_dpdCaptureTriggerMode(uint8_t *val)
{
    
    *val = afe_dpd_params.dpdCaptureTriggerMode;
    return AFE_RET_OK;
}
int set_dpd_dpdTrackingChannelEn(uint8_t val)
{
    
    afe_dpd_params.dpdTrackingChannelEn = val;
    return AFE_RET_OK;
}
int get_dpd_dpdTrackingChannelEn(uint8_t *val)
{
    
    *val = afe_dpd_params.dpdTrackingChannelEn;
    return AFE_RET_OK;
}
int set_dpd_dpdModelNumber(uint8_t txChNo, uint16_t val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    afe_dpd_params.dpdModelNumber[txChNo] = val;
    return AFE_RET_OK;
}
int get_dpd_dpdModelNumber(uint8_t txChNo, uint16_t *val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    *val = afe_dpd_params.dpdModelNumber[txChNo];
    return AFE_RET_OK;
}
int set_dpd_dpdLoopbackDelayValue(uint8_t txChNo, uint32_t val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    afe_dpd_params.dpdLoopbackDelayValue[txChNo] = val;
    return AFE_RET_OK;
}
int get_dpd_dpdLoopbackDelayValue(uint8_t txChNo, uint32_t *val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    *val = afe_dpd_params.dpdLoopbackDelayValue[txChNo];
    return AFE_RET_OK;
}
int set_dpd_enableTxGainControl(uint8_t val)
{
    
    afe_dpd_params.enableTxGainControl = val;
    return AFE_RET_OK;
}
int get_dpd_enableTxGainControl(uint8_t *val)
{
    
    *val = afe_dpd_params.enableTxGainControl;
    return AFE_RET_OK;
}
int set_dpd_nominalInputPower(uint8_t txChNo, uint32_t val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    afe_dpd_params.nominalInputPower[txChNo] = val;
    return AFE_RET_OK;
}
int get_dpd_nominalInputPower(uint8_t txChNo, uint32_t *val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    *val = afe_dpd_params.nominalInputPower[txChNo];
    return AFE_RET_OK;
}
int set_dpd_fbDigdbfsForRatedPaPower(uint8_t txChNo, uint16_t val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    afe_dpd_params.fbDigdbfsForRatedPaPower[txChNo] = val;
    return AFE_RET_OK;
}
int get_dpd_fbDigdbfsForRatedPaPower(uint8_t txChNo, uint16_t *val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    *val = afe_dpd_params.fbDigdbfsForRatedPaPower[txChNo];
    return AFE_RET_OK;
}
int set_dpd_txDigdbfsForRatedPaPower(uint8_t txChNo, uint16_t val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    afe_dpd_params.txDigdbfsForRatedPaPower[txChNo] = val;
    return AFE_RET_OK;
}
int get_dpd_txDigdbfsForRatedPaPower(uint8_t txChNo, uint16_t *val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    *val = afe_dpd_params.txDigdbfsForRatedPaPower[txChNo];
    return AFE_RET_OK;
}
int set_dpd_dpdEstimInputGainVal(uint8_t txChNo, uint16_t val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    afe_dpd_params.dpdEstimInputGainVal[txChNo] = val;
    return AFE_RET_OK;
}
int get_dpd_dpdEstimInputGainVal(uint8_t txChNo, uint16_t *val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    *val = afe_dpd_params.dpdEstimInputGainVal[txChNo];
    return AFE_RET_OK;
}
int set_dpd_dpdCorrOutputGainVal(uint8_t txChNo, uint16_t val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    afe_dpd_params.dpdCorrOutputGainVal[txChNo] = val;
    return AFE_RET_OK;
}
int get_dpd_dpdCorrOutputGainVal(uint8_t txChNo, uint16_t *val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    *val = afe_dpd_params.dpdCorrOutputGainVal[txChNo];
    return AFE_RET_OK;
}
int set_dpd_txSignalPar(uint8_t txChNo, uint16_t val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    afe_dpd_params.txSignalPar[txChNo] = val;
    return AFE_RET_OK;
}
int get_dpd_txSignalPar(uint8_t txChNo, uint16_t *val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    *val = afe_dpd_params.txSignalPar[txChNo];
    return AFE_RET_OK;
}
int set_dpd_autoDeriveGainParams(uint8_t val)
{
    
    afe_dpd_params.autoDeriveGainParams = val;
    return AFE_RET_OK;
}
int get_dpd_autoDeriveGainParams(uint8_t *val)
{
    
    *val = afe_dpd_params.autoDeriveGainParams;
    return AFE_RET_OK;
}
int set_dpd_paOutputPower(uint8_t txChNo, uint16_t val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    afe_dpd_params.paOutputPower[txChNo] = val;
    return AFE_RET_OK;
}
int get_dpd_paOutputPower(uint8_t txChNo, uint16_t *val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    *val = afe_dpd_params.paOutputPower[txChNo];
    return AFE_RET_OK;
}
int set_dpd_paGainNominal(uint8_t txChNo, uint16_t val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    afe_dpd_params.paGainNominal[txChNo] = val;
    return AFE_RET_OK;
}
int get_dpd_paGainNominal(uint8_t txChNo, uint16_t *val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    *val = afe_dpd_params.paGainNominal[txChNo];
    return AFE_RET_OK;
}
int set_dpd_paGainMin(uint8_t txChNo, uint16_t val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    afe_dpd_params.paGainMin[txChNo] = val;
    return AFE_RET_OK;
}
int get_dpd_paGainMin(uint8_t txChNo, uint16_t *val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    *val = afe_dpd_params.paGainMin[txChNo];
    return AFE_RET_OK;
}
int set_dpd_paGainMax(uint8_t txChNo, uint16_t val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    afe_dpd_params.paGainMax[txChNo] = val;
    return AFE_RET_OK;
}
int get_dpd_paGainMax(uint8_t txChNo, uint16_t *val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    *val = afe_dpd_params.paGainMax[txChNo];
    return AFE_RET_OK;
}
int set_dpd_txMatchingNwGain(uint8_t txChNo, uint16_t val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    afe_dpd_params.txMatchingNwGain[txChNo] = val;
    return AFE_RET_OK;
}
int get_dpd_txMatchingNwGain(uint8_t txChNo, uint16_t *val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    *val = afe_dpd_params.txMatchingNwGain[txChNo];
    return AFE_RET_OK;
}
int set_dpd_txCouplerGain(uint8_t txChNo, uint16_t val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    afe_dpd_params.txCouplerGain[txChNo] = val;
    return AFE_RET_OK;
}
int get_dpd_txCouplerGain(uint8_t txChNo, uint16_t *val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    *val = afe_dpd_params.txCouplerGain[txChNo];
    return AFE_RET_OK;
}
int set_dpd_txAttenuatorGain(uint8_t txChNo, uint16_t val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    afe_dpd_params.txAttenuatorGain[txChNo] = val;
    return AFE_RET_OK;
}
int get_dpd_txAttenuatorGain(uint8_t txChNo, uint16_t *val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    *val = afe_dpd_params.txAttenuatorGain[txChNo];
    return AFE_RET_OK;
}
int set_dpd_fbMatchingNwGain(uint8_t txChNo, uint16_t val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    afe_dpd_params.fbMatchingNwGain[txChNo] = val;
    return AFE_RET_OK;
}
int get_dpd_fbMatchingNwGain(uint8_t txChNo, uint16_t *val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    *val = afe_dpd_params.fbMatchingNwGain[txChNo];
    return AFE_RET_OK;
}
int set_dpd_cfr_mode(uint8_t txChNo, uint8_t val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    afe_dpd_params.cfr_mode[txChNo] = val;
    return AFE_RET_OK;
}
int get_dpd_cfr_mode(uint8_t txChNo, uint8_t *val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    *val = afe_dpd_params.cfr_mode[txChNo];
    return AFE_RET_OK;
}
int set_dpd_cfr_peak_limit(uint8_t txChNo, uint16_t val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    afe_dpd_params.cfr_peak_limit[txChNo] = val;
    return AFE_RET_OK;
}
int get_dpd_cfr_peak_limit(uint8_t txChNo, uint16_t *val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    *val = afe_dpd_params.cfr_peak_limit[txChNo];
    return AFE_RET_OK;
}
int set_dpd_cfr_peak_det_win_len(uint8_t txChNo, uint16_t val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    afe_dpd_params.cfr_peak_det_win_len[txChNo] = val;
    return AFE_RET_OK;
}
int get_dpd_cfr_peak_det_win_len(uint8_t txChNo, uint16_t *val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    *val = afe_dpd_params.cfr_peak_det_win_len[txChNo];
    return AFE_RET_OK;
}
int set_dpd_cfr_peak_min_separation(uint8_t txChNo, uint16_t val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    afe_dpd_params.cfr_peak_min_separation[txChNo] = val;
    return AFE_RET_OK;
}
int get_dpd_cfr_peak_min_separation(uint8_t txChNo, uint16_t *val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    *val = afe_dpd_params.cfr_peak_min_separation[txChNo];
    return AFE_RET_OK;
}
int set_dpd_cfr_pc_waveform_mode(uint8_t val)
{
    
    afe_dpd_params.cfr_pc_waveform_mode = val;
    return AFE_RET_OK;
}
int get_dpd_cfr_pc_waveform_mode(uint8_t *val)
{
    
    *val = afe_dpd_params.cfr_pc_waveform_mode;
    return AFE_RET_OK;
}
int set_dpd_cfr_pc_osr_val_directInput(uint8_t cfrWaveformNo, uint8_t val)
{
    
    if (!(cfrWaveformNo < 2)) return AFE_RET_FAIL;
    afe_dpd_params.cfr_pc_osr_val_directInput[cfrWaveformNo] = val;
    return AFE_RET_OK;
}
int get_dpd_cfr_pc_osr_val_directInput(uint8_t cfrWaveformNo, uint8_t *val)
{
    
    if (!(cfrWaveformNo < 2)) return AFE_RET_FAIL;
    *val = afe_dpd_params.cfr_pc_osr_val_directInput[cfrWaveformNo];
    return AFE_RET_OK;
}
int set_dpd_cfr_pc_waveform_mask(uint8_t val)
{
    
    afe_dpd_params.cfr_pc_waveform_mask = val;
    return AFE_RET_OK;
}
int get_dpd_cfr_pc_waveform_mask(uint8_t *val)
{
    
    *val = afe_dpd_params.cfr_pc_waveform_mask;
    return AFE_RET_OK;
}
int set_dpd_cfr_pc_waveform_sel(uint8_t val)
{
    
    afe_dpd_params.cfr_pc_waveform_sel = val;
    return AFE_RET_OK;
}
int get_dpd_cfr_pc_waveform_sel(uint8_t *val)
{
    
    *val = afe_dpd_params.cfr_pc_waveform_sel;
    return AFE_RET_OK;
}
int set_dpd_cfr_pc_pulse_len(uint8_t cfrWaveformNo, uint16_t val)
{
    
    if (!(cfrWaveformNo < 2)) return AFE_RET_FAIL;
    afe_dpd_params.cfr_pc_pulse_len[cfrWaveformNo] = val;
    return AFE_RET_OK;
}
int get_dpd_cfr_pc_pulse_len(uint8_t cfrWaveformNo, uint16_t *val)
{
    
    if (!(cfrWaveformNo < 2)) return AFE_RET_FAIL;
    *val = afe_dpd_params.cfr_pc_pulse_len[cfrWaveformNo];
    return AFE_RET_OK;
}
int set_dpd_cfr_pc_is_conj_sym_mode(uint8_t cfrWaveformNo, uint8_t val)
{
    
    if (!(cfrWaveformNo < 2)) return AFE_RET_FAIL;
    afe_dpd_params.cfr_pc_is_conj_sym_mode[cfrWaveformNo] = val;
    return AFE_RET_OK;
}
int get_dpd_cfr_pc_is_conj_sym_mode(uint8_t cfrWaveformNo, uint8_t *val)
{
    
    if (!(cfrWaveformNo < 2)) return AFE_RET_FAIL;
    *val = afe_dpd_params.cfr_pc_is_conj_sym_mode[cfrWaveformNo];
    return AFE_RET_OK;
}
int set_dpd_cfr_pc_peak_location(uint8_t cfrWaveformNo, uint16_t val)
{
    
    if (!(cfrWaveformNo < 2)) return AFE_RET_FAIL;
    afe_dpd_params.cfr_pc_peak_location[cfrWaveformNo] = val;
    return AFE_RET_OK;
}
int get_dpd_cfr_pc_peak_location(uint8_t cfrWaveformNo, uint16_t *val)
{
    
    if (!(cfrWaveformNo < 2)) return AFE_RET_FAIL;
    *val = afe_dpd_params.cfr_pc_peak_location[cfrWaveformNo];
    return AFE_RET_OK;
}
int set_dpd_cfr_pc_autoConfig_osrVal(uint8_t txChNo, uint8_t val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    afe_dpd_params.cfr_pc_autoConfig_osrVal[txChNo] = val;
    return AFE_RET_OK;
}
int get_dpd_cfr_pc_autoConfig_osrVal(uint8_t txChNo, uint8_t *val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    *val = afe_dpd_params.cfr_pc_autoConfig_osrVal[txChNo];
    return AFE_RET_OK;
}
int set_dpd_cfr_pc_autoConfig_noOfCarriers(uint8_t txChNo, uint8_t val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    afe_dpd_params.cfr_pc_autoConfig_noOfCarriers[txChNo] = val;
    return AFE_RET_OK;
}
int get_dpd_cfr_pc_autoConfig_noOfCarriers(uint8_t txChNo, uint8_t *val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    *val = afe_dpd_params.cfr_pc_autoConfig_noOfCarriers[txChNo];
    return AFE_RET_OK;
}
int set_dpd_cfr_pc_autoConfig_bandwidthSel(uint8_t txChNo, uint8_t carrierNo, uint8_t val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    if (!(carrierNo < 32)) return AFE_RET_FAIL;
    afe_dpd_params.cfr_pc_autoConfig_bandwidthSel[txChNo][carrierNo] = val;
    return AFE_RET_OK;
}
int get_dpd_cfr_pc_autoConfig_bandwidthSel(uint8_t txChNo, uint8_t carrierNo, uint8_t *val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    if (!(carrierNo < 32)) return AFE_RET_FAIL;
    *val = afe_dpd_params.cfr_pc_autoConfig_bandwidthSel[txChNo][carrierNo];
    return AFE_RET_OK;
}
int set_dpd_cfr_pc_autoConfig_subCarrierSpacing(uint8_t txChNo, uint8_t carrierNo, uint8_t val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    if (!(carrierNo < 32)) return AFE_RET_FAIL;
    afe_dpd_params.cfr_pc_autoConfig_subCarrierSpacing[txChNo][carrierNo] = val;
    return AFE_RET_OK;
}
int get_dpd_cfr_pc_autoConfig_subCarrierSpacing(uint8_t txChNo, uint8_t carrierNo, uint8_t *val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    if (!(carrierNo < 32)) return AFE_RET_FAIL;
    *val = afe_dpd_params.cfr_pc_autoConfig_subCarrierSpacing[txChNo][carrierNo];
    return AFE_RET_OK;
}
int set_dpd_cfr_pc_autoConfig_relPower(uint8_t txChNo, uint8_t carrierNo, uint8_t val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    if (!(carrierNo < 32)) return AFE_RET_FAIL;
    afe_dpd_params.cfr_pc_autoConfig_relPower[txChNo][carrierNo] = val;
    return AFE_RET_OK;
}
int get_dpd_cfr_pc_autoConfig_relPower(uint8_t txChNo, uint8_t carrierNo, uint8_t *val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    if (!(carrierNo < 32)) return AFE_RET_FAIL;
    *val = afe_dpd_params.cfr_pc_autoConfig_relPower[txChNo][carrierNo];
    return AFE_RET_OK;
}
int set_dpd_cfr_pc_autoConfig_centerFreq(uint8_t txChNo, uint8_t carrierNo, uint32_t val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    if (!(carrierNo < 32)) return AFE_RET_FAIL;
    afe_dpd_params.cfr_pc_autoConfig_centerFreq[txChNo][carrierNo] = val;
    return AFE_RET_OK;
}
int get_dpd_cfr_pc_autoConfig_centerFreq(uint8_t txChNo, uint8_t carrierNo, uint32_t *val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    if (!(carrierNo < 32)) return AFE_RET_FAIL;
    *val = afe_dpd_params.cfr_pc_autoConfig_centerFreq[txChNo][carrierNo];
    return AFE_RET_OK;
}
int set_dpd_cfr_wcfr_window_length(uint8_t txChNo, uint16_t val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    afe_dpd_params.cfr_wcfr_window_length[txChNo] = val;
    return AFE_RET_OK;
}
int get_dpd_cfr_wcfr_window_length(uint8_t txChNo, uint16_t *val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    *val = afe_dpd_params.cfr_wcfr_window_length[txChNo];
    return AFE_RET_OK;
}
int set_dpd_cfr_wcfr_window_osr_val(uint8_t txChNo, uint8_t val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    afe_dpd_params.cfr_wcfr_window_osr_val[txChNo] = val;
    return AFE_RET_OK;
}
int get_dpd_cfr_wcfr_window_osr_val(uint8_t txChNo, uint8_t *val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    *val = afe_dpd_params.cfr_wcfr_window_osr_val[txChNo];
    return AFE_RET_OK;
}
int set_dpd_cfr_en_gain_and_sat(uint8_t txChNo, uint8_t val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    afe_dpd_params.cfr_en_gain_and_sat[txChNo] = val;
    return AFE_RET_OK;
}
int get_dpd_cfr_en_gain_and_sat(uint8_t txChNo, uint8_t *val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    *val = afe_dpd_params.cfr_en_gain_and_sat[txChNo];
    return AFE_RET_OK;
}
int set_dpd_cfr_gain_val(uint8_t txChNo, uint16_t val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    afe_dpd_params.cfr_gain_val[txChNo] = val;
    return AFE_RET_OK;
}
int get_dpd_cfr_gain_val(uint8_t txChNo, uint16_t *val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    *val = afe_dpd_params.cfr_gain_val[txChNo];
    return AFE_RET_OK;
}
int set_dpd_cfr_thresh_val(uint8_t txChNo, uint8_t val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    afe_dpd_params.cfr_thresh_val[txChNo] = val;
    return AFE_RET_OK;
}
int get_dpd_cfr_thresh_val(uint8_t txChNo, uint8_t *val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    *val = afe_dpd_params.cfr_thresh_val[txChNo];
    return AFE_RET_OK;
}
int set_dpd_cfr_pi_offset(uint16_t val)
{
    
    afe_dpd_params.cfr_pi_offset = val;
    return AFE_RET_OK;
}
int get_dpd_cfr_pi_offset(uint16_t *val)
{
    
    *val = afe_dpd_params.cfr_pi_offset;
    return AFE_RET_OK;
}
int set_dpd_cfr_num_stage(uint8_t txChNo, uint8_t val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    afe_dpd_params.cfr_num_stage[txChNo] = val;
    return AFE_RET_OK;
}
int get_dpd_cfr_num_stage(uint8_t txChNo, uint8_t *val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    *val = afe_dpd_params.cfr_num_stage[txChNo];
    return AFE_RET_OK;
}
int set_dpd_cfr_pc_peak_limit_stage2_offset(uint8_t txChNo, uint16_t val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    afe_dpd_params.cfr_pc_peak_limit_stage2_offset[txChNo] = val;
    return AFE_RET_OK;
}
int get_dpd_cfr_pc_peak_limit_stage2_offset(uint8_t txChNo, uint16_t *val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    *val = afe_dpd_params.cfr_pc_peak_limit_stage2_offset[txChNo];
    return AFE_RET_OK;
}
int set_dpd_cfr_pc_peak_limit_stage3_offset(uint8_t txChNo, uint16_t val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    afe_dpd_params.cfr_pc_peak_limit_stage3_offset[txChNo] = val;
    return AFE_RET_OK;
}
int get_dpd_cfr_pc_peak_limit_stage3_offset(uint8_t txChNo, uint16_t *val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    *val = afe_dpd_params.cfr_pc_peak_limit_stage3_offset[txChNo];
    return AFE_RET_OK;
}
int set_dpd_cfr_pc_peak_canc_offset(uint8_t txChNo, uint8_t stageNumber, uint16_t val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    if (!(stageNumber < 3)) return AFE_RET_FAIL;
    afe_dpd_params.cfr_pc_peak_canc_offset[txChNo][stageNumber] = val;
    return AFE_RET_OK;
}
int get_dpd_cfr_pc_peak_canc_offset(uint8_t txChNo, uint8_t stageNumber, uint16_t *val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    if (!(stageNumber < 3)) return AFE_RET_FAIL;
    *val = afe_dpd_params.cfr_pc_peak_canc_offset[txChNo][stageNumber];
    return AFE_RET_OK;
}
int set_dpd_cfr_input_gain_config(uint8_t txChNo, uint16_t val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    afe_dpd_params.cfr_input_gain_config[txChNo] = val;
    return AFE_RET_OK;
}
int get_dpd_cfr_input_gain_config(uint8_t txChNo, uint16_t *val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    *val = afe_dpd_params.cfr_input_gain_config[txChNo];
    return AFE_RET_OK;
}
int set_dpd_cfr_wcfr_window_type(uint8_t txChNo, uint8_t val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    afe_dpd_params.cfr_wcfr_window_type[txChNo] = val;
    return AFE_RET_OK;
}
int get_dpd_cfr_wcfr_window_type(uint8_t txChNo, uint8_t *val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    *val = afe_dpd_params.cfr_wcfr_window_type[txChNo];
    return AFE_RET_OK;
}
int set_dpd_openLoopGainControlModeSetting(uint8_t txChNo, uint8_t val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    afe_dpd_params.openLoopGainControlModeSetting[txChNo] = val;
    return AFE_RET_OK;
}
int get_dpd_openLoopGainControlModeSetting(uint8_t txChNo, uint8_t *val)
{
    
    if (!(txChNo < 4)) return AFE_RET_FAIL;
    *val = afe_dpd_params.openLoopGainControlModeSetting[txChNo];
    return AFE_RET_OK;
}
int set_dpd_reserved(uint8_t numNo, uint32_t val)
{
    
    if (!(numNo < 128)) return AFE_RET_FAIL;
    afe_dpd_params.reserved[numNo] = val;
    return AFE_RET_OK;
}
int get_dpd_reserved(uint8_t numNo, uint32_t *val)
{
    
    if (!(numNo < 128)) return AFE_RET_FAIL;
    *val = afe_dpd_params.reserved[numNo];
    return AFE_RET_OK;
}

int wrap_set_dpd_dpdEn(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_dpd_dpdEn(val);

    return errorStatus;
}
int wrap_set_dpd_dpdEstimMode(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_dpd_dpdEstimMode(val);

    return errorStatus;
}
int wrap_set_dpd_dpdCaptureTriggerMode(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_dpd_dpdCaptureTriggerMode(val);

    return errorStatus;
}
int wrap_set_dpd_dpdTrackingChannelEn(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_dpd_dpdTrackingChannelEn(val);

    return errorStatus;
}
int wrap_set_dpd_dpdModelNumber(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t txChNo = 0;
    uint16_t val = 0;

    memcpy(&txChNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_dpd_dpdModelNumber(txChNo, val);

    return errorStatus;
}
int wrap_set_dpd_dpdLoopbackDelayValue(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t txChNo = 0;
    uint32_t val = 0;

    memcpy(&txChNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint32_t));
    errorStatus = set_dpd_dpdLoopbackDelayValue(txChNo, val);

    return errorStatus;
}
int wrap_set_dpd_enableTxGainControl(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_dpd_enableTxGainControl(val);

    return errorStatus;
}
int wrap_set_dpd_nominalInputPower(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t txChNo = 0;
    uint32_t val = 0;

    memcpy(&txChNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint32_t));
    errorStatus = set_dpd_nominalInputPower(txChNo, val);

    return errorStatus;
}
int wrap_set_dpd_fbDigdbfsForRatedPaPower(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t txChNo = 0;
    uint16_t val = 0;

    memcpy(&txChNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_dpd_fbDigdbfsForRatedPaPower(txChNo, val);

    return errorStatus;
}
int wrap_set_dpd_txDigdbfsForRatedPaPower(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t txChNo = 0;
    uint16_t val = 0;

    memcpy(&txChNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_dpd_txDigdbfsForRatedPaPower(txChNo, val);

    return errorStatus;
}
int wrap_set_dpd_dpdEstimInputGainVal(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t txChNo = 0;
    uint16_t val = 0;

    memcpy(&txChNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_dpd_dpdEstimInputGainVal(txChNo, val);

    return errorStatus;
}
int wrap_set_dpd_dpdCorrOutputGainVal(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t txChNo = 0;
    uint16_t val = 0;

    memcpy(&txChNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_dpd_dpdCorrOutputGainVal(txChNo, val);

    return errorStatus;
}
int wrap_set_dpd_txSignalPar(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t txChNo = 0;
    uint16_t val = 0;

    memcpy(&txChNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_dpd_txSignalPar(txChNo, val);

    return errorStatus;
}
int wrap_set_dpd_autoDeriveGainParams(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_dpd_autoDeriveGainParams(val);

    return errorStatus;
}
int wrap_set_dpd_paOutputPower(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t txChNo = 0;
    uint16_t val = 0;

    memcpy(&txChNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_dpd_paOutputPower(txChNo, val);

    return errorStatus;
}
int wrap_set_dpd_paGainNominal(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t txChNo = 0;
    uint16_t val = 0;

    memcpy(&txChNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_dpd_paGainNominal(txChNo, val);

    return errorStatus;
}
int wrap_set_dpd_paGainMin(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t txChNo = 0;
    uint16_t val = 0;

    memcpy(&txChNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_dpd_paGainMin(txChNo, val);

    return errorStatus;
}
int wrap_set_dpd_paGainMax(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t txChNo = 0;
    uint16_t val = 0;

    memcpy(&txChNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_dpd_paGainMax(txChNo, val);

    return errorStatus;
}
int wrap_set_dpd_txMatchingNwGain(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t txChNo = 0;
    uint16_t val = 0;

    memcpy(&txChNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_dpd_txMatchingNwGain(txChNo, val);

    return errorStatus;
}
int wrap_set_dpd_txCouplerGain(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t txChNo = 0;
    uint16_t val = 0;

    memcpy(&txChNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_dpd_txCouplerGain(txChNo, val);

    return errorStatus;
}
int wrap_set_dpd_txAttenuatorGain(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t txChNo = 0;
    uint16_t val = 0;

    memcpy(&txChNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_dpd_txAttenuatorGain(txChNo, val);

    return errorStatus;
}
int wrap_set_dpd_fbMatchingNwGain(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t txChNo = 0;
    uint16_t val = 0;

    memcpy(&txChNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_dpd_fbMatchingNwGain(txChNo, val);

    return errorStatus;
}
int wrap_set_dpd_cfr_mode(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t txChNo = 0;
    uint8_t val = 0;

    memcpy(&txChNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_dpd_cfr_mode(txChNo, val);

    return errorStatus;
}
int wrap_set_dpd_cfr_peak_limit(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t txChNo = 0;
    uint16_t val = 0;

    memcpy(&txChNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_dpd_cfr_peak_limit(txChNo, val);

    return errorStatus;
}
int wrap_set_dpd_cfr_peak_det_win_len(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t txChNo = 0;
    uint16_t val = 0;

    memcpy(&txChNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_dpd_cfr_peak_det_win_len(txChNo, val);

    return errorStatus;
}
int wrap_set_dpd_cfr_peak_min_separation(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t txChNo = 0;
    uint16_t val = 0;

    memcpy(&txChNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_dpd_cfr_peak_min_separation(txChNo, val);

    return errorStatus;
}
int wrap_set_dpd_cfr_pc_waveform_mode(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_dpd_cfr_pc_waveform_mode(val);

    return errorStatus;
}
int wrap_set_dpd_cfr_pc_osr_val_directInput(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t cfrWaveformNo = 0;
    uint8_t val = 0;

    memcpy(&cfrWaveformNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_dpd_cfr_pc_osr_val_directInput(cfrWaveformNo, val);

    return errorStatus;
}
int wrap_set_dpd_cfr_pc_waveform_mask(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_dpd_cfr_pc_waveform_mask(val);

    return errorStatus;
}
int wrap_set_dpd_cfr_pc_waveform_sel(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_dpd_cfr_pc_waveform_sel(val);

    return errorStatus;
}
int wrap_set_dpd_cfr_pc_pulse_len(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t cfrWaveformNo = 0;
    uint16_t val = 0;

    memcpy(&cfrWaveformNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_dpd_cfr_pc_pulse_len(cfrWaveformNo, val);

    return errorStatus;
}
int wrap_set_dpd_cfr_pc_is_conj_sym_mode(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t cfrWaveformNo = 0;
    uint8_t val = 0;

    memcpy(&cfrWaveformNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_dpd_cfr_pc_is_conj_sym_mode(cfrWaveformNo, val);

    return errorStatus;
}
int wrap_set_dpd_cfr_pc_peak_location(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t cfrWaveformNo = 0;
    uint16_t val = 0;

    memcpy(&cfrWaveformNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_dpd_cfr_pc_peak_location(cfrWaveformNo, val);

    return errorStatus;
}
int wrap_set_dpd_cfr_pc_autoConfig_osrVal(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t txChNo = 0;
    uint8_t val = 0;

    memcpy(&txChNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_dpd_cfr_pc_autoConfig_osrVal(txChNo, val);

    return errorStatus;
}
int wrap_set_dpd_cfr_pc_autoConfig_noOfCarriers(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t txChNo = 0;
    uint8_t val = 0;

    memcpy(&txChNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_dpd_cfr_pc_autoConfig_noOfCarriers(txChNo, val);

    return errorStatus;
}
int wrap_set_dpd_cfr_pc_autoConfig_bandwidthSel(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t txChNo = 0;
    uint8_t carrierNo = 0;
    uint8_t val = 0;

    memcpy(&txChNo, dimArray, sizeof(uint8_t));
    dimArray += sizeof(uint8_t);

    memcpy(&carrierNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_dpd_cfr_pc_autoConfig_bandwidthSel(txChNo, carrierNo, val);

    return errorStatus;
}
int wrap_set_dpd_cfr_pc_autoConfig_subCarrierSpacing(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t txChNo = 0;
    uint8_t carrierNo = 0;
    uint8_t val = 0;

    memcpy(&txChNo, dimArray, sizeof(uint8_t));
    dimArray += sizeof(uint8_t);

    memcpy(&carrierNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_dpd_cfr_pc_autoConfig_subCarrierSpacing(txChNo, carrierNo, val);

    return errorStatus;
}
int wrap_set_dpd_cfr_pc_autoConfig_relPower(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t txChNo = 0;
    uint8_t carrierNo = 0;
    uint8_t val = 0;

    memcpy(&txChNo, dimArray, sizeof(uint8_t));
    dimArray += sizeof(uint8_t);

    memcpy(&carrierNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_dpd_cfr_pc_autoConfig_relPower(txChNo, carrierNo, val);

    return errorStatus;
}
int wrap_set_dpd_cfr_pc_autoConfig_centerFreq(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t txChNo = 0;
    uint8_t carrierNo = 0;
    uint32_t val = 0;

    memcpy(&txChNo, dimArray, sizeof(uint8_t));
    dimArray += sizeof(uint8_t);

    memcpy(&carrierNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint32_t));
    errorStatus = set_dpd_cfr_pc_autoConfig_centerFreq(txChNo, carrierNo, val);

    return errorStatus;
}
int wrap_set_dpd_cfr_wcfr_window_length(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t txChNo = 0;
    uint16_t val = 0;

    memcpy(&txChNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_dpd_cfr_wcfr_window_length(txChNo, val);

    return errorStatus;
}
int wrap_set_dpd_cfr_wcfr_window_osr_val(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t txChNo = 0;
    uint8_t val = 0;

    memcpy(&txChNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));

    errorStatus = set_dpd_cfr_wcfr_window_osr_val(txChNo, val);

    return errorStatus;
}
int wrap_set_dpd_cfr_en_gain_and_sat(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t txChNo = 0;
    uint8_t val = 0;

    memcpy(&txChNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_dpd_cfr_en_gain_and_sat(txChNo, val);

    return errorStatus;
}
int wrap_set_dpd_cfr_gain_val(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t txChNo = 0;
    uint16_t val = 0;

    memcpy(&txChNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_dpd_cfr_gain_val(txChNo, val);

    return errorStatus;
}
int wrap_set_dpd_cfr_thresh_val(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t txChNo = 0;
    uint8_t val = 0;

    memcpy(&txChNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_dpd_cfr_thresh_val(txChNo, val);

    return errorStatus;
}
int wrap_set_dpd_cfr_pi_offset(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint16_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_dpd_cfr_pi_offset(val);

    return errorStatus;
}
int wrap_set_dpd_cfr_num_stage(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t txChNo = 0;
    uint8_t val = 0;

    memcpy(&txChNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_dpd_cfr_num_stage(txChNo, val);

    return errorStatus;
}
int wrap_set_dpd_cfr_pc_peak_limit_stage2_offset(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t txChNo = 0;
    uint16_t val = 0;

    memcpy(&txChNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_dpd_cfr_pc_peak_limit_stage2_offset(txChNo, val);

    return errorStatus;
}
int wrap_set_dpd_cfr_pc_peak_limit_stage3_offset(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t txChNo = 0;
    uint16_t val = 0;

    memcpy(&txChNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_dpd_cfr_pc_peak_limit_stage3_offset(txChNo, val);

    return errorStatus;
}
int wrap_set_dpd_cfr_pc_peak_canc_offset(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t txChNo = 0;
    uint8_t stageNumber = 0;
    uint16_t val = 0;

    memcpy(&txChNo, dimArray, sizeof(uint8_t));
    dimArray += sizeof(uint8_t);

    memcpy(&stageNumber, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_dpd_cfr_pc_peak_canc_offset(txChNo, stageNumber, val);

    return errorStatus;
}
int wrap_set_dpd_cfr_input_gain_config(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t txChNo = 0;
    uint16_t val = 0;

    memcpy(&txChNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_dpd_cfr_input_gain_config(txChNo, val);

    return errorStatus;
}
int wrap_set_dpd_cfr_wcfr_window_type(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t txChNo = 0;
    uint8_t val = 0;

    memcpy(&txChNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_dpd_cfr_wcfr_window_type(txChNo, val);

    return errorStatus;
}
int wrap_set_dpd_openLoopGainControlModeSetting(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t txChNo = 0;
    uint8_t val = 0;

    memcpy(&txChNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_dpd_openLoopGainControlModeSetting(txChNo, val);

    return errorStatus;
}
int wrap_set_dpd_reserved(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t numNo = 0;
    uint32_t val = 0;

    memcpy(&numNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint32_t));
    errorStatus = set_dpd_reserved(numNo, val);

    return errorStatus;
}

afeDpdSysParamWrapFunction dpdWrapperFunctionTable[AFE_DPD_NUM_PARAMS] =
{
    wrap_set_dpd_dpdEn,
    wrap_set_dpd_dpdEstimMode,
    wrap_set_dpd_dpdCaptureTriggerMode,
    wrap_set_dpd_dpdTrackingChannelEn,
    wrap_set_dpd_dpdModelNumber,
    wrap_set_dpd_dpdLoopbackDelayValue,
    wrap_set_dpd_enableTxGainControl,
    wrap_set_dpd_nominalInputPower,
    wrap_set_dpd_fbDigdbfsForRatedPaPower,
    wrap_set_dpd_txDigdbfsForRatedPaPower,
    wrap_set_dpd_dpdEstimInputGainVal,
    wrap_set_dpd_dpdCorrOutputGainVal,
    wrap_set_dpd_txSignalPar,
    wrap_set_dpd_autoDeriveGainParams,
    wrap_set_dpd_paOutputPower,
    wrap_set_dpd_paGainNominal,
    wrap_set_dpd_paGainMin,
    wrap_set_dpd_paGainMax,
    wrap_set_dpd_txMatchingNwGain,
    wrap_set_dpd_txCouplerGain,
    wrap_set_dpd_txAttenuatorGain,
    wrap_set_dpd_fbMatchingNwGain,
    wrap_set_dpd_cfr_mode,
    wrap_set_dpd_cfr_peak_limit,
    wrap_set_dpd_cfr_peak_det_win_len,
    wrap_set_dpd_cfr_peak_min_separation,
    wrap_set_dpd_cfr_pc_waveform_mode,
    wrap_set_dpd_cfr_pc_osr_val_directInput,
    wrap_set_dpd_cfr_pc_waveform_mask,
    wrap_set_dpd_cfr_pc_waveform_sel,
    wrap_set_dpd_cfr_pc_pulse_len,
    wrap_set_dpd_cfr_pc_is_conj_sym_mode,
    wrap_set_dpd_cfr_pc_peak_location,
    wrap_set_dpd_cfr_pc_autoConfig_osrVal,
    wrap_set_dpd_cfr_pc_autoConfig_noOfCarriers,
    wrap_set_dpd_cfr_pc_autoConfig_bandwidthSel,
    wrap_set_dpd_cfr_pc_autoConfig_subCarrierSpacing,
    wrap_set_dpd_cfr_pc_autoConfig_relPower,
    wrap_set_dpd_cfr_pc_autoConfig_centerFreq,
    wrap_set_dpd_cfr_wcfr_window_length,
    wrap_set_dpd_cfr_wcfr_window_osr_val,
    wrap_set_dpd_cfr_en_gain_and_sat,
    wrap_set_dpd_cfr_gain_val,
    wrap_set_dpd_cfr_thresh_val,
    wrap_set_dpd_cfr_pi_offset,
    wrap_set_dpd_cfr_num_stage,
    wrap_set_dpd_cfr_pc_peak_limit_stage2_offset,
    wrap_set_dpd_cfr_pc_peak_limit_stage3_offset,
    wrap_set_dpd_cfr_pc_peak_canc_offset,
    wrap_set_dpd_cfr_input_gain_config,
    wrap_set_dpd_cfr_wcfr_window_type,
    wrap_set_dpd_openLoopGainControlModeSetting,
    wrap_set_dpd_reserved
};

const afe77DpdSystemParamsStruct_t *afeDpdGetParams(void)
{
    return &afe_dpd_params;
}

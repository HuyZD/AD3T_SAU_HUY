#ifndef AFE_DPD_H
#define AFE_DPD_H

#include <stdint.h>

#ifndef AFE_RET_OK
#define AFE_RET_OK 0
#define AFE_RET_FAIL (-1)
#define AFE_RET_UNSUPPORTED (-2)
#endif

#define AFE_DPD_NUM_PARAMS 53U

typedef struct afe77DpdSystemParamsStructDef
{
    /// DPD Enable. 0-DPD Disable; 1-DPD Enable
    uint8_t dpdEn;

    /** DPD Estimator Mode <br>
        0-Internal Estimator, <br>
        1- External Estimator Mode<br>
        */
    uint8_t dpdEstimMode;

    /// Valid only in External Estimator Mode (dpdEstimMode=1). 0-No external trigger needed. 1- Capture on external pin trigger (DPD_TRIGGER_CAPTURE should be mapped to GPIO pin).
    uint8_t dpdCaptureTriggerMode;

    /** DPD Tracking Enable Channels. Set the corresponding bits to 1 for which the DPD should be enabled.<br>
     * In internal estimation mode, both DPD corrector and estimator are enabled for these channels. For external estimation, only the DPD correctors are enabled.
     * Bit 0: TX1, Bit 1: TX2, Bit 2: TX3, Bit 3: TX3
     */
    uint8_t dpdTrackingChannelEn;

    /// Select the DPD Model Number
    uint16_t dpdModelNumber[4]; //[txChNo]

    /// DPD Loopback Delay Value. This value should be populated as obtained from the DPD delay char (Refer to function externalLoopBackDelayChar). This value/256 is the delay value in number of cycles at DPD rate. [TX1, TX2, TX3, TX4]
    uint32_t dpdLoopbackDelayValue[4]; //[txChNo]

    // ------------ Gain Path ------------

    /// Enable TX Gain Control
    uint8_t enableTxGainControl;
    /// TX Input Power. In steps of -0.01dBFs Steps. [TX1, TX2, TX3, TX4]
    uint32_t nominalInputPower[4]; //[txChNo]
    /// FB Digital dbfs when PA output is at rated power in steps of -0.01dBfs. This is auto derived when autoDeriveGainParams = True. [TX1, TX2, TX3, TX4]
    uint16_t fbDigdbfsForRatedPaPower[4]; //[txChNo]
    /// TX Digital rms power dbfs when PA output is at rated power in steps of -0.01dBfs. This is auto derived when autoDeriveGainParams = True. [TX1, TX2, TX3, TX4]
    uint16_t txDigdbfsForRatedPaPower[4]; //[txChNo]
    /// DPD Estim Input Gain in steps of 0.01dB. This is auto derived when autoDeriveGainParams = True. [TX1, TX2, TX3, TX4]
    uint16_t dpdEstimInputGainVal[4]; //[txChNo]
    /// DPD Corrector Output Gain in steps of 0.01dB. This is auto derived when autoDeriveGainParams = True. [TX1, TX2, TX3, TX4]
    uint16_t dpdCorrOutputGainVal[4]; //[txChNo]
    /// TargetPAR in steps of 0.1dB. When the CFR is enabled, this is the target CFR. When CFR is disabled, this is the input signal PAR.
    uint16_t txSignalPar[4]; //[txChNo]

    /** When set to 1, automatically derives (fbDigdbfsForRatedPaPower, txDigdbfsForRatedPaPower, dpdEstimInputGainVal, dpdCorrOutputGainVal, cfr_peak_limit, cfr_gain_val) parameters based on the below RF chain parameters.
     * When set to 0, below params do not matter.
     */
    uint8_t autoDeriveGainParams;
    /// PA power output in steps of 0.01 dBm. [TX1, TX2, TX3, TX4]
    uint16_t paOutputPower[4]; //[txChNo]
    /// PA nominal Gain in steps of 0.01dB. [TX1, TX2, TX3, TX4]
    uint16_t paGainNominal[4]; //[txChNo]
    /// Minumum PA Gain in steps of 0.01dB. [TX1, TX2, TX3, TX4]
    uint16_t paGainMin[4]; //[txChNo]
    /// Maximum PA Gain in steps of 0.01dB. [TX1, TX2, TX3, TX4]
    uint16_t paGainMax[4]; //[txChNo]
    /// TX RF path Loss in steps of -0.01dB. [TX1, TX2, TX3, TX4]
    uint16_t txMatchingNwGain[4]; //[txChNo]
    /// TX Coupler Gain in steps of -0.01dB. [TX1, TX2, TX3, TX4]
    uint16_t txCouplerGain[4]; //[txChNo]
    /// TX Attenuator in steps of -0.01dB. [TX1, TX2, TX3, TX4]
    uint16_t txAttenuatorGain[4]; //[txChNo]
    /// FB RF path Loss in steps of -0.01dB. [TX1, TX2, TX3, TX4]
    uint16_t fbMatchingNwGain[4]; //[txChNo]

    // ------------ CFR ------------
    /** Core CFR Mode. [TX1,TX2,TX3,TX4]<br>
     * 0x0 --> Core CFR is bypassed <br>
     * 0x1 --> Core CFR configured for Pulse Cancelling mode (PC-CFR)<br>
     * 0x2 --> Core CFR configured for Windowed CFR mode (W-CFR)<br>
     * The choice between PC-CFR and W-CFR is restricted to be common across the TX channels for which the core CFR is not bypassed.
     */
    uint8_t cfr_mode[4]; //[txChNo]
    /**
     * The peak limit target, specified per TX; [TX1,TX2,TX3,TX4]; 1LSB = 0.1dB, Twos complemented for 16 bits.
     * Should be configured to correspond to Input RMS power + PAR target.
     * This is applicable for both PC-CFR and W-CFR (see cfr_mode).
     * For example, if the peak limit is -6.0dBFs, this value needs to be 0x10000-60 = 0xFFC4. Supported Peak limit range: -14 dBFS to 0 dBFS.
     */
    uint16_t cfr_peak_limit[4]; //[txChNo]

    /**The peak detection window duration, specified per TX. [TX1,TX2,TX3,TX4]; 1LSB=10ns. Range: 0 to 650 ns. <br>
     * During peak detection, this is the time duration for which a candidate peak is kept on hold before declaring it an actual peak.
     * This exists to prevent local maxima in the envelope being detected as peaks. Typically, a value commensurate with 2/minBW (in available resolution),
     * where minBW is the minimum bandwidth among the carriers in the carrier profile, works well.
     */
    uint16_t cfr_peak_det_win_len[4]; //[txChNo]

    /** Minimum Time between consecutive Peaks; [TX1,TX2,TX3,TX4]; Should be >=cfr_peak_det_win_len. 1LSB=10ns. Range: 0 to 650 ns<br>
     *The forced minmimum separation between peaks during peak detection, specified per TX.<br>
        This is an optional parameter, and should be kept greater than or equal to cfr_peak_det_win_len (failing which, it is forced so).<br>
        This control can be used to force an even larger minimum separation between consecutive peaks than the separation inherently ensured by cfr_peak_det_win_len. The recommended default is to leave this equal to cfr_peak_det_win_len.
     */
    uint16_t cfr_peak_min_separation[4]; //[txChNo]

    // PC-CFR
    /** To autocompute pulse cancellation waveform. 0-Direct input waveform. 1- Carrier profile based waveform.<br>
     * A control parameter to select how the PC-CFR peak cancellation waveform shall be specified, common to all TX channels.<br>
     * When the direct waveform input mode (0x0) is selected, further system parameters allow specification of up to 2 independent waveforms, from which any one can be assigned to each TX channel.<br>
     * When the automatic waveform configuration mode (0x1) is selected, carrier profile related system parameters allow independent waveforms for each TX channel. For most typical scenarios, this is the recommended option, since the waveform configuration is much simpler this way.<br>
     * Encoding:<br>
     * 0x0 --> Direct waveform input;<br>
     * 0x1 --> Carrier profile based automatic (internal) waveform generation (preferred and recommended)
     */
    uint8_t cfr_pc_waveform_mode;

    // ###################################################################
    // Below params are When pc_waveform_mode=0 (Direct input waveform)

    /** Over-Sampling Rate (wrt interface rate) of the pulse waveform; [Waveform 1, Waveform 2]; 0: 1x, 1: 2x, 2: 4x.<br>
     * This is valid in PC CFR when Waveform is directly input (cfr_pc_waveform_mode =0).<br>
     * This parameter is relevant only when cfr_pc_waveform_mode = 0x0 (direct waveform input mode).<br>
     * The Oversampling Ratio (OSR) of the waveform pulses, with respect to the interface sampling rate. Specified per waveform.<br>
     */
    uint8_t cfr_pc_osr_val_directInput[2]; //[cfrWaveformNo]
    /**
     * This parameter is relevant only when cfr_pc_waveform_mode = 0x0 (direct waveform input mode).
        A 2-bit mask indicating which of the two wavefroms have valid and usable parameters (specified through the other system parameters).
     * Encoding:<br>
        0b00 --> No waveform parameters are valid,<br>
        0b01 --> Waveform 1 parameters are valid,<br>
        0b10 --> Waveform 2 parameters are valid,<br>
        0b11 --> Both Waveform 1 and Waveform 2 parameters are valid.<br>
     */
    uint8_t cfr_pc_waveform_mask;
    /**
     * @brief This parameter is relevant only when cfr_pc_waveform_mode = 0x0 (direct waveform input mode).<br>
     * A 4-bit value indicating which pulse waveforms is selected for each TX<br>
        Bit0--TX1, Bit1--TX2, Bit2--TX3, Bit3--TX4
        If the bit value is 0, then the Waveform 0 is selected. If the bit value is 1, then the Waveform 1 is selected.
     */
    uint8_t cfr_pc_waveform_sel;
    /**
     * The lengths of the pulse cancellation waveform pulses. This parameter is relevant only when cfr_pc_waveform_mode = 0x0 (direct waveform input mode).<br>
     * Note: For each pulse, when (the corresponding) cfr_pc_is_conj_sym_mode is 1, this is only the "half-waveform" length, since only those many samples are to be provided.<br>
     * Unsigned integer.<br>
     *  Valid range is a function of waveform OSR, (see cfr_pc_osr_val_directInput) as well as waveform mode (see cfr_pc_is_conj_sym_mode).<br>
     *  When not in conjutage symmetric mode (cfr_pc_is_conj_sym_mode = 0x0),<br>
     *  For all OSRs, the Valid Range is 1 to 2016<br>
     *  When in conjugate symmetric mode (cfr_pc_is_conj_sym_mode = 0x1 or 0x2),<br>
     *  For 1x OSR: Valid Range is 1 to 504<br>
     *  For 2x OSR: Valid Range is 1 to 1008<br>
     *  For 4x OSR: Valid Range is 1 to 2016<br>
     */
    uint16_t cfr_pc_pulse_len[2]; //[cfrWaveformNo]
    /**
     * This parameter is relevant only when cfr_pc_waveform_mode = 0x0 (direct waveform input mode).<br>
     *  Informs whether the input waveform samples, constitute only one half of the overall peak cancellation wavefrom (and conjugate symmetry is to be assumed), or the entire waveform. Specified per waveform.<br>
     *  Encoding:<br>
     *  0x0 --> No conjugate symmetry assumed (all waveform samples shall be input)<br>
     *  0x1 --> Conjugate symmetry assumed (half the waveform samples shall be input, tail-to-peak)<br>
     *  0x2 --> Conjugate symmetry assumed (half the waveform samples shall be input, peak-to-tail)<br>s
     */
    uint8_t cfr_pc_is_conj_sym_mode[2]; //[cfrWaveformNo]
    /**
     * This parameter is relevant only when cfr_pc_waveform_mode = 0x0 (direct waveform input mode), and required only when cfr_pc_is_conj_sym_mode is 0x0 (ignored otherwise, since redundant).
     *  Informs the (zero based) index of the peak sample in the waveform pulses. Specified per waveform.
     *  Unsigned integer.
            Valid range is a function of waveform OSR, (see cfr_pc_osr_val_directInput)
            For 1x OSR: Valid Range is 0 to 503
            For 2x OSR: Valid Range is 0 to 1007
            For 4x OSR: Valid Range is 0 to 2015
     */
    uint16_t cfr_pc_peak_location[2]; //[cfrWaveformNo]
    // ###################################################################

    // ###################################################################
    // When pc_waveform_mode=1 (Direct input waveform)

    /**
     * This parameter is relevant only when cfr_pc_waveform_mode = 0x1 (automatic waveform configuration mode). [TX1,TX2,TX3,TX4]<br>
     *   The Oversampling Ratio (OSR) of the waveform with respect to the interface sampling rate (TBD system param), specified per TX.<br>
     *   Encoding:
     *   0x0 --> 1x OSR; 0x1 --> 2x OSR; 0x2 --> 4x OSR
     */
    uint8_t cfr_pc_autoConfig_osrVal[4]; //[txChNo]

    /** Number of Carriers. [TX1,TX2,TX3,TX4];<br>
     * This parameter is relevant only when cfr_pc_waveform_mode = 0x1 (automatic waveform configuration mode).<br>
        The constituent number of 5G/NR carriers in the Carrier Profile, specified per TX.<br>
        Unsigned integer. Valid Range: 1 to 16<br>
    */
    uint8_t cfr_pc_autoConfig_noOfCarriers[4]; //[txChNo]
    /** This parameter is relevant only when cfr_pc_waveform_mode = 0x1 (automatic waveform configuration mode).
     *  The channel bandwidths of the constituent 5G/NR carriers in the Carrier Profile for each TX, specified per TX, for each carrier in profile.
     *    Array of size of cfr_pc_autoConfig_noOfCarriers. [TX1,TX2,TX3,TX4][Carrier1, Carrier2,....Carrier32];<br>
     *    0: 5MHz System Bandwidth<br>
     *    1: 10MHz System Bandwidth<br>
     *    2: 15MHz System Bandwidth<br>
     *    3: 20MHz System Bandwidth<br>
     *    4: 25MHz System Bandwidth<br>
     *    5: 30MHz System Bandwidth<br>
     *    6: 40MHz System Bandwidth<br>
     *    7: 50MHz System Bandwidth<br>
     *    8: 60MHz System Bandwidth<br>
     *    9: 70MHz System Bandwidth<br>
     *    10: 80MHz System Bandwidth<br>
     *    11: 90MHz System Bandwidth<br>
     *    12: 100MHz System Bandwidth<br>
     */
    uint8_t cfr_pc_autoConfig_bandwidthSel[4][32]; //[txChNo][carrierNo]
    /**
     * Sub carrier spacing for each carrier.<br>
     *  0-15KHz<br>
     *  1-30KHz<br>
     *  2-60KHz<br>
     */
    uint8_t cfr_pc_autoConfig_subCarrierSpacing[4][32]; //[txChNo][carrierNo]

    /**
     * This parameter is relevant only when cfr_pc_waveform_mode = 0x1 (automatic waveform configuration mode).<br>
     *      The relative power spectral densities of the constituent 5G/NR carriers in the Carrier Profile, specified per TX, for each carrier in profile.<br>
     *
     *  Array of size of noOfCarriers. For each carrier, this is the Relative Power in dB.<br>
     *  Let this value for first carrier be 0. For rest of the carriers this is the level with respect to the first carrier. For negative power levels, this is 2s complement.<br>
     * Signed integer, 1 LSB = 0.1 dB.
     *  Valid range: -100 to +100 (-10 dB to +10 dB).
     *  Typically, can specify the highest PSD carrier's level as 0 dB and the rest as relative levels (which would be 0 or negative) with respect to that.
     */
    uint8_t cfr_pc_autoConfig_relPower[4][32]; //[txChNo][carrierNo]
    /**
     * This parameter is relevant only when cfr_pc_waveform_mode = 0x1 (automatic waveform configuration mode)<br>
     *  Specifies the baseband frequency offsets of the constituent 5G/NR carriers in the Carrier Profile, specified per TX, for each carrier in profile.<br>
     *
     * This is an Array of size of noOfCarriers. For each carrier, this is the base band carrier center frequency in KHz. For negative frequencies, this is the two's complementary.<br>
     */
    uint32_t cfr_pc_autoConfig_centerFreq[4][32]; //[txChNo][carrierNo]
    // ###################################################################

    //  W-CFR

    /** W-CFR windowing waveform length.  1LSB=10ns<br>
     * This parameter is relevant only when cfr_mode = 0x2 (W-CFR)<br>
     *  The length of the window to use in W-CFR, in number of samples, specified per TX.<br>
     */
    uint16_t cfr_wcfr_window_length[4]; //[txChNo]

    /**
     * @brief This parameter is relevant only when cfr_mode = 0x2 (W-CFR).<br>
     *  The Oversampling Ratio (OSR) of the window waveform with respect to the interface sampling rate (TBD param), specified per TX.<br>
     *  Encoding:<br>
     *  0x0 --> 1x<br>
     *  0x1 --> 2x<br>
     *  0x2 --> 4x
     */
    uint8_t cfr_wcfr_window_osr_val[4]; //[txChNo]

    /// 0-Disable. 1- Enable. This should always be set to 1.
    uint8_t cfr_en_gain_and_sat[4]; //[txChNo]

    /** Gain Value. Unsigned integer; 1 LSB = 0.01 dB. Valid range is 0 to 1500 (0 dB to +15 dB).<br>
     * The gain to be applied to the signal after the core CFR and interpolation to the DPD sampling rate, specified per TX.
     * For optimal use of the dynamic range of the DPD corrector, it is recommended that this be set commensurate with the peak limit, such that the peak limit is gained up close to full scale, with a margin of 0.2 dB.
     */
    uint16_t cfr_gain_val[4]; //[txChNo]

    /** Controls the envelope saturation threshold to be used for circular saturation of the the signal after gain in cfr_gain_val is applied, specified per TX.<br>
     * Signed integer; 1 LSB = 0.1 dB.<br>
     * Valid range: -30 to -2 (-3dB to -0.2 dB)<br>
     * Note: the max value allowed is -0.2 dB, to limit the peak swing at the DPD corrector input.<br>
     */
    uint8_t cfr_thresh_val[4]; //[txChNo]

    /// @brief  Do not change default.
    uint16_t cfr_pi_offset;

    /** Number of Stages.
     * In PC-CFR Mode (see cfr_mode), the number of stages to enable, specified per TX.<br>
     * Enabling < 3 stages enables latency reduction for some carrier profiles.<br>
     * However, if enabling < 3 stages, the peak limiting may not be as effective for complex multi-carrier signal profiles.<br>
     * 0-1 Stage, 1-2 Stages, 2-3 Stages
     */
    uint8_t cfr_num_stage[4]; //[txChNo]

    /** The offset for the peak limit target for Stage 2 in PC-CFR, with respect to cfr_peak_limit. Relevant when at least 2 stages are enabled (cfr_num_stage>=1)
     * [TX1, TX2, TX3, TX4]; 1LSB = 0.1dB.
     * Signed, 2s complemented. Valid range is -10 to +10 (-1 dB to +1 dB).
     */
    uint16_t cfr_pc_peak_limit_stage2_offset[4]; //[txChNo]

    /** The offset for the peak limit target for Stage 3 in PC-CFR, with respect to cfr_peak_limit. Relevant when all 3 stages are enabled (cfr_num_stage>=2)
     * [TX1, TX2, TX3, TX4]; 1LSB = 0.1dB.
     * Signed, 2s complemented. Valid range is -10 to +10 (-1 dB to +1 dB).
     */
    uint16_t cfr_pc_peak_limit_stage3_offset[4]; //[txChNo]

    /** [TX1, TX2, TX3, TX4]; 1LSB = 0.1dB. Signed Number.
     * The bias to induce during waveform scaling for peak cancellation in PC-CFR, in dB.
     * When set to 0 dB, the cancellation is commensurate with the overshoot of the peak with respect to the effective peak limit of that stage(see cfr_peak_limit and cfr_pc_peak_limit_stageX_offset)
     * Valid Range is -10 to 0 (-1 dB to 0dB)
     */
    uint16_t cfr_pc_peak_canc_offset[4][3]; //[txChNo][stageNumber]

    // Always keep this as 0
    uint16_t cfr_input_gain_config[4]; //[txChNo]

    /** This parameter is relevant only when cfr_mode = 0x2 (W-CFR)
     * Specifies the type of window to use for W-CFR, encoded as:
     * 0x0 - - > 5-term Blackman Harris
     */
    uint8_t cfr_wcfr_window_type[4]; //[txChNo]

    /** PA output Closed Gain Control Mode.<br>
     * 0- Direct Control Mode<br>
     * 1- Temperature Look up table based gain control mode<br>
     */
    uint8_t openLoopGainControlModeSetting[4]; //[txChNo]

    /// Reserved
    uint32_t reserved[128]; //[numNo]

} afe77DpdSystemParamsStruct_t;

typedef int (*afeDpdSysParamWrapFunction)(uint8_t *dimArray, uint8_t *valByteArray);
extern afeDpdSysParamWrapFunction dpdWrapperFunctionTable[AFE_DPD_NUM_PARAMS];

int set_dpd_dpdEn(uint8_t val);
int get_dpd_dpdEn(uint8_t *val);
int set_dpd_dpdEstimMode(uint8_t val);
int get_dpd_dpdEstimMode(uint8_t *val);
int set_dpd_dpdCaptureTriggerMode(uint8_t val);
int get_dpd_dpdCaptureTriggerMode(uint8_t *val);
int set_dpd_dpdTrackingChannelEn(uint8_t val);
int get_dpd_dpdTrackingChannelEn(uint8_t *val);
int set_dpd_dpdModelNumber(uint8_t txChNo, uint16_t val);
int get_dpd_dpdModelNumber(uint8_t txChNo, uint16_t *val);
int set_dpd_dpdLoopbackDelayValue(uint8_t txChNo, uint32_t val);
int get_dpd_dpdLoopbackDelayValue(uint8_t txChNo, uint32_t *val);
int set_dpd_enableTxGainControl(uint8_t val);
int get_dpd_enableTxGainControl(uint8_t *val);
int set_dpd_nominalInputPower(uint8_t txChNo, uint32_t val);
int get_dpd_nominalInputPower(uint8_t txChNo, uint32_t *val);
int set_dpd_fbDigdbfsForRatedPaPower(uint8_t txChNo, uint16_t val);
int get_dpd_fbDigdbfsForRatedPaPower(uint8_t txChNo, uint16_t *val);
int set_dpd_txDigdbfsForRatedPaPower(uint8_t txChNo, uint16_t val);
int get_dpd_txDigdbfsForRatedPaPower(uint8_t txChNo, uint16_t *val);
int set_dpd_dpdEstimInputGainVal(uint8_t txChNo, uint16_t val);
int get_dpd_dpdEstimInputGainVal(uint8_t txChNo, uint16_t *val);
int set_dpd_dpdCorrOutputGainVal(uint8_t txChNo, uint16_t val);
int get_dpd_dpdCorrOutputGainVal(uint8_t txChNo, uint16_t *val);
int set_dpd_txSignalPar(uint8_t txChNo, uint16_t val);
int get_dpd_txSignalPar(uint8_t txChNo, uint16_t *val);
int set_dpd_autoDeriveGainParams(uint8_t val);
int get_dpd_autoDeriveGainParams(uint8_t *val);
int set_dpd_paOutputPower(uint8_t txChNo, uint16_t val);
int get_dpd_paOutputPower(uint8_t txChNo, uint16_t *val);
int set_dpd_paGainNominal(uint8_t txChNo, uint16_t val);
int get_dpd_paGainNominal(uint8_t txChNo, uint16_t *val);
int set_dpd_paGainMin(uint8_t txChNo, uint16_t val);
int get_dpd_paGainMin(uint8_t txChNo, uint16_t *val);
int set_dpd_paGainMax(uint8_t txChNo, uint16_t val);
int get_dpd_paGainMax(uint8_t txChNo, uint16_t *val);
int set_dpd_txMatchingNwGain(uint8_t txChNo, uint16_t val);
int get_dpd_txMatchingNwGain(uint8_t txChNo, uint16_t *val);
int set_dpd_txCouplerGain(uint8_t txChNo, uint16_t val);
int get_dpd_txCouplerGain(uint8_t txChNo, uint16_t *val);
int set_dpd_txAttenuatorGain(uint8_t txChNo, uint16_t val);
int get_dpd_txAttenuatorGain(uint8_t txChNo, uint16_t *val);
int set_dpd_fbMatchingNwGain(uint8_t txChNo, uint16_t val);
int get_dpd_fbMatchingNwGain(uint8_t txChNo, uint16_t *val);
int set_dpd_cfr_mode(uint8_t txChNo, uint8_t val);
int get_dpd_cfr_mode(uint8_t txChNo, uint8_t *val);
int set_dpd_cfr_peak_limit(uint8_t txChNo, uint16_t val);
int get_dpd_cfr_peak_limit(uint8_t txChNo, uint16_t *val);
int set_dpd_cfr_peak_det_win_len(uint8_t txChNo, uint16_t val);
int get_dpd_cfr_peak_det_win_len(uint8_t txChNo, uint16_t *val);
int set_dpd_cfr_peak_min_separation(uint8_t txChNo, uint16_t val);
int get_dpd_cfr_peak_min_separation(uint8_t txChNo, uint16_t *val);
int set_dpd_cfr_pc_waveform_mode(uint8_t val);
int get_dpd_cfr_pc_waveform_mode(uint8_t *val);
int set_dpd_cfr_pc_osr_val_directInput(uint8_t cfrWaveformNo, uint8_t val);
int get_dpd_cfr_pc_osr_val_directInput(uint8_t cfrWaveformNo, uint8_t *val);
int set_dpd_cfr_pc_waveform_mask(uint8_t val);
int get_dpd_cfr_pc_waveform_mask(uint8_t *val);
int set_dpd_cfr_pc_waveform_sel(uint8_t val);
int get_dpd_cfr_pc_waveform_sel(uint8_t *val);
int set_dpd_cfr_pc_pulse_len(uint8_t cfrWaveformNo, uint16_t val);
int get_dpd_cfr_pc_pulse_len(uint8_t cfrWaveformNo, uint16_t *val);
int set_dpd_cfr_pc_is_conj_sym_mode(uint8_t cfrWaveformNo, uint8_t val);
int get_dpd_cfr_pc_is_conj_sym_mode(uint8_t cfrWaveformNo, uint8_t *val);
int set_dpd_cfr_pc_peak_location(uint8_t cfrWaveformNo, uint16_t val);
int get_dpd_cfr_pc_peak_location(uint8_t cfrWaveformNo, uint16_t *val);
int set_dpd_cfr_pc_autoConfig_osrVal(uint8_t txChNo, uint8_t val);
int get_dpd_cfr_pc_autoConfig_osrVal(uint8_t txChNo, uint8_t *val);
int set_dpd_cfr_pc_autoConfig_noOfCarriers(uint8_t txChNo, uint8_t val);
int get_dpd_cfr_pc_autoConfig_noOfCarriers(uint8_t txChNo, uint8_t *val);
int set_dpd_cfr_pc_autoConfig_bandwidthSel(uint8_t txChNo, uint8_t carrierNo, uint8_t val);
int get_dpd_cfr_pc_autoConfig_bandwidthSel(uint8_t txChNo, uint8_t carrierNo, uint8_t *val);
int set_dpd_cfr_pc_autoConfig_subCarrierSpacing(uint8_t txChNo, uint8_t carrierNo, uint8_t val);
int get_dpd_cfr_pc_autoConfig_subCarrierSpacing(uint8_t txChNo, uint8_t carrierNo, uint8_t *val);
int set_dpd_cfr_pc_autoConfig_relPower(uint8_t txChNo, uint8_t carrierNo, uint8_t val);
int get_dpd_cfr_pc_autoConfig_relPower(uint8_t txChNo, uint8_t carrierNo, uint8_t *val);
int set_dpd_cfr_pc_autoConfig_centerFreq(uint8_t txChNo, uint8_t carrierNo, uint32_t val);
int get_dpd_cfr_pc_autoConfig_centerFreq(uint8_t txChNo, uint8_t carrierNo, uint32_t *val);
int set_dpd_cfr_wcfr_window_length(uint8_t txChNo, uint16_t val);
int get_dpd_cfr_wcfr_window_length(uint8_t txChNo, uint16_t *val);
int set_dpd_cfr_wcfr_window_osr_val(uint8_t txChNo, uint8_t val);
int get_dpd_cfr_wcfr_window_osr_val(uint8_t txChNo, uint8_t *val);
int set_dpd_cfr_en_gain_and_sat(uint8_t txChNo, uint8_t val);
int get_dpd_cfr_en_gain_and_sat(uint8_t txChNo, uint8_t *val);
int set_dpd_cfr_gain_val(uint8_t txChNo, uint16_t val);
int get_dpd_cfr_gain_val(uint8_t txChNo, uint16_t *val);
int set_dpd_cfr_thresh_val(uint8_t txChNo, uint8_t val);
int get_dpd_cfr_thresh_val(uint8_t txChNo, uint8_t *val);
int set_dpd_cfr_pi_offset(uint16_t val);
int get_dpd_cfr_pi_offset(uint16_t *val);
int set_dpd_cfr_num_stage(uint8_t txChNo, uint8_t val);
int get_dpd_cfr_num_stage(uint8_t txChNo, uint8_t *val);
int set_dpd_cfr_pc_peak_limit_stage2_offset(uint8_t txChNo, uint16_t val);
int get_dpd_cfr_pc_peak_limit_stage2_offset(uint8_t txChNo, uint16_t *val);
int set_dpd_cfr_pc_peak_limit_stage3_offset(uint8_t txChNo, uint16_t val);
int get_dpd_cfr_pc_peak_limit_stage3_offset(uint8_t txChNo, uint16_t *val);
int set_dpd_cfr_pc_peak_canc_offset(uint8_t txChNo, uint8_t stageNumber, uint16_t val);
int get_dpd_cfr_pc_peak_canc_offset(uint8_t txChNo, uint8_t stageNumber, uint16_t *val);
int set_dpd_cfr_input_gain_config(uint8_t txChNo, uint16_t val);
int get_dpd_cfr_input_gain_config(uint8_t txChNo, uint16_t *val);
int set_dpd_cfr_wcfr_window_type(uint8_t txChNo, uint8_t val);
int get_dpd_cfr_wcfr_window_type(uint8_t txChNo, uint8_t *val);
int set_dpd_openLoopGainControlModeSetting(uint8_t txChNo, uint8_t val);
int get_dpd_openLoopGainControlModeSetting(uint8_t txChNo, uint8_t *val);
int set_dpd_reserved(uint8_t numNo, uint32_t val);
int get_dpd_reserved(uint8_t numNo, uint32_t *val);
int wrap_set_dpd_dpdEn(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_dpdEstimMode(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_dpdCaptureTriggerMode(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_dpdTrackingChannelEn(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_dpdModelNumber(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_dpdLoopbackDelayValue(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_enableTxGainControl(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_nominalInputPower(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_fbDigdbfsForRatedPaPower(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_txDigdbfsForRatedPaPower(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_dpdEstimInputGainVal(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_dpdCorrOutputGainVal(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_txSignalPar(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_autoDeriveGainParams(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_paOutputPower(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_paGainNominal(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_paGainMin(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_paGainMax(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_txMatchingNwGain(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_txCouplerGain(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_txAttenuatorGain(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_fbMatchingNwGain(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_cfr_mode(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_cfr_peak_limit(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_cfr_peak_det_win_len(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_cfr_peak_min_separation(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_cfr_pc_waveform_mode(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_cfr_pc_osr_val_directInput(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_cfr_pc_waveform_mask(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_cfr_pc_waveform_sel(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_cfr_pc_pulse_len(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_cfr_pc_is_conj_sym_mode(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_cfr_pc_peak_location(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_cfr_pc_autoConfig_osrVal(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_cfr_pc_autoConfig_noOfCarriers(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_cfr_pc_autoConfig_bandwidthSel(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_cfr_pc_autoConfig_subCarrierSpacing(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_cfr_pc_autoConfig_relPower(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_cfr_pc_autoConfig_centerFreq(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_cfr_wcfr_window_length(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_cfr_wcfr_window_osr_val(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_cfr_en_gain_and_sat(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_cfr_gain_val(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_cfr_thresh_val(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_cfr_pi_offset(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_cfr_num_stage(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_cfr_pc_peak_limit_stage2_offset(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_cfr_pc_peak_limit_stage3_offset(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_cfr_pc_peak_canc_offset(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_cfr_input_gain_config(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_cfr_wcfr_window_type(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_openLoopGainControlModeSetting(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dpd_reserved(uint8_t *dimArray, uint8_t *valByteArray);

const afe77DpdSystemParamsStruct_t *afeDpdGetParams(void);


#endif

#ifndef AFE_PAP_H
#define AFE_PAP_H

#include <stdint.h>

#ifndef AFE_RET_OK
#define AFE_RET_OK 0
#define AFE_RET_FAIL (-1)
#define AFE_RET_UNSUPPORTED (-2)
#endif

#define AFE_PAP_NUM_PARAMS 55U

typedef struct afe77DPapSystemParamsStructDef
{
    /// Enable PAP
    uint8_t enable;

    /* ############################################################*/
    /* ############### Moving Average Detector Config ###############*/
    /* ############################################################*/
    /// 0: Disable Moving Average based PAP detector.<br>1:Enable Moving Average based PAP detector.
    uint8_t maEnable;
    /// Number of samples in a window. Supported values: 0-No averaging; 1-16 (supported only when the interface rate is more than the interface rate < DAC Digital Clock/4); 2-32;3-64; 4-128 Samples.
    uint8_t maNumSample;
    /// Number of windows. Supported Range: 0 to 2**12-1
    uint16_t maWindowCntr;
    /// Window Counter Threshold. When the number of windows in a set of maWindowCntr windows have power above the power threshold. This should be lower than or equal to maWindowCntr. Supported Range: 0:2**12-1.
    uint16_t maWindowCntrTh;
    /// (-val/16) dbfs is the power threshold. Supported Range: 0-768
    uint16_t maThresh;

    /* ############################################################*/
    /* ############### High Pass Filter Detector Config ###############*/
    /* ############################################################*/

    /// 0: Disable High Pass Filter based PAP detector.<br>1:Enable High Pass Filter based PAP detector.
    uint8_t hpfEnable;
    /// Number of samples in a window. Supported values: 0-No averaging; 1-2 (supported only when the interface rate is more than the interface rate < DAC Digital Clock/4); 2-4;3-8; 4-16 Samples.
    uint8_t hpfNumSample;
    /// Number of windows. Supported Range: 0 to 2**12-1
    uint16_t hpfWindowCntr;
    /// Window Counter Threshold. When the number of windows in a set of maWindowCntr windows have filter trigger. This should be lower than maWindowCntr. Supported Range: 0:2**12-1.
    uint16_t hpfWindowCntrTh;
    /// (-val/16) dbfs is the power threshold. Supported Range: 0-768
    uint16_t hpfThresh;

    /* ############################################################*/
    /* ############### Average Power Detector Config ###############*/
    /* ############################################################*/
    /**
      *  Block Length for power measurement is 2^(this value+5) samples at DPD rate.<br>
         This is common for average power detector and power meter. Range is 0-12.
      * */
    uint8_t avgPwrBlkLen;

    /// Enable Average Power Detector. 0- Disable Power detector. 1- Enable average power detector
    uint8_t avgPwrEnable;
    /// Enable Average Power Meter. 0- Disable Power meter. 1- Enable average power meter.
    uint8_t powerMeterEnable;
    /// Average Power Trigger Detector. Threshold In 0.0625dB steps from 0 to -36dBFS. (-val/16) dbfs is the power threshold. Supported Range: 0-576
    uint16_t avgPwrTrigSetThresh;
    /// Average Power Trigger Detector. This is in terms of number of blocks. Supported range: 0 to 2^10-2. The window length is 1 more than the given value. If no window counter is required then counter and threshold both should be 0.
    uint16_t avgPwrTrigSetWindowCntr;
    /// Average Power Trigger Detector. This is in terms of number of blocks. Counter threshold. PAP triggers if number of blocks in which the power is greater than avgPwrTrigSetThresh is more than avgPwrTrigSetWindowCntrTh. Supported range is 0 to avgPwrTrigSetWindowCntr.
    uint16_t avgPwrTrigSetWindowCntrTh;
    /// Average Power Release Detector. Threshold In 0.0625dB steps from 0 to -36dBFS. (-val/16) dbfs is the power threshold. Supported Range: 0-576
    uint16_t avgPwrTrigRelThresh;
    /// Average Power Release Detector. This is in terms of number of blocks. Supported range: 0 to 2^10-2. The window length is 1 more than the given value. If no window counter is required then counter and threshold both should be 0.
    uint16_t avgPwrTrigRelWindowCntr;
    /// Average Power Release Detector. This is in terms of number of blocks. Counter threshold. <br>PAP releases trigger if number of blocks in which the power is greater than avgPwrTrigRelThresh is less than avgPwrTrigRelWindowCntrTh. Supported range is 0 to avgPwrRelWindowCntrB0.
    uint16_t avgPwrTrigRelWindowCntrTh;

    /* ############################################################*/
    /* ############### Average Peak Detector Config ###############*/
    /* ############################################################*/

    /// Enable Average Peak Detector
    uint8_t peakPwrEnable;
    /// Average Peak Trigger Detector. Threshold In 0.0625dB steps from 0 to -36dBFS. (-val/16) dbfs is the power threshold. Supported Range: 0-576
    uint16_t peakPwrTrigSetThresh;
    /// Average Peak Trigger Detector. Value of 1 refers to (2*ducFactorDpdTx/Fs) milli-seconds, where Fs is sampling rate in KHz. Supported range: 0 to 2^10-2. The window length is 1 more than the given value. If no window counter is required then counter and threshold both should be 0.
    uint16_t peakPwrTrigSetWindowCntr;
    /// Average Peak Trigger Detector.Counter threshold. Supported range is 0 to peakPwrTrigSetWindowCntr. PAP triggers if number of samples in which the instantaneous power is greater than peakPwrTrigSetThresh for more than peakPwrTrigSetWindowCntrTh samples in a window of peakPwrTrigSetWindowCntr samples.
    uint16_t peakPwrTrigSetWindowCntrTh;
    /// Average Peak Release Detector. Threshold In 0.0625dB steps from 0 to -36dBFS. (-val/16) dbfs is the power threshold. Supported Range: 0-576
    uint16_t peakPwrTrigRelThresh;
    /// Average Peak Release Detector. Supported range: 0 to peakPwrTrigRelThresh. The window length is 1 more than the given value. If no window counter is required then counter and threshold both should be 0.
    uint16_t peakPwrTrigRelWindowCntr;
    /// Average Peak Release Detector. Counter threshold. Supported range is 0 to peakPwrTrigRelWindowCntr. PAP releases triggers if number of samples in which the instantaneous power is greater than peakPwrTrigRelThresh for less than peakPwrTrigRelWindowCntrTh samples in a window of peakPwrTrigRelWindowCntr samples.
    uint16_t peakPwrTrigRelWindowCntrTh;

    /* ############################################################*/
    /* ############### PAP state machine Config ###############*/
    /* ############################################################*/
    /// Ramp Multiplication Mode 0 -  (1+Cosine)/2 profile; 1 -  Linear profile
    uint8_t multMode;
    /**
         * Starting Amplitude/Phase for Ramp down	<br>
            0 to 128 In <1.7u> format. <br>
            Value of 128 corresponds to unit amplitude for the linear profile<br>
            Value of 128 corresponds to pi/2 radians for the cosine profile
        */
    uint8_t rampDownStartVal;
    /**
         * Ending Amplitude/Phase for Ramp down	<br>
            0 to 128 In <1.7u> format. <br>
            Value of 128 corresponds to unit amplitude for the linear profile<br>
            Value of 128 corresponds to pi/2 radians for the cosine profile
    */
    uint8_t rampDownEndVal;
    /// Amplitude Step in Ramp down: Difference between successive amplitude values during Ramp Down in LGS mode.<br>Supported range is 1 to 127 in <0.7u> format.
    uint8_t attnStepSize;
    /// Time interval between amplitude step in Ramp down. Number of clock cycles to remain in particular amplitude during ramp-down before going to the next amplitude. Indicates time in cycles of Fs/4 clock. Can take values from 1 to 128
    uint8_t attnStepUpdateCycles;
    /// Delay from alarm going high to ramp down start. triggerToRampDown should be > sampleHoldToRampDownLgs. <br> Indicates time in cycles of Fs/4 clock.
    uint16_t triggerToRampDown;
    /// Delay from Last good sample hold to ramp down start
    uint16_t sampleHoldToRampDownLgs;

    /// Time delay in Wait State: Number of cycles the FSM should remain in the WAIT state. Indicates time in cycles of Fs/4 clocks.
    uint16_t waitCounter;

    /**
     * Starting Amplitude/Phase for Ramp up. 0 to 128 In <1.7u> format.
     *      Value of 128 corresponds to unit amplitude for the linear profile
     *     Value of 128 corresponds to pi/2 radians for the cosine profile
     */
    uint8_t rampUpStartVal;
    /**
     * Enfing Amplitude/Phase for Ramp up. 0 to 128 In <1.7u> format.
     *     Value of 128 corresponds to unit amplitude for the linear profile
     *    Value of 128 corresponds to pi/2 radians for the cosine profile
     */
    uint8_t rampUpEndVal;
    /// Amplitude Step in Ramp up: Difference between successive amplitude values during Ramp Up.<br> Can be from 1 to 127 in <0.7u> format.
    uint8_t gainStepSize;
    /**
     *  Time interval between amplitude step in Ramp up: Number of clock cycles to remain in a particular amplitude during ramp-up before going to the next amplitude.
     *    Indicates time in cycles of Fs/4 clock. Can take values from 1 to 128
     */
    uint8_t gainStepUpdateCycles;
    /// Delay from PAP trigger going down to start of ramp up. Indicates time in cycles of Fs/4 clock.
    uint16_t triggerClearToRampUp;
    /**
     * Detect PAP trigger in wait state<br>
     * If set '1' and an alarm comes during FSM 'WAIT' state, FSM goes to 'ATTN' state.<br>
     *  If set to '0', alarm during FSM 'WAIT' state is ignored."
     */
    uint8_t detectInWaitState;
    /**
     * Disable auto transition from Wait to Gain<br>
     * 0: Enable auto-transition from WAIT to GAIN state.<br>
     * 1: Disable auto-transition from WAIT to GAIN state.
     */
    uint8_t rampStickyMode;

    /// Enable for sample hold on PAP trigger.
    uint8_t sampleHoldEn;
    /// Programmable value for hold enable. 0-Hold actual data. 1-Hold custom Data.
    uint8_t progValueHoldEn;
    /// Value to hold on I
    uint16_t progValueHoldI;
    /// Value to hold on Q
    uint16_t progValueHoldQ;

    /// Enables the Saturation Ovr Detection. Do not change the default.
    uint8_t satOvrDetEn;
    /// Sat OVR Window Counter. Do not change the default.
    uint16_t satOvrWindowCntr;
    /// Sat OVR Window Counter Threshold. Do not change the default.
    uint16_t satOvrWindowCntrTh;
    /// Saturation overflow bits mask for PAP alarms Bit [0] = ovr_sat_duc Bit [1] = ovr_sat_inv_sinc Bit [2] = ovr_sat_lowif Bit [3] = ovr_sat_lo_leak_corr Bit [4] = ovr_sat_tx_if_mixer_dsa_corr Bit [5] = ovr_sat_rf_droop_corr Bit [6] = ovr_sat_dig_gain_ctrl Bit [7] = ovr_sat_iqmc_corr.  Do not change the default.
    uint8_t satOvrMask;
    /// Pulse width of PAP alarm going to GPIO. Takes value from 0 to 2^17-1. Indicates time in cycles of Fs.
    uint32_t alarmPulseGpio;

    /**
     * Mask other channels (bit-wise). The alarms of the bits set 1 would not trigger PAP. <br>
     *      Bit 0 for TX1<br>
     *      Bit 1 for TX2<br>
     *      Bit 2 for TX3<br>
     *      Bit 3 for TX4
     */
    uint8_t alarmChannelMask;

    /** A bit value 1 means, the alarm is masked to PAP trigger.
     * Bit  0: PLL Alarm-0
     * Bit  1: PLL Alarm-1
     * Bit  2: PLL Alarm-2
     * Bit  3: PLL Alarm-3
     * Bit  4: PLL Alarm-4
     * Bit  5: JESD Alarm
     * Bit  6: Should always be 1
     * Bit  7: Should always be 1
     * Bit  8: Interface PAP Detector Alarm
     * Bit  9: Should always be 0
     * Bit 10: Should always be 1
     * Bit 11: GPIO & CFR Alarm
     * Bit 12: Register Alarm
     */
    uint32_t alarmMask;

    /// Determines if the PAP Pin is sticky or non-sticky.  0:sticky, 1:dynamic
    uint8_t alarmPinDynamicMode;

    /// 0: Alarm pin goes low after the pulse extension.  1: Alarm pin goes low after the State Machine completes gain state and reaches idle state.
    uint8_t pulseAlarmMode;

} afe77DPapSystemParamsStruct_t;

typedef int (*afePapSysParamWrapFunction)(uint8_t *dimArray, uint8_t *valByteArray);
extern afePapSysParamWrapFunction papWrapperFunctionTable[AFE_PAP_NUM_PARAMS];

int set_pap_enable(uint8_t chSel, uint8_t val);
int get_pap_enable(uint8_t chNo, uint8_t *val);
int set_pap_maEnable(uint8_t chSel, uint8_t val);
int get_pap_maEnable(uint8_t chNo, uint8_t *val);
int set_pap_maNumSample(uint8_t chSel, uint8_t val);
int get_pap_maNumSample(uint8_t chNo, uint8_t *val);
int set_pap_maWindowCntr(uint8_t chSel, uint16_t val);
int get_pap_maWindowCntr(uint8_t chNo, uint16_t *val);
int set_pap_maWindowCntrTh(uint8_t chSel, uint16_t val);
int get_pap_maWindowCntrTh(uint8_t chNo, uint16_t *val);
int set_pap_maThresh(uint8_t chSel, uint16_t val);
int get_pap_maThresh(uint8_t chNo, uint16_t *val);
int set_pap_hpfEnable(uint8_t chSel, uint8_t val);
int get_pap_hpfEnable(uint8_t chNo, uint8_t *val);
int set_pap_hpfNumSample(uint8_t chSel, uint8_t val);
int get_pap_hpfNumSample(uint8_t chNo, uint8_t *val);
int set_pap_hpfWindowCntr(uint8_t chSel, uint16_t val);
int get_pap_hpfWindowCntr(uint8_t chNo, uint16_t *val);
int set_pap_hpfWindowCntrTh(uint8_t chSel, uint16_t val);
int get_pap_hpfWindowCntrTh(uint8_t chNo, uint16_t *val);
int set_pap_hpfThresh(uint8_t chSel, uint16_t val);
int get_pap_hpfThresh(uint8_t chNo, uint16_t *val);
int set_pap_avgPwrBlkLen(uint8_t chSel, uint8_t val);
int get_pap_avgPwrBlkLen(uint8_t chNo, uint8_t *val);
int set_pap_avgPwrEnable(uint8_t chSel, uint8_t val);
int get_pap_avgPwrEnable(uint8_t chNo, uint8_t *val);
int set_pap_powerMeterEnable(uint8_t chSel, uint8_t val);
int get_pap_powerMeterEnable(uint8_t chNo, uint8_t *val);
int set_pap_avgPwrTrigSetThresh(uint8_t chSel, uint16_t val);
int get_pap_avgPwrTrigSetThresh(uint8_t chNo, uint16_t *val);
int set_pap_avgPwrTrigSetWindowCntr(uint8_t chSel, uint16_t val);
int get_pap_avgPwrTrigSetWindowCntr(uint8_t chNo, uint16_t *val);
int set_pap_avgPwrTrigSetWindowCntrTh(uint8_t chSel, uint16_t val);
int get_pap_avgPwrTrigSetWindowCntrTh(uint8_t chNo, uint16_t *val);
int set_pap_avgPwrTrigRelThresh(uint8_t chSel, uint16_t val);
int get_pap_avgPwrTrigRelThresh(uint8_t chNo, uint16_t *val);
int set_pap_avgPwrTrigRelWindowCntr(uint8_t chSel, uint16_t val);
int get_pap_avgPwrTrigRelWindowCntr(uint8_t chNo, uint16_t *val);
int set_pap_avgPwrTrigRelWindowCntrTh(uint8_t chSel, uint16_t val);
int get_pap_avgPwrTrigRelWindowCntrTh(uint8_t chNo, uint16_t *val);
int set_pap_peakPwrEnable(uint8_t chSel, uint8_t val);
int get_pap_peakPwrEnable(uint8_t chNo, uint8_t *val);
int set_pap_peakPwrTrigSetThresh(uint8_t chSel, uint16_t val);
int get_pap_peakPwrTrigSetThresh(uint8_t chNo, uint16_t *val);
int set_pap_peakPwrTrigSetWindowCntr(uint8_t chSel, uint16_t val);
int get_pap_peakPwrTrigSetWindowCntr(uint8_t chNo, uint16_t *val);
int set_pap_peakPwrTrigSetWindowCntrTh(uint8_t chSel, uint16_t val);
int get_pap_peakPwrTrigSetWindowCntrTh(uint8_t chNo, uint16_t *val);
int set_pap_peakPwrTrigRelThresh(uint8_t chSel, uint16_t val);
int get_pap_peakPwrTrigRelThresh(uint8_t chNo, uint16_t *val);
int set_pap_peakPwrTrigRelWindowCntr(uint8_t chSel, uint16_t val);
int get_pap_peakPwrTrigRelWindowCntr(uint8_t chNo, uint16_t *val);
int set_pap_peakPwrTrigRelWindowCntrTh(uint8_t chSel, uint16_t val);
int get_pap_peakPwrTrigRelWindowCntrTh(uint8_t chNo, uint16_t *val);
int set_pap_multMode(uint8_t chSel, uint8_t val);
int get_pap_multMode(uint8_t chNo, uint8_t *val);
int set_pap_rampDownStartVal(uint8_t chSel, uint8_t val);
int get_pap_rampDownStartVal(uint8_t chNo, uint8_t *val);
int set_pap_rampDownEndVal(uint8_t chSel, uint8_t val);
int get_pap_rampDownEndVal(uint8_t chNo, uint8_t *val);
int set_pap_attnStepSize(uint8_t chSel, uint8_t val);
int get_pap_attnStepSize(uint8_t chNo, uint8_t *val);
int set_pap_attnStepUpdateCycles(uint8_t chSel, uint8_t val);
int get_pap_attnStepUpdateCycles(uint8_t chNo, uint8_t *val);
int set_pap_triggerToRampDown(uint8_t chSel, uint16_t val);
int get_pap_triggerToRampDown(uint8_t chNo, uint16_t *val);
int set_pap_sampleHoldToRampDownLgs(uint8_t chSel, uint16_t val);
int get_pap_sampleHoldToRampDownLgs(uint8_t chNo, uint16_t *val);
int set_pap_waitCounter(uint8_t chSel, uint16_t val);
int get_pap_waitCounter(uint8_t chNo, uint16_t *val);
int set_pap_rampUpStartVal(uint8_t chSel, uint8_t val);
int get_pap_rampUpStartVal(uint8_t chNo, uint8_t *val);
int set_pap_rampUpEndVal(uint8_t chSel, uint8_t val);
int get_pap_rampUpEndVal(uint8_t chNo, uint8_t *val);
int set_pap_gainStepSize(uint8_t chSel, uint8_t val);
int get_pap_gainStepSize(uint8_t chNo, uint8_t *val);
int set_pap_gainStepUpdateCycles(uint8_t chSel, uint8_t val);
int get_pap_gainStepUpdateCycles(uint8_t chNo, uint8_t *val);
int set_pap_triggerClearToRampUp(uint8_t chSel, uint16_t val);
int get_pap_triggerClearToRampUp(uint8_t chNo, uint16_t *val);
int set_pap_detectInWaitState(uint8_t chSel, uint8_t val);
int get_pap_detectInWaitState(uint8_t chNo, uint8_t *val);
int set_pap_rampStickyMode(uint8_t chSel, uint8_t val);
int get_pap_rampStickyMode(uint8_t chNo, uint8_t *val);
int set_pap_sampleHoldEn(uint8_t chSel, uint8_t val);
int get_pap_sampleHoldEn(uint8_t chNo, uint8_t *val);
int set_pap_progValueHoldEn(uint8_t chSel, uint8_t val);
int get_pap_progValueHoldEn(uint8_t chNo, uint8_t *val);
int set_pap_progValueHoldI(uint8_t chSel, uint16_t val);
int get_pap_progValueHoldI(uint8_t chNo, uint16_t *val);
int set_pap_progValueHoldQ(uint8_t chSel, uint16_t val);
int get_pap_progValueHoldQ(uint8_t chNo, uint16_t *val);
int set_pap_satOvrDetEn(uint8_t chSel, uint8_t val);
int get_pap_satOvrDetEn(uint8_t chNo, uint8_t *val);
int set_pap_satOvrWindowCntr(uint8_t chSel, uint16_t val);
int get_pap_satOvrWindowCntr(uint8_t chNo, uint16_t *val);
int set_pap_satOvrWindowCntrTh(uint8_t chSel, uint16_t val);
int get_pap_satOvrWindowCntrTh(uint8_t chNo, uint16_t *val);
int set_pap_satOvrMask(uint8_t chSel, uint8_t val);
int get_pap_satOvrMask(uint8_t chNo, uint8_t *val);
int set_pap_alarmPulseGpio(uint8_t chSel, uint32_t val);
int get_pap_alarmPulseGpio(uint8_t chNo, uint32_t *val);
int set_pap_alarmChannelMask(uint8_t chSel, uint8_t val);
int get_pap_alarmChannelMask(uint8_t chNo, uint8_t *val);
int set_pap_alarmMask(uint8_t chSel, uint32_t val);
int get_pap_alarmMask(uint8_t chNo, uint32_t *val);
int set_pap_alarmPinDynamicMode(uint8_t chSel, uint8_t val);
int get_pap_alarmPinDynamicMode(uint8_t chNo, uint8_t *val);
int set_pap_pulseAlarmMode(uint8_t chSel, uint8_t val);
int get_pap_pulseAlarmMode(uint8_t chNo, uint8_t *val);
int wrap_set_pap_enable(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_maEnable(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_maNumSample(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_maWindowCntr(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_maWindowCntrTh(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_maThresh(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_hpfEnable(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_hpfNumSample(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_hpfWindowCntr(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_hpfWindowCntrTh(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_hpfThresh(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_avgPwrBlkLen(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_avgPwrEnable(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_powerMeterEnable(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_avgPwrTrigSetThresh(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_avgPwrTrigSetWindowCntr(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_avgPwrTrigSetWindowCntrTh(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_avgPwrTrigRelThresh(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_avgPwrTrigRelWindowCntr(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_avgPwrTrigRelWindowCntrTh(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_peakPwrEnable(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_peakPwrTrigSetThresh(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_peakPwrTrigSetWindowCntr(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_peakPwrTrigSetWindowCntrTh(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_peakPwrTrigRelThresh(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_peakPwrTrigRelWindowCntr(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_peakPwrTrigRelWindowCntrTh(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_multMode(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_rampDownStartVal(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_rampDownEndVal(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_attnStepSize(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_attnStepUpdateCycles(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_triggerToRampDown(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_sampleHoldToRampDownLgs(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_waitCounter(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_rampUpStartVal(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_rampUpEndVal(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_gainStepSize(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_gainStepUpdateCycles(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_triggerClearToRampUp(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_detectInWaitState(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_rampStickyMode(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_sampleHoldEn(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_progValueHoldEn(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_progValueHoldI(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_progValueHoldQ(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_satOvrDetEn(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_satOvrWindowCntr(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_satOvrWindowCntrTh(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_satOvrMask(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_alarmPulseGpio(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_alarmChannelMask(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_alarmMask(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_alarmPinDynamicMode(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pap_pulseAlarmMode(uint8_t *dimArray, uint8_t *valByteArray);

const afe77DPapSystemParamsStruct_t *afePapGetParams(void);


#endif

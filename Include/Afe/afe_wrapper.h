#ifndef AFE_WRAPPER_H
#define AFE_WRAPPER_H

#include <stdint.h>

/* Wrapper dispatch function type used by the Linux AFE port. */
/* Wrapper dispatch function type used by the Linux AFE port. */
typedef int (*afeSysParamWrapFunction)(
    uint8_t *dimArray,
    uint8_t *valByteArray
);

int wrap_set_chipId(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_chipVersion(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_fwPatchSize(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_spiInUseForPllAccess(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_X(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_spiMode(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_rxEnable(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_fbEnable(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_txEnable(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_FRef(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_Fs(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pllMuxModes(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_pllLo(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_usePllExternalLoClock(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_halfRateModeRx(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_halfRateModeFb(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_halfRateModeTx(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_mode2t2r(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_RRFMode(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_useSpiSysref(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_continuousSysref(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_jesdLoopbackEn(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_rxToTxPostDigLoopbackEn(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_rxToTxPostDigLoopbackMux(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_jesdLvdsSync(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_syncLoopBack(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_executeLinkUpSequenceSeparately(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_serdesFirmware(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_doSerdesAdaptationSeparately(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_serdesTxLanePolarity(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_serdesAcCoupling(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_serdesTxPreCursor(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_serdesTxPostCursor(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_serdesTxMainCursor(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_serdesRxLanePolarity(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_serdesManualCTLEEn(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_serdesManualCTLE(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_jesdTxSystemMode(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_jesdTxProtocol(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_LMFSHdRx_L(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_LMFSHdRx_M(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_LMFSHdRx_F(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_LMFSHdRx_S(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_LMFSHdRx_Hd(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_LMFSHdRx_Misc(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_LMFSHdFb_L(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_LMFSHdFb_M(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_LMFSHdFb_F(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_LMFSHdFb_S(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_LMFSHdFb_Hd(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_LMFSHdFb_Misc(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_jesdTxLaneMux(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_rxJesdTxScr(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_fbJesdTxScr(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_rxJesdTxK(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_fbJesdTxK(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_rxJesdTxSyncMux(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_fbJesdTxSyncMux(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_setIlaParams(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_rxJesdTxIlaM(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_fbJesdTxIlaM(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_rxJesdTxIlaL(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_fbJesdTxIlaL(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_jesdTxIlaLid(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_rxJesdTxLmfcCounter(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_fbJesdTxLmfcCounter(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_jesdRxInitLmfcCounter(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_fbDataMux(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_rxDataMux(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_jesdSendZeroesInTddOff(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_jesdRxProtocol(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_LMFSHdTx_L(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_LMFSHdTx_M(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_LMFSHdTx_F(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_LMFSHdTx_S(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_LMFSHdTx_Hd(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_LMFSHdTx_Misc(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_jesdRxLaneMux(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_jesdRxRbd(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_jesdRxScr(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_jesdRxK(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_jesdRxSyncMux(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_txDataMux(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_ddcFactorRx(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_ddcFactorFb(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_ddcFactorDpdFb(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_fbNco(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_ducFactorTx(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_ducFactorDpdTx(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_txLowIfModeEn(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_rxLowIfModeEn(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_fbLowIfModeEn(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_txLowIfNco(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_rxLowIfNco(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_fbLowIfNco(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_setTxLoFbNcoFreqForTxCalib(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_txFbMuxConnectionMode(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_txFbMuxControlMode(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_txFbMuxChannelMap(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_enableRxDsaFactoryCal(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_enableTxDsaFactoryCal(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_enableTxIqmcLolPowerUpCorr(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_enableRxIqmcLolPowerUpCorr(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_txDsaCalibMode(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_rxDsaCalibMode(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_enableTxIqmcLolTrackingCorr(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_enableRxIqmcLolTrackingCorr(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_enableTxIqmcLolHostUpdateMode(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_txIqmcExternalDelayValue(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_txIqmcFullBandEstimation(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_enableTxSigGen(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_enableReliabilityDetector(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_txDsaUpdateMode(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_txDsaGainStepDelay(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_defaultRxDsa(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_defaultTxAnaDigDsa(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_defaultFbDsa(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_fbDsaPerTxEn(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_fbDsaPerTx(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_intPinsParams(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_enableRxCalibTddMode(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_enableTxCalibTddMode(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_fbNcoSelPerTx(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_dacJesdAlarmToPapMuxMode(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_doSteadyStateTriggerSeparately(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_fbToJesdEnable(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_rxGainSwapEn(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_txGainSwapEn(uint8_t *dimArray, uint8_t *valByteArray);
int wrap_set_reserved(uint8_t *dimArray, uint8_t *valByteArray);


/* =========================================================
 * Wrapper Function Table
 * ========================================================= */

#define AFE_NUM_PARAMS 129

extern afeSysParamWrapFunction wrapperFunctionTable[AFE_NUM_PARAMS];

#endif /* AFE_WRAPPER_H */

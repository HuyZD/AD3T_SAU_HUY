#ifndef AFE_AGC_H
#define AFE_AGC_H

#include <stdint.h>

#define AFE77D_NUM_AGC_PARAMS 40U
#define AFE_AGC_NUM_RX_CHANNELS 4U

typedef struct
{
    uint8_t thresholdSa;
    uint32_t windowLenSa;
    uint8_t stepSizeSa;
    uint8_t numHitsSa;
    uint8_t enableSa;
    uint8_t thresholdBa;
    uint32_t windowLenBa;
    uint8_t stepSizeBa;
    uint8_t numHitsBa;
    uint8_t enableBa;
    uint8_t thresholdSd;
    uint32_t windowLenSd;
    uint8_t numHitsSd;
    uint8_t stepSizeSd;
    uint8_t enableSd;
    uint8_t thresholdBd;
    uint32_t windowLenBd;
    uint8_t stepSizeBd;
    uint8_t numHitsBd;
    uint8_t enableBd;
    uint8_t enableEl;
    uint8_t lnabypassGain;
    uint8_t gainMargin;
    uint8_t dgcEnable;
    uint8_t dgcMode;
    uint8_t coarseIndexBits;
    uint8_t coarseStep;
    uint8_t floatingPointMode;
    uint8_t floatingPointFormat;
    uint8_t enableIa;
    uint8_t gainControl;
    uint16_t extLnaBlankingTime;
    uint8_t thresholdPa;
    uint32_t windowLenPa;
    uint8_t stepSizePa;
    uint8_t enablePa;
    uint8_t thresholdPd;
    uint32_t windowLenPd;
    uint8_t stepSizePd;
    uint8_t enablePd;
} afe_agc_params_t;

typedef int (*afeAgcSysParamWrapFunction)(uint8_t *dimArray, uint8_t *valByteArray);

extern afeAgcSysParamWrapFunction agcWrapperFunctionTable[AFE77D_NUM_AGC_PARAMS];

/* Current Linux-side AGC parameter state. */
const afe_agc_params_t *afeAgcGetParams(void);

/* AGC setter/getter functions ported from TI. */
int afe_set_agc_thresholdSa(uint8_t chSel, uint8_t val);
int afe_set_agc_windowLenSa(uint8_t chSel, uint32_t val);
int afe_set_agc_stepSizeSa(uint8_t chSel, uint8_t val);
int afe_set_agc_numHitsSa(uint8_t chSel, uint8_t val);
int afe_set_agc_enableSa(uint8_t chSel, uint8_t val);
int afe_set_agc_thresholdBa(uint8_t chSel, uint8_t val);
int afe_set_agc_windowLenBa(uint8_t chSel, uint32_t val);
int afe_set_agc_stepSizeBa(uint8_t chSel, uint8_t val);
int afe_set_agc_numHitsBa(uint8_t chSel, uint8_t val);
int afe_set_agc_enableBa(uint8_t chSel, uint8_t val);
int afe_set_agc_thresholdSd(uint8_t chSel, uint8_t val);
int afe_set_agc_windowLenSd(uint8_t chSel, uint32_t val);
int afe_set_agc_numHitsSd(uint8_t chSel, uint8_t val);
int afe_set_agc_stepSizeSd(uint8_t chSel, uint8_t val);
int afe_set_agc_enableSd(uint8_t chSel, uint8_t val);
int afe_set_agc_thresholdBd(uint8_t chSel, uint8_t val);
int afe_set_agc_windowLenBd(uint8_t chSel, uint32_t val);
int afe_set_agc_stepSizeBd(uint8_t chSel, uint8_t val);
int afe_set_agc_numHitsBd(uint8_t chSel, uint8_t val);
int afe_set_agc_enableBd(uint8_t chSel, uint8_t val);
int afe_set_agc_enableEl(uint8_t chSel, uint8_t val);
int afe_set_agc_lnabypassGain(uint8_t chSel, uint8_t val);
int afe_set_agc_gainMargin(uint8_t chSel, uint8_t val);
int afe_set_agc_dgcEnable(uint8_t chSel, uint8_t val);
int afe_set_agc_dgcMode(uint8_t chSel, uint8_t val);
int afe_set_agc_coarseIndexBits(uint8_t chSel, uint8_t val);
int afe_set_agc_coarseStep(uint8_t chSel, uint8_t val);
int afe_set_agc_floatingPointMode(uint8_t chSel, uint8_t val);
int afe_set_agc_floatingPointFormat(uint8_t chSel, uint8_t val);
int afe_set_agc_enableIa(uint8_t chSel, uint8_t val);
int afe_set_agc_gainControl(uint8_t chSel, uint8_t val);
int afe_set_agc_extLnaBlankingTime(uint8_t chSel, uint16_t val);
int afe_set_agc_thresholdPa(uint8_t chSel, uint8_t val);
int afe_set_agc_windowLenPa(uint8_t chSel, uint32_t val);
int afe_set_agc_stepSizePa(uint8_t chSel, uint8_t val);
int afe_set_agc_enablePa(uint8_t chSel, uint8_t val);
int afe_set_agc_thresholdPd(uint8_t chSel, uint8_t val);
int afe_set_agc_windowLenPd(uint8_t chSel, uint32_t val);
int afe_set_agc_stepSizePd(uint8_t chSel, uint8_t val);
int afe_set_agc_enablePd(uint8_t chSel, uint8_t val);
int afe_get_agc_thresholdSa(uint8_t chNo, uint8_t *val);
int afe_get_agc_windowLenSa(uint8_t chNo, uint32_t *val);
int afe_get_agc_stepSizeSa(uint8_t chNo, uint8_t *val);
int afe_get_agc_numHitsSa(uint8_t chNo, uint8_t *val);
int afe_get_agc_enableSa(uint8_t chNo, uint8_t *val);
int afe_get_agc_thresholdBa(uint8_t chNo, uint8_t *val);
int afe_get_agc_windowLenBa(uint8_t chNo, uint32_t *val);
int afe_get_agc_stepSizeBa(uint8_t chNo, uint8_t *val);
int afe_get_agc_numHitsBa(uint8_t chNo, uint8_t *val);
int afe_get_agc_enableBa(uint8_t chNo, uint8_t *val);
int afe_get_agc_thresholdSd(uint8_t chNo, uint8_t *val);
int afe_get_agc_windowLenSd(uint8_t chNo, uint32_t *val);
int afe_get_agc_numHitsSd(uint8_t chNo, uint8_t *val);
int afe_get_agc_stepSizeSd(uint8_t chNo, uint8_t *val);
int afe_get_agc_enableSd(uint8_t chNo, uint8_t *val);
int afe_get_agc_thresholdBd(uint8_t chNo, uint8_t *val);
int afe_get_agc_windowLenBd(uint8_t chNo, uint32_t *val);
int afe_get_agc_stepSizeBd(uint8_t chNo, uint8_t *val);
int afe_get_agc_numHitsBd(uint8_t chNo, uint8_t *val);
int afe_get_agc_enableBd(uint8_t chNo, uint8_t *val);
int afe_get_agc_enableEl(uint8_t chNo, uint8_t *val);
int afe_get_agc_lnabypassGain(uint8_t chNo, uint8_t *val);
int afe_get_agc_gainMargin(uint8_t chNo, uint8_t *val);
int afe_get_agc_dgcEnable(uint8_t chNo, uint8_t *val);
int afe_get_agc_dgcMode(uint8_t chNo, uint8_t *val);
int afe_get_agc_coarseIndexBits(uint8_t chNo, uint8_t *val);
int afe_get_agc_coarseStep(uint8_t chNo, uint8_t *val);
int afe_get_agc_floatingPointMode(uint8_t chNo, uint8_t *val);
int afe_get_agc_floatingPointFormat(uint8_t chNo, uint8_t *val);
int afe_get_agc_enableIa(uint8_t chNo, uint8_t *val);
int afe_get_agc_gainControl(uint8_t chNo, uint8_t *val);
int afe_get_agc_extLnaBlankingTime(uint8_t chNo, uint16_t *val);
int afe_get_agc_thresholdPa(uint8_t chNo, uint8_t *val);
int afe_get_agc_windowLenPa(uint8_t chNo, uint32_t *val);
int afe_get_agc_stepSizePa(uint8_t chNo, uint8_t *val);
int afe_get_agc_enablePa(uint8_t chNo, uint8_t *val);
int afe_get_agc_thresholdPd(uint8_t chNo, uint8_t *val);
int afe_get_agc_windowLenPd(uint8_t chNo, uint32_t *val);
int afe_get_agc_stepSizePd(uint8_t chNo, uint8_t *val);
int afe_get_agc_enablePd(uint8_t chNo, uint8_t *val);

/* AGC wrapper functions ported from TI. */
int afe_wrap_set_agc_thresholdSa(uint8_t *dimArray, uint8_t *valByteArray);
int afe_wrap_set_agc_windowLenSa(uint8_t *dimArray, uint8_t *valByteArray);
int afe_wrap_set_agc_stepSizeSa(uint8_t *dimArray, uint8_t *valByteArray);
int afe_wrap_set_agc_numHitsSa(uint8_t *dimArray, uint8_t *valByteArray);
int afe_wrap_set_agc_enableSa(uint8_t *dimArray, uint8_t *valByteArray);
int afe_wrap_set_agc_thresholdBa(uint8_t *dimArray, uint8_t *valByteArray);
int afe_wrap_set_agc_windowLenBa(uint8_t *dimArray, uint8_t *valByteArray);
int afe_wrap_set_agc_stepSizeBa(uint8_t *dimArray, uint8_t *valByteArray);
int afe_wrap_set_agc_numHitsBa(uint8_t *dimArray, uint8_t *valByteArray);
int afe_wrap_set_agc_enableBa(uint8_t *dimArray, uint8_t *valByteArray);
int afe_wrap_set_agc_thresholdSd(uint8_t *dimArray, uint8_t *valByteArray);
int afe_wrap_set_agc_windowLenSd(uint8_t *dimArray, uint8_t *valByteArray);
int afe_wrap_set_agc_numHitsSd(uint8_t *dimArray, uint8_t *valByteArray);
int afe_wrap_set_agc_stepSizeSd(uint8_t *dimArray, uint8_t *valByteArray);
int afe_wrap_set_agc_enableSd(uint8_t *dimArray, uint8_t *valByteArray);
int afe_wrap_set_agc_thresholdBd(uint8_t *dimArray, uint8_t *valByteArray);
int afe_wrap_set_agc_windowLenBd(uint8_t *dimArray, uint8_t *valByteArray);
int afe_wrap_set_agc_stepSizeBd(uint8_t *dimArray, uint8_t *valByteArray);
int afe_wrap_set_agc_numHitsBd(uint8_t *dimArray, uint8_t *valByteArray);
int afe_wrap_set_agc_enableBd(uint8_t *dimArray, uint8_t *valByteArray);
int afe_wrap_set_agc_enableEl(uint8_t *dimArray, uint8_t *valByteArray);
int afe_wrap_set_agc_lnabypassGain(uint8_t *dimArray, uint8_t *valByteArray);
int afe_wrap_set_agc_gainMargin(uint8_t *dimArray, uint8_t *valByteArray);
int afe_wrap_set_agc_dgcEnable(uint8_t *dimArray, uint8_t *valByteArray);
int afe_wrap_set_agc_dgcMode(uint8_t *dimArray, uint8_t *valByteArray);
int afe_wrap_set_agc_coarseIndexBits(uint8_t *dimArray, uint8_t *valByteArray);
int afe_wrap_set_agc_coarseStep(uint8_t *dimArray, uint8_t *valByteArray);
int afe_wrap_set_agc_floatingPointMode(uint8_t *dimArray, uint8_t *valByteArray);
int afe_wrap_set_agc_floatingPointFormat(uint8_t *dimArray, uint8_t *valByteArray);
int afe_wrap_set_agc_enableIa(uint8_t *dimArray, uint8_t *valByteArray);
int afe_wrap_set_agc_gainControl(uint8_t *dimArray, uint8_t *valByteArray);
int afe_wrap_set_agc_extLnaBlankingTime(uint8_t *dimArray, uint8_t *valByteArray);
int afe_wrap_set_agc_thresholdPa(uint8_t *dimArray, uint8_t *valByteArray);
int afe_wrap_set_agc_windowLenPa(uint8_t *dimArray, uint8_t *valByteArray);
int afe_wrap_set_agc_stepSizePa(uint8_t *dimArray, uint8_t *valByteArray);
int afe_wrap_set_agc_enablePa(uint8_t *dimArray, uint8_t *valByteArray);
int afe_wrap_set_agc_thresholdPd(uint8_t *dimArray, uint8_t *valByteArray);
int afe_wrap_set_agc_windowLenPd(uint8_t *dimArray, uint8_t *valByteArray);
int afe_wrap_set_agc_stepSizePd(uint8_t *dimArray, uint8_t *valByteArray);
int afe_wrap_set_agc_enablePd(uint8_t *dimArray, uint8_t *valByteArray);

#endif /* AFE_AGC_H */

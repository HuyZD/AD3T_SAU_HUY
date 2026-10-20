/*
 * AGC setter/getter implementation.
 * Logic is ported from TI agcParamsSetterGetter.c; only Linux context
 * (global state and channel remap storage) is adapted.
 */

#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "afe.h"
#include "afe_agc.h"

static afe_agc_params_t afe_agc_params[AFE_AGC_NUM_RX_CHANNELS];
static uint8_t afe_agc_rx_channel_remap[AFE_AGC_NUM_RX_CHANNELS] = {0, 1, 2, 3};

static uint8_t afe_agc_remap_sel(uint8_t chSel)
{
    uint8_t mapped = 0;
    uint8_t chNo;

    for (chNo = 0; chNo < AFE_AGC_NUM_RX_CHANNELS; chNo++)
    {
        if (((chSel >> chNo) & 1U) != 0U)
        {
            mapped |= (uint8_t)(1U << afe_agc_rx_channel_remap[chNo]);
        }
    }

    return mapped;
}

static uint8_t afe_agc_remap_no(uint8_t chNo)
{
    if (chNo >= AFE_AGC_NUM_RX_CHANNELS)
        return chNo;

    return afe_agc_rx_channel_remap[chNo];
}

const afe_agc_params_t *afeAgcGetParams(void)
{
    return afe_agc_params;
}

/**
    @brief Set AFE Parameter thresholdSa
    @details Set AFE Parameter thresholdSa
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chSel Bit-Wise Channel select
    @param val Value to be set
    @return Returns if the function execution passed or failed.
*/
int afe_set_agc_thresholdSa(uint8_t chSel, uint8_t val)
{
    chSel = afe_agc_remap_sel(chSel);
    for (uint8_t chNo = 0; chNo < AFE_AGC_NUM_RX_CHANNELS; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_agc_params[chNo].thresholdSa = val;
        }
    }
    return AFE_RET_OK;
}

/**
    @brief Get AFE Parameter thresholdSa
    @details Get AFE Parameter thresholdSa
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chNo Channel Number
    @param val Value Pointer return
    @return Returns if the function execution passed or failed.*/
int afe_get_agc_thresholdSa(uint8_t chNo, uint8_t *val)
{
    chNo = afe_agc_remap_no(chNo);
    *val = afe_agc_params[chNo].thresholdSa;
    return AFE_RET_OK;
}

/**
    @brief Set AFE Parameter windowLenSa
    @details Set AFE Parameter windowLenSa
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chSel Bit-Wise Channel select
    @param val Value to be set
    @return Returns if the function execution passed or failed.
*/
int afe_set_agc_windowLenSa(uint8_t chSel, uint32_t val)
{
    chSel = afe_agc_remap_sel(chSel);
    for (uint8_t chNo = 0; chNo < AFE_AGC_NUM_RX_CHANNELS; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_agc_params[chNo].windowLenSa = val;
        }
    }
    return AFE_RET_OK;
}

/**
    @brief Get AFE Parameter windowLenSa
    @details Get AFE Parameter windowLenSa
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chNo Channel Number
    @param val Value Pointer return
    @return Returns if the function execution passed or failed.*/
int afe_get_agc_windowLenSa(uint8_t chNo, uint32_t *val)
{
    chNo = afe_agc_remap_no(chNo);
    *val = afe_agc_params[chNo].windowLenSa;
    return AFE_RET_OK;
}

/**
    @brief Set AFE Parameter stepSizeSa
    @details Set AFE Parameter stepSizeSa
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chSel Bit-Wise Channel select
    @param val Value to be set
    @return Returns if the function execution passed or failed.
*/
int afe_set_agc_stepSizeSa(uint8_t chSel, uint8_t val)
{
    chSel = afe_agc_remap_sel(chSel);
    for (uint8_t chNo = 0; chNo < AFE_AGC_NUM_RX_CHANNELS; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_agc_params[chNo].stepSizeSa = val;
        }
    }
    return AFE_RET_OK;
}

/**
    @brief Get AFE Parameter stepSizeSa
    @details Get AFE Parameter stepSizeSa
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chNo Channel Number
    @param val Value Pointer return
    @return Returns if the function execution passed or failed.*/
int afe_get_agc_stepSizeSa(uint8_t chNo, uint8_t *val)
{
    chNo = afe_agc_remap_no(chNo);
    *val = afe_agc_params[chNo].stepSizeSa;
    return AFE_RET_OK;
}

/**
    @brief Set AFE Parameter numHitsSa
    @details Set AFE Parameter numHitsSa
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chSel Bit-Wise Channel select
    @param val Value to be set
    @return Returns if the function execution passed or failed.
*/
int afe_set_agc_numHitsSa(uint8_t chSel, uint8_t val)
{
    chSel = afe_agc_remap_sel(chSel);
    for (uint8_t chNo = 0; chNo < AFE_AGC_NUM_RX_CHANNELS; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_agc_params[chNo].numHitsSa = val;
        }
    }
    return AFE_RET_OK;
}

/**
    @brief Get AFE Parameter numHitsSa
    @details Get AFE Parameter numHitsSa
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chNo Channel Number
    @param val Value Pointer return
    @return Returns if the function execution passed or failed.*/
int afe_get_agc_numHitsSa(uint8_t chNo, uint8_t *val)
{
    chNo = afe_agc_remap_no(chNo);
    *val = afe_agc_params[chNo].numHitsSa;
    return AFE_RET_OK;
}

/**
    @brief Set AFE Parameter enableSa
    @details Set AFE Parameter enableSa
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chSel Bit-Wise Channel select
    @param val Value to be set
    @return Returns if the function execution passed or failed.
*/
int afe_set_agc_enableSa(uint8_t chSel, uint8_t val)
{
    chSel = afe_agc_remap_sel(chSel);
    for (uint8_t chNo = 0; chNo < AFE_AGC_NUM_RX_CHANNELS; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_agc_params[chNo].enableSa = val;
        }
    }
    return AFE_RET_OK;
}

/**
    @brief Get AFE Parameter enableSa
    @details Get AFE Parameter enableSa
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chNo Channel Number
    @param val Value Pointer return
    @return Returns if the function execution passed or failed.*/
int afe_get_agc_enableSa(uint8_t chNo, uint8_t *val)
{
    chNo = afe_agc_remap_no(chNo);
    *val = afe_agc_params[chNo].enableSa;
    return AFE_RET_OK;
}

/**
    @brief Set AFE Parameter thresholdBa
    @details Set AFE Parameter thresholdBa
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chSel Bit-Wise Channel select
    @param val Value to be set
    @return Returns if the function execution passed or failed.
*/
int afe_set_agc_thresholdBa(uint8_t chSel, uint8_t val)
{
    chSel = afe_agc_remap_sel(chSel);
    for (uint8_t chNo = 0; chNo < AFE_AGC_NUM_RX_CHANNELS; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_agc_params[chNo].thresholdBa = val;
        }
    }
    return AFE_RET_OK;
}

/**
    @brief Get AFE Parameter thresholdBa
    @details Get AFE Parameter thresholdBa
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chNo Channel Number
    @param val Value Pointer return
    @return Returns if the function execution passed or failed.*/
int afe_get_agc_thresholdBa(uint8_t chNo, uint8_t *val)
{
    chNo = afe_agc_remap_no(chNo);
    *val = afe_agc_params[chNo].thresholdBa;
    return AFE_RET_OK;
}

/**
    @brief Set AFE Parameter windowLenBa
    @details Set AFE Parameter windowLenBa
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chSel Bit-Wise Channel select
    @param val Value to be set
    @return Returns if the function execution passed or failed.
*/
int afe_set_agc_windowLenBa(uint8_t chSel, uint32_t val)
{
    chSel = afe_agc_remap_sel(chSel);
    for (uint8_t chNo = 0; chNo < AFE_AGC_NUM_RX_CHANNELS; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_agc_params[chNo].windowLenBa = val;
        }
    }
    return AFE_RET_OK;
}

/**
    @brief Get AFE Parameter windowLenBa
    @details Get AFE Parameter windowLenBa
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chNo Channel Number
    @param val Value Pointer return
    @return Returns if the function execution passed or failed.*/
int afe_get_agc_windowLenBa(uint8_t chNo, uint32_t *val)
{
    chNo = afe_agc_remap_no(chNo);
    *val = afe_agc_params[chNo].windowLenBa;
    return AFE_RET_OK;
}

/**
    @brief Set AFE Parameter stepSizeBa
    @details Set AFE Parameter stepSizeBa
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chSel Bit-Wise Channel select
    @param val Value to be set
    @return Returns if the function execution passed or failed.
*/
int afe_set_agc_stepSizeBa(uint8_t chSel, uint8_t val)
{
    chSel = afe_agc_remap_sel(chSel);
    for (uint8_t chNo = 0; chNo < AFE_AGC_NUM_RX_CHANNELS; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_agc_params[chNo].stepSizeBa = val;
        }
    }
    return AFE_RET_OK;
}

/**
    @brief Get AFE Parameter stepSizeBa
    @details Get AFE Parameter stepSizeBa
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chNo Channel Number
    @param val Value Pointer return
    @return Returns if the function execution passed or failed.*/
int afe_get_agc_stepSizeBa(uint8_t chNo, uint8_t *val)
{
    chNo = afe_agc_remap_no(chNo);
    *val = afe_agc_params[chNo].stepSizeBa;
    return AFE_RET_OK;
}

/**
    @brief Set AFE Parameter numHitsBa
    @details Set AFE Parameter numHitsBa
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chSel Bit-Wise Channel select
    @param val Value to be set
    @return Returns if the function execution passed or failed.
*/
int afe_set_agc_numHitsBa(uint8_t chSel, uint8_t val)
{
    chSel = afe_agc_remap_sel(chSel);
    for (uint8_t chNo = 0; chNo < AFE_AGC_NUM_RX_CHANNELS; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_agc_params[chNo].numHitsBa = val;
        }
    }
    return AFE_RET_OK;
}

/**
    @brief Get AFE Parameter numHitsBa
    @details Get AFE Parameter numHitsBa
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chNo Channel Number
    @param val Value Pointer return
    @return Returns if the function execution passed or failed.*/
int afe_get_agc_numHitsBa(uint8_t chNo, uint8_t *val)
{
    chNo = afe_agc_remap_no(chNo);
    *val = afe_agc_params[chNo].numHitsBa;
    return AFE_RET_OK;
}

/**
    @brief Set AFE Parameter enableBa
    @details Set AFE Parameter enableBa
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chSel Bit-Wise Channel select
    @param val Value to be set
    @return Returns if the function execution passed or failed.
*/
int afe_set_agc_enableBa(uint8_t chSel, uint8_t val)
{
    chSel = afe_agc_remap_sel(chSel);
    for (uint8_t chNo = 0; chNo < AFE_AGC_NUM_RX_CHANNELS; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_agc_params[chNo].enableBa = val;
        }
    }
    return AFE_RET_OK;
}

/**
    @brief Get AFE Parameter enableBa
    @details Get AFE Parameter enableBa
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chNo Channel Number
    @param val Value Pointer return
    @return Returns if the function execution passed or failed.*/
int afe_get_agc_enableBa(uint8_t chNo, uint8_t *val)
{
    chNo = afe_agc_remap_no(chNo);
    *val = afe_agc_params[chNo].enableBa;
    return AFE_RET_OK;
}

/**
    @brief Set AFE Parameter thresholdSd
    @details Set AFE Parameter thresholdSd
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chSel Bit-Wise Channel select
    @param val Value to be set
    @return Returns if the function execution passed or failed.
*/
int afe_set_agc_thresholdSd(uint8_t chSel, uint8_t val)
{
    chSel = afe_agc_remap_sel(chSel);
    for (uint8_t chNo = 0; chNo < AFE_AGC_NUM_RX_CHANNELS; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_agc_params[chNo].thresholdSd = val;
        }
    }
    return AFE_RET_OK;
}

/**
    @brief Get AFE Parameter thresholdSd
    @details Get AFE Parameter thresholdSd
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chNo Channel Number
    @param val Value Pointer return
    @return Returns if the function execution passed or failed.*/
int afe_get_agc_thresholdSd(uint8_t chNo, uint8_t *val)
{
    chNo = afe_agc_remap_no(chNo);
    *val = afe_agc_params[chNo].thresholdSd;
    return AFE_RET_OK;
}

/**
    @brief Set AFE Parameter windowLenSd
    @details Set AFE Parameter windowLenSd
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chSel Bit-Wise Channel select
    @param val Value to be set
    @return Returns if the function execution passed or failed.
*/
int afe_set_agc_windowLenSd(uint8_t chSel, uint32_t val)
{
    chSel = afe_agc_remap_sel(chSel);
    for (uint8_t chNo = 0; chNo < AFE_AGC_NUM_RX_CHANNELS; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_agc_params[chNo].windowLenSd = val;
        }
    }
    return AFE_RET_OK;
}

/**
    @brief Get AFE Parameter windowLenSd
    @details Get AFE Parameter windowLenSd
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chNo Channel Number
    @param val Value Pointer return
    @return Returns if the function execution passed or failed.*/
int afe_get_agc_windowLenSd(uint8_t chNo, uint32_t *val)
{
    chNo = afe_agc_remap_no(chNo);
    *val = afe_agc_params[chNo].windowLenSd;
    return AFE_RET_OK;
}

/**
    @brief Set AFE Parameter numHitsSd
    @details Set AFE Parameter numHitsSd
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chSel Bit-Wise Channel select
    @param val Value to be set
    @return Returns if the function execution passed or failed.
*/
int afe_set_agc_numHitsSd(uint8_t chSel, uint8_t val)
{
    chSel = afe_agc_remap_sel(chSel);
    for (uint8_t chNo = 0; chNo < AFE_AGC_NUM_RX_CHANNELS; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_agc_params[chNo].numHitsSd = val;
        }
    }
    return AFE_RET_OK;
}

/**
    @brief Get AFE Parameter numHitsSd
    @details Get AFE Parameter numHitsSd
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chNo Channel Number
    @param val Value Pointer return
    @return Returns if the function execution passed or failed.*/
int afe_get_agc_numHitsSd(uint8_t chNo, uint8_t *val)
{
    chNo = afe_agc_remap_no(chNo);
    *val = afe_agc_params[chNo].numHitsSd;
    return AFE_RET_OK;
}

/**
    @brief Set AFE Parameter stepSizeSd
    @details Set AFE Parameter stepSizeSd
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chSel Bit-Wise Channel select
    @param val Value to be set
    @return Returns if the function execution passed or failed.
*/
int afe_set_agc_stepSizeSd(uint8_t chSel, uint8_t val)
{
    chSel = afe_agc_remap_sel(chSel);
    for (uint8_t chNo = 0; chNo < AFE_AGC_NUM_RX_CHANNELS; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_agc_params[chNo].stepSizeSd = val;
        }
    }
    return AFE_RET_OK;
}

/**
    @brief Get AFE Parameter stepSizeSd
    @details Get AFE Parameter stepSizeSd
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chNo Channel Number
    @param val Value Pointer return
    @return Returns if the function execution passed or failed.*/
int afe_get_agc_stepSizeSd(uint8_t chNo, uint8_t *val)
{
    chNo = afe_agc_remap_no(chNo);
    *val = afe_agc_params[chNo].stepSizeSd;
    return AFE_RET_OK;
}

/**
    @brief Set AFE Parameter enableSd
    @details Set AFE Parameter enableSd
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chSel Bit-Wise Channel select
    @param val Value to be set
    @return Returns if the function execution passed or failed.
*/
int afe_set_agc_enableSd(uint8_t chSel, uint8_t val)
{
    chSel = afe_agc_remap_sel(chSel);
    for (uint8_t chNo = 0; chNo < AFE_AGC_NUM_RX_CHANNELS; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_agc_params[chNo].enableSd = val;
        }
    }
    return AFE_RET_OK;
}

/**
    @brief Get AFE Parameter enableSd
    @details Get AFE Parameter enableSd
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chNo Channel Number
    @param val Value Pointer return
    @return Returns if the function execution passed or failed.*/
int afe_get_agc_enableSd(uint8_t chNo, uint8_t *val)
{
    chNo = afe_agc_remap_no(chNo);
    *val = afe_agc_params[chNo].enableSd;
    return AFE_RET_OK;
}

/**
    @brief Set AFE Parameter thresholdBd
    @details Set AFE Parameter thresholdBd
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chSel Bit-Wise Channel select
    @param val Value to be set
    @return Returns if the function execution passed or failed.
*/
int afe_set_agc_thresholdBd(uint8_t chSel, uint8_t val)
{
    chSel = afe_agc_remap_sel(chSel);
    for (uint8_t chNo = 0; chNo < AFE_AGC_NUM_RX_CHANNELS; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_agc_params[chNo].thresholdBd = val;
        }
    }
    return AFE_RET_OK;
}

/**
    @brief Get AFE Parameter thresholdBd
    @details Get AFE Parameter thresholdBd
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chNo Channel Number
    @param val Value Pointer return
    @return Returns if the function execution passed or failed.*/
int afe_get_agc_thresholdBd(uint8_t chNo, uint8_t *val)
{
    chNo = afe_agc_remap_no(chNo);
    *val = afe_agc_params[chNo].thresholdBd;
    return AFE_RET_OK;
}

/**
    @brief Set AFE Parameter windowLenBd
    @details Set AFE Parameter windowLenBd
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chSel Bit-Wise Channel select
    @param val Value to be set
    @return Returns if the function execution passed or failed.
*/
int afe_set_agc_windowLenBd(uint8_t chSel, uint32_t val)
{
    chSel = afe_agc_remap_sel(chSel);
    for (uint8_t chNo = 0; chNo < AFE_AGC_NUM_RX_CHANNELS; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_agc_params[chNo].windowLenBd = val;
        }
    }
    return AFE_RET_OK;
}

/**
    @brief Get AFE Parameter windowLenBd
    @details Get AFE Parameter windowLenBd
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chNo Channel Number
    @param val Value Pointer return
    @return Returns if the function execution passed or failed.*/
int afe_get_agc_windowLenBd(uint8_t chNo, uint32_t *val)
{
    chNo = afe_agc_remap_no(chNo);
    *val = afe_agc_params[chNo].windowLenBd;
    return AFE_RET_OK;
}

/**
    @brief Set AFE Parameter stepSizeBd
    @details Set AFE Parameter stepSizeBd
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chSel Bit-Wise Channel select
    @param val Value to be set
    @return Returns if the function execution passed or failed.
*/
int afe_set_agc_stepSizeBd(uint8_t chSel, uint8_t val)
{
    chSel = afe_agc_remap_sel(chSel);
    for (uint8_t chNo = 0; chNo < AFE_AGC_NUM_RX_CHANNELS; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_agc_params[chNo].stepSizeBd = val;
        }
    }
    return AFE_RET_OK;
}

/**
    @brief Get AFE Parameter stepSizeBd
    @details Get AFE Parameter stepSizeBd
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chNo Channel Number
    @param val Value Pointer return
    @return Returns if the function execution passed or failed.*/
int afe_get_agc_stepSizeBd(uint8_t chNo, uint8_t *val)
{
    chNo = afe_agc_remap_no(chNo);
    *val = afe_agc_params[chNo].stepSizeBd;
    return AFE_RET_OK;
}

/**
    @brief Set AFE Parameter numHitsBd
    @details Set AFE Parameter numHitsBd
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chSel Bit-Wise Channel select
    @param val Value to be set
    @return Returns if the function execution passed or failed.
*/
int afe_set_agc_numHitsBd(uint8_t chSel, uint8_t val)
{
    chSel = afe_agc_remap_sel(chSel);
    for (uint8_t chNo = 0; chNo < AFE_AGC_NUM_RX_CHANNELS; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_agc_params[chNo].numHitsBd = val;
        }
    }
    return AFE_RET_OK;
}

/**
    @brief Get AFE Parameter numHitsBd
    @details Get AFE Parameter numHitsBd
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chNo Channel Number
    @param val Value Pointer return
    @return Returns if the function execution passed or failed.*/
int afe_get_agc_numHitsBd(uint8_t chNo, uint8_t *val)
{
    chNo = afe_agc_remap_no(chNo);
    *val = afe_agc_params[chNo].numHitsBd;
    return AFE_RET_OK;
}

/**
    @brief Set AFE Parameter enableBd
    @details Set AFE Parameter enableBd
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chSel Bit-Wise Channel select
    @param val Value to be set
    @return Returns if the function execution passed or failed.
*/
int afe_set_agc_enableBd(uint8_t chSel, uint8_t val)
{
    chSel = afe_agc_remap_sel(chSel);
    for (uint8_t chNo = 0; chNo < AFE_AGC_NUM_RX_CHANNELS; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_agc_params[chNo].enableBd = val;
        }
    }
    return AFE_RET_OK;
}

/**
    @brief Get AFE Parameter enableBd
    @details Get AFE Parameter enableBd
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chNo Channel Number
    @param val Value Pointer return
    @return Returns if the function execution passed or failed.*/
int afe_get_agc_enableBd(uint8_t chNo, uint8_t *val)
{
    chNo = afe_agc_remap_no(chNo);
    *val = afe_agc_params[chNo].enableBd;
    return AFE_RET_OK;
}

/**
    @brief Set AFE Parameter enableEl
    @details Set AFE Parameter enableEl
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chSel Bit-Wise Channel select
    @param val Value to be set
    @return Returns if the function execution passed or failed.
*/
int afe_set_agc_enableEl(uint8_t chSel, uint8_t val)
{
    chSel = afe_agc_remap_sel(chSel);
    for (uint8_t chNo = 0; chNo < AFE_AGC_NUM_RX_CHANNELS; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_agc_params[chNo].enableEl = val;
        }
    }
    return AFE_RET_OK;
}

/**
    @brief Get AFE Parameter enableEl
    @details Get AFE Parameter enableEl
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chNo Channel Number
    @param val Value Pointer return
    @return Returns if the function execution passed or failed.*/
int afe_get_agc_enableEl(uint8_t chNo, uint8_t *val)
{
    chNo = afe_agc_remap_no(chNo);
    *val = afe_agc_params[chNo].enableEl;
    return AFE_RET_OK;
}

/**
    @brief Set AFE Parameter lnabypassGain
    @details Set AFE Parameter lnabypassGain
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chSel Bit-Wise Channel select
    @param val Value to be set
    @return Returns if the function execution passed or failed.
*/
int afe_set_agc_lnabypassGain(uint8_t chSel, uint8_t val)
{
    chSel = afe_agc_remap_sel(chSel);
    for (uint8_t chNo = 0; chNo < AFE_AGC_NUM_RX_CHANNELS; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_agc_params[chNo].lnabypassGain = val;
        }
    }
    return AFE_RET_OK;
}

/**
    @brief Get AFE Parameter lnabypassGain
    @details Get AFE Parameter lnabypassGain
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chNo Channel Number
    @param val Value Pointer return
    @return Returns if the function execution passed or failed.*/
int afe_get_agc_lnabypassGain(uint8_t chNo, uint8_t *val)
{
    chNo = afe_agc_remap_no(chNo);
    *val = afe_agc_params[chNo].lnabypassGain;
    return AFE_RET_OK;
}

/**
    @brief Set AFE Parameter gainMargin
    @details Set AFE Parameter gainMargin
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chSel Bit-Wise Channel select
    @param val Value to be set
    @return Returns if the function execution passed or failed.
*/
int afe_set_agc_gainMargin(uint8_t chSel, uint8_t val)
{
    chSel = afe_agc_remap_sel(chSel);
    for (uint8_t chNo = 0; chNo < AFE_AGC_NUM_RX_CHANNELS; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_agc_params[chNo].gainMargin = val;
        }
    }
    return AFE_RET_OK;
}

/**
    @brief Get AFE Parameter gainMargin
    @details Get AFE Parameter gainMargin
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chNo Channel Number
    @param val Value Pointer return
    @return Returns if the function execution passed or failed.*/
int afe_get_agc_gainMargin(uint8_t chNo, uint8_t *val)
{
    chNo = afe_agc_remap_no(chNo);
    *val = afe_agc_params[chNo].gainMargin;
    return AFE_RET_OK;
}

/**
    @brief Set AFE Parameter dgcEnable
    @details Set AFE Parameter dgcEnable
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chSel Bit-Wise Channel select
    @param val Value to be set
    @return Returns if the function execution passed or failed.
*/
int afe_set_agc_dgcEnable(uint8_t chSel, uint8_t val)
{
    chSel = afe_agc_remap_sel(chSel);
    for (uint8_t chNo = 0; chNo < AFE_AGC_NUM_RX_CHANNELS; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_agc_params[chNo].dgcEnable = val;
        }
    }
    return AFE_RET_OK;
}

/**
    @brief Get AFE Parameter dgcEnable
    @details Get AFE Parameter dgcEnable
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chNo Channel Number
    @param val Value Pointer return
    @return Returns if the function execution passed or failed.*/
int afe_get_agc_dgcEnable(uint8_t chNo, uint8_t *val)
{
    chNo = afe_agc_remap_no(chNo);
    *val = afe_agc_params[chNo].dgcEnable;
    return AFE_RET_OK;
}

/**
    @brief Set AFE Parameter dgcMode
    @details Set AFE Parameter dgcMode
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chSel Bit-Wise Channel select
    @param val Value to be set
    @return Returns if the function execution passed or failed.
*/
int afe_set_agc_dgcMode(uint8_t chSel, uint8_t val)
{
    chSel = afe_agc_remap_sel(chSel);
    for (uint8_t chNo = 0; chNo < AFE_AGC_NUM_RX_CHANNELS; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_agc_params[chNo].dgcMode = val;
        }
    }
    return AFE_RET_OK;
}

/**
    @brief Get AFE Parameter dgcMode
    @details Get AFE Parameter dgcMode
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chNo Channel Number
    @param val Value Pointer return
    @return Returns if the function execution passed or failed.*/
int afe_get_agc_dgcMode(uint8_t chNo, uint8_t *val)
{
    chNo = afe_agc_remap_no(chNo);
    *val = afe_agc_params[chNo].dgcMode;
    return AFE_RET_OK;
}

/**
    @brief Set AFE Parameter coarseIndexBits
    @details Set AFE Parameter coarseIndexBits
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chSel Bit-Wise Channel select
    @param val Value to be set
    @return Returns if the function execution passed or failed.
*/
int afe_set_agc_coarseIndexBits(uint8_t chSel, uint8_t val)
{
    chSel = afe_agc_remap_sel(chSel);
    for (uint8_t chNo = 0; chNo < AFE_AGC_NUM_RX_CHANNELS; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_agc_params[chNo].coarseIndexBits = val;
        }
    }
    return AFE_RET_OK;
}

/**
    @brief Get AFE Parameter coarseIndexBits
    @details Get AFE Parameter coarseIndexBits
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chNo Channel Number
    @param val Value Pointer return
    @return Returns if the function execution passed or failed.*/
int afe_get_agc_coarseIndexBits(uint8_t chNo, uint8_t *val)
{
    chNo = afe_agc_remap_no(chNo);
    *val = afe_agc_params[chNo].coarseIndexBits;
    return AFE_RET_OK;
}

/**
    @brief Set AFE Parameter coarseStep
    @details Set AFE Parameter coarseStep
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chSel Bit-Wise Channel select
    @param val Value to be set
    @return Returns if the function execution passed or failed.
*/
int afe_set_agc_coarseStep(uint8_t chSel, uint8_t val)
{
    chSel = afe_agc_remap_sel(chSel);
    for (uint8_t chNo = 0; chNo < AFE_AGC_NUM_RX_CHANNELS; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_agc_params[chNo].coarseStep = val;
        }
    }
    return AFE_RET_OK;
}

/**
    @brief Get AFE Parameter coarseStep
    @details Get AFE Parameter coarseStep
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chNo Channel Number
    @param val Value Pointer return
    @return Returns if the function execution passed or failed.*/
int afe_get_agc_coarseStep(uint8_t chNo, uint8_t *val)
{
    chNo = afe_agc_remap_no(chNo);
    *val = afe_agc_params[chNo].coarseStep;
    return AFE_RET_OK;
}

/**
    @brief Set AFE Parameter floatingPointMode
    @details Set AFE Parameter floatingPointMode
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chSel Bit-Wise Channel select
    @param val Value to be set
    @return Returns if the function execution passed or failed.
*/
int afe_set_agc_floatingPointMode(uint8_t chSel, uint8_t val)
{
    chSel = afe_agc_remap_sel(chSel);
    for (uint8_t chNo = 0; chNo < AFE_AGC_NUM_RX_CHANNELS; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_agc_params[chNo].floatingPointMode = val;
        }
    }
    return AFE_RET_OK;
}

/**
    @brief Get AFE Parameter floatingPointMode
    @details Get AFE Parameter floatingPointMode
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chNo Channel Number
    @param val Value Pointer return
    @return Returns if the function execution passed or failed.*/
int afe_get_agc_floatingPointMode(uint8_t chNo, uint8_t *val)
{
    chNo = afe_agc_remap_no(chNo);
    *val = afe_agc_params[chNo].floatingPointMode;
    return AFE_RET_OK;
}

/**
    @brief Set AFE Parameter floatingPointFormat
    @details Set AFE Parameter floatingPointFormat
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chSel Bit-Wise Channel select
    @param val Value to be set
    @return Returns if the function execution passed or failed.
*/
int afe_set_agc_floatingPointFormat(uint8_t chSel, uint8_t val)
{
    chSel = afe_agc_remap_sel(chSel);
    for (uint8_t chNo = 0; chNo < AFE_AGC_NUM_RX_CHANNELS; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_agc_params[chNo].floatingPointFormat = val;
        }
    }
    return AFE_RET_OK;
}

/**
    @brief Get AFE Parameter floatingPointFormat
    @details Get AFE Parameter floatingPointFormat
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chNo Channel Number
    @param val Value Pointer return
    @return Returns if the function execution passed or failed.*/
int afe_get_agc_floatingPointFormat(uint8_t chNo, uint8_t *val)
{
    chNo = afe_agc_remap_no(chNo);
    *val = afe_agc_params[chNo].floatingPointFormat;
    return AFE_RET_OK;
}

/**
    @brief Set AFE Parameter enableIa
    @details Set AFE Parameter enableIa
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chSel Bit-Wise Channel select
    @param val Value to be set
    @return Returns if the function execution passed or failed.
*/
int afe_set_agc_enableIa(uint8_t chSel, uint8_t val)
{
    chSel = afe_agc_remap_sel(chSel);
    for (uint8_t chNo = 0; chNo < AFE_AGC_NUM_RX_CHANNELS; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_agc_params[chNo].enableIa = val;
        }
    }
    return AFE_RET_OK;
}

/**
    @brief Get AFE Parameter enableIa
    @details Get AFE Parameter enableIa
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chNo Channel Number
    @param val Value Pointer return
    @return Returns if the function execution passed or failed.*/
int afe_get_agc_enableIa(uint8_t chNo, uint8_t *val)
{
    chNo = afe_agc_remap_no(chNo);
    *val = afe_agc_params[chNo].enableIa;
    return AFE_RET_OK;
}

/**
    @brief Set AFE Parameter gainControl
    @details Set AFE Parameter gainControl
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chSel Bit-Wise Channel select
    @param val Value to be set
    @return Returns if the function execution passed or failed.
*/
int afe_set_agc_gainControl(uint8_t chSel, uint8_t val)
{
    chSel = afe_agc_remap_sel(chSel);
    for (uint8_t chNo = 0; chNo < AFE_AGC_NUM_RX_CHANNELS; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_agc_params[chNo].gainControl = val;
        }
    }
    return AFE_RET_OK;
}

/**
    @brief Get AFE Parameter gainControl
    @details Get AFE Parameter gainControl
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chNo Channel Number
    @param val Value Pointer return
    @return Returns if the function execution passed or failed.*/
int afe_get_agc_gainControl(uint8_t chNo, uint8_t *val)
{
    chNo = afe_agc_remap_no(chNo);
    *val = afe_agc_params[chNo].gainControl;
    return AFE_RET_OK;
}

/**
    @brief Set AFE Parameter extLnaBlankingTime
    @details Set AFE Parameter extLnaBlankingTime
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chSel Bit-Wise Channel select
    @param val Value to be set
    @return Returns if the function execution passed or failed.
*/
int afe_set_agc_extLnaBlankingTime(uint8_t chSel, uint16_t val)
{
    chSel = afe_agc_remap_sel(chSel);
    for (uint8_t chNo = 0; chNo < AFE_AGC_NUM_RX_CHANNELS; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_agc_params[chNo].extLnaBlankingTime = val;
        }
    }
    return AFE_RET_OK;
}

/**
    @brief Get AFE Parameter extLnaBlankingTime
    @details Get AFE Parameter extLnaBlankingTime
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chNo Channel Number
    @param val Value Pointer return
    @return Returns if the function execution passed or failed.*/
int afe_get_agc_extLnaBlankingTime(uint8_t chNo, uint16_t *val)
{
    chNo = afe_agc_remap_no(chNo);
    *val = afe_agc_params[chNo].extLnaBlankingTime;
    return AFE_RET_OK;
}

/**
    @brief Set AFE Parameter thresholdPa
    @details Set AFE Parameter thresholdPa
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chSel Bit-Wise Channel select
    @param val Value to be set
    @return Returns if the function execution passed or failed.
*/
int afe_set_agc_thresholdPa(uint8_t chSel, uint8_t val)
{
    chSel = afe_agc_remap_sel(chSel);
    for (uint8_t chNo = 0; chNo < AFE_AGC_NUM_RX_CHANNELS; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_agc_params[chNo].thresholdPa = val;
        }
    }
    return AFE_RET_OK;
}

/**
    @brief Get AFE Parameter thresholdPa
    @details Get AFE Parameter thresholdPa
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chNo Channel Number
    @param val Value Pointer return
    @return Returns if the function execution passed or failed.*/
int afe_get_agc_thresholdPa(uint8_t chNo, uint8_t *val)
{
    chNo = afe_agc_remap_no(chNo);
    *val = afe_agc_params[chNo].thresholdPa;
    return AFE_RET_OK;
}

/**
    @brief Set AFE Parameter windowLenPa
    @details Set AFE Parameter windowLenPa
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chSel Bit-Wise Channel select
    @param val Value to be set
    @return Returns if the function execution passed or failed.
*/
int afe_set_agc_windowLenPa(uint8_t chSel, uint32_t val)
{
    chSel = afe_agc_remap_sel(chSel);
    for (uint8_t chNo = 0; chNo < AFE_AGC_NUM_RX_CHANNELS; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_agc_params[chNo].windowLenPa = val;
        }
    }
    return AFE_RET_OK;
}

/**
    @brief Get AFE Parameter windowLenPa
    @details Get AFE Parameter windowLenPa
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chNo Channel Number
    @param val Value Pointer return
    @return Returns if the function execution passed or failed.*/
int afe_get_agc_windowLenPa(uint8_t chNo, uint32_t *val)
{
    chNo = afe_agc_remap_no(chNo);
    *val = afe_agc_params[chNo].windowLenPa;
    return AFE_RET_OK;
}

/**
    @brief Set AFE Parameter stepSizePa
    @details Set AFE Parameter stepSizePa
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chSel Bit-Wise Channel select
    @param val Value to be set
    @return Returns if the function execution passed or failed.
*/
int afe_set_agc_stepSizePa(uint8_t chSel, uint8_t val)
{
    chSel = afe_agc_remap_sel(chSel);
    for (uint8_t chNo = 0; chNo < AFE_AGC_NUM_RX_CHANNELS; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_agc_params[chNo].stepSizePa = val;
        }
    }
    return AFE_RET_OK;
}

/**
    @brief Get AFE Parameter stepSizePa
    @details Get AFE Parameter stepSizePa
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chNo Channel Number
    @param val Value Pointer return
    @return Returns if the function execution passed or failed.*/
int afe_get_agc_stepSizePa(uint8_t chNo, uint8_t *val)
{
    chNo = afe_agc_remap_no(chNo);
    *val = afe_agc_params[chNo].stepSizePa;
    return AFE_RET_OK;
}

/**
    @brief Set AFE Parameter enablePa
    @details Set AFE Parameter enablePa
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chSel Bit-Wise Channel select
    @param val Value to be set
    @return Returns if the function execution passed or failed.
*/
int afe_set_agc_enablePa(uint8_t chSel, uint8_t val)
{
    chSel = afe_agc_remap_sel(chSel);
    for (uint8_t chNo = 0; chNo < AFE_AGC_NUM_RX_CHANNELS; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_agc_params[chNo].enablePa = val;
        }
    }
    return AFE_RET_OK;
}

/**
    @brief Get AFE Parameter enablePa
    @details Get AFE Parameter enablePa
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chNo Channel Number
    @param val Value Pointer return
    @return Returns if the function execution passed or failed.*/
int afe_get_agc_enablePa(uint8_t chNo, uint8_t *val)
{
    chNo = afe_agc_remap_no(chNo);
    *val = afe_agc_params[chNo].enablePa;
    return AFE_RET_OK;
}

/**
    @brief Set AFE Parameter thresholdPd
    @details Set AFE Parameter thresholdPd
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chSel Bit-Wise Channel select
    @param val Value to be set
    @return Returns if the function execution passed or failed.
*/
int afe_set_agc_thresholdPd(uint8_t chSel, uint8_t val)
{
    chSel = afe_agc_remap_sel(chSel);
    for (uint8_t chNo = 0; chNo < AFE_AGC_NUM_RX_CHANNELS; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_agc_params[chNo].thresholdPd = val;
        }
    }
    return AFE_RET_OK;
}

/**
    @brief Get AFE Parameter thresholdPd
    @details Get AFE Parameter thresholdPd
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chNo Channel Number
    @param val Value Pointer return
    @return Returns if the function execution passed or failed.*/
int afe_get_agc_thresholdPd(uint8_t chNo, uint8_t *val)
{
    chNo = afe_agc_remap_no(chNo);
    *val = afe_agc_params[chNo].thresholdPd;
    return AFE_RET_OK;
}

/**
    @brief Set AFE Parameter windowLenPd
    @details Set AFE Parameter windowLenPd
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chSel Bit-Wise Channel select
    @param val Value to be set
    @return Returns if the function execution passed or failed.
*/
int afe_set_agc_windowLenPd(uint8_t chSel, uint32_t val)
{
    chSel = afe_agc_remap_sel(chSel);
    for (uint8_t chNo = 0; chNo < AFE_AGC_NUM_RX_CHANNELS; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_agc_params[chNo].windowLenPd = val;
        }
    }
    return AFE_RET_OK;
}

/**
    @brief Get AFE Parameter windowLenPd
    @details Get AFE Parameter windowLenPd
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chNo Channel Number
    @param val Value Pointer return
    @return Returns if the function execution passed or failed.*/
int afe_get_agc_windowLenPd(uint8_t chNo, uint32_t *val)
{
    chNo = afe_agc_remap_no(chNo);
    *val = afe_agc_params[chNo].windowLenPd;
    return AFE_RET_OK;
}

/**
    @brief Set AFE Parameter stepSizePd
    @details Set AFE Parameter stepSizePd
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chSel Bit-Wise Channel select
    @param val Value to be set
    @return Returns if the function execution passed or failed.
*/
int afe_set_agc_stepSizePd(uint8_t chSel, uint8_t val)
{
    chSel = afe_agc_remap_sel(chSel);
    for (uint8_t chNo = 0; chNo < AFE_AGC_NUM_RX_CHANNELS; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_agc_params[chNo].stepSizePd = val;
        }
    }
    return AFE_RET_OK;
}

/**
    @brief Get AFE Parameter stepSizePd
    @details Get AFE Parameter stepSizePd
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chNo Channel Number
    @param val Value Pointer return
    @return Returns if the function execution passed or failed.*/
int afe_get_agc_stepSizePd(uint8_t chNo, uint8_t *val)
{
    chNo = afe_agc_remap_no(chNo);
    *val = afe_agc_params[chNo].stepSizePd;
    return AFE_RET_OK;
}

/**
    @brief Set AFE Parameter enablePd
    @details Set AFE Parameter enablePd
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chSel Bit-Wise Channel select
    @param val Value to be set
    @return Returns if the function execution passed or failed.
*/
int afe_set_agc_enablePd(uint8_t chSel, uint8_t val)
{
    chSel = afe_agc_remap_sel(chSel);
    for (uint8_t chNo = 0; chNo < AFE_AGC_NUM_RX_CHANNELS; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_agc_params[chNo].enablePd = val;
        }
    }
    return AFE_RET_OK;
}

/**
    @brief Get AFE Parameter enablePd
    @details Get AFE Parameter enablePd
    @param afeInst AFE Instance of AFE77D_INST_TYPE type
    @param chNo Channel Number
    @param val Value Pointer return
    @return Returns if the function execution passed or failed.*/
int afe_get_agc_enablePd(uint8_t chNo, uint8_t *val)
{
    chNo = afe_agc_remap_no(chNo);
    *val = afe_agc_params[chNo].enablePd;
    return AFE_RET_OK;
}


/* AGC wrapper implementation ported from TI. */

/* Start AGC wrapper: afe_wrap_set_agc_thresholdSa */
int afe_wrap_set_agc_thresholdSa(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_agc_thresholdSa(chSel, val);

    return errorStatus;
}

/* Start AGC wrapper: afe_wrap_set_agc_windowLenSa */
int afe_wrap_set_agc_windowLenSa(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint32_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint32_t));
    errorStatus = afe_set_agc_windowLenSa(chSel, val);

    return errorStatus;
}

/* Start AGC wrapper: afe_wrap_set_agc_stepSizeSa */
int afe_wrap_set_agc_stepSizeSa(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_agc_stepSizeSa(chSel, val);

    return errorStatus;
}

/* Start AGC wrapper: afe_wrap_set_agc_numHitsSa */
int afe_wrap_set_agc_numHitsSa(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_agc_numHitsSa(chSel, val);

    return errorStatus;
}

/* Start AGC wrapper: afe_wrap_set_agc_enableSa */
int afe_wrap_set_agc_enableSa(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_agc_enableSa(chSel, val);

    return errorStatus;
}

/* Start AGC wrapper: afe_wrap_set_agc_thresholdBa */
int afe_wrap_set_agc_thresholdBa(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_agc_thresholdBa(chSel, val);

    return errorStatus;
}

/* Start AGC wrapper: afe_wrap_set_agc_windowLenBa */
int afe_wrap_set_agc_windowLenBa(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint32_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint32_t));
    errorStatus = afe_set_agc_windowLenBa(chSel, val);

    return errorStatus;
}

/* Start AGC wrapper: afe_wrap_set_agc_stepSizeBa */
int afe_wrap_set_agc_stepSizeBa(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_agc_stepSizeBa(chSel, val);

    return errorStatus;
}

/* Start AGC wrapper: afe_wrap_set_agc_numHitsBa */
int afe_wrap_set_agc_numHitsBa(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_agc_numHitsBa(chSel, val);

    return errorStatus;
}

/* Start AGC wrapper: afe_wrap_set_agc_enableBa */
int afe_wrap_set_agc_enableBa(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_agc_enableBa(chSel, val);

    return errorStatus;
}

/* Start AGC wrapper: afe_wrap_set_agc_thresholdSd */
int afe_wrap_set_agc_thresholdSd(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_agc_thresholdSd(chSel, val);

    return errorStatus;
}

/* Start AGC wrapper: afe_wrap_set_agc_windowLenSd */
int afe_wrap_set_agc_windowLenSd(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint32_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint32_t));
    errorStatus = afe_set_agc_windowLenSd(chSel, val);

    return errorStatus;
}

/* Start AGC wrapper: afe_wrap_set_agc_numHitsSd */
int afe_wrap_set_agc_numHitsSd(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_agc_numHitsSd(chSel, val);

    return errorStatus;
}

/* Start AGC wrapper: afe_wrap_set_agc_stepSizeSd */
int afe_wrap_set_agc_stepSizeSd(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_agc_stepSizeSd(chSel, val);

    return errorStatus;
}

/* Start AGC wrapper: afe_wrap_set_agc_enableSd */
int afe_wrap_set_agc_enableSd(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_agc_enableSd(chSel, val);

    return errorStatus;
}

/* Start AGC wrapper: afe_wrap_set_agc_thresholdBd */
int afe_wrap_set_agc_thresholdBd(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_agc_thresholdBd(chSel, val);

    return errorStatus;
}

/* Start AGC wrapper: afe_wrap_set_agc_windowLenBd */
int afe_wrap_set_agc_windowLenBd(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint32_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint32_t));
    errorStatus = afe_set_agc_windowLenBd(chSel, val);

    return errorStatus;
}

/* Start AGC wrapper: afe_wrap_set_agc_stepSizeBd */
int afe_wrap_set_agc_stepSizeBd(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_agc_stepSizeBd(chSel, val);

    return errorStatus;
}

/* Start AGC wrapper: afe_wrap_set_agc_numHitsBd */
int afe_wrap_set_agc_numHitsBd(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_agc_numHitsBd(chSel, val);

    return errorStatus;
}

/* Start AGC wrapper: afe_wrap_set_agc_enableBd */
int afe_wrap_set_agc_enableBd(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_agc_enableBd(chSel, val);

    return errorStatus;
}

/* Start AGC wrapper: afe_wrap_set_agc_enableEl */
int afe_wrap_set_agc_enableEl(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_agc_enableEl(chSel, val);

    return errorStatus;
}

/* Start AGC wrapper: afe_wrap_set_agc_lnabypassGain */
int afe_wrap_set_agc_lnabypassGain(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_agc_lnabypassGain(chSel, val);

    return errorStatus;
}

/* Start AGC wrapper: afe_wrap_set_agc_gainMargin */
int afe_wrap_set_agc_gainMargin(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_agc_gainMargin(chSel, val);

    return errorStatus;
}

/* Start AGC wrapper: afe_wrap_set_agc_dgcEnable */
int afe_wrap_set_agc_dgcEnable(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_agc_dgcEnable(chSel, val);

    return errorStatus;
}

/* Start AGC wrapper: afe_wrap_set_agc_dgcMode */
int afe_wrap_set_agc_dgcMode(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_agc_dgcMode(chSel, val);

    return errorStatus;
}

/* Start AGC wrapper: afe_wrap_set_agc_coarseIndexBits */
int afe_wrap_set_agc_coarseIndexBits(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_agc_coarseIndexBits(chSel, val);

    return errorStatus;
}

/* Start AGC wrapper: afe_wrap_set_agc_coarseStep */
int afe_wrap_set_agc_coarseStep(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_agc_coarseStep(chSel, val);

    return errorStatus;
}

/* Start AGC wrapper: afe_wrap_set_agc_floatingPointMode */
int afe_wrap_set_agc_floatingPointMode(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_agc_floatingPointMode(chSel, val);

    return errorStatus;
}

/* Start AGC wrapper: afe_wrap_set_agc_floatingPointFormat */
int afe_wrap_set_agc_floatingPointFormat(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_agc_floatingPointFormat(chSel, val);

    return errorStatus;
}

/* Start AGC wrapper: afe_wrap_set_agc_enableIa */
int afe_wrap_set_agc_enableIa(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_agc_enableIa(chSel, val);

    return errorStatus;
}

/* Start AGC wrapper: afe_wrap_set_agc_gainControl */
int afe_wrap_set_agc_gainControl(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_agc_gainControl(chSel, val);

    return errorStatus;
}

/* Start AGC wrapper: afe_wrap_set_agc_extLnaBlankingTime */
int afe_wrap_set_agc_extLnaBlankingTime(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint16_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = afe_set_agc_extLnaBlankingTime(chSel, val);

    return errorStatus;
}

/* Start AGC wrapper: afe_wrap_set_agc_thresholdPa */
int afe_wrap_set_agc_thresholdPa(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_agc_thresholdPa(chSel, val);

    return errorStatus;
}

/* Start AGC wrapper: afe_wrap_set_agc_windowLenPa */
int afe_wrap_set_agc_windowLenPa(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint32_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint32_t));
    errorStatus = afe_set_agc_windowLenPa(chSel, val);

    return errorStatus;
}

/* Start AGC wrapper: afe_wrap_set_agc_stepSizePa */
int afe_wrap_set_agc_stepSizePa(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_agc_stepSizePa(chSel, val);

    return errorStatus;
}

/* Start AGC wrapper: afe_wrap_set_agc_enablePa */
int afe_wrap_set_agc_enablePa(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_agc_enablePa(chSel, val);

    return errorStatus;
}

/* Start AGC wrapper: afe_wrap_set_agc_thresholdPd */
int afe_wrap_set_agc_thresholdPd(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_agc_thresholdPd(chSel, val);

    return errorStatus;
}

/* Start AGC wrapper: afe_wrap_set_agc_windowLenPd */
int afe_wrap_set_agc_windowLenPd(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint32_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint32_t));
    errorStatus = afe_set_agc_windowLenPd(chSel, val);

    return errorStatus;
}

/* Start AGC wrapper: afe_wrap_set_agc_stepSizePd */
int afe_wrap_set_agc_stepSizePd(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_agc_stepSizePd(chSel, val);

    return errorStatus;
}

/* Start AGC wrapper: afe_wrap_set_agc_enablePd */
int afe_wrap_set_agc_enablePd(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_agc_enablePd(chSel, val);

    return errorStatus;
}

afeAgcSysParamWrapFunction agcWrapperFunctionTable[AFE77D_NUM_AGC_PARAMS] = {
    afe_wrap_set_agc_thresholdSa, /* index : 0 */
    afe_wrap_set_agc_windowLenSa, /* index : 1 */
    afe_wrap_set_agc_stepSizeSa, /* index : 2 */
    afe_wrap_set_agc_numHitsSa, /* index : 3 */
    afe_wrap_set_agc_enableSa, /* index : 4 */
    afe_wrap_set_agc_thresholdBa, /* index : 5 */
    afe_wrap_set_agc_windowLenBa, /* index : 6 */
    afe_wrap_set_agc_stepSizeBa, /* index : 7 */
    afe_wrap_set_agc_numHitsBa, /* index : 8 */
    afe_wrap_set_agc_enableBa, /* index : 9 */
    afe_wrap_set_agc_thresholdSd, /* index : 10 */
    afe_wrap_set_agc_windowLenSd, /* index : 11 */
    afe_wrap_set_agc_numHitsSd, /* index : 12 */
    afe_wrap_set_agc_stepSizeSd, /* index : 13 */
    afe_wrap_set_agc_enableSd, /* index : 14 */
    afe_wrap_set_agc_thresholdBd, /* index : 15 */
    afe_wrap_set_agc_windowLenBd, /* index : 16 */
    afe_wrap_set_agc_stepSizeBd, /* index : 17 */
    afe_wrap_set_agc_numHitsBd, /* index : 18 */
    afe_wrap_set_agc_enableBd, /* index : 19 */
    afe_wrap_set_agc_enableEl, /* index : 20 */
    afe_wrap_set_agc_lnabypassGain, /* index : 21 */
    afe_wrap_set_agc_gainMargin, /* index : 22 */
    afe_wrap_set_agc_dgcEnable, /* index : 23 */
    afe_wrap_set_agc_dgcMode, /* index : 24 */
    afe_wrap_set_agc_coarseIndexBits, /* index : 25 */
    afe_wrap_set_agc_coarseStep, /* index : 26 */
    afe_wrap_set_agc_floatingPointMode, /* index : 27 */
    afe_wrap_set_agc_floatingPointFormat, /* index : 28 */
    afe_wrap_set_agc_enableIa, /* index : 29 */
    afe_wrap_set_agc_gainControl, /* index : 30 */
    afe_wrap_set_agc_extLnaBlankingTime, /* index : 31 */
    afe_wrap_set_agc_thresholdPa, /* index : 32 */
    afe_wrap_set_agc_windowLenPa, /* index : 33 */
    afe_wrap_set_agc_stepSizePa, /* index : 34 */
    afe_wrap_set_agc_enablePa, /* index : 35 */
    afe_wrap_set_agc_thresholdPd, /* index : 36 */
    afe_wrap_set_agc_windowLenPd, /* index : 37 */
    afe_wrap_set_agc_stepSizePd, /* index : 38 */
    afe_wrap_set_agc_enablePd /* index : 39 */
};

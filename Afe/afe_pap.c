#include "afe_pap.h"
#include <string.h>

#define AFE_PAP_NUM_CHANNELS 4U

static afe77DPapSystemParamsStruct_t afe_pap_params[AFE_PAP_NUM_CHANNELS];

static uint8_t afe_pap_tx_channel_remap[AFE_PAP_NUM_CHANNELS] = {0U,1U,2U,3U};
static uint8_t afe_pap_tx_ch_sel_remap(uint8_t chSel)
{
    uint8_t mapped=0; uint8_t i;
    for(i=0;i<AFE_PAP_NUM_CHANNELS;i++) if((chSel>>i)&1U) mapped |= (uint8_t)(1U<<afe_pap_tx_channel_remap[i]);
    return mapped;
}
static uint8_t afe_pap_tx_ch_no_remap(uint8_t chNo)
{
    if(chNo >= AFE_PAP_NUM_CHANNELS) return chNo;
    return afe_pap_tx_channel_remap[chNo];
}

int set_pap_enable(uint8_t chSel, uint8_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].enable = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_enable(uint8_t chNo, uint8_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].enable;
    return AFE_RET_OK;
}
int set_pap_maEnable(uint8_t chSel, uint8_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].maEnable = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_maEnable(uint8_t chNo, uint8_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].maEnable;
    return AFE_RET_OK;
}
int set_pap_maNumSample(uint8_t chSel, uint8_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].maNumSample = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_maNumSample(uint8_t chNo, uint8_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].maNumSample;
    return AFE_RET_OK;
}
int set_pap_maWindowCntr(uint8_t chSel, uint16_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].maWindowCntr = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_maWindowCntr(uint8_t chNo, uint16_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].maWindowCntr;
    return AFE_RET_OK;
}
int set_pap_maWindowCntrTh(uint8_t chSel, uint16_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].maWindowCntrTh = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_maWindowCntrTh(uint8_t chNo, uint16_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].maWindowCntrTh;
    return AFE_RET_OK;
}
int set_pap_maThresh(uint8_t chSel, uint16_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].maThresh = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_maThresh(uint8_t chNo, uint16_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].maThresh;
    return AFE_RET_OK;
}
int set_pap_hpfEnable(uint8_t chSel, uint8_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].hpfEnable = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_hpfEnable(uint8_t chNo, uint8_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].hpfEnable;
    return AFE_RET_OK;
}
int set_pap_hpfNumSample(uint8_t chSel, uint8_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].hpfNumSample = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_hpfNumSample(uint8_t chNo, uint8_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].hpfNumSample;
    return AFE_RET_OK;
}
int set_pap_hpfWindowCntr(uint8_t chSel, uint16_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].hpfWindowCntr = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_hpfWindowCntr(uint8_t chNo, uint16_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].hpfWindowCntr;
    return AFE_RET_OK;
}
int set_pap_hpfWindowCntrTh(uint8_t chSel, uint16_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].hpfWindowCntrTh = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_hpfWindowCntrTh(uint8_t chNo, uint16_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].hpfWindowCntrTh;
    return AFE_RET_OK;
}
int set_pap_hpfThresh(uint8_t chSel, uint16_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].hpfThresh = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_hpfThresh(uint8_t chNo, uint16_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].hpfThresh;
    return AFE_RET_OK;
}
int set_pap_avgPwrBlkLen(uint8_t chSel, uint8_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].avgPwrBlkLen = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_avgPwrBlkLen(uint8_t chNo, uint8_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].avgPwrBlkLen;
    return AFE_RET_OK;
}
int set_pap_avgPwrEnable(uint8_t chSel, uint8_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].avgPwrEnable = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_avgPwrEnable(uint8_t chNo, uint8_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].avgPwrEnable;
    return AFE_RET_OK;
}
int set_pap_powerMeterEnable(uint8_t chSel, uint8_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].powerMeterEnable = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_powerMeterEnable(uint8_t chNo, uint8_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].powerMeterEnable;
    return AFE_RET_OK;
}
int set_pap_avgPwrTrigSetThresh(uint8_t chSel, uint16_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].avgPwrTrigSetThresh = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_avgPwrTrigSetThresh(uint8_t chNo, uint16_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].avgPwrTrigSetThresh;
    return AFE_RET_OK;
}
int set_pap_avgPwrTrigSetWindowCntr(uint8_t chSel, uint16_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].avgPwrTrigSetWindowCntr = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_avgPwrTrigSetWindowCntr(uint8_t chNo, uint16_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].avgPwrTrigSetWindowCntr;
    return AFE_RET_OK;
}
int set_pap_avgPwrTrigSetWindowCntrTh(uint8_t chSel, uint16_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].avgPwrTrigSetWindowCntrTh = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_avgPwrTrigSetWindowCntrTh(uint8_t chNo, uint16_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].avgPwrTrigSetWindowCntrTh;
    return AFE_RET_OK;
}
int set_pap_avgPwrTrigRelThresh(uint8_t chSel, uint16_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].avgPwrTrigRelThresh = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_avgPwrTrigRelThresh(uint8_t chNo, uint16_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].avgPwrTrigRelThresh;
    return AFE_RET_OK;
}
int set_pap_avgPwrTrigRelWindowCntr(uint8_t chSel, uint16_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].avgPwrTrigRelWindowCntr = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_avgPwrTrigRelWindowCntr(uint8_t chNo, uint16_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].avgPwrTrigRelWindowCntr;
    return AFE_RET_OK;
}
int set_pap_avgPwrTrigRelWindowCntrTh(uint8_t chSel, uint16_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].avgPwrTrigRelWindowCntrTh = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_avgPwrTrigRelWindowCntrTh(uint8_t chNo, uint16_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].avgPwrTrigRelWindowCntrTh;
    return AFE_RET_OK;
}
int set_pap_peakPwrEnable(uint8_t chSel, uint8_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].peakPwrEnable = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_peakPwrEnable(uint8_t chNo, uint8_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].peakPwrEnable;
    return AFE_RET_OK;
}
int set_pap_peakPwrTrigSetThresh(uint8_t chSel, uint16_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].peakPwrTrigSetThresh = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_peakPwrTrigSetThresh(uint8_t chNo, uint16_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].peakPwrTrigSetThresh;
    return AFE_RET_OK;
}
int set_pap_peakPwrTrigSetWindowCntr(uint8_t chSel, uint16_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].peakPwrTrigSetWindowCntr = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_peakPwrTrigSetWindowCntr(uint8_t chNo, uint16_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].peakPwrTrigSetWindowCntr;
    return AFE_RET_OK;
}
int set_pap_peakPwrTrigSetWindowCntrTh(uint8_t chSel, uint16_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].peakPwrTrigSetWindowCntrTh = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_peakPwrTrigSetWindowCntrTh(uint8_t chNo, uint16_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].peakPwrTrigSetWindowCntrTh;
    return AFE_RET_OK;
}
int set_pap_peakPwrTrigRelThresh(uint8_t chSel, uint16_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].peakPwrTrigRelThresh = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_peakPwrTrigRelThresh(uint8_t chNo, uint16_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].peakPwrTrigRelThresh;
    return AFE_RET_OK;
}
int set_pap_peakPwrTrigRelWindowCntr(uint8_t chSel, uint16_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].peakPwrTrigRelWindowCntr = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_peakPwrTrigRelWindowCntr(uint8_t chNo, uint16_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].peakPwrTrigRelWindowCntr;
    return AFE_RET_OK;
}
int set_pap_peakPwrTrigRelWindowCntrTh(uint8_t chSel, uint16_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].peakPwrTrigRelWindowCntrTh = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_peakPwrTrigRelWindowCntrTh(uint8_t chNo, uint16_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].peakPwrTrigRelWindowCntrTh;
    return AFE_RET_OK;
}
int set_pap_multMode(uint8_t chSel, uint8_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].multMode = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_multMode(uint8_t chNo, uint8_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].multMode;
    return AFE_RET_OK;
}
int set_pap_rampDownStartVal(uint8_t chSel, uint8_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].rampDownStartVal = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_rampDownStartVal(uint8_t chNo, uint8_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].rampDownStartVal;
    return AFE_RET_OK;
}
int set_pap_rampDownEndVal(uint8_t chSel, uint8_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].rampDownEndVal = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_rampDownEndVal(uint8_t chNo, uint8_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].rampDownEndVal;
    return AFE_RET_OK;
}
int set_pap_attnStepSize(uint8_t chSel, uint8_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].attnStepSize = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_attnStepSize(uint8_t chNo, uint8_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].attnStepSize;
    return AFE_RET_OK;
}
int set_pap_attnStepUpdateCycles(uint8_t chSel, uint8_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].attnStepUpdateCycles = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_attnStepUpdateCycles(uint8_t chNo, uint8_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].attnStepUpdateCycles;
    return AFE_RET_OK;
}
int set_pap_triggerToRampDown(uint8_t chSel, uint16_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].triggerToRampDown = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_triggerToRampDown(uint8_t chNo, uint16_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].triggerToRampDown;
    return AFE_RET_OK;
}
int set_pap_sampleHoldToRampDownLgs(uint8_t chSel, uint16_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].sampleHoldToRampDownLgs = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_sampleHoldToRampDownLgs(uint8_t chNo, uint16_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].sampleHoldToRampDownLgs;
    return AFE_RET_OK;
}
int set_pap_waitCounter(uint8_t chSel, uint16_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].waitCounter = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_waitCounter(uint8_t chNo, uint16_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].waitCounter;
    return AFE_RET_OK;
}
int set_pap_rampUpStartVal(uint8_t chSel, uint8_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].rampUpStartVal = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_rampUpStartVal(uint8_t chNo, uint8_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].rampUpStartVal;
    return AFE_RET_OK;
}
int set_pap_rampUpEndVal(uint8_t chSel, uint8_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].rampUpEndVal = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_rampUpEndVal(uint8_t chNo, uint8_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].rampUpEndVal;
    return AFE_RET_OK;
}
int set_pap_gainStepSize(uint8_t chSel, uint8_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].gainStepSize = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_gainStepSize(uint8_t chNo, uint8_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].gainStepSize;
    return AFE_RET_OK;
}
int set_pap_gainStepUpdateCycles(uint8_t chSel, uint8_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].gainStepUpdateCycles = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_gainStepUpdateCycles(uint8_t chNo, uint8_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].gainStepUpdateCycles;
    return AFE_RET_OK;
}
int set_pap_triggerClearToRampUp(uint8_t chSel, uint16_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].triggerClearToRampUp = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_triggerClearToRampUp(uint8_t chNo, uint16_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].triggerClearToRampUp;
    return AFE_RET_OK;
}
int set_pap_detectInWaitState(uint8_t chSel, uint8_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].detectInWaitState = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_detectInWaitState(uint8_t chNo, uint8_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].detectInWaitState;
    return AFE_RET_OK;
}
int set_pap_rampStickyMode(uint8_t chSel, uint8_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].rampStickyMode = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_rampStickyMode(uint8_t chNo, uint8_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].rampStickyMode;
    return AFE_RET_OK;
}
int set_pap_sampleHoldEn(uint8_t chSel, uint8_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].sampleHoldEn = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_sampleHoldEn(uint8_t chNo, uint8_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].sampleHoldEn;
    return AFE_RET_OK;
}
int set_pap_progValueHoldEn(uint8_t chSel, uint8_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].progValueHoldEn = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_progValueHoldEn(uint8_t chNo, uint8_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].progValueHoldEn;
    return AFE_RET_OK;
}
int set_pap_progValueHoldI(uint8_t chSel, uint16_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].progValueHoldI = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_progValueHoldI(uint8_t chNo, uint16_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].progValueHoldI;
    return AFE_RET_OK;
}
int set_pap_progValueHoldQ(uint8_t chSel, uint16_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].progValueHoldQ = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_progValueHoldQ(uint8_t chNo, uint16_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].progValueHoldQ;
    return AFE_RET_OK;
}
int set_pap_satOvrDetEn(uint8_t chSel, uint8_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].satOvrDetEn = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_satOvrDetEn(uint8_t chNo, uint8_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].satOvrDetEn;
    return AFE_RET_OK;
}
int set_pap_satOvrWindowCntr(uint8_t chSel, uint16_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].satOvrWindowCntr = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_satOvrWindowCntr(uint8_t chNo, uint16_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].satOvrWindowCntr;
    return AFE_RET_OK;
}
int set_pap_satOvrWindowCntrTh(uint8_t chSel, uint16_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].satOvrWindowCntrTh = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_satOvrWindowCntrTh(uint8_t chNo, uint16_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].satOvrWindowCntrTh;
    return AFE_RET_OK;
}
int set_pap_satOvrMask(uint8_t chSel, uint8_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].satOvrMask = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_satOvrMask(uint8_t chNo, uint8_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].satOvrMask;
    return AFE_RET_OK;
}
int set_pap_alarmPulseGpio(uint8_t chSel, uint32_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].alarmPulseGpio = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_alarmPulseGpio(uint8_t chNo, uint32_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].alarmPulseGpio;
    return AFE_RET_OK;
}
int set_pap_alarmChannelMask(uint8_t chSel, uint8_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].alarmChannelMask = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_alarmChannelMask(uint8_t chNo, uint8_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].alarmChannelMask;
    return AFE_RET_OK;
}
int set_pap_alarmMask(uint8_t chSel, uint32_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].alarmMask = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_alarmMask(uint8_t chNo, uint32_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].alarmMask;
    return AFE_RET_OK;
}
int set_pap_alarmPinDynamicMode(uint8_t chSel, uint8_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].alarmPinDynamicMode = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_alarmPinDynamicMode(uint8_t chNo, uint8_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].alarmPinDynamicMode;
    return AFE_RET_OK;
}
int set_pap_pulseAlarmMode(uint8_t chSel, uint8_t val)
{
    
    chSel = afe_pap_tx_ch_sel_remap(chSel);
    for (uint8_t chNo = 0; chNo < 4U; chNo++)
    {
        if (((chSel >> chNo) & 1) == 1)
        {
            afe_pap_params[chNo].pulseAlarmMode = val;
        }
    }
    return AFE_RET_OK;
}
int get_pap_pulseAlarmMode(uint8_t chNo, uint8_t *val)
{
    
    chNo = afe_pap_tx_ch_no_remap(chNo);
    *val = afe_pap_params[chNo].pulseAlarmMode;
    return AFE_RET_OK;
}

int wrap_set_pap_enable(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_pap_enable(chSel, val);

    return errorStatus;
}
int wrap_set_pap_maEnable(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_pap_maEnable(chSel, val);

    return errorStatus;
}
int wrap_set_pap_maNumSample(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_pap_maNumSample(chSel, val);

    return errorStatus;
}
int wrap_set_pap_maWindowCntr(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint16_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_pap_maWindowCntr(chSel, val);

    return errorStatus;
}
int wrap_set_pap_maWindowCntrTh(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint16_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_pap_maWindowCntrTh(chSel, val);

    return errorStatus;
}
int wrap_set_pap_maThresh(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint16_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_pap_maThresh(chSel, val);

    return errorStatus;
}
int wrap_set_pap_hpfEnable(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_pap_hpfEnable(chSel, val);

    return errorStatus;
}
int wrap_set_pap_hpfNumSample(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_pap_hpfNumSample(chSel, val);

    return errorStatus;
}
int wrap_set_pap_hpfWindowCntr(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint16_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_pap_hpfWindowCntr(chSel, val);

    return errorStatus;
}
int wrap_set_pap_hpfWindowCntrTh(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint16_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_pap_hpfWindowCntrTh(chSel, val);

    return errorStatus;
}
int wrap_set_pap_hpfThresh(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint16_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_pap_hpfThresh(chSel, val);

    return errorStatus;
}
int wrap_set_pap_avgPwrBlkLen(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_pap_avgPwrBlkLen(chSel, val);

    return errorStatus;
}
int wrap_set_pap_avgPwrEnable(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_pap_avgPwrEnable(chSel, val);

    return errorStatus;
}
int wrap_set_pap_powerMeterEnable(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_pap_powerMeterEnable(chSel, val);

    return errorStatus;
}
int wrap_set_pap_avgPwrTrigSetThresh(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint16_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_pap_avgPwrTrigSetThresh(chSel, val);

    return errorStatus;
}
int wrap_set_pap_avgPwrTrigSetWindowCntr(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint16_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_pap_avgPwrTrigSetWindowCntr(chSel, val);

    return errorStatus;
}
int wrap_set_pap_avgPwrTrigSetWindowCntrTh(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint16_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_pap_avgPwrTrigSetWindowCntrTh(chSel, val);

    return errorStatus;
}
int wrap_set_pap_avgPwrTrigRelThresh(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint16_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_pap_avgPwrTrigRelThresh(chSel, val);

    return errorStatus;
}
int wrap_set_pap_avgPwrTrigRelWindowCntr(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint16_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_pap_avgPwrTrigRelWindowCntr(chSel, val);

    return errorStatus;
}
int wrap_set_pap_avgPwrTrigRelWindowCntrTh(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint16_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_pap_avgPwrTrigRelWindowCntrTh(chSel, val);

    return errorStatus;
}
int wrap_set_pap_peakPwrEnable(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_pap_peakPwrEnable(chSel, val);

    return errorStatus;
}
int wrap_set_pap_peakPwrTrigSetThresh(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint16_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_pap_peakPwrTrigSetThresh(chSel, val);

    return errorStatus;
}
int wrap_set_pap_peakPwrTrigSetWindowCntr(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint16_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_pap_peakPwrTrigSetWindowCntr(chSel, val);

    return errorStatus;
}
int wrap_set_pap_peakPwrTrigSetWindowCntrTh(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint16_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_pap_peakPwrTrigSetWindowCntrTh(chSel, val);

    return errorStatus;
}
int wrap_set_pap_peakPwrTrigRelThresh(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint16_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_pap_peakPwrTrigRelThresh(chSel, val);

    return errorStatus;
}
int wrap_set_pap_peakPwrTrigRelWindowCntr(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint16_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_pap_peakPwrTrigRelWindowCntr(chSel, val);

    return errorStatus;
}
int wrap_set_pap_peakPwrTrigRelWindowCntrTh(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint16_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_pap_peakPwrTrigRelWindowCntrTh(chSel, val);

    return errorStatus;
}
int wrap_set_pap_multMode(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_pap_multMode(chSel, val);

    return errorStatus;
}
int wrap_set_pap_rampDownStartVal(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_pap_rampDownStartVal(chSel, val);

    return errorStatus;
}
int wrap_set_pap_rampDownEndVal(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_pap_rampDownEndVal(chSel, val);

    return errorStatus;
}
int wrap_set_pap_attnStepSize(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_pap_attnStepSize(chSel, val);

    return errorStatus;
}
int wrap_set_pap_attnStepUpdateCycles(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_pap_attnStepUpdateCycles(chSel, val);

    return errorStatus;
}
int wrap_set_pap_triggerToRampDown(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint16_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_pap_triggerToRampDown(chSel, val);

    return errorStatus;
}
int wrap_set_pap_sampleHoldToRampDownLgs(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint16_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_pap_sampleHoldToRampDownLgs(chSel, val);

    return errorStatus;
}
int wrap_set_pap_waitCounter(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint16_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_pap_waitCounter(chSel, val);

    return errorStatus;
}
int wrap_set_pap_rampUpStartVal(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_pap_rampUpStartVal(chSel, val);

    return errorStatus;
}
int wrap_set_pap_rampUpEndVal(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_pap_rampUpEndVal(chSel, val);

    return errorStatus;
}
int wrap_set_pap_gainStepSize(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_pap_gainStepSize(chSel, val);

    return errorStatus;
}
int wrap_set_pap_gainStepUpdateCycles(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_pap_gainStepUpdateCycles(chSel, val);

    return errorStatus;
}
int wrap_set_pap_triggerClearToRampUp(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint16_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_pap_triggerClearToRampUp(chSel, val);

    return errorStatus;
}
int wrap_set_pap_detectInWaitState(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_pap_detectInWaitState(chSel, val);

    return errorStatus;
}
int wrap_set_pap_rampStickyMode(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_pap_rampStickyMode(chSel, val);

    return errorStatus;
}
int wrap_set_pap_sampleHoldEn(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_pap_sampleHoldEn(chSel, val);

    return errorStatus;
}
int wrap_set_pap_progValueHoldEn(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_pap_progValueHoldEn(chSel, val);

    return errorStatus;
}
int wrap_set_pap_progValueHoldI(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint16_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_pap_progValueHoldI(chSel, val);

    return errorStatus;
}
int wrap_set_pap_progValueHoldQ(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint16_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_pap_progValueHoldQ(chSel, val);

    return errorStatus;
}
int wrap_set_pap_satOvrDetEn(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_pap_satOvrDetEn(chSel, val);

    return errorStatus;
}
int wrap_set_pap_satOvrWindowCntr(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint16_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_pap_satOvrWindowCntr(chSel, val);

    return errorStatus;
}
int wrap_set_pap_satOvrWindowCntrTh(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint16_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = set_pap_satOvrWindowCntrTh(chSel, val);

    return errorStatus;
}
int wrap_set_pap_satOvrMask(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_pap_satOvrMask(chSel, val);

    return errorStatus;
}
int wrap_set_pap_alarmPulseGpio(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint32_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint32_t));
    errorStatus = set_pap_alarmPulseGpio(chSel, val);

    return errorStatus;
}
int wrap_set_pap_alarmChannelMask(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_pap_alarmChannelMask(chSel, val);

    return errorStatus;
}
int wrap_set_pap_alarmMask(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint32_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint32_t));
    errorStatus = set_pap_alarmMask(chSel, val);

    return errorStatus;
}
int wrap_set_pap_alarmPinDynamicMode(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_pap_alarmPinDynamicMode(chSel, val);

    return errorStatus;
}
int wrap_set_pap_pulseAlarmMode(uint8_t *dimArray, uint8_t *valByteArray)
{
    uint8_t errorStatus = 0;

    if (!(dimArray != NULL)) return AFE_RET_FAIL;
    if (!(valByteArray != NULL)) return AFE_RET_FAIL;

    uint8_t chSel = 0;
    uint8_t val = 0;

    memcpy(&chSel, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = set_pap_pulseAlarmMode(chSel, val);

    return errorStatus;
}

afePapSysParamWrapFunction papWrapperFunctionTable[AFE_PAP_NUM_PARAMS] =
{
    wrap_set_pap_enable,
    wrap_set_pap_maEnable,
    wrap_set_pap_maNumSample,
    wrap_set_pap_maWindowCntr,
    wrap_set_pap_maWindowCntrTh,
    wrap_set_pap_maThresh,
    wrap_set_pap_hpfEnable,
    wrap_set_pap_hpfNumSample,
    wrap_set_pap_hpfWindowCntr,
    wrap_set_pap_hpfWindowCntrTh,
    wrap_set_pap_hpfThresh,
    wrap_set_pap_avgPwrBlkLen,
    wrap_set_pap_avgPwrEnable,
    wrap_set_pap_powerMeterEnable,
    wrap_set_pap_avgPwrTrigSetThresh,
    wrap_set_pap_avgPwrTrigSetWindowCntr,
    wrap_set_pap_avgPwrTrigSetWindowCntrTh,
    wrap_set_pap_avgPwrTrigRelThresh,
    wrap_set_pap_avgPwrTrigRelWindowCntr,
    wrap_set_pap_avgPwrTrigRelWindowCntrTh,
    wrap_set_pap_peakPwrEnable,
    wrap_set_pap_peakPwrTrigSetThresh,
    wrap_set_pap_peakPwrTrigSetWindowCntr,
    wrap_set_pap_peakPwrTrigSetWindowCntrTh,
    wrap_set_pap_peakPwrTrigRelThresh,
    wrap_set_pap_peakPwrTrigRelWindowCntr,
    wrap_set_pap_peakPwrTrigRelWindowCntrTh,
    wrap_set_pap_multMode,
    wrap_set_pap_rampDownStartVal,
    wrap_set_pap_rampDownEndVal,
    wrap_set_pap_attnStepSize,
    wrap_set_pap_attnStepUpdateCycles,
    wrap_set_pap_triggerToRampDown,
    wrap_set_pap_sampleHoldToRampDownLgs,
    wrap_set_pap_waitCounter,
    wrap_set_pap_rampUpStartVal,
    wrap_set_pap_rampUpEndVal,
    wrap_set_pap_gainStepSize,
    wrap_set_pap_gainStepUpdateCycles,
    wrap_set_pap_triggerClearToRampUp,
    wrap_set_pap_detectInWaitState,
    wrap_set_pap_rampStickyMode,
    wrap_set_pap_sampleHoldEn,
    wrap_set_pap_progValueHoldEn,
    wrap_set_pap_progValueHoldI,
    wrap_set_pap_progValueHoldQ,
    wrap_set_pap_satOvrDetEn,
    wrap_set_pap_satOvrWindowCntr,
    wrap_set_pap_satOvrWindowCntrTh,
    wrap_set_pap_satOvrMask,
    wrap_set_pap_alarmPulseGpio,
    wrap_set_pap_alarmChannelMask,
    wrap_set_pap_alarmMask,
    wrap_set_pap_alarmPinDynamicMode,
    wrap_set_pap_pulseAlarmMode
};

const afe77DPapSystemParamsStruct_t *afePapGetParams(void)
{
    return afe_pap_params;
}

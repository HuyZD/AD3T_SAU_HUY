#include "afe_setters.h"

#include <stddef.h>
#include <stdint.h>

/*
 * Global Linux-side AFE system parameter state.
 *
 * The TI CAPI keeps this state in AFE77D_CURR_SYSPARAM. In the Linux
 * port there is no TI instance object, so the same state is represented
 * by this single global structure.
 */
afe77DSystemParamsStruct_t g_afeSysParams;

/*
 * Set AFE system parameter: chipId.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_chipId(uint32_t val)
{
g_afeSysParams.chipId = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: chipVersion.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_chipVersion(uint8_t val)
{
g_afeSysParams.chipVersion = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: fwPatchSize.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_fwPatchSize(uint16_t val)
{
g_afeSysParams.fwPatchSize = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: spiInUseForPllAccess.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_spiInUseForPllAccess(uint8_t val)
{
g_afeSysParams.spiInUseForPllAccess = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: X.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_X(uint32_t val)
{
g_afeSysParams.X = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: spiMode.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_spiMode(uint8_t val)
{
g_afeSysParams.spiMode = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: rxEnable.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_rxEnable(uint16_t val)
{
g_afeSysParams.rxEnable = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: fbEnable.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_fbEnable(uint16_t val)
{
g_afeSysParams.fbEnable = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: txEnable.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_txEnable(uint16_t val)
{
g_afeSysParams.txEnable = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: FRef.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_FRef(uint32_t val)
{
g_afeSysParams.FRef = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: Fs.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_Fs(uint32_t val)
{
g_afeSysParams.Fs = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: pllMuxModes.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_pllMuxModes(uint8_t val)
{
g_afeSysParams.pllMuxModes = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: pllLo.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_pllLo(uint8_t pllNo, uint64_t val)
{
if (!(pllNo < 5))
        return AFE_RET_FAIL;

    g_afeSysParams.pllLo[pllNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: usePllExternalLoClock.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_usePllExternalLoClock(uint8_t externalLoNo, uint8_t val)
{
if (!(externalLoNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.usePllExternalLoClock[externalLoNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: halfRateModeRx.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_halfRateModeRx(uint8_t topNo, uint8_t val)
{
if (!(topNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.halfRateModeRx[topNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: halfRateModeFb.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_halfRateModeFb(uint8_t topNo, uint8_t val)
{
if (!(topNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.halfRateModeFb[topNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: halfRateModeTx.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_halfRateModeTx(uint8_t topNo, uint8_t val)
{
if (!(topNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.halfRateModeTx[topNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: mode2t2r.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_mode2t2r(uint8_t val)
{
g_afeSysParams.mode2t2r = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: RRFMode.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_RRFMode(uint8_t topNo, uint8_t val)
{
if (!(topNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.RRFMode[topNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: useSpiSysref.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_useSpiSysref(uint8_t val)
{
g_afeSysParams.useSpiSysref = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: continuousSysref.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_continuousSysref(uint8_t val)
{
g_afeSysParams.continuousSysref = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: jesdLoopbackEn.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_jesdLoopbackEn(uint8_t val)
{
g_afeSysParams.jesdLoopbackEn = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: rxToTxPostDigLoopbackEn.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_rxToTxPostDigLoopbackEn(uint8_t val)
{
g_afeSysParams.rxToTxPostDigLoopbackEn = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: rxToTxPostDigLoopbackMux.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_rxToTxPostDigLoopbackMux(uint8_t val)
{
g_afeSysParams.rxToTxPostDigLoopbackMux = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: jesdLvdsSync.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_jesdLvdsSync(uint8_t lvdsSyncNo, uint8_t val)
{
if (!(lvdsSyncNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.jesdLvdsSync[lvdsSyncNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: syncLoopBack.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_syncLoopBack(uint8_t val)
{
g_afeSysParams.syncLoopBack = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: executeLinkUpSequenceSeparately.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_executeLinkUpSequenceSeparately(uint8_t val)
{
g_afeSysParams.executeLinkUpSequenceSeparately = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: serdesFirmware.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_serdesFirmware(uint8_t val)
{
g_afeSysParams.serdesFirmware = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: doSerdesAdaptationSeparately.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_doSerdesAdaptationSeparately(uint8_t val)
{
g_afeSysParams.doSerdesAdaptationSeparately = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: serdesTxLanePolarity.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_serdesTxLanePolarity(uint8_t serdesLaneNo, uint8_t val)
{
if (!(serdesLaneNo < 4))
        return AFE_RET_FAIL;

    g_afeSysParams.serdesTxLanePolarity[serdesLaneNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: serdesAcCoupling.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_serdesAcCoupling(uint8_t val)
{
g_afeSysParams.serdesAcCoupling = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: serdesTxPreCursor.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_serdesTxPreCursor(uint8_t serdesLaneNo, uint8_t val)
{
if (!(serdesLaneNo < 4))
        return AFE_RET_FAIL;

    g_afeSysParams.serdesTxPreCursor[serdesLaneNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: serdesTxPostCursor.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_serdesTxPostCursor(uint8_t serdesLaneNo, uint8_t val)
{
if (!(serdesLaneNo < 4))
        return AFE_RET_FAIL;

    g_afeSysParams.serdesTxPostCursor[serdesLaneNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: serdesTxMainCursor.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_serdesTxMainCursor(uint8_t serdesLaneNo, uint8_t val)
{
if (!(serdesLaneNo < 4))
        return AFE_RET_FAIL;

    g_afeSysParams.serdesTxMainCursor[serdesLaneNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: serdesRxLanePolarity.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_serdesRxLanePolarity(uint8_t serdesLaneNo, uint8_t val)
{
if (!(serdesLaneNo < 4))
        return AFE_RET_FAIL;

    g_afeSysParams.serdesRxLanePolarity[serdesLaneNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: serdesManualCTLEEn.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_serdesManualCTLEEn(uint8_t val)
{
g_afeSysParams.serdesManualCTLEEn = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: serdesManualCTLE.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_serdesManualCTLE(uint8_t serdesLaneNo, uint8_t val)
{
if (!(serdesLaneNo < 4))
        return AFE_RET_FAIL;

    g_afeSysParams.serdesManualCTLE[serdesLaneNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: jesdTxSystemMode.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_jesdTxSystemMode(uint8_t val)
{
g_afeSysParams.jesdTxSystemMode = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: jesdTxProtocol.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_jesdTxProtocol(uint8_t val)
{
g_afeSysParams.jesdTxProtocol = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: LMFSHdRx_L.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_LMFSHdRx_L(uint8_t mapperNo, uint8_t val)
{
if (!(mapperNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.LMFSHdRx_L[mapperNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: LMFSHdRx_M.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_LMFSHdRx_M(uint8_t mapperNo, uint8_t val)
{
if (!(mapperNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.LMFSHdRx_M[mapperNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: LMFSHdRx_F.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_LMFSHdRx_F(uint8_t mapperNo, uint8_t val)
{
if (!(mapperNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.LMFSHdRx_F[mapperNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: LMFSHdRx_S.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_LMFSHdRx_S(uint8_t mapperNo, uint8_t val)
{
if (!(mapperNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.LMFSHdRx_S[mapperNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: LMFSHdRx_Hd.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_LMFSHdRx_Hd(uint8_t mapperNo, uint8_t val)
{
if (!(mapperNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.LMFSHdRx_Hd[mapperNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: LMFSHdRx_Misc.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_LMFSHdRx_Misc(uint8_t mapperNo, uint8_t val)
{
if (!(mapperNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.LMFSHdRx_Misc[mapperNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: LMFSHdFb_L.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_LMFSHdFb_L(uint8_t mapperNo, uint8_t val)
{
if (!(mapperNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.LMFSHdFb_L[mapperNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: LMFSHdFb_M.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_LMFSHdFb_M(uint8_t mapperNo, uint8_t val)
{
if (!(mapperNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.LMFSHdFb_M[mapperNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: LMFSHdFb_F.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_LMFSHdFb_F(uint8_t mapperNo, uint8_t val)
{
if (!(mapperNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.LMFSHdFb_F[mapperNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: LMFSHdFb_S.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_LMFSHdFb_S(uint8_t mapperNo, uint8_t val)
{
if (!(mapperNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.LMFSHdFb_S[mapperNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: LMFSHdFb_Hd.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_LMFSHdFb_Hd(uint8_t mapperNo, uint8_t val)
{
if (!(mapperNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.LMFSHdFb_Hd[mapperNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: LMFSHdFb_Misc.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_LMFSHdFb_Misc(uint8_t mapperNo, uint8_t val)
{
if (!(mapperNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.LMFSHdFb_Misc[mapperNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: jesdTxLaneMux.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_jesdTxLaneMux(uint8_t jesdLaneNo, uint8_t val)
{
if (!(jesdLaneNo < 4))
        return AFE_RET_FAIL;

    g_afeSysParams.jesdTxLaneMux[jesdLaneNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: rxJesdTxScr.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_rxJesdTxScr(uint8_t linkNo, uint8_t val)
{
if (!(linkNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.rxJesdTxScr[linkNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: fbJesdTxScr.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_fbJesdTxScr(uint8_t linkNo, uint8_t val)
{
if (!(linkNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.fbJesdTxScr[linkNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: rxJesdTxK.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_rxJesdTxK(uint8_t linkNo, uint8_t val)
{
if (!(linkNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.rxJesdTxK[linkNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: fbJesdTxK.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_fbJesdTxK(uint8_t linkNo, uint8_t val)
{
if (!(linkNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.fbJesdTxK[linkNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: rxJesdTxSyncMux.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_rxJesdTxSyncMux(uint8_t linkNo, uint8_t val)
{
if (!(linkNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.rxJesdTxSyncMux[linkNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: fbJesdTxSyncMux.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_fbJesdTxSyncMux(uint8_t linkNo, uint8_t val)
{
if (!(linkNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.fbJesdTxSyncMux[linkNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: setIlaParams.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_setIlaParams(uint8_t val)
{
g_afeSysParams.setIlaParams = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: rxJesdTxIlaM.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_rxJesdTxIlaM(uint8_t linkNo, uint8_t val)
{
if (!(linkNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.rxJesdTxIlaM[linkNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: fbJesdTxIlaM.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_fbJesdTxIlaM(uint8_t linkNo, uint8_t val)
{
if (!(linkNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.fbJesdTxIlaM[linkNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: rxJesdTxIlaL.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_rxJesdTxIlaL(uint8_t linkNo, uint8_t val)
{
if (!(linkNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.rxJesdTxIlaL[linkNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: fbJesdTxIlaL.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_fbJesdTxIlaL(uint8_t linkNo, uint8_t val)
{
if (!(linkNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.fbJesdTxIlaL[linkNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: jesdTxIlaLid.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_jesdTxIlaLid(uint8_t jesdLaneNo, uint8_t val)
{
if (!(jesdLaneNo < 4))
        return AFE_RET_FAIL;

    g_afeSysParams.jesdTxIlaLid[jesdLaneNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: rxJesdTxLmfcCounter.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_rxJesdTxLmfcCounter(uint8_t linkNo, uint16_t val)
{
if (!(linkNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.rxJesdTxLmfcCounter[linkNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: fbJesdTxLmfcCounter.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_fbJesdTxLmfcCounter(uint8_t linkNo, uint16_t val)
{
if (!(linkNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.fbJesdTxLmfcCounter[linkNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: jesdRxInitLmfcCounter.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_jesdRxInitLmfcCounter(uint8_t linkNo, uint16_t val)
{
if (!(linkNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.jesdRxInitLmfcCounter[linkNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: fbDataMux.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_fbDataMux(uint8_t fbChNo, uint8_t val)
{
if (!(fbChNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.fbDataMux[fbChNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: rxDataMux.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_rxDataMux(uint8_t rxChNo, uint8_t val)
{
if (!(rxChNo < 4))
        return AFE_RET_FAIL;

    g_afeSysParams.rxDataMux[rxChNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: jesdSendZeroesInTddOff.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_jesdSendZeroesInTddOff(uint8_t val)
{
g_afeSysParams.jesdSendZeroesInTddOff = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: jesdRxProtocol.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_jesdRxProtocol(uint8_t val)
{
g_afeSysParams.jesdRxProtocol = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: LMFSHdTx_L.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_LMFSHdTx_L(uint8_t mapperNo, uint8_t val)
{
if (!(mapperNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.LMFSHdTx_L[mapperNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: LMFSHdTx_M.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_LMFSHdTx_M(uint8_t mapperNo, uint8_t val)
{
if (!(mapperNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.LMFSHdTx_M[mapperNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: LMFSHdTx_F.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_LMFSHdTx_F(uint8_t mapperNo, uint8_t val)
{
if (!(mapperNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.LMFSHdTx_F[mapperNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: LMFSHdTx_S.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_LMFSHdTx_S(uint8_t mapperNo, uint8_t val)
{
if (!(mapperNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.LMFSHdTx_S[mapperNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: LMFSHdTx_Hd.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_LMFSHdTx_Hd(uint8_t mapperNo, uint8_t val)
{
if (!(mapperNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.LMFSHdTx_Hd[mapperNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: LMFSHdTx_Misc.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_LMFSHdTx_Misc(uint8_t mapperNo, uint8_t val)
{
if (!(mapperNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.LMFSHdTx_Misc[mapperNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: jesdRxLaneMux.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_jesdRxLaneMux(uint8_t jesdLaneNo, uint8_t val)
{
if (!(jesdLaneNo < 4))
        return AFE_RET_FAIL;

    g_afeSysParams.jesdRxLaneMux[jesdLaneNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: jesdRxRbd.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_jesdRxRbd(uint8_t linkNo, uint8_t val)
{
if (!(linkNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.jesdRxRbd[linkNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: jesdRxScr.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_jesdRxScr(uint8_t linkNo, uint8_t val)
{
if (!(linkNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.jesdRxScr[linkNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: jesdRxK.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_jesdRxK(uint8_t linkNo, uint8_t val)
{
if (!(linkNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.jesdRxK[linkNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: jesdRxSyncMux.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_jesdRxSyncMux(uint8_t linkNo, uint8_t val)
{
if (!(linkNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.jesdRxSyncMux[linkNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: txDataMux.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_txDataMux(uint8_t txChNo, uint8_t val)
{
if (!(txChNo < 4))
        return AFE_RET_FAIL;

    g_afeSysParams.txDataMux[txChNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: ddcFactorRx.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_ddcFactorRx(uint8_t topNo, uint32_t val)
{
if (!(topNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.ddcFactorRx[topNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: ddcFactorFb.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_ddcFactorFb(uint8_t chNo, uint32_t val)
{
if (!(chNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.ddcFactorFb[chNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: ddcFactorDpdFb.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_ddcFactorDpdFb(uint8_t chNo, uint32_t val)
{
if (!(chNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.ddcFactorDpdFb[chNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: fbNco.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_fbNco(uint8_t chNo, uint8_t ncoNo, uint32_t val)
{
if (!(chNo < 2))
        return AFE_RET_FAIL;
    if (!(ncoNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.fbNco[chNo][ncoNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: ducFactorTx.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_ducFactorTx(uint8_t chNo, uint32_t val)
{
if (!(chNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.ducFactorTx[chNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: ducFactorDpdTx.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_ducFactorDpdTx(uint8_t chNo, uint32_t val)
{
if (!(chNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.ducFactorDpdTx[chNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: txLowIfModeEn.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_txLowIfModeEn(uint8_t val)
{
g_afeSysParams.txLowIfModeEn = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: rxLowIfModeEn.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_rxLowIfModeEn(uint8_t val)
{
g_afeSysParams.rxLowIfModeEn = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: fbLowIfModeEn.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_fbLowIfModeEn(uint8_t val)
{
g_afeSysParams.fbLowIfModeEn = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: txLowIfNco.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_txLowIfNco(uint8_t chNo, uint8_t ncoNo, uint32_t val)
{
if (!(chNo < 4))
        return AFE_RET_FAIL;
    if (!(ncoNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.txLowIfNco[chNo][ncoNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: rxLowIfNco.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_rxLowIfNco(uint8_t chNo, uint8_t ncoNo, uint32_t val)
{
if (!(chNo < 4))
        return AFE_RET_FAIL;
    if (!(ncoNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.rxLowIfNco[chNo][ncoNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: fbLowIfNco.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_fbLowIfNco(uint8_t chNo, uint8_t ncoNo, uint32_t val)
{
if (!(chNo < 2))
        return AFE_RET_FAIL;
    if (!(ncoNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.fbLowIfNco[chNo][ncoNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: setTxLoFbNcoFreqForTxCalib.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_setTxLoFbNcoFreqForTxCalib(uint8_t val)
{
g_afeSysParams.setTxLoFbNcoFreqForTxCalib = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: txFbMuxConnectionMode.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_txFbMuxConnectionMode(uint8_t val)
{
g_afeSysParams.txFbMuxConnectionMode = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: txFbMuxControlMode.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_txFbMuxControlMode(uint8_t val)
{
g_afeSysParams.txFbMuxControlMode = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: txFbMuxChannelMap.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_txFbMuxChannelMap(uint8_t pinVal, uint8_t val)
{
if (!(pinVal < 4))
        return AFE_RET_FAIL;

    g_afeSysParams.txFbMuxChannelMap[pinVal] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: enableRxDsaFactoryCal.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_enableRxDsaFactoryCal(uint8_t val)
{
g_afeSysParams.enableRxDsaFactoryCal = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: enableTxDsaFactoryCal.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_enableTxDsaFactoryCal(uint8_t val)
{
g_afeSysParams.enableTxDsaFactoryCal = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: enableTxIqmcLolPowerUpCorr.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_enableTxIqmcLolPowerUpCorr(uint8_t val)
{
g_afeSysParams.enableTxIqmcLolPowerUpCorr = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: enableRxIqmcLolPowerUpCorr.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_enableRxIqmcLolPowerUpCorr(uint8_t val)
{
g_afeSysParams.enableRxIqmcLolPowerUpCorr = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: txDsaCalibMode.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_txDsaCalibMode(uint8_t val)
{
g_afeSysParams.txDsaCalibMode = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: rxDsaCalibMode.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_rxDsaCalibMode(uint8_t val)
{
g_afeSysParams.rxDsaCalibMode = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: enableTxIqmcLolTrackingCorr.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_enableTxIqmcLolTrackingCorr(uint8_t val)
{
g_afeSysParams.enableTxIqmcLolTrackingCorr = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: enableRxIqmcLolTrackingCorr.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_enableRxIqmcLolTrackingCorr(uint8_t val)
{
g_afeSysParams.enableRxIqmcLolTrackingCorr = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: enableTxIqmcLolHostUpdateMode.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_enableTxIqmcLolHostUpdateMode(uint8_t val)
{
g_afeSysParams.enableTxIqmcLolHostUpdateMode = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: txIqmcExternalDelayValue.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_txIqmcExternalDelayValue(uint8_t txChNo, uint16_t val)
{
if (!(txChNo < 4))
        return AFE_RET_FAIL;

    g_afeSysParams.txIqmcExternalDelayValue[txChNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: txIqmcFullBandEstimation.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_txIqmcFullBandEstimation(uint8_t val)
{
g_afeSysParams.txIqmcFullBandEstimation = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: enableTxSigGen.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_enableTxSigGen(uint8_t val)
{
g_afeSysParams.enableTxSigGen = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: enableReliabilityDetector.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_enableReliabilityDetector(uint8_t val)
{
g_afeSysParams.enableReliabilityDetector = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: txDsaUpdateMode.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_txDsaUpdateMode(uint8_t val)
{
g_afeSysParams.txDsaUpdateMode = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: txDsaGainStepDelay.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_txDsaGainStepDelay(uint8_t val)
{
g_afeSysParams.txDsaGainStepDelay = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: defaultRxDsa.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_defaultRxDsa(uint8_t chNo, uint8_t val)
{
if (!(chNo < 4))
        return AFE_RET_FAIL;

    g_afeSysParams.defaultRxDsa[chNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: defaultTxAnaDigDsa.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_defaultTxAnaDigDsa(uint8_t chNo, uint16_t val)
{
if (!(chNo < 4))
        return AFE_RET_FAIL;

    g_afeSysParams.defaultTxAnaDigDsa[chNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: defaultFbDsa.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_defaultFbDsa(uint8_t fbChNo, uint8_t val)
{
if (!(fbChNo < 2))
        return AFE_RET_FAIL;

    g_afeSysParams.defaultFbDsa[fbChNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: fbDsaPerTxEn.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_fbDsaPerTxEn(uint8_t val)
{
g_afeSysParams.fbDsaPerTxEn = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: fbDsaPerTx.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_fbDsaPerTx(uint8_t txChNo, uint8_t val)
{
if (!(txChNo < 4))
        return AFE_RET_FAIL;

    g_afeSysParams.fbDsaPerTx[txChNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: intPinsParams.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_intPinsParams(uint8_t pinNo, uint32_t val)
{
if (!(pinNo < 6))
        return AFE_RET_FAIL;

    g_afeSysParams.intPinsParams[pinNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: enableRxCalibTddMode.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_enableRxCalibTddMode(uint8_t val)
{
g_afeSysParams.enableRxCalibTddMode = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: enableTxCalibTddMode.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_enableTxCalibTddMode(uint8_t val)
{
g_afeSysParams.enableTxCalibTddMode = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: fbNcoSelPerTx.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_fbNcoSelPerTx(uint8_t chNo, uint8_t val)
{
if (!(chNo < 5))
        return AFE_RET_FAIL;

    g_afeSysParams.fbNcoSelPerTx[chNo] = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: dacJesdAlarmToPapMuxMode.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_dacJesdAlarmToPapMuxMode(uint8_t val)
{
g_afeSysParams.dacJesdAlarmToPapMuxMode = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: doSteadyStateTriggerSeparately.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_doSteadyStateTriggerSeparately(uint8_t val)
{
g_afeSysParams.doSteadyStateTriggerSeparately = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: fbToJesdEnable.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_fbToJesdEnable(uint8_t val)
{
g_afeSysParams.fbToJesdEnable = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: rxGainSwapEn.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_rxGainSwapEn(uint8_t val)
{
g_afeSysParams.rxGainSwapEn = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: txGainSwapEn.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_txGainSwapEn(uint8_t val)
{
g_afeSysParams.txGainSwapEn = val;
    return AFE_RET_OK;
}

/*
 * Set AFE system parameter: reserved.
 * Ported from the TI CAPI setter with the same parameter field,
 * index validation, and assignment behavior.
 */
int afe_set_reserved(uint8_t numNo, uint8_t val)
{
if (!(numNo < 32))
        return AFE_RET_FAIL;

    g_afeSysParams.reserved[numNo] = val;
    return AFE_RET_OK;
}

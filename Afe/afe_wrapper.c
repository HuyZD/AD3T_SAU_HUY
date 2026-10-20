
/*
* TEXAS INSTRUMENTS TEXT FILE LICENSE

* Copyright (c) 2022 - 2025 Texas Instruments Incorporated
*
* All rights reserved not granted herein.
* Limited License.
*
* Texas Instruments Incorporated grants a world-wide, royalty-free,
* non-exclusive license under copyrights and patents it now or hereafter
* owns or controls to make, have made, use, import, offer to sell and sell ("Utilize")
* this software subject to the terms herein.  With respect to the foregoing patent
* license, such license is granted  solely to the extent that any such patent is necessary
* to Utilize the software alone.  The patent license shall not apply to any combinations which
* include this software, other than combinations with devices manufactured by or for TI ("TI Devices").
* No hardware patent is licensed hereunder.
*
* Redistributions must preserve existing copyright notices and reproduce this license (including the
* above copyright notice and the disclaimer and (if applicable) source code license limitations below)
* in the documentation and/or other materials provided with the distribution
*
* Redistribution and use in binary form, without modification, are permitted provided that the following
* conditions are met:
*
*	* No reverse engineering, decompilation, or disassembly of this software is permitted with respect to any
*     software provided in binary form.
*	* any redistribution and use are licensed by TI for use only with TI Devices.
*	* Nothing shall obligate TI to provide you with source code for the software licensed and provided to you in object code.
*
* If software source code is provided to you, modification and redistribution of the source code are permitted
* provided that the following conditions are met:
*
*   * any redistribution and use of the source code, including any resulting derivative works, are licensed by
*     TI for use only with TI Devices.
*   * any redistribution and use of any object code compiled from the source code and any resulting derivative
*     works, are licensed by TI for use only with TI Devices.
*
* Neither the name of Texas Instruments Incorporated nor the names of its suppliers may be used to endorse or
* promote products derived from this software without specific prior written permission.
*
* DISCLAIMER.
*
* THIS SOFTWARE IS PROVIDED BY TI AND TI'S LICENSORS "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING,
* BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
* IN NO EVENT SHALL TI AND TI'S LICENSORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
* CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA,
* OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
* OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
* POSSIBILITY OF SUCH DAMAGE.
*/

#include <stdint.h>
#include <string.h>
#include "afe.h"
#include "afe_wrapper.h"
#include "afe_setters.h"



int wrap_set_chipId(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint32_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint32_t));
    errorStatus = afe_set_chipId(val);

    return errorStatus;
}

int wrap_set_chipVersion(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_chipVersion(val);

    return errorStatus;
}

int wrap_set_fwPatchSize(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint16_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = afe_set_fwPatchSize(val);

    return errorStatus;
}

int wrap_set_spiInUseForPllAccess(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_spiInUseForPllAccess(val);

    return errorStatus;
}

int wrap_set_X(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint32_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint32_t));
    errorStatus = afe_set_X(val);

    return errorStatus;
}

int wrap_set_spiMode(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_spiMode(val);

    return errorStatus;
}

int wrap_set_rxEnable(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint16_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = afe_set_rxEnable(val);

    return errorStatus;
}

int wrap_set_fbEnable(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint16_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = afe_set_fbEnable(val);

    return errorStatus;
}

int wrap_set_txEnable(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint16_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = afe_set_txEnable(val);

    return errorStatus;
}

int wrap_set_FRef(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint32_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint32_t));
    errorStatus = afe_set_FRef(val);

    return errorStatus;
}

int wrap_set_Fs(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint32_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint32_t));
    errorStatus = afe_set_Fs(val);

    return errorStatus;
}

int wrap_set_pllMuxModes(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_pllMuxModes(val);

    return errorStatus;
}

int wrap_set_pllLo(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t pllNo = 0;
    uint64_t val = 0;

    memcpy(&pllNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint64_t));
    errorStatus = afe_set_pllLo(pllNo, val);

    return errorStatus;
}

int wrap_set_usePllExternalLoClock(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t externalLoNo = 0;
    uint8_t val = 0;

    memcpy(&externalLoNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_usePllExternalLoClock(externalLoNo, val);

    return errorStatus;
}

int wrap_set_halfRateModeRx(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t topNo = 0;
    uint8_t val = 0;

    memcpy(&topNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_halfRateModeRx(topNo, val);

    return errorStatus;
}

int wrap_set_halfRateModeFb(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t topNo = 0;
    uint8_t val = 0;

    memcpy(&topNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_halfRateModeFb(topNo, val);

    return errorStatus;
}

int wrap_set_halfRateModeTx(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t topNo = 0;
    uint8_t val = 0;

    memcpy(&topNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_halfRateModeTx(topNo, val);

    return errorStatus;
}

int wrap_set_mode2t2r(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_mode2t2r(val);

    return errorStatus;
}

int wrap_set_RRFMode(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t topNo = 0;
    uint8_t val = 0;

    memcpy(&topNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_RRFMode(topNo, val);

    return errorStatus;
}

int wrap_set_useSpiSysref(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_useSpiSysref(val);

    return errorStatus;
}

int wrap_set_continuousSysref(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_continuousSysref(val);

    return errorStatus;
}

int wrap_set_jesdLoopbackEn(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_jesdLoopbackEn(val);

    return errorStatus;
}

int wrap_set_rxToTxPostDigLoopbackEn(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_rxToTxPostDigLoopbackEn(val);

    return errorStatus;
}

int wrap_set_rxToTxPostDigLoopbackMux(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_rxToTxPostDigLoopbackMux(val);

    return errorStatus;
}

int wrap_set_jesdLvdsSync(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t lvdsSyncNo = 0;
    uint8_t val = 0;

    memcpy(&lvdsSyncNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_jesdLvdsSync(lvdsSyncNo, val);

    return errorStatus;
}

int wrap_set_syncLoopBack(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_syncLoopBack(val);

    return errorStatus;
}

int wrap_set_executeLinkUpSequenceSeparately(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_executeLinkUpSequenceSeparately(val);

    return errorStatus;
}

int wrap_set_serdesFirmware(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_serdesFirmware(val);

    return errorStatus;
}

int wrap_set_doSerdesAdaptationSeparately(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_doSerdesAdaptationSeparately(val);

    return errorStatus;
}

int wrap_set_serdesTxLanePolarity(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t serdesLaneNo = 0;
    uint8_t val = 0;

    memcpy(&serdesLaneNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_serdesTxLanePolarity(serdesLaneNo, val);

    return errorStatus;
}

int wrap_set_serdesAcCoupling(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_serdesAcCoupling(val);

    return errorStatus;
}

int wrap_set_serdesTxPreCursor(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t serdesLaneNo = 0;
    uint8_t val = 0;

    memcpy(&serdesLaneNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_serdesTxPreCursor(serdesLaneNo, val);

    return errorStatus;
}

int wrap_set_serdesTxPostCursor(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t serdesLaneNo = 0;
    uint8_t val = 0;

    memcpy(&serdesLaneNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_serdesTxPostCursor(serdesLaneNo, val);

    return errorStatus;
}

int wrap_set_serdesTxMainCursor(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t serdesLaneNo = 0;
    uint8_t val = 0;

    memcpy(&serdesLaneNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_serdesTxMainCursor(serdesLaneNo, val);

    return errorStatus;
}

int wrap_set_serdesRxLanePolarity(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t serdesLaneNo = 0;
    uint8_t val = 0;

    memcpy(&serdesLaneNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_serdesRxLanePolarity(serdesLaneNo, val);

    return errorStatus;
}

int wrap_set_serdesManualCTLEEn(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_serdesManualCTLEEn(val);

    return errorStatus;
}

int wrap_set_serdesManualCTLE(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t serdesLaneNo = 0;
    uint8_t val = 0;

    memcpy(&serdesLaneNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_serdesManualCTLE(serdesLaneNo, val);

    return errorStatus;
}

int wrap_set_jesdTxSystemMode(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_jesdTxSystemMode(val);

    return errorStatus;
}

int wrap_set_jesdTxProtocol(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_jesdTxProtocol(val);

    return errorStatus;
}

int wrap_set_LMFSHdRx_L(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t mapperNo = 0;
    uint8_t val = 0;

    memcpy(&mapperNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_LMFSHdRx_L(mapperNo, val);

    return errorStatus;
}

int wrap_set_LMFSHdRx_M(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t mapperNo = 0;
    uint8_t val = 0;

    memcpy(&mapperNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_LMFSHdRx_M(mapperNo, val);

    return errorStatus;
}

int wrap_set_LMFSHdRx_F(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t mapperNo = 0;
    uint8_t val = 0;

    memcpy(&mapperNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_LMFSHdRx_F(mapperNo, val);

    return errorStatus;
}

int wrap_set_LMFSHdRx_S(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t mapperNo = 0;
    uint8_t val = 0;

    memcpy(&mapperNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_LMFSHdRx_S(mapperNo, val);

    return errorStatus;
}

int wrap_set_LMFSHdRx_Hd(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t mapperNo = 0;
    uint8_t val = 0;

    memcpy(&mapperNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_LMFSHdRx_Hd(mapperNo, val);

    return errorStatus;
}

int wrap_set_LMFSHdRx_Misc(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t mapperNo = 0;
    uint8_t val = 0;

    memcpy(&mapperNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_LMFSHdRx_Misc(mapperNo, val);

    return errorStatus;
}

int wrap_set_LMFSHdFb_L(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t mapperNo = 0;
    uint8_t val = 0;

    memcpy(&mapperNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_LMFSHdFb_L(mapperNo, val);

    return errorStatus;
}

int wrap_set_LMFSHdFb_M(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t mapperNo = 0;
    uint8_t val = 0;

    memcpy(&mapperNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_LMFSHdFb_M(mapperNo, val);

    return errorStatus;
}

int wrap_set_LMFSHdFb_F(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t mapperNo = 0;
    uint8_t val = 0;

    memcpy(&mapperNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_LMFSHdFb_F(mapperNo, val);

    return errorStatus;
}

int wrap_set_LMFSHdFb_S(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t mapperNo = 0;
    uint8_t val = 0;

    memcpy(&mapperNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_LMFSHdFb_S(mapperNo, val);

    return errorStatus;
}

int wrap_set_LMFSHdFb_Hd(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t mapperNo = 0;
    uint8_t val = 0;

    memcpy(&mapperNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_LMFSHdFb_Hd(mapperNo, val);

    return errorStatus;
}

int wrap_set_LMFSHdFb_Misc(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t mapperNo = 0;
    uint8_t val = 0;

    memcpy(&mapperNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_LMFSHdFb_Misc(mapperNo, val);

    return errorStatus;
}

int wrap_set_jesdTxLaneMux(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t jesdLaneNo = 0;
    uint8_t val = 0;

    memcpy(&jesdLaneNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_jesdTxLaneMux(jesdLaneNo, val);

    return errorStatus;
}

int wrap_set_rxJesdTxScr(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t linkNo = 0;
    uint8_t val = 0;

    memcpy(&linkNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_rxJesdTxScr(linkNo, val);

    return errorStatus;
}

int wrap_set_fbJesdTxScr(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t linkNo = 0;
    uint8_t val = 0;

    memcpy(&linkNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_fbJesdTxScr(linkNo, val);

    return errorStatus;
}

int wrap_set_rxJesdTxK(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t linkNo = 0;
    uint8_t val = 0;

    memcpy(&linkNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_rxJesdTxK(linkNo, val);

    return errorStatus;
}

int wrap_set_fbJesdTxK(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t linkNo = 0;
    uint8_t val = 0;

    memcpy(&linkNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_fbJesdTxK(linkNo, val);

    return errorStatus;
}

int wrap_set_rxJesdTxSyncMux(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t linkNo = 0;
    uint8_t val = 0;

    memcpy(&linkNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_rxJesdTxSyncMux(linkNo, val);

    return errorStatus;
}

int wrap_set_fbJesdTxSyncMux(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t linkNo = 0;
    uint8_t val = 0;

    memcpy(&linkNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_fbJesdTxSyncMux(linkNo, val);

    return errorStatus;
}

int wrap_set_setIlaParams(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_setIlaParams(val);

    return errorStatus;
}

int wrap_set_rxJesdTxIlaM(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t linkNo = 0;
    uint8_t val = 0;

    memcpy(&linkNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_rxJesdTxIlaM(linkNo, val);

    return errorStatus;
}

int wrap_set_fbJesdTxIlaM(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t linkNo = 0;
    uint8_t val = 0;

    memcpy(&linkNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_fbJesdTxIlaM(linkNo, val);

    return errorStatus;
}

int wrap_set_rxJesdTxIlaL(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t linkNo = 0;
    uint8_t val = 0;

    memcpy(&linkNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_rxJesdTxIlaL(linkNo, val);

    return errorStatus;
}

int wrap_set_fbJesdTxIlaL(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t linkNo = 0;
    uint8_t val = 0;

    memcpy(&linkNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_fbJesdTxIlaL(linkNo, val);

    return errorStatus;
}

int wrap_set_jesdTxIlaLid(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t jesdLaneNo = 0;
    uint8_t val = 0;

    memcpy(&jesdLaneNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_jesdTxIlaLid(jesdLaneNo, val);

    return errorStatus;
}

int wrap_set_rxJesdTxLmfcCounter(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t linkNo = 0;
    uint16_t val = 0;

    memcpy(&linkNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = afe_set_rxJesdTxLmfcCounter(linkNo, val);

    return errorStatus;
}

int wrap_set_fbJesdTxLmfcCounter(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t linkNo = 0;
    uint16_t val = 0;

    memcpy(&linkNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = afe_set_fbJesdTxLmfcCounter(linkNo, val);

    return errorStatus;
}

int wrap_set_jesdRxInitLmfcCounter(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t linkNo = 0;
    uint16_t val = 0;

    memcpy(&linkNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = afe_set_jesdRxInitLmfcCounter(linkNo, val);

    return errorStatus;
}

int wrap_set_fbDataMux(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t fbChNo = 0;
    uint8_t val = 0;

    memcpy(&fbChNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_fbDataMux(fbChNo, val);

    return errorStatus;
}

int wrap_set_rxDataMux(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t rxChNo = 0;
    uint8_t val = 0;

    memcpy(&rxChNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_rxDataMux(rxChNo, val);

    return errorStatus;
}

int wrap_set_jesdSendZeroesInTddOff(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_jesdSendZeroesInTddOff(val);

    return errorStatus;
}

int wrap_set_jesdRxProtocol(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_jesdRxProtocol(val);

    return errorStatus;
}

int wrap_set_LMFSHdTx_L(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t mapperNo = 0;
    uint8_t val = 0;

    memcpy(&mapperNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_LMFSHdTx_L(mapperNo, val);

    return errorStatus;
}

int wrap_set_LMFSHdTx_M(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t mapperNo = 0;
    uint8_t val = 0;

    memcpy(&mapperNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_LMFSHdTx_M(mapperNo, val);

    return errorStatus;
}

int wrap_set_LMFSHdTx_F(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t mapperNo = 0;
    uint8_t val = 0;

    memcpy(&mapperNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_LMFSHdTx_F(mapperNo, val);

    return errorStatus;
}

int wrap_set_LMFSHdTx_S(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t mapperNo = 0;
    uint8_t val = 0;

    memcpy(&mapperNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_LMFSHdTx_S(mapperNo, val);

    return errorStatus;
}

int wrap_set_LMFSHdTx_Hd(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t mapperNo = 0;
    uint8_t val = 0;

    memcpy(&mapperNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_LMFSHdTx_Hd(mapperNo, val);

    return errorStatus;
}

int wrap_set_LMFSHdTx_Misc(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t mapperNo = 0;
    uint8_t val = 0;

    memcpy(&mapperNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_LMFSHdTx_Misc(mapperNo, val);

    return errorStatus;
}

int wrap_set_jesdRxLaneMux(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t jesdLaneNo = 0;
    uint8_t val = 0;

    memcpy(&jesdLaneNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_jesdRxLaneMux(jesdLaneNo, val);

    return errorStatus;
}

int wrap_set_jesdRxRbd(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t linkNo = 0;
    uint8_t val = 0;

    memcpy(&linkNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_jesdRxRbd(linkNo, val);

    return errorStatus;
}

int wrap_set_jesdRxScr(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t linkNo = 0;
    uint8_t val = 0;

    memcpy(&linkNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_jesdRxScr(linkNo, val);

    return errorStatus;
}

int wrap_set_jesdRxK(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t linkNo = 0;
    uint8_t val = 0;

    memcpy(&linkNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_jesdRxK(linkNo, val);

    return errorStatus;
}

int wrap_set_jesdRxSyncMux(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t linkNo = 0;
    uint8_t val = 0;

    memcpy(&linkNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_jesdRxSyncMux(linkNo, val);

    return errorStatus;
}

int wrap_set_txDataMux(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t txChNo = 0;
    uint8_t val = 0;

    memcpy(&txChNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_txDataMux(txChNo, val);

    return errorStatus;
}

int wrap_set_ddcFactorRx(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t topNo = 0;
    uint32_t val = 0;

    memcpy(&topNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint32_t));
    errorStatus = afe_set_ddcFactorRx(topNo, val);

    return errorStatus;
}

int wrap_set_ddcFactorFb(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chNo = 0;
    uint32_t val = 0;

    memcpy(&chNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint32_t));
    errorStatus = afe_set_ddcFactorFb(chNo, val);

    return errorStatus;
}

int wrap_set_ddcFactorDpdFb(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chNo = 0;
    uint32_t val = 0;

    memcpy(&chNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint32_t));
    errorStatus = afe_set_ddcFactorDpdFb(chNo, val);

    return errorStatus;
}

int wrap_set_fbNco(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chNo = 0;
    uint8_t ncoNo = 0;
    uint32_t val = 0;

    memcpy(&chNo, dimArray, sizeof(uint8_t));
    dimArray += sizeof(uint8_t);

    memcpy(&ncoNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint32_t));
    errorStatus = afe_set_fbNco(chNo, ncoNo, val);

    return errorStatus;
}

int wrap_set_ducFactorTx(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chNo = 0;
    uint32_t val = 0;

    memcpy(&chNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint32_t));
    errorStatus = afe_set_ducFactorTx(chNo, val);

    return errorStatus;
}

int wrap_set_ducFactorDpdTx(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chNo = 0;
    uint32_t val = 0;

    memcpy(&chNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint32_t));
    errorStatus = afe_set_ducFactorDpdTx(chNo, val);

    return errorStatus;
}

int wrap_set_txLowIfModeEn(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_txLowIfModeEn(val);

    return errorStatus;
}

int wrap_set_rxLowIfModeEn(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_rxLowIfModeEn(val);

    return errorStatus;
}

int wrap_set_fbLowIfModeEn(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_fbLowIfModeEn(val);

    return errorStatus;
}

int wrap_set_txLowIfNco(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chNo = 0;
    uint8_t ncoNo = 0;
    uint32_t val = 0;

    memcpy(&chNo, dimArray, sizeof(uint8_t));
    dimArray += sizeof(uint8_t);

    memcpy(&ncoNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint32_t));
    errorStatus = afe_set_txLowIfNco(chNo, ncoNo, val);

    return errorStatus;
}

int wrap_set_rxLowIfNco(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chNo = 0;
    uint8_t ncoNo = 0;
    uint32_t val = 0;

    memcpy(&chNo, dimArray, sizeof(uint8_t));
    dimArray += sizeof(uint8_t);

    memcpy(&ncoNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint32_t));
    errorStatus = afe_set_rxLowIfNco(chNo, ncoNo, val);

    return errorStatus;
}

int wrap_set_fbLowIfNco(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chNo = 0;
    uint8_t ncoNo = 0;
    uint32_t val = 0;

    memcpy(&chNo, dimArray, sizeof(uint8_t));
    dimArray += sizeof(uint8_t);

    memcpy(&ncoNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint32_t));
    errorStatus = afe_set_fbLowIfNco(chNo, ncoNo, val);

    return errorStatus;
}

int wrap_set_setTxLoFbNcoFreqForTxCalib(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_setTxLoFbNcoFreqForTxCalib(val);

    return errorStatus;
}

int wrap_set_txFbMuxConnectionMode(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_txFbMuxConnectionMode(val);

    return errorStatus;
}

int wrap_set_txFbMuxControlMode(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_txFbMuxControlMode(val);

    return errorStatus;
}

int wrap_set_txFbMuxChannelMap(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t pinVal = 0;
    uint8_t val = 0;

    memcpy(&pinVal, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_txFbMuxChannelMap(pinVal, val);

    return errorStatus;
}

int wrap_set_enableRxDsaFactoryCal(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_enableRxDsaFactoryCal(val);

    return errorStatus;
}

int wrap_set_enableTxDsaFactoryCal(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_enableTxDsaFactoryCal(val);

    return errorStatus;
}

int wrap_set_enableTxIqmcLolPowerUpCorr(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_enableTxIqmcLolPowerUpCorr(val);

    return errorStatus;
}

int wrap_set_enableRxIqmcLolPowerUpCorr(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_enableRxIqmcLolPowerUpCorr(val);

    return errorStatus;
}

int wrap_set_txDsaCalibMode(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_txDsaCalibMode(val);

    return errorStatus;
}

int wrap_set_rxDsaCalibMode(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_rxDsaCalibMode(val);

    return errorStatus;
}

int wrap_set_enableTxIqmcLolTrackingCorr(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_enableTxIqmcLolTrackingCorr(val);

    return errorStatus;
}

int wrap_set_enableRxIqmcLolTrackingCorr(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_enableRxIqmcLolTrackingCorr(val);

    return errorStatus;
}

int wrap_set_enableTxIqmcLolHostUpdateMode(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_enableTxIqmcLolHostUpdateMode(val);

    return errorStatus;
}

int wrap_set_txIqmcExternalDelayValue(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t txChNo = 0;
    uint16_t val = 0;

    memcpy(&txChNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = afe_set_txIqmcExternalDelayValue(txChNo, val);

    return errorStatus;
}

int wrap_set_txIqmcFullBandEstimation(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_txIqmcFullBandEstimation(val);

    return errorStatus;
}

int wrap_set_enableTxSigGen(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_enableTxSigGen(val);

    return errorStatus;
}

int wrap_set_enableReliabilityDetector(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_enableReliabilityDetector(val);

    return errorStatus;
}

int wrap_set_txDsaUpdateMode(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_txDsaUpdateMode(val);

    return errorStatus;
}

int wrap_set_txDsaGainStepDelay(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_txDsaGainStepDelay(val);

    return errorStatus;
}

int wrap_set_defaultRxDsa(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chNo = 0;
    uint8_t val = 0;

    memcpy(&chNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_defaultRxDsa(chNo, val);

    return errorStatus;
}

int wrap_set_defaultTxAnaDigDsa(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chNo = 0;
    uint16_t val = 0;

    memcpy(&chNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint16_t));
    errorStatus = afe_set_defaultTxAnaDigDsa(chNo, val);

    return errorStatus;
}

int wrap_set_defaultFbDsa(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t fbChNo = 0;
    uint8_t val = 0;

    memcpy(&fbChNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_defaultFbDsa(fbChNo, val);

    return errorStatus;
}

int wrap_set_fbDsaPerTxEn(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_fbDsaPerTxEn(val);

    return errorStatus;
}

int wrap_set_fbDsaPerTx(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t txChNo = 0;
    uint8_t val = 0;

    memcpy(&txChNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_fbDsaPerTx(txChNo, val);

    return errorStatus;
}

int wrap_set_intPinsParams(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t pinNo = 0;
    uint32_t val = 0;

    memcpy(&pinNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint32_t));
    errorStatus = afe_set_intPinsParams(pinNo, val);

    return errorStatus;
}

int wrap_set_enableRxCalibTddMode(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_enableRxCalibTddMode(val);

    return errorStatus;
}

int wrap_set_enableTxCalibTddMode(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_enableTxCalibTddMode(val);

    return errorStatus;
}

int wrap_set_fbNcoSelPerTx(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t chNo = 0;
    uint8_t val = 0;

    memcpy(&chNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_fbNcoSelPerTx(chNo, val);

    return errorStatus;
}

int wrap_set_dacJesdAlarmToPapMuxMode(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_dacJesdAlarmToPapMuxMode(val);

    return errorStatus;
}

int wrap_set_doSteadyStateTriggerSeparately(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_doSteadyStateTriggerSeparately(val);

    return errorStatus;
}

int wrap_set_fbToJesdEnable(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_fbToJesdEnable(val);

    return errorStatus;
}

int wrap_set_rxGainSwapEn(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_rxGainSwapEn(val);

    return errorStatus;
}

int wrap_set_txGainSwapEn(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t val = 0;

    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_txGainSwapEn(val);

    return errorStatus;
}

int wrap_set_reserved(uint8_t *dimArray, uint8_t *valByteArray)
{
    /* Convert the raw parameter bytes and call the corresponding TI set_* function. */
    int errorStatus = AFE_RET_OK;

    if (dimArray == NULL) return AFE_RET_FAIL;
    if (valByteArray == NULL) return AFE_RET_FAIL;

    uint8_t numNo = 0;
    uint8_t val = 0;

    memcpy(&numNo, dimArray, sizeof(uint8_t));
    memcpy(&val, valByteArray, sizeof(uint8_t));
    errorStatus = afe_set_reserved(numNo, val);

    return errorStatus;
}


/* =========================================================
 * AFE System Parameter Wrapper Function Table
 *
 * The index of each entry MUST match the TI AFE77D
 * wrapperFunctionTable exactly.
 *
 * Total parameters: 129
 * Index range: 0 ... 128
 * ========================================================= */

afeSysParamWrapFunction wrapperFunctionTable[AFE_NUM_PARAMS] =
{
    /*   0 */ wrap_set_chipId,
    /*   1 */ wrap_set_chipVersion,
    /*   2 */ wrap_set_fwPatchSize,
    /*   3 */ wrap_set_spiInUseForPllAccess,
    /*   4 */ wrap_set_X,
    /*   5 */ wrap_set_spiMode,
    /*   6 */ wrap_set_rxEnable,
    /*   7 */ wrap_set_fbEnable,
    /*   8 */ wrap_set_txEnable,
    /*   9 */ wrap_set_FRef,
    /*  10 */ wrap_set_Fs,
    /*  11 */ wrap_set_pllMuxModes,
    /*  12 */ wrap_set_pllLo,
    /*  13 */ wrap_set_usePllExternalLoClock,
    /*  14 */ wrap_set_halfRateModeRx,
    /*  15 */ wrap_set_halfRateModeFb,
    /*  16 */ wrap_set_halfRateModeTx,
    /*  17 */ wrap_set_mode2t2r,
    /*  18 */ wrap_set_RRFMode,
    /*  19 */ wrap_set_useSpiSysref,
    /*  20 */ wrap_set_continuousSysref,
    /*  21 */ wrap_set_jesdLoopbackEn,
    /*  22 */ wrap_set_rxToTxPostDigLoopbackEn,
    /*  23 */ wrap_set_rxToTxPostDigLoopbackMux,
    /*  24 */ wrap_set_jesdLvdsSync,
    /*  25 */ wrap_set_syncLoopBack,
    /*  26 */ wrap_set_executeLinkUpSequenceSeparately,
    /*  27 */ wrap_set_serdesFirmware,
    /*  28 */ wrap_set_doSerdesAdaptationSeparately,
    /*  29 */ wrap_set_serdesTxLanePolarity,
    /*  30 */ wrap_set_serdesAcCoupling,
    /*  31 */ wrap_set_serdesTxPreCursor,
    /*  32 */ wrap_set_serdesTxPostCursor,
    /*  33 */ wrap_set_serdesTxMainCursor,
    /*  34 */ wrap_set_serdesRxLanePolarity,
    /*  35 */ wrap_set_serdesManualCTLEEn,
    /*  36 */ wrap_set_serdesManualCTLE,
    /*  37 */ wrap_set_jesdTxSystemMode,
    /*  38 */ wrap_set_jesdTxProtocol,
    /*  39 */ wrap_set_LMFSHdRx_L,
    /*  40 */ wrap_set_LMFSHdRx_M,
    /*  41 */ wrap_set_LMFSHdRx_F,
    /*  42 */ wrap_set_LMFSHdRx_S,
    /*  43 */ wrap_set_LMFSHdRx_Hd,
    /*  44 */ wrap_set_LMFSHdRx_Misc,
    /*  45 */ wrap_set_LMFSHdFb_L,
    /*  46 */ wrap_set_LMFSHdFb_M,
    /*  47 */ wrap_set_LMFSHdFb_F,
    /*  48 */ wrap_set_LMFSHdFb_S,
    /*  49 */ wrap_set_LMFSHdFb_Hd,
    /*  50 */ wrap_set_LMFSHdFb_Misc,
    /*  51 */ wrap_set_jesdTxLaneMux,
    /*  52 */ wrap_set_rxJesdTxScr,
    /*  53 */ wrap_set_fbJesdTxScr,
    /*  54 */ wrap_set_rxJesdTxK,
    /*  55 */ wrap_set_fbJesdTxK,
    /*  56 */ wrap_set_rxJesdTxSyncMux,
    /*  57 */ wrap_set_fbJesdTxSyncMux,
    /*  58 */ wrap_set_setIlaParams,
    /*  59 */ wrap_set_rxJesdTxIlaM,
    /*  60 */ wrap_set_fbJesdTxIlaM,
    /*  61 */ wrap_set_rxJesdTxIlaL,
    /*  62 */ wrap_set_fbJesdTxIlaL,
    /*  63 */ wrap_set_jesdTxIlaLid,
    /*  64 */ wrap_set_rxJesdTxLmfcCounter,
    /*  65 */ wrap_set_fbJesdTxLmfcCounter,
    /*  66 */ wrap_set_jesdRxInitLmfcCounter,
    /*  67 */ wrap_set_fbDataMux,
    /*  68 */ wrap_set_rxDataMux,
    /*  69 */ wrap_set_jesdSendZeroesInTddOff,
    /*  70 */ wrap_set_jesdRxProtocol,
    /*  71 */ wrap_set_LMFSHdTx_L,
    /*  72 */ wrap_set_LMFSHdTx_M,
    /*  73 */ wrap_set_LMFSHdTx_F,
    /*  74 */ wrap_set_LMFSHdTx_S,
    /*  75 */ wrap_set_LMFSHdTx_Hd,
    /*  76 */ wrap_set_LMFSHdTx_Misc,
    /*  77 */ wrap_set_jesdRxLaneMux,
    /*  78 */ wrap_set_jesdRxRbd,
    /*  79 */ wrap_set_jesdRxScr,
    /*  80 */ wrap_set_jesdRxK,
    /*  81 */ wrap_set_jesdRxSyncMux,
    /*  82 */ wrap_set_txDataMux,
    /*  83 */ wrap_set_ddcFactorRx,
    /*  84 */ wrap_set_ddcFactorFb,
    /*  85 */ wrap_set_ddcFactorDpdFb,
    /*  86 */ wrap_set_fbNco,
    /*  87 */ wrap_set_ducFactorTx,
    /*  88 */ wrap_set_ducFactorDpdTx,
    /*  89 */ wrap_set_txLowIfModeEn,
    /*  90 */ wrap_set_rxLowIfModeEn,
    /*  91 */ wrap_set_fbLowIfModeEn,
    /*  92 */ wrap_set_txLowIfNco,
    /*  93 */ wrap_set_rxLowIfNco,
    /*  94 */ wrap_set_fbLowIfNco,
    /*  95 */ wrap_set_setTxLoFbNcoFreqForTxCalib,
    /*  96 */ wrap_set_txFbMuxConnectionMode,
    /*  97 */ wrap_set_txFbMuxControlMode,
    /*  98 */ wrap_set_txFbMuxChannelMap,
    /*  99 */ wrap_set_enableRxDsaFactoryCal,
    /* 100 */ wrap_set_enableTxDsaFactoryCal,
    /* 101 */ wrap_set_enableTxIqmcLolPowerUpCorr,
    /* 102 */ wrap_set_enableRxIqmcLolPowerUpCorr,
    /* 103 */ wrap_set_txDsaCalibMode,
    /* 104 */ wrap_set_rxDsaCalibMode,
    /* 105 */ wrap_set_enableTxIqmcLolTrackingCorr,
    /* 106 */ wrap_set_enableRxIqmcLolTrackingCorr,
    /* 107 */ wrap_set_enableTxIqmcLolHostUpdateMode,
    /* 108 */ wrap_set_txIqmcExternalDelayValue,
    /* 109 */ wrap_set_txIqmcFullBandEstimation,
    /* 110 */ wrap_set_enableTxSigGen,
    /* 111 */ wrap_set_enableReliabilityDetector,
    /* 112 */ wrap_set_txDsaUpdateMode,
    /* 113 */ wrap_set_txDsaGainStepDelay,
    /* 114 */ wrap_set_defaultRxDsa,
    /* 115 */ wrap_set_defaultTxAnaDigDsa,
    /* 116 */ wrap_set_defaultFbDsa,
    /* 117 */ wrap_set_fbDsaPerTxEn,
    /* 118 */ wrap_set_fbDsaPerTx,
    /* 119 */ wrap_set_intPinsParams,
    /* 120 */ wrap_set_enableRxCalibTddMode,
    /* 121 */ wrap_set_enableTxCalibTddMode,
    /* 122 */ wrap_set_fbNcoSelPerTx,
    /* 123 */ wrap_set_dacJesdAlarmToPapMuxMode,
    /* 124 */ wrap_set_doSteadyStateTriggerSeparately,
    /* 125 */ wrap_set_fbToJesdEnable,
    /* 126 */ wrap_set_rxGainSwapEn,
    /* 127 */ wrap_set_txGainSwapEn,
    /* 128 */ wrap_set_reserved
};
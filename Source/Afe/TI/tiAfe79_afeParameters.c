/*
* TEXAS INSTRUMENTS TEXT FILE LICENSE

* Copyright (c) 2022 - 2023 Texas Instruments Incorporated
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

/** @file tiAfe79_afeParameters.c
 * 	@brief	This file contains System Parameters used in AFE initialization.
 */

#include <stdint.h>
#include <string.h>

#include "tiAfe79_afeGlobalConstants.h"
#include "tiAfe79_afeLibGlobals.h"

#include "tiAfe79_afeCommonMacros.h"

#include "tiAfe79_baseFunc.h"
#include "tiAfe79_afeParameters.h"

/** systemParams is the Array of structures contains the System Parameters used in the intialization script for each AFE.<br>
 * 		Some of the system parameters, which are static for a use case, like sampling and interface rates, are captured in this structure, systemParams. This is to prevent passing these redundantly for related functions. For some variables this may act as a state variable to capture current state.<br>
 * 		This can be generated for each AFE configuration by running AFE.saveCAfeParamsFile() in Latte after generating the initial configuration.<br>
 */

afe79InstDeviceInfo tiAfe79DeviceInfo_t[2];

void init_tiAfe79DeviceInfo_t()
{
    extern afe79InstDeviceInfo tiAfe79DeviceInfo_t[2];
    uint8_t i, j;
    for (i = 0; i < 2; i++)
    {
        tiAfe79DeviceInfo_t[i].afeId = i;
        for (j = 0; j < 4; j++)
        {
            tiAfe79DeviceInfo_t[i].rxChannelRemap[j] = j;
            tiAfe79DeviceInfo_t[i].txChannelRemap[j] = j;
        }
        tiAfe79DeviceInfo_t[i].fbChannelRemap[0] = 0;
        tiAfe79DeviceInfo_t[i].fbChannelRemap[1] = 1;
        tiAfe79DeviceInfo_t[i].logLevel = AFE_LOG_LEVEL_SPILOG;
        tiAfe79DeviceInfo_t[i].halConfig = NULL;
    }
}
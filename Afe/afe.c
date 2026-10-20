#include "afe.h"
#include "afe_serDes.h"
#include "afe_wrapper.h"
#include "afe_agc.h"
#include "afe_pap.h"
#include "afe_dpd.h"

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>

#include <linux/spi/spidev.h>

/* =========================================================
 * AFE register tracking for "afe dump"
 *
 * Record register addresses written during afeDeviceBringup().
 * ========================================================= */
#define AFE_REG_MAP_SIZE    0x10000U

static uint8_t afe_config_reg_map[AFE_REG_MAP_SIZE];
static int afe_config_capture_enabled = 0;

#define AFE_POLL_INTERVAL_MS   1
#define AFE_POLL_TIMEOUT_MS    1000

/* =========================================================
 * TI AFE Device Constants
 *
 * Values below are copied from the TI AFE77D device-constants
 * header. Keep them aligned with the TI source when porting
 * additional functions.
 * ========================================================= */

#define AFE77D_NUM_TX_CHANNELS                         4
#define AFE77D_NUM_TX_CHANNELS_BITWISE                 0x0F

#define AFE77D_PAGE_ADDR_TX_TOP_DIG                    0x10
#define AFE77D_PAGE_SELMASK_TX_TOP_DIG(pageSel)        ((pageSel) & 0x03)

#define AFE77D_PAGE_ADDR_PLL                           0x14
#define AFE77D_PAGE_SELMASK_PLL(pageSel)               (((pageSel) & 0x1F) << 3)

#define AFE77D_REG_ADDR_TOP_REQ_PLL_SPI_ACCESS_SPIA          0x1D4
#define AFE77D_REG_ADDR_TOP_REQ_PLL_SPI_ACCESS_SPIA_STATUS  0x1D5
#define AFE77D_REG_ADDR_TOP_REQ_PLL_SPI_ACCESS_SPIB          0x374
#define AFE77D_REG_ADDR_TOP_REQ_PLL_SPI_ACCESS_SPIB_STATUS  0x375

#define AFE77D_MACRO_OPCODE_DPD_PROC_DEBUG                  0xA7
#define AFE77D_MACRO_SUBOPCODE_CLEAR_PER_TX_DPD_EST_STATUS_INFO 0x0E
#define AFE77D_MACRO_OPCODE_DPD_MONITORING                  0xAA
#define AFE77D_MACRO_SUBOPCODE_DPD_CLEAR_PIN_VAL            0x0A

#define AFE77D_PAGE_ADDR_MACRO              0x13
#define AFE77D_PAGE_SELMASK_MACRO           0x10

#define AFE77D_REG_ADDR_MACRO_STATUS        0xf0
#define AFE77D_REG_ADDR_MACRO_OPCODE        0x193
#define AFE77D_REG_ADDR_MACRO_EXTENDED_ERROR_CODE 0xf2
#define AFE77D_REG_ADDR_MACRO_RESULT_START  0x104
#define AFE77D_REG_ADDR_MACRO_OPERAND_START 0xa0

#define AFE77D_PAGE_ADDR_DIGTOP 0x15
#define AFE77D_PAGE_SELMASK_DIGTOP 0x80

#define AFE77D_MACRO_NO_ERROR              0
#define AFE77D_MACRO_ERROR_IN_OPCODE       1
#define AFE77D_MACRO_ERROR_OPCODE_NOT_ALLOWED 2
#define AFE77D_MACRO_ERROR_IN_OPERAND      4
#define AFE77D_MACRO_ERROR_IN_EXECUTION    8

/* TI macro opcode used by downloadAndApplyTopPatch(). */
#define AFE77D_MACRO_OPCODE_PATCH           0x81

/* Linux port: patch file used by opcode 10. */
#define AFE_FW_PATCH_PATH                   "./afe_patch.txt"

/* TI downloadAndApplyTopPatch() transfers 0x800 bytes per chunk. */
#define AFE_PATCH_CHUNK_SIZE                0x800U

#define AFE77D_PAGE_ADDR_MACRO_MEMORY          0x12
#define AFE77D_PAGE_SELMASK_MACRO_MEMORY       0x10

#define AFE77D_MACRO_OPCODE_GLOBAL_VAR_UPDATE_DPD  0xA8

/* =========================================================
 * TI AFE77D DPD Generic Parameter Table
 * Ported from TI source without changing parameter values.
 * ========================================================= */

#define AFE77D_NUM_PARAM_GRPS_GLB_WRITE 11

#define AFE77D_GLB_WRITE_PARAMS_SIZE_GRP0   9
#define AFE77D_GLB_WRITE_PARAMS_SIZE_GRP1   10
#define AFE77D_GLB_WRITE_PARAMS_SIZE_GRP2   19
#define AFE77D_GLB_WRITE_PARAMS_SIZE_GRP3   7
#define AFE77D_GLB_WRITE_PARAMS_SIZE_GRP4   3
#define AFE77D_GLB_WRITE_PARAMS_SIZE_GRP5   5
#define AFE77D_GLB_WRITE_PARAMS_SIZE_GRP6   7
#define AFE77D_GLB_WRITE_PARAMS_SIZE_GRP7   4
#define AFE77D_GLB_WRITE_PARAMS_SIZE_GRP8   4
#define AFE77D_GLB_WRITE_PARAMS_SIZE_GRP9   1
#define AFE77D_GLB_WRITE_PARAMS_SIZE_GRP10  4

#define AFE77D_PAGE_ADDR_MACRO              0x13
#define AFE77D_PAGE_SELMASK_MACRO           0x10

// #define AFE77D_PAGE_ADDR_MACRO_MEMORY       0x13
// #define AFE77D_PAGE_SELMASK_MACRO_MEMORY    0x20

#define AFE77D_NUM_PARAM_GRPS_MACRO_CALL      5

#define AFE77D_MACRO_CALL_PARAMS_SIZE_GRP0    2
#define AFE77D_MACRO_CALL_PARAMS_SIZE_GRP1    2
#define AFE77D_MACRO_CALL_PARAMS_SIZE_GRP2    2
#define AFE77D_MACRO_CALL_PARAMS_SIZE_GRP3    2
#define AFE77D_MACRO_CALL_PARAMS_SIZE_GRP4    2

#define AFE77D_PAGE_ADDR_MACRO_INT 0x13
#define AFE77D_PAGE_SELMASK_MACRO_INT 0x20

#define AFE77D_PAGE_ADDR_ADC_JESD_TX 0x15
#define AFE77D_PAGE_SELMASK_ADC_JESD_TX(pageSel) (((pageSel) & 1) | (((pageSel) & 2) << 3))

#define AFE77D_PAGE_ADDR_DAC_JESD_RX 0x15
#define AFE77D_PAGE_SELMASK_DAC_JESD_RX 0x2

typedef struct
{
    uint16_t pageAddr;
    uint8_t pageSel;
    uint16_t addr;
    uint8_t lsb;
    uint8_t msb;
} afeRegPageBitsInfoMap;

static const afeRegPageBitsInfoMap AFE77D_REG_PAGE_BITS_INFO_DAC_JESD_CLEAR_ALL_ALARMS = {AFE77D_PAGE_ADDR_DAC_JESD_RX, AFE77D_PAGE_SELMASK_DAC_JESD_RX, 0x228, 0, 0};

static const afeRegPageBitsInfoMap AFE77D_REG_PAGE_BITS_INFO_DAC_JESD_CLEAR_ALL_ALARMS_TO_PAP = {AFE77D_PAGE_ADDR_DAC_JESD_RX, AFE77D_PAGE_SELMASK_DAC_JESD_RX, 0x228, 2, 2};


typedef struct
{
    uint8_t  mainOpcode;
    uint8_t  subOpcode;
    uint8_t  numReadWriteReg;
    uint16_t numReadWriteMem;
} afe77D_MacroCallInfo_t;

typedef struct
{
    afe77D_MacroCallInfo_t
        macroCallInfo_grp0[AFE77D_MACRO_CALL_PARAMS_SIZE_GRP0];

    afe77D_MacroCallInfo_t
        macroCallInfo_grp1[AFE77D_MACRO_CALL_PARAMS_SIZE_GRP1];

    afe77D_MacroCallInfo_t
        macroCallInfo_grp2[AFE77D_MACRO_CALL_PARAMS_SIZE_GRP2];

    afe77D_MacroCallInfo_t
        macroCallInfo_grp3[AFE77D_MACRO_CALL_PARAMS_SIZE_GRP3];

    afe77D_MacroCallInfo_t
        macroCallInfo_grp4[AFE77D_MACRO_CALL_PARAMS_SIZE_GRP4];

} afe77D_macroParamsUpdInfo_t;

static const afe77D_macroParamsUpdInfo_t
afe77D_macroParamsUpdInfo =
{
    .macroCallInfo_grp0 =
    {
        {0, 0, 0, 0},
        {0, 0, 0, 0},
    },

    .macroCallInfo_grp1 =
    {
        {0, 0, 0, 0},
        {0, 0, 0, 0},
    },

    .macroCallInfo_grp2 =
    {
        {0, 0, 0, 0},
        {0, 0, 0, 0},
    },

    .macroCallInfo_grp3 =
    {
        {0, 0, 0, 0},
        {0, 0, 0, 0},
    },

    .macroCallInfo_grp4 =
    {
        {0, 0, 0, 0},
        {0, 0, 0, 0},
    }
};
static const afe77D_MacroCallInfo_t *const
afe77D_macroParams_perGrpPtrs[
    AFE77D_NUM_PARAM_GRPS_MACRO_CALL
] =
{
    afe77D_macroParamsUpdInfo.macroCallInfo_grp0,
    afe77D_macroParamsUpdInfo.macroCallInfo_grp1,
    afe77D_macroParamsUpdInfo.macroCallInfo_grp2,
    afe77D_macroParamsUpdInfo.macroCallInfo_grp3,
    afe77D_macroParamsUpdInfo.macroCallInfo_grp4
};

static const uint32_t
afe77D_macroParams_perGrpSizes[
    AFE77D_NUM_PARAM_GRPS_MACRO_CALL
] =
{
    AFE77D_MACRO_CALL_PARAMS_SIZE_GRP0,
    AFE77D_MACRO_CALL_PARAMS_SIZE_GRP1,
    AFE77D_MACRO_CALL_PARAMS_SIZE_GRP2,
    AFE77D_MACRO_CALL_PARAMS_SIZE_GRP3,
    AFE77D_MACRO_CALL_PARAMS_SIZE_GRP4
};

typedef struct
{
    uint16_t Idx;
    uint16_t Offset;
    uint8_t  numbytes;
    uint8_t  numReadWrite;
    uint16_t inc;
} afe77D_GlbVarInfo_t;

typedef struct
{
    afe77D_GlbVarInfo_t
        glbVarInfo_grp0[AFE77D_GLB_WRITE_PARAMS_SIZE_GRP0];

    afe77D_GlbVarInfo_t
        glbVarInfo_grp1[AFE77D_GLB_WRITE_PARAMS_SIZE_GRP1];

    afe77D_GlbVarInfo_t
        glbVarInfo_grp2[AFE77D_GLB_WRITE_PARAMS_SIZE_GRP2];

    afe77D_GlbVarInfo_t
        glbVarInfo_grp3[AFE77D_GLB_WRITE_PARAMS_SIZE_GRP3];

    afe77D_GlbVarInfo_t
        glbVarInfo_grp4[AFE77D_GLB_WRITE_PARAMS_SIZE_GRP4];

    afe77D_GlbVarInfo_t
        glbVarInfo_grp5[AFE77D_GLB_WRITE_PARAMS_SIZE_GRP5];

    afe77D_GlbVarInfo_t
        glbVarInfo_grp6[AFE77D_GLB_WRITE_PARAMS_SIZE_GRP6];

    afe77D_GlbVarInfo_t
        glbVarInfo_grp7[AFE77D_GLB_WRITE_PARAMS_SIZE_GRP7];

    afe77D_GlbVarInfo_t
        glbVarInfo_grp8[AFE77D_GLB_WRITE_PARAMS_SIZE_GRP8];

    afe77D_GlbVarInfo_t
        glbVarInfo_grp9[AFE77D_GLB_WRITE_PARAMS_SIZE_GRP9];

    afe77D_GlbVarInfo_t
        glbVarInfo_grp10[AFE77D_GLB_WRITE_PARAMS_SIZE_GRP10];

} afe77D_glbParamsUpdInfo_t;

static const afe77D_glbParamsUpdInfo_t afe77D_glbParamsUpdInfo =
{
    /* =====================================================
     * GROUP 0
     * ===================================================== */
    .glbVarInfo_grp0 =
    {
        { .Idx = 59,  .Offset = 1,  .numbytes = 1, .numReadWrite = 1,  .inc = 1  },
        { .Idx = 59,  .Offset = 1,  .numbytes = 1, .numReadWrite = 4,  .inc = 4  },
        { .Idx = 243, .Offset = 4,  .numbytes = 1, .numReadWrite = 4,  .inc = 1  },
        { .Idx = 59,  .Offset = 82, .numbytes = 2, .numReadWrite = 4, .inc = 2  },
        { .Idx = 59,  .Offset = 90, .numbytes = 2, .numReadWrite = 4, .inc = 2  },
        { .Idx = 59,  .Offset = 65, .numbytes = 1, .numReadWrite = 16, .inc = 1 },
        { .Idx = 59,  .Offset = 17, .numbytes = 1, .numReadWrite = 16, .inc = 1 },
        { .Idx = 140, .Offset = 0, .numbytes = 0, .numReadWrite = 0, .inc = 0 },
        { .Idx = 140, .Offset = 0, .numbytes = 0, .numReadWrite = 0, .inc = 0 }
    },

    /* =====================================================
     * GROUP 1
     * ===================================================== */
    .glbVarInfo_grp1 =
    {
        { .Idx = 236, .Offset = 0,  .numbytes = 1, .numReadWrite = 4, .inc = 5 },
        { .Idx = 240, .Offset = 0,  .numbytes = 1, .numReadWrite = 1, .inc = 1 },
        { .Idx = 164, .Offset = 0,  .numbytes = 1, .numReadWrite = 4, .inc = 1 },
        { .Idx = 240, .Offset = 93, .numbytes = 1, .numReadWrite = 1, .inc = 1 },
        { .Idx = 236, .Offset = 1,  .numbytes = 1, .numReadWrite = 4, .inc = 5 },
        { .Idx = 236, .Offset = 2,  .numbytes = 1, .numReadWrite = 4, .inc = 5 },
        { .Idx = 236, .Offset = 3,  .numbytes = 1, .numReadWrite = 4, .inc = 5 },
        { .Idx = 236, .Offset = 4,  .numbytes = 1, .numReadWrite = 4, .inc = 5 },
        { .Idx = 240, .Offset = 96, .numbytes = 2, .numReadWrite = 1, .inc = 1 },
        { .Idx = 175, .Offset = 0,  .numbytes = 2, .numReadWrite = 1, .inc = 1 }
    },

    /* =====================================================
     * GROUP 2
     * ===================================================== */
    .glbVarInfo_grp2 =
    {
        { .Idx = 63,  .Offset = 22,  .numbytes = 2, .numReadWrite = 4,  .inc = 2 },
        { .Idx = 63,  .Offset = 30,  .numbytes = 2, .numReadWrite = 4,  .inc = 2 },
        { .Idx = 63,  .Offset = 46,  .numbytes = 1, .numReadWrite = 4,  .inc = 1 },
        { .Idx = 63,  .Offset = 38,  .numbytes = 2, .numReadWrite = 4,  .inc = 2 },
        { .Idx = 63,  .Offset = 60,  .numbytes = 4, .numReadWrite = 1, .inc = 1 },
        { .Idx = 65,  .Offset = 84,  .numbytes = 1, .numReadWrite = 16, .inc = 4 },
        { .Idx = 243, .Offset = 53, .numbytes = 1, .numReadWrite = 16, .inc = 1 },
        { .Idx = 65,  .Offset = 85, .numbytes = 1, .numReadWrite = 16, .inc = 4 },
        { .Idx = 65,  .Offset = 86, .numbytes = 1, .numReadWrite = 16, .inc = 4 },
        { .Idx = 65, .Offset = 87, .numbytes = 1, .numReadWrite = 16, .inc = 4 },
        { .Idx = 63,  .Offset = 1,  .numbytes = 1, .numReadWrite = 16, .inc = 1 },
        { .Idx = 63,  .Offset = 56, .numbytes = 4, .numReadWrite = 1, .inc = 1 },
        { .Idx = 247, .Offset = 108, .numbytes = 1, .numReadWrite = 1, .inc = 1 },
        { .Idx = 104, .Offset = 0,  .numbytes = 1, .numReadWrite = 1, .inc = 1 },
        { .Idx = 199, .Offset = 17, .numbytes = 1, .numReadWrite = 1, .inc = 1 },
        { .Idx = 140, .Offset = 0, .numbytes = 0, .numReadWrite = 0, .inc = 0 },
        { .Idx = 140, .Offset = 0, .numbytes = 0, .numReadWrite = 0, .inc = 0 },
        { .Idx = 140, .Offset = 0, .numbytes = 0, .numReadWrite = 0, .inc = 0 },
        { .Idx = 140, .Offset = 0, .numbytes = 0, .numReadWrite = 0, .inc = 0 }
    },

    /* =====================================================
     * GROUP 3
     * ===================================================== */
    .glbVarInfo_grp3 =
    {
        { .Idx = 218, .Offset = 0,  .numbytes = 4, .numReadWrite = 1, .inc = 1 },
        { .Idx = 218, .Offset = 19, .numbytes = 1, .numReadWrite = 1, .inc = 1 },
        { .Idx = 85,  .Offset = 4,  .numbytes = 4, .numReadWrite = 2, .inc = 4 },
        { .Idx = 89,  .Offset = 4,  .numbytes = 4, .numReadWrite = 2, .inc = 4 },
        { .Idx = 6,   .Offset = 0,  .numbytes = 1, .numReadWrite = 1, .inc = 1 },
        { .Idx = 65,  .Offset = 44, .numbytes = 4, .numReadWrite = 2, .inc = 4 },
        { .Idx = 15,  .Offset = 0,  .numbytes = 4, .numReadWrite = 1, .inc = 4 }
    },

    /* =====================================================
     * GROUP 4
     * ===================================================== */
    .glbVarInfo_grp4 =
    {
        { .Idx = 102, .Offset = 0, .numbytes = 1, .numReadWrite = 1, .inc = 1 },
        { .Idx = 102, .Offset = 4, .numbytes = 4, .numReadWrite = 1, .inc = 4 },
        { .Idx = 66,  .Offset = 3, .numbytes = 1, .numReadWrite = 1, .inc = 1 }
    },

    /* =====================================================
     * GROUP 5
     * ===================================================== */
    .glbVarInfo_grp5 =
    {
        { .Idx = 121, .Offset = 0,  .numbytes = 1, .numReadWrite = 1, .inc = 1 },
        { .Idx = 105, .Offset = 0,  .numbytes = 2, .numReadWrite = 1, .inc = 2 },
        { .Idx = 65,  .Offset = 52, .numbytes = 4, .numReadWrite = 1, .inc = 1 },
        { .Idx = 63,  .Offset = 50, .numbytes = 1, .numReadWrite = 1, .inc = 1 },
        { .Idx = 248, .Offset = 16, .numbytes = 1, .numReadWrite = 4, .inc = 1 }
    },

    /* =====================================================
     * GROUP 6
     * ===================================================== */
    .glbVarInfo_grp6 =
    {
        { .Idx = 61,  .Offset = 32, .numbytes = 4, .numReadWrite = 1, .inc = 1 },
        { .Idx = 247, .Offset = 92, .numbytes = 4, .numReadWrite = 1, .inc = 1 },
        { .Idx = 61,  .Offset = 28, .numbytes = 4, .numReadWrite = 1, .inc = 1 },
        { .Idx = 247, .Offset = 88, .numbytes = 4, .numReadWrite = 1, .inc = 1 },
        { .Idx = 140, .Offset = 0, .numbytes = 0, .numReadWrite = 0, .inc = 0 },
        { .Idx = 140, .Offset = 0, .numbytes = 0, .numReadWrite = 0, .inc = 0 },
        { .Idx = 140, .Offset = 0, .numbytes = 0, .numReadWrite = 0, .inc = 0 }
    },

    /* =====================================================
     * GROUP 7
     * ===================================================== */
    .glbVarInfo_grp7 =
    {
        { .Idx = 9, .Offset = 0, .numbytes = 1, .numReadWrite = 4, .inc = 1 },
        { .Idx = 9, .Offset = 4, .numbytes = 2, .numReadWrite = 1, .inc = 2 },
        { .Idx = 9, .Offset = 6, .numbytes = 2, .numReadWrite = 1, .inc = 2 },
        { .Idx = 9, .Offset = 8, .numbytes = 2, .numReadWrite = 1, .inc = 2 }
    },

    /* =====================================================
     * GROUP 8
     * ===================================================== */
    .glbVarInfo_grp8 =
    {
        { .Idx = 11, .Offset = 6, .numbytes = 2, .numReadWrite = 1, .inc = 2 },
        { .Idx = 11, .Offset = 4, .numbytes = 1, .numReadWrite = 1, .inc = 1 },
        { .Idx = 140, .Offset = 0, .numbytes = 0, .numReadWrite = 0, .inc = 0 },
        { .Idx = 140, .Offset = 0, .numbytes = 0, .numReadWrite = 0, .inc = 0 }
    },

    /* =====================================================
     * GROUP 9
     * ===================================================== */
    .glbVarInfo_grp9 =
    {
        { .Idx = 140, .Offset = 0, .numbytes = 0, .numReadWrite = 0, .inc = 0 }
    },

    /* =====================================================
     * GROUP 10
     * ===================================================== */
    .glbVarInfo_grp10 =
    {
        { .Idx = 140, .Offset = 0, .numbytes = 0, .numReadWrite = 0, .inc = 0 },
        { .Idx = 140, .Offset = 0, .numbytes = 0, .numReadWrite = 0, .inc = 0 },
        { .Idx = 140, .Offset = 0, .numbytes = 0, .numReadWrite = 0, .inc = 0 },
        { .Idx = 140, .Offset = 0, .numbytes = 0, .numReadWrite = 0, .inc = 0 }
    }
};

static const afe77D_GlbVarInfo_t *const
afe77D_glbParams_perGrpPtrs[AFE77D_NUM_PARAM_GRPS_GLB_WRITE] =
{
    afe77D_glbParamsUpdInfo.glbVarInfo_grp0,
    afe77D_glbParamsUpdInfo.glbVarInfo_grp1,
    afe77D_glbParamsUpdInfo.glbVarInfo_grp2,
    afe77D_glbParamsUpdInfo.glbVarInfo_grp3,
    afe77D_glbParamsUpdInfo.glbVarInfo_grp4,
    afe77D_glbParamsUpdInfo.glbVarInfo_grp5,
    afe77D_glbParamsUpdInfo.glbVarInfo_grp6,
    afe77D_glbParamsUpdInfo.glbVarInfo_grp7,
    afe77D_glbParamsUpdInfo.glbVarInfo_grp8,
    afe77D_glbParamsUpdInfo.glbVarInfo_grp9,
    afe77D_glbParamsUpdInfo.glbVarInfo_grp10
};

static const uint32_t
afe77D_glbParams_perGrpSizes[AFE77D_NUM_PARAM_GRPS_GLB_WRITE] =
{
    AFE77D_GLB_WRITE_PARAMS_SIZE_GRP0,
    AFE77D_GLB_WRITE_PARAMS_SIZE_GRP1,
    AFE77D_GLB_WRITE_PARAMS_SIZE_GRP2,
    AFE77D_GLB_WRITE_PARAMS_SIZE_GRP3,
    AFE77D_GLB_WRITE_PARAMS_SIZE_GRP4,
    AFE77D_GLB_WRITE_PARAMS_SIZE_GRP5,
    AFE77D_GLB_WRITE_PARAMS_SIZE_GRP6,
    AFE77D_GLB_WRITE_PARAMS_SIZE_GRP7,
    AFE77D_GLB_WRITE_PARAMS_SIZE_GRP8,
    AFE77D_GLB_WRITE_PARAMS_SIZE_GRP9,
    AFE77D_GLB_WRITE_PARAMS_SIZE_GRP10
};
/* =========================================================
 * AFE System Status
 *
 * Equivalent to TI:
 *     AFE77D_CURR_SYSSTATUS
 *
 * Software-side status only.
 * No direct SPI/register mapping.
 * ========================================================= */
typedef struct
{
    uint32_t laneRateRx[4];
    uint32_t laneRateTx[4];

    uint32_t laneRateFb[2];

    uint32_t serdesTxLaneRate[4];
    uint32_t serdesRxLaneRate[4];

} afe_sys_status_t;

typedef struct
{
    /* =====================================================
     * TOP and Clocking Parameters
     * ===================================================== */

    uint32_t chipId;
    uint8_t  chipVersion;

    const char *fwPatchPath;
    uint16_t fwPatchSize;

    uint8_t  spiInUseForPllAccess;

    uint32_t X;
    uint8_t  spiMode;

    uint16_t rxEnable;
    uint16_t fbEnable;
    uint16_t txEnable;

    uint32_t FRef;
    uint32_t Fs;

    uint8_t  pllMuxModes;
    uint64_t pllLo[5];

    uint8_t  usePllExternalLoClock[2];

    uint8_t  halfRateModeRx[2];
    uint8_t  halfRateModeFb[2];
    uint8_t  halfRateModeTx[2];

    uint8_t  mode2t2r;
    uint8_t  RRFMode[2];

    uint8_t  useSpiSysref;
    uint8_t  continuousSysref;


    /* =====================================================
     * JESD and SerDes Parameters
     * ===================================================== */

    uint8_t jesdLoopbackEn;
    uint8_t rxToTxPostDigLoopbackEn;
    uint8_t rxToTxPostDigLoopbackMux;

    uint8_t jesdLvdsSync[2];
    uint8_t syncLoopBack;

    uint8_t executeLinkUpSequenceSeparately;

    uint8_t serdesFirmware;
    uint8_t doSerdesAdaptationSeparately;

    uint8_t serdesTxLanePolarity[4];
    uint8_t serdesAcCoupling;

    uint8_t serdesTxPreCursor[4];
    uint8_t serdesTxPostCursor[4];
    uint8_t serdesTxMainCursor[4];

    uint8_t serdesRxLanePolarity[4];

    uint8_t serdesManualCTLEEn;
    uint8_t serdesManualCTLE[4];


    /* =====================================================
     * ADC JESD TX Related Parameters
     * ===================================================== */

    uint8_t jesdTxSystemMode;
    uint8_t jesdTxProtocol;

    uint8_t LMFSHdRx_L[2];
    uint8_t LMFSHdRx_M[2];
    uint8_t LMFSHdRx_F[2];
    uint8_t LMFSHdRx_S[2];
    uint8_t LMFSHdRx_Hd[2];
    uint8_t LMFSHdRx_Misc[2];

    uint8_t LMFSHdFb_L[2];
    uint8_t LMFSHdFb_M[2];
    uint8_t LMFSHdFb_F[2];
    uint8_t LMFSHdFb_S[2];
    uint8_t LMFSHdFb_Hd[2];
    uint8_t LMFSHdFb_Misc[2];

    uint8_t jesdTxLaneMux[4];

    uint8_t rxJesdTxScr[2];
    uint8_t fbJesdTxScr[2];

    uint8_t rxJesdTxK[2];
    uint8_t fbJesdTxK[2];

    uint8_t rxJesdTxSyncMux[2];
    uint8_t fbJesdTxSyncMux[2];

    uint8_t setIlaParams;

    uint8_t rxJesdTxIlaM[2];
    uint8_t fbJesdTxIlaM[2];

    uint8_t rxJesdTxIlaL[2];
    uint8_t fbJesdTxIlaL[2];

    uint8_t jesdTxIlaLid[4];

    uint16_t rxJesdTxLmfcCounter[2];
    uint16_t fbJesdTxLmfcCounter[2];
    uint16_t jesdRxInitLmfcCounter[2];

    uint8_t fbDataMux[2];
    uint8_t rxDataMux[4];

    uint8_t jesdSendZeroesInTddOff;


    /* =====================================================
     * DAC JESD RX Related Parameters
     * ===================================================== */

    uint8_t jesdRxProtocol;

    uint8_t LMFSHdTx_L[2];
    uint8_t LMFSHdTx_M[2];
    uint8_t LMFSHdTx_F[2];
    uint8_t LMFSHdTx_S[2];
    uint8_t LMFSHdTx_Hd[2];
    uint8_t LMFSHdTx_Misc[2];

    uint8_t jesdRxLaneMux[4];

    uint8_t jesdRxRbd[2];
    uint8_t jesdRxScr[2];
    uint8_t jesdRxK[2];
    uint8_t jesdRxSyncMux[2];

    uint8_t txDataMux[4];


    /* =====================================================
     * Digital Chain Related Parameters
     * ===================================================== */

    uint32_t ddcFactorRx[2];
    uint32_t ddcFactorFb[2];
    uint32_t ddcFactorDpdFb[2];

    uint32_t fbNco[2][2];

    uint32_t ducFactorTx[2];
    uint32_t ducFactorDpdTx[2];

    uint8_t txLowIfModeEn;
    uint8_t rxLowIfModeEn;
    uint8_t fbLowIfModeEn;

    uint32_t txLowIfNco[4][2];
    uint32_t rxLowIfNco[4][2];
    uint32_t fbLowIfNco[2][2];

    uint8_t setTxLoFbNcoFreqForTxCalib;

    uint8_t txFbMuxConnectionMode;
    uint8_t txFbMuxControlMode;

    uint8_t txFbMuxChannelMap[4];


    /* =====================================================
     * Factory Calibration Related Parameters
     * ===================================================== */

    uint8_t enableRxDsaFactoryCal;
    uint8_t enableTxDsaFactoryCal;

    uint8_t enableTxIqmcLolPowerUpCorr;
    uint8_t enableRxIqmcLolPowerUpCorr;

    uint8_t txDsaCalibMode;
    uint8_t rxDsaCalibMode;


    /* =====================================================
     * Tracking Calibration Related Parameters
     * ===================================================== */

    uint8_t enableTxIqmcLolTrackingCorr;
    uint8_t enableRxIqmcLolTrackingCorr;

    uint8_t enableTxIqmcLolHostUpdateMode;

    uint16_t txIqmcExternalDelayValue[4];

    uint8_t txIqmcFullBandEstimation;

    uint8_t enableTxSigGen;
    uint8_t enableReliabilityDetector;


    /* =====================================================
     * DSA Related Parameters
     * ===================================================== */

    uint8_t txDsaUpdateMode;
    uint8_t txDsaGainStepDelay;

    uint8_t defaultRxDsa[4];

    uint16_t defaultTxAnaDigDsa[4];

    uint8_t defaultFbDsa[2];

    uint8_t fbDsaPerTxEn;
    uint8_t fbDsaPerTx[4];


    /* =====================================================
     * Alarm / Misc Parameters
     * ===================================================== */

    uint32_t intPinsParams[6];

    uint8_t enableRxCalibTddMode;
    uint8_t enableTxCalibTddMode;

    uint8_t fbNcoSelPerTx[5];

    uint8_t dacJesdAlarmToPapMuxMode;

    uint8_t doSteadyStateTriggerSeparately;

    uint8_t fbToJesdEnable;

    uint8_t rxGainSwapEn;
    uint8_t txGainSwapEn;

    uint8_t reserved[32];
} afe_system_params_t;

static afe_sys_status_t afe_sys_status;
static afe_system_params_t afe_sys_params;

static uint8_t afe_rx_channel_remap[4];
static uint8_t afe_tx_channel_remap[4];
static uint8_t afe_fb_channel_remap[2];

/* =========================================================
 * Write Macro Operand List
 *
 * TI source:
 *   writeOperandList()
 *
 * Behavior:
 *   1. Burst write operand list.
 *   2. Pad with 0x00 until operand count is
 *      aligned to 4 bytes.
 * ========================================================= */
static int afe_write_operand_list(const uint8_t *operandList,
                                  uint8_t numOfOperands)
{
    uint8_t operandNo;
    int ret;

    if (operandList == NULL)
        return AFE_RET_FAIL;

    /*
     * TI:
     *
     * afeSpiBurstWriteWrapper(
     *     afeInst,
     *     AFE77D_REG_ADDR_MACRO_OPERAND_START,
     *     operandList,
     *     numOfOperands);
     */
    if (numOfOperands > 0U)
    {
        ret = afeSpiBurstWriteWrapper(
                  AFE77D_REG_ADDR_MACRO_OPERAND_START,
                  operandList,
                  numOfOperands);

        if (ret != AFE_RET_OK)
            return AFE_RET_FAIL;
    }

    /*
     * TI requires the operand area to be aligned
     * to 4 bytes.
     */
    if ((numOfOperands % 4U) != 0U)
    {
        for (operandNo = 0;
             operandNo < (uint8_t)(4U - (numOfOperands % 4U));
             operandNo++)
        {
            ret = afe_write_reg(
                      (uint16_t)(
                          AFE77D_REG_ADDR_MACRO_OPERAND_START +
                          numOfOperands +
                          operandNo),
                      0x00);

            if (ret != AFE_RET_OK)
                return AFE_RET_FAIL;
        }
    }

    return AFE_RET_OK;
}


/* =========================================================
 * Trigger Macro
 *
 * TI source:
 *   triggerMacro()
 *
 * Writes the Macro Opcode register.
 * ========================================================= */
static int afe_trigger_macro(uint8_t opcode)
{
    int ret;

    /*
     * TI:
     *
     * afeSpiWriteWrapper(
     *     afeInst,
     *     AFE77D_REG_ADDR_MACRO_OPCODE,
     *     opcode & 0xff,
     *     0x0,
     *     0x7);
     */
    ret = afe_write_reg(
              AFE77D_REG_ADDR_MACRO_OPCODE,
              (uint8_t)(opcode & 0xFFU));

    if (ret != AFE_RET_OK)
        return AFE_RET_FAIL;

    return AFE_RET_OK;
}


/* =========================================================
 * Wait for Macro Done
 *
 * TI source:
 *   waitForMacroDone()
 *
 * Poll:
 *   AFE77D_REG_ADDR_MACRO_STATUS[2:2] == 1
 *
 * If polling fails, TI writes 0x00 to
 * AFE77D_PAGE_ADDR_MACRO.
 * ========================================================= */
static int afe_wait_for_macro_done(void)
{
    uint8_t pollStatus = 0;
    int ret;

    /*
     * TI:
     *
     * afeSpiPollWrapper(
     *     afeInst,
     *     AFE77D_REG_ADDR_MACRO_STATUS,
     *     0x1,
     *     2,
     *     2,
     *     &pollStatus);
     */
    ret = afeSpiPollWrapper(
              AFE77D_REG_ADDR_MACRO_STATUS,
              0x01,
              2,
              2,
              &pollStatus);

    if (ret != AFE_RET_OK)
        return AFE_RET_FAIL;

    if (pollStatus != 0U)
    {
        /*
         * TI:
         *
         * afeSpiWriteWrapper(
         *     afeInst,
         *     AFE77D_PAGE_ADDR_MACRO,
         *     0x00,
         *     0x0,
         *     0x7);
         */
        ret = afe_write_reg(
                  AFE77D_PAGE_ADDR_MACRO,
                  0x00);

        if (ret != AFE_RET_OK)
            return AFE_RET_FAIL;

        return AFE_RET_FAIL;
    }

    return AFE_RET_OK;
}


/* =========================================================
 * Check Macro Error
 *
 * TI source:
 *   checkForMacroError()
 *
 * Macro Status:
 *   bit 3 = Macro Error
 *   bit 4 = Error in Opcode
 *   bit 5 = Opcode Not Allowed
 *   bit 6 = Error in Operand
 *   bit 7 = Error in Execution
 *
 * TI finally returns only bit 3 as macroErrorStatus.
 * ========================================================= */
static int afe_check_for_macro_error(uint8_t *macroErrorStatus)
{
    uint8_t errorReadReg = 0;
    uint8_t errorExtendedCodeReg = 0;
    uint8_t checkSuccess = 0;
    int ret;

    if (macroErrorStatus == NULL)
        return AFE_RET_FAIL;

    *macroErrorStatus = AFE77D_MACRO_NO_ERROR;

    /*
     * Select Macro Page
     */
    ret = afe_write_reg(
              AFE77D_PAGE_ADDR_MACRO,
              AFE77D_PAGE_SELMASK_MACRO);

    if (ret != AFE_RET_OK)
        return AFE_RET_FAIL;

    /*
     * TI:
     *
     * afeSpiCheckWrapper(
     *     afeInst,
     *     AFE77D_REG_ADDR_MACRO_STATUS,
     *     3,
     *     3,
     *     0,
     *     &errorReadReg);
     *
     * Check MACRO_STATUS[3] == 0.
     */
    ret = afeSpiCheckWrapper(
              AFE77D_REG_ADDR_MACRO_STATUS,
              3,
              3,
              0,
              &checkSuccess);

    if (ret != AFE_RET_OK)
        return AFE_RET_FAIL;

    /*
     * Read complete Macro Status register.
     */
    ret = afe_read_reg(
              AFE77D_REG_ADDR_MACRO_STATUS,
              &errorReadReg);

    if (ret != AFE_RET_OK)
        return AFE_RET_FAIL;

    /*
     * Read Macro Extended Error Code.
     */
    ret = afe_read_reg(
              AFE77D_REG_ADDR_MACRO_EXTENDED_ERROR_CODE,
              &errorExtendedCodeReg);

    if (ret != AFE_RET_OK)
        return AFE_RET_FAIL;

    /*
     * Return to normal page.
     */
    ret = afe_write_reg(
              AFE77D_PAGE_ADDR_MACRO,
              0x00);

    if (ret != AFE_RET_OK)
        return AFE_RET_FAIL;

    /*
     * TI:
     *
     * *macroErrorStatus =
     *     ((errorReadReg >> 3) & 1);
     *
     * Only bit 3 is returned as the final
     * Macro Error status.
     */
    *macroErrorStatus =
        (uint8_t)((errorReadReg >> 3) & 0x01U);

    if (*macroErrorStatus != AFE77D_MACRO_NO_ERROR)
    {
        fprintf(stderr,
                "AFE Macro Error: "
                "status=0x%02X, extended=0x%02X\n",
                errorReadReg,
                errorExtendedCodeReg);

        /*
         * TI error details.
         */
        if (((errorReadReg >> 4) & 0x01U) != 0U)
        {
            fprintf(stderr,
                    "AFE Macro Error: "
                    "MACRO_ERROR_IN_OPCODE\n");
        }

        if (((errorReadReg >> 5) & 0x01U) != 0U)
        {
            fprintf(stderr,
                    "AFE Macro Error: "
                    "MACRO_ERROR_OPCODE_NOT_ALLOWED\n");
        }

        if (((errorReadReg >> 6) & 0x01U) != 0U)
        {
            fprintf(stderr,
                    "AFE Macro Error: "
                    "MACRO_ERROR_IN_OPERAND\n");
        }

        if (((errorReadReg >> 7) & 0x01U) != 0U)
        {
            fprintf(stderr,
                    "AFE Macro Error: "
                    "MACRO_ERROR_IN_EXECUTION\n");
        }
    }

    return AFE_RET_OK;
}


/* =========================================================
 * Execute AFE Macro
 *
 * TI source:
 *   executeMacro()
 *
 * Sequence:
 *
 *   1. Select Macro Page
 *   2. Write Operand List
 *   3. Trigger Macro
 *   4. Wait for Macro Done
 *   5. Return Macro Page to 0
 *   6. Check Macro Error
 * ========================================================= */
static int afe_execute_macro(const uint8_t *operands,
                             uint32_t numOperands,
                             uint8_t macroOpcode)
{
    uint8_t macroErrorStatus = AFE77D_MACRO_NO_ERROR;
    int ret;

    if (operands == NULL)
        return AFE_RET_FAIL;

    if (numOperands > 255U)
        return AFE_RET_FAIL;

    /*
     * -----------------------------------------------------
     * 1. Select Macro Page
     *
     * TI:
     *
     * afeSpiWriteWrapper(
     *     afeInst,
     *     AFE77D_PAGE_ADDR_MACRO,
     *     AFE77D_PAGE_SELMASK_MACRO,
     *     0x0,
     *     0x7);
     * -----------------------------------------------------
     */
    ret = afe_write_reg(
              AFE77D_PAGE_ADDR_MACRO,
              AFE77D_PAGE_SELMASK_MACRO);

    if (ret != AFE_RET_OK)
        return AFE_RET_FAIL;

    /*
     * -----------------------------------------------------
     * 2. Write Macro Operand List
     * -----------------------------------------------------
     */
    ret = afe_write_operand_list(
              operands,
              (uint8_t)numOperands);

    if (ret != AFE_RET_OK)
        return AFE_RET_FAIL;

    /*
     * -----------------------------------------------------
     * 3. Trigger Macro
     * -----------------------------------------------------
     */
    ret = afe_trigger_macro(macroOpcode);

    if (ret != AFE_RET_OK)
        return AFE_RET_FAIL;

    /*
     * -----------------------------------------------------
     * 4. Wait for Macro Done
     * -----------------------------------------------------
     */
    ret = afe_wait_for_macro_done();

    if (ret != AFE_RET_OK)
    {
        fprintf(stderr,
                "AFE MACRO DONE POLL FAILED: "
                "Opcode 0x%02X\n",
                macroOpcode);

        return AFE_RET_FAIL;
    }

    printf("AFE MACRO DONE Successfully Passed: "
           "Opcode 0x%02X\n",
           macroOpcode);

    /*
     * -----------------------------------------------------
     * 5. Return Macro Page to 0
     *
     * TI:
     *
     * afeSpiWriteWrapper(
     *     afeInst,
     *     AFE77D_PAGE_ADDR_MACRO,
     *     0x00,
     *     0x0,
     *     0x7);
     * -----------------------------------------------------
     */
    ret = afe_write_reg(
              AFE77D_PAGE_ADDR_MACRO,
              0x00);

    if (ret != AFE_RET_OK)
        return AFE_RET_FAIL;

    /*
     * -----------------------------------------------------
     * 6. Check Macro Error
     * -----------------------------------------------------
     */
    ret = afe_check_for_macro_error(
              &macroErrorStatus);

    if (ret != AFE_RET_OK)
        return AFE_RET_FAIL;

    if (macroErrorStatus != AFE77D_MACRO_NO_ERROR)
    {
        fprintf(stderr,
                "AFE MACRO 0x%02X: "
                "Execution Failed\n",
                macroOpcode);

        return AFE_RET_FAIL;
    }

    printf("AFE MACRO 0x%02X: "
           "Executed without Error\n",
           macroOpcode);

    return AFE_RET_OK;
}
/*=========================================================
 * Private Variables
 *=========================================================*/

static int spi_fd = -1;

void afeWaitMs(uint32_t ms)
{
    usleep(ms * 1000U);
}

static int afe_spi_transfer(const uint8_t *tx, uint8_t *rx, uint32_t len)
{
    struct spi_ioc_transfer tr;
    int ret;

    if (spi_fd < 0 || tx == NULL || rx == NULL || len == 0)
        return AFE_RET_FAIL;

    memset(&tr, 0, sizeof(tr));
    tr.tx_buf = (unsigned long)tx;
    tr.rx_buf = (unsigned long)rx;
    tr.len = len;
    tr.speed_hz = AFE_SPI_SPEED;
    tr.bits_per_word = AFE_SPI_BITS;
    tr.delay_usecs = 0;
    tr.cs_change = 0;

    ret = ioctl(spi_fd, SPI_IOC_MESSAGE(1), &tr);
    if (ret < 0) {
        perror("SPI_IOC_MESSAGE");
        return AFE_RET_FAIL;
    }
    if (ret != (int)len) {
        fprintf(stderr, "AFE: SPI transfer incomplete: expected=%u got=%d\n",
                len, ret);
        return AFE_RET_FAIL;
    }
    return AFE_RET_OK;
}
/*=========================================================
 * FUNCTION: afe_spi_init
 *
 * DESCRIPTION:
 *     Initialize Linux SPI interface for AFE device.
 *
 *     SPI configuration:
 *       - Device : /dev/spidev2.1
 *       - Mode   : SPI Mode 0
 *       - Bits   : 8 bits/word
 *       - Speed  : 1 MHz
 *
 * RETURN:
 *     0  : Success
 *    -1  : Failed
 *=========================================================*/
int afe_spi_init(void)
{
    uint8_t mode = AFE_SPI_MODE;
    uint8_t bits = AFE_SPI_BITS;
    uint32_t speed = AFE_SPI_SPEED;

    if (spi_fd >= 0)
        return AFE_RET_OK;

    spi_fd = open(AFE_SPI_DEV, O_RDWR);
    if (spi_fd < 0) {
        perror("open AFE SPI device");
        return AFE_RET_FAIL;
    }

    if (ioctl(spi_fd, SPI_IOC_WR_MODE, &mode) < 0 ||
        ioctl(spi_fd, SPI_IOC_RD_MODE, &mode) < 0) {
        perror("SPI mode");
        goto error;
    }
    if (ioctl(spi_fd, SPI_IOC_WR_BITS_PER_WORD, &bits) < 0 ||
        ioctl(spi_fd, SPI_IOC_RD_BITS_PER_WORD, &bits) < 0) {
        perror("SPI bits per word");
        goto error;
    }
    if (ioctl(spi_fd, SPI_IOC_WR_MAX_SPEED_HZ, &speed) < 0 ||
        ioctl(spi_fd, SPI_IOC_RD_MAX_SPEED_HZ, &speed) < 0) {
        perror("SPI speed");
        goto error;
    }

    printf("AFE SPI: %s mode=%u bits=%u speed=%u Hz\n",
           AFE_SPI_DEV, mode, bits, speed);
    return AFE_RET_OK;

error:
    close(spi_fd);
    spi_fd = -1;
    return AFE_RET_FAIL;
}

void afe_spi_deinit(void)
{
    if (spi_fd >= 0) {
        close(spi_fd);
        spi_fd = -1;
    }
}

int afe_spi_read(uint16_t addr, uint8_t *data)
{
    uint8_t tx[3] = {0};
    uint8_t rx[3] = {0};

    if (data == NULL || spi_fd < 0)
        return AFE_RET_FAIL;

    tx[0] = (uint8_t)((addr >> 8) | 0x80U);
    tx[1] = (uint8_t)(addr & 0xffU);
    tx[2] = 0x00;

    if (afe_spi_transfer(tx, rx, 3) != AFE_RET_OK)
        return AFE_RET_FAIL;

    *data = rx[2];
    return AFE_RET_OK;
}

/*=========================================================
 * FUNCTION: afe_read_reg
 *
 * DESCRIPTION:
 *     Read one 8-bit register from AFE device through SPI.
 *
 * SPI READ FRAME:
 *     TX[0] = Address[15:8] | 0x80
 *     TX[1] = Address[7:0]
 *     TX[2] = Dummy byte
 *
 *     Returned register data is available in RX[2].
 *
 * PARAMETER:
 *     addr  : AFE register address
 *     data  : Pointer to received register data
 *
 * RETURN:
 *     0  : Success
 *    -1  : Failed
 *=========================================================*/
int afe_read_reg(uint16_t addr, uint8_t *data)
{
    return afe_spi_read(addr, data);
}

int afe_write_reg(uint16_t addr, uint8_t data)
{
    uint8_t tx[3];
    uint8_t rx[3] = {0};

    if (spi_fd < 0)
        return AFE_RET_FAIL;

    tx[0] = (uint8_t)((addr >> 8) & 0x7fU);
    tx[1] = (uint8_t)(addr & 0xffU);
    tx[2] = data;

    /* Record register address during AFE configuration. */
    if (afe_config_capture_enabled)
        afe_config_reg_map[addr] = 1U;

    return afe_spi_transfer(tx, rx, 3);
}

static int afe_soft_reset(void)
{
    if (afe_write_reg(0x0000, 0x30) != AFE_RET_OK)
        return AFE_RET_FAIL;
    afeWaitMs(1);
    if (afe_write_reg(0x0000, 0xB0) != AFE_RET_OK)
        return AFE_RET_FAIL;
    afeWaitMs(1);
    if (afe_write_reg(0x0000, 0x30) != AFE_RET_OK)
        return AFE_RET_FAIL;
    afeWaitMs(1);
    return AFE_RET_OK;
}

int afe_read_id(void)
{
    uint8_t id4 = 0, id7 = 0;
    int own_spi = (spi_fd < 0);

    if (own_spi && afe_spi_init() != AFE_RET_OK)
        return AFE_RET_FAIL;

    if (afe_soft_reset() != AFE_RET_OK)
        goto fail;

    if (afe_read_reg(0x0004, &id4) != AFE_RET_OK ||
        afe_read_reg(0x0007, &id7) != AFE_RET_OK)
        goto fail;

    printf("AFE ID: REG[0x0004]=0x%02X (expect 0x78), REG[0x0007]=0x%02X (expect 0x51)\n",
           id4, id7);

    if (id4 != 0x78 || id7 != 0x51)
        goto fail;

    if (own_spi)
        return AFE_RET_OK;

fail:
    if (own_spi) afe_spi_deinit();
    return AFE_RET_FAIL;
}

int afe_spi_write_field(uint16_t addr, uint8_t data,
                        uint8_t lsb, uint8_t msb)
{
    uint8_t current, mask;
    unsigned width;

    if (lsb > msb || msb > 7)
        return AFE_RET_FAIL;

    width = (unsigned)msb - lsb + 1U;
    mask = (uint8_t)(((1U << width) - 1U) << lsb);

    if (lsb == 0 && msb == 7)
        return afe_write_reg(addr, data);

    if (afe_read_reg(addr, &current) != AFE_RET_OK)
        return AFE_RET_FAIL;

    current = (uint8_t)((current & (uint8_t)~mask) |
                        ((uint8_t)(data << lsb) & mask));
    return afe_write_reg(addr, current);
}

int afe_spi_read_field(uint16_t addr, uint8_t lsb, uint8_t msb,
                       uint8_t *data)
{
    uint8_t reg, mask;
    unsigned width;

    if (data == NULL || lsb > msb || msb > 7)
        return AFE_RET_FAIL;

    if (afe_read_reg(addr, &reg) != AFE_RET_OK)
        return AFE_RET_FAIL;

    width = (unsigned)msb - lsb + 1U;
    mask = (uint8_t)(((1U << width) - 1U) << lsb);
    *data = (uint8_t)((reg & mask) >> lsb);
    return AFE_RET_OK;
}

int afeSpiWriteWrapper(uint16_t address, uint8_t data,
                       uint8_t lsb, uint8_t msb)
{
    return afe_spi_write_field(address, data, lsb, msb);
}

int afeSpiReadWrapper(uint16_t address, uint8_t lsb, uint8_t msb,
                      uint8_t *data)
{
    return afe_spi_read_field(address, lsb, msb, data);
}

int afeSpiCheckWrapper(uint16_t address, uint8_t lsb, uint8_t msb,
                       uint8_t expected, uint8_t *checkSuccess)
{
    uint8_t actual;

    if (checkSuccess == NULL)
        return AFE_RET_FAIL;
    *checkSuccess = 1;

    if (afeSpiReadWrapper(address, lsb, msb, &actual) != AFE_RET_OK)
        return AFE_RET_FAIL;

    if (actual == expected)
        *checkSuccess = 0;
    return AFE_RET_OK;
}

int afeSpiPollWrapper(uint16_t address, uint8_t expected,
                      uint8_t lsb, uint8_t msb, uint8_t *pollStatus)
{
    uint8_t data;
    uint32_t elapsed = 0;

    if (pollStatus == NULL)
        return AFE_RET_FAIL;
    *pollStatus = 1;

    while (elapsed < AFE_POLL_TIMEOUT_MS) {
        if (afeSpiReadWrapper(address, lsb, msb, &data) != AFE_RET_OK)
            return AFE_RET_FAIL;
        if (data == expected) {
            *pollStatus = 0;
            return AFE_RET_OK;
        }
        afeWaitMs(AFE_POLL_INTERVAL_MS);
        elapsed += AFE_POLL_INTERVAL_MS;
    }
    return AFE_RET_OK;
}

/* -------------------------------------------------------------------------
 * TI/Latte bring-up file support
 *
 * The parser below follows the source structure in tiAfe77D_init.c:
 * opcode = (word >> 16) & 0xffff; step = (word >> 8) & 0xff.
 * Bit 7 of the step number means "skip".
 * ------------------------------------------------------------------------- */

static int afe_parse_word(const char *line, uint32_t *val)
{
    unsigned int tmp;
    char extra;

    if (line == NULL || val == NULL)
        return 0;
    if (line[0] == '#')
        return 0;

    if (sscanf(line, " 0x%x ; %c", &tmp, &extra) >= 1 ||
        sscanf(line, "0x%x;", &tmp) == 1) {
        *val = (uint32_t)tmp;
        return 1;
    }
    return 0;
}

static int afe_burst_write(uint16_t address, const uint8_t *data, uint32_t len)
{
    uint32_t i;
    if (data == NULL) return AFE_RET_FAIL;
    for (i = 0; i < len; ++i) {
        if (afe_write_reg((uint16_t)(address + i), data[i]) != AFE_RET_OK)
            return AFE_RET_FAIL;
    }
    return AFE_RET_OK;
}

/* =========================================================
 * FUNCTION: afe_give_single_sysref_pulse
 *
 * DESCRIPTION:
 *     Handle the TI AFE bring-up "Send Sysref Sequence"
 *     operation.
 *
 *     On AD3T, SYSREF is supplied to the AFE externally by
 *     the already-configured clock hardware. No AFE SPI
 *     register access is required for this operation.
 *
 * RETURN:
 *     AFE_RET_OK - SYSREF is provided by the hardware path.
 * ========================================================= */
static int afe_give_single_sysref_pulse(void)
{
    fprintf(stderr, "AFE: opcode 7 requires the board SYSREF hardware hook\n");
    return AFE_RET_OK;
}
/* =========================================================
 * FUNCTION: afe_request_pll_spi_access
 *
 * DESCRIPTION:
 *     Request or release AFE PLL-page SPI access.
 *
 *     TI requestPllSpiAccess() supports:
 *         0 = Release SPI access
 *         1 = Request SPIA access
 *         2 = Request SPIB access
 *
 *     For SPIA:
 *         1. Select DIGTOP page.
 *         2. Set pll_reg_spi_req_a = 1.
 *         3. Set pll_reg_spi_req_b1 = 0.
 *         4. Release DIGTOP page.
 *         5. Poll pll_reg_spi_a_ack (0x0171[0])
 *            until access is granted.
 *
 * PARAMETERS:
 *     value - PLL SPI access type:
 *             0 = release
 *             1 = SPIA
 *             2 = SPIB
 *
 * RETURN:
 *     AFE_RET_OK   - Operation successful.
 *     AFE_RET_FAIL - Request failed or timeout.
 * ========================================================= */
static int afe_request_pll_spi_access(uint16_t value)
{
    int errorStatus = AFE_RET_OK;
    int ret;
    uint8_t pollStatus = 1;

    /* TI enum: 0 = release, 1 = SPIA, 2 = SPIB. */
    if (value > 2U)
        return AFE_RET_FAIL;

    /* Select the DIGTOP page before accessing PLL-SPI request registers. */
    ret = afeSpiWriteWrapper(
              AFE77D_PAGE_ADDR_DIGTOP,
              AFE77D_PAGE_SELMASK_DIGTOP, 0, 7);
    if (ret != AFE_RET_OK)
        errorStatus = AFE_RET_FAIL;

    if (value == 1U) {
        /* Request SPIA and explicitly clear the SPIB request. */
        ret = afeSpiWriteWrapper(
                  AFE77D_REG_ADDR_TOP_REQ_PLL_SPI_ACCESS_SPIA,
                  0x01, 0, 0);
        if (ret != AFE_RET_OK)
            errorStatus = AFE_RET_FAIL;

        ret = afeSpiWriteWrapper(
                  AFE77D_REG_ADDR_TOP_REQ_PLL_SPI_ACCESS_SPIB,
                  0x00, 0, 0);
        if (ret != AFE_RET_OK)
            errorStatus = AFE_RET_FAIL;

        ret = afeSpiPollWrapper(
                  AFE77D_REG_ADDR_TOP_REQ_PLL_SPI_ACCESS_SPIA_STATUS,
                  1, 0, 0, &pollStatus);
        if (ret != AFE_RET_OK)
            errorStatus = AFE_RET_FAIL;
    } else if (value == 2U) {
        /* Request SPIB and explicitly clear the SPIA request. */
        ret = afeSpiWriteWrapper(
                  AFE77D_REG_ADDR_TOP_REQ_PLL_SPI_ACCESS_SPIA,
                  0x00, 0, 0);
        if (ret != AFE_RET_OK)
            errorStatus = AFE_RET_FAIL;

        ret = afeSpiWriteWrapper(
                  AFE77D_REG_ADDR_TOP_REQ_PLL_SPI_ACCESS_SPIB,
                  0x01, 0, 0);
        if (ret != AFE_RET_OK)
            errorStatus = AFE_RET_FAIL;

        ret = afeSpiPollWrapper(
                  AFE77D_REG_ADDR_TOP_REQ_PLL_SPI_ACCESS_SPIB_STATUS,
                  1, 0, 0, &pollStatus);
        if (ret != AFE_RET_OK)
            errorStatus = AFE_RET_FAIL;
    } else {
        /* Release both SPIA and SPIB PLL-page access requests. */
        ret = afeSpiWriteWrapper(
                  AFE77D_REG_ADDR_TOP_REQ_PLL_SPI_ACCESS_SPIA,
                  0x00, 0, 0);
        if (ret != AFE_RET_OK)
            errorStatus = AFE_RET_FAIL;

        ret = afeSpiWriteWrapper(
                  AFE77D_REG_ADDR_TOP_REQ_PLL_SPI_ACCESS_SPIB,
                  0x00, 0, 0);
        if (ret != AFE_RET_OK)
            errorStatus = AFE_RET_FAIL;

        /* TI requestPllSpiAccess() waits 2 ms before leaving DIGTOP. */
        afeWaitMs(2);
    }

    /* Restore the default DIGTOP page selection. */
    ret = afeSpiWriteWrapper(
              AFE77D_PAGE_ADDR_DIGTOP, 0x00, 0, 7);
    if (ret != AFE_RET_OK)
        errorStatus = AFE_RET_FAIL;

    if (errorStatus != AFE_RET_OK)
        return AFE_RET_FAIL;

    if ((value == 1U || value == 2U) && pollStatus != 0U) {
        fprintf(stderr,
                "AFE: SPI%u did not get control of PLL pages\n",
                (unsigned int)value);
        return AFE_RET_FAIL;
    }

    if (value == 1U)
        printf("AFE: SPIA has got control of PLL pages\n");
    else if (value == 2U)
        printf("AFE: SPIB has got control of PLL pages\n");
    else
        printf("AFE: PLL pages SPI control relinquished\n");

    return AFE_RET_OK;
}

/* =========================================================
 * FUNCTION: afe_load_factory_cal_packets
 *
 * DESCRIPTION:
 *     Load Factory Calibration Packet.
 *
 *     According to the TI STM32 implementation, this
 *     function only reports the operation and returns
 *     execution success. It does not perform any SPI
 *     register access or calibration-data transfer.
 *
 * RETURN:
 *     AFE_RET_OK - Operation completed successfully.
 * ========================================================= */
static int afe_load_factory_cal_packets(void)
{
    fprintf(stderr, "AFE: Loading Factory Calibration Packet\n");

    return AFE_RET_OK;
}

/* =========================================================
 * FUNCTION: afe_download_and_apply_top_patch
 *
 * DESCRIPTION:
 *     Linux port of TI downloadAndApplyTopPatch().
 *
 *     TI source:
 *       1. Open fwPatchPath.
 *       2. Read the patch file as 32-bit hexadecimal words.
 *       3. Convert every word to four bytes in little-endian order.
 *       4. Write the patch to AFE starting at address 0x80.
 *       5. For every 0x800-byte block, execute Macro PATCH (0x81)
 *          with the same operands used by TI.
 *       6. After the complete patch is written, execute Macro PATCH
 *          with operands {0x01, 0x00} to apply/finalize the patch.
 *
 *     The original TI implementation gets fwPatchPath/fwPatchSize
 *     from AFE77D_CURR_SYSPARAM. The Linux port does not yet have
 *     that TI system-parameter structure, so the patch path is
 *     explicitly defined by AFE_FW_PATCH_PATH and the patch size is
 *     calculated from the hexadecimal words in that file.
 *
 *     IMPORTANT:
 *       The TI implementation uses a 2048-byte byteList and calls
 *       afeSpiBurstWriteWrapper() with up to 0x800 bytes. Therefore
 *       the Linux burst wrapper is allowed to transfer 0x800 bytes.
 *
 * RETURN:
 *     AFE_RET_OK   - Patch downloaded and applied successfully.
 *     AFE_RET_FAIL - File, parsing, SPI, or Macro execution error.
 * ========================================================= */
static int afe_download_and_apply_top_patch(void)
{
    FILE *fp = NULL;
    char strLine[256];
    uint32_t val;
    uint32_t packetLen = 0;
    uint32_t byteNo = 0;
    uint32_t numBytesCurr = 0;
    uint16_t address = 0x80;
    uint8_t byteList[AFE_PATCH_CHUNK_SIZE];
    uint8_t operands[8];
    int ret;

    /* ---------------------------------------------------------
     * 1. First pass: determine patch size.
     *
     * TI gets fwPatchSize from system parameters. Since this Linux
     * port uses a fixed patch file instead, calculate the number of
     * patch bytes from the valid hexadecimal words in the file.
     * --------------------------------------------------------- */
    fp = fopen(AFE_FW_PATCH_PATH, "r");
    if (fp == NULL)
    {
        perror("AFE patch file open");
        return AFE_RET_FAIL;
    }

    while (fgets(strLine, sizeof(strLine), fp) != NULL)
    {
        if (sscanf(strLine, "%x", &val) == 1)
        {
            if (packetLen > (0xFFFFU - 4U))
            {
                fprintf(stderr,
                        "AFE: patch is too large for TI uint16_t packetLen\n");
                fclose(fp);
                return AFE_RET_FAIL;
            }
            packetLen += 4U;
        }
    }

    if (ferror(fp) || packetLen == 0U)
    {
        fprintf(stderr, "AFE: invalid or empty patch file: %s\n",
                AFE_FW_PATCH_PATH);
        fclose(fp);
        return AFE_RET_FAIL;
    }

    printf("AFE PATCH: file=%s, size=%u bytes\n",
           AFE_FW_PATCH_PATH, packetLen);

    /* ---------------------------------------------------------
     * 2. Rewind for the actual patch download.
     * --------------------------------------------------------- */
    rewind(fp);
    if (ferror(fp))
    {
        fprintf(stderr, "AFE: failed to rewind patch file\n");
        fclose(fp);
        return AFE_RET_FAIL;
    }

    byteNo = 0U;
    numBytesCurr = 0U;
    address = 0x80;

    /* ---------------------------------------------------------
     * 3. Read patch words and transfer them in 0x800-byte blocks.
     * --------------------------------------------------------- */
    while (fgets(strLine, sizeof(strLine), fp) != NULL)
    {
        if (sscanf(strLine, "%x", &val) != 1)
            continue;

        for (uint8_t i = 0U; i < 4U; ++i)
        {
            if (byteNo >= packetLen)
                break;

            byteList[numBytesCurr++] =
                (uint8_t)((val >> (i * 8U)) & 0xFFU);
            ++byteNo;
        }

        if (byteNo >= packetLen || numBytesCurr >= AFE_PATCH_CHUNK_SIZE)
        {
            /* -------------------------------------------------
             * TI:
             * afeSpiBurstWriteWrapper(afeInst, address,
             *                          byteList, numBytesCurr);
             * ------------------------------------------------- */
            ret = afeSpiBurstWriteWrapper(address,
                                          byteList,
                                          (uint16_t)numBytesCurr);
            if (ret != AFE_RET_OK)
            {
                fprintf(stderr,
                        "AFE: patch burst write failed at address 0x%04X\n",
                        address);
                fclose(fp);
                return AFE_RET_FAIL;
            }

            /* -------------------------------------------------
             * Build the exact TI Macro PATCH operands:
             *
             * byte 0 : 0x00
             * byte 1 : 0x00
             * byte 2 : packetLen[7:0]
             * byte 3 : packetLen[15:8]
             * byte 4 : address[7:0]
             * byte 5 : address[15:8]
             * byte 6 : address[23:16]
             * byte 7 : address[31:24]
             * ------------------------------------------------- */
            operands[0] = 0x00;
            operands[1] = 0x00;
            operands[2] = (uint8_t)(packetLen & 0xFFU);
            operands[3] = (uint8_t)((packetLen >> 8) & 0xFFU);
            operands[4] = (uint8_t)((uint32_t)address & 0xFFU);
            operands[5] = (uint8_t)(((uint32_t)address >> 8) & 0xFFU);
            operands[6] = (uint8_t)(((uint32_t)address >> 16) & 0xFFU);
            operands[7] = (uint8_t)(((uint32_t)address >> 24) & 0xFFU);

            ret = afe_execute_macro(operands,
                                    8U,
                                    AFE77D_MACRO_OPCODE_PATCH);
            if (ret != AFE_RET_OK)
            {
                fprintf(stderr,
                        "AFE: PATCH macro failed at address 0x%04X\n",
                        address);
                fclose(fp);
                return AFE_RET_FAIL;
            }

            printf("AFE PATCH: block addr=0x%04X, bytes=%u\n",
                   address, numBytesCurr);

            numBytesCurr = 0U;

            /* TI increments by 0x800 after each block. */
            if (byteNo < packetLen)
            {
                address = (uint16_t)(address + AFE_PATCH_CHUNK_SIZE);
            }
        }
    }

    fclose(fp);
    fp = NULL;

    if (byteNo != packetLen)
    {
        fprintf(stderr,
                "AFE: patch byte count mismatch: expected=%u actual=%u\n",
                packetLen, byteNo);
        return AFE_RET_FAIL;
    }

    /* ---------------------------------------------------------
     * 4. TI final PATCH macro:
     *
     *     byteList[0] = 1
     *     byteList[1] = 0
     *     executeMacro(..., 2, AFE77D_MACRO_OPCODE_PATCH)
     *
     * This is the final apply/finalize operation from the TI source.
     * --------------------------------------------------------- */
    operands[0] = 0x01;
    operands[1] = 0x00;

    ret = afe_execute_macro(operands,
                            2U,
                            AFE77D_MACRO_OPCODE_PATCH);
    if (ret != AFE_RET_OK)
    {
        fprintf(stderr, "AFE: final PATCH macro failed\n");
        return AFE_RET_FAIL;
    }

    printf("AFE PATCH: download and apply completed successfully\n");
    return AFE_RET_OK;
}


/* =========================================================
 * FUNCTION: afe_update_system_params_post_default
 *
 * DESCRIPTION:
 *     TI implementation only logs "Updating System Params"
 *     and returns execution PASS.
 *
 *     No AFE register/SPI operation is performed.
 *
 * RETURN:
 *     AFE_RET_OK
 * ========================================================= */
static int afe_update_system_params_post_default(void)
{
    printf("Updating System Params\n");

    return AFE_RET_OK;
}

/* =========================================================
 * FUNCTION: afe_initialize_config
 *
 * DESCRIPTION:
 *     Initialize software configuration status after all
 *     system parameters have been updated.
 *
 *     TI reference implementation clears:
 *       - RX lane rates
 *       - TX lane rates
 *       - Feedback lane rates
 *       - SerDes TX lane rates
 *       - SerDes RX lane rates
 *
 *     No SPI/register access is performed by this function.
 *
 * RETURN:
 *     AFE_RET_OK - Initialization completed successfully.
 * ========================================================= */

static int afe_initialize_config(void)
{
    uint8_t i;

    for (i = 0; i < 4; i++)
    {
        afe_sys_status.laneRateRx[i] = 0;
        afe_sys_status.laneRateTx[i] = 0;
    }

    for (i = 0; i < 2; i++)
    {
        afe_sys_status.laneRateFb[i] = 0;
    }

    for (i = 0; i < 4; i++)
    {
        afe_sys_status.serdesTxLaneRate[i] = 0;
        afe_sys_status.serdesRxLaneRate[i] = 0;
    }

    return AFE_RET_OK;
}

/* =========================================================
 * FUNCTION: afe_set_default_params
 *
 * DESCRIPTION:
 *     Port of TI AFE77D setDefaultParams().
 *
 *     This function initializes the AFE system parameters
 *     with the default values defined by TI.
 *
 *     No SPI transaction is performed here.
 *
 * RETURN:
 *     AFE_RET_OK
 * ========================================================= */
static int afe_set_default_params(void)
{
    uint8_t index;
    uint8_t index2;

    /* =====================================================
     * TOP and Clocking Parameters
     * ===================================================== */
    afe_sys_params.chipId = 119;
    afe_sys_params.chipVersion = 1;

    afe_sys_params.fwPatchSize = 14024;

    afe_sys_params.spiInUseForPllAccess = 1;

    afe_sys_params.X = 61440;
    afe_sys_params.spiMode = 1;

    afe_sys_params.rxEnable = 15;
    afe_sys_params.fbEnable = 3;
    afe_sys_params.txEnable = 15;

    afe_sys_params.FRef = 491520;
    afe_sys_params.Fs = 2949120;

    afe_sys_params.pllMuxModes = 0;

    afe_sys_params.pllLo[0] = 3550000;
    afe_sys_params.pllLo[1] = 2949120;
    afe_sys_params.pllLo[2] = 4500500;
    afe_sys_params.pllLo[3] = 2600000;
    afe_sys_params.pllLo[4] = 2100000;

    afe_sys_params.usePllExternalLoClock[0] = 0;
    afe_sys_params.usePllExternalLoClock[1] = 0;

    afe_sys_params.halfRateModeRx[0] = 0;
    afe_sys_params.halfRateModeRx[1] = 0;

    afe_sys_params.halfRateModeFb[0] = 0;
    afe_sys_params.halfRateModeFb[1] = 0;

    afe_sys_params.halfRateModeTx[0] = 0;
    afe_sys_params.halfRateModeTx[1] = 0;

    afe_sys_params.mode2t2r = 0;

    afe_sys_params.RRFMode[0] = 0;
    afe_sys_params.RRFMode[1] = 0;

    afe_sys_params.useSpiSysref = 0;
    afe_sys_params.continuousSysref = 1;


    /* =====================================================
     * JESD and SerDes Parameters
     * ===================================================== */

    afe_sys_params.jesdLoopbackEn = 0;

    afe_sys_params.rxToTxPostDigLoopbackEn = 0;

    afe_sys_params.jesdLvdsSync[0] = 0;
    afe_sys_params.jesdLvdsSync[1] = 0;

    afe_sys_params.syncLoopBack = 0;

    afe_sys_params.executeLinkUpSequenceSeparately = 0;

    afe_sys_params.serdesFirmware = 0;

    afe_sys_params.doSerdesAdaptationSeparately = 0;

    afe_sys_params.serdesTxLanePolarity[0] = 0;
    afe_sys_params.serdesTxLanePolarity[1] = 0;
    afe_sys_params.serdesTxLanePolarity[2] = 0;
    afe_sys_params.serdesTxLanePolarity[3] = 0;

    afe_sys_params.serdesAcCoupling = 1;

    afe_sys_params.serdesTxPreCursor[0] = 0;
    afe_sys_params.serdesTxPreCursor[1] = 0;
    afe_sys_params.serdesTxPreCursor[2] = 0;
    afe_sys_params.serdesTxPreCursor[3] = 0;

    afe_sys_params.serdesTxPostCursor[0] = 0;
    afe_sys_params.serdesTxPostCursor[1] = 0;
    afe_sys_params.serdesTxPostCursor[2] = 0;
    afe_sys_params.serdesTxPostCursor[3] = 0;

    afe_sys_params.serdesTxMainCursor[0] = 3;
    afe_sys_params.serdesTxMainCursor[1] = 0;
    afe_sys_params.serdesTxMainCursor[2] = 0;
    afe_sys_params.serdesTxMainCursor[3] = 0;

    afe_sys_params.serdesRxLanePolarity[0] = 0;
    afe_sys_params.serdesRxLanePolarity[1] = 0;
    afe_sys_params.serdesRxLanePolarity[2] = 0;
    afe_sys_params.serdesRxLanePolarity[3] = 0;

    afe_sys_params.serdesManualCTLEEn = 1;

    afe_sys_params.serdesManualCTLE[0] = 6;
    afe_sys_params.serdesManualCTLE[1] = 6;
    afe_sys_params.serdesManualCTLE[2] = 6;
    afe_sys_params.serdesManualCTLE[3] = 6;


    /* =====================================================
     * ADC JESD TX Related Parameters
     * ===================================================== */

    afe_sys_params.jesdTxSystemMode = 4;
    afe_sys_params.jesdTxProtocol = 0;

    afe_sys_params.LMFSHdRx_L[0] = 4;
    afe_sys_params.LMFSHdRx_L[1] = 4;

    afe_sys_params.LMFSHdRx_M[0] = 8;
    afe_sys_params.LMFSHdRx_M[1] = 8;

    afe_sys_params.LMFSHdRx_F[0] = 4;
    afe_sys_params.LMFSHdRx_F[1] = 4;

    afe_sys_params.LMFSHdRx_S[0] = 1;
    afe_sys_params.LMFSHdRx_S[1] = 1;

    afe_sys_params.LMFSHdRx_Hd[0] = 0;
    afe_sys_params.LMFSHdRx_Hd[1] = 0;

    afe_sys_params.LMFSHdRx_Misc[0] = 0;
    afe_sys_params.LMFSHdRx_Misc[1] = 0;

    afe_sys_params.LMFSHdFb_L[0] = 4;
    afe_sys_params.LMFSHdFb_L[1] = 4;

    afe_sys_params.LMFSHdFb_M[0] = 4;
    afe_sys_params.LMFSHdFb_M[1] = 4;

    afe_sys_params.LMFSHdFb_F[0] = 4;
    afe_sys_params.LMFSHdFb_F[1] = 4;

    afe_sys_params.LMFSHdFb_S[0] = 2;
    afe_sys_params.LMFSHdFb_S[1] = 2;

    afe_sys_params.LMFSHdFb_Hd[0] = 0;
    afe_sys_params.LMFSHdFb_Hd[1] = 0;

    afe_sys_params.LMFSHdFb_Misc[0] = 0;
    afe_sys_params.LMFSHdFb_Misc[1] = 0;

    afe_sys_params.jesdTxLaneMux[0] = 0;
    afe_sys_params.jesdTxLaneMux[1] = 1;
    afe_sys_params.jesdTxLaneMux[2] = 2;
    afe_sys_params.jesdTxLaneMux[3] = 3;

    afe_sys_params.rxJesdTxScr[0] = 1;
    afe_sys_params.rxJesdTxScr[1] = 1;

    afe_sys_params.fbJesdTxScr[0] = 1;
    afe_sys_params.fbJesdTxScr[1] = 1;

    afe_sys_params.rxJesdTxK[0] = 16;
    afe_sys_params.rxJesdTxK[1] = 16;

    afe_sys_params.fbJesdTxK[0] = 16;
    afe_sys_params.fbJesdTxK[1] = 16;

    afe_sys_params.rxJesdTxSyncMux[0] = 0;
    afe_sys_params.rxJesdTxSyncMux[1] = 0;

    afe_sys_params.fbJesdTxSyncMux[0] = 0;
    afe_sys_params.fbJesdTxSyncMux[1] = 0;

    afe_sys_params.setIlaParams = 1;

    afe_sys_params.rxJesdTxIlaM[0] = 8;
    afe_sys_params.rxJesdTxIlaM[1] = 8;

    afe_sys_params.fbJesdTxIlaM[0] = 2;
    afe_sys_params.fbJesdTxIlaM[1] = 2;

    afe_sys_params.rxJesdTxIlaL[0] = 4;
    afe_sys_params.rxJesdTxIlaL[1] = 4;

    afe_sys_params.fbJesdTxIlaL[0] = 2;
    afe_sys_params.fbJesdTxIlaL[1] = 2;

    afe_sys_params.jesdTxIlaLid[0] = 0;
    afe_sys_params.jesdTxIlaLid[1] = 1;
    afe_sys_params.jesdTxIlaLid[2] = 2;
    afe_sys_params.jesdTxIlaLid[3] = 3;

    afe_sys_params.fbDataMux[0] = 0;
    afe_sys_params.fbDataMux[1] = 1;

    afe_sys_params.rxDataMux[0] = 0;
    afe_sys_params.rxDataMux[1] = 1;
    afe_sys_params.rxDataMux[2] = 2;
    afe_sys_params.rxDataMux[3] = 3;

    afe_sys_params.jesdSendZeroesInTddOff = 1;


    /* =====================================================
     * DAC JESD RX Related Parameters
     * ===================================================== */

    afe_sys_params.jesdRxProtocol = 0;

    afe_sys_params.LMFSHdTx_L[0] = 4;
    afe_sys_params.LMFSHdTx_L[1] = 4;

    afe_sys_params.LMFSHdTx_M[0] = 8;
    afe_sys_params.LMFSHdTx_M[1] = 8;

    afe_sys_params.LMFSHdTx_F[0] = 4;
    afe_sys_params.LMFSHdTx_F[1] = 4;

    afe_sys_params.LMFSHdTx_S[0] = 1;
    afe_sys_params.LMFSHdTx_S[1] = 1;

    afe_sys_params.LMFSHdTx_Hd[0] = 0;
    afe_sys_params.LMFSHdTx_Hd[1] = 0;

    afe_sys_params.LMFSHdTx_Misc[0] = 0;
    afe_sys_params.LMFSHdTx_Misc[1] = 0;

    afe_sys_params.jesdRxLaneMux[0] = 0;
    afe_sys_params.jesdRxLaneMux[1] = 1;
    afe_sys_params.jesdRxLaneMux[2] = 2;
    afe_sys_params.jesdRxLaneMux[3] = 3;

    afe_sys_params.jesdRxRbd[0] = 3;
    afe_sys_params.jesdRxRbd[1] = 3;

    afe_sys_params.jesdRxScr[0] = 1;
    afe_sys_params.jesdRxScr[1] = 1;

    afe_sys_params.jesdRxK[0] = 16;
    afe_sys_params.jesdRxK[1] = 16;

    afe_sys_params.jesdRxSyncMux[0] = 0;
    afe_sys_params.jesdRxSyncMux[1] = 0;

    afe_sys_params.txDataMux[0] = 0;
    afe_sys_params.txDataMux[1] = 1;
    afe_sys_params.txDataMux[2] = 2;
    afe_sys_params.txDataMux[3] = 3;


    /* =====================================================
     * Digital Chain Related Parameters
     * ===================================================== */

    afe_sys_params.ddcFactorRx[0] = 8;
    afe_sys_params.ddcFactorRx[1] = 8;

    afe_sys_params.ddcFactorFb[0] = 4;
    afe_sys_params.ddcFactorFb[1] = 4;

    afe_sys_params.ddcFactorDpdFb[0] = 4;
    afe_sys_params.ddcFactorDpdFb[1] = 4;

    afe_sys_params.fbNco[0][0] = 3550000;
    afe_sys_params.fbNco[0][1] = 1800000;
    afe_sys_params.fbNco[1][0] = 3550000;
    afe_sys_params.fbNco[1][1] = 2100000;

    afe_sys_params.ducFactorTx[0] = 8;
    afe_sys_params.ducFactorTx[1] = 8;

    afe_sys_params.ducFactorDpdTx[0] = 4;
    afe_sys_params.ducFactorDpdTx[1] = 4;

    afe_sys_params.txLowIfModeEn = 0;
    afe_sys_params.rxLowIfModeEn = 0;
    afe_sys_params.fbLowIfModeEn = 0;

    for (index = 0; index < 4; index++)
    {
        for (index2 = 0; index2 < 2; index2++)
        {
            afe_sys_params.txLowIfNco[index][index2] = 0;
            afe_sys_params.rxLowIfNco[index][index2] = 0;
        }
    }

    for (index = 0; index < 2; index++)
    {
        for (index2 = 0; index2 < 2; index2++)
        {
            afe_sys_params.fbLowIfNco[index][index2] = 0;
        }
    }

    afe_sys_params.setTxLoFbNcoFreqForTxCalib = 0;

    afe_sys_params.txFbMuxConnectionMode = 1;
    afe_sys_params.txFbMuxControlMode = 0;

    afe_sys_params.txFbMuxChannelMap[0] = 0;
    afe_sys_params.txFbMuxChannelMap[1] = 1;
    afe_sys_params.txFbMuxChannelMap[2] = 2;
    afe_sys_params.txFbMuxChannelMap[3] = 3;


    /* =====================================================
     * Factory Calibration Parameters
     * ===================================================== */

    afe_sys_params.enableRxDsaFactoryCal = 0;
    afe_sys_params.enableTxDsaFactoryCal = 0;

    afe_sys_params.enableTxIqmcLolPowerUpCorr = 0;
    afe_sys_params.enableRxIqmcLolPowerUpCorr = 0;

    afe_sys_params.txDsaCalibMode = 0;
    afe_sys_params.rxDsaCalibMode = 0;


    /* =====================================================
     * Tracking Calibration Parameters
     * ===================================================== */

    afe_sys_params.enableTxIqmcLolTrackingCorr = 1;
    afe_sys_params.enableRxIqmcLolTrackingCorr = 1;

    afe_sys_params.enableTxIqmcLolHostUpdateMode = 0;

    afe_sys_params.txIqmcExternalDelayValue[0] = 1037;
    afe_sys_params.txIqmcExternalDelayValue[1] = 1037;
    afe_sys_params.txIqmcExternalDelayValue[2] = 0;
    afe_sys_params.txIqmcExternalDelayValue[3] = 0;

    afe_sys_params.txIqmcFullBandEstimation = 0;

    afe_sys_params.enableTxSigGen = 0;
    afe_sys_params.enableReliabilityDetector = 1;


    /* =====================================================
     * DSA Related Parameters
     * ===================================================== */

    afe_sys_params.txDsaUpdateMode = 0;
    afe_sys_params.txDsaGainStepDelay = 5;

    afe_sys_params.defaultRxDsa[0] = 0;
    afe_sys_params.defaultRxDsa[1] = 0;
    afe_sys_params.defaultRxDsa[2] = 0;
    afe_sys_params.defaultRxDsa[3] = 0;

    afe_sys_params.defaultTxAnaDigDsa[0] = 21;
    afe_sys_params.defaultTxAnaDigDsa[1] = 14;
    afe_sys_params.defaultTxAnaDigDsa[2] = 312;
    afe_sys_params.defaultTxAnaDigDsa[3] = 312;

    afe_sys_params.defaultFbDsa[0] = 0;
    afe_sys_params.defaultFbDsa[1] = 0;

    afe_sys_params.fbDsaPerTxEn = 0;

    afe_sys_params.fbDsaPerTx[0] = 0;
    afe_sys_params.fbDsaPerTx[1] = 0;
    afe_sys_params.fbDsaPerTx[2] = 0;
    afe_sys_params.fbDsaPerTx[3] = 0;


    /* =====================================================
     * Alarm / Calibration / Misc Parameters
     * ===================================================== */

    for (index = 0; index < 6; index++)
        afe_sys_params.intPinsParams[index] = 0xfc;

    afe_sys_params.enableRxCalibTddMode = 0;
    afe_sys_params.enableTxCalibTddMode = 0;

    afe_sys_params.fbNcoSelPerTx[0] = 0;
    afe_sys_params.fbNcoSelPerTx[1] = 0;
    afe_sys_params.fbNcoSelPerTx[2] = 0;
    afe_sys_params.fbNcoSelPerTx[3] = 0;
    afe_sys_params.fbNcoSelPerTx[4] = 0;

    afe_sys_params.dacJesdAlarmToPapMuxMode = 1;

    afe_sys_params.doSteadyStateTriggerSeparately = 1;

    afe_sys_params.fbToJesdEnable = 3;

    afe_sys_params.rxGainSwapEn = 3;
    afe_sys_params.txGainSwapEn = 3;

    for (index = 0; index < 32; index++)
        afe_sys_params.reserved[index] = 0;


    /* =====================================================
     * Channel Remap
     * ===================================================== */

    for (index = 0; index < 4; index++)
    {
        afe_rx_channel_remap[index] = index;
        afe_tx_channel_remap[index] = index;
    }

    afe_fb_channel_remap[0] = 0;
    afe_fb_channel_remap[1] = 1;

    return AFE_RET_OK;
}

/* =========================================================
 * FUNCTION: afe_glbVarDpdWrite
 *
 * DESCRIPTION:
 *     Linux port of TI glbVarDpdWrite().
 *
 *     Internal Global Variable Update for DPD parameters.
 *
 *     The function:
 *       1. Selects Macro page.
 *       2. Selects Macro Memory page.
 *       3. Writes writeVal[] into Macro Memory starting at 0x20.
 *       4. Builds the Global Variable Update DPD operand list.
 *       5. Executes the GLOBAL_VAR_UPDATE_DPD macro.
 *
 *     TI source:
 *       glbVarDpdWrite()
 *
 * PARAMETERS:
 *     varStructIdx    - Structure index.
 *     varStructOffset - Offset inside structure.
 *     numbytes        - Byte width of field: 1, 2 or 4.
 *     burst           - 0: single
 *                       1: same value burst
 *                       2: multiple values
 *     numReadWrite    - Number of fields.
 *     inc             - Increment in bytes.
 *     writeVal        - Value or array of values.
 *
 * RETURN:
 *     AFE_RET_OK   - Success.
 *     AFE_RET_FAIL - Failure.
 * ========================================================= */
static int afe_glbVarDpdWrite(uint32_t varStructIdx,
                        uint32_t varStructOffset,
                        uint8_t numbytes,
                        uint8_t burst,
                        uint16_t numReadWrite,
                        uint16_t inc,
                        const uint32_t *writeVal)
{
    uint8_t byteList[32];
    uint8_t memByteList[1024];

    uint8_t numOfOperands = 0;
    uint16_t memByteListLen = 0;

    uint16_t iter;
    uint8_t iter2;

    const uint8_t readWrite = 0;

    if (writeVal == NULL)
        return AFE_RET_FAIL;

    if (numbytes == 0 || numbytes > 4)
        return AFE_RET_FAIL;

    if (numReadWrite == 0)
        return AFE_RET_FAIL;

    /*
     * TI:
     *
     * afeSpiWriteWrapper(
     *     AFE77D_PAGE_ADDR_MACRO,
     *     AFE77D_PAGE_SELMASK_MACRO,
     *     0,
     *     7);
     */
    if (afeSpiWriteWrapper(AFE77D_PAGE_ADDR_MACRO,
                           AFE77D_PAGE_SELMASK_MACRO,
                           0,
                           7) != AFE_RET_OK)
        return AFE_RET_FAIL;

    /*
     * TI:
     * write 0x146 = 0
     * only bits [5:0] are involved in the wrapper call.
     */
    if (afeSpiWriteWrapper(0x146,
                           0x00,
                           0,
                           5) != AFE_RET_OK)
        return AFE_RET_FAIL;

    /*
     * Exit Macro page.
     */
    if (afeSpiWriteWrapper(AFE77D_PAGE_ADDR_MACRO,
                           0x00,
                           0,
                           7) != AFE_RET_OK)
        return AFE_RET_FAIL;

    /*
     * Select Macro Memory page.
     */
    if (afeSpiWriteWrapper(AFE77D_PAGE_ADDR_MACRO_MEMORY,
                           AFE77D_PAGE_SELMASK_MACRO_MEMORY,
                           0,
                           7) != AFE_RET_OK)
        return AFE_RET_FAIL;

    /*
     * Populate Macro Memory.
     *
     * TI stores each value little-endian:
     *
     *   byte 0 = bits [7:0]
     *   byte 1 = bits [15:8]
     *   byte 2 = bits [23:16]
     *   byte 3 = bits [31:24]
     *
     * Memory starts at address 0x20.
     */
    for (iter = 0; iter < numReadWrite; iter++)
    {
        for (iter2 = 0; iter2 < numbytes; iter2++)
        {
            memByteList[memByteListLen] =
                (uint8_t)((writeVal[iter] >> (8U * iter2)) & 0xFFU);

            memByteListLen++;
        }

        /*
         * TI flushes when:
         *
         *   1. Last value is reached
         *   2. Memory buffer reaches 1024 bytes
         */
        if ((iter == (uint16_t)(numReadWrite - 1)) ||
            ((memByteListLen + numbytes) >= 1024))
        {
            if (afeSpiBurstWriteWrapper(0x20,
                                        memByteList,
                                        memByteListLen) != AFE_RET_OK)
                return AFE_RET_FAIL;

            memByteListLen = 0;
        }
    }

    /*
     * Exit Macro Memory page.
     */
    if (afeSpiWriteWrapper(AFE77D_PAGE_ADDR_MACRO_MEMORY,
                           0x00,
                           0,
                           7) != AFE_RET_OK)
        return AFE_RET_FAIL;

    /*
     * Build GLOBAL_VAR_UPDATE_DPD operands.
     *
     * Operand 0:
     *     0x01
     */
    byteList[numOfOperands++] = 0x01;

    /*
     * varStructIdx - little endian
     */
    byteList[numOfOperands++] =
        (uint8_t)(varStructIdx & 0xFFU);

    byteList[numOfOperands++] =
        (uint8_t)((varStructIdx >> 8) & 0xFFU);

    /*
     * varStructOffset - little endian
     */
    byteList[numOfOperands++] =
        (uint8_t)(varStructOffset & 0xFFU);

    byteList[numOfOperands++] =
        (uint8_t)((varStructOffset >> 8) & 0xFFU);

    /*
     * Data width / read-write field.
     *
     * TI:
     *
     * (readWrite * 3) + (numbytes >> 1)
     *
     * readWrite = 0 for write.
     */
    byteList[numOfOperands++] =
        (uint8_t)((readWrite * 3U) + (numbytes >> 1));

    /*
     * Burst mode.
     */
    byteList[numOfOperands++] = burst;

    /*
     * Number of fields - little endian.
     */
    byteList[numOfOperands++] =
        (uint8_t)(numReadWrite & 0xFFU);

    byteList[numOfOperands++] =
        (uint8_t)((numReadWrite >> 8) & 0xFFU);

    /*
     * Increment - little endian.
     */
    byteList[numOfOperands++] =
        (uint8_t)(inc & 0xFFU);

    byteList[numOfOperands++] =
        (uint8_t)((inc >> 8) & 0xFFU);

    /*
     * Execute TI GLOBAL_VAR_UPDATE_DPD macro.
     */
    if (afe_execute_macro(byteList,
                          numOfOperands,
                          AFE77D_MACRO_OPCODE_GLOBAL_VAR_UPDATE_DPD)
            != AFE_RET_OK)
        return AFE_RET_FAIL;

    return AFE_RET_OK;
}

/* =========================================================
 * FUNCTION: afe_spi_burst_read
 *
 * DESCRIPTION:
 *     Read multiple consecutive AFE registers using one
 *     continuous SPI transaction.
 *
 *     This function uses the existing Linux SPI transfer API.
 *
 * PARAMETERS:
 *     addr - First AFE register address.
 *     data - Buffer for received data.
 *     len  - Number of bytes to read.
 *
 * RETURN:
 *     AFE_RET_OK   - Transfer successful.
 *     AFE_RET_FAIL - Invalid parameter or SPI error.
 * ========================================================= */
static int afe_spi_burst_read(uint16_t addr,
                              uint8_t *data,
                              uint16_t len)
{
    uint8_t tx[2 + 0x400];
    uint8_t rx[2 + 0x400];

    if (data == NULL || len == 0 || len > 0x400)
        return AFE_RET_FAIL;

    if (spi_fd < 0)
        return AFE_RET_FAIL;

    /*
     * AFE SPI READ command.
     *
     * Same address framing as afe_spi_read():
     *
     * TX[0] = address[15:8] | READ bit
     * TX[1] = address[7:0]
     * TX[2...] = dummy bytes
     *
     * RX[2...] = returned data
     */
    tx[0] = (uint8_t)((addr >> 8) | 0x80U);
    tx[1] = (uint8_t)(addr & 0xFFU);

    memset(&tx[2], 0, len);
    memset(rx, 0, sizeof(rx));

    if (afe_spi_transfer(tx, rx, (uint32_t)(len + 2U)) != AFE_RET_OK)
        return AFE_RET_FAIL;

    memcpy(data, &rx[2], len);

    return AFE_RET_OK;
}


/* =========================================================
 * FUNCTION: afeSpiBurstReadWrapper
 *
 * DESCRIPTION:
 *     Linux implementation of the TI
 *     afeSpiBurstReadWrapper().
 *
 *     This wrapper reuses the existing Linux SPI API
 *     afe_spi_transfer() through afe_spi_burst_read().
 *
 * PARAMETERS:
 *     address  - First AFE register address.
 *     numBytes - Number of bytes to read.
 *     data     - Buffer for received data.
 *
 * RETURN:
 *     AFE_RET_OK   - Burst read successful.
 *     AFE_RET_FAIL - Burst read failed.
 * ========================================================= */
static int afeSpiBurstReadWrapper(uint16_t address,
                           uint16_t numBytes,
                           uint8_t *data)
{
    if (data == NULL || numBytes == 0)
        return AFE_RET_FAIL;

    if (numBytes > 0x400)
        return AFE_RET_FAIL;

    return afe_spi_burst_read(address, data, numBytes);
}

/*
 * Internal Global Variable DPD Read.
 *
 * This is the Linux port of TI glbVarDpdRead().
 *
 * TI flow:
 *
 * 1. Build Global Variable Read macro operands
 * 2. Execute AFE77D_MACRO_OPCODE_GLOBAL_VAR_UPDATE_DPD
 * 3. Select Macro memory page
 * 4. Read returned data from Macro memory (0x20)
 * 5. Convert little-endian bytes to uint32_t values
 * 6. Restore Macro memory page
 */
int afe_glbVarDpdRead(uint32_t varStructIdx,
                      uint32_t varStructOffset,
                      uint8_t numbytes,
                      uint8_t burst,
                      uint16_t numReadWrite,
                      uint16_t inc,
                      uint32_t *readVal)
{
    uint8_t errorStatus = 0;

    uint8_t byteList[32];
    uint8_t memByteList[1024];

    uint8_t numOfOperands = 0;

    uint16_t memByteListLen = 0;
    uint16_t iter;
    uint16_t iter2;

    uint8_t readWrite = 1;

    uint32_t tempVal = 0;

    /*
     * TI:
     *
     * AFE77D_PARAMS_VALID(numbytes <= 4);
     */
    if (numbytes > 4)
    {
        fprintf(stderr,
                "AFE: glbVarDpdRead: invalid numbytes=%u\n",
                numbytes);

        return AFE_RET_FAIL;
    }

    if (readVal == NULL)
    {
        fprintf(stderr,
                "AFE: glbVarDpdRead: readVal is NULL\n");

        return AFE_RET_FAIL;
    }

    /*
     * =========================================================
     * Build Macro Operand List
     * =========================================================
     *
     * TI:
     *
     * byteList[0]  = 0x1
     * byteList[1]  = varStructIdx LSB
     * byteList[2]  = varStructIdx MSB
     * byteList[3]  = varStructOffset LSB
     * byteList[4]  = varStructOffset MSB
     * byteList[5]  = (readWrite * 3) + (numbytes >> 1)
     * byteList[6]  = burst
     * byteList[7]  = numReadWrite LSB
     * byteList[8]  = numReadWrite MSB
     * byteList[9]  = inc LSB
     * byteList[10] = inc MSB
     */
    byteList[numOfOperands++] = 0x01;

    byteList[numOfOperands++] =
        (uint8_t)(varStructIdx & 0xFF);

    byteList[numOfOperands++] =
        (uint8_t)((varStructIdx >> 8) & 0xFF);

    byteList[numOfOperands++] =
        (uint8_t)(varStructOffset & 0xFF);

    byteList[numOfOperands++] =
        (uint8_t)((varStructOffset >> 8) & 0xFF);

    byteList[numOfOperands++] =
        (uint8_t)((readWrite * 3) + (numbytes >> 1));

    byteList[numOfOperands++] = burst;

    byteList[numOfOperands++] =
        (uint8_t)(numReadWrite & 0xFF);

    byteList[numOfOperands++] =
        (uint8_t)((numReadWrite >> 8) & 0xFF);

    byteList[numOfOperands++] =
        (uint8_t)(inc & 0xFF);

    byteList[numOfOperands++] =
        (uint8_t)((inc >> 8) & 0xFF);

    /*
     * =========================================================
     * Execute Global Variable DPD Read Macro
     * =========================================================
     */
    if (afe_execute_macro(
            byteList,
            numOfOperands,
            AFE77D_MACRO_OPCODE_GLOBAL_VAR_UPDATE_DPD)
        != AFE_RET_OK)
    {
        errorStatus = 1;
    }

    /*
     * =========================================================
     * Select Macro Memory
     * =========================================================
     *
     * Same sequence as TI source.
     */
    if (!errorStatus &&
        afeSpiWriteWrapper(
            AFE77D_PAGE_ADDR_MACRO,
            AFE77D_PAGE_SELMASK_MACRO,
            0,
            7) != AFE_RET_OK)
    {
        errorStatus = 1;
    }

    if (!errorStatus &&
        afeSpiWriteWrapper(
            0x146,
            0x00,
            0,
            5) != AFE_RET_OK)
    {
        errorStatus = 1;
    }

    if (!errorStatus &&
        afeSpiWriteWrapper(
            AFE77D_PAGE_ADDR_MACRO,
            0x00,
            0,
            7) != AFE_RET_OK)
    {
        errorStatus = 1;
    }

    if (!errorStatus &&
        afeSpiWriteWrapper(
            AFE77D_PAGE_ADDR_MACRO_MEMORY,
            AFE77D_PAGE_SELMASK_MACRO_MEMORY,
            0,
            7) != AFE_RET_OK)
    {
        errorStatus = 1;
    }

    /*
     * =========================================================
     * Read Result From Macro Memory
     * =========================================================
     *
     * TI:
     *
     * memByteListLen = numReadWrite * numbytes;
     *
     * If > 1024, limit to 1024.
     */
    if (!errorStatus)
    {
        memByteListLen =
            (uint16_t)(numReadWrite * numbytes);

        if (memByteListLen > 1024)
        {
            memByteListLen = 1024;
        }

        if (afeSpiBurstReadWrapper(
                0x20,
                memByteListLen,
                memByteList)
            != AFE_RET_OK)
        {
            errorStatus = 1;
        }
    }

    /*
     * =========================================================
     * Convert Returned Bytes To uint32_t
     * =========================================================
     *
     * TI uses little-endian format:
     *
     * byte[0] -> bits 7:0
     * byte[1] -> bits 15:8
     * byte[2] -> bits 23:16
     * byte[3] -> bits 31:24
     */
    if (!errorStatus)
    {
        for (iter = 0;
             iter < numReadWrite;
             iter++)
        {
            tempVal = 0;

            for (iter2 = 0;
                 iter2 < numbytes;
                 iter2++)
            {
                tempVal +=
                    ((uint32_t)memByteList[
                        (iter * numbytes) + iter2]
                     << (8 * iter2));
            }

            readVal[iter] = tempVal;
        }
    }

    /*
     * =========================================================
     * Restore Macro Memory Page
     * =========================================================
     */
    if (afeSpiWriteWrapper(
            AFE77D_PAGE_ADDR_MACRO_MEMORY,
            0x00,
            0,
            7) != AFE_RET_OK)
    {
        errorStatus = 1;
    }

    if (errorStatus)
        return AFE_RET_FAIL;

    return AFE_RET_OK;
}

/*
 * Set generic DPD parameter.
 *
 * TI call flow for paramType == 0:
 *
 * setDpdParamsGeneric()
 *      |
 *      +--> glbVarDpdWrite()
 *
 * Linux:
 *
 * afe_set_dpd_params_generic()
 *      |
 *      +--> afe_glbVarDpdWrite()
 */
int afe_set_dpd_params_generic(uint32_t paramIdFull,
                               const uint32_t *valArray,
                               uint32_t numValues)
{
    uint8_t errorStatus = 0;

    uint8_t paramType;
    uint32_t paramGrpInd;
    uint32_t paramId;

    if (valArray == NULL)
    {
        fprintf(stderr,
                "AFE: setDpdParamsGeneric: valArray == NULL\n");

        return AFE_RET_FAIL;
    }

    /*
     * Same bit extraction as TI.
     */
    paramType =
        (uint8_t)((paramIdFull >> 24) & 0xFF);

    paramGrpInd =
        (paramIdFull >> 8) & 0xFFFF;

    paramId =
        paramIdFull & 0xFF;

    /*
     * =========================================================
     * paramType == 0
     *
     * Global Variable Write
     * =========================================================
     */
    if (paramType == 0)
    {
        const afe77D_GlbVarInfo_t *currParamInfo;

        uint32_t varStructIdx;
        uint32_t varStructOffset;

        uint8_t numbytes;
        uint16_t numReadWrite;
        uint16_t inc;

        /*
         * Same validation as TI.
         */
        if (paramGrpInd >=
            AFE77D_NUM_PARAM_GRPS_GLB_WRITE)
        {
            fprintf(stderr,
                    "AFE: setDpdParamsGeneric: "
                    "invalid global param group %u\n",
                    paramGrpInd);

            return AFE_RET_FAIL;
        }

        if (paramId >=
            afe77D_glbParams_perGrpSizes[paramGrpInd])
        {
            fprintf(stderr,
                    "AFE: setDpdParamsGeneric: "
                    "invalid param id %u in group %u\n",
                    paramId,
                    paramGrpInd);

            return AFE_RET_FAIL;
        }

        /*
         * Get parameter information from TI table.
         */
        currParamInfo =
            &afe77D_glbParams_perGrpPtrs[paramGrpInd][paramId];

        varStructIdx =
            currParamInfo->Idx;

        varStructOffset =
            currParamInfo->Offset;

        numbytes =
            currParamInfo->numbytes;

        numReadWrite =
            currParamInfo->numReadWrite;

        inc =
            currParamInfo->inc;

        /*
         * TI:
         *
         * numValues == currParamInfo->numReadWrite
         */
        if (numValues != numReadWrite)
        {
            fprintf(stderr,
                    "AFE: setDpdParamsGeneric: "
                    "numValues=%u, expected=%u\n",
                    numValues,
                    numReadWrite);

            return AFE_RET_FAIL;
        }

        /*
         * =====================================================
         * IMPORTANT:
         *
         * This is the exact Linux equivalent of:
         *
         * glbVarDpdWrite(
         *     afeInst,
         *     varStructIdx,
         *     varStructOffset,
         *     numbytes,
         *     2,
         *     numReadWrite,
         *     inc,
         *     valArray);
         * =====================================================
         */
        if (afe_glbVarDpdWrite(
                varStructIdx,
                varStructOffset,
                numbytes,
                2,
                numReadWrite,
                inc,
                valArray) != AFE_RET_OK)
        {
            errorStatus = 1;
        }
    }
    else if (paramType == 1)
    {
        const afe77D_MacroCallInfo_t *currParamInfo;

        uint8_t mainOpcode;
        uint8_t subOpcode;
        uint8_t numReadWriteReg;
        uint16_t numReadWriteMem;

        /*
        * Validate Macro Call group.
        */
        if (paramGrpInd >=
            AFE77D_NUM_PARAM_GRPS_MACRO_CALL)
        {
            fprintf(stderr,
                    "AFE: setDpdParamsGeneric: "
                    "invalid macro param group %u\n",
                    paramGrpInd);

            return AFE_RET_FAIL;
        }

        /*
        * Validate Macro Call parameter ID.
        */
        if (paramId >=
            afe77D_macroParams_perGrpSizes[paramGrpInd])
        {
            fprintf(stderr,
                    "AFE: setDpdParamsGeneric: "
                    "invalid macro param id %u in group %u\n",
                    paramId,
                    paramGrpInd);

            return AFE_RET_FAIL;
        }

        /*
        * Get Macro Call information.
        */
        currParamInfo =
            &afe77D_macroParams_perGrpPtrs[
                paramGrpInd][paramId];

        /*
        * TI:
        *
        * numValues =
        *     numReadWriteReg +
        *     numReadWriteMem
        */
        if (numValues !=
            ((uint32_t)currParamInfo->numReadWriteReg +
            (uint32_t)currParamInfo->numReadWriteMem))
        {
            fprintf(stderr,
                    "AFE: setDpdParamsGeneric: "
                    "numValues=%u, expected=%u\n",
                    numValues,
                    (uint32_t)currParamInfo->numReadWriteReg +
                    (uint32_t)currParamInfo->numReadWriteMem);

            return AFE_RET_FAIL;
        }

        /*
        * Parameters from TI Macro Call table.
        */
        mainOpcode =
            currParamInfo->mainOpcode;

        subOpcode =
            currParamInfo->subOpcode;

        numReadWriteReg =
            currParamInfo->numReadWriteReg;

        numReadWriteMem =
            currParamInfo->numReadWriteMem;

        /*
        * =========================================================
        * Populate operand memory
        * =========================================================
        */
        if (numReadWriteMem != 0)
        {
            uint32_t *valArrayMem =
                (uint32_t *)&valArray[numReadWriteReg];

            uint16_t loopInd;
            uint8_t byteInd;

            /*
            * Select macro page.
            */
            if (afeSpiWriteWrapper(
                    AFE77D_PAGE_ADDR_MACRO,
                    AFE77D_PAGE_SELMASK_MACRO,
                    0,
                    7) != AFE_RET_OK)
            {
                errorStatus = 1;
            }

            /*
            * TI: register 0x146.
            */
            if (!errorStatus &&
                afeSpiWriteWrapper(
                    0x146,
                    0x00,
                    0,
                    5) != AFE_RET_OK)
            {
                errorStatus = 1;
            }

            /*
            * Select macro page 0.
            */
            if (!errorStatus &&
                afeSpiWriteWrapper(
                    AFE77D_PAGE_ADDR_MACRO,
                    0x00,
                    0,
                    7) != AFE_RET_OK)
            {
                errorStatus = 1;
            }

            /*
            * Select macro memory.
            */
            if (!errorStatus &&
                afeSpiWriteWrapper(
                    AFE77D_PAGE_ADDR_MACRO_MEMORY,
                    AFE77D_PAGE_SELMASK_MACRO_MEMORY,
                    0,
                    7) != AFE_RET_OK)
            {
                errorStatus = 1;
            }

            /*
            * Write memory operands.
            *
            * TI writes each uint32_t as 4 bytes,
            * little-endian, starting at address 0x20.
            */
            for (loopInd = 0;
                !errorStatus &&
                loopInd < numReadWriteMem;
                loopInd++)
            {
                for (byteInd = 0;
                    byteInd < 4;
                    byteInd++)
                {
                    uint8_t spiWriteData;

                    spiWriteData =
                        (uint8_t)(
                            (valArrayMem[loopInd] >>
                            (8 * byteInd)) & 0xFF);

                    if (afeSpiWriteWrapper(
                            0x20 + 4 * loopInd,
                            spiWriteData,
                            0,
                            7) != AFE_RET_OK)
                    {
                        errorStatus = 1;
                        break;
                    }
                }
            }

            /*
            * Return macro memory page to 0.
            */
            if (!errorStatus &&
                afeSpiWriteWrapper(
                    AFE77D_PAGE_ADDR_MACRO_MEMORY,
                    0x00,
                    0,
                    7) != AFE_RET_OK)
            {
                errorStatus = 1;
            }
        }

        /*
        * =========================================================
        * Populate operand register byte list
        * =========================================================
        *
        * TI:
        *
        * numOfOperands = 4 * numReadWriteReg + 1
        */
        if (!errorStatus)
        {
            uint8_t numOfOperands =
                (uint8_t)(4 * numReadWriteReg + 1);

            uint8_t byteList[4 * 2 + 1];

            uint8_t loopInd;
            uint8_t byteInd;

            /*
            * Current TI Macro Call table has
            * numReadWriteReg <= 2.
            */
            if (numOfOperands > sizeof(byteList))
            {
                fprintf(stderr,
                        "AFE: setDpdParamsGeneric: "
                        "Macro operand list too large\n");

                return AFE_RET_FAIL;
            }

            byteList[0] = subOpcode;

            for (loopInd = 0;
                loopInd < numReadWriteReg;
                loopInd++)
            {
                for (byteInd = 0;
                    byteInd < 4;
                    byteInd++)
                {
                    byteList[
                        4 * loopInd + byteInd + 1
                    ] =
                        (uint8_t)(
                            (valArray[loopInd] >>
                            (8 * byteInd)) & 0xFF);
                }
            }

            /*
            * =====================================================
            * Execute Macro
            *
            * TI:
            *
            * executeMacro(
            *     afeInst,
            *     byteList,
            *     numOfOperands,
            *     mainOpcode);
            * =====================================================
            */
            if (afe_execute_macro(
                    byteList,
                    numOfOperands,
                    mainOpcode) != AFE_RET_OK)
            {
                errorStatus = 1;
            }
        }
    }
    else
    {
        fprintf(stderr,
                "AFE: setDpdParamsGeneric: "
                "unsupported paramType=%u\n",
                paramType);

        return AFE_RET_UNSUPPORTED;
    }

    if (errorStatus)
        return AFE_RET_FAIL;

    return AFE_RET_OK;
}

/* =========================================================
 * FUNCTION: afe_dispatch_system_param
 *
 * DESCRIPTION:
 *     Dispatch a System Parameter command through the
 *     TI-compatible wrapperFunctionTable.
 *
 *     TI flow:
 *
 *         opcode 0x8xxx
 *              |
 *              +--> opcode & 0x0fff
 *              |
 *              +--> wrapperFunctionTable[index]
 *              |
 *              +--> wrap_set_xxx()
 *              |
 *              +--> afe_set_xxx()
 *              |
 *              +--> g_afeSysParams
 *
 * PARAMETERS:
 *     opcode       : System Parameter opcode
 *     numValBytes  : Number of value bytes
 *     numDimBytes  : Number of dimension bytes
 *     dim          : Dimension byte array
 *     val          : Value byte array
 *
 * RETURN:
 *     AFE_RET_OK
 *     AFE_RET_FAIL
 * ========================================================= */
static int afe_dispatch_system_param(uint16_t opcode,
                                     uint32_t numValBytes,
                                     uint32_t numDimBytes,
                                     const uint8_t *dim,
                                     const uint8_t *val)
{
    uint16_t paramIndex;
    int ret;

    if (dim == NULL || val == NULL)
        return AFE_RET_FAIL;

    paramIndex = opcode & 0x0FFFU;

    /*
     * Keep the TI parser dispatch flow:
     *
     *   0x8xxx -> System Parameter wrapperFunctionTable[]
     *   0x9xxx -> AGC Parameter agcWrapperFunctionTable[]
     *   0xAxxx -> PAP Parameter papWrapperFunctionTable[]
     *   0xBxxx -> DPD Parameter dpdWrapperFunctionTable[]
     *
     * The parser above has already unpacked dimension bytes and
     * value bytes exactly as the TI parser does.
     * Only the destination table depends on the opcode high nibble.
     */

    /* =========================================================
     * 0x8xxx : System Parameters
     * ========================================================= */
    if ((opcode & 0xF000U) == 0x8000U)
    {
        if (paramIndex >= AFE_NUM_PARAMS)
        {
            fprintf(stderr,
                    "AFE: unsupported System Parameter index=%u "
                    "opcode=0x%04X\n",
                    paramIndex,
                    opcode);
            return AFE_RET_UNSUPPORTED;
        }

        printf("AFE SYS PARAM: opcode=0x%04X index=%u "
               "valBytes=%u dimBytes=%u\n",
               opcode,
               paramIndex,
               numValBytes,
               numDimBytes);

        ret = wrapperFunctionTable[paramIndex](
                  (uint8_t *)dim,
                  (uint8_t *)val);
    }

    /* =========================================================
     * 0x9xxx : AGC Parameters
     * ========================================================= */
    else if ((opcode & 0xF000U) == 0x9000U)
    {
        if (paramIndex >= AFE77D_NUM_AGC_PARAMS)
        {
            fprintf(stderr,
                    "AFE: unsupported AGC Parameter index=%u "
                    "opcode=0x%04X\n",
                    paramIndex,
                    opcode);
            return AFE_RET_UNSUPPORTED;
        }

        printf("AFE AGC PARAM: opcode=0x%04X index=%u "
               "valBytes=%u dimBytes=%u\n",
               opcode,
               paramIndex,
               numValBytes,
               numDimBytes);

        ret = agcWrapperFunctionTable[paramIndex](
                  (uint8_t *)dim,
                  (uint8_t *)val);
    }

    /* =========================================================
     * 0xAxxx : PAP Parameters
     * ========================================================= */
    else if ((opcode & 0xF000U) == 0xA000U)
    {
        if (paramIndex >= AFE_PAP_NUM_PARAMS)
        {
            fprintf(stderr,
                    "AFE: unsupported PAP Parameter index=%u "
                    "opcode=0x%04X\n",
                    paramIndex,
                    opcode);
            return AFE_RET_UNSUPPORTED;
        }

        printf("AFE PAP PARAM: opcode=0x%04X index=%u "
               "valBytes=%u dimBytes=%u\n",
               opcode,
               paramIndex,
               numValBytes,
               numDimBytes);

        ret = papWrapperFunctionTable[paramIndex](
                  (uint8_t *)dim,
                  (uint8_t *)val);
    }

    /* =========================================================
     * 0xBxxx : DPD Parameters
     * ========================================================= */
    else if ((opcode & 0xF000U) == 0xB000U)
    {
        if (paramIndex >= AFE_DPD_NUM_PARAMS)
        {
            fprintf(stderr,
                    "AFE: unsupported DPD Parameter index=%u "
                    "opcode=0x%04X\n",
                    paramIndex,
                    opcode);
            return AFE_RET_UNSUPPORTED;
        }

        printf("AFE DPD PARAM: opcode=0x%04X index=%u "
               "valBytes=%u dimBytes=%u\n",
               opcode,
               paramIndex,
               numValBytes,
               numDimBytes);

        ret = dpdWrapperFunctionTable[paramIndex](
                  (uint8_t *)dim,
                  (uint8_t *)val);
    }

    /* =========================================================
     * Unsupported parameter group
     * ========================================================= */
    else
    {
        fprintf(stderr,
                "AFE: unsupported Parameter group opcode=0x%04X\n",
                opcode);
        return AFE_RET_UNSUPPORTED;
    }

    /* =========================================================
     * Check wrapper execution result
     * ========================================================= */
    if (ret != AFE_RET_OK)
    {
        fprintf(stderr,
                "AFE: Parameter failed: opcode=0x%04X index=%u ret=%d\n",
                opcode,
                paramIndex,
                ret);
        return ret;
    }

    return AFE_RET_OK;
}

/* =========================================================
 * FUNCTION: afe_spi_burst_write
 *
 * DESCRIPTION:
 *     Write multiple consecutive AFE registers using one
 *     continuous SPI transaction.
 *
 *     SPI frame:
 *         TX[0] = address[15:8] with WRITE bit
 *         TX[1] = address[7:0]
 *         TX[2] = data[0]
 *         TX[3] = data[1]
 *         ...
 *
 *     Chip Select remains active for the whole transaction.
 *
 * PARAMETERS:
 *     addr - First AFE register address.
 *     data - Pointer to data buffer.
 *     len  - Number of data bytes.
 *
 * RETURN:
 *     AFE_RET_OK   - Transfer successful.
 *     AFE_RET_FAIL - Invalid parameter or SPI error.
 * ========================================================= */
static int afe_spi_burst_write(uint16_t addr,
                                const uint8_t *data,
                                uint16_t len)
{
    uint8_t tx[2 + 0x400];
    uint8_t rx[2 + 0x400];

    if (data == NULL || len == 0 || len > 0x400)
        return AFE_RET_FAIL;

    if (spi_fd < 0)
        return AFE_RET_FAIL;

    /*
     * AFE SPI write command.
     *
     * Same address framing as afe_write_reg():
     * bit 15 is cleared for WRITE.
     */
    tx[0] = (uint8_t)((addr >> 8) & 0x7FU);
    tx[1] = (uint8_t)(addr & 0xFFU);

    memcpy(&tx[2], data, len);

    memset(rx, 0, sizeof(rx));

    return afe_spi_transfer(tx, rx, (uint32_t)(len + 2U));
}

/* =========================================================
 * FUNCTION: afeSpiBurstWriteWrapper
 *
 * DESCRIPTION:
 *     Linux implementation of the TI
 *     afeSpiBurstWriteWrapper().
 *
 *     Write a sequence of consecutive AFE registers using
 *     one continuous SPI transaction.
 *
 *     This function is called by the bring-up file parser
 *     for opcode 11 (Burst Write).
 *
 * PARAMETERS:
 *     address  - First AFE register address.
 *     data     - Buffer containing consecutive register data.
 *     numBytes - Number of bytes to write.
 *
 * RETURN:
 *     AFE_RET_OK   - Burst write successful.
 *     AFE_RET_FAIL - Burst write failed.
 * ========================================================= */
int afeSpiBurstWriteWrapper(uint16_t address,
                            const uint8_t *data,
                            uint16_t numBytes)
{
    if (data == NULL || numBytes == 0)
        return AFE_RET_FAIL;

    if (numBytes > 0x400)
        return AFE_RET_FAIL;

    printf("AFE BURST WRITE: addr=0x%04X, bytes=%u\n",
           address, numBytes);

    return afe_spi_burst_write(address, data, numBytes);
}

/*=========================================================
 * FUNCTION: afeDeviceBringup
 *
 * DESCRIPTION:
 *     Parse and execute AFE configuration commands from
 *     Latte/AFE hexadecimal configuration file.
 *
 *     The function supports:
 *       - Register Write
 *       - Register Read
 *       - Read Check
 *       - Poll
 *       - Wait
 *       - Step control
 *       - Macro execution
 *       - SYSREF
 *       - PLL SPI access
 *       - Burst Write
 *       - System Parameters
 *       - Initialize Configuration
 *       - Default Parameters
 *       - SerDes Poll
 *       - Generic Parameters
 *       - Write Section (0xFF00)
 *
 * PARAMETER:
 *     filePath              : AFE configuration file path
 *     breakAtPollFail       : Stop when Poll fails if non-zero
 *     breakAtReadCheckFail  : Stop when Read Check fails if non-zero
 *
 * RETURN:
 *     0  : Bring-up completed successfully
 *    -1  : Bring-up failed
 *=========================================================*/
int afeDeviceBringup(const char *filePath,
                     uint8_t breakAtPollFail,
                     uint8_t breakAtReadCheckFail)
{
    FILE *fp;
    char line[256];
    uint32_t val;
    unsigned long fileLineNo = 0;
    uint16_t opcode = 0;
    uint8_t inFunction = 0;
    uint8_t runStep = 1;
    uint8_t lsb = 0, msb = 7, data = 0;
    uint16_t address = 0;
    uint32_t delay = 0;
    uint32_t errorStatus = 0;
    uint32_t wordNumber;

    uint8_t byteList[0x400];
    uint32_t numBytes = 0, byteNo = 0, numBytesCurr = 0;

    uint8_t macroBytes[256];
    uint32_t numOperands = 0, operandNo = 0;
    uint8_t macroOpcode = 0;

    uint32_t wordList[1024];
    uint32_t genericParam_numValues = 0;
    uint32_t genericParam_paramId = 0;

    uint8_t sysDim[256];
    uint8_t sysVal[4096];
    uint32_t sysNumValBytes = 0, sysNumDimBytes = 0;
    uint32_t sysDimCount = 0, sysValCount = 0;

    int ret;

    if (filePath == NULL)
        return AFE_RET_FAIL;

    fp = fopen(filePath, "r");
    if (fp == NULL) {
        perror(filePath);
        return AFE_RET_FAIL;
    }

    if (spi_fd < 0 && afe_spi_init() != AFE_RET_OK) {
        fclose(fp);
        return AFE_RET_FAIL;
    }

    printf("\n========================================\n");
    printf("AFE DEVICE BRINGUP\n");
    printf("FILE: %s\n", filePath);
    printf("========================================\n");

    while (fgets(line, sizeof(line), fp) != NULL) {
        ++fileLineNo;
        if (!afe_parse_word(line, &val))
            continue;

        if (!inFunction) {
            opcode = (uint16_t)((val >> 16) & 0xffffU);
            wordNumber = 0;
        } else {
            ++wordNumber;
        }

        /* STEP command is special: bit 7 of step number controls execution. */
        if (opcode == 5) {
            uint8_t stepNo = (uint8_t)((val >> 8) & 0xffU);
            uint8_t subIdx = (uint8_t)(val & 0xffU);
            runStep = ((stepNo & 0x80U) == 0) ? 1U : 0U;
            printf("STEP: %u.%u -> %s\n", stepNo & 0x7fU, subIdx,
                   runStep ? "RUN" : "SKIP");
            inFunction = 0;
            continue;
        }

        if (opcode == 0) { /* Write */
            if (inFunction) {
                if (runStep) {
                    address = (uint16_t)(val & 0xffffU);
                    data = (uint8_t)((val >> 16) & 0xffU);
                    lsb = (uint8_t)((val >> 24) & 0x0fU);
                    msb = (uint8_t)((val >> 28) & 0x0fU);
                    ret = afeSpiWriteWrapper(address, data, lsb, msb);
                    if (ret != AFE_RET_OK) { errorStatus = 1; goto stop_on_error; }
                }
                inFunction = 0;
            } else {
                inFunction = 1;
            }
        }
        else if (opcode == 1) { /* Read */
            if (runStep) {
                uint8_t rd;
                address = (uint16_t)(val & 0xffffU);
                if (afeSpiReadWrapper(address, 0, 7, &rd) != AFE_RET_OK) {
                    errorStatus = 1; goto stop_on_error;
                }
                printf("READ: 0x%04X = 0x%02X\n", address, rd);
            }
            inFunction = 0;
        }
        else if (opcode == 2) { /* Read Check */
            if (inFunction) {
                if (runStep) {
                    uint8_t success = 1;
                    address = (uint16_t)(val & 0xffffU);
                    data = (uint8_t)((val >> 16) & 0xffU);
                    lsb = (uint8_t)((val >> 24) & 0x0fU);
                    msb = (uint8_t)((val >> 28) & 0x0fU);
                    ret = afeSpiCheckWrapper(address, lsb, msb, data, &success);
                    if (ret != AFE_RET_OK || success != 0) {
                        printf("READ CHECK FAILED: 0x%04X[%u:%u] expected=0x%02X\n",
                               address, lsb, msb, data);
                        errorStatus = 1;
                        if (breakAtReadCheckFail) goto stop_on_error;
                    } else {
                        printf("READ CHECK OK: 0x%04X[%u:%u] = 0x%02X\n",
                               address, lsb, msb, data);
                    }
                }
                inFunction = 0;
            } else {
                inFunction = 1;
            }
        }
        else if (opcode == 3) { /* Poll */
            if (inFunction) {
                if (runStep) {
                    uint8_t status = 1;
                    address = (uint16_t)(val & 0xffffU);
                    data = (uint8_t)((val >> 16) & 0xffU);
                    lsb = (uint8_t)((val >> 24) & 0x0fU);
                    msb = (uint8_t)((val >> 28) & 0x0fU);
                    ret = afeSpiPollWrapper(address, data, lsb, msb, &status);
                    if (ret != AFE_RET_OK || status != 0) {
                        printf("POLL FAILED: 0x%04X[%u:%u] expected=0x%02X\n",
                               address, lsb, msb, data);
                        errorStatus = 1;
                        if (breakAtPollFail) goto stop_on_error;
                    } else {
                        printf("POLL OK: 0x%04X[%u:%u] = 0x%02X\n",
                               address, lsb, msb, data);
                    }
                }
                inFunction = 0;
            } else {
                inFunction = 1;
            }
        }
        else if (opcode == 4) { /* Wait */
            if (runStep) {
                delay = val & 0xffffU;
                printf("WAIT: %u ms\n", delay);
                afeWaitMs(delay);
            }
            inFunction = 0;
        }
        else if (opcode == 6) { /* Macro Execute */
            if (!inFunction) {
                numOperands = (val >> 8) & 0xffU;
                macroOpcode = (uint8_t)(val & 0xffU);
                operandNo = 0;
                inFunction = 1;
            } else {
                unsigned i;
                for (i = 0; i < 4 && operandNo < numOperands; ++i)
                    macroBytes[operandNo++] = (uint8_t)((val >> (i * 8)) & 0xffU);
            }
            if (operandNo == numOperands) {
                if (runStep) {
                    ret = afe_execute_macro(macroBytes, numOperands, macroOpcode);
                    if (ret != AFE_RET_OK) { errorStatus = 1; goto stop_on_error; }
                }
                inFunction = 0;
            }
        }
        else if (opcode == 7) {
            if (runStep) {
                ret = afe_give_single_sysref_pulse();
                if (ret != AFE_RET_OK) { errorStatus = 1; goto stop_on_error; }
            }
            inFunction = 0;
        }
        else if (opcode == 8) {
            if (runStep) {
                ret = afe_request_pll_spi_access((uint16_t)(val & 0xffffU));
                if (ret != AFE_RET_OK) { errorStatus = 1; goto stop_on_error; }
            }
            inFunction = 0;
        }
        else if (opcode == 9) {
            if (runStep) {
                ret = afe_load_factory_cal_packets();
                if (ret != AFE_RET_OK) { errorStatus = 1; goto stop_on_error; }
            }
            inFunction = 0;
        }
        else if (opcode == 10) {
            if (runStep) {
                ret = afe_download_and_apply_top_patch();
                if (ret != AFE_RET_OK) { errorStatus = 1; goto stop_on_error; }
            }
            inFunction = 0;
        }
        else if (opcode == 11) { /* Burst Write */
            if (wordNumber == 0) {
                numBytes = val & 0xffffU;
                byteNo = 0;
                numBytesCurr = 0;
                inFunction = 1;
            } else if (wordNumber == 1) {
                address = (uint16_t)(val & 0xffffU);
            } else {
                unsigned i;
                for (i = 0; i < 4 && byteNo < numBytes; ++i) {
                    if (numBytesCurr >= sizeof(byteList)) {
                        errorStatus = 1; goto stop_on_error;
                    }
                    byteList[numBytesCurr++] = (uint8_t)((val >> (i * 8)) & 0xffU);
                    ++byteNo;
                }
                if (byteNo == numBytes || ((byteNo & 0x3ffU) == 0)) {
                    if (runStep) {
                        ret = afe_burst_write(address, byteList, numBytesCurr);
                        if (ret != AFE_RET_OK) { errorStatus = 1; goto stop_on_error; }
                    }
                }
                if (byteNo >= numBytes)
                    inFunction = 0;
                if ((byteNo & 0x3ffU) == 0 && byteNo != 0) {
                    numBytesCurr = 0;
                    address = (uint16_t)(address + 0x400U);
                }
            }
        }
        else if (opcode == 12) {
            if (runStep) {
                ret = afe_update_system_params_post_default();
                if (ret != AFE_RET_OK) { errorStatus = 1; goto stop_on_error; }
            }
            inFunction = 0;
        }
        else if (opcode == 13) {
            if (runStep) {
                ret = afe_initialize_config();
                if (ret != AFE_RET_OK) { errorStatus = 1; goto stop_on_error; }
            }
            inFunction = 0;
        }
        else if (opcode == 14 || opcode == 15) {
            /* TI parser uses these as section markers; no SPI action here. */
            inFunction = 0;
        }
        else if (opcode == 16) {
            if (runStep) {
                ret = afe_set_default_params();
                if (ret != AFE_RET_OK) { errorStatus = 1; goto stop_on_error; }
            }
            inFunction = 0;
        }
        else if (opcode == 17) // Serdes Poll
        {
            if (runStep == 1)
            {
                uint8_t allLaneStatus = 0;

                ret = afe_pollSerdesLinkStatusAllLanes(&allLaneStatus);

                if (ret != AFE_RET_OK)
                {
                    errorStatus = 1;

                    if (breakAtPollFail)
                        goto stop_on_error;
                }
                else if (allLaneStatus == AFE77D_NUM_SERDES_LANES_BITWISE)
                {
                    printf("Serdes Adaptation Success\n");
                }
                else
                {
                    printf("Serdes Adaptation Failed. "
                        "pollSerdesLinkStatusAllLanes returned: 0x%02x\n",
                        allLaneStatus);

                    errorStatus = 1;

                    if (breakAtPollFail)
                        goto stop_on_error;
                }
            }

            inFunction = 0;
        }
        else if (opcode == 18) {
            if (!inFunction) {
                inFunction = 1;
                genericParam_numValues = 0;
            } else if (wordNumber == 1) {
                genericParam_paramId = val;
            } else if (wordNumber == 2) {
                genericParam_numValues = val;
                if (genericParam_numValues > 1024) {
                    fprintf(stderr, "AFE: opcode 18 numValues too large: %u\n", genericParam_numValues);
                    errorStatus = 1; goto stop_on_error;
                }
            } else {
                if (wordNumber - 4 < 1024)
                    wordList[wordNumber - 4] = val;
            }
            if (wordNumber == genericParam_numValues + 4U) {
                if (runStep) {
                    ret = afe_set_dpd_params_generic(genericParam_paramId,
                                                      wordList,
                                                      genericParam_numValues);
                    if (ret != AFE_RET_OK) { errorStatus = 1; goto stop_on_error; }
                }
                inFunction = 0;
            }
        }
        else if (opcode == 0xff00) { /* Write Section */
            if (!inFunction) {
                inFunction = 1;
            } else if (val == 0xff01ffffU) {
                inFunction = 0;
            } else if (runStep) {
                address = (uint16_t)(val & 0xffffU);
                data = (uint8_t)((val >> 16) & 0xffU);
                lsb = (uint8_t)((val >> 24) & 0x0fU);
                msb = (uint8_t)((val >> 28) & 0x0fU);
                ret = afeSpiWriteWrapper(address, data, lsb, msb);
                if (ret != AFE_RET_OK) { errorStatus = 1; goto stop_on_error; }
            }
        }
        else if ((opcode & 0xf000U) == 0x8000U ||
                 (opcode & 0xf000U) == 0x9000U ||
                 (opcode & 0xf000U) == 0xa000U ||
                 (opcode & 0xf000U) == 0xb000U) {
            /* System-parameter command. The TI parser packs dimensions first,
             * followed by value bytes, little-endian within each 32-bit word. */
            if (!inFunction) {
                sysNumValBytes = (val >> 8) & 0xffU;
                sysNumDimBytes = val & 0xffU;
                sysDimCount = 0;
                sysValCount = 0;
                inFunction = 1;
            } else {
                unsigned i;
                for (i = 0; i < 4; ++i) {
                    uint8_t b = (uint8_t)((val >> (i * 8)) & 0xffU);
                    if (sysDimCount < sysNumDimBytes) {
                        if (sysDimCount >= sizeof(sysDim)) {
                            errorStatus = 1; goto stop_on_error;
                        }
                        sysDim[sysDimCount++] = b;
                    } else if (sysValCount < sysNumValBytes) {
                        if (sysValCount >= sizeof(sysVal)) {
                            errorStatus = 1; goto stop_on_error;
                        }
                        sysVal[sysValCount++] = b;
                    }
                }
                if (sysValCount >= sysNumValBytes) {
                    ret = afe_dispatch_system_param(opcode,
                                                    sysNumValBytes,
                                                    sysNumDimBytes,
                                                    sysDim,
                                                    sysVal);

                    if (ret != AFE_RET_OK)
                    {
                        errorStatus = 1;
                        goto stop_on_error;
                    }
                    inFunction = 0;
                }
            }
        }
        else {
            fprintf(stderr, "AFE: invalid opcode 0x%04X at line %lu\n",
                    opcode, fileLineNo);
            errorStatus = 1;
            goto stop_on_error;
        }
    }

stop_on_error:
    if (ferror(fp))
        errorStatus = 1;

    fclose(fp);
    printf("AFE DEVICE BRINGUP %s\n", errorStatus ? "FAILED" : "DONE");
    return errorStatus ? AFE_RET_FAIL : AFE_RET_OK;
}

/*
 * ============================================================
 * FUNCTION: overrideTdd
 *
 * DESCRIPTION:
 *     Port of TI AFE77D overrideTdd().
 *
 *     Enable or disable TDD override for RX, FB and TX channels.
 *
 * PARAMETERS:
 *     enableOverride : 1 to enable, 0 to disable
 *     rxChSel        : RX channel selection (0-3)
 *     fbChSel        : FB channel selection (0-3)
 *     txChSel        : TX channel selection (0-3)
 *
 * RETURN:
 *     AFE_RET_OK   - Operation completed successfully
 *     AFE_RET_FAIL - Invalid parameter or SPI operation failed
 * ============================================================
 */
int overrideTdd(uint8_t enableOverride,
                uint8_t rxChSel,
                uint8_t fbChSel,
                uint8_t txChSel)
{
    int errorStatus = AFE_RET_OK;
    int ret;
    uint8_t ovrVal;

    /*
     * Validate channel selections.
     * Keep the same limits as the TI implementation.
     */
    if (rxChSel > 3U || fbChSel > 3U || txChSel > 3U)
    {
        fprintf(stderr,
                "AFE: invalid TDD channel selection "
                "(RX=%u, FB=%u, TX=%u)\n",
                rxChSel, fbChSel, txChSel);
        return AFE_RET_FAIL;
    }

    /*
     * Calculate the RX and TX override value.
     * This expression is unchanged from the TI source.
     */
    ovrVal = (uint8_t)((rxChSel & 1U) |
                       ((rxChSel & 2U) << 1U) |
                       (((txChSel & 1U) |
                         ((txChSel & 2U) << 1U)) << 4U));

    /*
     * Select the DIGTOP register page.
     */
    ret = afeSpiWriteWrapper(
              AFE77D_PAGE_ADDR_DIGTOP,
              AFE77D_PAGE_SELMASK_DIGTOP,
              0, 7);

    if (ret != AFE_RET_OK)
        errorStatus = AFE_RET_FAIL;

    /*
     * Configure TDD override.
     */
    if (enableOverride == 1U)
    {
        ret = afeSpiWriteWrapper(0x0550,
                                 (uint8_t)(0xAAU | ovrVal),
                                 0, 7);
        if (ret != AFE_RET_OK)
            errorStatus = AFE_RET_FAIL;

        ret = afeSpiWriteWrapper(0x0551,
                                 (uint8_t)(0x02U | (fbChSel & 1U)),
                                 0, 7);
        if (ret != AFE_RET_OK)
            errorStatus = AFE_RET_FAIL;

        ret = afeSpiWriteWrapper(0x0552,
                                 (uint8_t)(0x02U | (fbChSel >> 1U)),
                                 0, 3);
        if (ret != AFE_RET_OK)
            errorStatus = AFE_RET_FAIL;
    }
    else
    {
        ret = afeSpiWriteWrapper(0x0550, 0x00, 0, 7);
        if (ret != AFE_RET_OK)
            errorStatus = AFE_RET_FAIL;

        ret = afeSpiWriteWrapper(0x0551, 0x00, 0, 7);
        if (ret != AFE_RET_OK)
            errorStatus = AFE_RET_FAIL;

        ret = afeSpiWriteWrapper(0x0552, 0x00, 0, 3);
        if (ret != AFE_RET_OK)
            errorStatus = AFE_RET_FAIL;
    }

    /*
     * Restore the DIGTOP page selection to 0x00,
     * as in the TI implementation.
     */
    ret = afeSpiWriteWrapper(
              AFE77D_PAGE_ADDR_DIGTOP,
              0x00,
              0, 7);

    if (ret != AFE_RET_OK)
        errorStatus = AFE_RET_FAIL;

    return errorStatus;
}


/*
 * FUNCTION: AFEoverrideTDD
 *
 * DESCRIPTION:
 *     Enable or disable the custom TDD override sequence.
 *     The register write sequence is preserved from the original
 *     AFE application.
 *
 * PARAMETERS:
 *     en - 1: Enable TDD override.
 *          0: Disable TDD override.
 *
 * RETURN:
 *     AFE_RET_OK   - All register writes completed successfully.
 *     AFE_RET_FAIL - At least one register write failed.
 */
int AFEoverrideTDD(uint8_t en)
{
    int ret;
    int errorStatus = AFE_RET_OK;
    int i;

    /* Select DIGTOP page. */
    ret = afeSpiWriteWrapper(AFE77D_PAGE_ADDR_DIGTOP,
                             AFE77D_PAGE_SELMASK_DIGTOP,
                             0, 7);
    if (ret != AFE_RET_OK)
        errorStatus = AFE_RET_FAIL;

    printf("TDD Override ........");

    if (en == 1U)
    {
        /* Enable TDD override: preserve the original write sequence. */
        for (i = 0; i < 4; i++)
        {
            ret = afeSpiWriteWrapper(0x0550, 0xFF, 0, 7);
            if (ret != AFE_RET_OK)
                errorStatus = AFE_RET_FAIL;
        }

        ret = afeSpiWriteWrapper(0x0551, 0x03, 0, 7);
        if (ret != AFE_RET_OK)
            errorStatus = AFE_RET_FAIL;

        ret = afeSpiWriteWrapper(0x0552, 0x2B, 0, 7);
        if (ret != AFE_RET_OK)
            errorStatus = AFE_RET_FAIL;

        ret = afeSpiWriteWrapper(0x0551, 0x03, 0, 7);
        if (ret != AFE_RET_OK)
            errorStatus = AFE_RET_FAIL;

        ret = afeSpiWriteWrapper(0x0552, 0x2B, 0, 7);
        if (ret != AFE_RET_OK)
            errorStatus = AFE_RET_FAIL;

        for (i = 0; i < 4; i++)
        {
            ret = afeSpiWriteWrapper(0x0550, 0xFF, 0, 7);
            if (ret != AFE_RET_OK)
                errorStatus = AFE_RET_FAIL;
        }

        printf("Completed\n");
    }
    else
    {
        /* Disable TDD override: preserve the original write sequence. */
        for (i = 0; i < 4; i++)
        {
            ret = afeSpiWriteWrapper(0x0550, 0xAA, 0, 7);
            if (ret != AFE_RET_OK)
                errorStatus = AFE_RET_FAIL;
        }

        ret = afeSpiWriteWrapper(0x0551, 0x02, 0, 7);
        if (ret != AFE_RET_OK)
            errorStatus = AFE_RET_FAIL;

        ret = afeSpiWriteWrapper(0x0552, 0x2A, 0, 7);
        if (ret != AFE_RET_OK)
            errorStatus = AFE_RET_FAIL;

        ret = afeSpiWriteWrapper(0x0551, 0x02, 0, 7);
        if (ret != AFE_RET_OK)
            errorStatus = AFE_RET_FAIL;

        ret = afeSpiWriteWrapper(0x0552, 0x2A, 0, 7);
        if (ret != AFE_RET_OK)
            errorStatus = AFE_RET_FAIL;

        for (i = 0; i < 4; i++)
        {
            ret = afeSpiWriteWrapper(0x0550, 0xAA, 0, 7);
            if (ret != AFE_RET_OK)
                errorStatus = AFE_RET_FAIL;
        }

        printf("Off\n");
    }

    /* Restore DIGTOP page selection. */
    ret = afeSpiWriteWrapper(AFE77D_PAGE_ADDR_DIGTOP, 0x00, 0, 7);
    if (ret != AFE_RET_OK)
        errorStatus = AFE_RET_FAIL;

    return errorStatus;
}

/*
 * FUNCTION: clearSpiAlarms
 *
 * DESCRIPTION:
 *     Clear the sticky SPI alarm status.
 */
static int clearSpiAlarms(void)
{
    int ret;
    int errorStatus = AFE_RET_OK;

    ret = afeSpiWriteWrapper(0x001A, 0xFF, 0, 7);
    if (ret != AFE_RET_OK) errorStatus = AFE_RET_FAIL;

    ret = afeSpiWriteWrapper(0x001B, 0x01, 0, 7);
    if (ret != AFE_RET_OK) errorStatus = AFE_RET_FAIL;

    ret = afeSpiWriteWrapper(0x001A, 0x00, 0, 7);
    if (ret != AFE_RET_OK) errorStatus = AFE_RET_FAIL;

    ret = afeSpiWriteWrapper(0x001B, 0x00, 0, 7);
    if (ret != AFE_RET_OK) errorStatus = AFE_RET_FAIL;

    return errorStatus;
}

/*
 * FUNCTION: clearMacroAlarms
 *
 * DESCRIPTION:
 *     Clear the sticky Macro alarm status.
 */
static int clearMacroAlarms(void)
{
    int ret;
    int errorStatus = AFE_RET_OK;

    ret = afeSpiWriteWrapper(
              AFE77D_PAGE_ADDR_MACRO_INT,
              AFE77D_PAGE_SELMASK_MACRO_INT, 0, 7);
    if (ret != AFE_RET_OK) errorStatus = AFE_RET_FAIL;

    ret = afeSpiWriteWrapper(0x02E5, 0x20, 0, 7);
    if (ret != AFE_RET_OK) errorStatus = AFE_RET_FAIL;

    ret = afeSpiWriteWrapper(0x02E5, 0x00, 0, 7);
    if (ret != AFE_RET_OK) errorStatus = AFE_RET_FAIL;

    ret = afeSpiWriteWrapper(
              AFE77D_PAGE_ADDR_MACRO_INT, 0x00, 0, 7);
    if (ret != AFE_RET_OK) errorStatus = AFE_RET_FAIL;

    return errorStatus;
}

/*
 * FUNCTION: clearJesdTxAlarms
 *
 * DESCRIPTION:
 *     Clear the ADC JESD TX alarm status.
 */
static int clearJesdTxAlarms(void)
{
    int ret;
    int errorStatus = AFE_RET_OK;

    ret = afeSpiWriteWrapper(
              AFE77D_PAGE_ADDR_ADC_JESD_TX,
              AFE77D_PAGE_SELMASK_ADC_JESD_TX(1), 0, 7);
    if (ret != AFE_RET_OK) errorStatus = AFE_RET_FAIL;

    ret = afeSpiWriteWrapper(0x016A, 0x01, 0, 0);
    if (ret != AFE_RET_OK) errorStatus = AFE_RET_FAIL;

    ret = afeSpiWriteWrapper(0x016A, 0x01, 1, 1);
    if (ret != AFE_RET_OK) errorStatus = AFE_RET_FAIL;

    ret = afeSpiWriteWrapper(0x016A, 0x00, 1, 1);
    if (ret != AFE_RET_OK) errorStatus = AFE_RET_FAIL;

    ret = afeSpiWriteWrapper(
              AFE77D_PAGE_ADDR_ADC_JESD_TX, 0x00, 0, 7);
    if (ret != AFE_RET_OK) errorStatus = AFE_RET_FAIL;

    return errorStatus;
}

/*
 * FUNCTION: clearJesdRxAlarms
 *
 * DESCRIPTION:
 *     Clear the DAC JESD RX alarms going to the alarm pin.
 */
static int clearJesdRxAlarms(void)
{
    int ret;
    int errorStatus = AFE_RET_OK;

    ret = afeSpiWriteWrapper(
              AFE77D_PAGE_ADDR_DAC_JESD_RX,
              AFE77D_PAGE_SELMASK_DAC_JESD_RX, 0, 7);
    if (ret != AFE_RET_OK) errorStatus = AFE_RET_FAIL;

    ret = afeSpiWriteWrapper(
              AFE77D_REG_PAGE_BITS_INFO_DAC_JESD_CLEAR_ALL_ALARMS.addr,
              0x01,
              AFE77D_REG_PAGE_BITS_INFO_DAC_JESD_CLEAR_ALL_ALARMS.lsb,
              AFE77D_REG_PAGE_BITS_INFO_DAC_JESD_CLEAR_ALL_ALARMS.msb);
    if (ret != AFE_RET_OK) errorStatus = AFE_RET_FAIL;

    ret = afeSpiWriteWrapper(
              AFE77D_REG_PAGE_BITS_INFO_DAC_JESD_CLEAR_ALL_ALARMS.addr,
              0x00,
              AFE77D_REG_PAGE_BITS_INFO_DAC_JESD_CLEAR_ALL_ALARMS.lsb,
              AFE77D_REG_PAGE_BITS_INFO_DAC_JESD_CLEAR_ALL_ALARMS.msb);
    if (ret != AFE_RET_OK) errorStatus = AFE_RET_FAIL;

    ret = afeSpiWriteWrapper(
              AFE77D_PAGE_ADDR_DAC_JESD_RX, 0x00, 0, 7);
    if (ret != AFE_RET_OK) errorStatus = AFE_RET_FAIL;

    return errorStatus;
}

/*
 * FUNCTION: clearJesdRxAlarmsForPap
 *
 * DESCRIPTION:
 *     Clear the DAC JESD RX alarms going to the PAP block.
 */
static int clearJesdRxAlarmsForPap(void)
{
    int ret;
    int errorStatus = AFE_RET_OK;

    ret = afeSpiWriteWrapper(
              AFE77D_PAGE_ADDR_DAC_JESD_RX,
              AFE77D_PAGE_SELMASK_DAC_JESD_RX, 0, 7);
    if (ret != AFE_RET_OK) errorStatus = AFE_RET_FAIL;

    ret = afeSpiWriteWrapper(
              AFE77D_REG_PAGE_BITS_INFO_DAC_JESD_CLEAR_ALL_ALARMS_TO_PAP.addr,
              0x01,
              AFE77D_REG_PAGE_BITS_INFO_DAC_JESD_CLEAR_ALL_ALARMS_TO_PAP.lsb,
              AFE77D_REG_PAGE_BITS_INFO_DAC_JESD_CLEAR_ALL_ALARMS_TO_PAP.msb);
    if (ret != AFE_RET_OK) errorStatus = AFE_RET_FAIL;

    ret = afeSpiWriteWrapper(
              AFE77D_REG_PAGE_BITS_INFO_DAC_JESD_CLEAR_ALL_ALARMS_TO_PAP.addr,
              0x00,
              AFE77D_REG_PAGE_BITS_INFO_DAC_JESD_CLEAR_ALL_ALARMS_TO_PAP.lsb,
              AFE77D_REG_PAGE_BITS_INFO_DAC_JESD_CLEAR_ALL_ALARMS_TO_PAP.msb);
    if (ret != AFE_RET_OK) errorStatus = AFE_RET_FAIL;

    ret = afeSpiWriteWrapper(
              AFE77D_PAGE_ADDR_DAC_JESD_RX, 0x00, 0, 7);
    if (ret != AFE_RET_OK) errorStatus = AFE_RET_FAIL;

    return errorStatus;
}

/*
 * FUNCTION: clearPllAlarms
 *
 * DESCRIPTION:
 *     Clear the PLL loss-of-lock sticky status.
 *
 * PARAMETER:
 *     pllSel - Bit mask selecting PLL0 through PLL4.
 */
static int clearPllAlarms(uint8_t pllSel)
{
    int ret;
    int errorStatus = AFE_RET_OK;

    if (pllSel > 0x1FU)
        return AFE_RET_FAIL;

    ret = afe_request_pll_spi_access(afe_sys_params.spiInUseForPllAccess);
    if (ret != AFE_RET_OK) errorStatus = AFE_RET_FAIL;

    ret = afeSpiWriteWrapper(
              AFE77D_PAGE_ADDR_PLL,
              AFE77D_PAGE_SELMASK_PLL(pllSel), 0, 7);
    if (ret != AFE_RET_OK) errorStatus = AFE_RET_FAIL;

    ret = afeSpiWriteWrapper(0x0066, 0x08, 0, 7);
    if (ret != AFE_RET_OK) errorStatus = AFE_RET_FAIL;

    ret = afeSpiWriteWrapper(0x0066, 0x00, 0, 7);
    if (ret != AFE_RET_OK) errorStatus = AFE_RET_FAIL;

    ret = afeSpiWriteWrapper(AFE77D_PAGE_ADDR_PLL, 0x00, 0, 7);
    if (ret != AFE_RET_OK) errorStatus = AFE_RET_FAIL;

    ret = afe_request_pll_spi_access(0);
    if (ret != AFE_RET_OK) errorStatus = AFE_RET_FAIL;

    return errorStatus;
}

/*
 * FUNCTION: clearAllDpdAlarms
 *
 * DESCRIPTION:
 *     Clear all DPD alarms for all TX channels.
 */
static int clearAllDpdAlarms(void)
{
    uint8_t operands[12];
    uint8_t numOfOperands;
    uint8_t txChNo;
    int ret;

    /* Clear DPD alarm status for all TX channels. */
    numOfOperands = 0;
    operands[numOfOperands++] = 0x09;
    operands[numOfOperands++] = AFE77D_NUM_TX_CHANNELS_BITWISE;
    operands[numOfOperands++] = 0x00;
    operands[numOfOperands++] = 0x00;
    operands[numOfOperands++] = 0x00;
    operands[numOfOperands++] = 0xFF;
    operands[numOfOperands++] = 0xFF;
    operands[numOfOperands++] = 0xFF;
    operands[numOfOperands++] = 0xFF;
    operands[numOfOperands++] = 0x00;
    operands[numOfOperands++] = 0x00;
    operands[numOfOperands++] = 0x00;

    ret = afe_execute_macro(
              operands,
              numOfOperands,
              AFE77D_MACRO_OPCODE_DPD_MONITORING);
    if (ret != AFE_RET_OK) {
        fprintf(stderr,
                "AFE: failed to clear DPD alarm status\n");
        return AFE_RET_FAIL;
    }

    /* Clear DPD processing and estimation status for each TX. */
    for (txChNo = 0;
         txChNo < AFE77D_NUM_TX_CHANNELS;
         txChNo++) {

        numOfOperands = 0;
        operands[numOfOperands++] = 0x10;
        operands[numOfOperands++] = txChNo;
        operands[numOfOperands++] = 0x00;
        operands[numOfOperands++] = 0x00;

        ret = afe_execute_macro(
                  operands,
                  numOfOperands,
                  AFE77D_MACRO_OPCODE_DPD_PROC_DEBUG);
        if (ret != AFE_RET_OK) {
            fprintf(stderr,
                    "AFE: failed to clear DPD debug status for TX%u\n",
                    (unsigned int)txChNo);
            return AFE_RET_FAIL;
        }

        numOfOperands = 0;
        operands[numOfOperands++] =
            AFE77D_MACRO_SUBOPCODE_CLEAR_PER_TX_DPD_EST_STATUS_INFO;
        operands[numOfOperands++] = txChNo;

        ret = afe_execute_macro(
                  operands,
                  numOfOperands,
                  AFE77D_MACRO_OPCODE_DPD_PROC_DEBUG);
        if (ret != AFE_RET_OK) {
            fprintf(stderr,
                    "AFE: failed to clear DPD estimation status for TX%u\n",
                    (unsigned int)txChNo);
            return AFE_RET_FAIL;
        }
    }

    /* Clear alarm pin status for pin 0. */
    numOfOperands = 0;
    operands[numOfOperands++] =
        AFE77D_MACRO_SUBOPCODE_DPD_CLEAR_PIN_VAL;
    operands[numOfOperands++] = 0x00;

    ret = afe_execute_macro(
              operands,
              numOfOperands,
              AFE77D_MACRO_OPCODE_DPD_MONITORING);
    if (ret != AFE_RET_OK) {
        fprintf(stderr,
                "AFE: failed to clear DPD alarm pin 0\n");
        return AFE_RET_FAIL;
    }

    /* Clear alarm pin status for pin 1. */
    numOfOperands = 0;
    operands[numOfOperands++] =
        AFE77D_MACRO_SUBOPCODE_DPD_CLEAR_PIN_VAL;
    operands[numOfOperands++] = 0x01;

    ret = afe_execute_macro(
              operands,
              numOfOperands,
              AFE77D_MACRO_OPCODE_DPD_MONITORING);
    if (ret != AFE_RET_OK) {
        fprintf(stderr,
                "AFE: failed to clear DPD alarm pin 1\n");
        return AFE_RET_FAIL;
    }

    return AFE_RET_OK;
}

/*
 * FUNCTION: clearPapAlarms
 *
 * DESCRIPTION:
 *     Clear PAP alarms for the selected TX channels.
 *
 * PARAMETER:
 *     txChSel - Bit mask selecting TX channels (bit 0 to bit 3).
 *
 * RETURN:
 *     AFE_RET_OK   - Function executed successfully.
 *     AFE_RET_FAIL - At least one register operation failed.
 */
static int clearPapAlarms(uint8_t txChSel)
{
    int errorStatus = AFE_RET_OK;
    int ret;
    uint8_t txChNo;
    uint16_t addr1;
    uint16_t addr2;

    for (txChNo = 0; txChNo < AFE77D_NUM_TX_CHANNELS; txChNo++) {
        if ((txChNo % 2U) == 0U) {
            addr1 = 0x0A60;
            addr2 = 0x0A84;
        } else {
            addr1 = 0x0BB0;
            addr2 = 0x0BD4;
        }

        /* Process only the TX channels selected by txChSel. */
        if (((txChSel >> txChNo) & 0x01U) == 1U) {

            ret = afeSpiWriteWrapper(
                AFE77D_PAGE_ADDR_TX_TOP_DIG,
                AFE77D_PAGE_SELMASK_TX_TOP_DIG(1U << (txChNo >> 1)),
                0x00, 0x07);
            if (ret != AFE_RET_OK)
                errorStatus = AFE_RET_FAIL;

            ret = afeSpiWriteWrapper(addr1, 0xFF, 0x00, 0x07);
            if (ret != AFE_RET_OK)
                errorStatus = AFE_RET_FAIL;

            ret = afeSpiWriteWrapper(addr1 + 1U, 0xFF, 0x00, 0x07);
            if (ret != AFE_RET_OK)
                errorStatus = AFE_RET_FAIL;

            ret = afeSpiWriteWrapper(addr1 + 2U, 0x07, 0x00, 0x02);
            if (ret != AFE_RET_OK)
                errorStatus = AFE_RET_FAIL;

            ret = afeSpiWriteWrapper(addr2, 0xFF, 0x00, 0x07);
            if (ret != AFE_RET_OK)
                errorStatus = AFE_RET_FAIL;

            ret = afeSpiWriteWrapper(addr2 + 1U, 0xFF, 0x00, 0x07);
            if (ret != AFE_RET_OK)
                errorStatus = AFE_RET_FAIL;

            ret = afeSpiWriteWrapper(addr2 + 2U, 0x07, 0x00, 0x02);
            if (ret != AFE_RET_OK)
                errorStatus = AFE_RET_FAIL;

            /* Clear the first PAP alarm register group. */
            ret = afeSpiWriteWrapper(addr1, 0x00, 0x00, 0x07);
            if (ret != AFE_RET_OK)
                errorStatus = AFE_RET_FAIL;

            ret = afeSpiWriteWrapper(addr1 + 1U, 0x00, 0x00, 0x07);
            if (ret != AFE_RET_OK)
                errorStatus = AFE_RET_FAIL;

            ret = afeSpiWriteWrapper(addr1 + 2U, 0x00, 0x00, 0x02);
            if (ret != AFE_RET_OK)
                errorStatus = AFE_RET_FAIL;

            /* Clear the second PAP alarm register group. */
            ret = afeSpiWriteWrapper(addr2, 0x00, 0x00, 0x07);
            if (ret != AFE_RET_OK)
                errorStatus = AFE_RET_FAIL;

            ret = afeSpiWriteWrapper(addr2 + 1U, 0x00, 0x00, 0x07);
            if (ret != AFE_RET_OK)
                errorStatus = AFE_RET_FAIL;

            ret = afeSpiWriteWrapper(addr2 + 2U, 0x00, 0x00, 0x02);
            if (ret != AFE_RET_OK)
                errorStatus = AFE_RET_FAIL;

            /* Return to the default TX_TOP_DIG page. */
            ret = afeSpiWriteWrapper(
                AFE77D_PAGE_ADDR_TX_TOP_DIG,
                0x00, 0x00, 0x07);
            if (ret != AFE_RET_OK)
                errorStatus = AFE_RET_FAIL;
        }
    }

    return errorStatus;
}

/*
 * FUNCTION: clearAllAlarms
 *
 * DESCRIPTION:
 *     Clear all AFE alarms, including SPI, macro, JESD RX/TX,
 *     PLL, PAP, and DPD alarms.
 *
 * RETURN:
 *     AFE_RET_OK   - All alarm-clearing operations succeeded.
 *     AFE_RET_FAIL - At least one operation failed.
 */
int clearAllAlarms(void)
{
    int errorStatus = AFE_RET_OK;
    int ret;

    /* Clear SPI alarm sticky status. */
    ret = clearSpiAlarms();
    if (ret != AFE_RET_OK)
        errorStatus = AFE_RET_FAIL;

    /* Clear macro alarms. */
    ret = clearMacroAlarms();
    if (ret != AFE_RET_OK)
        errorStatus = AFE_RET_FAIL;

    /* Clear JESD TX alarms (ADC). */
    ret = clearJesdTxAlarms();
    if (ret != AFE_RET_OK)
        errorStatus = AFE_RET_FAIL;

    /* Clear JESD RX alarms (DAC). */
    ret = clearJesdRxAlarms();
    if (ret != AFE_RET_OK)
        errorStatus = AFE_RET_FAIL;

    /* Clear JESD RX alarms associated with the PAP block. */
    ret = clearJesdRxAlarmsForPap();
    if (ret != AFE_RET_OK)
        errorStatus = AFE_RET_FAIL;

    /* Clear PLL alarms for all five PLLs. */
    ret = clearPllAlarms(0x1FU);
    if (ret != AFE_RET_OK)
        errorStatus = AFE_RET_FAIL;

    /* Clear PAP alarms for all four channels. */
    ret = clearPapAlarms(0x0FU);
    if (ret != AFE_RET_OK)
        errorStatus = AFE_RET_FAIL;

    /* Clear all DPD alarms. */
    ret = clearAllDpdAlarms();
    if (ret != AFE_RET_OK)
        errorStatus = AFE_RET_FAIL;

    return errorStatus;
}

/* =========================================================
 * FUNCTION: AFE7728DBringup
 *
 * DESCRIPTION:
 *     Perform AFE firmware bring-up, TDD override,
 *     and alarm clearing.
 *
 * PARAMETERS:
 *     select - AFE selection.
 * ========================================================= */
int AFE7728DBringup(void)
{
    char filePath[64];
    sprintf(filePath,"./AFE.txt");
    if (afe_read_id() != AFE_RET_OK)
        return AFE_RET_FAIL;
    /* Start tracking register addresses for this configuration. */
    memset(afe_config_reg_map, 0, sizeof(afe_config_reg_map));
    afe_config_capture_enabled = 1;


    printf("AFE7728D firmware Download [%s]...\n\r", filePath);

    if (afeDeviceBringup(filePath, 0, 0) != AFE_RET_OK)
        return AFE_RET_FAIL;

    /* Override TX, RX and FB channels. */
    printf("AFE7728D overrideTdd...\n\r");

    if (overrideTdd(1, 3, 3, 3) != AFE_RET_OK)
        return AFE_RET_FAIL;

    if (AFEoverrideTDD(1) != AFE_RET_OK)
        return AFE_RET_FAIL;

    printf("AFE7728D clearAllAlarms...\n\r");

    if (clearAllAlarms() != AFE_RET_OK)
        return AFE_RET_FAIL;

    return AFE_RET_OK;
}


static int afe_apply_jesd_loopback(uint8_t enable)
{
    int ret;
    int errorStatus = AFE_RET_OK;
    uint8_t regVal = 0;
    uint8_t verifyVal = 0;
    uint8_t expected;

    /*
     * JESD_SUBCHIP page:
     * REG 0x15, bit 3 = JESD_SUBCHIP enable.
     *
     * REG 0x48:
     *   bits [1:0] = LOOP_BACK_MODE_TX0
     *   bits [3:2] = LOOP_BACK_MODE_TX1
     *
     * 01 = ADC-JESD-TX -> DAC-JESD-RX
     * Register map reference: TI AFE77xx Programming User Guide.
     */
    if (enable > 1U)
    {
        printf("AFE: Invalid JESD loopback value: %u\r\n",
               (unsigned int)enable);
        return AFE_RET_FAIL;
    }

    expected = enable ? 0x05U : 0x00U;

    /* Select JESD_SUBCHIP page. */
    ret = afeSpiWriteWrapper(0x0015, 0x08, 0, 7);
    if (ret != AFE_RET_OK)
    {
        printf("AFE: Failed to select JESD_SUBCHIP page\r\n");
        return AFE_RET_FAIL;
    }

    /* Confirm that the page selector was written. */
    ret = afeSpiReadWrapper(0x0015, 0, 7, &verifyVal);
    if (ret != AFE_RET_OK || verifyVal != 0x08U)
    {
        printf("AFE: JESD page select verification failed: "
               "ret=%d value=0x%02X\r\n",
               ret, verifyVal);
        errorStatus = AFE_RET_FAIL;
        goto restore_page;
    }

    /* Read loopback control register 0x48. */
    ret = afeSpiReadWrapper(0x0048, 0, 7, &regVal);
    if (ret != AFE_RET_OK)
    {
        printf("AFE: Failed to read REG[0x48]\r\n");
        errorStatus = AFE_RET_FAIL;
        goto restore_page;
    }

    printf("AFE: REG[0x48] before = 0x%02X\r\n", regVal);

    /*
     * Update only bits [3:0].
     * Preserve all other register fields.
     */
    regVal &= (uint8_t)~0x0FU;
    regVal |= expected;

    ret = afeSpiWriteWrapper(0x0048, regVal, 0, 7);
    if (ret != AFE_RET_OK)
    {
        printf("AFE: Failed to write REG[0x48]\r\n");
        errorStatus = AFE_RET_FAIL;
        goto restore_page;
    }

    /* Read back and verify the loopback mode bits. */
    ret = afeSpiReadWrapper(0x0048, 0, 7, &verifyVal);
    if (ret != AFE_RET_OK)
    {
        printf("AFE: Failed to read back REG[0x48]\r\n");
        errorStatus = AFE_RET_FAIL;
        goto restore_page;
    }

    printf("AFE: REG[0x48] after = 0x%02X\r\n", verifyVal);

    if ((verifyVal & 0x0FU) != expected)
    {
        printf("AFE: JESD loopback verification FAILED: "
               "expected bits[3:0]=0x%X, actual=0x%X\r\n",
               expected, verifyVal & 0x0FU);
        errorStatus = AFE_RET_FAIL;
        goto restore_page;
    }

    printf("AFE: JESD ADC-to-DAC loopback %s "
           "(REG[0x48]=0x%02X)\r\n",
           enable ? "enabled" : "disabled",
           verifyVal);

restore_page:
    ret = afeSpiWriteWrapper(0x0015, 0x00, 0, 7);
    if (ret != AFE_RET_OK)
    {
        printf("AFE: WARNING: Failed to restore page selector\r\n");
        errorStatus = AFE_RET_FAIL;
    }

    return errorStatus;
}

/* =========================================================
 * FUNCTION: afe_dump_config_registers
 *
 * DESCRIPTION:
 *     Read back all register addresses recorded during
 *     afeDeviceBringup().
 *
 *     The current register values are read from AFE via SPI.
 * ========================================================= */
static int afe_dump_config_registers(void)
{
    uint32_t addr;
    uint32_t count = 0;
    uint32_t fail_count = 0;
    uint8_t data;

    printf("\n");
    printf("========================================\n");
    printf("AFE CONFIG REGISTER DUMP\n");
    printf("========================================\n");

    for (addr = 0; addr < AFE_REG_MAP_SIZE; addr++)
    {
        if (afe_config_reg_map[addr] == 0U)
            continue;

        if (afe_read_reg((uint16_t)addr, &data) != AFE_RET_OK)
        {
            printf("AFE[0x%04X] = READ ERROR\n",
                   (unsigned int)addr);

            fail_count++;
            continue;
        }

        printf("AFE[0x%04X] = 0x%02X\n",
               (unsigned int)addr,
               data);

        count++;
    }

    printf("----------------------------------------\n");
    printf("Registers read successfully: %u\n",
           (unsigned int)count);
    printf("Registers read failed      : %u\n",
           (unsigned int)fail_count);
    printf("========================================\n");

    return (fail_count == 0U) ? AFE_RET_OK : AFE_RET_FAIL;
}

char *AFEHelp[] = {
    "afe",
    "-[r:a:l:w:v:h] [address] [value] [length]",

    "Options:",

    " -r <addr>       Read register at address (hex/dec)",
    " -a <addr>       Register address (hex/dec)",
    " -l <len>        Read length (default: 1)",
    " -w <addr>       Write register address (use with -v)",
    " -v <val>        Value to write (hex/dec)",
    " -h              Display help message",

    "",

    "Operations:",

    " afe -r <addr>              Read single register",
    " afe -a <addr> [-l <len>]   Read register range",
    " afe -w <addr> -v <val>     Write register",
    " afe read <addr> [len]      Read register(s)",
    " afe write <addr> <val>     Write register",

    "",

    "NOTE: addresses and values support hex (0x...) or dec",

    0
};

/*
 * ============================================================
 * AFE COMMAND
 * ============================================================
 */

int AFE(int argc, char *argv[])
{
    int opt;

    uint32_t addr = 0;
    uint32_t val = 0;
    int len = 1;

    int is_read = 0;
    int is_write = 0;

    char *arg1;
    char *arg2;
    char *arg3;

    /*
     * --------------------------------------------------------
     * No command
     * --------------------------------------------------------
     */
    if (argc < 2)
    {
        printf("Usage: afe -r <addr>              (Read single register)\r\n");
        printf("       afe -a <addr> [-l <len>]   (Read register range)\r\n");
        printf("       afe -w <addr> -v <val>     (Write register)\r\n");
        printf("       afe read <addr> [len]\r\n");
        printf("       afe write <addr> <val>\r\n");
        printf("       afe dump\r\n");
        printf("       afe loopback jesd on|off\r\n");
        printf("        Type 'help afe' for more details.\r\n");

        return 0;
    }

    /*
     * Reset getopt state.
     */
    optind = 1;

    /*
     * --------------------------------------------------------
     * Parse options
     * --------------------------------------------------------
     */
    while ((opt = getopt(argc, argv, "r:a:l:w:v:h")) != -1)
    {
        switch (opt)
        {
        case 'r':
            addr = (uint32_t)strtoul(optarg, NULL, 0);
            is_read = 1;
            break;

        case 'a':
            addr = (uint32_t)strtoul(optarg, NULL, 0);
            is_read = 1;
            break;

        case 'l':
            len = (int)strtoul(optarg, NULL, 0);
            break;

        case 'w':
            addr = (uint32_t)strtoul(optarg, NULL, 0);
            is_write = 1;
            break;

        case 'v':
            val = (uint32_t)strtoul(optarg, NULL, 0);
            break;

        case 'h':
            printf("Usage: afe -r <addr>\r\n");
            printf("       afe -a <addr> [-l <len>]\r\n");
            printf("       afe -w <addr> -v <val>\r\n");
            printf("       afe read <addr> [len]\r\n");
            printf("       afe write <addr> <val>\r\n");
            printf("       afe dump\r\n");
            printf("       afe loopback jesd on|off\r\n");
            return 0;

        default:
            printf("Invalid option.\r\n");
            return -1;
        }
    }

    /*
     * --------------------------------------------------------
     * Command-style arguments
     * --------------------------------------------------------
     */
    arg1 = (optind < argc) ? argv[optind] : NULL;
    arg2 = (optind + 1 < argc) ? argv[optind + 1] : NULL;
    arg3 = (optind + 2 < argc) ? argv[optind + 2] : NULL;

    if (arg1 != NULL)
    {
        /*
         * afe loopback jesd on|off
         */
        if (strcmp(arg1, "loopback") == 0)
        {
            if (arg2 == NULL || arg3 == NULL ||
                strcmp(arg2, "jesd") != 0)
            {
                printf("Usage: afe loopback jesd on|off\r\n");
                return -1;
            }

            if (strcmp(arg3, "on") == 0)
            {
                return (afe_apply_jesd_loopback(1U) == AFE_RET_OK)
                       ? 0 : -1;
            }

            if (strcmp(arg3, "off") == 0)
            {
                return (afe_apply_jesd_loopback(0U) == AFE_RET_OK)
                       ? 0 : -1;
            }

            printf("Invalid loopback option: %s\r\n", arg3);
            printf("Usage: afe loopback jesd on|off\r\n");
            return -1;
        }
        /*
         * afe read <addr> [len]
         */
        else if (strcmp(arg1, "read") == 0)
        {
            if (arg2 == NULL)
            {
                printf("Error: missing address.\r\n");
                printf("Usage: afe read <addr> [len]\r\n");
                return -1;
            }

            addr = (uint32_t)strtoul(arg2, NULL, 0);
            len = (arg3 != NULL)
                  ? (int)strtoul(arg3, NULL, 0)
                  : 1;

            is_read = 1;
            is_write = 0;
        }
        /*
         * afe write <addr> <val>
         */
        else if (strcmp(arg1, "write") == 0)
        {
            if (arg2 == NULL || arg3 == NULL)
            {
                printf("Error: missing address or value.\r\n");
                printf("Usage: afe write <addr> <val>\r\n");
                return -1;
            }

            addr = (uint32_t)strtoul(arg2, NULL, 0);
            val = (uint32_t)strtoul(arg3, NULL, 0);

            is_write = 1;
            is_read = 0;
        }
        /*
         * afe dump
         */
        else if (strcmp(arg1, "dump") == 0)
        {
            if (afe_dump_config_registers() != AFE_RET_OK)
                return -1;

            return 0;
        }
        else
        {
            printf("Unknown command: %s\r\n", arg1);
            printf("Usage: afe -r <addr>\r\n");
            printf("       afe -a <addr> [-l <len>]\r\n");
            printf("       afe -w <addr> -v <val>\r\n");
            printf("       afe read <addr> [len]\r\n");
            printf("       afe write <addr> <val>\r\n");
            printf("       afe dump\r\n");
            printf("       afe loopback jesd on|off\r\n");
            return -1;
        }
    }

    /*
     * --------------------------------------------------------
     * Validate length
     * --------------------------------------------------------
     */
    if (len <= 0)
    {
        printf("Error: invalid length: %d\r\n", len);
        return -1;
    }

    /*
     * --------------------------------------------------------
     * READ
     * --------------------------------------------------------
     */
    if (is_read)
    {
        int i;
        uint8_t data;

        for (i = 0; i < len; i++)
        {
            if (afe_read_reg((uint16_t)(addr + i), &data) != AFE_RET_OK)
            {
                printf("AFE: Read failed at address 0x%04X\r\n",
                       (unsigned int)(addr + i));
                return -1;
            }

            printf("AFE[0x%04X] = 0x%02X\r\n",
                   (unsigned int)(addr + i),
                   (unsigned int)data);
        }

        return 0;
    }

    /*
     * --------------------------------------------------------
     * WRITE
     * --------------------------------------------------------
     */
    if (is_write)
    {
        if (val > 0xFFU)
        {
            printf("Error: AFE register value must be 8-bit "
                   "(0x00 - 0xFF).\r\n");
            return -1;
        }

        if (afe_write_reg((uint16_t)addr, (uint8_t)val) != AFE_RET_OK)
        {
            printf("AFE: Write failed at address 0x%04X\r\n",
                   (unsigned int)addr);
            return -1;
        }

        printf("AFE[0x%04X] <= 0x%02X\r\n",
               (unsigned int)addr,
               (unsigned int)val);

        return 0;
    }

    /*
     * --------------------------------------------------------
     * No valid operation
     * --------------------------------------------------------
     */
    printf("Error: no operation specified.\r\n");
    printf("Usage: afe -r <addr>\r\n");
    printf("       afe -a <addr> [-l <len>]\r\n");
    printf("       afe -w <addr> -v <val>\r\n");
    printf("       afe read <addr> [len]\r\n");
    printf("       afe write <addr> <val>\r\n");
    printf("       afe dump\r\n");
    printf("       afe loopback jesd on|off\r\n");

    return -1;
}
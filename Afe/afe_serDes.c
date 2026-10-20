/*
 * afe_serDes.c
 *
 * TI AFE77D SerDes support ported to AM3352 Linux.
 *
 * This file contains only the SerDes functions required by
 * pollSerdesLinkStatusAllLanes().
 *
 * SPI transport is implemented in afe.c.
 * This file uses the following functions from afe.h:
 *
 *     afeSpiReadWrapper()
 *     afeSpiWriteWrapper()
 *     afeWaitMs()
 */

#include "afe.h"
#include "afe_serDes.h"

#include <stdint.h>
#include <stdio.h>

/* =========================================================
 * TI AFE77D SerDes constants
 * ========================================================= */

#define AFE77D_PAGE_ADDR_DAC_JESD_RX        0x15
#define AFE77D_PAGE_SELMASK_DAC_JESD_RX     0x02

#define AFE77D_PAGE_ADDR_SERDES             0x15

/*
 * TI:
 *
 * AFE77D_PAGE_SELMASK_SERDES(pageSel) =
 *      (((pageSel) & 0x01) << 2) |
 *      (((pageSel) & 0x02) << 5)
 */
#define AFE77D_PAGE_SELMASK_SERDES(pageSel) \
    (uint8_t)(((((pageSel) & 0x01U) << 2) | \
               (((pageSel) & 0x02U) << 5)) & 0xFFU)

#define AFE77D_REG_ADDR_DAC_JESD_LANE_ENA   0xD8

#define AFE77D_NUM_SERDES_LANES             4
#define AFE77D_NUM_SERDES_LANES_BITWISE     0x0F

#define AFE_MAX_SERDES_STATUS_POLL_CNT      5000

#define AFE_LIBS_MISSION_MODE               0
#define AFE_LIBS_SIMULATION_MODE            1

/*
 * TI lane mapping:
 *
 * JESD lane 0 -> SerDes lane 3
 * JESD lane 1 -> SerDes lane 2
 * JESD lane 2 -> SerDes lane 0
 * JESD lane 3 -> SerDes lane 1
 */
static const uint8_t afe77JesdToSerdesLaneMapping[4] =
{
    3, 2, 0, 1
};

/*
 * Minimal system-parameter state required by the SerDes code.
 *
 * These fields belong to TI's full system-parameter structure.
 * They are initialized here temporarily until the full
 * setDefaultParams() port is integrated.
 */
static struct
{
    uint8_t jesdRxLaneMux[4];
    uint8_t serdesManualCTLEEn;
} afe_serdes_sys_params =
{
    { 0, 1, 2, 3 },
    1
};

/* =========================================================
 * Internal helper
 * ========================================================= */

static uint16_t afe_serdes_mask_short(uint8_t lsb, uint8_t msb)
{
    uint8_t width;

    width = (uint8_t)(msb - lsb + 1U);

    if (width >= 16U)
        return 0xFFFFU;

    return (uint16_t)(((1U << width) - 1U) << lsb);
}

/* =========================================================
 * FUNCTION: afe_serdes_raw_read
 *
 * DESCRIPTION:
 *     Read one 16-bit SerDes register using the AFE SPI
 *     interface.
 *
 *     TI address conversion:
 *
 *         usAddr = (((addr + 0x2000) & 0x3fff) << 1)
 *
 *     TI requires every byte to be read twice.
 *     Only the second read result is used.
 * ========================================================= */
static int afe_serdes_raw_read(uint16_t addr, uint16_t *readVal)
{
    uint16_t usAddr;
    uint8_t ucValueHigh = 0;
    uint8_t ucValueLow = 0;

    if (readVal == NULL)
        return AFE_RET_FAIL;

    usAddr = (uint16_t)(((addr + 0x2000U) & 0x3FFFU) << 1);

    /* HIGH BYTE - first read */
    if (afeSpiReadWrapper((uint16_t)(usAddr + 1U),
                          0, 7, &ucValueHigh) != AFE_RET_OK)
        return AFE_RET_FAIL;

    /* HIGH BYTE - second read; TI uses this result */
    if (afeSpiReadWrapper((uint16_t)(usAddr + 1U),
                          0, 7, &ucValueHigh) != AFE_RET_OK)
        return AFE_RET_FAIL;

    /* LOW BYTE - first read */
    if (afeSpiReadWrapper(usAddr,
                          0, 7, &ucValueLow) != AFE_RET_OK)
        return AFE_RET_FAIL;

    /* LOW BYTE - second read; TI uses this result */
    if (afeSpiReadWrapper(usAddr,
                          0, 7, &ucValueLow) != AFE_RET_OK)
        return AFE_RET_FAIL;

    *readVal = (uint16_t)(((uint16_t)ucValueHigh << 8) |
                          (uint16_t)ucValueLow);

    return AFE_RET_OK;
}

/* =========================================================
 * FUNCTION: afe_serdes_read_wrapper
 *
 * DESCRIPTION:
 *     Read a field from a SerDes register for a specified
 *     SerDes lane.
 *
 *     TI lane address conversion:
 *
 *         addr + (0x100 * laneMapping[laneNo])
 *
 * ========================================================= */
static int afe_serdes_read_wrapper(uint16_t addr,
                                   uint8_t laneNo,
                                   uint8_t lsb,
                                   uint8_t msb,
                                   uint16_t *readVal)
{
    uint16_t usAddr;
    uint16_t readValue;
    uint16_t mask;

    if (readVal == NULL)
        return AFE_RET_FAIL;

    if (laneNo >= AFE77D_NUM_SERDES_LANES)
        return AFE_RET_FAIL;

    if (msb >= 16U || lsb > msb)
        return AFE_RET_FAIL;

    usAddr = (uint16_t)(
        addr +
        (0x100U * afe77JesdToSerdesLaneMapping[laneNo])
    );

    if (afe_serdes_raw_read(usAddr, &readValue) != AFE_RET_OK)
        return AFE_RET_FAIL;

    mask = afe_serdes_mask_short(lsb, msb);

    *readVal = (uint16_t)((readValue & mask) >> lsb);

    return AFE_RET_OK;
}

/* =========================================================
 * FUNCTION: afe_serdes_lane_read_wrapper
 *
 * DESCRIPTION:
 *     TI SerDes lane read wrapper used by the CDR status
 *     function.
 * ========================================================= */
static int afe_serdes_lane_read_wrapper(uint16_t addr,
                                        uint8_t laneNo,
                                        uint8_t lsb,
                                        uint8_t msb,
                                        uint16_t *readVal)
{
    return afe_serdes_read_wrapper(addr,
                                   laneNo,
                                   lsb,
                                   msb,
                                   readVal);
}

/* =========================================================
 * FUNCTION: afe_get_libs_run_mode
 *
 * DESCRIPTION:
 *     Return the current AFE library run mode.
 *
 *     TI:
 *         AFE_LIBS_MISSION_MODE    = 0
 *         AFE_LIBS_SIMULATION_MODE = 1
 *
 *     Current Linux bring-up runs in mission mode.
 * ========================================================= */
static int afe_get_libs_run_mode(uint8_t *runMode)
{
    if (runMode == NULL)
        return AFE_RET_FAIL;

    *runMode = AFE_LIBS_MISSION_MODE;

    return AFE_RET_OK;
}

/* =========================================================
 * FUNCTION: afe_get_serdes_link_status
 *
 * DESCRIPTION:
 *     Read the SerDes CDR lock status for one lane.
 *
 *     TI reads:
 *
 *         register = 0x804E
 *         bit      = 15
 *
 *         1 = CDR locked
 *         0 = CDR not locked
 *
 *     SerDes page 1 is selected before the read and page 0
 *     is restored afterwards.
 * ========================================================= */
static int afe_get_serdes_link_status(uint8_t laneNo,
                                       uint16_t *cdrStatus)
{
    uint8_t pageMask;

    if (cdrStatus == NULL)
        return AFE_RET_FAIL;

    if (laneNo >= AFE77D_NUM_SERDES_LANES)
        return AFE_RET_FAIL;

    pageMask = AFE77D_PAGE_SELMASK_SERDES(1);

    if (afeSpiWriteWrapper(AFE77D_PAGE_ADDR_SERDES,
                           pageMask,
                           0x0,
                           0x7) != AFE_RET_OK)
        return AFE_RET_FAIL;

    if (afe_serdes_lane_read_wrapper(0x804E,
                                     laneNo,
                                     15,
                                     15,
                                     cdrStatus) != AFE_RET_OK)
    {
        /* Restore page before returning on error. */
        afeSpiWriteWrapper(AFE77D_PAGE_ADDR_SERDES,
                           0x00,
                           0x0,
                           0x7);
        return AFE_RET_FAIL;
    }

    if (afeSpiWriteWrapper(AFE77D_PAGE_ADDR_SERDES,
                           0x00,
                           0x0,
                           0x7) != AFE_RET_OK)
        return AFE_RET_FAIL;

    return AFE_RET_OK;
}

/* =========================================================
 * FUNCTION: afe_pollSerdesLinkStatusAllLanes
 *
 * DESCRIPTION:
 *     Poll and check lane status of all SERDES receiver
 *     lanes.
 *
 *     TI behavior:
 *
 *       - Read DAC JESD RX lane enable.
 *       - Convert JESD lane numbering to physical SerDes
 *         lane numbering.
 *       - Disabled SerDes lanes are marked successful.
 *       - Enabled lanes are polled until:
 *
 *             CTLE status == 1
 *             AND
 *             CDR status  == 1
 *
 *       - Manual CTLE mode forces CTLE status to 1.
 *       - Automatic CTLE mode reads CTLE status from 0x980F.
 *
 *     For this 4-lane configuration:
 *
 *         allLaneStatus == 0x0F
 *
 *     means all lanes are successful.
 * ========================================================= */
int afe_pollSerdesLinkStatusAllLanes(uint8_t *allLaneStatus)
{
    uint8_t errorStatus = 0;
    uint8_t laneEna = 0;

    uint16_t ctleStatus = 0;
    uint16_t cdrStatus = 0;
    uint16_t loopCount = 0;

    uint8_t libRunMode = 0;

    uint8_t serdesLaneEna[8] =
    {
        0, 0, 0, 0,
        0, 0, 0, 0
    };

    if (allLaneStatus == NULL)
        return AFE_RET_FAIL;

    if (afe_get_libs_run_mode(&libRunMode) != AFE_RET_OK)
        return AFE_RET_FAIL;

    *allLaneStatus = 0;

    /*
     * TI simulation mode.
     */
    if (libRunMode == AFE_LIBS_SIMULATION_MODE)
    {
        *allLaneStatus = AFE77D_NUM_SERDES_LANES_BITWISE;
        return AFE_RET_OK;
    }

    /*
     * Select DAC JESD RX page.
     */
    if (afeSpiWriteWrapper(AFE77D_PAGE_ADDR_DAC_JESD_RX,
                           AFE77D_PAGE_SELMASK_DAC_JESD_RX,
                           0x0,
                           0x7) != AFE_RET_OK)
        return AFE_RET_FAIL;

    /*
     * Read DAC JESD RX lane enable.
     */
    if (afeSpiReadWrapper(AFE77D_REG_ADDR_DAC_JESD_LANE_ENA,
                          0x0,
                          0x7,
                          &laneEna) != AFE_RET_OK)
        return AFE_RET_FAIL;

    /*
     * Convert JESD lane enable to physical SerDes lane
     * enable using TI's jesdRxLaneMux[] state.
     */
    for (uint8_t jesdLaneNo = 0;
         jesdLaneNo < 4;
         jesdLaneNo++)
    {
        if (((laneEna >> jesdLaneNo) & 1U) == 1U)
        {
            uint8_t serdesLaneNo =
                afe_serdes_sys_params.jesdRxLaneMux[jesdLaneNo];

            if (serdesLaneNo < AFE77D_NUM_SERDES_LANES)
                serdesLaneEna[serdesLaneNo] = 1;
        }
    }

    /*
     * Preserve TI's second page-select/read sequence.
     */
    if (afeSpiWriteWrapper(AFE77D_PAGE_ADDR_DAC_JESD_RX,
                           AFE77D_PAGE_SELMASK_DAC_JESD_RX,
                           0x0,
                           0x7) != AFE_RET_OK)
        return AFE_RET_FAIL;

    if (afeSpiReadWrapper(AFE77D_REG_ADDR_DAC_JESD_LANE_ENA,
                          0x0,
                          0x7,
                          &laneEna) != AFE_RET_OK)
        return AFE_RET_FAIL;

    /*
     * Return DAC JESD RX page to page 0.
     */
    if (afeSpiWriteWrapper(AFE77D_PAGE_ADDR_DAC_JESD_RX,
                           0x00,
                           0x0,
                           0x7) != AFE_RET_OK)
        return AFE_RET_FAIL;

    /*
     * Poll all physical SerDes lanes.
     */
    for (uint8_t laneNo = 0;
         laneNo < AFE77D_NUM_SERDES_LANES;
         laneNo++)
    {
        /*
         * Disabled lanes are considered successful by TI.
         */
        if (serdesLaneEna[laneNo] == 0)
        {
            *allLaneStatus |= (uint8_t)(1U << laneNo);
            continue;
        }

        for (uint16_t pollTime = 0;
             pollTime < AFE_MAX_SERDES_STATUS_POLL_CNT;
             pollTime++)
        {
            /*
             * Read CDR lock status.
             */
            if (afe_get_serdes_link_status(laneNo,
                                           &cdrStatus) != AFE_RET_OK)
            {
                errorStatus = 1;
                break;
            }

            /*
             * CTLE status.
             */
            if (afe_serdes_sys_params.serdesManualCTLEEn == 0)
            {
                /*
                 * TI:
                 *
                 * AFE77D_PAGE_SELMASK_SERDES(
                 *     1 << (laneNo >> 2)
                 * )
                 */
                uint8_t pageMask =
                    AFE77D_PAGE_SELMASK_SERDES(
                        (uint8_t)(1U << (laneNo >> 2)));

                if (afeSpiWriteWrapper(AFE77D_PAGE_ADDR_SERDES,
                                       pageMask,
                                       0x0,
                                       0x7) != AFE_RET_OK)
                {
                    errorStatus = 1;
                    break;
                }

                /*
                 * TI:
                 *
                 * serdesReadWrapper(
                 *     0x980F,
                 *     mapped lane,
                 *     mapped lane,
                 *     &ctleStatus);
                 *
                 * The helper below performs the physical-lane
                 * address mapping exactly once.
                 */
                {
                    uint8_t physicalLane =
                        afe77JesdToSerdesLaneMapping[laneNo];

                    /*
                     * afe_serdes_read_wrapper() expects the
                     * logical lane number and performs mapping,
                     * so the physical lane is converted back to
                     * its corresponding logical lane here.
                     *
                     * For the current TI mapping, find the
                     * logical lane whose mapping is physicalLane.
                     */
                    uint8_t logicalLane = laneNo;

                    for (uint8_t i = 0; i < 4; i++)
                    {
                        if (afe77JesdToSerdesLaneMapping[i] ==
                            physicalLane)
                        {
                            logicalLane = i;
                            break;
                        }
                    }

                    if (afe_serdes_read_wrapper(0x980F,
                                                logicalLane,
                                                physicalLane,
                                                physicalLane,
                                                &ctleStatus) !=
                        AFE_RET_OK)
                    {
                        errorStatus = 1;

                        afeSpiWriteWrapper(
                            AFE77D_PAGE_ADDR_SERDES,
                            0x00,
                            0x0,
                            0x7);

                        break;
                    }
                }

                /*
                 * Return SerDes page to page 0.
                 */
                if (afeSpiWriteWrapper(AFE77D_PAGE_ADDR_SERDES,
                                       0x00,
                                       0x0,
                                       0x7) != AFE_RET_OK)
                {
                    errorStatus = 1;
                    break;
                }
            }
            else
            {
                /*
                 * Manual CTLE is already configured.
                 */
                ctleStatus = 1;
            }

            /*
             * TI lane success condition.
             */
            if ((ctleStatus == 1) &&
                (cdrStatus == 1))
            {
                *allLaneStatus |= (uint8_t)(1U << laneNo);
                break;
            }

            /*
             * TI waits 1 ms between polls.
             */
            afeWaitMs(1);

            /*
             * Preserve TI loopCount behavior.
             */
            if (loopCount >
                (AFE_MAX_SERDES_STATUS_POLL_CNT << 1))
                break;

            loopCount++;
        }
    }

    if (errorStatus)
        return AFE_RET_FAIL;

    return AFE_RET_OK;
}

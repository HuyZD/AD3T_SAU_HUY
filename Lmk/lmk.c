#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <sys/ioctl.h>

#include <linux/spi/spidev.h>

#include "lmk.h"

// extern int 		api_initGpio(unsigned int port_num, unsigned int input);
// extern int 		api_setGpio(unsigned int port_num, unsigned int val);
// #define PIN_CN_LMK	6  /*C15, gpio0_6*/

/*
 * ============================================================
 * LMK04828 SPI configuration
 * ============================================================
 */

/*
 * Linux SPI device connected to LMK04828.
 */
#define LMK_SPI_DEVICE     "/dev/spidev1.1"


/*
 * SPI mode 0:
 *
 *     CPOL = 0
 *     CPHA = 0
 *
 * SCLK idle = LOW.
 */
#define LMK_SPI_MODE       SPI_MODE_0


/*
 * LMK SPI uses 8-bit SPI words.
 *
 * A complete LMK transaction consists of 3 bytes:
 *
 *     Byte 0
 *     Byte 1
 *     Byte 2
 *
 * Total = 24 clock cycles.
 */
#define LMK_SPI_BITS       8


/*
 * Initial SPI clock frequency.
 *
 * 1 MHz is intentionally used for initial bring-up.
 */
#define LMK_SPI_SPEED_HZ   1000000


/*
 * File descriptor for /dev/spidev1.0.
 *
 * -1 means SPI device is not open.
 */
static int lmk_spi_fd = -1;
typedef struct {
    unsigned int addr;
    const char *group;
    const char *desc;
} LmkRegEntry;

static const LmkRegEntry lmkFullRegTable[] = {
    /* System Functions & Device ID */
    { 0x0000, "System", "RESET, SPI_3WIRE_DIS" },
    { 0x0002, "System", "POWERDOWN" },
    { 0x0003, "System", "ID_DEVICE_TYPE" },
    { 0x0004, "System", "ID_PROD[15:8]" },
    { 0x0005, "System", "ID_PROD[7:0]" },
    { 0x0006, "System", "ID_MASKREV" },
    { 0x000C, "System", "ID_VNDR[15:8]" },
    { 0x000D, "System", "ID_VNDR[7:0]" },

    /* CLKout 0-1 */
    { 0x0100, "CLKout0_1", "CLKout0_1_ODL/IDL, DCLKout0_DIV" },
    { 0x0101, "CLKout0_1", "DCLKout0_DDLY_CNTH, DCLKout0_DDLY_CNTL" },
    { 0x0102, "CLKout0_1", "DCLKout0_DDLY_CNTL" },
    { 0x0103, "CLKout0_1", "DCLKout0_ADLY, ADLY_MUX, DCLKout0_MUX" },
    { 0x0104, "CLKout0_1", "DCLKout0_HS, SDCLKout1_MUX/DDLY/HS" },
    { 0x0105, "CLKout0_1", "SDCLKout1_ADLY_EN, SDCLKout1_ADLY" },
    { 0x0106, "CLKout0_1", "DCLKout0_PD, CLKout0_1_PD, SDCLKout1_DIS_MODE/PD" },
    { 0x0107, "CLKout0_1", "SDCLKout1_POL/FMT, DCLKout0_POL/FMT" },

    /* CLKout 2-3 */
    { 0x0108, "CLKout2_3", "CLKout2_3_ODL/IDL, DCLKout2_DIV" },
    { 0x0109, "CLKout2_3", "DCLKout2_DDLY_CNTH, DCLKout2_DDLY_CNTL" },
    { 0x010A, "CLKout2_3", "DCLKout2_DDLY_CNTL" },
    { 0x010B, "CLKout2_3", "DCLKout2_ADLY, ADLY_MUX, DCLKout2_MUX" },
    { 0x010C, "CLKout2_3", "DCLKout2_HS, SDCLKout3_MUX/DDLY/HS" },
    { 0x010D, "CLKout2_3", "SDCLKout3_ADLY_EN, SDCLKout3_ADLY" },
    { 0x010E, "CLKout2_3", "DCLKout2_PD, CLKout2_3_PD, SDCLKout3_DIS_MODE/PD" },
    { 0x010F, "CLKout2_3", "SDCLKout3_POL/FMT, DCLKout2_POL/FMT" },

    /* CLKout 4-5 */
    { 0x0110, "CLKout4_5", "CLKout4_5_ODL/IDL, DCLKout4_DIV" },
    { 0x0111, "CLKout4_5", "DCLKout4_DDLY_CNTH, DCLKout4_DDLY_CNTL" },
    { 0x0112, "CLKout4_5", "DCLKout4_DDLY_CNTL" },
    { 0x0113, "CLKout4_5", "DCLKout4_ADLY, ADLY_MUX, DCLKout4_MUX" },
    { 0x0114, "CLKout4_5", "DCLKout4_HS, SDCLKout5_MUX/DDLY/HS" },
    { 0x0115, "CLKout4_5", "SDCLKout5_ADLY_EN, SDCLKout5_ADLY" },
    { 0x0116, "CLKout4_5", "DCLKout4_PD, CLKout4_5_PD, SDCLKout5_DIS_MODE/PD" },
    { 0x0117, "CLKout4_5", "SDCLKout5_POL/FMT, DCLKout4_POL/FMT" },

    /* CLKout 6-7 */
    { 0x0118, "CLKout6_7", "CLKout6_7_ODL/IDL, DCLKout6_DIV" },
    { 0x0119, "CLKout6_7", "DCLKout6_DDLY_CNTH, DCLKout6_DDLY_CNTL" },
    { 0x011A, "CLKout6_7", "DCLKout6_DDLY_CNTL" },
    { 0x011B, "CLKout6_7", "DCLKout6_ADLY, ADLY_MUX, DCLKout6_MUX" },
    { 0x011C, "CLKout6_7", "DCLKout6_HS, SDCLKout7_MUX/DDLY/HS" },
    { 0x011D, "CLKout6_7", "SDCLKout7_ADLY_EN, SDCLKout7_ADLY" },
    { 0x011E, "CLKout6_7", "DCLKout6_PD, CLKout6_7_PD, SDCLKout7_DIS_MODE/PD" },
    { 0x011F, "CLKout6_7", "SDCLKout7_POL/FMT, DCLKout6_POL/FMT" },

    /* CLKout 8-9 */
    { 0x0120, "CLKout8_9", "CLKout8_9_ODL/IDL, DCLKout8_DIV" },
    { 0x0121, "CLKout8_9", "DCLKout8_DDLY_CNTH, DCLKout8_DDLY_CNTL" },
    { 0x0122, "CLKout8_9", "DCLKout8_DDLY_CNTL" },
    { 0x0123, "CLKout8_9", "DCLKout8_ADLY, ADLY_MUX, DCLKout8_MUX" },
    { 0x0124, "CLKout8_9", "DCLKout8_HS, SDCLKout9_MUX/DDLY/HS" },
    { 0x0125, "CLKout8_9", "SDCLKout9_ADLY_EN, SDCLKout9_ADLY" },
    { 0x0126, "CLKout8_9", "DCLKout8_PD, CLKout8_9_PD, SDCLKout9_DIS_MODE/PD" },
    { 0x0127, "CLKout8_9", "SDCLKout9_POL/FMT, DCLKout8_POL/FMT" },

    /* CLKout 10-11 */
    { 0x0128, "CLKout10_11", "CLKout10_11_ODL/IDL, DCLKout10_DIV" },
    { 0x0129, "CLKout10_11", "DCLKout10_DDLY_CNTH, DCLKout10_DDLY_CNTL" },
    { 0x012A, "CLKout10_11", "DCLKout10_DDLY_CNTL" },
    { 0x012B, "CLKout10_11", "DCLKout10_ADLY, ADLY_MUX, DCLKout10_MUX" },
    { 0x012C, "CLKout10_11", "DCLKout10_HS, SDCLKout11_MUX/DDLY/HS" },
    { 0x012D, "CLKout10_11", "SDCLKout11_ADLY_EN, SDCLKout11_ADLY" },
    { 0x012E, "CLKout10_11", "DCLKout10_PD, CLKout10_11_PD, SDCLKout11_DIS_MODE/PD" },
    { 0x012F, "CLKout10_11", "SDCLKout11_POL/FMT, DCLKout10_POL/FMT" },

    /* CLKout 12-13 */
    { 0x0130, "CLKout12_13", "CLKout12_13_ODL/IDL, DCLKout12_DIV" },
    { 0x0131, "CLKout12_13", "DCLKout12_DDLY_CNTH, DCLKout12_DDLY_CNTL" },
    { 0x0132, "CLKout12_13", "DCLKout12_DDLY_CNTL" },
    { 0x0133, "CLKout12_13", "DCLKout12_ADLY, ADLY_MUX, DCLKout12_MUX" },
    { 0x0134, "CLKout12_13", "DCLKout12_HS, SDCLKout13_MUX/DDLY/HS" },
    { 0x0135, "CLKout12_13", "SDCLKout13_ADLY_EN, SDCLKout13_ADLY" },
    { 0x0136, "CLKout12_13", "DCLKout12_PD, CLKout12_13_PD, SDCLKout13_DIS_MODE/PD" },
    { 0x0137, "CLKout12_13", "SDCLKout13_POL/FMT, DCLKout12_POL/FMT" },

    /* SYSREF / SYNC */
    { 0x0138, "SYSREF/SYNC", "VCO_MUX, OSCout_MUX, OSCout_FMT" },
    { 0x0139, "SYSREF/SYNC", "SYSREF_CLKin0_MUX, SYSREF_MUX" },
    { 0x013A, "SYSREF/SYNC", "SYSREF_DIV[12:8]" },
    { 0x013B, "SYSREF/SYNC", "SYSREF_DIV[7:0]" },
    { 0x013C, "SYSREF/SYNC", "SYSREF_DDLY[12:8]" },
    { 0x013D, "SYSREF/SYNC", "SYSREF_DDLY[7:0]" },
    { 0x013E, "SYSREF/SYNC", "SYSREF_PULSE_CNT" },
    { 0x013F, "SYSREF/SYNC", "PLL2/1_NCLK_MUX, FB_MUX, FB_MUX_EN" },

    { 0x0140, "SYSREF/SYNC", "Powerdowns" },
    { 0x0141, "SYSREF/SYNC", "Dynamic Digital Delay Enables" },
    { 0x0142, "SYSREF/SYNC", "DDLYd_STEP_CNT" },
    { 0x0143, "SYSREF/SYNC", "SYNC Controls" },
    { 0x0144, "SYSREF/SYNC", "SYNC_DIS" },
    { 0x0145, "SYSREF/SYNC", "Always 0x7F" },

    /* CLKin / DAC */
    { 0x0146, "CLKin/DAC", "CLKin0/1/2 Enable & Type" },
    { 0x0147, "CLKin/DAC", "CLKin_SEL_POL/MODE, CLKin0/1_OUT_MUX" },
    { 0x0148, "CLKin/DAC", "CLKin_SEL0_MUX, CLKin_SEL0_TYPE" },
    { 0x0149, "CLKin/DAC", "SDIO_RDBK_TYPE, CLKin_SEL1_MUX/TYPE" },
    { 0x014A, "CLKin/DAC", "RESET_MUX, RESET_TYPE" },
    { 0x014B, "CLKin/DAC", "Holdover/DAC Config" },
    { 0x014C, "CLKin/DAC", "MAN_DAC[7:0]" },
    { 0x014D, "CLKin/DAC", "DAC_TRIP_LOW" },
    { 0x014E, "CLKin/DAC", "DAC_CLK_MULT, DAC_TRIP_HIGH" },
    { 0x014F, "CLKin/DAC", "DAC_CLK_CNTR" },

    /* PLL1 */
    { 0x0150, "PLL1/Hold", "Holdover Enables & Detections" },
    { 0x0151, "PLL1/Hold", "HOLDOVER_DLD_CNT[13:8]" },
    { 0x0152, "PLL1/Hold", "HOLDOVER_DLD_CNT[7:0]" },
    { 0x0153, "PLL1/Hold", "CLKin0_R[13:8]" },
    { 0x0154, "PLL1/Hold", "CLKin0_R[7:0]" },
    { 0x0155, "PLL1/Hold", "CLKin1_R[13:8]" },
    { 0x0156, "PLL1/Hold", "CLKin1_R[7:0]" },
    { 0x0157, "PLL1/Hold", "CLKin2_R[13:8]" },
    { 0x0158, "PLL1/Hold", "CLKin2_R[7:0]" },
    { 0x0159, "PLL1/Hold", "PLL1_N[13:8]" },
    { 0x015A, "PLL1/Hold", "PLL1_N[7:0]" },
    { 0x015B, "PLL1/Hold", "PLL1_WND_SIZE, CP_TRI, CP_POL, CP_GAIN" },
    { 0x015C, "PLL1/Hold", "PLL1_DLD_CNT[13:8]" },
    { 0x015D, "PLL1/Hold", "PLL1_DLD_CNT[7:0]" },
    { 0x015E, "PLL1/Hold", "PLL1_R_DLY, PLL1_N_DLY" },
    { 0x015F, "PLL1/Hold", "PLL1_LD_MUX, PLL1_LD_TYPE" },

    /* PLL2 */
    { 0x0160, "PLL2", "PLL2_R[11:8]" },
    { 0x0161, "PLL2", "PLL2_R[7:0]" },
    { 0x0162, "PLL2", "PLL2_P, OSCin_FREQ, XTAL_EN, REF_2X_EN" },
    { 0x0163, "PLL2", "PLL2_N_CAL[17:16]" },
    { 0x0164, "PLL2", "PLL2_N_CAL[15:8]" },
    { 0x0165, "PLL2", "PLL2_N_CAL[7:0]" },
    { 0x0166, "PLL2", "PLL2_FCAL_DIS, PLL2_N[17:16]" },
    { 0x0167, "PLL2", "PLL2_N[15:8]" },
    { 0x0168, "PLL2", "PLL2_N[7:0]" },
    { 0x0169, "PLL2", "PLL2_WND_SIZE, CP_GAIN, CP_POL, CP_TRI" },
    { 0x016A, "PLL2", "SYSREF_REQ_EN, PLL2_DLD_CNT[15:8]" },
    { 0x016B, "PLL2", "PLL2_DLD_CNT[7:0]" },
    { 0x016C, "PLL2", "PLL2_LF_R4, PLL2_LF_R3" },
    { 0x016D, "PLL2", "PLL2_LF_C4, PLL2_LF_C3" },
    { 0x016E, "PLL2", "PLL2_LD_MUX, PLL2_LD_TYPE" },

    /* Misc */
    { 0x0171, "Misc", "Reserved (0xAA)" },
    { 0x0172, "Misc", "Reserved (0x02)" },
    { 0x0173, "Misc", "PLL2_PRE_PD, PLL2_PD" },
    { 0x0174, "Misc", "VCO1_DIV" },
    { 0x017C, "Misc", "OPT_REG_1" },
    { 0x017D, "Misc", "OPT_REG_2" },

    /* Readback */
    { 0x0182, "Readback", "RB_PLL1_LD_LOST, RB_PLL1_LD, CLR_LOST" },
    { 0x0183, "Readback", "RB_PLL2_LD_LOST, RB_PLL2_LD, CLR_LOST" },
    { 0x0184, "Readback", "RB_DAC_VALUE[9:8], RB_CLKinX_SEL/LOS" },
    { 0x0185, "Readback", "RB_DAC_VALUE[7:0]" },
    { 0x0188, "Readback", "RB_HOLDOVER" },
    { 0x0189, "Readback", "RB_CLKin_FREQ[23:16]" },
    { 0x018A, "Readback", "RB_CLKin_FREQ[15:8]" },
    { 0x018B, "Readback", "RB_CLKin_FREQ[7:0]" },

    /* SPI Lock */
    { 0x1FFD, "SPI_LOCK", "SPI_LOCK[23:16]" },
    { 0x1FFE, "SPI_LOCK", "SPI_LOCK[15:8]" },
    { 0x1FFF, "SPI_LOCK", "SPI_LOCK[7:0]" }
};

#define LMK_REG_TABLE_SIZE \
    ((int)(sizeof(lmkFullRegTable) / sizeof(LmkRegEntry)))


/*
 * ============================================================
 * SPI Initialization
 * ============================================================
 */

int lmk_spi_init(void)
{
    uint8_t mode = LMK_SPI_MODE;
    uint8_t bits = LMK_SPI_BITS;
    uint32_t speed = LMK_SPI_SPEED_HZ;


    /*
     * Open Linux SPI device.
     */
    lmk_spi_fd = open(LMK_SPI_DEVICE, O_RDWR);

    if (lmk_spi_fd < 0)
    {
        perror("LMK: open spidev");

        return -1;
    }


    /*
     * Configure SPI mode.
     */
    if (ioctl(lmk_spi_fd,
              SPI_IOC_WR_MODE,
              &mode) < 0)
    {
        perror("LMK: SPI_IOC_WR_MODE");

        close(lmk_spi_fd);
        lmk_spi_fd = -1;

        return -1;
    }


    /*
     * Configure bits per word.
     */
    if (ioctl(lmk_spi_fd,
              SPI_IOC_WR_BITS_PER_WORD,
              &bits) < 0)
    {
        perror("LMK: SPI_IOC_WR_BITS_PER_WORD");

        close(lmk_spi_fd);
        lmk_spi_fd = -1;

        return -1;
    }


    /*
     * Configure SPI clock frequency.
     */
    if (ioctl(lmk_spi_fd,
              SPI_IOC_WR_MAX_SPEED_HZ,
              &speed) < 0)
    {
        perror("LMK: SPI_IOC_WR_MAX_SPEED_HZ");

        close(lmk_spi_fd);
        lmk_spi_fd = -1;

        return -1;
    }

    return 0;
}


/*
 * ============================================================
 * SPI Close
 * ============================================================
 */

void lmk_spi_close(void)
{
    /*
     * Only close the device if it is currently open.
     */
    if (lmk_spi_fd >= 0)
    {
        close(lmk_spi_fd);

        lmk_spi_fd = -1;
    }
}


/*
 * ============================================================
 * LMK04828 SPI WRITE
 * ============================================================
 *
 * Write one 24-bit frame.
 *
 * Example:
 *
 *     lmk_spi_write(0x014933);
 *
 * SPI transmission:
 *
 *     CS LOW
 *
 *     0x01
 *     0x49
 *     0x33
 *
 *     CS HIGH
 *
 * The 3 bytes must belong to the SAME SPI transaction.
 *
 * ============================================================
 */

int lmk_spi_write(uint32_t value)
{
    uint8_t tx[3];

    struct spi_ioc_transfer tr;


    /*
     * Check whether SPI device has been initialized.
     */
    if (lmk_spi_fd < 0)
    {
        printf("LMK: SPI device is not initialized\n");

        return -1;
    }


    /*
     * Convert 24-bit LMK frame into 3 bytes.
     *
     * LMK receives MSB first.
     */
    tx[0] = (value >> 16) & 0xFF;
    tx[1] = (value >> 8)  & 0xFF;
    tx[2] = value & 0xFF;


    /*
     * Clear SPI transfer structure.
     */
    memset(&tr, 0, sizeof(tr));


    /*
     * TX buffer.
     */
    tr.tx_buf =
        (unsigned long)tx;


    /*
     * No RX data is required for write.
     */
    tr.rx_buf = 0;


    /*
     * Transfer exactly 3 bytes.
     *
     * 3 bytes x 8 bits = 24 clock cycles.
     */
    tr.len = 3;


    /*
     * SPI configuration.
     */
    tr.speed_hz = LMK_SPI_SPEED_HZ;
    tr.bits_per_word = LMK_SPI_BITS;


    /*
     * Start one SPI transaction.
     *
     * Kernel controls CS automatically.
     *
     *     CS LOW
     *       |
     *       +-- TX byte 0
     *       +-- TX byte 1
     *       +-- TX byte 2
     *       |
     *     CS HIGH
     */
    if (ioctl(lmk_spi_fd,
              SPI_IOC_MESSAGE(1),
              &tr) < 0)
    {
        perror("LMK: SPI write");

        return -1;
    }


    return 0;
}


/*
 * ============================================================
 * LMK04828 SPI READ
 * ============================================================
 *
 * Read one 8-bit LMK register.
 *
 * LMK SPI READ frame:
 *
 *     Byte 0
 *     +----------------+
 *     | 1 0 0 A12..A8 |
 *     +----------------+
 *
 *     Byte 1
 *     +----------------+
 *     |    A7..A0      |
 *     +----------------+
 *
 *     Byte 2
 *     +----------------+
 *     |    Dummy 0     |
 *     +----------------+
 *
 *
 * The LMK returns register data during the third byte.
 *
 * Example:
 *
 *     addr = 0x003
 *
 *     TX = 80 03 00
 *
 *     RX = xx xx 06
 *
 * ============================================================
 */

int lmk_spi_read(uint16_t addr, uint8_t *value)
{
    uint8_t tx[3];
    uint8_t rx[3];

    struct spi_ioc_transfer tr;


    /*
     * Check SPI initialization.
     */
    if (lmk_spi_fd < 0)
    {
        printf("LMK: SPI device is not initialized\n");

        return -1;
    }


    /*
     * Check output pointer.
     */
    if (value == NULL)
    {
        printf("LMK: NULL read buffer\n");

        return -1;
    }


    /*
     * LMK04828 uses a 13-bit register address.
     */
    addr &= 0x1FFF;


    /*
     * Build READ command.
     *
     * Bit 7 = 1 -> READ
     *
     * Bits 6..5 = 00
     *
     * Bits 4..0 = Address[12:8]
     */
    tx[0] = 0x80 | ((addr >> 8) & 0x1F);


    /*
     * Address[7:0]
     */
    tx[1] = addr & 0xFF;


    /*
     * Dummy byte.
     *
     * These 8 clock cycles are used to receive
     * the LMK register data.
     */
    tx[2] = 0x00;


    /*
     * Clear RX buffer.
     */
    memset(rx, 0, sizeof(rx));


    /*
     * Clear SPI transfer structure.
     */
    memset(&tr, 0, sizeof(tr));


    /*
     * Full-duplex SPI transfer.
     */
    tr.tx_buf =
        (unsigned long)tx;

    tr.rx_buf =
        (unsigned long)rx;


    /*
     * Send exactly 3 bytes.
     */
    tr.len = 3;


    /*
     * SPI configuration.
     */
    tr.speed_hz = LMK_SPI_SPEED_HZ;
    tr.bits_per_word = LMK_SPI_BITS;


    /*
     * Execute one complete SPI transaction.
     *
     * CS remains active for all 3 bytes.
     */
    if (ioctl(lmk_spi_fd,
              SPI_IOC_MESSAGE(1),
              &tr) < 0)
    {
        perror("LMK: SPI read");

        return -1;
    }


    /*
     * LMK register value is returned in RX byte 2.
     */
    *value = rx[2];

    return 0;
}


/*
 * ============================================================
 * Configure LMK SPI Readback
 * ============================================================
 *
 * R0x149 = 0x33
 *
 *     SDIO_RDBK_TYPE = 0
 *     CLKin_SEL1_MUX = 6
 *     CLKin_SEL1_TYPE = 3
 *
 * This enables the LMK readback signal on the
 * dedicated 4-wire SPI output.
 *
 * ============================================================
 */

int lmk_spi_readback_init(void)
{
    if (lmk_spi_write(0x014933) < 0)
    {
        printf("[LMK] Readback configuration FAILED\n");

        return -1;
    }

    return 0;
}


/*
 * ============================================================
 * Read LMK04828 Device ID
 * ============================================================
 *
 * Expected values:
 *
 *     R003 = 0x06
 *     R004 = 0xD0
 *     R005 = 0x5B
 *
 * These are the same registers that were successfully
 * read in the U-Boot implementation.
 *
 * ============================================================
 */

int lmk_read_id(void)
{
    uint8_t id_type;
    uint8_t id_prod_msb;
    uint8_t id_prod_lsb;

    /*
     * Read ID_DEVICE_TYPE.
     */
    if (lmk_spi_read(0x003, &id_type) < 0)
        return -1;

    /*
     * Read ID_PROD[15:8].
     */
    if (lmk_spi_read(0x004, &id_prod_msb) < 0)
        return -1;

    /*
     * Read ID_PROD[7:0].
     */
    if (lmk_spi_read(0x005, &id_prod_lsb) < 0)
        return -1;

    /*
     * Verify expected LMK04828 ID.
     */
    if (id_type == 0x06 &&
        id_prod_msb == 0xD0 &&
        id_prod_lsb == 0x5B)
    {
        return 0;
    }

    printf("\n");
    printf("LMK04828 DEVICE ID: FAIL\n");

    int t  = 10;
    while (t--)
    {
        lmk_spi_read(0x149, &id_type);
        usleep(100000);


    }


    return -2;
}
int lmk_load_config(void)
{
    FILE *fp;
    char line[128];
    char *p;
    char *value_str;
    char *endptr;
    unsigned long value;
    int line_num = 0;
    int ret;

    fp = fopen("./AD3T_SAU_LMK04828.txt", "r");
    if (fp == NULL) {
        printf("[LMK] ERROR: Cannot open ./AD3T_SAU_LMK04828.txt\n");
        return -1;
    }

    printf("\n========================================\n");
    printf("LMK04828 LOAD CONFIGURATION\n");
    printf("File: ./AD3T_SAU_LMK04828.txt\n");
    printf("========================================\n");

    while (fgets(line, sizeof(line), fp) != NULL) {
        line_num++;

        /* Remove newline characters */
        line[strcspn(line, "\r\n")] = '\0';

        /* Skip leading spaces and tabs */
        p = line;
        while (*p == ' ' || *p == '\t')
            p++;

        /* Skip empty lines and comments */
        if (*p == '\0' || *p == '#')
            continue;

        /*
         * Extract the last field.
         * Examples:
         * R0 (INIT)    0x000090
         * R2           0x000200
         * R8189        0x1FFD00
         */
        value_str = p + strlen(p);

        /* Move backward to the beginning of the last field */
        while (value_str > p &&
               value_str[-1] != ' ' &&
               value_str[-1] != '\t') {
            value_str--;
        }

        /* Skip whitespace before the value */
        while (*value_str == ' ' || *value_str == '\t')
            value_str++;

        /* Convert hexadecimal value */
        errno = 0;
        endptr = NULL;
        value = strtoul(value_str, &endptr, 0);

        /* Validate conversion */
        if (endptr == value_str ||
            errno != 0 ||
            *endptr != '\0') {
            printf("[LMK] ERROR: Invalid value at line %d: %s\n",
                   line_num, p);
            fclose(fp);
            return -1;
        }

        /* Check 24-bit command range */
        if (value > 0xFFFFFFUL) {
            printf("[LMK] ERROR: Value out of range at line %d: 0x%lX\n",
                   line_num, value);
            fclose(fp);
            return -1;
        }

        /* Write LMK register */
        ret = lmk_spi_write((uint32_t)value);
        if (ret != 0) {
            printf("[LMK] ERROR: SPI write failed at line %d: 0x%06lX\n",
                   line_num, value);
            fclose(fp);
            return -1;
        }

        /* Enable this line when debugging is needed */
        /* printf("[LMK] line %d: WRITE 0x%06lX\n",
                  line_num, value); */
    }

    /* Check file read error */
    if (ferror(fp)) {
        printf("[LMK] ERROR: Failed to read configuration file\n");
        fclose(fp);
        return -1;
    }

    fclose(fp);

    printf("[LMK] Configuration loaded successfully.\n");

    return 0;
}
/*
 * ============================================================
 * LMK INITIALIZATION / BASIC COMMUNICATION TEST
 * ============================================================
 *
 * This function is called by main().
 *
 * Sequence:
 *
 *     1. Open /dev/spidev1.0
 *     2. Configure SPI
 *     3. Enable LMK SPI readback
 *     4. Read LMK Device ID
 *
 * ============================================================
 */

int lmk_init(void)
{
    /*
     * Step 1:
     * Initialize Linux SPI.
     */
    if (lmk_spi_init() < 0)
        return -1;


    /*
     * Step 2:
     * Configure LMK 4-wire SPI readback.
     */
    if (lmk_spi_readback_init() < 0)
    {
        lmk_spi_close();

        return -1;
    }


    /*
     * Step 3:
     * Read and verify LMK Device ID.
     */
    if (lmk_read_id() < 0)
    {
        lmk_spi_close();

        return -1;
    }

    if (lmk_load_config() < 0)
    {
        return -1;
    }

    printf("LMK04828 INITIALIZATION FINISH\n");
    printf("========================================\n");

    /*
     * Keep SPI open.
     *
     * This allows main() to continue using
     * lmk_spi_write() / lmk_spi_read().
     */
    return 0;
}

/*
 * ============================================================
 * LMK04828 REGISTER DUMP
 * ============================================================
 */

int lmkRegDump(uint16_t startAddr, int count)
{
    uint8_t val = 0;
    int i;
    int status;

    if (count <= 0)
    {
        return 0;
    }

    printf("\r\n--- LMK04828 Register Dump [0x%04X - 0x%04X] (%d bytes) ---\r\n",
           startAddr,
           (uint16_t)(startAddr + count - 1),
           count);

    for (i = 0; i < count; i++)
    {
        uint16_t curAddr = startAddr + i;

        if ((i % 8) == 0)
        {
            if (i != 0)
            {
                printf("\r\n");
            }

            printf("  [0x%04X]: ", curAddr);
        }

        status = lmk_spi_read(curAddr, &val);

        if (status == 0)
        {
            printf("%02X ", val);
        }
        else
        {
            printf("?? ");
        }
    }

    printf("\r\n");
    printf("----------------------------------------------------------\r\n");

    return 0;
}

int lmkRegDumpAll(void)
{
    uint8_t val = 0;
    int i;
    int status;
    const char *lastGroup = "";

    printf("\r\n");
    printf("================================ LMK04828 REGISTER MAP DUMP ================================\r\n");
    printf(" ADDR    HEX   DEC  BIN       GROUP        NAME / DESCRIPTION\r\n");
    printf("--------------------------------------------------------------------------------------------\r\n");

    for (i = 0; i < LMK_REG_TABLE_SIZE; i++)
    {
        /*
         * Print group header when register group changes.
         */
        if (strcmp(lastGroup, lmkFullRegTable[i].group) != 0)
        {
            lastGroup = lmkFullRegTable[i].group;

            printf("--- [%s Registers] ---\r\n",
                   lastGroup);
        }

        /*
         * Read LMK register using AM3352 Linux SPI API.
         */
        status = lmk_spi_read(
                    lmkFullRegTable[i].addr,
                    &val);

        if (status == 0)
        {
            char bstr[9];
            int b;

            /*
             * Convert register value to binary string.
             *
             * Example:
             *     0x06 -> 00000110
             */
            for (b = 7; b >= 0; b--)
            {
                bstr[7 - b] =
                    (val & (1 << b)) ? '1' : '0';
            }

            bstr[8] = '\0';

            printf(" 0x%04X  0x%02X  %3d  %s  %-11s  %s\r\n",
                   lmkFullRegTable[i].addr,
                   val,
                   (int)val,
                   bstr,
                   lmkFullRegTable[i].group,
                   lmkFullRegTable[i].desc);
        }
        else
        {
            printf(" 0x%04X  ERR   ---  --------  %-11s  %s (Read Failed)\r\n",
                   lmkFullRegTable[i].addr,
                   lmkFullRegTable[i].group,
                   lmkFullRegTable[i].desc);
        }
    }

    printf("============================================================================================\r\n");
    printf(" Total %d registers dumped.\r\n\r\n",
           LMK_REG_TABLE_SIZE);

    return 0;
}

/*
 * ============================================================
 * LMK COMMAND HELP
 * ============================================================
 */

char *LMKHelp[] = {
    "lmk",
    "-[r:a:l:w:v:d:h] [address] [value] [length]",

    "Options:",

    " -r <addr>       Read register at address (hex/dec)",
    " -a <addr>       Register address (hex/dec)",
    " -l <len>        Read length (default: 1)",
    " -w <addr>       Write register address (use with -v)",
    " -v <val>        Value to write (hex/dec)",
    " -d              Dump entire LMK04828 register map",
    " -h              Display help message",

    "",

    "Operations:",

    " lmk dump                   Dump full register map",
    " lmk dump <addr> <len>      Dump address range in hex grid",
    " lmk -r <addr>              Read single register",
    " lmk -a <addr> [-l <len>]   Read register(s)",
    " lmk -w <addr> -v <val>     Write register and readback verify",
    " lmk read <addr> [len]      Read register(s)",
    " lmk write <addr> <val>     Write register",
    " lmk init                   Initialize LMK04828 readback and ID",

    "",

    "NOTE: addresses and values support hex (0x...) or dec",

    0
};


/*
 * ============================================================
 * LMK COMMAND
 * ============================================================
 */

int LMK(int argc, char *argv[])
{
    int opt;

    uint32_t addr = 0;
    uint32_t val = 0;

    int len = 1;

    int is_read = 0;
    int is_write = 0;
    int is_dump = 0;

    int is_addr_set = 0;
    int is_val_set = 0;
    int is_len_set = 0;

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
        printf("Usage: lmk dump                     (Dump full register map)\r\n");
        printf("       lmk -r <addr>                (Read single register)\r\n");
        printf("       lmk -a <addr> [-l <len>]     (Read register range)\r\n");
        printf("       lmk -w <addr> -v <val>       (Write register)\r\n");
        printf("       lmk read <addr> [len]\r\n");
        printf("       lmk write <addr> <val>\r\n");
        printf("       lmk init\r\n");
        printf("Type 'help lmk' for more details.\r\n");

        return 0;
    }

    /*
     * Reset getopt state.
     *
     * LMK() can be called multiple times.
     */
    optind = 1;

    /*
     * --------------------------------------------------------
     * Parse options
     * --------------------------------------------------------
     */

    while ((opt = getopt(argc, argv, "r:a:l:w:v:dh")) != -1)
    {
        switch (opt)
        {
        case 'r':

            addr = (uint32_t)strtoul(optarg, NULL, 0);

            is_read = 1;
            is_addr_set = 1;

            break;


        case 'a':

            addr = (uint32_t)strtoul(optarg, NULL, 0);

            is_addr_set = 1;

            break;


        case 'l':

            len = (int)strtoul(optarg, NULL, 0);

            is_len_set = 1;

            break;


        case 'w':

            addr = (uint32_t)strtoul(optarg, NULL, 0);

            is_write = 1;
            is_addr_set = 1;

            break;


        case 'v':

            val = (uint32_t)strtoul(optarg, NULL, 0);

            is_val_set = 1;

            break;


        case 'd':

            is_dump = 1;

            break;


        case 'h':

            return 0;


        default:

            return -1;
        }
    }


    /*
     * --------------------------------------------------------
     * lmk -d
     * --------------------------------------------------------
     */

    if (is_dump)
    {
        /*
         * lmkRegDumpAll() will be added after
         * lmkFullRegTable[] is ported.
         */
        lmkRegDumpAll();

        return 0;
    }


    /*
     * --------------------------------------------------------
     * Flag-based WRITE
     *
     * lmk -w 0x149 -v 0x33
     * --------------------------------------------------------
     */

    if (is_write)
    {
        if (!is_val_set)
        {
            if (optind < argc)
            {
                val = (uint32_t)strtoul(
                            argv[optind],
                            NULL,
                            0);

                is_val_set = 1;
            }
            else
            {
                printf("Error: Value not specified (-v <val>).\r\n");

                return -1;
            }
        }

        /*
         * LMK write frame:
         *
         * bit 23    : WRITE
         * bits 20:8 : address
         * bits 7:0  : data
         */
        uint32_t frame =
            ((addr & 0x1FFF) << 8) |
            (val & 0xFF);

        if (lmk_spi_write(frame) == 0)
        {
            uint8_t rval = 0;

            printf("LMK04828 Write Reg[0x%04X] = 0x%02X: SUCCESS\r\n",
                   (uint16_t)addr,
                   (uint8_t)val);

            /*
             * Readback verify
             */
            if (lmk_spi_read((uint16_t)addr, &rval) == 0)
            {
                printf("LMK04828 Readback: 0x%02X %s\r\n",
                       rval,
                       (rval == (uint8_t)val) ?
                       "(Match)" :
                       "(Mismatch)");
            }
        }
        else
        {
            printf("LMK04828 Write Reg[0x%04X] Failed!\r\n",
                   (uint16_t)addr);
        }

        return 0;
    }


    /*
     * --------------------------------------------------------
     * Flag-based READ
     *
     * lmk -r 0x003
     *
     * lmk -a 0x003 -l 3
     * --------------------------------------------------------
     */

    if (is_read || is_addr_set)
    {
        if (is_len_set && len > 1)
        {
            lmkRegDump((uint16_t)addr, len);
        }
        else
        {
            uint8_t rval = 0;

            if (lmk_spi_read((uint16_t)addr, &rval) == 0)
            {
                printf("LMK04828 Reg[0x%04X] = 0x%02X (%d)\r\n",
                       (uint16_t)addr,
                       rval,
                       (int)rval);
            }
            else
            {
                printf("LMK04828 Read Reg[0x%04X] Failed!\r\n",
                       (uint16_t)addr);
            }
        }

        return 0;
    }


    /*
     * --------------------------------------------------------
     * Positional commands
     * --------------------------------------------------------
     */

    if (optind < argc)
    {
        arg1 = argv[optind];

        arg2 = (optind + 1 < argc) ?
               argv[optind + 1] : NULL;

        arg3 = (optind + 2 < argc) ?
               argv[optind + 2] : NULL;


        /*
         * ----------------------------------------------------
         * lmk init
         * ----------------------------------------------------
         *
         * SPI itself is NOT initialized here.
         *
         * lmk_spi_init() is called from another file.
         *
         * Here we only configure LMK readback and verify ID.
         */

        if (strcmp(arg1, "init") == 0 ||
            strcmp(arg1, "reset") == 0)
        {
            uint8_t id_type;
            uint8_t id_prod_msb;
            uint8_t id_prod_lsb;

            printf("Initializing LMK04828...\r\n");

            if (lmk_spi_readback_init() < 0)
            {
                printf("LMK04828 readback initialization failed.\r\n");

                return -1;
            }

            if (lmk_spi_read(0x003, &id_type) < 0 ||
                lmk_spi_read(0x004, &id_prod_msb) < 0 ||
                lmk_spi_read(0x005, &id_prod_lsb) < 0)
            {
                printf("LMK04828 Device ID read failed.\r\n");

                return -1;
            }

            if (id_type == 0x06 &&
                id_prod_msb == 0xD0 &&
                id_prod_lsb == 0x5B)
            {
                printf("LMK04828 initialized successfully.\r\n");
                printf("Device ID: 06 D0 5B\r\n");

                return 0;
            }

            printf("LMK04828 Device ID mismatch.\r\n");
            printf("Read: %02X %02X %02X\r\n",
                   id_type,
                   id_prod_msb,
                   id_prod_lsb);

            return -1;
        }


        /*
         * ----------------------------------------------------
         * lmk read <addr> [len]
         * ----------------------------------------------------
         */

        else if (strcmp(arg1, "read") == 0 ||
                 strcmp(arg1, "r") == 0)
        {
            if (!arg2)
            {
                printf("Usage: lmk read <addr> [len]\r\n");

                return -1;
            }

            addr = (uint32_t)strtoul(
                        arg2,
                        NULL,
                        0);

            len = arg3 ?
                  (int)strtoul(arg3, NULL, 0) :
                  1;

            if (len > 1)
            {
                lmkRegDump(
                    (uint16_t)addr,
                    len);
            }
            else
            {
                uint8_t rval = 0;

                if (lmk_spi_read(
                        (uint16_t)addr,
                        &rval) == 0)
                {
                    printf(
                        "LMK04828 Reg[0x%04X] = 0x%02X (%d)\r\n",
                        (uint16_t)addr,
                        rval,
                        (int)rval);
                }
                else
                {
                    printf(
                        "LMK04828 Read Reg[0x%04X] Failed!\r\n",
                        (uint16_t)addr);
                }
            }

            return 0;
        }


        /*
         * ----------------------------------------------------
         * lmk write <addr> <val>
         * ----------------------------------------------------
         */

        else if (strcmp(arg1, "write") == 0 ||
                 strcmp(arg1, "w") == 0)
        {
            if (!arg2 || !arg3)
            {
                printf(
                    "Usage: lmk write <addr> <val>\r\n");

                return -1;
            }

            addr = (uint32_t)strtoul(
                        arg2,
                        NULL,
                        0);

            val = (uint32_t)strtoul(
                        arg3,
                        NULL,
                        0);

            {
                uint32_t frame =
                    ((addr & 0x1FFF) << 8) |
                    (val & 0xFF);

                if (lmk_spi_write(frame) == 0)
                {
                    uint8_t rval = 0;

                    printf(
                        "LMK04828 Write Reg[0x%04X] = 0x%02X: SUCCESS\r\n",
                        (uint16_t)addr,
                        (uint8_t)val);

                    if (lmk_spi_read(
                            (uint16_t)addr,
                            &rval) == 0)
                    {
                        printf(
                            "LMK04828 Readback: 0x%02X %s\r\n",
                            rval,
                            (rval == (uint8_t)val) ?
                            "(Match)" :
                            "(Mismatch)");
                    }
                }
                else
                {
                    printf(
                        "LMK04828 Write Reg[0x%04X] Failed!\r\n",
                        (uint16_t)addr);
                }
            }

            return 0;
        }


        /*
         * ----------------------------------------------------
         * lmk dump [addr] [len]
         * ----------------------------------------------------
         */

        else if (strcmp(arg1, "dump") == 0)
        {
            if (!arg2 ||
                strcmp(arg2, "all") == 0)
            {
                lmkRegDumpAll();
            }
            else
            {
                addr = (uint32_t)strtoul(
                            arg2,
                            NULL,
                            0);

                len = arg3 ?
                      (int)strtoul(arg3, NULL, 0) :
                      16;

                lmkRegDump(
                    (uint16_t)addr,
                    len);
            }

            return 0;
        }


        /*
         * ----------------------------------------------------
         * lmk <addr> [len]
         *
         * Example:
         *
         *     lmk 0x003
         *     lmk 0x100 16
         * ----------------------------------------------------
         */

        else
        {
            char *endp;

            addr = (uint32_t)strtoul(
                        arg1,
                        &endp,
                        0);

            if (endp != arg1)
            {
                len = arg2 ?
                      (int)strtoul(arg2, NULL, 0) :
                      1;

                if (len > 1)
                {
                    lmkRegDump(
                        (uint16_t)addr,
                        len);
                }
                else
                {
                    uint8_t rval = 0;

                    if (lmk_spi_read(
                            (uint16_t)addr,
                            &rval) == 0)
                    {
                        printf(
                            "LMK04828 Reg[0x%04X] = 0x%02X (%d)\r\n",
                            (uint16_t)addr,
                            rval,
                            (int)rval);
                    }
                    else
                    {
                        printf(
                            "LMK04828 Read Reg[0x%04X] Failed!\r\n",
                            (uint16_t)addr);
                    }
                }

                return 0;
            }

            printf("Unknown LMK command: %s\r\n",
                   arg1);

            return -1;
        }
    }

    return 0;
}
#include "afe.h"
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>

#include <linux/spi/spidev.h>

#include "TI/tiAfe79_afeGlobalConstants.h"
#include "TI/tiAfe79_afeLibGlobals.h"
#include "TI/tiAfe79_afeParameters.h"
#include "TI/tiAfe79_init.h"

static int spi_fd = -1;

void afeWaitMs(uint32_t ms)
{
    usleep(ms * 1000U);
}

int afe_spi_transfer(const uint8_t *tx, uint8_t *rx, uint32_t len)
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

    // printf("AFE SPI: %s mode=%u bits=%u speed=%u Hz\n",
    //        AFE_SPI_DEV, mode, bits, speed);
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

int init_afe(void)
{
    uint8_t ti_status;

    extern afe79InstDeviceInfo tiAfe79DeviceInfo_t[2];
    extern void init_tiAfe79DeviceInfo_t(void);

    if (afe_spi_init() != AFE_RET_OK)
    {
        fprintf(stderr, "AFE: failed to initialize Linux SPI interface\n");
        return AFE_RET_FAIL;
    }

    init_tiAfe79DeviceInfo_t();


    /* Enable AFE debug logging */
    // ti_afe79_setAfeLogLvl(&tiAfe79DeviceInfo_t[0], AFE_LOG_LEVEL_ERROR);    // AFE_LOG_LEVEL_DEBUG  AFE_LOG_LEVEL_ERROR

    //ti_status = ti_afe79_configAfeFromFileFormat0(&tiAfe79DeviceInfo_t[0], configFile, 0, 0);

    if (ti_status != TI_AFE_RET_EXEC_PASS)
    {
        fprintf(stderr, "AFE79xx bring-up failed\n");
        return AFE_RET_FAIL;
    }

    printf("AFE: TI AFE79xx bring-up completed successfully\n");
    return AFE_RET_OK;
}

static void run_affe7920(const char *configFile)
{
    uint8_t ti_status;
    extern afe79InstDeviceInfo tiAfe79DeviceInfo_t[2];
    extern void init_tiAfe79DeviceInfo_t(void);
    
    init_tiAfe79DeviceInfo_t();

    ti_status = ti_afe79_configAfeFromFileFormat0(&tiAfe79DeviceInfo_t[0], configFile, 0, 0);

    if (ti_status != TI_AFE_RET_EXEC_PASS)
    {
        fprintf(stderr, "AFE79xx bring-up failed\n");
        return AFE_RET_FAIL;
    }
    printf("AFE: TI AFE79xx bring-up completed successfully\n");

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
    " afe run <config_file>      Run AFE7920 bring-up using config file",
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
        printf("       afe run <config_file>\r\n");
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
            printf("       afe run <config_file>\r\n");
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
                return -1;
            }

            return -1;
        }
        /*
        * afe run <config_file>
        */
        else if (strcmp(arg1, "run") == 0)
        {
            if (arg2 == NULL || arg3 != NULL)
            {
                printf("Error: missing or invalid configuration file.\r\n");
                printf("Usage: afe run <config_file>\r\n");
                return -1;
            }

            run_affe7920(arg2);
            return 0;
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
        else
        {
            printf("Unknown command: %s\r\n", arg1);
            printf("Usage: afe -r <addr>\r\n");
            printf("       afe -a <addr> [-l <len>]\r\n");
            printf("       afe -w <addr> -v <val>\r\n");
            printf("       afe read <addr> [len]\r\n");
            printf("       afe write <addr> <val>\r\n");
            printf("       afe run <config_file>\r\n");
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
    printf("       afe run <config_file>\r\n");

    return -1;
}
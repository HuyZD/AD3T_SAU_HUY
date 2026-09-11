#include "afe_spi.h"
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>

#include <linux/spi/spidev.h>
 
/*=========================================================
 * Private Variables
 *========================================================*/
static int spi_fd = -1;

static uint8_t spi_mode = SPI_MODE_0;
static uint8_t spi_bits = SPI_DEFAULT_BITS;
static uint32_t spi_speed = 1000000;

static int spi_initialized = 0;

/*=========================================================
 * Private Function
 *========================================================*/
static int spi_transfer(const uint8_t *tx,
                        uint8_t *rx,
                        uint32_t len)
{
    struct spi_ioc_transfer tr;

    if (!spi_initialized)
    {
        fprintf(stderr, "SPI is not initialized\n");
        return -1;
    }

    memset(&tr, 0, sizeof(tr));

    tr.tx_buf = (unsigned long)tx;
    tr.rx_buf = (unsigned long)rx;

    tr.len = len;
    tr.speed_hz = spi_speed;
    tr.bits_per_word = spi_bits;
    tr.delay_usecs = 0;

    if (ioctl(spi_fd, SPI_IOC_MESSAGE(1), &tr) < 1)
    {
        perror("SPI_IOC_MESSAGE");
        return -1;
    }

    return 0;
}

/*=========================================================
 * Public Functions
 *========================================================*/

int spi_init(const char *device,
             uint32_t speed,
             uint8_t mode)
{
    int ret;

    if (spi_initialized)
    {
        fprintf(stderr, "SPI already initialized\n");
        return 0;
    }

    spi_mode = mode;
    spi_speed = speed;

    spi_fd = open(device, O_RDWR);

    if (spi_fd < 0)
    {
        perror("open");
        return -1;
    }

    ret = ioctl(spi_fd, SPI_IOC_WR_MODE, &spi_mode);
    if (ret < 0)
    {
        perror("SPI_IOC_WR_MODE");
        goto error;
    }

    ret = ioctl(spi_fd, SPI_IOC_RD_MODE, &spi_mode);
    if (ret < 0)
    {
        perror("SPI_IOC_RD_MODE");
        goto error;
    }

    ret = ioctl(spi_fd, SPI_IOC_WR_BITS_PER_WORD, &spi_bits);
    if (ret < 0)
    {
        perror("SPI_IOC_WR_BITS_PER_WORD");
        goto error;
    }

    ret = ioctl(spi_fd, SPI_IOC_RD_BITS_PER_WORD, &spi_bits);
    if (ret < 0)
    {
        perror("SPI_IOC_RD_BITS_PER_WORD");
        goto error;
    }

    ret = ioctl(spi_fd, SPI_IOC_WR_MAX_SPEED_HZ, &spi_speed);
    if (ret < 0)
    {
        perror("SPI_IOC_WR_MAX_SPEED_HZ");
        goto error;
    }

    ret = ioctl(spi_fd, SPI_IOC_RD_MAX_SPEED_HZ, &spi_speed);
    if (ret < 0)
    {
        perror("SPI_IOC_RD_MAX_SPEED_HZ");
        goto error;
    }

    spi_initialized = 1;

    printf("\n");
    printf("=================================\n");
    printf(" SPI Initialized\n");
    printf("=================================\n");
    printf("Device : %s\n", device);
    printf("Mode   : %u\n", spi_mode);
    printf("Bits   : %u\n", spi_bits);
    printf("Speed  : %u Hz\n", spi_speed);
    printf("=================================\n");

    return 0;

error:

    close(spi_fd);

    spi_fd = -1;

    return -1;
}

void spi_deinit(void)
{
    if (!spi_initialized)
        return;

    close(spi_fd);

    spi_fd = -1;

    spi_initialized = 0;
}

int spi_write(uint16_t addr,
              uint8_t data)
{
    uint8_t tx[4] = {0};
    uint8_t rx[4] = {0};

    /*
     * TODO
     * Build AFE7920 SPI Write Frame
     */

    (void)addr;
    (void)data;

    return spi_transfer(tx, rx, sizeof(tx));
}

int spi_read(uint16_t addr,
             uint8_t *data)
{
    uint8_t tx[4] = {0};
    uint8_t rx[4] = {0};

    /*
     * TODO
     * Build AFE7920 SPI Read Frame
     */

    (void)addr;

    if (spi_transfer(tx, rx, sizeof(tx)) != 0)
        return -1;

    /*
     * TODO
     * Parse returned data
     */

    if (data != NULL)
        *data = rx[3];

    return 0;
}


#define AFE_CHIP_ID_REG     0x0000      /* TODO: thay bằng địa chỉ Chip ID thực tế */
#define TEST_REG_ADDR       0x1234      /* TODO: thay bằng thanh ghi R/W thực tế */

int spi_rw_test(void)
{
    uint8_t chip_id;
    uint8_t rx_value;

    uint8_t tx_value[] =
    {
        0x00,
        0x55,
        0xAA,
        0x5A,
        0xA5,
        0xFF
    };

    int i;
    int ret = -1;

    printf("\n=====================================\n");
    printf("        AFE7920 SPI TEST\n");
    printf("=====================================\n");

    if (spi_init("/dev/spidev2.0",
                 1000000,
                 SPI_MODE_0) != 0)
    {
        printf("Init SPI : FAIL\n");
        goto cleanup;
    }

    printf("Init SPI : PASS\n");

    /***************************************************
     * Step 1 : Read Chip ID
     ***************************************************/
    if (spi_read(AFE_CHIP_ID_REG, &chip_id) != 0)
    {
        printf("Read Chip ID : FAIL\n");
        goto cleanup;
    }

    printf("Chip ID = 0x%02X\n", chip_id);

    /***************************************************
     * Step 2 : Register Write / Read Test
     ***************************************************/
    printf("\nRegister R/W Test\n");

    for (i = 0; i < sizeof(tx_value) / sizeof(tx_value[0]); i++)
    {
        printf("Write 0x%02X ... ", tx_value[i]);

        if (spi_write(TEST_REG_ADDR, tx_value[i]) != 0)
        {
            printf("FAIL (Write Error)\n");
            goto cleanup;
        }

        if (spi_read(TEST_REG_ADDR, &rx_value) != 0)
        {
            printf("FAIL (Read Error)\n");
            goto cleanup;
        }

        if (rx_value != tx_value[i])
        {
            printf("FAIL (Write = 0x%02X, Read = 0x%02X)\n",
                   tx_value[i], rx_value);
            goto cleanup;
        }

        printf("PASS\n");
    }

    printf("\n=====================================\n");
    printf("AFE7920 SPI TEST PASS\n");
    printf("=====================================\n");

    ret = 0;

cleanup:

    spi_deinit();

    return ret;
}
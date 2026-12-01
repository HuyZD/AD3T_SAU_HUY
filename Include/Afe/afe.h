#ifndef AFE_H
#define AFE_H

#include <stdint.h>

#define CONFIG_AFE  "/data/AD3T_SAU_AFE7920.txt"

/*=========================================================
 * AFE SPI Configuration
 *=========================================================*/

#define AFE_SPI_DEV      "/dev/spidev2.1"
#define AFE_SPI_MODE     0
#define AFE_SPI_BITS     8
#define AFE_SPI_SPEED    1000000


/*=========================================================
 * AFE Poll Configuration
 *=========================================================*/

#define AFE_POLL_INTERVAL_MS   1
#define AFE_POLL_TIMEOUT_MS    1000

/* Return values */
#define AFE_RET_OK               0
#define AFE_RET_FAIL             (-1)
#define AFE_RET_UNSUPPORTED      (-2)
/*=========================================================
 * SPI Initialization / Deinitialization
 *=========================================================*/

/*
 * Initialize AFE SPI interface.
 *
 * Return:
 *   0  : success
 *  -1  : error
 */
int afe_spi_init(void);


/*
 * Deinitialize AFE SPI interface.
 */
void afe_spi_deinit(void);

int afe_spi_transfer(const uint8_t *tx, uint8_t *rx, uint32_t len);

/*=========================================================
 * AFE Register Access
 *=========================================================*/

/*
 * Read one AFE register.
 *
 * addr : 16-bit register address
 * data : returned register value
 *
 * Return:
 *   0  : success
 *  -1  : error
 */
int afe_read_reg(uint16_t addr, uint8_t *data);


/*
 * Write one AFE register.
 *
 * addr : 16-bit register address
 * data : register value
 *
 * Return:
 *   0  : success
 *  -1  : error
 */
int afe_write_reg(uint16_t addr, uint8_t data);


/*=========================================================
 * AFE Device ID
 *=========================================================*/

/*
 * Read AFE device ID / vendor information.
 *
 * Return:
 *   0  : success
 *  -1  : error or ID mismatch
 */
int afe_read_id(void);

/* Run TI CAFE79xx V2.5 configuration sequence using ./AFE.txt. */
int init_afe(void);

void afeWaitMs(uint32_t ms);

#endif /* AFE_H */
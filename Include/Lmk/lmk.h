#ifndef __LMK04828_H__
#define __LMK04828_H__

#include <stdint.h>
#define CONFIG_LMK  "/data/AD3T_SAU_LMK04828.txt"

/*
 * Initialize SPI interface for LMK04828.
 *
 * Opens:
 *     /dev/spidev1.0
 *
 * Configures:
 *     SPI mode       : 0
 *     Bits per word  : 8
 *     SPI speed      : 1 MHz
 *
 * Return:
 *     0  : success
 *    -1  : error
 */
int lmk_spi_init(void);


/*
 * Close LMK SPI device.
 *
 * Should be called when LMK communication is finished.
 */
void lmk_spi_close(void);


/*
 * Write one 24-bit SPI frame to LMK04828.
 *
 * Example:
 *
 *     lmk_spi_write(0x014933);
 *
 * sends:
 *
 *     0x01 0x49 0x33
 *
 * Return:
 *     0  : success
 *    -1  : error
 */
int lmk_spi_write(uint32_t value);


/*
 * Read one 8-bit LMK register.
 *
 * Example:
 *
 *     uint8_t value;
 *     lmk_spi_read(0x003, &value);
 *
 * Return:
 *     0  : success
 *    -1  : error
 */
int lmk_spi_read(uint16_t addr, uint8_t *value);


/*
 * Configure LMK04828 SPI readback.
 *
 * Writes:
 *
 *     R0x149 = 0x33
 *
 * This configures CLKin_SEL1 for SPI readback.
 *
 * Return:
 *     0  : success
 *    -1  : error
 */
int lmk_spi_readback_init(void);


/*
 * Read LMK04828 Device ID.
 *
 * Expected:
 *
 *     R003 = 0x06
 *     R004 = 0xD0
 *     R005 = 0x5B
 *
 * Return:
 *     0  : ID correct
 *    -1  : communication error
 *    -2  : ID mismatch
 */
int lmk_read_id(void);


/*
 * Complete initial LMK04828 test.
 *
 * 1. Initialize SPI
 * 2. Configure SPI readback
 * 3. Read LMK ID
 *
 * Return:
 *     0  : success
 *    -1  : error
 */
int init_lmk(void);

extern char *LMKHelp[];

int LMK(int argc, char *argv[]);
#endif /* __LMK04828_H__ */
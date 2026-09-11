#ifndef __AFE_SPI_H__
#define __AFE_SPI_H__

#include <stdint.h>

/* Default configuration */
#define SPI_DEFAULT_BITS     8

/* Public API */
int spi_init(const char *device,
             uint32_t speed,
             uint8_t mode);

void spi_deinit(void);

int spi_write(uint16_t addr,
              uint8_t data);

int spi_read(uint16_t addr,
             uint8_t *data);
int spi_rw_test(void);

#endif
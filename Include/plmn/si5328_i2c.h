#include "xparameters.h"
#include "stdint.h"

typedef uint8_t AddressType;

#define si5328_PAGE_SIZE			16
#define si5328_I2C_DEVICE_ID		XPAR_PSU_I2C_1_DEVICE_ID
#define si5328_I2C_CLK_RATE			100000/2

#define si5328_I2C_SLAVE_ADDR		0x69


uint32_t si5328_I2cInit(void);
uint32_t MuxInitChannel(uint16_t MuxIicAddr, uint8_t WriteBuffer);
uint32_t si5328_WriteReg8Bit(uint16_t u16RegAddr, uint8_t u8RegVal);
uint32_t si5328_WriteReg16Bit(uint16_t u16RegAddr, uint16_t u16RegVal);
uint32_t si5328_WriteReg32Bit(uint16_t u16RegAddr, uint32_t u32RegVal);
uint8_t si5328_ReadReg8Bit(uint16_t u16RegAddr);
uint16_t si5328_ReadReg16Bit(uint16_t u16RegAddr);
uint32_t si5328_ReadReg32Bit(uint16_t u16RegAddr);

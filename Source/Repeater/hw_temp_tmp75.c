#include <sys/stat.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/types.h>
#include <linux/i2c.h>
#include <linux/i2c-dev.h>

#include "config.h"
#include "genlib.h"
#include "repeater.h"

#define PORT_A                    1
#define PORT_B                    2
#define PORT_C                    3

static int	temp_offset = 0;

/* for I2C */
// Global file descriptor used to talk to the I2C bus:
int i2c_fd = -1;
const char *i2c_fname = "/dev/i2c-2";



// Returns a new file descriptor for communicating with the I2C bus:
int i2c_init(void)
{
    if ((i2c_fd = open(i2c_fname, O_RDWR)) < 0) {
        char err[200];
        sprintf(err, "open('%s') in i2c_init", i2c_fname);
        perror(err);
        return -1;
    }

    // NOTE we do not call ioctl with I2C_SLAVE here because we always use the I2C_RDWR ioctl operation to do
    // writes, reads, and combined write-reads. I2C_SLAVE would be used to set the I2C slave address to communicate
    // with. With I2C_RDWR operation, you specify the slave address every time. There is no need to use normal write()
    // or read() syscalls with an I2C device which does not support SMBUS protocol. I2C_RDWR is much better especially
    // for reading device registers which requires a write first before reading the response.

    return i2c_fd;
}

void i2c_close(void)
{
    close(i2c_fd);
}

// Write to an I2C slave device's register:
int i2c_write(uint8_t slave_addr, uint8_t reg, uint8_t data)
{
    int retval;
    uint8_t outbuf[2];

    struct i2c_msg msgs[1];
    struct i2c_rdwr_ioctl_data msgset[1];

    outbuf[0] = reg;
    outbuf[1] = data;

    msgs[0].addr = slave_addr;
    msgs[0].flags = 0;
    msgs[0].len = 2;
    msgs[0].buf = outbuf;

    msgset[0].msgs = msgs;
    msgset[0].nmsgs = 1;

    if (ioctl(i2c_fd, I2C_RDWR, &msgset) < 0) {
        perror("ioctl(I2C_RDWR) in i2c_write");
        return -1;
    }

    return 0;
}

// Read the given I2C slave device's register and return the read value in `*result`:
// int i2c_read(uint8_t slave_addr, uint8_t reg, uint32_t *result)
// {
//     int retval;
//     uint8_t outbuf[1];
//     uint32_t inbuf[1];
//     struct i2c_msg msgs[2];
//     struct i2c_rdwr_ioctl_data msgset[1];

//     msgs[0].addr = slave_addr;
//     msgs[0].flags = 0;
//     msgs[0].len = 1;
//     msgs[0].buf = outbuf;

//     msgs[1].addr = slave_addr;
//     msgs[1].flags = I2C_M_RD | I2C_M_NOSTART;
//     msgs[1].len = 1;
//     msgs[1].buf = inbuf;

//     msgset[0].msgs = msgs;
//     msgset[0].nmsgs = 2;

//     outbuf[0] = reg;

//     inbuf[0] = 0;

//     *result = 0;
//     if (ioctl(i2c_fd, I2C_RDWR, &msgset) < 0) {
//         perror("ioctl(I2C_RDWR) in i2c_read");
//         return -1;
//     }

//     //printf("value is 0x%x\n", inbuf[0]);
//     *result = inbuf[0];
//     return 0;
// }
int i2c_read(uint8_t slave_addr, uint8_t reg, uint32_t *result)
{
    uint8_t outbuf[1];
    uint8_t in_byte; // Use a safe, single-byte buffer for the read operation.
    struct i2c_msg msgs[2];
    struct i2c_rdwr_ioctl_data msgset; // No array needed

    // === FIX 1: Always memset structs to zero before use ===
    // This will fix the "points to uninitialised byte(s)" error reported by Valgrind.
    memset(&msgs, 0, sizeof(msgs));
    memset(&msgset, 0, sizeof(msgset));

    outbuf[0] = reg;

    // Message 1: Write the address of the register to be read
    msgs[0].addr = slave_addr;
    msgs[0].flags = 0; // Write
    msgs[0].len = 1;
    msgs[0].buf = outbuf;

    // Message 2: Read data from that register
    msgs[1].addr = slave_addr;
    msgs[1].flags = I2C_M_RD | I2C_M_NOSTART; // Read
    msgs[1].len = 1;          // Read only a single byte
    msgs[1].buf = &in_byte;   // Read into the safe 1-byte buffer

    msgset.msgs = msgs;
    msgset.nmsgs = 2;

    if (ioctl(i2c_fd, I2C_RDWR, &msgset) < 0) {
        perror("ioctl(I2C_RDWR) in i2c_read");
        return -1;
    }

    // === FIX 2: Assign the result safely ===
    // Assign 0 to result first to ensure the upper bytes are always zero.
    *result = 0;
    // Then assign the read byte. C will handle the type promotion correctly.
    *result = in_byte; 
    
    return 0;
}

// int	getTempSensor()
// {
// 	signed char buf[2];
// 	i2c_init();
// 	i2c_read(0x48, 0x00, buf);
// 	//printf("Temp:0x%02x%02x\n",buf[0],buf[1]);
// 	//printf("Temp: %d\n",buf[0]);
// 	//i2c_read(0x48, 0x01, buf);
// 	//printf("Temp:0x%02x%02x\n",buf[0],buf[1]);
// 	//i2c_read(0x48, 0x02, buf);
// 	//printf("Temp:0x%02x%02x\n",buf[0],buf[1]);
// 	//i2c_read(0x48, 0x03, buf);
// 	//printf("Temp:0x%02x%02x\n",buf[0],buf[1]);
// 	i2c_close();
	
// 	return (int)buf[0];
// }


// Rewrite i2c_read to correctly read the right number of bytes into the correct data type
// It should read into a `uint8_t` buffer, not a `uint32_t`
int i2c_read_bytes(uint8_t slave_addr, uint8_t reg, uint8_t *dest, uint16_t len)
{
    struct i2c_msg msgs[2];
    struct i2c_rdwr_ioctl_data msgset; // No array needed
    uint8_t outbuf[1];

    // Always memset before use
    memset(&msgs, 0, sizeof(msgs));
    memset(&msgset, 0, sizeof(msgset));

    outbuf[0] = reg;

    // Message 1: Write the address of the register to be read
    msgs[0].addr = slave_addr;
    msgs[0].flags = 0; // Write
    msgs[0].len = 1;
    msgs[0].buf = outbuf;

    // Message 2: Read data from that register
    msgs[1].addr = slave_addr;
    msgs[1].flags = I2C_M_RD; // Read
    msgs[1].len = len;        // Read the requested number of bytes
    msgs[1].buf = dest;       // Read directly into the destination buffer

    msgset.msgs = msgs;
    msgset.nmsgs = 2;

    if (ioctl(i2c_fd, I2C_RDWR, &msgset) < 0) {
        perror("ioctl(I2C_RDWR) in i2c_read_bytes");
        return -1;
    }

    return 0;
}

// Rewrite the getTempSensor function
int getTempSensor()
{
    signed char temp_value = 0;
    uint8_t read_buf[2]; // Use uint8_t for reading

    i2c_init();
    
    // Read 2 bytes from register 0x00
    if (i2c_read_bytes(0x48, 0x00, read_buf, 2) == 0) {
        // The TMP75 temperature sensor typically returns a 12-bit value
        // The first byte is the integer part
        temp_value = (signed char)read_buf[0];
        // The second byte contains the fractional part (if it needs to be processed)
    } else {
         // Handle the error
         temp_value = -127; // Error value
    }

    i2c_close();
    
    return (int)temp_value;
}
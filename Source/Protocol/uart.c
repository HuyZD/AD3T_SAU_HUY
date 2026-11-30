<<<<<<< HEAD
#include <stdint.h>
#include "stddefs.h"
#include "uart.h"
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <termios.h>



static UART_DEV_NAME uart_dev_name[UART_DEV_MAX] = {
    "/dev/ttyO1",  // UART_MU_SAU
    "/dev/ttyO2",  // UART_DAU
    "/dev/ttyO4",  // UART_MODEM
    "/dev/ttyO5",  // UART_MODEM
};



// This array is used for file descriptors each for one UART device.
static int uart_dev_fd[UART_DEV_MAX] = {-1, -1, -1, -1};

// This array is used for file descriptors each for one UART type.
// Serveral FDs can be the same uart_dev_fd
static int uart_fd[UART_NUM] = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};

UART_DEV_NAME uart_names[UART_NUM] = 
{
    "CLI", "MU", "SAU1", "SAU2", "SAU3", "SAU4", "DAU1", "DAU2", "DAU3", "PVT", "MOD", "MODAT"
};

// static UART_PORT type_to_port[UART_NUM] =
//    {
//         UART_CLI,          // UART_CLI = 0,             
//         UART_PORT_MU,      // UART_MU  = 1,             
//         UART_SAU_SL1,      // UART_SAU_SL1 = 2,         
//         UART_SAU_SL2,      // UART_SAU_SL2 = 3,         
//         UART_SAU_SL3,      // UART_SAU_SL3 = 4,        
//         UART_SAU_SL4,      // UART_SAU_SL4 = 5,                 
//         UART_DAU_1,        // UART_DAU_1 = 6,           
//         UART_DAU_1,        // UART_DAU_2 = 7,           
//         UART_DAU_1,        // UART_DAU_3 = 8,       
//         UART_PVT,          // UART_PVT = 9,      
//         UART_UNDEFINED,    // UART_MODEM = 10,           
//         UART_UNDEFINED,   // UART_MODEM_AT = 11,
//    };

static UART_PORT type_to_port[UART_NUM] = {
        UART_UNDEFINED,   // UART_CLI = 0,             
        UART_PORT_MU,     // UART_MU  = 1,             
        UART_UNDEFINED,   // UART_SAU_SL1 = 2,         
        UART_UNDEFINED,   // UART_SAU_SL2 = 3,         
        UART_UNDEFINED,   // UART_SAU_SL3 = 4,        
        UART_UNDEFINED,   // UART_SAU_SL4 = 5,                 
        UART_PORT_MNO_0,  // UART_DAU_1 = 6,           
        UART_PORT_MNO_1,  // UART_DAU_2 = 7,           
        UART_PORT_MNO_2,  // UART_DAU_3 = 8,       
        UART_PORT_PVT,    // UART_PVT = 9,      
        UART_UNDEFINED,   // UART_MODEM = 10,  
        UART_UNDEFINED    // UART_MODEM_AT = 11,
};

static void logUartStr(UART_TYPE uart_index, u8 *buf, int len, bool read);
static void logUart(UART_TYPE uart_index, u8 *buf, int len, bool read);

int uartGetFd(UART_TYPE idx)
{
    if (idx < 0 || idx >= UART_NUM)
        return -1;

    return uart_fd[idx];
}


static int init_UartDev(void) 
{
	int index;
	struct termios tty; 

    // Initialize the file descriptors for each UART device.
    for (index = 0; index < UART_DEV_MAX; index++) {
		//printf("Initializing UART device %s...\r\n", uart_dev_name[index]);

		// Open UART device
		uart_dev_fd[index] = open(uart_dev_name[index], O_RDWR | O_NOCTTY | O_SYNC);
		if (uart_dev_fd[index] < 0) {
				perror("Failed to open UART device");
				return -1;
		}

        if (tcgetattr(uart_dev_fd[index], &tty) != 0) {
          fprintf(stderr, "tcgetattr: %s\n", strerror(errno));
          close(uart_dev_fd[index]);
          uart_dev_fd[index] = -1;
          return -1;
        }    

        /*
        * Input/output baud rate is 115200
        */
        cfsetispeed(&tty, B115200);
        cfsetospeed(&tty, B115200);

        //cfsetispeed(&tty, B921600);
        //cfsetospeed(&tty, B921600);

        /*
        * 8 data bits
        */
        tty.c_cflag &= ~CSIZE;
        tty.c_cflag |= CS8;

        /*
        * No parity
        */
        tty.c_cflag &= ~PARENB;

        /*
        * 1 stop bit
        */
        tty.c_cflag &= ~CSTOPB;

        /*
        * No hardware flow control
        */
        tty.c_cflag &= ~CRTSCTS;

        /*
        * Enable receiver
        * Ignore modem control lines
        */
        tty.c_cflag |= (CLOCAL | CREAD);

        /*
        * Raw input/output mode
        */
        tty.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);

        tty.c_iflag &= ~(IXON | IXOFF | IXANY);

        tty.c_oflag &= ~OPOST;

        /*
        * read() behavior:
        *
        * VMIN = 0
        * VTIME = 10 -> 1 second timeout
        *
        * read() returns when data is available or timeout occurs.
        */
        tty.c_cc[VMIN]  = 0;
        tty.c_cc[VTIME] = 10;

        // tty.c_cc[VMIN]  = 1: for reading, wait until at least one character arrives
        //tty.c_cc[VMIN]  = 1;
        //tty.c_cc[VTIME] = 0;

        /*
        * Apply configuration
        */
        if (tcsetattr(uart_dev_fd[index], TCSANOW, &tty) != 0) {
            fprintf(stderr, "tcsetattr: %s\n", strerror(errno));
            close(uart_dev_fd[index]);
            uart_dev_fd[index] = -1;
            return -1;
        }

        /*
        * Flush old data
        */
        tcflush(uart_dev_fd[index], TCIOFLUSH);
    }

    return 0;
}

int init_Uart(void)
{
    int res;

    // Initialize the UART devices
    res = init_UartDev();

    if (res == 0)
    {
        // Map the file descriptor for UART to its device as
        // several UART file descriptors share the same device
        uart_fd[UART_CLI] = STDOUT_FILENO; // stdout for CLI/LMT uart_dev_fd[UART_DEV_CLI];
        uart_fd[UART_MU] = uart_dev_fd[UART_DEV_MU_SAU];
        uart_fd[UART_SAU_SL1] = uart_dev_fd[UART_DEV_MU_SAU];
        uart_fd[UART_SAU_SL2] = uart_dev_fd[UART_DEV_MU_SAU];
        uart_fd[UART_SAU_SL3] = uart_dev_fd[UART_DEV_MU_SAU];
        uart_fd[UART_SAU_SL4] = uart_dev_fd[UART_DEV_MU_SAU];
        uart_fd[UART_DAU_1] = uart_dev_fd[UART_DEV_DAU];
        uart_fd[UART_DAU_2] = uart_dev_fd[UART_DEV_DAU];
        uart_fd[UART_DAU_3] = uart_dev_fd[UART_DEV_DAU];
        uart_fd[UART_PVT] = uart_dev_fd[UART_DEV_DAU];
        uart_fd[UART_MODEM] = uart_dev_fd[UART_DEV_MODEM];
        uart_fd[UART_MODEM_AT] = uart_dev_fd[UART_DEV_MODEM_AT];
    }  

    return res;
}

int uartWrites(UART_TYPE uart_index, u8 *buf, int len)
{
    UART_PORT port;
    size_t written = 0U;

    if (uart_index < 0 || uart_index >= UART_NUM || buf == NULL || len < 0)
        return -1;
    if (uart_fd[uart_index] < 0)
        return -1;

    port = type_to_port[uart_index];
    if (port != UART_UNDEFINED)
        uartSel(port, UART_TX);

    while (written < (size_t)len) {
        ssize_t n = write(uart_fd[uart_index], buf + written,
                          (size_t)len - written);
        if (n < 0) {
            if (errno == EINTR)
                continue;
            return -1;
        }
        if (n == 0)
            return -1;
        written += (size_t)n;
    }

    if (len > 0)
        logUart(uart_index, buf, len, false);

    return 0;
}

int uartWriteStr(UART_TYPE uart_index, u8 *buf, int len)
{
    UART_PORT port;
    size_t written = 0U;

    if (uart_index < 0 || uart_index >= UART_NUM || buf == NULL || len < 0)
        return -1;
    if (uart_fd[uart_index] < 0)
        return -1;

    port = type_to_port[uart_index];
    if (port != UART_UNDEFINED)
        uartSel(port, UART_TX);

    while (written < (size_t)len) {
        ssize_t n = write(uart_fd[uart_index], buf + written,
                          (size_t)len - written);
        if (n < 0) {
            if (errno == EINTR)
                continue;
            return -1;
        }
        if (n == 0)
            return -1;
        written += (size_t)n;
    }

    if (len > 0)
        logUartStr(uart_index, buf, len, false);

    return 0;
}

int uartReads(UART_TYPE uart_index, u8 *buf, int len)
{
    UART_PORT port;
    ssize_t n;

    if (uart_index < 0 || uart_index >= UART_NUM || buf == NULL || len < 0)
        return -1;
    if (uart_fd[uart_index] < 0)
        return -1;
    if (len == 0)
        return 0;

    port = type_to_port[uart_index];
    if (port != UART_UNDEFINED)
        uartSel(port, UART_RX);

    do {
        n = read(uart_fd[uart_index], buf, (size_t)len);
    } while (n < 0 && errno == EINTR);

    if (n > 0)
        logUart(uart_index, buf, (int)n, true);

    return (int)n; /* 0 means UART timeout; -1 means UART error. */
}

char uartRead(UART_TYPE uart_index)
{
    char c = 0;
    UART_PORT port;
    int ret;

    /* Check UART index */
    if (uart_index < 0 || uart_index >= UART_NUM ||
        uart_fd[uart_index] < 0)
    {
        return -1;
    }

    /* Select UART port */
    port = type_to_port[uart_index];
    if (port != UART_UNDEFINED)
        uartSel(port, UART_RX);

    /* Read 1 byte */
    ret = uartReads(uart_index, (u8 *)&c, 1);

    if (ret == 1)
    {
        logUart(uart_index, (u8 *)&c, 1, true);
        return c;
    }

    if (ret == 0)
    {
        /* Timeout */
        return -2;
    }

    /* Read error */
    return -1;
}

char* uartName(UART_TYPE uart_index)
{
    if (uart_index < 0 || uart_index >= UART_NUM)
        return "UNKNOWN";

    return uart_names[uart_index];
}

static void logUart(UART_TYPE uart_index, u8 *buf, int len, bool read)
{
  printf("%s [%s]:", (read?"-->":"<--"), uart_names[uart_index]);
  for (int i = 0; i < len; i++)
  {
    printf("0x%02x ", buf[i]);
  }
  printf("\\r\\n");
}

static void logUartStr(UART_TYPE uart_index, u8 *buf, int len, bool read)
{  
	printf("%s [%s]:", (read?"-->":"<--"), uart_names[uart_index]);
	for (int i = 0; i < len; i++)
	{
		printf("%c", buf[i]);
	}
	printf("\r\n");
}

// void uartTest()
// {
//     int uartIndex = UART_DAU_1;
//     char testStr = 0xAA;
//     char receiverStr = 0xAA;

//     while (1)
//     {
//         // Write 
//         uartWrites(uartIndex, &testStr, 1);

//         // Read again
//         receiverStr = uartRead();

//         printf("-> %c\n", receiverStr);
//         sleep(1);
//     }
// }
=======
#include <stdint.h>
#include "stddefs.h"
#include "uart.h"
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <termios.h>



static UART_DEV_NAME uart_dev_name[UART_DEV_MAX] = {
    "/dev/ttyO1",  // UART_MU_SAU
    "/dev/ttyO2",  // UART_DAU
    "/dev/ttyO4",  // UART_MODEM
    "/dev/ttyO5",  // UART_MODEM
};



// This array is used for file descriptors each for one UART device.
static int uart_dev_fd[UART_DEV_MAX] = {-1, -1, -1, -1};

// This array is used for file descriptors each for one UART type.
// Serveral FDs can be the same uart_dev_fd
static int uart_fd[UART_NUM] = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};

UART_DEV_NAME uart_names[UART_NUM] = 
{
    "CLI", "MU", "SAU1", "SAU2", "SAU3", "SAU4", "DAU1", "DAU2", "DAU3", "PVT", "MOD", "MODAT"
};

// static UART_PORT type_to_port[UART_NUM] =
//    {
//         UART_CLI,          // UART_CLI = 0,             
//         UART_PORT_MU,      // UART_MU  = 1,             
//         UART_SAU_SL1,      // UART_SAU_SL1 = 2,         
//         UART_SAU_SL2,      // UART_SAU_SL2 = 3,         
//         UART_SAU_SL3,      // UART_SAU_SL3 = 4,        
//         UART_SAU_SL4,      // UART_SAU_SL4 = 5,                 
//         UART_DAU_1,        // UART_DAU_1 = 6,           
//         UART_DAU_1,        // UART_DAU_2 = 7,           
//         UART_DAU_1,        // UART_DAU_3 = 8,       
//         UART_PVT,          // UART_PVT = 9,      
//         UART_UNDEFINED,    // UART_MODEM = 10,           
//         UART_UNDEFINED,   // UART_MODEM_AT = 11,
//    };

static UART_PORT type_to_port[UART_NUM] = {
        UART_UNDEFINED,   // UART_CLI = 0,             
        UART_PORT_MU,     // UART_MU  = 1,             
        UART_UNDEFINED,   // UART_SAU_SL1 = 2,         
        UART_UNDEFINED,   // UART_SAU_SL2 = 3,         
        UART_UNDEFINED,   // UART_SAU_SL3 = 4,        
        UART_UNDEFINED,   // UART_SAU_SL4 = 5,                 
        UART_PORT_MNO_0,  // UART_DAU_1 = 6,           
        UART_PORT_MNO_1,  // UART_DAU_2 = 7,           
        UART_PORT_MNO_2,  // UART_DAU_3 = 8,       
        UART_PORT_PVT,    // UART_PVT = 9,      
        UART_UNDEFINED,   // UART_MODEM = 10,  
        UART_UNDEFINED    // UART_MODEM_AT = 11,
};

static void logUartStr(UART_TYPE uart_index, u8 *buf, int len, bool read);
static void logUart(UART_TYPE uart_index, u8 *buf, int len, bool read);

int UART_GetFd(UART_TYPE idx)
{
    if (idx < 0 || idx >= UART_NUM)
        return -1;

    return uart_fd[idx];
}


int init_UartDev(void) 
{
	int index;
	struct termios tty; 

    // Initialize the file descriptors for each UART device.
    for (index = 0; index < UART_DEV_MAX; index++) {
		//printf("Initializing UART device %s...\r\n", uart_dev_name[index]);

		// Open UART device
		uart_dev_fd[index] = open(uart_dev_name[index], O_RDWR | O_NOCTTY | O_SYNC);
		if (uart_dev_fd[index] < 0) {
				perror("Failed to open UART device");
				return -1;
		}

        if (tcgetattr(uart_dev_fd[index], &tty) != 0) {
          fprintf(stderr, "tcgetattr: %s\n", strerror(errno));
          close(uart_dev_fd[index]);
          uart_dev_fd[index] = -1;
          return -1;
        }    

        /*
        * Input/output baud rate is 115200
        */
        cfsetispeed(&tty, B115200);
        cfsetospeed(&tty, B115200);

        //cfsetispeed(&tty, B921600);
        //cfsetospeed(&tty, B921600);

        /*
        * 8 data bits
        */
        tty.c_cflag &= ~CSIZE;
        tty.c_cflag |= CS8;

        /*
        * No parity
        */
        tty.c_cflag &= ~PARENB;

        /*
        * 1 stop bit
        */
        tty.c_cflag &= ~CSTOPB;

        /*
        * No hardware flow control
        */
        tty.c_cflag &= ~CRTSCTS;

        /*
        * Enable receiver
        * Ignore modem control lines
        */
        tty.c_cflag |= (CLOCAL | CREAD);

        /*
        * Raw input/output mode
        */
        tty.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);

        tty.c_iflag &= ~(IXON | IXOFF | IXANY);

        tty.c_oflag &= ~OPOST;

        /*
        * read() behavior:
        *
        * VMIN = 0
        * VTIME = 10 -> 1 second timeout
        *
        * read() returns when data is available or timeout occurs.
        */
        tty.c_cc[VMIN]  = 0;
        tty.c_cc[VTIME] = 10;

        // tty.c_cc[VMIN]  = 1: for reading, wait until at least one character arrives
        //tty.c_cc[VMIN]  = 1;
        //tty.c_cc[VTIME] = 0;

        /*
        * Apply configuration
        */
        if (tcsetattr(uart_dev_fd[index], TCSANOW, &tty) != 0) {
            fprintf(stderr, "tcsetattr: %s\n", strerror(errno));
            close(uart_dev_fd[index]);
            uart_dev_fd[index] = -1;
            return -1;
        }

        /*
        * Flush old data
        */
        tcflush(uart_dev_fd[index], TCIOFLUSH);
    }

    return 0;
}

int init_Uart(void)
{
    int res;

    // Initialize the UART devices
    res = init_UartDev();

    if (res == 0)
    {
        // Map the file descriptor for UART to its device as
        // several UART file descriptors share the same device
        uart_fd[UART_CLI] = STDOUT_FILENO; // stdout for CLI/LMT uart_dev_fd[UART_DEV_CLI];
        uart_fd[UART_MU] = uart_dev_fd[UART_DEV_MU_SAU];
        uart_fd[UART_SAU_SL1] = uart_dev_fd[UART_DEV_MU_SAU];
        uart_fd[UART_SAU_SL2] = uart_dev_fd[UART_DEV_MU_SAU];
        uart_fd[UART_SAU_SL3] = uart_dev_fd[UART_DEV_MU_SAU];
        uart_fd[UART_SAU_SL4] = uart_dev_fd[UART_DEV_MU_SAU];
        uart_fd[UART_DAU_1] = uart_dev_fd[UART_DEV_DAU];
        uart_fd[UART_DAU_2] = uart_dev_fd[UART_DEV_DAU];
        uart_fd[UART_DAU_3] = uart_dev_fd[UART_DEV_DAU];
        uart_fd[UART_PVT] = uart_dev_fd[UART_DEV_DAU];
        uart_fd[UART_MODEM] = uart_dev_fd[UART_DEV_MODEM];
        uart_fd[UART_MODEM_AT] = uart_dev_fd[UART_DEV_MODEM_AT];
    }  

    return res;
}

int uartWrites(UART_TYPE uart_index, u8 *buf, int len)
{
    UART_PORT port;
    size_t written = 0U;

    if (uart_index < 0 || uart_index >= UART_NUM || buf == NULL || len < 0)
        return -1;
    if (uart_fd[uart_index] < 0)
        return -1;

    port = type_to_port[uart_index];
    if (port != UART_UNDEFINED)
        uartSel(port, UART_TX);

    while (written < (size_t)len) {
        ssize_t n = write(uart_fd[uart_index], buf + written,
                          (size_t)len - written);
        if (n < 0) {
            if (errno == EINTR)
                continue;
            return -1;
        }
        if (n == 0)
            return -1;
        written += (size_t)n;
    }

    if (len > 0)
        logUart(uart_index, buf, len, false);

    return 0;
}

int uartWriteStr(UART_TYPE uart_index, u8 *buf, int len)
{
    UART_PORT port;
    size_t written = 0U;

    if (uart_index < 0 || uart_index >= UART_NUM || buf == NULL || len < 0)
        return -1;
    if (uart_fd[uart_index] < 0)
        return -1;

    port = type_to_port[uart_index];
    if (port != UART_UNDEFINED)
        uartSel(port, UART_TX);

    while (written < (size_t)len) {
        ssize_t n = write(uart_fd[uart_index], buf + written,
                          (size_t)len - written);
        if (n < 0) {
            if (errno == EINTR)
                continue;
            return -1;
        }
        if (n == 0)
            return -1;
        written += (size_t)n;
    }

    if (len > 0)
        logUartStr(uart_index, buf, len, false);

    return 0;
}

int uartReads(UART_TYPE uart_index, u8 *buf, int len)
{
    UART_PORT port;
    ssize_t n;

    if (uart_index < 0 || uart_index >= UART_NUM || buf == NULL || len < 0)
        return -1;
    if (uart_fd[uart_index] < 0)
        return -1;
    if (len == 0)
        return 0;

    port = type_to_port[uart_index];
    if (port != UART_UNDEFINED)
        uartSel(port, UART_RX);

    do {
        n = read(uart_fd[uart_index], buf, (size_t)len);
    } while (n < 0 && errno == EINTR);

    if (n > 0)
        logUart(uart_index, buf, (int)n, true);

    return (int)n; /* 0 means UART timeout; -1 means UART error. */
}

char uartRead(UART_TYPE uart_index)
{
    char c = 0;
    UART_PORT port;
    int ret;

    /* Check UART index */
    if (uart_index < 0 || uart_index >= UART_NUM ||
        uart_fd[uart_index] < 0)
    {
        return -1;
    }

    /* Select UART port */
    port = type_to_port[uart_index];
    if (port != UART_UNDEFINED)
        uartSel(port, UART_RX);

    /* Read 1 byte */
    ret = uartReads(uart_index, (u8 *)&c, 1);

    if (ret == 1)
    {
        logUart(uart_index, (u8 *)&c, 1, true);
        return c;
    }

    if (ret == 0)
    {
        /* Timeout */
        return -2;
    }

    /* Read error */
    return -1;
}

char* uartName(UART_TYPE uart_index)
{
    if (uart_index < 0 || uart_index >= UART_NUM)
        return "UNKNOWN";

    return uart_names[uart_index];
}

static void logUart(UART_TYPE uart_index, u8 *buf, int len, bool read)
{
  printf("%s [%s]:", (read?"-->":"<--"), uart_names[uart_index]);
  for (int i = 0; i < len; i++)
  {
    printf("0x%02x ", buf[i]);
  }
  printf("\\r\\n");
}

static void logUartStr(UART_TYPE uart_index, u8 *buf, int len, bool read)
{  
	printf("%s [%s]:", (read?"-->":"<--"), uart_names[uart_index]);
	for (int i = 0; i < len; i++)
	{
		printf("%c", buf[i]);
	}
	printf("\r\n");
}

// void uartTest()
// {
//     int uartIndex = UART_DAU_1;
//     char testStr = 0xAA;
//     char receiverStr = 0xAA;

//     while (1)
//     {
//         // Write 
//         uartWrites(uartIndex, &testStr, 1);

//         // Read again
//         receiverStr = uartRead();

//         printf("-> %c\n", receiverStr);
//         sleep(1);
//     }
// }
>>>>>>>  Main status + main control are  successful

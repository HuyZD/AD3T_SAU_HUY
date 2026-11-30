<<<<<<< HEAD
#include <math.h>
#include <errno.h>

#include "config.h"
#include "genlib.h"
#include "repeater.h"
#include "protocol_private_sau.h"
// #include "psa.h"
// #include "tbl.h"
#include "device.h"
#include "uart.h"
#include "protocol.h"

#define UART_BUF_SIZE 256
#define TIMEOUT 10000L

#define SYNC 0x16

static char rx_buf[2048];
char tx_buf[2500];
char data_buf[2500];

#define CRC_16_POLYNOMIAL 0x1021
#define CRC_16_SEED 0x0000
#define CRC_16_STEP_SEED (~((unsigned short)CRC_16_SEED))
#define CRC_TAB_SIZE 256

void putGUIbyte(char *buf, int len);
unsigned short swap2(unsigned short sval_in);
unsigned int swap4(unsigned int sval_in);
int reset_flag = 0;

#define DRF_RCode 0x01
#define STX 0x16 // Head
#define NODATA 0xCD
#define ETX 0x03 // Tail

/* -------------------------------------------------------------------------
 * Basic encoding helpers
 * All 16-bit values are written Big Endian as required by the Protocol.
 * ------------------------------------------------------------------------- */
int value_is_integer(double value)
{
    /* Call only after the caller has checked a small, representable range. */
    return isfinite(value) && value == (double)(long)value;
}

int write_u8(uint8_t *dst, double value, double min_value,
                    double max_value)
{
    if (dst == NULL || !isfinite(value))
        return -EINVAL;

    if (value < min_value || value > max_value || !value_is_integer(value))
        return -ERANGE;

    *dst = (uint8_t)value;
    return 0;
}

int write_u16(uint8_t *dst, double value, double min_value,
                     double max_value)
{
    uint16_t raw;

    if (dst == NULL || !isfinite(value))
        return -EINVAL;

    if (value < min_value || value > max_value || !value_is_integer(value))
        return -ERANGE;

    raw = (uint16_t)value;
    dst[0] = (uint8_t)(raw >> 8);
    dst[1] = (uint8_t)(raw & 0xFFU);
    return 0;
}

/* Signed engineering value encoded as signed 16-bit Value * 100. */
int write_s16_x100(uint8_t *dst, double value,
                          double min_value, double max_value)
{
    long scaled;
    int16_t signed_value;
    uint16_t raw;

    if (dst == NULL || !isfinite(value))
        return -EINVAL;

    if (value < min_value || value > max_value)
        return -ERANGE;

    /* Round to nearest integer after multiplying by 100. */
    scaled = (long)((value * 100.0) + ((value >= 0.0) ? 0.5 : -0.5));
    if (scaled < -32768L || scaled > 32767L)
        return -ERANGE;

    signed_value = (int16_t)scaled;
    raw = (uint16_t)signed_value;
    dst[0] = (uint8_t)(raw >> 8);
    dst[1] = (uint8_t)(raw & 0xFFU);
    return 0;
}

/* Signed raw 16-bit integer. Used for DL Input Low Level pending scale info. */
int write_s16_raw(uint8_t *dst, double value)
{
    int16_t signed_value;
    uint16_t raw;

    if (dst == NULL || !isfinite(value))
        return -EINVAL;

    if (value < -32768.0 || value > 32767.0)
        return -ERANGE;

    if (!value_is_integer(value))
        return -ERANGE;

    signed_value = (int16_t)value;
    raw = (uint16_t)signed_value;
    dst[0] = (uint8_t)(raw >> 8);
    dst[1] = (uint8_t)(raw & 0xFFU);
    return 0;
}

void set_control_mask(uint8_t *body, uint8_t mask_index,
                             uint8_t mask_bit)
{
    body[mask_index] |= mask_bit;
}

static unsigned short CRC_CCITT_TABLE(unsigned short i) {

  int j;
  unsigned short crc, c;

  crc = 0;
  c = ((unsigned short)i) << 8;

  for (j = 0; j < 8; j++) {
    if ((crc ^ c) & 0x8000)
      crc = (crc << 1) ^ 0x1021;
    else
      crc = crc << 1;

    c = c << 1;
  }

  return (crc);

} /* CRC_CCITT_TABLE */

unsigned short Generate_CRC(char *buf_ptr, int len) 
{
	unsigned short data, crc_16;

	len *= 8;
	for (crc_16 = CRC_16_SEED; len >= 8; len -= 8, buf_ptr++) {
    	// crc_16 = Crc16_Table[ (crc_16 >> 8) ^ * buf_ptr ] ^ (crc_16 << 8);
    	crc_16 = CRC_CCITT_TABLE((crc_16 >> 8) ^ *buf_ptr) ^ (crc_16 << 8);
  	}

  if (len != 0) {
    data = ((unsigned short)(*buf_ptr)) << (8);
    while (len-- != 0) {
      if (((crc_16 ^ data) & ((unsigned short)1 << 15)) != 0) {
        crc_16 <<= 1;
        crc_16 ^= CRC_16_POLYNOMIAL;
      } else
        crc_16 <<= 1;
      data <<= 1;
    }
  }
  return (crc_16);
}

unsigned short Generate_Down_CRC(char *buf_ptr, int len, unsigned short seed) {
  unsigned short data, crc_16;

  len *= 8;
  for (crc_16 = seed; len >= 8; len -= 8, buf_ptr++) {
    // crc_16 = Crc16_Table[ (crc_16 >> 8) ^ * buf_ptr ] ^ (crc_16 << 8);
    crc_16 = CRC_CCITT_TABLE((crc_16 >> 8) ^ *buf_ptr) ^ (crc_16 << 8);
  }

  if (len != 0) {
    data = ((unsigned short)(*buf_ptr)) << (8);
    while (len-- != 0) {
      if (((crc_16 ^ data) & ((unsigned short)1 << 15)) != 0) {
        crc_16 <<= 1;
        crc_16 ^= CRC_16_POLYNOMIAL;
      } else
        crc_16 <<= 1;
      data <<= 1;
    }
  }
  return (crc_16);
}

unsigned short swap2(unsigned short sval_in) 
{
	unsigned char *cp_in, *cp_out;
	unsigned short sval_out;

	cp_in = (unsigned char *)&sval_in;
	cp_out = (unsigned char *)&sval_out;
	cp_out[0] = cp_in[1];
	cp_out[1] = cp_in[0];
	return (sval_out);
}

unsigned int swap4(unsigned int sval_in) 
{
	unsigned char *cp_in, *cp_out;
	unsigned int sval_out;

	cp_in = (unsigned char *)&sval_in;
	cp_out = (unsigned char *)&sval_out;
	cp_out[0] = cp_in[3];
	cp_out[1] = cp_in[2];
	cp_out[2] = cp_in[1];
	cp_out[3] = cp_in[0];
	return (sval_out);
}

static short Chan = 0;
static short PSA_Chan = 0;
static short Band_sel = 0;
static short PSA_Freq = 0;
static short FA_Type = 0;
static short count = 0;
static short table_index = 0;

// extern unsigned int FrameCnt;
// extern unsigned int TotFrame;
// extern unsigned char Dn_version;

void protocolHandleCmd(char cmd, char *rx_buf, const frame_info *fr_info) {

  	int len, status = 0, retval = 0;

	/* Download Data*/
	// short totFrame, curFrame;
	// struct downDesc downDesc;
	struct downParam param;
  	/* Table Type */
	struct tbl_desc *pdesc;
	unsigned char tblFreq, tblType;
  	int source_id;
  	int dest_id;
  	char errMsg[128] = "";
	int uart_idx = UART_CLI;

  	switch (cmd) {
		case TREE_REQ:		
			len = TreeAck(tx_buf, fr_info);
			uartWrites(uart_idx, (u8 *)tx_buf, len);
			break;

		case PSA_STAT_REQ:
			// PsaStatReq(rx_buf, &source_id, &dest_id, &Band_sel, &PSA_Chan);
			// confPsaChpwr(4 * PSA_Freq + PSA_Chan, 0, 1024);
			// len = PsaStatAck(tx_buf, source_id, dest_id, Band_sel, PSA_Chan,
			//                  PSA_STAT_ACK);
			// uartWrites(uart_idx, (u8 *)tx_buf, len);
			break;	

		case MAIN_STAT_REQ:
			len = MainStatAck(tx_buf, fr_info);
			uartWrites(uart_idx, (u8 *)tx_buf, len);
			break;

		case MAIN_CTRL_REQ:
			MainCtrlReq(rx_buf);
			len = MainStatAck(tx_buf, fr_info);
			uartWrites(uart_idx, (u8 *)tx_buf, len);
			break;

		case SYS_STAT_REQ:
			SysStatReq(rx_buf, &source_id, &dest_id, &Band_sel);
			len = SysStatAck(tx_buf, source_id, dest_id, Band_sel, SYS_STAT_ACK);
			uartWrites(uart_idx, (u8 *)tx_buf, len);
			break;

		case SYS_CTRL_REQ:
			SysCtrlReq(rx_buf, &source_id, &dest_id, &Band_sel);
			len = SysStatAck(tx_buf, source_id, dest_id, Band_sel, SYS_CTRL_ACK);
			uartWrites(uart_idx, (u8 *)tx_buf, len);
			break;		

		case ICS_STAT_REQ:
			// IcsStatReq(pkt_ptr, &source_id, &dest_id, &Band_sel, &PSA_Chan);
			// len = IcsStatAck(tx_buf, source_id, dest_id, Band_sel, ICS_STAT_ACK);
			// uartWrites(uart_idx, (u8 *)tx_buf, len);
			break;

		case ICS_CTRL_REQ:
			// IcsCtrlReq(pkt_ptr, &source_id, &dest_id, &Band_sel, &PSA_Chan);
			// len = IcsStatAck(tx_buf, source_id, dest_id, Band_sel, ICS_STAT_ACK);
			// uartWrites(uart_idx, (u8 *)tx_buf, len);
			break;

		case TABLE_STAT_REQ:
			TblStatReq(rx_buf, &source_id, &dest_id, &Band_sel, &tblType, &pdesc);
			len = TblStatAck(tx_buf, source_id, dest_id, Band_sel, tblType, pdesc, TABLE_STAT_ACK);
			uartWrites(uart_idx, (u8 *)tx_buf, len);
			break;

		case TABLE_CTRL_REQ:
			TblCtrlReq(rx_buf, &source_id, &dest_id, &Band_sel, &tblType, &pdesc);
			len = TblStatAck(tx_buf, source_id, dest_id, Band_sel, tblType, pdesc, TABLE_CTRL_ACK);
			uartWrites(uart_idx, (u8 *)tx_buf, len);
			break;

		case TABLE_OFS_CTRL_REQ:
			retval = TblOfsCtrlReq(rx_buf, &Band_sel, &tblType, &pdesc);
			len = TblStatAck(tx_buf, source_id, dest_id, Band_sel, tblType, pdesc, TABLE_STAT_ACK);
			uartWrites(uart_idx, (u8 *)tx_buf, len);
			break;

		case ADC_REQ:
			AdcStatReq(rx_buf, &source_id, &dest_id, &Band_sel);
			len = AdcStatAck(tx_buf, source_id, dest_id, Band_sel, ADC_ACK);
			uartWrites(uart_idx, (u8 *)tx_buf, len);
			break;

		case FIRM_DOWN_START_REQ:
			retval = DownKickReq(rx_buf, &param);
			len = DownKickAck(tx_buf, fr_info, &param, retval);
			uartWrites(uart_idx, (u8 *)tx_buf, len);
			break;

		// case FPGA_DOWN_START_REQ:
		//   retval = DownKickReq(pkt_ptr,&source_id, &dest_id, &param);
		//   len = DownKickAck(tx_buf, source_id, dest_id, FPGA_DOWN_START_ACK, &param, retval);
		//   uartWrites(uart_idx, (u8 *)tx_buf, len);
		//   break;

		// case FPGA_DOWN_DATA_REQ:
		//   retval = DownDataReq(pkt_ptr,&source_id, &dest_id, &param);
		//   len = DownDataAck(tx_buf, source_id, dest_id, FPGA_DOWN_DATA_ACK, &param, retval);
		//   uartWrites(uart_idx, (u8 *)tx_buf, len);
		//   break;

		case FIRM_DOWN_DATA_REQ:
			retval = DownDataReq(rx_buf, &param);
			len = DownDataAck(tx_buf, fr_info, &param, retval);
			uartWrites(uart_idx, (u8 *)tx_buf, len);
			break;

		case FIRM_DOWN_END_REQ:
			retval = DownTermReq(rx_buf, &param);
			len = DownTermAck(tx_buf, fr_info, &param, retval);
			uartWrites(uart_idx, (u8 *)tx_buf, len);
			break;

		// case FPGA_DOWN_END_REQ:
		//   retval = DownTermReq(pkt_ptr,&source_id, &dest_id, &param);
		//   len = DownTermAck(tx_buf, source_id, dest_id, FPGA_DOWN_END_ACK, &param, retval);
		//   uartWrites(uart_idx, (u8 *)tx_buf, len);
		//   // OSTimeDly(1000);
		//   // Reboot();
		//   break;

		case SYS_RST_REQ:
			// mon_printf("SYS_RST_REQ\n");
			SysResetAck(tx_buf, SYS_RST_ACK, 0);
			break;



		default:
			break;
	}
	//        	continue;
}
// #define	OS_TASK_DOWNLOAD_STK_SIZE	2048
// static  OS_STK	TASK_DOWNLOAD_STK[OS_TASK_DOWNLOAD_STK_SIZE];


/* thread protocol which is dedicated to LMT serve. 
 */
void protocol(void) {
    int 			total_len;
    int 			source_id, dest_id;
    frame_info 		fr_info;
    char 			errMsg[128] = "";
    UART_TYPE       uartType;
    unsigned char 	cmd;

  	while (1) {
		total_len = getPacket(UART_CLI, &cmd, rx_buf, errMsg, &fr_info); // 0 is Debug Console UART

		if (total_len == -5) {
			// This is device detection message in old protocol format.
			total_len = DeviceIDLookupAck(tx_buf); 
			uartWrites(uartType, (u8 *)tx_buf, total_len);
			continue;
		}

		if (total_len == -1) {
			return;
		}

		if (total_len < 0) {  
			continue;
		}

		/* Routing Logic based on Destination ID */
		if (fr_info.srcID_type == DEV_TYPE_LMT)          
		{
			protocolHandleCmd(cmd, rx_buf, &fr_info); 
		}	
		else
		{
			switch (fr_info.destID_type)
			{
				case DEV_TYPE_DAU:
					uartType = UART_DAU_1 + fr_info.destID_id;
					break;

				case DEV_TYPE_MU:
					uartType = UART_MU;
					break;

				case DEV_TYPE_SAU:
					uartType = UART_SAU_SL1 + fr_info.destID_id;
					break;

				case DEV_TYPE_RU:
					if (fr_info.destID_branch == 0x00)
					{
						// Forward to MU
						uartType = UART_MU;
					}
					else 
					{
						// Forward to SAU SL
						uartType = UART_SAU_SL1 + fr_info.destID_branch - 1;
					}
					break;
			}

			uartWrites(uartType, (u8 *)rx_buf, total_len);
		}
	}
}
=======
#include <math.h>
#include <errno.h>

#include "config.h"
#include "genlib.h"
#include "repeater.h"
#include "protocol_private_sau.h"
// #include "psa.h"
// #include "tbl.h"
#include "device.h"
#include "uart.h"
#include "protocol.h"

#define UART_BUF_SIZE 256
#define TIMEOUT 10000L

#define SYNC 0x16

static char rx_buf[2048];
char tx_buf[2500];
char data_buf[2500];

#define CRC_16_POLYNOMIAL 0x1021
#define CRC_16_SEED 0x0000
#define CRC_16_STEP_SEED (~((unsigned short)CRC_16_SEED))
#define CRC_TAB_SIZE 256

void putGUIbyte(char *buf, int len);
unsigned short swap2(unsigned short sval_in);
unsigned int swap4(unsigned int sval_in);
int reset_flag = 0;

#define DRF_RCode 0x01
#define STX 0x16 // Head
#define NODATA 0xCD
#define ETX 0x03 // Tail

/* -------------------------------------------------------------------------
 * Basic encoding helpers
 * All 16-bit values are written Big Endian as required by the Protocol.
 * ------------------------------------------------------------------------- */
int value_is_integer(double value)
{
    /* Call only after the caller has checked a small, representable range. */
    return isfinite(value) && value == (double)(long)value;
}

int write_u8(uint8_t *dst, double value, double min_value,
                    double max_value)
{
    if (dst == NULL || !isfinite(value))
        return -EINVAL;

    if (value < min_value || value > max_value || !value_is_integer(value))
        return -ERANGE;

    *dst = (uint8_t)value;
    return 0;
}

int write_u16(uint8_t *dst, double value, double min_value,
                     double max_value)
{
    uint16_t raw;

    if (dst == NULL || !isfinite(value))
        return -EINVAL;

    if (value < min_value || value > max_value || !value_is_integer(value))
        return -ERANGE;

    raw = (uint16_t)value;
    dst[0] = (uint8_t)(raw >> 8);
    dst[1] = (uint8_t)(raw & 0xFFU);
    return 0;
}

/* Signed engineering value encoded as signed 16-bit Value * 100. */
int write_s16_x100(uint8_t *dst, double value,
                          double min_value, double max_value)
{
    long scaled;
    int16_t signed_value;
    uint16_t raw;

    if (dst == NULL || !isfinite(value))
        return -EINVAL;

    if (value < min_value || value > max_value)
        return -ERANGE;

    /* Round to nearest integer after multiplying by 100. */
    scaled = (long)((value * 100.0) + ((value >= 0.0) ? 0.5 : -0.5));
    if (scaled < -32768L || scaled > 32767L)
        return -ERANGE;

    signed_value = (int16_t)scaled;
    raw = (uint16_t)signed_value;
    dst[0] = (uint8_t)(raw >> 8);
    dst[1] = (uint8_t)(raw & 0xFFU);
    return 0;
}

/* Signed raw 16-bit integer. Used for DL Input Low Level pending scale info. */
int write_s16_raw(uint8_t *dst, double value)
{
    int16_t signed_value;
    uint16_t raw;

    if (dst == NULL || !isfinite(value))
        return -EINVAL;

    if (value < -32768.0 || value > 32767.0)
        return -ERANGE;

    if (!value_is_integer(value))
        return -ERANGE;

    signed_value = (int16_t)value;
    raw = (uint16_t)signed_value;
    dst[0] = (uint8_t)(raw >> 8);
    dst[1] = (uint8_t)(raw & 0xFFU);
    return 0;
}

void set_control_mask(uint8_t *body, uint8_t mask_index,
                             uint8_t mask_bit)
{
    body[mask_index] |= mask_bit;
}

static unsigned short CRC_CCITT_TABLE(unsigned short i) {

  int j;
  unsigned short crc, c;

  crc = 0;
  c = ((unsigned short)i) << 8;

  for (j = 0; j < 8; j++) {
    if ((crc ^ c) & 0x8000)
      crc = (crc << 1) ^ 0x1021;
    else
      crc = crc << 1;

    c = c << 1;
  }

  return (crc);

} /* CRC_CCITT_TABLE */

unsigned short Generate_CRC(char *buf_ptr, int len) 
{
	unsigned short data, crc_16;

	len *= 8;
	for (crc_16 = CRC_16_SEED; len >= 8; len -= 8, buf_ptr++) {
    	// crc_16 = Crc16_Table[ (crc_16 >> 8) ^ * buf_ptr ] ^ (crc_16 << 8);
    	crc_16 = CRC_CCITT_TABLE((crc_16 >> 8) ^ *buf_ptr) ^ (crc_16 << 8);
  	}

  if (len != 0) {
    data = ((unsigned short)(*buf_ptr)) << (8);
    while (len-- != 0) {
      if (((crc_16 ^ data) & ((unsigned short)1 << 15)) != 0) {
        crc_16 <<= 1;
        crc_16 ^= CRC_16_POLYNOMIAL;
      } else
        crc_16 <<= 1;
      data <<= 1;
    }
  }
  return (crc_16);
}

unsigned short Generate_Down_CRC(char *buf_ptr, int len, unsigned short seed) {
  unsigned short data, crc_16;

  len *= 8;
  for (crc_16 = seed; len >= 8; len -= 8, buf_ptr++) {
    // crc_16 = Crc16_Table[ (crc_16 >> 8) ^ * buf_ptr ] ^ (crc_16 << 8);
    crc_16 = CRC_CCITT_TABLE((crc_16 >> 8) ^ *buf_ptr) ^ (crc_16 << 8);
  }

  if (len != 0) {
    data = ((unsigned short)(*buf_ptr)) << (8);
    while (len-- != 0) {
      if (((crc_16 ^ data) & ((unsigned short)1 << 15)) != 0) {
        crc_16 <<= 1;
        crc_16 ^= CRC_16_POLYNOMIAL;
      } else
        crc_16 <<= 1;
      data <<= 1;
    }
  }
  return (crc_16);
}

unsigned short swap2(unsigned short sval_in) 
{
	unsigned char *cp_in, *cp_out;
	unsigned short sval_out;

	cp_in = (unsigned char *)&sval_in;
	cp_out = (unsigned char *)&sval_out;
	cp_out[0] = cp_in[1];
	cp_out[1] = cp_in[0];
	return (sval_out);
}

unsigned int swap4(unsigned int sval_in) 
{
	unsigned char *cp_in, *cp_out;
	unsigned int sval_out;

	cp_in = (unsigned char *)&sval_in;
	cp_out = (unsigned char *)&sval_out;
	cp_out[0] = cp_in[3];
	cp_out[1] = cp_in[2];
	cp_out[2] = cp_in[1];
	cp_out[3] = cp_in[0];
	return (sval_out);
}

static short Chan = 0;
static short PSA_Chan = 0;
static short Band_sel = 0;
static short PSA_Freq = 0;
static short FA_Type = 0;
static short count = 0;
static short table_index = 0;

// extern unsigned int FrameCnt;
// extern unsigned int TotFrame;
// extern unsigned char Dn_version;

void protocolHandleCmd(char cmd, char *rx_buf, const frame_info *fr_info) {

  	int len, status = 0, retval = 0;

	/* Download Data*/
	// short totFrame, curFrame;
	// struct downDesc downDesc;
	struct downParam param;
  	/* Table Type */
	struct tbl_desc *pdesc;
	unsigned char tblFreq, tblType;
  	int source_id;
  	int dest_id;
  	char errMsg[128] = "";
	int uart_idx = UART_CLI;

  	switch (cmd) {
		case TREE_REQ:		
			len = __TreeAck(tx_buf, fr_info, TREE_ACK);
			uartWrites(uart_idx, (u8 *)tx_buf, len);
			break;

		case PSA_STAT_REQ:
			// PsaStatReq(rx_buf, &source_id, &dest_id, &Band_sel, &PSA_Chan);
			// confPsaChpwr(4 * PSA_Freq + PSA_Chan, 0, 1024);
			// len = PsaStatAck(tx_buf, source_id, dest_id, Band_sel, PSA_Chan,
			//                  PSA_STAT_ACK);
			// uartWrites(uart_idx, (u8 *)tx_buf, len);
			break;	

		case MAIN_STAT_REQ:
			len = MainStatAck(tx_buf, fr_info, MAIN_STAT_ACK);
			uartWrites(uart_idx, (u8 *)tx_buf, len);
			break;

		case MAIN_CTRL_REQ:
			MainCtrlReq(rx_buf);
			len = MainStatAck(tx_buf, fr_info, MAIN_CTRL_ACK);
			uartWrites(uart_idx, (u8 *)tx_buf, len);
			break;

		case SYS_STAT_REQ:
			SysStatReq(rx_buf, &source_id, &dest_id, &Band_sel);
			len = SysStatAck(tx_buf, source_id, dest_id, Band_sel, SYS_STAT_ACK);
			uartWrites(uart_idx, (u8 *)tx_buf, len);
			break;

		case SYS_CTRL_REQ:
			SysCtrlReq(rx_buf, &source_id, &dest_id, &Band_sel);
			len = SysStatAck(tx_buf, source_id, dest_id, Band_sel, SYS_CTRL_ACK);
			uartWrites(uart_idx, (u8 *)tx_buf, len);
			break;

		case MODEM_STAT_REQ:
			ModemStatReq(rx_buf, &Band_sel);
			len = ModemStatAck(tx_buf, Band_sel, MODEM_STAT_ACK);
			uartWrites(uart_idx, (u8 *)tx_buf, len);
			break;

		case MODEM_CTRL_REQ:
			ModemCtrlReq(rx_buf, &Band_sel);
			len = ModemStatAck(tx_buf, Band_sel, MODEM_CTRL_ACK);
			uartWrites(uart_idx, (u8 *)tx_buf, len);
			break;

		case ICS_STAT_REQ:
			// IcsStatReq(pkt_ptr, &source_id, &dest_id, &Band_sel, &PSA_Chan);
			// len = IcsStatAck(tx_buf, source_id, dest_id, Band_sel, ICS_STAT_ACK);
			// uartWrites(uart_idx, (u8 *)tx_buf, len);
			break;

		case ICS_CTRL_REQ:
			// IcsCtrlReq(pkt_ptr, &source_id, &dest_id, &Band_sel, &PSA_Chan);
			// len = IcsStatAck(tx_buf, source_id, dest_id, Band_sel, ICS_STAT_ACK);
			// uartWrites(uart_idx, (u8 *)tx_buf, len);
			break;

		// case TABLE_STAT_REQ:
		// 	TblStatReq(rx_buf, &source_id, &dest_id, &Band_sel, &tblType, &pdesc);
		// 	len = TblStatAck(tx_buf, source_id, dest_id, Band_sel, tblType, pdesc, TABLE_STAT_ACK);
		// 	uartWrites(uart_idx, (u8 *)tx_buf, len);
		// 	break;

		// case TABLE_CTRL_REQ:
		// 	TblCtrlReq(rx_buf, &source_id, &dest_id, &Band_sel, &tblType, &pdesc);
		// 	len = TblStatAck(tx_buf, source_id, dest_id, Band_sel, tblType, pdesc, TABLE_CTRL_ACK);
		// 	uartWrites(uart_idx, (u8 *)tx_buf, len);
		// 	break;

		case TABLE_OFS_CTRL_REQ:
			retval = TblOfsCtrlReq(rx_buf, &Band_sel, &tblType, &pdesc);
			len = TblStatAck(tx_buf, source_id, dest_id, Band_sel, tblType, pdesc, TABLE_STAT_ACK);
			uartWrites(uart_idx, (u8 *)tx_buf, len);
			break;

		case ADC_REQ:
			AdcStatReq(rx_buf, &source_id, &dest_id, &Band_sel);
			len = AdcStatAck(tx_buf, source_id, dest_id, Band_sel, ADC_ACK);
			uartWrites(uart_idx, (u8 *)tx_buf, len);
			break;

		case FIRM_DOWN_START_REQ:
			retval = DownKickReq(rx_buf, &param);
			len = DownKickAck(tx_buf, fr_info, &param, retval);
			uartWrites(uart_idx, (u8 *)tx_buf, len);
			break;

		// case FPGA_DOWN_START_REQ:
		//   retval = DownKickReq(pkt_ptr,&source_id, &dest_id, &param);
		//   len = DownKickAck(tx_buf, source_id, dest_id, FPGA_DOWN_START_ACK, &param, retval);
		//   uartWrites(uart_idx, (u8 *)tx_buf, len);
		//   break;

		// case FPGA_DOWN_DATA_REQ:
		//   retval = DownDataReq(pkt_ptr,&source_id, &dest_id, &param);
		//   len = DownDataAck(tx_buf, source_id, dest_id, FPGA_DOWN_DATA_ACK, &param, retval);
		//   uartWrites(uart_idx, (u8 *)tx_buf, len);
		//   break;

		case FIRM_DOWN_DATA_REQ:
			retval = DownDataReq(rx_buf, &param);
			len = DownDataAck(tx_buf, fr_info, &param, retval);
			uartWrites(uart_idx, (u8 *)tx_buf, len);
			break;

		case FIRM_DOWN_END_REQ:
			retval = DownTermReq(rx_buf, &param);
			len = DownTermAck(tx_buf, fr_info, &param, retval);
			uartWrites(uart_idx, (u8 *)tx_buf, len);
			break;

		// case FPGA_DOWN_END_REQ:
		//   retval = DownTermReq(pkt_ptr,&source_id, &dest_id, &param);
		//   len = DownTermAck(tx_buf, source_id, dest_id, FPGA_DOWN_END_ACK, &param, retval);
		//   uartWrites(uart_idx, (u8 *)tx_buf, len);
		//   // OSTimeDly(1000);
		//   // Reboot();
		//   break;

		case SYS_RST_REQ:
			// mon_printf("SYS_RST_REQ\n");
			SysResetAck(tx_buf, SYS_RST_ACK, 0);
			break;



		default:
			break;
	}
	//        	continue;
}
// #define	OS_TASK_DOWNLOAD_STK_SIZE	2048
// static  OS_STK	TASK_DOWNLOAD_STK[OS_TASK_DOWNLOAD_STK_SIZE];


/* thread protocol which is dedicated to LMT serve. 
 */
void protocol(void) {
    int 			total_len;
    int 			source_id, dest_id;
    frame_info 		fr_info;
    char 			errMsg[128] = "";
    UART_TYPE       uartType;
    unsigned char 	cmd;

  	while (1) {
		total_len = getPacket(UART_CLI, &cmd, rx_buf, errMsg, &fr_info); // 0 is Debug Console UART

		if (total_len == -5) {
			// This is device detection message in old protocol format.
			total_len = DeviceIDLookupAck(tx_buf); 
			uartWrites(uartType, (u8 *)tx_buf, total_len);
			continue;
		}

		if (total_len == -1) {
			return;
		}

		if (total_len < 0) {  
			continue;
		}

		/* Routing Logic based on Destination ID */
		if (fr_info.srcID_type == DEV_TYPE_LMT)          
		{
			protocolHandleCmd(cmd, rx_buf, &fr_info); 
		}	
		else
		{
			switch (fr_info.destID_type)
			{
				case DEV_TYPE_DAU:
					uartType = UART_DAU_1 + fr_info.destID_id;
					break;

				case DEV_TYPE_MU:
					uartType = UART_MU;
					break;

				case DEV_TYPE_SAU:
					uartType = UART_SAU_SL1 + fr_info.destID_id;
					break;

				case DEV_TYPE_RU:
					if (fr_info.destID_branch == 0x00)
					{
						// Forward to MU
						uartType = UART_MU;
					}
					else 
					{
						// Forward to SAU SL
						uartType = UART_SAU_SL1 + fr_info.destID_branch - 1;
					}
					break;
			}

			uartWrites(uartType, (u8 *)rx_buf, total_len);
		}
	}
}
>>>>>>>  Main status + main control are  successful

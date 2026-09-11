
#include "config.h"
#include "genlib.h"
#include "repeater.h"
#include <math.h>

// #include "modem.h"
// #include "ics.h"
#include "protocol_private_sau.h"
// #include "psa.h"
// #include "tbl.h"
#include "device.h"
#include "uart.h"

int fdUartTty5;

#define UART_BUF_SIZE 256
#define TIMEOUT 10000L

#define SYNC 0x16

static char rx_buf[2048];
char tx_buf[2500];
char data_buf[2500];

extern void UART_Puts(int idx, unsigned char *buf, int len);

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

unsigned short Generate_CRC(char *buf_ptr, int len) {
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

unsigned short swap2(unsigned short sval_in) {
  unsigned char *cp_in, *cp_out;
  unsigned short sval_out;

  cp_in = (unsigned char *)&sval_in;
  cp_out = (unsigned char *)&sval_out;
  cp_out[0] = cp_in[1];
  cp_out[1] = cp_in[0];
  return (sval_out);
}

unsigned int swap4(unsigned int sval_in) {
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


void putbyte5(char *buf, int len) {}
int getGUIbytes(char *buf, int cnt) {
  int i;

  for (i = 0; i < cnt; i++) {
    buf[i] = (char)getchar();
  }
  return (i);
}

#define CTLC 0x03

static int getsync_uart(int uart_idx) {

  char sync[4];
  int i;

  for (i = 0; i < 4; i++)
    sync[i] = 0;

  while (1) {
    sync[3] = sync[2];
    sync[2] = sync[1];
    sync[1] = sync[0];
    sync[0] = (char)UART_ReturnChar(uart_idx);

    if (sync[0] == CTLC && sync[1] == CTLC && sync[2] == CTLC &&
        sync[3] == CTLC)
      return -1;
    if (sync[0] == SYNC && sync[1] == SYNC && sync[2] == SYNC &&
        sync[3] == SYNC) {
      return 1;
    }
  }
}

int getPacketFromUART(int uart_idx, char *tmppkt) {
  int i;
  int ch;
  int len = 0;
  unsigned char sync_count = 0;
  unsigned short pkt_len = 0;
  unsigned short pkt_crc = 0;
  unsigned short calc_crc = 0;

  if (getsync_uart(uart_idx) < 0) {
//      sprintf(err, "getsync failed");
      return (-1);
    }

  for (i = 0; i < 4; i++)
    tmppkt[len++] = SYNC;

  // 2. Read Source ID (3 bytes) and Destination ID (3 bytes)
  for (i = 0; i < 8; i++) {
    tmppkt[len++] = (char)UART_ReturnChar(uart_idx);
  }

  // 3. Read Command (1 byte)
  tmppkt[len++] = (char)UART_ReturnChar(uart_idx);

  // 4. Read Length (2 bytes)
  tmppkt[len++] = (char)UART_ReturnChar(uart_idx); // Length High
  tmppkt[len++] = (char)UART_ReturnChar(uart_idx); // Length Low

  pkt_len = (unsigned char)tmppkt[len - 2];
  pkt_len <<= 8;
  pkt_len |= (unsigned char)tmppkt[len - 1];

  if (pkt_len > 1500) {
    return -2; // Length error
  }

  // 5. Read Payload
  for (i = 0; i < pkt_len; i++) {
    tmppkt[len++] = (char)UART_ReturnChar(uart_idx);
  }

  // 6. Read CRC (2 bytes)
  pkt_crc = (unsigned char)UART_ReturnChar(uart_idx);
  pkt_crc <<= 8;
  pkt_crc |= (unsigned char)UART_ReturnChar(uart_idx);

  calc_crc = Generate_CRC(&tmppkt[4], len - 4);

  if (calc_crc != pkt_crc) {
	  printf("crc error, calculated 0x%04X, current read 0x%04X, msg len %d\n\r",
	             calc_crc, pkt_crc, len);
    return -3; // CRC Error
  }

  // Put CRC at the end of buffer for forwarding
  tmppkt[len++] = (pkt_crc >> 8) & 0xFF;
  tmppkt[len++] = pkt_crc & 0xFF;

  return len; // Returns total length including SYNC and CRC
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

void Protocol_Handle_Local_Command(int uart_idx, char *pkt_ptr) {
  unsigned char cmd;
  short band, chan;
  int len, status = 0, retval = 0;
  unsigned char graph_path;
  /* Download Data*/
  // short totFrame, curFrame;
  // struct downDesc downDesc;
  // struct downParam param;
  /* Table Type */
  struct tbl_desc *pdesc;
  unsigned char tblFreq, tblType;
  // extern int Reboot();
  static char index = 0;
  int source_id;
  int dest_id;
  char errMsg[128] = "";

  cmd = (unsigned char)pkt_ptr[6];

  switch (cmd) {


  case TREE_REQ:
    TreeReq(pkt_ptr, &source_id, &dest_id);
    len = TreeAck(tx_buf, source_id, dest_id, TREE_ACK);
    UART_Puts(uart_idx, (u8 *)tx_buf, len);
    break;

  case PSA_STAT_REQ:
    // PsaStatReq(pkt_ptr, &source_id, &dest_id, &Band_sel, &PSA_Chan);
    // confPsaChpwr(4 * PSA_Freq + PSA_Chan, 0, 1024);
    // len = PsaStatAck(tx_buf, source_id, dest_id, Band_sel, PSA_Chan,
    //                  PSA_STAT_ACK);
    // UART_Puts(uart_idx, (u8 *)tx_buf, len);
    break;

  case DEVICE_ID_LOOKUP_REQ:
    DeviceIDLookupReq(pkt_ptr, &source_id, &dest_id);
    len = DeviceIDLookupAck(tx_buf, source_id, dest_id, DEVICE_ID_LOOKUP_ACK);
    UART_Puts(uart_idx, (u8 *)tx_buf, len);
    break;

  case MAIN_STAT_REQ:
    MainStatReq(pkt_ptr, &source_id, &dest_id, &Band_sel);
    len = MainStatAck(tx_buf, source_id, dest_id, Band_sel, MAIN_STAT_ACK);
    UART_Puts(uart_idx, (u8 *)tx_buf, len);
    break;

  case MAIN_CTRL_REQ:
    MainCtrlReq(pkt_ptr, &source_id, &dest_id, &Band_sel);
    len = MainStatAck(tx_buf, source_id, dest_id, Band_sel, MAIN_CTRL_ACK);
    UART_Puts(uart_idx, (u8 *)tx_buf, len);
    break;

  case SYS_STAT_REQ:
    SysStatReq(pkt_ptr, &source_id, &dest_id, &Band_sel);
    len = SysStatAck(tx_buf, source_id, dest_id, Band_sel, SYS_STAT_ACK);
    UART_Puts(uart_idx, (u8 *)tx_buf, len);
    break;

  case SYS_CTRL_REQ:
    SysCtrlReq(pkt_ptr, &source_id, &dest_id, &Band_sel);
    len = SysStatAck(tx_buf, source_id, dest_id, Band_sel, SYS_CTRL_ACK);
    UART_Puts(uart_idx, (u8 *)tx_buf, len);
    break;

  case MODEM_STAT_REQ:
    ModemStatReq(pkt_ptr, &Band_sel);
    len = ModemStatAck(tx_buf, Band_sel, MODEM_STAT_ACK);
    UART_Puts(uart_idx, (u8 *)tx_buf, len);
    break;

  case MODEM_CTRL_REQ:
    ModemCtrlReq(pkt_ptr, &Band_sel);
    len = ModemStatAck(tx_buf, Band_sel, MODEM_CTRL_ACK);
    UART_Puts(uart_idx, (u8 *)tx_buf, len);
    break;

  case ICS_STAT_REQ:
    // IcsStatReq(pkt_ptr, &source_id, &dest_id, &Band_sel, &PSA_Chan);
    // len = IcsStatAck(tx_buf, source_id, dest_id, Band_sel, ICS_STAT_ACK);
    // UART_Puts(uart_idx, (u8 *)tx_buf, len);
    break;

  case ICS_CTRL_REQ:
    // IcsCtrlReq(pkt_ptr, &source_id, &dest_id, &Band_sel, &PSA_Chan);
    // len = IcsStatAck(tx_buf, source_id, dest_id, Band_sel, ICS_STAT_ACK);
    // UART_Puts(uart_idx, (u8 *)tx_buf, len);
    break;

  case TABLE_STAT_REQ:
    TblStatReq(pkt_ptr, &source_id, &dest_id, &Band_sel, &tblType, &pdesc);
    len = TblStatAck(tx_buf, source_id, dest_id, Band_sel, tblType, pdesc, TABLE_STAT_ACK);
    UART_Puts(uart_idx, (u8 *)tx_buf, len);
    break;

  case TABLE_CTRL_REQ:
    TblCtrlReq(pkt_ptr, &source_id, &dest_id, &Band_sel, &tblType, &pdesc);
    len = TblStatAck(tx_buf, source_id, dest_id, Band_sel, tblType, pdesc, TABLE_CTRL_ACK);
    UART_Puts(uart_idx, (u8 *)tx_buf, len);
    break;

  case TABLE_OFS_CTRL_REQ:
    retval = TblOfsCtrlReq(pkt_ptr, &Band_sel, &tblType, &pdesc);
    len = TblStatAck(tx_buf, source_id, dest_id, Band_sel, tblType, pdesc, TABLE_STAT_ACK);
    UART_Puts(uart_idx, (u8 *)tx_buf, len);
    break;

  case ADC_REQ:
    AdcStatReq(pkt_ptr, &source_id, &dest_id, &Band_sel);
    len = AdcStatAck(tx_buf, source_id, dest_id, Band_sel, ADC_ACK);
    UART_Puts(uart_idx, (u8 *)tx_buf, len);
    break;

  // case FIRM_DOWN_START_REQ:
  //   retval = DownKickReq(pkt_ptr,&source_id, &dest_id, &param);
  //   len = DownKickAck(tx_buf, source_id, dest_id, FIRM_DOWN_START_ACK, &param, retval);
  //   UART_Puts(uart_idx, (u8 *)tx_buf, len);
  //   break;

  // case FPGA_DOWN_START_REQ:
  //   retval = DownKickReq(pkt_ptr,&source_id, &dest_id, &param);
  //   len = DownKickAck(tx_buf, source_id, dest_id, FPGA_DOWN_START_ACK, &param, retval);
  //   UART_Puts(uart_idx, (u8 *)tx_buf, len);
  //   break;

  // case FPGA_DOWN_DATA_REQ:
  //   retval = DownDataReq(pkt_ptr,&source_id, &dest_id, &param);
  //   len = DownDataAck(tx_buf, source_id, dest_id, FPGA_DOWN_DATA_ACK, &param, retval);
  //   UART_Puts(uart_idx, (u8 *)tx_buf, len);
  //   break;

  // case FIRM_DOWN_DATA_REQ:
  //   retval = DownDataReq(pkt_ptr,&source_id, &dest_id, &param);
  //   len = DownDataAck(tx_buf, source_id, dest_id, FIRM_DOWN_DATA_ACK, &param, retval);
  //   UART_Puts(uart_idx, (u8 *)tx_buf, len);
  //   break;

  // case FIRM_DOWN_END_REQ:
  //   retval = DownTermReq(pkt_ptr, &source_id, &dest_id, &param);
  //   len = DownTermAck(tx_buf, source_id, dest_id, FIRM_DOWN_END_ACK, &param, retval);
  //   UART_Puts(uart_idx, (u8 *)tx_buf, len);
  //   break;

  // case FPGA_DOWN_END_REQ:
  //   retval = DownTermReq(pkt_ptr,&source_id, &dest_id, &param);
  //   len = DownTermAck(tx_buf, source_id, dest_id, FPGA_DOWN_END_ACK, &param, retval);
  //   UART_Puts(uart_idx, (u8 *)tx_buf, len);
  //   // OSTimeDly(1000);
  //   // Reboot();
  //   break;

  case SYS_RST_REQ:
    // mon_printf("SYS_RST_REQ\n");
    SysResetAck(tx_buf, SYS_RST_ACK, 0);
    break;

  case FACTO_CTRL_REQ:
    FactoCtrlReq(pkt_ptr, &Band_sel);
    len = FactoLoadAck(tx_buf, FACTO_CTRL_ACK);
    UART_Puts(uart_idx, (u8 *)tx_buf, len);
    // OSTimeDly(1000);
    // Reboot();
    break;

  case FACTO_LOAD_REQ:
    len = FactoLoadAck(tx_buf, FACTO_LOAD_ACK);
    UART_Puts(uart_idx, (u8 *)tx_buf, len);
    break;

  case LOG_CNT_REQ:
    // mon_printf("LOG_CNT_REQ\n");
    len = LogDataCntAck(tx_buf, LOG_CNT_ACK);
    UART_Puts(uart_idx, (u8 *)tx_buf, len);
    break;

  case LOG_LOAD_REQ:
    LogDataLoadReq(pkt_ptr, &count);
    // mon_printf("LOG_LOAD_REQ\n");
    len = LogDataLoadAck(tx_buf, count, LOG_LOAD_ACK);
    UART_Puts(uart_idx, (u8 *)tx_buf, len);
    break;

  case LOG_ERASE_REQ:
    len = LogDataDelAck(tx_buf, LOG_ERASE_ACK);
    UART_Puts(uart_idx, (u8 *)tx_buf, len);
    break;

  case UNINSTALL_REQ:
    // mon_printf("UNINSTALL_REQ\n");
    len = UnInstallAck(tx_buf, UNINSTALL_ACK);
    UART_Puts(uart_idx, (u8 *)tx_buf, len);
    break;

  default:
    break;
  }
  //        	continue;
}
// #define	OS_TASK_DOWNLOAD_STK_SIZE	2048
// static  OS_STK	TASK_DOWNLOAD_STK[OS_TASK_DOWNLOAD_STK_SIZE];

extern void resetUartFifo(int branch);
extern int UART_clear(int idx);

void protocol(void) {
  int total_len;
  int source_id, dest_id;

  while (1) {
    total_len = getPacketFromUART(0, rx_buf); // 0 is Debug Console UART

    if (total_len == -1) {
      return;
    }
    if (total_len < 0) {
      // Error handling - Reset FIFO to clear junk
      resetUartFifo(0);
      UART_clear(0);  // Reset semaphore counter
      continue;
    }


    /* Extract Destination ID from rx_buf (SYNC at 0-3, Source ID at 4-6, Dest ID at 7-9) */
    dest_id = (unsigned char)rx_buf[7];
    dest_id |= ((unsigned char)rx_buf[8] << 8); // Assuming short comparison
    dest_id |= ((unsigned char)rx_buf[9] << 16);
    dest_id |= ((unsigned char)rx_buf[10] << 24);

    /* Routing Logic based on Destination ID */
    if (dest_id == DAU1) {
      UART_Puts(1, (u8 *)rx_buf, total_len);
    } else if(dest_id == DAU2){
      UART_Puts(2, (u8 *)rx_buf, total_len);
    } else if(dest_id == DAU3){
      UART_Puts(3, (u8 *)rx_buf, total_len);
    } else if(dest_id == MU){
      UART_Puts(4, (u8 *)rx_buf, total_len);
    } else if(dest_id == SAU_S1){
      UART_Puts(5, (u8 *)rx_buf, total_len);
    } else if(dest_id == SAU_S2){
      UART_Puts(6, (u8 *)rx_buf, total_len);
    } else if (dest_id == SAU_S3) {
      UART_Puts(7, (u8 *)rx_buf, total_len);
    } else if (dest_id == SAU_S4) {
      UART_Puts(8, (u8 *)rx_buf, total_len);
    } else if (dest_id == SAU_M){
      
      Protocol_Handle_Local_Command(0, &rx_buf[4]); // Skip 4 SYNC bytes
    }
    
    // Reset UART after successful packet processing to prepare for next receive
    resetUartFifo(0);
    UART_clear(0);
  }
}

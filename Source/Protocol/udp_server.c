/* udp_server.c
 */
#include <ctype.h>
#include <fcntl.h>
#include <math.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/fcntl.h>
#include <termios.h>

#include <string.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/select.h>
#include <sys/time.h>

#include <sys/poll.h>
#include <sys/signal.h>
#include <sys/stat.h>
#include <sys/types.h>

#include <sys/wait.h>

#include <pthread.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#include <net/if.h>

#include "config.h"
#include "netinet/in.h"
#include "stddefs.h"
#include "sys/socket.h"

#include "protocol_private.h"
#include "protocol_private_sau.h"

#define UDP_PORT 10000

#define ESCKEY 0x1B /* control-c */
#define SYNC 0x16   /* AMP Sync */
#define START 0xFF  /* Serial Sync */
#define AID 0x01
#define SERIAL 0x00
#define SYNC_AID 0x01
#define SYNC_SERI 0x02
#define CTLC 0x03 /* control-c */

/////////////////////////////////////////////////////////////////////////
// OS_EVENT	*down_flag;

static char rx_udp_buf[1500];

// unsigned char		download_pool[1024*1024*7];

int set_flag = 1; /*Download or FPGA Setting*/
unsigned char fpga_config = 0;
unsigned char band_config[2] = {
    0,
};
int modem_download_flag = 1; /*���� ���� Firmware �ٿ�ε�*/

static int tlen = 0;
static int recflag = 0;
int fd; // serial port handle or socket client
int selfd;
static struct downDesc *_downDesc;
static char *argv[10];
static int _getsyncEther(void);

int udpServerFd;
static char rx_buf[3000]; /// 1500
static char tx_buf[3000]; /// 1500
// static char rx_udp_buf[1500];

extern int reset_flag;

int _getcharEther(void) {
  if (tlen < sizeof(rx_buf) - 1) {
    /*sync 4byte ���� ����*/
    return rx_buf[4 + tlen++];
  } else {
    tlen = 0;
    printf("overfloww rx_buf[%d]\n", tlen);
    return 0;
  }
}

int _getbytesEther(char *buf, int cnt) {
  int i;

  for (i = 0; i < cnt; i++) {
    buf[i] = (char)_getcharEther();
  }
  return (i);
}

static int getPacketEther(char *cmd, char *tmppkt, char *err,
                          frame_info *fr_info) {
  char *pkt;
  unsigned char pkt_cmd;
  unsigned int pkt_len;
  unsigned short len;
  unsigned short crc, pkt_crc = 0;
  unsigned char byte_check;
  //	int			err =0;
  /*	4Byte : SYNC (0x16,0x16,0x16,0x16) */
  if (_getsyncEther() < 0)
    return (-1);

  pkt = tmppkt;
  len = 0;

  byte_check = (char)_getcharEther();
  if (byte_check != 0x08) {

    /*Source id*/
    fr_info->srcID_type = *(pkt + len++) = (char)byte_check;
    fr_info->srcID_branch = *(pkt + len++) = (char)_getcharEther();
    fr_info->srcID_port = *(pkt + len++) = (char)_getcharEther();
    fr_info->srcID_id = *(pkt + len++) = (char)_getcharEther();
    /*Dest  id*/
    fr_info->destID_type = *(pkt + len++) = (char)_getcharEther();
    fr_info->destID_branch = *(pkt + len++) = (char)_getcharEther();
    fr_info->destID_port = *(pkt + len++) = (char)_getcharEther();
    fr_info->destID_id = *(pkt + len++) = (char)_getcharEther();

  } else {
    *(pkt + len++) = (char)byte_check;
  }

  /* cmd */
  pkt_cmd = *(pkt + len++) = (char)_getcharEther();

  /* length */
  pkt_len = *(pkt + len++) = (char)_getcharEther();
  pkt_len <<= 8;
  pkt_len |= *(pkt + len++) = (char)_getcharEther();
  if (pkt_len > 1500) {
    printf("len error: %d\n", pkt_len);
    return (-2);
  }

#if PROTO_DEBUG
  // str_len += sprintf(&err[str_len], "cmd:%x\n",pkt_cmd);
  // str_len += sprintf(&err[str_len], "len:%d:%x\n",pkt_len,pkt_len);
  printf("cmd:%x\n", pkt_cmd);
  printf("len:%d\n", pkt_len);
#endif

  _getbytesEther(pkt + len, pkt_len);
  len += pkt_len;
  /* get CRC */
  pkt_crc = (char)_getcharEther();
  pkt_crc <<= 8;
  pkt_crc |= (char)_getcharEther();

  // crc = Generate_CRC((char *)(pkt), len);
  //
  // if (crc != pkt_crc) {
  //	printf("crc error : %x<->%x | len=%d\n",crc,pkt_crc,len);
  //	return (-2);
  //}
  *cmd = pkt_cmd;

  return (len);
}

/*tcp/ip getsync*/
static int _getsyncEther(void) {
  char sync[4];
  int i;

  for (i = 0; i < 4; i++)
    sync[i] = 0;

  for (i = 0; i < 4; i++) {
    sync[i] = (char)rx_buf[i];
  }

  if (sync[0] == START && sync[1] == START && sync[2] == START &&
      sync[3] == START) {
    return 1;
  } else if (sync[0] == SYNC && sync[1] == SYNC && sync[2] == SYNC &&
             sync[3] == SYNC) {
    return 1;
  } else if (sync[0] == CTLC && sync[1] == CTLC && sync[2] == CTLC &&
             sync[3] == CTLC) {
    return -2;
  } else {
    return -1;
  }
}

int txTest(int i) {
  int len;

  unsigned short u16Val;
  signed short s16Val;
  signed int s32Val;

  len = 0;
  tx_buf[len] = 254 - i;
  len += 1;
  tx_buf[len] = 100 - i;
  len += 1;
  tx_buf[len] = 64 - i;
  len += 1;
  tx_buf[len] = 32 - i;
  len += 1;

  s16Val = -1600;
  memcpy((void *)&tx_buf[len], (void *)&s16Val, 2);
  len += 2;

  s16Val = 3200;
  memcpy((void *)&tx_buf[len], (void *)&s16Val, 2);
  len += 2;

  for (i = 0; i < 16; i++)
    tx_buf[len++] = 65 + i;

  s32Val = -100000;
  memcpy((void *)&tx_buf[len], (void *)&s32Val, 4);
  len += 4;

  s32Val = 300000;
  memcpy((void *)&tx_buf[len], (void *)&s32Val, 4);
  len += 4;

  tx_buf[len] = -10 + i;
  len += 1;
  tx_buf[len] = -20 + i;
  len += 1;

  return len;
}

// extern void PsaStatReq(char *buf, short *Freq, short *Chan);
static short PSA_Chan = 0;
// extern unsigned int	FrameCnt;
// extern unsigned int	TotFrame;
// extern unsigned char	Dn_version;
static short table_index = 0;

void _protocolUdp(int fd, struct sockaddr_in client_addr,
                  socklen_t clnt_adr_sz) {
  static int init_flag = 0;
  unsigned char cmd, rcmd;
  int len = 0, status = 0, i;
  unsigned char graph_path;
  int retval = 0;
  int tcnt = 0;

  int error;
  short siso_ch, mimo_ch;
  char end_str[9] = "endofdata";
  char type, band, br;
  short Band_sel = 0;
  char *path_file = "/data/app/update.sh";
  char file_name[50];
  short totFrame, curFrame;

  struct downDesc downDesc;
  struct downParam param;

  struct tbl_desc *pdesc;
  unsigned char tblFreq, tblType;

  tlen = 0;
  frame_info fr_info;
  status = getPacketEther((char *)&cmd, (char *)rx_buf, NULL, &fr_info);
  if (status == -2) {
    return;
  }
  if (status == -1) {
    return;
  }

  if (rx_buf[0] != 0x08) {
  memset(tx_buf, 0, 1500);
  switch (cmd) {
  case TREE_REQ:
    len = __TreeAck(tx_buf, &fr_info,TREE_ACK);
    sendto(udpServerFd, tx_buf, len, 0, (struct sockaddr *)&client_addr,
           clnt_adr_sz);
    break;
//   case TABLE_STAT_REQ:
//     retval = TblStatReq(rx_buf, &table_index, &tblType, &pdesc);
//     len =
//         TblStatAck(tx_buf, table_index, TABLE_STAT_ACK, tblType, pdesc, retval);
//     sendto(udpServerFd, tx_buf, len, 0, (struct sockaddr *)&client_addr,
//            clnt_adr_sz);
//     break;

//   case TABLE_CTRL_REQ:
//     retval = TblCtrlReq(rx_buf, &tblType, &pdesc);
//     len = TblStatAck(tx_buf, 0xFF, TABLE_CTRL_ACK, tblType, pdesc, retval);
//     sendto(udpServerFd, tx_buf, len, 0, (struct sockaddr *)&client_addr,
//            clnt_adr_sz);
//     break;

  case PSA_STAT_REQ:
  //confPsaChpwr(PSA_Chan, 0, 1023);
  PsaStatReq(rx_buf, &Band_sel, &PSA_Chan);
    len = PsaStatAck(tx_buf,  &fr_info, Band_sel, PSA_Chan, PSA_STAT_ACK);
    sendto(udpServerFd, tx_buf, len, 0, (struct sockaddr *)&client_addr,
           clnt_adr_sz);
    break;

  case MAIN_STAT_REQ:
    len = MainStatAck(tx_buf, &fr_info, MAIN_STAT_ACK);
    sendto(udpServerFd, tx_buf, len, 0, (struct sockaddr *)&client_addr,
           clnt_adr_sz);

    break;

  case MAIN_CTRL_REQ:
    MainCtrlReq(rx_buf);
    len = MainStatAck(tx_buf, &fr_info, MAIN_CTRL_ACK);
    sendto(udpServerFd, tx_buf, len, 0, (struct sockaddr *)&client_addr,
           clnt_adr_sz);
    break;


  case SYS_STAT_REQ:
    SysStatReq(rx_buf,&fr_info,  &Band_sel);
    len = SysStatAck(tx_buf,&fr_info, Band_sel, SYS_STAT_ACK);
    uartWrites(uart_idx, (u8 *)tx_buf, len);
    break;

  case MODEM_STAT_REQ:
    len = ModemStatAck(tx_buf, 0, 0xB0);
    sendto(udpServerFd, tx_buf, len, 0, (struct sockaddr *)&client_addr,
           clnt_adr_sz);
    break;

  case MODEM_CTRL_REQ:
    ModemCtrlReq(rx_buf, &Band_sel);
    if (reset_flag) {

      char *path_file = "/data/app/reboot.sh";
      reset_flag = 0;
      if (!access(path_file, F_OK)) {
        execl("/data/app/reboot.sh", "sh", NULL);
      } else {
        printf("Not Exist reboot Script File!\n");
      }
    }

    break;
#if 0
		case DOWN_END_REQ : //0x12
			memset(file_name,0,50);
			WebUIDNReq(rx_buf,file_name);

			if(!access(path_file, F_OK)) {
				//printf("S/W File Update.....\n");
				//system("sh /etc/init.d/psr_update_v01.sh");
				printf("S/W File Update File name:%s\n",file_name);
				execl("/data/app/update.sh","sh", file_name, NULL);
				//execl(UPDATE_SCRIPT,"sh",str1,str2,str3,str4,NULL);
			//	printf("Exist Update Script File!\n");
			}
			else {
				printf("Not Exist Update Script File!\n");	               
			}    					
			break;

#endif
    // case DownloadCMD :
    // 	retval = DownKickReq(rx_buf, &downDesc, &param);
    // 	{
    // 		tx_buf[0] = _ACK;
    // 		tx_buf[1] = Dn_version;
    // 		tx_buf[2] = (u8)(TotFrame >> 8);
    // 		tx_buf[3] = (u8)(TotFrame	    );

    // 	}

    len = DownKickAck(tx_buf, DOWN_START_ACK, &downDesc, &param, retval);
    sendto(udpServerFd, tx_buf, len, 0, (struct sockaddr *)&client_addr,
           clnt_adr_sz);
    //			printf("DownloadCMD[%d]\n",tcnt);
    break;

  case DownloadCMDConfirm:
    //			printf("DownloadCMDConfirm[%02x][%d]\n",WRCSRecv->Command,WRCSRecv->SubLength);
    {
      tx_buf[0] = _ACK;
      len = 1;
    }
    //			retval = DownDataReq(rx_buf, &downDesc, &param);
    DownDataAck(tx_buf, DOWN_DATA_ACK, &downDesc, &param, retval);
    sendto(udpServerFd, tx_buf, len, 0, (struct sockaddr *)&client_addr,
           clnt_adr_sz);
    break;

  case DownloadDataCMD:
    //			param.f_len = WRCSRecv->SubLength - 2;

    retval = DownDataReq(rx_buf, &downDesc, &param);
    {
      if (retval)
        tx_buf[0] = _NACK;
      else
        tx_buf[0] = _ACK;
      tx_buf[1] = (u8)(param.curFrame >> 8);
      tx_buf[2] = (u8)(param.curFrame);

      len = 3;
    }
    DownDataAck(tx_buf, DOWN_DATA_ACK, &downDesc, &param, retval);
    sendto(udpServerFd, tx_buf, len, 0, (struct sockaddr *)&client_addr,
           clnt_adr_sz);
    ;
    break;

  case DownloadDataCMDConfirm:
    retval = DownTermReq(rx_buf, &downDesc, &param);
    {
      short curFrame;
      curFrame = param.curFrame + 1;

      if (retval)
        rx_buf[0] = _NACK;
      else
        rx_buf[0] = _ACK;

      rx_buf[1] = (u8)(curFrame >> 8);
      rx_buf[2] = (u8)(curFrame);
      rx_buf[3] = (u8)(param.totCRC >> 8);
      rx_buf[4] = (u8)(param.totCRC);

      len = 5;
    }
    printf("DownloadDataCMD[%d]\n", retval);
    len = DownTermAck(tx_buf, totFrame, curFrame, DOWN_END_ACK, retval);
    sendto(udpServerFd, tx_buf, len, 0, (struct sockaddr *)&client_addr,
           clnt_adr_sz);
    ;

    //			tcnt = StatusAck(tx_buf, SubID,WRCSSend->SubData, len,
    // DownloadDataCMDConfirm); 			putGUIbyte(tx_buf,tcnt);

    if (retval == 0) {
      //				download_update(&downDesc, &param);

#if 0
				char *path_file = "/data/app/update.sh";

				if(!access(path_file, F_OK)) {
					//printf("S/W File Update.....\n");
					execl("/data/app/update.sh","sh", downDesc.filename,NULL);
				}
				else {
					printf("Not Exist Update Script File!\n");	               
				}
#endif
#if 1
      {
        reset_flag = 1;
        sleep(6);

        if (reset_flag) {
          char *path_file = "/data/app/reboot.sh";

          reset_flag = 0;

          if (!access(path_file, F_OK)) {
            printf("GUI S/W File Update.....\n");
            execl("/data/app/reboot.sh", "sh", NULL);
          } else {
            printf("Not Exist Update Script File!\n");
          }
        }
      }
#endif
    }
    break;

  case DOWN_START_REQ:
    printf("DOWN_START_REQ\n");
    retval = DownKickReq(rx_buf, &downDesc, &param);
    len = DownKickAck(tx_buf, DOWN_START_ACK, &downDesc, &param, retval);
    sendto(udpServerFd, tx_buf, len, 0, (struct sockaddr *)&client_addr,
           clnt_adr_sz);

    break;

  case DOWN_DATA_REQ:
    printf("DOWN_DATA_REQ\n");
    retval = DownDataReq(rx_buf, &downDesc, &param);
    DownDataAck(tx_buf, DOWN_DATA_ACK, &downDesc, &param, retval);
    sendto(udpServerFd, tx_buf, len, 0, (struct sockaddr *)&client_addr,
           clnt_adr_sz);
    break;

  case DOWN_END_REQ:
    printf("DOWN_END_REQ\n");
    retval = DownTermReq(rx_buf, &downDesc, &param);
    len = DownTermAck(tx_buf, totFrame, curFrame, DOWN_END_ACK, retval);
    sendto(udpServerFd, tx_buf, len, 0, (struct sockaddr *)&client_addr,
           clnt_adr_sz);

    if (retval == 0) {

      char *path_file = "/data/app/update.sh";

      if (!access(path_file, F_OK)) {
        // printf("S/W File Update.....\n");
        execl("/data/app/update.sh", "sh", downDesc.filename, NULL);
      } else {
        printf("Not Exist Update Script File!\n");
      }
    }

    break;

#if 0



		case DownloadDataCMD :
			param.f_len = WRCSRecv->SubLength - 2;
			
			retval = Aid_DownDataReq(WRCSRecv->SubData, &downDesc, &param);  
			{
				if(retval) 	WRCSSend->SubData[0] = _NACK; 
				else 		WRCSSend->SubData[0] = _ACK; 
				WRCSSend->SubData[1] = (INT8U)(param.curFrame>> 8);
				WRCSSend->SubData[2] = (INT8U)(param.curFrame	  );

				len = 3;
			}	
//			printf("2 DownloadDataCMD[%02x][%d]>[%d][%d]->[%d]\n",WRCSRecv->Command,WRCSRecv->SubLength,param.curFrame,param.f_len,param.f_offset);
			tcnt = StatusAck(tx_buf, SubID,WRCSSend->SubData, len, DownloadDataCMD);
			putGUIbyte(tx_buf,tcnt);
		break;

		case DownloadDataCMDConfirm :
			retval = Aid_DownTermReq(WRCSRecv->SubData, &downDesc, &param);
			{
				short				curFrame;
				curFrame = param.curFrame +1;

				if(retval) 	WRCSSend->SubData[0] = _NACK; 
				else 		WRCSSend->SubData[0] = _ACK; 

				WRCSSend->SubData[1] = (INT8U)(curFrame>> 8);
				WRCSSend->SubData[2] = (INT8U)(curFrame	   );
				WRCSSend->SubData[3] = (INT8U)(param.totCRC>> 8);
				WRCSSend->SubData[4] = (INT8U)(param.totCRC    );

				len = 5;
			}
			printf("DownloadDataCMD[%d]\n",retval);
			tcnt = StatusAck(tx_buf, SubID,WRCSSend->SubData, len, DownloadDataCMDConfirm);
			putGUIbyte(tx_buf,tcnt);
			if(retval == 0) {
				download_update(&downDesc, &param);

				{
					reset_flag = 1;
					sleep(6);
	
					if(reset_flag) 
					{
						char *path_file = "/data/app/reboot.sh";
					
						reset_flag = 0;
					
						if(!access(path_file, F_OK)) {
							printf("GUI S/W File Update.....\n");
							execl("/data/app/reboot.sh","sh", NULL);
						}
						else {
							printf("Not Exist Update Script File!\n");
						}																			
					}
				}
				
			}			
		break;

		case DOWN_START_REQ :
			printf("DOWN_START_REQ\n");
			retval = DownKickReq(rx_buf, &downDesc, &param);
			len = DownKickAck(tx_buf, DOWN_START_ACK, &downDesc, &param, retval);
    		putGUIbyte(tx_buf,len);		// UART
			break;

		case DOWN_DATA_REQ :
			printf("DOWN_DATA_REQ\n");
			retval = DownDataReq(rx_buf, &downDesc, &param);  
			DownDataAck(tx_buf, DOWN_DATA_ACK, &downDesc, &param, retval);
    		putGUIbyte(tx_buf,len);		// UART
    		break;

		case DOWN_END_REQ :
			printf("DOWN_END_REQ\n");
			retval =DownTermReq(rx_buf, &downDesc, &param);
			len = DownTermAck(tx_buf, totFrame, curFrame, DOWN_END_ACK, retval);
    		putGUIbyte(tx_buf,len);		// UART

			if(retval == 0) {

				char *path_file = "/data/app/update.sh";

				if(!access(path_file, F_OK)) {
					//printf("S/W File Update.....\n");
					execl("/data/app/update.sh","sh", downDesc.filename,NULL);
				}
				else {
					printf("Not Exist Update Script File!\n");	               
				}    										
			}

    		break;
#endif

    // case 0x10 : // Main status
    // //printf("UDP REG TP1\n");
    // Main2StatReq(rx_buf,&type,&band,&br,&siso_ch,&mimo_ch);

    // len = Main2StatAck(tx_buf, type, band, br, 0x90);
    // strncpy(&tx_buf[len],&end_str[0],9);
    // sendto(fd,tx_buf,len+9,0, (struct sockaddr*)&client_addr, clnt_adr_sz);

    // break;

    //	// Spectrum ����Ÿ�� ���� ������.
    //	case 0x10 : // Main status
    //		//printf("UDP REG TP1\n");
    //		Main2StatReq(rx_buf,&type,&band,&br,&siso_ch,&mimo_ch);
    //
    //		len = Main2StatAck(tx_buf, type, band, br, 0x90);
    //		strncpy(&tx_buf[len],&end_str[0],9);
    //		sendto(fd,tx_buf,len+9,0, (struct sockaddr*)&client_addr,
    // clnt_adr_sz);
    //
    //		break;
    //
    //	case 0x11 : // Main control
    //		Main2CtrlReq(rx_buf,&type,&band,&br);
    //
    //		len = Main2StatAck(tx_buf, type, band, br, 0x91);
    //		strncpy(&tx_buf[len],&end_str[0],9);
    //		sendto(fd,tx_buf,len+9,0, (struct sockaddr*)&client_addr,
    // clnt_adr_sz);
    //
    //		break;
    //
    //	case 0x29 :	// ����Ʈ�� ��û(Request  Spectrum)
    //		//printf("UDP REG TP2\n");
    //
    //		Psa2Req(rx_buf, &type, &band, &br, &siso_ch, &mimo_ch);
    //
    //		//printf("BAND: %d, SISO: %d, MIMO:%d\n",band,siso_ch,mimo_ch);
    //		confPsaSisoChpwr(siso_ch, band, 0, 0);
    //		confPsaMimoChpwr(mimo_ch, band, 0, 0);
    //		len = Psa2Ack(tx_buf,  type, band, br, siso_ch, mimo_ch, 0xA9);
    //
    //		strncpy(&tx_buf[len],&end_str[0],9);
    //		sendto(fd,tx_buf,len+9,0, (struct sockaddr*)&client_addr,
    // clnt_adr_sz); 		break;
    //
    //	case 0x39 :	// SU Main �׸� ���⺸��
    //
    //		HeartbeatReport(rx_buf);
    //
    //	//	case SYS_RST_REQ :
    //	//		//SysResetAck(tx_buf, SYS_RST_ACK);
    //	//		break;
    //
  default:
    break;
  }
    } else {
    len = CheckAck(tx_buf, DEVICE_ID_LOOKUP_ACK);
    sendto(udpServerFd, tx_buf, len, 0, (struct sockaddr *)&client_addr,
           clnt_adr_sz);
  }
}

static void *protocol_udp(void) {
  struct sockaddr_in server_addr, client_addr;
  int cl_fd, maxfd, fd_num, sockfd;
  int len, i, readn;
  int opts;
  int fds;
  socklen_t clnt_adr_sz;
  fd_set readfds, tmpfds;
  struct timeval timeout;
  int time;
  static int time_out = 0;

  if ((udpServerFd = socket(PF_INET, SOCK_DGRAM, 0)) == -1) {
    printf("Server : Can't open udp server socket\n");
    return 0;
  }
  memset(&server_addr, 0x00, sizeof(server_addr));

  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(UDP_PORT);
  server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
  memset(&(server_addr.sin_zero), 8, sizeof(server_addr.sin_zero));

  time = 1;
  setsockopt(udpServerFd, SOL_SOCKET, SO_REUSEADDR, &time, sizeof(time));

  int flags = fcntl(udpServerFd, F_GETFL, 0);
  fcntl(udpServerFd, F_SETFL, flags | O_NONBLOCK);

  if (bind(udpServerFd, (struct sockaddr *)&server_addr, sizeof(server_addr)) <
      0) {
    printf("[local gui] Can't bind local address.\n");
    return 0;
  }

  FD_ZERO(&readfds);
  FD_SET(udpServerFd, &readfds);
  maxfd = udpServerFd;
  while (1) {
    if (!(time_out % 40)) {
    }
    time_out++;

    tmpfds = readfds;
    timeout.tv_sec = 2;
    timeout.tv_usec = 0;
    fd_num = select(maxfd + 1, &tmpfds, 0, 0, &timeout);
    // check_update();
    if (fd_num <= 0) {
      continue;
    }

    for (fds = 0; fds < maxfd + 1; fds++) {
      if (FD_ISSET(fds, &tmpfds)) {
         clnt_adr_sz = sizeof(client_addr);

        len = recvfrom(udpServerFd, rx_buf, 1500, 0,
                       (struct sockaddr *)&client_addr, &clnt_adr_sz);
        printf(
            "[UDP Server_TEST!!]I got a connection from (%s , %d),length:%d\n",
            inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port), len);

        printf("==Rx==\n");
        for (i = 0; i < len; i++) {
          printf("%02x ", rx_buf[i]);
        }
        printf("\n");
        // len = txTest(time++);

        // sendto(udpServerFd, tx_buf, len, 0, (struct sockaddr *)&client_addr,
        //        clnt_adr_sz);
        if (len == 0) {
          FD_CLR(fds, &readfds);
          close(fds);
          printf("closed udp clinet fd: %d \n", fds);
        } else {
          selfd = fds;
          _protocolUdp(fds, client_addr, clnt_adr_sz);
          memset(rx_buf, 0x0, sizeof(rx_buf));
        }
      }
    }
  }
  close(udpServerFd);
}

void init_udp(void) {
  pthread_t p_thread;
  int status;
  char msg[] = "protocol thread";

  status = pthread_create(&p_thread, NULL, protocol_udp, (void *)msg);
  if (status < 0) {
    printf("UDP Server thread create fail!\n");
    exit(0);
  } else {
    pthread_detach(p_thread);
    printf("UDP Server thread Start..[%d]!!\n", status);
  }
}

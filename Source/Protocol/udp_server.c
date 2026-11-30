/* udp_server.c
 */ 
#include <stdio.h>
#include <termios.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <math.h>
#include <fcntl.h>
#include <sys/fcntl.h>
#include <pthread.h>

#include <string.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/time.h>
#include <sys/select.h>

#include <sys/types.h>
#include <sys/stat.h>
#include <sys/signal.h>
#include <sys/poll.h>

#include <sys/wait.h>

#include <pthread.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#include <net/if.h>

#include "sys/socket.h"
#include "netinet/in.h"
#include "stddefs.h"
#include "config.h"

#include "protocol_private.h"

#define UDP_PORT	10000

#define ESCKEY    	0x1B    /* control-c */
#define SYNC    	0x16	/* AMP Sync */
#define START   	0xFF	/* Serial Sync */
#define AID			0x01		
#define SERIAL		0x00
#define SYNC_AID	0x01	
#define SYNC_SERI	0x02
#define CTLC 0x03 			/* control-c */

/////////////////////////////////////////////////////////////////////////
//OS_EVENT	*down_flag;

static char rx_udp_buf[1500];  

//unsigned char		download_pool[1024*1024*7];

int set_flag = 1;  /*Download or FPGA Setting*/
unsigned char fpga_config=0;
unsigned char band_config[2]={0,};
int modem_download_flag = 1;  /*���� ���� Firmware �ٿ�ε�*/

static int tlen=0;
static int recflag=0;
int fd;   //serial port handle or socket client
int selfd;
static struct downDesc *_downDesc;
static char *argv[10];
static int _getsyncEther(void);

int udpServerFd;
static char rx_buf[3000];  ///1500
static char tx_buf[3000];  ///1500 
//static char rx_udp_buf[1500];  

extern int	reset_flag;

int _getcharEther(void)
{   
	if(tlen<sizeof(rx_buf)-1)	{
		/*sync 4byte ���� ����*/
		return rx_buf[4+tlen++];
	}	
	else {
		tlen=0;
		printf("overfloww rx_buf[%d]\n",tlen);
		return 0;	
	}	
}	

int _getbytesEther(char *buf, int cnt)
{
    int i;
    
    for(i=0;i<cnt;i++) {
    	buf[i] = (char)_getcharEther();    	
    }
    return(i);
}

static int getPacketEther(char *cmd, char *tmppkt, char *err)
{
	char			*pkt;
	unsigned char 	pkt_cmd;
	unsigned int 	pkt_len;
	unsigned short 	len;
	unsigned short 	crc, pkt_crc=0;
//	int			err =0;
	/*	4Byte : SYNC (0x16,0x16,0x16,0x16) */
    if (_getsyncEther() < 0)
    	return (-1);

  	pkt = tmppkt;
	len = 0;

	/*	1Byte : Reserved
	 * 	1Byte : command
	 * 	2Byte : sub Data Length
	 */

	/* reserved	*/
	*(pkt + len++) = (char)_getcharEther();

	/* cmd */
	pkt_cmd = *(pkt + len++) = (char)_getcharEther();

	/* length */
	pkt_len = *(pkt + len++) = (char)_getcharEther(); 
	pkt_len <<= 8;
	pkt_len |= *(pkt + len++) = (char)_getcharEther();
	if(pkt_len > 1500 ) {
		printf("len error: %d\n",pkt_len);
		return (-2);
	}

#if PROTO_DEBUG
	//str_len += sprintf(&err[str_len], "cmd:%x\n",pkt_cmd);
	//str_len += sprintf(&err[str_len], "len:%d:%x\n",pkt_len,pkt_len);
	printf("cmd:%x\n",pkt_cmd);           
	printf("len:%d\n",pkt_len);
#endif	

	_getbytesEther(pkt+len,pkt_len);
	len+=pkt_len;
	/* get CRC */
	pkt_crc = (char)_getcharEther();
	pkt_crc <<= 8;
	pkt_crc |= (char)_getcharEther();

	//crc = Generate_CRC((char *)(pkt), len);
//
	//if (crc != pkt_crc) {
	//	printf("crc error : %x<->%x | len=%d\n",crc,pkt_crc,len);
	//	return (-2);
	//}
	*cmd = pkt_cmd;
	
	return (len); 
}

/*tcp/ip getsync*/
static int _getsyncEther(void)
{
    char   	sync[4];                                                            
	int		i;

	for(i=0;i<4;i++)
		sync[i] = 0;

	for(i=0;i<4;i++) {
		sync[i] = (char)rx_buf[i];
	}
	
	if (sync[0] == START && sync[1] == START && sync[2] == START && sync[3] == START) {
		return 1;
	} else if (sync[0] == SYNC && sync[1] == SYNC && sync[2] == SYNC && sync[3] == SYNC) {
		return 1;
	} 
	else if (sync[0] == CTLC && sync[1] == CTLC && sync[2] == CTLC && sync[3] == CTLC)
	{
		return -2;
	}
	else {
		return  -1;
	}
}

int txTest(int i)
{
	int len;

	unsigned short				u16Val;
	signed short				s16Val;
	signed int					s32Val;
				
	len = 0;
	tx_buf[len] = 254-i; len +=1;
	tx_buf[len] = 100-i; len +=1;
	tx_buf[len] = 64-i;  len +=1;
	tx_buf[len] = 32-i;  len +=1;

	s16Val = -1600;
	memcpy((void *)&tx_buf[len], (void *)&s16Val, 2); len+=2;      

	s16Val = 3200;
	memcpy((void *)&tx_buf[len], (void *)&s16Val, 2); len+=2;      

	for(i=0;i<16;i++)
		tx_buf[len++] = 65+i;

	s32Val = -100000;
	memcpy((void *)&tx_buf[len], (void *)&s32Val, 4); len+=4;      

	s32Val = 300000;
	memcpy((void *)&tx_buf[len], (void *)&s32Val, 4); len+=4;      

	tx_buf[len] = -10+i; len +=1;
	tx_buf[len] = -20+i; len +=1;
	
	return len;
}

//extern void PsaStatReq(char *buf, short *Freq, short *Chan);
static	short	PSA_Chan=0;
// extern unsigned int	FrameCnt;
// extern unsigned int	TotFrame;
// extern unsigned char	Dn_version;
static	short	table_index=0;

void _protocolUdp(int fd, struct sockaddr_in client_addr, socklen_t clnt_adr_sz)
{
	static int 				init_flag = 0;
	unsigned char 			cmd,rcmd;
	int						len=0, status=0,i;
	unsigned char 			graph_path;
	int						retval = 0;
	int tcnt = 0;

	int						error;
	short					siso_ch,mimo_ch;
	char 					end_str[9]="endofdata"; 
	char					type, band, br;
	short					Band_sel=0;
	char					*path_file = "/data/app/update.sh";
	char					file_name[50];
	short					totFrame,curFrame;

	struct downDesc			downDesc;
	struct downParam 		param;

	struct tbl_desc		*pdesc;
	unsigned char		tblFreq, tblType;

	tlen =0;

	status = getPacketEther((char *)&cmd, (char *)rx_buf, NULL);
	//printf("==RX_BUF START==\n");
	//for(i=0;i<status;i++) {
	//	printf("%02x ",rx_buf[i]);							
	//}	
	//printf("\n");
	if (status == -2) {
		//printf(22222222222222);
		return;
	}
	if (status == -1) {
		//printf(11111111111111);
		return;
	}	
	
	memset(tx_buf,0,1500);
	//printf("33333333333\n");
//	printf("cmd[%x]\n",cmd);
	switch (cmd) {
		 case TABLE_STAT_REQ :			 
//			 printf("0 TABLE_STAT_REQ\n");
			 retval = TblStatReq(rx_buf,&table_index,&tblType,&pdesc);
//			 printf("1 table_index [%d]\n",table_index);

			 len = TblStatAck(tx_buf,table_index, TABLE_STAT_ACK, tblType, pdesc, retval);
			 sendto(udpServerFd,tx_buf,len,0, (struct sockaddr*)&client_addr, clnt_adr_sz);
			 break;

		 case TABLE_CTRL_REQ :
			 retval = TblCtrlReq(rx_buf,&tblType,&pdesc);
			 len = TblStatAck(tx_buf,0xFF, TABLE_CTRL_ACK, tblType, pdesc, retval);
			 sendto(udpServerFd,tx_buf,len,0, (struct sockaddr*)&client_addr, clnt_adr_sz);
//			 printf("TABLE_CTRL_REQ\n");
			 break;


		 case PSA_STAT_REQ :
			 PsaStatReq(rx_buf, &Band_sel, &PSA_Chan);
//			 printf("PSA_STAT_REQ[%d][%d]\n",Band_sel,PSA_Chan);

			 confPsaChpwr(PSA_Chan, 0, 1023);
			 len = PsaStatAck(tx_buf, Band_sel, PSA_Chan, PSA_STAT_ACK);
			 sendto(udpServerFd,tx_buf,len,0, (struct sockaddr*)&client_addr, clnt_adr_sz);
			 break;

		 case MAIN_STAT_REQ : // Main status
		 	len = MainStatAck(tx_buf, 0, MAIN_STAT_ACK);
//			printf("MAIN_STAT_REQ [%d]\n",len);

		 		//for(i=0;i<len;i++) {
				//	printf("%02x ",tx_buf[i]);							
				//}
				//printf("\n");
		 	//printf("ACK len:%d\n",len);
		 	//strncpy(&tx_buf[len],&end_str[0],9);
		 	sendto(udpServerFd,tx_buf,len,0, (struct sockaddr*)&client_addr, clnt_adr_sz);
	
		 	break;
		 	
		case MAIN_CTRL_REQ : // Main control
			//printf("==MAIN CTRL START==\n");
			MainCtrlReq(rx_buf, &Band_sel);
			//len = MainCtrlReq(rx_buf, 0, 0x81);
			//len = MainStatAck(tx_buf, 0, 0x81);
			len = MainStatAck(tx_buf, Band_sel, MAIN_CTRL_ACK);
		 	sendto(udpServerFd,tx_buf,len,0, (struct sockaddr*)&client_addr, clnt_adr_sz);
			break;

		 case MODEM_STAT_REQ : // Modem status
		 	len = ModemStatAck(tx_buf, 0, 0xB0);
		 	sendto(udpServerFd,tx_buf,len,0, (struct sockaddr*)&client_addr, clnt_adr_sz);
			break;

		case MODEM_CTRL_REQ : // Modem control
			//printf("==MODEM CTRL START==\n");
			ModemCtrlReq(rx_buf, &Band_sel);
			//printf("len:%d\n", status);

    		if(reset_flag) {
				
				char *path_file = "/data/app/reboot.sh";
				reset_flag = 0;
				if(!access(path_file, F_OK)) {
					execl("/data/app/reboot.sh","sh", NULL);
				}
				else {
					printf("Not Exist reboot Script File!\n");	               
				}    										    			    			
    		}

			//for(i=0;i<status;i++) {			
			//	printf("%02x ",rx_buf[i]);
			//}
			//printf("\n");

		 	//len = ModemStatAck(tx_buf, 0, 0xB1);
		 	//sendto(udpServerFd,tx_buf,len,0, (struct sockaddr*)&client_addr, clnt_adr_sz);		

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
		 	sendto(udpServerFd,tx_buf,len,0, (struct sockaddr*)&client_addr, clnt_adr_sz);
//			printf("DownloadCMD[%d]\n",tcnt);
		break;

		case DownloadCMDConfirm :
//			printf("DownloadCMDConfirm[%02x][%d]\n",WRCSRecv->Command,WRCSRecv->SubLength);
			{
				tx_buf[0] = _ACK; 
 				len = 1;
			}
//			retval = DownDataReq(rx_buf, &downDesc, &param);  
			DownDataAck(tx_buf, DOWN_DATA_ACK, &downDesc, &param, retval);
		 	sendto(udpServerFd,tx_buf,len,0, (struct sockaddr*)&client_addr, clnt_adr_sz);
		break;

		case DownloadDataCMD :
//			param.f_len = WRCSRecv->SubLength - 2;
			
			retval = DownDataReq(rx_buf, &downDesc, &param);  
			{
				if(retval) 	tx_buf[0] = _NACK; 
				else 		tx_buf[0] = _ACK; 
				tx_buf[1] = (u8)(param.curFrame>> 8);
				tx_buf[2] = (u8)(param.curFrame	  );

				len = 3;
			}	
			DownDataAck(tx_buf, DOWN_DATA_ACK, &downDesc, &param, retval);
		 	sendto(udpServerFd,tx_buf,len,0, (struct sockaddr*)&client_addr, clnt_adr_sz);;
		break;

		case DownloadDataCMDConfirm :
			retval = DownTermReq(rx_buf, &downDesc, &param);
			{
				short				curFrame;
				curFrame = param.curFrame +1;

				if(retval) 	rx_buf[0] = _NACK; 
				else 		rx_buf[0] = _ACK; 

				rx_buf[1] = (u8)(curFrame>> 8);
				rx_buf[2] = (u8)(curFrame	   );
				rx_buf[3] = (u8)(param.totCRC>> 8);
				rx_buf[4] = (u8)(param.totCRC    );

				len = 5;
			}
			printf("DownloadDataCMD[%d]\n",retval);
			len = DownTermAck(tx_buf, totFrame, curFrame, DOWN_END_ACK, retval);
		 	sendto(udpServerFd,tx_buf,len,0, (struct sockaddr*)&client_addr, clnt_adr_sz);;

//			tcnt = StatusAck(tx_buf, SubID,WRCSSend->SubData, len, DownloadDataCMDConfirm);
//			putGUIbyte(tx_buf,tcnt);
			
			if(retval == 0) {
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
#endif

				
			}			
		break;

		case DOWN_START_REQ :
			printf("DOWN_START_REQ\n");
			retval = DownKickReq(rx_buf, &downDesc, &param);
			len = DownKickAck(tx_buf, DOWN_START_ACK, &downDesc, &param, retval);
		 	sendto(udpServerFd,tx_buf,len,0, (struct sockaddr*)&client_addr, clnt_adr_sz);
			
			break;

		case DOWN_DATA_REQ :
			printf("DOWN_DATA_REQ\n");
			retval = DownDataReq(rx_buf, &downDesc, &param);  
			DownDataAck(tx_buf, DOWN_DATA_ACK, &downDesc, &param, retval);
		 	sendto(udpServerFd,tx_buf,len,0, (struct sockaddr*)&client_addr, clnt_adr_sz);
			break;

		case DOWN_END_REQ :
			printf("DOWN_END_REQ\n");
			retval =DownTermReq(rx_buf, &downDesc, &param);
			len = DownTermAck(tx_buf, totFrame, curFrame, DOWN_END_ACK, retval);
		 	sendto(udpServerFd,tx_buf,len,0, (struct sockaddr*)&client_addr, clnt_adr_sz);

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
	//		sendto(fd,tx_buf,len+9,0, (struct sockaddr*)&client_addr, clnt_adr_sz);
	//
	//		break;
//
	//	case 0x11 : // Main control
	//		Main2CtrlReq(rx_buf,&type,&band,&br);
	//		
	//		len = Main2StatAck(tx_buf, type, band, br, 0x91);
	//		strncpy(&tx_buf[len],&end_str[0],9);
	//		sendto(fd,tx_buf,len+9,0, (struct sockaddr*)&client_addr, clnt_adr_sz);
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
	//		sendto(fd,tx_buf,len+9,0, (struct sockaddr*)&client_addr, clnt_adr_sz);
	//		break;
//
	//	case 0x39 :	// SU Main �׸� ���⺸��
//
	//		HeartbeatReport(rx_buf);
	//
//	//	case SYS_RST_REQ :
//	//		//SysResetAck(tx_buf, SYS_RST_ACK);
//	//		break;
	//						 		   
		default :
			break;
	}
}

static void *protocol_udp(void) {
	struct 				 		sockaddr_in server_addr, client_addr;
	int 					 	cl_fd, maxfd, fd_num, sockfd;
	int 					 	len,i, readn;
	int						 	opts;
	int							fds;	
	socklen_t					clnt_adr_sz;
	fd_set				 		readfds,tmpfds;   
	struct timeval 				timeout;
	int							time;
	static int 					time_out = 0;


	if((udpServerFd = socket(PF_INET, SOCK_DGRAM, 0)) == -1)
	{// udp ���� ����
	    printf("Server : Can't open udp server socket\n");
	    return 0;
	}
	memset(&server_addr, 0x00, sizeof(server_addr));
	//server_Addr �� NULL�� �ʱ�ȭ
	//printf(" ######protocol fd:%d ########\n",ServerFd);
	server_addr.sin_family = AF_INET;
	server_addr.sin_port = htons(UDP_PORT);	// htons() - ȣ��Ʈ ����Ʈ ������ ��Ʈ��ũ ����Ʈ ������ ��ȯ
	server_addr.sin_addr.s_addr = htonl(INADDR_ANY); // htonl() - �ּ� ����
	memset(&(server_addr.sin_zero),8, sizeof(server_addr.sin_zero));
	//server_addr ����
	time = 1;          // SO_REUSEADDR �� �ɼ� ���� TRUE ��
	setsockopt(udpServerFd, SOL_SOCKET, SO_REUSEADDR, &time, sizeof(time) );
	// fcntl(���� ��� ���� ��ũ����, ���� ���� ����, ����� ���� �ɼ�), ��ȯ: ���н� -1, �ܴ̿� cmd�� ���� �޶���
	int flags = fcntl(udpServerFd, F_GETFL, 0);	
	fcntl(udpServerFd, F_SETFL, flags | O_NONBLOCK);


	// bind(���� ��ũ����, �ּ� ����, ����ü�� ũ��) - ������ 0, ���н� -1 ��ȯ
	if(bind(udpServerFd, (struct sockaddr *)&server_addr, sizeof(server_addr)) <0)
	{
	    printf("[local gui] Can't bind local address.\n");
	    return 0;
	}
	        	
	FD_ZERO(&readfds);		//  ���ڷ� ���޵� �ּ��� fd_set�� ������ ��� ��Ʈ�� 0���� �ʱ�ȭ
	FD_SET(udpServerFd,&readfds);	// �Ű����� fdset���� ���޵� �ּ��� ������ �Ű������� fd�� ���޵� ���� ��ũ���� ������ ���
	maxfd=udpServerFd;
	//printf("max fd:%d\n",maxfd);
	
	//printf("__FD_SETSIZE:%d __NFDBITS:%d  fd_set:%d \n",__FD_SETSIZE,__NFDBITS,sizeof(fd_set) );
	while(1)
	{                
        if (!(time_out % 40))  { //10 15sec
//			printf("protocol Thread[%d]\n",time_out);
    	}
        time_out++;

//		printf("#####protocol Thread#####\n");
		tmpfds = readfds;
		timeout.tv_sec = 2;
		timeout.tv_usec = 0;
		fd_num = select(maxfd+1, &tmpfds, 0, 0, &timeout);  /* 	select(	maxfd - �˻� ����� �Ǵ� ���� ��ũ������ ��
																		readset - fd_set�� ������ ���ŵ� ������ ���翩�ο� ���� �ִ� ���� ��ũ���� ������ ��� ����ؼ� �� ������ �ּ� ���� ����
																		writeset - fd_set�� ������ ����ŷ ���� ������ ������ ���ɿ��ο� ���� �ִ� ���� ��ũ���� ������ ��� ����ؼ� �� ������ �ּ� ���� ����
																		exceptset - fd_set�� ������ ���ܻ�Ȳ �߻����� �� ���� �ִ� ���� ��ũ���� ������ ��� ����ؼ� �� ������ �ּ� ���� ����
																		timeout - select �Լ� ȣ�� ���Ŀ� ������ ����ŷ ���¿� ������ �ʵ��� Ÿ�Ӿƿ��� �����ϱ� ���� ���ڸ� ���� 
																		��ȯ�� - �����߻��� -1 ��ȯ, Ÿ�� �ƿ��� ���� ��ȯ �ÿ��� 0�� ��ȯ, 0���� ū ���� ��ȭ�� �߻��� ���� ��ũ������ ���� �ǹ� ) */
		//check_update();
		if(fd_num<=0) {
			continue;  		
		}
  	
  		for(fds=0; fds<maxfd+1; fds++) {  	
			if(FD_ISSET(fds, &tmpfds)) {	// �Ű����� fdset���� ���޵� �ּ��� ������ �Ű����� fd�� ���޵� ���� ��ũ���� ������ ������ ����� ��ȯ
				//printf("SOKET FD_ISSET [fd:%d]\n",fds);

				clnt_adr_sz = sizeof(client_addr);
				// recvfrom (���� ��ũ����, �ڷ������ ���� ����, ������ ����Ʈ ���� ����, ������ ���� �ɼ�, ������ ���� �ּ�����, ������ �ּ� ������ ũ��), ��ȯ: -1�� ����, -1 �ܴ̿� ���� ������ ����Ʈ ��
				len = recvfrom(udpServerFd, rx_buf, 1500,  0, (struct sockaddr *)&client_addr, &clnt_adr_sz);	
				//printf("[UDP Server_TEST!!]I got a connection from (%s , %d),length:%d\n", inet_ntoa(client_addr.sin_addr),ntohs(client_addr.sin_port),len);


				//printf("==Rx==\n");
				//for(i=0;i<len;i++) {
				//	printf("%02x ",rx_buf[i]);							
				//}
				//printf("\n");
				//len = txTest(time++);
				// sendto (���� ��ũ����, ������ ������, �������� ����Ʈ ���� ����, ������ ���� �ɼ�, ������ �ּ� ����, ������ �ּ� ������ ũ��), ��ȯ: -1�� ����, -1 �ܴ̿� ���� ������ ����Ʈ ��
				//sendto(udpServerFd,tx_buf,len,0, (struct sockaddr*)&client_addr, clnt_adr_sz);
				if(len==0) {
					FD_CLR(fds,&readfds);	// �Ű����� fdset���� ���޵� �ּ��� �������� �Ű����� fd�� ���޵� ���� ��ũ���� ������ ����
					close(fds);
					printf("closed udp clinet fd: %d \n",fds);
				}   
				else {		
					selfd = fds;	
					_protocolUdp(fds, client_addr, clnt_adr_sz);		
					memset(rx_buf,0x0,sizeof(rx_buf));	
				}
			}
		}
	}		
	close(udpServerFd);
}

void init_udp(void) {
	pthread_t	p_thread;
	int			status;
	char msg[] = "protocol thread";

	// pthread_create(���������� �Լ��� ȣ��Ǹ� �̰��� thread ID�� ����, �������� Ư���� �����ϸ� �⺻������ NULL�� ����, � ������ ���� �Լ� �����͸� �Ű������� ����,  start_routine�� ���޵� ����), ������ 0�� ����
	status = pthread_create(&p_thread, NULL, protocol_udp, (void *)msg);
	if (status < 0) {
		printf("UDP Server thread create fail!\n");
		exit(0);
	} 
	else { 
		pthread_detach(p_thread);	// Ư�� �����带 �и�. �����ϸ� 0, �����ϸ� �����ڵ� ����
		printf("UDP Server thread Start..[%d]!!\n",status);		
	}	

}

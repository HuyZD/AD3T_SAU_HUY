#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <netinet/in.h>
#include "genlib.h"
#include "Quectel.h"
#include "repeater.h"
#include "quectel_cm_mgr.h"
#include <sys/time.h>
#include <stddef.h>

extern int ttyO4;
extern struct repeater_struct *rpt_ptr;

static char AT_STATE =0;
int is_modem_registered = 0;


static int handle_reboot(const char *unused_param);
static int AT(char *buf);
static int ATE1(char *buf);
static int RDY(char *buf);
static int ATI(char *buf);
static int GMI(char *buf);
static int GMM(char *buf);
static int GMR(char *buf);
static int GSN(char *buf);

static int ICCID(char *buf);
static int CNUM(char *buf);
static int DBG(char *buf);
static int CPIN(char *buf);
static int CGDCONT(char *buf);
static int QCPDPP(char *buf);
static int TXPOWER(char *buf);
static int VERSION(char *buf);
static int USBNET(char *buf);
static int CEREG(char *buf);
static int QIACT(char *buf);
static int BAND(char *buf);

void setCGDCONT(void);
void setQCPDPP(void);

void setCGATT(void);
void getCGATT(void);
void setQIACT(void);
void getCREG(void);

int	init_apn_flag1 = 0;
int	init_apn_flag2 = 0;

typedef int (*AtResponseHandler)(char *response_data);

typedef struct {
    const char *user_command;   
    const char *at_command_str; 
    AtResponseHandler handler; 
    int type;           		
} AtCommandMapping;

int default_handler(char* resp) { printf("Response: %s\n", resp); return 0; }

#define APNIP_CMD   "AT+CGDCONT=1,\"IPV4V6\",\""APN_MODEM"\""
#define APNID_CMD   "AT$QCPDPP=1,2,\""ID_PASSWORD_MODEM"\",\""ID_USERNAME_MODEM"\""
//#define APNID_CMD   "AT$QCPDPP=1,1,\"" ID_USERNAME_MODEM "\",\"" ID_PASSWORD_MODEM "\""


static const AtCommandMapping at_command_table[] = {
    // User Command      AT Command String             Response Handler     Type
    { "at",              "AT",                         default_handler,     DATA_CRLF_NONE },
    { "ate1",            "ATE1",                       default_handler,     DATA_CRLF_NONE },
    { "ate0",            "ATE0",                       default_handler,     DATA_CRLF_NONE },
    { "ati",             "ATI",                        default_handler,     DATA_CRLF_NONE },
	{ "gmi?",            "AT+GMI",                     default_handler,     DATA_CRLF_NONE },
    { "gmi",             "AT+GMI",                     GMI,     			DATA_CRLF_NONE },
    { "gmm",             "AT+GMM",                     GMM,     			DATA_CRLF_NONE },
    { "gmr",             "AT+GMR",                     GMR,     			DATA_CRLF_NONE },
    { "cgd",             "AT+CGDCONT",                 default_handler,     DATA_EXIST },
    { "imei",            "AT+GSN",                     GSN,                 DATA_EXIST },
    { "cpin?",           "AT+CPIN?",                   CPIN,                DATA_EXIST }, //Check Sim card
    { "iccid",           "AT+QCCID",                   ICCID,               DATA_EXIST },
    { "cclk",            "AT+CCLK?",                   default_handler,     DATA_EXIST },
    { "cnum",            "AT+CNUM",                    CNUM,                DATA_EXIST },
    { "cnum?",           "AT+CNUM?",                   CNUM,                DATA_EXIST },
	{ "apnid?",          "AT$QCPDPP?",  			   default_handler,   	DATA_EXIST },
	{ "rwapnid",          "AT$QCPDPP?",  			   QCPDPP,   			DATA_EXIST },
	{ "apnid",            APNID_CMD,  					default_handler,   	DATA_EXIST },
	{ "apnidreset",       "AT$QCPDPP=1,0",  		    default_handler,   	DATA_EXIST },
	{ "apnip?",          "AT+CGDCONT?",                default_handler,    	DATA_EXIST },
	{ "rwapnip",          "AT+CGDCONT?",                CGDCONT,            DATA_EXIST },
    { "apnip",            APNIP_CMD, 					default_handler, 	DATA_EXIST },
    { "time?",           "AT+CCLK?",                   default_handler,     DATA_CRLF_NONE },
    { "csq?",             "AT+CSQ",                     default_handler,	DATA_CRLF_NONE }, //Signal Quality Report
    { "creg?",            "AT+CREG?",                   default_handler,	DATA_CRLF_NONE },//2G/3G Network Registration Status
	{ "cereg?",           "AT+CEREG?",                  CEREG,     			DATA_CRLF_NONE }, //LTE Network Registration Status
    { "qcfg?",			"AT+QCFG=\"usbnet\"",         default_handler,		DATA_EXIST },
	{ "rwusbnet",		"AT+QCFG=\"usbnet\"",         USBNET,				DATA_EXIST },

#if (USBNET_TYPE == 0)        // RMNET
    { "qcfg",			"AT+QCFG=\"usbnet\",0",		default_handler,		DATA_EXIST },
#elif (USBNET_TYPE == 3)      // RNDIS
    { "qcfg",			"AT+QCFG=\"usbnet\",3",		default_handler,		DATA_EXIST },
#else      // 
    { "qcfg",			"AT+QCFG=\"usbnet\",3",		default_handler,		DATA_EXIST },
#endif

    { "ver",             "AT+QAPVER",                  VERSION,             DATA_EXIST },
    { "info",            "AT+QENG=\"servingcell\"",    DBG,                 DATA_EXIST },
    { "txpower",         "AT+QNWCFG=\"tx_power\"",     TXPOWER,             DATA_EXIST },
	{ "band?",           "AT+QCFG=\"band\"",           default_handler,     DATA_EXIST },
	{ "rwband",          "AT+QCFG=\"band\"",           BAND,                DATA_EXIST },
	{ "band",           "AT+QCFG=\"band\",9d0,10002060085,0",  default_handler,   DATA_EXIST }, //Default: Read from Quectel
	{ "initband",        "AT+QCFG=\"band\",0,0",  default_handler,   DATA_EXIST }, //Default: Read from Quectel
	{ "band1318",        "AT+QCFG=\"band\",0,20005",  default_handler,   DATA_EXIST }, //Bitmap = Band1(2.1G): 0x1 + Band3(1.7G): 0x4 + band18(800M): 0x20000 = 0x20005
	{ "band18",         "AT+QCFG=\"band\",0,20000",  default_handler,   DATA_EXIST }, //Band18
	{ "band3",         "AT+QCFG=\"band\",0,00004",  default_handler,   DATA_EXIST }, //Band3
	{ "band1",          "AT+QCFG=\"band\",0,00001",  default_handler,   DATA_EXIST }, //Band1
	{ "band118",        "AT+QCFG=\"band\",0,20001",  default_handler,   DATA_EXIST }, //Band1 and 18
	{ "band318",        "AT+QCFG=\"band\",0,20004",  default_handler,   DATA_EXIST }, //Band3 and 18
	{ "band13",        "AT+QCFG=\"band\",0,00005",  default_handler,   DATA_EXIST }, //Band1 and 3
	{ "qiact?",          "AT+QIACT?",         		   QIACT,               DATA_EXIST }, //read IP address
	{ "cgatt",          "AT+CGATT=1",         		   default_handler,               DATA_EXIST }, //Activates Data and IP address
	{ "qiact",          "AT+QIACT=1",         		   default_handler,               DATA_EXIST }, //Activates Data and IP address
	{ "modemReset",      NULL, 						 handle_reboot,   DATA_NONE }, //Reset Modem
	{ "other",           NULL,         		       default_handler,     	MODEM_ARG }, //Use Atcommand according to the input argument, CLI user: at other ATCommandName
    { NULL,              NULL,                         NULL,                0 }
};

char at_tx_buf[MODEM_CMDLINESIZE];
char at_rx_buf[MODEM_CMDLINESIZE];


// 특정 문자(stop)까지 line 문자열을 읽어 word로 리턴, 
//   line은 특정 문자의 다음 문자를 기준으로 문자열을 line에 리턴 
void getword(char *word, char *line, char stop)
{
    int x = 0, y;

    for(x = 0; ((line[x]) && (line[x] != stop)); x++)
        word[x] = line[x];

    word[x] = '\0';

    if(line[x])
        ++x;

    y = 0;

    while(line[y++] = line[x++]);
}

int parse_simple_data_line(const char *response_buffer, char *output_buffer, size_t output_size) {
    if (response_buffer == NULL || output_buffer == NULL || output_size == 0) {
        return -1;
    }
    memset(output_buffer, 0, output_size);

    char response_copy[1024]; 
    strncpy(response_copy, response_buffer, sizeof(response_copy) - 1);
    response_copy[sizeof(response_copy) - 1] = '\0';

    char *token;
    char *rest = response_copy;

    const char *delimiters = "\r\n";

    token = strtok_r(rest, delimiters, &rest);

    while (token != NULL) {
        if (strlen(token) > 0 && 
            strstr(token, "AT+") == NULL && 
            strcmp(token, "OK") != 0) 
        {
            strncpy(output_buffer, token, output_size - 1);
            output_buffer[output_size - 1] = '\0';
            return 0; 
        }

        token = strtok_r(NULL, delimiters, &rest);
    }

    //fprintf(stderr, "Parser: Could not find a valid data line in the response.\n");
	strncpy(output_buffer, "Null", 4);
    return -1;
}


int parse_data_after_prefix(const char *response_buffer, const char *prefix, char *output_buffer, size_t output_size) {
    if (prefix == NULL || output_buffer == NULL) {
        return -1;
    }

    char full_data_line[256]; // 
    if (parse_simple_data_line(response_buffer, full_data_line, sizeof(full_data_line)) != 0) {
        fprintf(stderr, "Parser: Could not isolate a data line from the response.\n");
        return -1;
    }

    char *value_start = strstr(full_data_line, prefix);
    if (value_start == NULL) {
        fprintf(stderr, "Parser: Prefix '%s' not found in the data line '%s'.\n", prefix, full_data_line);
        return -1;
    }

    value_start += strlen(prefix);

    while (*value_start != '\0' && isspace((unsigned char)*value_start)) {
        value_start++;
    }

    strncpy(output_buffer, value_start, output_size - 1);
    output_buffer[output_size - 1] = '\0'; 

    return 0; 
}


static int handle_reboot(const char *unused_param) {
    return reboot_modem(ttyO4);
}

/*	RDY
*/
static int 
RDY(char *buf)
{
	if(at_verbose >= 2)
		printf("AT:%s\n",buf);	// 

	return 0;
}


void clean_ip(char *ip) {
    // remove "
    if (ip[0] == '"') {
        memmove(ip, ip + 1, strlen(ip));
    }

    // remove at end " or \r or \n)
    size_t len = strlen(ip);
    while (len > 0 && (ip[len - 1] == '"' || ip[len - 1] == '\r' || ip[len - 1] == '\n')) {
        ip[len - 1] = '\0';
        len--;
    }
}


/*	AT
+QIACT: 1,1,1,"215.64.52.28"
*/
static int 
QIACT(char *buf)
{
	char word[128];
	char *returnPtr;
	int i;
	if(at_verbose >= 2)
		printf("QIACT:%s\n",buf);	// 
	
	//if(strstr(buf,"+QIACT:")) // "+QENG:" Checks whether a message exists.
	{
		returnPtr = strstr(buf,"+QIACT:");	//returnPtr : NOCONN~~ , 
		if(returnPtr)	// The value should only be updated when connected to the network.
		{
			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			char *line = strtok(word, "\n");  // 
			if (line != NULL) {
				clean_ip(line);
				uint32_t ip_addr = inet_addr(line);
				memcpy(rpt_ptr->modemLocalIp, &ip_addr, sizeof(ip_addr));
			}
		}else
		{
			rpt_ptr->modemLocalIp[0] = 0;
			rpt_ptr->modemLocalIp[1] = 0;
			rpt_ptr->modemLocalIp[2] = 0;
			rpt_ptr->modemLocalIp[3] = 0;
			rpt_ptr->Reserved_62[0] = 2;
		}
	}
	return 0;
}


/*
at+qcfg="band"
+QCFG: "band",0x9d0,0x10002060085,0x0
OK
*/
static int 
BAND(char *buf)
{
	char word[64];
	char *returnPtr;
	if(at_verbose >= 2)
		printf("BAND:%s\n",buf);	// 

	#if 0
	switch (rpt_ptr->ModemBandSelect)
	{
		
		case 0:
			AtCommand("band1318"); // Set Band Select to 0
			break;
		case 1:
			AtCommand("band18"); // Set Band Select to 1
			break;
		case 2:
			AtCommand("band3"); // Set Band Select to 2
			break;
		case 3:
			AtCommand("band1"); // Set Band Select to 3
			break;
		case 4:
			AtCommand("band118"); // Set Band Select to 4
			break;
		case 5:
			AtCommand("band318"); // Set Band Select to 5
			break;
		case 6:
			AtCommand("band13"); // Set Band Select to 6
			break;    
		default:
			AtCommand("initband"); // Set All Band
			break;
	}
	#else
		setup_modem_band_config(rpt_ptr->ModemBandSelect);
	#endif


//	if(strstr(buf,"+QCFG:")) // "+QCFG:" Checks whether a message exists.
//	{
//		returnPtr = strstr(buf,"band");	//returnPtr : band~~ , 
//		if(returnPtr)	
//		{
//			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
//			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
//			getword(word, returnPtr, ',');		//get Band for LTE
//			if(strcmp(word,"0x0") == 0)
//			{
//				printf("Read Band 1,3,18(No change): %s\n" ,word);
//			}else
//			{
//				printf("Band Mask: %s\n" ,word);
////				printf("Update to Band 1,3,18: AT+QCFG=\"band\",0,0,20005\n");
//				AtCommand("initband");
//			}
//		}
//	}
	return 0;
}


/*	AT
*/
static int 
AT(char *buf)
{
	if(at_verbose >= 2)
		printf("AT:%s\n",buf);	// 

	return 0;
}

/*	ATE1
*/
static int 
ATE1(char *buf)
{
	if(at_verbose >= 2)
		printf("%s\n",buf);	// 

	return 0;
}


/* ATI 
Identification Information

Response
Quectel
<objectID>
Revision: <revision>
OK

<objectID> String type. Identifier of device type.
<revision> String type. Identification text of product software version.

Reponse Time : 300ms

*/
static int 
ATI(char *buf)
{

	if(at_verbose >= 2)
		printf("ATI:%s\n",buf);
	
	return 0;
}

/* GMI
Request Manufacturer Identification

Response
Quectel
OK

Reponse Time : 300ms

*/
static int 
GMI(char *buf)
{

	if(at_verbose >= 2)
		printf("%s\n",buf);	// 
	if (parse_simple_data_line(buf, rpt_ptr->modemMaker, sizeof(rpt_ptr->modemMaker)) == 0) {
        return 0; 
    } else {
        printf("Failed to parse GMI response.\n");
        return -1; 
    }
	return 0;
}


/*	Model Identification

AT+GMM
EC25

OK

Reponse Time : 300ms
*/
static int 
GMM(char *buf)
{
	if(at_verbose >= 2)
		printf("%s\n",buf);	// 

	if (parse_simple_data_line(buf, rpt_ptr->modemType, sizeof(rpt_ptr->modemType)) == 0) {
        return 0; 
    } else {
        printf("Failed to parse GMM response.\n");
        return -1; 
    }

	return 0;
}


/* GMR : Firmware Revision Identification

Response
<revision>
OK

Reponse Time : 300ms

AT+GMR
EC25
EFAR02A09M4G
OK

*/
static int 
GMR(char *buf)
{
	char word[64];


	if(at_verbose >= 2)
		printf("%s\n",buf);	// 

	if (parse_simple_data_line(buf, rpt_ptr->modemVer, sizeof(rpt_ptr->modemVer)) == 0) {
        return 0; 
    } else {
        printf("Failed to parse GMR response.\n");
        return -1; 
    }

//	pnms->modem_ver[1] = ascToHex((u8 *)word);
//	pnms->modem_ver[0] = ascToHex((u8 *)buf);

	return 0;
}


/* GSN: International Mobile Equipment Identity (IMEI) and SN

Response
<IMEI>
OK

Reponse Time : 300ms


*/
static int 
GSN(char *buf)
{
//	struct nms_struct	*pnms;
//	pnms = getNmsDev();    
//
//	strcpy(pnms->imei,buf);

	if(at_verbose >= 2)
		printf("%s\n",buf);
	if (parse_simple_data_line(buf, rpt_ptr->modemImei, sizeof(rpt_ptr->modemImei)) == 0) {
        return 0; 
    } else {
        printf("Failed to parse Imei response.\n");
        return -1; 
    }
}


/*
+CPIN: READY

Reponse Time : 300ms

AT+QCCID //Query ICCID of the (U)SIM card.
+QCCID: 89860025128306012474
OK

*/
static int 
CPIN(char *buf)
{

	if(at_verbose >= 2)
		printf("%s\n",buf);	// 데이타가 너무 커서 printf로는 처리 못함
	if (strstr(buf, "READY")) {
        return 0; 
    } else {
        printf("Failed to parse CPIN response.\n");
        return -1; 
    }
}

///*
//모뎀 시리얼 번호
//*/
//int 
//AMTSN(char *buf)
//{
//	int len=0;
//	struct nms_struct	*pnms;
//	pnms = getNmsDev();    
//
//
//	if(strstr(buf, "@AMTSN"))
//		strcpy(pnms->modem_sn, (char *)&buf[strlen("@AMTSN:")]);
//
//	if(at_verbose >= 2)
//		printf("%s\n",pnms->modem_sn);
//
//	return 0;
//}

/* AT+QCCID

Response
+QCCID: <ICCID>
OK

USIM ICCID
*/
static int 
ICCID(char *buf)
{
	char tmp[128];
//	struct nms_struct	*pnms;
//	pnms = getNmsDev();    

	if(at_verbose >= 2)
		printf("%s\n",buf);
	if (parse_data_after_prefix(buf, "+QCCID:", rpt_ptr->usimICCID, sizeof(rpt_ptr->usimICCID)) == 0) {
        return 0; 
    } else {
        printf("Failed to parse usimICCID response.\n");
        return -1; 
    }
//	if(strstr(buf, "@ICCID")) {
//		strncpy(tmp, (char *)&buf[strlen("@ICCID:")],19);	//ICCID 19자리
//	}
//
//	if(at_verbose >= 2)
//		printf("%s\n", tmp);

	return 0;
}


//Remove " and "
void strip_quotes(char *str) {
    if (!str) return;
    size_t len = strlen(str);
    if (len >= 2 && str[0] == '"' && str[len-1] == '"') {
        memmove(str, str + 1, len - 2);
        str[len - 2] = '\0';
    }
}
char *getword_return(char *word, char *line, char stop) {
    int x = 0;

    for (x = 0; line[x] && line[x] != stop; x++) {
        word[x] = line[x];
    }
    word[x] = '\0';

    if (line[x]) {
        x++;
    }

    return &line[x]; 
}

/*
USIM CNUM 번호
[+CNUM: [<alpha>],<number>,<type>]

*/
static int 
CNUM(char *buf)
{
	char phone_number_out[20];
	char word[64];
	char *returnPtr;
	// const char *test = "\n+CNUM: ,\"01238309969\",129\n";
	if(at_verbose >= 2)
		printf("%s\n",buf);
		
    returnPtr = strstr(buf, "+CNUM: ");
    if (returnPtr) {
        returnPtr += strlen("+CNUM: ");
        
        returnPtr = getword_return(word, returnPtr, ',');
        returnPtr = getword_return(phone_number_out, returnPtr, ',');
        
        strip_quotes(phone_number_out);
        strncpy(rpt_ptr->usimNnumber,phone_number_out,sizeof(rpt_ptr->usimNnumber));
    }
	
	return 0;
}

/*
모뎀 DBG
*/

uint32_t encode_plmn(uint16_t mcc12bit, uint8_t mcc8bit) {
    mcc12bit &= 0x0FFF; // 12 bit
    mcc8bit  &= 0xFF;   // 8 bit

    // PLMN = 1 (bit 21) | mcc12bit (bits 20-9) | 0 (bit 8) | mcc8bit (bits 7-0)
    uint32_t plmn = (1 << 21) | (mcc12bit << 9) | (0 << 8) | mcc8bit;

    return plmn;
}


int flagInitDBG = 0;
static int 
DBG(char *buf)
{
	char word[128];
	char word2[32];
	char word3[16];
	char *stop;
	char *returnPtr;
	uint16_t mcc;
	uint8_t mnc;
/* Response

+QENG: "servingcell","NOCONN","LTE","FDD", 452, 04, 50EC401, 122, 1700, 3, 5, 5, 32ED, -99, -11, -67, 7, 26                  

Mappting list.
+QENG: "servingcell","NOCONN","LTE","FDD",<mcc>452,<mnc>04,<cellID>50EC401,<pcid>122,<earfcn>1700,<freq_band_ind>3,
		<ul_bandwidth>5,<dl_bandwidth>5,<tac>32ED,<rsrp>-99,<rsrq>-11,<rssi>-67,<sinr>7,<srxlev>26                  

MIB structure
    //Modem
    char plmn[10]; // SIZE (0..10) 
    char eNBID[10];
    char channelInformation[5];
    char pci[5];
    char rsrp[5];
    char rsrq[5];
    char sinr[5];
    char rssi[5];
*/ 
	

	// if(at_verbose >= 2)
	// 	printf("%s\n",buf);

	if(flagInitDBG == 0)
	{
		printf("%s\n",buf);
		flagInitDBG = 1;
	}

	if(strstr(buf,"+QENG:")) // "+QENG:" Checks whether a message exists.
	{
		
		if(strstr(buf,"NOCONN")) { 
			returnPtr = strstr(buf,"NOCONN");	//eturnPtr : CONNECT~~
			rpt_ptr->Reserved_62[0] = 0;
			// returnPtr->"NOCONN","LTE","FDD", 452, 04, 50EC401, 122, 1700, 3, 5, 5, 32ED, -99, -11, -67, 7, 26 
			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			// returnPtr->"LTE","FDD", 452, 04, 50EC401, 122, 1700, 3, 5, 5, 32ED, -99, -11, -67, 7, 26 
			// word->"NOCONN"
			// If you want to use this information, add the code.
	
			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			// returnPtr->"FDD", 452, 04, 50EC401, 122, 1700, 3, 5, 5, 32ED, -99, -11, -67, 7, 26 
			// word->"LTE"
			// Pass
				
			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			// printf("word: %s",word);
			// returnPtr->452, 04, 50EC401, 122, 1700, 3, 5, 5, 32ED, -99, -11, -67, 7, 26 
			// word->"FDD"
			// Pass
			
			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string MNC/MCC
			// returnPtr->04, 50EC401, 122, 1700, 3, 5, 5, 32ED, -99, -11, -67, 7, 26 
			// word->452
			// copy char plmn[10];
			if(strcmp(word,"65535")==0) {
				mcc = 0;
			} else {
				mcc = (uint16_t)atoi(word);
				//printf("mcc:%d\n",mcc);
			}
			
			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			// returnPtr->50EC401, 122, 1700, 3, 5, 5, 32ED, -99, -11, -67, 7, 26 
			// word->04
			// copy  char plmn[10];
			if(strcmp(word,"65535")==0) {
				mnc = 0;
			} else {
				mnc = (uint8_t)atoi(word);
				//printf("mnc:%d\n",mnc);
			}
			// uint32_t plmn = encode_plmn(mcc,mnc);
			//memset(rpt_ptr->Plmn,0,sizeof(rpt_ptr->Plmn));
			snprintf(rpt_ptr->Plmn, sizeof(rpt_ptr->Plmn), "%03d%02d", mcc,mnc);
	
			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			// returnPtr->122, 1700, 3, 5, 5, 32ED, -99, -11, -67, 7, 26 
			// word->50EC401
	    	// copy  char eNBID[10];
			strncpy(rpt_ptr->Neid, word, sizeof(rpt_ptr->Neid) - 1);
	    	rpt_ptr->Neid[sizeof(rpt_ptr->Neid) - 1] = '\0'; 
	
			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			// returnPtr->1700, 3, 5, 5, 32ED, -99, -11, -67, 7, 26 
			// word->122
			// copy  char pci[5];
			rpt_ptr->ModemPCI = (int16_t)atoi(word);
			// printf("rpt_ptr->ModemPCI %d\n",rpt_ptr->ModemPCI);
			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			// returnPtr->3, 5, 5, 32ED, -99, -11, -67, 7, 26 
			// word->1700
			//  copy char channelInformation[5];
			rpt_ptr->ChannelInformation = (int16_t)atoi(word);
	
			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			// returnPtr->5, 5, 32ED, -99, -11, -67, 7, 26 
			// word->3
			// Pass
	
			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			// returnPtr->5, 32ED, -99, -11, -67, 7, 26 
			// word->5
			// Pass
	
			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			// returnPtr->32ED, -99, -11, -67, 7, 26 
			// word->5
			// Pass
	
			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			// returnPtr->-99, -11, -67, 7, 26 
			// word->32ED
			// Pass
	
			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			// returnPtr->-11, -67, 7, 26 
			// word->-99
	   		//  copy char rsrp[5];
			rpt_ptr->ModemRSRP = (int16_t)atoi(word);
	
			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			// returnPtr->-67, 7, 26 
			// word->-11
			//  copy char rsrq[5];
			rpt_ptr->ModemRSRQ = (int16_t)atoi(word);
	
			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			// returnPtr->7, 26 
			// word->-67
			//  copy char rssi[5];
			rpt_ptr->ModemRSSI = (int16_t)atoi(word);
	
			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			// returnPtr->26 
			// word->7
			//  copy char sinr[5];
			rpt_ptr->ModemSINR = (int16_t)atoi(word);
	
		}
		else if(strstr(buf,"CONNECT")) { 
			returnPtr = strstr(buf,"CONNECT");	//eturnPtr : CONNECT~~ 
			rpt_ptr->Reserved_62[0] = 3;

			// returnPtr->"NOCONN","LTE","FDD", 452, 04, 50EC401, 122, 1700, 3, 5, 5, 32ED, -99, -11, -67, 7, 26 
			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			// returnPtr->"LTE","FDD", 452, 04, 50EC401, 122, 1700, 3, 5, 5, 32ED, -99, -11, -67, 7, 26 
			// word->"NOCONN"
			// If you want to use this information, add the code.

			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			// returnPtr->"FDD", 452, 04, 50EC401, 122, 1700, 3, 5, 5, 32ED, -99, -11, -67, 7, 26 
			// word->"LTE"
			// Pass
			
			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			// printf("word: %s",word);
			// returnPtr->452, 04, 50EC401, 122, 1700, 3, 5, 5, 32ED, -99, -11, -67, 7, 26 
			// word->"FDD"
			// Pass
			
			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string MNC/MCC
			// returnPtr->04, 50EC401, 122, 1700, 3, 5, 5, 32ED, -99, -11, -67, 7, 26 
			// word->452
			// copy char plmn[10];
			if(strcmp(word,"65535")==0) {
				mcc = 0;
			} else {
				mcc = (uint16_t)atoi(word);
				//printf("mcc:%d\n",mcc);
			}
			
			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			// returnPtr->50EC401, 122, 1700, 3, 5, 5, 32ED, -99, -11, -67, 7, 26 
			// word->04
			// copy  char plmn[10];
			if(strcmp(word,"65535")==0) {
				mnc = 0;
			} else {
				mnc = (uint8_t)atoi(word);
				//printf("mnc:%d\n",mnc);
			}
			// uint32_t plmn = encode_plmn(mcc,mnc);
			//memset(rpt_ptr->Plmn,0,sizeof(rpt_ptr->Plmn));
			snprintf(rpt_ptr->Plmn, sizeof(rpt_ptr->Plmn), "%03d%02d", mcc,mnc);
	
			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			// returnPtr->122, 1700, 3, 5, 5, 32ED, -99, -11, -67, 7, 26 
			// word->50EC401
    		// copy  char eNBID[10];
			strncpy(rpt_ptr->Neid, word, sizeof(rpt_ptr->Neid) - 1);
    		rpt_ptr->Neid[sizeof(rpt_ptr->Neid) - 1] = '\0'; 

			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			// returnPtr->1700, 3, 5, 5, 32ED, -99, -11, -67, 7, 26 
			// word->122
			// copy  char pci[5];
			rpt_ptr->ModemPCI = (int16_t)atoi(word);
			// printf("rpt_ptr->ModemPCI %d\n",rpt_ptr->ModemPCI);
			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			// returnPtr->3, 5, 5, 32ED, -99, -11, -67, 7, 26 
			// word->1700
			//  copy char channelInformation[5];
			rpt_ptr->ChannelInformation = (int16_t)atoi(word);

			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			// returnPtr->5, 5, 32ED, -99, -11, -67, 7, 26 
			// word->3
			// Pass

			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			// returnPtr->5, 32ED, -99, -11, -67, 7, 26 
			// word->5
			// Pass

			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			// returnPtr->32ED, -99, -11, -67, 7, 26 
			// word->5
			// Pass

			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			// returnPtr->-99, -11, -67, 7, 26 
			// word->32ED
			// Pass

			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			// returnPtr->-11, -67, 7, 26 
			// word->-99
   			//  copy char rsrp[5];
			rpt_ptr->ModemRSRP = (int16_t)atoi(word);

			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			// returnPtr->-67, 7, 26 
			// word->-11
			//  copy char rsrq[5];
			rpt_ptr->ModemRSRQ = (int16_t)atoi(word);

			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			// returnPtr->7, 26 
			// word->-67
			//  copy char rssi[5];
			rpt_ptr->ModemRSSI = (int16_t)atoi(word);

			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			// returnPtr->26 
			// word->7
			//  copy char sinr[5];
			rpt_ptr->ModemSINR = (int16_t)atoi(word);

		}
		else if(strstr(buf,"LIMSRV")) { 
			returnPtr = strstr(buf,"LIMSRV");	//eturnPtr : SEARCH~~ 
			rpt_ptr->Reserved_62[0] = 1;

			// returnPtr->"NOCONN","LTE","FDD", 452, 04, 50EC401, 122, 1700, 3, 5, 5, 32ED, -99, -11, -67, 7, 26 
			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			// returnPtr->"LTE","FDD", 452, 04, 50EC401, 122, 1700, 3, 5, 5, 32ED, -99, -11, -67, 7, 26 
			// word->"NOCONN"
			// If you want to use this information, add the code.

			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			// returnPtr->"FDD", 452, 04, 50EC401, 122, 1700, 3, 5, 5, 32ED, -99, -11, -67, 7, 26 
			// word->"LTE"
			// Pass
			
			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			// printf("word: %s",word);
			// returnPtr->452, 04, 50EC401, 122, 1700, 3, 5, 5, 32ED, -99, -11, -67, 7, 26 
			// word->"FDD"
			// Pass
			
			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			// returnPtr->50EC401, 122, 1700, 3, 5, 5, 32ED, -99, -11, -67, 7, 26 
			// word->04
			// copy  char plmn[10];
			if(strcmp(word,"65535")==0) {
				mcc = 0;
			} else {
				mcc = (uint16_t)atoi(word);
				//printf("mcc:%d\n",mcc);
			}
			
			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			// returnPtr->50EC401, 122, 1700, 3, 5, 5, 32ED, -99, -11, -67, 7, 26 
			// word->04
			// copy  char plmn[10];
			if(strcmp(word,"65535")==0) {
				mnc = 0;
			} else {
				mnc = (uint8_t)atoi(word);
				//printf("mnc:%d\n",mnc);
			}
			// uint32_t plmn = encode_plmn(mcc,mnc);
			//memset(rpt_ptr->Plmn,0,sizeof(rpt_ptr->Plmn));
			snprintf(rpt_ptr->Plmn, sizeof(rpt_ptr->Plmn), "%03d%02d", mcc,mnc);
	
			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			// returnPtr->122, 1700, 3, 5, 5, 32ED, -99, -11, -67, 7, 26 
			// word->50EC401
    		// copy  char eNBID[10];
			strncpy(rpt_ptr->Neid, word, sizeof(rpt_ptr->Neid) - 1);
    		rpt_ptr->Neid[sizeof(rpt_ptr->Neid) - 1] = '\0'; 

			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			// returnPtr->1700, 3, 5, 5, 32ED, -99, -11, -67, 7, 26 
			// word->122
			// copy  char pci[5];
			rpt_ptr->ModemPCI = (int16_t)atoi(word);
			// printf("rpt_ptr->ModemPCI %d\n",rpt_ptr->ModemPCI);
			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			// returnPtr->3, 5, 5, 32ED, -99, -11, -67, 7, 26 
			// word->1700
			//  copy char channelInformation[5];
			rpt_ptr->ChannelInformation = (int16_t)atoi(word);

			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			// returnPtr->5, 5, 32ED, -99, -11, -67, 7, 26 
			// word->3
			// Pass

			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			// returnPtr->5, 32ED, -99, -11, -67, 7, 26 
			// word->5
			// Pass

			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			// returnPtr->32ED, -99, -11, -67, 7, 26 
			// word->5
			// Pass

			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			// returnPtr->-99, -11, -67, 7, 26 
			// word->32ED
			// Pass

			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			// returnPtr->-11, -67, 7, 26 
			// word->-99
   			//  copy char rsrp[5];
			rpt_ptr->ModemRSRP = (int16_t)atoi(word);

			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			// returnPtr->-67, 7, 26 
			// word->-11
			//  copy char rsrq[5];
			rpt_ptr->ModemRSRQ = (int16_t)atoi(word);

			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			// returnPtr->7, 26 
			// word->-67
			//  copy char rssi[5];
			rpt_ptr->ModemRSSI = (int16_t)atoi(word);

			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			// returnPtr->26 
			// word->7
			//  copy char sinr[5];
			rpt_ptr->ModemSINR = (int16_t)atoi(word);

		}
		else if(strstr(buf,"SEARCH")) { 
			rpt_ptr->Reserved_62[0] = 2;
			printf("Network Searching!!\n");			
		}

		//Check the network connection status.
		
	}
	return 0;
}



/*
모뎀 CGDCONT
*/
static int 
CGDCONT(char *buf)
{
	char resCGDCONT[128];
	char expected[128];

	init_apn_flag1 = 0;

	if(at_verbose >= 2)
		printf("%s\n",buf);	// 데이타가 너무 커서 printf로는 처리 못함

	parse_data_after_prefix(buf, "+CGDCONT:", resCGDCONT, sizeof(resCGDCONT));
	printf("Read APN Name: %s\n",resCGDCONT);
	sprintf(expected, "1,\"IPV4V6\",\"%s\",\"0.0.0.0.0.0.0.0.0.0.0.0.0.0.0.0\",0,0,0,0", rpt_ptr->ApnAddress);
	if(strcmp(resCGDCONT,expected) == 0)
	{
		init_apn_flag1 = 0;
		printf("APN Name is same\n");
	} else {
		init_apn_flag1 = 1;
		printf("APN Name is Not same\n");			
	}

//	if (parse_data_after_prefix(buf, "+CGDCONT:", resCGDCONT, sizeof(resCGDCONT)) == 0) {
//		char expected[128];
//    	sprintf(expected, "1,\"IP\",\"%s\",\"0.0.0.0\",0,0,0,0", APN_MODEM);
//
//		if(strcmp(resCGDCONT,expected) == 0)
//		{
//			printf("Read APN (No change): %s\n",resCGDCONT);
//		}else
//		{
//			printf("update APN AT+CGDCONT=1,\"IP\",\"%s\"\n",APN_MODEM);
//			AtCommand("apnip");
//		}
//        return 0; 
//    } else {
//        printf("Failed to parse AT+CGDCONT? response.\n");
//        return -1; 
//    }
	return 0;
}

/*
모뎀 QCPDPP
*/
static int 
QCPDPP(char *buf)
{
	char resQCPDPP[128];
	char expected[128];
	char prefix[] ="$QCPDPP";
	
	char *line;
	char *rest = buf;


	init_apn_flag2 = 0;

	if(at_verbose >= 2)
		printf("%s\n",buf);

    // Loop line by line \r or \n
    while ((line = strtok_r(rest, "\r\n", &rest))) {
        const char *prefix = "$QCPDPP: ";
        if (strncmp(line, prefix, strlen(prefix)) == 0) {
            char *data_ptr = line + strlen(prefix); 
			strncpy(resQCPDPP, data_ptr, sizeof(resQCPDPP) - 1);
			resQCPDPP[sizeof(resQCPDPP) - 1] = '\0'; 
			break;

		}
	}

	printf("Read APN ID:%s\n",resQCPDPP);
	sprintf(expected, "1,2,\"%s\"", rpt_ptr->ApnId_New);
	if(strcmp(resQCPDPP,expected) == 0)
	{
		init_apn_flag2 = 0;
		printf("APN ID is same\n");
	} else {
		init_apn_flag2 = 1;
		printf("APN ID is Not same\n");			
	}

//	if(strcmp(resQCPDPP,rpt_ptr->ApnId_New) == 0)
//	{
//		printf("Read APN ID & PW (No change): %s\n",resQCPDPP);
//	}

//	if(strcmp(resQCPDPP,expected) == 0)
//	{
//		printf("Read APN ID & PW (No change): %s\n",resQCPDPP);
//	}else
//	{
//		if(ID_PASSWORD_MODEM != "")
//		{
//			//printf("update APN ID & PW: AT$QCPDPP=1,1,\"%s\",\"%s\" \n",ID_USERNAME_MODEM,ID_PASSWORD_MODEM);
//			printf("update APN ID & PW: AT$QCPDPP=1,2,\"%s\",\"%s\" \n",ID_PASSWORD_MODEM,ID_USERNAME_MODEM);
//			AtCommand("apnid");
//		}else
//		{
//			printf("reset APN ID\n");
//			AtCommand("apnidreset");
//		}
//	}
	return 0;
}

/*

*/
static int 
VERSION(char *buf)
{
	if(at_verbose >= 2)
		printf("%s\n",buf);
	if (parse_data_after_prefix(buf, "+QAPVER:", rpt_ptr->modemVer_1, sizeof(rpt_ptr->modemVer_1)) == 0) {
        return 0; 
    } else {
        printf("Failed to parse usimICCID response.\n");
        return -1; 
    }
	return 0;
}

/*

*/
static int 
TXPOWER(char *buf)
{
	char word[128];
	char *returnPtr;

	if(at_verbose >= 4) {
		//printf("TP1\n");
		printf("%s\n",buf);
	}

	returnPtr = strstr(buf,"\"tx_power\",");	// +QNWCFG: "tx_power",0
	if(returnPtr)	// The value should only be updated when connected to the network.
	{
	
		getword(word, returnPtr, ',');
		getword(word, returnPtr, '\r');
		rpt_ptr->TxPower = (int16_t)atoi(word);
//		printf("%s[%d]\n",word,rpt_ptr->TxPower);
//		printf("END\n");
	}

	
	return 0;
}

/*

*/
static int 
CEREG(char *buf)
{
	// if(at_verbose >= 2)
	// 	printf("%s\n",buf);

	if (strstr(buf, "+CEREG: 0,1") || strstr(buf, "+CEREG: 0,5") || 
        strstr(buf, "+CEREG: 1,1") || strstr(buf, "+CEREG: 1,5")) {
		// printf("no alarm\n");
        is_modem_registered = 1; // (No Alarm)
    } else {
        is_modem_registered = 0; // (Modem Alarm)
		// printf("alarm\n");
    }
    return 0;
}
/*

*/
static int 
USBNET(char *buf)
{
	int i, res = 0, cnt = 0;
	if(at_verbose >= 2)
		printf("%s\n",buf);
	/*check value*/
	char usbNetValue[20];
	if (parse_data_after_prefix(buf, "+QCFG:", usbNetValue, sizeof(usbNetValue)) == 0) {

#if (USBNET_TYPE == 0)        // RMNET
	if(strcmp(usbNetValue,"\"usbnet\",0") == 0) {
#elif (USBNET_TYPE == 3)      // RNDIS
	if(strcmp(usbNetValue,"\"usbnet\",3") == 0) {
#else      // 
	if(strcmp(usbNetValue,"\"usbnet\",3") == 0) {
#endif
			printf("Read USBNET: %s\n",usbNetValue);
		}else
		{
#if (USBNET_TYPE == 0)        // RMNET
			printf("update USBNET AT+QCFG=\"usbnet\",0\n");
#elif (USBNET_TYPE == 3)      // RNDIS
			printf("update USBNET AT+QCFG=\"usbnet\",3\n");
#else      // 
			printf("update USBNET AT+QCFG=\"usbnet\",3\n");
#endif

			AtCommand("qcfg");
			sleep(1);
			AtCommand("modemReset");
			sleep(15);
			for( i = 0; i < 20; i++) {
               res = AtCommand("at");
               if(res > 0)
               {	cnt = cnt + 1;
					sleep(1);
					if(cnt == 2) //Cnt ==2 because first time is return from ModemReset command 
					{
						printf("\n--> [MODEM REBOOT] SUCCESSFULL!\n");
						break;
					}
               }
			   sleep(1);
            }
		}
        return 0; 
    } else {
        printf("Failed to parse AT+QCFG? response.\n");
        return -1; 
    }
	return 0;
}

char *AtCmdHelp[] = {
    "At",
//	"-[c:] -[v:] -[p:]",
    "",
    "Options:",
	"-c channel  specifiy fa 1 ~ 4",
	"-v value    specifiy value",
	"-p path     fwd or rvs path",
	"",
	"Operations:",
	"dev, on, off, fa, coe, atn, alc, info, reg",
	"",
	"NOTE: none",
    0
};



// Function to send AT command and receive response
// Returns number of bytes read, -1 on error, -2 on command timeout
#define COMMAND_TIMEOUT_SECONDS 5         // Maximum wait time for a command (seconds)
int send_at_command(int fd , const char *command, char *response_buffer) {
    // Clear response buffer
	int buffer_size = sizeof(at_rx_buf);
    memset(response_buffer, 0, buffer_size);

    // Build command with '\r' (carriage return) termination
    char full_command[256];
    snprintf(full_command, sizeof(full_command), "%s\r\n", command);

    // printf("Sending: %s\n", command); // Print original command for easier tracking

    // Send command
    int len_written = write(fd, full_command, strlen(full_command));
    if (len_written != strlen(full_command)) {
        perror("Error writing to serial port");
        return -1;
    }

    tcdrain(fd); // Wait until all output has been transmitted

    // Read response
    int total_bytes_read = 0;
    char read_char;
    time_t command_start_time = time(NULL); // Time when waiting for response started
	// printf("buffer_size %d\n",buffer_size);
    while (total_bytes_read < buffer_size - 1) {
        // Check global timeout for the command
        if (difftime(time(NULL), command_start_time) > COMMAND_TIMEOUT_SECONDS) {
            fprintf(stderr, "Timeout waiting for response to command: %s\n", command);
            response_buffer[total_bytes_read] = '\0'; // Terminate the string with what has been read
            return -2; // Timeout error code
        }
        int n_read = read(fd, &read_char, sizeof(char)); // Read one byte at a time
		// getTtyO4char
		if(n_read<0) {
			printf("ttyO4 read err:%d\n",n_read);
			return -1;        
		}
		

		// printf("%c_%x|",read_char,read_char);
		//   printf("%c",read_char);
        if (n_read > 0) { // Successfully read 1 byte
            response_buffer[total_bytes_read++] = read_char;
            response_buffer[total_bytes_read] = '\0'; // Always keep the string null-terminated

            // Check for standard AT response termination strings
            // Modem usually returns "\r\nOK\r\n" or "\r\nERROR\r\n"
            // Searching for "OK\r\n" or "ERROR\r\n" is often suffici ent.
            if (strstr(response_buffer, "OK") != NULL || strstr(response_buffer, "CONNECT") != NULL) // For commands like ATD
			{
				break; // Found a common termination string
			}
            else if(strstr(response_buffer, "ERROR") != NULL ||strstr(response_buffer, "NO CARRIER") != NULL )
			{
				return -1;
			}
        } else if (n_read == 0) {
            continue;
        } else { // n_read < 0 (error)
            perror("Error reading from serial port");
            return -1;
        }
    }

    if (total_bytes_read >= buffer_size - 1) {
        fprintf(stderr, "Warning: Response buffer full. Response may be truncated.\n");
    }

    // Optional: Trim trailing \r, \n characters for cleaner display
    // while (total_bytes_read > 0 &&
    //        (response_buffer[total_bytes_read-1] == '\n' || response_buffer[total_bytes_read-1] == '\r')) {
    //     response_buffer[--total_bytes_read] = '\0';
    // }
	// printf("total_bytes_read %d\n",total_bytes_read);
    return total_bytes_read;
}



// AtCmd function using a dispatch table
int AtCmd(int argc, char *argv[]) {
    char *arg1; // User command argument
    char *arg2; // Second argument, currently unused in this logic
    int opt;    // Option character from getopt
    int res = 0; // Result from command execution
	int i;
	optind = 1;
    if (argc < 2) {
        printf("No command specified. Use 'help' for options.\n");
        return -1;
    }

    // This section for getopt can be kept if you still need flags like -v, -f, -r
    while((opt = getopt(argc, argv, "v:fr")) != -1) {
        switch (opt) {
            // Handle your command-line flags here if needed
            default:
                // Do nothing or print an error message
                break;
        }
    }
    
    // Get the user command name (which comes after any options)
    if (optind >= argc) {
        printf("Error: No command found after options.\n");
        return -1;
    }
    arg1 = argv[optind];
    arg2 = argv[optind + 1]; // Use this if a command needs a second argument

    // 1. Find the command in the lookup table
    const AtCommandMapping *command_entry = NULL;
    for (i = 0; at_command_table[i].user_command != NULL; ++i) {
        if (strcmp(arg1, at_command_table[i].user_command) == 0) {
            command_entry = &at_command_table[i];
            break; // Command found, exit loop
        }
    }

    if (command_entry == NULL) {
        printf("Error: Command '%s' not recognized.\n", arg1);
        return -1;
    }

    // 2. Process the command based on its type
    // printf("\nExecuting command: %s\n", command_entry->user_command);
	
	if(command_entry->type == MODEM_ARG)
	{
		memset(at_rx_buf, 0, sizeof(at_rx_buf));
		
		// Simply copy the AT command string and send it
		sprintf(at_tx_buf, "%s",arg2);
		// printf("send_at_command %s\n",at_tx_buf);
		res = send_at_command(ttyO4, at_tx_buf, at_rx_buf);
	}
	else if(command_entry->type == DATA_NONE)
	{
		//reboot_modem_and_wait(ttyO4,25);
	}
	else
    {
		memset(at_rx_buf, 0, sizeof(at_rx_buf));
		// Simply copy the AT command string and send it
		sprintf(at_tx_buf, "%s", command_entry->at_command_str);
		// printf("send_at_command %s\n",at_tx_buf);
		res = send_at_command(ttyO4, at_tx_buf, at_rx_buf);
    }
	

    // 3. Process and parse the response
    if (res >= 0) {
        // printf("Raw Response:\n%s\n", at_rx_buf);
        // Call the parser if one is defined and the command is not complex
        // (because complex handlers manage their own responses).
        if (command_entry->handler != NULL) {
            // printf("--- Parsing Result ---\n");
            // Call the handler defined in the table
            command_entry->handler(at_rx_buf);
        } 
    } else {
        printf("Error: Command %s failed or no response received (code: %d).\n", at_tx_buf, res);
    }

    return res;
}

int AtCommand(const char *command_name) {

    char *simulated_argv[] = {
        " ",           // Space
        (char *)command_name,   // command Name 
        NULL                    // NULL
    };

	memset(at_tx_buf, 0, sizeof(at_tx_buf));

    if (command_name == NULL || *command_name == '\0') {
        fprintf(stderr, "Error: Command name cannot be null or empty.\n");
        return -1;
    }
    return AtCmd(2, simulated_argv);
}

void setCGDCONT() {
	int res;

	memset(at_tx_buf, 0, sizeof(at_tx_buf));
	sprintf(at_tx_buf, "AT+CGDCONT=1,\"IPV4V6\",\"%s\"", rpt_ptr->ApnAddress);
	res = send_at_command(ttyO4, at_tx_buf, at_rx_buf);
	printf("Set APN Name: %s \nRespond: %s\n",rpt_ptr->ApnAddress,at_rx_buf);
}

void setQCPDPP() {
	int res;

	memset(at_tx_buf, 0, sizeof(at_tx_buf));
	sprintf(at_tx_buf, "AT$QCPDPP=1,2,\"%s\",\"%s\"", rpt_ptr->ApnPassword, rpt_ptr->ApnId_New);
	res = send_at_command(ttyO4, at_tx_buf, at_rx_buf);
	printf("Set APN ID/PW: %s APN PW: %s\nRespond: %s\n",rpt_ptr->ApnId_New,rpt_ptr->ApnPassword,at_rx_buf);
}

void setCGATT() {
	int res;

	memset(at_tx_buf, 0, sizeof(at_tx_buf));
	sprintf(at_tx_buf, "AT+CGATT=1");
	res = send_at_command(ttyO4, at_tx_buf, at_rx_buf);
	printf("Respond: %s[%d]\n\n",at_rx_buf,res);
}

void getCGATT() {
	int res;

	memset(at_tx_buf, 0, sizeof(at_tx_buf));
	sprintf(at_tx_buf, "AT+CGATT?");
	res = send_at_command(ttyO4, at_tx_buf, at_rx_buf);
	printf("Respond: %s[%d]\n\n",at_rx_buf,res);
}

void setQIACT() {
	int res;

	memset(at_tx_buf, 0, sizeof(at_tx_buf));
	sprintf(at_tx_buf, "AT+QIACT=1");
	res = send_at_command(ttyO4, at_tx_buf, at_rx_buf);
	printf("Respond: %s[%d]\n\n",at_rx_buf,res);
}

void getCREG() {
	int res;

	memset(at_tx_buf, 0, sizeof(at_tx_buf));
	sprintf(at_tx_buf, "AT+CREG?");
	res = send_at_command(ttyO4, at_tx_buf, at_rx_buf);
	printf("Respond: %s[11:%d]\n\n",at_rx_buf,res);
}

void updateAPN() {
	int res;
	
	//read current APN IP
	res = send_at_command(ttyO4, "AT+CGDCONT?", at_rx_buf);
	printf("Read APN IP %s\n",at_rx_buf);
	//Check APN IP
	if (strstr(at_rx_buf, rpt_ptr->ApnAddress) == NULL)
	{
		//update APN IP
		sprintf(at_tx_buf, "AT+CGDCONT=1,\"IPV4V6\",\"%s\"", rpt_ptr->ApnAddress);
		res = send_at_command(ttyO4, at_tx_buf, at_rx_buf);
		printf("\nUpdated APN IP: %s \nRespond: %s\n",rpt_ptr->ApnAddress,at_rx_buf);

		//update APN Usename and password
		//sprintf(at_tx_buf, "AT$QCPDPP=1,1,\"%s\",\"%s\"", rpt_ptr->ApnId_New,rpt_ptr->ApnPassword);
		sprintf(at_tx_buf, "AT$QCPDPP=1,2,\"%s\",\"%s\"", rpt_ptr->ApnPassword, rpt_ptr->ApnId_New);
		res = send_at_command(ttyO4, at_tx_buf, at_rx_buf);
		printf("Updated APN User: %s APN PW: %s\nRespond: %s\n",rpt_ptr->ApnId_New,rpt_ptr->ApnPassword,at_rx_buf);
		//save
		strcpy(at_tx_buf, "AT&W0");
		res = send_at_command(ttyO4, at_tx_buf, at_rx_buf);
	}else
	{
		//Read APN PW
		
		res = send_at_command(ttyO4, "AT$QCPDPP?", at_rx_buf);
		printf("Read APN ID/PW: %s\n",at_rx_buf);
		if (strstr(at_rx_buf, rpt_ptr->ApnPassword) == NULL)
		{
			//update APN IP
			sprintf(at_tx_buf, "AT+CGDCONT=1,\"IPV4V6\",\"%s\"", rpt_ptr->ApnAddress);
			res = send_at_command(ttyO4, at_tx_buf, at_rx_buf);
			printf("\nUpdated APN IP: %s \nRespond: %s\n",rpt_ptr->ApnAddress,at_rx_buf);

			//update APN Usename and password
			//sprintf(at_tx_buf, "AT$QCPDPP=1,1,\"%s\",\"%s\"", rpt_ptr->ApnId_New,rpt_ptr->ApnPassword);
			sprintf(at_tx_buf, "AT$QCPDPP=1,2,\"%s\",\"%s\"", rpt_ptr->ApnPassword, rpt_ptr->ApnId_New);
			res = send_at_command(ttyO4, at_tx_buf, at_rx_buf);
			printf("Updated APN User: %s APN PW: %s\nRespond: %s\n",rpt_ptr->ApnId_New,rpt_ptr->ApnPassword,at_rx_buf);
			//save
			strcpy(at_tx_buf, "AT&W0");
			res = send_at_command(ttyO4, at_tx_buf, at_rx_buf);
		}
		//Check APN PW
	}
}


void getVer() {
	int res;

	memset(at_tx_buf, 0, sizeof(at_tx_buf));
	sprintf(at_tx_buf, "AT+QAPVER");
	res = send_at_command(ttyO4, at_tx_buf, at_rx_buf);
//	printf("Respond: %s[11:%d]\n\n",at_rx_buf,res);

	parse_data_after_prefix(at_rx_buf, "+QAPVER:", rpt_ptr->modemVer_1, sizeof(rpt_ptr->modemVer_1));

//	if (parse_data_after_prefix(at_rx_buf, "+QAPVER:", rpt_ptr->modemVer, sizeof(rpt_ptr->modemVer)) == 0) {
//		return 0; 
//	} else {
//		printf("Failed to parse usimICCID response.\n");
//		return -1; 
//	}
	
//	printf("modemVer: %s\n\n",rpt_ptr->modemVer);
}



int getCurrentBandIndex()
{
	int res;
	char *returnPtr;
	char word[64];
	//read current APN IP
	res = send_at_command(ttyO4, "AT+QCFG=\"band\"", at_rx_buf);
	if(strstr(at_rx_buf,"+QCFG:")) // "+QCFG:" Checks whether a message exists.
	{
		returnPtr = strstr(at_rx_buf,"band");	//returnPtr : band~~ , 
		if(returnPtr)	
		{
			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			getword(word, returnPtr, ',');		//returnPtr  : ',' Return the string after ,   word : ',' Return the preceding string
			getword(word, returnPtr, ',');		//get Band for LTE
			printf("Current Band: %s\n",word);
			if(strcmp(word,"0x20005") == 0){
				return 0;
			}
			if(strcmp(word,"0x20000") == 0){
				return 1;
			}
			if(strcmp(word,"0x20001") == 0){
				return 4;
			}
			if(strcmp(word,"0x20004") == 0){
				return 5;
			}
			if(strcmp(word,"0x4") == 0){
				return 2;
			}
			if(strcmp(word,"0x1") == 0){
				return 3;
			}
			if(strcmp(word,"0x5") == 0){
				return 6;
			}
			return 0;
		}
	}

}
/*
Quectel: for Reboot commmand Maximum Response Time 15 s
*/
int reboot_modem(int fd) {
    printf("--> [MODEM REBOOT] Sending reboot command AT+CFUN=1,1...\n");

    const char *reboot_cmd = "AT+CFUN=1,1\r\n";
    if (write(fd, reboot_cmd, strlen(reboot_cmd)) != strlen(reboot_cmd)) {
        perror("Failed to write reboot command");
        return -1;
    }
    tcdrain(fd);
    //printf("--> [MODEM REBOOT] Command sent. Waiting for modem to become responsive...\n");
}

//===============================new feature for priority band==========================================//
extern void restartQcmModem();
// Configuration in order: 800M (Priority 1) -> 2.1G (Priority 2) -> 1.7G (Priority 3)
const char* config_0_bands[] = {"band18", "band1", "band3"}; //  800M+2G+1.7G 
const char* config_4_bands[] = {"band18", "band1"};           // 800M & 2.1G       
const char* config_5_bands[] = {"band18", "band3"};         // 800M & 1.7G
const char* config_6_bands[] = {"band1", "band3"};          // 2.1G  & 1.7G 

// Case(Single Band)
const char* config_1_bands[] = {"band18"}; // 800M
const char* config_2_bands[] = {"band3"};  // 1.7G
const char* config_3_bands[] = {"band1"};  // 2.1G

//
typedef struct {
    const char** bands;    
    int num_bands;         
    int current_idx;       
    uint32_t start_time;   
    int is_active; 
	int flag_change_band;        
} BandScanningState;

extern BandScanningState gScanner;

BandScanningState gScanner = {NULL, 0, 0, 0, 0};

uint32_t get_tick_count(void) {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    // Convert to minute seconds
    return (uint32_t)((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}

void setup_modem_band_config(int select_mode) {
    switch (select_mode) {
        case 0: gScanner.bands = config_0_bands; gScanner.num_bands = 3; break;
        case 1: gScanner.bands = config_1_bands; gScanner.num_bands = 1; break;
        case 2: gScanner.bands = config_2_bands; gScanner.num_bands = 1; break;
        case 3: gScanner.bands = config_3_bands; gScanner.num_bands = 1; break;
        case 4: gScanner.bands = config_4_bands; gScanner.num_bands = 2; break;
        case 5: gScanner.bands = config_5_bands; gScanner.num_bands = 2; break;
        case 6: gScanner.bands = config_6_bands; gScanner.num_bands = 2; break;
        default: 
            gScanner.is_active = 0; 
            AtCommand("initband"); 
            return;
    }
    gScanner.current_idx = 0;
    gScanner.is_active = 1;
    gScanner.start_time = get_tick_count(); // init start time
	gScanner.flag_change_band = 1;

    // apply new band
    apply_band_only(gScanner.bands[gScanner.current_idx]);
	restartQcmModem();
	AtCommand("qiact");
	sleep(3);
	AtCommand("qiact?");
}

void apply_band_only(const char* cmd) {
    if (cmd == NULL) return;
    printf(">>> Setting Band: %s (Priority %d)\n", cmd, gScanner.current_idx + 1);
    AtCommand(cmd); // send at command to set band
}

extern   initBandFlag ;
void apply_band_and_reset() {
    if(!gScanner.is_active) return;
	
	initBandFlag = 0;
	milliseconds_sleep(5);
    const char* cmd = gScanner.bands[gScanner.current_idx];
    printf(">>> Switching to Band: %s (Priority %d)\n", cmd, gScanner.current_idx + 1);
    AtCommand(cmd);         // send at command to set band
    handle_reboot(NULL);    // Reset modem 
	printf("Waiting 20s for modem reboot...\n");
    sleep(20); //Sleep waiting for Reset modem 
	restartQcmModem();
	AtCommand("qiact");
	sleep(3);
	AtCommand("qiact?");
	
	
	initBandFlag = 1;
    gScanner.start_time = get_tick_count(); // Reset start time
}

void monitor_band_scanning() {
    if (!gScanner.is_active) return;

    // is_modem_registered update real time in CEREG handler
	uint32_t now = get_tick_count();

	// Process when No Alarm
    if (is_modem_registered) {
        // reset start time
		gScanner.start_time = now;
		if(gScanner.flag_change_band == 1) // to print one times when modem registration is successful
		{
			gScanner.flag_change_band = 0;
			printf(">>> Modem registered successfully on Band: %s\n", gScanner.bands[gScanner.current_idx]);
		}
        return;
    }

	// Process when have Alarm
    // If don't have an modem connection, check if more than 180 seconds have passed.
	// printf("now %d_%d_%d\n",now,gScanner.start_time,now - gScanner.start_time);
    if (now - gScanner.start_time > 180000) {
        printf("!!! Timeout 180s on current band. Trying next band...\n");
        
        //Move to the next band on the priority list.
        gScanner.current_idx = (gScanner.current_idx + 1) % gScanner.num_bands;
        gScanner.flag_change_band = 1;
        apply_band_and_reset();
    }
}


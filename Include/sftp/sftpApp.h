////////// DownLoad Results //////////////////////////////
#define DOWNLOAD_SUCCESS 	0x00000000
#define DOWNLOAD_START   	0x0000FFFF
#define CRC_ERROR    	    0x00000001
#define NO_ACCESS_SERVER   	0x00000002
#define DIFF_FILE_COMPANY   0x00000004
#define FLASH_UPDATE_ERROR  0x00000008
#define COMMAND_ERROR       0x00000010
#define FILE_PATH_ERROR     0x00000020
#define FILE_NAME_ERROR     0x00000040

#define FW_DOWNLOAD     1
#define FPGA_DOWNLOAD   2
#define WEB_DOWNLOAD    3
#define ALL_DOWNLOAD    4

int sftp_app(void);

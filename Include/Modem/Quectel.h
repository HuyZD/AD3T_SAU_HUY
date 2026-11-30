
/* Command table structure used by the monitor:                                
 */                                                                            
struct  modemCommand {                                                           
    char    *name;          /* Name of command seen by user. */                
    int     (*func)();      /* Function called when command is invoked. */     
    int     isData;         /* AT commands with data: 1 (data present), 0 (no data) */     
};   

#define MODEM_CMDLINESIZE 	1024

#define APN_MODEM  "test.reimons"//"uad5gn.au-net.ne.jp"//"au.au-net.ne.jp" //test: test.reimons , Commerce: reimonskc0 ,, au.au-net.ne.jp //"cmn.mgx"//
#define ID_USERNAME_MODEM "02065249732@test.reimons"//"au@uad5gn.au-net.ne.jp"//"user@au.au-net.ne.jp"  //test: 09012345678@test.reimons , Commerce: 09012345678@reimonskc0 ,, user@au.au-net.ne.jp //"aSR240100007a"  //
#define ID_PASSWORD_MODEM "module"  //rbln  ,,   au //"5gprgst"  //

/* Maximum number of arguments in a command line:                              
 */                                                                            
#define MODEM_ARGCNT      24

#define DATA_NONE			1
#define DATA_EXIST			2
#define DATA_CRLF_NONE		3
#define MODEM_ARG           4

#define at_verbose			3

#define ASCPLUS			0x37
#define NUMPLUS			0x30

#define	AT_ECHO		0
#define	AT_DATA		1 
#define	AT_CRLF		2 
#define	AT_OK 		3 

//void modem_quectel(void);
extern putbytes_modem(char *buf, int cnt);




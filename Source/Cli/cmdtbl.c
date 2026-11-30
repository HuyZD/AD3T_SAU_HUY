/* cmdtbl.c:
 *  This is the command table used by the monitor.
 *
 *  General notice:
 *  This code is part of a boot-monitor package developed as a generic base
 *  platform for embedded system designs.  As such, it is likely to be
 *  distributed to various projects beyond the control of the original
 *  author.  Please notify the author of any enhancements made or bugs found
 *  so that all may benert from the changes.  In addition, notification back
 *  to the author will allow the new user to pick up changes that may have
 *  been made by other users after this version of the code was distributed.
 *
 *  Note1: the majority of this code was edited with 4-space tabs.
 *  Note2: as more and more contributions are accepted, the term "author"
 *         is becoming a mis-representation of credit.
 *
 *  Original author:    Ed Sutter
 *  Email:              esutter@lucent.com
 *  Phone:              908-582-2351
 */
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>	// 2021-12-02; Added 
#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h> 

#include "config.h"
#include "genlib.h"
#include "cli.h"
#include "lmk.h"

#define ULVLCMD  "ulvl"


extern  char *HelpHelp[];
extern  int Help(int argc,char *argv[]);

extern 	char *RebootHelp[];
extern int Reboot(int argc, char *argv[]);
int lte_rf_status_example();
int lte_device_info_example();

extern 	int Sanity();       
extern 	char *SanityHelp[]; 

extern 	int Exit();
extern 	char *ExitHelp[];

extern 	int Fpga();
extern 	char *FpgaHelp[];

extern 	int Eq();
extern 	char *EqHelp[];

extern 	int Att();
extern 	char *AttHelp[];

extern 	int Hpa();
extern 	char *HpaHelp[];

extern 	int Lna();
extern 	char *LnaHelp[];

// extern 	int Rpt();
// extern 	char *RptHelp[];

extern 	int Tbl();
extern 	char *TblHelp[];

extern 	int Lte();
extern 	char *LteHelp[];

extern 	int Led();
extern 	char *LedHelp[];

extern  int Psa();
extern  char *PsaHelp[]; 

extern  int Clk();
extern  char *ClkHelp[]; 

extern  int Fir();
extern  char *FirHelp[];

extern  int Pwm();
extern  char *PwmHelp[];

extern  int Pe();
extern  char *PeHelp[];

// extern  int AtCmd();
// extern  char *AtCmdHelp[]; 

//TODO: adding for PLMN
extern  int Plmn();
extern  char *PlmnHelp[];

//TODO: adding for ICS
int Ics();
char *IcsHelp[];

int MnoPlmn();
char *MnoPlmnHelp[];

int Mno();
char *MnoHelp[];

extern  int PsaReg();
extern  char *PsaRegHelp[];

extern  int Pam();
extern  char *PamHelp[];

extern  char *UartHelp[];
extern  int Uart(int argc, char *argv[]);

extern char *UartPwmHelp[];
int UartPwm(int argc, char *argv[]);

extern  int AFE();
extern  char *AFEHelp[];

struct Command cmdlist[80] = {
	{ "exit",		Exit,		ExitHelp,		0 },
	{ "help",       Help,       HelpHelp,       0 },
	{ "?",          Help,       HelpHelp,       0 },
	{ "reboot",		Reboot,		RebootHelp,		0 },
	{ "sanity", 	Sanity, 	SanityHelp, 	0 },
	{ "fpga",		Fpga,      	FpgaHelp,      	0 },		    
	{ "att",		Att,	  	AttHelp,		0 },
	{ "pe",			Pe,			PeHelp,			0 },
	{ "pwm",		Pwm,		PwmHelp,		0 },
	{ "fir",		Fir,		FirHelp,		0 },
	{ "eq", 		Eq, 		EqHelp, 		0 },
	{ "psa", 		Psa, 		PsaHelp, 		0 },	
	{ "clk", 		Clk, 		ClkHelp, 		0 },	
	{ "led",		Led,		LedHelp,		0 },	
	{ "lte",		Lte,		LteHelp,		0 },	
	// { "rpt",		Rpt,		RptHelp,		0 },	
	{ "plmn",       Plmn,       PlmnHelp,       0 }, 
	{ "tbl",		Tbl,		TblHelp,		0 },
	{ "ics",		Ics,		IcsHelp,		0 },
	{ "mno",		Mno,		MnoHelp,		0 },
    { "mnoplmn",	MnoPlmn,	MnoPlmnHelp,	0 },
    { "psareg",     PsaReg,     PsaRegHelp,        0 },
    { "pam",        Pam,        PamHelp,           0 },
    { "uart",       Uart,       UartHelp,          0 },
    { "uartpwm",	UartPwm,	UartPwmHelp,		0 },
    { "lmk",        LMK,        LMKHelp,        0 },
    { "afe",        AFE,        AFEHelp,        0 },
	{ 0,0,0,0 }
};

char cmdUlvl[1024];

char *RebootHelp[] = {
    "reboot",
    0
};

// char *SftpHelp[] = {
//         "String-typed sfpt parameter",
//         "Argc: No. of parmeter",
//         "Argv1: IP address ",
//         "Argv2: IP ",
//         "Argv3: Password address ",
//         "Argv4: Authentification Option ",
//         " -p    Authenticate via password",
//         " -i    Authenticate via keyboard-interactive",
//         " -k    Authenticate via publickey",
//         0,
// };

int 
Reboot(int argc, char *argv[])
{
//	system ("/sbin/reboot");
	system("reboot -f");

	return (0);
}

char *ExitHelp[] = {
    "reboot",
    0
};

int 
Exit(int argc, char *argv[])
{
	// spi_fpga_close(); //TODO: Haupd

	/* firmware Process exit*/
	execl("/data/kapp/exit_webserver.sh","sh",NULL);

	printf("Exit app\n");
	exit(5);
	
	return (0);
}


int lte_rf_status_example()
{
	int id;
	lte_rf_status_s *ptr;
	
	if ((id = shmget((key_t) SHM_RF_STATUS_KEYID, sizeof(lte_rf_status_s), 0 )) < 0)
	{
	  fprintf(stderr, "%s(%d) shmget error \n", __func__, __LINE__);
	  return 0;
	}
	
	if ((ptr = (void*)shmat(id, (void *)0, 0)) == NULL)
	{
	  fprintf(stderr, "%s(%d) shmat error \n", __func__, __LINE__);
	  return 0;
	}
	
	//fprintf(stdout, "service_status : %s \n", ptr->service_status); //service_status ������
	fprintf(stdout, "band : %s \n", ptr->band);
	fprintf(stdout, "pci : %s \n", ptr->pci);
	fprintf(stdout, "rssi : %s \n", ptr->rssi);
	fprintf(stdout, "rsrp : %s \n", ptr->rsrp);
	fprintf(stdout, "rsrq : %s \n", ptr->rsrq);
	fprintf(stdout, "sinr : %s \n", ptr->sinr);
	fprintf(stdout, "rrc_state : %s \n", ptr->rrc_state);
	fprintf(stdout, "earfcn : %s \n", ptr->earfcn);
	fprintf(stdout, "tx_power : %s \n", ptr->tx_power);
	return 1;
}	

int lte_device_info_example()
{
	int id;
	int offset = sizeof(int) * 4; //�ݵ�� �ʿ���.
	dev_info_s *temp, *ptr;
	
	if ((id = shmget((key_t) SHM_DEVICE_INFO_KEYID, sizeof(dev_info_s), 0 )) < 0)
	{
		return 0;
	}
	
	if ((temp = (void*)shmat(id, (void *)0, 0)) == NULL)
	{
		return 0;
	}
	
	ptr = (dev_info_s *)(temp + offset);
	fprintf(stdout, "my phone number: %s \n", ptr->phone_number);
	fprintf(stdout, "my imei: %s \n", ptr->imei);
	fprintf(stdout, "my device_token: %s \n", ptr->device_token);
	fprintf(stdout, "my service_id: %s \n", ptr->service_id);
	fprintf(stdout, "my iccid: %s \n", ptr->iccid);
	return 1;
}

char *IcsHelp[] = {
    "ICS (Integrated Control System)",
    "",
    "Operations:",
    "mu info",
    "        Display information of all RUs under the MU",
    "",
    "mu -b <1-4> -r <1-4> info",
    "        Display information of the specified RU",
    "",
    "Examples:",
    "ics mu info",
    "ics mu -b 1 -r 1 info",
    "ics mu -b 2 -r 3 info",
    "ics mu -b 4 -r 2 info",
    "",
    "NOTE: none",
    0
};

/******************************************************************************
 * Command : ics
 *
 * Test Commands
 * ---------------------------------------------------------------------------
 * AD3T> ics mu info
 *      Display information of all RUs under the MU.
 *
 * ---------------------------------------------------------------------------
 * AD3T> ics mu -b 1 -r 1 info
 *      Display information of Branch 1, RU1.
 *
 * AD3T> ics mu -b 1 -r 2 info
 *      Display information of Branch 1, RU2.
 *
 * AD3T> ics mu -b 1 -r 3 info
 *      Display information of Branch 1, RU3.
 *
 * AD3T> ics mu -b 1 -r 4 info
 *      Display information of Branch 1, RU4.
 *
 * ---------------------------------------------------------------------------
 * AD3T> ics mu -b 2 -r 1 info
 *      Display information of Branch 2, RU1.
 *
 * AD3T> ics mu -b 2 -r 2 info
 *      Display information of Branch 2, RU2.
 *
 * AD3T> ics mu -b 2 -r 3 info
 *      Display information of Branch 2, RU3.
 *
 * AD3T> ics mu -b 2 -r 4 info
 *      Display information of Branch 2, RU4.
 *
 * ---------------------------------------------------------------------------
 * AD3T> ics mu -b 3 -r 1 info
 *      Display information of Branch 3, RU1.
 *
 * AD3T> ics mu -b 3 -r 2 info
 *      Display information of Branch 3, RU2.
 *
 * AD3T> ics mu -b 3 -r 3 info
 *      Display information of Branch 3, RU3.
 *
 * AD3T> ics mu -b 3 -r 4 info
 *      Display information of Branch 3, RU4.
 *
 * ---------------------------------------------------------------------------
 * AD3T> ics mu -b 4 -r 1 info
 *      Display information of Branch 4, RU1.
 *
 * AD3T> ics mu -b 4 -r 2 info
 *      Display information of Branch 4, RU2.
 *
 * AD3T> ics mu -b 4 -r 3 info
 *      Display information of Branch 4, RU3.
 *
 * AD3T> ics mu -b 4 -r 4 info
 *      Display information of Branch 4, RU4.
 *
 ******************************************************************************/

int Ics(int argc, char *argv[])
{
    char *cmd;
    int branch = -1;
    int ru = -1;
    int opt;

    if (argc < 2)
        return CMD_PARAM_ERROR;

    getoptinit();

    while ((opt = getopt(argc, argv, "b:r:")) != -1)
    {
        switch (opt)
        {
        case 'b':
            branch = atoi(optarg);
            break;

        case 'r':
            ru = atoi(optarg);
            break;

        default:
            return CMD_PARAM_ERROR;
        }
    }

    cmd = argv[optind];

    if (strcmp(cmd, "mu") == 0)
    {
        if ((optind + 1) >= argc)
            return CMD_PARAM_ERROR;

        if (strcmp(argv[optind + 1], "info") == 0)
        {
            if (branch < 0)
            {
                printf("Display all RU information.\n");

                /* TODO
                 * Show all branches and all RUs
                 */
            }
            else
            {
                if ((branch < 1) || (branch > 4))
                {
                    printf("Invalid branch\n");
                    return CMD_FAILURE;
                }

                if ((ru < 1) || (ru > 4))
                {
                    printf("Invalid RU\n");
                    return CMD_FAILURE;
                }

                printf("Display Branch %d RU %d information.\n",
                        branch, ru);

                /* TODO
                 * Show specified RU information
                 */
            }

            return CMD_SUCCESS;
        }
    }

    return CMD_PARAM_ERROR;
}


char *MnoPlmnHelp[] = {
    "LTE/NR PLMN Detector",
    "dev|band|earfcn|fc|reg|init|scan|info|save",
    "",
    "Operations:",
    "dev <0-3>",
    "        Select DAU1~DAU3 or DNR input",
    "",
    "band <0-3>",
    "        Select Band (0:700M 1:800M 2:1.9G 3:2.1G)",
    "",
    "earfcn <value>",
    "        Set EARFCN",
    "",
    "fc <freq>",
    "        Set center frequency",
    "",
    "reg",
    "        Register current decoded MNO",
    "",
    "init",
    "        Decode current frequency",
    "",
    "scan",
    "        Scan all EARFCNs in selected band",
    "",
    "info <0|1|2|3|all>",
    "        Display scanned MNO information",
    "",
    "save",
    "        Save selected PLMN",
    "",
    "Examples:",
    "mno dev 0",
    "mno band 2",
    "mno scan",
    "mno info all",
    "",
    "NOTE: none",
    0
};

/******************************************************************************
 * Command : mnoplmn
 *
 * Test Commands
 * ---------------------------------------------------------------------------
 * AD3T> mno dev 0
 *      Select DAU1
 *
 * AD3T> mno dev 1
 *      Select DAU2
 *
 * AD3T> mno dev 2
 *      Select DAU3
 *
 * AD3T> mno dev 3
 *      Select DNR
 *
 * ---------------------------------------------------------------------------
 * AD3T> mno band 0
 *      Select 700 MHz
 *
 * AD3T> mno band 1
 *      Select 800 MHz
 *
 * AD3T> mno band 2
 *      Select 1.9 GHz
 *
 * AD3T> mno band 3
 *      Select 2.1 GHz
 *
 * ---------------------------------------------------------------------------
 * AD3T> mno earfcn 6300
 *      Set EARFCN
 *
 * ---------------------------------------------------------------------------
 * AD3T> mno fc 2140000000
 *      Set Center Frequency
 *
 * ---------------------------------------------------------------------------
 * AD3T> mno reg
 *      Register decoded MNO
 *
 * ---------------------------------------------------------------------------
 * AD3T> mno init
 *      Decode current EARFCN/Frequency
 *
 * ---------------------------------------------------------------------------
 * AD3T> mno scan
 *      Scan all EARFCNs in current band
 *
 * ---------------------------------------------------------------------------
 * AD3T> mno info 0
 *      Display DAU1 MNO information
 *
 * AD3T> mno info 1
 *      Display DAU2 MNO information
 *
 * AD3T> mno info 2
 *      Display DAU3 MNO information
 *
 * AD3T> mno info 3
 *      Display DNR MNO information
 *
 * AD3T> mno info all
 *      Display all scanned MNO information
 *
 * ---------------------------------------------------------------------------
 * AD3T> mno save
 *      Save current selected PLMN
 *
 ******************************************************************************/

int MnoPlmn(int argc, char *argv[])
{
    if (argc < 2)
        return CMD_PARAM_ERROR;

    if (!strcmp(argv[1], "dev"))
    {
        if (argc != 3)
            return CMD_PARAM_ERROR;

        printf("Select DAU %s\n", argv[2]);

        return CMD_SUCCESS;
    }

    if (!strcmp(argv[1], "band"))
    {
        if (argc != 3)
            return CMD_PARAM_ERROR;

        printf("Select Band %s\n", argv[2]);

        return CMD_SUCCESS;
    }

    if (!strcmp(argv[1], "earfcn"))
    {
        if (argc != 3)
            return CMD_PARAM_ERROR;

        printf("EARFCN = %s\n", argv[2]);

        return CMD_SUCCESS;
    }

    if (!strcmp(argv[1], "fc"))
    {
        if (argc != 3)
            return CMD_PARAM_ERROR;

        printf("Center Frequency = %s\n", argv[2]);

        return CMD_SUCCESS;
    }

    if (!strcmp(argv[1], "reg"))
    {
        printf("Register current MNO\n");
        return CMD_SUCCESS;
    }

    if (!strcmp(argv[1], "init"))
    {
        printf("Start SIB1 decoding\n");
        return CMD_SUCCESS;
    }

    if (!strcmp(argv[1], "scan"))
    {
        printf("Scan all EARFCNs...\n");
        return CMD_SUCCESS;
    }

    if (!strcmp(argv[1], "info"))
    {
        if (argc != 3)
            return CMD_PARAM_ERROR;

        printf("Display MNO information of %s\n", argv[2]);

        return CMD_SUCCESS;
    }

    if (!strcmp(argv[1], "save"))
    {
        printf("Save current PLMN\n");
        return CMD_SUCCESS;
    }

    return CMD_PARAM_ERROR;
}

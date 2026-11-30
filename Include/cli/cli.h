/*===============================================================
 * File: cli.h
 * Author: Hau Pham
 * Date: 2025-01
 * Description: cli header
 *===============================================================
 */
#ifndef _cli_h
#define _cli_h

#ifdef __cplusplus
extern "C"
{
#endif

    struct cliextra
    {
        int (*nextarg)(); /* Function that will print command's next arg. */
    };

    /* Command table structure used by the monitor:
     */
    struct Command
    {
        char *name;            /* Name of command seen by user. */
        int (*func)();         /* Function called when command is invoked. */
        char **helptxt;        /* Help text (see notes below). */
        struct cliextra *clix; /* Pointer to "extras" that may or may not be */
                               /* used by a specific command. */
    };

#ifdef __cplusplus
}
#endif

/* Maximum size of a command line:
 */
#define CMDLINESIZE 128

/* Maximum number of arguments in a command line:
 */
#define ARGCNT 24

/* Definitions for docommand() return values:
 *
 * Note that the CMD_SUCCESS, CMD_FAILURE and CMD_PARAM_ERROR are return
 * values used by the local command code also.  The remaining errors
 * (CMD_LINE_ERROR, CMD_ULVL_DENIED and CMD_NOT_FOUND) are used only by
 # the docommand() function.
 *
 *  CMD_SUCCESS:
 *      Everything worked ok.
 *  CMD_FAILURE:
 *      Command parameters were valid, but command itself failed for some other
 *      reason. The docommand() function does not print a message here, it
 *      is assumed that the error message was printed by the local function.
 *  CMD_PARAM_ERROR:
 *      Command line did not parse properly.  Control was passed to a
 *      local command function, but argument syntax caused it to choke.
 *      In this case docommand() will print out the generic CLI syntax error
 *      message.
 *  CMD_LINE_ERROR:
 *      Command line itself was invalid.  Too many args, invalid shell var
 *      syntax, etc.. Somekind of command line error prior to checking for
 *      the command name-to-function match.
 *  CMD_ULVL_DENIED:
 *      Command's user level is higher than current user level, so access
 *      is denied.
 *  CMD_NOT_FOUND:
 *      Since these same return values are used for each command function
 *      plus the docommand() function, this error indicates that docommand()
 *      could not even find the command in the command table.
 *  CMD_PREFILL:
 *      The final argument of the command line received was '?'.  The
 *      response to this is to ask the specific command for information
 *      about the next argument, so the command responds, the CLI returns
 *      with CMD_PREFILL to tell the getline() function to pre-fill the
 *      new line with the entered string.
 */
#define CMD_SUCCESS 0
#define CMD_FAILURE -1
#define CMD_PARAM_ERROR -2
#define CMD_LINE_ERROR -3
#define CMD_ULVL_DENIED -4
#define CMD_NOT_FOUND -5
#define CMD_PREFILL -6

#define SHM_RF_STATUS_KEYID 0xC350
#define SHM_DEVICE_INFO_KEYID 0x12360
//  cmd : AT COMMAND
//  at_resp : AT COMMAND
#define AT_CMD_MAX_LEN 128
#define MAX_SHELLAT_RESP 1024

typedef unsigned char uint8_t;

typedef struct
{
    char pci[10];
    char rsrq[10];
    char rsrp[10];
    char rssi[10];
} __attribute__((packed)) nbr_s;

typedef struct
{
    nbr_s nbr[8];
} __attribute__((packed)) intra_nbr_s;

typedef struct
{
    char freq[10];
    uint8_t nbr_count;
    nbr_s nbr[8];
} __attribute__((packed)) inter_nbr_s;

// typedef struct {
//	char service_status[10];
//	char band[10];
//	char pci[10];
//	char rssi[10];
//	char rsrp[10];
//	char rsrq[10];
//	char sinr[10];
//	char rrc_state[10];
//	char earfcn[10];
//	char tx_power[10];
// } __attribute__((packed)) lte_rf_status_s;

typedef struct
{
    char current_ind[10];
    char band[10];
    char pci[10];
    char rssi[10];
    char rsrp[10];
    char rsrq[10];
    char sinr[10];
    char rrc_state[10];
    char earfcn[10];
    char tx_power[10];
    uint8_t ira_count;
    uint8_t ier_count;
    intra_nbr_s ira;
    inter_nbr_s ier[2];
} __attribute__((packed)) lte_rf_status_s;

typedef struct
{
    char phone_number[16];
    char imei[20];
    char device_token[32];
    char service_id[32];
    char device_id[32];
    char iccid[32];
    char ota_state[8];
} __attribute((packed)) dev_info_s;

#endif


/*
* Init console 
*/
void init_console(void);

/*
* docommand 
*/
int docommand(char *cmdline, int verbose);


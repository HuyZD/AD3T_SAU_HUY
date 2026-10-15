/*
 * Sample showing how to do SFTP transfers.
 *
 * The sample code has default values for host name, user name, password
 * and path to copy, but you can specify them on the command line like:
 *
 * "sftp 192.168.0.1 user password /tmp/secrets -p|-i|-k"
 */

// #include "libssh2_config.h"
#include <libssh2.h>
#include <libssh2_sftp.h>

#ifdef HAVE_WINSOCK2_H
#include <winsock2.h>
#endif
#ifdef HAVE_SYS_SOCKET_H
#include <sys/socket.h>
#endif
#ifdef HAVE_NETINET_IN_H
#include <netinet/in.h>
#endif
#ifdef HAVE_UNISTD_H
#include <unistd.h>
#endif
#ifdef HAVE_ARPA_INET_H
#include <arpa/inet.h>
#endif
#ifdef HAVE_SYS_TIME_H
#include <sys/time.h>
#endif

#if 0
#define CRC_16_POLYNOMIAL 0x1021
#define CRC_16_SEED 0x0000
#define CRC_16_STEP_SEED (~((unsigned short)CRC_16_SEED))
#define CRC_TAB_SIZE 256
#define SOURCE_ID 0x53      // "S"
#define DESTINATION_ID 0x44 // "D"
#endif

#define FTP_FRAME_SIZE 1024

#include <sys/types.h>
#include <fcntl.h>
#include <errno.h>
#include <stdio.h>
#include <ctype.h>
#include <ctype.h>
#include <netdb.h>     // Added for IPV6
#include <net/if.h>    // Added for IPV6
#include <unistd.h>    // write(), close();
#include <string.h>
#include "kSnmpMain.h" //
#include "sftpApp.h"
#include "repeater.h"

const char *keyfile1 = "/home/root/.ssh/id_rsa.pub";
const char *keyfile2 = "/home/root/.ssh/id_rsa";
const char *dirfirmware = "/firmware/upload/";

const char *SFTP_PORT = "22"; // sftp port no
char *username;
char *password;
char sftppath[50];
unsigned int hostaddr;
char *add = "/";
int downloading, downloadresult;

#if 0
#define CRC_16_POLYNOMIAL 0x1021
#define CRC_16_SEED 0x0000
#define CRC_16_STEP_SEED (~((unsigned short)CRC_16_SEED))
#define CRC_TAB_SIZE 256
#endif

#if 0
static unsigned short CRC_CCITT_TABLE(unsigned short i)
{

    int j;
    unsigned short crc, c;

    crc = 0;
    c = ((unsigned short)i) << 8;

    for (j = 0; j < 8; j++)
    {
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
    for (crc_16 = CRC_16_SEED; len >= 8; len -= 8, buf_ptr++)
    {
        // crc_16 = Crc16_Table[ (crc_16 >> 8) ^ * buf_ptr ] ^ (crc_16 << 8);
        crc_16 = CRC_CCITT_TABLE((crc_16 >> 8) ^ *buf_ptr) ^ (crc_16 << 8);
    }

    if (len != 0)
    {
        data = ((unsigned short)(*buf_ptr)) << (8);
        while (len-- != 0)
        {
            if (((crc_16 ^ data) & ((unsigned short)1 << 15)) != 0)
            {
                crc_16 <<= 1;
                crc_16 ^= CRC_16_POLYNOMIAL;
            }
            else
                crc_16 <<= 1;
            data <<= 1;
        }
    }
    return (crc_16);
}
#endif

void restore_pem_format(const char *input, char *output, size_t max_output_len) {
    const char *header = "-----BEGIN RSA PRIVATE KEY-----";
    const char *footer = "-----END RSA PRIVATE KEY-----";

    const char *begin = strstr(input, header);
    const char *end = strstr(input, footer);
    if (!begin || !end) {
        snprintf(output, max_output_len, "Invalid input (missing header/footer)\n");
        return;
    }

    begin += strlen(header);
    end -= 1; 

    snprintf(output, max_output_len, "%s\n", header);

    int count = 0;
    const char *p;
    for (p = begin; p < input + strlen(input) && p < end; p++) {
        if (*p == ' ' || *p == '\n' || *p == '\r') continue;
        if (*p == '-') break;

        output[strlen(output)] = *p;
        count++;
        if (count % 64 == 0) {
            output[strlen(output)] = '\n';
        }
    }

    if (output[strlen(output)-1] != '\n') {
        output[strlen(output)] = '\n';
    }

    strcat(output, footer);
    strcat(output, "\n");
}


int get_download_info()
{
    int i = 0, fd;
    char restored[2048] = {0};

    strcpy(sftppath, strMibData.fwDownloadFilePath);
    printf("downfile path1: %s\n", strMibData.fwDownloadFilePath);

    while (sftppath[i] != '\0')
    {
        i++;
        if (i > 50)
            break;
    }


    if ((i == 0) || (i > 50)) // file path error;
        return -1;
    // if (sftppath[i - 1] != '/') // file path
    //     strcat(sftppath, add);
    // printf("downfile path2: %s\n", sftppath);

    if (strMibData.fwName1 == '\0') // file name error
        return -2;
    strcat(sftppath, strMibData.fwName1);
    printf("Download File Name: %s\n", sftppath);
    printf("fwDownloadServer IP Address: 0x%x\n", strMibData.fwDownloadServerIPAddress);


    hostaddr = strMibData.fwDownloadServerIPAddress;
    printf("hostadddr Address: %s\n", inet_ntoa(hostaddr));

    username = strMibData.fwDownloadServerUserID;
    password = strMibData.fwDownloadServerPassword;

    restore_pem_format(strMibData.authenticationKey, restored, sizeof(restored));

    /* Store To File System */
	fd = open(keyfile2, O_WRONLY | O_SYNC | O_CREAT, 0600);

	if (0 < fd)
	{
		write(fd, (char *)restored, sizeof(restored));

	}
	else
	{
		printf("Open file fail %s\n", keyfile2);
	}
	close(fd);

    printf("User Name: %s\n", username);
    printf("Password: %s\n", password);
    printf("fwdownfile path: %s\n", strMibData.fwDownloadFilePath);
    return 0;
}

void releasedownload()
{
    // struct repeater_struct	    	*prpt;
	// prpt = getRptDev();

    // prpt->FwDownload = 0; 
    // strMibData.fwDownload = 0;
    // downloading = 0;
}

#if 0
static void kbd_callback(const char *name, int name_len,
                         const char *instruction, int instruction_len,
                         int num_prompts,
                         const LIBSSH2_USERAUTH_KBDINT_PROMPT *prompts,
                         LIBSSH2_USERAUTH_KBDINT_RESPONSE *responses,
                         void **abstract)
{
    int i;
    size_t n;
    char buf[1024];
    (void)abstract;

    fprintf(stderr, "Performing keyboard-interactive authentication.\n");

    fprintf(stderr, "Authentication name: '");
    fwrite(name, 1, name_len, stderr);
    fprintf(stderr, "'\n");

    fprintf(stderr, "Authentication instruction: '");
    fwrite(instruction, 1, instruction_len, stderr);
    fprintf(stderr, "'\n");

    fprintf(stderr, "Number of prompts: %d\n\n", num_prompts);

    for (i = 0; i < num_prompts; i++)
    {
        fprintf(stderr, "Prompt %d from server: '", i);
        fwrite(prompts[i].text, 1, prompts[i].length, stderr);
        fprintf(stderr, "'\n");

        fprintf(stderr, "Please type response: ");
        fgets(buf, sizeof(buf), stdin);
        n = strlen(buf);
        while (n > 0 && strchr("\r\n", buf[n - 1]))
            n--;
        buf[n] = 0;

        responses[i].text = strdup(buf);
        responses[i].length = n;

        fprintf(stderr, "Response %d from user is '", i);
        fwrite(responses[i].text, 1, responses[i].length, stderr);
        fprintf(stderr, "'\n\n");
    }

    fprintf(stderr,
            "Done. Sending keyboard-interactive responses to server now.\n");
}
#endif

int sftp_app(void)
{
    // unsigned long hostaddr;
    int sock, i, auth_pw = 0;
    struct sockaddr_in sin;
    const char *fingerprint;
    char *userauthlist;
    char file_name[50] = {0};
    LIBSSH2_SESSION *session;
    int rc;
    LIBSSH2_SFTP *sftp_session;
    LIBSSH2_SFTP_HANDLE *sftp_handle;
    char *argv[6], argc;
    char *myhost;
    int fp;
    int err;
    int ftp_dn_count = 0;

    argc = 6;
    argv[5] = "-p";

    if (downloading)
    {
        strMibData.fwDownloadResult = 0;
        err = get_download_info();
        if (err == -1)
        {
            strMibData.fwDownloadResult = FILE_PATH_ERROR;
            releasedownload();
            fprintf(stderr, "File path error !\n");
            return -1;
        }
        else if (err == -2)
        {
            strMibData.fwDownloadResult = FILE_NAME_ERROR;
            releasedownload();
            fprintf(stderr, "File Name error !\n");
            return -1;
        }
        else
        {
            downloading = 0;
        }
    }
    else
    {
        releasedownload();
        return -1;
    }
    releasedownload();

    rc = libssh2_init(0);
    if (rc != 0)
    {
        fprintf(stderr, "libssh2 initialization failed (%d)\n", rc);
        releasedownload();
        strMibData.fwDownloadResult = NO_ACCESS_SERVER; // No access to FW Download server
        return -1;
    }

    fprintf(stderr, "Start Socket Connect !\n");

    /*
     * The application code is responsible for creating the socket
     * and establishing the connection
     */
    sock = socket(AF_INET, SOCK_STREAM, 0);

    sin.sin_family = AF_INET;
    sin.sin_port = htons(22);
    sin.sin_addr.s_addr = hostaddr;
    if (connect(sock, (struct sockaddr *)(&sin),
                sizeof(struct sockaddr_in)) != 0)
    {
        releasedownload();
        strMibData.fwDownloadResult = NO_ACCESS_SERVER; // No access to FW Download server
        fprintf(stderr, "failed to connect!\n");
        return -1;
    }

    /* Create a session instance
     */

    fprintf(stderr, "Start SFTP Init !\n");
    session = libssh2_session_init();
    if (!session)
    {
        fprintf(stderr, "Failure to session init: %s\n", session);
        releasedownload();
        strMibData.fwDownloadResult = NO_ACCESS_SERVER; // No access to FW Download server
        return -1;
    }

    /* Since we have set non-blocking, tell libssh2 we are blocking */
    libssh2_session_set_blocking(session, 1);

    /* ... start it up. This will trade welcome banners, exchange keys,
     * and setup crypto, compression, and MAC layers
     */
    rc = libssh2_session_handshake(session, sock);
    if (rc)
    {
        fprintf(stderr, "Failure establishing SSH session: %d\n", rc);
        releasedownload();
        strMibData.fwDownloadResult = NO_ACCESS_SERVER; // No access to FW Download server
        return -1;
    }

    /* At this point we havn't yet authenticated.  The first thing to do
     * is check the hostkey's fingerprint against our known hosts Your app
     * may have it hard coded, may go to a file, may present it to the
     * user, that's your call
     */
    fingerprint = libssh2_hostkey_hash(session, LIBSSH2_HOSTKEY_HASH_SHA1);
    fprintf(stderr, "Fingerprint: ");
    for (i = 0; i < 20; i++)
    {
        fprintf(stderr, "%02X ", (unsigned char)fingerprint[i]);
    }
    fprintf(stderr, "\n");

    /* check what authentication methods are available */
    userauthlist = libssh2_userauth_list(session, username, strlen(username));
    fprintf(stderr, "Authentication methods: %s\n", userauthlist);
# if 0
    if (strstr(userauthlist, "password") != NULL)
    {
        auth_pw |= 1;
    }
    if (strstr(userauthlist, "keyboard-interactive") != NULL)
    {
        auth_pw |= 2;
    }
    if (strstr(userauthlist, "publickey") != NULL)
    {
        auth_pw |= 4;
    }

    /* if we got an 4. argument we set this option if supported */
    if (argc > 5)
    {
        if ((auth_pw & 1) && !strcasecmp(argv[5], "-p"))
        {
            auth_pw = 1;
        }
        if ((auth_pw & 2) && !strcasecmp(argv[5], "-i"))
        {
            auth_pw = 2;
        }
        if ((auth_pw & 4) && !strcasecmp(argv[5], "-k"))
        {
            auth_pw = 4;
        }
    }

    if (auth_pw & 1)
    {
        /* We could authenticate via password */
        if (libssh2_userauth_password(session, username, password))
        {
            fprintf(stderr, "Authentication by password failed.\n");
            downloading = 0;
            strMibData.fwDownload = 0;
            strMibData.fwDownloadResult = NO_ACCESS_SERVER; // No access to FW Download server
            goto shutdown;
        }
    }
    else if (auth_pw & 2)
    {
        /* Or via keyboard-interactive */
        if (libssh2_userauth_keyboard_interactive(session, username,
                                                  &kbd_callback))
        {
            fprintf(stderr,
                    "\tAuthentication by keyboard-interactive failed!\n");
            downloading = 0;
            strMibData.fwDownload = 0;
            strMibData.fwDownloadResult = NO_ACCESS_SERVER; // No access to FW Download server
            goto shutdown;
        }
        else
        {
            fprintf(stderr,
                    "\tAuthentication by keyboard-interactive succeeded.\n");
        }
    }
    else if (auth_pw & 4)
    {
        if (libssh2_userauth_publickey_fromfile_ex(session, username,strlen(username),  NULL,
                                                keyfile2, NULL))                                        
        {
            fprintf(stderr, "\tAuthentication by public key failed!\n");
            downloading = 0;
            strMibData.fwDownload = 0;
            strMibData.fwDownloadResult = NO_ACCESS_SERVER; // No access to FW Download server
            goto shutdown;
        }
        else
        {
            fprintf(stderr, "\tAuthentication by public key succeeded.\n");
        }
    }
    else
    {
        fprintf(stderr, "No supported authentication methods found!\n");
        downloading = 0;
        strMibData.fwDownload = 0;
        strMibData.fwDownloadResult = NO_ACCESS_SERVER; // No access to FW Download server
        goto shutdown;
    }
#endif

    if (libssh2_userauth_publickey_fromfile_ex(session, username,strlen(username),  NULL,
                                            keyfile2, NULL))                                        
    {
        fprintf(stderr, "\tAuthentication by public key failed!\n");
        releasedownload();
        strMibData.fwDownloadResult = NO_ACCESS_SERVER; // No access to FW Download server
        goto shutdown;
    }
    else
    {
        fprintf(stderr, "\tAuthentication by public key succeeded.\n");
    }

    fprintf(stderr, "libssh2_sftp_init()!\n");
    sftp_session = libssh2_sftp_init(session);

    if (!sftp_session)
    {
        fprintf(stderr, "Unable to init SFTP session\n");
        releasedownload();
        strMibData.fwDownloadResult = NO_ACCESS_SERVER; // No access to FW Download server
        goto shutdown;
    }

    fprintf(stderr, "libssh2_sftp_open()!\n");
    /* Request a file via SFTP */
    printf("sftppath %s\n", sftppath);
    sftp_handle =
        libssh2_sftp_open(sftp_session, sftppath, LIBSSH2_FXF_READ, 0);

    if (!sftp_handle)
    {
        fprintf(stderr, "Unable to open file with SFTP: %ld\n",
        libssh2_sftp_last_error(sftp_session));
        releasedownload();
        strMibData.fwDownloadResult = FILE_PATH_ERROR; // File Path Error
        goto shutdown;
    }
    fprintf(stderr, "libssh2_sftp_open() is done, now receive data!\n");
    snprintf(file_name, sizeof(file_name), "%s%s", dirfirmware, strMibData.fwName1);


    fp = open(file_name, O_RDWR | O_CREAT | O_TRUNC, 0770);
    if (fp < 0)
    {
        printf("File open Error !! %d\n", fp);
        releasedownload();
        strMibData.fwDownloadResult = FILE_NAME_ERROR; // File Name Error
        return -1;
    }

    ftp_dn_count = 0;

    do
    {
        char mem[FTP_FRAME_SIZE];

        // loop until we fail //
        printf("libssh2_sftp_read() : [cnt:%d][size:%dbyte]\n", ftp_dn_count, FTP_FRAME_SIZE * ftp_dn_count);
        rc = libssh2_sftp_read(sftp_handle, mem, sizeof(mem));
        if (rc > 0)
        {
            // write(1, mem, rc);
            write(fp, mem, rc);
            ftp_dn_count++;
        }
        else
        {
            break;
        }
    } while (1);

    printf("File name: %s\n", file_name);

    close(fp);
    libssh2_sftp_close(sftp_handle);
    libssh2_sftp_shutdown(sftp_session);
    releasedownload();

    strMibData.fwDownloadResult = DOWNLOAD_SUCCESS; // '0' : SUCCESS
shutdown:
    releasedownload();
    libssh2_session_disconnect(session, "Normal Shutdown");
    libssh2_session_free(session);

#ifdef WIN32
    closesocket(sock);
#else
    close(sock);
#endif
    fprintf(stderr, "all done\n");

    libssh2_exit();

    return 0;
}

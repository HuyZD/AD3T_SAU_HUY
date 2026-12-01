<<<<<<< HEAD
/*===============================================================
 * File: cli.c
 * Author: Hau Pham
 * Date: 2025-01
 * Description: CLI Function
 *===============================================================
 */
/*
*********************************************************************************************************
*	INCLUDE FILES
*********************************************************************************************************
*/
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <math.h>
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>

#include <pthread.h>
#include <stdarg.h>
#include "config.h"
#include "cli.h"


#define PROTO_DEBUG 0

#define ON 1
#define OFF 0
#define CTLC 0x03 /* control-c */
#define SYNC 0x16 /* protocol sync */
#define TTY_DIR "/dev/tty0"
FILE *fp;

/* _getline():
 * Basic line retrieval; but with a few options...
 * This function is accessed through the getline_xx functions
 * below.
 * Args...
 * buf:     pointer to buffer to be used to place the incoming characters.
 * max:     size of the buffer.
 * ledit:   if set, then allow the line-editor to be used if ESC is input.
 * timeout: if set, then after 'timeout' number of seconds waiting, giveup.
 * prefill: if set, prefill the buffer with that string and show the user.
 */
static int _getline(char *buf, int max, int ledit, int timeout, char *prefill)
{
    static unsigned char crlf = 0;
    int tmt, tot, idx;
    char *base;

    tot = idx = 0;
    base = buf;
    max -= 1; /* Make sure there is space for the null terminator. */

    if (prefill)
    {
        strcpy(base, prefill);
        tot = strlen(prefill);
        printf("%s", prefill);
        buf += tot;
        idx = tot;
    }

    for (; idx < max; idx++)
    {
        if (timeout > 0)
        {
            for (tmt = timeout; tmt > 0; tmt--)
            {
                //                if (gotachar())
                //                    break;
            }
            if (tmt == 0)
            {
                *buf = 0;
                return (0);
            }
        }
        scanf("%c", buf);
        fflush(stdin);
        if (!*buf)
        { //||*buf==EOF
            idx--;
            continue;
        }
#if 0
        if ((*buf == 0x1b) && (ledit)) {
            (void)line_edit(base);
            break;
        }
        else
#endif
        {
            if ((*buf == '\r') || (*buf == '\n'))
            {
                if ((crlf) && (*buf != crlf))
                {
                    crlf = 0;
                    continue;
                }
                // puts("\r\n");
                crlf = *buf;
                *buf = 0;
                break;
            }

            if (*buf == '\b')
            {
                if (tot)
                {
                    idx -= 2;
                    buf--;
                    tot--;
                    // puts("\b \b");
                }
            }
            //            else if (*buf == CTLC) {
            //                puts("^C\n");
            //                *base = 0;
            //                return(0);
            //            }
            else
            {
                // putchar(*buf);
                tot++;
                buf++;
            }
            crlf = 0;
        }
    }
    if (idx == max)
    {
        printf("\nInput too long (exceeds %d bytes:%c).\n", max + 1, *buf);

        *buf = 0;
        return (0);
    }
    return (strlen(base));
}

int getline_p(char *buf, int max, int ledit, char *prefill)
{
    return (_getline(buf, max, ledit, 0, prefill));
}


void put_char(char c) {
    ssize_t bytes_written = write(STDOUT_FILENO, &c, 1);
    if (bytes_written != 1) {
        // ���� ó��
        perror("Error writing to stdout");
    }
}

int getch(void)
{
	char c;

	ssize_t bytes_read = read(STDIN_FILENO, &c, 1);
	if (bytes_read == 1) {
		return c;
	} else {
		// ���� �Ǵ� EOF ó��
		return '\0';
	}
}  

int _getbytes(char *buf, int cnt)
{
    int i;
    
    for(i=0;i<cnt;i++) {
    	buf[i] = (char)getch();    	
    }
    return(i);
}

int putchar_gui(int c)
{
//    if (c == '\n')
//        rputchar('\r');
//   rputchar((char)c);
//   return((int)c);
    if (c == '\n')
        put_char('\r');
    put_char((char)c);
    return((int)c);
	
}

int put_gui(const char *s)
{
    while(*s != 0)
		putchar_gui(*s++);
	return (1);
}


/* writeprompt():
 *  Called to print out the monitor prompt.  If the shell variable PROMPT
 *  exists, then use the content of that variable as a prompt; otherwise,
 *  just print uMON>.
 */
void writeprompt(void)
{
    printf("%s", PROMPT);
}

extern char boot_mode;

void uart_init(int mode)
{
	struct termios oldt;
	struct termios newt;
    char *test=0;
    int	i,len;
	
	test = "string ";
	
	tcgetattr(STDIN_FILENO, &oldt); /* store old settings */
	newt = oldt; 					/* copy old settings to new settings */
	
	/* 
		Modem '1' : cli ���
		Modem '0' : GUI ���
	
	c_lflag	: ���� ����ڿ��� �������� �͹̳��� �Ӽ�
		ECHO	:	(Ű���� �Է��� �͹̳ο� �����ִ�) ����
		ICANON	:	����(canonical) �Է� ���μ��� ��忡��, �͹̳� �Է��� ���ٹ���('\n'), EOF, �Ǵ� EOL ���ڵ�� ����Ǵ� �� �������� ó���ȴ�.
		         	�������Է�( noncanonical input ) ���μ��� ��忡��, ���ڵ��� ���ε�� �������� �ʰ�, ERASE �� KILL ���μ����� ������� �ʴ´�.
		ISIG	:	On�̸�, Intr, Quit, SUSP ���� Ư�����ڰ��� �޾Ƶ��δ�.

	c_iflag : �Է°� ���õǾ �͹̳� �Ӽ��� �����ϱ� ���ؼ� ����.
		IXON  : (�帧����) Set �̸�, TTY�� ��� ��⿭���� ����Ʈ���� �帧 ��� Ȱ��ȭ
		IXOFF : (�帧����)  Set�̸�, TTY�� �Է� ��⿭���� ����Ʈ���� �帧 ��� Ȱ��ȭ
		IXANY : (�帧����)  Set �̸�, ��ġ���� TTY�� ������ ��� ���ڴ� �Ͻ� ������ ����� �ٽ� �����մϴ�.
	*/		
//	printf("UART INIT Mode:[%d]\n",mode);
	
	if(mode == 1) {
		newt.c_lflag |= (ISIG | ICANON | ECHO); /* make one change to old settings in new settings */
		newt.c_iflag |= (IXON | IXOFF | IXANY); /* make one change to old settings in new settings */

		newt.c_oflag |= (ONLCR);

		//newt.c_oflag &= ~(NLDLY);
	} else {
		newt.c_lflag &= ~(ICANON | ECHO | ISIG);
		newt.c_iflag &= ~(IXON | IXOFF | IXANY);

		newt.c_oflag &= ~(ONLCR);
	}

	tcsetattr(STDIN_FILENO, TCSANOW, &newt); /*apply the new settings immediatly */
//	printf("%s\n","jimin ");
//	printf("UART INIT Mode TP:[%d]\n",mode);
}

void *CommandLoop(void *arg)
{
    unsigned char cmdline[CMDLINESIZE]={0,};

    // - To switch from LMT mode to CLI mode: enter Ctrl-D
    // - To switch from CLI mode to LMT mode: enter "exit"
    while (1)
    {
		protocol(); 
		if(boot_mode == 1)
		{
			exit(0);
		}
console:

        writeprompt(); /* Issue prompt */

        if (getline_p((char *)cmdline, CMDLINESIZE, 0, 0) == 0)
        {
            goto console;
        }
        
        docommand((char *)cmdline, 0);        
        if (strcmp((char *)cmdline, "exit") == 0)
        {
            printf("Switching to LMT mode ...\n");
			uart_init(1);
			continue;
        }
		else if (strcmp((char *)cmdline, "reset") == 0){			
			exit(0);
		} 

        goto console;
    }
}

void init_console(void)
{
    pthread_t p_thread;
    int thr_id;
    char msg[] = "console thread";
//	uart_init(0); /// 1: console movement 0 : GUI Use  :
	uart_init(1); /// 1: console movement 0 : GUI Use  :

    thr_id = pthread_create(&p_thread, NULL, CommandLoop, (void *)msg);
    if (thr_id < 0)
    {
        printf("pthread create fail!\n");
        exit(0);
    }
    else
    {
        pthread_detach(p_thread);
        printf("Console Task start... [%d]\n", thr_id);
    }
    // console=open(TTY_DIR,O_RDONLY);
    // fp=fopen("TTY_DIR","wt");
    // printf("tty open [%d]\n",console);
}
=======
/*===============================================================
 * File: cli.c
 * Author: Hau Pham
 * Date: 2025-01
 * Description: CLI Function
 *===============================================================
 */
/*
*********************************************************************************************************
*	INCLUDE FILES
*********************************************************************************************************
*/
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <math.h>
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>

#include <pthread.h>
#include <stdarg.h>
#include "config.h"
#include "cli.h"


#define PROTO_DEBUG 0

#define ON 1
#define OFF 0
#define CTLC 0x03 /* control-c */
#define SYNC 0x16 /* protocol sync */
#define TTY_DIR "/dev/tty0"
FILE *fp;

/* _getline():
 * Basic line retrieval; but with a few options...
 * This function is accessed through the getline_xx functions
 * below.
 * Args...
 * buf:     pointer to buffer to be used to place the incoming characters.
 * max:     size of the buffer.
 * ledit:   if set, then allow the line-editor to be used if ESC is input.
 * timeout: if set, then after 'timeout' number of seconds waiting, giveup.
 * prefill: if set, prefill the buffer with that string and show the user.
 */
static int _getline(char *buf, int max, int ledit, int timeout, char *prefill)
{
    static unsigned char crlf = 0;
    int tmt, tot, idx;
    char *base;

    tot = idx = 0;
    base = buf;
    max -= 1; /* Make sure there is space for the null terminator. */

    if (prefill)
    {
        strcpy(base, prefill);
        tot = strlen(prefill);
        printf("%s", prefill);
        buf += tot;
        idx = tot;
    }

    for (; idx < max; idx++)
    {
        if (timeout > 0)
        {
            for (tmt = timeout; tmt > 0; tmt--)
            {
                //                if (gotachar())
                //                    break;
            }
            if (tmt == 0)
            {
                *buf = 0;
                return (0);
            }
        }
        scanf("%c", buf);
        fflush(stdin);
        if (!*buf)
        { //||*buf==EOF
            idx--;
            continue;
        }
#if 0
        if ((*buf == 0x1b) && (ledit)) {
            (void)line_edit(base);
            break;
        }
        else
#endif
        {
            if ((*buf == '\r') || (*buf == '\n'))
            {
                if ((crlf) && (*buf != crlf))
                {
                    crlf = 0;
                    continue;
                }
                // puts("\r\n");
                crlf = *buf;
                *buf = 0;
                break;
            }

            if (*buf == '\b')
            {
                if (tot)
                {
                    idx -= 2;
                    buf--;
                    tot--;
                    // puts("\b \b");
                }
            }
            //            else if (*buf == CTLC) {
            //                puts("^C\n");
            //                *base = 0;
            //                return(0);
            //            }
            else
            {
                // putchar(*buf);
                tot++;
                buf++;
            }
            crlf = 0;
        }
    }
    if (idx == max)
    {
        printf("\nInput too long (exceeds %d bytes:%c).\n", max + 1, *buf);

        *buf = 0;
        return (0);
    }
    return (strlen(base));
}

int getline_p(char *buf, int max, int ledit, char *prefill)
{
    return (_getline(buf, max, ledit, 0, prefill));
}


void put_char(char c) {
    ssize_t bytes_written = write(STDOUT_FILENO, &c, 1);
    if (bytes_written != 1) {
        // ���� ó��
        perror("Error writing to stdout");
    }
}

int getch(void)
{
	char c;

	ssize_t bytes_read = read(STDIN_FILENO, &c, 1);
	if (bytes_read == 1) {
		return c;
	} else {
		// ���� �Ǵ� EOF ó��
		return '\0';
	}
}  

int _getbytes(char *buf, int cnt)
{
    int i;
    
    for(i=0;i<cnt;i++) {
    	buf[i] = (char)getch();    	
    }
    return(i);
}

int putchar_gui(int c)
{
//    if (c == '\n')
//        rputchar('\r');
//   rputchar((char)c);
//   return((int)c);
    if (c == '\n')
        put_char('\r');
    put_char((char)c);
    return((int)c);
	
}

int put_gui(const char *s)
{
    while(*s != 0)
		putchar_gui(*s++);
	return (1);
}


/* writeprompt():
 *  Called to print out the monitor prompt.  If the shell variable PROMPT
 *  exists, then use the content of that variable as a prompt; otherwise,
 *  just print uMON>.
 */
void writeprompt(void)
{
    printf("%s", PROMPT);
}

extern char boot_mode;

void uart_init(int mode)
{
	struct termios oldt;
	struct termios newt;
    char *test=0;
    int	i,len;
	
	test = "string ";
	
	tcgetattr(STDIN_FILENO, &oldt); /* store old settings */
	newt = oldt; 					/* copy old settings to new settings */
	
	/* 
		Modem '1' : cli ���
		Modem '0' : GUI ���
	
	c_lflag	: ���� ����ڿ��� �������� �͹̳��� �Ӽ�
		ECHO	:	(Ű���� �Է��� �͹̳ο� �����ִ�) ����
		ICANON	:	����(canonical) �Է� ���μ��� ��忡��, �͹̳� �Է��� ���ٹ���('\n'), EOF, �Ǵ� EOL ���ڵ�� ����Ǵ� �� �������� ó���ȴ�.
		         	�������Է�( noncanonical input ) ���μ��� ��忡��, ���ڵ��� ���ε�� �������� �ʰ�, ERASE �� KILL ���μ����� ������� �ʴ´�.
		ISIG	:	On�̸�, Intr, Quit, SUSP ���� Ư�����ڰ��� �޾Ƶ��δ�.

	c_iflag : �Է°� ���õǾ �͹̳� �Ӽ��� �����ϱ� ���ؼ� ����.
		IXON  : (�帧����) Set �̸�, TTY�� ��� ��⿭���� ����Ʈ���� �帧 ��� Ȱ��ȭ
		IXOFF : (�帧����)  Set�̸�, TTY�� �Է� ��⿭���� ����Ʈ���� �帧 ��� Ȱ��ȭ
		IXANY : (�帧����)  Set �̸�, ��ġ���� TTY�� ������ ��� ���ڴ� �Ͻ� ������ ����� �ٽ� �����մϴ�.
	*/		
//	printf("UART INIT Mode:[%d]\n",mode);
	
	if(mode == 1) {
		newt.c_lflag |= (ISIG | ICANON | ECHO); /* make one change to old settings in new settings */
		newt.c_iflag |= (IXON | IXOFF | IXANY); /* make one change to old settings in new settings */

		newt.c_oflag |= (ONLCR);

		//newt.c_oflag &= ~(NLDLY);
	} else {
		newt.c_lflag &= ~(ICANON | ECHO | ISIG);
		newt.c_iflag &= ~(IXON | IXOFF | IXANY);

		newt.c_oflag &= ~(ONLCR);
	}

	tcsetattr(STDIN_FILENO, TCSANOW, &newt); /*apply the new settings immediatly */
//	printf("%s\n","jimin ");
//	printf("UART INIT Mode TP:[%d]\n",mode);
}

void *CommandLoop(void *arg)
{
    unsigned char cmdline[CMDLINESIZE]={0,};

    while (1)
    {
		protocol(); 
		if(boot_mode == 1)
		{
			exit(0);
		}
console:

        writeprompt(); /* Issue prompt */

        if (getline_p((char *)cmdline, CMDLINESIZE, 0, 0) == 0)
        {
            goto console;
        }

        docommand((char *)cmdline, 0);
        if (strcmp((char *)cmdline, "exit") == 0)
        {
			uart_init(1);
			continue;
        }
		else if (strcmp((char *)cmdline, "reset") == 0){     
			uart_init(1);
			exit(0);
		}  
    }
}

void init_console(void)
{
    pthread_t p_thread;
    int thr_id;
    char msg[] = "console thread";
//	uart_init(0); /// 1: console movement 0 : GUI Use  :
	uart_init(1); /// 1: console movement 0 : GUI Use  :

    thr_id = pthread_create(&p_thread, NULL, CommandLoop, (void *)msg);
    if (thr_id < 0)
    {
        printf("pthread create fail!\n");
        exit(0);
    }
    else
    {
        pthread_detach(p_thread);
        printf("Console Task start... [%d]\n", thr_id);
    }
    // console=open(TTY_DIR,O_RDONLY);
    // fp=fopen("TTY_DIR","wt");
    // printf("tty open [%d]\n",console);
}
>>>>>>> 7fee42afb8b465c484d5577d7159cc3ca68ccd38

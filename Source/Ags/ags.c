#include <stdio.h>
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>

#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/time.h>

#include <sys/types.h>
#include <sys/stat.h>
#include <sys/signal.h>
#include <sys/poll.h>

#include <sys/wait.h>
#include <pthread.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <net/if.h>
#include "stddefs.h"	
#include "config.h"
#include "plmn.h"

void init_ags(void)
{
	/* if AGS = On */
	
	/* if AGS = Off */
	printf("AGS Initialized..!!\n");
}




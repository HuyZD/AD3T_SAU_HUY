#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <math.h>
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdarg.h>
#include <errno.h>

#define LOG_FILE_NAME "log.txt"

#define LOG(...) {  if (log_file) fprintf(log_file, __VA_ARGS__); }

static FILE *log_file = NULL;

int open_log_file(void)
{
    log_file = fopen(LOG_FILE_NAME, "a");
    if (log_file == NULL) {
        perror("Failed to open log file");
        return -1;
    }
    return 0;
}

void close_log_file(void)
{
    if (log_file) {
        fclose(log_file);
        log_file = NULL;
    }
}


void print_log(const char *format, ...)
{
    
    if (log_file) {
        //printf("--- printx log [%d]\"%s\"\r\n", log_file, format);
        va_list args;
        va_start(args, format);
        int ret = vfprintf(log_file, format, args);
        if (ret < 0) {
            fprintf(stderr, "vfprintf failed, errno=%d\n", errno);
            clearerr(log_file);
            return;
        }
        va_end(args);
        fflush(log_file); // Ensure the log is written immediately
    }
}



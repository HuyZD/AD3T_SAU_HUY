#ifndef UMON_UTIL_H
#define UMON_UTIL_H

#include <stdlib.h>
#include <string.h>
//#include "stddefs.h"

/* Some compilers consider sizeof() to be unsigned... */
#define sizeof (int)sizeof

extern int optind;
extern char *optarg;

extern int abs(int);
//extern int atoi(char *);
// extern int getopt(int,char **,char *);


extern unsigned short swap2(unsigned short);
extern unsigned int swap4(unsigned int);

extern void getoptinit(void);

#endif

#ifndef SHREDDER_H
#define SHREDDER_H


#include<stdio.h>
#include<ctype.h>
#include<stdint.h>
#include<stdbool.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/random.h>
#include<unistd.h>
#include<x86intrin.h>
#include<errno.h>
#include<getopt.h>
#include<math.h>
#include <stdbool.h>
#include <error.h>
#include <dirent.h>
#include <string.h>


typedef struct _OPTIONS


{


	int times;
	int pad;
	bool remove;
	bool ignoreWarnings;
	bool verbose;
	bool recurse;


} OPTIONS, *POPTIONS;

#include "util.h"
#include "files.h"
#include "debuglog.h"
#include "random.h"


#define PADDINGSIZE 4096
#define TIMES 100


#define VERBOSEPRINT(flags, ...) \
if ( flags.verbose ) \
	printf(__VA_ARGS__); \

#endif

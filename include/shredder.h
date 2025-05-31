#ifndef SHREDDER_H
#define SHREDDER_H


typedef struct _OPTIONS


{


	int times;
	int pad;


} OPTIONS, *POPTIONS;


#include<stdio.h>
#include<ctype.h>
#include<stdint.h>
#include<unistd.h>
#include<x86intrin.h>
#include<errno.h>
#include<getopt.h>
#include<math.h>
#include <stdbool.h>
#include <error.h>
#include "util.h"
#include "files.h"
#include "debuglog.h"
#include "random.h"


#define PADDINGSIZE 4096
#define TIMES 100


#endif

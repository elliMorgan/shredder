#ifndef DEBUGLOG_H
#define DEBUGLOG_H
#include "shredder.h"

#ifdef DEBUG
#define CSI "\033["
#define CODETOCHARS(code) CSI code "m"
#define GREEN CODETOCHARS("32")
#define YELLOW CODETOCHARS("33")
#define RED CODETOCHARS("31")
#define RESET CODETOCHARS("39")

#define DEBUGLOGGOOD(...) printf(GREEN"[DEBUG:GOOD:%s:%s:%d]:"RESET" ", __FILE__, __func__, __LINE__); printf(__VA_ARGS__)
#define DEBUGLOGSTATUS(...) printf(YELLOW"[DEBUG:STATUS:%s:%s:%d]:"RESET" ", __FILE__, __func__, __LINE__); printf(__VA_ARGS__)
#define DEBUGLOGBAD(...) printf(RED"[DEBUG:BAD:%s:%s:%d]:"RESET" ", __FILE__, __func__, __LINE__); printf(__VA_ARGS__)
#else
#define DEBUGLOGGOOD(...)
#define DEBUGLOGSTATUS(...)
#define DEBUGLOGBAD(...)
#endif

#endif


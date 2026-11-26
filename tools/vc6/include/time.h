#ifndef _TIME_H
#define _TIME_H
#include <stddef.h>
#ifndef _TIME_T_DEFINED
#define _TIME_T_DEFINED
typedef long time_t;
#endif
typedef long clock_t;
struct tm { int tm_sec, tm_min, tm_hour, tm_mday, tm_mon, tm_year, tm_wday, tm_yday, tm_isdst; };
time_t __cdecl time(time_t *);
struct tm *__cdecl gmtime(const time_t *);
struct tm *__cdecl localtime(const time_t *);
clock_t __cdecl clock(void);
#endif

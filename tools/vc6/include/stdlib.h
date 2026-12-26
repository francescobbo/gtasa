#ifndef _STDLIB_H
#define _STDLIB_H
#include <stddef.h>
void *__cdecl malloc(size_t);
void *__cdecl calloc(size_t, size_t);
void *__cdecl realloc(void *, size_t);
void __cdecl free(void *);
__declspec(noreturn) void __cdecl exit(int);
__declspec(noreturn) void __cdecl abort(void);
int __cdecl abs(int);
long __cdecl labs(long);
int __cdecl atoi(const char *);
long __cdecl atol(const char *);
double __cdecl atof(const char *);
double __cdecl strtod(const char *, char **);
long __cdecl strtol(const char *, char **, int);
unsigned long __cdecl strtoul(const char *, char **, int);
char *__cdecl getenv(const char *);
int __cdecl rand(void);
void __cdecl srand(unsigned int);
void __cdecl qsort(void *, size_t, size_t, int (__cdecl *)(const void *, const void *));
#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1
#endif

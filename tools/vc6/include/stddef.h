/* Minimal C89 headers for the VC6 compiler (its own CRT headers ship only with VC6 itself).
   Declarations follow the VC6 CRT ABI (__cdecl, 32-bit). */
#ifndef _STDDEF_H
#define _STDDEF_H
#ifndef _SIZE_T_DEFINED
#define _SIZE_T_DEFINED
typedef unsigned int size_t;
#endif
#ifndef _WCHAR_T_DEFINED
#define _WCHAR_T_DEFINED
typedef unsigned short wchar_t;
#endif
typedef int ptrdiff_t;
#ifndef NULL
#define NULL ((void *)0)
#endif
#define offsetof(s,m) (size_t)&(((s *)0)->m)
#endif

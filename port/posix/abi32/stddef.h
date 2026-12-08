// MSVC 2010's stddef.h includes crtdefs.h, which defines intptr_t / uintptr_t (as int / unsigned int).
#pragma once
#include_next <stddef.h>
#ifndef _INTPTR_T_DEFINED
#define _INTPTR_T_DEFINED
typedef int intptr_t;
typedef unsigned int uintptr_t;
#endif

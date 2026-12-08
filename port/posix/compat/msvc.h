// Force-included in every unit of the macOS build (-include msvc.h).
// MSVC language extensions the decompiled sources use, mapped for clang on arm64 / x86_64 macOS.
#pragma once
#ifdef __cplusplus
#include <cstddef>
#include <cstdint>
#include <new>
#define __PLACEMENT_NEW_INLINE // MSVC's guard of placement new: include/PlacementNew.h defines it only without <new>
#else
#include <stddef.h>
#include <stdint.h>
#endif

#define GTA_PORT 1
// a C symbol's name as the assembler sees it: Mach-O prefixes an underscore, ELF does not
#ifdef __APPLE__
#define PORT_ASM_NAME(n) "_" n
#else
#define PORT_ASM_NAME(n) n
#endif

typedef int64_t __int64_t_compat;
#ifndef __int64
#define __int64 long long
#endif
#define __int32 int
#define __int16 short
#define __int8 char

// MSVC CRT names (implemented in port/posix/platform where no POSIX equivalent takes the same arguments).
#ifdef __cplusplus
#include <cstring>
#include <strings.h>
extern "C" {
#endif
static inline int _stricmp(const char* a, const char* b) { return strcasecmp(a, b); }
static inline int _strnicmp(const char* a, const char* b, size_t n) { return strncasecmp(a, b, n); }
char* _strupr(char* s);
char* _strlwr(char* s);
char* _strdate(char* buf);
int _finite(double x);
long _ftol(double x);
#ifdef __cplusplus
}
#endif
#define stricmp _stricmp
#define strnicmp _strnicmp

// Port-only code paths (inside `#ifdef GTA_PORT`) that cannot be written from the source alone, e.g. a value the
// original passes in a register its caller sets up outside our source. Stops the game with the place and reason;
// list: grep -rn GTA_PORT_TODO src.
#ifdef __cplusplus
extern "C"
#endif
[[noreturn]] void gta_port_todo(const char* file, int line, const char* what);
#define GTA_PORT_TODO(what) gta_port_todo(__FILE__, __LINE__, what)

// x86 calling conventions: arm64 / x86-64 have one; the keywords would only make function types differ.
#define __stdcall
#define __cdecl
#define __thiscall
#define __fastcall

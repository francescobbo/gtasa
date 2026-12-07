// Port runtime: the stop helpers, the MSVC CRT names without a POSIX twin, the command line.
#include "platform.h"

#include <direct.h>
#include <dlfcn.h>
#include <errno.h>
#include <stdarg.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

#include <cctype>
#include <cstring>
#include <stdexcept>

namespace port {

std::string Path(const char* winPath) {
    std::string p = winPath ? winPath : "";
    if (p.size() >= 2 && std::isalpha((unsigned char)p[0]) && p[1] == ':')
        p.erase(0, 2);
    for (char& c : p)
        if (c == '\\')
            c = '/';
    return p;
}

DWORD ErrorFromErrno(int e) {
    switch (e) {
        case 0: return ERROR_SUCCESS;
        case ENOENT: return ERROR_FILE_NOT_FOUND;
        case ENOTDIR: return 3;   // ERROR_PATH_NOT_FOUND
        case EACCES:
        case EPERM: return 5;     // ERROR_ACCESS_DENIED
        case EEXIST: return ERROR_ALREADY_EXISTS;
        case ENOMEM: return 8;    // ERROR_NOT_ENOUGH_MEMORY
        case EBADF: return 6;     // ERROR_INVALID_HANDLE
        case ENOSPC: return 112;  // ERROR_DISK_FULL
        default: return 31;       // ERROR_GEN_FAILURE
    }
}

void Unimplemented(const char* api, const char* phase) {
    fprintf(stderr, "[port] UNIMPLEMENTED %s (%s)\n", api, phase);
    fflush(stderr);
    abort();
}

}  // namespace port

// ---- stops ----
extern "C" void gta_port_todo(const char* file, int line, const char* what) {
    fprintf(stderr, "[port] TODO at %s:%d: %s\n", file, line, what);
    fflush(stderr);
    abort();
}

// A branch of the original that src/ has not written yet (the Windows exe build has its own).
extern "C" void gta_missing_at(unsigned addr, const char* what) {
    fprintf(stderr, "[port] MISSING 0x%x: %s\n", addr, what ? what : "");
    fflush(stderr);
    abort();
}

// ---- fopen with Windows paths ----
// The game opens its files with fopen and Windows paths ("models\\coll\\peds.col", 0x5488a0). The executable defines
// fopen, so every fopen it contains (the game's, librw's, the port's) binds here; the path is made POSIX
// (port::Path) and libc's fopen does the rest. Libraries outside the executable keep libc's.
extern "C" FILE* fopen(const char* name, const char* mode) {
    using Fopen = FILE* (*)(const char*, const char*);
    static Fopen real = (Fopen)dlsym(RTLD_NEXT, "fopen");
    return real(name ? port::Path(name).c_str() : name, mode);
}

// ---- MSVC CRT names ----
extern "C" {

char* _strupr(char* s) {
    for (char* p = s; *p; p++)
        *p = (char)toupper((unsigned char)*p);
    return s;
}

char* _strlwr(char* s) {
    for (char* p = s; *p; p++)
        *p = (char)tolower((unsigned char)*p);
    return s;
}

// "MM/DD/YY", 9 bytes with the terminator
char* _strdate(char* buf) {
    time_t t = time(NULL);
    struct tm tm;
    localtime_r(&t, &tm);
    strftime(buf, 9, "%m/%d/%y", &tm);
    return buf;
}

int _finite(double x) { return isfinite(x) ? 1 : 0; }

long _ftol(double x) { return (long)x; }  // truncation, as the x87 helper

char* _getcwd(char* buf, int size) { return getcwd(buf, (size_t)size); }
int _chdir(const char* path) { return chdir(port::Path(path).c_str()); }
int _mkdir(const char* path) { return mkdir(port::Path(path).c_str(), 0755); }

// the x86 `rep movsb` intrinsic
void __movsb(unsigned char* dst, const unsigned char* src, size_t n) { memmove(dst, src, n); }

}  // extern "C"

// The game's names for CRT entry points (src/ declares them by address)
void* operator_new_8535ae(unsigned size) { return ::operator new(size); }        // 0x8535ae, by its plain name
void CrtFree(void* p) { free(p); }                                               // 0x8534bd: free
void* CrtMemcpy_854880(void* dst, const void* src, unsigned int n) { return memcpy(dst, src, n); }  // 0x854880: memcpy
void* operator_new_852ef2(unsigned size) { return ::operator new[](size); }      // 0x852ef2: ??_U (calls 0x8535ae)
void* Memmove_855f40(void* dst, const void* src, unsigned size) { return memmove(dst, src, size); }  // 0x855f40: memmove
int Func_854fa2(const char* s) { return atoi(s); }                                   // 0x854fa2: atoi
void Func_853aab(const char* fmt, ...) {                                             // 0x853aab: printf
    va_list ap;
    va_start(ap, fmt);
    vprintf(fmt, ap);
    va_end(ap);
}
void Func_858006(int code) { exit(code); }                                           // 0x858006: exit
// 0x853034: throws std::length_error with the message (0x85633a builds the exception, 0x856533 throws it)
void ThrowLengthError_853034(const char* msg) { throw std::length_error(msg); }
namespace std {
void _Xlength_error(const char* msg) { throw std::length_error(msg); }  // 0x853034 under MSVC's name
}
double d6c_853c10(double x) { return floor(x); }                                     // 0x853c10: floor

// 0x853dfa / 0x853e0c: srand and rand, MSVC's generator (the game's random sequences depend on it)
static unsigned gHoldRand = 1;
void Func_853dfa(unsigned seed) { gHoldRand = seed; }
void Func_853dfa(int seed) { gHoldRand = (unsigned)seed; }
int Func_853e0c() {
    gHoldRand = gHoldRand * 214013u + 2531011u;
    return (int)((gHoldRand >> 16) & 0x7fff);
}
int DraftCall_00853e0c() { return Func_853e0c(); }  // the drafts' name for 0x853e0c
int DraftCall_00853e0c(...) { return Func_853e0c(); }

// The x87 helpers (argument in st0/st1, result in st0 or eax) under the float prototypes src declares
float __CIsqrt(float x) { return sqrtf(x); }                 // 0x853d40
float __CIasin(float x) { return asinf(x); }                 // 0x8545b0
float __CIatan2(float y, float x) { return atan2f(y, x); }   // 0x8547ea: atan2(st1, st0), callers pass y first
// 0x853e30: truncation to int; the variadic declaration receives the value as a double
int _ftol2_sse(...) {
    va_list ap;
    va_start(ap, 0);  // sic: no named parameter (C++26 / clang allow va_start with a dummy second argument)
    double x = va_arg(ap, double);
    va_end(ap);
    return (int)(long long)x;
}

// The game's allocator pair (src/MemoryMgr.cpp, C++) under the C names third_party/jpeg-6b/jmemnobs.c calls
// (the exe links by address; here C and C++ names differ). C++ cannot declare both, so the C ones are asm labels.
void* RwMalloc(size_t size, unsigned int hint);  // 0x778660 (src/MemoryMgr.cpp: RwUInt32 hint)
void RwFree(void* p);                   // 0x778680
extern "C" void* RwMalloc_C(size_t size, int hint) __asm__("_RwMalloc");
extern "C" void RwFree_C(void* p) __asm__("_RwFree");
void* RwMalloc_C(size_t size, int hint) { return RwMalloc(size, (unsigned int)hint); }
void RwFree_C(void* p) { RwFree(p); }


// ---- command line ----
static std::string gCommandLine = "gta_sa.exe";

// Called by the port's main(): argv as the one string GetCommandLineA returns.
void PortSetCommandLine(int argc, char** argv) {
    gCommandLine = "gta_sa.exe";
    for (int i = 1; i < argc; i++) {
        gCommandLine += ' ';
        gCommandLine += argv[i];
    }
}

extern "C" LPSTR GetCommandLineA(void) { return &gCommandLine[0]; }

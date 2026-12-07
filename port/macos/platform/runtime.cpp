// Port runtime: the stop helpers, the MSVC CRT names without a POSIX twin, the command line.
#include "platform.h"
#include "../../../include/CrtArrayNew.h"  // the game's class for ??2 (gta_platform has no game include path)

#include <direct.h>
#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

#include <cctype>
#include <cstring>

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
void* CrtArrayNew::operator new[](size_t size) { return ::operator new(size); }  // 0x8535ae: ??2 (operator new)
void* operator_new_8535ae(unsigned size) { return ::operator new(size); }        // 0x8535ae, by its plain name
void CrtFree(void* p) { free(p); }                                               // 0x8534bd: free
void* CrtMemcpy_854880(void* dst, const void* src, unsigned int n) { return memcpy(dst, src, n); }  // 0x854880: memcpy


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

// Port runtime: the stop helpers, the MSVC CRT names without a POSIX twin, the command line.
#include "platform.h"

#include <direct.h>
#include <dlfcn.h>
#ifdef __APPLE__
#include <malloc/malloc.h>
#else
#include <dirent.h>
#include <malloc.h>
#include <map>
#include <mutex>
#define malloc_size malloc_usable_size
#endif
#include <algorithm>
#include <new>
#include <string>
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

#ifndef __APPLE__
// Windows (and macOS) file names ignore letter case, Linux's do not: the game opens "ANIM\\CUTS.IMG", "models\\gta3.img"
// and the like whatever the case on disk. Each name that does not exist as written is looked up in its folder
// ignoring case (folder listings are cached; a name not found stays as written, for a file about to be created).
static std::string ResolveCase(const std::string& path) {
    if (path.empty() || access(path.c_str(), F_OK) == 0) return path;
    static std::mutex m;
    static std::map<std::string, std::map<std::string, std::string>> dirs;  // folder -> lower-case name -> name
    std::lock_guard<std::mutex> lock(m);
    std::string out = path[0] == '/' ? "/" : "";
    size_t i = path[0] == '/' ? 1 : 0;
    bool found = true;
    while (i <= path.size()) {
        size_t j = path.find('/', i);
        if (j == std::string::npos) j = path.size();
        std::string part = path.substr(i, j - i);
        if (found && !part.empty() && part != "." && part != "..") {
            std::string dir = out.empty() ? "." : out;
            std::string probe = out + part;
            if (access(probe.c_str(), F_OK) != 0) {
                std::string key = dir;  // relative folders depend on the cwd, which the game changes
                if (dir[0] != '/') { char cwd[4096]; if (getcwd(cwd, sizeof cwd)) key = std::string(cwd) + "/" + dir; }
                auto it = dirs.find(key);
                if (it == dirs.end()) {
                    std::map<std::string, std::string> names;
                    if (DIR* d = opendir(dir.c_str())) {
                        while (dirent* e = readdir(d)) {
                            std::string n = e->d_name, l = n;
                            for (char& c : l) c = (char)tolower((unsigned char)c);
                            names.emplace(l, n);
                        }
                        closedir(d);
                    }
                    it = dirs.emplace(key, std::move(names)).first;
                }
                std::string l = part;
                for (char& c : l) c = (char)tolower((unsigned char)c);
                auto n = it->second.find(l);
                if (n != it->second.end()) part = n->second;
                else { found = false; dirs.erase(it); }  // not there: a file may be made here, list it again next time
            }
        }
        out += part;
        if (j < path.size()) out += '/';
        i = j + 1;
    }
    return out;
}
#endif

std::string Path(const char* winPath) {
    std::string p = winPath ? winPath : "";
    if (p.size() >= 2 && std::isalpha((unsigned char)p[0]) && p[1] == ':')
        p.erase(0, 2);
    for (char& c : p)
        if (c == '\\')
            c = '/';
    // Win32 drops trailing spaces and dots of each name ("DATA\\DEFAULT.IDE " from a CR LF line opens the file)
    std::string out;
    size_t i = 0;
    while (i <= p.size()) {
        size_t j = p.find('/', i);
        if (j == std::string::npos) j = p.size();
        std::string part = p.substr(i, j - i);
        if (part != "." && part != "..")
            while (!part.empty() && (part.back() == ' ' || part.back() == '.')) part.pop_back();
        out += part;
        if (j < p.size()) out += '/';
        i = j + 1;
    }
#ifndef __APPLE__
    out = ResolveCase(out);
#endif
    return out;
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

// ---- fopen with Windows paths and MSVC's text mode ----
// The game opens its files with fopen and Windows paths ("models\\coll\\peds.col", 0x5488a0). The executable defines
// fopen, so every fopen it contains (the game's, librw's, the port's) binds here; the path is made POSIX
// (port::Path). A read without 'b' is MSVC's text mode: CR LF reads as LF and Ctrl-Z ends the file (the data files
// have CR LF lines; 0x5d6a50 counts PedEvent.txt's lines and skips only empty ones). The converted file is read
// from memory (funopen); writes and binary reads are libc's.
#ifndef __APPLE__
// The executable's fopen and realloc bind every shared library of the process too (Mesa, NVIDIA's EGL, SDL): only
// callers inside the executable get the game's behaviour.
extern "C" char __executable_start, etext;
static inline bool FromExecutable(void* returnAddress) { return returnAddress >= (void*)&__executable_start && returnAddress < (void*)&etext; }
#else
static inline bool FromExecutable(void*) { return true; }
#endif
namespace {
struct TextFile {
    std::string data;
    size_t pos = 0;
};
int TextRead(void* c, char* buf, int n) {
    TextFile* t = (TextFile*)c;
    size_t k = std::min((size_t)n, t->data.size() - t->pos);
    memcpy(buf, t->data.data() + t->pos, k);
    t->pos += k;
    return (int)k;
}
long long TextSeek(void* c, long long off, int whence) {
    TextFile* t = (TextFile*)c;
    long long base = whence == SEEK_SET ? 0 : whence == SEEK_CUR ? (long long)t->pos : (long long)t->data.size();
    long long p = base + off;
    if (p < 0) return -1;
    t->pos = std::min((size_t)p, t->data.size());
    return (long long)t->pos;
}
int TextClose(void* c) {
    delete (TextFile*)c;
    return 0;
}
}  // namespace
extern "C" FILE* fopen(const char* name, const char* mode) {
    using Fopen = FILE* (*)(const char*, const char*);
    static Fopen real = (Fopen)dlsym(RTLD_NEXT, "fopen");
    if (!name || !mode || !FromExecutable(__builtin_return_address(0))) return real(name, mode);
    std::string path = port::Path(name);
    static const bool fileLog = getenv("GTA_FILELOG") && *getenv("GTA_FILELOG") == '1';  // failed opens to stderr
    if (fileLog && access(path.c_str(), F_OK) != 0) fprintf(stderr, "[port] fopen: no file %s (%s)\n", name, path.c_str());
    bool textRead = mode[0] == 'r' && !strchr(mode, 'b') && !strchr(mode, '+');
    if (!textRead) return real(path.c_str(), mode);
    FILE* f = real(path.c_str(), "rb");
    if (!f) return nullptr;
    TextFile* t = new TextFile;
    char buf[65536];
    size_t n;
    bool eof = false;
    while (!eof && (n = fread(buf, 1, sizeof buf, f)) > 0) {
        for (size_t i = 0; i < n; i++) {
            if (buf[i] == 0x1a) { eof = true; break; }  // Ctrl-Z: end of a text file
            t->data += buf[i];
        }
    }
    fclose(f);
    std::string& d = t->data;  // CR LF -> LF
    size_t w = 0;
    for (size_t i = 0; i < d.size(); i++)
        if (!(d[i] == '\r' && i + 1 < d.size() && d[i + 1] == '\n')) d[w++] = d[i];
    d.resize(w);
#ifdef __APPLE__
    return funopen(t, TextRead, nullptr, TextSeek, TextClose);
#else
    cookie_io_functions_t io = {};
    io.read = [](void* c, char* buf, size_t n) -> ssize_t { return TextRead(c, buf, (int)std::min(n, (size_t)1 << 30)); };
    io.seek = [](void* c, off64_t* off, int whence) -> int {
        long long r = TextSeek(c, (long long)*off, whence);
        if (r < 0) return -1;
        *off = r;
        return 0;
    };
    io.close = TextClose;
    return fopencookie(t, "r", io);
#endif
}

// ---- realloc that shrinks in place ----
// MSVC's heap shrinks a block where it is; the game relies on that: CFxMemoryPool::Optimise (0x4b1310) reallocs
// its pool to the used size and keeps every pointer into it. libc's realloc may move a smaller block (a smaller
// size class), so the executable's realloc keeps a block that already has the room.
extern "C" void* realloc(void* p, size_t n) {
    using Realloc = void* (*)(void*, size_t);
#if defined(__SANITIZE_ADDRESS__)
    extern void* __interceptor_realloc(void*, size_t);  // the sanitizer's allocator owns the blocks (GTA_ASAN)
    static Realloc real = (Realloc)&__interceptor_realloc;
#else
    static Realloc real = (Realloc)dlsym(RTLD_NEXT, "realloc");
#endif
    if (p && n && FromExecutable(__builtin_return_address(0)) && n <= malloc_size(p)) return p;
    return real(p, n);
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

// operator new returns zeroed memory. The game reads fields it never initialises in some objects (e.g.
// AddIplSlot 0x405b90 leaves CIplDef +0x2e, the "required" flag, as the heap gave it) and works because a young
// Windows process heap hands out zeroed pages; macOS reuses freed blocks, so such fields start random.
void* operator new(size_t n) {
    void* p = calloc(1, n ? n : 1);
    if (!p) throw std::bad_alloc();
    return p;
}
void* operator new[](size_t n) { return ::operator new(n); }
void operator delete(void* p) noexcept { free(p); }
void operator delete[](void* p) noexcept { free(p); }
void operator delete(void* p, size_t) noexcept { free(p); }
void operator delete[](void* p, size_t) noexcept { free(p); }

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
// The game calls rand/srand by name too: the executable defines them, so every rand in it is MSVC's (RAND_MAX
// 0x7fff: 0x5901b0 picks loading screens with (rand() & 0xffff) / 32768.0, an index below 1 only with 15 bits)
extern "C" int rand(void) { return Func_853e0c(); }
extern "C" void srand(unsigned seed) { Func_853dfa(seed); }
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
extern "C" void* RwMalloc_C(size_t size, int hint) __asm__(PORT_ASM_NAME("RwMalloc"));
extern "C" void RwFree_C(void* p) __asm__(PORT_ASM_NAME("RwFree"));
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

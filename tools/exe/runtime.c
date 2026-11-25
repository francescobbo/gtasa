/* Runtime support for our gta-sa-decomp.exe (see docs/exe-build.md):
   - gta_missing: every stub of an unimplemented function jumps here; logs and exits.
   - gta_shim: first call of each temporary shim (build.py SHIMS) is logged; the stub returns.
   - gta_skip_init: stubs of unimplemented original static initializers; logs and returns.
   - a crash handler that logs the faulting address and an EBP stack walk.
   Log: <exe name>.log next to the exe. Lines are parsed by tools/exe/next.py. */
#include <windows.h>
void *_ReturnAddress(void);
#pragma intrinsic(_ReturnAddress)
#include <stdio.h>
#include <stdlib.h>
/* GUID definitions our code references (what dxguid.lib would provide; SDK 7.1 has none) */
#include <initguid.h>
#define DIRECTINPUT_VERSION 0x0800
#include <dinput.h>

typedef struct { unsigned addr; char name[1]; } Rec; /* written by build.py */

static HANDLE g_log = INVALID_HANDLE_VALUE;
static int g_skipped;

static void out(const char *s)
{
    DWORD n;
    if (g_log == INVALID_HANDLE_VALUE) {
        char path[MAX_PATH];
        DWORD len = GetModuleFileNameA(NULL, path, MAX_PATH - 4);
        char *dot = strrchr(path, '.');
        strcpy(dot ? dot : path + len, ".log");
        g_log = CreateFileA(path, GENERIC_WRITE, FILE_SHARE_READ, NULL, CREATE_ALWAYS, 0, NULL);
    }
    WriteFile(g_log, s, (DWORD)strlen(s), &n, NULL);
    OutputDebugStringA(s);
}

static void walk(void **frame)
{
    char buf[64];
    int i;
    for (i = 0; i < 24 && frame && !IsBadReadPtr(frame, 8); i++) {
        sprintf(buf, "FRAME %08x\n", (unsigned)frame[1]);
        out(buf);
        if ((void **)frame[0] <= frame) break;
        frame = (void **)frame[0];
    }
}

/* Entered by `push rec; jmp _gta_missing` from the stub: our "return address" is the record,
   our first argument is the real return address into the caller. */
__declspec(noreturn) void __cdecl gta_missing(void *caller)
{
    Rec *r = (Rec *)_ReturnAddress();
    void **ebp_;
    char buf[512];
    __asm mov ebp_, ebp
    sprintf(buf, "MISSING %08x %s\nCALLER %08x\n", r->addr, r->name, (unsigned)caller);
    out(buf);
    walk((void **)ebp_[0]); /* the stub left EBP alone: our saved EBP is the caller's frame */
    sprintf(buf, "SKIPPED_INITS %d\n", g_skipped);
    out(buf);
    ExitProcess(0x4d);
}

/* Temporary shims (build.py SHIMS): log the first call of each, then the stub returns. */
void __cdecl gta_shim(Rec *r)
{
    static Rec *seen[256];
    static int nseen;
    char buf[96];
    int i;
    for (i = 0; i < nseen; i++)
        if (seen[i] == r) return;
    if (nseen < 256) seen[nseen++] = r;
    sprintf(buf, "SHIM %08x %s\n", r->addr, r->name);
    out(buf);
}

void __cdecl gta_skip_init(Rec *r)
{
    char buf[64];
    g_skipped++;
    sprintf(buf, "SKIPINIT %08x\n", r->addr);
    out(buf);
}

static LONG WINAPI on_crash(EXCEPTION_POINTERS *e)
{
    char buf[256];
    EXCEPTION_RECORD *x = e->ExceptionRecord;
    sprintf(buf, "CRASH %08x at %08x (info %08x %08x) eax=%08x ecx=%08x edx=%08x esp=%08x\n",
            x->ExceptionCode, (unsigned)x->ExceptionAddress,
            x->NumberParameters > 0 ? (unsigned)x->ExceptionInformation[0] : 0,
            x->NumberParameters > 1 ? (unsigned)x->ExceptionInformation[1] : 0,
            e->ContextRecord->Eax, e->ContextRecord->Ecx, e->ContextRecord->Edx, e->ContextRecord->Esp);
    out(buf);
    walk((void **)e->ContextRecord->Ebp);
    sprintf(buf, "SKIPPED_INITS %d\n", g_skipped);
    out(buf);
    ExitProcess(0xc5);
    return EXCEPTION_EXECUTE_HANDLER;
}

/* Watchdog: after GTA_WATCHDOG seconds (set by next.py) the main thread is suspended and its EIP and
   EBP walk are logged as HANG, so a hang (endless loop, modal dialog) shows where it is. */
static HANDLE g_main;

static DWORD WINAPI watchdog(void *secs)
{
    char buf[128];
    CONTEXT c;
    Sleep((DWORD)(size_t)secs * 1000);
    SuspendThread(g_main);
    c.ContextFlags = CONTEXT_CONTROL | CONTEXT_INTEGER;
    GetThreadContext(g_main, &c);
    sprintf(buf, "HANG at %08x eax=%08x ecx=%08x esp=%08x\n", c.Eip, c.Eax, c.Ecx, c.Esp);
    out(buf);
    walk((void **)c.Ebp);
    sprintf(buf, "SKIPPED_INITS %d\n", g_skipped);
    out(buf);
    ExitProcess(0x48);
    return 0;
}

/* CRT invalid-parameter reports (_invoke_watson would start a debugger under Wine and hang) */
static void __cdecl on_invalid_param(const wchar_t *e, const wchar_t *f, const wchar_t *file, unsigned line,
                                     uintptr_t r)
{
    char buf[128];
    void **ebp_;
    __asm mov ebp_, ebp
    sprintf(buf, "CRASH c0000417 at %08x (CRT invalid parameter) eax=0 ecx=0 edx=0 esp=0\n", (unsigned)ebp_[1]);
    out(buf);
    walk((void **)ebp_[0]);
    sprintf(buf, "SKIPPED_INITS %d\n", g_skipped);
    out(buf);
    ExitProcess(0xc5);
}

static int __cdecl rt_init(void)
{
    char v[16];
    out("START\n");
    SetUnhandledExceptionFilter(on_crash);
    _set_invalid_parameter_handler(on_invalid_param);
    if (GetEnvironmentVariableA("GTA_WATCHDOG", v, sizeof v) && atoi(v) > 0) {
        DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &g_main, 0, FALSE,
                        DUPLICATE_SAME_ACCESS);
        CreateThread(NULL, 0, watchdog, (void *)(size_t)atoi(v), 0, NULL);
    }
    return 0;
}

/* .CRT$XCT sorts before .CRT$XCU: runs before every C++ initializer */
#pragma section(".CRT$XCT", read)
__declspec(allocate(".CRT$XCT")) static int (__cdecl *rt_init_p)(void) = rt_init;

/* Runtime support for our gta-sa-decomp.exe (see docs/exe-build.md):
   - gta_missing: every stub of an unimplemented function jumps here; logs and exits.
   - gta_shim: first call of each temporary shim (build.py SHIMS) is logged; the stub returns.
   - gta_skip_init: stubs of unimplemented original static initializers; logs and returns.
   - a crash handler that logs the faulting address and an EBP stack walk.
   Log: <exe name>.log next to the exe. Lines are parsed by tools/exe/next.py. */
#define _WIN32_WINNT 0x0501 /* GetModuleHandleExA */
#include <windows.h>
#include <tlhelp32.h>
void *_ReturnAddress(void);
#pragma intrinsic(_ReturnAddress)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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

static void dump(void);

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
    dump();
    sprintf(buf, "SKIPPED_INITS %d\n", g_skipped);
    out(buf);
    ExitProcess(0x4d);
}

/* Called by game code for a not yet written part of an implemented function (e.g. a script opcode
   case): reported like a missing function, at the original address of that part. */
__declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char *what)
{
    void **ebp_;
    char buf[512];
    __asm mov ebp_, ebp
    sprintf(buf, "MISSING %08x %s\nCALLER %08x\n", addr, what, (unsigned)_ReturnAddress());
    out(buf);
    walk((void **)ebp_[0]);
    dump();
    sprintf(buf, "SKIPPED_INITS %d\n", g_skipped);
    out(buf);
    ExitProcess(0x4d);
}

/* Debug output for temporary instrumentation (never left in src/): one line into the log. */
void __cdecl gta_log(const char *s)
{
    out(s);
    out("\n");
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

/* The module (DLL) holding the crash address, when it is not our exe */
static void crash_module(void *at)
{
    char buf[MAX_PATH + 64], name[MAX_PATH];
    HMODULE m;
    if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           (LPCSTR)at, &m) && m != GetModuleHandleA(NULL) && GetModuleFileNameA(m, name, MAX_PATH)) {
        sprintf(buf, "MODULE %s+%x\n", name, (unsigned)((BYTE *)at - (BYTE *)m));
        out(buf);
    }
}

/* Dwords near ESP that point into our image: candidate return addresses, for crashes where EBP is
   lost (a call through a bad pointer lands outside the image and the EBP walk finds nothing). */
static void stack_scan(DWORD *sp)
{
    char buf[64];
    BYTE *base = (BYTE *)GetModuleHandleA(NULL);
    IMAGE_NT_HEADERS *nt = (IMAGE_NT_HEADERS *)(base + ((IMAGE_DOS_HEADER *)base)->e_lfanew);
    DWORD lo = (DWORD)base + nt->OptionalHeader.BaseOfCode, hi = lo + nt->OptionalHeader.SizeOfCode;
    int i, n = 0;
    for (i = 0; i < 256 && n < 16 && !IsBadReadPtr(sp + i, 4); i++)
        if (sp[i] >= lo && sp[i] < hi) {
            sprintf(buf, "STACK +%03x %08x\n", i * 4, (unsigned)sp[i]);
            out(buf);
            n++;
        }
}

static void dump(void);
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
    if ((x->ExceptionCode & 0xfffffff0) == 0xc0000080 || x->ExceptionCode == 0xc0000090 || x->ExceptionCode == 0xc00002b4 || x->ExceptionCode == 0xc00002b5) { /* x87: the faulting instruction */
        sprintf(buf, "FPU fault at %08x (status %04x control %04x)\n", (unsigned)e->ContextRecord->FloatSave.ErrorOffset,
                (unsigned)e->ContextRecord->FloatSave.StatusWord & 0xffff, (unsigned)e->ContextRecord->FloatSave.ControlWord & 0xffff);
        out(buf);
    }
    walk((void **)e->ContextRecord->Ebp);
    crash_module(x->ExceptionAddress);
    if (!IsBadReadPtr((void *)e->ContextRecord->Ecx, 16)) { /* `this` of a bad virtual call: its vtable names the class */
        DWORD *o = (DWORD *)e->ContextRecord->Ecx;
        sprintf(buf, "ECXOBJ %08x %08x %08x %08x\n", (unsigned)o[0], (unsigned)o[1], (unsigned)o[2], (unsigned)o[3]);
        out(buf);
    }
    { /* the callee-saved registers usually hold the objects of the callers: the first dwords where readable */
        DWORD r[3], k;
        const char *nm[3] = {"ebx", "esi", "edi"};
        r[0] = e->ContextRecord->Ebx; r[1] = e->ContextRecord->Esi; r[2] = e->ContextRecord->Edi;
        sprintf(buf, "REGS ebx=%08x esi=%08x edi=%08x ebp=%08x\n", (unsigned)r[0], (unsigned)r[1], (unsigned)r[2], (unsigned)e->ContextRecord->Ebp);
        out(buf);
        for (k = 0; k < 3; k++)
            if (r[k] > 0x10000 && !IsBadReadPtr((void *)r[k], 16)) {
                DWORD *o = (DWORD *)r[k];
                sprintf(buf, "REGOBJ %s %08x %08x %08x %08x\n", nm[k], (unsigned)o[0], (unsigned)o[1], (unsigned)o[2], (unsigned)o[3]);
                out(buf);
            }
    }
    stack_scan((DWORD *)e->ContextRecord->Esp);
    dump();
    sprintf(buf, "SKIPPED_INITS %d\n", g_skipped);
    out(buf);
    ExitProcess(0xc5);
    return EXCEPTION_EXECUTE_HANDLER;
}

/* Watchdog: after GTA_WATCHDOG seconds (set by next.py) the main thread is suspended and its EIP and
   EBP walk are logged as HANG, so a hang (endless loop, modal dialog) shows where it is. */
static HANDLE g_main;

/* GTA_DUMP="c33994,d19020" (hex addresses, test only): their dwords are logged as DUMP on a HANG, CRASH or MISSING */
static void mark_counts(void);
static int g_mark_hits[16];
static int g_present_mark = -1;
static void dump(void)
{
    char v[2048], buf[64], *t, *ctx;
    mark_counts();
    if (!GetEnvironmentVariableA("GTA_DUMP", v, sizeof v))
        return;
    for (t = strtok_s(v, ",", &ctx); t; t = strtok_s(NULL, ",", &ctx)) {
        unsigned a = strtoul(t, NULL, 16);
        sprintf(buf, "DUMP %08x %08x\n", a, IsBadReadPtr((void *)a, 4) ? 0xdeadbeef : *(unsigned *)a);
        out(buf);
    }
}

static void hang_report(void)
{
    char buf[128];
    CONTEXT c;
    SuspendThread(g_main);
    c.ContextFlags = CONTEXT_CONTROL | CONTEXT_INTEGER;
    GetThreadContext(g_main, &c);
    sprintf(buf, "HANG at %08x eax=%08x ecx=%08x esp=%08x\n", c.Eip, c.Eax, c.Ecx, c.Esp);
    out(buf);
    walk((void **)c.Ebp);
    dump();
    sprintf(buf, "SKIPPED_INITS %d\n", g_skipped);
    out(buf);
    ExitProcess(0x48);
}

static DWORD WINAPI watchdog(void *secs)
{
    Sleep((DWORD)(size_t)secs * 1000);
    hang_report();
    return 0;
}

/* GTA_FPE=1 (debugging): once frames run, the main thread's x87 "invalid operation" exception is unmasked
   (re-applied every second: D3D resets the control word), so the first operation that makes a NaN
   stops the game as CRASH c0000090 with "FPU fault at <instruction>". */
static DWORD WINAPI fpe_watch(void *unused)
{
    for (;;) {
        CONTEXT c;
        Sleep(1000);
        if (g_present_mark < 0 || !g_mark_hits[g_present_mark])
            continue;
        SuspendThread(g_main);
        c.ContextFlags = CONTEXT_FLOATING_POINT | CONTEXT_EXTENDED_REGISTERS;
        if (GetThreadContext(g_main, &c) && (c.FloatSave.ControlWord & 1)) {
            unsigned short *fx = (unsigned short *)c.ExtendedRegisters; /* FXSAVE: +0 FCW, +2 FSW, +24 MXCSR */
            c.FloatSave.StatusWord &= ~0xbfu; /* pending exception flags off, or the unmask fires at once */
            c.FloatSave.ControlWord &= ~1u;
            fx[0] = (unsigned short)c.FloatSave.ControlWord;
            fx[1] &= ~0xbfu;
            *(unsigned *)(c.ExtendedRegisters + 24) = (*(unsigned *)(c.ExtendedRegisters + 24) | 0x1f80u) & ~0x3fu; /* SSE: all masked, flags off */
            SetThreadContext(g_main, &c);
        }
        ResumeThread(g_main);
    }
}

/* GTA_STALL=secs: a freeze in play (no frame-end present, the FIRST_PRESENT mark's count, for that
   long once frames have started) is logged as HANG too, whatever the watchdog's time limit. */
static DWORD WINAPI stall_watch(void *secs)
{
    int last = -1, still = 0;
    for (;;) {
        int n;
        Sleep(1000);
        n = g_present_mark >= 0 ? g_mark_hits[g_present_mark] : 0;
        still = n > 0 && n == last ? still + 1 : 0;
        last = n;
        if (still >= (int)(size_t)secs)
            hang_report();
    }
}

/* GTA_POLL="26fc8c=00ff80ff[@armaddr:min]" (test only): a thread polls the dword; once it holds the value every
   other thread is suspended and its EIP and EBP walk logged as POLL (finds writers to the stack,
   where the GTA_WATCH page trick cannot work: exception dispatch writes to the same page). */
static unsigned *g_poll, g_poll_val, *g_poll_arm, g_poll_arm_min;
static DWORD WINAPI poller(void *unused)
{
    char buf[96];
    for (;;) {
        if ((!g_poll_arm || *g_poll_arm >= g_poll_arm_min) && !IsBadReadPtr(g_poll, 4) && *g_poll == g_poll_val) {
            HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
            THREADENTRY32 te;
            BOOL ok;
            te.dwSize = sizeof te;
            for (ok = Thread32First(snap, &te); ok; ok = Thread32Next(snap, &te)) {
                HANDLE h;
                CONTEXT c;
                if (te.th32OwnerProcessID != GetCurrentProcessId() || te.th32ThreadID == GetCurrentThreadId())
                    continue;
                h = OpenThread(THREAD_ALL_ACCESS, FALSE, te.th32ThreadID);
                SuspendThread(h);
                c.ContextFlags = CONTEXT_CONTROL | CONTEXT_INTEGER;
                GetThreadContext(h, &c);
                sprintf(buf, "POLL thread %u eip %08x esp %08x\n", (unsigned)te.th32ThreadID, c.Eip, c.Esp);
                out(buf);
                walk((void **)c.Ebp);
            }
            ExitProcess(0x50);
        }
    }
}

/* GTA_STATE=<hex address of the player infos, original 0xc100d0> (next.py sets it from the .map): logs
   STATE <ms> ped=<ped> inVehicle=<0/1> vehicle=<v> pos=<x y z> every 500 ms. Ped +0x14 matrix (+0x30
   pos, else the placement at +4), +0x46c flags (0x100 in a vehicle), +0x58c vehicle. */
static unsigned g_state;
static DWORD WINAPI stater(void *unused)
{
    char buf[160];
    DWORD t0 = GetTickCount();
    for (;;) {
        unsigned ped = *(unsigned *)g_state;
        if (ped && !IsBadReadPtr((void *)ped, 0x590)) {
            unsigned mat = *(unsigned *)(ped + 0x14);
            float *pos = (float *)(mat && !IsBadReadPtr((void *)mat, 0x3c) ? mat + 0x30 : ped + 4);
            sprintf(buf, "STATE %u ped=%08x inVehicle=%d vehicle=%08x pos=%.2f %.2f %.2f\n", GetTickCount() - t0,
                    ped, (*(unsigned *)(ped + 0x46c) & 0x100) != 0, *(unsigned *)(ped + 0x58c), pos[0], pos[1],
                    pos[2]);
            out(buf);
        }
        Sleep(500);
    }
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


/* Test-only input driver (opt-in): GTA_AUTOKEYS="wait:3000,enter,wait:500,down,enter" posts
   WM_KEYDOWN/WM_KEYUP to the game window, so the keys go through the real window procedure and
   keyboard state, nothing is set directly. wait:N is in ms; a key is held for 100 ms, key*N for N ms;
   single letters a-z are their keys. */
static char g_keys[512];

static BOOL CALLBACK find_wnd(HWND h, LPARAM p)
{
    DWORD pid;
    GetWindowThreadProcessId(h, &pid);
    if (pid != GetCurrentProcessId() || !IsWindowVisible(h))
        return TRUE;
    *(HWND *)p = h;
    return FALSE;
}

/* While GTA_AUTOKEYS runs, the cursor is parked at the top-left corner of the game window every
   50 ms, so hovering (the person's mouse, or where the window opened) cannot move the menu selection
   that the keys then act on. */
static DWORD WINAPI park_cursor(void *unused)
{
    HWND w = NULL;
    for (;;) {
        POINT p = {0, 0};
        if (!w)
            EnumWindows(find_wnd, (LPARAM)&w);
        if (w && ClientToScreen(w, &p))
            SetCursorPos(p.x, p.y);
        Sleep(50);
    }
}

static DWORD WINAPI autokeys(void *unused)
{
    static const struct { const char *name; UINT vk; int ext; } names[] = {
        {"enter", VK_RETURN, 0}, {"esc", VK_ESCAPE, 0}, {"space", VK_SPACE, 0}, {"up", VK_UP, 1},
        {"down", VK_DOWN, 1}, {"left", VK_LEFT, 1}, {"right", VK_RIGHT, 1}};
    char *t, *ctx, buf[64];
    HWND w = NULL;
    for (t = strtok_s(g_keys, ",", &ctx); t; t = strtok_s(NULL, ",", &ctx)) {
        int i, hold = 100;
        UINT vk;
        int ext;
        char *star = strchr(t, '*');
        if (!strncmp(t, "wait:", 5)) {
            Sleep(atoi(t + 5));
            continue;
        }
        if (star) { /* key*ms: hold the key for ms */
            *star = 0;
            hold = atoi(star + 1);
        }
        for (i = 0; i < sizeof names / sizeof *names && strcmp(t, names[i].name); i++)
            ;
        if (i < sizeof names / sizeof *names) {
            vk = names[i].vk;
            ext = names[i].ext;
        } else if (t[0] >= 'a' && t[0] <= 'z' && !t[1]) { /* a letter: its VK is the capital */
            vk = t[0] - 'a' + 'A';
            ext = 0;
        } else {
            sprintf(buf, "AUTOKEYS unknown key %s\n", t);
            out(buf);
            continue;
        }
        while (!w) {
            EnumWindows(find_wnd, (LPARAM)&w);
            if (!w)
                Sleep(100);
        }
        {
            LPARAM l = 1 | (MapVirtualKeyA(vk, 0) << 16) | (ext << 24);
            sprintf(buf, "AUTOKEYS %s %d ms\n", t, hold);
            out(buf);
            PostMessageA(w, WM_KEYDOWN, vk, l);
            Sleep(hold);
            PostMessageA(w, WM_KEYUP, vk, l | 0xc0000000);
        }
    }
    return 0;
}

/* GTA_WATCH="9e0cb0" (hex address in our exe, test only): its page is made read-only; every write to
   the dword is logged as WATCH with the writing EIP and the EBP walk (first 16), other writes to the
   page go through (the page is unprotected for one single step). */
static unsigned g_watch, g_watch_n;
static LONG WINAPI on_watch(EXCEPTION_POINTERS *e)
{
    char buf[128];
    DWORD old;
    EXCEPTION_RECORD *x = e->ExceptionRecord;
    void *page = (void *)(g_watch & ~0xfff);
    if (x->ExceptionCode == EXCEPTION_SINGLE_STEP) {
        VirtualProtect(page, 0x1000, PAGE_READONLY, &old);
        return EXCEPTION_CONTINUE_EXECUTION;
    }
    if (x->ExceptionCode != EXCEPTION_ACCESS_VIOLATION || x->NumberParameters < 2 || x->ExceptionInformation[0] != 1 ||
        (x->ExceptionInformation[1] & ~0xfff) != (ULONG_PTR)page)
        return EXCEPTION_CONTINUE_SEARCH;
    if ((x->ExceptionInformation[1] & ~3) == g_watch && g_watch_n++ < 16) {
        sprintf(buf, "WATCH write by %08x\n", e->ContextRecord->Eip);
        out(buf);
        walk((void **)e->ContextRecord->Ebp);
    }
    VirtualProtect(page, 0x1000, PAGE_READWRITE, &old);
    e->ContextRecord->EFlags |= 0x100;
    return EXCEPTION_CONTINUE_EXECUTION;
}

/* Milestones (build.py MARKS): the first byte of each function is an int3; a hit logs
   "<label> <addr> <ms since start>", puts the byte back and resumes there. A label
   "NAME@DEP#n" only counts hits once DEP has fired and logs NAME at the n-th one (the int3 is
   re-armed after each hit by a single step), so it also counts frames: dump() logs "MARKCOUNT".
   E.g. FIRST_PRESENT@FIRST_FRAME#2 on the frame-end present 0x637290: its 2nd call after
   FIRST_FRAME means the first present has returned. */
typedef struct { unsigned char *fn; const char *label; } Mark;
extern Mark gta_marks[];
static unsigned char g_mark_byte[16];
static int g_mark_fired[16], g_mark_rearm = -1;
static DWORD g_t0;
static int mark_index(const char *name, int len)
{
    int i;
    for (i = 0; gta_marks[i].fn && i < 16; i++)
        if (!strncmp(gta_marks[i].label, name, len) && (gta_marks[i].label[len] == 0 || gta_marks[i].label[len] == '@'))
            return i;
    return -1;
}
static void set_byte(unsigned char *f, unsigned char v)
{
    DWORD old;
    VirtualProtect(f, 1, PAGE_EXECUTE_READWRITE, &old);
    *f = v;
    VirtualProtect(f, 1, old, &old);
    FlushInstructionCache(GetCurrentProcess(), f, 1);
}
static LONG WINAPI on_mark(EXCEPTION_POINTERS *e)
{
    char buf[128];
    int i;
    if (e->ExceptionRecord->ExceptionCode == EXCEPTION_SINGLE_STEP && g_mark_rearm >= 0) {
        set_byte(gta_marks[g_mark_rearm].fn, 0xcc);
        g_mark_rearm = -1;
        return EXCEPTION_CONTINUE_EXECUTION;
    }
    if (e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT)
        return EXCEPTION_CONTINUE_SEARCH;
    for (i = 0; gta_marks[i].fn && i < 16; i++) {
        unsigned char *f = gta_marks[i].fn;
        const char *l = gta_marks[i].label, *at = strchr(l, '@');
        if (f != (unsigned char *)e->ExceptionRecord->ExceptionAddress || *f != 0xcc)
            continue;
        set_byte(f, g_mark_byte[i]);
        e->ContextRecord->Eip = (DWORD)f;
        if (at) {
            const char *hash = strchr(at, '#');
            int dep = mark_index(at + 1, hash ? (int)(hash - at - 1) : (int)strlen(at + 1));
            int nth = hash ? atoi(hash + 1) : 1;
            if (dep < 0 || g_mark_fired[dep]) {
                if (++g_mark_hits[i] == nth) {
                    g_mark_fired[i] = 1;
                    sprintf(buf, "%.*s %08x %u\n", (int)(at - l), l, (unsigned)f, (unsigned)(GetTickCount() - g_t0));
                    out(buf);
                }
            }
            g_mark_rearm = i; /* keep counting: put the int3 back after this instruction */
            e->ContextRecord->EFlags |= 0x100;
            return EXCEPTION_CONTINUE_EXECUTION;
        }
        g_mark_fired[i] = 1;
        g_mark_hits[i]++;
        sprintf(buf, "%s %08x %u\n", l, (unsigned)f, (unsigned)(GetTickCount() - g_t0));
        out(buf);
        return EXCEPTION_CONTINUE_EXECUTION;
    }
    return EXCEPTION_CONTINUE_SEARCH;
}

static void mark_counts(void)
{
    char buf[96];
    int i;
    for (i = 0; gta_marks[i].fn && i < 16; i++)
        if (strchr(gta_marks[i].label, '@')) {
            sprintf(buf, "MARKCOUNT %.*s %d %u\n", (int)(strchr(gta_marks[i].label, '@') - gta_marks[i].label),
                    gta_marks[i].label, g_mark_hits[i], (unsigned)(GetTickCount() - g_t0));
            out(buf);
        }
}

static int __cdecl rt_init(void)
{
    char v[16];
    g_t0 = GetTickCount();
    out("START\n");
    {
        int i;
        DWORD old;
        AddVectoredExceptionHandler(1, on_mark);
        for (i = 0; gta_marks[i].fn && i < 16; i++) {
            g_mark_byte[i] = *gta_marks[i].fn;
            VirtualProtect(gta_marks[i].fn, 1, PAGE_EXECUTE_READWRITE, &old);
            *gta_marks[i].fn = 0xcc;
            VirtualProtect(gta_marks[i].fn, 1, old, &old);
        }
    }
    SetUnhandledExceptionFilter(on_crash);
    _set_invalid_parameter_handler(on_invalid_param);
    if (GetEnvironmentVariableA("GTA_WATCHDOG", v, sizeof v) && atoi(v) > 0) {
        DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &g_main, 0, FALSE,
                        DUPLICATE_SAME_ACCESS);
        CreateThread(NULL, 0, watchdog, (void *)(size_t)atoi(v), 0, NULL);
    }
    if (GetEnvironmentVariableA("GTA_STALL", v, sizeof v) && atoi(v) > 0) {
        if (!g_main)
            DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &g_main, 0, FALSE,
                            DUPLICATE_SAME_ACCESS);
        g_present_mark = mark_index("FIRST_PRESENT", 13);
        CreateThread(NULL, 0, stall_watch, (void *)(size_t)atoi(v), 0, NULL);
    }
    if (GetEnvironmentVariableA("GTA_FPE", v, sizeof v) && atoi(v) > 0 && g_main)
        CreateThread(NULL, 0, fpe_watch, NULL, 0, NULL);
    {
        char pv[64];
        if (GetEnvironmentVariableA("GTA_POLL", pv, sizeof pv) && strchr(pv, '=')) {
            g_poll = (unsigned *)strtoul(pv, NULL, 16);
            g_poll_val = strtoul(strchr(pv, '=') + 1, NULL, 16);
            if (strchr(pv, '@')) { /* "@armaddr:min": only once the dword at armaddr is >= min */
                g_poll_arm = (unsigned *)strtoul(strchr(pv, '@') + 1, NULL, 16);
                g_poll_arm_min = strchr(pv, ':') ? strtoul(strchr(pv, ':') + 1, NULL, 16) : 1;
            }
            CreateThread(NULL, 0, poller, NULL, 0, NULL);
        }
    }
    if (GetEnvironmentVariableA("GTA_WATCH", v, sizeof v)) {
        DWORD old;
        g_watch = strtoul(v, NULL, 16) & ~3;
        AddVectoredExceptionHandler(1, on_watch);
        VirtualProtect((void *)(g_watch & ~0xfff), 0x1000, PAGE_READONLY, &old);
    }
    if (GetEnvironmentVariableA("GTA_STATE", v, sizeof v)) {
        g_state = strtoul(v, NULL, 16);
        CreateThread(NULL, 0, stater, NULL, 0, NULL);
    }
    if (GetEnvironmentVariableA("GTA_AUTOKEYS", g_keys, sizeof g_keys)) {
        CreateThread(NULL, 0, autokeys, NULL, 0, NULL);
        CreateThread(NULL, 0, park_cursor, NULL, 0, NULL);
    }
    return 0;
}

/* .CRT$XCT sorts before .CRT$XCU: runs before every C++ initializer */
#pragma section(".CRT$XCT", read)
__declspec(allocate(".CRT$XCT")) static int (__cdecl *rt_init_p)(void) = rt_init;

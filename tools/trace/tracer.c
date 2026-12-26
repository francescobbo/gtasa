/* Coverage tracer: runs the original gta-sa.exe under a minimal Win32 debugger and logs each
   function's first execution. Usage (see tools/trace/run.py, which prepares the address list):
     tracer.exe <addrs.txt> <log.txt> <timeout_s> <keys|-> <exe> [args]
   addrs.txt: one hex address per line; an int3 is planted at each when the process is created.
   log: "addr\tms\ttid" per first hit; lines starting with '#' are events (keys, marks, threads, exit).
   keys: GTA_AUTOKEYS syntax (tools/exe/runtime.c): "wait:8000,enter,wait:1500,enter".
   A file "<log>.mark" appearing during the run is logged as "#MARK <ms> <its first line>" and deleted. */
#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(lib, "user32.lib")

#define MAXBP 65536
static DWORD g_addr[MAXBP];
static BYTE g_orig[MAXBP], g_done[MAXBP];
static int g_n, g_hits;
static FILE *g_log;
static CRITICAL_SECTION g_cs;
static DWORD g_t0, g_pid;
static char g_keys[1024], g_mark[MAX_PATH];

static DWORD ms(void) { return GetTickCount() - g_t0; }

static void logf(const char *fmt, ...)
{
    va_list a;
    va_start(a, fmt);
    EnterCriticalSection(&g_cs);
    vfprintf(g_log, fmt, a);
    fflush(g_log);
    LeaveCriticalSection(&g_cs);
    va_end(a);
}

static int cmp(const void *a, const void *b)
{
    DWORD x = *(const DWORD *)a, y = *(const DWORD *)b;
    return x < y ? -1 : x > y;
}

static int find(DWORD a)
{
    int lo = 0, hi = g_n - 1;
    while (lo <= hi) {
        int m = (lo + hi) / 2;
        if (g_addr[m] == a)
            return m;
        if (g_addr[m] < a)
            lo = m + 1;
        else
            hi = m - 1;
    }
    return -1;
}

static void plant(HANDLE p)
{
    int i, ok = 0;
    BYTE cc = 0xcc;
    DWORD old;
    VirtualProtectEx(p, (void *)g_addr[0], g_addr[g_n - 1] - g_addr[0] + 1, PAGE_EXECUTE_READWRITE, &old);
    for (i = 0; i < g_n; i++) {
        SIZE_T k;
        if (ReadProcessMemory(p, (void *)g_addr[i], &g_orig[i], 1, &k) &&
            WriteProcessMemory(p, (void *)g_addr[i], &cc, 1, &k))
            ok++;
        else
            g_done[i] = 1;
    }
    FlushInstructionCache(p, NULL, 0);
    logf("#PLANTED %d of %d\t%u\n", ok, g_n, ms());
}

static BOOL CALLBACK find_wnd(HWND h, LPARAM l)
{
    DWORD pid;
    GetWindowThreadProcessId(h, &pid);
    if (pid != g_pid || !IsWindowVisible(h))
        return TRUE;
    *(HWND *)l = h;
    return FALSE;
}

/* Same input path as runtime.c's GTA_AUTOKEYS: posted WM_KEYDOWN/UP, cursor parked at the corner. */
static DWORD WINAPI autokeys(void *unused)
{
    static const struct { const char *name; UINT vk; int ext; } names[] = {
        {"enter", VK_RETURN, 0}, {"esc", VK_ESCAPE, 0}, {"space", VK_SPACE, 0}, {"up", VK_UP, 1},
        {"down", VK_DOWN, 1}, {"left", VK_LEFT, 1}, {"right", VK_RIGHT, 1}};
    char *t, *ctx;
    HWND w = NULL;
    for (t = strtok_s(g_keys, ",", &ctx); t; t = strtok_s(NULL, ",", &ctx)) {
        int i;
        LPARAM l;
        POINT pt = {0, 0};
        if (!strncmp(t, "wait:", 5)) {
            DWORD end = GetTickCount() + atoi(t + 5);
            while ((int)(end - GetTickCount()) > 0) {
                if (w && ClientToScreen(w, &pt))
                    SetCursorPos(pt.x, pt.y);
                pt.x = pt.y = 0;
                Sleep(50);
                if (!w)
                    EnumWindows(find_wnd, (LPARAM)&w);
            }
            continue;
        }
        for (i = 0; i < sizeof names / sizeof *names && strcmp(t, names[i].name); i++)
            ;
        if (i == sizeof names / sizeof *names) {
            logf("#KEY unknown %s\t%u\n", t, ms());
            continue;
        }
        while (!w) {
            EnumWindows(find_wnd, (LPARAM)&w);
            if (!w)
                Sleep(100);
        }
        logf("#KEY %s\t%u\n", t, ms());
        l = 1 | (MapVirtualKeyA(names[i].vk, 0) << 16) | (names[i].ext << 24);
        PostMessageA(w, WM_KEYDOWN, names[i].vk, l);
        Sleep(100);
        PostMessageA(w, WM_KEYUP, names[i].vk, l | 0xc0000000);
    }
    logf("#KEYS done\t%u\n", ms());
    return 0;
}

static void check_mark(void)
{
    char line[256] = "";
    FILE *f = fopen(g_mark, "r");
    if (!f)
        return;
    fgets(line, sizeof line, f);
    fclose(f);
    line[strcspn(line, "\r\n")] = 0;
    DeleteFileA(g_mark);
    logf("#MARK %s\t%u\n", line, ms());
}

int main(int argc, char **argv)
{
    STARTUPINFOA si = {sizeof si};
    PROCESS_INFORMATION pi;
    DEBUG_EVENT ev;
    char cmd[2048], dir[MAX_PATH], *slash, line[64];
    FILE *f;
    DWORD timeout;
    int i, done = 0;

    if (argc < 6) {
        fprintf(stderr, "usage: tracer addrs.txt log.txt timeout_s keys|- exe [args]\n");
        return 2;
    }
    InitializeCriticalSection(&g_cs);
    if (!(f = fopen(argv[1], "r")))
        return fprintf(stderr, "cannot open %s\n", argv[1]), 2;
    while (g_n < MAXBP && fgets(line, sizeof line, f))
        if (line[0] != '#' && (g_addr[g_n] = strtoul(line, NULL, 16)))
            g_n++;
    fclose(f);
    if (!g_n)
        return fprintf(stderr, "no addresses\n"), 2;
    qsort(g_addr, g_n, sizeof *g_addr, cmp);
    if (!(g_log = fopen(argv[2], "w")))
        return fprintf(stderr, "cannot write %s\n", argv[2]), 2;
    sprintf(g_mark, "%s.mark", argv[2]);
    DeleteFileA(g_mark);
    timeout = atoi(argv[3]) * 1000;
    strncpy(g_keys, argv[4], sizeof g_keys - 1);

    sprintf(cmd, "\"%s\"", argv[5]);
    for (i = 6; i < argc; i++)
        strcat(strcat(cmd, " "), argv[i]);
    GetFullPathNameA(argv[5], sizeof dir, dir, NULL);
    if ((slash = strrchr(dir, '\\')) != NULL)
        *slash = 0;
    g_t0 = GetTickCount();
    if (!CreateProcessA(NULL, cmd, NULL, NULL, FALSE, DEBUG_ONLY_THIS_PROCESS, NULL, dir, &si, &pi))
        return fprintf(stderr, "CreateProcess failed: %lu\n", GetLastError()), 1;
    g_pid = pi.dwProcessId;
    DebugSetProcessKillOnExit(TRUE);
    logf("#START %s\t%u\n", cmd, ms());
    if (strcmp(g_keys, "-"))
        CloseHandle(CreateThread(NULL, 0, autokeys, NULL, 0, NULL));

    while (!done) {
        DWORD cont = DBG_CONTINUE;
        if (ms() > timeout) {
            logf("#TIMEOUT %u hits\t%u\n", g_hits, ms());
            TerminateProcess(pi.hProcess, 0xdead);
            timeout = 0xffffffff; /* keep draining events until EXIT_PROCESS */
        }
        if (!WaitForDebugEvent(&ev, 200)) {
            check_mark();
            continue;
        }
        switch (ev.dwDebugEventCode) {
        case CREATE_PROCESS_DEBUG_EVENT:
            plant(pi.hProcess);
            if (ev.u.CreateProcessInfo.hFile)
                CloseHandle(ev.u.CreateProcessInfo.hFile);
            break;
        case CREATE_THREAD_DEBUG_EVENT:
            logf("#THREAD %lu start %08x\t%u\n", ev.dwThreadId, (DWORD)ev.u.CreateThread.lpStartAddress, ms());
            break;
        case EXIT_THREAD_DEBUG_EVENT:
            logf("#THREADEXIT %lu\t%u\n", ev.dwThreadId, ms());
            break;
        case LOAD_DLL_DEBUG_EVENT:
            if (ev.u.LoadDll.hFile)
                CloseHandle(ev.u.LoadDll.hFile);
            break;
        case EXIT_PROCESS_DEBUG_EVENT:
            logf("#EXIT %lx %u hits\t%u\n", ev.u.ExitProcess.dwExitCode, g_hits, ms());
            done = 1;
            break;
        case EXCEPTION_DEBUG_EVENT: {
            EXCEPTION_RECORD *x = &ev.u.Exception.ExceptionRecord;
            DWORD a = (DWORD)x->ExceptionAddress;
            int k = x->ExceptionCode == EXCEPTION_BREAKPOINT ? find(a) : -1;
            if (k >= 0) {
                /* a second thread may have trapped on the same int3 before it was restored: rewind it too */
                HANDLE t = OpenThread(THREAD_GET_CONTEXT | THREAD_SET_CONTEXT, FALSE, ev.dwThreadId);
                CONTEXT c;
                SIZE_T n;
                c.ContextFlags = CONTEXT_CONTROL;
                if (!g_done[k]) {
                    WriteProcessMemory(pi.hProcess, (void *)a, &g_orig[k], 1, &n);
                    FlushInstructionCache(pi.hProcess, (void *)a, 1);
                    g_done[k] = 1;
                    g_hits++;
                    logf("%06x\t%u\t%lu\n", a, ms(), ev.dwThreadId);
                }
                if (t && GetThreadContext(t, &c) && c.Eip == a + 1) {
                    c.Eip = a;
                    SetThreadContext(t, &c);
                }
                if (t)
                    CloseHandle(t);
            } else {
                static int seen_loader_bp, nexc;
                if (x->ExceptionCode == EXCEPTION_BREAKPOINT && !seen_loader_bp) {
                    seen_loader_bp = 1; /* the loader's initial breakpoint */
                } else {
                    cont = DBG_EXCEPTION_NOT_HANDLED; /* the game's own (or a crash): let it see it */
                    if (nexc++ < 1000)
                        logf("#EXC %08lx at %08x first=%lu\t%u\n", x->ExceptionCode, a, ev.u.Exception.dwFirstChance, ms());
                }
            }
            break;
        }
        case OUTPUT_DEBUG_STRING_EVENT: {
            char s[256] = "";
            SIZE_T n, len = ev.u.DebugString.nDebugStringLength;
            if (!ev.u.DebugString.fUnicode && len) {
                if (len > sizeof s - 1)
                    len = sizeof s - 1;
                ReadProcessMemory(pi.hProcess, ev.u.DebugString.lpDebugStringData, s, len, &n);
                s[len] = 0;
                s[strcspn(s, "\r\n")] = 0;
                logf("#ODS %s\t%u\n", s, ms());
            }
            break;
        }
        }
        ContinueDebugEvent(ev.dwProcessId, ev.dwThreadId, cont);
    }
    fclose(g_log);
    return 0;
}

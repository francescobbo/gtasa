// Entry point of the macOS build: the game's own WinMain (0x77ce70, src/platform/unit_77c230.cpp) does the rest.
#include "platform.h"
#include <execinfo.h>
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/ucontext.h>
#include <string.h>
#include <unistd.h>

// A crash prints the faulting address and the call stack to stderr (a run under lldb is too slow to reach some
// crashes), then takes the default action (the crash report, the exit status).
static void PortCrashHandler(int sig, siginfo_t* info, void* context) {
    char msg[160];
    int n = snprintf(msg, sizeof msg, "[port] CRASH signal %d at address %p\n", sig, info ? info->si_addr : nullptr);
    write(2, msg, (size_t)n);
#if defined(__arm64__)
    if (context) {  // the faulting instruction: a leaf function has no frame of its own in the stack below
        const ucontext_t* uc = (const ucontext_t*)context;
        void* pc = (void*)uc->uc_mcontext->__ss.__pc;
        n = snprintf(msg, sizeof msg, "[port] CRASH pc %p lr %p\n", pc, (void*)uc->uc_mcontext->__ss.__lr);
        write(2, msg, (size_t)n);
        backtrace_symbols_fd(&pc, 1, 2);
    }
#endif
    void* frames[48];
    int k = backtrace(frames, 48);
    backtrace_symbols_fd(frames, k, 2);
    signal(sig, SIG_DFL);
    raise(sig);
}
static void PortInstallCrashHandler() {
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_sigaction = PortCrashHandler;
    sa.sa_flags = SA_SIGINFO | SA_ONSTACK;
    static char altStack[1 << 16];  // a stack overflow still reports
    stack_t ss = {altStack, sizeof altStack, 0};
    sigaltstack(&ss, nullptr);
    for (int sig : {SIGSEGV, SIGBUS, SIGILL, SIGFPE, SIGABRT}) sigaction(sig, &sa, nullptr);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow);
void PortSetCommandLine(int argc, char** argv);
extern "C" void gta_port_run_initializers(); // game_initializers.cpp (initializers.py)

int main(int argc, char** argv) {
    if (!getenv("GTA_NOCRASHHANDLER")) PortInstallCrashHandler();
    PortSetCommandLine(argc, argv);
    gta_port_run_initializers(); // the original's _initterm runs these before WinMain
    LPSTR cmd = GetCommandLineA();
    while (*cmd && *cmd != ' ')  // WinMain's lpCmdLine excludes the program name
        cmd++;
    while (*cmd == ' ')
        cmd++;
    return WinMain(GetModuleHandleA(NULL), NULL, cmd, SW_SHOWNORMAL);
}

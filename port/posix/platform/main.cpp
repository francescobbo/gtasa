// Entry point of the macOS build: the game's own WinMain (0x77ce70, src/platform/WinMain.cpp) does the rest.
#include "platform.h"
#include <execinfo.h>
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/ucontext.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <limits.h>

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

// --game-dir <path> (or --game-dir=<path>, or GTA_GAME_DIR): the folder with the game's data (models/, data/,
// audio/, ...). The game takes its root from the working directory at start (gCurrentDir, 0xbfedc0), so main()
// changes into the folder before anything else runs. The option is removed from the game's command line.
// gCurrentDir holds 128 bytes and the game appends subfolders to it: a long path is refused.
static const size_t kMaxGameDir = 96;

static void PortUsage(const char* argv0) {
    fprintf(stderr, "usage: %s [--game-dir <path>] [game options]\n"
                    "  --game-dir <path>  the GTA San Andreas folder (default: GTA_GAME_DIR, else the current directory)\n",
            argv0);
}

// Returns false on a bad option (the message is printed).
static bool PortTakeGameDir(int& argc, char** argv) {
    const char* dir = getenv("GTA_GAME_DIR");
    int out = 1;
    for (int i = 1; i < argc; i++) {
        const char* a = argv[i];
        if (!strcmp(a, "--game-dir")) {
            if (i + 1 >= argc) {
                fprintf(stderr, "[port] --game-dir needs a path\n");
                PortUsage(argv[0]);
                return false;
            }
            dir = argv[++i];
        } else if (!strncmp(a, "--game-dir=", 11)) {
            dir = a + 11;
        } else if (!strcmp(a, "--help") || !strcmp(a, "-h")) {
            PortUsage(argv[0]);
            exit(0);
        } else {
            argv[out++] = argv[i];
        }
    }
    argc = out;
    argv[argc] = nullptr;
    if (!dir || !*dir)
        return true;  // the current directory, as before
    char full[PATH_MAX];
    if (!realpath(dir, full)) {
        fprintf(stderr, "[port] game folder %s: %s\n", dir, strerror(errno));
        return false;
    }
    if (strlen(full) > kMaxGameDir) {
        fprintf(stderr, "[port] game folder path is too long for the game (%zu bytes, at most %zu): %s\n"
                        "       use a shorter path or a symlink to it\n",
                strlen(full), kMaxGameDir, full);
        return false;
    }
    if (chdir(full)) {
        fprintf(stderr, "[port] game folder %s: %s\n", full, strerror(errno));
        return false;
    }
    if (access(port::Path("data\\gta.dat").c_str(), F_OK) != 0)  // any case, as the game opens it
        fprintf(stderr, "[port] warning: %s has no data/gta.dat; is it the game folder?\n", full);
    return true;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow);
void PortSetCommandLine(int argc, char** argv);
extern "C" void gta_port_run_initializers(); // game_initializers.cpp (initializers.py)

int main(int argc, char** argv) {
    if (!getenv("GTA_NOCRASHHANDLER")) PortInstallCrashHandler();
    if (!PortTakeGameDir(argc, argv))
        return 2;
    PortSetCommandLine(argc, argv);
    gta_port_run_initializers(); // the original's _initterm runs these before WinMain
    LPSTR cmd = GetCommandLineA();
    while (*cmd && *cmd != ' ')  // WinMain's lpCmdLine excludes the program name
        cmd++;
    while (*cmd == ' ')
        cmd++;
    return WinMain(GetModuleHandleA(NULL), NULL, cmd, SW_SHOWNORMAL);
}

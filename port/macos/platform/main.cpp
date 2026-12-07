// Entry point of the macOS build: the game's own WinMain (0x77ce70, src/platform/unit_77c230.cpp) does the rest.
#include "platform.h"

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow);
void PortSetCommandLine(int argc, char** argv);

int main(int argc, char** argv) {
    PortSetCommandLine(argc, argv);
    LPSTR cmd = GetCommandLineA();
    while (*cmd && *cmd != ' ')  // WinMain's lpCmdLine excludes the program name
        cmd++;
    while (*cmd == ' ')
        cmd++;
    return WinMain(GetModuleHandleA(NULL), NULL, cmd, SW_SHOWNORMAL);
}

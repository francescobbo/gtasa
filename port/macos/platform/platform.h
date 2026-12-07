// Internal header of the macOS platform layer: the Win32 / DirectX / QuickTime surface that src/ calls,
// implemented on POSIX (and SDL3 later). Not included by src/.
#pragma once
#include <windows.h>

#include <string>

namespace port {

// Every kernel object a HANDLE can name. A HANDLE is a pointer to one of these.
struct Object {
    enum Kind { File, Find, Thread, Event, Semaphore, Mutex } kind;
    explicit Object(Kind k) : kind(k) {}
    virtual ~Object() {}
};

// A Windows path ("models\\gta3.img", "C:\\Users\\...") as a POSIX path: backslashes become slashes and
// a drive letter is dropped. The game folder is the working directory, as on Windows.
std::string Path(const char* winPath);

// errno -> Win32 error code, for SetLastError.
DWORD ErrorFromErrno(int e);

// A call this layer does not implement yet: stops the game with the API's name and the phase that brings it.
[[noreturn]] void Unimplemented(const char* api, const char* phase);

}  // namespace port

#define PORT_UNIMPLEMENTED(phase) port::Unimplemented(__func__, phase)

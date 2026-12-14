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

// A window (HWND points to one). The SDL window behind it is made by librw's GL3 backend at RwEngineStart
// (port/posix/rw/rwapi.cpp), which opens on the window the game created.
struct Window {
    WNDPROC proc = nullptr;
    std::string title;
    int x = 0, y = 0, width = 640, height = 480;
    DWORD style = 0;
    bool visible = false;
    void* sdl = nullptr;  // SDL_Window*
};
Window* WindowFrom(HWND h);

// input.cpp: SDL's events as window messages for the game's one window, the autokeys (GTA_AUTOKEYS)
void InputSetMainWindow(HWND h);
HWND InputMainWindow();
bool InputNextMessage(MSG* msg, bool remove);
void InputPost(HWND h, UINT msg, WPARAM w, LPARAM l);

// A Windows path ("models\\gta3.img", "C:\\Users\\...") as a POSIX path: backslashes become slashes and
// a drive letter is dropped. The game folder is the working directory, as on Windows.
std::string Path(const char* winPath);

// movie.cpp: the intro movies. A DirectShow filter graph (CoCreateInstance(CLSID_FilterGraph)) played with FFmpeg;
// MovieTick is called by the message loop and draws the frame that is due through MovieDrawHook (d3d/movie_draw.cpp).
bool MovieCreateGraph(REFCLSID clsid, REFIID iid, void** out);
void MovieTick();
extern void (*MovieDrawHook)(const unsigned char* rgba, int w, int h);

// errno -> Win32 error code, for SetLastError.
DWORD ErrorFromErrno(int e);

// A call this layer does not implement yet: stops the game with the API's name and the phase that brings it.
[[noreturn]] void Unimplemented(const char* api, const char* phase);

}  // namespace port

#define PORT_UNIMPLEMENTED(phase) port::Unimplemented(__func__, phase)

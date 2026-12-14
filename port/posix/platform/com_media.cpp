// COM, WinSock and QuickTime on macOS.
// - COM: no classes are registered. CoCreateInstance fails as on a Windows machine without the component; the
//   callers check FAILED() (user-track shortcuts, the DirectShow intro movies) and carry on without it.
// - WinSock: BSD sockets need no start-up.
// - QuickTime: not on arm64. InitializeQTML fails as when QuickTime is not installed, so CAEQTDecoder is not used;
//   the Memory Manager calls are real (plain heap blocks), the Movie Toolbox ones stop if reached.
#include "platform.h"

#include <objbase.h>

#include "../../../include/qtml_min.h"

#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// ---- COM ----
static thread_local int tComInits = 0;

extern "C" {

HRESULT CoInitialize(LPVOID) { return tComInits++ ? S_FALSE : S_OK; }
HRESULT CoInitializeEx(LPVOID, DWORD) { return tComInits++ ? S_FALSE : S_OK; }
void CoUninitialize(void) {
    if (tComInits)
        tComInits--;
}
HRESULT CoCreateInstance(REFCLSID clsid, LPUNKNOWN, DWORD, REFIID iid, LPVOID* out) {
    if (out)
        *out = NULL;
    if (out && port::MovieCreateGraph(clsid, iid, out))  // the DirectShow filter graph of the intro movies
        return S_OK;
    return (HRESULT)0x80040154;  // REGDB_E_CLASSNOTREG
}

// ---- WinSock (ws2_32) ----
int WSAStartup(int version, void* data) {
    if (data)
        memset(data, 0, 400);  // sizeof(WSADATA) on Win32
    (void)version;
    return 0;
}
int WSACleanup() { return 0; }
int closesocket(int s) { return close(s); }

// ---- QuickTime: Memory Manager ----
// A Handle points at a master pointer; the block's size sits in front of the block.
static thread_local OSErr tMemErr = 0;

Ptr NewPtr(Size size) {
    Size* p = (Size*)malloc(sizeof(Size) + (size_t)size);
    tMemErr = p ? 0 : -108;  // memFullErr
    if (!p)
        return NULL;
    *p = size;
    return (Ptr)(p + 1);
}
void DisposePtr(Ptr p) {
    if (p)
        free((Size*)p - 1);
}
Handle NewHandle(Size size) {
    Ptr* master = (Ptr*)malloc(sizeof(Ptr));
    if (!master) {
        tMemErr = -108;
        return NULL;
    }
    *master = NewPtr(size);
    if (!*master) {
        free(master);
        return NULL;
    }
    return master;
}
Size GetHandleSize(Handle h) { return h && *h ? ((Size*)*h)[-1] : 0; }
void HLock(Handle) {}  // blocks never move here
void HUnlock(Handle) {}
void MoveHHi(Handle) {}
void DisposeHandle(Handle h) {
    if (!h)
        return;
    DisposePtr(*h);
    free(h);
}
OSErr MemError() { return tMemErr; }
void BlockMoveData(const void* src, void* dst, Size size) { memmove(dst, src, (size_t)size); }

// ---- QuickTime: QTML / Movie Toolbox / Sound Converter ----
OSErr InitializeQTML(long) { return -2093; }  // qtmlDllLoadErr: QuickTime is not installed
void TerminateQTML() {}
OSErr EnterMovies() { return -2093; }
void ExitMovies() {}
OSErr GetMoviesError() { return -2093; }

#define QT_UNREACHABLE PORT_UNIMPLEMENTED("QuickTime: unreachable after InitializeQTML fails")
OSErr NativePathNameToFSSpec(char*, FSSpec*, long) { QT_UNREACHABLE; }
OSErr QT_852280(FSSpec*, void*) { QT_UNREACHABLE; }
OSErr OpenMovieFile(const FSSpec*, short*, char) { QT_UNREACHABLE; }
OSErr CloseMovieFile(short) { QT_UNREACHABLE; }
OSErr NewMovieFromFile(Movie*, short, short*, unsigned char*, short, Boolean*) { QT_UNREACHABLE; }
void DisposeMovie(Movie) { QT_UNREACHABLE; }
Track GetMovieIndTrackType(Movie, long, OSType, long) { QT_UNREACHABLE; }
Media GetTrackMedia(Track) { QT_UNREACHABLE; }
TimeValue GetMediaDuration(Media) { QT_UNREACHABLE; }
void GetMediaSampleDescription(Media, long, SoundDescriptionHandle) { QT_UNREACHABLE; }
OSErr GetMediaSample(Media, Handle, long, int*, TimeValue, TimeValue*, TimeValue*, SoundDescriptionHandle, long*,
                     long, int*, short*) {
    QT_UNREACHABLE;
}
OSErr GetSoundDescriptionExtension(SoundDescriptionHandle, Handle*, OSType) { QT_UNREACHABLE; }
OSErr SoundConverterOpen(const SoundComponentData*, const SoundComponentData*, SoundConverter*) { QT_UNREACHABLE; }
OSErr SoundConverterClose(SoundConverter) { QT_UNREACHABLE; }
OSErr SoundConverterBeginConversion(SoundConverter) { QT_UNREACHABLE; }
OSErr SoundConverterSetInfo(SoundConverter, OSType, void*) { QT_UNREACHABLE; }
OSErr SoundConverterFillBuffer(SoundConverter, SoundConverterFillBufferDataUPP, void*, void*, unsigned long,
                               unsigned int*, unsigned int*, unsigned int*) {
    QT_UNREACHABLE;
}

}  // extern "C"

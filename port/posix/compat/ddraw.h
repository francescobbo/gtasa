// DirectDraw is only used to ask for video memory; minimal surface for the macOS build.
#pragma once
#include "windows.h"
#define DD_OK S_OK
#define DDSCAPS_TEXTURE 0x1000
#define DDSCAPS_VIDEOMEMORY 0x4000
#define DDSCAPS_LOCALVIDMEM 0x10000000
typedef struct _DDSCAPS2 { DWORD dwCaps, dwCaps2, dwCaps3, dwCaps4; } DDSCAPS2, *LPDDSCAPS2;
struct IDirectDraw7 : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetAvailableVidMem(LPDDSCAPS2 caps, LPDWORD total, LPDWORD free) = 0;
};
typedef IDirectDraw7* LPDIRECTDRAW7;
extern "C" const GUID IID_IDirectDraw7;
extern "C" HRESULT DirectDrawCreateEx(GUID* guid, LPVOID* dd, REFIID iid, IUnknown* outer);

// macOS port: IDirect3D9, the adapter queries the game makes itself (0x77a130 FindRefreshRate: the display modes
// of the adapter). The device is RW's (the D3D9 driver in port/posix/rw makes it); CreateDevice is not offered.
// One adapter, the main display; its modes are SDL's fullscreen modes, in every 16/32-bit back buffer format.
#include "platform.h"

#include <d3d9.h>
#include <SDL3/SDL.h>

#include <atomic>
#include <vector>

const void* RwD3D9GetCaps();  // port/posix/rw/rw_internals.cpp: the RW device's caps

namespace {

std::vector<D3DDISPLAYMODE> Modes(D3DFORMAT fmt) {
    std::vector<D3DDISPLAYMODE> out;
    if (fmt != D3DFMT_X8R8G8B8 && fmt != D3DFMT_R5G6B5 && fmt != D3DFMT_A8R8G8B8) return out;
    if (!SDL_WasInit(SDL_INIT_VIDEO) && !SDL_InitSubSystem(SDL_INIT_VIDEO)) return out;
    int n = 0;
    SDL_DisplayMode** m = SDL_GetFullscreenDisplayModes(SDL_GetPrimaryDisplay(), &n);
    if (m) {
        for (int i = 0; i < n; i++) {
            UINT hz = m[i]->refresh_rate > 0 ? (UINT)(m[i]->refresh_rate + 0.5f) : 60;
            D3DDISPLAYMODE d = {(UINT)m[i]->w, (UINT)m[i]->h, hz, fmt};
            bool dup = false;
            for (auto& o : out) dup |= o.Width == d.Width && o.Height == d.Height && o.RefreshRate == d.RefreshRate;
            if (!dup) out.push_back(d);
        }
        SDL_free(m);
    }
    return out;
}

struct Direct3D final : IDirect3D9 {
    std::atomic<ULONG> refs{1};
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID, void** out) override {
        *out = nullptr;
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs; }
    ULONG STDMETHODCALLTYPE Release() override {
        ULONG r = --refs;
        if (!r) delete this;
        return r;
    }
    HRESULT STDMETHODCALLTYPE RegisterSoftwareDevice(void*) override { return D3DERR_INVALIDCALL; }
    UINT STDMETHODCALLTYPE GetAdapterCount() override { return 1; }
    // the game does not ask (compat/d3d9.h leaves the struct incomplete)
    HRESULT STDMETHODCALLTYPE GetAdapterIdentifier(UINT, DWORD, D3DADAPTER_IDENTIFIER9*) override { return D3DERR_NOTAVAILABLE; }
    UINT STDMETHODCALLTYPE GetAdapterModeCount(UINT a, D3DFORMAT f) override { return a ? 0 : (UINT)Modes(f).size(); }
    HRESULT STDMETHODCALLTYPE EnumAdapterModes(UINT a, D3DFORMAT f, UINT i, D3DDISPLAYMODE* m) override {
        std::vector<D3DDISPLAYMODE> v = a ? std::vector<D3DDISPLAYMODE>() : Modes(f);
        if (i >= v.size()) return D3DERR_INVALIDCALL;
        *m = v[i];
        return D3D_OK;
    }
    HRESULT STDMETHODCALLTYPE GetAdapterDisplayMode(UINT a, D3DDISPLAYMODE* m) override {
        if (a || (!SDL_WasInit(SDL_INIT_VIDEO) && !SDL_InitSubSystem(SDL_INIT_VIDEO))) return D3DERR_INVALIDCALL;
        const SDL_DisplayMode* d = SDL_GetDesktopDisplayMode(SDL_GetPrimaryDisplay());
        if (!d) return D3DERR_INVALIDCALL;
        *m = {(UINT)d->w, (UINT)d->h, d->refresh_rate > 0 ? (UINT)(d->refresh_rate + 0.5f) : 60, D3DFMT_X8R8G8B8};
        return D3D_OK;
    }
    HRESULT STDMETHODCALLTYPE CheckDeviceType(UINT, D3DDEVTYPE, D3DFORMAT, D3DFORMAT, BOOL) override { return D3D_OK; }
    HRESULT STDMETHODCALLTYPE CheckDeviceFormat(UINT, D3DDEVTYPE, D3DFORMAT, DWORD, D3DRESOURCETYPE, D3DFORMAT) override {
        return D3D_OK;  // the GL device takes every format RW creates (d3d/resources.cpp converts on upload)
    }
    HRESULT STDMETHODCALLTYPE CheckDeviceMultiSampleType(UINT, D3DDEVTYPE, D3DFORMAT, BOOL, D3DMULTISAMPLE_TYPE t,
                                                         DWORD* q) override {
        if (q) *q = 1;
        return t <= 1 ? D3D_OK : D3DERR_NOTAVAILABLE;  // the device has multisample level 1 only
    }
    HRESULT STDMETHODCALLTYPE CheckDepthStencilMatch(UINT, D3DDEVTYPE, D3DFORMAT, D3DFORMAT, D3DFORMAT) override { return D3D_OK; }
    HRESULT STDMETHODCALLTYPE CheckDeviceFormatConversion(UINT, D3DDEVTYPE, D3DFORMAT, D3DFORMAT) override { return D3D_OK; }
    HRESULT STDMETHODCALLTYPE GetDeviceCaps(UINT a, D3DDEVTYPE, D3DCAPS9* c) override {
        if (a) return D3DERR_INVALIDCALL;
        memcpy(c, RwD3D9GetCaps(), sizeof *c);
        return D3D_OK;
    }
    HMONITOR STDMETHODCALLTYPE GetAdapterMonitor(UINT) override { return (HMONITOR)(uintptr_t)1; }
    HRESULT STDMETHODCALLTYPE CreateDevice(UINT, D3DDEVTYPE, HWND, DWORD, D3DPRESENT_PARAMETERS*, IDirect3DDevice9**) override {
        PORT_UNIMPLEMENTED("phase 4: IDirect3D9::CreateDevice outside RW (RW's driver makes the device)");
    }
};

}  // namespace

extern "C" IDirect3D9* Direct3DCreate9(UINT) { return new Direct3D; }

// ---- DirectDraw 7: the game asks it for the video memory only (0x7795e0) ----
#include <ddraw.h>
namespace {
struct DirectDraw final : IDirectDraw7 {
    std::atomic<ULONG> refs{1};
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID, void** out) override {
        *out = nullptr;
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs; }
    ULONG STDMETHODCALLTYPE Release() override {
        ULONG r = --refs;
        if (!r) delete this;
        return r;
    }
    // what the GL device reports as texture memory (d3d/device.cpp GetAvailableTextureMem): 1 GB
    HRESULT STDMETHODCALLTYPE GetAvailableVidMem(LPDDSCAPS2, LPDWORD total, LPDWORD avail) override {
        if (total) *total = 1024u << 20;
        if (avail) *avail = 1024u << 20;
        return DD_OK;
    }
};
}  // namespace
extern "C" HRESULT DirectDrawCreateEx(GUID*, LPVOID* dd, REFIID, IUnknown*) {
    *dd = static_cast<IDirectDraw7*>(new DirectDraw);
    return DD_OK;
}

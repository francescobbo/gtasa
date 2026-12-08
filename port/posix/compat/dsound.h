// Minimal DirectSound 8 surface for the macOS build (method order is ours; the port layer implements it).
#pragma once
#include "windows.h"
#include "mmsystem.h"

#define DS_OK S_OK
#define MAKE_DSHRESULT(code) MAKE_HRESULT(1, 0x878, code)
#define DSERR_BUFFERLOST MAKE_DSHRESULT(150)
#define DSERR_INVALIDPARAM E_INVALIDARG
#define DSSCL_NORMAL 1
#define DSSCL_PRIORITY 2
#define DSSCL_EXCLUSIVE 3
#define DSBCAPS_PRIMARYBUFFER 0x1
#define DSBCAPS_STATIC 0x2
#define DSBCAPS_LOCHARDWARE 0x4
#define DSBCAPS_LOCSOFTWARE 0x8
#define DSBCAPS_CTRL3D 0x10
#define DSBCAPS_CTRLFREQUENCY 0x20
#define DSBCAPS_CTRLPAN 0x40
#define DSBCAPS_CTRLVOLUME 0x80
#define DSBCAPS_CTRLPOSITIONNOTIFY 0x100
#define DSBCAPS_CTRLFX 0x200
#define DSBCAPS_STICKYFOCUS 0x4000
#define DSBCAPS_GLOBALFOCUS 0x8000
#define DSBCAPS_GETCURRENTPOSITION2 0x10000
#define DSBCAPS_MUTE3DATMAXDISTANCE 0x20000
#define DSBCAPS_LOCDEFER 0x40000
#define DSBPLAY_LOOPING 0x1
#define DSBSTATUS_PLAYING 0x1
#define DSBSTATUS_BUFFERLOST 0x2
#define DSBSTATUS_LOOPING 0x4
#define DSBLOCK_FROMWRITECURSOR 0x1
#define DSBLOCK_ENTIREBUFFER 0x2
#define DS3D_IMMEDIATE 0
#define DS3D_DEFERRED 1
#define DS3DMODE_NORMAL 0
#define DS3DMODE_HEADRELATIVE 1
#define DS3DMODE_DISABLE 2
#define DSBVOLUME_MIN (-10000)
#define DSBVOLUME_MAX 0
#define DSSPEAKER_HEADPHONE 1
#define DSSPEAKER_MONO 2
#define DSSPEAKER_QUAD 3
#define DSSPEAKER_STEREO 4
#define DSSPEAKER_SURROUND 5
#define DSSPEAKER_5POINT1 6
#define DSSPEAKER_7POINT1 7
#define DSSPEAKER_CONFIG(a) ((BYTE)(a))

typedef struct _DSCAPS {
    DWORD dwSize, dwFlags, dwMinSecondarySampleRate, dwMaxSecondarySampleRate, dwPrimaryBuffers;
    DWORD dwMaxHwMixingAllBuffers, dwMaxHwMixingStaticBuffers, dwMaxHwMixingStreamingBuffers;
    DWORD dwFreeHwMixingAllBuffers, dwFreeHwMixingStaticBuffers, dwFreeHwMixingStreamingBuffers;
    DWORD dwMaxHw3DAllBuffers, dwMaxHw3DStaticBuffers, dwMaxHw3DStreamingBuffers;
    DWORD dwFreeHw3DAllBuffers, dwFreeHw3DStaticBuffers, dwFreeHw3DStreamingBuffers;
    DWORD dwTotalHwMemBytes, dwFreeHwMemBytes, dwMaxContigFreeHwMemBytes;
    DWORD dwUnlockTransferRateHwBuffers, dwPlayCpuOverheadSwBuffers, dwReserved1, dwReserved2;
} DSCAPS, *LPDSCAPS;
typedef struct _DSBCAPS { DWORD dwSize, dwFlags, dwBufferBytes, dwUnlockTransferRate, dwPlayCpuOverhead; } DSBCAPS, *LPDSBCAPS;
typedef struct _DSBUFFERDESC {
    DWORD dwSize, dwFlags, dwBufferBytes, dwReserved;
    LPWAVEFORMATEX lpwfxFormat;
    GUID guid3DAlgorithm;
} DSBUFFERDESC, *LPDSBUFFERDESC;
typedef const DSBUFFERDESC* LPCDSBUFFERDESC;
typedef struct _DSEFFECTDESC { DWORD dwSize, dwFlags; GUID guidDSFXClass; DWORD_PTR dwReserved1, dwReserved2; } DSEFFECTDESC, *LPDSEFFECTDESC;
typedef struct _DSFXParamEq { float fCenter, fBandwidth, fGain; } DSFXParamEq, *LPDSFXParamEq;
#ifndef D3DVECTOR_DEFINED  // the SDK's guard: d3d9.h and dsound.h both declare it
#define D3DVECTOR_DEFINED
typedef struct _D3DVECTOR { float x, y, z; } D3DVECTOR;
#endif
typedef float D3DVALUE;

struct IDirectSoundBuffer : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetCaps(LPDSBCAPS caps) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetCurrentPosition(LPDWORD play, LPDWORD write) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetFormat(LPWAVEFORMATEX fmt, DWORD size, LPDWORD written) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetVolume(LPLONG vol) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetPan(LPLONG pan) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetFrequency(LPDWORD freq) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetStatus(LPDWORD status) = 0;
    virtual HRESULT STDMETHODCALLTYPE Initialize(IUnknown* ds, LPCDSBUFFERDESC desc) = 0;
    virtual HRESULT STDMETHODCALLTYPE Lock(DWORD offset, DWORD bytes, LPVOID* p1, LPDWORD n1, LPVOID* p2, LPDWORD n2, DWORD flags) = 0;
    virtual HRESULT STDMETHODCALLTYPE Play(DWORD reserved, DWORD priority, DWORD flags) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetCurrentPosition(DWORD pos) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetFormat(LPCWAVEFORMATEX fmt) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetVolume(LONG vol) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetPan(LONG pan) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetFrequency(DWORD freq) = 0;
    virtual HRESULT STDMETHODCALLTYPE Stop() = 0;
    virtual HRESULT STDMETHODCALLTYPE Unlock(LPVOID p1, DWORD n1, LPVOID p2, DWORD n2) = 0;
    virtual HRESULT STDMETHODCALLTYPE Restore() = 0;
};
struct IDirectSoundBuffer8 : public IDirectSoundBuffer {
    virtual HRESULT STDMETHODCALLTYPE SetFX(DWORD count, LPDSEFFECTDESC desc, LPDWORD results) = 0;
    virtual HRESULT STDMETHODCALLTYPE AcquireResources(DWORD flags, DWORD count, LPDWORD results) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetObjectInPath(REFGUID obj, DWORD index, REFGUID iface, LPVOID* out) = 0;
};
struct IDirectSound3DBuffer : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE SetPosition(D3DVALUE x, D3DVALUE y, D3DVALUE z, DWORD apply) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetVelocity(D3DVALUE x, D3DVALUE y, D3DVALUE z, DWORD apply) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetMinDistance(D3DVALUE d, DWORD apply) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetMaxDistance(D3DVALUE d, DWORD apply) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetMode(DWORD mode, DWORD apply) = 0;
};
struct IDirectSound3DListener : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE SetPosition(D3DVALUE x, D3DVALUE y, D3DVALUE z, DWORD apply) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetVelocity(D3DVALUE x, D3DVALUE y, D3DVALUE z, DWORD apply) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetOrientation(D3DVALUE fx, D3DVALUE fy, D3DVALUE fz, D3DVALUE tx, D3DVALUE ty, D3DVALUE tz,
                                   DWORD apply) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDistanceFactor(D3DVALUE f, DWORD apply) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDopplerFactor(D3DVALUE f, DWORD apply) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetRolloffFactor(D3DVALUE f, DWORD apply) = 0;
    virtual HRESULT STDMETHODCALLTYPE CommitDeferredSettings() = 0;
};
struct IDirectSoundFXParamEq : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE SetAllParameters(const DSFXParamEq* p) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetAllParameters(LPDSFXParamEq p) = 0;
};
struct IKsPropertySet : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE Get(REFGUID set, ULONG id, LPVOID inst, ULONG instLen, LPVOID data, ULONG dataLen, PULONG ret) = 0;
    virtual HRESULT STDMETHODCALLTYPE Set(REFGUID set, ULONG id, LPVOID inst, ULONG instLen, LPVOID data, ULONG dataLen) = 0;
    virtual HRESULT STDMETHODCALLTYPE QuerySupport(REFGUID set, ULONG id, PULONG support) = 0;
};
struct IDirectSound : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE CreateSoundBuffer(LPCDSBUFFERDESC desc, IDirectSoundBuffer** buf, IUnknown* outer) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetCaps(LPDSCAPS caps) = 0;
    virtual HRESULT STDMETHODCALLTYPE DuplicateSoundBuffer(IDirectSoundBuffer* src, IDirectSoundBuffer** dst) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetCooperativeLevel(HWND wnd, DWORD level) = 0;
    virtual HRESULT STDMETHODCALLTYPE Compact() = 0;
    virtual HRESULT STDMETHODCALLTYPE GetSpeakerConfig(LPDWORD cfg) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetSpeakerConfig(DWORD cfg) = 0;
    virtual HRESULT STDMETHODCALLTYPE Initialize(LPCGUID device) = 0;
};
struct IDirectSound8 : public IDirectSound {
    virtual HRESULT STDMETHODCALLTYPE VerifyCertification(LPDWORD certified) = 0;
};
typedef IDirectSound* LPDIRECTSOUND;
typedef IDirectSound8* LPDIRECTSOUND8;
typedef IDirectSoundBuffer* LPDIRECTSOUNDBUFFER;
typedef IDirectSoundBuffer8* LPDIRECTSOUNDBUFFER8;
typedef IDirectSound3DBuffer* LPDIRECTSOUND3DBUFFER;
typedef IDirectSound3DListener* LPDIRECTSOUND3DLISTENER;

extern "C" const GUID IID_IDirectSoundBuffer8, IID_IDirectSound3DBuffer, IID_IDirectSound3DListener,
    IID_IKsPropertySet, IID_IDirectSoundFXParamEq, GUID_DSFX_STANDARD_PARAMEQ, DS3DALG_DEFAULT;
extern "C" {
HRESULT DirectSoundCreate8(LPCGUID device, LPDIRECTSOUND8* ds, IUnknown* outer);
HRESULT DirectSoundCreate(LPCGUID device, LPDIRECTSOUND* ds, IUnknown* outer);
}

// macOS port: DirectSound 8 as a software mixer on SDL3 audio (phase 5). The game's audio hardware layer
// (src/Audio/Hardware) creates the device through EAXDirectSoundCreate8 (0x4e3f40), a primary buffer with a 3D
// listener, 3D static channels, and a streaming buffer it refills behind the play cursor.
//
// What is kept from DirectSound: PCM buffers (8/16 bit, mono/stereo, any rate), volume and pan in hundredths of a
// decibel, frequency (the buffer is resampled), looping, play and write cursors, Lock/Unlock with wrap-around,
// 3D position relative to the listener (pan from the direction; distance attenuation from the rolloff factor,
// which the game sets to 0). Not kept: EAX (no IKsPropertySet: the game takes its path without reverb) and DSFX
// effects (SetFX fails: the streaming channel's bass EQ stays off, as on a device without FX).
// Without an audio device the mixer still runs on a timer thread, so play cursors move and streams drain.
#include "platform.h"

#include <dsound.h>
#include <SDL3/SDL.h>

#include <atomic>
#include <chrono>
#include <cmath>
#include <memory>
#include <mutex>
#include <thread>
#include <vector>

namespace {

const int kOutRate = 48000;
std::mutex gMix;  // buffer state the mixer reads: play state, cursors, volume, 3D values

struct V3 {
    float x, y, z;
};
V3 Sub(V3 a, V3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
float Dot(V3 a, V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
V3 Cross(V3 a, V3 b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }

struct ListenerState {
    V3 pos = {0, 0, 0}, front = {0, 0, 1}, top = {0, 1, 0};
    float rolloff = 1, distanceFactor = 1;
} gListener;

float DbGain(LONG mb) { return mb <= DSBVOLUME_MIN ? 0.0f : powf(10.0f, (float)mb / 2000.0f); }

struct Buffer;
std::vector<Buffer*> gBuffers;  // every secondary buffer, for the mixer

bool IsIID(REFIID a, uint32_t data1) { return a.Data1 == data1; }
const uint32_t kIID_IDirectSoundBuffer = 0x279afa85, kIID_IDirectSoundBuffer8 = 0x6825a449,
               kIID_IDirectSound3DBuffer = 0x279afa86, kIID_IDirectSound3DListener = 0x279afa84;

struct Listener;
struct Buffer3D;

struct Buffer final : IDirectSoundBuffer8 {
    std::atomic<ULONG> refs{1};
    bool primary = false, has3D = false;
    WAVEFORMATEX fmt = {};
    std::shared_ptr<std::vector<uint8_t>> data;  // shared by DuplicateSoundBuffer copies
    DWORD size = 0;
    // mixer state (gMix)
    bool playing = false, looping = false;
    double pos = 0;  // in frames
    DWORD freq = 0;
    LONG volume = 0, pan = 0;
    V3 pos3 = {0, 0, 0};
    DWORD mode3 = DS3DMODE_NORMAL;
    float minDist = 1, maxDist = 1e9f;
    Buffer3D* face3D = nullptr;
    Listener* listener = nullptr;

    ~Buffer();
    DWORD Frames() const { return fmt.nBlockAlign ? size / fmt.nBlockAlign : 0; }

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** out) override;
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs; }
    ULONG STDMETHODCALLTYPE Release() override {
        ULONG r = --refs;
        if (!r) delete this;
        return r;
    }
    HRESULT STDMETHODCALLTYPE GetCaps(LPDSBCAPS caps) override {
        caps->dwFlags = 0;
        caps->dwBufferBytes = size;
        caps->dwUnlockTransferRate = 0;
        caps->dwPlayCpuOverhead = 0;
        return DS_OK;
    }
    HRESULT STDMETHODCALLTYPE GetCurrentPosition(LPDWORD play, LPDWORD write) override {
        std::lock_guard<std::mutex> l(gMix);
        DWORD p = (DWORD)pos * fmt.nBlockAlign;
        if (play) *play = p;
        if (write) {
            DWORD ahead = (DWORD)((uint64_t)fmt.nAvgBytesPerSec / 100) / (fmt.nBlockAlign ? fmt.nBlockAlign : 1) *
                          fmt.nBlockAlign;  // 10 ms after the play cursor
            *write = size ? (p + (playing ? ahead : 0)) % size : 0;
        }
        return DS_OK;
    }
    HRESULT STDMETHODCALLTYPE GetFormat(LPWAVEFORMATEX f, DWORD n, LPDWORD written) override {
        if (f) memcpy(f, &fmt, n < sizeof fmt ? n : sizeof fmt);
        if (written) *written = sizeof fmt;
        return DS_OK;
    }
    HRESULT STDMETHODCALLTYPE GetVolume(LPLONG v) override {
        *v = volume;
        return DS_OK;
    }
    HRESULT STDMETHODCALLTYPE GetPan(LPLONG p) override {
        *p = pan;
        return DS_OK;
    }
    HRESULT STDMETHODCALLTYPE GetFrequency(LPDWORD f) override {
        *f = freq;
        return DS_OK;
    }
    HRESULT STDMETHODCALLTYPE GetStatus(LPDWORD s) override {
        std::lock_guard<std::mutex> l(gMix);
        *s = (playing ? DSBSTATUS_PLAYING : 0) | (playing && looping ? DSBSTATUS_LOOPING : 0);
        return DS_OK;
    }
    HRESULT STDMETHODCALLTYPE Initialize(IUnknown*, LPCDSBUFFERDESC) override { return DS_OK; }
    HRESULT STDMETHODCALLTYPE Lock(DWORD offset, DWORD bytes, LPVOID* p1, LPDWORD n1, LPVOID* p2, LPDWORD n2,
                                   DWORD flags) override {
        if (primary || !size) return DSERR_INVALIDPARAM;
        if (flags & DSBLOCK_ENTIREBUFFER) {
            offset = 0;
            bytes = size;
        } else if (flags & DSBLOCK_FROMWRITECURSOR) {
            GetCurrentPosition(nullptr, &offset);
        }
        if (offset >= size || bytes > size) return DSERR_INVALIDPARAM;
        uint8_t* d = data->data();
        DWORD first = bytes < size - offset ? bytes : size - offset;
        *p1 = d + offset;
        *n1 = first;
        if (p2) *p2 = first < bytes ? d : nullptr;
        if (n2) *n2 = bytes - first;
        return DS_OK;
    }
    HRESULT STDMETHODCALLTYPE Play(DWORD, DWORD, DWORD flags) override {
        std::lock_guard<std::mutex> l(gMix);
        if (!primary) {
            playing = true;
            looping = (flags & DSBPLAY_LOOPING) != 0;
        }
        return DS_OK;
    }
    HRESULT STDMETHODCALLTYPE SetCurrentPosition(DWORD p) override {
        std::lock_guard<std::mutex> l(gMix);
        if (fmt.nBlockAlign) pos = (double)((size ? p % size : 0) / fmt.nBlockAlign);
        return DS_OK;
    }
    HRESULT STDMETHODCALLTYPE SetFormat(LPCWAVEFORMATEX f) override {
        if (primary && f) fmt = *f;  // the output format is the mixer's; the primary only records it
        return DS_OK;
    }
    HRESULT STDMETHODCALLTYPE SetVolume(LONG v) override {
        std::lock_guard<std::mutex> l(gMix);
        volume = v < DSBVOLUME_MIN ? DSBVOLUME_MIN : v > DSBVOLUME_MAX ? DSBVOLUME_MAX : v;
        return DS_OK;
    }
    HRESULT STDMETHODCALLTYPE SetPan(LONG p) override {
        std::lock_guard<std::mutex> l(gMix);
        pan = p < -10000 ? -10000 : p > 10000 ? 10000 : p;
        return DS_OK;
    }
    HRESULT STDMETHODCALLTYPE SetFrequency(DWORD f) override {
        std::lock_guard<std::mutex> l(gMix);
        freq = f ? f : fmt.nSamplesPerSec;  // DSBFREQUENCY_ORIGINAL (0): the format's rate
        return DS_OK;
    }
    HRESULT STDMETHODCALLTYPE Stop() override {
        std::lock_guard<std::mutex> l(gMix);
        playing = false;
        return DS_OK;
    }
    HRESULT STDMETHODCALLTYPE Unlock(LPVOID, DWORD, LPVOID, DWORD) override { return DS_OK; }
    HRESULT STDMETHODCALLTYPE Restore() override { return DS_OK; }
    // No DSFX: a request for effects fails, removing them succeeds
    HRESULT STDMETHODCALLTYPE SetFX(DWORD count, LPDSEFFECTDESC, LPDWORD results) override {
        if (!count) return DS_OK;
        if (results)
            for (DWORD i = 0; i < count; i++) results[i] = 2;  // DSFXR_FAILED... a value the game does not read
        return E_NOTIMPL;
    }
    HRESULT STDMETHODCALLTYPE AcquireResources(DWORD, DWORD, LPDWORD) override { return DS_OK; }
    HRESULT STDMETHODCALLTYPE GetObjectInPath(REFGUID, DWORD, REFGUID, LPVOID* out) override {
        *out = nullptr;
        return E_NOINTERFACE;
    }
};

struct Buffer3D final : IDirectSound3DBuffer {
    Buffer* b;
    explicit Buffer3D(Buffer* buf) : b(buf) {}
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** out) override { return b->QueryInterface(riid, out); }
    ULONG STDMETHODCALLTYPE AddRef() override { return b->AddRef(); }
    ULONG STDMETHODCALLTYPE Release() override { return b->Release(); }
    HRESULT STDMETHODCALLTYPE SetPosition(D3DVALUE x, D3DVALUE y, D3DVALUE z, DWORD) override {
        std::lock_guard<std::mutex> l(gMix);
        b->pos3 = {x, y, z};
        return DS_OK;
    }
    HRESULT STDMETHODCALLTYPE SetVelocity(D3DVALUE, D3DVALUE, D3DVALUE, DWORD) override { return DS_OK; }  // no doppler
    HRESULT STDMETHODCALLTYPE SetMinDistance(D3DVALUE d, DWORD) override {
        std::lock_guard<std::mutex> l(gMix);
        b->minDist = d;
        return DS_OK;
    }
    HRESULT STDMETHODCALLTYPE SetMaxDistance(D3DVALUE d, DWORD) override {
        std::lock_guard<std::mutex> l(gMix);
        b->maxDist = d;
        return DS_OK;
    }
    HRESULT STDMETHODCALLTYPE SetMode(DWORD m, DWORD) override {
        std::lock_guard<std::mutex> l(gMix);
        b->mode3 = m;
        return DS_OK;
    }
};

struct Listener final : IDirectSound3DListener {
    Buffer* b;
    explicit Listener(Buffer* buf) : b(buf) {}
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** out) override { return b->QueryInterface(riid, out); }
    ULONG STDMETHODCALLTYPE AddRef() override { return b->AddRef(); }
    ULONG STDMETHODCALLTYPE Release() override { return b->Release(); }
    // Deferred settings are applied at once: the game commits them every frame (0x4e3e40)
    HRESULT STDMETHODCALLTYPE SetPosition(D3DVALUE x, D3DVALUE y, D3DVALUE z, DWORD) override {
        std::lock_guard<std::mutex> l(gMix);
        gListener.pos = {x, y, z};
        return DS_OK;
    }
    HRESULT STDMETHODCALLTYPE SetVelocity(D3DVALUE, D3DVALUE, D3DVALUE, DWORD) override { return DS_OK; }
    HRESULT STDMETHODCALLTYPE SetOrientation(D3DVALUE fx, D3DVALUE fy, D3DVALUE fz, D3DVALUE tx, D3DVALUE ty,
                                             D3DVALUE tz, DWORD) override {
        std::lock_guard<std::mutex> l(gMix);
        gListener.front = {fx, fy, fz};
        gListener.top = {tx, ty, tz};
        return DS_OK;
    }
    HRESULT STDMETHODCALLTYPE SetDistanceFactor(D3DVALUE f, DWORD) override {
        gListener.distanceFactor = f;
        return DS_OK;
    }
    HRESULT STDMETHODCALLTYPE SetDopplerFactor(D3DVALUE, DWORD) override { return DS_OK; }
    HRESULT STDMETHODCALLTYPE SetRolloffFactor(D3DVALUE f, DWORD) override {
        std::lock_guard<std::mutex> l(gMix);
        gListener.rolloff = f;
        return DS_OK;
    }
    HRESULT STDMETHODCALLTYPE CommitDeferredSettings() override { return DS_OK; }
};

HRESULT Buffer::QueryInterface(REFIID riid, void** out) {
    *out = nullptr;
    if (IsIID(riid, kIID_IDirectSoundBuffer) || IsIID(riid, kIID_IDirectSoundBuffer8)) {
        *out = static_cast<IDirectSoundBuffer8*>(this);
    } else if (IsIID(riid, kIID_IDirectSound3DBuffer) && has3D && !primary) {
        if (!face3D) face3D = new Buffer3D(this);
        *out = face3D;
    } else if (IsIID(riid, kIID_IDirectSound3DListener) && primary) {
        if (!listener) listener = new Listener(this);
        *out = listener;
    } else {
        return E_NOINTERFACE;  // IKsPropertySet (EAX) included
    }
    AddRef();
    return S_OK;
}

Buffer::~Buffer() {
    {
        std::lock_guard<std::mutex> l(gMix);
        for (size_t i = 0; i < gBuffers.size(); i++)
            if (gBuffers[i] == this) {
                gBuffers.erase(gBuffers.begin() + (long)i);
                break;
            }
    }
    delete face3D;
    delete listener;
}

// One sample frame of the buffer at frame i as float left/right
inline void ReadFrame(const Buffer* b, const uint8_t* d, DWORD i, float* l, float* r) {
    const uint8_t* p = d + (size_t)i * b->fmt.nBlockAlign;
    if (b->fmt.wBitsPerSample == 16) {
        int16_t a, c;
        memcpy(&a, p, 2);
        c = a;
        if (b->fmt.nChannels > 1) memcpy(&c, p + 2, 2);
        *l = a / 32768.0f;
        *r = c / 32768.0f;
    } else {  // 8 bit, unsigned
        *l = (p[0] - 128) / 128.0f;
        *r = b->fmt.nChannels > 1 ? (p[1] - 128) / 128.0f : *l;
    }
}

// Mixes `frames` stereo frames into out (zeroed by the caller) and moves the play cursors
void Mix(float* out, int frames) {
    std::lock_guard<std::mutex> lk(gMix);
    V3 right = Cross(gListener.top, gListener.front);  // DirectSound is left-handed: top x front points right
    float rlen = sqrtf(Dot(right, right));
    for (Buffer* b : gBuffers) {
        if (!b->playing || !b->data || !b->fmt.nBlockAlign) continue;
        DWORD n = b->Frames();
        if (!n) continue;
        float g = DbGain(b->volume);
        float gl = b->pan > 0 ? DbGain(-b->pan) : 1.0f, gr = b->pan < 0 ? DbGain(b->pan) : 1.0f;
        if (b->has3D && b->mode3 != DS3DMODE_DISABLE) {
            V3 rel = b->mode3 == DS3DMODE_HEADRELATIVE ? b->pos3 : Sub(b->pos3, gListener.pos);
            float d = sqrtf(Dot(rel, rel));
            if (d > 1e-4f && rlen > 1e-6f) {
                float x = Dot(rel, right) / (rlen * d);  // -1 left .. 1 right
                float a = (x + 1.0f) * 0.25f * (float)M_PI;  // equal-power pan
                gl *= cosf(a) * 1.41421356f;
                gr *= sinf(a) * 1.41421356f;
            }
            if (gListener.rolloff > 0 && d > b->minDist) {
                float dd = d < b->maxDist ? d : b->maxDist;
                g *= b->minDist / (b->minDist + gListener.rolloff * (dd - b->minDist));
            }
        }
        double step = (double)(b->freq ? b->freq : b->fmt.nSamplesPerSec) / kOutRate;
        const uint8_t* d = b->data->data();
        double pos = b->pos;
        for (int i = 0; i < frames; i++) {
            DWORD i0 = (DWORD)pos;
            if (i0 >= n) {
                if (!b->looping) {
                    b->playing = false;
                    pos = 0;
                    break;
                }
                pos -= n * floor(pos / n);
                i0 = (DWORD)pos;
            }
            DWORD i1 = i0 + 1 < n ? i0 + 1 : (b->looping ? 0 : i0);
            float t = (float)(pos - i0), l0, r0, l1, r1;
            ReadFrame(b, d, i0, &l0, &r0);
            ReadFrame(b, d, i1, &l1, &r1);
            out[2 * i] += (l0 + (l1 - l0) * t) * g * gl;
            out[2 * i + 1] += (r0 + (r1 - r0) * t) * g * gr;
            pos += step;
        }
        if (b->playing && pos >= n) {
            if (b->looping) pos -= n * floor(pos / n);
            else {
                b->playing = false;
                pos = 0;
            }
        }
        b->pos = pos;
    }
}

// ---- output: SDL's audio device, or a timer thread without one ----
SDL_AudioStream* gStream;
std::thread gTimer;
std::atomic<bool> gRunning;

void SDLCALL Feed(void*, SDL_AudioStream* s, int additional, int) {
    int frames = additional / (int)(2 * sizeof(float));
    if (frames <= 0) return;
    std::vector<float> buf((size_t)frames * 2, 0.0f);
    Mix(buf.data(), frames);
    for (float& v : buf) v = v > 1.0f ? 1.0f : v < -1.0f ? -1.0f : v;
    SDL_PutAudioStreamData(s, buf.data(), (int)(buf.size() * sizeof(float)));
}

void StartOutput() {
    if (gStream || gRunning) return;
    if (SDL_InitSubSystem(SDL_INIT_AUDIO)) {
        SDL_AudioSpec spec = {SDL_AUDIO_F32, 2, kOutRate};
        gStream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, Feed, nullptr);
        if (gStream) {
            SDL_ResumeAudioStreamDevice(gStream);
            return;
        }
    }
    fprintf(stderr, "[port] dsound: no audio device (%s); mixing to nothing\n", SDL_GetError());
    gRunning = true;
    gTimer = std::thread([] {
        std::vector<float> buf;
        auto last = std::chrono::steady_clock::now();
        while (gRunning) {
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
            auto now = std::chrono::steady_clock::now();
            int frames = (int)(std::chrono::duration<double>(now - last).count() * kOutRate);
            if (frames <= 0) continue;
            last = now;
            buf.assign((size_t)frames * 2, 0.0f);
            Mix(buf.data(), frames);
        }
    });
    gTimer.detach();
}

struct Device final : IDirectSound8 {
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
    HRESULT STDMETHODCALLTYPE CreateSoundBuffer(LPCDSBUFFERDESC desc, IDirectSoundBuffer** out, IUnknown*) override {
        *out = nullptr;
        if (!desc) return DSERR_INVALIDPARAM;
        Buffer* b = new Buffer;
        b->primary = (desc->dwFlags & DSBCAPS_PRIMARYBUFFER) != 0;
        b->has3D = (desc->dwFlags & DSBCAPS_CTRL3D) != 0;
        if (b->primary) {
            b->fmt = {WAVE_FORMAT_PCM, 2, 22050, 88200, 4, 16, 0};
        } else {
            if (!desc->lpwfxFormat || !desc->dwBufferBytes) {
                delete b;
                return DSERR_INVALIDPARAM;
            }
            b->fmt = *desc->lpwfxFormat;
            if (b->fmt.wFormatTag != WAVE_FORMAT_PCM || (b->fmt.wBitsPerSample != 8 && b->fmt.wBitsPerSample != 16)) {
                fprintf(stderr, "[port] dsound: buffer format tag %u, %u bits\n", b->fmt.wFormatTag, b->fmt.wBitsPerSample);
                delete b;
                return DSERR_INVALIDPARAM;
            }
            b->size = desc->dwBufferBytes;
            b->data = std::make_shared<std::vector<uint8_t>>(b->size, b->fmt.wBitsPerSample == 8 ? 0x80 : 0);
            b->freq = b->fmt.nSamplesPerSec;
            std::lock_guard<std::mutex> l(gMix);
            gBuffers.push_back(b);
        }
        *out = b;
        return DS_OK;
    }
    // A software device: no hardware buffers (the game then makes 48 software channels, 0x4e3f40)
    HRESULT STDMETHODCALLTYPE GetCaps(LPDSCAPS caps) override {
        DWORD sz = caps->dwSize;
        memset(caps, 0, sizeof *caps);
        caps->dwSize = sz;
        caps->dwMinSecondarySampleRate = 100;
        caps->dwMaxSecondarySampleRate = 200000;
        caps->dwPrimaryBuffers = 1;
        return DS_OK;
    }
    HRESULT STDMETHODCALLTYPE DuplicateSoundBuffer(IDirectSoundBuffer* src, IDirectSoundBuffer** out) override {
        Buffer* s = static_cast<Buffer*>(static_cast<IDirectSoundBuffer8*>(src));
        Buffer* b = new Buffer;
        b->has3D = s->has3D;
        b->fmt = s->fmt;
        b->size = s->size;
        b->data = s->data;
        b->freq = s->freq;
        {
            std::lock_guard<std::mutex> l(gMix);
            gBuffers.push_back(b);
        }
        *out = b;
        return DS_OK;
    }
    HRESULT STDMETHODCALLTYPE SetCooperativeLevel(HWND, DWORD) override { return DS_OK; }
    HRESULT STDMETHODCALLTYPE Compact() override { return DS_OK; }
    HRESULT STDMETHODCALLTYPE GetSpeakerConfig(LPDWORD c) override {
        *c = DSSPEAKER_STEREO;
        return DS_OK;
    }
    HRESULT STDMETHODCALLTYPE SetSpeakerConfig(DWORD) override { return DS_OK; }
    HRESULT STDMETHODCALLTYPE Initialize(LPCGUID) override { return DS_OK; }
    HRESULT STDMETHODCALLTYPE VerifyCertification(LPDWORD c) override {
        *c = 0;  // DS_UNCERTIFIED
        return DS_OK;
    }
};

}  // namespace

extern "C" {
HRESULT DirectSoundCreate8(LPCGUID, LPDIRECTSOUND8* ds, IUnknown*) {
    StartOutput();
    *ds = new Device;
    return DS_OK;
}
HRESULT DirectSoundCreate(LPCGUID g, LPDIRECTSOUND* ds, IUnknown* outer) {
    LPDIRECTSOUND8 d;
    HRESULT hr = DirectSoundCreate8(g, &d, outer);
    *ds = d;
    return hr;
}
// EAX.DLL's creator: the same device; EAX's property sets are not offered (no IKsPropertySet)
HRESULT EAXDirectSoundCreate8(LPCGUID g, LPDIRECTSOUND8* ds, IUnknown* outer) { return DirectSoundCreate8(g, ds, outer); }
}

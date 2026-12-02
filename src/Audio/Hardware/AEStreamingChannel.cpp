// AEStreamingChannel.cpp (name inferred from class), units.txt row 0x4fd1c0-0x4fe331: CAEStreamingChannel (RTTI).
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include <windows.h>
#include "AEAudioUtility.h"
#include <mmsystem.h>
#include <dsound.h>
#include <string.h>
#include "AEAudioChannel.h"
#include "AEStreamingDecoder.h"
#include "AEVolumeFader.h"
extern const GUID gGuidNull; // 0x8a29ec: 3D algorithm GUID

// 0x4fd1c0
CAEStreamingChannel::CAEStreamingChannel(IDirectSound8* ds, short index) : CAEAudioChannel(ds, index, 48000, 16) {
    field_60094 = 1.0f;
    field_60 = field_61 = field_62 = field_63 = 0;
    field_64 = field_65 = m_nPlayingHalf = m_nFilledHalf = 0;
    m_pBufferData = 0;
    m_pDecoder = 0;
    m_pNextDecoder = 0;
    field_60078 = 0;
    m_nStopTicks = 0;
    m_nState = STREAM_STATE_STOPPED;
}

// 0x4fd220
void CAEStreamingChannel::SynchPlayback() {}

// 0x4fd230
int CAEStreamingChannel::GetLength() {
    if (!m_pDecoder)
        return -1;
    return m_pDecoder->GetStreamLengthMs();
}

// play time in ms, refreshed from the buffer position once a second
// play time in ms from the play cursor, the half of the buffer being filled and the decoder's time;
// never going back, at most the decoder's time
// 0x4fd250
int CAEStreamingChannel::UpdatePlayTime() {
    if (m_nState == STREAM_STATE_STARTING)
        return m_nPlayTime;
    if (CAEAudioUtility::GetCurrentTimeInMS() - m_nLastPlayTimeUpdate < 1000)
        return GetPlayTime();
    DWORD pos;
    m_pBuffer->GetCurrentPosition(&pos, 0);
    float dec = (float)field_60078;
    double bytesPerMs = (float)(unsigned)m_nBufferFrequency * 0.004;
    float halfMs = (float)(393216.0 / bytesPerMs);
    float posMs = (float)(pos / bytesPerMs);
    int t;
    if (!(unsigned char)(pos / 0x60000)) {
        if (!m_nFilledHalf)
            t = (int)(dec - halfMs + posMs);
        else
            t = (int)(posMs + dec);
    } else {
        float p = posMs - halfMs;
        if (m_nFilledHalf == 1)
            t = (int)(p + (dec - halfMs));
        else
            t = (int)(p + dec);
    }
    float ft = (float)t;
    if (!(ft < halfMs))
        t = (int)(ft - halfMs);
    if (t < m_nPlayTime)
        t = m_nPlayTime;
    if ((float)t > dec)
        t = (int)dec;
    m_nPlayTime = t <= 0 ? 0 : t;
    m_nLastPlayTimeUpdate = CAEAudioUtility::GetCurrentTimeInMS();
    return m_nPlayTime;
}

// 0x4fd3e0
int CAEStreamingChannel::GetPlayTime() {
    int st = m_nState;
    if (st != STREAM_STATE_PLAY_REQUESTED && st != STREAM_STATE_PLAYING && st != STREAM_STATE_STARTING)
        return st;
    unsigned __int64 last = m_nLastPlayTimeUpdate;
    if (CAEAudioUtility::GetCurrentTimeInMS() - last >= 1000)
        return UpdatePlayTime();
    return (int)CAEAudioUtility::GetCurrentTimeInMS() + m_nPlayTime - (int)last;
}

// 0x4fd440
int CAEStreamingChannel::GetStreamID() {
    if (!m_pDecoder)
        return -1;
    return m_pDecoder->GetStreamID();
}

// 0x4fd460
int CAEStreamingChannel::GetActiveStreamID() {
    if (m_pDecoder) {
        int st = m_nState;
        if (st == STREAM_STATE_PLAYING || st == STREAM_STATE_ENDED || st == STREAM_STATE_PLAY_REQUESTED || st == STREAM_STATE_STOPPING || st == STREAM_STATE_STARTING)
            return m_pDecoder->GetStreamID();
    }
    return -1;
}

// 0x4fd4a0
void CAEStreamingChannel::Func_4fd4a0(bool stopping) {
    if (!gVolumeFader.Fade(m_pBuffer, -100.0f, 0x23, 1))
        m_pBuffer->Stop();
    m_nPlayTime = 0;
    if (stopping) {
        m_nState = STREAM_STATE_STOPPING;
        m_nStopTicks = 0;
    }
}

extern GUID gGuidDsfxParamEq_8a278c;  // 0x8a278c
extern GUID gIID_ParamEq_8a286c;      // 0x8a286c
extern float gEqParams_93bd98[4][3];  // 0x93bd98 (centre, bandwidth, gain) per effect, off / on
extern GUID g_8a295c;                 // 0x8a295c the parametric EQ effect class
struct IDirectSoundFXParamEq_4fd {
    virtual HRESULT __stdcall QueryInterface(const GUID& iid, void** out) = 0;
    virtual ULONG __stdcall AddRef() = 0;
    virtual ULONG __stdcall Release() = 0;
    virtual HRESULT __stdcall SetAllParameters(const float* p) = 0;
};
// adds the two EQ effects to the buffer (stopped meanwhile if playing), their parameters the "off" ones
// 0x4fd500
bool CAEStreamingChannel::Func_4fd500() {
    bool stopped = false;
    if (field_65)
        return true;
    DSEFFECTDESC desc[2];
    desc[0].dwSize = sizeof(DSEFFECTDESC);
    desc[0].dwFlags = 0;
    desc[0].guidDSFXClass = g_8a295c;
    desc[0].dwReserved1 = 0;
    desc[0].dwReserved2 = 0;
    desc[1].dwSize = sizeof(DSEFFECTDESC);
    desc[1].dwFlags = 0;
    desc[1].guidDSFXClass = g_8a295c;
    desc[1].dwReserved1 = 0;
    desc[1].dwReserved2 = 0;
    if (m_nBufferStatus & DSBSTATUS_PLAYING) {
        m_pBuffer->Stop();
        stopped = true;
    }
    DWORD results[2];
    IDirectSoundBuffer8* b = (IDirectSoundBuffer8*)m_pBuffer;
    if (b->SetFX(2, desc, results) < 0)
        return false;
    IDirectSoundFXParamEq_4fd* fx;
    ((IDirectSoundBuffer8*)m_pBuffer)->GetObjectInPath(gGuidDsfxParamEq_8a278c, 0, gIID_ParamEq_8a286c, (void**)&fx);
    fx->SetAllParameters(gEqParams_93bd98[0]);
    fx->Release();
    ((IDirectSoundBuffer8*)m_pBuffer)->GetObjectInPath(gGuidDsfxParamEq_8a278c, 1, gIID_ParamEq_8a286c, (void**)&fx);
    fx->SetAllParameters(gEqParams_93bd98[1]);
    fx->Release();
    if (stopped)
        m_pBuffer->Play(0, 0, DSBPLAY_LOOPING);
    field_65 = 1;
    return true;
}

// 0x4fd630
void CAEStreamingChannel::Func_4fd630() {
    bool stopped = false;
    if (m_nBufferStatus & DSBSTATUS_PLAYING) {
        m_pBuffer->Stop();
        stopped = true;
    }
    ((IDirectSoundBuffer8*)m_pBuffer)->SetFX(0, 0, 0);
    if (stopped)
        m_pBuffer->Play(0, 0, DSBPLAY_LOOPING);
    field_65 = 0;
}

// looping silent buffer at +0x60090
// 0x4fd680
void CAEStreamingChannel::CreateSilenceBuffer() {
    DSBUFFERDESC desc;
    desc.dwSize = sizeof(desc);
    desc.dwFlags = DSBCAPS_GETCURRENTPOSITION2 | DSBCAPS_LOCSOFTWARE;
    desc.dwBufferBytes = 0x8000;
    desc.dwReserved = 0;
    desc.lpwfxFormat = &m_format;
    desc.guid3DAlgorithm = gGuidNull;
    IDirectSoundBuffer** buf = &m_pSilenceBuffer;
    IDirectSound8* ds = m_pDirectSound;
    if (FAILED(ds->CreateSoundBuffer(&desc, buf, 0)))
        return;
    void* p;
    DWORD n;
    (*buf)->Lock(0, 0, &p, &n, 0, 0, DSBLOCK_ENTIREBUFFER);
    memset(p, 0, n);
    (*buf)->Unlock(p, n, 0, 0);
    (*buf)->Play(0, 0, DSBPLAY_LOOPING);
}

// (re)starts the stream from the buffer start (a1 bit 0: loop the decoder)
// 0x4fd740
void CAEStreamingChannel::Play(int a0, int a1, float a2) {
    if (!m_pDecoder || !m_pBuffer)
        return;
    if (m_nState != STREAM_STATE_STARTING)
        field_61 = a1 & 1;
    if (m_nBufferStatus & DSBSTATUS_PLAYING) {
        gVolumeFader.Func_4fa800(m_pBuffer);
        m_pBuffer->Stop();
        m_nState = STREAM_STATE_STOPPED;
    }
    m_nPlayTime = 0;
    m_nState = STREAM_STATE_PLAY_REQUESTED;
    m_pBuffer->SetVolume((LONG)(m_fVolume * 100.0));
    m_pBuffer->Play(0, 0, DSBPLAY_LOOPING);
}

// 0x4fd7e0
void CAEStreamingChannel::SetNextStream(CAEStreamingDecoder* next) {
    if (m_pNextDecoder) {
        delete m_pNextDecoder;
        m_pNextDecoder = 0;
    }
    m_pNextDecoder = next;
}

// decoded data into buf; at the end of the decoder: loops it, chains the next decoder (same sample
// rate), or pads with silence (+0x63) / ends the stream
// 0x4fd830
unsigned CAEStreamingChannel::FillBuffer(void* buf, unsigned size) {
    unsigned n = m_pDecoder->FillBuffer(buf, size);
    if (n < size) {
        m_nPlayTime = 0;
        if (!field_61) {
            CAEStreamingDecoder* next = m_pNextDecoder;
            if (!next)
                m_nState = STREAM_STATE_ENDED;
            else if (m_pDecoder->GetSampleRate() == next->GetSampleRate()) {
                if (m_pDecoder)
                    delete m_pDecoder;
                m_pDecoder = m_pNextDecoder;
                m_pNextDecoder = 0;
                n += m_pDecoder->FillBuffer((char*)buf + n, size - n);
            } else {
                memset((char*)buf + n, 0, size - n);
                field_63 = 1;
                n = size;
            }
        } else
            do {
                m_pDecoder->SetCursor(1);
                n += m_pDecoder->FillBuffer((char*)buf + n, size - n);
            } while (n < size);
    }
    if (m_pDecoder)
        field_60078 = m_pDecoder->GetStreamPlayTimeMs();
    return n;
}

// the two EQ effects on (gain scaled by a1) or removed
// 0x4fd960
void CAEStreamingChannel::SetBassEQ(char a0, float a1) {
    if (!a0) {
        if (field_65)
            Func_4fd630();
        return;
    }
    if (!field_65 && !Func_4fd500())
        return;
    for (int i = 0; i < 2; i++) {
        IDirectSoundFXParamEq_4fd* fx;
        if (((IDirectSoundBuffer8*)m_pBuffer)->GetObjectInPath(gGuidDsfxParamEq_8a278c, i, gIID_ParamEq_8a286c, (void**)&fx) >= 0) {
            int k = i + a0 * 2;
            float p[3] = {gEqParams_93bd98[k][0], gEqParams_93bd98[k][1], gEqParams_93bd98[k][2] * a1};
            fx->SetAllParameters(p);
            fx->Release();
        }
    }
}

// a stopping stream's buffer stopped now (its fades cancelled); a stopped one with a decoder starts over
// 0x4fda20
void CAEStreamingChannel::SetReady() {
    if (m_nState == STREAM_STATE_STOPPING) {
        gVolumeFader.Func_4fa800(m_pBuffer);
        m_pBuffer->Stop();
        m_nState = STREAM_STATE_STOPPED;
    }
    if (m_nState == STREAM_STATE_STOPPED && m_pDecoder)
        m_nState = -2;
}

// 0x4fda70
bool CAEStreamingChannel::IsSoundPlaying() {
    int st = m_nState;
    return st == STREAM_STATE_PLAYING || st == STREAM_STATE_ENDED || st == STREAM_STATE_STOPPING
        || st == STREAM_STATE_PLAY_REQUESTED;
}

// speed: 0 pauses (fade out, state -7), else the frequency and a paused stream resumes
// 0x4fda90
void CAEStreamingChannel::Vfunc9(float speed) {
    if (speed == 0.0f) {
        if (m_pBuffer) {
            int st = m_nState;
            if (st != STREAM_STATE_STOPPED && st != STREAM_STATE_STOPPING && st != -2) {
                if (IsPlaying() || m_nState == STREAM_STATE_PLAY_REQUESTED) {
                    if (!gVolumeFader.Fade(m_pBuffer, -100.0f, 0x23, 1))
                        m_pBuffer->Stop();
                }
                m_nState = STREAM_STATE_STARTING;
            }
        }
        return;
    }
    SetFrequency_4e1cc0((unsigned short)(int)((float)(unsigned)m_nFrequency * speed));
    if (m_nState == STREAM_STATE_STARTING) {
        if (m_pBuffer) {
            m_pBuffer->SetVolume(-10000);
            m_pBuffer->Play(0, 0, field_44 != 0);
            if (!gVolumeFader.Fade(m_pBuffer, m_fVolume, 0x23, 0))
                m_pBuffer->SetVolume((LONG)(m_fVolume * 100.0));
        }
        m_nState = STREAM_STATE_PLAY_REQUESTED;
    }
}


// 0x4fdbe0
void CAEStreamingChannel::FadeOutAndStop() {
    if (m_pBuffer && IsPlaying()) {
        if (!gVolumeFader.Fade(m_pBuffer, -100.0f, 0x23, 1))
            m_pBuffer->Stop();
        m_nState = STREAM_STATE_STARTING;
    }
}

// 0x4fdc30
void CAEStreamingChannel::Stop() {
    if (!gVolumeFader.Fade(m_pBuffer, -100.0f, 0x23, 1))
        m_pBuffer->Stop();
    m_nState = STREAM_STATE_STOPPING;
    m_nStopTicks = 0;
    m_nPlayTime = 0;
}

// 0x4fdc80
CAEStreamingChannel::~CAEStreamingChannel() {
    if (!gVolumeFader.Fade(m_pBuffer, -100.0f, 0x23, 1))
        m_pBuffer->Stop();
    m_nState = STREAM_STATE_STOPPING;
    m_nStopTicks = 0;
    m_nPlayTime = 0;
    if (m_pBuffer)
        ((IDirectSoundBuffer8*)m_pBuffer)->SetFX(0, 0, 0);
    if (m_pSilenceBuffer)
        m_pSilenceBuffer->Release();
    m_pSilenceBuffer = 0;
    if (m_pBuffer)
        m_pBuffer->Release();
    m_pBuffer = 0;
    if (m_pDecoder) {
        delete m_pDecoder;
        m_pDecoder = 0;
    }
    if (m_pNextDecoder) {
        delete m_pNextDecoder;
        m_pNextDecoder = 0;
    }
}

// stereo 48 kHz 16-bit streaming buffer at +0x8
// 0x4fdd80
bool CAEStreamingChannel::Initialise() {
    bool ok = false;
    CoInitialize(0);
    DSBUFFERDESC desc = {0};
    desc.guid3DAlgorithm = gGuidNull;
    m_format.cbSize = 0;
    m_format.wFormatTag = WAVE_FORMAT_PCM;
    desc.lpwfxFormat = &m_format;
    m_format.nChannels = 2;
    desc.dwSize = sizeof(desc);
    desc.dwBufferBytes = 0xc0000;
    desc.dwReserved = 0;
    desc.dwFlags = 0x182a8;
    m_format.nSamplesPerSec = 48000;
    m_format.nAvgBytesPerSec = 192000;
    m_format.nBlockAlign = 4;
    m_format.wBitsPerSample = 16;
    IDirectSound8* ds = m_pDirectSound;
    if (SUCCEEDED(ds->CreateSoundBuffer(&desc, &m_pBuffer, 0))) {
        ok = true;
        field_60 = 1;
        SetFrequency((unsigned short)m_format.nSamplesPerSec);
        m_pBufferData = m_aBuffer;
        field_44 = 1;
    }
    CreateSilenceBuffer();
    return ok;
}

// a new decoder for the stream (the old one deleted; a2: stop first); the whole buffer filled from it,
// every sample or-ed with 1 (sic, as the original), position 0, the decoder's sample rate
// 0x4fde60
void CAEStreamingChannel::PrepareStream(CAEStreamingDecoder* decoder, unsigned char a1, int a2) {
    if (!decoder || !m_pBuffer)
        return;
    if ((char)a2) {
        int st = m_nState;
        if ((st == STREAM_STATE_PLAYING || st == STREAM_STATE_ENDED || st == STREAM_STATE_PLAY_REQUESTED)
            && !gVolumeFader.Fade(m_pBuffer, -100.0f, 0x23, 1))
            m_pBuffer->Stop();
        m_nState = STREAM_STATE_STOPPED;
    }
    if (m_pDecoder) {
        delete m_pDecoder;
        m_pDecoder = 0;
    }
    field_61 = a1 & 1;
    m_pDecoder = decoder;
    void* p;
    DWORD len;
    if (m_pBuffer->Lock(0, 0, &p, &len, 0, 0, DSBLOCK_ENTIREBUFFER) >= 0) {
        unsigned n = FillBuffer(p, len);
        if (n == len)
            field_64 = 0;
        else {
            memset((char*)p + n, 0, len - n);
            field_64 = 1;
        }
        for (unsigned i = 0; i < len >> 2; i++)
            ((unsigned*)p)[i] |= 0x10001;
        m_pBuffer->Unlock(p, len, 0, 0);
    }
    if (m_nState != STREAM_STATE_PLAYING && m_nState != STREAM_STATE_PLAY_REQUESTED)
        m_nState = -2;
    m_nPlayingHalf = 0;
    SetFrequency((unsigned short)m_pDecoder->GetSampleRate());
    field_62 = 0;
    field_63 = 0;
    field_45 = 0;
    m_pBuffer->SetCurrentPosition(0);
    m_nPlayTime = 0;
    SetFrequency((unsigned short)m_pDecoder->GetSampleRate());
}


// streaming service: state changes, then refills the half of the 0xc0000-byte buffer not playing
// 0x4fdff0
void CAEStreamingChannel::Service() {
    UpdateStatus();
    if (m_nBufferStatus & DSBSTATUS_PLAYING) {
        int st = m_nState;
        if (st == STREAM_STATE_PLAY_REQUESTED)
            m_nState = STREAM_STATE_PLAYING;
        else if (st != STREAM_STATE_PLAYING && st != STREAM_STATE_ENDED) {
            if (st == STREAM_STATE_STOPPING) {
                if (++m_nStopTicks > 6)
                    m_pBuffer->Stop();
            } else {
                m_nStopTicks = 0;
                if (st != -2 && st == STREAM_STATE_STOPPED)
                    m_pBuffer->Stop();
            }
        }
    } else if (m_nState == STREAM_STATE_STOPPING)
        m_nState = STREAM_STATE_STOPPED;
    if (m_nState == STREAM_STATE_PLAYING && m_nBufferStatus == 0)
        m_nState = STREAM_STATE_STARTING;
    int st = m_nState;
    if (st != STREAM_STATE_PLAYING && st != STREAM_STATE_ENDED && st != STREAM_STATE_STARTING)
        return;
    if (m_pDecoder->GetSampleRate() != m_nFrequency)
        SetFrequency((unsigned short)m_pDecoder->GetSampleRate());
    DWORD play;
    m_pBuffer->GetCurrentPosition(&play, 0);
    unsigned char half = (unsigned char)(play / 0x60000);
    if (half == m_nPlayingHalf)
        return;
    unsigned got = 0;
    if (m_nState == STREAM_STATE_ENDED) {
        if (field_45) {
            m_pBuffer->Stop();
            m_nState = STREAM_STATE_STOPPED;
            field_45 = 0;
            return;
        }
        CAEStreamingDecoder* next = m_pNextDecoder;
        if (next) {
            m_pNextDecoder = 0;
            m_nState = STREAM_STATE_STARTING;
            if (!gVolumeFader.Fade(m_pBuffer, -100.0f, 0x23, 1))
                m_pBuffer->Stop();
            m_nPlayTime = 0;
            PrepareStream(next, 0, 0);
            Play(0, 0, 1.0f);
            return;
        }
        field_45 = 1;
    } else if (field_63) {
        field_62 = 1;
        field_63 = 0;
    } else if (field_62) {
        CAEStreamingDecoder* next = m_pNextDecoder;
        m_pNextDecoder = 0;
        m_nState = STREAM_STATE_STARTING;
        if (!gVolumeFader.Fade(m_pBuffer, -100.0f, 0x23, 1))
            m_pBuffer->Stop();
        m_nPlayTime = 0;
        PrepareStream(next, 0, 0);
        Play(0, 0, 1.0f);
        return;
    } else if (!field_64) {
        got = FillBuffer(m_pBufferData, 0x60000);
        m_nFilledHalf = half;
    } else {
        m_nState = STREAM_STATE_ENDED;
        return;
    }
    void* p;
    DWORD n;
    if (SUCCEEDED(m_pBuffer->Lock(m_nPlayingHalf * 0x60000, 0x60000, &p, &n, 0, 0, 0))) {
        if (got)
            memcpy(p, m_pBufferData, got < n ? got : n);
        memset((char*)p + got, 0, 0x60000 - got);
        for (unsigned i = 0; i < n / 4; i++)
            ((DWORD*)p)[i] |= 0x10001;
        m_pBuffer->Unlock(p, n, 0, 0);
    }
    m_nPlayingHalf = half;
}

// 0x4fe310 target: ??_GCAEStreamingChannel@@UAEPAXI@Z

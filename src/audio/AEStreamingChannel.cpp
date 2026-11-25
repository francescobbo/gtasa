// AEStreamingChannel.cpp (name inferred from class), units.txt row 0x4fd1c0-0x4fe331: CAEStreamingChannel (RTTI).
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include <windows.h>
#include <mmsystem.h>
#include <dsound.h>
#include <string.h>
#include "AEAudioChannel.h"
#include "AEStreamingDecoder.h"
#include "AEVolumeFader.h"
extern const GUID g_8a29ec; // 0x8a29ec: 3D algorithm GUID
unsigned __int64 Func_4e44e0(); // 0x4e44e0: milliseconds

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
void CAEStreamingChannel::Vfunc6() {}

// 0x4fd230
int CAEStreamingChannel::GetLength() {
    if (!m_pDecoder)
        return -1;
    return m_pDecoder->GetStreamLengthMs();
}

// play time in ms, refreshed from the buffer position once a second
// 0x4fd3e0
int CAEStreamingChannel::GetPlayTime() {
    int st = m_nState;
    if (st != STREAM_STATE_PLAY_REQUESTED && st != STREAM_STATE_PLAYING && st != STREAM_STATE_STARTING)
        return st;
    unsigned __int64 last = m_nLastPlayTimeUpdate;
    if (Func_4e44e0() - last >= 1000)
        return UpdatePlayTime();
    return (int)Func_4e44e0() + m_nPlayTime - (int)last;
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

// looping silent buffer at +0x60090
// 0x4fd680
void CAEStreamingChannel::CreateSilenceBuffer() {
    DSBUFFERDESC desc;
    desc.dwSize = sizeof(desc);
    desc.dwFlags = DSBCAPS_GETCURRENTPOSITION2 | DSBCAPS_LOCSOFTWARE;
    desc.dwBufferBytes = 0x8000;
    desc.dwReserved = 0;
    desc.lpwfxFormat = &m_format;
    desc.guid3DAlgorithm = g_8a29ec;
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


// 0x4fdbe0
void CAEStreamingChannel::FadeOutAndStop() {
    if (m_pBuffer && IsPlaying()) {
        if (!gVolumeFader.Fade(m_pBuffer, -100.0f, 0x23, 1))
            m_pBuffer->Stop();
        m_nState = STREAM_STATE_STARTING;
    }
}

// stereo 48 kHz 16-bit streaming buffer at +0x8
// 0x4fdd80
bool CAEStreamingChannel::Initialise() {
    bool ok = false;
    CoInitialize(0);
    DSBUFFERDESC desc = {0};
    desc.guid3DAlgorithm = g_8a29ec;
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
            Func_4fde60(next, 0, 0);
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
        Func_4fde60(next, 0, 0);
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


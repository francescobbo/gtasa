#include "AEAudioData.h"
// AEStreamingChannel.cpp (name inferred from class), units.txt row 0x4fd1c0-0x4fe331: CAEStreamingChannel (RTTI).
// Stream state, decoded half-buffer refill, and bass EQ. Names follow gta-reversed/SDK;
// the shared header preserves the Steam layout and ten-slot vtable.
#include <windows.h>
#include "AEAudioUtility.h"
#include <mmsystem.h>
#include <dsound.h>
#include <string.h>
#include "AEAudioChannel.h"
#include "AEStreamingDecoder.h"
#include "AESmoothFadeThread.h"

// GUIDs in .rdata, read from the exe (the GUID's Data1..Data4 fields in order)
extern const GUID gGuidAllObjects = {0xaa114de5, 0xc262, 0x4169, {0xa1, 0xc8, 0x23, 0xd6, 0x98, 0xcc, 0x73, 0xb5}};  // 0x8a278c
extern const GUID gIID_IDirectSoundFXParamEq = {0xc03ca9fe, 0xfe90, 0x4204, {0x80, 0x78, 0x82, 0x33, 0x4c, 0xd1, 0x77, 0xda}};  // 0x8a286c
extern const GUID gGuidStandardParamEq = {0x120ced89, 0x3bf4, 0x4173, {0xa1, 0x32, 0x3c, 0xb4, 0x06, 0xcf, 0x32, 0x31}};  // 0x8a295c
extern const GUID gGuidNull = {0, 0, 0, {0, 0, 0, 0, 0, 0, 0, 0}};  // 0x8a29ec

// 0x4fd1c0
CAEStreamingChannel::CAEStreamingChannel(IDirectSound8* directSound, short channelId) : CAEAudioChannel(directSound, channelId, 48000, 16) {
    m_fEQScaleFactor = 1.0f;
    m_bInitialised = m_bLoopTrack = m_bNeedSwitch = m_bSilenced = 0;
    m_bNeedToFinish = m_bEQEnabled = m_nPlayingHalf = m_nFilledHalf = 0;
    m_pDecodedBuffer = 0;
    m_pDecoder = 0;
    m_pNextDecoder = 0;
    m_nDecoderPlayTimeMs = 0;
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

// play time in ms from the play cursor, the half of the buffer being filled and the decoder's time;
// never going back, at most the decoder's time
// 0x4fd250
int CAEStreamingChannel::UpdatePlayTime() {
    if (m_nState == STREAM_STATE_PAUSED)
        return m_nPlayTime;
    if (CAEAudioUtility::GetCurrentTimeInMS() - m_nLastPlayTimeUpdate < 1000)
        return GetPlayTime();
    DWORD playCursor;
    m_pBuffer->GetCurrentPosition(&playCursor, 0);
    float decoderTimeMs = (float)m_nDecoderPlayTimeMs;
    unsigned char filledHalf = m_nFilledHalf;
    double bytesPerMs = (float)(unsigned)m_nFrequency * (double)0.004f;
    float halfBufferMs = (float)(393216.0 / bytesPerMs);
    float cursorTimeMs = (float)((float)playCursor / bytesPerMs);
    int playTimeMs;
    if (!(unsigned char)(playCursor / STREAM_BUFFER_HALF_SIZE)) {
        if (!filledHalf)
            playTimeMs = (int)(decoderTimeMs - halfBufferMs + cursorTimeMs);
        else
            playTimeMs = (int)(cursorTimeMs + decoderTimeMs);
    } else {
        if (filledHalf == 1)
            playTimeMs = (int)((cursorTimeMs - halfBufferMs) + (decoderTimeMs - halfBufferMs));
        else
            playTimeMs = (int)((cursorTimeMs - halfBufferMs) + decoderTimeMs);
    }
    float playTimeFloat = (float)playTimeMs;
    if (playTimeFloat >= halfBufferMs)
        playTimeMs = (int)(playTimeFloat - halfBufferMs);
    if (playTimeMs < m_nPlayTime)
        playTimeMs = m_nPlayTime;
    if ((float)playTimeMs > decoderTimeMs)
        playTimeMs = (int)decoderTimeMs;
    m_nPlayTime = playTimeMs <= 0 ? 0 : playTimeMs;
    m_nLastPlayTimeUpdate = CAEAudioUtility::GetCurrentTimeInMS();
    return m_nPlayTime;
}

// 0x4fd3e0
int CAEStreamingChannel::GetPlayTime() {
    int state = m_nState;
    if (state != STREAM_STATE_PLAY_REQUESTED && state != STREAM_STATE_PLAYING && state != STREAM_STATE_PAUSED)
        return state;
    if (CAEAudioUtility::GetCurrentTimeInMS() - m_nLastPlayTimeUpdate < 1000)
        return (int)CAEAudioUtility::GetCurrentTimeInMS() + (m_nPlayTime - (int)m_nLastPlayTimeUpdate);
    return UpdatePlayTime();
}

// 0x4fd440
int CAEStreamingChannel::GetActiveTrackID() {
    if (m_pDecoder)
        return m_pDecoder->GetStreamID();
    return -1;
}

// 0x4fd460
int CAEStreamingChannel::GetPlayingTrackID() {
    if (m_pDecoder) {
        int state = m_nState;
        if (state == STREAM_STATE_PLAYING || state == STREAM_STATE_ENDED || state == STREAM_STATE_PLAY_REQUESTED || state == STREAM_STATE_STOPPING || state == STREAM_STATE_PAUSED)
            return m_pDecoder->GetStreamID();
    }
    return -1;
}

// 0x4fd4a0
void CAEStreamingChannel::StopAndReset(bool stopping) {
    if (!gVolumeFader.Fade(m_pBuffer, -100.0f, 0x23, 1))
        m_pBuffer->Stop();
    m_nPlayTime = 0;
    if (stopping) {
        m_nState = STREAM_STATE_STOPPING;
        m_nStopTicks = 0;
    }
}

DSFXParamEq gBassEqParameters[4] = {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {80.0f, 30.0f, 4.0f}, {180.0f, 30.0f, 1.5f}}; // 0x93bd98, centre/bandwidth/gain for the four effects
// adds the two EQ effects to the buffer (stopped meanwhile if playing), their parameters the "off" ones
// 0x4fd500
bool CAEStreamingChannel::AddFX() {
    bool wasPlaying = false;
    if (m_bEQEnabled)
        return true;
    DSEFFECTDESC effects[2];
    effects[0].dwFlags = 0;
    effects[0].dwReserved2 = 0;
    effects[0].dwReserved1 = 0;
    effects[0].dwSize = sizeof(DSEFFECTDESC);
    effects[0].guidDSFXClass = gGuidStandardParamEq;
    effects[1].dwFlags = 0;
    effects[1].dwReserved2 = 0;
    effects[1].dwReserved1 = 0;
    effects[1].dwSize = sizeof(DSEFFECTDESC);
    effects[1].guidDSFXClass = gGuidStandardParamEq;
    if (m_nBufferStatus & DSBSTATUS_PLAYING) {
        m_pBuffer->Stop();
        wasPlaying = true;
    }
    DWORD effectResults[2];
    IDirectSoundBuffer8* buffer8 = (IDirectSoundBuffer8*)m_pBuffer;
    if (buffer8->SetFX(2, effects, effectResults) < 0)
        return false;
    IDirectSoundFXParamEq* equalizer;
    ((IDirectSoundBuffer8*)m_pBuffer)->GetObjectInPath(gGuidAllObjects, 0, gIID_IDirectSoundFXParamEq, (void**)&equalizer);
    equalizer->SetAllParameters(&gBassEqParameters[0]);
    equalizer->Release();
    ((IDirectSoundBuffer8*)m_pBuffer)->GetObjectInPath(gGuidAllObjects, 1, gIID_IDirectSoundFXParamEq, (void**)&equalizer);
    equalizer->SetAllParameters(&gBassEqParameters[1]);
    equalizer->Release();
    if (wasPlaying)
        m_pBuffer->Play(0, 0, DSBPLAY_LOOPING);
    m_bEQEnabled = 1;
    return true;
}

// 0x4fd630
void CAEStreamingChannel::RemoveFX() {
    bool wasPlaying = false;
    if (m_nBufferStatus & DSBSTATUS_PLAYING) {
        m_pBuffer->Stop();
        wasPlaying = true;
    }
    ((IDirectSoundBuffer8*)m_pBuffer)->SetFX(0, 0, 0);
    if (wasPlaying)
        m_pBuffer->Play(0, 0, DSBPLAY_LOOPING);
    m_bEQEnabled = 0;
}

// looping silent buffer at +0x60090
// 0x4fd680
void CAEStreamingChannel::InitialiseSilence() {
    DSBUFFERDESC bufferDesc;
    bufferDesc.guid3DAlgorithm = gGuidNull;
    bufferDesc.lpwfxFormat = &m_format;
    bufferDesc.dwBufferBytes = 0x8000;
    bufferDesc.dwReserved = 0;
    bufferDesc.dwSize = sizeof(bufferDesc);
    bufferDesc.dwFlags = DSBCAPS_GLOBALFOCUS | DSBCAPS_LOCSOFTWARE;
    IDirectSound8* directSound = m_pDirectSound;
    IDirectSoundBuffer** buffer = &m_pSilenceBuffer;
    if (FAILED(directSound->CreateSoundBuffer(&bufferDesc, buffer, 0)))
        return;
    void* lockedData;
    DWORD lockedBytes;
    (*buffer)->Lock(0, 0, &lockedData, &lockedBytes, 0, 0, DSBLOCK_ENTIREBUFFER);
    memset(lockedData, 0, lockedBytes);
    (*buffer)->Unlock(lockedData, lockedBytes, 0, 0);
    (*buffer)->Play(0, 0, DSBPLAY_LOOPING);
}

// (Re)start from the buffer beginning. Track flag bit 0 loops the decoder.
// 0x4fd740
void CAEStreamingChannel::Play(int startOffsetMs, int trackFlags, float frequencyFactor) {
    if (!m_pDecoder || !m_pBuffer)
        return;
    if (m_nState != STREAM_STATE_PAUSED)
        m_bLoopTrack = trackFlags & 1;
    if (m_nBufferStatus & DSBSTATUS_PLAYING) {
        gVolumeFader.CancelBufferFades(m_pBuffer);
        m_pBuffer->Stop();
        m_nState = STREAM_STATE_STOPPED;
    }
    m_nPlayTime = 0;
    m_nState = STREAM_STATE_PLAY_REQUESTED;
    m_pBuffer->SetVolume((LONG)(m_fVolume * 100.0));
    m_pBuffer->Play(0, 0, DSBPLAY_LOOPING);
}

// 0x4fd7e0
bool CAEStreamingChannel::SetNextStream(CAEStreamingDecoder* next) {
    if (m_pNextDecoder) {
        delete m_pNextDecoder;
        m_pNextDecoder = 0;
    }
    m_pNextDecoder = next;
    return 0; // the original returns 0 (xor eax,eax; ret 4)
}

// decoded data into buf; at the end of the decoder: loops it, chains the next decoder (same sample
// rate), or pads with silence (+0x63) / ends the stream
// 0x4fd830
unsigned CAEStreamingChannel::FillBuffer(void* buffer, unsigned size) {
    unsigned bytesRead = m_pDecoder->FillBuffer(buffer, size);
    if (bytesRead < size) {
        m_nPlayTime = 0;
        if (m_bLoopTrack) {
            do {
                m_pDecoder->SetCursor(1);
                bytesRead += m_pDecoder->FillBuffer((char*)buffer + bytesRead, size - bytesRead);
            } while (bytesRead < size);
        } else {
            CAEStreamingDecoder* nextDecoder = m_pNextDecoder;
            if (nextDecoder) {
                if (m_pDecoder->GetSampleRate() == nextDecoder->GetSampleRate()) {
                    if (m_pDecoder)
                        delete m_pDecoder;
                    m_pDecoder = m_pNextDecoder;
                    m_pNextDecoder = 0;
                    bytesRead += m_pDecoder->FillBuffer((char*)buffer + bytesRead, size - bytesRead);
                } else {
                    memset((char*)buffer + bytesRead, 0, size - bytesRead);
                    bytesRead = size;
                    m_bSilenced = 1;
                }
            } else
                m_nState = STREAM_STATE_ENDED;
        }
    }
    if (m_pDecoder)
        m_nDecoderPlayTimeMs = m_pDecoder->GetStreamPlayTimeMs();
    return bytesRead;
}

// Enable the two parametric EQ effects with scaled gain, or remove them.
// 0x4fd960
void CAEStreamingChannel::SetBassEQ(char mode, float gain) {
    if (!mode) {
        if (m_bEQEnabled)
            RemoveFX();
        return;
    }
    if (!m_bEQEnabled && !AddFX())
        return;
    for (int effectIndex = 0; effectIndex < 2; effectIndex++) {
        IDirectSoundFXParamEq* equalizer;
        if (((IDirectSoundBuffer8*)m_pBuffer)->GetObjectInPath(gGuidAllObjects, effectIndex, gIID_IDirectSoundFXParamEq, (void**)&equalizer) >= 0) {
            int parameterIndex = effectIndex + mode * 2;
            DSFXParamEq parameters = gBassEqParameters[parameterIndex];
            parameters.fGain *= gain;
            equalizer->SetAllParameters(&parameters);
            equalizer->Release();
        }
    }
}

// a stopping stream's buffer stopped now (its fades cancelled); a stopped one with a decoder starts over
// 0x4fda20
void CAEStreamingChannel::SetReady() {
    if (m_nState == STREAM_STATE_STOPPING) {
        gVolumeFader.CancelBufferFades(m_pBuffer);
        m_pBuffer->Stop();
        m_nState = STREAM_STATE_STOPPED;
    }
    if (m_nState == STREAM_STATE_STOPPED && m_pDecoder)
        m_nState = STREAM_STATE_READY;
}

// 0x4fda70
bool CAEStreamingChannel::IsSoundPlaying() {
    if (m_nState == STREAM_STATE_PLAYING || m_nState == STREAM_STATE_ENDED || m_nState == STREAM_STATE_STOPPING || m_nState == STREAM_STATE_PLAY_REQUESTED)
        return true;
    return false;
}

// A zero frequency factor pauses; otherwise update frequency and resume a paused stream.
// 0x4fda90
void CAEStreamingChannel::SetFrequencyScalingFactor(float speed) {
    if (speed == 0.0f) {
        if (m_pBuffer) {
            int state = m_nState;
            if (state != STREAM_STATE_STOPPED && state != STREAM_STATE_STOPPING && state != STREAM_STATE_READY) {
                if (IsPlaying() || m_nState == STREAM_STATE_PLAY_REQUESTED) {
                    if (!gVolumeFader.Fade(m_pBuffer, -100.0f, 0x23, 1))
                        m_pBuffer->Stop();
                }
                m_nState = STREAM_STATE_PAUSED;
            }
        }
        return;
    }
    SetFrequency((unsigned short)(int)((float)(unsigned)m_nOriginalFrequency * speed));
    if (m_nState == STREAM_STATE_PAUSED) {
        if (m_pBuffer) {
            m_pBuffer->SetVolume(-10000);
            m_pBuffer->Play(0, 0, m_bLooped != 0);
            if (!gVolumeFader.Fade(m_pBuffer, m_fVolume, 0x23, 0))
                m_pBuffer->SetVolume((LONG)(m_fVolume * 100.0));
        }
        m_nState = STREAM_STATE_PLAY_REQUESTED;
    }
}

// 0x4fdbe0
void CAEStreamingChannel::Pause() {
    if (m_pBuffer && IsPlaying()) {
        if (!gVolumeFader.Fade(m_pBuffer, -100.0f, 0x23, 1))
            m_pBuffer->Stop();
        m_nState = STREAM_STATE_PAUSED;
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
    bool initialised = false;
    CoInitialize(0);
    DSBUFFERDESC bufferDesc = {0};
    bufferDesc.guid3DAlgorithm = gGuidNull;
    m_format.cbSize = 0;
    m_format.wFormatTag = WAVE_FORMAT_PCM;
    bufferDesc.lpwfxFormat = &m_format;
    IDirectSound8* directSound = m_pDirectSound;
    m_format.nChannels = 2;
    bufferDesc.dwSize = sizeof(bufferDesc);
    bufferDesc.dwBufferBytes = STREAM_BUFFER_SIZE;
    bufferDesc.dwReserved = 0;
    bufferDesc.dwFlags = DSBCAPS_LOCSOFTWARE | DSBCAPS_CTRLFREQUENCY | DSBCAPS_CTRLVOLUME | DSBCAPS_CTRLFX | DSBCAPS_GLOBALFOCUS | DSBCAPS_GETCURRENTPOSITION2;
    m_format.nSamplesPerSec = 48000;
    m_format.nAvgBytesPerSec = 192000;
    m_format.nBlockAlign = 4;
    m_format.wBitsPerSample = 16;
    if (SUCCEEDED(directSound->CreateSoundBuffer(&bufferDesc, &m_pBuffer, 0))) {
        initialised = true;
        m_bInitialised = 1;
        SetOriginalFrequency((unsigned short)m_format.nSamplesPerSec);
        m_pDecodedBuffer = m_aBuffer;
        m_bLooped = 1;
    }
    InitialiseSilence();
    return initialised;
}

// Prepare a new decoder (optionally stopping the current stream) and fill the playback buffer;
// every sample or-ed with 1 (sic, as the original), position 0, the decoder's sample rate
// 0x4fde60
int CAEStreamingChannel::PrepareStream(CAEStreamingDecoder* decoder, unsigned char trackFlags, int stopCurrent) {
    if (!decoder || !m_pBuffer)
        return -1;
    if ((char)stopCurrent) {
        int state = m_nState;
        if ((state == STREAM_STATE_PLAYING || state == STREAM_STATE_ENDED || state == STREAM_STATE_PLAY_REQUESTED) && !gVolumeFader.Fade(m_pBuffer, -100.0f, 0x23, 1))
            m_pBuffer->Stop();
        m_nState = STREAM_STATE_STOPPED;
    }
    if (m_pDecoder) {
        delete m_pDecoder;
        m_pDecoder = 0;
    }
    m_bLoopTrack = trackFlags & 1;
    m_pDecoder = decoder;
    void* lockedData;
    DWORD lockedBytes;
    if (m_pBuffer->Lock(0, 0, &lockedData, &lockedBytes, 0, 0, DSBLOCK_ENTIREBUFFER) >= 0) {
        unsigned bytesRead = FillBuffer(lockedData, lockedBytes);
        if (bytesRead != lockedBytes) {
            memset((char*)lockedData + bytesRead, 0, lockedBytes - bytesRead);
            m_bNeedToFinish = 1;
        } else
            m_bNeedToFinish = 0;
        for (unsigned wordIndex = 0; wordIndex < lockedBytes >> 2; wordIndex++)
            ((unsigned*)lockedData)[wordIndex] |= 0x10001;
        m_pBuffer->Unlock(lockedData, lockedBytes, 0, 0);
    }
    if (m_nState != STREAM_STATE_PLAYING && m_nState != STREAM_STATE_PLAY_REQUESTED)
        m_nState = STREAM_STATE_READY;
    m_nPlayingHalf = 0;
    SetOriginalFrequency((unsigned short)m_pDecoder->GetSampleRate());
    m_bNeedSwitch = 0;
    m_bSilenced = 0;
    m_bShouldStop = 0;
    m_pBuffer->SetCurrentPosition(0);
    m_nPlayTime = 0;
    SetOriginalFrequency((unsigned short)m_pDecoder->GetSampleRate());
    return 0;
}

// streaming service: state changes, then refills the half of the STREAM_BUFFER_SIZE-byte buffer not playing
// 0x4fdff0
void CAEStreamingChannel::Service() {
    UpdateStatus();
    if (m_nBufferStatus & DSBSTATUS_PLAYING) {
        int state = m_nState;
        if (state == STREAM_STATE_PLAY_REQUESTED)
            m_nState = STREAM_STATE_PLAYING;
        else if (state != STREAM_STATE_PLAYING && state != STREAM_STATE_ENDED) {
            if (state == STREAM_STATE_STOPPING) {
                if (++m_nStopTicks > 6)
                    m_pBuffer->Stop();
            } else {
                m_nStopTicks = 0;
                if (state != STREAM_STATE_READY && state == STREAM_STATE_STOPPED)
                    m_pBuffer->Stop();
            }
        }
    } else if (m_nState == STREAM_STATE_STOPPING)
        m_nState = STREAM_STATE_STOPPED;
    if (m_nState == STREAM_STATE_PLAYING && m_nBufferStatus == 0)
        m_nState = STREAM_STATE_PAUSED;
    int state = m_nState;
    if (state != STREAM_STATE_PLAYING && state != STREAM_STATE_ENDED && state != STREAM_STATE_PAUSED)
        return;
    if (m_pDecoder->GetSampleRate() != m_nOriginalFrequency)
        SetOriginalFrequency((unsigned short)m_pDecoder->GetSampleRate());
    DWORD playCursor;
    m_pBuffer->GetCurrentPosition(&playCursor, 0);
    unsigned char playingHalf = (unsigned char)(playCursor / STREAM_BUFFER_HALF_SIZE);
    if (playingHalf == m_nPlayingHalf)
        return;
    unsigned bytesRead = 0;
    if (m_nState == STREAM_STATE_ENDED) {
        if (m_bShouldStop) {
            m_pBuffer->Stop();
            m_nState = STREAM_STATE_STOPPED;
            m_bShouldStop = 0;
            return;
        }
        CAEStreamingDecoder* nextDecoder = m_pNextDecoder;
        if (nextDecoder) {
            m_pNextDecoder = 0;
            m_nState = STREAM_STATE_PAUSED;
            if (!gVolumeFader.Fade(m_pBuffer, -100.0f, 0x23, 1))
                m_pBuffer->Stop();
            m_nPlayTime = 0;
            PrepareStream(nextDecoder, 0, 0);
            Play(0, 0, 1.0f);
            return;
        }
        m_bShouldStop = 1;
    } else if (m_bSilenced) {
        m_bNeedSwitch = 1;
        m_bSilenced = 0;
    } else if (m_bNeedSwitch) {
        CAEStreamingDecoder* nextDecoder = m_pNextDecoder;
        m_pNextDecoder = 0;
        m_nState = STREAM_STATE_PAUSED;
        if (!gVolumeFader.Fade(m_pBuffer, -100.0f, 0x23, 1))
            m_pBuffer->Stop();
        m_nPlayTime = 0;
        PrepareStream(nextDecoder, 0, 0);
        Play(0, 0, 1.0f);
        return;
    } else if (!m_bNeedToFinish) {
        bytesRead = FillBuffer(m_pDecodedBuffer, STREAM_BUFFER_HALF_SIZE);
        m_nFilledHalf = playingHalf;
    } else {
        m_nState = STREAM_STATE_ENDED;
        return;
    }
    void* lockedData;
    DWORD lockedBytes;
    if (SUCCEEDED(m_pBuffer->Lock(m_nPlayingHalf * STREAM_BUFFER_HALF_SIZE, STREAM_BUFFER_HALF_SIZE, &lockedData, &lockedBytes, 0, 0, 0))) {
        if (bytesRead)
            memcpy(lockedData, m_pDecodedBuffer, bytesRead < lockedBytes ? bytesRead : lockedBytes);
        memset((char*)lockedData + bytesRead, 0, STREAM_BUFFER_HALF_SIZE - bytesRead);
        for (unsigned wordIndex = 0; wordIndex < lockedBytes / 4; wordIndex++)
            ((DWORD*)lockedData)[wordIndex] |= 0x10001;
        m_pBuffer->Unlock(lockedData, lockedBytes, 0, 0);
    }
    m_nPlayingHalf = playingHalf;
}

// 0x4fe310 target: ??_GCAEStreamingChannel@@UAEPAXI@Z

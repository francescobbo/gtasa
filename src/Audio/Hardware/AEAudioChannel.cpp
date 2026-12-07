#include "AEAudioData.h"
#include "AEAudioHardware.h"
#include "AESmoothFadeThread.h"
// CAEAudioChannel, 0x4e1ae0-0x4e20f2 (RTTI).
// DirectSound buffer controls; names follow gta-reversed and the Windows SDK.
// Steam adds virtual SetVolume before SetFrequencyScalingFactor.
#include <windows.h>
#include <mmsystem.h>
#include <dsound.h>
#include "AEAudioChannel.h"
#include <math.h>
#include "Vector.h"
#include "AEAudioUtility.h"
int gEaxEnvironments[48] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 2, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 3}; // 0x91c258

// the GUIDs the channel queries and sets (.rdata 0x8a27fc / 0x8a8b44; the values are the SDK's IID_IKsPropertySet and DSPROPSETID_EAX_SourceProperties)
extern const GUID gIID_IKsPropertySet = {0x31efac30, 0x515c, 0x11d0, {0xa9, 0xaa, 0x00, 0xaa, 0x00, 0x61, 0xbe, 0x93}}; // 0x8a27fc
extern const GUID gEaxSourcePropertySet = {0x1b86b823, 0x22df, 0x4eae, {0x8b, 0x3c, 0x12, 0x78, 0x27, 0x42, 0x54, 0xce}}; // 0x8a8b44

// 0x4e1ae0
CAEAudioChannel::CAEAudioChannel(IDirectSound8* directSound, short channelId, int sampleRate, unsigned short bitsPerSample) {
    void* pad596; // unused locals: they shift the register allocation (found by tools/permute.py)
    char pad925;
    m_fVolume = -100.0f;
    m_format.cbSize = 0;
    m_format.nBlockAlign = 2;
    m_format.nChannels = 1;
    m_format.wBitsPerSample = bitsPerSample;
    m_pDirectSound = directSound;
    m_nChannelId = channelId;
    m_nFrequency = sampleRate;
    m_format.nSamplesPerSec = sampleRate;
    m_nOriginalFrequency = sampleRate;
    m_nFlags = 0;
    m_format.nAvgBytesPerSec = (bitsPerSample / 8) * sampleRate;
    m_nBufferStatus = 0;
    m_format.wFormatTag = WAVE_FORMAT_PCM;
    m_pBuffer = NULL;
    m_pDirectSound3DBuffer = NULL;
    m_bPaused = 0;
    m_bLooped = 0;
    m_bShouldStop = 0;
}

int gNumSoundChannelsUsed; // 0xbd6f58

// 0x4e1b60
CAEAudioChannel::~CAEAudioChannel() {
    if (m_pBuffer)
        --gNumSoundChannelsUsed;
    if (m_pBuffer)
        m_pBuffer->Release();
    m_pBuffer = 0;
    if (m_pDirectSound3DBuffer)
        m_pDirectSound3DBuffer->Release();
    m_pDirectSound3DBuffer = 0;
}

// 0x4e1bb0
void CAEAudioChannel::SetPosition(CVector* position) {
    if (m_pBuffer && m_pDirectSound3DBuffer)
        m_pDirectSound3DBuffer->SetPosition(position->x, position->y, position->z, DS3D_DEFERRED);
}

// 0x4e1bf0
float CAEAudioChannel::GetVolume() { return m_fVolume; }

// 0x4e1c00
bool CAEAudioChannel::IsPlaying() { return m_nBufferStatus & DSBSTATUS_PLAYING; }

// 0x4e1c10
DWORD CAEAudioChannel::GetCurrentPosition() {
    DWORD playCursor = 0;
    if (m_pBuffer)
        m_pBuffer->GetCurrentPosition(&playCursor, NULL);
    return playCursor;
}

// 0x4e1c40
int CAEAudioChannel::ConvertFromBytesToMS(int bytes) {
    return ::ConvertFromBytesToMS(bytes, m_format.nSamplesPerSec, m_format.nChannels);
}

// 0x4e1c60
int CAEAudioChannel::ConvertFromMsToBytes(int ms) {
    return ConvertFromMSToBytes(ms, m_format.nSamplesPerSec, m_format.nChannels);
}

// Preserve the original retry pattern, including both Restore calls per iteration.
// 0x4e1c80
bool CAEAudioChannel::RestoreBuffer() {
    while (true) {
        if (m_pBuffer->Restore() == DSERR_BUFFERLOST)
            Sleep(10);
        if (m_pBuffer->Restore() != DSERR_BUFFERLOST)
            return true;
    }
}

// 0x4e1cc0
void CAEAudioChannel::SetFrequency(unsigned short freq) {
    if (m_nFrequency != freq) {
        m_nFrequency = freq;
        if (m_pBuffer)
            m_pBuffer->SetFrequency(freq);
    }
}

// 0x4e1cf0
void CAEAudioChannel::SetOriginalFrequency(unsigned short freq) {
    if (m_nFrequency != freq) {
        m_nFrequency = freq;
        if (m_pBuffer)
            m_pBuffer->SetFrequency(freq);
    }
    m_nOriginalFrequency = freq;
}

// the EAX environment of the buffer: room (from the table at 0x91c258 by type) and a level * 100, through
// IKsPropertySet on the 3D buffer; only with EAX (0xbd7d08 == 1)
// 0x4e1d20
bool CAEAudioChannel::SetReverbAndDepth(char environment, int depth) {
    int roomLevel = depth * 100;
    bool applied = false;
    if (m_pBuffer && m_pDirectSound3DBuffer && AEAudioHardware.m_n3dEffectsQueryResult == 1) {
        IKsPropertySet* propertySet = 0;
        if (m_pDirectSound3DBuffer->QueryInterface(gIID_IKsPropertySet, (void**)&propertySet) >= 0) {
            applied = false;
            if (propertySet->Set(gEaxFxSlot0PropertySet, 2, 0, 0, &gEaxEnvironments[environment], 4) >= 0 && propertySet->Set(gEaxFxSlot0PropertySet, 5, 0, 0, &roomLevel, 4) >= 0)
                applied = true;
            if (propertySet)
                propertySet->Release();
        }
    }
    return applied;
}

// an EAX buffer property (id 7): 0 when on, -10000 when off
// 0x4e1dd0
void CAEAudioChannel::SetNotInRoom(bool onStreet) {
    if (m_pBuffer && m_pDirectSound3DBuffer && AEAudioHardware.m_n3dEffectsQueryResult == 1) {
        IKsPropertySet* propertySet = 0;
        if (m_pDirectSound3DBuffer->QueryInterface(gIID_IKsPropertySet, (void**)&propertySet) == 0) {
            int roomLevel = -10000;
            if (onStreet)
                roomLevel = 0;
            propertySet->Set(gEaxSourcePropertySet, 7, 0, 0, &roomLevel, 4);
            if (propertySet)
                propertySet->Release();
        }
    }
}

// buffer status into +0x5c; a lost buffer is restored
// 0x4e1e50
void CAEAudioChannel::UpdateStatus() {
    m_pBuffer->GetStatus(&m_nBufferStatus);
    if (m_nBufferStatus & DSBSTATUS_BUFFERLOST)
        RestoreBuffer();
}

// Volume in dB; jumps over 60 dB fade (up: duration -2, down: duration -1).
// 0x4e1e80 target: ??_GCAEAudioChannel@@UAEPAXI@Z

// 0x4e1ee0
void CAEAudioChannel::SetVolume(float volume) {
    if (!m_pBuffer)
        return;
    if ((m_nBufferStatus & DSBSTATUS_PLAYING) && fabsf(volume - m_fVolume) > 60.0) {
        if (m_fVolume < volume) {
            if (!gVolumeFader.Fade(m_pBuffer, volume, -2, 0))
                gVolumeFader.SetVolume(m_pBuffer, volume);
        } else if (!gVolumeFader.Fade(m_pBuffer, volume, -1, 0))
            gVolumeFader.SetVolume(m_pBuffer, volume);
    } else
        gVolumeFader.SetVolume(m_pBuffer, volume);
    m_fVolume = volume;
}

// 0x4e1fa0
void CAEAudioChannel::SetFrequencyScalingFactor(float speed) {
    if (speed == 0.0f) {
        if (m_pBuffer && !m_bPaused && (m_nBufferStatus & DSBSTATUS_PLAYING)) {
            if (!gVolumeFader.Fade(m_pBuffer, -100.0f, -1, 1))
                m_pBuffer->Stop();
        }
        m_bPaused = 1;
        return;
    }
    unsigned short frequency = (unsigned short)(int)((float)(unsigned)m_nOriginalFrequency * speed);
    if (m_nFrequency != frequency) {
        m_nFrequency = frequency;
        if (m_pBuffer)
            m_pBuffer->SetFrequency(frequency);
    }
    if (m_bPaused) {
        if (m_pBuffer) {
            DWORD playCursor = 0;
            m_pBuffer->GetCurrentPosition(&playCursor, 0);
            bool needsFadeIn = playCursor > 0;
            if (needsFadeIn)
                m_pBuffer->SetVolume(-10000);
            m_pBuffer->Play(0, 0, m_bLooped != 0);
            if (needsFadeIn && !gVolumeFader.Fade(m_pBuffer, m_fVolume, -2, 0))
                m_pBuffer->SetVolume((LONG)(m_fVolume * 100.0));
        }
        m_bPaused = 0;
    }
}

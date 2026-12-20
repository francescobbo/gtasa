#include "AEAudioUtility.h"
#include "AEAudioGameState.h"
#include "AEAudioData.h"
#include "AEAudioHardware.h"
#include "AEUserTracks.h"
#include "AudioEngine.h"
// Audio hardware and emitted inline helpers; boundaries remain provisional.
// Names follow gta-reversed v1.0 where behavior agrees; layouts are Steam v3.0.
// Includes sound setters and loader deleting destructor emissions.
#include <windows.h>
#include "App.h"
#include <mmsystem.h>
#include <dsound.h>
#include <objbase.h>
#include "AEAudioEntity.h"
#include "AEAudioChannel.h"
#include "AESmoothFadeThread.h"
#include <math.h>
#include <float.h>
#include "Vector.h"
#include "Entity.h"
#include <string.h>
#include "AESound.h"
#include "AEMP3TrackLoader.h"
#include "AEMP3BankLoader.h"
#include "StaticObjects.h"
#include "PsGlobal.h"
#include "utils.h"
#include "MenuMgr.h"
// the DirectSound / EAX interface and property set ids (IIDs in .rdata: 0x8a279c, 0x8a8af4, 0x8a8b04)
extern const GUID gIID_IDirectSound3DListener = {0x279afa84, 0x4981, 0x11ce, {0xa5, 0x21, 0x00, 0x20, 0xaf, 0x0b, 0xe5, 0x60}}; // 0x8a279c
extern const GUID gEaxContextPropertySet = {0x1d4870ad, 0x0def, 0x43c0, {0xa4, 0x0c, 0x52, 0x36, 0x32, 0x29, 0x63, 0x42}}; // 0x8a8af4
extern const GUID gEaxFxSlot0PropertySet = {0xc4d79f1e, 0xf1ac, 0x436b, {0xa8, 0x1d, 0xa7, 0x38, 0xe7, 0x04, 0x54, 0x69}}; // 0x8a8b04
float gGameAccelerationConst_AEAudioHardware1 = 0.0004f; // 0x91c214
float gGameAccelerationConst_AEAudioHardware2 = 0.0004f; // 0x91d97c
class CAEMP3BankLoader;
class CAEMP3TrackLoader;


// Sound hardware start-up (DirectSound 8 through EAX.DLL).
extern "C" __declspec(dllimport) HRESULT WINAPI EAXDirectSoundCreate8(LPCGUID guid, LPDIRECTSOUND8* ds, LPUNKNOWN outer); // 0x8a0034: EAX.DLL #6 (thunk 0x852be0)
// Provisional names: these unused per-unit products are 0.0004f * 10.0.
// Their original purpose is unknown; keep both pinned constants and initializer emissions.
// 0x899dd0 target: ??__EgGameAccelerationConstX10_AEAudioHardware1@@YAXXZ
float gGameAccelerationConstX10_AEAudioHardware1 = gGameAccelerationConst_AEAudioHardware1 * 10.0; // 0xbd6f54
// 0x899e00 target: ??__EgGameAccelerationConstX10_AEAudioHardware2@@YAXXZ
float gGameAccelerationConstX10_AEAudioHardware2 = gGameAccelerationConst_AEAudioHardware2 * 10.0; // 0xbd6f5c
// Provisional lifetime-anchor name: original object identity is unknown; its dtor is empty.
// 0x899df0 target: ??__EgAudioHardwareLifetimeAnchor@@YAXXZ
// 0x89d530 target: ??__FgAudioHardwareLifetimeAnchor@@YAXXZ
CAudioHardwareLifetimeAnchor gAudioHardwareLifetimeAnchor;
// the sound hardware object; its dtor (implicit) only destroys the stream thread (0x4fe400)
// 0x899e20 target: ??__EAEAudioHardware@@YAXXZ
// 0x89d540 target: ??__FAEAudioHardware@@YAXXZ
CAEAudioHardware AEAudioHardware; // 0xbd6f60
// the volume fader (its ctor and empty dtor are in Managers/AESoundManager.cpp)
// 0x899e40 target: ??__EgVolumeFader@@YAXXZ
// 0x89d550 target: ??__FgVolumeFader@@YAXXZ
CAESmoothFadeThread gVolumeFader; // 0xbd7f78

// 0x4e2710
void CAEAudioChannel::SetFlags(int flags) { m_nFlags = flags; }

// Header helpers emitted in this object.
// 0x4e2720 target: ?IsStreamingFromDVD@CAETrackLoader@@QAEDXZ
// 0x4e2730 target: ?GetDVDDriveLetter@CAETrackLoader@@QAEEXZ
// 0x4e2740 target: ?GetTrackHeader@CAEStreamingChannel@@QAEPAXXZ
// 0x4e2760 target: ??1CAEAudioHardware@@QAE@XZ

// 0x4e2770
void CUserTracks::ResetScanState() {
    if (m_scanState >= 2 && m_scanState <= 3)
        m_scanState = 0;
}

// 0x4e2790
void CAESmoothFadeThread::SetNumAvailableBuffers(int count) { m_nNumAvailableBuffers = count; }

// 0x4e1ad0
unsigned char CAEAudioHardware::EaxSupportLevel() {
    return m_n3dEffectsQueryResult;
}

// ---- EAX probe on a small 3D buffer: +0xda8 = 1 when the EAX property sets work, else 2.
// 0x4e27a0
CAEAudioHardware::CAEAudioHardware() {
    for (int i = 0; i < 64; i++) {
        m_aNumChannelsInSlot[i] = 0;
        m_aChannelVolumes[i] = -1000.0f;
        m_aChannelFlags[i] = 0;
        m_aChannelFrequencyScalingFactors[i] = 1.0f;
    }
    for (int i = 0; i < 300; i++) {
        m_aVirtualChannelBankSlots[i] = -1;
        m_aVirtualChannelSoundIds[i] = -1;
    }
    m_nNumAvailableChannels = 0;
    m_fMusicMasterScalingFactor = 1.0f;
    m_fEffectsMasterScalingFactor = 1.0f;
    m_fMusicFaderScalingFactor = 1.0f;
    m_fEffectsFaderScalingFactor = 1.0f;
    m_n3dEffectsQueryResult = 0;
    m_fNonStreamFaderScalingFactor = 1.0f;
    m_nReverbEnvironment = (char)0xff;
    m_fStreamFaderScalingFactor = 1.0f;
    m_nReverbDepth = -10000;
    m_bInitialised = 0;
    m_bDisableEffectsLoading = 0;
}

// 0x4e2860
void CAEAudioHardware::Query3DSoundEffects() {
    IDirectSound8* ds = m_pDirectSound;
    WAVEFORMATEX wf;
    wf.wFormatTag = WAVE_FORMAT_PCM;
    wf.nChannels = 1;
    wf.nSamplesPerSec = 44100;
    wf.nAvgBytesPerSec = 88200;
    wf.nBlockAlign = 2;
    wf.wBitsPerSample = 16;
    wf.cbSize = 0;
    DSBUFFERDESC desc;
    desc.dwSize = sizeof(desc);
    desc.dwFlags = DSBCAPS_CTRL3D;
    desc.dwBufferBytes = 0x400;
    desc.dwReserved = 0;
    desc.lpwfxFormat = &wf;
    desc.guid3DAlgorithm = gGuidNull;
    IDirectSoundBuffer* buf;
    IDirectSound3DBuffer* buffer3D;
    IKsPropertySet* ks;
    if (FAILED(ds->CreateSoundBuffer(&desc, &buf, 0)))
        return;
    if (FAILED(buf->QueryInterface(gIID_IDirectSound3DBuffer, (void**)&buffer3D)))
        return;
    if (buf) {
        if (!buffer3D)
            goto release_buf;
        if (buffer3D->QueryInterface(gIID_IKsPropertySet, (void**)&ks) == S_OK) {
            GUID g = gEaxFxSlot0PropertySet;
            DWORD two = 2;
            LONG room = -1000;
            if (SUCCEEDED(ks->Set(gEaxContextPropertySet, 2, 0, 0, &g, 0x10)) &&
                SUCCEEDED(ks->Set(gEaxFxSlot0PropertySet, 2, 0, 0, &two, 4)) &&
                SUCCEEDED(ks->Set(gEaxFxSlot0PropertySet, 5, 0, 0, &room, 4)))
                m_n3dEffectsQueryResult = 1;
            if (ks)
                ks->Release();
        }
        if (!m_n3dEffectsQueryResult)
            m_n3dEffectsQueryResult = 2;
    }
release_buf:
    SAFE_RELEASE(buffer3D);
    if (buf)
        buf->Release();
}

// Fetch the bank-slot sample, prepare its static channel, and start at a time or percentage offset.
// 0x4e2a90
void CAEAudioHardware::PlaySound(short channel, unsigned short channelSlot, int soundId, int bankSlot, short playPosition, unsigned flags, float speed) {
    int channelInt = channel;
    int bufferSize, bankSlotCopy = bankSlot;
    void* buffer;
    if (channel < 0 || channelSlot >= m_aNumChannelsInSlot[channelInt])
        return;
    // Matching: retain the original four-byte local; the loader writes its low word.
    int sampleRate;
    buffer = m_pMP3BankLoader->GetSoundBuffer(soundId, bankSlot, &bufferSize, (short*)&sampleRate);
    if (!buffer)
        return;
    int loopOffset = m_pMP3BankLoader->GetLoopOffset(soundId, bankSlotCopy);
    unsigned short channelIndex = (unsigned short)(channel + channelSlot);
    if (channelIndex >= 0x40)
        return;
    CAEAudioChannel** audioChannel = m_aChannels + channelIndex;
    if (!((CAEStaticChannel*)*audioChannel)->SetAudioBuffer(buffer, bufferSize, soundId, bankSlotCopy, loopOffset, sampleRate))
        return;
    if (playPosition < 0)
        playPosition = 0;
    int length = (*audioChannel)->GetLength();
    if ((flags & 8) && playPosition > 0) {
        float offset = (float)playPosition / 100.0f * (float)length;
        playPosition = (short)floor(offset);
    }
    if (playPosition > length)
        playPosition = (short)length;
    if (m_n3dEffectsQueryResult) {
        bool notInRoom = true;
        if (flags & 0x200)
            notInRoom = false;
        (*audioChannel)->SetNotInRoom(notInRoom);
    }
    // Matching: the original reads the already-normalised slot as a 32-bit int for Play(), so no movsx.
    (*audioChannel)->Play(*(int*)&playPosition, flags, speed);
    m_aChannelFlags[channelSlot + channel] = (short)flags;
    (*audioChannel)->m_nFlags = (short)flags;
}

// 0x4e2bf0
short CAEAudioHardware::GetNumAvailableChannels() { return m_nNumAvailableChannels; }

// 0x4e2c00
void CAEAudioHardware::GetChannelPlayTimes(short channel, short* playTimes) {
    unsigned firstChannel = channel;
    unsigned numChannels = m_aNumChannelsInSlot[firstChannel];
    if (!playTimes)
        return;
    // The guard repeats the loop test and `out` is a copy of playTimes made inside it: needed to match.
    // The copy is referenced in the loop preheader, so its register priority beats the strength-reduced
    // channel pointer's (esi for out, edi for the pointer), and the repeated test keeps the numChannels load
    // above the null check.
    if (firstChannel < numChannels - 1 + firstChannel) {
        short* out = playTimes;
        for (unsigned i = firstChannel; i < numChannels - 1 + firstChannel; i++)
            *out++ = (short)m_aChannels[i]->GetPlayTime();
    }
}

// 0x4e2c50
void CAEAudioHardware::SetChannelVolume(short channel, unsigned short channelSlot, float volume, int unused) {
    if (channel < 0 || channelSlot >= m_aNumChannelsInSlot[channel])
        return;
    if (!_finite(volume))
        volume = -100.0f;
    m_aChannelVolumes[channelSlot + channel] = volume;
}

// 0x4e2cb0 target: ?LoadSoundBank@CAEAudioHardware@@QAEXGF@Z
__declspec(noinline) void CAEAudioHardware::LoadSoundBank(unsigned short bank, short bankSlot) {
    if (!m_bDisableEffectsLoading) {
        m_pMP3BankLoader->LoadSoundBank(bank, bankSlot);
        return;
    }
}

// 0x4e2cd0 target: ?IsSoundBankLoaded@CAEAudioHardware@@QAE_NGF@Z
__declspec(noinline) bool CAEAudioHardware::IsSoundBankLoaded(unsigned short bank, short bankSlot) { return m_pMP3BankLoader->IsSoundBankLoaded(bank, bankSlot); }

// 0x4e2ce0
bool CAEAudioHardware::GetSoundBankLoadingStatus(int bank, int bankSlot) { return m_pMP3BankLoader->GetSoundBankLoadingStatus(bank, bankSlot); }

// 0x4e2cf0
void CAEAudioHardware::StopSound(short channel, unsigned short channelSlot) {
    if (channel < 0 || channelSlot >= m_aNumChannelsInSlot[channel])
        return;
    if (m_aChannels[channelSlot + channel]) {
        CAEAudioChannel** audioChannel = &m_aChannels[channelSlot + channel];
        (*audioChannel)->Stop();
    }
}

// 0x4e2d30
void CAEAudioHardware::SetChannelPosition(short channel, unsigned short channelSlot, CVector* position, int unused) {
    if (channel < 0 || channelSlot >= m_aNumChannelsInSlot[channel])
        return;
    CAEAudioChannel* audioChannel = m_aChannels[channelSlot + channel];
    if (audioChannel)
        audioChannel->SetPosition(position);
}

// 0x4e2d70
void CAEAudioHardware::SetChannelFrequencyScalingFactor(short channel, unsigned short channelSlot, float value) {
    if (channel < 0)
        return;
    if (channelSlot < m_aNumChannelsInSlot[channel])
        m_aChannelFrequencyScalingFactors[channelSlot + channel] = value;
}

// the channel volumes for this frame: per bank class (flag 1) the loudest playing channel sets the
// headroom (decaying by 1.2 dB, or 0.5 dB after a flag-0x80 peak, per frame), linear gains scaled down
// when their sum would clip 16383, then the master/class gains (+0x410..+0x424) and the speeds
// 0x4e2da0
void CAEAudioHardware::RescaleChannelVolumes() {
    unsigned short* flags = (unsigned short*)m_aChannelFlags;
    float* volumes = m_aChannelVolumes;
    float* gains = m_aChannelGains;
    float* frequencyScalingFactors = m_aChannelFrequencyScalingFactors;
    CAEAudioChannel** channels = m_aChannels;
    float maxGlobalVolume = 0.0f, maxSecondaryVolume = 0.0f, duckableGainSum = 0.0f, unduckableGainSum = 0.0f;
    unsigned char globalSlowFadeout = 0, secondarySlowFadeout = 0;
    int i;
    for (i = 0; i < m_nNumChannels; i++) {
        if (!channels[i] || channels[i]->GetPlayTime() == -1)
            volumes[i] = -100.0f;
        else {
            if (maxGlobalVolume < volumes[i]) {
                maxGlobalVolume = volumes[i];
                globalSlowFadeout = (unsigned char)(((int)(short)flags[i] >> 7) & 1);
            }
            if ((flags[i] & 1) && maxSecondaryVolume < volumes[i]) {
                maxSecondaryVolume = volumes[i];
                secondarySlowFadeout = (unsigned char)((flags[i] >> 7) & 1);
            }
        }
    }
    float* previousGlobalVolume = &m_fPrevMaxGlobalVolume;
    float* previousSecondaryVolume = &m_fPrevMaxSecondaryVolume;
    if (maxGlobalVolume < *previousGlobalVolume) {
        if (!m_bPrevGlobalSlowFadeout) {
            float f = (float)(*previousGlobalVolume - 1.2f);
            if (maxGlobalVolume < f)
                maxGlobalVolume = f;
        } else {
            float f = (float)(*previousGlobalVolume - 0.5);
            if (maxGlobalVolume < f) {
                globalSlowFadeout = 1;
                maxGlobalVolume = f;
            }
        }
    }
    if (maxSecondaryVolume < *previousSecondaryVolume) {
        if (!m_bPrevSecondarySlowFadeout) {
            float f = (float)(*previousSecondaryVolume - 1.2f);
            if (maxSecondaryVolume < f)
                maxSecondaryVolume = f;
        } else {
            float f = (float)(*previousSecondaryVolume - 0.5);
            if (maxSecondaryVolume < f) {
                secondarySlowFadeout = 1;
                maxSecondaryVolume = f;
            }
        }
    }
    for (i = 0; i < m_nNumChannels; i++) {
        float v = 0.0f;
        if (!(flags[i] & 4))
            v = (flags[i] & 1) ? volumes[i] - maxSecondaryVolume : volumes[i] - maxGlobalVolume;
        else if (volumes[i] < 0.0f)
            v = volumes[i];
        volumes[i] = v;
        float g = powf(10.0f, (float)(volumes[i] / 20.0));
        gains[i] = g;
        if (!(flags[i] & 2)) {
            int t;
            if (!(flags[i] & 0x40) || !channels[i] || (t = channels[i]->GetPlayTime()) < 0)
                duckableGainSum = duckableGainSum + gains[i];
            else {
                short len = (short)channels[i]->GetLength();
                int pt = channels[i]->GetPlayTime();
                float f = (float)(len - pt) * gains[i] / (float)(int)len;
                if (0.0f <= f) {
                    if (gains[i] < f)
                        f = gains[i];
                    duckableGainSum = f + duckableGainSum;
                } else
                    duckableGainSum = duckableGainSum + 0.0f;
            }
        } else
            unduckableGainSum = g + unduckableGainSum;
    }
    float duckingScale = 0.0f;
    *previousSecondaryVolume = maxSecondaryVolume;
    m_bPrevGlobalSlowFadeout = globalSlowFadeout;
    *previousGlobalVolume = maxGlobalVolume;
    m_bPrevSecondarySlowFadeout = secondarySlowFadeout;
    float maxAmplitude = 16383.0f;
    if (duckableGainSum != 0.0f)
        duckingScale = (float)((6.4f - unduckableGainSum * 0.8f) * maxAmplitude) / duckableGainSum;
    if (maxAmplitude < duckingScale)
        duckingScale = 16383.0f;
    for (i = 0; i < m_nNumChannels; i++) {
        float k = (flags[i] & 2) ? maxAmplitude : duckingScale;
        gains[i] = gains[i] * k;
        float masterScale = (flags[i] & 0x10) ? m_fMusicFaderScalingFactor * m_fMusicMasterScalingFactor
                                              : m_fEffectsFaderScalingFactor * m_fEffectsMasterScalingFactor;
        gains[i] = masterScale * gains[i];
        float groupScale = (flags[i] & 0x20) ? m_fNonStreamFaderScalingFactor : m_fStreamFaderScalingFactor;
        gains[i] = groupScale * gains[i];
        if (gains[i] == 0.0f) {
            if (channels[i])
                channels[i]->SetVolume(-100.0f);
        } else if (channels[i])
            channels[i]->SetVolume((float)(AudioLog10(gains[i] / maxAmplitude) * 20.0));
        if (channels[i])
            channels[i]->SetFrequencyScalingFactor(frequencyScalingFactors[i]);
        maxAmplitude = 16383.0f;
    }
}

// 0x4e3210
void CAEAudioHardware::UpdateReverbEnvironment() {
    char environment;
    int depth;
    GetReverbEnvironmentAndDepth(&environment, &depth);
    if (environment == m_nReverbEnvironment && depth == m_nReverbDepth)
        return;
    int channelIndex = 0;
    CAEAudioChannel** channel;
    // the channel pointer is set inside the loop: hoisting it above the count test changes the registers
    for (; channelIndex < m_nNumChannels; channelIndex++) {
        channel = m_aChannels + channelIndex;
        if (*channel && (*channel)->SetReverbAndDepth(environment, depth)) {
            m_nReverbEnvironment = environment;
            m_nReverbDepth = depth;
            return;
        }
    }
}

// 0x4e32a0
float CAEAudioHardware::GetSoundHeadroom(int soundId, int bankSlot) { return m_pMP3BankLoader->GetSoundHeadroom(soundId, bankSlot); }

// 0x4e32b0
void CAEAudioHardware::EnableEffectsLoading() { m_bDisableEffectsLoading = 0; }

// 0x4e32c0
void CAEAudioHardware::DisableEffectsLoading() { m_bDisableEffectsLoading = 1; }

// 0x4e32d0
void CAEAudioHardware::RequestVirtualChannelSoundInfo(unsigned short virtualChannel, short soundId, short bankSlot) {
    if (virtualChannel < 300) {
        m_aVirtualChannelBankSlots[virtualChannel] = bankSlot;
        m_aVirtualChannelSoundIds[virtualChannel] = soundId;
        return;
    }
}

// 0x4e3300
void CAEAudioHardware::GetVirtualChannelSoundLengths(void* out) { memcpy(out, m_aVirtualChannelSoundLengths, 0x96 * 4); }

// 0x4e3320
void CAEAudioHardware::GetVirtualChannelSoundLoopStartTimes(void* out) { memcpy(out, m_aVirtualChannelLoopTimes, 0x96 * 4); }

// 0x4e3340
void CAEAudioHardware::LoadSound(unsigned short bank, unsigned short soundId, short bankSlot) {
    if (!m_bDisableEffectsLoading) {
        m_pMP3BankLoader->LoadSound(bank, soundId, bankSlot);
        return;
    }
}

// 0x4e3360
bool CAEAudioHardware::IsSoundLoaded(unsigned short bank, unsigned short soundId, short bankSlot) { return m_pMP3BankLoader->IsSoundLoaded(bank, soundId, bankSlot); }

// 0x4e3370
bool CAEAudioHardware::GetSoundLoadingStatus(int bank, int soundId, int bankSlot) { return m_pMP3BankLoader->GetSoundLoadingStatus(bank, soundId, bankSlot); }

// 0x4e3380
void CAEAudioHardware::PlayTrack(int trackId, int nextTrackId, int startMs, char trackFlags, bool userTrack, bool nextUserTrack) {
    m_nPlayingTrackFlags = trackFlags;
    m_streamThread.PlayTrack(trackId, nextTrackId, startMs, trackFlags, userTrack, nextUserTrack);
}

// 0x4e33b0
void CAEAudioHardware::StartTrackPlayback() { m_bStartTrackPlayback = 1; }

// 0x4e33c0
void CAEAudioHardware::StopTrack() {
    m_bStartTrackPlayback = 0;
    m_streamThread.StopTrack();
}

// 0x4e33e0
int CAEAudioHardware::GetTrackPlayTime() { return m_streamThread.GetTrackPlayTime(); }

// 0x4e33f0
int CAEAudioHardware::GetTrackLengthMs() { return m_streamThread.GetTrackLengthMs(); }

// 0x4e3400
int CAEAudioHardware::GetActiveTrackID() { return m_streamThread.GetActiveTrackID(); }

// 0x4e3410
int CAEAudioHardware::GetPlayingTrackID() { return m_streamThread.GetPlayingTrackID(); }

// 0x4e3420
char CAEAudioHardware::IsUserTrack() { return m_streamThread.IsUserTrack(); }

// the beats of the playing stream around its play position: up to 10 passed (+0xf64..) and 10 coming
// (+0xfb4..), copied with the flags behind them to out
// 0x4e3430
void CAEAudioHardware::GetBeatInfo(tBeatInfo* beatInfo) {
    if (m_streamThread.IsUserTrack() || m_streamThread.GetActiveTrackID() == -1) {
        gBeatInfo.bBeatInfoPresent = 0;
        memset(gBeatInfo.BeatWindow, 0, sizeof(gBeatInfo.BeatWindow));
    } else {
        CAEStreamingChannel* streamingChannel = m_pStreamingChannel;
        int* trackBeats = (int*)streamingChannel->GetTrackHeader();
        int playTime = m_streamThread.GetTrackPlayTime();
        int beatIndex = 0;
        if (playTime < 0 || trackBeats[0] < 0) {
            if (playTime != -7) {
                gBeatInfo.bBeatInfoPresent = 0;
                memset(gBeatInfo.BeatWindow, 0, sizeof(gBeatInfo.BeatWindow));
            }
        } else {
            int previousBeatIndex = gBeatInfo.BeatNumber;
            if (previousBeatIndex >= 0) {
                playTime -= 50;
                if (playTime < 0)
                    playTime = 0;
            }
            gBeatInfo.BeatTypeThisFrame = 0;
            gBeatInfo.bBeatInfoPresent = 1;
            gBeatInfo.BeatNumber = -1;
            memset(gBeatInfo.BeatWindow, 0, sizeof(gBeatInfo.BeatWindow));
            while (trackBeats[beatIndex * 2] < playTime && trackBeats[beatIndex * 2 + 1] > 0)
                beatIndex++;
            if (trackBeats[beatIndex * 2 + 1] > 0) {
                if (beatIndex != previousBeatIndex && beatIndex > 0)
                    gBeatInfo.BeatTypeThisFrame = trackBeats[beatIndex * 2 - 1];
                for (int i = 1; i <= 10; i++) {
                    if (beatIndex - i >= 0) {
                        gBeatInfo.BeatWindow[10 - i].Time = trackBeats[(beatIndex - i) * 2] - playTime;
                        gBeatInfo.BeatWindow[10 - i].Type = trackBeats[(beatIndex - i) * 2 + 1];
                    }
                }
                for (int i = 0; i < 10; i++) {
                    if (beatIndex + i < 1000 && trackBeats[(beatIndex + i) * 2 + 1] > 0) {
                        gBeatInfo.BeatWindow[10 + i].Time = trackBeats[(beatIndex + i) * 2] - playTime;
                        gBeatInfo.BeatWindow[10 + i].Type = trackBeats[(beatIndex + i) * 2 + 1];
                    }
                }
                gBeatInfo.BeatNumber = beatIndex;
            } else if (beatIndex > 0) {
                for (int i = 1; i <= 10; i++) {
                    if (beatIndex - i >= 0) {
                        gBeatInfo.BeatWindow[10 - i].Time = trackBeats[(beatIndex - i) * 2] - playTime;
                        gBeatInfo.BeatWindow[10 - i].Type = trackBeats[(beatIndex - i) * 2 + 1];
                    }
                }
            }
        }
    }
    *beatInfo = gBeatInfo;
}

// 0x4e3990
void CAEAudioHardware::SetBassSetting(char mode, float gain) {
    m_fBassGain = gain;
    m_nBassSetting = mode;
    m_pStreamingChannel->SetBassEQ(mode, gain);
}

// 0x4e39c0
void CAEAudioHardware::DisableBassEq() {
    float previousGain = m_fBassGain;
    int previousSetting = m_nBassSetting;
    m_fBassGain = 0.0f;
    m_nBassSetting = 0;
    m_pStreamingChannel->SetBassEQ(0, 0.0f);
    m_nBassSetting = previousSetting;
    m_fBassGain = previousGain;
}

// unreferenced: the stored mode and gain onto the streaming channel again (0x4e3990 inlined)
// 0x4e3a10
void CAEAudioHardware::EnableBassEq() { SetBassSetting((char)m_nBassSetting, m_fBassGain); }

// 0x4e3a60
void CAEAudioHardware::SetChannelFlags(short channel, unsigned short channelSlot, short value) {
    if (channel < 0)
        return;
    if (channelSlot < m_aNumChannelsInSlot[channel])
        m_aChannelFlags[channelSlot + channel] = value;
}

// 0x4e3a90
void CAEAudioHardware::SetMusicMasterScalingFactor(float factor) { m_fMusicMasterScalingFactor = factor; }

// 0x4e3aa0
void CAEAudioHardware::SetEffectsMasterScalingFactor(float factor) { m_fEffectsMasterScalingFactor = factor; }

// 0x4e3ab0
void CAEAudioHardware::SetMusicFaderScalingFactor(float factor) { m_fMusicFaderScalingFactor = factor; }

// 0x4e3ac0
void CAEAudioHardware::SetEffectsFaderScalingFactor(float factor) { m_fEffectsFaderScalingFactor = factor; }

// 0x4e3ad0
float CAEAudioHardware::GetEffectsMasterScalingFactor() { return m_fEffectsMasterScalingFactor; }

// 0x4e3ae0
float CAEAudioHardware::GetMusicMasterScalingFactor() { return m_fMusicMasterScalingFactor; }

// 0x4e3af0
float CAEAudioHardware::GetEffectsFaderScalingFactor() { return m_fEffectsFaderScalingFactor; }

// 0x4e3b00
void CAEAudioHardware::SetNonStreamFaderScalingFactor(float factor) { m_fNonStreamFaderScalingFactor = factor; }

// 0x4e3b10
void CAEAudioHardware::SetStreamFaderScalingFactor(float factor) { m_fStreamFaderScalingFactor = factor; }

// 0x4e3b20
char CAEAudioHardware::IsStreamingFromDVD() { return m_pMP3TrackLoader->IsStreamingFromDVD(); }

// 0x4e3b30
unsigned char CAEAudioHardware::GetDVDDriveLetter() { return m_pMP3TrackLoader->GetDVDDriveLetter(); }

// 0x4e3b40
bool CAEAudioHardware::CheckDVD() { return m_pMP3TrackLoader->IsCurrentAudioStreamAvailable(); }

// 0x4e3b50
void CAEAudioHardware::PauseAllSounds() {
    if (m_bInitialised) {
        for (int i = 0; i < m_nNumChannels; i++) {
            CAEAudioChannel** channels = m_aChannels + i;
            (*channels)->SetFrequencyScalingFactor(0.0f);
        }
    }
}

// 0x4e3ba0
void CAEAudioHardware::ResumeAllSounds() {
    if (m_bInitialised) {
        RescaleChannelVolumes();
        return;
    }
}

// 0x4e3bb0
bool CAEAudioHardware::InitDirectSoundListener(int channels, int rate, int bits) {
    IDirectSoundBuffer* primary = 0;
    if (!m_pDirectSound)
        return false;
    DSBUFFERDESC desc = {0};
    desc.dwSize = sizeof(desc);
    desc.dwFlags = DSBCAPS_PRIMARYBUFFER | DSBCAPS_CTRL3D;
    if (FAILED(m_pDirectSound->CreateSoundBuffer(&desc, &primary, 0)))
        return false;
    WAVEFORMATEX wf = {0};
    wf.wFormatTag = WAVE_FORMAT_PCM;
    wf.nChannels = (WORD)channels;
    wf.wBitsPerSample = (WORD)bits;
    wf.nBlockAlign = (WORD)((bits >> 3) * channels);
    wf.nSamplesPerSec = rate;
    wf.nAvgBytesPerSec = wf.nBlockAlign * rate;
    if (FAILED(primary->SetFormat(&wf)))
        return false;
    IDirectSound3DListener** listener = &m_pListener;
    if (FAILED(primary->QueryInterface(gIID_IDirectSound3DListener, (void**)listener))) {
        if (primary)
            primary->Release();
        return false;
    }
    (*listener)->SetPosition(0.0f, 0.0f, 0.0f, DS3D_DEFERRED);
    (*listener)->SetOrientation(0.0f, 1.0f, 0.0f, 0.0f, 0.0f, -1.0f, DS3D_DEFERRED);
    (*listener)->SetRolloffFactor(0.0f, DS3D_DEFERRED);
    (*listener)->SetDopplerFactor(0.0f, DS3D_DEFERRED);
    (*listener)->CommitDeferredSettings();
    if (primary)
        primary->Release();
    primary = 0;
    Query3DSoundEffects();
    return true;
}

// Deleting destructors of the loaders, emitted by the delete expressions below.
// 0x4e2a30 target: ??_GCAEMP3BankLoader@@QAEPAXI@Z
// 0x4e2a60 target: ??_GCAEMP3TrackLoader@@QAEPAXI@Z

// 0x4e3d50
void CAEAudioHardware::Terminate() {
    m_bInitialised = 0;
    CAEStreamThread* stream = &m_streamThread;
    stream->Shutdown();
    gVolumeFader.Shutdown();
    stream->WaitForExit();
    gVolumeFader.WaitForThread();

    CAEAudioChannel** channels = m_aChannels;
    int n = 0x40;
    do {
        if (*channels) {
            delete *channels;
            *channels = 0;
        }
        channels++;
    } while (--n);
    if (m_pMP3BankLoader) {
        delete m_pMP3BankLoader;
        m_pMP3BankLoader = 0;
    }
    if (m_pMP3TrackLoader) {
        delete m_pMP3TrackLoader;
        m_pMP3TrackLoader = 0;
    }
    IDirectSound3DListener*& listener = m_pListener;
    if (listener)
        listener->Release();
    IDirectSound8* device = m_pDirectSound;
    listener = 0;
    if (device)
        device->Release();
    m_pDirectSound = 0;
}

// 0x4e3e40
void CAEAudioHardware::Service() {
    IsForegroundApp();
    IDirectSound3DListener* listener = m_pListener;
    listener->CommitDeferredSettings();
    RescaleChannelVolumes();
    if (m_n3dEffectsQueryResult)
        UpdateReverbEnvironment();
    for (int i = 1; i < (int)m_nNumChannels; i++)
        m_aChannels[i]->SynchPlayback();
    for (int i = 1; i < (int)m_nNumChannels; i++)
        m_aChannels[i]->Service();
    m_pMP3BankLoader->UpdateVirtualChannels(m_aVirtualChannelBankSlots, m_aVirtualChannelSoundLengths, m_aVirtualChannelLoopTimes);
    m_pMP3BankLoader->Service();
    if (m_bStartTrackPlayback) {
        m_pStreamingChannel->Play(0, (unsigned char)m_nPlayingTrackFlags, 1.0f);
        m_bStartTrackPlayback = 0;
    }
}

// 0x4e3f40
bool CAEAudioHardware::Initialise() {
    m_bStartTrackPlayback = 0;
    m_pMP3BankLoader = new CAEMP3BankLoader;
    m_pMP3TrackLoader = new CAEMP3TrackLoader;
    if (!m_pMP3BankLoader->Initialise())
        return false;
    if (!m_pMP3TrackLoader->Initialise())
        return false;
    CoInitialize(0);
    HRESULT hr = EAXDirectSoundCreate8(0, &m_pDirectSound, 0);
    if (FAILED(hr))
        return false;
    m_dsCaps.dwSize = sizeof(DSCAPS);
    m_pDirectSound->GetCaps(&m_dsCaps);
    if (FAILED(m_pDirectSound->SetCooperativeLevel(gRsGlobalPs->hWnd, DSSCL_PRIORITY)))
        return false;
    if (!InitDirectSoundListener(2, 48000, 16))
        return false;
    m_pDirectSound->GetSpeakerConfig(&m_nSpeakerConfig);
    CAEStreamingChannel* stream = new CAEStreamingChannel(m_pDirectSound, 0);
    m_pStreamingChannel = stream;
    stream->Initialise();
    unsigned n = m_dsCaps.dwFreeHw3DAllBuffers;
    if (n >= 24) {
        if (n >= 64)
            n = 64;
        m_nNumChannels = (short)(n - 7);
        m_bHardwareMixAvailable = 1;
        gVolumeFader.m_nNumAvailableBuffers = 7;
    } else {
        m_nNumChannels = 0x30;
        m_bHardwareMixAvailable = 0;
        gVolumeFader.m_nNumAvailableBuffers = 0x30;
    }
    for (int i = 1; i < m_nNumChannels; i++) {
        m_aChannels[i] = new CAEStaticChannel(m_pDirectSound, (short)i, m_bHardwareMixAvailable, 44100, 16);
    }
    m_aChannels[0] = m_pStreamingChannel;
    m_pStreamingChannel->SetVolume(-100.0f);
    m_aChannelFlags[0] = 0x37;
    if (gMenu.m_PrefsAutoMediaScan) {
        gUserTracks.ScanUserTracks();
        for (;;) {
            int st = gUserTracks.m_scanState;
            if ((unsigned)(st - 2) <= 1)
                gUserTracks.m_scanState = 0;
            if (st != 1)
                break;
            Sleep(100);
        }
    }
    gVolumeFader.Initialise();
    gVolumeFader.Start();
    gUserTracks.Initialise();
    m_streamThread.Initialise(m_pStreamingChannel);
    m_streamThread.Resume();
    m_nNumAvailableChannels = m_nNumChannels;
    m_bInitialised = 1;
    return true;
}

// 0x4e46e0
float CAESound::GetVolume() { return m_Volume; }

// 0x4e46f0
void CAESound::SetVolume(float volume) { m_Volume = volume; }

// 0x4e4700
float CAESound::GetSpeed() { return m_Speed; }

// 0x4e4710
void CAESound::SetSpeed(float speed) { m_Speed = speed; }

// 0x4e4720
void CAESound::SetEnvironmentFlags(short flags) { m_Flags = flags; }

// 0x4e4730
int CAESound::GetEvent() { return m_Event; }

// 0x4e4740
void CAESound::SetEvent(int event) { m_Event = event; }

// 0x4e4750
float CAESound::GetClientVariable() { return m_ClientVariable; }

// 0x4e4760
void CAESound::SetClientVariable(float value) { m_ClientVariable = value; }

// 0x4e4770
int CEntity::IsPhysical() {
    if ((unsigned)(m_typeStatus & 7) > 1 && (unsigned)(m_typeStatus & 7) < 5) {
        return 1;
    }
    return 0;
}

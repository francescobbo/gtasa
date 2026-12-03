// Audio hardware and emitted audio helpers, 0x4e20f2-0x4e4ae0.
// Names follow gta-reversed v1.0 where behavior agrees; layouts are Steam v3.0.
// Includes environment/utility routines, sound setters, loader deleting destructors,
// and collision-audio methods. Keep these emissions together pending firmer object boundaries.
#include <windows.h>
#include "AEAudioUtility.h"
#include "App.h"
#include "AECollision.h"
#include "Camera.h"
#include <mmsystem.h>
#include <dsound.h>
#include <objbase.h>
#include <stdlib.h>
#include "AEAudioEntity.h"
#include "AEAudioChannel.h"
#include "AESmoothFadeThread.h"
#include <math.h>
#include <float.h>
#include "Vector.h"
#include "Entity.h"
#include <string.h>
#include "AEStreamingDecoder.h"
#include "AEAudioHardware.h"
#include "AESound.h"
#include "AEUserTracks.h"
#include "AEMP3TrackLoader.h"
class CAEMP3BankLoader;
class CAEMP3TrackLoader;

#include "AEMP3BankLoader.h"

// 0x4e2100
void CAEAudioEntity::UpdateParameters(int sound, int playPosition) {}

// a doppler factor for a source moving from distance d0 to d1 between two times (ms), 1 when off
extern CCamera gAudioCamera;            // 0xbfc448
// 0x4e2110
float GetDopplerRelativeFrequency(float previousDistance, float currentDistance, unsigned previousTime, unsigned currentTime, float dopplerScale) {
    if (gAudioCamera.Get_Just_Switched_Status() || dopplerScale == 0.0f || currentDistance - previousDistance == 0.0f || currentTime <= previousTime)
        return 1.0f;
    float relativeSpeed = (currentDistance - previousDistance) * 1000.0f / (float)(currentTime - previousTime) * dopplerScale;
    if (!(fabsf(relativeSpeed) < 340.0f))
        return 1.0f;
    if (relativeSpeed < 0.0f) {
        if (relativeSpeed < -35.0)
            relativeSpeed = -35.0f;
        return (float)(340.0 / (relativeSpeed + 340.0));
    }
    if (35.0 < relativeSpeed)
        relativeSpeed = 35.0f;
    return (float)(340.0 / (relativeSpeed + 340.0));
}

extern float gAudioDistanceAttenuationTable[]; // 0x91c350
// 0x4e2220
float GetDistanceAttenuation(float distance) {
    if (!(distance < 128.0f))
        return -100.0f;
    return gAudioDistanceAttenuationTable[(int)floor(distance * 10.0)];
}

// the attenuation for a direction (normalised): 0 in front, down to 0x91c340 dB behind
extern float gDirectionalMikeFrontLimit; // 0x91c338
extern float gDirectionalMikeRearLimit; // 0x91c33c
extern float gDirectionalMikeMaxAttenuation; // 0x91c340
// 0x4e2280
float GetDirectionalMikeAttenuation(CVector* direction) {
    CVector normalisedDirection = *direction;
    normalisedDirection.Normalise();
    float forwardComponent = normalisedDirection.z * 0.0f + normalisedDirection.y + normalisedDirection.x * 0.0f;
    if (-1.0f != gDirectionalMikeFrontLimit && forwardComponent < gDirectionalMikeFrontLimit) {
        if (gDirectionalMikeRearLimit < forwardComponent)
            return (gDirectionalMikeFrontLimit - forwardComponent) / (gDirectionalMikeFrontLimit - gDirectionalMikeRearLimit) * gDirectionalMikeMaxAttenuation;
        return gDirectionalMikeMaxAttenuation;
    }
    return 0.0f;
}

// Current reverb environment/depth: 0x17 / -100 while paused, 0x16 / -12 underwater.
extern char gUserPause; // 0xc0fd3a
extern char gCodePause; // 0xc0fd39
extern float gUnderWaterness;        // 0xd0d07c
extern int gNumActiveAudioSpheres; // 0xbfb100
extern int gNumActiveAudioBoxes; // 0xbfb0fc
extern int gActiveAudioBoxIndices[10]; // 0xbfb0ac
extern int gActiveAudioSphereIndices[10]; // 0xbfb0d4
extern char gZoneInfoA[];  // 0xbfbfe8 (0x1c per entry, short +0)
extern char gZoneInfoB[];  // 0xbfb118 (0x18 per entry, short +0)
extern unsigned gCurrArea;    // 0xbffbe4
extern char gAudioZoneReverbTable[]; // 0x91d750 (8 per entry: type byte, level int at +4)
// 0x4e2320
void GetReverbEnvironmentAndDepth(char* environment, int* depth) {
    short audioZone;
    if (gUserPause || gCodePause) {
        *environment = 0x17;
        *depth = -100;
        return;
    }
    if (0.5f < gUnderWaterness) {
        *environment = 0x16;
        *depth = -12;
        return;
    }
    if (gNumActiveAudioSpheres < 1) {
        if (gNumActiveAudioBoxes < 1)
            goto none;
        audioZone = *(short*)(gZoneInfoB + gActiveAudioBoxIndices[0] * 0x18);
    } else
        audioZone = *(short*)(gZoneInfoA + gActiveAudioSphereIndices[0] * 0x1c);
    if (audioZone != -1)
        goto found;
none:
    if (gCurrArea == 0) {
        *environment = 0x17;
        *depth = -100;
        return;
    }
    audioZone = 0xe;
found:
    *environment = gAudioZoneReverbTable[audioZone * 8];
    *depth = *(int*)(gAudioZoneReverbTable + audioZone * 8 + 4);
}

extern char gCams[];         // 0xbfc5c8 (0x238 per camera: +0 mode word)
extern unsigned char gActiveCam; // 0xbfc4a1
extern CMatrix gAudioCameraMatrix; // 0xbfcdbc
extern float gListenerMaxForwardOffset; // 0x91c344
extern float gListenerMinPlayerDistance; // 0x91c348
extern float gListenerRearOffset; // 0x91c34c
char* FindPlayerPed_4e24(int player); // 0x560ee0
// the point p in listener space (x right, y forward, z up): the listener sits behind the camera
// (0x91c34c) in modes 7, 8 and 16, else up to 0.5 m ahead of it towards the player
// 0x4e2400
void GetPositionRelativeToCamera(CVector* relativePosition, CVector* worldPosition) {
    CMatrix cameraMatrix;
    cameraMatrix.m_attached = 0;
    cameraMatrix.m_ownsAttached = 0;
    if (worldPosition) {
        short cameraMode = *(short*)(gCams + gActiveCam * 0x238);
        CPlaceable* camera = &gAudioCamera;
        CVector cameraOffset;
        if (cameraMode < 7 || (cameraMode > 8 && cameraMode != 0x10)) {
            char* player = FindPlayerPed_4e24(-1);
            float playerDistance = gListenerMinPlayerDistance;
            if (player) {
                CVector* cameraPosition = camera->m_matrix ? &camera->m_matrix->pos : (CVector*)&camera->m_placement;
                CVector* playerPosition = *(char**)(player + 0x14) ? (CVector*)(*(char**)(player + 0x14) + 0x30) : (CVector*)(player + 4);
                float dx = playerPosition->x - cameraPosition->x, dy = playerPosition->y - cameraPosition->y, dz = playerPosition->z - cameraPosition->z;
                playerDistance = sqrtf(dx * dx + dy * dy + dz * dz);
            }
            float forwardDistance = playerDistance - gListenerMinPlayerDistance;
            float forwardOffset = gListenerMaxForwardOffset <= forwardDistance ? gListenerMaxForwardOffset : forwardDistance;
            if (!(0.0f <= forwardOffset))
                forwardOffset = 0.0f;
            else
                forwardOffset = gListenerMaxForwardOffset <= forwardDistance ? gListenerMaxForwardOffset : forwardDistance;
            cameraMatrix.Func_5b1e10(&gAudioCameraMatrix);
            CVector* cameraPosition = camera->m_matrix ? &camera->m_matrix->pos : (CVector*)&camera->m_placement;
            cameraOffset.x = worldPosition->x - (cameraPosition->x + forwardOffset * cameraMatrix.up.x);
            cameraOffset.y = worldPosition->y - (cameraPosition->y + cameraMatrix.up.y * forwardOffset);
            cameraOffset.z = worldPosition->z - (cameraPosition->z + cameraMatrix.up.z * forwardOffset);
        } else {
            cameraMatrix.Func_5b1e10(&gAudioCameraMatrix);
            CVector* cameraPosition = camera->m_matrix ? &camera->m_matrix->pos : (CVector*)&camera->m_placement;
            cameraOffset.x = worldPosition->x - (cameraPosition->x - gListenerRearOffset * cameraMatrix.up.x);
            cameraOffset.y = worldPosition->y - (cameraPosition->y - cameraMatrix.up.y * gListenerRearOffset);
            cameraOffset.z = worldPosition->z - (cameraPosition->z - cameraMatrix.up.z * gListenerRearOffset);
        }
        relativePosition->x = -(cameraOffset.x * cameraMatrix.right.x + cameraOffset.y * cameraMatrix.right.y + cameraOffset.z * cameraMatrix.right.z);
        relativePosition->y = cameraMatrix.up.z * cameraOffset.z + cameraOffset.y * cameraMatrix.up.y + cameraOffset.x * cameraMatrix.up.x;
        relativePosition->z = cameraMatrix.at.y * cameraOffset.y + cameraMatrix.at.x * cameraOffset.x + cameraMatrix.at.z * cameraOffset.z;
    }
    // cameraMatrix is a real CMatrix; its scope exit invokes the destructor.
}

// 0x4e26d0
void GetEntityPositionRelativeToCamera(CVector* out, CEntity* e) {
    if (e->m_matrix) {
        GetPositionRelativeToCamera(out, &e->m_matrix->pos);
        return;
    }
    GetPositionRelativeToCamera(out, (CVector*)&e->m_placement);
}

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
extern const GUID gGuidNull; // 0x8a29ec GUID_NULL, confirmed from all 16 bytes
extern const GUID gIID_IDirectSound3DBuffer; // 0x8a27ac
extern const GUID gIID_IKsPropertySet; // 0x8a27fc
extern const GUID gEaxContextPropertySet; // 0x8a8af4 EAX context, per property usage in gta-reversed
extern const GUID gEaxFxSlot0PropertySet; // 0x8a8b04 EAX FX slot 0, per property usage in gta-reversed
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
    m_fMusicMasterScalingFactor = 1.0f;
    m_fEffectsMasterScalingFactor = 1.0f;
    m_nNumAvailableChannels = 0;
    m_fMusicFaderScalingFactor = 1.0f;
    m_fEffectsFaderScalingFactor = 1.0f;
    m_n3dEffectsQueryResult = 0;
    m_fNonStreamFaderScalingFactor = 1.0f;
    m_nReverbEnvironment = (char)0xff;
    m_fStreamFaderScalingFactor = 1.0f;
    m_nReverbDepth = -10000;
    // Matching: the original clears these adjacent bytes with one word store.
    *(short*)&m_bInitialised = 0;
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
    if (buffer3D)
        buffer3D->Release();
release_buf:
    buffer3D = 0;
    if (buf)
        buf->Release();
}

// Fetch the bank-slot sample, prepare its static channel, and start at a time or percentage offset.
// 0x4e2a90
void CAEAudioHardware::PlaySound(short channel, unsigned short channelSlot, int soundId, int bankSlot, short playPosition, unsigned flags, float speed) {
    int bufferSize, bankSlotCopy = bankSlot;
    void* buffer;
    if (channel < 0 || channelSlot >= m_aNumChannelsInSlot[channel])
        return;
    // Matching: retain the original four-byte local; the loader writes its low word.
    int sampleRate = bankSlot;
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
    short startPosition = playPosition;
    if (startPosition < 0)
        startPosition = 0;
    int length = (*audioChannel)->GetLength();
    if ((flags & 8) && startPosition > 0)
        startPosition = (short)(int)floor((float)((float)startPosition / 100.0 * (float)length));
    if (length < startPosition)
        startPosition = (short)length;
    if (m_n3dEffectsQueryResult)
        (*audioChannel)->SetNotInRoom(!(flags & 0x200));
    (*audioChannel)->Play(startPosition, flags, speed);
    m_aChannelFlags[channelSlot + channel] = (short)flags;
    (*audioChannel)->m_nFlags = (short)flags;
}

// 0x4e2bf0
short CAEAudioHardware::GetNumAvailableChannels() { return m_nNumAvailableChannels; }

// 0x4e2c00
void CAEAudioHardware::GetChannelPlayTimes(short channel, short* playTimes) {
    unsigned firstChannel = (unsigned)channel;
    if (!playTimes)
        return;
    unsigned endChannel = (m_aNumChannelsInSlot[firstChannel] - 1) + firstChannel;
    if (firstChannel >= endChannel)
        return;
    CAEAudioChannel** audioChannel = m_aChannels + firstChannel;
    for (unsigned remaining = endChannel - firstChannel; remaining; remaining--, audioChannel++)
        *playTimes++ = (short)(*audioChannel)->GetPlayTime();
}

// 0x4e2c50
void CAEAudioHardware::SetChannelVolume(short channel, unsigned short channelSlot, float volume, int unused) {
    if (channel < 0 || channelSlot >= m_aNumChannelsInSlot[channel])
        return;
    if (!_finite(volume))
        volume = -100.0f;
    m_aChannelVolumes[channelSlot + channel] = volume;
}

// 0x4e2cb0 target: ?LoadSoundBank@CAEAudioHardware@@QAEXHH@Z
__declspec(noinline) void CAEAudioHardware::LoadSoundBank(int bank, int bankSlot) {
    if (!m_bDisableEffectsLoading) {
        m_pMP3BankLoader->LoadSoundBank(bank, bankSlot);
        return;
    }
}

// 0x4e2cd0 target: ?IsSoundBankLoaded@CAEAudioHardware@@QAE_NHH@Z
__declspec(noinline) bool CAEAudioHardware::IsSoundBankLoaded(int a0, int a1) { return m_pMP3BankLoader->IsSoundBankLoaded(a0, a1); }

// 0x4e2ce0
bool CAEAudioHardware::GetSoundBankLoadingStatus(int bank, int bankSlot) { return m_pMP3BankLoader->GetSoundBankLoadingStatus(bank, bankSlot); }

// 0x4e2cf0
void CAEAudioHardware::StopSound(short channel, unsigned short channelSlot) {
    if (channel < 0 || channelSlot >= m_aNumChannelsInSlot[channel])
        return;
    CAEAudioChannel* audioChannel = m_aChannels[channelSlot + channel];
    if (audioChannel)
        audioChannel->Stop();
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

void GetReverbEnvironmentAndDepth(char* type, int* level); // 0x4e2320
__declspec(noinline) float AudioLog10(float x); // 0x4e44b0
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
    int numChannels = m_nNumChannels;
    int i;
    for (i = 0; i < numChannels; i++) {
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
            float f = (float)(*previousGlobalVolume - 1.2000000476837158);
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
            float f = (float)(*previousSecondaryVolume - 1.2000000476837158);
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
    numChannels = m_nNumChannels;
    for (i = 0; i < numChannels; i++) {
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
        duckingScale = (float)((6.400000095367432 - unduckableGainSum * 0.800000011920929) * maxAmplitude) / duckableGainSum;
    if (maxAmplitude < duckingScale)
        duckingScale = 16383.0f;
    numChannels = m_nNumChannels;
    for (i = 0; i < numChannels; i++) {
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
    unsigned short numChannels = m_nNumChannels;
    if (!numChannels)
        return;
    CAEAudioChannel** channel = m_aChannels;
    for (int channelIndex = 0; !*channel || !(*channel)->SetReverbAndDepth(environment, depth); channel++)
        if (++channelIndex >= (int)m_nNumChannels)
            return;
    m_nReverbEnvironment = environment;
    m_nReverbDepth = depth;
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
void CAEAudioHardware::LoadSound(int bank, int soundId, int bankSlot) {
    if (!m_bDisableEffectsLoading) {
        m_pMP3BankLoader->LoadSound(bank, soundId, bankSlot);
        return;
    }
}

// 0x4e3360
bool CAEAudioHardware::IsSoundLoaded(int bank, int soundId, int bankSlot) { return m_pMP3BankLoader->IsSoundLoaded(bank, soundId, bankSlot); }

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
void CAEAudioHardware::GetBeatInfo(int* beatInfo) {
    if (m_streamThread.IsUserTrack() || m_streamThread.GetActiveTrackID() == -1) {
        m_bBeatInfoPresent = 0;
        memset(m_aBeats, 0, sizeof(m_aBeats));
    } else {
        CAEStreamingChannel* streamingChannel = m_pStreamingChannel;
        int* trackBeats = (int*)streamingChannel->GetTrackHeader();
        int playTime = m_streamThread.GetTrackPlayTime();
        int beatIndex = 0;
        if (playTime < 0 || trackBeats[0] < 0) {
            if (playTime != -7) {
                m_bBeatInfoPresent = 0;
                memset(m_aBeats, 0, sizeof(m_aBeats));
            }
        } else {
            int previousBeatIndex = m_nNextBeatIndex;
            if (previousBeatIndex >= 0) {
                playTime -= 50;
                if (playTime < 0)
                    playTime = 0;
            }
            m_nCurrentBeatType = 0;
            m_bBeatInfoPresent = 1;
            m_nNextBeatIndex = -1;
            memset(m_aBeats, 0, sizeof(m_aBeats));
            while (trackBeats[beatIndex * 2] < playTime && trackBeats[beatIndex * 2 + 1] > 0)
                beatIndex++;
            if (trackBeats[beatIndex * 2 + 1] > 0) {
                if (beatIndex != previousBeatIndex && beatIndex > 0)
                    m_nCurrentBeatType = trackBeats[beatIndex * 2 - 1];
                for (int i = 1; i <= 10; i++) {
                    if (beatIndex - i >= 0) {
                        m_aBeats[10 - i][0] = trackBeats[(beatIndex - i) * 2] - playTime;
                        m_aBeats[10 - i][1] = trackBeats[(beatIndex - i) * 2 + 1];
                    }
                }
                for (int i = 0; i < 10; i++) {
                    if (beatIndex + i < 1000 && trackBeats[(beatIndex + i) * 2 + 1] > 0) {
                        m_aBeats[10 + i][0] = trackBeats[(beatIndex + i) * 2] - playTime;
                        m_aBeats[10 + i][1] = trackBeats[(beatIndex + i) * 2 + 1];
                    }
                }
                m_nNextBeatIndex = beatIndex;
            } else if (beatIndex > 0) {
                for (int i = 1; i <= 10; i++) {
                    if (beatIndex - i >= 0) {
                        m_aBeats[10 - i][0] = trackBeats[(beatIndex - i) * 2] - playTime;
                        m_aBeats[10 - i][1] = trackBeats[(beatIndex - i) * 2 + 1];
                    }
                }
            }
        }
    }
    int* source = &m_aBeats[0][0];
    for (int i = 0; i < 0x2b; i++)
        *beatInfo++ = *source++;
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
        CAEAudioChannel** channels = m_aChannels;
        for (int i = 0; i < m_nNumChannels; ++i)
            channels[i]->SetFrequencyScalingFactor(0.0f);
    }
}

// 0x4e3ba0
void CAEAudioHardware::ResumeAllSounds() {
    if (m_bInitialised) {
        RescaleChannelVolumes();
        return;
    }
}

// Sound hardware start-up (DirectSound 8 through EAX.DLL).
extern "C" HRESULT WINAPI EAXDirectSoundCreate8(LPCGUID guid, LPDIRECTSOUND8* ds, LPUNKNOWN outer); // 0x852be0: EAX.DLL #6
extern CAESmoothFadeThread gVolumeFader;  // 0xbd7f78
extern int gUserTrackState;               // 0xbfaf44
extern char gAutoScanUserTracks; // 0xc339f9 menu tracks-auto-scan setting (gta-reversed)
extern const GUID gIID_IDirectSound3DListener; // 0x8a279c (same bytes as IID_IDirectSound3DListener)

// Only the first field of the platform state is needed here.
struct tAudioWindowState { HWND window; };
extern tAudioWindowState* gAudioWindowState; // 0xca3dc0

// 0x4e3bb0
bool CAEAudioHardware::InitDirectSoundListener(int channels, int rate, int bits) {
    IDirectSound8* ds = m_pDirectSound;
    IDirectSoundBuffer* primary = 0;
    if (!ds)
        return false;
    DSBUFFERDESC desc = {0};
    desc.dwSize = sizeof(desc);
    desc.dwFlags = DSBCAPS_PRIMARYBUFFER | DSBCAPS_CTRL3D;
    if (FAILED(ds->CreateSoundBuffer(&desc, &primary, 0)))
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
    for (int i = 0; i < 64; ++i) {
        if (channels[i]) {
            delete channels[i];
            channels[i] = 0;
        }
    }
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
    listener = 0;
    IDirectSound8*& device = m_pDirectSound;
    if (device)
        device->Release();
    device = 0;
}

// 0x4e3e40
void CAEAudioHardware::Service() {
    IsForegroundApp();
    IDirectSound3DListener* listener = m_pListener;
    listener->CommitDeferredSettings();
    RescaleChannelVolumes();
    if (m_n3dEffectsQueryResult)
        UpdateReverbEnvironment();
    CAEAudioChannel** ch = m_aChannels + 1;
    for (int i = 1; i < (int)m_nNumChannels; i++)
        ch[i - 1]->SynchPlayback();
    for (int i = 1; i < (int)m_nNumChannels; i++)
        ch[i - 1]->Service();
    m_pMP3BankLoader->UpdateVirtualChannels(m_aVirtualChannelBankSlots, m_aVirtualChannelSoundLengths, m_aVirtualChannelLoopTimes);
    m_pMP3BankLoader->Service();
    if (m_bStartTrackPlayback) {
        m_pStreamingChannel->Play(0, m_nPlayingTrackFlags, 1.0f);
        m_bStartTrackPlayback = 0;
    }
}

// 0x4e3f40
bool CAEAudioHardware::Initialise() {
    m_bStartTrackPlayback = 0;
    void* p = operator new(0x6e4);
    m_pMP3BankLoader = p ? ((CAEMP3BankLoader*)p)->Constructor() : 0;
    p = operator new(0x1fa4);
    m_pMP3TrackLoader = p ? ((CAEMP3TrackLoader*)p)->Constructor() : 0;
    if (!m_pMP3BankLoader->Initialise())
        return false;
    if (!(m_pMP3TrackLoader)->Initialise())
        return false;
    CoInitialize(0);
    IDirectSound8** ds = &m_pDirectSound;
    if (FAILED(EAXDirectSoundCreate8(0, ds, 0)))
        return false;
    DSCAPS* caps = &m_dsCaps;
    caps->dwSize = sizeof(DSCAPS);
    (*ds)->GetCaps(caps);
    if (FAILED((*ds)->SetCooperativeLevel(gAudioWindowState->window, DSSCL_PRIORITY)))
        return false;
    if (!InitDirectSoundListener(2, 48000, 16))
        return false;
    (*ds)->GetSpeakerConfig(&m_nSpeakerConfig);
    CAEStreamingChannel* stream = new CAEStreamingChannel(*ds, 0);
    m_pStreamingChannel = stream;
    stream->Initialise();
    unsigned n = caps->dwFreeHw3DAllBuffers;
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
    for (int i = 1; i < (unsigned short)m_nNumChannels; i++) {
        m_aChannels[i] = new CAEStaticChannel(*ds, (short)i, m_bHardwareMixAvailable != 0, 44100, 16);
    }
    m_aChannels[0] = m_pStreamingChannel;
    m_pStreamingChannel->SetVolume(-100.0f);
    m_aChannelFlags[0] = 0x37;
    if (gAutoScanUserTracks) {
        gUserTracks.ScanUserTracks();
        for (;;) {
            int st = gUserTrackState;
            if ((unsigned)(st - 2) <= 1)
                gUserTrackState = 0;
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

// 0x4e4240
int RandomTrackIndex(int lo, int hi) {
    float r = (float)((rand() & 0xffff) * 3.0517578125e-05);
    return (int)(r * (hi - lo + 1)) + lo;
}

extern LARGE_INTEGER gAudioPerformanceFrequency;        // 0xbd8798: performance frequency
extern unsigned __int64 gAudioStartTimeMs;     // 0xbd87a0: start time (ms)
// 0x4e4280
float RandomFloatInRange(float lo, float hi) { return (hi - lo) * ((float)rand() / 32767.0f) + lo; }

// 0x4e42c0
bool RandomBool(float p) {
    if (!(1.0f > p))
        return true;
    float r = (float)(rand() / 32767.0) * (1.0f - 0.0f) + 0.0f;
    return p > r;
}

// a mission audio id: below 1800 none; 1800..1999 the bank by table (no single sound); 0xffff bank 0x123
// (sound 0 or 2 by the slot); else bank 0x93 + (id - 2000) / 200, sound (id - 2000) % 200
extern int gMissionAudioBanks[];   // 0x91bd68 (indexed by the id)
// 0x4e4310
bool GetBankAndSoundFromScriptSlotAudioEvent(int* id, int* bank, int* sfx, int slot) {
    if (*id < 1800)
        return false;
    if (*id < 2000) {
        *bank = gMissionAudioBanks[*id];
        *sfx = -1;
        return true;
    }
    if (*id == 0xffff) {
        *bank = 0x123;
        if ((unsigned)slot <= 3)
            *sfx = slot % 2 * 2;
        else
            *sfx = 0;
        return true;
    }
    float f = (float)((*id - 2000) / 200.0);
    *bank = (int)(float)floor(f) + 0x93;
    *sfx = (*id - 2000) % 200;
    return true;
}

// piecewise linear lookup of x in n (x, y) pairs
// 0x4e43e0
float GetPiecewiseLinear(float x, short n, float* t) {
    if (t[n * 2 - 2] < x)
        return t[n * 2 - 1];
    if (x <= t[0])
        return t[1];
    short k = 0;
    while (k < n && !(x <= t[k * 2]))
        k++;
    float* p = t + k * 2;
    return (p[1] - p[-1]) * ((x - t[k * 2 - 2]) / (p[0] - p[-2])) + p[-1];
}

void* FindPlayerVehicle_560da0(int player, bool b); // 0x560da0
char* FindPlayerPed_4e44(int player);             // 0x560ee0
extern unsigned char gPlayerIndex;           // 0xc100bc
// the player's vehicle, else the vehicle the player ped stands on
// 0x4e4470
void* FindVehicleOfPlayer() {
    void* v = FindPlayerVehicle_560da0(gPlayerIndex, true);
    char* p = FindPlayerPed_4e44(-1);
    char* s;
    if (v || !p || !(s = *(char**)(p + 0xfc)) || (s[0x36] & 7) != 2)
        return v;
    return s;
}

// 0x4e44b0
float AudioLog10(float x) {
    if (x < 0.00001f)
        return -5.0f;
    return log10f(x);
}

// 0x4e44e0
unsigned __int64 CAEAudioUtility::GetCurrentTimeInMS() {
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    return (unsigned __int64)((double)now.QuadPart / (double)gAudioPerformanceFrequency.QuadPart * 1000.0 - (double)gAudioStartTimeMs);
}

// bytes to ms for a rate and a channel count
// 0x4e4540
int ConvertFromBytesToMS(int bytes, int rate, unsigned short channels) {
    float b = (float)(unsigned)bytes;
    float n = (float)(unsigned)(channels * rate);
    return (int)floor(b / (n * 0.002f));
}

// ms to bytes (block aligned) for a rate and a channel count
// 0x4e45a0
int ConvertFromMSToBytes(int ms, int rate, unsigned short channels) {
    float n = (float)(unsigned)(channels * rate);
    float m = (float)(unsigned)ms;
    int v = (int)floor(m * n * 0.002f);
    return v + v % (int)(channels * 2);
}

// 0x4e4610
int ConvertFromBytesToMSCopy(int bytes, int rate, unsigned short channels) {
    float b = (float)(unsigned)bytes;
    float n = (float)(unsigned)(channels * rate);
    return (int)floor(b / (n * 0.002f));
}

// an unreferenced second copy of 0x4e45a0
// 0x4e4670
int ConvertFromMSToBytesCopy(int ms, int rate, unsigned short channels) {
    float n = (float)(unsigned)(channels * rate);
    float m = (float)(unsigned)ms;
    int v = (int)floor(m * n * 0.002f);
    return v + v % (int)(channels * 2);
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

// 0x4e4790
void CAECollisionAudioEntity::InitialisePostLoading() {
    AEAudioHardware.LoadSoundBank(0x27, 2);
    AEAudioHardware.LoadSoundBank(0x1b, 3);
}

// the collision sound slots (300 of 0x14 at +0x208, count at +0x204): finished ones (state 2) past
// their time are freed (the sound stopped through 0x4fb700)
extern unsigned gTimeMs;              // 0xc0fd74
// 0x4e4a20
void CAECollisionAudioEntity::Service() {
    unsigned now = gTimeMs;
    tCollisionSound* entry = m_CollisionSoundList;
    for (int n = 300; n; n--, entry++) {
        if (entry->Status == COLLISION_SOUND_LOOPING && entry->LoopStopTimeMs <= now) {
            if (entry->Sound)
                entry->Sound->StopSoundAndForget();
            entry->EntityA = 0;
            entry->EntityB = 0;
            entry->SurfaceA = entry->SurfaceB = tCollisionSound::UNUSED_SURFACE;
            entry->Sound = 0;
            entry->Status = COLLISION_SOUND_INACTIVE;
            m_NumActiveCollisionSounds--;
        }
    }
}

// every slot in state 2 is freed
// 0x4e4a90
void CAECollisionAudioEntity::Reset() {
    tCollisionSound* entry = m_CollisionSoundList;
    for (int n = 300; n; n--, entry++) {
        if (entry->Status == COLLISION_SOUND_LOOPING) {
            if (entry->Sound)
                entry->Sound->StopSoundAndForget();
            entry->EntityA = 0;
            entry->EntityB = 0;
            entry->SurfaceA = entry->SurfaceB = tCollisionSound::UNUSED_SURFACE;
            entry->Sound = 0;
            entry->Status = COLLISION_SOUND_INACTIVE;
            m_NumActiveCollisionSounds--;
        }
    }
}

// Provisional names: these unused per-unit products are 0.0004f * 10.0.
// Their original purpose is unknown; keep both pinned constants and initializer emissions.
extern float gAudioHardwareInitScaleBase; // 0x91c214
// 0x899dd0 target: ??__EgAudioHardwareInitScale@@YAXXZ
float gAudioHardwareInitScale = gAudioHardwareInitScaleBase * 10.0; // 0xbd6f54
extern float gCollisionAudioInitScaleBase; // 0x91d97c
// 0x899e00 target: ??__EgCollisionAudioInitScale@@YAXXZ
float gCollisionAudioInitScale = gCollisionAudioInitScaleBase * 10.0; // 0xbd6f5c

#include "StaticObjects.h"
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

#include "AECollision.h"
#include "AESound.h"
#include "AudioEngine.h"
extern signed char* gFrontendVolumes; // 0xc5d0fc
extern CAudioEngine gAudio;          // 0x93c998
int RandomTrackIndex(int lo, int hi); // 0x4e4240 (random in [lo, hi])

// 0x4e47b0
void CAECollisionAudioEntity::ReportGlassCollisionEvent(int ev, CVector* pos, int time) {
    float speed = 1.0f;
    short sfx;
    switch (ev) {
    case 0x7b:
        sfx = 0x33;
        break;
    case 0x7c:
        sfx = 0x44;
        break;
    case 0x7d:
        sfx = 0x38;
        speed = 0.75f;
        break;
    case 0x7e:
        sfx = 0x38;
        break;
    case 0x7f:
        sfx = RandomTrackIndex(15, 18);
        break;
    case 0x80:
        sfx = RandomTrackIndex(15, 18);
        speed = 0.56f;
        break;
    default:
        return;
    }
    m_Sound.Initialise(2, sfx, this, *pos, (float)gFrontendVolumes[ev], 1.5f, speed, 1.0f,
                               false, 0, 0.0f, 0);
    if (time) {
        m_Sound.m_Speed = 0.0f;
        m_Sound.m_ClientVariable = (float)(gTimeMs + time);
        m_Sound.m_Event = ev;
        m_Sound.m_Flags = 4;
    }
    AESoundManager.RequestNewSound(&m_Sound);
}

// 0x4e48e0
void CAECollisionAudioEntity::ReportWaterSplashAtPosition(CVector pos, float vol) {
    if (!AEAudioHardware.IsSoundBankLoaded(0x27, 2)) {
        if (!gAudio.IsLoadingTuneActive())
            AEAudioHardware.LoadSoundBank(0x27, 2);
        return;
    }
    vol = gFrontendVolumes[0x76] + vol;
    m_Sound.Initialise(2, 0x43, this, pos, vol, 2.5f, 1.26f, 1.0f, false, 4, 0.0f, 0);
    m_Sound.m_Event = 1;
    AESoundManager.RequestNewSound(&m_Sound);
    m_Sound.Initialise(2, 0x42, this, pos, vol, 2.5f, 0.0f, 1.0f, false, 4, 0.0f, 0);
    m_Sound.m_Event = 2;
    m_Sound.m_ClientVariable = (float)(gTimeMs + 166);
    AESoundManager.RequestNewSound(&m_Sound);
}

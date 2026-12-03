#include "AEUserTracks.h"
#include "AEPedSpeechSlot.h"
// Grouped by class ownership/behaviour; original object boundaries remain provisional.
#include "Placeable.h"
#include "AEAudioUtility.h"
#include "AERadioTrackManager.h"
#include "AEAudioHardware.h"
#include "Vector.h"
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "Pool.h"
#include <new>
#include <stddef.h>
#include <stdlib.h>
#include <mmsystem.h>
#include <dsound.h>
#include "AEAudioChannel.h"
#include "AudioEngine.h"
#include "AESoundManager.h"
#include "AEAmbienceTrackManager.h"
#include "AECutsceneTrackManager.h"

// Audio initialisation helpers and engine startup (0x5d4090-0x5d4d60).
extern float g_bf1304; // 0xbf1304
extern char g_bf1309; // 0xbf1309
extern int g_bf131c; // 0xbf131c
extern int g_bf1354; // 0xbf1354
extern short g_bf1358; // 0xbf1358
extern int g_bf135c; // 0xbf135c
FILE* FileOpen(const char* name, const char* mode);  // 0x5488a0
int   FileRead(FILE* f, void* buf, int size);         // 0x5488f0
int   FileClose(FILE* f);                             // 0x548970

// Hardware channel allocation and audio subsystem startup.
extern CAEAudioHardware gAudioHardware;            // 0xbd6f60
int RandomTrackIndex(int lo, int hi);               // 0x4e4240: random in [lo, hi]
int GetFullFavoriteRadioStationList();                             // 0x56f620
extern int gTimeMs;                           // 0xc0fd74


// 0x5d4090
CAESoundChannelSlot::CAESoundChannelSlot() {}

// 0x5d40a0
int CAEAudioHardware::AllocateChannels(unsigned short n) {
    if (n > (unsigned short)m_nNumAvailableChannels || n < 1)
        return -1;
    for (int i = 0; i < 64;) {
        int used = m_aNumChannelsInSlot[i];
        if (used <= 0) {
            m_aNumChannelsInSlot[i] = n;
            m_nNumAvailableChannels -= n;
            return i;
        }
        i += used;
    }
    return -1;
}

extern int g_bf2138[14][5];  // 0xbf2138
extern int g_bf1f78[14][8];  // 0xbf1f78
extern int g_bf16b8[14][40]; // 0xbf16b8
extern int g_bf1370[14][15]; // 0xbf1370
extern unsigned char g_bf2250[0x1c]; // 0xbf2250
// 0x5d40f0
bool CAERadioTrackManager::Initialise_5d40f0(int channel) {
    m_HwClientHandle = channel;
    m_Mode = 7;
    m_IsInitialised = 0;
    m_DisplayStationName = 0;
    memcpy(m_ListenTimes, (void*)GetFullFavoriteRadioStationList(), 0x38);
    for (int k = 0; k < 14; k++) {
        for (int j = 0; j < 5; j++) g_bf2138[k][j] = -1;
        for (int j = 0; j < 8; j++) g_bf1f78[k][j] = -1;
        for (int j = 0; j < 40; j++) g_bf16b8[k][j] = -1;
        for (int j = 0; j < 15; j++) g_bf1370[k][j] = -1;
        tRadioState& state = m_RadioStates[k];
        state.TimeInPauseModeInMs = -1;
        state.TimeInMs = -1;
        state.TrackPlayTime = -1;
        state.GameClockDays = -1;
        state.GameClockHours = -1;
        for (int j = 0; j < 3; j++) {
            state.Elapsed[j] = 0;
            state.TrackQueue[j] = -1;
            state.TrackTypes[j] = 6;
        }
        m_TracksInARow[k] = 0;
    }
    m_RequestedSettings.StationID = (unsigned char)RandomTrackIndex(1, 13);
    m_RequestedSettings.BassSetting = 0;
    m_RequestedSettings.TrackFlags = 2;
    for (int j = 0; j < 5; j++) {
        m_RequestedSettings.TrackIndices[j] = 0xff;
        m_RequestedSettings.TrackQueue[j] = -1;
        m_RequestedSettings.TrackTypes[j] = 6;
    }
    m_RequestedSettings.CurrTrackType = 6;
    m_RequestedSettings.PrevTrackType = 6;
    m_RequestedSettings.CurrTrackIdx = -1;
    m_RequestedSettings.PrevTrackIdx = -1;
    m_SavedGameClockDays = 0xff;
    m_SavedGameClockHours = 0xff;
    m_RadioAutoSelect = 1;
    m_BassEnhance = 1;
    m_RequestedSettings.CurrTrackID = -1;
    m_RequestedSettings.PrevTrackID = -1;
    m_RequestedSettings.PlayTime = 0;
    m_RequestedSettings.TrackLengthMs = 0;
    m_StationsListed = 0;
    m_StationsListDown = 0;
    m_TimeRadioStationRetuned = 0;
    m_TimeToDisplayRadioName = 0;
    m_SavedTimeMs = 0;
    m_PlayBeginTime = 0;
    m_RetuneStartedTime = 0;
    m_Prev = 0;
    m_EnabledInPauseMode = 0;
    memcpy(&m_ActiveSettings, &m_RequestedSettings, sizeof(m_ActiveSettings));
    m_SavedRadioStationId = -1;
    m_RadioStationMenuRequest = -1;
    m_RadioStationScriptRequest = -1;
    g_bf2250[0x1a] = 0xff;
    g_bf2250[0x1b] = 3;
    m_PauseMode = 0;
    m_RetuneJustStarted = 0;
    m_RadioDuckedVolume = 0.0f;
    m_RadioDuckFadeRate = 0.0f;
    g_bf2250[2] = 0xff;
    g_bf2250[1] = 0xff;
    for (int j = 3; j <= 0x19; j++)
        g_bf2250[j] = 0;
    g_bf2250[0] = 0xff;
    m_UserTrackPlayMode = CUserTracks::GetPlayMode();
    return true;
}

// 0x5d4430
unsigned int CAECutsceneTrackManager::Initialise(unsigned int channel) {
    m_nAudioChannel = channel;
    m_bPlayRequest = 0;
    m_bPaused = 0;
    m_bIsUserTrack = 0;
    m_nStartPosition = 0;
    field_18 = 0;
    m_nStatus = 8;
    m_nTrackId = -1;
    field_10 = -1;
    return 1;
}

// 0x5d4460
bool CAEAmbienceTrackManager::Initialise(int channel) {
    m_Volume = -100.0f;
    m_HwClientHandle = channel;
    m_RequestedSettings.TrackID = -1;
    m_FreqFactor = 1.0f;
    m_RequestedSettings.PlayingTrackID = -1;
    m_AmbienceStatus = 8;
    m_RequestedSettings.TrackFlags = 3;
    return true;
}

// 0x5d44a0
bool CAESoundManager::Initialise() {
    unsigned short channels = (unsigned short)gAudioHardware.GetNumAvailableChannels();
    if (channels <= 10)
        return false;
    if (channels >= 300)
        channels = 300;
    m_nNumAllocatedPhysicalChannels = channels;
    m_nAudioHardwareHandle = (short)gAudioHardware.AllocateChannels(channels);
    if (m_nAudioHardwareHandle == -1)
        return false;
    // The target allocates the trivial two-byte slot class; the manager stores its indices.
    m_pPhysicallyPlayingSoundList = (short*)new CAESoundChannelSlot[m_nNumAllocatedPhysicalChannels];
    m_pChannelPositions = new short[m_nNumAllocatedPhysicalChannels];
    m_pPrioritisedSoundList = new short[m_nNumAllocatedPhysicalChannels];
    for (int i = 0; i < 300; i++) {
        m_aSounds[i].m_IsInUse = 0;
        m_aSounds[i].m_IsPhysicallyPlaying = 0;
    }
    for (short i = 0; i < m_nNumAllocatedPhysicalChannels; i++)
        m_pPhysicallyPlayingSoundList[i] = -1;
    m_nTimeLastCalled = gTimeMs;
    m_nTimeLastCalledUnpaused = 0;
    m_bWasGamePausedLastFrame = 0;
    m_bManuallyPaused = 0;
    printf("Initialised SoundManager\n");
    return true;
}

extern float g_bd87a8; // 0xbd87a8
extern float g_bd87ac; // 0xbd87ac
extern float g_bd87b0; // 0xbd87b0
extern float g_bd87b4; // 0xbd87b4
extern float g_bd87b8[48][2];                        // 0xbd87b8
extern LARGE_INTEGER gAudioPerformanceFrequency;                       // 0xbd8798: performance frequency
extern unsigned __int64 gAudioStartTimeMs;                    // 0xbd87a0: start time (ms)
// 0x5d4620
void InitialiseAudioTimeAndAttenuation() {
    g_bd87a8 = 0.0f;
    g_bd87ac = -100.0f;
    g_bd87b0 = 1e-05f;
    float* p = g_bd87b8[0];
    for (int i = 0x2f, n = 0x30; n; i--, n--, p += 2) {
        float v = (float)pow(1.2000000476837158, (double)i);
        v = (float)(10.0 / v);
        *p = v;
        g_bd87b4 = (float)log10(v); // the original stores to this one address on every pass
    }
    if (!QueryPerformanceFrequency(&gAudioPerformanceFrequency))
        GetLastError();
    gAudioStartTimeMs = 0;
    gAudioStartTimeMs = CAEAudioUtility::GetCurrentTimeInMS();
}

// 0x5d46e0
void LoadPedAudioBanks() {
    gAudioHardware.LoadSoundBank(0, 0x29);
    gAudioHardware.LoadSoundBank(0x80, 0x20);
}

extern CAEPedSpeechSlot gSpeechSlots[6]; // 0xbf1258
extern short g_bf0a50[0x96][2];         // 0xbf0a50
extern int g_bf0ca8[0x168];             // 0xbf0ca8
extern short gConversationLines[4][2];            // 0xbf0a28
extern short g_bf0a4c; // 0xbf0a4c
extern short gConversationSlotFirst_bf0a40; // 0xbf0a40
extern void* g_bf0a48; // 0xbf0a48
extern void* g_bf0a44; // 0xbf0a44
extern short gConversationSlotSecond_bf0a3c; // 0xbf0a3c
extern CPed* g_bf0a38; // 0xbf0a38
extern char g_bf0a1a; // 0xbf0a1a
extern char g_bf0a17; // 0xbf0a17
extern short g_bf0a1c; // 0xbf0a1c
extern char g_bf0a16; // 0xbf0a16
extern char g_bf0a13; // 0xbf0a13
extern char g_bf0a12; // 0xbf0a12
extern int g_bf0a20; // 0xbf0a20
extern short g_bf0a18; // 0xbf0a18
extern short g_bf0a14; // 0xbf0a14
extern short g_bf0a10; // 0xbf0a10
// 0x5d4700
void InitialisePedSpeechState() {
    for (int i = 0; i < 6; i++) {
        CAEPedSpeechSlot& slot = gSpeechSlots[i];
        slot.Status = 0;
        slot.SoundID = -1;
        slot.SoundBankID = -1;
        slot.GlobalContext = -1;
        slot.AudioEntity = 0;
        slot.Sound = 0;
        slot.StartPlaybackTime = 0;
        slot.PedAudioType = -1;
        slot.ReservedForPedConversation = 0;
        slot.ReservedForPlayerConversation = 0;
        slot.ForceAudible = 0;
    }
    for (int i = 0; i < 0x96; i++)
        g_bf0a50[i][0] = g_bf0a50[i][1] = -1;
    g_bf0a4c = 0;
    CAEPedSpeechAudioEntity::Reset();
    for (int i = 0; i < 0x168; i++)
        g_bf0ca8[i] = gTimeMs + RandomTrackIndex(3000, 7000);
    gConversationSlotFirst_bf0a40 = -1;
    g_bf0a48 = 0;
    g_bf0a44 = 0;
    gConversationSlotSecond_bf0a3c = -1;
    g_bf0a38 = 0;
    g_bf0a1a = 0;
    g_bf0a17 = 0;
    for (int i = 0; i < 4; i++)
        gConversationLines[i][0] = gConversationLines[i][1] = -1;
    g_bf0a4c = 0;
    g_bf0a1c = -1;
    g_bf0a16 = 0;
    g_bf0a13 = 0;
    g_bf0a12 = 0;
    g_bf0a20 = 0;
    g_bf0a18 = -1;
    g_bf0a14 = -1;
    g_bf0a10 = -1;
}

extern short gVehBankSlots[10][2];       // 0xbfaf64
extern int g_bfaf60; // 0xbfaf60
extern int g_bfaf50; // 0xbfaf50
extern int gPlayerPedAudio; // 0xbfaf54
extern short gVehBankNext_bfaf5c; // 0xbfaf5c
extern char g_bfaf58; // 0xbfaf58
// 0x5d4840
void InitialiseVehicleAudioState() {
    for (int i = 0; i < 10; i++) {
        gVehBankSlots[i][0] = -1;
        gVehBankSlots[i][1] = 0;
    }
    gAudioHardware.LoadSoundBank(0x8a, 0x13);
    gAudioHardware.LoadSoundBank(0xd, 0x12);
    gAudioHardware.LoadSoundBank(0x4a, 0x11);
    g_bfaf60 = 0;
    g_bfaf50 = 0;
    gPlayerPedAudio = 0;
    gVehBankNext_bfaf5c = 0;
    g_bfaf58 = 0;
}

// 0x5d4900
void CAEFrontendAudioEntity::Initialise() {
    m_LastFrameGeneral = 0;
    m_LastFrameMissionComplete = 0;
    m_LastFrameBulletPass = 0;
    m_BulletPassCount = 0;
    m_BulletPassBank = 0x1c;
    m_Unused7E = -1;
    m_LastTimeCarRespray = 0;
    m_LastTimeTimerCount = 0;
    m_IsAmplifierWakeUpPlaying = 0;
    m_AmplifierWakeUpSound = 0;
    gAudioHardware.LoadSoundBank(0x3c, 1);
    gAudioHardware.LoadSoundBank(0x3b, 0);
    gAudioHardware.LoadSoundBank(0x1c, 0x2a);
    m_LoadingTuneSeed = (unsigned char)RandomTrackIndex(0, 3);
    gAudioHardware.LoadSound(0x52, (unsigned short)((signed char)m_LoadingTuneSeed * 2), 2);
    gAudioHardware.LoadSound(0x52, (unsigned short)((signed char)m_LoadingTuneSeed * 2 + 1), 5);
}

// 0x5d49b0
void CAEScriptAudioEntity::InitialiseMissionAudioSlots() {
    for (int i = 0; i < 4; i++) {
        CAEMissionAudioSlot& slot = m_aMissionAudioSlots[i];
        slot.m_Position.x = slot.m_Position.y = slot.m_Position.z = -1000.0f;
        slot.m_Entity = 0;
        slot.m_Sound = 0;
        slot.m_Event = slot.m_Bank = slot.m_SoundId = -1;
    }
}

// 0x5d4ad0
void CAECollisionAudioEntity::Initialise() {
    m_NumActiveCollisionSounds = 0;
    // Matching: this byte cursor must address EntityB; a record-pointer walk changes codegen.
    // The cursor starts at a named member; the displacements below are within tCollisionSound.
    char* entry = reinterpret_cast<char*>(&m_CollisionSoundList[0].EntityB);
    for (int i = 0; i < 300; ++i, entry += sizeof(tCollisionSound)) {
        *(int*)(entry - 4) = 0; // EntityA
        *(int*)entry = 0; // EntityB
        *(unsigned char*)(entry + 0xd) = tCollisionSound::UNUSED_SURFACE; // SurfaceA
        *(unsigned char*)(entry + 0xe) = tCollisionSound::UNUSED_SURFACE; // SurfaceB
        *(int*)(entry + 4) = 0; // Sound
        *(unsigned char*)(entry + 0xc) = COLLISION_SOUND_INACTIVE; // Status
        *(int*)(entry + 8) = 0; // LoopStopTimeMs
    }
    for (int i = 0; i < 195; i++)
        m_aLastCollisionSoundIds[i] = -1;
    m_LastBulletHitSoundID = -1;
}

// 0x5d4b30
void InitialisePoliceScannerState() { g_bf1304 = 0.0f; g_bf135c = 0; g_bf1309 = 0; g_bf1358 = 0; g_bf1354 = 0; g_bf131c = 0; }
extern CAERadioTrackManager gAERadio;   // 0x93b9e0
extern char* gFrontendVolumes;              // 0xc5d0fc: AUDIO\CONFIG\EVENTVOL.DAT contents


void Func_59cbe0();                 // 0x59cbe0
void CdStreamRead();                 // 0x59cbf0
// 0x5d4b60
bool CAudioEngine::Initialise() {
    Func_59cbe0();
    if (!gAudioHardware.Initialise())
        return false;
    m_nAudioHardwareHandle = (short)gAudioHardware.AllocateChannels(1);
    if (!gAERadio.Initialise_5d40f0(m_nAudioHardwareHandle))
        return false;
    AECutsceneTrackManager.m_nAudioChannel = m_nAudioHardwareHandle;
    AECutsceneTrackManager.m_nStatus = 8;
    AECutsceneTrackManager.m_bPlayRequest = 0;
    AECutsceneTrackManager.m_bPaused = 0;
    AECutsceneTrackManager.m_bIsUserTrack = 0;
    AECutsceneTrackManager.m_nTrackId = -1;
    AECutsceneTrackManager.field_10 = -1;
    AECutsceneTrackManager.m_nStartPosition = 0;
    AECutsceneTrackManager.field_18 = 0;
    AEAmbienceTrackManager.m_Volume = -100.0f;
    AEAmbienceTrackManager.m_HwClientHandle = m_nAudioHardwareHandle;
    AEAmbienceTrackManager.m_FreqFactor = 1.0f;
    AEAmbienceTrackManager.m_AmbienceStatus = 8;
    AEAmbienceTrackManager.m_RequestedSettings.TrackFlags = 3;
    AEAmbienceTrackManager.m_RequestedSettings.TrackID = -1;
    AEAmbienceTrackManager.m_RequestedSettings.PlayingTrackID = -1;
    if (!AESoundManager.Initialise())
        return false;
    gFrontendVolumes = new char[0xb159];
    FILE* f = FileOpen("AUDIO\\CONFIG\\EVENTVOL.DAT", "r");
    if (!f)
        return false;
    if (FileRead(f, gFrontendVolumes, 0xb159) != 0xb159) {
        FileClose(f);
        return false;
    }
    FileClose(f);
    m_frontendAudio.Initialise();
    SetEffectsFaderScalingFactor(0.0f);
    InitialiseAudioTimeAndAttenuation();
    LoadPedAudioBanks();
    InitialisePedSpeechState();
    InitialiseVehicleAudioState();
    gAudioHardware.LoadSoundBank(0x34, 4);
    gAudioHardware.LoadSoundBank(0x69, 6);
    gAudioHardware.LoadSoundBank(0x33, 0x1f);
    gAudioHardware.LoadSoundBank(0x34, 4);
    InitialisePoliceScannerState();
    m_scriptAudio.InitialiseMissionAudioSlots();
    m_pedlessSpeechAudio.Initialise();
    m_collisionAudio.Initialise();
    m_nCurrentRadioStationId = 0xff;
    m_bPlayingMissionCompleteTrack = 0;
    m_bStoppingMissionCompleteTrack = 0;
    CdStreamRead();
    return true;
}

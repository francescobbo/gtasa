#include "AEPedSpeechAudioEntity.h"
#include "AEFrontendAudioEntity.h"
#include "AEScriptAudioEntity.h"
#include "AECollisionAudioEntity.h"
#include "RadioStats.h"
#include "AEAudioUtility.h"
#include "AEAudioPlatform.h"
#include "AEPedSpeechState.h"
#include "AEAudioGameState.h"
#include "AEAudioHardware.h"
#include "AEPedSpeechSlot.h"
#include "AERadioTrackManager.h"
#include "AESoundManager.h"
#include "AudioEngine.h"
#include "AERadioData.h"
#include "AEPoliceScannerState.h"
#include "AEVehicleAudioState.h"
#include "AEUserTracks.h"
// Audio startup; original object ownership remains provisional.
#include "Vector.h"
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <new>
#include <mmsystem.h>
#include <dsound.h>
#include "AEAudioChannel.h"
#include "AEAmbienceTrackManager.h"
#include "AECutsceneTrackManager.h"
#include "Timer.h"
unsigned __int64 gAudioStartTimeMs; // 0xbd87a0
// name: Android CAEAudioUtility::m_sfLogLookup[50][2] (StaticInitialise), split into these five here
float gLogLookup[50][2]; // 0xbd87a8 name: Android CAEAudioUtility::m_sfLogLookup (ratio, dB)

// Audio initialisation helpers and engine startup (0x5d4090-0x5d4d60).

// Engine startup includes expanded forms of the small initialization routines.
// Replacing them with header-defined calls changes the current engine body;
// the original inline definitions and emitting unit still need reconstruction.

// Inline channel-slot constructor copy used by the array constructor iterator.
// 0x5d4090 target: ??0CAESoundChannelSlot@@QAE@XZ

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

// 0x5d40f0
bool CAERadioTrackManager::Initialise(int channel) {
    m_HwClientHandle = channel;
    m_Mode = 7;
    m_IsInitialised = 0;
    m_DisplayStationName = 0;
    memcpy(m_ListenTimes, GetFullFavoriteRadioStationList(), 0x38);
    for (int k = 0; k < 14; k++) {
        memset(gRadioMusicTrackHistory[k], -1, sizeof(gRadioMusicTrackHistory[k]));
        for (int j = 0; j < 8; j++) gRadioIdentTrackHistory[k][j] = -1;
        for (int j = 0; j < 40; j++) gRadioAdvertTrackHistory[k][j] = -1;
        for (int j = 0; j < 15; j++) gRadioDJBanterTrackHistory[k][j] = -1;
        tRadioState& state = m_RadioStates[k];
        state.TimeInPauseModeInMs = -1;
        state.TimeInMs = -1;
        state.TrackPlayTime = -1;
        state.GameClockDays = -1;
        state.GameClockHours = -1;
        // Matching: a walking TrackQueue pointer keeps the original's loop (the indexed form is unrolled).
        int* queue = state.TrackQueue;
        for (int j = 0; j < 3; j++) {
            state.Elapsed[j] = 0;
            *queue++ = -1;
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
    gRadioStatistics.SpecialDJBanterIndex = 0xff;
    gRadioStatistics.SpecialDJBanterPending = 3;
    m_PauseMode = 0;
    m_RetuneJustStarted = 0;
    m_RadioDuckedVolume = 0.0f;
    m_RadioDuckFadeRate = 0.0f;
    gRadioStatistics.LastGameClockDays = 0xff;
    gRadioStatistics.LastGameClockHours = 0xff;
    for (int j = 3; j <= 0x19; j++)
        gRadioStatistics.MissionStats[j - 3] = 0;
    gRadioStatistics.TimeoutHours = 0xff;
    m_UserTrackPlayMode = gUserTracks.GetPlayMode();
    return true;
}

// 0x5d4430
bool CAECutsceneTrackManager::Initialise(unsigned int channel) {
    m_nAudioChannel = channel;
    m_bPlayRequest = 0;
    m_bPaused = 0;
    m_bIsUserTrack = 0;
    m_nStartPosition = 0;
    m_nTrackId = -1;
    m_nRequestedPlayingTrackId = -1;
    m_nRequestedTrackLengthMs = 0;
    m_nStatus = 8;
    return true;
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
    unsigned short channels = (unsigned short)AEAudioHardware.GetNumAvailableChannels();
    if (channels <= 10)
        return false;
    if (channels >= 300)
        channels = 300;
    m_nNumAllocatedPhysicalChannels = channels;
    m_nAudioHardwareHandle = (short)AEAudioHardware.AllocateChannels(channels);
    if (m_nAudioHardwareHandle == -1)
        return false;
    // The target allocates the counted array of two-byte slots; the manager stores its indices.
    m_pPhysicallyPlayingSoundList = new CAESoundChannelSlot[m_nNumAllocatedPhysicalChannels];
    m_pChannelPositions = new short[m_nNumAllocatedPhysicalChannels];
    m_pPrioritisedSoundList = new short[m_nNumAllocatedPhysicalChannels];
    for (int i = 0; i < 300; i++) {
        m_aSounds[i].m_IsInUse = 0;
        m_aSounds[i].m_IsPhysicallyPlaying = 0;
    }
    for (short i = 0; i < m_nNumAllocatedPhysicalChannels; i++)
        m_pPhysicallyPlayingSoundList[i].m_nSoundIndex = -1;
    m_nTimeLastCalled = (int&)gTimeMs;
    m_nTimeLastCalledUnpaused = 0;
    m_bWasGamePausedLastFrame = 0;
    m_bManuallyPaused = 0;
    printf("Initialised SoundManager\n");
    return true;
}

// 0x5d4620
void InitialiseAudioTimeAndAttenuation() {
    gLogLookup[0][0] = 0.0f;
    gLogLookup[0][1] = -100.0f;
    gLogLookup[1][0] = 1e-05f;
    float* p = gLogLookup[2];
    for (int i = 0x2f, n = 0x30; n; i--, n--, p += 2) {
        float v = (float)pow(1.2000000476837158, (double)i);
        v = (float)(10.0 / v);
        *p = v;
        gLogLookup[1][1] = log10(v); // sic: [1][1] on every pass (as in Android)
    }
    if (!QueryPerformanceFrequency(&gAudioPerformanceFrequency))
        GetLastError();
    gAudioStartTimeMs = 0;
    gAudioStartTimeMs = CAEAudioUtility::GetCurrentTimeInMS();
}

void LoadPedAudioBanks(); // 0x5d46e0

// 0x5d4700
void InitialisePedSpeechState() {
    // Matching: the original inlines CAEPedSpeechSlot::Reset for the six slots; a
    // pointer-walking loop keeps the original's structure (indexed forms get unrolled).
    CAEPedSpeechSlot* slot = gSpeechSlots;
    int n = 6;
    do {
        slot->Status = 0;
        slot->AudioEntity = 0;
        slot->Sound = 0;
        slot->StartPlaybackTime = 0;
        slot->SoundID = -1;
        slot->SoundBankID = -1;
        slot->GlobalContext = -1;
        slot->PedAudioType = -1;
        slot->ReservedForPedConversation = 0;
        slot->ReservedForPlayerConversation = 0;
        slot->ForceAudible = 0;
        slot++;
    } while (--n);
    short* recent = &gPhraseMemory[0][1];
    int nRecent = 0x96;
    do {
        recent[-1] = -1;
        *recent = -1;
        recent += 2;
    } while (--nRecent);
    gNextSpeechSlot = 0;
    CAEPedSpeechAudioEntity::Reset();
    int* timer = gGlobalSpeechContextNextPlayTime;
    int nTimer = 0x168;
    do {
        int now = (int&)gTimeMs; // read before the call, as the original does
        *timer++ = now + RandomTrackIndex(3000, 7000);
    } while (--nTimer);
    gConversationPedSlot1 = -1;
    gConversationPed1 = 0;
    gConversationPed2 = 0;
    gConversationPedSlot2 = -1;
    gPlayerConversationPed = 0;
    gPedConversationHappening = 0;
    gPlayerConversationHappening = 0;
    short* line = &gConversationLines[0][1];
    int nLines = 4;
    do {
        line[-1] = -1;
        *line = -1;
        line += 2;
    } while (--nLines);
    gNextSpeechSlot = 0;
    gCJBasicMood = -1;
    gAllSpeechDisabled = 0;
    gAPlayerSpeaking = 0;
    gPedSpeechPlaying = 0;
    gCJMoodOverrideTime = 0;
    gCJGangBanging = -1;
    gCJFat = -1;
    gCJWellDressed = -1;
}

// 0x5d4840
void InitialiseVehicleAudioState() {
    // Matching: a walking pointer keeps the original's loop (the indexed form gets unrolled).
    short* refCount = &gVehicleAudioBankSlots[0].RefCount;
    int i = 10;
    do {
        refCount[-1] = -1;
        *refCount = 0;
        refCount += 2;
    } while (--i);
    AEAudioHardware.LoadSoundBank(0x8a, 0x13);
    AEAudioHardware.LoadSoundBank(0xd, 0x12);
    AEAudioHardware.LoadSoundBank(0x4a, 0x11);
    gVehicleAudioSettingsForRadio = 0;
    gVehicleAudioRadioDriver = 0;
    gVehicleAudioPlayerDriver = 0;
    gNextVehicleAudioBankSlot = 0;
    gVehicleAudioHelicoptersDisabled = 0;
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
    AEAudioHardware.LoadSoundBank(0x3c, 1);
    AEAudioHardware.LoadSoundBank(0x3b, 0);
    AEAudioHardware.LoadSoundBank(0x1c, 0x2a);
    m_LoadingTuneSeed = (unsigned char)RandomTrackIndex(0, 3);
    AEAudioHardware.LoadSound(0x52, (unsigned short)((signed char)m_LoadingTuneSeed * 2), 2);
    AEAudioHardware.LoadSound(0x52, (unsigned short)((signed char)m_LoadingTuneSeed * 2 + 1), 5);
}

// 0x5d49b0
void CAEScriptAudioEntity::InitialiseMissionAudioSlots() {
    // Matching: the original is the four slots unrolled, with the -1000.0f position copied through stack temporaries.
    for (int i = 0; i < 4; i++) {
        CAEMissionAudioSlot& slot = m_aMissionAudioSlots[i];
        CVector pos = CVector(-1000.0f, -1000.0f, -1000.0f);
        slot.m_Position = pos;
        slot.m_Entity = 0;
        slot.m_Sound = 0;
        slot.m_Event = slot.m_Bank = slot.m_SoundId = -1;
    }
}

// 0x5d4ad0
void CAECollisionAudioEntity::Initialise() {
    int i;
    m_NumActiveCollisionSounds = 0;
    for (i = 0; i < 300; i++) {
        m_CollisionSoundList[i].EntityA = 0;
        m_CollisionSoundList[i].EntityB = 0;
        m_CollisionSoundList[i].SurfaceA = tCollisionSound::UNUSED_SURFACE;
        m_CollisionSoundList[i].SurfaceB = tCollisionSound::UNUSED_SURFACE;
        m_CollisionSoundList[i].Sound = 0;
        m_CollisionSoundList[i].Status = COLLISION_SOUND_INACTIVE;
        m_CollisionSoundList[i].LoopStopTimeMs = 0;
    }
    for (i = 0; i < 195; i++)
        m_aLastCollisionSoundIds[i] = -1;
    m_LastBulletHitSoundID = -1;
}

void InitialisePoliceScannerState(); // 0x5d4b30

void PauseLoadingScreen();  // 0x59cbe0
void ContinueLoadingScreen(); // 0x59cbf0
// 0x5d4b60
bool CAudioEngine::Initialise() {
    PauseLoadingScreen();
    if (!AEAudioHardware.Initialise())
        return false;
    int slot;
    if (1 > (unsigned short)AEAudioHardware.m_nNumAvailableChannels) {
        slot = -1;
    } else {
        int i = 0;
        for (; i < 64;) {
            int used = AEAudioHardware.m_aNumChannelsInSlot[i];
            if (used > 0) {
                i += used;
                continue;
            }
            AEAudioHardware.m_aNumChannelsInSlot[i] = 1;
            AEAudioHardware.m_nNumAvailableChannels -= 1;
            break;
        }
        if (i >= 64)
            slot = -1;
        else
            slot = (unsigned short)i;
    }
    m_nAudioHardwareHandle = (short)slot;
    if (!AERadioTrackManager.Initialise(m_nAudioHardwareHandle))
        return false;
    AECutsceneTrackManager.m_nAudioChannel = m_nAudioHardwareHandle;
    AECutsceneTrackManager.m_nStatus = 8;
    AECutsceneTrackManager.m_bPlayRequest = 0;
    AECutsceneTrackManager.m_bPaused = 0;
    AECutsceneTrackManager.m_bIsUserTrack = 0;
    AECutsceneTrackManager.m_nTrackId = -1;
    AECutsceneTrackManager.m_nRequestedPlayingTrackId = -1;
    AECutsceneTrackManager.m_nStartPosition = 0;
    AECutsceneTrackManager.m_nRequestedTrackLengthMs = 0;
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
    AEAudioHardware.LoadSoundBank(0x34, 4);
    AEAudioHardware.LoadSoundBank(0x69, 6);
    AEAudioHardware.LoadSoundBank(0x33, 0x1f);
    AEAudioHardware.LoadSoundBank(0x34, 4);
    InitialisePoliceScannerState();
    m_scriptAudio.InitialiseMissionAudioSlots();
    m_pedlessSpeechAudio.Initialise();
    m_collisionAudio.Initialise();
    m_nCurrentRadioStationId = 0xff;
    m_bPlayingMissionCompleteTrack = 0;
    m_bStoppingMissionCompleteTrack = 0;
    ContinueLoadingScreen();
    return true;
}

#include <new> // declare array delete separately from scalar delete
// The audio engine (CAudioEngine, gta-reversed's name), units.txt row 0x512af7-0x514370: the engine's
// members' inline destructors, its wrappers onto the member entities and the audio managers, the service and
// start/stop, plus its dynamic initializer (0x89a800).
#include "AudioEngine.h"
#include "AEAudioEntity.h"
#include "AEGlobalWeaponAudioEntity.h"
#include "AEAmbienceTrackManager.h"
#include "AECutsceneTrackManager.h"
#include "AERadioTrackManager.h"
#include "AEAudioHardware.h"
#include "AESoundManager.h"
#include "AEUserTracks.h"
#include "AEAudioChannel.h"
#include "Physical.h"

// the menu volume settings (0..64) to the hardware's scaling factors
#define VOLUME_SCALE (1.0 / 64)

extern char gCodePause;  // 0xc0fd39
extern char gUserPause;  // 0xc0fd3a
extern char g_bd6f3d;  // 0xbd6f3d
extern char* gFrontendVolumes; // 0xc5d0fc
int StaticGetPlayerVehicleAudioSettingsForRadio(); // 0x5008c0
char* FindPlayerPed(int player); // 0x560ee0
void DestroyAudioEngine();  // 0x89d600
extern "C" int __cdecl atexit(void (__cdecl*)(void));

// 0x512b00 target: ??1CAEFrontendAudioEntity@@QAE@XZ

// (identical to ~CAEDoorAudioEntity: the linker kept one copy)
// 0x512b70 target: ??1CAEExplosionAudioEntity@@QAE@XZ

// 0x512b80 target: ??1CAEScriptAudioEntity@@QAE@XZ

// 0x512c10 target: ??1CAECollisionAudioEntity@@QAE@XZ

// 0x512c20 target: ??1CAEWeaponAudioEntity@@QAE@XZ

// 0x512c30 target: ??1CAEGlobalWeaponAudioEntity@@QAE@XZ

// 0x512ca0 target: ??1CAEPedlessSpeechAudioEntity@@QAE@XZ

// 0x512cb0
CAudioEngine::~CAudioEngine() {}

// 0x512dd0
char CAudioEngine::IsLoadingTuneActive() { return m_frontendAudio.IsLoadingTuneActive(); }

// 0x512de0
void CAudioEngine::ResetStatistics() { AERadioTrackManager.ResetStatistics(); }

// 0x512df0
void CAudioEngine::Restart() { AESoundManager.PauseManually(0); }

// 0x512e00 target: ??_GCAEGlobalWeaponAudioEntity@@QAEPAXI@Z

// v / 64 to +0x410 of 0xbd6f60.
// 0x512e80
void CAudioEngine::SetMusicMasterVolume(char v) { AEAudioHardware.SetMusicMasterScalingFactor(v * VOLUME_SCALE); }

// v / 64 to +0x414 of 0xbd6f60.
// 0x512eb0
void CAudioEngine::SetEffectsMasterVolume(char v) { AEAudioHardware.SetEffectsMasterScalingFactor(v * VOLUME_SCALE); }

// 0x512ee0
void CAudioEngine::SetMusicFaderScalingFactor(float v) { AEAudioHardware.SetMusicFaderScalingFactor(v); }

// (same object as CAudioEngine)
// +0xb4 of the audio engine
// 0x512f00
void CAudioEngine::SetEffectsFaderScalingFactor(float v) { AEAudioHardware.SetEffectsFaderScalingFactor(v); }

// 0x512f20
void CAudioEngine::SetNonStreamFaderScalingFactor(float v) { AEAudioHardware.SetNonStreamFaderScalingFactor(v); }

// 0x512f40
void CAudioEngine::SetStreamFaderScalingFactor(float v) { AEAudioHardware.SetStreamFaderScalingFactor(v); }

// 0x512f60
void CAudioEngine::DisableEffectsLoading() { AEAudioHardware.DisableEffectsLoading(); }

// 0x512f70
void CAudioEngine::EnableEffectsLoading() { AEAudioHardware.EnableEffectsLoading(); }

// a front-end sound event (0x4e8030 on the front-end entity)
// 0x512f80
void CAudioEngine::ReportFrontendAudioEvent(int ev, float a, float b) { m_frontendAudio.AddAudioEvent(ev, a, b); }

// a collision sound (0x4e6280 on the collision entity)
// 0x512fb0
void CAudioEngine::ReportCollision(CEntity* a, CEntity* b, unsigned char c, unsigned char d, void* e, CVector* f, float g, float h, bool i, bool j) {
    m_collisionAudio.ReportCollision(a, b, c, d, e, f, g, h, i, j);
}

// 0x513000
void CAudioEngine::ReportBulletHit(CEntity* e, unsigned char surface, CVector* pos, float angle) {
    m_collisionAudio.ReportBulletHit(e, surface, pos, angle);
}

// 0x513030
void CAudioEngine::ReportObjectDestruction(CObject* o) { m_collisionAudio.ReportObjectDestruction(o); }

// 0x513040
void CAudioEngine::ReportGlassCollisionEvent(int ev, CVector* pos) { m_collisionAudio.ReportGlassCollisionEvent(ev, pos, 0); }

// 0x513060
void CAudioEngine::ReportWaterSplash(CPed* p, float v, int a) { m_collisionAudio.ReportWaterSplash((CEntity*)p, v, (char)a); }

// 0x513090
void CAudioEngine::ReportWaterSplashAtPosition(CVector pos, float vol) { m_collisionAudio.ReportWaterSplashAtPosition(pos, vol); }

// 0x5130c0
void CAudioEngine::ReportWeaponEvent(int ev, int a, int b) { m_globalWeaponAudio->AddAudioEvent(ev, a, b); }

// 0x5130d0
void CAudioEngine::ReportDoorMovement(CObject* o) { m_doorAudio.AddAudioEvent(0xa3, (CEntity*)o); }

// 0x5130f0
void CAudioEngine::StopRadio(int a, int b) { AERadioTrackManager.StopRadio((char*)a, b); }

// 0x513100
void CAudioEngine::SetRadioAutoRetuneOnOff(char v) { AERadioTrackManager.SetRadioAutoRetuneOnOff(v); }

// 0x513110
void CAudioEngine::SetBassEnhanceOnOff(char v) { AERadioTrackManager.SetBassEnhanceOnOff(v); }

// 0x513120
void CAudioEngine::SetRadioBassSetting(int a0, float a1) { AERadioTrackManager.SetBassSetting(a0, a1); }

// 0x513140
void CAudioEngine::InitialiseRadioStationID(int a) { AERadioTrackManager.InitialiseRadioStationID(a); }

// 0x513150
bool CAudioEngine::IsRadioOn() { return AERadioTrackManager.IsRadioOn(); }

// 0x513160
char CAudioEngine::HasRadioRetuneJustStarted() { return AERadioTrackManager.HasRadioRetuneJustStarted(); }

// 0x513170
bool CAudioEngine::IsRadioRetuneInProgress() { return m_frontendAudio.IsRadioTuneSoundActive(); }

// 0x513180
const char* CAudioEngine::RadioStationName(unsigned char station) {
    return AERadioTrackManager.GetRadioStationName((char)station);
}

// 0x513190
void CAudioEngine::GetRadioStationNameKey(int a, int b) { AERadioTrackManager.GetRadioStationNameKey(a, (char*)b); }

// 0x5131a0
int* CAudioEngine::GetRadioStationListenTimes() { return AERadioTrackManager.GetRadioStationListenTimes(); }

// 0x5131b0
void CAudioEngine::DisplayRadioStationName() { AERadioTrackManager.DisplayRadioStationName(); }

// 0x5131c0
char CAudioEngine::GetCurrentRadioStationID() { return AERadioTrackManager.GetCurrentRadioStationID(); }

// 0x5131d0
bool CAudioEngine::IsVehicleRadioActive() { return AERadioTrackManager.IsVehicleRadioActive(); }

// 0x513210
void CAudioEngine::PlayPreloadedCutsceneTrack() { AECutsceneTrackManager.PlayPreloadedCutsceneTrack(); }

// the cutscene track stopped; with a, the cutscene manager is serviced until it is done and the radio
// station saved in +0x2 (or the retune one) restarts
// 0x513220
int CAudioEngine::StopCutsceneTrack(int a) {
    AECutsceneTrackManager.StopCutsceneTrack();
    if (!(char)a) {
        if (m_bPlayingMissionCompleteTrack)
            *(unsigned short*)&m_bPlayingMissionCompleteTrack = 0x100;
        return 0;
    }
    while (AECutsceneTrackManager.IsCutsceneTrackActive()) {
        AECutsceneTrackManager.Service(AEAudioHardware.GetTrackPlayTime());
        AEAudioHardware.Service();
    }
    if ((signed char)m_nCurrentRadioStationId >= 0) {
        if (AERadioTrackManager.IsVehicleRadioActive())
            AERadioTrackManager.StartRadio(m_nCurrentRadioStationId, 0, 0.0f, 0);
        m_nCurrentRadioStationId = 0xff;
        m_bPlayingMissionCompleteTrack = 0;
        return 0;
    }
    if (AERadioTrackManager.IsVehicleRadioActive())
        AERadioTrackManager.StartRadioWithSettings((char*)StaticGetPlayerVehicleAudioSettingsForRadio());
    m_bPlayingMissionCompleteTrack = 0;
    return 0;
}

// 0x5132f0
bool CAudioEngine::IsCutsceneTrackActive() { return AECutsceneTrackManager.IsCutsceneTrackActive(); }

// 0x513300
char CAudioEngine::GetCutsceneTrackStatus() { return AECutsceneTrackManager.GetCutsceneTrackStatus(); }

// 0x513310
char CAudioEngine::GetBeatTrackStatus() { return AECutsceneTrackManager.GetCutsceneTrackStatus(); }

// 0x513320
void CAudioEngine::PlayPreloadedBeatTrack(char a) {
    AECutsceneTrackManager.PlayPreloadedCutsceneTrack();
    m_bPlayingMissionCompleteTrack = a;
}

// 0x513340
int CAudioEngine::StopBeatTrack() { return StopCutsceneTrack(1); }

// 0x513350
int* CAudioEngine::GetBeatInfo() { AEAudioHardware.GetBeatInfo(&field_8); return &field_8; }

// 0x513370
char CAudioEngine::IsBeatInfoPresent() { AEAudioHardware.GetBeatInfo(&field_8); return field_a8 != 0; }

// 0x513390
void CAudioEngine::PauseBeatTrack(unsigned char a) { AECutsceneTrackManager.PauseTrack(a); }

// 0x5133a0
char CAudioEngine::IsAmbienceTrackActive() { return AEAmbienceTrackManager.IsAmbienceTrackActive(); }

// 0x5133b0
void CAudioEngine::StopAmbienceTrack(int wait) {
    AEAmbienceTrackManager.StopAmbienceTrack();
    if (static_cast<unsigned char>(wait)) {
        while (AEAmbienceTrackManager.IsAmbienceTrackActive()) {
            AEAmbienceTrackManager.Service(AEAudioHardware.GetTrackPlayTime());
            AEAudioHardware.Service();
        }
    }
}

// 0x513410
bool CAudioEngine::DoesAmbienceTrackOverrideRadio() { return AEAmbienceTrackManager.m_OverrideRadio; }

// 0x513420
bool CAudioEngine::IsAmbienceRadioActive() { return AEAmbienceTrackManager.HasRadioStation(); }

// 0x513430
void CAudioEngine::PreloadMissionAudio(int slot, int id) { m_scriptAudio.PreloadMissionAudio(slot, id); }

// 0x513440
char CAudioEngine::GetMissionAudioLoadingStatus(int slot) { return m_scriptAudio.GetMissionAudioLoadingStatus(slot); }

// 0x513450
void CAudioEngine::PlayLoadedMissionAudio(int slot) { m_scriptAudio.PlayLoadedMissionAudio(slot); }

// 0x513460
bool CAudioEngine::IsMissionAudioSampleFinished(int slot) { return m_scriptAudio.IsMissionAudioSampleFinished(slot); }

// 0x513470
int CAudioEngine::GetMissionAudioEvent(int i) { return m_scriptAudio.GetMissionAudioEvent((unsigned char)i); }

// 0x513480
void* CAudioEngine::GetMissionAudioPosition(int i) { return m_scriptAudio.GetMissionAudioPosition((unsigned char)i); }

// 0x513490
void CAudioEngine::ClearMissionAudio(int slot) { m_scriptAudio.ClearMissionAudio(slot); }

// 0x5134a0
void CAudioEngine::SetMissionAudioPosition(unsigned char slot, void* pos) { m_scriptAudio.SetMissionAudioPosition(slot, pos); }

// 0x5134b0
void CAudioEngine::AttachMissionAudioToPed(unsigned char slot, char* ped) { m_scriptAudio.AttachMissionAudioToPhysical(slot, ped); }

// 0x5134c0
void CAudioEngine::AttachMissionAudioToPhysical(unsigned char slot, char* obj) { m_scriptAudio.AttachMissionAudioToPhysical(slot, obj); }

// 0x5134d0
void CAudioEngine::AttachMissionAudioToObject(unsigned char slot, char* obj) { m_scriptAudio.AttachMissionAudioToPhysical(slot, obj); }

// 0x5134e0
void CAudioEngine::ReportMissionAudioEventAtPosition(int a, float* b) { m_scriptAudio.ReportMissionAudioEventAtPosition(a, b); }

// 0x5134f0
void CAudioEngine::ReportMissionAudioEventAtObject(int a, void* b) { m_scriptAudio.ReportMissionAudioEvent(a, b, 0.0f, 1.0f); }

// 0x513520
void CAudioEngine::ReportMissionAudioEventAtPed(unsigned short sfx, char* ped) { m_scriptAudio.ReportMissionAudioEvent(sfx, ped, 0.0f, 1.0f); }

// 0x513550
void CAudioEngine::ReportMissionAudioEventAtVehicle(int ev, void* entity) { m_scriptAudio.ReportMissionAudioEvent(ev, entity, 0.0f, 1.0f); }

// 0x513580
void CAudioEngine::ReportMissionAudioEventAtEntity(int event, CEntity* e, float a, float b) { m_scriptAudio.ReportMissionAudioEvent(event, e, a, b); }

// 0x5135b0
short CAudioEngine::SayPedless(int a, int b, int c, int d, float e, int f, char g, char h) {
    return m_pedlessSpeechAudio.AddSayEvent(a, b, c, d, e, f, g, h);
}

// 0x5135f0
void CAudioEngine::DisablePoliceScanner(int a0, int a1) { CAEPoliceScannerAudioEntity::DisableScanner(a0, a1); }

// 0x513610
void CAudioEngine::EnablePoliceScanner() { CAEPoliceScannerAudioEntity::EnableScanner(); }

// 0x513620
void CAudioEngine::StopPoliceScanner(int a0) { CAEPoliceScannerAudioEntity::StopScanner(a0); }

// front-end event 0x32, then the sound manager service
// 0x513640
void CAudioEngine::StartLoadingTune() {
    m_frontendAudio.AddAudioEvent(0x32, 0.0f, 1.0f);
    AESoundManager.Service();
}

// 0x513670
void CAudioEngine::PauseAllSounds() { AEAudioHardware.PauseAllSounds(); }

// 0x513680
void CAudioEngine::ResumeAllSounds() { AEAudioHardware.ResumeAllSounds(); }

// 0x513710
CAEScriptAudioEntity::CAEScriptAudioEntity() {
    field_110 = 0;
    field_84 = 0;
    field_80 = 0;
    field_88 = 1.0f;
    field_7e = 0;
    field_7c = 0;
    field_8c = 0;
}

// 0x5137d0 target: ??0CAEGlobalWeaponAudioEntity@@QAE@XZ

// 0x513890
CAudioEngine::CAudioEngine() {}

// the per-frame audio service: front-end events 0x1f (and 0x24 unless 0xc0fd3a / 0xc0fd39), the hardware,
// radio, cutscene and ambience services with the hardware's frame value, the entities, volumes
// 0x513970
void CAudioEngine::Service() {
    m_frontendAudio.AddAudioEvent(0x1f, 0.0f, 1.0f);
    if (!gUserPause && !gCodePause)
        m_frontendAudio.AddAudioEvent(0x24, 0.0f, 1.0f);
    int t = AEAudioHardware.GetTrackPlayTime();
    AEAudioHardware.GetChannelPlayTimes(field_4, 0);
    if (m_bPlayingMissionCompleteTrack && t == -4)
        m_bStoppingMissionCompleteTrack = 1;
    else if (m_bStoppingMissionCompleteTrack && t == -6) {
        m_bStoppingMissionCompleteTrack = 0;
        if (AERadioTrackManager.IsVehicleRadioActive())
            AERadioTrackManager.StartRadioWithSettings((char*)StaticGetPlayerVehicleAudioSettingsForRadio());
    }
    AECutsceneTrackManager.Service(t);
    AEAmbienceTrackManager.Service(t);
    AERadioTrackManager.Service(t);
    if (FindPlayerPed(0))
        m_globalWeaponAudio->Service();
    m_collisionAudio.Service();
    float v;
    if (!gUserPause && !gCodePause) {
        v = g_bd6f3d ? 0.0f : 1.0f;
    } else {
        AEAudioHardware.SetMusicFaderScalingFactor(1.0f);
        AEAudioHardware.SetEffectsFaderScalingFactor(1.0f);
        v = 1.0f;
    }
    AEAudioHardware.SetStreamFaderScalingFactor(v);
    m_scriptAudio.Service();
    CAEPedSpeechAudioEntity::Service();
    AESoundManager.Service();
    CAEPoliceScannerAudioEntity::Service();
}

// the music volume towards v by at most 0.005 per call (only up), then the sound manager service
// 0x513ae0
void CAudioEngine::ServiceLoadingTune(float v) {
    float cur = AEAudioHardware.GetEffectsFaderScalingFactor();
    if (cur < v) {
        float n = (float)(cur + 0.005);
        if (n < v)
            v = n;
    }
    AEAudioHardware.SetEffectsFaderScalingFactor(v);
    AESoundManager.Service();
}

// game audio start: event 0x33, one service, the collision entity, the global weapon entity, then the
// hardware serviced until the 12 fixed sound banks are loaded
// 0x513b50
void CAudioEngine::InitialisePostLoading() {
    m_frontendAudio.AddAudioEvent(0x33, 0.0f, 1.0f);
    AudioEngine.Service();
    m_collisionAudio.InitialisePostLoading();
    m_globalWeaponAudio = new CAEGlobalWeaponAudioEntity;
    m_globalWeaponAudio->Initialise();
    static const int banks[12][2] = {{0x27, 2}, {0x1b, 3}, {0x8a, 0x13}, {0, 0x29}, {0x3b, 0}, {0x34, 4},
                                     {0x8f, 5}, {0x33, 0x1f}, {0x69, 6}, {0x4a, 0x11}, {0x80, 0x20}, {0xd, 0x12}};
    for (;;) {
        int k;
        for (k = 0; k < 12; k++)
            if (!AEAudioHardware.IsSoundBankLoaded(banks[k][0], banks[k][1]))
                break;
        if (k == 12)
            return;
        AEAudioHardware.Service();
    }
}

// stops the front-end audio when a game starts: the radio (or the ambience / cutscene track) serviced
// until stopped, the entities reset
// 0x513cf0
void CAudioEngine::GenerateGameFilename() {
    AESoundManager.Service();
    if (AERadioTrackManager.IsRadioOn()) {
        AERadioTrackManager.StopRadio(0, 1);
        while (AERadioTrackManager.IsRadioOn()) {
            AERadioTrackManager.Service(AEAudioHardware.GetTrackPlayTime());
            AEAudioHardware.Service();
        }
    } else if (AEAmbienceTrackManager.IsAmbienceTrackActive()) {
        StopAmbienceTrack(1);
        AEAmbienceTrackManager.ResetAndInit_4e0f40();
    } else if (AECutsceneTrackManager.IsCutsceneTrackActive()) {
        AECutsceneTrackManager.StopCutsceneTrack();
        while (AECutsceneTrackManager.IsCutsceneTrackActive()) {
            AECutsceneTrackManager.Service(AEAudioHardware.GetTrackPlayTime());
            AEAudioHardware.Service();
        }
    }
    m_collisionAudio.Reset();
    AERadioTrackManager.Reset();
    AEAmbienceTrackManager.Reset();
    m_frontendAudio.AddAudioEvent(0x24, 0.0f, 1.0f);
    m_frontendAudio.AddAudioEvent(0x23, 0.0f, 1.0f);
    m_frontendAudio.Reset();
    m_scriptAudio.Reset();
    if (m_globalWeaponAudio)
        m_globalWeaponAudio->Reset();
    CAEWeatherAudioEntity::StaticReset();
    CAEPedSpeechAudioEntity::Reset();
    CAEPoliceScannerAudioEntity::Reset();
    AESoundManager.Reset();
    AESoundManager.Service();
    AESoundManager.PauseManually(1);
    m_nCurrentRadioStationId = 0xff;
    *(unsigned short*)&m_bPlayingMissionCompleteTrack = 0;
}

// 0x513ea0
void CAudioEngine::ResetSoundEffects() {
    AESoundManager.Service();
    m_collisionAudio.Reset();
    m_frontendAudio.AddAudioEvent(0x24, 0.0f, 1.0f);
    m_frontendAudio.AddAudioEvent(0x23, 0.0f, 1.0f);
    m_frontendAudio.Reset();
    m_scriptAudio.Reset();
    CAEWeatherAudioEntity::StaticReset();
    CAEPedSpeechAudioEntity::Reset();
    AESoundManager.Reset();
    AESoundManager.Service();
    AESoundManager.PauseManually(1);
}

// 0x513f40
void CAudioEngine::Shutdown() {
    if (AERadioTrackManager.IsRadioOn())
        AERadioTrackManager.StopRadio(0, 1);
    else if (AEAmbienceTrackManager.IsAmbienceTrackActive())
        StopAmbienceTrack(1);
    else if (AECutsceneTrackManager.IsCutsceneTrackActive())
        AECutsceneTrackManager.StopCutsceneTrack();

    m_collisionAudio.Reset();
    AERadioTrackManager.Reset();
    m_frontendAudio.AddAudioEvent(0x24, 0.0f, 1.0f);
    m_frontendAudio.AddAudioEvent(0x23, 0.0f, 1.0f);
    m_frontendAudio.Reset();
    m_scriptAudio.Reset();
    CAEWeatherAudioEntity::StaticReset();
    CAEPedSpeechAudioEntity::Reset();
    delete m_globalWeaponAudio;
    AESoundManager.Reset();
    AESoundManager.Terminate();
    AEAudioHardware.Terminate();
    delete[] gFrontendVolumes;
    gFrontendVolumes = 0;
    gUserTracks.Shutdown();
}

// Starts the menu radio preview when the cutscene track is inactive.
// 0x5140c0
void CAudioEngine::StartRadio_5140c0(unsigned char station, int mode) {
    if (!AECutsceneTrackManager.GetCutsceneTrackStatus())
        AERadioTrackManager.StartRadio(station, (char)mode, 0.0f, 0);
}

// 0x5140f0
void CAudioEngine::StartRadio(int a) {
    if (!AECutsceneTrackManager.GetCutsceneTrackStatus())
        AERadioTrackManager.StartRadioWithSettings((char*)a);
}

// 0x514110
void CAudioEngine::RetuneRadio(char v) {
    if (!AECutsceneTrackManager.GetCutsceneTrackStatus())
        AERadioTrackManager.RetuneRadio(v);
}

// with the radio on: keeps the station (+0x2), then feeds the stream's play time to the radio while
// it stays on; otherwise (unless 0x4e0ed0 → 0x5133b0(1)) the same for 0x91e68c; then (track, a) go to
// 0x4e6950 (a tail call in the original)
// 0x514130
void CAudioEngine::PreloadCutsceneTrack(int track, int a) {
    char* this_ = (char*)this;
    if (AERadioTrackManager.IsRadioOn()) {
        this_[2] = AERadioTrackManager.GetCurrentRadioStationID();
        AERadioTrackManager.StopRadio((char*)StaticGetPlayerVehicleAudioSettingsForRadio(), 1);
        ((CAEFrontendAudioEntity*)(this_ + 0xb4))->AddAudioEvent(0x23, 0.0f, 1.0f);
        while (AERadioTrackManager.IsRadioOn()) {
            AERadioTrackManager.Service(AEAudioHardware.GetTrackPlayTime());
            AEAudioHardware.Service();
        }
    } else {
        if (AEAmbienceTrackManager.IsAmbienceTrackActive()) {
            StopAmbienceTrack(1);
            AECutsceneTrackManager.PreloadCutsceneTrack(track, a);
            return;
        }
        if (AECutsceneTrackManager.IsCutsceneTrackActive())
            AECutsceneTrackManager.StopCutsceneTrack();
        while (AECutsceneTrackManager.IsCutsceneTrackActive()) {
            AECutsceneTrackManager.Service(AEAudioHardware.GetTrackPlayTime());
            AEAudioHardware.Service();
        }
    }
    AECutsceneTrackManager.PreloadCutsceneTrack(track, a);
}

// 0x514130 without the radio-off early out; then (track, 0) to 0x4e6af0
// 0x514250
void CAudioEngine::PreloadBeatTrack(int track) {
    char* this_ = (char*)this;
    if (AERadioTrackManager.IsRadioOn()) {
        this_[2] = AERadioTrackManager.GetCurrentRadioStationID();
        AERadioTrackManager.StopRadio((char*)StaticGetPlayerVehicleAudioSettingsForRadio(), 1);
        ((CAEFrontendAudioEntity*)(this_ + 0xb4))->AddAudioEvent(0x23, 0.0f, 1.0f);
        while (AERadioTrackManager.IsRadioOn()) {
            AERadioTrackManager.Service(AEAudioHardware.GetTrackPlayTime());
            AEAudioHardware.Service();
        }
    } else if (AEAmbienceTrackManager.IsAmbienceTrackActive())
        StopAmbienceTrack(1);
    else {
        if (AECutsceneTrackManager.IsCutsceneTrackActive())
            AECutsceneTrackManager.StopCutsceneTrack();
        while (AECutsceneTrackManager.IsCutsceneTrackActive()) {
            AECutsceneTrackManager.Service(AEAudioHardware.GetTrackPlayTime());
            AEAudioHardware.Service();
        }
    }
    AECutsceneTrackManager.PreloadBeatTrack(track, 0);
}

// The dynamic initializer of AudioEngine (0x93c998). The compiler initialised most of the object statically
// (its vtables are in the original's data) and only constructs the pedless speech entity and the door entity
// here, then registers the destructor. Hand-written: defining the global here would let the compiler
// generate it, but our exe takes the original's data.
// 0x89a800
void InitAudioEngine() {
    AudioEngine.m_pedlessSpeechAudio.CAEPedlessSpeechAudioEntity::CAEPedlessSpeechAudioEntity();
    AudioEngine.m_doorAudio.CAEDoorAudioEntity::CAEDoorAudioEntity();
    atexit(DestroyAudioEngine);
}

// atexit's function for AudioEngine
// 0x89d600
void DestroyAudioEngine() { AudioEngine.~CAudioEngine(); }

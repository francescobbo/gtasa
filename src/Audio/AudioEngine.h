#pragma once
#include "AEPedlessSpeechAudioEntity.h"
#include "AEFrontendAudioEntity.h"
#include "AEDoorAudioEntity.h"
#include "AEScriptAudioEntity.h"
#include "AECollisionAudioEntity.h"
struct CVector;
class CPed;
class CEntity;
class CObject;
class CVehicle;
class CPhysical;
class CAEGlobalWeaponAudioEntity;
struct tVehicleAudioSettings;
class CCutsceneObject;
// The audio engine, the object at 0x93c998 (gta-reversed's name; no RTTI). Methods: src/Audio/AudioEngine.cpp.
class CAudioEngine {
public:
    bool Initialise();                                       // 0x5d4b60
    ~CAudioEngine();                                         // 0x512cb0 (destroys the members)
    CAudioEngine();                                          // 0x513890 (constructs the members)
    char IsLoadingTuneActive();                              // 0x512dd0
    void ResetStatistics();                                  // 0x512de0 (gta-reversed name: the radio's statistics)
    void Restart();                                          // 0x512df0
    void SetMusicMasterVolume(char v);                       // 0x512e80
    void SetEffectsMasterVolume(char v);                     // 0x512eb0
    void SetMusicFaderScalingFactor(float v);                // 0x512ee0
    void SetEffectsFaderScalingFactor(float v);              // 0x512f00
    void SetNonStreamFaderScalingFactor(float v);            // 0x512f20 (0x4e3b00 of the audio hardware)
    void SetStreamFaderScalingFactor(float v);               // 0x512f40 (0x4e3b10 of the audio hardware)
    void DisableEffectsLoading();                            // 0x512f60
    void EnableEffectsLoading();                             // 0x512f70
    void ReportFrontendAudioEvent(int ev, float a, float b); // 0x512f80
    void ReportCollision(CEntity* a, CEntity* b, unsigned char surfA, unsigned char surfB, void* colPoint,
                         CVector* normal, float impulse, float volume, bool x, bool y); // 0x512fb0 a collision sound
    void ReportBulletHit(CEntity* e, unsigned char surface, CVector* pos, float angle); // 0x513000
    void ReportObjectDestruction(CObject* o);                                           // 0x513030 (an object breaking, 0x5b86b0)
    void ReportGlassCollisionEvent(int ev, CVector* pos);                               // 0x513040
    void ReportWaterSplash(CPed* p, float v, int a);                                    // 0x513060
    void ReportWaterSplashAtPosition(CVector pos, float vol);                           // 0x513090
    void ReportWeaponEvent(int ev, int a, CEntity* entity);                                 // 0x5130c0
    void ReportDoorMovement(CObject* o);                                                // 0x5130d0 (a swinging object, 0x5b9320)
    void StopRadio(tVehicleAudioSettings* settings, int b);                             // 0x5130f0
    void SetRadioAutoRetuneOnOff(char v);                                               // 0x513100
    void SetBassEnhanceOnOff(char v);                                                   // 0x513110
    void SetRadioBassSetting(int a0, float a1);                                         // 0x513120
    void InitialiseRadioStationID(int a);                                               // 0x513140 (radio 0x4f3810)
    bool IsRadioOn();                                                                   // 0x513150
    bool IsRadioRetuneInProgress();                                                     // 0x513170
    char HasRadioRetuneJustStarted();                                                   // 0x513160
    const char* RadioStationName(unsigned char station);                                // 0x513180
    void GetRadioStationNameKey(int a, char* key);                                      // 0x513190 (radio 0x4f3860)
    int* GetRadioStationListenTimes();                                                  // 0x5131a0
    void DisplayRadioStationName();                                                     // 0x5131b0
    char GetCurrentRadioStationID();                                                    // 0x5131c0 (current station)
    bool IsVehicleRadioActive();                                                        // 0x5131d0
    void PlayPreloadedCutsceneTrack();                                                  // 0x513210
    void StopCutsceneTrack(int);                                                        // 0x513220
    bool IsCutsceneTrackActive();                                                       // 0x5132f0 a thunk that loads its own ecx (0x91e68c)
    char GetCutsceneTrackStatus();                                                      // 0x513300
    char GetBeatTrackStatus();                                                          // 0x513310
    void PlayPreloadedBeatTrack(char a);                                                // 0x513320
    void StopBeatTrack();                                                               // 0x513340
    int* GetBeatInfo();                                                                 // 0x513350
    char IsBeatInfoPresent();                                                           // 0x513370
    void PauseBeatTrack(unsigned char a);                                               // 0x513390
    char IsAmbienceTrackActive();                                                       // 0x5133a0
    void StopAmbienceTrack(int a);                                                      // 0x5133b0
    bool DoesAmbienceTrackOverrideRadio();                                              // 0x513410
    bool IsAmbienceRadioActive();                                                       // 0x513420
    void PreloadMissionAudio(int slot, int id);                                         // 0x513430
    char GetMissionAudioLoadingStatus(int slot);                                        // 0x513440
    void PlayLoadedMissionAudio(int slot);                                              // 0x513450
    bool IsMissionAudioSampleFinished(int slot);                                        // 0x513460
    int GetMissionAudioEvent(int i);                                                    // 0x513470 (0x4f7980 on +0x2a0)
    void* GetMissionAudioPosition(int i);                                               // 0x513480 (0x4f7e70 on +0x2a0)
    void ClearMissionAudio(int slot);                                                   // 0x513490
    void SetMissionAudioPosition(unsigned char slot, void* pos);                        // 0x5134a0
    void AttachMissionAudioToPed(unsigned char slot, CPed* ped);                        // 0x5134b0
    void AttachMissionAudioToPhysical(unsigned char slot, CCutsceneObject* obj);                   // 0x5134c0
    void AttachMissionAudioToObject(unsigned char slot, CVehicle* obj);                     // 0x5134d0
    void ReportMissionAudioEventAtPosition(int sfx, float* pos);                        // 0x5134e0
    void ReportMissionAudioEventAtObject(int ev, CPhysical* entity);                         // 0x5134f0
    void ReportMissionAudioEventAtPed(unsigned short sfx, CPed* ped);                   // 0x513520
    void ReportMissionAudioEventAtVehicle(int ev, void* entity);                        // 0x513550
    void ReportMissionAudioEventAtEntity(int event, CEntity* e, float a, float b);      // 0x513580
    short SayPedless(int a, int b, CPed* c, int d, float e, int f, char g, char h);       // 0x5135b0 (+0x1e38's 0x4f12f0)
    void DisablePoliceScanner(int a0, int a1);                                          // 0x5135f0
    void EnablePoliceScanner();                                                         // 0x513610
    void StopPoliceScanner(int a0);                                                     // 0x513620
    void StartLoadingTune();                                                            // 0x513640
    void PauseAllSounds();                                                              // 0x513670
    void ResumeAllSounds();                                                             // 0x513680
    void Service();                                                                     // 0x513970
    void ServiceLoadingTune(float v);                                                   // 0x513ae0
    void InitialisePostLoading();                                                       // 0x513b50
    void GenerateGameFilename();                                                        // 0x513cf0
    void ResetSoundEffects();                                                           // 0x513ea0 stops everything (sounds, front-end events 0x24 / 0x23, mission slots, weather)
    void Shutdown();                                                                    // 0x513f40
    void StartRadio_5140c0(unsigned char station, int a);                               // 0x5140c0
    void StartRadio(tVehicleAudioSettings* settings);                                   // 0x5140f0
    void RetuneRadio(char v);                                                           // 0x514110
    void PreloadCutsceneTrack(int track, int a);                                        // 0x514130
    void PreloadBeatTrack(int track);                                                   // 0x514250

    // transitional: the old name, still used by src/Audio/unit_4e9ad7.cpp (being worked on elsewhere)

    // members (0x513890 constructs them, 0x512cb0 destroys them)
    unsigned char m_bPlayingMissionCompleteTrack;  // +0x0 (gta-reversed names; bytes: the original copies a char in)
    unsigned char m_bStoppingMissionCompleteTrack; // +0x1
    unsigned char m_nCurrentRadioStationId;        // +0x2 (-1 none)
    unsigned char m_nSavedRadioStationId;          // +0x3
    int m_nAudioHardwareHandle;                    // +0x4
    int field_8;                                   // +0x8 the beat info (gta-reversed: m_BeatInfo, 0xa4 bytes; GetBeatInfo fills it)
    char pad_c[0xa8 - 0xc];
    int field_a8; // +0xa8 beat info present (inside m_BeatInfo)
    char pad_ac[0x8];
    CAEFrontendAudioEntity m_frontendAudio;           // +0xb4
    CAEScriptAudioEntity m_scriptAudio;               // +0x2a0
    CAECollisionAudioEntity m_collisionAudio;         // +0x4bc
    CAEGlobalWeaponAudioEntity* m_globalWeaponAudio;  // +0x1e34
    CAEPedlessSpeechAudioEntity m_pedlessSpeechAudio; // +0x1e38
    CAEDoorAudioEntity m_doorAudio;                   // +0x1f50
};
typedef char CAudioEngine_size_check[sizeof(CAudioEngine) == 0x1fd8 || sizeof(void*) != 4 ? 1 : -1];
extern CAudioEngine AudioEngine; // 0x93c998

extern char* gFrontendVolumes; // 0xc5d0fc, EVENTVOL.DAT bytes owned by engine Initialise/Shutdown

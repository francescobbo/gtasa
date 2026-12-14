#pragma once
#include "AESound.h"
#include "AEAudioEntity.h"
#include "AEDoorAudioEntity.h"
#include "AEExplosionAudioEntity.h"

class CPhysical;

// Mission slots: position, attached entity, managed sound, event, bank and sound IDs.
struct CAEMissionAudioSlot {
    CVector m_Position; // +0x0
    CEntity* m_Entity;  // +0xc (read as an entity: matrix at +0x14, position at +0x4 / matrix +0x30)
    CAESound* m_Sound;  // +0x10
    int m_Event;        // +0x14
    int m_Bank;         // +0x18
    int m_SoundId;      // +0x1c
};

// the script (mission) audio entity: the audio engine's +0x2a0
class CAEScriptAudioEntity : public CAEAudioEntity { // vtable 0x8ad81c
public:
    void InitialiseMissionAudioSlots(); // 0x5d49b0

    CAEScriptAudioEntity();                                               // 0x513710
    ~CAEScriptAudioEntity() {}                                            // inline; out-of-line copy 0x512b80 (AudioEngine.cpp)
    virtual void UpdateParameters(CAESound* sound, short playPos);        // 0x4f8340
    int GetMissionAudioEvent(unsigned char slot);                         // 0x4f7980 (a mission audio slot's state)
    void SetMissionAudioPosition(unsigned char slot, void* pos);           // 0x4f7a20 (the slot's position)
    void* GetMissionAudioPosition(unsigned char slot);                    // 0x4f7e70
    void ReportMissionAudioEvent(int ev, CEntity* entity, float a, float b); // 0x4fa510
    // mission audio slots (4 x 0x20 at +0x90: position, +0xc the entity, +0x10 the playing sound, +0x14 the
    // id, +0x18 bank, +0x1c sound; bank slots 0x1a..) and the scripted sound events (AERadioTrackManager.cpp)
    char GetMissionAudioLoadingStatus(int slot);                         // 0x4f78b0
    bool IsMissionAudioSampleFinished(int slot);                         // 0x4f7930
    void ClearMissionAudio(int slot);                                    // 0x4f79a0
    void AttachMissionAudioToPhysical(unsigned char slot, CPhysical* entity); // 0x4f7a60
    void Reset();                                                        // 0x4f7ab0
    void PreloadMissionAudio(int slot, int id);                          // 0x4f7b50
    void PlayLoadedMissionAudio(int slot);                               // 0x4f7c30
    void Func_4f7f30(int bank, int sfx, int a2, unsigned short event, float* pos, CEntity* entity,
                     float a6, float a7, int a8, float a9);                                             // 0x4f7f30
    void PlayMissionBankSound(int ev, float* pos, CEntity* a2, int a3, int a4, int a5, float a6, float a7, float a8); // 0x4f80c0 (gta-reversed, by behaviour)
    void Service();                                                                                     // 0x4f82c0
    void ProcessMissionAudioEvent(int ev, float* pos, CEntity* entity, float vol, float speed);            // 0x4f86d0 a scripted sound event
    void ReportMissionAudioEventAtPosition(int ev, float* pos);                                         // 0x4fa4e0
    char m_bMiniGameOneShotTriggered;                                                                                      // +0x7c (UpdateParameters flag; Reset clears +0x7c/+0x7d together); name: Android CAEScriptAudioEntity::m_bMiniGameOneShotTriggered
    char m_bInACrane;                                                                                      // +0x7d the event 0x3fb loop is on; name: Android CAEScriptAudioEntity::m_bInACrane
    char m_nMeshGateTriggerCount;                                                                                    // +0x7e; name: Android CAEScriptAudioEntity::m_nMeshGateTriggerCount (toggled 0/1)
    unsigned int m_LastMiniGameLoopTriggerTimeMs;                       // +0x80 (gta-reversed, by use); gTimeMs (unsigned) is stored here
    float m_fCraneVolume;                              // +0x84 (volume of the crane sound; AEScriptAudioEntity.cpp); name: Android CAEScriptAudioEntity::m_fCraneVolume
    float m_CraneFrequencyScaling;                              // +0x88 (gta-reversed, by use)
    float m_fMissionSoundEnvelopePhase;                              // +0x8c (a float: the crane / mode value the script sounds set); name: Android CAEScriptAudioEntity::m_fMissionSoundEnvelopePhase (1 fade in, 2 fade out)
    CAEMissionAudioSlot m_aMissionAudioSlots[4]; // +0x90
    void* m_Crane;                             // +0x110 (gta-reversed, by use)
    CAEDoorAudioEntity m_door;                   // +0x114
    CAEExplosionAudioEntity m_explosion;         // +0x19c
};
typedef char CAEScriptAudioEntity_size_check[sizeof(CAEScriptAudioEntity) == 0x21c || sizeof(void*) != 4 ? 1 : -1];
typedef char CAEMissionAudioSlot_size_check[sizeof(CAEMissionAudioSlot) == 0x20 || sizeof(void*) != 4 ? 1 : -1];

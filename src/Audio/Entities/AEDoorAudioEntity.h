#pragma once
#include "AESound.h"
#include "AEAudioEntity.h"

// door sounds (inside CAEScriptAudioEntity +0x114 and the audio engine +0x1f50)
class CAEDoorAudioEntity : public CAEAudioEntity { // vtable 0x8a3178
public:
    CAEDoorAudioEntity() {
        m_nTime = 0;
        m_nMovingDoorTime = 0;
        field_84 = 0;
    } // inlined in 0x513710 / 0x513890
    virtual void UpdateParameters(CAESound* sound, short playPos);             // 0x4e7520 (the opening sounds 0x9f / 0xa1)
    void Reset();                                                              // 0x4e7150
    CAEDoorAudioEntity* Func_449f10();                                         // 0x449f10 an out-of-line copy of the constructor (returns this)
    void Func_4e7170(short sfx, int ev, CVector* pos, float vol, float speed); // 0x4e7170 (bank 0x33 slot 0x1f)
    void AddAudioEvent_4e7310(int ev, CVector* pos, float vol, float speed);   // 0x4e7310 (events 0x9f..0xa2)
    void AddAudioEvent(int ev, CEntity* e);                                    // 0x4e74a0 (event 0xa3, every 4 s at most)
    int m_nTime;                                                               // +0x7c time of the last door sound
    int m_nMovingDoorTime;                                                     // +0x80 time of the last 0xa3 sound
    float field_84;                                                            // +0x84
};
typedef char CAEDoorAudioEntity_size_check[sizeof(CAEDoorAudioEntity) == 0x88 || sizeof(void*) != 4 ? 1 : -1];

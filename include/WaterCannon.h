#pragma once
#include "AEWaterCannonAudioEntity.h"
#include <stddef.h>
#include "Vector.h"
class CAutomobile;
// CWaterCannon: one of the three water cannons at 0xd0c498 (0x3cc bytes each). Name from gta-reversed
// (CWaterCannon, 3 of them, 0x3cc bytes) and from the audio entity it holds (CAEWaterCannonAudioEntity, RTTI)
// at +0x32c. Layout by offset: +0x0 a user (0 = free), +0x4 the count of live points (short), +0x8 a time
// (ms); then the point arrays and the per-point flags at +0x30c (32 bytes); only what matched code proves.
class CWaterCannon {
public:
    CWaterCannon();  // 0x75af00 (the audio entity's constructor inlined: vtable, the base's m_Sound, m_bInitialised cleared)
    ~CWaterCannon(); // 0x75af20 (the audio entity's destructor)
    void Func_75af80();                            // 0x75af80 resets the state, inits the audio entity
    void Update_NewInput(const CVector* a, const CVector* b);  // 0x75b030 (gta-reversed, by behaviour)
    void Func_75b290();                            // 0x75b290
    void Func_75ba00();                            // 0x75ba00
    void Func_75c770(int frame);                   // 0x75c770 one record's particle step (ret 4; no caller)
    CAutomobile* m_nId;       // +0x0 the automobile that uses the record (by use: Func_75b160 stores its CAutomobile* id here, 0 = free)
    short m_nSectionsCount;   // +0x4 gta-reversed name (gta-reversed has int32; this code reads and writes a short)
    char pad_6[0x2];          // +0x6
    int m_nCreationTime;      // +0x8 gta-reversed name (by use: Func_75af80 stores gTimeMs)
    CVector m_sectionPoint[32];     // +0xc the 32 points (gta-reversed names; positions)
    CVector m_sectionMoveSpeed[32]; // +0x18c their velocities, up to +0x30c
    bool aPointsUsed[32];       // +0x30c per-point flags (0x75b030 sets entry n); name: Android CWaterCannon::aPointsUsed
    CAEWaterCannonAudioEntity m_audio; // +0x32c, ends at the 0x3cc record stride
};
typedef char CWaterCannon_size_check[sizeof(CWaterCannon) == 0x3cc || sizeof(void*) != 4 ? 1 : -1];
typedef char CWaterCannon_audio_offset_check[offsetof(CWaterCannon, m_audio) == 0x32c || sizeof(void*) != 4 ? 1 : -1];

#pragma once
// CAECollision: shared class of the units' copies CAECollision_4e6, CAECollision_513 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CAECollision {
public:
};

#include "AEAudioEntity.h"
class CObject;
// the collision audio entity (RTTI CAECollisionAudioEntity, vtable 0x8ad834; the audio engine's +0x4bc,
// ctor inlined in 0x513890). The one-shot sounds are built in the base's sound at +0x8.
// src/unit_4e4c3b.cpp keeps the older placeholder CAECollision_4e6 for the same object.
class CAECollisionAudioEntity : public CAEAudioEntity {
public:
    void ReportGlassCollisionEvent(int ev, CVector* pos, int time);   // 0x4e47b0 (events 0x7b..0x80)
    void ReportWaterSplashAtPosition(CVector pos, float vol);           // 0x4e48e0 (bank 0x27 slot 2: sfx 0x43, then 0x42)
    void Reset();                                 // 0x4e4a90 (0x513ea0: stop)
    void ReportObjectDestruction(CObject* o);                       // 0x4e52f0 (ret 4; 0x513030 passes an object on) a hit entity's surface sound
    void ReportWaterSplash(CEntity* e, float vol, char force); // 0x4e5600 (e: reads its +0x4c) bank 0x27 hit sounds (vol -100: from the move speed)
    void Func_4e6030(unsigned char surface, CVector* pos, float angle); // 0x4e6030 a random sfx of the surface (bank slot 3)
    void ReportBulletHit(CEntity* e, unsigned char surface, CVector* pos, float angle); // 0x4e6660 (ret 0x10) vehicles by subtype
    void Service(); // 0x4e4a20  (from AEAudioHardware.cpp)
    void ReportCollision(CEntity* a, CEntity* b, unsigned char c, unsigned char d, void* e, void* f, float g, float h, bool i, bool j); // 0x4e6280
    void InitialisePostLoading(); // 0x4e4790
    char pad_7c[0x202 - 0x7c];
    short m_LastBulletHitSoundID;                                    // +0x202 the last sfx of 0x4e6030
};
float Func_4e4cd0(unsigned char surfaceClass); // 0x4e4cd0 sqrt(hardness / 100) * 20 (the 0x91da20 table)

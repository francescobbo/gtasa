#pragma once
#include "AEAudioEntity.h"
// CAECollision: shared class of the units' copies CAECollision_4e6, CAECollision_513 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CAECollision {
public:
};

class CObject;
// Pool layout corroborated by the reference project and v3.0's +0x208/0x14-stride accesses.
enum eCollisionSoundStatus {
    COLLISION_SOUND_INACTIVE,
    COLLISION_SOUND_ONE_SHOT,
    COLLISION_SOUND_LOOPING
};

struct tCollisionSound {
    enum { UNUSED_SURFACE = 0xc3 };
    CEntity* EntityA;        // +0x0
    CEntity* EntityB;        // +0x4
    CAESound* Sound;         // +0x8
    unsigned LoopStopTimeMs; // +0xc
    unsigned char Status;    // +0x10 (eCollisionSoundStatus)
    unsigned char SurfaceA;  // +0x11
    unsigned char SurfaceB;  // +0x12
    char pad_13;
};
typedef char tCollisionSound_size_check[sizeof(tCollisionSound) == 0x14 || sizeof(void*) != 4 ? 1 : -1];

// the collision audio entity (RTTI CAECollisionAudioEntity, vtable 0x8ad834; the audio engine's +0x4bc,
// ctor inlined in 0x513890). The one-shot sounds are built in the base's sound at +0x8.
class CAECollisionAudioEntity : public CAEAudioEntity {
public:
    virtual void UpdateParameters(CAESound* sound, short playPos);                                                     // 0x4e4ae0
    __declspec(noinline) unsigned short GetRandomCollisionSound(unsigned char kind);                                   // 0x4e51d0
    void SetLastCollisionSound(unsigned char kind, short sound);                                                       // 0x4e5230
    void PlayOneShotCollisionSound(CEntity*, CEntity*, unsigned char, unsigned char, float, void*);                    // 0x4e5940
    char GetCollisionSoundStatus(CEntity*, CEntity*, unsigned char, unsigned char, int*);                              // 0x4e50a0
    void UpdateLoopingCollisionSound(CAESound*, CEntity*, CEntity*, unsigned char, unsigned char, float, void*, bool); // 0x4e4d10
    void PlayLoopingCollisionSound(CEntity*, CEntity*, unsigned char, unsigned char, float, void*, bool);              // 0x4e5c00
    void AddCollisionSound(CEntity*, CEntity*, unsigned char, unsigned char, CAESound*, int);                          // 0x4e5250

    void ReportGlassCollisionEvent(int ev, CVector* pos, int time);                                                                     // 0x4e47b0 (events 0x7b..0x80)
    void ReportWaterSplashAtPosition(CVector pos, float vol);                                                                           // 0x4e48e0 (bank 0x27 slot 2: sfx 0x43, then 0x42)
    void Reset();                                                                                                                       // 0x4e4a90 (0x513ea0: stop)
    void ReportObjectDestruction(CObject* o);                                                                                           // 0x4e52f0 (ret 4; 0x513030 passes an object on) a hit entity's surface sound
    void ReportWaterSplash(CEntity* e, float vol, char force);                                                                          // 0x4e5600 (e: reads its +0x4c) bank 0x27 hit sounds (vol -100: from the move speed)
    void PlayBulletHitSound(unsigned char surface, CVector* pos, float angle);                                                          // 0x4e6030 a random sfx of the surface (bank slot 3)
    void ReportBulletHit(CEntity* e, unsigned char surface, CVector* pos, float angle);                                                 // 0x4e6660 (ret 0x10) vehicles by subtype
    void Service();                                                                                                                     // 0x4e4a20  (from AEAudioHardware.cpp)
    void ReportCollision(CEntity* a, CEntity* b, unsigned char c, unsigned char d, void* e, CVector* f, float g, float h, bool i, bool j); // 0x4e6280
    void Initialise();                                                                                                                  // 0x5d4ad0
    void InitialisePostLoading();                                                                                                       // 0x4e4790
    short m_aLastCollisionSoundIds[195];                                                                                                // +0x7c

    short m_LastBulletHitSoundID;              // +0x202 the last sfx of 0x4e6030
    int m_NumActiveCollisionSounds;            // +0x204
    tCollisionSound m_CollisionSoundList[300]; // +0x208
};
typedef char CAECollisionAudioEntity_size_check[sizeof(CAECollisionAudioEntity) == 0x1978 || sizeof(void*) != 4 ? 1 : -1];
float GetCollisionSurfaceVolume(unsigned char surfaceClass); // 0x4e4cd0 log10(hardness / 100) * 20 (the 0x91da20 table)

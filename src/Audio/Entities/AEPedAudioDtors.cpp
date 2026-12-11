#include "AEPedWeaponAudioEntity.h"
#include "AEPedAudioEntity.h"
// Boundary: class proof, both functions are destructors of audio classes declared in their per-class headers
// (CAEPedAudioEntity, CAEPedWeaponAudioEntity; RTTI rows in build/classes.tsv). They sit in their own
// address run between the gang data (src/Entity/Ped/GangInfo.cpp) and the CPed unit, so they are kept in one file of
// their own, not merged into AEPedAudioEntity.cpp (another owner's file).

// the destructor (vtable, the twin loop at +0xa8, then the base's)
// 0x5fa920
CAEPedAudioEntity::~CAEPedAudioEntity() {}

// 0x5fa9e0
CAEPedWeaponAudioEntity::~CAEPedWeaponAudioEntity() {}

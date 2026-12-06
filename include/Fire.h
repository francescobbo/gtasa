#pragma once
#include "Vector.h"
struct RwMatrix;
// CFire: shared class of the units' copies CFire_71c, CFire_738 and the former placeholders of the fire manager and the ped (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is a copy's size check.
// The 0x28-byte fire record of the fire manager's array (FireMgr.h).
class CFire {
public:
    CFire();                                 // 0x549a70 (the same stores as Func_548b00)
    ~CFire();                                // 0x548b60 (empty; defined out of line in unit_5483f0.cpp)
    void ProcessFire();                      // 0x54a290 per-frame update of an active record (flags bit 0) (gta-reversed, by behaviour)
    void Func_549220();                      // 0x549220 puts it out: inactive, its fx stopped, unlinked from its entity
    void Func_548b00();                      // 0x548b00 Initialise (gta-reversed CFire::Initialise: defaults, fx system cleared)
    void Draft_5491a0(void* pos, RwMatrix* mat); // 0x5491a0 CreateFxSysForStrength: "fire"/"fire_med"/"fire_large" by +0x1c
    unsigned char field_0;                   // +0x0 flag bits (gta-reversed: active/script/noise/extinguished/firstgen); bits 2, 4 set by the ctor; 0, 1, 3 cleared
    char pad_1;
    unsigned short field_2;  // +0x2 script reference index (gta-reversed m_ScriptReferenceIndex); the ctor stores 1
    CVector pos;             // +0x4 position (gta-reversed m_Position, paired by offset)
    class CEntity* field_10; // +0x10 entity on fire (gta-reversed m_EntityOnFire)
    class CEntity* m_EntityStartedFire; // +0x14 its creator (0x65c3c0 reports the damage to it) (gta-reversed, by use)
    int field_18;            // +0x18 time to burn (gta-reversed m_TimeToBurn)
    float field_1c;          // +0x1c strength (gta-reversed m_Strength); the ctor stores 1.0
    unsigned char field_20;  // +0x20 generations allowed (gta-reversed m_NumGenerationsAllowed); the ctor stores 0x64
    unsigned char field_21;  // +0x21 removal distance (gta-reversed m_RemovalDist); the ctor stores 0x3c
    char pad_22[2];
    class CFxSystem* field_24; // +0x24 fx system (gta-reversed m_FxSystem)
};
typedef char CFire_size_check[sizeof(CFire) == 0x28 || sizeof(void*) != 4 ? 1 : -1]; // the 0x28-byte records of the 0x3c array

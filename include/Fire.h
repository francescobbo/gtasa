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
    ~CFire();                                // 0x548b60 (empty; defined out of line in Pad.cpp)
    void ProcessFire();                      // 0x54a290 per-frame update of an active record (flags bit 0)
    void Extinguish();                      // 0x549220 inactive, fx stopped, unlinked from its entity
    void Func_548b00();                      // 0x548b00 Initialise (defaults, fx system cleared)
    void CreateFxSysForStrength(void* pos, RwMatrix* mat); // 0x5491a0
    unsigned char m_flags;                   // +0x0 flag bits (active/script/noise/extinguished/firstgen); bits 2, 4 set by the ctor; 0, 1, 3 cleared; bit fields m_bActive, m_bCreatedByScript, m_bMakesNoise, m_bBeingExtinguished, m_bFirstGeneration
    char pad_1;
    unsigned short ScriptReferenceIndex;  // +0x2 script reference index; the ctor stores 1;
    CVector pos;             // +0x4 position (paired by offset)
    class CEntity* m_pEntityOnFire; // +0x10 entity on fire;
    class CEntity* m_EntityStartedFire; // +0x14 its creator (0x65c3c0 reports the damage to it)
    int m_nTimeToBurn;            // +0x18 time to burn;
    float m_Strength;          // +0x1c strength; the ctor stores 1.0;
    unsigned char m_nNumGenerationsAllowed;  // +0x20 generations allowed; the ctor stores 0x64;
    unsigned char m_RemovalDist;  // +0x21 removal distance; the ctor stores 0x3c;
    char pad_22[2];
    class CFxSystem* m_fxSysPtr; // +0x24 fx system;
};
typedef char CFire_size_check[sizeof(CFire) == 0x28 || sizeof(void*) != 4 ? 1 : -1]; // the 0x28-byte records of the 0x3c array

// declared for the units that call them (tools/declhome.py --move)
extern unsigned char gFireGrid[1024]; // 0xbfee48
extern char gDoingCarCollisions; // 0xc100bb
float Func_548aa0(float f); // 0x548aa0 (rounds up)
char StartFireAt(CVector pos, int gen, int a, char script, float strength);                                              // 0x54a170
void UpdateFireGridCell();                             // 0x549960

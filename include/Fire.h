#pragma once
// CFire: shared class of the units' copies CFire_71c, CFire_738 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CFire {
public:
    void Func_549220();                      // 0x549220  (from Vehicle.cpp)
    void Func_548b00();                      // 0x548b00 Initialise (gta-reversed CFire::Initialise: defaults, fx system cleared)
    void Draft_5491a0(void* pos, void* mat); // 0x5491a0 CreateFxSysForStrength: "fire"/"fire_med"/"fire_large" by +0x1c
    unsigned char field_0;                   // +0x0 flag bits (gta-reversed: active/script/noise/extinguished/firstgen)
    char pad_1;
    short field_2;           // +0x2 script reference index (gta-reversed m_ScriptReferenceIndex)
    float field_4;           // +0x4 position x (gta-reversed m_Position, paired by offset)
    float field_8;           // +0x8 y
    float field_c;           // +0xc z
    class CEntity* field_10; // +0x10 entity on fire (gta-reversed m_EntityOnFire)
    class CEntity* field_14; // +0x14 its creator (0x65c3c0 reports the damage to it)
    int field_18;            // +0x18 time to burn (gta-reversed m_TimeToBurn)
    float field_1c;          // +0x1c strength (gta-reversed m_Strength)
    unsigned char field_20;  // +0x20 generations allowed (gta-reversed m_NumGenerationsAllowed)
    unsigned char field_21;  // +0x21 removal distance (gta-reversed m_RemovalDist)
    char pad_22[2];
    int field_24; // +0x24 fx system (gta-reversed m_FxSystem)
};
typedef char CFire_size_check[sizeof(CFire) == 0x28 || sizeof(void*) != 4 ? 1 : -1]; // the 0x28-byte records of the 0x3c array

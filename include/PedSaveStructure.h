#pragma once
#include "Weapon.h"
class CPed;
// A ped as saved (0x18c bytes; CPed save / load 0x5f1450 / 0x5f0350). Name from gta-reversed CPedSaveStructure (same size, same Construct/Extract pair by behaviour).
class CPedSaveStructure {
public:
    CPedSaveStructure() {}
    ~CPedSaveStructure();      // 0x5ee390 (the weapons' dtors)
    void Construct(CPed* ped); // 0x5f00b0 from the ped
    void Extract(CPed* ped);   // 0x5f0190 into the ped
    float m_pos[3];            // +0x0
    float field_c;             // +0xc ped +0x540
    float field_10;            // +0x10 ped +0x548
    CWeapon m_weapons[13];     // +0x14
    char field_180;            // +0x180 ped +0x484 (created by)
    char field_181;            // +0x181 ped +0x718 (current weapon slot)
    unsigned char field_182;   // +0x182 ped area (+0x2f)
    char pad_183;
    int field_184;  // +0x184 entry exit pool index of ped +0x78c, or -1
    char field_188; // +0x188 ped +0x72d
    char field_189; // +0x189 ped +0x72e
    char pad_18a[2];
};
typedef char CPedSaveStructure_size_check[sizeof(CPedSaveStructure) == 0x18c || sizeof(void*) != 4 ? 1 : -1];

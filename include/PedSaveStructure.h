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
    float m_Health;             // +0xc ped +0x540 (gta-reversed, by use)
    float m_Armour;            // +0x10 ped +0x548 (gta-reversed, by use)
    CWeapon m_weapons[13];     // +0x14
    char m_CreatedBy;            // +0x180 ped +0x484 (created by) (gta-reversed, by use)
    char m_ActiveWeaponSlot;            // +0x181 ped +0x718 (current weapon slot) (gta-reversed, by use)
    unsigned char m_AreaCode;   // +0x182 ped area (+0x2f) (gta-reversed, by use)
    char pad_183;
    int m_EnexIndex;  // +0x184 entry exit pool index of ped +0x78c, or -1 (gta-reversed, by use)
    char m_FightingStyle; // +0x188 ped +0x72d (gta-reversed, by use)
    char m_AllowedAttackMoves; // +0x189 ped +0x72e (gta-reversed, by use)
    char pad_18a[2];
};
typedef char CPedSaveStructure_size_check[sizeof(CPedSaveStructure) == 0x18c || sizeof(void*) != 4 ? 1 : -1];

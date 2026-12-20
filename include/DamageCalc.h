#pragma once
class CEntity;
class CPed;
// What the damage calculator (0x4bdb30) writes for the ped: 0xc bytes, inside CEventDamage at +0x38.
struct CDamageResponse {
    float field_0; // +0x0 health lost
    float field_4; // +0x4 armour lost
    char field_8;  // +0x8 set when the health is gone
    char field_9;  // +0x9 0x4b4e20's verdict (killed outright)
    char field_a;  // +0xa set: the calculation was already done
    char field_b;  // +0xb
};
typedef char CDamageResponse_size_check[sizeof(CDamageResponse) == 0xc || sizeof(void*) != 4 ? 1 : -1];
// CDamageCalc: shared class of the units' copies CDamageCalc_620, CDamageCalc_6b26 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CDamageCalc {
public:
    static float ms_fStealthKillDamage; // 0x9158a8 (name: Android CPedDamageResponseCalculator::ms_fStealthKillDamage)
    CDamageCalc(CEntity* by, float dmg, int weapon, int piece, bool b); // 0x4b4bf0 (0x14 bytes on the stack in 0x4c3110)
    ~CDamageCalc();                                                     // 0x4b4c20
    void ComputeDamageResponse(CEntity* target, CDamageResponse* resp, bool b);   // 0x4bdb30 fills a CEventDamage's response
    void AccountForPedDamageStats(CPed* ped, CDamageResponse* resp);                 // 0x4b4c30 scales the damage by the ped stats / friendly fire
    void AccountForPedArmour(CPed* ped, CDamageResponse* resp);                 // 0x4b4d60 takes the damage off the armour first
    bool ComputeWillForceDeath(CPed* ped, CDamageResponse* resp);                 // 0x4b4e20 whether the hit kills outright
    bool IsBleedingWeapon(CPed* ped);                                        // 0x4b5030
    void ComputeWillKillPed(CPed* ped, CDamageResponse* resp, bool speech);    // 0x4bada0 takes the damage off the health
    CEntity* field_0;                                                   // +0x0
    float field_4;                                                      // +0x4
    int field_8;                                                        // +0x8
    int field_c;                                                        // +0xc
    bool field_10;                                                      // +0x10
};

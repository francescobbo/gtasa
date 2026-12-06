#pragma once
#include "Vector.h"
class CVehicle;
// Weapons (names ours unless noted). Fields only as far as matched code proves them.
class CPed;
class CEntity;
struct CVector;

// weapon info record: 80 of 0x70 at 0xd164e8 (GetWeaponInfo_7771e0)
struct CWeaponInfo {
    CWeaponInfo();  // 0x7771b0 empty
    ~CWeaponInfo(); // 0x7771c0 empty
    int fireType; // +0x0 (from TaskSimplePlayerOnFoot.cpp)
    float m_fTargetRange;                        // +0x4 (gta-reversed name, by use: squared against the distance, as in CTaskComplexKillPedOnFootArmed)
    float range;                                 // +0x8 (squared against the target distance, 0x6456d0)
    int model;                                   // +0xc  (-1: none)
    int model2;                                  // +0x10 (-1: none)
    int slot;                                    // +0x14 the ped weapon slot (CPed::m_weapons)
    unsigned flags;                              // +0x18
    int animGroup;                               // +0x1c
    float Func_625970(bool duck);                // 0x625970 duck ? +0x4c : +0x40
    float Func_6259a0(bool duck);                // 0x6259a0 duck ? +0x50 : +0x44 (CWeaponInfoView_625970 in unit_640540.cpp calls it on a weapon info)
    int GetCrouchReloadAnimationID();                           // 0x6b2350 anim 0xe3 when flags 0x1000 and 0x2000 are set, else 0 (gta-reversed, by behaviour)
    unsigned short Func_76d590(unsigned char a); // 0x76d590 reload sound time 1 (ms)  (from unit_768cb0.cpp)
    unsigned short Func_76d5c0(unsigned char a); // 0x76d5c0 reload sound time 2  (from unit_768cb0.cpp)
    void Func_76d5f0(char v);                    // 0x76d5f0 bit 4 of the byte at +0x25 (byte 1 of m_vecFireOffset.x) set from v (no caller)
    int GetWeaponReloadTime();                           // 0x777310 reload time  (from unit_768cb0.cpp) (gta-reversed, by behaviour)
    float Func_619750(bool duck);                // 0x619750 the aim offset record's (+0x6c, 0xd162e8) x: +0x8 ducking, else +0x0
    float Func_619790(bool duck);                // 0x619790 the same for +0xc / +0x4
    float Func_63b980(char duck);                // 0x63b980 duck ? +0x54 : +0x48 (char argument, as the original)
    void Func_63ba50(short a0);                  // 0x63ba50 (+0x34, from unit_63b931.cpp)
    void Func_63baa0(char a0);                   // 0x63baa0 (+0x3a)
    void Func_63bae0(char a0);                   // 0x63bae0 (+0x30)
    void Func_63bb00(char a0);                   // 0x63bb00 (+0x33)
    short clipSize;                              // +0x20
    short m_nDamage;             // +0x22 damage per hit (gta-reversed m_nDamage; read as a short by unit_768cb0)
    CVector m_vecFireOffset;     // +0x24 offset from the weapon origin to the projectile start (gta-reversed m_vecFireOffset; read by TaskSimpleThrowProjectile)
    char field_30; // +0x30 (0x63bae0, setter; the readers are not in the exe)
    char pad_31[0x2];
    char field_33;  // +0x33 (0x63bb00)
    short field_34; // +0x34 (0x63ba50)
    char pad_36[0x4];
    char field_3a; // +0x3a (0x63baa0)
    char pad_3b[0x1];
    float field_3c; // +0x3c (read by 0x63df70 as a speed factor; gta-reversed names it m_fMoveSpeed, not checked here)
    float m_fAnimLoopStart; // +0x40 (gta-reversed, by use: 0x625970 duck ? +0x4c : +0x40)
    float m_fAnimLoopEnd;   // +0x44 (gta-reversed, by use: 0x6259a0 duck ? +0x50 : +0x44)
    float field_48; // +0x48 (duck ? +0x54 : +0x48, 0x63b980)
    float m_fAnimLoop2Start; // +0x4c (gta-reversed, by use: 0x625970 duck case)
    float m_fAnimLoop2End;   // +0x50 (gta-reversed, by use: 0x6259a0 duck case)
    float field_54; // +0x54
    float field_58; // +0x58 (written by 0x5dbd50 from weapon.dat: breakout time * 1/30)
    float field_5c; // +0x5c (written by 0x5dbd50)
    float field_60; // +0x60 (written by 0x5dbd50)
    float field_64; // +0x64 (written by 0x5dbd50)
    float field_68; // +0x68 (written by 0x5dbd50)
    short m_nAimOffsetIndex; // +0x6c the aim offset record (0x18 bytes at 0xd162e8) (gta-reversed, by use)
    char field_6e;  // +0x6e the melee combo (4: the ped's own, CPed +0x72d; see 0x643cd0)
    char pad_6f;
};
typedef char CWeaponInfo_size_check[sizeof(CWeaponInfo) == 0x70 || sizeof(void*) != 4 ? 1 : -1];
extern CWeaponInfo gWeaponInfos[80]; // 0xd164e8 (CWeaponInfo::aWeaponInfo in gta-reversed)
// skill 0..3 picks record type + 25 / type / type + 36 / type + 47
CWeaponInfo* GetWeaponInfo_7771e0(int type, char skill); // 0x7771e0

// a ped's weapon slot (CPed +0x5a0, 13 of them)
class CWeapon {
public:
    CWeapon();                                                                                                           // 0x444ba0 (fx fields cleared)
    ~CWeapon();                                                                                                          // 0x443df0 out of line, empty
    void Func_443dc0(CWeapon* p0);                                                                                       // 0x443dc0 copies type..field_10 (the five dwords before field_14)
    CWeapon* Func_444b70(CWeapon* p0);                                                                                   // 0x444b70 the same, returns this
    void Func_443e00(char a0);                                                                                           // 0x443e00 field_14b = a0
    CWeapon(int type, int ammo);                                                                                         // 0x76df20
    bool Func_772e30(CEntity* owner, CVector* a, CVector* b, CEntity* target, CVector* c, CVector* d, bool p6, bool p7); // 0x772e30 (fires)
    void FireAreaEffect_76e050(void* owner, void* origin, void* dir, float a);                                                  // 0x76e050
    unsigned char Func_774610(CVehicle* owner, CVector* pos, int target, int p4, float p5);                                    // 0x774610 (from unit_768cb0.cpp)
    bool Func_76da70(CVector* out, float* outDist);                                                                     // 0x76da70 the camera's aim line hit point (from unit_768cb0.cpp)
    bool Func_76edb0(CPed* ped, int a2, int a3);                                                                        // 0x76edb0 (from unit_768cb0.cpp; ret 0xc, a2/a3 unused)
    bool Func_76f190(int owner, char* ent);                                                                             // 0x76f190 (from unit_768cb0.cpp; ret 8, `this` unused)
    char Func_774e80(int owner);                                                                                        // 0x774e80 (from unit_768cb0.cpp; ret 4)
    void Shutdown();                                                                                              // 0x76d690 drops the weapon: model refs released, slot cleared
    void Reload(CPed* ped);                                                                                              // 0x76dc60 fills the clip from the total (clip size at the ped's skill)
    bool Func_76dcb0();                                                                                                  // 0x76dcb0 the weapon info (skill 1) +0 is 0
    void Initialise(int type, int ammo, CPed* ped);                                                                      // 0x76df90
    void Update(CPed* owner);                                                                                            // 0x770c00 fire / reload state, reload sounds, the effect
    bool Func_772010(CVehicle* vehicle, bool left, bool right);                                                          // 0x772010 the shot's origin and direction, spawns it (from unit_768cb0.cpp)
    bool Func_772d40(CVehicle* vehicle, bool left, bool right);                                                       // 0x772d40  (from unit_768cb0.cpp)
    void StopWeaponEffect();                                                                                                  // 0x76de50  (from unit_627771.cpp) (gta-reversed, by behaviour)
    bool HasWeaponAmmoToBeUsed();                                                                                                  // 0x76dda0  (from unit_627771.cpp) (gta-reversed, by behaviour)
    bool Func_771290();                                                                                                  // 0x771290  (from unit_627771.cpp)
    char Func_775590(CPed* ped, CVector* a, CVector* b, CEntity* c, CVector* d, CVector* e);                             // 0x775590 (returns al: the draft's 0/1)  (from TaskSimplePlayerOnFoot.cpp)
    int type;                                                                                                            // +0x0
    int state;                                                                                                           // +0x4 (3: out of ammo, see CPed::GiveWeapon)
    int inClip;                                                                                                          // +0x8
    int total;                                                                                                           // +0xc
    int field_10;                                                                                                        // +0x10
    union {
        short field_14; // +0x14 (cleared as a short by the ctor)
        struct {
            char field_14b; // +0x14
            char field_15;  // +0x15
        };
    };
    class CFxSystem* m_pFxSystem; // +0x18 the weapon's effect (0x61dd90 calls its Func_4b1c70 with the held weapon's matrix) (gta-reversed: m_pFxSystem, by use)
};
typedef char CWeapon_size_check[sizeof(CWeapon) == 0x1c || sizeof(void*) != 4 ? 1 : -1];
extern CWeapon gSavedWeapons[13]; // 0x9e2458 a copy of the player's 13 weapon slots (0x444a90 saves them, 0x4456e0 / 0x444ac0 give them back); defined in unit_443e60.cpp

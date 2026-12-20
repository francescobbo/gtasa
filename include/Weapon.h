#pragma once
#include "Vector.h"
class CVehicle;
// Weapons (names ours unless noted). Fields only as far as matched code proves them.
class CPed;
class CEntity;
class CColPoint;
struct CVector;

// weapon info record: 80 of 0x70 at 0xd164e8 (GetWeaponInfo)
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
    int GetStealthAnimGroup() const { return animGroup; } // Android TaskPlayer
    float GetAnimLoopStart(bool duck);                // 0x625970 duck ? +0x4c : +0x40
    float GetAnimLoopEnd(bool duck);                // 0x6259a0 duck ? +0x50 : +0x44 (CWeaponInfoView_625970 in Tasks/TaskTypes/TaskComplexKillPedOnFoot.cpp calls it on a weapon info)
    int GetCrouchReloadAnimationID();                           // 0x6b2350 anim 0xe3 when flags 0x1000 and 0x2000 are set, else 0 (gta-reversed, by behaviour)
    unsigned int Func_76d590(unsigned char a); // 0x76d590 reload sound time 1 (ms)  (from WeaponProjectiles.cpp)
    unsigned int Func_76d5c0(unsigned char a); // 0x76d5c0 reload sound time 2  (from WeaponProjectiles.cpp)
    void SetBit4At25(char v);                    // 0x76d5f0 bit 4 of the byte at +0x25 (byte 1 of m_vecFireOffset.x) set from v (no caller)
    int GetWeaponReloadTime();                           // 0x777310 reload time  (from WeaponProjectiles.cpp) (gta-reversed, by behaviour)
    float Func_619750(bool duck);                // 0x619750 the aim offset record's (+0x6c, 0xd162e8) x: +0x8 ducking, else +0x0
    float Func_619790(bool duck);                // 0x619790 the same for +0xc / +0x4
    unsigned Func_76cdc0(); // 0x76cdc0 returns flags (+0x18)
    float Func_76cdd0(); // 0x76cdd0 returns +0x5c
    float Func_76cde0(); // 0x76cde0 returns +0x60
    float Func_76cdf0(); // 0x76cdf0 returns +0x64
    float Func_76ce00(); // 0x76ce00 returns +0x68
    CWeaponInfo* Func_76ce10(); // 0x76ce10 returns this
    float GetMoveSpeed_63b970(); // 0x63b970 returns +0x3c
    float GetAnimFireTime(char duck);                // 0x63b980 duck ? +0x54 : +0x48 (char argument, as the original)
    int GetAnimGroup_63b940(); // 0x63b940 returns +0x1c
    float Func_63b9b0(); // 0x63b9b0 returns +0x54
    short clipSize;                              // +0x20
    short m_nDamage;             // +0x22 damage per hit (gta-reversed m_nDamage; read as a short by WeaponProjectiles.cpp)
    CVector m_vecFireOffset;     // +0x24 offset from the weapon origin to the projectile start (gta-reversed m_vecFireOffset; read by TaskSimpleThrowProjectile)
    // +0x30..+0x38 are written by the loader 0x5dbd50 (WEAPON.DAT '$' lines) as two ints and a float, in file order
    // after the fire offset: skill level, required stat level, accuracy (layout and names: gta-reversed). The narrow
    // setters 0x63ba50 / 0x63baa0 / 0x63bae0 / 0x63bb00 of WeaponInfoSetters.cpp (byte / word stores at +0x30, +0x33, +0x34,
    // +0x3a, which overlap the ints and the byte at +0x35) are not this class's: see WeaponInfoSetters.h.
    int m_nSkillLevel;     // +0x30
    int m_nReqStatLevel;   // +0x34 (read as a whole int by CPed 0x5fa770 / Ped.cpp)
    float m_fAccuracy;     // +0x38
    float m_fMoveSpeed;    // +0x3c (read by 0x63df70 as a speed factor; loader order: after accuracy; gta-reversed name)
    float m_fAnimLoopStart; // +0x40 (gta-reversed, by use: 0x625970 duck ? +0x4c : +0x40)
    float m_fAnimLoopEnd;   // +0x44 (gta-reversed, by use: 0x6259a0 duck ? +0x50 : +0x44)
    float m_fAnimLoopFire;  // +0x48 (duck ? +0x54 : +0x48, 0x63b980; loader: the fire column, nudged when equal to the loop start)
    float m_fAnimLoop2Start; // +0x4c (gta-reversed, by use: 0x625970 duck case)
    float m_fAnimLoop2End;   // +0x50 (gta-reversed, by use: 0x6259a0 duck case)
    float m_fAnimLoop2Fire;  // +0x54 (the duck case of 0x63b980)
    float m_fBreakoutTime; // +0x58 (written by 0x5dbd50 from weapon.dat: breakout time * 1/30)
    float m_Speed;         // +0x5c (written by 0x5dbd50: the column after the flags; gta-reversed name)
    float m_fRadius;       // +0x60 (written by 0x5dbd50)
    float m_fLifespan;     // +0x64 (written by 0x5dbd50)
    float m_fSpread;       // +0x68 (written by 0x5dbd50)
    short m_nAimOffsetIndex; // +0x6c the aim offset record (0x18 bytes at 0xd162e8) (gta-reversed, by use)
    char m_nBaseCombo;     // +0x6e the melee combo (4: the ped's own, CPed +0x72d; see 0x643cd0); the loader stores the skill name's combo here
    char m_nNumCombos;     // +0x6f the loader stores the last column of the '£' (melee) lines here (gta-reversed m_nNumCombos)
};
typedef char CWeaponInfo_size_check[sizeof(CWeaponInfo) == 0x70 || sizeof(void*) != 4 ? 1 : -1];
extern CWeaponInfo gWeaponInfos[80]; // 0xd164e8 (CWeaponInfo::aWeaponInfo in gta-reversed)
// skill 0..3 picks record type + 25 / type / type + 36 / type + 47
CWeaponInfo* GetWeaponInfo(int type, char skill); // 0x7771e0

// a ped's weapon slot (CPed +0x5a0, 13 of them)
class CWeapon {
public:
    int GetWeaponType() const { return type; } // Android TaskPlayer
    int GetWeaponState() const { return state; }
    void SetWeaponAmmoInClip(int ammo);  // 0x5fa820 inClip = ammo (name from the Android source: Weapon.h; out-of-line copy in Entity/Ped/GangInfo.cpp, after 0x5fa770 which reads the weapon info)
    void SetWeaponAmmoTotal(int ammo);   // 0x5fa830 total = ammo (the same)
    CWeapon();                                                                                                           // 0x444ba0 (fx fields cleared)
    ~CWeapon();                                                                                                          // 0x443df0 out of line, empty
    void Func_443dc0(CWeapon* p0);                                                                                       // 0x443dc0 copies type..field_10 (the five dwords before field_14)
    CWeapon* Func_444b70(CWeapon* p0);                                                                                   // 0x444b70 the same, returns this
    void Func_443e00(char a0);                                                                                           // 0x443e00 m_bFirstPersonWeaponModeSelected = a0
    CWeapon(int type, int ammo) throw();                                                                                         // 0x76df20
    bool FireInstantHit(CEntity* owner, CVector* a, CVector* b, CEntity* target, CVector* c, CVector* d, bool p6, bool p7); // 0x772e30 (fires)
    void FireAreaEffect(CVehicle* owner, void* origin, void* dir, float a);                                                  // 0x76e050
    unsigned char FireProjectile(CEntity* owner, CVector* pos, CEntity* target, CVector* p4, float force);                                    // 0x774610 (from WeaponProjectiles.cpp)
    bool Func_76da70(CVector* out, float* outDist);                                                                     // 0x76da70 the camera's aim line hit point (from WeaponProjectiles.cpp)
    bool FireSniper(CPed* ped, CEntity* a2, CVector* a3);                                                                        // 0x76edb0 (from WeaponProjectiles.cpp; ret 0xc, a2/a3 unused)
    bool TakePhotograph(CPed* owner, CVector* ent);                                                                             // 0x76f190 (from WeaponProjectiles.cpp; ret 8, `this` unused)
    char FireM16_1stPerson(CEntity* owner);                                                                                        // 0x774e80 (from WeaponProjectiles.cpp; ret 4)
    void DoBulletImpact(CEntity* owner, CEntity* victim, CVector* start, CVector* end, CColPoint* cp, int incremental); // 0x76e1d0 (ret 0x18; re3 name, by behaviour: damage, blood, sparks, sounds of one hit)
    void Func_76fb50(CVector start, CVector end, CVehicle* vehicle, CPed* owner); // 0x76fb50 weapon in ECX, ret 0x20
    void Shutdown();                                                                                              // 0x76d690 drops the weapon: model refs released, slot cleared
    void Reload(CPed* ped);                                                                                              // 0x76dc60 fills the clip from the total (clip size at the ped's skill)
    bool IsTypeMelee();                                                                                                  // 0x76dcb0 the weapon info (skill 1) +0 is 0
    void Initialise(int type, int ammo, CPed* ped);                                                                      // 0x76df90
    void Update(CPed* owner);                                                                                            // 0x770c00 fire / reload state, reload sounds, the effect
    bool FireInstantHitFromCar(CVehicle* vehicle, bool left, bool right);                                                          // 0x772010 the shot's origin and direction, spawns it (from WeaponProjectiles.cpp)
    bool Func_772d40(CVehicle* vehicle, bool left, bool right);                                                       // 0x772d40  (from WeaponProjectiles.cpp)
    void StopWeaponEffect();                                                                                                  // 0x76de50  (from Entity/Ped/PlayerPedControl.cpp) (gta-reversed, by behaviour)
    bool HasWeaponAmmoToBeUsed();                                                                                                  // 0x76dda0  (from Entity/Ped/PlayerPedControl.cpp) (gta-reversed, by behaviour)
    bool Func_771290();                                                                                                  // 0x771290  (from Entity/Ped/PlayerPedControl.cpp)
    char Fire(CPed* ped, CVector* a, CVector* b, CEntity* c, CVector* d, CVector* e);                             // 0x775590 (returns al: the draft's 0/1)  (from TaskSimplePlayerOnFoot.cpp)
    void Func_771a90(CVector pos, CVector dir);                                                                          // 0x771a90 starts or moves the flamethrower / spraycan / extinguisher effect
    bool Func_771be0(CEntity* owner, float* from, CEntity* target, float* aim);                                           // 0x771be0 the shot step: direction, spawn, effect
    int type;                                                                                                            // +0x0
    int state;                                                                                                           // +0x4 (3: out of ammo, see CPed::GiveWeapon)
    int inClip;                                                                                                          // +0x8
    int total;                                                                                                           // +0xc
    int field_10;                                                                                                        // +0x10
    union {
        short field_14; // +0x14 (cleared as a short by the ctor)
        struct {
            char m_bFirstPersonWeaponModeSelected; // +0x14 Android GetFirstPersonWeaponMode
            char field_15;  // +0x15
        };
    };
    class CFxSystem* m_pFxSystem; // +0x18 the weapon's effect (0x61dd90 calls its SetMatrix with the held weapon's matrix) (gta-reversed: m_pFxSystem, by use)
};
typedef char CWeapon_size_check[sizeof(CWeapon) == 0x1c || sizeof(void*) != 4 ? 1 : -1];
extern CWeapon gSavedWeapons[13]; // 0x9e2458 a copy of the player's 13 weapon slots (0x444a90 saves them, 0x4456e0 / 0x444ac0 give them back); defined in GangWars.cpp
int FindWeaponType(const char* name); // 0x7772a0 (Weapon/WeaponEffects.cpp)

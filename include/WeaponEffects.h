#pragma once
#include "Vector.h"
#include "RGBA.h"
// CWeaponEffects: one crosshair / lock-on marker (two of them, gCrossHair at 0xd16278). Names from's
// CWeaponEffects, correlated by behaviour (WeaponEffects.cpp).
class CWeaponEffects {
public:
    CWeaponEffects();  // 0x775d80 empty
    ~CWeaponEffects(); // 0x775d90 empty
    char m_IsActive;                  // +0x0
    unsigned m_TimeWhenToDeactivate;  // +0x4 0: not set, ~0: marked (stays until cleared)
    CVector m_Pos;                    // +0x8
    CRGBA m_Color;                    // +0x14
    float m_Size;                     // +0x18
    float m_Rotation;                 // +0x1c of the 3 triangles
    float m_LockOnDist;               // +0x20 distance of the lock-on sprite from the target on the screen
    float m_IsLockedOn;               // +0x24 1 if locked on, else 0
    char m_IsFlightCrossHair;         // +0x28 1: drawn with the lock-on sprites, else the 3 triangles
public:
    static void ClearCrossHair(int i); // 0x775fa0
};
typedef char CWeaponEffects_size_check[sizeof(CWeaponEffects) == 0x2c || sizeof(void*) != 4 ? 1 : -1];
extern CWeaponEffects gCrossHair[2]; // 0xd16278

void ClearCrossHairImmediately(int index); // 0x775fd0

// Defined in WeaponEffects.cpp
int GetSkillStatIndex(int weaponType); // 0x777250 the stat of the weapon type
void MarkTarget(int index, CVector position, unsigned char r, unsigned char g, unsigned char b, unsigned char a, float size, char flag); // 0x775f30
unsigned char IsCrossHairLockedOn(int index); // 0x775f00

// declared for the units that call them (tools/declhome.py --move)
struct CWeaponInfo;
void Func_775fc0_445();                                                                               // 0x775fc0
float __fastcall Func_7772e0(CWeaponInfo* info);                                   // 0x7772e0 the weapon's reach
void InitWeaponEffects();                  // 0x775da0
void RenderWeaponEffects();    // 0x776040
void ShutdownWeaponEffects();              // 0x775eb0
void ShutdownWeaponInfo(); // 0x7771d0

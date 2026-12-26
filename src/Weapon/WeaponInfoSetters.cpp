// Boundary: unproven: kept whole; CWeaponInfo setters (CWeaponInfoSetters and CWeaponInfoSetter* families)
// 0x63b931-0x63bb20: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "MeleeCombo.h"
#include "Weapon.h"

#include "WeaponInfoSetters.h"

// 0x63b940
int CWeaponInfo::GetAnimGroup_63b940() { return animGroup; }

// 0x63b950
CIntTriple CWeaponInfoSetters::GetTripletAt24() { return field_24; }

// 0x63b970
float CWeaponInfo::GetMoveSpeed_63b970() { return m_fMoveSpeed; }

// 0x63b980
float CWeaponInfo::GetAnimFireTime(char duck) {
    float v;
    if (duck) {
        v = m_fAnimLoop2Fire;
    } else {
        v = m_fAnimLoopFire;
    }
    return v;
}

// 0x63b9b0
float CWeaponInfo::Func_63b9b0() { return m_fAnimLoop2Fire; }

// 0x63b9e0
void CWeaponInfoSetters::Func_63b9e0(CWeaponInfoSetters* p0) {
    field_18 = p0->field_0;
    field_1c = p0->field_4;
    field_20 = p0->field_8;
}

// 0x63ba80
char CWeaponInfoSetters::Func_63ba80() { return (char)field_8; }

// 0x63ba90
char CWeaponInfoSetters::Func_63ba90() { return field_c; }

// 0x63bb10
int* CWeaponInfoSetters::Func_63bb10() { return &field_18; }

// 0x63ba30
void CWeaponInfoSetters::Func_63ba30(float a0, float a1) {
    field_10 = a0;
    field_14 = a1;
}

// 0x63ba50
void CWeaponInfoSetter34::Func_63ba50(short a0) { field_34 = a0; }

// 0x63baa0
void CWeaponInfoSetter3a::Func_63baa0(char a0) { field_3a = a0; }

// 0x63bac0
void CWeaponInfoSetters::Func_63bac0(char a0) { field_c_b0 = a0; }

// 0x63bae0
void CWeaponInfoSetter30::Func_63bae0(char a0) { field_30 = a0; }

// 0x63baf0
void CWeaponInfoFlagSetter::Func_63baf0(char a0) { field_35 = a0; }

// 0x63bb00
void CWeaponInfoSetter33::Func_63bb00(char a0) { field_33 = a0; }

// Small out-of-line accessors recovered from retail; original owning type is unestablished.
// 0x63ba20
float Func_63ba20() { return gMeleeCombos[0].field_4; }

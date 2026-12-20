// Boundary: unproven: objmap gives no owner for 0x5fa440-0x5fa8c0; named by the dominant class (CGangInfo: ctor, dtor, gGangs[10]). CPed::DeadCode_5fa440, out-of-line copies of CVector2D / CWeapon / CPedIK inline accessors (names from the Android source, see their headers) and two CParamBlock_5fa438 setters sit in the same run.
#include <math.h>
#include "StreamingInfo_407.h"
#include "GangInfo.h"
#include "AESound.h"
#include "Ped.h"
#include "PopCycleGroups.h"
#include "DataGlobalsC.h"
#include "UnidentifiedObjects.h"
#include "Vector2D.h"
#include "PedIK.h"
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "Weapon.h" // CWeaponInfo* GetWeaponInfo(int type, char skill) // 0x7771e0



extern int gPedTypeGroups[30];                     // 0x945d98 3 per entry, the third index offset by 0xc9d014
extern int gCurrentWorldZone;                             // 0xc9d014
extern short gGroupCounts[60];                     // 0xc9c018
void InitRandomOrder(int n);                     // 0x422900 shuffles 0..n-1
int GetRandomOrderItem(int i);                   // 0x422930 the i-th shuffled index
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; the header is Android's handlingMgr.h: static const GAME_ACCELERATION_CONST).
float gGameAccelerationConst_GangInfo1 = 0.0004f; // 0x94412c
// 0x89b9e0 target: ??__EgGameAccelerationConstX10_GangInfo1@@YAXXZ
float gGameAccelerationConstX10_GangInfo1 = gGameAccelerationConst_GangInfo1 * 10.0; // 0xc960d0
float gGameAccelerationConst_GangInfo2 = 0.0004f; // 0x94415c
// 0x89ba00 target: ??__EgGameAccelerationConstX10_GangInfo2@@YAXXZ
float gGameAccelerationConstX10_GangInfo2 = gGameAccelerationConst_GangInfo2 * 10.0; // 0xc960d4
// 0x89ba20 target: ??__EgGangs@@YAXXZ
// 0x89db00 target: ??__FgGangs@@YAXXZ
CGangInfo gGangs[10]; // 0xc960e8
unsigned char g_c960d8[10]; // 0xc960d8 (indexed 7..16)

// 0x5fa580
void Func_5fa580(short a0, char a1) { gGangs[a0].m_nPedModelOverride = a1; }

// the first model of the entry's group whose streaming byte is 1, in shuffled order (-1 when none);
// for a set record directly the first model of its group
// 0x5fa5a0
int ChooseGangPedModel(short type) {
    int t = type;
    if ((unsigned char)gGangs[t].m_nPedModelOverride != 0xff)
        return gPedGroupModels[gPedTypeGroups[gCurrentWorldZone + t * 3]][0];
    InitRandomOrder(gGroupCounts[gPedTypeGroups[t * 3]]);
    for (int i = 0; i < gGroupCounts[gPedTypeGroups[t * 3]]; i++) {
        int k = GetRandomOrderItem(i);
        if (gStreamingInfo[gPedGroupModels[gPedTypeGroups[t * 3 + gCurrentWorldZone]][k]].loadState == 1)
            return gPedGroupModels[gPedTypeGroups[t * 3 + gCurrentWorldZone]][k];
    }
    return -1;
}

// name: Android CGangs::Initialise (same weapon table)
// 0x5fa680
int InitialiseGangs() {
    gGangs[0].m_nGangWeapons[0] = 22;
    gGangs[0].m_nGangWeapons[1] = 28;
    gGangs[0].m_nGangWeapons[2] = 0;
    gGangs[1].m_nGangWeapons[0] = 22;
    gGangs[1].m_nGangWeapons[1] = 0;
    gGangs[1].m_nGangWeapons[2] = 0;
    gGangs[2].m_nGangWeapons[0] = 22;
    gGangs[2].m_nGangWeapons[1] = 0;
    gGangs[2].m_nGangWeapons[2] = 0;
    gGangs[4].m_nGangWeapons[0] = 22;
    gGangs[4].m_nGangWeapons[1] = 28;
    gGangs[4].m_nGangWeapons[2] = 0;
    gGangs[5].m_nGangWeapons[0] = 24;
    gGangs[5].m_nGangWeapons[1] = 0;
    gGangs[5].m_nGangWeapons[2] = 0;
    gGangs[6].m_nGangWeapons[0] = 22;
    gGangs[6].m_nGangWeapons[1] = 30;
    gGangs[6].m_nGangWeapons[2] = 0;
    gGangs[7].m_nGangWeapons[0] = 22;
    gGangs[7].m_nGangWeapons[1] = 28;
    gGangs[7].m_nGangWeapons[2] = 0;
    return 0;
}

// 0x5fa710
CVector2D* CVector2D::Func_5fa710(const CVector2D* v) {
    x = v->x + x;
    y = v->y + y;
    return this;
}

// 0x5fa730
void CParamBlock_5fa438::Func_5fa730(float a0) { field_8 = a0; }

// 0x5fa740
void CParamBlock_5fa438::Func_5fa740(float a0) { field_14 = a0; }

// 0x5fa770
int Func_5fa770(int a0, int a1) { return GetWeaponInfo(a0, a1)->m_nReqStatLevel; }

// 0x5fa7c0
CPedStat* Func_5fa7c0(int a0) { return &gPedStats[a0]; }

// 0x5fa820
void CWeapon::SetWeaponAmmoInClip(int ammo) { inClip = ammo; }

// 0x5fa830
void CWeapon::SetWeaponAmmoTotal(int ammo) { total = ammo; }

// 0x5fa850
void CPedIK::SetFlag(unsigned flag) { m_flags |= flag; }

// 0x5fa860
void CPedIK::ClearFlag(unsigned flag) { m_flags &= ~flag; }

// 0x5fa870
bool CPedIK::IsFlagSet(unsigned flag) { return m_flags & flag; }

// 0x5fa880
float CPedIK::GetSlopeAngle() { return m_fSlopePitch; }

// 0x5fa890
void CPedIK::SetSlopeAngle(float pitch) { m_fSlopePitch = pitch; }

// 0x5fa8b0
void CPedIK::SetSlopeRollAngle(float roll) { m_fSlopeRoll = roll; }

// 0x5fa8c0
void CPedIK::SetBodyRollAngle(float roll) { m_fBodyRoll = roll; }

// 0x5fa520
CGangInfo::CGangInfo() {
    m_nPedModelOverride = -1;
    m_nGangWeapons[0] = 0;
    m_nGangWeapons[1] = 0;
    m_nGangWeapons[2] = 0;
}

// 0x5fa540
CGangInfo::~CGangInfo() {}

// 0x5fa440
bool CPed::DeadCode_5fa440(CEntity* e) {
    CEntity* v = (CEntity*)m_pVehicle;
    if (v) {
        CVector* a = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
        CVector* b = v->m_matrix ? &v->m_matrix->pos : (CVector*)&v->m_placement;
        CVector delta(b->x - a->x, b->y - a->y, b->z - a->z);
        if (delta.Magnitude() > 30.0f)
            return false;
    }
    return true;
}

// 0x5fa4e0
void Func_5fa4e0(int i, unsigned char v) {
    if ((unsigned)(i - 7) <= 9)
        g_c960d8[i - 7] = v;
}

// 0x5fa500
unsigned char Func_5fa500(int i) {
    if ((unsigned)(i - 7) <= 9)
        return g_c960d8[i - 7];
    return 0;
}

// 0x5fa550
void SetGangWeapons(short i, int a, int b, int c) {
    CGangInfo* g = &gGangs[i];
    if (a >= 0) g->m_nGangWeapons[0] = a;
    if (b >= 0) g->m_nGangWeapons[1] = b;
    if (c >= 0) g->m_nGangWeapons[2] = c;
}

// Boundary: unproven: objmap gives no owner for 0x5fa440-0x5fa8c0; named by the dominant class (CGangInfo: ctor, dtor, gGangs[10]). CPed::Func_5fa440 and the CParamBlock_/CFlagParamBlock_ functions sit in the same run.
#include <math.h>
#include "StreamingInfo_407.h"
#include "GangInfo.h"
#include "AESound.h"
#include "Ped.h"
#include "AEAudioEntity.h"
#include "PopCycleGroups.h"
#include "DataGlobalsC.h"
#include "UnidentifiedObjects.h"
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "Weapon.h" // CWeaponInfo* GetWeaponInfo_7771e0(int type, char skill) // 0x7771e0



// 0x5fa580
void Func_5fa580(short a0, char a1) { gGangs[a0].m_nPedModelOverride = a1; }

extern int gPedTypeGroups[30];                     // 0x945d98 3 per entry, the third index offset by 0xc9d014
extern int g_c9d014;                             // 0xc9d014
extern short gGroupCounts[60];                     // 0xc9c018
void InitRandomOrder(int n);                     // 0x422900 shuffles 0..n-1
int GetRandomOrderItem(int i);                   // 0x422930 the i-th shuffled index
// the first model of the entry's group whose streaming byte is 1, in shuffled order (-1 when none);
// for a set record directly the first model of its group
// 0x5fa5a0
int Func_5fa5a0(short type) {
    int t = type;
    if ((unsigned char)gGangs[t].m_nPedModelOverride != 0xff)
        return gPedGroupModels[gPedTypeGroups[g_c9d014 + t * 3]][0];
    InitRandomOrder(gGroupCounts[gPedTypeGroups[t * 3]]);
    for (int i = 0; i < gGroupCounts[gPedTypeGroups[t * 3]]; i++) {
        int k = GetRandomOrderItem(i);
        if (gStreamingInfo[gPedGroupModels[gPedTypeGroups[t * 3 + g_c9d014]][k]].loadState == 1)
            return gPedGroupModels[gPedTypeGroups[t * 3 + g_c9d014]][k];
    }
    return -1;
}

// 0x5fa680
int Func_5fa680() {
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
CParamBlock_5fa438* CParamBlock_5fa438::Func_5fa710(CParamBlock_5fa438* p0) {
    field_0 = p0->field_0 + field_0;
    field_4 = p0->field_4 + field_4;
    return this;
}

// 0x5fa730
void CParamBlock_5fa438::Func_5fa730(float a0) { field_8 = a0; }

// 0x5fa740
void CParamBlock_5fa438::Func_5fa740(float a0) { field_14 = a0; }

// 0x5fa770
int Func_5fa770(int a0, int a1) { return GetWeaponInfo_7771e0(a0, a1)->m_nReqStatLevel; }

// 0x5fa7c0
CPedStat* Func_5fa7c0(int a0) { return &gPedStats_c98f84[a0]; }

// 0x5fa820
void CFlagParamBlock_5fa438::Func_5fa820(int a0) { field_8 = a0; }

// 0x5fa830
void CParamBlock_5fa438::Func_5fa830(int a0) { field_c = a0; }

// 0x5fa850
unsigned int CParamBlock_5fa438::Func_5fa850(unsigned int a0) {
    field_1c |= a0;
    return a0;
}

// 0x5fa860
unsigned int CParamBlock_5fa438::Func_5fa860(unsigned int a0) {
    field_1c &= ~a0;
    return ~a0;
}

// 0x5fa870
bool CFlagParamBlock_5fa438::Func_5fa870(int a0) { return field_1c & a0; }

// 0x5fa880
float CFlagParamBlock_5fa438::Func_5fa880() { return field_c; }

// 0x5fa890
void CFlagParamBlock_5fa438::Func_5fa890(float a0) { field_c = a0; }

// 0x5fa8b0
void CParamBlock_5fa438::Func_5fa8b0(float a0) { field_14 = a0; }

// 0x5fa8c0
void CParamBlock_5fa438::Func_5fa8c0(float a0) { field_18 = a0; }

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
float g_94412c = 0.0004f; // 0x94412c
// 0x89b9e0 target: ??__Eg_c960d0@@YAXXZ
float g_c960d0 = g_94412c * 10.0; // 0xc960d0
float g_94415c = 0.0004f; // 0x94415c
// 0x89ba00 target: ??__Eg_c960d4@@YAXXZ
float g_c960d4 = g_94415c * 10.0; // 0xc960d4

// 0x5fa520
CGangInfo::CGangInfo() {
    m_nPedModelOverride = -1;
    m_nGangWeapons[0] = 0;
    m_nGangWeapons[1] = 0;
    m_nGangWeapons[2] = 0;
}
// 0x89ba20 target: ??__EgGangs@@YAXXZ
// 0x89db00 target: ??__FgGangs@@YAXXZ
CGangInfo gGangs[10]; // 0xc960e8

// 0x5fa540
CGangInfo::~CGangInfo() {}

// 0x5fa440
bool CPed::Func_5fa440(CEntity* e) {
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

unsigned char g_c960d8[10]; // 0xc960d8 (indexed 7..16)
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
void Func_5fa550(short i, int a, int b, int c) {
    if (a >= 0)
        gGangs[i].m_nGangWeapons[0] = a;
    if (b >= 0)
        gGangs[i].m_nGangWeapons[1] = b;
    if (c >= 0)
        gGangs[i].m_nGangWeapons[2] = c;
}

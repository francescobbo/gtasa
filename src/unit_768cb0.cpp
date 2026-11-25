#include "Placeable.h"
#include "Vector.h"
#include <windows.h>
#include <mmsystem.h>
#include <ddraw.h>
#include <dsound.h>
#include <d3d9.h>
#include "Pool.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>

extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what); // runtime.c
struct CPedAlive_76 { bool Func_600030(); }; // 0x600030 (a ped's alive test)
// clears an owner reference (ped, type 3) once that ped is no longer alive
static inline void ForgetDeadOwner_76(char*& owner) {
    if (owner && (*(unsigned char*)(owner + 0x36) & 7) == 3 && !((CPedAlive_76*)owner)->Func_600030())
        owner = 0;
}
// Unit 0x768cb0-0x775da0 (split from platform/unit_70a21d.cpp; start: medium objmap boundary): fx records, CWeapon
// and more; likely several objects.
// 8 records of 0x2c at 0xd14260: type +0 = 0x16, +4 / +8 / +0xc cleared (placeholder)
extern char gFxRecords_d14260[8][0x2c]; // 0xd14260
// 0x768cb0
void InitFxRecords_768cb0() {
    for (int i = 0; i < 8; i++) {
        *(int*)(gFxRecords_d14260[i] + 8) = 0;
        *(int*)gFxRecords_d14260[i] = 0x16;
        *(int*)(gFxRecords_d14260[i] + 4) = 0;
        *(int*)(gFxRecords_d14260[i] + 0xc) = 0;
    }
}
struct CFxRec8_768 { char pad_0[4]; char* owner; float endTime; char active; char pad_d[0x1f]; }; // 0x2c
extern CFxRec8_768 gFxRecs8_d14260[8]; // 0xd14260 (gFxRecords_d14260's records)
// per record: forget a dead owner; active records are not written yet
// 0x768e40
void Func_768e40() {
    for (int i = 0; i < 8; i++) {
        CFxRec8_768* r = &gFxRecs8_d14260[i];
        ForgetDeadOwner_76(r->owner);
        if (r->active)
            gta_missing_at(0x768e80, "active 0xd14260 record update");
    }
}


// 16 records of 0x7c at 0xd143d8
extern char gFxRecords_d143d8[16][0x7c]; // 0xd143d8
// 0x769590
void InitFxRecords_769590() {
    for (int i = 0; i < 16; i++) {
        int* p = (int*)(gFxRecords_d143d8[i] + 4);
        *(float*)&p[3] = 1.0f;
        p[0] = 0;
        p[1] = 0;
        p[0xc] = 0;
        p[-1] = 0;
        p[4] = 0;
        p[2] = 0;
        p[0xd] = 0;
        p[5] = 0;
        p[7] = 0;
        p[6] = 0;
        p[10] = 0;
        *(char*)(p + 9) = 0;
        *((char*)p + 0x26) = 1;
        p[0xe] = 0;
    }
    // the original also clears these dwords on every pass
    static const int extra[] = {0x40, 0x44, 0x48, 0x64, 0x70, 0xc8, 0xcc, 0xd0, 0xe4, 0xf0, 0x150, 0x154,
                                0x158, 0x164, 0x170};
    for (int k = 0; k < 15; k++)
        *(float*)(gFxRecords_d143d8[0] + extra[k]) = 0.0f;
}

extern int  gFxState_d14b98[32];          // 0xd14b98
extern char gFxRecords_d14c20[][0x24];    // 0xd14c20 (to 0xd150a0)
// 0x769930
void InitFxRecordsThunk_769930() { InitFxRecords_769590(); }
struct CExplosionRec_76a { int type; char pad_4[0x24]; char active; char pad_29[0x53]; }; // 0x7c
extern CExplosionRec_76a gExplosionRecs_d143d8[16]; // 0xd143d8
// active records are not written yet
// 0x76a6d0
void Func_76a6d0() {
    for (int i = 0; i < 16; i++)
        if (gExplosionRecs_d143d8[i].active)
            gta_missing_at(0x76a6ef, "active 0xd143d8 record update");
}


// 0x76acc0
void InitFxRecords_76acc0() {
    for (int i = 0; i < 32; i++)
        gFxState_d14b98[i] = 0;
    for (int i = 0; i < (0xd150a0 - 0xd14c20) / 0x24; i++) {
        int* p = (int*)(gFxRecords_d14c20[i] + 4);
        p[-1] = 0x10;
        p[0] = 0;
        p[2] = 0;
        *(char*)(p + 3) = 0;
        p[7] = 0;
    }
}
struct CProjectileRec_76b { int type; char* owner; char pad_8[8]; char active; char pad_11[0x13]; }; // 0x24
extern CProjectileRec_76b gProjectileRecs_d14c20[32]; // 0xd14c20
extern char* gProjectileObjects_d14b98[32];           // 0xd14b98
extern char gScriptsOff_76b;                          // 0xabaa48
// active records are not written yet
// 0x76bc90
void Func_76bc90() {
    if (gScriptsOff_76b == 1)
        return;
    for (int i = 0; i < 32; i++)
        if (gProjectileRecs_d14c20[i].active)
            gta_missing_at(0x76bccf, "active 0xd14c20 record update");
}


extern char  gFxRecords_d150f0[][0x2c];   // 0xd150f0 (to 0xd16220)
extern float gFxTable_d150a0[20];         // 0xd150a0
// 0x76ce20
void InitFxRecords_76ce20() {
    for (int i = 0; i < (0xd16220 - 0xd150f0) / 0x2c; i++) {
        char* r = gFxRecords_d150f0[i];
        *(float*)(r + 0x20) = 1.0f;
        *(int*)(r + 0x14) = 0;
        *(int*)(r + 0x28) = 0;
        *(int*)(r + 0x18) = 0;
        *(int*)(r + 8) = 0;
        *(int*)(r + 0xc) = 0;
        *(short*)(r + 0x2c) = 0;
        *(int*)(r + 4) = 0x16;
        *(int*)(r + 0x10) = 0;
        *(int*)(r + 0x1c) = 0;
        *(int*)(r + 0x24) = 0;
    }
    float v = -0.05f;
    for (int i = 0; i < 20; i++) {
        gFxTable_d150a0[i] = v;
        v = (float)(v + 0.004999999888241291);
    }
}
struct CFxRec100_76d { int type; float pos[3]; char pad_10[0x10]; char* owner; float endTime; char active; char flag; char pad_2a[2]; }; // 0x2c
extern CFxRec100_76d gFxRecs100_d150f8[100]; // 0xd150f8
// per record: forget a dead owner; active records are not written yet
// 0x76d130
void Func_76d130() {
    for (int i = 0; i < 100; i++) {
        CFxRec100_76d* r = &gFxRecs100_d150f8[i];
        ForgetDeadOwner_76(r->owner);
        if (r->active)
            gta_missing_at(0x76d16f, "active 0xd150f8 record update");
    }
}


void InitWeaponInfo_76d(); // 0x5dcf10
void InitFxRecords_769930_76d(); // 0x769930 (jmp to 0x769590)
extern char g_d16228_76d; // 0xd16228
extern char g_d16229_76d; // 0xd16229
// 0x76d610
void Func_76d610() {
    InitWeaponInfo_76d();
    InitFxRecords_76ce20();
    InitFxRecords_769930_76d();
    InitFxRecords_76acc0();
    InitFxRecords_768cb0();
    g_d16228_76d = 0;
    g_d16229_76d = 0;
}
// 0x76d670
void Func_76d670() {
    Func_76d130();
    Func_76a6d0();
    Func_76bc90();
    Func_768e40();
}


struct CModelRef_76d {
    void AddRef();    // 0x4ceb90
    void RemoveRef(); // 0x4ceba0
};
extern CModelRef_76d* gModelInfos_b12818_76d[]; // 0xb12818
// alias of GetWeaponInfo_7771e0 (defined below): the original calls it across objects; called by its own
// name here it would be inlined or merged (this unit's boundaries are not known)
CWeaponInfo* GetWeaponInfo_76d(int type, char skill); // 0x7771e0
// 0x76d690
void CWeapon::Shutdown() {
    int m = GetWeaponInfo_76d(type, 1)->model;
    if (m != -1)
        gModelInfos_b12818_76d[m]->RemoveRef();
    m = GetWeaponInfo_76d(type, 1)->model2;
    if (m != -1)
        gModelInfos_b12818_76d[m]->RemoveRef();
    type = 0;
    state = 0;
    total = 0;
    inClip = 0;
    field_10 = 0;
}

// 0x76dc60
void CWeapon::Reload(CPed* ped) {
    if (!total)
        return;
    int clip = (ped ? GetWeaponInfo_76d(type, ped->GetWeaponSkill(type)) : GetWeaponInfo_76d(type, 1))->clipSize;
    if ((unsigned)total < (unsigned)clip)
        inClip = total;
    else
        inClip = clip;
}

// 0x76df90
void CWeapon::Initialise(int t, int ammo, CPed* ped) {
    type = t;
    state = 0;
    total = ammo;
    if (ammo > 99999)
        ammo = 99999;
    total = ammo;
    inClip = 0;
    if (ammo) {
        int clip = (ped ? GetWeaponInfo_76d(type, ped->GetWeaponSkill(type)) : GetWeaponInfo_76d(type, 1))->clipSize;
        if ((unsigned)total < (unsigned)clip)
            inClip = total;
        else
            inClip = clip;
    }
    field_10 = 0;
    int m = GetWeaponInfo_76d(type, 1)->model;
    int m2 = GetWeaponInfo_76d(type, 1)->model2;
    if (m != -1)
        gModelInfos_b12818_76d[m]->AddRef();
    if (m2 != -1)
        gModelInfos_b12818_76d[m2]->AddRef();
    field_18 = 0;
    field_15 = 0;
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_94d8e8; // 0x94d8e8
// 0x89cf50 target: ??__Eg_d14250@@YAXXZ
float g_d14250 = g_94d8e8 * 10.0; // 0xd14250
extern float g_94d8fc; // 0x94d8fc
// 0x89cf70 target: ??__Eg_d143d0@@YAXXZ
float g_d143d0 = g_94d8fc * 10.0; // 0xd143d0
extern float g_94d99c; // 0x94d99c
// 0x89cfa0 target: ??__Eg_d14c18@@YAXXZ
float g_d14c18 = g_94d99c * 10.0; // 0xd14c18
extern float g_94d9b0; // 0x94d9b0
// 0x89cfc0 target: ??__Eg_d150f0@@YAXXZ
float g_d150f0 = g_94d9b0 * 10.0; // 0xd150f0
extern float g_94d9f8; // 0x94d9f8
// 0x89cfe0 target: ??__Eg_d1622c@@YAXXZ
float g_d1622c = g_94d9f8 * 10.0; // 0xd1622c

// global collision models (static initializers)
#include "ColModel_41a.h"
// 0x89d000 target: ??__EgColModel_d16230@@YAXXZ
// 0x89e110 target: ??__FgColModel_d16230@@YAXXZ
CColModel_41a gColModel_d16230; // 0xd16230

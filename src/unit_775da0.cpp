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

// Unit 0x775da0-0x7773a0 (split from platform/unit_70a21d.cpp; start: low objmap boundary): weapon effects, weapon info.
int   FindTxdSlot_725t(const char* name);                    // 0x765ea0
void  PushCurrentTxd_725t();                                 // 0x765cd0
void  SetCurrentTxd_725t(int slot);                          // 0x766020
void  PopCurrentTxd_725t();                                  // 0x765ce0
char* RwTextureRead_725t(const char* name, const char* mask); // 0x828300

extern const char* gWeaponNames_94da20[0x31]; // 0x94da20: "UNARMED", ...
extern int   gWeaponTargets_d16278[2][11]; // 0xd16278: two crosshair records (0x2c)
extern void* gTargetTex_d16270;            // 0xd16270
extern void* gLockonTex_d16268;            // 0xd16268
extern void* gLockonFireTex_d1626c;        // 0xd1626c
// the two lock-on records reset (size 1, colour 0x7f0000ff), crosshair textures
// 0x775da0
void InitWeaponEffects_775da0() {
    for (int r = 0; r < 2; r++) {
        int* p = gWeaponTargets_d16278[r];
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        p[4] = 0;
        p[5] = 0x7f0000ff;
        *(float*)&p[6] = 1.0f;
        p[7] = 0;
        p[9] = 0;
        p[10] = 0;
    }
    PushCurrentTxd_725t();
    SetCurrentTxd_725t(FindTxdSlot_725t("particle"));
    gTargetTex_d16270 = RwTextureRead_725t("target256", "target256m");
    gLockonTex_d16268 = RwTextureRead_725t("lockon", "lockonA");
    gLockonFireTex_d1626c = RwTextureRead_725t("lockonFire", "lockonFireA");
    PopCurrentTxd_725t();
}
struct CRec_d16260_775 { char pad_0[0x1c]; unsigned time; char pad_20[0xc]; }; // 0x2c
extern CRec_d16260_775 gRecs_d16260_775[]; // 0xd16260 (time +0x1c)
extern unsigned gTimeMs_775;              // 0xc0fd74
// the record's time to 400 ms from now
// 0x775fa0
void Func_775fa0(int i) { gRecs_d16260_775[i].time = gTimeMs_775 + 400; }


extern CWeaponInfo gWeaponInfos_d164e8_777[80]; // 0xd164e8: weapon infos
// weapon info of a type for a skill level: 0 type+25, 1 type, 2 type+36, 3 type+47
// 0x7771e0
CWeaponInfo* GetWeaponInfo_7771e0(int type, char skill) {
    if (skill == 0)
        return &gWeaponInfos_d164e8_777[(short)(unsigned short)(type + 25)];
    if (skill == 1)
        return &gWeaponInfos_d164e8_777[(short)(unsigned short)type];
    if (skill == 2)
        return &gWeaponInfos_d164e8_777[(short)(unsigned short)(type + 36)];
    if (skill == 3)
        return &gWeaponInfos_d164e8_777[(short)(unsigned short)(type + 47)];
    return 0; // the original indexes with an unset register here
}

// weapon type by name (0 if unknown)
// 0x7772a0
int FindWeaponType_7772a0(const char* name) {
    for (int i = 0; i <= 0x30; i++)
        if (!_stricmp(name, gWeaponNames_94da20[i]))
            return i;
    return 0;
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_94da18; // 0x94da18
// 0x89d020 target: ??__Eg_d16274@@YAXXZ
float g_d16274 = g_94da18 * 10.0; // 0xd16274
extern float g_94daf0; // 0x94daf0
// 0x89d070 target: ??__Eg_d164e0@@YAXXZ
float g_d164e0 = g_94daf0 * 10.0; // 0xd164e0

#include "StaticObjects.h"
// 0x775d80
CStatic_775d80::CStatic_775d80() {}
// 0x89d040 target: ??__Eg_d16278@@YAXXZ
// 0x89e120 target: ??__Fg_d16278@@YAXXZ
CStatic_775d80 g_d16278[2]; // 0xd16278
// 0x7771b0
CStatic_7771b0::CStatic_7771b0() {}
// 0x89d090 target: ??__Eg_d164e8@@YAXXZ
// 0x89e140 target: ??__Fg_d164e8@@YAXXZ
CStatic_7771b0 g_d164e8[80]; // 0xd164e8

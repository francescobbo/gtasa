#include "Ped.h"
#include "PlayerInfo.h"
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
#include "RwGlobals.h"
#include "StaticObjects.h"

// Unit 0x775da0-0x7773a0 (split from platform/unit_70a21d.cpp; start: low objmap boundary): weapon effects, weapon info.
int FindTxdSlot(const char* name);                       // 0x765ea0
void PushCurrentTxd();                                   // 0x765cd0
void SetCurrentTxd(int slot);                            // 0x766020
void PopCurrentTxd();                                    // 0x765ce0
char* RwTextureRead(const char* name, const char* mask); // 0x828300

extern const char* gWeaponNames_94da20[0x31]; // 0x94da20: "UNARMED", ...
extern int gWeaponTargets_d16278[2][11];      // 0xd16278: two crosshair records (0x2c)
extern void* gTargetTex_d16270;               // 0xd16270
extern void* gLockonTex_d16268;               // 0xd16268
extern void* gLockonFireTex_d1626c;           // 0xd1626c
// a weapon-effect record (2 of 0x2c at 0xd16278)
struct CWeaponTarget_776 {
    char active; // +0x0
    char pad_1[3];
    unsigned time;            // +0x4: 0 none, ~0 forever
    CVector pos;              // +0x8
    unsigned char r, g, b, a; // +0x14
    float size;               // +0x18
    float rot;                // +0x1c
    float lockDist;           // +0x20
    float locked;             // +0x24
    char mode;                // +0x28: 1 lock-on sprite, else crosshair ring
    char pad_29[3];
};
// the two lock-on records reset (size 1, colour 0x7f0000ff), crosshair textures
// 0x775da0
void InitWeaponEffects() {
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
    PushCurrentTxd();
    SetCurrentTxd(FindTxdSlot("particle"));
    gTargetTex_d16270 = RwTextureRead("target256", "target256m");
    gLockonTex_d16268 = RwTextureRead("lockon", "lockonA");
    gLockonFireTex_d1626c = RwTextureRead("lockonFire", "lockonFireA");
    PopCurrentTxd();
}
void RwTextureDestroy(void* texture); // 0x828060

// 0x775eb0
void ShutdownWeaponEffects() {
    RwTextureDestroy(gLockonFireTex_d1626c);
    gLockonFireTex_d1626c = 0;
    RwTextureDestroy(gLockonTex_d16268);
    gLockonTex_d16268 = 0;
    RwTextureDestroy(gTargetTex_d16270);
    gTargetTex_d16270 = 0;
}

struct CRec_d16260_775 {
    char pad_0[0x1c];
    unsigned time;
    char pad_20[0xc];
}; // 0x2c
extern CRec_d16260_775 gRecs_d16260_775[]; // 0xd16260 (time +0x1c)
extern unsigned gTimeMs;                   // 0xc0fd74
// the record's time to 400 ms from now
// 0x775fa0
void Func_775fa0(int i) { gRecs_d16260_775[i].time = gTimeMs + 400; }

extern char g_bfc485;                                                                               // 0xbfc485
extern RwGlobals* gRwEngineInstance;                                                                // 0xd23664
extern int gScreenW;                                                                                // 0xca3db0
extern int gScreenH;                                                                                // 0xca3db4
extern float gCrosshairExtra_d162e0[2];                                                             // 0xd162e0: per record ring growth
extern char gCrosshairPulse_94da04[2];                                                              // 0x94da04
extern float gLockonOffX_d162dc;                                                                    // 0xd162dc
extern float gLockonOffY_d162d8;                                                                    // 0xd162d8
extern float gArrowSize_94da00;                                                                     // 0x94da00
extern float gSpreadScale_94da08;                                                                   // 0x94da08
extern float gCamMatrix_bfcdbc[16];                                                                 // 0xbfcdbc: right +0, at +8 (floats), pos +12
extern unsigned char gActiveCam;                                                                    // 0xbfc4a1
extern char gCams[];                                                                                // 0xbfc5c8: camera mode word, 0x238 apart
extern float gCamCrossX_bfc6c4;                                                                     // 0xbfc6c4 (+ cam * 0x238)
extern char* gPlayers[];                                                                            // 0xc100d0: player infos, 0x190 apart (ped first)
extern void* gLockTarget_d162d4;                                                                    // 0xd162d4
extern unsigned gLockTime_d162d0;                                                                   // 0xd162d0
extern char gPlayerInfos_c10228[];                                                                  // 0xc10228 (2 of 0x190)
bool CalcScreenCoors(CVector* in, CVector* out, float* w, float* h, bool checkFar, bool checkNear); // 0x7539f0
void DrawSpriteRotated(float x, float y, float z, float w, float h, unsigned char r, unsigned char g,
                       unsigned char b, short intensity, float recipz, float angle, unsigned char a); // 0x754260
void DrawTriangle_776(float x0, float y0, float x1, float y1, float x2, float y2, float z, unsigned char r,
                      unsigned char g, unsigned char b, short intensity, float recipz, unsigned char a); // 0x7540f0
float Min(float a, float b);                                                                             // 0x404350 (the smaller)
int Func_444000();                                                                                       // 0x444000 (two players)
char* GetWeaponInfo_776(int type, unsigned char skill);                                                  // 0x7771e0
void* FindTarget_7715e0_776(float sx, float sy, float range, CVector pos, int a, int b);                 // 0x7715e0
// 0x775f00
unsigned char Func_775f00(int index) {
    CWeaponTarget_776* targets = (CWeaponTarget_776*)gWeaponTargets_d16278;
    int v = (int)targets[index].locked;
    return (unsigned char)v;
}

// Copy position as words to reproduce the original integer moves.
// 0x775f30
void Func_775f30(int index, CVector position, unsigned char r, unsigned char g,
                 unsigned char b, unsigned char a, float size, char mode) {
    int offset = index * 0x2c;
    *(int*)((char*)gWeaponTargets_d16278 + offset + 8) = *(int*)&position.x;
    *(float*)((char*)gWeaponTargets_d16278 + offset + 0x18) = size;
    *(int*)((char*)gWeaponTargets_d16278 + offset + 0xc) = *(int*)&position.y;
    *(int*)((char*)gWeaponTargets_d16278 + offset + 0x10) = *(int*)&position.z;
    *((char*)gWeaponTargets_d16278 + offset + 0x14) = r;
    *((char*)gWeaponTargets_d16278 + offset + 0x15) = g;
    *((char*)gWeaponTargets_d16278 + offset + 0x16) = b;
    *((char*)gWeaponTargets_d16278 + offset) = 1;
    *((char*)gWeaponTargets_d16278 + offset + 0x17) = a;
    *(unsigned*)((char*)gWeaponTargets_d16278 + offset + 4) = ~0u;
    *((char*)gWeaponTargets_d16278 + offset + 0x28) = mode;
}

// 0x775fc0
void Func_775fc0_445() {
    CWeaponTarget_776* targets = (CWeaponTarget_776*)gWeaponTargets_d16278;
    targets[0].active = 0;
    targets[1].active = 0;
}

// 0x775fd0
void Func_775fd0_534(int index) {
    gWeaponTargets_d16278[index][1] = gTimeMs - 100;
    *(char*)&gWeaponTargets_d16278[index][0] = 0;
}

#define RS_776(a, b) (*(void (**)(int, int)) & gRwEngineInstance->dOpenDevice.fpRenderStateSet)(a, b)
static CVector* EntityPos_776(char* e) {
    char* m = *(char**)(e + 0x14);
    return m ? (CVector*)(m + 0x30) : (CVector*)(e + 4);
}
// renders the weapon targets (lock-on sprites, crosshair rings, two-player edge arrows) and the
// camera-weapon crosshair with its lock-on
// 0x776040
void RenderWeaponEffects() {
    if (g_bfc485)
        return;
    // loop pointers: record i's fields are at pf[-4..] (pf = record + 0x10), pped steps 0x190 bytes
    float* pf = (float*)gWeaponTargets_d16278 + 4;
    char** pped = gPlayers;
    for (int i = 0; i < 2; i++, pf += 11, pped += 100) {
        CWeaponTarget_776* t = (CWeaponTarget_776*)((char*)pf - 0x10);
        if (t->time && t->time < gTimeMs) {
            gCrosshairExtra_d162e0[i] = 0.0f;
            t->active = 0;
            t->time = 0;
        }
        if (t->time != 0xffffffff)
            gCrosshairExtra_d162e0[i] = 0.0f;
        if (!*pped)
            t->active = 0;
        if (!t->active)
            continue;
        CVector sc;
        float w, h;
        if (t->mode == 1) {
            CVector p = t->pos;
            if (CalcScreenCoors(&p, &sc, &w, &h, 1, 1)) {
                float f = (float)(20.0 / h);
                if (f > 1.0f) {
                    w = f * w;
                    h = f * h;
                }
                RS_776(8, 0);
                RS_776(6, 0);
                RS_776(0xc, 1);
                RS_776(10, 5);
                RS_776(0xb, 6);
                RS_776(1, *(int*)gLockonTex_d16268);
                float sc2[2] = {0.95f, 1.05f};
                for (int k = 0; k < 2; k++) {
                    float hh = (float)(Min(20.0f, h) * 1.8 * sc2[k]);
                    float ww = (float)(Min(28.0f, w) * 1.8 * sc2[k]);
                    DrawSpriteRotated(sc.x, sc.y, sc.z, ww, hh, 0, 0, 0, 0xff, 0.01f, 0.0f, 0xff);
                }
                float hc = h > 20.0 ? 20.0f : h;
                float wc = w > 28.0 ? 28.0f : w;
                DrawSpriteRotated(sc.x, sc.y, sc.z, (float)(1.8 * wc), (float)(hc * 1.8), t->r, t->g, t->b, 0xff,
                                  0.01f, 0.0f, t->a);
                RS_776(1, *(int*)gLockonFireTex_d1626c);
                float ang = (float)((gTimeMs & 0x3ff) * 0.006135923322290182);
                t->lockDist = (float)(t->lockDist - 20.0 * ang);
                if (0.0f > t->lockDist)
                    t->lockDist = 0.0f;
                t->locked = t->lockDist == 0.0f ? 1.0f : 0.0f;
                gLockonOffX_d162dc = sinf(ang) * t->lockDist;
                gLockonOffY_d162d8 = cosf(ang) * t->lockDist;
                for (int k = 0; k < 2; k++) {
                    float hh = (float)(Min(20.0f, h) * 0.8 * sc2[k]);
                    float ww = (float)(Min(28.0f, w) * 0.8 * sc2[k]);
                    DrawSpriteRotated(sc.x - gLockonOffX_d162dc, sc.y - gLockonOffY_d162d8, sc.z, ww, hh, 0, 0, 0,
                                      0xff, 0.01f, ang, 0xff);
                }
                hc = h > 20.0 ? 20.0f : h;
                wc = w > 28.0 ? 28.0f : w;
                DrawSpriteRotated(sc.x - gLockonOffX_d162dc, sc.y - gLockonOffY_d162d8, sc.z, (float)(0.8 * wc),
                                  (float)(hc * 0.8), t->r, t->g, t->b, t->a, 0.01f, ang, 0xff);
            }
            RS_776(8, 1);
            RS_776(6, 1);
            continue;
        }
        RS_776(8, 0);
        RS_776(6, 0);
        RS_776(0xc, 1);
        RS_776(1, 0);
        CalcScreenCoors(&t->pos, &sc, &w, &h, 0, 0);
        float W = (float)gScreenW, H = (float)gScreenH;
        if (sc.x > W || sc.x < 0.0f || sc.y > H || sc.y < 0.0f || sc.z < 0.0f) {
            // off screen: in two-player mode an arrow at the screen edge towards the target
            if (Func_444000()) {
                float* cm = gCamMatrix_bfcdbc;
                CVector d;
                d.x = t->pos.x - cm[12];
                d.y = t->pos.y - cm[13];
                d.z = t->pos.z - cm[14];
                float a1 = atan2f(d.y * cm[9] + d.x * cm[8] + d.z * cm[10], d.y * cm[1] + d.x * cm[0] + d.z * cm[2]);
                float s1 = sinf(a1), c1 = cosf(a1);
                CVector* pp = EntityPos_776(*pped);
                d.x = t->pos.x - pp->x;
                d.y = t->pos.y - pp->y;
                d.z = t->pos.z - pp->z;
                float a2 = atan2f(d.y * cm[9] + d.x * cm[8] + d.z * cm[10], d.y * cm[1] + d.x * cm[0] + d.z * cm[2]);
                float s2 = sinf(a2), c2 = cosf(a2);
                float L = gArrowSize_94da00;
                float x = (float)((1.0f - c1) * W * 0.5);
                float y = (float)(H * 0.5 * (1.0f - s1));
                float bx = x + c2 * L;
                float hs = (float)(s2 * L * 0.5);
                float by = y + L * s2;
                float hc2 = (float)(c2 * L * 0.5);
                DrawTriangle_776(x, y, hs + bx, by - hc2, bx - hs, hc2 + by, 2.5f, 0, 0, 0, 0xff, 1.0f, 0xff);
                x = (float)(x + c2 * 0.1 * L);
                y = (float)(y + s2 * L * 0.10000000149011612);
                float fs = (float)(s2 * L * 0.5);
                float fc = L * c2;
                float gc = (float)(c2 * L * 0.5);
                float gs = L * s2;
                DrawTriangle_776(x, y, (float)(x + (fc + fs) * 0.8), (float)(y + (gs - gc) * 0.8),
                                 (float)(x + (fc - fs) * 0.8), (float)(y + (gc + gs) * 0.8), 2.5f, t->r, t->g, t->b,
                                 0xff, 1.0f, 0xff);
            }
        } else {
            // on screen: three pointers around the target, black then coloured and shrunk
            float sz = t->size < 1.2f ? t->size : 1.2f;
            t->size = sz;
            sz = 0.3f >= sz ? 0.3f : sz;
            t->size = sz;
            float inner = (float)(5.0 * sz);
            float outer = (float)(sz * 25.0);
            if (!(2.5f <= sc.z))
                sc.z = 2.5f;
            float spread = ((CPed*)*pped)->GetCrosshairScale();
            if (spread > 0.0f) {
                inner = spread * gSpreadScale_94da08;
                outer = (float)(t->size * 20.0 + inner);
            }
            RS_776(10, 1);
            RS_776(0xb, 1);
            for (int k = 0; k < 3; k++) {
                double a = k * 120.0;
                float ang = (float)(a * 3.1415927410125732 / 180.0 + t->rot);
                double r0 = gCrosshairExtra_d162e0[i] + inner;
                float x0 = (float)-(sinf(ang) * r0), y0 = (float)-(cosf(ang) * r0);
                ang = (float)((a + 15.0) * 3.1415927410125732 / 180.0 + t->rot);
                double r1 = gCrosshairExtra_d162e0[i] + outer;
                float x1 = (float)-(sinf(ang) * r1), y1 = (float)-(cosf(ang) * r1);
                ang = (float)((a - 15.0) * 3.1415927410125732 / 180.0 + t->rot);
                float x2 = (float)-(sinf(ang) * r1), y2 = (float)-(cosf(ang) * r1);
                x0 += sc.x;
                y0 += sc.y;
                x1 += sc.x;
                y1 += sc.y;
                x2 += sc.x;
                y2 += sc.y;
                DrawTriangle_776(x0, y0, x1, y1, x2, y2, sc.z, 0, 0, 0, 0xff, 1.0f, t->a);
                float cx = (float)((x0 + x1 + x2) / 3.0), cy = (float)((y0 + y1 + y2) / 3.0);
                x0 = (float)(cx + (x0 - cx) * 0.75);
                y0 = (float)((y0 - cy) * 0.75 + cy);
                x1 = (float)((x1 - cx) * 0.75 + cx);
                y1 = (float)((y1 - cy) * 0.75 + cy);
                x2 = (float)((x2 - cx) * 0.75 + cx);
                y2 = (float)((y2 - cy) * 0.75 + cy);
                RS_776(10, 5);
                RS_776(0xb, 6);
                RS_776(0x14, 1);
                DrawTriangle_776(x0, y0, x1, y1, x2, y2, sc.z, t->r, t->g, t->b, 0xff, 1.0f, t->a);
            }
            if (t->time && t->time != 0xffffffff) {
                t->rot = (float)(t->rot + 0.75);
                gCrosshairExtra_d162e0[i] = (float)(gCrosshairExtra_d162e0[i] + 2.0);
                t->size = (float)(t->size * 0.9);
            } else
                t->rot = (float)(t->rot + 0.05000000074505806);
            if (t->rot > 6.2831854820251465)
                t->rot = 0.0f;
            if (!t->time) {
                if (gCrosshairPulse_94da04[i]) {
                    gCrosshairExtra_d162e0[i] = (float)(2.0 * t->size + gCrosshairExtra_d162e0[i]);
                    if (!(t->size * 20.0 >= gCrosshairExtra_d162e0[i]))
                        gCrosshairPulse_94da04[i] = 0;
                } else {
                    gCrosshairExtra_d162e0[i] = (float)(gCrosshairExtra_d162e0[i] - 2.0);
                    if (0.0f > gCrosshairExtra_d162e0[i])
                        gCrosshairPulse_94da04[i] = 1;
                }
            }
        }
        RS_776(0xc, 0);
        RS_776(8, 1);
        RS_776(6, 1);
    }
    int cam = gActiveCam;
    if (*(short*)(gCams + cam * 0x238) == 0x31) {
        RS_776(8, 0);
        RS_776(6, 0);
        RS_776(0xc, 1);
        RS_776(10, 5);
        RS_776(0xb, 6);
        RS_776(1, *(int*)gTargetTex_d16270);
        float* cross = (float*)((char*)&gCamCrossX_bfc6c4 + cam * 0x238);
        float ang = (float)((gTimeMs & 0x3ff) * 0.006135923322290182);
        DrawSpriteRotated((float)((cross[0] + 1.0f) * gScreenW * 0.5), (float)((cross[1] + 1.0f) * gScreenH * 0.5),
                          100.0f, 10.0f, 10.0f, 0xff, 0x80, 0, 0x80, 0.01f, ang, 0xff);
        char* p0 = gPlayers[0];
        char* veh = *(char**)(p0 + 0x58c);
        char* who = gPlayers[100];
        if (veh && *(char**)(veh + 0x460) != p0)
            who = p0;
        void* target = 0;
        if (who) {
            int type = *(int*)(who + 0x5a0 + (signed char)who[0x718] * 0x1c);
            char* info = GetWeaponInfo_776(type, ((CPed*)who)->GetCurrentWeaponSkill());
            CVector* wp = EntityPos_776(who);
            float range = *(float*)(info + 8);
            target = FindTarget_7715e0_776(cross[0], cross[1], range + range, *wp, 0, 0);
        }
        if (target != gLockTarget_d162d4) {
            gLockTarget_d162d4 = target;
            gLockTime_d162d0 = gTimeMs;
        }
        CVector sc;
        float w, h;
        if (target && CalcScreenCoors(EntityPos_776((char*)target), &sc, &w, &h, 1, 1)) {
            float f = (float)(20.0 / h);
            if (f > 1.0f) {
                w = f * w;
                h = f * h;
            }
            int dt = gTimeMs - gLockTime_d162d0;
            float k = (float)(3.0 - dt * 0.001953125);
            if (!(1.0f <= k))
                k = 1.0f;
            int a = dt / 4 + 0x46;
            if (a > 0xff)
                a = 0xff;
            float ang2 = (float)((gTimeMs & 0x3ff) * 0.006135923322290182);
            DrawSpriteRotated(sc.x, sc.y, sc.z, k * w, k * h, (unsigned char)a, 0, 0, (short)a, 0.01f, ang2, 0xff);
        }
        RS_776(8, 1);
        RS_776(6, 1);
    }
    for (int i = 0; i < 2; i++)
        ((CPlayerInfo*)(gPlayerInfos_c10228 + i * 0x190))->Func_561d40(i);
}

extern CWeaponInfo gWeaponInfos_d164e8_777[80]; // 0xd164e8: weapon infos
// weapon info of a type for a skill level: 0 type+25, 1 type, 2 type+36, 3 type+47
// 0x7771d0
void Func_7771d0() {}

// 0x7771e0
CWeaponInfo* GetWeaponInfo_7771e0(int type, char skill) {
    int i = 0x2f;
    if (skill == 0)
        return &gWeaponInfos_d164e8_777[(short)(unsigned short)(type + 25)];
    if (skill == 1)
        return &gWeaponInfos_d164e8_777[(short)(unsigned short)type];
    if (skill == 2)
        return &gWeaponInfos_d164e8_777[(short)(unsigned short)(type + 36)];
    if (skill == 3)
        i = type + i;
    return &gWeaponInfos_d164e8_777[(short)(unsigned short)i];
}

// 0x777250
int Func_777250(int weaponType) {
    if ((unsigned)(weaponType - 0x16) > 10u)
        return -1;
    if (weaponType < 0x20)
        return weaponType + 0x2f;
    if (weaponType == 0x20)
        return 0x4b;
    if (weaponType == 0x21)
        return 0x51;
    return weaponType + 0x45;
}

// weapon type by name (0 if unknown)
// 0x7772a0
int FindWeaponType(const char* name) {
    for (int i = 0; i <= 0x30; i++)
        if (!_stricmp(name, gWeaponNames_94da20[i]))
            return i;
    return 0;
}

extern double g_8a4008; // 0x8a4008
// 0x7772e0
float __fastcall Func_7772e0(CWeaponInfo* info) {
    int n = (*(int*)&info->pad_22[14]) + 2;
    double d = n;
    double t = info->range * 0.03999999910593033;
    return (float)(d * t);
}

extern char gAimOffsets_d162e8[]; // 0xd162e8: aim offset records (0x18 bytes each)
// 0x777310
int CWeaponInfo::Func_777310() {
    unsigned f = flags;
    if ((f >> 12) & 1)
        return 1000 + ((f >> 11) & 1) * 1000;
    if ((f >> 15) & 1)
        return 1000;
    char* rec = (char*)gAimOffsets_d162e8 + field_6c * 0x18;
    int v = *(unsigned short*)(rec + 0x10);
    if (v + 100 > 400)
        return v + 100;
    v = *(unsigned short*)(rec + 0x14);
    if (v + 100 > 400)
        return v + 100;
    v = *(unsigned short*)(rec + 0x12);
    if (v + 100 > 400)
        return v + 100;
    v = *(unsigned short*)(rec + 0x16);
    return (v + 100 > 400) ? v + 100 : 400;
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_94da18; // 0x94da18
// 0x89d020 target: ??__Eg_d16274@@YAXXZ
float g_d16274 = g_94da18 * 10.0; // 0xd16274
extern float g_94daf0;            // 0x94daf0
// 0x89d070 target: ??__Eg_d164e0@@YAXXZ
float g_d164e0 = g_94daf0 * 10.0; // 0xd164e0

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

// 0x775d90
CStatic_775d80::~CStatic_775d80() {}

// 0x7771c0
CStatic_7771b0::~CStatic_7771b0() {}

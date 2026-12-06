#include "Ped.h"
#include "Vehicle.h"
#include "PlayerPed.h"
#include "Maths.h"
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
#include "WeaponEffects.h"
#include "Weapon.h"
#include "Timer.h"
#include "Camera.h"
#include "AEAudioGameState.h"
#include "DataGlobalsC.h"

// Unit 0x775da0-0x7773a0 (split from platform/unit_70a21d.cpp; start: low objmap boundary): weapon effects, weapon info.
int FindTxdSlot(const char* name);                       // 0x765ea0
void PushCurrentTxd();                                   // 0x765cd0
void SetCurrentTxd(int slot);                            // 0x766020
void PopCurrentTxd();                                    // 0x765ce0
char* RwTextureRead(const char* name, const char* mask); // 0x828300

extern const char* gWeaponNames_94da20[0x31]; // 0x94da20: "UNARMED", ...
extern void* gTargetTex_d16270;               // 0xd16270
extern void* gLockonTex_d16268;               // 0xd16268
extern void* gLockonFireTex_d1626c;           // 0xd1626c
// the two lock-on records reset (size 1, colour 0x7f0000ff), crosshair textures
// 0x775da0
void InitWeaponEffects() {
    for (int r = 0; r < 2; r++) {
        CWeaponEffects* c = &gCrossHair[r];
        c->m_IsActive = 0;
        c->m_TimeWhenToDeactivate = 0;
        c->m_Pos.x = 0;
        c->m_Pos.y = 0;
        c->m_Pos.z = 0;
        c->m_Color.r = 0xff;
        c->m_Color.g = 0;
        c->m_Color.b = 0;
        c->m_Color.a = 0x7f;
        c->m_Size = 1.0f;
        c->m_Rotation = 0;
        c->m_IsLockedOn = 0;
        c->m_IsFlightCrossHair = 0;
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

// the crosshair's time to 400 ms from now. (The old view at 0xd16260 with stride 0x2c and time at +0x1c is gCrossHair[i]
// at 0xd16278 + 0x2c*i with m_TimeWhenToDeactivate at +0x4: the same bytes.)
// 0x775fa0
void Func_775fa0(int i) { gCrossHair[i].m_TimeWhenToDeactivate = gTimeMs + 400; }

extern int gScreenH;                                                                                // 0xca3db4
extern float gCrosshairExtra_d162e0[2];                                                             // 0xd162e0: per record ring growth
extern char gCrosshairPulse_94da04[2];                                                              // 0x94da04
extern float gLockonOffX_d162dc;                                                                    // 0xd162dc
extern float gLockonOffY_d162d8;                                                                    // 0xd162d8
extern float gArrowSize_94da00;                                                                     // 0x94da00
extern float gSpreadScale_94da08;                                                                   // 0x94da08
extern CMatrix gCamMatrix_bfcdbc;                                                                   // 0xbfcdbc: the camera matrix (right, up, at, pos)
extern unsigned char gActiveCam;                                                                    // 0xbfc4a1
extern void* gLockTarget_d162d4;                                                                    // 0xd162d4
extern unsigned gLockTime_d162d0;                                                                   // 0xd162d0
extern CPlayerInfo gPlayerInfos_c10228[];                                                                  // 0xc10228 (2 of 0x190)
bool CalcScreenCoors(CVector* in, CVector* out, float* w, float* h, bool checkFar, bool checkNear); // 0x7539f0
void DrawSpriteRotated(float x, float y, float z, float w, float h, unsigned char r, unsigned char g,
                       unsigned char b, short intensity, float recipz, float angle, unsigned char a); // 0x754260
void DrawTriangle_776(float x0, float y0, float x1, float y1, float x2, float y2, float z, unsigned char r,
                      unsigned char g, unsigned char b, short intensity, float recipz, unsigned char a); // 0x7540f0
float Min(float a, float b);                                                                             // 0x404350 (the smaller)
int CGameLogic_IsCoopGameGoingOn();                                                                                       // 0x444000 (two players)
CWeaponInfo* GetWeaponInfo_7771e0(int type, char skill);                                             // 0x7771e0
void* FindTarget(float sx, float sy, float range, CVector pos, int a, int b);                 // 0x7715e0
// 0x775f00
unsigned char Func_775f00(int index) {
    int v = (int)gCrossHair[index].m_IsLockedOn;
    return (unsigned char)v;
}

// Copy position as words to reproduce the original integer moves.
// 0x775f30
void Func_775f30(int index, CVector position, unsigned char r, unsigned char g,
                 unsigned char b, unsigned char a, float size, char mode) {
    gCrossHair[index].m_Pos = position;
    gCrossHair[index].m_Size = size;
    gCrossHair[index].m_Color.r = r;
    gCrossHair[index].m_Color.g = g;
    gCrossHair[index].m_Color.b = b;
    gCrossHair[index].m_IsActive = 1;
    gCrossHair[index].m_Color.a = a;
    gCrossHair[index].m_TimeWhenToDeactivate = ~0u;
    gCrossHair[index].m_IsFlightCrossHair = mode;
}

// 0x775fc0
void Func_775fc0_445() {
    gCrossHair[0].m_IsActive = 0;
    gCrossHair[1].m_IsActive = 0;
}

// 0x775fd0
void Func_775fd0_534(int index) {
    gCrossHair[index].m_TimeWhenToDeactivate = gTimeMs - 100;
    gCrossHair[index].m_IsActive = 0;
}

static CVector* EntityPos_776(CPlaceable* e) {
    return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
}
// renders the weapon targets (lock-on sprites, crosshair rings, two-player edge arrows) and the
// camera-weapon crosshair with its lock-on
// 0x776040
void RenderWeaponEffects() {
    if (gCameraWideScreenOn)
        return;
    // loop pointers: t steps one crosshair, ppi one player info
    CWeaponEffects* t = gCrossHair;
    CPlayerInfo* ppi = gPlayerInfos;
    for (int i = 0; i < 2; i++, t++, ppi++) {
        if (t->m_TimeWhenToDeactivate && t->m_TimeWhenToDeactivate < gTimeMs) {
            gCrosshairExtra_d162e0[i] = 0.0f;
            t->m_IsActive = 0;
            t->m_TimeWhenToDeactivate = 0;
        }
        if (t->m_TimeWhenToDeactivate != 0xffffffff)
            gCrosshairExtra_d162e0[i] = 0.0f;
        if (!ppi->m_ped)
            t->m_IsActive = 0;
        if (!t->m_IsActive)
            continue;
        CVector sc;
        float w, h;
        if (t->m_IsFlightCrossHair == 1) {
            CVector p = t->m_Pos;
            if (CalcScreenCoors(&p, &sc, &w, &h, 1, 1)) {
                float f = (float)(20.0 / h);
                if (f > 1.0f) {
                    w = f * w;
                    h = f * h;
                }
                RwRenderStateSet(8, 0);
                RwRenderStateSet(6, 0);
                RwRenderStateSet(0xc, 1);
                RwRenderStateSet(10, 5);
                RwRenderStateSet(0xb, 6);
                RwRenderStateSet(1, *(int*)gLockonTex_d16268);
                float sc2[2] = {0.95f, 1.05f};
                for (int k = 0; k < 2; k++) {
                    float hh = (float)(Min(20.0f, h) * 1.8 * sc2[k]);
                    float ww = (float)(Min(28.0f, w) * 1.8 * sc2[k]);
                    DrawSpriteRotated(sc.x, sc.y, sc.z, ww, hh, 0, 0, 0, 0xff, 0.01f, 0.0f, 0xff);
                }
                float hc = h > 20.0 ? 20.0f : h;
                float wc = w > 28.0 ? 28.0f : w;
                DrawSpriteRotated(sc.x, sc.y, sc.z, (float)(1.8 * wc), (float)(hc * 1.8), t->m_Color.r, t->m_Color.g, t->m_Color.b, 0xff,
                                  0.01f, 0.0f, t->m_Color.a);
                RwRenderStateSet(1, *(int*)gLockonFireTex_d1626c);
                float ang = (float)((gTimeMs & 0x3ff) * 0.006135923322290182);
                t->m_LockOnDist = (float)(t->m_LockOnDist - 20.0 * ang);
                if (0.0f > t->m_LockOnDist)
                    t->m_LockOnDist = 0.0f;
                t->m_IsLockedOn = t->m_LockOnDist == 0.0f ? 1.0f : 0.0f;
                gLockonOffX_d162dc = sinf(ang) * t->m_LockOnDist;
                gLockonOffY_d162d8 = cosf(ang) * t->m_LockOnDist;
                for (int k = 0; k < 2; k++) {
                    float hh = (float)(Min(20.0f, h) * 0.8 * sc2[k]);
                    float ww = (float)(Min(28.0f, w) * 0.8 * sc2[k]);
                    DrawSpriteRotated(sc.x - gLockonOffX_d162dc, sc.y - gLockonOffY_d162d8, sc.z, ww, hh, 0, 0, 0,
                                      0xff, 0.01f, ang, 0xff);
                }
                hc = h > 20.0 ? 20.0f : h;
                wc = w > 28.0 ? 28.0f : w;
                DrawSpriteRotated(sc.x - gLockonOffX_d162dc, sc.y - gLockonOffY_d162d8, sc.z, (float)(0.8 * wc),
                                  (float)(hc * 0.8), t->m_Color.r, t->m_Color.g, t->m_Color.b, t->m_Color.a, 0.01f, ang, 0xff);
            }
            RwRenderStateSet(8, 1);
            RwRenderStateSet(6, 1);
            continue;
        }
        RwRenderStateSet(8, 0);
        RwRenderStateSet(6, 0);
        RwRenderStateSet(0xc, 1);
        RwRenderStateSet(1, 0);
        CalcScreenCoors(&t->m_Pos, &sc, &w, &h, 0, 0);
        float W = (float)gScreenW, H = (float)gScreenH;
        if (sc.x > W || sc.x < 0.0f || sc.y > H || sc.y < 0.0f || sc.z < 0.0f) {
            // off screen: in two-player mode an arrow at the screen edge towards the target
            if (CGameLogic_IsCoopGameGoingOn()) {
                CMatrix& cm = gCamMatrix_bfcdbc;
                CVector d;
                d.x = t->m_Pos.x - cm.pos.x;
                d.y = t->m_Pos.y - cm.pos.y;
                d.z = t->m_Pos.z - cm.pos.z;
                float a1 = atan2f(d.y * cm.at.y + d.x * cm.at.x + d.z * cm.at.z, d.y * cm.right.y + d.x * cm.right.x + d.z * cm.right.z);
                float s1 = sinf(a1), c1 = cosf(a1);
                CVector* pp = EntityPos_776(ppi->m_ped);
                d.x = t->m_Pos.x - pp->x;
                d.y = t->m_Pos.y - pp->y;
                d.z = t->m_Pos.z - pp->z;
                float a2 = atan2f(d.y * cm.at.y + d.x * cm.at.x + d.z * cm.at.z, d.y * cm.right.y + d.x * cm.right.x + d.z * cm.right.z);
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
                                 (float)(x + (fc - fs) * 0.8), (float)(y + (gc + gs) * 0.8), 2.5f, t->m_Color.r, t->m_Color.g, t->m_Color.b,
                                 0xff, 1.0f, 0xff);
            }
        } else {
            // on screen: three pointers around the target, black then coloured and shrunk
            float sz = t->m_Size < 1.2f ? t->m_Size : 1.2f;
            t->m_Size = sz;
            sz = 0.3f >= sz ? 0.3f : sz;
            t->m_Size = sz;
            float inner = (float)(5.0 * sz);
            float outer = (float)(sz * 25.0);
            if (!(2.5f <= sc.z))
                sc.z = 2.5f;
            float spread = ((CPed*)ppi->m_ped)->GetCrosshairScale();
            if (spread > 0.0f) {
                inner = spread * gSpreadScale_94da08;
                outer = (float)(t->m_Size * 20.0 + inner);
            }
            RwRenderStateSet(10, 1);
            RwRenderStateSet(0xb, 1);
            for (int k = 0; k < 3; k++) {
                double a = k * 120.0;
                float ang = (float)(a * PI / 180.0 + t->m_Rotation);
                double r0 = gCrosshairExtra_d162e0[i] + inner;
                float x0 = (float)-(sinf(ang) * r0), y0 = (float)-(cosf(ang) * r0);
                ang = (float)((a + 15.0) * PI / 180.0 + t->m_Rotation);
                double r1 = gCrosshairExtra_d162e0[i] + outer;
                float x1 = (float)-(sinf(ang) * r1), y1 = (float)-(cosf(ang) * r1);
                ang = (float)((a - 15.0) * PI / 180.0 + t->m_Rotation);
                float x2 = (float)-(sinf(ang) * r1), y2 = (float)-(cosf(ang) * r1);
                x0 += sc.x;
                y0 += sc.y;
                x1 += sc.x;
                y1 += sc.y;
                x2 += sc.x;
                y2 += sc.y;
                DrawTriangle_776(x0, y0, x1, y1, x2, y2, sc.z, 0, 0, 0, 0xff, 1.0f, t->m_Color.a);
                float cx = (float)((x0 + x1 + x2) / 3.0), cy = (float)((y0 + y1 + y2) / 3.0);
                x0 = (float)(cx + (x0 - cx) * 0.75);
                y0 = (float)((y0 - cy) * 0.75 + cy);
                x1 = (float)((x1 - cx) * 0.75 + cx);
                y1 = (float)((y1 - cy) * 0.75 + cy);
                x2 = (float)((x2 - cx) * 0.75 + cx);
                y2 = (float)((y2 - cy) * 0.75 + cy);
                RwRenderStateSet(10, 5);
                RwRenderStateSet(0xb, 6);
                RwRenderStateSet(0x14, 1);
                DrawTriangle_776(x0, y0, x1, y1, x2, y2, sc.z, t->m_Color.r, t->m_Color.g, t->m_Color.b, 0xff, 1.0f, t->m_Color.a);
            }
            if (t->m_TimeWhenToDeactivate && t->m_TimeWhenToDeactivate != 0xffffffff) {
                t->m_Rotation = (float)(t->m_Rotation + 0.75);
                gCrosshairExtra_d162e0[i] = (float)(gCrosshairExtra_d162e0[i] + 2.0);
                t->m_Size = (float)(t->m_Size * 0.9);
            } else
                t->m_Rotation = (float)(t->m_Rotation + 0.05000000074505806);
            if (t->m_Rotation > TWO_PI)
                t->m_Rotation = 0.0f;
            if (!t->m_TimeWhenToDeactivate) {
                if (gCrosshairPulse_94da04[i]) {
                    gCrosshairExtra_d162e0[i] = (float)(2.0 * t->m_Size + gCrosshairExtra_d162e0[i]);
                    if (!(t->m_Size * 20.0 >= gCrosshairExtra_d162e0[i]))
                        gCrosshairPulse_94da04[i] = 0;
                } else {
                    gCrosshairExtra_d162e0[i] = (float)(gCrosshairExtra_d162e0[i] - 2.0);
                    if (0.0f > gCrosshairExtra_d162e0[i])
                        gCrosshairPulse_94da04[i] = 1;
                }
            }
        }
        RwRenderStateSet(0xc, 0);
        RwRenderStateSet(8, 1);
        RwRenderStateSet(6, 1);
    }
    int cam = gActiveCam;
    if (gCamera.m_cams[cam].GetMode() == 0x31) {
        RwRenderStateSet(8, 0);
        RwRenderStateSet(6, 0);
        RwRenderStateSet(0xc, 1);
        RwRenderStateSet(10, 5);
        RwRenderStateSet(0xb, 6);
        RwRenderStateSet(1, *(int*)gTargetTex_d16270);
        float* cross = &gCamera.m_cams[cam].m_fX_Targetting; // +0x108 of the camera (0xbfc6c4 = m_cams[0] + 0x108); y at +0x10c
        float ang = (float)((gTimeMs & 0x3ff) * 0.006135923322290182);
        DrawSpriteRotated((float)((cross[0] + 1.0f) * gScreenW * 0.5), (float)((cross[1] + 1.0f) * gScreenH * 0.5),
                          100.0f, 10.0f, 10.0f, 0xff, 0x80, 0, 0x80, 0.01f, ang, 0xff);
        CPlayerPed* p0 = gPlayerInfos[0].m_ped;
        CVehicle* veh = p0->m_pVehicle;
        CPed* who = gPlayerInfos[1].m_ped;
        if (veh && veh->m_driver != (CPed*)p0)
            who = p0;
        CPlaceable* target = 0;
        if (who) {
            int type = who->m_weapons[who->m_currentWeaponSlot].type;
            CWeaponInfo* info = GetWeaponInfo_7771e0(type, who->GetCurrentWeaponSkill());
            CVector* wp = EntityPos_776(who);
            float range = info->range;
            target = (CPlaceable*)FindTarget(cross[0], cross[1], range + range, *wp, 0, 0);
        }
        if ((void*)target != gLockTarget_d162d4) {
            gLockTarget_d162d4 = (void*)target;
            gLockTime_d162d0 = gTimeMs;
        }
        CVector sc;
        float w, h;
        if (target && CalcScreenCoors(EntityPos_776(target), &sc, &w, &h, 1, 1)) {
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
        RwRenderStateSet(8, 1);
        RwRenderStateSet(6, 1);
    }
    for (int i = 0; i < 2; i++)
        gPlayerInfos_c10228[i].Func_561d40(i);
}

// weapon info of a type for a skill level: 0 type+25, 1 type, 2 type+36, 3 type+47
// 0x7771d0
void Func_7771d0() {}

// 0x7771e0
CWeaponInfo* GetWeaponInfo_7771e0(int type, char skill) {
    int i = 0x2f;
    if (skill == 0)
        return &gWeaponInfos[(short)(unsigned short)(type + 25)];
    if (skill == 1)
        return &gWeaponInfos[(short)(unsigned short)type];
    if (skill == 2)
        return &gWeaponInfos[(short)(unsigned short)(type + 36)];
    if (skill == 3)
        i = type + i;
    return &gWeaponInfos[(short)(unsigned short)i];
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
    int n = info->m_nSkillLevel + 2;
    double d = n;
    double t = info->range * 0.03999999910593033;
    return (float)(d * t);
}

// one 0x18-byte row of gWeaponEffects_d162e8 (DataGlobalsC.h declares it as char[21][0x18]; the row is
// read here through this view). Four floats, then four u16 at +0x10..+0x16; names not known.
struct WeaponEffectRecord {
    float field_0, field_4, field_8, field_c;
    unsigned short field_10, field_12, field_14, field_16;
};
typedef char WeaponEffectRecord_size_check[sizeof(WeaponEffectRecord) == 0x18 || sizeof(void*) != 4 ? 1 : -1];
// 0x777310
int CWeaponInfo::GetWeaponReloadTime() {
    unsigned f = flags;
    if ((f >> 12) & 1)
        return 1000 + ((f >> 11) & 1) * 1000;
    if ((f >> 15) & 1)
        return 1000;
    WeaponEffectRecord* rec = (WeaponEffectRecord*)gWeaponEffects_d162e8[m_nAimOffsetIndex];
    int v = rec->field_10;
    if (v + 100 > 400)
        return v + 100;
    v = rec->field_14;
    if (v + 100 > 400)
        return v + 100;
    v = rec->field_12;
    if (v + 100 > 400)
        return v + 100;
    v = rec->field_16;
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
CWeaponEffects::CWeaponEffects() {}
// 0x89d040 target: ??__EgCrossHair@@YAXXZ
// 0x89e120 target: ??__FgCrossHair@@YAXXZ
CWeaponEffects gCrossHair[2]; // 0xd16278
// 0x7771b0
CWeaponInfo::CWeaponInfo() {}
// 0x89d090 target: ??__EgWeaponInfos@@YAXXZ
// 0x89e140 target: ??__FgWeaponInfos@@YAXXZ
CWeaponInfo gWeaponInfos[80]; // 0xd164e8

// 0x775d90
CWeaponEffects::~CWeaponEffects() {}

// 0x7771c0
CWeaponInfo::~CWeaponInfo() {}

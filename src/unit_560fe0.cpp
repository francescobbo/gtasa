#include "Vector.h"
#include <windows.h>
#include "Placeable.h"
#include "Pool.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "Unk_56061a.h"
#include "RunningScript.h"

// Unit 0x560fe0-0x566000 (split from unit_56061a.cpp; start: low objmap boundary): player info (clear, skin, data).
class CUnk_56061a;

extern int gTimeInMs_562;                 // 0xc0fd74
extern char gPlayerIndex_562;             // 0xc100bc
extern char gPlayerInfos_562[][400];      // 0xc100d0
int Func_444000_562();                    // 0x444000
void RemoveModel_562(int id);             // 0x40a060
struct CPlayerInfo_562 {
    void Clear();
    void LoadPlayerSkin();
    CPlayerInfo_562* Ctor_5648d0(); // 0x5648d0
    void Func_561310();             // 0x561310
    void Func_5618d0(int a);        // 0x5618d0
    void Func_5626e0(int player);   // 0x5626e0
    void Func_561590(char on, float radius); // 0x561590
    int d[100];
};

// 0x561250
char CUnk_56061a::Func_561250() { return field_dc == 1; }

// 0x561260
char CUnk_56061a::Func_561260() { return field_dc == 2; }


extern char g_9e0c9c;          // 0x9e0c9c
extern char g_c3647b_561;      // 0xc3647b
extern char g_bfc485_561;      // 0xbfc485
extern char g_bd6f3d_561;      // 0xbd6f3d
extern unsigned char g_bfd4c7_561; // 0xbfd4c7 (the clock hour, judging by the once-per-change counter)
extern char g_c017fc;          // 0xc017fc
extern unsigned char g_c017fd; // 0xc017fd
struct CPad_561 {
    void Func_550480(int a, int b, int c); // 0x550480
    short Func_550550();                   // 0x550550
    short Func_550590();                   // 0x550590
    short Func_5509a0();                   // 0x5509a0
};
CPad_561* GetPad_561(int i);               // 0x550530
class CClass_949960 { public: char* Func_6cda20(const char* key); }; // 0x6cda20
extern CClass_949960 gText_949960;          // 0x949960
void ShowStatUpdate_561(const char* text, int, int, int); // 0x594cb0
float Func_56f540(unsigned short a0);       // 0x56f540
void Func_570810(int stat, float v);        // 0x570810
void DisplayStatUpdate_561(int how, int stat, float v); // 0x572370
// once per hour change while the player walks free: a counter (+0x144); past 48 it burns fat (stat 0x15)
// or muscle (0x17), else health (ped +0x540), with a one-time "NOTEAT" message
// 0x561310
void CPlayerInfo_562::Func_561310() {
    if (g_9e0c9c)
        return;
    static unsigned char lastHour = g_bfd4c7_561; // 0xc017fe
    char* b = (char*)this;
    b[0x146] = 0;
    if (*(short*)((char*)GetPad_561(0) + 0x10e) || g_c3647b_561 || g_bfc485_561 || g_bd6f3d_561 || Func_444000_562()
        || d[0x2c])
        return;
    CPed* ped = (CPed*)d[0];
    if (!ped || ped->field_fc)
        return;
    short& n = *(short*)(b + 0x144);
    if (g_bfd4c7_561 != lastHour) {
        if (n == 0)
            g_c017fd = 0;
        n++;
    }
    if (n <= 0x30)
        g_c017fc = 0;
    else {
        if (g_bfd4c7_561 == lastHour)
            return;
        ped->Func_60bd00(0x151, 0, 1.0f, 0, 0, 0);
        GetPad_561(0)->Func_550480(400, 0x6e, 0);
        b[0x146] = 1;
        if (!g_c017fc) {
            ShowStatUpdate_561(gText_949960.Func_6cda20("NOTEAT"), 1, 0, 1);
            g_c017fc = 1;
        } else {
            bool burnt = false;
            if (Func_56f540(0x15) > 0.0f) {
                Func_570810(0x15, 25.0f);
                DisplayStatUpdate_561(0, 0x15, 25.0f);
                burnt = true;
                if (!g_c017fd)
                    g_c017fd = (unsigned char)(n + 0x18);
            }
            if (Func_56f540(0x17) > 0.0f && (n > g_c017fd || !g_c017fd)) {
                Func_570810(0x17, 25.0f);
                DisplayStatUpdate_561(0, 0x17, 25.0f);
            } else if (!burnt)
                ped->field_540 = (float)(ped->field_540 - 2.0);
        }
    }
    if (g_bfd4c7_561 != lastHour)
        lastHour = g_bfd4c7_561;
}

// 0x561580
void CUnk_56061a::Func_561580(int a0) {}

struct CPedIntelligence_561 { void Func_61d810(int a, int b); }; // 0x61d810
struct CRadius_bff250 { void Func_549280(float x, float y, float z, float r); }; // 0x549280
extern CRadius_bff250 gObj_bff250;            // 0xbff250
void Func_57fea0();                            // 0x57fea0
void Func_552b40();                            // 0x552b40
void Func_57fb50(bool on);                     // 0x57fb50
void Func_57fba0(float x, float y, float z, float radius); // 0x57fba0
void Func_7697b0(float x, float y, float z, float r);      // 0x7697b0
void Func_76cc60();                            // 0x76cc60
void Func_45f6b0();                            // 0x45f6b0
void Func_45f6c0();                            // 0x45f6c0
// the player's (vehicle's) position
static inline CVector* PlayerPos_561(CPed* p) {
    CEntity* e = p;
    if ((p->field_46c & 0x100) && p->field_58c)
        e = (CEntity*)p->field_58c;
    return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
}
// switches the player's control mode on (clears the area around the player within radius) or off;
// flag names unknown, the bit pattern is the asm's
// 0x561590
void CPlayerInfo_562::Func_561590(char on, float radius) {
    CPlayerPed* ped = (CPlayerPed*)d[0];
    char* pad = ped->Func_6260e0();
    char* p1 = (char*)d[1];
    if (on) {
        p1[0x1e] |= 4;
        Func_57fea0();
        *(unsigned short*)(pad + 0x10e) |= 0x20;
        Func_552b40();
        ((CPed*)d[0])->field_40 |= 0x400000;
        ((CPed*)d[0])->field_40 |= 0x40000;
        ((CPed*)d[0])->field_40 |= 0x80000;
        ((CPed*)d[0])->field_40 |= 0x800000;
        ((CPed*)d[0])->field_40 |= 0x100000;
        ((CPed*)d[0])->field_40 |= 0x200000;
        *(unsigned*)(((CPed*)d[0])->m_playerData + 0x34) &= ~0x10u;
        ((CPlayerPed*)d[0])->Func_626cd0();
        if (*(float*)&d[7] < 0.0f)
            *(float*)&d[7] = 0.0f;
        ((CPedIntelligence_561*)((CPed*)d[0])->m_intelligence)->Func_61d810(1, 0);
        CVector* v = PlayerPos_561((CPed*)d[0]);
        gObj_bff250.Func_549280(v->x, v->y, v->z, radius);
        v = PlayerPos_561((CPed*)d[0]);
        Func_7697b0(v->x, v->y, v->z, 4000.0f);
        Func_76cc60();
        Func_57fb50(0);
        v = PlayerPos_561((CPed*)d[0]);
        Func_57fba0(v->x, v->y, v->z, radius);
        Func_45f6b0();
        ((CPlayerPed*)d[0])->Func_626880();
        return;
    }
    p1[0x1e] &= ~4;
    *(unsigned short*)(pad + 0x10e) &= 0xffdf;
    ((CPed*)d[0])->field_40 &= ~0x400000u;
    ((CPed*)d[0])->field_40 &= ~0x40000u;
    ((CPed*)d[0])->field_40 &= ~0x80000u;
    ((CPed*)d[0])->field_40 &= ~0x800000u;
    ((CPed*)d[0])->field_40 &= ~0x100000u;
    ((CPed*)d[0])->field_40 &= ~0x200000u;
    *(unsigned*)(((CPed*)d[0])->m_playerData + 0x34) |= 0x10;
    Func_57fb50(1);
    Func_45f6c0();
}

extern float gTimeStep_561;   // 0xc0fd50
extern char g_c007a2_561;     // 0xc007a2
extern float g_ccef30_561;    // 0xccef30
struct CCamera_561 { float Func_5173f0(); }; // 0x5173f0 (a float of the active cam: used as the fov)
extern CCamera_561 gCamera_bfc448; // 0xbfc448
extern CMatrix* gCameraMatrix_bfc45c; // 0xbfc45c
extern CVector gCameraPlacement_bfc44c; // 0xbfc44c
void Func_517000(CCamera_561* cam, float f); // 0x517000
extern CVector gCamRight_bfcdbc; // 0xbfcdbc
extern CVector gCamFront_bfcdcc; // 0xbfcdcc
extern CVector gCamUp_bfcddc;    // 0xbfcddc
extern CVector gCamPos_bfcdec;   // 0xbfcdec
struct CCrosshair_561 { char on; float x, y; void Func_561a10(int player, CPad_561* pad); };
// a crosshair moved by the pad; on fire, a camera weapon (type 0x1f, 5000 shots) fires from the
// camera through it (the ped's +0x470 bit 25 is cleared meanwhile)
unsigned Func_41cbe0_561();                     // 0x41cbe0
struct CCamera_5618 { float Func_521af0(int a); }; // 0x521af0
extern CCamera_5618 gCamera_5618;                 // 0xbfc448
void RequestModel_561(int id, int flags);       // 0x408b00
// model 0x173 (requested) while the player is in a vehicle of +0x594 type 3 / 4 high enough above 0x521af0,
// with a 5 s hold in +0x18c; removed again otherwise
// 0x5618d0
void CPlayerInfo_562::Func_5618d0(int a) {
    if (!Func_444000_562()) {
        if ((char)a) {
            char* p = (char*)d[0];
            char* v;
            if (p && (*(unsigned*)(p + 0x46c) & 0x100) && (v = *(char**)(p + 0x58c)) != 0
                && (*(int*)(v + 0x594) == 4 || *(int*)(v + 0x594) == 3)) {
                unsigned dt = Func_41cbe0_561();
                if (dt < (unsigned)d[99])
                    d[99] -= dt;
                else {
                    float* pos = *(char**)(v + 0x14) ? (float*)(*(char**)(v + 0x14) + 0x30) : (float*)(v + 4);
                    double z = pos[2];
                    if (z - gCamera_5618.Func_521af0(0) <= 50.0)
                        d[99] = 0;
                    else
                        d[99] = 5000;
                }
            }
            if (d[99]) {
                RequestModel_561(0x173, 4);
                *((char*)this + 0x188) = 1;
                return;
            }
        }
    } else if ((char)a)
        return;
    if (*((char*)this + 0x188)) {
        RemoveModel_562(0x173);
        *((char*)this + 0x188) = 0;
        d[99] = 0;
    }
}

// 0x561a10
void CCrosshair_561::Func_561a10(int player, CPad_561* pad) {
    if (!on)
        return;
    float step = gTimeStep_561;
    x = pad->Func_550550() * step / 3000.0 + x;
    step = gTimeStep_561;
    if (g_c007a2_561)
        y = pad->Func_550590() * step / 3000.0 + y;
    else {
        double old = y;
        y = (float)(old - pad->Func_550590() * step / 3000.0);
    }
    if (0.9 < x)
        x = 0.9f;
    if (x < -0.9)
        x = -0.9f;
    if (0.9 < y)
        y = 0.9f;
    if (y < -0.9)
        y = -0.9f;
    if (!pad->Func_5509a0())
        return;
    Func_517000(&gCamera_bfc448, 0.2f);
    float t = tanf((float)(gCamera_bfc448.Func_5173f0() * 0.0174532924 * 0.5));
    float s = t * y / g_ccef30_561;
    CVector up = {s * gCamUp_bfcddc.x, gCamUp_bfcddc.y * s, s * gCamUp_bfcddc.z};
    t = tanf((float)(gCamera_bfc448.Func_5173f0() * 0.0174532924 * 0.5));
    float xx = x;
    CVector r = {xx * gCamRight_bfcdbc.x, gCamRight_bfcdbc.y * xx, xx * gCamRight_bfcdbc.z};
    CVector r2 = {r.x * t, r.y * t, t * r.z};
    CVector f = {gCamFront_bfcdcc.x - r2.x, gCamFront_bfcdcc.y - r2.y, gCamFront_bfcdcc.z - r2.z};
    CVector dir = {f.x - up.x, f.y - up.y, f.z - up.z};
    CVector target = {(float)(dir.x * 200.0) + gCamPos_bfcdec.x, (float)(dir.y * 200.0) + gCamPos_bfcdec.y,
                      gCamPos_bfcdec.z + (float)(dir.z * 200.0)};
    CWeapon w(0x1f, 5000);
    CVector src = gCameraMatrix_bfc45c ? gCameraMatrix_bfc45c->pos : gCameraPlacement_bfc44c;
    char* ped = *(char**)gPlayerInfos_562[player];
    unsigned saved = *(unsigned*)(ped + 0x470);
    *(unsigned*)(ped + 0x470) = saved & 0xfdffffff;
    w.Func_772e30((CEntity*)*(char**)gPlayerInfos_562[player], &src, &src, 0, &target, 0, 1, 1);
    ped = *(char**)gPlayerInfos_562[player];
    *(unsigned*)(ped + 0x470) ^= ((((saved >> 25) & 1) << 25) ^ *(unsigned*)(ped + 0x470)) & 0x2000000;
}

float GetStatModifier_562(int which); // 0x570260
// the player ped's data (CPed +0x480; a copy lives at CPlayerInfo +4); name ours, fields by offset
struct CPlayerPedData_562 {
    void Func_562070();
    char d[0xac];
};
// resets the player ped data (two values from the stat modifiers 7 and 8)
// 0x562070
void CPlayerPedData_562::Func_562070() {
    *(int*)(d + 0x8) = 0;
    *(float*)(d + 0xc) = 0.0f;
    *(float*)(d + 0x10) = 0.0f;
    *(float*)(d + 0x14) = 0.0f;
    *(int*)(d + 0x24) = 0;
    *(float*)(d + 0x2c) = 0.0f;
    *(short*)(d + 0x20) = 0;
    *(float*)(d + 0x50) = 0.0f;
    *(int*)(d + 0x30) = 0;
    *(float*)(d + 0x54) = 0.0f;
    *(int*)(d + 0x28) = 0;
    *(float*)(d + 0x58) = 0.0f;
    *(int*)(d + 0x3c) = 0;
    *(float*)(d + 0x64) = 0.0f;
    *(unsigned*)(d + 0x40) = 0x63000000;
    *(float*)(d + 0x68) = 0.0f;
    *(int*)(d + 0x6c) = 0;
    CVector zero = {0.0f, 0.0f, 0.0f};
    *(CVector*)(d + 0x74) = zero;
    *(int*)(d + 0x70) = 0;
    *(int*)(d + 0x80) = 0;
    *(short*)(d + 0x84) = 0;
    *(char*)(d + 0x86) = 0;
    *(int*)(d + 0x88) = 0;
    *(unsigned*)(d + 0x34) = *(unsigned*)(d + 0x34) & 0xfffff7b0 | 0x1010;
    *(short*)(d + 0x8c) = 0x100;
    *(float*)(d + 0x18) = GetStatModifier_562(7);
    *(float*)(d + 0x1c) = 0.0f;
    *(float*)(d + 0x44) = GetStatModifier_562(8);
    *(unsigned*)(d + 0x34) &= ~0x80u;
    *(int*)(d + 0x94) = 0;
    *(int*)(d + 0x98) = 0;
    *(int*)(d + 0xa4) = 0;
    *(int*)(d + 0xa8) = 0;
    *(unsigned*)(d + 0xa0) = 0x80000000;
    *(int*)(d + 0x9c) = -1;
}

// resets the player info (ped, vehicle, money, stats, timers); a loaded parachute model goes away
// 0x562170
void CPlayerInfo_562::Clear() {
    d[0] = 0;
    d[0x2c] = 0;
    if (d[0x2d]) {
        *(unsigned*)(d[0x2d] + 0x40) &= 0xfbffffff;
        d[0x2d] = 0;
    }
    *(float*)&d[0x4d] = 1.0f;
    d[0x2f] = 0;
    d[0x2e] = 0;
    *(short*)&d[0x4c] = 0;
    d[0x37] = 0;
    *(short*)&d[0x35] = 0;
    d[0x33] = 0;
    d[0x3f] = 0;
    d[0x42] = 0;
    d[0x34] = gTimeInMs_562;
    d[0x44] = 0;
    d[0x30] = 0;
    d[0x47] = 0;
    d[0x31] = 3;
    d[0x49] = 0;
    d[0x39] = 0;
    d[0x4b] = 0;
    d[0x3a] = 0;
    d[0x3b] = 0;
    d[0x3d] = 0;
    d[0x3c] = 0;
    d[0x3e] = 0;
    d[0x40] = 0;
    d[0x41] = 0;
    d[0x43] = 0;
    d[0x45] = 0;
    d[0x46] = 0;
    d[0x48] = 0;
    d[0x4a] = 0;
    *(short*)&d[0x53] = 0;
    *((char*)this + 0x14e) = 0;
    *(int*)((char*)this + 0x14f) = 0x6464;
    *((char*)this + 0x153) = 1;
    d[0x4e] = 0;
    d[0x4f] = 0;
    d[0x50] = 0;
    *(short*)(gPlayerInfos_562[(unsigned char)gPlayerIndex_562] + 0x144) = 0;
    d[0x52] = 0;
    *(short*)((char*)this + 0x156) = 1;
    *(char*)&d[0x55] = 0;
    *(char*)&d[0x56] = 0;
    d[99] = 0;
    if (*(char*)&d[0x62]) {
        Func_444000_562();
        if (*(char*)&d[0x62]) {
            RemoveModel_562(0x173);
            *(char*)&d[0x62] = 0;
            d[99] = 0;
        }
    }
}

void  RwTextureDestroy_562(void* t);         // 0x828060
void* GetPlayerSkinTexture_562(const char* name); // 0x73e970
// the player skin texture from the skin name (+0x164)
// 0x5625d0
void CPlayerInfo_562::LoadPlayerSkin() {
    void*& t = *(void**)((char*)this + 0x184);
    if (t) {
        RwTextureDestroy_562(t);
        t = 0;
    }
    t = GetPlayerSkinTexture_562((char*)this + 0x164);
}

struct CWantedInit_564 {
    void Func_57b490(); // 0x57b490
};
struct CClothesDesc_564 {
    void Construct();   // 0x5bbeb0
    void Init();        // 0x5bb5f0
};
extern char gPoliceScannerVtbl_8a9000[];         // 0x8a9000: CAEPoliceScannerAudioEntity (RTTI)
struct CPlayerData_564 { char* wanted; char* clothes; void Construct(); };
// player data: creates the wanted object (0x29c, police scanner audio entity at +0x21c) and the
// clothes description (0x78) if missing, then resets both. Behavioural (no EH frame).
extern char gScriptsOff_562;     // 0xabaa48 (1: skip)
extern unsigned g_c0fd40_562;     // 0xc0fd40 frame counter
extern unsigned gPrevTimeInMs_562; // 0xc0fd6c
extern int gCurrArea_562;        // 0xbffbe4
extern char g_9400d8;            // 0x9400d8
extern char g_9400d9;            // 0x9400d9
extern CVector gLastPos_c0188c;  // 0xc0188c
void IncrementStat_562(unsigned short stat, float v); // 0x572cd0
bool Func_469de0_562();          // 0x469de0
bool Func_760870();              // 0x760870
bool Func_760880();              // 0x760880
float* FindPlayerCoors_562(float* out, int player); // 0x560ce0
struct CPadB_562 {
    bool Func_5510a0();  // 0x5510a0
    bool Func_550b30();  // 0x550b30
    bool Func_550ae0();  // 0x550ae0
    short Func_550650(); // 0x550650
    short Func_550e10(); // 0x550e10
};
struct CPedIntelligence_562 {
    void* Func_61d410(); // 0x61d410
    void* Func_61d4b0(); // 0x61d4b0
};
struct CNodeRef_562 {
    CNodeRef_562() {}
    unsigned short area, node;
};
struct CPathFind_562 {
    float Func_452b10(float x, float y); // 0x452b10
    CNodeRef_562 Func_453020(CVector pos, unsigned char type, float maxDist, bool a3, bool a4, bool a5, bool a6, bool a7); // 0x453020
};
extern CPathFind_562 gPaths_562; // 0x9e6a90
// per-frame player update. Written for the on-foot path; the parts that only run in a vehicle, on the
// enter/exit button or while 0xdd is set are left out (gta_missing_at at their original address).
// 0x5626e0
void CPlayerInfo_562::Func_5626e0(int player) {
    if (gScriptsOff_562 == 1)
        return;
    char* b = (char*)this;
    CPad_561* pad = GetPad_561(player);
    CPed* ped = (CPed*)d[0];
    char* veh;
    if (b[0xd4] && (ped->field_46c & 0x100) && (veh = (char*)ped->field_58c,
            *(short*)(veh + 0x22) == 0x1a4 || *(short*)(veh + 0x22) == 0x1b6)
        && *(CPed**)(veh + 0x460) == ped && *(unsigned char*)(veh + 0x484) > 0) {
        unsigned dt = gTimeInMs_562 - d[0x33];
        if (dt >= 1000) {
            d[0x2e] += dt / 1000;
            d[0x33] = dt / 1000 * 1000 + d[0x33];
        }
    } else
        d[0x33] = gTimeInMs_562;

    ped = (CPed*)d[0];
    if ((ped->field_46c & 0x100) && ped->field_58c)
        gta_missing_at(0x5627ce, "CPlayerInfo 0x5626e0: vehicle stunt stats");
    d[0x3e] = 0;
    d[0x40] = 0;
    d[0x41] = 0;
    d[0x43] = 0;
    d[0x45] = 0;

    Func_561310();
    if (d[0x2f] != d[0x2e]) {
        int diff = d[0x2e] - d[0x2f];
        int a = diff < 0 ? -diff : diff;
        int step;
        if (a > 100000)
            step = 12345;
        else if (a > 10000)
            step = 1234;
        else if (a > 1000)
            step = 123;
        else
            step = a <= 50 ? 1 : 42;
        d[0x2f] = diff < 0 ? d[0x2f] - step : d[0x2f] + step;
    }
    ((CPed*)d[0])->field_544 = GetStatModifier_562(9);
    b[0x14f] = (char)(int)((CPed*)d[0])->field_544;
    if ((((CPed*)d[0])->field_46c & 0x100) && !(Func_56f540(0xdf) < 400.0))
        Func_5618d0(1);
    else if (b[0x188]) {
        Func_444000_562();
        if (b[0x188]) {
            RemoveModel_562(0x173);
            b[0x188] = 0;
            d[0x63] = 0;
        }
    }
    if (!(g_c0fd40_562 & 0xf)) {
        char* e = (char*)d[0];
        if (*(unsigned*)(e + 0x46c) & 0x100)
            e = *(char**)(e + 0x58c);
        CVector* p = *(CMatrix**)(e + 0x14) ? &(*(CMatrix**)(e + 0x14))->pos : (CVector*)(e + 4);
        *(float*)&d[0x4d] = gPaths_562.Func_452b10(p->x, p->y);
    }
    {
        float f = (float)((*(float*)&d[0x4d] - 1.0f) * 0.6000000238418579 + 1.0f);
        *(float*)&d[0x4d] = f;
        if (f < 0.5)
            f = 0.5f;
        *(float*)&d[0x4d] = f;
        if (!(f <= 1.4500000476837158))
            f = 1.45f;
        *(float*)&d[0x4d] = f;
    }

    CPadB_562* padB = (CPadB_562*)pad;
    ped = (CPed*)d[0];
    if (!padB->Func_5510a0() && (ped->field_474 & 0x4000000) && !(*(unsigned char*)&ped->field_478 & 2)
        && (padB->Func_550b30() || (b[0xd5] && padB->Func_550ae0() && (((CPed*)d[0])->field_46c & 0x100))))
        gta_missing_at(0x563249, "CPlayerInfo 0x5626e0: enter/exit vehicle button");
    b[0xd5] = 0;

    if (b[0xdd])
        gta_missing_at(0x563a24, "CPlayerInfo 0x5626e0: 0xdd fade/restart part");

    char* cur;
    if (!(g_c0fd40_562 & 0x1f)) {
        cur = *(char**)gPlayerInfos_562[(unsigned char)gPlayerIndex_562];
        if (cur && (*(unsigned*)(cur + 0x46c) & 0x100) && *(char**)(cur + 0x58c)
            && (((CPed*)d[0])->field_46c & 0x100))
            gta_missing_at(0x563bc9, "CPlayerInfo 0x5626e0: upside-down vehicle check");
        d[0x3c] = 0;
    }
    cur = *(char**)gPlayerInfos_562[(unsigned char)gPlayerIndex_562];
    if (cur && (*(unsigned*)(cur + 0x46c) & 0x100) && *(char**)(cur + 0x58c))
        gta_missing_at(0x563ec9, "CPlayerInfo 0x5626e0: vehicle distance stats");
    if (0.0f < *(float*)(cur + 0xd4)) {
        CPedIntelligence_562* in = (CPedIntelligence_562*)((CPed*)d[0])->m_intelligence;
        if (in->Func_61d410()) {
            if (((CPadB_562*)GetPad_561(0))->Func_550650() || ((CPadB_562*)GetPad_561(0))->Func_550e10())
                IncrementStat_562(0x1a, *(float*)(*(char**)gPlayerInfos_562[(unsigned char)gPlayerIndex_562] + 0xd4));
        } else if (((CPedIntelligence_562*)((CPed*)d[0])->m_intelligence)->Func_61d4b0())
            IncrementStat_562(0xad, (float)(gTimeStep_561 * 16.0));
        else
            IncrementStat_562(3, *(float*)(*(char**)gPlayerInfos_562[(unsigned char)gPlayerIndex_562] + 0xd4));
    }

    char* pd = ((CPed*)d[0])->m_playerData ? *(char**)((CPed*)d[0])->m_playerData : 0;
    if (!*(int*)(pd + 0x2c) || Func_469de0_562())
        *(float*)&d[0x52] = 0.0f;
    else {
        float target = 0.0f;
        if (gTimeInMs_562 / 20000 != gPrevTimeInMs_562 / 20000) {
            CVector p, q;
            FindPlayerCoors_562(&p.x, -1);
            CVector dv = {gLastPos_c0188c.x - p.x, gLastPos_c0188c.y - p.y, gLastPos_c0188c.z - p.z};
            float dist = sqrtf(dv.x * dv.x + dv.y * dv.y + dv.z * dv.z);
            g_9400d9 = 0;
            if (!(dist < 10.0f))
                g_9400d9 = 1;
            gLastPos_c0188c = *(CVector*)FindPlayerCoors_562(&p.x, -1);
            CVector pos = *(CVector*)FindPlayerCoors_562(&q.x, -1);
            CNodeRef_562 n = gPaths_562.Func_453020(pos, 0, 60.0f, 1, 0, 0, 0, 0);
            g_9400d8 = n.area != 0xffff;
        }
        pd = ((CPed*)d[0])->m_playerData ? *(char**)((CPed*)d[0])->m_playerData : 0;
        switch (*(int*)(pd + 0x2c)) {
        case 1: target = 31.0f; break;
        case 2: target = 62.0f; break;
        case 3: target = 125.0f; break;
        case 4: target = 250.0f; break;
        case 5: target = 500.0f; break;
        case 6: target = 1000.0f; break;
        }
        float delta = (target - *(float*)&d[0x52]) * (float)(gTimeStep_561 / 10000.0);
        if (delta < 0.0f
            || (g_9400d9 && g_9400d8 && !Func_760870() && !Func_760880() && gCurrArea_562 == 0))
            *(float*)&d[0x52] += delta;
    }
    ((CCrosshair_561*)(b + 0x158))->Func_561a10(player, pad);
    if (d[0x2e] >= 999999999)
        d[0x2e] = 999999999;
    if (d[0x2f] >= 999999999)
        d[0x2f] = 999999999;
}

// 0x564830
void CPlayerData_564::Construct() {
    if (!wanted) {
        char* w = (char*)::operator new(0x29c);
        if (w) {
            *(int*)(w + 0x22c) = 0;
            *(char**)(w + 0x21c) = gPoliceScannerVtbl_8a9000;
        }
        wanted = w;
    }
    ((CWantedInit_564*)wanted)->Func_57b490();
    if (!clothes) {
        char* c = (char*)::operator new(0x78);
        if (c)
            ((CClothesDesc_564*)c)->Construct();
        clothes = c;
    }
    ((CClothesDesc_564*)clothes)->Init();
}

// the player info ctor: its ped data (+4) reset, then a few own fields
// 0x5648d0
CPlayerInfo_562* CPlayerInfo_562::Ctor_5648d0() {
    d[1] = 0;
    d[2] = 0;
    d[0x13] = 0;
    d[0x14] = 0;
    ((CPlayerPedData_562*)&d[1])->Func_562070();
    d[0x19] = 0;
    d[0x26] = 0;
    d[0x27] = 0;
    d[0x29] = (int)0x80000000;
    d[0x61] = 0;
    *((char*)this + 0x188) = 0;
    d[0x63] = 0;
    return this;
}

// 0x564930
bool CUnk_56061a::Func_564930(int a0) { return field_4[a0].free; }

// 0x564970
bool CUnk_56061a::Func_564970(int a0) { return field_4[a0].free; }

// 0x564990
void CUnk_56061a_4::Func_564990(int a0, char a1) {
    if (a1) {
        field_4[a0] |= 128;
        return;
    }
    field_4[a0] &= 127;
}

// 0x5649c0
void CUnk_56061a::Func_5649c0(int a0, char a1) { field_4[a0].id = a1; }

// 0x5649e0
bool CUnk_56061a::Func_5649e0(int a0) { return field_4[a0].free; }

// 0x564a00
void CUnk_56061a_4::Func_564a00(int a0, char a1) {
    if (a1) {
        field_4[a0] |= 128;
        return;
    }
    field_4[a0] &= 127;
}

// 0x564a30
void CUnk_56061a::Func_564a30(int a0, char a1) { field_4[a0].id = a1; }

// 0x564a50
bool CUnk_56061a::Func_564a50(int a0) { return field_4[a0].free; }

// 0x564a70
void CUnk_56061a_4::Func_564a70(int a0, char a1) {
    if (a1) {
        field_4[a0] |= 128;
        return;
    }
    field_4[a0] &= 127;
}

// 0x564aa0
void CUnk_56061a::Func_564aa0(int a0, char a1) { field_4[a0].id = a1; }

// 0x564ac0
void CUnk_56061a_4::Func_564ac0(int a0, char a1) {
    if (a1) {
        field_4[a0] |= 128;
        return;
    }
    field_4[a0] &= 127;
}

// 0x564af0
void CUnk_56061a::Func_564af0(int a0, char a1) { field_4[a0].id = a1; }

// 0x564b10
void CUnk_56061a_4::Func_564b10(int a0, char a1) {
    if (a1) {
        field_4[a0] |= 128;
        return;
    }
    field_4[a0] &= 127;
}

// 0x564b40
void CUnk_56061a::Func_564b40(int a0, char a1) { field_4[a0].id = a1; }

// 0x564b60
bool CUnk_56061a::Func_564b60(int a0) { return field_4[a0].free; }

// 0x564b80
void CUnk_56061a_4::Func_564b80(int a0, char a1) {
    if (a1) {
        field_4[a0] |= 128;
        return;
    }
    field_4[a0] &= 127;
}

// 0x564bb0
void CUnk_56061a::Func_564bb0(int a0, char a1) { field_4[a0].id = a1; }

// 0x564bd0
bool CUnk_56061a::Func_564bd0(int a0) { return field_4[a0].free; }

// 0x564bf0
void CUnk_56061a_4::Func_564bf0(int a0, char a1) {
    if (a1) {
        field_4[a0] |= 128;
        return;
    }
    field_4[a0] &= 127;
}

// 0x564c20
void CUnk_56061a::Func_564c20(int a0, char a1) { field_4[a0].id = a1; }

// 0x564c40
bool CUnk_56061a::Func_564c40(int a0) { return field_4[a0].free; }

// 0x564c60
void CUnk_56061a_4::Func_564c60(int a0, char a1) {
    if (a1) {
        field_4[a0] |= 128;
        return;
    }
    field_4[a0] &= 127;
}

// 0x564c90
void CUnk_56061a::Func_564c90(int a0, char a1) { field_4[a0].id = a1; }

// 0x564cb0
bool CUnk_56061a::Func_564cb0(int a0) { return field_4[a0].free; }

// 0x564cd0
void CUnk_56061a_4::Func_564cd0(int a0, char a1) {
    if (a1) {
        field_4[a0] |= 128;
        return;
    }
    field_4[a0] &= 127;
}

// 0x564d00
void CUnk_56061a::Func_564d00(int a0, char a1) { field_4[a0].id = a1; }

#include "Vector.h"
#include "Text.h"
#include "EventGroup.h"
#include "Camera.h"
#include "Pad.h"
#include <windows.h>
#include "PlayerPed.h"
#include "Vehicle.h"
#include "PlayerInfo.h"
#include "Pool.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "Unk_56061a.h"
#include "RunningScript.h"
#include "Task.h"
#include "tasks/TaskComplexClasses.h"
#include "events/EventClasses.h"
#include "PedIntelligence.h"

// Unit 0x560fe0-0x566000 (split from unit_56061a.cpp; start: low objmap boundary): player info (clear, skin, data).

extern int gTimeInMs_562;    // 0xc0fd74
extern char gPlayers[][400]; // 0xc100d0
extern char g_9e0c01;        // 0x9e0c01
extern CPlaceable gCamera;   // 0xbfc448

static const CVector* MapEntityPosition(char* entity) {
    char* matrix = *(char**)(entity + 0x14);
    return (const CVector*)(matrix ? matrix + 0x30 : entity + 4);
}

extern CVector gMapFallbackPosition; // 0xc0187c

// 0x560fe0
const CVector* FindMapPlayerPosition(int player) {
    if (g_9e0c01)
        return gCamera.m_matrix ? &gCamera.m_matrix->pos : (CVector*)&gCamera.m_placement;
    char* entity = *(char**)(gPlayers[player] + 0xb0);
    if (entity)
        return MapEntityPosition(entity);
    const int index = player < 0 ? (unsigned char)gPlayerIndex : player;
    char* ped = *(char**)gPlayers[index];
    if (ped && (*(unsigned*)(ped + 0x46c) & 0x100)) {
        char* vehicle = *(char**)(ped + 0x58c);
        if (vehicle)
            return MapEntityPosition(vehicle);
    }
    ped = *(char**)gPlayers[player];
    return ped ? MapEntityPosition(ped) : &gMapFallbackPosition;
}

int Func_444000();                // 0x444000
void SetModelIsDeletable(int id); // 0x40a060
struct CPlayerInfo_562 {
    void Clear();
    void LoadPlayerSkin();
    CPlayerInfo_562* Ctor_5648d0(); // 0x5648d0
    void Func_561310();             // 0x561310
    void DestroyTexture();
    void Func_5618d0(int a); // 0x5618d0
    void Func_561d40(int player);
    void Func_5626e0(int player);            // 0x5626e0
    void Func_561590(char on, float radius); // 0x561590
    __declspec(noinline) void Func_5619e0(); // 0x5619e0
    __declspec(noinline) void Func_5622f0(struct CPtrNode_562** list, CPed* ped, float x0, float y0, float x1, float y1,
                                          float* bestScore, CVehicle** best); // 0x5622f0
    void EnterExitButton_562(CPed* ped, int player);
    int d[97];
    void* field_184; // +0x184 skin texture (DestroyPlayerSkinTexture / RwTextureDestroy)
    int d_188[2];
};

// 0x561d40
void CPlayerInfo_562::Func_561d40(int) {
    // The caller passes the aiming overlay at player-info +0x158.
    if (*(const unsigned char*)this)
        gta_missing_at(0x561d52, "draw the enabled player aiming overlay");
}

// 0x561250
char CPlayerInfo::IsWasted() { return m_nPlayerState == 1; }

// 0x561260
char CPlayerInfo::IsBusted() { return m_nPlayerState == 2; }

extern char g_9e0c9c;                                 // 0x9e0c9c
extern char g_c3647b;                                 // 0xc3647b
extern char g_bfc485;                                 // 0xbfc485
extern char g_bd6f3d;                                 // 0xbd6f3d
extern unsigned char gClockHours;                     // 0xbfd4c7 (the clock hour, judging by the once-per-change counter)
extern char g_c017fc;                                 // 0xc017fc
extern unsigned char g_c017fd;                        // 0xc017fd
CPad* GetPad(int i);                                  // 0x550530
extern CText gText;                                   // 0x949960
void SetHelpMessage(const char* text, int, int, int); // 0x594cb0
float GetStatValue(unsigned short a0);                // 0x56f540
void DecrementStat(int stat, float v);                // 0x570810
void DisplayStatUpdate(int how, int stat, float v);   // 0x572370
// once per hour change while the player walks free: a counter (+0x144); past 48 it burns fat (stat 0x15)
// or muscle (0x17), else health (ped +0x540), with a one-time "NOTEAT" message
// 0x561310
void CPlayerInfo_562::Func_561310() {
    if (g_9e0c9c)
        return;
    static unsigned char lastHour = gClockHours; // 0xc017fe
    char* b = (char*)this;
    b[0x146] = 0;
    if ((GetPad(0))->field_10e || g_c3647b || g_bfc485 || g_bd6f3d || Func_444000() || d[0x2c])
        return;
    CPed* ped = (CPed*)d[0];
    if (!ped || ped->m_attachedTo)
        return;
    short& n = (*(short*)&this->d[81]);
    if (gClockHours != lastHour) {
        if (n == 0)
            g_c017fd = 0;
        n++;
    }
    if (n <= 0x30)
        g_c017fc = 0;
    else {
        if (gClockHours == lastHour)
            return;
        ped->Say(0x151, 0, 1.0f, 0, 0, 0);
        GetPad(0)->StartShake(400, 0x6e, 0);
        b[0x146] = 1;
        if (!g_c017fc) {
            SetHelpMessage(gText.Get("NOTEAT"), 1, 0, 1);
            g_c017fc = 1;
        } else {
            bool burnt = false;
            if (GetStatValue(0x15) > 0.0f) {
                DecrementStat(0x15, 25.0f);
                DisplayStatUpdate(0, 0x15, 25.0f);
                burnt = true;
                if (!g_c017fd)
                    g_c017fd = (unsigned char)(n + 0x18);
            }
            if (GetStatValue(0x17) > 0.0f && (n > g_c017fd || !g_c017fd)) {
                DecrementStat(0x17, 25.0f);
                DisplayStatUpdate(0, 0x17, 25.0f);
            } else if (!burnt)
                ped->field_540 = (float)(ped->field_540 - 2.0);
        }
    }
    if (gClockHours != lastHour)
        lastHour = gClockHours;
}

// 0x561580
void CPlayerInfo::Func_561580(char* v) {}

struct CPedIntelligence_561 {
    void Func_61d810(int a, int b); // 0x61d810
};
struct CRadius_bff250 {
    void Func_549280(float x, float y, float z, float r); // 0x549280
};
extern CRadius_bff250 gFireManager;                        // 0xbff250
void Func_57fea0();                                        // 0x57fea0
void Func_552b40();                                        // 0x552b40
void Func_57fb50(bool on);                                 // 0x57fb50
void Func_57fba0(float x, float y, float z, float radius); // 0x57fba0
void Func_7697b0(float x, float y, float z, float r);      // 0x7697b0
void Func_76cc60();                                        // 0x76cc60
void Func_45f6b0();                                        // 0x45f6b0
void Func_45f6c0();                                        // 0x45f6c0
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
    CPad* pad = ped->GetPad();
    char* p1 = (char*)d[1];
    if (on) {
        p1[0x1e] |= 4;
        Func_57fea0();
        (*(unsigned short*)&pad->field_10e) |= 0x20;
        Func_552b40();
        ((CPed*)d[0])->m_physicalFlags |= 0x400000;
        ((CPed*)d[0])->m_physicalFlags |= 0x40000;
        ((CPed*)d[0])->m_physicalFlags |= 0x80000;
        ((CPed*)d[0])->m_physicalFlags |= 0x800000;
        ((CPed*)d[0])->m_physicalFlags |= 0x100000;
        ((CPed*)d[0])->m_physicalFlags |= 0x200000;
        (((CPed*)d[0])->m_playerData)->m_nPlayerFlags &= ~0x10u;
        ((CPlayerPed*)d[0])->Func_626cd0();
        if (*(float*)&d[7] < 0.0f)
            *(float*)&d[7] = 0.0f;
        ((CPedIntelligence_561*)((CPed*)d[0])->m_intelligence)->Func_61d810(1, 0);
        CVector* v = PlayerPos_561((CPed*)d[0]);
        gFireManager.Func_549280(v->x, v->y, v->z, radius);
        v = PlayerPos_561((CPed*)d[0]);
        Func_7697b0(v->x, v->y, v->z, 4000.0f);
        Func_76cc60();
        Func_57fb50(0);
        v = PlayerPos_561((CPed*)d[0]);
        Func_57fba0(v->x, v->y, v->z, radius);
        Func_45f6b0();
        ((CPlayerPed*)d[0])->ClearWeaponTarget();
        return;
    }
    p1[0x1e] &= ~4;
    (*(unsigned short*)&pad->field_10e) &= 0xffdf;
    ((CPed*)d[0])->m_physicalFlags &= ~0x400000u;
    ((CPed*)d[0])->m_physicalFlags &= ~0x40000u;
    ((CPed*)d[0])->m_physicalFlags &= ~0x80000u;
    ((CPed*)d[0])->m_physicalFlags &= ~0x800000u;
    ((CPed*)d[0])->m_physicalFlags &= ~0x100000u;
    ((CPed*)d[0])->m_physicalFlags &= ~0x200000u;
    (((CPed*)d[0])->m_playerData)->m_nPlayerFlags |= 0x10;
    Func_57fb50(1);
    Func_45f6c0();
}

extern float gTimeStep;                  // 0xc0fd50
extern char g_c007a2;                    // 0xc007a2
extern float g_ccef30;                   // 0xccef30
extern CCamera gCamera_bfc448;           // 0xbfc448
extern CMatrix* gCamMatrix;              // 0xbfc45c
extern CVector gCamPos;                  // 0xbfc44c
void Func_517000(CCamera* cam, float f); // 0x517000
extern CVector gCamMatrix_bfcdbc;        // 0xbfcdbc
extern CVector gCamFront_bfcdcc;         // 0xbfcdcc
extern CVector gCamUp_bfcddc;            // 0xbfcddc
extern CVector gCamPos_bfcdec;           // 0xbfcdec
struct CCrosshair_561 {
    char on;
    float x, y;
    void Func_561a10(int player, CPad* pad);
};
// a crosshair moved by the pad; on fire, a camera weapon (type 0x1f, 5000 shots) fires from the
// camera through it (the ped's +0x470 bit 25 is cleared meanwhile)
unsigned DrivingStatFrameTime();      // 0x41cbe0
extern CCamera gCamera_5618;          // 0xbfc448
void RequestModel(int id, int flags); // 0x408b00
// model 0x173 (requested) while the player is in a vehicle of +0x594 type 3 / 4 high enough above 0x521af0,
// with a 5 s hold in +0x18c; removed again otherwise
int DestroyPlayerSkinTexture(void* texture); // 0x828060

// 0x561830
void CPlayerInfo_562::DestroyTexture() {
    void*& texture = this->field_184;
    if (texture) {
        DestroyPlayerSkinTexture(texture);
        texture = 0;
    }
}

// 0x5618d0
void CPlayerInfo_562::Func_5618d0(int a) {
    if (!Func_444000()) {
        if ((char)a) {
            char* p = (char*)d[0];
            char* v;
            if (p && (*(unsigned*)(p + 0x46c) & 0x100) && (v = *(char**)(p + 0x58c)) != 0 && (*(int*)(v + 0x594) == 4 || *(int*)(v + 0x594) == 3)) {
                unsigned dt = DrivingStatFrameTime();
                if (dt < (unsigned)d_188[1])
                    d_188[1] -= dt;
                else {
                    float* pos = *(char**)(v + 0x14) ? (float*)(*(char**)(v + 0x14) + 0x30) : (float*)(v + 4);
                    double z = pos[2];
                    if (z - gCamera_5618.Func_521af0(0) <= 50.0)
                        d_188[1] = 0;
                    else
                        d_188[1] = 5000;
                }
            }
            if (d_188[1]) {
                RequestModel(0x173, 4);
                *((char*)this + 0x188) = 1;
                return;
            }
        }
    } else if ((char)a)
        return;
    if (*((char*)this + 0x188)) {
        SetModelIsDeletable(0x173);
        *((char*)this + 0x188) = 0;
        d_188[1] = 0;
    }
}

extern char g_95e5ac_561; // 0x95e5ac
// with the +0x18c field set and 0x95e5ac == 1: weapon 0x2e (1 round) for the ped, also stored at ped +0x70c
// 0x5619e0
void CPlayerInfo_562::Func_5619e0() {
    if ((unsigned)d_188[1] > 0 && g_95e5ac_561 == 1) {
        CPed* ped = (CPed*)d[0];
        ped->GiveWeapon(0x2e, 1, 1);
        ((CPed*)d[0])->field_70c = 0x2e;
    }
}

// 0x561a10
void CCrosshair_561::Func_561a10(int player, CPad* pad) {
    if (!on)
        return;
    float step = gTimeStep;
    x = pad->Func_550550() * step / 3000.0 + x;
    step = gTimeStep;
    if (g_c007a2)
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
    float s = t * y / g_ccef30;
    CVector up = {s * gCamUp_bfcddc.x, gCamUp_bfcddc.y * s, s * gCamUp_bfcddc.z};
    t = tanf((float)(gCamera_bfc448.Func_5173f0() * 0.0174532924 * 0.5));
    float xx = x;
    CVector r = {xx * gCamMatrix_bfcdbc.x, gCamMatrix_bfcdbc.y * xx, xx * gCamMatrix_bfcdbc.z};
    CVector r2 = {r.x * t, r.y * t, t * r.z};
    CVector f = {gCamFront_bfcdcc.x - r2.x, gCamFront_bfcdcc.y - r2.y, gCamFront_bfcdcc.z - r2.z};
    CVector dir = {f.x - up.x, f.y - up.y, f.z - up.z};
    CVector target = {(float)(dir.x * 200.0) + gCamPos_bfcdec.x, (float)(dir.y * 200.0) + gCamPos_bfcdec.y,
                      gCamPos_bfcdec.z + (float)(dir.z * 200.0)};
    CWeapon w(0x1f, 5000);
    CVector src = gCamMatrix ? gCamMatrix->pos : gCamPos;
    char* ped = *(char**)gPlayers[player];
    unsigned saved = *(unsigned*)(ped + 0x470);
    *(unsigned*)(ped + 0x470) = saved & 0xfdffffff;
    w.Func_772e30((CEntity*)*(char**)gPlayers[player], &src, &src, 0, &target, 0, 1, 1);
    ped = *(char**)gPlayers[player];
    *(unsigned*)(ped + 0x470) ^= ((((saved >> 25) & 1) << 25) ^ *(unsigned*)(ped + 0x470)) & 0x2000000;
}

float GetStatModifier(int which); // 0x570260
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
    *(float*)(d + 0x18) = GetStatModifier(7);
    *(float*)(d + 0x1c) = 0.0f;
    *(float*)(d + 0x44) = GetStatModifier(8);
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
    *(short*)(gPlayers[(unsigned char)gPlayerIndex] + 0x144) = 0;
    d[0x52] = 0;
    *(short*)((char*)this + 0x156) = 1;
    *(char*)&d[0x55] = 0;
    *(char*)&d[0x56] = 0;
    d_188[1] = 0;
    if (*(char*)&d[0x62]) {
        Func_444000();
        if (*(char*)&d[0x62]) {
            SetModelIsDeletable(0x173);
            *(char*)&d[0x62] = 0;
            d_188[1] = 0;
        }
    }
}

struct CPtrNode_562 {
    CEntity* item;      // +0x0
    CPtrNode_562* next; // +0x4
};
extern unsigned short gScanCode;                                           // 0xc100c0
extern CPtrNode_562* gRepeatSectors[16 * 16][3];                           // 0xc2c5f0 vehicles, peds, objects per repeat sector
void IncrementScanCode();                                                  // 0x4074a0
bool Func_678d90(CPed* ped, CVehicle* veh, CVector* outPos, int* outDoor); // 0x678d90 (unwritten)
bool Func_60f700(CEntity* ped, CVector* p, CEntity* e);                    // 0x60f700
bool Func_6f52f0();                                                        // 0x6f52f0 (always false; the original passes the vehicle)
static inline CVector* PosOf_562(char* e) {
    return *(char**)(e + 0x14) ? (CVector*)(*(char**)(e + 0x14) + 0x30) : (CVector*)(e + 4);
}
// the vehicles of one sector list the ped could enter: upright (or bikes), at the ped's height
// (planes 0x241 by their door, boats from above or the ped's +0x584 one), with a reachable door
// within 10 m; each one is scored by 0x5607a0. x0..y1 are unused.
// 0x5622f0
void CPlayerInfo_562::Func_5622f0(CPtrNode_562** list, CPed* ped, float x0, float y0, float x1, float y1,
                                  float* bestScore, CVehicle** best) {
    for (CPtrNode_562* n = *list; n;) {
        char* v = (char*)n->item;
        CEntity* veh = (CEntity*)v;
        n = n->next;
        if (*(unsigned short*)(v + 0x2c) == gScanCode || !(*(unsigned char*)(v + 0x1c) & 1) || (v[0x36] & 7) != 2)
            continue;
        unsigned char status = (unsigned char)v[0x36] >> 3;
        *(unsigned short*)(v + 0x2c) = gScanCode;
        if (status == 5 || status == 6)
            continue;
        if (!veh->m_matrix) {
            veh->AllocateMatrix();
            veh->m_placement.UpdateMatrix((CMatrix*)veh->m_matrix);
        }
        if (!(0.3f < veh->m_matrix->at.z) && ((v[0x36] & 7) != 2 || *(int*)(v + 0x590) != 9))
            continue;
        CVector centre;
        veh->GetBoundCentre(&centre); // sic: overwritten by the position
        centre = *PosOf_562(v);
        double z = centre.z;
        centre.z = (float)(z - ((CVehicle*)veh)->GetHeightAboveRoad() + 1.0);
        CVector* pp = ped->GetPosition();
        CVector d;
        d.x = pp->x - centre.x;
        d.y = pp->y - centre.y;
        d.z = pp->z - centre.z;
        float dz = d.x * 0.0f + d.y * 0.0f + d.z;
        CVector doorPos;
        int door;
        if (*(short*)(v + 0x22) == 0x241) {
            door = 0;
            if (Func_678d90(ped, (CVehicle*)veh, &doorPos, &door)) {
                dz = fabsf(ped->GetPosition()->z - doorPos.z); // sic: replaces the height difference below
                if (dz < 1.0f)
                    goto reachable;
            }
        }
        dz = fabsf(dz);
        if (!(dz < 2.0f)) {
            int type = *(int*)(v + 0x590);
            if (type != 5)
                continue;
            double cz = centre.z;
            if (!(ped->GetPosition()->z > cz && ped->GetPosition()->z - 4.0 < cz)) {
                if (type != 5 || (((char*)ped->field_584)) != v)
                    continue;
            }
        }
    reachable:
        if (!(*(unsigned char*)(v + 0x42e) & 0x20))
            continue;
        door = 0;
        CVector doorPos2;
        if (!Func_678d90(ped, (CVehicle*)veh, &doorPos2, &door))
            continue;
        CVector* vp = PosOf_562(v);
        pp = ped->GetPosition();
        CVector flat;
        flat.x = pp->x - vp->x;
        flat.y = pp->y - vp->y;
        flat.z = 0.0f;
        float dist = flat.Magnitude();
        if (10.0f < dist && Func_60f700(ped, ped->GetPosition(), veh))
            dist = 10.0f;
        else if (10.0f < dist)
            continue;
        if (Func_6f52f0())
            continue;
        ((CPlayerInfo*)this)->Func_5607a0((CVehicle*)veh, ped, dist, bestScore, best);
    }
}

void RwTextureDestroy_562(void* t);           // 0x828060
void* GetPlayerSkinTexture(const char* name); // 0x73e970
// the player skin texture from the skin name (+0x164)
// 0x5625d0
void CPlayerInfo_562::LoadPlayerSkin() {
    void*& t = this->field_184;
    if (t) {
        RwTextureDestroy_562(t);
        t = 0;
    }
    t = GetPlayerSkinTexture((char*)this + 0x164);
}

struct CWantedInit_564 {
    void Func_57b490(); // 0x57b490
};
struct CClothesDesc_564 {
    void Construct(); // 0x5bbeb0
    void Init();      // 0x5bb5f0
};
extern char gPoliceScannerVtbl_8a9000[]; // 0x8a9000: CAEPoliceScannerAudioEntity (RTTI)
struct CPlayerData_564 {
    char* wanted;
    char* clothes;
    void Construct();
};
// player data: creates the wanted object (0x29c, police scanner audio entity at +0x21c) and the
// clothes description (0x78) if missing, then resets both. Behavioural (no EH frame).
extern char g_abaa48;                                  // 0xabaa48 (1: skip)
extern unsigned gFrameCounter;                         // 0xc0fd40 frame counter
extern unsigned gPrevTimeInMs;                         // 0xc0fd6c
extern int gCurrArea;                                  // 0xbffbe4
extern char g_9400d8;                                  // 0x9400d8
extern char g_9400d9;                                  // 0x9400d9
extern CVector gLastPos_c0188c;                        // 0xc0188c
void IncrementStat(unsigned short stat, float v);      // 0x572cd0
bool Func_469de0();                                    // 0x469de0
unsigned char Func_760870();                           // 0x760870
bool Func_760880();                                    // 0x760880
float* FindPlayerCoors_560ce0(float* out, int player); // 0x560ce0
struct CPedIntelligence_562 {
    void* GetTaskSwim();    // 0x61d410
    void* GetTaskJetPack(); // 0x61d4b0
};
struct CNodeRef_562 {
    CNodeRef_562() {}
    unsigned short area, node;
};
struct CPathFind_562 {
    float Func_452b10(float x, float y);                                                                                   // 0x452b10
    CNodeRef_562 Func_453020(CVector pos, unsigned char type, float maxDist, bool a3, bool a4, bool a5, bool a6, bool a7); // 0x453020
};
extern CPathFind_562 gPaths;                        // 0x9e6a90
void Func_572f40(unsigned short stat, float value); // 0x572f40
char* Func_560e30(int player);                      // 0x560e30
void UpdateDrivingStat_562(CVehicle* vehicle);      // 0x5737b0
void UpdateFlyingStat_562(CVehicle* vehicle);       // 0x573960
void UpdateBikeStat_562(CVehicle* vehicle);         // 0x573b00
bool Func_41cb00(int model);                        // 0x41cb00 (always false)
struct CJetPack_562 {
    void Func_6a6f00(CPed* ped); // 0x6a6f00 CTaskSimpleJetPack: drops the jet pack
};
extern int g_c10260;      // 0xc10260 the second player's ped
extern char g_9e2366_562; // 0x9e2366
static inline CTaskManager* TaskMgr_562(CPed* ped) { return (CTaskManager*)((char*)ped->m_intelligence + 4); }
static inline CPedIntelligence* Intel_562(CPed* ped) { return (CPedIntelligence*)ped->m_intelligence; }
typedef bool(__thiscall* VehPedTest_562)(CVehicle* veh, CPed* ped);
typedef bool(__thiscall* VehIntTest_562)(CVehicle* veh, int a);
// The enter/exit vehicle button part of 0x5626e0 (0x563249..0x563a10; every return rejoins at 0x563a17),
// written out of line.
void CPlayerInfo_562::EnterExitButton_562(CPed* ped, int player) {
    char* b = (char*)this;
    b[0xd5] = 0;
    if (ped->field_46c & 0x100) {
        // 0x56325e: get out
        if (d[0x2c])
            return;
        char* veh = (char*)ped->field_58c;
        char* other = *(char**)(veh + 0x48c);
        if (other && Func_41cb00(*(short*)(other + 0x22)))
            return;
        veh = (char*)((CPed*)d[0])->field_58c;
        unsigned char status = (unsigned char)veh[0x36] >> 3;
        if (status == 5 || status == 6 || *(int*)(veh + 0x4f8) == 4)
            return;
        CTask* active = (CTask*)TaskMgr_562((CPed*)d[0])->Func_6ad8d0();
        if (active && !active->MakeAbortable((CPed*)d[0], 1, 0)) {
            b[0xd5] = 1;
            return;
        }
        CVehicle* car = (CVehicle*)((CPed*)d[0])->field_58c;
        if (car->m_nVehicleType == 5) {
            CTask* t = new CTaskComplexLeaveCar(((intptr_t)((CPed*)d[0])->field_58c), 0, 0, 1, 0);
            TaskMgr_562((CPed*)d[0])->SetTask(t, 3, 0);
            ((CPed*)d[0])->field_470 |= 0x80;
            return;
        }
        if (!((VehIntTest_562)(*(void***)car)[0xe4 / 4])(car, 0)) {
            car = (CVehicle*)((CPed*)d[0])->field_58c;
            if (!((VehPedTest_562)(*(void***)car)[0xe8 / 4])(car, (CPed*)d[0])) {
                if (!(*((unsigned char*)((CPed*)d[0])->field_58c + 0x36) & 0xf8))
                    b[0xd5] = 1;
                return;
            }
        }
        CTask* t = new CTaskComplexLeaveCar(((intptr_t)((CPed*)d[0])->field_58c), 0, 0, 1, 0);
        TaskMgr_562((CPed*)d[0])->SetTask(t, 3, 0);
        b[0xd5] = 1;
        Func_5619e0();
        return;
    }

    // 0x563409: on foot
    if (ped->m_attachedTo)
        return;
    CEntity* pickUp = ((CPlayerInfo*)this)->Func_5608f0(ped);
    CTask* simplest = TaskMgr_562((CPed*)d[0])->GetSimplestActiveTask();
    CTask* t390 = Intel_562((CPed*)d[0])->Func_61d390(0);
    if (simplest->GetTaskType() == 0xfe || Intel_562((CPed*)d[0])->Func_61d2d0())
        return;
    if (t390 && *(int*)((char*)t390 + 8))
        return;
    if (pickUp) {
        CTask* active = (CTask*)TaskMgr_562((CPed*)d[0])->Func_6ad8d0();
        if (active && !active->MakeAbortable((CPed*)d[0], 1, 0))
            return;
        CTask* t = new CTaskComplexGoPickUpEntity(pickUp, 0x51);
        CEventScriptCommand ev(3, t, false);
        CPed* cur = *(CPed**)gPlayers[(unsigned char)gPlayerIndex];
        ((CEventGroup*)((char*)cur->m_intelligence + 0x68))->Add(&ev, 0);
        return;
    }

    // 0x563528: the best vehicle within 10 m
    float bestScore = 0.0f;
    CVehicle* veh = 0;
    CVector* p = ((CPed*)d[0])->GetPosition();
    float x0 = (float)(p->x - 10.0);
    float x1 = (float)(p->x + 10.0);
    float y0 = (float)(p->y - 10.0);
    float y1 = (float)(p->y + 10.0);
    int sx0 = (int)(float)floor((float)(x0 / 50.0 + 60.0));
    int sy0 = (int)(float)floor((float)(y0 / 50.0 + 60.0));
    int sx1 = (int)(float)floor((float)(x1 / 50.0 + 60.0));
    int sy1 = (int)(float)floor((float)(y1 / 50.0 + 60.0));
    IncrementScanCode();
    if (sy0 > sy1)
        return;
    for (int y = sy0; y <= sy1; y++)
        for (int x = sx0; x <= sx1; x++)
            Func_5622f0(&gRepeatSectors[(y & 0xf) * 16 + (x & 0xf)][0], (CPed*)d[0], x0, y0, x1, y1,
                        &bestScore, &veh);
    if (!veh)
        return;
    if (veh->m_nVehicleSubType == 0xb && veh->m_pTowingVehicle)
        veh = veh->m_pTowingVehicle;
    if (!veh || !veh->Func_70f710())
        return;
    if (Intel_562((CPed*)d[0])->GetTaskJetPack())
        ((CJetPack_562*)Intel_562((CPed*)d[0])->GetTaskJetPack())->Func_6a6f00((CPed*)d[0]);

    CTask* t;
    if (veh->m_nVehicleType == 5) {
        // 0x56399d: boats, only without a driver
        if ((*(int*)&veh->m_driver))
            return;
        CTask* active = (CTask*)TaskMgr_562((CPed*)d[0])->Func_6ad8d0();
        if (active && !active->MakeAbortable((CPed*)d[0], 1, 0))
            return;
        t = new CTaskComplexEnterCarAsDriver((CReferenced*)veh);
    } else {
        CTask* active = (CTask*)TaskMgr_562((CPed*)d[0])->Func_6ad8d0();
        if (active) {
            bool redirected = false;
            if (active->GetTaskType() == 0x10c && Intel_562((CPed*)d[0])->GetTaskSwim()) {
                short model = veh->m_modelIndex;
                if (model == 0x1cc || model == 0x21b || model == 0x1bf || model == 0x1a1) {
                    int door = 0;
                    CVector doorPos;
                    if (Func_678d90((CPed*)d[0], veh, &doorPos, &door)) {
                        char* jt = (char*)Intel_562((CPed*)d[0])->GetTaskSwim();
                        *(CVector*)(jt + 0x14) = doorPos;
                        *(int*)(jt + 0x58) = 5000;
                        redirected = true;
                    }
                }
            }
            if (!redirected && !active->MakeAbortable((CPed*)d[0], 1, 0))
                return;
        }
        // 0x5637ff
        if (!g_c10260 || g_9e2366_562) {
            t = new CTaskComplexEnterCarAsDriver((CReferenced*)veh);
        } else {
            // two players: drive what the other one is entering / driving as passenger, and the reverse
            char* otherPed = gPlayers[(player + 1) % 2];
            char* otherIntel = *(char**)(*(char**)otherPed + 0x47c);
            CTask* t14 = *(CTask**)(otherIntel + 0x14);
            CTask* t10 = *(CTask**)(otherIntel + 0x10);
            char* driving = 0;
            char* passenger = 0;
            int type14 = 0, type10 = 0;
            if (t14)
                type14 = t14->GetTaskType();
            if (t10) {
                type10 = t10->GetTaskType();
                if (type10 == 0x2bd || type10 == 0x2be || type10 == 0x2bf || type10 == 0x2cb)
                    driving = *(char**)((char*)t10 + 0xc);
            }
            if (type14 == 1 || type10 == 1 || type14 == 0x2c5 || type10 == 0x2c5) {
                char* op = *(char**)otherPed;
                char* ov = *(char**)(op + 0x58c);
                if (*(char**)(ov + 0x460) == op)
                    driving = ov;
                else
                    passenger = ov;
            }
            if (type10 == 0x2bc)
                passenger = (char*)((CTaskComplexEnterCarAsPassenger*)t10)->field_c; // task type 700
            if (driving == (char*)veh) {
                t = new CTaskComplexEnterCarAsPassenger((CReferenced*)veh, 0, 0);
            } else {
                if (passenger != (char*)veh && (driving || passenger))
                    return;
                t = new CTaskComplexEnterCarAsDriver((CReferenced*)veh);
            }
        }
    }
    TaskMgr_562((CPed*)d[0])->SetTask(t, 3, 0);
}

// Per-frame player update.
// 0x5626e0
void CPlayerInfo_562::Func_5626e0(int player) {
    if (g_abaa48 == 1)
        return;
    char* b = (char*)this;
    CPad* pad = GetPad(player);
    CPed* ped = (CPed*)d[0];
    CVehicle* veh;
    if (b[0xd4] && (ped->field_46c & 0x100) && (veh = ped->field_58c, veh->m_modelIndex == 0x1a4 || veh->m_modelIndex == 0x1b6) && veh->m_driver == ped && veh->m_nNumPassengers > 0) {
        unsigned dt = gTimeInMs_562 - d[0x33];
        if (dt >= 1000) {
            d[0x2e] += dt / 1000;
            d[0x33] = dt / 1000 * 1000 + d[0x33];
        }
    } else
        d[0x33] = gTimeInMs_562;

    ped = (CPed*)d[0];
    veh = (ped->field_46c & 0x100) ? ped->field_58c : 0;
    if (veh && veh->m_nVehicleType == 0) {
        if ((unsigned char)((char*)veh)[0x960] < 3)
            d[0x40] += DrivingStatFrameTime();
        else
            d[0x40] = 0;
        float* wheels = (float*)((char*)veh + 0x7e4);
        bool firstPairRaised = wheels[0] == 1.0f && wheels[1] == 1.0f;
        bool secondPairRaised = wheels[2] == 1.0f && wheels[3] == 1.0f;
        bool onePairRaised = firstPairRaised || secondPairRaised;
        bool balancing = veh->m_collisionImpulse == 0.0f &&
                         ((secondPairRaised && wheels[0] < 1.0f && wheels[1] < 1.0f) ||
                          (firstPairRaised && wheels[2] < 1.0f && wheels[3] < 1.0f));
        if (balancing) {
            d[0x3e] += DrivingStatFrameTime();
            *(float*)&d[0x3f] += veh->m_movedDistance;
            float grace = (float)(unsigned)d[0x45] - DrivingStatFrameTime() * 0.5f;
            d[0x45] = grace < 0.0f ? 0 : (unsigned)grace;
        } else if (onePairRaised && d[0x3e] && (unsigned)d[0x45] < 500) {
            d[0x45] += DrivingStatFrameTime();
        } else if (onePairRaised || d[0x3e]) {
            unsigned duration = d[0x3e];
            if (duration >= 2000) {
                d[0x46] = duration;
                d[0x47] = d[0x3f];
                Func_572f40(0x13, (float)(duration / 1000));
                Func_572f40(0xc, *(float*)&d[0x3f]);
            }
            d[0x3e] = d[0x3f] = d[0x45] = 0;
        }
        d[0x41] = d[0x43] = 0;
    } else {
        if (veh && veh->m_nVehicleType == 9) {
            // a bike: wheels 0/1 (+0x720) both up = wheelie (+0x104 ms, +0x108 distance), wheels 2/3
            // (+0x728) both up = stoppie (+0x10c, +0x110); 500 ms grace (+0x114) before a stunt ends;
            // a wheelie of 5 s+ records stats 0x11/0xa (+0x120/+0x124), a stoppie of 2 s+ 0x12/0xb
            float* w = (float*)((char*)veh + 0x720);
            float zero = veh->m_collisionImpulse;
            bool ended = false; // the shared tail at 0x562fd2
            if (w[0] == 1.0f && w[1] == 1.0f && d[0x43] == 0) {
                if (w[2] < 1.0f || (w[3] < 1.0f && zero == 0.0f)) {
                    d[0x41] += DrivingStatFrameTime();
                    *(float*)&d[0x42] += veh->m_movedDistance;
                    float grace = (float)(unsigned)d[0x45] - (float)DrivingStatFrameTime() * 0.2000000029802322;
                    d[0x3e] = 0;
                    d[0x40] = 0;
                    d[0x45] = grace < 0.0f ? 0 : (unsigned)(__int64)grace;
                } else if (d[0x41] && (unsigned)d[0x45] < 500) {
                    d[0x45] += DrivingStatFrameTime();
                    d[0x3e] = 0;
                    d[0x40] = 0;
                } else
                    ended = true;
            } else if (d[0x41])
                ended = true;
            else if (w[2] == 1.0f && w[3] == 1.0f) {
                if (w[0] < 1.0f || (w[1] < 1.0f && zero == 0.0f)) {
                    d[0x43] += DrivingStatFrameTime();
                    *(float*)&d[0x44] += veh->m_movedDistance;
                    float grace = (float)(unsigned)d[0x45] - (float)DrivingStatFrameTime() * 0.2000000029802322;
                    d[0x3e] = 0;
                    d[0x40] = 0;
                    d[0x45] = grace < 0.0f ? 0 : (unsigned)(__int64)grace;
                } else if (d[0x43] && (unsigned)d[0x45] < 500) {
                    d[0x45] += DrivingStatFrameTime();
                    d[0x3e] = 0;
                    d[0x40] = 0;
                } else
                    goto stoppieEnd;
            } else {
            stoppieEnd:
                unsigned t = d[0x43];
                if (t >= 2000) {
                    *(float*)&d[0x4b] = *(float*)&d[0x44];
                    d[0x4a] = t;
                    Func_572f40(0x12, (float)(t / 1000));
                    Func_572f40(0xb, *(float*)&d[0x44]);
                }
                *(float*)&d[0x44] = 0.0f;
                d[0x43] = 0;
                d[0x45] = d[0x3e] = d[0x40] = 0;
            }
            if (ended) {
                unsigned t = d[0x41];
                if (t >= 5000) {
                    *(float*)&d[0x49] = *(float*)&d[0x42];
                    d[0x48] = t;
                    Func_572f40(0x11, (float)(t / 1000));
                    Func_572f40(0xa, *(float*)&d[0x42]);
                }
                *(float*)&d[0x42] = 0.0f;
                d[0x41] = 0;
                d[0x45] = d[0x3e] = d[0x40] = 0;
            }
        } else
            d[0x3e] = d[0x40] = d[0x41] = d[0x43] = d[0x45] = 0;
    }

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
    ((CPed*)d[0])->field_544 = GetStatModifier(9);
    b[0x14f] = (char)(int)((CPed*)d[0])->field_544;
    if ((((CPed*)d[0])->field_46c & 0x100) && !(GetStatValue(0xdf) < 400.0))
        Func_5618d0(1);
    else if (b[0x188]) {
        Func_444000();
        if (b[0x188]) {
            SetModelIsDeletable(0x173);
            b[0x188] = 0;
            d[0x63] = 0;
        }
    }
    if (!(gFrameCounter & 0xf)) {
        char* e = (char*)d[0];
        if (*(unsigned*)(e + 0x46c) & 0x100)
            e = *(char**)(e + 0x58c);
        CVector* p = *(CMatrix**)(e + 0x14) ? &(*(CMatrix**)(e + 0x14))->pos : (CVector*)(e + 4);
        *(float*)&d[0x4d] = gPaths.Func_452b10(p->x, p->y);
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

    CPad* padB = (CPad*)pad;
    ped = (CPed*)d[0];
    if (!padB->Func_5510a0() && (ped->field_474 & 0x4000000) && !(*(unsigned char*)&ped->field_478 & 2) && (padB->Func_550b30() || (b[0xd5] && padB->Func_550ae0() && (((CPed*)d[0])->field_46c & 0x100))))
        EnterExitButton_562((CPed*)d[0], player);
    else
        b[0xd5] = 0;

    if (b[0xdd])
        gta_missing_at(0x563a24, "CPlayerInfo 0x5626e0: 0xdd fade/restart part");

    char* cur = *(char**)gPlayers[(unsigned char)gPlayerIndex];
    CVehicle* currentVehicle = cur && (*(unsigned*)(cur + 0x46c) & 0x100)
                                   ? *(CVehicle**)(cur + 0x58c)
                                   : 0;
    char* currentCarData = (char*)currentVehicle;
    if (!(gFrameCounter & 0x1f)) {
        if (currentVehicle && (((CPed*)d[0])->field_46c & 0x100) &&
            currentVehicle->m_matrix->at.z < 0.0f &&
            ((CVector*)currentVehicle->m_moveSpeed)->Magnitude() < (double)0.05f &&
            (currentVehicle->m_nVehicleType == 0 || currentVehicle->m_nVehicleType == 5) &&
            !(currentVehicle->m_physicalFlags & 0x100)) {
            d[0x3c] += currentVehicle->m_matrix->at.z < -0.5f ? 2 : 1;
        } else
            d[0x3c] = 0;
        if ((unsigned)d[0x3c] > 6 && (((unsigned char*)currentVehicle)[0x42a] & 0x20))
            gta_missing_at(0x563d24, "CPlayerInfo vehicle damage while overturned");
    }
    if (currentVehicle) {
        float distance = currentVehicle->m_movedDistance;
        int subtype = currentVehicle->m_nVehicleSubType;
        int kind = 0;
        if (currentVehicle->m_modelIndex == 0x1c9)
            IncrementStat(7, distance);
        else if (subtype == 10)
            IncrementStat(0x1b, distance);
        else {
            kind = currentVehicle->Func_70b040();
            static const unsigned short stats[] = {0, 4, 5, 8, 6, 9};
            if (kind)
                IncrementStat(stats[kind], distance);
            if ((kind == 3 || kind == 5) &&
                ((CVector*)currentVehicle->m_moveSpeed)->Magnitude() > (double)0.2f)
                IncrementStat(0xa9, (float)(gTimeStep * 16.0));
        }
        if (!Func_560e30(-1) &&
            ((CVector*)currentVehicle->m_moveSpeed)->MagnitudeSqrInline() > 0.0f) {
            kind = currentVehicle->Func_70b040();
            switch (kind) {
                case 2:
                    if (subtype != 10)
                        UpdateBikeStat_562(currentVehicle);
                    break;
                case 3:
                case 5:
                    UpdateFlyingStat_562(currentVehicle);
                    break;
                case 4:
                    break;
                default:
                    UpdateDrivingStat_562(currentVehicle);
            }
        }
    } else if (0.0f < *(float*)(cur + 0xd4)) {
        CPedIntelligence_562* in = (CPedIntelligence_562*)((CPed*)d[0])->m_intelligence;
        if (in->GetTaskSwim()) {
            if (((CPad*)GetPad(0))->Func_550650() || ((CPad*)GetPad(0))->GetAccelerate())
                IncrementStat(0x1a, *(float*)(*(char**)gPlayers[(unsigned char)gPlayerIndex] + 0xd4));
        } else if (((CPedIntelligence_562*)((CPed*)d[0])->m_intelligence)->GetTaskJetPack())
            IncrementStat(0xad, (float)(gTimeStep * 16.0));
        else
            IncrementStat(3, *(float*)(*(char**)gPlayers[(unsigned char)gPlayerIndex] + 0xd4));
    }

    char* pd = ((CPed*)d[0])->m_playerData ? *(char**)((CPed*)d[0])->m_playerData : 0;
    if (!*(int*)(pd + 0x2c) || Func_469de0())
        *(float*)&d[0x52] = 0.0f;
    else {
        float target = 0.0f;
        if (gTimeInMs_562 / 20000 != gPrevTimeInMs / 20000) {
            CVector p, q;
            FindPlayerCoors_560ce0(&p.x, -1);
            CVector dv = {gLastPos_c0188c.x - p.x, gLastPos_c0188c.y - p.y, gLastPos_c0188c.z - p.z};
            float dist = sqrtf(dv.x * dv.x + dv.y * dv.y + dv.z * dv.z);
            g_9400d9 = 0;
            if (!(dist < 10.0f))
                g_9400d9 = 1;
            gLastPos_c0188c = *(CVector*)FindPlayerCoors_560ce0(&p.x, -1);
            CVector pos = *(CVector*)FindPlayerCoors_560ce0(&q.x, -1);
            CNodeRef_562 n = gPaths.Func_453020(pos, 0, 60.0f, 1, 0, 0, 0, 0);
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
        float delta = (target - *(float*)&d[0x52]) * (float)(gTimeStep / 10000.0);
        if (delta < 0.0f || (g_9400d9 && g_9400d8 && !Func_760870() && !Func_760880() && gCurrArea == 0))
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

// Flag accessors of the pools whose element type is not identified (nothing calls them); one ObjectPool<T>
// instantiation per pool, T named after the pool's first accessor. Each group is IsFreeAt, SetFreeAt, SetIdAt.
struct PoolSlot_564930;
// 0x564930 target: ?IsFreeAt@?$ObjectPool@UPoolSlot_564930@@@@QAE_NH@Z
template bool ObjectPool<PoolSlot_564930>::IsFreeAt(int i);

struct PoolSlot_564970;
// 0x564970 target: ?IsFreeAt@?$ObjectPool@UPoolSlot_564970@@@@QAE_NH@Z
template bool ObjectPool<PoolSlot_564970>::IsFreeAt(int i);
// 0x564990 target: ?SetFreeAt@?$ObjectPool@UPoolSlot_564970@@@@QAEXH_N@Z
template void ObjectPool<PoolSlot_564970>::SetFreeAt(int i, bool v);
// 0x5649c0 target: ?SetIdAt@?$ObjectPool@UPoolSlot_564970@@@@QAEXHE@Z
template void ObjectPool<PoolSlot_564970>::SetIdAt(int i, unsigned char id);

struct PoolSlot_5649e0;
// 0x5649e0 target: ?IsFreeAt@?$ObjectPool@UPoolSlot_5649e0@@@@QAE_NH@Z
template bool ObjectPool<PoolSlot_5649e0>::IsFreeAt(int i);
// 0x564a00 target: ?SetFreeAt@?$ObjectPool@UPoolSlot_5649e0@@@@QAEXH_N@Z
template void ObjectPool<PoolSlot_5649e0>::SetFreeAt(int i, bool v);
// 0x564a30 target: ?SetIdAt@?$ObjectPool@UPoolSlot_5649e0@@@@QAEXHE@Z
template void ObjectPool<PoolSlot_5649e0>::SetIdAt(int i, unsigned char id);

struct PoolSlot_564a50;
// 0x564a50 target: ?IsFreeAt@?$ObjectPool@UPoolSlot_564a50@@@@QAE_NH@Z
template bool ObjectPool<PoolSlot_564a50>::IsFreeAt(int i);
// 0x564a70 target: ?SetFreeAt@?$ObjectPool@UPoolSlot_564a50@@@@QAEXH_N@Z
template void ObjectPool<PoolSlot_564a50>::SetFreeAt(int i, bool v);
// 0x564aa0 target: ?SetIdAt@?$ObjectPool@UPoolSlot_564a50@@@@QAEXHE@Z
template void ObjectPool<PoolSlot_564a50>::SetIdAt(int i, unsigned char id);

struct PoolSlot_564ac0;
// 0x564ac0 target: ?SetFreeAt@?$ObjectPool@UPoolSlot_564ac0@@@@QAEXH_N@Z
template void ObjectPool<PoolSlot_564ac0>::SetFreeAt(int i, bool v);
// 0x564af0 target: ?SetIdAt@?$ObjectPool@UPoolSlot_564ac0@@@@QAEXHE@Z
template void ObjectPool<PoolSlot_564ac0>::SetIdAt(int i, unsigned char id);

struct PoolSlot_564b10;
// 0x564b10 target: ?SetFreeAt@?$ObjectPool@UPoolSlot_564b10@@@@QAEXH_N@Z
template void ObjectPool<PoolSlot_564b10>::SetFreeAt(int i, bool v);
// 0x564b40 target: ?SetIdAt@?$ObjectPool@UPoolSlot_564b10@@@@QAEXHE@Z
template void ObjectPool<PoolSlot_564b10>::SetIdAt(int i, unsigned char id);

struct PoolSlot_564b60;
// 0x564b60 target: ?IsFreeAt@?$ObjectPool@UPoolSlot_564b60@@@@QAE_NH@Z
template bool ObjectPool<PoolSlot_564b60>::IsFreeAt(int i);
// 0x564b80 target: ?SetFreeAt@?$ObjectPool@UPoolSlot_564b60@@@@QAEXH_N@Z
template void ObjectPool<PoolSlot_564b60>::SetFreeAt(int i, bool v);
// 0x564bb0 target: ?SetIdAt@?$ObjectPool@UPoolSlot_564b60@@@@QAEXHE@Z
template void ObjectPool<PoolSlot_564b60>::SetIdAt(int i, unsigned char id);

struct PoolSlot_564bd0;
// 0x564bd0 target: ?IsFreeAt@?$ObjectPool@UPoolSlot_564bd0@@@@QAE_NH@Z
template bool ObjectPool<PoolSlot_564bd0>::IsFreeAt(int i);
// 0x564bf0 target: ?SetFreeAt@?$ObjectPool@UPoolSlot_564bd0@@@@QAEXH_N@Z
template void ObjectPool<PoolSlot_564bd0>::SetFreeAt(int i, bool v);
// 0x564c20 target: ?SetIdAt@?$ObjectPool@UPoolSlot_564bd0@@@@QAEXHE@Z
template void ObjectPool<PoolSlot_564bd0>::SetIdAt(int i, unsigned char id);

struct PoolSlot_564c40;
// 0x564c40 target: ?IsFreeAt@?$ObjectPool@UPoolSlot_564c40@@@@QAE_NH@Z
template bool ObjectPool<PoolSlot_564c40>::IsFreeAt(int i);
// 0x564c60 target: ?SetFreeAt@?$ObjectPool@UPoolSlot_564c40@@@@QAEXH_N@Z
template void ObjectPool<PoolSlot_564c40>::SetFreeAt(int i, bool v);
// 0x564c90 target: ?SetIdAt@?$ObjectPool@UPoolSlot_564c40@@@@QAEXHE@Z
template void ObjectPool<PoolSlot_564c40>::SetIdAt(int i, unsigned char id);

struct PoolSlot_564cb0;
// 0x564cb0 target: ?IsFreeAt@?$ObjectPool@UPoolSlot_564cb0@@@@QAE_NH@Z
template bool ObjectPool<PoolSlot_564cb0>::IsFreeAt(int i);
// 0x564cd0 target: ?SetFreeAt@?$ObjectPool@UPoolSlot_564cb0@@@@QAEXH_N@Z
template void ObjectPool<PoolSlot_564cb0>::SetFreeAt(int i, bool v);
// 0x564d00 target: ?SetIdAt@?$ObjectPool@UPoolSlot_564cb0@@@@QAEXHE@Z
template void ObjectPool<PoolSlot_564cb0>::SetIdAt(int i, unsigned char id);

// 0x564d20 target: ?Flush@?$ObjectPool@UPoolSlot_564d20@@@@QAEXXZ
struct PoolSlot_564d20;
template void ObjectPool<PoolSlot_564d20>::Flush();

// 0x564d60 target: ?Flush@?$ObjectPool@UPoolSlot_564d60@@@@QAEXXZ
struct PoolSlot_564d60;
template void ObjectPool<PoolSlot_564d60>::Flush();

// 0x564da0 target: ?Flush@?$ObjectPool@UPoolSlot_564da0@@@@QAEXXZ
struct PoolSlot_564da0;
template void ObjectPool<PoolSlot_564da0>::Flush();

// 0x564de0 target: ?Flush@?$ObjectPool@UPoolSlot_564de0@@@@QAEXXZ
struct PoolSlot_564de0;
template void ObjectPool<PoolSlot_564de0>::Flush();

// 0x564e20 target: ?Flush@?$ObjectPool@UPoolSlot_564e20@@@@QAEXXZ
struct PoolSlot_564e20;
template void ObjectPool<PoolSlot_564e20>::Flush();

// 0x564e60 target: ?Flush@?$ObjectPool@UPoolSlot_564e60@@@@QAEXXZ
struct PoolSlot_564e60;
template void ObjectPool<PoolSlot_564e60>::Flush();

// 0x564ea0 target: ?Flush@?$ObjectPool@UPoolSlot_564ea0@@@@QAEXXZ
struct PoolSlot_564ea0;
template void ObjectPool<PoolSlot_564ea0>::Flush();

// 0x564ee0 target: ?Flush@?$ObjectPool@UPoolSlot_564ee0@@@@QAEXXZ
struct PoolSlot_564ee0;
template void ObjectPool<PoolSlot_564ee0>::Flush();

// 0x564f20 target: ?Flush@?$ObjectPool@UPoolSlot_564f20@@@@QAEXXZ
struct PoolSlot_564f20;
template void ObjectPool<PoolSlot_564f20>::Flush();

// 0x564f60 target: ?Flush@?$ObjectPool@UPoolSlot_564f60@@@@QAEXXZ
struct PoolSlot_564f60;
template void ObjectPool<PoolSlot_564f60>::Flush();

// 0x564fa0 target: ?Flush@?$ObjectPool@UPoolSlot_564fa0@@@@QAEXXZ
struct PoolSlot_564fa0;
template void ObjectPool<PoolSlot_564fa0>::Flush();

// 0x564fe0 target: ?Flush@?$ObjectPool@UPoolSlot_564fe0@@@@QAEXXZ
struct PoolSlot_564fe0;
template void ObjectPool<PoolSlot_564fe0>::Flush();

// 0x565020 target: ?Flush@?$ObjectPool@UPoolSlot_565020@@@@QAEXXZ
struct PoolSlot_565020;
template void ObjectPool<PoolSlot_565020>::Flush();

// 0x565060 target: ?Flush@?$ObjectPool@UPoolSlot_565060@@@@QAEXXZ
struct PoolSlot_565060;
template void ObjectPool<PoolSlot_565060>::Flush();

// 0x5650a0 target: ?Flush@?$ObjectPool@UPoolSlot_5650a0@@@@QAEXXZ
struct PoolSlot_5650a0;
template void ObjectPool<PoolSlot_5650a0>::Flush();

// 0x5650e0 target: ?Flush@?$ObjectPool@UPoolSlot_5650e0@@@@QAEXXZ
struct PoolSlot_5650e0;
template void ObjectPool<PoolSlot_5650e0>::Flush();

// 0x565120 target: ?Flush@?$ObjectPool@UPoolSlot_565120@@@@QAEXXZ
struct PoolSlot_565120;
template void ObjectPool<PoolSlot_565120>::Flush();

// 0x5656e0 target: ?Flush@?$ObjectPool@UPoolSlot_5656e0@@@@QAEXXZ
struct PoolSlot_5656e0;
template void ObjectPool<PoolSlot_5656e0>::Flush();

// 0x565840 target: ?Flush@?$ObjectPool@UPoolSlot_565840@@@@QAEXXZ
struct PoolSlot_565840;
template void ObjectPool<PoolSlot_565840>::Flush();

// Field offsets follow the original object layout.
class CBulkView_560fe0 {
public:
    void Func_561860(int param_2);
};

// 0x561860
void CBulkView_560fe0::Func_561860(int param_2) {
    int* param_1 = (int*)this;
    int iVar1;
    float fVar2;
    float fVar3;
    float fVar4;

    iVar1 = *param_1;
    fVar2 = (float)param_2 + *(float*)(iVar1 + 0x540);
    fVar4 = (float)*(unsigned char*)((intptr_t)param_1 + 0x14f);
    fVar3 = fVar4;
    if (fVar2 < fVar4) {
        fVar3 = fVar2;
    }
    if (*(float*)(iVar1 + 0x540) <= fVar3) {
        if (fVar4 <= fVar2) {
            *(float*)(iVar1 + 0x540) = fVar4;
            return;
        }
        *(float*)(iVar1 + 0x540) = fVar2;
        return;
    }
    *(unsigned int*)(iVar1 + 0x540) = *(unsigned int*)(iVar1 + 0x540);
    return;
}

class CTypedBulkCall_562070 {
public:
    void Call(); // 0x562070
};

// Field offsets follow the original object layout.
class CTypedBulkView_560fe0 {
public:
    unsigned int* Func_562610();
};

// 0x562610
unsigned int* CTypedBulkView_560fe0::Func_562610() {
    unsigned int* param_1 = (unsigned int*)this;
    *param_1 = 0;
    param_1[1] = 0;
    param_1[0x12] = 0;
    param_1[0x13] = 0;
    ((CTypedBulkCall_562070*)((intptr_t)param_1))->Call();
    param_1[0x18] = 0;
    param_1[0x25] = 0;
    param_1[0x26] = 0;
    param_1[0x28] = 0x80000000;
    return param_1;
}

int MathBulkCall_73e970(unsigned char*); // 0x73e970
unsigned int MathBulkCall_828060(int*);  // 0x828060

// Field offsets follow the original object layout.
class CMathBulkView_560fe0 {
public:
    void Func_5647a0(char* param_2);
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x184];
    int field_184; // +0x184
};

// 0x5647a0
void CMathBulkView_560fe0::Func_5647a0(char* param_2) {
    int param_1 = (intptr_t)this;
    int iVar1;

    strncpy((char*)((char*)(param_1 + 0x164)), (const char*)(param_2), (size_t)(0x20));
    if (this->field_184 != 0) {
        MathBulkCall_828060((int*)(this->field_184));
        (*(unsigned int*)&this->field_184) = 0;
    }
    iVar1 = MathBulkCall_73e970((unsigned char*)((unsigned char*)(param_1 + 0x164)));
    this->field_184 = iVar1;
    return;
}

void NextBulkCall_4404e0();                      // 0x4404e0
void NextBulkCall_4493d0(char);                  // 0x4493d0
void NextBulkCall_572cd0(unsigned short, float); // 0x572cd0

// Field offsets follow the original object layout.
class CNextBulkView_560fe0 {
public:
    void Func_5612d0();
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0xdc];
    char field_dc; // +0xdc
    char pad_dd[0x77];
    unsigned char field_154; // +0x154
};

// 0x5612d0
void CNextBulkView_560fe0::Func_5612d0() {
    int param_1 = (intptr_t)this;
    if (this->field_dc == '\0') {
        (*(unsigned char*)&this->field_dc) = 2;
        this->field_154 = 0;
        NextBulkCall_4404e0();
        NextBulkCall_572cd0((unsigned short)(0x85), (float)(1.0));
        NextBulkCall_4493d0((char)('\0'));
    }
    return;
}

class CBranchBulkCall_4f2090 {
public:
    void Call(); // 0x4f2090
};
extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);

extern unsigned int Func_852ef2(unsigned int size); // 0x852ef2

// Field offsets follow the original object layout.
class CBranchBulkView_560fe0 {
public:
    unsigned int Func_562650(unsigned char param_2);
    void Func_5626a0();
    void Func_5647f0();
    void Func_5653e0();
    CBranchBulkView_560fe0* Func_565440(unsigned int count, unsigned int unused); // ret 8: caller pushes a second argument the body never reads
    void Func_5654a0();
    CBranchBulkView_560fe0* Func_565500(unsigned int count, unsigned int unused); // ret 8: caller pushes a second argument the body never reads
    CBranchBulkView_560fe0* Func_5655c0(unsigned int count, unsigned int unused); // ret 8: caller pushes a second argument the body never reads
    CBranchBulkView_560fe0* Func_565680(unsigned int count, unsigned int unused); // ret 8: caller pushes a second argument the body never reads
    void Func_565560();
    void Func_565620();
    void Func_565780();
    void Func_5658e0();
    void Func_5659a0();
    void Func_565a60();
    void Func_565b20();
    void Func_565be0();
    void Func_565ca0();
    void Func_565d60();
    void Func_565e20();
    void Func_565ee0();
    void Func_565fa0();
    CBranchBulkView_560fe0* Func_565a00(unsigned int count, unsigned int unused); // ret 8: caller pushes a second argument the body never reads
    CBranchBulkView_560fe0* Func_565ac0(unsigned int count, unsigned int unused); // ret 8: caller pushes a second argument the body never reads
};

// 0x562650
// Partial reconstruction. Unwritten call paths stop at their original addresses.
unsigned int CBranchBulkView_560fe0::Func_562650(unsigned char param_2) {
    unsigned int param_1 = (uintptr_t)this;
    ((CBranchBulkCall_4f2090*)((unsigned int*)(param_1 + 0x21c)))->Call();
    if ((param_2 & 1) != 0) {
        (gta_missing_at(0x562668, "unwritten call in bulk reconstruction"));
    }
    return param_1;
}

// 0x5626a0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CBranchBulkView_560fe0::Func_5626a0() {
    int* param_1 = (int*)this;
    int iVar1;

    iVar1 = *param_1;
    if (iVar1 != 0) {
        ((CBranchBulkCall_4f2090*)((unsigned int*)(iVar1 + 0x21c)))->Call();
        (gta_missing_at(0x5626cc, "unwritten call in bulk reconstruction"));
    }
    *param_1 = 0;
    if (param_1[1] != 0) {
        (gta_missing_at(0x5626cc, "unwritten call in bulk reconstruction"));
    }
    param_1[1] = 0;
    return;
}

// 0x5647f0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CBranchBulkView_560fe0::Func_5647f0() {
    int* param_1 = (int*)this;
    int iVar1;

    iVar1 = *param_1;
    if (iVar1 != 0) {
        ((CBranchBulkCall_4f2090*)((unsigned int*)(iVar1 + 0x21c)))->Call();
        (gta_missing_at(0x56481c, "unwritten call in bulk reconstruction"));
        *param_1 = 0;
    }
    if (param_1[1] != 0) {
        (gta_missing_at(0x56481c, "unwritten call in bulk reconstruction"));
        param_1[1] = 0;
    }
    return;
}

// 0x5653e0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CBranchBulkView_560fe0::Func_5653e0() {
    unsigned int* param_1 = (unsigned int*)this;
    if (0 < (int)param_1[2]) {
        if ((char)param_1[4] != '\0') {
            (gta_missing_at(0x5653fb, "unwritten call in bulk reconstruction"));
            (gta_missing_at(0x5653fb, "unwritten call in bulk reconstruction"));
        }
        *param_1 = 0;
        param_1[1] = 0;
        param_1[2] = 0;
        param_1[3] = 0;
    }
    return;
}

// 0x565440
// Draft: allocates a 12-byte-stride entry array and a flag array, all flag bytes set to 0x80.
CBranchBulkView_560fe0* CBranchBulkView_560fe0::Func_565440(unsigned int count, unsigned int unused) {
    unsigned int bytes = (count > 0x15555555u) ? 0xffffffffu : count * 0xc; // mul overflow -> all ones
    unsigned int* p = (unsigned int*)this;
    p[0] = Func_852ef2(bytes);
    p[1] = Func_852ef2(count);
    *((unsigned char*)p + 0x10) = 1;
    p[2] = count;
    p[3] = 0xffffffffu;
    for (unsigned int i = 0; (int)i < (int)count; i++) {
        ((unsigned char*)p[1])[i] = (((unsigned char*)p[1])[i] | 0x80) & 0x80;
    }
    return this;
}

// 0x5654a0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CBranchBulkView_560fe0::Func_5654a0() {
    unsigned int* param_1 = (unsigned int*)this;
    if (0 < (int)param_1[2]) {
        if ((char)param_1[4] != '\0') {
            (gta_missing_at(0x5654bb, "unwritten call in bulk reconstruction"));
            (gta_missing_at(0x5654bb, "unwritten call in bulk reconstruction"));
        }
        *param_1 = 0;
        param_1[1] = 0;
        param_1[2] = 0;
        param_1[3] = 0;
    }
    return;
}

// 0x565500
// Draft: same as 0x565440 with a 20-byte stride.
CBranchBulkView_560fe0* CBranchBulkView_560fe0::Func_565500(unsigned int count, unsigned int unused) {
    unsigned int bytes = (count > 0x0cccccccu) ? 0xffffffffu : count * 0x14; // mul overflow -> all ones
    unsigned int* p = (unsigned int*)this;
    p[0] = Func_852ef2(bytes);
    p[1] = Func_852ef2(count);
    *((unsigned char*)p + 0x10) = 1;
    p[2] = count;
    p[3] = 0xffffffffu;
    for (unsigned int i = 0; (int)i < (int)count; i++) {
        ((unsigned char*)p[1])[i] = (((unsigned char*)p[1])[i] | 0x80) & 0x80;
    }
    return this;
}

// 0x5655c0
// Draft: same as 0x565440 with a 0x7c4-byte stride.
CBranchBulkView_560fe0* CBranchBulkView_560fe0::Func_5655c0(unsigned int count, unsigned int unused) {
    unsigned long long wide = (unsigned long long)count * 0x7c4; // mul overflow -> all ones
    unsigned int bytes = (wide >> 32) ? 0xffffffffu : (unsigned int)wide;
    unsigned int* p = (unsigned int*)this;
    p[0] = Func_852ef2(bytes);
    p[1] = Func_852ef2(count);
    *((unsigned char*)p + 0x10) = 1;
    p[2] = count;
    p[3] = 0xffffffffu;
    for (unsigned int i = 0; (int)i < (int)count; i++) {
        ((unsigned char*)p[1])[i] = (((unsigned char*)p[1])[i] | 0x80) & 0x80;
    }
    return this;
}

// 0x565680
// Draft: same as 0x565440 with a 0xa18-byte stride.
CBranchBulkView_560fe0* CBranchBulkView_560fe0::Func_565680(unsigned int count, unsigned int unused) {
    unsigned long long wide = (unsigned long long)count * 0xa18; // mul overflow -> all ones
    unsigned int bytes = (wide >> 32) ? 0xffffffffu : (unsigned int)wide;
    unsigned int* p = (unsigned int*)this;
    p[0] = Func_852ef2(bytes);
    p[1] = Func_852ef2(count);
    *((unsigned char*)p + 0x10) = 1;
    p[2] = count;
    p[3] = 0xffffffffu;
    for (unsigned int i = 0; (int)i < (int)count; i++) {
        ((unsigned char*)p[1])[i] = (((unsigned char*)p[1])[i] | 0x80) & 0x80;
    }
    return this;
}

// 0x565560
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CBranchBulkView_560fe0::Func_565560() {
    unsigned int* param_1 = (unsigned int*)this;
    if (0 < (int)param_1[2]) {
        if ((char)param_1[4] != '\0') {
            (gta_missing_at(0x56557b, "unwritten call in bulk reconstruction"));
            (gta_missing_at(0x56557b, "unwritten call in bulk reconstruction"));
        }
        *param_1 = 0;
        param_1[1] = 0;
        param_1[2] = 0;
        param_1[3] = 0;
    }
    return;
}

// 0x565620
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CBranchBulkView_560fe0::Func_565620() {
    unsigned int* param_1 = (unsigned int*)this;
    if (0 < (int)param_1[2]) {
        if ((char)param_1[4] != '\0') {
            (gta_missing_at(0x56563b, "unwritten call in bulk reconstruction"));
            (gta_missing_at(0x56563b, "unwritten call in bulk reconstruction"));
        }
        *param_1 = 0;
        param_1[1] = 0;
        param_1[2] = 0;
        param_1[3] = 0;
    }
    return;
}

// 0x565780
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CBranchBulkView_560fe0::Func_565780() {
    unsigned int* param_1 = (unsigned int*)this;
    if (0 < (int)param_1[2]) {
        if ((char)param_1[4] != '\0') {
            (gta_missing_at(0x56579b, "unwritten call in bulk reconstruction"));
            (gta_missing_at(0x56579b, "unwritten call in bulk reconstruction"));
        }
        *param_1 = 0;
        param_1[1] = 0;
        param_1[2] = 0;
        param_1[3] = 0;
    }
    return;
}

// 0x5658e0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CBranchBulkView_560fe0::Func_5658e0() {
    unsigned int* param_1 = (unsigned int*)this;
    if (0 < (int)param_1[2]) {
        if ((char)param_1[4] != '\0') {
            (gta_missing_at(0x5658fb, "unwritten call in bulk reconstruction"));
            (gta_missing_at(0x5658fb, "unwritten call in bulk reconstruction"));
        }
        *param_1 = 0;
        param_1[1] = 0;
        param_1[2] = 0;
        param_1[3] = 0;
    }
    return;
}

// 0x5659a0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CBranchBulkView_560fe0::Func_5659a0() {
    unsigned int* param_1 = (unsigned int*)this;
    if (0 < (int)param_1[2]) {
        if ((char)param_1[4] != '\0') {
            (gta_missing_at(0x5659bb, "unwritten call in bulk reconstruction"));
            (gta_missing_at(0x5659bb, "unwritten call in bulk reconstruction"));
        }
        *param_1 = 0;
        param_1[1] = 0;
        param_1[2] = 0;
        param_1[3] = 0;
    }
    return;
}

// 0x565a60
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CBranchBulkView_560fe0::Func_565a60() {
    unsigned int* param_1 = (unsigned int*)this;
    if (0 < (int)param_1[2]) {
        if ((char)param_1[4] != '\0') {
            (gta_missing_at(0x565a7b, "unwritten call in bulk reconstruction"));
            (gta_missing_at(0x565a7b, "unwritten call in bulk reconstruction"));
        }
        *param_1 = 0;
        param_1[1] = 0;
        param_1[2] = 0;
        param_1[3] = 0;
    }
    return;
}

// 0x565b20
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CBranchBulkView_560fe0::Func_565b20() {
    unsigned int* param_1 = (unsigned int*)this;
    if (0 < (int)param_1[2]) {
        if ((char)param_1[4] != '\0') {
            (gta_missing_at(0x565b3b, "unwritten call in bulk reconstruction"));
            (gta_missing_at(0x565b3b, "unwritten call in bulk reconstruction"));
        }
        *param_1 = 0;
        param_1[1] = 0;
        param_1[2] = 0;
        param_1[3] = 0;
    }
    return;
}

// 0x565be0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CBranchBulkView_560fe0::Func_565be0() {
    unsigned int* param_1 = (unsigned int*)this;
    if (0 < (int)param_1[2]) {
        if ((char)param_1[4] != '\0') {
            (gta_missing_at(0x565bfb, "unwritten call in bulk reconstruction"));
            (gta_missing_at(0x565bfb, "unwritten call in bulk reconstruction"));
        }
        *param_1 = 0;
        param_1[1] = 0;
        param_1[2] = 0;
        param_1[3] = 0;
    }
    return;
}

// 0x565ca0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CBranchBulkView_560fe0::Func_565ca0() {
    unsigned int* param_1 = (unsigned int*)this;
    if (0 < (int)param_1[2]) {
        if ((char)param_1[4] != '\0') {
            (gta_missing_at(0x565cbb, "unwritten call in bulk reconstruction"));
            (gta_missing_at(0x565cbb, "unwritten call in bulk reconstruction"));
        }
        *param_1 = 0;
        param_1[1] = 0;
        param_1[2] = 0;
        param_1[3] = 0;
    }
    return;
}

// 0x565d60
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CBranchBulkView_560fe0::Func_565d60() {
    unsigned int* param_1 = (unsigned int*)this;
    if (0 < (int)param_1[2]) {
        if ((char)param_1[4] != '\0') {
            (gta_missing_at(0x565d7b, "unwritten call in bulk reconstruction"));
            (gta_missing_at(0x565d7b, "unwritten call in bulk reconstruction"));
        }
        *param_1 = 0;
        param_1[1] = 0;
        param_1[2] = 0;
        param_1[3] = 0;
    }
    return;
}

// 0x565e20
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CBranchBulkView_560fe0::Func_565e20() {
    unsigned int* param_1 = (unsigned int*)this;
    if (0 < (int)param_1[2]) {
        if ((char)param_1[4] != '\0') {
            (gta_missing_at(0x565e3b, "unwritten call in bulk reconstruction"));
            (gta_missing_at(0x565e3b, "unwritten call in bulk reconstruction"));
        }
        *param_1 = 0;
        param_1[1] = 0;
        param_1[2] = 0;
        param_1[3] = 0;
    }
    return;
}

// 0x565ee0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CBranchBulkView_560fe0::Func_565ee0() {
    unsigned int* param_1 = (unsigned int*)this;
    if (0 < (int)param_1[2]) {
        if ((char)param_1[4] != '\0') {
            (gta_missing_at(0x565efb, "unwritten call in bulk reconstruction"));
            (gta_missing_at(0x565efb, "unwritten call in bulk reconstruction"));
        }
        *param_1 = 0;
        param_1[1] = 0;
        param_1[2] = 0;
        param_1[3] = 0;
    }
    return;
}

// 0x565fa0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CBranchBulkView_560fe0::Func_565fa0() {
    unsigned int* param_1 = (unsigned int*)this;
    if (0 < (int)param_1[2]) {
        if ((char)param_1[4] != '\0') {
            (gta_missing_at(0x565fbb, "unwritten call in bulk reconstruction"));
            (gta_missing_at(0x565fbb, "unwritten call in bulk reconstruction"));
        }
        *param_1 = 0;
        param_1[1] = 0;
        param_1[2] = 0;
        param_1[3] = 0;
    }
    return;
}

// Draft first-pass functions (bring-up). 0x561280 also has the gText/PrintBig/IncrementStat calls.
extern int* gPedPoolRaw;                                 // 0xc018a8: pool header, [0] objects base, [1] flags
extern char gStr_8ae8bc[];                               // 0x8ae8bc: text key for the message
void PrintBig(const char* text, int time, int style);    // 0x6ccc90
void IncrementStat_572cd0(unsigned short stat, float v); // 0x572cd0
void Func_45f3e0(unsigned char a);                       // 0x45f3e0

// 0x565160
int Func_565160(CPed* ped) {
    int* pool = gPedPoolRaw;
    int idx = ((intptr_t)ped - pool[0]) / 0x7c4;
    return ((unsigned char*)pool[1])[idx] + (idx << 8);
}

// 0x561280
void CPlayerInfo::Func_561280() {
    char* self = (char*)this;
    if (self[0xdc])
        return;
    self[0xdc] = 1;
    NextBulkCall_4404e0();
    char* text = gText.Get(gStr_8ae8bc);
    PrintBig(text, 4000, 2);
    IncrementStat_572cd0(0x87, 1.0f);
    NextBulkCall_4493d0(0);
}

// 0x5617d0
void CPlayerInfo::Func_5617d0(int a) {
    CEntity* ent = m_pRemoteVehicle;
    if (!ent || (ent->m_flags & 0x800))
        return;
    Func_45f3e0((unsigned char)a);
    if ((char)a) {
        void* player = *(void**)(gPlayers[(unsigned char)gPlayerIndex]);
        ent = m_pRemoteVehicle;
        void(__thiscall * fn)(void*, int, void*) = (void(__thiscall*)(void*, int, void*))(*(void***)ent)[0xa4 / 4];
        fn(ent, 0, player);
    }
}

// Draft (behavioural-faithful) pool helpers, first pass. Ped pool: 0x7c4 per slot; vehicle pool: 0xa18 per slot.
extern int* gVehPoolRaw; // 0xc018ac: vehicle pool header, [0] objects base, [1] flags
class CVehicle;

// 0x565190
int Func_565190(int handle) {
    int* pool = gPedPoolRaw;
    int idx = handle >> 8;
    if (((char*)pool[1])[idx] == (char)handle)
        return idx * 0x7c4 + pool[0];
    return 0;
}

// 0x5651c0
int Func_5651c0(CVehicle* v) {
    int* pool = gVehPoolRaw;
    int idx = ((intptr_t)v - pool[0]) / 0xa18;
    return ((unsigned char*)pool[1])[idx] + (idx << 8);
}

// 0x5651f0
int Func_5651f0(int handle) {
    int* pool = gVehPoolRaw;
    int idx = handle >> 8;
    if (((char*)pool[1])[idx] == (char)handle)
        return idx * 0xa18 + pool[0];
    return 0;
}

// Draft pool helpers (object pool, slot size 0x19c), first pass.
class CObject;
extern int* gObjectPoolRaw; // 0xc018b4: object pool header, [0] objects base, [1] flags

// 0x565220
int Func_565220(CObject* o) {
    int* pool = gObjectPoolRaw;
    int idx = ((intptr_t)o - pool[0]) / 0x19c;
    return ((unsigned char*)pool[1])[idx] + (idx << 8);
}

// 0x565250
CObject* Func_565250(int handle) {
    int* pool = gObjectPoolRaw;
    int idx = handle >> 8;
    if (((char*)pool[1])[idx] == (char)handle)
        return (CObject*)(pool[0] + idx * 0x19c);
    return 0;
}

struct CObjDel_565280 {
    virtual void* DeletingDtor(unsigned flags);
}; // vtable slot 0 (deleting dtor)
struct CObjCtor_565280 {
    void* Construct(int model, bool b); // 0x5b8f40 (ctor on this, returns it)
};
bool Func_76cd00(char* obj);      // 0x76cd00
void* Func_5b90b0(unsigned size); // 0x5b90b0 CObject::operator new (pool slot)
void WorldRemove(char* e);        // 0x57c480
void WorldAdd(char* e);           // 0x57c410

// 0x565280
// Draft-faithful: a non-free slot in state 3 is deleted; otherwise it is moved into a fresh
// object of the same model (the copy keeps 0x19c bytes), and the old slot is deleted.
void MakeSureSlotInObjectPoolIsEmpty_45a(int slot) {
    int* pool = gObjectPoolRaw;
    if ((signed char)((unsigned char*)pool[1])[slot] < 0)
        return;
    char* obj = (char*)(pool[0] + slot * 0x19c);
    if (*(unsigned char*)(obj + 0x13c) == 3) {
        WorldRemove(obj);
        ((CObjDel_565280*)obj)->DeletingDtor(1);
        return;
    }
    if (Func_76cd00(obj))
        return;
    void* mem = Func_5b90b0(0x17c);
    void* dst = mem ? ((CObjCtor_565280*)mem)->Construct(*(short*)(obj + 0x22), false) : 0;
    WorldRemove(obj);
    memcpy(dst, obj, 0x19c);
    WorldAdd((char*)dst);
    *(void**)(obj + 0x18) = 0;
    ((CObjDel_565280*)obj)->DeletingDtor(1);
    *(int*)((char*)dst + 0x24) = 0;
}

struct CBitView8_565380 {
    CBitView8_565380* Func_565380(unsigned int count, unsigned int unused);
};

// 0x565380
// Same shape as the 0x565440 view ctor with an 8-byte stride (count * 8, saturated on overflow).
CBitView8_565380* CBitView8_565380::Func_565380(unsigned int count, unsigned int unused) {
    unsigned int bytes = (count > 0x1fffffffu) ? 0xffffffffu : count * 8; // mul overflow -> all ones
    unsigned int* p = (unsigned int*)this;
    p[0] = Func_852ef2(bytes);
    p[1] = Func_852ef2(count);
    *((unsigned char*)p + 0x10) = 1;
    p[2] = count;
    p[3] = 0xffffffffu;
    for (int i = 0; i < (int)count; i++) {
        ((unsigned char*)p[1])[i] = ((unsigned char*)p[1])[i] | 0x80;
        ((unsigned char*)p[1])[i] = ((unsigned char*)p[1])[i] & 0x80;
    }
    return this;
}

// Object pool init for 0x38-byte slots (layout of ObjectPool<T>: +0x0 objects, +0x4 flags, +0x8 size,
// +0xc firstFree, +0x10 ownsArrays, +0x11 creating). First pass, name from the pool layout only.
struct PoolInit38_565720 {
    void* objects;
    PoolFlags* flags;
    int size;
    int firstFree;
    bool ownsArrays;
    bool creating;
    PoolInit38_565720* Func_565720(int n, int unused);
};

// 0x565720
PoolInit38_565720* PoolInit38_565720::Func_565720(int n, int unused) {
    unsigned long long bytes = (unsigned long long)(unsigned)n * 0x38;
    objects = ::operator new((bytes >> 32) ? 0xffffffffu : (unsigned)bytes);
    flags = (PoolFlags*)::operator new((unsigned)n);
    ownsArrays = true;
    size = n;
    firstFree = -1;
    for (int i = 0; i < n; i++) {
        ((unsigned char*)flags)[i] |= 0x80;
        ((unsigned char*)flags)[i] &= 0x80;
    }
    return this;
}

// Object pool init for 0x19c-byte slots (same layout as PoolInit38_565720). First pass.
struct PoolInit19c_5657e0 {
    void* objects;
    PoolFlags* flags;
    int size;
    int firstFree;
    bool ownsArrays;
    bool creating;
    PoolInit19c_5657e0* Func_5657e0(int n, int unused);
};

// 0x5657e0
PoolInit19c_5657e0* PoolInit19c_5657e0::Func_5657e0(int n, int unused) {
    unsigned long long bytes = (unsigned long long)(unsigned)n * 0x19c;
    objects = ::operator new((bytes >> 32) ? 0xffffffffu : (unsigned)bytes);
    flags = (PoolFlags*)::operator new((unsigned)n);
    ownsArrays = true;
    size = n;
    firstFree = -1;
    for (int i = 0; i < n; i++) {
        ((unsigned char*)flags)[i] |= 0x80;
        ((unsigned char*)flags)[i] &= 0x80;
    }
    return this;
}

// Object pool init for 0x38-byte slots at 0x565880 (same shape as PoolInit38_565720). First pass.
struct PoolInit38_565880 {
    void* objects;
    PoolFlags* flags;
    int size;
    int firstFree;
    bool ownsArrays;
    bool creating;
    PoolInit38_565880* Func_565880(int n, int unused);
};

// 0x565880
PoolInit38_565880* PoolInit38_565880::Func_565880(int n, int unused) {
    unsigned int bytes = ((unsigned)n > 0x1249249u) ? 0xffffffffu : (unsigned)n * 0x38; // mul overflow -> all ones
    objects = ::operator new(bytes);
    flags = (PoolFlags*)::operator new((unsigned)n);
    ownsArrays = true;
    size = n;
    firstFree = -1;
    for (int i = 0; i < n; i++) {
        ((unsigned char*)flags)[i] |= 0x80;
        ((unsigned char*)flags)[i] &= 0x80;
    }
    return this;
}

// Object pool init for 0x30-byte slots at 0x565940 (same shape as PoolInit38_565720). First pass.
struct PoolInit30_565940 {
    void* objects;
    PoolFlags* flags;
    int size;
    int firstFree;
    bool ownsArrays;
    bool creating;
    PoolInit30_565940* Func_565940(int n, int unused);
};

// 0x565940
PoolInit30_565940* PoolInit30_565940::Func_565940(int n, int unused) {
    unsigned int bytes = ((unsigned)n > 0x1555555u) ? 0xffffffffu : (unsigned)n * 0x30; // mul overflow -> all ones
    objects = ::operator new(bytes);
    flags = (PoolFlags*)::operator new((unsigned)n);
    ownsArrays = true;
    size = n;
    firstFree = -1;
    for (int i = 0; i < n; i++) {
        ((unsigned char*)flags)[i] |= 0x80;
        ((unsigned char*)flags)[i] &= 0x80;
    }
    return this;
}

// 0x565a00
// Draft: same shape as Func_565440, entry stride 0x80. Byte count is a 64-bit product; overflow saturates to all ones.
CBranchBulkView_560fe0* CBranchBulkView_560fe0::Func_565a00(unsigned int count, unsigned int unused) {
    unsigned long long wide = (unsigned long long)count * 0x80u;
    unsigned int bytes = (wide >> 32) ? 0xffffffffu : (unsigned int)wide;
    unsigned int* p = (unsigned int*)this;
    p[0] = Func_852ef2(bytes);
    p[1] = Func_852ef2(count);
    *((unsigned char*)p + 0x10) = 1;
    p[2] = count;
    p[3] = 0xffffffffu;
    for (unsigned int i = 0; (int)i < (int)count; i++) {
        ((unsigned char*)p[1])[i] = (((unsigned char*)p[1])[i] | 0x80) & 0x80;
    }
    return this;
}

// 0x565ac0
// Draft: same shape as Func_565440, entry stride 0x44. Byte count is a 64-bit product; overflow saturates to all ones.
CBranchBulkView_560fe0* CBranchBulkView_560fe0::Func_565ac0(unsigned int count, unsigned int unused) {
    unsigned long long wide = (unsigned long long)count * 0x44u;
    unsigned int bytes = (wide >> 32) ? 0xffffffffu : (unsigned int)wide;
    unsigned int* p = (unsigned int*)this;
    p[0] = Func_852ef2(bytes);
    p[1] = Func_852ef2(count);
    *((unsigned char*)p + 0x10) = 1;
    p[2] = count;
    p[3] = 0xffffffffu;
    for (unsigned int i = 0; (int)i < (int)count; i++) {
        ((unsigned char*)p[1])[i] = (((unsigned char*)p[1])[i] | 0x80) & 0x80;
    }
    return this;
}

// Pool constructors (ObjectPool<T>, the derived struct only carries the out-of-line ctor, as in
// src/IplStore.cpp): count elements of the slot size, then count flag bytes set to 0x80. The slot types
// are unknown (placeholders by size). The original takes a second stack argument it never reads (ret 0x8).
struct PoolSlot_565b80 {
    char b[100];
};
struct CPool_565b80 : ObjectPool<PoolSlot_565b80> {
    CPool_565b80(unsigned int count, int unused); // 0x565b80
};
struct PoolSlot_565c40 {
    char b[420];
};
struct CPool_565c40 : ObjectPool<PoolSlot_565c40> {
    CPool_565c40(unsigned int count, int unused); // 0x565c40
};
struct PoolSlot_565d00 {
    char b[36];
};
struct CPool_565d00 : ObjectPool<PoolSlot_565d00> {
    CPool_565d00(unsigned int count, int unused); // 0x565d00
};
struct PoolSlot_565dc0 {
    char b[32];
};
struct CPool_565dc0 : ObjectPool<PoolSlot_565dc0> {
    CPool_565dc0(unsigned int count, int unused); // 0x565dc0
};
struct PoolSlot_565e80 {
    char b[660];
};
struct CPool_565e80 : ObjectPool<PoolSlot_565e80> {
    CPool_565e80(unsigned int count, int unused); // 0x565e80
};
struct PoolSlot_565f40 {
    char b[196];
};
struct CPool_565f40 : ObjectPool<PoolSlot_565f40> {
    CPool_565f40(unsigned int count, int unused); // 0x565f40
};

// 0x565b80
CPool_565b80::CPool_565b80(unsigned int count, int) {
    unsigned long long n = (unsigned long long)count * 0x64;
    objects = (PoolSlot_565b80*)::operator new(n >> 32 ? 0xffffffffu : (unsigned int)n);
    flags = (PoolFlags*)::operator new(count);
    ownsArrays = true;
    size = count;
    firstFree = -1;
    for (int i = 0; i < (int)count; i++) {
        ((unsigned char*)flags)[i] |= 0x80;
        ((unsigned char*)flags)[i] &= 0x80;
    }
}

// 0x565c40
CPool_565c40::CPool_565c40(unsigned int count, int) {
    unsigned long long n = (unsigned long long)count * 0x1a4;
    objects = (PoolSlot_565c40*)::operator new(n >> 32 ? 0xffffffffu : (unsigned int)n);
    flags = (PoolFlags*)::operator new(count);
    ownsArrays = true;
    size = count;
    firstFree = -1;
    for (int i = 0; i < (int)count; i++) {
        ((unsigned char*)flags)[i] |= 0x80;
        ((unsigned char*)flags)[i] &= 0x80;
    }
}

// 0x565d00
CPool_565d00::CPool_565d00(unsigned int count, int) {
    unsigned long long n = (unsigned long long)count * 0x24;
    objects = (PoolSlot_565d00*)::operator new(n >> 32 ? 0xffffffffu : (unsigned int)n);
    flags = (PoolFlags*)::operator new(count);
    ownsArrays = true;
    size = count;
    firstFree = -1;
    for (int i = 0; i < (int)count; i++) {
        ((unsigned char*)flags)[i] |= 0x80;
        ((unsigned char*)flags)[i] &= 0x80;
    }
}

// 0x565dc0
CPool_565dc0::CPool_565dc0(unsigned int count, int) {
    unsigned long long n = (unsigned long long)count * 0x20;
    objects = (PoolSlot_565dc0*)::operator new(n >> 32 ? 0xffffffffu : (unsigned int)n);
    flags = (PoolFlags*)::operator new(count);
    ownsArrays = true;
    size = count;
    firstFree = -1;
    for (int i = 0; i < (int)count; i++) {
        ((unsigned char*)flags)[i] |= 0x80;
        ((unsigned char*)flags)[i] &= 0x80;
    }
}

// 0x565e80
CPool_565e80::CPool_565e80(unsigned int count, int) {
    unsigned long long n = (unsigned long long)count * 0x294;
    objects = (PoolSlot_565e80*)::operator new(n >> 32 ? 0xffffffffu : (unsigned int)n);
    flags = (PoolFlags*)::operator new(count);
    ownsArrays = true;
    size = count;
    firstFree = -1;
    for (int i = 0; i < (int)count; i++) {
        ((unsigned char*)flags)[i] |= 0x80;
        ((unsigned char*)flags)[i] &= 0x80;
    }
}

// 0x565f40
CPool_565f40::CPool_565f40(unsigned int count, int) {
    unsigned long long n = (unsigned long long)count * 0xc4;
    objects = (PoolSlot_565f40*)::operator new(n >> 32 ? 0xffffffffu : (unsigned int)n);
    flags = (PoolFlags*)::operator new(count);
    ownsArrays = true;
    size = count;
    firstFree = -1;
    for (int i = 0; i < (int)count; i++) {
        ((unsigned char*)flags)[i] |= 0x80;
        ((unsigned char*)flags)[i] &= 0x80;
    }
}

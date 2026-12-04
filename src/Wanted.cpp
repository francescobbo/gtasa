#include "Vector.h"
#include <windows.h>
#include "Ped.h"
#include "Wanted.h"
#include "Vehicle.h"
#include "Pool.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "Unk_56061a.h"
#include "BaseModelInfo.h"

// Unit 0x57abf0-0x57c2e0 (split from unit_56061a.cpp; start: low objmap boundary, behaviour agrees): wanted level.
class CUnk_56061a;
class CUnk_4437ab;
extern CUnk_4437ab g_c0fd80; // 0xc0fd80
extern CUnk_56061a g_c0fed8; // 0xc0fed8
extern CUnk_56061a g_c0fee0; // 0xc0fee0
extern int g_940880;         // 0x940880
extern int gMaxChaos;        // 0x940884
extern char g_c0fee4;        // 0xc0fee4

class CUnk_4437ab { // placeholder: class unknown
public:
    void Func_4504d0(); // 0x4504d0
};

extern int g_c0fed8_57a;   // 0xc0fed8
extern short g_c0fedc_57a; // 0xc0fedc
extern int g_c0fee0_57a;   // 0xc0fee0
struct CObj_c0fd80 {
    void Func_450350(); // 0x450350
};
extern CObj_c0fd80 gObj_c0fd80; // 0xc0fd80
class CUnk_57abf0 {             // placeholder: class unknown (row 0x57abf0)
public:
    bool Func_57b430(int a0);
    bool Func_57b930(int a0, int a1);
    void Func_57b580(int); // 0x57b580
    void Func_57b690(int a0);
    void Func_57b660(int a0); // 0x57b660
    char pad_0[0x2c];
    int field_2c; // +0x2c
    int field_30; // +0x30
    char pad_34[0x1c0];
    int field_1f4[1]; // +0x1f4
};

// 0x57abf0
void Func_57abf0() {
    g_c0fed8_57a = 0;
    g_c0fedc_57a = 0;
    gObj_c0fd80.Func_450350();
    g_c0fee0_57a = 0;
}

extern unsigned char gPlayerIndex;                    // 0xc100bc
extern char* gPlayers[];                              // 0xc100d0 (0x190 per player: ped +0)
extern int gCurrArea;                                 // 0xbffbe4
extern CBaseModelInfo* gModelInfos[];                 // 0xb12818
void TransformEntryExitPosition(float* pos);          // 0x441c00
char* FindSmallestZone(float* pos, char skipFlagged); // 0x585d70
void Func_594c80(int a, int b);                       // 0x594c80
void Func_595080(int a0);                             // 0x595080
struct CText_57a {
    int Func_6cda20(int*);
}; // placeholder, as World.cpp
extern CText_57a gText; // 0x949960
// the zone the player is in (+0) and a countdown (+4) while it shows; pushes its name to the HUD
// 0x57ac30
void CUnk_56061a::Func_57ac30() {
    char* b = (char*)this;
    char* ped = gPlayers[gPlayerIndex * 100];
    float pos[3];
    int name; // sic: read uninitialised when there is no zone
    if (*(unsigned*)(ped + 0x46c) & 0x100) {
        char* veh = *(char**)(ped + 0x58c);
        float* v = *(char**)(veh + 0x14) ? (float*)(*(char**)(veh + 0x14) + 0x30) : (float*)(veh + 4);
        pos[0] = v[0];
        pos[1] = v[1];
        pos[2] = v[2];
    } else {
        float* v = *(char**)(ped + 0x14) ? (float*)(*(char**)(ped + 0x14) + 0x30) : (float*)(ped + 4);
        pos[0] = v[0];
        pos[1] = v[1];
        pos[2] = v[2];
        TransformEntryExitPosition(pos);
    }
    char* zone = FindSmallestZone(pos, 0);
    if (!zone) {
        *(char**)b = zone;
        (*(short*)&this->field_4) = 0;
    }
    char* cur = *(char**)b;
    if ((zone == cur || gCurrArea) && cur || zone && cur && *(int*)(zone + 8) == *(int*)(cur + 8) && *(int*)(zone + 0xc) == *(int*)(cur + 0xc)) {
        if ((*(short*)&this->field_4))
            (*(short*)&this->field_4) -= 1;
    } else {
        *(char**)b = zone;
        (*(short*)&this->field_4) = 250;
    }
    if (*(char**)b)
        name = ((CUnk_56061a*)*(char**)b)->Func_585a00();
    Func_594c80(name, 0);
}

// the player's vehicle (+0) when in one; its model's name to the HUD
// 0x57ad50
void CUnk_56061a::Func_57ad50() {
    char* ped = gPlayers[gPlayerIndex * 100];
    if (*(unsigned*)(ped + 0x46c) & 0x100) {
        char* veh = *(char**)(ped + 0x58c);
        *(char**)this = veh;
        if (veh) {
            Func_595080(gText.Func_6cda20((int*)(((char*)gModelInfos[*(short*)(veh + 0x22)]) + 0x32)));
            return;
        }
    } else {
        *(char**)this = 0;
    }
    Func_595080(0);
}

// 0x57adb0
void Func_57adb0() {
    g_c0fed8.Func_57ac30();
    g_c0fd80.Func_4504d0();
    g_c0fee0.Func_57ad50();
}

// 0x57add0
void Func_57add0() {
    g_940880 = 6;
    gMaxChaos = 9200;
    g_c0fee4 = 0;
}

extern int gMaxChaos;                             // 0x940884
extern unsigned gTimeMs;                          // 0xc0fd74
void IncrementStat(unsigned short stat, float v); // 0x572cd0
// wanted level (+0x2c) from the chaos value (+0), clamped to the maximum (0x940884);
// +0x19/+0x1a/+0x1c cop counts per level (placeholder meaning)
// 0x57adf0
void CUnk_56061a::Func_57adf0() {
    CUnk_56061a* b = this;
    int old = this->field_2c;
    if (*(int*)b > gMaxChaos)
        *(int*)b = gMaxChaos;
    int chaos = *(int*)b;
    if (chaos >= 4600) {
        IncrementStat(0x83, (float)(6 - old));
        this->field_2c = 6;
        *(short*)((char*)b + 0x19) = 0x30a;
        (*(short*)&this->pad_1c) = 30;
    } else if (chaos >= 2400) {
        IncrementStat(0x83, (float)(5 - old));
        this->field_2c = 5;
        *(short*)((char*)b + 0x19) = 0x308;
        (*(short*)&this->pad_1c) = 24;
    } else if (chaos >= 1200) {
        IncrementStat(0x83, (float)(4 - old));
        this->field_2c = 4;
        *(short*)((char*)b + 0x19) = 0x206;
        (*(short*)&this->pad_1c) = 18;
    } else if (chaos >= 550) {
        IncrementStat(0x83, (float)(3 - old));
        this->field_2c = 3;
        *(short*)((char*)b + 0x19) = 0x204;
        (*(short*)&this->pad_1c) = 12;
    } else if (chaos >= 180) {
        IncrementStat(0x83, (float)(2 - old));
        this->field_2c = 2;
        *(short*)((char*)b + 0x19) = 0x203;
        (*(short*)&this->pad_1c) = 0;
    } else if (chaos >= 50) {
        IncrementStat(0x83, (float)(1 - old));
        this->field_2c = 1;
        *(short*)((char*)b + 0x19) = 0x101;
        (*(short*)&this->pad_1c) = 0;
    } else {
        if (old == 1)
            IncrementStat(0x84, 1.0f);
        this->field_2c = 0;
        *(short*)((char*)b + 0x19) = 0;
        (*(short*)&this->pad_1c) = 0;
    }
    if (old != this->field_2c)
        (*(int*)&this->pad_c) = gTimeMs;
    if (((char*)b)[0x1e] & 7) {
        *(short*)((char*)b + 0x19) = 0;
        (*(short*)&this->pad_1c) = 0;
    }
}

extern int g_940880;  // 0x940880
extern int gMaxChaos; // 0x940884
// 0x57afc0
void SetMaxWantedLevel(int level) {
    static const int chaos[7] = {0, 0x73, 0x16d, 0x36b, 0x708, 0xdac, 0x1af4};
    if ((unsigned)level <= 6) {
        g_940880 = level;
        gMaxChaos = chaos[level];
    }
}

// 0x57b0a0
int CUnk_56061a::Func_57b0a0() {
    if (field_2c != 4 && !(field_1e & 8)) {
        return 0;
    }
    return 1;
}

// 0x57b0c0
int CUnk_56061a::Func_57b0c0() {
    if (field_2c != 5 && !(field_1e & 16)) {
        return 0;
    }
    return 1;
}

// 0x57b0e0
int CUnk_56061a::Func_57b0e0() {
    if (field_2c != 6 && !(field_1e & 32)) {
        return 0;
    }
    return 1;
}

// 0 when flag bits 0-2 of +0x1e are set, 1 at level 3, 2 at levels 4-6, else 0
// 0x57b100
int CUnk_56061a::Func_57b100() {
    char* b = (char*)this;
    if (b[0x1e] & 7)
        return 0;
    int lvl = this->field_2c;
    if (lvl != 3)
        return (unsigned)(lvl - 4) <= 2 ? 2 : 0;
    return 1;
}

// clears the 16 crime records (0x1c each from +0x34)
// 0x57b140
void CUnk_56061a::Func_57b140() {
    int* p = (int*)((char*)this + 0x34);
    for (int i = 16; i; i--) {
        *p = 0;
        p += 7;
    }
}

char* FindPlayerWanted(int i); // 0x560f00
extern char g_c0fee4;          // 0xc0fee4
// 0x57b430
bool CUnk_57abf0::Func_57b430(int a0) {
    for (int i = 0; i < 10; i++) {
        if (field_1f4[i] == a0) {
            return true;
        }
    }
    return false;
}

// 0x57b460
void Func_57b460() {
    char* w = FindPlayerWanted(-1); // the player record's +4: the object 0x57b100 and friends read
    if (w[0x1e] & 7 || *(int*)(w + 0x2c) != 3 && (unsigned)(*(int*)(w + 0x2c) - 4) > 2)
        g_c0fee4 = 1;
}

// wanted-state reset (the object 0x564830 creates, 0x29c): counters, 16 records of 0x1c, flags
// behavioural
// 0x57b490
void CUnk_56061a::Func_57b490() {
    char* b = (char*)this;
    b[0x1e] &= 0xc0;
    (*(float*)&this->field_14) = 1.0f;
    for (int o = 0; o <= 0x10; o += 4)
        *(int*)(b + o) = 0;
    this->field_18 = 0;
    b[0x28] = 0;
    b[0x298] = 0;
    this->field_2c = 0;
    (*(int*)&this->field_30) = 0;
    (*(int*)&this->field_1a) = 0;
    for (int o = 0x1f4; o <= 0x218; o += 4)
        *(int*)(b + o) = 0;
    for (int i = 0; i < 16; i++)
        *(int*)(b + 0x34 + i * 0x1c) = 0;
}

// 0x57b510
void CUnk_56061a::Func_57b510() { Func_57b490(); }

// 0x57b520
int CUnk_56061a::Func_57b520(int a0, int a1, int a2, bool a3) { return Func_57b160(a0, a2, a1, 0, a3); }

struct CPoolRaw_57b {
    char* objects;
    unsigned char* flags;
    int size;
};
extern CPoolRaw_57b* gPedPool;     // 0xc018a8
extern CPoolRaw_57b* gVehiclePool; // 0xc018ac
struct CUnk_5faa00;
void* FindPlayerVehicle_560da0(int i, bool b); // 0x560da0
// peds with +0x598 == 6 that pass 0x5fbea0, and vehicles (flag +0x428 bit 0 or model 0x1f1, not the
// player's, status not 4/5) closer than radius to (x, y, z)
// 0x57b690
void CUnk_57abf0::Func_57b690(int a0) {
    if (field_2c < field_30) {
        Func_57b580(field_30);
    }
    if (a0 > field_2c) {
        Func_57b580(a0);
    }
}

// 0x57b660
void CUnk_57abf0::Func_57b660(int a0) {
    if (a0 > g_940880) {
        SetMaxWantedLevel(a0);
    }
    Func_57b580(a0);
    ((CUnk_56061a*)this)->Func_57adf0();
}

// 0x57b710
int Func_57b710(float x, float y, float z, float radius) {
    CPoolRaw_57b* pool = gPedPool;
    int n = 0;
    for (int i = pool->size; i;) {
        i--;
        if (pool->flags[i] & 0x80)
            continue;
        CPed* e = (CPed*)(pool->objects + i * 0x7c4);
        if (!((char*)e) || e->m_pedType != 6)
            continue;
        if (!((CPed*)((char*)e))->IsAlive())
            continue;
        float* v = (*(char**)&e->m_matrix) ? (float*)((*(char**)&e->m_matrix) + 0x30) : (float*)(((char*)e) + 4);
        float dx = x - v[0], dy = y - v[1], dz = z - v[2];
        if (sqrtf(dx * dx + dy * dy + dz * dz) < radius)
            n++;
    }
    pool = gVehiclePool;
    for (int i = pool->size; i;) {
        i--;
        if (pool->flags[i] & 0x80)
            continue;
        char* e = pool->objects + i * 0xa18;
        if (!e)
            continue;
        if (!(e[0x428] & 1) && *(short*)(e + 0x22) != 0x1f1)
            continue;
        if (e == FindPlayerVehicle_560da0(-1, 0))
            continue;
        unsigned char st = (unsigned char)e[0x36] >> 3;
        if (st == 4 || st == 5)
            continue;
        float* v = *(char**)(e + 0x14) ? (float*)(*(char**)(e + 0x14) + 0x30) : (float*)(e + 4);
        float dx = x - v[0], dy = y - v[1], dz = z - v[2];
        if (sqrtf(dx * dx + dy * dy + dz * dz) < radius)
            n++;
    }
    return n;
}

// crime records: reported after 500 ms (0x57b240), forgotten after 10 s
// 0x57b8c0
void CUnk_56061a::Func_57b8c0() {
    char* r = (char*)this + 0x4c;
    for (int i = 16; i; i--, r += 0x1c) {
        int type = *(int*)(r - 0x18);
        if (!type)
            continue;
        if (gTimeMs > *(unsigned*)(r - 0x10) + 500 && !r[0]) {
            Func_57b240(type, (float*)(r - 0xc), r[1]);
            r[0] = 1;
        }
        if (gTimeMs > *(unsigned*)(r - 0x10) + 10000)
            *(int*)(r - 0x18) = 0;
    }
}

char* FindPlayerPed(int player); // 0x560ee0 the player's ped (-1: the current player)
extern float g_8a3e6c;           // 0x8a3e6c FLT_MAX
// the a1 slots (+0x1f4..) nearest to the player whose entity is at a0 (up to 10 slots):
// bool: a0 is among those a1 nearest (the squared distance is from the player's position)
// 0x57b930
bool CUnk_57abf0::Func_57b930(int a0, int a1) {
    int list[10];
    int result[10] = {0};
    float dist[10];
    int n = 0;
    for (int i = 0; i < 10; i++) {
        if (field_1f4[i])
            list[n++] = field_1f4[i];
    }
    // the position: the matrix's +0x30 when there is one, else the entity's +4
    CPed* ref = (CPed*)(FindPlayerPed(-1));
    float* rp = (*(char**)&ref->m_matrix) ? (float*)((*(char**)&ref->m_matrix) + 0x30) : (float*)(((char*)ref) + 4);
    for (int i = 0; i < n; i++) {
        char* e = (char*)list[i];
        float* p = *(char**)(e + 0x14) ? (float*)(*(char**)(e + 0x14) + 0x30) : (float*)(e + 4);
        float dx = rp[0] - p[0];
        float dy = rp[1] - p[1];
        float dz = rp[2] - p[2];
        dist[i] = dx * dx + dy * dy + dz * dz;
    }
    float big = g_8a3e6c;
    for (int k = 0; k < a1; k++) {
        float min = big;
        int idx = -1;
        for (int i = 0; i < n; i++) {
            if (dist[i] < min) {
                min = dist[i];
                idx = i;
            }
        }
        if (idx != -1) {
            result[k] = list[idx];
            dist[idx] = big;
            list[idx] = 0;
        }
    }
    for (int k = 0; k < a1; k++) {
        if (result[k] == a0)
            return true;
    }
    return false;
}

// 0x57be20
void CUnk_56061a::Func_57be20(int cop) {
    int* list = (int*)((char*)this + 0x1f4);
    for (int i = 0; i < 10; i++)
        if (list[i] == cop) {
            list[i] = 0;
            ((char*)this)[0x18]--;
            return;
        }
}

extern short gWeatherRegion;                           // 0xd0d064 (placeholder meaning)
float* FindPlayerCoors_560ce0(float* out, int player); // 0x560ce0
void CheckRestrictedAreas(char a);                     // 0x444410
void SetStatValue(unsigned short stat, float v);       // 0x570900
void Func_572f40(unsigned short stat, float v);        // 0x572f40
// per-frame update of the wanted state (behavioural)
// 0x57beb0
void CUnk_56061a::Func_57beb0() {
    char* b = (char*)this;
    if (this->field_2c >= 5) {
        if (!b[0x28]) {
            (*(unsigned int*)&this->pad_1f[1]) = 0;
            b[0x28] = 1;
            (*(unsigned int*)&this->pad_1f[5]) = gTimeMs;
        }
        if (b[0x28] && gTimeMs - (*(unsigned int*)&this->pad_1f[5]) > 1000) {
            (*(unsigned int*)&this->pad_1f[1]) += 1;
            (*(unsigned int*)&this->pad_1f[5]) = gTimeMs;
        }
    } else if (b[0x28]) {
        Func_572f40(0x33, (float)(*(unsigned int*)&this->pad_1f[1]));
        SetStatValue(0x34, (float)(*(unsigned int*)&this->pad_1f[1]));
        b[0x28] = 0;
    }
    if (gTimeMs > (*(unsigned int*)&this->field_10) + 20000) {
        (*(int*)&this->field_4) = 0;
        (*(int*)&this->field_30) = 0;
    }
    if (gTimeMs - (*(unsigned int*)&this->field_8) > 1000) {
        bool calm = gWeatherRegion == 0 || gWeatherRegion == 4;
        if (this->field_2c <= 1 || calm && !gCurrArea) {
            if (FindPlayerVehicle_560da0(-1, 0) && (((CVehicle*)FindPlayerVehicle_560da0(-1, 0))->Func_70c4c0() || *(int*)((char*)FindPlayerVehicle_560da0(-1, 0) + 0x594) == 4 || *(int*)((char*)FindPlayerVehicle_560da0(-1, 0) + 0x594) == 3)) {
                (*(unsigned int*)&this->field_8) = gTimeMs;
            } else {
                float tmp[3];
                float* p = FindPlayerCoors_560ce0(tmp, -1);
                if (!Func_57b710(p[0], p[1], p[2], 18.0f)) {
                    (*(unsigned int*)&this->field_8) = gTimeMs;
                    if (calm)
                        *(int*)b -= 2;
                    else
                        *(int*)b -= 1;
                    *(int*)b &= (*(int*)b < 0) - 1;
                    Func_57adf0();
                    CheckRestrictedAreas(1);
                }
            }
        } else {
            (*(unsigned int*)&this->field_8) = gTimeMs;
        }
        Func_57b8c0();
        unsigned char count = 0;
        bool gap = false, broken = false;
        int* list = (int*)(b + 0x1f4);
        for (int i = 0; i < 10; i++) {
            if (!list[i])
                gap = true;
            else {
                count++;
                if (gap)
                    broken = true;
            }
        }
        if (count != (unsigned char)b[0x18]) {
            printf("CopPursuit total messed up: re-setting\n");
            b[0x18] = count;
        }
        if (broken) {
            printf("CopPursuit pointer list messed up: re-sorting\n");
            bool done = true;
            for (unsigned char i = 0; i < 10; i++) {
                if (list[i])
                    continue;
                unsigned char j;
                for (j = i; j < 10; j++)
                    if (list[j])
                        break;
                if (j < 10) {
                    list[i] = list[j];
                    list[j] = 0;
                    done = false;
                } else if (done)
                    break;
            }
        }
    }
    char hasFlags = (b[0x1e] & 7) != 0;
    if (b[0x298] != hasFlags) {
        Func_57adf0();
        b[0x298] = (b[0x1e] & 7) != 0;
    }
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_940878; // 0x940878
// 0x89ae00 target: ??__Eg_c0fed4@@YAXXZ
float g_c0fed4 = g_940878 * 10.0; // 0xc0fed4

// 0x57b400
void Func_57b400(int param_1, int param_2, char* param_3) {
    int iVar1;

    iVar1 = 0;
    do {
        if (*(int*)(param_2 + iVar1 * 4) == param_1) {
            *(unsigned int*)(param_2 + iVar1 * 4) = 0;
            *param_3 = *param_3 + -1;
            return;
        }
        iVar1 = iVar1 + 1;
    } while (iVar1 < 10);
    return;
}

extern unsigned int gDraft_c0fd74;          // 0xc0fd74
int BulkCall_57bce0(int, int);              // 0x57bce0
unsigned int BulkCall_560f00(unsigned int); // 0x560f00
void BulkCall_572cd0(unsigned int, float);  // 0x572cd0
void BulkCall_57b400(int, int, char*);      // 0x57b400

// Field offsets follow the original object layout.
class CBulkCallView_57abf0 {
public:
    void Func_57b6c0();
};

// 0x57b6c0
void CBulkCallView_57abf0::Func_57b6c0() {
    unsigned int* param_1 = (unsigned int*)this;
    unsigned int* puVar1;
    int iVar2;

    BulkCall_572cd0((unsigned int)(0x84), (float)((float)(int)param_1[0xb]));
    puVar1 = (unsigned int*)BulkCall_560f00((unsigned int)(0xffffffff));
    param_1[1] = *puVar1;
    iVar2 = BulkCall_560f00((unsigned int)(0xffffffff));
    param_1[0xc] = *(unsigned int*)(iVar2 + 0x2c);
    param_1[4] = gDraft_c0fd74;
    *param_1 = 0;
    param_1[0xb] = 0;
    return;
}

// 0x57be60
void CWanted::Func_57be60() {
    int param_1 = (intptr_t)this;
    int iVar1;
    int iVar2;
    int iVar3;

    if ((*(unsigned char*)&this->pad_19[0]) < this->field_18) {
        iVar1 = param_1 + 500;
        do {
            iVar2 = BulkCall_57bce0((int)(0), (int)(iVar1));
            iVar3 = 0;
            do {
                if (*(int*)(iVar1 + iVar3 * 4) == iVar2) {
                    *(unsigned int*)(iVar1 + iVar3 * 4) = 0;
                    (*(char*)&this->field_18) = (*(char*)&this->field_18) + -1;
                    break;
                }
                iVar3 = iVar3 + 1;
            } while (iVar3 < 10);
        } while ((*(unsigned char*)&this->pad_19[0]) < this->field_18);
    }
    return;
}

// 0x57c160
unsigned int Func_57c160(unsigned int param_1, unsigned char param_2, unsigned int param_3, unsigned char* param_4) {
    int iVar1;

    if (param_2 == 0) {
        return 0;
    }
    while (true) {
        if (*param_4 < param_2) {
            return 1;
        }
        iVar1 = BulkCall_57bce0((int)(param_1), (int)(param_3));
        if (iVar1 == 0) break;
        BulkCall_57b400((int)(iVar1), (int)(param_3), (char*)(param_4));
    }
    return 0;
}

// Fields of CWanted used here: +0x18 count, +0x19 limit, +0x1e flags, +0x1f4 int[10] (see Wanted.h).
class CWanted_57abf0 {
public:
    bool Func_57c1b0(void* ped);
    bool Func_57c250(void* ped);
};

// 0x57c1b0
bool CWanted_57abf0::Func_57c1b0(void* ped) {
    unsigned char* w = (unsigned char*)this;
    unsigned int copy[10];
    unsigned char flag;
    int i;

    if (w[0x1e] & 7) return false;
    for (i = 0; i < 10; i++) copy[i] = ((unsigned int*)(w + 0x1f4))[i];
    flag = w[0x18];
    return Func_57c160((uintptr_t)ped, w[0x19], (uintptr_t)copy, &flag) != 0;
}

// 0x57c250
bool CWanted_57abf0::Func_57c250(void* ped) {
    unsigned char* w = (unsigned char*)this;
    int* arr = (int*)(w + 0x1f4);
    int i;

    if (!Func_57c1b0(ped)) return false;
    while (w[0x19] <= w[0x18]) {
        int victim = BulkCall_57bce0((intptr_t)ped, (intptr_t)arr);
        for (i = 0; i < 10; i++) {
            if (arr[i] == victim) {
                arr[i] = 0;
                w[0x18]--;
                break;
            }
        }
    }
    for (i = 0; i < 10; i++) {
        if (arr[i] == 0) {
            w[0x18]++;
            arr[i] = (intptr_t)ped;
            return true;
        }
    }
    return true;
}

class CTypedBulkCall_5fbea0 {
public:
    unsigned int Call(); // 0x5fbea0
};
unsigned int TypedBulkCall_560ee0(unsigned int); // 0x560ee0

// 0x57bce0
int Func_57bce0(int param_1, int param_2) {
    int iVar1;
    float fVar2;
    unsigned int uVar3;
    float* pfVar4;
    float* pfVar5;
    int iVar6;
    int local_c;
    float local_8;

    local_8 = 1.0;
    local_c = 0;
    if (param_1 != 0) {
        pfVar5 = (float*)(*(int*)(param_1 + 0x14) + 0x30);
        if (*(int*)(param_1 + 0x14) == 0) {
            pfVar5 = (float*)(param_1 + 4);
        }
        uVar3 = TypedBulkCall_560ee0((unsigned int)(0xffffffff));
        if (*(int*)(uVar3 + 0x14) == 0) {
            pfVar4 = (float*)(uVar3 + 4);
        } else {
            pfVar4 = (float*)(*(int*)(uVar3 + 0x14) + 0x30);
        }
        local_8 = (pfVar4[2] - pfVar5[2]) * (pfVar4[2] - pfVar5[2]) +
                  (*pfVar4 - *pfVar5) * (*pfVar4 - *pfVar5) +
                  (pfVar4[1] - pfVar5[1]) * (pfVar4[1] - pfVar5[1]);
        if (local_8 < 1.0) {
            local_8 = 1.0;
        }
    }
    iVar6 = 0;
    do {
        iVar1 = *(int*)(param_2 + iVar6 * 4);
        if (iVar1 != 0) {
            uVar3 = ((CTypedBulkCall_5fbea0*)(iVar1))->Call();
            iVar1 = *(int*)(param_2 + iVar6 * 4);
            if ((char)uVar3 == '\0') {
                return iVar1;
            }
            pfVar5 = (float*)(*(int*)(iVar1 + 0x14) + 0x30);
            if (*(int*)(iVar1 + 0x14) == 0) {
                pfVar5 = (float*)(iVar1 + 4);
            }
            uVar3 = TypedBulkCall_560ee0((unsigned int)(0xffffffff));
            if (*(int*)(uVar3 + 0x14) == 0) {
                pfVar4 = (float*)(uVar3 + 4);
            } else {
                pfVar4 = (float*)(*(int*)(uVar3 + 0x14) + 0x30);
            }
            fVar2 = (pfVar4[2] - pfVar5[2]) * (pfVar4[2] - pfVar5[2]) +
                    (pfVar4[1] - pfVar5[1]) * (pfVar4[1] - pfVar5[1]) +
                    (*pfVar4 - *pfVar5) * (*pfVar4 - *pfVar5);
            if (local_8 < fVar2) {
                local_c = *(int*)(param_2 + iVar6 * 4);
                local_8 = fVar2;
            }
        }
        iVar6 = iVar6 + 1;
    } while (iVar6 < 10);
    return local_c;
}

class CNextBulkCall_57adf0 {
public:
    void Call(); // 0x57adf0
};
extern unsigned char gNextDraft_9e0c99; // 0x9e0c99
extern unsigned int gNextDraft_940880;  // 0x940880

// Field offsets follow the original object layout.
class CNextBulkView_57abf0 {
public:
    void Func_57b580(int param_2);
};

// 0x57b580
void CNextBulkView_57abf0::Func_57b580(int param_2) {
    unsigned int* param_1 = (unsigned int*)this;
    unsigned int* puVar1;
    int iVar2;

    if (gNextDraft_9e0c99 == '\0') {
        if (gNextDraft_940880 < param_2) {
            param_2 = gNextDraft_940880;
        }
        puVar1 = param_1 + 0xd;
        iVar2 = 0x10;
        do {
            *puVar1 = 0;
            puVar1 = puVar1 + 7;
            iVar2 = iVar2 + -1;
        } while (iVar2 != 0);
        switch (param_2) {
            case 0:
                *param_1 = 0;
                break;
            case 1:
                *param_1 = 0x46;
                ((CNextBulkCall_57adf0*)(param_1))->Call();
                return;
            case 2:
                *param_1 = 200;
                ((CNextBulkCall_57adf0*)(param_1))->Call();
                return;
            case 3:
                *param_1 = 0x23a;
                ((CNextBulkCall_57adf0*)(param_1))->Call();
                return;
            case 4:
                *param_1 = 0x4c4;
                ((CNextBulkCall_57adf0*)(param_1))->Call();
                return;
            case 5:
                *param_1 = 0x974;
                ((CNextBulkCall_57adf0*)(param_1))->Call();
                return;
            case 6:
                *param_1 = 0x120c;
                ((CNextBulkCall_57adf0*)(param_1))->Call();
                return;
        }
        ((CNextBulkCall_57adf0*)(param_1))->Call();
    }
    return;
}

class CBranchBulkCall_57adf0 {
public:
    void Call(); // 0x57adf0
};
class CBranchBulkCall_57b160 {
public:
    unsigned int Call(int, int, int*, char, unsigned char); // 0x57b160
};
extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);
extern unsigned char gBranchDraft_9e0c99; // 0x9e0c99
int BranchBulkCall_446950();              // 0x446950

// Field offsets follow the original object layout.
class CBranchBulkView_57abf0 {
public:
    void Func_57b240(unsigned int param_2, unsigned int param_3, int unused0);
    void Func_57b540(int param_2, int* param_3, int param_4, unsigned int param_5);
};

// One 0x1c-byte record of the branch table at this+0x34 (16 records).
struct BranchRec_57b160 {
    int key0;
    int key1;
    int stamp;
    int v[3];
    unsigned char flag;
    unsigned char flag2;
};

// 0x57b160
unsigned int CBranchBulkCall_57b160::Call(int a2, int a3, int* a4, char a5, unsigned char a6) {
    BranchRec_57b160* recs = (BranchRec_57b160*)((char*)this + 0x34);
    int i;

    for (i = 0; i < 16; i++) {
        if (recs[i].key0 == a2 && recs[i].key1 == a3) {
            if (recs[i].flag != 0) return 1;
            if (a5 != 0) recs[i].flag = a5;
            return 0;
        }
    }
    // first free record (key0 == 0)
    for (i = 0; i < 16 && recs[i].key0 != 0; i++) {}
    if (i >= 16) return 0;
    recs[i].key0 = a2;
    recs[i].key1 = a3;
    recs[i].stamp = gDraft_c0fd74;
    recs[i].v[0] = a4[0];
    recs[i].v[1] = a4[1];
    recs[i].v[2] = a4[2];
    recs[i].flag = a5;
    recs[i].flag2 = a6;
    return 0;
}

extern short gBranchDraft_9e21f4; // 0x9e21f4 (1: crimes count 0.3 of the base)
class CBranchBulkCall_4f2460 {
public:
    void Call(int ev, int crime, void* pos); // 0x4f2460 the police scanner's crime report
};
// a crime of type crime: the chaos (+0) rises by the base (+0x14, scaled 0.3 while 0x9e21f4 == 1, none at
// 0 or below or while 0x446950) times the crime's weight (a third when seenOnly), at least to +0x4; the
// level is recomputed (0x57adf0) and a level rise is reported to the police scanner (+0x21c)
// 0x57b240
void CBranchBulkView_57abf0::Func_57b240(unsigned int crime, unsigned int pos, int seenOnly) {
    int* w = (int*)this;
    int oldLevel = w[0xb];
    if (gBranchDraft_9e0c99)
        return;
    float base = *(float*)&w[5];
    if (gBranchDraft_9e21f4 == 1)
        base = (float)(base * 0.30000001192092896);
    if (!(base > 0.0))
        base = 0.0f;
    if ((char)BranchBulkCall_446950())
        base = 0.0f;
    if ((char)seenOnly)
        base = (float)(base * 0.3330000042915344);
    if ((char)BranchBulkCall_446950())
        base = 0.0f;
    double k;
    switch (crime) {
        case 2:
        case 8:
        case 9: k = 5.0; break;
        case 3: k = 45.0; break;
        case 0x12: k = 35.0; break;
        case 0x13: k = 100.0; break;
        case 4: k = 30.0; break;
        case 5:
        case 0xb:
        case 0xe: k = 80.0; break;
        case 6: k = 15.0; break;
        case 7: k = 10.0; break;
        case 0xa: k = 18.0; break;
        case 0xc:
        case 0x10: k = 400.0; break;
        case 0x14: k = 70.0; break;
        case 0xd:
        case 0xf: k = 20.0; break;
        case 0x11: k = 25.0; break;
        case 0x15:
        case 0x16: k = 2.0; break;
        default: goto clamp;
    }
    w[0] = (int)(base * k + w[0]);
clamp:
    if (w[0] <= w[1])
        w[0] = w[1];
    ((CBranchBulkCall_57adf0*)w)->Call();
    if (w[0xb] > oldLevel)
        ((CBranchBulkCall_4f2460*)(w + 0x87))->Call(0xa4, crime, (void*)pos);
}

// 0x57b540
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CBranchBulkView_57abf0::Func_57b540(int param_2, int* param_3, int param_4, unsigned int param_5) {
    int param_1 = (intptr_t)this;
    unsigned int uVar1;

    uVar1 = ((CBranchBulkCall_57b160*)(param_1))->Call((int)(param_2), (int)(param_4), (int*)(param_3), (char)('\x01'), (unsigned char)((unsigned char)param_5));
    if ((char)uVar1 == '\0') {
        Func_57b240((unsigned int)param_2, (uintptr_t)param_3, (int)param_5);
    }
    return;
}

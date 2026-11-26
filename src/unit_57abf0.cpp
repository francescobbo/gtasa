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

// Unit 0x57abf0-0x57c2e0 (split from unit_56061a.cpp; start: low objmap boundary, behaviour agrees): wanted level.
class CUnk_56061a;
class CUnk_4437ab;
extern CUnk_4437ab g_c0fd80; // 0xc0fd80
extern CUnk_56061a g_c0fed8; // 0xc0fed8
extern CUnk_56061a g_c0fee0; // 0xc0fee0
extern int g_940880; // 0x940880
extern int g_940884; // 0x940884
extern char g_c0fee4; // 0xc0fee4

class CUnk_4437ab { // placeholder: class unknown
public:
    void Func_4504d0(); // 0x4504d0
};

extern int   g_c0fed8_57a; // 0xc0fed8
extern short g_c0fedc_57a; // 0xc0fedc
extern int   g_c0fee0_57a; // 0xc0fee0
struct CObj_c0fd80 {
    void Func_450350(); // 0x450350
};
extern CObj_c0fd80 gObj_c0fd80; // 0xc0fd80
class CUnk_57abf0 { // placeholder: class unknown (row 0x57abf0)
public:
    bool Func_57b430(int a0);
    void Func_57b580(int); // 0x57b580
    void Func_57b690(int a0);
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

extern unsigned char gPlayerIndex_57a; // 0xc100bc
extern char* gPlayerPeds_57a[];       // 0xc100d0 (0x190 per player: ped +0)
extern int gCurrArea_57a;             // 0xbffbe4
extern char* gModelInfos_57a[];       // 0xb12818
void Func_441c00(float* pos);                           // 0x441c00
char* FindSmallestZone_585d70(float* pos, char skipFlagged); // 0x585d70
void Func_594c80(int a, int b);                          // 0x594c80
void Func_595080(int a0);                                // 0x595080
struct CText_57a { int Func_6cda20(int*); };             // placeholder, as unit_57c2e0.cpp
extern CText_57a g_949960_57a;                           // 0x949960
// the zone the player is in (+0) and a countdown (+4) while it shows; pushes its name to the HUD
// 0x57ac30
void CUnk_56061a::Func_57ac30() {
    char* b = (char*)this;
    char* ped = gPlayerPeds_57a[gPlayerIndex_57a * 100];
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
        Func_441c00(pos);
    }
    char* zone = FindSmallestZone_585d70(pos, 0);
    if (!zone) {
        *(char**)b = zone;
        *(short*)(b + 4) = 0;
    }
    char* cur = *(char**)b;
    if ((zone == cur || gCurrArea_57a) && cur
        || zone && cur && *(int*)(zone + 8) == *(int*)(cur + 8) && *(int*)(zone + 0xc) == *(int*)(cur + 0xc)) {
        if (*(short*)(b + 4))
            *(short*)(b + 4) -= 1;
    } else {
        *(char**)b = zone;
        *(short*)(b + 4) = 250;
    }
    if (*(char**)b)
        name = ((CUnk_56061a*)*(char**)b)->Func_585a00();
    Func_594c80(name, 0);
}

// the player's vehicle (+0) when in one; its model's name to the HUD
// 0x57ad50
void CUnk_56061a::Func_57ad50() {
    char* ped = gPlayerPeds_57a[gPlayerIndex_57a * 100];
    if (*(unsigned*)(ped + 0x46c) & 0x100) {
        char* veh = *(char**)(ped + 0x58c);
        *(char**)this = veh;
        if (veh) {
            Func_595080(g_949960_57a.Func_6cda20((int*)(gModelInfos_57a[*(short*)(veh + 0x22)] + 0x32)));
            return;
        }
    } else {
        *(char**)this = 0;
    }
    Func_595080(0);
}

// 0x57adb0
void Func_57adb0() { g_c0fed8.Func_57ac30(); g_c0fd80.Func_4504d0(); g_c0fee0.Func_57ad50(); }

// 0x57add0
void Func_57add0() { g_940880 = 6; g_940884 = 9200; g_c0fee4 = 0; }

extern int gMaxChaos_940884_57a; // 0x940884
extern unsigned gTimeMs_57a; // 0xc0fd74
void Func_572cd0(unsigned short stat, float v); // 0x572cd0
// wanted level (+0x2c) from the chaos value (+0), clamped to the maximum (0x940884); 
// +0x19/+0x1a/+0x1c cop counts per level (placeholder meaning)
// 0x57adf0
void CUnk_56061a::Func_57adf0() {
    char* b = (char*)this;
    int old = *(int*)(b + 0x2c);
    if (*(int*)b > gMaxChaos_940884_57a)
        *(int*)b = gMaxChaos_940884_57a;
    int chaos = *(int*)b;
    if (chaos >= 4600) {
        Func_572cd0(0x83, (float)(6 - old));
        *(int*)(b + 0x2c) = 6;
        *(short*)(b + 0x19) = 0x30a;
        *(short*)(b + 0x1c) = 30;
    } else if (chaos >= 2400) {
        Func_572cd0(0x83, (float)(5 - old));
        *(int*)(b + 0x2c) = 5;
        *(short*)(b + 0x19) = 0x308;
        *(short*)(b + 0x1c) = 24;
    } else if (chaos >= 1200) {
        Func_572cd0(0x83, (float)(4 - old));
        *(int*)(b + 0x2c) = 4;
        *(short*)(b + 0x19) = 0x206;
        *(short*)(b + 0x1c) = 18;
    } else if (chaos >= 550) {
        Func_572cd0(0x83, (float)(3 - old));
        *(int*)(b + 0x2c) = 3;
        *(short*)(b + 0x19) = 0x204;
        *(short*)(b + 0x1c) = 12;
    } else if (chaos >= 180) {
        Func_572cd0(0x83, (float)(2 - old));
        *(int*)(b + 0x2c) = 2;
        *(short*)(b + 0x19) = 0x203;
        *(short*)(b + 0x1c) = 0;
    } else if (chaos >= 50) {
        Func_572cd0(0x83, (float)(1 - old));
        *(int*)(b + 0x2c) = 1;
        *(short*)(b + 0x19) = 0x101;
        *(short*)(b + 0x1c) = 0;
    } else {
        if (old == 1)
            Func_572cd0(0x84, 1.0f);
        *(int*)(b + 0x2c) = 0;
        *(short*)(b + 0x19) = 0;
        *(short*)(b + 0x1c) = 0;
    }
    if (old != *(int*)(b + 0x2c))
        *(int*)(b + 0xc) = gTimeMs_57a;
    if (b[0x1e] & 7) {
        *(short*)(b + 0x19) = 0;
        *(short*)(b + 0x1c) = 0;
    }
}

extern int gMaxWantedLevel_940880;   // 0x940880
extern int gMaxChaos_940884;         // 0x940884
// 0x57afc0
void SetMaxWantedLevel_57afc0(int level) {
    static const int chaos[7] = {0, 0x73, 0x16d, 0x36b, 0x708, 0xdac, 0x1af4};
    if ((unsigned)level <= 6) {
        gMaxWantedLevel_940880 = level;
        gMaxChaos_940884 = chaos[level];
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
    int lvl = *(int*)(b + 0x2c);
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

char* FindPlayerPed_560f00(int i); // 0x560f00
extern char g_c0fee4_57b; // 0xc0fee4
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
    char* w = FindPlayerPed_560f00(-1); // the player record's +4: the object 0x57b100 and friends read
    if (w[0x1e] & 7 || *(int*)(w + 0x2c) != 3 && (unsigned)(*(int*)(w + 0x2c) - 4) > 2)
        g_c0fee4_57b = 1;
}

// wanted-state reset (the object 0x564830 creates, 0x29c): counters, 16 records of 0x1c, flags
// behavioural
// 0x57b490
void CUnk_56061a::Func_57b490() {
    char* b = (char*)this;
    b[0x1e] &= 0xc0;
    *(float*)(b + 0x14) = 1.0f;
    for (int o = 0; o <= 0x10; o += 4)
        *(int*)(b + o) = 0;
    *(short*)(b + 0x18) = 0;
    b[0x28] = 0;
    b[0x298] = 0;
    *(int*)(b + 0x2c) = 0;
    *(int*)(b + 0x30) = 0;
    *(int*)(b + 0x1a) = 0;
    for (int o = 0x1f4; o <= 0x218; o += 4)
        *(int*)(b + o) = 0;
    for (int i = 0; i < 16; i++)
        *(int*)(b + 0x34 + i * 0x1c) = 0;
}

// 0x57b510
void CUnk_56061a::Func_57b510() { Func_57b490(); }

// 0x57b520
int CUnk_56061a::Func_57b520(int a0, int a1, int a2, bool a3) { return Func_57b160(a0, a2, a1, 0, a3); }

struct CPoolRaw_57b { char* objects; unsigned char* flags; int size; };
extern CPoolRaw_57b* gPedPool_57b;     // 0xc018a8
extern CPoolRaw_57b* gVehiclePool_57b; // 0xc018ac
struct CUnk_5faa00;
void* Func_560da0(int i, bool b); // 0x560da0
struct CPed_57b { int Func_5fbea0(); }; // 0x5fbea0 (CUnk_5faa00 in unit_5faa00.cpp)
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

// 0x57b710
int Func_57b710(float x, float y, float z, float radius) {
    CPoolRaw_57b* pool = gPedPool_57b;
    int n = 0;
    for (int i = pool->size; i;) {
        i--;
        if (pool->flags[i] & 0x80)
            continue;
        char* e = pool->objects + i * 0x7c4;
        if (!e || *(int*)(e + 0x598) != 6)
            continue;
        if (!((CPed_57b*)e)->Func_5fbea0())
            continue;
        float* v = *(char**)(e + 0x14) ? (float*)(*(char**)(e + 0x14) + 0x30) : (float*)(e + 4);
        float dx = x - v[0], dy = y - v[1], dz = z - v[2];
        if (sqrtf(dx * dx + dy * dy + dz * dz) < radius)
            n++;
    }
    pool = gVehiclePool_57b;
    for (int i = pool->size; i;) {
        i--;
        if (pool->flags[i] & 0x80)
            continue;
        char* e = pool->objects + i * 0xa18;
        if (!e)
            continue;
        if (!(e[0x428] & 1) && *(short*)(e + 0x22) != 0x1f1)
            continue;
        if (e == Func_560da0(-1, 0))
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
        if (gTimeMs_57a > *(unsigned*)(r - 0x10) + 500 && !r[0]) {
            Func_57b240(type, (float*)(r - 0xc), r[1]);
            r[0] = 1;
        }
        if (gTimeMs_57a > *(unsigned*)(r - 0x10) + 10000)
            *(int*)(r - 0x18) = 0;
    }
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

extern short gGameState_57b; // 0xd0d064 (placeholder meaning)
float* FindPlayerCoors_560ce0(float* out, int player); // 0x560ce0
struct CVehicle_57b { bool Func_70c4c0(); }; // 0x70c4c0
void Func_444410(char a); // 0x444410
void SetStatValue_570900(unsigned short stat, float v); // 0x570900
void Func_572f40(unsigned short stat, float v); // 0x572f40
// per-frame update of the wanted state (behavioural)
// 0x57beb0
void CUnk_56061a::Func_57beb0() {
    char* b = (char*)this;
    if (*(int*)(b + 0x2c) >= 5) {
        if (!b[0x28]) {
            *(unsigned*)(b + 0x20) = 0;
            b[0x28] = 1;
            *(unsigned*)(b + 0x24) = gTimeMs_57a;
        }
        if (b[0x28] && gTimeMs_57a - *(unsigned*)(b + 0x24) > 1000) {
            *(unsigned*)(b + 0x20) += 1;
            *(unsigned*)(b + 0x24) = gTimeMs_57a;
        }
    } else if (b[0x28]) {
        Func_572f40(0x33, (float)*(unsigned*)(b + 0x20));
        SetStatValue_570900(0x34, (float)*(unsigned*)(b + 0x20));
        b[0x28] = 0;
    }
    if (gTimeMs_57a > *(unsigned*)(b + 0x10) + 20000) {
        *(int*)(b + 4) = 0;
        *(int*)(b + 0x30) = 0;
    }
    if (gTimeMs_57a - *(unsigned*)(b + 8) > 1000) {
        bool calm = gGameState_57b == 0 || gGameState_57b == 4;
        if (*(int*)(b + 0x2c) <= 1 || calm && !gCurrArea_57a) {
            if (Func_560da0(-1, 0) && (((CVehicle_57b*)Func_560da0(-1, 0))->Func_70c4c0()
                    || *(int*)((char*)Func_560da0(-1, 0) + 0x594) == 4
                    || *(int*)((char*)Func_560da0(-1, 0) + 0x594) == 3)) {
                *(unsigned*)(b + 8) = gTimeMs_57a;
            } else {
                float tmp[3];
                float* p = FindPlayerCoors_560ce0(tmp, -1);
                if (!Func_57b710(p[0], p[1], p[2], 18.0f)) {
                    *(unsigned*)(b + 8) = gTimeMs_57a;
                    if (calm)
                        *(int*)b -= 2;
                    else
                        *(int*)b -= 1;
                    *(int*)b &= (*(int*)b < 0) - 1;
                    Func_57adf0();
                    Func_444410(1);
                }
            }
        } else {
            *(unsigned*)(b + 8) = gTimeMs_57a;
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

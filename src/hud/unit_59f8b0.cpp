#include "Vector.h"
#include <windows.h>
#include "Placeable.h"
#include "Pool.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>

// Unit 0x59f8b0-0x5a6240 (split from unit_56061a.cpp; start: low objmap boundary, behaviour agrees): radar.
extern char          gArr_c100d0[];  // 0xc100d0: 0x190-byte player records, +0 ped, +0xb0 another pointer
extern unsigned char gField_c100bc;  // 0xc100bc: current player index
extern char gArr_c100d0[];      // 0xc100d0: player records (0x190 bytes)
extern unsigned char gField_c100bc; // 0xc100bc
char* Func_560ee0(int player);  // (unit_56061a.cpp)
char* Func_560ee0(int player);        // 0x560ee0: player ped

// radar blips (175 of 0x28 at 0xc36858; names ours): +0 colour, +4 entity handle, +8 position,
// +0x14 generation (ushort), +0x18 scale, +0x1c short, +0x20, +0x24 byte, +0x25 flags (bit 1 in use,
// bit 2 short range), +0x26 display (bits 0-1) and type (bits 2-5)
extern char gBlips_c36858[175][0x28]; // 0xc36858

void Func_5a2c80();                             // 0x5a2c80
float* Func_5610d0(float* out, int player);     // 0x5610d0: player position
void Func_5a06c0(float* radar, float* world);   // 0x5a06c0: world -> radar
float Func_5a0420(float* v);                    // 0x5a0420
extern char g_c33991;                           // 0xc33991
extern char g_abbe21; // 0xabbe21
extern char g_abbe24; // 0xabbe24
extern float g_c339a8; // 0xc339a8
extern float g_c339ac; // 0xc339ac
extern float g_c3399c; // 0xc3399c
extern float g_c339a0; // 0xc339a0
extern float g_c339a4; // 0xc339a4

struct CSprite2d_59f {
    void SetTexture(const char* name); // 0x7569b0
    void* tex;
};
struct CRadarTexName_59f { const char* name; const char* mask; };
extern CRadarTexName_59f gRadarBlipNames_943158[64]; // 0x943158
extern CSprite2d_59f gRadarBlipSprites_c383b8[64];   // 0xc383b8
int  FindTxdSlot_59f(const char* name);   // 0x765ea0
void PushCurrentTxd_59f();                // 0x765cd0
void SetCurrentTxd_59f(int slot);         // 0x766020
void PopCurrentTxd_59f();                 // 0x765ce0
// the radar blip sprites from the "hud" dictionary
// 0x59f8b0
void LoadRadarTextures_59f8b0() {
    PushCurrentTxd_59f();
    SetCurrentTxd_59f(FindTxdSlot_59f("hud"));
    for (int i = 0; i < 64; i++)
        gRadarBlipSprites_c383b8[i].SetTexture(gRadarBlipNames_943158[i].name);
    PopCurrentTxd_59f();
}

// a blip handle (generation << 16 | index) to its index, -1 when stale or free
// 0x59f940
int Func_59f940(int handle) {
    if (handle == -1)
        return -1;
    int i = handle & 0xffff;
    if ((short)((unsigned)handle >> 16) != *(short*)(gBlips_c36858[i] + 0x14) || !(gBlips_c36858[i][0x25] & 2))
        return -1;
    return i;
}

// a coordinate blip in the first free slot; its handle, -1 when all are used
// 0x5a09f0
int Func_5a09f0(unsigned char type, CVector pos, int unused, unsigned char display) {
    unsigned i = 0;
    if (gBlips_c36858[0][0x25] & 2) {
        do {
            if (i * 0x28 >= 7000)
                return -1;
            i++;
        } while (gBlips_c36858[i][0x25] & 2);
        if (i >= 175)
            return -1;
    }
    char* b = gBlips_c36858[i];
    *(float*)(b + 0x18) = 1.0f;
    b[0x25] = b[0x25] & 0xf3 | 3;
    *(CVector*)(b + 8) = pos;
    b[0x25] &= 0xf;
    *(short*)(b + 0x1c) = 1;
    b[0x26] = (type & 0xf) * 4 | b[0x26] & 0xc0 | display & 3;
    unsigned short gen = *(unsigned short*)(b + 0x14);
    *(int*)(b + 4) = 0;
    b[0x24] = 0;
    *(int*)(b + 0x20) = 0;
    *(int*)b = 8;
    if (gen < 0xfffe)
        gen++;
    else
        gen = 1;
    *(unsigned short*)(b + 0x14) = gen;
    return gen << 16 | i;
}

// the same, marked short range (sic: with a stale handle it marks index -1)
// 0x5a0af0
int Func_5a0af0(unsigned char type, CVector pos, int unused, unsigned char display, int a5) {
    int h = Func_5a09f0(type, pos, unused, display);
    if (h == -1)
        return -1;
    gBlips_c36858[Func_59f940(h)][0x25] |= 4;
    return h;
}

// an entity blip (type, entity handle) in the first free slot, colour 7 for types 1 / 2 else 1;
// its handle, -1 when all are used
// 0x5a0b70
int Func_5a0b70(int type, int entity, int unused, int display, const char* unusedName) {
    unsigned i = 0;
    if (gBlips_c36858[0][0x25] & 2) {
        do {
            if (i * 0x28 >= 7000)
                return -1;
            i++;
        } while (gBlips_c36858[i][0x25] & 2);
        if (i >= 175)
            return -1;
    }
    char* b = gBlips_c36858[i];
    b[0x26] ^= (b[0x26] ^ (char)(type << 2)) & 0x3c;
    char t = b[0x26];
    *(int*)b = type == 2 || type == 1 ? 7 : 1;
    *(float*)(b + 0x18) = 1.0f;
    b[0x25] = b[0x25] & 0xf3 | 3;
    *(int*)(b + 4) = entity;
    b[0x25] &= 0xf;
    *(short*)(b + 0x1c) = 1;
    b[0x24] = 0;
    b[0x26] = (t ^ (char)display) & 3 ^ t;
    *(int*)(b + 0x20) = 0;
    unsigned short gen = *(unsigned short*)(b + 0x14);
    if (gen < 0xfffe)
        gen++;
    else
        gen = 1;
    *(unsigned short*)(b + 0x14) = gen;
    return gen << 16 | i;
}

// blip scale (+0x1c; 1 while 0xc33991 is set)
// 0x5a0ea0
void Func_5a0ea0(int handle, int scale) {
    int i = Func_59f940(handle);
    if (g_c33991)
        scale = 1;
    if (i != -1)
        *(short*)(gBlips_c36858[i] + 0x1c) = (short)scale;
}

// 0x5a0f00
void Func_5a0f00(int handle, unsigned char display) {
    int i = Func_59f940(handle);
    if (i != -1)
        gBlips_c36858[i][0x26] ^= (gBlips_c36858[i][0x26] ^ display) & 3;
}

// 0x5a0f50
void Func_5a0f50(int handle, char v) {
    int i = Func_59f940(handle);
    if (i != -1)
        gBlips_c36858[i][0x24] = v;
}

// blip flag +0x25 bit 3
// 0x5a10a0
void Func_5a10a0(int handle, char on) {
    int i = Func_59f940(handle);
    if (i != -1)
        gBlips_c36858[i][0x25] ^= (gBlips_c36858[i][0x25] ^ on << 3) & 8;
}

extern int gRadarTxds_c365f8[12 * 12];   // 0xc365f8: txd slot per radar section (y * 12 + x)
void RemoveModel_5a1(int id);            // 0x408cd0
void RequestModel_5a1(int id, int flags); // 0x408b00
// radar textures: the 3x3 sections around (x, y) requested, the others removed
// 0x5a1f10
void StreamRadarSections_5a1f10(int x, int y) {
    for (int i = 0; i < 12; i++)
        for (int j = 0; j < 12; j++) {
            int id = gRadarTxds_c365f8[i + j * 12];
            if (i < x - 1 || x + 1 < i || j < y - 1 || y + 1 < j) {
                if (id != -1)
                    RemoveModel_5a1(id + 20000);
            } else if (id != -1)
                RequestModel_5a1(id + 20000, 10);
        }
}
extern char gIplLoadingDisabled_5a2; // 0x95c796
// 0x5a2b80
void RadarStreamAround_5a2b80(float* pos) {
    float x = (float)((pos[0] + 3000.0) / 500.0);
    float y = (float)ceil((float)(11.0 - (3000.0 + pos[1]) / 500.0));
    int iy = (int)y;
    if (!gIplLoadingDisabled_5a2)
        StreamRadarSections_5a1f10((int)(float)floor(x), iy);
}

// map page: centres the map on the player
// 0x5a2e50
void Func_5a2e50() {
    if (!Func_560ee0(-1))
        return;
    g_c33991 = 1;
    Func_5a2c80();
    float pos[3];
    Func_5610d0(pos, 0);
    if (g_abbe21 || g_abbe24)
        pos[1] = pos[0] = 0.0f;
    float w[2] = {pos[0], pos[1]};
    float r[2];
    Func_5a06c0(r, w);
    Func_5a0420(r);
    g_c339a8 = pos[0];
    g_c33991 = 0;
    g_c339ac = pos[1];
    g_c339a0 = (float)(320.0 - g_c3399c * r[0]);
    g_c339a4 = (float)(g_c3399c * r[1] + 224.0);
}

// blips of a type and entity handle reset (scale 1, defaults, display and type cleared)
// 0x5a52d0
void Func_5a52d0(unsigned type, int entity) {
    for (int i = 0; i < 175; i++) {
        char* b = gBlips_c36858[i];
        if ((((unsigned char)b[0x26] >> 2 & 0xf) == type) && *(int*)(b + 4) == entity) {
            *(float*)(b + 0x18) = 1.0f;
            *(short*)(b + 0x1c) = 1;
            *(int*)(b + 0x20) = 0;
            *(short*)(b + 0x24) = 0x100;
            b[0x26] &= 0xc0;
        }
    }
}

// a blip removed: reset to defaults, its flags to 1 (no longer in use)
// 0x5a5520
void Func_5a5520(int handle) {
    int i = Func_59f940(handle);
    if (i == -1 || i < 0 || i >= 175)
        return;
    char* b = gBlips_c36858[i];
    *(float*)(b + 0x18) = 1.0f;
    b[0x26] &= 0xc0;
    *(short*)(b + 0x1c) = 1;
    *(int*)(b + 0x20) = 0;
    b[0x24] = 0;
    b[0x25] = 1;
}

extern char gRadarBlips_c3686c[0xaf][0x28]; // 0xc3686c (blip 0x28 each)
extern int  g_c36480_5a5;                  // 0xc36480
extern int  g_c36484_5a5;                  // 0xc36484
extern float gRadarRange_c36494;           // 0xc36494
extern int  gRadarTxdSlots_c365f8[0x90];   // 0xc365f8
// radar init: blips cleared, the radar tile dictionaries ("radarNN")
// 0x5a5800
void InitRadar_5a5800() {
    g_c36484_5a5 = 0;
    g_c36480_5a5 = 0;
    for (int i = 0; i < 0xaf; i++) {
        char* b = gRadarBlips_c3686c[i];
        b[0x12] &= 0xc0;
        *(float*)(b + 4) = 1.0f;
        *(short*)(b + 8) = 1;
        *(int*)(b + 0xc) = 0;
        *(short*)(b + 0x10) = 0x100;
        *(short*)b = 1;
    }
    gRadarRange_c36494 = 350.0f;
    char name[16];
    for (int i = 0; i < 0x90; i++) {
        sprintf(name, "radar%02d", i);
        gRadarTxdSlots_c365f8[i] = FindTxdSlot_59f(name);
    }
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_94310c; // 0x94310c
// 0x89b2b0 target: ??__Eg_c3647c@@YAXXZ
float g_c3647c = g_94310c * 10.0; // 0xc3647c
extern float g_943364; // 0x943364
// 0x89b2d0 target: ??__Eg_c3683c@@YAXXZ
float g_c3683c = g_943364 * 10.0; // 0xc3683c
extern float g_94338c; // 0x94338c
// 0x89b430 target: ??__Eg_c3c770@@YAXXZ
float g_c3c770 = g_94338c * 10.0; // 0xc3c770
extern float g_9433a0; // 0x9433a0
// 0x89b450 target: ??__Eg_c3c774@@YAXXZ
float g_c3c774 = g_9433a0 * 10.0; // 0xc3c774
extern float g_9433b4; // 0x9433b4
// 0x89b470 target: ??__Eg_c3c778@@YAXXZ
float g_c3c778 = g_9433b4 * 10.0; // 0xc3c778
extern float g_9433c8; // 0x9433c8
// 0x89b490 target: ??__Eg_c3c77c@@YAXXZ
float g_c3c77c = g_9433c8 * 10.0; // 0xc3c77c

#include "StaticObjects.h"
// 0x468200
CStatic_468200::CStatic_468200() {}
// 0x89b2f0 target: ??__Eg_c36840@@YAXXZ
// 0x89d890 target: ??__Fg_c36840@@YAXXZ
CStatic_468200 g_c36840[6]; // 0xc36840
// 0x89b320 target: ??__Eg_c383b8@@YAXXZ
// 0x89d8b0 target: ??__Fg_c383b8@@YAXXZ
CStatic_756970 g_c383b8[64]; // 0xc383b8

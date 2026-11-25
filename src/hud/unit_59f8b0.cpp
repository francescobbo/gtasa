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

#include "Rgba_72f340.h"
struct CHudColours_5a1 {
    unsigned GetIntColour(unsigned char i);                 // 0x59c6c0
    CRGBA_72f340* Get(CRGBA_72f340* out, unsigned char i);  // 0x59c7a0
};
extern CHudColours_5a1 gHudColours_5a1;  // 0xc3633c
// a blip colour (0..8) as a HUD colour, the bright / friendly variant when set; other colours as given
// 0x5a19e0
unsigned GetRadarTraceColour_5a19e0(int colour, char bright, char friendly) {
    switch (colour) {
    case 0: case 5: return gHudColours_5a1.GetIntColour(bright ? 0 : 9);
    case 1: return gHudColours_5a1.GetIntColour(bright ? 1 : 10);
    case 2: case 6: return gHudColours_5a1.GetIntColour(bright ? 3 : 13);
    case 3: return gHudColours_5a1.GetIntColour(bright ? 4 : 8);
    case 4: return gHudColours_5a1.GetIntColour(bright ? 11 : 6);
    case 7: return gHudColours_5a1.GetIntColour(friendly ? 13 : 0);
    case 8: return gHudColours_5a1.GetIntColour(11);
    }
    return colour; // the original returns eax, still the colour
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

struct CPoolRaw_5a2 { char* objects; signed char* flags; };
extern CPoolRaw_5a2* gPedPool_5a2;     // 0xc018a8
extern CPoolRaw_5a2* gVehiclePool_5a2; // 0xc018ac
extern CPoolRaw_5a2* gObjectPool_5a2;  // 0xc018b4
extern char* gModelInfos_5a2[];        // 0xb12818
extern int gCurrArea_5a2;              // 0xbffbe4
struct CEntityCol_5a2 { char* GetColModel(); }; // 0x545010
int  GetActualPickupIndex_5a2(int handle);       // 0x4596a0
struct CPickupPos_5a2 { CVector* GetPosn(CVector* out); }; // 0x458d50
extern char gPickups_9f02d8_5a2[620][0x20];      // 0x9f02d8
bool Func_469de0_5a2();                          // 0x469de0
void PlaceMarker_5a2(int id, CVector* pos, float size, unsigned char r, unsigned char g, unsigned char b,
                     unsigned char a, unsigned short pulse, float pulseFrac, short rot, char e); // 0x753480
void PlaceMarkerSet_5a2(int id, short type, float* pos, float size, unsigned char r, unsigned char g,
                        unsigned char b, unsigned char a, unsigned short pulse, float pulseFrac, short rot); // 0x752240
static char* AtHandle_5a2(CPoolRaw_5a2* p, int h, int size) {
    return p->flags[h >> 8] == (char)h ? p->objects + (h >> 8) * size : 0;
}
static CVector* EntPos_5a2(char* e) {
    return *(char**)(e + 0x14) ? (CVector*)(*(char**)(e + 0x14) + 0x30) : (CVector*)(e + 4);
}
// the 3d markers of the in-use blips shown in the world (display 1 / 3): above vehicles (by their col
// height), peds (their vehicle when in one), objects and pickups; coordinate blips (type 5, unless 0x469de0)
// as red marker sets, outside or (+0x20) inside interiors
// 0x5a2f10
void DrawBlipMarkers_5a2f10() {
    for (unsigned i = 0; i < 175; i++) {
        char* b = gBlips_c36858[i];
        unsigned char fl = b[0x25];
        if (!(fl & 2))
            continue;
        unsigned c = GetRadarTraceColour_5a19e0(*(int*)b, fl & 1, fl >> 3 & 1);
        unsigned char d = b[0x26];
        bool shown = (d & 3) == 3 || (d & 3) == 1;
        int id = *(unsigned short*)(b + 0x14) << 16 | i;
        CVector pos;
        float size;
        switch (d >> 2 & 0xf) {
        case 1: {
            char* v = AtHandle_5a2(gVehiclePool_5a2, *(int*)(b + 4), 0xa18);
            if (!shown)
                continue;
            float h = *(float*)(((CEntityCol_5a2*)v)->GetColModel() + 0x14);
            CVector* p = EntPos_5a2(v);
            pos.x = p->x;
            pos.y = p->y;
            pos.z = (float)(h * (*(short*)(v + 0x22) == 0x229 ? 0.6000000238418579 : 1.2000000476837158) + 2.0 + p->z);
            size = 2.0f;
            break;
        }
        case 2: {
            char* p = AtHandle_5a2(gPedPool_5a2, *(int*)(b + 4), 0x7c4);
            if (p && (*(unsigned*)(p + 0x46c) & 0x100))
                p = *(char**)(p + 0x58c);
            if (!shown)
                continue;
            CVector* q = EntPos_5a2(p);
            pos.x = q->x;
            pos.y = q->y;
            pos.z = (float)(q->z + 2.700000047683716);
            size = 1.2000000476837158f;
            break;
        }
        case 3: case 7: {
            if (!shown)
                continue;
            pos.x = pos.y = pos.z = 0.0f;
            float h;
            if ((d & 0x3c) == 0xc) {
                char* o = AtHandle_5a2(gObjectPool_5a2, *(int*)(b + 4), 0x19c);
                h = *(float*)(*(char**)(gModelInfos_5a2[*(short*)(o + 0x22)] + 0x14) + 0x14);
                pos = *EntPos_5a2(o);
            } else {
                h = 2.0f;
                int k = GetActualPickupIndex_5a2(*(int*)(b + 4));
                if (k >= 0) {
                    CVector t;
                    pos = *((CPickupPos_5a2*)gPickups_9f02d8_5a2[k])->GetPosn(&t);
                }
            }
            if (!gCurrArea_5a2 && !Func_560ee0(-1)[0x2f])
                h = (float)(h + 1.0 + 0.800000011920929);
            else
                h = (float)(0.800000011920929 + h + 0.800000011920929);
            pos.z = h + pos.z;
            size = 0.800000011920929f;
            break;
        }
        case 5: {
            if (Func_469de0_5a2() || !shown || !Func_560ee0(-1))
                continue;
            bool inside = Func_560ee0(-1)[0x2f] != 0;
            if (*(int*)(b + 0x20) ? inside : !inside)
                PlaceMarkerSet_5a2(id, 1, (float*)(b + 8), 2.0f, 0xff, 0, 0, 0xe4, 0x800, 0.2f, 0);
            continue;
        }
        default:
            continue;
        }
        PlaceMarker_5a2(id, &pos, size, (unsigned char)(c >> 24), (unsigned char)(c >> 16), (unsigned char)(c >> 8),
                        0xff, 0x400, 0.2f, 5, 1);
    }
}

void Func_5a0810();                                // 0x5a0810
void* FindPlayerVehicle_5a3(int i, bool b);        // 0x560da0
struct CPlayerInfo_5a3 { char Func_560780(); };    // 0x560780
extern unsigned char g_abbe23_5a3;                 // 0xabbe23
CVector* FindPlayerSpeed_5a3(int player);          // 0x560d60
int  Func_444000_5a3();                            // 0x444000 (two players)
extern int g_9146a8_5a3;                           // 0x9146a8
extern float g_c383b0_5a3;                         // 0xc383b0: radar centre x
extern float g_c383b4_5a3;                         // 0xc383b4: radar centre y
extern int g_c3395c_5a3;                           // 0xc3395c
void Func_5a3cd0();                                // 0x5a3cd0
extern float gRadarRange_c36494;                   // 0xc36494
// the radar range (planes by height: 340..350 over 60..180 m; other vehicles by speed: 180..350; on foot
// or with player flag 0x560780: 180, or 180 - 0xabbe23) and centre (the player, or in two-player mode a player or their midpoint),
// then (outside, not in an interior, frame mode not 1) 0x5a3cd0
// 0x5a3fb0
void Func_5a3fb0() {
    Func_5a0810();
    float r;
    if (!FindPlayerVehicle_5a3(-1, false) || ((CPlayerInfo_5a3*)(gArr_c100d0 + gField_c100bc * 0x190))->Func_560780()) {
        r = g_abbe23_5a3 ? (float)(int)(180 - g_abbe23_5a3) : 180.0f;
    } else if (FindPlayerVehicle_5a3(-1, false) && *(int*)((char*)FindPlayerVehicle_5a3(-1, false) + 0x594) == 4 &&
               *(short*)((char*)FindPlayerVehicle_5a3(-1, false) + 0x22) != 0x21b) {
        char* v = (char*)FindPlayerVehicle_5a3(-1, false);
        CVector* p = *(char**)(v + 0x14) ? (CVector*)(*(char**)(v + 0x14) + 0x30) : (CVector*)(v + 4);
        float z = (float)(p->z / 200.0);
        if (z < 0.3f)
            r = 340.0f;
        else if (z < 0.8999999761581421)
            r = (float)((z - 0.30000001192092896) * 10.0 / 0.5999999642372131 + 340.0);
        else
            r = 350.0f;
    } else {
        CVector* s = FindPlayerSpeed_5a3(-1);
        float m = s->x * s->x + s->y * s->y + s->z * s->z;
        m = (float)sqrt(m);
        if (m < 0.3f)
            r = 180.0f;
        else if (m < 0.8999999761581421)
            r = (float)((m - 0.30000001192092896) * 170.0 / 0.5999999642372131 + 180.0);
        else
            r = 350.0f;
    }
    gRadarRange_c36494 = r;
    CVector t;
    if (!Func_444000_5a3()) {
        Func_5610d0(&t.x, 0);
        g_c383b0_5a3 = t.x;
        g_c383b4_5a3 = t.y;
    } else if (g_9146a8_5a3 == 0) {
        CVector* q = (CVector*)Func_5610d0(&t.x, 0);
        g_c383b0_5a3 = q->x;
        g_c383b4_5a3 = q->y;
    } else if (g_9146a8_5a3 == 1) {
        CVector* q = (CVector*)Func_5610d0(&t.x, 1);
        g_c383b0_5a3 = q->x;
        g_c383b4_5a3 = q->y;
    } else {
        CVector u;
        CVector* a = (CVector*)Func_5610d0(&t.x, 1);
        CVector* b = (CVector*)Func_5610d0(&u.x, 0);
        float sx = a->x + b->x, sy = a->y + b->y;
        g_c383b0_5a3 = (float)(sx * 0.5);
        g_c383b4_5a3 = (float)(0.5 * sy);
    }
    if (!gCurrArea_5a2 && !Func_560ee0(-1)[0x2f] && g_c3395c_5a3 != 1)
        Func_5a3cd0();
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

#include "StaticObjects.h"
extern CStatic_756970 g_c383b8[64];              // 0xc383b8: radar sprites
extern int   gScreenW_ca3db0_5a5;                // 0xca3db0
extern int   gField_ca3db4_5a5;                  // 0xca3db4
extern char* gRwEngineInstance_5a5;              // 0xd23664
void Func_757690_5a5(const CRect& rc, const CRGBA_72f340& c); // 0x757690: filled rect
void Func_5a55a0();                              // 0x5a55a0
void Func_5a0620(float* screen, float* radar);   // 0x5a0620: radar -> screen
void Func_5a04b0(float* x, float* y);            // 0x5a04b0
void Func_5a32f0(int sprite, float x, float y, unsigned char alpha); // 0x5a32f0
void Func_5a44b0(int blip, char pass);           // 0x5a44b0: entity blip
void Func_5a4220(int blip, char pass);           // 0x5a4220: coordinate blip
char Func_5a0d20(int sprite, char layer);        // 0x5a0d20
void Func_5a1bf0(float x, float y);              // 0x5a1bf0
void Func_5a1ac0(CStatic_756970* s, float x, float y, float angle, int w, int h, CRGBA_72f340 c); // 0x5a1ac0
float Func_561100(int player);                   // 0x561100: heading
struct CPed_5a5 { bool Func_6261a0(); };         // 0x6261a0
void* GetPad_5a5(int i);                         // 0x550530
extern char  g_c339b0_5a5;                       // 0xc339b0
extern char  g_c007b8_5a5;                       // 0xc007b8
extern int   g_c339f0_5a5;                       // 0xc339f0: map cursor x
extern int   g_c339f4_5a5;                       // 0xc339f4: map cursor y
extern char  g_c339ec_5a5;                       // 0xc339ec
extern char  g_c3397d_5a5;                       // 0xc3397d
extern char  g_c3397e_5a5;                       // 0xc3397e
extern char  g_c33980_5a5;                       // 0xc33980
extern float g_c36488_5a5;                       // 0xc36488: radar rotation (cos?)
extern float g_c3648c_5a5;                       // 0xc3648c: radar rotation (sin?)
extern float g_c36490_5a5;                       // 0xc36490: radar angle
extern unsigned char gActiveCam_5a5;             // 0xbfc4a1
extern char  gCams_5a5[];                        // 0xbfc5c8 (0x238 each; +0 mode)
static void WorldToScreen_5a5(float* scr, float* p) {
    float dx = p[0] - g_c383b0_5a3, dy = p[1] - g_c383b4_5a3;
    float k = 1.0f / gRadarRange_c36494;
    dx = k * dx;
    dy = k * dy;
    float v[2];
    v[0] = g_c36488_5a5 * dx + g_c3648c_5a5 * dy;
    v[1] = dy * g_c36488_5a5 - g_c3648c_5a5 * dx;
    Func_5a0420(v);
    Func_5a0620(scr, v);
}
// the radar blips: the north sprite (4) or, on the map page, the cursor cross lines; the blips in two
// passes of three layers (by sprite, inside or outside), the waypoints (sprite 0x29) last in each pass;
// then the player's position (map page) or each player's arrow (not in a plane, the 0x21b one excepted)
// 0x5a59f0
void Func_5a59f0() {
    float fh = (float)gField_ca3db4_5a5;
    double ky = fh / 448.0 * 60.0;
    int y0 = (int)ky, y1 = (int)(fh - ky);
    float fw = (float)gScreenW_ca3db0_5a5;
    double kx = fw / 640.0 * 60.0;
    int x0 = (int)kx, x1 = (int)(fw - kx);
    Func_5a55a0();
    (*(int (**)(int, int))(gRwEngineInstance_5a5 + 0x20))(8, 0);
    (*(int (**)(int, int))(gRwEngineInstance_5a5 + 0x20))(6, 0);
    (*(int (**)(int, int))(gRwEngineInstance_5a5 + 0x20))(0xc, 1);
    (*(int (**)(int, int))(gRwEngineInstance_5a5 + 0x20))(10, 5);
    (*(int (**)(int, int))(gRwEngineInstance_5a5 + 0x20))(0xb, 6);
    (*(int (**)(int, int))(gRwEngineInstance_5a5 + 0x20))(0xe, 0);
    float zero[2] = {0.0f, 0.0f};
    float scr[2];
    Func_5a0620(scr, zero);
    float v[2];
    if (!g_c33991) {
        float n[2];
        float d = (float)(gRadarRange_c36494 * 1.4142135381698608);
        n[0] = (float)(g_c383b0_5a3 + 0.0);
        n[1] = d + g_c383b4_5a3;
        Func_5a06c0(v, n);
        Func_5a0420(v);
        Func_5a0620(scr, v);
        Func_5a32f0(4, scr[0], scr[1], 0xff);
    } else if (g_c339b0_5a5) {
        GetPad_5a5(0);
        if (!g_c007b8_5a5 && y0 < g_c339f4_5a5 && g_c339f4_5a5 < y1 && x0 < g_c339f0_5a5 && g_c339f0_5a5 < x1 ||
            !g_c339ec_5a5) {
            float c[2] = {g_c339a8, g_c339ac};
            Func_5a06c0(v, c);
            Func_5a0420(v);
            Func_5a0620(scr, v);
            Func_5a04b0(&scr[0], &scr[1]);
            CRect r;
            unsigned tmp[2]; // Get fills them (the original's temporaries)
            CRGBA_72f340* col = (CRGBA_72f340*)&tmp[0];
            float x = (float)(gScreenW_ca3db0_5a5 / 640.0 * scr[0]);
            r.left = x - 1.0f;
            r.top = 0.0f;
            r.right = x + 1.0f;
            r.bottom = (float)gField_ca3db4_5a5;
            Func_757690_5a5(r, *gHudColours_5a1.Get(col, 6));
            CRect r2;
            r2.left = 0.0f;
            float y = (float)(gField_ca3db4_5a5 / 448.0 * scr[1]);
            r2.top = y - 1.0f;
            r2.right = (float)gScreenW_ca3db0_5a5;
            r2.bottom = y + 1.0f;
            Func_757690_5a5(r2, *gHudColours_5a1.Get(col + 1, 6));
        }
    }
    char pass = 1;
    do {
        for (unsigned char layer = 1; layer <= 3; layer++) {
            for (int i = 0; i < 175; i++) {
                char* b = gBlips_c36858[i];
                if (!(b[0x25] & 2))
                    continue;
                switch (b[0x26] >> 2 & 0xf) {
                case 4: case 5:
                    if (b[0x24] != 0x29 && Func_5a0d20(b[0x24], layer))
                        Func_5a4220(i, pass);
                    break;
                case 1: case 2: case 3: case 7: {
                    int s = b[0x24];
                    if (!gCurrArea_5a2 && !Func_560ee0(-1)[0x2f]) {
                        switch (s) {
                        case 0: case 1: case 2: case 3: case 4:
                            break;
                        case 5: case 6: case 7: case 9: case 10: case 11: case 14: case 17: case 22: case 27:
                        case 29: case 30: case 33: case 35: case 36: case 39: case 45: case 48: case 49: case 50:
                        case 51: case 52: case 53: case 54: case 55: case 63:
                            if (!(g_c3397d_5a5 && (signed char)layer < 0) && layer != 1)
                                continue;
                            break;
                        case 8: case 12: case 13: case 15: case 16: case 18: case 21: case 23: case 24: case 25:
                        case 26: case 28: case 34: case 37: case 38: case 40: case 42: case 43: case 44: case 46:
                        case 47: case 58: case 59: case 60: case 61: case 62:
                            if (!(g_c3397e_5a5 && (signed char)layer < 0) && layer != 3)
                                continue;
                            break;
                        default: // 19, 20, 31, 32, 41, 56, 57 and above 63
                            if (!(g_c33980_5a5 && (signed char)layer < 0) && layer != 2)
                                continue;
                            break;
                        }
                    } else {
                        switch (s) {
                        case 0: case 1: case 2: case 3: case 4: case 25: case 36: case 41: case 44: case 52:
                            break;
                        default:
                            continue;
                        }
                    }
                    Func_5a44b0(i, pass);
                    break;
                }
                case 6: case 8:
                    if (layer == 3 && (!g_abbe24 || !g_c33991))
                        Func_5a44b0(i, pass);
                    break;
                }
            }
        }
        // the waypoints (the original runs the same sprite switch on 0x29: drawn inside and outside)
        for (int i = 0; i < 175; i++) {
            char* b = gBlips_c36858[i];
            if ((b[0x25] & 2) && (unsigned char)((b[0x26] >> 2 & 0xf) - 4) <= 1 && b[0x24] == 0x29) {
                if (!gCurrArea_5a2)
                    Func_560ee0(-1);
                Func_5a4220(i, pass);
            }
        }
        pass = !pass;
    } while (!pass);
    float p[3];
    if (g_c33991) {
        Func_5610d0(p, 0);
        WorldToScreen_5a5(scr, p);
        Func_5a1bf0(scr[0], scr[1]);
        if (g_c33991)
            return;
    }
    for (int i = 0; i < 2; i++) {
        if (!Func_560ee0(i))
            continue;
        if (FindPlayerVehicle_5a3(i, false) && *(int*)((char*)FindPlayerVehicle_5a3(i, false) + 0x594) == 4 &&
            *(short*)((char*)FindPlayerVehicle_5a3(i, false) + 0x22) != 0x21b)
            continue;
        Func_5610d0(p, 0); // player 0 for both (as the original)
        WorldToScreen_5a5(scr, p);
        float h = Func_561100(i);
        CRGBA_72f340 c = ((CPed_5a5*)*(char**)(gArr_c100d0 + i * 0x190))->Func_6261a0()
                             ? CRGBA_72f340(0x32, 0x32, 0x50, 0xff) : CRGBA_72f340(0xff, 0xff, 0xff, 0xff);
        int sz = (int)(gScreenW_ca3db0_5a5 / 640.0 * 8.0);
        float a = *(short*)(gCams_5a5 + gActiveCam_5a5 * 0x238) == 1 ? (float)(h + 3.1415927410125732)
                                                                      : (float)(h - (g_c36490_5a5 + 3.1415927410125732));
        Func_5a1ac0(&g_c383b8[2], scr[0], scr[1], a, sz, sz, c);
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

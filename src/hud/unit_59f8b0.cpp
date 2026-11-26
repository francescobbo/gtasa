#include "Vector.h"
#include <windows.h>
#include "Placeable.h"
#include "Pool.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "Unk_70a21d.h"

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
class CUnk_59f8b0_2 { // placeholder: class unknown (row 0x59f8b0)
public:
    float field_0; // +0x0
    float field_4; // +0x4
};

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
// 0x5a07b0
void Func_5a07b0(CUnk_59f8b0_2* p0, CUnk_59f8b0_2* p1, int a2, int a3) {
    p0->field_0 = p1->field_0 - (a2 * 500 - 3000.0);
    p0->field_4 = -(p1->field_4 - ((12 - a3) * 500 - 3000.0));
    p0->field_0 = p0->field_0 * 0.0020000000949949026;
    p0->field_4 = 0.0020000000949949026 * p0->field_4;
}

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
// 0x5a1ff0
bool Func_5a1ff0(CUnk_59f8b0_2* p0) {
    if (!(p0->field_0 < -1.0f)) {
        if (!(p0->field_0 > 1.0f)) {
            if (!(p0->field_4 < -1.0f)) {
                if (!(p0->field_4 > 1.0f)) {
                    return true;
                }
                return false;
            } else {
                return false;
            }
        }
    }
    return false;
}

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
extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);

struct RadarPoint { float x, y; };
extern CIm2DVertex gSpriteVerts[8]; // 0xd0bac0
extern float gSpriteNearZ; // 0xd0bab8
int Im2DRenderPrimitive(int type, void* verts, int count); // 0x761d00
void SetSpriteMaskVertices_757430(int count, const float* positions, float z); // 0x757430
void SetTexturedSpriteVertices_757010(int count, const float* positions, const float* uv,
                                      CRGBA_72f340 color); // 0x757010
void* Func_7617b0(void* dictionary); // 0x7617b0

static void RadarRenderState(int state, unsigned value) {
    (*(int (**)(int, unsigned))(gRwEngineInstance_5a5 + 0x20))(state, value);
}

// 0x5a0420
float Func_5a0420(float* v) {
    float length = sqrtf(v[0] * v[0] + v[1] * v[1]);
    if (!g_c33991 && length > 1.0) {
        float inverse = (float)(1.0 / length);
        v[0] *= inverse;
        v[1] *= inverse;
    }
    return length;
}

// 0x5a0620
void Func_5a0620(float* screen, float* radar) {
    if (g_c33991) {
        screen[0] = radar[0] * g_c3399c + g_c339a0;
        screen[1] = g_c339a4 - radar[1] * g_c3399c;
        return;
    }
    double sx = gScreenW_ca3db0_5a5 / 640.0;
    double sy = gField_ca3db4_5a5 / 448.0;
    double width = sx * 94.0;
    double height = sy * 76.0;
    screen[0] = (float)(radar[0] * width * 0.5 + sx * 50.0 + width * 0.5);
    screen[1] = (float)(height * 0.5 + (gField_ca3db4_5a5 - sy * 104.0) - height * radar[1] * 0.5);
}

// 0x5a06c0
void Func_5a06c0(float* radar, float* world) {
    float c = g_c36488_5a5;
    float s = g_c3648c_5a5;
    float k = (float)(1.0 / gRadarRange_c36494);
    float dx = (world[0] - g_c383b0_5a3) * k;
    float dy = (world[1] - g_c383b4_5a3) * k;
    radar[0] = dy * g_c3648c_5a5 + dx * g_c36488_5a5;
    radar[1] = c * dy - s * dx;
}

struct CRadarCamera_5a0 { int Func_5175b0(); }; // 0x5175b0
extern CRadarCamera_5a0 gRadarCamera_5a0; // 0xbfc448
extern CMatrix* gRadarCameraMatrix_5a0; // 0xbfc45c
extern float gRadarCameraHeading_5a0; // 0xbfc458

// 0x5a0810
void Func_5a0810() {
    if (g_c33991) {
        g_c3648c_5a5 = 0.0f;
        g_c36488_5a5 = 1.0f;
        return;
    }
    int state = gRadarCamera_5a0.Func_5175b0();
    float angle;
    if (state == 3) {
        CMatrix* matrix = gRadarCameraMatrix_5a0;
        angle = matrix ? atan2f(-matrix->up.x, matrix->up.y) : gRadarCameraHeading_5a0;
        g_c36490_5a5 = angle;
    } else {
        char* active = gCams_5a5 + gActiveCam_5a5 * 0x238;
        CEntity* target = *(CEntity**)(active + 0x210);
        CVector direction;
        if (*(short*)active == 0x10) {
            direction = target->GetMatrix()->up;
            direction.Normalise();
        } else {
            direction = *target->GetPosition() - *(CVector*)(active + 0x19c);
        }
        if (!gRadarCamera_5a0.Func_5175b0()) {
            direction = target->GetMatrix()->up;
            direction.Normalise();
        }
        angle = atan2f(-direction.x, direction.y);
    }
    g_c3648c_5a5 = sinf(angle);
    g_c36488_5a5 = cosf(angle);
    g_c36490_5a5 = angle;
}

extern float gRadarTileLeft_5a1; // 0x94336c
extern float gRadarTileTop_5a1; // 0x943370
extern float gRadarTileRight_5a1; // 0x943374
extern float gRadarTileBottom_5a1; // 0x943378

// 0x5a1d60
void UpdateRadarTileBounds_5a1d60(int x, int y) {
    gRadarTileLeft_5a1 = (float)((x - 7) * 500);
    gRadarTileRight_5a1 = (float)((x - 4) * 500);
    gRadarTileBottom_5a1 = (float)((4 - y) * 500);
    gRadarTileTop_5a1 = (float)((7 - y) * 500);
}

// 0x5a2040
void RadarTileCorners_5a2040(int x, int y, RadarPoint* out) {
    int west = (x - 6) * 500;
    int south = (5 - y) * 500;
    out[0].x = (float)west;
    out[0].y = (float)south;
    out[1].x = out[2].x = (float)(west + 500);
    out[1].y = out[0].y;
    out[2].y = out[3].y = (float)(south + 500);
    out[3].x = out[0].x;
}

// Clip the rotated tile against the radar's square, retaining winding for the triangle fan.
// 0x5a2330
int ClipRadarTile_5a2330(RadarPoint* out, const RadarPoint* tile) {
    RadarPoint buffers[2][8];
    memcpy(buffers[0], tile, sizeof(RadarPoint) * 4);
    int count = 4;
    for (int edge = 0; edge < 4 && count; ++edge) {
        RadarPoint* input = buffers[edge & 1];
        RadarPoint* clipped = buffers[1 - (edge & 1)];
        bool horizontal = edge < 2;
        float limit = edge & 1 ? 1.0f : -1.0f;
        RadarPoint previous = input[count - 1];
        float previousSide = limit * (horizontal ? previous.x : previous.y);
        int nextCount = 0;
        for (int i = 0; i < count; ++i) {
            RadarPoint current = input[i];
            float currentSide = limit * (horizontal ? current.x : current.y);
            if ((previousSide < 1.0f && currentSide > 1.0f) || (previousSide > 1.0f && currentSide < 1.0f)) {
                float fraction = (1.0f - previousSide) / (currentSide - previousSide);
                RadarPoint crossing = {previous.x + fraction * (current.x - previous.x),
                                       previous.y + fraction * (current.y - previous.y)};
                if (horizontal)
                    crossing.x = limit;
                else
                    crossing.y = limit;
                clipped[nextCount++] = crossing;
            }
            if (currentSide <= 1.0f)
                clipped[nextCount++] = current;
            previous = current;
            previousSide = currentSide;
        }
        count = nextCount;
    }
    memcpy(out, buffers[0], count * sizeof(RadarPoint));
    return count;
}

// 0x5a29a0
void DrawRadarMask_5a29a0() {
    RadarPoint corners[4] = {{-1, 1}, {1, 1}, {1, -1}, {-1, -1}};
    RadarPoint screen[8];
    RadarRenderState(1, 0);
    RadarRenderState(10, 5);
    RadarRenderState(11, 6);
    RadarRenderState(14, 0);
    RadarRenderState(9, 2);
    RadarRenderState(7, 1);
    RadarRenderState(6, 0);
    RadarRenderState(8, 1);
    RadarRenderState(12, 1);
    RadarRenderState(29, 8);
    for (int i = 0; i < 4; ++i)
        Func_5a0620(&screen[i].x, &corners[i].x);
    SetSpriteMaskVertices_757430(4, &screen[0].x, *(float*)(gRwEngineInstance_5a5 + 0x1c));
    Im2DRenderPrimitive(5, gSpriteVerts, 4);
    for (int i = 0; i < 4; ++i) {
        Func_5a0620(&screen[0].x, &corners[i].x);
        for (int j = 0; j < 7; ++j) {
            float angle = (float)(j * (double)1.5707963705062866f / 6.0);
            RadarPoint point = {cosf(angle) * corners[i].x, sinf(angle) * corners[i].y};
            Func_5a0620(&screen[j + 1].x, &point.x);
        }
        SetSpriteMaskVertices_757430(8, &screen[0].x, gSpriteNearZ);
        Im2DRenderPrimitive(5, gSpriteVerts, 8);
    }
    RadarRenderState(29, 5);
}

struct RadarTxdSlot { void* dictionary; char field_4[8]; };
extern ObjectPool<RadarTxdSlot>* gRadarTxdPool; // 0xd14018

// 0x5a3570
void DrawRadarTile_5a3570(int x, int y) {
    RadarPoint world[4];
    RadarTileCorners_5a2040(x, y, world);
    bool ocean = x < 0 || x >= 12 || y < 0 || y >= 12;
    void** texture = 0;
    if (!ocean && !g_abbe24) {
        int slot = gRadarTxdSlots_c365f8[x + 12 * y];
        if (slot == -1)
            return;
        RadarTxdSlot* txd = gRadarTxdPool->GetAt(slot);
        if (!txd || !txd->dictionary)
            return;
        texture = (void**)Func_7617b0(txd->dictionary);
        if (!texture)
            return;
    }
    RadarPoint tile[4];
    for (int i = 0; i < 4; ++i)
        Func_5a06c0(&tile[i].x, &world[i].x);
    RadarPoint clipped[8];
    int count = ClipRadarTile_5a2330(clipped, tile);
    if (!count)
        return;
    RadarPoint screen[8], uv[8];
    float west = (float)(x * 500 - 3000);
    float north = (float)((12 - y) * 500 - 3000);
    for (int i = 0; i < count; ++i) {
        float wx = (g_c36488_5a5 * clipped[i].x - g_c3648c_5a5 * clipped[i].y) * gRadarRange_c36494 + g_c383b0_5a3;
        float wy = (g_c36488_5a5 * clipped[i].y + g_c3648c_5a5 * clipped[i].x) * gRadarRange_c36494 + g_c383b4_5a3;
        uv[i].x = (float)((wx - west) * (double)0.002f);
        uv[i].y = (float)((north - wy) * (double)0.002f);
        Func_5a0620(&screen[i].x, &clipped[i].x);
    }
    RadarRenderState(1, texture ? (unsigned)*texture : 0);
    unsigned char shade = g_abbe24 ? 204 : 255;
    CRGBA_72f340 color = ocean ? CRGBA_72f340(111, 137, 170, 255) : CRGBA_72f340(shade, shade, shade, 255);
    SetTexturedSpriteVertices_757010(count, &screen[0].x, &uv[0].x, color);
    if (count > 2)
        Im2DRenderPrimitive(5, gSpriteVerts, count);
}

extern char gRadarTerritoriesEnabled_5a3; // 0x9e2630
extern char gRadarTerritoriesVisible_5a3; // 0xc33981
extern unsigned short gRadarTerritoryCount_5a3; // 0xc30934
extern float gRadarTerritoryBounds_5a3[4]; // 0xc384c4
extern unsigned gRadarTerritoryBoundsInit_5a3; // 0xc384d4

// 0x5a3a80
void DrawRadarTerritories_5a3a80(int) {
    if (!(gRadarTerritoryBoundsInit_5a3 & 1)) {
        gRadarTerritoryBoundsInit_5a3 |= 1;
        gRadarTerritoryBounds_5a3[0] = 1000000.0f;
        gRadarTerritoryBounds_5a3[3] = 1000000.0f;
        gRadarTerritoryBounds_5a3[1] = -1000000.0f;
        gRadarTerritoryBounds_5a3[2] = -1000000.0f;
    }
    if (gRadarTerritoriesEnabled_5a3 && gRadarTerritoriesVisible_5a3 && gRadarTerritoryCount_5a3)
        gta_missing_at(0x5a3ae6, "draw the radar territory overlay");
}

// 0x5a3cd0
void Func_5a3cd0() {
    DrawRadarMask_5a29a0();
    int x = (int)floor((g_c383b0_5a3 + 3000.0f) / 500.0f);
    int y = (int)ceil(11.0f - (g_c383b4_5a3 + 3000.0f) / 500.0f);
    UpdateRadarTileBounds_5a1d60(x, y);
    StreamRadarSections_5a1f10(x, y);
    RadarRenderState(14, 0);
    RadarRenderState(10, 5);
    RadarRenderState(11, 6);
    RadarRenderState(9, 2);
    RadarRenderState(7, 1);
    RadarRenderState(6, 1);
    RadarRenderState(8, 0);
    RadarRenderState(12, 0);
    RadarRenderState(2, 3);
    RadarRenderState(5, 0);
    for (int dy = -1; dy <= 1; ++dy)
        for (int dx = -1; dx <= 1; ++dx)
            DrawRadarTile_5a3570(x + dx, y + dy);
    DrawRadarTerritories_5a3a80(0);
    CVehicle* vehicle = (CVehicle*)FindPlayerVehicle_5a3(-1, false);
    if (vehicle && *(int*)((char*)vehicle + 0x594) == 4 && vehicle->m_modelIndex != 0x21b)
        gta_missing_at(0x5a3e95, "draw the aircraft radar horizon");
    RadarRenderState(6, 0);
}

struct CRadarSpriteDraw {
    void DrawRect(const CRect& rect, const CRGBA_72f340& color); // 0x757ee0
    void DrawQuad(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4,
                  const CRGBA_72f340& color); // 0x7580c0
};

// 0x5a1ac0
void Func_5a1ac0(CStatic_756970* sprite, float x, float y, float angle, int w, int h, CRGBA_72f340 color) {
    if (g_c33991) {
        x = (float)(gScreenW_ca3db0_5a5 / 640.0 * x);
        y = (float)(gField_ca3db4_5a5 / 448.0 * y);
        Func_5a04b0(&x, &y);
    }
    angle = (float)(angle - (double)0.7853981852531433f);
    RadarPoint points[4];
    for (int i = 0; i < 4; ++i) {
        float theta = (float)(i * (double)1.5707963705062866f + angle);
        points[i].x = x + (float)(unsigned)w * sinf(theta);
        points[i].y = y + (float)(unsigned)h * cosf(theta);
    }
    ((CRadarSpriteDraw*)sprite)->DrawQuad(points[3].x, points[3].y, points[2].x, points[2].y,
                                         points[0].x, points[0].y, points[1].x, points[1].y, color);
}

static bool RadarSpriteAllowedInside(int sprite) {
    return (unsigned)sprite <= 4 || sprite == 0x19 || sprite == 0x24 || sprite == 0x29 || sprite == 0x2c || sprite == 0x34;
}

static int RadarSpriteLayer(int sprite) {
    switch (sprite) {
    case 0: case 1: case 2: case 3: case 4:
        return 0;
    case 5: case 6: case 7: case 9: case 10: case 11: case 14: case 17: case 22: case 27:
    case 29: case 30: case 33: case 35: case 36: case 39: case 45: case 48: case 49: case 50:
    case 51: case 52: case 53: case 54: case 55: case 63:
        return 1;
    case 8: case 12: case 13: case 15: case 16: case 18: case 21: case 23: case 24: case 25: case 26:
    case 28: case 34: case 37: case 38: case 40: case 42: case 43: case 44: case 46: case 47:
    case 58: case 59: case 60: case 61: case 62:
        return 3;
    }
    return 2;
}

static bool RadarLayerEnabled(int layer) {
    return layer == 1 ? g_c3397d_5a5 != 0 : layer == 3 ? g_c3397e_5a5 != 0 : g_c33980_5a5 != 0;
}

// 0x5a0d20
char Func_5a0d20(int sprite, char layer) {
    if (gCurrArea_5a2 || Func_560ee0(-1)[0x2f])
        return RadarSpriteAllowedInside(sprite);
    int spriteLayer = RadarSpriteLayer(sprite);
    return !spriteLayer || spriteLayer == layer || (layer < 0 && RadarLayerEnabled(spriteLayer));
}

extern short gRadarLegendSprites_5a3[175]; // 0xc36498
extern unsigned short gRadarLegendCount_5a3; // 0xc36838

// 0x5a32f0
void Func_5a32f0(int sprite, float x, float y, unsigned char alpha) {
    if (g_c33991) {
        x = (float)(gScreenW_ca3db0_5a5 / 640.0 * x);
        y = (float)(gField_ca3db4_5a5 / 448.0 * y);
        Func_5a04b0(&x, &y);
    }
    if (gCurrArea_5a2 || Func_560ee0(-1)[0x2f]) {
        if (!RadarSpriteAllowedInside(sprite))
            return;
    } else {
        int layer = RadarSpriteLayer(sprite);
        if (layer && !RadarLayerEnabled(layer))
            return;
    }
    float w = (float)(unsigned)(int)(gScreenW_ca3db0_5a5 / 640.0 * 8.0);
    float h = (float)(unsigned)(int)(gField_ca3db4_5a5 / 448.0 * 8.0);
    CRect rect;
    rect.left = x - w;
    rect.right = x + w;
    rect.top = y - h;
    rect.bottom = y + h;
    ((CRadarSpriteDraw*)&g_c383b8[sprite])->DrawRect(rect, CRGBA_72f340(255, 255, 255, alpha));
    if (!g_c33991)
        return;
    short legendId = (signed char)sprite;
    for (int i = 0; i < 175; ++i)
        if (gRadarLegendSprites_5a3[i] == legendId)
            return;
    gRadarLegendSprites_5a3[gRadarLegendCount_5a3++] = legendId;
}

extern unsigned gRadarZonesRevealed_5a0; // 0xc2eff4
bool Func_585a70(float x, float y); // 0x585a70

// 0x5a0cc0
bool RadarBlipZoneVisible_5a0cc0(int index) {
    char* blip = gBlips_c36858[index];
    if (g_c33991 && (blip[0x25] & 4) && gRadarZonesRevealed_5a0 < 80)
        return Func_585a70(*(float*)(blip + 8), *(float*)(blip + 0xc));
    return true;
}

// map page: a screen point clamped to the map (half size 0xc3399c when zoomed (0xc339b0), else 140) around its
// centre (0xc339a0, 0xc339a4)
// 0x5a04b0
void Func_5a04b0(float* x, float* y) {
    short half = g_c339b0_5a5 ? (short)(int)g_c3399c : 140;
    int k = half;
    double v = ((g_c339a0 - k) * (gScreenW_ca3db0_5a5 / 640.0));
    if (*x < v)
        *x = (float)v;
    v = ((g_c339a0 + k) * (gScreenW_ca3db0_5a5 / 640.0));
    if (*x > v)
        *x = (float)v;
    v = ((g_c339a4 - k) * (gField_ca3db4_5a5 / 448.0));
    if (*y < v)
        *y = (float)v;
    v = ((g_c339a4 + k) * (gField_ca3db4_5a5 / 448.0));
    if (*y > v)
        *y = (float)v;
}

// 0x5a0580
unsigned char RadarBlipAlpha_5a0580(float distance) {
    if (g_c33991)
        return 255;
    float alpha = (float)(unsigned)(255 - (int)(distance / 6.0 * 255.0));
    if (alpha < 70.0)
        alpha = 70.0f;
    return (unsigned char)(int)alpha;
}

extern char gRadarWorldMarkers_5a4; // 0x8a3648
extern char gRadarHeightMarkersVisible_5a4; // 0xc3397f
void DrawRadarMarker3D_5a16b0(float x, float y, float z, unsigned color, float scale); // 0x5a16b0
void DrawQuad_758150_5a1(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4,
                         const CRGBA_72f340& c); // 0x758150

extern int gTimeInMs_5a4; // 0xc0fd78
extern char gMapPlayerBlink_94337c; // 0x94337c: the player marker shown (blinks: 500 ms on, 200 ms off)
extern unsigned gMapPlayerBlinkTime_c384c0; // 0xc384c0
// a blip's height marker at (x, y) (map page: 640x448 coordinates): a black outline (size + 1..3) under
// the coloured shape (size .. size + 1): height 0 a triangle pointing down (the blip below the player),
// 1 pointing up (above), 2 a square (level)
// 0x5a1240
void DrawRadarHeightMarker_5a1240(float x, float y, int size, unsigned char r, unsigned char g,
                                  unsigned char b, unsigned char a, char height) {
    if (g_c33991) {
        x = (float)(gScreenW_ca3db0_5a5 / 640.0 * x);
        y = (float)(gField_ca3db4_5a5 / 448.0 * y);
        Func_5a04b0(&x, &y);
    }
    RadarRenderState(1, 0);
    switch ((unsigned char)height) {
    case 0: {
        float s3 = (float)(unsigned)(size + 3);
        float top = (float)(y - s3 * (gField_ca3db4_5a5 / 448.0));
        float bottom = (float)((float)(unsigned)(size + 2) * (gField_ca3db4_5a5 / 448.0) + y);
        double d = gScreenW_ca3db0_5a5 / 640.0 * s3;
        DrawQuad_758150_5a1((float)(d + x), bottom, (float)(x - d), bottom, x, top, x, top, CRGBA_72f340(0, 0, 0, a));
        float s1 = (float)(unsigned)(size + 1);
        float h = (float)(s1 * (gField_ca3db4_5a5 / 448.0));
        top = y - h;
        bottom = y + h;
        d = gScreenW_ca3db0_5a5 / 640.0 * s1;
        DrawQuad_758150_5a1((float)(d + x), bottom, (float)(x - d), bottom, x, top, x, top, CRGBA_72f340(r, g, b, a));
        break;
    }
    case 1: {
        float top = (float)(y - (float)(unsigned)(size + 2) * (gField_ca3db4_5a5 / 448.0));
        float s3 = (float)(unsigned)(size + 3);
        double d = s3 * (gScreenW_ca3db0_5a5 / 640.0);
        float bottom = (float)(y + s3 * (gField_ca3db4_5a5 / 448.0));
        DrawQuad_758150_5a1(x, bottom, x, bottom, (float)(x + d), top, (float)(x - d), top, CRGBA_72f340(0, 0, 0, a));
        float s1 = (float)(unsigned)(size + 1);
        float h = (float)(s1 * (gField_ca3db4_5a5 / 448.0));
        top = y - h;
        d = gScreenW_ca3db0_5a5 / 640.0 * s1;
        bottom = y + h;
        DrawQuad_758150_5a1(x, bottom, x, bottom, (float)(x + d), top, (float)(x - d), top, CRGBA_72f340(r, g, b, a));
        break;
    }
    case 2: {
        float s1 = (float)(unsigned)(size + 1);
        CRect rc;
        float w = (float)(s1 * (gScreenW_ca3db0_5a5 / 640.0));
        float h = (float)(gField_ca3db4_5a5 / 448.0 * s1);
        rc.left = x - w;
        rc.top = y - h;
        rc.right = x + w;
        rc.bottom = h + y;
        Func_757690_5a5(rc, CRGBA_72f340(0, 0, 0, a));
        float s0 = (float)(unsigned)size;
        CRect inner;
        w = (float)(s0 * (gScreenW_ca3db0_5a5 / 640.0));
        h = (float)(gField_ca3db4_5a5 / 448.0 * s0);
        inner.left = x - w;
        inner.top = y - h;
        inner.right = x + w;
        inner.bottom = h + y;
        Func_757690_5a5(inner, CRGBA_72f340(r, g, b, a));
        break;
    }
    }
}
extern CStatic_468200 g_c36840[6]; // 0xc36840: legend colours of the blip markers (by -legend id)
// map page: a legend entry (the sprite id, or for blip markers the negative id: -4 / -3 vehicle or ped
// (by the friendly bit), -2 object, -1 coordinate, -5 others, with its colour stored)
// 0x5a2d10
void AddRadarLegendMarker_5a2d10(char marker, int index) {
    if (!g_c33991)
        return;
    signed char id = (signed char)index;
    if (marker) {
        switch ((unsigned char)gBlips_c36858[index][0x26] >> 2 & 0xf) {
        case 1: case 2: id = ((unsigned char)gBlips_c36858[index][0x25] >> 3 & 1) | 0xfc; break;
        case 4: id |= 0xff; break;
        case 3: id = -2; break;
        default: id = -5; break;
        }
    }
    short legend = id;
    bool found = false;
    for (int i = 0; i < 175; i++)
        if (legend == gRadarLegendSprites_5a3[i])
            found = true;
    if (found)
        return;
    gRadarLegendSprites_5a3[gRadarLegendCount_5a3++] = legend;
    if (!marker)
        return;
    unsigned char flags = gBlips_c36858[index][0x25];
    unsigned color = GetRadarTraceColour_5a19e0(*(int*)gBlips_c36858[index], flags & 1, flags >> 3 & 1);
    CRGBA_72f340 c((unsigned char)(color >> 24), (unsigned char)(color >> 16), (unsigned char)(color >> 8), 0xff);
    *(CRGBA_72f340*)&g_c36840[-id] = c;
}
struct CRadarEntryExit_5a4 { void Func_441440(CVector* position); }; // 0x441440

// 0x5a4220
void Func_5a4220(int index, char pass) {
    char* blip = gBlips_c36858[index];
    if ((blip[0x26] & 0x3c) == 0x14 && Func_469de0_5a2())
        return;
    unsigned flags = (unsigned char)blip[0x25];
    unsigned color = (flags >> 6) ? gHudColours_5a1.GetIntColour((flags >> 6) == 1 ? 13 : 0)
                                  : GetRadarTraceColour_5a19e0(*(int*)blip, flags & 1, 0);
    CVector position = *(CVector*)(blip + 8);
    int display = blip[0x26] & 3;
    if ((display == 3 || display == 1) && gRadarWorldMarkers_5a4) {
        float& scale = *(float*)(blip + 0x18);
        DrawRadarMarker3D_5a16b0(position.x, position.y, position.z, color, scale);
        scale = (float)(scale - (double)0.1f);
        if (scale < 1.0f)
            scale = 5.0f;
    }
    int sprite = (signed char)blip[0x24];
    if ((pass != 0) != (sprite != 0) || (display != 2 && display != 3))
        return;
    char* entry = *(char**)(blip + 0x20);
    if (entry)
        reinterpret_cast<CRadarEntryExit_5a4*>(entry)->Func_441440(&position);
    RadarPoint radar, screen;
    Func_5a06c0(&radar.x, &position.x);
    float length = Func_5a0420(&radar.x);
    unsigned char alpha = RadarBlipAlpha_5a0580(length);
    if (g_abbe23_5a3)
        length = 255.0f;
    if (!(flags & 0x20))
        alpha = (unsigned char)color;
    Func_5a0620(&screen.x, &radar.x);
    if (sprite) {
        if ((!(flags & 4) || length <= 1.0f || g_c33991) && RadarBlipZoneVisible_5a0cc0(index))
            Func_5a32f0(sprite, screen.x, screen.y, 255);
        return;
    }
    CVector player;
    Func_5610d0(&player.x, 0);
    int height = player.z < position.z - 2.0 ? 0 : player.z <= position.z + 4.0 ? 2 : 1;
    if (!g_c33991 || gRadarHeightMarkersVisible_5a4) {
        DrawRadarHeightMarker_5a1240(screen.x, screen.y, *(short*)(blip + 0x1c),
                                      (unsigned char)(color >> 24), (unsigned char)(color >> 16),
                                      (unsigned char)(color >> 8), alpha, height);
        AddRadarLegendMarker_5a2d10(1, index);
    }
}

// map page: the player's marker (sprite 3, blinking) at (x, y) pointing with the player's heading, and
// sprite 3 in the legend (added every call)
// 0x5a1bf0
void Func_5a1bf0(float x, float y) {
    if (gMapPlayerBlink_94337c) {
        if ((unsigned)(gTimeInMs_5a4 - gMapPlayerBlinkTime_c384c0) > 500) {
            gMapPlayerBlinkTime_c384c0 = gTimeInMs_5a4;
            gMapPlayerBlink_94337c = 0;
            goto legend;
        }
    } else {
        if ((unsigned)(gTimeInMs_5a4 - gMapPlayerBlinkTime_c384c0) <= 200)
            goto legend;
        gMapPlayerBlinkTime_c384c0 = gTimeInMs_5a4;
        gMapPlayerBlink_94337c = 1;
    }
    {
        float angle = (float)(Func_561100(0) + 3.1415927410125732);
        CRGBA_72f340 white(0xff, 0xff, 0xff, 0xff);
        float a = (float)(angle + 1.5707963705062866);
        int h = (int)(gField_ca3db4_5a5 / 448.0 * 25.0);
        int w = (int)(gScreenW_ca3db0_5a5 / 640.0 * 25.0);
        double py = y;
        float sy = (float)(py - sinf(a) * 17.0);
        float sx = (float)(cosf(a) * 17.0 + x);
        Func_5a1ac0(&g_c383b8[3], sx, sy, angle, w, h, white);
    }
legend:
    gRadarLegendSprites_5a3[gRadarLegendCount_5a3++] = 3;
}

extern float gRadarRunways_5a5[4][4]; // 0x943118: x, y, heading (degrees), approach length
extern char gScriptThings_b0c6c0_5a4[][0x7c]; // 0xb0c6c0 (script things of type 2: +0x14 position, +0x20 radius)
extern char g_abbe22_5a4; // 0xabbe22
extern char gRunwayApproachHidden_5a4; // 0xc384d8
extern unsigned gRunwayApproachLast_5a4; // 0xc384dc
extern short gRunwayApproachMark_5a4; // 0xc384e0 (function static)
extern short gRunwayApproachDist_5a4; // 0xc384e4 (function static)
extern unsigned gRunwayApproachInit_5a4; // 0xc384e8: the two statics' guard bits
int GetScriptThingIndex_5a4(int handle, unsigned char type); // 0x488d00
struct CVector2D_5a4 { float x, y; float Magnitude(); }; // 0x4219e0
void DrawRadarCircle_757890(float* centre, float radius, const CRGBA_72f340& color, int segments); // 0x757890

// an entity / pickup / script-thing / runway blip: its position (vehicle, ped or its vehicle, object,
// script thing, pickup; the runway approach marker walks towards the runway), the 3d marker, then on the
// radar: the sprite (pass 1), or (pass 0) an arrow (0xabbe23 with the player on foot), a circle (script
// things), the runway markers (sprites 56, 57) or the height marker
// 0x5a44b0
void Func_5a44b0(int index, char pass) {
    char* blip = gBlips_c36858[index];
    CEntity* entity = 0;
    char* thing = 0;
    char runway = 0;
    CVector position;
    RadarPoint radar, screen;
    float runwayDistance;
    unsigned char r = *(unsigned char*)&g_c36480_5a5;
    switch ((unsigned char)blip[0x26] >> 2 & 0xf) {
    case 1:
        entity = (CEntity*)AtHandle_5a2(gVehiclePool_5a2, *(int*)(blip + 4), 0xa18);
        goto entity_position;
    case 2: {
        char* ped = AtHandle_5a2(gPedPool_5a2, *(int*)(blip + 4), 0x7c4);
        if (!ped)
            return;
        entity = (CEntity*)ped;
        if (*(unsigned*)(ped + 0x46c) & 0x100)
            entity = *(CEntity**)(ped + 0x58c);
        goto entity_position;
    }
    case 3:
        entity = (CEntity*)AtHandle_5a2(gObjectPool_5a2, *(int*)(blip + 4), 0x19c);
    entity_position:
        if (!entity)
            return;
        position = *EntPos_5a2((char*)entity);
        if ((((unsigned char*)entity)[0x36] & 7) == 3 && *(char**)((char*)entity + 0x78c))
            (*(CRadarEntryExit_5a4**)((char*)entity + 0x78c))->Func_441440(&position);
        break;
    case 6: {
        int i = GetScriptThingIndex_5a4(*(int*)(blip + 4), 2);
        if (i < 0)
            return;
        thing = gScriptThings_b0c6c0_5a4[i];
        if (!thing)
            return;
        position = *(CVector*)(thing + 0x14);
        break;
    }
    case 7: {
        int i = GetActualPickupIndex_5a2(*(int*)(blip + 4));
        if (i < 0)
            return;
        char* pickup = gPickups_9f02d8_5a2[i];
        if (!pickup)
            return;
        position.x = (float)(*(short*)(pickup + 0x10) * 0.125);
        position.y = (float)(*(short*)(pickup + 0x12) * 0.125);
        position.z = (float)(*(short*)(pickup + 0x14) * 0.125);
        break;
    }
    case 8: {
        runway = 1;
        CVector* a = ((CEntity*)FindPlayerVehicle_5a3(-1, false))->GetPosition();
        CVector* b = ((CEntity*)FindPlayerVehicle_5a3(-1, false))->GetPosition();
        CVector* c = ((CEntity*)FindPlayerVehicle_5a3(-1, false))->GetPosition();
        CVector* d = ((CEntity*)FindPlayerVehicle_5a3(-1, false))->GetPosition();
        float* rw = gRadarRunways_5a5[r];
        runwayDistance = sqrtf((rw[1] - d->y) * (rw[1] - c->y) + (rw[0] - a->x) * (rw[0] - b->x));
        if (!(runwayDistance < 500.0)) {
            gRunwayApproachHidden_5a4 = 0;
            break; // sic: the position stays unset (the original's stack garbage)
        }
        if (!(gRunwayApproachInit_5a4 & 1)) {
            gRunwayApproachInit_5a4 |= 1;
            gRunwayApproachDist_5a4 = (short)(int)-rw[3];
        }
        short dist = gRunwayApproachDist_5a4;
        if (!(gRunwayApproachInit_5a4 & 2)) {
            gRunwayApproachInit_5a4 |= 2;
            gRunwayApproachMark_5a4 = (short)(int)-rw[3];
        }
        position = *(CVector*)(blip + 8);
        RadarPoint world = {position.x, position.y};
        Func_5a06c0(&radar.x, &world.x);
        float angle = (float)(rw[2] * 3.1415927410125732 / 180.0);
        double step = dist;
        position.x = (float)(cosf(angle) * step + position.x);
        double y = position.y;
        position.y = (float)(y - sinf(angle) * step);
        RadarPoint moved = {position.x, position.y};
        Func_5a06c0(&radar.x, &moved.x);
        float length = sqrtf(radar.x * radar.x + radar.y * radar.y);
        if (length < 0.8999999761581421 && (unsigned)(gTimeInMs_5a4 - gRunwayApproachLast_5a4) <= 3) {
            Func_5a0420(&radar.x);
            break;
        }
        dist += 100;
        gRunwayApproachDist_5a4 = dist;
        if (rw[3] < dist) {
            dist = (short)(int)-rw[3];
            gRunwayApproachDist_5a4 = dist;
        }
        if (gRunwayApproachMark_5a4 == dist)
            gRunwayApproachHidden_5a4 = 0;
        if (0.8999999761581421 > length) {
            gRunwayApproachMark_5a4 = dist;
            gRunwayApproachHidden_5a4 = 1;
        }
        gRunwayApproachLast_5a4 = gTimeInMs_5a4;
        Func_5a0420(&radar.x);
        break;
    }
    default:
        return;
    }
    unsigned char flags = blip[0x25];
    unsigned color = GetRadarTraceColour_5a19e0(*(int*)blip, flags & 1, flags >> 3 & 1);
    if (((blip[0x26] & 3) == 3 || (blip[0x26] & 3) == 1) && gRadarWorldMarkers_5a4) {
        float& scale = *(float*)(blip + 0x18);
        DrawRadarMarker3D_5a16b0(position.x, position.y, position.z, color, scale);
        scale = (float)(scale - (double)0.1f);
        if (scale < 1.0f)
            scale = 5.0f;
    }
    char* entry = *(char**)(blip + 0x20);
    if (entry)
        reinterpret_cast<CRadarEntryExit_5a4*>(entry)->Func_441440(&position);
    if ((blip[0x26] & 3) != 3 && (blip[0x26] & 3) != 2)
        return;
    RadarPoint world = {position.x, position.y};
    Func_5a06c0(&radar.x, &world.x);
    float length = Func_5a0420(&radar.x);
    Func_5a0620(&screen.x, &radar.x);
    if ((blip[0x25] & 4) && length > 1.0f && !g_c33991)
        return;
    int type = (unsigned char)blip[0x26] >> 2 & 0xf;
    if (g_abbe23_5a3 && !FindPlayerVehicle_5a3(-1, false) && type != 3 && type != 7) {
        if (pass)
            return;
        if (!(blip[0x25] & 0x10) && ((CVector2D_5a4*)&radar)->Magnitude() > 1.0f)
            return;
        float heading = 0.0f;
        if (entity)
            heading = entity->GetHeading();
        if (g_c33991 && !gRadarHeightMarkersVisible_5a4)
            return;
        float z = position.z;
        CVector player;
        Func_5610d0(&player.x, 0);
        int height;
        if (z - 2.0 > player.z) {
            if (!g_abbe22_5a4)
                return;
            height = 0;
        } else if (z + 4.0 < player.z) {
            if (!g_abbe22_5a4)
                return;
            height = 1;
        } else {
            CRGBA_72f340 c((unsigned char)(color >> 24), (unsigned char)(color >> 16), (unsigned char)(color >> 8), 0xff);
            float angle = *(short*)(gCams_5a5 + gActiveCam_5a5 * 0x238) == 1
                              ? (float)(heading + 3.1415927410125732)
                              : (float)(heading - (g_c36490_5a5 + 3.1415927410125732));
            Func_5a1ac0(&g_c383b8[2], screen.x, screen.y, angle, (int)(gScreenW_ca3db0_5a5 / 640.0 * 8.0),
                        (int)(gField_ca3db4_5a5 / 448.0 * 8.0), c);
            return;
        }
        DrawRadarHeightMarker_5a1240(screen.x, screen.y, *(short*)(blip + 0x1c), (unsigned char)(color >> 24),
                                      (unsigned char)(color >> 16), (unsigned char)(color >> 8),
                                      (unsigned char)color, height);
        return;
    }
    if (pass) {
        if (blip[0x24] && RadarBlipZoneVisible_5a0cc0(index))
            Func_5a32f0((unsigned short)(signed char)blip[0x24], screen.x, screen.y, 255);
        return;
    }
    if (blip[0x24])
        return;
    if (g_c33991 && !gRadarHeightMarkersVisible_5a4)
        return;
    if (thing) {
        if (sqrtf(radar.x * radar.x + radar.y * radar.y) <= 0.8999999761581421) {
            if (g_c33991)
                return;
            float radius = (float)(gScreenW_ca3db0_5a5 / 640.0 * 94.0 / gRadarRange_c36494 * *(float*)(thing + 0x20) *
                                   0.6000000238418579);
            RadarPoint centre = screen;
            DrawRadarCircle_757890(&centre.x, radius, CRGBA_72f340(0, 0, 0, 0x96), 15);
            centre = screen;
            DrawRadarCircle_757890(&centre.x, (float)(radius - gScreenW_ca3db0_5a5 / 640.0),
                                   CRGBA_72f340(0xdc, 0xdc, 0xdc, 200), 15);
        }
        return; // the legend below is for height markers only
    }
    if (runway) {
        if (!g_c33991 && ((CVector2D_5a4*)&radar)->Magnitude() < 0.8999999761581421 && runwayDistance < 500.0)
            Func_5a1ac0(&g_c383b8[56], screen.x, screen.y, 0.0f, (int)(gScreenW_ca3db0_5a5 / 640.0 * 8.0),
                        (int)(gField_ca3db4_5a5 / 448.0 * 8.0), CRGBA_72f340(0xff, 0xff, 0xff, 0xff));
        position = *(CVector*)(blip + 8);
        RadarPoint at = {position.x, position.y};
        Func_5a06c0(&radar.x, &at.x);
        Func_5a0420(&radar.x);
        Func_5a0620(&screen.x, &radar.x);
        unsigned char rr = *(unsigned char*)&g_c36480_5a5;
        if (g_c33991) {
            float heading = gRadarRunways_5a5[rr][2];
            if (rr != 1)
                heading = (float)(heading - 90.0);
            Func_5a1ac0(&g_c383b8[57], screen.x, screen.y, (float)(heading * 3.1415927410125732 / 180.0),
                        (int)(gScreenW_ca3db0_5a5 / 640.0 * 16.0), (int)(gField_ca3db4_5a5 / 448.0 * 16.0),
                        CRGBA_72f340(0xff, 0xff, 0xff, 0xff));
            if (!g_c33991)
                return;
            bool found = false;
            for (int i = 0; i < 175; i++)
                if (gRadarLegendSprites_5a3[i] == 0x39)
                    found = true;
            if (!found)
                gRadarLegendSprites_5a3[gRadarLegendCount_5a3++] = 0x39;
        } else {
            if (gRunwayApproachHidden_5a4)
                return;
            Func_5a1ac0(&g_c383b8[57], screen.x, screen.y,
                        (float)(-g_c36490_5a5 - (gRadarRunways_5a5[rr][2] - 90.0) * 3.1415927410125732 / 180.0),
                        (int)(gScreenW_ca3db0_5a5 / 640.0 * 16.0), (int)(gField_ca3db4_5a5 / 448.0 * 16.0),
                        CRGBA_72f340(0xff, 0xff, 0xff, 0xff));
        }
        return;
    }
    float z = position.z;
    CVector player;
    Func_5610d0(&player.x, 0);
    char height = z - 2.0 > player.z ? 0 : z + 4.0 < player.z ? 1 : 2;
    DrawRadarHeightMarker_5a1240(screen.x, screen.y, *(short*)(blip + 0x1c), (unsigned char)(color >> 24),
                                  (unsigned char)(color >> 16), (unsigned char)(color >> 8), (unsigned char)color,
                                  height);
    if (g_c33991)
        AddRadarLegendMarker_5a2d10(1, index);
}

extern unsigned gRadarFrameCounter_5a5; // 0xc0fd40

// 0x5a55a0
void Func_5a55a0() {
    CVehicle* vehicle = (CVehicle*)FindPlayerVehicle_5a3(-1, false);
    if (!vehicle || *(int*)((char*)vehicle + 0x594) != 4 || vehicle->m_modelIndex == 0x21b) {
        if (g_c36484_5a5) {
            Func_5a5520(g_c36484_5a5);
            g_c36484_5a5 = 0;
        }
        return;
    }
    if (gRadarFrameCounter_5a5 & 4) {
        const CVector& position = *vehicle->GetPosition();
        float distances[4];
        for (int i = 0; i < 4; ++i) {
            float dx = gRadarRunways_5a5[i][0] - position.x;
            float dy = gRadarRunways_5a5[i][1] - position.y;
            distances[i] = sqrtf(dx * dx + dy * dy);
        }
        int runway = 3;
        for (int i = 0; i < 3; ++i) {
            if (distances[i] < distances[(i + 1) % 3] && distances[i] < distances[(i + 2) % 3] &&
                distances[i] < distances[3]) {
                runway = i;
                break;
            }
        }
        if (g_c36480_5a5 != runway && g_c36484_5a5) {
            Func_5a5520(g_c36484_5a5);
            g_c36480_5a5 = runway;
            g_c36484_5a5 = 0;
        }
    }
    if (!g_c36484_5a5) {
        CVector position = {gRadarRunways_5a5[g_c36480_5a5][0], gRadarRunways_5a5[g_c36480_5a5][1], 0.0f};
        g_c36484_5a5 = Func_5a09f0(8, position, 0, 2);
    }
}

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

#include "Placeable.h"
#include <math.h>
#include <string.h>
#include <stdio.h>
#include "Unk_4437ab.h"

// Unit 0x458e20-0x45f3e0 (split from unit_44ac20.cpp; start: low objmap boundary, after the path-node
// accessors): pickups (0x459b80..0x45b650), car recordings (0x45e5b0).
class SUnk_9f02f2;

class SUnk_9f02f2 { // placeholder: struct array element, size 0x20
public:
    unsigned short field_0; // +0x0
    char pad_2[0x1e];
};
extern SUnk_9f02f2 g_9f02f2[]; // 0x9f02f2

struct CRec_9f02dc { int a; char pad[0x12]; short b; char c; char pad2[7]; }; // 0x20 bytes
extern short g_9f0090_458;            // 0x9f0090
extern CRec_9f02dc gRecs_9f02dc[620]; // 0x9f02dc
extern int   g_9f0040_458[20];        // 0x9f0040
extern short g_9f003c_458;            // 0x9f003c
extern char  g_914870_458;            // 0x914870
// 0x458e20
void Func_458e20() {
    g_9f0090_458 = 0;
    for (int i = 0; i < 620; i++) {
        gRecs_9f02dc[i].c = 0;
        gRecs_9f02dc[i].b = 1;
        gRecs_9f02dc[i].a = 0;
    }
    for (int i = 0; i < 20; i++)
        g_9f0040_458[i] = 0;
    g_9f003c_458 = 0;
    g_914870_458 = 10;
}

extern int gList_9f0040[20]; // 0x9f0040
// clears the first entry equal to v
// 0x458f50
bool RemoveFromList_458f50(int v) {
    for (unsigned i = 0; i < 20; i++)
        if (gList_9f0040[i] == v) {
            gList_9f0040[i] = 0;
            return true;
        }
    return false;
}

// 0x459680
int Func_459680(int a0) { return g_9f02f2[a0].field_0 << 16 | a0; }

// Pickups (0x20 each at 0x9f02d8, 620): +0 ?, object +4, ammo +8, timer +0xc, position * 8 +0x10..
// +0x14, money +0x16, model +0x18, reference +0x1a, type +0x1c, flags +0x1d. Fields by offset.
struct CPickup_459 {
    bool IsVisible();
    void GiveUsAPickUpObject(void** obj, int slot); // 0x45af10
    void Remove();                                  // 0x459b20
    int   field_0;
    void* object;
    int   ammo;
    int   timer;
    short x, y, z;
    short money;
    short model;
    unsigned short ref;
    unsigned char type;
    unsigned char flags;
    short pad_1e;
};
extern CPickup_459 gPickups_9f02d8[620]; // 0x9f02d8
extern char gCameraPlaceable_bfc448[];  // 0xbfc448 (camera placeable: position +4, matrix +0x14)
extern short gPickupIds_9f02f2[][0x10]; // 0x9f02f2: +0x12 of each 0x20-byte pickup at 0x9f02e0
// pickup index of a handle (index | id << 16), -1 when stale
// 0x4596a0
int GetActualPickupIndex_4596a0(int handle) {
    int i;
    if (handle == -1 || (i = handle & 0xffff, (short)((unsigned)handle >> 16) != gPickupIds_9f02f2[i][0]))
        i = -1;
    return i;
}

void ClearBlipForEntity_459(int type, int handle); // 0x5a52d0
struct CEntityV_459 { virtual void DeletingDtor(int flags); };
void WorldRemove_459(void* e);                     // 0x57c480
// its radar blip and its object (removed from the world and deleted) go; marked removed (flags bit 0)
// 0x459b20
void CPickup_459::Remove() {
    unsigned i = (unsigned)(this - gPickups_9f02d8);
    ClearBlipForEntity_459(7, ref << 16 | i);
    if (object) {
        WorldRemove_459(object);
        if (object)
            ((CEntityV_459*)object)->DeletingDtor(1);
        object = 0;
    }
    flags |= 1;
    type = 0;
}

// within 100 units (2d) of the camera
// 0x459b80
bool CPickup_459::IsVisible() {
    float px = x * 0.125f, py = y * 0.125f;
    char* m = *(char**)(gCameraPlaceable_bfc448 + 0x14);
    float* c = m ? (float*)(m + 0x30) : (float*)(gCameraPlaceable_bfc448 + 4);
    float dx = c[0] - px, dy = c[1] - py;
    return sqrtf(dx * dx + dy * dy) < 100.0;
}

struct CEntityDel_45b { virtual void* DeletingDtor(unsigned flags); };
void WorldRemove_45b(void* e); // 0x57c480
void WorldAdd_45b(void* e);    // 0x57c410
extern int gTimeInMs_45b;      // 0xc0fd74
// a new pickup in a free slot (types 0xb / 0xd and forced ones from the top); replaces the oldest
// type 8, then type 4 / 5 one when full. Returns the handle (reference << 16 | slot) or -1.
// 0x45b650
int GenerateNewPickup_45b650(float px, float py, float pz, short model, unsigned char type, int ammo,
                             short money, bool forced, const char* name) {
    int i;
    if (type == 0xd || type == 0xb || forced) {
        for (i = 619; i >= 0; i--)
            if (!gPickups_9f02d8[i].type)
                goto found;
    }
    for (i = 0; i < 620; i++)
        if (!gPickups_9f02d8[i].type)
            goto found;
    for (i = 0; i < 620; i++)
        if (gPickups_9f02d8[i].type == 8)
            goto replace;
    for (i = 0; i < 620; i++)
        if (gPickups_9f02d8[i].type == 4 || gPickups_9f02d8[i].type == 5)
            goto replace;
    return -1;
replace:
    if (gPickups_9f02d8[i].object) {
        WorldRemove_45b(gPickups_9f02d8[i].object);
        if (gPickups_9f02d8[i].object)
            ((CEntityDel_45b*)gPickups_9f02d8[i].object)->DeletingDtor(1);
        gPickups_9f02d8[i].object = 0;
    }
found:
    {
        CPickup_459* p = &gPickups_9f02d8[i];
        p->type = type;
        p->field_0 = 0;
        p->ammo = ammo;
        p->money = money;
        int t = gTimeInMs_45b;
        p->timer = t;
        p->flags = (unsigned char)((forced & 1) * 2) | (p->flags & 0xf8);
        if (type == 4)
            p->timer = t + 20000;
        else if (type == 5)
            p->timer = t + 120000;
        else if (type == 8)
            p->timer = t + 30000;
        else {
            if (type == 9 || type == 10) {
                p->type = 9;
                p->timer = t + 1500;
            }
            if (type == 0xb || type == 0xc) {
                p->type = 0xb;
                p->timer = t + 1500;
            }
        }
        p->model = model;
        int prop = !name ? 0 : !_stricmp("PROP_3", name) ? 1 : _stricmp("PROP_4", name) ? 0 : 2;
        p->flags ^= ((prop << 4) ^ p->flags) & 0x70;
        p->x = (short)(px * 8.0);
        p->y = (short)(py * 8.0);
        p->z = (short)(pz * 8.0);
        bool vis = p->IsVisible();
        p->object = 0;
        p->flags ^= ((vis << 3) ^ p->flags) & 8;
        if (p->flags & 8) {
            p->GiveUsAPickUpObject(&p->object, -1);
            if (p->object)
                WorldAdd_45b(p->object);
        }
        if (p->ref < 0xfffe) {
            p->ref++;
            return (p->ref << 16) | i;
        }
        p->ref = 1;
        return i | 0x10000;
    }
}

// removes the pickup of a live handle
// 0x45ba60
void RemovePickup_45ba60(int handle) {
    if (handle != -1 && (short)((unsigned)handle >> 16) == (short)gPickups_9f02d8[handle & 0xffff].ref
        && (handle & 0xffff) != -1)
        gPickups_9f02d8[handle & 0xffff].Remove();
}

// 0x45db60
float CUnk_4437ab_2::Func_45db60() { return field_8 / 16383.5; }

extern int g_9f50d0_45d[4]; // 0x9f50d0
extern int g_9f50f0_45d[4]; // 0x9f50f0
extern int g_9f5200_45d[32]; // 0x9f5200
struct CRec_9f5284 { int a; int pad; char b; char pad2[7]; };
extern CRec_9f5284 gRecs_9f5284[475]; // 0x9f5284
// 0x45dbd0
void Func_45dbd0() {
    for (int i = 0; i < 4; i++)
        g_9f50d0_45d[i] = 0;
    for (int i = 0; i < 4; i++)
        g_9f50f0_45d[i] = 0;
    for (int i = 0; i < 32; i++)
        g_9f5200_45d[i] = 0;
    for (int i = 0; i < 475; i++) {
        gRecs_9f5284[i].a = 0;
        gRecs_9f5284[i].b = 0;
    }
}

// 0x45e5a0
void Func_45e5a0() {}

// Clears tables at 0x9f50d0..0x9f703c.
struct CEntry_45e7f0 { // 0x10 bytes, 475 entries at 0x9f5284
    int field_0;
    int field_4;
    unsigned char field_8;
    char pad_9[7];
};
extern CEntry_45e7f0 gEntries_9f5284[475]; // 0x9f5284
extern int g_9f50d0[4];  // 0x9f50d0
extern int g_9f50f0[4];  // 0x9f50f0
extern int g_9f5200[32]; // 0x9f5200

struct CCarRec_9f5280 { int number; int data; int pad[2]; };
extern CCarRec_9f5280 gCarRecs_9f5280[]; // 0x9f5280
extern int gNumCarRecs_9f7030;           // 0x9f7030
// registers carrec<n>.rrr; returns its index
// 0x45e5b0
int RegisterCarRecording_45e5b0(const char* name) {
    int n = 0x352;
    if (!sscanf(name, "carrec%d", &n))
        sscanf(name, "CARREC%d", &n);
    gCarRecs_9f5280[gNumCarRecs_9f7030].number = n;
    gCarRecs_9f5280[gNumCarRecs_9f7030++].data = 0;
    return gNumCarRecs_9f7030 - 1;
}

// 0x45e7f0
void Func_45e7f0() {
    for (int i = 0; i < 475; i++)
        gEntries_9f5284[i].field_0 = 0;
    for (int i = 0; i < 4; i++)
        g_9f50d0[i] = 0;
    for (int i = 0; i < 4; i++)
        g_9f50f0[i] = 0;
    for (int i = 0; i < 32; i++)
        g_9f5200[i] = 0;
    for (int i = 0; i < 475; i++) {
        gEntries_9f5284[i].field_0 = 0;
        gEntries_9f5284[i].field_8 = 0;
    }
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_914864; // 0x914864
// 0x8994b0 target: ??__Eg_9ef5f8@@YAXXZ
float g_9ef5f8 = g_914864 * 10.0; // 0x9ef5f8
extern float g_914a94; // 0x914a94
// 0x899500 target: ??__Eg_9f5060@@YAXXZ
float g_9f5060 = g_914a94 * 10.0; // 0x9f5060
extern float g_914aa8; // 0x914aa8
// 0x899520 target: ??__Eg_9f7034@@YAXXZ
float g_9f7034 = g_914aa8 * 10.0; // 0x9f7034

#include "StaticObjects.h"
// 0x4582c0
CStatic_4582c0::CStatic_4582c0() {}
// 0x8994d0 target: ??__Eg_9ef608@@YAXXZ
// 0x89d2a0 target: ??__Fg_9ef608@@YAXXZ
CStatic_4582c0 g_9ef608[50]; // 0x9ef608

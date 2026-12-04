#include "Ped.h"
#include "DraftArg.h"
#include "FxQuality.h"
#include "AEAudioEntity.h"
#include <stddef.h>
#include "Cam.h"
#include "Bike.h"
#include "Automobile.h"
#include "Veh.h"
#include "Pad.h"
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
#include "Rgba_72f340.h"
#include "Rect.h"
#include "StaticObjects.h"

// Unit 0x7587d0-0x760c90 (split from platform/unit_70a21d.cpp; start: low objmap boundary): script sounds, cull /
// attribute / mirror zones and more; likely several objects.
extern short g_d0d068;         // 0xd0d068
extern float gInterp;          // 0xd0d05c
extern float g_d0d074;         // 0xd0d074
extern float g_d0d044;         // 0xd0d044
extern float g_d0d084;         // 0xd0d084
extern short g_d0d070;         // 0xd0d070
extern short g_d0d06c;         // 0xd0d06c
extern short gWeatherRegion;   // 0xd0d064
extern int gWeatherCycleIndex; // 0xd0d060
extern int g_d0d014;           // 0xd0d014
extern int gNumRainStreaks;    // 0xd0d004
extern int g_d0d00c;           // 0xd0d00c
extern int g_d0d008;           // 0xd0d008
extern int g_94d56c;           // 0x94d56c
extern char g_d0d000;          // 0xd0d000
extern short g_d0d068;         // 0xd0d068

extern char gScriptSounds_d0c498[3][0x3cc]; // 0xd0c498
extern int g_c0fd74_75b;                    // 0xc0fd74
extern int gSoundIdx_d0c470[9];             // 0xd0c470
void Rw_82e580(int a);                      // 0x82e580 (RenderWare)
// 64 records (0x1c) chained into a free list: +0x14 next, +0x18 prev
struct CRec_758 {
    int a;
    short b;
    char c;
    char pad;
    int d, e, f;
    CRec_758* next;
    CRec_758* prev;
};
extern CRec_758* gRecFree_d0bba0; // 0xd0bba0
extern int gRecUsed_d0bba4;       // 0xd0bba4
extern CRec_758 gRecs_d0bbb8[64]; // 0xd0bbb8
void Func_75a4c0(char kind);      // 0x75a4c0

// 0x75a5f0
void Func_75a5f0() { Func_75a4c0(2); }

// 0x75ca60
int Func_75ca60(short a) {
    if (a == 4 || a == 15 || a == 12 || a == 7)
        return 1;
    return 0;
}

// 0x75ca90
int Func_75ca90(short a) {
    if (a == 16 || a == 8)
        return 1;
    return 0;
}

// 0x75cab0
int Func_75cab0(short a) { return a == 9; }

// 0x7587d0
bool Func_7587d0() {
    Rw_82e580(0);
    gRecFree_d0bba0 = gRecs_d0bbb8;
    gRecUsed_d0bba4 = 0;
    for (int i = 0; i < 64; i++) {
        CRec_758& r = gRecs_d0bbb8[i];
        r.a = 0;
        r.b = 0;
        r.c = 0;
        r.e = 0;
        r.d = 0;
        r.f = 0;
        if (i == 0)
            r.prev = 0;
        else
            r.prev = &gRecs_d0bbb8[i - 1];
        r.next = i == 63 ? 0 : &gRecs_d0bbb8[i + 1];
    }
    return true;
}
// a stencil-shadow record (0x1c, lists 0xd0bba4 in use / 0xd0bba0 free): entity +0 (referenced),
// triangle count +4, kind +6 (1 vehicle, 2 object/other), +8 = 9 * triangles, +0xc, edge / vertex
// data +0x10 (0x6c per triangle), links next +0x14 / prev +0x18. Names are placeholders.
struct CListRec_759 {
    int id;        // +0x0 the entity
    short numTris; // +0x4
    char kind;     // +0x6
    char pad_7;
    int f8;             // +0x8
    int fc;             // +0xc
    char* data;         // +0x10
    CListRec_759* next; // +0x14
    CListRec_759* prev; // +0x18
    void Release();
    CListRec_759* Init_759f90(int id, unsigned char kind); // 0x759f90
};
typedef char CListRec_759_size_check[sizeof(CListRec_759) == 0x1c || sizeof(void*) != 4 ? 1 : -1];

// ---- stencil shadow volumes (0x758860 .. 0x759070); layouts by offset
// toggles the edge (a, b) in the list: removed when present in either direction (the last one moves
// into its place), else appended. A register-argument function in the original (list in ecx, count in
// edx, a in edi); here a same-file static.
// 0x758860 target: ?ToggleEdge_758860@@YAXPAFPAGFF@Z
__declspec(noinline) static void ToggleEdge_758860(short* edges, unsigned short* count, short a, short b) {
    int n = *count;
    for (int i = 0; i < *count; i++) {
        short e0 = edges[i * 2];
        if ((e0 == a && edges[i * 2 + 1] == b) || (e0 == b && edges[i * 2 + 1] == a)) {
            if (*count > 1) {
                edges[i * 2] = edges[n * 2 - 2];
                edges[i * 2 + 1] = edges[*count * 2 - 1];
            }
            (*count)--;
            return;
        }
    }
    edges[n * 2] = a;
    edges[*count * 2 + 1] = b;
    (*count)++;
}

struct CShadowData_758 { // the collision model's shadow mesh (+0x2c)
    char pad_0[7];
    unsigned char flags; // +0x7 (4: usable)
    char pad_8[0x18];
    int numTris;  // +0x20
    int numVerts; // +0x24
    char pad_28[4];
    unsigned short* tris;                // +0x2c (4 shorts per triangle)
    void GetVertex(CVector* out, int i); // 0x41a3d0
};
struct CTransformSh_758 {
    void UpdateMatrix(void* m); // 0x5600f0
};
void TransformPoints(CVector* out, int n, CMatrix* m, CVector* in); // 0x55fb20
extern CVector gDir;                                                // 0x94d4c8 (shadow light direction, 0x759800)
extern short* gShadowEdges_d0bba8;                                  // 0xd0bba8
extern CVector* gShadowLocal_d0bbac;                                // 0xd0bbac
extern CVector* gShadowWorld_d0bbb0;                                // 0xd0bbb0
// the shadow volume of the record's entity (`vehicle`: bikes use their lean matrix) as triangles
// into rec->data: lit triangles (and their silhouette edges, by toggling) at the mesh, the others
// pushed len along the light; then each silhouette edge as a quad
static bool BuildShadowVolume_758(CListRec_759* rec, float len, bool vehicle) {
    CBike* e = ((CBike*)((char*)rec->id));
    CShadowData_758* sd = *(CShadowData_758**)(((CEntity*)(char*)e)->GetColModel() + 0x2c);
    if (!sd || sd->numTris != rec->numTris)
        return false;
    if (e->m_matrix == 0) {
        ((CEntity*)(char*)e)->AllocateMatrix();
        ((CTransformSh_758*)((char*)e + 4))->UpdateMatrix((*(void**)&e->m_matrix));
    }
    CMatrix* mat = e->m_matrix;
    if (vehicle && (((char*)e)[0x36] & 7) == 2 && e->m_nVehicleType == 9) {
        ((CBike*)(char*)e)->CalculateLeanMatrix();
        mat = (CMatrix*)((char*)e + 0x5cc);
    }
    CMatrix inv;
    inv.m_attached = 0;
    inv.m_ownsAttached = 0;
    Func_5b1b70(mat, &inv);
    CVector o;
    o.x = o.y = o.z = 0.0f;
    CVector L = gDir;
    CVector l = L;
    CVector t;
    o = *MultiplyMatrixWithVector(&t, &inv, &o);
    l = *MultiplyMatrixWithVector(&t, &inv, &l);
    CVector dir;
    dir.x = l.x - o.x;
    dir.y = l.y - o.y;
    dir.z = l.z - o.z;
    short* edges = gShadowEdges_d0bba8;
    int n = rec->numTris;
    rec->fc = 0;
    int nv = sd->numVerts;
    unsigned short ne = 0;
    CVector* lv = gShadowLocal_d0bbac;
    CVector* wv = gShadowWorld_d0bbb0;
    for (int i = 0; i < nv; i++)
        sd->GetVertex(&lv[i], i);
    TransformPoints(wv, nv, mat, lv);
    for (int i = 0; i < n; i++) {
        unsigned short* tri = &sd->tris[i * 4];
        unsigned short a = tri[0], b = tri[1], c = tri[2];
        CVector va = lv[a], vb = lv[b], vc = lv[c];
        CVector wa = wv[a], wb = wv[b], wc = wv[c];
        float e1x = vb.x - va.x, e1y = vb.y - va.y, e1z = vb.z - va.z;
        float e2x = vc.x - va.x, e2y = vc.y - va.y, e2z = vc.z - va.z;
        float nx = e1y * e2z - e1z * e2y;
        float ny = e2x * e1z - e1x * e2z;
        float nz = e2y * e1x - e1y * e2x;
        float d = nx * dir.x + ny * dir.y + nz * dir.z;
        if (!(d < 0.0f)) {
            ToggleEdge_758860(edges, &ne, a, b);
            ToggleEdge_758860(edges, &ne, b, c);
            ToggleEdge_758860(edges, &ne, c, a);
            if (rec->fc + 3 >= rec->f8)
                break;
            CVector* out = (CVector*)(rec->data + rec->fc * 12);
            out[0] = wa;
            out[1] = wc;
            out[2] = wb;
        } else {
            float ox = L.x * len, oy = L.y * len, oz = L.z * len;
            if (rec->fc + 3 >= rec->f8)
                break;
            CVector* out = (CVector*)(rec->data + rec->fc * 12);
            out[0].x = ox + wa.x;
            out[0].y = wa.y + oy;
            out[0].z = wa.z + oz;
            out[1].x = ox + wc.x;
            out[1].y = wc.y + oy;
            out[1].z = wc.z + oz;
            out[2].x = ox + wb.x;
            out[2].y = wb.y + oy;
            out[2].z = wb.z + oz;
        }
        rec->fc += 3;
    }
    float ox = L.x * len, oy = L.y * len, oz = L.z * len;
    for (int i = 0; i < ne; i++) {
        CVector u = wv[(unsigned short)edges[i * 2]];
        CVector v = wv[(unsigned short)edges[i * 2 + 1]];
        CVector uo, vo;
        uo.x = ox + u.x;
        uo.y = u.y + oy;
        uo.z = u.z + oz;
        vo.x = ox + v.x;
        vo.y = oy + v.y;
        vo.z = oz + v.z;
        if (rec->fc + 6 >= rec->f8)
            break;
        CVector* out = (CVector*)(rec->data + rec->fc * 12);
        out[0] = u;
        out[1] = v;
        out[2] = uo;
        out[3] = v;
        out[4] = vo;
        out[5] = uo;
        rec->fc += 6;
    }
    inv.Func_5b1130();
    return true;
}
// a vehicle's shadow volume (5 units long, 40 for helicopters and planes)
// 0x7588e0 target: ?BuildVehicleShadow_7588e0@@YA_NPAUCListRec_759@@PAUCVector@@@Z
__declspec(noinline) bool BuildVehicleShadow_7588e0(CListRec_759* rec, CVector*) {
    char* e = (char*)rec->id;
    float len = 5.0f;
    if ((e[0x36] & 7) == 2 && (*(int*)(e + 0x594) == 4 || *(int*)(e + 0x594) == 3))
        len = 40.0f;
    return BuildShadowVolume_758(rec, len, true);
}
// a world object's shadow volume (60 units long)
// 0x759070 target: ?BuildObjectShadow_759070@@YA_NPAUCListRec_759@@PAUCVector@@@Z
__declspec(noinline) bool BuildObjectShadow_759070(CListRec_759* rec, CVector*) { return BuildShadowVolume_758(rec, 60.0f, false); }

extern CVector gDir; // 0x94d4c8
// 0x759800
bool SetNormalisedDir(CVector* v) {
    CVector t = *v;
    t.Normalise();
    gDir = t;
    return true;
}

extern CListRec_759* gRecList_d0bba4; // 0xd0bba4
// the record with that id in the 0xd0bba4 list, else 0
// 0x759850 target: ?FindRec_759850@@YAPAUCListRec_759@@H@Z
__declspec(noinline) CListRec_759* FindRec_759850(int id) {
    for (CListRec_759* r = gRecList_d0bba4; r; r = r->next)
        if (r->id == id)
            return r;
    return 0;
}

// moves rec from the list *from to the front of *to (links next +0x14, prev +0x18)
// 0x759870 target: ?MoveRec_759870@@YAXPAPAUCListRec_759@@0PAU1@@Z
__declspec(noinline) void MoveRec_759870(CListRec_759** from, CListRec_759** to, CListRec_759* rec) {
    CListRec_759** prevOf = (CListRec_759**)((char*)rec + 0x18);
    CListRec_759* prev = *prevOf;
    if (prev == 0) {
        *from = rec->next;
        if (rec->next)
            rec->next->prev = 0;
    } else if (rec->next == 0) {
        prev->next = 0;
    } else {
        rec->next->prev = prev;
        (*prevOf)->next = rec->next;
    }
    rec->next = *to;
    *prevOf = 0;
    *to = rec;
    if (rec->next)
        rec->next->prev = rec;
}
extern RwGlobals* gRwEngineInstance; // 0xd23664

// the stencil-shadow Im3D batch: vertices (0x24, colour +0x18) at 0xcef2a8, indices at 0xced2a8
struct CIm3DVertex_759 {
    CVector pos;
    float n[3];
    unsigned color;
    float u, v;
};
extern CIm3DVertex_759 gTempVerts[0x800];                               // 0xcef2a8
extern unsigned short gTempIndices[0x1000];                             // 0xced2a8
extern int gNumTempIndices;                                             // 0xced2a0
extern int gNumTempVerts;                                               // 0xced22c
void Func_551d80();                                                     // 0x551d80
void* RwIm3DTransform(void* v, int n, void* m, int flags);              // 0x823c60
int RwIm3DRenderIndexedPrimitive(int prim, unsigned short* idx, int n); // 0x823d60
int RwIm3DEnd();                                                        // 0x823d30
static void DrawShadowBatch_759() {
    (*(void (**)(int, int))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(1, 0);
    Func_551d80();
    if (RwIm3DTransform(gTempVerts, gNumTempVerts, 0, 0x18)) {
        RwIm3DRenderIndexedPrimitive(3, gTempIndices, gNumTempIndices);
        RwIm3DEnd();
    }
    gNumTempVerts = 0;
    gNumTempIndices = 0;
}
// 0x7598d0
void FlushShadowBatchIf_7598d0(char force, int nIdx, int nVerts) {
    if (gNumTempIndices + nIdx >= 0x1000 || nVerts + gNumTempVerts >= 0x800 || force) {
        if (gNumTempIndices && gNumTempVerts) {
            // DrawShadowBatch_759 written out: the original inlines it here
            (*(void (**)(int, int))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(1, 0);
            Func_551d80();
            if (RwIm3DTransform(gTempVerts, gNumTempVerts, 0, 0x18)) {
                RwIm3DRenderIndexedPrimitive(3, gTempIndices, gNumTempIndices);
                RwIm3DEnd();
            }
            gNumTempVerts = 0;
            gNumTempIndices = 0;
        }
    }
}
// draws the batch first if nIdx indices / nVerts vertices would not fit
// 0x759970 target: ?FlushShadowBatch_759970@@YAXHH@Z
__declspec(noinline) void FlushShadowBatch_759970(int nIdx, int nVerts) {
    if ((gNumTempIndices + nIdx >= 0x1000 || nVerts + gNumTempVerts >= 0x800) && gNumTempIndices &&
        gNumTempVerts)
        DrawShadowBatch_759();
}

static void AddShadowTris_759(CVector* v, int n, unsigned color) {
    FlushShadowBatch_759970(n, n);
    for (int i = 0; i < n; i++)
        gTempIndices[gNumTempIndices + i] = (unsigned short)(gNumTempIndices + i);
    for (int i = 0; i < n; i++) {
        gTempVerts[gNumTempVerts + i].pos = v[i];
        gTempVerts[gNumTempVerts + i].color = color;
    }
    gNumTempIndices += n;
    gNumTempVerts += n;
}
// every shadow volume (triangles in rec->data) in the colour rgba, through the batch
// 0x759a00
bool DrawShadowVolumes_759a00(unsigned char* rgba) {
    unsigned color = ((rgba[3] << 8 | rgba[0]) << 8 | rgba[1]) << 8 | rgba[2];
    gNumTempIndices = 0;
    gNumTempVerts = 0;
    CListRec_759* r = gRecList_d0bba4;
    if (!r)
        return true;
    do {
        CListRec_759* next = r->next;
        CVector* v = (CVector*)r->data;
        int groups = r->fc / 6;
        for (int g = 0; g < groups; g++)
            AddShadowTris_759(v + g * 6, 6, color);
        if ((r->fc / 3) & 1)
            AddShadowTris_759(v + groups * 6, 3, color);
        r = next;
    } while (r);
    if (gNumTempIndices && gNumTempVerts)
        DrawShadowBatch_759();
    return true;
}

void MemFree_75a(void* p);             // 0x778680
extern CListRec_759* gFreeRecs_d0bba0; // 0xd0bba0
// releases the record (entity reference, data at +0x10) and moves it to the free list
// 0x75a020 target: ?Release@CListRec_759@@QAEXXZ
__declspec(noinline) void CListRec_759::Release() {
    CListRec_759* r = this;
    int* f = (int*)r;
    if (f[0])
        ((CEntity*)f[0])->CleanUpOldReference((void**)((char**)r));
    f[0] = 0;
    ((char*)r)[6] = 0;
    f[3] = 0;
    f[2] = 0;
    if (f[4]) {
        MemFree_75a((void*)f[4]);
        f[4] = 0;
    }
    MoveRec_759870(&gRecList_d0bba4, &gFreeRecs_d0bba0, r);
}

// releases every record on the active list (entity reference, data) and moves it to the free list
// 0x75a0a0
void ReleaseAllRecs_75a0a0() {
    CListRec_759* r = gRecList_d0bba4;
    while (r) {
        CListRec_759* next = r->next;
        if (r->id)
            ((CEntity*)r->id)->CleanUpOldReference((void**)r);
        r->id = 0;
        r->kind = 0;
        r->fc = 0;
        r->f8 = 0;
        if (r->data) {
            MemFree_75a(r->data);
            r->data = 0;
        }
        // MoveRec_759870(&gRecList_d0bba4, &gFreeRecs_d0bba0, r), inlined in the original
        CListRec_759* prev = r->prev;
        if (!prev) {
            gRecList_d0bba4 = r->next;
            if (r->next)
                r->next->prev = 0;
        } else if (!r->next) {
            prev->next = 0;
        } else {
            r->next->prev = prev;
            prev->next = r->next;
        }
        r->next = gFreeRecs_d0bba0;
        r->prev = 0;
        gFreeRecs_d0bba0 = r;
        if (r->next)
            r->next->prev = r;
        r = next;
    }
}

// ---- stencil shadows (0x759db0 .. 0x75ad60)
static inline int Fl_75a(float v) { return (int)floorf(v); }
struct CColModelS_75 {
    char pad[0x18];
    CVector centre;
    float radius;
    char pad_28[4];
    char* shadowData;
}; // +0x18 +0x24 +0x2c
struct CEntityS_75 {
    CColModelS_75* GetColModel();       // 0x545010
    void RegisterReference(char** ref); // 0x568e60
};
CVector* MulMatVec_75(CVector* out, void* m, CVector* v);   // 0x5b3320
void TransformSimple_75(CVector* out, void* t, CVector* v); // 0x55fe30
// signed squared distance from p to the entity's bounding sphere (negative inside)
static float SphereDist_75(char* e, CVector* p) {
    CColModelS_75* col = ((CEntityS_75*)e)->GetColModel();
    CVector c;
    if (*(void**)(e + 0x14)) {
        CVector l = col->centre;
        CVector t;
        c = *MulMatVec_75(&t, *(void**)(e + 0x14), &l);
    } else
        TransformSimple_75(&c, e + 4, &col->centre);
    CVector d;
    d.x = p->x - c.x;
    d.y = p->y - c.y;
    d.z = p->z - c.z;
    float r = col->radius;
    float len = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
    float sign = 1.0f;
    if (r > len)
        sign = -1.0f;
    float k = len - r;
    return k * k * sign;
}
// the original has this function twice (0x759db0 for world objects, 0x759ea0 for vehicles); the entity
// comes in eax there, here the same-file static convention
// 0x759db0 target: ?SphereDistObj_759db0@@YAMPADPAUCVector@@@Z
__declspec(noinline) static float SphereDistObj_759db0(char* e, CVector* p) { return SphereDist_75(e, p); }
// 0x759ea0 target: ?SphereDistVeh_759ea0@@YAMPADPAUCVector@@@Z
__declspec(noinline) static float SphereDistVeh_759ea0(char* e, CVector* p) { return SphereDist_75(e, p); }

extern CFxQuality gFx;                    // 0xb125e0
extern char* gRwCamera;                   // 0xca3da8
extern int gScreenW;                      // 0xca3db0
extern int gScreenH;                      // 0xca3db4
extern int gRtShadowIntensity;            // 0xc0f6e8
void Sprite2dInitPerFrame();              // 0x756aa0
void DrawRect(CRect* r, CRGBA_72f340* c); // 0x757690
static inline void RS_75a(int s, int v) { (*(void (**)(int, int))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(s, v); }
// stencil shadows on screen: the volumes into the stencil (back faces incrementing, front faces
// decrementing), then a screen-wide black rect (alpha 50 scaled by 0xc0f6e8) where the stencil is set
void* RwMalloc(unsigned size, int hint); // 0x778660
// claims a free record for entity id (kind 1 vehicle, 2 object) and gives it a triangle buffer; the
// shadow data of the entity supplies the triangle count. Returns this, or 0 when it cannot.
// 0x759f90
CListRec_759* CListRec_759::Init_759f90(int id, unsigned char kind) {
    if (kind == 0 || kind > 2)
        return 0;
    char* sd = ((CEntityS_75*)id)->GetColModel()->shadowData;
    if (!sd || !(sd[7] & 4))
        return 0;
    int n = *(int*)(sd + 0x20);
    if (n <= 0)
        return 0;
    numTris = (short)n;
    f8 = n * 9;
    this->id = id;
    this->kind = (char)kind;
    fc = 0;
    data = (char*)RwMalloc(f8 * 12, 0);
    ((CEntityS_75*)this->id)->RegisterReference((char**)this);
    MoveRec_759870(&gFreeRecs_d0bba0, &gRecList_d0bba4, this);
    return this;
}
// 0x75a140
bool RenderStencilShadows() {
    if (gFx.GetFxQuality() < 1 || *(int*)(*(char**)(gRwCamera + 0x60) + 0x14) < 0x20)
        return false;
    RS_75a(8, 0);
    RS_75a(0x15, 1);
    RS_75a(7, 1);
    RS_75a(0xe, 0);
    RS_75a(1, 0);
    RS_75a(0xc, 1);
    RS_75a(10, 1);
    RS_75a(0xb, 2);
    RS_75a(0x1b, -1);
    RS_75a(0x1c, -1);
    RS_75a(0x19, 8);
    RS_75a(0x16, 1);
    RS_75a(0x17, 1);
    RS_75a(0x18, 1);
    RS_75a(0x1a, 0);
    RS_75a(6, 1);
    RS_75a(0x17, 7);
    RS_75a(0x14, 3);
    CRGBA_72f340 black(0, 0, 0, 0xff);
    DrawShadowVolumes_759a00(&black.r);
    RS_75a(0x17, 8);
    RS_75a(0x14, 2);
    CRGBA_72f340 black2(0, 0, 0, 0xff);
    DrawShadowVolumes_759a00(&black2.r);
    RS_75a(0xc, 0);
    RS_75a(8, 1);
    RS_75a(6, 1);
    RS_75a(0x15, 0);
    RS_75a(7, 2);
    RS_75a(0x14, 2);
    RS_75a(8, 0);
    RS_75a(6, 0);
    RS_75a(0x15, 1);
    RS_75a(0xe, 0);
    RS_75a(0xc, 1);
    RS_75a(10, 5);
    RS_75a(0xb, 6);
    RS_75a(7, 1);
    RS_75a(1, 0);
    RS_75a(0x14, 1);
    RS_75a(0x1a, 1);
    RS_75a(0x19, 4);
    RS_75a(0x16, 1);
    RS_75a(0x17, 1);
    RS_75a(0x18, 1);
    Sprite2dInitPerFrame();
    CRGBA_72f340 c(0, 0, 0, 0x32);
    CRect r;
    r.left = 0.0f;
    r.top = 0.0f;
    c.a = (unsigned char)((gRtShadowIntensity * c.a) >> 8);
    r.right = (float)gScreenW;
    r.bottom = (float)gScreenH;
    DrawRect(&r, &c);
    RS_75a(0x15, 0);
    RS_75a(8, 1);
    RS_75a(6, 1);
    RS_75a(0xc, 0);
    RS_75a(7, 2);
    RS_75a(0x14, 2);
    return true;
}

extern ObjectPool<char[0xa18]>* gVehiclePool; // 0xc018ac
extern int gCurrArea_75a;                     // 0xbffbe4
extern unsigned short gScanCode;              // 0xc100c0
void ClearScanCodes();                        // 0x57c660
struct CPtrNode_75a {
    char* item;
    CPtrNode_75a* next;
};
extern CPtrNode_75a* gSectors[120 * 120][2];            // 0xc103f0 (first list per sector)
extern CPtrNode_75a* gRepeatSectors_c2c5f8[16 * 16][3]; // 0xc2c5f8
struct CModelType_75a {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual char GetModelType();
};
extern CModelType_75a* gModelInfos[];    // 0xb12818
void* RwMalloc(unsigned size, int hint); // 0x778660
static inline bool EntityGone_75a(char* e) {
    return (e[0x36] & 7) == 4 && (!((*(unsigned*)(e + 0x1c) >> 7) & 1) || ((*(unsigned*)(e + 0x140) >> 6) & 1) ||
                                  ((*(unsigned*)(e + 0x140) >> 10) & 1));
}
// a free record for the entity (kind 1 world object, 2 vehicle) with room for its shadow triangles
static void TakeRec_75a(char* e, char kind) {
    CListRec_759* r = gFreeRecs_d0bba0;
    char* sd = ((CEntityS_75*)e)->GetColModel()->shadowData;
    if (sd && (sd[7] & 4)) {
        int n = *(int*)(sd + 0x20);
        if (n > 0) {
            r->numTris = (short)n;
            r->id = (intptr_t)e;
            r->kind = kind;
            r->fc = 0;
            r->f8 = n * 9;
            r->data = (char*)RwMalloc(n * 9 * 12, 0);
            ((CEntityS_75*)r->id)->RegisterReference((char**)&r->id);
            MoveRec_759870(&gFreeRecs_d0bba0, &gRecList_d0bba4, r);
        }
    }
}
static inline bool HasShadow_75a(char* e) {
    CColModelS_75* col = ((CEntityS_75*)e)->GetColModel();
    return col && col->shadowData && (col->shadowData[7] & 4);
}
// 0x75a4c0
// releases the records of one kind (char kind at +6) that hold an entity, and the records without one
// (their data freed); both kinds go to the free list
void Func_75a4c0(char kind) {
    CListRec_759* r = gRecList_d0bba4;
    while (r) {
        CListRec_759* next = r->next;
        if (!r->id) {
            r->id = 0;
            r->kind = 0;
            r->fc = 0;
            r->f8 = 0;
            if (r->data) {
                MemFree_75a(r->data);
                r->data = 0;
            }
            // MoveRec_759870(&gRecList_d0bba4, &gFreeRecs_d0bba0, r), inlined in the original
            CListRec_759* prev = r->prev;
            if (!prev) {
                gRecList_d0bba4 = r->next;
                if (r->next)
                    r->next->prev = 0;
            } else if (!r->next) {
                prev->next = 0;
            } else {
                r->next->prev = prev;
                prev->next = r->next;
            }
            r->next = gFreeRecs_d0bba0;
            r->prev = 0;
            gFreeRecs_d0bba0 = r;
            if (r->next)
                r->next->prev = r;
        } else if (r->kind == kind) {
            r->Release();
        }
        r = next;
    }
}

// keeps the records of entities within 50 (2500 squared) of p, drops gone or far ones, and adds
// vehicles and world objects (model type 1, this area) near p; false when out of records. With
// `purge` only records of gone entities are dropped.
// 0x75a600
bool UpdateShadowRecs_75a600(CVector* p, bool purge) {
    if (purge) {
        for (CListRec_759* r = gRecList_d0bba4; r;) {
            CListRec_759* next = r->next;
            char* e = (char*)r->id;
            if (!e || EntityGone_75a(e))
                r->Release();
            r = next;
        }
        return true;
    }
    for (CListRec_759* r = gRecList_d0bba4; r;) {
        CListRec_759* next = r->next;
        char* e = (char*)r->id;
        if (!e || EntityGone_75a(e))
            r->Release();
        else if (r->kind == 1) {
            if (SphereDistObj_759db0(e, p) > 2500.0f || (e[0x2f] != gCurrArea_75a && e[0x2f] != 0xd))
                r->Release();
        } else if (r->kind == 2) {
            if (SphereDistVeh_759ea0(e, p) > 2500.0f)
                r->Release();
        }
        r = next;
    }
    if (!gFreeRecs_d0bba0)
        return true;
    ObjectPool<char[0xa18]>* pool = gVehiclePool;
    int size = pool->size;
    for (int i = 0; i < size; i++) {
        char* v = (char*)pool->GetAt(i);
        if (!v || !HasShadow_75a(v) || *(int*)(v + 0xb0) == 0 || FindRec_759850((intptr_t)v))
            continue;
        if (!(SphereDistVeh_759ea0(v, p) <= 2500.0f))
            continue;
        if (!gFreeRecs_d0bba0)
            return false;
        TakeRec_75a(v, 2);
        if (!gFreeRecs_d0bba0)
            return false;
        pool = gVehiclePool;
    }
    if (!gFreeRecs_d0bba0)
        return true;
    int xs = Fl_75a((float)((p->x - 50.0) / 50.0 + 60.0));
    xs = xs > 0 ? xs : 0;
    int ys = Fl_75a((float)((p->y - 50.0) / 50.0 + 60.0));
    ys = ys > 0 ? ys : 0;
    int xe = Fl_75a((float)((p->x + 50.0) / 50.0 + 60.0));
    if (xe >= 0x77)
        xe = 0x77;
    int ye = Fl_75a((float)((p->y + 50.0) / 50.0 + 60.0));
    if (ye >= 0x77)
        ye = 0x77;
    if (gScanCode < 0xffff)
        gScanCode++;
    else {
        ClearScanCodes();
        gScanCode = 1;
    }
    for (int y = ys; y <= ye; y++)
        for (int x = xs; x <= xe; x++) {
            int cx = x > 0 ? x : 0;
            if (cx >= 0x77)
                cx = 0x77;
            int cy = y > 0 ? y : 0;
            if (cy >= 0x77)
                cy = 0x77;
            for (int l = 0; l < 2; l++) {
                CPtrNode_75a* n = l == 0 ? gSectors[cx + cy * 120][0] : gRepeatSectors_c2c5f8[(y & 0xf) * 16 + (x & 0xf)][0];
                while (n) {
                    char* e = n->item;
                    n = n->next;
                    if ((*(unsigned*)(e + 0x1c) & 0x4000000) || EntityGone_75a(e) || !HasShadow_75a(e) ||
                        *(unsigned short*)(e + 0x2c) == gScanCode)
                        continue;
                    *(unsigned short*)(e + 0x2c) = gScanCode;
                    if (((unsigned char)e[0x2f] != gCurrArea_75a && e[0x2f] != 0xd) ||
                        gModelInfos[*(short*)(e + 0x22)]->GetModelType() != 1)
                        continue;
                    CListRec_759* r;
                    for (r = gRecList_d0bba4; r; r = r->next)
                        if ((char*)r->id == e)
                            break;
                    if (r)
                        continue;
                    if (!(SphereDistObj_759db0(e, p) <= 2500.0f))
                        continue;
                    if (!gFreeRecs_d0bba0)
                        return false;
                    TakeRec_75a(e, 1);
                    if (!gFreeRecs_d0bba0)
                        return false;
                }
            }
        }
    return true;
}

extern unsigned char gShadowFrame_d0c2b9;   // 0xd0c2b9
extern unsigned char gShadowObjTurn_d0c2b8; // 0xd0c2b8
void MemFree_75ad(void* p);                 // 0x778680
// stencil shadows for this frame (fx quality >= 1, 32-bit frame buffer): records refreshed (fully
// every 8th frame), vehicle volumes every frame, object volumes a quarter per frame
// 0x75ad60
bool UpdateStencilShadows(CVector* p) {
    if (gFx.GetFxQuality() < 1 || *(int*)(*(char**)(gRwCamera + 0x60) + 0x14) < 0x20)
        return false;
    gShadowFrame_d0c2b9++;
    UpdateShadowRecs_75a600(p, (gShadowFrame_d0c2b9 & 7) != 0);
    gShadowEdges_d0bba8 = (short*)RwMalloc(0x6000, 0);
    gShadowLocal_d0bbac = (CVector*)RwMalloc(0x6000, 0);
    gShadowWorld_d0bbb0 = (CVector*)RwMalloc(0x6000, 0);
    unsigned char k = 0;
    for (CListRec_759* r = gRecList_d0bba4; r;) {
        CListRec_759* next = r->next;
        if (r->kind == 1) {
            if ((k & 3) == gShadowObjTurn_d0c2b8)
                BuildObjectShadow_759070(r, p);
            k++;
        } else if (r->kind == 2)
            BuildVehicleShadow_7588e0(r, p);
        r = next;
    }
    gShadowObjTurn_d0c2b8 = (gShadowObjTurn_d0c2b8 + 1) & 3;
    MemFree_75ad(gShadowEdges_d0bba8);
    gShadowEdges_d0bba8 = 0;
    MemFree_75ad(gShadowLocal_d0bbac);
    gShadowLocal_d0bbac = 0;
    MemFree_75ad(gShadowWorld_d0bbb0);
    gShadowWorld_d0bbb0 = 0;
    return true;
}

// three scripted sound records (0x3cc) reset, each with its audio entity at +0x32c
// Owner unknown: a table whose count (short at +4) indexes two 12-byte entry arrays and a dirty byte at +0x30c.
struct CSndTable_75b {
    void Func_75af80();
    void Func_75b030(const int* a, const int* b);
    char pad_0[0x32c];
    CAEWaterCannonAudioEntity m_audio; // +0x32c, ends at the original 0x3cc record stride
};
typedef char CSndTable_75b_size_check[sizeof(CSndTable_75b) == 0x3cc || sizeof(void*) != 4 ? 1 : -1];
typedef char CSndTable_75b_audio_offset_check[offsetof(CSndTable_75b, m_audio) == 0x32c || sizeof(void*) != 4 ? 1 : -1];
// 0x75af80
// the body of the record's init (what InitScriptSounds does per record, once): zeroes the state,
// sets the reference +8, the gSoundIdx table, then inits the audio entity at +0x32c with this
void CSndTable_75b::Func_75af80() {
    char* self = (char*)this;
    *(int*)self = 0;
    (*(short*)&this->pad_0[4]) = 0;
    (*(int*)&this->pad_0[8]) = g_c0fd74_75b;
    int* z = (int*)(self + 0x30c);
    z[0] = 0;
    z[1] = 0;
    z[2] = 0;
    z[3] = 0;
    z[4] = 0;
    z[5] = 0;
    z[6] = 0;
    z[7] = 0;
    gSoundIdx_d0c470[0] = 0x10000;
    gSoundIdx_d0c470[1] = 0x10002;
    gSoundIdx_d0c470[2] = 0x20003;
    gSoundIdx_d0c470[3] = 0x50004;
    gSoundIdx_d0c470[4] = 0x50006;
    gSoundIdx_d0c470[5] = 0x60007;
    gSoundIdx_d0c470[6] = 0x90008;
    gSoundIdx_d0c470[7] = 0x9000a;
    gSoundIdx_d0c470[8] = 0xa000b;
    m_audio.Initialise(this);
}

// 0x75b030
void CSndTable_75b::Func_75b030(const int* a, const int* b) {
    char* self = (char*)this;
    short n = (*(short*)&this->pad_0[4]);
    int* p = (int*)(self + (n * 3 + 3) * 4);
    p[0] = a[0];
    p[1] = a[1];
    p[2] = a[2];
    int* q = (int*)(self + (n * 3 + 99) * 4);
    q[0] = b[0];
    q[1] = b[1];
    q[2] = b[2];
    self[n + 0x30c] = 1;
}

// 0x75b090
void InitScriptSounds() {
    for (int i = 0; i < 3; i++) {
        char* r = gScriptSounds_d0c498[i];
        *(int*)r = 0;
        *(short*)(r + 4) = 0;
        *(int*)(r + 8) = g_c0fd74_75b;
        for (int o = 0x30c; o <= 0x328; o += 4)
            *(int*)(r + o) = 0;
        gSoundIdx_d0c470[0] = 0x10000;
        gSoundIdx_d0c470[1] = 0x10002;
        gSoundIdx_d0c470[2] = 0x20003;
        gSoundIdx_d0c470[3] = 0x50004;
        gSoundIdx_d0c470[4] = 0x50006;
        gSoundIdx_d0c470[5] = 0x60007;
        gSoundIdx_d0c470[6] = 0x90008;
        gSoundIdx_d0c470[7] = 0x9000a;
        gSoundIdx_d0c470[8] = 0xa000b;
        ((CSndTable_75b*)r)->m_audio.Initialise(r);
    }
}
// 0x75b160
// a record for sound id `id`: the one already holding it, else the first free one (reset, then id set);
// the entry pair goes in as in Func_75b030 (inlined in the original, hence the repeated stores)
void Func_75b160(int id, const int* a, const int* b) {
    short i = 0;
    do {
        char* r = (char*)gScriptSounds_d0c498 + (int)i * 0x3cc;
        if (*(int*)r == id) {
            short n = *(short*)(r + 4);
            int* p = (int*)(r + (n * 3 + 3) * 4);
            p[0] = a[0];
            p[1] = a[1];
            p[2] = a[2];
            int* q = (int*)(r + (n * 3 + 0x63) * 4);
            q[0] = b[0];
            q[1] = b[1];
            q[2] = b[2];
            r[*(short*)(r + 4) + 0x30c] = 1;
            return;
        }
        i = i + 1;
    } while (i < 3);
    i = 0;
    do {
        CSndTable_75b* r = (CSndTable_75b*)((char*)gScriptSounds_d0c498 + (int)i * 0x3cc);
        if (*(int*)r == 0) {
            r->Func_75af80();
            *(int*)r = id;
            char* c = (char*)r;
            short n = (*(short*)&r->pad_0[4]);
            int* p = (int*)(c + (n * 3 + 3) * 4);
            p[0] = a[0];
            p[1] = a[1];
            p[2] = a[2];
            int* q = (int*)(c + (n * 3 + 0x63) * 4);
            q[0] = b[0];
            q[1] = b[1];
            q[2] = b[2];
            c[(*(short*)&r->pad_0[4]) + 0x30c] = 1;
            return;
        }
        i = i + 1;
    } while (i < 3);
}

struct CWaterJet2_75b {
    void Func_75b290(); // 0x75b290
};
// the three 0xd0c498 records: audio update, then the active ones
// 0x75bf50
void Func_75bf50() {
    for (int i = 0; i < 3; i++) {
        char* r = gScriptSounds_d0c498[i];
        ((CSndTable_75b*)r)->m_audio.ClearSplashInfo();
        if (*(int*)r)
            ((CWaterJet2_75b*)r)->Func_75b290();
    }
}

struct CFireMgr_75c {
    void Func_549300(CVector p, float r, float a); // 0x549300
};
extern CFireMgr_75c gFireManager;  // 0xbff250
extern float gTimeStep;            // 0xc0fd50
extern unsigned gFrameCounter_75c; // 0xc0fd40
struct CWaterJet_75c {
    void Func_75ba00(); // 0x75ba00
};
// constants and globals read by the three functions below (0x75bf90, 0x75c770, 0x75ce50), by address
extern const double c_8a1fa8;                                  // 0x8a1fa8 (wrap threshold, pi)
extern const double c_8a1fb0;                                  // 0x8a1fb0 (full turn)
extern const double c_8a1fb8;                                  // 0x8a1fb8
extern const double c_8a1ef0;                                  // 0x8a1ef0
extern const double c_8a4058;                                  // 0x8a4058
extern const double c_8a1dd8;                                  // 0x8a1dd8
extern const double c_8a1e28;                                  // 0x8a1e28
extern const double c_8a62b0;                                  // 0x8a62b0
extern const double c_8a2490;                                  // 0x8a2490
extern const double c_8ade08;                                  // 0x8ade08
extern const double c_8a1db0;                                  // 0x8a1db0
extern const float c_8be22c;                                   // 0x8be22c
extern const float c_8be228;                                   // 0x8be228
extern const float c_8be238;                                   // 0x8be238
extern const float c_8be234;                                   // 0x8be234
extern const float c_8be230;                                   // 0x8be230
extern const float c_8be23c;                                   // 0x8be23c
extern const float c_8a2000;                                   // 0x8a2000
extern const float c_8ad738;                                   // 0x8ad738
extern const double c_8a2248;                                  // 0x8a2248
extern const double c_8a1fe8;                                  // 0x8a1fe8
extern const double c_8a1f50;                                  // 0x8a1f50 (double)
extern const double c_8a1f70;                                  // 0x8a1f70 (double)
extern const float c_8be250;                                   // 0x8be250
extern const float c_8be254;                                   // 0x8be254
extern const float c_8be24c;                                   // 0x8be24c
extern const double c_8a3618;                                  // 0x8a3618
extern const float c_8a403c;                                   // 0x8a403c
extern const float c_8a2318;                                   // 0x8a2318
extern const float c_8affd0;                                   // 0x8affd0
extern const float c_8a1f3c;                                   // 0x8a1f3c
extern const float c_8a23c4;                                   // 0x8a23c4
extern const double c_8a17c8;                                  // 0x8a17c8
extern const double c_8a2458;                                  // 0x8a2458
extern const double c_8a1f20;                                  // 0x8a1f20
extern const double c_8a1bc8;                                  // 0x8a1bc8
extern const double c_8a1d50;                                  // 0x8a1d50
extern const double c_8a2308;                                  // 0x8a2308
extern const float c_8a1dc8;                                   // 0x8a1dc8
extern const float c_8a2550;                                   // 0x8a2550
extern const float c_8a1fc8;                                   // 0x8a1fc8
extern unsigned char g_bfc4a1;                                 // 0xbfc4a1 (index byte)
extern unsigned char g_bfc5c8[];                               // 0xbfc5c8 (stride 0x11c)
extern float g_bfc74c[];                                       // 0xbfc74c (stride 0x8e floats)
extern float g_bfcdcc;                                         // 0xbfcdcc
extern float g_bfcdd0;                                         // 0xbfcdd0
extern char* g_bfc45c;                                         // 0xbfc45c
extern float g_bfc44c[];                                       // 0xbfc44c
extern float gWindX_d0d098, gWindY_d0d09c, gWindZ_d0d0a0;      // 0xd0d098 / 0xd0d09c / 0xd0d0a0
char* FindPlayerVehicle_560da0(int n, bool b);                 // 0x560da0
CPad* GetPad(int n);                                           // 0x550530
float* RwFrameGetLTM(void* f);                                 // 0x8251a0
CVector* Multiply3x3_VM(CVector* out, CVector* v, CMatrix* m); // 0x5b32c0
CVector* Multiply3x3_MV(CVector* out, CMatrix* m, CVector* v); // 0x5b3260
float Func_8547ea();                                           // 0x8547ea
float Func_854350();                                           // 0x854350 (cos, per unit_5b0b80.cpp)
float Func_854480();                                           // 0x854480 (sin, per unit_5b0b80.cpp)
int Func_853e0c();                                             // 0x853e0c

// wrap an angle a by whole turns to within half a turn of ref (the asm's two-sided test)
static float WrapAngleNear(float a, float ref) {
    if (a <= ref + c_8a1fa8) {
        if (a < ref - c_8a1fa8)
            a += c_8a1fb0;
    } else {
        a -= c_8a1fb0;
    }
    return a;
}

// 0x75bf90 draft: heading and speed (+0x94c, +0x950) of the vehicle, then its placement and velocity
// handed to Func_75b160. Player vehicle branch and other-entity branch; constants by address.
// Not matched yet: float ops and the order of the RNG calls are a first pass only.
// 0x75bf90
void CAutomobile::Func_75bf90(void* fire) {
    // ret 0x4: one stack argument, written before it is read (the original reuses the slot as a float scratch).
    // The draft below still reads it as its first-pass `dt`.
    char* self = (char*)this;
    float dt = *(float*)&fire;
    if (self != FindPlayerVehicle_560da0(-1, false)) {
        if ((self[0x36] & 0xf8) != 0x18 || dt == 0.0f)
            return;
        int ref = (*(int*)&this->m_matrix);
        float a = Func_8547ea();
        float b = ref == 0 ? this->m_placement.heading : Func_8547ea();
        a = WrapAngleNear(a, b) - b;
        a = WrapAngleNear(a, this->m_fDoomVerticalRotation);
        float d = a - this->m_fDoomVerticalRotation;
        float step = gTimeStep * c_8a1ef0;
        if (step <= fabsf(d))
            a = d <= 0.0f ? this->m_fDoomVerticalRotation - step : this->m_fDoomVerticalRotation + step;
        this->m_fDoomVerticalRotation = a;
        (*(float*)&this->pad_950[0]) = Func_854480() * c_8a4058 + c_8a1dd8;
    } else {
        unsigned idx = g_bfc4a1;
        float* fb = &g_bfc74c[idx * 0x8e];
        float fpi = c_8a1fa8;
        if (g_bfc5c8[idx * 0x11c] == 0x12) {
            CVector v = {fb[0], fb[1], fb[2]};
            CVector tmp;
            CVector* pr = Multiply3x3_VM(&tmp, &v, (CMatrix*)(size_t)(*(int*)&this->m_matrix));
            v = *pr;
            float cur = WrapAngleNear(Func_8547ea(), this->m_fDoomVerticalRotation);
            float f4 = cur - this->m_fDoomVerticalRotation;
            float f5 = c_8a1e28 * gTimeStep;
            float nv = cur;
            if (f4 <= f5) {
                if (f4 < gTimeStep * c_8a62b0)
                    nv = this->m_fDoomVerticalRotation - f5;
            } else {
                nv = f5 + this->m_fDoomVerticalRotation;
            }
            this->m_fDoomVerticalRotation = nv;
            float tgt = (this->m_modelIndex == 0x259 ? c_8be23c : c_8be230) + Func_8547ea();
            float df = tgt - (*(float*)&this->pad_950[0]);
            float f6 = c_8a2490 * gTimeStep;
            if (df <= f6) {
                if (gTimeStep * c_8ade08 <= df)
                    (*(float*)&this->pad_950[0]) = tgt;
                else
                    (*(float*)&this->pad_950[0]) = (*(float*)&this->pad_950[0]) - f6;
            } else {
                (*(float*)&this->pad_950[0]) = f6 + (*(float*)&this->pad_950[0]);
            }
        } else {
            float ts = gTimeStep;
            this->m_fDoomVerticalRotation = this->m_fDoomVerticalRotation -
                                            ts * c_8a1e28 * (float)GetPad(0)->Func_550610() * c_8a1db0;
            ts = gTimeStep;
            (*(float*)&this->pad_950[0]) = ts * c_8a2490 * (float)GetPad(0)->Func_5505d0() * c_8a1db0 +
                                           (*(float*)&this->pad_950[0]);
            fpi = c_8a1fa8;
        }
        float& s94 = this->m_fDoomVerticalRotation;
        if (c_8a1fb8 <= s94) {
            if (fpi < s94)
                s94 = s94 - c_8a1fb0;
        } else {
            s94 = s94 + c_8a1fb0;
        }
        float lo = c_8be22c, hi = c_8be228;
        if (this->m_modelIndex == 0x259) {
            lo = c_8be238;
            hi = c_8be234;
        }
        float& s95 = (*(float*)&this->pad_950[0]);
        if (lo <= s95) {
            if (hi < s95)
                s95 = hi;
        } else {
            s95 = lo;
        }
        if (GetPad(0)->Func_5509a0() == 0)
            return;
    }
    // LAB_0075c49f: the placement / velocity part, for both branches
    CVector pos;
    if ((*(int*)&this->m_aCarNodes[20]) == 0) {
        CVector a = {0.0f, c_8a2000, c_8ad738};
        CVector b = {0.0f, c_8a2000, c_8ad738};
        CVector* r = MulMatVec_75(&a, (void*)(size_t)(*(int*)&this->m_matrix), &b);
        pos = *r;
    } else {
        char* m = (char*)RwFrameGetLTM((void*)(size_t)(*(int*)&this->m_aCarNodes[20]));
        pos.x = *(float*)(m + 0x30);
        pos.y = *(float*)(m + 0x34);
        pos.z = *(float*)(m + 0x38);
    }
    float c1 = Func_854350();
    float s1 = Func_854480();
    float x0 = -s1 * c1;
    float c2 = Func_854350();
    float y0 = c2 * c1;
    float z0 = Func_854480();
    CVector dir = {x0, y0, z0};
    CVector rot;
    CVector* pr = Multiply3x3_MV(&rot, (CMatrix*)(size_t)(*(int*)&this->m_matrix), &dir);
    CVector r = *pr;
    if ((*(int*)&this->m_aCarNodes[20]) != 0) {
        float f = this->m_modelIndex == 0x259 ? (float)c_8a1f70 : (float)c_8a1f50;
        pos.x = r.x * f + pos.x;
        pos.y = pos.y + r.y * f;
        pos.z = pos.z + f * r.z;
        float* p = (*(int*)&this->m_matrix) == 0 ? (float*)(self + 4) : (float*)((*(int*)&this->m_matrix) + 0x30);
        CVector d0 = {pos.x - p[0], pos.y - p[1], pos.z - p[2]};
        CVector* n = this->GetSpeedAtPoint(&d0, d0); // 0x553ca0 (the result buffer is the point itself)
        pos.x = gTimeStep * n->x + pos.x;
        pos.y = gTimeStep * n->y + pos.y;
        pos.z = gTimeStep * n->z + pos.z;
    }
    float fr = this->m_modelIndex == 0x259 ? c_8be254 : c_8be250;
    float bx = this->m_moveSpeed[0];
    float by = this->m_moveSpeed[1];
    float bz = this->m_moveSpeed[2] * c_8a2248;
    r.x = bx + fr * r.x;
    r.y = by + r.y * fr;
    r.z = bz + fr * ((float)(Func_853e0c() & 0xf) * c_8a1fe8 + r.z);
    Func_75b160((int)(size_t)self, (const int*)&pos, (const int*)&r);
}

// 0x75c770 draft: one of the three 0xd0c498 records, particle step (same records as Func_75c8c0 above).
// Returns nothing; the record's active flag (+0) is cleared once no particle is alive.
// 0x75c770
void Func_75c770(char* rec, int frame) {
    if (*(unsigned*)(rec + 8) + 0x96 < (unsigned)g_c0fd74_75b) {
        short& k = *(short*)(rec + 4);
        k = (k + 1) & 31;
        rec[0x30c + k] = 0;
    }
    float ts = gTimeStep;
    for (int k = 0; k < 32; k++) {
        if (!rec[0x30c + k])
            continue;
        CVector* pos = (CVector*)(rec + 0xc + k * 12);
        CVector* vel = (CVector*)(rec + 0x18c + k * 12);
        vel->z = vel->z - ts * c_8a3618;
        float fy = vel->y * ts;
        float fz = ts * vel->z;
        pos->x = pos->x + ts * vel->x;
        pos->y = pos->y + fy;
        pos->z = pos->z + fz;
    }
    for (int k = 0; k < 32; k++)
        if (rec[0x30c + k])
            gFireManager.Func_549300(*(CVector*)(rec + 0xc + k * 12), c_8be24c, c_8be250);
    if (((frame + gFrameCounter_75c) & 3) == 0)
        ((CWaterJet_75c*)rec)->Func_75ba00();
    int k;
    for (k = 0; k < 32; k++)
        if (rec[0x30c + k])
            return;
    *(int*)rec = 0;
}
// the three 0xd0c498 records (0x3cc): audio service; when active (+0) their 32 particles (pos +0xc,
// velocity +0x18c, alive +0x30c; one more dies every 150 ms) fall and move, put out fires, and the
// record goes inactive once none is alive
// 0x75c8c0
void Func_75c8c0() {
    for (int i = 0; i < 3; i++) {
        char* r = gScriptSounds_d0c498[i];
        ((CSndTable_75b*)r)->m_audio.Service();
        if (*(int*)r == 0)
            continue;
        if ((unsigned)g_c0fd74_75b > *(unsigned*)(r + 8) + 150) {
            short& k = *(short*)(r + 4);
            k = (k + 1) % 32;
            r[0x30c + k] = 0;
        }
        float ts = gTimeStep;
        for (int k = 0; k < 32; k++) {
            if (!r[0x30c + k])
                continue;
            CVector* pos = (CVector*)(r + 0xc + k * 12);
            CVector* vel = (CVector*)(r + 0x18c + k * 12);
            vel->z = vel->z - ts * 0.004;
            float dx = vel->x * ts, dy = vel->y * ts, dz = vel->z * ts;
            pos->x = pos->x + dx;
            pos->y = pos->y + dy;
            pos->z = pos->z + dz;
        }
        for (int k = 0; k < 32; k++)
            if (r[0x30c + k])
                gFireManager.Func_549300(*(CVector*)(r + 0xc + k * 12), 2.0f, 0.5f);
        if (!((i + gFrameCounter_75c) & 3))
            ((CWaterJet_75c*)r)->Func_75ba00();
        short k;
        for (k = 0; k < 32; k++)
            if (r[0x30c + k])
                break;
        if (k == 32)
            *(int*)r = 0;
    }
}

// 0x75cad0
void Func_75cad0() {
    gInterp = 0.0f;
    g_d0d074 = 0.0f;
    g_d0d06c = 0;
    g_d0d044 = 0.0f;
    g_d0d084 = 0.0f;
    g_d0d070 = 0;
    gWeatherRegion = 0;
    gWeatherCycleIndex = 0;
    g_d0d068 = -1;
    g_d0d014 = 0;
    g_d0d000 = 0;
    gNumRainStreaks = 0;
    g_d0d00c = 0;
    g_d0d008 = 0;
    g_94d56c = 0;
}

// forces weather type t now (forced, old and new)
// 0x75cb40
void Func_75cb40(short a0) { g_d0d068 = a0; }

// 0x75cb50
void ForceWeatherNow(short t) {
    extern short g_d0d070_75c; // 0xd0d070
    extern short g_d0d06c_75c; // 0xd0d06c
    g_d0d068 = t;
    g_d0d070_75c = t;
    g_d0d06c_75c = t;
}

// 0x75cb70
void Func_75cb70() { g_d0d068 = -1; }

extern signed char gWeatherCycle0_94d570[0x40]; // 0x94d570 (region 0 and any other)
extern signed char gWeatherCycle1_94d5b0[0x40]; // 0x94d5b0
extern signed char gWeatherCycle2_94d5f0[0x40]; // 0x94d5f0
extern signed char gWeatherCycle3_94d630[0x40]; // 0x94d630
extern signed char gWeatherCycle4_94d670[0x40]; // 0x94d670
// the weather cycle of the current region (0xd0d064)
// 0x75cb80
signed char* Func_75cb80() {
    switch (gWeatherRegion) {
        case 0: return gWeatherCycle0_94d570;
        case 1: return gWeatherCycle1_94d5b0;
        case 2: return gWeatherCycle2_94d5f0;
        case 3: return gWeatherCycle3_94d630;
        case 4: return gWeatherCycle4_94d670;
    }
    return gWeatherCycle0_94d570;
}

// 0x75cbf0
// True if weather type `weather` is in the cycle window [index, index + a] (wrapping over 0x40 entries).
bool Func_75cbf0_4f5(int weather, int a) {
    if (a >= 0) {
        signed char* cycle = Func_75cb80();
        int i = 0;
        do {
            unsigned idx = (gWeatherCycleIndex + i) & 0x8000003f;
            if ((int)idx < 0) {
                idx = ((idx - 1) | 0xffffffc0) + 1;
            }
            if (cycle[idx] == weather) {
                return true;
            }
            i++;
        } while (i <= a);
    }
    return false;
}

// ---- Weather state update (0x75d000, 0x75dcf0, 0x75df20). Globals by address; placeholder names.
extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);          // runtime.c
extern unsigned gFrameCounter_75d;                                                                     // 0xc0fd40
extern unsigned gTimeMs_75d;                                                                           // 0xc0fd74
extern float gTimeStep;                                                                                // 0xc0fd50
extern char g_abaa48;                                                                                  // 0xabaa48
extern unsigned short gClockSeconds;                                                                   // 0xbfd4c4 (read as a byte below)
extern unsigned char gClockMinutes;                                                                    // 0xbfd4c6
extern unsigned char gClockHours;                                                                      // 0xbfd4c7
extern int gCurrArea_75d;                                                                              // 0xbffbe4
extern char g_bd6f3d;                                                                                  // 0xbd6f3d
extern char g_ce94eb;                                                                                  // 0xce94eb
extern CPlaceable gCamera_75d;                                                                         // 0xbfc448
extern short gOldWeather_d0d070;                                                                       // 0xd0d070
extern short gNewWeather_d0d06c;                                                                       // 0xd0d06c
extern short g_d0d068;                                                                                 // 0xd0d068
extern int gWeatherCycleIndex;                                                                         // 0xd0d060
extern float gInterp;                                                                                  // 0xd0d05c
extern unsigned char gLightningFlash;                                                                  // 0xd0d001
extern unsigned char gLightningBurst_d0d002;                                                           // 0xd0d002
extern unsigned gLightningStartTime_d0d010;                                                            // 0xd0d010
extern unsigned gLightningFlashLength;                                                                 // 0xd0d018 (int view)
extern unsigned gLightningStartFrame_d0d01c;                                                           // 0xd0d01c
extern unsigned gThunderTime_d0d014;                                                                   // 0xd0d014
extern float g_d0cffc, g_d0d020, g_d0d028, g_d0d02c, g_d0d030, g_d0d034, g_d0d038, g_d0d03c, g_d0d040; // see below
extern float g_d0d044, g_d0d048, g_d0d04c, g_d0d050, g_d0d054, g_d0d058, g_d0d074, gUnderWaterness, g_d0d084;
extern float g_d0d088, g_d0d0c8, g_d0d0fc, g_d0d100;
extern char g_d0d0f8;
extern int g_d0d078; // 0xd0d078
extern int g_94d56c; // 0x94d56c
extern float gWindX_d0d098, gWindY_d0d09c, gWindZ_d0d0a0;
extern float gWindPerType_94d510[];                // 0x94d510
extern float gWindTable_94d7b0[16];                // 0x94d7b0
extern float gWindScaleTable_94d770[16];           // 0x94d770
extern int gSandHourFrom_94d204;                   // 0x94d204
extern int gSandHourTo_94d208;                     // 0x94d208
extern float gSandIn_94d20c;                       // 0x94d20c
extern float gSandOut_94d210;                      // 0x94d210
extern unsigned gLastMinute_94d7f0;                // 0x94d7f0
extern int gHeat_c0f740;                           // 0xc0f740
extern int gTimeCycleIndex;                        // 0xc0d064
extern float gWindSpeeds_c0fc60[][3];              // 0xc0fc60
extern int gUnderWaterFlags_75d;                   // 0xd13774 (cull-zone attribute bits, word view)
extern unsigned g_d0d0f4;                          // 0xd0d0f4 (static guards)
extern CVector gStaticA_d0d0e8;                    // 0xd0d0e8
extern CVector gStaticB_d0d0dc;                    // 0xd0d0dc
extern CAEWeatherAudioEntity gWeatherAudio_94d6c8; // 0x94d6c8
CPad* GetPad(int n);                               // 0x550530
char* FindPlayerPed_75d(int n);                    // 0x560ee0
char* FindPlayerVehicle_560da0(int n, bool b);     // 0x560da0
extern CCam gCameraObj_75d;                        // 0xbfc448
struct CTask_75d {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int GetTaskType();
};
struct CTaskMgr_75d {
    CTask_75d* Func_6adb90(); // 0x6adb90
};
void SetWeatherRegion_75cc60(CVector* p);             // 0x75cc60
signed char* Func_75cb80();                           // 0x75cb80 the weather cycle of the current region
void Func_75ce50();                                   // 0x75ce50
float DistToLine(CVector* a, CVector* b, CVector* p); // 0x415cd0
__declspec(noinline) bool WheelEffectsInterior();     // 0x7608d0 (above)
__declspec(noinline) bool PlayerNoRain();             // 0x7608e0 (above)
static inline CVector* CamPos_75d() { return gCamera_75d.m_matrix ? &gCamera_75d.m_matrix->pos : (CVector*)&gCamera_75d.m_placement; }
extern short gWeatherRegion; // 0xd0d064
// the weather region of the camera's (or the given) x / y: 3, 4, 2, 1 or 0 (by the boxes below)
// 0x75cc60
void SetWeatherRegion_75cc60(CVector* p) {
    CVector* c = CamPos_75d();
    float x = c->x, y = c->y;
    if (p) {
        x = p->x;
        y = p->y;
    }
    if (x > 1000.0 && y > 910.0) {
        gWeatherRegion = 3;
        return;
    }
    if (x > -850.0 && x < 1000.0 && y > 1280.0f) {
        gWeatherRegion = 4;
        return;
    }
    if (x < -1430.0f && y > -580.0f && y < 1430.0f) {
        gWeatherRegion = 2;
        return;
    }
    if (x > 250.0 && x < 3000.0f && y > -3000.0f && y < -850.0) {
        gWeatherRegion = 1;
        return;
    }
    gWeatherRegion = 0;
}

struct CFxPrt_75d {
    void Set(float r, float g, float b, float a, float size, float f5, float life); // 0x4b2990
};
struct CFxSystem_75d {
    void AddParticle(CVector* p, CVector* vel, float t, void* prt, float f4, float f5, float f6, int f7); // 0x4b1a90
};
extern CFxSystem_75d* gFxSys; // 0xb12610
// 0x75ce50 draft: one fx particle at a point near the camera's weather-region target, drifting with the wind.
// The prt object is set up on the stack; which fx system (gFxSys) gets the particle is a guess (ecx not recovered).
// 0x75ce50
void Func_75ce50() {
    char prt[0x1c];
    ((CFxPrt_75d*)prt)->Set(c_8a403c, c_8a2318, c_8affd0, c_8a1f3c, 1.0f, 0.0f, c_8a23c4);
    float* pf = g_bfc45c == 0 ? g_bfc44c : (float*)(g_bfc45c + 0x30);
    float px = pf[0] + g_bfcdcc * c_8a17c8;
    float py = c_8a17c8 * g_bfcdd0 + pf[1];
    float pz = pf[2];
    CVector pos;
    pos.x = px + ((float)Func_853e0c() / c_8a1f20 * c_8a1bc8 - c_8a1d50);
    pos.y = py + ((float)Func_853e0c() / c_8a1f20 * c_8a1bc8 - c_8a1d50);
    pos.z = pz + ((float)Func_853e0c() / c_8a1f20 * c_8a2308 - c_8a1f70);
    float s = c_8a2458;
    CVector vel = {gWindX_d0d098 * s, gWindY_d0d09c * s, gWindZ_d0d0a0 * s};
    gFxSys->AddParticle(&pos, &vel, 0.0f, prt, c_8a1dc8, c_8a2550, c_8a1fc8, false);
}
float RandomFloat(float lo, float hi); // 0x41cc40
bool ProcessVerticalLine(CVector* p, float zStop, void* colPoint, char** hit, bool b, bool v, bool pd,
                         bool o, bool d, bool a9, int* a10); // 0x5807f0
extern float g_bfc598;                                       // 0xbfc598
extern float gCamFront_bfcdcc;                               // 0xbfcdcc
extern float gCamFrontY;                                     // 0xbfcdd0
extern float gWindScale_94d76c;                              // 0x94d76c
extern CFxSystem_75d* gFxSys;                                // 0xb12610
extern CFxSystem_75d* gFxRain_b125fc;                        // 0xb125fc
// rain splashes and lightning around the camera when it rains outdoors (state part; the particle
// part is not written yet)
// 0x75d000
void Func_75d000() {
    if (WheelEffectsInterior() || PlayerNoRain() || !(0.0f >= gUnderWaterness) || gCurrArea_75d != 0)
        return;
    if (FindPlayerPed_75d(-1) && FindPlayerPed_75d(-1)[0x2f])
        return;
    if (CamPos_75d()->z > 900.0)
        return;
    if (gCameraObj_75d.Func_517580()) {
        char* v = FindPlayerVehicle_560da0(-1, false);
        if (v && ((CVeh*)v)->Func_70c730())
            return;
    }
    if (g_d0d074 > 0.0f) {
        g_d0d078 = 1;
        g_94d56c = 800;
    } else if (g_d0d078) {
        if (g_94d56c > 0)
            g_94d56c--;
        else {
            g_d0d078 = 0;
            g_94d56c = 800;
        }
    }
    if (1.01f < g_d0d040 && !WheelEffectsInterior() && !PlayerNoRain() && !(0.0f < gUnderWaterness))
        Func_75ce50();
    if (!(g_d0d074 > 0.1) && g_d0d0c8 == 0.0f)
        return;
    float rain = g_d0d074;
    int n = (int)(rain * 5.0);
    float r = (float)(rain * 10.0);
    float radius = 40.0 > r ? 40.0f : r;
    int per = 15 - (int)(rain * -2.0);
    if (n > 0) {
        float half = (float)(radius * 0.5);
        float top = (float)(40.0 + 0.0);
        for (int i = n; i != 0; i--) {
            char prt[0x2c];
            ((CFxPrt_75d*)prt)->Set(1.0f, 1.0f, 1.0f, 0.25f, 0.02f, 0.0f, 0.03f);
            CVector vel;
            vel.x = vel.y = vel.z = 0.0f;
            float d = RandomFloat(0.0f, half);
            unsigned short rr = (unsigned short)rand();
            float a;
            if (rr & 1)
                a = (float)((rand() & 0xff) * 0.024531250819563866);
            else
                a = (float)(((rr & 0xff) - 0x80) * 0.0062500000931322575 + g_bfc598);
            float x = sinf(a) * d + CamPos_75d()->x;
            float y = cosf(a) * d + CamPos_75d()->y;
            CVector pt;
            pt.x = x + 0.0f;
            pt.y = 0.0f + y;
            pt.z = top;
            char cp[0x2c];
            char* hit;
            if (!ProcessVerticalLine(&pt, -40.0f, cp, &hit, true, false, false, false, true, false, 0))
                continue;
            float z = (float)(*(float*)(cp + 8) + 0.1);
            for (int k = per; k > 0; k--) {
                CVector p;
                p.x = x;
                p.y = y;
                p.z = z;
                float o = (float)(rand() / 32767.0);
                o = (float)(o * 30.0 - 15.0);
                p.x = o + p.x;
                o = (float)(rand() / 32767.0);
                o = (float)(o * 30.0 - 15.0);
                p.y = o + p.y;
                rand(); // sic: its result is not used
                gFxSys->AddParticle(&p, &vel, 0.0f, prt, -1.0f, 1.2f, 0.6f, 0);
            }
        }
    }
    float target = (float)(rain * 0.2);
    if (target > g_d0d0c8)
        g_d0d0c8 = (float)(g_d0d0c8 + 0.0024999999441206455);
    if (target < g_d0d0c8)
        g_d0d0c8 = (float)(g_d0d0c8 - 0.0024999999441206455);
    if (g_d0d0c8 < 0.0)
        g_d0d0c8 = 0.0f;
    float m = g_d0d0c8 * gWindScale_94d76c;
    g_d0d0c8 = 1.0f < m ? 1.0f : m;
    char prt[0x2c];
    ((CFxPrt_75d*)prt)->Set(0.9f, 0.9f, 1.0f, g_d0d0c8, 1.0f, 0.0f, 0.2f);
    CVector c = *CamPos_75d();
    CVector p;
    p.x = (float)(gCamFront_bfcdcc * 10.0 + c.x);
    p.y = (float)(gCamFrontY * 10.0) + c.y;
    p.z = c.z;
    p.x = RandomFloat(-20.0f, 20.0f) + p.x;
    p.y = RandomFloat(-20.0f, 20.0f) + p.y;
    p.z = RandomFloat(-2.0f, 5.0f) + p.z;
    CVector vel;
    vel.x = (float)(gWindX_d0d098 * 15.0);
    vel.y = (float)(gWindY_d0d09c * 15.0);
    vel.z = (float)(gWindZ_d0d0a0 * 15.0);
    gFxRain_b125fc->AddParticle(&p, &vel, 0.0f, prt, -1.0f, 1.2f, 0.6f, 0);
}

extern char gCodePause;                // 0xc0fd39
extern int g_c0d060;                   // 0xc0d060
extern int gNumRainStreaks;            // 0xd0d004
extern int* gStreakX_d0d0d8;           // 0xd0d0d8
extern int* gStreakY_d0d0d4;           // 0xd0d0d4
extern int* gStreakZ_d0d0d0;           // 0xd0d0d0
extern unsigned char* gStreakA_d0d0cc; // 0xd0d0cc
extern float g_bfcdd4;                 // 0xbfcdd4
void* operator_new(unsigned n);        // 0x852ef2 (allocation)
int RandomRange(int lo, int hi);       // 0x407320
static inline float Rnd_75d() { return (float)(rand() / 32767.0); }
// up to 32 rain streaks (integer positions near the camera, respawned when faded, too far or below 0)
// drawn as lines blown by the wind, while it rains outdoors below 900
// 0x75d610
void RenderRainStreaks() {
    if (gCodePause)
        return;
    double k = (64.0 - g_c0d060) * 0.015625;
    int target = (int)(k * (int)(g_d0d074 * 110.0));
    int n = gNumRainStreaks;
    if (n < target)
        n++;
    else if (n > target)
        n--;
    n = n < 0 ? 0 : n;
    gNumRainStreaks = n;
    if (n == 0 || WheelEffectsInterior() || PlayerNoRain() || 0.0f < gUnderWaterness || gCurrArea_75d != 0)
        return;
    if (CamPos_75d()->z > 900.0)
        return;
    gNumTempIndices = 0;
    gNumTempVerts = 0;
    if (!gStreakX_d0d0d8) {
        gStreakY_d0d0d4 = (int*)operator_new(0x80);
        gStreakX_d0d0d8 = (int*)operator_new(0x80);
        gStreakZ_d0d0d0 = (int*)operator_new(0x80);
        gStreakA_d0d0cc = (unsigned char*)operator_new(0x20);
        for (int i = 0; i < 32; i++) {
            gStreakY_d0d0d4[i] = 0;
            gStreakX_d0d0d8[i] = 0;
            gStreakZ_d0d0d0[i] = 0;
            gStreakA_d0d0cc[i] = (unsigned char)(int)(gNumRainStreaks * 0.6000000238418579);
        }
    }
    for (int i = 0; i < 32; i++) {
        CVector* c = CamPos_75d();
        CVector d;
        d.x = (float)gStreakX_d0d0d8[i] - c->x;
        d.y = (float)gStreakY_d0d0d4[i] - c->y;
        float zf = (float)gStreakZ_d0d0d0[i];
        d.z = zf - c->z;
        if (gStreakA_d0d0cc[i] == 0 || !(0.0f < zf) || d.Magnitude() > 8.0f) {
            c = CamPos_75d();
            float r = Rnd_75d();
            r = (float)(r * 5.0 - 2.5);
            gStreakX_d0d0d8[i] = (int)(gCamFront_bfcdcc * 6.0 + c->x + r);
            c = CamPos_75d();
            r = Rnd_75d();
            double b = gCamFrontY * 6.0 + c->y;
            r = (float)(r * 5.0 - 2.5);
            gStreakY_d0d0d4[i] = (int)(b + r);
            c = CamPos_75d();
            r = Rnd_75d();
            b = g_bfcdd4 * 6.0 + c->z;
            r = (float)(r * 5.0 - 2.5);
            gStreakZ_d0d0d0[i] = (int)(b + r);
            gStreakA_d0d0cc[i] = (unsigned char)(int)(gNumRainStreaks * 0.6000000238418579);
        }
        float f = (i & 1) ? (float)(g_d0d040 * 0.10000000149011612) : (float)(g_d0d074 * 0.10000000149011612 * g_d0d040);
        float bx = (float)gStreakX_d0d0d8[i] - gWindX_d0d098 * f;
        float by = (float)gStreakY_d0d0d4[i] - gWindY_d0d09c * f;
        float bz = (float)gStreakZ_d0d0d0[i] - f * gWindZ_d0d0a0;
        float r0 = Rnd_75d();
        gTempIndices[gNumTempIndices] = (unsigned short)gNumTempVerts;
        gTempIndices[gNumTempIndices + 1] = (unsigned short)(gNumTempVerts + 1);
        float jx = (float)(Rnd_75d() * 0.4000000059604645 - 0.20000000298023224);
        float jy = (float)(Rnd_75d() * 0.4000000059604645 - 0.20000000298023224);
        float jz = (float)(Rnd_75d() * 0.20000000298023224 - 0.10000000149011612);
        CIm3DVertex_759* v = &gTempVerts[gNumTempVerts];
        v[0].color = gStreakA_d0d0cc[i] << 24 | 0xd2d2e6;
        v[0].pos.x = (float)gStreakX_d0d0d8[i] + jx;
        v[0].pos.y = (float)gStreakY_d0d0d4[i] + jy;
        v[0].pos.z = (float)gStreakZ_d0d0d0[i] + jz;
        v[1].color = gStreakA_d0d0cc[i] << 23 | 0xd2d2e6;
        gNumTempIndices += 2;
        gNumTempVerts += 2;
        v[1].pos.x = jx + bx;
        v[1].pos.y = jy + by;
        float t = (float)(r0 * 0.3999999985098839 + 0.10000000149011612);
        v[1].pos.z = t + bz + jz;
        float drop = (float)(Rnd_75d() * 0.09000000171363354 + 0.009999999776482582);
        gStreakZ_d0d0d0[i] = (int)((float)gStreakZ_d0d0d0[i] - drop);
        int a = RandomRange(2, 5);
        if (gStreakA_d0d0cc[i] > a)
            gStreakA_d0d0cc[i] -= (unsigned char)a;
        else
            gStreakA_d0d0cc[i] = 0;
    }
    if (gNumTempIndices) {
        typedef void (*RS)(int, int);
        ((*(RS*)&gRwEngineInstance->dOpenDevice.fpRenderStateSet))(8, 0);
        ((*(RS*)&gRwEngineInstance->dOpenDevice.fpRenderStateSet))(6, 1);
        ((*(RS*)&gRwEngineInstance->dOpenDevice.fpRenderStateSet))(0xe, 0);
        ((*(RS*)&gRwEngineInstance->dOpenDevice.fpRenderStateSet))(0x10, 1);
        ((*(RS*)&gRwEngineInstance->dOpenDevice.fpRenderStateSet))(10, 5);
        ((*(RS*)&gRwEngineInstance->dOpenDevice.fpRenderStateSet))(0xb, 6);
        ((*(RS*)&gRwEngineInstance->dOpenDevice.fpRenderStateSet))(0xc, 1);
        ((*(RS*)&gRwEngineInstance->dOpenDevice.fpRenderStateSet))(1, 0);
        if (RwIm3DTransform(gTempVerts, gNumTempVerts, 0, 8)) {
            RwIm3DRenderIndexedPrimitive(1, gTempIndices, gNumTempIndices);
            RwIm3DEnd();
        }
        ((*(RS*)&gRwEngineInstance->dOpenDevice.fpRenderStateSet))(8, 1);
        ((*(RS*)&gRwEngineInstance->dOpenDevice.fpRenderStateSet))(6, 1);
        ((*(RS*)&gRwEngineInstance->dOpenDevice.fpRenderStateSet))(10, 5);
        ((*(RS*)&gRwEngineInstance->dOpenDevice.fpRenderStateSet))(0xb, 6);
        ((*(RS*)&gRwEngineInstance->dOpenDevice.fpRenderStateSet))(0xe, 0);
        ((*(RS*)&gRwEngineInstance->dOpenDevice.fpRenderStateSet))(0xc, 0);
    }
    gNumTempIndices = 0;
    gNumTempVerts = 0;
}

// fades +0xd0d084 towards how close the camera looks at one of two points (cull-zone bit 13 only)
// 0x75dcf0
void Func_75dcf0() {
    float target = 0.0f;
    if (gUnderWaterFlags_75d & 0x2000) {
        target = 1.0f;
        float d = 100.0f;
        CVector pos = *CamPos_75d();
        pos.z = 0.0f;
        CVector fwd;
        gCameraObj_75d.GetForward(&fwd);
        fwd.z = 0.0f;
        fwd.Normalise();
        CVector ahead;
        ahead.x = fwd.x * 100.0;
        ahead.y = fwd.y * 100.0;
        ahead.z = fwd.z * 100.0;
        ahead.x = pos.x + ahead.x;
        ahead.y = pos.y + ahead.y;
        ahead.z = ahead.z + pos.z;
        if (!(g_d0d0f4 & 1)) {
            g_d0d0f4 |= 1;
            gStaticA_d0d0e8.x = 85.0f;
            gStaticA_d0d0e8.y = -1020.0f;
            gStaticA_d0d0e8.z = 0.0f;
        }
        if (!(g_d0d0f4 & 2)) {
            g_d0d0f4 |= 2;
            gStaticB_d0d0dc.x = 1683.0f;
            gStaticB_d0d0dc.y = -1956.0f;
            gStaticB_d0d0dc.z = 0.0f;
        }
        float d1 = DistToLine(&pos, &ahead, &gStaticA_d0d0e8);
        if (!(d1 > 100.0))
            d = d1;
        float d2 = DistToLine(&pos, &ahead, &gStaticB_d0d0dc);
        if (!(d2 > d))
            d = d2;
        float f = d / 100.0;
        if (!(f > 1.0))
            target = f;
    }
    float diff = target - g_d0d084;
    float step = gTimeStep * 0.01;
    if (step > fabsf(diff))
        g_d0d084 = target;
    else if (0.0f < diff)
        g_d0d084 += step;
    else
        g_d0d084 -= step;
}

static inline bool IsType_75d(short t, int a, int b) { return t == a || t == b; }
// rain types: 1 3 14 5 10 18 0 2 13 6 11 17 (the "sunny"/"clear" family of the draft's lists)
static inline bool IsSunnyish_75d(short t) {
    return t == 1 || t == 3 || t == 14 || t == 5 || t == 10 || t == 18 || t == 0 || t == 2 || t == 13 || t == 6 ||
           t == 11 || t == 17;
}
static inline bool IsGroup0_75d(short t) { return t == 0 || t == 2 || t == 13 || t == 6 || t == 11 || t == 17; }
static inline bool IsGroup1_75d(short t) { return t == 1 || t == 3 || t == 14 || t == 5 || t == 10 || t == 18; }
static inline float MoveTowards_75d(float cur, float target, float step) {
    float diff = target - cur;
    if (step > fabsf(diff))
        return target;
    if (0.0f < diff)
        return cur + step;
    return cur - step;
}

// per-frame weather: hour change picks the next type, lightning, rain / fog / cloud / sandstorm /
// wind / sunniness blends, then rain effects, 0x75dcf0 and the weather audio
// 0x75df20
void UpdateWeather_75df20() {
    if (!(gFrameCounter_75d & 0xf))
        SetWeatherRegion_75cc60(0);
    if (g_abaa48 != 1) {
        float interp = (float)((gClockMinutes + (unsigned char)gClockSeconds / 60.0) / 60.0);
        if (gInterp > interp) {
            SetWeatherRegion_75cc60(0);
            gOldWeather_d0d070 = gNewWeather_d0d06c;
            if (g_d0d068 < 0) {
                if (CamPos_75d()->z < 950.0) {
                    gWeatherCycleIndex = (gWeatherCycleIndex + 1) % 64;
                    gNewWeather_d0d06c = Func_75cb80()[gWeatherCycleIndex];
                }
            } else
                gNewWeather_d0d06c = g_d0d068;
        }
        gInterp = interp;
    }
    short oldT = gOldWeather_d0d070, newT = gNewWeather_d0d06c;
    float interp = gInterp;

    // lightning
    if (IsType_75d(newT, 16, 8) && IsType_75d(oldT, 16, 8) && !WheelEffectsInterior() && !PlayerNoRain() && !(0.0f < gUnderWaterness) &&
        gCurrArea_75d == 0) {
        if (gLightningBurst_d0d002) {
            if ((rand() & 0xff) < 24) {
                unsigned n = gFrameCounter_75d - gLightningStartFrame_d0d01c;
                gLightningBurst_d0d002 = 0;
                unsigned len = 20;
                if (n <= 20)
                    len = n;
                gLightningFlashLength = len;
                gThunderTime_d0d014 = (20 - len) * 150 + gTimeMs_75d;
                gLightningFlash = 0;
            } else if (gTimeMs_75d - gLightningStartTime_d0d010 > 50) {
                unsigned char old = gLightningFlash;
                gLightningFlash = rand() & 1;
                if (old != gLightningFlash)
                    gLightningStartTime_d0d010 = gTimeMs_75d;
            }
        } else if ((rand() & 0xffff) < 200) {
            gLightningBurst_d0d002 = 1;
            gLightningStartFrame_d0d01c = gFrameCounter_75d;
            gLightningFlash = 1;
            gLightningStartTime_d0d010 = gTimeMs_75d;
        } else
            gLightningFlash = 0;
    } else {
        gLightningFlash = 0;
        gLightningBurst_d0d002 = 0;
    }
    if (gThunderTime_d0d014 && gTimeMs_75d > gThunderTime_d0d014) {
        gWeatherAudio_94d6c8.Func_511fc0(0x8d);
        GetPad(0)->StartShake(gLightningFlashLength * 40 + 100, (unsigned char)((gLightningFlashLength + 40) * 2), 0);
        gThunderTime_d0d014 = 0;
    }

    // rain (8, 16) and the 0x13 type, moved towards with a frame-rate step
    if (IsType_75d(oldT, 16, 8))
        g_d0d058 = IsType_75d(newT, 16, 8) ? 1.0f : 1.0f - interp;
    else
        g_d0d058 = IsType_75d(newT, 16, 8) ? interp : 0.0f;
    float t = 0.0f;
    if (IsType_75d(newT, 16, 8))
        t = interp;
    if (IsType_75d(oldT, 16, 8))
        t = 1.0f - interp + t;
    float wobble = (float)((gTimeMs_75d >> 13 & 3) * 0.1 + 0.7);
    t = t * wobble;
    float step = (float)(gTimeStep * 0.005);
    g_d0d074 = MoveTowards_75d(g_d0d074, t, step);
    t = 0.0f;
    if (newT == 0x13)
        t = interp;
    if (oldT == 0x13)
        t = 1.0f - interp + t;
    t = t * wobble;
    g_d0d044 = MoveTowards_75d(g_d0d044, t, step);

    g_d0d054 = IsSunnyish_75d(oldT) ? 0.0f : 1.0f - interp;
    if (!IsSunnyish_75d(newT))
        g_d0d054 += interp;
    g_d0d050 = IsType_75d(oldT, 9, 0x13) ? 1.0f - interp : 0.0f;
    if (IsType_75d(newT, 9, 0x13))
        g_d0d050 += interp;
    g_d0d04c = oldT == 9 ? 1.0f - interp : 0.0f;
    if (newT == 9)
        g_d0d04c += interp;
    g_d0d048 = IsGroup0_75d(oldT) ? 1.0f - interp : 0.0f;
    if (IsGroup0_75d(newT))
        g_d0d048 += interp;
    if ((oldT == 4 || oldT == 15 || oldT == 12 || oldT == 7) && IsGroup1_75d(newT) && interp < 0.5f &&
        (unsigned char)(gClockHours - 7) <= 13) {
        float a = interp - 0.25;
        if (a < 0.0f)
            a = -a;
        g_d0d034 = 1.0f - a * 4.0;
    } else
        g_d0d034 = 0.0f;
    g_d0d030 = IsSunnyish_75d(oldT) ? 1.0f - interp : 0.0f;
    if (IsSunnyish_75d(newT))
        g_d0d030 += interp;
    if (0.0f < g_d0d030) {
        float w = gWindSpeeds_c0fc60[gTimeCycleIndex][0];
        float f = w * 7.0;
        if (1.0 < w * 7.0)
            f = 1.0f;
        g_d0d030 = f * g_d0d030;
        float c = g_d0d030 < 0.0f ? 0.0f : g_d0d030;
        if (c > 1.0f)
            g_d0d030 = 1.0f;
        else if (g_d0d030 < 0.0f)
            g_d0d030 = 0.0f;
        if (!g_ce94eb)
            g_d0d030 = g_d0d030 * (1.0f - (rand() & 0x1f) * 0.007);
    }

    // sandstorm (types 18 17 11 0) fading in during the configured hours
    if (oldT == 0x12 || oldT == 0x11 || oldT == 0xb || oldT == 0)
        g_d0d02c = 1.0f - interp;
    else
        g_d0d02c = 0.0f;
    if (newT == 0x12 || newT == 0x11 || newT == 0xb || newT == 0)
        g_d0d02c += interp;
    if (0.0f < g_d0d02c) {
        unsigned minute = gClockMinutes;
        int hour = gClockHours;
        bool minuteChanged = minute != gLastMinute_94d7f0;
        g_d0d028 = 0.0f;
        float amount = gSandIn_94d20c;
        bool fadeIn = hour >= gSandHourFrom_94d204 && hour < gSandHourTo_94d208;
        bool out = hour >= gSandHourTo_94d208;
        if (gCurrArea_75d == 0) {
            g_d0d028 = 0.0f;
            char* ped = FindPlayerPed_75d(-1);
            if (ped[0x2f] || WheelEffectsInterior() || PlayerNoRain()) {
                amount = gSandOut_94d210;
                out = true;
            } else {
                if (fadeIn) {
                    if (minuteChanged)
                        g_d0d100 += gSandIn_94d20c;
                    if (1.0f < g_d0d100)
                        g_d0d100 = 1.0f;
                    g_d0d028 = g_d0d100;
                }
            }
        } else {
            amount = gSandOut_94d210;
            out = true;
        }
        if (out) {
            if (minuteChanged)
                g_d0d100 -= amount;
            if (g_d0d100 < 0.0f)
                g_d0d100 = 0.0f;
            g_d0d028 = g_d0d100;
        }
        g_d0d028 = g_d0d028 * g_d0d02c;
        gLastMinute_94d7f0 = minute;
    }

    // heat haze from 0xc0f740 (percent), latched above 94 until it falls to 0
    g_d0d088 = 0.0f;
    float heat = gHeat_c0f740 / 100.0;
    if (gHeat_c0f740 == 0 || gHeat_c0f740 < 0x5f) {
        if (gHeat_c0f740 == 0)
            g_d0d0fc = 0.0f;
        if (!g_d0d0f8) {
            if (g_d0d0fc < heat)
                g_d0d0fc = heat;
            goto heatDone;
        }
    } else
        g_d0d0f8 = 1;
    if (heat < g_d0d0fc)
        g_d0d0fc = heat;
    if (g_d0d0fc <= 0.0f)
        g_d0d0f8 = 0;
heatDone:
    {
        float h = g_d0d0fc * 1.4;
        if (0.0f <= h) {
            g_d0d088 = h;
            if (1.0f < h)
                g_d0d088 = 1.0f;
        }
    }

    // wind
    g_d0d040 = (1.0f - interp) * gWindPerType_94d510[oldT] + gWindPerType_94d510[newT] * interp;
    g_d0d03c = g_d0d040;
    if (1.0f < g_d0d040)
        g_d0d03c = 1.0f;
    unsigned time = gTimeMs_75d;
    gWindX_d0d098 = (float)(g_d0d03c * 0.7);
    gWindY_d0d09c = gWindX_d0d098;
    {
        unsigned i = time >> 10 & 0xf;
        float x = (float)((time & 0x3ff) * 0.0009765625);
        x = (float)(x * 3.1415927410125732);
        float c = cosf(x);
        float f = (float)(0.5 - c * 0.5);
        float g = 1.0f - f;
        float s = (float)(g_d0d03c * 0.4);
        gWindX_d0d098 = (gWindTable_94d7b0[i] * g + gWindTable_94d7b0[(i + 1) & 0xf] * f) * s + gWindX_d0d098;
        gWindY_d0d09c = gWindY_d0d09c + (gWindTable_94d7b0[(i + 3) & 0xf] * g + gWindTable_94d7b0[(i + 4) & 0xf] * f) * s;
        gWindZ_d0d0a0 = (float)(0.2 * g_d0d03c * (gWindTable_94d7b0[(i + 7) & 0xf] * f + gWindTable_94d7b0[(i + 6) & 0xf] * g) + 0.0);
        float strong = (float)(0.4 * (g_d0d03c - 0.5));
        if (0.0f < strong) {
            unsigned j = time >> 8 & 0xf;
            float a = (float)((time & 0xff) * 0.00390625);
            float b = 1.0f - a;
            gWindX_d0d098 = (gWindTable_94d7b0[j] * b + gWindTable_94d7b0[(j + 1) & 0xf] * a) * strong + gWindX_d0d098;
            gWindY_d0d09c = (gWindTable_94d7b0[(j + 3) & 0xf] * b + gWindTable_94d7b0[(j + 4) & 0xf] * a) * strong + gWindY_d0d09c;
            gWindZ_d0d0a0 = (b * gWindTable_94d7b0[(j + 6) & 0xf] + gWindTable_94d7b0[(j + 7) & 0xf] * a) * strong + gWindZ_d0d0a0;
        }
        unsigned k = time >> 11 & 0xf;
        float y = (float)((time & 0x7ff) * 0.00048828125);
        y = (float)(y * 3.1415927410125732);
        float c2 = cosf(y);
        float f2 = (float)(0.5 - c2 * 0.5);
        float m = (1.0f - f2) * gWindScaleTable_94d770[k] + gWindScaleTable_94d770[(k + 1) & 0xf] * f2;
        gWindX_d0d098 = m * gWindX_d0d098;
        gWindY_d0d09c = m * gWindY_d0d09c;
        gWindZ_d0d0a0 = m * gWindZ_d0d0a0;
    }
    g_d0d038 = (float)(g_d0d03c + 0.3);
    if (1.0f < g_d0d038)
        g_d0d038 = 1.0f;
    {
        float lim = 1.0f - gUnderWaterness;
        if (g_d0d074 < lim)
            lim = g_d0d074;
        g_d0d074 = lim;
    }

    // darkness by the hour (dusk 20:00-21:00, dawn 6:00-7:00)
    unsigned char hr = gClockHours;
    if (hr <= 20 && hr > 19)
        g_d0cffc = (float)(gClockMinutes / 60.0);
    else if (hr <= 20 && hr > 6)
        g_d0cffc = 0.0f;
    else if (hr <= 20 && hr > 5)
        g_d0cffc = (float)(1.0 - gClockMinutes / 60.0);
    else
        g_d0cffc = 1.0f;
    {
        float m = g_d0d074;
        if (g_d0d074 < g_d0d050)
            m = g_d0d050;
        if (!(m <= 1.0f))
            g_d0d020 = 1.0f;
        else
            g_d0d020 = g_d0d074 < g_d0d050 ? g_d0d050 : g_d0d074;
    }
    if (!(g_d0d058 < g_d0cffc))
        g_d0cffc = g_d0d058;
    if (!(g_d0d050 < g_d0cffc))
        g_d0cffc = g_d0d050;
    if (!(g_d0d074 < g_d0cffc))
        g_d0cffc = g_d0d074;

    Func_75d000();
    bool sheltered = false;
    if (((CTaskMgr_75d*)(*(char**)(FindPlayerPed_75d(-1) + 0x47c) + 4))->Func_6adb90() &&
        ((CTaskMgr_75d*)(*(char**)(FindPlayerPed_75d(-1) + 0x47c) + 4))->Func_6adb90()->GetTaskType() == 0xfe)
        sheltered = true;
    if (IsSunnyish_75d(gNewWeather_d0d06c) && gCurrArea_75d == 0 && g_bd6f3d == 0 && !(gFrameCounter_75d & 7) && sheltered)
        FindPlayerPed_75d(-1); // sic: result unused
    Func_75dcf0();
    gWeatherAudio_94d6c8.Func_510a00();
}

struct CWindSource_75e {
    float x, y, z;
    int type;
    float strength;
}; // 0x14
extern CWindSource_75e gWindSources_d0d110[]; // 0xd0d110
extern int g_d0d108;                          // 0xd0d108
// the push of the type-1 wind sources (within 40 vertically of z + 15, 50 around; fading from 20)
// added to *dx / *dy with a little noise; false when none applies
// 0x75efd0
bool Func_75efd0(CVector pos, float* dx, float* dy) {
    float oy = 0.0f;
    bool found = false;
    float ox = 0.0f;
    for (int i = 0; i < g_d0d108; i++) {
        CWindSource_75e* w = &gWindSources_d0d110[i];
        if (w->type != 1)
            continue;
        float v = (float)(15.0 + pos.z - w->z);
        if (0.0f > v)
            v = -v;
        float h = v;
        if (!(h < 40.0f))
            continue;
        float f1 = (float)(1.0 - h / 40.0);
        float ddx = pos.x - w->x;
        float ddy = pos.y - w->y;
        float ddz = pos.z - w->z;
        float dist = sqrtf(ddx * ddx + ddy * ddy + ddz * ddz);
        if (!(dist < 50.0))
            continue;
        float fall = 20.0f > dist ? 1.0f : (float)(1.0 - (dist - 20.0) / 30.0);
        found = true;
        float sv = w->strength * fall;
        float k = (float)(f1 * 0.2 * sv);
        ox = k * ddx / dist;
        oy = k * ddy / dist;
    }
    if (!found)
        return false;
    float r = (float)(((rand() & 0x1f) - 0x10) * 0.0005000000237487257 + 1.0);
    *dx = r * ox + *dx;
    *dy = r * oy + *dy;
    return true;
}

// ---- 0x75f180: every grid cell covered by the convex hull of n points (x, y pairs), row by row,
// passed to cb(x, y); cells queued in 0xd0d250/0xd0d260 that the scan did not reach are passed at
// the end. Gift-wrapping hull (at most 5 points), then a scan between the left and right edges.
float GetATanOfXY(float x, float y); // 0x54cbd0
extern int gExtraCellsY_d0d250[4];   // 0xd0d250
extern int gExtraCellsX_d0d260[4];   // 0xd0d260
extern int gNumExtraCells_d0d270;    // 0xd0d270
static inline int Fl_75f(float v) { return (int)floorf(v); }
// 0x75f180
void ScanPolygon(float* pts, int n, void (*cb)(int, int)) {
    char used[5];
    *(int*)used = 0;
    used[4] = 0;
    // drop duplicate points
    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
            if (pts[j * 2] == pts[i * 2] && pts[j * 2 + 1] == pts[i * 2 + 1]) {
                for (int k = j; k < n - 1; k++) {
                    pts[k * 2] = pts[k * 2 + 2];
                    pts[k * 2 + 1] = pts[k * 2 + 3];
                }
                n--;
                j--;
            }
    // hull, starting at the lowest y
    int cur = 0;
    float minY = pts[1];
    for (int i = 1; i < n; i++)
        if (minY > pts[i * 2 + 1]) {
            minY = pts[i * 2 + 1];
            cur = i;
        }
    float h[10];
    h[0] = pts[cur * 2];
    h[1] = pts[cur * 2 + 1];
    int nh = 1;
    used[cur] = 1;
    float ang = 0.0f;
    int best = 0;
    for (;;) {
        float bestA = 99999.9f;
        for (int i = 0; i < n; i++) {
            if (i == cur)
                continue;
            float a = GetATanOfXY(pts[i * 2] - pts[cur * 2], pts[i * 2 + 1] - pts[cur * 2 + 1]) - ang;
            while (a < 0.0f)
                a = (float)(a + 6.2831854820251465);
            while (a >= 6.2831854820251465) // a NaN leaves the loop (the original's test)
                a = (float)(a - 6.2831854820251465);
            if (bestA > a) {
                bestA = a;
                best = i;
            }
        }
        if (used[best])
            break;
        h[nh * 2] = pts[best * 2];
        h[nh * 2 + 1] = pts[best * 2 + 1];
        nh++;
        used[best] = 1;
        cur = best;
        ang = bestA + ang;
    }
    if (nh < 3)
        return;
    // y range
    int lo = 0;
    float yMin = h[1], yMax = h[1];
    for (int i = 1; i < nh; i++) {
        if (yMin > h[i * 2 + 1]) {
            yMin = h[i * 2 + 1];
            lo = i;
        } else if (yMax < h[i * 2 + 1])
            yMax = h[i * 2 + 1];
    }
    int y = Fl_75f(yMin);
    int yEnd = Fl_75f(yMax);
    int xMin = 9999, xMax = -9999;
    // left edge (walking backwards) and right edge (forwards) from the lowest point
    int lc, lp = lo, k = 0;
    do {
        k++;
        lc = lp;
        lp = lc - 1;
        if (lp < 0)
            lp = nh - 1;
        if ((float)xMin > h[lc * 2])
            xMin = Fl_75f(h[lc * 2]);
    } while (Fl_75f(h[lc * 2 + 1]) == Fl_75f(h[lp * 2 + 1]) && k < nh);
    int rc, rn = lo;
    k = 0;
    do {
        k++;
        rc = rn;
        rn = rc + 1;
        if (rn == nh)
            rn = 0;
        if ((float)xMax < h[rc * 2])
            xMax = Fl_75f(h[rc * 2]);
    } while (Fl_75f(h[rc * 2 + 1]) == Fl_75f(h[rn * 2 + 1]) && k < nh);
    float dR = (h[rn * 2] - h[rc * 2]) / (h[rn * 2 + 1] - h[rc * 2 + 1]);
    float t = ceilf(h[rc * 2 + 1]) - h[rc * 2 + 1];
    float xR = t * dR + h[rc * 2];
    float dL = (h[lp * 2] - h[lc * 2]) / (h[lp * 2 + 1] - h[lc * 2 + 1]);
    t = ceilf(h[lc * 2 + 1]) - h[lc * 2 + 1];
    float xL = t * dL + h[lc * 2];
    if (y != yEnd) {
        if (0.0f > dL && xMin > Fl_75f(xL))
            xMin = Fl_75f(xL);
        if (0.0f <= dR && xMax < Fl_75f(xR))
            xMax = Fl_75f(xR);
    }
    for (; y <= yEnd;) {
        for (int x = xMin; x <= xMax; x++) {
            cb(x, y);
            for (int i = 0; i < gNumExtraCells_d0d270; i++)
                if (x == gExtraCellsX_d0d260[i] && y == gExtraCellsY_d0d250[i]) {
                    int last = gNumExtraCells_d0d270 - 1;
                    if (i < last) {
                        memmove(&gExtraCellsY_d0d250[i], &gExtraCellsY_d0d250[i + 1], (last - i) * 4);
                        memmove(&gExtraCellsX_d0d260[i], &gExtraCellsX_d0d260[i + 1], (last - i) * 4);
                    }
                    gNumExtraCells_d0d270--;
                    i = 4; // sic: ends the search
                }
        }
        y++;
        xR = dR + xR;
        xL = dL + xL;
        // left edge
        if (y == Fl_75f(h[lp * 2 + 1])) {
            if (y == yEnd) {
                if (!(dL < 0.0f))
                    xMin = Fl_75f(xL - dL);
                else {
                    do {
                        xMin = Fl_75f(h[lp * 2]);
                        if (--lp < 0)
                            lp = nh - 1;
                    } while (xMin > Fl_75f(h[lp * 2]));
                }
            } else {
                int m = dL < 0.0f ? Fl_75f(h[lp * 2]) : Fl_75f(xL - dL);
                int v;
                do {
                    lc = lp;
                    lp = lc - 1;
                    if (lp < 0)
                        lp = nh - 1;
                    xL = h[lc * 2];
                    if (m > Fl_75f(xL))
                        m = Fl_75f(xL);
                    v = Fl_75f(h[lp * 2 + 1]);
                } while (y == v);
                xMin = m;
                dL = (h[lp * 2] - h[lc * 2]) / (h[lp * 2 + 1] - h[lc * 2 + 1]);
                t = ceilf(h[lc * 2 + 1]) - h[lc * 2 + 1];
                xL = t * dL + xL;
                if (0.0f > dL && m > Fl_75f(xL))
                    xMin = Fl_75f(xL);
            }
        } else
            xMin = dL < 0.0f ? Fl_75f(xL) : Fl_75f(xL - dL);
        // right edge
        if (y == Fl_75f(h[rn * 2 + 1])) {
            if (y == yEnd) {
                if (dR < 0.0f)
                    xMax = Fl_75f(xR - dR);
                else {
                    do {
                        xMax = Fl_75f(h[rn * 2]);
                        if (++rn == nh)
                            rn = 0;
                    } while (xMax < Fl_75f(h[rn * 2]));
                }
            } else {
                int m = dR < 0.0f ? Fl_75f(xR - dR) : Fl_75f(h[rn * 2]);
                int v;
                do {
                    rc = rn;
                    rn = rc + 1;
                    if (rn == nh)
                        rn = 0;
                    xR = h[rc * 2];
                    if (m < Fl_75f(xR))
                        m = Fl_75f(xR);
                    v = Fl_75f(h[rn * 2 + 1]);
                } while (y == v);
                xMax = m;
                dR = (h[rn * 2] - h[rc * 2]) / (h[rn * 2 + 1] - h[rc * 2 + 1]);
                t = ceilf(h[rc * 2 + 1]) - h[rc * 2 + 1];
                xR = t * dR + xR;
                if (0.0f <= dR && m < Fl_75f(xR))
                    xMax = Fl_75f(xR);
            }
        } else
            xMax = dR < 0.0f ? Fl_75f(xR - dR) : Fl_75f(xR);
    }
    for (int i = 0; i < gNumExtraCells_d0d270; i++)
        cb(gExtraCellsX_d0d260[i], gExtraCellsY_d0d250[i]);
    gNumExtraCells_d0d270 = 0;
}

// 0x75fd80
// queues every grid cell in [floor(x0), ceil(x1)) x [floor(y0), ceil(y1)) in the extra-cell list
void Func_75fd80(float x0, float x1, float y0, float y1) {
    for (int x = Fl_75f(x0); x < (int)ceilf(x1); x++)
        for (int y = Fl_75f(y0); y < (int)ceilf(y1); y++) {
            gExtraCellsY_d0d250[gNumExtraCells_d0d270] = y;
            gExtraCellsX_d0d260[gNumExtraCells_d0d270] = x;
            gNumExtraCells_d0d270++;
        }
}

extern int gNumCullZones; // 0xd13780
extern int g_d13770;      // 0xd13770
extern int g_d13774;      // 0xd13774
// 0x75fe80
void Func_75fe80() {
    gNumCullZones = 0;
    g_d13770 = 0;
    g_d13774 = 0;
}

// Cull zones: a parallelogram (corner, two edge vectors * 2 as shorts), z range and flags.
// Plain zones (0x12) at 0xd0dc08 (count 0xd13780), tunnel / mirror-attribute zones (0x12) at 0xd0d938
// (count 0xd13778), mirror zones (0x18) at 0xd0d278 (count 0xd1377c). Fields by offset.
struct CCullZone_760 {
    short x, y, ax, ay, bx, by, zBottom, zTop;
    unsigned short flags;
    CVector* Func_75fea0(CVector* out);         // 0x75fea0 the zone's centre (written to out, returned)
    void Func_75ff20(CVector* lo, CVector* hi); // 0x75ff20 the zone's bounding box (min, max)
};
struct CMirrorZone_760 {
    short x, y, ax, ay, bx, by, zBottom, zTop;
    float mirrorV;
    signed char nx, ny, nz;
    unsigned char flags;
};
extern CCullZone_760 gCullZones_d0dc08[];     // 0xd0dc08
extern int gNumCullZones;                     // 0xd13780
extern CCullZone_760 gAttribZones_d0d938[];   // 0xd0d938
extern int gNumAttribZones_d13778;            // 0xd13778
extern CMirrorZone_760 gMirrorZones_d0d278[]; // 0xd0d278
extern int gNumMirrorZones_d1377c;            // 0xd1377c
// 0x75ff20 target: ?Func_75ff20@CCullZone_760@@QAEXPAUCVector@@0@Z
void CCullZone_760::Func_75ff20(CVector* lo, CVector* hi) {
    float* out0 = (float*)lo;
    float* out1 = (float*)hi;
    short* s = &x;
    int a, b;
    a = s[2] < 0 ? s[2] : 0;
    b = s[4] < 0 ? s[4] : 0;
    out0[0] = (float)(s[0] + a + b);
    a = s[2] > 0 ? s[2] : 0;
    b = s[4] > 0 ? s[4] : 0;
    out1[0] = (float)(s[0] + a + b);
    a = s[3] < 0 ? s[3] : 0;
    b = s[5] < 0 ? s[5] : 0;
    out0[1] = (float)(s[1] + a + b);
    a = s[3] > 0 ? s[3] : 0;
    b = s[5] > 0 ? s[5] : 0;
    out1[1] = (float)(s[1] + a + b);
    out0[2] = (float)s[6];
    out1[2] = (float)s[7];
}

// short-coded zone record (layout from 0x760010: origin, two edge vectors, z range); placeholder name
struct CZoneS_760 {
    bool Func_760010(float x, float y, float z);
};

// 0x760010 target: ?Func_760010@CZoneS_760@@QAE_NMMM@Z
// draft: is (x, y, z) inside the parallelogram of the short-coded zone (b[0..1] origin, b[2..3] and
// b[4..5] edge vectors, b[6] / b[7] z range); the original returns a bool in al, the upper bytes are junk
bool CZoneS_760::Func_760010(float x, float y, float z) {
    short* b = (short*)this;
    if ((float)b[6] >= z || (float)b[7] <= z) return false;
    float u = x - (float)b[0];
    float v = y - (float)b[1];
    int e0 = b[2], e1 = b[3];
    float d = u * (float)e0 + v * (float)e1;
    if (d < 0.0f) return false;
    if ((float)(e0 * e0 + e1 * e1) < d) return false;
    int f0 = b[4], f1 = b[5];
    float g = (float)f0 * u + (float)f1 * v;
    if (g < 0.0f) return false;
    if ((float)(f0 * f0 + f1 * f1) < g) return false;
    return true;
}

// the attribute bits of every plain cull zone containing p (z strictly inside, x / y within the
// parallelogram)
// 0x760130
int Func_760130(CVector p) {
    int bits = 0;
    for (int i = 0; i < gNumCullZones; i++) {
        CCullZone_760* z = &gCullZones_d0dc08[i];
        if (!(z->zBottom < p.z) || !(p.z < z->zTop))
            continue;
        int ax = z->ax, ay = z->ay;
        float d = (p.x - z->x) * ax + (p.y - z->y) * ay;
        if (d < 0.0f || (float)(ax * ax + ay * ay) < d)
            continue;
        int bx = z->bx, by = z->by;
        d = (p.x - z->x) * bx + by * (p.y - z->y);
        if (d < 0.0f || (float)(bx * bx + by * by) < d)
            continue;
        bits |= (short)z->flags;
    }
    return bits;
}

// p inside zone z (z strictly between bottom and top, x / y within the parallelogram)
template <class Z>
static inline bool InZone_760(Z* z, CVector& p) {
    if (!(z->zBottom < p.z) || !(p.z < z->zTop))
        return false;
    int ax = z->ax, ay = z->ay;
    float d = (p.x - z->x) * ax + (p.y - z->y) * ay;
    if (d < 0.0f || (float)(ax * ax + ay * ay) < d)
        return false;
    int bx = z->bx, by = z->by;
    d = (p.x - z->x) * bx + by * (p.y - z->y);
    return !(d < 0.0f || (float)(bx * bx + by * by) < d);
}

// the attribute bits of every tunnel / attribute zone containing p
// 0x760270
int CullZoneAttribs(CVector p) {
    int bits = 0;
    for (int i = 0; i < gNumAttribZones_d13778; i++)
        if (InZone_760(&gAttribZones_d0d938[i], p))
            bits |= (short)gAttribZones_d0d938[i].flags;
    return bits;
}

// the first mirror zone containing p, else 0
// 0x7603b0
CMirrorZone_760* Func_7603b0(CVector p) {
    for (int i = 0; i < gNumMirrorZones_d1377c; i++)
        if (InZone_760(&gMirrorZones_d0d278[i], p))
            return &gMirrorZones_d0d278[i];
    return 0;
}

float* FindPlayerCoors_7605(float* out, int player); // 0x560ce0

// the first plain cull zone with flag 2 containing the player
// 0x760500
CCullZone_760* Func_760500() {
    CVector p;
    FindPlayerCoors_7605(&p.x, -1);
    for (int i = 0; i < gNumCullZones; i++)
        if ((gCullZones_d0dc08[i].flags & 2) && InZone_760(&gCullZones_d0dc08[i], p))
            return &gCullZones_d0dc08[i];
    return 0;
}

static void SetZone_760(CCullZone_760* z, const CVector* c, float ax, float ay, float zb, float bx,
                        float by, float zt) {
    z->x = (short)(c->x - ax - bx);
    z->y = (short)(c->y - ay - by);
    z->ax = (short)(ax * 2.0);
    z->ay = (short)(ay * 2.0);
    z->zBottom = (short)zb;
    z->bx = (short)(bx * 2.0);
    z->by = (short)(by * 2.0);
    z->zTop = (short)zt;
}
// 0x760660 target: ?AddAttribZone_760660@@YAXPBUCVector@@MMMMMMG@Z
__declspec(noinline) void AddAttribZone_760660(const CVector* c, float ax, float ay, float zb, float bx, float by, float zt,
                                               unsigned short flags) {
    CCullZone_760* z = &gAttribZones_d0d938[gNumAttribZones_d13778++];
    SetZone_760(z, c, ax, ay, zb, bx, by, zt);
    z->flags = flags;
}

// 0x760730
void AddMirrorZone(const CVector* c, float ax, float ay, float zb, float bx, float by, float zt,
                   unsigned char flags, float mirrorV, float nx, float ny, float nz) {
    CMirrorZone_760* z = &gMirrorZones_d0d278[gNumMirrorZones_d1377c];
    SetZone_760((CCullZone_760*)z, c, ax, ay, zb, bx, by, zt);
    z->flags = flags;
    z->mirrorV = mirrorV;
    z->nx = (signed char)(nx * 100.0);
    z->ny = (signed char)(ny * 100.0);
    gNumMirrorZones_d1377c++;
    z->nz = (signed char)(nz * 100.0);
}

// The cull-zone attribute bits in effect at the player / camera (0xd13770, 0xd13774; cleared by
// 0x75fe80 through int views), one accessor per bit.
struct CCullBits_760 {
    unsigned b0 : 1;
    unsigned b1 : 1;
    unsigned b2 : 1;
    unsigned b3 : 1;
    unsigned b4 : 1;
    unsigned b5 : 1;
    unsigned b6 : 1;
    unsigned b7 : 1;
    unsigned b8 : 1;
    unsigned b9 : 1;
    unsigned b10 : 1;
    unsigned b11 : 1;
    unsigned b12 : 1;
    unsigned b13 : 1;
    unsigned b14 : 1;
    unsigned b15 : 1;
    unsigned b16 : 1;
    unsigned b17 : 1;
    unsigned b18 : 1;
    unsigned b19 : 1;
    unsigned b20 : 1;
    unsigned b21 : 1;
    unsigned b22 : 1;
    unsigned b23 : 1;
    unsigned b24 : 1;
    unsigned b25 : 1;
    unsigned b26 : 1;
    unsigned b27 : 1;
    unsigned b28 : 1;
    unsigned b29 : 1;
    unsigned b30 : 1;
    unsigned b31 : 1;
};
extern CCullBits_760 gCullBitsA_760; // 0xd13770
extern CCullBits_760 gCullBitsB_760; // 0xd13774
// 0x760840
bool Func_760840() { return gCullBitsA_760.b0; }
// 0x760850
bool Func_760850() { return gCullBitsA_760.b1; }
// 0x760880
bool Func_760880() { return gCullBitsA_760.b8 ? true : false; }
// 0x7608a0
bool Func_7608a0() { return gCullBitsA_760.b15; }
// 0x7608b0
bool Func_7608b0() { return gCullBitsA_760.b10; }
// 0x7608d0
bool WheelEffectsInterior() { return gCullBitsB_760.b3; }
// 0x7608e0
bool PlayerNoRain() { return gCullBitsA_760.b3; }
// 0x7608f0
bool DoExtraAirResistanceForPlayer() { return gCullBitsA_760.b14; }
// 0x760900
bool Func_760900(float p1, float p2, float p3, float p4, float p5, float p6, float p7, float p8,
                 float p9, float p10) {
    float v = (p1 - p3) * (p6 - p4) - (p2 - p4) * (p5 - p3);
    if (v < 0.0f)
        return false;
    v = (p8 - p6) * (p1 - p5) - (p7 - p5) * (p2 - p6);
    if (v < 0.0f)
        return false;
    v = (p10 - p8) * (p1 - p7) - (p9 - p7) * (p2 - p8);
    if (v < 0.0f)
        return false;
    v = (p4 - p10) * (p1 - p9) - (p3 - p9) * (p2 - p10);
    return v >= 0.0f;
}
int Func_760130(CVector p); // 0x760130 the cull-zone attribute bits at p
extern char g_d13785;       // 0xd13785
struct CCamCull_760 {
    CVector* GetPosition(); // 0x517570
};
extern CCamCull_760 gCamera_760;                    // 0xbfc448
float* FindPlayerCoors_760(float* out, int player); // 0x560ce0
CPed* FindPlayerPed_760(int player);                // 0x560ee0
// every 8 frames: camera bits (frame 2) and player bits (frame 6, bit 12 makes the player do 5)
// 0x7609e0
void Func_7609e0() {
    float tmp[3];
    switch (gFrameCounter_75c & 7) {
        case 2:
            *(int*)&gCullBitsB_760 = Func_760130(*gCamera_760.GetPosition());
            break;
        case 6:
            *(int*)&gCullBitsA_760 = Func_760130(*(CVector*)FindPlayerCoors_760(tmp, -1));
            if (!g_d13785 && (*(int*)&gCullBitsA_760 & 0x1000) && FindPlayerPed_760(-1)->IsAlive())
                FindPlayerPed_760(-1)->RaiseWantedLevel(5);
            break;
    }
}

// flags 0x80 / 0x800 also make an attribute zone (and are taken off this one)
// 0x760aa0
void AddCullZone(const CVector* c, float ax, float ay, float zb, float bx, float by, float zt,
                 unsigned flags) {
    if ((signed char)flags < 0 || (flags & 0x800)) {
        AddAttribZone_760660(c, ax, ay, zb, bx, by, zt, (unsigned short)flags);
        flags &= 0xf77f;
    }
    if ((short)flags) {
        CCullZone_760* z = &gCullZones_d0dc08[gNumCullZones];
        SetZone_760(z, c, ax, ay, zb, bx, by, zt);
        gNumCullZones++;
        z->flags = (unsigned short)flags;
    }
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_94d4c0; // 0x94d4c0
// 0x89ce20 target: ??__Eg_d0bbb4@@YAXXZ
float g_d0bbb4 = g_94d4c0 * 10.0; // 0xd0bbb4
extern float g_94d508;            // 0x94d508
// 0x89ce70 target: ??__Eg_d0c494@@YAXXZ
float g_d0c494 = g_94d508 * 10.0; // 0xd0c494
extern float g_94d6bc;            // 0x94d6bc
// 0x89cec0 target: ??__Eg_d0d094@@YAXXZ
float g_d0d094 = g_94d6bc * 10.0; // 0xd0d094

// 0x7586c0
CStatic_7586c0::CStatic_7586c0() {}
// 0x89ce40 target: ??__Eg_d0bbb8@@YAXXZ
// 0x89e090 target: ??__Fg_d0bbb8@@YAXXZ
CStatic_7586c0 g_d0bbb8[64]; // 0xd0bbb8

// 0x7597b0
bool SetNormalisedDir_7597b0(int* a) {
    if (!a)
        return false;
    CVector t = *(CVector*)((char*)a[1] + 0x30);
    t.Normalise();
    gDir = t;
    return true;
}

// 0x75a570
CListRec_759* FindOrTakeRec_75a570(int id, int kind, bool search) {
    if (search)
        for (CListRec_759* r = gRecList_d0bba4; r; r = r->next)
            if (r->id == id)
                return r;
    CListRec_759* f = gFreeRecs_d0bba0;
    if (!f)
        return 0;
    if (!f->Init_759f90(id, kind))
        return 0;
    return f;
}

// 0x75a5c0
void ReleaseRec_75a5c0(int id) {
    for (CListRec_759* r = gRecList_d0bba4; r; r = r->next)
        if (r->id == id) {
            r->Release();
            return;
        }
}

// 0x75aea0
CAEWaterCannonAudioEntity::~CAEWaterCannonAudioEntity() { Func_50e5c0(); }

// the water cannon audio entity embedded at +0x32c of a 0x3cc script sound record
// 0x75af20
void __fastcall Func_75af20(char* r) {
    ((CSndTable_75b*)r)->m_audio.~CAEWaterCannonAudioEntity();
}

CVector* FindPlayerCoors_560ce0(CVector* out, int player); // 0x560ce0
// 0x75cdc0
void Func_75cdc0() {
    CVector p;
    FindPlayerCoors_560ce0(&p, -1);
    SetWeatherRegion_75cc60(&p);
    signed char* c;
    switch (gWeatherRegion) {
        case 1: c = gWeatherCycle1_94d5b0; break;
        case 2: c = gWeatherCycle2_94d5f0; break;
        case 3: c = gWeatherCycle3_94d630; break;
        case 4: c = gWeatherCycle4_94d670; break;
        default: c = gWeatherCycle0_94d570; break;
        case 0: c = gWeatherCycle0_94d570; break;
    }
    g_d0d068 = -1;
    g_d0d070 = c[0];
    g_d0d06c = c[0];
}

// 0x75ef10 target: ?Func_75ef10@@YAXMMMHM@Z
// a record of 0x14 bytes (x, y, z, an int, a float) appended to the 16-entry table at 0xd0d110 when the
// point (x, y, z) is nearer than 200 to the camera (its matrix position, else the camera position)
struct CZoneRec_75ef {
    float x, y, z;
    int w;
    float r;
};
typedef char CZoneRec_75ef_size_check[sizeof(CZoneRec_75ef) == 0x14 || sizeof(void*) != 4 ? 1 : -1];
extern CZoneRec_75ef gZoneRecs_d0d110[16]; // 0xd0d110
extern int g_d0d108;                       // 0xd0d108
extern char* gCamMatrix_75ef;              // 0xbfc45c
extern float gCamPos_75ef[3];              // 0xbfc44c
void Func_75ef10(float x, float y, float z, int w, float r) {
    int n = g_d0d108;
    if (n >= 16)
        return;
    float* ref = (float*)(gCamMatrix_75ef ? gCamMatrix_75ef + 0x30 : (char*)gCamPos_75ef);
    float t[4]; // t[0..2] the offsets from the camera, t[3] the distance
    t[0] = x - ref[0];
    t[1] = y - ref[1];
    t[2] = z - ref[2];
    t[3] = t[0] * t[0] + t[1] * t[1] + t[2] * t[2];
    t[3] = sqrtf(t[3]);
    if (!(t[3] < 200.0))
        return;
    CZoneRec_75ef& e = gZoneRecs_d0d110[n];
    e.x = x;
    e.y = y;
    e.z = z;
    e.w = w;
    e.r = r;
    g_d0d108 = n + 1;
}

// 0x75f160
float Func_75f160(float* a, float* b) {
    return (b[0] - a[0]) / (b[1] - a[1]);
}

// 0x75fea0 target: ?Func_75fea0@CCullZone_760@@QAEPAUCVector@@PAU2@@Z
CVector* CCullZone_760::Func_75fea0(CVector* out) {
    float h = 0.5f;
    out->x = (float)bx * h + (float)x + (float)ax * h;
    out->y = (float)by * h + (float)y + (float)ay * h;
    out->z = h * (float)(zTop + zBottom);
    return out;
}

// 0x760860
unsigned char Func_760860() { return gCullBitsA_760.b2; }

// 0x760870
unsigned char Func_760870() { return gCullBitsA_760.b4; }

int RwStreamFindChunk_821ae0(void* s, int type, int* len, int* ver); // 0x821ae0
int RwStreamRead(void* s, void* buf, int len);                       // 0x8211e0
int Func_781980(void* s);                                            // 0x781980

// Reads a count, then that many values (each a chunk 0xf + Func_781980) into a new int array.
// Operands in the original: arr in ebx, stream in edi; returns arr, or 0 on failure.
// Array object: +0x0 data (int*), +0x4 count.
// 0x760be0
int* Func_760be0(int* arr, void* stream) {
    int size = 0;
    int ver = 0;
    int count = 0;
    if (RwStreamFindChunk_821ae0(stream, 1, &size, &ver) == 0)
        return nullptr;
    if (RwStreamRead(stream, &count, 4) != 4)
        return nullptr;
    arr[1] = count;
    if (count > 0) {
        arr[0] = (intptr_t)RwMalloc(count * 4, 0);
        if (arr[0] == 0)
            return nullptr;
    } else {
        arr[0] = 0;
    }
    for (int i = 0; i < count; i++) {
        if (RwStreamFindChunk_821ae0(stream, 0xf, 0, &ver) == 0)
            return nullptr;
        int v = Func_781980(stream);
        ((int*)arr[0])[i] = v;
        if (v == 0)
            return nullptr;
    }
    return arr;
}

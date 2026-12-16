#include "CullZones.h"
#include "AEWaterCannonAudioEntity.h"
#include "AEWeatherAudioEntity.h"
// Boundary: one original object, proven by the dynamic initialisers. Their thunks run in the order 0x89ce20
// (g_d0bbb4), 0x89ce40 (gStencilShadowObjects), 0x89ce70 (g_d0c494), 0x89ce90 (gWaterCannons),
// 0x89cec0 (g_d0d094), 0x89cee0 (gWeatherAudio_94d6c8): one translation unit defines all of them, so the
// file keeps the stencil shadows, water cannon, weather, wind modifiers and cull zones together. Named by its
// largest part (weather).
#include "Common.h"
#include "ColourSet_577.h"
#include "IntArrayDraft.h"
#include "ColPoint.h"
#include "Maths.h"
#include "AEAudioPlatform.h"
#include "Matrix.h"
#include "Placeable.h"
#include "Ped.h"
#include "PlayerPed.h"
#include "PedIntelligence.h"
#include "RwRaster.h"
#include "RdataConsts.h"
#include "Fx.h"
#include "Task.h"
#include "TaskManager.h"
#include "Camera.h"
#include "FxQuality.h"
#include <stddef.h>
#include "Cam.h"
#include "Bike.h"
#include "Automobile.h"
#include "Vehicle.h"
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
#include "RGBA.h"
#include "Im3DVertex.h"
#include "Rect.h"
#include "Sprite2d.h"
#include "StaticObjects.h"
#include "RwCamera.h"
#include "BaseModelInfo.h"
#include "FireMgr.h"
#include "WaterCannon.h"
#include "ColModel.h"
#include "ColData.h"
#include "WindModifiers.h"
#include "CullZone.h"
#include "FireMgr.h"
#include "Timer.h"
#include "Sector.h"
#include "Zone.h"
#include "TimeInfo.h"
#include "FxManager.h"
#include "Im3DVertex.h"
#include "AEAudioGameState.h"
#include "DataGlobalsC.h"
#include "Pools.h"
#include "StencilShadowObject.h"
#include "rw_api.h"
#include "World.h"
#include "Weather.h"
#include "events/EventClasses.h"
// Ownership inferred from monotone .bss order between surrounding globals.
// names of gScriptsForceRain, gWhenToPlayLightningSound, gForcedWeatherType, gRain, gSandstorm, gInTunnelness,
// gLightningStartX/Y, gStreamAfterRainTimer: Android CWeather statics (same Init order; Sandstorm from weather 19)
char gScriptsForceRain; // 0xd0d000
float gWetRoads_72f; // 0xd0d020
float gHeatHazeTcAmount_d0d028; // 0xd0d028
float gHeatHazeTc_d0d02c; // 0xd0d02c
float gRainbow_d0d034; // 0xd0d034
float gWaterWobble; // 0xd0d038
float gWind_d0d03c; // 0xd0d03c
float gWeatherC_d0d048; // 0xd0d048
float gLowFog; // 0xd0d04c
float gWeatherA; // 0xd0d050
float gWeatherB; // 0xd0d054
float gWetRoads; // 0xd0d058 road wetness, interpolated between rainy weather types
short gOldWeather; // 0xd0d070 (the record keeps the low bytes)
float gUnderWaterness; // 0xd0d07c
float gCamWaterDepth; // 0xd0d080 camera depth under water
float gWaterFogDensity_d0d088; // 0xd0d088
float gEarthquake; // 0xd0d090 (name from use (random shake range); Android has CWeather::Earthquake, order not proven)
CVector gWindDir; // 0xd0d098
tWindModifier gWindModifiers_d0d110[16]; // 0xd0d110
float gSunGlare; // 0xd0d030
short gNewWeather; // 0xd0d06c
struct CStencilShadowObject* gStencilShadowUsedList; // 0xd0bba4 name from behaviour: the records in use
float g_d0cffc; // 0xd0cffc
unsigned char gLightningFlash; // 0xd0d001
int gWhenToPlayLightningSound; // 0xd0d014
int g_d13770; // 0xd13770
int gUnderWaterFlags_75d; // 0xd13774

// Unit 0x7587d0-0x760c90 (split from Entity/Vehicle/VehicleRender.cpp; start: low objmap boundary): script sounds, cull /
// attribute / mirror zones and more; likely several objects.
short gForcedWeatherType; // 0xd0d068
float gInterp; // 0xd0d05c
float gRain; // 0xd0d074
float gSandstorm; // 0xd0d044
float gInTunnelness; // 0xd0d084
short gWeatherRegion; // 0xd0d064
int gWeatherCycleIndex; // 0xd0d060
int gNumRainStreaks; // 0xd0d004
int gLightningStartX; // 0xd0d00c
int gLightningStartY; // 0xd0d008
int gStreamAfterRainTimer = 800; // 0x94d56c
extern short gForcedWeatherType;         // 0xd0d068

extern CWaterCannon gWaterCannons[3]; // 0xd0c498
int gWaterCannonIndexList[9]; // 0xd0c470 name: Android watercannon.cpp WaterCannonIndexList[18] (shorts)
CStencilShadowObject* gStencilShadowFreeList; // 0xd0bba0 name from behaviour: free records (starts as the whole array)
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

// name: behaviour: sets up the CStencilShadowObject free list
// 0x7587d0
bool InitStencilShadowObjects() {
    RwD3D9SetStencilClear(0);
    gStencilShadowFreeList = gStencilShadowObjects;
    gStencilShadowUsedList = 0;
    for (int i = 0; i < 64; i++) {
        CStencilShadowObject& r = gStencilShadowObjects[i];
        r.id = 0;
        r.numTris = 0;
        r.kind = 0;
        r.fc = 0;
        r.f8 = 0;
        r.data = 0;
        if (i == 0)
            r.prev = 0;
        else
            r.prev = &gStencilShadowObjects[i - 1];
        if (i == 63)
            r.next = 0;
        else
            r.next = &gStencilShadowObjects[i + 1];
    }
    return true;
}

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

void TransformPoints(CVector* out, int n, CMatrix* m, CVector* in); // 0x55fb20
CVector gDir = CVector(1.0f, 1.0f, -2.0f);                                 // 0x94d4c8 (shadow light direction, 0x759800)
short* gShadowEdges_d0bba8; // 0xd0bba8
CVector* gShadowLocal_d0bbac; // 0xd0bbac
CVector* gShadowWorld_d0bbb0; // 0xd0bbb0
// the shadow volume of the record's entity (`vehicle`: bikes use their lean matrix) as triangles
// into rec->data: lit triangles (and their silhouette edges, by toggling) at the mesh, the others
// pushed len along the light; then each silhouette edge as a quad
__forceinline static bool BuildShadowVolume_758(CStencilShadowObject* rec, float len, bool vehicle) {
    CBike* e = (CBike*)rec->id;
    CColData* sd = ((CEntity*)e)->GetColModel()->m_pColData;
    if (!sd || sd->m_nNumShadowTriangles != rec->numTris)
        return false;
    if (e->m_matrix == 0) {
        ((CEntity*)e)->AllocateMatrix();
        e->m_placement.UpdateMatrix(e->m_matrix);
    }
    CMatrix* mat = e->m_matrix;
    if (vehicle && ((char)e->m_typeStatus & 7) == 2 && e->m_nVehicleType == 9) {
        e->CalculateLeanMatrix();
        mat = &e->GetLeanMatrix();
    }
    CMatrix inv;
    inv.m_attached = 0;
    inv.m_ownsAttached = 0;
    InvertMatrix(mat, &inv);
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
    int nv = sd->m_nNumShadowVertices;
    unsigned short ne = 0;
    CVector* lv = gShadowLocal_d0bbac;
    CVector* wv = gShadowWorld_d0bbb0;
    for (int i = 0; i < nv; i++)
        sd->GetShadowVertex(&lv[i], i);
    TransformPoints(wv, nv, mat, lv);
    for (int i = 0; i < n; i++) {
        unsigned short* tri = &((unsigned short*)sd->m_pShadowTriangles)[i * 4];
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
            CVector* out = rec->data + rec->fc;
            out[0] = wa;
            out[1] = wc;
            out[2] = wb;
        } else {
            float ox = L.x * len, oy = L.y * len, oz = L.z * len;
            if (rec->fc + 3 >= rec->f8)
                break;
            CVector* out = rec->data + rec->fc;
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
        CVector* out = rec->data + rec->fc;
        out[0] = u;
        out[1] = v;
        out[2] = uo;
        out[3] = v;
        out[4] = vo;
        out[5] = uo;
        rec->fc += 6;
    }
    return true; // inv's dtor (0x5b1130) runs at the scope's end, once
}
// a vehicle's shadow volume (5 units long, 40 for helicopters and planes)
// name: by behaviour (vehicle shadow volume); no Android counterpart
// 0x7588e0 target: ?BuildVehicleShadow@@YA_NPAUCStencilShadowObject@@PAUCVector@@@Z
__declspec(noinline) bool BuildVehicleShadow(CStencilShadowObject* rec, CVector*) {
    CVehicle* e = (CVehicle*)rec->id;
    float len = 5.0f;
    if (e->m_type == 2 && (e->m_nVehicleSubType == 4 || e->m_nVehicleSubType == 3))
        len = 40.0f;
    return BuildShadowVolume_758(rec, len, true);
}
// a world object's shadow volume (60 units long)
// name: by behaviour (object shadow volume); no Android counterpart
// 0x759070 target: ?BuildObjectShadow@@YA_NPAUCStencilShadowObject@@PAUCVector@@@Z
__declspec(noinline) bool BuildObjectShadow(CStencilShadowObject* rec, CVector*) { return BuildShadowVolume_758(rec, 60.0f, false); }

extern CVector gDir; // 0x94d4c8
// 0x759800
bool SetNormalisedDir(CVector* v) {
    CVector t = *v;
    t.Normalise();
    gDir = t;
    return true;
}

// the record with that id in the 0xd0bba4 list, else 0
// 0x759850 target: ?FindRec_759850@@YAPAUCStencilShadowObject@@PAVCEntity@@@Z
__declspec(noinline) CStencilShadowObject* FindRec_759850(CEntity* id) {
    for (CStencilShadowObject* r = gStencilShadowUsedList; r; r = r->next)
        if (r->id == id)
            return r;
    return 0;
}

// moves rec from the list *from to the front of *to (links next +0x14, prev +0x18)
// 0x759870 target: ?MoveRec_759870@@YAXPAPAUCStencilShadowObject@@0PAU1@@Z
__declspec(noinline) void MoveRec_759870(CStencilShadowObject** from, CStencilShadowObject** to, CStencilShadowObject* rec) {
    CStencilShadowObject** prevOf = &rec->prev;
    CStencilShadowObject* prev = *prevOf;
    if (prev == 0) {
        CStencilShadowObject* next = rec->next;
        *from = next;
        if (next)
            next->prev = 0;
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

// the stencil-shadow Im3D batch: vertices (0x24, colour +0x18) at 0xcef2a8, indices at 0xced2a8
extern int gNumTempIndices;                                             // 0xced2a0
extern int gNumTempVerts;                                               // 0xced22c
void Func_551d80();                                                     // 0x551d80
__forceinline static void DrawShadowBatch_759() {
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(1, (void*)0);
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
            gRwEngineInstance->dOpenDevice.fpRenderStateSet(1, (void*)0);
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
    CStencilShadowObject* r = gStencilShadowUsedList;
    if (!r)
        return true;
    do {
        CStencilShadowObject* next = r->next;
        CVector* v = r->data;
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

// releases the record (entity reference, data at +0x10) and moves it to the free list
// 0x75a020 target: ?Release@CStencilShadowObject@@QAEXXZ
__declspec(noinline) void CStencilShadowObject::Release() {
    CStencilShadowObject* r = this;
    if (r->id)
        r->id->CleanUpOldReference(&r->id);
    r->id = 0;
    r->kind = 0;
    r->fc = 0;
    r->f8 = 0;
    if (r->data) {
        RwFree(r->data);
        r->data = 0;
    }
    // MoveRec_759870(&gStencilShadowUsedList, &gStencilShadowFreeList, r), written out: the original inlines it here
    if (!r->prev) {
        gStencilShadowUsedList = r->next;
        if (gStencilShadowUsedList)
            gStencilShadowUsedList->prev = 0;
    } else if (!r->next) {
        r->prev->next = 0;
    } else {
        r->next->prev = r->prev;
        r->prev->next = r->next;
    }
    r->next = gStencilShadowFreeList;
    r->prev = 0;
    gStencilShadowFreeList = r;
    if (r->next)
        r->next->prev = r;
}

// releases every record on the active list (entity reference, data) and moves it to the free list
// name: behaviour: frees every active CStencilShadowObject
// 0x75a0a0
void ReleaseAllStencilShadowObjects() {
    CStencilShadowObject* r = gStencilShadowUsedList;
    while (r) {
        CStencilShadowObject* next = r->next;
        if (r->id)
            r->id->CleanUpOldReference((CEntity**)r);
        r->id = 0;
        r->kind = 0;
        r->fc = 0;
        r->f8 = 0;
        if (r->data) {
            RwFree(r->data);
            r->data = 0;
        }
        // MoveRec_759870(&gRecList_d0bba4, &gStencilShadowFreeList, r), inlined in the original
        if (!r->prev) {
            gStencilShadowUsedList = r->next;
            if (gStencilShadowUsedList)
                gStencilShadowUsedList->prev = 0;
        } else if (!r->next) {
            r->prev->next = 0;
        } else {
            r->next->prev = r->prev;
            r->prev->next = r->next;
        }
        r->next = gStencilShadowFreeList;
        r->prev = 0;
        gStencilShadowFreeList = r;
        if (r->next)
            r->next->prev = r;
        r = next;
    }
}

// ---- stencil shadows (0x759db0 .. 0x75ad60)
static inline int Fl_75a(float v) { return (int)floorf(v); }
// signed squared distance from p to the entity's bounding sphere (negative inside)
__forceinline static float SphereDist_75(CEntity* e, CVector* p) {
    CColModel* col = e->GetColModel();
    CVector c;
    if (e->m_matrix) {
        CVector l = col->m_boundSphere.m_center;
        CVector t;
        c = *MultiplyMatrixWithVector(&t, e->m_matrix, &l);
    } else
        TransformSimple(&c, &e->m_placement, &col->m_boundSphere.m_center);
    CVector d;
    d.x = p->x - c.x;
    d.y = p->y - c.y;
    d.z = p->z - c.z;
    float r = col->m_boundSphere.m_radius;
    float len = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
    float sign = 1.0f;
    if (r > len)
        sign = -1.0f;
    float k = len - r;
    return k * k * sign;
}
// the original has this function twice (0x759db0 for world objects, 0x759ea0 for vehicles); the entity
// comes in eax there, here the same-file static convention
// 0x759db0 target: ?SphereDistObj_759db0@@YAMPAVCEntity@@PAUCVector@@@Z
__declspec(noinline) static float SphereDistObj_759db0(CEntity* e, CVector* p) { return SphereDist_75(e, p); }
// 0x759ea0 target: ?SphereDistVeh_759ea0@@YAMPAVCEntity@@PAUCVector@@@Z
__declspec(noinline) static float SphereDistVeh_759ea0(CEntity* e, CVector* p) { return SphereDist_75(e, p); }

extern int gScreenH;                      // 0xca3db4
void Sprite2dInitPerFrame();              // 0x756aa0
// stencil shadows on screen: the volumes into the stencil (back faces incrementing, front faces
// decrementing), then a screen-wide black rect (alpha 50 scaled by 0xc0f6e8) where the stencil is set
// 0x75a140
bool RenderStencilShadows() {
    if (gFx.GetFxQuality() < 1 || gRwCamera->frameBuffer->depth < 0x20)
        return false;
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    RwRenderStateSet(rwRENDERSTATESTENCILENABLE, 1);
    RwRenderStateSet(rwRENDERSTATESHADEMODE, rwSHADEMODEFLAT);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 0);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, 0);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDZERO);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDONE);
    RwRenderStateSet(rwRENDERSTATESTENCILFUNCTIONMASK, -1);
    RwRenderStateSet(rwRENDERSTATESTENCILFUNCTIONWRITEMASK, -1);
    RwRenderStateSet(rwRENDERSTATESTENCILFUNCTION, 8);
    RwRenderStateSet(rwRENDERSTATESTENCILFAIL, 1);
    RwRenderStateSet(rwRENDERSTATESTENCILZFAIL, 1);
    RwRenderStateSet(rwRENDERSTATESTENCILPASS, 1);
    RwRenderStateSet(rwRENDERSTATESTENCILFUNCTIONREF, 0);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
    RwRenderStateSet(rwRENDERSTATESTENCILZFAIL, 7);
    RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLFRONT);
    {
        CRGBA black(0, 0, 0, 0xff);
        DrawShadowVolumes_759a00(&black.r);
    }
    RwRenderStateSet(rwRENDERSTATESTENCILZFAIL, 8);
    RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLBACK);
    {
        CRGBA black(0, 0, 0, 0xff);
        DrawShadowVolumes_759a00(&black.r);
    }
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
    RwRenderStateSet(rwRENDERSTATESTENCILENABLE, 0);
    RwRenderStateSet(rwRENDERSTATESHADEMODE, rwSHADEMODEGOURAUD);
    RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLBACK);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 0);
    RwRenderStateSet(rwRENDERSTATESTENCILENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATESHADEMODE, rwSHADEMODEFLAT);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, 0);
    RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLNONE);
    RwRenderStateSet(rwRENDERSTATESTENCILFUNCTIONREF, 1);
    RwRenderStateSet(rwRENDERSTATESTENCILFUNCTION, 4);
    RwRenderStateSet(rwRENDERSTATESTENCILFAIL, 1);
    RwRenderStateSet(rwRENDERSTATESTENCILZFAIL, 1);
    RwRenderStateSet(rwRENDERSTATESTENCILPASS, 1);
    Sprite2dInitPerFrame();
    CRGBA c(0, 0, 0, 0x32);
    CRect r;
    r.left = 0.0f;
    r.top = 0.0f;
    c.a = (unsigned char)((gCurColours.field_48_32 * c.a) >> 8);
    r.right = (float)gScreenW;
    r.bottom = (float)gScreenH;
    DrawRect(r, c);
    RwRenderStateSet(rwRENDERSTATESTENCILENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 0);
    RwRenderStateSet(rwRENDERSTATESHADEMODE, rwSHADEMODEGOURAUD);
    RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLBACK);
    return true;
}

extern unsigned short gScanCode;              // 0xc100c0
void ClearScanCodes();                        // 0x57c660
static inline bool EntityGone_75a(CEntity* e) {
    return (e->m_typeStatus & 7) == 4 && (!((e->m_flags >> 7) & 1) || ((((CObject*)e)->m_objectFlags >> 6) & 1) ||
                                  ((((CObject*)e)->m_objectFlags >> 10) & 1));
}
// a free record for the entity (kind 1 world object, 2 vehicle) with room for its shadow triangles
__forceinline static void TakeRec_75a(CEntity* e, char kind) {
    CStencilShadowObject* r = gStencilShadowFreeList;
    CColData* sd = e->GetColModel()->m_pColData;
    if (sd && (sd->m_flags & 4)) {
        int n = sd->m_nNumShadowTriangles;
        if (n > 0) {
            r->numTris = (short)n;
            r->id = e;
            r->kind = kind;
            r->fc = 0;
            r->f8 = n * 9;
            r->data = (CVector*)RwMalloc(n * 9 * sizeof(CVector), 0);
            r->id->RegisterReference(&r->id);
            MoveRec_759870(&gStencilShadowFreeList, &gStencilShadowUsedList, r);
        }
    }
}
static inline bool HasShadow_75a(CEntity* e) {
    CColModel* col = e->GetColModel();
    return col && col->m_pColData && (col->m_pColData->m_flags & 4);
}
// 0x75a4c0
// releases the records of one kind (char kind at +6) that hold an entity, and the records without one
// (their data freed); both kinds go to the free list
void Func_75a4c0(char kind) {
    CStencilShadowObject* r = gStencilShadowUsedList;
    while (r) {
        CStencilShadowObject* next = r->next;
        if (!r->id) {
            r->id = 0;
            r->kind = 0;
            r->fc = 0;
            r->f8 = 0;
            if (r->data) {
                RwFree(r->data);
                r->data = 0;
            }
            // MoveRec_759870(&gRecList_d0bba4, &gStencilShadowFreeList, r), inlined in the original
            if (!r->prev) {
                gStencilShadowUsedList = r->next;
                if (gStencilShadowUsedList)
                    gStencilShadowUsedList->prev = 0;
            } else if (!r->next) {
                r->prev->next = 0;
            } else {
                r->next->prev = r->prev;
                r->prev->next = r->next;
            }
            r->next = gStencilShadowFreeList;
            r->prev = 0;
            gStencilShadowFreeList = r;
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
// name: by behaviour (shadow record list); no Android counterpart
// 0x75a600
bool UpdateShadowRecs(CVector* p, bool purge) {
    if (purge) {
        for (CStencilShadowObject* r = gStencilShadowUsedList; r;) {
            CStencilShadowObject* next = r->next;
            CEntity* e = r->id;
            if (!e || EntityGone_75a(e))
                r->Release();
            r = next;
        }
        return true;
    }
    for (CStencilShadowObject* r = gStencilShadowUsedList; r;) {
        CStencilShadowObject* next = r->next;
        CEntity* e = r->id;
        if (!e || EntityGone_75a(e))
            r->Release();
        else if (r->kind == 1) {
            if (SphereDistObj_759db0(e, p) > 2500.0f || (e->m_areaCode != gCurrArea && e->m_areaCode != 0xd))
                r->Release();
        } else if (r->kind == 2) {
            if (SphereDistVeh_759ea0(e, p) > 2500.0f)
                r->Release();
        }
        r = next;
    }
    if (!gStencilShadowFreeList)
        return true;
    ObjectPool<CVehiclePoolSlot>* pool = gVehiclePool;
    int size = pool->size;
    for (int i = 0; i < size; i++) {
        CVehiclePoolSlot* v = pool->GetAt(i);
        if (!v || !HasShadow_75a(v) || v->m_pCollisionList.first == 0 || FindRec_759850(v))
            continue;
        if (!(SphereDistVeh_759ea0(v, p) <= 2500.0f))
            continue;
        if (!gStencilShadowFreeList)
            return false;
        TakeRec_75a(v, 2);
        if (!gStencilShadowFreeList)
            return false;
        pool = gVehiclePool;
    }
    if (!gStencilShadowFreeList)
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
                CPtrNode* n = l == 0 ? gSectors[cx + cy * 120].buildings.head : (CPtrNode*)gRepeatSectors[(y & 0xf) * 16 + (x & 0xf)].lists[2].first;
                while (n) {
                    CEntity* e = (CEntity*)n->item;
                    n = n->next;
                    if ((e->m_flags & 0x4000000) || EntityGone_75a(e) || !HasShadow_75a(e) ||
                        e->m_ScanCode == gScanCode)
                        continue;
                    e->m_ScanCode = gScanCode;
                    if ((e->m_areaCode != gCurrArea && e->m_areaCode != 0xd) ||
                        gModelInfos[e->m_modelIndex]->GetModelType() != 1)
                        continue;
                    CStencilShadowObject* r;
                    for (r = gStencilShadowUsedList; r; r = r->next)
                        if (r->id == e)
                            break;
                    if (r)
                        continue;
                    if (!(SphereDistObj_759db0(e, p) <= 2500.0f))
                        continue;
                    if (!gStencilShadowFreeList)
                        return false;
                    TakeRec_75a(e, 1);
                    if (!gStencilShadowFreeList)
                        return false;
                }
            }
        }
    return true;
}

unsigned char gShadowFrame_d0c2b9; // 0xd0c2b9
unsigned char gShadowObjTurn_d0c2b8; // 0xd0c2b8
// stencil shadows for this frame (fx quality >= 1, 32-bit frame buffer): records refreshed (fully
// every 8th frame), vehicle volumes every frame, object volumes a quarter per frame
// 0x75ad60
bool UpdateStencilShadows(CVector* p) {
    if (gFx.GetFxQuality() < 1 || gRwCamera->frameBuffer->depth < 0x20)
        return false;
    gShadowFrame_d0c2b9++;
    UpdateShadowRecs(p, (gShadowFrame_d0c2b9 & 7) != 0);
    gShadowEdges_d0bba8 = (short*)RwMalloc(0x6000, 0);
    gShadowLocal_d0bbac = (CVector*)RwMalloc(0x6000, 0);
    gShadowWorld_d0bbb0 = (CVector*)RwMalloc(0x6000, 0);
    unsigned char k = 0;
    for (CStencilShadowObject* r = gStencilShadowUsedList; r;) {
        CStencilShadowObject* next = r->next;
        if (r->kind == 1) {
            if ((k & 3) == gShadowObjTurn_d0c2b8)
                BuildObjectShadow(r, p);
            k++;
        } else if (r->kind == 2)
            BuildVehicleShadow(r, p);
        r = next;
    }
    gShadowObjTurn_d0c2b8 = (gShadowObjTurn_d0c2b8 + 1) & 3;
    RwFree(gShadowEdges_d0bba8);
    gShadowEdges_d0bba8 = 0;
    RwFree(gShadowLocal_d0bbac);
    gShadowLocal_d0bbac = 0;
    RwFree(gShadowWorld_d0bbb0);
    gShadowWorld_d0bbb0 = 0;
    return true;
}

// three scripted sound records (0x3cc) reset, each with its audio entity at +0x32c
// 0x75af80
// the body of the record's init (what InitScriptSounds does per record, once): zeroes the state,
// sets the reference +8, the gSoundIdx table, then inits the audio entity at +0x32c with this
void CWaterCannon::Func_75af80() {
    this->m_nId = 0;
    this->m_nSectionsCount = 0;
    this->m_nCreationTime = gTimeMs;
    for (int k = 0; k < 32; k++)
        aPointsUsed[k] = false;
    gWaterCannonIndexList[0] = 0x10000;
    gWaterCannonIndexList[1] = 0x10002;
    gWaterCannonIndexList[2] = 0x20003;
    gWaterCannonIndexList[3] = 0x50004;
    gWaterCannonIndexList[4] = 0x50006;
    gWaterCannonIndexList[5] = 0x60007;
    gWaterCannonIndexList[6] = 0x90008;
    gWaterCannonIndexList[7] = 0x9000a;
    gWaterCannonIndexList[8] = 0xa000b;
    m_audio.Initialise(this);
}

// 0x75b030
void CWaterCannon::Update_NewInput(const CVector* a, const CVector* b) {
    m_sectionPoint[m_nSectionsCount] = *a;
    m_sectionMoveSpeed[m_nSectionsCount] = *b;
    aPointsUsed[m_nSectionsCount] = true;
}

// 0x75b090
void InitScriptSounds() {
    CWaterCannon* r = gWaterCannons;
    for (int i = 0; i < 3; i++, r++) {
        r->m_nId = 0;
        r->m_nSectionsCount = 0;
        r->m_nCreationTime = gTimeMs;
        for (int o = 0; o < 32; o++)
            r->aPointsUsed[o] = false;
        gWaterCannonIndexList[0] = 0x10000;
        gWaterCannonIndexList[1] = 0x10002;
        gWaterCannonIndexList[2] = 0x20003;
        gWaterCannonIndexList[3] = 0x50004;
        gWaterCannonIndexList[4] = 0x50006;
        gWaterCannonIndexList[5] = 0x60007;
        gWaterCannonIndexList[6] = 0x90008;
        gWaterCannonIndexList[7] = 0x9000a;
        gWaterCannonIndexList[8] = 0xa000b;
        r->m_audio.Initialise(r);
    }
}
// 0x75b160
// a record for sound id `id`: the one already holding it, else the first free one (reset, then id set);
// the entry pair goes in as in Update_NewInput (inlined in the original, hence the repeated stores)
void Func_75b160(CAutomobile* id, const CVector* a, const CVector* b) {
    short i = 0;
    do {
        CWaterCannon* r = &gWaterCannons[i];
        if (r->m_nId == id) {
            r->Update_NewInput(a, b);
            return;
        }
        i = i + 1;
    } while (i < 3);
    i = 0;
    do {
        CWaterCannon* r = &gWaterCannons[i];
        if (r->m_nId == 0) {
            r->Func_75af80();
            r->m_nId = id;
            r->Update_NewInput(a, b);
            return;
        }
        i = i + 1;
    } while (i < 3);
}

// the stream's Im3D quad strip: 12 vertices (3 quads of 4), indices at 0xd0c470 (18 shorts, set by Func_75af80)
CIm3DVertex gWaterCannonVerts_d0c2c0[12]; // 0xd0c2c0
// a random float in [min, max] (the inline rand() / 32767 helper)
static inline float RandomInRange_75b(float min, float max) {
    float r = rand() / 32767.0;
    return r * (max - min) + min;
}

// name: Android CWaterCannon::Render (draws the stream)
// 0x75b290
// draws the stream: walks the points backwards from the newest, one quad strip (three crossed widths, the first
// facing the camera) per close pair; the first pair whose segment hits the world splashes (two particles, the
// audio entity's splash info) and ends the walk
void CWaterCannon::Render() {
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void*)0);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void*)1);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void*)1);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, (void*)1);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, (void*)0);
    RwRenderStateSet(rwRENDERSTATEALPHATESTFUNCTION, (void*)5);
    RwRenderStateSet(rwRENDERSTATEALPHATESTFUNCTIONREF, (void*)0);
    rand(); // sic: the result is unused
    bool* alive = aPointsUsed;
    short cur = m_nSectionsCount % 32;
    short prev = cur - 1;
    if (prev < 0)
        prev += 32;
    bool haveWidths = false;
    bool splashed = false;
    CVector widths[3];
    for (short k = 0; k < 31; k++) {
        if (splashed)
            break;
        if (alive[cur] && alive[prev]) {
            CVector* a = &m_sectionPoint[cur];
            CVector* b = &m_sectionPoint[prev];
            CVector d = CVector(b->x - a->x, b->y - a->y, b->z - a->z);
            if (d.x * d.x + d.y * d.y + d.z * d.z < 25.0) {
                if (!haveWidths) {
                    CVector dd = d;
                    CVector tmp;
                    widths[0] = (tmp = CrossProduct(dd, gCamera.m_cameraMatrix.up));
                    float len = sqrt(widths[0].x * widths[0].x + widths[0].y * widths[0].y + widths[0].z * widths[0].z);
                    haveWidths = true;
                    float f = 0.05000000074505806 / len;
                    widths[0].x = f * widths[0].x;
                    widths[0].y = widths[0].y * f;
                    widths[0].z = f * widths[0].z;
                    widths[1].x = RandomInRange_75b(0.0f, 1.0f);
                    widths[1].y = RandomInRange_75b(0.0f, 1.0f);
                    widths[1].z = RandomInRange_75b(0.0f, 1.0f);
                    widths[1].Normalise();
                    widths[1].x = widths[1].x * 0.05000000074505806;
                    widths[1].y = widths[1].y * 0.05000000074505806;
                    widths[1].z = widths[1].z * 0.05000000074505806;
                    widths[2].x = RandomInRange_75b(0.0f, 1.0f);
                    widths[2].y = RandomInRange_75b(0.0f, 1.0f);
                    widths[2].z = RandomInRange_75b(0.0f, 1.0f);
                    widths[2].Normalise();
                    widths[2].x = widths[2].x * 0.05000000074505806;
                    widths[2].y = widths[2].y * 0.05000000074505806;
                    widths[2].z = widths[2].z * 0.05000000074505806;
                }
                // the stream widens and fades with the distance from the nozzle
                float scale = k * k * 0.03125 + 3.0;
                unsigned colour = (int)(64.0 - k * 0.03125 * 64.0) << 24 | 200 << 16 | 200 << 8 | 255; // the colour (200, 200, 255)
                for (CIm3DVertex* v = gWaterCannonVerts_d0c2c0; v < &gWaterCannonVerts_d0c2c0[12]; v++)
                    v->color = colour;
                CIm3DVertex* v = gWaterCannonVerts_d0c2c0;
                CVector* w = widths;
                do {
                    float wx = w->x * scale;
                    float wy = w->y * scale;
                    float wz = w->z * scale;
                    v[0].pos.x = a->x - wx;
                    v[0].pos.y = a->y - wy;
                    v[0].pos.z = a->z - wz;
                    v[1].pos.x = a->x + wx;
                    v[1].pos.y = a->y + wy;
                    v[1].pos.z = a->z + wz;
                    v[2].pos.x = b->x - wx;
                    v[2].pos.y = b->y - wy;
                    v[2].pos.z = b->z - wz;
                    v[3].pos.x = b->x + wx;
                    v[3].pos.y = b->y + wy;
                    v[3].pos.z = b->z + wz;
                    v += 4;
                    w++;
                } while (v < &gWaterCannonVerts_d0c2c0[12]);
                CColPoint cp;
                CEntity* hit;
                if (ProcessLineOfSight(b, a, &cp, &hit, true, true, false, false, false, false, false, false)) {
                    CFxPrtMult mult(1.0f, 1.0f, 1.0f, 0.15f, 0.75f, 1.0f, 0.2f);
                    CVector vel;
                    vel.x = cp.normal.x * 3.0;
                    vel.y = cp.normal.y * 3.0;
                    vel.z = cp.normal.z * 3.0;
                    vel.x = RandomInRange_75b(0.2f, 1.8f) * vel.x;
                    vel.y = RandomInRange_75b(0.2f, 1.8f) * vel.y;
                    vel.z = RandomInRange_75b(0.2f, 1.8f) * vel.z;
                    CVector vel2;
                    vel2.x = vel.x * 0.6000000238418579;
                    vel2.y = vel.y * 0.6000000238418579;
                    vel2.z = vel.z * 0.6000000238418579;
                    for (int i = 0; i < 2; i++) {
                        float t = i / (float)(unsigned)(int)(gTimeStep / 50.0 * 1000.0);
                        gFx.prt_watersplash->AddParticle(&cp.point, &vel, t, &mult, -1.0f, 1.2f, 0.6f, false);
                        gFx.prt_smokeII_3_expand->AddParticle(&cp.point, &vel2, t, &mult, -1.0f, 1.2f, 0.6f, false);
                    }
                    m_audio.SetSplashInfo(cp.point, sqrt(vel.x * vel.x + vel.y * vel.y + vel.z * vel.z));
                    splashed = true;
                }
                if (RwIm3DTransform(gWaterCannonVerts_d0c2c0, 12, 0, 0x10)) {
                    RwIm3DRenderIndexedPrimitive(3, gWaterCannonIndexList, 18);
                    RwIm3DEnd();
                }
            }
        }
        cur = prev;
        prev--;
        if (prev < 0)
            prev += 32;
    }
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void*)1);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void*)0);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, (void*)0);
}

// 0x75ba00
// the live points' bounding box, then every ped inside it: each point within sqrt(5) of the ped gives it a
// CEventHitByWaterCannon, a push (move speed towards the point's velocity) and two splash particles; one hit per ped
void CWaterCannon::Func_75ba00() {
    bool* alive = aPointsUsed;
    float minX = 10000.0f;
    float maxX = -10000.0f;
    float maxY = -10000.0f;
    float maxZ = -10000.0f;
    float minY = 10000.0f;
    float minZ = 10000.0f;
    for (short k = 0; k < 32; k++) {
        if (!alive[k])
            continue;
        CVector* p = &m_sectionPoint[k];
        if (minX >= p->x)
            minX = p->x;
        if (p->x >= maxX)
            maxX = p->x;
        if (minY >= p->y)
            minY = p->y;
        if (p->y >= maxY)
            maxY = p->y;
        if (minZ >= p->z)
            minZ = p->z;
        if (p->z >= maxZ)
            maxZ = p->z;
    }
    ObjectPool<CPed>* pool = gPedPool;
    for (int i = pool->size; i;) {
        i--;
        if (pool->flags[i].free)
            continue;
        CPed* ped = ((CPed*)(&pool->objects[i]));
        if (!ped || !(ped->m_flags & 1))
            continue;
        if (minX < PLACEABLE_POS(ped)->x && PLACEABLE_POS(ped)->x < maxX && minY < PLACEABLE_POS(ped)->y &&
            PLACEABLE_POS(ped)->y < maxY && minZ < PLACEABLE_POS(ped)->z && PLACEABLE_POS(ped)->z < maxZ) {
            for (int k = 0; k < 32; k++) {
                if (!alive[k])
                    continue;
                CVector* pt = &m_sectionPoint[k];
                float dist = (pt->x - ped->GetPosition()->x) * (pt->x - ped->GetPosition()->x) +
                             (pt->y - ped->GetPosition()->y) * (pt->y - ped->GetPosition()->y) +
                             (pt->z - ped->GetPosition()->z) * (pt->z - ped->GetPosition()->z);
                if (dist < 5.0f) {
                    CVector* speed = &m_sectionMoveSpeed[k];
                    CEventHitByWaterCannon ev(*pt, *speed);
                    ped->m_intelligence->m_eventGroup.Add(&ev, false);
                    ped->m_nPedFlags &= ~3;
                    CVector force = CVector(0.0f, 0.0f, gTimeStep);
                    ped->ApplyMoveForce(force);
                    float dx = (speed->x * 0.1f - ped->m_vecMoveSpeed.x) * 0.1f;
                    if (0.0f < dx * speed->x)
                        ped->m_vecMoveSpeed.x += dx;
                    float dy = (speed->y * 0.1f - ped->m_vecMoveSpeed.y) * 0.1f;
                    if (dy * speed->y > 0.0f)
                        ped->m_vecMoveSpeed.y += dy;
                    CVector pos = *ped->GetPosition();
                    float ux = ped->m_vecMoveSpeed.x * 0.30000001192092896;
                    float uy = ped->m_vecMoveSpeed.y * 0.30000001192092896;
                    float uz = ped->m_vecMoveSpeed.z * 0.30000001192092896;
                    CVector v1 = CVector(ux, uy, uz);
                    float dx2 = ped->m_vecMoveSpeed.x * -0.30000001192092896;
                    float dy2 = ped->m_vecMoveSpeed.y * -0.30000001192092896;
                    float dz2 = ped->m_vecMoveSpeed.z * -0.30000001192092896;
                    CVector v2 = CVector(dx2 + 0.0f, dy2 + 0.0f, dz2 + 0.5);
                    CFxPrtMult mult(1.0f, 1.0f, 1.0f, 0.6f, 0.75f, 0.0f, 0.2f);
                    gFx.prt_smokeII_3_expand->AddParticle(&pos, &v1, 0.0f, &mult, -1.0f, 1.2f, 0.6f, false);
                    gFx.prt_smokeII_3_expand->AddParticle(&pos, &v2, 0.0f, &mult, -1.0f, 1.2f, 0.6f, false);
                    k = 32; // one hit per ped
                }
            }
        }
    }
}

// the three 0xd0c498 records: audio update, then the active ones
// 0x75bf50
void Func_75bf50() {
    CWaterCannon* r = gWaterCannons;
    int n = 3;
    do {
        r->m_audio.ClearSplashInfo();
        if (r->m_nId)
            r->Render();
        r++;
    } while (--n);
}

extern float gTimeStep;            // 0xc0fd50
// constants and globals read by the three functions below (0x75bf90, 0x75c770, 0x75ce50), by address
CVector* Multiply3x3_MV(CVector* out, CMatrix* m, CVector* v); // 0x5b3260
float __CIatan2();                                           // 0x8547ea
float __CIcos();                                           // 0x854350 (cos, per Core/Matrix.cpp)

// wrap an angle a by whole turns to within half a turn of ref (the asm's two-sided test)
static float WrapAngleNear(float a, float ref) {
    if (a <= ref + 3.1415927410125732) {
        if (a < ref - 3.1415927410125732)
            a += 6.2831854820251465;
    } else {
        a -= 6.2831854820251465;
    }
    return a;
}

// 0x75bf90 draft: heading and speed (+0x94c, +0x950) of the vehicle, then its placement and velocity
// handed to Func_75b160. Player vehicle branch and other-entity branch; constants by address.
// Not matched yet: float ops and the order of the RNG calls are a first pass only.
// 0x75bf90
void CAutomobile::FireTruckControl(CFire* fire) {
    // ret 0x4: one stack argument, written before it is read (the original reuses the slot as a float scratch).
    // The draft below still reads it as its first-pass `dt`.
    float dt = *(float*)&fire;
    if (this != FindPlayerVehicle(-1, false)) {
        if ((m_typeStatus & 0xf8) != 0x18 || dt == 0.0f)
            return;
        CMatrixLink* ref = this->m_matrix;
        float a = atan2(PLACEABLE_POS(this)->x - fire->pos.x, fire->pos.y - PLACEABLE_POS(this)->y);
        float b = ref == 0 ? this->m_placement.heading : atan2(-ref->up.x, ref->up.y);
        a = WrapAngleNear(a, b) - b;
        a = WrapAngleNear(a, this->m_fDoomVerticalRotation);
        float d = a - this->m_fDoomVerticalRotation;
        float step = gTimeStep * 0.009999999776482582;
        if (step <= fabsf(d))
            a = d <= 0.0f ? this->m_fDoomVerticalRotation - step : this->m_fDoomVerticalRotation + step;
        this->m_fDoomVerticalRotation = a;
        this->m_fDoomHorizontalRotation = sinf((float)((float)(gTimeMs & 0xfff) * (double)6.28f * (1.0 / 4096))) * 0.15000000596046448 + 0.0;
    } else {
        unsigned idx = gCamera.m_nActiveCam;
        CVector* fb = &gCamera.m_cams[idx].m_vecFront;
        float fpi = 3.1415927410125732;
        if (gCamera.m_cams[idx].m_nMode == 0x12) {
            CVector v = CVector(fb->x, fb->y, fb->z);
            CVector tmp;
            CVector* pr = (&(tmp = Multiply3x3_VM(v, *this->m_matrix)));
            v = *pr;
            float cur = WrapAngleNear(atan2(-v.x, v.y), this->m_fDoomVerticalRotation);
            float f4 = cur - this->m_fDoomVerticalRotation;
            float f5 = 0.05000000074505806 * gTimeStep;
            float nv = cur;
            if (f4 <= f5) {
                if (f4 < gTimeStep * -0.05000000074505806)
                    nv = this->m_fDoomVerticalRotation - f5;
            } else {
                nv = f5 + this->m_fDoomVerticalRotation;
            }
            this->m_fDoomVerticalRotation = nv;
            float tgt = (this->m_modelIndex == 0x259 ? 0.38397247f : 0.2617994f) + atan2(v.z, sqrt(v.x * v.x + v.y * v.y));
            float df = tgt - this->m_fDoomHorizontalRotation;
            float f6 = 0.019999999552965164 * gTimeStep;
            if (df <= f6) {
                if (gTimeStep * -0.019999999552965164 <= df)
                    this->m_fDoomHorizontalRotation = tgt;
                else
                    this->m_fDoomHorizontalRotation = this->m_fDoomHorizontalRotation - f6;
            } else {
                this->m_fDoomHorizontalRotation = f6 + this->m_fDoomHorizontalRotation;
            }
        } else {
            float ts = gTimeStep;
            this->m_fDoomVerticalRotation = this->m_fDoomVerticalRotation -
                                            ts * 0.05000000074505806 * (float)CPad::GetPad(0)->GetCarGunLeftRight() * 0.0078125;
            ts = gTimeStep;
            this->m_fDoomHorizontalRotation = ts * 0.019999999552965164 * (float)CPad::GetPad(0)->GetCarGunUpDown() * 0.0078125 +
                                              this->m_fDoomHorizontalRotation;
            fpi = 3.1415927410125732;
        }
        float& s94 = this->m_fDoomVerticalRotation;
        if (-3.1415927410125732 <= s94) {
            if (fpi < s94)
                s94 = s94 - 6.2831854820251465;
        } else {
            s94 = s94 + 6.2831854820251465;
        }
        float lo = -0.34906587f, hi = 0.34906587f;
        if (this->m_modelIndex == 0x259) {
            lo = -0.17453294f;
            hi = 0.6108653f;
        }
        float& s95 = this->m_fDoomHorizontalRotation;
        if (lo <= s95) {
            if (hi < s95)
                s95 = hi;
        } else {
            s95 = lo;
        }
        if (CPad::GetPad(0)->GetCarGunFired() == 0)
            return;
    }
    // LAB_0075c49f: the placement / velocity part, for both branches
    CVector pos;
    if (this->m_aCarNodes[20] == 0) {
        CVector a = CVector(0.0f, 1.5f, 1.8f);
        CVector b = CVector(0.0f, 1.5f, 1.8f);
        CVector* r = MultiplyMatrixWithVector(&a, this->m_matrix, &b);
        pos = *r;
    } else {
        RwMatrix* m = RwFrameGetLTM(this->m_aCarNodes[20]);
        pos.x = m->pos.x;
        pos.y = m->pos.y;
        pos.z = m->pos.z;
    }
    float c1 = cos(this->m_fDoomHorizontalRotation);
    float s1 = sin(this->m_fDoomVerticalRotation);
    float x0 = -s1 * c1;
    float c2 = cos(this->m_fDoomVerticalRotation);
    float y0 = c2 * c1;
    float z0 = sin(this->m_fDoomHorizontalRotation);
    CVector dir = CVector(x0, y0, z0);
    CVector rot;
    CVector* pr = Multiply3x3_MV(&rot, this->m_matrix, &dir);
    CVector r = *pr;
    if (this->m_aCarNodes[20] != 0) {
        float f = this->m_modelIndex == 0x259 ? (float)2.0 : (float)1.2000000476837158;
        pos.x = r.x * f + pos.x;
        pos.y = pos.y + r.y * f;
        pos.z = pos.z + f * r.z;
        CVector* p = this->m_matrix == 0 ? this->m_placement.GetPos() : &this->m_matrix->pos;
        CVector d0 = CVector(pos.x - p->x, pos.y - p->y, pos.z - p->z);
        CVector* n = this->GetSpeedAtPoint(&d0, d0); // 0x553ca0 (the result buffer is the point itself)
        pos.x = gTimeStep * n->x + pos.x;
        pos.y = gTimeStep * n->y + pos.y;
        pos.z = gTimeStep * n->z + pos.z;
    }
    float fr = this->m_modelIndex == 0x259 ? 0.4f : 0.5f;
    float bx = this->m_vecMoveSpeed.x;
    float by = this->m_vecMoveSpeed.y;
    float bz = this->m_vecMoveSpeed.z * 0.30000001192092896;
    r.x = bx + fr * r.x;
    r.y = by + r.y * fr;
    r.z = bz + fr * ((float)(rand() & 0xf) * 0.0010000000474974513 + r.z);
    Func_75b160(this, &pos, &r);
}

// 0x75c770 draft: one of the three 0xd0c498 records, particle step (same records as Func_75c8c0 above).
// Returns nothing; the record's active flag (+0) is cleared once no particle is alive.
// 0x75c770
void CWaterCannon::Func_75c770(int frame) {
    bool* alive = aPointsUsed;
    if ((unsigned)m_nCreationTime + 150 < gTimeMs) {
        short& k = m_nSectionsCount;
        k = (k + 1) % 32;
        alive[k] = 0;
    }
    for (short k = 0; k < 32; k++) {
        if (!alive[k])
            continue;
        m_sectionMoveSpeed[k].z = m_sectionMoveSpeed[k].z - gTimeStep * 0.004f;
        float dx = m_sectionMoveSpeed[k].x * gTimeStep, dy = m_sectionMoveSpeed[k].y * gTimeStep,
              dz = m_sectionMoveSpeed[k].z * gTimeStep;
        m_sectionPoint[k].x = m_sectionPoint[k].x + dx;
        m_sectionPoint[k].y = m_sectionPoint[k].y + dy;
        m_sectionPoint[k].z = m_sectionPoint[k].z + dz;
    }
    bool* a = aPointsUsed;
    CVector* p = m_sectionPoint;
    for (short k = 0; k < 32; k++, p++, a++)
        if (*a)
            gFireManager.Extinguish(*p, 2.0f, 0.5f);
    if (((frame + CTimer::m_FrameCounter) & 3) == 0)
        Func_75ba00();
    short k;
    for (k = 0; k < 32; k++)
        if (alive[k])
            break;
    if (k == 32)
        m_nId = 0;
}
// the three 0xd0c498 records (0x3cc): audio service; when active (+0) their 32 particles (pos +0xc,
// velocity +0x18c, alive +0x30c; one more dies every 150 ms) fall and move, put out fires, and the
// record goes inactive once none is alive
// 0x75c8c0
void Func_75c8c0() {
    CWaterCannon* r = gWaterCannons;
    int n = 3;
    int frame = 0;
    do {
        r->m_audio.Service();
        if (r->m_nId != 0) {
            if (gTimeMs > (unsigned int)r->m_nCreationTime + 150) {
                short& k = r->m_nSectionsCount;
                k = (k + 1) % 32;
                r->aPointsUsed[k] = 0;
            }
            float ts = gTimeStep;
            bool* alive = r->aPointsUsed;
            CVector* pos = r->m_sectionPoint;
            CVector* vel = r->m_sectionMoveSpeed;
            for (short k = 0; k < 32; k++, pos++, vel++) {
                if (!alive[k])
                    continue;
                vel->z = vel->z - ts * 0.004f;
                float dx = vel->x * ts, dy = vel->y * ts, dz = vel->z * ts;
                pos->x = pos->x + dx;
                pos->y = pos->y + dy;
                pos->z = pos->z + dz;
            }
            CVector* p = r->m_sectionPoint;
            bool* a = r->aPointsUsed;
            for (short k = 0; k < 32; k++, p++, a++)
                if (*a)
                    gFireManager.Extinguish(*p, 2.0f, 0.5f);
            if (((frame + CTimer::m_FrameCounter) & 3) == 0)
                r->Func_75ba00();
            short k;
            for (k = 0; k < 32; k++)
                if (r->aPointsUsed[k])
                    break;
            if (k == 32)
                r->m_nId = 0;
        }
        frame++;
        r++;
    } while (--n);
}

// name: Android CWeather::Init
// 0x75cad0
void InitWeather() {
    gInterp = 0.0f;
    gRain = 0.0f;
    gNewWeather = 0;
    gSandstorm = 0.0f;
    gInTunnelness = 0.0f;
    gOldWeather = 0;
    gWeatherRegion = 0;
    gWeatherCycleIndex = 0;
    gForcedWeatherType = -1;
    gWhenToPlayLightningSound = 0;
    gScriptsForceRain = 0;
    gNumRainStreaks = 0;
    gLightningStartX = 0;
    gLightningStartY = 0;
    gStreamAfterRainTimer = 0;
}

// forces weather type t now (forced, old and new)
// 0x75cb40
void Func_75cb40(short a0) { gForcedWeatherType = a0; }

// 0x75cb50
void ForceWeatherNow(short t) {
    gForcedWeatherType = t;
    gOldWeather = t;
    gNewWeather = t;
}

// 0x75cb70
void ReleaseWeather() { gForcedWeatherType = -1; }

// names: Android WeatherTypesListDefault / LA / SF / Vegas / Desert (same data)
signed char gWeatherTypesListDefault[0x40] = {13, 13, 13, 13, 13, 13, 13, 13, 14, 15, 9, 9, 15, 14, 13, 14, 14, 13, 13, 13, 13, 14, 14, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 14, 14, 14, 14, 14, 14, 15, 9, 9, 15, 16, 16, 16, 16, 15, 14, 14, 14, 14, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13}; // 0x94d570 (region 0 and any other)
signed char gWeatherTypesListLA[0x40] = {2, 2, 0, 0, 0, 2, 2, 2, 3, 0, 3, 2, 0, 0, 3, 3, 3, 4, 4, 0, 0, 1, 1, 0, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 2, 2, 3, 3, 0, 0, 16, 0, 4, 1, 1, 1, 1, 0, 0, 2, 2, 2, 2, 2, 2, 2, 2, 2}; // 0x94d5b0
signed char gWeatherTypesListSF[0x40] = {5, 5, 5, 5, 5, 7, 7, 9, 9, 7, 5, 5, 5, 5, 5, 7, 7, 7, 8, 8, 7, 7, 5, 5, 5, 5, 6, 6, 5, 7, 9, 9, 7, 5, 5, 7, 5, 5, 6, 6, 5, 5, 5, 7, 7, 8, 8, 7, 7, 9, 9, 5, 5, 6, 6, 6, 5, 5, 6, 7, 7, 6, 6, 5}; // 0x94d5f0
signed char gWeatherTypesListVegas[0x40] = {11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 10, 10, 10, 10, 10, 11, 11, 11, 11, 11, 11, 11, 11, 11, 10, 11, 11, 11, 11, 10, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 10, 10, 12, 12, 10, 12, 10, 10}; // 0x94d630
signed char gWeatherTypesListDesert[0x40] = {17, 17, 17, 19, 19, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 18, 18, 18, 18, 18, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 19, 19, 19, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 18, 18, 18, 17, 17, 17, 17, 17, 17, 17, 19, 19, 19, 17}; // 0x94d670
signed char* Func_75cb80(); // 0x75cb80 the weather cycle of the current region (WeatherCycle.cpp)

// 0x75cbf0
// True if weather type `weather` is in the cycle window [index, index + a] (wrapping over 0x40 entries).
bool ForecastWeather(int weather, int a) {
    int step = 0;
    if (a >= 0) {
        signed char* cycle = Func_75cb80();
        do {
            if (cycle[(gWeatherCycleIndex + step) % 64] == weather)
                return true;
            ++step;
        } while (step <= a);
    }
    return false;
}

// ---- Weather state update (0x75d000, 0x75dcf0, 0x75df20). Globals by address; placeholder names.
extern float gTimeStep;                                                                                // 0xc0fd50
extern unsigned short gClockSeconds;                                                                   // 0xbfd4c4 (read as a byte below)
extern unsigned char gClockMinutes;                                                                    // 0xbfd4c6
extern unsigned char gClockHours;                                                                      // 0xbfd4c7
extern char gCutsceneRunning;                                                                                  // 0xbd6f3d
extern char gSnapShotActive;                                                                                  // 0xce94eb
extern short gForcedWeatherType;                                                                                 // 0xd0d068
extern int gWeatherCycleIndex;                                                                         // 0xd0d060
extern float gInterp;                                                                                  // 0xd0d05c
unsigned char gLightningBurst_d0d002; // 0xd0d002
unsigned gLightningStartTime_d0d010; // 0xd0d010
unsigned gLightningFlashLength; // 0xd0d018 (int view)
unsigned gLightningStartFrame_d0d01c; // 0xd0d01c
extern float g_d0cffc, gWetRoads_72f, gHeatHazeTcAmount_d0d028, gHeatHazeTc_d0d02c, gSunGlare, gRainbow_d0d034, gWaterWobble, gWind_d0d03c, gWind; // see below
extern float gSandstorm, gWeatherC_d0d048, gLowFog, gWeatherA, gWeatherB, gWetRoads, gRain, gUnderWaterness, gInTunnelness;
extern float gWaterFogDensity_d0d088;
float g_d0d0c8; // 0xd0d0c8
char g_d0d0f8;  // 0xd0d0f8
float g_d0d0fc; // 0xd0d0fc
float g_d0d100; // 0xd0d100
int g_d0d078; // 0xd0d078
extern int gStreamAfterRainTimer; // 0x94d56c
float gWindPerType_94d510[23] = {0.0f, 0.25f, 0.0f, 0.2f, 0.7f, 0.25f, 0.0f, 0.7f, 1.0f, 0.0f, 0.2f, 0.0f, 0.4f, 0.0f, 0.3f, 0.7f, 1.0f, 0.0f, 0.3f, 1.5f}; // 0x94d510
float gWindTable_94d7b0[16] = {0.5f, -0.3f, 0.8f, 0.0f, -0.4f, -0.8f, 0.3f, -0.1f, -0.9f, -0.5f, 0.7f, 0.7f, 0.3f, 0.7f, 0.0f, -0.5f}; // 0x94d7b0
float gWindScaleTable_94d770[16] = {1.0f, 0.5f, 1.0f, 0.2f, 0.4f, 1.0f, 1.0f, 1.0f, 1.0f, 0.8f, 0.0f, 1.0f, 1.0f, 0.7f, 1.0f, 1.0f}; // 0x94d770
int gSandHourFrom_94d204 = 10; // 0x94d204
int gSandHourTo_94d208 = 19; // 0x94d208
float gSandIn_94d20c = 0.05f; // 0x94d20c
float gSandOut_94d210 = 0.5f; // 0x94d210
unsigned gLastMinute_94d7f0 = 0xffffffff; // 0x94d7f0
extern float gSunDirs[16][3]; // 0xc0fc58 (TimeCycle: sun direction per time-cycle index)
unsigned g_d0d0f4; // 0xd0d0f4 (static guards)
CVector gStaticA_d0d0e8; // 0xd0d0e8
CVector gStaticB_d0d0dc; // 0xd0d0dc
extern CAEWeatherAudioEntity gWeatherAudio_94d6c8; // 0x94d6c8
void SetWeatherRegion_75cc60(CVector* p);             // 0x75cc60
signed char* Func_75cb80();                           // 0x75cb80 the weather cycle of the current region
void Func_75ce50();                                   // 0x75ce50
float DistToLine(const CVector* a, const CVector* b, const CVector* p); // 0x415cd0
__declspec(noinline) bool WheelEffectsInterior();     // 0x7608d0 (above)
__declspec(noinline) bool PlayerNoRain();             // 0x7608e0 (above)
static inline CVector* CamPos_75d() { return gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos(); }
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

// 0x75ce50 draft: one fx particle at a point near the camera's weather-region target, drifting with the wind.
// The prt object is set up on the stack; which fx system (gFx.prt_splash) gets the particle is a guess (ecx not recovered).
// 0x75ce50
void Func_75ce50() {
    CFxPrtMult prt(0.67f, 0.65f, 0.55f, 0.25f, 1.0f, 0.0f, 0.2f); // the original constructs it by its ctor (0x4b2990), not SetUp
    float* pf = gCamera.m_matrix == 0 ? (&gCamera.m_placement.x) : &gCamera.m_matrix->pos.x;
    float px = pf[0] + gCamera.m_cameraMatrix.up.x * 10.0;
    float py = 10.0 * gCamera.m_cameraMatrix.up.y + pf[1];
    float pz = pf[2];
    CVector pos;
    pos.x = px + ((float)rand() / 32767.0 * 40.0 - 20.0);
    pos.y = py + ((float)rand() / 32767.0 * 40.0 - 20.0);
    pos.z = pz + ((float)rand() / 32767.0 * 7.0 - 2.0);
    float s = 25.0;
    CVector vel = CVector(gWindDir.x * s, gWindDir.y * s, gWindDir.z * s);
    gFx.prt_splash->AddParticle(&pos, &vel, 0.0f, &prt, -1.0f, 1.2f, 0.6f, false);
}
float RandomFloat(float lo, float hi); // 0x41cc40
float gWindScale_94d76c = 1.0f; // 0x94d76c
// rain splashes and lightning around the camera when it rains outdoors (state part; the particle
// part is not written yet)
// 0x75d000
void Func_75d000() {
    if (WheelEffectsInterior() || PlayerNoRain() || !(0.0f >= gUnderWaterness) || gCurrArea != 0)
        return;
    if (FindPlayerPed(-1) && FindPlayerPed(-1)->m_areaCode)
        return;
    if (PLACEABLE_POS(&gCamera)->z > 900.0)
        return;
    if (gCamera.GetLookingLRBFirstPerson()) {
        CVehicle* v = FindPlayerVehicle(-1, false);
        if (v && v->CarHasRoof())
            return;
    }
    if (gRain > 0.0f) {
        g_d0d078 = 1;
        gStreamAfterRainTimer = 800;
    } else if (g_d0d078) {
        if (gStreamAfterRainTimer > 0)
            gStreamAfterRainTimer--;
        else {
            g_d0d078 = 0;
            gStreamAfterRainTimer = 800;
        }
    }
    if (1.01f < gWind && !WheelEffectsInterior() && !PlayerNoRain() && !(0.0f < gUnderWaterness))
        Func_75ce50();
    if (!(gRain > 0.1f) && g_d0d0c8 == 0.0f)
        return;
    float rain = gRain;
    int n = (int)(rain * 5.0);
    float r = (float)(rain * 10.0);
    float radius = 40.0 > r ? 40.0f : r;
    int per = 15 - (int)(rain * -2.0);
    if (n > 0) {
        float half = (float)(radius * 0.5);
        float top = (float)(40.0 + 0.0);
        for (int i = n; i != 0; i--) {
            CFxPrtMult prt(1.0f, 1.0f, 1.0f, 0.25f, 0.02f, 0.0f, 0.03f); // the ctor (0x4b2990), on the stack
            CVector vel;
            vel.x = vel.y = vel.z = 0.0f;
            float d = RandomFloat(0.0f, half);
            unsigned short rr = (unsigned short)rand();
            float a;
            if (rr & 1)
                a = (float)((rand() & 0xff) * 0.024531250819563866);
            else
                a = (float)(((rr & 0xff) - 128) * 0.0062500000931322575 + gCamera.Orientation);
            float x = sinf(a) * d + PLACEABLE_POS(&gCamera)->x;
            float y = cosf(a) * d + PLACEABLE_POS(&gCamera)->y;
            CVector pt;
            pt.x = x + 0.0f;
            pt.y = 0.0f + y;
            pt.z = top;
            CColPoint cp;
            CEntity* hit;
            if (!ProcessVerticalLine(&pt, -40.0f, &cp, &hit, true, false, false, false, true, false, 0))
                continue;
            float z = (float)(cp.point.z + 0.1f);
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
                gFx.prt_splash->AddParticle(&p, &vel, 0.0f, &prt, -1.0f, 1.2f, 0.6f, 0);
            }
        }
    }
    float target = (float)(rain * 0.2f);
    if (target > g_d0d0c8)
        g_d0d0c8 = (float)(g_d0d0c8 + 0.0024999999441206455);
    if (target < g_d0d0c8)
        g_d0d0c8 = (float)(g_d0d0c8 - 0.0024999999441206455);
    if (g_d0d0c8 < 0.0)
        g_d0d0c8 = 0.0f;
    float m = g_d0d0c8 * gWindScale_94d76c;
    g_d0d0c8 = 1.0f < m ? 1.0f : m;
    CFxPrtMult prt(0.9f, 0.9f, 1.0f, g_d0d0c8, 1.0f, 0.0f, 0.2f); // the ctor (0x4b2990), on the stack
    CVector c = *PLACEABLE_POS(&gCamera);
    CVector p;
    p.x = (float)(gCamera.m_cameraMatrix.up.x * 10.0 + c.x);
    p.y = (float)(gCamera.m_cameraMatrix.up.y * 10.0) + c.y;
    p.z = c.z;
    p.x = RandomFloat(-20.0f, 20.0f) + p.x;
    p.y = RandomFloat(-20.0f, 20.0f) + p.y;
    p.z = RandomFloat(-2.0f, 5.0f) + p.z;
    CVector vel;
    vel.x = (float)(gWindDir.x * 15.0);
    vel.y = (float)(gWindDir.y * 15.0);
    vel.z = (float)(gWindDir.z * 15.0);
    gFx.prt_sand2->AddParticle(&p, &vel, 0.0f, &prt, -1.0f, 1.2f, 0.6f, 0);
}

extern int gFogReduction;                   // 0xc0d060
extern int gNumRainStreaks;            // 0xd0d004
int* gStreakX_d0d0d8; // 0xd0d0d8
int* gStreakY_d0d0d4; // 0xd0d0d4
int* gStreakZ_d0d0d0; // 0xd0d0d0
unsigned char* gStreakA_d0d0cc; // 0xd0d0cc
void* operator_new_852ef2(unsigned n);        // 0x852ef2 (allocation)
int RandomRange(int lo, int hi);       // 0x407320
static inline float Rnd_75d() { return (float)(rand() / 32767.0); }
// up to 32 rain streaks (integer positions near the camera, respawned when faded, too far or below 0)
// drawn as lines blown by the wind, while it rains outdoors below 900
// 0x75d610
void RenderRainStreaks() {
    if (gCodePause)
        return;
    double k = (64.0 - gFogReduction) * 0.015625;
    int target = (int)(k * (int)(gRain * 110.0));
    int n = gNumRainStreaks;
    if (n < target)
        n++;
    else if (n > target)
        n--;
    n = n < 0 ? 0 : n;
    gNumRainStreaks = n;
    if (n == 0 || WheelEffectsInterior() || PlayerNoRain() || 0.0f < gUnderWaterness || gCurrArea != 0)
        return;
    if (PLACEABLE_POS(&gCamera)->z > 900.0)
        return;
    gNumTempIndices = 0;
    gNumTempVerts = 0;
    if (!gStreakX_d0d0d8) {
        gStreakY_d0d0d4 = (int*)operator_new_852ef2(0x80);
        gStreakX_d0d0d8 = (int*)operator_new_852ef2(0x80);
        gStreakZ_d0d0d0 = (int*)operator_new_852ef2(0x80);
        gStreakA_d0d0cc = (unsigned char*)operator_new_852ef2(0x20);
        for (int i = 0; i < 32; i++) {
            gStreakY_d0d0d4[i] = 0;
            gStreakX_d0d0d8[i] = 0;
            gStreakZ_d0d0d0[i] = 0;
            gStreakA_d0d0cc[i] = (unsigned char)(int)(gNumRainStreaks * 0.6000000238418579);
        }
    }
    for (int i = 0; i < 32; i++) {
        CVector* c = PLACEABLE_POS(&gCamera);
        CVector d;
        d.x = (float)gStreakX_d0d0d8[i] - c->x;
        d.y = (float)gStreakY_d0d0d4[i] - c->y;
        float zf = (float)gStreakZ_d0d0d0[i];
        d.z = zf - c->z;
        if (gStreakA_d0d0cc[i] == 0 || !(0.0f < zf) || d.Magnitude() > 8.0f) {
            c = PLACEABLE_POS(&gCamera);
            float r = Rnd_75d();
            r = (float)(r * 5.0 - 2.5);
            gStreakX_d0d0d8[i] = (int)(gCamera.m_cameraMatrix.up.x * 6.0 + c->x + r);
            c = PLACEABLE_POS(&gCamera);
            r = Rnd_75d();
            double b = gCamera.m_cameraMatrix.up.y * 6.0 + c->y;
            r = (float)(r * 5.0 - 2.5);
            gStreakY_d0d0d4[i] = (int)(b + r);
            c = PLACEABLE_POS(&gCamera);
            r = Rnd_75d();
            b = gCamera.m_cameraMatrix.up.z * 6.0 + c->z;
            r = (float)(r * 5.0 - 2.5);
            gStreakZ_d0d0d0[i] = (int)(b + r);
            gStreakA_d0d0cc[i] = (unsigned char)(int)(gNumRainStreaks * 0.6000000238418579);
        }
        float f = (i & 1) ? (float)(gWind * 0.1f) : (float)(gRain * 0.1f * gWind);
        float bx = (float)gStreakX_d0d0d8[i] - gWindDir.x * f;
        float by = (float)gStreakY_d0d0d4[i] - gWindDir.y * f;
        float bz = (float)gStreakZ_d0d0d0[i] - f * gWindDir.z;
        float r0 = Rnd_75d();
        gTempIndices[gNumTempIndices] = (unsigned short)gNumTempVerts;
        gTempIndices[gNumTempIndices + 1] = (unsigned short)(gNumTempVerts + 1);
        float jx = (float)(Rnd_75d() * 0.4000000059604645 - 0.20000000298023224);
        float jy = (float)(Rnd_75d() * 0.4000000059604645 - 0.20000000298023224);
        float jz = (float)(Rnd_75d() * 0.20000000298023224 - 0.1f);
        CIm3DVertex* v = &gTempVerts[gNumTempVerts];
        v[0].color = gStreakA_d0d0cc[i] << 24 | 0xd2d2e6;
        v[0].pos.x = (float)gStreakX_d0d0d8[i] + jx;
        v[0].pos.y = (float)gStreakY_d0d0d4[i] + jy;
        v[0].pos.z = (float)gStreakZ_d0d0d0[i] + jz;
        v[1].color = gStreakA_d0d0cc[i] << 23 | 0xd2d2e6;
        gNumTempIndices += 2;
        gNumTempVerts += 2;
        v[1].pos.x = jx + bx;
        v[1].pos.y = jy + by;
        float t = (float)(r0 * 0.3999999985098839 + 0.1f);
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
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(8, (void*)0);
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(6, (void*)1);
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(0xe, (void*)0);
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(0x10, (void*)1);
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(10, (void*)5);
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(0xb, (void*)6);
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(0xc, (void*)1);
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(1, (void*)0);
        if (RwIm3DTransform(gTempVerts, gNumTempVerts, 0, 8)) {
            RwIm3DRenderIndexedPrimitive(1, gTempIndices, gNumTempIndices);
            RwIm3DEnd();
        }
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(8, (void*)1);
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(6, (void*)1);
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(10, (void*)5);
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(0xb, (void*)6);
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(0xe, (void*)0);
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(0xc, (void*)0);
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
        gCamera.GetForward(&fwd);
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
    float diff = target - gInTunnelness;
    float step = gTimeStep * 0.01f;
    if (step > fabsf(diff))
        gInTunnelness = target;
    else if (0.0f < diff)
        gInTunnelness += step;
    else
        gInTunnelness -= step;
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
// name: Android CWeather::Update
// 0x75df20
void UpdateWeather() {
    if (!(CTimer::m_FrameCounter & 0xf))
        SetWeatherRegion_75cc60(0);
    if (gReplayMode != 1) {
        float interp = (float)((gClockMinutes + (unsigned char)gClockSeconds / 60.0) / 60.0);
        if (gInterp > interp) {
            SetWeatherRegion_75cc60(0);
            gOldWeather = gNewWeather;
            if (gForcedWeatherType < 0) {
                if (CamPos_75d()->z < 950.0) {
                    gWeatherCycleIndex = (gWeatherCycleIndex + 1) % 64;
                    gNewWeather = Func_75cb80()[gWeatherCycleIndex];
                }
            } else
                gNewWeather = gForcedWeatherType;
        }
        gInterp = interp;
    }
    short oldT = gOldWeather, newT = gNewWeather;
    float interp = gInterp;

    // lightning
    if (IsType_75d(newT, 16, 8) && IsType_75d(oldT, 16, 8) && !WheelEffectsInterior() && !PlayerNoRain() && !(0.0f < gUnderWaterness) &&
        gCurrArea == 0) {
        if (gLightningBurst_d0d002) {
            if ((rand() & 0xff) < 24) {
                unsigned n = CTimer::m_FrameCounter - gLightningStartFrame_d0d01c;
                gLightningBurst_d0d002 = 0;
                unsigned len = 20;
                if (n <= 20)
                    len = n;
                gLightningFlashLength = len;
                gWhenToPlayLightningSound = (20 - len) * 150 + gTimeMs;
                gLightningFlash = 0;
            } else if (gTimeMs - gLightningStartTime_d0d010 > 50) {
                unsigned char old = gLightningFlash;
                gLightningFlash = rand() & 1;
                if (old != gLightningFlash)
                    gLightningStartTime_d0d010 = gTimeMs;
            }
        } else if ((rand() & 0xffff) < 200) {
            gLightningBurst_d0d002 = 1;
            gLightningStartFrame_d0d01c = CTimer::m_FrameCounter;
            gLightningFlash = 1;
            gLightningStartTime_d0d010 = gTimeMs;
        } else
            gLightningFlash = 0;
    } else {
        gLightningFlash = 0;
        gLightningBurst_d0d002 = 0;
    }
    if ((unsigned int)gWhenToPlayLightningSound && gTimeMs > (unsigned int)gWhenToPlayLightningSound) {
        gWeatherAudio_94d6c8.Func_511fc0(0x8d);
        CPad::GetPad(0)->StartShake(gLightningFlashLength * 40 + 100, (unsigned char)((gLightningFlashLength + 40) * 2), 0);
        gWhenToPlayLightningSound = 0;
    }

    // rain (8, 16) and the 0x13 type, moved towards with a frame-rate step
    if (IsType_75d(oldT, 16, 8))
        gWetRoads = IsType_75d(newT, 16, 8) ? 1.0f : 1.0f - interp;
    else
        gWetRoads = IsType_75d(newT, 16, 8) ? interp : 0.0f;
    float t = 0.0f;
    if (IsType_75d(newT, 16, 8))
        t = interp;
    if (IsType_75d(oldT, 16, 8))
        t = 1.0f - interp + t;
    float wobble = (float)((gTimeMs >> 13 & 3) * 0.1f + 0.7f);
    t = t * wobble;
    float step = (float)(gTimeStep * 0.005f);
    gRain = MoveTowards_75d(gRain, t, step);
    t = 0.0f;
    if (newT == 0x13)
        t = interp;
    if (oldT == 0x13)
        t = 1.0f - interp + t;
    t = t * wobble;
    gSandstorm = MoveTowards_75d(gSandstorm, t, step);

    gWeatherB = IsSunnyish_75d(oldT) ? 0.0f : 1.0f - interp;
    if (!IsSunnyish_75d(newT))
        gWeatherB += interp;
    gWeatherA = IsType_75d(oldT, 9, 0x13) ? 1.0f - interp : 0.0f;
    if (IsType_75d(newT, 9, 0x13))
        gWeatherA += interp;
    gLowFog = oldT == 9 ? 1.0f - interp : 0.0f;
    if (newT == 9)
        gLowFog += interp;
    gWeatherC_d0d048 = IsGroup0_75d(oldT) ? 1.0f - interp : 0.0f;
    if (IsGroup0_75d(newT))
        gWeatherC_d0d048 += interp;
    if ((oldT == 4 || oldT == 15 || oldT == 12 || oldT == 7) && IsGroup1_75d(newT) && interp < 0.5f &&
        (unsigned char)(gClockHours - 7) <= 13) {
        float a = interp - 0.25;
        if (a < 0.0f)
            a = -a;
        gRainbow_d0d034 = 1.0f - a * 4.0;
    } else
        gRainbow_d0d034 = 0.0f;
    gSunGlare = IsSunnyish_75d(oldT) ? 1.0f - interp : 0.0f;
    if (IsSunnyish_75d(newT))
        gSunGlare += interp;
    if (0.0f < gSunGlare) {
        float w = gSunDirs[gTimeCycleIndex][2]; // the sun's height
        float f = w * 7.0;
        if (1.0 < w * 7.0)
            f = 1.0f;
        gSunGlare = f * gSunGlare;
        float c = gSunGlare < 0.0f ? 0.0f : gSunGlare;
        if (c > 1.0f)
            gSunGlare = 1.0f;
        else if (gSunGlare < 0.0f)
            gSunGlare = 0.0f;
        if (!gSnapShotActive)
            gSunGlare = gSunGlare * (1.0f - (rand() & 0x1f) * 0.007f);
    }

    // sandstorm (types 18 17 11 0) fading in during the configured hours
    if (oldT == 0x12 || oldT == 0x11 || oldT == 0xb || oldT == 0)
        gHeatHazeTc_d0d02c = 1.0f - interp;
    else
        gHeatHazeTc_d0d02c = 0.0f;
    if (newT == 0x12 || newT == 0x11 || newT == 0xb || newT == 0)
        gHeatHazeTc_d0d02c += interp;
    if (0.0f < gHeatHazeTc_d0d02c) {
        unsigned minute = gClockMinutes;
        int hour = gClockHours;
        bool minuteChanged = minute != gLastMinute_94d7f0;
        gHeatHazeTcAmount_d0d028 = 0.0f;
        float amount = gSandIn_94d20c;
        bool fadeIn = hour >= gSandHourFrom_94d204 && hour < gSandHourTo_94d208;
        bool out = hour >= gSandHourTo_94d208;
        if (gCurrArea == 0) {
            gHeatHazeTcAmount_d0d028 = 0.0f;
            CPlayerPed* ped = FindPlayerPed(-1);
            if (ped->m_areaCode || WheelEffectsInterior() || PlayerNoRain()) {
                amount = gSandOut_94d210;
                out = true;
            } else {
                if (fadeIn) {
                    if (minuteChanged)
                        g_d0d100 += gSandIn_94d20c;
                    if (1.0f < g_d0d100)
                        g_d0d100 = 1.0f;
                    gHeatHazeTcAmount_d0d028 = g_d0d100;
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
            gHeatHazeTcAmount_d0d028 = g_d0d100;
        }
        gHeatHazeTcAmount_d0d028 = gHeatHazeTcAmount_d0d028 * gHeatHazeTc_d0d02c;
        gLastMinute_94d7f0 = minute;
    }

    // heat haze from 0xc0f740 (percent), latched above 94 until it falls to 0
    gWaterFogDensity_d0d088 = 0.0f;
    float heat = gCurColours.field_a0_32 / 100.0;
    if (gCurColours.field_a0_32 == 0 || gCurColours.field_a0_32 < 0x5f) {
        if (gCurColours.field_a0_32 == 0)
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
        float h = g_d0d0fc * 1.4f;
        if (0.0f <= h) {
            gWaterFogDensity_d0d088 = h;
            if (1.0f < h)
                gWaterFogDensity_d0d088 = 1.0f;
        }
    }

    // wind
    gWind = (1.0f - interp) * gWindPerType_94d510[oldT] + gWindPerType_94d510[newT] * interp;
    gWind_d0d03c = gWind;
    if (1.0f < gWind)
        gWind_d0d03c = 1.0f;
    unsigned time = gTimeMs;
    gWindDir.x = (float)(gWind_d0d03c * 0.7f);
    gWindDir.y = gWindDir.x;
    {
        unsigned i = time >> 10 & 0xf;
        float x = (float)((time & 0x3ff) * 0.0009765625);
        x = (x * PI);
        float c = cosf(x);
        float f = (float)(0.5 - c * 0.5);
        float g = 1.0f - f;
        float s = (float)(gWind_d0d03c * 0.4f);
        gWindDir.x = (gWindTable_94d7b0[i] * g + gWindTable_94d7b0[(i + 1) & 0xf] * f) * s + gWindDir.x;
        gWindDir.y = gWindDir.y + (gWindTable_94d7b0[(i + 3) & 0xf] * g + gWindTable_94d7b0[(i + 4) & 0xf] * f) * s;
        gWindDir.z = (float)(0.2f * gWind_d0d03c * (gWindTable_94d7b0[(i + 7) & 0xf] * f + gWindTable_94d7b0[(i + 6) & 0xf] * g) + 0.0);
        float strong = (float)(0.4f * (gWind_d0d03c - 0.5));
        if (0.0f < strong) {
            unsigned j = time >> 8 & 0xf;
            float a = (float)((time & 0xff) * 0.00390625);
            float b = 1.0f - a;
            gWindDir.x = (gWindTable_94d7b0[j] * b + gWindTable_94d7b0[(j + 1) & 0xf] * a) * strong + gWindDir.x;
            gWindDir.y = (gWindTable_94d7b0[(j + 3) & 0xf] * b + gWindTable_94d7b0[(j + 4) & 0xf] * a) * strong + gWindDir.y;
            gWindDir.z = (b * gWindTable_94d7b0[(j + 6) & 0xf] + gWindTable_94d7b0[(j + 7) & 0xf] * a) * strong + gWindDir.z;
        }
        unsigned k = time >> 11 & 0xf;
        float y = (float)((time & 0x7ff) * 0.00048828125);
        y = (y * PI);
        float c2 = cosf(y);
        float f2 = (float)(0.5 - c2 * 0.5);
        float m = (1.0f - f2) * gWindScaleTable_94d770[k] + gWindScaleTable_94d770[(k + 1) & 0xf] * f2;
        gWindDir.x = m * gWindDir.x;
        gWindDir.y = m * gWindDir.y;
        gWindDir.z = m * gWindDir.z;
    }
    gWaterWobble = (float)(gWind_d0d03c + 0.3f);
    if (1.0f < gWaterWobble)
        gWaterWobble = 1.0f;
    {
        float lim = 1.0f - gUnderWaterness;
        if (gRain < lim)
            lim = gRain;
        gRain = lim;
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
        float m = gRain;
        if (gRain < gWeatherA)
            m = gWeatherA;
        if (!(m <= 1.0f))
            gWetRoads_72f = 1.0f;
        else
            gWetRoads_72f = gRain < gWeatherA ? gWeatherA : gRain;
    }
    if (!(gWetRoads < g_d0cffc))
        g_d0cffc = gWetRoads;
    if (!(gWeatherA < g_d0cffc))
        g_d0cffc = gWeatherA;
    if (!(gRain < g_d0cffc))
        g_d0cffc = gRain;

    Func_75d000();
    bool sheltered = false;
    if ((&FindPlayerPed(-1)->m_intelligence->m_TaskMgr)->GetSimplestActiveTask() &&
        (&FindPlayerPed(-1)->m_intelligence->m_TaskMgr)->GetSimplestActiveTask()->GetTaskType() == 0xfe)
        sheltered = true;
    if (IsSunnyish_75d(gNewWeather) && gCurrArea == 0 && gCutsceneRunning == 0 && !(CTimer::m_FrameCounter & 7) && sheltered)
        FindPlayerPed(-1); // sic: result unused
    Func_75dcf0();
    gWeatherAudio_94d6c8.Func_510a00();
}

int gNumWindModifiers; // 0xd0d108 name: Android CWindModifiers::Number
// the push of the type-1 wind sources (within 40 vertically of z + 15, 50 around; fading from 20)
// added to *dx / *dy with a little noise; false when none applies
// name: Android CWindModifiers::FindWindModifier(CVector, float*, float*)
// 0x75efd0
bool FindWindModifier(CVector pos, float* dx, float* dy) {
    float oy = 0.0f;
    bool found = false;
    float ox = 0.0f;
    for (int i = 0; i < gNumWindModifiers; i++) {
        tWindModifier* w = &gWindModifiers_d0d110[i];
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
        float k = (float)(f1 * 0.2f * sv);
        ox = k * ddx / dist;
        oy = k * ddy / dist;
    }
    if (!found)
        return false;
    float r = (float)(((rand() & 0x1f) - 16) * 0.0005000000237487257 + 1.0);
    *dx = r * ox + *dx;
    *dy = r * oy + *dy;
    return true;
}

// ---- 0x75f180: every grid cell covered by the convex hull of n points (x, y pairs), row by row,
// passed to cb(x, y); cells queued in 0xd0d250/0xd0d260 that the scan did not reach are passed at
// the end. Gift-wrapping hull (at most 5 points), then a scan between the left and right edges.
float GetATanOfXY(float x, float y); // 0x54cbd0
int gExtraCellsY_d0d250[4]; // 0xd0d250
int gExtraCellsX_d0d260[4]; // 0xd0d260
int gNumExtraCells_d0d270; // 0xd0d270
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
                a = (a + TWO_PI);
            while (a >= TWO_PI) // a NaN leaves the loop (the original's test)
                a = (a - TWO_PI);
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
        if (dR >= 0.0f && xMax < Fl_75f(xR))
            xMax = Fl_75f(xR);
    }
    for (; y <= yEnd;) {
        for (int x = xMin; x <= xMax; x++) {
            cb(x, y);
            for (int i = 0; i < gNumExtraCells_d0d270; i++)
                if (x == gExtraCellsX_d0d260[i] && y == gExtraCellsY_d0d250[i]) {
                    int last = gNumExtraCells_d0d270 - 1;
                    if (i < last) {
                        // the original copies inline (no memmove call): shift both arrays down over slot i
                        for (int k = i; k < last; k++) {
                            gExtraCellsY_d0d250[k] = gExtraCellsY_d0d250[k + 1];
                            gExtraCellsX_d0d260[k] = gExtraCellsX_d0d260[k + 1];
                        }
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

int gNumCullZones; // 0xd13780
// 0x75fe80
void Func_75fe80() {
    gNumCullZones = 0;
    g_d13770 = 0;
    gUnderWaterFlags_75d = 0;
}

// Cull zones: a parallelogram (corner, two edge vectors * 2 as shorts), z range and flags.
// Plain zones (0x12) at 0xd0dc08 (count 0xd13780), tunnel / mirror-attribute zones (0x12) at 0xd0d938
// (count 0xd13778), mirror zones (0x18) at 0xd0d278 (count 0xd1377c). Fields by offset.
CCullZone gCullZones_d0dc08[1300]; // 0xd0dc08 1300 entries: gap to next global 0xd13770 = 23400 = 1300 * 0x12
extern int gNumCullZones;                     // 0xd13780
CCullZone gAttribZones_d0d938[40]; // 0xd0d938 40 entries: gap to 0xd0dc08 = 720 = 40 * 0x12
int gNumAttribZones_d13778; // 0xd13778
CCullZoneReflection gMirrorZones_d0d278[72]; // 0xd0d278 72 entries: gap to 0xd0d938 = 1728 = 72 * 0x18
int gNumMirrorZones_d1377c; // 0xd1377c
// 0x75ff20 target: ?Func_75ff20@CCullZone@@QAEXPAUCVector@@0@Z
void CCullZone::Func_75ff20(CVector* lo, CVector* hi) {
    float* out0 = &lo->x;
    float* out1 = &hi->x;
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

// 0x760010 target: ?Func_760010@CCullZone@@QAE_NMMM@Z
// draft: is (x, y, z) inside the parallelogram of the short-coded zone (b[0..1] origin, b[2..3] and
// b[4..5] edge vectors, b[6] / b[7] z range); the original returns a bool in al, the upper bytes are junk
bool CCullZone::Func_760010(float x, float y, float z) {
    if ((float)zBottom >= z || (float)zTop <= z) return false;
    float u = x - (float)this->x;
    float v = y - (float)this->y;
    int e0 = ax, e1 = ay;
    float d = u * (float)e0 + v * (float)e1;
    if (d < 0.0f) return false;
    if ((float)(e0 * e0 + e1 * e1) < d) return false;
    int f0 = bx, f1 = by;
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
        CCullZone* z = &gCullZones_d0dc08[i];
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
CCullZoneReflection* Func_7603b0(CVector p) {
    for (int i = 0; i < gNumMirrorZones_d1377c; i++)
        if (InZone_760(&gMirrorZones_d0d278[i], p))
            return &gMirrorZones_d0d278[i];
    return 0;
}

CVector* FindPlayerCoors(CVector* out, int player); // 0x560ce0

// the first plain cull zone with flag 2 containing the player
// 0x760500
CCullZone* FindZoneWithStairsAttributeForPlayer() {
    CVector p;
    FindPlayerCoors(&p, -1);
    for (int i = 0; i < gNumCullZones; i++)
        if ((gCullZones_d0dc08[i].flags & 2) && InZone_760(&gCullZones_d0dc08[i], p))
            return &gCullZones_d0dc08[i];
    return 0;
}

__forceinline static void SetZone_760(CCullZone* z, const CVector* c, float ax, float ay, float zb, float bx,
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
    CCullZone* z = &gAttribZones_d0d938[gNumAttribZones_d13778++];
    SetZone_760(z, c, ax, ay, zb, bx, by, zt);
    z->flags = flags;
}

// 0x760730
void AddMirrorZone(const CVector* c, float ax, float ay, float zb, float bx, float by, float zt,
                   unsigned char flags, float mirrorV, float nx, float ny, float nz) {
    CCullZoneReflection* z = &gMirrorZones_d0d278[gNumMirrorZones_d1377c];
    SetZone_760((CCullZone*)z, c, ax, ay, zb, bx, by, zt);
    z->flags = flags;
    z->mirrorV = mirrorV;
    z->nx = (signed char)(nx * 100.0);
    z->ny = (signed char)(ny * 100.0);
    gNumMirrorZones_d1377c++;
    z->nz = (signed char)(nz * 100.0);
}

// The cull-zone attribute bits in effect at the player / camera (0xd13770, 0xd13774; cleared by
// 0x75fe80 through int views), one accessor per bit.
// 0x760840
bool CamCloseInForPlayer() { return ((unsigned char)g_d13770 & 0x1) ? true : false; }
// 0x760850
bool CamStairsForPlayer() { return ((unsigned char)g_d13770 & 0x2) ? true : false; }
// 0x760880
bool Func_760880() { return ((g_d13770 & 0x100) != 0) ? true : false; }
// 0x7608a0
bool Func_7608a0() { return ((g_d13770 & 0x8000) != 0) ? true : false; }
// 0x7608b0
bool Func_7608b0() { return ((g_d13770 & 0x400) != 0) ? true : false; }
// 0x7608d0
bool WheelEffectsInterior() { return ((unsigned char)gUnderWaterFlags_75d & 0x8) ? true : false; }
// 0x7608e0
bool PlayerNoRain() { return ((unsigned char)g_d13770 & 0x8) ? true : false; }
// 0x7608f0
bool DoExtraAirResistanceForPlayer() { return ((g_d13770 & 0x4000) != 0) ? true : false; }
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
int Func_760130(CVector p);                         // 0x760130 the cull-zone attribute bits at p
char gMilitaryZonesDisabled; // 0xd13785 name: Android CCullZones::bMilitaryZonesDisabled
// every 8 frames: camera bits (frame 2) and player bits (frame 6, bit 12 makes the player do 5)
// 0x7609e0
void Func_7609e0() {
    CVector tmp;
    switch (CTimer::m_FrameCounter & 7) {
        case 2:
            gUnderWaterFlags_75d = Func_760130(*gCamera.GetGameCamPosition());
            break;
        case 6:
            g_d13770 = Func_760130(*FindPlayerCoors(&tmp, -1));
            if (!gMilitaryZonesDisabled && (g_d13770 & 0x1000) && ((CPed*)FindPlayerPed(-1))->IsAlive())
                ((CPed*)FindPlayerPed(-1))->RaiseWantedLevel(5);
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
        CCullZone* z = &gCullZones_d0dc08[gNumCullZones];
        SetZone_760(z, c, ax, ay, zb, bx, by, zt);
        gNumCullZones++;
        z->flags = (unsigned short)flags;
    }
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
float g_94d4c0 = 0.0004f; // 0x94d4c0
// 0x89ce20 target: ??__Eg_d0bbb4@@YAXXZ
float g_d0bbb4 = g_94d4c0 * 10.0; // 0xd0bbb4
float g_94d508 = 0.0004f; // 0x94d508
// 0x89ce70 target: ??__Eg_d0c494@@YAXXZ
float g_d0c494 = g_94d508 * 10.0; // 0xd0c494
float g_94d6bc = 0.0004f; // 0x94d6bc
// 0x89cec0 target: ??__Eg_d0d094@@YAXXZ
float g_d0d094 = g_94d6bc * 10.0; // 0xd0d094
// 0x89cee0 target: ??__EgWeatherAudio_94d6c8@@YAXXZ
// 0x89e0d0 target: ??__FgWeatherAudio_94d6c8@@YAXXZ
CAEWeatherAudioEntity gWeatherAudio_94d6c8; // 0x94d6c8

// 0x7586c0
CStencilShadowObject::CStencilShadowObject() {}
// 0x89ce40 target: ??__EgStencilShadowObjects@@YAXXZ
// 0x89e090 target: ??__FgStencilShadowObjects@@YAXXZ
CStencilShadowObject gStencilShadowObjects[64]; // 0xd0bbb8

// 0x7586d0
CStencilShadowObject::~CStencilShadowObject() {}

// 0x7597b0
bool SetNormalisedDir_7597b0(RwMatrix** a) {
    if (!a)
        return false;
    CVector t = a[1]->pos;
    t.Normalise();
    gDir = t;
    return true;
}

// 0x75a570
CStencilShadowObject* FindOrTakeRec_75a570(CEntity* id, int kind, bool search) {
    if (search)
        for (CStencilShadowObject* r = gStencilShadowUsedList; r; r = r->next)
            if (r->id == id)
                return r;
    CStencilShadowObject* f = gStencilShadowFreeList;
    if (f && f->Init_759f90(id, kind))
        return f;
    return 0;
}

// 0x75a5c0
void ReleaseRec_75a5c0(int id) {
    for (CStencilShadowObject* r = gStencilShadowUsedList; r; r = r->next)
        if ((intptr_t)r->id == id) {
            r->Release();
            return;
        }
}

// 0x75aea0
CAEWaterCannonAudioEntity::~CAEWaterCannonAudioEntity() { Func_50e5c0(); }

// 0x75af00
CWaterCannon::CWaterCannon() {}

// the water cannon audio entity embedded at +0x32c of a 0x3cc script sound record
// 0x75af20
CWaterCannon::~CWaterCannon() {}

// 0x89ce90 target: ??__EgWaterCannons@@YAXXZ
// 0x89e0b0 target: ??__FgWaterCannons@@YAXXZ
CWaterCannon gWaterCannons[3]; // 0xd0c498 name: Android CWaterCannons::aCannons

CVector* FindPlayerCoors(CVector* out, int player); // 0x560ce0
// 0x75cdc0
void Func_75cdc0() {
    CVector p;
    FindPlayerCoors(&p, -1);
    SetWeatherRegion_75cc60(&p);
    signed char* c;
    switch (gWeatherRegion) {
        case 1: c = gWeatherTypesListLA; break;
        case 2: c = gWeatherTypesListSF; break;
        case 3: c = gWeatherTypesListVegas; break;
        case 4: c = gWeatherTypesListDesert; break;
        default: c = gWeatherTypesListDefault; break;
        case 0: c = gWeatherTypesListDefault; break;
    }
    gForcedWeatherType = -1;
    gOldWeather = c[0];
    gNewWeather = c[0];
}

// name: Android CWindModifiers::RegisterOne(CVector, int, float)
// 0x75ef10 target: ?RegisterOneWindModifier@@YAXMMMHM@Z
// a record of 0x14 bytes (x, y, z, an int, a float) appended to the 16-entry table at 0xd0d110 when the
// point (x, y, z) is nearer than 200 to the camera (its matrix position, else the camera position)
void RegisterOneWindModifier(float x, float y, float z, int w, float r) {
    int n = gNumWindModifiers;
    if (n >= 16)
        return;
    CVector* ref = CamPos_75d();
    float t[4]; // t[0..2] the offsets from the camera, t[3] the distance
    t[0] = x - ref->x;
    t[1] = y - ref->y;
    t[2] = z - ref->z;
    t[3] = t[0] * t[0] + t[1] * t[1] + t[2] * t[2];
    t[3] = sqrtf(t[3]);
    if (!(t[3] < 200.0))
        return;
    tWindModifier& e = gWindModifiers_d0d110[n];
    e.x = x;
    e.y = y;
    e.z = z;
    e.type = w;
    e.strength = r;
    gNumWindModifiers = n + 1;
}

// 0x75f160
float Func_75f160(float* a, float* b) {
    return (b[0] - a[0]) / (b[1] - a[1]);
}

// 0x75fea0 target: ?FindCenter@CCullZone@@QAEPAUCVector@@PAU2@@Z
CVector* CCullZone::FindCenter(CVector* out) {
    float h = 0.5f;
    out->x = (float)bx * h + (float)x + (float)ax * h;
    out->y = (float)by * h + (float)y + (float)ay * h;
    out->z = h * (float)(zTop + zBottom);
    return out;
}

// 0x760860
unsigned char Cam1stPersonForPlayer() { return (((unsigned char)g_d13770 & 0x4) != 0); }

// name unverified: cull-zone attribute 0x10; Android has CCullZones::NoPolice and PoliceAbandonCars, 0x10 recalled as NoPolice
// 0x760870
unsigned char NoPolice() { return (((unsigned char)g_d13770 & 0x10) != 0); }


// Reads a count, then that many geometries (each a chunk 0xf + RpGeometryStreamRead) into a new array.
// Operands in the original: arr in ebx, stream in edi; returns arr, or 0 on failure.
// 0x760be0
IntArrayDraft* Func_760be0(IntArrayDraft* arr, RwStream* stream) {
    int size = 0;
    int ver = 0;
    int count = 0;
    if (RwStreamFindChunk(stream, 1, (RwUInt32 *)(&size), (RwUInt32 *)(&ver)) == 0)
        return nullptr;
    if (RwStreamRead(stream, &count, 4) != 4)
        return nullptr;
    void** data = 0;
    arr->count = count;
    if (count > 0) {
        data = (void**)RwMalloc(count * sizeof(void*), 0);
        arr->data = data;
        if (data == 0)
            return nullptr;
    } else {
        arr->data = 0;
    }
    for (int i = 0; i < count; i++) {
        if (RwStreamFindChunk(stream, 0xf, 0, (RwUInt32 *)(&ver)) == 0)
            return nullptr;
        RpGeometry* v = RpGeometryStreamRead(stream);
        data[i] = v;
        if (v == 0)
            return nullptr;
    }
    return arr;
}

// Constant-return routines retained by retail; original owning type is unestablished.
// 0x760bd0
char Func_760bd0() { return 1; }

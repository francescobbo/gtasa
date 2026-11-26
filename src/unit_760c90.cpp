#include "Placeable.h"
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
void Func_7fbd50(int); // 0x7fbd50

// Unit 0x760c90-0x762390 (split from platform/unit_70a21d.cpp; start: medium objmap boundary): RenderWare helpers
// (first atomic / object / child, anim hierarchy, skin).
extern char* gRwEngineInstance; // 0xd23664: RenderWare engine instance (function table)
static void SetRenderState(int s, unsigned v) { (*(int (**)(int, unsigned))(gRwEngineInstance + 0x20))(s, v); }

// Empty.
// 0x761260
void Func_761260() {}

extern char* gRwEngineInstance; // 0xd23664

// 0x761270
void Func_761270() {}

// 0x761290
void Func_761290() {}

extern unsigned short gFog_c0f6ca[3]; // 0xc0f6ca: timecycle fog colour (r, g, b)
// default render states for a frame (fog colour from the timecycle)
// 0x7612a0
void Func_7612a0() {
    SetRenderState(2, 1);
    SetRenderState(5, 1);
    SetRenderState(6, 1);
    SetRenderState(8, 1);
    SetRenderState(7, 2);
    SetRenderState(9, 2);
    SetRenderState(0xc, 0);
    SetRenderState(0xa, 5);
    SetRenderState(0xb, 6);
    SetRenderState(0xd, 0xff000000);
    SetRenderState(0xe, 0);
    SetRenderState(0xf, (((gFog_c0f6ca[0] | 0xffffff00) << 8 | gFog_c0f6ca[1]) << 8) | gFog_c0f6ca[2]);
    SetRenderState(0x10, 1);
    SetRenderState(0x14, 1);
    SetRenderState(0x1d, 5);
    SetRenderState(0x1e, 2);
}

// Default render states (RenderWare render state ids/values from the call sites).
// 0x7615a0
void Func_7615a0() {
    SetRenderState(2, 1);
    SetRenderState(5, 0);
    SetRenderState(6, 0);
    SetRenderState(8, 0);
    SetRenderState(7, 2);
    SetRenderState(9, 2);
    SetRenderState(0xc, 0);
    SetRenderState(0xa, 5);
    SetRenderState(0xb, 6);
    SetRenderState(0xd, 0xff000000);
    SetRenderState(0xe, 0);
    SetRenderState(0x14, 1);
    SetRenderState(0x1d, 5);
    SetRenderState(0x1e, 2);
}

typedef void* (*AtomicCB_761)(void* atomic, void* data);
typedef void* (*FrameCB_761)(void* frame, void* data);
void RpClumpForAllAtomics_761(void* clump, AtomicCB_761 cb, void* data); // 0x77e360
void RwFrameForAllChildren_761(void* frame, FrameCB_761 cb, void* data); // 0x8255d0
void* RpHAnimFrameGetHierarchy_761(void* frame);                         // 0x7f9960
extern int gPlugin2dfx_761; // 0xcc60d0
// 0x761680
void* GetFirstAtomicCB_761680(void* atomic, void* data) {
    *(void**)data = atomic;
    return 0;
}
// first atomic of the clump
// 0x761690
void* GetFirstAtomic_761690(void* clump) {
    void* a = 0;
    RpClumpForAllAtomics_761(clump, GetFirstAtomicCB_761680, &a);
    return a;
}
// stops at the first atomic whose geometry has 2d effects
// 0x7616c0
void* Get2dEffectAtomicCB_7616c0(void* atomic, void* data) {
    int* fx = *(int**)(gPlugin2dfx_761 + *(int*)((char*)atomic + 0x18));
    if (fx && *fx) {
        *(void**)data = atomic;
        return 0;
    }
    return atomic;
}
// 0x7616f0
void* Get2dEffectAtomic_7616f0(void* clump) {
    void* a = 0;
    RpClumpForAllAtomics_761(clump, Get2dEffectAtomicCB_7616c0, &a);
    return a;
}
void* RpSkinAtomicGetHAnimHierarchy_761(void* atomic); // 0x7fbd50
void RwFrameForAllObjects_761(void* frame, void* (*cb)(void*, void*), void* data); // 0x825a10
// 0x761720
void* GetFirstObjectCB_761720(void* obj, void* data) {
    *(void**)data = obj;
    return 0;
}
// first object (atomic) attached to the frame
// 0x761730
void* GetFirstObject_761730(void* frame) {
    void* o = 0;
    RwFrameForAllObjects_761(frame, GetFirstObjectCB_761720, &o);
    return o;
}
// 0x761760
void* GetFirstChildCB_761760(void* frame, void* data) {
    *(void**)data = frame;
    return 0;
}
// first child frame
// 0x761770
void* GetFirstChild_761770(void* frame) {
    void* c = 0;
    RwFrameForAllChildren_761(frame, GetFirstChildCB_761760, &c);
    return c;
}

// 0x761870
void* GetSkinHierarchyCB_761870(void* atomic, void* data) {
    *(void**)data = RpSkinAtomicGetHAnimHierarchy_761(atomic);
    return 0;
}
// hierarchy of the clump's (first) skinned atomic
// 0x761890
void* GetAnimHierarchyFromSkinClump_761890(void* clump) {
    void* h = 0;
    RpClumpForAllAtomics_761(clump, GetSkinHierarchyCB_761870, &h);
    return h;
}
// texture callback: keeps the texture, stops the walk
// 0x7617a0
void* Func_7617a0(void* tex, void* data) {
    *(void**)data = tex;
    return 0;
}
void Func_827f70_761(void* txd, void* (*cb)(void*, void*), void* data); // 0x827f70 (RenderWare): for all textures
// the dictionary's first texture
// 0x7617b0
void* Func_7617b0(void* txd) {
    void* t = 0;
    Func_827f70_761(txd, Func_7617a0, &t);
    return t;
}

extern char g_94d814_761;                               // 0x94d814
void* RpAtomicResyncSphere_761(void* atomic);           // 0x77d9e0
void* RwFrameGetLTM_761(void* frame);                   // 0x8251a0
void* RwV3dTransformPoints_761(CVector* out, CVector* in, int n, void* m); // 0x8225a0
// atomic callback: adds the atomic's bounding-sphere centre (world: LTM or modelling matrix of the
// clump's frame) to *sum
// 0x7617e0
void* Func_7617e0(char* atomic, CVector* sum) {
    char* clump = *(char**)(atomic + 0x3c);
    CVector c;
    if (g_94d814_761) {
        if (atomic[0x4c] & 2)
            RpAtomicResyncSphere_761(atomic);
        RwV3dTransformPoints_761(&c, (CVector*)(atomic + 0x1c), 1, RwFrameGetLTM_761(*(void**)(clump + 4)));
    } else {
        if (atomic[0x4c] & 2)
            RpAtomicResyncSphere_761(atomic);
        RwV3dTransformPoints_761(&c, (CVector*)(atomic + 0x1c), 1, *(char**)(clump + 4) + 0x10);
    }
    sum->x = sum->x + c.x;
    sum->y = c.y + sum->y;
    sum->z = sum->z + c.z;
    return atomic;
}


// depth-first search for the frame hierarchy
// 0x7618c0
void* GetAnimHierarchyCB_7618c0(void* frame, void* data) {
    void* h = RpHAnimFrameGetHierarchy_761(frame);
    if (!h) {
        RwFrameForAllChildren_761(frame, GetAnimHierarchyCB_7618c0, data);
        return frame;
    }
    *(void**)data = h;
    return 0;
}
// 0x761900
void* GetAnimHierarchyFromFrame_761900(void* frame) {
    void* h = 0;
    void* r = RpHAnimFrameGetHierarchy_761(frame);
    if (!r) {
        RwFrameForAllChildren_761(frame, GetAnimHierarchyCB_7618c0, &h);
        r = h;
    }
    h = r;
    if (!h)
        RwFrameForAllChildren_761(frame, GetAnimHierarchyCB_7618c0, &h);
    return h;
}
// 0x761960
void* GetAnimHierarchyFromClump_761960(char* clump) {
    return GetAnimHierarchyFromFrame_761900(*(void**)(clump + 4));
}
// material callback: the texture's filter mode (+0x50) to the data's low byte
// 0x761ab0
void Func_761ab0(int a0) { Func_7fbd50(a0); }

// 0x761bc0
void* Func_761bc0(void* mat, void* data) {
    char* tex = *(char**)mat;
    if (tex)
        tex[0x50] = (char)(int)data;
    return mat;
}
void RpGeometryForAllMaterials_761(void* geo, void* (*cb)(void*, void*), void* data); // 0x780f80
// every material texture of the atomic's geometry to that filter mode
// 0x761be0
bool Func_761be0(void* atomic, int filter) {
    RpGeometryForAllMaterials_761(*(void**)((char*)atomic + 0x18), Func_761bc0, (void*)filter);
    return true;
}


// RwIm2DRenderPrimitive through the engine table (+0x30).
int FindGeometryMaterialIndex_761(void* list, void* material); // 0x782c10
void DestroyGeometryMaterial_761(void* material); // 0x782210

// 0x761c50
bool ReplaceGeometryMaterial_761c50(void* geometry, void* oldMaterial, void* newMaterial) {
    char* bytes = (char*)geometry;
    char* mesh = *(char**)(bytes + 0x54);
    int remaining = *(unsigned short*)(mesh + 4);
    bool replaced = false;
    if (remaining > 0) {
        char* entry = mesh + 0x18;
        do {
            void*& material = *(void**)entry;
            if (material == oldMaterial) {
                char* list = bytes + 0x20;
                int index = FindGeometryMaterialIndex_761(list, material);
                DestroyGeometryMaterial_761(material);
                (*(void***)list)[index] = newMaterial;
                material = newMaterial;
                ++*(short*)((char*)newMaterial + 0x18);
                replaced = true;
            }
            entry += 0xc;
        } while (--remaining);
    }
    return replaced;
}

unsigned HashKeyUpper(const char* name); // 0x54d090

// The dictionary's circular list begins at +0x8. Each texture's link is at +0x8
// and its name at +0x10.
// 0x761cc0
void* FindTextureByKey_761cc0(void* dictionary, unsigned key) {
    char* head = (char*)dictionary + 8;
    for (char* entry = *(char**)head; entry != head; entry = *(char**)entry) {
        const char* name = entry + 8;
        if (name && HashKeyUpper(name) == key)
            return entry - 8;
    }
    return 0;
}

// 0x761d00
int Im2DRenderPrimitive(int type, void* verts, int n) {
    return (*(int (**)(int, void*, int))(gRwEngineInstance + 0x30))(type, verts, n);
}

// RwIm2DRenderLine through the engine table (+0x28): verts, count, the two vertex indices
// 0x761d30
int Func_761d30(void* verts, int n, int v1, int v2) {
    return (*(int (**)(void*, int, int, int))(gRwEngineInstance + 0x28))(verts, n, v1, v2);
}

extern DWORD g_lastPhysUsed; // 0xd137ac, previous result of GetPhysMemoryUsedDelta

// RenderWare engine table +0x34: indexed 2D primitive
// 0x761d10 target: ?Func_761d10@@YAHHPAXH0H@Z
__declspec(noinline) int Func_761d10(int prim, void* verts, int nv, void* idx, int ni) {
    return (*(int (**)(int, void*, int, void*, int))(gRwEngineInstance + 0x34))(prim, verts, nv, idx, ni);
}

// GlobalMemoryStatus: physical memory in use (total - available) minus the value of the previous call.
// 0x761d40
int GetPhysMemoryUsedDelta() {
    MEMORYSTATUS ms;
    GlobalMemoryStatus(&ms);
    DWORD used = ms.dwTotalPhys - ms.dwAvailPhys;
    int delta = used - g_lastPhysUsed;
    g_lastPhysUsed = used;
    return delta;
}

// atomic callback: grows the sphere (centre, radius) to hold the atomic's bounding sphere
// 0x761d70
void* Func_761d70(char* atomic, float* sphere) {
    char* clump = *(char**)(atomic + 0x3c);
    if (atomic[0x4c] & 2)
        RpAtomicResyncSphere_761(atomic);
    CVector c;
    if (!g_94d814_761) {
        if (atomic[0x4c] & 2)
            RpAtomicResyncSphere_761(atomic);
        RwV3dTransformPoints_761(&c, (CVector*)(atomic + 0x1c), 1, *(char**)(clump + 4) + 0x10);
    } else {
        if (atomic[0x4c] & 2)
            RpAtomicResyncSphere_761(atomic);
        RwV3dTransformPoints_761(&c, (CVector*)(atomic + 0x1c), 1, RwFrameGetLTM_761(*(void**)(clump + 4)));
    }
    CVector o = *(CVector*)sphere;
    CVector d;
    d.x = c.x - o.x;
    d.y = c.y - o.y;
    d.z = c.z - o.z;
    float r = *(float*)(atomic + 0x28) + sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
    if (sphere[3] < r)
        sphere[3] = r;
    return atomic;
}

int RpClumpGetNumAtomics_761(void* clump);                       // 0x77e0d0
void RpClumpForAllAtomics_761(void* clump, void* cb, void* data); // 0x77e360
void* RwMatrixInvert_761(void* out, void* m);                     // 0x826890
// the clump's bounding sphere (centre in the clump frame) from its atomics' (LTM or modelling
// matrices by useLtm)
// 0x761e80
void CalcClumpBoundingSphere_761e80(char* clump, float* sphere, char useLtm) {
    g_94d814_761 = useLtm;
    if (!clump || !sphere)
        return;
    sphere[3] = 0.0f;
    sphere[0] = sphere[1] = sphere[2] = 0.0f;
    int n = RpClumpGetNumAtomics_761(clump);
    if (!(1.0f <= (float)n))
        return;
    CVector sum;
    sum.x = sum.y = sum.z = 0.0f;
    RpClumpForAllAtomics_761(clump, (void*)Func_7617e0, &sum);
    float k = 1.0f / (float)n;
    float s4[4];
    s4[0] = k * sum.x;
    s4[1] = sum.y * k;
    s4[2] = k * sum.z;
    s4[3] = 0.0f;
    RpClumpForAllAtomics_761(clump, (void*)Func_761d70, s4);
    char inv[0x40];
    if (!g_94d814_761)
        RwMatrixInvert_761(inv, *(char**)(clump + 4) + 0x10);
    else
        RwMatrixInvert_761(inv, RwFrameGetLTM_761(*(void**)(clump + 4)));
    RwV3dTransformPoints_761((CVector*)s4, (CVector*)s4, 1, inv);
    sphere[3] = s4[3];
    sphere[0] = s4[0];
    sphere[1] = s4[1];
    sphere[2] = s4[2];
}
extern char* gRwEngineInstance; // 0xd23664: +0x120 strlen
void* RpSkinGeometryGetSkin_762(void* geo);  // 0x7fbd60
int   RpSkinGetNumBones_762(void* skin);     // 0x7fbff0
char* RpSkinGetSkinToBoneMatrices_762(void* skin); // 0x7fc020
void  RwMatrixInvert_762(float* out, const float* m); // 0x826890
void  RwV3dTransformPoints_762(float* out, const float* in, int n, const float* m); // 0x8225a0
// bind-pose bone positions relative to their parents (hierarchy push / pop flags give the parents)
// 0x7621d0
void GetSkinBonePositions_7621d0(void* clump, float* out) {
    if (!out)
        return;
    char* atomic = 0;
    RpClumpForAllAtomics_761(clump, GetFirstAtomicCB_761680, &atomic);
    void* skin = RpSkinGeometryGetSkin_762(*(void**)(atomic + 0x18));
    char* h = 0;
    RpClumpForAllAtomics_761(clump, GetSkinHierarchyCB_761870, &h);
    out[0] = out[1] = out[2] = 0.0f;
    int parent = 0;
    int n = RpSkinGetNumBones_762(skin);
    int stack[32];
    int* sp = stack;
    for (int i = 1; i < n; i++) {
        float m[16], inv[16], pm[16];
        memcpy(m, RpSkinGetSkinToBoneMatrices_762(skin) + i * 0x40, 0x40);
        RwMatrixInvert_762(inv, m);
        memcpy(pm, RpSkinGetSkinToBoneMatrices_762(skin) + parent * 0x40, 0x40);
        RwV3dTransformPoints_762(out + i * 3, inv + 12, 1, pm);
        unsigned f = *(unsigned*)(*(char**)(h + 0x10) + i * 0x10 + 8);
        if (f & 2)
            *++sp = parent;
        if (f & 1)
            parent = *sp--;
        else
            parent = i;
    }
}

void* RpSkinAtomicGetHAnimHierarchy_7623(void* atomic); // 0x7fbd50
void  RtAnimAnimationDestroy_7623(void* anim);          // 0x801720
// destroys the current RW animation of a skinned atomic's hierarchy
// 0x762330
void* AtomicRemoveAnimFromSkin_762330(char* atomic, void*) {
    if (RpSkinGeometryGetSkin_762(*(void**)(atomic + 0x18))) {
        char* h = (char*)RpSkinAtomicGetHAnimHierarchy_7623(atomic);
        if (h) {
            void** anim = *(void***)(h + 0x20);
            if (*anim)
                RtAnimAnimationDestroy_7623(*anim);
            *anim = 0;
        }
    }
    return atomic;
}

extern void* gAmbientLight_762;   // 0xd13c40
extern void* gDirLight_762;       // 0xd13c44
extern float gAmbientCol_d13c2c[4]; // 0xd13c2c
extern float gAmbientCol2_d13c1c[4]; // 0xd13c1c
extern float gDirCol_d13c0c[4];     // 0xd13c0c
extern float gLightMult_94c614;   // 0x94c614
extern unsigned char gLightningFlash_762; // 0xd0d001
extern float gDirLightPower_c0f744;   // 0xc0f744
extern CVector gDirLightDir_c0f74c;   // 0xc0f74c
float Func_578d80(); float Func_578da0(); float Func_578dc0(); // 0x578d80 0x578da0 0x578dc0
float Func_578de0(); float Func_578df0(); float Func_578e00(); // 0x578de0 0x578df0 0x578e00
void RpLightSetColor_762(void* light, float* rgba);  // 0x786280
CVector* CrossProduct_762(CVector* out, CVector* a, CVector* b); // 0x5b3220
void* RwFrameTransform_762(void* frame, void* m, int combine); // 0x825780
// the ambient light colours from the time cycle (white while lightning flashes) and the directional
// light's colour and orientation
// 0x762380
void SetLightsFromTimeCycle_762380() {
    if (gAmbientLight_762) {
        float f;
        f = Func_578d80(); gAmbientCol_d13c2c[0] = f * gLightMult_94c614;
        f = Func_578da0(); gAmbientCol_d13c2c[1] = f * gLightMult_94c614;
        f = Func_578dc0(); gAmbientCol_d13c2c[2] = f * gLightMult_94c614;
        f = Func_578de0(); gAmbientCol2_d13c1c[0] = f * gLightMult_94c614;
        f = Func_578df0(); gAmbientCol2_d13c1c[1] = f * gLightMult_94c614;
        f = Func_578e00(); gAmbientCol2_d13c1c[2] = f * gLightMult_94c614;
        if (gLightningFlash_762) {
            gAmbientCol_d13c2c[2] = gAmbientCol_d13c2c[1] = gAmbientCol_d13c2c[0] = 1.0f;
            gAmbientCol2_d13c1c[2] = gAmbientCol2_d13c1c[1] = gAmbientCol2_d13c1c[0] = 1.0f;
        }
        RpLightSetColor_762(gAmbientLight_762, gAmbientCol_d13c2c);
    }
    if (gDirLight_762) {
        float c = (float)(gDirLightPower_c0f744 * 255.0 * 0.00390625);
        c = c * gLightMult_94c614;
        gDirCol_d13c0c[0] = c;
        gDirCol_d13c0c[1] = c;
        gDirCol_d13c0c[2] = c;
        RpLightSetColor_762(gDirLight_762, gDirCol_d13c0c);
        CVector dir = gDirLightDir_c0f74c;
        CVector z;
        z.x = 0.0f;
        z.y = 0.0f;
        z.z = 1.0f;
        CVector t;
        CVector right = *CrossProduct_762(&t, &z, &dir);
        right.Normalise();
        CVector up = *CrossProduct_762(&t, &right, &dir);
        struct { CVector right; int flags; CVector up; int pad1; CVector at; int pad2; CVector pos; int pad3; } m;
        m.at.x = -dir.x;
        m.at.y = -dir.y;
        m.at.z = -dir.z;
        m.right = up;
        m.up = right;
        RwFrameTransform_762(*(void**)((char*)gDirLight_762 + 4), &m, 0);
    }
}

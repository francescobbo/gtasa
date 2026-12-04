#include "Placeable.h"
#include "DraftArg.h"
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
void* Func_7fbd50(int); // 0x7fbd50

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

extern unsigned short gSkyBot[3]; // 0xc0f6ca: timecycle fog colour (r, g, b)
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
    SetRenderState(0xf, (((gSkyBot[0] | 0xffffff00) << 8 | gSkyBot[1]) << 8) | gSkyBot[2]);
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
void RpClumpForAllAtomics_77e360(void* clump, AtomicCB_761 cb, void* data); // 0x77e360
void RwFrameForAllChildren(void* frame, FrameCB_761 cb, void* data);        // 0x8255d0
void* RpHAnimFrameGetHierarchy_761(void* frame);                            // 0x7f9960
extern int g_cc60d0;                                                        // 0xcc60d0
char* RpGeometryLock_780fc0(char* geom, int mode);                          // 0x780fc0
char* RpGeometryUnlock_780ff0(char* geom);                                  // 0x780ff0

// 0x761ac0
void* Func_761ac0(void* atomic, bool* out) {
    char* geom = *(char**)((char*)atomic + 0x18);
    unsigned flags = *(unsigned*)(geom + 8);
    if ((flags & 0x1000000) || !(flags & 1)) {
        *out = false;
        return atomic;
    }
    geom = RpGeometryLock_780fc0(geom, 0xfff);
    *(unsigned*)(geom + 8) = flags & ~1u;
    RpGeometryUnlock_780ff0(geom);
    return atomic;
}

// 0x761b40
void* Func_761b40(void* atomic, bool* out) {
    char* geom = *(char**)((char*)atomic + 0x18);
    unsigned flags = *(unsigned*)(geom + 8);
    if ((flags & 0x1000000) || (flags & 1)) {
        *out = false;
        return atomic;
    }
    geom = RpGeometryLock_780fc0(geom, 0xfff);
    *(unsigned*)(geom + 8) = flags | 1u;
    RpGeometryUnlock_780ff0(geom);
    return atomic;
}

// 0x761a70
bool Func_761a70(void* atomic) {
    char* geom = *(char**)((char*)atomic + 0x18);
    unsigned flags = *(unsigned*)(geom + 8);
    if (!(flags & 0x1000000) && !(flags & 1)) {
        geom = RpGeometryLock_780fc0(geom, 0xfff);
        *(unsigned*)(geom + 8) = flags | 1u;
        RpGeometryUnlock_780ff0(geom);
        return true;
    }
    return false;
}

// 0x761b10
bool Func_761b10(void* clump) {
    bool ok = true;
    RpClumpForAllAtomics_77e360(clump, (AtomicCB_761)Func_761ac0, &ok);
    return ok;
}

// 0x761b90
bool Func_761b90(void* clump) {
    bool ok = true;
    RpClumpForAllAtomics_77e360(clump, (AtomicCB_761)Func_761b40, &ok);
    return ok;
}

// 0x761680
void* GetFirstAtomicCB_761680(void* atomic, void* data) {
    *(void**)data = atomic;
    return 0;
}
// first atomic of the clump
// 0x761690
void* GetFirstAtomic(void* clump) {
    void* a = 0;
    RpClumpForAllAtomics_77e360(clump, GetFirstAtomicCB_761680, &a);
    return a;
}
// stops at the first atomic whose geometry has 2d effects
// 0x7616c0
void* Get2dEffectAtomicCB_7616c0(void* atomic, void* data) {
    int* fx = *(int**)(g_cc60d0 + *(int*)((char*)atomic + 0x18));
    if (fx && *fx) {
        *(void**)data = atomic;
        return 0;
    }
    return atomic;
}
// 0x7616f0
void* GetFirstAtomic_7616f0(void* clump) {
    void* a = 0;
    RpClumpForAllAtomics_77e360(clump, Get2dEffectAtomicCB_7616c0, &a);
    return a;
}
void* RpSkinAtomicGetHAnimHierarchy_761(void* atomic);                         // 0x7fbd50
void RwFrameForAllObjects(void* frame, void* (*cb)(void*, void*), void* data); // 0x825a10
// 0x761720
void* GetFirstObjectCB_761720(void* obj, void* data) {
    *(void**)data = obj;
    return 0;
}
// first object (atomic) attached to the frame
// 0x761730
void* GetFirstObject(void* frame) {
    void* o = 0;
    RwFrameForAllObjects(frame, GetFirstObjectCB_761720, &o);
    return o;
}
// 0x761760
void* GetFirstChildCB_761760(void* frame, void* data) {
    *(void**)data = frame;
    return 0;
}
// first child frame
// 0x761770
void* GetFirstChild(void* frame) {
    void* c = 0;
    RwFrameForAllChildren(frame, GetFirstChildCB_761760, &c);
    return c;
}

// 0x761870
void* GetSkinHierarchyCB_761870(void* atomic, void* data) {
    *(void**)data = RpSkinAtomicGetHAnimHierarchy_761(atomic);
    return 0;
}
// hierarchy of the clump's (first) skinned atomic
// 0x761890
void* GetAnimHierarchyFromSkinClump(void* clump) {
    void* h = 0;
    RpClumpForAllAtomics_77e360(clump, GetSkinHierarchyCB_761870, &h);
    return h;
}
// texture callback: keeps the texture, stops the walk
// 0x7617a0
void* Func_7617a0(void* tex, void* data) {
    *(void**)data = tex;
    return 0;
}
void RwTexDictionaryForAllTextures(void* txd, void* (*cb)(void*, void*), void* data); // 0x827f70 (RenderWare): for all textures
// the dictionary's first texture
// 0x7617b0
void* GetFirstTexture(void* txd) {
    void* t = 0;
    RwTexDictionaryForAllTextures(txd, Func_7617a0, &t);
    return t;
}

extern char g_94d814_761;                                                  // 0x94d814
void* RpAtomicResyncSphere(void* atomic);                                  // 0x77d9e0
void* RwFrameGetLTM(void* frame);                                          // 0x8251a0
void* RwV3dTransformPoints_761(CVector* out, CVector* in, int n, void* m); // 0x8225a0
// atomic callback: adds the atomic's bounding-sphere centre (world: LTM or modelling matrix of the
// clump's frame) to *sum
// 0x7617e0
void* Func_7617e0(char* atomic, CVector* sum) {
    char* clump = *(char**)(atomic + 0x3c);
    CVector c;
    if (g_94d814_761) {
        if (atomic[0x4c] & 2)
            RpAtomicResyncSphere(atomic);
        RwV3dTransformPoints_761(&c, (CVector*)(atomic + 0x1c), 1, RwFrameGetLTM(*(void**)(clump + 4)));
    } else {
        if (atomic[0x4c] & 2)
            RpAtomicResyncSphere(atomic);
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
        RwFrameForAllChildren(frame, GetAnimHierarchyCB_7618c0, data);
        return frame;
    }
    *(void**)data = h;
    return 0;
}
// 0x761900
void* GetAnimHierarchyFromFrame(void* frame) {
    void* h = 0;
    void* r = RpHAnimFrameGetHierarchy_761(frame);
    if (!r) {
        RwFrameForAllChildren(frame, GetAnimHierarchyCB_7618c0, &h);
        r = h;
    }
    h = r;
    if (!h)
        RwFrameForAllChildren(frame, GetAnimHierarchyCB_7618c0, &h);
    return h;
}
// 0x761960
void* GetAnimHierarchyFromClump(char* clump) {
    return GetAnimHierarchyFromFrame(*(void**)(clump + 4));
}
char* RpSkinGetSkinToBoneMatrices(void* skin);       // 0x7fc020 (returns skin->+0xc, the bone matrices)
void RwMatrixInvert_762(float* out, const float* m); // 0x826890
// copies bone matrix [index] of the skin in eax at entry to dst (the original reads eax as found at entry)
// 0x7619c0
void Func_7619c0(void* dst, int index) {
    void* skin;
    // clang-format off (no ';': the formatter would join the next line to the instruction)
    // clang-format off (no ';': the formatter would join the next line to the instruction)
    __asm mov skin, eax
                        // clang-format on
                        // clang-format on
                        memcpy(dst, RpSkinGetSkinToBoneMatrices(skin) + index * 0x40, 0x40);
}
// the same matrix, inverted into dst
// 0x7619f0
void Func_7619f0(void* dst, int index) {
    void* skin;
    // clang-format off (no ';': the formatter would join the next line to the instruction)
    // clang-format off (no ';': the formatter would join the next line to the instruction)
    __asm mov skin, eax
        // clang-format on
        // clang-format on
        float m[16];
    memcpy(m, RpSkinGetSkinToBoneMatrices(skin) + index * 0x40, 0x40);
    RwMatrixInvert_762((float*)dst, m);
}
// material callback: the texture's filter mode (+0x50) to the data's low byte
// 0x761ab0
void Func_761ab0(int a0) { Func_7fbd50(a0); }

// 0x761bc0
void* Func_761bc0(void* mat, void* data) {
    char* tex = *(char**)mat;
    if (tex)
        tex[0x50] = (char)(intptr_t)data;
    return mat;
}
void RpGeometryForAllMaterials(void* geo, void* (*cb)(void*, void*), void* data); // 0x780f80
// every material texture of the atomic's geometry to that filter mode
// 0x761be0
bool Func_761be0(void* atomic, int filter) {
    RpGeometryForAllMaterials(*(void**)((char*)atomic + 0x18), Func_761bc0, (void*)filter);
    return true;
}

// RwIm2DRenderPrimitive through the engine table (+0x30).
int FindGeometryMaterialIndex_761(void* list, void* material); // 0x782c10
void RpMaterialDestroy(void* material);                        // 0x782210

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
                RpMaterialDestroy(material);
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
void* FindTextureByKey(void* dictionary, unsigned key) {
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
// 0x761d10 target: ?Im2DRenderIndexed@@YAHHPAXH0H@Z
__declspec(noinline) int Im2DRenderIndexed(int prim, void* verts, int nv, void* idx, int ni) {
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
        RpAtomicResyncSphere(atomic);
    CVector c;
    if (!g_94d814_761) {
        if (atomic[0x4c] & 2)
            RpAtomicResyncSphere(atomic);
        RwV3dTransformPoints_761(&c, (CVector*)(atomic + 0x1c), 1, *(char**)(clump + 4) + 0x10);
    } else {
        if (atomic[0x4c] & 2)
            RpAtomicResyncSphere(atomic);
        RwV3dTransformPoints_761(&c, (CVector*)(atomic + 0x1c), 1, RwFrameGetLTM(*(void**)(clump + 4)));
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

int RpClumpGetNumAtomics_761(void* clump);                           // 0x77e0d0
void RpClumpForAllAtomics_77e360(void* clump, void* cb, void* data); // 0x77e360
void* RwMatrixInvert_761(void* out, void* m);                        // 0x826890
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
    RpClumpForAllAtomics_77e360(clump, (void*)Func_7617e0, &sum);
    float k = 1.0f / (float)n;
    float s4[4];
    s4[0] = k * sum.x;
    s4[1] = sum.y * k;
    s4[2] = k * sum.z;
    s4[3] = 0.0f;
    RpClumpForAllAtomics_77e360(clump, (void*)Func_761d70, s4);
    char inv[0x40];
    if (!g_94d814_761)
        RwMatrixInvert_761(inv, *(char**)(clump + 4) + 0x10);
    else
        RwMatrixInvert_761(inv, RwFrameGetLTM(*(void**)(clump + 4)));
    RwV3dTransformPoints_761((CVector*)s4, (CVector*)s4, 1, inv);
    sphere[3] = s4[3];
    sphere[0] = s4[0];
    sphere[1] = s4[1];
    sphere[2] = s4[2];
}
void* RpSkinGeometryGetSkin(void* geo);                                            // 0x7fbd60
int RpSkinGetNumBones(void* skin);                                                 // 0x7fbff0
char* RpHAnimHierarchyGetMatrixArray(void* hier);                                  // 0x7f9920
void RwV3dTransformPoints_762(float* out, const float* in, int n, const float* m); // 0x8225a0
extern char gBoneTable_d137c0[];                                                   // 0xd137c0: 16-byte entries {int matrix index, float x, y, z}; read for k = 0 .. n-2
// repositions the bones of the clump's skinned atomic: each entry k transforms its point by its
// matrix into the translation of matrix k+1 (the loop starts at matrix 1)
// 0x762140
void Func_762140(void* clump) {
    void* atomic = 0;
    RpClumpForAllAtomics_77e360(clump, GetFirstAtomicCB_761680, &atomic);
    void* skin = RpSkinGeometryGetSkin(*(void**)((char*)atomic + 0x18));
    char* h = 0;
    RpClumpForAllAtomics_77e360(clump, GetSkinHierarchyCB_761870, &h);
    char* matrices = RpHAnimHierarchyGetMatrixArray(h);
    int n = RpSkinGetNumBones(skin);
    if (n > 1) {
        for (int k = 0; k < n - 1; k++) {
            char* e = gBoneTable_d137c0 + k * 16;
            RwV3dTransformPoints_762((float*)(matrices + 0x70 + k * 0x40), (const float*)(e + 4), 1,
                                     (const float*)(matrices + *(int*)e * 0x40));
        }
    }
}
extern char* gRwEngineInstance;                                                    // 0xd23664: +0x120 strlen
void* RpSkinGeometryGetSkin(void* geo);                                            // 0x7fbd60
int RpSkinGetNumBones(void* skin);                                                 // 0x7fbff0
char* RpSkinGetSkinToBoneMatrices(void* skin);                                     // 0x7fc020
void RwMatrixInvert_762(float* out, const float* m);                               // 0x826890
void RwV3dTransformPoints_762(float* out, const float* in, int n, const float* m); // 0x8225a0
// bind-pose bone positions relative to their parents (hierarchy push / pop flags give the parents)
// 0x7621d0
void GetSkinBonePositions(void* clump, float* out) {
    if (!out)
        return;
    char* atomic = 0;
    RpClumpForAllAtomics_77e360(clump, GetFirstAtomicCB_761680, &atomic);
    void* skin = RpSkinGeometryGetSkin(*(void**)(atomic + 0x18));
    char* h = 0;
    RpClumpForAllAtomics_77e360(clump, GetSkinHierarchyCB_761870, &h);
    out[0] = out[1] = out[2] = 0.0f;
    int parent = 0;
    int n = RpSkinGetNumBones(skin);
    int stack[32];
    int* sp = stack;
    for (int i = 1; i < n; i++) {
        float m[16], inv[16], pm[16];
        memcpy(m, RpSkinGetSkinToBoneMatrices(skin) + i * 0x40, 0x40);
        RwMatrixInvert_762(inv, m);
        memcpy(pm, RpSkinGetSkinToBoneMatrices(skin) + parent * 0x40, 0x40);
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
void RtAnimAnimationDestroy_7623(void* anim);           // 0x801720
// destroys the current RW animation of a skinned atomic's hierarchy
// 0x762330
void* AtomicRemoveAnimFromSkin(char* atomic, void*) {
    if (RpSkinGeometryGetSkin(*(void**)(atomic + 0x18))) {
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

extern void* gAmbientLight;                                      // 0xd13c40
extern void* gDirLight;                                          // 0xd13c44
extern float gAmbientCol[4];                                     // 0xd13c2c
extern float gAmbientCol2[4];                                    // 0xd13c1c
extern float gDirCol_d13c0c[4];                                  // 0xd13c0c
extern float gLightMult;                                         // 0x94c614
extern unsigned char gLightningFlash;                            // 0xd0d001
extern float g_c0f744;                                           // 0xc0f744
extern CVector gTimeCycVec;                                      // 0xc0f74c
float Func_578d80();                                             // 0x578d80
float Func_578da0();                                             // 0x578da0
float Func_578dc0();                                             // 0x578dc0
float Func_578de0();                                             // 0x578de0
float Func_578df0();                                             // 0x578df0
float Func_578e00();                                             // 0x578e00
void RpLightSetColor_786280(void* light, float* rgba);           // 0x786280
CVector* CrossProduct_762(CVector* out, CVector* a, CVector* b); // 0x5b3220
void* RwFrameTransform(void* frame, void* m, int combine);       // 0x825780
// the ambient light colours from the time cycle (white while lightning flashes) and the directional
// light's colour and orientation
// 0x762380
void SetLightsFromTimeCycle() {
    if (gAmbientLight) {
        float f;
        f = Func_578d80();
        gAmbientCol[0] = f * gLightMult;
        f = Func_578da0();
        gAmbientCol[1] = f * gLightMult;
        f = Func_578dc0();
        gAmbientCol[2] = f * gLightMult;
        f = Func_578de0();
        gAmbientCol2[0] = f * gLightMult;
        f = Func_578df0();
        gAmbientCol2[1] = f * gLightMult;
        f = Func_578e00();
        gAmbientCol2[2] = f * gLightMult;
        if (gLightningFlash) {
            gAmbientCol[2] = gAmbientCol[1] = gAmbientCol[0] = 1.0f;
            gAmbientCol2[2] = gAmbientCol2[1] = gAmbientCol2[0] = 1.0f;
        }
        RpLightSetColor_786280(gAmbientLight, gAmbientCol);
    }
    if (gDirLight) {
        float c = (float)(g_c0f744 * 255.0 * 0.00390625);
        c = c * gLightMult;
        gDirCol_d13c0c[0] = c;
        gDirCol_d13c0c[1] = c;
        gDirCol_d13c0c[2] = c;
        RpLightSetColor_786280(gDirLight, gDirCol_d13c0c);
        CVector dir = gTimeCycVec;
        CVector z;
        z.x = 0.0f;
        z.y = 0.0f;
        z.z = 1.0f;
        CVector t;
        CVector right = *CrossProduct_762(&t, &z, &dir);
        right.Normalise();
        CVector up = *CrossProduct_762(&t, &right, &dir);
        struct {
            CVector right;
            int flags;
            CVector up;
            int pad1;
            CVector at;
            int pad2;
            CVector pos;
            int pad3;
        } m;
        m.at.x = -dir.x;
        m.at.y = -dir.y;
        m.at.z = -dir.z;
        m.right = up;
        m.up = right;
        RwFrameTransform(*(void**)((char*)gDirLight + 4), &m, 0);
    }
}

// Drafts (behavioural, not matching): the original takes its operands in ebx/edi/esi.
// Array object: +0x0 data (int*), +0x4 count.
struct IntArrayDraft {
    int* data;
    int count;
};
extern IntArrayDraft gIntArr_d137a4;                 // 0xd137a4
extern int gMutex_d13798;                            // 0xd13798
extern int gIndex_94d810;                            // 0x94d810
extern int gFlag_d1379c;                             // 0xd1379c
int Func_821ae0(void* s, int type, int a, int* out); // 0x821ae0
int Func_781980(void* s);                            // 0x781980
void Func_7814b0(int p);                             // 0x7814b0
void Func_778680(int p);                             // 0x778680
void Func_83bf70(int* p);                            // 0x83bf70

int RwStreamRead(void* s, void* buf, int len);                            // 0x8211e0
int RwStreamFindChunk_821ae0(void* s, int type, int* size, int* version); // 0x821ae0
void* RwMalloc(int size, int hint);                                       // 0x778660
// Draft: the original takes the stream in ebx and the array in edi, returns the array or 0.
// 0x760c90
IntArrayDraft* Func_760c90(IntArrayDraft* arr, void* stream) {
    int a, b, n;
    gIndex_94d810 = 0;
    if (RwStreamFindChunk_821ae0(stream, 1, &a, &b) == 0)
        return nullptr;
    if (RwStreamRead(stream, &n, 4) != 4)
        return nullptr;
    gIndex_94d810 = n / 2;
    arr->count = n;
    if (n > 0) {
        arr->data = (int*)RwMalloc(n * 4, 0);
        if (arr->data == nullptr)
            return nullptr;
        memset(arr->data, 0, n * 4);
    } else {
        arr->data = nullptr;
    }
    for (int i = 0; i < gIndex_94d810; i++) {
        int tmp;
        if (RwStreamFindChunk_821ae0(stream, 0xf, 0, &tmp) == 0)
            return nullptr;
        int v = Func_781980(stream);
        arr->data[i] = v;
        if (v == 0)
            return nullptr;
    }
    return arr;
}

// 0x760d60
IntArrayDraft* Func_760d60(IntArrayDraft* arr, void* stream) {
    int i = gIndex_94d810;
    if (i < arr->count) {
        do {
            int found = 0;
            if (Func_821ae0(stream, 0xf, 0, &found) == 0)
                return nullptr;
            int v = Func_781980(stream);
            arr->data[i] = v;
            if (v == 0)
                return nullptr;
            i++;
        } while (i < arr->count);
    }
    return arr;
}

// 0x760e90
IntArrayDraft* Func_760e90(IntArrayDraft* arr) {
    if (arr->count != 0) {
        for (int i = 0; i < arr->count; i++) {
            if (arr->data[i] != 0)
                Func_7814b0(arr->data[i]);
        }
        Func_778680((intptr_t)arr->data);
    }
    arr->count = 0;
    return arr;
}

int Func_83c1c0(void* stream, int* p);                             // 0x83c1c0
char* RpAtomicCreate();                                            // 0x77e440
void RpAtomicSetFrame_780710(char* a, char* f);                    // 0x780710
void RpAtomicSetGeometry_77e530(char* a, char* g, int assumeSame); // 0x77e530
void RpAtomicDestroy_77e5b0(char* a);                              // 0x77e5b0
extern unsigned gBuf_d1378c[3];                                    // 0xd1378c: 12-byte header read by Func_761070
extern unsigned gValue_d137a0;                                     // 0xd137a0: set from the stream by Func_761070

// Draft: the original takes the stream in eax, the frame array in ebx and the geometry array as its stack argument.
// 0x760db0
void* Func_760db0(void* stream, IntArrayDraft* frames, IntArrayDraft* geoms) {
    int size, version;
    int buf[4];
    if (RwStreamFindChunk_821ae0(stream, 1, &size, &version) == 0)
        return nullptr;
    if (RwStreamRead(stream, buf, size) != size)
        return nullptr;
    char* atomic = RpAtomicCreate();
    if (atomic == nullptr)
        return nullptr;
    atomic[2] = (char)((unsigned char*)buf)[8];
    if (frames->count != 0)
        RpAtomicSetFrame_780710(atomic, (char*)frames->data[buf[0]]);
    if (geoms->count != 0) {
        RpAtomicSetGeometry_77e530(atomic, (char*)geoms->data[buf[1]], 0);
        return atomic;
    }
    if (RwStreamFindChunk_821ae0(stream, 0xf, 0, &version) != 0) {
        int geom = Func_781980(stream);
        if (geom != 0) {
            RpAtomicSetGeometry_77e530(atomic, (char*)geom, 0);
            Func_7814b0(geom);
            return atomic;
        }
    }
    RpAtomicDestroy_77e5b0(atomic);
    return nullptr;
}

// Draft: the original takes the stream as its one stack argument and returns a bool in al.
// Callees and globals for the drafts 0x760ee0, 0x761120 and 0x761fd0 (defined elsewhere).
char* RpClumpCreate();                            // 0x77ea80
void RpClumpDestroy(void* clump);                 // 0x77eb00
void RpClumpAddAtomic(void* clump, void* atomic); // 0x77ec80
void RwStreamSkip(void* s, int n);                // 0x821510
int* Func_760be0(int* arr, void* stream);         // 0x760be0 (written in unit_7587d0.cpp; the original takes arr in ebx, stream in edi)
int Func_7fbd60(int skin);                        // 0x7fbd60 (skin of the atomic's geometry)
int Func_7fbff0(int skin);                        // 0x7fbff0 (bone count)
int Func_7fc020(int skin);                        // 0x7fc020 (bone matrix array)
void* RwMatrixInvert(float* out, const float* m); // 0x826890
extern char gRec_d137b0[];                        // 0xd137b0: 0x10-byte records (parent index, position)
extern char gBuilt_d13bb0;                        // 0xd13bb0: set once by Func_761fd0

// 0x760ee0
void* Func_760ee0(void* stream) {
    int size, version, tmp;
    int hdr[3];
    IntArrayDraft lock;
    if (RwStreamFindChunk_821ae0(stream, 1, &size, &version) == 0)
        return nullptr;
    if (RwStreamRead(stream, hdr, 0xc) != 0xc)
        return nullptr;
    char* clump = RpClumpCreate();
    if (clump == nullptr)
        return nullptr;
    if (RwStreamFindChunk_821ae0(stream, 0xe, 0, &tmp) == 0)
        return nullptr; // sic: the clump is not destroyed on this path
    if (Func_83c1c0(stream, (int*)&lock) == 0) {
        RpClumpDestroy(clump);
        return nullptr;
    }
    if (RwStreamFindChunk_821ae0(stream, 0x1a, 0, &tmp) == 0) {
        Func_83bf70((int*)&lock);
        RpClumpDestroy(clump);
        return nullptr;
    }
    if (Func_760be0((int*)&lock, stream) == 0) {
        Func_83bf70((int*)&lock);
        RpClumpDestroy(clump);
        return nullptr;
    }
    *(int*)(clump + 4) = lock.data[0];
    for (int i = 0; i < hdr[0]; i++) {
        if (RwStreamFindChunk_821ae0(stream, 0x14, 0, &tmp) == 0) {
            Func_760e90(&gIntArr_d137a4);
            Func_83bf70((int*)&lock);
            RpClumpDestroy(clump);
            return nullptr;
        }
        // draft: the original's second array argument is not recovered; geoms passed as the global
        void* atomic = Func_760db0(stream, &lock, &gIntArr_d137a4);
        if (atomic == nullptr) {
            Func_760e90(&gIntArr_d137a4);
            Func_83bf70((int*)&lock);
            RpClumpDestroy(clump);
            return nullptr;
        }
        RpClumpAddAtomic(clump, atomic);
    }
    Func_760e90(&gIntArr_d137a4);
    Func_83bf70((int*)&lock);
    return clump;
}

// 0x761070
char Func_761070(void* stream) {
    int a, b, c;
    if (RwStreamFindChunk_821ae0(stream, 1, &a, &b) == 0)
        return 0;
    if (RwStreamRead(stream, gBuf_d1378c, 0xc) != 0xc)
        return 0;
    if (RwStreamFindChunk_821ae0(stream, 0xe, 0, &c) == 0)
        return 0;
    if (Func_83c1c0(stream, &gMutex_d13798) == 0)
        return 0;
    if (RwStreamFindChunk_821ae0(stream, 0x1a, 0, &c) == 0) {
        Func_83bf70(&gMutex_d13798);
        return 0;
    }
    if (Func_760c90(&gIntArr_d137a4, stream) == nullptr) {
        Func_83bf70(&gMutex_d13798);
        return 0;
    }
    gValue_d137a0 = *(unsigned*)((char*)stream + 0xc);
    return 1;
}

// 0x761120
void* Func_761120(void* stream) {
    char* clump = RpClumpCreate();
    if (clump == nullptr)
        return nullptr;
    RwStreamSkip(stream, (int)gValue_d137a0 - *(int*)((char*)stream + 0xc));
    IntArrayDraft* lock = (IntArrayDraft*)&gMutex_d13798;
    if (Func_760d60(&gIntArr_d137a4, stream) == nullptr)
        goto fail;
    *(int*)(clump + 4) = lock->data[0];
    for (int i = 0; i < (int)gBuf_d1378c[0]; i++) {
        int sz;
        if (RwStreamFindChunk_821ae0(stream, 0x14, 0, &sz) == 0)
            goto fail;
        void* atomic = Func_760db0(stream, lock, &gIntArr_d137a4);
        if (atomic == nullptr)
            goto fail;
        RpClumpAddAtomic(clump, atomic);
    }
    Func_760e90(&gIntArr_d137a4);
    Func_83bf70((int*)lock);
    return clump;
fail:
    Func_760e90(&gIntArr_d137a4);
    Func_83bf70((int*)lock);
    RpClumpDestroy(clump);
    return nullptr;
}

// 0x761230
void Func_761230() {
    Func_760e90(&gIntArr_d137a4);
    Func_83bf70(&gMutex_d13798);
    gFlag_d1379c = 0;
}

// 0x7fc020 returns its argument's +0xc field; the original passes eax (stale at entry) as it.
// 0x761a30
bool Func_761a30(void* obj) {
    unsigned flags = *(unsigned*)(*(char**)((char*)obj + 0x18) + 8);
    if (flags & 0x1000000 || !(flags & 1))
        return false;
    char* geom = RpGeometryLock_780fc0(*(char**)((char*)obj + 0x18), 0xfff);
    *(unsigned*)(geom + 8) = flags & ~1u;
    RpGeometryUnlock_780ff0(geom);
    return true;
}

// Local declarations for callees of the drafts below (defined elsewhere).
void* RpGeometryForAllMaterials_760(void* geo, void* (*cb)(void*, void*), void* data); // 0x780f80
void* RpClumpForAllAtomics_760(void* clump, void* (*cb)(void*, void*), void* data);    // 0x77e360
void* Func_761bc0(void* material, void* data);                                         // 0x761bc0

// Callback for RpClumpForAllAtomics: walks the atomic's geometry materials with 0x761bc0.
// 0x761c00
void* Func_761c00(void* obj, void* data) {
    RpGeometryForAllMaterials_760(*(void**)((char*)obj + 0x18), Func_761bc0, data);
    return obj;
}

// 0x761c30
bool Func_761c30(void* clump, void* data) {
    RpClumpForAllAtomics_760(clump, Func_761c00, data);
    return true;
}

// Thunk: tail-jumps to the RenderWare engine's function at vtable slot +0x2c (args stay on the stack).
// 0x761d20 target: ?Func_761d20@@YAXXZ
__declspec(naked) void Func_761d20() {
    __asm {
        push ebp
        mov ebp, esp
        mov edx, DWORD PTR gRwEngineInstance
        mov eax, DWORD PTR [edx+0x2c]
        pop ebp
        jmp eax
    }
}

// 0x761fd0
void Func_761fd0(void* clump) {
    if (gBuilt_d13bb0 != 0)
        return;
    gBuilt_d13bb0 = 1;
    void* first = nullptr;
    RpClumpForAllAtomics_760(clump, GetFirstAtomicCB_761680, &first);
    int skin = Func_7fbd60(*(int*)((char*)first + 0x18));
    void* hier = nullptr;
    RpClumpForAllAtomics_760(clump, GetSkinHierarchyCB_761870, &hier);
    *(int*)gRec_d137b0 = -1;
    *(int*)(gRec_d137b0 + 4) = 0;
    *(int*)(gRec_d137b0 + 8) = 0;
    *(int*)(gRec_d137b0 + 0xc) = 0;
    int parent = 0;
    int nBones = Func_7fbff0(skin);
    int stack[32];
    int* sp = stack;
    int idx = 1;
    if (1 < nBones) {
        int off = 0x10;     // record offset, bone idx's record is at gRec_d137b0 + off
        int boneOff = 0x40; // matrix offset, 0x40 bytes per bone
        do {
            unsigned tmp[16], inv[16], pt[16];
            memcpy(tmp, (char*)Func_7fc020(skin) + boneOff, 64);
            RwMatrixInvert((float*)inv, (const float*)tmp); // result unused by the original too
            memcpy(pt, (char*)Func_7fc020(skin) + parent * 0x40, 64);
            float origin[4] = {0, 0, 0, 0};
            RwV3dTransformPoints_761((CVector*)(gRec_d137b0 + 4 + off), (CVector*)origin, 1, pt);
            *(int*)(gRec_d137b0 + off) = parent;
            char* hb = *(char**)((char*)hier + 0x10);
            unsigned flags = *(unsigned*)(hb + 8 + off);
            if (flags & 2) {
                *++sp = parent;
            }
            if ((flags & 1) == 0) {
                parent = idx;
            } else {
                parent = *sp;
                sp--;
            }
            boneOff += 0x40;
            idx++;
            off += 0x10;
        } while (idx < nBones);
    }
}

#include "Placeable.h"
#include "DraftArg.h"
#include "IntArrayDraft.h"
#include "Vector.h"
#include "RpAtomic.h"
#include "RpHAnimHierarchy.h"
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
#include "DataGlobalsC.h"
#include "rw_api.h"

// Unit 0x760c90-0x762390 (split from platform/unit_70a21d.cpp; start: medium objmap boundary): RenderWare helpers
// (first atomic / object / child, anim hierarchy, skin).
static void SetRenderState(int s, unsigned v) { gRwEngineInstance->dOpenDevice.fpRenderStateSet(s, (void*)(uintptr_t)v); }

// Empty.
// 0x761260
void Func_761260() {}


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

// 0x761ac0
void* Func_761ac0(void* atomic, bool* out) {
    RpGeometry* geom = ((RpAtomic*)atomic)->geometry;
    unsigned flags = geom->flags;
    if ((flags & 0x1000000) || !(flags & 1)) {
        *out = false;
        return atomic;
    }
    geom = RpGeometryLock(geom, 0xfff);
    geom->flags = flags & ~1u;
    RpGeometryUnlock(geom);
    return atomic;
}

// 0x761b40
void* Func_761b40(void* atomic, bool* out) {
    RpGeometry* geom = ((RpAtomic*)atomic)->geometry;
    unsigned flags = geom->flags;
    if ((flags & 0x1000000) || (flags & 1)) {
        *out = false;
        return atomic;
    }
    geom = RpGeometryLock(geom, 0xfff);
    geom->flags = flags | 1u;
    RpGeometryUnlock(geom);
    return atomic;
}

// 0x761a70
bool Func_761a70(RpAtomic* atomic) {
    RpGeometry* geom = atomic->geometry;
    unsigned flags = geom->flags;
    if (!(flags & 0x1000000) && !(flags & 1)) {
        geom = RpGeometryLock(geom, 0xfff);
        geom->flags = flags | 1u;
        RpGeometryUnlock(geom);
        return true;
    }
    return false;
}

// 0x761b10
bool Func_761b10(void* clump) {
    bool ok = true;
    RpClumpForAllAtomics((RpClump *)clump, (RpAtomicCallBack)((AtomicCB_761)Func_761ac0), &ok);
    return ok;
}

// 0x761b90
bool Func_761b90(void* clump) {
    bool ok = true;
    RpClumpForAllAtomics((RpClump *)clump, (RpAtomicCallBack)((AtomicCB_761)Func_761b40), &ok);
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
    RpClumpForAllAtomics((RpClump *)clump, (RpAtomicCallBack)GetFirstAtomicCB_761680, &a);
    return a;
}
// stops at the first atomic whose geometry has 2d effects
// 0x7616c0
void* Get2dEffectAtomicCB_7616c0(void* atomic, void* data) {
    int* fx = *(int**)((intptr_t)g_cc60d0 + (intptr_t)((RpAtomic*)atomic)->geometry);
    if (fx && *fx) {
        *(void**)data = atomic;
        return 0;
    }
    return atomic;
}
// 0x7616f0
RpAtomic* GetFirstAtomic_7616f0(RpClump* clump) {
    void* a = 0;
    RpClumpForAllAtomics(clump, (RpAtomicCallBack)Get2dEffectAtomicCB_7616c0, &a);
    return (RpAtomic*)a;
}
// 0x761720
void* GetFirstObjectCB_761720(void* obj, void* data) {
    *(void**)data = obj;
    return 0;
}
// first object (atomic) attached to the frame
// 0x761730
void* GetFirstObject(void* frame) {
    void* o = 0;
    RwFrameForAllObjects((RwFrame *)frame, (RwObjectCallBack)GetFirstObjectCB_761720, &o);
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
    RwFrameForAllChildren((RwFrame *)frame, (RwFrameCallBack)GetFirstChildCB_761760, &c);
    return c;
}

// 0x761870
void* GetSkinHierarchyCB_761870(void* atomic, void* data) {
    *(void**)data = RpSkinAtomicGetHAnimHierarchy((const RpAtomic *)atomic);
    return 0;
}
// hierarchy of the clump's (first) skinned atomic
// 0x761890
void* GetAnimHierarchyFromSkinClump(void* clump) {
    void* h = 0;
    RpClumpForAllAtomics((RpClump *)clump, (RpAtomicCallBack)GetSkinHierarchyCB_761870, &h);
    return h;
}
// texture callback: keeps the texture, stops the walk
// 0x7617a0
void* Func_7617a0(void* tex, void* data) {
    *(void**)data = tex;
    return 0;
}
// the dictionary's first texture
// 0x7617b0
void* GetFirstTexture(void* txd) {
    void* t = 0;
    RwTexDictionaryForAllTextures((const RwTexDictionary *)txd, (RwTextureCallBack)Func_7617a0, &t);
    return t;
}

extern char g_94d814_761;                                                  // 0x94d814
// atomic callback: adds the atomic's bounding-sphere centre (world: LTM or modelling matrix of the
// clump's frame) to *sum
// 0x7617e0
void* Func_7617e0(RpAtomic* atomic, CVector* sum) {
    RpClump* clump = atomic->clump;
    CVector c;
    if (g_94d814_761) {
        if (atomic->flags & 2)
            RpAtomicResyncSphere(atomic);
        RwV3dTransformPoints(&c, &atomic->boundingSphereCentre, 1, RwFrameGetLTM(clump->object.parent));
    } else {
        if (atomic->flags & 2)
            RpAtomicResyncSphere(atomic);
        RwV3dTransformPoints(&c, &atomic->boundingSphereCentre, 1, &clump->object.parent->modelling);
    }
    sum->x = sum->x + c.x;
    sum->y = c.y + sum->y;
    sum->z = sum->z + c.z;
    return atomic;
}

// depth-first search for the frame hierarchy
// 0x7618c0
void* GetAnimHierarchyCB_7618c0(void* frame, void* data) {
    void* h = RpHAnimFrameGetHierarchy((RwFrame *)frame);
    if (!h) {
        RwFrameForAllChildren((RwFrame *)frame, (RwFrameCallBack)GetAnimHierarchyCB_7618c0, data);
        return frame;
    }
    *(void**)data = h;
    return 0;
}
// 0x761900
void* GetAnimHierarchyFromFrame(void* frame) {
    void* h = 0;
    void* r = RpHAnimFrameGetHierarchy((RwFrame *)frame);
    if (!r) {
        RwFrameForAllChildren((RwFrame *)frame, (RwFrameCallBack)GetAnimHierarchyCB_7618c0, &h);
        r = h;
    }
    h = r;
    if (!h)
        RwFrameForAllChildren((RwFrame *)frame, (RwFrameCallBack)GetAnimHierarchyCB_7618c0, &h);
    return h;
}
// 0x761960
void* GetAnimHierarchyFromClump(char* clump) {
    return GetAnimHierarchyFromFrame(*(void**)(clump + 4));
}
// copies bone matrix [index] of the skin in eax at entry to dst (the original reads eax as found at entry)
// 0x7619c0
void Func_7619c0(void* dst, int index) {
    void* skin;
    // clang-format off (no ';': the formatter would join the next line to the instruction)
    // clang-format off (no ';': the formatter would join the next line to the instruction)
    __asm mov skin, eax
                        // clang-format on
                        // clang-format on
                        memcpy(dst, ((char*)RpSkinGetSkinToBoneMatrices((RpSkin *)skin)) + index * 0x40, 0x40);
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
    memcpy(m, ((char*)RpSkinGetSkinToBoneMatrices((RpSkin *)skin)) + index * 0x40, 0x40);
    RwMatrixInvert((RwMatrix *)((float*)dst), (const RwMatrix *)m);
}
// material callback: the texture's filter mode (+0x50) to the data's low byte
// 0x761ab0
void Func_761ab0(int a0) { RpSkinAtomicGetHAnimHierarchy((const RpAtomic *)(intptr_t)a0); }

// 0x761bc0
void* Func_761bc0(void* mat, void* data) {
    char* tex = *(char**)mat;
    if (tex)
        tex[0x50] = (char)(intptr_t)data;
    return mat;
}
// every material texture of the atomic's geometry to that filter mode
// 0x761be0
bool Func_761be0(RpAtomic* atomic, int filter) {
    RpGeometryForAllMaterials(atomic->geometry, (RpMaterialCallBack)Func_761bc0, (void*)filter);
    return true;
}

// RwIm2DRenderPrimitive through the engine table (+0x30).
int FindGeometryMaterialIndex_761(void* list, void* material); // 0x782c10

// 0x761c50
bool ReplaceGeometryMaterial_761c50(RpGeometry* geometry, void* oldMaterial, void* newMaterial) {
    RpGeometry* bytes = geometry;
    RpMeshHeader* mesh = bytes->mesh;
    int remaining = mesh->numMeshes;
    bool replaced = false;
    if (remaining > 0) {
        RpMesh* entry = mesh->meshes;
        do {
            RpMaterial*& material = entry->material;
            if (material == oldMaterial) {
                RpMaterialList* list = &bytes->matList;
                int index = FindGeometryMaterialIndex_761(list, material);
                RpMaterialDestroy(material);
                list->materials[index] = (RpMaterial*)newMaterial;
                material = (RpMaterial*)newMaterial;
                ++((RpMaterial*)newMaterial)->refCount;
                replaced = true;
            }
            entry++;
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
    return ((int (*)(int, void*, int))gRwEngineInstance->dOpenDevice.fpIm2DRenderPrimitive)(type, verts, n);
}

// RwIm2DRenderLine through the engine table (+0x28): verts, count, the two vertex indices
// 0x761d30
int RwIm2DRenderLine(void* verts, int n, int v1, int v2) {
    return ((int (*)(void*, int, int, int))gRwEngineInstance->dOpenDevice.fpIm2DRenderLine)(verts, n, v1, v2);
}

extern DWORD g_lastPhysUsed; // 0xd137ac, previous result of GetPhysMemoryUsedDelta

// RenderWare engine table +0x34: indexed 2D primitive
// 0x761d10 target: ?Im2DRenderIndexed@@YAHHPAXH0H@Z
__declspec(noinline) int Im2DRenderIndexed(int prim, void* verts, int nv, void* idx, int ni) {
    return ((int (*)(int, void*, int, void*, int))gRwEngineInstance->dOpenDevice.fpIm2DRenderIndexedPrimitive)(prim, verts, nv, idx, ni);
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
void* Func_761d70(RpAtomic* atomic, float* sphere) {
    RpClump* clump = atomic->clump;
    if (atomic->flags & 2)
        RpAtomicResyncSphere(atomic);
    CVector c;
    if (!g_94d814_761) {
        if (atomic->flags & 2)
            RpAtomicResyncSphere(atomic);
        RwV3dTransformPoints(&c, &atomic->boundingSphereCentre, 1, &clump->object.parent->modelling);
    } else {
        if (atomic->flags & 2)
            RpAtomicResyncSphere(atomic);
        RwV3dTransformPoints(&c, &atomic->boundingSphereCentre, 1, RwFrameGetLTM(clump->object.parent));
    }
    CVector o = *(CVector*)sphere;
    CVector d;
    d.x = c.x - o.x;
    d.y = c.y - o.y;
    d.z = c.z - o.z;
    float r = atomic->radius + sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
    if (sphere[3] < r)
        sphere[3] = r;
    return atomic;
}

// the clump's bounding sphere (centre in the clump frame) from its atomics' (LTM or modelling
// matrices by useLtm)
// 0x761e80
void CalcClumpBoundingSphere_761e80(RwObject* clump, float* sphere, char useLtm) {
    g_94d814_761 = useLtm;
    if (!clump || !sphere)
        return;
    sphere[3] = 0.0f;
    sphere[0] = sphere[1] = sphere[2] = 0.0f;
    int n = RpClumpGetNumAtomics((RpClump *)clump);
    if (!(1.0f <= (float)n))
        return;
    CVector sum;
    sum.x = sum.y = sum.z = 0.0f;
    RpClumpForAllAtomics((RpClump *)clump, (RpAtomicCallBack)((void*)Func_7617e0), &sum);
    float k = 1.0f / (float)n;
    float s4[4];
    s4[0] = k * sum.x;
    s4[1] = sum.y * k;
    s4[2] = k * sum.z;
    s4[3] = 0.0f;
    RpClumpForAllAtomics((RpClump *)clump, (RpAtomicCallBack)((void*)Func_761d70), s4);
    char inv[0x40];
    if (!g_94d814_761)
        RwMatrixInvert((RwMatrix *)((float*)inv), (const RwMatrix *)((const float*)((char*)clump->parent + 0x10)));
    else
        RwMatrixInvert((RwMatrix *)((float*)inv), (const RwMatrix *)((const float*)RwFrameGetLTM(((void*)clump->parent))));
    RwV3dTransformPoints((CVector*)s4, (CVector*)s4, 1, (const RwMatrix *)inv);
    sphere[3] = s4[3];
    sphere[0] = s4[0];
    sphere[1] = s4[1];
    sphere[2] = s4[2];
}
extern char gBoneTable_d137c0[];                                                   // 0xd137c0: 16-byte entries {int matrix index, float x, y, z}; read for k = 0 .. n-2
// repositions the bones of the clump's skinned atomic: each entry k transforms its point by its
// matrix into the translation of matrix k+1 (the loop starts at matrix 1)
// 0x762140
void Func_762140(void* clump) {
    void* atomic = 0;
    RpClumpForAllAtomics((RpClump *)clump, (RpAtomicCallBack)GetFirstAtomicCB_761680, &atomic);
    void* skin = RpSkinGeometryGetSkin(((RpAtomic*)atomic)->geometry);
    char* h = 0;
    RpClumpForAllAtomics((RpClump *)clump, (RpAtomicCallBack)GetSkinHierarchyCB_761870, &h);
    char* matrices = (char *)(RpHAnimHierarchyGetMatrixArray((RpHAnimHierarchy *)h));
    int n = RpSkinGetNumBones((RpSkin *)skin);
    if (n > 1) {
        for (int k = 0; k < n - 1; k++) {
            char* e = gBoneTable_d137c0 + k * 16;
            RwV3dTransformPoints((RwV3d *)((float*)(matrices + 0x70 + k * 0x40)), (const RwV3d *)((const float*)(e + 4)), 1,
                                     (const RwMatrix *)((const float*)(matrices + *(int*)e * 0x40)));
        }
    }
}
// bind-pose bone positions relative to their parents (hierarchy push / pop flags give the parents)
// 0x7621d0
void GetSkinBonePositions(RwObject* clump, float* out) {
    if (!out)
        return;
    char* atomic = 0;
    RpClumpForAllAtomics((RpClump *)clump, (RpAtomicCallBack)GetFirstAtomicCB_761680, &atomic);
    void* skin = RpSkinGeometryGetSkin(((RpAtomic*)atomic)->geometry);
    RpHAnimHierarchy* h = 0;
    RpClumpForAllAtomics((RpClump *)clump, (RpAtomicCallBack)GetSkinHierarchyCB_761870, &h);
    out[0] = out[1] = out[2] = 0.0f;
    int parent = 0;
    int n = RpSkinGetNumBones((RpSkin *)skin);
    int stack[32];
    int* sp = stack;
    for (int i = 1; i < n; i++) {
        float m[16], inv[16], pm[16];
        memcpy(m, ((char*)RpSkinGetSkinToBoneMatrices((RpSkin *)skin)) + i * 0x40, 0x40);
        RwMatrixInvert((RwMatrix *)inv, (const RwMatrix *)m);
        memcpy(pm, ((char*)RpSkinGetSkinToBoneMatrices((RpSkin *)skin)) + parent * 0x40, 0x40);
        RwV3dTransformPoints((RwV3d *)(out + i * 3), (const RwV3d *)(inv + 12), 1, (const RwMatrix *)pm);
        unsigned f = h->pNodeInfo[i].flags;
        if (f & 2)
            *++sp = parent;
        if (f & 1)
            parent = *sp--;
        else
            parent = i;
    }
}

// destroys the current RW animation of a skinned atomic's hierarchy
// 0x762330
void* AtomicRemoveAnimFromSkin(char* atomic, void*) {
    if (RpSkinGeometryGetSkin(((RpAtomic*)atomic)->geometry)) {
        RpHAnimHierarchy* h = RpSkinAtomicGetHAnimHierarchy((const RpAtomic *)atomic);
        if (h) {
            RtAnimInterpolator* anim = h->currentAnim;
            if (anim->pCurrentAnim)
                RtAnimAnimationDestroy((RtAnimAnimation *)anim->pCurrentAnim);
            anim->pCurrentAnim = 0;
        }
    }
    return atomic;
}

extern float gLightMult;                                         // 0x94c614
extern float g_c0f744;                                           // 0xc0f744
extern CVector gTimeCycVec;                                      // 0xc0f74c
float Func_578d80();                                             // 0x578d80
float Func_578da0();                                             // 0x578da0
float Func_578dc0();                                             // 0x578dc0
float Func_578de0();                                             // 0x578de0
float Func_578df0();                                             // 0x578df0
float Func_578e00();                                             // 0x578e00
CVector* CrossProduct(CVector* out, CVector* a, CVector* b); // 0x5b3220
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
        RpLightSetColor((RpLight *)gAmbientLight, (const RwRGBAReal *)gAmbientCol);
    }
    if (gDirLight) {
        float c = (float)(g_c0f744 * 255.0 * 0.00390625);
        c = c * gLightMult;
        gDirCol_d13c0c[0] = c;
        gDirCol_d13c0c[1] = c;
        gDirCol_d13c0c[2] = c;
        RpLightSetColor((RpLight *)gDirLight, (const RwRGBAReal *)gDirCol_d13c0c);
        CVector dir = gTimeCycVec;
        CVector z;
        z.x = 0.0f;
        z.y = 0.0f;
        z.z = 1.0f;
        CVector t;
        CVector right = *CrossProduct(&t, &z, &dir);
        right.Normalise();
        CVector up = *CrossProduct(&t, &right, &dir);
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
        RwFrameTransform((RwFrame *)(*(void**)(gDirLight + 4)), (const RwMatrix *)(&m), (RwOpCombineType)0);
    }
}

// Drafts (behavioural, not matching): the original takes its operands in ebx/edi/esi.
// Array object: IntArrayDraft.h
extern IntArrayDraft gIntArr_d137a4;                 // 0xd137a4
extern IntArrayDraft gMutex_d13798;                  // 0xd13798
extern int gIndex_94d810;                            // 0x94d810
extern int gFlag_d1379c;                             // 0xd1379c
int Func_781980(void* s);                            // 0x781980
void Func_83bf70(void* p);                           // 0x83bf70

// Draft: the original takes the stream in ebx and the array in edi, returns the array or 0.
// 0x760c90
IntArrayDraft* Func_760c90(IntArrayDraft* arr, void* stream) {
    int a, b, n;
    gIndex_94d810 = 0;
    if (RwStreamFindChunk((RwStream *)stream, 1, (RwUInt32 *)(&a), (RwUInt32 *)(&b)) == 0)
        return nullptr;
    if (RwStreamRead((RwStream *)stream, &n, 4) != 4)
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
        if (RwStreamFindChunk((RwStream *)stream, 0xf, 0, (RwUInt32 *)(&tmp)) == 0)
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
            if (RwStreamFindChunk((RwStream *)stream, 0xf, 0, (RwUInt32 *)(&found)) == 0)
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
                RpGeometryDestroy((RpGeometry *)(intptr_t)(arr->data[i]));
        }
        RwFree((void *)((intptr_t)arr->data));
    }
    arr->count = 0;
    return arr;
}

int Func_83c1c0(void* stream, void* p);                            // 0x83c1c0
extern unsigned gBuf_d1378c[3];                                    // 0xd1378c: 12-byte header read by Func_761070
extern unsigned gValue_d137a0;                                     // 0xd137a0: set from the stream by Func_761070

// Draft: the original takes the stream in eax, the frame array in ebx and the geometry array as its stack argument.
// 0x760db0
RpAtomic* Func_760db0(void* stream, IntArrayDraft* frames, IntArrayDraft* geoms) {
    int size, version;
    int buf[4];
    if (RwStreamFindChunk((RwStream *)stream, 1, (RwUInt32 *)(&size), (RwUInt32 *)(&version)) == 0)
        return nullptr;
    if (RwStreamRead((RwStream *)stream, buf, size) != size)
        return nullptr;
    RpAtomic* atomic = RpAtomicCreate();
    if (atomic == nullptr)
        return nullptr;
    ((char*)atomic)[2] = (char)((unsigned char*)buf)[8];
    if (frames->count != 0)
        RpAtomicSetFrame(atomic, (RwFrame *)((char*)frames->data[buf[0]]));
    if (geoms->count != 0) {
        RpAtomicSetGeometry(atomic, (RpGeometry *)((char*)geoms->data[buf[1]]), 0);
        return atomic;
    }
    if (RwStreamFindChunk((RwStream *)stream, 0xf, 0, (RwUInt32 *)(&version)) != 0) {
        int geom = Func_781980(stream);
        if (geom != 0) {
            RpAtomicSetGeometry(atomic, (RpGeometry *)((char*)geom), 0);
            RpGeometryDestroy((RpGeometry *)(intptr_t)geom);
            return atomic;
        }
    }
    RpAtomicDestroy(atomic);
    return nullptr;
}

// Draft: the original takes the stream as its one stack argument and returns a bool in al.
// Callees and globals for the drafts 0x760ee0, 0x761120 and 0x761fd0 (defined elsewhere).
int* Func_760be0(int* arr, void* stream);         // 0x760be0 (written in unit_7587d0.cpp; the original takes arr in ebx, stream in edi)
extern char gRec_d137b0[];                        // 0xd137b0: 0x10-byte records (parent index, position)
extern char gBuilt_d13bb0;                        // 0xd13bb0: set once by Func_761fd0

// 0x760ee0
void* Func_760ee0(void* stream) {
    int size, version, tmp;
    int hdr[3];
    IntArrayDraft lock;
    if (RwStreamFindChunk((RwStream *)stream, 1, (RwUInt32 *)(&size), (RwUInt32 *)(&version)) == 0)
        return nullptr;
    if (RwStreamRead((RwStream *)stream, hdr, 0xc) != 0xc)
        return nullptr;
    char* clump = (char *)(RpClumpCreate());
    if (clump == nullptr)
        return nullptr;
    if (RwStreamFindChunk((RwStream *)stream, 0xe, 0, (RwUInt32 *)(&tmp)) == 0)
        return nullptr; // sic: the clump is not destroyed on this path
    if (Func_83c1c0(stream, (int*)&lock) == 0) {
        RpClumpDestroy((RpClump *)clump);
        return nullptr;
    }
    if (RwStreamFindChunk((RwStream *)stream, 0x1a, 0, (RwUInt32 *)(&tmp)) == 0) {
        Func_83bf70((int*)&lock);
        RpClumpDestroy((RpClump *)clump);
        return nullptr;
    }
    if (Func_760be0((int*)&lock, stream) == 0) {
        Func_83bf70((int*)&lock);
        RpClumpDestroy((RpClump *)clump);
        return nullptr;
    }
    *(int*)(clump + 4) = lock.data[0];
    for (int i = 0; i < hdr[0]; i++) {
        if (RwStreamFindChunk((RwStream *)stream, 0x14, 0, (RwUInt32 *)(&tmp)) == 0) {
            Func_760e90(&gIntArr_d137a4);
            Func_83bf70((int*)&lock);
            RpClumpDestroy((RpClump *)clump);
            return nullptr;
        }
        // draft: the original's second array argument is not recovered; geoms passed as the global
        RpAtomic* atomic = Func_760db0(stream, &lock, &gIntArr_d137a4);
        if (atomic == nullptr) {
            Func_760e90(&gIntArr_d137a4);
            Func_83bf70((int*)&lock);
            RpClumpDestroy((RpClump *)clump);
            return nullptr;
        }
        RpClumpAddAtomic((RpClump *)clump, atomic);
    }
    Func_760e90(&gIntArr_d137a4);
    Func_83bf70((int*)&lock);
    return clump;
}

// 0x761070
char Func_761070(void* stream) {
    int a, b, c;
    if (RwStreamFindChunk((RwStream *)stream, 1, (RwUInt32 *)(&a), (RwUInt32 *)(&b)) == 0)
        return 0;
    if (RwStreamRead((RwStream *)stream, gBuf_d1378c, 0xc) != 0xc)
        return 0;
    if (RwStreamFindChunk((RwStream *)stream, 0xe, 0, (RwUInt32 *)(&c)) == 0)
        return 0;
    if (Func_83c1c0(stream, &gMutex_d13798) == 0)
        return 0;
    if (RwStreamFindChunk((RwStream *)stream, 0x1a, 0, (RwUInt32 *)(&c)) == 0) {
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
    char* clump = (char *)(RpClumpCreate());
    if (clump == nullptr)
        return nullptr;
    RwStreamSkip((RwStream *)stream, (int)gValue_d137a0 - *(int*)((char*)stream + 0xc));
    IntArrayDraft* lock = &gMutex_d13798;
    if (Func_760d60(&gIntArr_d137a4, stream) == nullptr)
        goto fail;
    *(int*)(clump + 4) = lock->data[0];
    for (int i = 0; i < (int)gBuf_d1378c[0]; i++) {
        int sz;
        if (RwStreamFindChunk((RwStream *)stream, 0x14, 0, (RwUInt32 *)(&sz)) == 0)
            goto fail;
        RpAtomic* atomic = Func_760db0(stream, lock, &gIntArr_d137a4);
        if (atomic == nullptr)
            goto fail;
        RpClumpAddAtomic((RpClump *)clump, atomic);
    }
    Func_760e90(&gIntArr_d137a4);
    Func_83bf70((int*)lock);
    return clump;
fail:
    Func_760e90(&gIntArr_d137a4);
    Func_83bf70((int*)lock);
    RpClumpDestroy((RpClump *)clump);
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
bool Func_761a30(RpAtomic* obj) {
    unsigned flags = obj->geometry->flags;
    if (flags & 0x1000000 || !(flags & 1))
        return false;
    RpGeometry* geom = RpGeometryLock(obj->geometry, 0xfff);
    geom->flags = flags & ~1u;
    RpGeometryUnlock(geom);
    return true;
}

// Local declarations for callees of the drafts below (defined elsewhere).
void* Func_761bc0(void* material, void* data);                                         // 0x761bc0

// Callback for RpClumpForAllAtomics: walks the atomic's geometry materials with 0x761bc0.
// 0x761c00
void* Func_761c00(void* obj, void* data) {
    RpGeometryForAllMaterials(((RpAtomic*)obj)->geometry, (RpMaterialCallBack)Func_761bc0, data);
    return obj;
}

// 0x761c30
bool Func_761c30(void* clump, void* data) {
    RpClumpForAllAtomics((RpClump *)clump, (RpAtomicCallBack)Func_761c00, data);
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
    RpClumpForAllAtomics((RpClump *)clump, (RpAtomicCallBack)GetFirstAtomicCB_761680, &first);
    int skin = (int)(intptr_t)(RpSkinGeometryGetSkin((RpGeometry *)(intptr_t)(*(int*)((char*)first + 0x18))));
    void* hier = nullptr;
    RpClumpForAllAtomics((RpClump *)clump, (RpAtomicCallBack)GetSkinHierarchyCB_761870, &hier);
    *(int*)gRec_d137b0 = -1;
    *(int*)(gRec_d137b0 + 4) = 0;
    *(int*)(gRec_d137b0 + 8) = 0;
    *(int*)(gRec_d137b0 + 0xc) = 0;
    int parent = 0;
    int nBones = RpSkinGetNumBones((RpSkin *)(intptr_t)skin);
    int stack[32];
    int* sp = stack;
    int idx = 1;
    if (1 < nBones) {
        int off = 0x10;     // record offset, bone idx's record is at gRec_d137b0 + off
        int boneOff = 0x40; // matrix offset, 0x40 bytes per bone
        do {
            unsigned tmp[16], inv[16], pt[16];
            memcpy(tmp, (char*)RpSkinGetSkinToBoneMatrices((RpSkin *)(intptr_t)skin) + boneOff, 64);
            RwMatrixInvert((RwMatrix *)((float*)inv), (const RwMatrix *)((const float*)tmp)); // result unused by the original too
            memcpy(pt, (char*)RpSkinGetSkinToBoneMatrices((RpSkin *)(intptr_t)skin) + parent * 0x40, 64);
            float origin[4] = {0, 0, 0, 0};
            RwV3dTransformPoints((CVector*)(gRec_d137b0 + 4 + off), (CVector*)origin, 1, (const RwMatrix *)pt);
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

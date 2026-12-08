// Boundary: unproven (objmap medium confidence): the RenderWare helpers of the run 0x761260-0x762380:
// traversal callbacks, texture lookup, Im2D, render states. The stream readers and the skin and light code are
// split off by the globals they share (see ClumpStream.cpp, RwSkinLights.cpp).

#include "Placeable.h"
#include "ColourSet_577.h"
#include "DraftArg.h"
#include "IntArrayDraft.h"
#include "Vector.h"
#include "RpAtomic.h"
#include "RpLight.h"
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
#include "RwTexDictionary.h"
#include "RwStream.h"
#include "BoneTableEntry.h"
#include "RwHelpers.h"

static void SetRenderState(int s, unsigned v) { gRwEngineInstance->dOpenDevice.fpRenderStateSet(s, (void*)(uintptr_t)v); }

// 0x761260
void Func_761260() {}


// 0x761270
void Func_761270() {}

// 0x761290
void Func_761290() {}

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
    SetRenderState(0xf, (((gCurColours_c0f6a0.m_nSkyBottomRed | 0xffffff00) << 8 | gCurColours_c0f6a0.m_nSkyBottomGreen) << 8) | gCurColours_c0f6a0.m_nSkyBottomBlue);
    SetRenderState(0x10, 1);
    SetRenderState(0x14, 1);
    SetRenderState(0x1d, 5);
    SetRenderState(0x1e, 2);
}

// Default render states (RenderWare render state ids/values from the call sites).
// 0x7615a0
void SetDefaultRenderStates() {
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

typedef void* (*FrameCB_761)(void* frame, void* data);

// 0x761ac0
RpAtomic* Func_761ac0(RpAtomic* atomic, void* data) {
    bool* out = (bool*)data;
    RpGeometry* geom = atomic->geometry;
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
RpAtomic* Func_761b40(RpAtomic* atomic, void* data) {
    bool* out = (bool*)data;
    RpGeometry* geom = atomic->geometry;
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
    RpClumpForAllAtomics((RpClump *)clump, Func_761ac0, &ok);
    return ok;
}

// 0x761b90
bool Func_761b90(void* clump) {
    bool ok = true;
    RpClumpForAllAtomics((RpClump *)clump, Func_761b40, &ok);
    return ok;
}

// 0x761680
RpAtomic* GetFirstAtomicCB_761680(RpAtomic* atomic, void* data) {
    *(void**)data = atomic;
    return 0;
}
// first atomic of the clump
// 0x761690
void* GetFirstAtomic(void* clump) {
    void* a = 0;
    RpClumpForAllAtomics((RpClump *)clump, GetFirstAtomicCB_761680, &a);
    return a;
}
// stops at the first atomic whose geometry has 2d effects
// 0x7616c0
RpAtomic* Get2dEffectAtomicCB_7616c0(RpAtomic* atomic, void* data) {
    int* fx = *RWPLUGINOFFSET(int*, atomic->geometry, gC2dEffectPluginOffset);
    if (fx && *fx) {
        *(void**)data = atomic;
        return 0;
    }
    return atomic;
}
// 0x7616f0
RpAtomic* GetFirstAtomic_7616f0(RpClump* clump) {
    void* a = 0;
    RpClumpForAllAtomics(clump, Get2dEffectAtomicCB_7616c0, &a);
    return (RpAtomic*)a;
}
// 0x761720
RwObject* GetFirstObjectCB_761720(RwObject* obj, void* data) {
    *(void**)data = obj;
    return 0;
}
// first object (atomic) attached to the frame
// 0x761730
void* GetFirstObject(void* frame) {
    void* o = 0;
    RwFrameForAllObjects((RwFrame *)frame, GetFirstObjectCB_761720, &o);
    return o;
}
// 0x761760
RwFrame* GetFirstChildCB_761760(RwFrame* frame, void* data) {
    *(void**)data = frame;
    return 0;
}
// first child frame
// 0x761770
void* GetFirstChild(void* frame) {
    void* c = 0;
    RwFrameForAllChildren((RwFrame *)frame, GetFirstChildCB_761760, &c);
    return c;
}

// 0x761870
RpAtomic* GetSkinHierarchyCB_761870(RpAtomic* atomic, void* data) {
    *(void**)data = RpSkinAtomicGetHAnimHierarchy((const RpAtomic *)atomic);
    return 0;
}
// hierarchy of the clump's (first) skinned atomic
// 0x761890
void* GetAnimHierarchyFromSkinClump(void* clump) {
    void* h = 0;
    RpClumpForAllAtomics((RpClump *)clump, GetSkinHierarchyCB_761870, &h);
    return h;
}
// texture callback: keeps the texture, stops the walk
// 0x7617a0
RwTexture* Func_7617a0(RwTexture* tex, void* data) {
    *(void**)data = tex;
    return 0;
}
// the dictionary's first texture
// 0x7617b0
void* GetFirstTexture(void* txd) {
    void* t = 0;
    RwTexDictionaryForAllTextures((const RwTexDictionary *)txd, Func_7617a0, &t);
    return t;
}

char g_94d814_761 = 1; // 0x94d814
// atomic callback: adds the atomic's bounding-sphere centre (world: LTM or modelling matrix of the
// clump's frame) to *sum
// 0x7617e0
RpAtomic* Func_7617e0(RpAtomic* atomic, void* data) {
    CVector* sum = (CVector*)data;
    RpClump* clump = atomic->clump;
    CVector c;
    if (g_94d814_761) {
        if (atomic->flags & 2)
            _rpAtomicResyncInterpolatedSphere(atomic);
        RwV3dTransformPoints(&c, &atomic->boundingSphereCentre, 1, RwFrameGetLTM(clump->object.parent));
    } else {
        if (atomic->flags & 2)
            _rpAtomicResyncInterpolatedSphere(atomic);
        RwV3dTransformPoints(&c, &atomic->boundingSphereCentre, 1, &clump->object.parent->modelling);
    }
    sum->x = sum->x + c.x;
    sum->y = c.y + sum->y;
    sum->z = sum->z + c.z;
    return atomic;
}

// depth-first search for the frame hierarchy
// 0x7618c0
RwFrame* GetAnimHierarchyCB_7618c0(RwFrame* frame, void* data) {
    void* h = RpHAnimFrameGetHierarchy(frame);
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
    void* r = RpHAnimFrameGetHierarchy((RwFrame *)frame);
    if (!r) {
        RwFrameForAllChildren((RwFrame *)frame, GetAnimHierarchyCB_7618c0, &h);
        r = h;
    }
    h = r;
    if (!h)
        RwFrameForAllChildren((RwFrame *)frame, GetAnimHierarchyCB_7618c0, &h);
    return h;
}
// 0x761960
void* GetAnimHierarchyFromClump(void* clump) {
    return GetAnimHierarchyFromFrame(((RwObject*)clump)->parent);
}
// copies bone matrix [index] of the skin in eax at entry to dst (the original reads eax as found at entry)
#ifdef GTA_PORT
void Func_7619c0(void* skin, void* dst, int index) { // the skin comes in eax in the original
#else
// 0x7619c0
void Func_7619c0(void* dst, int index) {
    void* skin;
    __asm { mov skin, eax }
#endif
    memcpy(dst, RpSkinGetSkinToBoneMatrices((RpSkin*)skin) + index, 0x40);
}
// the same matrix, inverted into dst
#ifdef GTA_PORT
void Func_7619f0(void* skin, void* dst, int index) { // the skin comes in eax in the original
#else
// 0x7619f0
void Func_7619f0(void* dst, int index) {
    void* skin;
    __asm { mov skin, eax }
#endif
    float m[16];
    memcpy(m, RpSkinGetSkinToBoneMatrices((RpSkin*)skin) + index, 0x40);
    RwMatrixInvert((RwMatrix *)((float*)dst), (const RwMatrix *)m);
}
// 0x761ab0
RpHAnimHierarchy* Func_761ab0(RpAtomic* a0) { return RpSkinAtomicGetHAnimHierarchy(a0); }

// material callback: the texture's filter mode (+0x50) to the data's low byte (the data is a value, not a pointer)
// 0x761bc0
RpMaterial* Func_761bc0(RpMaterial* mat, void* data) {
    RwTexture* tex = mat->texture;
    if (tex)
        tex->filter = (unsigned char)(intptr_t)data;
    return mat;
}
// every material texture of the atomic's geometry to that filter mode
// 0x761be0
bool Func_761be0(RpAtomic* atomic, int filter) {
    RpGeometryForAllMaterials(atomic->geometry, Func_761bc0, (void*)(intptr_t)filter);
    return true;
}

// RwIm2DRenderPrimitive through the engine table (+0x30).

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
                int index = _rpMaterialListFindMaterialIndex(list, material);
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

// 0x761cc0
void* FindTextureByKey(void* dictionary, unsigned key) {
    RwLLLink* head = &((RwTexDictionary*)dictionary)->texturesInDict.link;
    for (RwLLLink* entry = head->next; entry != head; entry = entry->next) {
        RwTexture* texture = rwLLLinkGetData(entry, RwTexture, lInDictionary);
        const char* name = texture->name;
        if (name && HashKeyUpper(name) == key)
            return texture;
    }
    return 0;
}

// 0x761d00
int Im2DRenderPrimitive(int type, void* verts, int n) {
    return gRwEngineInstance->dOpenDevice.fpIm2DRenderPrimitive(type, verts, n);
}

// RwIm2DRenderLine through the engine table (+0x28): verts, count, the two vertex indices
// 0x761d30
RwBool RwIm2DRenderLine(RwIm2DVertex* verts, RwInt32 n, RwInt32 v1, RwInt32 v2) {
    return gRwEngineInstance->dOpenDevice.fpIm2DRenderLine(verts, n, v1, v2);
}

extern DWORD g_lastPhysUsed; // 0xd137ac , previous result of GetPhysMemoryUsedDelta

// RenderWare engine table +0x34: indexed 2D primitive
// 0x761d10 target: ?Im2DRenderIndexed@@YAHHPAXH0H@Z
__declspec(noinline) int Im2DRenderIndexed(int prim, void* verts, int nv, void* idx, int ni) {
    return gRwEngineInstance->dOpenDevice.fpIm2DRenderIndexedPrimitive(prim, verts, nv, idx, ni);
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
RpAtomic* Func_761d70(RpAtomic* atomic, void* data) {
    float* sphere = (float*)data;
    RpClump* clump = atomic->clump;
    if (atomic->flags & 2)
        _rpAtomicResyncInterpolatedSphere(atomic);
    CVector c;
    if (!g_94d814_761) {
        if (atomic->flags & 2)
            _rpAtomicResyncInterpolatedSphere(atomic);
        RwV3dTransformPoints(&c, &atomic->boundingSphereCentre, 1, &clump->object.parent->modelling);
    } else {
        if (atomic->flags & 2)
            _rpAtomicResyncInterpolatedSphere(atomic);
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
RpMaterial* Func_761bc0(RpMaterial* material, void* data);                             // 0x761bc0

// Callback for RpClumpForAllAtomics: walks the atomic's geometry materials with 0x761bc0.
// 0x761c00
RpAtomic* Func_761c00(RpAtomic* obj, void* data) {
    RpGeometryForAllMaterials(obj->geometry, Func_761bc0, data);
    return obj;
}

// 0x761c30
bool Func_761c30(void* clump, void* data) {
    RpClumpForAllAtomics((RpClump *)clump, Func_761c00, data);
    return true;
}

// Thunk: tail-jumps to the RenderWare engine's function at vtable slot +0x2c (args stay on the stack).
#ifdef GTA_PORT
void Func_761d20() { GTA_PORT_TODO("RenderWare engine slot +0x2c thunk (arguments unknown)"); }
#else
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
#endif

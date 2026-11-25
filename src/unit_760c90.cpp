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

// Unit 0x760c90-0x762390 (split from platform/unit_70a21d.cpp; start: medium objmap boundary): RenderWare helpers
// (first atomic / object / child, anim hierarchy, skin).
extern char* gRwEngineInstance; // 0xd23664: RenderWare engine instance (function table)
static void SetRenderState(int s, unsigned v) { (*(int (**)(int, unsigned))(gRwEngineInstance + 0x20))(s, v); }

// Empty.
// 0x761260
void Func_761260() {}

extern char* gRwEngineInstance; // 0xd23664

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

// RwIm2DRenderPrimitive through the engine table (+0x30).
// 0x761d00
int Im2DRenderPrimitive(int type, void* verts, int n) {
    return (*(int (**)(int, void*, int))(gRwEngineInstance + 0x30))(type, verts, n);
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

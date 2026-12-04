#include "Entity.h"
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
#include "Unk_70a21d.h"
#include "VehicleModelInfo.h"
#include "RwGlobals.h"
#include "BaseModelInfo.h"
void Func_767140(int);                      // 0x767140
void RpMaterialSetTexture_7823b0(int, int); // 0x7823b0

// Unit 0x7667c0-0x768cb0 (split from platform/unit_70a21d.cpp; start: low objmap boundary, behaviour agrees): atomic /
// clump helpers (flags, model ids, frame hierarchy ids).
int Func_825a70(int size, unsigned id, PluginCB ctor, PluginCB dtor, PluginCB copy); // 0x825a70
int Func_780590(int size, unsigned id, PluginCB ctor, PluginCB dtor, PluginCB copy); // 0x780590
int Func_7805c0(int size, unsigned id, PluginCB ctor, PluginCB dtor, PluginCB copy); // 0x7805c0
extern int gPlugin_94d87c;                                                           // 0x94d87c
extern int gPlugin_94d880;                                                           // 0x94d880
extern int gPlugin_94d884;                                                           // 0x94d884

// ---- Callbacks of plugins 0x253f200 (two shorts: -1, 0), 0x253f202 (an int), 0x253f201 (a
// function pointer and 0xff).
struct CNode_7674f0 {
    char pad_0[0xc];
    CNode_7674f0* prev; // +0xc
    CNode_7674f0* next; // +0x10
    void InsertAfter_7674f0(CNode_7674f0* n);
};

// 0x7674f0
void CNode_7674f0::InsertAfter_7674f0(CNode_7674f0* n) {
    n->next = next;
    next->prev = n;
    n->prev = this;
    next = n;
}

extern float g_d1404c; // 0xd1404c

// 0x767530
void Func_767530(char* atomic, float f) {
    if (f < g_d1404c)
        *(unsigned short*)(atomic + gPlugin_94d87c + 2) &= ~0x2000;
    else
        *(unsigned short*)(atomic + gPlugin_94d87c + 2) |= 0x2000;
}

// 0x7667c0
void* Func_7667c0(void* obj, int, int) {
    *(short*)((char*)obj + gPlugin_94d87c) = -1;
    *(short*)((char*)obj + gPlugin_94d87c + 2) = 0;
    return obj;
}

// 0x7667f0
void* Func_7667f0(void* dst, int src, int) {
    *(short*)((char*)dst + gPlugin_94d87c) = *(short*)((char*)src + gPlugin_94d87c);
    *(short*)((char*)dst + gPlugin_94d87c + 2) = *(short*)((char*)src + gPlugin_94d87c + 2);
    return dst;
}

// 0x766820
void* Func_766820(void* obj, int, int) { return obj; }

// 0x766830
void* Func_766830(void* obj, int, int) {
    *(int*)((char*)obj + gPlugin_94d880) = 0;
    return obj;
}

// 0x766850
void* Func_766850(void* dst, int src, int) {
    *(int*)((char*)dst + gPlugin_94d880) = *(int*)((char*)src + gPlugin_94d880);
    return dst;
}

// 0x766870
void* Func_766870(void* obj, int, int) { return obj; }

// 0x766880
void* Func_766880(void* dst, int src, int) {
    *(int*)((char*)dst + gPlugin_94d884) = *(int*)((char*)src + gPlugin_94d884);
    return dst;
}

// 0x7668a0
void* Func_7668a0(void* obj, int, int) { return obj; }

// the atomic's model index (plugin +0)
// 0x7668d0
int GetAtomicModel(void* atomic) { return *(short*)((char*)atomic + gPlugin_94d87c); }

void Func_767130(); // 0x767130

extern float g_bfc538;        // 0xbfc538: draw distance factor
extern float g_bfc53c;        // 0xbfc53c
extern void* g_d14054;        // 0xd14054: current camera
extern char* g_d14058;        // 0xd14058: its frame's position
extern float g_d14030;        // 0xd14030
extern float g_d14034;        // 0xd14034
extern float g_d14038;        // 0xd14038
extern float g_d1403c;        // 0xd1403c
extern float g_d14040;        // 0xd14040
extern float g_d14044;        // 0xd14044
extern float g_d14048;        // 0xd14048
extern float g_d1404c;        // 0xd1404c
void AtomicDefaultRenderCB(); // 0x77d9b0 (RenderWare)
extern int gPlugin_94d87c;    // 0x94d87c: plugin offset of the model id in an atomic
// 0x7668b0
void SetAtomicModelId(char* atomic, short id) {
    *(short*)(atomic + gPlugin_94d87c) = id;
}

extern CBaseModelInfo* gModelInfos[]; // 0xb12818
// the atomic's model info (plugin 0x253f200 model index), 0 without one
// 0x7668f0
void* GetAtomicModelInfo(char* atomic) {
    unsigned short id = *(unsigned short*)(atomic + gPlugin_94d87c);
    if (id == 0xffff)
        return 0;
    return ((char*)gModelInfos[(short)id]);
}

// sets atomic flags
// 0x766920
void SetUpgradeAtomicFlags(char* atomic, short flags) {
    *(short*)(atomic + gPlugin_94d87c + 2) = flags;
}

// 0x766940
void AddUpgradeAtomicFlags(char* atomic, unsigned short flag) { *(unsigned short*)(gPlugin_94d87c + atomic + 2) |= flag; }
extern float g_bfc538;       // 0xbfc538
extern float gStreamRange;   // 0xc077a4
extern float gEvictBigScale; // 0x940134 (distance scale for entities with flag 0x100 at +0x1c)
// the alpha an entity of model mi fades to at camera distance dist: full up to its draw distance
// (lod distance or bounding radius + stream range), then down over 20 units (more for far models)
// 0x766bb0
int GetObjectFadeAlpha_766bb0(char* mi, char* e, float dist) {
    float fade = 20.0f;
    float lod = g_bfc538 * *(float*)(mi + 0x18);
    float r = *(float*)(*(char**)(mi + 0x14) + 0x24) + gStreamRange;
    float d = r > lod ? lod : r;
    if (!*(void**)(e + 0x30)) {
        float raw = *(float*)(mi + 0x18);
        float m = d > raw ? raw : d;
        if (m > 150.0f)
            fade = (float)(m / 15.0 + 10.0);
        if (*(unsigned*)(e + 0x1c) & 0x100)
            d = d * gEvictBigScale;
    }
    float f = (float)((d + 20.0 - dist) / fade);
    if (1.0f < f)
        f = 1.0f;
    return (int)((unsigned char)mi[0xc] * f);
}

// clears atomic flags (atomic plugin 0x94d87c, short at +2)
// 0x7669a0
void ClearAtomicFlags(char* atomic, unsigned flags) {
    *(unsigned short*)(gPlugin_94d87c + atomic + 2) &= ~(unsigned short)flags;
}

// 0x7669c0
void* ClearAtomicFlagCB_7669c0(char* atomic, void* flag) {
    *(unsigned short*)(gPlugin_94d87c + atomic + 2) &= ~(unsigned short)(intptr_t)flag;
    return atomic;
}
void RpClumpForAllAtomics_77e360(void* clump, void* (*cb)(char*, void*), void* data); // 0x77e360
// 0x7669e0
void ClearClumpAtomicFlag(void* clump, int flag) {
    RpClumpForAllAtomics_77e360(clump, ClearAtomicFlagCB_7669c0, (void*)flag);
}
// 0x766a00
unsigned GetAtomicFlags(char* atomic) { return *(unsigned short*)(gPlugin_94d87c + atomic + 2); }

// the visibility-plugin flags word of an atomic (after its model id)
// 0x766a20
void SetAtomicFlags(char* atomic, short flags) {
    *(short*)(atomic + gPlugin_94d87c + 2) = flags;
}

// 0x766a40
unsigned short Func_766a40(void* atomic) {
    return *(unsigned short*)((char*)atomic + gPlugin_94d87c + 2);
}
extern RwGlobals* gRwEngineInstance_766; // 0xd23664

void* AtomicDefaultRenderCB(char* atomic); // 0x77d9b0
extern double g_8a22f8;                    // 0x8a22f8 (-0.3)
extern float g_8a251c;                     // 0x8a251c (8.0)
void* RwFrameGetLTM(void* frame);          // 0x8251a0
float RwV3dLength(const CVector* v);       // 0x8222d0 (RenderWare)

// 0x766a90
void* Func_766a90(char* atomic) {
    CMatrix* m = (CMatrix*)RwFrameGetLTM(*(void**)(atomic + 4));
    CVector* camera = (CVector*)g_d14058;
    CVector d = {m->pos.x - camera->x, m->pos.y - camera->y, m->pos.z - camera->z};
    float len = RwV3dLength(&d);
    float dot = m->up.x * d.x + m->up.y * d.y + m->up.z * d.z;
    if (dot < g_8a22f8 * len && len > g_8a251c)
        return atomic;
    AtomicDefaultRenderCB(atomic);
    return atomic;
}

// renders the atomic with every material's alpha clamped to `alpha` (geometry modulate flag on)
// 0x766b30
void RenderAtomicWithAlpha_766b30(char* atomic, int alpha) {
    char* geo = *(char**)(atomic + 0x18);
    unsigned f = *(unsigned*)(geo + 8);
    *(unsigned*)(geo + 8) = f | 0x40;
    unsigned char saved[152];
    int n = 0;
    for (; n < *(int*)(geo + 0x24); n++) {
        char* m = (*(char***)(geo + 0x20))[n];
        saved[n] = m[7];
        if (alpha < (int)(unsigned char)m[7])
            m[7] = (char)alpha;
    }
    AtomicDefaultRenderCB(atomic);
    for (; n != 0; n--)
        (*(char***)(geo + 0x20))[n - 1][7] = saved[n - 1];
    *(unsigned*)(geo + 8) = f;
}

// 0x766ca0
void Func_766ca0(char* e) {
    typedef void (*RS)(int, int);
    if (e[0x12] & 4)
        ((*(RS*)&gRwEngineInstance_766->dOpenDevice.fpRenderStateSet))(0xb, 2);
}

// 0x766cc0
void Func_766cc0(char* e) {
    typedef void (*RS)(int, int);
    if (e[0x12] & 4)
        ((*(RS*)&gRwEngineInstance_766->dOpenDevice.fpRenderStateSet))(0xb, 6);
}

// the same, additive (dest blend 2) for entities with flag 4 at +0x12
// 0x766ce0
void Func_766ce0(char* e, char* atomic, int alpha) {
    typedef void (*RS)(int, int);
    if (e[0x12] & 4)
        ((*(RS*)&gRwEngineInstance_766->dOpenDevice.fpRenderStateSet))(0xb, 2);
    RenderAtomicWithAlpha_766b30(atomic, alpha);
    if (e[0x12] & 4)
        ((*(RS*)&gRwEngineInstance_766->dOpenDevice.fpRenderStateSet))(0xb, 6);
}

// 0x766d30
void* RenderClumpAtomicWithAlpha_766d30(char* atomic, void* data) {
    if (atomic[2] & 4)
        RenderAtomicWithAlpha_766b30(atomic, *static_cast<int*>(data));
    return atomic;
}

// 0x766d60
void RenderClumpWithAlpha_766d60(char* model, char* clump, int alpha) {
    typedef void (*RS)(int, int);
    if (model[0x12] & 4)
        ((*(RS*)&gRwEngineInstance_766->dOpenDevice.fpRenderStateSet))(0xb, 2);
    RpClumpForAllAtomics_77e360(clump, RenderClumpAtomicWithAlpha_766d30, &alpha);
    if (model[0x12] & 4)
        ((*(RS*)&gRwEngineInstance_766->dOpenDevice.fpRenderStateSet))(0xb, 6);
}

__declspec(noinline) float VehicleAtomicViewDepth_766db0(const CMatrix* atomic, const CMatrix* clump, unsigned flags); // 0x766db0

// Signed component of the atom-to-camera offset along the clump axes enabled by the visibility plugin.
// 0x766db0
float VehicleAtomicViewDepth_766db0(const CMatrix* atomic, const CMatrix* clump, unsigned flags) {
    const CVector* camera = (const CVector*)g_d14058;
    CVector delta = {atomic->pos.x - camera->x, atomic->pos.y - camera->y, atomic->pos.z - camera->z};
    float depth = 0.0f;
    if (flags & 0x30)
        depth = delta.x * clump->up.x + delta.y * clump->up.y + delta.z * clump->up.z;
    else if (flags & 0xc)
        depth = delta.x * clump->right.x + delta.y * clump->right.y + delta.z * clump->right.z;
    if (flags & 0x24)
        depth = -depth;
    if (flags & 0x8000) {
        float vertical = delta.x * clump->at.x + delta.y * clump->at.y + delta.z * clump->at.z;
        depth = (float)(depth + vertical * ((flags & 0x300) ? 0.25 : 2.5));
    }
    if (flags & 0x300) {
        float forward = delta.x * clump->up.x + delta.y * clump->up.y + delta.z * clump->up.z;
        if (flags & 0x100)
            forward = -forward;
        if ((depth < 0.0f && forward < 0.0f) || (0.0f < depth && 0.0f < forward))
            depth += forward;
    }
    return depth;
}

// atomic render callback (+0x48), RW's default for 0
// 0x766f60
int Func_766f60(int a0, int a1) {
    RpMaterialSetTexture_7823b0(a0, a1);
    return a0;
}

void RpGeometryForAllMaterials_780f80(void* geo, void* cb, void* data); // 0x780f80
extern void* gPlugin_c10254;                                            // 0xc10254: callback data for the geometry material walk
// runs Func_766f60 over the atomic's geometry materials if the global is set, then the default render callback
// 0x766f80
char* Func_766f80(char* atomic) {
    if (gPlugin_c10254)
        RpGeometryForAllMaterials_780f80(*(char**)(atomic + 0x18), (void*)Func_766f60, gPlugin_c10254);
    AtomicDefaultRenderCB(atomic);
    return atomic;
}

// 0x766fb0
void SetAtomicRenderCB(char* atomic, void (*cb)()) {
    if (!cb)
        cb = AtomicDefaultRenderCB;
    *(void (**)())(atomic + 0x48) = cb;
    if (!cb)
        *(void (**)())(atomic + 0x48) = AtomicDefaultRenderCB;
}

// camera for the visibility checks and the squared LOD distances
// 0x766fe0
void Func_766fe0(void* cam) {
    float a = g_bfc538, b = g_bfc53c;
    g_d14054 = cam;
    g_d14058 = *(char**)((char*)cam + 4) + 0x40;
    g_d14034 = (float)((a * 20.0) * (a * 20.0));
    g_d14030 = (float)((a * 50.0) * (a * 50.0));
    g_d1404c = (float)((b * 45.0) * (b * 45.0));
    g_d14048 = (float)((b * 70.0) * (b * 70.0));
    float v = (float)((b * 150.0) * (b * 150.0));
    g_d14044 = v;
    g_d14040 = v;
    g_d1403c = (float)((a * 60.0) * (a * 60.0));
    g_d14038 = (float)((a * 70.0) * (a * 70.0));
}
// the hierarchy id of the atomic's frame
// 0x7671b0
void Func_7671b0(int a0) { Func_767140(a0); }

// 0x7671c0
int GetAtomicHierarchyId(char* atomic) { return *(int*)(gPlugin_94d880 + *(char**)(atomic + 4)); }

// frame hierarchy id (frame plugin at 0x94d880)
// 0x7670f0
void SetFrameHierarchyId(char* frame, int id) { *(int*)(gPlugin_94d880 + frame) = id; }
// 0x767110
int GetFrameHierarchyId(char* frame) { return *(int*)(gPlugin_94d880 + frame); }
// the second int of plugin 0x253f201 (0xff after the ctor 0x767570)
// 0x767200
void SetClumpPluginInt(char* obj, int v) { *(int*)(obj + gPlugin_94d884 + 4) = v; }

extern int gCurrArea;                    // 0xbffbe4
void RenderOneEntity_569290(CEntity* e); // 0x569290

// Entity render callback for the sorted lists. A distance-fading entity
// renders its atomic or clump with the computed alpha.
// 0x767260
void Func_767260(CEntity* e, float dist) {
    typedef void (*RS)(int, int);
    if (!e->m_rwObject)
        return;
    char* model = static_cast<char*>(((char*)gModelInfos[static_cast<short>(e->m_modelIndex)]));
    if (model[0x12] & 8)
        ((*(RS*)&gRwEngineInstance_766->dOpenDevice.fpRenderStateSet))(8, 0);
    if (e->m_flags & 0x8000) {
        ((*(RS*)&gRwEngineInstance_766->dOpenDevice.fpRenderStateSet))(0x1e, 0);
        int alpha = GetObjectFadeAlpha_766bb0(model, reinterpret_cast<char*>(e), dist);
        e->m_flags |= 0x2000;
        if (!(e->m_flags & 0x8000000))
            ((*(RS*)&gRwEngineInstance_766->dOpenDevice.fpRenderStateSet))(0x14, 1);
        bool lighting = e->SetupLighting();
        char* object = static_cast<char*>(e->m_rwObject);
        if (object[0] == 1)
            Func_766ce0(model, object, alpha);
        else
            RenderClumpWithAlpha_766d60(model, object, alpha);
        e->RemoveLighting(lighting);
        e->m_flags &= ~0x2000;
        if (!(e->m_flags & 0x8000000))
            ((*(RS*)&gRwEngineInstance_766->dOpenDevice.fpRenderStateSet))(0x14, 2);
    } else {
        if (!gCurrArea && !(model[0x12] & 8))
            ((*(RS*)&gRwEngineInstance_766->dOpenDevice.fpRenderStateSet))(0x1e, 100);
        else
            ((*(RS*)&gRwEngineInstance_766->dOpenDevice.fpRenderStateSet))(0x1e, 0);
        RenderOneEntity_569290(e);
    }
    if (model[0x12] & 8)
        ((*(RS*)&gRwEngineInstance_766->dOpenDevice.fpRenderStateSet))(8, 1);
}
// 0x767220
int GetClumpPluginInt(char* obj) { return *(int*)(obj + gPlugin_94d884 + 4); }

// 0x767570
void* Func_767570(void* obj, int, int) {
    *(void (**)())((char*)obj + gPlugin_94d884) = Func_767130;
    *(int*)((char*)obj + gPlugin_94d884 + 4) = 0xff;
    return obj;
}

// Plugins 0x253f200 (4 bytes), 0x253f202 (4), 0x253f201 (8); the second isn't checked.
// 0x7675a0
int Func_7675a0() {
    gPlugin_94d87c = Func_780590(4, 0x253f200, Func_7667c0, Func_766820, Func_7667f0);
    gPlugin_94d880 = Func_825a70(4, 0x253f202, Func_766830, Func_766870, Func_766850);
    gPlugin_94d884 = Func_7805c0(8, 0x253f201, Func_767570, Func_7668a0, Func_766880);
    return gPlugin_94d87c != -1 && gPlugin_94d884 != -1;
}

// Doubly linked list with sentinel nodes and a preallocated free list (names ours). Two instances:
// 12-byte data (0x768140, sorted by a float key: the sentinels' keys are set to 0 and 1e8) and
// 4-byte data (0x768240).
template <class T>
struct CLinkNode_768140 {
    T data;
    CLinkNode_768140<T>* prev;
    CLinkNode_768140<T>* next;
};
template <class T>
struct CLinkList_768140 {
    CLinkNode_768140<T> usedHead, usedTail, freeHead, freeTail;
    CLinkNode_768140<T>* nodes;
    void Init(int n) {
        nodes = new CLinkNode_768140<T>[n];
        freeHead.next = &freeTail;
        freeTail.prev = &freeHead;
        usedHead.next = &usedTail;
        usedTail.prev = &usedHead;
        for (int i = n - 1; i >= 0; i--) {
            CLinkNode_768140<T>* p = &nodes[i];
            p->next = freeHead.next;
            freeHead.next->prev = p;
            p->prev = &freeHead;
            freeHead.next = p;
        }
    }
    // a free node with a copy of d, before the first used node whose key is not below d's; 0 if none free
    __declspec(noinline) CLinkNode_768140<T>* InsertSorted(T* d) {
        CLinkNode_768140<T>* n = usedHead.next;
        while (n != &usedTail && !(d->key <= n->data.key))
            n = n->next;
        CLinkNode_768140<T>* f = freeHead.next;
        if (f == &freeTail)
            return 0;
        f->data = *d;
        f->next->prev = f->prev;
        f->prev->next = f->next;
        n = n->prev;
        f->next = n->next;
        n->next->prev = f;
        f->prev = n;
        n->next = f;
        return f;
    }
    // every used node back onto the free list
    __declspec(noinline) void RemoveAll() {
        while (usedHead.next != &usedTail) {
            CLinkNode_768140<T>* n = usedHead.next;
            n->next->prev = n->prev;
            n->prev->next = n->next;
            n->next = freeHead.next;
            freeHead.next->prev = n;
            n->prev = &freeHead;
            freeHead.next = n;
        }
    }
};
struct CData12_768140 {
    int a, b;
    float key;
};
struct CSortedList_d14068 {
    CLinkList_768140<CData12_768140> list;
    int pad;
}; // 0x58 bytes
extern CSortedList_d14068 gSortedLists_d14068[5]; // 0xd14068
extern CLinkList_768140<int> gList;               // 0xd1421c

struct CModelVirt_767 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual char GetModelType();
}; // +0x10
void* RwFrameGetLTM(void* frame);                  // 0x8251a0
extern float gVehicleElevationAngle_d14028;        // 0xd14028
extern float gVehicleCameraDistanceSquared_d1402c; // 0xd1402c

// 0x766a70
char* VehicleAtomicRenderCB_766a70(char* atomic) {
    AtomicDefaultRenderCB(atomic);
    return atomic;
}

// 0x766f30
char* RenderVehicleLoDetail_766f30(char* atomic) {
    if (g_d14040 <= gVehicleCameraDistanceSquared_d1402c)
        AtomicDefaultRenderCB(atomic);
    return atomic;
}

// 0x7673a0
float DistanceFromCameraSquared_7673a0(void* frame) {
    const float* position = (const float*)((const char*)RwFrameGetLTM(frame) + 0x30);
    const float* camera = (const float*)g_d14058;
    CVector offset = {position[0] - camera[0], position[1] - camera[1], position[2] - camera[2]};
    return offset.x * offset.x + offset.y * offset.y + offset.z * offset.z;
}

// 0x767900
void Func_767900(void* rwObject) {
    const char* object = (const char*)rwObject;
    if (object[0] == 2) {
        char* frame = *(char**)(object + 4);
        gVehicleCameraDistanceSquared_d1402c = DistanceFromCameraSquared_7673a0(frame);
        const float* camera = (const float*)g_d14058;
        const float* position = (const float*)(frame + 0x40);
        CVector offset = {camera[0] - position[0], camera[1] - position[1], camera[2] - position[2]};
        float horizontal = sqrtf(offset.x * offset.x + offset.y * offset.y);
        gVehicleElevationAngle_d14028 = atan2f(offset.z, horizontal);
    }
}

// 0x767980
char* RenderVehicleLoDetailAlpha_767980(char* atomic) {
    if (gVehicleCameraDistanceSquared_d1402c >= g_d14048) {
        *(unsigned short*)(atomic + gPlugin_94d87c + 2) |= 0x2000;
        char* clump = *(char**)(atomic + 0x3c);
        int alpha = *(int*)(clump + gPlugin_94d884 + 4);
        if (alpha == 255) {
            AtomicDefaultRenderCB(atomic);
            return atomic;
        }
        RenderAtomicWithAlpha_766b30(atomic, alpha);
        return atomic;
    }
    return atomic;
}

static unsigned short VehicleHiDetailFlags_767(char* atomic, float distance) {
    unsigned short& flags = *(unsigned short*)(atomic + gPlugin_94d87c + 2);
    if (g_d1404c <= distance)
        flags |= 0x2000;
    else
        flags &= ~0x2000;
    return flags;
}

static float VehicleAtomicSortDepth_767(char* atomic, void* clumpFrame, unsigned short flags) {
    const CMatrix* atomicMatrix = (const CMatrix*)RwFrameGetLTM(*(void**)(atomic + 4));
    const CMatrix* clumpMatrix = (const CMatrix*)RwFrameGetLTM(clumpFrame);
    return VehicleAtomicViewDepth_766db0(atomicMatrix, clumpMatrix, flags);
}

static char* RenderVehicleHiDetailOpaque_767(char* atomic, float lodDistance) {
    float distance = gVehicleCameraDistanceSquared_d1402c;
    if (lodDistance <= distance)
        return atomic;
    unsigned short flags = VehicleHiDetailFlags_767(atomic, distance);
    char* clump = *(char**)(atomic + 0x3c);
    void* clumpFrame = *(void**)(clump + 4);
    if (g_d14034 < distance && !(flags & 0x400) && gVehicleElevationAngle_d14028 < 0.20000000298023224) {
        float depth = VehicleAtomicSortDepth_767(atomic, clumpFrame, flags);
        if (0.0f < depth && ((flags & 0x80) || gVehicleCameraDistanceSquared_d1402c * 0.10000000149011612 < depth * depth))
            return atomic;
    }
    AtomicDefaultRenderCB(atomic);
    return atomic;
}

// 0x7679e0
char* RenderVehicleHiDetail_7679e0(char* atomic) {
    return RenderVehicleHiDetailOpaque_767(atomic, g_d14048);
}

// 0x767af0
char* RenderVehicleBigHi_767af0(char* atomic) {
    return RenderVehicleHiDetailOpaque_767(atomic, g_d14040);
}

// 0x767240
void RenderQueuedVehicleAtomic_767240(char* atomic, float) {
    AtomicDefaultRenderCB(atomic);
}

static char* RenderVehicleHiDetailAlpha_768(char* atomic, float lodDistance, double sortOffset) {
    if (!(gVehicleCameraDistanceSquared_d1402c < lodDistance))
        return atomic;
    unsigned short flags = VehicleHiDetailFlags_767(atomic, gVehicleCameraDistanceSquared_d1402c);
    char* clump = *(char**)(atomic + 0x3c);
    float depth = VehicleAtomicSortDepth_767(atomic, *(void**)(clump + 4), flags);
    float distance = gVehicleCameraDistanceSquared_d1402c;
    if (distance <= g_d14034 || (flags & 0x400) || 0.20000000298023224 <= gVehicleElevationAngle_d14028 || depth <= 0.0f || (!(flags & 0x80) && depth * depth <= distance * 0.10000000149011612)) {
        CData12_768140 data;
        data.a = (intptr_t)atomic;
        data.b = (intptr_t)RenderQueuedVehicleAtomic_767240;
        if (flags & 0x40)
            data.key = (float)(distance - sortOffset);
        else
            data.key = depth + distance;
        if (!gSortedLists_d14068[0].list.InsertSorted(&data))
            AtomicDefaultRenderCB(atomic);
    }
    return atomic;
}

// 0x767ce0
char* RenderBoatLo(char* atomic) {
    if (gVehicleCameraDistanceSquared_d1402c >= g_d14048) {
        *(unsigned short*)(atomic + gPlugin_94d87c + 2) |= 0x2000;
        char* clump = *(char**)(atomic + 0x3c);
        int alpha = *(int*)(clump + gPlugin_94d884 + 4);
        if (alpha == 255) {
            AtomicDefaultRenderCB(atomic);
            return atomic;
        }
        RenderAtomicWithAlpha_766b30(atomic, alpha);
        return atomic;
    }
    return atomic;
}

// 0x7685e0
char* RenderVehicleHiDetailAlpha_7685e0(char* atomic) {
    return RenderVehicleHiDetailAlpha_768(atomic, g_d14048, 0.00009999999747378752);
}

// 0x7688c0
char* RenderVehicleBigHiAlpha_7688c0(char* atomic) {
    return RenderVehicleHiDetailAlpha_768(atomic, g_d14040, 0.0);
}

// 0x767db0
char* Fn_lit_767db0(char* atomic) {
    char* clump = *(char**)(atomic + 0x3c);
    const float* position = (const float*)((const char*)RwFrameGetLTM(*(void**)(clump + 4)) + 0x30);
    const float* camera = (const float*)g_d14058;
    float x = position[0] - camera[0];
    float y = position[1] - camera[1];
    float z = position[2] - camera[2];
    float distanceSquared = (x * x + y * y) + z * z;
    if (distanceSquared < g_d1403c) {
        int alpha = *(int*)(clump + gPlugin_94d884 + 4);
        if (alpha == 255)
            AtomicDefaultRenderCB(atomic);
        else
            RenderAtomicWithAlpha_766b30(atomic, alpha);
    }
    return atomic;
}

// 0x767e50
char* RenderCutsceneAtomic(char* atomic) {
    char* clump = *(char**)(atomic + 0x3c);
    int alpha = *(int*)(clump + gPlugin_94d884 + 4);
    if (alpha == 255)
        AtomicDefaultRenderCB(atomic);
    else
        RenderAtomicWithAlpha_766b30(atomic, alpha);
    return atomic;
}

// 0x767e90
char* RenderWeaponCB(char* atomic) {
    char* clump = *(char**)(atomic + 0x3c);
    char* frame = *(char**)(clump + 4);
    char* model = *(char**)(frame + gPlugin_94d880);
    const float* position = (const float*)((const char*)RwFrameGetLTM(frame) + 0x30);
    const float* camera = (const float*)g_d14058;
    float x = position[0] - camera[0];
    float y = position[1] - camera[1];
    float z = position[2] - camera[2];
    float range = *(float*)(model + 0x18) * g_bfc538;
    float distanceSquared = (x * x + y * y) + z * z;
    if (distanceSquared < range * range)
        AtomicDefaultRenderCB(atomic);
    return atomic;
}

void RwV3dTransformPoints(CVector* out, const CVector* in, int count, const void* matrix); // 0x8225a0
int TestVehicleSphere_767(void* camera, const void* sphere);                               // 0x822ae0

// 0x767140
bool TestClumpVisibility_767140(char* clump) {
    char* frame = *(char**)(clump + 4);
    char* model = *(char**)(frame + gPlugin_94d880);
    char* col = *(char**)(model + 0x14);
    struct {
        CVector center;
        float radius;
    } sphere;
    sphere.radius = *(float*)(col + 0x24);
    sphere.center = *(CVector*)(col + 0x18);
    RwV3dTransformPoints(&sphere.center, &sphere.center, 1, RwFrameGetLTM(frame));
    return TestVehicleSphere_767(g_d14054, &sphere) != 0;
}

// 0x767f30
bool VehicleRenderCB_767f30(char* clump) {
    const float* pos = (const float*)((const char*)RwFrameGetLTM(*(void**)(clump + 4)) + 0x30);
    const float* camera = (const float*)g_d14058;
    float x = pos[0] - camera[0];
    float y = pos[1] - camera[1];
    float z = pos[2] - camera[2];
    float distanceSquared = (x * x + y * y) + z * z;
    if (g_d14044 < distanceSquared)
        return false;
    return TestClumpVisibility_767140(clump);
}

void VehicleRenderCB_7671b0(); // 0x7671b0
// the clump's model info (frame plugin); vehicles get their render callback (boats / planes etc.
// with vehicle type 6 / 8 the other one)
// 0x767fb0
void SetClumpModelInfo(char* clump, CModelVirt_767* mi) {
    *(CModelVirt_767**)(gPlugin_94d880 + *(char**)(clump + 4)) = mi;
    if (mi->GetModelType() != 6)
        return;
    int vt = ((CVehicleModelInfo*)mi)->m_nVehicleType; // GetModelType() == 6: a vehicle model
    if (vt != 6 && vt != 8) {
        *(bool (**)(char*))(gPlugin_94d884 + clump) = VehicleRenderCB_767f30;
        return;
    }
    *(void (**)())(gPlugin_94d884 + clump) = VehicleRenderCB_7671b0;
}

// 0x768140 target: ?Init@?$CLinkList_768140@UCData12_768140@@@@QAEXH@Z
// 0x768240 target: ?Init@?$CLinkList_768140@H@@QAEXH@Z
// 0x7681c0 target: ?InsertSorted@?$CLinkList_768140@UCData12_768140@@@@QAEPAU?$CLinkNode_768140@UCData12_768140@@@@PAUCData12_768140@@@Z
// 0x7685a0 target: ?RemoveAll@?$CLinkList_768140@UCData12_768140@@@@QAEXXZ
template CLinkNode_768140<CData12_768140>* CLinkList_768140<CData12_768140>::InsertSorted(CData12_768140*);

// Five sorted lists (20, 20, 200, 100, 50 nodes) with key range 0..1e8, one plain list (100).
// 0x768300
void Func_768300() {
    static const int sizes[5] = {20, 20, 200, 100, 50};
    for (int i = 0; i < 5; i++) {
        gSortedLists_d14068[i].list.Init(sizes[i]);
        gSortedLists_d14068[i].list.usedHead.data.key = 0.0f;
        gSortedLists_d14068[i].list.usedTail.data.key = 100000000.0f;
    }
    gList.Init(100);
}

// calls each entry's function (data.b) with its data.a and key, the largest key first, for sorted
// list 3 / 2 (the latter then 0x768500)
typedef void (*SortedCB_768)(int a, float key);
static inline void CallAllBackwards_768(CLinkList_768140<CData12_768140>& l) {
    for (CLinkNode_768140<CData12_768140>* n = l.usedTail.prev; n != &l.usedHead; n = n->prev)
        ((SortedCB_768)n->data.b)(n->data.a, n->data.key);
}
// 0x768040
void Func_768040() { CallAllBackwards_768(gSortedLists_d14068[3].list); }

// Render sorted vehicle atomics from far to near.
// 0x7684d0
void RenderQueuedVehicleAtomics() {
    CallAllBackwards_768(gSortedLists_d14068[0].list);
}

extern RwGlobals* gRwEngineInstance_768; // 0xd23664 (+0x20: RwRenderStateSet)
typedef int (*RenderStateSet_768)(int state, int value);
// sorted list 1, the largest key first, with back-face culling off (render state 0x14 cull mode 1, then 2)
// 0x768500
void Func_768500() {
    ((*(RenderStateSet_768*)&gRwEngineInstance_768->dOpenDevice.fpRenderStateSet))(0x14, 1);
    CallAllBackwards_768(gSortedLists_d14068[1].list);
    ((*(RenderStateSet_768*)&gRwEngineInstance_768->dOpenDevice.fpRenderStateSet))(0x14, 2);
}
// 0x768560
void Func_768560() {
    CallAllBackwards_768(gSortedLists_d14068[2].list);
    Func_768500();
}

void Func_762be0(); // 0x762be0
void Func_762b10(); // 0x762b10
// render states for the sorted alpha entities, then calls every entry of sorted list 4, the largest
// key first
// 0x768070
void Func_768070() {
    typedef void (*RS)(int, int);
    ((*(RS*)&gRwEngineInstance_766->dOpenDevice.fpRenderStateSet))(1, 0);
    ((*(RS*)&gRwEngineInstance_766->dOpenDevice.fpRenderStateSet))(6, 1);
    ((*(RS*)&gRwEngineInstance_766->dOpenDevice.fpRenderStateSet))(8, 1);
    ((*(RS*)&gRwEngineInstance_766->dOpenDevice.fpRenderStateSet))(0xc, 1);
    ((*(RS*)&gRwEngineInstance_766->dOpenDevice.fpRenderStateSet))(10, 5);
    ((*(RS*)&gRwEngineInstance_766->dOpenDevice.fpRenderStateSet))(0xb, 6);
    ((*(RS*)&gRwEngineInstance_766->dOpenDevice.fpRenderStateSet))(0xe, 1);
    ((*(RS*)&gRwEngineInstance_766->dOpenDevice.fpRenderStateSet))(0x14, 1);
    Func_762be0();
    Func_762b10();
    CallAllBackwards_768(gSortedLists_d14068[4].list);
    ((*(RS*)&gRwEngineInstance_766->dOpenDevice.fpRenderStateSet))(0xe, 0);
}

struct CPedW_767 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();             // +0x4c
    unsigned char GetWeaponSkill(); // 0x602970
};
void* GetAnimHierarchyFromSkinClump(void* clump);                        // 0x761890
int RpHAnimIDGetIndex(void* h, int id);                                  // 0x7f99a0
char* RpHAnimHierarchyGetMatrixArray(void* h);                           // 0x7f9920
void* RwMatrixTranslate(void* m, const CVector* v, int op);              // 0x826c70
void* RwMatrixRotate(void* m, const CVector* axis, float angle, int op); // 0x8267f0
struct CPedWR_767 {                                                      // methods of the ped (thiscall, ecx = the ped in the original)
    void Func_5fb4e0(char left);                                         // 0x5fb4e0
    void Func_5fb5d0();                                                  // 0x5fb5d0
};
void* RwFrameUpdateObjects(void* f);                    // 0x825120
void* RpClumpRender(void* clump);                       // 0x77e310
char* GetWeaponInfo_767(int type, unsigned char skill); // 0x7771e0
extern CVector gParachuteOffset_94d8b4;                 // 0x94d8b4
extern CVector g_9456e8;                                // 0x9456e8
extern CVector gLeftGunAxis_94d8a8;                     // 0x94d8a8
extern CVector gLeftGunOffset_94d89c;                   // 0x94d89c
// renders the weapons the peds on list 0xd1421c hold: at the right hand bone (the parachute at the
// spine, turned 90 degrees), and twin weapons (info flag 0x800) again at the left hand
extern char* gRenderBuffer_d140b8; // 0xd140b8
extern char* gRenderBuffer_d14110; // 0xd14110
extern char* gRenderBuffer_d14168; // 0xd14168
extern char* gRenderBuffer_d141c0; // 0xd141c0
extern char* gRenderBuffer_d14218; // 0xd14218
extern char* gRenderBuffer_d1424c; // 0xd1424c

// 0x767620
void FreeRenderBuffers_54b() {
    delete[] gRenderBuffer_d140b8;
    gRenderBuffer_d140b8 = 0;
    delete[] gRenderBuffer_d14110;
    gRenderBuffer_d14110 = 0;
    delete[] gRenderBuffer_d14168;
    gRenderBuffer_d14168 = 0;
    delete[] gRenderBuffer_d141c0;
    gRenderBuffer_d141c0 = 0;
    delete[] gRenderBuffer_d14218;
    gRenderBuffer_d14218 = 0;
    delete[] gRenderBuffer_d1424c;
    gRenderBuffer_d1424c = 0;
}

// 0x7676a0
void RenderPedWeapons() {
    typedef void (*RS)(int, int);
    ((*(RS*)&gRwEngineInstance_766->dOpenDevice.fpRenderStateSet))(6, 1);
    ((*(RS*)&gRwEngineInstance_766->dOpenDevice.fpRenderStateSet))(8, 1);
    ((*(RS*)&gRwEngineInstance_766->dOpenDevice.fpRenderStateSet))(0xe, 1);
    ((*(RS*)&gRwEngineInstance_766->dOpenDevice.fpRenderStateSet))(10, 5);
    ((*(RS*)&gRwEngineInstance_766->dOpenDevice.fpRenderStateSet))(0xb, 6);
    ((*(RS*)&gRwEngineInstance_766->dOpenDevice.fpRenderStateSet))(0x1e, 0x14);
    for (CLinkNode_768140<int>* n = gList.usedTail.prev; n != &gList.usedHead; n = n->prev) {
        char* ped = (char*)n->data;
        if (!ped || !*(void**)(ped + 0x4f4))
            continue;
        ((CPedW_767*)ped)->v19();
        int type = *(int*)(ped + 0x5a0 + (signed char)ped[0x718] * 0x1c);
        char bone = type != 0x2e ? 0x18 : 3;
        void* h = GetAnimHierarchyFromSkinClump(*(void**)(ped + 0x18));
        char* src = RpHAnimHierarchyGetMatrixArray(h) + RpHAnimIDGetIndex(h, bone) * 0x40;
        char* frame = *(char**)(*(char**)(ped + 0x4f4) + 4);
        memcpy(frame + 0x10, src, 0x40);
        if (*(int*)(ped + 0x5a0 + (signed char)ped[0x718] * 0x1c) == 0x2e) {
            RwMatrixTranslate(frame + 0x10, &gParachuteOffset_94d8b4, 1);
            RwMatrixRotate(frame + 0x10, &g_9456e8, 90.0f, 1);
        }
        ((CPedWR_767*)ped)->Func_5fb4e0(0);
        RwFrameUpdateObjects(frame);
        RpClumpRender(*(void**)(ped + 0x4f4));
        int t = *(int*)(ped + 0x5a0 + (signed char)ped[0x718] * 0x1c);
        if (*(unsigned*)(GetWeaponInfo_767(t, ((CPedW_767*)ped)->GetWeaponSkill()) + 0x18) >> 11 & 1) {
            char* l = RpHAnimHierarchyGetMatrixArray(h) + RpHAnimIDGetIndex(h, 0x22) * 0x40;
            memcpy(frame + 0x10, l, 0x40);
            RwMatrixRotate(frame + 0x10, &gLeftGunAxis_94d8a8, 180.0f, 1);
            RwMatrixTranslate(frame + 0x10, &gLeftGunOffset_94d89c, 1);
            ((CPedWR_767*)ped)->Func_5fb4e0(1);
            RwFrameUpdateObjects(frame);
            RpClumpRender(*(void**)(ped + 0x4f4));
        }
        ((CPedWR_767*)ped)->Func_5fb5d0();
    }
}

// 0x768bd0
void Func_768bd0() { gSortedLists_d14068[0].list.RemoveAll(); }

// empties sorted lists 2, 1, 3 and 4
// 0x768be0
void Func_768be0() {
    gSortedLists_d14068[2].list.RemoveAll();
    gSortedLists_d14068[1].list.RemoveAll();
    gSortedLists_d14068[3].list.RemoveAll();
    gSortedLists_d14068[4].list.RemoveAll();
}

extern short gModelC; // 0x93ff7c
// queues the entity (with the default render callback and its distance) on sorted list 4 if it
// is model 0x93ff7c, else list 3 (entity flag 0x100000) or 2; whether queued
// 0x768c10
bool AddToRenderList(char* e, float dist) {
    CData12_768140 d;
    d.a = (intptr_t)e;
    d.b = (intptr_t)Func_767260;
    d.key = dist;
    if (*(short*)(e + 0x22) == gModelC) {
        CData12_768140 d4;
        d4.a = (intptr_t)e;
        d4.b = (intptr_t)Func_767260;
        d4.key = dist;
        if (gSortedLists_d14068[4].list.InsertSorted(&d4))
            return true;
    }
    if (*(unsigned*)(e + 0x1c) & 0x100000)
        return gSortedLists_d14068[3].list.InsertSorted(&d) != 0;
    return gSortedLists_d14068[2].list.InsertSorted(&d) != 0;
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_94d894; // 0x94d894
// 0x89cf30 target: ??__Eg_d14060@@YAXXZ
float g_d14060 = g_94d894 * 10.0; // 0xd14060

// Draft (first pass, unit 0x7667c0 bring-up): ORs flags into the 16-bit word at the atomic's plugin slot +2.
// 0x766960
void* Func_766960(char* atomic, void* flags) {
    *(unsigned short*)(atomic + gPlugin_94d87c + 2) |= (unsigned short)(intptr_t)flags;
    return atomic;
}

// Draft: applies Func_766960 to every atomic of the clump.
// 0x766980
void d6c_766980(void* clump, int flags) { RpClumpForAllAtomics_77e360(clump, Func_766960, (void*)flags); }

// Draft: field_7 setter (the owner is not identified yet).
// 0x766a60
void Func_766a60(char* obj, unsigned char v) { *(obj + 7) = v; }

// Draft: flag 0x2 at +0x4c resyncs the object's sphere, then the sphere is transformed by the frame
// matrix at (*(obj+4) + 0x10) and tested against the global at 0xd14054.
void RpAtomicResyncSphere(void* atomic);                                      // 0x77d9e0
void RwV3dTransformPoints(float* out, const float* in, int n, const void* m); // 0x8225a0
extern void* gPtr_d14054;                                                     // 0xd14054
// 0x767080
int Func_767080(char* obj) {
    if (*(unsigned char*)(obj + 0x4c) & 2)
        RpAtomicResyncSphere(obj);
    float s[4];
    s[1] = *(float*)(obj + 0x20);
    s[0] = *(float*)(obj + 0x1c);
    s[2] = *(float*)(obj + 0x24);
    char* m = *(char**)(obj + 4) + 0x10;
    s[3] = *(float*)(obj + 0x28);
    RwV3dTransformPoints(s, s, 1, m);
    return TestVehicleSphere_767(gPtr_d14054, s) != 0;
}

// Draft: calls the function pointer stored at (gPlugin_94d884 + a) with a.
// 0x7671e0
void Func_7671e0(int a) { ((void (*)(int)) * (int*)(gPlugin_94d884 + a))(a); }

// Draft: squared distance from the point at 0xd14058 (a pointer to a CVector).
extern CVector* gVec_d14058; // 0xd14058
// 0x767400
float Func_767400(CVector* a) {
    CVector* p = gVec_d14058;
    float dy = a->y - p->y;
    float dx = a->x - p->x;
    float dz = a->z - p->z;
    return dx * dx + dy * dy + dz * dz;
}

void operator_delete_arr(void* p); // 0x8533b5 (operator delete[])

// Draft: frees the buffer at +0x50 and clears the pointer.
// 0x7674b0
void __fastcall Func_7674b0(char* obj) {
    operator_delete_arr(*(void**)(obj + 0x50));
    *(void**)(obj + 0x50) = 0;
}

// Draft: frees the buffer at +0x30 and clears the pointer.
// 0x7674d0
void __fastcall Func_7674d0(char* obj) {
    operator_delete_arr(*(void**)(obj + 0x30));
    *(void**)(obj + 0x30) = 0;
}

extern double g_8a1fc0; // 0x8a1fc0 (0.2)
extern float g_8a1d68;  // 0x8a1d68 (0.0)

// 0x767c00
void* RenderVehicleTrainHi_767c00(char* atomic) {
    if (gVehicleCameraDistanceSquared_d1402c >= g_d14040)
        return atomic;
    if (gVehicleCameraDistanceSquared_d1402c >= g_d1404c)
        *(unsigned short*)(atomic + gPlugin_94d87c + 2) |= 0x2000;
    else
        *(unsigned short*)(atomic + gPlugin_94d87c + 2) &= ~0x2000;
    unsigned flags = *(unsigned short*)(atomic + gPlugin_94d87c + 2);
    if (gVehicleCameraDistanceSquared_d1402c > g_d14030 && !(flags & 0x400) &&
        g_8a1fc0 > gVehicleElevationAngle_d14028) {
        CMatrix* atomicLtm = (CMatrix*)RwFrameGetLTM(*(void**)(atomic + 4));
        CMatrix* clumpLtm = (CMatrix*)RwFrameGetLTM(*(void**)(*(char**)(atomic + 0x3c) + 4));
        float depth = VehicleAtomicViewDepth_766db0(atomicLtm, clumpLtm, flags);
        if (depth > g_8a1d68)
            return atomic;
    }
    AtomicDefaultRenderCB(atomic);
    return atomic;
}

// 0x767d40
void* RenderBoatHi_767d40(char* atomic) {
    if (gVehicleCameraDistanceSquared_d1402c >= g_d14048)
        return atomic;
    if (gVehicleCameraDistanceSquared_d1402c >= g_d1404c)
        *(unsigned short*)(atomic + gPlugin_94d87c + 2) |= 0x2000;
    else
        *(unsigned short*)(atomic + gPlugin_94d87c + 2) &= ~0x2000;
    AtomicDefaultRenderCB(atomic);
    return atomic;
}

// Walks the callback list at obj+0x20 (sentinel obj): node = {data, fn, float, next}, calls fn(data, f).
// 0x768010
void Func_768010(char* obj) {
    for (char* n = *(char**)(obj + 0x20); n != obj; n = *(char**)(n + 0xc))
        (*(void (**)(void*, float))(n + 4))(*(void**)n, *(float*)(n + 8));
}

// Owner whose sentinel is at +0x28 (only its next/prev links are used here); +0x38 holds a node
// pointer that the moved node takes as its next.
struct CNodeOwner_7682c0 {
    char pad_0[0x38];
    char* field_38;                         // +0x38 a node pointer
    void MoveAfterSentinel_7682c0(char* n); // ret 4
};

// Unlinks n and re-inserts it after the sentinel at this+0x28.
// 0x7682c0
void CNodeOwner_7682c0::MoveAfterSentinel_7682c0(char* n) {
    char* nx = *(char**)(n + 0x10);
    char* pv = *(char**)(n + 0xc);
    *(char**)(nx + 0xc) = pv;
    *(char**)(pv + 0x10) = nx;
    *(char**)(n + 0x10) = this->field_38;
    char* s = (char*)this + 0x28;
    char* sn = *(char**)(s + 0x10);
    *(char**)(sn + 0xc) = n;
    *(char**)(n + 0xc) = s;
    *(char**)(s + 0x10) = n;
}

// Inserts {a, RenderQueuedVehicleAtomic_767240, key} into the first sorted list (0xd14068).
// 0x7683b0
bool Func_7683b0(int a, float key) {
    CData12_768140 d = {a, (intptr_t)RenderQueuedVehicleAtomic_767240, key};
    void* r = gSortedLists_d14068[0].list.InsertSorted(&d);
    return r != 0;
}

// Inserts {a, RenderQueuedVehicleAtomic_767240, key} into the second sorted list (0xd140c0).
// 0x7683e0
bool Func_7683e0(int a, float key) {
    CData12_768140 d = {a, (intptr_t)RenderQueuedVehicleAtomic_767240, key};
    return gSortedLists_d14068[1].list.InsertSorted(&d) ? true : false;
}

// Inserts {a, Func_767260, key} into the fourth sorted list (0xd14170).
// 0x768410
bool Func_768410(int a, float key) {
    CData12_768140 d = {a, (intptr_t)Func_767260, key};
    return gSortedLists_d14068[3].list.InsertSorted(&d) ? true : false;
}

// Inserts {a, key, b} into the third sorted list (0xd14118). b is the caller's third argument.
// 0x768440
bool Func_768440(int a, float key, int b) {
    CData12_768140 d = {a, b, key};
    return gSortedLists_d14068[2].list.InsertSorted(&d) ? true : false;
}

// Inserts {a, RenderQueuedVehicleAtomic_767240, key} into the fifth sorted list (0xd141c8).
// 0x768470
bool Func_768470(int a, float key) {
    CData12_768140 d = {a, (intptr_t)RenderQueuedVehicleAtomic_767240, key};
    return gSortedLists_d14068[4].list.InsertSorted(&d) ? true : false;
}

// Inserts {a, Func_767260, key} into the fifth sorted list (0xd141c8).
// 0x7684a0
bool Func_7684a0(int a, float key) {
    CData12_768140 d = {a, (intptr_t)Func_767260, key};
    return gSortedLists_d14068[4].list.InsertSorted(&d) ? true : false;
}

// The sort entry followed by the offset vector (from the camera) in the same stack frame.
struct CDataOffset_768720 {
    CData12_768140 d;
    float x, y, z;
};

// Sorts the atomic into list 0 by its frame's distance along the clump's at vector (key = 20 * dot + dist).
// 0x768720
char* Func_768720(char* atomic) {
    if (gVehicleCameraDistanceSquared_d1402c < g_d14040) {
        char* clump = *(char**)(atomic + 0x3c);
        char* clumpFrame = *(char**)(clump + 4);
        char* pos = (char*)RwFrameGetLTM(*(void**)(atomic + 4));
        char* m = (char*)RwFrameGetLTM(clumpFrame);
        CVector* cam = gVec_d14058;
        CDataOffset_768720 t;
        t.x = *(float*)(pos + 0x30) - cam->x;
        t.y = *(float*)(pos + 0x34) - cam->y;
        t.z = *(float*)(pos + 0x38) - cam->z;
        float dot = *(float*)(m + 0x20) * t.x + *(float*)(m + 0x24) * t.y + *(float*)(m + 0x28) * t.z;
        t.d.a = (intptr_t)atomic;
        t.d.b = (intptr_t)RenderQueuedVehicleAtomic_767240;
        t.d.key = (float)(dot * 20.0 + gVehicleCameraDistanceSquared_d1402c);
        if (!gSortedLists_d14068[0].list.InsertSorted(&t.d))
            AtomicDefaultRenderCB(atomic);
    }
    return atomic;
}

// Same as 0x768720 with the right and up vectors and the g_d14048 threshold; the key is the negated sum.
// 0x7687e0
char* Func_7687e0(char* atomic) {
    if (gVehicleCameraDistanceSquared_d1402c < g_d14048) {
        char* clump = *(char**)(atomic + 0x3c);
        char* clumpFrame = *(char**)(clump + 4);
        char* pos = (char*)RwFrameGetLTM(*(void**)(atomic + 4));
        char* m = (char*)RwFrameGetLTM(clumpFrame);
        CVector* cam = gVec_d14058;
        CDataOffset_768720 t;
        t.x = *(float*)(pos + 0x30) - cam->x;
        t.y = *(float*)(pos + 0x34) - cam->y;
        t.z = *(float*)(pos + 0x38) - cam->z;
        float r = -(*(float*)(m + 0x0) * t.x + *(float*)(m + 0x4) * t.y + *(float*)(m + 0x8) * t.z) - (*(float*)(m + 0x10) * t.x + *(float*)(m + 0x14) * t.y + *(float*)(m + 0x18) * t.z);
        t.d.a = (intptr_t)atomic;
        t.d.b = (intptr_t)RenderQueuedVehicleAtomic_767240;
        t.d.key = (float)(r + gVehicleCameraDistanceSquared_d1402c);
        if (!gSortedLists_d14068[0].list.InsertSorted(&t.d))
            AtomicDefaultRenderCB(atomic);
    }
    return atomic;
}

// Hi-detail alpha pass with the g_d14040 threshold: the sort key is distance - 0.0001 when flag 0x40 is set.
// 0x7689f0
char* RenderVehicleTrainHiAlpha_7689f0(char* atomic) {
    if (!(gVehicleCameraDistanceSquared_d1402c < g_d14040))
        return atomic;
    unsigned short flags = VehicleHiDetailFlags_767(atomic, gVehicleCameraDistanceSquared_d1402c);
    char* clump = *(char**)(atomic + 0x3c);
    float depth = VehicleAtomicSortDepth_767(atomic, *(void**)(clump + 4), flags);
    float distance = gVehicleCameraDistanceSquared_d1402c;
    bool queue = distance <= g_d14030 || (flags & 0x400) || !(gVehicleElevationAngle_d14028 < 0.20000000298023224) || depth <= 0.0f;
    if (!queue && ((flags & 0x80) || distance * 0.10000000149011612 < depth * depth))
        return atomic;
    float key = (flags & 0x40) ? (float)(distance - 0.00009999999747378752) : depth + distance;
    CData12_768140 d = {(intptr_t)atomic, (intptr_t)RenderQueuedVehicleAtomic_767240, key};
    if (!gSortedLists_d14068[0].list.InsertSorted(&d))
        AtomicDefaultRenderCB(atomic);
    return atomic;
}

// Flags 0x2000 (set when the distance is not below g_d1404c) and 0x40 (queued into list 1) in the
// atomic's plugin short at +2; without 0x40 the atomic is rendered directly.
// 0x768b30
char* Func_768b30(char* atomic) {
    float dist = gVehicleCameraDistanceSquared_d1402c;
    if (dist < g_d14048) {
        unsigned short* flags = (unsigned short*)(atomic + gPlugin_94d87c + 2);
        if (dist < g_d1404c)
            *flags &= 0xdfff;
        else
            *flags |= 0x2000;
        if (*flags & 0x40) {
            CData12_768140 d;
            d.a = (intptr_t)atomic;
            d.b = (intptr_t)RenderQueuedVehicleAtomic_767240;
            d.key = dist;
            if (!gSortedLists_d14068[1].list.InsertSorted(&d))
                AtomicDefaultRenderCB(atomic);
        } else {
            AtomicDefaultRenderCB(atomic);
        }
    }
    return atomic;
}

#include "BufferOwner.h"
#include "Entity.h"
#include "DataGlobals.h"
#include "RdataConsts.h"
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
#include "RwPluginCB.h"
#include "VehicleModelInfo.h"
#include "RwGlobals.h"
#include "BaseModelInfo.h"
#include "ColModel.h"
#include "Ped.h"
#include "Weapon.h"
#include "Zone.h"
#include "DataGlobalsC.h"
#include "List.h"
#include "VisibilityPlugins.h"
#include "RpAtomic.h"
#include "RwCamera.h"
#include "VisibilityPluginData.h"
#include "CallbackList.h"
#include "rw_api.h"
void TestClumpVisibility(int);                      // 0x767140

// Unit 0x7667c0-0x768cb0 (split from platform/unit_70a21d.cpp; start: low objmap boundary, behaviour agrees): atomic /
// clump helpers (flags, model ids, frame hierarchy ids).
int Func_825a70(int size, unsigned id, PluginCB ctor, PluginCB dtor, PluginCB copy); // 0x825a70
int Func_780590(int size, unsigned id, PluginCB ctor, PluginCB dtor, PluginCB copy); // 0x780590
int Func_7805c0(int size, unsigned id, PluginCB ctor, PluginCB dtor, PluginCB copy); // 0x7805c0
extern int gPlugin_94d87c;                                                           // 0x94d87c
extern int gPlugin_94d880;                                                           // 0x94d880
extern int gPlugin_94d884;                                                           // 0x94d884
// Plugin data accessors (VisibilityPluginData.h): the plugin offset says where the registry put the block in the object.

// ---- Callbacks of plugins 0x253f200 (two shorts: -1, 0), 0x253f202 (an int), 0x253f201 (a
// function pointer and 0xff).
// 0x7674f0 target: ?InsertAfter@?$CLinkNode@UAlphaObjectInfo@@@@QAEXPAU1@@Z
template void CLinkNode<AlphaObjectInfo>::InsertAfter(CLinkNode<AlphaObjectInfo>* n);

extern float g_d1404c; // 0xd1404c

// 0x767530
void Func_767530(RpAtomic* atomic, float f) {
    if (f < g_d1404c)
        RWPLUGINOFFSET(AtomicVisibilityData, atomic, gPlugin_94d87c)->flags &= ~0x2000;
    else
        RWPLUGINOFFSET(AtomicVisibilityData, atomic, gPlugin_94d87c)->flags |= 0x2000;
}

// 0x7667c0
void* Func_7667c0(void* obj, int, int) {
    RWPLUGINOFFSET(AtomicVisibilityData, obj, gPlugin_94d87c)->modelId = -1;
    RWPLUGINOFFSET(AtomicVisibilityData, obj, gPlugin_94d87c)->flags = 0;
    return obj;
}

// 0x7667f0
void* Func_7667f0(void* dst, void* src, int) {
    RWPLUGINOFFSET(AtomicVisibilityData, dst, gPlugin_94d87c)->modelId = RWPLUGINOFFSET(AtomicVisibilityData, src, gPlugin_94d87c)->modelId;
    RWPLUGINOFFSET(AtomicVisibilityData, dst, gPlugin_94d87c)->flags = RWPLUGINOFFSET(AtomicVisibilityData, src, gPlugin_94d87c)->flags;
    return dst;
}

// 0x766820
void* Func_766820(void* obj, int, int) { return obj; }

// 0x766830
void* Func_766830(void* obj, int, int) {
    RWPLUGINOFFSET(FrameHierarchyData, obj, gPlugin_94d880)->hierarchyId = 0;
    return obj;
}

// 0x766850
void* Func_766850(void* dst, void* src, int) {
    RWPLUGINOFFSET(FrameHierarchyData, dst, gPlugin_94d880)->hierarchyId = RWPLUGINOFFSET(FrameHierarchyData, src, gPlugin_94d880)->hierarchyId;
    return dst;
}

// 0x766870
void* Func_766870(void* obj, int, int) { return obj; }

// 0x766880
void* Func_766880(void* dst, void* src, int) {
    RWPLUGINOFFSET(ClumpVisibilityData, dst, gPlugin_94d884)->field_0 = RWPLUGINOFFSET(ClumpVisibilityData, src, gPlugin_94d884)->field_0;
    return dst;
}

// 0x7668a0
void* Func_7668a0(void* obj, int, int) { return obj; }

// the atomic's model index (plugin +0)
// 0x7668d0
int GetAtomicModel(void* atomic) { return RWPLUGINOFFSET(AtomicVisibilityData, atomic, gPlugin_94d87c)->modelId; }

void Func_767130(); // 0x767130
// the render callback the plugin slot of a clump holds: the vehicle code stores one of these two signatures
typedef void (*ClumpRenderFn)();
typedef bool (*ClumpBoolRenderFn)(char*);

extern float g_bfc538;        // 0xbfc538: draw distance factor
extern float g_bfc53c;        // 0xbfc53c
extern void* g_d14054;        // 0xd14054: current camera
extern float g_d14030;        // 0xd14030
extern float g_d14034;        // 0xd14034
extern float g_d14038;        // 0xd14038
extern float g_d1403c;        // 0xd1403c
extern float g_d14040;        // 0xd14040
extern float g_d14044;        // 0xd14044
extern float g_d14048;        // 0xd14048
extern float g_d1404c;        // 0xd1404c
extern int gPlugin_94d87c;    // 0x94d87c: plugin offset of the model id in an atomic
// 0x7668b0
void SetAtomicModelId(RpAtomic* atomic, short id) {
    RWPLUGINOFFSET(AtomicVisibilityData, atomic, gPlugin_94d87c)->modelId = id;
}

// the atomic's model info (plugin 0x253f200 model index), 0 without one
// 0x7668f0
CBaseModelInfo* GetAtomicModelInfo(RpAtomic* atomic) {
    unsigned short id = RWPLUGINOFFSET(AtomicVisibilityData, atomic, gPlugin_94d87c)->modelId;
    if (id == 0xffff)
        return 0;
    return gModelInfos[(short)id];
}

// sets atomic flags
// 0x766920
void SetUpgradeAtomicFlags(RpAtomic* atomic, short flags) {
    RWPLUGINOFFSET(AtomicVisibilityData, atomic, gPlugin_94d87c)->flags = flags;
}

// 0x766940
void AddUpgradeAtomicFlags(RpAtomic* atomic, unsigned short flag) { RWPLUGINOFFSET(AtomicVisibilityData, atomic, gPlugin_94d87c)->flags |= flag; }
extern float g_bfc538;       // 0xbfc538
extern float gStreamRange;   // 0xc077a4
extern float gEvictBigScale; // 0x940134 (distance scale for entities with flag 0x100 at +0x1c)
// the alpha an entity of model mi fades to at camera distance dist: full up to its draw distance
// (lod distance or bounding radius + stream range), then down over 20 units (more for far models)
// 0x766bb0
int GetObjectFadeAlpha_766bb0(CBaseModelInfo* mi, CEntity* e, float dist) {
    float fade = 20.0f;
    float lod = g_bfc538 * mi->m_fDrawDistance;
    float r = mi->m_pColModel->m_boundSphereRadius + gStreamRange;
    float d = r > lod ? lod : r;
    if (!e->m_lod) {
        float raw = mi->m_fDrawDistance;
        float m = d > raw ? raw : d;
        if (m > 150.0f)
            fade = (float)(m / 15.0 + 10.0);
        if (e->m_flags & 0x100)
            d = d * gEvictBigScale;
    }
    float f = (float)((d + 20.0 - dist) / fade);
    if (1.0f < f)
        f = 1.0f;
    return (int)((unsigned char)(char)mi->m_nAlpha * f);
}

// clears atomic flags (atomic plugin 0x94d87c, short at +2)
// 0x7669a0
void ClearAtomicFlags(RpAtomic* atomic, unsigned flags) {
    RWPLUGINOFFSET(AtomicVisibilityData, atomic, gPlugin_94d87c)->flags &= ~(unsigned short)flags;
}

// 0x7669c0
void* ClearAtomicFlagCB_7669c0(RpAtomic* atomic, void* flag) {
    RWPLUGINOFFSET(AtomicVisibilityData, atomic, gPlugin_94d87c)->flags &= ~(unsigned short)(intptr_t)flag;
    return atomic;
}
// 0x7669e0
void ClearClumpAtomicFlag(void* clump, int flag) {
    RpClumpForAllAtomics((RpClump *)clump, (RpAtomicCallBack)ClearAtomicFlagCB_7669c0, (void*)(intptr_t)flag);
}
// 0x766a00
unsigned GetAtomicFlags(RpAtomic* atomic) { return RWPLUGINOFFSET(AtomicVisibilityData, atomic, gPlugin_94d87c)->flags; }

// the visibility-plugin flags word of an atomic (after its model id)
// 0x766a20
void SetAtomicFlags(RpAtomic* atomic, short flags) {
    RWPLUGINOFFSET(AtomicVisibilityData, atomic, gPlugin_94d87c)->flags = flags;
}

// 0x766a40
unsigned short Func_766a40(void* atomic) {
    return RWPLUGINOFFSET(AtomicVisibilityData, atomic, gPlugin_94d87c)->flags;
}

void* AtomicDefaultRenderCB(RpAtomic* atomic); // 0x77d9b0
extern double g_8a22f8;                    // 0x8a22f8 (-0.3)

// 0x766a90
void* Func_766a90(RpAtomic* atomic) {
    CMatrix* m = (CMatrix*)RwFrameGetLTM(atomic->parent);
    CVector* camera = g_d14058;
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
void RenderAtomicWithAlpha_766b30(RpAtomic* atomic, int alpha) {
    RpGeometry* geo = atomic->geometry;
    unsigned f = geo->flags;
    geo->flags = f | 0x40;
    unsigned char saved[152];
    int n = 0;
    for (; n < geo->matList.numMaterials; n++) {
        RpMaterial* m = geo->matList.materials[n];
        saved[n] = m->color.alpha;
        if (alpha < (int)m->color.alpha)
            m->color.alpha = (unsigned char)alpha;
    }
    AtomicDefaultRenderCB(atomic);
    for (; n != 0; n--)
        geo->matList.materials[n - 1]->color.alpha = saved[n - 1];
    geo->flags = f;
}

// 0x766ca0
void Func_766ca0(char* e) {
    typedef void (*RS)(int, int);
    if (e[0x12] & 4)
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(0xb, (void*)(intptr_t)(2));
}

// 0x766cc0
void Func_766cc0(char* e) {
    typedef void (*RS)(int, int);
    if (e[0x12] & 4)
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(0xb, (void*)(intptr_t)(6));
}

// the same, additive (dest blend 2) for entities with flag 4 at +0x12
// 0x766ce0
void Func_766ce0(CBaseModelInfo* e, RpAtomic* atomic, int alpha) {
    typedef void (*RS)(int, int);
    if (e->m_nFlags & 4)
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(0xb, (void*)(intptr_t)(2));
    RenderAtomicWithAlpha_766b30(atomic, alpha);
    if (e->m_nFlags & 4)
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(0xb, (void*)(intptr_t)(6));
}

// 0x766d30
void* RenderClumpAtomicWithAlpha_766d30(RpAtomic* atomic, void* data) {
    if (((RwObject*)atomic)->flags & 4)
        RenderAtomicWithAlpha_766b30(atomic, *static_cast<int*>(data));
    return atomic;
}

// 0x766d60
void RenderClumpWithAlpha_766d60(CBaseModelInfo* model, RwObject* clump, int alpha) {
    typedef void (*RS)(int, int);
    if (model->m_nFlags & 4)
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(0xb, (void*)(intptr_t)(2));
    RpClumpForAllAtomics((RpClump *)clump, (RpAtomicCallBack)RenderClumpAtomicWithAlpha_766d30, &alpha);
    if (model->m_nFlags & 4)
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(0xb, (void*)(intptr_t)(6));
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
    RpMaterialSetTexture((RpMaterial *)(intptr_t)a0, (RwTexture *)(intptr_t)a1);
    return a0;
}

extern void* gPlugin_c10254;                                            // 0xc10254: callback data for the geometry material walk
// runs Func_766f60 over the atomic's geometry materials if the global is set, then the default render callback
// 0x766f80
RpAtomic* Func_766f80(RpAtomic* atomic) {
    if (gPlugin_c10254)
        RpGeometryForAllMaterials(atomic->geometry,(RpMaterialCallBack)((void*)Func_766f60), gPlugin_c10254);
    AtomicDefaultRenderCB(atomic);
    return atomic;
}

// 0x766fb0
void SetAtomicRenderCB(RpAtomic* atomic, void (*cb)(RpAtomic*)) {
    if (!cb)
        cb = (void (*)(RpAtomic*))AtomicDefaultRenderCB;
    atomic->renderCallBack = cb;
    if (!cb) {
        void (*def)(RpAtomic*) = (void (*)(RpAtomic*))AtomicDefaultRenderCB;
        atomic->renderCallBack = def;
    }
}

// camera for the visibility checks and the squared LOD distances
// 0x766fe0
void Func_766fe0(RwCamera* cam) {
    float a = g_bfc538, b = g_bfc53c;
    g_d14054 = (void*)cam;
    g_d14058 = &cam->object.object.parent->modelling.pos;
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
void VehicleRenderCB(int a0) { TestClumpVisibility(a0); }

// 0x7671c0
int GetAtomicHierarchyId(RpAtomic* atomic) { return RWPLUGINOFFSET(FrameHierarchyData, atomic->parent, gPlugin_94d880)->hierarchyId; }

// frame hierarchy id (frame plugin at 0x94d880)
// 0x7670f0
void SetFrameHierarchyId(char* frame, int id) { RWPLUGINOFFSET(FrameHierarchyData, frame, gPlugin_94d880)->hierarchyId = id; }
// 0x767110
int GetFrameHierarchyId(char* frame) { return RWPLUGINOFFSET(FrameHierarchyData, frame, gPlugin_94d880)->hierarchyId; }
// the second int of plugin 0x253f201 (0xff after the ctor 0x767570)
// 0x767200
void SetClumpPluginInt(void* obj, int v) { RWPLUGINOFFSET(ClumpVisibilityData, obj, gPlugin_94d884)->alpha = v; }

void RenderOneEntity_569290(CEntity* e); // 0x569290

// Entity render callback for the sorted lists. A distance-fading entity
// renders its atomic or clump with the computed alpha.
// 0x767260
void Func_767260(CEntity* e, float dist) {
    typedef void (*RS)(int, int);
    if (!e->m_rwObject)
        return;
    CBaseModelInfo* model = gModelInfos[static_cast<short>(e->m_modelIndex)];
    if (model->m_nFlags & 8)
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(8, (void*)(intptr_t)(0));
    if (e->m_flags & 0x8000) {
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(0x1e, (void*)(intptr_t)(0));
        int alpha = GetObjectFadeAlpha_766bb0(model, e, dist);
        e->m_flags |= 0x2000;
        if (!(e->m_flags & 0x8000000))
            gRwEngineInstance->dOpenDevice.fpRenderStateSet(0x14, (void*)(intptr_t)(1));
        bool lighting = e->SetupLighting();
        RwObject* object = e->m_rwObject;
        if (object->type == 1)
            Func_766ce0(model, (RpAtomic*)object, alpha);
        else
            RenderClumpWithAlpha_766d60(model, object, alpha);
        e->RemoveLighting(lighting);
        e->m_flags &= ~0x2000;
        if (!(e->m_flags & 0x8000000))
            gRwEngineInstance->dOpenDevice.fpRenderStateSet(0x14, (void*)(intptr_t)(2));
    } else {
        if (!gCurrArea && !(model->m_nFlags & 8))
            gRwEngineInstance->dOpenDevice.fpRenderStateSet(0x1e, (void*)(intptr_t)(100));
        else
            gRwEngineInstance->dOpenDevice.fpRenderStateSet(0x1e, (void*)(intptr_t)(0));
        RenderOneEntity_569290(e);
    }
    if (model->m_nFlags & 8)
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(8, (void*)(intptr_t)(1));
}
// 0x767220
int GetClumpPluginInt(void* obj) { return RWPLUGINOFFSET(ClumpVisibilityData, obj, gPlugin_94d884)->alpha; }

// 0x767570
void* Func_767570(void* obj, int, int) {
    *RWPLUGINOFFSET(ClumpRenderFn, obj, gPlugin_94d884) = Func_767130;
    RWPLUGINOFFSET(ClumpVisibilityData, obj, gPlugin_94d884)->alpha = 0xff;
    return obj;
}

// Plugins 0x253f200 (4 bytes), 0x253f202 (4), 0x253f201 (8); the second isn't checked.
// 0x7675a0
int Func_7675a0() {
    // the copy callbacks take the source object (void*); the registry's PluginCB types that argument as int
    gPlugin_94d87c = Func_780590(4, 0x253f200, Func_7667c0, Func_766820, (PluginCB)Func_7667f0);
    gPlugin_94d880 = Func_825a70(4, 0x253f202, Func_766830, Func_766870, (PluginCB)Func_766850);
    gPlugin_94d884 = Func_7805c0(8, 0x253f201, Func_767570, Func_7668a0, (PluginCB)Func_766880);
    return gPlugin_94d87c != -1 && gPlugin_94d884 != -1;
}

// Two instances of CLinkList: AlphaObjectInfo data (0x768140, the five alpha lists of VisibilityPlugins.h,
// sorted by the distance: the sentinels' distances are set to 0 and 1e8) and the peds that hold weapons
// (gWeaponPedsForPC, 0x768240).

extern float gVehicleElevationAngle_d14028;        // 0xd14028
extern float gVehicleCameraDistanceSquared_d1402c; // 0xd1402c

// 0x766a70
RpAtomic* VehicleAtomicRenderCB_766a70(RpAtomic* atomic) {
    AtomicDefaultRenderCB(atomic);
    return atomic;
}

// 0x766f30
RpAtomic* RenderVehicleLoDetail_766f30(RpAtomic* atomic) {
    if (g_d14040 <= gVehicleCameraDistanceSquared_d1402c)
        AtomicDefaultRenderCB(atomic);
    return atomic;
}

// 0x7673a0
float DistanceFromCameraSquared_7673a0(RwFrame* frame) {
    const RwV3d* position = &RwFrameGetLTM(frame)->pos;
    const CVector* camera = g_d14058;
    CVector offset = {position->x - camera->x, position->y - camera->y, position->z - camera->z};
    return offset.x * offset.x + offset.y * offset.y + offset.z * offset.z;
}

// 0x767900
void Func_767900(RwObject* rwObject) {
    RwObject* object = rwObject;
    if (object->type == 2) {
        RwFrame* frame = object->parent;
        gVehicleCameraDistanceSquared_d1402c = DistanceFromCameraSquared_7673a0(frame);
        const CVector* camera = g_d14058;
        const RwV3d* position = &frame->modelling.pos;
        CVector offset = {camera->x - position->x, camera->y - position->y, camera->z - position->z};
        float horizontal = sqrtf(offset.x * offset.x + offset.y * offset.y);
        gVehicleElevationAngle_d14028 = atan2f(offset.z, horizontal);
    }
}

// 0x767980
RpAtomic* RenderVehicleLoDetailAlpha_767980(RpAtomic* atomic) {
    if (gVehicleCameraDistanceSquared_d1402c >= g_d14048) {
        RWPLUGINOFFSET(AtomicVisibilityData, atomic, gPlugin_94d87c)->flags |= 0x2000;
        RpClump* clump = atomic->clump;
        int alpha = RWPLUGINOFFSET(ClumpVisibilityData, clump, gPlugin_94d884)->alpha;
        if (alpha == 255) {
            AtomicDefaultRenderCB(atomic);
            return atomic;
        }
        RenderAtomicWithAlpha_766b30(atomic, alpha);
        return atomic;
    }
    return atomic;
}

static unsigned short VehicleHiDetailFlags_767(RpAtomic* atomic, float distance) {
    unsigned short& flags = RWPLUGINOFFSET(AtomicVisibilityData, atomic, gPlugin_94d87c)->flags;
    if (g_d1404c <= distance)
        flags |= 0x2000;
    else
        flags &= ~0x2000;
    return flags;
}

static float VehicleAtomicSortDepth_767(RpAtomic* atomic, RwFrame* clumpFrame, unsigned short flags) {
    const CMatrix* atomicMatrix = (const CMatrix*)RwFrameGetLTM(atomic->parent);
    const CMatrix* clumpMatrix = (const CMatrix*)RwFrameGetLTM(((void*)clumpFrame));
    return VehicleAtomicViewDepth_766db0(atomicMatrix, clumpMatrix, flags);
}

static RpAtomic* RenderVehicleHiDetailOpaque_767(RpAtomic* atomic, float lodDistance) {
    float distance = gVehicleCameraDistanceSquared_d1402c;
    if (lodDistance <= distance)
        return atomic;
    unsigned short flags = VehicleHiDetailFlags_767(atomic, distance);
    RpClump* clump = atomic->clump;
    RwFrame* clumpFrame = clump->object.parent;
    if (g_d14034 < distance && !(flags & 0x400) && gVehicleElevationAngle_d14028 < 0.20000000298023224) {
        float depth = VehicleAtomicSortDepth_767(atomic, clumpFrame, flags);
        if (0.0f < depth && ((flags & 0x80) || gVehicleCameraDistanceSquared_d1402c * 0.10000000149011612 < depth * depth))
            return atomic;
    }
    AtomicDefaultRenderCB(atomic);
    return atomic;
}

// 0x7679e0
RpAtomic* RenderVehicleHiDetail_7679e0(RpAtomic* atomic) {
    return RenderVehicleHiDetailOpaque_767(atomic, g_d14048);
}

// 0x767af0
RpAtomic* RenderVehicleBigHi_767af0(RpAtomic* atomic) {
    return RenderVehicleHiDetailOpaque_767(atomic, g_d14040);
}

// 0x767240
void RenderQueuedVehicleAtomic_767240(RpAtomic* atomic, float) {
    AtomicDefaultRenderCB(atomic);
}

static RpAtomic* RenderVehicleHiDetailAlpha_768(RpAtomic* atomic, float lodDistance, double sortOffset) {
    if (!(gVehicleCameraDistanceSquared_d1402c < lodDistance))
        return atomic;
    unsigned short flags = VehicleHiDetailFlags_767(atomic, gVehicleCameraDistanceSquared_d1402c);
    RpClump* clump = atomic->clump;
    float depth = VehicleAtomicSortDepth_767(atomic, clump->object.parent, flags);
    float distance = gVehicleCameraDistanceSquared_d1402c;
    if (distance <= g_d14034 || (flags & 0x400) || 0.20000000298023224 <= gVehicleElevationAngle_d14028 || depth <= 0.0f || (!(flags & 0x80) && depth * depth <= distance * 0.10000000149011612)) {
        AlphaObjectInfo data;
        data.obj = atomic;
        data.callback = (void*)RenderQueuedVehicleAtomic_767240;
        if (flags & 0x40)
            data.distance = (float)(distance - sortOffset);
        else
            data.distance = depth + distance;
        if (!gAlphaList.InsertSorted(&data))
            AtomicDefaultRenderCB(atomic);
    }
    return atomic;
}

// 0x767ce0
RpAtomic* RenderBoatLo(RpAtomic* atomic) {
    if (gVehicleCameraDistanceSquared_d1402c >= g_d14048) {
        RWPLUGINOFFSET(AtomicVisibilityData, atomic, gPlugin_94d87c)->flags |= 0x2000;
        RpClump* clump = atomic->clump;
        int alpha = RWPLUGINOFFSET(ClumpVisibilityData, clump, gPlugin_94d884)->alpha;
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
RpAtomic* RenderVehicleHiDetailAlpha_7685e0(RpAtomic* atomic) {
    return RenderVehicleHiDetailAlpha_768(atomic, g_d14048, 0.00009999999747378752);
}

// 0x7688c0
RpAtomic* RenderVehicleBigHiAlpha_7688c0(RpAtomic* atomic) {
    return RenderVehicleHiDetailAlpha_768(atomic, g_d14040, 0.0);
}

// 0x767db0
RpAtomic* Fn_lit_767db0(RpAtomic* atomic) {
    RpClump* clump = atomic->clump;
    const RwV3d* position = &RwFrameGetLTM(clump->object.parent)->pos;
    const CVector* camera = g_d14058;
    float x = position->x - camera->x;
    float y = position->y - camera->y;
    float z = position->z - camera->z;
    float distanceSquared = (x * x + y * y) + z * z;
    if (distanceSquared < g_d1403c) {
        int alpha = RWPLUGINOFFSET(ClumpVisibilityData, clump, gPlugin_94d884)->alpha;
        if (alpha == 255)
            AtomicDefaultRenderCB(atomic);
        else
            RenderAtomicWithAlpha_766b30(atomic, alpha);
    }
    return atomic;
}

// 0x767e50
RpAtomic* RenderCutsceneAtomic(RpAtomic* atomic) {
    RpClump* clump = atomic->clump;
    int alpha = RWPLUGINOFFSET(ClumpVisibilityData, clump, gPlugin_94d884)->alpha;
    if (alpha == 255)
        AtomicDefaultRenderCB(atomic);
    else
        RenderAtomicWithAlpha_766b30(atomic, alpha);
    return atomic;
}

// 0x767e90
RpAtomic* RenderWeaponCB(RpAtomic* atomic) {
    RpClump* clump = atomic->clump;
    RwFrame* frame = clump->object.parent;
    CBaseModelInfo* model = *RWPLUGINOFFSET(CBaseModelInfo*, frame, gPlugin_94d880);
    const RwV3d* position = &RwFrameGetLTM(frame)->pos;
    const CVector* camera = g_d14058;
    float x = position->x - camera->x;
    float y = position->y - camera->y;
    float z = position->z - camera->z;
    float range = model->m_fDrawDistance * g_bfc538;
    float distanceSquared = (x * x + y * y) + z * z;
    if (distanceSquared < range * range)
        AtomicDefaultRenderCB(atomic);
    return atomic;
}

int TestVehicleSphere_767(void* camera, const void* sphere);                               // 0x822ae0

// 0x767140
bool TestClumpVisibility(char* clump) {
    RwFrame* frame = ((RpClump*)clump)->object.parent;
    CBaseModelInfo* model = *RWPLUGINOFFSET(CBaseModelInfo*, frame, gPlugin_94d880);
    CColModel* col = model->m_pColModel;
    struct {
        CVector center;
        float radius;
    } sphere;
    sphere.radius = col->m_boundSphereRadius;
    sphere.center = col->m_boundSphereCenter;
    RwV3dTransformPoints(&sphere.center, &sphere.center, 1, RwFrameGetLTM(frame));
    return TestVehicleSphere_767(g_d14054, &sphere) != 0;
}

// 0x767f30
bool VehicleRenderCB_767f30(char* clump) {
    const RwV3d* pos = &RwFrameGetLTM(((RpClump*)clump)->object.parent)->pos;
    const CVector* camera = g_d14058;
    float x = pos->x - camera->x;
    float y = pos->y - camera->y;
    float z = pos->z - camera->z;
    float distanceSquared = (x * x + y * y) + z * z;
    if (g_d14044 < distanceSquared)
        return false;
    return TestClumpVisibility(clump);
}

void VehicleRenderCB(); // 0x7671b0
// the clump's model info (frame plugin); vehicles get their render callback (boats / planes etc.
// with vehicle type 6 / 8 the other one)
// 0x767fb0
void SetClumpModelInfo(RpClump* clump, CBaseModelInfo* mi) {
    *RWPLUGINOFFSET(CBaseModelInfo*, (clump)->object.parent, gPlugin_94d880) = mi;
    if (mi->GetModelType() != 6)
        return;
    int vt = ((CVehicleModelInfo*)mi)->m_nVehicleType; // GetModelType() == 6: a vehicle model
    if (vt != 6 && vt != 8) {
        *RWPLUGINOFFSET(ClumpBoolRenderFn, clump, gPlugin_94d884) = VehicleRenderCB_767f30;
        return;
    }
    *RWPLUGINOFFSET(ClumpRenderFn, clump, gPlugin_94d884) = VehicleRenderCB;
}

// 0x768140 target: ?Init@?$CLinkList@UAlphaObjectInfo@@@@QAEXH@Z
// 0x768240 target: ?Init@?$CLinkList@PAVCPed@@@@QAEXH@Z
// 0x7681c0 target: ?InsertSorted@?$CLinkList@UAlphaObjectInfo@@@@QAEPAU?$CLinkNode@UAlphaObjectInfo@@@@PAUAlphaObjectInfo@@@Z
// 0x7685a0 target: ?RemoveAll@?$CLinkList@UAlphaObjectInfo@@@@QAEXXZ
template CLinkNode<AlphaObjectInfo>* CLinkList<AlphaObjectInfo>::InsertSorted(AlphaObjectInfo*);

// The five alpha lists (20, 20, 200, 100, 50 nodes) with distance range 0..1e8, one plain list (100).
// 0x768300
void Func_768300() {
    gAlphaList.Init(20);
    gAlphaList.usedHead.data.distance = 0.0f;
    gAlphaList.usedTail.data.distance = 100000000.0f;
    gAlphaBoatAtomicList.Init(20);
    gAlphaBoatAtomicList.usedHead.data.distance = 0.0f;
    gAlphaBoatAtomicList.usedTail.data.distance = 100000000.0f;
    gAlphaEntityList.Init(200);
    gAlphaEntityList.usedHead.data.distance = 0.0f;
    gAlphaEntityList.usedTail.data.distance = 100000000.0f;
    gAlphaUnderwaterEntityList.Init(100);
    gAlphaUnderwaterEntityList.usedHead.data.distance = 0.0f;
    gAlphaUnderwaterEntityList.usedTail.data.distance = 100000000.0f;
    gAlphaReallyDrawLastList.Init(50);
    gAlphaReallyDrawLastList.usedHead.data.distance = 0.0f;
    gAlphaReallyDrawLastList.usedTail.data.distance = 100000000.0f;
    gWeaponPedsForPC.Init(100);
}

// calls each entry's function (data.callback) with its data.obj and distance, the largest distance first, for
// the underwater entity list / the entity list (the latter then 0x768500)
typedef void (*SortedCB_768)(int a, float key);
static inline void CallAllBackwards_768(CLinkList<AlphaObjectInfo>& l) {
    for (CLinkNode<AlphaObjectInfo>* n = l.usedTail.prev; n != &l.usedHead; n = n->prev)
        ((SortedCB_768)n->data.callback)((int)(intptr_t)n->data.obj, n->data.distance);
}
// 0x768040
void Func_768040() { CallAllBackwards_768(gAlphaUnderwaterEntityList); }

// Render sorted vehicle atomics from far to near.
// 0x7684d0
void RenderQueuedVehicleAtomics() {
    CallAllBackwards_768(gAlphaList);
}

typedef int (*RenderStateSet_768)(int state, int value);
// sorted list 1, the largest key first, with back-face culling off (render state 0x14 cull mode 1, then 2)
// 0x768500
void Func_768500() {
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(0x14, (void*)(intptr_t)(1));
    CallAllBackwards_768(gAlphaBoatAtomicList);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(0x14, (void*)(intptr_t)(2));
}
// 0x768560
void Func_768560() {
    CallAllBackwards_768(gAlphaEntityList);
    Func_768500();
}

void Func_762be0(); // 0x762be0
void Func_762b10(); // 0x762b10
// render states for the sorted alpha entities, then calls every entry of sorted list 4, the largest
// key first
// 0x768070
void Func_768070() {
    typedef void (*RS)(int, int);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(1, (void*)(intptr_t)(0));
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(6, (void*)(intptr_t)(1));
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(8, (void*)(intptr_t)(1));
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(0xc, (void*)(intptr_t)(1));
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(10, (void*)(intptr_t)(5));
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(0xb, (void*)(intptr_t)(6));
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(0xe, (void*)(intptr_t)(1));
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(0x14, (void*)(intptr_t)(1));
    Func_762be0();
    Func_762b10();
    CallAllBackwards_768(gAlphaReallyDrawLastList);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(0xe, (void*)(intptr_t)(0));
}

void* GetAnimHierarchyFromSkinClump(void* clump);                        // 0x761890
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
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(6, (void*)(intptr_t)(1));
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(8, (void*)(intptr_t)(1));
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(0xe, (void*)(intptr_t)(1));
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(10, (void*)(intptr_t)(5));
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(0xb, (void*)(intptr_t)(6));
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(0x1e, (void*)(intptr_t)(0x14));
    for (CLinkNode<CPed*>* n = gWeaponPedsForPC.usedTail.prev; n != &gWeaponPedsForPC.usedHead; n = n->prev) {
        CPed* ped = n->data;
        if (!ped || !ped->m_pWeaponObject)
            continue;
        ped->SetupLighting();
        int type = ped->m_weapons[ped->m_currentWeaponSlot].type;
        char bone = type != 0x2e ? 0x18 : 3;
        void* h = GetAnimHierarchyFromSkinClump(ped->m_rwObject);
        RwMatrix* src = RpHAnimHierarchyGetMatrixArray((RpHAnimHierarchy *)h) + RpHAnimIDGetIndex((RpHAnimHierarchy *)h, bone);
        RwFrame* frame = ((RwObject*)ped->m_pWeaponObject)->parent;
        memcpy(&frame->modelling,src, 0x40);
        if (ped->m_weapons[ped->m_currentWeaponSlot].type == 0x2e) {
            RwMatrixTranslate(&frame->modelling,&gParachuteOffset_94d8b4, (RwOpCombineType)1);
            RwMatrixRotate(&frame->modelling,&g_9456e8, 90.0f, (RwOpCombineType)1);
        }
        ped->SetGunFlashAlpha(0);
        RwFrameUpdateObjects(frame);
        RpClumpRender((RpClump *)ped->m_pWeaponObject);
        int t = ped->m_weapons[(signed char)ped->m_currentWeaponSlot].type;
        if ((GetWeaponInfo_7771e0(t, ped->GetCurrentWeaponSkill()))->flags >> 11 & 1) {
            RwMatrix* l = RpHAnimHierarchyGetMatrixArray((RpHAnimHierarchy *)h) + RpHAnimIDGetIndex((RpHAnimHierarchy *)h, 0x22);
            memcpy(&frame->modelling,l, 0x40);
            RwMatrixRotate(&frame->modelling,&gLeftGunAxis_94d8a8, 180.0f, (RwOpCombineType)1);
            RwMatrixTranslate(&frame->modelling,&gLeftGunOffset_94d89c, (RwOpCombineType)1);
            ped->SetGunFlashAlpha(1);
            RwFrameUpdateObjects(frame);
            RpClumpRender((RpClump *)ped->m_pWeaponObject);
        }
        ped->ResetGunFlashAlpha();
    }
}

// 0x768bd0
void Func_768bd0() { gAlphaList.RemoveAll(); }

// empties sorted lists 2, 1, 3 and 4
// 0x768be0
void Func_768be0() {
    gAlphaEntityList.RemoveAll();
    gAlphaBoatAtomicList.RemoveAll();
    gAlphaUnderwaterEntityList.RemoveAll();
    gAlphaReallyDrawLastList.RemoveAll();
}

// queues the entity (with the default render callback and its distance) on sorted list 4 if it
// is model 0x93ff7c, else list 3 (entity flag 0x100000) or 2; whether queued
// 0x768c10
bool AddToRenderList(CEntity* e, float dist) {
    AlphaObjectInfo d;
    d.obj = e;
    d.callback = (void*)Func_767260;
    d.distance = dist;
    if (e->m_modelIndex == gModelC) {
        AlphaObjectInfo d4;
        d4.obj = e;
        d4.callback = (void*)Func_767260;
        d4.distance = dist;
        if (gAlphaReallyDrawLastList.InsertSorted(&d4))
            return true;
    }
    if (e->m_flags & 0x100000)
        return gAlphaUnderwaterEntityList.InsertSorted(&d) != 0;
    return gAlphaEntityList.InsertSorted(&d) != 0;
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_94d894; // 0x94d894
// 0x89cf30 target: ??__Eg_d14060@@YAXXZ
float g_d14060 = g_94d894 * 10.0; // 0xd14060

// Draft (first pass, unit 0x7667c0 bring-up): ORs flags into the 16-bit word at the atomic's plugin slot +2.
// 0x766960
void* Func_766960(RpAtomic* atomic, void* flags) {
    RWPLUGINOFFSET(AtomicVisibilityData, atomic, gPlugin_94d87c)->flags |= (unsigned short)(intptr_t)flags;
    return atomic;
}

// Draft: applies Func_766960 to every atomic of the clump.
// 0x766980
void d6c_766980(RwObject* clump, int flags) { RpClumpForAllAtomics((RpClump *)clump, (RpAtomicCallBack)Func_766960, (void*)(intptr_t)flags); }

// Draft: field_7 setter (the owner is not identified yet).
// 0x766a60
void Func_766a60(char* obj, unsigned char v) { *(obj + 7) = v; }

// Draft: flag 0x2 at +0x4c resyncs the object's sphere, then the sphere is transformed by the frame
// matrix at (*(obj+4) + 0x10) and tested against the global at 0xd14054.
extern void* gPtr_d14054;                                                     // 0xd14054
// 0x767080
int Func_767080(RpAtomic* obj) {
    RpAtomic* atomic = obj;
    if (atomic->flags & 2)
        RpAtomicResyncSphere(obj);
    float s[4];
    s[1] = atomic->boundingSphereCentre.y;
    s[0] = atomic->boundingSphereCentre.x;
    s[2] = atomic->boundingSphereCentre.z;
    RwMatrix* m = &atomic->parent->modelling;
    s[3] = atomic->radius;
    RwV3dTransformPoints((RwV3d *)s, (const RwV3d *)s, 1, m);
    return TestVehicleSphere_767(gPtr_d14054, s) != 0;
}

typedef void (*ClumpRenderFnClump)(RpClump*);
// Draft: calls the function pointer stored at (gPlugin_94d884 + a) with a.
// 0x7671e0
void Func_7671e0(RpClump* a) { (*RWPLUGINOFFSET(ClumpRenderFnClump, a, gPlugin_94d884))(a); }

// Draft: squared distance from the point at 0xd14058 (a pointer to a CVector).
// 0x767400
float Func_767400(CVector* a) {
    CVector* p = g_d14058;
    float dy = a->y - p->y;
    float dx = a->x - p->x;
    float dz = a->z - p->z;
    return dx * dx + dy * dy + dz * dz;
}

void operator_delete_arr(void* p); // 0x8533b5 (operator delete[])


// Draft: frees the buffer at +0x50 and clears the pointer.
// 0x7674b0
void __fastcall Func_7674b0(BufferOwner* obj) {
    operator_delete_arr(obj->field_50);
    obj->field_50 = 0;
}

// Draft: frees the buffer at +0x30 and clears the pointer.
// 0x7674d0
void __fastcall Func_7674d0(BufferOwner* obj) {
    operator_delete_arr(obj->field_30);
    obj->field_30 = 0;
}


// 0x767c00
void* RenderVehicleTrainHi_767c00(RpAtomic* atomic) {
    if (gVehicleCameraDistanceSquared_d1402c >= g_d14040)
        return atomic;
    if (gVehicleCameraDistanceSquared_d1402c >= g_d1404c)
        RWPLUGINOFFSET(AtomicVisibilityData, atomic, gPlugin_94d87c)->flags |= 0x2000;
    else
        RWPLUGINOFFSET(AtomicVisibilityData, atomic, gPlugin_94d87c)->flags &= ~0x2000;
    unsigned flags = RWPLUGINOFFSET(AtomicVisibilityData, atomic, gPlugin_94d87c)->flags;
    if (gVehicleCameraDistanceSquared_d1402c > g_d14030 && !(flags & 0x400) &&
        g_8a1fc0 > gVehicleElevationAngle_d14028) {
        CMatrix* atomicLtm = (CMatrix*)RwFrameGetLTM(atomic->parent);
        CMatrix* clumpLtm = (CMatrix*)RwFrameGetLTM(atomic->clump->object.parent);
        float depth = VehicleAtomicViewDepth_766db0(atomicLtm, clumpLtm, flags);
        if (depth > g_8a1d68)
            return atomic;
    }
    AtomicDefaultRenderCB(atomic);
    return atomic;
}

// 0x767d40
void* RenderBoatHi_767d40(RpAtomic* atomic) {
    if (gVehicleCameraDistanceSquared_d1402c >= g_d14048)
        return atomic;
    if (gVehicleCameraDistanceSquared_d1402c >= g_d1404c)
        RWPLUGINOFFSET(AtomicVisibilityData, atomic, gPlugin_94d87c)->flags |= 0x2000;
    else
        RWPLUGINOFFSET(AtomicVisibilityData, atomic, gPlugin_94d87c)->flags &= ~0x2000;
    AtomicDefaultRenderCB(atomic);
    return atomic;
}

// Walks the callback list at obj+0x20 (sentinel obj): node = {data, fn, float, next}, calls fn(data, f).
// 0x768010
void Func_768010(CallbackListHead* obj) {
    for (CallbackListNode* n = obj->first; n != (CallbackListNode*)obj; n = n->next)
        n->callback(n->data, n->key);
}

// A node goes back to the free list: unlinked, then inserted after the free head (this+0x28, whose next is +0x38).
// 0x7682c0 target: ?Remove@?$CLinkList@UAlphaObjectInfo@@@@QAEXPAU?$CLinkNode@UAlphaObjectInfo@@@@@Z
template void CLinkList<AlphaObjectInfo>::Remove(CLinkNode<AlphaObjectInfo>* n);

// Inserts {a, RenderQueuedVehicleAtomic_767240, key} into the first sorted list (0xd14068).
// 0x7683b0
bool Func_7683b0(int a, float key) {
    AlphaObjectInfo d = {(void*)(intptr_t)a, (void*)RenderQueuedVehicleAtomic_767240, key};
    void* r = gAlphaList.InsertSorted(&d);
    return r != 0;
}

// Inserts {a, RenderQueuedVehicleAtomic_767240, key} into the second sorted list (0xd140c0).
// 0x7683e0
bool Func_7683e0(int a, float key) {
    AlphaObjectInfo d = {(void*)(intptr_t)a, (void*)RenderQueuedVehicleAtomic_767240, key};
    return gAlphaBoatAtomicList.InsertSorted(&d) ? true : false;
}

// Inserts {a, Func_767260, key} into the fourth sorted list (0xd14170).
// 0x768410
bool Func_768410(int a, float key) {
    AlphaObjectInfo d = {(void*)(intptr_t)a, (void*)Func_767260, key};
    return gAlphaUnderwaterEntityList.InsertSorted(&d) ? true : false;
}

// Inserts {a, key, b} into the third sorted list (0xd14118). b is the caller's third argument.
// 0x768440
bool Func_768440(int a, float key, int b) {
    AlphaObjectInfo d = {(void*)(intptr_t)a, (void*)(intptr_t)b, key};
    return gAlphaEntityList.InsertSorted(&d) ? true : false;
}

// Inserts {a, RenderQueuedVehicleAtomic_767240, key} into the fifth sorted list (0xd141c8).
// 0x768470
bool Func_768470(int a, float key) {
    AlphaObjectInfo d = {(void*)(intptr_t)a, (void*)RenderQueuedVehicleAtomic_767240, key};
    return gAlphaReallyDrawLastList.InsertSorted(&d) ? true : false;
}

// Inserts {a, Func_767260, key} into the fifth sorted list (0xd141c8).
// 0x7684a0
bool Func_7684a0(int a, float key) {
    AlphaObjectInfo d = {(void*)(intptr_t)a, (void*)Func_767260, key};
    return gAlphaReallyDrawLastList.InsertSorted(&d) ? true : false;
}

// Sorts the atomic into list 0 by its frame's distance along the clump's at vector (key = 20 * dot + dist).
// 0x768720
RpAtomic* Func_768720(RpAtomic* atomic) {
    if (gVehicleCameraDistanceSquared_d1402c < g_d14040) {
        RpClump* clump = atomic->clump;
        RwFrame* clumpFrame = (clump)->object.parent;
        RwMatrix* pos = RwFrameGetLTM(atomic->parent);
        RwMatrix* m = RwFrameGetLTM(clumpFrame);
        CVector* cam = g_d14058;
        AlphaObjectInfo d;
        CVector t;
        t.x = pos->pos.x - cam->x;
        t.y = pos->pos.y - cam->y;
        t.z = pos->pos.z - cam->z;
        float dot = m->at.x * t.x + m->at.y * t.y + m->at.z * t.z;
        d.obj = atomic;
        d.callback = (void*)RenderQueuedVehicleAtomic_767240;
        d.distance = (float)(dot * 20.0 + gVehicleCameraDistanceSquared_d1402c);
        if (!gAlphaList.InsertSorted(&d))
            AtomicDefaultRenderCB(atomic);
    }
    return atomic;
}

// Same as 0x768720 with the right and up vectors and the g_d14048 threshold; the key is the negated sum.
// 0x7687e0
RpAtomic* Func_7687e0(RpAtomic* atomic) {
    if (gVehicleCameraDistanceSquared_d1402c < g_d14048) {
        RpClump* clump = atomic->clump;
        RwFrame* clumpFrame = (clump)->object.parent;
        RwMatrix* pos = RwFrameGetLTM(atomic->parent);
        RwMatrix* m = RwFrameGetLTM(clumpFrame);
        CVector* cam = g_d14058;
        AlphaObjectInfo d;
        CVector t;
        t.x = pos->pos.x - cam->x;
        t.y = pos->pos.y - cam->y;
        t.z = pos->pos.z - cam->z;
        float r = -(m->right.x * t.x + m->right.y * t.y + m->right.z * t.z) - (m->up.x * t.x + m->up.y * t.y + m->up.z * t.z);
        d.obj = atomic;
        d.callback = (void*)RenderQueuedVehicleAtomic_767240;
        d.distance = (float)(r + gVehicleCameraDistanceSquared_d1402c);
        if (!gAlphaList.InsertSorted(&d))
            AtomicDefaultRenderCB(atomic);
    }
    return atomic;
}

// Hi-detail alpha pass with the g_d14040 threshold: the sort key is distance - 0.0001 when flag 0x40 is set.
// 0x7689f0
RpAtomic* RenderVehicleTrainHiAlpha_7689f0(RpAtomic* atomic) {
    if (!(gVehicleCameraDistanceSquared_d1402c < g_d14040))
        return atomic;
    unsigned short flags = VehicleHiDetailFlags_767(atomic, gVehicleCameraDistanceSquared_d1402c);
    RpClump* clump = atomic->clump;
    float depth = VehicleAtomicSortDepth_767(atomic, clump->object.parent, flags);
    float distance = gVehicleCameraDistanceSquared_d1402c;
    bool queue = distance <= g_d14030 || (flags & 0x400) || !(gVehicleElevationAngle_d14028 < 0.20000000298023224) || depth <= 0.0f;
    if (!queue && ((flags & 0x80) || distance * 0.10000000149011612 < depth * depth))
        return atomic;
    float key = (flags & 0x40) ? (float)(distance - 0.00009999999747378752) : depth + distance;
    AlphaObjectInfo d = {atomic, (void*)RenderQueuedVehicleAtomic_767240, key};
    if (!gAlphaList.InsertSorted(&d))
        AtomicDefaultRenderCB(atomic);
    return atomic;
}

// Flags 0x2000 (set when the distance is not below g_d1404c) and 0x40 (queued into list 1) in the
// atomic's plugin short at +2; without 0x40 the atomic is rendered directly.
// 0x768b30
RpAtomic* RenderBoatHiAlpha(RpAtomic* atomic) {
    float dist = gVehicleCameraDistanceSquared_d1402c;
    if (dist < g_d14048) {
        unsigned short* flags = &RWPLUGINOFFSET(AtomicVisibilityData, atomic, gPlugin_94d87c)->flags;
        if (dist < g_d1404c)
            *flags &= 0xdfff;
        else
            *flags |= 0x2000;
        if (*flags & 0x40) {
            AlphaObjectInfo d;
            d.obj = atomic;
            d.callback = (void*)RenderQueuedVehicleAtomic_767240;
            d.distance = dist;
            if (!gAlphaBoatAtomicList.InsertSorted(&d))
                AtomicDefaultRenderCB(atomic);
        } else {
            AtomicDefaultRenderCB(atomic);
        }
    }
    return atomic;
}

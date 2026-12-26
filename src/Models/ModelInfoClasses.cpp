// Boundary: unproven (objmap low confidence). One block of model-info functions 0x4ce3e0-0x4d1550 and the store
// init thunks 0x899xxx. A split by class run broke matches: the dynamic-initializer, deleting-dtor and store ForAll
// functions need the TU that holds their global / vtable, so the block stays together. Named by content.
#include "VisibilityPlugins.h"
#include "ColModel.h"
#include "Vector.h"
#include "ColSphere.h"
#include "ColData.h"
// 0x4ce300-0x4d159c: trivial functions
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include <string.h>
#include "BaseModelInfo.h"
#include "C2dEffect.h"
#include "ModelInfoAccelerator.h"
#include "RpAtomic.h"
#include "AnimManager.h"
#include "RwObjectNameIdAssocation.h"
#include "TimeInfo.h"
#include "PedModelInfo.h"
#include "VehicleModelInfo.h"
#include "CDamageAtomicModelInfo.h"
#include "CLodTimeModelInfo.h"
#include "CTimeModelInfo.h"
#include "CWeaponModelInfo.h"
#include "DataGlobalsC.h"
#include "AEAudioPlatform.h"
#include "CModelInfoSlot.h"
#include "RwObjectNameIdAssocation.h"
#include "PedHitSphere.h"
#include "FrameSearch.h"
#include "VehicleUpgradeName.h"
#include "ModelStores.h"
#include "rw_api.h"
#include "RpHAnimHierarchy.h"
#include "RwMatrixWeights.h"
#include "AnimBlendAggregate.h"
#include "CustomPipelines.h"
#include "FileIO.h"
#include "Hash.h"
#include "ModelInfoClasses.h"
#include "NodeNamePlugin.h"
#include "RwHelpers.h"
#include "TxdStore.h"
#include "BuildingPipeline.h"
#include "CFx.h"
#include "Physical.h"


C2dEffectStore g2dEffectStore; // 0xbc3a20
RwObjectNameIdAssocation g_lit_916250[13] = { // 0x916250 (12-byte entries: name, id, flags; ends with a null name)
    {"Smid", 1, 0},
    {"Shead", 2, 0},
    {"Supperarml", 3, 0},
    {"Supperarmr", 4, 0},
    {"SLhand", 5, 0},
    {"SRhand", 6, 0},
    {"Supperlegl", 7, 0},
    {"Supperlegr", 8, 0},
    {"Sfootl", 9, 0},
    {"Sfootr", 10, 0},
    {"Slowerlegl", 12, 0},
    {"Slowerlegr", 11, 0},
    {0, 0, 0},
};
// 0x899b10 target: ??__EgAtomicModelStore@@YAXXZ
// 0x89d3f0 target: ??__FgAtomicModelStore@@YAXXZ
CAtomicStore_b260c8 gAtomicModelStore; // 0xb260c8
// 0x899b50 target: ??__EgDamageAtomicModelStore@@YAXXZ
// 0x89d410 target: ??__FgDamageAtomicModelStore@@YAXXZ
CDamageAtomicStore_b936d0 gDamageAtomicModelStore; // 0xb936d0
// 0x899b80 target: ??__EgLodAtomicModelStore@@YAXXZ
// 0x89d430 target: ??__FgLodAtomicModelStore@@YAXXZ
CLodAtomicStore_b940ac gLodAtomicModelStore; // 0xb940ac
// 0x899bb0 target: ??__EgTimeModelStore@@YAXXZ
// 0x89d450 target: ??__FgTimeModelStore@@YAXXZ
CTimeStore_b940d8 gTimeModelStore; // 0xb940d8
// 0x899bf0 target: ??__EgLodTimeModelStore@@YAXXZ
// 0x89d470 target: ??__FgLodTimeModelStore@@YAXXZ
CLodTimeStore_b2609c gLodTimeModelStore; // 0xb2609c
// 0x899c20 target: ??__EgWeaponModelStore@@YAXXZ
// 0x89d490 target: ??__FgWeaponModelStore@@YAXXZ
CWeaponStore_b958a0 gWeaponModelStore; // 0xb958a0
// 0x899c50 target: ??__EgClumpModelStore@@YAXXZ
// 0x89d4b0 target: ??__FgClumpModelStore@@YAXXZ
CClumpStore_b960a0 gClumpModelStore; // 0xb960a0
// 0x899c80 target: ??__EgVehicleModelStore@@YAXXZ
// 0x89d4d0 target: ??__FgVehicleModelStore@@YAXXZ
CVehicleStore_b96d98 gVehicleModelStore; // 0xb96d98
// 0x899cc0 target: ??__EgPedModelStore@@YAXXZ
// 0x89d4f0 target: ??__FgPedModelStore@@YAXXZ
CPedStore_bbf040 gPedModelStore; // 0xbbf040
int g_b26098; // 0xb26098 last model found
// ped hit spheres: 12 bones (bone id, body piece, offset in the bone, radius) at 0x9162f4 (PedHitSphere.h)
// the last entry's pad holds float bits (0x39a3d70a = 0.0003125f) as the exe has them
PedHitSphere gPedHitSpheres_9162f4[12] = {
    {5, 9, 0.05f, 0.0f, 0.0f, 0.15f, 0},
    {3, 3, 0.2f, 0.0f, 0.0f, 0.2f, 0},
    {3, 3, 0.0f, 0.0f, 0.0f, 0.2f, 0},
    {2, 4, -0.1f, 0.0f, 0.0f, 0.2f, 0},
    {32, 5, 0.06f, 0.0f, 0.0f, 0.14f, 0},
    {22, 6, 0.06f, 0.0f, 0.0f, 0.14f, 0},
    {33, 5, 0.05f, 0.0f, 0.0f, 0.14f, 0},
    {23, 6, 0.05f, 0.0f, 0.0f, 0.14f, 0},
    {42, 7, -0.1f, 0.0f, 0.0f, 0.18f, 0},
    {52, 8, -0.1f, 0.0f, 0.0f, 0.18f, 0},
    {43, 7, -0.18f, 0.0f, 0.0f, 0.16f, 0},
    {53, 8, -0.18f, 0.0f, 0.0f, 0.16f, 0x39a3d70a},
}; // 0x9162f4
RwMatrix* gTmpMatrixB; // 0xbffbf4
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies).
float gGameAccelerationConst_ModelInfoClasses = 0.0004f; // 0x916104
// 0x899af0 target: ??__EgGameAccelerationConstX10_ModelInfoClasses@@YAXXZ
float gGameAccelerationConstX10_ModelInfoClasses = gGameAccelerationConst_ModelInfoClasses * 10.0; // 0xb1280c
// ---- bulk pass (slice 3)
extern char gCreatingDamaged; // 0xb12810 instances get the damaged atomic

// the day/night twin (name with _nt <-> _dy): links this one to it and returns its time info
// 0x4ce780
CTimeInfo* CTimeInfo::FindOtherTimeModel(const char* name) {
    char buf[24];
    strcpy(buf, name);
    char* p = strstr(buf, "_nt");
    const char* other;
    if (p)
        other = "_dy";
    else {
        p = strstr(buf, "_dy");
        if (!p)
            return 0;
        other = "_nt";
    }
    strncpy(p, other, 4);
    unsigned key = HashKeyUpper(buf);
    CTimeInfo* t;
    int i;
    for (i = 0; i < 20000; i++) {
        CBaseModelInfo* m = gModelInfos[i];
        if (m && (t = m->GetTimeInfo()) != 0 && m->m_nKey == key)
            break;
    }
    if (i == 20000)
        return 0;
    otherModel = (short)i;
    return t;
}

// 0x4ce850
void CDamageAtomicModelInfo::Init() {
    CBaseModelInfo::Init();
    m_pDamagedAtomic = 0;
}

// 0x4ce870
void CDamageAtomicModelInfo::SetDamagedAtomic(RpAtomic* atomic) {
    m_pDamagedAtomic = atomic;
    if (IsBuildingAtomic(atomic))
        SetupBuildingAtomic(atomic);
    else if (IsMatFxAtomic(atomic))
        SetupMatFxAtomic(atomic, 0);
}

// 0x4cee00
void* Func_4cee00(void* clump) { return GetFirstAtomic(clump); }

// 0x4cee10
void Func_4cee10(RwObject* a0) { GetAnimHierarchyFromClump(a0); }

// CClumpModelInfo init: base init, no anim file (+0x20)
// 0x4cee50
int Func_4cee50(const char* a, const char* b) { return _stricmp(a, b); }

// 0x4cee70
void CClumpModelInfo::Init() {
    CBaseModelInfo::Init();
    m_nAnimFileIndex = -1;
}

// 0x4cee90
void CClumpModelInfo::Shutdown() { CBaseModelInfo::Shutdown(); }

// 0x4cef70
RpAtomic* Func_4cef70(RpAtomic* a0, void*) {
    if (IsBuildingAtomic(a0)) { // RpClumpForAllAtomics callback
        SetupBuildingAtomic(a0);
    } else {
        if (IsMatFxAtomic(a0)) {
            SetVehicleAtomicPipeline(a0);
        }
    }
    return a0;
}

// a new instance of the clump with its frame matrix (+0x10 of the frame) set from m (0 without a clump)
// 0x4cf160
RpClump* CClumpModelInfo::CreateInstanceMat(RwMatrix* m) {
    if (!m_pRwObject)
        return 0;
    RpClump* c = (RpClump*)CreateInstance();
    memcpy(&c->object.parent->modelling, m, 0x40);
    return c;
}

// CClumpModelInfo::SetAnimFile: keeps a copy of the name (+0x20) unless it is "null"
// 0x4cf260
void CClumpModelInfo::SetAnimFile(const char* name) {
    if (!_stricmp(name, "null"))
        return;
    m_animFileName = (char*)operator new(strlen(name) + 1);
    strcpy(m_animFileName, name);
}

// 0x4cf2e0
RpAtomic* Fn_lit(RpAtomic* a0, void* a1) {
    SetAtomicRenderCB(a0, (RpAtomicCallBackRender)a1); // the callback data is the render callback
    return a0;
}

// 0x4cf4a0
RwFrame* BikeClumpNodes(RwObject* clump, RwFrame** nodes) { return RwFrameForAllChildren(clump->parent, FillFrameArrayCB_4cf3f0, nodes); }

// 0x4cf540
void CBaseModelInfo::SetDrawDistance(float a0) { m_fDrawDistance = a0; }

// 0x4cf550
void Func_4cf550(int a0, CBaseModelInfo* a1) { gModelInfos[a0] = (CBaseModelInfo*)(intptr_t)a1; }

// 0x4cf590
CAtomicModelInfo* CAtomicModelInfo::AsAtomicModelInfoPtr() { return this; }

// 0x4cf5a0
char CAtomicModelInfo::GetModelType() { return 1; }

// 0x4cf5b0
int CAtomicModelInfo::GetRwModelType() { return 1; }

// 0x4cf630
CDamageAtomicModelInfo* CDamageAtomicModelInfo::AsDamageAtomicModelInfoPtr() { return this; }

// 0x4cf670
char CLodAtomicModelInfo::GetModelType() { return 8; }

// 0x4cf680
CLodAtomicModelInfo* CLodAtomicModelInfo::AsLodAtomicModelInfoPtr() { return this; }

// 0x4cf6d0
char CTimeModelInfo::GetModelType() { return 3; }

// 0x4cf6e0
CTimeInfo* CTimeModelInfo::GetTimeInfo() { return &m_timeInfo; }

// 0x4cf720
char CLodTimeModelInfo::GetModelType() { return 3; }

// 0x4cf730
CTimeInfo* CLodTimeModelInfo::GetTimeInfo() { return &m_timeInfo; }

// 0x4cf780
char CClumpModelInfo::GetModelType() { return 5; }

// 0x4cf790
int CClumpModelInfo::GetRwModelType() { return 2; }

// 0x4cf7e0
char CWeaponModelInfo::GetModelType() { return 4; }

// 0x4cf820
char CPedModelInfo::GetModelType() { return 7; }

// 0x4cfac0
C2dEffectStore* Get2dEffectStore() { return &g2dEffectStore; }

// vehicle model (type 6) of vehicle class 5 / 0
// 0x4cfad0
bool IsBoatModel(int id) {
    if (gModelInfos[id] && gModelInfos[id]->GetModelType() == 6 && ((CVehicleModelInfo*)gModelInfos[id])->m_nVehicleType == 5)
        return true;
    return false;
}

// 0x4cfb10
bool IsModelOfType(int id) {
    if (gModelInfos[id] && gModelInfos[id]->GetModelType() == 6 && ((CVehicleModelInfo*)gModelInfos[id])->m_nVehicleType == 0)
        return true;
    return false;
}

// CStore<T, n>::Init / GetNextItem / SetItemsUsed of the nine model info stores, in store order. Never called in the exe: template code the linker kept.
#define STORE_INIT(Store) void Store::Init() { count = 0; }
#define STORE_NEXT(Store, T) T* Store::GetNextItem() { return &items[count++]; }
#define STORE_SETUSED(Store) void Store::SetItemsUsed(int num) { count = num; }
// 0x4cfe00 target: ?Init@CAtomicStore_b260c8@@QAEXXZ
STORE_INIT(CAtomicStore_b260c8)
// 0x4cfe10 target: ?GetNextItem@CAtomicStore_b260c8@@QAEPAVCAtomicModelInfo@@XZ
STORE_NEXT(CAtomicStore_b260c8, CAtomicModelInfo)
// 0x4cfe20 target: ?SetItemsUsed@CAtomicStore_b260c8@@QAEXH@Z
STORE_SETUSED(CAtomicStore_b260c8)
// 0x4cfe60 target: ?Init@CDamageAtomicStore_b936d0@@QAEXXZ
STORE_INIT(CDamageAtomicStore_b936d0)
// 0x4cfe70 target: ?GetNextItem@CDamageAtomicStore_b936d0@@QAEPAVCDamageAtomicModelInfo@@XZ
STORE_NEXT(CDamageAtomicStore_b936d0, CDamageAtomicModelInfo)
// 0x4cfe80 target: ?SetItemsUsed@CDamageAtomicStore_b936d0@@QAEXH@Z
STORE_SETUSED(CDamageAtomicStore_b936d0)
// 0x4cfec0 target: ?Init@CLodAtomicStore_b940ac@@QAEXXZ
STORE_INIT(CLodAtomicStore_b940ac)
// 0x4cfed0 target: ?GetNextItem@CLodAtomicStore_b940ac@@QAEPAVCLodAtomicModelInfo@@XZ
STORE_NEXT(CLodAtomicStore_b940ac, CLodAtomicModelInfo)
// 0x4cfee0 target: ?SetItemsUsed@CLodAtomicStore_b940ac@@QAEXH@Z
STORE_SETUSED(CLodAtomicStore_b940ac)
// 0x4cff20 target: ?Init@CTimeStore_b940d8@@QAEXXZ
STORE_INIT(CTimeStore_b940d8)
// 0x4cff30 target: ?GetNextItem@CTimeStore_b940d8@@QAEPAVCTimeModelInfo@@XZ
STORE_NEXT(CTimeStore_b940d8, CTimeModelInfo)
// 0x4cff40 target: ?SetItemsUsed@CTimeStore_b940d8@@QAEXH@Z
STORE_SETUSED(CTimeStore_b940d8)
// 0x4cff80 target: ?Init@CLodTimeStore_b2609c@@QAEXXZ
STORE_INIT(CLodTimeStore_b2609c)
// 0x4cff90 target: ?GetNextItem@CLodTimeStore_b2609c@@QAEPAVCLodTimeModelInfo@@XZ
STORE_NEXT(CLodTimeStore_b2609c, CLodTimeModelInfo)
// 0x4cffa0 target: ?SetItemsUsed@CLodTimeStore_b2609c@@QAEXH@Z
STORE_SETUSED(CLodTimeStore_b2609c)
// 0x4cffe0 target: ?Init@CWeaponStore_b958a0@@QAEXXZ
STORE_INIT(CWeaponStore_b958a0)
// 0x4cfff0 target: ?GetNextItem@CWeaponStore_b958a0@@QAEPAVCWeaponModelInfo@@XZ
STORE_NEXT(CWeaponStore_b958a0, CWeaponModelInfo)
// 0x4d0000 target: ?SetItemsUsed@CWeaponStore_b958a0@@QAEXH@Z
STORE_SETUSED(CWeaponStore_b958a0)
// 0x4d0040 target: ?Init@CClumpStore_b960a0@@QAEXXZ
STORE_INIT(CClumpStore_b960a0)
// 0x4d0050 target: ?GetNextItem@CClumpStore_b960a0@@QAEPAVCClumpModelInfo@@XZ
STORE_NEXT(CClumpStore_b960a0, CClumpModelInfo)
// 0x4d0060 target: ?SetItemsUsed@CClumpStore_b960a0@@QAEXH@Z
STORE_SETUSED(CClumpStore_b960a0)
// 0x4d00a0 target: ?Init@CVehicleStore_b96d98@@QAEXXZ
STORE_INIT(CVehicleStore_b96d98)
// 0x4d00b0 target: ?GetNextItem@CVehicleStore_b96d98@@QAEPAVCVehicleModelInfo@@XZ
STORE_NEXT(CVehicleStore_b96d98, CVehicleModelInfo)
// 0x4d00d0 target: ?SetItemsUsed@CVehicleStore_b96d98@@QAEXH@Z
STORE_SETUSED(CVehicleStore_b96d98)
// 0x4d00e0 target: ?Init@CPedStore_bbf040@@QAEXXZ
STORE_INIT(CPedStore_bbf040)
// 0x4d00f0 target: ?GetNextItem@CPedStore_bbf040@@QAEPAVCPedModelInfo@@XZ
STORE_NEXT(CPedStore_bbf040, CPedModelInfo)
// 0x4d0110 target: ?SetItemsUsed@CPedStore_bbf040@@QAEXH@Z
STORE_SETUSED(CPedStore_bbf040)
#undef STORE_INIT
#undef STORE_NEXT
#undef STORE_SETUSED

// 0x4d0120
void CModelInfoSlot::Func_4d0120() { field_0 = 0; }

// 0x4d0130
void CModelInfoSlot::Func_4d0130(int a0) { field_0 = a0; }

// 0x4d0140
CModelInfoSlot* CModelInfoSlot::Func_4d0140() { return this; }

// 0x4d0a80
CPtrHolder* CPtrHolder::Func_4d0a80() {
    field_0 = 0;
    return this;
}

// 0x4d0db0
void CPtrHolder::Func_4d0db0() {
    operator delete(field_0);
    field_0 = 0;
}

// the clump's, then the hit col model (+0x34)
// 0x4d0ef0
void CPedModelInfo::DeleteRwObject() {
    CClumpModelInfo::DeleteRwObject();
    CColModel* c = m_pHitColModel;
    if (c) {
        c->~CColModel();
        CColModel::operator delete(c);
    }
    m_pHitColModel = 0;
}

// 0x4d0f90
int Func_4d0f90(int a0, CModelInfoSlot* p1) {
    p1->field_0++;
    return a0;
}

// 0x4d1010
// p1 is only ever stored to (a float), so it is typed as one.
int Func_4d1010(RpAtomic* p0, float* p1) {
    if ((p0->flags & 2)) {
        _rpAtomicResyncInterpolatedSphere(p0);
    }
    *p1 = p0->radius;
    return 0;
}

// steps the index +0x42 through [+0x3e, +0x40] (wrapping); -1 when the range is unset
// 0x4d1510
void CPedModelInfo::IncrementVoice() {
    short& cur = m_nNextVoice;
    short lo = m_nFirstVoice;
    if (lo >= 0) {
        short hi = m_nLastVoice;
        if (hi >= 0) {
            ++cur;
            if (cur > hi || cur < lo)
                cur = lo;
            return;
        }
    }
    cur = -1;
}

// 0x4d1550
void CPedModelInfo::SetClump(RpClump* a0) {
    CClumpModelInfo::SetClump(a0);
    CClumpModelInfo::SetFrameIds((void*)(intptr_t)g_lit_916250);
    if (!m_pHitColModel) {
        CreateHitColModelSkinned(a0);
    }
    RpClumpForAllAtomics((RpClump *)((intptr_t)m_pRwObject), Fn_lit, (void *)((intptr_t)Fn_lit_767db0));
    GetAnimHierarchyFromClump(a0);
}

// 0x4cf570
CAtomicModelInfo::CAtomicModelInfo() {}
// 0x4cf600
CAtomicModelInfo::~CAtomicModelInfo() {}
// 0x4d0340 target: ??_GCAtomicModelInfo@@UAEPAXI@Z

// 0x4cf610
CDamageAtomicModelInfo::CDamageAtomicModelInfo() {}
// 0x4cf640
CDamageAtomicModelInfo::~CDamageAtomicModelInfo() {}
// 0x4d0370 target: ??_GCDamageAtomicModelInfo@@UAEPAXI@Z

// 0x4cf650
CLodAtomicModelInfo::CLodAtomicModelInfo() { m_numChildren = m_numChildrenRendered = 0; }
// 0x4cf690
CLodAtomicModelInfo::~CLodAtomicModelInfo() {}
// 0x4d03a0 target: ??_GCLodAtomicModelInfo@@UAEPAXI@Z

// 0x4cf6b0
CTimeModelInfo::CTimeModelInfo() {}
// 0x4cf6f0
CTimeModelInfo::~CTimeModelInfo() {}
// 0x4d03d0 target: ??_GCTimeModelInfo@@UAEPAXI@Z

// 0x4cf700
CLodTimeModelInfo::CLodTimeModelInfo() {}
// 0x4cf740
CLodTimeModelInfo::~CLodTimeModelInfo() {}
// 0x4d0400 target: ??_GCLodTimeModelInfo@@UAEPAXI@Z

// 0x4cf750 target: ??0CClumpModelInfo@@QAE@XZ
// 0x4cf7b0 target: ??1CClumpModelInfo@@UAE@XZ
// 0x4d0430 target: ??_GCClumpModelInfo@@UAEPAXI@Z

// 0x4cf7c0
CWeaponModelInfo::CWeaponModelInfo() {}
// 0x4cf7f0
CWeaponModelInfo::~CWeaponModelInfo() {}
// 0x4d0460 target: ??_GCWeaponModelInfo@@UAEPAXI@Z

// 0x4cf800
CPedModelInfo::CPedModelInfo() { m_pHitColModel = 0; }

// frees the hit col model (+0x34)
// 0x4d0490
CPedModelInfo::~CPedModelInfo() {
    CColModel* c = m_pHitColModel;
    if (c) {
        c->~CColModel();
        CColModel::operator delete(c);
    }
}
// 0x4d04f0 target: ??_GCPedModelInfo@@UAEPAXI@Z

// the vehicle model's dtor is inline (VehicleModelInfo.h); this is the out-of-line copy the store array's dtor loop calls
// 0x4cf980 target: ??1CVehicleModelInfo@@UAE@XZ

// clears the model table and the stores, then 8 generic atomic models (ids 374..381) using the
// global col models
// 0x4d0a90
void Func_4d0a90() {
    for (int i = 0; i < 20000; i++)
        gModelInfos[i] = 0;
    gDamageAtomicModelStore.count = 0;
    gLodAtomicModelStore.count = 0;
    gTimeModelStore.count = 0;
    gLodTimeModelStore.count = 0;
    gWeaponModelStore.count = 0;
    gClumpModelStore.count = 0;
    gVehicleModelStore.count = 0;
    gPedModelStore.count = 0;
    g2dEffectStore.count = 0;
    gAtomicModelStore.count = 1;
    // unrolled: the original has eight explicit iterations (0x4d0abf-0x4d0b3c is one block, no
    // backward branch), each with its own generic col model
    CAtomicModelInfo* m;
    m = &gAtomicModelStore.items[0];          m->Init(); gModelInfos[374] = m; m->SetColModel(&gColModelDoor1, false); m->SetTexDictionary("generic"); m->m_fDrawDistance = 80.0f;
    m = &gAtomicModelStore.items[gAtomicModelStore.count++]; m->Init(); gModelInfos[375] = m; m->SetColModel(&gColModelBumper1, false); m->SetTexDictionary("generic"); m->m_fDrawDistance = 80.0f;
    m = &gAtomicModelStore.items[gAtomicModelStore.count++]; m->Init(); gModelInfos[376] = m; m->SetColModel(&gColModelPanel1, false); m->SetTexDictionary("generic"); m->m_fDrawDistance = 80.0f;
    m = &gAtomicModelStore.items[gAtomicModelStore.count++]; m->Init(); gModelInfos[377] = m; m->SetColModel(&gColModelBonnet1, false); m->SetTexDictionary("generic"); m->m_fDrawDistance = 80.0f;
    m = &gAtomicModelStore.items[gAtomicModelStore.count++]; m->Init(); gModelInfos[378] = m; m->SetColModel(&gColModelBoot1, false); m->SetTexDictionary("generic"); m->m_fDrawDistance = 80.0f;
    m = &gAtomicModelStore.items[gAtomicModelStore.count++]; m->Init(); gModelInfos[379] = m; m->SetColModel(&gColModelWheel1, false); m->SetTexDictionary("generic"); m->m_fDrawDistance = 80.0f;
    m = &gAtomicModelStore.items[gAtomicModelStore.count++]; m->Init(); gModelInfos[380] = m; m->SetColModel(&gColModelBodyPart1, false); m->SetTexDictionary("generic"); m->m_fDrawDistance = 80.0f;
    m = &gAtomicModelStore.items[gAtomicModelStore.count++]; m->Init(); gModelInfos[381] = m; m->SetColModel(&gColModelBodyPart2, false); m->SetTexDictionary("generic"); m->m_fDrawDistance = 80.0f;
}

// CModelInfo::Add<type>Model: next store slot, Init (slot 6), registered under id
// 0x4d0810
CAtomicModelInfo* AddAtomicModel_4d0810(int id) {
    CAtomicModelInfo* m = &gAtomicModelStore.items[gAtomicModelStore.count++];
    m->Init();
    gModelInfos[id] = m;
    return m;
}
// 0x4d0850
CDamageAtomicModelInfo* AddDamageAtomicModel_4d0850(int id) {
    CDamageAtomicModelInfo* m = &gDamageAtomicModelStore.items[gDamageAtomicModelStore.count++];
    m->Init();
    gModelInfos[id] = m;
    return m;
}
// 0x4d0890
CLodAtomicModelInfo* AddLodAtomicModel_4d0890(int id) {
    CLodAtomicModelInfo* m = &gLodAtomicModelStore.items[gLodAtomicModelStore.count++];
    m->Init();
    gModelInfos[id] = m;
    return m;
}
// 0x4d08d0
CTimeModelInfo* AddTimeModel_4d08d0(int id) {
    CTimeModelInfo* m = &gTimeModelStore.items[gTimeModelStore.count++];
    m->Init();
    gModelInfos[id] = m;
    return m;
}
// 0x4d0910
CLodTimeModelInfo* AddLodTimeModel_4d0910(int id) {
    CLodTimeModelInfo* m = &gLodTimeModelStore.items[gLodTimeModelStore.count++];
    m->Init();
    gModelInfos[id] = m;
    return m;
}
// 0x4d0950
CWeaponModelInfo* AddWeaponModel_4d0950(int id) {
    CWeaponModelInfo* m = &gWeaponModelStore.items[gWeaponModelStore.count++];
    m->Init();
    gModelInfos[id] = m;
    return m;
}
// 0x4d0990
CClumpModelInfo* AddClumpModel_4d0990(int id) {
    CClumpModelInfo* m = &gClumpModelStore.items[gClumpModelStore.count++];
    m->Init();
    gModelInfos[id] = m;
    return m;
}
// 0x4d09d0
CVehicleModelInfo* AddVehicleModel_4d09d0(int id) {
    CVehicleModelInfo* m = &gVehicleModelStore.items[gVehicleModelStore.count++];
    m->Init();
    gModelInfos[id] = m;
    return m;
}
// 0x4d0a10
CPedModelInfo* AddPedModel_4d0a10(int id) {
    CPedModelInfo* m = &gPedModelStore.items[gPedModelStore.count++];
    m->Init();
    gModelInfos[id] = m;
    return m;
}

// model info by name (searched up from the last hit, then down); index in *id
// 0x4cf9a0
CBaseModelInfo* GetModelInfoByName(const char* name, int* id) {
    unsigned key = HashKeyUpper(name);
    int i;
    for (i = g_b26098; i < 20000; i++) {
        CBaseModelInfo* m = gModelInfos[i];
        if (m && m->m_nKey == key)
            goto found;
    }
    for (i = g_b26098; i >= 0; i--) {
        CBaseModelInfo* m = gModelInfos[i];
        if (m && m->m_nKey == key)
            goto found;
    }
    return 0;
found:
    if (id)
        *id = i;
    g_b26098 = i;
    return gModelInfos[i];
}

// model id by name into *id (0 when there is no such model)
// 0x4cfa50
CBaseModelInfo* GetModelId_4cfa50(const char* name, unsigned short* id) {
    int i = 0;
    CBaseModelInfo* model = GetModelInfoByName(name, &i);
    if (id)
        *id = (unsigned short)i;
    return model;
}

// vehicle upgrade part flags (+0x12) from the model name prefix: 0x8000 | slot << 10 for parts, and
// 0x8100 | slot << 10 for the second list (chassis, wheels, exhausts, bumpers, misc)
// 0x4ce530
void CBaseModelInfo::SetupVehicleUpgradeFlags(const char* name) {
    unsigned short& f = m_nFlags;
    if (f & 0x8000)
        return;
    static const VehicleUpgradeName parts[] ={{"bnt_", 0}, {"bntl_", 1}, {"bntr_", 2}, {"spl_", 6}, {"wg_l_", 8}, {"wg_r_", 9}, {"fbb_", 10}, {"bbb_", 11}, {"lgt_", 12}, {"rf_", 14}, {"nto_", 15}, {"hydralics", 16}, {"stereo", 17}, {0, 0}};
    static const VehicleUpgradeName others[] ={{"chss_", 1}, {"wheel_", 2}, {"exh_", 0x13}, {"fbmp_", 12}, {"rbmp_", 13}, {"misc_a_", 0x14}, {"misc_b_", 0x15}, {"misc_c_", 0x16}, {0, 0}};
    f &= 0xff;
    for (int i = 0; parts[i].prefix; i++)
        if (!strncmp(parts[i].prefix, name, strlen(parts[i].prefix))) {
            f |= (unsigned short)((parts[i].id | 0xffe0) << 10);
            return;
        }
    for (int i = 0; others[i].prefix; i++)
        if (!strncmp(others[i].prefix, name, strlen(others[i].prefix))) {
            f |= (unsigned short)(others[i].id << 10 | 0x8100);
            return;
        }
}

// model info by name within the id range [minId, maxId]
// 0x4cfa80
CBaseModelInfo* GetModelInfoInRange(const char* name, int minId, int maxId) {
    unsigned key = HashKeyUpper(name);
    for (int i = minId; i <= maxId; i++) {
        CBaseModelInfo* m = gModelInfos[i];
        if (m && m->m_nKey == key)
            return m;
    }
    return 0;
}

// the anim file name (+0x20) becomes the anim block index
// 0x4cf2b0
void CClumpModelInfo::ConvertAnimFileIndex() {
    if (this->m_nAnimFileIndex == -1)
        return;
    int i = CAnimManager::GetAnimationBlockIndex(this->m_animFileName);
    operator delete(this->m_animFileName);
    this->m_nAnimFileIndex = i;
}

// 0x4cf770
CColModel* CClumpModelInfo::GetBoundingBox() { return this->m_pColModel; }

// anim file index (+0x20)
// 0x4cf7a0
int CClumpModelInfo::GetAnimFileIndex() { return this->m_nAnimFileIndex; }

// destroys the clump (its 2d effects leave the count +0xd), drops the txd / anim block refs and,
// with flag 0x800, the collision
// 0x4ceea0
void CClumpModelInfo::DeleteRwObject() {
    if (!m_pRwObject)
        return;
    RpAtomic* a = GetFirstAtomic_7616f0((RpClump*)m_pRwObject);
    if (a) {
        RpGeometry* geometry = a->geometry;
        m_n2dfxCount -= *RWPLUGINOFFSET(int*, geometry, gC2dEffectPluginOffset)
                            ? **RWPLUGINOFFSET(int*, geometry, gC2dEffectPluginOffset)
                            : 0;
    }
    RpClumpDestroy((RpClump *)m_pRwObject);
    m_pRwObject = 0;
    RemoveTexDictionaryRef();
    if (GetAnimFileIndex() != -1)
        CAnimManager::RemoveAnimBlockRef(GetAnimFileIndex());
    if (m_nFlags & 0x800)
        DeleteCollision();
}

// gives every skinned atomic the hierarchy h (or its own frame's); stops after the first given one
// 0x4cef30
RpAtomic* SetAtomicHierarchyCB_4cef30(RpAtomic* atomic, void* h) {
    if (h) {
        RpSkinAtomicSetHAnimHierarchy(atomic, (RpHAnimHierarchy *)h);
        return 0;
    }
    RpSkinAtomicSetHAnimHierarchy(atomic, (RpHAnimHierarchy *)GetAnimHierarchyFromFrame(atomic->parent));
    return atomic;
}

// takes the clump: 2d effect count follows its effect atomic, model info / txd / anim block refs,
// atomic setup; skinned peds get one hierarchy (bounding sphere * 1.2, bone weights normalised)
// 0x4cefb0
void CClumpModelInfo::SetClump(RpClump* clumpArg) {
    RwObject*& clump = this->m_pRwObject;
    RpAtomic* a;
    if (clump && (a = GetFirstAtomic_7616f0((RpClump*)clump)) != 0) {
        int* fx = *RWPLUGINOFFSET(int*, a->geometry, gC2dEffectPluginOffset);
        m_n2dfxCount -= fx ? (char)*fx : 0;
    }
    clump = &clumpArg->object;
    if (clumpArg && (a = GetFirstAtomic_7616f0(clumpArg)) != 0) {
        int* fx = *RWPLUGINOFFSET(int*, a->geometry, gC2dEffectPluginOffset);
        m_n2dfxCount += fx ? (char)*fx : 0;
    }
    SetClumpModelInfo((RpClump*)clump, this);
    AddTexDictionaryRef();
    if (GetAnimFileIndex() != -1)
        CAnimManager::AddAnimBlockRef(GetAnimFileIndex());
    RpClumpForAllAtomics(clumpArg, Func_4cef70, this);
    a = (RpAtomic*)GetFirstAtomic(clumpArg);
    if (!a || !RpSkinGeometryGetSkin(a->geometry))
        return;
    if (this->m_nFlags & 0x200) {
        RpClumpForAllAtomics(clumpArg, SetAtomicHierarchyCB_4cef30, 0);
        return;
    }
    RpGeometry* geo = ((RpAtomic*)GetFirstAtomic(clumpArg))->geometry;
    RpMorphTarget* morph = geo->morphTarget;
    morph->boundingSphere[3] = (float)(morph->boundingSphere[3] * 1.2000000476837158);
    int* h = (int*)GetAnimHierarchyFromClump(clumpArg);
    RpClumpForAllAtomics(clumpArg, SetAtomicHierarchyCB_4cef30, h);
    geo = ((RpAtomic*)GetFirstAtomic(clumpArg))->geometry;
    void* skin = RpSkinGeometryGetSkin(geo);
    for (int i = 0; i < geo->numVertices; i++) {
        RwMatrixWeights* w = RpSkinGetVertexBoneWeights((RpSkin *)skin) + i;
        float sum = w->w[0] + w->w[1] + w->w[2] + w->w[3];
        w->w[0] /= sum;
        w->w[1] /= sum;
        w->w[2] /= sum;
        w->w[3] /= sum;
    }
    *h = 0x3000;
}


// searches the frame tree (frames without an id yet) for the frame named data[0], stored in data[1]
// 0x4cf350
RwFrame* FindFrameByNameCB(RwFrame* frame, void* data) {
    void** d = (void**)data;
    if (!GetFrameHierarchyId(frame)) {
        const char* nodeName = GetFrameNodeName(frame);
        const char* name = (const char*)d[0];
        if (!_stricmp(name, nodeName)) {
            d[1] = frame;
            return 0;
        }
    }
    RwFrameForAllChildren(frame, FindFrameByNameCB, data);
    return d[1] ? 0 : frame;
}
// fills table[id] with every frame that has an id
// 0x4cf3f0
RwFrame* FillFrameArrayCB_4cf3f0(RwFrame* frame, void* table) {
    int id = GetFrameHierarchyId(frame);
    if (id > 0)
        ((void**)table)[id] = frame;
    RwFrameForAllChildren(frame, FillFrameArrayCB_4cf3f0, table);
    return frame;
}
// gives the named frames of the clump (m_pRwObject) their ids (entries with flag 1 skipped); the table is
// RwObjectNameIdAssocation (include/RwObjectNameIdAssocation.h)
// 0x4cf4c0
void CClumpModelInfo::SetFrameIds(void* table) {
    RwObjectNameIdAssocation* t = (RwObjectNameIdAssocation*)table;
    for (int i = 0; t[i].m_pName; i++) {
        if (t[i].m_dwFlags & 1)
            continue;
        void* d[2] = {(void*)t[i].m_pName, 0};
        RwFrameForAllChildren(((RpClump*)m_pRwObject)->object.parent, FindFrameByNameCB, d);
        if (d[1])
            SetFrameHierarchyId((RwFrame*)d[1], t[i].m_dwHierarchyId);
    }
}

// the ped's hit col model: one sphere per hit bone, positioned from the skinned pose of the clump
// 0x4d1040
void CPedModelInfo::CreateHitColModelSkinned(void* clump) {
    void* h = GetAnimHierarchyFromSkinClump(clump);
    CColModel* col = new CColModel;
    RwMatrix* inv = gTmpMatrixA;
    RwMatrix* m = gTmpMatrixB;
    col->AllocateData(0xc, 0, 0, 0, 0, false);
    RwMatrixInvert(inv, &((RpClump*)clump)->object.parent->modelling);
    CColSphere* s = col->m_pColData->m_pSpheres;
    for (int i = 0; i < 12; i++, s += 1) {
        PedHitSphere& e = gPedHitSpheres_9162f4[i];
        CVector p = CVector(e.x, e.y, e.z);
        *m = *inv;
        int idx = RpHAnimIDGetIndex((RpHAnimHierarchy *)h, e.bone);
        RwMatrixTransform(m, (const RwMatrix *)(RpHAnimHierarchyGetMatrixArray((RpHAnimHierarchy *)h) + idx), (RwOpCombineType)1);
        RwV3dTransformPoints(&p, &p, 1, m);
        s->m_center = p;
        s->m_radius = e.radius;
        s->m_Surface.m_nMaterial = 0x3e;
        s->m_Surface.m_nPiece = (char)e.piece;
    }
    CVector c = CVector(0.0f, 0.0f, 0.0f);
    col->m_boundSphere.Set(1.5f, c);
    CVector mx = CVector(0.5f, 0.5f, 1.2f), mn = CVector(-0.5f, -0.5f, -1.2f);
    col->SetBox(&mn, &mx);
    col->m_colSlot = 0;
    m_pHitColModel = col;
}

// Updates the hit model in clump-local coordinates.
// 0x4d11f0
CColModel* CPedModelInfo::AnimatePedColModelSkinned(RpClump* clump) {
    if (!m_pHitColModel) {
        CreateHitColModelSkinned(clump);
        return m_pHitColModel;
    }
    CColModel* col = m_pHitColModel;
    CColSphere* spheres = col->m_pColData->m_pSpheres;
    void* hierarchy = GetAnimHierarchyFromSkinClump(clump);
    RwMatrix* inverse = gTmpMatrixA;
    RwMatrix* combined = gTmpMatrixB;
    RwFrame* frame = clump->object.parent;
    RwMatrixInvert(inverse, (const RwMatrix *)&frame->modelling);
    for (int i = 0; i < 12; ++i) {
        const PedHitSphere& sphere = gPedHitSpheres_9162f4[i];
        CVector point = CVector(sphere.x, sphere.y, sphere.z);
        *combined = *inverse;
        int index = RpHAnimIDGetIndex((RpHAnimHierarchy *)hierarchy, sphere.bone);
        RwMatrixTransform(combined, (const RwMatrix *)(RpHAnimHierarchyGetMatrixArray((RpHAnimHierarchy *)hierarchy) + index), (RwOpCombineType)1);
        RwV3dTransformPoints(&point, &point, 1, combined);
        spheres[i].m_center = point;
    }
    CVector centre = CVector(0.0f, 0.0f, 0.0f);
    *combined = *inverse;
    int spine = RpHAnimIDGetIndex((RpHAnimHierarchy *)hierarchy, 3);
    RwMatrixTransform(combined, (const RwMatrix *)(RpHAnimHierarchyGetMatrixArray((RpHAnimHierarchy *)hierarchy) + spine), (RwOpCombineType)1);
    RwV3dTransformPoints(&centre, &centre, 1, combined);
    col->m_boundSphere.Set(1.5f, centre);
    const CVector extent = CVector(1.2f, 1.2f, 1.2f);
    {
        CVector lo = centre - extent, hi = centre + extent;
        col->SetBox(&lo, &hi);
    }
    return col;
}

// the hit col model (made first if missing) moved to the clump's current skinned pose: sphere
// centres from the bones, bound sphere and box around the spine (bone 3)
// 0x4d13b0
CColModel* CPedModelInfo::AnimatePedColModelSkinnedWorld(RwObject* clump) {
    if (!m_pHitColModel)
        CreateHitColModelSkinned((void*)(intptr_t)clump);
    CColData* data = m_pHitColModel->m_pColData;
    void* h = GetAnimHierarchyFromSkinClump((void*)(intptr_t)clump);
    for (int i = 0; i < 12; i++) {
        PedHitSphere& e = gPedHitSpheres_9162f4[i];
        CVector p = CVector(e.x, e.y, e.z);
        int idx = RpHAnimIDGetIndex((RpHAnimHierarchy *)h, e.bone);
        RwV3dTransformPoints(&p, &p, 1, (const RwMatrix *)(RpHAnimHierarchyGetMatrixArray((RpHAnimHierarchy *)h) + idx));
        data->m_pSpheres[i].m_center = p;
    }
    CVector c = CVector(0.0f, 0.0f, 0.0f);
    int idx = RpHAnimIDGetIndex((RpHAnimHierarchy *)h, 3);
    RwV3dTransformPoints(&c, &c, 1, (const RwMatrix *)(RpHAnimHierarchyGetMatrixArray((RpHAnimHierarchy *)h) + idx));
    (&m_pHitColModel->m_boundSphere)->Set(1.5f, c);
    CVector mx = CVector((float)(c.x + 1.2000000476837158), (float)(c.y + 1.2000000476837158), (float)(c.z + 1.2000000476837158));
    CVector mn = CVector((float)(c.x - 1.2000000476837158), (float)(c.y - 1.2000000476837158), (float)(c.z - 1.2000000476837158));
    m_pHitColModel->SetBox(&mn, &mx);
    return m_pHitColModel;
}

// searches the frame tree for the frame with hierarchy id data->id, stored in data->found
// 0x4cf3b0
RwFrame* FindFrameByIdCB(RwFrame* frame, void* data) {
    FrameSearch* d = (FrameSearch*)data;
    if (d->id == GetFrameHierarchyId(frame)) {
        d->found = frame;
        return 0;
    }
    RwFrameForAllChildren(frame, FindFrameByIdCB, data);
    return d->found ? 0 : frame;
}

// a clone of the clump: skinned ones get their own hierarchy and RW animation; animated models
// (flag 0x100) start their anim
// 0x4cf190
RwObject* CClumpModelInfo::CreateInstance() {
    CClumpModelInfo* self = this;
    if (!this->m_pRwObject)
        return 0;
    AddRef();
    RwObject* c = (RwObject*)RpClumpClone((RpClump *)this->m_pRwObject);
    RpAtomic* a = (RpAtomic*)GetFirstAtomic(c);
    if (a && RpSkinGeometryGetSkin(a->geometry) && !(this->m_nFlags & 0x200)) {
        RpHAnimHierarchy* h = (RpHAnimHierarchy*)GetAnimHierarchyFromClump(c);
        RpClumpForAllAtomics((RpClump *)c, SetAtomicHierarchyCB_4cef30, h);
        RtAnimInterpolatorSetCurrentAnim(h->currentAnim, (RtAnimAnimation *)CreateRtAnimation(h));
        h->flags = 0x3000;
    }
    if (this->m_nFlags & 0x100) {
        InitClumpAnimData(c);
        CAnimBlendHierarchy* an = CAnimManager::GetAnimation(this->m_nKey, &gAnimBlocks[self->m_nAnimFileIndex]);
        if (an)
            CAnimManager::BlendAnimation(c, an, 2, 1.0f);
    }
    RemoveRef();
    return c;
}

// finds the frame named data[0] (case-insensitive), stored in data[1]
// 0x4cf300
RwFrame* FindFrameByNameAnyCB_4cf300(RwFrame* frame, void* data) {
    void** d = (void**)data;
    const char* nodeName = GetFrameNodeName(frame);
    const char* name = (const char*)d[0];
    if (!_stricmp(name, nodeName)) {
        d[1] = frame;
        return 0;
    }
    RwFrameForAllChildren(frame, FindFrameByNameAnyCB_4cf300, data);
    return d[1] ? 0 : frame;
}
// the frame with id under the clump's frame (callback 0x4cf3b0)
// 0x4cf420
RwFrame* GetFrameById(void* clump, int id) {
    FrameSearch s;
    s.id = id;
    s.found = 0;
    RwFrameForAllChildren(((RpClump*)clump)->object.parent, FindFrameByIdCB, &s);
    return (RwFrame*)s.found;
}

// 0x4cf460
void* GetFrameFromName(void* clump, const char* name) {
    void* d[2] = {(void*)name, 0};
    RwFrameForAllChildren(((RpClump*)clump)->object.parent, FindFrameByNameAnyCB_4cf300, d);
    return d[1];
}


// 0x4ce3e0
void CAtomicModelInfo::DeleteRwObject() {
    if (m_pRwObject) {
        RpGeometry* geometry = ((RpAtomic*)m_pRwObject)->geometry;
        m_n2dfxCount -= *RWPLUGINOFFSET(int*, geometry, gC2dEffectPluginOffset)
                            ? **RWPLUGINOFFSET(int*, geometry, gC2dEffectPluginOffset)
                            : 0;
        RwFrame* frame = ((RpAtomic*)m_pRwObject)->parent;
        RpAtomicSetFrame((RpAtomic*)m_pRwObject, 0);
        RpAtomicDestroy((RpAtomic*)m_pRwObject);
        RwFrameDestroy(frame);
        m_pRwObject = 0;
        RemoveTexDictionaryRef();
        if (GetAnimFileIndex() != -1)
            CAnimManager::RemoveAnimBlockRef(GetAnimFileIndex());
    }
}

// 0x4ce8c0
RpClump* CDamageAtomicModelInfo::CreateInstanceMat(RwMatrix* matrix) {
    if (gCreatingDamaged) {
        if (!m_pDamagedAtomic)
            return 0;
        RpClump* a = (RpClump*)RpAtomicClone(m_pDamagedAtomic);
        RwFrame* f = RwFrameCreate();
        memcpy(&f->modelling, matrix, 0x40);
        RpAtomicSetFrame((RpAtomic *)a, f);
        return a;
    }
    return CAtomicModelInfo::CreateInstanceMat(matrix);
}

// 0x4ce910
RwObject* CDamageAtomicModelInfo::CreateInstance() {
    if (gCreatingDamaged) {
        if (!m_pDamagedAtomic)
            return 0;
        RpAtomic* a = RpAtomicClone(m_pDamagedAtomic);
        RpAtomicSetFrame(a, RwFrameCreate());
        return (RwObject*)a;
    }
    if (!m_pRwObject)
        return 0;
    AddRef();
    RpAtomic* a = RpAtomicClone((RpAtomic*)m_pRwObject);
    RpAtomicSetFrame(a, RwFrameCreate());
    RemoveRef();
    return (RwObject*)a;
}

// 0x4ce980
void CDamageAtomicModelInfo::DeleteRwObject() {
    RpAtomic* a = m_pDamagedAtomic;
    if (a) {
        RwFrame* frame = a->parent;
        RpAtomicDestroy(a);
        RwFrameDestroy(frame);
        m_pDamagedAtomic = 0;
    }
    CAtomicModelInfo::DeleteRwObject();
}

// the clump's first atomic has a skinned geometry
// 0x4cee20
bool IsClumpSkinned_4cee20(void* clump) {
    RpAtomic* a = (RpAtomic*)GetFirstAtomic(clump);
    if (a)
        return RpSkinGeometryGetSkin(a->geometry) != 0;
    return false;
}

// 0x4cf530
void CLodAtomicModelInfo::Init() { CAtomicModelInfo::Init(); }

// destroys an atomic and its frame
// 0x4cf5c0
void DestroyAtomicAndFrame_4cf5c0(RpAtomic* atomic) {
    if (atomic) {
        RwFrame* frame = atomic->parent;
        if (frame) {
            RpAtomicSetFrame(atomic, 0);
            RwFrameDestroy(frame);
        }
        RpAtomicDestroy(atomic);
    }
}

// 0x4cf830
void C2dEffect::Shutdown_4cf830() {
    if (type == 0) {
        if (u.light.coronaTex) {
            RwTextureDestroy((RwTexture *)u.light.coronaTex);
            u.light.coronaTex = 0;
        }
        if (u.light.shadowTex) {
            RwTextureDestroy((RwTexture *)u.light.shadowTex);
            u.light.shadowTex = 0;
        }
    } else if (type == 7) {
        if (u.t7.data) {
            RwFree(u.t7.data);
            u.t7.data = 0;
        }
        if (u.t7.atomic) {
            DestroyAtomicAndFrame_4cf5c0((RpAtomic*)u.t7.atomic);
            u.t7.atomic = 0;
        }
    }
}

// the model info whose name key (+0x4) is key, its id in *id
// 0x4cfa10
CBaseModelInfo* GetModelInfoByKey(unsigned key, int* id) {
    int i;
    CBaseModelInfo* m;
    i = 0;
    for (;;) {
        m = gModelInfos[i];
        if (m && m->m_nKey == key)
            break;
        ++i;
        if (i >= 20000)
            return 0;
    }
    if (id)
        *id = i;
    return m;
}

// vehicle models (type 6) by vehicle class (+0x3c)
#define IS_VEHICLE_CLASS(id, c) \
    (gModelInfos[id] && gModelInfos[id]->GetModelType() == 6 && ((CVehicleModelInfo*)gModelInfos[id])->m_nVehicleType == (c))
// 0x4cfb50
bool IsVehicleClass6_4cfb50(int id) { return IS_VEHICLE_CLASS(id, 6) ? true : false; }
// 0x4cfb90
bool IsVehicleClass3_4cfb90(int id) { return IS_VEHICLE_CLASS(id, 3) ? true : false; }
// 0x4cfbd0
bool IsVehicleClass4_4cfbd0(int id) { return IS_VEHICLE_CLASS(id, 4) ? true : false; }
// 0x4cfc10
bool IsVehicleClass9_4cfc10(int id) { return IS_VEHICLE_CLASS(id, 9) ? true : false; }
// 0x4cfc50
bool IsVehicleClass8_4cfc50(int id) { return IS_VEHICLE_CLASS(id, 8) ? true : false; }
// 0x4cfc90
bool IsVehicleClass1_4cfc90(int id) { return IS_VEHICLE_CLASS(id, 1) ? true : false; }
// 0x4cfcd0
bool IsVehicleClass2_4cfcd0(int id) { return IS_VEHICLE_CLASS(id, 2) ? true : false; }
// 0x4cfd10
bool IsVehicleClass10_4cfd10(int id) { return IS_VEHICLE_CLASS(id, 10) ? true : false; }
// 0x4cfd50
bool IsVehicleClass11_4cfd50(int id) { return IS_VEHICLE_CLASS(id, 11) ? true : false; }

// the vehicle class (+0x3c) of a vehicle model, else -1
// 0x4cfd90
int GetVehicleClass_4cfd90(int id) {
    if (id >= 20000)
        return -1;
    CBaseModelInfo* m = gModelInfos[id];
    if (m && m->GetModelType() == 6)
        return ((CVehicleModelInfo*)m)->m_nVehicleType;
    return -1;
}

#define STORE_FORALL(Store)                            \
    void Store::ForAll(void (CBaseModelInfo::*fn)()) { \
        for (int i = 0; i < count; i++)                \
            (((CBaseModelInfo*)&items[i])->*fn)();     \
    }
// 0x4d0150 target: ?ForAll@CAtomicStore_b260c8@@QAEXP8CBaseModelInfo@@AEXXZ@Z
STORE_FORALL(CAtomicStore_b260c8)
// 0x4d0180 target: ?ForAll@CDamageAtomicStore_b936d0@@QAEXP8CBaseModelInfo@@AEXXZ@Z
STORE_FORALL(CDamageAtomicStore_b936d0)
// 0x4d01b0 target: ?ForAll@CLodAtomicStore_b940ac@@QAEXP8CBaseModelInfo@@AEXXZ@Z
STORE_FORALL(CLodAtomicStore_b940ac)
// 0x4d01e0 target: ?ForAll@CTimeStore_b940d8@@QAEXP8CBaseModelInfo@@AEXXZ@Z
STORE_FORALL(CTimeStore_b940d8)
// 0x4d0210 target: ?ForAll@CLodTimeStore_b2609c@@QAEXP8CBaseModelInfo@@AEXXZ@Z
STORE_FORALL(CLodTimeStore_b2609c)
// 0x4d0240 target: ?ForAll@CWeaponStore_b958a0@@QAEXP8CBaseModelInfo@@AEXXZ@Z
STORE_FORALL(CWeaponStore_b958a0)
// 0x4d0270 target: ?ForAll@CClumpStore_b960a0@@QAEXP8CBaseModelInfo@@AEXXZ@Z
STORE_FORALL(CClumpStore_b960a0)
// 0x4d02a0 target: ?ForAll@CVehicleStore_b96d98@@QAEXP8CBaseModelInfo@@AEXXZ@Z
STORE_FORALL(CVehicleStore_b96d98)
// 0x4d02d0 target: ?ForAll@CPedStore_bbf040@@QAEXP8CBaseModelInfo@@AEXXZ@Z
STORE_FORALL(CPedStore_bbf040)

// 0x4d0300
void C2dEffectStore::ForAll(void (C2dEffect::*fn)()) {
    for (int i = 0; i < count; i++)
        (items[i].*fn)();
}

// 0x4d0330 target: ??_9CBaseModelInfo@@$BBM@AE

// (the scalar deleting dtors 0x4d0340.. are the compiler's ??_G of each class, annotated at its dtor above)

// shuts down every model info (slot 7) and 2d effect, then empties the stores
// 0x4d05e0
void ShutdownModelInfos() {
    gAtomicModelStore.ForAll(&CBaseModelInfo::Shutdown);
    gDamageAtomicModelStore.ForAll(&CBaseModelInfo::Shutdown);
    gLodAtomicModelStore.ForAll(&CBaseModelInfo::Shutdown);
    gTimeModelStore.ForAll(&CBaseModelInfo::Shutdown);
    gLodTimeModelStore.ForAll(&CBaseModelInfo::Shutdown);
    gWeaponModelStore.ForAll(&CBaseModelInfo::Shutdown);
    gClumpModelStore.ForAll(&CBaseModelInfo::Shutdown);
    gVehicleModelStore.ForAll(&CBaseModelInfo::Shutdown);
    gPedModelStore.ForAll(&CBaseModelInfo::Shutdown);
    g2dEffectStore.ForAll(&C2dEffect::Shutdown_4cf830);
    gAtomicModelStore.count = 0;
    gDamageAtomicModelStore.count = 0;
    gLodAtomicModelStore.count = 0;
    gTimeModelStore.count = 0;
    gLodTimeModelStore.count = 0;
    gWeaponModelStore.count = 0;
    gClumpModelStore.count = 0;
    gVehicleModelStore.count = 0;
    gPedModelStore.count = 0;
    g2dEffectStore.count = 0;
}

// 0x4d0d40
void CModelInfoAccelerator::AddModelInfoId(unsigned short id) { m_pIDs[m_nNumIDs++] = id; }

// 0x4d0e10
// CModelInfoAccelerator::GetModelInfoIdFile (same body)
bool CModelInfoAccelerator::GetModelInfoIdFile() {
    FILE* f = FileOpen(m_szFilePath, "rb");
    m_bFileRead = (intptr_t)f > 0;
    m_pIDs = (unsigned short*)operator new(0x5046 * sizeof(unsigned short)); // 20550 ids; the original calls the scalar operator new (0x8535ae), not new[]
    memset(m_pIDs, 0, 0xa08c);
    if (m_bFileRead) {
        FileRead(f, m_pIDs, 0xa08c);
        FileClose(f);
    }
    return m_bFileRead;
}

// 0x4d0e70
// CModelInfoAccelerator::EndOfLoadPhase (same body)
void CModelInfoAccelerator::EndOfLoadPhase() {
    if (!m_bFileRead) {
        FILE* f = FileOpenWrite(m_szFilePath);
        if ((intptr_t)f > 0) {
            FileWrite(f, m_pIDs, 0xa08c);
            FileClose(f);
        }
    }
    operator delete(m_pIDs); // scalar, as the allocation
    m_pIDs = 0;
}

// 0x4d0ec0
// CModelInfoAccelerator::Begin (returns void)
void CModelInfoAccelerator::SetName_4d0ec0(const char* n) {
    strcpy(m_szFilePath, n);
    if (!field_1A)
        GetModelInfoIdFile();
}

// rw callback: appends the object to the list *data
// 0x4d0f20
void* CollectObjectCB_4d0f20(void* object, void*** data) {
    **data = object;
    (*data)++;
    return object;
}

// rw callback: the next atomic of the list *data takes this atomic's frame and clump
// 0x4d0f40
void* SwapAtomicCB_4d0f40(RpAtomic* atomic, char*** data) {
    RpClump* clump = atomic->clump;
    char* other = **data;
    RpClump* otherClump = ((RpAtomic*)other)->clump;
    RpAtomicSetFrame((RpAtomic *)other, atomic->parent);
    RpClumpRemoveAtomic(otherClump, (RpAtomic *)other);
    RpClumpAddAtomic(clump, (RpAtomic *)other);
    (*data)++;
    return atomic;
}

// rw callback: searches the frame tree for the frame named data[0] (case-insensitive), into data[1]
// 0x4d0fa0
RwFrame* FindFrameByNameCB_4d0fa0(RwFrame* frame, void* d) {
    void** data = (void**)d;
    const char* frameName = GetFrameNodeName(frame);
    const char* targetName = (const char*)data[0];
    const char* frameKey = frameName + 1;
    const char* targetKey = targetName + 1;
    if (_stricmp(targetKey, frameKey) == 0) {
        data[1] = frame;
        return 0;
    }
    RwFrameForAllChildren(frame, FindFrameByNameCB_4d0fa0, data);
    return data[1] ? 0 : frame;
}

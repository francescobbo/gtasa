#include "ColModel.h"
#include "Vector.h"
#include "ColSphere.h"
// 0x4ce300-0x4d159c: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include <string.h>
#include "BaseModelInfo.h"
#include "C2dEffect.h"
#include "ModelInfoAccelerator.h"
#include "RpAtomic.h"
#include "AnimManager.h"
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
#include "Camera.h"
#include "CustomPipelines.h"
#include "Hash.h"
#include "TxdStore.h"
#include "VisibilityPlugins.h"
#include "BuildingPipeline.h"
#include "CFx.h"
void CompareName(int);                 // 0x8559f4
void GetFirstAtomic(int);                 // 0x761690
void GetAnimHierarchyFromClump(int);                 // 0x761960
// CAtomicModelInfo (0x4ce300-0x4ce780): an object file of its own. 0x4cf530 (in the model info store unit) jumps to
// CAtomicModelInfo::Init and does not fold it into the base call.

// Time info of a time model (on hour +0, off hour +1, other model id +2).

// takes the atomic: 2d effect count follows the geometry, txd / anim block refs, pipeline setup;
// graffiti-tag models (flags 0x3000) get their tag setup
// 0x4ce300
void CAtomicModelInfo::SetAtomic(RpAtomic* atomicArg) {
    RwObject*& atomic = m_pRwObject;
    if (atomic) {
        RpGeometry* geometry = ((RpAtomic*)atomic)->geometry;
        m_n2dfxCount -= *RWPLUGINOFFSET(int*, geometry, gC2dEffectPluginOffset)
                            ? **RWPLUGINOFFSET(int*, geometry, gC2dEffectPluginOffset)
                            : 0;
    }
    RpAtomic* a = atomicArg;
    atomic = &a->object;
    RpGeometry* geometry = a->geometry;
    m_n2dfxCount += *RWPLUGINOFFSET(int*, geometry, gC2dEffectPluginOffset)
                        ? **RWPLUGINOFFSET(int*, geometry, gC2dEffectPluginOffset)
                        : 0;
    AddTexDictionaryRef();
    if (GetAnimFileIndex() != -1)
        CAnimManager::AddAnimBlockRef(GetAnimFileIndex());
    if (IsBuildingAtomic(a))
        SetupBuildingAtomic(a);
    else if (IsMatFxAtomic(a))
        SetupMatFxAtomic(a, 0);

    unsigned short f = m_nFlags;
    if (!(f & 0x8000) && (f & 0x7800) == 0x3000)
        SetupTagAtomic(a);
    m_nFlags |= 1;
}

// 0x4ce3d0 target: ?Init@CAtomicModelInfo@@UAEXXZ
void CAtomicModelInfo::Init() { CBaseModelInfo::Init(); }

// 0x4ce460
RwObject* CBaseModelInfo::Func_4ce460(float a0) {
    if (a0 < m_fDrawDistance * gCamera.LODDistMultiplier) {
        return m_pRwObject;
    }
    return 0;
}

// an instance: the atomic cloned on a new frame with the given matrix
// 0x4ce490
RpClump* CAtomicModelInfo::CreateInstanceMat(RwMatrix* matrix) {
    if (!m_pRwObject)
        return 0;
    AddRef();
    RpClump* a = (RpClump*)RpAtomicClone((RpAtomic *)m_pRwObject);
    RwFrame* f = RwFrameCreate();
    memcpy(&f->modelling, matrix, 0x40);
    RpAtomicSetFrame((RpAtomic *)a, f);
    RemoveRef();
    return a;
}
// an instance: the atomic cloned on a new frame
// 0x4ce4f0
RwObject* CAtomicModelInfo::CreateInstance() {
    if (!m_pRwObject)
        return 0;
    AddRef();
    RpAtomic* a = RpAtomicClone((RpAtomic *)m_pRwObject);
    RpAtomicSetFrame(a, RwFrameCreate());
    RemoveRef();
    return (RwObject*)a;
}


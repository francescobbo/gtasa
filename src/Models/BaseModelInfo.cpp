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
#include "CustomPipelines.h"
#include "RwHelpers.h"
#include "TxdStore.h"
#include "VisibilityPlugins.h"
#include "CFx.h"
#include "ModelInfoClasses.h"
void CompareName(int);                 // 0x8559f4
void RpClumpForAllAtomics(int, int, int);       // 0x77e360
void GetFirstAtomic(int);                 // 0x761690
void GetAnimHierarchyFromClump(int);                 // 0x761960
int RwFrameForAllChildren(int, int, int);        // 0x8255d0
// CBaseModelInfo (0x4ce9c0-0x4cee00): an object file of its own. The callers in the other model info units
// (0x4ce3d0, 0x4ce850, 0x4cee70, 0x4cee90) do not see these bodies: they call them and reload `this` after.


// 0x4ce9c0
void CBaseModelInfo::Func_4ce9c0(int a0) {
    if (a0) {
        m_nFlags |= 128;
        return;
    }
    m_nFlags &= 65407;
}

// 2d effect i of a geometry (the plugin's list)
// 0x4cea00
char* GetGeometry2dEffect_4cea00(char* geometry, int i) {
    return *RWPLUGINOFFSET(char*, geometry, gC2dEffectPluginOffset) + i * 0x40 + 4;
}

// ---- Model info stores (exe bring-up). The nine stores of model infos (count, then the array) and
// their static initializers / atexit destructors; the elements are the real classes (BaseModelInfo.h,
// CDamageAtomicModelInfo.h, CTimeModelInfo.h, ..., VehicleModelInfo.h, PedModelInfo.h).
// CBaseModelInfo constructor (the derived ones call it; the scalar deleting dtor ??_G is 0x4ceac0)
// 0x4cea20
CBaseModelInfo::CBaseModelInfo() {
    m_nRefCount = 0;
    m_nTxdIndex = -1;
}

// 0x4cea50
CAtomicModelInfo* CBaseModelInfo::AsAtomicModelInfoPtr() { return 0; }

// 0x4cea60
CDamageAtomicModelInfo* CBaseModelInfo::AsDamageAtomicModelInfoPtr() { return 0; }

// 0x4cea70
CLodAtomicModelInfo* CBaseModelInfo::AsLodAtomicModelInfoPtr() { return 0; }

// 0x4cea80
CTimeInfo* CBaseModelInfo::GetTimeInfo() { return 0; }

// 0x4cea90
void CBaseModelInfo::SetAnimFile(const char* a0) {}

// 0x4ceaa0
void CBaseModelInfo::ConvertAnimFileIndex() {}

// 0x4ceab0
int CBaseModelInfo::GetAnimFileIndex() { return -1; }

// 0x4ceac0 target: ??_GCBaseModelInfo@@UAEPAXI@Z

// CBaseModelInfo init: no txd, col model or 2d effects, lod distance 2000 (fields by offset)
// 0x4ceaf0 target: ?Init@CBaseModelInfo@@UAEXXZ
void CBaseModelInfo::Init() {
    m_nRefCount = 0;
    m_nTxdIndex = -1;
    m_pColModel = 0;
    m_n2dEffectIndex = -1;
    m_n2dfxCount = 0;
    m_nObjectInfoIndex = -1;
    m_fDrawDistance = 2000.0f;
    m_pRwObject = 0;
    m_nFlags = 0xc0;
}

// (defined here, after the slot types)
// 0x4ceb30
void CBaseModelInfo::SetTexDictionary(const char* name) {
    m_nTxdIndex = (short)FindTxdSlot(name);
    if (m_nTxdIndex == -1)
        m_nTxdIndex = (short)AddTxdSlot(name);
}

// 0x4ceb60
void CBaseModelInfo::ClearTexDictionary() { m_nTxdIndex = -1; }

// 0x4ceb70
void CBaseModelInfo::AddTexDictionaryRef() { AddTxdRef(m_nTxdIndex); }

// one user less of the texture dictionary
// 0x4ceb80
void CBaseModelInfo::RemoveTexDictionaryRef() { ReleaseTxdAndRemoveIfUnused(m_nTxdIndex); }

// 0x4ceb90
void CBaseModelInfo::AddRef() {
    m_nRefCount++;
    AddTxdRef(m_nTxdIndex);
}

// one user less of the model and its dictionary
// 0x4ceba0
void CBaseModelInfo::RemoveRef() {
    m_nRefCount--;
    ReleaseTxdAndRemoveIfUnused(m_nTxdIndex);
}

// collision model +0x14; flag 0x80 of +0x12 = owns it (then also set on a damage atomic's
// related model, through slot 5)
// 0x4cebb0
void CBaseModelInfo::SetColModel(CColModel* col, bool owns) {
    m_pColModel = col;
    if (owns)
        m_nFlags |= 0x80;
    else
        m_nFlags &= 0xff7f;
    if (owns) {
        CTimeInfo* other = GetTimeInfo();
        if (other) {
            int otherModel = other->otherModel;
            if (otherModel != -1)
                gModelInfos[otherModel]->SetColModel(col, false);
        }
    }
}

// 0x4cec00 target: ??_GCColModel@@QAEPAXI@Z

// frees the col model if this model info owns it (flag 0x80)
// 0x4cec50
void CBaseModelInfo::DeleteCollision() {
    CColModel* c = m_pColModel;
    if (c && (m_nFlags & 0x80)) {
        c->~CColModel();
        CColModel::operator delete(c);
    }
    this->m_pColModel = 0;
}

// 2d effect i of the model: first the geometry's own (from the rw object), then the store's
// 0x4cec80
C2dEffect* CBaseModelInfo::Get2dEffect(int i) {
    int n = m_n2dfxCount;
    RpGeometry* geo = 0;
    RpAtomic* atomic;
    // the two arms repeat the count update: the compiler tail-merges them (block order matches only so)
    if (GetRwModelType() == 1 && m_pRwObject) {
        geo = ((RpAtomic*)m_pRwObject)->geometry;
        n -= *RWPLUGINOFFSET(C2dEffectStore*, geo, gC2dEffectPluginOffset)
                 ? (*RWPLUGINOFFSET(C2dEffectStore*, geo, gC2dEffectPluginOffset))->count
                 : 0;
    } else if (GetRwModelType() == 2 && m_pRwObject && (atomic = GetFirstAtomic_7616f0((RpClump*)m_pRwObject)) != 0) {
        geo = atomic->geometry;
        n -= *RWPLUGINOFFSET(C2dEffectStore*, geo, gC2dEffectPluginOffset)
                 ? (*RWPLUGINOFFSET(C2dEffectStore*, geo, gC2dEffectPluginOffset))->count
                 : 0;
    }
    if (i >= n)
        return &(*RWPLUGINOFFSET(C2dEffectStore*, geo, gC2dEffectPluginOffset))->items[i - n];
    // the store in a local: the base register first in the final lea (matches)
    C2dEffectStore* store = Get2dEffectStore();
    return &store->items[m_n2dEffectIndex + i];
}

// 2d effects are kept in one store (0xbc3a20: count, then 0x40-byte effects); a model refers to its
// first one (+0xe) and counts them (+0xd)
// 0x4ced30
void CBaseModelInfo::Add2dEffect(C2dEffect* fx) {
    if (m_n2dEffectIndex < 0) {
        m_n2dEffectIndex = (short)(fx - Get2dEffectStore()->items);
        m_n2dfxCount = 1;
        return;
    }
    m_n2dfxCount++;
}

// releases the rw object (slot 8) and the owned col model; back to the unset state
// 0x4ced70
void CBaseModelInfo::Shutdown() {
    DeleteRwObject();
    DeleteCollision();
    m_nFlags |= 0x80;
    m_n2dEffectIndex = -1;
    m_n2dfxCount = 0;
    m_nObjectInfoIndex = -1;
    m_nTxdIndex = -1;
}

#include "HandObject.h"
#include "AnimBlendAggregate.h"
#include "BaseModelInfo.h"
#include "Ped.h"
#include "RpAtomic.h"
#include "RpHAnimHierarchy.h"
#include "rw_api.h"
#include "RwHelpers.h"
#include "TxdPool.h"

// 0x5b5b20
void CHandObject::ProcessControl() {
    RwObject* clump = m_ped->m_rwObject;
    RpHAnimHierarchy* hierarchy = (RpHAnimHierarchy*)GetAnimHierarchyFromSkinClump(clump);
    RwMatrix* boneMatrix = &RpHAnimHierarchyGetMatrixArray(hierarchy)[m_boneIndex];
    {
        CMatrix hand(boneMatrix, false);
        *(CMatrix*)m_matrix = hand;
    }
    m_flags |= 0x20;
    UpdateSectorEntries();
}

// 0x5b5bb0
void CHandObject::PreRender() {
    RwObject* clump = m_ped->m_rwObject;
    RpHAnimHierarchy* hierarchy = (RpHAnimHierarchy*)GetAnimHierarchyFromSkinClump(clump);
    m_ped->UpdateRpHAnim();
    m_ped->m_flags |= 0x800000;
    RwMatrix* boneMatrix = &RpHAnimHierarchyGetMatrixArray(hierarchy)[m_boneIndex];
    {
        CMatrix hand(boneMatrix, false);
        *(CMatrix*)m_matrix = hand;
    }

    int index = m_boneIndex + 1;
    ++boneMatrix;
    if (m_firstFrame) {
        m_firstFrame = false;
    } else {
        int depth = 0;
        do {
            RwV3d zeroScale = {0.0f, 0.0f, 0.0f};
            boneMatrix->at = zeroScale;
            boneMatrix->up = zeroScale;
            boneMatrix->right = zeroScale;
            if (hierarchy->pNodeInfo[index].flags & 2)
                ++depth;
            else if (hierarchy->pNodeInfo[index].flags & 1)
                --depth;
            ++index;
            ++boneMatrix;
        } while (depth >= 0);
    }
    m_fContactSurfaceBrightness = m_ped->m_fContactSurfaceBrightness;
    if (m_rwObject) {
        RwMatrix* frameMatrix = &m_rwObject->parent->modelling;
        if (m_matrix)
            m_matrix->UpdateRwMatrix(frameMatrix);
        else
            m_placement.UpdateRwMatrix(frameMatrix);
    }
    UpdateRwFrame();
    UpdateRpHAnim();
}

// 0x5b5d30
void CHandObject::Render() {
    RpAtomic* atomic = (RpAtomic*)GetFirstAtomic(m_rwObject);
    RpGeometry* geometry = atomic->geometry;
    RpMaterialSetTexture(geometry->matList.materials[0], (RwTexture*)m_texture);
    CObject::Render();
}

// 0x5b5d60
CHandObject::CHandObject(int model, CPed* ped, bool left) {
    RwObject* pedClump = ped->m_rwObject;
    RpHAnimHierarchy* hierarchy = (RpHAnimHierarchy*)GetAnimHierarchyFromSkinClump(pedClump);
    m_ped = ped;
    ped->UpdateRpHAnim();
    // if/else, not a ternary: the original pushes the bone ID in each arm and shares the call
    if (left)
        m_boneIndex = RpHAnimIDGetIndex(hierarchy, 0x21);
    else
        m_boneIndex = RpHAnimIDGetIndex(hierarchy, 0x17);
    CEntity::SetModelIndex(model);
    RwObject* clump = m_rwObject;
    InitClumpAnimData(clump);

    CBaseModelInfo* pedModel = gModelInfos[ped->m_modelIndex];
    int slot = pedModel->m_nTxdIndex;
    CTxdPool* pool = gTxdPool;
    void** entry = pool->flags[slot].free ? 0 : (void**)&pool->objects[slot];
    unsigned key = pedModel->m_nKey;
    void* dictionary = *entry;
    m_texture = FindTextureByKey(dictionary, key);
    if (!m_texture)
        m_texture = GetFirstTexture(dictionary);

    m_typeStatus = (m_typeStatus & 7) | 0x10;
    m_flags = (m_flags & ~1u) | 0x10000400;
    m_objectType = 5;
    CObject::SetIsStatic(0);
    gModelInfos[model]->m_nAlpha = 0xff;
    m_firstFrame = true;
}

// 0x5b5ea0 target: ??_GCHandObject@@UAEPAXI@Z

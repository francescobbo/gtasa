#include "Object.h"
#include "Ped.h"
#include "BaseModelInfo.h"
#include "TxdPool.h"
#include "HandObject.h"
#include "RpAtomic.h"
#include "rw_api.h"
#include "RpHAnimHierarchy.h"

void* GetAnimHierarchyFromSkinClump(void* clump);                 // 0x761890
void InitClumpAnimData(RwObject* clump);                              // 0x4e0da0
void* FindTextureByKey(void* dictionary, unsigned key);           // 0x761cc0
void* GetFirstTexture(void* dictionary);                          // 0x7617b0
void* GetFirstAtomic(void* clump);                                // 0x761690

// 0x5b5b20
void CHandObject::ProcessControl() {
    RpHAnimHierarchy* hierarchy = (RpHAnimHierarchy*)GetAnimHierarchyFromSkinClump(m_ped->m_rwObject);
    RwMatrix* matrices = RpHAnimHierarchyGetMatrixArray(hierarchy);
    CMatrix hand(matrices + m_boneIndex, false);
    m_matrix->CMatrix::operator=(hand);
    hand.~CMatrix();
    m_flags |= 0x20;
    UpdateSectorEntries();
}

// 0x5b5bb0
void CHandObject::PreRender() {
    RpHAnimHierarchy* hierarchy = (RpHAnimHierarchy*)GetAnimHierarchyFromSkinClump(m_ped->m_rwObject);
    m_ped->UpdateRpHAnim();
    m_ped->m_flags |= 0x800000;
    RwMatrix* matrices = RpHAnimHierarchyGetMatrixArray(hierarchy);
    RwMatrix* boneMatrix = matrices + m_boneIndex;
    CMatrix hand(boneMatrix, false);
    m_matrix->CMatrix::operator=(hand);
    hand.~CMatrix();

    if (m_firstFrame) {
        m_firstFrame = false;
    } else {
        RpHAnimNodeInfo* nodeInfo = hierarchy->pNodeInfo;
        int depth = 0;
        int index = m_boneIndex;
        do {
            ++index;
            ++boneMatrix;
            // the rows right, up, at (the flags words between them are not touched)
            RwV3d* axes[3] = {&boneMatrix->right, &boneMatrix->up, &boneMatrix->at};
            for (int row = 0; row < 3; ++row) {
                axes[row]->x = 0.0f;
                axes[row]->y = 0.0f;
                axes[row]->z = 0.0f;
            }
            unsigned flags = nodeInfo[index].flags;
            if (flags & 2)
                ++depth;
            else if (flags & 1)
                --depth;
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
CHandObject::CHandObject(int model, CPed* ped, char left) {
    RpHAnimHierarchy* hierarchy = (RpHAnimHierarchy*)GetAnimHierarchyFromSkinClump(ped->m_rwObject);
    m_ped = ped;
    ped->UpdateRpHAnim();
    m_boneIndex = RpHAnimIDGetIndex(hierarchy,left ? 0x21 : 0x17);
    CEntity::SetModelIndex(model);
    InitClumpAnimData(m_rwObject);

    CBaseModelInfo* pedModel = gModelInfos[ped->m_modelIndex];
    int slot = pedModel->m_nTxdIndex;
    CTxdPool* pool = gTxdPool;
    void** entry = pool->flags[slot].free ? 0 : (void**)&pool->objects[slot];
    void* dictionary = *entry;
    m_texture = FindTextureByKey(dictionary, pedModel->m_nKey);
    if (!m_texture)
        m_texture = GetFirstTexture(dictionary);

    m_flags = (m_flags & ~1u) | 0x10000400;
    m_typeStatus = (m_typeStatus & 7) | 0x10;
    m_objectType = 5;
    CObject::SetIsStatic(0);
    gModelInfos[model]->m_nAlpha = 0xff;
    m_firstFrame = true;
}

// 0x5b5ea0 target: ??_GCHandObject@@UAEPAXI@Z

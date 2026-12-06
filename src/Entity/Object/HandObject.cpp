#include "Object.h"
#include "Ped.h"
#include "BaseModelInfo.h"
#include "TxdPool.h"
#include "HandObject.h"
#include "RpAtomic.h"
#include "rw_api.h"

void* GetAnimHierarchyFromSkinClump(void* clump);                 // 0x761890
void InitClumpAnimData(RwObject* clump);                              // 0x4e0da0
void* FindTextureByKey(void* dictionary, unsigned key);           // 0x761cc0
void* GetFirstTexture(void* dictionary);                          // 0x7617b0
void* GetFirstAtomic(void* clump);                                // 0x761690

// 0x5b5b20
void CHandObject::ProcessControl() {
    RpHAnimHierarchy* hierarchy = (RpHAnimHierarchy*)GetAnimHierarchyFromSkinClump(m_ped->m_rwObject);
    float* matrices = (float*)RpHAnimHierarchyGetMatrixArray(hierarchy);
    CMatrix hand((RwMatrix*)(matrices + m_boneIndex * 16), false);
    m_matrix->Func_5b1e10(&hand);
    hand.~CMatrix();
    m_flags |= 0x20;
    UpdateSectorEntries();
}

// 0x5b5bb0
void CHandObject::PreRender() {
    RpHAnimHierarchy* hierarchy = (RpHAnimHierarchy*)GetAnimHierarchyFromSkinClump(m_ped->m_rwObject);
    m_ped->UpdateRpHAnim();
    m_ped->m_flags |= 0x800000;
    float* matrices = (float*)RpHAnimHierarchyGetMatrixArray(hierarchy);
    float* boneMatrix = matrices + m_boneIndex * 16;
    CMatrix hand((RwMatrix*)boneMatrix, false);
    m_matrix->Func_5b1e10(&hand);
    hand.~CMatrix();

    if (m_firstFrame) {
        m_firstFrame = false;
    } else {
        char* nodeInfo = *(char**)((char*)hierarchy + 0x10);
        int depth = 0;
        int index = m_boneIndex;
        do {
            ++index;
            boneMatrix += 16;
            for (int row = 0; row < 3; ++row) {
                boneMatrix[row * 4] = 0.0f;
                boneMatrix[row * 4 + 1] = 0.0f;
                boneMatrix[row * 4 + 2] = 0.0f;
            }
            unsigned flags = *(unsigned*)(nodeInfo + index * 0x10 + 8);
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
    ((char*)gModelInfos[model])[0xc] = (char)0xff;
    m_firstFrame = true;
}

// 0x5b5ea0 target: ??_GCHandObject@@UAEPAXI@Z

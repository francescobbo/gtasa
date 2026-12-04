#include "Object.h"
#include "Ped.h"

class CHandObject : public CObject { // vtable 0x8b1d5c
public:
    CHandObject(int model, CPed* ped, char left);
    ~CHandObject() {}
    void ProcessControl();
    void PreRender();
    void Render();

    CPed* m_ped;       // +0x17c
    int m_boneIndex;   // +0x180 index in the ped's HAnim matrix array
    void* m_texture;   // +0x184 ped texture used by the hand material
    bool m_firstFrame; // +0x188 skip hiding the ped's own hand on the first pre-render
};
typedef char CHandObject_size_check[sizeof(CHandObject) == 0x18c || sizeof(void*) != 4 ? 1 : -1];

void* GetAnimHierarchyFromSkinClump(void* clump);                 // 0x761890
float* RpHAnimHierarchyGetMatrixArray(void* hierarchy);           // 0x7f9920
int RpHAnimIDGetIndex(void* hierarchy, int id);                   // 0x7f99a0
void InitClumpAnimData(void* clump);                              // 0x4e0da0
void* FindTextureByKey(void* dictionary, unsigned key);           // 0x761cc0
void* GetFirstTexture(void* dictionary);                          // 0x7617b0
void* GetFirstAtomic(void* clump);                                // 0x761690
void* RpMaterialSetTexture_7823b0(void* material, void* texture); // 0x7823b0
extern char* gModelInfos[];                                       // 0xb12818

struct CHandTexturePool_5b5 {
    char* entries;        // +0x0 texture dictionaries, stride 0xc
    unsigned char* flags; // +0x4
};
extern CHandTexturePool_5b5* gTxdPool; // 0xd14018

// 0x5b5b20
void CHandObject::ProcessControl() {
    void* hierarchy = GetAnimHierarchyFromSkinClump(m_ped->m_rwObject);
    float* matrices = RpHAnimHierarchyGetMatrixArray(hierarchy);
    CMatrix hand(matrices + m_boneIndex * 16, false);
    m_matrix->Func_5b1e10(&hand);
    hand.Func_5b1130();
    m_flags |= 0x20;
    UpdateSectorEntries();
}

// 0x5b5bb0
void CHandObject::PreRender() {
    char* hierarchy = (char*)GetAnimHierarchyFromSkinClump(m_ped->m_rwObject);
    m_ped->UpdateRpHAnim();
    m_ped->m_flags |= 0x800000;
    float* matrices = RpHAnimHierarchyGetMatrixArray(hierarchy);
    float* boneMatrix = matrices + m_boneIndex * 16;
    CMatrix hand(boneMatrix, false);
    m_matrix->Func_5b1e10(&hand);
    hand.Func_5b1130();

    if (m_firstFrame) {
        m_firstFrame = false;
    } else {
        char* nodeInfo = *(char**)(hierarchy + 0x10);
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
        float* frameMatrix = (float*)(*(char**)((char*)m_rwObject + 4) + 0x10);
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
    char* atomic = (char*)GetFirstAtomic(m_rwObject);
    char* geometry = *(char**)(atomic + 0x18);
    RpMaterialSetTexture_7823b0(**(void***)(geometry + 0x20), m_texture);
    CObject::Render();
}

// 0x5b5d60
CHandObject::CHandObject(int model, CPed* ped, char left) {
    void* hierarchy = GetAnimHierarchyFromSkinClump(ped->m_rwObject);
    m_ped = ped;
    ped->UpdateRpHAnim();
    m_boneIndex = RpHAnimIDGetIndex(hierarchy, left ? 0x21 : 0x17);
    CEntity::SetModelIndex(model);
    InitClumpAnimData(m_rwObject);

    char* pedModel = gModelInfos[ped->m_modelIndex];
    int slot = *(short*)(pedModel + 0xa);
    CHandTexturePool_5b5* pool = gTxdPool;
    void** entry = pool->flags[slot] & 0x80 ? 0 : (void**)(pool->entries + 0xc * slot);
    void* dictionary = *entry;
    m_texture = FindTextureByKey(dictionary, *(unsigned*)(pedModel + 4));
    if (!m_texture)
        m_texture = GetFirstTexture(dictionary);

    m_flags = (m_flags & ~1u) | 0x10000400;
    m_typeStatus = (m_typeStatus & 7) | 0x10;
    m_objectType = 5;
    CObject::SetIsStatic(0);
    gModelInfos[model][0xc] = (char)0xff;
    m_firstFrame = true;
}

// 0x5b5ea0 target: ??_GCHandObject@@UAEPAXI@Z

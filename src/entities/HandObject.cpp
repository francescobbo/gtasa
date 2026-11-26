#include "Placeable.h"

class CHandObject : public CObject { // vtable 0x8b1d5c
public:
    CHandObject(int model, CPed* ped, char left);
    ~CHandObject() {}
    void Vfunc10();
    void Vfunc17();
    void Vfunc18();

    CPed* m_ped;        // +0x17c
    int m_boneIndex;    // +0x180 index in the ped's HAnim matrix array
    void* m_texture;    // +0x184 ped texture used by the hand material
    bool m_firstFrame;  // +0x188 skip hiding the ped's own hand on the first pre-render
};
typedef char CHandObject_size_check[sizeof(CHandObject) == 0x18c ? 1 : -1];

void* GetHandPedHierarchy_5b5(void* clump); // 0x761890
float* GetHandPedBoneMatrices_5b5(void* hierarchy); // 0x7f9920
int GetHandPedBoneIndex_5b5(void* hierarchy, int id); // 0x7f99a0
void InitHandClumpAnim_5b5(void* clump); // 0x4e0da0
void* FindHandPedTexture_5b5(void* dictionary, unsigned key); // 0x761cc0
void* GetFirstHandPedTexture_5b5(void* dictionary); // 0x7617b0
void* GetFirstHandAtomic_5b5(void* clump); // 0x761690
void* SetHandMaterialTexture_5b5(void* material, void* texture); // 0x7823b0
extern char* gHandModelInfos_5b5[]; // 0xb12818

struct CHandTexturePool_5b5 {
    char* entries;       // +0x0 texture dictionaries, stride 0xc
    unsigned char* flags; // +0x4
};
extern CHandTexturePool_5b5* gHandTexturePool_5b5; // 0xd14018

// 0x5b5b20
void CHandObject::Vfunc10() {
    void* hierarchy = GetHandPedHierarchy_5b5(m_ped->m_rwObject);
    float* matrices = GetHandPedBoneMatrices_5b5(hierarchy);
    CMatrix hand(matrices + m_boneIndex * 16, false);
    m_matrix->Func_5b1e10(&hand);
    hand.Func_5b1130();
    m_flags |= 0x20;
    Func_553530();
}

// 0x5b5bb0
void CHandObject::Vfunc17() {
    char* hierarchy = (char*)GetHandPedHierarchy_5b5(m_ped->m_rwObject);
    m_ped->UpdateRpHAnim();
    m_ped->m_flags |= 0x800000;
    float* matrices = GetHandPedBoneMatrices_5b5(hierarchy);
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
    field_12c = m_ped->field_12c;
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
void CHandObject::Vfunc18() {
    char* atomic = (char*)GetFirstHandAtomic_5b5(m_rwObject);
    char* geometry = *(char**)(atomic + 0x18);
    SetHandMaterialTexture_5b5(**(void***)(geometry + 0x20), m_texture);
    CObject::Vfunc18();
}

// 0x5b5d60
CHandObject::CHandObject(int model, CPed* ped, char left) {
    void* hierarchy = GetHandPedHierarchy_5b5(ped->m_rwObject);
    m_ped = ped;
    ped->UpdateRpHAnim();
    m_boneIndex = GetHandPedBoneIndex_5b5(hierarchy, left ? 0x21 : 0x17);
    CEntity::SetModelIndex(model);
    InitHandClumpAnim_5b5(m_rwObject);

    char* pedModel = gHandModelInfos_5b5[ped->m_modelIndex];
    int slot = *(short*)(pedModel + 0xa);
    CHandTexturePool_5b5* pool = gHandTexturePool_5b5;
    void** entry = pool->flags[slot] & 0x80 ? 0 : (void**)(pool->entries + 0xc * slot);
    void* dictionary = *entry;
    m_texture = FindHandPedTexture_5b5(dictionary, *(unsigned*)(pedModel + 4));
    if (!m_texture)
        m_texture = GetFirstHandPedTexture_5b5(dictionary);

    m_flags = (m_flags & ~1u) | 0x10000400;
    m_typeStatus = (m_typeStatus & 7) | 0x10;
    m_objectType = 5;
    CObject::Vfunc4(0);
    gHandModelInfos_5b5[model][0xc] = (char)0xff;
    m_firstFrame = true;
}

// 0x5b5ea0 target: ??_GCHandObject@@UAEPAXI@Z

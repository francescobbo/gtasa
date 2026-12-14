#pragma once
#include "Vector.h"
#include "List_4b0300.h"

class CPed;
class CEntity;
struct CIKBone;
class CAnimBlendFrameData; // AnimBlendClumpData.h

// An IK chain (the 0x58 entries of the manager at 0xca21e0); gta-reversed IKChain_c (name from gta-reversed,
// field offsets match every read in Ragdoll/IkMgr.cpp).
class IKChain_c {
public:
    IKChain_c(); // 0x6355d0 (empty here: the list link's constructor is inline); the implicit destructor is 0x6355e0 (the list link's, 0x4b02d0)
    __declspec(noinline) void Func_636250(float t);                 // 0x636250 Update (not inlined into 0x636460)
    void Func_6355f0();                                              // 0x6355f0 Exit: frees the bones (back to the bone pool)
    void Func_635990(float f);                                       // 0x635990 SetBlend
    void SetOffsetBoneTag(int a0);                                        // 0x6359a0 sets the target bone (m_OffsetBone) (gta-reversed, by behaviour)
    void Func_6359b0(int a0, int a1, int a2);                        // 0x6359b0 sets the three target position dwords (m_offsetPos; the original stores the bits; no callers)
    void UpdateEntity(CEntity* entity);                                    // 0x635b80 the target entity (gta-reversed, by behaviour)
    void UpdateOffset(int boneId, CVector offset);                    // 0x635ba0 the target's bone and offset (gta-reversed, by behaviour)
    void UpdateTarget(char c);                                        // 0x635bc0 (gta-reversed, by behaviour)
    bool Func_635c90(float range, float* out);                       // 0x635c90 IsAtTarget
    void Func_635630();                                              // 0x635630 MoveBonesToTarget
    CIKBone* GetBoneNodeFromTag(int boneId);                                // 0x6359e0 the chain's bone of that id (0: none) (gta-reversed, by behaviour)
    float GetBoneWeight(int boneId);                                   // 0x6363c0 the weight of the bone of that id
    void GetLimits(int boneId, int a, float* p1, float* p2);       // 0x636320 the bone's channel a (CIKBone::Func_6348b0) (gta-reversed, by behaviour)
    void SetLimits(int boneId, int a, float v1, float v2);         // 0x636370 sets the bone's channel a (CIKBone::Func_634910) (gta-reversed, by behaviour)
    void SetBoneSpeed(int boneId, float weight);                      // 0x636410 sets the bone's weight (CIKBone::Func_634980) (gta-reversed, by behaviour)
    bool Func_635bd0();                                              // 0x635bd0 the effector points at the target and the blend is near 1 (called from 0x6360e0)
    void Func_635a20(int boneId, CVector v, int endId, CAnimBlendFrameData* skin);  // 0x635a20 SetupBones: boneId up to endId
    void Func_6362c0(int boneId, bool x, bool y, bool z, int which); // 0x6362c0 ClampLimits
    bool Func_636130(const char* name, int a2, CPed* a3, int a4, CVector v1, int a6, CEntity* a7, int a8, CVector v2, float f,
                     int a10); // 0x636130 Init

    CFxListItem m_ListItem; // +0x0 the list link (the manager's two lists chain the entries through it; gta-reversed ListItem_c); name: Android IKChain_c's base ListItem_c (a member here)
    CPed* m_Ped;      // +0x8
    int m_BonesCount; // +0xc
    CIKBone** m_Bones; // +0x10 (0x98 bone entries)
    struct RwMatrix* m_PivotBoneMatrix;   // +0x14 the pivot bone's matrix (m_PivotBoneMatrix in gta-reversed): the hierarchy's matrix array at the bone's index
    float m_Blend;    // +0x18
    short m_EffectorBone; // +0x1c (gta-reversed m_EffectorBone; by use in Func_636130: a4 is the effector bone)
    char pad_1e[2];       // +0x1e
    CVector m_EffectorPos; // +0x20 (gta-reversed m_EffectorPos; by use in Func_636130: v1 is the effector position)
    short m_PivotBone; // +0x2c
    char pad_2e[2];
    CEntity* m_Target; // +0x30
    int m_OffsetBone;  // +0x34 target bone (Func_636130 stores its a8; 0x6359a0 stores its argument) (gta-reversed, by use)
    CVector m_offsetPos; // +0x38 target position x, y, z (Func_636130 stores its CVector v2 here; 0x6359b0, 0x635ba0); name: Android IKChain_c::m_offsetPos
    float m_Speed; // +0x44
    CVector m_OffsetPosWS; // +0x48 (gta-reversed m_OffsetPosWS, world-space target; by use in Func_635630 and Func_635c90)
    char m_UpdateFlag; // +0x54
    char m_slotId; // +0x55 (the pass index of the chain: Func_636460 compares it with its pass, n[0x55]; set by Func_636130); name: Android IKChain_c::m_slotId
    char m_priority; // +0x56 (set by Func_636130 from its a10); name: Android IKChain_c::m_priority
    char pad_57;
};
typedef char IKChain_c_size_check[sizeof(IKChain_c) == 0x58 || sizeof(void*) != 4 ? 1 : -1];

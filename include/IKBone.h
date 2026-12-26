#pragma once
#include "Vector.h"
#include "List_4b0300.h"
#include "RwCamera.h" // RwMatrix
// The bones of the IK chains (Ragdoll/IKBone.cpp, Ragdoll/IkMgr.cpp): 128 bones of 0x98 bytes at
// 0xc9d5c8 with their free list at +0x4c00, handed out to the chains (IKChain_c) of the manager at 0xca21e0.
// Names from behaviour: IKChain_c owns them as m_Bones, and RenderWare's RtQuat / RwMatrix.

// RenderWare RtQuat (rtquat.h): imaginary part x, y, z and real part w
struct RtQuat {
    float x, y, z, w;
};
// RenderWare's RtQuatSlerpCache
struct RtQuatSlerpCache {
    RtQuat from, to;
    float omega;
    int nearlyZeroOm;
};
// the first seven dwords of the record the bone is read from (0x6353c0 copies them to CIKBone +0x10..+0x2b):
// a quaternion and a position
struct CIKBonePose {
    RtQuat quat;
    CVector pos;
};
// a row of the bone table at 0x945e60 (32 of 0x28 bytes): the joint limits (centre -/+ range)
struct CIKBoneRec {
    short id, parent;
    float c[3];
    float lo0, hi0, lo1, hi1, lo2, hi2;
};
typedef char CIKBoneRec_size_check[sizeof(CIKBoneRec) == 0x28 || sizeof(void*) != 4 ? 1 : -1];
extern CIKBoneRec g_945e60[32]; // 0x945e60 the bone table (defined in Ragdoll/IKBone.cpp)
// one bone of an IK chain (0x98 bytes)
struct CIKBone {
    CIKBone();
    ~CIKBone();
    CFxListItem field_0;                            // +0x0 (field_0.next: the next bone)
    int field_8;                                    // +0x8 the bone id
    RtQuat* field_c;                                // +0xc points at the quaternion (+0x10) or another one
    CIKBonePose pose;                               // +0x10 the quaternion (+0x10) and the position (+0x20)
    CIKBone* field_2c;                              // +0x2c the parent bone (0 for the first)
    CList field_30;                          // +0x30 the child bones
    RwMatrix matrix;                                // +0x3c right, up, at and the position +0x6c (the bone's origin); +0x78 is its last pad
    float field_7c;                                 // +0x7c (channel 0: out at Func_6348b0 p1 / p2)
    float field_80;                                 // +0x80 (channel 1)
    float field_84;                                 // +0x84 (channel 2)
    float field_88;                                 // +0x88 (channel 0)
    float field_8c;                                 // +0x8c (channel 1)
    float field_90;                                 // +0x90 (channel 2)
    float field_94;                                 // +0x94 the weight
    float Func_634970();                            // 0x634970 its weight (+0x94)
    void Func_6348b0(int a0, float* p1, float* p2); // 0x6348b0
    void Func_634910(int a0, float a1, float a2);   // 0x634910
    void Func_634980(float a0);                     // 0x634980
    __declspec(noinline) void Func_6350a0();        // 0x6350a0
    void Func_634890(CIKBone* child);               // 0x634890 child's parent = this, on this bone's child list
    void Func_634990(RwMatrix* parent);                // 0x634990 the matrix (+0x3c) from the quaternion (+0x10) and position (+0x20), then the children
    void Func_635130(bool x, bool y, bool z);       // 0x635130
    void Func_6351c0(bool x, bool y, bool z);       // 0x6351c0
    bool Func_6353c0(int id, const CIKBonePose* src);            // 0x6353c0
    void Func_634b20(float blend);                  // 0x634b20
    void Func_635420(float unused);                 // 0x635420 the angles clamped to the limits
};
typedef char CIKBone_size_check[sizeof(CIKBone) == 0x98 || sizeof(void*) != 4 ? 1 : -1];
// the bone pool gBonePool (0xc9d5c8): 0x80 bones at +0, the free list at +0x4c00
struct CIKBonePool {
    CIKBone bones[0x80];
    CList list; // +0x4c00
    CIKBonePool();     // 0x634f40
    ~CIKBonePool();    // 0x634fa0
    bool Init();                    // 0x635000 all bones on the free list (0x2e bytes of ids, all -1)
    void Reset();                    // 0x635040 clears the list, then puts the bones on it
    void Exit();                    // 0x635030 clears the list
    CIKBone* Func_635070();                // 0x635070 a bone from the free list
    void ReturnBoneNode(void* bone);          // 0x635080 back on the free list
};
extern CIKBonePool gBonePool; // 0xc9d5c8 (defined in Ragdoll/IKBone.cpp)

// declared for the units that call them (tools/declhome.py --move)
float Func_634b00(float a0, float a1); // 0x634b00
int Func_634d50(int id);                          // 0x634d50 the record of a bone id

// declared for the units that call them (tools/declhome.py --move)
void Func_634d80(RtQuat* src, CVector* out);      // 0x634d80
void Func_635230(CVector* angles, RtQuat* quat); // 0x635230

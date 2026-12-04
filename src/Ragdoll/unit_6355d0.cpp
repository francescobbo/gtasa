#include <windows.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "Ped.h"
#include "IKChain.h"
#include <new>
#include "List_4b0300.h"
#include "Referenced.h"
#include "PedIntelligence.h"
#include "tasks/TaskSimpleClasses.h"

// Unit 0x6355d0-0x636ad0 (split from unit_627771.cpp; start: high objmap boundary).
// an entry of the 32 x 0x58 array at 0xca21e0 (built by the vector ctor iterator)
struct CEntry_6355d0 {
    CEntry_6355d0();
    CPair_4b02c0 field_0; // +0x0
    char pad_c[0x58 - 0xc];
};
class CUnk_6355d0 { // placeholder: class unknown (row 0x6355d0)
public:
    void Func_6359a0(int a0);
    void Func_6359b0(int a0, int a1, int a2);
    char pad_0[0x34];
    int field_34; // +0x34
    int field_38; // +0x38
    int field_3c; // +0x3c
    int field_40; // +0x40
};

// 0x6355d0
CEntry_6355d0::CEntry_6355d0() {}
// 0x6355e0 target: ??1CEntry_6355d0@@QAE@XZ

class CPed;
// the IK chain manager at 0xca21e0 (secondary task slot 5 holds its task, see below)
struct CClass_ca21e0 {
    CClass_ca21e0();           // 0x635d20 (ctor: the chain array, then the two lists)
    ~CClass_ca21e0();          // 0x635d90 (members' dtors: the lists, then the chain array)
    CEntry_6355d0 entries[32]; // +0x0
    CList_4b0300 list_b00;     // +0xb00 chains in use
    CList_4b0300 list_b0c;     // +0xb0c free chains
    bool Func_635e00();
    void Func_635e30();                       // 0x635e30 frees every chain's bones, clears both lists
    void Func_635ea0();                       // 0x635ea0
    bool Func_635f30(CPed* ped);              // 0x635f30 the ped has an IK task (slot 5, sub 0)
    int Func_635f70(CPed* ped);               // 0x635f70 its +0x28 (0x656570)
    void Func_636460(float t);                // 0x636460
    bool Func_636590(CPed* ped, float range); // 0x636590 (ecx unused)
    bool Func_636670(CPed* ped);              // 0x636670
    void Func_636750(int a1, CPed* ped, int a3, int a4, int a5, CVector* pos, bool a7, float a8, int a9,
                     int a10, char force);            // 0x636750
    void Func_636020(CPed* ped, int t);               // 0x636020
    bool Func_636060(int chain, CPed* ped);           // 0x636060
    void Func_635fb0(CPed* ped, CVector* out);        // 0x635fb0
    bool Func_6360e0(CPed* ped, int chain);           // 0x6360e0
    void Func_6360a0(int chain, CPed* ped, int time); // 0x6360a0
    void Func_635ed0(void* chain);                    // 0x635ed0 frees the chain's bones, the chain back on the free list
    void* Func_6364f0(int a1, int a2, int a3, int a4, CVector v1, int a6, int a7, int a8, CVector v2, float f,
                      int a10); // 0x6364f0 a chain from the free list, set up by 0x636130
    void Func_636940(const char* name, int chain, CPed* ped, int a4, int a5, CVector* pos, float a7, int a8,
                     float range); // 0x636940
};
struct CIKTaskMgr_636 {
    char* GetTaskSecondary(int slot);       // 0x6ad9d0 secondary task
    void Func_6adda0(void* task, int slot); // 0x6adda0
};
struct CIKTask_636 {
    char* Func_655df0(int i);                                                                                     // 0x655df0
    void Func_655d70(void* t, int i);                                                                             // 0x655d70
    int Func_656570();                                                                                            // 0x656570
    void Func_6564b0(int a1, CPed* ped, int a3, int a4, int a5, CVector pos, bool a7, float a8, int a9, int a10); // 0x6564b0
    void Func_656830(const char* name, int a4, int a5, CVector pos, float a7, int a8);                            // 0x656830
};
// an IK chain (the 0x58 entries): +8 ped, +0xc bone count, +0x10 bones (0x98 entries at 0xc9d5c8),
// +0x14 the end bone's matrix, +0x18 blend, +0x2c bone id, +0x54
struct CIKBone_636 {
    void Func_634990(void* matrix);           // 0x634990
    void Func_634890(CIKBone_636* child);     // 0x634890
    bool Func_6353c0(int id, int* src);       // 0x6353c0
    void Func_634b20(float blend);            // 0x634b20
    void Func_635130(bool x, bool y, bool z); // 0x635130
    void Func_6351c0(bool x, bool y, bool z); // 0x6351c0
    float Func_634970();                      // 0x634970 its weight (+0x94)
    void Func_635420(float unused);           // 0x635420 the angles clamped to the limits
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x8];
    int field_8; // +0x8
    char pad_c[0x20];
    char* field_2c; // +0x2c
    char pad_30[0x6c - 0x30];
    CVector field_6c; // +0x6c the bone's origin (also read as first + 0x6c in this unit: distance to the target, end effector)
};
struct CBonePool_636 {
    void Func_635080(void* bone); // 0x635080
    CIKBone_636* Func_635070();   // 0x635070
}; // back on the free list, off it
extern char g_945e60[];                           // 0x945e60 bone records (0x28: +0 id, +2 parent id)
int Func_634d50(int id);                          // 0x634d50 the record of a bone id
extern int gPluginAnim;                           // 0xbd6f4c the skin plugin's offset in a clump
extern CBonePool_636 gBonePool;                   // 0xc9d5c8
void* GetAnimHierarchyFromSkinClump(void* clump); // 0x761890
int RpHAnimIDGetIndex(void* h, int id);           // 0x7f99a0
char* RpHAnimHierarchyGetMatrixArray(void* h);    // 0x7f9920
extern unsigned short gScanCode;                  // 0xc100c0
void ClearScanCodes();                            // 0x57c660
extern short g_bfcc78;                            // 0xbfcc78
extern CPlaceable gCamera;                        // 0xbfc448 (the camera's placeable part)
extern char g_ca21d4_636;                         // 0xca21d4
void* GetAssociation_636(void* clump, int id);    // 0x4e07c0
#include "Task.h"
struct CIKTask1c_636 {
    void* Ctor_655c20(); // 0x655c20 (0x1c task)
};
static inline void* NewTask_655c20(CIKTask1c_636* m) { return m->Ctor_655c20(); }
struct CIKTask5c_636 {
    void* Ctor_656210(int a1, int a3, int a4, int a5, CVector pos, bool a7, float a8, int a9, int a10); // 0x656210 (0x5c task)
};
CVector* RwV3dTransformVector(CVector* out, const CVector* in, const void* m); // 0x8225d0 (RenderWare)
CVector* RwV3dTransformPoint(CVector* out, const CVector* in, const void* m);  // 0x822570 (RenderWare)
float RwV3dLength(const CVector* v);                                           // 0x8222d0 (RenderWare)
float RwV3dNormalize(CVector* out, const CVector* in);                         // 0x8221c0 (RenderWare)
struct RtQuat_636 {
    float x, y, z, w;
};
RtQuat_636* RtQuatConvertFromMatrix(RtQuat_636* q, const void* m);                            // 0x81fdd0 (RenderWare)
void RtQuatTransformVectors_636(CVector* out, const CVector* in, int n, const RtQuat_636* q); // 0x8203c0 (RenderWare)
void* RwFrameRotate_81ffd0(void* q, const CVector* axis, float angle, int combine);           // 0x81ffd0 (RenderWare)
extern char g_946362_636;                                                                     // 0x946362 clamp to the joint limits
// one CCD pass: the target (+0x48) from the entity (+0x30; its bone +0x34 or matrix, offset +0x38) when +0x54,
// then each bone turned so the end effector (+0x20 in the first bone's frame) points at the target
// (by acos of the dot, scaled by +0x44 and the bone's weight; skipped when nearly aligned)
// 0x635630
void IKChain_c::Func_635630() {
    char* q = (char*)this;
    char* first = *(*(char***)&this->m_Bones);
    CVector* target = (CVector*)(q + 0x48);
    if (q[0x54]) {
        CEntity* ent = this->m_Target;
        if (!ent) {
            *target = (*(CVector*)&this->pad_34[4]);
        } else {
            void* m = ent->m_rwObject ? *(char**)((char*)ent->m_rwObject + 4) + 0x10 : 0;
            if ((*(int*)&this->pad_34[0]) != -1) {
                ((CPed*)ent)->GetBonePosition_600510(target, (*(int*)&this->pad_34[0]), false);
                if (m) {
                    CVector v;
                    RwV3dTransformVector(&v, (CVector*)(q + 0x38), m);
                    target->x += v.x;
                    target->y += v.y;
                    target->z += v.z;
                }
            } else if (m)
                RwV3dTransformPoint(target, (CVector*)(q + 0x38), m);
        }
    }
    for (int i = 0; i < this->m_BonesCount; i++) {
        CIKBone_636* b = ((*(CIKBone_636***)&this->m_Bones))[i];
        char* bb = (char*)b;
        CVector bpos = b->field_6c;
        CVector epos = *(CVector*)(first + 0x6c);
        CVector off;
        RwV3dTransformVector(&off, (CVector*)(q + 0x20), first + 0x3c);
        epos.x += off.x;
        epos.y += off.y;
        epos.z += off.z;
        CVector toEnd = {epos.x - bpos.x, epos.y - bpos.y, epos.z - bpos.z};
        if (!(RwV3dLength(&toEnd) > 9.999999747378752e-06f))
            continue;
        RwV3dNormalize(&toEnd, &toEnd);
        CVector toTarget = {target->x - bpos.x, target->y - bpos.y, target->z - bpos.z};
        if (!(RwV3dLength(&toTarget) > 9.999999747378752e-06f))
            continue;
        RwV3dNormalize(&toTarget, &toTarget);
        float d = toTarget.y * toEnd.y + toTarget.x * toEnd.x + toTarget.z * toEnd.z;
        if (!(d < 0.996999979019165))
            continue;
        float w = b->Func_634970();
        float ang = (float)((float)acos(d) * 57.2957763671875 * this->m_Speed * w);
        CVector axis;
        axis.x = toEnd.y * toTarget.z - toEnd.z * toTarget.y;
        axis.y = toEnd.z * toTarget.x - toEnd.x * toTarget.z;
        axis.z = toEnd.x * toTarget.y - toEnd.y * toTarget.x;
        char* parent = b->field_2c;
        RtQuat_636 pq, inv;
        RtQuatConvertFromMatrix(&pq, parent ? parent + 0x3c : this->field_14);
        float n = pq.x * pq.x + pq.y * pq.y + pq.z * pq.z + pq.w * pq.w;
        if (n > 0.0f) { // sic: inv stays uninitialised otherwise
            float r = 1.0f / n;
            inv.w = pq.w * r;
            r = -r;
            inv.x = pq.x * r;
            inv.y = pq.y * r;
            inv.z = pq.z * r;
        }
        CVector la;
        RtQuatTransformVectors_636(&la, &axis, 1, &inv);
        RwFrameRotate_81ffd0(bb + 0x10, &la, ang, 2);
        if (g_946362_636)
            b->Func_635420(this->m_Blend);
        parent = b->field_2c;
        b->Func_634990(parent ? parent + 0x3c : this->field_14);
    }
}

// puts the 32 entries (0x58 bytes) on the free list at +0xb0c
// 0x6359a0
void CUnk_6355d0::Func_6359a0(int a0) { field_34 = a0; }

// 0x6359b0
void CUnk_6355d0::Func_6359b0(int a0, int a1, int a2) {
    field_38 = a0;
    field_3c = a1;
    field_40 = a2;
}

// 0x635e00
bool CClass_ca21e0::Func_635e00() {
    char* self = (char*)this;
    for (int i = 0; i < 0x20; i++)
        ((CList_4b0300*)(self + 0xb0c))->AddToFront((CListNode_4b0300*)(self + i * 0x58));
    return true;
}

// The list's clear (0x4b03c0, {head, tail, count} = 0; no method on CList_4b0300 yet).
struct CListClear_6355d0 {
    void Func_4b03c0();
};

// 0x635e30
void CClass_ca21e0::Func_635e30() {
    char* self = (char*)this;
    for (char* c = (*(char**)&this->list_b00.head); c; c = *(char**)(c + 4)) {
        for (int i = 0; i < *(int*)(c + 0xc); i++)
            gBonePool.Func_635080((*(void***)(c + 0x10))[i]);
        operator delete[](*(void**)(c + 0x10));
        *(void**)(c + 0x10) = 0;
    }
    ((CListClear_6355d0*)(self + 0xb00))->Func_4b03c0();
    ((CListClear_6355d0*)(self + 0xb0c))->Func_4b03c0();
}

// 0x635ea0
void CClass_ca21e0::Func_635ea0() {
    Func_635e30();
    Func_635e00();
}

// 0x635990
void IKChain_c::Func_635990(float f) { this->m_Blend = f; }

// 0x635a20
void IKChain_c::Func_635a20(int boneId, CVector v, int endId, char* skin) {
    char* q = (char*)this;
    this->m_BonesCount = 0;
    void* h = GetAnimHierarchyFromSkinClump(*(void**)((*(char**)&this->m_Ped) + 0x18));
    int idx = RpHAnimIDGetIndex(h, endId);
    this->field_14 = RpHAnimHierarchyGetMatrixArray(h) + idx * 0x40;
    this->m_PivotBone = (short)endId;
    CIKBone_636* tmp[33];
    int id = boneId;
    while (id != endId) {
        CIKBone_636* b = gBonePool.Func_635070();
        int k = RpHAnimIDGetIndex(h, id);
        b->Func_6353c0(id, *(int**)(skin + k * 24 + 0x10));
        tmp[(this->m_BonesCount)++] = b;
        id = *(short*)(g_945e60 + Func_634d50(id) * 0x28 + 2);
    }
    CIKBone_636** bones = new CIKBone_636*[this->m_BonesCount];
    (*(CIKBone_636***)&this->m_Bones) = bones;
    int i;
    for (i = 0; i < this->m_BonesCount; i++)
        ((*(CIKBone_636***)&this->m_Bones))[i] = tmp[i];
    for (i = 0; i < this->m_BonesCount; i++) {
        CIKBone_636** bs = (*(CIKBone_636***)&this->m_Bones);
        int parent = *(short*)(g_945e60 + Func_634d50(bs[i]->field_8) * 0x28 + 2);
        if (parent > -1) {
            for (int j = 0; j < this->m_BonesCount; j++) {
                if (bs[j]->field_8 == parent) {
                    if (bs[j])
                        bs[j]->Func_634890(bs[i]);
                    break;
                }
            }
        }
    }
}

// 0x635bc0
void IKChain_c::Func_635bc0(char c) { ((char*)this)[0x54] = c; }

// 0x635c90
// distance from the first bone's origin (+0x6c..+0x74) to the target (+0x48); stored to *out when given.
// true when range >= distance and the blend (+0x18) is above 0.98
bool IKChain_c::Func_635c90(float range, float* out) {
    char* q = (char*)this;
    char* first = *(*(char***)&this->m_Bones);
    CVector d;
    d.x = (*(float*)&this->pad_48[0]) - *(float*)(first + 0x6c);
    d.y = (*(float*)&this->pad_48[4]) - *(float*)(first + 0x70);
    d.z = (*(float*)&this->pad_48[8]) - *(float*)(first + 0x74);
    float dist = RwV3dLength(&d);
    if (out)
        *out = dist;
    if (range >= dist && this->m_Blend > 0.9800000190734863)
        return true;
    return false;
}

// 0x635d20
CClass_ca21e0::CClass_ca21e0() {}

// 0x635d90
CClass_ca21e0::~CClass_ca21e0() {}

// 0x6355f0
void IKChain_c::Func_6355f0() {
    char* c = (char*)this;
    for (int i = 0; i < this->m_BonesCount; i++)
        gBonePool.Func_635080((this->m_Bones)[i]);
    operator delete[]((*(void**)&this->m_Bones));
    (*(void**)&this->m_Bones) = 0;
}

// 0x635ed0
void CClass_ca21e0::Func_635ed0(void* chain) {
    char* c = (char*)chain;
    for (int i = 0; i < *(int*)(c + 0xc); i++)
        gBonePool.Func_635080((*(void***)(c + 0x10))[i]);
    operator delete[](*(void**)(c + 0x10));
    *(void**)(c + 0x10) = 0;
    ((CList_4b0300*)((char*)this + 0xb00))->Remove((CListNode_4b0300*)chain);
    ((CList_4b0300*)((char*)this + 0xb0c))->AddToFront((CListNode_4b0300*)chain);
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_945e58; // 0x945e58
// 0x635f30
bool CClass_ca21e0::Func_635f30(CPed* ped) {
    CIKTask_636* t = (CIKTask_636*)((CIKTaskMgr_636*)((char*)ped->m_intelligence + 4))->GetTaskSecondary(5);
    if (!t)
        return false;
    return t->Func_655df0(0) != 0;
}

// 0x635f70
int CClass_ca21e0::Func_635f70(CPed* ped) {
    CIKTask_636* t = (CIKTask_636*)((CIKTaskMgr_636*)((char*)ped->m_intelligence + 4))->GetTaskSecondary(5);
    if (t) {
        CIKTask_636* s = (CIKTask_636*)t->Func_655df0(0);
        if (s)
            return s->Func_656570();
    }
    return 0;
}

// End the primary IK chain over the specified blend-out duration.
// 0x636020
void CClass_ca21e0::Func_636020(CPed* ped, int t) {
    CIKTaskMgr_636* tasks = (CIKTaskMgr_636*)&((CUnk_61bb76*)ped->m_intelligence)->field_4;
    CIKTask_636* manager = (CIKTask_636*)tasks->GetTaskSecondary(5);
    CTaskSimpleIKChain* chain = (CTaskSimpleIKChain*)manager->Func_655df0(0);
    if (chain)
        chain->StartBlendOut(t);
}

// the ped's IK task (secondary slot 5) has chain `chain` (its sub task chain + 1)
// 0x636060
bool CClass_ca21e0::Func_636060(int chain, CPed* ped) {
    CIKTask_636* t = (CIKTask_636*)((CIKTaskMgr_636*)((*(char**)&ped->m_intelligence) + 4))->GetTaskSecondary(5);
    if (!t)
        return false;
    return t->Func_655df0(chain + 1) != 0;
}

// a chain for the ped (skinned, flag 0x20000000) from bone a4 to v1-.. (0x635a20); false when the
// bone's offset is zero
// 0x636130
bool IKChain_c::Func_636130(int a1, int a2, int a3, int a4, CVector v1, int a6, int a7, int a8, CVector v2,
                            float f, int a10) {
    char* q = (char*)this;
    CPed* ped = (CPed*)a3;
    this->m_Ped = ped;
    void* clump = ped->m_rwObject;
    char* skin = *(char**)(*(char**)(gPluginAnim + (char*)clump) + 0x10);
    if ((*skin & 0x20) || !(*skin & 0x80) || !(ped->field_474 & 0x20000000))
        return false;
    void* h = GetAnimHierarchyFromSkinClump(clump);
    int k = RpHAnimIDGetIndex(h, a4);
    float* off = (float*)(*(char**)(skin + k * 24 + 0x10) + 0x10);
    if (off[0] == 0.0f && off[1] == 0.0f && off[2] == 0.0f)
        return false;
    ((*(CReferenced**)&this->m_Ped))->AddReference((CReferenced**)(q + 8));
    (*(int*)&this->m_Bones) = 0;
    Func_635a20(a4, v1, a6, skin);
    this->m_Blend = 0.0f;
    (*(short*)&this->pad_1c[0]) = (short)a4;
    (*(CVector*)&this->pad_1c[4]) = v1;
    (*(int*)&this->m_Target) = a7;
    if (a7)
        ((CReferenced*)a7)->AddReference((CReferenced**)(q + 0x30));
    (*(int*)&this->pad_34[0]) = a8;
    (*(CVector*)&this->pad_34[4]) = v2;
    this->m_Speed = f;
    q[0x54] = 1;
    q[0x55] = (char)a2;
    q[0x56] = (char)a10;
    return true;
}

// the end bone's matrix from the ped's hierarchy, then the chain solved (0x635630) and blended
// 0x636250
void IKChain_c::Func_636250(float t) {
    char* q = (char*)this;
    void* h = GetAnimHierarchyFromSkinClump(*(void**)((*(char**)&this->m_Ped) + 0x18));
    int idx = RpHAnimIDGetIndex(h, this->m_PivotBone);
    this->field_14 = RpHAnimHierarchyGetMatrixArray(h) + idx * 0x40;
    ((*(CIKBone_636***)&this->m_Bones))[this->m_BonesCount - 1]->Func_634990(this->field_14);
    Func_635630();
    for (int i = 0; i < this->m_BonesCount; i++)
        ((*(CIKBone_636***)&this->m_Bones))[i]->Func_634b20(this->m_Blend);
}

// the bone of that id (sic: none: called on 0) gets its limits set (0x6351c0) or freed (0x635130)
// 0x6362c0
void IKChain_c::Func_6362c0(int boneId, bool x, bool y, bool z, int which) {
    char* q = (char*)this;
    CIKBone_636* b = 0;
    for (int i = 0; i < this->m_BonesCount; i++) {
        if ((((*(CIKBone_636***)&this->m_Bones))[i])->field_8 == boneId) {
            b = ((*(CIKBone_636***)&this->m_Bones))[i];
            break;
        }
    }
    if (which)
        b->Func_6351c0(x, y, z);
    else
        b->Func_635130(x, y, z);
}

// four passes over the chains at +0xb00 by their +0x55 pass byte: each entity's anim updated once
// (scan code), then the chain
// 0x636460
void CClass_ca21e0::Func_636460(float t) {
    char* self = (char*)this;
    for (int pass = 0; pass < 4; pass++) {
        unsigned short code;
        if (gScanCode < 0xffff) {
            code = gScanCode + 1;
        } else {
            ClearScanCodes();
            code = 1;
        }
        gScanCode = code;
        for (char* n = (*(char**)&this->list_b00.head); n; n = *(char**)(n + 4)) {
            if (pass != (unsigned char)n[0x55])
                continue;
            CEntity* e = *(CEntity**)(n + 8);
            if (e && e->m_ScanCode != code) {
                e->UpdateRpHAnim();
                *(unsigned short*)(*(char**)(n + 8) + 0x2c) = gScanCode;
            }
            ((IKChain_c*)n)->Func_636250(t);
            code = gScanCode;
        }
    }
}

// 0x6364f0
void* CClass_ca21e0::Func_6364f0(int a1, int a2, int a3, int a4, CVector v1, int a6, int a7, int a8, CVector v2,
                                 float f, int a10) {
    CListNode_4b0300* c = ((CList_4b0300*)((char*)this + 0xb0c))->RemoveHead();
    if (!c)
        return 0;
    if (((IKChain_c*)c)->Func_636130(a1, a2, a3, a4, v1, a6, a7, a8, v2, f, a10)) {
        ((CList_4b0300*)((char*)this + 0xb00))->AddToFront(c);
        return c;
    }
    ((CList_4b0300*)((char*)this + 0xb0c))->AddToFront(c);
    return 0;
}

// whether the ped (alive, with a frame, visible) is within range of the camera (always in mode 7
// or for a range of 999 and more)
// 0x636590
bool CClass_ca21e0::Func_636590(CPed* ped, float range) {
    char* rw = (*(char**)&ped->m_rwObject);
    if (!rw || !(*(char**)(rw + 4) + 0x10))
        return false;
    if (!((CPed*)ped)->IsAlive() || !ped->IsOnScreen())
        return false;
    if (g_bfcc78 == 7)
        return true;
    if (!(range < 999.0))
        return true;
    CVector* cp = gCamera.m_matrix ? &gCamera.m_matrix->pos : (CVector*)&gCamera.m_placement;
    CVector* pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    float dx = pp->x - cp->x;
    float dy = pp->y - cp->y;
    float dz = pp->z - cp->z;
    float d2 = dx * dx + dy * dy + dz * dz;
    if (d2 > range * range)
        return false;
    return true;
}

// whether the ped may get an IK task now (in range, not in one of the anims 0x12b-0x12e); a ped
// flagged 0x400000 (+0x474) instead has its running one told to end (0x656060)
// 0x636670
bool CClass_ca21e0::Func_636670(CPed* ped) {
    if (!Func_636590(ped, 20.0f))
        return false;
    if (ped->field_474 & 0x400000) {
        CIKTaskMgr_636* tm = (CIKTaskMgr_636*)((char*)ped->m_intelligence + 4);
        CIKTask_636* t = (CIKTask_636*)tm->GetTaskSecondary(5);
        if (t && t->Func_655df0(0)) {
            CTaskSimpleIKChain* s = (CTaskSimpleIKChain*)((CIKTask_636*)((CIKTaskMgr_636*)((char*)ped->m_intelligence + 4))->GetTaskSecondary(5))->Func_655df0(0);
            if (s)
                s->StartBlendOut(250);
        }
        return false;
    }
    if ((ped->m_member50c.m_flags >> 4) & 1)
        return false;
    void* clump = ped->m_rwObject;
    if (GetAssociation_636(clump, 0x12b) || GetAssociation_636(clump, 0x12c) || GetAssociation_636(clump, 0x12d))
        return false;
    return GetAssociation_636(ped->m_rwObject, 0x12e) == 0;
}

// starts (or updates) the ped's IK task: the secondary slot 5 task is created when missing, its
// sub task 0 (0x5c) created or updated when the priority a10 allows
// 0x636750
void CClass_ca21e0::Func_636750(int a1, CPed* ped, int a3, int a4, int a5, CVector* pos, bool a7, float a8,
                                int a9, int a10, char force) {
    if (!force && (!Func_636670(ped) || g_ca21d4_636))
        return;
    CIKTaskMgr_636* tm = (CIKTaskMgr_636*)((char*)ped->m_intelligence + 4);
    CIKTask_636* t = (CIKTask_636*)tm->GetTaskSecondary(5);
    if (!t) {
        void* mem = CTask::operator new(0x1c);
        void* nt = mem ? NewTask_655c20((CIKTask1c_636*)mem) : 0;
        ((CIKTaskMgr_636*)((char*)ped->m_intelligence + 4))->Func_6adda0(nt, 5);
        t = (CIKTask_636*)((CIKTaskMgr_636*)((char*)ped->m_intelligence + 4))->GetTaskSecondary(5);
    }
    CVector v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (pos)
        v = *pos;
    CIKTask_636* s = (CIKTask_636*)t->Func_655df0(0);
    if (!s) {
        void* mem = CTask::operator new(0x5c);
        void* nt = mem ? ((CIKTask5c_636*)mem)->Ctor_656210(a1, a3, a4, a5, v, a7, a8, a9, a10) : 0;
        t->Func_655d70(nt, 0);
        return;
    }
    if (a10 < ((char*)s)[0x59])
        return;
    if (a7) {
        if (!((char*)s)[0x58])
            a7 = false;
    } else if (((char*)s)[0x58]) {
        Func_636020(ped, 250);
        return;
    }
    s->Func_6564b0(a1, ped, a3, a4, a5, v, a7, a8, a9, a10);
}

struct CIKTaskPoint_636 {
    void* Ctor_6565a0(const char* name, int chain, int a4, int a5, CVector pos, float a7, int a8); // 0x6565a0 (0x5c task)
};
// the ped's IK task (created when missing) gets (or updates) sub task chain + 1 (0x6565a0)
// 0x636940
void CClass_ca21e0::Func_636940(const char* name, int chain, CPed* ped, int a4, int a5, CVector* pos, float a7,
                                int a8, float range) {
    if (!Func_636590(ped, range))
        return;
    CIKTask_636* t = (CIKTask_636*)((CIKTaskMgr_636*)((char*)ped->m_intelligence + 4))->GetTaskSecondary(5);
    if (!t) {
        void* mem = CTask::operator new(0x1c);
        void* nt = mem ? NewTask_655c20((CIKTask1c_636*)mem) : 0;
        ((CIKTaskMgr_636*)((char*)ped->m_intelligence + 4))->Func_6adda0(nt, 5);
        t = (CIKTask_636*)((CIKTaskMgr_636*)((char*)ped->m_intelligence + 4))->GetTaskSecondary(5);
    }
    CVector v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (pos)
        v = *pos;
    int i = chain + 1;
    CIKTask_636* s = (CIKTask_636*)t->Func_655df0(i);
    if (s) {
        s->Func_656830(name, a4, a5, v, a7, a8);
        return;
    }
    void* mem = CTask::operator new(0x5c);
    void* nt = mem ? ((CIKTaskPoint_636*)mem)->Ctor_6565a0(name, chain, a4, a5, v, a7, a8) : 0;
    t->Func_655d70(nt, i);
}

// 0x89bd30 target: ??__Eg_c9d018@@YAXXZ
float g_c9d018 = g_945e58 * 10.0; // 0xc9d018
extern float g_946370;            // 0x946370
// 0x89bdc0 target: ??__Eg_ca21d8@@YAXXZ
float g_ca21d8 = g_946370 * 10.0; // 0xca21d8

// Field offsets follow the original object layout.
class CBulkView_6355d0 {
public:
    void Func_635ba0(unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
    int Func_6359e0(int param_2);
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0xc];
    int field_c;   // +0xc
    int* field_10; // +0x10
    char pad_14[0x20];
    unsigned int field_34; // +0x34
    unsigned int field_38; // +0x38
    unsigned int field_3c; // +0x3c
    unsigned int field_40; // +0x40
};

// 0x6359e0
int CBulkView_6355d0::Func_6359e0(int param_2) {
    int param_1 = (intptr_t)this;
    int iVar1;
    int* piVar2;

    iVar1 = 0;
    if (0 < this->field_c) {
        piVar2 = this->field_10;
        do {
            if (*(int*)(*piVar2 + 8) == param_2) {
                return (this->field_10)[iVar1];
            }
            iVar1 = iVar1 + 1;
            piVar2 = piVar2 + 1;
        } while (iVar1 < this->field_c);
    }
    return 0;
}

// 0x635ba0
void CBulkView_6355d0::Func_635ba0(unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5) {
    int param_1 = (intptr_t)this;
    this->field_38 = param_3;
    this->field_34 = param_2;
    this->field_3c = param_4;
    this->field_40 = param_5;
    return;
}

class CTypedBulkCall_6348b0 {
public:
    void Call(int, unsigned int*, unsigned int*); // 0x6348b0
};
class CTypedBulkCall_634910 {
public:
    void Call(int, float, float); // 0x634910
};
class CTypedBulkCall_634980 {
public:
    void Call(float); // 0x634980
};

// Field offsets follow the original object layout.
class CTypedBulkView_6355d0 {
public:
    void Func_636320(int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
    void Func_636410(int param_2, unsigned int param_3);
    void Func_636370(int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0xc];
    int field_c;   // +0xc
    int* field_10; // +0x10
};

// 0x636320
void CTypedBulkView_6355d0::Func_636320(int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5) {
    int param_1 = (intptr_t)this;
    int iVar1;
    int* piVar2;

    iVar1 = 0;
    if (0 < this->field_c) {
        piVar2 = this->field_10;
        do {
            if (*(int*)(*piVar2 + 8) == param_2) {
                iVar1 = (this->field_10)[iVar1];
                goto LAB_00636348;
            }
            iVar1 = iVar1 + 1;
            piVar2 = piVar2 + 1;
        } while (iVar1 < this->field_c);
    }
    iVar1 = 0;
LAB_00636348:
    ((CTypedBulkCall_6348b0*)(iVar1))->Call((int)(param_3), (unsigned int*)((unsigned int*)param_4), (unsigned int*)((unsigned int*)param_5));
    return;
}

// 0x636370
void CTypedBulkView_6355d0::Func_636370(int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5) {
    int param_1 = (intptr_t)this;
    int iVar1;
    int* piVar2;

    iVar1 = 0;
    if (0 < this->field_c) {
        piVar2 = this->field_10;
        do {
            if (*(int*)(*piVar2 + 8) == param_2) {
                iVar1 = (this->field_10)[iVar1];
                goto LAB_00636398;
            }
            iVar1 = iVar1 + 1;
            piVar2 = piVar2 + 1;
        } while (iVar1 < this->field_c);
    }
    iVar1 = 0;
LAB_00636398:
    ((CTypedBulkCall_634910*)(iVar1))->Call((int)(param_3), *(float*)&param_4, *(float*)&param_5);
    return;
}

// 0x636410
void CTypedBulkView_6355d0::Func_636410(int param_2, unsigned int param_3) {
    int param_1 = (intptr_t)this;
    int iVar1;
    int* piVar2;

    iVar1 = 0;
    if (0 < this->field_c) {
        piVar2 = this->field_10;
        do {
            if (*(int*)(*piVar2 + 8) == param_2) {
                iVar1 = (this->field_10)[iVar1];
                goto LAB_00636438;
            }
            iVar1 = iVar1 + 1;
            piVar2 = piVar2 + 1;
        } while (iVar1 < this->field_c);
    }
    iVar1 = 0;
LAB_00636438:
    ((CTypedBulkCall_634980*)(iVar1))->Call(*(float*)&param_3);
    return;
}

extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);

// Field offsets follow the original object layout.
class CBranchBulkView_6355d0 { // the IK chain (IKChain_c)
public:
    void Func_635b80(int param_2);
    char pad_0[0x30];
    CEntity* m_lookAtEntity; // +0x30 the entity looked at (referenced)
};

// the chain's target entity (registered as a reference)
// 0x635b80
void CBranchBulkView_6355d0::Func_635b80(int param_2) {
    m_lookAtEntity = (CEntity*)param_2;
    if (param_2)
        m_lookAtEntity->RegisterReference((void**)&m_lookAtEntity);
}

// 0x655e00 class view of the IK chain's base (0x656080..0x656580)
struct CChainBase_6355 {
    int Func_656090();                  // 0x656090 field_10
    CVector* Func_656580(CVector* out); // 0x656580 copies field_30..+0x38 out, returns out
};
// 0x635bd0 unwritten callee, called with the value of 0x656090 as this
struct CUnk_635bd0_6355 {
    bool Func_635bd0(); // 0x635bd0
};

// 0x635fb0
void CClass_ca21e0::Func_635fb0(CPed* ped, CVector* out) {
    CIKTask_636* manager = (CIKTask_636*)((CIKTaskMgr_636*)&ped->GetIntelligence()->field_4)->GetTaskSecondary(5);
    if (manager) {
        CChainBase_6355* chain = (CChainBase_6355*)manager->Func_655df0(0);
        if (chain) {
            CVector v;
            *out = *chain->Func_656580(&v);
            return;
        }
    }
    out->x = out->y = out->z = 0.0f;
}

// 0x6360a0
void CClass_ca21e0::Func_6360a0(int chain, CPed* ped, int time) {
    CIKTask_636* manager = (CIKTask_636*)((CIKTaskMgr_636*)&ped->GetIntelligence()->field_4)->GetTaskSecondary(5);
    CTaskSimpleIKChain* c = (CTaskSimpleIKChain*)manager->Func_655df0(chain + 1);
    if (c)
        c->StartBlendOut(time);
}

// 0x6360e0
bool CClass_ca21e0::Func_6360e0(CPed* ped, int chain) {
    CIKTask_636* manager = (CIKTask_636*)((CIKTaskMgr_636*)&ped->GetIntelligence()->field_4)->GetTaskSecondary(5);
    if (manager) {
        CChainBase_6355* c = (CChainBase_6355*)manager->Func_655df0(chain);
        if (c)
            return ((CUnk_635bd0_6355*)(long)c->Func_656090())->Func_635bd0();
    }
    return false;
}

// one IK bone list: +0xc count, +0x10 array of bone pointers; the bone's +8 is its id
struct CIKBoneList_636 {
    char pad_0[0xc];
    int count;                 // +0xc
    CIKBone_636** items;       // +0x10
    float Func_6363c0(int id); // 0x6363c0
};

// 0x6363c0
// sic: the not-found path calls the weight getter with a null bone (the original does too)
float CIKBoneList_636::Func_6363c0(int id) {
    int i = 0;
    if (count > 0) {
        do {
            if (items[i]->field_8 == id)
                return items[i]->Func_634970();
            i++;
        } while (i < count);
    }
    return ((CIKBone_636*)0)->Func_634970();
}

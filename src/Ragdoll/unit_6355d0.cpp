#include <windows.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "Ped.h"
#include "IKChain.h"
#include <new>
#include "List_4b0300.h"
#include "IKBone.h"
#include "tasks/IKTask.h"
#include "PedIntelligence.h"
#include "tasks/TaskSimpleClasses.h"
#include "Task.h"
#include "IkMgr.h"
#include "Camera.h"
#include "DataGlobals.h"

// Unit 0x6355d0-0x636ad0 (split from unit_627771.cpp; start: high objmap boundary).

// 0x6355d0
CEntry_6355d0::CEntry_6355d0() {}
// 0x6355e0 target: ??1CEntry_6355d0@@QAE@XZ

class CPed;
extern char g_945e60[];                           // 0x945e60 bone records (0x28: +0 id, +2 parent id)
int Func_634d50(int id);                          // 0x634d50 the record of a bone id
extern int gPluginAnim;                           // 0xbd6f4c the skin plugin's offset in a clump
void* GetAnimHierarchyFromSkinClump(void* clump); // 0x761890
int RpHAnimIDGetIndex(void* h, int id);           // 0x7f99a0
char* RpHAnimHierarchyGetMatrixArray(void* h);    // 0x7f9920
extern unsigned short gScanCode;                  // 0xc100c0
void ClearScanCodes();                            // 0x57c660
extern char g_ca21d4_636;                         // 0xca21d4
void* GetAssociation_636(void* clump, int id);    // 0x4e07c0
struct CIKTask5c_636 {
    void* Ctor_656210(const char* a1, CEntity* a3, int a4, int a5, CVector pos, bool a7, float a8, int a9, int a10); // 0x656210 (0x5c task)
};
CVector* RwV3dTransformVector(CVector* out, const CVector* in, const void* m); // 0x8225d0 (RenderWare)
CVector* RwV3dTransformPoint(CVector* out, const CVector* in, const void* m);  // 0x822570 (RenderWare)
float RwV3dLength(const CVector* v);                                           // 0x8222d0 (RenderWare)
float RwV3dNormalize(CVector* out, const CVector* in);                         // 0x8221c0 (RenderWare)
RtQuat* RtQuatConvertFromMatrix(RtQuat* q, const void* m);                            // 0x81fdd0 (RenderWare)
void RtQuatTransformVectors_636(CVector* out, const CVector* in, int n, const RtQuat* q); // 0x8203c0 (RenderWare)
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
            *target = (*(CVector*)&this->field_38);
        } else {
            void* m = ent->m_rwObject ? *(char**)((char*)ent->m_rwObject + 4) + 0x10 : 0;
            if (this->field_34 != -1) {
                ((CPed*)ent)->GetBonePosition_600510(target, this->field_34, false);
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
        CIKBone* b = ((*(CIKBone***)&this->m_Bones))[i];
        char* bb = (char*)b;
        CVector bpos = b->origin;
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
        RtQuat pq, inv;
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
void IKChain_c::Func_6359a0(int a0) { field_34 = a0; }

// 0x6359b0
void IKChain_c::Func_6359b0(int a0, int a1, int a2) {
    field_38 = a0;
    field_3c = a1;
    field_40 = a2;
}

// 0x635e00
bool CIkMgr::Func_635e00() {
    char* self = (char*)this;
    for (int i = 0; i < 0x20; i++)
        ((CList_4b0300*)(self + 0xb0c))->AddToFront((CListNode_4b0300*)(self + i * 0x58));
    return true;
}

// 0x635e30
void CIkMgr::Func_635e30() {
    char* self = (char*)this;
    for (char* c = (*(char**)&this->list_b00.head); c; c = *(char**)(c + 4)) {
        for (int i = 0; i < *(int*)(c + 0xc); i++)
            gBonePool.Func_635080((*(void***)(c + 0x10))[i]);
        operator delete[](*(void**)(c + 0x10));
        *(void**)(c + 0x10) = 0;
    }
    list_b00.Func_4b03c0();
    list_b0c.Func_4b03c0();
}

// 0x635ea0
void CIkMgr::Func_635ea0() {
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
    CIKBone* tmp[33];
    int id = boneId;
    while (id != endId) {
        CIKBone* b = gBonePool.Func_635070();
        int k = RpHAnimIDGetIndex(h, id);
        b->Func_6353c0(id, *(int**)(skin + k * 24 + 0x10));
        tmp[(this->m_BonesCount)++] = b;
        id = *(short*)(g_945e60 + Func_634d50(id) * 0x28 + 2);
    }
    CIKBone** bones = new CIKBone*[this->m_BonesCount];
    (*(CIKBone***)&this->m_Bones) = bones;
    int i;
    for (i = 0; i < this->m_BonesCount; i++)
        ((*(CIKBone***)&this->m_Bones))[i] = tmp[i];
    for (i = 0; i < this->m_BonesCount; i++) {
        CIKBone** bs = (*(CIKBone***)&this->m_Bones);
        int parent = *(short*)(g_945e60 + Func_634d50(bs[i]->field_0.field_8) * 0x28 + 2);
        if (parent > -1) {
            for (int j = 0; j < this->m_BonesCount; j++) {
                if (bs[j]->field_0.field_8 == parent) {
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
CIkMgr::CIkMgr() {}

// 0x635d90
CIkMgr::~CIkMgr() {}

// 0x6355f0
void IKChain_c::Func_6355f0() {
    char* c = (char*)this;
    for (int i = 0; i < this->m_BonesCount; i++)
        gBonePool.Func_635080((this->m_Bones)[i]);
    operator delete[]((*(void**)&this->m_Bones));
    (*(void**)&this->m_Bones) = 0;
}

// 0x635ed0
void CIkMgr::Func_635ed0(void* chain) {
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
bool CIkMgr::Func_635f30(CPed* ped) {
    CIKTask_636* t = (CIKTask_636*)(ped->GetIntelligence()->GetTaskManager())->GetTaskSecondary(5);
    if (!t)
        return false;
    return t->Func_655df0(0) != 0;
}

// 0x635f70
int CIkMgr::Func_635f70(CPed* ped) {
    CIKTask_636* t = (CIKTask_636*)(ped->GetIntelligence()->GetTaskManager())->GetTaskSecondary(5);
    if (t) {
        CIKTask_636* s = (CIKTask_636*)t->Func_655df0(0);
        if (s)
            return ((CTaskSimpleIKChain*)s)->Func_656570();
    }
    return 0;
}

// End the primary IK chain over the specified blend-out duration.
// 0x636020
void CIkMgr::Func_636020(CPed* ped, int t) {
    CTaskManager* tasks = ped->GetIntelligence()->GetTaskManager();
    CIKTask_636* manager = (CIKTask_636*)tasks->GetTaskSecondary(5);
    CTaskSimpleIKChain* chain = (CTaskSimpleIKChain*)manager->Func_655df0(0);
    if (chain)
        chain->StartBlendOut(t);
}

// the ped's IK task (secondary slot 5) has chain `chain` (its sub task chain + 1)
// 0x636060
bool CIkMgr::Func_636060(int chain, CPed* ped) {
    CIKTask_636* t = (CIKTask_636*)(ped->GetIntelligence()->GetTaskManager())->GetTaskSecondary(5);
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
    ((*(CEntity**)&this->m_Ped))->RegisterReference((CEntity**)(q + 8));
    (*(int*)&this->m_Bones) = 0;
    Func_635a20(a4, v1, a6, skin);
    this->m_Blend = 0.0f;
    (*(short*)&this->pad_1c[0]) = (short)a4;
    (*(CVector*)&this->pad_1c[4]) = v1;
    (*(int*)&this->m_Target) = a7;
    if (a7)
        ((CEntity*)a7)->RegisterReference((CEntity**)(q + 0x30));
    this->field_34 = a8;
    (*(CVector*)&this->field_38) = v2;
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
    ((*(CIKBone***)&this->m_Bones))[this->m_BonesCount - 1]->Func_634990(this->field_14);
    Func_635630();
    for (int i = 0; i < this->m_BonesCount; i++)
        ((*(CIKBone***)&this->m_Bones))[i]->Func_634b20(this->m_Blend);
}

// the bone of that id (sic: none: called on 0) gets its limits set (0x6351c0) or freed (0x635130)
// 0x6362c0
void IKChain_c::Func_6362c0(int boneId, bool x, bool y, bool z, int which) {
    char* q = (char*)this;
    CIKBone* b = 0;
    for (int i = 0; i < this->m_BonesCount; i++) {
        if ((((*(CIKBone***)&this->m_Bones))[i])->field_0.field_8 == boneId) {
            b = ((*(CIKBone***)&this->m_Bones))[i];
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
void CIkMgr::Func_636460(float t) {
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
void* CIkMgr::Func_6364f0(int a1, int a2, int a3, int a4, CVector v1, int a6, int a7, int a8, CVector v2,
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
bool CIkMgr::Func_636590(CPed* ped, float range) {
    char* rw = (*(char**)&ped->m_rwObject);
    if (!rw || !(*(char**)(rw + 4) + 0x10))
        return false;
    if (!((CPed*)ped)->IsAlive() || !ped->IsOnScreen())
        return false;
    if (g_bfcc78 == 7)
        return true;
    if (!(range < 999.0))
        return true;
    CVector* cp = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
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
bool CIkMgr::Func_636670(CPed* ped) {
    if (!Func_636590(ped, 20.0f))
        return false;
    if (ped->field_474 & 0x400000) {
        CTaskManager* tm = ped->GetIntelligence()->GetTaskManager();
        CIKTask_636* t = (CIKTask_636*)tm->GetTaskSecondary(5);
        if (t && t->Func_655df0(0)) {
            CTaskSimpleIKChain* s = (CTaskSimpleIKChain*)((CIKTask_636*)(ped->GetIntelligence()->GetTaskManager())->GetTaskSecondary(5))->Func_655df0(0);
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
void CIkMgr::Func_636750(const char* a1, CPed* ped, CEntity* a3, int a4, int a5, CVector* pos, bool a7,
                                float a8, int a9, int a10, char force) {
    if (!force && (!Func_636670(ped) || g_ca21d4_636))
        return;
    CTaskManager* tm = ped->GetIntelligence()->GetTaskManager();
    CIKTask_636* t = (CIKTask_636*)tm->GetTaskSecondary(5);
    if (!t) {
        CTaskSimpleIKManager* nt = new CTaskSimpleIKManager();
        (ped->GetIntelligence()->GetTaskManager())->SetTaskSecondary((CTask*)nt, 5);
        t = (CIKTask_636*)(ped->GetIntelligence()->GetTaskManager())->GetTaskSecondary(5);
    }
    CVector v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (pos)
        v = *pos;
    CTaskSimpleIKLookAt* s = (CTaskSimpleIKLookAt*)t->Func_655df0(0);
    if (!s) {
        void* mem = CTask::operator new(0x5c);
        void* nt = mem ? ((CIKTask5c_636*)mem)->Ctor_656210(a1, a3, a4, a5, v, a7, a8, a9, a10) : 0;
        t->Func_655d70(nt, 0);
        return;
    }
    if (a10 < s->field_59)
        return;
    if (a7) {
        if (!s->field_58)
            a7 = false;
    } else if (s->field_58) {
        Func_636020(ped, 250);
        return;
    }
    s->Func_6564b0((int)(intptr_t)a1, ped, a3, a4, a5, v, a7, a8, a9, a10);
}

struct CIKTaskPoint_636 {
    void* Ctor_6565a0(const char* name, int chain, int a4, int a5, CVector pos, float a7, int a8); // 0x6565a0 (0x5c task)
};
// the ped's IK task (created when missing) gets (or updates) sub task chain + 1 (0x6565a0)
// 0x636940
void CIkMgr::Func_636940(const char* name, int chain, CPed* ped, int a4, int a5, CVector* pos, float a7,
                                int a8, float range) {
    if (!Func_636590(ped, range))
        return;
    CIKTask_636* t = (CIKTask_636*)(ped->GetIntelligence()->GetTaskManager())->GetTaskSecondary(5);
    if (!t) {
        CTaskSimpleIKManager* nt = new CTaskSimpleIKManager();
        (ped->GetIntelligence()->GetTaskManager())->SetTaskSecondary((CTask*)nt, 5);
        t = (CIKTask_636*)(ped->GetIntelligence()->GetTaskManager())->GetTaskSecondary(5);
    }
    CVector v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (pos)
        v = *pos;
    int i = chain + 1;
    CTaskSimpleIKPointArm* s = (CTaskSimpleIKPointArm*)t->Func_655df0(i);
    if (s) {
        s->Func_656830((unsigned)(intptr_t)name, a4, a5, *(unsigned*)&v.x, *(unsigned*)&v.y, *(unsigned*)&v.z, a7, a8);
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

// 0x6359e0
CIKBone* IKChain_c::Func_6359e0(int param_2) {
    int iVar1;
    void** piVar2;

    iVar1 = 0;
    if (0 < m_BonesCount) {
        piVar2 = m_Bones;
        do {
            if (((CIKBone*)*piVar2)->field_0.field_8 == param_2) {
                return (CIKBone*)m_Bones[iVar1];
            }
            iVar1 = iVar1 + 1;
            piVar2 = piVar2 + 1;
        } while (iVar1 < m_BonesCount);
    }
    return 0;
}

// 0x635ba0
void IKChain_c::Func_635ba0(int boneId, CVector offset) {
    field_38 = *(int*)&offset.x;
    field_34 = boneId;
    field_3c = *(int*)&offset.y;
    field_40 = *(int*)&offset.z;
}

// 0x636320
void IKChain_c::Func_636320(int param_2, int param_3, float* param_4, float* param_5) {
    int iVar1;
    void** piVar2;

    iVar1 = 0;
    if (0 < m_BonesCount) {
        piVar2 = m_Bones;
        do {
            if (((CIKBone*)*piVar2)->field_0.field_8 == param_2) {
                iVar1 = (intptr_t)m_Bones[iVar1];
                goto LAB_00636348;
            }
            iVar1 = iVar1 + 1;
            piVar2 = piVar2 + 1;
        } while (iVar1 < m_BonesCount);
    }
    iVar1 = 0;
LAB_00636348:
    ((CIKBone*)iVar1)->Func_6348b0(param_3, param_4, param_5);
}

// 0x636370
void IKChain_c::Func_636370(int param_2, int param_3, float param_4, float param_5) {
    int iVar1;
    void** piVar2;

    iVar1 = 0;
    if (0 < m_BonesCount) {
        piVar2 = m_Bones;
        do {
            if (((CIKBone*)*piVar2)->field_0.field_8 == param_2) {
                iVar1 = (intptr_t)m_Bones[iVar1];
                goto LAB_00636398;
            }
            iVar1 = iVar1 + 1;
            piVar2 = piVar2 + 1;
        } while (iVar1 < m_BonesCount);
    }
    iVar1 = 0;
LAB_00636398:
    ((CIKBone*)iVar1)->Func_634910(param_3, param_4, param_5);
}

// 0x636410
void IKChain_c::Func_636410(int param_2, float param_3) {
    int iVar1;
    void** piVar2;

    iVar1 = 0;
    if (0 < m_BonesCount) {
        piVar2 = m_Bones;
        do {
            if (((CIKBone*)*piVar2)->field_0.field_8 == param_2) {
                iVar1 = (intptr_t)m_Bones[iVar1];
                goto LAB_00636438;
            }
            iVar1 = iVar1 + 1;
            piVar2 = piVar2 + 1;
        } while (iVar1 < m_BonesCount);
    }
    iVar1 = 0;
LAB_00636438:
    ((CIKBone*)iVar1)->Func_634980(param_3);
}

extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);

// the chain's target entity (registered as a reference)
// 0x635b80
void IKChain_c::Func_635b80(int param_2) {
    m_Target = (CEntity*)param_2;
    if (param_2)
        m_Target->RegisterReference(&m_Target);
}

// 0x635fb0
void CIkMgr::Func_635fb0(CPed* ped, CVector* out) {
    CIKTask_636* manager = (CIKTask_636*)(ped->GetIntelligence()->GetTaskManager())->GetTaskSecondary(5);
    if (manager) {
        CTaskSimpleIKChain* chain = (CTaskSimpleIKChain*)manager->Func_655df0(0);
        if (chain) {
            CVector v;
            *out = *chain->Func_656580(&v);
            return;
        }
    }
    out->x = out->y = out->z = 0.0f;
}

// 0x6360a0
void CIkMgr::Func_6360a0(int chain, CPed* ped, int time) {
    CIKTask_636* manager = (CIKTask_636*)(ped->GetIntelligence()->GetTaskManager())->GetTaskSecondary(5);
    CTaskSimpleIKChain* c = (CTaskSimpleIKChain*)manager->Func_655df0(chain + 1);
    if (c)
        c->StartBlendOut(time);
}

// 0x6360e0
bool CIkMgr::Func_6360e0(CPed* ped, int chain) {
    CIKTask_636* manager = (CIKTask_636*)(ped->GetIntelligence()->GetTaskManager())->GetTaskSecondary(5);
    if (manager) {
        CTaskSimpleIKChain* c = (CTaskSimpleIKChain*)manager->Func_655df0(chain);
        if (c)
            return ((IKChain_c*)(intptr_t)c->Func_656090())->Func_635bd0();
    }
    return false;
}

// 0x6363c0
// sic: the not-found path calls the weight getter with a null bone (the original does too)
float IKChain_c::Func_6363c0(int id) {
    int i = 0;
    if (m_BonesCount > 0) {
        do {
            if (((CIKBone*)m_Bones[i])->field_0.field_8 == id)
                return ((CIKBone*)m_Bones[i])->Func_634970();
            i++;
        } while (i < m_BonesCount);
    }
    return ((CIKBone*)0)->Func_634970();
}

// Boundary: unproven: objmap high confidence at the start; kept whole: IKChain_c and CIkMgr functions interleave in address order
#include <windows.h>
#include "Maths.h"
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "Ped.h"
#include "IKChain.h"
#include <new>
#include "List_4b0300.h"
#include "IKBone.h"
#include "AnimBlendClumpData.h"
#include "PedIntelligence.h"
#include "tasks/TaskSimpleClasses.h"
#include "Task.h"
#include "IkMgr.h"
#include "Camera.h"
#include "DataGlobals.h"
#include "rw_api.h"
#include "AnimBlendClumpData.h"

// Unit 0x6355d0-0x636ad0 (split from Entity/Ped/PlayerPedControl.cpp; start: high objmap boundary).

class CPed;
int Func_634d50(int id);                          // 0x634d50 the record of a bone id
extern int gPluginAnim;                           // 0xbd6f4c the skin plugin's offset in a clump
void* GetAnimHierarchyFromSkinClump(void* clump); // 0x761890
extern unsigned short gScanCode;                  // 0xc100c0
void ClearScanCodes();                            // 0x57c660
char g_ca21d4_636; // 0xca21d4
CAnimBlendAssociation* GetAssociation(RwObject* clump, int id); // 0x4e07c0
char gClampToJointLimits = 1; // 0x946362 clamp to the joint limits
// 0x89bde0 target: ??__EgIkMgr@@YAXXZ
// 0x89dcd0 target: ??__FgIkMgr@@YAXXZ
CIkMgr gIkMgr; // 0xca21e0
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; the header is Android's handlingMgr.h: static const GAME_ACCELERATION_CONST).
float gGameAccelerationConst_IkMgr1 = 0.0004f; // 0x945e58
// 0x89bd30 target: ??__EgGameAccelerationConstX10_IkMgr1@@YAXXZ
float gGameAccelerationConstX10_IkMgr1 = gGameAccelerationConst_IkMgr1 * 10.0; // 0xc9d018
float gGameAccelerationConst_IkMgr2 = 0.0004f; // 0x946370
// 0x89bdc0 target: ??__EgGameAccelerationConstX10_IkMgr2@@YAXXZ
float gGameAccelerationConstX10_IkMgr2 = gGameAccelerationConst_IkMgr2 * 10.0; // 0xca21d8

// 0x6355d0
IKChain_c::IKChain_c() {}
// 0x6355e0 target: ??1IKChain_c@@QAE@XZ

// one CCD pass: the target (+0x48) from the entity (+0x30; its bone +0x34 or matrix, offset +0x38) when +0x54,
// then each bone turned so the end effector (+0x20 in the first bone's frame) points at the target
// (by acos of the dot, scaled by +0x44 and the bone's weight; skipped when nearly aligned)
// 0x635630
void IKChain_c::Func_635630() {
    CIKBone* first = m_Bones[0];
    CVector* target = &m_OffsetPosWS;
    if (m_UpdateFlag) {
        CEntity* ent = this->m_Target;
        if (!ent) {
            *target = m_offsetPos;
        } else {
            RwMatrix* m = ent->m_rwObject ? &ent->m_rwObject->parent->modelling : 0;
            if (this->m_OffsetBone != -1) {
                ((CPed*)ent)->GetBonePosition(target, this->m_OffsetBone, false);
                if (m) {
                    CVector v;
                    RwV3dTransformVector(&v, &m_offsetPos, m);
                    target->x += v.x;
                    target->y += v.y;
                    target->z += v.z;
                }
            } else if (m)
                RwV3dTransformPoint(target, &m_offsetPos, m);
        }
    }
    for (int i = 0; i < this->m_BonesCount; i++) {
        CIKBone* b = m_Bones[i];
        CIKBone* bb = b;
        CVector bpos = b->matrix.pos;
        CVector epos = first->matrix.pos;
        CVector off;
        RwV3dTransformVector(&off, &m_EffectorPos, &first->matrix);
        epos.x += off.x;
        epos.y += off.y;
        epos.z += off.z;
        CVector toEnd = CVector(epos.x - bpos.x, epos.y - bpos.y, epos.z - bpos.z);
        if (!(RwV3dLength(&toEnd) > 1.0e-5f))
            continue;
        RwV3dNormalize(&toEnd, &toEnd);
        CVector toTarget = CVector(target->x - bpos.x, target->y - bpos.y, target->z - bpos.z);
        if (!(RwV3dLength(&toTarget) > 1.0e-5f))
            continue;
        RwV3dNormalize(&toTarget, &toTarget);
        float d = toTarget.y * toEnd.y + toTarget.x * toEnd.x + toTarget.z * toEnd.z;
        if (!(d < 0.996999979019165))
            continue;
        float w = b->Func_634970();
        float ang = (acos(d) * (180.0f / PI) * this->m_Speed * w);
        CVector axis;
        axis.x = toEnd.y * toTarget.z - toEnd.z * toTarget.y;
        axis.y = toEnd.z * toTarget.x - toEnd.x * toTarget.z;
        axis.z = toEnd.x * toTarget.y - toEnd.y * toTarget.x;
        CIKBone* parent = b->field_2c;
        RtQuat pq, inv;
        RtQuatConvertFromMatrix(&pq, parent ? &parent->matrix : this->m_PivotBoneMatrix);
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
        RtQuatTransformVectors(&la, &axis, 1, &inv);
        RtQuatRotate(&bb->pose.quat, &la, ang, rwCOMBINEPOSTCONCAT);
        if (gClampToJointLimits)
            b->Func_635420(this->m_Blend);
        parent = b->field_2c;
        b->Func_634990(parent ? &parent->matrix : this->m_PivotBoneMatrix);
    }
}

// puts the 32 entries (0x58 bytes) on the free list at +0xb0c
// 0x6359a0
void IKChain_c::SetOffsetBoneTag(int a0) { m_OffsetBone = a0; }

// 0x6359b0
void IKChain_c::Func_6359b0(int a0, int a1, int a2) {
    *(int*)&m_offsetPos.x = a0; // sic: the original stores the dwords (0x6359b0 matches)
    *(int*)&m_offsetPos.y = a1; // sic
    *(int*)&m_offsetPos.z = a2; // sic
}

// name: Android IKChainManager_c::Init
// 0x635e00
bool CIkMgr::Init() {
    for (int i = 0; i < 0x20; i++)
        list_b0c.AddToFront((CListLink*)&entries[i]);
    return true;
}

// name: Android IKChainManager_c::Exit
// 0x635e30
void CIkMgr::Exit() {
    for (IKChain_c* c = (IKChain_c*)this->list_b00.head; c; c = (IKChain_c*)c->m_ListItem.next) {
        for (int i = 0; i < c->m_BonesCount; i++)
            gBonePool.ReturnBoneNode(c->m_Bones[i]);
        operator delete[](c->m_Bones);
        c->m_Bones = 0;
    }
    list_b00.RemoveAll();
    list_b0c.RemoveAll();
}

// name: Android IKChainManager_c::Reset
// 0x635ea0
void CIkMgr::Reset() {
    Exit();
    Init();
}

// 0x635990
void IKChain_c::SetBlend(float f) { this->m_Blend = f; }

// 0x635a20
void IKChain_c::Func_635a20(int boneId, CVector v, int endId, CAnimBlendFrameData* skin) {
    this->m_BonesCount = 0;
    void* h = GetAnimHierarchyFromSkinClump(this->m_Ped->m_rwObject);
    int idx = RpHAnimIDGetIndex((RpHAnimHierarchy *)h, endId);
    this->m_PivotBoneMatrix = RpHAnimHierarchyGetMatrixArray((RpHAnimHierarchy *)h) + idx;
    this->m_PivotBone = (short)endId;
    CIKBone* tmp[33];
    CAnimBlendFrameData* frames = skin; // the clump's frame records (0x18 bytes each)
    int id = boneId;
    while (id != endId) {
        CIKBone* b = gBonePool.Func_635070();
        int k = RpHAnimIDGetIndex((RpHAnimHierarchy *)h, id);
        b->Func_6353c0(id, (const CIKBonePose*)frames[k].frame);
        tmp[this->m_BonesCount++] = b;
        id = g_945e60[Func_634d50(id)].parent;
    }
    CIKBone** bones = new CIKBone*[this->m_BonesCount];
    m_Bones = bones;
    int i;
    for (i = 0; i < this->m_BonesCount; i++)
        m_Bones[i] = tmp[i];
    for (i = 0; i < this->m_BonesCount; i++) {
        CIKBone** bs = m_Bones;
        int parent = g_945e60[Func_634d50(bs[i]->field_8)].parent;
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
void IKChain_c::UpdateTarget(char c) { m_UpdateFlag = c; }

// true when the effector's direction in the first bone's frame points at the target (cosine >= 0.95) and the
// blend (+0x18) is above 0.98
// 0x635bd0
bool IKChain_c::Func_635bd0() {
    CIKBone* first = m_Bones[0];
    CVector origin = first->matrix.pos;
    CVector dir;
    RwV3dTransformVector(&dir, &m_EffectorPos, &first->matrix);
    RwV3dNormalize(&dir, &dir);
    CVector d;
    d.x = m_OffsetPosWS.x - origin.x;
    d.y = m_OffsetPosWS.y - origin.y;
    d.z = m_OffsetPosWS.z - origin.z;
    RwV3dNormalize(&d, &d);
    float dot = dir.y * d.y + dir.x * d.x + dir.z * d.z;
    if (dot >= 0.949999988079071 && this->m_Blend > 0.9800000190734863)
        return true;
    return false;
}

// 0x635c90
// distance from the first bone's origin (+0x6c..+0x74) to the target (+0x48); stored to *out when given.
// true when range >= distance and the blend (+0x18) is above 0.98
bool IKChain_c::Func_635c90(float range, float* out) {
    CIKBone* first = m_Bones[0];
    CVector d;
    d.x = this->m_OffsetPosWS.x - first->matrix.pos.x;
    d.y = this->m_OffsetPosWS.y - first->matrix.pos.y;
    d.z = this->m_OffsetPosWS.z - first->matrix.pos.z;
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
    for (int i = 0; i < this->m_BonesCount; i++)
        gBonePool.ReturnBoneNode(this->m_Bones[i]);
    operator delete[](m_Bones);
    m_Bones = 0;
}

// 0x635ed0
void CIkMgr::RemoveIKChain(IKChain_c* chain) {
    IKChain_c* c = chain;
    for (int i = 0; i < c->m_BonesCount; i++)
        gBonePool.ReturnBoneNode(((void**)c->m_Bones)[i]);
    operator delete[](((void*)c->m_Bones));
    c->m_Bones = 0;
    list_b00.Remove((CListLink*)chain);
    list_b0c.AddToFront((CListLink*)chain);
}

// 0x635f30
bool CIkMgr::IsLooking(CPed* ped) {
    CTaskSimpleIKManager* t = (CTaskSimpleIKManager*)ped->GetIntelligence()->GetTaskManager()->GetTaskSecondary(5);
    if (!t)
        return false;
    if (t->GetTaskAtSlot(0))
        return true;
    return false;
}

// 0x635f70
CEntity* CIkMgr::GetLookAtEntity(CPed* ped) {
    CTaskSimpleIKManager* t = (CTaskSimpleIKManager*)ped->GetIntelligence()->GetTaskManager()->GetTaskSecondary(5);
    if (t) {
        CTaskSimpleIKManager* s = (CTaskSimpleIKManager*)t->GetTaskAtSlot(0);
        if (s)
            return ((CTaskSimpleIKChain*)s)->GetTargetEntity();
    }
    return 0;
}

// End the primary IK chain over the specified blend-out duration.
// name from gta-reversed (by behaviour): IKChainManager_c::AbortLookAt
// 0x636020
void CIkMgr::AbortLookAt(CPed* ped, int t) {
    CTaskManager* tasks = ped->GetIntelligence()->GetTaskManager();
    CTaskSimpleIKManager* manager = (CTaskSimpleIKManager*)tasks->GetTaskSecondary(5);
    CTaskSimpleIKChain* chain = manager->GetTaskAtSlot(0);
    if (chain)
        chain->StartBlendOut(t);
}

// the ped's IK task (secondary slot 5) has chain `chain` (its sub task chain + 1)
// 0x636060
bool CIkMgr::HasChain(int chain, CPed* ped) {
    CTaskSimpleIKManager* t = (CTaskSimpleIKManager*)ped->GetIntelligence()->GetTaskManager()->GetTaskSecondary(5);
    if (!t)
        return false;
    if (t->GetTaskAtSlot(chain + 1))
        return true;
    return false;
}

// a chain for the ped (skinned, flag 0x20000000) from bone a4 to v1-.. (0x635a20); false when the
// bone's offset is zero
// 0x636130
bool IKChain_c::Func_636130(const char* name, int a2, CPed* a3, int a4, CVector v1, int a6, CEntity* a7, int a8, CVector v2,
                            float f, int a10) {
    CPed* ped = a3;
    this->m_Ped = ped;
    RwObject* clump = ped->m_rwObject;
    CAnimBlendFrameData* skin = (*RWPLUGINOFFSET(CAnimBlendClumpData*, clump, gPluginAnim))->frames;
    if ((skin->flags & 0x20) || !(skin->flags & 0x80) || !(ped->m_nThirdPedFlags & 0x20000000))
        return false;
    void* h = GetAnimHierarchyFromSkinClump(((void*)clump));
    int k = RpHAnimIDGetIndex((RpHAnimHierarchy *)h, a4);
    RwV3d* off = &((RwFrame*)skin[k].frame)->modelling.right;
    if (off->x == 0.0f && off->y == 0.0f && off->z == 0.0f)
        return false;
    this->m_Ped->RegisterReference((CEntity**)&m_Ped);
    m_Bones = 0;
    Func_635a20(a4, v1, a6, skin);
    this->m_Blend = 0.0f;
    this->m_EffectorBone = (short)a4;
    this->m_EffectorPos = v1;
    this->m_Target = (CEntity*)(intptr_t)a7;
    if (a7)
        a7->RegisterReference(&m_Target);
    this->m_OffsetBone = a8;
    this->m_offsetPos = v2;
    this->m_Speed = f;
    m_UpdateFlag = 1;
    m_slotId = (char)a2;
    m_priority = (char)a10;
    return true;
}

// the end bone's matrix from the ped's hierarchy, then the chain solved (0x635630) and blended
// 0x636250
void IKChain_c::Func_636250(float t) {
    void* h = GetAnimHierarchyFromSkinClump(this->m_Ped->m_rwObject);
    int idx = RpHAnimIDGetIndex((RpHAnimHierarchy *)h, this->m_PivotBone);
    this->m_PivotBoneMatrix = RpHAnimHierarchyGetMatrixArray((RpHAnimHierarchy *)h) + idx;
    m_Bones[this->m_BonesCount - 1]->Func_634990(this->m_PivotBoneMatrix);
    Func_635630();
    for (int i = 0; i < this->m_BonesCount; i++)
        m_Bones[i]->Func_634b20(this->m_Blend);
}

// the bone of that id (sic: none: called on 0) gets its limits set (0x6351c0) or freed (0x635130)
// 0x6362c0
void IKChain_c::ClampLimits(int boneId, bool x, bool y, bool z, int which) {
    CIKBone* b = 0;
    for (int i = 0; i < this->m_BonesCount; i++) {
        if (m_Bones[i]->field_8 == boneId) {
            b = m_Bones[i];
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
    for (int pass = 0; pass < 4; pass++) {
        unsigned short code;
        if (gScanCode < 0xffff) {
            code = gScanCode + 1;
        } else {
            ClearScanCodes();
            code = 1;
        }
        gScanCode = code;
        for (IKChain_c* n = (IKChain_c*)this->list_b00.head; n; n = (IKChain_c*)n->m_ListItem.next) {
            if (pass != (unsigned char)n->m_slotId)
                continue;
            CEntity* e = (CEntity*)n->m_Ped;
            if (e && e->m_ScanCode != code) {
                e->UpdateRpHAnim();
                n->m_Ped->m_ScanCode = gScanCode;
            }
            n->Func_636250(t);
            code = gScanCode;
        }
    }
}

// 0x6364f0
CListLink* CIkMgr::AddIKChain(const char* name, int a2, CPed* a3, int a4, CVector v1, int a6, CEntity* a7, int a8, CVector v2,
                                 float f, int a10) {
    CListLink* c = list_b0c.RemoveHead();
    if (!c)
        return 0;
    if (((IKChain_c*)c)->Func_636130(name, a2, a3, a4, v1, a6, a7, a8, v2, f, a10)) {
        list_b00.AddToFront(c);
        return c;
    }
    list_b0c.AddToFront(c);
    return 0;
}

// whether the ped (alive, with a frame, visible) is within range of the camera (always in mode 7
// or for a range of 999 and more)
// name from gta-reversed (by behaviour): IKChainManager_c::CanAccept
// 0x636590
bool CIkMgr::CanAccept(CPed* ped, float range) {
    RwObject* rw = ped->m_rwObject;
    if (!rw || !&rw->parent->modelling)
        return false;
    if (!ped->IsAlive() || !ped->IsOnScreen())
        return false;
    if (gCamera.PlayerWeaponMode.Mode == 7)
        return true;
    if (range < 999.0) {
        CVector* cp = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
        CVector* pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
        CVector d = *pp - *cp;
        // MagnitudeSqr written out: the original inlines it here (no call). The y-first order is the
        // original's operand order for the inline body (x-first swaps two loads).
        float d2 = d.y * d.y + d.x * d.x + d.z * d.z;
        if (d2 > range * range)
            return false;
    }
    return true;
}

// whether the ped may get an IK task now (in range, not in one of the anims 0x12b-0x12e); a ped
// flagged 0x400000 (+0x474) instead has its running one told to end (0x656060)
// name from gta-reversed (by behaviour): IKChainManager_c::CanAcceptLookAt
// 0x636670
bool CIkMgr::CanAcceptLookAt(CPed* ped) {
    if (!CanAccept(ped, 20.0f))
        return false;
    if (ped->m_nThirdPedFlags & 0x400000) {
        CTaskManager* tm = ped->GetIntelligence()->GetTaskManager();
        CTaskSimpleIKManager* t = (CTaskSimpleIKManager*)tm->GetTaskSecondary(5);
        if (t && t->GetTaskAtSlot(0)) {
            CTaskSimpleIKManager* t2 = (CTaskSimpleIKManager*)ped->GetIntelligence()->GetTaskManager()->GetTaskSecondary(5);
            CTaskSimpleIKChain* s = t2->GetTaskAtSlot(0);
            if (s)
                s->StartBlendOut(250);
        }
        return false;
    }
    unsigned flags = ped->m_pedIK.m_flags;
    bool busy = ((flags >> 4) & 1) != 0;
    if (busy)
        return false;
    if (GetAssociation(ped->m_rwObject, 0x12b))
        return false;
    if (GetAssociation(ped->m_rwObject, 0x12c))
        return false;
    if (GetAssociation(ped->m_rwObject, 0x12d))
        return false;
    if (GetAssociation(ped->m_rwObject, 0x12e))
        return false;
    return true;
}

// starts (or updates) the ped's IK task: the secondary slot 5 task is created when missing, its
// sub task 0 (0x5c) created or updated when the priority a10 allows
// name from gta-reversed (by behaviour): IKChainManager_c::LookAt (our class: CIkMgr)
// 0x636750
void CIkMgr::LookAt(const char* a1, CPed* ped, CEntity* a3, int a4, int a5, CVector* pos, bool a7,
                                float a8, int a9, int a10, char force) {
    if (!force && (!CanAcceptLookAt(ped) || g_ca21d4_636))
        return;
    CTaskSimpleIKManager* t = (CTaskSimpleIKManager*)ped->GetIntelligence()->GetTaskManager()->GetTaskSecondary(5);
    if (!t) {
        CTaskSimpleIKManager* EmitIKManager(void* p); // src/Tasks/TaskTypes/TaskSimpleIKManager.cpp
        void* mem = CTask::operator new(0x1c);
        CTaskSimpleIKManager* nt = mem ? EmitIKManager(mem) : 0;
        ped->GetIntelligence()->GetTaskManager()->SetTaskSecondary((CTask*)nt, 5);
        t = (CTaskSimpleIKManager*)ped->GetIntelligence()->GetTaskManager()->GetTaskSecondary(5);
    }
    CVector v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (pos)
        v = *pos;
    CTaskSimpleIKLookAt* s = (CTaskSimpleIKLookAt*)t->GetTaskAtSlot(0);
    if (s) {
        if (a10 < s->m_nPriority)
            return;
        if (a7) {
            if (!s->m_bUseTorso)
                a7 = false;
        } else if (s->m_bUseTorso) {
            AbortLookAt(ped, 250);
            return;
        }
        s->UpdateLookAtInfo(a1, ped, a3, a4, a5, v, a7, a8, a9, a10);
        return;
    }
    CTaskSimpleIKLookAt* nt = new CTaskSimpleIKLookAt(a1, a3, a4, a5, v, a7, a8, a9, a10);
    t->AddIKChainTask(nt, 0);
}

// the ped's IK task (created when missing) gets (or updates) sub task chain + 1 (0x6565a0)
// 0x636940
void CIkMgr::PointArm(const char* name, int chain, CPed* ped, CEntity* target, int a5, CVector* pos, float a7,
                                int a8, float range) {
    if (!CanAccept(ped, range))
        return;
    CTaskSimpleIKManager* t = (CTaskSimpleIKManager*)ped->GetIntelligence()->GetTaskManager()->GetTaskSecondary(5);
    if (!t) {
        CTaskSimpleIKManager* nt = new CTaskSimpleIKManager();
        ped->GetIntelligence()->GetTaskManager()->SetTaskSecondary((CTask*)nt, 5);
        t = (CTaskSimpleIKManager*)ped->GetIntelligence()->GetTaskManager()->GetTaskSecondary(5);
    }
    CVector v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (pos)
        v = *pos;
    int i = chain + 1;
    CTaskSimpleIKPointArm* s = (CTaskSimpleIKPointArm*)t->GetTaskAtSlot(i);
    if (s) {
        s->SetTarget(name, target, a5, v, a7, a8);
        return;
    }
    CTaskSimpleIKPointArm* nt = new CTaskSimpleIKPointArm(name, chain, target, a5, v, a7, a8);
    t->AddIKChainTask(nt, i);
}

// 0x6359e0
CIKBone* IKChain_c::GetBoneNodeFromTag(int param_2) {
    int iVar1;
    CIKBone** piVar2;

    iVar1 = 0;
    if (0 < m_BonesCount) {
        piVar2 = m_Bones;
        do {
            if ((*piVar2)->field_8 == param_2) {
                return m_Bones[iVar1];
            }
            iVar1 = iVar1 + 1;
            piVar2 = piVar2 + 1;
        } while (iVar1 < m_BonesCount);
    }
    return 0;
}

// 0x635ba0
void IKChain_c::UpdateOffset(int boneId, CVector offset) {
    CVector v = offset;
    m_OffsetBone = boneId;
    m_offsetPos = v;
}

// 0x636320
void IKChain_c::GetLimits(int param_2, int param_3, float* param_4, float* param_5) {
    int iVar1;
    CIKBone** piVar2;
    CIKBone* bone;

    iVar1 = 0;
    if (0 < m_BonesCount) {
        piVar2 = m_Bones;
        do {
            if ((*piVar2)->field_8 == param_2) {
                bone = m_Bones[iVar1];
                goto LAB_00636348;
            }
            iVar1 = iVar1 + 1;
            piVar2 = piVar2 + 1;
        } while (iVar1 < m_BonesCount);
    }
    bone = 0;
LAB_00636348:
    bone->Func_6348b0(param_3, param_4, param_5);
}

// 0x636370
void IKChain_c::SetLimits(int param_2, int param_3, float param_4, float param_5) {
    int iVar1;
    CIKBone** piVar2;
    CIKBone* bone;

    iVar1 = 0;
    if (0 < m_BonesCount) {
        piVar2 = m_Bones;
        do {
            if ((*piVar2)->field_8 == param_2) {
                bone = m_Bones[iVar1];
                goto LAB_00636398;
            }
            iVar1 = iVar1 + 1;
            piVar2 = piVar2 + 1;
        } while (iVar1 < m_BonesCount);
    }
    bone = 0;
LAB_00636398:
    bone->Func_634910(param_3, param_4, param_5);
}

// 0x636410
void IKChain_c::SetBoneSpeed(int param_2, float param_3) {
    int iVar1;
    CIKBone** piVar2;
    CIKBone* bone;

    iVar1 = 0;
    if (0 < m_BonesCount) {
        piVar2 = m_Bones;
        do {
            if ((*piVar2)->field_8 == param_2) {
                bone = m_Bones[iVar1];
                goto LAB_00636438;
            }
            iVar1 = iVar1 + 1;
            piVar2 = piVar2 + 1;
        } while (iVar1 < m_BonesCount);
    }
    bone = 0;
LAB_00636438:
    bone->Func_634980(param_3);
}

// the chain's target entity (registered as a reference)
// 0x635b80
void IKChain_c::UpdateEntity(CEntity* param_2) {
    m_Target = param_2;
    if (param_2)
        m_Target->RegisterReference(&m_Target);
}

// 0x635fb0
void CIkMgr::Func_635fb0(CPed* ped, CVector* out) {
    CTaskSimpleIKManager* manager = (CTaskSimpleIKManager*)ped->GetIntelligence()->GetTaskManager()->GetTaskSecondary(5);
    if (manager) {
        CTaskSimpleIKChain* chain = manager->GetTaskAtSlot(0);
        if (chain) {
            *out = chain->GetTargetVector();
            return;
        }
    }
    out->x = out->y = out->z = 0.0f;
}

// 0x6360a0
void CIkMgr::AbortPointArm(int chain, CPed* ped, int time) {
    CTaskSimpleIKManager* manager = (CTaskSimpleIKManager*)ped->GetIntelligence()->GetTaskManager()->GetTaskSecondary(5);
    CTaskSimpleIKChain* c = manager->GetTaskAtSlot(chain + 1);
    if (c)
        c->StartBlendOut(time);
}

// 0x6360e0
bool CIkMgr::IsFacingTarget(CPed* ped, int chain) {
    CTaskSimpleIKManager* manager = (CTaskSimpleIKManager*)ped->GetIntelligence()->GetTaskManager()->GetTaskSecondary(5);
    if (manager) {
        CTaskSimpleIKChain* c = manager->GetTaskAtSlot(chain);
        if (c)
            return ((IKChain_c*)(intptr_t)c->GetIKChain())->Func_635bd0();
    }
    return false;
}

// 0x6363c0
// sic: the not-found path calls the weight getter with a null bone (the original does too)
float IKChain_c::GetBoneWeight(int id) {
    int i = 0;
    if (m_BonesCount > 0) {
        do {
            if (m_Bones[i]->field_8 == id)
                return m_Bones[i]->Func_634970();
            i++;
        } while (i < m_BonesCount);
    }
    return ((CIKBone*)0)->Func_634970();
}

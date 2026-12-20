// Boundary: unproven: objmap low confidence; named by content (CTaskInterior* tasks: beds, desks, chairs, shops, info).
// 0x6a0300-0x6a347c: trivial virtual overrides.
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "PathNode.h"
#include "Task.h"
#include "Entity.h"
#include "tasks/TaskSimpleClasses.h"
#include "IkMgr.h"
#include "tasks/TaskComplexClasses.h"
#include "Ped.h"
#include "PedIntelligence.h"
#include "Matrix.h"
#include "InteriorMgr.h"
#include "tasks/TaskPlaceholders.h"
#include <new>
#include <math.h>
#include <stdlib.h>
#include "Timer.h"
#include "EventGroup.h"
#include "events/EventClasses.h"
#include "PathFind.h"
#include "CarEnterExit.h"
#include "Maths.h"
#include "Streaming.h"
// The original signature takes the position by value (CVector, 12 bytes on the stack):
// call through a member-pointer cast so the arguments copy like the original.
typedef bool (InteriorGroup_c::*FindClosestInteriorInfoFn)(int, CVector, float, InteriorInfo_t**, Interior_c**, float*);

// ---- 0x6a2850 CTaskInteriorLieInBed::ProcessPed (process)
// Draft: each TaskNew'd object is the receiver of its ctor; the callee structs are placeholders.
void __fastcall AddTask(void* self, int, void* task); // 0x6550a0 sequence add
// Draft: the anim is started with the desk callback; the timer comes from two random rolls (853e0c/853e30).
int _ftol2_sse(); // 0x853e30

// This unit inlines the dtor (0x6a0200 is its out-of-line copy, in CEventInteriorUseInfo.cpp): it saw an inline definition.
inline CEventInteriorUseInfo::~CEventInteriorUseInfo() {}

// 0x6a0300
CTaskInteriorBeInHouse::CTaskInteriorBeInHouse(InteriorGroup_c* a0) {
    m_IntGrp = (InteriorGroup_c*)(intptr_t)a0;
    m_Int = 0;
    m_IntInfo = 0;
}

// 0x6a0330
int CTaskInteriorBeInHouse::GetTaskType() { return 1402; }

// 0x6a0350
CTask* CTaskInteriorBeInHouse::Clone() { return new CTaskInteriorBeInHouse(m_IntGrp); }

// 0x6a03d0
CTask* CTaskInteriorBeInHouse::ControlSubTask(CPed* p) { return m_pSubTask; }

// 0x6a0560
CTaskInteriorBeInOffice::CTaskInteriorBeInOffice(InteriorGroup_c* a0) {
    m_IntGrp = a0;
    m_CurrInt = 0;
    m_CurrIntInfo = 0;
}

// 0x6a0590
int CTaskInteriorBeInOffice::GetTaskType() { return 1403; }

// 0x6a05b0
CTask* CTaskInteriorBeInOffice::Clone() { return new CTaskInteriorBeInOffice(m_IntGrp); }

// 0x6a0630
CTask* CTaskInteriorBeInOffice::ControlSubTask(CPed* p) { return m_pSubTask; }

static float RandScaled_6a0300() { return (float)(rand() & 0xffff) * 3.0517578125e-05; }
// 0x6a0640
void CTaskInteriorBeInOffice::GetInfoForPedToUse(int* out) {
    do {
        int state = (m_CurrIntInfo && m_CurrIntInfo->type == 6) ? 7 : 6;
        m_IntGrp->FindInteriorInfo(state, &m_CurrIntInfo, &m_CurrInt);
        if (state == 6) {
            int v = (int)(RandScaled_6a0300() * 100.0);
            if (v > 20) {
                *out = -1;
            } else {
                int w = (int)(RandScaled_6a0300() * -25000.0);
                *out = 5000 - w;
            }
        } else if (state == 7) {
            int w = (int)(RandScaled_6a0300() * -5000.0);
            *out = 5000 - w;
        }
    } while (m_CurrIntInfo == 0);
}

// 0x6a0730
CTaskInteriorBeInShop::CTaskInteriorBeInShop(InteriorGroup_c* group)
    : CTaskComplexWander(4, (int)(RandScaled_6a0300() * 8.0), 1, 0.2f) {
    m_CurrIntGrp = group;
    m_CurrIntInfo = 0;
    m_bScanForStuff = 1;
}

// 0x6a07c0
int CTaskInteriorBeInShop::GetTaskType() { return 1404; }
// 0x6a07e0
CTask* CTaskInteriorBeInShop::Clone() { return new CTaskInteriorBeInShop(m_CurrIntGrp); }

// 0x6a0840
void CTaskInteriorBeInShop::ScanForStuff(CPed* ped) {
    if (!m_bScanForStuff) return;
    CMatrixLink* tgt = ped->m_matrix;
    CVector* src = tgt ? &tgt->pos : ped->m_placement.GetPos();
    InteriorInfo_t* ptrA = 0;
    Interior_c* ptrB = 0;
    float d = 0.0f;
    FindClosestInteriorInfoFn findClosest = (FindClosestInteriorInfoFn)&InteriorGroup_c::FindClosestInteriorInfo;
    bool ok = (m_CurrIntGrp->*findClosest)(-1, *src, 2.0f, &ptrA, &ptrB, &d);
    if (!ok || m_CurrIntInfo == ptrA) return;
    unsigned char kind = ptrA->type;
    if (kind == 8) {
        if (RandomRange(0, 100) > 50) {
            CEventInteriorUseInfo e(ptrA, ptrB, 0, false);
            ped->GetIntelligence()->GetEventGroup()->Add(&e, false);
        } else {
            gIkMgr.LookAt("TaskBeInShop", ped, 0, 3000, -1, &ptrA->pos, true, 0.25f, 500, 3, 0);
        }
    } else if (kind == 9) {
        if (RandomRange(0, 100) > 80) {
            m_bScanForStuff = 0;
            CEventInteriorUseInfo e(ptrA, ptrB, 0, false);
            ped->GetIntelligence()->GetEventGroup()->Add(&e, false);
        }
    }
    m_CurrIntInfo = ptrA;
}

// 0x6a09d0
CTaskInteriorShopKeeper::CTaskInteriorShopKeeper(InteriorGroup_c* a0, char a1) {
    field_10 = a0;
    m_bIsSetup = a1;
    m_IntInfo = 0;
    m_Int = 0;
    field_c = 0;
}

// 0x6a0a00
int CTaskInteriorShopKeeper::GetTaskType() { return 1405; }

// 0x6a0a30
CTask* CTaskInteriorShopKeeper::Clone() {
    CTaskInteriorShopKeeper* t = new CTaskInteriorShopKeeper(field_10, m_bIsSetup);
    t->m_IntInfo = m_IntInfo;
    t->m_Int = m_Int;
    return t;
}

// 0x6a0ac0
CTask* CTaskInteriorShopKeeper::ControlSubTask(CPed* p) {
    if (field_c) {
        field_c = 0;
        return new CTaskSimpleRunAnim(0x56, 0x147, 4.0f, 0);
    }
    return m_pSubTask;
}

// 0x6a0b50
CTaskInteriorGoToInfo::CTaskInteriorGoToInfo(InteriorInfo_t* a0, Interior_c* a1, char a2) {
    m_IntInfo = (InteriorInfo_t*)(intptr_t)a0;
    m_Int = (Interior_c*)(intptr_t)a1;
    m_bDoInstantly = a2;
}

// 0x6a0b80
int CTaskInteriorGoToInfo::GetTaskType() { return 1401; }

// 0x6a0ba0
CTask* CTaskInteriorGoToInfo::Clone() { return new CTaskInteriorGoToInfo(m_IntInfo, m_Int, m_bDoInstantly); }

// 0x6a0c10
// Draft: the probe and the near/far branch shape follow the asm; the task constructors are placeholders.
CTask* CTaskInteriorGoToInfo::CreateNextSubTask(CPed* ped) {
    if (m_IntInfo == 0) return 0;
    CTask* sub = m_pSubTask;
    int type = sub->GetTaskType();
    if (type != 0x38a) {
        if (sub->GetTaskType() != 0x384) return 0;
    }
    CVector tuple = m_IntInfo->pos;
    CVector* p = ped->m_matrix ? &ped->m_matrix->pos : ped->m_placement.GetPos();
    float dx = p->x - tuple.x;
    float dy = p->y - tuple.y;
    float dist2 = dx * dx + dy * dy;
    if (dist2 <= 0.040000003f) {
        float heading = LimitAngle(GetRadianAngleBetweenPoints(m_IntInfo->dir.x, m_IntInfo->dir.y, 0.0f, 0.0f));
        return new CTaskSimpleAchieveHeading(heading, 0.5f, 0.2f);
    }
    CVector t = m_IntInfo->pos;
    return new CTaskComplexFollowNodeRoute(4, &t, 0.2f, 3.0f, 2.0f, 0, -1, 1);
}

// 0x6a0de0
CTask* CTaskInteriorGoToInfo::ControlSubTask(CPed* p0) {
    if (!m_IntInfo) {
        return 0;
    }
    return m_pSubTask;
}

// 0x6a0e30
int CTaskInteriorUseInfo::GetTaskType() { return 1400; }

// 0x6a0e60
CTask* CTaskInteriorUseInfo::Clone() { return new CTaskInteriorUseInfo(field_c, field_10, field_14, m_DoInstantly); }

// 0x6a0ee0
bool CTaskInteriorUseInfo::MakeAbortable(CPed* p0, int a1, CEvent* p2) {
    if (field_c->entityIgnoredCollision != 0)
        p0->m_ignoredCollisionEntity = 0;
    return m_pSubTask->MakeAbortable(p0, a1, p2);
}

// 0x6a0f20
CTask* CTaskInteriorUseInfo::CreateFirstSubTask(CPed* p) {
    if (!field_c)
        return 0;
    field_c->inUse = true;
    return new CTaskInteriorGoToInfo(field_c, field_10, m_DoInstantly);
}

// 0x6a1050
int CTaskInteriorSitInChair::GetTaskType() { return 1407; }

// 0x6a1060
CTaskInteriorSitInChair::~CTaskInteriorSitInChair() {
    if (m_pAnim)
        m_pAnim->SetDeleteCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
}

// 0x6a1000
CTaskInteriorSitInChair::CTaskInteriorSitInChair(int a0, InteriorInfo_t* a1, unsigned char a2)
{
    m_getOutOfChairInterval = a0;
    m_pInteriorInfo = a1;
    m_sitInChairInstantly = a2;
    m_pAnim = 0;
    anim_ended_id = -1;
    follow_up_anim = 0;
    field_29 = 0;
    leaving = 0;
}

// 0x6a10c0
CTask* CTaskInteriorSitInChair::Clone() {
    return new CTaskInteriorSitInChair(m_getOutOfChairInterval, m_pInteriorInfo, m_sitInChairInstantly);
}

// 0x6a1170
bool CTaskInteriorSitInChair::MakeAbortable(CPed* ped, int b, CEvent* c) {
    if (b == 2) {
        if (gIkMgr.IsLooking(ped))
            gIkMgr.AbortLookAt(ped, 0xfa);
        if (m_pAnim) {
            m_pAnim->blendDelta = -1000.0f;
            m_pAnim->SetDeleteCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
            m_pAnim = 0;
        }
        return true;
    }
    leaving = 1;
    return false;
}

// 0x6a1230
CTaskInteriorLieInBed::CTaskInteriorLieInBed(int a, InteriorInfo_t* b, unsigned char c, unsigned char d) {
    m_GetOutAfterInterval = a;
    m_IntInfo = b;
    m_bDoInstantly = d;
    m_Anim = 0;
    m_UpdatePedPos = 0;
    m_LastAnimFinished = 0;
    m_TaskAborting = 0;
    m_PrevAnimId = -1;
    m_BaseAnimId = c ? 0x154 : 0x151;
}

// 0x6a1290
int CTaskInteriorLieInBed::GetTaskType() { return 1406; }

// 0x6a12a0
CTaskInteriorLieInBed::~CTaskInteriorLieInBed() {
    if (m_Anim) {
        m_Anim->SetDeleteCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
        return;
    }
}

// 0x6a1300
CTask* CTaskInteriorLieInBed::Clone() { return new CTaskInteriorLieInBed(m_GetOutAfterInterval, m_IntInfo, m_bRghtHandSide, m_bDoInstantly); }

// 0x6a1370
bool CTaskInteriorLieInBed::MakeAbortable(CPed* ped, int b, CEvent* c) {
    if (b == 2) {
        if (m_Anim) {
            m_Anim->blendDelta = -1000.0f;
            m_Anim->SetDeleteCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
            m_Anim = 0;
        }
        CPedIntelligence* intel = ped->m_intelligence; // CPed::m_intelligence
        // intel +0x244 / +0x246 = the acquaintance scanner's flags at +0xc, +0xd, +0xe (event scanner +0xac)
        CPedAcquaintanceScanner& acq = intel->m_eventScanner.m_pedAcquaintanceScanner;
        acq.m_bScanAllowedScriptPed = 1;
        acq.m_bScanAllowedInVehicle = 0;
        acq.m_bScanAllowedScriptedTask = 0;
        return true;
    }
    m_TaskAborting = 1;
    return false;
}

// 0x6a1480
int CTaskInteriorSitAtDesk::GetTaskType() { return 1408; }

// 0x6a1490
CTaskInteriorSitAtDesk::~CTaskInteriorSitAtDesk() {
    if (field_14)
        field_14->SetDeleteCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
}


// 0x6a03e0
// Draft: the roll and branch order follow the asm; the callee's flags are placeholders.
void CTaskInteriorBeInHouse::PickInteriorInfo(CPed* ped, int* out) {
    int state = ped->m_pedType;
    int lo, span;
    if (state >= 7 && state <= 0x10) {
        lo = 0;
        span = 100;
    } else {
        lo = 0x5a;
        span = 10;
    }
    InteriorInfo_t** gate = &m_IntInfo;
    Interior_c** slot = &m_Int;
    InteriorGroup_c* obj = m_IntGrp;
    *gate = 0;
    float t = (float)(rand() & 0xffff) * 3.0517578e-5f;
    int roll = (int)((double)t * 100.0);
    if (roll < lo) {
        int k = ((rand() & 0xffff) < 0x3fff) ? 3 : 4;
        if (!obj->FindInteriorInfo(k, gate, slot)) obj->FindInteriorInfo(7 - k, gate, slot);
        *out = -1;
    }
    int upper = lo + span;
    if (*gate == 0 && roll < upper) {
        obj->FindInteriorInfo(1, gate, slot);
        *out = -1;
    }
    if (*gate == 0 && roll < upper) {
        obj->FindInteriorInfo(5, gate, slot);
        float r = (float)(rand() & 0xffff) * 3.0517578e-5f;
        *out = 5000 - (int)((double)r * -25000.0);
    }
    if (*gate == 0) {
        obj->FindInteriorInfo(1, gate, slot);
        *out = -1;
    }
    if (*gate == 0) {
        obj->FindInteriorInfo(2, gate, slot);
        *out = -1;
    }
}

// 0x6a1420
CTaskInteriorSitAtDesk::CTaskInteriorSitAtDesk(int a, InteriorInfo_t* b, unsigned char c) {
    // The second timer has the same inline constructor as the first in the original (needed to match).
    CTaskTimer* t = (CTaskTimer*)&m_AnimTimer;
    t->start = 0;
    t->length = 0;
    t->set = false;
    t->reset = false;
    m_Duration = a;
    m_InteriorInfo = b;
    sit_down_first = c;
    field_14 = 0;
    m_PrevAnimId = -1;
    m_UpdatePedPos = 0;
    m_TaskFinished = 0;
    m_TaskAborting = 0;
}

// 0x6a14f0
CTask* CTaskInteriorSitAtDesk::Clone() {
    return new CTaskInteriorSitAtDesk(m_Duration, m_InteriorInfo, sit_down_first);
}

// 0x6a1670
CTask* CTaskInteriorBeInHouse::CreateNextSubTask(CPed* ped) {
    ped->m_nThirdPedFlags |= 0x80;
    int time;
    PickInteriorInfo(ped, &time);
    return new CTaskInteriorUseInfo(m_IntInfo, m_Int, time, 0);
}

// 0x6a1700
CTask* CTaskInteriorBeInHouse::CreateFirstSubTask(CPed* ped) {
    int time;
    PickInteriorInfo(ped, &time);
    return new CTaskInteriorUseInfo(m_IntInfo, m_Int, time, 1);
}

// 0x6a17b0
CTask* CTaskInteriorBeInOffice::CreateNextSubTask(CPed* ped) {
    ped->m_nThirdPedFlags |= 0x80;
    int time;
    GetInfoForPedToUse(&time);
    return new CTaskInteriorUseInfo(m_CurrIntInfo, m_CurrInt, time, 0);
}

// 0x6a1840
CTask* CTaskInteriorBeInOffice::CreateFirstSubTask(CPed*) {
    int ped;
    GetInfoForPedToUse(&ped);
    return new CTaskInteriorUseInfo(m_CurrIntInfo, m_CurrInt, ped, 1);
}

// 0x6a1930
CTask* CTaskInteriorShopKeeper::CreateNextSubTask(CPed* p) { return new CTaskInteriorUseInfo(m_IntInfo, m_Int, 0, 0); }

// 0x6a19a0
CTask* CTaskInteriorShopKeeper::CreateFirstSubTask(CPed* p) {
    if (m_IntInfo == 0) field_10->FindInteriorInfo(10, &m_IntInfo, &m_Int);
    m_IntInfo->inUse = true;
    if (m_bIsSetup != 0) return new CTaskInteriorUseInfo(m_IntInfo, m_Int, 0, 0);
    m_bIsSetup = 1;
    return new CTaskInteriorUseInfo(m_IntInfo, m_Int, 0, 1);
}

// 0x6a1640 target: ??_GCTaskInteriorBeInHouse@@UAEPAXI@Z

// 0x6a1780 target: ??_GCTaskInteriorBeInOffice@@UAEPAXI@Z

// 0x6a18c0 target: ??_GCTaskInteriorBeInShop@@UAEPAXI@Z

// 0x6a1aa0 target: ??_GCTaskInteriorGoToInfo@@UAEPAXI@Z

// 0x6a21e0 target: ??_GCTaskInteriorSitInChair@@UAEPAXI@Z

// 0x6a27e0 target: ??_GCTaskInteriorLieInBed@@UAEPAXI@Z


// 0x6a07b0
int CTaskInteriorBeInShop::GetWanderType() {
    return 5;
}

// 0x6a0fd0
CTask* CTaskInteriorUseInfo::ControlSubTask(CPed* p) {
    CPed* param_2 = p;
    CEntity* iVar1;

    if (this->field_c == 0) {
        return 0;
    }
    iVar1 = this->field_c->entityIgnoredCollision;
    if (iVar1 != 0) {
        param_2->m_ignoredCollisionEntity = iVar1;
    }
    return this->m_pSubTask;
}

// 0x6a11e0
// (param_1 is the finished anim, param_2 the task that registered the callback: CTaskInteriorSitInChair, by the
// fields it uses: the anim at +0x14, the ended id at +0x18, done / leaving at +0x29 / +0x2a)
void SitInChairAnimFinishCB(CAnimBlendAssociation* anim, void* data) {
    CTaskInteriorSitInChair* task = (CTaskInteriorSitInChair*)data;
    task->anim_ended_id = anim->animId;
    if (task->anim_ended_id == 0x158) {
        anim->blendDelta = -1000.0f;
        task->field_29 = 1;
    }
    if (task->leaving && task->anim_ended_id == 0x157) {
        anim->blendDelta = -1000.0f;
        task->field_29 = 1;
    }
    task->m_pAnim = 0;
}

// 0x6a13d0
// (param_2: CTaskInteriorLieInBed, registered by its ProcessPed)
void LieInBedAnimFinishCB(CAnimBlendAssociation* anim, void* data) {
    CTaskInteriorLieInBed* task = (CTaskInteriorLieInBed*)data;
    task->m_PrevAnimId = anim->animId;
    if (task->m_PrevAnimId == task->m_BaseAnimId + 2) {
        anim->blendDelta = -1000.0f;
        task->m_LastAnimFinished = 1;
    }
    if (task->m_TaskAborting && task->m_PrevAnimId == task->m_BaseAnimId) {
        anim->blendDelta = -1000.0f;
        task->m_LastAnimFinished = 1;
    }
    task->m_Anim = 0;
}

// 0x6a15f0
// (param_2: CTaskInteriorSitAtDesk)
void SitAtDeskAnimFinishCB(CAnimBlendAssociation* anim, void* data) {
    CTaskInteriorSitAtDesk* task = (CTaskInteriorSitAtDesk*)data;
    task->m_PrevAnimId = anim->animId;
    if (task->m_PrevAnimId == 0x149) {
        anim->blendDelta = -1000.0f;
        task->m_TaskFinished = 1;
    }
    if (task->m_TaskAborting && task->m_PrevAnimId == 0x148) {
        anim->blendDelta = -1000.0f;
        task->m_TaskFinished = 1;
    }
    task->field_14 = 0;
}

#pragma inline_depth(0)
// emits the out-of-line copy of CTaskInteriorUseInfo::CTaskInteriorUseInfo for 0x6a0e00
CTask* Emit_CTaskInteriorUseInfo_ctor(InteriorInfo_t* a0, Interior_c* a1, int a2, char a3) {
    return new CTaskInteriorUseInfo(a0, a1, a2, a3);
}
#pragma inline_depth()

// 0x6a0e00 target: ??0CTaskInteriorUseInfo@@QAE@PAUInteriorInfo_t@@PAVInterior_c@@HD@Z

// 0x6a18f0 target: ??_GCTaskInteriorShopKeeper@@UAEPAXI@Z

// 0x6a1d10 target: ??_GCTaskInteriorUseInfo@@UAEPAXI@Z



// 0x6a15a0
bool CTaskInteriorSitAtDesk::MakeAbortable(CPed* ped, int priority, CEvent* event) {
    if (priority == 2) {
        if (field_14 != 0) {
            field_14->blendDelta = -1000.0f;
            field_14->SetDeleteCallback(DefaultAnimCB, 0);
            field_14 = 0;
        }
        return true;
    }
    m_TaskAborting = 1;
    return false;
}

// the three interior tasks end alike (inlined in each original): steps the ped (at most g_8a5624 per frame)
// towards the info record's position, sets its +0x4d8 / +0x4dc (the step along its right / forward vectors)
// and its heading from the record's direction
static __forceinline void AlignToInfo_6a2850(CPed* ped, InteriorInfo_t** pinfo) {
    CVector b = (*pinfo)->pos;
    CMatrix* m = ped->m_matrix;
    CVector* pp = m ? &m->pos : (CVector*)&ped->m_placement;
    CVector d;
    d.x = b.x - pp->x;
    d.y = b.y - pp->y;
    d.z = b.z - pp->z;
    float len = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
#ifdef GTA_PORT
    // Port: the step (the anim shift: this frame's displacement) was at most 0.02 a frame, 5.5x faster at 165 fps
    // (docs/fps T19). The limit is scaled to the 30 fps step (0.02 at 30 fps or slower).
    const float maxStep = 0.02f * PortK();
    float dist = len < maxStep ? len : maxStep;
#else
    float dist = len < 0.02f ? len : 0.02f;
#endif
    float inv = 1.0f / len;
    CVector n;
    n.x = d.x * inv; n.y = d.y * inv; n.z = d.z * inv;
    d = n * dist;
    CVector right = m->right;
    CVector fwd = m->up;
    ped->m_fAnimMovingShiftLocalX = DotProduct(d, right);
    ped->m_fAnimMovingShiftLocalY = DotProduct(d, fwd);
    float heading = GetRadianAngleBetweenPoints((*pinfo)->dir.x, (*pinfo)->dir.y, 0.0f, 0.0f);
    ped->m_fAimingRotation = LimitAngle(heading);
}
// 0x6a1ad0 target: ?CreateFirstSubTask@CTaskInteriorGoToInfo@@UAEPAVCTask@@PAVCPed@@@Z
// Draft: receivers of the ctors (ecx) are taken from the asm.
CTask* CTaskInteriorGoToInfo::CreateFirstSubTask(CPed* p) {
    CVector pos, dir;
    if (m_IntInfo == 0) return 0;
    if (m_bDoInstantly != 0) {
        dir = m_IntInfo->dir;
        pos = m_IntInfo->pos;
        ((CPlaceable*)p)->SetPosnV(&pos);
        float angle = GetRadianAngleBetweenPoints(dir.x, dir.y, 0.0f, 0.0f);
        float heading = LimitAngle(angle);
        p->m_fAimingRotation = heading;
        p->m_fCurrentRotation = heading;
        if (p->m_matrix != 0)
            p->m_matrix->SetRotateZOnly(heading);
        else
            p->m_placement.heading = heading;
        return 0;
    }
    Interior_c* interior = g_interiorMan.GetPedsInterior(p);
    if (interior == m_Int) {
        pos = m_IntInfo->pos;
        return new CTaskSimpleGoToPoint(4, &pos, 0.2f, false, false);
    }
    CNodeAddress node = m_Int->field_3f0;
    CPathNode* e = gPaths.m_pPathNodes[node.m_wAreaId] + node.m_wNodeId;
    float s = 0.125;
    float tuple[3] = {(float)e->field_8 * s, (float)e->field_a * s, (float)e->field_c * s};
    CTaskComplexFollowNodeRoute* o = new CTaskComplexFollowNodeRoute(4, (CVector*)tuple, 0.2f, 3.0f, 2.0f, 0, -1, 1);
    o->m_StartNode = interior->field_3f0;
    return o;
}

// 0x6a1d50 target: ?CreateNextSubTask@CTaskInteriorUseInfo@@UAEPAVCTask@@PAVCPed@@@Z
CTask* CTaskInteriorUseInfo::CreateNextSubTask(CPed* p) {
    if (field_c == 0) return 0;
    if (m_pSubTask->GetTaskType() == 0x579) {
        char kind = field_c->type;
        if (kind == 3)
            return new CTaskInteriorLieInBed(field_14, field_c, 0, m_DoInstantly);
        if (kind == 4)
            return new CTaskInteriorLieInBed(field_14, field_c, 1, m_DoInstantly);
        if (kind == 1)
            return new CTaskInteriorSitInChair(field_14, field_c, m_DoInstantly);
        if (kind == 2)
            return new CTaskSimpleStandStill(0x98967f, false, false, 8.0f);
        if (kind == 5) {
            if (g_interiorMan.AreAnimsLoaded(0)) {
                float blend = 4.0f;
                if (m_DoInstantly) blend = 1000.0f;
                return new CTaskSimpleRunTimedAnim(0x54, 0x15a, blend, 4.0f, field_14, 0);
            }
        } else if (kind == 6) {
            return new CTaskInteriorSitAtDesk(field_14, field_c, m_DoInstantly);
        } else if (kind == 7) {
            if (g_interiorMan.AreAnimsLoaded(2))
                return new CTaskSimpleStandStill(5000, false, false, 8.0f);
        } else if (kind == 8) {
            if (g_interiorMan.AreAnimsLoaded(1)) {
                p->Say(0xbc, 0, 1.0f, 0, 0, 0);
                return new CTaskSimpleRunAnim(0x56, 0x145, 4.0f, 0);
            }
        } else if (kind == 9) {
            if (g_interiorMan.AreAnimsLoaded(1)) {
                // asm 0x6a2088: ecx = [[this + 0x10] + 0xc], i.e. the group of the task's interior (field_10); the old
                // reading passed the address of the interior manager as the group
                CPed* ped = field_10->m_pGroup->GetPed(0);
                CPedIntelligence* intel = ped->m_intelligence;
                CTask* task = intel->m_TaskMgr.primary[4];
                if (task->GetTaskType() == 0x57d) {
                    ((CTaskInteriorShopKeeper*)task)->field_c = 1;
                    p->Say(0xbd, 0, 1.0f, 0, 0, 0);
                    CTaskComplexSequence* seq = new CTaskComplexSequence();
                    seq->AddTask(new CTaskSimpleRunAnim(0x56, 0x146, 4.0f, 0));
                    return seq;
                }
            }
        } else if (kind == 10) {
            return new CTaskSimpleStandStill(0, true, false, 8.0f);
        }
    }
    if (field_c->entityIgnoredCollision != 0)
        p->m_ignoredCollisionEntity = 0;
    return 0;
}

// 0x6a2850
bool CTaskInteriorLieInBed::ProcessPed(CPed* p) {
    CPed* ped = p;
    CTaskInteriorLieInBed* t = this;
    int cur = -1;
    int animToPlay;
    if (t->m_Anim)
        cur = t->m_Anim->animId;
    ped->SetMoveState(1);
    if (t->m_LastAnimFinished) {
        if (!GetAssociation(ped->m_rwObject, t->m_BaseAnimId + 2)) {
            CPedAcquaintanceScanner* in = &ped->GetIntelligence()->m_eventScanner.m_pedAcquaintanceScanner;
            in->m_bScanAllowedScriptPed = 1;
            in->m_bScanAllowedInVehicle = 0;
            in->m_bScanAllowedScriptedTask = 0;
            return true;
        }
    }
    if (t->m_TaskAborting) {
        if (!g_interiorMan.AreAnimsLoaded(0)) {
            CPedAcquaintanceScanner* in = &ped->GetIntelligence()->m_eventScanner.m_pedAcquaintanceScanner;
            in->m_bScanAllowedScriptPed = 1;
            in->m_bScanAllowedInVehicle = 0;
            in->m_bScanAllowedScriptedTask = 0;
            return true;
        }
        if (cur == t->m_BaseAnimId) {
            t->m_Anim->blendDelta = -8.0f;
        } else if (cur == t->m_BaseAnimId + 1) {
            if (!t->m_UpdatePedPos) {
                t->m_Anim->SetDeleteCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
                animToPlay = t->m_BaseAnimId + 2;
                goto StartLoopAnim;
            }
        } else if (cur == t->m_BaseAnimId + 2) {
            t->m_Anim->speed = 3.0f;
        }
    }
    if (!t->m_Anim) {
        if (!g_interiorMan.AreAnimsLoaded(0))
            return false;
        if (t->m_PrevAnimId == -1) {
            CPedAcquaintanceScanner* in = &ped->GetIntelligence()->m_eventScanner.m_pedAcquaintanceScanner;
            in->m_bScanAllowedScriptPed = 0;
            in->m_bScanAllowedInVehicle = 0;
            in->m_bScanAllowedScriptedTask = 0;
            if (t->m_bDoInstantly) {
                if (t->m_GetOutAfterInterval >= 0) {
                    t->timer.start = gTimeMs;
                    t->timer.length = t->m_GetOutAfterInterval;
                    t->timer.set = 1;
                }
                animToPlay = t->m_BaseAnimId + 1;
                goto StartLoopAnim;
            }
            t->m_Anim = CAnimManager::BlendAnimation(ped->m_rwObject, 0x54, t->m_BaseAnimId, 4.0f);
            t->m_Anim->SetFinishCallback(LieInBedAnimFinishCB, this);
            return false;
        }
        if (t->m_PrevAnimId == t->m_BaseAnimId) {
            if (t->m_GetOutAfterInterval >= 0) {
                t->timer.start = gTimeMs;
                t->timer.length = t->m_GetOutAfterInterval;
                t->timer.set = 1;
            }
            animToPlay = t->m_BaseAnimId + 1;
            goto StartLoopAnim;
        }
        return false;
    }
    if (t->m_UpdatePedPos) {
        CVector pos = ped->m_matrix ? ped->m_matrix->pos : *ped->m_placement.GetPos();
        float z = pos.z;
        CVector tmp;
        if (cur == 0x152 || cur == 0x153)
            pos = *MultiplyMatrixWithVector(&tmp, ped->m_matrix, (CVector*)gAnimOffsets_ca6430[0]);
        else if (cur == 0x155 || cur == 0x156)
            pos = *MultiplyMatrixWithVector(&tmp, ped->m_matrix, (CVector*)gAnimOffsets_ca6430[1]);
        pos.z = z;
        ped->SetPosnV(&pos);
        t->m_UpdatePedPos = 0;
        if (cur == t->m_BaseAnimId + 1) {
            float curRot = ped->m_fCurrentRotation;
            float h = LimitAngle((float)(curRot + 3.1415927410125732));
            ped->m_fAimingRotation = h;
            ped->m_fCurrentRotation = h;
            if (ped->m_matrix)
                ped->m_matrix->SetRotateZOnly(h);
            else
                ped->m_placement.heading = h;
        }
    }
    if (t->timer.IsOutOfTime() && t->m_Anim->animId != t->m_BaseAnimId + 2) {
        t->m_Anim->SetDeleteCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
        t->m_Anim = CAnimManager::BlendAnimation(ped->m_rwObject, 0x54, t->m_BaseAnimId + 2, 1000.0f);
        t->m_Anim->SetFinishCallback(LieInBedAnimFinishCB, this);
        t->m_UpdatePedPos = 1;
    }
    if (t->m_Anim->animId == t->m_BaseAnimId)
        AlignToInfo_6a2850(ped, &t->m_IntInfo);
    return false;
StartLoopAnim:
    t->m_Anim = CAnimManager::BlendAnimation(ped->m_rwObject, 0x54, animToPlay, 1000.0f);
    t->m_Anim->SetFinishCallback(LieInBedAnimFinishCB, this);
    t->m_UpdatePedPos = 1;
    return false;
}

// ---- 0x6a2f50 CTaskInteriorSitAtDesk::ProcessPed (process)
// 0x6a2d20 target: ??_GCTaskInteriorSitAtDesk@@UAEPAXI@Z

// 0x6a2d90 target: ?StartSitAnim@CTaskInteriorSitAtDesk@@QAEXPAVCPed@@M@Z
void CTaskInteriorSitAtDesk::StartSitAnim(CPed* ped, float blend) {
    CTaskInteriorSitAtDesk* t = this;
    if (t->field_14)
        t->field_14->SetDeleteCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
    int anim, dur;
    float r = (float)(rand() & 0xffff) * 0.000030517578125;
    int roll = (int)(r * 100.0);
    if (roll > 0x28) {
        anim = 0x14b;
        r = (float)(rand() & 0xffff) * 0.000030517578125;
        dur = 0x1b58 - (int)(r * -5000.0);
    } else if (roll > 0xa) {
        anim = 0x14a;
        r = (float)(rand() & 0xffff) * 0.000030517578125;
        dur = 0x7d0 - (int)(r * -3000.0);
    } else {
        anim = 0x14c;
        r = (float)(rand() & 0xffff) * 0.000030517578125;
        dur = 0x7d0 - (int)(r * -3000.0);
    }
    t->field_14 = CAnimManager::BlendAnimation(ped->m_rwObject, 0x55, anim, blend);
    t->field_14->SetFinishCallback(SitAtDeskAnimFinishCB, this);
    t->m_AnimTimer.start = gTimeMs;
    t->m_AnimTimer.length = dur;
    t->m_AnimTimer.set = 1;
}

// 0x6a2eb0
void CTaskInteriorSitAtDesk::StartRandomOneOffAnim(CPed* ped) {
    CTaskInteriorSitAtDesk* t = this;
    if (t->field_14)
        t->field_14->SetDeleteCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
    float r = (float)(rand() & 0xffff) * 0.000030517578125;
    int a = (int)(r * 100.0);
    int id;
    if (a > 0x3c)
        id = 0x14f;
    else if (a > 0x23)
        id = 0x14e;
    else
        id = 0x14d + (a > 10 ? 3 : 0);
    t->field_14 = CAnimManager::BlendAnimation(ped->m_rwObject, 0x55, id, 4.0f);
    t->field_14->SetFinishCallback(SitAtDeskAnimFinishCB, this);
}

// 0x6a2f50
bool CTaskInteriorSitAtDesk::ProcessPed(CPed* p) {
    CPed* ped = p;
    CTaskInteriorSitAtDesk* t = this;
    int cur = -1;
    if (t->field_14)
        cur = t->field_14->animId;
    ped->SetMoveState(1);
    if (t->m_TaskFinished && !GetAssociation(ped->m_rwObject, 0x149)) {
        float curRot = ped->m_fCurrentRotation;
        float h = LimitAngle((float)(curRot + 3.1415927410125732));
        ped->m_fAimingRotation = h;
        ped->m_fCurrentRotation = h;
        if (ped->m_matrix)
            ped->m_matrix->SetRotateZOnly(h);
        else
            ped->m_placement.heading = h;
        return true;
    }
    if (t->m_TaskAborting) {
        if (!g_interiorMan.AreAnimsLoaded(2))
            return true;
        if (cur == 0x148) {
            t->field_14->blendDelta = -8.0f;
        } else if ((unsigned)(cur - 330) <= 6) {
            if (!t->m_UpdatePedPos) {
                t->field_14->SetDeleteCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
                t->field_14 = CAnimManager::BlendAnimation(ped->m_rwObject, 0x55, 0x149, 1000.0f);
                t->field_14->SetFinishCallback(SitAtDeskAnimFinishCB, this);
                t->m_UpdatePedPos = 1;
                return false;
            }
        } else if (cur == 0x149) {
            t->field_14->speed = 2.0f;
        }
    }
    if (!t->field_14) {
        if (!g_interiorMan.AreAnimsLoaded(2))
            return false;
        if (t->m_PrevAnimId == -1) {
            if (t->sit_down_first) {
                if (t->m_Duration >= 0) {
                    t->sit_timer.start = gTimeMs;
                    t->sit_timer.length = t->m_Duration;
                    t->sit_timer.set = 1;
                }
                this->StartSitAnim(ped, 1000.0f);
                t->m_UpdatePedPos = 1;
                return false;
            }
            t->field_14 = CAnimManager::BlendAnimation(ped->m_rwObject, 0x55, 0x148, 4.0f);
            t->field_14->SetFinishCallback(SitAtDeskAnimFinishCB, this);
            return false;
        }
        if (t->m_PrevAnimId == 0x148) {
            if (t->m_Duration >= 0) {
                t->sit_timer.start = gTimeMs;
                t->sit_timer.length = t->m_Duration;
                t->sit_timer.set = 1;
            }
            this->StartSitAnim(ped, 1000.0f);
            t->m_UpdatePedPos = 1;
            return false;
        }
        if (t->m_PrevAnimId >= 0x14d && t->m_PrevAnimId <= 0x150)
            (this)->StartSitAnim(ped, 4.0f);
        return false;
    }
    if (t->m_UpdatePedPos) {
        CVector pos = ped->m_matrix ? ped->m_matrix->pos : *ped->m_placement.GetPos();
        float z = pos.z;
        if ((unsigned)(cur - 330) <= 2) {
            CVector tmp;
            pos = *MultiplyMatrixWithVector(&tmp, ped->m_matrix, (CVector*)gAnimOffsets_ca6430[2]);
        } else if (cur == 0x149) {
            CVector neg;
            neg.x = -gAnimOffsets_ca6430[2][0];
            neg.y = -gAnimOffsets_ca6430[2][1];
            neg.z = -gAnimOffsets_ca6430[2][2];
            CVector tmp;
            pos = *MultiplyMatrixWithVector(&tmp, ped->m_matrix, &neg);
        }
        pos.z = z;
        ped->SetPosnV(&pos);
        t->m_UpdatePedPos = 0;
    }
    if (t->sit_timer.IsOutOfTime()) {
        if (t->field_14->animId != 0x149) {
            t->field_14->SetDeleteCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
            t->field_14 = CAnimManager::BlendAnimation(ped->m_rwObject, 0x55, 0x149, 1000.0f);
            t->field_14->SetFinishCallback(SitAtDeskAnimFinishCB, this);
            t->m_UpdatePedPos = 1;
        }
    } else if (t->m_AnimTimer.set) {
        if (t->m_AnimTimer.IsOutOfTime()) {
            t->m_AnimTimer.set = 0;
            if (rand() < 0x3fff)
                (this)->StartRandomOneOffAnim(ped);
            else
                (this)->StartSitAnim(ped, 4.0f);
        }
    }
    if (t->field_14->animId == 0x148)
        AlignToInfo_6a2850(ped, &t->m_InteriorInfo);
    return false;
}

// ---- 0x6a2250 CTaskInteriorSitInChair::ProcessPed (process)
// 0x6a2250
bool CTaskInteriorSitInChair::ProcessPed(CPed* p) {
    CPed* ped = p;
    CTaskInteriorSitInChair* t = this;
    int cur = -1;
    if (t->m_pAnim)
        cur = t->m_pAnim->animId;
    ped->SetMoveState(1);
    if (t->field_29 && !GetAssociation(ped->m_rwObject, 0x158))
        return true;
    if (t->leaving) {
        if (!g_interiorMan.AreAnimsLoaded(0))
            return true;
        if (cur == 0x157) {
            t->m_pAnim->blendDelta = -8.0f;
        } else if (cur == 0x159) {
            if (!t->follow_up_anim) {
                t->m_pAnim->SetDeleteCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
                t->m_pAnim = CAnimManager::BlendAnimation(ped->m_rwObject, 0x54, 0x158, 1000.0f);
                t->m_pAnim->SetFinishCallback(SitInChairAnimFinishCB, this);
                t->follow_up_anim = 1;
                return false;
            }
        } else if (cur == 0x158) {
            t->m_pAnim->speed = 3.0f;
        }
    }
    if (!t->m_pAnim) {
        if (!g_interiorMan.AreAnimsLoaded(0))
            goto tail;
        if (t->anim_ended_id == -1) {
            if (!t->m_sitInChairInstantly) {
                t->m_pAnim = CAnimManager::BlendAnimation(ped->m_rwObject, 0x54, 0x157, 4.0f);
                t->m_pAnim->SetFinishCallback(SitInChairAnimFinishCB, this);
                goto tail;
            }
        } else if (t->anim_ended_id != 0x157) {
            goto tail;
        }
        if (t->m_getOutOfChairInterval >= 0) {
            t->sit_timer.start = gTimeMs;
            t->sit_timer.length = t->m_getOutOfChairInterval;
            t->sit_timer.set = 1;
        }
        t->m_pAnim = CAnimManager::BlendAnimation(ped->m_rwObject, 0x54, 0x159, 1000.0f);
        t->m_pAnim->SetFinishCallback(SitInChairAnimFinishCB, this);
        t->follow_up_anim = 1;
        goto tail;
    }
    if (t->follow_up_anim) {
        CVector pos = ped->m_matrix ? ped->m_matrix->pos : *ped->m_placement.GetPos();
        float z = pos.z;
        CVector tmp;
        if (cur == 0x159) {
            pos = *MultiplyMatrixWithVector(&tmp, ped->m_matrix, (CVector*)gAnimOffsets_ca6430[3]);
            float cur = ped->m_fCurrentRotation;
            float h = LimitAngle((float)(cur + 3.1415927410125732));
            ped->m_fAimingRotation = h;
            ped->m_fCurrentRotation = h;
            if (ped->m_matrix)
                ped->m_matrix->SetRotateZOnly(h);
            else
                ped->m_placement.heading = h;
        } else if (cur == 0x158) {
            pos = *MultiplyMatrixWithVector(&tmp, ped->m_matrix, (CVector*)gAnimOffsets_ca6430[3]);
        }
        pos.z = z;
        ped->SetPosnV(&pos);
        t->follow_up_anim = 0;
    }
    if (t->sit_timer.IsOutOfTime() && t->m_pAnim->animId != 0x158) {
        t->m_pAnim->SetDeleteCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
        t->m_pAnim = CAnimManager::BlendAnimation(ped->m_rwObject, 0x54, 0x158, 1000.0f);
        t->m_pAnim->SetFinishCallback(SitInChairAnimFinishCB, this);
        t->follow_up_anim = 1;
    }
    if (t->m_pAnim->animId == 0x157)
        AlignToInfo_6a2850(ped, &t->m_pInteriorInfo);
tail:
    // sitting (0x159): now and then the ped says something to a nearby object (speech through the IK manager)
    if (t->m_pAnim && t->m_pAnim->animId == 0x159) {
#ifdef GTA_PORT
        // Port: per-frame chance, rolled on 30 fps ticks only (docs/fps T10).
        if (!gIkMgr.IsLooking(ped) && Port30Tick() && RandomRange(0, 1000) > 0x3d4) {
#else
        if (!gIkMgr.IsLooking(ped) && RandomRange(0, 1000) > 0x3d4) {
#endif
            InteriorGroup_c* node = g_interiorMan.GetPedsInteriorGroup(ped);
            if (node) {
                InteriorInfo_t* found = 0;
                Interior_c* a = 0;
                float c;
                CVector& pp = *PLACEABLE_POS(ped);
                FindClosestInteriorInfoFn findClosest = (FindClosestInteriorInfoFn)&InteriorGroup_c::FindClosestInteriorInfo;
                (node->*findClosest)(0, pp, 10.0f, &found, &a, &c);
                if (found) {
                    int time = RandomRange(10000, 20000);
                    gIkMgr.LookAt("TaskSitInChair", ped, 0, time, -1, &found->pos, false, 0.25f, 500, 3, 0);
                    return false;
                }
            }
        }
    } else if (gIkMgr.IsLooking(ped)) {
        gIkMgr.AbortLookAt(ped, 0xfa);
    }
    return false;
}

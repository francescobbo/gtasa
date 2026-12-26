// Boundary: unproven: named by content (get-up tasks, 0x6a35d0-0x6a39d0). The file also holds jump and climb blocks at 0x6a5220-0x6abda0 (one object with the get-up code: their Clone and ctor calls need the same translation unit).
// 0x6a35d0-0x6a39d6: trivial virtual overrides.
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "events/EventClasses.h"
#include "Task.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskPlaceholders.h"
#include "Entity.h"
#include "Ped.h"
#include "Event.h"
#include <new>
#include "Timer.h"


// This unit inlines these ctors (0x6a3e00, 0x6a4140, 0x6a43f0, 0x6a5760 are their out-of-line copies, in other units): it saw inline definitions, theirs a declaration only.
inline CTaskComplexFallAndGetUp::CTaskComplexFallAndGetUp(int a0, int a1, int a2) {
    m_nFallAnimId = a0;
    m_nFallAnimGroup = a1;
    m_nFallDownTime = a2;
}
inline CTaskComplexInAirAndLand::CTaskComplexInAirAndLand(char a0, char a1) {
    m_bUsingJumpGlide = a0;
    m_bUsingFallGlide = a1;
    m_bInvalidClimb = 0;
}
inline CTaskComplexJump::CTaskComplexJump(int a0) {
    m_ForceClimb = a0;
    m_UsePlayerLaunchForce = 0;
}

// 0x6a35d0
CTaskSimpleGetUp::CTaskSimpleGetUp() {
    anim_dropped = 0;
    anim_finished = 0;
    field_c = 0;
}

// 0x6a35f0
int CTaskSimpleGetUp::GetTaskType() { return 205; }

// 0x6a3600
CTaskSimpleGetUp::~CTaskSimpleGetUp() {
    if (field_c) {
        field_c->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
    }
}

// 0x6a3660
bool CTaskSimpleGetUp::MakeAbortable(CPed* ped, int b, CEvent* c) {
    if (b == 2) {
        if (field_c) field_c->blendDelta = -1000.0f;
        ped->m_nFourthPedFlags &= 0xfffffff7;
        return true;
    }
    if (b != 1) goto ret_false;
    {
        bool bVar3 = false; // the get-up anim is due to be cut
        // volatile keeps this flag in memory (not a globreg): the original's register allocation needs it
        volatile bool bVar4 = false; // the event says the ped is already down
        if (c) {
            if (c->GetEventType() == 9) {
                CEventDamage* ed = (CEventDamage*)c; // event type 9 = EVENT_DAMAGE
                if (ed->response.field_8 && ed->m_bAddToEventGroup) {
                    bVar4 = true;
                } else {
                    double t1 = (float)(gTimeMs - ed->m_nStartTime);
                    if ((float)GetTimeElapsedInMilliseconds() * 3.0 < t1)
                        bVar3 = true;
                }
            } else {
                if (c->GetEventPriority() < 0x3d) goto ret_false;
            }
        }
        if (field_c == 0 || bVar3) {
            if (anim_dropped == 0 && !const_cast<bool&>(bVar4)) goto ret_false;
        } else {
            field_c->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
            field_c = 0;
            anim_dropped = 1;
            anim_finished = 1;
        }
        ped->m_nFourthPedFlags &= 0xfffffff7;
        return true;
    }
ret_false:
    return false;
}

// the get-up anim's finish callback: faded out and dropped, both flags set
// 0x6a3770
void FinishAnimGetUpCB(CAnimBlendAssociation* assoc, void* data) {
    CTaskSimpleGetUp* t = (CTaskSimpleGetUp*)data;
    t->anim_finished = 1;
    t->field_c->blendDelta = -1000.0f;
    t->field_c = 0;
    t->anim_dropped = 1;
}

// 0x6a37a0
CTaskComplexGetUpAndStandStill::CTaskComplexGetUpAndStandStill() {}

// 0x6a37c0
int CTaskComplexGetUpAndStandStill::GetTaskType() { return 206; }

// the sub task by type id: 0xcb a stand-still, 0xcd a get-up (this is not read)
// The original wraps the body in an SEH frame (local cleanup on throw); not reproduced yet.
// 0x6a37e0
CTask* CTaskComplexGetUpAndStandStill::CreateSubTask(int type) {
    CTask* pSubTask = 0;
    switch (type) {
        case 0xcd:
            pSubTask = new CTaskSimpleGetUp();
            break;
        case 0xcb:
            pSubTask = new CTaskSimpleStandStill(0, false, false, 8.0f);
            break;
        case 0x516:
            pSubTask = 0;
            break;
    }
    return pSubTask;
}

static inline CTask* CreateSubTaskNew(int type) {
    if (type == 0xcb)
        return new CTaskSimpleStandStill(0, 0, 0, 8.0f);
    return 0;
}

// after a finished get-up (its +0x8): a stand-still
// 0x6a38b0
CTask* CTaskComplexGetUpAndStandStill::CreateNextSubTask(CPed* p) {
    CTask* next = 0;
    switch (m_pSubTask->GetTaskType()) {
        case 0xcb:
            next = CreateSubTaskNew(0);
            break;
        case 0xcd: {
            CTaskSimpleGetUp* sub = (CTaskSimpleGetUp*)m_pSubTask;
            if (sub->anim_dropped)
                next = CreateSubTaskNew(0xcb);
            else
                next = CreateSubTaskNew(0);
            break;
        }
    }
    return next;
}

// 0x6a3960
CTask* CTaskComplexGetUpAndStandStill::CreateFirstSubTask(CPed* p) { return new CTaskSimpleGetUp(); }

// 0x6a39d0
CTask* CTaskComplexGetUpAndStandStill::ControlSubTask(CPed* p) { return m_pSubTask; }

// 0x6a5740
void FinishAnimLaunchCB(CAnimBlendAssociation* a0, void* d) {
    CTaskSimpleJump* p1 = (CTaskSimpleJump*)d;
    p1->m_pAnim = 0;
    p1->m_bIsFinished = 1;
}

// 0x6a8300 target: ??_GCTaskSimpleGetUp@@UAEPAXI@Z

// 0x6a85f0 target: ??_GCTaskComplexGetUpAndStandStill@@UAEPAXI@Z

// 0x6a5220
CTaskSimpleJump::~CTaskSimpleJump() {
    CAnimBlendAssociation* assoc = this->m_pAnim;
    if (assoc) {
        assoc->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
    }
    CEntity* ref = this->m_pClimbEntity;
    if (ref) {
        ref->CleanUpOldReference(&m_pClimbEntity);
    }
}

// 0x6a57b0
bool CTaskComplexJump::MakeAbortable(CPed* a, int b, CEvent* c) {
    if (b == 1 && c) {
        CEvent* ev = c;
        if (ev->GetEventType() == 9) {
            if (((CEventDamage*)c)->m_weaponType == 0x36 && ((CEventDamage*)c)->response.field_8 && ((CEventDamage*)c)->m_bAddToEventGroup) {
                a->m_nPedFlags &= 0xfffff9ff;
                return true;
            }
        } else if (ev->GetEventType() == 10) {
            a->m_nPedFlags &= 0xfffff9ff;
            return true;
        }
    }
    bool r = m_pSubTask->MakeAbortable(a, b, c);
    if (r == 1) {
        a->m_nPedFlags &= 0xfffff9ff;
    }
    return r;
}

// 0x6a58f0
CTaskSimpleClimb::~CTaskSimpleClimb() {
    if (m_ClimbEntity) m_ClimbEntity->CleanUpOldReference(&m_ClimbEntity);
    if (m_Anim) {
        m_Anim->SetDeleteCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
        m_Anim = 0;
    }
}

// 0x6a5a30
void CTaskSimpleClimb::StartSpeech(CPed* ped) {
    if (ped->IsPlayer()) {
        switch ((signed char)m_HeightForAnim) {
        case 3:
            ped->Say((short)0x163, 0, 1.0f, 0, 0, 0);
            break;
        case 2:
            ped->Say((short)0x162, 0, 1.0f, 0, 0, 0);
            break;
        }
    }
}

// 0x6a7ca0
CTask* CTaskSimpleGetUp::Clone() { return new CTaskSimpleGetUp(); }

// 0x6a7d10
CTask* CTaskComplexGetUpAndStandStill::Clone() { return new CTaskComplexGetUpAndStandStill(); }

// 0x6a7de0
CTask* CTaskComplexFallAndGetUp::Clone() { return new CTaskComplexFallAndGetUp(m_nFallAnimId, m_nFallAnimGroup, m_nFallDownTime); }

// 0x6a7ec0
CTask* CTaskComplexInAirAndLand::Clone() { return new CTaskComplexInAirAndLand(m_bUsingJumpGlide != 0, m_bUsingFallGlide != 0); }

// 0x6a8150
CTask* CTaskComplexJump::Clone() {
    CTaskComplexJump* p = new CTaskComplexJump(m_ForceClimb);
    p->m_UsePlayerLaunchForce = m_UsePlayerLaunchForce; // sic: when the allocation fails the original stores to address 0x10
    return p;
}

// 0x6a9260 target: ??_GCTaskSimpleJump@@UAEPAXI@Z
// (deleting dtor: compiler-generated from ~CTaskSimpleJump; no body here)

// 0x6abda0
CTask* CTaskComplexJump::CreateFirstSubTask(CPed* p) {
    CTaskSimpleJump* r = new CTaskSimpleJump(m_ForceClimb == 1);
    if (m_UsePlayerLaunchForce != 0 || IsInPedGroup(p)) r->m_bHighJump = 1;
    return r;
}

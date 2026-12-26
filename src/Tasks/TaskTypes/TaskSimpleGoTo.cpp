// 0x691060-0x69140b: trivial virtual overrides
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "Common.h"
#include "Pad.h"
#include "Task.h"
#include "IkMgr.h"
#include <math.h>
#include "tasks/TaskSimpleClasses.h"
#include "Ped.h"
#include "PedIntelligence.h"
#include "Vector.h"
#include "tasks/TaskComplexClasses.h"
#include "Vehicle.h"
#include "SimpleBikeAI.h"
#include "TaskComplexWander.h"
// the IK manager at 0xca21e0 (class in Ragdoll/IkMgr.cpp)


// 0x691060 target: ??0CTaskSimpleGoTo@@QAE@HPAUCVector@@M@Z

// 0x6910a0 target: ??1CTaskSimpleGoTo@@UAE@XZ
CTaskSimpleGoTo::~CTaskSimpleGoTo() {}

// 0x6910b0
bool CTaskSimpleGoTo::HasCircledTarget(CPed* ped) {
    CVector p = *PLACEABLE_POS(ped);
    if ((ped->m_nFourthPedFlags & 0x40) || fabsf(p.z - m_vecTargetPoint.z) < 2.0f) {
        if (p.x < m_vecTargetPoint.x)
            m_GoToFlags |= 1;
        else if (p.x > m_vecTargetPoint.x)
            m_GoToFlags |= 2;
        if (p.y < m_vecTargetPoint.y)
            m_GoToFlags |= 4;
        else if (p.y > m_vecTargetPoint.y)
            m_GoToFlags |= 8;
        if ((m_GoToFlags & 0xf) == 0xf)
            return true;
    }
    return false;
}

// 0x691170
void CTaskSimpleGoTo::LookBeyondTarget(CPed* ped) {
    CPad* pad = CPad::GetPad(0);
    if (!((CEntity*)ped)->IsOnScreen() || (m_GoToFlags & 0x10) || gIkMgr.GetLookAtEntity(ped))
        return;
    if (ped->GetIntelligence()->GetTaskManager()->GetTaskSecondary(5))
        return;
    if (ped == (CPed*)FindPlayerPed(-1) && !pad->DisablePlayerControls)
        return;
    if (m_Parent && (m_Parent->GetTaskType() == 0x395 || m_Parent->GetTaskType() == 0x3ab))
        return;
    CVector d = m_vecTargetPoint - *PLACEABLE_POS(ped);
    if (d.MagnitudeSqr() > 9.0f) {
        d.Normalise();
        float dot = DotProduct(d, ped->GetMatrixRef().up);
        if (dot < g_PedIkDiffDot) {
            CVector at = m_vecTargetPoint;
            at.z = PLACEABLE_POS(ped)->z;
            at += d * 2.0f;
            at.z += 0.61f;
            CVector offset = at;
            gIkMgr.LookAt("TaskGoTo", ped, 0, 5000, -1, &offset, 0, 0.25f, 500, 3, 0);
            m_GoToFlags |= 0x10;
        }
    }
}

// 0x691350
void CTaskSimpleGoTo::AbortLook(CPed* ped) {
    if ((m_GoToFlags & 0x10) && gIkMgr.IsLooking(ped))
        gIkMgr.AbortLookAt(ped, 0xfa);
}

// 0x691390
CTaskSimpleGoToPoint::CTaskSimpleGoToPoint(int moveState, CVector* target, float radius, bool a3, bool a4)
    : CTaskSimpleGoTo(moveState, target, radius) {
    bit0 = a3;
    bit1 = 0;
    bit2 = 0;
    bit3 = a4;
    bit4 = 0;
}

// 0x6913f0
int CTaskSimpleGoToPoint::GetTaskType() { return 900; }

// CTaskSimpleGoToPoint's dtor (CTaskSimpleGoTo's body inlined; the local in 0x616820 calls it)

// 0x691400
CTaskSimpleGoToPoint::~CTaskSimpleGoToPoint() {}

// 0x691410
bool CTaskSimpleGoToPoint::MakeAbortable(CPed* a, int b, CEvent* c) {
    CPed* ped = a;
    AbortLook(ped);
    if (b != 1) {
        if (b != 2) {
            bit1 = 1;
            return false;
        }
        CTaskSimpleStandStill s(0, 0, 0, 8.0f);
        s.ProcessPed(ped);
    }
    return true;
}

// 0x697290 target: ??_GCTaskSimpleGoToPoint@@UAEPAXI@Z

// Boundary: unproven: objmap low confidence; named by content (CPatrolRoute, CPointRoute, CNodeRoute and PointInfo methods).
#include <stddef.h> // intptr_t
#include "Vector.h"
#include <string.h>
#include "Ped.h"
#include "PointRoute.h"
#include "PatrolRoute.h"
#include "tasks/TaskComplexClasses.h"
#include "PathNode.h"
#include "UnidentifiedObjects.h"
#include "Vector2D.h"
#include "tasks/TaskSimpleClasses.h"
// 0x690941-0x690ff0: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.



// 0x690950
CVector2D* CVector2D::Func_690950(const CVector2D* v) {
    x = v->x;
    y = v->y;
    return this;
}

// 0x690970
void CPathNode::CopyPosition(CVector* out) {
    *out = CVector(field_8 * 0.125, field_a * 0.125, field_c * 0.125);
}

// 0x690ae0
char* CPatrolRoute::PointInfo::GetName() { return name; }

// 0x690af0
char* CPatrolRoute::PointInfo::GetName2() { return name2; }

// 0x690a80
bool CPatrolRoute::PointInfo::Func_690a80(const PointInfo* a0) { return (unsigned char)Equals(a0) == 0; }

// 0x690b40
unsigned char CTaskSimpleGoTo::GetTargetSideFlags() {
    // Two statements only to match: `return m_GoToFlags & 0xf` widens to EAX (movzx / and eax); the original
    // reads a 4-bit field (mov al / and al, 0xf), which m_GoToFlags is not declared as yet.
    unsigned char f = m_GoToFlags;
    f &= 0xf;
    return f;
}

// 0x690b30
void CTaskSimpleGoTo::SetMoveState(int moveState) { move_state = moveState; }

// 0x690b50
void CTaskSimpleGoTo::SetTargetSideFlags(unsigned char flags) { m_GoToFlags = (m_GoToFlags & 0xf0) | (flags & 0xf); }

// 0x690b80
void CPositionRecord_690941::Func_690b80(float a0, float a1, float a2, char a3) {
    if (a3 || field_8 != a0 || field_c != a1 || field_10 != a2) {
        field_8 = a0;
        field_c = a1;
        field_10 = a2;
    }
}

// 0x690d90
bool CPointRoute::Func_690d90(const CPointRoute* a0) { return Equals_690d20(a0) == 0; }

// 0x690ee0
bool CPatrolRoute::Func_690ee0(CPatrolRoute* a0) { return Equals(a0) == 0; }

// 0x690f40
int CPatrolRoute::Func_690f40() { return count; }

// 0x690f00
CVector* CPatrolRoute::Func_690f00(int a0) { return &points[a0]; }

// 0x690f20
CPatrolRoute::PointInfo* CPatrolRoute::Func_690f20(int a0) { return &pairs[a0]; }

// 0x690f70
int CNodeRoute::Func_690f70() { return count; }

// 0x690f60
unsigned* CNodeRoute::Func_690f60(int a0) { return &nodes[a0]; }

// 0x690f80
void CNodeRoute::SetSize(int size) {
    if (size <= 8) {
        count = size;
    }
}

// ---- bulk pass (agent 10): the rest of the row on the real classes

// 0x6909d0
float CPed::GetAimingRotation() { return m_fAimingRotation; }

// 0x6909e0
void CPed::SetHeadingChangeRate(float v) { m_fHeadingChangeRate = v; }

// 0x6909f0
float CPed::GetHeadingChangeRate() { return m_fHeadingChangeRate; }

// 0x690a00
int CPatrolRoute::PointInfo::Equals(const PointInfo* o) {
    if (strcmp(name, o->name) == 0 && strcmp(name2, o->name2) == 0)
        return true;
    return false;
}

// 0x690aa0
bool CPatrolRoute::PointInfo::IsEmpty() { return strcmp(name, "") == 0; }

// same as the ctor's check (0x691f50): a new target unless unchanged and not forced
// 0x690be0
void CTaskComplexGoToPointAiming::SetTarget(CVector* p, float r, float r2, bool force) {
    if (force || m_movePos.x != p->x || m_movePos.y != p->y || m_movePos.z != p->z || m_moveTargetRadius != r || m_slowDownDistance != r2) {
        m_movePos = *p;
        m_moveTargetRadius = r;
        m_newTargetSet |= 1;
        m_slowDownDistance = r2;
    }
}

// 0x690c70
void CTaskComplexGoToPointAndStandStillAndAchieveHeading::SetTarget(CVector* p, float radius, float heading,
                                                                    float a, float b, bool force) {
    if (force || m_TargetPos.x != p->x || m_TargetPos.y != p->y || m_TargetPos.z != p->z || m_Radius != radius || m_Angle != heading || m_ChangeRateMult != a || m_MaxHeading != b) {
        m_TargetPos = *p;
        m_Radius = radius;
        m_HasNewTarget |= 1;
        m_Angle = heading;
        m_ChangeRateMult = a;
        m_MaxHeading = b;
    }
}

// 0x690d20
bool CPointRoute::Equals_690d20(const CPointRoute* o) {
    if (count != o->count)
        return false;
    for (int i = 0; i < count; i++) {
        if (points[i].x != o->points[i].x || points[i].y != o->points[i].y || points[i].z != o->points[i].z)
            return false;
    }
    return true;
}

// 0x690db0
void CPointRoute::Reverse_690db0() {
    for (int i = 0, j = count - 1; i < j; i++, j--) {
        CVector t = points[i];
        points[i] = points[j];
        points[j] = t;
    }
}

// The dtor is inline in the class (PatrolRoute.h; the pairs' eh vector dtor). The original has an out-of-line copy
// here (??_G in TaskComplexWander.cpp has it inlined), which this emits (inline_depth(0): no inlining into it).
#pragma inline_depth(0)
// 0x690e10 target: ??1CPatrolRoute@@QAE@XZ
void gta_emit_CPatrolRoute_dtor(CPatrolRoute* r) { r->~CPatrolRoute(); }
#pragma inline_depth()

// 0x690e30
bool CPatrolRoute::Equals(CPatrolRoute* o) {
    int n = count;
    if (n != o->count)
        return false;
    for (int i = 0; i < n; i++) {
        if (points[i].x != o->points[i].x || points[i].y != o->points[i].y || points[i].z != o->points[i].z)
            return false;
        if (!pairs[i].Equals(&o->pairs[i]))
            return false;
    }
    return true;
}

// 0x690fa0
void CNodeRoute::Reverse_690fa0() {
    for (int i = 0, j = count - 1; i < j; i++, j--) {
        unsigned t = nodes[i];
        nodes[i] = nodes[j];
        nodes[j] = t;
    }
}

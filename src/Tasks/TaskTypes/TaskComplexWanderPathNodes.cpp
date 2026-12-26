// Boundary: unproven: sits inside the CTaskComplexWander address run (TaskComplexWander.cpp holds the rest); named by content (path-node helpers).
// 0x693738-0x6939c0: trivial functions.
#include "Ped.h"
#include "PathFind.h"
#include "PathNode.h"
#include "tasks/TaskComplexClasses.h"
#include "Timer.h"
#include "tasks/TaskTimer.h"
#include "WanderView.h"
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.

// 0x693740
int CTaskComplexWander::ValidNodes() {
    if (field_1c != 65535) {
        if (field_18 != 65535) {
            if (field_1c == field_18 && (short)(node >> 16) == (short)(lastNode >> 16)) {
                return 0;
            }
            return 1;
        }
    }
    return 0;
}

// the point at the node, 1 above (CTaskComplexWander; this unused)
// 0x693780
void CTaskComplexWander::ComputeTargetPos(CPed* ped, CVector* out, int* node) {
    CVector tmp;
    *out = *gPaths.TakeWidthIntoAccountForWandering(&tmp, *node, ped->m_randomSeed);
    out->z = out->z + 1.0;
}



// 0x6937d0
// the timer at +0x28 of the gang wander task (start, length, set, reset: the layout of CTaskTimerData, tasks/TaskTimer.h);
// ecx is the task itself, so this is a member of the only class that has the timer there and whose type
// (GetWanderType 4) the one caller tests (TaskComplexGangLeader.cpp)
bool CTaskComplexWanderGang::HasWanderTimerExpired() {
    // the CTaskTimer member's inline IsOutOfTime gives the original's setbe/test
    if (m_timer.IsOutOfTime())
        return true;
    return false;
}

static __forceinline float WanderNodeDistanceSquared_693(unsigned short area, unsigned short node, const CVector& ped) {
    if (area == 0xffff || !gPaths.m_pPathNodes[area])
        return 999999.0f;
    CPathNode* n = gPaths.m_pPathNodes[area] + node;
    CVector delta = CVector(n->field_8 * 0.125f - ped.x, n->field_a * 0.125f - ped.y,
                     n->field_c * 0.125f - ped.z);
    return delta.z * delta.z + delta.x * delta.x + delta.y * delta.y;
}

// 0x693810
float CTaskComplexWander::GetDistSqOfClosestPathNodeToPed(CPed* ped) {
    const CVector& pos = ped->m_matrix ? ped->m_matrix->pos : *ped->m_placement.GetPos();
    float next = WanderNodeDistanceSquared_693(field_1c, (unsigned short)(node >> 16), pos);
    float previous = WanderNodeDistanceSquared_693(field_18, (unsigned short)(lastNode >> 16), pos);
    return next <= previous ? next : previous;
}

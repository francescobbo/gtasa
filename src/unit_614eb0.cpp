// Group event responses in the 0x614eb0–0x617381 range.
#include "PedGroup.h"
#include "Placeable.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexSeekEntity.h"
#include <stdlib.h>

static const CVector& GroupPedPosition_6159(CPed* ped) {
    return ped->m_matrix ? ped->m_matrix->pos : *(CVector*)&ped->m_placement;
}

// every follower seeks p (50 s, retarget each 1 s, radius 7.5); the original also builds an unused
// CTaskSimpleNone each time (sic)
// 0x615730
CTaskAllocator* Func_615730(CEvent* e, CPedGroup* group, CPed* p) {
    CPedGroupIntelligence* intel = &group->intel;
    for (int i = 0; i < 7; ++i) {
        CPed* member = group->membership.members[i];
        if (member) {
            CTaskComplexSeekEntityStandard task(p, 50000, 1000, 7.5f, 2.0f, 2.0f, true, true);
            CTaskSimpleNone unused;
            intel->SetTask_612fe0(member, &task, intel->pairs_c, -1, false);
        }
    }
    return 0;
}

// 0x615940
CTaskAllocator* Func_615940(CPedGroup* group, CPed* target, CPed*, int time, int variation) {
    CPed* leader = group->membership.leader;
    if (!target || !leader)
        return 0;
    const CVector& lead = GroupPedPosition_6159(leader);
    const CVector& other = GroupPedPosition_6159(target);
    float dx = other.x - lead.x;
    float dy = other.y - lead.y;
    float dz = other.z - lead.z;
    float distanceSquared = dy * dy + dx * dx + dz * dz;
    if (distanceSquared > 64.0f)
        return 0;

    for (int i = 0; i < 8; ++i) {
        CPed* member = i < 7 ? group->membership.members[i] : group->membership.leader;
        if (!member)
            continue;
        float random = (float)((unsigned short)rand() * 0.000030517578125);
        int duration = (int)(random * (variation * 2)) - variation + time;
        CTaskComplexStareAtPed task(group, target, duration);
        CTaskSimpleNone unused;
        group->intel.SetTask_612fe0(member, &task, group->intel.pairs_c, -1, false);
    }
    return 0;
}

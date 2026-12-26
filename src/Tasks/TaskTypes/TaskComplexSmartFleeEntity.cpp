// Boundary: unproven: the original calls 0x6843c0 (CTaskComplexSmartFleeEntity::CreateSubTask) from 0x684570 (CTaskComplexSmartFleeEntity::CreateFirstSubTask); it is a separate object from TaskComplexFlee.cpp (found by inlining trial).
#include "Task.h"
#include "FleeRandom.h"
#include "Ped.h"
#include "Entity.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskSimpleClasses.h"

// 0x6843c0
CTask* CTaskComplexSmartFleeEntity::CreateSubTask(int type) {
    switch (type) {
        case 203:
            return new CTaskSimpleStandStill(RandomUpTo_682(50.0), false, false, 8.0f);
        case 910: {
            field_34 = gTimeMs;
            field_38 = m_posCheckPeriod;
            field_3c = 1;
            CEntity* e = m_fleeFrom;
            m_pos = e->m_matrix ? e->m_matrix->pos : *e->m_placement.GetPos();
            return new CTaskComplexSmartFleePoint(&m_pos, m_pedScream, m_safeDistance, m_time);
        }
        case 1302:
            return 0;
    }
    return 0;
}

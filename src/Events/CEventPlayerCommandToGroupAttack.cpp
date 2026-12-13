// Boundary: CEventPlayerCommandToGroupAttack / CEventEscalator overrides at 0x4b9f30-0x4b9fe0; own file because merging into CEventPlayerCommandToGroup.cpp lost the match.
// units.txt row 0x4b9f25-0x4ba010: CEventPlayerCommandToGroupAttack / CEventEscalator overrides.
#include "Event.h"
#include "DataGlobals.h"
#include "EventEditableResponse.h"
#include "events/EventClasses.h"
#include "Ped.h"
#include "PedGroup.h"


// 0x4b9f30
bool CEventPlayerCommandToGroupAttack::AffectsPedGroup(CPedGroup* group) {
    if (!CEventPlayerCommandToGroup::AffectsPedGroup(group))
        return false;
    CPedGroupMembership* m = &group->membership;
    for (int i = 0; i < 7; i++) {
        CPed* p = m->GetMember(i);
        if (p && !(p->m_nThirdPedFlags & 0x20))
            return true;
    }
    return false;
}

// 0x4b9f80
bool CEventEscalator::AffectsPed(void* p) {
    CPed* ped = (CPed*)p;
    if (!ped->IsAlive())
        return false;
    if (ped->IsPlayer())
        return false;
    CEntity* e = ped->m_pContactEntity;
    return e && (e->m_modelIndex == gModelId_93fefc || e->m_modelIndex == gModelId_93ff00);
}

// 0x4b9fe0
bool CEventEscalator::TakesPriorityOver(CEvent* other) {
    if (other->GetEventType() == GetEventType())
        return false;
    return true;
}

// units.txt row 0x4b9f25-0x4ba010: CEventPlayerCommandToGroupAttack / CEventEscalator overrides.
#include "Event.h"
#include "EventEditableResponse.h"
#include "events/EventClasses.h"
#include "Ped.h"
#include "PedGroup.h"

extern unsigned short gModelId_93fefc; // 0x93fefc (escalator model ids)
extern unsigned short gModelId_93ff00; // 0x93ff00

// 0x4b9f30
bool CEventPlayerCommandToGroupAttack::AffectsPedGroup(void* group) {
    if (!CEventPlayerCommandToGroup::AffectsPedGroup(group))
        return false;
    CPedGroupMembership* m = &((CPedGroup*)group)->membership;
    for (int i = 0; i < 7; i++) {
        CPed* p = m->GetMember(i);
        if (p && !(p->field_474 & 0x20))
            return true;
    }
    return false;
}

// 0x4b9f80
bool CEventEscalator::AffectsPed(void* p) {
    CPed* ped = (CPed*)p;
    if (!ped->IsAlive() || ped->IsPlayer())
        return false;
    CEntity* e = (CEntity*)ped->field_584;
    if (e) {
        int mi = e->m_modelIndex;
        if (mi == gModelId_93fefc || mi == gModelId_93ff00)
            return true;
    }
    return false;
}

// 0x4b9fe0
bool CEventEscalator::TakesPriorityOver(CEvent* other) { return other->GetEventType() != GetEventType(); }

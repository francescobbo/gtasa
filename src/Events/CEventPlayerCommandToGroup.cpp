// 0x4b9dc0-0x4b9f25: trivial virtual overrides.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#define CEVENT_EDITABLE_CTOR_INLINE // base initialization inlined in this unit
#include "Event.h"
#include "EventEditableResponse.h"
#include "events/EventClasses.h"
#include "Ped.h"
#include "PedGroup.h"

// 0x4b9dc0
CEventPlayerCommandToGroup::CEventPlayerCommandToGroup(int cmd, CPed* target) : field_14(cmd), field_18(target) {
    if (field_18)
        field_18->RegisterReference((CEntity**)&field_18);
}

// 0x4b9e30
int CEventPlayerCommandToGroup::GetLifeTime() { return 0; }

// 0x4b9e40
bool CEventPlayerCommandToGroup::AffectsPed(void* p) { return false; }

// 0x4b9e50
CEntity* CEventPlayerCommandToGroup::GetSourceEntity() { return field_18; }

// 0x4b9e60
CEventPlayerCommandToGroup::~CEventPlayerCommandToGroup() {
    if (field_18)
        field_18->CleanUpOldReference((CEntity**)&field_18);
}

// 0x4b9ec0
bool CEventPlayerCommandToGroup::AffectsPedGroup(CPedGroup* group) {
    CPedGroupMembership* m = &group->membership;
    CPed* leader = m->GetLeader();
    if (!leader || !leader->IsPlayer())
        return false;
    for (int i = 0; i < 7; i++) {
        CPed* p = m->GetMember(i);
        if (p && p->m_areaCode != leader->m_areaCode)
            return false;
    }
    return true;
}

// 0x4b9f20
bool CEventPlayerCommandToGroup::TakesPriorityOver(CEvent* other) { return true; }

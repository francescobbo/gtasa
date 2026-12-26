// 0x4b9b80-0x4b9d80: trivial virtual overrides
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "Event.h"
#include "EventEditableResponse.h"
#include "events/EventClasses.h"
#include "Ped.h"
#include "PedIntelligence.h"
#include "tasks/TaskComplexClasses.h"
#include "EventHandler.h"

// 0x4b9b80
CEventAreaCodes::CEventAreaCodes(CPed* ped) : field_c(ped) {
    if (field_c)
        field_c->RegisterReference((CEntity**)&field_c);
}

// 0x4b9be0
int CEventAreaCodes::GetEventType() { return 67; }

// 0x4b9bf0
int CEventAreaCodes::GetLifeTime() { return 0; }

// 0x4b9c00
CEventAreaCodes::~CEventAreaCodes() {
    if (field_c)
        field_c->CleanUpOldReference((CEntity**)&field_c);
}

// 0x4b9c60
bool CEventAreaCodes::AffectsPed(void* p) {
    CPed* ped = (CPed*)p;
    if (!field_c)
        return false;
    CPed* target = 0;
    CTask* t = ped->GetIntelligence()->GetTaskManager()->FindActiveTaskByType(1000);
    if (t) {
        target = ((CTaskComplexKillPedOnFoot*)t)->m_PedToKill;
        if (target != field_c) {
            t = ped->GetIntelligence()->GetTaskManager()->FindActiveTaskByType(0x44d);
            if (t)
                target = ((CTaskComplexArrestPed*)t)->m_PedToArrest;
        }
    }
    if (target != field_c)
        return false;
    if (field_c->GetIntelligence()->FindTaskInAnySlot(0x3a4))
        return true;
    CEntity* v = ped->m_pContactEntity;
    if (v) {
        CEntity* v2 = field_c->m_pContactEntity;
        if (v2 && v->m_areaCode == v2->m_areaCode)
            return false;
    }
    if (!field_c->IsAlive())
        return false;
    if (!ped->IsAlive())
        return false;
    v = ped->m_pContactEntity;
    if (v && v->m_areaCode == 13)
        return false;
    v = field_c->m_pContactEntity;
    if (v && v->m_areaCode == 13)
        return false;
    return true;
}

// 0x4b9d40
bool CEventAreaCodes::TakesPriorityOver(CEvent* p0) {
    if ((char)CEventHandler::IsTemporaryEvent(p0)) {
        return true;
    }
    int r0 = p0->GetEventPriority();
    return GetEventPriority() >= r0;
}

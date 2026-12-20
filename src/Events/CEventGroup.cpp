#include "Task.h"
#include "EventEditableResponse.h"
#include "PedGroup.h"
#include "events/EventClasses.h"
#include "PedIntelligence.h"
#include "Ped.h"
#include "EventGroup.h"
// units.txt row 0x4b2a30-0x4b31b9: CEventGroup (RTTI, vtable 0x8a4500).

extern float Func_4b37b0(float a, float b); // 0x4b37b0

// 0x4b2a30
CEventGroup::CEventGroup(CPed* ped) : m_pPed((void*)ped), m_count(0) {
    for (int i = 0; i < 16; i++)
        m_events[i] = 0;
}

// deletes every event; optionally keeps the first type 0x20 event whose task is of type 0xf3
// 0x4b2a80
void CEventGroup::Flush(bool keep) {
    CEvent* kept = 0;
    if (keep)
        for (int i = 0; i < m_count; i++) {
            CEvent* e = m_events[i];
            if (e->GetEventType() == 0x20) {
                CTask* t = ((CEventScriptCommand*)e)->m_task; // type 0x20 is CEventScriptCommand
                if (t && t->GetTaskType() == 0xf3) {
                    kept = m_events[i];
                    m_events[i] = 0;
                    break;
                }
            }
        }
    for (int i = 0; i < m_count; i++) {
        if (m_events[i]) {
            delete m_events[i];
            m_events[i] = 0;
        }
    }
    m_count = 0;
    if (kept) {
        m_events[0] = kept;
        m_count = 1;
    }
}

// a clone of e joins the group (16 at most); with a ped, editable responses are worked out first
// (decision makers, group / vehicle copies) and the ped must accept the event (AffectsPed)
// 0x4b2b30
CEvent* CEventGroup::Add(CEvent* e, bool flag) {
    if (m_pPed) {
        bool keep = true;
        bool a = false, b = false, c = false;
        if (e->HasEditableResponse()) {
            CEventEditableResponse* r = (CEventEditableResponse*)e;
            a = r->ComputeResponseTaskOfType(m_pPed, 0x4b0);
            b = r->ComputeResponseTaskOfType(m_pPed, 0x6a4);
            c = r->ComputeResponseTaskOfType(m_pPed, 0x12c);
            r->ComputeResponseTaskType(m_pPed, 0);
            if (!r->WillRespond() && !(e->GetEventType() == 9 && r->m_bAddToEventGroup))
                keep = false;
        }
        if (!e->AffectsPed(m_pPed))
            goto reject;
        if (e->HasEditableResponse()) {
            CEventEditableResponse* r = (CEventEditableResponse*)e;
            if (a)
                r->InformGroup((CPed*)m_pPed);
            if (b && !(e->GetEventType() == 9 && ((CEventDamage*)e)->m_bStealthMode))
                r->InformRespectedFriends(m_pPed);
            if (c)
                r->TriggerLookAt((CPed*)m_pPed);
            r->InformVehicleOccupants((CPed*)m_pPed);
        }
        CPedIntelligence* pi = ((CPed*)m_pPed)->GetIntelligence();
        pi->RecordEventForScript(e->GetEventType(), e->GetEventPriority());
        if (!keep)
            goto reject;
    }
    if (m_count < 16) {
        CEvent* n = e->Clone();
        n->field_8 = flag;
        if (m_pPed)
            n->ReportCriminalEvent((CPed*)m_pPed);
        m_events[m_count] = n;
        m_count++;
        return n;
    }
reject:
    return 0;
}

// deletes the event if it is in the group (its slot becomes 0)
// 0x4b2cb0
void CEventGroup::Remove(CEvent* e) {
    if (!e)
        return;
    for (int i = 0; i < m_count; i++)
        if (m_events[i] == e) {
            m_events[i] = 0;
            delete e;
            return;
        }
}

// 0x4b2d00
bool CEventGroup::Func_4b2d00(CEvent* e) {
    if (!e)
        return true;
    for (int i = 0; i < m_count; i++) {
        CEvent* c = m_events[i];
        if (e->GetEventType() == c->GetEventType())
            return true;
    }
    return false;
}

// 0x4b2d70
CEvent* CEventGroup::GetEventOfType(int type) {
    CEvent* r = 0;
    for (int i = 0; i < m_count; i++) {
        if (type == m_events[i]->GetEventType()) {
            r = m_events[i];
            break;
        }
    }
    return r;
}

// 0x4b2de0
void CEventGroup::TickEvents() {
    for (int i = 0; i < m_count; i++)
        m_events[i]->field_4++;
}

// 0x4b2e00
void CEventGroup::Compact() {
    CEvent* kept[16];
    int n = 0;
    for (int i = 0; i < m_count; i++)
        if (m_events[i]) {
            kept[n++] = m_events[i];
            m_events[i] = 0;
        }
    m_count = n;
    for (int i = 0; i < m_count; i++)
        m_events[i] = kept[i];
}

// deletes events no longer valid for the ped (IsValid), with onlyScript also every non-0x20 event
// 0x4b2e60
void CEventGroup::RemoveInvalidEvents(bool onlyScript) {
    for (int i = 0; i < m_count; i++) {
        CEvent* e = m_events[i];
        if (e && (!(char)e->IsValid((CPed*)m_pPed) || (onlyScript && e->GetEventType() != 0x20))) {
            delete e;
            m_events[i] = 0;
        }
    }
}

// the highest-priority event the ped accepts (AffectsPed); among equals a later one wins unless type 0x20
// 0x4b2ee0
CEvent* CEventGroup::GetHighestPriorityEvent() {
    CEvent* best = 0;
    int bestPri = -1;
    for (int i = 0; i < m_count; i++) {
        CEvent* e = m_events[i];
        int pri = e->GetEventPriority();
        if (e->GetEventType() == 0x20) {
            if (pri > bestPri && m_events[i]->AffectsPed(m_pPed)) {
                best = e;
                bestPri = pri;
            }
        } else if (pri >= bestPri && m_events[i]->AffectsPed(m_pPed)) {
            bestPri = pri;
            best = e;
        }
    }
    return best;
}

// a script command event (0x20) whose task (+0x10) is of this type
// 0x4b2f70
bool CEventGroup::HasScriptCommandOfTaskType(int taskType) {
    bool found = false;
    for (int i = 0; i < m_count; i++) {
        if (m_events[i] && m_events[i]->GetEventType() == 0x20) {
            CEventScriptCommand* p = (CEventScriptCommand*)m_events[i];
            if (p->GetTask() && p->GetTask()->GetTaskType() == taskType) {
                found = true;
                break;
            }
        }
    }
    return found;
}

// 0x4b2fd0
void CEventGroup::AddToEventHandler(CPedGroup* group) {
    CPedGroupIntelligence* h = &group->intel;
    for (int i = 0; i < m_count; i++) {
        CEvent* c = m_events[i]->Clone();
        h->AddEvent(c);
        if (c)
            delete c;
    }
}

// 0x4b3030
float CEventGroup::Func_4b3030(CPed* entity, CVector* pos) {
    float total = 0.0f;
    for (int i = 0; i < m_count; i++) {
        CEvent* e = m_events[i];
        if (e->GetSourceEntity() == entity || entity == 0) {
            float level = ((CEventEditableResponse*)e)->Func_4ba280(entity, pos);
            if (level > 0.0f) {
                total += Func_4b37b0(total, level);
            }
        }
    }
    return total;
}

// 0x4b30c0 target: ??1CEventGroup@@UAE@XZ
CEventGroup::~CEventGroup() { Flush(false); }

// 0x4b3130
void CEventGroup::CopyToPed(CEntity* ped) {
    CPedIntelligence* intel = ((CPed*)ped)->m_intelligence;
    for (int i = 0; i < m_count; i++) {
        CEvent* c = m_events[i]->Clone();
        intel->GetEventGroup()->Add(c, false);
        if (c)
            delete c;
    }
}

// 0x4b3190 target: ??_GCEventGroup@@UAEPAXI@Z

// 0x4b2db0
bool CEventGroup::HasEvent(CEvent* e) {
    int n = m_count;
    for (int i = 0; i < n; i++) {
        if (m_events[i] == e) {
            return true;
        }
    }
    return false;
}

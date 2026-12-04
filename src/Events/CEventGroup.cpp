#include "EventEditableResponse.h"
#include "EventHandler.h"
#include "events/EventClasses.h"
// units.txt row 0x4b2a30-0x4b31b9: CEventGroup (RTTI, vtable 0x8a4500).
class CEventGroup {
public:
    CEventGroup(void* ped);
    void Flush(bool keepScriptCommand);
    CEvent* Add(CEvent* e, bool unused);           // 0x4b2b30 a clone of the event, if the ped accepts it
    void Remove(CEvent* e);                        // 0x4b2cb0
    bool Func_4b2d00(CEvent* e);                   // 0x4b2d00
    CEvent* GetEventOfType(int type);              // 0x4b2d70
    void TickEvents();                             // 0x4b2de0 every event's +4 counter + 1
    void Compact();                                // 0x4b2e00 nulls removed, order kept
    void RemoveInvalidEvents(bool onlyScript);     // 0x4b2e60
    CEvent* GetHighestPriorityEvent();             // 0x4b2ee0
    bool HasScriptCommandOfTaskType(int taskType); // 0x4b2f70
    void AddToEventHandler(char* group);           // 0x4b2fd0 copies to group +0x30 (0x612ef0)
    float Func_4b3030(void* entity, CVector* pos); // 0x4b3030
    void CopyToPed(char* ped);                     // 0x4b3130 copies into the ped's intelligence +0x68 group
    virtual ~CEventGroup();                        // 0x4b3190 (scalar deleting dtor in the vtable)
    void* field_4;                                 // +0x4: the owning ped (CPedIntelligence 0x6236b0 passes it)
    int field_8;                                   // +0x8: event count
    void* field_c[16];                             // +0xc
};

// 0x4b2a30
CEventGroup::CEventGroup(void* ped) : field_4(ped), field_8(0) {
    for (int i = 0; i < 16; i++)
        field_c[i] = 0;
}

struct CEventV_4b2 {
    virtual void DeletingDtor(int flags);
    virtual int GetEventType(); // +0x4
};
struct CTaskV_4b2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int GetTaskType(); // +0x10
};
// deletes every event; optionally keeps the first type 0x20 event whose task is of type 0xf3
// 0x4b2a80
void CEventGroup::Flush(bool keep) {
    CEventV_4b2* kept = 0;
    if (keep)
        for (int i = 0; i < field_8; i++) {
            CEventV_4b2* e = (CEventV_4b2*)field_c[i];
            if (e->GetEventType() == 0x20) {
                CTaskV_4b2* t = (CTaskV_4b2*)((CEventScriptCommand*)e)->field_10; // type 0x20 is CEventScriptCommand
                if (t && t->GetTaskType() == 0xf3) {
                    kept = (CEventV_4b2*)field_c[i];
                    field_c[i] = 0;
                    break;
                }
            }
        }
    for (int i = 0; i < field_8; i++) {
        if (field_c[i]) {
            ((CEventV_4b2*)field_c[i])->DeletingDtor(1);
            field_c[i] = 0;
        }
    }
    field_8 = 0;
    if (kept) {
        field_c[0] = kept;
        field_8 = 1;
    }
}

struct CPedIntelligence_4b2 {
    void Func_61e440(int type, int priority);
}; // 0x61e440
// a clone of e joins the group (16 at most); with a ped, editable responses are worked out first
// (decision makers, group / vehicle copies) and the ped must accept the event (Vfunc5)
// 0x4b2b30
CEvent* CEventGroup::Add(CEvent* e, bool flag) {
    if (field_4) {
        bool keep = true;
        bool a = false, b = false, c = false;
        if (e->HasEditableResponse()) {
            CEventEditableResponse* r = (CEventEditableResponse*)e;
            a = r->Func_4bd550(field_4, 0x4b0);
            b = r->Func_4bd550(field_4, 0x6a4);
            c = r->Func_4bd550(field_4, 0x12c);
            r->Func_4bd470(field_4, 0);
            if (!r->Func_4b3c90() && !(e->GetEventType() == 9 && ((char*)e)[0xc]))
                keep = false;
        }
        if (!e->AffectsPed(field_4))
            goto reject;
        if (e->HasEditableResponse()) {
            CEventEditableResponse* r = (CEventEditableResponse*)e;
            if (a)
                r->Func_4c0d40(field_4);
            if (b && !(e->GetEventType() == 9 && (((unsigned char*)e)[0x25] & 0x10)))
                r->Func_4ba6b0(field_4);
            if (c)
                r->Func_4b3db0(field_4);
            r->Func_4b3ca0(field_4);
        }
        CPedIntelligence_4b2* pi = *(CPedIntelligence_4b2**)((char*)field_4 + 0x47c);
        pi->Func_61e440(e->GetEventType(), e->GetEventPriority());
        if (!keep)
            goto reject;
    }
    if (field_8 < 16) {
        CEvent* n = e->Clone();
        n->field_8 = flag;
        if (field_4)
            n->ReportCriminalEvent(field_4);
        field_c[field_8] = n;
        field_8++;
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
    for (int i = 0; i < field_8; i++)
        if (field_c[i] == e) {
            field_c[i] = 0;
            delete e;
            return;
        }
}

// 0x4b2d00
bool CEventGroup::Func_4b2d00(CEvent* e) {
    if (!e)
        return true;
    for (int i = 0; i < field_8; i++) {
        CEvent* c = (CEvent*)field_c[i];
        if (e->GetEventType() == c->GetEventType())
            return true;
    }
    return false;
}

// 0x4b2d70
CEvent* CEventGroup::GetEventOfType(int type) {
    CEvent* r = 0;
    for (int i = 0; i < field_8; i++) {
        if (type == ((CEvent*)field_c[i])->GetEventType()) {
            r = (CEvent*)field_c[i];
            break;
        }
    }
    return r;
}

// 0x4b2de0
void CEventGroup::TickEvents() {
    for (int i = 0; i < field_8; i++)
        ((CEvent*)field_c[i])->field_4++;
}

// 0x4b2e00
void CEventGroup::Compact() {
    void* kept[16];
    int n = 0;
    for (int i = 0; i < field_8; i++)
        if (field_c[i]) {
            kept[n++] = field_c[i];
            field_c[i] = 0;
        }
    field_8 = n;
    for (int i = 0; i < field_8; i++)
        field_c[i] = kept[i];
}

// deletes events no longer valid for the ped (IsValid), with onlyScript also every non-0x20 event
// 0x4b2e60
void CEventGroup::RemoveInvalidEvents(bool onlyScript) {
    for (int i = 0; i < field_8; i++) {
        CEvent* e = (CEvent*)field_c[i];
        if (e && (!(char)e->IsValid(field_4) || (onlyScript && e->GetEventType() != 0x20))) {
            delete e;
            field_c[i] = 0;
        }
    }
}

// the highest-priority event the ped accepts (Vfunc5); among equals a later one wins unless type 0x20
// 0x4b2ee0
CEvent* CEventGroup::GetHighestPriorityEvent() {
    CEvent* best = 0;
    int bestPri = -1;
    for (int i = 0; i < field_8; i++) {
        CEvent* e = (CEvent*)field_c[i];
        int pri = e->GetEventPriority();
        if (e->GetEventType() == 0x20) {
            if (pri > bestPri && ((CEvent*)field_c[i])->AffectsPed(field_4)) {
                best = e;
                bestPri = pri;
            }
        } else if (pri >= bestPri && ((CEvent*)field_c[i])->AffectsPed(field_4)) {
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
    for (int i = 0; i < field_8; i++) {
        if (field_c[i] && ((CEvent*)field_c[i])->GetEventType() == 0x20) {
            CTaskV_4b2* t = *(CTaskV_4b2**)((char*)field_c[i] + 0x10);
            if (t && t->GetTaskType() == taskType) {
                found = true;
                break;
            }
        }
    }
    return found;
}

// 0x4b2fd0
void CEventGroup::AddToEventHandler(char* group) {
    CEventHandler* h = (CEventHandler*)(group + 0x30);
    for (int i = 0; i < field_8; i++) {
        CEvent* c = ((CEvent*)field_c[i])->Clone();
        h->Func_612ef0(c);
        if (c)
            delete c;
    }
}

extern float Func_4b37b0(float a, float b); // 0x4b37b0

// 0x4b3030
float CEventGroup::Func_4b3030(void* entity, CVector* pos) {
    float total = 0.0f;
    for (int i = 0; i < field_8; i++) {
        CEvent* e = (CEvent*)field_c[i];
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

struct CEventGroupAlias_4b3 {
    CEvent* Add(CEvent* e, bool unused);
}; // 0x4b2b30 (alias: called, not inlined)
// 0x4b3130
void CEventGroup::CopyToPed(char* ped) {
    ped = *(char**)(ped + 0x47c) + 0x68;
    CEventGroupAlias_4b3* g = (CEventGroupAlias_4b3*)ped;
    for (int i = 0; i < field_8; i++) {
        CEvent* c = ((CEvent*)field_c[i])->Clone();
        g->Add(c, false);
        if (c)
            delete c;
    }
}

// 0x4b3190 target: ??_GCEventGroup@@UAEPAXI@Z

class CUnk_4b2a30 { // placeholder: class unknown (row 0x4b2a30)
public:
    bool Func_4b2db0(int a0);
    char pad_0[0x8];
    int field_8;    // +0x8
    int field_c[1]; // +0xc
};

// 0x4b2db0
bool CUnk_4b2a30::Func_4b2db0(int a0) {
    int n = field_8;
    for (int i = 0; i < n; i++) {
        if (field_c[i] == a0) {
            return true;
        }
    }
    return false;
}

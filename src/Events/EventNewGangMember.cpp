// Boundary: unproven: class (CEventNewGangMember, CEventDontJoinPlayerGroup, CEventPlayerCommandToGroupGather); Func_625f00 merged in by objmap
#define CEVENT_DTOR_OUT_OF_LINE // the original calls the CEvent dtor (0x4b3770) from these
#define CEVENT_GATHER_OUT_OF_LINE // the Gather ctor (0x625dc0) and dtor (0x625de0) are out of line here; Events/CEvent.cpp keeps the inline one
// 0x625a00-0x625eb6: trivial virtual overrides.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#define CEVENT_CTOR_OUT_OF_LINE // the original calls the CEvent ctor (0x4b3720) from these
#include "Event.h"
#include "EventEditableResponse.h"
#include "events/EventClasses.h"
#include "Entity.h"
#include "Ped.h"
#include "DataGlobals.h"
#include "EventNewGangMember.h"
// Fragment of the old Events/EventNewGangMember.cpp: objmap ties 0x625f00 to the event classes above (one object 0x624f50-0x62d160).

// 0x625a00
CEventNewGangMember::CEventNewGangMember(CEntity* ref) : m_member(ref) {
    if (m_member)
        m_member->RegisterReference(&m_member);
}

// 0x625ac0
int CEventNewGangMember::GetEventType() { return 90; }

// 0x625ad0
int CEventNewGangMember::GetLifeTime() { return 0; }

// 0x625ae0
CEvent* CEventNewGangMember::Clone() { return new CEventNewGangMember(m_member); }

// 0x625b60
bool CEventNewGangMember::AffectsPed(void* p) { return true; }

// 0x625be0
CEventDontJoinPlayerGroup::CEventDontJoinPlayerGroup(CPed* ref) : m_player(ref) {
    if (m_player)
        m_player->RegisterReference((CEntity**)&m_player);
}

// 0x625cc0
CEvent* CEventDontJoinPlayerGroup::Clone() { return new CEventDontJoinPlayerGroup(m_player); }

// 0x625ca0
int CEventDontJoinPlayerGroup::GetEventType() { return 94; }

// 0x625cb0
int CEventDontJoinPlayerGroup::GetLifeTime() { return 0; }

// 0x625d40
bool CEventDontJoinPlayerGroup::AffectsPed(void* p) { return true; }

// 0x625e00
CEvent* CEventPlayerCommandToGroupGather::CloneEditable() { return new CEventPlayerCommandToGroupGather(field_18); }

// 0x625df0
int CEventPlayerCommandToGroupGather::GetEventType() { return 76; }

// 0x625e90
int CEventNewGangMember::GetEventPriority() { return 42; }

// 0x625ea0
int CEventDontJoinPlayerGroup::GetEventPriority() { return 43; }

// 0x625eb0
int CEventPlayerCommandToGroupGather::GetEventPriority() { return 45; }

// 0x625dc0
CEventPlayerCommandToGroupGather::CEventPlayerCommandToGroupGather(CPed* target)
    : CEventPlayerCommandToGroup(2, target) {}

// 0x625de0
CEventPlayerCommandToGroupGather::~CEventPlayerCommandToGroupGather() {}

// 0x625e60 target: ??_GCEventPlayerCommandToGroupGather@@UAEPAXI@Z

// 0x625a60
CEventNewGangMember::~CEventNewGangMember() {
    if (m_member) {
        m_member->CleanUpOldReference(&m_member);
    }
}

// 0x625b70 target: ??_GCEventNewGangMember@@UAEPAXI@Z

// 0x625c40
CEventDontJoinPlayerGroup::~CEventDontJoinPlayerGroup() {
    if (m_player) {
        m_player->CleanUpOldReference((CEntity**)&m_player);
    }
}

// 0x625d50 target: ??_GCEventDontJoinPlayerGroup@@UAEPAXI@Z

// 0x625f00
bool Func_625f00() {
    if (!gCheatActive[76] && !gCheatActive[77] && !gCheatActive[78]) {
        return false;
    }
    return true;
}

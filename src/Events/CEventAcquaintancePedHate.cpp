// 0x422040-0x4221c6: trivial virtual overrides
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "Event.h"
#include "EventEditableResponse.h"
#include "events/EventClasses.h"

// 0x422060
bool CEvent::IsCriminalEvent() { return false; }

// 0x422070
void CEvent::ReportCriminalEvent(CPed* p0) {}

// 0x422080
float CEvent::GetLocalSoundLevel() { return 0.0f; }

// 0x422090
bool CEvent::DoInformVehicleOccupants(CPed* p0) { return false; }

// 0x4220a0
CEvent* CEventEditableResponse::Clone() {
    CEventEditableResponse* e = (CEventEditableResponse*)CloneEditable();
    e->field_e = field_e;
    e->m_FacialExpressionType = m_FacialExpressionType;
    e->m_bAddToEventGroup = m_bAddToEventGroup;
    return e;
}

// 0x4220d0
bool CEventEditableResponse::HasEditableResponse() { return true; }

// 0x4220e0
int CEventAcquaintancePed::GetLifeTime() { return 0; }

// 0x4220f0
CEntity* CEventAcquaintancePed::GetSourceEntity() { return (CEntity*)m_AcquaintancePed; }

// 0x422100
bool CEventAcquaintancePed::CanBeInterruptedBySameEvent() { return true; }

// 0x422110 target: ??1CEventAcquaintancePedHate@@UAE@XZ

// 0x422120
int CEventAcquaintancePedHate::GetEventType() { return 36; }

// 0x422130
CEvent* CEventAcquaintancePedHate::CloneEditable() { return new CEventAcquaintancePedHate(m_AcquaintancePed); }

// 0x4221c0
int CEventAcquaintancePedHate::GetEventPriority() { return 26; }

// 0x422040 target: ??0CEventAcquaintancePedHate@@QAE@PAVCPed@@@Z

// 0x422190 target: ??_GCEventAcquaintancePedHate@@UAEPAXI@Z

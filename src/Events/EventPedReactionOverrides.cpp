#define CEVENT_CTOR_OUT_OF_LINE // the original calls the CEvent ctor (0x4b3720) from 0x61b990 / 0x61ba80
#define CEVENT_DTOR_OUT_OF_LINE // the original calls the CEvent dtor (0x4b3770) from these
#define CEVENT_EDITABLE_DTOR_OUT_OF_LINE // the health/anger event destructors jump to 0x4b3c80
// Boundary: unproven: one object in the range 0x61b1d0-0x61bb76 (no split evidence). Theme: the virtual
// overrides of the ped reaction events (acquaintance, anger at the player, health, seen cop, on fire, escalator).
// 0x61b1d0-0x61bb76: trivial virtual overrides
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "Event.h"
#include "EventEditableResponse.h"
#include "events/EventClasses.h"
#include "events/EscalatorOutOfLine.h"
#include "Timer.h"
#include "Ped.h"
#include "events/AcquaintancePedHateBadlyLitInline.h"

// 0x61b1f0 target: ??1CEventAcquaintancePedRespect@@UAE@XZ

// 0x61b200
int CEventAcquaintancePedRespect::GetEventType() { return 39; }

// 0x61b210
CEvent* CEventAcquaintancePedRespect::CloneEditable() { return new CEventAcquaintancePedRespect(m_AcquaintancePed); }

// 0x61b270 target: ??_GCEventAcquaintancePedRespect@@UAEPAXI@Z

// 0x61b2c0 target: ??1CEventAcquaintancePedLike@@UAE@XZ

// 0x61b2d0
int CEventAcquaintancePedLike::GetEventType() { return 38; }

// 0x61b2e0
CEvent* CEventAcquaintancePedLike::CloneEditable() { return new CEventAcquaintancePedLike(m_AcquaintancePed); }

// 0x61b340 target: ??_GCEventAcquaintancePedLike@@UAEPAXI@Z

// 0x61b390 target: ??1CEventAcquaintancePedDislike@@UAE@XZ

// 0x61b3a0
int CEventAcquaintancePedDislike::GetEventType() { return 37; }

// 0x61b3b0
CEvent* CEventAcquaintancePedDislike::CloneEditable() { return new CEventAcquaintancePedDislike(m_AcquaintancePed); }

// 0x61b410 target: ??_GCEventAcquaintancePedDislike@@UAEPAXI@Z

// 0x61b4b0 target: ??1CEventAcquaintancePedHateBadlyLit@@UAE@XZ

// 0x61b4c0
int CEventAcquaintancePedHateBadlyLit::GetEventType() { return 63; }

// 0x61b4d0
CEvent* CEventAcquaintancePedHateBadlyLit::CloneEditable() { return new CEventAcquaintancePedHateBadlyLit(m_AcquaintancePed, m_startTimeInMs, &m_point); }

// 0x61b540
bool CEventAcquaintancePedHateBadlyLit::CanBeInterruptedBySameEvent() { return true; }

// 0x61b5a0 target: ??1CEventSeenCop@@UAE@XZ

// 0x61b5b0
int CEventSeenCop::GetEventType() { return 72; }

// 0x61b5c0
CEvent* CEventSeenCop::CloneEditable() { return new CEventSeenCop(m_AcquaintancePed); }

// 0x61b620 target: ??_GCEventSeenCop@@UAEPAXI@Z

// 0x61b650 target: ??0CEventHealthLow@@QAE@XZ

// 0x61b670
CEventHealthLow::~CEventHealthLow() {}

// 0x61b680
int CEventHealthLow::GetEventType() { return 53; }

// 0x61b690
int CEventHealthLow::GetLifeTime() { return 0; }

// 0x61b6a0
CEvent* CEventHealthLow::CloneEditable() { return new CEventHealthLow; }

// 0x61b6f0 target: ??_GCEventHealthLow@@UAEPAXI@Z

// 0x61b720 target: ??0CEventHealthReallyLow@@QAE@XZ

// 0x61b740
CEventHealthReallyLow::~CEventHealthReallyLow() {}

// 0x61b750
int CEventHealthReallyLow::GetEventType() { return 52; }

// 0x61b760
int CEventHealthReallyLow::GetLifeTime() { return 0; }

// 0x61b770
CEvent* CEventHealthReallyLow::CloneEditable() { return new CEventHealthReallyLow; }

// 0x61b7c0 target: ??_GCEventHealthReallyLow@@UAEPAXI@Z

// 0x61b7f0 target: ??0CEventLowAngerAtPlayer@@QAE@XZ

// 0x61b810
CEventLowAngerAtPlayer::~CEventLowAngerAtPlayer() {}

// 0x61b820
int CEventLowAngerAtPlayer::GetEventType() { return 50; }

// 0x61b830
int CEventLowAngerAtPlayer::GetLifeTime() { return 0; }

// 0x61b840
CEvent* CEventLowAngerAtPlayer::CloneEditable() { return new CEventLowAngerAtPlayer; }

// 0x61b890 target: ??_GCEventLowAngerAtPlayer@@UAEPAXI@Z

// 0x61b8c0 target: ??0CEventHighAngerAtPlayer@@QAE@XZ

// 0x61b8e0
CEventHighAngerAtPlayer::~CEventHighAngerAtPlayer() {}

// 0x61b8f0
int CEventHighAngerAtPlayer::GetEventType() { return 51; }

// 0x61b900
int CEventHighAngerAtPlayer::GetLifeTime() { return 0; }

// 0x61b910
CEvent* CEventHighAngerAtPlayer::CloneEditable() { return new CEventHighAngerAtPlayer; }

// 0x61b960 target: ??_GCEventHighAngerAtPlayer@@UAEPAXI@Z

// 0x61b9c0
int CEventOnFire::GetEventType() { return 58; }

// 0x61b9d0
int CEventOnFire::GetLifeTime() { return 0; }

// 0x61ba30
float CEventOnFire::GetLocalSoundLevel() { return 60.0f; }

// 0x61baa0
int CEventEscalator::GetEventType() { return 74; }

// 0x61bab0
int CEventEscalator::GetLifeTime() { return 0; }

// 0x61bad0
int CEventEscalator::GetEventPriority() { return 56; }

// 0x61bae0
int CEventSeenCop::GetEventPriority() { return 21; }

// 0x61baf0
int CEventOnFire::GetEventPriority() { return 66; }

// 0x61bb00
int CEventAcquaintancePedHateBadlyLit::GetEventPriority() { return 25; }

// 0x61bb10
int CEventAcquaintancePedRespect::GetEventPriority() { return 23; }

// 0x61bb20
int CEventAcquaintancePedLike::GetEventPriority() { return 22; }

// 0x61bb30
int CEventAcquaintancePedDislike::GetEventPriority() { return 24; }

// 0x61bb40
int CEventHealthReallyLow::GetEventPriority() { return 69; }

// 0x61bb50
int CEventHighAngerAtPlayer::GetEventPriority() { return 34; }

// 0x61bb60
int CEventHealthLow::GetEventPriority() { return 68; }

// 0x61bb70
int CEventLowAngerAtPlayer::GetEventPriority() { return 33; }

// 0x61b1d0 target: ??0CEventAcquaintancePedRespect@@QAE@PAVCPed@@@Z

// 0x61b2a0 target: ??0CEventAcquaintancePedLike@@QAE@PAVCPed@@@Z

// 0x61b370 target: ??0CEventAcquaintancePedDislike@@QAE@PAVCPed@@@Z

// 0x61b440 target: ??0CEventAcquaintancePedHateBadlyLit@@QAE@PAVCPed@@HPAUCVector@@@Z

// 0x61b550 target: ??_GCEventAcquaintancePedHateBadlyLit@@UAEPAXI@Z

// 0x61b580 target: ??0CEventSeenCop@@QAE@PAVCPed@@@Z

// 0x61b990 target: ??0CEventOnFire@@QAE@XZ

// 0x61b9b0 target: ??1CEventOnFire@@UAE@XZ

// 0x61b9e0
CEvent* CEventOnFire::Clone() { return new CEventOnFire; }

// 0x61ba40 target: ??_GCEventOnFire@@UAEPAXI@Z

// 0x61ba80 is CEventEscalator's ctor (the units that inline it define CEVENTESCALATOR_CTOR_INLINE).
// CEscalatorOutOfLine (include/events/EscalatorOutOfLine.h): kept as a view of the dtor, see the header.
// 0x61ba80
CEventEscalator::CEventEscalator() {}

// 0x61bac0
void CEscalatorOutOfLine::Func_61bac0() {
    ((CEvent*)this)->CEvent::~CEvent();
}

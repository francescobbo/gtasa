// units.txt row 0x6cdfd0-0x6ce0a7: CEventVehicleDamageCollision (RTTI).
#include "Event.h"
#include "EventEditableResponse.h"
#include "events/EventClasses.h"

// 0x6cdfd0
CEventVehicleDamageCollision::CEventVehicleDamageCollision(CVehicle* veh, CEntity* by, int weapon)
    : CEventVehicleDamage(veh, by, weapon) {}

// 0x6ce000
CEventVehicleDamageCollision::~CEventVehicleDamageCollision() {}

// 0x6ce010
int CEventVehicleDamageCollision::GetEventType() { return 73; }

// 0x6ce020
CEvent* CEventVehicleDamageCollision::CloneEditable() { return new CEventVehicleDamageCollision(field_14, m_attacker, m_weaponType); }

// 0x6ce080 target: ??_GCEventVehicleDamageCollision@@UAEPAXI@Z

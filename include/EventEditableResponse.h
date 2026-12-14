#pragma once
// RTTI: CEventEditableResponse : CEvent (vtable 0x8a45cc, 17 slots).
// Layout from its ctor 0x4b3c50 and Clone 0x4220a0 (copies +0xc, +0xe, +0x10 into the clone).
#include "Event.h"
#include "Vector.h"

class CPlaceable;
class CEventEditableResponse : public CEvent {
public:
#ifdef CEVENT_EDITABLE_CTOR_INLINE
    CEventEditableResponse() : m_bAddToEventGroup(true), field_e(200), m_FacialExpressionType(-1) {}
#else
    CEventEditableResponse(); // 0x4b3c50
#endif
#ifdef CEVENT_EDITABLE_DTOR_OUT_OF_LINE
    ~CEventEditableResponse(); // 0x4b3c80: units whose derived destructors jump to it instead of inlining it define this macro
#endif
    CEvent* Clone();                               // 0x4220a0: CloneEditable, then copies +0xc, +0xe, +0x10
    bool HasEditableResponse();                    // 0x4220d0 (true)
    void SetResponseTaskType(int taskType);        // 0x422030 field_e = taskType (name from the Android source: Events.h, m_iTaskType is an int16; it sits before this class's Clone 0x4220a0)
    virtual CEvent* CloneEditable() = 0;           // slot 16: called by Clone (0x4220a0) to create the copy
    bool InformVehicleOccupants(CPed* ped);                   // 0x4b3ca0: passes a copy to the ped's vehicle's driver and passengers (gta-reversed, by behaviour)
    float Func_4ba280(CPed* entity, CVector* pos); // 0x4ba280 sound level (GetLocalSoundLevel) heard at pos
    void ComputeResponseTaskType(void* ped, int a);            // 0x4bd470 response from the decision makers (0xc97e78)
    bool ComputeResponseTaskOfType(void* ped, int b);            // 0x4bd550 (gta-reversed, by behaviour)
    void ComputeResponseTaskTypeForGroup(void* group);                 // 0x4bd620 the group's response
    bool WillRespond();                            // 0x4b3c90 field_e != 200 (a response was set) (gta-reversed, by behaviour)
    bool InformGroup(CPed* ped);                  // 0x4c0d40 a copy queued for the ped's group (0x4c0c00) (gta-reversed, by behaviour)
    bool InformRespectedFriends(void* ped);                   // 0x4ba6b0 (from CEventGroup::Add 0x4b2b30) (gta-reversed, by behaviour)
    bool TriggerLookAt(CPed* ped);                   // 0x4b3db0 (returns true on every path) (from CEventGroup::Add 0x4b2b30) (gta-reversed, by behaviour)
    bool Func_4bd090(CPed* ped);                   // 0x4bd090 ped is not a player, alive, and hears this event (GetSourceEntity set) above the threshold 0x8a1ff0

    bool m_bAddToEventGroup;   // +0xc, 1 in ctor (gta-reversed, by use)
    short field_e;  // +0xe, 200 in ctor
    short m_FacialExpressionType; // +0x10, -1 in ctor (gta-reversed, by use)
};

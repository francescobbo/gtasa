#pragma once
#include "EventGroup.h"
// CEventGlobalGroup (RTTI, vtable 0x8a4508): the global event group created on first use by 0x4b31c0.
class CEventGlobalGroup : public CEventGroup {
public:
    CEventGlobalGroup() {
        m_pPed = 0;
        m_count = 0;
        for (int i = 0; i < 16; i++)
            m_events[i] = 0;
    }
};

// the global event group, created on first use (unit_4b31c0.cpp)
CEventGlobalGroup* GetEventGlobalGroup(); // 0x4b31c0

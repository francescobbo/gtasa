#pragma once
#include "EventGroup.h"
// CEventGlobalGroup (RTTI, vtable 0x8a4508): the global event group created on first use by 0x4b31c0.
class CEventGlobalGroup : public CEventGroup {
public:
    CEventGlobalGroup() {
        field_4 = 0;
        field_8 = 0;
        for (int i = 0; i < 16; i++)
            field_c[i] = 0;
    }
};

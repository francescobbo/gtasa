#pragma once
// RTTI: CEventEditableResponse : CEvent (vtable 0x8a45cc, 17 slots).
// Layout from its ctor 0x4b3c50 and Clone 0x4220a0 (copies +0xc, +0xe, +0x10 into the clone).
#include "Event.h"

class CEventEditableResponse : public CEvent {
public:
    CEventEditableResponse();
    virtual CEvent* CloneEditable() = 0; // slot 16: called by Clone (0x4220a0) to create the copy

    bool  field_c;  // +0xc, 1 in ctor
    short field_e;  // +0xe, 200 in ctor
    short field_10; // +0x10, -1 in ctor
};

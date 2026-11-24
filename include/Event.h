#pragma once
// Base of the AI event classes (RTTI: CEvent).
// Layout seen in CEventInWater ctor @0x4b8c80. Field/method names are
// placeholders until verified against another source.
class CEvent {
public:
    CEvent() : field_4(0), field_8(false) {}
    virtual ~CEvent(); // vtable has 16 slots (build/classes.tsv); only declared ones are needed to match

    int  field_4; // +0x4, zeroed in ctor
    bool field_8; // +0x8, zeroed in ctor (byte store)
};

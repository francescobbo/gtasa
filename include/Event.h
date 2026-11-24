#pragma once
// Base of the AI event classes (RTTI: CEvent).
// Layout seen in CEventInWater ctor @0x4b8c80. Field/method names are
// placeholders until verified against another source.
class CEvent {
public:
    CEvent() : field_4(0), field_8(false) {}
    virtual ~CEvent(); // vtable has 16 slots (build/classes.tsv); only declared ones are needed to match
    // Slots 1..15 in vtable order (0x8a4584). Names are slot placeholders; signatures from the
    // trivial overrides (ret imm = args, al = bool, eax = int/pointer, fld = float).
    virtual int   Vfunc1() = 0;     // a per-class constant (unique small int per event class)
    virtual int   Vfunc2() = 0;     // a per-class constant; compared by Vfunc11 (0x4b3370)
    virtual int   Vfunc3() = 0;     // compared with field_4 by Vfunc14 (0x4b3780)
    virtual CEvent* Vfunc4() = 0;   // returns a new event (CEventEditableResponse 0x4220a0)
    virtual bool  Vfunc5(void* p);  // 0x4b3740
    virtual bool  Vfunc6(void* p);  // 0x4b3750
    virtual bool  Vfunc7();         // 0x422060
    virtual void  Vfunc8(void* p);  // 0x422070
    virtual bool  Vfunc9();         // 0x440bb0
    virtual void* Vfunc10();        // 0x440bc0
    virtual bool  Vfunc11(CEvent* other); // 0x4b3370
    virtual float Vfunc12();        // 0x422080
    virtual bool  Vfunc13(void* p); // 0x422090
    virtual int   Vfunc14(void* p); // 0x4b3780
    virtual bool  Vfunc15();        // 0x4b3760

    int  field_4; // +0x4, zeroed in ctor
    bool field_8; // +0x8, zeroed in ctor (byte store)
};

#pragma once
// CPedSlots: shared class of the units' copies CPedSlots_622, CPedSlots_623, CPedSlots_639 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CPed;

// One slot of a 16-slot table of peds (CPedSlots_639 at 0xca48f8: 0x80 bytes). The name is from behaviour
// (no RTTI or string); its layout is the slot element of CPedSlots_639 (src/unit_638000.cpp).
class CPedSlot {
public:
    void Func_6397f0(CPed* a0, char a1); // 0x6397f0 sets ped and state, if the slot holds a ped
    CPed* ped;                           // +0x0
    char state;                          // +0x4
    char pad[3];                         // +0x5
};
typedef char CPedSlot_size_check[sizeof(CPedSlot) == 8 || sizeof(void*) != 4 ? 1 : -1];

class CPedSlots {
public:
};

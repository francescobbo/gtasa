#pragma once
// CAcquaintance: shared class of the units' copies CAcquaintance_470, CAcquaintance_625 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
// 0x625310 / 0x625320 are defined on CPedAcquaintance (Ped.h, the CPed member at +0x4e0) in src/unit_623985.cpp;
// the two declarations here are kept for src/unit_5ead60.cpp.
class CAcquaintance {
public:
    CAcquaintance();                                // 0x6254c0 all five masks cleared
    ~CAcquaintance();                               // 0x6250e0 (empty; the array new / delete[] call it per element)
    unsigned GetAcquaintances(int how);            // 0x625320 the bits of relation how (respect, like, neutral, dislike, hate)
    void SetAcquaintances(int how, unsigned bits);  // 0x625310
    void SetAsAcquaintance(int how, unsigned bits); // 0x625800 (name: CPedAcquaintance in Ped.h)
    unsigned m_bits[5];                             // +0x0 (0x14 per ped type at *0xc98f80)
};
typedef char CAcquaintance_size_check[sizeof(CAcquaintance) == 0x14 || sizeof(void*) != 4 ? 1 : -1];
extern CAcquaintance* gPedRelations_c98f80; // 0xc98f80 one record of 0x14 per ped type

#pragma once
// CMissionEntities: shared class of the units' copies CMissionEntities_434, CMissionEntities_4687, CMissionEntities_46e2, CMissionEntities_477, CMissionEntities_497, CMissionEntities_49a, CMissionEntities_c7, CMissionEntities_f (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CMissionEntities {
public:
    void Add(int handle, char type);    // 0x468700  (from unit_427520.cpp)
    void Remove(int handle, char type); // 0x46a570  (from unit_4943b1.cpp)
};
// the 75 mission entities (type, handle) at 0xb081a8; the static initializer's inline ctor clears both fields
struct SUnk_b081a8 {
    SUnk_b081a8() {
        field_0 = 0;
        field_4 = 0;
    }
    char field_0;
    int field_4;
};
extern SUnk_b081a8 g_b081a8[75]; // 0xb081a8

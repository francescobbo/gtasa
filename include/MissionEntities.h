#pragma once
// CMissionEntities: shared class of the units' copies CMissionEntities_434, CMissionEntities_4687, CMissionEntities_46e2, CMissionEntities_477, CMissionEntities_497, CMissionEntities_49a, CMissionEntities_c7, CMissionEntities_f (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CMissionEntities {
public:
    void Add(int handle, char type);    // 0x468700  (from unit_427520.cpp)
    void Remove(int handle, char type); // 0x46a570  (from unit_4943b1.cpp)
};

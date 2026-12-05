#pragma once
// CScanner: the entity scanner at CPedIntelligence +0x124 (CPedIntelligence +0xd4 in the older copies). Shared class of the
// units' copies CScanner_61bc (src/unit_61bb76.cpp), CScanner_61e, CScanner_622 (tools/promote.py). Layout from CScanner_61bc:
// +0x4 frame counter, +0x8 period, +0xc 16 entities sorted by distance, +0x4c the closest.
// The other copies are still local; they can take this header when their unit is next edited.
class CEntity;
class CPed;

class CScanner {
public:
    void Clear();                           // 0x61bc00 the 16 entities and the closest one released
    CEntity* GetClosest();                 // 0x61c160 mov eax,[ecx+0x4c]; ret (thiscall, the closest entity)
    void Func_61bc40(int list, CPed* ped);  // 0x61bc40 (called on +0x124 and +0xd4 of the ped intelligence)
    void Func_61c0a0(CPed* p);              // 0x61c0a0 (called on +0xd4)
    int field_0;           // +0x0
    int counter;           // +0x4
    int period;            // +0x8
    CEntity* ents[16];     // +0xc
    CEntity* closest;      // +0x4c
};
typedef char CScanner_size_check[sizeof(CScanner) == 0x50 || sizeof(void*) != 4 ? 1 : -1];

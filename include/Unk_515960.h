#pragma once
// The 16-entry list at 0xbfc040 (created on first use by 0x515ab0) and its 8-byte entries
// (ctor 0x515960). The medic tasks (0x67f8f0-0x682ea0) look up an entry and mark it.
// unit_5154c2.cpp has its own copy of these (CList_515 / CListEntry_515); same layout (its entry has the field names p, b4, b5).
struct CVector;
class CPed;

// An 8-byte entry (ctor 0x515960 clears it, empty dtor 0x515970; the same struct in unit_5154c2.cpp, whose copy types p as char*).
struct CListEntry_515 {
    CPed* p;          // +0x0 the ped (its +0x40 / +0x46c flags are read)
    unsigned char b4; // +0x4 set by the medic task (0x681490)
    unsigned char b5; // +0x5 set when revived (0x67fb40)
};

struct CList_515 {
    // the nearest free entry to pos, except `except`; notFlag8000: skip peds with +0x46c flag 0x8000
    int Func_515a70();                                                                   // 0x515a70
    CListEntry_515* Func_515b40(CVector* pos, CListEntry_515* except, bool notFlag8000); // 0x515b40
    CListEntry_515* Func_515c20(CVector* pos, int notFlag8000);                          // 0x515c20 = Func_515b40(pos, 0, b)
    void Func_515a10(CPed* ped);                                                         // 0x515a10
    CListEntry_515 field_0[16];                                                          // +0x0
};
CList_515* Func_515ab0(); // 0x515ab0 the list at 0xbfc040, created on first use

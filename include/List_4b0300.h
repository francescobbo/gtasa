#pragma once
// CList (list with AddToFront, defined in unit_4b02b2.cpp): the declaration the units split from
// unit_627771.cpp share. {head, tail, count}; nodes start with {prev, next}.

// the link header an entry starts with (AddToFront 0x4b0300: [node+0] = 0 (prev), [node+4] = the old head (next)); the entries
// that embed it (WaterCreature_c ...) have their own fields from +8
struct CListLink {
    CListLink* prev; // +0x0
    CListLink* next; // +0x4
};
struct CList {
    CList();                                // 0x4b02e0 clears the three fields
    ~CList();                               // 0x4b02f0 (empty)
    void AddToFront(CListLink* node);       // 0x4b0300
    void Remove(CListLink* node);           // 0x4b0340
    CListLink* RemoveHead();                // 0x4b0380 (0 when empty)
    CListLink* GetAt(bool fromHead, int i); // 0x4b0520 (0 past the end)
    __declspec(noinline) void Func_4b03c0();                 // 0x4b03c0 clears head, tail, count
    __declspec(noinline) int Func_4b03d0();                  // 0x4b03d0 returns count
    void AppendItem(CListLink* node);                 // 0x4b03e0 at the tail (name from gta-reversed TList_c)
    void InsertAfterItem(CListLink* node, CListLink* existing);  // 0x4b0420 (name from gta-reversed)
    void InsertBeforeItem(CListLink* node, CListLink* existing); // 0x4b0480 (name from gta-reversed)
    CListLink* Func_4b0510(CList* p0);         // 0x4b0510 returns p0->head (ecx unused)
    CListLink* Func_4a4b90(CList* p0);         // 0x4a4b90 returns p0->tail (ecx unused; unit_49f47b.cpp)
    CList* Func_4a4ba0(CList* p0);             // 0x4a4ba0 copies head, tail and count of p0 into this (unit_49f47b.cpp)
    CListLink* head;                        // +0x0
    CListLink* tail;                        // +0x4
    int count;                                     // +0x8
};

// a {0, 0} pair built by the out-of-line 0x4b02c0 (placeholder name; 0xc bytes in every use)
struct CPair_4b02c0 {
    CPair_4b02c0();  // 0x4b02c0
    ~CPair_4b02c0(); // 0x4b02d0 (empty)
    int field_0;     // +0x0
    void* field_4;   // +0x4
    int field_8;     // +0x8
};

#pragma once
// CList_4b0300 (list with AddToFront, defined in unit_4b02b2.cpp): the declaration the units split from
// unit_627771.cpp share. {head, tail, count}; nodes start with {prev, next}.

// the link header an entry starts with (AddToFront 0x4b0300: [node+0] = 0 (prev), [node+4] = the old head (next)); the entries
// that embed it (WaterCreature_c ...) have their own fields from +8
struct CListNode_4b0300 {
    CListNode_4b0300* prev; // +0x0
    CListNode_4b0300* next; // +0x4
};
struct CList_4b0300 {
    CList_4b0300();                                // 0x4b02e0 clears the three fields
    ~CList_4b0300();                               // 0x4b02f0 (empty)
    void AddToFront(CListNode_4b0300* node);       // 0x4b0300
    void Remove(CListNode_4b0300* node);           // 0x4b0340
    CListNode_4b0300* RemoveHead();                // 0x4b0380 (0 when empty)
    CListNode_4b0300* GetAt(bool fromHead, int i); // 0x4b0520 (0 past the end)
    __declspec(noinline) void Func_4b03c0();                 // 0x4b03c0 clears head, tail, count
    __declspec(noinline) int Func_4b03d0();                  // 0x4b03d0 returns count
    void AppendItem(CListNode_4b0300* node);                 // 0x4b03e0 at the tail (name from gta-reversed TList_c)
    void InsertAfterItem(CListNode_4b0300* node, CListNode_4b0300* existing);  // 0x4b0420 (name from gta-reversed)
    void InsertBeforeItem(CListNode_4b0300* node, CListNode_4b0300* existing); // 0x4b0480 (name from gta-reversed)
    CListNode_4b0300* Func_4b0510(CList_4b0300* p0);         // 0x4b0510 returns p0->head (ecx unused)
    CListNode_4b0300* Func_4a4b90(CList_4b0300* p0);         // 0x4a4b90 returns p0->tail (ecx unused; unit_49f47b.cpp)
    CList_4b0300* Func_4a4ba0(CList_4b0300* p0);             // 0x4a4ba0 copies head, tail and count of p0 into this (unit_49f47b.cpp)
    CListNode_4b0300* head;                        // +0x0
    CListNode_4b0300* tail;                        // +0x4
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

#pragma once
// CList (list with AddToFront, defined in src/Fx/List.cpp): the declaration the units split from
// Entity/Ped/PlayerPedControl.cpp share. {head, tail, count}; nodes start with {prev, next}.

// the link header an entry starts with (AddToFront 0x4b0300: [node+0] = 0 (prev), [node+4] = the old head (next)); the entries
// that embed it (WaterCreature_c ...) have their own fields from +8
struct CListLink {
    CListLink* prev; // +0x0
    CListLink* next; // +0x4
};
struct CList {
    CList();                                // 0x4b02e0 clears the three fields
    ~CList();                               // 0x4b02f0 (empty)
    int AddToFront(CListLink* node);        // 0x4b0300 returns the old count (`return count++`: the original keeps it in eax)
    int Remove(CListLink* node);            // 0x4b0340 returns the old count (`return count--`)
    CListLink* RemoveHead();                // 0x4b0380 (0 when empty)
    CListLink* GetAt(bool fromHead, int i); // 0x4b0520 (0 past the end)
    void Func_4b03c0();                 // 0x4b03c0 clears head, tail, count
    int Func_4b03d0();                  // 0x4b03d0 returns count
    int AppendItem(CListLink* node);                  // 0x4b03e0 at the tail (name from gta-reversed TList_c); returns the old count
    int InsertAfterItem(CListLink* node, CListLink* existing);   // 0x4b0420 (name from gta-reversed); returns the old count
    int InsertBeforeItem(CListLink* node, CListLink* existing);  // 0x4b0480 (name from gta-reversed); returns the old count
    CListLink* Func_4b0510(CList* p0);         // 0x4b0510 returns p0->head (ecx unused)
    CListLink* Func_4a4b90(CList* p0);         // 0x4a4b90 returns p0->tail (ecx unused; Fx/CFx.cpp)
    CList* Func_4a4ba0(CList* p0);             // 0x4a4ba0 copies head, tail and count of p0 into this (Fx/CFx.cpp)
    CListLink* head;                        // +0x0
    CListLink* tail;                        // +0x4
    int count;                                     // +0x8
};

// {prev, next}: the node base of everything kept in a CList (ctor 0x4b02c0, dtor 0x4b02d0 out of line). gta-reversed
// ListItem_c. The classes that were 0xc-byte "pairs" are this node followed by their own int at +0x8.
struct CFxListItem {
    CFxListItem();     // 0x4b02c0
    ~CFxListItem();    // 0x4b02d0
    CFxListItem* prev; // +0x0
    CFxListItem* next; // +0x4
};
// A class whose only part is the CFxListItem base (no callers, so no name). Its constructor calls the base's
// (0x4b02c0, in List.cpp: another object file, so `this` is reloaded after the call).
struct CFxListItemWrapper : CFxListItem {
    CFxListItemWrapper(); // 0x4b0620
};

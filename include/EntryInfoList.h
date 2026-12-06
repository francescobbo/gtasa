#pragma once
// CEntryInfoList: shared class of the units' copies CEntryInfoList_546, CEntryInfoList_553 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
#include "EntryInfoNode.h"
class CEntryInfoList {
public:
    CEntryInfoList() { first = 0; } // inline: part of CPhysical's ctor (EH state for the member), see Physical.h
    ~CEntryInfoList() { Flush(); }  // inline: part of CPhysical's dtor, see Physical.h
    void Flush();                   // 0x546eb0 every node freed
    // a new entry for item on the sector list (inline in 0x555980)
    CEntryInfoNode* InsertItem(CPtrListDouble* list, CPhysical* item, void* sector) {
        CEntryInfoNode* e = new CEntryInfoNode(list, list->InsertItem((CPhysical*)((void*)item)), sector);
        e->prev = 0;
        e->next = first;
        if (first)
            first->prev = e;
        first = e;
        return e;
    }
    CEntryInfoNode* first;       // +0x0
    void FlushDetached_553000(); // 0x553000
};

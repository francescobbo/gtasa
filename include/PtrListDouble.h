#pragma once
#include "PtrNodeDouble.h"
// CPtrListDouble: shared class of the units' copies CPtrListDouble_553, CPtrListDouble_567, CPtrListDouble_638 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
#include "PtrNodeDouble.h"
class CEntity;
class CPtrListDouble {
public:
    CPtrListDouble() { first = 0; }   // 0x57c370 (out of line for the repeat sectors' arrays)
    ~CPtrListDouble() { Flush(); }    // 0x57c2e0 (out of line: a jump to Flush)
    // a new node for item at the front (inline in 0x555980, 0x553530)
    CPtrNodeDouble* InsertItem(CPhysical* item) {
        CPtrNodeDouble* n = new CPtrNodeDouble((CPhysical*)((void*)item));
        n->prev = 0;
        n->next = first;
        if (first)
            first->prev = n;
        first = n;
        return n;
    }
    class CPtrList* AsPtrList() { return (CPtrList*)this; } // the first word is the head, as in a single list: the sector scans take either kind
    void Flush();                // 0x567f20 unlinks and frees every node
    CPtrNodeDouble* first;       // +0x0  (from Physical.cpp)
    void AddItem(CEntity* item);    // 0x542f60 a new node (0x567e70) at the head
    void DeleteItem(CEntity* item); // 0x542fa0 unlinks and frees the first node holding item
};

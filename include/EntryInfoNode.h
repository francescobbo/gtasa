#pragma once
#include "PtrListDouble.h"
// CEntryInfoNode: shared class of the units' copies CEntryInfoNode_546, CEntryInfoNode_553 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CEntryInfoNode {
public:
    CPtrListDouble* list;  // +0x0 the sector list the entity is on  (from Physical.cpp)
    CPtrNodeDouble* node;  // +0x4 its node in that list
    void* sector;          // +0x8
    CEntryInfoNode* prev;  // +0xc
    CEntryInfoNode* next;  // +0x10
};
typedef char CEntryInfoNode_size_check[sizeof(CEntryInfoNode) == 0x14 ? 1 : -1];
// the node pool's new / delete
void* EntryInfoNodeNew(unsigned size); // 0x546e60
void EntryInfoNodeDelete(void* p);     // 0x546e70

#pragma once
// CPtrListDouble: shared class of the units' copies CPtrListDouble_553, CPtrListDouble_567, CPtrListDouble_638 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
#include "PtrNodeDouble.h"
class CPtrListDouble {
public:
    void AddItem(void* item);    // 0x542f60 a new node (0x567e70) at the head
    void DeleteItem(void* item); // 0x542fa0 unlinks and frees the first node holding item
    CPtrNodeDouble* head; // +0x0
};

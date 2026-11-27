#pragma once
// CPtrNodeDouble: shared class of the units' copies CPtrNodeDouble_544, CPtrNodeDouble_553, CPtrNodeDouble_567, CPtrNodeDouble_638 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CPtrListDouble;
class CPtrNodeDouble {
public:
    void* item;            // +0x0
    CPtrNodeDouble* next;  // +0x4
    CPtrNodeDouble* prev;  // +0x8
    void AddToList(CPtrListDouble* list); // 0x5422e0 links this node in at the list's head
};

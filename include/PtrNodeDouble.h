#pragma once
// CPtrNodeDouble: shared class of the units' copies CPtrNodeDouble_544, CPtrNodeDouble_553, CPtrNodeDouble_567, CPtrNodeDouble_638 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CPtrNodeDouble {
public:
    void* item;            // +0x0  (from Physical.cpp)
    CPtrNodeDouble* next;  // +0x4
    CPtrNodeDouble* prev;  // +0x8
};
typedef char CPtrNodeDouble_size_check[sizeof(CPtrNodeDouble) == 0xc ? 1 : -1];
// the node pool's new / delete
void* PtrNodeDoubleAlloc(unsigned size); // 0x567e70
void PtrNodeDoubleFree(void* p);         // 0x567e80

#pragma once
#include <stddef.h>
class CPtrListDouble;
class CPtrNodeDouble;
// CPtrNodeDouble: shared class of the units' copies CPtrNodeDouble_544, CPtrNodeDouble_553, CPtrNodeDouble_567, CPtrNodeDouble_638 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
CPtrNodeDouble* PtrNodeDoubleAlloc(size_t size); // 0x567e70 the node pool's new
class CPtrNodeDouble;
void PtrNodeDoubleFree(CPtrNodeDouble* p);       // 0x567e80 the node pool's delete
class CPhysical;
class CPtrNodeDouble {
public:
    CPtrNodeDouble(CPhysical* item) { this->item = (void*)item; } // inline in the sector code of CPhysical (Physical.cpp)
    static void* operator new(size_t size) { return (void*)PtrNodeDoubleAlloc(size); }
    static void operator delete(void* p) { PtrNodeDoubleFree((CPtrNodeDouble*)p); }
    void* item;                                // +0x0  (from Physical.cpp)
    CPtrNodeDouble* next;                      // +0x4
    CPtrNodeDouble* prev;                      // +0x8
    void AddToList(CPtrListDouble* list);      // 0x5422e0 links this node in at the list's head
    void RemoveFromList(CPtrListDouble* list); // 0x542310 unlinks it
};
typedef char CPtrNodeDouble_size_check[sizeof(CPtrNodeDouble) == 0xc || sizeof(void*) != 4 ? 1 : -1];

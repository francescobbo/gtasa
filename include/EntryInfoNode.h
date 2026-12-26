#pragma once
#include <stddef.h>
#include "PtrListDouble.h"
#include "Pool.h"
class CEntryInfoNode;
// CEntryInfoNode: shared class of the units' copies CEntryInfoNode_546, CEntryInfoNode_553 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
CEntryInfoNode* EntryInfoNodeNew(unsigned size); // 0x546e60 the node pool's new
class CEntryInfoNode;
void EntryInfoNodeDelete(CEntryInfoNode* p);     // 0x546e70 the node pool's delete
class CEntryInfoNode {
public:
    CEntryInfoNode(CPtrListDouble* list, CPtrNodeDouble* node, void* sector) { // inline (in CPhysical::Add)
        this->sector = sector;
        this->list = list;
        this->node = node;
    }
    CEntryInfoNode(void* sector, CPtrListDouble* list, CPtrNodeDouble* node); // 0x5530c0
    void SetSector(void* sector);                                             // 0x553110
    void SetList(CPtrListDouble* list);                                       // 0x553120
    void InsertAtHead(CEntryInfoNode** head);                                 // 0x553130
    void RemoveFromList(CEntryInfoNode** head);                               // 0x546d00 unlinks it
    static void* operator new(size_t size) { return (void*)EntryInfoNodeNew(size); }
    static void operator delete(void* p) { EntryInfoNodeDelete((CEntryInfoNode*)p); }
    CPtrListDouble* list; // +0x0 the sector list the entity is on  (from Physical.cpp)
    CPtrNodeDouble* node; // +0x4 its node in that list
    void* sector;         // +0x8
    CEntryInfoNode* prev; // +0xc
    CEntryInfoNode* next; // +0x10
};
typedef char CEntryInfoNode_size_check[sizeof(CEntryInfoNode) == 0x14 || sizeof(void*) != 4 ? 1 : -1];

// declared for the units that call them (tools/declhome.py --move)
void CompressVector_546f20(short* out, const CVector* v);    // 0x546f20

// declared for the units that call them (tools/declhome.py --move)
extern ObjectPool<CEntryInfoNode>* gEntryInfoPool_546;      // 0xc018a4

#pragma once
// CEntryInfoNode: shared class of the units' copies CEntryInfoNode_546, CEntryInfoNode_553 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CPtrListDouble;
class CPtrNodeDouble;

class CEntryInfoNode {
public:
    CEntryInfoNode(void* sector, CPtrListDouble* list, CPtrNodeDouble* node); // 0x5530c0
    void SetSector(void* sector); // 0x553110
    void SetList(CPtrListDouble* list); // 0x553120
    void InsertAtHead(CEntryInfoNode** head); // 0x553130
    CPtrListDouble* list; // +0x0
    CPtrNodeDouble* node; // +0x4
    void* sector; // +0x8
    CEntryInfoNode* prev; // +0xc
    CEntryInfoNode* next; // +0x10
};
typedef char CEntryInfoNode_size_check[sizeof(CEntryInfoNode) == 0x14 ? 1 : -1];

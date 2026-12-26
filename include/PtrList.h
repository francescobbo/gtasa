#pragma once
// CPtrList: shared class of the units' copies CPtrList_407, CPtrList_442, CPtrList_443, CPtrList_542, CPtrList_567, CPtrList_568 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
#include "PtrNode.h"
class CEntity;
class CPtrList {
public:
    CPtrList() { head = 0; }   // 0x440de0 (out of line for the sector arrays)
    ~CPtrList() { Flush(); }   // 0x440b70 (out of line: a jump to Flush)
    void AddItem(CEntity* item);    // 0x542ec0 a new node (0x567e30) at the head
    void DeleteItem(void* item); // 0x542f00 unlinks and frees the first node holding item
    bool IsMember(CEntity* item);   // 0x567cb0
    void Flush();                // 0x567ec0 unlinks and frees every node
    CPtrNode* head;              // +0x0
};

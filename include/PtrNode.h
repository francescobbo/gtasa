#pragma once
// CPtrNode: shared class of the units' copies CPtrNode_408, CPtrNode_409, CPtrNode_40d, CPtrNode_4139, CPtrNode_4192, CPtrNode_426, CPtrNode_42f, CPtrNode_442, CPtrNode_544, CPtrNode_560, CPtrNode_562, CPtrNode_567, CPtrNode_568, CPtrNode_56b, CPtrNode_57c, CPtrNode_5f8, CPtrNode_638, CPtrNode_749, CPtrNode_75a (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CPtrNode {
public:
    void* item;                                                // +0x0
    CPtrNode* next;                                            // +0x4
    void AddToList(class CPtrList* list);                      // 0x542290 at the list's head
    void RemoveFromList(class CPtrList* list, CPtrNode* prev); // 0x5422b0 prev: the node before it
    void UnlinkFromList(CPtrNode** head);                         // 0x567c30 unlinks this from the list whose head is *head (no caller)
};

#pragma once
// CLinkNode: shared class of the units' copies CLinkNode_408, CLinkNode_414800, CLinkNode_5d3, CLinkNode_5dc, CLinkNode_6009 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CLinkNode {
public:
    void* item;      // +0x0
    CLinkNode* next; // +0x4
    CLinkNode* prev; // +0x8
    void Remove() {
        prev->next = next;
        next->prev = prev;
    }
    void Insert(CLinkNode* n); // 0x408500 puts n in before this node
};

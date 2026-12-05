#pragma once
// CLinkList: shared class of the units' copies CLinkList_408, CLinkList_414800, CLinkList_5d3, CLinkList_5dc9a0, CLinkList_6009 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
#include "LinkNode.h"
class CLinkList {
public:
    CLinkNode head, tail, freeHead, freeTail;                  // +0x0 used list (head, tail), free list (freeHead, freeTail)
    __declspec(noinline) CLinkNode* Insert(void* const& item); // 0x408540 takes a free node, puts item in it, links it in after the head (0 if none is free)
    void Remove(CLinkNode* node);                              // 0x408590 the node goes back to the free list
    void Init(int n); // 0x414800 (CLinkList_414800::Init, src/Collision/unit_40ff50.cpp: n nodes, all on the free list)
};

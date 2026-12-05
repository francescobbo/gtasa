#pragma once
// CLinkNode<T>: one node of CLinkList<T> (12 bytes: the data, then the links). The units' former copies
// (CLinkNode_408, _414800, _5d3, _5dc, _6009, _768140, CLink_54ec, CAnimLink_4de) all had this order: item/data +0x0,
// prev +0x4, next +0x8 (0x408540 stores the old head's +8 into the new node's +8 and the node into +4 of it).
// Names from gta-reversed (CLink<T>), from the code's behaviour.
template <class T>
struct CLinkNode {
    T data;            // +0x0
    CLinkNode* prev;   // +0x4
    CLinkNode* next;   // +0x8
    // 0x408500, 0x4147c0, 0x4de200, 0x54e960: n goes in after this node
    void InsertAfter(CLinkNode* n) {
        n->next = next;
        next->prev = n;
        n->prev = this;
        next = n;
    }
    void Remove() {
        next->prev = prev;
        prev->next = next;
    }
};

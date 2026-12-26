#pragma once
// A list of (data, callback, key) entries walked by 0x768010 (VisibilityPlugins.cpp): each node calls its callback
// with the data and the key. The node is not a CLinkNode (its next pointer is at +0xc). Placeholder names: the
// owner of the list is not identified (no RTTI, no string).

struct CallbackListNode {
    void* data;                     // +0x0
    void (*callback)(void*, float); // +0x4
    float key;                      // +0x8
    CallbackListNode* next;         // +0xc
};
typedef char CallbackListNode_size_check[sizeof(CallbackListNode) == 0x10 || sizeof(void*) != 4 ? 1 : -1];

// The list's sentinel: the first node is at +0x20 (the rest of the owner's layout is not known).
struct CallbackListHead {
    char pad_0[0x20];
    CallbackListNode* first; // +0x20
};
typedef char CallbackListHead_size_check[sizeof(CallbackListHead) == 0x24 || sizeof(void*) != 4 ? 1 : -1];

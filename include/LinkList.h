#pragma once
#include <new> // with it `new T[n]` calls operator new[] (??_U, 0x852ef2), as the original's Init does; without it MSVC calls ??2
// CLinkList<T>: doubly linked list with sentinel nodes and a preallocated free list (name from gta-reversed;
// the original has one copy of each member per instance and unit, at the addresses noted in the units).
// Replaces the per-unit copies CLinkList_408, _414800, _5d3, _5dc9a0, _6009, _768140, CObj_d1421c_54ec, CAnimLinkList_4de.
#include "LinkNode.h"
void __cdecl operator delete[](void*); // as in Pool.h: ??_V (0x8533b5)

// Shutdown frees the nodes with the array operator delete (0x414880); the animation cache's list
// (0x4de240) uses the scalar one: specialise this to 1 for it.
template <class T>
struct LinkListFreesScalar {
    enum { value = 0 };
};

template <class T>
struct CLinkList {
    CLinkNode<T> usedHead, usedTail, freeHead, freeTail; // +0x0, +0xc, +0x18, +0x24
    CLinkNode<T>* nodes;                                 // +0x30
    // all n nodes on the free list (this order of the header stores and the `while (i--)` loop through a
    // pointer to the free head give the original's code: 0x414800, 0x5d2ff0, 0x5dc9a0, 0x768140, 0x768240)
    void Init(int n) {
        nodes = new CLinkNode<T>[n];
        usedHead.next = &usedTail;
        freeHead.next = &freeTail;
        usedTail.prev = &usedHead;
        freeTail.prev = &freeHead;
        CLinkNode<T>* head = &freeHead;
        int i = n;
        while (i--)
            head->InsertAfter(&nodes[i]);
    }
    // a free node with the item, after the used head (0 if none is free)
    __declspec(noinline) CLinkNode<T>* Insert(const T& item) {
        CLinkNode<T>* n = freeHead.next;
        if (n != &freeTail) {
            n->data = item;
            n->Remove();
            usedHead.InsertAfter(n);
            return n;
        }
        return 0;
    }
    // the node goes back to the free list
    __declspec(noinline) void Remove(CLinkNode<T>* n) {
        n->Remove();
        freeHead.InsertAfter(n);
    }
    void Shutdown() {
        if (LinkListFreesScalar<T>::value)
            operator delete(nodes);
        else
            operator delete[](nodes);
        nodes = 0;
    }
    // every used node back onto the free list
    __declspec(noinline) void RemoveAll() {
        while (usedHead.next != &usedTail) {
            CLinkNode<T>* n = usedHead.next;
            n->next->prev = n->prev;
            n->prev->next = n->next;
            n->next = freeHead.next;
            freeHead.next->prev = n;
            n->prev = &freeHead;
            freeHead.next = n;
        }
    }
    // a free node with a copy of d, before the first used node whose key is not below d's; 0 if none free
    __declspec(noinline) CLinkNode<T>* InsertSorted(T* d) {
        CLinkNode<T>* n = usedHead.next;
        while (n != &usedTail && !(d->distance <= n->data.distance)) // T: AlphaObjectInfo (0x7681c0)
            n = n->next;
        CLinkNode<T>* f = freeHead.next;
        if (f == &freeTail)
            return 0;
        f->data = *d;
        f->next->prev = f->prev;
        f->prev->next = f->next;
        n = n->prev;
        f->next = n->next;
        n->next->prev = f;
        f->prev = n;
        n->next = f;
        return f;
    }
};

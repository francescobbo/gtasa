#include "PtrNode.h"
#include "PtrList.h"
#include "PtrListDouble.h"
// Boundary: CPtrNode (0x542290, 0x5422b0) and CPtrNodeDouble (0x5422e0, 0x542310): the two list node classes,
// one run of list helpers (from Core/SmallHelpers.cpp).

// 0x542290
void CPtrNode::AddToList(CPtrList* list) {
    next = list->head;
    list->head = this;
}

// 0x5422b0
void CPtrNode::RemoveFromList(CPtrList* list, CPtrNode* prev) {
    if (list->head == this) {
        list->head = next;
        return;
    }
    if (prev)
        prev->next = next;
}

// 0x5422e0
void CPtrNodeDouble::AddToList(CPtrListDouble* list) {
    prev = 0;
    next = list->first;
    if (list->first)
        list->first->prev = this;
    list->first = this;
}

// 0x542310
void CPtrNodeDouble::RemoveFromList(CPtrListDouble* list) {
    if (list->first == this)
        list->first = next;
    if (prev)
        prev->next = next;
    if (next)
        next->prev = prev;
}

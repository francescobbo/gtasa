#include "Fx.h"
// The effects' intrusive list (0x4b02c0-0x4b05a0): CFxListItem and CList. An object file of its own: the effects
// manager (Fx/FxManager.cpp) calls these and never inlines them.

// 0x4b02c0 target: ??0CFxListItem@@QAE@XZ
CFxListItem::CFxListItem() {
    prev = 0;
    next = 0;
}

// 0x4b02d0
CFxListItem::~CFxListItem() {}

// 0x4b02e0
CList::CList() {
    head = 0;
    tail = 0;
    count = 0;
}

// 0x4b02f0
CList::~CList() {}

// 0x4b0300 target: ?AddToFront@CList@@QAEHPAUCListLink@@@Z
int CList::AddToFront(CListLink* node) {
    CListLink* old = head;
    head = node;
    node->prev = 0;
    node->next = old;
    if (old)
        old->prev = node;
    else
        tail = node;
    return count++;
}

// 0x4b0340 target: ?Remove@CList@@QAEHPAUCListLink@@@Z
int CList::Remove(CListLink* node) {
    CListLink* next = node->next;
    CListLink* prev = node->prev;
    if (next)
        next->prev = prev;
    else
        tail = prev;
    if (prev)
        prev->next = next;
    else
        head = node->next;
    return count--;
}

// The original particle allocator calls this out of line.
// 0x4b0380 target: ?RemoveHead@CList@@QAEPAUCListLink@@XZ
CListLink* CList::RemoveHead() {
    CListLink* item = head;
    if (item) {
        if (item == tail) {
            --count;
            tail = 0;
            head = 0;
        } else {
            head = item->next;
            if (head)
                head->prev = 0;
            --count;
        }
        return item;
    }
    return 0;
}

// name: Android List_c::RemoveAll
// 0x4b03c0
void CList::RemoveAll() {
    head = 0;
    tail = 0;
    count = 0;
}

// 0x4b03d0
int CList::Func_4b03d0() { return count; }

// 0x4b03e0
int CList::AppendItem(CListLink* node) {
    CListLink* oldTail = tail;
    tail = node;
    node->prev = oldTail;
    node->next = 0;
    if (oldTail) {
        oldTail->next = node;
        return count++;
    }
    head = node;
    return count++;
}

// 0x4b0420
int CList::InsertAfterItem(CListLink* node, CListLink* existing) {
    CListLink* cur = head;
    while (cur && existing != cur)
        cur = cur->next;
    if (cur) {
        CListLink* oldNext = cur->next;
        cur->next = node;
        node->prev = cur;
        node->next = oldNext;
        if (oldNext)
            oldNext->prev = node;
        else
            tail = node;
    }
    return count++;
}

// 0x4b0480
int CList::InsertBeforeItem(CListLink* node, CListLink* existing) {
    CListLink* cur = head;
    while (cur && existing != cur)
        cur = cur->next;
    if (cur) {
        CListLink* oldPrev = cur->prev;
        cur->prev = node;
        node->prev = oldPrev;
        node->next = cur;
        if (oldPrev)
            oldPrev->next = node;
        else
            head = node;
    }
    return count++;
}

// 0x4b0510
CListLink* CList::Func_4b0510(CList* p0) { return p0->head; }

// 0x4b0520 target: ?GetAt@CList@@QAEPAUCListLink@@_NH@Z
CListLink* CList::GetAt(bool fromHead, int i) {
    if (fromHead) {
        CListLink* n = head;
        for (int k = 0; k < i; k++) {
            if (!n)
                return 0;
            n = n->next;
        }
        return n;
    }
    CListLink* n = tail;
    for (int k = 0; k < i; k++) {
        if (!n)
            return 0;
        n = n->prev;
    }
    return n;
}


// Small out-of-line accessors recovered from retail; original owning type is unestablished.
extern float gfLaRiotsLightMult; // 0x943ff0
// 0x4b0570
float Func_4b0570() { return gfLaRiotsLightMult; }

extern float gfLaRiotsLightMult; // 0x943ff0
// 0x4b0580
float Func_4b0580() { return gfLaRiotsLightMult; }

extern float gfLaRiotsLightMult; // 0x943ff0
// 0x4b0590
float Func_4b0590() { return gfLaRiotsLightMult; }

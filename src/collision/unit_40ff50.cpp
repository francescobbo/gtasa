#include "Placeable.h"
#include "Vector.h"
#include <math.h>
#include <windows.h>
#include <string.h>
#include <stdio.h>
#include "Pool.h"
#include "ColModel_41a.h"

// Unit 0x40ff50-0x419b40 (split from unit_40418d.cpp; start: low objmap boundary, behaviour agrees):
// collision helpers (box, line, plane link lists); most of the range is unwritten.
// ---- Collision model helpers (layout from the code below; names from behaviour).
struct CBox_40ffa0 {
    void Set(const CVector& mn, const CVector& mx);
    CVector min, max; // +0x0, +0xc
};

// 0x40ffa0
void CBox_40ffa0::Set(const CVector& mn, const CVector& mx) { min = mn; max = mx; }

struct CBox_4100c0 {
    void Set(const CVector& a, const CVector& b);
    CVector a;  // +0x0
    float pad_c;
    CVector b;  // +0x10
};
// 0x410080
CColLine_410* CColLine_410::Assign(const CColLine_410* o) {
    for (int i = 0; i < 6; i++)
        d[i] = o->d[i];
    s = o->s;
    c = o->c;
    return this;
}

// 0x4100c0
void CBox_4100c0::Set(const CVector& a_, const CVector& b_) { a = a_; b = b_; }

void Func_41c180();        // 0x41c180
extern int g_9dd14c_414;   // 0x9dd14c
// Doubly linked list of 12-byte nodes (item, prev, next): used head/tail, free head/tail, array.
struct CLinkNode_414800 { void* item; CLinkNode_414800* prev; CLinkNode_414800* next; };
struct CLinkList_414800 {
    void Init(int n); // 0x414800
    CLinkNode_414800 usedHead, usedTail, freeHead, freeTail;
    CLinkNode_414800* nodes; // +0x30
};
// n nodes, all on the free list
// 0x414800
void CLinkList_414800::Init(int n) {
    nodes = new CLinkNode_414800[n];
    freeHead.next = &freeTail;
    usedHead.next = &usedTail;
    usedTail.prev = &usedHead;
    freeTail.prev = &freeHead;
    for (int i = n - 1; i >= 0; i--) {
        CLinkNode_414800* p = &nodes[i];
        p->next = freeHead.next;
        freeHead.next->prev = p;
        p->prev = &freeHead;
        freeHead.next = p;
    }
}

extern CLinkList_414800 gList_9dd494; // 0x9dd494
// 0x414940
void Func_414940() {
    gList_9dd494.Init(0x32);
    g_9dd14c_414 = 0;
    Func_41c180();
}
extern CLinkNode_414 gPlanesFreeHead_9dd4ac;   // 0x9dd4ac
extern CLinkNode_414* gPlanesFreeNext_9dd4b4;  // 0x9dd4b4 (= gPlanesFreeHead_9dd4ac.next)
// gives the triangle planes' link back to the free list, then frees them
// 0x414ab0
void ColDataFreePlanes_414ab0(CColData_414* d) {
    if (!*(void**)(d->b + 0x1c))
        return;
    CLinkNode_414* n = d->GetPlanesLink();
    n->next->prev = n->prev;
    n->prev->next = n->next;
    n->next = gPlanesFreeNext_9dd4b4;
    gPlanesFreeNext_9dd4b4->prev = n;
    n->prev = &gPlanesFreeHead_9dd4ac;
    gPlanesFreeNext_9dd4b4 = n;
    d->RemoveTrianglePlanes();
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_914130; // 0x914130
// 0x899000 target: ??__Eg_9dd160@@YAXXZ
float g_9dd160 = g_914130 * 10.0; // 0x9dd160

// units.txt row 0x5601a0-0x56061a: CPlaceable (exe bring-up). The placeable keeps a simple
// transform (+0x4 position, +0x10 heading) until it gets a matrix link (+0x14) from the list at
// 0xc01600 (see unit_5596f8.cpp). Raw layout with the original vtable; fields by offset.
#include <math.h>

struct CMatrixLink_560 {
    float m[18];
    void* owner;
    CMatrixLink_560* prev;
    CMatrixLink_560* next;
};
struct CMatrixLinkList_560 {
    CMatrixLink_560* AddToList(); // 0x55f850
    CMatrixLink_560 usedHead, usedTail, keepHead, keepTail, freeHead, freeTail;
    CMatrixLink_560* links;
};
extern CMatrixLinkList_560 gMatrixLinks_560; // 0xc01600
extern void* const gVtbl_CPlaceable_8ae8a4[]; // 0x8ae8a4

struct CPlaceable_560 {
    CPlaceable_560();
    void FreeMatrix();            // 0x5603c0
    void AllocateStaticMatrix();  // 0x5604d0
    void AllocateMatrix();        // 0x560570
    void Destroy();
    void* const* vtbl;
    float x, y, z, heading;
    CMatrixLink_560* matrix;
};

// 0x5601a0
CPlaceable_560::CPlaceable_560() {
    x = 0.0f;
    vtbl = gVtbl_CPlaceable_8ae8a4;
    y = 0.0f;
    matrix = 0;
    z = 0.0f;
    heading = 0.0f;
}

static void Unlink_560(CMatrixLink_560* l) {
    l->next->prev = l->prev;
    l->prev->next = l->next;
}
static void LinkAfter_560(CMatrixLink_560* l, CMatrixLink_560* head) {
    l->next = head->next;
    head->next->prev = l;
    l->prev = head;
    head->next = l;
}

// gives the matrix back (position and heading kept in the simple transform)
// 0x5603c0
void CPlaceable_560::FreeMatrix() {
    CMatrixLink_560* l = matrix;
    float px = l->m[12], py = l->m[13], pz = l->m[14];
    float h = (float)atan2(-l->m[4], l->m[5]);
    x = px;
    y = py;
    z = pz;
    heading = h;
    matrix = 0;
    l->owner = 0;
    Unlink_560(l);
    LinkAfter_560(l, &gMatrixLinks_560.freeHead);
}

// a matrix on the keep list (never taken back), stealing the least recently used one if needed
// 0x5604d0
void CPlaceable_560::AllocateStaticMatrix() {
    if (matrix) {
        Unlink_560(matrix);
        LinkAfter_560(matrix, &gMatrixLinks_560.keepHead);
        return;
    }
    CMatrixLink_560* l = gMatrixLinks_560.freeHead.next;
    if (l != &gMatrixLinks_560.freeTail) {
        Unlink_560(l);
        LinkAfter_560(l, &gMatrixLinks_560.keepHead);
        l->owner = this;
        matrix = l;
        return;
    }
    ((CPlaceable_560*)gMatrixLinks_560.usedTail.prev->owner)->FreeMatrix();
    l = gMatrixLinks_560.AddToList();
    l->owner = this;
    matrix = l;
}

// a matrix on the used list (may be taken back), stealing the least recently used one if needed
// 0x560570
void CPlaceable_560::AllocateMatrix() {
    if (matrix)
        return;
    if (gMatrixLinks_560.freeHead.next == &gMatrixLinks_560.freeTail) {
        ((CPlaceable_560*)gMatrixLinks_560.usedTail.prev->owner)->FreeMatrix();
        if (gMatrixLinks_560.freeHead.next == &gMatrixLinks_560.freeTail) {
            ((CMatrixLink_560*)0)->owner = this; // sic: the original writes through NULL here
            matrix = 0;
            return;
        }
    }
    CMatrixLink_560* l = gMatrixLinks_560.freeHead.next;
    Unlink_560(l);
    LinkAfter_560(l, &gMatrixLinks_560.usedHead);
    l->owner = this;
    matrix = l;
}

extern int g_c015b0_560;              // 0xc015b0
extern CMatrixLink_560 g_c015b8_560;  // 0xc015b8
// ~CPlaceable: the matrix is given back (sic: the pointer is then left at 0xc015b8)
// 0x5604a0
void CPlaceable_560::Destroy() {
    vtbl = gVtbl_CPlaceable_8ae8a4;
    if (matrix) {
        FreeMatrix();
        g_c015b0_560--;
    }
    matrix = &g_c015b8_560;
}

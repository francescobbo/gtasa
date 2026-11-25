// units.txt row 0x5601a0-0x56061a: CPlaceable (exe bring-up). The placeable keeps a simple
// transform (+0x4 position, +0xc heading) until it gets a matrix link (+0x14) from the list at
// 0xc01600 (see unit_5596f8.cpp). Layout: include/Placeable.h.
#include <math.h>
#include "Placeable.h"

// 0x5601a0
CPlaceable::CPlaceable() {
    m_placement.x = 0.0f;
    m_placement.y = 0.0f;
    m_matrix = 0;
    m_placement.z = 0.0f;
    m_placement.heading = 0.0f;
}

static void Unlink_560(CMatrixLink* l) {
    l->next->prev = l->prev;
    l->prev->next = l->next;
}
static void LinkAfter_560(CMatrixLink* l, CMatrixLink* head) {
    l->next = head->next;
    head->next->prev = l;
    l->prev = head;
    head->next = l;
}

// gives the matrix back (position and heading kept in the simple transform)
// 0x5603c0
void CPlaceable::FreeMatrix() {
    CMatrixLink* l = m_matrix;
    float px = l->pos.x, py = l->pos.y, pz = l->pos.z;
    float h = (float)atan2(-l->up.x, l->up.y);
    m_placement.x = px;
    m_placement.y = py;
    m_placement.z = pz;
    m_placement.heading = h;
    m_matrix = 0;
    l->owner = 0;
    Unlink_560(l);
    LinkAfter_560(l, &gMatrixLinks.freeHead);
}

extern int g_c015b0_560;              // 0xc015b0
extern CMatrixLink g_c015b8_560; // 0xc015b8
// ~CPlaceable: the matrix is given back (sic: the pointer is then left at 0xc015b8)
// 0x5604a0
CPlaceable::~CPlaceable() {
    if (m_matrix) {
        FreeMatrix();
        g_c015b0_560--;
    }
    m_matrix = &g_c015b8_560;
}

// a matrix on the keep list (never taken back), stealing the least recently used one if needed
// 0x5604d0
void CPlaceable::AllocateStaticMatrix() {
    if (m_matrix) {
        Unlink_560(m_matrix);
        LinkAfter_560(m_matrix, &gMatrixLinks.keepHead);
        return;
    }
    CMatrixLink* l = gMatrixLinks.freeHead.next;
    if (l != &gMatrixLinks.freeTail) {
        Unlink_560(l);
        LinkAfter_560(l, &gMatrixLinks.keepHead);
        l->owner = this;
        m_matrix = l;
        return;
    }
    gMatrixLinks.usedTail.prev->owner->FreeMatrix();
    l = gMatrixLinks.AddToList();
    l->owner = this;
    m_matrix = l;
}

// a matrix on the used list (may be taken back), stealing the least recently used one if needed
// 0x560570
void CPlaceable::AllocateMatrix() {
    if (m_matrix)
        return;
    if (gMatrixLinks.freeHead.next == &gMatrixLinks.freeTail) {
        gMatrixLinks.usedTail.prev->owner->FreeMatrix();
        if (gMatrixLinks.freeHead.next == &gMatrixLinks.freeTail) {
            ((CMatrixLink*)0)->owner = this; // sic: the original writes through NULL here
            m_matrix = 0;
            return;
        }
    }
    CMatrixLink* l = gMatrixLinks.freeHead.next;
    Unlink_560(l);
    LinkAfter_560(l, &gMatrixLinks.usedHead);
    l->owner = this;
    m_matrix = l;
}

// 0x5605e0 target: ??_GCPlaceable@@UAEPAXI@Z

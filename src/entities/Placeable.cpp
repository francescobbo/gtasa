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
// 0x5601c0
bool CPlaceable::IsWithinArea_5601c0(float x1, float y1, float x2, float y2) {
    CVector* p = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
    CVector pos = *p;
    if (x2 < x1) {
        float t = x1;
        x1 = x2;
        x2 = t;
    }
    if (y2 < y1) {
        float t = y1;
        y1 = y2;
        y2 = t;
    }
    return pos.x >= x1 && pos.x <= x2 && pos.y >= y1 && pos.y <= y2;
}

// 0x560290
bool CPlaceable::IsWithinArea_560290(float x1, float y1, float z1, float x2, float y2, float z2) {
    CVector* p = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
    CVector pos = *p;
    if (x2 < x1) {
        float t = x1;
        x1 = x2;
        x2 = t;
    }
    if (y2 < y1) {
        float t = y1;
        y1 = y2;
        y2 = t;
    }
    if (z2 < z1) {
        float t = z1;
        z1 = z2;
        z2 = t;
    }
    return pos.x >= x1 && pos.x <= x2 && pos.y >= y1 && pos.y <= y2 && pos.z >= z1 && pos.z <= z2;
}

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

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_940078; // 0x940078
// 0x89ac50 target: ??__Eg_c015ac@@YAXXZ
float g_c015ac = g_940078 * 10.0; // 0xc015ac

#include "StaticObjects.h"
// 0x89ac90 target: ??__Eg_c01600@@YAXXZ
// 0x89d700 target: ??__Fg_c01600@@YAXXZ
CStatic_d55f9b0 g_c01600; // 0xc01600

// static initializers (.text$yc 0x898fa0-) and the globals they set
extern float g_9400e8; // 0x9400e8
// 0x89aca0 target: ??__Eg_c01888@@YAXXZ
float g_c01888 = g_9400e8 * 10.0; // 0xc01888

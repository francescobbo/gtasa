// units.txt row 0x5601a0-0x56061a: CPlaceable (exe bring-up). The placeable keeps a simple
// transform (+0x4 position, +0xc heading) until it gets a matrix link (+0x14) from the list at
// 0xc01600 (see unit_5596f8.cpp). Layout: include/Placeable.h.
#include <math.h>
#include "Placeable.h"
#include "StaticObjects.h"

int g_c015b0_560; // 0xc015b0
// a plain CMatrix (0x48 bytes: the list at 0xc01600 follows); CPlaceable's destructor points m_matrix at it
CMatrix g_c015b8_560(1.0f); // 0xc015b8
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; the header is Android's handlingMgr.h: static const GAME_ACCELERATION_CONST).
float gGameAccelerationConst_Placeable1 = 0.0004f; // 0x940078
// 0x89ac50 target: ??__EgGameAccelerationConstX10_Placeable1@@YAXXZ
float gGameAccelerationConstX10_Placeable1 = gGameAccelerationConst_Placeable1 * 10.0; // 0xc015ac
// static initializers (.text$yc 0x898fa0-) and the globals they set
float gGameAccelerationConst_Placeable2 = 0.0004f; // 0x9400e8
// 0x89aca0 target: ??__EgGameAccelerationConstX10_Placeable2@@YAXXZ
float gGameAccelerationConstX10_Placeable2 = gGameAccelerationConst_Placeable2 * 10.0; // 0xc01888
// The six head/tail links are built at compile time (their constructor only stores zeros); the initialiser only
// registers the destructor. ~CMatrixLinkList is implicit: it destroys the six links.
// 0x89ac90 target: ??__EgMatrixLinks@@YAXXZ
// 0x89d700 target: ??__FgMatrixLinks@@YAXXZ
CMatrixLinkList gMatrixLinks; // 0xc01600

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
bool CPlaceable::IsWithinArea(float x1, float y1, float x2, float y2) {
    CVector* p = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
    CVector pos = *p;
    if (x1 > x2) {
        float t = x1;
        x1 = x2;
        x2 = t;
    }
    if (y1 > y2) {
        float t = y1;
        y1 = y2;
        y2 = t;
    }
    if (pos.x >= x1 && pos.x <= x2 && pos.y >= y1 && pos.y <= y2)
        return true;
    return false;
}

// 0x560290
bool CPlaceable::IsWithinArea_560290(float x1, float y1, float z1, float x2, float y2, float z2) {
    CVector* p = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
    CVector pos = *p;
    if (x1 > x2) {
        float t = x1;
        x1 = x2;
        x2 = t;
    }
    if (y1 > y2) {
        float t = y1;
        y1 = y2;
        y2 = t;
    }
    if (z1 > z2) {
        float t = z1;
        z1 = z2;
        z2 = t;
    }
    if (pos.x >= x1 && pos.x <= x2 && pos.y >= y1 && pos.y <= y2 && pos.z >= z1 && pos.z <= z2)
        return true;
    return false;
}

// 0x5603c0
void CPlaceable::FreeMatrix() {
    CMatrixLink* l = m_matrix;
    CSimpleTransform t; // copied as a whole, like the original's temporaries
    t.x = l->pos.x;
    t.y = l->pos.y;
    t.z = l->pos.z;
    t.heading = atan2(-l->up.x, l->up.y);
    m_placement = t;
    m_matrix = 0;
    l->owner = 0;
    Unlink_560(l);
    LinkAfter_560(l, &gMatrixLinks.freeHead);
}

// 0x89ac70 target: ??__Eg_c015b8_560@@YAXXZ
// 0x89d6f0 target: ??__Fg_c015b8_560@@YAXXZ
// ~CPlaceable: the matrix is given back (sic: the pointer is then left at 0xc015b8)
// 0x5604a0
CPlaceable::~CPlaceable() {
    if (m_matrix) {
        FreeMatrix();
        g_c015b0_560--;
    }
    m_matrix = (CMatrixLink*)&g_c015b8_560; // sic: a CMatrix seen as a link
}

// a matrix on the keep list (never taken back), stealing the least recently used one if needed
// 0x5604d0
void CPlaceable::AllocateStaticMatrix() {
    if (m_matrix) {
        CMatrixLink* l = m_matrix;
        Unlink_560(l);
        LinkAfter_560(l, &gMatrixLinks.keepHead);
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
    if (gMatrixLinks.freeHead.next == &gMatrixLinks.freeTail)
        gMatrixLinks.usedTail.prev->owner->FreeMatrix();
    CMatrixLink* l;
    if (gMatrixLinks.freeHead.next != &gMatrixLinks.freeTail) {
        l = gMatrixLinks.freeHead.next;
        Unlink_560(l);
        LinkAfter_560(l, &gMatrixLinks.usedHead);
    } else {
        l = 0; // sic: the original writes through NULL here
    }
    l->owner = this;
    m_matrix = l;
}

// 0x5605e0 target: ??_GCPlaceable@@UAEPAXI@Z

// 0x55f9b0 target: ??1CMatrixLinkList@@QAE@XZ

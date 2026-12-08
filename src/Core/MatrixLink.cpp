// Boundary: unproven: objmap low at 0x55fcb0..0x560620; CMatrixLinkList (the link list of the matrices, 900 entries) and CPlaceable::SetMatrix next to it
#include "Vector.h"
#include "Maths.h"
#include <windows.h>
#include "Ped.h"
#include "Vehicle.h"
#include "Pool.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "PS2Keyboard.h"
#include "PlayerInfo.h"
#include "Camera.h"
#include "Sector.h"
#include "Common.h"
#include "PlayerPed.h"
#include "Wanted.h"
#include "Object.h"
#include "EntryExitManager.h"
extern unsigned char gPlayerIndex; // 0xc100bc

extern unsigned char gPlayerIndex; // 0xc100bc: current player index
static inline CVector* PosOf_560a(CPlaceable* e) {
    return e->m_matrix ? &e->m_matrix->pos : e->m_placement.GetPos();
}

// 0x55fcb0 target: ??0CMatrixLink@@QAE@XZ

// n links, all on the free list
// 0x55fcc0
void CMatrixLinkList::Init(int n) {
    links = new CMatrixLink[n];
    usedHead.next = &usedTail;
    freeHead.next = &freeTail;
    usedTail.prev = &usedHead;
    keepHead.next = &keepTail;
    keepTail.prev = &keepHead;
    freeTail.prev = &freeHead;
    for (int i = n - 1; i >= 0; i--) {
        CMatrixLink* l = &links[i];
        l->next = freeHead.next;
        freeHead.next->prev = l;
        l->prev = &freeHead;
        freeHead.next = l;
    }
}

// 0x5603b0
void Func_5603b0() { gMatrixLinks.Init(900); }

// 0x560620
void CPlaceable::SetMatrix_560620(CMatrix* m) {
    if (!m_matrix) {
        if (m->at.z == 1.0f) {
            CSimpleTransform t;
            t.x = m->pos.x;
            t.y = m->pos.y;
            t.z = m->pos.z;
            t.heading = (float)atan2(-m->up.x, m->up.y);
            m_placement = t;
            return;
        }
        AllocateMatrix();
    }
    m_matrix->CMatrix::operator=(*m);
}

// QueryPerformanceCounter, returned as a 64-bit value.

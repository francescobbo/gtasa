#include "Vector.h"
#include <windows.h>
#include "Placeable.h"
#include "Pool.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "Unk_56061a.h"

// Unit 0x56061a-0x560fe0 (no RTTI; end: low objmap boundary): matrix link list, FindPlayer* helpers.
class CUnk_56061a;
extern CUnk_56061a* g_c019b0; // 0xc019b0
extern char          gArr_c100d0[];  // 0xc100d0: 0x190-byte player records, +0 ped, +0xb0 another pointer
extern unsigned char gField_c100bc;  // 0xc100bc: current player index
extern char gArr_c100d0[];      // 0xc100d0: player records (0x190 bytes)
extern unsigned char gField_c100bc; // 0xc100bc
// 0x55fcb0
CMatrixLink::CMatrixLink() {
    m_attached = 0;
    m_ownsAttached = 0;
}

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
            CVector pos = m->pos;
            float h = atan2f(-m->up.x, m->up.y);
            m_placement.x = pos.x;
            m_placement.y = pos.y;
            m_placement.z = pos.z;
            m_placement.heading = h;
            return;
        }
        AllocateMatrix();
    }
    m_matrix->Func_5b1e10(m);
}

// QueryPerformanceCounter, returned as a 64-bit value.
// 0x560710
void CUnk_56061a_3::Func_560710(CUnk_56061a_3* p0, int a1) { field_14 = p0->field_0; field_18 = p0->field_4; field_1c = p0->field_8; field_58 = a1; }

// 0x560780
char CUnk_56061a::Func_560780() {
    if (field_b0) {
        return 1;
    }
    return field_dd != 0;
}

extern char* gPlayerPeds_560c[];  // 0xc100d0 (0x190 per player: ped +0)
extern unsigned char gPlayerIndex_560c; // 0xc100bc
// the player's position (its vehicle's when in one)
// 0x560ce0
float* FindPlayerCoors_560ce0(float* out, int player) {
    if (player < 0)
        player = gPlayerIndex_560c;
    char* p = gPlayerPeds_560c[player * 100];
    if (!p) {
        out[0] = out[1] = out[2] = 0;
        return out;
    }
    char* e = p;
    if ((*(unsigned*)(p + 0x46c) & 0x100) && *(char**)(p + 0x58c))
        e = *(char**)(p + 0x58c);
    float* v = *(char**)(e + 0x14) ? (float*)(*(char**)(e + 0x14) + 0x30) : (float*)(e + 4);
    out[0] = v[0];
    out[1] = v[1];
    out[2] = v[2];
    return out;
}

// the player's move speed (its vehicle's when in one)
// 0x560d60
CVector* FindPlayerSpeed_560d60(int player) {
    if (player < 0)
        player = gField_c100bc;
    char* p = *(char**)(gArr_c100d0 + player * 0x190);
    if ((*(unsigned*)(p + 0x46c) & 0x100) && *(char**)(p + 0x58c))
        return (CVector*)(*(char**)(p + 0x58c) + 0x44);
    return (CVector*)(p + 0x44);
}

// The vehicle of player i (current if < 0): ped (+0) whose flags +0x46c has 0x100 (in a vehicle)
// give its +0x58c; with b set the record's +0xb0 is preferred. NULL otherwise. Names from behaviour
// would need more evidence: placeholders.
// 0x560da0
void* Func_560da0(int i, bool b) {
    if (i < 0)
        i = gField_c100bc;
    char* rec = gArr_c100d0 + i * 0x190;
    char* ped = *(char**)rec;
    if (!ped || !(*(unsigned*)(ped + 0x46c) & 0x100))
        return 0;
    if (b && *(void**)(rec + 0xb0))
        return *(void**)(rec + 0xb0);
    return *(void**)(ped + 0x58c);
}

// the player's vehicle when its +0x590 type is 6, else 0
// 0x560e30
char* Func_560e30(int player) {
    if (player < 0)
        player = gField_c100bc;
    char* p = *(char**)(gArr_c100d0 + (player < 0 ? gField_c100bc : player) * 0x190);
    if (p && (*(unsigned*)(p + 0x46c) & 0x100) && *(char**)(p + 0x58c)) {
        p = *(char**)(gArr_c100d0 + (player < 0 ? gField_c100bc : player) * 0x190);
        char* v = p && (*(unsigned*)(p + 0x46c) & 0x100) ? *(char**)(p + 0x58c) : 0;
        if (*(int*)(v + 0x590) == 6) {
            p = *(char**)(gArr_c100d0 + (player < 0 ? gField_c100bc : player) * 0x190);
            if (p && (*(unsigned*)(p + 0x46c) & 0x100))
                return *(char**)(p + 0x58c);
        }
    }
    return 0;
}

// player's ped (player -1: the current player)
// 0x560ee0
char* Func_560ee0(int player) {
    if (player < 0)
        player = gField_c100bc;
    return *(char**)(gArr_c100d0 + player * 0x190);
}

extern char gPlayerIndex_560f[];        // 0xc100bc
extern char gPlayerInfos_560f[][400];   // 0xc100d0
// ped (+4) of player i (current if < 0)
// 0x560f00
char* FindPlayerPed_560f00(int i) {
    if (i < 0)
        i = (unsigned char)gPlayerIndex_560f[0];
    return *(char**)(gPlayerInfos_560f[i] + 4);
}

extern char g_9e0c01_560f;       // 0x9e0c01
extern CPlaceable gPlaceable_bfc448; // 0xbfc448 (its position: used while 0x9e0c01 is set)
// the vehicle of the current player (inline FindPlayerVehicle(-1) pattern)
static inline char* CurrentPlayerVehicle_560f() {
    char* p = *(char**)(gArr_c100d0 + gField_c100bc * 0x190);
    return p && (*(unsigned*)(p + 0x46c) & 0x100) ? *(char**)(p + 0x58c) : 0;
}
static inline CVector* PosOf_560f(char* e) {
    return *(char**)(e + 0x14) ? (CVector*)(*(char**)(e + 0x14) + 0x30) : (CVector*)(e + 4);
}
// position of the record's +0xb0 entity, else the current player's vehicle, else player's ped
// 0x560f20
CVector* Func_560f20(int player) {
    if (player < 0)
        player = gField_c100bc;
    if (g_9e0c01_560f) {
        CPlaceable* o = &gPlaceable_bfc448;
        return o->m_matrix ? &o->m_matrix->pos : (CVector*)&o->m_placement;
    }
    char* e = *(char**)(gArr_c100d0 + player * 0x190 + 0xb0);
    if (e)
        return PosOf_560f(e);
    char* p = *(char**)(gArr_c100d0 + gField_c100bc * 0x190);
    if (p && (*(unsigned*)(p + 0x46c) & 0x100) && *(char**)(p + 0x58c))
        return PosOf_560f(CurrentPlayerVehicle_560f());
    return PosOf_560f(*(char**)(gArr_c100d0 + player * 0x190));
}


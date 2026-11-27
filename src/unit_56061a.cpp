#include "Vector.h"
#include <windows.h>
#include "Ped.h"
#include "Vehicle.h"
#include "Pool.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "Unk_56061a.h"

// Unit 0x56061a-0x560fe0 (no RTTI; end: low objmap boundary): matrix link list, FindPlayer* helpers.
class CUnk_56061a;
extern CUnk_56061a* gQuadTreePool; // 0xc019b0
extern char          gArr_c100d0[];  // 0xc100d0: 0x190-byte player records, +0 ped, +0xb0 another pointer
extern unsigned char gField_c100bc;  // 0xc100bc: current player index
extern char gArr_c100d0[];      // 0xc100d0: player records (0x190 bytes)
extern unsigned char gField_c100bc; // 0xc100bc
static inline CVector* PosOf_560a(char* e) {
    return *(char**)(e + 0x14) ? (CVector*)(*(char**)(e + 0x14) + 0x30) : (CVector*)(e + 4);
}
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

// 0x560750
void CUnk_56061a::Func_560750(CEntity* e) {
    CEntity** slot = (CEntity**)((char*)this + 0xd8);
    if (*slot)
        (*slot)->CleanUpOldReference((void**)slot);
    *slot = e;
    if (e)
        e->RegisterReference((void**)slot);
}

// 0x560780
char CUnk_56061a::Func_560780() {
    if (field_b0) {
        return 1;
    }
    return field_dd != 0;
}

float GetATanOfXY(float x, float y); // 0x54cbd0
// keeps the vehicle with the best score: facing it (ped heading vs direction to it) times
// closeness (10 - dist); ties go to the later one
// 0x5607a0
void CUnk_56061a::Func_5607a0(CVehicle* veh, CPed* ped, float dist, float* bestScore, CVehicle** best) {
    CMatrix* pm = ped->m_matrix;
    float heading = GetATanOfXY(pm->up.x, pm->up.y);
    CVector* vp = PosOf_560a((char*)veh);
    CVector* pp = PosOf_560a((char*)ped);
    float dx = vp->x - pp->x;
    float dy = vp->y - pp->y;
    float diff = heading - GetATanOfXY(dx, dy);
    while (diff > 3.1415927410125732)
        diff -= 6.2831854820251465;
    while (diff < -3.1415927410125732)
        diff += 6.2831854820251465;
    if (diff < 0.0f)
        diff = -diff;
    float score = (float)((1.0 - diff / 6.2831854820251465) * (10.0 - dist));
    if (*bestScore <= score) {
        *bestScore = score;
        *best = veh;
    }
}

struct CPtrNode_560 {
    CEntity* item;      // +0x0
    CPtrNode_560* next; // +0x4
};
extern CPtrNode_560* gRepeatSectors[16 * 16][3]; // 0xc2c5f0 vehicles, peds, objects per repeat sector
extern unsigned short gScanCode; // 0xc100c0
void ClearScanCodes(); // 0x57c660
// an object (flag 0x2000 at +0x140, scan code not current) within 4.5 m (squared) of a point 1.5 m in
// front of the ped, scored by its sideways and forward offsets: the last one scoring under 1000
// (the scan code is bumped but not stored on the objects)
// 0x5608f0
CEntity* CUnk_56061a::Func_5608f0(CPed* ped) {
    CMatrix* m = ped->m_matrix;
    CVector half;
    half.x = (float)(m->up.x * 0.5);
    half.y = (float)(m->up.y * 0.5);
    half.z = (float)(m->up.z * 0.5);
    CVector off;
    off.x = (float)(half.x * 3.0);
    off.y = (float)(half.y * 3.0);
    off.z = (float)(half.z * 3.0);
    CEntity* found = 0;
    CVector* p = PosOf_560a((char*)ped);
    CVector c;
    c.x = p->x + off.x;
    c.y = p->y + off.y;
    c.z = p->z + off.z;
    float minX = (float)(c.x - 3.0), maxX = (float)(c.x + 3.0);
    float minY = (float)(c.y - 3.0), maxY = (float)(c.y + 3.0);
    int x0 = (int)(float)floor((float)(minX / 50.0 + 60.0));
    if (x0 <= 0)
        x0 = 0;
    int y0 = (int)(float)floor((float)(minY / 50.0 + 60.0));
    if (y0 <= 0)
        y0 = 0;
    int x1 = (int)(float)floor((float)(maxX / 50.0 + 60.0));
    if (x1 >= 0x77)
        x1 = 0x77;
    int y1 = (int)(float)floor((float)(maxY / 50.0 + 60.0));
    if (y1 >= 0x77)
        y1 = 0x77;
    if (gScanCode < 0xffff)
        gScanCode++;
    else {
        ClearScanCodes();
        gScanCode = 1;
    }
    if (y0 > y1)
        return 0;
    for (int y = y0; y <= y1; y++) {
        for (int x = x0; x <= x1; x++) {
            for (CPtrNode_560* n = gRepeatSectors[(y & 0xf) * 16 + (x & 0xf)][2]; n;) {
                char* e = (char*)n->item;
                n = n->next;
                CVector* ep = PosOf_560a(e);
                CVector d;
                d.x = ep->x - c.x;
                d.y = ep->y - c.y;
                d.z = ep->z - c.z;
                if (!(*(unsigned*)(e + 0x140) & 0x2000) || *(unsigned short*)(e + 0x2c) == gScanCode)
                    continue;
                if (!(d.x * d.x + d.y * d.y + d.z * d.z < 4.5f))
                    continue;
                CMatrix* pm = ped->m_matrix;
                float side = pm->right.y * d.y + pm->right.x * d.x + pm->right.z * d.z;
                side = (float)(fabsf(side) * 3.0);
                float fwd = pm->up.y * d.y + pm->up.x * d.x + pm->up.z * d.z;
                float score = fwd < 0.0f ? (float)(10.0 - fwd) : fwd;
                score = score + side;
                if (score < 1000.0)
                    found = (CEntity*)e;
            }
        }
    }
    return found;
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
CVector* FindPlayerSpeed(int player) {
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
void* FindPlayerVehicle_560da0(int i, bool b) {
    if (i < 0)
        i = gField_c100bc;
    int offset = i * 0x190;
    char* ped = *(char**)(gArr_c100d0 + offset);
    if (!ped || !(*(unsigned*)(ped + 0x46c) & 0x100))
        return 0;
    if (b && *(void**)(gArr_c100d0 + 0xb0 + offset))
        return *(void**)(gArr_c100d0 + 0xb0 + offset);
    return *(void**)(ped + 0x58c);
}

// Returns the player's current vehicle when occupied, otherwise the player ped.
// 0x560df0
char* Func_560df0_41e(int player) {
    if (player < 0)
        player = gField_c100bc;
    char* ped = *(char**)(gArr_c100d0 + player * 0x190);
    char* vehicle;
    if ((*(unsigned*)(ped + 0x46c) & 0x100) && (vehicle = *(char**)(ped + 0x58c)))
        return vehicle;
    return ped;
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
char* FindPlayerPed(int player) {
    if (player < 0)
        player = gField_c100bc;
    return *(char**)(gArr_c100d0 + player * 0x190);
}

extern char gPlayerIndex_560f[];        // 0xc100bc
extern char gPlayerInfos_560f[][400];   // 0xc100d0
// ped (+4) of player i (current if < 0)
// 0x560f00
char* FindPlayerWanted(int i) {
    if (i < 0)
        i = (unsigned char)gPlayerIndex_560f[0];
    return *(char**)(gPlayerInfos_560f[i] + 4);
}

extern char g_9e0c01;       // 0x9e0c01
extern CPlaceable gCamera; // 0xbfc448 (its position: used while 0x9e0c01 is set)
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
CVector* FindPlayerCoors_560f20(int player) {
    if (player < 0)
        player = gField_c100bc;
    if (g_9e0c01) {
        CPlaceable* o = &gCamera;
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

void TransformEntryExitPosition(float* pos); // 0x441c00

// 0x5610d0
float* Func_5610d0(float* out, int player) {
    *(CVector*)out = *FindPlayerCoors_560f20(player);
    TransformEntryExitPosition(out);
    return out;
}

// 0x561100
float Func_561100(int player) {
    CEntity* subject = *(CEntity**)(gArr_c100d0 + player * 0x190 + 0xb0);
    if (!subject) {
        int index = player < 0 ? gField_c100bc : player;
        CPed* ped = *(CPed**)(gArr_c100d0 + index * 0x190);
        subject = ped && (ped->field_46c & 0x100) ? (CEntity*)ped->field_58c : 0;
        if (!subject)
            subject = *(CPed**)(gArr_c100d0 + player * 0x190);
    }
    if (subject->m_matrix)
        return atan2f(-subject->m_matrix->up.x, subject->m_matrix->up.y);
    return *(float*)((char*)subject + 0x10);
}


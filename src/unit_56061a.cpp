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
extern CUnk_56061a* gQuadTreePool;  // 0xc019b0
extern char gArr_c100d0[];          // 0xc100d0: 0x190-byte player records, +0 ped, +0xb0 another pointer
extern unsigned char gField_c100bc; // 0xc100bc: current player index
extern char gArr_c100d0[];          // 0xc100d0: player records (0x190 bytes)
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
    m_matrix->Func_5b1e10(m);
}

// QueryPerformanceCounter, returned as a 64-bit value.
// 0x560710
void CUnk_56061a_3::Func_560710(CUnk_56061a_3* p0, int a1) {
    field_14 = p0->field_0;
    field_18 = p0->field_4;
    field_1c = p0->field_8;
    field_58 = a1;
}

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
    float diff = (double)heading - GetATanOfXY(PosOf_560a((char*)veh)->x - PosOf_560a((char*)ped)->x, PosOf_560a((char*)veh)->y - PosOf_560a((char*)ped)->y);
    while (diff > 3.1415927410125732)
        diff -= 6.2831854820251465;
    while (diff < -3.1415927410125732)
        diff += 6.2831854820251465;
    if (diff < 0.0f)
        diff = -diff;
    float score = (float)((1.0 - diff / 6.2831854820251465) * (10.0 - dist));
    if (score >= *bestScore) {
        *bestScore = score;
        *best = veh;
    }
}

struct CPtrNode_560 {
    CEntity* item;      // +0x0
    CPtrNode_560* next; // +0x4
};
extern CPtrNode_560* gRepeatSectors[16 * 16][3]; // 0xc2c5f0 vehicles, peds, objects per repeat sector
extern unsigned short gScanCode;                 // 0xc100c0
void ClearScanCodes();                           // 0x57c660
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
    float cx = c.x, cy = c.y, cz = c.z;
    int x0 = (int)(float)floor((float)((cx - 3.0) / 50.0 + 60.0));
    x0 = x0 > 0 ? x0 : 0;
    int y0 = (int)(float)floor((float)((cy - 3.0) / 50.0 + 60.0));
    y0 = y0 > 0 ? y0 : 0;
    int x1 = (int)(float)floor((float)((cx + 3.0) / 50.0 + 60.0));
    if (x1 >= 0x77)
        x1 = 0x77;
    int y1 = (int)(float)floor((float)((cy + 3.0) / 50.0 + 60.0));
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
                float dx = ep->x - cx;
                float dy = ep->y - cy;
                float dz = ep->z - cz;
                if (!(*(unsigned*)(e + 0x140) & 0x2000) || *(unsigned short*)(e + 0x2c) == gScanCode)
                    continue;
                if (!(dx * dx + dy * dy + dz * dz < 4.5f))
                    continue;
                float fwd = dz * m->up.z + dy * m->up.y + m->up.x * dx;
                if (m->up.z * dz + m->up.x * dx + m->up.y * dy < 0.0)
                    fwd = (float)(10.0 - fwd);
                float side = (float)(fabsf(m->right.z * dz + m->right.x * dx + m->right.y * dy) * 3.0);
                if (fwd + side < 1000.0)
                    found = (CEntity*)e;
            }
        }
    }
    return found;
}

extern char* gPlayerPeds_560c[];        // 0xc100d0 (0x190 per player: ped +0)
extern unsigned char gPlayerIndex_560c; // 0xc100bc
// the player's position (its vehicle's when in one)
// 0x560ce0
float* FindPlayerCoors_560ce0(float* out, int player) {
    if (player < 0)
        player = gPlayerIndex_560c;
    char* p = gPlayerPeds_560c[player * 100];
    if (!p) {
        out[2] = out[1] = out[0] = 0;
        return out;
    }
    char* veh = 0;
    if (*(unsigned*)(p + 0x46c) & 0x100)
        veh = *(char**)(p + 0x58c);
    unsigned* v = veh ? (unsigned*)(*(char**)(veh + 0x14) ? *(char**)(veh + 0x14) + 0x30 : veh + 4)
                      : (unsigned*)(*(char**)(p + 0x14) ? *(char**)(p + 0x14) + 0x30 : p + 4);
    unsigned* o = (unsigned*)out;
    o[0] = v[0];
    o[1] = v[1];
    o[2] = v[2];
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
    unsigned char cur = gField_c100bc;
    if (player < 0)
        player = cur;
    char* p = *(char**)(gArr_c100d0 + (player < 0 ? cur : player) * 0x190);
    if (p && (*(unsigned*)(p + 0x46c) & 0x100) && *(char**)(p + 0x58c)) {
        p = *(char**)(gArr_c100d0 + (player < 0 ? cur : player) * 0x190);
        char* v = p && (*(unsigned*)(p + 0x46c) & 0x100) ? *(char**)(p + 0x58c) : 0;
        if (*(int*)(v + 0x590) == 6) {
            p = *(char**)(gArr_c100d0 + (player < 0 ? cur : player) * 0x190);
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

extern char gPlayerIndex_560f[];      // 0xc100bc
extern char gPlayerInfos_560f[][400]; // 0xc100d0
// ped (+4) of player i (current if < 0)
// 0x560f00
char* FindPlayerWanted(int i) {
    if (i < 0)
        i = (unsigned char)gPlayerIndex_560f[0];
    return *(char**)(gPlayerInfos_560f[i] + 4);
}

extern char g_9e0c01;      // 0x9e0c01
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
    unsigned char cur = gField_c100bc;
    if (player < 0)
        player = cur;
    if (g_9e0c01)
        return PosOf_560f((char*)&gCamera);
    char* e = *(char**)(gArr_c100d0 + player * 0x190 + 0xb0);
    if (e)
        return PosOf_560f(e);
    char* p = *(char**)(gArr_c100d0 + cur * 0x190);
    if (p && (*(unsigned*)(p + 0x46c) & 0x100) && *(char**)(p + 0x58c))
        return PosOf_560f(*(char**)(*(char**)(gArr_c100d0 + cur * 0x190) + 0x58c));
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
    return subject->m_placement.heading;
}

// Field offsets follow the original object layout.
class CBulkView_56061a {
public:
    void Func_5606d0(unsigned char param_2);
    void Func_560c30(unsigned int* param_2);
    CVector* Func_560c80(CVector* out);
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x480];
    int field_480; // +0x480
};

// 0x5606d0
void CBulkView_56061a::Func_5606d0(unsigned char param_2) {
    int param_1 = (intptr_t)this;
    unsigned int* puVar1;

    puVar1 = (unsigned int*)(this->field_480 + 0x34);
    *puVar1 = *puVar1 ^ ((unsigned int)param_2 << 4 ^ *(unsigned int*)(this->field_480 + 0x34)) & 0x10;
    return;
}

// 0x560c30
void CBulkView_56061a::Func_560c30(unsigned int* param_2) {
    char* ped = *(char**)this;
    if ((*(unsigned int*)(ped + 0x46c) & 0x100) != 0) {
        char* veh = *(char**)(ped + 0x58c);
        if (veh) {
            *param_2 = *(unsigned int*)(veh + 0x44);
            unsigned int y = *(unsigned int*)(veh + 0x48);
            unsigned int z = *(unsigned int*)(veh + 0x4c);
            param_2[1] = y;
            param_2[2] = z;
            return;
        }
    }
    *param_2 = *(unsigned int*)(ped + 0x44);
    unsigned int y = *(unsigned int*)(ped + 0x48);
    unsigned int z = *(unsigned int*)(ped + 0x4c);
    param_2[1] = y;
    param_2[2] = z;
}

// 0x560c80
CVector* CBulkView_56061a::Func_560c80(CVector* out) {
    char* ped = *(char**)this;
    char* veh = 0;
    if ((*(unsigned int*)(ped + 0x46c) & 0x100) != 0)
        veh = *(char**)(ped + 0x58c);
    unsigned int* p = (unsigned int*)(veh ? PosOf_560a(veh) : PosOf_560a(ped));
    unsigned int* o = (unsigned int*)out;
    o[0] = p[0];
    unsigned int y = p[1];
    unsigned int z = p[2];
    o[1] = y;
    o[2] = z;
    return out;
}

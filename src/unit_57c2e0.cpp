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

// Unit 0x57c2e0-0x585a10 (split from unit_56061a.cpp; start: low objmap boundary): world add / remove and more.
class CUnk_56061a;
extern int g_c50f88[]; // 0xc50f88
extern char g_c100b4; // 0xc100b4
extern char g_c100b5; // 0xc100b5
extern char g_c100b6; // 0xc100b6
extern char g_c100ba; // 0xc100ba
extern char g_c100bb; // 0xc100bb
void Func_405f90(); // 0x405f90
class CUnk_6cb669;
extern CUnk_6cb669 g_949960; // 0x949960
extern float g_c100ac; // 0xc100ac
extern int g_c100b0; // 0xc100b0
extern char g_c100b7; // 0xc100b7
extern char g_c100b8; // 0xc100b8
extern char g_c100b9; // 0xc100b9

class CUnk_6cb669 { // placeholder: class unknown
public:
    int Func_6cda20(int*); // 0x6cda20
};

// 0x57c310
int Func_57c310(int a0) { return g_c50f88[a0]; }

// 0x57c3b0
void Func_57c3b0() { g_c100ac = 0.0f; g_c100b9 = 0; g_c100b8 = 0; g_c100b7 = 0; g_c100b0 = 0; }

// 0x57c3d0
void Func_57c3d0() {
    g_c100ac = 0.0f;
    g_c100bb = 0;
    g_c100ba = 0;
    g_c100b9 = 0;
    g_c100b8 = 0;
    g_c100b7 = 0;
    g_c100b6 = 0;
    g_c100b5 = 0;
    g_c100b4 = 0;
    g_c100b0 = 0;
    Func_405f90();
}

// CWorld add: rw matrix brought up to date, the entity put in its sectors; moving entities (not
// buildings / dummies, not static, not flag 0x40000) also go into the moving list
// 0x57c410
void WorldAdd_57c410(CEntity* e) {
    char* rw = (char*)e->m_rwObject;
    if (rw) {
        float* m = (float*)(*(char**)(rw + 4) + 0x10);
        if (e->m_matrix)
            e->m_matrix->UpdateRwMatrix(m);
        else
            e->m_placement.UpdateRwMatrix(m);
    }
    e->UpdateRwFrame();
    e->Add();
    unsigned char t = e->m_typeStatus & 7;
    if (t != 1 && t != 5 && !(e->m_flags & 4) && !(e->m_flags & 0x40000))
        ((CPhysical*)e)->AddToMovingList();
}

// CWorld remove: out of its sectors; vehicles, peds and objects also out of the moving list
// 0x57c480
void WorldRemove_57c480(CEntity* e) {
    e->Remove();
    unsigned char t = e->m_typeStatus & 7;
    if (t > 1 && t < 5)
        ((CPhysical*)e)->RemoveFromMovingList();
}

struct CPtrNode_57c {
    char* item;
    CPtrNode_57c* next;
};
extern CPtrNode_57c* gSectors_57c[120 * 120][2];      // 0xc103f0
extern CPtrNode_57c* gRepeatSectors_57c[16 * 16][3];  // 0xc2c5f0
// every entity's scan code cleared (before the 16-bit scan code wraps)
// 0x57c660
void ClearScanCodes_57c660() {
    for (int i = 0; i < 120 * 120; i++)
        for (int k = 0; k < 2; k++)
            for (CPtrNode_57c* n = gSectors_57c[i][k]; n; n = n->next)
                *(short*)(n->item + 0x2c) = 0;
    for (int i = 0; i < 16 * 16; i++)
        for (int k = 0; k < 3; k++)
            for (CPtrNode_57c* n = gRepeatSectors_57c[i][k]; n; n = n->next)
                *(short*)(n->item + 0x2c) = 0;
}

// 0x585a00
int CUnk_56061a::Func_585a00() { return g_949960.Func_6cda20(&field_8); }

#include <windows.h>
#include <string.h>
#include <stdio.h>
#include "Placeable.h"
#include <new>
#include "List_4b0300.h"

// Unit 0x6355d0-0x636ad0 (split from unit_627771.cpp; start: high objmap boundary).
// an entry of the 32 x 0x58 array at 0xca21e0 (built by the vector ctor iterator)
struct CEntry_6355d0 {
    CEntry_6355d0();
    CPair_4b02c0 field_0; // +0x0
    char pad_c[0x58 - 0xc];
};
// 0x6355d0
CEntry_6355d0::CEntry_6355d0() {}

class CPed;
// the IK chain manager at 0xca21e0 (secondary task slot 5 holds its task, see below)
struct CClass_ca21e0 {
    bool Func_635e00();
    bool Func_635f30(CPed* ped);  // 0x635f30 the ped has an IK task (slot 5, sub 0)
    int Func_635f70(CPed* ped);   // 0x635f70 its +0x28 (0x656570)
    void Func_636460(float t);    // 0x636460
    bool Func_636590(CPed* ped, float range); // 0x636590 (ecx unused)
    bool Func_636670(CPed* ped);  // 0x636670
    void Func_636750(int a1, CPed* ped, int a3, int a4, int a5, CVector* pos, bool a7, float a8, int a9,
                     int a10, char force); // 0x636750
    void Func_636020(CPed* ped, int t); // 0x636020
    bool Func_636060(int chain, CPed* ped); // 0x636060
};
struct CIKTaskMgr_636 {
    char* Func_6ad9d0(int slot);       // 0x6ad9d0 secondary task
    void Func_6adda0(void* task, int slot); // 0x6adda0
};
struct CIKTask_636 {
    char* Func_655df0(int i);          // 0x655df0
    void Func_655d70(void* t, int i);  // 0x655d70
    int Func_656570();                 // 0x656570
    void Func_656060(int t);           // 0x656060
    void Func_6564b0(int a1, CPed* ped, int a3, int a4, int a5, CVector pos, bool a7, float a8, int a9, int a10); // 0x6564b0
};
struct CIKNode_636 { void Func_636250(float t); }; // 0x636250
struct CPedV_636 { bool Func_5fbea0(); };         // 0x5fbea0
extern unsigned short gScanCode_c100c0_636;       // 0xc100c0
void ClearScanCodes_636();                        // 0x57c660
extern short g_bfcc78_636;                        // 0xbfcc78
extern CPlaceable gCamera_636;                    // 0xbfc448 (the camera's placeable part)
extern char g_ca21d4_636;                         // 0xca21d4
void* GetAssociation_636(void* clump, int id);    // 0x4e07c0
#include "Task.h"
struct CIKTask1c_636 { void* Ctor_655c20(); };   // 0x655c20 (0x1c task)
static inline void* NewTask_655c20(CIKTask1c_636* m) { return m->Ctor_655c20(); }
struct CIKTask5c_636 { void* Ctor_656210(int a1, int a3, int a4, int a5, CVector pos, bool a7, float a8, int a9, int a10); }; // 0x656210 (0x5c task)
// puts the 32 entries (0x58 bytes) on the free list at +0xb0c
// 0x635e00
bool CClass_ca21e0::Func_635e00() {
    char* self = (char*)this;
    for (int i = 0; i < 0x20; i++)
        ((CList_4b0300*)(self + 0xb0c))->AddToFront((CListNode_4b0300*)(self + i * 0x58));
    return true;
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_945e58; // 0x945e58
// 0x635f30
bool CClass_ca21e0::Func_635f30(CPed* ped) {
    CIKTask_636* t = (CIKTask_636*)((CIKTaskMgr_636*)((char*)ped->m_intelligence + 4))->Func_6ad9d0(5);
    if (!t)
        return false;
    return t->Func_655df0(0) != 0;
}

// 0x635f70
int CClass_ca21e0::Func_635f70(CPed* ped) {
    CIKTask_636* t = (CIKTask_636*)((CIKTaskMgr_636*)((char*)ped->m_intelligence + 4))->Func_6ad9d0(5);
    if (t) {
        CIKTask_636* s = (CIKTask_636*)t->Func_655df0(0);
        if (s)
            return s->Func_656570();
    }
    return 0;
}

// the ped's IK task (secondary slot 5) has chain `chain` (its sub task chain + 1)
// 0x636060
bool CClass_ca21e0::Func_636060(int chain, CPed* ped) {
    CIKTask_636* t = (CIKTask_636*)((CIKTaskMgr_636*)(*(char**)((char*)ped + 0x47c) + 4))->Func_6ad9d0(5);
    if (!t)
        return false;
    return t->Func_655df0(chain + 1) != 0;
}

// four passes over the chains at +0xb00 by their +0x55 pass byte: each entity's anim updated once
// (scan code), then the chain
// 0x636460
void CClass_ca21e0::Func_636460(float t) {
    char* self = (char*)this;
    for (int pass = 0; pass < 4; pass++) {
        unsigned short code;
        if (gScanCode_c100c0_636 < 0xffff) {
            code = gScanCode_c100c0_636 + 1;
        } else {
            ClearScanCodes_636();
            code = 1;
        }
        gScanCode_c100c0_636 = code;
        for (char* n = *(char**)(self + 0xb00); n; n = *(char**)(n + 4)) {
            if (pass != (unsigned char)n[0x55])
                continue;
            CEntity* e = *(CEntity**)(n + 8);
            if (e && *(unsigned short*)((char*)e + 0x2c) != code) {
                e->UpdateRpHAnim();
                *(unsigned short*)(*(char**)(n + 8) + 0x2c) = gScanCode_c100c0_636;
            }
            ((CIKNode_636*)n)->Func_636250(t);
            code = gScanCode_c100c0_636;
        }
    }
}

// whether the ped (alive, with a frame, visible) is within range of the camera (always in mode 7
// or for a range of 999 and more)
// 0x636590
bool CClass_ca21e0::Func_636590(CPed* ped, float range) {
    char* rw = *(char**)((char*)ped + 0x18);
    if (!rw || !(*(char**)(rw + 4) + 0x10))
        return false;
    if (!((CPedV_636*)ped)->Func_5fbea0() || !ped->Func_544140())
        return false;
    if (g_bfcc78_636 == 7)
        return true;
    if (!(range < 999.0))
        return true;
    CVector* cp = gCamera_636.m_matrix ? &gCamera_636.m_matrix->pos : (CVector*)&gCamera_636.m_placement;
    CVector* pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    float dx = pp->x - cp->x;
    float dy = pp->y - cp->y;
    float dz = pp->z - cp->z;
    float d2 = dx * dx + dy * dy + dz * dz;
    if (d2 > range * range)
        return false;
    return true;
}

// whether the ped may get an IK task now (in range, not in one of the anims 0x12b-0x12e); a ped
// flagged 0x400000 (+0x474) instead has its running one told to end (0x656060)
// 0x636670
bool CClass_ca21e0::Func_636670(CPed* ped) {
    if (!Func_636590(ped, 20.0f))
        return false;
    if (*(unsigned*)((char*)ped + 0x474) & 0x400000) {
        CIKTaskMgr_636* tm = (CIKTaskMgr_636*)((char*)ped->m_intelligence + 4);
        CIKTask_636* t = (CIKTask_636*)tm->Func_6ad9d0(5);
        if (t && t->Func_655df0(0)) {
            CIKTask_636* s = (CIKTask_636*)((CIKTask_636*)((CIKTaskMgr_636*)((char*)ped->m_intelligence + 4))->Func_6ad9d0(5))->Func_655df0(0);
            if (s)
                s->Func_656060(250);
        }
        return false;
    }
    if ((*(unsigned*)((char*)ped + 0x528) >> 4) & 1)
        return false;
    void* clump = *(void**)((char*)ped + 0x18);
    if (GetAssociation_636(clump, 0x12b) || GetAssociation_636(clump, 0x12c) || GetAssociation_636(clump, 0x12d))
        return false;
    return GetAssociation_636(*(void**)((char*)ped + 0x18), 0x12e) == 0;
}

// starts (or updates) the ped's IK task: the secondary slot 5 task is created when missing, its
// sub task 0 (0x5c) created or updated when the priority a10 allows
// 0x636750
void CClass_ca21e0::Func_636750(int a1, CPed* ped, int a3, int a4, int a5, CVector* pos, bool a7, float a8,
                                int a9, int a10, char force) {
    if (!force && (!Func_636670(ped) || g_ca21d4_636))
        return;
    CIKTaskMgr_636* tm = (CIKTaskMgr_636*)((char*)ped->m_intelligence + 4);
    CIKTask_636* t = (CIKTask_636*)tm->Func_6ad9d0(5);
    if (!t) {
        void* mem = CTask::operator new(0x1c);
        void* nt = mem ? NewTask_655c20((CIKTask1c_636*)mem) : 0;
        ((CIKTaskMgr_636*)((char*)ped->m_intelligence + 4))->Func_6adda0(nt, 5);
        t = (CIKTask_636*)((CIKTaskMgr_636*)((char*)ped->m_intelligence + 4))->Func_6ad9d0(5);
    }
    CVector v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (pos)
        v = *pos;
    CIKTask_636* s = (CIKTask_636*)t->Func_655df0(0);
    if (!s) {
        void* mem = CTask::operator new(0x5c);
        void* nt = mem ? ((CIKTask5c_636*)mem)->Ctor_656210(a1, a3, a4, a5, v, a7, a8, a9, a10) : 0;
        t->Func_655d70(nt, 0);
        return;
    }
    if (a10 < ((char*)s)[0x59])
        return;
    if (a7) {
        if (!((char*)s)[0x58])
            a7 = false;
    } else if (((char*)s)[0x58]) {
        Func_636020(ped, 250);
        return;
    }
    s->Func_6564b0(a1, ped, a3, a4, a5, v, a7, a8, a9, a10);
}

// 0x89bd30 target: ??__Eg_c9d018@@YAXXZ
float g_c9d018 = g_945e58 * 10.0; // 0xc9d018
extern float g_946370; // 0x946370
// 0x89bdc0 target: ??__Eg_ca21d8@@YAXXZ
float g_ca21d8 = g_946370 * 10.0; // 0xca21d8

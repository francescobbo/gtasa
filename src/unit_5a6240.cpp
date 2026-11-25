#include "Vector.h"
#include <windows.h>
#include "Placeable.h"
#include "Pool.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>

// Unit 0x5a6240-0x5a74b0 (split from unit_56061a.cpp; start: high objmap boundary).
// 0x5a6520
int Func_5a6520() { return 1; }

#include "List_4b0300.h"
struct CUnk_5a6240 { CUnk_5a6240(); CList_4b0300 m_list; };
struct CUnk_5a6260 { CUnk_5a6260(); CPair_4b02c0 m_pair; };
struct CUnk_5a6280 { CUnk_5a6280(); CPair_4b02c0 m_pair; CList_4b0300 m_list; };
struct CUnk_5a6320 { CUnk_5a6320(); CPair_4b02c0 m_pair; };

// 0x5a6240
CUnk_5a6240::CUnk_5a6240() {}
// 0x5a6260
CUnk_5a6260::CUnk_5a6260() {}
// 0x5a6280
CUnk_5a6280::CUnk_5a6280() {}
// 0x5a6320
CUnk_5a6320::CUnk_5a6320() {}

// 0x1c-byte records (list node first) handed out from a global array of 0x80
struct CRec_5a6560 {
    void* prev;                  // +0x0
    void* next;                  // +0x4
    int field_8;                 // +0x8
    char pad_c[0xc];
    unsigned char field_18;      // +0x18
    unsigned char field_19;      // +0x19
    unsigned char field_1a;      // +0x1a
    char pad_1b;
};
extern CRec_5a6560 gRecs_c3a570[0x80]; // 0xc3a570
extern unsigned short gNumRecs_c384f4; // 0xc384f4
struct CUnk_5a6560 {
    bool Func_5a6560(int a0, int a1, int a2, int a3, int a4, unsigned char a5, unsigned char a6, unsigned char a7);
    CList_4b0300 m_list; // +0x0
};
// takes the next free record (false when all 0x80 are used), fills it, puts it at the list's front;
// a1..a4 are unused
// 0x5a6560
bool CUnk_5a6560::Func_5a6560(int a0, int a1, int a2, int a3, int a4, unsigned char a5, unsigned char a6, unsigned char a7) {
    if (gNumRecs_c384f4 < 0x80) {
        CRec_5a6560* r = &gRecs_c3a570[gNumRecs_c384f4++];
        r->field_8 = a0;
        r->field_18 = a5;
        r->field_19 = a6;
        r->field_1a = a7;
        m_list.AddToFront((CListNode_4b0300*)r);
        return true;
    }
    return false;
}

#include "Unk_5a74b0.h"
// 0x5a67e0
CRec_5a7770::~CRec_5a7770() {}

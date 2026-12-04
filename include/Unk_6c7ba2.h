#pragma once
// Placeholders of row 0x6c7ba2-0x6c9550 (src/unit_6c7ba2.cpp): lists of peds and of points used to
// spread a group of peds over points (assignments in the globals at 0xca6e30-0xca70b4).
#include "Vector.h"
class CPed;
class CPedGroupMembership;

class CUnk_6c7ba2 { // placeholder: a flag byte
public:
    char field_0; // +0x0
};

// a list of up to 30 peds (0x7c bytes)
class CUnk_6c7ba2_4 {
public:
    void Func_6c7cd0();                       // 0x6c7cd0 cleared
    void Func_6c7d40(CPedGroupMembership* m); // 0x6c7d40 the group's members
    void Func_6c7da0();                       // 0x6c7da0 compacted (nulls removed)
    void Func_6c7e20(CPed* p);                // 0x6c7e20 appended
    void Func_6c8230(CPedGroupMembership* m); // 0x6c8230 the members whose intelligence 0x61e0c0 is 0
    void Func_6c82a0(int pedType);            // 0x6c82a0 the pool's peds of a type
    void Func_6c8310();                       // 0x6c8310 without the peds flagged 0x20 at +0x474
    void Func_6c83b0(int pedType);            // 0x6c83b0 the peds whose task 1000 targets a ped of the type
    void Func_6c8480(CUnk_6c7ba2_4* from);    // 0x6c8480 moves over the peds of from whose weapon 0x76dcb0 fails
    int count;                                // +0x0
    CPed* peds[30];                           // +0x4
};
typedef char CUnk_6c7ba2_4_size_check[sizeof(CUnk_6c7ba2_4) == 0x7c || sizeof(void*) != 4 ? 1 : -1];

// a list of up to 24 points (0x124 bytes)
class CUnk_6c7ba2_3 {
public:
    void Func_6c7e70(CVector p); // 0x6c7e70 appended
    int count;                   // +0x0
    CVector points[24];          // +0x4
};

// the points and which of them are taken (global at 0xca6e78)
class CUnk_6c7ba2_2 {
public:
    void Func_6c7e40(); // 0x6c7e40 cleared
    CUnk_6c7ba2_3 list; // +0x0
    char taken[24];     // +0x124
};
typedef char CUnk_6c7ba2_2_size_check[sizeof(CUnk_6c7ba2_2) == 0x13c || sizeof(void*) != 4 ? 1 : -1];

extern int g_ca6e30[8];        // 0xca6e30 per ped of g_ca7038: the index of its point / entity (-1: none)
extern int g_ca6e50[8];        // 0xca6e50 the same, scratch of 0x6c8ad0
extern CUnk_6c7ba2_2 g_ca6e78; // 0xca6e78
extern CUnk_6c7ba2_4 g_ca6fb8; // 0xca6fb8 entities to share out (0x6c9090)
extern CUnk_6c7ba2_4 g_ca7038; // 0xca7038 the peds being placed

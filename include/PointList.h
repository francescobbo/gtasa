#pragma once
// CPointList: up to 24 points, each with a "taken" flag (0x13c bytes). The global at 0xca6e78 is this
// class; a list of points without flags is its prefix (count and points, the same offsets).
#include "Vector.h"

class CPointList {
public:
    CPointList() { Func_6c7e40(); } // inline: 0x6c9260 inlines the clear into its local, 0x638f60 calls 0x6c7e40
    ~CPointList() {}                 // the global's atexit dtor 0x89de20 is empty
    void Func_6c7e40();          // 0x6c7e40 clears: count = 0, all taken flags off (name from gta-reversed: Empty)
    void Func_6c7e70(CVector p); // 0x6c7e70 appends p if there is room (name from gta-reversed: AddPoint)
    int count;                   // +0x0
    CVector points[24];          // +0x4
    char taken[24];              // +0x124
};
typedef char CPointList_size_check[sizeof(CPointList) == 0x13c || sizeof(void*) != 4 ? 1 : -1];

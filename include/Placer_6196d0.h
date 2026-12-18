#pragma once
#include "Vector.h"

// An empty class (name: placeholder). Every caller of 0x6196d0 passes the address of a 1-byte stack
// temporary in ecx (`lea ecx,[ebp-1]`, 0x62f1d2 / 0x631adb / 0x632995), and 0x6196d0 calls the other three
// without setting ecx: all four are __thiscall members that never use `this`.
class CPedGroupPlacer {
public:
    char Func_6186a0(int a0, int a1, CVector* a2, int type);                // 0x6186a0
    char Func_618be0(int a0, int a1, CVector* a2, int type);                // 0x618be0
    char Func_619130(int pedType, int n, CVector* pos, int type);           // 0x619130
    char PlaceGroup(int a0, int a1, CVector* a2, int type);                // 0x6196d0 types 0-3 and 5; others return garbage (sic)
};
extern const int gPedGroupPlacerMinGangSize; // 0x8b7348 (1) android CPedGroupPlacer::ms_minGangSize; defined in PlayerPedControl.cpp, loaded from memory by its readers (a const defined in a reader's unit folds the loads)
extern const int gPedGroupPlacerMaxGangSize; // 0x8b734c (5) android CPedGroupPlacer::ms_maxGangSize
typedef char CPlacer_6196d0_size_check[sizeof(CPedGroupPlacer) == 1 || sizeof(void*) != 4 ? 1 : -1]; // the 1-byte temporary at [ebp-1]

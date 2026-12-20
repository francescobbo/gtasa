#pragma once
#include "Vector.h" // CVector by value

// Static-only class: only its static functions are declared (names: Android symbols).

class CRoadBlocks {
public:
    static void RegisterScriptRoadBlock(CVector a, CVector b, unsigned char flag); // 0x4657f0
    static void ClearScriptRoadBlocks(); // 0x4658a0
};

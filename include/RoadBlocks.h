#pragma once
#include "Vector.h" // CVector by value

// Static-only class: only its static functions are declared.

class CRoadBlocks {
public:
    static void RegisterScriptRoadBlock(CVector a, CVector b, unsigned char flag); // 0x4657f0
    static void ClearScriptRoadBlocks(); // 0x4658a0
};

// declared for the units that call them (tools/declhome.py --move)
extern char gRoadBlockDone[0x145];                  // 0xabadd8
extern int gNumRoadBlocks;               // 0xabaf20
extern char gRoadBlocksActive;                      // 0xabaf24 (byte: road blocks active)
void CreateRoadBlockBetween_467(CVector a, CVector b, char flag);     // 0x466360
void GenerateRoadBlocks();                          // 0x467280

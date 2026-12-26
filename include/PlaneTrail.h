#pragma once
// CPlaneTrail: the trail of a plane, the last 16 positions and their times (the 0x100-byte layout: pos at 0, time at 0xc0). The 16 points are one every 2 s.
#include "Vector.h"

class CPlaneTrail {
public:
    __declspec(noinline) void Render(float brightness); // 0x734350 the trail as a line strip, fading over 30 s
    void Add(CVector p);                                // 0x7344b0
    CVector pos[16];   // +0x0
    unsigned time[16]; // +0xc0
};
typedef char CPlaneTrail_size_check[sizeof(CPlaneTrail) == 0x100 || sizeof(void*) != 4 ? 1 : -1];
extern CPlaneTrail gPlaneTrails_cd1950[3]; // 0xcd1950

// declared for the units that call them (tools/declhome.py --move)
extern char gDeletingObjects;       // 0xccef44 (set while deleting)
extern unsigned char gFontToken;   // 0xcd1c54
extern unsigned char gFontNewLine; // 0xcd1c55
extern bool gFontsLoaded;                 // 0xcd1c56
extern char* gFontBufferPtr;       // 0xcd1c50: write pointer into the buffer at 0xcd1c58
void ClearPlaneTrails_734540();
void Func_7342d0();            // 0x7342d0
void Func_7346d0();
void Func_734ac0();                                                                 // 0x734ac0
void Func_734b80();                 // 0x734b80 (the plane trails pass: calls RenderPlaneTrails)
void RenderPlaneTrails(); // 0x734590
void ShutdownEscalators();
extern unsigned char gFontProps[2][0xd2];
extern short gLineIndices_94cf18[38];
extern float g_ccef48;

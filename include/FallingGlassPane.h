#pragma once
#include "Matrix.h"
// CFallingGlassPane: one falling piece of a broken window (45 of them, gGlassPanes at 0xcd2178; src/Breakable/Glass.cpp).
// Name from gta-reversed's CFallingGlassPane (same 0x70 layout: matrix, velocity, three random numbers, created
// time, ground z, size, piece index, flags); the fields keep the names of the code that matched them:
// speed = m_Velocity, spin = m_RandomNumbers (the rotation), startTime = m_nCreatedTime, groundZ = m_fGroundZ,
// field_68 = m_fSize, shape = m_nPieceIndex, active = m_bExist, field_6e = m_bRenderShatter, slow = m_f6F.
class CFallingGlassPane {                // 0x70 bytes
public:
    CFallingGlassPane();                 // 0x738330
    ~CFallingGlassPane();                // 0x738340 (the matrix's destructor)
    void Update();                       // 0x738470 (the matrix rows spun, falls to the ground z)
    void Render();                       // 0x738e50 (into the temp Im3D batches)
    CMatrix m_Matrix;    // +0x0 rows +0x0, +0x10, +0x20, position +0x30
    float speed[3];      // +0x48
    float spin[3];       // +0x54
    unsigned startTime;  // +0x60
    float groundZ;       // +0x64
    float m_fSize;      // +0x68 size (gta-reversed, by use)
    unsigned char shape; // +0x6c one of the 5 light shapes (0x94d078, 0x18 each)
    char active;         // +0x6d
    char m_bRenderShatter;       // +0x6e (gta-reversed, by use)
    char slow;           // +0x6f slowed fall, no particles on landing
};
typedef char CFallingGlassPane_size_check[sizeof(CFallingGlassPane) == 0x70 || sizeof(void*) != 4 ? 1 : -1];
extern CFallingGlassPane gGlassPanes[45]; // 0xcd2178 (CGlass::aGlassPanes in gta-reversed)

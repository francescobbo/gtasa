#pragma once
#include "Vector.h"
// CColPoint: shared class of the units' copies CColPoint_41a, CColPoint_55, CColPoint_559, CColPoint_6ac, CColPoint_6db, CColPoint_768 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CColPoint {
public:
    CColPoint() {}                                    // empty (the static array of col points, used by CPhysical::ProcessCollisionRepeatSector, has a guard)  (from Physical.cpp)
    CVector point;                                    // +0x0
    float field_c;                                    // +0xc
    CVector normal;                                   // +0x10
    float field_1c;                                   // +0x1c
    unsigned char surfaceA;                           // +0x20 surface type of this side (name from behaviour)
    unsigned char field_21;                           // +0x21 piece type of side A (gta-reversed m_nPieceTypeA; the ped code reads it as the body part). 0x40ff50 copies +0x20/+0x21 and +0x23/+0x24 as 16-bit pairs: surface + piece of one CColSphere/CColBox/CColTriangle (CColSurface)
    unsigned char field_22;                           // +0x22 lighting of side A (gta-reversed m_nLightingA)
    unsigned char surfaceB;                           // +0x23 surface type of the other side (name from behaviour)
    unsigned char field_24[4];                        // +0x24 [0] piece type of side B (m_nPieceTypeB), [1] lighting of side B (m_nLightingB: read by 0x5b5f80 users), [2..3] unused (gta-reversed _align0x26)
    float field_28;                                   // +0x28 depth (0x5547c0, name from behaviour pending)
    CVector* Func_410400();                           // 0x410400 address of normal (+0x10)
    void Func_410480(char v);                         // 0x410480 sets surfaceA (+0x20)
    char Func_483720();                               // 0x483720 returns surfaceB (+0x23)
    void Func_47f3e0(float a0);                       // 0x47f3e0 sets normal.x (+0x10)
    void Func_48ecd0(char a0);                        // 0x48ecd0 sets the byte at +0x25 (in field_24)
    CColPoint* Assign(const CColPoint* o);            // 0x41aa00 operator= of the original (ret 4: returns this); skips +0xc, +0x1c, +0x24, +0x26
    unsigned char* GetSurfaceA_410460(unsigned char* out);      // 0x410460 the 3 bytes at +0x20
    void SetSurfaceB_4104a0(const unsigned char* in); // 0x4104a0 the 3 bytes at +0x23
    unsigned char* GetSurfaceB_4104c0(unsigned char* out);      // 0x4104c0
};
typedef char CColPoint_size_check[sizeof(CColPoint) == 0x2c || sizeof(void*) != 4 ? 1 : -1];

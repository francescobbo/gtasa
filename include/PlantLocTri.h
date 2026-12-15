#pragma once
#include "Vector.h"

struct CVector;
// Procedural plants: one triangle record (0x54 bytes), in the free / used lists linked by next / prev (free list
// 0xc908d4, used lists per plant type 0xc908d8; the array at 0xc90998 has 256 of them). Class name and layout
// from gta-reversed (CPlantLocTri: 4 vectors, radius, 3 seeds, 3 max plant counts, surface, lighting, flags, links),
// correlated by the offsets and the 0x5f7440 / 0x5f80e0 code of CustomPipelines.cpp; member names are the unit's own.
// The constructor 0x5f6f70 and the destructor 0x5f6f80 are empty (run by the static initialiser of the array).
class CPlantLocTri {
public:
    CPlantLocTri();  // 0x5f6f70
    ~CPlantLocTri(); // 0x5f6f80
    float field_0[12];       // +0x0 corners, then the centre (+0x24)
    float m_radius;          // +0x30
    float m_seeds[3];        // +0x34 one random seed per plant type
    short m_plantCounts[3];  // +0x40 triangle area times each plant type's density
    unsigned char m_surface; // +0x46 (0xfe / 0xff when released)
    unsigned char m_nLighting; // +0x47 (gta-reversed name; Func_5f80e0 stores its lighting argument here)
    unsigned char m_flags;   // +0x48 bits 0-2
    char pad_49[3];
    CPlantLocTri* m_next;                                                                                                                                      // +0x4c
    CPlantLocTri* m_prev;                                                                                                                                      // +0x50
    void Func_5f7440();                                                                                                                                        // 0x5f7440 back to the free list
    CPlantLocTri* Func_5f80e0(CVector* v0, CVector* v1, CVector* v2, unsigned char surface, unsigned char lighting, unsigned char flag0, unsigned char flag1); // 0x5f80e0
};
typedef char CPlantLocTri_size_check[sizeof(CPlantLocTri) == 0x54 || sizeof(void*) != 4 ? 1 : -1];

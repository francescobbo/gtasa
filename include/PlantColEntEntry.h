#pragma once
#include "PlantLocTri.h"

class CEntity;
// Procedural plants: one entity record (0x14 bytes; free list 0xc908e8, used 0xc908ec; 0xc95d98 has 40 of them)
// holding one triangle record per col triangle of the entity. Class name and layout from gta-reversed
// (CPlantColEntEntry), correlated by the offsets and the 0x5f7540 / 0x5f7610 code of CustomPipelines.cpp.
// The constructor 0x5f6f50 and the destructor 0x5f6f60 are empty (run by the static initialiser of the array).
class CPlantColEntEntry {
public:
    CPlantColEntEntry();  // 0x5f6f50
    ~CPlantColEntEntry(); // 0x5f6f60
    CEntity* m_entity;        // +0x0 (registered reference)
    CPlantLocTri** m_tris;    // +0x4
    unsigned short m_numTris; // +0x8
    char pad_a[2];
    CPlantColEntEntry* m_next;                                       // +0xc
    CPlantColEntEntry* m_prev;                                       // +0x10
    CPlantColEntEntry* AddEntry(CEntity* e);                      // 0x5f7540 takes it for e (0 without col triangles)
    void ReleaseEntry();                                              // 0x5f7610 back to the free list (gta-reversed, by behaviour)
};
typedef char CPlantColEntEntry_size_check[sizeof(CPlantColEntEntry) == 0x14 || sizeof(void*) != 4 ? 1 : -1];

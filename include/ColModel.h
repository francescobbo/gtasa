#pragma once
// CColModel: shared class of the units' copies CColModel_41a600, CColModel_4ce, CColModel_4d0, CColModel_4d0ef0, CColModel_4d1, CColModel_548, CColModel_5cf, CColModel_65d, CColModel_6f4 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
#include "Vector.h"
class CColData;
class CColModel {
public:
    CVector m_vecMin; // +0x0 gta-reversed: m_boundBox.m_vecMin
    CVector m_vecMax; // +0xc gta-reversed: m_boundBox.m_vecMax
    union {
        char pad_18[0x2c - 0x18]; // gta-reversed: m_boundSphere, m_nColSlot, flags (other units still index it)
        struct {
            CVector m_boundSphereCenter; // +0x18 gta-reversed m_boundSphere (CSphere: centre, radius)
            float m_boundSphereRadius;   // +0x24
            char m_colSlot;              // +0x28
            unsigned char m_flags;       // +0x29 bit 1: data in one block, bit 2: owns its data
        };
    };
    CColData* m_pColData; // +0x2c gta-reversed
    CColModel();          // 0x41a8c0
    ~CColModel();         // 0x41a480
    void RemoveCollisionVolumes();                                                         // 0x41a750 (name as in ColModel_41a.h)
    void AllocateData(int spheres, int boxes, int lines, int verts, int tris, bool disks); // 0x41a600 (boxes: 0x1c bytes at +0xc, lines: 0x20, 0x24 with disks, at +0x10)
    void AllocateData_41a730(int size);                                                    // 0x41a730 one block of size bytes (flag 2)
    void MakeMultipleAlloc();                                                              // 0x41a4c0 data in one block (flag 2) becomes separately allocated arrays
    void AllocateData_41a5a0();                                                            // 0x41a5a0 an empty data block (from Vehicle.cpp)
    CColModel& operator=(const CColModel& m);                                              // 0x41a540 (from Vehicle.cpp)
    void Func_40ffa0(const void* mn, const void* mx);                                      // 0x40ffa0 bounding box (min, max) at +0 (SetBox in other copies)
};

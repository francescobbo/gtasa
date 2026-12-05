#pragma once
// CColModel: shared class of the units' copies CColModel_41a600, CColModel_4ce, CColModel_4d0, CColModel_4d0ef0, CColModel_4d1, CColModel_548, CColModel_5cf, CColModel_65d, CColModel_6f4 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
#include <stddef.h>
#include "Vector.h"
#include "ColSphere.h"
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
    static void* operator new(size_t size);  // 0x41a9b0 one 0x30 slot of the col model pool (0xc018bc)
    static void operator delete(void* p);    // 0x41a9c0 back to the pool
    void RemoveCollisionVolumes();                                                         // 0x41a750 (name as in ColModel_41a.h)
    void AllocateData(int spheres, int boxes, int lines, int verts, int tris, bool disks); // 0x41a600 (boxes: 0x1c bytes at +0xc, lines: 0x20, 0x24 with disks, at +0x10)
    void AllocateData_41a730(int size);                                                    // 0x41a730 one block of size bytes (flag 2)
    void MakeMultipleAlloc();                                                              // 0x41a4c0 data in one block (flag 2) becomes separately allocated arrays
    void AllocateData_41a5a0();                                                            // 0x41a5a0 an empty data block (from Vehicle.cpp)
    CColModel& operator=(const CColModel& m);                                              // 0x41a540 (from Vehicle.cpp)
    void Func_40ffa0(const void* mn, const void* mx);                                      // 0x40ffa0 bounding box (min, max) at +0 (SetBox in other copies)
    inline void SetBoundSphere(float radius, const CVector& center); // CColSphere::Set (0x41aa60) on the bound sphere at +0x18 (it is a CColSphere: its surface is +0x28)
};
inline void CColModel::SetBoundSphere(float radius, const CVector& center) {
    ((CColSphere*)&m_boundSphereCenter)->Set(radius, center);
}

// The global col models (units 0x41b0e0 and 0x719630 construct them; each has its own static initializer).
extern CColModel gColModel_9e057c; // 0x9e057c clump (hier) models' col model (0x5ce6c0)
extern CColModel gCutColModels[20]; // 0x9e05b0 the special models 300..319 (0x30 each)
extern CColModel gColModel_9e0970; // 0x9e0970 ped models' col model (0x5d1e20)
extern CColModel gColModel_9e09a0; // 0x9e09a0 used while aiming (Ped.cpp)
extern CColModel gColModel_9e09d0; // 0x9e09d0 eight generic models, 0x30 apart (CModelInfo::Initialise 0x4d0a90 indexes them as one array)
extern CColModel gColModel_9e0a00; // 0x9e0a00
extern CColModel gColModel_9e0a30; // 0x9e0a30
extern CColModel gColModel_9e0a60; // 0x9e0a60
extern CColModel gColModel_9e0a90; // 0x9e0a90
extern CColModel gColModel_9e0ac0; // 0x9e0ac0
extern CColModel gColModel_9e0af0; // 0x9e0af0
extern CColModel gColModel_9e0b20; // 0x9e0b20
extern CColModel gColModel_9e0b50; // 0x9e0b50 weapon models' col model (0x5ce640)
extern CColModel gColModel[4];     // 0xcb9338 per-vehicle col models (index at vehicle +0x48b)

// Collision file loaders of the four COL versions (names from gta-reversed's CFileLoader::LoadCollisionModel / ...Ver2 / ...Ver3 / ...Ver4;
// here free functions). buf: the record after the 0x20-byte chunk header; the last argument is unused by all four.
void LoadCollisionModel(const char* buf, CColModel* col, const char* name);               // 0x547620 COLL (unit_546ce4.cpp)
void LoadCollisionModelVer2(const char* buf, int size, CColModel* col, const char* name); // 0x547e90 COL2 (AnimatedBuilding.cpp)
void LoadCollisionModelVer3(const char* buf, int size, CColModel* col, const char* name); // 0x547ca0 COL3
void LoadCollisionModelVer4(const char* buf, int size, CColModel* col, const char* name); // 0x547ab0 COL4

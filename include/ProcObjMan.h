#pragma once
#include "List_4b0300.h"
class CObject;
class CPlantLocTri;
struct CProcObjectListItem;
// The procedural object manager at 0xc44d20 (src/Plant/ProcObjectMan.cpp): the types read from
// data\procobj.dat and the nodes of the placed objects. Ctor 0x5bb170, dtor 0x5ba2a0.

// a procedural object type (0x48 bytes): placed on a surface, from data\procobj.dat
// name: gta-reversed Plant/ProcObjectMan.h ProcSurfaceInfo_c (no RTTI here)
struct CProcSurfaceInfo {
    CProcSurfaceInfo(); // 0x5ba0a0
    bool Init(const char* surface, const char* model, float spacing, float maxDist, int minRot, int maxRot,
              float f1c, float f20, float f24, float f28, float f2c, float f30, unsigned char b34,
              unsigned char b38);                                                                      // 0x5ba0c0
    CProcObjectListItem* Func_5ba580(float x, float y, float z, float nx, float ny, float nz, unsigned char kind); // 0x5ba580 draft (returns the node, its +0xc is set by the caller)
    __declspec(noinline) int Func_5bab40(const float* tri);                                                                 // 0x5bab40 draft (tri: 3 vertices, 9 floats)
    unsigned char surface;                                                                             // +0x0
    int model;                                                                                         // +0x4
    float spacing;                                                                                     // +0x8
    float invSpacingSq;                                                                                // +0xc
    float maxDistSq;                                                                                   // +0x10 (at most 80 squared)
    float minRot;                                                                                      // +0x14 radians
    float maxRot;                                                                                      // +0x18
    float field_1c[6];                                                                                 // +0x1c
    unsigned char field_34;                                                                            // +0x34
    char pad_35[3];
    float field_38;      // +0x38
    CList m_list; // +0x3c
};
typedef char CProcSurfaceInfo_size_check[sizeof(CProcSurfaceInfo) == 0x48 || sizeof(void*) != 4 ? 1 : -1];

// 0x14-byte nodes of the placed objects (a list node first); name: gta-reversed ProcObjectListItem
struct CProcObjectListItem {
    CProcObjectListItem();  // 0x5ba280
    CFxListItem m_node; // +0x0
    CObject* m_Obj;   // +0x8 the placed object (gta-reversed m_Obj, a CEntity*)
    CPlantLocTri* field_c; // +0xc the record (Func_5bb430 compares it)
    char field_10;         // +0x10 set when the object holds a matrix (m_numAllocatedMatrices)
    char pad_11[3];
};

// name: gta-reversed Plant/ProcObjectMan.h ProcObjectMan_c
struct CProcObjectMan {
    CProcObjectMan();                    // 0x5bb170
    ~CProcObjectMan();                   // 0x5ba2a0
    bool Init();                          // 0x5bb1f0
    void Func_5bb340();                   // 0x5bb340 (frees every placed object and clears the free list)
    void Func_5ba320();                   // 0x5ba320 (called each frame on the manager at 0xc44d20)
    void Func_5ba350();                   // 0x5ba350 (appends the types from data\procobj.dat, no reset)
    void Func_5ba340(CListLink* node); // 0x5ba340 (freeNodes.AddToFront(node))
    char Func_5bb3e0(CPlantLocTri* r); // 0x5bb3e0 (sum of Func_5bab40 over the types of the record's surface)
    void Func_5bb430(CPlantLocTri* r); // 0x5bb430 (removes the record's placed objects)
    int m_numAllocatedMatrices;                          // +0x0 (gta-reversed, by use)
    int numInfos;                         // +0x4
    CProcSurfaceInfo infos[0x80];         // +0x8
    CProcObjectListItem nodes[0x200];     // +0x2408
    CList freeNodes;               // +0x4c08
};
extern CProcObjectMan g_c44d20; // 0xc44d20

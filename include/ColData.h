#pragma once
#include <stddef.h>
#include "LinkList.h"
#include "ColFaceGroup.h"
struct CVector;
// CColData: shared class of the units' copies CColData_41a600, CColData_547, CColData_548, CColData_5f8, CColData_60d, CColData_747, CColData_749 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the 0x30-byte layout follows the original collision data.
class CColData {
public:
    CColData();                           // 0x419d90 (everything cleared, flags bits 0-2 too)
    unsigned CountShadowVertices();       // 0x5475b0 largest index in the shadow faces plus one (from Models/ModelFileLoad.cpp)
    int GetLineCount();              // 0x552e30
    int GetNumSpheres();                    // 0x410310 sign-extended count at +0
    class CColSphere* GetSphere(int i);    // 0x410320 sphere at +8 + i * 0x14
    void RemoveVolumes();                // 0x419dc0  (from Collision/ColModel.cpp)
    // The triangle planes (+0x1c) are one block with room for a pointer to the link of gColDataPlanesList
    // after them; the list keeps the most recently used 50 blocks (names from gta-reversed's CCollisionData).
    void CalculateTrianglePlanes();                   // 0x41a320 a plane per triangle, in one block
    void RemoveTrianglePlanes();                      // 0x41a420
    void SetLinkPtr(CLinkNode<CColData*>* link);      // 0x41a440 the link pointer, in the pointer-aligned slot after the last plane
    CLinkNode<CColData*>* GetLinkPtr();               // 0x41a460
    int GetNumFaceGroups();                           // 0x410340 with flag 2 (+7) the dword before the triangles (+0x18), else 0
    // The face groups are stored backwards before the triangles (flag 2 (+7) says they exist): the tail is the
    // 0x20 bytes right before them (group 0, then the group count).
    CColFaceGroupTail* GetFaceGroupTail() { return (CColFaceGroupTail*)m_pTriangles - 1; }
    CColFaceGroup* GetFaceGroup(int k) { return &GetFaceGroupTail()->group0 - k; }
    int GetFaceGroupCountUnchecked() { return GetFaceGroupTail()->count; } // the count without the flag test
    CColData* Copy(const CColData* o);   // 0x419e70 deep copy (arrays reallocated when the counts differ)
    void GetVertex(CVector* out, int i); // 0x41a380  (from CustomPipelines.cpp)
    void GetShadowVertex(CVector* out, int i); // 0x41a3d0 the same for the shadow mesh (+0x28)
    class CColLine* Func_552e40(int i);        // 0x552e40 &m_pLines[i]
    union {
        char field_0[6];
        struct {
            short m_nNumSpheres, m_nNumBoxes, m_nNumTriangles; // signed: the original loads them with movsx
        }; // +0x0/+0x2/+0x4
    };
    signed char m_nNoOfLines;   // +0x6 record count (0x552e30); name: Android CCollisionData::m_nNoOfLines (union with m_nNoOfDisks)
    unsigned char m_flags; // +0x7 flags (0x552e30); name: behaviour (the byte of Android CCollisionData's bits m_useDisksNotLines 1, m_useColModelSections 2, m_hasShadowTris 4)
    class CColSphere* m_pSpheres; // +0x8
    class CColBox* m_pBoxes;      // +0xc
    union {
        class CColLine* m_pLines; // +0x10 gta-reversed (CCollisionData::m_pLines; the vehicles' suspension lines)
        class CColDisk* m_pDisks; // +0x10 0x24-byte disks (MonsterTruck.cpp 0x6fca90: four, 0x90 bytes)
    };
    void* m_pVertices;                // +0x14
    class CColTriangle* m_pTriangles; // +0x18
    void* m_pTrianglePlanes;          // +0x1c
    int m_nNumShadowTriangles;        // +0x20 shadow collision data (0x419e70 copies it when flag 4)
    int m_nNumShadowVertices;         // +0x24 (cleared by the loader 0x547620)
    void* m_pShadowVertices;          // +0x28
    void* m_pShadowTriangles;         // +0x2c
};
typedef char CColData_size_check[sizeof(CColData) == 0x30 || sizeof(void*) != 4 ? 1 : -1];
typedef char CColData_spheres_offset_check[offsetof(CColData, m_pSpheres) == 0x8 || sizeof(void*) != 4 ? 1 : -1];
typedef char CColData_triangles_offset_check[offsetof(CColData, m_pTriangles) == 0x18 || sizeof(void*) != 4 ? 1 : -1];

void ColDataFreePlanes(CColData* d); // 0x414ab0 gives the triangle planes' link back to the free list, then frees them (Collision/CollisionTests.cpp)
extern CLinkList<CColData*> gColDataPlanesList; // 0x9dd494: used head/tail, free head 0x9dd4ac, free tail; node: +4 prev, +8 next

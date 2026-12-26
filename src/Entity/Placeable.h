#pragma once
#include "Matrix.h"
#include "Rect.h"
#include "Weapon.h"
class CPad;
// CPlaceable; the entity classes are in Entity.h, Physical.h, Ped.h, PlayerPed.h, Object.h,
// Vehicle.h, Automobile.h, Bike.h, Building.h and Dummy.h (one header per class family).
// Class family CPlaceable (RTTI; build/classes.tsv). Slot signatures:
// Argument counts from `ret imm`, return types from trivial overrides
// (void where no trivial override shows one). Args are `int` placeholders.
// Fields: only what matched/behavioural code proves (offsets commented); sizes asserted below.

// position + heading, used until the placeable gets a matrix (0x5600f0, 0x55fe30, 0x5603c0)
struct CSimpleTransform {                        // 0x10
    void UpdateMatrix(CMatrix* m);               // 0x5600f0 translation, then rotation about z
    void UpdateRwMatrix(RwMatrix* rw);            // 0x560070 the same into a RenderWare matrix
    void SetFromMatrix(CMatrix* m);                // 0x55fc60 this = the matrix's position and heading
    void Invert(const CSimpleTransform* t); // 0x560130 this = the inverse transform of t
    CVector* GetRight(CVector* out);             // 0x41db10 (cos, sin, 0) of the heading
    CVector* GetForward(CVector* out);           // 0x41db50 (-sin, cos, 0) of the heading
    CVector* GetPos() { return (CVector*)this; } // x, y, z read as a CVector (the placeable's position until it has a matrix)
    float x, y, z;                               // +0x0
    float heading;                               // +0xc
    void Func_43a7a0(float a0);                  // 0x43a7a0 sets the heading
};
// point v transformed by a simple transform t (rotation about z by heading, then translation)
void TransformSimple(CVector* out, const CSimpleTransform* t, const CVector* v); // 0x55fe30
void TransformVectorsSimple(CVector* out, int n, CSimpleTransform* t, CVector* in); // 0x55fff0 n vectors rotated by t's heading
void TransformVectors(CVector* out, int n, CMatrix* m, CVector* in);          // 0x55fac0 n vectors through the matrix (Physical.cpp)
class CPlaceable;
// a CMatrix in the list at 0xc01600, with its owner and list links (FindPlayer.cpp 0x55fcb0, 0x55fcc0)
struct CMatrixLink : CMatrix {
    CMatrixLink() { // 0x55fcb0 inline: the list's static initialiser (0x89ac90) has no constructor call left
        m_attached = 0;
        m_ownsAttached = 0;
    }
    CPlaceable* owner; // +0x48
    CMatrixLink* prev; // +0x4c
    CMatrixLink* next; // +0x50
};
// used (may be taken back), keep (static) and free lists, each between a head and a tail link
struct CMatrixLinkList {
    void Init(int n);               // 0x55fcc0 (name from behaviour)
    CMatrixLink* AddToList();       // 0x55f850
    void DeadCode_55f730(CMatrixLink* link); // 0x55f730 links link at the front of the used list (no unlink)
    void MoveToList1(CMatrixLink* link); // 0x55f8a0 moves link to the front of the used list
    void MoveToList2(CMatrixLink* link); // 0x55f8d0 moves link to the front of the keep list
    void MoveToFreeList(CMatrixLink* link); // 0x55f910 moves link to the front of the free list
    CMatrixLink usedHead, usedTail; // +0x0, +0x54
    CMatrixLink keepHead, keepTail; // +0xa8, +0xfc
    CMatrixLink freeHead, freeTail; // +0x150, +0x1a4
    CMatrixLink* links;             // +0x1f8
};
extern CMatrixLinkList gMatrixLinks; // 0xc01600
class CPlaceable {                   // vtable 0x8ae8a4
public:
    CPlaceable();                                                                         // 0x5601a0
    virtual ~CPlaceable();                                                                // 0x5604a0 (slot 0: scalar deleting dtor 0x5605e0)
    void FreeMatrix();                                                                    // 0x5603c0
    void AllocateStaticMatrix();                                                          // 0x5604d0
    void AllocateMatrix();                                                                // 0x560570
    void SetPosn(float x, float y, float z);                                              // 0x421d10 matrix position (or the placement's)
    void SetPosnV(CVector* v);                                                            // 0x4259e0 matrix position (or the placement's) from v
    void SetHeading(float h);                                                             // 0x440a80 (the matrix's SetRotateZOnly once it has one)
    CVector* GetPosition();                                                               // 0x404b30
    CVector* GetPositionCopy();                                                               // 0x4701d0 the same body: the second out-of-line copy of GetPosition (made in the unit 0x46f3a0; 0x404b30 is the other)
    // Direct access for objects that already have a matrix. GetMatrix() can allocate one.
    CMatrix& GetMatrixRef() { return *m_matrix; }
    CMatrixLink* GetMatrix();                                                             // 0x410120 allocated (from the placement) on first use the matrix's position, else the placement's
    CMatrixLink* Func_41cc30();                                                           // 0x41cc30 the raw m_matrix field, no allocation (out-of-line copy used by 0x6d2c90)
    CVector GetUp();                                                                      // 0x51adb0 returns matrix at +0x20, or world up
    __declspec(noinline) float GetHeading();                                                                // 0x444b40 from the matrix (atan2(-up.x, up.y)) or the placement
    float GetRoll();                                                                  // 0x421ca0 pitch of the matrix (0 without one)
    CVector GetRight();                                                                   // 0x41db90 matrix right, or (cos, sin, 0) of the heading
    void SetOrientation(float x, float y, float z);                                       // 0x43bee0
    bool IsWithinArea(float x1, float y1, float x2, float y2);                     // 0x5601c0 position inside the 2d box (corners in any order)
    bool IsWithinArea_560290(float x1, float y1, float z1, float x2, float y2, float z2); // 0x560290 the same in 3d
    void SetMatrix(CMatrix* m);                                                    // 0x560620 the placement when m is upright (at.z 1) and there's no matrix yet, else the matrix
    CVector* GetForward(CVector* out);                                                    // 0x41dbf0  (from Cheats.cpp)
    CSimpleTransform m_placement;                                                         // +0x4
    CMatrixLink* m_matrix;                                                                // +0x14 (0 until allocated)
};
typedef char CMatrixLink_size_check[sizeof(CMatrixLink) == 0x54 || sizeof(void*) != 4 ? 1 : -1];
typedef char CPlaceable_size_check[sizeof(CPlaceable) == 0x18 || sizeof(void*) != 4 ? 1 : -1];

// CamControl needs the body visible
// even at an out-of-line call so MSVC knows the requested mode survives it.
inline float CPlaceable::GetHeading() {
    if (m_matrix)
        return atan2(-m_matrix->up.x, m_matrix->up.y);
    return m_placement.heading;
}

// The position of a placeable (or anything with m_matrix / m_placement): the matrix's once it has one, else the
// placement's. The original inlines this at every use (0x404b30 and 0x4701d0 are its only out-of-line copies,
// see GetPosition). A macro, not an inline function: after about a dozen uses in one function MSVC stops
// inlining a helper, and an __forceinline helper compiles to add / jmp instead of the original's lea / test /
// jne / lea (0x459c10).
#define PLACEABLE_POS(e) ((e)->m_matrix ? &(e)->m_matrix->pos : (e)->m_placement.GetPos())

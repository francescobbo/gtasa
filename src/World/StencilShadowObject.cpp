// Boundary: unproven: the original calls 0x759f90 from 0x75a570 (a method of CStencilShadowObject, in Weather.cpp's unit); it is a separate object from Weather.cpp (found by inlining trial).
#include "Common.h"
#include "StencilShadowObject.h"
#include "Entity.h"
#include "ColModel.h"
#include "ColData.h"
#include "AEAudioPlatform.h"
#include "Vector.h"

// the record list heads (Weather.cpp defines them)
extern CStencilShadowObject* gStencilShadowFreeList; // 0xd0bba0
extern struct CStencilShadowObject* gStencilShadowUsedList; // 0xd0bba4
// moves rec from the list *from to the front of *to (Weather.cpp)
void MoveRec_759870(CStencilShadowObject** from, CStencilShadowObject** to, CStencilShadowObject* rec); // 0x759870

// stencil shadows on screen: claims a free record for entity id (kind 1 vehicle, 2 object) and gives it a triangle buffer; the
// shadow data of the entity supplies the triangle count. Returns this, or 0 when it cannot.
// 0x759f90
CStencilShadowObject* CStencilShadowObject::Init_759f90(CEntity* id, unsigned char kind) {
    if (kind == 0 || kind > 2)
        return 0;
    CColData* sd = id->GetColModel()->m_pColData;
    if (!sd || !(sd->m_flags & 4))
        return 0;
    int n = sd->m_nNumShadowTriangles;
    if (n <= 0)
        return 0;
    numTris = (short)n;
    f8 = n * 9;
    this->id = id;
    this->kind = (char)kind;
    fc = 0;
    data = (CVector*)RwMalloc(f8 * sizeof(CVector), 0);
    this->id->RegisterReference((CEntity**)this);
    MoveRec_759870(&gStencilShadowFreeList, &gStencilShadowUsedList, this);
    return this;
}

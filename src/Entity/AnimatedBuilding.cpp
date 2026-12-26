// 0x5479b0-0x5483f0: CPlaceable family overrides.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "ColStore.h"
#include "Building.h"
#include "DataGlobals.h"
#include "Dummy.h"
#include <string.h>
#include <math.h>
#include "ColDef.h"
#include "ColPool.h"
#include "ColModel.h"
#include "ColData.h"
#include "ColLine.h"
#include "ColBox.h"
#include "ColSphere.h"
#include "ColTriangle.h"
#include "Pool.h"
#include "BaseModelInfo.h"
#include "FileObjectInstance.h"
#include "tColFileHeader234.h"
#include "Glass.h"
#include "MemoryMgr.h"
#include "Object.h"
#include "AnimatedBuilding.h"

// Collision models in COL2 / COL3 / COL4 form: a header (bounds, counts, flags, file offsets of the
// arrays), then the arrays, copied into one block after a CColData whose pointers are
// rebased. The model owns the block (+0x29 bit 1); bit 0 of +0x29 comes from the file flags.

// 0x5479b0
CAnimatedBuilding::CAnimatedBuilding() {}

// 0x5479d0
void CEntity::Func_5479d0(unsigned char a0) { m_flagBits.bit5 = a0; }

// 0x5479f0
void CAnimatedBuilding::ProcessControl() {}

// 0x547a00
void CAnimatedBuilding::ProcessCollision() { m_flags |= 0x20; }

// a file offset becomes a pointer into the block the data was copied to (the offsets are relative to the file)
static void* RebaseCol_548(void* block, int off, int base) { return off ? (char*)block + off + base : 0; }
__forceinline static void LoadColVer234_548(const char* buf, int size, CColModel* col, int hdr, int ver) {
    const tColFileHeader234* h = (const tColFileHeader234*)buf;
    col->m_vecMin = h->boundMin;
    col->m_vecMax = h->boundMax;
    col->m_boundSphere.m_center = h->boundCenter;
    col->m_boundSphere.m_radius = h->boundRadius;
    unsigned flags = h->flags;
    col->m_flags ^= ((flags >> 1) ^ col->m_flags) & 1;
    if (size - hdr == 0)
        return;
    void* block = RwMalloc(size + sizeof(CColData) - hdr, 0);
    CColData* data = (CColData*)block;
    col->m_pColData = data;
    memcpy(data + 1, buf + hdr, size - hdr); // the arrays follow the CColData
    CColData* d = data;
    d->m_nNumSpheres = h->numSpheres;
    d->m_nNumBoxes = h->numBoxes;
    d->m_nNoOfLines = h->field_2e;
    d->m_nNumTriangles = h->numTriangles;
    d->m_flags &= 0xfe;
    if (ver == 2)
        d->m_flags &= 0xfb;
    d->m_flags ^= ((flags >> 2) ^ d->m_flags) & 2;
    int base = (int)sizeof(CColData) - hdr - 0x1c; // the arrays sit after the CColData in the block, after the header in the file
    if (ver >= 3)
        d->m_nNumShadowTriangles = h->numShadowTriangles;
    d->m_pSpheres = (CColSphere*)RebaseCol_548(block, h->spheresOffset, base);
    d->m_pBoxes = (CColBox*)RebaseCol_548(block, h->boxesOffset, base);
    d->m_pLines = (CColLine*)RebaseCol_548(block, h->linesOffset, base);
    d->m_pVertices = RebaseCol_548(block, h->verticesOffset, base);
    d->m_pTriangles = (CColTriangle*)RebaseCol_548(block, h->trianglesOffset, base);
    if (ver == 2) {
        d->m_pTrianglePlanes = 0;
        d->m_flags &= 0xfb;
        d->m_pShadowVertices = 0;
        d->m_pShadowTriangles = 0;
        d->m_nNumShadowVertices = 0;
    } else {
        d->m_pShadowVertices = RebaseCol_548(block, h->shadowVerticesOffset, base);
        d->m_pShadowTriangles = RebaseCol_548(block, h->shadowTrianglesOffset, base);
        if (h->shadowTrianglesOffset && h->shadowVerticesOffset && h->numShadowTriangles > 0)
            d->m_flags |= 4;
        else
            d->m_flags &= 0xfb;
        if (!(d->m_flags & 4))
            d->m_nNumShadowVertices = 0;
        else
            d->m_nNumShadowVertices = d->CountShadowVertices();
        d->m_pTrianglePlanes = 0;
    }
    col->m_flags |= 2;
}
// CAnimatedBuilding scalar deleting destructor (implicit dtor: ~CEntity, then CBuilding's
// operator delete out of line)
// 0x547a20 target: ??_GCAnimatedBuilding@@UAEPAXI@Z

// the first model of collision slot i (a free slot reads through a null pointer, sic)
// 0x547a50
int GetColSlotMinId_547a50(int i) {
    CColDef* d = gColPool->flags[i].free ? 0 : &gColPool->objects[i];
    return d->minId;
}

// 0x547a80
int GetColSlotMaxId_547a80(int i) {
    CColDef* d = gColPool->flags[i].free ? 0 : &gColPool->objects[i];
    return d->maxId;
}

// 0x547ab0
void LoadCollisionModelVer4(const char* buf, int size, CColModel* col, const char*) {
    LoadColVer234_548(buf, size, col, 0x5c, 4);
}

// 0x547ca0
void LoadCollisionModelVer3(const char* buf, int size, CColModel* col, const char*) {
    LoadColVer234_548(buf, size, col, 0x58, 3);
}

// 0x547e90
void LoadCollisionModelVer2(const char* buf, int size, CColModel* col, const char*) {
    LoadColVer234_548(buf, size, col, 0x4c, 2);
}

static inline float* GetPosition_548(CEntity* e) {
    return e->m_matrix ? &e->m_matrix->pos.x : &e->m_placement.x;
}
// a building / animated building (no object data) or a dummy object for an IPL instance, placed and
// flagged; its col slot's bounds grow by the entity's rect
// 0x548020
CEntity* CreateEntityForInstance(CFileObjectInstance* inst, const char*) {
    CBaseModelInfo* mi = gModelInfos[inst->model];
    if (!mi)
        return 0;
    CEntity* e;
    if (mi->m_nObjectInfoIndex == -1) {
        if (gModelInfos[inst->model]->GetModelType() == 5 && (mi->m_nFlags & 0x100))
            e = new CAnimatedBuilding;
        else
            e = new CBuilding;
        e->SetModelIndexNoCreate(inst->model);
        if (mi->m_nFlags & 0x10)
            e->m_flags |= 0x10000;
        if (mi->m_fDrawDistance >= 2.0f)
            goto placed;
    } else {
        e = new CDummyObject;
        e->SetModelIndexNoCreate(inst->model);
        if (!IsGlassModel(e) ||
            (gModelInfos[e->m_modelIndex]->m_nFlags & 0x7800) == 0x2800)
            goto placed;
    }
    e->m_flags &= 0xffffff7f;
placed:
    if (fabsf(inst->rot[0]) > 0.05f || fabsf(inst->rot[1]) > 0.05f ||
        ((inst->flags & 0x200) && inst->rot[0] != 0.0f && inst->rot[1] != 0.0f)) {
        inst->rot[0] = -inst->rot[0];
        inst->rot[1] = -inst->rot[1];
        inst->rot[2] = -inst->rot[2];
        e->AllocateStaticMatrix();
        float q[4] = {inst->rot[0], inst->rot[1], inst->rot[2], inst->rot[3]};
        if (!e->m_matrix) {
            e->AllocateMatrix();
            e->m_placement.UpdateMatrix(e->m_matrix);
        }
        e->m_matrix->SetRotate(q);
    } else {
        float h = inst->rot[2] >= 0.0f ? acos(inst->rot[3]) * -2.0f : acos(inst->rot[3]) * 2.0f;
        if (!e->m_matrix)
            e->m_placement.heading = h;
        else
            e->m_matrix->SetRotateZOnly(h);
    }
    float* p = GetPosition_548(e);
    p[0] = inst->pos[0];
    p[1] = inst->pos[1];
    p[2] = inst->pos[2];
    unsigned f = inst->flags;
    if (f & 0x400) e->m_flags |= 0x100000;
    if (f & 0x800) e->m_flags |= 0x40000000;
    if (f & 0x1000) e->m_flags |= 0x80000000;
    if (f & 0x100) e->m_flags |= 0x20000000;
    e->m_areaCode = (unsigned char)f; // +0x2f
    e->m_lodIndex = inst->lod; // the lod index sits in the pointer field until the IPL loader resolves it (IplStore.cpp)
    if ((unsigned)inst->model == gModelId_93ff3c) {
        if (!e->m_matrix) {
            e->AllocateMatrix();
            e->m_placement.UpdateMatrix(e->m_matrix);
        }
        e->AllocateStaticMatrix();
        if (!e->m_matrix) {
            e->AllocateMatrix();
            e->m_placement.UpdateMatrix(e->m_matrix);
        }
        SetTilt_5b60d0(e->m_matrix, 1.3508849f);
    }
    CBaseModelInfo* emi = gModelInfos[e->m_modelIndex];
    CColModel* col = emi->m_pColModel;
    if (col) {
        if (!((char)col->m_flags & 1))
            e->m_flags &= 0xfffffffe;
        else {
            unsigned char slot = (unsigned char)col->m_colSlot;
            if (slot) {
                CRect r;
                ((CRect*)GetColDef_41b590(slot))->Include(e->GetBoundRect(&r));
            }
        }
        float* q = GetPosition_548(e);
        if (mi->m_pColModel->m_vecMin.z + q[2] < 0.0f)
            e->m_flags |= 0x100000;
    }
    return e;
}

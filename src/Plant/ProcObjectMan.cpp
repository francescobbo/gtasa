#include "ModelInfoClasses.h"
#include "Object.h"
#include "Maths.h"
#include "SurfaceInfos.h"
#include "List_4b0300.h"
#include "Pool.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "BaseModelInfo.h"
#include "ProcObjMan.h"
#include "Camera.h"
#include "Pools.h"
#include "ObjectInfo.h"
#include "ColModel.h"
#include "PlantLocTri.h"
#include "DataGlobalsC.h"
#include "Zone.h"
#include "rw_min.h"
#include "FileIO.h"
#include "World.h"
#include "ProcObjectMan.h"
// 0x5b9e0b-0x5bb500: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.


// Ownership inferred from monotone .bss order between surrounding globals.
unsigned short gNumTempObjects; // 0xc41b10
char g_c41b12_p2;           // 0xc41b12
// 0x89b620 target: ??__EgProcObjMan@@YAXXZ
// 0x89d9b0 target: ??__FgProcObjMan@@YAXXZ
CProcObjectMan gProcObjMan; // 0xc44d20 (its freeNodes is the list at 0xc49928)
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies).
float gGameAccelerationConst_ProcObjectMan1 = 0.0004f; // 0x9435b4
// 0x89b5c0 target: ??__EgGameAccelerationConstX10_ProcObjectMan1@@YAXXZ
float gGameAccelerationConstX10_ProcObjectMan1 = gGameAccelerationConst_ProcObjectMan1 * 10.0; // 0xc41b0c
float gGameAccelerationConst_ProcObjectMan2 = 0.0004f; // 0x9435d0
// 0x89b5e0 target: ??__EgGameAccelerationConstX10_ProcObjectMan2@@YAXXZ
float gGameAccelerationConstX10_ProcObjectMan2 = gGameAccelerationConst_ProcObjectMan2 * 10.0; // 0xc41b14

// Shape of CPool::IsValidPtr inlined (the out-of-line copy is 0x5b8ea0); written out here because only the
// separate free-slot return gives the original's `test byte,0x80` and block order.
static inline bool ObjectPoolIsValidPtr_5b9e10(ObjectPool<CCutsceneObject>* pool, CCutsceneObject* p) {
    int index = pool->GetIndex(p);
    if (index < 0 || index >= pool->size)
        return false;
    if (pool->flags[index].free)
        return false;
    return true;
}
// 0x5b9e10
bool IsValidPoolObject_5b9e10(CEntity* entity) {
    if (!ObjectPoolIsValidPtr_5b9e10(gObjectPool, (CCutsceneObject*)entity))
        return false;
    if (!(entity->m_flags & 0x100))
        return ((CObject*)entity)->m_pCollisionList.first ? true : false; // entity is from the object pool
    return true;
}

// 0x5b9e80
void CObject::Func_5b9e80(float a0) { m_airResistance = a0; }

// 0x5b9e90
void CObject::Func_5b9e90(float a0) { m_buoyancyConstant = a0; } // the original stores the float's bits

// name from behaviour: stores (x, y, z) in m_vecCentreOfMass
// 0x5b9ea0
void CObject::SetCentreOfMass(float a0, float a1, float a2) throw() {
    CVector v;
    v.x = a0;
    v.y = a1;
    v.z = a2;
    m_vecCentreOfMass = v;
}

// 0x5b9ee0
void CObject::Func_5b9ee0(char a0) { m_damageEffect = a0; }

// the object's physics data from its model's record (the default one: immovable)
// 0x5b9ef0
void Func_5b9ef0(int model, CObject* o) {
    short idx = gModelInfos[model]->m_nObjectInfoIndex;
    if (idx == -1) {
        o->m_mass = 99999.0f;
        o->m_turnMass = 99999.0f;
        o->m_objectData = gObjectData;
        o->m_physicalFlags = (o->m_physicalFlags & ~2) | 0x80000c;
        return;
    }
    CObjectInfo* r = &gObjectData[idx];
    o->m_objectData = r;
    o->m_mass = r->mass;
    o->m_turnMass = r->turnMass;
    o->m_airResistance = r->airResistance;
    o->m_elasticity = r->elasticity;
    o->m_buoyancyConstant = r->buoyancy;
    o->m_damageEffect = r->colDamageEffect;
    if (r->mass >= 99998.0f) {
        o->m_physicalFlags = (o->m_physicalFlags & ~2) | 0xc;
        if (!r->colDamageEffect)
            o->m_physicalFlags |= 0x800000;
    }
    switch (r->specialColResponse) {
        case 6:
            o->m_physicalFlags |= 0x20;
            o->m_objectFlags &= ~0xc000;
            return;
        case 7:
            o->m_physicalFlags |= 0x2c;
            o->m_objectFlags = (o->m_objectFlags & ~0x8000) | 0x4000;
            return;
        case 8:
            o->m_physicalFlags |= 0x40;
            o->m_vecCentreOfMass.x = 0.0f;
            o->m_vecCentreOfMass.y = 0.0f;
            o->m_vecCentreOfMass.z = (float)(gModelInfos[model]->m_pColModel->m_vecMin.z * 0.800000011920929);
            return;
        case 9:
            o->m_physicalFlags = (o->m_physicalFlags & ~2) | 0x80;
            return;
    }
}

// 0x5ba0a0
CProcSurfaceInfo::CProcSurfaceInfo() {}
// 0x5ba0b0 target: ??1CProcSurfaceInfo@@QAE@XZ

// false when the model is unknown
// 0x5ba0c0
bool CProcSurfaceInfo::Init(const char* surfaceName, const char* modelName, float sp, float maxDist, int rot0, int rot1,
                            float f1c, float f20, float f24, float f28, float f2c, float f30, unsigned char b34,
                            unsigned char b38) {
    surface = (unsigned char)gSurfaceInfos.GetSurfaceIdFromName(surfaceName);
    if (!GetModelInfoByName(modelName, &model))
        return false;
    if (maxDist > 80.0f)
        maxDist = 80.0f;
    spacing = sp;
    field_34 = b34;
    invSpacingSq = 1.0f / (sp * sp);
    maxDistSq = maxDist * maxDist;
    minRot = (float)(rot0 / 180.0 * PI);
    maxRot = (float)(rot1 / 180.0 * PI);
    field_1c[0] = f1c;
    field_1c[1] = f20;
    field_1c[2] = f24;
    field_1c[3] = f28;
    field_1c[4] = f2c;
    field_1c[5] = f30;
    field_38 = (float)b38;
    return true;
}

// 0x5ba180
bool CObject::Func_5ba180(float a0, float a1, float a2, float a3, float a4, float a5, float a6, float a7, float a8, float a9, float a10, float a11, float a12, float a13, float* p14) {
    if (0.0f >= ((a3 - a1) * (a2 - a5) + (a2 - a0) * (a6 - a3))) {
        if (0.0f >= ((a9 - a6) * (a5 - a0) + (a5 - a8) * (a6 - a1))) {
            if (0.0f >= ((a3 - a9) * (a8 - a0) + (a9 - a1) * (a8 - a2))) {
                *p14 = (a0 * -a11 - a1 * a12 - (-(a4 * a13 + (a2 * a11 + a3 * a12)))) / a13;
                return true;
            }
            return false;
        }
    }
    return false;
}

// 0x5ba280
CProcObjectListItem::CProcObjectListItem() {}
// 0x5ba290 target: ??1CProcObjectListItem@@QAE@XZ

// 0x5ba2a0
CProcObjectMan::~CProcObjectMan() {}

// 0x5bb170
CProcObjectMan::CProcObjectMan() {}

// all nodes on the free list, then the types from data\procobj.dat
// 0x5bb1f0
bool CProcObjectMan::Init() {
    for (int i = 0; i < 0x200; i++)
        freeNodes.AddToFront((CListLink*)&nodes[i]);
    numInfos = 0;
    FILE* f = FileOpen("data\\procobj.dat", "r");
    for (char* l = LoadLine(f); l; l = LoadLine(f)) {
        if (*l == '#' || *l == '\0')
            continue;
        char surface[0x40], model[0x40];
        float sp, maxDist, f1c, f20, f24, f28, f2c, f30;
        int rot0, rot1, b34, b38;
        sscanf(l, "%s %s %f %f %d %d %f %f %f %f %f %f %d %d", surface, model, &sp, &maxDist, &rot0, &rot1, &f1c, &f20,
               &f24, &f28, &f2c, &f30, &b34, &b38);
        infos[numInfos].Init(surface, model, sp, maxDist, rot0, rot1, f1c, f20, f24, f28, f2c, f30, (unsigned char)b34,
                             (unsigned char)b38);
        numInfos++;
    }
    FileClose(f);
    m_numAllocatedMatrices = 0;
    return true;
}

// (called by CGame::Shutdown and ShutDownForRestart)
// 0x5bb340
void CProcObjectMan::Exit() {
    for (int i = 0; i < numInfos; i++) {
        CProcObjectListItem* node = (CProcObjectListItem*)infos[i].m_list.head;
        while (node) {
            CProcObjectListItem* next = (CProcObjectListItem*)node->m_node.next;
            infos[i].m_list.Remove((CListLink*)node);
            gProcObjMan.freeNodes.AddToFront((CListLink*)node);
            node->m_Obj->DeleteRwObject();
            WorldRemove(node->m_Obj);
            delete node->m_Obj;
            node->m_Obj = 0;
            node = next;
        }
    }
    freeNodes.RemoveAll();
}

// 0x5ba320
void CProcObjectMan::Func_5ba320() {}

// SetCreating of the object pool's ObjectPool instantiation (+0x11, Pool.h); no caller in the exe
// 0x5ba510 target: ?SetCreating@?$ObjectPool@VCObject@@@@QAEX_N@Z
template void ObjectPool<CObject>::SetCreating(bool v);

// 0x5ba060
void CMatrix::ScaleXYZ(float param_2, float param_3, float param_4) {
    // The loop uses the Z component as its cursor and skips the fourth word of each row.
    // The counter is decremented before the multiplications: with `while (--remaining)` the Y product loads the scale first.
    float* row = &right.z;
    int remaining = 3;
    do {
        remaining--;
        row[-2] *= param_2;
        row[-1] *= param_3;
        row[0] *= param_4;
        row += 4;
    } while (remaining);
}

// 0x5bb3e0
char CProcObjectMan::Func_5bb3e0(CPlantLocTri* r) {
    char cVar1 = '\0';
    int i = 0;
    int local_8 = 0;
    if (0 < numInfos) {
        CProcSurfaceInfo* info = infos;
        do {
            if (info->surface == r->m_surface)
                local_8 = local_8 + info->Func_5bab40(r->field_0);
            i++;
            info++;
        } while (i < numInfos);
        cVar1 = (char)local_8;
    }
    return cVar1;
}


// 0x5bb430
void CProcObjectMan::Func_5bb430(CPlantLocTri* r) {
    // shape of the original: a walk over the table with a pointer at each entry's list head (+0x44) and an int count
    int local_8 = 0;
    if (0 < numInfos) {
        CProcSurfaceInfo* info = infos; // table entries 0x48 bytes apart, list head at +0x3c
        do {
            if (info->surface == r->m_surface) {
                CProcObjectListItem* node = (CProcObjectListItem*)info->m_list.head;
                while (node != 0) {
                    CProcObjectListItem* next = (CProcObjectListItem*)node->m_node.next;
                    if (node->field_c == r) {
                        if ((node->m_Obj->m_typeStatus & 7) == 4) {
                            gNumTempObjects = (unsigned short)(gNumTempObjects - 1);
                        }
                        info->m_list.Remove((CListLink*)node);
                        gProcObjMan.freeNodes.AddToFront((CListLink*)node);
                        CObject* obj = node->m_Obj;
                        obj->DeleteRwObject(); // vtable +0x20: CEntity slot 8
                        WorldRemove(node->m_Obj);
                        if (node->m_Obj != 0) {
                            delete node->m_Obj;
                        }
                        node->m_Obj = 0;
                        if (node->field_10 != 0) {
                            m_numAllocatedMatrices = m_numAllocatedMatrices - 1;
                            node->field_10 = 0;
                        }
                    }
                    node = next;
                }
            }
            local_8 = local_8 + 1;
            info++;
        } while (local_8 < numInfos);
    }
}

// 0x5ba340
void CProcObjectMan::Func_5ba340(CListLink* node) {
    freeNodes.AddToFront(node);
}

// appends the procedural object types from data\procobj.dat (no numInfos reset; the count is bumped
// even when the model is unknown, as the original does)
// 0x5ba350
void CProcObjectMan::Func_5ba350() {
    FILE* f = FileOpen("data\\procobj.dat", "r");
    for (char* l = LoadLine(f); l; l = LoadLine(f)) {
        if (*l == '#' || *l == '\0')
            continue;
        char surface[0x40], model[0x40];
        float sp, maxDist, f1c, f20, f24, f28, f2c, f30;
        int rot0, rot1, b34, b38;
        sscanf(l, "%s %s %f %f %d %d %f %f %f %f %f %f %d %d", surface, model, &sp, &maxDist, &rot0, &rot1, &f1c, &f20,
               &f24, &f28, &f2c, &f30, &b34, &b38);
        infos[numInfos].Init(surface, model, sp, maxDist, rot0, rot1, f1c, f20, f24, f28, f2c, f30, (unsigned char)b34,
                             (unsigned char)b38);
        numInfos++;
    }
    FileClose(f);
}

// one placed object: takes a free node, spawns a CObject (or a static building) at a random sample point of the
// type's ranges and links the node into this type's list. Returns the node.
// 0x5ba580
CProcObjectListItem* CProcSurfaceInfo::Func_5ba580(float x, float y, float z, float nx, float ny, float nz, unsigned char kind) {
    CProcObjectListItem* node = (CProcObjectListItem*)gProcObjMan.freeNodes.RemoveHead(); // 0x4b0380
    if (!node)
        return 0;
    (void)kind;
    // every early return below drops node (sic): the original never puts it back on freeNodes
    if (field_34 && nz < 0.95f && gProcObjMan.m_numAllocatedMatrices >= 200)
        return 0;
    bool hasInfo = gModelInfos[model]->m_nObjectInfoIndex != -1;
    if (hasInfo) {
        if (gNumTempObjects >= 0x96)
            return 0;
        gObjectPool->creating = 1; // pool flag around the allocation (not named yet)
        CObject* obj = new CObject(model, false); // 0x5b90b0 + 0x5b8f40
        node->m_Obj = obj;
        if (!obj) {
            gObjectPool->creating = 0;
            return 0;
        }
        obj->m_objectType = 5;
        obj->m_vecMoveSpeed.x = 0.0f;
        obj->m_vecMoveSpeed.y = 0.0f;
        obj->m_vecMoveSpeed.z = 0.0f;
        gObjectPool->creating = 0;
        gNumTempObjects++;
    } else {
        gBuildingPool->creating = 1;
        CBuilding* b = new CBuilding(); // 0x4040a0 + 0x403e00
        node->m_Obj = (CObject*)b;
        if (!b) {
            gBuildingPool->creating = 0;
            return 0;
        }
        b->SetModelIndexNoCreate(model); // 0x543000 (vtable slot 0x18)
        gBuildingPool->creating = 0;
    }
    CObject* o = node->m_Obj;
    if (gSurfaceInfos.IsWater(surface))
        o->m_flags |= 0x100000;
    o->m_flags |= 0x4000000;

    // sample: four ranges of the type, each with its own rand() (0x853e0c); RAND_MAX is 32767
    float sx = field_1c[0] + (field_1c[1] - field_1c[0]) * ((float)rand() / 32767.0);
    float sy = field_1c[2] + (field_1c[3] - field_1c[2]) * ((float)rand() / 32767.0);
    float sz = minRot + (maxRot - minRot) * ((float)rand() / 32767.0);
    float r4 = (float)rand() / 32767.0;
    CVector vOff = gModelInfos[model]->m_pColModel->m_vecMin;
    float w = field_1c[4] + (field_1c[5] - field_1c[4]) * r4;

    if (field_34 && nz < 0.95f) {
        float cs = cos(sz); // 0x854350
        float sn = sin(sz); // 0x854480
        CVector dirXY;
        dirXY.x = cs;
        dirXY.y = sn;
        dirXY.z = 0.0f;
        CVector t1, t2;
        CVector normal(nx, ny, nz);
        t1 = CrossProduct(normal, dirXY); // 0x5b3220
        t1.Normalise();                           // 0x5b3380
        t2 = CrossProduct(t1, normal);    // 0x5b3220
        t2.Normalise();                           // 0x5b3380
        float T = w - vOff.z;
        float px = x + T * nx;
        float py = y + T * ny;
        float pz = z + nz * nz; // sic?: the asm multiplies nz by nz here (the T * nz product is overwritten)
        CMatrix tm;
        tm.right.x = t2.x;
        tm.right.y = t2.y;
        tm.right.z = t2.z;
        tm.up.x = t1.x;
        tm.up.y = t1.y;
        tm.up.z = t1.z;
        tm.at.x = nx;
        tm.at.y = ny;
        tm.at.z = nz;
        tm.pos.x = px;
        tm.pos.y = py;
        tm.pos.z = pz;
        o->AllocateStaticMatrix();   // 0x5604d0
        o->SetMatrix(&tm);    // 0x560620
        node->field_10 = 1;
        gProcObjMan.m_numAllocatedMatrices++;
    } else {
        z = z - vOff.z + w;
        CVector position(x, y, z);
        o->SetPosnV(&position);          // 0x4259e0
        o->SetOrientation(0.0f, 0.0f, sz); // 0x43bee0
        node->field_10 = 0;
    }

    o->m_areaCode = (unsigned char)gCurrArea; // low byte of gCurrArea, 0xbffbe4
    o->SetIsStatic(1);    // 0x5b77d0 (vtable slot 0x10)
    o->CreateRwObject();  // 0x5b5ff0 (vtable slot 0x1c)
    RwObject* rw = o->m_rwObject;
    if (rw) {
        RwMatrix* rwm = &rw->parent->modelling;
        if (o->m_matrix)
            o->m_matrix->UpdateRwMatrix(rwm); // 0x5b11d0
        else
            o->m_placement.UpdateRwMatrix(rwm); // 0x560070
    }
    o->UpdateRwFrame();                  // 0x542460
    WorldAdd(o);                         // 0x57c410
    m_list.AddToFront((CListLink*)node); // 0x4b0300
    if (hasInfo)
        return node;
    if (sx == 1.0 && sy == 1.0)
        return node;
    RwObject* rw2 = o->m_rwObject;
    if (!rw2)
        return node;
    RwMatrix* rwm2 = &rw2->parent->modelling;
    if (!rwm2)
        return node;
    CMatrix mat(rwm2, false); // ctor (Matrix.h: CMatrix(RwMatrix*, bool))
    mat.ScaleXYZ(sx, sx, sy); // 0x5ba060
    float t = vOff.z * sy - vOff.z;
    mat.pos.x = mat.pos.x + 0.0f;
    mat.pos.y = mat.pos.y + 0.0f;
    mat.pos.z = mat.pos.z - t;
    mat.UpdateRW();        // 0x5b1e00
    o->UpdateRwFrame();    // 0x542460
    return node;           // ~CMatrix (0x5b1130) runs here
}


// rand() mapped to [lo, hi] (inlined three times in the original: rand / 32767.0 as double, times (hi - lo), plus lo)
static inline float RandRange_5bab40(float lo, float hi) {
    float r = (float)(rand() / 32767.0);
    return (float)(r * (double)(hi - lo) + lo);
}

// 0x5ba180 is a plane test of CProcSurfaceInfo (ecx = this, unused); declared on CObject in Object.h
// One triangle of the record (tri: 3 vertices = 9 floats, the start of a CPlantLocTri): places this type's objects on it.
// Returns the number of objects placed; each node gets the record in +0xc. Skips triangles nearer than maxDistSq.
// field_38 == 0: a jittered-free grid of the spacing over the bounding box, a point-in-triangle test each (0x5ba180);
// else: random samples, area * invSpacingSq of them (the fraction as a chance), seeded from the vertices and the model.
// 0x5bab40
int CProcSurfaceInfo::Func_5bab40(const float* tri) {
    const CVector& v0 = *(const CVector*)&tri[0];
    const CVector& v1 = *(const CVector*)&tri[3];
    const CVector& v2 = *(const CVector*)&tri[6];
    unsigned char kind = ((const CPlantLocTri*)tri)->m_nLighting;
    CVector sum;
    sum.x = v0.x + v1.x + v2.x;
    sum.y = v1.y + v0.y + v2.y;
    sum.z = v0.z + v1.z + v2.z;
    CVector centre;
    centre.x = sum.x * 0.3333f;
    centre.y = sum.y * 0.3333f;
    centre.z = sum.z * 0.3333f;
    CVector* origin = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos(); // the camera's position
    CVector d;
    d.x = origin->x - centre.x;
    d.y = origin->y - centre.y;
    d.z = origin->z - centre.z;
    float dist2 = d.x * d.x + d.y * d.y + d.z * d.z;
    if (maxDistSq > dist2)
        return 0;
    CVector e1;
    e1.x = v1.x - v0.x;
    e1.y = v1.y - v0.y;
    e1.z = v1.z - v0.z;
    CVector e2;
    e2.x = v2.x - v1.x;
    e2.y = v2.y - v1.y;
    e2.z = v2.z - v1.z;
    CVector e3;
    e3.x = v2.x - v0.x;
    e3.y = v2.y - v0.y;
    e3.z = v2.z - v0.z;
    CVector n;
    n = CrossProduct(e3, e1);
    int count = 0;
    if (field_38 == 0.0f) {
        float minX = v0.x > v1.x ? v1.x : v0.x;
        if (v2.x <= minX) minX = v2.x;
        float minY = v0.y > v1.y ? v1.y : v0.y;
        if (v2.y <= minY) minY = v2.y;
        float maxX = v1.x >= v0.x ? v1.x : v0.x;
        if (!(v2.x < maxX)) maxX = v2.x;
        float maxY = v1.y >= v0.y ? v1.y : v0.y;
        if (!(v2.y < maxY)) maxY = v2.y;
        int ix0 = (int)((float)(int)(minX / spacing) * spacing);
        int ix1 = (int)((float)((int)(maxX / spacing) + 1) * spacing);
        int iy0 = (int)((float)(int)(minY / spacing) * spacing);
        int iy1 = (int)((float)((int)(maxY / spacing) + 1) * spacing);
        n.Normalise();
        for (float x = (float)ix0; x < (double)ix1; x += spacing) {
            for (float y = (float)iy0; y < (double)iy1; y += spacing) {
                float z;
                if (((CObject*)this)->Func_5ba180(x, y, v0.x, v0.y, v0.z, v1.x, v1.y, v1.z, v2.x, v2.y, v2.z, n.x, n.y,
                                                  n.z, &z)) {
                    CProcObjectListItem* node = Func_5ba580(x, y, z, n.x, n.y, n.z, kind);
                    if (node) {
                        count++;
                        node->field_c = (CPlantLocTri*)tri;
                    }
                }
            }
        }
        return count;
    }
    float area = sqrtf(n.x * n.x + n.y * n.y + n.z * n.z) * 0.5;
    float remaining = area * invSpacingSq;
    unsigned seed = (unsigned)((v1.y + v1.x + v1.z) + (v0.y + v0.x + v0.z) + (v2.y + v2.x + v2.z) + model);
    int savedRand = rand();
    srand(seed);
    for (; remaining > 0.0f; remaining -= 1.0f) {
        float rr = 1.0f;
        if (1.0f > remaining)
            rr = RandRange_5bab40(0.0f, 1.0f);
        if (remaining > rr) {
            float s = RandRange_5bab40(0.0f, 1.0f);
            float t = RandRange_5bab40(0.0f, 1.0f);
            float ts = t * s;
            CVector a, b, p;
            a.x = e1.x * s;
            a.y = e1.y * s;
            a.z = e1.z * s;
            b.x = e2.x * ts;
            b.y = e2.y * ts;
            b.z = e2.z * ts;
            CVector c;
            c.x = a.x + v0.x;
            c.y = a.y + v0.y;
            c.z = v0.z + a.z;
            p.x = c.x + b.x;
            p.y = c.y + b.y;
            p.z = c.z + b.z;
            n.Normalise();
            CProcObjectListItem* node = Func_5ba580(p.x, p.y, p.z, n.x, n.y, n.z, kind);
            if (node) {
                count++;
                node->field_c = (CPlantLocTri*)tri;
            }
        }
    }
    srand(savedRand);
    return count;
}

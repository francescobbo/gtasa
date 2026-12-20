#include "Vector.h"
#include "ColPoint.h"
#include "Maths.h"
#include "RpAtomic.h"
#include "Common.h"
#include "ModelIndices.h"
#include "DataGlobals.h"
// 0x5b5ff0-0x5b9e0b: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "Dummy.h"
#include "Object.h"
#include "ObjectInfo.h"
#include "ColModel.h"
#include "ColData.h"
#include "rw_min.h"
#include "Pool.h"
#include "BaseModelInfo.h"
#include "AudioEngine.h"
#include "BreakManager.h"
#include "FxManager.h"
#include "WaterCreatureManager.h"
#include "VehicleModelInfo.h"
#include "Chain.h"
#include "PtrNodeDouble.h"
#include "PtrListDouble.h"
#include "PathFind.h"
#include "Buoyancy.h"
#include "FireMgr.h"
#include "Fx.h"
#include "Vehicle.h"
#include "Automobile.h"
#include "Ped.h"
#include "PedIntelligence.h"
#include <math.h>
#include <stdlib.h>
#include "Pools.h"
#include "Timer.h"
#include "Brains.h"
#include "DataGlobalsC.h"
#include "World.h"
#include "Shadows.h"
#include "Radar.h"
#include "WeaponProjectiles.h"
#include "CollisionTests.h"
#include "BlendHelpers.h"
#include "ColStore.h"
#include "Garages.h"
#include "RwHelpers.h"
#include "ScriptBrainsAndTaskHelpers.h"
#include "Streaming.h"
#include "Train.h"
#include "TxdStore.h"
#include "VisibilityPlugins.h"
#include "BuildingPipeline.h"
#include "Fire.h"
#include "ProcObjectMan.h"
unsigned short g_93fe90 = 65535; // 0x93fe90
unsigned short g_93febc = 65535; // 0x93febc
unsigned short gModelId_93ff3c = 65535; // 0x93ff3c
unsigned short g_93ff40 = 65535; // 0x93ff40
unsigned short MI_GRASSPLANT = 65535; // 0x93ff80 FileLoader string "grassplant"

// the object's record (0xc09ae0, 0x328 each, keyed by the object at +0x300; see 0x56c110)
// list node {object, next, prev} of the object list headed at 0xc2e000
unsigned short g_93ff44 = 65535; // 0x93ff44
unsigned short g_93ff48 = 65535; // 0x93ff48
unsigned short g_93ff4c = 65535; // 0x93ff4c
float g_9435d8 = 0.5f; // 0x9435d8 0.5
void* RwMatrixScale(void* m, const CVector* s, int combine); // 0x826ae0 (RenderWare)
void RwFrameUpdateObjects(void* f);                          // 0x825120 (RenderWare)
// the chain records at 0xc09ae0 (Stats.cpp): +0x308, +0x30c segment length, +0x31c
float g_9435e4 = 0.3f; // 0x9435e4 0.3 the largest heading step of a swinging object
float g_9435e0 = 0.02f; // 0x9435e0 0.02 its largest turn speed
float g_9435dc = 0.002f; // 0x9435dc 0.002 its turn rate
// per frame: pushed off a carrying vehicle hook, resting detection (static after 10 still frames),
// the physical slot 10, forces from 0xcac938, random breaking, model g_93febc's drag, and swinging
// objects (flag 0x20) turning back towards field_158
struct PhysFlags_5b9 { unsigned : 5; unsigned door : 1; unsigned hanging : 1; unsigned poolBall : 1; unsigned : 17; unsigned neverGoStatic : 1; unsigned : 6; };

// 0x5b5ff0
void CObject::CreateRwObject() { CPhysical::CreateRwObject(); }

// 0x5b6000
bool CObject::CanBeDeleted() {
    switch (m_objectType) {
        case 1:
        case 3:
            return true;
        case 2:
        case 4:
        case 5:
        case 6:
            return false;
    }
    return true;
}

// 0x5b6040
void CObject::SetDummy(CEntity* e) {
    m_pDummyObject = e;
    e->RegisterReference((&m_pDummyObject));
}

// with the 0x2000000 flag clear: sets the colour of field_14a's model for type-3 objects with flag 0x80,
// then the entity's slot 18
// 0x5b6060
void CObject::Render() {
    unsigned f = m_objectFlags;
    if (f & 0x2000000)
        return;
    if (m_vehicleModelIndex != -1 && m_objectType == 3 && (f & 0x80)) {
        CVehicleModelInfo* model = (CVehicleModelInfo*)gModelInfos[m_vehicleModelIndex];
        gCurrentVehicleTexture = m_vehicleTexture;
        model->SetColours(m_nCarColor[0], m_nCarColor[1], m_nCarColor[2], m_nCarColor[3]);
    }
    CEntity::Render();
}

// CVector operator* (0x410280) as the original inlines it here; keep this explicit
// arithmetic to preserve this caller's existing code shape.
static inline CVector Scale_5b6(float f, const CVector& v) {
    CVector r;
    r.x = f * v.x;
    r.y = v.y * f;
    r.z = f * v.z;
    return r;
}
// tilts the matrix by angle about its right axis, from upright
// 0x5b60d0
void SetTilt_5b60d0(CMatrix* m, float angle) {
    CVector fwd = CrossProduct(CVector(0.0f, 0.0f, 1.0f), m->right);
    CVector b = Scale_5b6(cosf(angle), fwd);
    CVector a;
    {
        CVector k;
        k.x = 0.0f;
        k.y = 0.0f;
        k.z = 1.0f;
        a = Scale_5b6(sinf(angle), k);
    }
    CVector up;
    up.x = a.x + b.x;
    up.y = a.y + b.y;
    up.z = a.z + b.z;
    CVector at = CrossProduct(m->right, up);
    m->at.x = at.x;
    m->at.y = at.y;
    m->at.z = at.z;
    m->up.x = up.x;
    m->up.y = up.y;
    m->up.z = up.z;
}

// 0x5b61b0
bool CObject::TryToExplode() {
    if (m_objectData->causesExplosion && !(m_objectFlags & 0x40)) {
        m_objectFlags |= 0x40;
        Explode();
        return true;
    }
    return false;
}

// 0x5b61e0
void CObject::SetObjectTargettable(unsigned char b) { m_objectFlagBits.bit9 = b; }

// 0x5b6200
bool CObject::CanBeTargetted() { return m_objectFlagBits.bit9 ? true : false; }

// 0x5b6210
void CObject::RefModelInfo(int model) {
    m_vehicleModelIndex = model;
    gModelInfos[model]->AddRef();
}

// 0x5b6230
void CObject::SetRemapTexture(RwTexture* texture, int txd) {
    m_vehicleTexture = texture;
    m_vehicleTxd = txd;
    if (txd != -1)
        AddTxdRef(txd);
}

// 0x5b6260
float CObject::GetRopeHeight() { return gChains[FindRecord((intptr_t)this)].m_fWinchHeight; }

// 0x5b6280
void CObject::SetChainLength(float f) { gChains[FindRecord((intptr_t)this)].m_fWinchHeight = f; }

// 0x5b62a0
CEntity* CObject::GetChainHeldEntity() { return gChains[FindRecord((intptr_t)this)].held; }

// 0x5b62c0
void CObject::ReleaseChainHeldEntity() { gChains[FindRecord((intptr_t)this)].DropHeldEntity(); }

// 0x5b6470
void CObject::LockDoor() {
    m_physicalFlags |= 12;
    m_objectFlags &= 0xffff7fff;
    ResetDoorAngle();
}

// 0x5b62e0
void CObject::AddToControlCodeList() {
    CPtrNodeDouble* n = PtrNodeDoubleAlloc(0xc);
    if (n)
        n->item = this;
    else
        n = 0;
    m_listNode = n;
    n->prev = 0;
    n->next = gListObjectsWithControlCode.first;
    if (gListObjectsWithControlCode.first)
        gListObjectsWithControlCode.first->prev = n;
    gListObjectsWithControlCode.first = n;
}

// 0x5b6330
void CObject::RemoveFromControlCodeList() {
    CPtrNodeDouble* n = (CPtrNodeDouble*)m_listNode;
    if (n) {
        if (gListObjectsWithControlCode.first == n)
            gListObjectsWithControlCode.first = n->next;
        if (n->prev)
            n->prev->next = n->next;
        if (n->next)
            n->next->prev = n->prev;
        PtrNodeDoubleFree((CPtrNodeDouble*)m_listNode);
        m_listNode = 0;
    }
}

// 0x5b6390
void CObject::ResetDoorAngle() {
    if ((m_physicalFlags & 0x20) && !(m_restHeading <= -1000.0)) {
        float h = m_restHeading;
        if (m_matrix)
            m_matrix->SetRotateZOnly(h);
        else
            m_placement.heading = h;
        SetIsStatic(1);
        CVector a;
        a.x = 0.0f;
        a.y = 0.0f;
        a.z = 0.0f;
        m_vecMoveSpeed = a;
        *(CVector*)&m_vecFrictionMoveSpeed.x = a;
        CVector b;
        b.x = 0.0f;
        b.y = 0.0f;
        b.z = 0.0f;
        *(CVector*)&m_vecTurnSpeed.x = b;
        *(CVector*)&m_vecFrictionTurnSpeed.x = b;
        if (m_rwObject) {
            RwMatrix* rw = &m_rwObject->parent->modelling;
            if (m_matrix)
                m_matrix->UpdateRwMatrix(rw);
            else
                m_placement.UpdateRwMatrix(rw);
        }
        UpdateRwFrame();
    }
}
// 0x5b6510
CObject::~CObject() {
    if (m_objectFlags & 0x300000) {
        ClearModelFlag4(gBrains.m_aScriptForBrains[m_brainIndex].m_StreamedScriptIndex + 26230);
        m_objectFlags &= ~0x300000;
        RemoveFromWaitingForBrain(this, (unsigned short)m_brainIndex);
        m_brainIndex = -1;
    }
    if (m_objectFlagBits.bit16)
        RemoveColRef((unsigned char)gModelInfos[m_modelIndex]->m_pColModel->m_colSlot);
    int i = (CCutsceneObject*)this - gObjectPool->objects;
    ClearBlip(3, (i << 8) + gObjectPool->GetFlagsByte(i));
    if (m_vehicleModelIndex != -1)
        gModelInfos[m_vehicleModelIndex]->RemoveRef();
    if (m_vehicleTxd != -1)
        ReleaseTxdAndRemoveIfUnused(m_vehicleTxd);
    if (m_objectType == 3 && gNumTempObjects > 0)
        gNumTempObjects--;
    RemoveFromControlCodeList();
    if (m_modelIndex == g_93ff40) {
        CEntity* e = m_pDummyObject;
        CVector p = *(e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement);
        gPaths.Func_4512c0(p.x - 12.0, p.x + 12.0, p.y - 12.0, p.y + 12.0, 0);
    }
    if (m_fire)
        m_fire->Extinguish();
}

// 0x5b6740
void CObject::Init() {
    m_typeStatus = (m_typeStatus & 0xfc) | 4;
    m_objectData = gObjectData;
    m_damageEffect = 0;
    m_nSpecialColResponseCase = 0;
    m_objectType = 1;
    SetIsStatic(1);
    m_objectFlags = (m_objectFlags & 0xfc040000) | 0x40000;
    if (m_modelIndex != -1) {
        Func_5b9ef0(m_modelIndex, this);
        CColModel* col = gModelInfos[m_modelIndex]->m_pColModel;
        if (col->m_flags & 1) {
            AddColRef((unsigned char)col->m_colSlot);
            m_objectFlags |= 0x10000;
        }
        CAtomicModelInfo* ami = gModelInfos[m_modelIndex]->AsAtomicModelInfoPtr();
        if (ami) {
            if (((ami->m_nFlags & 0x7800) == 0x800 || (ami->m_nFlags & 0x7800) == 0x1000) && !(m_physicalFlags & 4))
                m_vecCentreOfMass.z = (col->m_vecMax.z - col->m_vecMin.z) * 0.20000000298023224 + col->m_vecMin.z;
        }
    } else
        m_objectFlags &= ~0x10000;
    if (m_physicalFlags & 0x20) {
        CColData* p = ((CEntity*)this)->GetColModel()->m_pColData; // the col model's data (+0x2c)
        if (p)
            p->m_nNumSpheres = 0; // the first short of the data (+0x0)
    }
    m_health = 1000.0f;
    m_wCostValue = 0;
    *(unsigned short*)m_nCarColor = 0;
    m_restHeading = -1001.0f;
    m_vehicleModelIndex = -1;
    m_removalTime = 0;
    m_pickupAmmo = 0;
    *(unsigned short*)&m_garageIndex = 0xffff; // one word over +0x147/+0x148
    m_fire = 0;
    if (m_modelIndex == g_93fe90)
        m_physicalFlags |= 0x8000000;
    if (m_modelIndex != -1 && gModelInfos[m_modelIndex]->GetModelType() == 4)
        m_flags |= 0x10000000;
    int mi = m_modelIndex;
    if (mi == MI_TRAFFICLIGHTS_MIAMI || mi == MI_MLAMPPOST || mi == MI_SINGLESTREETLIGHTS1 || mi == MI_SINGLESTREETLIGHTS2 || mi == MI_SINGLESTREETLIGHTS3 || mi == g_93fdac ||
        mi == MI_TRAFFICLIGHTS_TWOVERTICAL || mi == MI_TRAFFICLIGHTS_VEGAS ||
        (m_modelIndex != -1 && gModelInfos[mi]->AsAtomicModelInfoPtr() &&
         gModelInfos[m_modelIndex]->AsAtomicModelInfoPtr()->Func_4224b0()))
        m_objectFlags |= 0x100;
    else
        m_objectFlags &= ~0x100;
    m_objectFlags &= ~0x200;
    m_physicalFlags &= ~0x2000000;
    m_areaCode = 0xd;
    m_vehicleTxd = -1;
    m_vehicleTexture = 0;
    m_listNode = 0;
    mi = m_modelIndex;
    if (mi == g_93ff34 || mi == g_93ff38 || mi == gModelId_93ff3c || mi == g_93ff40 || mi == g_93ff44 || mi == g_93ff48 ||
        mi == g_93ff4c || IsModelGarageDoor(mi)) {
        CPtrNodeDouble* n = PtrNodeDoubleAlloc(0xc);
        if (n)
            n->item = this;
        else
            n = 0;
        m_listNode = n;
        n->prev = 0;
        n->next = gListObjectsWithControlCode.first;
        if (gListObjectsWithControlCode.first)
            gListObjectsWithControlCode.first->prev = n;
        gListObjectsWithControlCode.first = n;
    }
    m_scale = 1.0f;
    m_nBurnTime = 0;
    m_nColLighting = 0x48;
    m_brainIndex = -1;
}

// while field_174 is ahead of the time: particles at random points of the col model's box, as many as the
// box volume * field_178 / 20
// 0x5b6a70
void CObject::EmitParticles() {
    CColModel* col = gModelInfos[m_modelIndex]->m_pColModel;
    CVector min = col->m_vecMin;
    CVector max = col->m_vecMax;
    float vol = (max.x - min.x) * (max.y - min.y) * (max.z - min.z);
    int n = (int)(vol * m_fBurnDamage / 20.0);
    for (int i = 0; i < n; i++) {
        CVector pos, t;
        float r = (float)(rand() / 32767.0);
        pos.x = r * (max.x - min.x) + min.x;
        r = (float)(rand() / 32767.0);
        pos.y = r * (max.y - min.y) + min.y;
        r = (float)(rand() / 32767.0);
        pos.z = r * (max.z - min.z) + min.z;
        CMatrix* m = m_matrix;
        pos = *MultiplyMatrixWithVector(&t, m, &pos);
        CFxPrtMult mult;
        mult = CFxPrtMult(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.4f);
        CVector vel;
        vel.x = 0.0f;
        vel.y = 0.0f;
        vel.z = 0.02f;
        gFx.prt_smokeII_3_expand->AddParticle(&pos, &vel, 0.0f, &mult, -1.0f, 1.2f, 0.6f, false);
    }
}

// 0x5b6c20
void CObject::GetLightingFromCollisionBelow() {
    CVector* p = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
    CColPoint colPoint;
    CEntity* hit;
    if (ProcessVerticalLine(p, -1000.0f, &colPoint, &hit, true, false, false, false, true, false, false))
        m_nColLighting = colPoint.field_24[1];
}

// before rendering: the lighting below it (flag 0x800000), a timed update (0x5b6a70), field_12c from
// the lighting, fading clumps (flag 0x400000), the entity's slot 17, the scale (field_15c) into the frame
// 0x5b6c80
void CObject::PreRender() {
    if (m_objectFlags & 0x800000)
        GetLightingFromCollisionBelow();
    if ((unsigned)m_nBurnTime > gTimeMs)
        EmitParticles();
    if (!m_attachedTo)
        m_fContactSurfaceBrightness = BlendLightingNibbles(m_nColLighting, 0.5f);
    RwObject* rw = m_rwObject;
    if (rw && rw->type == 2 && (m_objectFlags & 0x400000)) {
        int a = GetClumpPluginInt(rw) - 16;
        if (a < 0)
            a = 0;
        SetClumpPluginInt(m_rwObject, a);
    }
    CEntity::PreRender();
    if (m_scale != 1.0f || (m_objectFlags & 0x20000)) {
        CVector s;
        s.x = m_scale;
        s.y = m_scale;
        s.z = m_scale;
        RwFrame* frame = m_rwObject->parent; // sic: read before the null check
        RwMatrix* rwm = &frame->modelling;
        if (m_rwObject) { // CEntity::UpdateRW (0x449e50) inlined
            RwMatrix* rw = &m_rwObject->parent->modelling;
            if (m_matrix)
                m_matrix->UpdateRwMatrix(rw);
            else
                m_placement.UpdateRwMatrix(rw);
        }
        RwMatrixScale(rwm, &s, 1);
        RwFrameUpdateObjects(frame);
        m_objectFlags |= 0x20000;
        unsigned b = (m_objectFlags >> 17) & 1;
        if (1.0f == (float)b) // sic: always true right after setting the bit
            m_objectFlags &= ~0x20000;
    }
    if (m_rwObject && m_rwObject->type == 2)
        ((CEntity*)this)->UpdateRpHAnim();
}

// how this object and other should treat their collision (a0 other, a1 a bool, then four bool outputs:
// a2 ignore, a3 skip (also: other kept in field_128), a4, a5)
// 0x5b6e30
void CObject::GetCollisionFlags(CEntity* a0, bool a1, char* a2, char* a3, char* a4, char* a5) {
    CPhysical* e = (CPhysical*)a0;
    bool flag = a1;
    char* ignore = a2;
    char* skip = a3;
    char* out4 = a4;
    char* out5 = a5;
    if ((CPhysical*)m_ignoredCollisionEntity == e || (CObject*)e->m_ignoredCollisionEntity == this) {
        *skip = true;
        return;
    }
    CEntity* att = m_attachedTo;
    CEntity* eatt;
    if ((CPhysical*)att == e || (CObject*)(eatt = e->m_attachedTo) == this || (att && (intptr_t)att == (intptr_t)eatt)) {
        *ignore = true;
        goto end;
    }
    {
        unsigned f = m_physicalFlags;
        unsigned b7 = (f >> 7) & 1;
        if (b7 && !(f & 2) && !(e->m_physicalFlags & 0x80)) {
            *ignore = true;
            goto end;
        }
        if (b7) {
            if (flag) {
                *ignore = true;
                goto end;
            }
            if (m_flagBits.bit4 || e->m_flagBits.bit4)
                *out5 = true;
            goto end;
        }
        if (f & 0x60) {
            if (flag || m_flagBits.bit4) {
                *ignore = true;
                goto end;
            }
            if (!e->m_flagBits.bit4)
                goto end;
            if ((e->m_flags >> 12) & 1)
                *out4 = true;
            else
                *out5 = true;
            goto end;
        }
        unsigned f140 = m_objectFlags;
        if ((f140 & 0x100) && (m_matrix->at.z < 0.66f || m_flagBits.bit4) &&
            ((e->m_typeStatus & 7) == 2 || (e->m_typeStatus & 7) == 3)) {
            *skip = true;
            if ((e->m_typeStatus & 7) != 2)
                return;
            m_ignoredCollisionEntity = (CEntity*)((intptr_t)e);
            goto end;
        }
        unsigned char t = e->m_typeStatus & 7;
        if (t == 2) {
            if ((unsigned short)m_modelIndex >= 0x176 && (unsigned short)m_modelIndex <= 0x17d) {
                *ignore = true;
                goto end;
            }
            if (m_objectType != 3 && !(f140 & 0x40) && IsStaticOrWaitingForCollision())
                goto end;
            unsigned short em = e->m_modelIndex;
            if (em == 0x196 || em == 0x1e6 || em == 0x212) {
                if (m_flagBits.bit4 || e->m_flagBits.bit4)
                    *out5 = true;
                goto end;
            }
            if (m_damageEffect >= 0x14)
                goto end;
            CColModel* b = ((CEntity*)this)->GetColModel();
            if (!(1.0f > b->m_vecMax.x) || !(1.0f > b->m_vecMax.y) || !(1.0f > b->m_vecMax.z))
                goto end;
            CMatrix inv;
            inv.m_attached = 0;
            inv.m_ownsAttached = 0;
            CVector size, p, q;
            size.x = b->m_vecMax.x - b->m_vecMin.x;
            size.y = b->m_vecMax.y - b->m_vecMin.y;
            size.z = b->m_vecMax.z - b->m_vecMin.z;
            p = *MultiplyMatrixWithVector(&q, m_matrix, &size);
            CVector* epos = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
            if (epos->z > p.z) {
                *skip = true;
                m_ignoredCollisionEntity = (CEntity*)((intptr_t)e);
            } else {
                inv = *InvertMatrix(e->m_matrix, &inv); // sic: assigns the inverse to itself
                if (MultiplyMatrixWithVector(&q, &inv, &p)->z < 0.0f) {
                    *skip = true;
                    m_ignoredCollisionEntity = (CEntity*)((intptr_t)e);
                }
            }
            goto end;
        }
        if (m_modelIndex == 0x156 && t == 3 && e->m_matrix->pos.z > m_matrix->pos.z) {
            *ignore = true;
            goto end;
        }
        if (t == 4 && 0.0f < ((CObject*)e)->m_objectData->uprootLimit && !eatt &&
            (!(e->m_physicalFlags & 4) || (e->m_physicalFlags & 8)) && m_mass < e->m_mass * 10.0)
            *out4 = true;
        goto end;
    }
end:
    if (!*skip && (flag || m_flagBits.bit4))
        *out5 = true;
}

// how many collision sub-steps this frame needs: the distance moved this frame (of the bounding sphere,
// a swinging part, the top / bottom of a type-1 object, the centre, or against the smallest box
// extent) over a per-case step length, rounded up; 1 when it moves less than one step
// 0x5b7220
unsigned char CObject::GetCollisionSubSteps(char* a0, char* a1) {
    unsigned char steps = 1;
    char kind;
    unsigned f = m_physicalFlags;
    if ((char)f < 0 || (kind = m_objectData->specialColResponse) == 5) {
        float d = m_vecMoveSpeed.y * m_vecMoveSpeed.y + m_vecMoveSpeed.x * m_vecMoveSpeed.x + m_vecMoveSpeed.z * m_vecMoveSpeed.z;
        float d2 = d * gTimeStep * gTimeStep;
        if (d2 >= gModelInfos[m_modelIndex]->m_pColModel->m_boundSphere.m_radius *
                      gModelInfos[m_modelIndex]->m_pColModel->m_boundSphere.m_radius) {
            float r2 = gModelInfos[m_modelIndex]->m_pColModel->m_boundSphere.m_radius;
            float s = sqrtf(d2);
            steps = (unsigned char)ceil((s / r2));
        }
    } else if (f & 0x20) {
        const float& ax = ((CVector*)GetColModel())[1].x;
        const float& ay = ((CVector*)GetColModel())[1].y;
        float a = ax > ay ? ((CVector*)GetColModel())[1].x : ((CVector*)GetColModel())[1].y;
        const float& mx = ((CVector*)GetColModel())[0].x;
        const float& my = ((CVector*)GetColModel())[0].y;
        float m = mx < my ? ((CVector*)GetColModel())[0].x : ((CVector*)GetColModel())[0].y;
        if (-m > a)
            a = m; // the asm stores the un-negated m here (fabs then makes the sign irrelevant)
        float t = fabsf(m_vecTurnSpeed.z * a);
        float d = t;
        if (d > 0.1f)
            steps = (unsigned char)ceil((float)(d / 0.1f));
    } else if (f & 0x40) {
        CVector r, t;
        Multiply3x3_MV(&r, m_matrix, (CVector*)GetColModel());
        r = *GetSpeedAtPoint(&t, r);
        float d = r.y * r.y + r.x * r.x + r.z * r.z;
        float d2 = d * gTimeStep * gTimeStep;
        if (d2 >= 0.0225f) {
            float q = sqrtf(d2);
            steps = (unsigned char)Func_548aa0((float)(q / 0.15000000596046448));
        }
    } else if (m_objectType != 3 || (m_objectFlags & 0x2000)) {
        if (kind == 1) {
            CColModel* col = gModelInfos[m_modelIndex]->m_pColModel;
            CVector top, bottom, t;
            top.x = 0.0f;
            top.y = 0.0f;
            top.z = 0.0f;
            bottom = top;
            top.z = col->m_vecMax.z;
            bottom.z = col->m_vecMin.z;
            top = *Multiply3x3_MV(&t, m_matrix, &top);
            bottom = *Multiply3x3_MV(&t, m_matrix, &bottom);
            top = *GetSpeedAtPoint(&t, top);
            bottom = *GetSpeedAtPoint(&t, bottom);
            float m1 = top.MagnitudeSqr();
            float m2 = bottom.MagnitudeSqr();
            float d = m2 < m1 ? m1 : m2;
            float d2 = d * gTimeStep * gTimeStep;
            if (d2 >= 0.09f) {
                float q = sqrtf(d2);
                steps = (unsigned char)Func_548aa0((float)(q / 0.30000001192092896));
            }
        } else if (!(m_objectFlags & 0x2000) && kind != 2 && kind != 4) {
            float d2 = ((CVector*)(&m_vecMoveSpeed.x))->MagnitudeSqr() * gTimeStep * gTimeStep;
            if (d2 >= 0.09f) {
                float q = sqrtf(d2);
                steps = (unsigned char)Func_548aa0((float)(q / 0.30000001192092896));
            }
        } else {
            CColModel* b = GetColModel();
            float e = b->m_vecMax.x - b->m_vecMin.x;
            if (e > b->m_vecMax.y - b->m_vecMin.y)
                e = b->m_vecMax.y - b->m_vecMin.y;
            if (e > b->m_vecMax.z - b->m_vecMin.z)
                e = b->m_vecMax.z - b->m_vecMin.z;
            e = g_9435d8 * e;
            float d2 = ((CVector*)(&m_vecMoveSpeed.x))->MagnitudeSqr() * gTimeStep * gTimeStep;
            if (d2 >= e * e) {
                float q = sqrtf(d2);
                steps = (unsigned char)Func_548aa0((q / e));
            }
        }
    }
    return steps;
}

// static flag (bit 2 of the entity flags); when cleared on an object with flag 0x20 and no m_restHeading
// yet (< -1000), m_restHeading takes the current heading
// 0x5b77d0
void CObject::SetIsStatic(int a0) {
    unsigned char s = (unsigned char)a0; // a bool in the original (al)
    m_flagBits.bit2 = s;
    if (!s && (m_physicalFlags & 0x20) && m_restHeading < -1000.0) {
        float h;
        if (m_matrix)
            h = atan2f(-m_matrix->up.x, m_matrix->up.y);
        else
            h = m_placement.heading;
        m_restHeading = h;
    }
    m_physicalFlags &= ~0x40000000;
}

// turns towards the player's vehicle (not kinds 1 / 2) or the player with task 0x517, when not more than 2
// below and y < 2100; idles round otherwise; fires a projectile (type 0x14) once a second when within
// 120 and aimed to 0.1
// 0x5b7840
void CObject::ProcessSamSite() {
    CEntity* target = 0;
    if (m_objectFlags & 0x400)
        return;
    CVector* p = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
    if (0 != (p->x < -1000.0 ? g_9435be : (unsigned char)g_c41b12_p2))
        return;
    float heading = GetATanOfXY(m_matrix->up.x, m_matrix->up.y);
    float diff;
    if (FindPlayerVehicle(-1, false) &&
        FindPlayerVehicle(-1, false)->GetVehicleAppearance() != 2 &&
        FindPlayerVehicle(-1, false)->GetVehicleAppearance() != 1)
        target = (CEntity*)FindPlayerVehicle(-1, false);
    else if (((CPed*)FindPlayerPed(-1))->m_intelligence->GetTaskJetPack())
        target = (CEntity*)FindPlayerPed(-1);
    if (target) {
        CVector* tp = target->m_matrix ? &target->m_matrix->pos : (CVector*)&target->m_placement;
        CVector* op = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
        if (!(tp->z < op->z - 2.0) && !((target->m_matrix ? &target->m_matrix->pos : (CVector*)&target->m_placement)->y > 2100.0f)) {
            CVector* a = target->m_matrix ? &target->m_matrix->pos : (CVector*)&target->m_placement;
            CVector* b = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
            float dx = a->x - b->x;
            CVector* c = target->m_matrix ? &target->m_matrix->pos : (CVector*)&target->m_placement;
            CVector* d = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
            float dy = c->y - d->y;
            float angle = GetATanOfXY(dx, dy);
            diff = angle - heading;
            while (diff > PI)
                diff = (diff - TWO_PI);
            while (diff < -PI)
                diff = (diff + TWO_PI);
            float step = (float)(gTimeStep * 0.05000000074505806);
            float ad = diff < 0.0f ? -diff : diff;
            if (ad > step) {
                if (diff < 0.0f)
                    heading -= step;
                else
                    heading += step;
            } else
                heading = angle;
        } else {
            target = 0;
            heading = (float)(gTimeStep * 0.004999999888241291 + heading);
        }
    } else
        heading = (float)(gTimeStep * 0.004999999888241291 + heading);
    m_matrix->SetRotateZOnly((heading - HALF_PI));
    if (m_rwObject) {
        RwMatrix* rw = &m_rwObject->parent->modelling;
        if (m_matrix)
            m_matrix->UpdateRwMatrix(rw);
        else
            m_placement.UpdateRwMatrix(rw);
    }
    UpdateRwFrame();
    if (!target)
        return;
    CVector* tp = target->m_matrix ? &target->m_matrix->pos : (CVector*)&target->m_placement;
    CVector* op = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
    CVector d;
    d.x = op->x - tp->x;
    d.y = op->y - tp->y;
    float dist = sqrtf(d.x * d.x + d.y * d.y);
    if (dist < 120.0) {
        if (diff < 0.0f)
            diff = -diff;
        if (diff < 0.1f && gTimeMs / 4000 != gPrevTimeInMs / 4000) {
            CMatrix* m = m_matrix;
            float y = m->at.y + m->up.y;
            float z = m->at.z + m->up.z;
            CVector dir;
            dir.x = m->at.x + m->up.x;
            dir.y = y;
            dir.z = z;
            d.x = 0.0f;
            d.y = 2.0f;
            d.z = 4.0f;
            CVector t;
            AddProjectile(this, 0x14, *MultiplyMatrixWithVector(&t, m_matrix, &d), 0.0f, &dir, target);
        }
    }
}

// every 16 frames (by the random seed): closed (flag 0x800) while a train is within 120; model
// g_93ff40 marks the road at its dummy (field_170) closed / open in 0x9e6a90 as that changes; the other
// models tilt their barrier (acos of at.z) down while closed, up to 1.35 when open
// 0x5b7c30
void CObject::ProcessTrainCrossing() {
    if (!((m_randomSeed + CTimer::m_FrameCounter) & 0x10)) {
        CEntity* train = FindNearestTrain(*(m_matrix ? &m_matrix->pos : (CVector*)&m_placement), 1);
        unsigned f = m_objectFlags;
        bool wasClosed = (f >> 11) & 1;
        f &= ~0x800;
        m_objectFlags = f;
        if (train) {
            CVector* op = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
            CVector* tp = train->m_matrix ? &train->m_matrix->pos : (CVector*)&train->m_placement;
            CVector d;
            d.x = tp->x - op->x;
            d.y = tp->y - op->y;
            float dist = sqrtf(d.x * d.x + d.y * d.y);
            if (dist < 120.0)
                m_objectFlags = f | 0x800;
        }
        if (m_modelIndex == g_93ff40) {
            if (wasClosed) {
                if (!(m_objectFlags & 0x800)) {
                    CEntity* e = m_pDummyObject;
                    CVector p = *(e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement);
                    gPaths.Func_4512c0(p.x - 12.0, p.x + 12.0, p.y - 12.0, p.y + 12.0, 0);
                }
            } else if (m_objectFlags & 0x800) {
                CEntity* e = m_pDummyObject;
                CVector p = *(e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement);
                gPaths.Func_4512c0(p.x - 12.0, p.x + 12.0, p.y - 12.0, p.y + 12.0, 1);
            }
        }
    }
    if (m_modelIndex == g_93ff40)
        return;
    CMatrix* m = m_matrix;
    float a = acosf(m->at.z);
    if (m_objectFlags & 0x800) {
        double t = a - gTimeStep * 0.004999999888241291;
        a = (float)(t > 0.0 ? t : 0.0);
    } else {
        double t = gTimeStep * 0.004999999888241291 + a;
        a = (float)(t < 1.3508849143981934 ? t : 1.3508849143981934);
    }
    SetTilt_5b60d0(m, a);
    if (m_rwObject) {
        RwMatrix* rw = &m_rwObject->parent->modelling;
        if (m_matrix)
            m_matrix->UpdateRwMatrix(rw);
        else
            m_placement.UpdateRwMatrix(rw);
    }
    UpdateRwFrame();
}

// damage of a type (0x37 from a vehicle counts as 0x32) by an entity: m_health down by damage times the
// object data's multiplier (+0x18); on a big hit (> 150) or at 0 health the m_damageEffect: 1 hides it,
// 20 / 21 / 200 / 202 make it static (200 / 202 also break it, 0xc41308); then the object data's effect
// (+0x30, kind +0x20) at the hit point or at the offset +0x24
// 0x5b7ee0
void CObject::ObjectDamage(float damage, void* colPoint, void* normal, CEntity* by, int type) {
    if (!m_flagBits.bit0)
        return;
    if (type == 0x37 && by && by->m_type == 2)
        type = 0x32;
    if (!CanPhysicalBeDamaged(type, 0))
        return;
    float h = m_health - m_objectData->colDamageMultiplier * damage;
    m_health = h;
    if (h < 0.0f)
        m_health = 0.0f;
    if (!m_damageEffect)
        return;
    if ((m_physicalFlags & 0x400000) && by != (CEntity*)FindPlayerPed(-1) && by != (CEntity*)FindPlayerVehicle(-1, false))
        return;
    if (m_modelIndex == g_93ffd0) {
        if (!by)
            return;
        CEntity* v;
        if (by->m_type == 3) {
            if (!(((CPed*)by)->m_nPedFlags & 0x100))
                return;
            v = (CEntity*)((CPed*)by)->m_pVehicle;
            if (!v)
                return;
        } else if (by->m_type == 2)
            v = by;
        else
            return;
        if (!v || v->m_modelIndex != 0x259)
            return;
    }
    if (by && by->m_modelIndex == 0x212)
        return;
    m_lastDamageType = type;
    CObjectInfo* d = m_objectData;
    int broke = 0;
    float dm = damage * d->colDamageMultiplier;
    if (dm > 150.0 || m_health == 0.0f) {
        switch (m_damageEffect) {
            case 200:
            case 202: {
                CVector v;
                v.x = d->breakVelocity[0];
                v.y = d->breakVelocity[1];
                v.z = d->breakVelocity[2];
                gBreakMan.Add(this, &v, d->breakVelocityRand,
                                             dm > 150.0 * d->smashMultiplier);
                m_flags &= ~0x81;
                if (!IsStaticOrWaitingForCollision())
                    RemoveFromMovingList();
                m_flags |= 4;
                m_vecMoveSpeed = CVector(0.0f, 0.0f, 0.0f);
                m_vecTurnSpeed.x = 0.0f;
                m_vecTurnSpeed.y = 0.0f;
                m_vecTurnSpeed.z = 0.0f;
                m_physicalFlags |= 0x800000;
                m_objectFlags |= 0x400;
                DeleteRwObject();
                broke = 1;
                break;
            }
            case 1:
                if (!(m_flags & 0x200)) {
                    DeleteRwObject();
                    broke = 1;
                }
                m_flags |= 0x200;
                break;
            case 20: // broke set before DeleteRwObject here: the same statements as in case 21 get folded into one block
                m_flags &= ~0x81;
                if (!IsStaticOrWaitingForCollision())
                    RemoveFromMovingList();
                m_flags |= 4;
                m_vecMoveSpeed = CVector(0.0f, 0.0f, 0.0f);
                m_vecTurnSpeed.x = 0.0f;
                m_vecTurnSpeed.y = 0.0f;
                m_vecTurnSpeed.z = 0.0f;
                m_physicalFlags |= 0x800000;
                broke = 1;
                DeleteRwObject();
                break;
            case 21:
                if (m_flags & 0x200) {
                    m_flags &= ~0x81;
                    if (!IsStaticOrWaitingForCollision())
                        RemoveFromMovingList();
                    m_flags |= 4;
                    m_vecMoveSpeed.x = 0.0f;
                    m_vecMoveSpeed.y = 0.0f;
                    m_vecMoveSpeed.z = 0.0f;
                    m_vecTurnSpeed.x = 0.0f;
                    m_vecTurnSpeed.y = 0.0f;
                    m_vecTurnSpeed.z = 0.0f;
                    m_physicalFlags |= 0x800000;
                    DeleteRwObject();
                    broke = 1;
                } else {
                    DeleteRwObject();
                    m_flags |= 0x200;
                }
                break;
        }
        if (!(m_flags & 0x81))
            m_health = 0.0f;
    }
    bool exploded = false;
    if (broke == 1) {
        if (TryToExplode())
            exploded = true;
        AudioEngine.ReportObjectDestruction(this);
        if (exploded)
            return;
    }
    d = m_objectData;
    char kind = d->fxType;
    if (!kind)
        return;
    if (kind != 3) {
        if (broke == 0) {
            if (kind != 1 || !(damage > 30.0))
                return;
        } else if (broke != 1 || kind != 2)
            return;
    }
    CFxSystem* fx;
    if (d->fxOffset.x < -500.0) {
        if (!colPoint)
            return;
        RwMatrix_fx m;
        gFx.CreateMatFromVec(&m,(CVector*)colPoint, (CVector*)normal);
        fx = gFxManager.Func_4b0b50(((CFxSystemBP*)m_objectData->fxSystem), &m, 0, false);
    } else {
        CMatrix* mm = m_matrix;
        CMatrix m(*mm);
        CVector off = m_objectData->fxOffset;
        CVector t;
        CVector* rp = Multiply3x3_MV(&t, &m, &off);
        CVector r = *rp;
        CVector* q = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
        r.x = q->x + r.x;
        r.y = q->y + r.y;
        r.z = q->z + r.z;
        fx = gFxManager.CreateFxSystem(((CFxSystemBP*)m_objectData->fxSystem), &r, 0, false);
    }
    if (fx)
        fx->PlayAndKill();
}

// an explosion (type 9) half a metre above the object (from the player); then damage effects 200 / 202 take
// 10000 damage, others not static get a random push up; object data +0x20 == 2: its effect (+0x30) at +0x24
// 0x5b8490
void CObject::Explode() {
    CVector* pp = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
    CVector p = *pp;
    p.z += 0.5;
    AddExplosion(this, (CEntity*)FindPlayerPed(-1), 9, p, 100, 1, -1.0f, 0);
    if (m_damageEffect == 202 || m_damageEffect == 200) {
        p.z -= 1.0;
        CVector up;
        up.x = 0.0f;
        up.y = 0.0f;
        up.z = 1.0f;
        ObjectDamage(10000.0f, &p, &up, this, 0x33);
    } else if (!(m_physicalFlags & 4)) {
        m_vecMoveSpeed.z += 0.5;
        m_vecMoveSpeed.x += ((rand() & 0xff) - 128) * 0.0002f;
        m_vecMoveSpeed.y += ((rand() & 0xff) - 128) * 0.0002f;
        if ((m_flags & 4) || (m_flags & 0x40000)) {
            SetIsStatic(0);
            AddToMovingList();
        }
    }
    if (m_objectData->fxType == 2) {
        CMatrix* mm = m_matrix;
        CMatrix m(*mm);
        CVector off = m_objectData->fxOffset;
        CVector t;
        CVector* rp = Multiply3x3_MV(&t, &m, &off);
        CVector r = *rp;
        CVector* q = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
        r.x = q->x + r.x;
        r.y = q->y + r.y;
        r.z = q->z + r.z;
        CFxSystem* fx = gFxManager.CreateFxSystem(((CFxSystemBP*)m_objectData->fxSystem), &r, 0, false);
        if (fx)
            fx->PlayAndKill();
    }
}

// damage to the two breakable models (0x93ff80, 0x93ff7c): m_health down by damage (not below 0); for
// flag 0x400000 only from the player or the player's vehicle; at 0 the m_damageEffect: 1 hides it with a
// particle, 200 / 202 break it (0xc41308) and make it static
// 0x5b86b0
void CObject::ObjectFireDamage(float damage, CEntity* creator) {
    if (m_modelIndex != MI_GRASSPLANT && m_modelIndex != MI_GRASSHOUSE)
        return;
    float h = m_health - damage;
    m_health = h;
    if (h < 0.0f)
        m_health = 0.0f;
    if (!m_damageEffect)
        return;
    if ((m_physicalFlags & 0x400000) && creator != (CEntity*)FindPlayerPed(-1) &&
        creator != (CEntity*)FindPlayerVehicle(-1, false))
        return;
    if (m_modelIndex == MI_GRASSPLANT) {
        m_nBurnTime = gTimeMs + 3000;
        m_fBurnDamage = 1.0 - m_health / 2000.0;
    }
    if (m_health == 0.0f) {
        m_nBurnTime = 0;
        switch (m_damageEffect) {
            case 1:
                if (!(m_flags & 0x200)) {
                    m_flags |= 0x200;
                    DeleteRwObject();
                    CVector* p = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
                    CVector pos = *p;
                    AddPermanentShadow(1, gShadowTextures[2], &pos, 3.0f, 0.0f, 0.0f, -3.0f, 200, 0, 0, 0, 10.0f, 30000, 1.0f);
                }
                break;
            case 200:
            case 202: {
                if (!(m_objectFlags & 0x400))
                    AudioEngine.ReportObjectDestruction(this);
                CObjectInfo* d = m_objectData;
                CVector v;
                v.x = d->breakVelocity[0];
                v.y = d->breakVelocity[1];
                v.z = d->breakVelocity[2];
                gBreakMan.Add(this, &v, d->breakVelocityRand, 1);
                m_flags &= ~0x81;
                if (!(m_flags & 4) && !(m_flags & 0x40000))
                    RemoveFromMovingList();
                m_flags |= 4;
                m_vecMoveSpeed = CVector(0.0f, 0.0f, 0.0f);
                m_vecTurnSpeed.x = 0.0f;
                m_vecTurnSpeed.y = 0.0f;
                m_vecTurnSpeed.z = 0.0f;
                m_physicalFlags |= 0x800000;
                m_objectFlags |= 0x400;
                DeleteRwObject();
                break;
            }
        }
    }
}

// out of the world, to (x, y, z), back in (a3 unused)
// 0x5b88f0
void CObject::Teleport(CVector pos, char a3) {
    WorldRemove(this);
    if (m_matrix) {
        m_matrix->pos.x = pos.x;
        m_matrix->pos.y = pos.y;
        m_matrix->pos.z = pos.z;
    } else {
        m_placement.x = pos.x;
        m_placement.y = pos.y;
        m_placement.z = pos.z;
    }
    if (m_rwObject) {
        RwMatrix* rw = &m_rwObject->parent->modelling;
        if (m_matrix)
            m_matrix->UpdateRwMatrix(rw);
        else
            m_placement.UpdateRwMatrix(rw);
    }
    UpdateRwFrame();
    WorldAdd(this);
}

// removes and deletes up to n type-3 objects that are not visible on screen, from the last pool slot down
// 0x5b8980
void Func_5b8980(int n) {
    ObjectPool<CCutsceneObject>* pool = gObjectPool;
    int i = pool->size;
    while (i) {
        i--;
        if (n <= 0)
            break;
        CObject* o = (CObject*)pool->GetAt(i);
        if (o && o->m_objectType == 3 && !o->IsVisibleOnScreen()) {
            WorldRemove(o);
            delete o;
            n--;
        }
    }
}

// removes and deletes every type-3 object
// (TEMP_OBJECT = 3)
// 0x5b8a00
void DeleteAllTempObjects() {
    ObjectPool<CCutsceneObject>* pool = gObjectPool;
    int n = pool->size;
    for (int i = 0; i < n; i++) {
        CObject* o = (CObject*)pool->GetAt(i);
        if (o && o->m_objectType == 3) {
            WorldRemove(o);
            delete o;
        }
    }
}

// removes and deletes every type-2 and type-6 object
// (MISSION_OBJECT 2, MISSION_BRAIN_OBJECT 6)
// 0x5b8a70
void DeleteAllMissionObjects() {
    ObjectPool<CCutsceneObject>* pool = gObjectPool;
    int n = pool->size;
    for (int i = 0; i < n; i++) {
        CObject* o = (CObject*)pool->GetAt(i);
        if (o && (o->m_objectType == 2 || o->m_objectType == 6)) {
            WorldRemove(o);
            delete o;
        }
    }
}

// CPlaceable::GetPosition (0x404b30) as the original inlines it
static inline CVector* PosOf_5b8(CEntity* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }
// removes and deletes every type-3 object within radius of (x, y, z)
// 0x5b8ae0
void Func_5b8ae0(CVector centre, float radius) {
    ObjectPool<CCutsceneObject>* pool = gObjectPool;
    int n = pool->size;
    for (int i = 0; i < n; i++) {
        CObject* o = (CObject*)pool->GetAt(i);
        if (o && o->m_objectType == 3) {
            float d = (centre.x - PosOf_5b8(o)->x) * (centre.x - PosOf_5b8(o)->x) + (centre.y - PosOf_5b8(o)->y) * (centre.y - PosOf_5b8(o)->y) +
                      (centre.z - PosOf_5b8(o)->z) * (centre.z - PosOf_5b8(o)->z);
            if (d < radius * radius) {
                WorldRemove(o);
                delete o;
            }
        }
    }
}

// CPlaceable::SetPosn (0x421d10) as the original inlines it
static inline void SetPosnInline(CPlaceable* e, float x, float y, float z) {
    float* p = e->m_matrix ? &e->m_matrix->pos.x : &e->m_placement.x;
    p[0] = x;
    p[1] = y;
    p[2] = z;
}
// 0x5b8c10
void CObject::GrabObjectToCarryWithRope(CEntity* e) {
    int i = FindRecord((intptr_t)this);
    gChains[i].DropHeldEntity();
    CEntity** held = &gChains[i].held;
    *held = e;
    e->RegisterReference(held);
    float top = ColTop_56d(e);
    CVector v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = top;
    CVector t;
    CMatrix* hm = (*held)->m_matrix;
    CVector* r = MultiplyMatrixWithVector(&t, hm, &v);
    SetPosnInline((CEntity*)gChains[i].object, r->x, r->y, r->z);
    ((CEntity*)gChains[i].object)->m_flags &= ~1;
}

// false for type-2 objects; true for model MI_FIRE_HYDRANT, else for an upright (at.z > 0.9) object whose col
// model is between 0.75 and 1.25 high, unless its atomic flags say 0x5800
// 0x5b8cf0
bool CObject::CanBeUsedToTakeCoverBehind() {
    if (m_objectType == 2)
        return false;
    if (m_modelIndex == MI_FIRE_HYDRANT)
        return true;
    CBaseModelInfo* mi = gModelInfos[m_modelIndex];
    if (mi->AsAtomicModelInfoPtr() && (mi->AsAtomicModelInfoPtr()->m_nFlags & 0x7800) == 0x5800)
        return false;
    CColModel* col = gModelInfos[m_modelIndex]->m_pColModel;
    float h = col->m_vecMax.z - col->m_vecMin.z;
    if (h < 1.25f && h > 0.75f && m_matrix->at.z > 0.8999999761581421)
        return true;
    return false;
}

template struct ObjectPool<CCutsceneObject>;
// 0x5b6490 target: ?SetCreating@?$ObjectPool@VCCutsceneObject@@@@QAEX_N@Z
// 0x5b64a0 target: ?GetId@?$ObjectPool@VCCutsceneObject@@@@QAEHH@Z
// 0x5b64c0 target: ?SetUsedAt@?$ObjectPool@VCCutsceneObject@@@@QAEXH@Z
// 0x5b8db0 target: ?NewAt@?$ObjectPool@VCCutsceneObject@@@@QAEPAVCCutsceneObject@@H@Z
// 0x5b8e70 target: ?Delete@?$ObjectPool@VCCutsceneObject@@@@QAEXPAVCCutsceneObject@@@Z
// 0x5b8ea0 target: ?IsValidPtr@?$ObjectPool@VCCutsceneObject@@@@QAE_NPAVCCutsceneObject@@@Z
// 0x5b8e10 target: ?New@?$ObjectPool@VCCutsceneObject@@@@QAEPAVCCutsceneObject@@XZ

// 0x5b8ee0 target: ??0CObject@@QAE@XZ
CObject::CObject() {
    m_pDummyObject = 0;
    Init();
    m_objectType = 0;
}

// 0x5b8f40 target: ??0CObject@@QAE@H_N@Z
CObject::CObject(int model, bool create) {
    m_pDummyObject = 0;
    if (create)
        SetModelIndex(model);
    else
        SetModelIndexNoCreate(model);
    Init();
}

// takes over the dummy's rw object (or its matrix)
// 0x5b8fb0 target: ??0CObject@@QAE@PAVCDummyObject@@@Z
CObject::CObject(CDummyObject* d) {
    CEntity* e = (CEntity*)d;
    SetModelIndexNoCreate(e->m_modelIndex);
    if (e->m_rwObject)
        ((CEntity*)this)->AttachToRwObject(e->m_rwObject, true);
    else {
        if (!e->m_matrix) {
            e->AllocateMatrix();
            e->m_placement.UpdateMatrix(e->m_matrix);
        }
        SetMatrix(e->m_matrix);
    }
    e->DetachFromRwObject();
    Init();
    m_IplIndex = e->m_IplIndex;
    m_areaCode = e->m_areaCode;
    m_flagBits.bit9 = e->m_flagBits.bit9;
    RwObject* rw = m_rwObject;
    if (rw) {
        if (rw->type != 1)
            rw = (RwObject*)GetFirstAtomic(((void*)rw));
        if (!IsBuildingAtomic((RpAtomic*)rw))
            m_flags |= 0x10000000;
    }
}

// 0x5b90b0 target: ??2CObject@@SAPAXI@Z
void* CObject::operator new(size_t size) { return gObjectPool->New(); }

// 0x5b90c0 target: ??2CObject@@SAPAXIH@Z
void* CObject::operator new(size_t size, int handle) { return gObjectPool->NewAt(handle); }

// 0x5b9120 target: ??3CObject@@SAXPAX@Z
void CObject::operator delete(void* p) { gObjectPool->Delete((CCutsceneObject*)p); }

// a new object of the model (not created yet); when the pool is full, frees some (0x5b8980, 0x71e840)
// and tries once more
// 0x5b9160
// the second argument is never read (every caller pushes it: `push 0; push model; call; add esp, 8`)
CObject* CreateObject(int model, bool unused) {
    gObjectPool->creating = true;
    CObject* o = new CObject(model, false);
    gObjectPool->creating = false;
    if (!o) {
        Func_5b8980(5);
        g_waterCreatureMan.TryToFreeUpWaterCreatures(5);
        o = new CObject(model, false);
    }
    return o;
}

// the same from a dummy
// 0x5b9260
CObject* Func_5b9260(CDummyObject* d) {
    gObjectPool->creating = true;
    CObject* o = new CObject(d);
    gObjectPool->creating = false;
    if (!o) {
        Func_5b8980(5);
        g_waterCreatureMan.TryToFreeUpWaterCreatures(5);
        o = new CObject(d);
    }
    return o;
}

static inline bool ObjIsStatic_5b9(const CEntity* e) { return e->m_flagBits.bit2 || e->m_flagBits.bit18; }
static inline float ObjSqr_5b9(float x) { return x * x; }
static inline float ObjPow_5b9(float x, float y) { return pow(x, y); }
// Pass the damping factor to an inline and scale the angular components
// separately to preserve MSVC's x87 operand order at 0x5b97a1.
static inline void ObjDamp_5b9(CPhysical* p, float k) {
    p->m_vecMoveSpeed *= k;
    p->m_vecTurnSpeed.x *= k;
    p->m_vecTurnSpeed.y *= k;
    p->m_vecTurnSpeed.z *= k;
}

static inline CVector ObjTailForce(const CVector& speed, float turnMass) {
    return turnMass * -0.05f * speed;
}

// 0x5b9320
void CObject::ProcessControl() {
    bool animated = false;
    CBaseModelInfo* mi = gModelInfos[m_modelIndex];
    if (mi->GetRwModelType() == 2 && (mi->m_nFlags & 0x100) && m_rwObject)
        animated = true;
    if (m_collisionImpulse > 0.0f && (m_objectFlags & 0x80000) && !m_attachedTo && !Func_5b5f10(m_modelIndex) && !(m_physicalFlags & 0x60) &&
        m_collisionEntity && ((unsigned short)m_collisionEntity->m_modelIndex == 0x196 || ((unsigned short)m_collisionEntity->m_modelIndex == 0x212 && ((CAutomobile*)m_collisionEntity)->m_wMiscComponentAngle > 0)) &&
        !Func_56c090(this)) {
        if (m_damageEffect && m_collisionImpulse > 5.0f)
            ObjectDamage(m_collisionImpulse, &m_vecLastCollisionPosn.x, &m_vecLastCollisionImpactVelocity.x, m_collisionEntity, 0x31);
        if (m_vecLastCollisionImpactVelocity.z > 0.3f) {
            CPhysical* e = (CPhysical*)m_collisionEntity;
            m_restFrames = 0;
            CVector off = *PLACEABLE_POS(this) - *PLACEABLE_POS(e);
            CVector rel = e->GetSpeedAtPoint(off) - m_vecMoveSpeed;
            if (rel.MagnitudeSqr() < 0.0001f && m_vecTurnSpeed.MagnitudeSqr() < 0.0001f) {
                AttachToEntityKeeping(e, 0, 0);
                m_elasticity = 0.2f;
            }
        }
    }
    m_objectFlags &= ~0x80000;
    if (!GetIsStuck() && !ObjIsStatic_5b9(this)) {
        PhysFlags_5b9 pf = *(PhysFlags_5b9*)&m_physicalFlags;
        if (!pf.door && !pf.hanging && !pf.poolBall) {
#ifdef GTA_PORT
            // Port: rest detection was per frame (docs/fps P21): a 1/2 speed average per frame, a threshold of 0.003
            // units moved per frame and 10 frames at rest (60 ms at 165 fps). Above 30 fps the average keeps 0.5^K a
            // frame, the threshold is 0.003 per 30 fps frame and the rest count steps on 30 fps ticks.
            if (PortK() == 1.0f) {
                m_vecForce = (m_vecForce + m_vecMoveSpeed) / 2.0f;
                m_vecTorque = (m_vecTorque + m_vecTurnSpeed) / 2.0f;
            } else {
                float h = powf(0.5f, PortK());
                m_vecForce = m_vecForce * h + m_vecMoveSpeed * (1.0f - h);
                m_vecTorque = m_vecTorque * h + m_vecTurnSpeed * (1.0f - h);
            }
            float restLimit = 0.003f * gTimeStep / PortK();
            if (m_vecForce.MagnitudeSqr() < ObjSqr_5b9(restLimit) && m_vecTorque.MagnitudeSqr() < ObjSqr_5b9(restLimit)) {
                if (Port30Tick())
                    m_restFrames++;
#else
            m_vecForce = (m_vecForce + m_vecMoveSpeed) / 2.0f;
            m_vecTorque = (m_vecTorque + m_vecTurnSpeed) / 2.0f;
            if (m_vecForce.MagnitudeSqr() < ObjSqr_5b9(0.003f * gTimeStep) && m_vecTorque.MagnitudeSqr() < ObjSqr_5b9(0.003f * gTimeStep)) {
                m_restFrames++;
#endif
                if (m_restFrames > 10 && !(bool)pf.neverGoStatic) {
                    m_restFrames = 10;
                    if (!animated)
                        SetIsStatic(true);
                    m_vecFrictionMoveSpeed = m_vecMoveSpeed = CVector(0.0f, 0.0f, 0.0f);
                    m_vecFrictionTurnSpeed = m_vecTurnSpeed = CVector(0.0f, 0.0f, 0.0f);
                    return;
                }
            } else {
                m_restFrames = 0;
            }
        }
    }
    if (!ObjIsStatic_5b9(this))
        CPhysical::ProcessControl();
    if (animated)
        SetIsStatic(false);
    CVector point;
    CVector force;
    if (gBuoyancy.ProcessBuoyancy(this, m_buoyancyConstant, &point, &force)) {
        m_physicalFlags |= 0x8000000;
        m_physicalFlags |= 0x100;
        SetIsStatic(false);
        ApplyMoveForce(force);
        ApplyTurnForce(force, point);
        ObjDamp_5b9(this, ObjPow_5b9(0.97f, gTimeStep));
    } else if (m_modelIndex != g_93fe90) {
        m_physicalFlags &= ~0x8000000;
    }
    if (m_objectData->causesExplosion) {
        if ((m_objectFlags & 0x40) && (m_flags & 0x80)) {
#ifdef GTA_PORT
            // Port: a 1/32 chance per frame to remove the exploded object, 5.5x sooner at 165 fps (docs/fps P13).
            // Above 30 fps the chance is scaled by K (rand() still drawn once).
            if (PortK() == 1.0f ? (rand() & 31) == 10 : (rand(), PortChance(PortK() * (1.0f / 32.0f)))) {
#else
            if ((rand() & 31) == 10) {
#endif
                m_physicalFlags |= 0x800000;
                m_flags &= ~0x80;
                m_flags &= ~1;
                m_vecMoveSpeed = CVector(0.0f, 0.0f, 0.0f);
                m_physicalFlags &= ~2;
                DeleteRwObject();
            }
        }
    }
    if (m_modelIndex == g_93febc) {
        // Use the reference for the force and the update, but read the
        // squared speed through the member for the x87 order at 0x5b98b5.
        CVector& speed = m_vecMoveSpeed;
        ApplyTurnForce(ObjTailForce(speed, m_turnMass), -GetMatrixRef().up);
        speed *= ObjPow_5b9(m_vecMoveSpeed.MagnitudeSqr() * -0.2f + 1.0f, gTimeStep);
    }
    if (m_flags & 0x100)
        m_flags |= 0x20;
    if ((m_physicalFlags & 0x20) && m_restHeading > -1000.0f) {
        float d = m_matrix ? atan2f(-m_matrix->up.x, m_matrix->up.y) : m_placement.heading;
        if (d > m_restHeading + PI)
            d -= TWO_PI;
        else if (d < m_restHeading - PI)
            d += TWO_PI;
        d = m_restHeading - d;
        if (fabsf(d) > (PI / 6.0f))
            m_objectFlags |= 0x8000;
        if (d > g_9435e4)
            d = g_9435e4;
        else if (d < -g_9435e4)
            d = -g_9435e4;
        if ((d > 0.0f && m_vecTurnSpeed.z < g_9435e0) || (d < 0.0f && m_vecTurnSpeed.z > -g_9435e0))
            m_vecTurnSpeed.z += d * g_9435dc * gTimeStep;
        if (d != 0.0f && (m_objectFlags & 0x4000))
            AudioEngine.ReportDoorMovement(this);
        if (GetIsStuck() || ObjIsStatic_5b9(this))
            return;
        if (fabsf(d) < 0.01f && ((m_objectFlags & 0x4000) || fabsf(m_vecTurnSpeed.z) < 0.01f)) {
            SetIsStatic(true);
            m_vecFrictionMoveSpeed = m_vecMoveSpeed = CVector(0.0f, 0.0f, 0.0f);
            m_vecFrictionTurnSpeed = m_vecTurnSpeed = CVector(0.0f, 0.0f, 0.0f);
            if ((m_objectFlags & 0x4000) && (m_objectFlags & 0x8000))
                LockDoor();
        }
    }
}

// per-model setup: 0x5b7840 / 0x5b7c30 for two model pairs, a chain (type 4-7, hung below the object,
// as long as an existing chain of this object) for three models, 0x44d860 when 0x44bae0 says so
// 0x5b9b90
void CObject::ProcessSpecialObject() {
    float zoff;
    unsigned count;
    if (m_modelIndex == g_93ff34 || m_modelIndex == g_93ff38)
        ProcessSamSite();
    if (m_modelIndex == gModelId_93ff3c || m_modelIndex == g_93ff40)
        ProcessTrainCrossing();
    if (m_modelIndex == g_93ff44 || m_modelIndex == g_93ff48 || m_modelIndex == g_93ff4c) {
        zoff = 0.0f;
        count = 0;
        int idx = FindRecord((intptr_t)this);
        CVector v;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.0f;
        if (idx >= 0) {
            double a = gChains[idx].m_fWinchHeight * 32.0;
            zoff = (float)(gChains[idx].m_RopeLength * gChains[idx].m_fWinchHeight -
                           gChains[idx].segLength * (int)a + 0.0);
            count = (unsigned)a;
        }
        int type;
        if (m_modelIndex == g_93ff44) {
            type = 4;
            CVector w;
            w.x = 0.0f;
            w.y = 36.64f;
            w.z = -1.69f;
            v = w;
        } else if (m_modelIndex == g_93ff48) {
            CVector* p = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
            type = p->x < 0.0f ? 5 : 7;
        } else {
            type = 6;
            CVector w;
            w.x = 0.0f;
            w.y = 0.0f;
            w.z = 59.0f;
            v = w;
        }
        CVector p;
        MultiplyMatrixWithVector(&p, m_matrix, &v);
        p.z += zoff;
        SetupChain((intptr_t)this, type, p, 0, count, 1, this, 20000);
    }
    if (IsModelGarageDoor(m_modelIndex))
        ProcessGarageDoorBehaviour();
}

// 0x5b9d80
bool Func_5b9d80(CObject* o) { return gObjectPool->IsValidPtr((CCutsceneObject*)o); }

// 0x5b9dc0 target: ??_GCObject@@UAEPAXI@Z

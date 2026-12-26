#include "Shadows.h"
#include <string.h>
#include "EntryExitManager.h"
#include "ShadowLights.h"
#include "ColourSet_577.h"
#include "rw_min.h"
#include "C2dEffect.h"
#include "Maths.h"
#include "Pickups.h"
#include "ModelIndices.h"
#include "DataGlobals.h"
#include "Camera.h"
#include "ColModel.h"
#include <math.h>
// 0x5423e0-0x546ce4: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "Ped.h"
#include "Object.h"
#include "Vehicle.h"
#include "Pool.h"
#include "EntryExit.h"
#include "PtrList.h"
#include "BaseModelInfo.h"
#include "AnimAssoc.h"
#include "Directory.h"
#include "DirEntry.h"
#include "PtrListDouble.h"
#include <stdlib.h>
#include "RwGlobals.h"
#include "RpAtomic.h"
#include "PedAttractorManager.h"
#include "Timer.h"
#include "Sector.h"
#include "FxManager.h"
#include "Brains.h"
#include "Im3DVertex.h"
#include "DataGlobalsC.h"
#include "AEAudioGameState.h"
#include "rw_api.h"
#include "ScriptEffects.h"
#include "AnimBlendAggregate.h"
#include "Building.h"
#include "ControllerCameraDrafts.h"
#include "CustomPipelines.h"
#include "Dummy.h"
#include "Entity.h"
#include "FirstAnimAssociation.h"
#include "Glass.h"
#include "RwHelpers.h"
#include "RwSkinLights.h"
#include "WaterLevel.h"
#include "World.h"
#include "BuildingPipeline.h"
#include "C3dMarker.h"
#include "CFx.h"
#include "Corona.h"
#include "ObjGroups.h"
#include "Pools.h"
#include "ProcObjectMan.h"
#include "RoadSigns.h"
#include "StaticShadows.h"
float gWindTable_93f738[35] = {0.0f, 0.3f, 0.6f, 0.85f, 0.99f, 0.97f, 0.65f, 0.15f, -0.1f, 0.0f, 0.35f, 0.57f, 0.55f, 0.35f, 0.45f, 0.67f, 0.73f, 0.45f, 0.25f, 0.35f, 0.35f, 0.11f, 0.13f, 0.21f, 0.28f, 0.28f, 0.22f, 0.1f, 0.0f, -0.1f, -0.17f, -0.12f, 0.0003125f, 0.02f, 27.777779f}; // 0x93f738
unsigned short MI_SINGLESTREETLIGHTS1 = 65535; // 0x93fda0
unsigned short MI_SINGLESTREETLIGHTS2 = 65535; // 0x93fda4
unsigned short MI_SINGLESTREETLIGHTS3 = 65535; // 0x93fda8
unsigned short g_93fdac = 65535; // 0x93fdac
unsigned short g_93fe20 = 65535; // 0x93fe20
unsigned short g_93fe28 = 65535; // 0x93fe28
unsigned short g_93fe2c = 65535; // 0x93fe2c
unsigned short g_93fe34 = 65535; // 0x93fe34
unsigned short gModelBeachball = 65535; // 0x93fec0
unsigned short g_93ff84 = 65535; // 0x93ff84
unsigned short g_93ff88 = 65535; // 0x93ff88
unsigned short g_93ffa4 = 65535; // 0x93ffa4
unsigned short g_93ffc8 = 65535; // 0x93ffc8

// ---- CEntity (exe bring-up). Layout: include/Placeable.h.

RpMaterial* Func_5426f0_545(RpMaterial* material, void* data); // 0x5426f0
class CBuilding;
// 30 x 30 lod lists of 200 units at 0xc2d1f0.
CPedAttractorManager* GetPedAttractorManager(); // 0x608cd0
void RemoveEntity(CLinkNode<CEntity*>* link);                                  // 0x409b50 (placeholder: callee of +0x28)
int gNumBuildingsWithRw; // 0xbfeb1c
extern char gCreatingDamaged;                                                         // 0xb12810
CLinkNode<CEntity*>* GetLodIndex(CEntity* e);                                         // 0x409a30
void RenderEntity(CLinkNode<CEntity*>* link); // 0x409b00 (placeholder: the +0x28 link)
typedef int (*RwRenderStateFn_543)(int state, void* value);
int gNumCulled_bfeb20; // 0xbfeb20
float gWind; // 0xd0d040 wind strength
RpMaterial* Func_5426f0_545(RpMaterial* material, void* data);                                         // 0x5426f0
float gNearestTreeDist_9435c0 = 999999.9f; // 0x9435c0
void DisplayActualLight(CPlaceable* e);                                                                       // 0x4a4050
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// 0.0004f * 10.0 (230 copies).
float gGameAccelerationConst_Entity1 = 0.0004f; // 0x93f6ec
// 0x89aa90 target: ??__EgGameAccelerationConstX10_Entity1@@YAXXZ
float gGameAccelerationConstX10_Entity1 = gGameAccelerationConst_Entity1 * 10.0; // 0xbfeb18
float gGameAccelerationConst_Entity2 = 0.0004f; // 0x93f7c4
// 0x89aab0 target: ??__EgGameAccelerationConstX10_Entity2@@YAXXZ
float gGameAccelerationConstX10_Entity2 = gGameAccelerationConst_Entity2 * 10.0; // 0xbfeb24

// cd image directory: entries (0x20: offset +0, size +4 (u16), name +8), count +8
// 0x541d60
CDirEntry* CDirectory::Find(const char* name) {
    for (int i = 0; i < count; i++)
        if (!_stricmp(entries[i].name, name))
            return &entries[i];
    return 0;
}
// 0x541db0
bool CDirectory::FindItem(const char* name, unsigned* offset, unsigned* size) {
    CDirEntry* e = Find(name);
    if (e) {
        *size = e->streamingSize;
        *offset = e->offset;
        return true;
    }
    return false;
}

// 0x5423e0
CEntity::CEntity() {
    m_typeStatus = 0x20;
    m_flags = 0x8000080;
    m_ScanCode = 0;
    m_modelIndex = -1;
    m_rwObject = 0;
    field_2e = 0;
    m_randomSeed = (short)rand();
    m_references = 0;
    m_pStreamingLink = 0;
    m_numLodChildren = 0;
    m_numLodChildrenRendered = 0;
    m_lod = 0;
}

// 0x542430
void CEntity::SetModelIndex(int a0) {
    SetModelIndexNoCreate(a0);
    CreateRwObject();
}

// 0x542460
void CEntity::UpdateRwFrame() {
    if (m_rwObject) {
        RwFrameUpdateObjects(m_rwObject->parent);
        return;
    }
}

// the original keeps the result in a bool (setne/test): 'r = false; if (a) r = ...'
static inline bool IsClumpSkinned_5424(RwObject* clump) {
    RpAtomic* a = (RpAtomic*)GetFirstAtomic(((void*)clump));
    bool r = false;
    if (a)
        r = RpSkinGeometryGetSkin(a->geometry) != 0;
    return r;
}
// a skinned clump's bone matrices (unless flag 0x800000 at +0x1c)
// 0x542480
void CEntity::UpdateRpHAnim() {
    if (IsClumpSkinned_5424(m_rwObject) && !m_flagBits.bit23) {
        RwObject* clump = m_rwObject;
        RpHAnimHierarchyUpdateMatrices((RpHAnimHierarchy *)GetAnimHierarchyFromSkinClump(((void*)clump)));
    }
}

// the model info flag word's kind (+0x12, 0x7800) is 1 or 2
static inline bool IsKind12_5426(CBaseModelInfo* mi) {
    return (mi->m_nFlags & 0x7800) == 0x800 || (mi->m_nFlags & 0x7800) == 0x1000;
}
// special model ids (from 0x5cfec0 / 0x5d9f00), 16-bit (movzx word in the original)
// entities that need pre-render work: lights, glass, traffic lights, some special models, or a
// model with 2d effects that are not plain lights
// 0x5424d0
bool CEntity::HasPreRenderEffects() {
    CBaseModelInfo* mi = gModelInfos[m_modelIndex];
    if (IsKind12_5426(mi) || (mi->m_nFlags & 0x7800) == 0x4800 || m_modelIndex == g_93fe20 ||
        m_modelIndex == g_93fe24 || m_modelIndex == g_93fe28 || m_modelIndex == g_93fe2c ||
        m_modelIndex == g_93fe34 || m_modelIndex == 0x159 || m_modelIndex == 0x156 || m_modelIndex == 0x158 ||
        m_modelIndex == gModelBeachball || m_modelIndex == g_93ff68 || m_modelIndex == g_93ffa4 ||
        m_modelIndex == g_93ff88 || m_modelIndex == g_93ffc8 || m_modelIndex == g_93ff84 ||
        m_modelIndex == g_93ffa0 || m_modelIndex == g_93ffe8 || IsGlassModel(this) ||
        m_type == 4 && (((CObject*)this)->m_objectFlags & 1) || IsMITrafficLight(m_modelIndex) || // +0x140: a CObject field
        m_modelIndex == MI_SINGLESTREETLIGHTS1 || m_modelIndex == MI_SINGLESTREETLIGHTS2 || m_modelIndex == MI_SINGLESTREETLIGHTS3 ||
        m_modelIndex == g_93fdac)
        return true;
    mi = gModelInfos[m_modelIndex];
    for (int i = 0; i < mi->m_n2dfxCount; i++)
        if (!mi->Get2dEffect(i)->type)
            return true;
    return false;
}

// model info flag word +0x12: kind (0x7800) 0x800 or 0x1000, else bit 10
// The kind test reads the flag word as a signed short and the bit-10 test reads it as an unsigned short
// bitfield: two types, so the compiler loads the word twice as the original does (one type = one movzx).
static inline bool IsKind12Signed_5426b0(CBaseModelInfo* mi) {
    short* w = (short*)&mi->m_nFlags;
    return (*w & 0x7800) == 0x800 || (*w & 0x7800) == 0x1000;
}
// 0x5426b0
bool CEntity::DoesNotCollideWithFlyers() {
    CBaseModelInfo* mi = gModelInfos[m_modelIndex];
    if (IsKind12Signed_5426b0(mi))
        return true;
    return ((CBaseModelInfo::Flags12*)&mi->m_nFlags)->bit10; // bDontCollideWithFlyer
}

// material callback (0x780f80): steps the material by the frame time (seconds) if 0x800d40 says so
// 0x5426f0
RpMaterial* Func_5426f0_545(RpMaterial* material, void* data) {
    if (RpMaterialUVAnimExists(material)) {
        RpMaterialUVAnimAddAnimTime(material, (float)(gTimeStep / 50.0));
        RpMaterialUVAnimApplyUpdate(material);
    }
    return material;
}

// adds the entity to the world sectors its bounding rect covers
// the matrix, allocated from the placement on first use (CPlaceable::GetMatrix 0x410120, inlined here)
static inline CMatrixLink* GetMatrixInl_542(CEntity* e) {
    if (!e->m_matrix) {
        e->AllocateMatrix();
        e->m_placement.UpdateMatrix(e->m_matrix);
    }
    return e->m_matrix;
}
// 0x542970
void CEntity::Add() {
    CRect r;
    GetBoundRect(&r);
    AddToSectors(&r);
}

// turns the matrix to lean against the wind: up = -(wind + 0.01) with z 0.1, normalised
// 0x542730
void CEntity::BuildWindSockMatrix() {
    CVector up = gWindDir;
    up.x += 0.01f;
    up.y += 0.01f;
    CVector t = CVector(-up.x, -up.y, 0.1f);
    up = t;
    up.Normalise();
    CVector right, at, tmp;
    {
        CVector z = CVector(0.0f, 0.0f, 1.0f);
        right = (tmp = CrossProduct(z, up));
    }
    right.Normalise();
    at = (tmp = CrossProduct(up, right));
    GetMatrixInl_542(this)->right.x = right.x;
    GetMatrixInl_542(this)->right.y = right.y;
    GetMatrixInl_542(this)->right.z = right.z;
    GetMatrixInl_542(this)->up.x = up.x;
    GetMatrixInl_542(this)->up.y = up.y;
    GetMatrixInl_542(this)->up.z = up.z;
    GetMatrixInl_542(this)->at.x = at.x;
    GetMatrixInl_542(this)->at.y = at.y;
    GetMatrixInl_542(this)->at.z = at.z;
    if (m_rwObject) {
        RwMatrix* rw = &m_rwObject->parent->modelling;
        if (m_matrix)
            m_matrix->UpdateRwMatrix(rw);
        else
            m_placement.UpdateRwMatrix(rw);
    }
    UpdateRwFrame();
}

// whether the centre of the bound rect lies in sector (x, y) (50 units each, 0 at -3000)
// 0x5429a0
bool CEntity::LivesInThisNonOverlapSector(int x, int y) {
    CRect r;
    GetBoundRect(&r);
    return x == (int)floor((float)((r.left + r.right) * 0.5 / 50.0 + 60.0)) &&
           y == (int)floor((float)((r.top + r.bottom) * 0.5 / 50.0 + 60.0));
}

// 0x542a40
void CEntity::MarkAsLodEntity() {
    m_flags = m_flags & -2 | 0x10100;
    gModelInfos[m_modelIndex]->m_nFlags |= 32;
}

// turns the rw frame about z with the time (a full turn every 1024 ms)
// 0x542a60
void CEntity::ModifyMatrixForCrane() {
    if (!gUserPause && !gCodePause && m_rwObject && &m_rwObject->parent->modelling) {
        CMatrix m(&m_rwObject->parent->modelling, false);
        m.SetRotateZOnly((float)(gTimeMs & 0x3ff) * 0.0061328127f);
        m.UpdateRW();
        UpdateRwFrame();
    }
}

// 0x542b30
void CEntity::Func_542b30() {
    if ((gModelInfos[m_modelIndex]->m_nFlags & 0x7800) != 0x2800) {
        Func_738740(this);
        m_flagBits.bit7 = 0;
    }
}

// 0x542b70
// material callback: byte +7 (the colour's alpha) = data
RpMaterial* Func_542b70(RpMaterial* material, void* data) {
    material->color.alpha = (unsigned char)(intptr_t)data;
    return material;
}

// atomic callback: flag 0x40 on the geometry (+0x18, flags +8), then 0x542b70 on each material
// 0x542b80
RpAtomic* Func_542b80(RpAtomic* atomic, void* data) {
    RpGeometry* geo = atomic->geometry;
    geo->flags |= 0x40;
    RpGeometryForAllMaterials(geo, Func_542b70, data);
    return atomic;
}

// 0x542b70 (through 0x542b80) on the rw object's atomics: type 1 atomic, 2 clump
// 0x542bb0
void CEntity::SetRwObjectAlpha(int a) {
    if (!m_rwObject)
        return;
    switch (m_rwObject->type) {
        case 1:
            Func_542b80((RpAtomic*)m_rwObject, (void*)(intptr_t)a);
            break;
        case 2:
            RpClumpForAllAtomics((RpClump *)m_rwObject, Func_542b80, (void*)(intptr_t)a);
            break;
    }
}

// 0x542c00
bool IsEntityPointerValid(CEntity* entity) {
    if (entity) {
        switch (entity->m_type) {
            case 0: return false;
            case 1: return IsBuildingPointerValid((CBuilding*)entity);
            case 2: return IsVehiclePointerValid((CVehicle*)entity);
            case 3: return IsPedPointerValid((CPed*)entity);
            case 4: return IsValidPoolObject_5b9e10(entity);
            case 5: return IsValidPoolDummy_542030(entity);
            case 6: return true;
        }
    }
    return false;
}

// World sectors: 120 x 120 of 50 units (buildings single list +0, dummies double list +4) at
// 0xc103f0, 16 x 16 repeat sectors (vehicles, peds, objects double lists) at 0xc2c5f0, and
// the world position of the model's 2d effect of type 8 with this id (+0x10), (0, 0, 0) if none; the
// entity gets a matrix if it has none
// 0x542c80
CVector* CEntity::Get2dEffectPosById(CVector* out, int id) {
    CBaseModelInfo* mi = gModelInfos[m_modelIndex];
    int n = mi->m_n2dfxCount;
    for (int i = 0; i < n; i++) {
        C2dEffect* fx = mi->Get2dEffect(i);
        if (fx->type == 8 && fx->u.t8.i == id) {
            if (!m_matrix) {
                AllocateMatrix();
                m_placement.UpdateMatrix(m_matrix);
            }
            MultiplyMatrixWithVector(out, m_matrix, &fx->pos);
            return out;
        }
    }
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    return out;
}

// a random one of the model's 2d effects of the type (at most 32 considered); with check, only
// effects the attractor manager has space for
// 0x542d10
C2dEffectAttractor* CEntity::Get2dEffect(unsigned type, bool check) {
    CBaseModelInfo* mi = gModelInfos[m_modelIndex];
    C2dEffectAttractor* found[32];
    int n = 0;
    for (int i = 0; i < mi->m_n2dfxCount; i++) {
        C2dEffectAttractor* fx = (C2dEffectAttractor*)mi->Get2dEffect(i);
        if (fx->m_Type != type)
            continue;
        if (check && !GetPedAttractorManager()->HasSpace(fx, this))
            continue;
        if (n < 32)
            found[n++] = fx;
    }
    if (n) {
        float r = (float)((rand() & 0xffff) * 3.0517578125e-05);
        return found[(int)(r * n)];
    }
    return 0;
}

// the point at offset v from the entity (its matrix, else its simple transform)
// 0x542de0
void CEntity::GetOffset_542de0(CVector* out, CVector* v) {
    if (m_matrix) {
        CVector tmp, c = *v;
        *out = *MultiplyMatrixWithVector(&tmp, m_matrix, &c);
    } else
        TransformSimple(out, &m_placement, v);
}

// the same, returning out
// 0x542e50
CVector* CEntity::GetOffset_542e50(CVector* out, CVector* v) {
    if (m_matrix) {
        CVector tmp, c = *v;
        *out = *MultiplyMatrixWithVector(&tmp, m_matrix, &c);
    } else
        TransformSimple(out, &m_placement, v);
    return out;
}

// 0x542ec0
void CPtrList::AddItem(CEntity* item) {
    CPtrNode* p = PtrNodeSingleAlloc(8);
    CPtrNode* n;
    if (p) {
        p->item = (void*)item;
        n = p;
    } else
        n = 0;
    n->next = head;
    head = n;
}

// 0x542f00
void CPtrList::DeleteItem(void* item) {
    CPtrNode* prev = 0;
    for (CPtrNode* n = head; n; prev = n, n = n->next)
        if (n->item == item) {
            if (head == n)
                head = n->next;
            else if (prev)
                prev->next = n->next;
            PtrNodeSingleFree(n);
            return;
        }
}

// 0x542f60
void CPtrListDouble::AddItem(CEntity* item) {
    CPtrNodeDouble* p = PtrNodeDoubleAlloc(12);
    CPtrNodeDouble* n;
    if (p) {
        p->item = (void*)item;
        n = p;
    } else
        n = 0;
    n->prev = 0;
    n->next = first;
    if (first)
        first->prev = n;
    first = n;
}

// 0x542fa0
void CPtrListDouble::DeleteItem(CEntity* item) {
    for (CPtrNodeDouble* n = first; n; n = n->next)
        if (n->item == (void*)item) {
            if (first == n)
                first = n->next;
            if (n->prev)
                n->prev->next = n->next;
            if (n->next)
                n->next->prev = n->prev;
            PtrNodeDoubleFree(n);
            return;
        }
}

// model index without creating the rw object; flags from the model info
// 0x543000
void CEntity::SetModelIndexNoCreate(int id) {
    CBaseModelInfo* mi = gModelInfos[id];
    m_modelIndex = (short)id;
    m_flagBits.bit21 = HasPreRenderEffects();
    if (mi->m_nFlags & 2)
        m_flagBits.bit14 = 1;
    if (!(mi->m_nFlags & 0x40))
        m_flagBits.bit27 = 0;
    CBaseModelInfo* v = mi;
    if (v->AsAtomicModelInfoPtr() && !((short)v->AsAtomicModelInfoPtr()->m_nFlags & 0x8000) &&
        ((short)v->AsAtomicModelInfoPtr()->m_nFlags & 0x7800) == 0x3000)
        AddTag(this);
}

// Sets up the model's 2d effects. Types inferred from the handlers below (0x734fe0 adds an escalator).
// 0x5430a0
void CEntity::Process2dEffects() {
    // Keep these local for matching. MSVC uses fx's symbol number to order the two flag loads.
    const int light = 0, fxSystem = 1, attractor = 3, entryExit = 6, roadSign = 7, escalator = 10;
    const int scriptBrain = 5;
    const unsigned randomTime = 4; // high byte of AddEntryExit's 0x400 flag
    const unsigned entryEnabled = 0x4000;

    m_flagBits.bit24 = 0;
    CBaseModelInfo* mi = gModelInfos[m_modelIndex];
    int n = mi->m_n2dfxCount;
    for (int i = 0; i < n; i++) {
        C2dEffect* fx = mi->Get2dEffect(i);
        switch (fx->type) {
            case attractor:
                if (fx->u.t3.b34 == scriptBrain)
                    gBrains.RequestAttractorScriptBrainWithThisName(fx->u.t3.name);
                break;
            case fxSystem:
                gFx.CreateEntityFx(this, fx->u.t1.name, &fx->pos, (RwMatrix_fx*)GetModellingMatrix());
                break;
            case roadSign: {
                m_flagBits.bit24 = 1;
                char (*lines)[16] = (char (*)[16])fx->u.t7.data;
                RpAtomic* atomic = Func_7340b0(fx->u.t7.f[0], fx->u.t7.f[1],
                                           Func_729d80((unsigned short)fx->u.t7.w24), lines[0], lines[1],
                                           lines[2], lines[3], Func_729db0((unsigned short)fx->u.t7.w24),
                                           (unsigned char)Func_729df0((unsigned short)fx->u.t7.w24)); // the caller reads al
                RwFrame* frame = atomic->parent;
                RwFrameSetIdentity(frame);
                float ax[3] = {1.0f, 0.0f, 0.0f}, ay[3] = {0.0f, 1.0f, 0.0f}, az[3] = {0.0f, 0.0f, 1.0f};
                RwFrameRotate(frame, (const RwV3d *)az, fx->u.t7.f[4], (RwOpCombineType)0);
                RwFrameRotate(frame, (const RwV3d *)ax, fx->u.t7.f[2], (RwOpCombineType)2);
                RwFrameRotate(frame, (const RwV3d *)ay, fx->u.t7.f[3], (RwOpCombineType)2);
                float pos[3] = {fx->pos.x, fx->pos.y, fx->pos.z};
                RwFrameTranslate(frame, (const RwV3d *)pos, (RwOpCombineType)2);
                RwFrameUpdateObjects(frame);
                fx->u.t7.atomic = atomic;
                break;
            }
            case entryExit: {
                CVector exitOff = CVector(fx->u.t6.f[3], fx->u.t6.f[4], fx->u.t6.f[5]);
                CVector p = CVector(fx->pos.x + exitOff.x, fx->pos.y + exitOff.y, fx->pos.z + exitOff.z);
                CVector pos, tmp;
                GetOffset_542de0(&pos, &fx->pos);
                p = *GetOffset_542e50(&tmp, &p);
                if ((unsigned char)fx->u.t6.b3a & randomTime) {
                    unsigned day = gClockDay;
                    if ((unsigned char)fx->u.t6.b38 > (unsigned char)fx->u.t6.b39 && gClockHours < (unsigned char)fx->u.t6.b39)
                        day--;
                    srand(day + (uintptr_t)this); // a seed: the day plus the entity's address as a number (its low 32 bits)
                }
                int idx = AddEntryExit(pos.x, pos.y, pos.z,
                                       (float)(GetHeading() * 180.0 / PI + fx->u.t6.f[0]),
                                       fx->u.t6.f[1], fx->u.t6.f[2], 0.0f, p.x, p.y, p.z,
                                       (float)(GetHeading() * 180.0 / PI + fx->u.t6.f[6]),
                                       fx->u.t6.w2c,
                                       (unsigned char)fx->u.t6.b2e + ((unsigned char)fx->u.t6.b3a << 8),
                                       (unsigned char)fx->u.t6.b2f, (unsigned char)fx->u.t6.b38,
                                       (unsigned char)fx->u.t6.b39, 0, fx->u.t6.name);
                if (idx != -1) {
                    CEntryExit* e = (gEntryExits->flags[idx].free ? 0 : (gEntryExits->objects + idx));
                    CEntryExit* link = e->m_link;
                    if (link && !(link->m_Flags & entryEnabled))
                        e->m_Flags &= ~entryEnabled;
                }
                break;
            }
            case escalator: {
                CVector a, bb, c, d;
                GetOffset_542de0(&a, &fx->pos);
                CVector v1 = CVector(fx->u.t10.f[0], fx->u.t10.f[1], fx->u.t10.f[2]);
                GetOffset_542de0(&bb, &v1);
                CVector v2 = CVector(fx->u.t10.f[3], fx->u.t10.f[4], fx->u.t10.f[5]);
                GetOffset_542de0(&c, &v2);
                CVector v3 = CVector(fx->u.t10.f[6], fx->u.t10.f[7], fx->u.t10.f30);
                GetOffset_542de0(&d, &v3);
                Func_734fe0(&a, &bb, &c, &d, fx->u.t10.b34 == 0, this);
                break;
            }
            case light:
                m_flagBits.bit21 = 1;
                break;
        }
    }
}

// undoes 0x5430a0 for the model's 2d effects: attractor scripts (3, kind 5), fx systems (1), road-sign
// atomics (7) and entry/exits near the effect (6; marked 0x8000 instead when flagged 0x2000)
// 0x5434c0
void CEntity::Remove2dEffects() {
    CBaseModelInfo* mi = gModelInfos[m_modelIndex];
    int n = mi->m_n2dfxCount;
    for (int i = 0; i < n; i++) {
        C2dEffect* fx = mi->Get2dEffect(i);
        char type = fx->type;
        if (type == 3) {
            if (fx->u.t3.b34 == 5)
                gBrains.MarkAttractorScriptBrainWithThisNameAsNoLongerNeeded(fx->u.t3.name);
        } else if (type == 1) {
            gFx.DestroyEntityFx(this);
        } else if (type == 7) {
            RpAtomic* atomic = (RpAtomic*)fx->u.t7.atomic;
            if (atomic) {
                RwFrame* frame = atomic->parent;
                if (frame) {
                    RpAtomicSetFrame(atomic, 0);
                    RwFrameDestroy(frame);
                }
                RpAtomicDestroy(atomic);
                fx->u.t7.atomic = 0;
            }
        } else if (type == 6) {
            CVector p;
            GetOffset_542de0(&p, &fx->pos);
            float p2[2] = {p.x, p.y};
            int idx = FindNearestEntryExit(p2, 1.5f, -1);
            if (idx != -1) {
                CEntryExit* e = (gEntryExits->flags[idx].free ? 0 : (gEntryExits->objects + idx));
                if (e->m_Flags & 0x2000)
                    e->m_Flags |= 0x8000;
                else
                    RemoveEntryExit(idx);
            }
        }
    }
}

// the entity's rw object (atomic or clump) from its model: frame from the matrix, atomic / animated
// clump setup, model ref and lod
// 0x543600
void CEntity::CreateRwObject() {
    if (!m_flagBits.bit7)
        return;
    CBaseModelInfo* mi = gModelInfos[m_modelIndex];
    if (m_flagBits.bit9) {
        gCreatingDamaged = 1;
        m_rwObject = mi->CreateInstance();
        gCreatingDamaged = 0;
    } else
        m_rwObject = mi->CreateInstance();
    if (!m_rwObject)
        return;
    if (m_type == 1)
        gNumBuildingsWithRw++;
    if (m_matrix)
        m_matrix->UpdateRwMatrix(&m_rwObject->parent->modelling);
    else
        m_placement.UpdateRwMatrix(&m_rwObject->parent->modelling);
    char type = m_rwObject->type;
    if (type == 1) {
        if (IsTag(this))
            ResetTagAlpha(this);
        if (m_rwObject)
            SetupAtomicPipeline((RpAtomic*)m_rwObject, 1);
    } else if (type == 2 && (mi->m_nFlags & 0x100)) {
        if (m_type == 4) {
            if (!((CPhysical*)this)->m_pMovingList)
                ((CPhysical*)this)->AddToMovingList();
            SetIsStatic(false);
        } else {
            CPtrNodeDouble* p = PtrNodeDoubleAlloc(12);
            CPtrNodeDouble* n;
            if (p) {
                p->item = this;
                n = p;
            } else
                n = 0;
            n->AddToList(&gListMovingEntityPtrs);
        }
        if (m_lod && m_lod->m_rwObject && m_lod->m_rwObject->type == 2) {
            CAnimAssoc* h = (CAnimAssoc*)GetAnimHierarchy(m_lod->m_rwObject);
            if (h) {
                void* mine = GetAnimHierarchy(m_rwObject);
                if (mine)
                    ((CAnimAssoc*)mine)->SetCurrentTime(h->currentTime);
            }
        }
    }
    mi->AddRef();
    m_pStreamingLink = GetLodIndex(this);
    Process2dEffects();
    RwObject* a = m_rwObject;
    if (a->type != 1)
        a = (RwObject*)GetFirstAtomic(a);
    if (!IsBuildingAtomic((RpAtomic*)a))
        m_flagBits.bit28 = 1;
}

// takes rw as the entity's rw object (when the entity uses one, flag 0x80): matrix from its frame,
// animated clump setup, model ref, lod, 2d effects
// 0x5437b0
void CEntity::AttachToRwObject(RwObject* rw, bool updateMatrix) {
    if (!m_flagBits.bit7)
        return;
    m_rwObject = rw;
    if (!rw)
        return;
    if (updateMatrix) {
        if (!m_matrix) {
            AllocateMatrix();
            m_placement.UpdateMatrix(m_matrix);
        }
        m_matrix->UpdateMatrix((CMatrix*)&m_rwObject->parent->modelling);
    }
    char r = m_rwObject->type;
    if (r != 1 && r == 2 && (gModelInfos[m_modelIndex]->m_nFlags & 0x100)) {
        if ((m_typeStatus & 7) == 4) {
            if (!((CPhysical*)this)->m_pMovingList)
                ((CPhysical*)this)->AddToMovingList();
            SetIsStatic(false);
        } else {
            CPtrNodeDouble* p = PtrNodeDoubleAlloc(12);
            CPtrNodeDouble* n;
            if (p) {
                p->item = this;
                n = p;
            } else
                n = 0;
            n->AddToList(&gListMovingEntityPtrs);
        }
    }
    gModelInfos[m_modelIndex]->AddRef();
    m_pStreamingLink = GetLodIndex(this);
    Process2dEffects();
}

// drops the rw object without destroying it (model ref, lod, animated list, 2d effects)
// 0x543890
void CEntity::DetachFromRwObject() {
    if (m_rwObject) {
        gModelInfos[m_modelIndex]->RemoveRef();
        RemoveEntity(m_pStreamingLink);
        m_pStreamingLink = 0;
        CBaseModelInfo* mi = gModelInfos[m_modelIndex];
        if (mi->GetModelType() == 5 && (mi->m_nFlags & 0x100) &&
            (m_typeStatus & 7) != 4)
            gListMovingEntityPtrs.DeleteItem(this);
        Remove2dEffects();
    }
    m_rwObject = 0;
}

// destroys the rw atomic (1) or clump (2) and drops the model's reference
// 0x543910
void CEntity::DeleteRwObject() {
    RwObject* rw = m_rwObject;
    if (!rw)
        return;
    if (rw->type == 1) {
        RwFrame* frame = rw->parent;
        RpAtomicDestroy((RpAtomic *)rw);
        RwFrameDestroy(frame);
    } else if (rw->type == 2) {
        RpAtomic* a = (RpAtomic*)GetFirstAtomic(rw);
        bool sk = false;
        if (a)
            sk = RpSkinGeometryGetSkin(a->geometry) != 0;
        if (sk)
            RpClumpForAllAtomics((RpClump *)rw, AtomicRemoveAnimFromSkin, 0);
        RpClumpDestroy((RpClump *)rw);
    }
    m_rwObject = 0;
    gModelInfos[m_modelIndex]->RemoveRef();
    RemoveEntity(m_pStreamingLink);
    m_pStreamingLink = 0;
    if ((m_typeStatus & 7) == 1)
        gNumBuildingsWithRw--;
    CBaseModelInfo* mi = gModelInfos[m_modelIndex];
    if (mi->GetModelType() == 5 && (mi->m_nFlags & 0x100) &&
        (m_typeStatus & 7) != 4)
        gListMovingEntityPtrs.DeleteItem(this);
    Remove2dEffects();
    Func_734b90();
}

// world rect (left, bottom, right, top) of the col model's box corners
// 0x543a00
CRect* CEntity::GetBoundRect(CRect* r) {
    r->left = 1000000.0f;
    r->top = 1000000.0f;
    CBaseModelInfo* mi = gModelInfos[m_modelIndex];
    r->right = -1000000.0f;
    r->bottom = -1000000.0f;
    CVector mn = mi->m_pColModel->m_vecMin;
    CColModel* col = mi->m_pColModel;
    CVector mx = col->m_vecMax;
    CVector c;
    GetOffset_542de0(&c, &mn);
    if (c.x < r->left)
        r->left = c.x;
    if (c.x > r->right)
        r->right = c.x;
    if (c.y < r->top)
        r->top = c.y;
    if (c.y > r->bottom)
        r->bottom = c.y;
    GetOffset_542de0(&c, &mx);
    if (c.x < r->left)
        r->left = c.x;
    if (c.x > r->right)
        r->right = c.x;
    if (c.y < r->top)
        r->top = c.y;
    if (c.y > r->bottom)
        r->bottom = c.y;
    float t = mn.x;
    mn.x = mx.x;
    mx.x = t;
    GetOffset_542de0(&c, &mn);
    if (c.x < r->left)
        r->left = c.x;
    if (c.x > r->right)
        r->right = c.x;
    if (c.y < r->top)
        r->top = c.y;
    if (c.y > r->bottom)
        r->bottom = c.y;
    GetOffset_542de0(&c, &mx);
    if (c.x < r->left)
        r->left = c.x;
    if (c.x > r->right)
        r->right = c.x;
    if (c.y < r->top)
        r->top = c.y;
    if (c.y > r->bottom)
        r->bottom = c.y;
    return r;
}

static __forceinline int ClampSector_544(int i) { // the original has this inline (no call)
    i = i > 0 ? i : 0;
    if (i >= 0x77)
        i = 0x77;
    return i;
}
// the centre of the model's collision box (col model +0x18) in the world
// 0x543cd0
CVector* CEntity::GetBoundCentre(CVector* out) {
    CVector* v = &gModelInfos[m_modelIndex]->m_pColModel->m_boundSphere.m_center;
    if (m_matrix) {
        CVector tmp, c = *v;
        *out = *MultiplyMatrixWithVector(&tmp, m_matrix, &c);
    } else
        TransformSimple(out, &m_placement, v);
    return out;
}

// the bound centre into out (the original leaves eax undefined; out returned here)
// 0x543d50
void CEntity::GetBoundCentreNoReturn(CVector* out) {
    GetOffset_542de0(out, &gModelInfos[m_modelIndex]->m_pColModel->m_boundSphere.m_center);
}

// the model's 2d effects of type 7 (flag 0x1000000 set) against the camera position
// 0x543dc0
void CEntity::RenderRoadSigns() {
    if (!m_flagBits.bit24)
        return;
    CBaseModelInfo* mi = gModelInfos[m_modelIndex];
    int n = mi->m_n2dfxCount;
    if (n <= 0)
        return;
    for (int i = 0; i < n; i++) {
        C2dEffect* fx = mi->Get2dEffect(i);
        if (fx->type == 7)
            RenderRoadSign_734130((RpAtomic*)fx->u.t7.atomic, gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos());
    }
}

// draws the rw object (breakable glass its own way); models with flag 8 (and two ids) with
// render state 0x1e off; flag 0x2000 while drawing
// 0x543e20
void CEntity::Render() {
    if (!m_rwObject)
        return;
    if (m_rwObject->type == 1 && IsTag(this)) {
        RenderTagForPC(m_rwObject);
        return;
    }
    int id = m_modelIndex;
    void* old = 0; // RW render-state value (RwRenderStateGetFunction takes void*)
    bool set = false;
    if ((gModelInfos[id]->m_nFlags & 8) || id == gModelJellyfish || id == gModelJellyfish01) {
        set = true;
        gRwEngineInstance->dOpenDevice.fpRenderStateGet(0x1e, &old);
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(0x1e, 0);
    }
    RwObject* rw = m_rwObject;
    m_flags |= 0x2000;
    if (rw->type == 1)
        ((RpAtomic*)rw)->renderCallBack((RpAtomic*)rw);
    else
        RpClumpRender((RpClump *)rw);
    RenderEntity(m_pStreamingLink);
    RenderRoadSigns();
    if (set)
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(0x1e, old);
    m_flags &= 0xffffdfff;
}

// does the bounding sphere, grown by r, contain p?
// whether the col models' bounding spheres (centre +0x18, radius +0x24) of this and e overlap
// 0x543f10
bool CEntity::GetIsTouching(CEntity* e) {
    CVector c1, c2;
    GetOffset_542de0(&c1, &gModelInfos[m_modelIndex]->m_pColModel->m_boundSphere.m_center);
    e->GetOffset_542de0(&c2, &gModelInfos[e->m_modelIndex]->m_pColModel->m_boundSphere.m_center);
    float r = gModelInfos[e->m_modelIndex]->m_pColModel->m_boundSphere.m_radius +
              gModelInfos[m_modelIndex]->m_pColModel->m_boundSphere.m_radius;
    CVector d;
    d.x = c1.x - c2.x;
    d.y = c1.y - c2.y;
    d.z = c1.z - c2.z;
    return d.MagnitudeSqr() < r * r;
}

// 0x544060
bool CEntity::IsPointInBoundSphere(CVector* p, float r) {
    CVector c;
    GetOffset_542de0(&c, &gModelInfos[m_modelIndex]->m_pColModel->m_boundSphere.m_center);
    r = gModelInfos[m_modelIndex]->m_pColModel->m_boundSphere.m_radius + r;
    c.x -= p->x;
    c.y -= p->y;
    c.z -= p->z;
    float d2 = c.y * c.y + c.x * c.x + c.z * c.z;
    return d2 < r * r;
}

// is the bounding sphere visible to the camera (0xbfc448), with its first matrix (0xbfce94) or,
// while 0xbfcdb8 is set, the second (0xbfcedc)?
// 0x544140
bool CEntity::IsOnScreen() {
    CVector c;
    CVector* v = &gModelInfos[m_modelIndex]->m_pColModel->m_boundSphere.m_center;
    if (m_matrix) {
        CVector tmp, cc = *v;
        c = *MultiplyMatrixWithVector(&tmp, m_matrix, &cc);
    } else
        TransformSimple(&c, &m_placement, v);
    float r = gModelInfos[m_modelIndex]->m_pColModel->m_boundSphere.m_radius;
    if (gCamera.IsSphereVisibleM(&c, r, &gCamera.m_matInverse))
        return true;
    if (gCamera.m_bMirrorActive)
        return gCamera.IsSphereVisibleM(&c, r, &gCamera.m_matMirrorInverse);
    return false;
}

// false (and 0xbfeb20 counted) when the col box lies wholly beyond one of the two planes
// 0x544210
bool CEntity::GetIsBoundingBoxOnScreen() {
    CBaseModelInfo* mi = gModelInfos[m_modelIndex];
    CVector box[2];
    box[0] = mi->m_pColModel->m_vecMin;
    CColModel* col = mi->m_pColModel;
    box[1] = col->m_vecMax;
    CVector n[2];
    if (m_matrix) {
        CMatrix inv;
        InvertMatrix(m_matrix, &inv);
        TransformVectors(n, 2, &inv, gCamera.m_vecFrustumWorldNormals);
    } else {
        CSimpleTransform t = {0.0f, 0.0f, 0.0f, 0.0f};
        t.Invert(&m_placement);
        TransformVectorsSimple(n, 2, &t, gCamera.m_vecFrustumWorldNormals);
    }
    for (int i = 0; i < 2; i++) {
        CVector c = CVector(box[n[i].x < 0.0f].x, box[n[i].y < 0.0f].y,
                     box[n[i].z < 0.0f].z);
        CVector w;
        c = *GetOffset_542e50(&w, &c);
        float d = gCamera.m_vecFrustumWorldNormals[i].x * c.x + gCamera.m_vecFrustumWorldNormals[i].y * c.y +
                  gCamera.m_vecFrustumWorldNormals[i].z * c.z;
        if (d > gCamera.m_fFrustumPlaneOffsets[i]) {
            if (gCamera.m_bMirrorActive) {
                d = gCamera.m_vecFrustumWorldNormals_Mirror[i].x * c.x + gCamera.m_vecFrustumWorldNormals_Mirror[i].y * c.y +
                    gCamera.m_vecFrustumWorldNormals_Mirror[i].z * c.z;
                if (!(d > gCamera.m_fFrustumPlaneOffsets_Mirror[i]))
                    continue;
            }
            gNumCulled_bfeb20++;
            return false;
        }
    }
    return true;
}

// the entity goes into the list of every sector (or lod sector, flag 0x100) its rect covers
// 0x544450
void CEntity::AddToSectors(const CRect* rect) {
    CRect r = *rect;
    if (r.left < -3000.0f)
        r.left = -3000.0f;
    if (r.right >= 3000.0f)
        r.right = 2999.0f;
    if (r.top < -3000.0f)
        r.top = -3000.0f;
    if (r.bottom > 3000.0f)
        r.bottom = 2999.0f;
    if (m_flagBits.bit8) {
        int x0 = (int)(r.left / 200.0f + 15.0f), x1 = (int)(r.right / 200.0f + 15.0f);
        int y1 = (int)(r.bottom / 200.0f + 15.0f), y0 = (int)(r.top / 200.0f + 15.0f);
        for (int y = y0; y <= y1; y++)
            for (int x = x0; x <= x1; x++)
                gLodLists[y * 30 + x].AddItem(this);
        return;
    }
    int x0 = (int)floorf(r.left / 50.0f + 60.0f), x1 = (int)floorf(r.right / 50.0f + 60.0f);
    int y1 = (int)floorf(r.bottom / 50.0f + 60.0f), y0 = (int)floorf(r.top / 50.0f + 60.0f);
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++) {
            CPtrListDouble* list;
            switch (m_type) {
                case 1:
                    gSectors[ClampSector_544(x) + ClampSector_544(y) * 120].buildings.AddItem(this);
                    continue;
                case 2: list = &gRepeatSectors[(y & 15) * 16 + (x & 15)].lists[0]; break;
                case 3: list = &gRepeatSectors[(y & 15) * 16 + (x & 15)].lists[1]; break;
                case 4: list = &gRepeatSectors[(y & 15) * 16 + (x & 15)].lists[2]; break;
                case 5: list = &gSectors[ClampSector_544(x) + ClampSector_544(y) * 120].dummies; break;
            }
            list->AddItem(this);
        }
}

// takes the entity out of every sector (or lod sector) list its rect covers
// 0x5447d0
void CEntity::Remove() {
    CRect bound;
    GetBoundRect(&bound);
    CRect r = bound;
    if (r.left < -3000.0f)
        r.left = -3000.0f;
    if (r.right >= 3000.0f)
        r.right = 2999.0f;
    if (r.top < -3000.0f)
        r.top = -3000.0f;
    if (r.bottom > 3000.0f)
        r.bottom = 2999.0f;
    if (m_flagBits.bit8) {
        int x0 = (int)(r.left / 200.0f + 15.0f), x1 = (int)(r.right / 200.0f + 15.0f);
        int y1 = (int)(r.bottom / 200.0f + 15.0f), y0 = (int)(r.top / 200.0f + 15.0f);
        for (int y = y0; y <= y1; y++)
            for (int x = x0; x <= x1; x++)
                gLodLists[y * 30 + x].DeleteItem(this);
        return;
    }
    int x0 = (int)floorf(r.left / 50.0f + 60.0f), x1 = (int)floorf(r.right / 50.0f + 60.0f);
    int y1 = (int)floorf(r.bottom / 50.0f + 60.0f), y0 = (int)floorf(r.top / 50.0f + 60.0f);
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++) {
            CPtrListDouble* list;
            switch (m_type) {
                case 1:
                    gSectors[ClampSector_544(x) + ClampSector_544(y) * 120].buildings.DeleteItem(this);
                    continue;
                case 2: list = &gRepeatSectors[(y & 15) * 16 + (x & 15)].lists[0]; break;
                case 3: list = &gRepeatSectors[(y & 15) * 16 + (x & 15)].lists[1]; break;
                case 4: list = &gRepeatSectors[(y & 15) * 16 + (x & 15)].lists[2]; break;
                case 5: list = &gSectors[ClampSector_544(x) + ClampSector_544(y) * 120].dummies; break;
            }
            list->DeleteItem(this);
        }
}

// trees sway in the wind: the frame's at vector gets an x / y lean (a table walk in strong wind,
// else a sine of time), stronger for model kind 0x1000, plus the local wind sources
// 0x544b50
void CEntity::ApplyWindSway() {
    if (gUserPause || gCodePause || !m_rwObject)
        return;
    RwMatrix* m = &m_rwObject->parent->modelling;
    if (!m)
        return;
    if (gWind < 0.5f) {
        if (gWind < 0.2f)
            m->at.x = sinf((float)((gTimeMs + (uintptr_t)this) & 0xfff) * 0.0015332032f) * 0.005f;
        else
            m->at.x = sinf((float)((gTimeMs + (uintptr_t)this) & 0xfff) * 0.0015332032f) * 0.008f;
    } else {
        unsigned t = (gTimeMs * 8 + m_randomSeed) & 0xffff;
        unsigned hi = t >> 12 & 0xf;
        float f = (float)(t & 0xfff) * 0.00024414062f;
        float s = (1.0f - f) * gWindTable_93f6f8[hi] + 1.0f + f * gWindTable_93f6f8[(hi + 1) & 0xf];
        m->at.x = s * 0.015f * gWind;
    }
    if ((gModelInfos[m_modelIndex]->m_nFlags & 0x7800) == 0x1000)
        m->at.x = gWind * 0.03f + m->at.x;
    m->at.y = m->at.x;
    m->at.x = gWindDir.x * m->at.x;
    m->at.y = m->at.y * gWindDir.y;
    CVector* p = &m_matrix->pos;
    if (!m_matrix)
        p = (CVector*)&m_placement;
    FindWindModifier(*p, &m->at.x, &m->at.y);
    UpdateRwFrame();
}

// leans the matrix's at vector: a table walk over (x + y, time) scaled by the wind strength
// 0x544d30
void CEntity::ModifyMatrixForBannerInWind() {
    if (gUserPause || gCodePause)
        return;
    unsigned short t = (unsigned short)(((unsigned short)((short)((m_matrix ? m_matrix->pos : *(CVector*)&m_placement).x +
                                                                  (m_matrix ? m_matrix->pos : *(CVector*)&m_placement).y)
                                                          << 6) +
                                         (unsigned short)gTimeMs)
                                        << 4);
    unsigned short hi = t >> 11;
    float f = (float)((t & 0x7ff) * 0.00048828125);
    float s = (1.0f - f) * gWindTable_93f738[hi] + f * gWindTable_93f738[(hi + 1) & 0x1f];
    float k;
    if (gWind < 0.1f)
        k = 0.2f;
    else if (gWind < 0.8f)
        k = 0.43f;
    else
        k = 0.66f;
    k = k * s;
    float z = sqrtf(1.0f - k * k);
    CVector r = CrossProduct(GetMatrixInl_542(this)->up, GetMatrixInl_542(this)->at);
    r.z = 0.0f;
    r.Normalise();
    CVector at = CVector(r.x * k, r.y * k, z);
    r = CrossProduct(GetMatrixInl_542(this)->up, at);
    GetMatrixInl_542(this)->right.x = r.x;
    GetMatrixInl_542(this)->right.y = r.y;
    GetMatrixInl_542(this)->right.z = r.z;
    GetMatrixInl_542(this)->at.x = at.x;
    GetMatrixInl_542(this)->at.y = at.y;
    GetMatrixInl_542(this)->at.z = at.z;
    if (m_rwObject) {
        RwMatrix* rw = &m_rwObject->parent->modelling;
        if (m_matrix)
            m_matrix->UpdateRwMatrix(rw);
        else
            m_placement.UpdateRwMatrix(rw);
    }
    UpdateRwFrame();
}

// the entity's col model: a vehicle's own one, else its model's (+0x14)
// 0x545010
CColModel* CEntity::GetColModel() {
    if (m_type == 2) {
        signed char i = ((CVehicle*)this)->m_vehicleSpecialColIndex; // type 2: a vehicle
        if (i > -1)
            return CVehicle::m_aSpecialColModel + i;
    }
    return gModelInfos[m_modelIndex]->m_pColModel;
}

// inline vector arithmetic as the original has it here (the out-of-line operators are 0x410200-0x410280)
static inline CVector VecAdd_545(const CVector& a, const CVector& b) {
    CVector r = CVector(a.x + b.x, a.y + b.y, a.z + b.z);
    return r;
}
static inline CVector VecSub_545(const CVector& a, const CVector& b) {
    CVector r = CVector(a.x - b.x, a.y - b.y, a.z - b.z);
    return r;
}
static inline CVector VecScale_545(float f, const CVector& v) {
    CVector r = CVector(f * v.x, f * v.y, f * v.z);
    return r;
}
// the four ground corners (z = the position's) of the col box's projection: the longest of the
// matrix rows' xy extents gives the long axis, the other two the width
// 0x545050
void CEntity::CalculateBBProjection(CVector* o1, CVector* o2, CVector* o3, CVector* o4) {
    float mx = sqrtf(GetMatrixInl_542(this)->right.x * GetMatrixInl_542(this)->right.x +
                     GetMatrixInl_542(this)->right.y * GetMatrixInl_542(this)->right.y);
    float my = sqrtf(GetMatrixInl_542(this)->up.x * GetMatrixInl_542(this)->up.x +
                     GetMatrixInl_542(this)->up.y * GetMatrixInl_542(this)->up.y);
    float mz = sqrtf(GetMatrixInl_542(this)->at.x * GetMatrixInl_542(this)->at.x +
                     GetMatrixInl_542(this)->at.y * GetMatrixInl_542(this)->at.y);
    float sx = gModelInfos[m_modelIndex]->m_pColModel->m_vecMax.x > -gModelInfos[m_modelIndex]->m_pColModel->m_vecMin.x
                   ? gModelInfos[m_modelIndex]->m_pColModel->m_vecMax.x
                   : -gModelInfos[m_modelIndex]->m_pColModel->m_vecMin.x;
    float sy = gModelInfos[m_modelIndex]->m_pColModel->m_vecMax.y > -gModelInfos[m_modelIndex]->m_pColModel->m_vecMin.y
                   ? gModelInfos[m_modelIndex]->m_pColModel->m_vecMax.y
                   : -gModelInfos[m_modelIndex]->m_pColModel->m_vecMin.y;
    float sz = gModelInfos[m_modelIndex]->m_pColModel->m_vecMax.z > -gModelInfos[m_modelIndex]->m_pColModel->m_vecMin.z
                   ? gModelInfos[m_modelIndex]->m_pColModel->m_vecMax.z
                   : -gModelInfos[m_modelIndex]->m_pColModel->m_vecMin.z;
    float dx = sx * mx * 2.0f;
    float dy = sy * my * 2.0f;
    float dz = sz * mz * 2.0f;
    CVector dir, c1, c2;
    float a, b, c, d;
    if (dx > dy && dx > dz) {
        CVector t = CVector(GetMatrixInl_542(this)->right.x, GetMatrixInl_542(this)->right.y, 0.0f);
        dir = t;
        c1 = VecAdd_545(m_matrix ? m_matrix->pos : *(CVector*)&m_placement, VecScale_545(sx, dir));
        c2 = VecSub_545(m_matrix ? m_matrix->pos : *(CVector*)&m_placement, VecScale_545(sx, dir));
        dir.Normalise();
        a = (GetMatrixInl_542(this)->up.y * dir.y + GetMatrixInl_542(this)->up.x * dir.x) * sy;
        c = (GetMatrixInl_542(this)->up.y * dir.x - GetMatrixInl_542(this)->up.x * dir.y) * sy;
        b = (GetMatrixInl_542(this)->at.y * dir.y + GetMatrixInl_542(this)->at.x * dir.x) * sz;
        d = (GetMatrixInl_542(this)->at.y * dir.x - GetMatrixInl_542(this)->at.x * dir.y) * sz;
    } else if (dy > dz) {
        CVector t = CVector(GetMatrixInl_542(this)->up.x, GetMatrixInl_542(this)->up.y, 0.0f);
        dir = t;
        c1 = VecAdd_545(m_matrix ? m_matrix->pos : *(CVector*)&m_placement, VecScale_545(sy, dir));
        c2 = VecSub_545(m_matrix ? m_matrix->pos : *(CVector*)&m_placement, VecScale_545(sy, dir));
        dir.Normalise();
        a = (GetMatrixInl_542(this)->right.y * dir.y + GetMatrixInl_542(this)->right.x * dir.x) * sx;
        c = (GetMatrixInl_542(this)->right.y * dir.x - GetMatrixInl_542(this)->right.x * dir.y) * sx;
        b = (GetMatrixInl_542(this)->at.y * dir.y + GetMatrixInl_542(this)->at.x * dir.x) * sz;
        d = (GetMatrixInl_542(this)->at.y * dir.x - GetMatrixInl_542(this)->at.x * dir.y) * sz;
    } else {
        CVector t = CVector(GetMatrixInl_542(this)->at.x, GetMatrixInl_542(this)->at.y, 0.0f);
        dir = t;
        c1 = VecAdd_545(m_matrix ? m_matrix->pos : *(CVector*)&m_placement, VecScale_545(sz, dir));
        c2 = VecSub_545(m_matrix ? m_matrix->pos : *(CVector*)&m_placement, VecScale_545(sz, dir));
        dir.Normalise();
        a = (GetMatrixInl_542(this)->right.y * dir.y + GetMatrixInl_542(this)->right.x * dir.x) * sx;
        c = (GetMatrixInl_542(this)->right.y * dir.x - GetMatrixInl_542(this)->right.x * dir.y) * sx;
        b = (GetMatrixInl_542(this)->up.x * dir.x + GetMatrixInl_542(this)->up.y * dir.y) * sy;
        d = (GetMatrixInl_542(this)->up.y * dir.x - GetMatrixInl_542(this)->up.x * dir.y) * sy;
    }
    CVector perp = CVector(dir.y, -dir.x, 0.0f);
    float w1 = (b < 0.0f ? -b : b) + (a < 0.0f ? -a : a);
    float w2 = (d < 0.0f ? -d : d) + (c < 0.0f ? -c : c);
    CVector pw = VecScale_545(w2, perp);
    CVector dw = VecScale_545(w1, dir);
    *o1 = VecSub_545(VecAdd_545(c1, dw), pw);
    *o2 = VecAdd_545(VecAdd_545(c1, pw), dw);
    *o3 = VecAdd_545(VecSub_545(c2, pw), dw);
    *o4 = VecSub_545(VecSub_545(c2, pw), dw);
    o1->z = o2->z = o3->z = o4->z = (m_matrix ? m_matrix->pos : *(CVector*)&m_placement).z;
}

// ~CEntity: the lod loses a child, the rw object goes, references are cleared
// 0x545c80
CEntity::~CEntity() {
    if (m_lod)
        m_lod->m_numLodChildren--;
    DeleteRwObject();
    ResolveReferences();
}

// animates the clump: objects of type 4 at +0x13c with 0xc0fd4c, else with the time step and
// whether the entity is on screen (flag 0x20000: offscreen, set here unless forced)
// 0x545cf0
void CEntity::UpdateAnim() {
    m_flagBits.bit23 = 0;
    if (!m_rwObject || m_rwObject->type != 2 || !GetAnimHierarchy(m_rwObject))
        return;
    if (m_type == 4 && ((CObject*)this)->m_objectType == 4) {
        UpdateClumpAnim(m_rwObject, (float)(gTimeStepNonClipped / 50.0), true);
        return;
    }
    if (!m_flagBits.bit17)
        m_flagBits.bit17 = !IsOnScreen();
    UpdateClumpAnim(m_rwObject, (float)(gTimeStep / 50.0), !m_flagBits.bit17);
}

// Keep the position accessor inline at every use to match the repeated matrix tests.
static inline CVector* RenderPosition(CPlaceable* e) { return PLACEABLE_POS(e); }

// pre-render: the model's first-render setup (2d effect lights, pipeline, alpha fade in), tree
// sway, then per type: buildings' kind 0x4800 effect, objects' specific effects (lights,
// flickering lamps, shadows, glass, moving-part frames), and the pole shadows of some models
// 0x545dc0
void CEntity::PreRender() {
    CBaseModelInfo* mi = gModelInfos[m_modelIndex];
    CAtomicModelInfo* ami = mi->AsAtomicModelInfoPtr();
    if (mi->m_n2dfxCount)
        ProcessLightsForEntity();
    if (!(mi->m_nFlags & 1)) {
        mi->m_nFlags |= 1;
        if (ami) {
            RpAtomic* atomic = (RpAtomic*)ami->m_pRwObject;
            if (atomic && RpMatFXAtomicQueryEffects(atomic) && atomic->geometry)
                RpGeometryForAllMaterials(atomic->geometry, Func_5426f0_545, 0);
        }
#ifdef GTA_PORT
        // Port: the model fade-in stepped +16 per frame, 5.5x faster at 165 fps (docs/fps P18). It steps on 30 fps
        // ticks only. The if below and its else are the body of this if.
        if (Port30Tick())
#endif
        if (mi->m_nAlpha < 0xef)
            mi->m_nAlpha += 16;
        else
            mi->m_nAlpha = 0xff;
        if (ami)
            SetupAtomicPipeline((RpAtomic*)ami->m_pRwObject, 0);
        else if (mi->GetModelType() == 5)
            SetupClumpAtomicPipelines_5f2dc0((RpClump*)mi->m_pRwObject, 0);
    }
    if (!(m_flags & 0x200000))
        return;
    if (ami) {
        if (((ami->m_nFlags & 0x7800) == 0x800 || (ami->m_nFlags & 0x7800) == 0x1000) &&
            (m_type != 4 || !(((CObject*)this)->m_objectFlags & 0x40))) {
            float d = sqrtf((RenderPosition(&gCamera)->x - RenderPosition(this)->x) * (RenderPosition(&gCamera)->x - RenderPosition(this)->x) +
                            (RenderPosition(&gCamera)->y - RenderPosition(this)->y) * (RenderPosition(&gCamera)->y - RenderPosition(this)->y));
            gNearestTreeDist_9435c0 = gNearestTreeDist_9435c0 < d ? gNearestTreeDist_9435c0 : d;
            ApplyWindSway();
        }
    }
    switch (m_type) {
    case 1:
        if (ami && (ami->m_nFlags & 0x7800) == 0x4800)
            ModifyMatrixForCrane();
        break;
    case 4:
        if (m_modelIndex == g_93fe20) {
            CPickups::DoCollectableEffects(this);
            UpdateRW();
            UpdateRwFrame();
        } else if (m_modelIndex == g_93fe24) {
            CPickups::DoMoneyEffects(this);
            UpdateRW();
            UpdateRwFrame();
        } else if (m_modelIndex == g_93fe28 || m_modelIndex == g_93fe2c || m_modelIndex == g_93fe34) {
            if (((CObject*)this)->m_objectFlags & 1) {
                CPickups::DoMineEffects(this);
                UpdateRW();
                UpdateRwFrame();
            }
        } else if (m_modelIndex == 0x159) {
            if (gReplayMode != 1) {
                CVector p = *RenderPosition(this);
                float c = (rand() & 15) * 0.0625f;
                StoreShadowToBeRendered(2, gShadowTextures[5], &p, 8.0f, 0.0f, 0.0f, -8.0f, 255,
                                        c * 200.0f, c * 160.0f, c * 120.0f, 20.0f, 0, 1.0f, 0, 0);
                AddLight(0, p, CVector(0.0f, 0.0f, 0.0f), 8.0f, c, c * 0.8f, c * 0.6f, 0, 1, 0);
                RegisterCoronaWithTexture((uintptr_t)this, 0, c * 255.0f, c * 220.0f, c * 190.0f, 255, &p,
                                          c * 6.0f, 300.0f, gCoronaTextures[0], 0, 1, 0, 0, 0.0f, 0,
                                          1.5f, 0, 15.0f, 0, 0);
            }
        } else if (m_modelIndex == g_93ffe8) {
            CVector p = *RenderPosition(this);
            float c = (rand() & 15) * 0.0625f;
            c = c > 0.5f ? c : 0.5f;
            StoreShadowToBeRendered(2, gShadowTextures[5], &p, 8.0f, 0.0f, 0.0f, -8.0f, 255,
                                    c * 200.0f, c * 200.0f, c * 200.0f, 20.0f, 0, 1.0f, 0, 0);
            AddLight(0, p, CVector(0.0f, 0.0f, 0.0f), 32.0f, c, c, c, 0, 1, 0);
            RegisterCoronaWithTexture((uintptr_t)this, 0, c * 255.0f, c * 255.0f, c * 255.0f, 255, &p,
                                      c * 6.0f, 300.0f, gCoronaTextures[0], 0, 1, 0, 0, 0.0f, 0,
                                      1.5f, 0, 15.0f, 0, 0);
        } else if (IsGlassModel(this)) {
            Func_542b30();
        } else if (((CObject*)this)->m_objectFlags & 1) {
            CPickups::DoPickUpEffects(this);
            UpdateRW();
            UpdateRwFrame();
        } else if (m_modelIndex == 0x156) {
            CVector a, b;
            a = *RenderPosition(this) - gCamera.m_cameraMatrix.right * 0.07f;
            b = *RenderPosition(this) + gCamera.m_cameraMatrix.right * 0.07f;
            if (((CPhysical*)this)->m_vecMoveSpeed.Magnitude2D() > 0.03f)
                RegisterStreak((intptr_t)this, 100, 100, 100, 0xff, a, b);
        } else if (m_modelIndex == 0x158) {
            CVector a, b;
            a = *RenderPosition(this) - gCamera.m_cameraMatrix.right * 0.07f;
            b = *RenderPosition(this) + gCamera.m_cameraMatrix.right * 0.07f;
            if (((CPhysical*)this)->m_vecMoveSpeed.Magnitude2D() > 0.03f) {
                float level;
                if (!GetWaterLevelNoWaves(RenderPosition(this)->x, RenderPosition(this)->y, RenderPosition(this)->z, &level, 0, 0) ||
                    !(RenderPosition(this)->z <= level))
                    RegisterStreak((intptr_t)this, 0xff, 0xa0, 100, 0xff, a, b);
            }
        } else if (m_modelIndex == gModelBeachball) {
            if ((*RenderPosition(&gCamera) - *RenderPosition(this)).Magnitude() < 50.0f) {
                CVector p1 = *RenderPosition(this);
                StoreShadowToBeRendered(1, gShadowTextures[1], &p1, 0.4f, 0.0f, 0.0f, -0.4f, gCurColours.field_48, gCurColours.field_48,
                                        gCurColours.field_48, gCurColours.field_48, 20.0f, 0, 1.0f, 0, 0);
            }
        } else if (m_modelIndex == g_93ff68 || m_modelIndex == g_93ffa4 || m_modelIndex == g_93ff88 ||
                   m_modelIndex == g_93ffc8 || m_modelIndex == g_93ff84) {
            if ((*RenderPosition(&gCamera) - *RenderPosition(this)).Magnitude() < 110.0f) {
                CVector p2 = *RenderPosition(this);
                StoreShadowToBeRendered(1, gShadowTextures[1], &p2, 2.0f, 0.0f, 0.0f, -2.0f, 0x80, 0x80, 0x80, 0x80,
                                        50.0f, 0, 1.0f, 0, 0);
            }
        } else if (m_modelIndex == g_93ffa0)
            BuildWindSockMatrix();
        // fall through
    case 5:
        // pole shadows (and the 0x4a4050 effect) of some models
        if (m_modelIndex == MI_TRAFFICLIGHTS) {
            DisplayActualLight(this);
            StoreShadowForPole(this, 2.957f, 0.147f, 0.0f, 16.0f, 0.4f, 0);
        } else if (m_modelIndex == MI_TRAFFICLIGHTS_VERTICAL)
            DisplayActualLight(this);
        else if (m_modelIndex == MI_TRAFFICLIGHTS_MIAMI) {
            DisplayActualLight(this);
            StoreShadowForPole(this, 4.81f, 0.0f, 0.0f, 16.0f, 0.4f, 0);
        } else if (m_modelIndex == MI_TRAFFICLIGHTS_TWOVERTICAL) {
            DisplayActualLight(this);
            StoreShadowForPole(this, 7.503f, 0.0f, 0.0f, 16.0f, 0.4f, 0);
        } else if (m_modelIndex == MI_TRAFFICLIGHTS_3 || m_modelIndex == MI_TRAFFICLIGHTS_4 ||
                 m_modelIndex == MI_TRAFFICLIGHTS_GAY || m_modelIndex == MI_TRAFFICLIGHTS_5)
            DisplayActualLight(this);
        else if (m_modelIndex == MI_SINGLESTREETLIGHTS1)
            StoreShadowForPole(this, 0.744f, 0.0f, 0.0f, 16.0f, 0.4f, 0);
        else if (m_modelIndex == MI_SINGLESTREETLIGHTS2)
            StoreShadowForPole(this, 0.043f, 0.0f, 0.0f, 16.0f, 0.4f, 0);
        else if (m_modelIndex == MI_SINGLESTREETLIGHTS3)
            StoreShadowForPole(this, 1.143f, 0.145f, 0.0f, 16.0f, 0.4f, 0);
        else if (m_modelIndex == g_93fdac)
            StoreShadowForPole(this, 0.0f, -0.048f, 0.0f, 16.0f, 0.4f, 0);
        else if (m_modelIndex == MI_TRAFFICLIGHTS_VEGAS) {
            DisplayActualLight(this);
            StoreShadowForPole(this, 7.5f, 0.2f, 0.0f, 16.0f, 0.4f, 0);
        }
        break;
    }
}

// 0x546c10
bool CEntity::IsVisibleOnScreen() {
    if (m_rwObject) {
        if ((m_flags & 128)) {
            return IsOnScreen();
        }
        return false;
    }
    return false;
}

// height of the col model's base below the entity's origin (min z of the box, negated)
// 0x546c30
float CEntity::GetDistanceFromCentreOfMassToBase() {
    return -GetColModel()->m_vecMin.z;
}

// 0x546c70 target: ??_GCEntity@@UAEPAXI@Z

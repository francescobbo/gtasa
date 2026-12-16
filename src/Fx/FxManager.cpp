#include <stdio.h>
#include "FxQuality.h"
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include "Fx.h"
#include "RwGlobals.h"
#include "FxManager.h"
#include "rw_api.h"
#include "RwCamera.h"

// units.txt row 0x4b05a0-0x4b1260: the effects manager CFxManager (include/FxManager.h, include/Fx.h).
// Boundary: the list (src/Fx/List.cpp, 0x4b02b2-0x4b05a0) is a separate object: the manager calls it and never inlines it.
// This file is the address run 0x4b05a0-0x4b1260: CFxManager's members, plus the fragments that have no other
// proven object (CFxParticle ctor/dtor, CFxSystem::DeleteSelf 0x4b08d0, CFxListItemWrapper ctor 0x4b0620), kept with
// their address neighbours (unproven: objmap low confidence).
// Placeholder names (Func_<addr>, field_<off>) wherever no evidence names them.

// emits the vector deleting dtor of CFxParticle (nothing calls it; the original's `delete[] m_particles` was dropped).
// Not matching: the original's scalar path calls ~CFxListItem (0x4b02d0), ours drops the empty base dtor call.
void Emit_CFxParticle_vdtor(CFxParticle* p) { delete[] p; }

// 0x4b0fc0 target: ??_ECFxParticle@@QAEPAXI@Z

// 0x4b0640
CFxFrustum* CFxManager::GetFrustumInfo() { return &m_frustum; }

// the frustum's bounding sphere (around the far plane, from the view window) and its 4 side planes
// 0x4b0650
void CFxManager::CalcFrustumInfo(RwCamera_fx* camera) {
    RwCamera_fx* cam = camera;
    float vx = camera->viewWindow[1];
    RwFrame* frame = camera->parent;
    float vy = camera->viewWindow[0];
    float a = sqrt(vy * vy + vx * vx);
    float t = atan2(a, 1.0f) * 57.295826f;
    float h = sqrt(a * a + 1.0f) * camera->farPlane;
    float r = sin(t * 0.017453279f) * (h / sin((180.0f - (t + t)) * 0.017453279f));
    RwV3d* at = &frame->modelling.at;
    RwV3d* pos = &frame->modelling.pos;
    m_frustum.m_sphere.m_centre.x = at->x * r + pos->x;
    m_frustum.m_sphere.m_centre.y = at->y * r + pos->y;
    m_frustum.m_sphere.m_centre.z = at->z * r + pos->z;
    m_frustum.m_sphere.m_radius = r;
    for (int i = 0; i < 4; i++) {
        // RwFrustumPlane: normal, distance, closest x/y/z. Planes 2..5 of the camera (+0xbc + i * 0x14);
        // RwCamera_fx is the prefix of RwCamera (RwCamera.h), so the frustum planes are reached through it.
        RwFrustumPlane* p = &((RwCamera*)cam)->frustumPlanes[i + 2];
        m_frustum.m_planes[i].m_normal.x = p->plane.normal.x;
        m_frustum.m_planes[i].m_normal.y = p->plane.normal.y;
        m_frustum.m_planes[i].m_normal.z = p->plane.normal.z;
        m_frustum.m_planes[i].m_dist = p->plane.distance;
    }
}

extern float gfLaRiotsLightMult; // 0x943ff0 (0..1, darkens the effects)
// 0x4b0810
void CFxManager::Render(RwCamera_fx* cam, bool b) {
    float brightness = 1.0f - gfLaRiotsLightMult;
    field_b8 = 0;
    brightness = brightness * 0.6f + 0.4f;
    RwRenderStateSet(0x14, 1);
    RwRenderStateSet(6, 1);
    RwRenderStateSet(8, 0);
    RwRenderStateSet(0x1e, 0);
    for (CFxSystemBP* bp = (CFxSystemBP*)m_systemBPs.head; bp; bp = (CFxSystemBP*)bp->next)
        bp->Render(cam, brightness, b);
    RwRenderStateSet(8, 1);
    RwRenderStateSet(6, 1);
}

unsigned HashKeyUpper(const char* s); // 0x54d090
// blueprint by name (0 when unknown; the original also formats a "not found" message it never shows)
// 0x4b0900
CFxSystemBP* CFxManager::FindFxSystemBP(const char* name) {
    unsigned key = HashKeyUpper(name);
    for (CFxSystemBP* b = (CFxSystemBP*)m_systemBPs.head; b; b = (CFxSystemBP*)b->next)
        if (key == b->m_nameKey)
            return b;
    char msg[0x80];
    sprintf(msg, "Cannot Find Fx System Blueprint - %s", name);
    return 0;
}

// 0x4b0950
void CFxManager::ReturnParticle(CFxParticle* p) { m_freeParticles.AddToFront((CListLink*)p); }

// 0x4b0960
CFxParticle* CFxManager::GetParticle(bool none) {
    if (none)
        return 0;
    return (CFxParticle*)m_freeParticles.RemoveHead();
}

// 0x4b0980
void CFxManager::SetWindData(CVector* dir, float* strength) {
    m_windDir = dir;
    m_windStrength = strength;
}

// 0x4b09a0
void CFxManager::FreeUpParticle() {
    CFxSystem* sys;
    do {
        int n = m_systems.Func_4b03d0();
        sys = (CFxSystem*)m_systems.GetAt(true, rand() % n);
    } while (sys->field_62_b5 || !sys->m_bp->FreePrtFromPrims(sys));
}

// 0x4b09e0
RwMatrix_fx* CFxManager::FxRwMatrixCreate() { return m_matrices[m_numMatrices++]; }

// 0x4b0a00
void CFxManager::FxRwMatrixDestroy(RwMatrix_fx* m) { m_numMatrices--; }


// 0x4b0a80 target: ??0CFxParticle@@QAE@XZ
// (the implicit ctor; the implicit dtor 0x4b0a90 jumps to 0x4b02d0)

// whether the blueprint's bounding sphere (in world space) is in the frustum; no sphere: always
// 0x4b0aa0
bool CFxManager::ShouldCreate(CFxSystemBP* bp, RwMatrix_fx* local, RwMatrix_fx* parent, bool ignoreBounds) {
    if (!ignoreBounds && bp->m_sphere) {
        RwMatrix_fx* m = FxRwMatrixCreate();
        if (parent)
            RwMatrixMultiply(m, local, parent);
        else
            memcpy(m, local, sizeof(RwMatrix_fx));
        CFxSphere s;
        RwV3dTransformPoints(&s.m_centre, &bp->m_sphere->m_centre, 1, m);
        s.m_radius = bp->m_sphere->m_radius;
        FxRwMatrixDestroy(m);
        if (!m_frustum.IsCollision(&s))
            return false;
    }
    return true;
}

// 0x4b0c50
CFxSystem* CFxManager::CreateFxSystem(CFxSystemBP* bp, CVector* pos, RwMatrix_fx* parent, bool ignoreBounds) {
    if (!bp)
        return 0;
    RwMatrix_fx* m = FxRwMatrixCreate();
    m->at.z = 1.0f;
    m->up.y = 1.0f;
    m->flags |= 0x20003;
    m->right.x = 1.0f;
    m->up.x = 0.0f;
    m->right.z = 0.0f;
    m->right.y = 0.0f;
    m->at.y = 0.0f;
    m->at.x = 0.0f;
    m->up.z = 0.0f;
    m->pos.z = 0.0f;
    m->pos.y = 0.0f;
    m->pos.x = 0.0f;
    m->pos.x = pos->x;
    m->pos.y = pos->y;
    m->pos.z = pos->z;
    RwMatrixUpdate(m);
    if (!ShouldCreate(bp, m, parent, ignoreBounds)) {
        m_numMatrices--;
        return 0;
    }
    CFxSystem* sys = new CFxSystem;
    sys->Init(bp, m, parent);
    m_systems.AddToFront((CListLink*)sys);
    if (gFx.GetFxQuality() == 0)
        sys->SetRateMult(0.5f);
    else if (gFx.GetFxQuality() == 1)
        sys->SetRateMult(0.75f);
    else if (gFx.GetFxQuality() >= 2)
        sys->SetRateMult(1.0f);
    m_numMatrices--;
    return sys;
}

// the system's particles go back to the free list; each prim blueprint keeps its live particles at +0x20
// 0x4b0db0
void CFxManager::DestroyFxSystem(CFxSystem* sys) {
    for (int i = 0; i < sys->m_bp->m_numPrims; i++) {
        CFxParticle* p = (CFxParticle*)sys->m_bp->m_prims[i]->m_particles.head;
        while (p) {
            CFxParticle* next = (CFxParticle*)p->next;
            if (p->m_system == sys) {
                (&sys->m_bp->m_prims[i]->m_particles)->Remove((CListLink*)p);
                gFxManager.m_freeParticles.AddToFront((CListLink*)p);
            }
            p = next;
        }
    }
    m_systems.Remove((CListLink*)sys);
    sys->Exit();
    delete sys;
}

// 0x4b0f00
bool CFxManager::Init() {
    m_pool.Init();
    m_numMatrices = 0;
    for (int i = 0; i < 8; i++)
        m_matrices[i] = RwMatrixCreate();
    m_particles = new CFxParticle[1000];
    for (int i = 0; i < 1000; i++)
        m_freeParticles.AddToFront((CListLink*)&m_particles[i]);
    return true;
}

// 0x4b1080
void CFxManager::Update(RwCamera_fx* cam, float dt) {
    CalcFrustumInfo(cam);
    for (CFxSystemBP* bp = (CFxSystemBP*)m_systemBPs.head; bp; bp = (CFxSystemBP*)bp->next)
        bp->Update(dt);
    CFxSystem* sys = (CFxSystem*)m_systems.head;
    while (sys) {
        CFxSystem* next = (CFxSystem*)sys->next;
        if (sys->Update(cam, dt))
            DestroyFxSystem(sys);
        sys = next;
    }
}

// 0x4b10f0
// the manager's reset: live systems freed, the lists and pool emptied, the particle array rebuilt
void CFxManager::Func_4b10f0() {
    DestroyAllFxSystems();
    m_systemBPs.RemoveAll();
    m_pool.Reset();
    m_freeParticles.RemoveAll();
    m_particles = new CFxParticle[1000];
    int i = 0;
    do {
        m_freeParticles.AddToFront((CListLink*)(m_particles + i));
        i++;
    } while (i < 1000);
}

// 0x4b1200
CFxSystem* CFxManager::CreateFxSystemByName(const char* name, CVector* pos, RwMatrix_fx* parent, bool ignoreBounds) {
    return CreateFxSystem(FindFxSystemBP(name), pos, parent, ignoreBounds);
}


// 0x4b0620
CFxListItemWrapper::CFxListItemWrapper() {}

void RemoveTxdSlot(int);                  // 0x766310

// 0x4b1020
void CFxManager::Func_4b1020() {
    DestroyAllFxSystems();
    m_systemBPs.RemoveAll();
    m_particles = 0;
    m_freeParticles.RemoveAll();
    RemoveTxdSlot(m_txdSlot);
    RwMatrix_fx** matrix = m_matrices;
    int n = 8;
    do {
        RwMatrixDestroy((RwMatrix *)((uintptr_t)*matrix));
        matrix = matrix + 1;
        n = n + -1;
    } while (n != 0);
    m_pool.Exit();
}

// the scalar deleting form of ~CFxSystem: the delete call (0x8534bd) is operator delete
// 0x4b08d0
void* CFxSystem::DeleteSelf(unsigned char flags) {
    this->~CFxSystem();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

#pragma auto_inline(off)
// the sphere's constructor (0x4b1580) is implicit
// 0x4b05a0
inline CFxFrustum::CFxFrustum() {}

// 0x4b05b0
inline CFxManager::~CFxManager() {}

// 0x4b0a10
// (the members' constructors are implicit: the lists, the frustum's 0x4b05a0, the pool 0x4b1260)
inline CFxManager::CFxManager() {
    m_particles = 0;
}

// 0x899970 target: ??__EgFxManager@@YAXXZ
// 0x89d340 target: ??__FgFxManager@@YAXXZ
CFxManager gFxManager; // 0xb12650
#pragma auto_inline(on)


#pragma auto_inline(off) // the original calls it, ours inlined it
// 0x4b0b50
CFxSystem* CFxManager::Func_4b0b50(CFxSystemBP* bp, RwMatrix_fx* local, RwMatrix_fx* parent, bool ignoreBounds) {
    if (bp == 0)
        return 0;
    if (!ShouldCreate(bp, local, parent, ignoreBounds))
        return 0;
    CFxSystem* sys = new CFxSystem();
    sys->Init(bp, local, parent);
    m_systems.AddToFront((CListLink*)sys);
    if (gFx.GetFxQuality() == 0)
        sys->SetRateMult(0.5f);
    else if (gFx.GetFxQuality() == 1)
        sys->SetRateMult(0.75f);
    else if (gFx.GetFxQuality() >= 2)
        sys->SetRateMult(1.0f);
    return sys;
}
#pragma auto_inline(on)

// name: Android FxManager_c::DestroyAllFxSystems (DestroyFxSystem inlined; called by Fx_c::Reset)
// 0x4b0e40
// the systems' particles of each prim that belong to a dying system go back to the free list
void CFxManager::DestroyAllFxSystems() {
    CList* systems = &m_systems;
    CFxSystem* sys = (CFxSystem*)systems->head;
    while (sys) {
        CFxSystem* next = (CFxSystem*)sys->next;
        for (int i = 0; i < sys->m_bp->m_numPrims; i++) {
            CFxParticle* p = (CFxParticle*)sys->m_bp->m_prims[i]->m_particles.head;
            while (p) {
                CFxParticle* pnext = (CFxParticle*)p->next;
                if (p->m_system == sys) {
                    sys->m_bp->m_prims[i]->m_particles.Remove((CListLink*)p);
                    gFxManager.m_freeParticles.AddToFront((CListLink*)p);
                }
                p = pnext;
            }
        }
        systems->Remove((CListLink*)sys);
        sys->Exit();
        sys->~CFxSystem();
        operator delete(sys);
        sys = next;
    }
}

// 0x4b11a0
// the blueprint search is inline here (not a call to FindFxSystemBP) to keep the original's shape
CFxSystem* CFxManager::Func_4b11a0(const char* name, RwMatrix_fx* local, RwMatrix_fx* parent, bool ignoreBounds) {
    unsigned key = HashKeyUpper(name);
    CFxSystemBP* bp = (CFxSystemBP*)m_systemBPs.head;
    for (; bp; bp = (CFxSystemBP*)bp->next)
        if (key == bp->m_nameKey)
            break;
    if (!bp) {
        char msg[0x80];
        sprintf(msg, "Cannot Find Fx System Blueprint - %s", name);
        bp = 0;
    }
    return Func_4b0b50(bp, local, parent, ignoreBounds);
}

#include <stdio.h>
#include "FxQuality.h"
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include "Fx.h"
#include "RwGlobals.h"
// units.txt row 0x4b02b2-0x4b1330: the effects list helpers and the effects manager (include/Fx.h).
// Placeholder names (Func_<addr>, CUnk_<row>, field_<off>) wherever no evidence names them.

class CUnk_4b02b2 { // placeholder: list helpers not typed yet (row 0x4b02b2)
public:
    __declspec(noinline) int Func_4b03d0();
    __declspec(noinline) void Func_4b03c0();
    int Func_4b0510(CUnk_4b02b2* p0);
    int field_0; // +0x0
    int field_4; // +0x4
    int field_8; // +0x8
};

class CUnk_4b02b2_t4706a0 { // placeholder: layout of CUnk_46f3a0 (copy of 0x4706a0)
public:
    void Func_4b1580(); // 0x4b1580
    CUnk_4b02b2_t4706a0* Func_4b05a0();
    float field_0; // +0x0
    float field_4; // +0x4
    float field_8; // +0x8
    float field_c; // +0xc
    char field_10; // +0x10
    char pad_11[0xf];
    float field_20; // +0x20
    char pad_24[0xd];
    char field_31; // +0x31
    char pad_32[0x12];
    int field_44; // +0x44
};

// 0x4b02c0 target: ??0CFxListItem@@QAE@XZ
__declspec(noinline) CFxListItem::CFxListItem() {
    prev = 0;
    next = 0;
}

// emits the vector deleting dtor of CFxParticle (nothing calls it; the original's `delete[] m_particles` was dropped).
// Not matching: the original's scalar path calls ~CFxListItem (0x4b02d0), ours drops the empty base dtor call.
void Emit_CFxParticle_vdtor(CFxParticle* p) { delete[] p; }

// 0x4b0fc0 target: ??_ECFxParticle@@QAEPAXI@Z

// 0x4b02d0
CFxListItem::~CFxListItem() {}

// 0x4b02e0
CList_4b0300::CList_4b0300() {
    head = 0;
    tail = 0;
    count = 0;
}

// 0x4b02f0
CList_4b0300::~CList_4b0300() {}

// 0x4b0300 target: ?AddToFront@CList_4b0300@@QAEXPAUCListNode_4b0300@@@Z
__declspec(noinline) void CList_4b0300::AddToFront(CListNode_4b0300* node) {
    CListNode_4b0300* old = head;
    head = node;
    node->prev = 0;
    node->next = old;
    if (old)
        old->prev = node;
    else
        tail = node;
    count++;
}

// 0x4b0340 target: ?Remove@CList_4b0300@@QAEXPAUCListNode_4b0300@@@Z
__declspec(noinline) void CList_4b0300::Remove(CListNode_4b0300* node) {
    CListNode_4b0300* next = node->next;
    CListNode_4b0300* prev = node->prev;
    if (next)
        next->prev = prev;
    else
        tail = prev;
    if (prev)
        prev->next = next;
    else
        head = node->next;
    count--;
}

// The original particle allocator calls this out of line.
// 0x4b0380 target: ?RemoveHead@CList_4b0300@@QAEPAUCListNode_4b0300@@XZ
__declspec(noinline) CListNode_4b0300* CList_4b0300::RemoveHead() {
    CListNode_4b0300* item = head;
    if (!item)
        return 0;
    if (item == tail) {
        --count;
        tail = 0;
        head = 0;
    } else {
        head = item->next;
        if (head)
            head->prev = 0;
        --count;
    }
    return item;
}

// 0x4b03c0
void CUnk_4b02b2::Func_4b03c0() {
    field_0 = 0;
    field_4 = 0;
    field_8 = 0;
}

// 0x4b03d0
int CUnk_4b02b2::Func_4b03d0() { return field_8; }

// 0x4b0510
int CUnk_4b02b2::Func_4b0510(CUnk_4b02b2* p0) { return p0->field_0; }

// 0x4b0520 target: ?GetAt@CList_4b0300@@QAEPAUCListNode_4b0300@@_NH@Z
__declspec(noinline) CListNode_4b0300* CList_4b0300::GetAt(bool fromHead, int i) {
    if (fromHead) {
        CListNode_4b0300* n = head;
        for (int k = 0; k < i; k++) {
            if (!n)
                return 0;
            n = n->next;
        }
        return n;
    }
    CListNode_4b0300* n = tail;
    for (int k = 0; k < i; k++) {
        if (!n)
            return 0;
        n = n->prev;
    }
    return n;
}

// 0x4b05a0
CUnk_4b02b2_t4706a0* CUnk_4b02b2_t4706a0::Func_4b05a0() {
    Func_4b1580();
    return this;
}

// 0x4b0640
CFxFrustum* CFxManager::GetFrustumInfo() { return &m_frustum; }

// the frustum's bounding sphere (around the far plane, from the view window) and its 4 side planes
// 0x4b0650
void CFxManager::CalcFrustumInfo(RwCamera_fx* camera) {
    char* cam = (char*)camera;
    float vx = camera->viewWindow[1];
    char* frame = (*(char**)&camera->parent);
    float vy = camera->viewWindow[0];
    float a = sqrt(vy * vy + vx * vx);
    float t = atan2(a, 1.0f) * 57.295826f;
    float h = sqrt(a * a + 1.0f) * camera->farPlane;
    float r = sin(t * 0.017453279f) * (h / sin((180.0f - (t + t)) * 0.017453279f));
    CVector* at = (CVector*)(frame + 0x30);
    CVector* pos = (CVector*)(frame + 0x40);
    m_frustum.m_sphere.m_centre.x = at->x * r + pos->x;
    m_frustum.m_sphere.m_centre.y = at->y * r + pos->y;
    m_frustum.m_sphere.m_centre.z = at->z * r + pos->z;
    m_frustum.m_sphere.m_radius = r;
    for (int i = 0; i < 4; i++) {
        float* p = (float*)(cam + 0xbc + i * 0x14); // RwFrustumPlane: normal, distance, closest x/y/z
        m_frustum.m_planes[i].m_normal.x = p[0];
        m_frustum.m_planes[i].m_normal.y = p[1];
        m_frustum.m_planes[i].m_normal.z = p[2];
        m_frustum.m_planes[i].m_dist = p[3];
    }
}

extern RwGlobals* gRwEngineInstance; // 0xd23664: RenderWare engine instance (+0x20 render state set)
typedef int (*RwRenderStateSet_4b0)(int state, int value);
#define RS_4b0(s, v) ((RwRenderStateSet_4b0) * (void**)(((char*)gRwEngineInstance) + 0x20))(s, v)
extern float g_943ff0; // 0x943ff0 (0..1, darkens the effects)
// 0x4b0810
void CFxManager::Render(RwCamera_fx* cam, bool b) {
    float brightness = 1.0f - g_943ff0;
    field_b8 = 0;
    brightness = brightness * 0.6f + 0.4f;
    RS_4b0(0x14, 1);
    RS_4b0(6, 1);
    RS_4b0(8, 0);
    RS_4b0(0x1e, 0);
    for (CFxSystemBP* bp = (CFxSystemBP*)m_systemBPs.head; bp; bp = (CFxSystemBP*)bp->next)
        bp->Render(cam, brightness, b);
    RS_4b0(8, 1);
    RS_4b0(6, 1);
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
void CFxManager::ReturnParticle(CFxParticle* p) { m_freeParticles.AddToFront((CListNode_4b0300*)p); }

// 0x4b0960
CFxParticle* CFxManager::GetParticle(bool none) {
    if (none)
        return 0;
    return (CFxParticle*)m_freeParticles.RemoveHead();
}

// 0x4b0980
void CFxManager::SetWindData(void* dir, void* strength) {
    m_windDir = dir;
    m_windStrength = strength;
}

// 0x4b09a0
void CFxManager::FreeUpParticle() {
    CFxSystem* sys;
    do {
        int n = ((CUnk_4b02b2*)&m_systems)->Func_4b03d0();
        sys = (CFxSystem*)m_systems.GetAt(true, rand() % n);
    } while (sys->field_62_b5 || !sys->m_bp->FreePrtFromPrims(sys));
}

// 0x4b09e0
RwMatrix_fx* CFxManager::FxRwMatrixCreate() { return m_matrices[m_numMatrices++]; }

// 0x4b0a00
void CFxManager::FxRwMatrixDestroy(RwMatrix_fx* m) { m_numMatrices--; }

void RwMatrixMultiply(RwMatrix_fx* dst, RwMatrix_fx* a, RwMatrix_fx* b);     // 0x8260d0
void RwV3dTransformPoints(CVector* out, CVector* in, int n, RwMatrix_fx* m); // 0x8225a0
void RwMatrixUpdate_8260c0(RwMatrix_fx* m);                                  // 0x8260c0
RwMatrix_fx* RwMatrixCreate();                                               // 0x827290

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

extern CFxQuality gFx; // 0xb125e0
// 0x4b0c50
CFxSystem* CFxManager::CreateFxSystem(CFxSystemBP* bp, CVector* pos, RwMatrix_fx* parent, bool ignoreBounds) {
    if (!bp)
        return 0;
    float* m = *FxRwMatrixCreate();
    m[10] = 1.0f;
    m[5] = 1.0f;
    *(unsigned*)&m[3] |= 0x20003;
    m[0] = 1.0f;
    m[4] = 0.0f;
    m[2] = 0.0f;
    m[1] = 0.0f;
    m[9] = 0.0f;
    m[8] = 0.0f;
    m[6] = 0.0f;
    m[14] = 0.0f;
    m[13] = 0.0f;
    m[12] = 0.0f;
    m[12] = pos->x;
    m[13] = pos->y;
    m[14] = pos->z;
    RwMatrixUpdate_8260c0((RwMatrix_fx*)m);
    if (!ShouldCreate(bp, (RwMatrix_fx*)m, parent, ignoreBounds)) {
        m_numMatrices--;
        return 0;
    }
    CFxSystem* sys = new CFxSystem;
    sys->Init(bp, (RwMatrix_fx*)m, parent);
    m_systems.AddToFront((CListNode_4b0300*)sys);
    if (gFx.GetFxQuality() == 0)
        sys->SetRateMult(0.5f);
    else if (gFx.GetFxQuality() == 1)
        sys->SetRateMult(0.75f);
    else if (gFx.GetFxQuality() >= 2)
        sys->SetRateMult(1.0f);
    m_numMatrices--;
    return sys;
}

extern CList_4b0300 gFxFreeParticles_b1266c; // 0xb1266c = gFxManager.m_freeParticles
// the system's particles go back to the free list; each prim blueprint keeps its live particles at +0x20
// 0x4b0db0
void CFxManager::DestroyFxSystem(CFxSystem* sys) {
    for (int i = 0; i < sys->m_bp->m_numPrims; i++) {
        CFxParticle* p = (CFxParticle*)sys->m_bp->m_prims[i]->m_particles.head;
        while (p) {
            CFxParticle* next = (CFxParticle*)p->next;
            if (p->m_system == sys) {
                ((CList_4b0300*)((char*)sys->m_bp->m_prims[i] + 0x20))->Remove((CListNode_4b0300*)p);
                gFxFreeParticles_b1266c.AddToFront((CListNode_4b0300*)p);
            }
            p = next;
        }
    }
    m_systems.Remove((CListNode_4b0300*)sys);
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
        m_freeParticles.AddToFront((CListNode_4b0300*)&m_particles[i]);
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
    Func_4b0e40();
    ((CUnk_4b02b2*)&m_systemBPs)->Func_4b03c0();
    m_pool.Reset();
    ((CUnk_4b02b2*)&m_freeParticles)->Func_4b03c0();
    m_particles = new CFxParticle[1000];
    int i = 0;
    do {
        m_freeParticles.AddToFront((CListNode_4b0300*)((char*)m_particles + i));
        i += 0x3c;
    } while (i < 0xea60);
}

// 0x4b1200
CFxSystem* CFxManager::CreateFxSystemByName(const char* name, CVector* pos, RwMatrix_fx* parent, bool ignoreBounds) {
    return CreateFxSystem(FindFxSystemBP(name), pos, parent, ignoreBounds);
}

// 0x4b1260
CFxMemoryPool::CFxMemoryPool() {}

// 0x4b1270
void Func_4b1270() {}

void* RwMalloc(int size, int hint);               // 0x778660
void* RwRealloc_fx1(void* p, int size, int hint); // 0x778690
// 0x4b1280 target: ?Init@CFxMemoryPool@@QAE_NXZ
__declspec(noinline) bool CFxMemoryPool::Init() {
    m_size = 0x100000;
    m_used = 0;
    m_data = (char*)RwMalloc(0x100000, 0);
    if (!m_data)
        return false;
    memset(m_data, 0, m_size);
    return true;
}

// 0x4b12d0 target: ?Reset@CFxMemoryPool@@QAEXXZ
__declspec(noinline) void CFxMemoryPool::Reset() { m_used = 0; }

// 0x4b12e0
void* CFxMemoryPool::GetMem(int size, int align) {
    int rem = (unsigned)m_used % (unsigned)align;
    if (rem > 0)
        m_used = m_used - rem + align;
    int at = m_used;
    m_used = at + size;
    return m_data + at;
}

// 0x4b1310
void CFxMemoryPool::Optimise() {
    m_data = (char*)RwRealloc_fx1(m_data, m_used, 0);
    m_size = m_used;
}

// Field offsets follow the original object layout.
class CBulkView_4b02b2 {
public:
    void Func_4b0480(int* param_2, int* param_3);
};

// 0x4b0480
void CBulkView_4b02b2::Func_4b0480(int* param_2, int* param_3) {
    int* param_1 = (int*)this;
    int iVar1;
    int* piVar2;

    piVar2 = (int*)*param_1;
    if (piVar2 != (int*)0x0) {
        while (param_3 != piVar2) {
            piVar2 = (int*)piVar2[1];
            if (piVar2 == (int*)0x0) {
                param_1[2] = param_1[2] + 1;
                return;
            }
        }
        if (piVar2 != (int*)0x0) {
            iVar1 = *piVar2;
            *piVar2 = (intptr_t)param_2;
            *param_2 = iVar1;
            param_2[1] = (intptr_t)piVar2;
            if (iVar1 != 0) {
                *(int**)(iVar1 + 4) = param_2;
                param_1[2] = param_1[2] + 1;
                return;
            }
            *param_1 = (intptr_t)param_2;
        }
    }
    param_1[2] = param_1[2] + 1;
    return;
}

class CTypedBulkCall_4b02c0 {
public:
    void Call(); // 0x4b02c0
};

// Field offsets follow the original object layout.
class CTypedBulkView_4b02b2 {
public:
    unsigned int Func_4b0620();
};

// 0x4b0620
unsigned int CTypedBulkView_4b02b2::Func_4b0620() {
    unsigned int param_1 = (uintptr_t)this;
    ((CTypedBulkCall_4b02c0*)((unsigned int*)param_1))->Call();
    return param_1;
}

// Field offsets follow the original object layout.
class CMoreBulkView_4b02b2 {
public:
    void Func_4b03e0(int* param_2);
};

// 0x4b03e0
void CMoreBulkView_4b02b2::Func_4b03e0(int* param_2) {
    unsigned int* param_1 = (unsigned int*)this;
    unsigned int uVar1;

    uVar1 = param_1[1];
    param_1[1] = (uintptr_t)param_2;
    *param_2 = uVar1;
    param_2[1] = 0;
    if (uVar1 != 0) {
        *(int**)(uVar1 + 4) = param_2;
        param_1[2] = param_1[2] + 1;
        return;
    }
    *param_1 = (uintptr_t)param_2;
    param_1[2] = param_1[2] + 1;
    return;
}

class CLayoutBulkCall_4b03c0 {
public:
    void Call(); // 0x4b03c0
};
class CLayoutBulkCall_4b0e40 {
public:
    void Call(); // 0x4b0e40
};
class CLayoutBulkCall_4b12c0 {
public:
    void Call(); // 0x4b12c0
};
unsigned int LayoutBulkCall_827260(unsigned int); // 0x827260
void LayoutBulkCall_766310(int);                  // 0x766310

// Field offsets follow the original object layout.
class CLayoutBulkView_4b02b2 {
public:
    void Func_4b1020();
};

// 0x4b1020
void CLayoutBulkView_4b02b2::Func_4b1020() {
    void* param_1 = (void*)this;
    int iVar1;
    unsigned int* puVar2;

    ((CLayoutBulkCall_4b0e40*)((intptr_t)param_1))->Call();
    ((CLayoutBulkCall_4b03c0*)(param_1))->Call();
    *(unsigned int*)((intptr_t)param_1 + 0x18) = 0;
    ((CLayoutBulkCall_4b03c0*)((void*)((intptr_t)param_1 + 0x1c)))->Call();
    LayoutBulkCall_766310((int)(*(int*)((intptr_t)param_1 + 0x28)));
    puVar2 = (unsigned int*)((intptr_t)param_1 + 0x8c);
    iVar1 = 8;
    do {
        LayoutBulkCall_827260((unsigned int)(*puVar2));
        puVar2 = puVar2 + 1;
        iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
    ((CLayoutBulkCall_4b12c0*)((int*)((intptr_t)param_1 + 0xac)))->Call();
    return;
}

class CBranchBulkCall_4b1880 {
public:
    void Call(); // 0x4b1880
};
extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);

// Field offsets follow the original object layout.
class CBranchBulkView_4b02b2 {
public:
    unsigned int Func_4b08d0(unsigned char param_2);
    void Func_4b12c0();
};

// 0x4b08d0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
unsigned int CBranchBulkView_4b02b2::Func_4b08d0(unsigned char param_2) {
    unsigned int param_1 = (uintptr_t)this;
    ((CBranchBulkCall_4b1880*)((void*)param_1))->Call();
    if ((param_2 & 1) != 0) {
        (gta_missing_at(0x4b08e2, "unwritten call in bulk reconstruction"));
    }
    return param_1;
}

// 0x4b12c0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CBranchBulkView_4b02b2::Func_4b12c0() {
    int* param_1 = (int*)this;
    if ((void*)*param_1 != (void*)0x0) {
        (gta_missing_at(0x4b12c7, "unwritten call in bulk reconstruction"));
    }
    return;
}

// Field offsets follow the original object layout.
class CCastBulkView_4b02b2 {
public:
    void Func_4b0420(int* param_2, int param_3);
};

// 0x4b0420
void CCastBulkView_4b02b2::Func_4b0420(int* param_2, int param_3) {
    int* param_1 = (int*)this;
    unsigned int* puVar1;
    int iVar2;

    iVar2 = *param_1;
    if (iVar2 != 0) {
        while (param_3 != iVar2) {
            iVar2 = *(int*)(iVar2 + 4);
            if (iVar2 == 0) {
                param_1[2] = param_1[2] + 1;
                return;
            }
        }
        if (iVar2 != 0) {
            puVar1 = *(unsigned int**)(iVar2 + 4);
            *(int**)(iVar2 + 4) = param_2;
            *param_2 = iVar2;
            param_2[1] = (intptr_t)puVar1;
            if (puVar1 != (unsigned int*)0x0) {
                *puVar1 = reinterpret_cast<uintptr_t>(param_2);
                param_1[2] = param_1[2] + 1;
                return;
            }
            param_1[1] = (intptr_t)param_2;
        }
    }
    param_1[2] = param_1[2] + 1;
    return;
}

// 0x4b0a10
// (the frustum's own ctor is the 0x4b1580 call; the pool's ctor 0x4b1260 is implicit)
CFxManager::CFxManager() {
    ((CUnk_4b02b2_t4706a0*)&m_frustum)->Func_4b1580();
    m_particles = 0;
}

// 0x4b05b0
// shortcut: the m_pool dtor call (0x4b1270) is missing, CFxMemoryPool has no dtor declared yet
CFxManager::~CFxManager() {}

extern CFxQuality gFxQuality_b125e0; // 0xb125e0 (the effects quality object, GetFxQuality 0x4a4ff0)

#pragma auto_inline(off) // the original calls it, ours inlined it
// 0x4b0b50
CFxSystem* CFxManager::Func_4b0b50(CFxSystemBP* bp, RwMatrix_fx* local, RwMatrix_fx* parent, bool ignoreBounds) {
    if (bp == 0)
        return 0;
    if (!ShouldCreate(bp, local, parent, ignoreBounds))
        return 0;
    CFxSystem* sys = new CFxSystem();
    sys->Init(bp, local, parent);
    m_systems.AddToFront((CListNode_4b0300*)sys);
    if (gFxQuality_b125e0.GetFxQuality() == 0)
        sys->SetRateMult(0.5f);
    else if (gFxQuality_b125e0.GetFxQuality() == 1)
        sys->SetRateMult(0.75f);
    else if (gFxQuality_b125e0.GetFxQuality() >= 2)
        sys->SetRateMult(1.0f);
    return sys;
}
#pragma auto_inline(on)

// 0x4b0e40
// the systems' particles of each prim that belong to a dying system go back to the free list
void CLayoutBulkCall_4b0e40::Call() {
    CList_4b0300* systems = (CList_4b0300*)((char*)this + 0xc);
    CFxSystem* sys = (CFxSystem*)systems->head;
    while (sys) {
        CFxSystem* next = (CFxSystem*)sys->next;
        for (int i = 0; i < sys->m_bp->m_numPrims; i++) {
            CFxParticle* p = (CFxParticle*)sys->m_bp->m_prims[i]->m_particles.head;
            while (p) {
                CFxParticle* pnext = (CFxParticle*)p->next;
                if (p->m_system == sys) {
                    sys->m_bp->m_prims[i]->m_particles.Remove((CListNode_4b0300*)p);
                    gFxFreeParticles_b1266c.AddToFront((CListNode_4b0300*)p);
                }
                p = pnext;
            }
        }
        systems->Remove((CListNode_4b0300*)sys);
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

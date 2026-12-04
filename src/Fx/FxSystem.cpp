#include <string.h>
#include "FxQuality.h"
#include <stdlib.h>
#include <new>
#include "Fx.h"
void Func_778680(int);                                                   // 0x778680
void RwMatrixMultiply(RwMatrix_fx* dst, RwMatrix_fx* a, RwMatrix_fx* b); // 0x8260d0
// Unit around 0x4b1fc0..0x4b2380. Class unknown yet; flag byte at +0x62.
int GetAnimHierarchyFromSkinClump(int);  // 0x761890
int RpHAnimIDGetIndex(int, int);         // 0x7f99a0
int RpHAnimHierarchyGetMatrixArray(int); // 0x7f9920
int Func_778660(int, int);               // 0x778660
class CFxManager;
extern CFxManager g_b126fc;      // 0xb126fc
int RwMatrixUpdate_8260c0(int*); // 0x8260c0
struct CThing {
    char pad[0x62];
    unsigned char bit0 : 1, bit1 : 1, bit2 : 1, bit3 : 1,
        bit4 : 1, bit5 : 1, bit6 : 1, bit7 : 1;
    void SetBit1(bool v);
    void SetBit5(bool v);
};

class CUnk_4b155f { // placeholder: class unknown (row 0x4b155f)
public:
    int Func_4b1fb0();
    void Func_4b1560(char a0);
    void Func_4b1dc0(CUnk_4b155f* p0);
    CUnk_4b155f* Func_4b1580();
    void Func_4b2360(char a0);
    int field_0;  // +0x0
    int field_4;  // +0x4
    int field_8;  // +0x8
    char field_c; // +0xc
    char pad_d[0x3];
    int field_10; // +0x10
    char pad_14[0x3c];
    char field_50; // +0x50
    char pad_51[0x11];
    unsigned char : 2;
    unsigned char field_62_b2 : 1; // +0x62
    unsigned char : 5;
    char pad_63[0x5];
    int field_68; // +0x68
    int field_6c; // +0x6c
    int field_70; // +0x70
};

class CUnk_4b155f_2 { // placeholder: class unknown (row 0x4b155f)
public:
    int Func_4b1ca0(CUnk_4b155f_2* p0);
    int Func_4b1cd0(CUnk_4b155f_2* p0);
    float Func_4b1640(CUnk_4b155f_2* p0);
    float field_0; // +0x0
    float field_4; // +0x4
    float field_8; // +0x8
    float field_c; // +0xc
    int field_10;  // +0x10
    char pad_14[0x2c];
    float field_40; // +0x40
    float field_44; // +0x44
    float field_48; // +0x48
};

class CUnk_4b155f_3 { // placeholder: class unknown (row 0x4b155f)
public:
    void Func_4b1a50(CUnk_4b155f_3* p0, int a1);
    char pad_0[0xc];
    int field_c; // +0xc
    char pad_10[0x8];
    int field_18; // +0x18
};

// 0x4b1560
void CUnk_4b155f::Func_4b1560(char a0) { field_c = a0; }

// 0x4b1580
CUnk_4b155f* CUnk_4b155f::Func_4b1580() {
    field_10 = 0;
    return this;
}

// 0x4b1590
int Func_4b1590(int a0, int a1) {
    if (!a1) {
        return g_b126fc.Func_4b12e0(a0, 4);
    }
    return Func_778660(a0, 0);
}

// 0x4b15c0
void Func_4b15c0(int a0) { Func_778680(a0); }

// 0x4b15d0
bool CFxSphere::IsCollision(CFxSphere* s) {
    float dx = s->m_centre.x - m_centre.x;
    float dy = s->m_centre.y - m_centre.y;
    float dz = s->m_centre.z - m_centre.z;
    float r = s->m_radius + m_radius;
    float d2 = dy * dy + dx * dx + dz * dz;
    if (r * r > d2)
        return true;
    return false;
}

// 0x4b1640
float CUnk_4b155f_2::Func_4b1640(CUnk_4b155f_2* p0) {
    return p0->field_4 * field_4 + p0->field_0 * field_0 + p0->field_8 * field_8 - p0->field_c;
}

// the bounding sphere first, then the planes starting at the one that rejected this sphere last
// 0x4b1670
int CFxFrustum::IsCollision(CFxSphere* s) {
    if (!m_sphere.IsCollision(s))
        return 0;
    int p = s->m_plane;
    for (int i = 0; i < 4; i++, p++) {
        int idx = p & 3;
        CFxPlane* pl = &m_planes[idx];
        float d = pl->m_normal.y * s->m_centre.y + pl->m_normal.x * s->m_centre.x + pl->m_normal.z * s->m_centre.z - pl->m_dist;
        if (d > s->m_radius) {
            s->m_plane = idx;
            return 0;
        }
    }
    return 1;
}

// 0x4b16f0
CFxSystemBP::CFxSystemBP() { m_sphere = 0; }

// 0x4b1720
int Func_4b1720(int a0) { return g_b126fc.Func_4b12e0(a0, 4); }

// 0x4b1750
int CFxSystemBP::Update(float dt) {
    for (int i = 0; i < m_numPrims; i++)
        m_prims[i]->Update(dt);
    return 0;
}

// 0x4b1790
void CFxSystemBP::Render(RwCamera_fx* cam, float brightness, bool b) {
    for (int i = 0; i < m_numPrims; i++)
        m_prims[i]->Render(cam, 0, brightness, b);
}

// 0x4b17d0
bool CFxSystemBP::FreePrtFromPrims(CFxSystem* sys) {
    for (int i = 0; i < m_numPrims; i++)
        if (m_prims[i]->FreeAParticle(sys))
            return true;
    return false;
}

// 0x4b1820
void CFxSystemBP::SetBoundingSphere(CVector* centre, float radius) {
    if (!m_sphere && 0.0f < radius) {
        CFxSphere* s = (CFxSphere*)gFxManager.m_pool.GetMem(0x14, 4);
        if (s)
            s->m_plane = 0;
        else
            s = 0;
        m_sphere = s;
        s->m_centre = *centre;
        m_sphere->m_radius = radius;
    }
}

void RwFree_fx1(void* p);            // 0x778680
int RwMatrixDestroy(RwMatrix_fx* m); // 0x827260
// 0x4b1880
CFxSystem::~CFxSystem() {
    m_bp = 0;
    if (m_sphere)
        RwFree_fx1(m_sphere);
    if (m_ownsParent)
        RwMatrixDestroy(m_parent);
    // the sound entity's inline dtor (base CAEAudioEntity): its sound member
    ((CFxSound_4fb*)m_audio.m_sound)->~CFxSound_4fb();
}

// starts (again) with a random loop interval between the blueprint's min and max
// 0x4b1910
void CFxSystem::Play() {
    if (m_playStatus != 2) {
        m_time = 0.0f;
        for (int i = 0; i < m_bp->m_numPrims; i++)
            m_prims[i]->Reset();
    }
    CFxSystemBP* bp = m_bp;
    m_playStatus = 0;
    m_killStatus = 0;
    m_loopInterval = ((rand() % 10000) * 0.0001f + 0.0f) * (bp->field_14 - bp->field_10) + bp->field_10;
    field_62_b3 = 0;
    field_62_b4 = 0;
}

// 0x4b19b0
void CFxSystem::Stop() {
    m_time = 0.0f;
    m_playStatus = 1;
    for (int i = 0; i < m_bp->m_numPrims; i++)
        m_prims[i]->Reset();
}

// 0x4b19f0
void CFxSystem::PlayAndKill() {
    Play();
    if (!m_bp->field_1a)
        m_killStatus = 1;
}

// 0x4b1a10
void CFxSystem::Kill() {
    m_time = 0.0f;
    m_playStatus = 1;
    for (int i = 0; i < m_bp->m_numPrims; i++)
        m_prims[i]->Reset();
    m_killStatus = 2;
}

// 0x4b1a50
void CUnk_4b155f_3::Func_4b1a50(CUnk_4b155f_3* p0, int a1) {
    int r0 = GetAnimHierarchyFromSkinClump(p0->field_18);
    int r1 = RpHAnimIDGetIndex(r0, a1);
    field_c = RpHAnimHierarchyGetMatrixArray(r0) + (r1 << 6);
}

extern CFxQuality gFx; // 0xb125e0
// one particle in every enabled prim; at low quality only every other (or every fourth) one
// 0x4b1a90
void CFxSystem::AddParticle(CVector* pos, CVector* vel, float time, CFxPrtMult* mult, float rotation, float brightness, float maxBrightness, bool local) {
    float r = (rand() & 0xffff) * (1.0 / 32768.0);
    int pct = (int)(r * 100.0);
    if (gFx.GetFxQuality() == 0 && pct < 50)
        return;
    if (gFx.GetFxQuality() == 1 && pct < 25)
        return;
    float b = 1.0f;
    if (maxBrightness > brightness)
        b = brightness + (1.0f - maxBrightness);
    for (int i = 0; i < m_bp->m_numPrims; i++)
        if (m_prims[i]->m_enabled)
            m_prims[i]->AddParticle(pos, vel, time, mult, rotation, b, local);
}

// the same culling as AddParticle, then every prim (no enabled check) gets the matrix version
// 0x4b1b70
void CFxSystem::AddParticleMat(RwMatrix_fx* m, CVector* vel, float time, CFxPrtMult* mult, float rotation, float brightness, float maxBrightness, bool local) {
    float r = (rand() & 0xffff) * (1.0 / 32768.0);
    int pct = (int)(r * 100.0);
    if (gFx.GetFxQuality() == 0 && pct < 50)
        return;
    if (gFx.GetFxQuality() == 1 && pct < 25)
        return;
    float b = 1.0f;
    if (brightness < maxBrightness)
        b = brightness + (1.0f - maxBrightness);
    for (int i = 0; i < m_bp->m_numPrims; i++)
        m_prims[i]->AddParticleMat(m, vel, time, mult, rotation, b, local);
}

// 0x4b1ca0
int CUnk_4b155f_2::Func_4b1ca0(CUnk_4b155f_2* p0) {
    field_40 = p0->field_0;
    field_44 = p0->field_4;
    field_48 = p0->field_8;
    return RwMatrixUpdate_8260c0(&field_10);
}

// 0x4b1cd0
int CUnk_4b155f_2::Func_4b1cd0(CUnk_4b155f_2* p0) {
    field_40 = p0->field_0 + field_40;
    field_44 = p0->field_4 + field_44;
    field_48 = p0->field_8 + field_48;
    return RwMatrixUpdate_8260c0(&field_10);
}

// 0x4b1d00
void CFxSystem::SetConstTime(unsigned char on, float time) {
    field_52 = on;
    field_5c = (short)(time * 256.0);
}

// 0x4b1d40
void CFxSystem::SetRateMult(float m) { m_rateMult = (short)(m * 1000.0f); }

// 0x4b1dc0
void CUnk_4b155f::Func_4b1dc0(CUnk_4b155f* p0) {
    field_68 = p0->field_0;
    field_6c = p0->field_4;
    field_70 = p0->field_8;
}

void* RwMalloc_fx1d(int size, int hint); // 0x778660
// 0x4b1de0
bool CFxSystem::Init(CFxSystemBP* bp, RwMatrix_fx* local, RwMatrix_fx* parent) {
    m_bp = bp;
    memcpy(&m_local, local, sizeof(RwMatrix_fx));
    m_time = 0.0f;
    m_velocity.x = 0.0f;
    m_velocity.y = 0.0f;
    m_velocity.z = 0.0f;
    m_parent = parent;
    m_ownsParent = 0;
    field_62_b1 = 0;
    field_62_b2 = 1;
    m_playStatus = 1;
    m_killStatus = 0;
    field_52 = 0;
    field_5c = 0;
    m_rateMult = 1000;
    m_timeMult = 1000;
    m_sphere = 0;
    if (bp->m_sphere) {
        CFxSphere* s = (CFxSphere*)RwMalloc_fx1d(0x14, 0);
        if (s)
            s->m_plane = 0;
        else
            s = 0;
        m_sphere = s;
        *s = *bp->m_sphere;
    }
    m_prims = new FxPrim_c*[bp->m_numPrims];
    for (int i = 0; i < bp->m_numPrims; i++) {
        m_prims[i] = bp->m_prims[i]->CreateInstance();
        m_prims[i]->Init(bp->m_prims[i], this);
    }
    m_audio.Initialise(this);
    return true;
}

// 0x4b1ef0
void CFxSystem::Exit() {
    for (int i = 0; i < m_bp->m_numPrims; i++)
        if (m_prims[i])
            delete m_prims[i];
    delete[] m_prims;
    m_audio.Terminate();
}

// 0x4b1f70
void CFxSystem::GetCompositeMatrix(RwMatrix_fx* out) {
    if (m_parent)
        RwMatrixMultiply(out, &m_local, m_parent);
    else
        memcpy(out, &m_local, sizeof(RwMatrix_fx));
}

// 0x4b1fb0
int CUnk_4b155f::Func_4b1fb0() { return field_50; }

// 0x4b1fc0
void CThing::SetBit1(bool v) { bit1 = v; }

void RwV3dTransformPoints(CVector* out, CVector* in, int n, RwMatrix_fx* m); // 0x8225a0
// 0x4b21b0
bool CFxSystem::GetBoundingSphereWld(CFxSphere* out) {
    if (!m_sphere)
        return false;
    RwMatrix_fx* m = gFxManager.FxRwMatrixCreate();
    if (m_parent)
        RwMatrixMultiply(m, &m_local, m_parent);
    else
        memcpy(m, &m_local, sizeof(RwMatrix_fx));
    RwV3dTransformPoints(&out->m_centre, &m_sphere->m_centre, 1, m);
    out->m_radius = m_sphere->m_radius;
    gFxManager.FxRwMatrixDestroy(m);
    return true;
}

// 0x4b2360
void CUnk_4b155f::Func_4b2360(char a0) { field_62_b2 = a0; }

// 0x4b2380
void CThing::SetBit5(bool v) { bit5 = v; }

unsigned HashKeyUpper(const char* s); // 0x54d090
// the audio event for the effects that make a sound, by blueprint name
// 0x4b23a0
void CFxSystem::DoFxAudio(CVector pos) {
    unsigned fire = HashKeyUpper("fire");
    unsigned fireMed = HashKeyUpper("fire_med");
    unsigned fireLarge = HashKeyUpper("fire_large");
    unsigned fireCar = HashKeyUpper("fire_car");
    unsigned fireBike = HashKeyUpper("fire_bike");
    unsigned flame = HashKeyUpper("Flame");
    unsigned molotov = HashKeyUpper("molotov_flame");
    unsigned hydrant = HashKeyUpper("water_hydrant");
    unsigned fountain = HashKeyUpper("water_fountain");
    unsigned fntTme = HashKeyUpper("water_fnt_tme");
    unsigned flare = HashKeyUpper("smoke_flare");
    unsigned teargas = HashKeyUpper("teargas");
    unsigned heliDust = HashKeyUpper("heli_dust");
    if (m_bp->m_nameKey == fire)
        m_audio.AddAudioEvent(0x82, &pos);
    if (m_bp->m_nameKey == fireMed)
        m_audio.AddAudioEvent(0x83, &pos);
    if (m_bp->m_nameKey == fireLarge)
        m_audio.AddAudioEvent(0x84, &pos);
    if (m_bp->m_nameKey == fireCar)
        m_audio.AddAudioEvent(0x85, &pos);
    if (m_bp->m_nameKey == fireBike)
        m_audio.AddAudioEvent(0x86, &pos);
    if (m_bp->m_nameKey == flame)
        m_audio.AddAudioEvent(0x87, &pos);
    if (m_bp->m_nameKey == molotov)
        m_audio.AddAudioEvent(0x88, &pos);
    if (m_bp->m_nameKey == hydrant)
        m_audio.AddAudioEvent(0x89, &pos);
    if (m_bp->m_nameKey == fountain)
        m_audio.AddAudioEvent(0x89, &pos);
    if (m_bp->m_nameKey == fntTme)
        m_audio.AddAudioEvent(0x89, &pos);
    if (m_bp->m_nameKey == flare)
        m_audio.AddAudioEvent(0x8a, &pos);
    if (m_bp->m_nameKey == teargas)
        m_audio.AddAudioEvent(0x8b, &pos);
    if (m_bp->m_nameKey == heliDust)
        m_audio.AddAudioEvent(0x8c, &pos);
}

// Field offsets follow the original object layout.
class CBulkView_4b155f {
public:
    void Func_4b1c70(unsigned int* param_2);
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0xc];
    unsigned int* field_c; // +0xc
    char pad_10[0x52];
    unsigned char field_62; // +0x62
};

// 0x4b1c70
void CBulkView_4b155f::Func_4b1c70(unsigned int* param_2) {
    int param_1 = (intptr_t)this;
    int iVar1;
    unsigned int* puVar2;

    if ((this->field_62 & 1) != 0) {
        puVar2 = this->field_c;
        for (iVar1 = 0x10; iVar1 != 0; iVar1 = iVar1 + -1) {
            *puVar2 = *param_2;
            param_2 = param_2 + 1;
            puVar2 = puVar2 + 1;
        }
        return;
    }
    this->field_c = param_2;
    return;
}

// 0x4b2060
void Func_4b2060(int param_1, int param_2, int* param_3) {
    float* pfVar1;

    if (param_2 == 0) {
        pfVar1 = (float*)*param_3;
        if (*(float*)(param_1 + 0x10) < *pfVar1) {
            *pfVar1 = *(float*)(param_1 + 0x10);
        }
        if (pfVar1[1] < *(float*)(param_1 + 0x10)) {
            pfVar1[1] = *(float*)(param_1 + 0x10);
        }
        if (*(float*)(param_1 + 0x14) < *(float*)(*param_3 + 8)) {
            *(unsigned int*)(*param_3 + 8) = *(unsigned int*)(param_1 + 0x14);
        }
        if (*(float*)(*param_3 + 0xc) < *(float*)(param_1 + 0x14)) {
            *(unsigned int*)(*param_3 + 0xc) = *(unsigned int*)(param_1 + 0x14);
        }
        if (*(float*)(param_1 + 0x18) < *(float*)(*param_3 + 0x10)) {
            *(unsigned int*)(*param_3 + 0x10) = *(unsigned int*)(param_1 + 0x18);
        }
        if (*(float*)(*param_3 + 0x14) < *(float*)(param_1 + 0x18)) {
            *(unsigned int*)(*param_3 + 0x14) = *(unsigned int*)(param_1 + 0x18);
        }
    }
    return;
}

class CTypedBulkCall_4b1560 {
public:
    void Call(unsigned char); // 0x4b1560
};

// Field offsets follow the original object layout.
class CTypedBulkView_4b155f {
public:
    void Func_4b1c50(int param_2, unsigned char param_3);
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x78];
    int field_78; // +0x78
};

// 0x4b1c50
void CTypedBulkView_4b155f::Func_4b1c50(int param_2, unsigned char param_3) {
    int param_1 = (intptr_t)this;
    ((CTypedBulkCall_4b1560*)(*(int*)(this->field_78 + param_2 * 4)))->Call((unsigned char)(param_3));
    return;
}

extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);

// Field offsets follow the original object layout.
class CBranchBulkView_4b155f {
public:
    bool Func_4b2230(unsigned int* param_2);
    void Func_4b2270(unsigned int* param_2);
    void Func_4b22f0();
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x8];
    int field_8; // +0x8
    char pad_c[0x68];
    void* field_74; // +0x74
};

// 0x4b2270
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CBranchBulkView_4b155f::Func_4b2270(unsigned int* param_2) {
    int param_1 = (intptr_t)this;
    unsigned int* puVar1;
    int iVar2;

    if (param_2 != (unsigned int*)0x0) {
        if (((intptr_t)this->field_74) == 0) {
            iVar2 = (gta_missing_at(0x4b2288, "unwritten call in bulk reconstruction"), (int)0);
            if (iVar2 == 0) {
                iVar2 = 0;
            } else {
                *(unsigned int*)(iVar2 + 0x10) = 0;
            }
            this->field_74 = (void*)(intptr_t)(iVar2);
        }
        puVar1 = (((unsigned int*)this->field_74));
        *puVar1 = *param_2;
        puVar1[1] = param_2[1];
        puVar1[2] = param_2[2];
        puVar1[3] = param_2[3];
        puVar1[4] = param_2[4];
        return;
    }
    if ((this->field_74) != (void*)0x0) {
        (gta_missing_at(0x4b22cf, "unwritten call in bulk reconstruction"));
        this->field_74 = 0;
    }
    return;
}

// 0x4b22f0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CBranchBulkView_4b155f::Func_4b22f0() {
    int param_1 = (intptr_t)this;
    unsigned int* puVar1;
    unsigned int* puVar2;
    int iVar3;

    if (*(int*)(this->field_8 + 0x20) != 0) {
        if (((intptr_t)this->field_74) == 0) {
            iVar3 = (gta_missing_at(0x4b2306, "unwritten call in bulk reconstruction"), (int)0);
            if (iVar3 == 0) {
                iVar3 = 0;
            } else {
                *(unsigned int*)(iVar3 + 0x10) = 0;
            }
            this->field_74 = (void*)(intptr_t)(iVar3);
        }
        puVar1 = *(unsigned int**)(this->field_8 + 0x20);
        puVar2 = (((unsigned int*)this->field_74));
        *puVar2 = *puVar1;
        puVar2[1] = puVar1[1];
        puVar2[2] = puVar1[2];
        puVar2[3] = puVar1[3];
        puVar2[4] = puVar1[4];
        return;
    }
    if ((this->field_74) != (void*)0x0) {
        (gta_missing_at(0x4b234f, "unwritten call in bulk reconstruction"));
        this->field_74 = 0;
    }
    return;
}

#include "AEAudioEntity.h"
#include "AESound.h"

// 0x4b1570 target: ?Call@CThis_4b1570@@QAEXXZ
extern char g_vtbl_8a3170[]; // 0x8a3170 (CAEAudioEntity vtable)
struct CThis_4b1570 {
    void Call();
};
void CThis_4b1570::Call() {
    *(char**)this = g_vtbl_8a3170;
    ((CAESound*)((char*)this + 8))->~CAESound();
}

void* Func_827290(); // 0x827290

// 0x4b1d80
void CFxSystem::Func_4b1d80(float m) { m_timeMult = (short)(unsigned int)(m * 1000.0); } // unsigned target: inline fistp

// 0x4b1f40
void CFxSystem::Func_4b1f40() {
    void* old = m_parent;
    m_parent = (RwMatrix_fx*)Func_827290();
    memcpy(m_parent, old, 0x40);
    m_ownsParent = 1;
}

// walks the sectors of the object at +0x8 and calls cb for each entry owned by this (partial draft)
// 0x4b1fe0 target: ?Func_4b1fe0@CUnk_4b1fe0@@QAEHP6AXHHPAH@ZH@Z
class CUnk_4b1fe0 {
public:
    int Func_4b1fe0(void (*cb)(int, int, int*), int extra);
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x8];
    int field_8; // +0x8
};

int CUnk_4b1fe0::Func_4b1fe0(void (*cb)(int, int, int*), int extra) {
    int self = (intptr_t)this;
    int count = 0;
    int i = 0;
    if (*(signed char*)(this->field_8 + 0x1b) <= 0)
        return 0;
    do {
        for (int n = *(int*)(*(int*)(*(int*)(this->field_8 + 0x1c) + i * 4) + 0x20); n != 0; n = *(int*)(n + 4)) {
            int sector = *(int*)(*(int*)(this->field_8 + 0x1c) + i * 4);
            signed char flag = *(signed char*)(sector + 4);
            if (flag == 0 && self == *(int*)(n + 0x28)) {
                cb(n, flag, &extra);
                count++;
            }
        }
        i++;
    } while (i < *(signed char*)(this->field_8 + 0x1b));
    return count;
}

extern float g_8a4448; // 0x8a4448 999999.0
extern float g_8a32e0; // 0x8a32e0 -999999.0
// the box starts at the system's origin (when no entry matched) and grows over the entries
// 0x4b2100
void CFxSystem::GetBoundingBoxWld(float* out) {
    out[0] = out[2] = out[4] = g_8a4448;
    out[1] = out[3] = out[5] = g_8a32e0;
    if (((CUnk_4b1fe0*)this)->Func_4b1fe0(Func_4b2060, (intptr_t)out) == 0) {
        RwMatrix_fx* m = gFxManager.FxRwMatrixCreate();
        if (m_parent)
            RwMatrixMultiply(m, &m_local, m_parent);
        else
            memcpy(m, &m_local, sizeof(RwMatrix_fx));
        out[0] = out[1] = (*m)[12];
        out[2] = out[3] = (*m)[13];
        out[4] = out[5] = (*m)[14];
        gFxManager.FxRwMatrixDestroy(m);
    }
}

// copies the five dwords of the entry at +0x74 into the caller's buffer; false when there is none
// 0x4b2230
bool CBranchBulkView_4b155f::Func_4b2230(unsigned int* param_2) {
    unsigned int* puVar1 = (((unsigned int*)this->field_74));
    if (puVar1 == 0)
        return false;
    param_2[0] = puVar1[0];
    param_2[1] = puVar1[1];
    param_2[2] = puVar1[2];
    param_2[3] = puVar1[3];
    param_2[4] = puVar1[4];
    return true;
}

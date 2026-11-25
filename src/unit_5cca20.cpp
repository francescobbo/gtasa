// units.txt row 0x5cca20-0x5cd0de: CCutsceneObject (RTTI; layout include/Placeable.h).
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "Placeable.h"

void Func_5f18a0(int); // 0x5f18a0
void* GetAnimHierarchyFromClump_5cc(void* clump);  // 0x761960
char* Func_7f9920_5cca(void* hier);                // 0x7f9920 (the hierarchy's matrices)
float* RwFrameGetLTM_5cca(void* f);                // 0x8251a0
void InitClumpAnimData_5cca(void* clump);          // 0x4e0da0
unsigned HashKeyUpper_5cca(const char* s);         // 0x54d090
void RpClumpForAllAtomics_5cca(void* c, int (*cb)(int, int), int data); // 0x77e360
extern char* gModelInfos_5cca[];                   // 0xb12818
extern int gPluginAnim_5cca;                       // 0xbd6f4c
extern float gTimeStep_5cca;                       // 0xc0fd50

// 0x5cca20
CCutsceneObject::CCutsceneObject() {
    m_offset.x = m_offset.y = m_offset.z = 0.0f;
    m_moved.x = m_moved.y = m_moved.z = 0.0f;
    m_status = 2;
    m_flags = m_flags & ~1u | 0x10000400;
    m_objectType = 4;
    m_attachBone = 0;
    m_attachTo = 0;
    CObject::Vfunc4(0);
    m_flags &= ~0x08000000u;
    field_12c = 0.5f;
}

// atomic callback (0x5ccb00)
// 0x5ccae0
int Func_5ccae0(int a0) { Func_5f18a0(a0); return a0; }

extern char g_c510b4;              // 0xc510b4 (hashes made)
extern const char* gNames_943bdc[6]; // 0x943bdc
extern unsigned gHashes_c5109c[6]; // 0xc5109c
// for the 6 named models: 0x5f18a0 on every atomic of the clump
// 0x5ccb00
void Func_5ccb00(int model, void* clump) {
    if (!g_c510b4) {
        g_c510b4 = 1;
        for (int i = 0; i < 6; i++)
            gHashes_c5109c[i] = HashKeyUpper_5cca(gNames_943bdc[i]);
    }
    unsigned key = *(unsigned*)(gModelInfos_5cca[model] + 4);
    for (unsigned* h = gHashes_c5109c; h < gHashes_c5109c + 6; h++)
        if (key == *h) {
            RpClumpForAllAtomics_5cca(clump, (int (*)(int, int))Func_5ccae0, 0);
            return;
        }
}

// 0x5ccb80
void CCutsceneObject::SetModelIndex(int id) {
    CEntity::SetModelIndex(id);
    char* rw = (char*)m_rwObject;
    if (*rw == 2) {
        InitClumpAnimData_5cca(rw);
        *(float**)(*(char**)((char*)m_rwObject + gPluginAnim_5cca) + 0xc) = m_moveSpeed;
        **(unsigned char**)(*(char**)((char*)m_rwObject + gPluginAnim_5cca) + 0x10) |= 0x10;
        Func_5ccb00(id, m_rwObject);
    }
    gModelInfos_5cca[id][0xc] = (char)0xff;
}

// the attachment's matrix (a bone of m_attachTo, or the rw frame m_attachBone) into m_matrix
static void FollowAttachment_5cca(CCutsceneObject* o, bool updateBones) {
    CMatrix* m = o->m_matrix;
    if (o->m_attachTo) {
        if (updateBones) // only 0x5ccbf0 updates the target's bones first
            o->m_attachTo->UpdateRpHAnim();
        void* hier = GetAnimHierarchyFromClump_5cc(o->m_attachTo->m_rwObject);
        CMatrix t((float*)(Func_7f9920_5cca(hier) + o->m_attachBone * 0x40), false);
        m->Func_5b1e10(&t);
        t.Func_5b1130();
    } else {
        CMatrix t(RwFrameGetLTM_5cca((void*)o->m_attachBone), false);
        m->Func_5b1e10(&t);
        t.Func_5b1130();
    }
}

// 0x5ccbf0
void CCutsceneObject::Vfunc10() {
    if (m_attachBone && m_attachTo && !((m_flags >> 6) & 1)) {
        m_flags |= 0x40;
        return;
    }
    CPhysical::Vfunc10();
    if (m_attachBone) {
        FollowAttachment_5cca(this, true);
        if (m_attachTo)
            m_flags &= ~0x40u;
        return;
    }
    float f;
    if (0.01f <= gTimeStep_5cca)
        f = 1.0f / gTimeStep_5cca;
    else
        f = (float)100.0;
    m_moveSpeed[0] *= f;
    m_moveSpeed[1] *= f;
    m_moveSpeed[2] *= f;
    if (!(field_40 & 0x2000) && !(field_40 & 0x20)) {
        m_moved.x += gTimeStep_5cca * m_moveSpeed[0];
        m_moved.y += m_moveSpeed[1] * gTimeStep_5cca;
        m_moved.z += gTimeStep_5cca * m_moveSpeed[2];
        m_matrix->pos.x = m_offset.x + m_moved.x;
        m_matrix->pos.y = m_offset.y + m_moved.y;
        m_matrix->pos.z = m_offset.z + m_moved.z;
        return;
    }
    m_moveSpeed[2] = 0.0f;
    m_moveSpeed[1] = 0.0f;
    m_moveSpeed[0] = 0.0f;
}

void* GetFirstAtomic_5cca(void* clump);            // 0x761690
int Func_7fbd60_5cca(void* geometry);              // 0x7fbd60 (the atomic's skin)
struct CRenderer_5cca { void Func_7462e0(CEntity* e); }; // 0x7462e0
extern CRenderer_5cca gObj_cdb260_5cca;            // 0xcdb260
void Func_747290(CEntity* e, float a, float b, float c, float d, float e2, float f); // 0x747290
extern int gTimeCycleIdx_c0d064;                   // 0xc0d064
extern float gTc_c0d0a8[]; // 0xc0d0a8
extern float gTc_c0d068[]; // 0xc0d068
extern float gTc_c0d1a8[]; // 0xc0d1a8
extern float gTc_c0d168[]; // 0xc0d168
extern float gTc_c0d128[]; // 0xc0d128
extern float gTc_c0d0e8[]; // 0xc0d0e8
void Func_5fb660(void* clump);                     // 0x5fb660
bool Func_5807f0_5cca(CVector* pos, float zStop, void* colPoint, CEntity** hit, bool buildings, bool vehicles,
                      bool peds, bool objects, bool dummies, bool a9, int* a10); // 0x5807f0 (last arg: passed on as 0x4162c0's stored-triangle pointer)
float Func_5b5f80_5cca(unsigned char packed, float scale); // 0x5b5f80
// 0x5cce80
void CCutsceneObject::Vfunc17() {
    if (m_attachBone) {
        FollowAttachment_5cca(this, false);
        char* clump = (char*)m_rwObject;
        void* at;
        if (*clump == 2 && (at = GetFirstAtomic_5cca(clump)) != 0 && Func_7fbd60_5cca(*(void**)((char*)at + 0x18))) {
            char* a = (char*)GetFirstAtomic_5cca(clump);
            char* root = *(char**)(*(char**)(*(char**)(clump + gPluginAnim_5cca) + 0x10) + 0x10);
            char* sphere = *(char**)(*(char**)(a + 0x18) + 0x5c);
            *(float*)(sphere + 4) = *(float*)(root + 0x10);
            *(float*)(sphere + 8) = *(float*)(root + 0x14);
            *(float*)(sphere + 0xc) = *(float*)(root + 0x18);
        }
    }
    if (*(char*)m_rwObject == 2)
        UpdateRpHAnim();
    gObj_cdb260_5cca.Func_7462e0(this);
    if (field_134 == 0) {
        int i = gTimeCycleIdx_c0d064;
        Func_747290(this, gTc_c0d0a8[i], gTc_c0d068[i], gTc_c0d1a8[i], gTc_c0d168[i], gTc_c0d128[i], gTc_c0d0e8[i]);
    }
    if (m_modelIndex == 1) {
        Func_5fb660(m_rwObject);
        m_flags |= 0x800000;
    }
    CVector pos = *(m_matrix ? &m_matrix->pos : (CVector*)&m_placement);
    pos.z = (float)(pos.z + 0.5);
    float zStop = (float)(pos.z - 5.0);
    char cp[0x2c];
    CEntity* hit;
    if (Func_5807f0_5cca(&pos, zStop, cp, &hit, true, false, false, false, false, false, false)) {
        float k = (float)(gTimeStep_5cca * 0.1);
        field_12c = (1.0f - k) * field_12c + k * Func_5b5f80_5cca((unsigned char)cp[0x25], 0.5f);
    }
}

// 0x5cce50 target: ??_GCCutsceneObject@@UAEPAXI@Z

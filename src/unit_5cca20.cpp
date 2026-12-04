// units.txt row 0x5cca20-0x5cd0de: CCutsceneObject (RTTI; layout include/Placeable.h).
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "Object.h"

void Func_5f18a0(int);                                                    // 0x5f18a0
void* GetAnimHierarchyFromClump(void* clump);                             // 0x761960
char* RpHAnimHierarchyGetMatrixArray(void* hier);                         // 0x7f9920 (the hierarchy's matrices)
float* RwFrameGetLTM(void* f);                                            // 0x8251a0
void InitClumpAnimData(void* clump);                                      // 0x4e0da0
unsigned HashKeyUpper(const char* s);                                     // 0x54d090
void RpClumpForAllAtomics_77e360(void* c, int (*cb)(int, int), int data); // 0x77e360
extern char* gModelInfos[];                                               // 0xb12818
extern int gPluginAnim;                                                   // 0xbd6f4c
extern float gTimeStep;                                                   // 0xc0fd50

// 0x5cca20
CCutsceneObject::CCutsceneObject() {
    m_offset.x = m_offset.y = m_offset.z = 0.0f;
    m_moved.x = m_moved.y = m_moved.z = 0.0f;
    m_status = 2;
    m_flags = m_flags & ~1u | 0x10000400;
    m_objectType = 4;
    m_attachBone = 0;
    m_attachTo = 0;
    CObject::SetIsStatic(0);
    m_flags &= ~0x08000000u;
    m_fContactSurfaceBrightness = 0.5f;
}

// atomic callback (0x5ccb00)
// 0x5ccae0
int Func_5ccae0(int a0) {
    Func_5f18a0(a0);
    return a0;
}

extern char g_c510b4;                // 0xc510b4 (hashes made)
extern const char* gNames_943bdc[6]; // 0x943bdc
extern unsigned gHashes_c5109c[6];   // 0xc5109c
// for the 6 named models: 0x5f18a0 on every atomic of the clump
// 0x5ccb00
void Func_5ccb00(int model, void* clump) {
    if (!g_c510b4) {
        g_c510b4 = 1;
        for (int i = 0; i < 6; i++)
            gHashes_c5109c[i] = HashKeyUpper(gNames_943bdc[i]);
    }
    unsigned key = *(unsigned*)(gModelInfos[model] + 4);
    for (unsigned* h = gHashes_c5109c; h < gHashes_c5109c + 6; h++)
        if (key == *h) {
            RpClumpForAllAtomics_77e360(clump, (int (*)(int, int))Func_5ccae0, 0);
            return;
        }
}

// 0x5ccb80
void CCutsceneObject::SetModelIndex(int id) {
    CEntity::SetModelIndex(id);
    char* rw = (char*)m_rwObject;
    if (*rw == 2) {
        InitClumpAnimData(rw);
        *(float**)(*(char**)((char*)m_rwObject + gPluginAnim) + 0xc) = m_moveSpeed;
        **(unsigned char**)(*(char**)((char*)m_rwObject + gPluginAnim) + 0x10) |= 0x10;
        Func_5ccb00(id, m_rwObject);
    }
    gModelInfos[id][0xc] = (char)0xff;
}

// the attachment's matrix (a bone of m_attachTo, or the rw frame m_attachBone) into m_matrix
static void FollowAttachment_5cca(CCutsceneObject* o, bool updateBones) {
    CMatrix* m = o->m_matrix;
    if (o->m_attachTo) {
        if (updateBones) // only 0x5ccbf0 updates the target's bones first
            o->m_attachTo->UpdateRpHAnim();
        void* hier = GetAnimHierarchyFromClump(o->m_attachTo->m_rwObject);
        CMatrix t((float*)(RpHAnimHierarchyGetMatrixArray(hier) + o->m_attachBone * 0x40), false);
        m->Func_5b1e10(&t);
        t.Func_5b1130();
    } else {
        CMatrix t(RwFrameGetLTM((void*)o->m_attachBone), false);
        m->Func_5b1e10(&t);
        t.Func_5b1130();
    }
}

// 0x5ccbf0
void CCutsceneObject::ProcessControl() {
    if (m_attachBone && m_attachTo && !((m_flags >> 6) & 1)) {
        m_flags |= 0x40;
        return;
    }
    CPhysical::ProcessControl();
    if (m_attachBone) {
        FollowAttachment_5cca(this, true);
        if (m_attachTo)
            m_flags &= ~0x40u;
        return;
    }
    float f;
    if (0.01f <= gTimeStep)
        f = 1.0f / gTimeStep;
    else
        f = (float)100.0;
    m_moveSpeed[0] *= f;
    m_moveSpeed[1] *= f;
    m_moveSpeed[2] *= f;
    if (!(m_physicalFlags & 0x2000) && !(m_physicalFlags & 0x20)) {
        m_moved.x += gTimeStep * m_moveSpeed[0];
        m_moved.y += m_moveSpeed[1] * gTimeStep;
        m_moved.z += gTimeStep * m_moveSpeed[2];
        m_matrix->pos.x = m_offset.x + m_moved.x;
        m_matrix->pos.y = m_offset.y + m_moved.y;
        m_matrix->pos.z = m_offset.z + m_moved.z;
        return;
    }
    m_moveSpeed[2] = 0.0f;
    m_moveSpeed[1] = 0.0f;
    m_moveSpeed[0] = 0.0f;
}

void* GetFirstAtomic(void* clump);         // 0x761690
int RpSkinGeometryGetSkin(void* geometry); // 0x7fbd60 (the atomic's skin)
struct CRenderer_5cca {
    void Func_7462e0(CEntity* e); // 0x7462e0
};
extern CRenderer_5cca gRealTimeShadows;                                              // 0xcdb260
void Func_747290(CEntity* e, float a, float b, float c, float d, float e2, float f); // 0x747290
extern int gTimeCycleIndex;                                                          // 0xc0d064
extern float gTc_c0d0a8[];                                                           // 0xc0d0a8
extern float gTc_c0d068[];                                                           // 0xc0d068
extern float gTc[];                                                                  // 0xc0d1a8
extern float gTc_c0d168[];                                                           // 0xc0d168
extern float gTc_c0d128[];                                                           // 0xc0d128
extern float gTc_c0d0e8[];                                                           // 0xc0d0e8
void Func_5fb660(void* clump);                                                       // 0x5fb660
bool ProcessVerticalLine(CVector* pos, float zStop, void* colPoint, CEntity** hit, bool buildings, bool vehicles,
                         bool peds, bool objects, bool dummies, bool a9, int* a10); // 0x5807f0 (last arg: passed on as 0x4162c0's stored-triangle pointer)
float Func_5b5f80(unsigned char packed, float scale);                               // 0x5b5f80
// 0x5cce80
void CCutsceneObject::PreRender() {
    if (m_attachBone) {
        FollowAttachment_5cca(this, false);
        char* clump = (char*)m_rwObject;
        void* at;
        if (*clump == 2 && (at = GetFirstAtomic(clump)) != 0 && RpSkinGeometryGetSkin(*(void**)((char*)at + 0x18))) {
            char* a = (char*)GetFirstAtomic(clump);
            char* root = *(char**)(*(char**)(*(char**)(clump + gPluginAnim) + 0x10) + 0x10);
            char* sphere = *(char**)(*(char**)(a + 0x18) + 0x5c);
            *(float*)(sphere + 4) = *(float*)(root + 0x10);
            *(float*)(sphere + 8) = *(float*)(root + 0x14);
            *(float*)(sphere + 0xc) = *(float*)(root + 0x18);
        }
    }
    if (*(char*)m_rwObject == 2)
        UpdateRpHAnim();
    gRealTimeShadows.Func_7462e0(this);
    if (m_shadow == 0) {
        int i = gTimeCycleIndex;
        Func_747290(this, gTc_c0d0a8[i], gTc_c0d068[i], gTc[i], gTc_c0d168[i], gTc_c0d128[i], gTc_c0d0e8[i]);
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
    if (ProcessVerticalLine(&pos, zStop, cp, &hit, true, false, false, false, false, false, false)) {
        float k = (float)(gTimeStep * 0.1);
        m_fContactSurfaceBrightness = (1.0f - k) * m_fContactSurfaceBrightness + k * Func_5b5f80((unsigned char)cp[0x25], 0.5f);
    }
}

// 0x5cce50 target: ??_GCCutsceneObject@@UAEPAXI@Z

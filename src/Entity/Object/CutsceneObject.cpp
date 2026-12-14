// units.txt row 0x5cca20-0x5cd0de: CCutsceneObject (RTTI; layout include/Placeable.h).
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "Object.h"
#include "ColPoint.h"
#include "RealTimeShadowManager.h"
#include "BaseModelInfo.h"
#include "TimeInfo.h"
#include "RpAtomic.h"
#include "AnimBlendClumpData.h"
#include "rw_api.h"
#include "World.h"

void Func_5f18a0(RpAtomic*);                                                    // 0x5f18a0
void* GetAnimHierarchyFromClump(void* clump);                             // 0x761960
void InitClumpAnimData(RwObject* clump);                                      // 0x4e0da0
unsigned HashKeyUpper(const char* s);                                     // 0x54d090
extern int gPluginAnim;                                                   // 0xbd6f4c
extern float gTimeStep;                                                   // 0xc0fd50

// 0x5cca20
CCutsceneObject::CCutsceneObject() {
    m_offset.x = 0.0f;
    m_offset.y = 0.0f;
    m_offset.z = 0.0f;
    m_moved.x = 0.0f;
    m_moved.y = 0.0f;
    m_moved.z = 0.0f;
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
RpAtomic* Func_5ccae0(RpAtomic* a0, void* data) {
    Func_5f18a0(a0);
    return a0;
}

char gCsCarHashesMade; // 0xc510b4 (hashes made)
const char* gCsCarNames[6] = {"cscopcarla92", "cscopcarsf", "csbravura", "CsFireLa", "csmothership", "CsVoodoo"}; // 0x943bdc
unsigned gCsCarHashes[6]; // 0xc5109c
// for the 6 named models: 0x5f18a0 on every atomic of the clump
// 0x5ccb00
void Func_5ccb00(int model, RwObject* clump) {
    if (!gCsCarHashesMade) {
        gCsCarHashesMade = 1;
        for (int i = 0; i < 6; i++)
            gCsCarHashes[i] = HashKeyUpper(gCsCarNames[i]);
    }
    unsigned key = gModelInfos[model]->m_nKey;
    for (int i = 0; i < 6; i++)
        if (key == gCsCarHashes[i]) {
            RpClumpForAllAtomics((RpClump *)clump, Func_5ccae0, 0);
            return;
        }
}

// 0x5ccb80
void CCutsceneObject::SetModelIndex(int id) {
    CEntity::SetModelIndex(id);
    RwObject* rw = m_rwObject;
    if (rw->type == 2) {
        InitClumpAnimData(rw);
        (*RWPLUGINOFFSET(CAnimBlendClumpData*, m_rwObject, gPluginAnim))->pedPosition = (&m_vecMoveSpeed.x);
        (*RWPLUGINOFFSET(CAnimBlendClumpData*, m_rwObject, gPluginAnim))->frames->flags |= 0x10;
        Func_5ccb00(id, m_rwObject);
        gModelInfos[id]->m_nAlpha = 0xff;
        return;
    }
    gModelInfos[id]->m_nAlpha = 0xff;
}

// the attachment's matrix (a bone of m_attachTo, or the rw frame m_attachBone) into m_matrix
// inlined into ProcessControl and PreRender in the original (no call of its own)
static __forceinline void FollowAttachment_5cca(CCutsceneObject* o, bool updateBones) {
    if (o->m_attachTo) {
        if (updateBones) // only 0x5ccbf0 updates the target's bones first
            o->m_attachTo->UpdateRpHAnim();
        void* hier = GetAnimHierarchyFromClump(o->m_attachTo->m_rwObject);
        CMatrix t(&RpHAnimHierarchyGetMatrixArray((RpHAnimHierarchy *)hier)[o->m_attachBone], false);
        *(CMatrix*)o->m_matrix = t;
    } else {
        CMatrix t(RwFrameGetLTM(o->m_attachFrame), false);
        *(CMatrix*)o->m_matrix = t;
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
    m_vecMoveSpeed.x *= f;
    m_vecMoveSpeed.y *= f;
    m_vecMoveSpeed.z *= f;
    if (!(m_physicalFlags & 0x2000) && !(m_physicalFlags & 0x20)) {
        m_moved.x += gTimeStep * m_vecMoveSpeed.x;
        m_moved.y += m_vecMoveSpeed.y * gTimeStep;
        m_moved.z += gTimeStep * m_vecMoveSpeed.z;
        m_matrix->pos.x = m_offset.x + m_moved.x;
        m_matrix->pos.y = m_offset.y + m_moved.y;
        m_matrix->pos.z = m_offset.z + m_moved.z;
        return;
    }
    m_vecMoveSpeed.z = 0.0f;
    m_vecMoveSpeed.y = 0.0f;
    m_vecMoveSpeed.x = 0.0f;
}

void* GetFirstAtomic(void* clump);         // 0x761690
void Func_747290(CEntity* e, float a, float b, float c, float d, float e2, float f); // 0x747290
extern float gTc_c0d0a8[16];                                                           // 0xc0d0a8
extern float gTc_c0d068[16];                                                           // 0xc0d068
extern float gTc[16];                                                                  // 0xc0d1a8
extern float gShadowFrontY[16];                                                           // 0xc0d168
extern float gTc_c0d128[16];                                                           // 0xc0d128
extern float gTc_c0d0e8[16];                                                           // 0xc0d0e8
void Func_5fb660(RwObject* clump);                                                       // 0x5fb660
float Func_5b5f80(unsigned char packed, float scale);                               // 0x5b5f80
// 0x5cce80
void CCutsceneObject::PreRender() {
    if (m_attachBone) {
        FollowAttachment_5cca(this, false);
        RwObject* clump = m_rwObject;
        RpAtomic* at;
        if (clump->type == 2 && (at = (RpAtomic*)GetFirstAtomic(clump)) != 0 && RpSkinGeometryGetSkin(at->geometry) != 0) {
            RpAtomic* a = (RpAtomic*)GetFirstAtomic(clump);
            CAnimBlendClumpData* pd = *RWPLUGINOFFSET(CAnimBlendClumpData*, clump, gPluginAnim);
            RwFrame* root = (RwFrame*)pd->frames->frame;
            RpMorphTarget* sphere = a->geometry->morphTarget;
            *(CVector*)&sphere->boundingSphere[0] = root->modelling.right; // the RwSphere centre, as one 12-byte copy
        }
    }
    if (m_rwObject->type == 2)
        UpdateRpHAnim();
    gRealTimeShadows.DoShadowThisFrame((CPhysical*)this);
    if (m_shadow == 0) {
        int i = gTimeCycleIndex;
        Func_747290(this, gTc_c0d0a8[i], gTc_c0d068[i], gTc[i], gShadowFrontY[i], gTc_c0d128[i], gTc_c0d0e8[i]);
    }
    if (m_modelIndex == 1) {
        Func_5fb660(m_rwObject);
        m_flags |= 0x800000;
    }
    CVector pos = *(m_matrix ? &m_matrix->pos : (CVector*)&m_placement);
    pos.z = (float)(pos.z + 0.5);
    float zStop = (float)(pos.z - 5.0);
    CColPoint cp;
    CEntity* hit;
    if (ProcessVerticalLine(&pos, zStop, &cp, &hit, true, false, false, false, false, false, false)) {
        float k = (float)(gTimeStep * 0.1f);
        m_fContactSurfaceBrightness = (1.0f - k) * m_fContactSurfaceBrightness + k * Func_5b5f80(cp.field_24[1], 0.5f);
    }
}

// 0x5cce50 target: ??_GCCutsceneObject@@UAEPAXI@Z

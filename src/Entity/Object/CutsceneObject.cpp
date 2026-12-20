// units.txt row 0x5cca20-0x5cd0de: CCutsceneObject (RTTI; layout include/Placeable.h).
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "AnimBlendAggregate.h"
#include "AnimBlendClumpData.h"
#include "BaseModelInfo.h"
#include "BlendHelpers.h"
#include "CustomPipelines.h"
#include "Hash.h"
#include "Object.h"
#include "Ped.h"
#include "RealTimeShadowManager.h"
#include "RpAtomic.h"
#include "rw_api.h"
#include "RwHelpers.h"
#include "Shadows.h"
#include "TimeInfo.h"
#include "Timer.h"
#include "World.h"

char gCsCarHashesMade; // 0xc510b4 (hashes made)
const char* gCsCarNames[6] = {"cscopcarla92", "cscopcarsf", "csbravura", "CsFireLa", "csmothership", "CsVoodoo"}; // 0x943bdc
unsigned gCsCarHashes[6]; // 0xc5109c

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
RpAtomic* ForceVehiclePipeOnAtomicCB(RpAtomic* a0, void* data) {
    SetVehicleAtomicPipeline(a0);
    return a0;
}

// for the 6 named models: 0x5f18a0 on every atomic of the clump
// 0x5ccb00
void FixCutsceneVehiclePipe(int model, RwObject* clump) {
    if (!gCsCarHashesMade) {
        gCsCarHashesMade = 1;
        for (int i = 0; i < 6; i++)
            gCsCarHashes[i] = HashKeyUpper(gCsCarNames[i]);
    }
    unsigned key = gModelInfos[model]->m_nKey;
    for (int i = 0; i < 6; i++)
        if (key == gCsCarHashes[i]) {
            RpClumpForAllAtomics((RpClump *)clump, ForceVehiclePipeOnAtomicCB, 0);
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
        FixCutsceneVehiclePipe(id, m_rwObject);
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
    // an object on a bone waits one turn (postponed), so that its parent is processed first
    if (m_attachBone && m_attachTo && !GetWasPostponed()) {
        m_flags |= 0x40;
        return;
    }

    CPhysical::ProcessControl();

    if (m_attachBone) {
        if (m_attachTo) {
            m_attachTo->UpdateRpHAnim();
            RwObject* clump = m_attachTo->m_rwObject;
            RpHAnimHierarchy* hier = (RpHAnimHierarchy*)GetAnimHierarchyFromClump(clump);
            // through the inline accessor: it also fixes the operand order of current.x below
            {
                CMatrix bone(&RpHAnimHierarchyGetMatrixArray(hier)[m_attachBone], false);
                GetMatrixRef() = bone;
            }
            m_flags &= ~0x40u;
        } else {
            CMatrix frame(RwFrameGetLTM(m_attachFrame), false);
            GetMatrixRef() = frame;
        }
    } else {
        if (CTimer::GetTimeStep() < 0.01f)
            m_vecMoveSpeed /= 0.01f;
        else
            m_vecMoveSpeed /= CTimer::GetTimeStep();

        if (m_physicalFlags & 0x2000 || m_physicalFlags & 0x20) {
            m_vecMoveSpeed.x = m_vecMoveSpeed.y = m_vecMoveSpeed.z = 0.0f;
        } else {
            m_moved += m_vecMoveSpeed * CTimer::GetTimeStep();
            CVector current = m_offset + m_moved;
            GetMatrixRef().pos.x = current.x;
            GetMatrixRef().pos.y = current.y;
            GetMatrixRef().pos.z = current.z;
        }
    }
}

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
        StoreShadowForPedObject(this, gShadowDisplacementX[i], gShadowDisplacementY[i], gShadowFrontX[i], gShadowFrontY[i], gShadowSideX[i], gShadowSideY[i]);
    }
    if (m_modelIndex == 1) {
        FixClumpTwistBones(m_rwObject);
        m_flags |= 0x800000;
    }
    CVector pos = *(m_matrix ? &m_matrix->pos : (CVector*)&m_placement);
    pos.z = (float)(pos.z + 0.5);
    float zStop = (float)(pos.z - 5.0);
    CColPoint cp;
    CEntity* hit;
    if (ProcessVerticalLine(&pos, zStop, &cp, &hit, true, false, false, false, false, false, false)) {
        float k = (float)(gTimeStep * 0.1f);
        m_fContactSurfaceBrightness = (1.0f - k) * m_fContactSurfaceBrightness + k * BlendLightingNibbles(cp.field_24[1], 0.5f);
    }
}

// 0x5cce50 target: ??_GCCutsceneObject@@UAEPAXI@Z

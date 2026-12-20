// Boundary: unproven: objmap low confidence; named by content (in-air, land, jetpack and jump-glide tasks, 0x6a5210-0x6abe20).
// Also holds the 0x6a4e50 draft (ped side-pick function, a merged fragment from 0x6a4e46).
// 0x6a51e0-0x6ac4b8: trivial virtual overrides.
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Shadows.h"
#include "VisibilityPlugins.h"
#include "RpAtomic.h"
#include <math.h>
#include "Maths.h"
#include <string.h>
#include "Pickups.h"
#include "DataGlobals.h"
#include "SurfaceInfos.h"
#include "PedIntelligence.h"
#include "Placeable.h"
#include "VecMag.h"
#include "Task.h"
#include "Wanted.h"
#include "EventGroup.h"
#include "Pad.h"
#include "Entity.h"
#include "Ped.h"
#include "tasks/TaskSimpleClasses.h"
#include "Weapon.h"
#include "Camera.h"
#include "Matrix.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskPlaceholders.h"
#include "Ped.h"
#include "PlayerPed.h"
#include "EventHandler.h"
#include "events/EventClasses.h"
#include "DamageCalc.h"
#include "Event.h"
#include "Fx.h"
#include "ColModel.h"
#include "ColData.h"
#include "BaseModelInfo.h"
#include "ColModel.h"
#include "ColSphere.h"
#include "ColPoint.h"
#include "ColData.h"
#include "Vehicle.h"
#include <stdlib.h>
#include "BaseModelInfo.h"
#include <new>
#include "Timer.h"
#include "Sector.h"
#include "World.h"
#include "PlayerPedData.h"
#include "Clothes.h"
#include "rw_min.h"
#include "rw_api.h"
#include "CollisionTests.h"
#include "events/EventGlobalGroup.h"
#include "StreamingInfo_407.h"
#include "AnimBlendAggregate.h"
#include <stdlib.h>
#include "ControllerCameraDrafts.h"
#include "Streaming.h"
#include "Stats.h"
#include "GameFlags.h"
#include "GameLogic.h"
#include "PedGroup.h"
#include "RwHelpers.h"
#include "RwSkinLights.h"
#include "ModelInfoClasses.h"
#include "PedIK.h"
#include "PedIntelligenceProcess.h"
#include "TaskInAirAndJump.h"

// ---- externs and prototypes ----
void* GetMatrix(void* m);                                   // 0x410120
char GetLookBehindForCar();                                 // 0x550850
char GetJump();                                             // 0x551180
char GetSprint();                                           // 0x5511d0
char GetLookLeft();                                         // 0x5507b0
char GetLookRight();                                        // 0x5507f0
short GetBrake();                                           // 0x550a90
short GetAccelerate();                                      // 0x550e10
float CalculateGroundHeight(int);                           // 0x521af0 (x87 result)
void TurnOnJetPack();                                       // 0x4ed690
void UpdateJetPack(float v, void* snd);                     // 0x4ebbe0
static __forceinline CTask* CreateStandStillTask(CPed* p);
float CTaskSimpleClimb::ms_fMinForStretchGrab = 1.4f;                                     // 0x948e1c
// Keep these writable so MSVC doesn't pool them with the literals in
// CreateNextSubTask (1.5f at 0x8a2000) and CTaskSimpleJetPack::ProcessAnims (4.0f).
float CTaskComplexFallToDeath::ms_NearEdgeDist = 1.5f;   // 0x948de8
float CTaskComplexFallToDeath::ms_FallVerticalDistance = 4.0f;   // 0x948dec
static const unsigned int halfbits = 0x3f000000u; // keeps ms_PedShinHeightOffset writable so 0.5f literals pool separately (as the original)
const float CTaskComplexFallToDeath::ms_PedShinHeightOffset = *(const float*)&halfbits;   // 0x948df4
float CTaskSimpleClimb::ms_fStandUpOffsetHorz = 0.15f; // 0x948e10
float CTaskSimpleClimb::ms_fStandUpOffsetVert = 1.0f; // 0x948e14
float CTaskSimpleClimb::ms_fVaultOffsetHorz = 0.5f; // 0x948e18
float CTaskSimpleClimb::ms_fVaultOffsetVert; // 0xca66b4
// IDs from the switch at 0x6a5aef and the stick checks.
enum {
    ANIM_STD_FALL_GLIDE = 121,
    ANIM_STD_CLIMB_IDLE = 129,
    ANIM_STD_CLIMB_PULLUP = 130,
    ANIM_STD_CLIMB_STANDUP = 131,
    ANIM_STD_CLIMB_STANDFINISH = 132,
    ANIM_STD_CLIMB_VAULTOVER = 133,
    ANIM_STD_CLIMB_VAULTFINISH = 134
};
// names: globals and callees of 0x6a6e50 / 0x6a6fd0 (no evidence beyond the asm)
CVector gAxisY = CVector(0.0f, 1.0f, 0.0f);       // 0x9456e8 an axis
CColPoint aTempPedColPts[32];                                 // 0xca66c0 col points: 32 x 0x2c (peek: next referenced 0xca6c40 = CTaskSimpleClimb::ms_ClimbColModel)
float CTaskSimpleJetPack::THRUST_NOMINAL = 0.8f;              // 0x948e20
float CTaskSimpleJetPack::THRUST_FULL = 0.6f;              // 0x948e24
float CTaskSimpleJetPack::THRUST_STRAFE = 0.3f;              // 0x948e28
float CTaskSimpleJetPack::THRUST_STOP = 0.5f;              // 0x948e2c
float CTaskSimpleJetPack::THRUST_MAX_ANGLE = 1.308997f;         // 0x948e30
float CTaskSimpleJetPack::THRUST_MOVE_DAMPING = 0.02f;  // 0x948e34
float CTaskSimpleJetPack::LEG_SWING_MAX_ANGLE = 0.7853982f;  // 0x948e40 (0x3f490fdb)
float CTaskSimpleJetPack::LEG_SWING_DELTA_V_MULT = -0.2f;       // 0x948e44 (0xbe4ccccd)
float CTaskSimpleJetPack::LEG_SWING_GRAVITY_MULT = 0.01f;       // 0x948e48 (0x3c23d70a)
float CTaskSimpleJetPack::LEG_SWING_DAMP_FRAC = 0.98f;       // 0x948e4c
CVector JETPACK_POS_OFFSET = CVector(0.1f, 0.08f, 0.0f);            // 0x948e50 jet pack offset from the bone
CVector JETPACK_ROT_AXIS = CVector(0.0f, 1.0f, 0.0f);             // 0x948e5c its rotation axis
float JETPACK_STATIC_NOZZLE_HEADING_LIMIT = 0.2f;                             // 0x949064 0.2
float JETPACK_STATIC_NOZZLE_HEADING_MULT = 10.0f;                            // 0x949060 10
float gJetPackNozzleRotatePeriodPerRad = 79.57747f;                        // 0x94905c 79.58
float JETPACK_ANGLE_RATE = 0.9f; // 0x948e3c
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies).
float gGameAccelerationConst_TaskInAirAndJump1 = 0.0004f; // 0x948dd4
float CTaskSimpleJetPack::JETPACK_TURN_RATE = -0.05f; // 0x948e38 -0.05f
// 0x89c170 target: ??__EgGameAccelerationConstX10_TaskInAirAndJump1@@YAXXZ
float gGameAccelerationConstX10_TaskInAirAndJump1 = gGameAccelerationConst_TaskInAirAndJump1 * 10.0; // 0xca66ac
float gGameAccelerationConst_TaskInAirAndJump2 = 0.0004f;         // 0x948e74
// 0x89c190 target: ??__EgGameAccelerationConstX10_TaskInAirAndJump2@@YAXXZ
float gGameAccelerationConstX10_TaskInAirAndJump2 = gGameAccelerationConst_TaskInAirAndJump2 * 10.0; // 0xca66b8
// global collision models (static initializers)

// 0x89c1b0 target: ??__E?ms_ClimbColModel@CTaskSimpleClimb@@2VCColModel@@A@@YAXXZ

// 0x89c1d0 target: ??__E?ms_StandupColModel@CTaskSimpleClimb@@2VCColModel@@A@@YAXXZ

// 0x89c1f0 target: ??__E?ms_VaultColModel@CTaskSimpleClimb@@2VCColModel@@A@@YAXXZ

// 0x89c210 target: ??__E?ms_FindEdgeColModel@CTaskSimpleClimb@@2VCColModel@@A@@YAXXZ

// 0x89ddc0 target: ??__F?ms_ClimbColModel@CTaskSimpleClimb@@2VCColModel@@A@@YAXXZ
CColModel CTaskSimpleClimb::ms_ClimbColModel; // 0xca6c40 (22 spheres, radius 2.02)

// 0x89ddd0 target: ??__F?ms_StandupColModel@CTaskSimpleClimb@@2VCColModel@@A@@YAXXZ
CColModel CTaskSimpleClimb::ms_StandupColModel; // 0xca6c70

// 0x89dde0 target: ??__F?ms_VaultColModel@CTaskSimpleClimb@@2VCColModel@@A@@YAXXZ
CColModel CTaskSimpleClimb::ms_VaultColModel; // 0xca6ca0

// 0x89ddf0 target: ??__F?ms_FindEdgeColModel@CTaskSimpleClimb@@2VCColModel@@A@@YAXXZ
CColModel CTaskSimpleClimb::ms_FindEdgeColModel; // 0xca6cd0
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void _ReadWriteBarrier(void);
const float CTaskComplexFallToDeath::ms_PedChestHeightOffset = 0.375f; // 0x948df0

// This unit inlines the ctor (0x6a3e00 is its out-of-line copy, in TaskFall.cpp): it saw an inline definition.
inline CTaskComplexFallAndGetUp::CTaskComplexFallAndGetUp(int animId, int animGroup, int downTime) {
    m_nFallAnimId = animId;
    m_nFallAnimGroup = animGroup;
    m_nFallDownTime = downTime;
}
// This unit inlines the ctor (0x6a35d0 is its out-of-line copy, in TaskGetUp.cpp): it saw an inline definition.
inline CTaskSimpleGetUp::CTaskSimpleGetUp() {
    anim_dropped = 0;
    anim_finished = 0;
    field_c = 0;
}
// This unit inlines the dtor (0x6a58f0 is its out-of-line copy, in TaskGetUp.cpp): the deleting dtor 0x6a9960 inlines it.
inline CTaskSimpleClimb::~CTaskSimpleClimb() {
    if (m_ClimbEntity) m_ClimbEntity->CleanUpOldReference(&m_ClimbEntity);
    if (m_Anim) {
        m_Anim->SetDeleteCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
        m_Anim = 0;
    }
}

// the CEventSoundQuiet (RTTI) built on the stack: ctor and dtor only


// This unit inlines the ctor (0x6abd07, 0x6abd8b); other units call the out-of-line copy 0x6a43f0 (TaskComplexInAirAndLand.cpp),
// so this unit saw an inline definition and theirs a declaration only.
inline CTaskComplexInAirAndLand::CTaskComplexInAirAndLand(char usingJumpGlide, char usingFallGlide) {
    m_bUsingJumpGlide = usingJumpGlide;
    m_bUsingFallGlide = usingFallGlide;
    m_bInvalidClimb = 0;
}

// deleting dtor: this unit emits the class's vtable

// forward declarations: the blocks below were merged in address order, these are used before their definition

// 0x800 plays, else 0x70), state 1

// 0x6a4e46-0x6a51e0: unit not yet named (draft, generated from Ghidra output).
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.

static __forceinline void SetPosnInline(CPed* p, float x, float y, float z) { // CPlaceable::SetPosn (0x421d10) inlined
    if (p->m_matrix) {
        p->m_matrix->pos.x = x;
        p->m_matrix->pos.y = y;
        p->m_matrix->pos.z = z;
    } else {
        p->m_placement.x = x;
        p->m_placement.y = y;
        p->m_placement.z = z;
    }
}


static inline CVector& GetUpVec(CPed* p) { return p->m_matrix->at; }
static inline CVector& GetFwdVec(CPed* p) { return p->m_matrix->up; }
static inline CVector& GetRightVec(CPed* p) { return p->m_matrix->right; }
static inline bool GetIsStandingF(CPed* p) { return (p->m_nPedFlags & 1) != 0; }
static inline bool GetWasStandingF(CPed* p) { return ((p->m_nPedFlags >> 1) & 1) != 0; }
static inline float MinF(float v1, float v2) { if (v1 < v2) return v1; return v2; }
static inline float MaxF(float v1, float v2) { if (v1 > v2) return v1; return v2; }
#define RADTODEG(x) ((x) * 180.0f / PI)

static inline CVector& PositionRef(CPlaceable* p) {
    return p->m_matrix ? p->m_matrix->pos : *p->m_placement.GetPos();
}

static inline bool LineOfSightClearRef(const CVector& s, const CVector& e, bool b, bool v, bool p, bool o, bool d,
                                        bool a9, bool a10) {
    return IsLineOfSightClear((CVector*)&s, (CVector*)&e, b, v, p, o, d, a9, a10);
}

// 0x6a4e50
unsigned char CTaskComplexFallToDeath_CalcFall(CPed* pPed, int* iFallDir, unsigned char* bOverRailing) {
    if ((pPed->m_nPedFlags & 0x100) != 0 || (pPed->m_physicalFlags & 0x100) != 0)
        return false;

    static const bool s_bAlwaysFallToDeath = false;
    CMatrix& mat = *pPed->m_matrix;
    CVector vFallNudgeVec;

    int iNumChecks = 2;
    int iFallDirections[4] = {0, 1, 2, 3};
    int iNumShuffles = 8;
    for (int r = 0; r < iNumShuffles; r++) {
        int i1 = rand() & 3;
        int i2 = rand() & 3;
        int tmp = iFallDirections[i1];
        iFallDirections[i1] = iFallDirections[i2];
        iFallDirections[i2] = tmp;
    }

    for (int i = 0; i < iNumChecks; i++) {
        *iFallDir = iFallDirections[i];

        switch (*iFallDir) {
            case 0:
                vFallNudgeVec = mat.up;
                break;
            case 1:
                vFallNudgeVec = mat.right * -1.0f;
                break;
            case 2:
                vFallNudgeVec = mat.up * -1.0f;
                break;
            case 3:
                vFallNudgeVec = mat.right;
                break;
        }

        CVector testpt0 = *pPed->GetPosition() + CVector(0.0f, 0.0f, CTaskComplexFallToDeath::ms_PedChestHeightOffset) +
                          vFallNudgeVec * CTaskComplexFallToDeath::ms_NearEdgeDist;
        bool bNearEdge = LineOfSightClearRef(testpt0,
                                             CVector(testpt0.x, testpt0.y, testpt0.z - CTaskComplexFallToDeath::ms_FallVerticalDistance),
                                             true, true, false, true, false, false, false);
        if (bNearEdge) {
            CVector testpt1 = testpt0 + vFallNudgeVec * 0.7f;
            CVector testpt2 = *pPed->GetPosition() + CVector(0.0f, 0.0f, CTaskComplexFallToDeath::ms_PedChestHeightOffset);
            bool bClearAtChestHeight = LineOfSightClearRef(testpt1, testpt2, true, true, false, true, false, false, false);
            if (bClearAtChestHeight) {
                CVector testpt3 = PositionRef(pPed) - CVector(0.0f, 0.0f, CTaskComplexFallToDeath::ms_PedShinHeightOffset);
                CVector testpt4 = PositionRef(pPed) - CVector(0.0f, 0.0f, CTaskComplexFallToDeath::ms_PedShinHeightOffset) +
                                  vFallNudgeVec * CTaskComplexFallToDeath::ms_NearEdgeDist;
                testpt4 += vFallNudgeVec * 0.7f;
                bool bClearAtShinHeight = LineOfSightClearRef(testpt3, testpt4, true, true, false, true, false, false, false);
                if (bClearAtShinHeight)
                    *bOverRailing = false;
                else
                    *bOverRailing = true;
                return true;
            }
        }
    }
    return false;
}

// 0x6a51e0
CTaskSimpleJump::CTaskSimpleJump(bool canClimb)
    : m_pClimbEntity(0), m_bIsFinished(0), field_21(0), field_22(0), field_23(0),
      m_bCanClimb(canClimb), m_bHighJump(0), m_pAnim(0) {}

// The deleting destructors of the three fall tasks (vtable slot 0 of each), declared in TaskComplexClasses.h.
// Drafts kept: the compiler emits a deleting dtor only where it emits the vtable (the ctors are in other units),
// so `target: ??_G...` finds nothing here; the raw vtable store is what builds it.

// 0x6a5210
int CTaskSimpleJump::GetTaskType() { return 210; }


// 0x6a5290
bool CTaskSimpleJump::MakeAbortable(CPed* ped, int priority, CEvent* ev) {
    if (m_pAnim) {
        m_pAnim->flags |= 4;
        m_pAnim->blendDelta = -4.0f;
    }
    if (priority == 2)
        return true;
    return false;
}

// local placeholders for the callees of 0x6aa3f0 (names from the asm only)

// the dtor (ecx = this) releases the clump at +0x40 and the fx objects at +0x64 / +0x68, unregisters
// the entity at +0x60, then runs the base dtor

// 0x6a52c0
void CTaskSimpleJump::Launch(CPed* ped) {
    CPed* p = ped;
    float fMinJumpSpeed = 0.1f;
    CAnimBlendAssociation* pRunAnim;
    if ((pRunAnim = GetAssociation(p->m_rwObject, 2)))
        fMinJumpSpeed = 0.17f + (0.22f - 0.17f) * pRunAnim->blendAmount;
    else if ((pRunAnim = GetAssociation(p->m_rwObject, 1)))
        fMinJumpSpeed = 0.1f + (0.17f - 0.1f) * pRunAnim->blendAmount;

    float fJumpUpForce = 4.5f;
    if (p->IsPlayer() || m_bHighJump != 0)
        fJumpUpForce = 8.5f;

    if (p->m_playerData != 0) {
        fMinJumpSpeed *= GetStatModifier(2);
        fJumpUpForce *= GetStatModifier(2);
    }

    if (gCheatActive[60] != 0 && p->IsPlayer())
        fJumpUpForce *= 10.0f;

    CVector vec(0.0f, 0.0f, fJumpUpForce);
    ((CPhysical*)p)->ApplyMoveForce(vec);

    if (field_22 != 0) {
        p->m_vecMoveSpeed.x = 0.0f;
        p->m_vecMoveSpeed.y = 0.0f;
    } else if ((p->m_vecMoveSpeed.x * p->m_vecMoveSpeed.x + p->m_vecMoveSpeed.y * p->m_vecMoveSpeed.y <
                    fMinJumpSpeed * fMinJumpSpeed ||
                p->m_standingOnEntity != 0) &&
               this->m_pClimbEntity == 0) {
        if (p->m_standingOnEntity) {
            CPhysical* ground = (CPhysical*)p->m_standingOnEntity;
            p->m_vecMoveSpeed.x = -fMinJumpSpeed * sinf(p->m_fCurrentRotation) + ground->m_vecMoveSpeed.x;
            p->m_vecMoveSpeed.y = fMinJumpSpeed * cosf(p->m_fCurrentRotation) + ground->m_vecMoveSpeed.y;
        } else {
            p->m_vecMoveSpeed.x = -fMinJumpSpeed * sinf(p->m_fCurrentRotation);
            p->m_vecMoveSpeed.y = fMinJumpSpeed * cosf(p->m_fCurrentRotation);
        }
    }

    p->m_nPedFlags = (p->m_nPedFlags & ~1u) | 0x200u;

    if (this->m_pClimbEntity == 0) {
        if (field_22 != 0) {
            CAnimBlendAssociation* anim = CAnimManager::BlendAnimation(p->m_rwObject, 0, 0x80, 8.0f);
            anim->flags |= 8;
        } else {
            CAnimManager::BlendAnimation(p->m_rwObject, 0, 0x76, 8.0f);
        }
    }

    if ((p->m_nPedFlags & 0x10000000u) != 0 && BloodOn()) {
        CVector V = CVector(0.0f, 0.0f, 0.0f);
        RpHAnimHierarchy* hier = (RpHAnimHierarchy*)GetAnimHierarchyFromSkinClump(p->m_rwObject);
        RwInt32 idx = RpHAnimIDGetIndex(hier, p->m_apBones[9]->nodeId);
        RwV3dTransformPoints((RwV3d*)&V, (RwV3d*)&V, 1, &RpHAnimHierarchyGetMatrixArray(hier)[idx]);
        const CVector vecFwd = p->m_matrix->up;
        const CVector vecRgt = p->m_matrix->right;
        V.z += -0.1f;
        V += vecFwd * 0.2f;
        AddPermanentShadow(1, gShadowTextures[8], &V, vecFwd.x * 0.26f, vecFwd.y * 0.26f, vecRgt.x * 0.14f,
                           vecRgt.y * 0.14f, 0xff, 0xff, 0, 0, 4.0f, 3000, 1.0f);

        V = CVector(0.0f, 0.0f, 0.0f);
        hier = (RpHAnimHierarchy*)GetAnimHierarchyFromSkinClump(p->m_rwObject);
        idx = RpHAnimIDGetIndex(hier, p->m_apBones[10]->nodeId);
        RwV3dTransformPoints((RwV3d*)&V, (RwV3d*)&V, 1, &RpHAnimHierarchyGetMatrixArray(hier)[idx]);
        V.z += -0.1f;
        V += vecFwd * 0.2f;
        AddPermanentShadow(1, gShadowTextures[8], &V, vecFwd.x * 0.26f, vecFwd.y * 0.26f, vecRgt.x * 0.14f,
                           vecRgt.y * 0.14f, 0xff, 0xff, 0, 0, 4.0f, 3000, 1.0f);

        if ((unsigned)p->m_nDeathTimeMS > 40u) {
            p->m_nDeathTimeMS -= 40;
        } else {
            p->m_nDeathTimeMS = 0;
            p->m_nPedFlags &= ~0x10000000u;
        }
    }
}

// 0x6a5760
CTaskComplexJump::CTaskComplexJump(int nForceClimb) {
    m_ForceClimb = nForceClimb;
    m_UsePlayerLaunchForce = 0;
}

// 0x6a5790
int CTaskComplexJump::GetTaskType() { return 211; }

// 0x6a57a0 target: ??1CTaskComplexJump@@UAE@XZ

// 0x6a5830
CTask* CTaskComplexJump::ControlSubTask(CPed* p) { return m_pSubTask; }

// 0x6a5840
CTaskSimpleClimb::CTaskSimpleClimb(CEntity* handhold, float* pos, float heading, unsigned char surface,
                                   unsigned char height, unsigned char a) {
    this->m_HasFinished = 0;
    this->m_HasToChangeAnimation = 0;
    this->m_HasToChangePosition = 0;
    this->field_c = 0;
    m_ClimbEntity = (CEntity*)((intptr_t)handhold);
    this->m_Anim = 0;
    if (handhold) handhold->RegisterReference((CEntity**)&m_ClimbEntity);
    m_vecHandholdPos = *(CVector*)pos;
    m_HandholdHeading = heading;
    m_SurfaceType = surface;
    m_HeightForAnim = height;
    m_HasToForceClimb = a;
    this->m_HeightForPos = 0;
    this->m_GetToPosCounter = 0;
    m_nFallAfterVault = -1;
}

// 0x6a58e0
int CTaskSimpleClimb::GetTaskType() { return 254; }

// 4 col models
// 0x6a5970
void ShutdownClimb() {
    CTaskSimpleClimb::ms_ClimbColModel.RemoveCollisionVolumes();
    CTaskSimpleClimb::ms_StandupColModel.RemoveCollisionVolumes();
    CTaskSimpleClimb::ms_VaultColModel.RemoveCollisionVolumes();
    CTaskSimpleClimb::ms_FindEdgeColModel.RemoveCollisionVolumes();
}

// 0x6a59a0
bool CTaskSimpleClimb::MakeAbortable(CPed* ped, int b, CEvent* ev) {
    if (ev && ev->GetEventPriority() < 0x47 && ped->m_fHealth > 0.0f) return false;
    if (m_Anim) {
        m_Anim->blendDelta = -4.0f;
        m_Anim->SetDeleteCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
        m_Anim = 0;
    }
    CVector v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = -0.05f;
    ped->m_vecMoveSpeed = v;
    m_HasFinished = 1;
    return true;
}

// 0x6a5a90
void DeleteAnimClimbCB(CAnimBlendAssociation*, void* data) {
    CTaskSimpleClimb* p1 = (CTaskSimpleClimb*)data;
    p1->m_Anim = 0;
}

// 0x6a5aa0
void CTaskSimpleClimb::GetCameraTargetPos(CPed* pPed, CVector& vecTarget) {
    vecTarget = *PLACEABLE_POS(pPed);

    if (m_Anim) {
        float fAnimProgress = m_Anim->currentTime / m_Anim->hier->totalTime;
        CVector vecDiff;

        switch (m_Anim->animId) {
            case ANIM_STD_CLIMB_PULLUP:
                vecDiff.x = fAnimProgress * ms_fAtEdgeOffsetHorz;
                vecDiff.z = fAnimProgress * ms_fAtEdgeOffsetVert;

                vecDiff.x += (1.0f - fAnimProgress) * ms_fHangingOffsetHorz;
                vecDiff.z += (1.0f - fAnimProgress) * ms_fHangingOffsetVert;
                break;
            case ANIM_STD_CLIMB_STANDUP:
                vecDiff.x = fAnimProgress * ms_fStandUpOffsetHorz;
                vecDiff.z = fAnimProgress * ms_fStandUpOffsetVert;

                vecDiff.x += (1.0f - fAnimProgress) * ms_fAtEdgeOffsetHorz;
                vecDiff.z += (1.0f - fAnimProgress) * ms_fAtEdgeOffsetVert;
                break;
            case ANIM_STD_CLIMB_VAULTOVER:
                vecDiff.x = fAnimProgress * ms_fVaultOffsetHorz;
                vecDiff.z = fAnimProgress * ms_fVaultOffsetVert;

                vecDiff.x += (1.0f - fAnimProgress) * ms_fAtEdgeOffsetHorz;
                vecDiff.z += (1.0f - fAnimProgress) * ms_fAtEdgeOffsetVert;
                break;
            case ANIM_STD_CLIMB_STANDFINISH:
                vecDiff.x = ms_fStandUpOffsetHorz;
                vecDiff.z = ms_fStandUpOffsetVert;
                break;
            case ANIM_STD_FALL_GLIDE:
            case ANIM_STD_CLIMB_VAULTFINISH:
                vecDiff.x = ms_fVaultOffsetHorz;
                vecDiff.z = ms_fVaultOffsetVert;
                break;
            default:
                return;
        }

        float fTempHoldHeading = m_HandholdHeading;
        CVector vecTempHoldPos = m_vecHandholdPos;
        CEntity* entity = m_ClimbEntity;
        if ((entity->m_typeStatus & 7) > 1 && (entity->m_typeStatus & 7) < 5) {
            if (!entity->m_matrix) {
                entity->AllocateMatrix();
                entity->m_placement.UpdateMatrix(entity->m_matrix);
            }
            CMatrix* matrix = entity->m_matrix;
            CVector transformed;
            vecTempHoldPos = *MultiplyMatrixWithVector(&transformed, matrix, &vecTempHoldPos);
            CEntity* climbEntity = m_ClimbEntity;
            float heading = climbEntity->m_matrix
                                ? (float)atan2(-climbEntity->m_matrix->up.x, climbEntity->m_matrix->up.y)
                                : climbEntity->m_placement.heading;
            fTempHoldHeading += heading;
        }

        vecTarget = vecTempHoldPos;
        vecTarget.x -= vecDiff.x * sinf(fTempHoldHeading);
        vecTarget.y += vecDiff.x * cosf(fTempHoldHeading);
        vecTarget.z += vecDiff.z;
    }
}

static inline float ClimbMax(float a, float b) { return a > b ? a : b; }

// 0x6a5cf0
void CTaskSimpleClimb::GetCameraStickModifier(CPed* pPed, float& fAlpha, float& fBeta, float& fStickAlpha, float& fStickBeta) {
    if (m_Anim && m_Anim->animId == ANIM_STD_CLIMB_VAULTOVER) {
        if (m_nFallAfterVault < 0) {
            float fTempHoldHeading = m_HandholdHeading;
            CVector vecTargetPos = m_vecHandholdPos;
            CEntity* entity = m_ClimbEntity;
            if ((entity->m_typeStatus & 7) > 1 && (entity->m_typeStatus & 7) < 5) {
                if (!entity->m_matrix) {
                    entity->AllocateMatrix();
                    entity->m_placement.UpdateMatrix(entity->m_matrix);
                }
                // The separate matrix pointer keeps the load in edi in the original build.
                CMatrix* matrix = entity->m_matrix;
                CVector transformed;
                vecTargetPos = *MultiplyMatrixWithVector(&transformed, matrix, &vecTargetPos);
                fTempHoldHeading += m_ClimbEntity->GetHeading();
            }

            vecTargetPos.x -= sinf(fTempHoldHeading) * ms_fVaultOffsetHorz;
            vecTargetPos.y += cosf(fTempHoldHeading) * ms_fVaultOffsetHorz;
            vecTargetPos.z += ms_fVaultOffsetVert;

            CColPoint colPointStand;
            CEntity* pStandEnt = 0;
            if (ProcessVerticalLine(&vecTargetPos, vecTargetPos.z - 3.0f, &colPointStand, &pStandEnt,
                                    true, true, false, true, false, false, 0))
                m_nFallAfterVault = (signed char)(ClimbMax(0.0f, vecTargetPos.z - colPointStand.point.z - 1.0f) * 10.0f);
            else
                m_nFallAfterVault = 20;
        }

        float fAlphaTarget = -0.1f;
        if (m_nFallAfterVault > 8)
            fAlphaTarget = -0.6f;
        if (fAlpha > fAlphaTarget)
            fStickAlpha = ClimbMax(-0.05f, (fAlpha - fAlphaTarget) * -0.05f);
    } else if (m_Anim && m_Anim->animId == ANIM_STD_CLIMB_IDLE) {
        float heading = pPed->m_matrix ? (float)atan2(-pPed->m_matrix->up.x, pPed->m_matrix->up.y) : pPed->m_placement.heading;
        float fPedBeta = heading - HALF_PI;
        if (fPedBeta > fBeta + PI)
            fPedBeta -= TWO_PI;
        else if (fPedBeta < fBeta - PI)
            fPedBeta += TWO_PI;

        if (fPedBeta > fBeta + HALF_PI + 0.2f)
            fStickBeta = 0.02f;
        else if (fPedBeta > fBeta + HALF_PI && fStickBeta < 0.0f)
            fStickBeta = 0.0f;
        else if (fPedBeta < fBeta - HALF_PI - 0.2f)
            fStickBeta = -0.02f;
        else if (fPedBeta < fBeta - HALF_PI && fStickBeta > 0.0f)
            fStickBeta = 0.0f;
    }
}

// Static: fills the climb col model's spheres; ScanToGrab calls it when the col data is missing)
// 0x6a5ff0
bool CTaskSimpleClimb_CreateColModel() {
    CColData* col;
    CTaskSimpleClimb::ms_ClimbColModel.AllocateData(0x16, 0, 0, 0, 0, 0);
    col = CTaskSimpleClimb::ms_ClimbColModel.m_pColData;
    col->m_pSpheres[0].Set(0.4f, CVector(0, -0.06f, 1.2f), 0, 0, 0xff);
    col->m_pSpheres[1].Set(0.4f, CVector(0, -0.06f, 1.7f), 1, 1, 0xff);
    col->m_pSpheres[2].Set(0.4f, CVector(0, -0.06f, 2.2f), 2, 2, 0xff);
    col->m_pSpheres[3].Set(0.4f, CVector(0, -0.06f, 2.5f), 3, 3, 0xff);
    col->m_pSpheres[4].Set(0.4f, CVector(0, 0.5f, 2.9f), 4, 4, 0xff);
    col->m_pSpheres[5].Set(0.4f, CVector(0, 0.5f, 2.4f), 5, 5, 0xff);
    col->m_pSpheres[6].Set(0.4f, CVector(0, 0.5f, 1.9f), 6, 6, 0xff);
    col->m_pSpheres[7].Set(0.4f, CVector(0, 0.5f, 1.4f), 7, 7, 0xff);
    col->m_pSpheres[8].Set(0.4f, CVector(0, 0.5f, 0.9f), 8, 8, 0xff);
    col->m_pSpheres[9].Set(0.4f, CVector(0, 0.5f, 0.4f), 9, 9, 0xff);
    col->m_pSpheres[10].Set(0.4f, CVector(0, 1.0f, 2.9f), 10, 10, 0xff);
    col->m_pSpheres[11].Set(0.4f, CVector(0, 1.0f, 2.4f), 0xb, 0xb, 0xff);
    col->m_pSpheres[12].Set(0.4f, CVector(0, 1.0f, 1.9f), 0xc, 0xc, 0xff);
    col->m_pSpheres[13].Set(0.4f, CVector(0, 1.0f, 1.4f), 0xd, 0xd, 0xff);
    col->m_pSpheres[14].Set(0.4f, CVector(0, 1.0f, 0.9f), 0xe, 0xe, 0xff);
    col->m_pSpheres[15].Set(0.4f, CVector(0, 1.0f, 0.4f), 0xf, 0xf, 0xff);
    col->m_pSpheres[16].Set(0.4f, CVector(0, 1.5f, 2.9f), 0x10, 0x10, 0xff);
    col->m_pSpheres[17].Set(0.4f, CVector(0, 1.5f, 2.4f), 0x11, 0x11, 0xff);
    col->m_pSpheres[18].Set(0.4f, CVector(0, 1.5f, 1.9f), 0x12, 0x12, 0xff);
    col->m_pSpheres[19].Set(0.4f, CVector(0, 1.5f, 1.4f), 0x13, 0x13, 0xff);
    col->m_pSpheres[20].Set(0.4f, CVector(0, 1.5f, 0.9f), 0x14, 0x14, 0xff);
    col->m_pSpheres[21].Set(0.4f, CVector(0, 1.5f, 0.4f), 0x15, 0x15, 0xff);
    CTaskSimpleClimb::ms_ClimbColModel.m_boundSphere.Set(2.02f, CVector(0, 0.75f, 1.65f));
    {
        CVector mx, mn;
        mx.x = 0.4f;
        mx.y = 1.9f;
        mx.z = 3.3f;
        mn.x = -0.4f;
        mn.y = -0.46f;
        mn.z = 0;
        CTaskSimpleClimb::ms_ClimbColModel.SetBox(&mn, &mx);
    }
    CTaskSimpleClimb::ms_ClimbColModel.m_colSlot = 0; // the slot byte (+0x28): a byte store
    CTaskSimpleClimb::ms_StandupColModel.AllocateData(7, 0, 0, 0, 0, 0);
    col = CTaskSimpleClimb::ms_StandupColModel.m_pColData;
    col->m_pSpheres[0].Set(0.35f, CVector(0, 0.6f, 1.75f), 0, 0, 0xff);
    col->m_pSpheres[1].Set(0.35f, CVector(0, 0.6f, 1.3f), 1, 1, 0xff);
    col->m_pSpheres[2].Set(0.35f, CVector(0, 0.6f, 0.85f), 2, 2, 0xff);
    col->m_pSpheres[3].Set(0.35f, CVector(0, 0.3f, 0.65f), 3, 3, 0xff);
    col->m_pSpheres[4].Set(0.35f, CVector(0, 0, 0.5f), 4, 4, 0xff);
    col->m_pSpheres[5].Set(0.35f, CVector(0, 0, 0.1f), 5, 5, 0xff);
    col->m_pSpheres[6].Set(0.35f, CVector(0, 0, -0.3f), 6, 6, 0xff);
    CTaskSimpleClimb::ms_StandupColModel.m_boundSphere.Set(1.5f, CVector(0, 0.3f, 0.7f));
    {
        CVector mx, mn;
        mx.x = 0.35f;
        mx.y = 0.95f;
        mx.z = 2.1f;
        mn.x = -0.35f;
        mn.y = -0.35f;
        mn.z = -0.65f;
        CTaskSimpleClimb::ms_StandupColModel.SetBox(&mn, &mx);
    }
    CTaskSimpleClimb::ms_StandupColModel.m_colSlot = 0; // the slot byte (+0x28): a byte store
    CTaskSimpleClimb::ms_VaultColModel.AllocateData(6, 0, 0, 0, 0, 0);
    col = CTaskSimpleClimb::ms_VaultColModel.m_pColData;
    col->m_pSpheres[0].Set(0.3f, CVector(0, 1.1f, -0.2f), 0, 0, 0xff);
    col->m_pSpheres[1].Set(0.3f, CVector(0, 1.1f, 0.2f), 1, 1, 0xff);
    col->m_pSpheres[2].Set(0.3f, CVector(0, 1.1f, 0.6f), 2, 2, 0xff);
    col->m_pSpheres[3].Set(0.3f, CVector(0, 0.7f, 0.6f), 3, 3, 0xff);
    col->m_pSpheres[4].Set(0.3f, CVector(0, 0.35f, 0.6f), 4, 4, 0xff);
    col->m_pSpheres[5].Set(0.3f, CVector(0, 0, 0.6f), 5, 5, 0xff);
    CTaskSimpleClimb::ms_VaultColModel.m_boundSphere.Set(1.15f, CVector(0, 0.5f, 0.1f));
    {
        CVector mx, mn;
        mx.x = 0.35f;
        mx.y = 1.3f;
        mx.z = 0.85f;
        mn.x = -0.35f;
        mn.y = -0.35f;
        mn.z = -0.6f;
        CTaskSimpleClimb::ms_VaultColModel.SetBox(&mn, &mx);
    }
    CTaskSimpleClimb::ms_VaultColModel.m_colSlot = 0; // the slot byte (+0x28): a byte store
    CTaskSimpleClimb::ms_FindEdgeColModel.AllocateData(0x10, 0, 0, 0, 0, 0);
    col = CTaskSimpleClimb::ms_FindEdgeColModel.m_pColData;
    col->m_pSpheres[0].Set(0.3f, CVector(0, -0.5f, 0.5f), 0, 0, 0xff);
    col->m_pSpheres[1].Set(0.3f, CVector(0, -0.5f, 0.3f), 1, 1, 0xff);
    col->m_pSpheres[2].Set(0.3f, CVector(0, -0.5f, 0.1f), 2, 2, 0xff);
    col->m_pSpheres[3].Set(0.3f, CVector(0, -0.5f, -0.1f), 3, 3, 0xff);
    col->m_pSpheres[4].Set(0.3f, CVector(0, -0.3f, 0.5f), 4, 4, 0xff);
    col->m_pSpheres[5].Set(0.3f, CVector(0, -0.3f, 0.3f), 5, 5, 0xff);
    col->m_pSpheres[6].Set(0.3f, CVector(0, -0.3f, 0.1f), 6, 6, 0xff);
    col->m_pSpheres[7].Set(0.3f, CVector(0, -0.3f, -0.1f), 7, 7, 0xff);
    col->m_pSpheres[8].Set(0.3f, CVector(0, -0.1f, 0.5f), 8, 8, 0xff);
    col->m_pSpheres[9].Set(0.3f, CVector(0, -0.1f, 0.3f), 9, 9, 0xff);
    col->m_pSpheres[10].Set(0.3f, CVector(0, -0.1f, 0.1f), 10, 10, 0xff);
    col->m_pSpheres[11].Set(0.3f, CVector(0, -0.1f, -0.1f), 0xb, 0xb, 0xff);
    col->m_pSpheres[12].Set(0.3f, CVector(0, 0.1f, 0.5f), 0xc, 0xc, 0xff);
    col->m_pSpheres[13].Set(0.3f, CVector(0, 0.1f, 0.3f), 0xd, 0xd, 0xff);
    col->m_pSpheres[14].Set(0.3f, CVector(0, 0.1f, 0.1f), 0xe, 0xe, 0xff);
    col->m_pSpheres[15].Set(0.3f, CVector(0, 0.1f, -0.1f), 0xf, 0xf, 0xff);
    CTaskSimpleClimb::ms_FindEdgeColModel.m_boundSphere.Set(0.9f, CVector(0, -0.2f, 0.2f));
    {
        CVector mx, mn;
        mx.x = 0.3f;
        mx.y = 0.4f;
        mx.z = 0.8f;
        mn.x = -0.3f;
        mn.y = -0.8f;
        mn.z = -0.4f;
        CTaskSimpleClimb::ms_FindEdgeColModel.SetBox(&mn, &mx);
    }
    CTaskSimpleClimb::ms_FindEdgeColModel.m_colSlot = 0; // the slot byte (+0x28): a byte store
    return true;
}

static inline void ZeroVec(float* p) { p[0] = 0.0f; p[1] = 0.0f; p[2] = 0.0f; }

// 0x6a6d70
CTaskSimpleJetPack::CTaskSimpleJetPack(int* pos, float f, int a, CEntity* handle) {
    CTaskSimpleJetPack* t = this;
    this->m_bIsFinished = 0;
    t->field_9 = 0; // the original clears +0x8..+0xb with one dword store
    t->field_a = 0;
    t->field_b = 0;
    t->m_bSwitchedWeapons = 0;
    ZeroVec(&this->field_30);
    this->m_JetPackClump = 0;
    this->field_3c = 0.0f;
    this->m_Anim = 0;
    ZeroVec(&this->m_TargetPos);
    m_HoverTime = a;
    m_CruiseHeight = f;
    this->field_5c = 0;
    m_TargetEntity = (CEntity*)(intptr_t)handle;
    this->m_ThrustStrafe = 0.0f;
    this->m_ThrustStop = 0;
    this->m_ThrustFwd = 0;
    this->field_14 = 0.0f;
    this->m_LegSwingFwd = 0.0f;
    this->field_1c = 0.0f;
    this->field_20 = 0.0f;
    this->field_24 = 0.0f;
    this->field_28 = 0.0f;
    this->field_2c = 0.0f;
    if (handle) m_TargetEntity->RegisterReference(&m_TargetEntity);
    if (pos) {
        *(CVector*)&m_TargetPos = *(CVector*)pos;
    }
    this->m_ThrusterFX = 0;
    this->field_68 = 0;
}

// 0x6a6e40
int CTaskSimpleJetPack::GetTaskType() { return 1303; }

// unless +0x8 is set, a jet pack pickup (model 0x172, type 5) near the ped; then MakeAbortable
// (priority 1) and +0x10 / +0xd / +0xe cleared

// 0x6a6e50
bool CTaskSimpleJetPack::ProcessAnims(CPed* ped) {
    if (gStreamingInfo[370].loadState != 1) {
        RequestModel(0x172, 8);
    } else if (!this->m_JetPackClump) {
        CBaseModelInfo* obj = gModelInfos[370];
        this->m_JetPackClump = obj->CreateInstance();
        obj->AddRef();
    }
    if (!this->m_JetPackClump)
        return false;
    if (ped->m_nPedFlags & 1) {
        if (ped->IsPlayer())
            ((CPlayerPed*)ped)->SetRealMoveAnim();
    } else {
        CAnimManager::BlendAnimation(ped->m_rwObject, ped->m_animGroup, 3, 4.0f);
        ped->SetMoveState(1);
    }
    return true;
}

// 0x6a6f00
void CTaskSimpleJetPack::DropJetPack(CPed* ped) {
    if (!m_bIsFinished) {
        CVector pos;
        CPickups::CreatePickupCoorsCloseToCoors(PLACEABLE_POS(ped)->x, PLACEABLE_POS(ped)->y, PLACEABLE_POS(ped)->z, &pos.x, &pos.y, &pos.z);
        CPickups::GenerateNewOne(pos, 0x172, 5, 0, 0, true, 0);
    }
    MakeAbortable(ped, 1, 0);
    this->m_ThrustStrafe = 0.0f;
    this->m_ThrustStop = 0;
    this->m_ThrustFwd = 0;
    return;
}

// 0x6a6fd0
void CTaskSimpleJetPack::ApplyRollAndPitch(CPed* ped) {
    bool standing = ped->bIsStanding;
    bool was = ped->bWasStanding;
    if (standing) return;
    if (was) return;
    CAnimBlendFrameData* a = ped->m_apBones[7];
    RtQuat* frame = a->hanimFrame;
    RtQuatRotate(frame, &gAxisZ, (this->m_LegSwingFwd * 180.0) / 3.1415927410125732, rwCOMBINEPOSTCONCAT);
    RtQuatRotate(frame, &gAxisY, (this->field_1c * 180.0) / 3.1415927410125732, rwCOMBINEPOSTCONCAT);
    a = ped->m_apBones[8];
    frame = a->hanimFrame;
    RtQuatRotate(frame, &gAxisZ, (this->m_LegSwingFwd * 180.0) / 3.1415927410125732, rwCOMBINEPOSTCONCAT);
    RtQuatRotate(frame, &gAxisY, (this->field_1c * 180.0) / 3.1415927410125732, rwCOMBINEPOSTCONCAT);
    ped->m_nSecondPedFlags |= 0x4000;
}


// 0x6a70c0
void CTaskSimpleJetPack::DoJetPackEffect(CPed* ped) {
    if (ped->m_rwObject != 0) {
        RwMatrix* iVar5 = &ped->m_rwObject->parent->modelling;
        if (iVar5 != 0) {
            if (this->m_ThrusterFX == 0) {
                CVector init(0.0f, 0.0f, 0.0f);
                CFxSystem* r = gFxManager.CreateFxSystemByName("jetpack", &init, (RwMatrix_fx*)(intptr_t)iVar5, false);
                this->m_ThrusterFX = r;
                if (r != 0) {
                    r->Play();
                    this->m_ThrusterFX->SetLocalParticles(1);
                    this->m_ThrusterFX->CopyParentMatrix();
                    this->m_FxKeyTime = 0;
                }
            }
            if (this->field_68 == 0) {
                CVector init(0.0f, 0.0f, 0.0f);
                CFxSystem* r = gFxManager.CreateFxSystemByName("jetpack", &init, (RwMatrix_fx*)(intptr_t)iVar5, false);
                this->field_68 = r;
                if (r != 0) {
                    r->Play();
                    this->field_68->SetLocalParticles(1);
                    this->field_68->CopyParentMatrix();
                    this->m_FxKeyTime = 0;
                }
            }
        }
    }
    static CVector offset(0.0f, 0.0f, -0.15f); // 0xca6d00 (guard flag 0xca6d0c); the position given to the jet pack effects
    if (this->m_ThrusterFX != 0) {
        this->m_ThrusterFX->SetMatrix((RwMatrix*)RwFrameGetLTM(GetFrameFromName(this->m_JetPackClump, "jetball1")));
        this->m_ThrusterFX->SetOffsetPos(&offset);
    }
    if (this->field_68 != 0) {
        this->field_68->SetMatrix((RwMatrix*)RwFrameGetLTM(GetFrameFromName(this->m_JetPackClump, "jetball2")));
        this->field_68->SetOffsetPos(&offset);
    }
    char c = (this->m_ThrustFwd == 0 && this->m_ThrustStrafe == 0.0f) ? 0 : 1;
    float cf = (float)c;
    float* lean = &this->m_FxKeyTime;
#ifdef GTA_PORT
    // Port: the thruster FX key time moved 0.1 a rendered frame, 0.06 s to full at 165 fps (docs/fps T14). The step
    // is scaled to the 30 fps step (0.1 at 30 fps or slower).
    float fxStep = (float)0.1f * PortK();
#else
#define fxStep (float)0.1f
#endif
    if (cf > *lean) {
        float f = *lean + fxStep;
        *lean = f;
        if (f > 1.0f)
            *lean = 1.0f;
    } else if (cf < *lean) {
        float f = *lean - fxStep;
        *lean = f;
        if (f < 0.0f)
            *lean = 0.0f;
    }
#ifndef GTA_PORT
#undef fxStep
#endif
    if (this->m_ThrusterFX != 0)
        this->m_ThrusterFX->SetConstTime(1, *lean);
    if (this->field_68 != 0)
        this->field_68->SetConstTime(1, *lean);
}

// 0x6a72e0
void CTaskSimpleJetPack::StopFx() {
    if (m_ThrusterFX) {
        m_ThrusterFX->Kill();
        m_ThrusterFX = 0;
    }
    if (field_68) {
        field_68->Kill();
        field_68 = 0;
        return;
    }
}

// 0x6a7310
CTaskComplexStuckInAir::CTaskComplexStuckInAir() {}

// 0x6a7330
int CTaskComplexStuckInAir::GetTaskType() { return 515; }


// 0x6a7350
CTask* CTaskComplexStuckInAir::CreateSubTask(int taskId, CPed* ped) {
    CTask* task = nullptr;
    switch (taskId) {
    case 0xcb:
        ped->m_nPedFlags |= 1;
        task = new CTaskSimpleStandStill(5000, false, false, 8.0f);
        break;
    case 0xd0: {
        CPedStuckChecker& checker = ped->GetIntelligence()->m_pedStuckChecker;
        checker.count = 0;
        checker.state = 0;
        task = new CTaskComplexFallAndGetUp(26, 0, 1000);
        break;
    }
    case 0xd3: {
        ped->m_nPedFlags |= 1;
        CPedStuckChecker& checker = ped->GetIntelligence()->m_pedStuckChecker;
        checker.count = 0;
        checker.state = 0;
        task = new CTaskComplexJump(-1);
        break;
    }
    case 0x38c: {
        ped->m_nPedFlags |= 1;
        CVector offset = 0.5f * ped->m_matrix->up;
        CVector pos = *PLACEABLE_POS(ped) - offset;
        if (rand() & 1)
            pos += 0.5f * ped->m_matrix->right;
        else
            pos -= 0.5f * ped->m_matrix->right;
        task = new CTaskComplexFleePoint(&pos, false, 5.0f, 10000);
        break;
    }
    case 0x516:
        task = nullptr;
        break;
    }
    return task;
}

static inline unsigned short IsPedStuckInAir(CPed* ped) { return ped->GetIntelligence()->m_pedStuckChecker.state; }

// 0x6a75e0
CTask* CTaskComplexStuckInAir::CreateNextSubTask(CPed* pPed) {
    CTask* pNextSubTask = 0;
    switch (m_pSubTask->GetTaskType()) {
        case 0xcb:
            if (!IsPedStuckInAir(pPed)) {
                pNextSubTask = CreateSubTask(0x516, pPed);
            } else if (pPed->m_playerData) {
                pNextSubTask = CreateSubTask(0xcb, pPed);
            } else {
                pNextSubTask = CreateSubTask(0xd3, pPed);
            }
            break;
        case 0xd0:
            if (!IsPedStuckInAir(pPed)) {
                pNextSubTask = CreateSubTask(0x516, pPed);
            } else {
                pNextSubTask = CreateSubTask(0xcb, pPed);
            }
            break;
        case 0xd3:
            if (!IsPedStuckInAir(pPed)) {
                if (pPed->m_playerData)
                    pNextSubTask = CreateSubTask(0x516, pPed);
                else
                    pNextSubTask = CreateSubTask(0x38c, pPed);
            } else {
                pNextSubTask = CreateSubTask(0xcb, pPed);
            }
            break;
        case 0x38c:
            if (!IsPedStuckInAir(pPed)) {
                pNextSubTask = CreateSubTask(0x516, pPed);
            } else {
                pNextSubTask = CreateSubTask(0xcb, pPed);
            }
            break;
    }
    return pNextSubTask;
}

// 0x6a7830
CTask* CTaskComplexStuckInAir::CreateFirstSubTask(CPed* p) {
    CPed* ped = p;
    if ((short)ped->GetIntelligence()->m_pedStuckChecker.state == 2)
        return CreateSubTask(0xd0, ped);
    ped->m_nPedFlags |= 1;
    return CreateSubTask(0xcb, ped);
}

// 0x6a7910
CTask* CTaskComplexStuckInAir::ControlSubTask(CPed* p) {
    CPed* ped = p;
    CTask* ret = m_pSubTask;
    switch (m_pSubTask->GetTaskType()) {
        case 0xd0:
            if (m_pSubTask->GetSubTask() && m_pSubTask->GetSubTask()->GetTaskType() == 0xcf && ((CTaskSimpleFall*)m_pSubTask->GetSubTask())->m_bIsFinished && IsPedStuckInAir(ped))
                ped->m_nPedFlags |= 1;
            break;
        case 0xcb:
            if (!IsPedStuckInAir(ped)) {
                ret = 0;
                break;
            }
            if (ped->m_playerData) {
                CPad* pad = ped->GetPad();
                float x = (float)pad->GetPedWalkLeftRight();
                float y = (float)pad->GetPedWalkUpDown();
                if (fabsf(x) > 0.0f || fabsf(y) > 0.0f) {
                    float a = GetRadianAngleBetweenPoints(0.0f, 0.0f, -x, y);
                    a -= gCamera.Orientation;
                    a = LimitAngle(a);
                    ped->m_fAimingRotation = a;
                }
                if (pad->JumpJustDown())
                    ret = CreateSubTask(0xd3, ped);
            }
            ped->m_nPedFlags = (ped->m_nPedFlags & ~0x200) | 1;
            for (int id = 0x74; id <= 0x79; id++) {
                RwObject* object = ped->m_rwObject;
                CAnimBlendAssociation* a = GetAssociation(object, id);
                if (a && a->blendAmount > 0.0f && a->blendDelta >= 0.0f)
                    a->blendDelta = -8.0f;
            }
            break;
        case 0xd3:
            if (IsPedStuckInAir(ped) && m_pSubTask->GetSubTask()) {
                if (m_pSubTask->GetSubTask()->GetTaskType() != 0xf1) {
                    if (!m_pSubTask->GetSubTask()->GetSubTask())
                        break;
                    if (m_pSubTask->GetSubTask()->GetSubTask()->GetTaskType() != 0xf1)
                        break;
                }
                ret = CreateSubTask(0xcb, ped);
            }
            break;
        case 0x38c:
            if (IsPedStuckInAir(ped)) {
                ret = CreateSubTask(0xcb, ped);
            }
            break;
    }
    if (ret != m_pSubTask)
        m_pSubTask->MakeAbortable(ped, 1, 0);
    return ret;
}

// 0x6a7d60
CTask* CTaskSimpleFall::Clone() { return new CTaskSimpleFall(m_nAnimId, m_nAnimGroup, m_nTotalDownTime); }


// inline here: the Clone below inlines it (0x6a4140 is the out-of-line copy, in TaskFall.cpp)
inline CTaskComplexFallAndStayDown::CTaskComplexFallAndStayDown(int a0, int a1) {
    field_c = a0;
    field_10 = a1;
}

// 0x6a7e50
CTask* CTaskComplexFallAndStayDown::Clone() { return new CTaskComplexFallAndStayDown(field_c, field_10); }

// 0x6a7f40
CTask* CTaskSimpleInAir::Clone() { return new CTaskSimpleInAir(m_bUsingJumpGlide, m_bUsingFallGlide, m_bUsingClimbJump); }

// 0x6a7fc0
CTask* CTaskSimpleLand::Clone() { return new CTaskSimpleLand(m_nAnimId); }

// inline here, as in TaskGetUp.cpp: this unit saw the definition but did not inline it (Clone calls
// the copy at 0x6a47e0); its compiled body emits the vtable and so the deleting dtor 0x6a9230
inline CTaskComplexFallToDeath::CTaskComplexFallToDeath(unsigned char param_2, int* param_3, unsigned char param_4, unsigned char param_5) {
    field_c = param_3[0];
    field_10 = param_3[1];
    field_14 = param_3[2];
    m_nAnimId = -1;
    m_nAnimId1 = -1;
    m_nFallToDeathDir = param_2;
    field_21_b0 = 0;
    field_21_b1 = 0;
    field_21_b2 = 0;
    field_21_b3 = param_4 & 1;
    field_21_b4 = param_5 & 1;
}

// 0x6a8050
CTask* CTaskComplexFallToDeath::Clone() { return new CTaskComplexFallToDeath(m_nFallToDeathDir, &field_c, field_21_b3, field_21_b4); }

// 0x6a80d0
CTask* CTaskSimpleJump::Clone() {
    // the original reads m_bCanClimb as a bool (the header types it char); the cast avoids a setne
    CTaskSimpleJump* r = new CTaskSimpleJump(*(bool*)&m_bCanClimb);
    r->m_bHighJump = m_bHighJump;
    return r;
}

// a vehicle on the ped (not a bike / kind 2, not its own or +0x568, or the +0x128 one it touches every 8th
// frame): no get-up, a damage event (weapon 0x32) instead; else the get-up anim (0x73 when one with flag

// 0x6a81c0
CTask* CTaskSimpleClimb::Clone() { return new CTaskSimpleClimb(m_ClimbEntity, &m_vecHandholdPos.x, m_HandholdHeading, m_SurfaceType, m_HeightForAnim, m_HasToForceClimb); }

// 0x6a8240
CTask* CTaskSimpleJetPack::Clone() { return new CTaskSimpleJetPack((int*)&m_TargetPos, m_CruiseHeight, m_HoverTime, m_TargetEntity); }

// 0x6a82b0
CTask* CTaskComplexStuckInAir::Clone() { return new CTaskComplexStuckInAir(); }

static __forceinline CTask* CreateStandStillTask(CPed* p) {
    p->m_nPedFlags |= 1;
    return new CTaskSimpleStandStill(5000, false, false, 8.0f);
}

static inline int VehBaseType(CVehicle* v) { return v->m_nVehicleType; }
static inline int VehType(CVehicle* v) { return v->m_nVehicleSubType; }
static inline bool VehIsTypeVehicle(CEntity* e) { return (e->m_typeStatus & 7) == 2; }
// 0x6a8370
bool CTaskSimpleGetUp::StartGetUpAnim(CPed* pPed) {
    CVehicle* pOffendingVehicle = (CVehicle*)GetTouchingVehicle(pPed);
    bool bStuckUnderCar = false;
    if (pOffendingVehicle && VehBaseType(pOffendingVehicle) != 9 && VehType(pOffendingVehicle) != 2 &&
        pOffendingVehicle != (CVehicle*)pPed->m_attachedTo &&
        pOffendingVehicle != (CVehicle*)pPed->m_standingOnEntity)
        bStuckUnderCar = true;
    else if (pPed->m_ignoredCollisionEntity && VehIsTypeVehicle(pPed->m_ignoredCollisionEntity) &&
             VehBaseType((CVehicle*)pPed->m_ignoredCollisionEntity) != 9 &&
             VehType((CVehicle*)pPed->m_ignoredCollisionEntity) != 2 &&
             IsVehiclePointerValid((CVehicle*)pPed->m_ignoredCollisionEntity)) {
        if (((CTimer::m_FrameCounter + pPed->m_randomSeed + 5) & 7) == 0) {
            int nVehModel = pPed->m_ignoredCollisionEntity->m_modelIndex;
            int nPedModel = pPed->m_modelIndex;
            CColModel* pVehColModel = gModelInfos[nVehModel]->m_pColModel;
            CColModel* pPedColModel = gModelInfos[nPedModel]->m_pColModel;
            CMatrix* pPedMatrix = pPed->m_matrix;
            if (ProcessColModels(pPedMatrix, pPedColModel, pPed->m_ignoredCollisionEntity->GetMatrix(),
                                 pVehColModel, aTempPedColPts, 0, 0, false) > 0)
                bStuckUnderCar = true;
        } else
            bStuckUnderCar = true;
    }

    if (bStuckUnderCar) {
        pPed->m_nFourthPedFlags |= 8;
        float fDamage = 0.0f;
        if (pPed->IsPlayer())
            fDamage = CTimer::GetTimeStep();
        else {
            if (CPad::GetPad(0)->DisablePlayerControls)
                fDamage = 1000.0f;
        }
        if (fDamage > 0.0f) {
            CDamageCalc damageResponseCalculator(pOffendingVehicle, fDamage, 0x32, 3, false);
            CEventDamage event(pOffendingVehicle, gTimeMs, 0x32, 3, 0, false,
                               (bool)((pPed->m_nPedFlags >> 8) & 1));
            if (event.AffectsPed(pPed))
                damageResponseCalculator.ComputeDamageResponse(pPed, &event.response, true);
            else
                event.response.field_a = 1;
            pPed->GetIntelligence()->GetEventGroup()->Add(&event, false);
        }
        return false;
    } else {
        pPed->m_ignoredCollisionEntity = 0;
    }

    CAnimBlendAssociation* pFallAnim = FirstAssocWithFlag(pPed->m_rwObject, 0x800);
    if (pFallAnim)
        field_c = CAnimManager::BlendAnimation(pPed->m_rwObject, 0, 0x73, 1000.0f);
    else
        field_c = CAnimManager::BlendAnimation(pPed->m_rwObject, 0, 0x70, 1000.0f);
    field_c->SetFinishCallback(FinishAnimGetUpCB, this);
    pPed->SetPedState(1);
    return true;
}


// 0x6a8620 target: ??_GCTaskSimpleFall@@UAEPAXI@Z
// Deleting dtor: the header's inline ~CTaskSimpleFall inlined; this object has the vtable through Clone's `new`

// 0x6a8690
bool CTaskSimpleFall::StartAnim(CPed* pPed) {
    if (pPed->m_attachedTo)
        return false;
    if (m_nAnimId == 0xbf) {
        m_pAnim = GetAssociation(pPed->m_rwObject, 0x69);
        if (!m_pAnim)
            m_pAnim = GetAssociation(pPed->m_rwObject, 0x6a);
        if (m_pAnim)
            m_pAnim->SetFinishCallback(FinishFallAnimCB, this);
    } else {
        m_pAnim = GetAssociation(pPed->m_rwObject, m_nAnimId);
        if (m_pAnim) {
            m_pAnim->SetCurrentTime(0.0f);
            m_pAnim->blendAmount = 0.0f;
            m_pAnim->blendDelta = 8.0f;
            m_pAnim->flags |= 5;
            m_pAnim->flags &= 0xfff7;
            m_pAnim->SetFinishCallback(FinishFallAnimCB, this);
            return true;
        }
        m_pAnim = CAnimManager::BlendAnimation(pPed->m_rwObject, m_nAnimGroup, m_nAnimId, 8.0f);
        m_pAnim->flags |= 4;
        m_pAnim->flags &= 0xfff7;
        m_pAnim->SetFinishCallback(FinishFallAnimCB, this);
        if (m_nAnimId == 0x6a)
            m_pAnim->SetCurrentTime(0.4f);
    }
    return true;
}

// 0x6a87c0 target: ??_GCTaskComplexFallAndGetUp@@UAEPAXI@Z

static inline CTask* CreateSubTaskFallGetUp(CTaskComplexFallAndGetUp* t, int type) {
    CTask* p = 0;
    switch (type) {
        case 0xcf:
            p = new CTaskSimpleFall(t->m_nFallAnimId, t->m_nFallAnimGroup, t->m_nFallDownTime);
            break;
        case 0xcd:
            p = new CTaskSimpleGetUp();
            break;
        case 0x516:
            p = 0;
            break;
    }
    return p;
}

// 0x6a87f0
CTask* CTaskComplexFallAndGetUp::CreateNextSubTask(CPed* p) {
    CTask* next = 0;
    switch (m_pSubTask->GetTaskType()) {
        case 0xcf:
            next = CreateSubTaskFallGetUp(this, 0xcd);
            break;
        case 0xcd:
            next = CreateSubTaskFallGetUp(this, 0x516);
            break;
    }
    return next;
}

// 0x6a8880 target: ??_GCTaskComplexFallAndStayDown@@UAEPAXI@Z

// 0x6a88b0
CTask* CTaskComplexFallAndStayDown::CreateNextSubTask(CPed* p0) {
    m_pSubTask->GetTaskType();
    return 0;
}

// 0x6a88c0 target: ??_GCTaskComplexInAirAndLand@@UAEPAXI@Z

// 0x6a88f0
CTask* CTaskComplexInAirAndLand::CreateFirstSubTask(CPed* ped) {
    return new CTaskSimpleInAir(m_bUsingJumpGlide != 0, m_bUsingFallGlide != 0, 0);
}

// 0x6a8970
CTask* CTaskComplexInAirAndLand::CreateNextSubTask(CPed* p) {
    CPed* ped = p;
    // The two noise events use the same zero-vector slot. Each constructor copies it.
    CVector zero;
    CTask* t = 0;
    switch (m_pSubTask->GetTaskType()) {
        case 241: {
            if (m_bUsingFallGlide) {
                CAnimBlendAssociation* anim = ((CTaskSimpleInAir*)m_pSubTask)->m_pAnim;
                if (anim) {
                    anim->flags |= 4;
                    anim->blendDelta = -8.0f;
                    anim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
                    ((CTaskSimpleInAir*)m_pSubTask)->m_pAnim = 0;
                }
                if (ped->m_vecMoveSpeed.z < -0.1f)
                    t = new CTaskSimpleLand(0x1a);
                else
                    t = new CTaskSimpleLand(-1);
                break;
            }
            CTaskSimpleInAir* air = (CTaskSimpleInAir*)m_pSubTask;
            if (air->m_pAnim && air->m_pAnim->animId == 0x78) {
                if (air->m_fMinZSpeed < -0.4f)
                    t = new CTaskSimpleFall(0x1a, 0, 700); // anim 0x1a, group 0, 700 ms down (0x6a8aca: push 0x2bc, push edi = 0, push 0x1a)
                else
                    t = new CTaskSimpleLand(0x7b);
                ped->m_audio.AddAudioEvent(0x3b, 0.0f, 1.0f, 0, 0, 0, 0);
                CPlayerPedData* pd = ped->GetPlayerData();
                if (pd) {
                    float v = 60.0f;
                    if (pd->m_pPedClothesDesc->HasBalaclava())
                        v = 75.0f;
                    zero.Set(0.0f, 0.0f, 0.0f);
                    CEventSoundQuiet ev(ped, v, -1, &zero);
                    GetEventGlobalGroup()->Add((CEvent*)(&ev), 0);
                }
                break;
            }
            if (ped->IsPlayer()) {
                CPad* pad = ped->GetPad();
                CAnimBlendAssociation* anim = ((CTaskSimpleInAir*)m_pSubTask)->m_pAnim;
                if (anim && anim->animId == 9)
                    t = new CTaskSimpleLand(10);
                else if (ped->GetPlayerData()->m_fMoveBlendRatio > 1.5f && pad && (0.0f != (float)pad->GetPedWalkLeftRight() || 0.0f != (float)pad->GetPedWalkUpDown()))
                    t = new CTaskSimpleLand(0x77);
                else
                    t = new CTaskSimpleLand(0x7a);
            } else {
                t = new CTaskSimpleLand(0x7a);
            }
            ped->m_audio.AddAudioEvent(0x3a, 0.0f, 1.0f, 0, 0, 0, 0);
            CPlayerPedData* pd = ped->GetPlayerData();
            if (pd) {
                float v = 55.0f;
                if (pd->m_pPedClothesDesc->HasBalaclava())
                    v = 70.0f;
                zero.Set(0.0f, 0.0f, 0.0f);
                CEventSoundQuiet ev(ped, v, -1, &zero);
                GetEventGlobalGroup()->Add((CEvent*)(&ev), 0);
            }
            break;
        }
        case 207:
            t = new CTaskSimpleGetUp();
            break;
        // Explicit entries in the Steam jump table at 0x6a8e30.
        case 0xcd:
        case 0xf2:
        case 0xfe:
            t = nullptr;
            break;
    }
    return t;
}

// CEntity* HasPedFoundEdge() const { return m_pClimbEnt; } (inlined)
static inline CEntity* HasPedFoundEdge(CTaskSimpleInAir* a) { return a->m_pClimbEntity; }

// 0x6a8e70
CTask* CTaskComplexInAirAndLand::ControlSubTask(CPed* p) {
    CTask* sub = m_pSubTask;
    if (m_bUsingFallGlide || !sub || sub->GetTaskType() != 241)
        return sub;
    CTaskSimpleInAir* air = (CTaskSimpleInAir*)m_pSubTask;
    if (m_bInvalidClimb || !HasPedFoundEdge(air))
        return sub;
    CPed* ped = p;
    unsigned char how = 1;
    CVector* pos = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    if (air->field_10 - pos->z < CTaskSimpleClimb::ms_fMinForStretchGrab - 0.3f)
        how = 2;
    return new CTaskSimpleClimb(HasPedFoundEdge(air), &air->field_8, air->m_fAngle, air->m_nSurfaceType, how, 0);
}

static inline void SetHeadingInline(CPed* ped, float heading) { // CPlaceable::SetHeading (0x440a80) inlined
    if (ped->m_matrix)
        ped->m_matrix->SetRotateZOnly(heading);
    else
        ped->m_placement.heading = heading;
}

// 0x6a9080
bool CTaskSimpleLand::ProcessPed(CPed* p) {
    CPed* ped = p;
    if (m_nFlags & 1) {
        ped->m_nPedFlags &= ~0x400;
        if (!(m_nFlags & 2)) {
            int ids[3];
            ids[0] = 0;
            ids[1] = 1;
            ids[2] = 2;
            for (int i = 0; i < 3; i++) {
                m_pAnim = GetAssociation(ped->m_rwObject, ids[i]);
                if (m_pAnim)
                    m_pAnim->SetCurrentTime(0.0f);
            }
            m_pAnim = 0;
        }
        return true;
    }
    if (!m_pAnim && !(m_nFlags & 2)) {
        m_pAnim = CAnimManager::BlendAnimation(ped->m_rwObject, 0, m_nAnimId, 100.0f);
        m_pAnim->SetFinishCallback(FinishAnimLandCB, this);
    }
    if (m_nFlags & 4) {
        if (ped->m_matrix->at.z != 1.0f || ped->m_vecTurnSpeed.x != 0.0f || ped->m_vecTurnSpeed.y != 0.0f || ped->m_vecTurnSpeed.z != 0.0f) {
            CVector zero;
            zero.x = 0.0f;
            zero.y = 0.0f;
            zero.z = 0.0f;
            *(CVector*)(&ped->m_vecTurnSpeed.x) = zero;
            SetHeadingInline(ped, ped->m_fCurrentRotation);
        }
        ped->m_nPedFlags |= 0x400;
        if (ped->IsPlayer()) {
            CPad* pad = ped->GetPad();
            if (ped->m_nMoveState == 7 && pad->GetSprint())
                m_pAnim->speed = 2.0f;
            if (m_nAnimId != 10) {
                float speed = m_pAnim->speed;
                m_pAnim->speed = speed * GetStatModifier(2);
            }
        }
        m_nFlags &= ~4;
        if (m_nFlags & 2)
            m_nFlags |= 1;
    }
    return false;
}


// 0x6a9230 target: ??_GCTaskComplexFallToDeath@@UAEPAXI@Z

// sic: the original returns bool in al; the header says void and the
// caller ignores it). Draft: the 0x5831a0 / 0x5b3320 / 0x4259e0 argument lists are guessed.

// 0x6a92e0
bool CTaskSimpleJump::CheckIfJumpBlocked(CPed* pPed) {
    if (pPed->GetIsStuck() || pPed->GetIntelligence()->GetEventHandler()->GetCurrentEventType() == 0x5d)
        return false;
    CColData* pColData = gModelInfos[pPed->m_modelIndex]->m_pColModel->m_pColData;

    CVector vecTemp = PositionRef(pPed) + 0.25f * pPed->GetMatrixRef().up;
    vecTemp.z += pColData->m_pSpheres[2].m_center.z + 0.25f;
    field_22 = TestSphereAgainstWorld(vecTemp, 0.25f, 0, true, true, false, true, false, false) != 0;

    vecTemp = PositionRef(pPed);
    CVector vecTestPos(0.0f, 0.0f, 0.75f);
    {
        CVector vecOut;
        vecTestPos = *MultiplyMatrixWithVector(&vecOut, pPed->m_matrix, &vecTestPos);
    }
    pPed->SetPosnV(&vecTestPos);

    for (int i = 0; i < pColData->m_nNumSpheres; i++)
        pColData->m_pSpheres[i].m_radius = 0.3f;

    if (pPed->TestCollision(false))
        field_21 = true;

    // Test through a reference so MSVC reloads the matrix for the first store at 0x6a9456.
    CMatrixLink* const& matrix = pPed->m_matrix;
    if (matrix) {
        pPed->m_matrix->pos.x = vecTemp.x;
        pPed->m_matrix->pos.y = vecTemp.y;
        pPed->m_matrix->pos.z = vecTemp.z;
    } else {
        pPed->m_placement.x = vecTemp.x;
        pPed->m_placement.y = vecTemp.y;
        pPed->m_placement.z = vecTemp.z;
    }

    for (int i = 0; i < pColData->m_nNumSpheres; i++)
        pColData->m_pSpheres[i].m_radius = 0.35f;
    return field_21;
}

// ---- 0x6a9c80..0x6aadd0 (draft): callees, globals. Types are guesses from the draft. ----
// the sector index of a world coordinate
static inline int ClampSector(int v) {
    int r = v > 0 ? v : 0;
    if (r >= 0x77) r = 0x77;
    return r;
}
static inline int SectorOf(double v) { return (int)floorf((float)(v / 50.0 + 60.0)); }

// Scans one sector list (list->first = {entity, next} nodes) for an entity the ped's probe model touches
// (the probe is CTaskSimpleClimb::ms_ClimbColModel, or ca6c70 for wantC, ca6ca0 for wantA). wantC / wantA: return the first
// entity touched. Otherwise the contact is turned into outPos / *outHeading / *outKind (found = the entity)
// and 1 is returned when the contact is a blocking one (the ped's own piece 0..3, 4, 0xa, see below).

// 0x6a94c0
bool CTaskSimpleJump::StartLaunchAnim(CPed* ped) {
    CPed* p = ped;
    m_pAnim = GetAssociation(p->m_rwObject, 0x74);
    if (m_pAnim != 0) return false;
    m_pAnim = GetAssociation(p->m_rwObject, 0x75);
    if (m_pAnim != 0) return false;
    if (gSurfaceInfos.IsSteepSlope(p->m_nContactSurface)) {
        CMatrixLink* v = p->m_matrix;
        float dot = DotProduct(v->up, p->m_surfaceNormal);
        if (dot < 0.0f) {
            p->m_pedIK.m_flags |= 8;
            return false;
        }
    } else if (p->IsPlayer()) {
        CMatrixLink* v = p->m_matrix;
        if (!IsPlayerAllowedToGoInThisDirection(p, v->up, 5.0f)) {
            p->m_pedIK.m_flags |= 8;
            return false;
        }
    }
    CAnimBlendAssociation* a = GetAssociation(p->m_rwObject, 2);
    if (!a || a->blendAmount < 0.3f)
        a = GetAssociation(p->m_rwObject, 1);
    if (!a || a->blendAmount < 0.3f)
        a = GetAssociation(p->m_rwObject, 0);
    bool high = false;
    if (a && a->blendAmount > 0.3f) {
        float f = a->currentTime / a->hier->totalTime;
        f += (float)0.367000013589859;
        if (f > 1.0f) f -= 1.0f;
        if (!(f < 0.5f)) high = true;
    }
    if (!high)
        m_pAnim = CAnimManager::BlendAnimation(p->m_rwObject, 0, 0x74, 8.0f);
    else
        m_pAnim = CAnimManager::BlendAnimation(p->m_rwObject, 0, 0x75, 8.0f);
    if (p->m_playerData != 0) {
        float speed = GetStatModifier(2);
        m_pAnim->speed = speed;
    }
    m_pAnim->SetFinishCallback(FinishAnimLaunchCB, this);
    p->m_fAimingRotation = p->m_fCurrentRotation;
    return true;
}

// 0x6a96b0 target: ??_GCTaskComplexJump@@UAEPAXI@Z

static inline CEntity* JumpHasPedFoundEdge(CTaskSimpleJump* t) { return t->m_pClimbEntity; }
static inline bool JumpHasPedJumped(CTaskSimpleJump* t) { return t->field_23 != 0; }
static inline bool JumpHasPedHitHead(CTaskSimpleJump* t) { return t->field_21 != 0; }

// 0x6a96e0
CTask* CTaskComplexJump::CreateSubTask(int ev, CPed* pPed) {
    CTask* pSubTask = 0;
    switch (ev) {
        case 0xd2: {
            pSubTask = new CTaskSimpleJump(m_ForceClimb == 1);
            if (m_UsePlayerLaunchForce != 0 || IsInPedGroup(pPed))
                ((CTaskSimpleJump*)pSubTask)->m_bHighJump = 1;
            break;
        }
        case 0xf0: {
            pSubTask = new CTaskComplexInAirAndLand(true, false);
            if (m_pSubTask && m_pSubTask->GetTaskType() == 0xfe && ((CTaskSimpleClimb*)m_pSubTask)->field_c != 0)
                ((CTaskComplexInAirAndLand*)pSubTask)->m_bInvalidClimb = 1;
            break;
        }
        case 500:
            pSubTask = new CTaskSimpleHitHead();
            break;
        case 0xfe:
            if (m_pSubTask && m_pSubTask->GetTaskType() == 0xd2) {
                CTaskSimpleJump* pTaskJump = (CTaskSimpleJump*)m_pSubTask;
                unsigned char nHeight = 1;
                if (pTaskJump->climb_pos.z - PLACEABLE_POS(pPed)->z < CTaskSimpleClimb::ms_fMinForStretchGrab)
                    nHeight = 2;
                bool bForceClimb = m_ForceClimb == 1;
                pSubTask = new CTaskSimpleClimb(JumpHasPedFoundEdge(pTaskJump), &pTaskJump->climb_pos.x,
                                                pTaskJump->climb_angle, (unsigned char)pTaskJump->climb_surface,
                                                nHeight, bForceClimb);
            } else
                pSubTask = new CTaskComplexInAirAndLand(true, false);
            break;
        case 0x516:
            pPed->m_nPedFlags &= ~0x200u;
            pSubTask = 0;
            break;
    }
    return pSubTask;
}

// 0x6a9960 target: ??_GCTaskSimpleClimb@@UAEPAXI@Z
// Deleting dtor: compiler-generated from ~CTaskSimpleClimb; no body here

// 0x6a99f0
void CTaskSimpleClimb::StartAnim(CPed* pPed) {
    switch (m_HeightForAnim) {
        case 1: // CLIMB_GRAB
            if (m_Anim) {
                m_Anim->SetDeleteCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
                m_Anim = CAnimManager::BlendAnimation(pPed->m_rwObject, 0, 0x81, 4.0f);
            } else {
                m_Anim = CAnimManager::BlendAnimation(pPed->m_rwObject, 0, 0x80, 8.0f);
            }
            m_HeightForPos = 1;
            m_HasToChangeAnimation = 0;
            m_HasToChangePosition = 0;
            break;
        case 2: // CLIMB_PULLUP
            if (m_HeightForPos == 0) {
                m_HeightForAnim = 3;
                m_HeightForPos = 3;
                m_Anim = CAnimManager::BlendAnimation(pPed->m_rwObject, 0, 0x83, 4.0f);
                m_Anim->flags &= 0xfffe;
                m_HasToChangeAnimation = 0;
                m_HasToChangePosition = 0;
            } else {
                if (m_Anim)
                    m_Anim->SetDeleteCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
                m_Anim = CAnimManager::BlendAnimation(pPed->m_rwObject, 0, 0x82, 1000.0f);
                _ReadWriteBarrier();
                m_HeightForPos = 2;
                m_HasToChangeAnimation = 0;
                m_HasToChangePosition = 0;
            }
            break;
        case 3: // CLIMB_STANDUP
            if (m_Anim)
                m_Anim->SetDeleteCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
            m_Anim = CAnimManager::BlendAnimation(pPed->m_rwObject, 0, 0x83, 1000.0f);
            m_HasToChangeAnimation = 0;
            m_HasToChangePosition = 1;
            break;
        case 5: // CLIMB_VAULT
            if (m_Anim)
                m_Anim->SetDeleteCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
            if (m_Anim && m_Anim->animId == 0x83)
                m_Anim = CAnimManager::BlendAnimation(pPed->m_rwObject, 0, 0x85, 16.0f);
            else
                m_Anim = CAnimManager::BlendAnimation(pPed->m_rwObject, 0, 0x85, 1000.0f);
            m_HasToChangeAnimation = 0;
            m_HasToChangePosition = 1;
            break;
        case 4: // CLIMB_FINISHED
        case 6: // CLIMB_FINISHED_V
            CAnimManager::BlendAnimation(pPed->m_rwObject, pPed->m_animGroup, 3, 1000.0f);
            pPed->SetMoveState(1);
            pPed->SetMoveAnim();
            if (pPed->m_playerData)
                pPed->m_playerData->m_fMoveBlendRatio = 0.0f;
            if (m_Anim)
                m_Anim->SetDeleteCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
            CAnimBlendAssociation* pa = m_HeightForAnim == 6
                ? CAnimManager::BlendAnimation(pPed->m_rwObject, 0, 0x86, 1000.0f)
                : CAnimManager::BlendAnimation(pPed->m_rwObject, 0, 0x84, 1000.0f);
            m_HasToChangeAnimation = 0;
            m_HasToChangePosition = 1;
            m_Anim = pa;
            break;
    }
    if (m_Anim) {
        m_Anim->SetDeleteCallback((void (*)(CAnimBlendAssociation*, void*))DeleteAnimClimbCB, this);
        if (pPed->m_playerData && (m_Anim->flags & 1)) {
            short id = m_Anim->animId;
            if (id == 0x82 || id == 0x83 || id == 0x85) {
                float speed = GetStatModifier(1);
                m_Anim->speed = speed;
            }
        }
    }
}

// the jet pack clump (+0x40) at the ped's bone 3 (offset, turned 90 degrees), its jet balls leaning by the
// heading change (clamped to 0.2 rad, scaled by 10), rendered; then 0x6a70c0; without a clump or when
// finished (+0x8) the two fx systems (+0x64, +0x68) are killed; +0x3c keeps the heading
// behavioural (the original inlines both jet balls)

// Called once per sector list by ScanToGrab, with the static CMatrix matTestForEdge
// 0x6a9c80
CEntity* CTaskSimpleClimb_ScanToGrabSectorList(CPtrList* list, CPed* ped, CVector* outPos, float* outHeading, unsigned char* outKind,
                     char wantB, char wantC, char wantA) {
    static CMatrix mat; // 0xca6d10 (guard 0xca6d58 bit 1, atexit dtor 0x89de00)
    CEntity* found = 0;
    bool swimming = ped->m_intelligence->GetTaskSwim() != 0;
    int skill = 0;
    if (ped->m_playerData != 0 && ped->m_intelligence->GetTaskSwim() == 0)
        skill = (int)GetStatModifier(0);
    CColModel* base = &CTaskSimpleClimb::ms_ClimbColModel;
    if (wantC) base = &CTaskSimpleClimb::ms_StandupColModel;
    else if (wantA) base = &CTaskSimpleClimb::ms_VaultColModel;
    CVector t;
    CVector centre = *MultiplyMatrixWithVector(&t, ped->m_matrix, &base->m_boundSphere.m_center);
    float radius = base->m_boundSphere.m_radius;
    CColPoint* cp = gSharedTempColPoints;
    for (CPtrNode* node = list->head; node;) {
        CEntity* e = (CEntity*)node->item;
        node = node->next;
        if (e->m_ScanCode == gScanCode) continue;
        e->m_ScanCode = gScanCode;
        if (!(e->m_flags & 1)) continue;
        int kind = e->m_type;
        bool probe = false;
        if (kind == 1) {
            probe = true;
        } else {
            unsigned phys = ((CPhysical*)e)->m_physicalFlags;
            if (kind == 4 && ((e->m_flags & 4) || (e->m_flags & 0x40000) || (phys & 4)) && !(phys & 0x40))
                probe = true; // a type 4 that is not a probe candidate falls to the type 2 test and is skipped
            else if (kind == 2) {
                CVehicle* v = (CVehicle*)e;
                // the vehicle kind 5 only while the ped swims, 6 only when it hardly moves
                if (wantC || wantA || (swimming && v->m_nVehicleSubType == 5) ||
                    (v->m_nVehicleSubType == 6 && v->m_vecMoveSpeed.Magnitude() < 0.1f))
                    probe = true;
            }
        }
        if (!probe) continue;
        CVector bc;
        CVector* ep = e->GetBoundCentre(&bc);
        float dx = centre.x - ep->x;
        float dy = centre.y - ep->y;
        float dz = centre.z - ep->z;
        float dist = sqrtf(dx * dx + dy * dy + dz * dz);
        if (gModelInfos[e->m_modelIndex]->m_pColModel->m_boundSphere.m_radius + radius <= dist) continue;
        short saved = -1;
        short* spheres = 0;
        if (kind == 2 && ((CVehicle*)e)->m_nVehicleSubType == 5) {
            // the vehicle's own col data: its first word (the sphere count) is zeroed for the test
            spheres = (short*)e->GetColModel()->m_pColData->field_0;
            saved = *spheres;
            spheres = (short*)e->GetColModel()->m_pColData->field_0;
            *spheres = 0;
        }
        if (!e->m_matrix) {
            e->AllocateMatrix();
            e->m_placement.UpdateMatrix(e->m_matrix);
        }
        int ret = 0; // 0 keep scanning, 1 return 1, 2 return the entity
        if (ProcessColModels(ped->m_matrix, base, e->m_matrix, e->GetColModel(), gSharedTempColPoints, 0, 0, false) > 0) {
            if (wantC || wantA) {
                ret = 2;
            } else {
                CVector d;
                d.x = cp->point.x - outPos->x;
                d.y = cp->point.y - outPos->y;
                d.z = cp->point.z - outPos->z;
                unsigned char piece = cp->field_21; // the ped's probe sphere that touched
                bool chain = false;                 // the blocking-piece test (6aa336)
                bool accept = false;
                if (piece == 0 || piece == 1 || piece == 2 || piece == 3) {
                    ret = 1;
                } else {
                    if (!(outPos->z < cp->point.z)) {
                        CMatrixLink* pm = ped->m_matrix;
                        float dot = pm->up.y * d.y + pm->up.x * d.x + pm->up.z * d.z;
                        if (!(dot < 0.0f)) chain = true;
                    }
                    if (!chain) {
                        if (!gSurfaceInfos.CanClimb(cp->surfaceB) || piece == 4 || piece == 0xa || piece == 0x10) {
                            chain = true;
                        } else if (wantB && skill < 1) {
                            accept = true;
                        } else if (piece == 5 || piece == 0xb || piece == 0x11) {
                            chain = true;
                        } else if (skill < 1 || (wantB && skill < 2)) {
                            accept = true;
                        } else if (piece == 6 || piece == 0xc || piece == 0x12) {
                            chain = true;
                        } else {
                            accept = true;
                        }
                    }
                    if (chain) {
                        if (piece == 0 || piece == 1 || piece == 2 || piece == 3 || piece == 4 || piece == 0xa) ret = 1;
                    } else if (accept) {
                        CVector n = cp->normal;
                        if (n.x > 0.05f || n.x < -0.05f || n.y > 0.05f || n.y < -0.05f) {
                            CVector* pp = ped->GetPosition();
                            float px = cp->point.x - pp->x;
                            float py = cp->point.y - pp->y;
                            float dot = n.y * py + n.x * px + 0.0 * n.z;
                            if (dot < 0.0f) {
                                n.x = n.x * -1.0;
                                n.y = n.y * -1.0;
                                n.z = n.z * -1.0;
                            }
                            if (DotProduct(ped->m_matrix->up, n) > 0.3f) {
                                *outPos = cp->point;
                                *outHeading = atan2(-n.x, n.y);
                                *outKind = cp->surfaceB;
                                found = e;
                            }
                        } else {
                            *outPos = cp->point; // a floor: the ped's heading stays
                            *outHeading = ped->m_fCurrentRotation;
                            *outKind = cp->surfaceB;
                            found = e;
                        }
                        // the same contact once more with the probe moved to the contact point (ca6cd0)
                        mat = *ped->m_matrix;
                        mat.SetTranslationFromVector(&cp->point);
                        if (ProcessColModels(&mat, &CTaskSimpleClimb::ms_FindEdgeColModel, e->GetMatrix(), e->GetColModel(), gSharedTempColPoints, 0, 0, false) > 0) {
                            n = cp->normal;
                            if (n.x > 0.05f || n.x < -0.05f || n.y > 0.05f || n.y < -0.05f) {
                                CVector* pp = ped->GetPosition();
                                float px = cp->point.x - pp->x;
                                float py = cp->point.y - pp->y;
                                float dot = n.y * py + n.x * px + 0.0 * n.z;
                                if (dot < 0.0f) {
                                    n.x = n.x * -1.0;
                                    n.y = n.y * -1.0;
                                    n.z = n.z * -1.0;
                                }
                                if (DotProduct(ped->m_matrix->up, n) > 0.3f) {
                                    *outPos = cp->point;
                                    *outHeading = atan2(-n.x, n.y);
                                    *outKind = cp->surfaceB;
                                    found = e;
                                }
                            } else {
                                *outPos = cp->point; // heading and found are left alone
                                *outKind = cp->surfaceB;
                            }
                        }
                    }
                }
            }
        }
        if (kind == 2 && saved > -1) *(short*)e->GetColModel()->m_pColData->field_0 = saved;
        if (ret == 1) return (CEntity*)1; // sic: the original returns the integer 1 in eax for a blocking contact; the caller compares the result with 1
        if (ret == 2) return e;
    }
    return found;
}

// 0x6aa3f0
CTaskSimpleJetPack::~CTaskSimpleJetPack() {
    if (this->m_JetPackClump) {
        GetClumpModelInfo((RpClump*)this->m_JetPackClump)->RemoveRef();
        RpAtomic* atomic = (RpAtomic*)GetFirstAtomic(this->m_JetPackClump);
        if (atomic) {
            RpGeometry* geometry = atomic->geometry;
            RpSkin* skin = RpSkinGeometryGetSkin(geometry);
            bool skinned = skin != 0;
            if (skinned)
                RpClumpForAllAtomics((RpClump*)this->m_JetPackClump, AtomicRemoveAnimFromSkin, 0);
        }
        RpClumpDestroy((RpClump*)this->m_JetPackClump);
        this->m_JetPackClump = 0;
    }
    if (m_ThrusterFX) {
        m_ThrusterFX->Kill();
        m_ThrusterFX = 0;
    }
    if (field_68) {
        field_68->Kill();
        field_68 = 0;
    }
    if (m_TargetEntity)
        m_TargetEntity->CleanUpOldReference(&m_TargetEntity);
}

// MakeAbortable (slot 6): ev is an event; the checks decide whether the jet pack task yields to it

// 0x6aa4d0
bool CTaskSimpleJetPack::MakeAbortable(CPed* p, int, CEvent* ev) {
    CPed* ped = p;
    CEvent* c = ev;
    CTaskSimpleJetPack* t = this;
    if (c) {
        if (c->GetEventType() == 9) {
            if (ped->m_fHealth > 0.0f ||
                (!(ped->m_nPedFlags & 1) && !(ped->m_physicalFlags & 0x100)))
                return false;
        }
        if (ped->IsPlayer() && c->GetEventType() == 0x3a)
            return true;
        if (c->GetEventPriority() < 0x3f)
            return false;
    }
    if (t->m_bSwitchedWeapons && ped->IsPlayer()) {
        ped->RestoreSavedWeapon();
        t->m_bSwitchedWeapons = 0;
    }
    t->m_bIsFinished = 1;
    if (t->m_ThrusterFX) {
        t->m_ThrusterFX->Kill();
        t->m_ThrusterFX = 0;
    }
    if (t->field_68) {
        t->field_68->Kill();
        t->field_68 = 0;
    }
    ped->m_audio.TurnOffJetPack();
    return true;
}

// Pad stick, weapon, drops the jetpack on exit vehicle; called before ProcessThrust in ProcessPed
// 0x6aa5a0
void CTaskSimpleJetPack::ProcessControlInput(CPed* pPed) {
    CPed* p = pPed;
    CPad* pPad = p->GetPad();
    int nWeaponType = p->m_weapons[p->m_currentWeaponSlot].type;
    unsigned char nSkill = p->GetCurrentWeaponSkill();
    CWeaponInfo* pWeaponInfo = GetWeaponInfo(nWeaponType, nSkill);
    if (pWeaponInfo->fireType == 1 && ((pWeaponInfo->flags >> 1) & 1) != 0) {
        CTask* pTask = p->m_intelligence->m_TaskMgr.primary[4];
        if (pTask != 0 && pTask->GetTaskType() == 0)
            ((CTaskSimplePlayerOnFoot*)pTask)->ProcessPlayerWeapon(p);
    }
    if ((p->m_nPedFlags & 1) != 0 && p->m_nMoveState < 4 && pPad->GetExitVehicle()) {
        DropJetPack(p);
        return;
    }
    float fStickX = (float)pPad->GetPedWalkLeftRight();
    float fStickY = (float)pPad->GetPedWalkUpDown();
    float fMoveMag = sqrtf(fStickY * fStickY + fStickX * fStickX) / 60.0f;

    if (gUseMouse3rdPerson != 0 && (p->m_nPedFlags & 1) == 0) {
        float lx = fStickX / 128.0f;
        float ly = fStickY / 128.0f;
        CVector vecFront = gCamera.m_cams[gCamera.m_nActiveCam].m_vecFront;
        if (gCamera.GetLookDirection() != 3) {
            vecFront.x *= -1.0f;
            vecFront.y *= -1.0f;
        }
        p->m_fAimingRotation = (float)atan2(-(double)vecFront.x, (double)vecFront.y);
        float fAngleRate = powf(JETPACK_ANGLE_RATE, CTimer::GetTimeStep());
        this->field_14 = fAngleRate * this->field_14 + (1.0f - fAngleRate) * ly * CTaskSimpleJetPack::THRUST_MAX_ANGLE;
        if (lx < 0.0f)
            this->m_ThrustStrafe = MaxF(-1.0f, this->m_ThrustStrafe - 0.1f * CTimer::GetTimeStep());
        else if (lx > 0.0f)
            this->m_ThrustStrafe = MinF(1.0f, this->m_ThrustStrafe + 0.1f * CTimer::GetTimeStep());
        else if (this->m_ThrustStrafe > 0.0f)
            this->m_ThrustStrafe = MaxF(0.0f, this->m_ThrustStrafe - 0.05f * CTimer::GetTimeStep());
        else if (this->m_ThrustStrafe < 0.0f)
            this->m_ThrustStrafe = MinF(0.0f, this->m_ThrustStrafe + 0.05f * CTimer::GetTimeStep());
    } else if (p->m_pTargetedObject || (p->m_nPedFlags & 1) != 0 || pPad->GetTarget()) {
        if (fMoveMag > 0.0f) {
            float fStickAngle = GetRadianAngleBetweenPoints(0.0f, 0.0f, -fStickX, fStickY);
            fStickAngle -= gCamera.Orientation;
            p->m_fAimingRotation = LimitAngle(fStickAngle);
            this->field_14 = CTaskSimpleJetPack::THRUST_MAX_ANGLE * -0.75f * fMoveMag * 0.46875f;
        } else {
            p->m_playerData->m_fMoveBlendRatio = 0.0f;
        }
    } else {
        float lx = fStickX / 128.0f;
        float ly = fStickY / 128.0f;
        if (lx != 0.0f) {
            p->m_fAimingRotation += CTaskSimpleJetPack::JETPACK_TURN_RATE * lx * CTimer::GetTimeStep();
            if (p->m_fAimingRotation > PI)
                p->m_fAimingRotation -= TWO_PI;
            else if (p->m_fAimingRotation < -PI)
                p->m_fAimingRotation += TWO_PI;
        }
        float fAngleRate = powf(JETPACK_ANGLE_RATE, CTimer::GetTimeStep());
        this->field_14 = fAngleRate * this->field_14 + (1.0f - fAngleRate) * ly * CTaskSimpleJetPack::THRUST_MAX_ANGLE;
    }

    if (p->m_pTargetedObject && (p->m_nPedFlags & 1) == 0) {
        CVector vecDelta = PositionRef(p) - PositionRef(p->m_pTargetedObject);
        float fRangeLimit = 3.0f + fabsf(vecDelta.z) * 0.2f;
        float fRange2D = vecDelta.Magnitude2D();
        if (fRange2D < fRangeLimit) {
            vecDelta.z = 0.0f;
            vecDelta /= MaxF(0.1f, fRange2D);
            vecDelta *= 3.0f * (1.0f - fRange2D / fRangeLimit);
            p->ApplyMoveForce(vecDelta * 0.008f * CTaskSimpleJetPack::THRUST_FULL * p->m_mass * CTimer::GetTimeStep());
        }
    }

    if (gUseMouse3rdPerson != 0 && (p->m_nPedFlags & 1) == 0) {
        this->m_ThrustStop = 0;
        if (pPad->GetBrake())
            this->m_ThrustFwd = -1;
        else if (pPad->GetAccelerate() == 0)
            this->m_ThrustFwd = (fStickY != 0.0f) ? 1 : 0;
        else
            this->m_ThrustFwd = 1;
        if (this->m_ThrustStrafe > 0.0f)
            this->m_ThrustStrafe = MaxF(0.0f, this->m_ThrustStrafe - 0.05f * CTimer::GetTimeStep());
        else if (this->m_ThrustStrafe < 0.0f)
            this->m_ThrustStrafe = MinF(0.0f, this->m_ThrustStrafe + 0.05f * CTimer::GetTimeStep());
    } else if (pPad->GetLookBehindForCar()) {
        this->m_ThrustStop = 1;
        this->m_ThrustFwd = 0;
        this->m_ThrustStrafe = 0.0f;
    } else {
        this->m_ThrustStop = 0;
        if (pPad->GetJump())
            this->m_ThrustFwd = -1;
        else
            this->m_ThrustFwd = pPad->GetSprint() != 0;
        if (pPad->GetLookLeft() && !pPad->GetTarget())
            this->m_ThrustStrafe = MaxF(-1.0f, this->m_ThrustStrafe - 0.1f * CTimer::GetTimeStep());
        else if (pPad->GetLookRight() && !pPad->GetTarget())
            this->m_ThrustStrafe = MinF(1.0f, this->m_ThrustStrafe + 0.1f * CTimer::GetTimeStep());
        else if (this->m_ThrustStrafe > 0.0f)
            this->m_ThrustStrafe = MaxF(0.0f, this->m_ThrustStrafe - 0.05f * CTimer::GetTimeStep());
        else if (this->m_ThrustStrafe < 0.0f)
            this->m_ThrustStrafe = MinF(0.0f, this->m_ThrustStrafe + 0.05f * CTimer::GetTimeStep());
    }

    if (fMoveMag > 0.0f) {
        float fMaxAccel = gTimeStep * 0.07f;
        if (fMoveMag - p->m_playerData->m_fMoveBlendRatio > fMaxAccel)
            p->m_playerData->m_fMoveBlendRatio += fMaxAccel;
        else
            p->m_playerData->m_fMoveBlendRatio = fMoveMag;
    } else {
        p->m_playerData->m_fMoveBlendRatio = 0.0f;
    }
}

static void ApplyMoveForceInline(CPed* ped, float x, float y, float z) { // 0x5539e0
    CVector f = CVector(x, y, z);
    ped->ApplyMoveForce(f);
}

// 0.008 * mass hover force, stop braking, thrust angle)
// 0x6aadd0
void CTaskSimpleJetPack::ProcessThrust(CPed* pPed) {
    CVector vecPreThrustSpeed = pPed->m_vecMoveSpeed;
    if (m_ThrustStop) {
        pPed->ApplyMoveForce(GetUpVec(pPed) * 0.008f * pPed->m_mass * CTimer::GetTimeStep());
        float fSpeed = pPed->m_vecMoveSpeed.MagnitudeSqr();
        float fForce = CTaskSimpleJetPack::THRUST_STOP * 0.008f * CTimer::GetTimeStep();
        if (fForce * fForce > fSpeed)
            fForce *= 0.75f;
        if (fForce * fForce > fSpeed) {
            pPed->m_vecMoveSpeed = CVector(0.0f, 0.0f, 0.0f);
        } else {
            CVector vecDirn = pPed->m_vecMoveSpeed * -1.0f * (1.0f / sqrtf(fSpeed));
            pPed->ApplyMoveForce(vecDirn * fForce * pPed->m_mass);
        }
    } else {
        float fHoverForce = CTaskSimpleJetPack::THRUST_NOMINAL;
        if (m_ThrustFwd < 0)
            fHoverForce *= 0.5f;
        pPed->ApplyMoveForce(GetUpVec(pPed) * 0.008f * fHoverForce * pPed->m_mass * CTimer::GetTimeStep());
        if (m_ThrustFwd > 0) {
            CVector thrustUp = GetUpVec(pPed) * cosf(field_14);
            CVector thrustFwd = GetFwdVec(pPed) * -sinf(field_14);
            thrustFwd.z = MinF(0.75f, thrustFwd.z);
            float fThrustLimit = 1.0f;
            if (PositionRef(pPed).z > gCamera.CalculateGroundHeight(2) + 100.0f)
                fThrustLimit = MaxF(0.0f, (PositionRef(pPed).z - (gCamera.CalculateGroundHeight(2) + 100.0f)) / -20.0f + 1.0f);
            pPed->ApplyMoveForce((thrustFwd + thrustUp) * 0.008f * fThrustLimit * CTaskSimpleJetPack::THRUST_FULL *
                                 pPed->m_mass * CTimer::GetTimeStep());
        }
        if (m_ThrustStrafe != 0.0f)
            pPed->ApplyMoveForce(GetRightVec(pPed) * m_ThrustStrafe * 0.008f * CTaskSimpleJetPack::THRUST_STRAFE *
                                 pPed->m_mass * CTimer::GetTimeStep());
    }

    CVector vecSpeedDelta = (pPed->m_vecMoveSpeed - (*(CVector*)&field_30)) + (pPed->m_vecMoveSpeed - vecPreThrustSpeed);
    float fDampMult = powf(CTaskSimpleJetPack::LEG_SWING_DAMP_FRAC, CTimer::GetTimeStep());
    float fChange = DotProduct(vecSpeedDelta, GetFwdVec(pPed));
    if (GetIsStandingF(pPed) || GetWasStandingF(pPed))
        fChange = 0.0f;
    field_24 -= CTaskSimpleJetPack::LEG_SWING_DELTA_V_MULT * fChange;
    field_24 -= sinf(m_LegSwingFwd) * CTaskSimpleJetPack::LEG_SWING_GRAVITY_MULT * CTimer::GetTimeStep();
    field_24 *= fDampMult;
    m_LegSwingFwd += CTimer::GetTimeStep() * field_24;
    if (m_LegSwingFwd > CTaskSimpleJetPack::LEG_SWING_MAX_ANGLE)
        m_LegSwingFwd = CTaskSimpleJetPack::LEG_SWING_MAX_ANGLE;
    else if (m_LegSwingFwd < -CTaskSimpleJetPack::LEG_SWING_MAX_ANGLE)
        m_LegSwingFwd = -CTaskSimpleJetPack::LEG_SWING_MAX_ANGLE;
    fChange = DotProduct(vecSpeedDelta, GetRightVec(pPed));
    if (GetIsStandingF(pPed) || GetWasStandingF(pPed))
        fChange = 0.0f;
    field_28 -= CTaskSimpleJetPack::LEG_SWING_DELTA_V_MULT * fChange;
    field_28 -= sinf(field_1c) * CTaskSimpleJetPack::LEG_SWING_GRAVITY_MULT * CTimer::GetTimeStep();
    field_28 *= fDampMult;
    field_1c += CTimer::GetTimeStep() * field_28;
    if (field_1c > CTaskSimpleJetPack::LEG_SWING_MAX_ANGLE)
        field_1c = CTaskSimpleJetPack::LEG_SWING_MAX_ANGLE;
    else if (field_1c < -CTaskSimpleJetPack::LEG_SWING_MAX_ANGLE)
        field_1c = -CTaskSimpleJetPack::LEG_SWING_MAX_ANGLE;
    field_20 *= fDampMult;

    float dragDv = 1.0f - CTaskSimpleJetPack::THRUST_MOVE_DAMPING * pPed->m_vecMoveSpeed.Magnitude();
    pPed->m_vecMoveSpeed = pPed->m_vecMoveSpeed * powf(dragDv, CTimer::GetTimeStep());
    (*(CVector*)&field_30) = pPed->m_vecMoveSpeed;

    if (!m_bIsFinished) {
        pPed->m_audio.TurnOnJetPack();
        float a = m_ThrustStrafe;
        if (!(0.0f <= a))
            a = -a;
        float fwd = (float)(int)m_ThrustFwd;
        float vol = a > fwd ? (0.0f <= m_ThrustStrafe ? m_ThrustStrafe : -m_ThrustStrafe) : fwd;
        pPed->m_audio.UpdateJetPack(vol, field_14);
    }
}

// ---- 0x6abbb0..0x6abe20 (draft): CTaskComplexJump::CreateNextSubTask and the probe it reads. ----

// 0x6ab620
void CTaskSimpleJetPack::RenderJetPack(CPed* pPed) {
    float fXRot, fYRot;
    if (m_JetPackClump && !m_bIsFinished) {
        RpHAnimHierarchy* pHierarchy = (RpHAnimHierarchy*)GetAnimHierarchyFromSkinClump(pPed->m_rwObject);
        RwMatrix* pNodeMatrix = &RpHAnimHierarchyGetMatrixArray(pHierarchy)[3];
        RwFrame* pJetPackFrame = ((RpClump*)m_JetPackClump)->object.parent;
        RwMatrix* pJetPackMatrix = &pJetPackFrame->modelling;
        *pJetPackMatrix = *pNodeMatrix;
        RwMatrixTranslate(pJetPackMatrix, &JETPACK_POS_OFFSET, (RwOpCombineType)1);
        RwMatrixRotate(pJetPackMatrix, &JETPACK_ROT_AXIS, 90.0f, (RwOpCombineType)1);

        float fHeadingRotate = pPed->m_fAimingRotation;
        if (fHeadingRotate > field_3c + PI)
            fHeadingRotate -= TWO_PI;
        else if (fHeadingRotate < field_3c - PI)
            fHeadingRotate += TWO_PI;
        fHeadingRotate -= field_3c;
        if (fHeadingRotate > JETPACK_STATIC_NOZZLE_HEADING_LIMIT)
            fHeadingRotate = JETPACK_STATIC_NOZZLE_HEADING_LIMIT;
        else if (fHeadingRotate < -JETPACK_STATIC_NOZZLE_HEADING_LIMIT)
            fHeadingRotate = -JETPACK_STATIC_NOZZLE_HEADING_LIMIT;
        fHeadingRotate = RADTODEG(fHeadingRotate) * JETPACK_STATIC_NOZZLE_HEADING_MULT;

        RwFrame* pNozzleFrame = (RwFrame*)GetFrameFromName(m_JetPackClump, "jetball1");
        if (pNozzleFrame) {
            RwMatrix* pNozzleMatrix = &pNozzleFrame->modelling;
            RwV3d pos = pNozzleMatrix->pos;
            if (m_ThrustStop) {
                float tm = (float)gTimeMs / gJetPackNozzleRotatePeriodPerRad;
                fXRot = sinf(tm) * 45.0f;
                fYRot = cosf(tm) * 45.0f;
            } else {
                fXRot = MaxF(-90.0f, MinF(90.0f, RADTODEG(field_14) + fHeadingRotate));
                fYRot = MaxF(0.0f, 45.0f * m_ThrustStrafe);
            }
            RwMatrixRotate(pNozzleMatrix, &gAxisX, fXRot, (RwOpCombineType)0);
            RwMatrixRotate(pNozzleMatrix, &gAxisY, fYRot, (RwOpCombineType)1);
            pNozzleMatrix->pos = pos;
        }

        pNozzleFrame = (RwFrame*)GetFrameFromName(m_JetPackClump, "jetball2");
        if (pNozzleFrame) {
            RwMatrix* pNozzleMatrix = &pNozzleFrame->modelling;
            RwV3d pos = pNozzleMatrix->pos;
            if (m_ThrustStop) {
                float tm = (float)gTimeMs / gJetPackNozzleRotatePeriodPerRad;
                fXRot = sinf(tm) * -45.0f;
                fYRot = cosf(tm) * 45.0f;
            } else {
                fXRot = MaxF(-90.0f, MinF(90.0f, RADTODEG(field_14) - fHeadingRotate));
                fYRot = MinF(0.0f, 45.0f * m_ThrustStrafe);
            }
            RwMatrixRotate(pNozzleMatrix, &gAxisX, fXRot, (RwOpCombineType)0);
            RwMatrixRotate(pNozzleMatrix, &gAxisY, fYRot, (RwOpCombineType)1);
            pNozzleMatrix->pos = pos;
        }

        RwFrameUpdateObjects(pJetPackFrame);
        RpClumpRender((RpClump*)m_JetPackClump);
        DoJetPackEffect(pPed);
    } else {
        if (m_ThrusterFX) {
            m_ThrusterFX->Kill();
            m_ThrusterFX = 0;
        }
        if (field_68) {
            field_68->Kill();
            field_68 = 0;
        }
    }
    field_3c = pPed->m_fCurrentRotation;
}

// 0x6aba00 target: ??_GCTaskComplexStuckInAir@@UAEPAXI@Z

// 0x6aba30
bool CTaskSimpleGetUp::ProcessPed(CPed* p) {
    CPed* ped = p;
    ped->m_pedIK.m_flags |= 8;
    if (anim_finished)
        return true;
    if (!field_c) {
        StartGetUpAnim(ped);
        if (!field_c)
            goto flag;
    }
    ped->m_nFourthPedFlags &= ~8u;
    if (!field_c)
        goto flag;
    if (field_c->currentTime < field_c->hier->totalTime * 0.75)
        goto flag;
    return false;
flag:
    ped->m_nThirdPedFlags |= 0x100000;
    return false;
}

// 0x6abaa0
bool CTaskSimpleFall::ProcessPed(CPed* p) {
    static int FALL_PLAYER_PAUSE_MAX_MS = 500; // 0x948ddc how long a controllable player stays down after a fall
    CPed* ped = p;
    ped->m_pedIK.m_flags |= 8;
    ped->m_nThirdPedFlags |= 0x100000;
    if (m_bIsFinished && ((ped->m_nPedFlags & 1) || (ped->m_nSecondPedFlags & 0x80000))) {
        if ((unsigned)m_nCurrentDownTime > (unsigned)(gTimeStep / 50.0 * 1000.0)) {
            unsigned dt = (unsigned)(gTimeStep / 50.0 * 1000.0);
            m_nCurrentDownTime -= dt;
            if ((unsigned)m_nCurrentDownTime > (unsigned)FALL_PLAYER_PAUSE_MAX_MS && ped->IsPlayer() && !(ped->m_nThirdPedFlags & 0x40) && ped->m_pedState != 0x3f &&
                ped->GetPad() && ped->GetPad()->DisablePlayerControls == 0)
                m_nCurrentDownTime = FALL_PLAYER_PAUSE_MAX_MS - GetTimeElapsedInMilliseconds();
            return false;
        }
        m_nCurrentDownTime = 0;
        return true;
    }
    if (!m_pAnim && !m_bIsFinished)
        StartAnim(ped);
    ProcessFall(ped);
    return false;
}

static inline float LerpF(float lo, float hi, float t) { return (hi - lo) * t + lo; } // name from behaviour
static inline float GetRandomNumberInRange(float min, float max) { // CGeneral::GetRandomNumberInRange (inlined)
    float num = (float)(rand() / 32767.0);
    return (num * (max - min)) + min;
}

// 0x6abbb0
CTask* CTaskComplexJump::CreateNextSubTask(CPed* pPed) {
    CTask* pNextSubTask = 0;
    switch (m_pSubTask->GetTaskType()) {
        case 0xd2: {
            CTaskSimpleJump* pTaskSimpleJump = (CTaskSimpleJump*)m_pSubTask;
            if (!JumpHasPedJumped(pTaskSimpleJump)) {
                pPed->m_nPedFlags &= ~0x600u;
                pNextSubTask = 0;
            } else if (JumpHasPedHitHead(pTaskSimpleJump)) {
                pPed->m_nPedFlags |= 0x400u;
                pNextSubTask = CreateSubTask(500, pPed);
            } else if (JumpHasPedFoundEdge(pTaskSimpleJump) && m_ForceClimb != -1) {
                pPed->m_nPedFlags |= 0x200u;
                pNextSubTask = CreateSubTask(0xfe, pPed);
            } else {
                pPed->m_nPedFlags |= 0x200u;
                pNextSubTask = CreateSubTask(0xf0, pPed);
            }
            break;
        }
        case 0xf0:
        case 500:
            pPed->m_nPedFlags &= ~0x400u;
            pNextSubTask = CreateSubTask(0x516, pPed);
            break;
        case 0xfe:
            if (pPed->m_nPedFlags & 0x200u)
                pNextSubTask = CreateSubTask(0xf0, pPed);
            else
                pNextSubTask = CreateSubTask(0x516, pPed);
            break;
    }
    return pNextSubTask;
}


// 0x6abe20
// Finds the entity the ped could stand on / bump into around (pos + the ped's forward * 10): scans the world
// sectors under the probe sphere (CTaskSimpleClimb::ms_ClimbColModel: one 0x6a9c80 call on the sector list, two on the repeat
// sector's lists). a8 (optional) is the position the ped is moved to for the scan. For a vehicle, ped or
// object (types 2..4) the result point is moved into that entity's frame and *f turned by its heading.
CEntity* CTaskSimpleClimb_ScanToGrab(CPed* ped, CVector* pos, float* f, unsigned char* b, int bLaunch, bool bTestStandup, bool bTestDropOtherSide,
                     CVector* pAbsPos) {
    if (CTaskSimpleClimb::ms_ClimbColModel.m_pColData == 0) CTaskSimpleClimb_CreateColModel(); // the init flag (+0x2c) is the col data that CTaskSimpleClimb_CreateColModel allocates
    CPed* pd = ped;
    CVector saved = pd->m_matrix ? pd->m_matrix->pos : *pd->m_placement.GetPos();
    if (pAbsPos) SetPosnInline(pd, pAbsPos->x, pAbsPos->y, pAbsPos->z);
    *pos = pd->m_matrix ? pd->m_matrix->pos : *pd->m_placement.GetPos();
    CMatrixLink* m = pd->m_matrix;
    float ox = (float)(m->up.x * 10.0);
    float oy = (float)(m->up.y * 10.0);
    float oz = (float)(m->up.z * 10.0);
    pos->x += ox;
    pos->y += oy;
    pos->z += oz;
    CEntity* best = 0;
    CVector c;
    MultiplyMatrixWithVector(&c, pd->m_matrix, &CTaskSimpleClimb::ms_ClimbColModel.m_boundSphere.m_center);
    int x0 = SectorOf(c.x - CTaskSimpleClimb::ms_ClimbColModel.m_boundSphere.m_radius);
    int y0 = SectorOf(c.y - CTaskSimpleClimb::ms_ClimbColModel.m_boundSphere.m_radius);
    int x1 = SectorOf(CTaskSimpleClimb::ms_ClimbColModel.m_boundSphere.m_radius + c.x);
    int y1 = SectorOf(CTaskSimpleClimb::ms_ClimbColModel.m_boundSphere.m_radius + c.y);
    if (gScanCode < 0xffff) {
        gScanCode++;
    } else {
        ClearScanCodes();
        gScanCode = 1;
    }
    for (int y = y0; y <= y1; y++) {
        for (int x = x0; x <= x1; x++) {
            int cy = ClampSector(y);
            int cx = ClampSector(x);
            CRepeatSector* rep = &gRepeatSectors[(y & 15) * 16 + (x & 15)];
            CEntity* r1 = CTaskSimpleClimb_ScanToGrabSectorList(&gSectors[cy * 120 + cx].buildings, pd, pos, f, b, bLaunch, bTestStandup, bTestDropOtherSide);
            CEntity* r2 = CTaskSimpleClimb_ScanToGrabSectorList(rep->lists[2].AsPtrList(), pd, pos, f, b, bLaunch, bTestStandup, bTestDropOtherSide);
            if (!r2) r2 = CTaskSimpleClimb_ScanToGrabSectorList(rep->lists[0].AsPtrList(), pd, pos, f, b, bLaunch, bTestStandup, bTestDropOtherSide);
            if ((intptr_t)r1 == 1 || (intptr_t)r2 == 1) return 0; // sic: the ped is not put back
            if (r2) r1 = r2;
            if (r1) {
                if (bTestStandup || bTestDropOtherSide) {
                    if (pAbsPos) {
                        if (pd->m_matrix) {
                            pd->m_matrix->pos.x = saved.x;
                            pd->m_matrix->pos.y = saved.y;
                            pd->m_matrix->pos.z = saved.z;
                        } else {
                            pd->m_placement.x = saved.x;
                            pd->m_placement.y = saved.y;
                            pd->m_placement.z = saved.z;
                        }
                    }
                    return r1;
                }
                best = r1;
            }
        }
    }
    if (pAbsPos) {
        if (pd->m_matrix) {
            pd->m_matrix->pos.x = saved.x;
            pd->m_matrix->pos.y = saved.y;
            pd->m_matrix->pos.z = saved.z;
        } else {
            pd->m_placement.x = saved.x;
            pd->m_placement.y = saved.y;
            pd->m_placement.z = saved.z;
        }
    }
    CEntity* e = best;
    if (e && e->m_type > 1 && e->m_type < 5) {
        if (!e->m_matrix) { // GetMatrix (0x410120) inlined
            e->AllocateMatrix();
            e->m_placement.UpdateMatrix(e->m_matrix);
        }
        CMatrix inv = InvertByValue(e->m_matrix);
        *pos = *MultiplyMatrixWithVector(&saved, &inv, pos); // saved is reused as the output
        float h = e->m_matrix ? atan2(-e->m_matrix->up.x, e->m_matrix->up.y) : e->m_placement.heading;
        *f -= h;
    }
    return best;
}

// 0x6ac2c0 target: ??_GCTaskSimpleJetPack@@UAEPAXI@Z

// 0x6ac2f0
bool CTaskSimpleJetPack::ProcessPed(CPed* p) {
    CPed* ped = p;
    CTaskSimpleJetPack* t = this;
    if (t->m_bIsFinished) {
        if (t->m_bSwitchedWeapons && ped->IsPlayer())
            ped->RestoreSavedWeapon();
        if (t->m_ThrusterFX) {
            t->m_ThrusterFX->Kill();
            t->m_ThrusterFX = 0;
        }
        if (t->field_68) {
            t->field_68->Kill();
            t->field_68 = 0;
        }
        return true;
    }
    if (!t->m_bSwitchedWeapons) {
        if (ped->IsPlayer())
            ped->RemoveWeaponWhenEnteringVehicle(1);
        t->m_bSwitchedWeapons = 1;
    }
    ped->m_nFourthPedFlags |= 0x100;
    if (ProcessAnims(ped)) {
        if (ped->m_fHealth < 1.0f) {
            t->m_ThrustStop = 0;
            t->m_ThrustFwd = 0;
            t->field_14 = 0.0f;
            if (rand() & 1)
                t->m_ThrustStrafe = (float)(t->m_ThrustStrafe + 1.0);
            else
                t->m_ThrustStrafe = (float)(t->m_ThrustStrafe - 1.0);
            if (t->m_ThrustStrafe > 3.0f)
                t->m_ThrustStrafe = 3.0f;
            else if (t->m_ThrustStrafe < -3.0f)
                t->m_ThrustStrafe = -3.0f;
            float arg = (float)gTimeMs * 1.5707963705062866 / 1000.0;
            float s = sinf(arg);
            float v = GetRandomNumberInRange(0.0f, 1.0f);
            ped->m_fAimingRotation += v * (CTaskSimpleJetPack::JETPACK_TURN_RATE * s) * gTimeStep;
            if (ped->m_playerData)
                ped->m_playerData->m_fMoveBlendRatio = 0.0f;
        } else if (ped->IsPlayer()) {
            ProcessControlInput(ped);
        }
        ProcessThrust(ped);
        if (t->m_ThrustFwd > 0 || fabs(t->m_ThrustStrafe) > 0.1f)
            ped->m_nPedFlags &= ~1u;
    }
    return false;
}


// 0x89de00 target: ??__Fmat@?1??CTaskSimpleClimb_ScanToGrabSectorList@@YAPAVCEntity@@PAVCPtrList@@PAVCPed@@PAUCVector@@PAMPAEDDD@Z@YAXXZ

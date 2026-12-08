#include "DamageMgr.h"
#include "Maths.h"
#include "DataGlobals.h"
#include "RdataConsts.h"
#include "StreamingInfo_407.h"
#include "DamageMgr.h"
#include "DraftArg.h"
#include "Panel.h"
#include <string.h>
#include "Bmx.h"
#include "Boat.h"
#include "MonsterTruck.h"
#include "QuadBike.h"
#include "Trailer.h"
#include "Heli.h"
#include "Plane.h"
#include "Train.h"
#include "HandlingMgr.h"
#include "VehicleModelInfo.h"
#include "ColModel.h"
#include "Camera.h"
#include <math.h>
#include <stdlib.h>
#include "Vector.h"
#include "Matrix.h"
#include "ZoneInfo.h"
#include "Pool.h"
#include "Door.h"
#include "Automobile.h"
#include "Bike.h"
#include "Transmission.h"
#include "Physical.h"
#include "ControllerCameraDrafts.h"
#include "IdList.h"
#include "PathFind.h"
#include "PathNode.h"
#include "Buoyancy.h"
#include "Ped.h"
#include "PedIntelligence.h"
#include "StaticObjects.h"
#include "CarGenerator.h"
#include "TrainNode.h"
#include "SpecialPlateHandler.h"
#include "BaseModelInfo.h"
#include "Timer.h"
#include "Zone.h"
#include "FxManager.h"
#include "Brains.h"
#include "DataGlobalsC.h"
#include "AEAudioGameState.h"
#include "Pools.h"
#include "AudioEngine.h"
#include "Placeable.h"
#include "World.h"
// Boundary: unproven: car generators, plates, damage, doors, buoyancy and handling (objmap low-medium); split by class.

extern int gCarCounts[7];
extern unsigned char gPlayerIndex;
CVector* FindPlayerCoors_560f20(int player);
CVector* FindPlayerSpeed(int player);
CVehicle* Func_560e30(int player);
bool Func_73e3d0(CVector p, float r);
CVector* FindPlayerCoors_560ce0(CVector* out, int player);
extern unsigned char gClockHours;
extern CIdList gAppropriateCars;
CZoneInfo* GetZoneInfo(float* pos, CZone** zone);
void RequestModel_408b00(int id, int flags);
bool IsBoatModel(int model);
float FindGroundZFor2DCoord(float x, float y);
void WorldAdd(class CEntity* e);
void SetUpCarOccupants(CVehicle* veh, int a, int b, int c, int d, int e);
CPed* AddPed(int type, int model, CVector* p, bool a);
int RandomRange(int lo, int hi);
void SetClumpPluginInt(void* clump, int a);
extern char g_bd6f3e;
extern float gTimeStep;
void gta_missing_at(unsigned address, const char* reason);
bool GetWaterLevel(float x, float y, float z, float* level, bool waves, CVector* normal);
extern char gVehicleNames[2940];
extern float gWakeLifetime;
bool __stdcall Func_6f5330(int a0, unsigned int* a1, char* a2);
float Draft_54ced0(float x1, float y1, float x2, float y2);
float Func_54c9d0(float param_1);
CVector* CrossProduct(CVector* out, const CVector* a, const CVector* b);

int AddCarGenerator(float x, float y, float z, float angle, int model, short c1, short c2, unsigned char force, unsigned char alarm, unsigned char lock, unsigned short minDelay, unsigned short maxDelay, unsigned char ipl, unsigned char flag2);
void RemoveCarGeneratorsForIpl(unsigned char ipl);
void Func_6f45e0();
void Process_6f5240();
void Func_6f52c0();
void Func_6f52e0();
bool Func_6f52f0();
bool Func_6f5300(CVehicle*);
bool Func_6f89f0(short a0);
void __stdcall Func_6f8540(tHandlingData* o);
bool __stdcall Func_6f5330(int a0, unsigned int* a1, char* a2);

extern unsigned char gGeneratorsForced;
extern unsigned char g_ca8971;
extern CSpecialPlateHandler gSpecialPlateHandler;
extern CCarGenerator gCarGenerators[500];
extern int gNumCarGenerators;
extern unsigned gStaticGuard_cac900;
extern CVector gStaticOffs_cac8f4;
extern float gDoorMaxSpeed_6f5;
extern float gDoorOpenThreshold_6f5;
extern float g_94a640;
extern CHandlingMgr gHandlingMgr;
extern float g_94a7c4;
extern float g_94b354;
extern float g_94b358_6f3;
extern float g_94a6c0;
extern float g_94a6bc;
extern float g_94a6c8;
extern float gPanelDampingMode2;
extern float gPanelDamping;
extern float g_94a784[13];
extern float g_94a6f4[18];
extern float g_94a760[9];
extern float g_94a73c[9];
extern float g_94a7c0;
extern float g_cac910;
extern float g_cac914;
extern float g_cac918;
extern float g_cac91c;
extern float g_cac920;
extern float g_cac924;
extern unsigned int g_cac928;

float g_ca8964 = g_94a640 * 10.0; // 0xca8964
float g_ca8968 = 1.2000000476837158 / gWakeLifetime; // 0xca8968
float g_94a668 = 0.0004f; // 0x94a668
float g_cac8f0 = g_94a668 * 10.0; // 0xcac8f0
float g_94a67c = 0.0004f; // 0x94a67c
float g_cac904 = g_94a67c * 10.0; // 0xcac904
float g_94a6ac = 0.0004f; // 0x94a6ac
float g_cac908 = g_94a6ac * 10.0; // 0xcac908
float g_94a6d8 = 0.0004f; // 0x94a6d8
float g_cac90c = g_94a6d8 * 10.0; // 0xcac90c
float g_94a7b8 = 0.0004f; // 0x94a7b8
float g_cac930 = g_94a7b8 * 10.0; // 0xcac930
CBuoyancy gBuoyancy; // 0xcac938
float gDamageGroupFactor[7] = {2.5f, 1.25f, 3.2f, 1.4f, 2.5f, 2.8f, 0.5f}; // 0x94a684
float gBranchDraft_94a6f0 = 1.0f; // 0x94a6f0

// names from gta-reversed (cBuoyancy)
// 0x6f6b60
bool CBuoyancy::CalcBuoyancyForce(CPhysical* entity, CVector* force, CVector* torque) {
    CPhysical* e = entity;
    if (m_bInWater) {
        CVector tmp;
        CVector* m = Multiply3x3_MV(&tmp, &m_EntityMatrix, &m_vecTurnPoint);
        *force = *m;
        torque->x = 0;
        torque->y = 0;
        float fVar1 = (gTimeStep < 0.699999988079071) ? 0.7f : gTimeStep;
        fVar1 = this->m_fEntityWaterImmersion * this->m_fBuoyancy * fVar1;
        torque->z = fVar1;
        float fVar2 = entity->m_mass * entity->m_moveSpeed[2];
        if (fVar1 * 4.0 < fVar2) {
            fVar1 = fVar1 - fVar2;
            if (fVar1 < 0.0) {
                torque->z = 0.0f;
                return true;
            }
            torque->z = fVar1;
        }
        return true;
    }
    return false;
}
// 0x6f6c60
void CBuoyancy::FindWaterLevel(const CVector* vecInitialZPos, CVector* outVecOffset, tWaterLevel* outInWaterState) {
    float fVar1;
    float* pfVar2;
    CVector local;

    *outInWaterState = COLLIDING_WITH_WATER;
    Multiply3x3_MV(&local, &m_EntityMatrix, outVecOffset);
    local.x = m_vecPos.x + local.x;
    pfVar2 = &outVecOffset->z;
    local.y = m_vecPos.y + local.y;
    GetWaterLevel(local.x, local.y, m_vecPos.z, pfVar2, true, 0);
    fVar1 = *pfVar2 - (vecInitialZPos->z + local.z);
    *pfVar2 = fVar1;
    if (m_vecBoundingMax.z < fVar1) {
        *pfVar2 = m_vecBoundingMax.z;
        *outInWaterState = COMPLETELY_UNDER_WATER;
        return;
    }
    if (fVar1 < m_vecBoundingMin.z) {
        *pfVar2 = m_vecBoundingMin.z;
        *outInWaterState = COMPLETELY_ABOVE_WATER;
    }
    return;
}

// 0x6f6d20
void CBuoyancy::FindWaterLevelNorm(const CVector* vecInitialZPos, CVector* outVecOffset, tWaterLevel* outInWaterState, CVector* outVecNormal) {
    float fVar1;
    float* pfVar2;
    CVector local;

    *outInWaterState = COLLIDING_WITH_WATER;
    Multiply3x3_MV(&local, &m_EntityMatrix, outVecOffset);
    local.x = m_vecPos.x + local.x;
    pfVar2 = &outVecOffset->z;
    local.y = m_vecPos.y + local.y;
    GetWaterLevel(local.x, local.y, m_vecPos.z, pfVar2, true, outVecNormal);
    fVar1 = *pfVar2 - (vecInitialZPos->z + local.z);
    *pfVar2 = fVar1;
    if (m_vecBoundingMax.z < fVar1) {
        *pfVar2 = m_vecBoundingMax.z;
        *outInWaterState = COMPLETELY_UNDER_WATER;
        return;
    }
    if (fVar1 < m_vecBoundingMin.z) {
        *pfVar2 = m_vecBoundingMin.z;
        *outInWaterState = COMPLETELY_ABOVE_WATER;
    }
    return;
}

extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);
// damage factor per component group (the group 0x6f5330 returns, 0..6; name by behaviour)

bool __stdcall Func_6f5330(int a0, unsigned int* a1, char* a2); // 0x6f5330
// 0x6f6de0
float CBuoyancy::SimpleSumBuoyancyData(CVector* vecPointRelativeToSurface, tWaterLevel ePointState) {
    // ePointState (the second argument) is not read by this draft yet
    CBuoyancy* o = this;
    float* v = &vecPointRelativeToSurface->x;
    if (!(g_cac928 & 1)) g_cac928 |= 1;
    g_cac924 = (float)(fabs(v[2] - o->m_vecBoundingMin.z) - (1.0 - gBranchDraft_94a6f0));
    float f8 = g_cac924;
    if (f8 < 0.0f) return 0.0f;
    if (o->m_bProcessingBoat != 0) {
        g_cac924 = f8 * gBranchDraft_94a6f0;
        g_cac924 = g_cac924 * g_cac924;
        f8 = g_cac924;
    }
    o->m_fEntityWaterImmersion = o->m_fEntityWaterImmersion + f8;
    g_cac920 = (o->m_vecBoundingMin.z + v[2]) * (float)0.5 * o->m_vecNormalizedCenterOffset.z;
    g_cac918 = o->m_vecNormalizedCenterOffset.x * v[0];
    g_cac91c = o->m_vecNormalizedCenterOffset.y * v[1];
    if (o->m_bFlipUnknVector != 0) {
        float s = (float)-1.0;
        g_cac918 *= s;
        g_cac91c *= s;
        g_cac920 *= s;
    }
    g_cac914 = 1.0f / o->m_fNumCheckedPoints;
    g_cac910 = 1.0f - g_cac914;
    float a = g_cac910 * o->m_vecTurnPoint.x;
    float b = o->m_vecTurnPoint.y * g_cac910;
    float c = g_cac910 * o->m_vecTurnPoint.z;
    o->m_bInWater = true;
    o->m_vecTurnPoint.x = a + f8 * (g_cac914 * g_cac918);
    o->m_vecTurnPoint.y = b + f8 * (g_cac914 * g_cac91c);
    o->m_vecTurnPoint.z = c + f8 * (g_cac914 * g_cac920);
    o->m_fNumCheckedPoints = o->m_fNumCheckedPoints + 1.0f;
    return f8;
}

// 0x6f6fe0
void CBuoyancy::PreCalcSetup(CPhysical* entity, float param_3_f) {
    // (the Ghidra draft read the object as an array of words and converted them to float by value; the offsets
    // are the CBuoyancy fields: the box min +0x7c, max +0x70, centre offset +0x9c, its normalised form +0xa8)
    CPhysical* param_2 = entity;
    float fVar2;
    float fVar3;
    float fVar4;
    CVector* pos;

    if (((entity->m_typeStatus & 7) == 2) && (((CVehicle*)param_2)->m_nVehicleType == 5)) { // type 2: a vehicle
        m_bProcessingBoat = 1;
    } else {
        m_bProcessingBoat = 0;
    }
    CColModel* col = ((CBike*)param_2)->GetColModel();
    m_vecBoundingMin.x = col->m_vecMin.x;
    m_vecBoundingMin.y = col->m_vecMin.y;
    m_vecBoundingMin.z = col->m_vecMin.z;
    m_vecBoundingMax.x = col->m_vecMax.x;
    m_vecBoundingMax.y = col->m_vecMax.y;
    m_vecBoundingMax.z = col->m_vecMax.z;
    if (m_bProcessingBoat == 0) {
        if (entity->m_modelIndex == 0x1a1) {
            m_vecBoundingMax.y = m_vecBoundingMax.y * 1.15f;
            m_vecBoundingMin.y = m_vecBoundingMin.y * 0.4f;
            goto LAB_006f723f;
        }
        if (entity->m_modelIndex == 0x1cc) {
            m_vecBoundingMin.y = m_vecBoundingMax.y * -0.6f;
            m_vecBoundingMax.y = m_vecBoundingMax.y * 1.4f;
            fVar2 = 0.3f;
            m_vecBoundingMax.x = m_vecBoundingMax.x * fVar2;
            m_vecBoundingMin.x = fVar2 * m_vecBoundingMin.x;
            fVar2 = m_vecBoundingMin.z - 0.1f;
        } else {
            if (((entity->m_typeStatus & 7) != 2) || (((CVehicle*)param_2)->m_nVehicleSubType != 3))
                goto LAB_006f723f;
            m_vecBoundingMin.y = -m_vecBoundingMax.y;
            m_vecBoundingMax.z = m_vecBoundingMin.z * -1.1f;
            fVar2 = m_vecBoundingMin.z * 0.85f;
        }
        goto LAB_006f7239;
    }
    switch ((unsigned short)param_2->m_modelIndex) {
        case 0x1be:
            fVar2 = 0.9f;
            m_vecBoundingMax.y = m_vecBoundingMax.y * fVar2;
            m_vecBoundingMin.y = fVar2 * m_vecBoundingMin.y;
            goto LAB_006f723f;
        default:
            fVar2 = m_vecBoundingMax.y * 1.05f;
            goto LAB_006f716d;
        case 0x1c4:
            m_vecBoundingMax.y = m_vecBoundingMax.y * 1.25f;
            m_vecBoundingMin.y = m_vecBoundingMin.y * 0.83f;
            goto LAB_006f723f;
        case 0x1c5:
        case 0x1ed:
            goto switchD_006f7067_caseD_1c5;
        case 0x1c6:
            m_vecBoundingMax.y = m_vecBoundingMax.y * 1.3f;
            fVar2 = m_vecBoundingMin.y * 0.82f;
            goto LAB_006f70ca;
        case 0x1d8:
            m_vecBoundingMax.y = m_vecBoundingMax.y * 1.1f;
            m_vecBoundingMin.y = m_vecBoundingMin.y * 0.9f;
            fVar2 = m_vecBoundingMin.z - 0.3f;
            break;
        case 0x1d9:
            m_vecBoundingMax.y = m_vecBoundingMax.y * 1.3f;
            fVar2 = m_vecBoundingMin.y * 0.9f;
        LAB_006f70ca:
            m_vecBoundingMin.y = fVar2;
            fVar2 = m_vecBoundingMin.z - 0.2f;
            break;
        case 0x1e4:
            fVar2 = m_vecBoundingMax.y * 1.1f;
        LAB_006f716d:
            m_vecBoundingMax.y = fVar2;
        switchD_006f7067_caseD_1c5:
            m_vecBoundingMin.y = m_vecBoundingMin.y * 0.9f;
            goto LAB_006f723f;
        case 0x253:
            m_vecBoundingMax.y = m_vecBoundingMax.y * 1.25f;
            m_vecBoundingMin.y = m_vecBoundingMin.y * 0.8f;
            fVar2 = m_vecBoundingMin.z - 0.1f;
    }
LAB_006f7239:
    m_vecBoundingMin.z = fVar2;
LAB_006f723f:
    fVar3 = 0.5f;
    fVar2 = (m_vecBoundingMax.x - m_vecBoundingMin.x) * fVar3;
    m_vecCenterOffset.x = fVar2;
    fVar4 = (m_vecBoundingMax.y - m_vecBoundingMin.y) * fVar3;
    m_vecCenterOffset.y = fVar4;
    fVar3 = (m_vecBoundingMax.z - m_vecBoundingMin.z) * fVar3;
    m_vecCenterOffset.z = fVar3;
    if ((fVar3 <= fVar2) || (fVar3 <= fVar4)) {
        if ((fVar4 <= fVar2) || (fVar4 <= fVar3)) {
            m_vecNormalizedCenterOffset.x = 1.0f;
            m_vecNormalizedCenterOffset.y = fVar4 / fVar2;
        } else {
            m_vecNormalizedCenterOffset.x = fVar2 / fVar4;
            m_vecNormalizedCenterOffset.y = 1.0f;
            fVar2 = fVar4;
        }
        m_vecNormalizedCenterOffset.z = fVar3 / fVar2;
    } else {
        m_vecNormalizedCenterOffset.x = fVar2 / fVar3;
        m_vecNormalizedCenterOffset.y = fVar4 / fVar3;
        m_vecNormalizedCenterOffset.z = 1.0f;
    }
    m_fNumCheckedPoints = 1.0f;
    this->m_bInWater = 0;
    m_fEntityWaterImmersion = 0.0f;
    m_vecTurnPoint.x = 0.0f;
    m_vecTurnPoint.y = 0.0f;
    m_vecTurnPoint.z = 0.0f;
    if (param_2->m_matrix == 0) {
        pos = param_2->m_placement.GetPos();
    } else {
        pos = &param_2->m_matrix->pos;
    }
    m_vecPos.x = pos->x;
    m_vecPos.y = pos->y;
    m_vecPos.z = pos->z;
    m_vecInitialZPos.x = 0.0f;
    m_vecInitialZPos.y = 0.0f;
    m_vecInitialZPos.z = m_vecPos.z;
    m_fBuoyancy = param_3_f;
    m_fWaterLevel = field_68 + m_fWaterLevel;
    return;
}


// 0x6f7440
bool CBuoyancy::ProcessBuoyancyBoat(CVehicle* a2, float a3, CVector* a4, CVector* a5v, bool a6) {
    float* a5 = &a5v->x;
    CVehicle* p2 = a2;
    float* p;
    float pos[3];
    float sc;
    float y, z;
    int k;
    int outer;

    if (p2->m_matrix == 0) p = &p2->m_placement.x;
    else p = &p2->m_matrix->pos.x;
    pos[0] = p[0];
    pos[1] = p[1];
    pos[2] = p[2];
    unsigned int r = GetWaterLevel(pos[0], pos[1], pos[2], &m_fWaterLevel,
                                   ((a2->m_physicalFlags) >> 0x1b) & 1, 0)
                         ? 1u
                         : 0u;
    if (!(char)r) return false;

    m_EntityMatrix = *p2->m_matrix; // 0x5b1e10
    PreCalcSetup((CPhysical*)a2, a3);

    k = 0;
    outer = 3;
    sc = 1.0f / ((this->m_vecBoundingMax.z - this->m_vecBoundingMin.z) * (float)9.0);
    y = this->m_vecBoundingMin.x;
    do {
        z = this->m_vecBoundingMin.y;
        int inner = 3;
        int iVar8 = k;
        do {
            float s48[3] = {y, z, 0.0f};
            float n[3] = {0.0f, 0.0f, 1.0f};
            int hit = 0;
            float t[3];
            // the asm pushes the normal [ebp-0xc] (= n), the state [ebp-0x70] (= hit), the offset [ebp-0x44] (= s48), &m_vecInitialZPos
            FindWaterLevelNorm(&m_vecInitialZPos, (CVector*)s48, (tWaterLevel*)&hit, (CVector*)n);
            (void)t;
            float c3 = (float)0.0 * g_94a7c0;
            float c4 = g_94a7c0;
            float v0 = c3 + n[0];
            float v1 = c3 + n[1];
            float v2 = g_94a7c0 + n[2];
            float inv = 1.0f / (g_94a7c0 + 1.0f);
            float w[3] = {inv * v0, v1 * inv, inv * v2};
            (void)c4;
            switch ((unsigned short)p2->m_modelIndex) {
                case 0x1be:
                case 0x1c4:
                case 0x1ed:
                case 0x253:
                    gBranchDraft_94a6f0 = g_94a784[iVar8 / 4];
                    break;
                default:
                    gBranchDraft_94a6f0 = g_94a6f4[iVar8 / 4];
                    break;
                case 0x1d8:
                case 0x1d9:
                    gBranchDraft_94a6f0 = g_94a760[iVar8 / 4];
                    break;
                case 0x1e4:
                    gBranchDraft_94a6f0 = g_94a73c[iVar8 / 4];
                    break;
            }
            float cur[3] = {c3, c3, c3};
            (void)cur;
            n[0] = w[0];
            n[1] = w[1];
            n[2] = w[2];
            if (hit != 0) {
                float fl = SimpleSumBuoyancyData((CVector*)s48, (tWaterLevel)hit);
                float fVar3 = this->m_fBuoyancy * (fl * sc) * gTimeStep;
                float q[3] = {y, z, 0.0f};
                float* pq = &Multiply3x3_MV((CVector*)q, p2->m_matrix, (CVector*)q)->x;
                float rr[3];
                CVector at;
                at.x = pq[0];
                at.y = pq[1];
                at.z = pq[2];
                float* pn = &((CPhysical*)p2)->GetSpeedAtPoint((CVector*)rr, at)->x;
                float d = n[1] * pn[1] + n[0] * pn[0] + n[2] * pn[2];
                float fVar2 = 1.0f - p2->m_pHandling->m_fSuspensionDampingLevel * d;
                if (fVar2 < 0.0f) fVar2 = 0.0f;
                fVar2 = fVar2 * fVar3;
                a5[2] = fVar2 + a5[2];
                if (a6 == 0) {
                    float imp[3] = {fVar2 * n[0], fVar2 * n[1], n[2] * fVar2};
                    float* pw = &Multiply3x3_MV((CVector*)imp, &m_EntityMatrix, (CVector*)s48)->x;
                    CVector impV, pwV;
                    impV.x = imp[0];
                    impV.y = imp[1];
                    impV.z = imp[2];
                    pwV.x = pw[0];
                    pwV.y = pw[1];
                    pwV.z = pw[2];
                    ((CPhysical*)p2)->ApplyTurnForce(impV, pwV);
                }
            }
            iVar8 += 0xc;
            inner--;
            z = this->m_vecCenterOffset.y + z;
        } while (inner != 0);
        k += 4;
        outer--;
        y = this->m_vecCenterOffset.x + y;
    } while (outer != 0);

    this->m_fEntityWaterImmersion = this->m_fEntityWaterImmersion * sc;
    float* pa = &Multiply3x3_MV((CVector*)pos, &m_EntityMatrix, &m_vecTurnPoint)->x;
    a4->x = pa[0];
    a4->y = pa[1];
    a4->z = pa[2];
    if (this->m_bProcessingBoat != 0) return 1;
    return this->m_bInWater;
}

// 0x6f78a0
// Splashes along the segment argA..argB (boats: the hull edges; peds: argA == argB, a point), thrown along argV.
// argV is overwritten in the loop (the original works on its own argument slot).
void CBuoyancy::AddSplashParticles(CPhysical* entity, CVector argA, CVector argB, CVector argV, unsigned char argFlag) {
    CPhysical* p = entity;
    float seg[3] = {argB.x - argA.x, argB.y - argA.y, argB.z - argA.z};
    float segLen = (float)sqrt((double)(seg[1] * seg[1] + seg[0] * seg[0] + seg[2] * seg[2]));
    float dir[3] = {p->m_moveSpeed[0], p->m_moveSpeed[1], p->m_moveSpeed[2]};
    float speed = (float)sqrt((double)(dir[1] * dir[1] + dir[0] * dir[0] + dir[2] * dir[2]));
    if (g_94a7c4 < speed) {
        float inv = 1.0f / speed;
        float t0 = dir[0] * inv, t1 = dir[1] * inv, t2 = dir[2] * inv;
        dir[0] = t0 * g_94a7c4;
        dir[1] = t1 * g_94a7c4;
        dir[2] = t2 * g_94a7c4;
        speed = g_94a7c4;
    }
    if ((double)speed <= 0.05000000074505806) return;

    CFxPrtMult mult(1.0f, 1.0f, 1.0f, 0.1f, 0.5f, 1.0f, 0.2f);
    if (argFlag != 0) {
        mult.m_mult[4] = (float)(mult.m_mult[4] * 0.5);
        mult.m_life = (float)(mult.m_life * 0.5);
    }
    int count = (int)(segLen + segLen); // 0x853e30 = _ftol
    if (count < 1) count = 1;
    float zero = 0.0f;
    // inlined vector arithmetic with a zero factor, kept as the original computes it
    float s1[3] = {dir[0] * zero, dir[1] * zero, (float)(dir[2] * -1.0)};
    float A[3] = {(float)(s1[0] * 120.0), (float)(s1[1] * 120.0), (float)(120.0 * s1[2])};
    float mv[3] = {p->m_moveSpeed[0], p->m_moveSpeed[1], p->m_moveSpeed[2] * zero};
    float B[3] = {mv[0] * zero, mv[1] * zero, mv[2] * zero};
    double range = 0.5 - (double)zero;
    for (int i = 0; i < count; ++i) {
        float frac = (float)i / (float)count;
        CVector pt;
        pt.x = seg[0] * frac + argA.x;
        pt.y = seg[1] * frac + argA.y;
        pt.z = seg[2] * frac + argA.z;
        CVector out;
        MultiplyMatrixWithVector(&out, p->m_matrix, &pt); // 0x5b3320
        if ((p->m_typeStatus & 7) != 3) {
            CVector* q = ((CPlaceable*)p)->GetPosition();
            argV.x = out.x - q->x;
            argV.y = out.y - q->y;
            argV.z = out.z - q->z;
        }
        argV.z = 0.0f;
        argV.Normalise(); // 0x5b3380
        float vx = (float)((argV.x * speed) * 60.0), vy = (float)((argV.y * speed) * 60.0), vz = (float)((argV.z * speed) * 60.0);
        CVector vel;
        vel.x = (vx + A[0]) + B[0];
        vel.y = (vy + A[1]) + B[1];
        vel.z = (vz + A[2]) + B[2];
        float r = (float)((double)rand() / 32767.0); // 0x853e0c
        float t = (float)((double)r * range + 0.0);
        out.x = argV.x * t + out.x;
        out.y = argV.y * t + out.y;
        out.z = argV.z * t + out.z;
        gFx.prt_watersplash->AddParticle(&out, &vel, 0.0f, &mult, -1.0f, 1.2f, 0.6f, false); // 0x4b1a90
    }
    if ((p->m_typeStatus & 7) == 3) {
        CPed* ped = (CPed*)p;
        CMatrixLink* mat = p->m_matrix;
        float ang = Draft_54ced0(mat->up.x, mat->up.y, 0.0f, 0.0f);
        float rot = (float)((double)Func_54c9d0(ang) + 180.0);
        CFxPrtMult wakeMult(1.0f, 1.0f, 1.0f, 0.2f, 0.4f, 0.0f, 0.5f);
        CVector wvel = {0.0f, 0.0f, 0.0f};
        CVector fwd;
        CMatrix* m2 = (CMatrix*)p->m_matrix;
        if (m2) {
            fwd.x = m2->up.x;
            fwd.y = m2->up.y;
            fwd.z = m2->up.z;
        } else {
            fwd.x = -(float)sin((double)p->m_placement.heading); // 0x854480
            fwd.y = (float)cos((double)p->m_placement.heading);  // 0x854350
            fwd.z = 0.0f;
        }
        float ox = (float)(fwd.x * 0.4), oy = (float)(fwd.y * 0.4), oz = (float)(fwd.z * 0.4);
        CVector* base = m2 ? &m2->pos : (CVector*)&p->m_placement.x;
        float py = base->y + oy;
        float pz = base->z + oz;
        CVector wpos;
        wpos.x = ox + base->x;
        wpos.y = py;
        wpos.z = pz;
        if (ped->m_intelligence->GetTaskSwim() == 0) { // 0x61d410
            if (ped->m_playerData)
                wpos.z = ped->m_playerData->m_fWaterHeight; // +0x90
            else
                wpos.z = (float)(wpos.z + 0.5);
            gFx.prt_wake->AddParticle(&wpos, &wvel, 0.0f, &wakeMult, rot, 1.2f, 0.6f, false); // 0x4b1a90
            ped->m_audio.Func_4ed9e0(0x4c, 0.0f, 1.0f, 0, 0, 0, 0); // 0x4ed9e0
        }
    }
    AudioEngine.ReportWaterSplash((CPed*)p, -100.0f, 0);
}

// 0x6f7eb0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
// A 3x3 grid of water samples over the bounding box (x outer, y inner: pts[3*ix + iy]); then splashes on the
// edges between neighbouring samples that lie inside the box's upper half. (The draft had the grid as three
// separate float arrays written across their bounds.)
void CBuoyancy::SimpleCalcBuoyancy(CPhysical* entity) {
    CVector pts[9];
    CVector* pt = pts;
    float x = this->m_vecBoundingMin.x;
    for (int ix = 0; ix < 3; ix++) {
        float y = this->m_vecBoundingMin.y;
        for (int iy = 0; iy < 3; iy++) {
            pt->x = pt->y = pt->z = 0.0f;
            CVector sample = {x, y, 0.0f};
            unsigned int level;
            FindWaterLevel(&m_vecInitialZPos, &sample, (tWaterLevel*)&level);
            gBranchDraft_94a6f0 = 1.0f; // the original stores the bits 0x3f800000
            if (level == 0) {
                pt->z = this->m_vecBoundingMin.z;
            } else {
                SimpleSumBuoyancyData(&sample, (tWaterLevel)level);
                *pt = sample;
            }
            pt++;
            y += this->m_vecCenterOffset.y;
        }
        x += this->m_vecCenterOffset.x;
    }
    float height = this->m_vecBoundingMax.z - this->m_vecBoundingMin.z;
    this->m_fEntityWaterImmersion = this->m_fEntityWaterImmersion / (height * (float)9.0);
    float mid = height * (float)0.5 + this->m_vecBoundingMin.z;
    float top = this->m_vecBoundingMax.z;
#define IN_BAND(v) (mid < (v).z && (v).z < top)
    for (int i = 0; i < 2; i++) {
        if (IN_BAND(pts[3 * i]) && IN_BAND(pts[3 * i + 3])) {
            CVector dir = {0.0f, -1.0f, 0.0f};
            AddSplashParticles(entity, pts[3 * i], pts[3 * i + 3], dir, 0); // 0x6f803e
        }
        if (IN_BAND(pts[3 * i + 2]) && IN_BAND(pts[3 * i + 5])) {
            CVector dir = {0.0f, 1.0f, 0.0f};
            AddSplashParticles(entity, pts[3 * i + 2], pts[3 * i + 5], dir, 0); // 0x6f80d6
        }
    }
    for (int j = 0; j < 2; j++) {
        if (IN_BAND(pts[j]) && IN_BAND(pts[j + 1])) {
            CVector dir = {-1.0f, 0.0f, 0.0f};
            AddSplashParticles(entity, pts[j], pts[j + 1], dir, 0); // 0x6f8188
        }
        if (IN_BAND(pts[6 + j]) && IN_BAND(pts[7 + j])) {
            CVector dir = {1.0f, 0.0f, 0.0f};
            AddSplashParticles(entity, pts[6 + j], pts[7 + j], dir, 0); // 0x6f8220
        }
    }
#undef IN_BAND
}


// the water level under the entity, then the forces: peds by their submerged fraction (+0xbc of
// 1.9 units), others through 0x6f7eb0; true when in water (+0xba) or 0x6f6b60 says so
// 0x6f8240
bool CBuoyancy::ProcessBuoyancy(CPhysical* entity, float buoyancy, CVector* force, CVector* torque) {
    CPhysical* e = entity;
    CVector* ep = e->m_matrix ? &e->m_matrix->pos : e->m_placement.GetPos();
    CVector pos = *ep;
    float* level = &m_fWaterLevel;
    if (!GetWaterLevel(pos.x, pos.y, pos.z, level, (entity->m_physicalFlags >> 27) & 1, 0))
        return false;
    m_EntityMatrix = *e->m_matrix; // 0x5b1e10
    PreCalcSetup(entity, buoyancy);
    if ((e->m_typeStatus & 7) == 3) {
        ((CEntity*)e)->GetColModel();
        CVector* p2 = e->m_matrix ? &e->m_matrix->pos : e->m_placement.GetPos();
        m_bInWater = true;
        float t = (float)(*level - p2->z - -1.0);
        float* sub = &m_fEntityWaterImmersion;
        *sub = (float)(t / 1.899999976158142);
        if (1.0f < *sub)
            *sub = 1.0f;
        else if (0.0f > *sub) {
            *sub = 0.0f;
            m_bInWater = false;
        }
        this->m_vecTurnPoint.x = 0.0f;
        this->m_vecTurnPoint.y = 0.0f;
        this->m_vecTurnPoint.z = 0.0f;
        if (0.0f < *sub && 1.0f > *sub) {
            CVector* p3 = e->m_matrix ? &e->m_matrix->pos : e->m_placement.GetPos();
            CVector at;
            at.x = 0.0f;
            at.y = 0.0f;
            at.z = *level - p3->z;
            CVector tmp;
            CVector* f = ((CEntity*)e)->GetForward(&tmp);
            CVector n;
            n.x = -f->x;
            n.y = -f->y;
            n.z = -f->z;
            AddSplashParticles(entity, at, at, n, 1); // the asm pushes `at` twice, then n
        }
    } else
        SimpleCalcBuoyancy(entity);
    float r = (float)(unsigned char)CalcBuoyancyForce(entity, force, torque);
    if (m_bProcessingBoat)
        return true;
    return r != 0.0f;
}

// 0x89c620 target: ??__Eg_ca8964@@YAXXZ
extern float gWakeLifetime;       // 0x94a624
// 0x89c640 target: ??__Eg_ca8968@@YAXXZ
// 0x89c660 target: ??__Eg_cac8f0@@YAXXZ
// 0x89c680 target: ??__Eg_cac904@@YAXXZ
// 0x89c6a0 target: ??__Eg_cac908@@YAXXZ
// 0x89c6c0 target: ??__Eg_cac90c@@YAXXZ
// 0x89c6e0 target: ??__Eg_cac930@@YAXXZ

// the implicit ctor/dtor: only the matrix at +0xc (0xcac944) has a dtor, its ctor is empty
// 0x89c700 target: ??__EgBuoyancy@@YAXXZ
// 0x89de70 target: ??__FgBuoyancy@@YAXXZ

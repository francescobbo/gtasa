#include "DamageMgr.h"
#include "Maths.h"
#include "DataGlobals.h"
#include "RdataConsts.h"
#include "StreamingInfo_407.h"
#include "DamageMgr.h"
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
extern char gCutsceneProcessing;
extern float gTimeStep;
bool GetWaterLevel(float x, float y, float z, float* level, bool waves, CVector* normal);
extern char gVehicleNames[2940];
extern float gWakeLifetime;
bool __stdcall Func_6f5330(int a0, unsigned int* a1, char* a2);
float Draft_54ced0(float x1, float y1, float x2, float y2);
float Func_54c9d0(float param_1);

int AddCarGenerator(float x, float y, float z, float angle, int model, short c1, short c2, unsigned char force, unsigned char alarm, unsigned char lock, unsigned short minDelay, unsigned short maxDelay, unsigned char ipl, unsigned char flag2);
void RemoveCarGeneratorsForIpl(unsigned char ipl);
void InitCarGenerators();
void Process_6f5240();
void InitCranes();
void Func_6f52e0();
bool Func_6f52f0();
bool Func_6f5300(CVehicle*);
bool Func_6f89f0(short a0);
void __stdcall Func_6f8540(tHandlingData* o);
bool __stdcall Func_6f5330(int a0, unsigned int* a1, char* a2);

extern float gDoorMaxSpeed_6f5;
extern float gDoorOpenThreshold_6f5;
extern float g_94a640;
extern float g_ca8964;
extern float g_ca8968;
extern float g_94a668;
extern float g_cac8f0;
extern float g_94a67c;
extern float g_cac904;
extern float g_94a6ac;
extern float g_cac908;
extern float g_94a6d8;
extern float g_cac90c;
extern float g_94a7b8;
extern float g_cac930;
extern CBuoyancy gBuoyancy;
extern CHandlingMgr gHandlingMgr;
extern float gDamageGroupFactor[7];
extern float gBranchDraft_94a6f0;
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

unsigned char gGeneratorsForced; // 0xca8970
unsigned char gCarGenProcessCounter; // 0xca8971 name: Android CTheCarGenerators::ProcessCounter
CSpecialPlateHandler gSpecialPlateHandler; // 0xca8978
CCarGenerator gCarGenerators[500]; // 0xca8a70
int gNumCarGenerators; // 0xca8974
unsigned gStaticGuard_cac900; // 0xcac900
CVector gStaticOffs_cac8f4; // 0xcac8f4

// 0x6f3e60
float CCarGenerator::Func_6f3e60() { return m_nAngle * 0.02454369328916073; }

// 0x6f3e80
void CCarGenerator::Func_6f3e80(float a0) { m_nAngle = (unsigned char)(int)(a0 * 40.7436637878418); }

// 0x6f3ec0
float CTrainNode::Func_6f3ec0() { return z * 0.125; }

// 0x6f3ee0
float CCarGenerator::Func_6f3ee0() { return nY * 0.125; }

// 0x6f3f00
float CCarGenerator::Func_6f3f00() { return nZ * 0.125; }

// 0x6f3f20
void CTrainNode::Func_6f3f20(float a0) { z = (int)(a0 * 8.0); }

// 0x6f3f40
void CCarGenerator::Func_6f3f40(float a0) { nY = (int)(a0 * 8.0); }

// 0x6f3f60
void CCarGenerator::Func_6f3f60(float a0) { nZ = (int)(a0 * 8.0); }

// the name stored for `id` copied to `out` ("" if none); its index or -1
// 0x6f3fa0
int CSpecialPlateHandler::Find(int id, char* out) {
    out[0] = 0;
    if (m_nCount == 0)
        return -1;
    for (int i = 0; i < 15; i++)
        if (m_plateTextEntries[i].m_nCarGenId == id) {
            strcpy(out, m_plateTextEntries[i].m_szPlateText);
            return i;
        }
    return -1;
}

// 0x6f4000
void CSpecialPlateHandler::Add(int id, const char* name) {
    if (m_nCount == 15)
        return;
    m_plateTextEntries[m_nCount].m_nCarGenId = id;
    strcpy(m_plateTextEntries[m_nCount].m_szPlateText, name);
    m_nCount++;
}

// 0x6f4040
void CSpecialPlateHandler::Remove(int index) {
    if (index >= 0 && m_nCount != 0) {
        m_plateTextEntries[index].m_nCarGenId = -1;
        m_plateTextEntries[index].m_szPlateText[0] = 0;
        if (index < m_nCount + -1)
            m_plateTextEntries[index] = m_plateTextEntries[m_nCount - 1];
        m_nCount = m_nCount + -1;
    }
}

// 0x6f40a0
void CCarGenerator::Func_6f40a0() { count = 0; }

// Car generators (0x20 each at 0xca8a70, 500): model +0, colours +2/+3, position * 8 +4..+8, angle
// byte +0xa, alarm +0xb, door lock +0xc, flags +0xd, delays +0xe/+0x10, timer +0x14, vehicle +0x18,
// count +0x1a, ipl +0x1c, in use +0x1d. Fields by offset.

extern unsigned char gPlayerIndex;             // 0xc100bc
CVector* FindPlayerCoors_560f20(int player);   // 0x560f20
CVector* FindPlayerSpeed(int player);          // 0x560d60
CVehicle* Func_560e30(int player);                 // 0x560e30
bool Func_73e3d0(CVector p, float r);      // 0x73e3d0

// 0x6f40c0
void CCarGenerator::Func_6f40c0(float a0, float a1, float a2, float a3, short a4, short a5, short a6, unsigned char a7, unsigned char a8, unsigned char a9, unsigned short a10, unsigned short a11, unsigned char a12, unsigned char a13) {
    nX = (short)(int)(a0 * 8.0);
    nY = (short)(int)(a1 * 8.0);
    nZ = (short)(int)(a2 * 8.0);
    float f = (float)(a3 * 0.01745329238474369);
    m_nAngle = (char)(int)(f * 40.7436637878418);
    m_nModelId = a4;
    m_nPrimaryColor = (unsigned short)a5 == 0xffff ? (char)0xff : (char)a5;
    m_nSecondaryColor = (unsigned short)a6 == 0xffff ? (char)0xff : (char)a6;
    m_nAlarmChance = (char)a8;
    m_nDoorLockChance = (char)a9;
    m_nMinDelay = a10;
    m_nMaxDelay = a11;
    // flag bits: bit4 from a13, bit1 from a7, the rest kept (bit0 always cleared)
    m_nFlags = (char)(((a13 & 1) << 4) | ((a7 & 1) << 1) | (m_nFlags & 0xe4));
    m_nNextGenTime = gTimeMs + 1;
    m_nVehicleHandle = -1;
    count = 0;
    m_nIplId = (char)a12;
    m_used = 1;
}

// whether the generator may create its vehicle now: player in range (and not looking at a vehicle
// model's spot), area matches (z >= 950 = interior), and the player not heading towards it when near
// 0x6f41c0
bool CCarGenerator::CheckIfWithinRangeOfAnyPlayers() {
    CVector* pp = FindPlayerCoors_560f20(gPlayerIndex);
    float gx = nX * 0.125;
    float dx = pp->x - gx;
    float gy = nY * 0.125;
    float dy = pp->y - gy;
    float gz = nZ * 0.125;
    float dz = fabsf(pp->z - gz);
    bool visible = false;
    if (dz > 50.0)
        return false;
    float dist = sqrtf(dx * dx + dy * dy);
    if (m_nModelId > 0 && ((CVehicleModelInfo*)gModelInfos[m_nModelId])->m_nVehicleType == 5 && dist < gCamera.GenerationDistMultiplier * 240.0) {
        CVector c;
        c.x = gx;
        c.y = gy;
        c.z = gz;
        if (gCamera.IsSphereVisible(&c, 0.0f)) {
            c.x = (float)(nX * 0.125);
            c.y = (float)(nY * 0.125);
            c.z = (float)(nZ * 0.125);
            if (!Func_73e3d0(c, 0.0f))
                visible = true;
        }
    }
    if (!(dist < gCamera.GenerationDistMultiplier * 160.0) && !visible) {
        if (m_nFlags & 1)
            m_nFlags &= ~1;
        return false;
    }
    if (!gGeneratorsForced) {
        if (m_nFlags & 1)
            return false;
        gz = nZ * 0.125;
        if (950.0 <= gz && gCurrArea == 0)
            return false;
        if (950.0 > gz && gCurrArea != 0)
            return false;
        if (gCamera.GenerationDistMultiplier * 160.0 - 20.0 > dist && !(m_nFlags & 2))
            return false;
        CVector* sp = FindPlayerSpeed(-1);
        float dot = sp->y * dy + sp->x * dx;
        if (dot > 0.0f)
            return false;
        return true;
    }
    return true;
}

// a parked car generator in the first free slot (angle in degrees); its index or -1
// 0x6f4420
int AddCarGenerator(float x, float y, float z, float angle, int model, short c1, short c2,
                    unsigned char force, unsigned char alarm, unsigned char lock, unsigned short minDelay,
                    unsigned short maxDelay, unsigned char ipl, unsigned char flag2) {
    if (model != -1 && (model < 400 || model > 0x276))
        return -1;
    for (int i = 0; i < 500; i++) {
        CCarGenerator* g = &gCarGenerators[i];
        if (g->m_used)
            continue;
        g->nX = (short)(x * 8.0);
        g->nY = (short)(y * 8.0);
        g->nZ = (short)(z * 8.0);
        g->m_nModelId = (short)model;
        g->m_nAngle = (unsigned char)(int)(angle * (PI / 180.0f) * 40.743663787841797);
        g->m_nPrimaryColor = c1 == -1 ? 0xff : (unsigned char)c1;
        g->m_nSecondaryColor = c2 == -1 ? 0xff : (unsigned char)c2;
        g->m_nDoorLockChance = lock;
        g->m_nVehicleHandle = -1;
        g->m_nMinDelay = minDelay;
        g->m_nAlarmChance = alarm;
        g->m_nMaxDelay = maxDelay;
        g->m_nNextGenTime = gTimeMs + 1;
        g->count = 0;
        gNumCarGenerators++;
        g->m_nFlags = (unsigned char)((((flag2 & 1) * 8) | (force & 1)) * 2) | (g->m_nFlags & 0xe4);
        g->m_nIplId = ipl;
        g->m_used = 1;
        return i;
    }
    return -1;
}

// frees every car generator that came from the IPL slot
// 0x6f4570
void RemoveCarGeneratorsForIpl(unsigned char ipl) {
    for (int i = 0; i < 500; i++)
        if (gCarGenerators[i].m_nIplId == ipl) {
            gCarGenerators[i].m_used = 0;
            gCarGenerators[i].m_nIplId = 0;
            gNumCarGenerators--;
        }
}

// name: Android CTheCarGenerators::Init (same body)
// 0x6f45e0
void InitCarGenerators() {
    gNumCarGenerators = 0;
    gCarGenProcessCounter = 0;
    gGeneratorsForced = 0;
    gSpecialPlateHandler.m_nCount = 0;
    for (int i = 0; i < 15; i++) {
        gSpecialPlateHandler.m_plateTextEntries[i].m_nCarGenId = -1;
        gSpecialPlateHandler.m_plateTextEntries[i].m_szPlateText[0] = 0;
    }
    for (int i = 0; i < 500; i++)
        gCarGenerators[i].m_used = 0; // 0xca8a70 + 0x1d = 0xca8a8d
}

// 0x6f4630
void CCarGenerator::SwitchOn() {
    count = -1;
    m_nNextGenTime = gTimeMs + 4;
}

void FindObjectsInRange(CVector* pos, float radius, bool flat, short* count, short max, CEntity** out,
                        bool buildings, bool vehicles, bool peds, bool objects, bool dummies); // 0x581ea0
static inline CVector* EntityPos_6f4(CEntity* e) {
    CPlaceable* pl = (CPlaceable*)e;
    return pl->m_matrix ? &pl->m_matrix->pos : pl->m_placement.GetPos();
}

// whether a vehicle or ped overlaps the spot (vertically, within the model's bounds); sets flag 1 then
// 0x6f4650
bool CCarGenerator::CheckForBlockage(int modelId) {
    CColModel* col = gModelInfos[modelId]->m_pColModel;
    float radius = col ? col->m_boundSphere.m_radius : 2.0f;
    CVector pos;
    pos.x = nX * 0.125;
    pos.y = nY * 0.125;
    pos.z = nZ * 0.125;
    short n;
    CEntity* list[8];
    FindObjectsInRange(&pos, radius, true, &n, 8, list, false, true, true, false, false);
    for (int i = 0; i < n; i++) {
        CEntity* e = list[i];
        CColModel* ecol = gModelInfos[e->m_modelIndex]->m_pColModel;
        if (gModelInfos[modelId]->m_pColModel) {
            CColModel* mcol = gModelInfos[modelId]->m_pColModel;
            float gz = nZ * 0.125;
            if (EntityPos_6f4(e)->z + ecol->m_vecMax.z + 1.0 > gz + mcol->m_vecMin.z &&
                EntityPos_6f4(e)->z + ecol->m_vecMin.z - 1.0 < gz + mcol->m_vecMax.z) {
                m_nFlags |= 1;
                return true;
            }
        } else {
            float gz = nZ * 0.125;
            if (EntityPos_6f4(e)->z + ecol->m_vecMax.z + 1.0 > gz - 1.0 && EntityPos_6f4(e)->z + ecol->m_vecMin.z - 1.0 < gz + 1.0) {
                m_nFlags |= 1;
                return true;
            }
        }
    }
    return false;
}

// ---- 0x6f4810: creates the generator's vehicle (callees by address, layouts by offset)
CVector* FindPlayerCoors_560ce0(CVector* out, int player);                                        // 0x560ce0
extern unsigned char gClockHours;                                                             // 0xbfd4c7
extern CIdList gAppropriateCars;            // 0xc9bd50
CZoneInfo* GetZoneInfo(float* pos, CZone** zone); // 0x585e90
void RequestModel_408b00(int id, int flags);       // 0x408b00
bool IsBoatModel(int model);                // 0x4cfad0
float FindGroundZFor2DCoord(float x, float y);               // 0x5829f0
void WorldAdd(class CEntity* e);                                               // 0x57c410
void SetUpCarOccupants(CVehicle* veh, int a, int b, int c, int d, int e); // 0x422980
CPed* AddPed(int type, int model, CVector* p, bool a);              // 0x6301e0
int RandomRange(int lo, int hi);            // 0x407320
void SetClumpPluginInt(void* clump, int a); // 0x767200

// 0x6f4810
void CCarGenerator::DoInternalProcessing() {
    bool night = false;
    if (gClockHours > 21 || gClockHours < 7)
        night = true;
    if (!(m_nFlags & 0x10) && (night ? gCarCounts[3] >= 10 : gCarCounts[3] >= 5))
        return;
    int mi;
    if (m_nModelId < 0) {
        if (m_nModelId != -1 && gStreamingInfo[-m_nModelId].loadState == 1) {
            mi = -m_nModelId;
        } else {
            CVector pp;
            FindPlayerCoors_560ce0(&pp, -1);
            GetZoneInfo(&pp.x, 0);
            mi = gAppropriateCars.ChooseModel(1, 1);
            if (mi < 0)
                return;
            if (((CVehicleModelInfo*)gModelInfos[mi])->m_nVehicleClass == 5)
                return;
            CColModel* col = gModelInfos[mi]->m_pColModel; // the box: m_vecMin, m_vecMax (the first six floats)
            if (col) {
                float len = col->m_vecMax.y - col->m_vecMin.y;
                if (8.0f < len)
                    return;
            }
            m_nModelId = (short)-mi;
            m_nPrimaryColor = m_nSecondaryColor = 0xff;
        }
        if (CheckForBlockage(mi)) {
            m_nNextGenTime += 4;
            return;
        }
    } else {
        if (CheckForBlockage(m_nModelId)) {
            m_nNextGenTime += 4;
            return;
        }
        RequestModel_408b00(m_nModelId, 8);
        mi = m_nModelId;
        if (m_nModelId == 0x24c)
            RequestModel_408b00(0xa8, 8);
    }
    if (gStreamingInfo[mi].loadState != 1)
        return;
    if (mi == 0x24c && m_nModelId == 0x24c && gStreamingInfo[168].loadState != 1)
        return;
    CVehicle* v;
    float z;
    if (IsBoatModel(mi) || mi == 0x1cc || mi == 0x1bf || mi == 0x1a1) {
        char* mem;
        switch (((CVehicleModelInfo*)gModelInfos[mi])->m_nVehicleType) {
            case 3:
                v = (CVehicle*)new CHeli(mi, 3);
                break;
            case 4:
                v = (CVehicle*)new CPlane(mi, 3);
                break;
            case 5:
                v = (CVehicle*)new CBoat(mi, 3);
                break;
            default:
                // sic: for an unexpected vehicle type retail leaves v uninitialized and then uses it.
                break;
        }
        z = (float)(this->nZ * 0.125);
        if (z <= -100.0)
            z = FindGroundZFor2DCoord((float)(nX * 0.125), (float)(nY * 0.125));
        v->m_nExtendedRemovalRange = 0xff;
    } else {
        CVector pt;
        float top = (float)(this->nZ * 0.125);
        pt.x = nX * 0.125;
        pt.y = nY * 0.125;
        pt.z = top <= -100.0 ? 1000.0f : (float)(top + 1.0);
        CColPoint cp;
        CEntity* hit;
        if (!ProcessVerticalLine(&pt, -1000.0f, &cp, &hit, true, false, false, false, false, false, 0))
            return;
        z = cp.point.z;
        char name[12];
        gSpecialPlateHandler.Find(this - gCarGenerators, name);
        if (name[0] && ((CVehicleModelInfo*)gModelInfos[mi])->m_pPlateMaterial)
            ((CVehicleModelInfo*)gModelInfos[mi])->SetCustomCarPlateText(name);
        char* mem;
        switch (((CVehicleModelInfo*)gModelInfos[mi])->m_nVehicleType) {
            case 1:
                v = (CVehicle*)new CMonsterTruck(mi, 3);
                break;
            case 2:
                v = (CVehicle*)new CQuadBike(mi, 3);
                break;
            case 3:
                v = (CVehicle*)new CHeli(mi, 3);
                break;
            case 4:
                v = (CVehicle*)new CPlane(mi, 3);
                break;
            case 6:
                v = (CVehicle*)new CTrain(mi, 3);
                break;
            case 9:
                v = (CVehicle*)new CBike(mi, 3);
                ((CBike*)v)->m_bikeFlags |= 0x10; // sic: also when the pool was full
                break;
            case 10:
                v = (CVehicle*)new CBmx(mi, 3);
                ((CBike*)v)->m_bikeFlags |= 0x10; // sic
                break;
            case 11:
                v = (CVehicle*)new CTrailer(mi, 3);
                break;
            default:
                v = (CVehicle*)new CAutomobile(mi, 3, true);
                break;
        }
        v->GetDistanceFromCentreOfMassToBase();
        v->m_bombFlags &= 0xe7;
        v->m_vehicleFlagBytes[0] &= 0xbf;
        v->SetCollisionLighting(cp.field_24[1]);
    }
    CVehicle* vh = v; // typed view (v is assigned per vehicle subclass above)
    vh->SetIsStatic(0); // virtual slot 4 (0x403e20)
    vh->m_vehicleFlagBytes[0] &= 0xef;
    float h = vh->GetDistanceFromCentreOfMassToBase();
    h = h + z;
    vh->SetPosn((float)(nX * 0.125), (float)(nY * 0.125), h);
    vh->SetOrientation(0.0f, 0.0f, (float)(m_nAngle * 0.02454369328916073));
    vh->m_typeStatus = (vh->m_typeStatus & 7) | 0x20;
    vh->m_nDoorLock = 1;
    vh->m_vehicleFlagBytes[2] ^= ((m_nFlags >> 2) ^ vh->m_vehicleFlagBytes[2]) & 2;
    int join = -1;
    if (!night && (vh->m_modelIndex == 0x213 || vh->m_modelIndex == 0x214)) {
        CVector* p = vh->m_matrix ? &vh->m_matrix->pos : (CVector*)&vh->m_placement;
        CNodeAddress n = gPaths.FindNodeClosestToCoors(*p, 0, 20.0f, false, false, false, false, true);
        if (n.m_wAreaId != 0xffff) {
            CPathNode* node = gPaths.m_pPathNodes[n.m_wAreaId] + n.m_wNodeId;
            if (node->m_nNumLinks) {
                CAutoPilotNodeAddress link = gPaths.m_pNodeLinks[n.m_wAreaId][node->field_10];
                if (gPaths.m_pPathNodes[link.m_wAreaId]) {
                    vh->SetVehicleCreatedBy(1);
                    vh->m_vehicleLowerFlagBytes[0] |= 0x40;
                    vh->m_autoPilot.m_nCruiseSpeed = 7;
                    vh->m_autoPilot.m_nCarMission = 1;
                    vh->m_typeStatus = (vh->m_typeStatus & 7) | 0x18;
                    vh->m_autoPilot.m_currentAddress.m_wAreaId = n.m_wAreaId;
                    vh->m_autoPilot.m_currentAddress.m_wNodeId = n.m_wNodeId;
                    vh->m_autoPilot.m_startingRouteNode = link;
                    vh->m_nExtendedRemovalRange = 0xff;
                    m_nFlags |= 1;
                    join = 4;
                }
            }
        }
    }
    WorldAdd((CEntity*)vh);
    if (join != -1)
        SetUpCarOccupants(vh, join, 0, 0, 0, 99);
    if (mi == 0x24c && m_nModelId == 0x24c && gStreamingInfo[168].loadState == 1) {
        CMatrix* m = vh->m_matrix;
        CVector r;
        r.x = m->right.x * 3.0;
        r.y = m->right.y * 3.0;
        r.z = 3.0 * m->right.z;
        CVector* p = m ? &m->pos : (CVector*)&vh->m_placement;
        CVector at;
        at.y = p->y - r.y;
        at.z = p->z - r.z;
        at.x = p->x - r.x;
        CPed* ped = AddPed(4, 0xa8, &at, 0);
        if (ped) {
            if (!(gStaticGuard_cac900 & 1)) {
                gStaticGuard_cac900 |= 1;
                gStaticOffs_cac8f4.x = 0.0f;
                gStaticOffs_cac8f4.y = 0.0f;
                gStaticOffs_cac8f4.z = 0.6f;
            }
            ped->Func_6040f0((CEntity*)vh, gStaticOffs_cac8f4, 3, 0.0f, 0);
            gBrains.CheckIfNewEntityNeedsScript(ped, 0, 0);
        }
    }
    if (RandomRange(0, 100) < m_nAlarmChance)
        vh->m_nAlarmState = -1;
    if (RandomRange(0, 100) < m_nDoorLockChance)
        vh->m_nDoorLock = 2;
    if (m_nPrimaryColor != 0xff && m_nSecondaryColor != 0xff) {
        vh->m_nPrimaryColor = m_nPrimaryColor;
        vh->m_nSecondaryColor = m_nSecondaryColor;
    } else if (m_nModelId < -1) {
        m_nPrimaryColor = vh->m_nPrimaryColor;
        m_nSecondaryColor = vh->m_nSecondaryColor;
    }
    SetClumpPluginInt(vh->m_rwObject, 0);
    int idx = (CVehiclePoolSlot*)vh - gVehiclePool->objects;
    m_nVehicleHandle = (short)(gVehiclePool->GetFlagsByte(idx) + (idx << 8));
    if (count < -1) // sic: count is unsigned, never true
        count--;
    m_nNextGenTime = gTimeMs + 4;
}

extern char gCutsceneProcessing;                         // 0xbd6f3e
// creates the vehicle when due and allowed; once the player has taken it over (status 0), the next
// attempt is a minute later
// 0x6f51a0
void CCarGenerator::Process() {
    if (m_nVehicleHandle == -1 && (gGeneratorsForced > 0 || gTimeMs >= (unsigned)m_nNextGenTime) && count != 0 &&
        CheckIfWithinRangeOfAnyPlayers())
        DoInternalProcessing();
    if (m_nVehicleHandle == -1)
        return;
    int idx = m_nVehicleHandle >> 8;
    CVehiclePoolSlot* v = (char)gVehiclePool->GetFlagsByte(idx) == (char)m_nVehicleHandle ? &gVehiclePool->objects[idx] : 0;
    if (v == 0) {
        m_nVehicleHandle = -1;
        return;
    }
    if (v->m_typeStatus & 0xf8) // entity status bits
        return;
    m_nNextGenTime += 60000;
    m_nFlags |= 1;
    m_nVehicleHandle = -1;
    v->m_nExtendedRemovalRange = 0;
    if (m_nModelId < 0)
        m_nModelId = -1;
}

// a quarter of the generators per frame, unless the player is in a vehicle or scripts are off
// 0x6f5240
void Process_6f5240() {
    if (Func_560e30(-1) != 0 || gCutsceneProcessing != 0 || gReplayMode == 1)
        return;
    if (++gCarGenProcessCounter == 4)
        gCarGenProcessCounter = 0;
    for (int i = gCarGenProcessCounter; i < 500; i += 4)
        if (gCarGenerators[i].m_used)
            gCarGenerators[i].Process();
    if (gGeneratorsForced > 0)
        gGeneratorsForced--;
}

// name: Android CCranes::InitCranes (ReInitGameObjectVariables order)
// 0x6f52c0
void InitCranes() {}

// 0x6f52e0
void Func_6f52e0() {}

// 0x6f52f0
bool Func_6f52f0() { return false; }

// 0x6f5300
bool Func_6f5300(CVehicle*) { return false; } // the callers push the vehicle (cdecl); the original ignores it

// Constant-return routines retained by retail; original owning type is unestablished.
// 0x6f52d0
char Func_6f52d0() { return 0; }

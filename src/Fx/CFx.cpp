#include "Shadows.h"
#include "PathNode.h"
#include "ColourSet_577.h"
#include <float.h>
#include "Common.h"
#include "ColPoint.h"
#include "Maths.h"
#include <stdlib.h>
#include "AnimManager.h"
#include "rw_min.h"
#include "ModelIndices.h"
#include "DataGlobals.h"
#include "AudioEngine.h"
#include "TaskManager.h"
#include "Text.h"
#include "Camera.h"
#include <stdio.h>
// Dominant class: CFx (0x4a4b-0x4a81, the FX front end; gFx at 0xb125e0). The same address run also holds the
// CSetPiece, shop data, traffic light and stunt jump (CStuntJumpPool) code of 0x49f47b-0x4a2c, and the
// CBox / CTagManager helpers of 0x4a26-0x4a40. Boundary: unproven: one address run, not split (a split by class
// was not done: functions emitted only in the TU that uses them would need their users; see 46f3a0 in the handoff).
#include "Pool.h"
#include <math.h>
#include <new>
#include <string.h>
#include "Vector.h"
#include "Ped.h"
#include "PlayerPed.h"
#include "PedIntelligence.h"
#include "ColModel.h"
#include "Vehicle.h"
#include "Automobile.h"
#include "VehicleModelInfo.h"
#include "Wanted.h"
#include "Fx.h"
#include "ShadowLights.h"
#include "FxManager.h"
#include "RwGlobals.h"
#include "List_4b0300.h"
#include "DamageMgr.h"
#include "CopPed.h"
#include "tasks/TaskComplexClasses.h"
#include "Clothes.h"
#include "Placeable.h"
#include "BaseModelInfo.h"
#include "Timer.h"
#include "Im3DVertex.h"
#include "RpAtomic.h"
#include "DataGlobalsC.h"
#include "AEAudioGameState.h"
#include "PlayerInfo.h"
#include "SurfaceInfos.h"
#include "SetPiece.h"
#include "FxEntitySystem.h"
#include "StuntJump.h"
#include "TagManager.h"
#include "CarPathLink.h"
#include "C2dEffect.h"
#include "rw_api.h"
#include "ShopLayoutEntry.h"
#include "World.h"
#include "Task.h"
#include "PathFind.h"
#include "SurfaceInfos.h"
extern char gCheatActive[0x5c]; // 0x9e0c58
tTagDesc gTagDesc[150]; // 0xb120d8
unsigned short g_93fd7c = 65535; // 0x93fd7c
unsigned short MI_TRAFFICLIGHTS_MIAMI = 65535; // 0x93fd84
unsigned short MI_TRAFFICLIGHTS_3 = 65535; // 0x93fd90
unsigned short MI_TRAFFICLIGHTS_4 = 65535; // 0x93fd94
unsigned short MI_TRAFFICLIGHTS_5 = 65535; // 0x93fd98
unsigned short MI_TRAFFICLIGHTS_GAY = 65535; // 0x93fd9c
char gSetPiecesDebug; // 0xb0d058 name: Android CSetPieces::bDebug
int gNumSetPieces; // 0xb0d05c name: Android CSetPieces::NumSetPieces
int g_b12014_4a2; // 0xb12014
unsigned int gNumPriceModifiers; // 0xb12018 name: Android CShopping::ms_numPriceModifiers
ObjectPool<CStuntJump>* gStuntJumpPool; // 0xb120b8 name: Android CStuntJumpManager::mp_poolStuntJumps
CStuntJump* gActiveStuntJump; // 0xb120bc name: Android CStuntJumpManager::mp_Active
char gStuntJumpHitReward; // 0xb120c1 name: Android CStuntJumpManager::m_bHitReward
int gStuntJumpTimer; // 0xb120c4 name: Android CStuntJumpManager::m_iTimer
int gStuntJumpState; // 0xb120c8 name: Android CStuntJumpManager::m_jumpState
int gUSJCount; // 0xb120cc
unsigned int gNumStuntJumpsCompleted; // 0xb120d0 name: Android CStuntJumpManager::m_iNumCompleted
unsigned int gPreRenderCount; // 0xb12588
int gNumTagged; // 0xb1258c name: Android CTagManager::ms_numTagged
const char* gShopSectionNames[11] = {"None", "CarMods", "CarPaintJobs", "Furniture", "Clothes", "Haircuts", "Tattoos", "Gifts", "Food", "Weapons", "Property"}; // 0x9151f0 None, CarMods, ... Property; name: Android CShopping::ms_sectionNames
unsigned short Func_766a40(void* atomic); // 0x766a40
int g_b0eae4; // 0xb0eae4
char g_b120c0; // 0xb120c0

extern float gWind;    // 0xd0d040 wind strength

// 210 elements of 0x20 (0xb0d068, count at 0xb0d05c): a rectangle and three 2d points, x 4, as shorts

// name: Android CSetPieces::Init, 210 = NUM_SETPIECES, ShutDownForRestart order
// 0x49f480
void InitSetPieces() {
    gNumSetPieces = 0;
    gSetPiecesDebug = 0;
}

// adds an entry (rectangle of the two corners, then three points); ignored when the 210 are used
// 0x49f490
void Func_49f490(unsigned char a0, CSetPiecePoint corner1, CSetPiecePoint corner2,
                 CSetPiecePoint a, CSetPiecePoint b, CSetPiecePoint c, CSetPiecePoint d) {
    int i = gNumSetPieces;
    if (i >= 210)
        return;
    gSetPieces[i].m_nType = a0;
    float minY = corner1.y < corner2.y ? corner1.y : corner2.y;
    float minX = corner1.x < corner2.x ? corner1.x : corner2.x;
    gSetPieces[i].m_minX = (short)(minX * 4.0);
    gSetPieces[i].m_minY = (short)(minY * 4.0);
    float maxY = corner1.y > corner2.y ? corner1.y : corner2.y;
    float maxX = corner1.x > corner2.x ? corner1.x : corner2.x;
    gSetPieces[i].m_maxX = (short)(maxX * 4.0);
    gSetPieces[i].m_maxY = (short)(maxY * 4.0);
    gSetPieces[i].m_spawnCoord1[0] = (short)(a.x * 4.0);
    gSetPieces[i].m_spawnCoord1[1] = (short)(a.y * 4.0);
    gSetPieces[i].m_targetCoord1[0] = (short)(b.x * 4.0);
    gSetPieces[i].m_targetCoord1[1] = (short)(b.y * 4.0);
    gSetPieces[i].m_spawnCoord2[0] = (short)(c.x * 4.0);
    gSetPieces[i].m_spawnCoord2[1] = (short)(c.y * 4.0);
    gSetPieces[i].m_targetCoord2[0] = (short)(d.x * 4.0);
    gSetPieces[i].m_targetCoord2[1] = (short)(d.y * 4.0);
    gNumSetPieces = i + 1;
}

// world / spawn helpers used by the roadblock-style entries below (other slices; signatures from their definitions)
void FindObjectsInRange(CVector* pos, float radius, bool flat, short* count, short max, CEntity** out,
                        bool buildings, bool vehicles, bool peds, bool objects, bool dummies); // 0x581ea0 entities around a point
void WorldAdd(class CEntity* e);                                                                        // 0x57c410
void WorldRemove(class CEntity* e);                                                                     // 0x57c480
int GetLoadedCopCar(int noFifth);                                                              // 0x407ef0

// a cop on the ground at (x, y) when nothing stands there
// 0x49f600
void* CSetPiece::TryToGenerateCopPed(float x, float y) {
    CVector p;
    p.x = x;
    p.y = y;
    p.z = 1000.0f;
    CColPoint colPoint;
    CEntity* hit;
    if (ProcessVerticalLine(&p, -1000.0f, &colPoint, &hit, true, false, false, false, true, false, 0))
        p.z = colPoint.point.z + 0.9f;
    short count;
    FindObjectsInRange(&p, 0.6f, false, &count, 16, 0, false, true, true, false, false);
    if (count != 0)
        return 0;
    CCopPed* ped = new CCopPed(0);
    CMatrix* m = ped->m_matrix;
    m->pos.x = p.x;
    m->pos.y = p.y;
    m->pos.z = p.z;
    WorldAdd((CEntity*)ped);
    return ped;
}

// the entry's points, x 0.25
// 0x49f710
CVector2D CSetPiece::GetSpawnCoord1() { return CVector2D(m_spawnCoord1[0] * 0.25, m_spawnCoord1[1] * 0.25); }

// 0x49f750
CVector2D CSetPiece::GetSpawnCoord2() { return CVector2D(m_spawnCoord2[0] * 0.25, m_spawnCoord2[1] * 0.25); }

// 0x49f790
CVector2D CSetPiece::GetTargetCoord1() { return CVector2D(m_targetCoord1[0] * 0.25, m_targetCoord1[1] * 0.25); }

// 0x49f7d0
CVector2D CSetPiece::GetTargetCoord2() { return CVector2D(m_targetCoord2[0] * 0.25, m_targetCoord2[1] * 0.25); }

// a cop car on the road at (x1, y1) facing (x2, y2) when nothing stands there
// 0x49f810
CVehicle* CSetPiece::TryToGenerateCopCar(float x1, float y1, float x2, float y2) {
    int model = GetLoadedCopCar(1);
    if (model < 0)
        return 0;
    CVehicle* veh = new CAutomobile(model, 1, true);
    CVector p;
    p.x = x1;
    p.y = y1;
    p.z = 1000.0f;
    CColPoint colPoint;
    CEntity* hit;
    if (ProcessVerticalLine(&p, -1000.0f, &colPoint, &hit, true, false, false, false, true, false, 0))
        p.z = veh->GetHeightAboveRoad() + colPoint.point.z; // vtable slot 53 (0xd4)
    CVector dir;
    dir.x = x2 - x1;
    dir.y = y2 - y1;
    dir.z = 0.0f;
    dir.Normalise();
    CMatrix* m = veh->m_matrix;
    m->up.x = dir.x;
    m->up.y = dir.y;
    m->up.z = 0.0f;
    m->right.x = dir.y;
    m->right.y = -dir.x;
    m->right.z = 0.0f;
    m->at.x = 0.0f;
    m->at.y = 0.0f;
    m->at.z = 1.0f;
    m->pos.x = p.x;
    m->pos.y = p.y;
    m->pos.z = p.z;
    short count;
    float radius = gModelInfos[veh->m_modelIndex]->m_pColModel->m_boundSphere.m_radius;
    FindObjectsInRange(&p, radius, false, &count, 16, 0, false, true, true, false, false);
    if (count != 0) {
        delete veh;
        return 0;
    }
    veh->ChangeLawEnforcerState(1);
    WorldAdd((CEntity*)veh);
    return veh;
}

CVector* FindPlayerCoors(CVector* out, int player); // 0x560ce0
CVector* FindPlayerSpeed(int player);                  // 0x560d60
void Func_41cf20_41b(CVehicle* veh, bool b);               // 0x41cf20
float FindGroundZFor2DCoord(float x, float y);         // 0x5829f0

// a car set to drive to (tx, ty): mission / cruise state at +0x3b9.., driving style +0x3d0, timers
static void SetupCar_49f(CVehicle* veh, char speed, unsigned short mission, float tx, float ty) {
    CVehicle* v = veh;
    v->m_typeStatus = (v->m_typeStatus & 7) | 0x18;
    v->m_autoPilot.m_nCruiseSpeed = speed;
    v->m_autoPilot.m_nCarDrivingStyle = (unsigned char)mission; // sic: the original's one 16-bit store: low byte m_nCarDrivingStyle, high byte m_nCarMission
    v->m_autoPilot.m_nCarMission = (unsigned char)(mission >> 8);
    v->m_autoPilot.m_speed = (float)v->m_autoPilot.m_nCruiseSpeed;
    v->m_autoPilot.m_vecDestinationCoors.x = tx;
    v->m_autoPilot.m_vecDestinationCoors.y = ty;
    v->m_autoPilot.m_vecDestinationCoors.z = 0.0f;
    v->m_nTimeTillWeNeedThisCar = gTimeMs + 25000;
    Func_41cf20_41b(veh, false);
}

// a car sent off along its heading at 2/3 of its forward vector
static void LaunchCar_49f(CVehicle* veh, unsigned short mission) {
    CVehicle* v = veh;
    v->m_typeStatus = (v->m_typeStatus & 7) | 0x18;
    v->m_autoPilot.m_nCruiseSpeed = 0x10;
    v->m_autoPilot.m_nCarDrivingStyle = (unsigned char)mission; // sic: the original's one 16-bit store: low byte m_nCarDrivingStyle, high byte m_nCarMission
    v->m_autoPilot.m_nCarMission = (unsigned char)(mission >> 8);
    v->m_autoPilot.m_nTempAction = 9;
    v->m_autoPilot.m_nTempActionTime = gTimeMs + 100;
    v->m_nTimeTillWeNeedThisCar = gTimeMs + 10000;
    CMatrix* m = v->m_matrix;
    v->m_vecMoveSpeed.x = m->up.x * 0.6666667f;
    v->m_vecMoveSpeed.y = m->up.y * 0.6666667f;
    v->m_vecMoveSpeed.z = 0.6666667f * m->up.z;
    Func_41cf20_41b(veh, false);
}

// a cop walking to (tx, ty) at the ground height of (zx, zy), then being a cop
static void SetupCop_49f(CCopPed* ped, float zx, float zy, float tx, float ty) {
    float z = FindGroundZFor2DCoord(zx, zy);
    CPed* cp = (CPed*)ped;
    cp->m_nSecondPedFlags |= 0x40;
    cp->m_nTimeTillWeNeedThisPed = gTimeMs + 10000;
    CVector p;
    p.x = tx;
    p.y = ty;
    p.z = z;
    CTaskComplexGoToPointAndStandStill* go = new CTaskComplexGoToPointAndStandStill(6, &p, 0.5f, 2.0f, 0, 0);
    CTaskComplexBeCop* cop = new CTaskComplexBeCop(4, 0, (CTask*)go);
    cp->m_intelligence->m_TaskMgr.SetTask((CTask*)cop, 3, 0);
}

// (point - player) . player speed: < 0 when the player drives towards the point
static double Towards_49f(short px, short py) {
    float x = px * 0.25;
    float y = py * 0.25;
    CVector c, c2;
    double dy = FindPlayerCoors(&c, -1)->y - y;
    double sy = FindPlayerSpeed(-1)->y * dy;
    double dx = FindPlayerCoors(&c2, -1)->x - x;
    return FindPlayerSpeed(-1)->x * dx + sy;
}

// when the player is inside the entry's rectangle (and it hasn't fired in the last 40 s), creates
// the entry's cop cars / cops by its type (+0x1c, 1-8)
// 0x49f9e0
void CSetPiece::Update() {
    if (m_nLastGenerationTime && gTimeMs <= (unsigned)m_nLastGenerationTime + 40000)
        return;
    CVector pos;
    FindPlayerCoors(&pos, -1);
    if ((float)(m_minX * 0.25) > pos.x)
        return;
    if ((float)(m_maxX * 0.25) < pos.x)
        return;
    if ((float)(m_minY * 0.25) > pos.y)
        return;
    if ((float)(m_maxY * 0.25) < pos.y)
        return;
    CVehicle* veh;
    switch (m_nType) {
        case 1:
        case 8: { // on foot: two cars from A to C and from B to D, driving to C / D
            if (((CPed*)FindPlayerPed(-1))->GetWantedLevel() < 1)
                return;
            if (FindPlayerVehicle(-1, false))
                return;
            CVector2D c = GetTargetCoord1(), a = GetSpawnCoord1();
            CVehicle* v1 = TryToGenerateCopCar(a.x, a.y, c.x, c.y);
            if (!v1)
                return;
            CVector2D d = GetTargetCoord2(), b = GetSpawnCoord2();
            CVehicle* v2 = TryToGenerateCopCar(b.x, b.y, d.x, d.y);
            if (!v2) {
                WorldRemove((CEntity*)v1);
                delete v1;
                return;
            }
            char speed = m_nType == 8 ? 0x18 : 4;
            SetupCar_49f(v1, speed, 0x1801, m_targetCoord1[0] * 0.25, m_targetCoord1[1] * 0.25);
            SetupCar_49f(v2, speed, 0x1801, m_targetCoord2[0] * 0.25, m_targetCoord2[1] * 0.25);
            m_nLastGenerationTime = gTimeMs;
            return;
        }
        case 2:
        case 3: { // in a car, driving towards A: one car from A to C
            if (((CPed*)FindPlayerPed(-1))->GetWantedLevel() < 2)
                return;
            if (!FindPlayerVehicle(-1, false))
                return;
            if (Towards_49f(m_spawnCoord1[0], m_spawnCoord1[1]) >= 0.0)
                return;
            CVector2D c = GetTargetCoord1(), a = GetSpawnCoord1();
            veh = TryToGenerateCopCar(a.x, a.y, c.x, c.y);
            if (!veh)
                return;
            LaunchCar_49f(veh, m_nType == 2 ? 0x1a03 : 0x302);
            m_nLastGenerationTime = gTimeMs;
            return;
        }
        case 4:
        case 5: { // on foot: a cop at A walking to C (type 5: and one at B, also walking to C)
            if (((CPed*)FindPlayerPed(-1))->GetWantedLevel() < 1)
                return;
            if (FindPlayerVehicle(-1, false))
                return;
            CVector2D a = GetSpawnCoord1();
            CCopPed* p1 = (CCopPed*)TryToGenerateCopPed(a.x, a.y);
            if (!p1)
                return;
            SetupCop_49f(p1, m_targetCoord1[0] * 0.25, m_targetCoord1[1] * 0.25, m_targetCoord1[0] * 0.25, m_targetCoord1[1] * 0.25);
            if (m_nType == 5) {
                CVector2D b = GetSpawnCoord2();
                CCopPed* p2 = (CCopPed*)TryToGenerateCopPed(b.x, b.y);
                if (!p2) {
                    WorldRemove((CEntity*)p1); // sic: the first cop already has its task
                    delete p1;
                    return;
                }
                SetupCop_49f(p2, m_targetCoord2[0] * 0.25, m_targetCoord2[1] * 0.25, m_targetCoord1[0] * 0.25, m_targetCoord1[1] * 0.25); // sic: walks to C
            }
            m_nLastGenerationTime = gTimeMs;
            return;
        }
        case 6:
        case 7: { // in a car: a car from A to C when driving towards A, one from B to D when towards B
            if (((CPed*)FindPlayerPed(-1))->GetWantedLevel() < 2)
                return;
            if (!FindPlayerVehicle(-1, false))
                return;
            unsigned short mission = m_nType == 6 ? 0x1a03 : 0x302;
            if (Towards_49f(m_spawnCoord1[0], m_spawnCoord1[1]) < 0.0) {
                CVector2D c = GetTargetCoord1(), a = GetSpawnCoord1();
                veh = TryToGenerateCopCar(a.x, a.y, c.x, c.y);
                if (veh) {
                    LaunchCar_49f(veh, mission);
                    m_nLastGenerationTime = gTimeMs;
                }
            }
            if (Towards_49f(m_spawnCoord2[0], m_spawnCoord2[1]) >= 0.0)
                return;
            CVector2D d = GetTargetCoord2(), b = GetSpawnCoord2();
            veh = TryToGenerateCopCar(b.x, b.y, d.x, d.y);
            if (!veh)
                return;
            LaunchCar_49f(veh, mission);
            m_nLastGenerationTime = gTimeMs;
            return;
        }
    }
}

// updates an eighth of the entries per frame
// 0x4a0890
void Func_4a0890() {
    int k = CTimer::m_FrameCounter & 7;
    for (int i = gNumSetPieces * k / 8; i < gNumSetPieces * (k + 1) / 8; i++)
        gSetPieces[i].Update();
}

// 0x4a0900
const char* Func_4a0900(int a0) { return gShopSectionNames[a0]; }

// 0x4a0930
int CFx::Func_4a0930(int a0) { return m_numTris + (a0 << 5) + 180; }

// 0x4a0960
int Func_4a0960(const char* a0) {
    for (int i = 0; i < 11; i++) {
        if (!_stricmp(a0, gShopSectionNames[i])) {
            return i;
        }
    }
    return -1;
}

// shopping.dat stat modifier name -> index ("-" none)
// 0x4a0a70
int GetShopStatIndex_4a0a70(const char* s) {
    if (!strcmp("-", s))
        return -1;
    if (!strcmp("fat", s))
        return 0;
    if (!strcmp("respect", s))
        return 1;
    if (!strcmp("sexy", s))
        return 2;
    if (!strcmp("health", s))
        return 3;
    if (!strcmp("stamina", s))
        return 4;
    return strcmp("calories", s) ? -1 : 5;
}
char* LoadLine(FILE* f); // 0x547000
// skips to "section <name>" at the top nesting level; false at a closing "end" or EOF
// 0x4a0df0
bool FindShopSection_4a0df0(FILE* f, const char* name) {
    int depth = 0;
    for (char* l = LoadLine(f); l; l = LoadLine(f)) {
        if (*l == '#' || !*l)
            continue;
        if (!strncmp(l, "section", 7)) {
            depth++;
            strtok(l, " \t");
            char* n = strtok(0, " \t");
            if (depth == 1 && !_stricmp(name, n))
                return true;
        } else if (l[0] == 'e' && l[1] == 'n' && l[2] == 'd' && --depth < 0)
            return false;
    }
    return false;
}
// the next "section <name>" (its name), or 0 at "end" / EOF
// 0x4a0e90
char* NextShopSection_4a0e90(FILE* f) {
    for (char* l = LoadLine(f); l; l = LoadLine(f)) {
        if (*l == '#' || !*l)
            continue;
        if (!strncmp(l, "section", 7)) {
            strtok(l, " \t");
            return strtok(0, " \t");
        }
        if (l[0] == 'e' && l[1] == 'n' && l[2] == 'd')
            return 0;
    }
    return 0;
}

int Func_4d2a20(int a0);         // 0x4d2a20
int Func_4d2a30(int a0, int a1); // 0x4d2a30

// 0x4a0f90
// e is the player's vehicle (its only caller passes FindPlayerVehicle)
bool Func_4a0f90(int model, CVehicle* e) {
    unsigned short flags = gModelInfos[model]->m_nFlags;
    CVehicleModelInfo* emi = (CVehicleModelInfo*)gModelInfos[e->m_modelIndex];
    if ((flags & 0x100) && (flags & 0x7c00) == 0x800) {
        // the entity's model type (+0x4f) lists the models of this type
        int type = (signed char)emi->field_4f;
        if (Func_4d2a20(type) > 0) {
            int i = 0;
            do {
                if (Func_4d2a30(type, i) == model)
                    return true;
                i++;
            } while (i < Func_4d2a20(type));
        }
        return false;
    }
    if (!(flags & 0x100) && (flags & 0x7c00) == 0x4400) {
        if (e->m_vehicleAudio.m_AuSettings.RadioType != 0)
            return false;
        if (e->m_vehicleAudio.m_AuSettings.BassSetting != 1)
            return true;
        if (e->m_vehicleLowerFlagBytes[2] & 0x10)
            return true;
        return false;
    }
    // 18 model ids in the entity's model info (+0x2d6)
    for (int i = 0; i < 0x12; i++) {
        if (emi->m_anUpgrades[i] == model)
            return true;
    }
    return false;
}

// model index in edi (no stack argument), so the original calls it register-style
// 0x4a1060
void Func_4a1060() {
    int model;
    __asm { mov model, edi }
    CVehicle* veh = FindPlayerVehicle(-1, false);
    CBaseModelInfo* mi_model = gModelInfos[model];
    CVehicleModelInfo* mi_veh = (CVehicleModelInfo*)gModelInfos[veh->m_modelIndex];
    veh->AddVehicleUpgrade(model);
    if (veh->m_nVehicleType != 0)
        return;
    unsigned short flags = mi_model->m_nFlags;
    unsigned int t;
    if (flags & 0x100)
        t = (flags >> 10) & 0x1f;
    else
        t = mi_veh->m_pVehicleStruct->upgrades[(flags >> 10) & 0x1f].parent; // sic: index up to 31, past the 18 slots (same bytes as the original)
    CAutomobile* car = (CAutomobile*)veh;
    switch (t) {
        case 2:
            car->FixTyre(0);
            car->FixTyre(2);
            car->FixTyre(1);
            car->FixTyre(3);
            return;
        case 0xc:
            car->FixPanel(0xc, 5);
            return;
        case 0xd:
            car->FixPanel(0xd, 6);
            return;
        case 0x10:
            car->FixDoor(0x10, 0);
            return;
        case 0x11:
            car->FixDoor(0x11, 1);
            return;
    }
}

// 0x4a1180
void Func_4a1180(int a0) { g_b0eae4 = a0; }

char g_b0eac1_4a2; // 0xb0eac1
int gShopItemIds_b0f5d8[0x230]; // 0xb0f5d8
char gHasBought[0x230]; // 0xb0eae8 name: Android CShopping::ms_bHasBought
extern unsigned char gPlayerIndex; // 0xc100bc
extern CClothes gSavedClothes;          // 0xb12040 (the player's clothes saved before the shop; 0x78 bytes, gta-reversed CPedClothesDesc)
// saves a 0x78-byte block of the current player's ped (+0x480, its +0x4) and sets the flag 0xb0eac1
// 0x4a1190
void Func_4a1190() {
    CPlayerPed* ped = gPlayerInfos[gPlayerIndex].m_ped;
    CPlayerPedData* p = ped->m_playerData;
    gSavedClothes = *p->m_pPedClothesDesc;
    g_b0eac1_4a2 = 1;
}

short g_b0eac4[15]; // 0xb0eac4 15 model slots (-1 = none)
signed char g_b0eaa8[25]; // 0xb0eaa8 25 flags (> 0 = set)
void SetModelIsDeletable(int modelId);                                 // 0x40a060
void LoadAllRequestedModels(bool onlyPriority);                        // 0x40fc00
void RequestVehicleUpgrade(int id, int flags);                     // 0x409010

// 0x4a1350
void Func_4a1350_96c() {
    CVehicle* v = FindPlayerVehicle(-1, false);
    for (int i = 0; i < 15; i++) {
        short* slot = &v->m_anUpgrades[0] + i;
        if (*slot != -1)
            v->RemoveVehicleUpgrade(*slot);
        *slot = g_b0eac4[i];
        if (g_b0eac4[i] != -1)
            RequestVehicleUpgrade(g_b0eac4[i], 10);
    }
    LoadAllRequestedModels(false);
    v->SetupUpgradesAfterLoad();
    for (int i = 0; i < 15; i++)
        if (g_b0eac4[i] != -1)
            SetModelIsDeletable(g_b0eac4[i]);
    if (v->m_nVehicleType == 0) {
        for (int i = 0; i < 25; i++) {
            signed char c = g_b0eaa8[i];
            if (c <= 0)
                continue;
            switch (i - 2) { // the original's jump table; i starts at -2 there
                case 0: ((CAutomobile*)v)->m_damageManager.SetWheelStatus(2, c); break;
                case 2: ((CAutomobile*)v)->m_damageManager.SetWheelStatus(3, c); break;
                case 3: ((CAutomobile*)v)->m_damageManager.SetWheelStatus(0, c); break;
                case 5: ((CAutomobile*)v)->m_damageManager.SetWheelStatus(1, c); break;
                case 10:
                    ((CAutomobile*)v)->m_damageManager.SetPanelStatus(5, c);
                    ((CAutomobile*)v)->SetPanelDamage(5, 1);
                    break;
                case 11:
                    ((CAutomobile*)v)->m_damageManager.SetPanelStatus(6, c);
                    ((CAutomobile*)v)->SetPanelDamage(6, 1);
                    break;
                case 14:
                    ((CAutomobile*)v)->m_damageManager.SetDoorStatus(0, c);
                    ((CAutomobile*)v)->SetDoorDamage(0, 1);
                    break;
                case 15:
                    ((CAutomobile*)v)->m_damageManager.SetDoorStatus(1, c);
                    ((CAutomobile*)v)->SetDoorDamage(1, 1);
                    break;
            }
        }
    }
}

// marks the shop item with that id (the original writes the flag before the array when unknown, sic)
static inline int FindShopItem_4a1(int id) {
    for (int i = 0; i < 0x230; i++)
        if (gShopItemIds_b0f5d8[i] == id)
            return i;
    return -1;
}
// 0x4a15a0
void Func_4a15a0(int id) { gHasBought[FindShopItem_4a1(id)] = true; }

FILE* FileOpen(const char* name, const char* mode);  // 0x5488a0
int FileClose(FILE* f);                              // 0x548970
unsigned HashKeyUpper(const char* s);                // 0x54d090
int FindWeaponType(const char* name);                // 0x7772a0
CBaseModelInfo* GetModelInfoByName(const char* name, int* id); // 0x4cf9a0
int gNumBuyableItems; // 0xb11b58 name: Android CShopping::ms_numBuyableItems
signed char gShopItemStats_b0ed18[0x230][4]; // 0xb0ed18 stat, value, stat, value

// forward declarations for the 0x4a1b80 / 0x4a1fe0 drafts (defined further down in this file or in other units)
char gString[24]; // 0xb12020 current shop name (24: the next global is gNumItemsInShop)
int gNumItemsInShop; // 0xb12038 (name: Android CShopping::ms_numItemsInShop) count of entries written to g_b11b60
int g_b11b60[300]; // 0xb11b60 result list
unsigned int gPriceSectionLoaded; // 0xb12010 name: Android CShopping::ms_priceSectionLoaded
ShopLayoutEntry g_b0ff38_ent[300]; // 0xb0ff38 layout table, 0x18-byte entries (id first, value at +4); 300 entries: gap to next global 0xb11b58 = 7200 bytes
int gPriceModifiers[20][2]; // 0xb0fe98 (name: Android CShopping::ms_priceModifiers) 8-byte entries (id, value); 20 entries: gap to next global 0xb0ff38 = 160 bytes
void AddSignedStatDelta(int stat, float value); // 0x573ee0
void SuspendCounter();                          // 0x57a7e0
void ResumeCounter();                           // 0x57a810
int Func_4a09a0(int key);                       // 0x4a09a0
int ResolveNameToKey(const char* tok, int n);        // 0x4a09d0
void Func_4a1ef0(int a, int b);                 // 0x4a1ef0
void Func_4a1f60(int a, char b);                // 0x4a1f60
void Func_4a1850_lb8(const char* name);         // 0x4a1850
int Func_5bbd20(int a);                         // 0x5bbd20

// 0x4a1b80
// Loads the shop list for `name` from data\shopping.dat ("shops" section, then the section
// named `name`): "type" lines set the current item type, "item" lines add an item id.
// "bought" instead copies the flagged items of the current layout into g_b11b60.
void Func_4a1b80(char* name) {
    if (_stricmp(name, gString) == 0)
        return;
    strcpy(gString, name);
    gNumItemsInShop = 0;
    if (_stricmp("bought", name) == 0) {
        for (int i = 0; i < g_b12014_4a2; i++) {
            ShopLayoutEntry* slot = g_b0ff38_ent + i;
            if (gHasBought[FindShopItem_4a1(slot->id)])
                g_b11b60[gNumItemsInShop++] = slot->id;
        }
        return;
    }
    SuspendCounter();
    FILE* f = FileOpen("data\\shopping.dat", "r");
    if (FindShopSection_4a0df0(f, "shops"))
        FindShopSection_4a0df0(f, name);
    for (char* l = LoadLine(f); l; l = LoadLine(f)) {
        if (*l == '#' || *l == '\0')
            continue;
        if (l[0] == 'e' && l[1] == 'n' && l[2] == 'd')
            break;
        char* tok = strtok(l, " \t");
        if (!strcmp(tok, "type")) {
            char buf[32];
            strcpy(buf, strtok(NULL, " \t"));
            Func_4a1850_lb8(buf);
        } else if (!strcmp(tok, "item")) {
            unsigned int id = ResolveNameToKey(strtok(NULL, " \t"), (int)gPriceSectionLoaded);
            if (gPriceSectionLoaded == 1 && !Func_4a0f90((int)id, FindPlayerVehicle(-1, false)))
                continue;
            g_b11b60[gNumItemsInShop++] = id;
        }
    }
    FileClose(f);
    ResumeCounter();
}

extern float g_91521c_tbl[7]; // 0x91521c (defined below)
extern int gZonesCurrLevel;          // 0xc3099c

// 0x4a1fe0
// Applies the purchase of layout entry `id`: charges the player, applies the item's stat
// modifiers, then does the per-category effect (switch on gPriceSectionLoaded).
void Func_4a1fe0(int id, int unused) { // the script caller (0x4711e8) pushes a second argument (0)
    int slotIdx = 0;
    if (g_b12014_4a2 > 0) {
        ShopLayoutEntry* p = g_b0ff38_ent;
        for (; slotIdx < g_b12014_4a2; slotIdx++, p++)
            if (p->id == id)
                break;
    }
    if (slotIdx >= g_b12014_4a2)
        slotIdx = -1;
    ShopLayoutEntry* slot = g_b0ff38_ent + slotIdx;
    int shopIdx = FindShopItem_4a1(slot->id);

    unsigned int player = gPlayerIndex;
    CPlayerPed* ped = gPlayerInfos[player].m_ped;
    int* block = ped->m_playerData->m_pPedClothesDesc->field_0;
    if (g_b0eac1_4a2)
        block = gSavedClothes.field_0;

    int price = (int)((double)slot->field_4 * g_91521c_tbl[gZonesCurrLevel]);
    gPlayerInfos[player].m_nMoney -= price;
    Func_4a1ef0(gShopItemStats_b0ed18[shopIdx][0], gShopItemStats_b0ed18[shopIdx][1]);
    Func_4a1ef0(gShopItemStats_b0ed18[shopIdx][2], gShopItemStats_b0ed18[shopIdx][3]);
    AddSignedStatDelta(0x3e, (float)price);
    gHasBought[shopIdx] = 1;

    switch (gPriceSectionLoaded) {
        case 1:
            AddSignedStatDelta(0x37, (float)price);
            Func_4a1060();
            return;
        case 2:
            AddSignedStatDelta(0x37, (float)price);
            return;
        case 4:
            AddSignedStatDelta(0xe, (float)price);
            if (block[slot->field_c + 10] != 0)
                Func_4a1f60(Func_4a09a0(block[slot->field_c + 10]), 0);
            ped->m_playerData->m_pPedClothesDesc->Func_5bbec0(id, slot->field_8, slot->field_c);
            if (Func_5bbd20(slot->field_c) == 0 || Func_5bbd20(slot->field_c) == 3 || Func_5bbd20(slot->field_c) == 1 ||
                Func_5bbd20(slot->field_c) == 7 || Func_5bbd20(slot->field_c) == 8) {
                FindPlayerWanted(-1)->ClearWantedLevelAndGoOnParole();
                return;
            }
            return;
        case 5:
            AddSignedStatDelta(0x1f, (float)price);
            if (block[slot->field_c + 10] != 0)
                Func_4a1f60(Func_4a09a0(block[slot->field_c + 10]), 0);
            ped->m_playerData->m_pPedClothesDesc->Func_5bbec0(id, slot->field_8, slot->field_c);
            FindPlayerWanted(-1)->ClearWantedLevelAndGoOnParole();
            return;
        case 6:
            AddSignedStatDelta(0x1e, (float)price);
            ped->m_playerData->m_pPedClothesDesc->Func_5bbec0(id, 0, slot->field_8);
            return;
        case 7:
            ((CPed*)ped)->GiveWeapon(0xe, 0, 0);
            return;
        case 8:
            AddSignedStatDelta(200, 1.0f);
            AddSignedStatDelta(0x14, (float)price);
            return;
        case 9:
            AddSignedStatDelta(0xd, (float)price);
            if (id == 0x30) {
                ped->m_fArmour = (float)gPlayerInfos[player].m_nMaxArmour;
                return;
            }
            ((CPed*)ped)->GiveWeapon(id, slot->field_8, 0);
            ((CPed*)ped)->SetCurrentWeaponSlot(((CPed*)ped)->GetWeaponSlot(id));
            return;
    }
}

// data\shopping.dat "prices" section: per item type (section name) the item key / model / weapon,
// and two stat modifiers
// 0x4a2350
void LoadShopPrices() {
    int type = 0;
    int id;
    g_b12014_4a2 = 0;
    gNumPriceModifiers = 0;
    gNumBuyableItems = 0;
    g_b0eac1_4a2 = 0;
    for (int i = 0; i < 0x230; i++)
        gShopItemIds_b0f5d8[i] = 0;
    memset(gHasBought, 0, 0x230);
    FILE* f = FileOpen("data\\shopping.dat", "r");
    FindShopSection_4a0df0(f, "prices");
    gNumBuyableItems = 0;
    for (char* sec = NextShopSection_4a0e90(f); sec; sec = NextShopSection_4a0e90(f)) {
        for (type = 0; _stricmp(sec, gShopSectionNames[type]);)
            if (++type > 10) {
                type = -1;
                break;
            }
        for (char* l = LoadLine(f); l; l = LoadLine(f)) {
            if (*l == '#' || !*l)
                continue;
            if (l[0] == 'e' && l[1] == 'n' && l[2] == 'd')
                break;
            char* t = strtok(l, " \t,");
            if (type == 4 || type == 6 || type == 5)
                id = HashKeyUpper(t);
            else if (type == 9)
                id = FindWeaponType(t);
            else if (type != 2) {
                id = -1;
                GetModelInfoByName(t, &id);
            }
            int n = gNumBuyableItems;
            gShopItemIds_b0f5d8[n] = id;
            gHasBought[n] = 0;
            strtok(0, " \t,");
            if (type > 3) {
                if (type < 7) {
                    strtok(0, " \t,");
                    strtok(0, " \t,");
                } else if (type == 9)
                    strtok(0, " \t,");
            }
            char* s1 = strtok(0, " \t,");
            char* v1 = strtok(0, " \t,");
            char* s2 = strtok(0, " \t,");
            char* v2 = strtok(0, " \t,");
            n = gNumBuyableItems;
            gShopItemStats_b0ed18[n][0] = (signed char)GetShopStatIndex_4a0a70(s1);
            gShopItemStats_b0ed18[n][2] = (signed char)GetShopStatIndex_4a0a70(s2);
            gShopItemStats_b0ed18[gNumBuyableItems][1] = (signed char)atoi(v1);
            gShopItemStats_b0ed18[gNumBuyableItems][3] = (signed char)atoi(v2);
            gNumBuyableItems++;
        }
    }
    FileClose(f);
}

// 0x4a2670
bool CBox::IsPointInside(CVector* p) {
    if (p->x >= min.x && p->y >= min.y && p->z >= min.z && p->x <= max.x && p->y <= max.y && p->z <= max.z)
        return true;
    return false;
}

// 0x4a26f0
void Func_4a26f0(char a0) { g_b120c0 = a0; }

// the pool's members, out of line (ObjectPool<CStuntJump>, 0x44-byte slots)
// 0x4a2700 target: ?IsFreeAt@?$ObjectPool@UCStuntJump@@@@QAE_NH@Z
// 0x4a2740 target: ?GetAt@?$ObjectPool@UCStuntJump@@@@QAEPAUCStuntJump@@H@Z
// 0x4a2770 target: ?GetId@?$ObjectPool@UCStuntJump@@@@QAEHH@Z
// 0x4a2790 target: ?SetFreeAt@?$ObjectPool@UCStuntJump@@@@QAEXH_N@Z
// 0x4a27c0 target: ?SetIdAt@?$ObjectPool@UCStuntJump@@@@QAEXHE@Z
// 0x4a27e0 target: ?Flush@?$ObjectPool@UCStuntJump@@@@QAEXXZ
template bool ObjectPool<CStuntJump>::IsFreeAt(int i);
template CStuntJump* ObjectPool<CStuntJump>::GetAt(int i);
template int ObjectPool<CStuntJump>::GetId(int i);
template void ObjectPool<CStuntJump>::SetFreeAt(int i, bool v);
template void ObjectPool<CStuntJump>::SetIdAt(int i, unsigned char id);
template void ObjectPool<CStuntJump>::Flush();
template ObjectPool<CStuntJump>* ObjectPool<CStuntJump>::ScalarDeleting(char flags);

extern char g_b120c0;                                                                                               // 0xb120c0
extern float gTimeScale;                                                                                            // 0xc0fd58
unsigned GetTimeElapsedInMilliseconds();                                                                                             // 0x41cbe0
void IncrementStat(unsigned short stat, float v);                                                                   // 0x572cd0
void SetHelpMessage(const char* text, char quick, bool permanent, bool addToBrief);                                 // 0x594cb0
void Func_6ccd40(char* text, int time, unsigned short style);                                                       // 0x6ccd40
void Func_6cc080(const char* text, int time, unsigned short style, int n1, int n2, int n3, int n4, int n5, int n6); // 0x6cc080
extern CText gText;                                                                                                 // 0x949960

// unique stunt jumps: start when the player's vehicle is fast in a start box, slow motion and a
// jump camera; reward when it lands in the landing box
// 0x4a2820
void Func_4a2820() {
    if (!gStuntJumpPool || gReplayMode == 1)
        return;
    CPlayerPed* ped = FindPlayerPed(-1);
    CPlayerInfo& info = gPlayerInfos[gPlayerIndex];
    CVehicle* veh = ped->m_pVehicle;
    switch (gStuntJumpState) {
        case 0: {
            if (!g_b120c0 || info.m_nPlayerState || !(ped->m_nPedFlags & 0x100) || !veh)
                return;
            CVehicle* v = veh;
            if (v->GetVehicleAppearance() == 4 || veh->m_driver != ped || v->GetVehicleAppearance() == 5 || v->GetVehicleAppearance() == 3 ||
                (char)veh->m_numCollidedEntities)
                return;
            float speed = ((CPhysical*)veh)->m_vecMoveSpeed.Magnitude() * 50.0;
            if (speed < 20.0f)
                return;
            ObjectPool<CStuntJump>* pool = gStuntJumpPool;
            for (int i = 0; i < 0x100; i++) {
                if (pool->flags[i].free)
                    continue;
                CStuntJump* j = pool->GetAt(i);
                if (j->start.IsPointInside(((CPlaceable*)veh)->GetPosition())) {
                    gStuntJumpState = 1;
                    gActiveStuntJump = j;
                    gStuntJumpTimer = 0;
                    gStuntJumpHitReward = 0;
                    if (!j->found) {
                        j->found = 1;
                        IncrementStat(0x90, 1.0f);
                    }
                    gTimeScale = 0.3f;
                    CVector zero;
                    zero.x = zero.y = zero.z = 0.0f;
                    gCamera.SetCamPositionForFixedMode(&gActiveStuntJump->camera, &zero);
                    gCamera.TakeControl((CPhysical*)veh, 0xf, 2, 1);
                    pool = gStuntJumpPool;
                }
            }
            return;
        }
        case 1: {
            if (!gActiveStuntJump) {
                gStuntJumpState = 0;
                return;
            }
            bool end = false;
            int before;
            if ((char)veh->m_numCollidedEntities && gStuntJumpTimer >= 100) {
                gStuntJumpState = 2;
                before = 0;
            } else {
                if (info.m_nPlayerState)
                    end = true;
                if (!(ped->m_nPedFlags & 0x100))
                    end = true;
                if (((char)veh->m_typeStatus & 0xf8) == 0x28 || ((char)veh->m_vehicleFlagBytes[3] & 0x40) || (veh->m_physicalFlags & 0x100))
                    end = true;
                if (gActiveStuntJump->end.IsPointInside(((CPlaceable*)veh)->m_matrix ? &((CPlaceable*)veh)->m_matrix->pos : (CVector*)&((CPlaceable*)veh)->m_placement)) // GetPosition (0x404b30) inlined here
                    gStuntJumpHitReward = 1;
                if (end) {
                    gStuntJumpState = 2;
                    before = 0;
                } else
                    before = gStuntJumpTimer;
            }
            gStuntJumpTimer = before + GetTimeElapsedInMilliseconds();
            if (gStuntJumpTimer > 1000 && before <= 1000 && FindPlayerVehicle(-1, false)) {
                CPed* p = FindPlayerVehicle(-1, false)->PickRandomPassenger();
                if (p)
                    p->Say(0x25, 0, 1.0f, 0, 0, 0);
            }
            return;
        }
        case 2: {
            gStuntJumpTimer += GetTimeElapsedInMilliseconds();
            if (gStuntJumpTimer < 300)
                return;
            gTimeScale = 1.0f;
            gCamera.RestoreWithJumpCut();
            if (gStuntJumpHitReward && !gActiveStuntJump->done) {
                gActiveStuntJump->done = 1;
                gNumStuntJumpsCompleted++;
                IncrementStat(0x91, 1.0f);
                int reward = gNumStuntJumpsCompleted == gUSJCount ? 10000 : gActiveStuntJump->reward;
                info.m_nMoney += reward;
                AudioEngine.ReportFrontendAudioEvent(0x2b, 0.0f, 1.0f);
                char* t = gText.Get("USJ");
                if (t)
                    Func_6ccd40(t, 5000, 4);
                if (gNumStuntJumpsCompleted == gUSJCount && (t = gText.Get("USJ_ALL")) != 0)
                    SetHelpMessage(t, 0, 0, 0);
                t = gText.Get("REWARD");
                if (t)
                    Func_6cc080(t, 6000, 5, reward, -1, -1, -1, -1, -1);
            }
            gStuntJumpState = 0;
            gActiveStuntJump = 0;
            return;
        }
    }
}

// 0x4a2c50 target: ??0CStuntJumpPool@@QAE@IH@Z
CStuntJumpPool::CStuntJumpPool(unsigned count, int unused) {
    unsigned long long prod = (unsigned long long)count * 0x44;
    unsigned bytes = (unsigned)(prod >> 32) != 0 ? 0xffffffffu : (unsigned)prod;
    objects = (CStuntJump*)new char[bytes];
    flags = (PoolFlags*)new unsigned char[count];
    ownsArrays = true;
    size = count;
    firstFree = -1;
    for (unsigned i = 0; i < count; i++) {
        flags[i].id = 0; // sic: the flag byte is or-ed, then and-ed, with 0x80: it ends as 0x80 (free, counter 0)
        flags[i].free = 1;
    }
}
// 0x4a2d80
void Func_4a2d80() {
    ObjectPool<CStuntJump>* p = new ObjectPool<CStuntJump>;
    if (p) {
        p->objects = (CStuntJump*)new char[0x100 * 0x44];
        p->flags = (PoolFlags*)new unsigned char[0x100];
        p->ownsArrays = true;
        p->size = 0x100;
        p->firstFree = -1;
        for (int i = 0; i < 0x100; i++) {
            p->flags[i].id = 0; // sic: the flag byte is or-ed, then and-ed, with 0x80: it ends as 0x80 (free, counter 0)
            p->flags[i].free = 1;
        }
    }
    gStuntJumpPool = p;
    g_b120c0 = 1;
}

// 0x4a2d20 target: ?New@?$ObjectPool@UCStuntJump@@@@QAEPAUCStuntJump@@XZ
template CStuntJump* ObjectPool<CStuntJump>::New();

// adds an entry to the 0xb120b8 pool; its index, -1 when there is no pool or it is full
// 0x4a2f50
int Func_4a2f50(CBox* a, CBox* b, CVector* c, int d) {
    if (!gStuntJumpPool)
        return -1;
    CStuntJump* p = gStuntJumpPool->New();
    if (!p)
        return -1;
    p->start = *a;
    p->end = *b;
    p->camera = *c;
    p->reward = d;
    p->done = 0;
    p->found = 0;
    gUSJCount++;
    return p - gStuntJumpPool->objects;
}

// 0x4a2ea0 target: ?ScalarDeleting@?$ObjectPool@UCStuntJump@@@@QAEPAU1@D@Z

// 0x4a3090
void Func_4a3090() {
    gPreRenderCount = 0;
    gNumTagged = 0;
}

// 0x4a30d0
void AddPreRenderEntity_4a30d0(CEntity* e) {
    gTagDesc[gPreRenderCount].Entity = e;
    gTagDesc[gPreRenderCount].Alpha = 0;
    gPreRenderCount++;
}

// 0x4a3000
void ShutdownStuntJumps() {
    // `delete pool` with the pool's destructor (Flush): the inlined scalar deleting destructor keeps the
    // original's unused edi save; Flush + operator delete written out does not
    if (gStuntJumpPool)
        gStuntJumpPool->ScalarDeleting(1);
    gStuntJumpPool = 0;
}

// name: Android CTagManager::ShutdownForRestart
// 0x4a30a0
void ShutdownTagsForRestart() {
    int i = gPreRenderCount;
    while (i != 0) {
        i--;
        gTagDesc[i].Alpha = 0;
    }
    gNumTagged = 0;
}

// model info view: slot 1 (0x4cea50 / atomic 0x4cf590) returns the atomic info, slot 9 the type (1 atomic), flags at +0x12
// atomic model with flag bits 11-14 == 6 and without bit 15 (on the atomic info)
// 0x4a3130
bool IsGlassBreakable(CEntity* e) {
    CBaseModelInfo* mi = gModelInfos[e->m_modelIndex];
    if (mi->GetRwModelType() == 1)
        return (mi->m_nFlags & 0x7800) == 0x3000 && !(((CBaseModelInfo*)mi->AsAtomicModelInfoPtr())->m_nFlags & 0x8000);
    return false;
}

// 0x4a31b0
void Func_4a31b0(RwObject* a0) { Func_766a40((void*)a0); }

static inline tTagDesc* FindPreRender_4a31(CEntity* e) {
    for (int i = gPreRenderCount; i;) {
        i--;
        if (gTagDesc[i].Entity == e)
            return &gTagDesc[i];
    }
    return 0;
}
void SetAtomicFlags(RpAtomic* atomic, short flags); // 0x766a20
// the entity's atomic gets the flags saved for it in the pre-render list
// 0x4a31c0
void SetupBreakableGlass(CEntity* e) {
    RwObject* atomic = e->m_rwObject;
    if (!atomic)
        return;
    SetAtomicFlags((RpAtomic*)atomic, FindPreRender_4a31(e)->Alpha); // sic: null when the entity isn't listed
}

// 0x4a3220
int Func_4a3220() { return (int)((float)(unsigned)gNumTagged / (float)gPreRenderCount * 100.0); }

int gTagMaterialColour_b12590; // 0xb12590
// graffiti tag atomic: first material colour from the tag state, geometry flag 0x40 (modulate colour)
// 0x4a3290
void SetupTagAtomic(RpAtomic* atomic) {
    RpGeometry* geo = atomic->geometry;
    geo->matList.materials[1]->pipeline = (void*)(intptr_t)gTagMaterialColour_b12590; // sic: the colour goes into the +8 slot (RW: pipeline)
    geo->flags |= 0x40;
    SetAtomicFlags(atomic, 0);
}

// 0x4a32c0
void RenderBreakableGlass_543(RwObject* atomic) {
    RwObject* rwAtomic = atomic;
    RpGeometry* geometry = ((RpAtomic*)rwAtomic)->geometry;
    RpMaterial* material = geometry->matList.materials[1];
    RwRGBA colour = material->color;
    unsigned char alpha = (unsigned char)Func_766a40(((void*)atomic));
    unsigned short factor = Func_766a40(((void*)atomic));
    colour.alpha = (unsigned char)(alpha * factor / 255);
    material->color = colour;
    ((RpAtomic*)rwAtomic)->renderCallBack((RpAtomic*)atomic);
}

// 0x4a3680
float Func_4a3680() { return gCurColours.m_fSpriteSize / 10.0; }

// 0x4a36a0
float Func_4a36a0() { return gCurColours.m_fSpriteBrightness / 10.0; }

// 0x4a36c0
float Func_4a36c0() { return gCurColours.m_fLightsOnGroundBrightness / 10.0; }

bool IsPlayerInSpecialArea();     // 0x4449a0

// 0x4a38c0
char Func_4a38c0() {
    unsigned phase = (gTimeMs >> 1) & 0x3fff;
    if (phase < 12000)
        return 2;
    return phase >= 15384;
}
// light state by time (0 off/green, 1, 2), 0 in the special area; same-unit helper of 0x4a3b60
// 0x4a3790
char Func_4a3790() {
    if (IsPlayerInSpecialArea())
        return 0;
    if (gCheatActive[30])
        return 0;
    unsigned t = (gTimeMs >> 1) & 0x3fff;
    if (t < 5000)
        return 0;
    if (t < 6000)
        return 1;
    return 2;
}

// the other direction's light state (2 until 6000, 0, 1, 2)
// 0x4a37d0
char Func_4a37d0() {
    if (IsPlayerInSpecialArea())
        return 0;
    if (gCheatActive[30])
        return 0;
    unsigned t = (gTimeMs >> 1) & 0x3fff;
    if (t < 6000)
        return 2;
    if (t < 11000)
        return 0;
    if (t < 12000)
        return 1;
    return 2;
}

// a blink phase: 1/3 alternating while the player is in the special area, else 0/1/2 by time
// 0x4a3810
char Func_4a3810() {
    if (IsPlayerInSpecialArea()) { // byte ops on a char local: needed to match
        char r = (char)(gTimeMs >> 9);
        r &= 2;
        r |= 1;
        return r;
    }
    if (IsPlayerInSpecialArea()) // sic: called twice
        return 0;
    if (gCheatActive[30])
        return 0;
    unsigned t = (gTimeMs >> 1) & 0x3fff;
    if (t < 5000)
        return 0;
    if (t < 6000)
        return 1;
    return 2;
}

// 0x4a3860
char Func_4a3860() {
    if (IsPlayerInSpecialArea()) { // byte ops on a char local: needed to match
        char r = (char)(gTimeMs >> 9);
        r &= 2;
        r |= 1;
        return r;
    }
    if (IsPlayerInSpecialArea()) // sic: called twice
        return 0;
    if (gCheatActive[30])
        return 0;
    unsigned t = (gTimeMs >> 1) & 0x3fff;
    if (t < 6000)
        return 2;
    if (t < 11000)
        return 0;
    if (t < 12000)
        return 1;
    return 2;
}

// whether the vehicle's link at +0x3a6 has flag 4 and the one at +0x3a4 hasn't (not vehicle kinds 3/5)
// 0x4a38e0
char Func_4a38e0(CVehicle* v) {
    if (v->GetVehicleAppearance() == 3 || v->GetVehicleAppearance() == 5)
        return false;
    unsigned short a = v->m_autoPilot.m_nNextPathNodeInfo;
    if (a == 0xffff || !gPaths.m_pPathNodes[a >> 10])
        return false;
    unsigned short b = v->m_autoPilot.m_nCurrentPathNodeInfo;
    if (b == 0xffff || !gPaths.m_pPathNodes[b >> 10])
        return false;
    if ((gPaths.m_pNaviNodes[a >> 10][a & 0x3ff].flags & 4) && !(gPaths.m_pNaviNodes[b >> 10][b & 0x3ff].flags & 4))
        return true;
    return false;
}

// one of the vehicle's links: 0 not at a light (or no stop), 1 stop, 2 the light is not red (don't stop)
static inline int StopAtLink_4a3(CVehicle* v, unsigned short addr, CAutoPilotNodeAddress* nodeAt, signed char* dirAt, float limit, char force, bool needCar) {
    if (addr == 0xffff || !gPaths.m_pPathNodes[addr >> 10])
        return needCar ? 2 : 0;
    CCarPathLink* link = &gPaths.m_pNaviNodes[addr >> 10][addr & 0x3ff];
    if (needCar && (v->m_typeStatus & 0xf8) != 0x18)
        return 2;
    unsigned char kind = link->flags & 3;
    if (!kind)
        return needCar ? 2 : 0;
    unsigned char faces = link->field_b >> 6 & 1;
    if (faces && !link->node.IsEqual(nodeAt))
        return needCar ? 2 : 0;
    if (!faces && !link->node.IsNotEqual(nodeAt))
        return needCar ? 2 : 0;
    if (!force && !(kind == 1 && Func_4a3790()) && !((link->flags & 3) == 2 && Func_4a37d0()))
        return 2;
    CPlaceable* e = (CPlaceable*)v;
    CVector* pos = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
    float d = (pos->y - (float)(link->y * 0.125)) * (link->dirY * 0.01f) + (pos->x - (float)(link->x * 0.125)) * (link->dirX * 0.01f);
    if (*dirAt == -1) {
        if (d > 0.0f && d < limit)
            return 1;
    } else if (d < 0.0f && d > -limit)
        return 1;
    return needCar ? 2 : 0;
}
// whether the vehicle must stop for a traffic light on its current, next or old link
// (behavioural: the original repeats the block three times; vehicle kinds 3/5 never stop)
// 0x4a3b60
char Func_4a3b60(CVehicle* v, char force) {
    if (v->GetVehicleAppearance() == 3 || v->GetVehicleAppearance() == 5)
        return false;
    int r = StopAtLink_4a3(v, v->m_autoPilot.m_nCurrentPathNodeInfo, &v->m_autoPilot.m_currentAddress, &v->m_autoPilot.field_25, 12.0f, force, false);
    if (!r)
        r = StopAtLink_4a3(v, v->m_autoPilot.m_nNextPathNodeInfo, &v->m_autoPilot.m_startingRouteNode, &v->m_autoPilot.field_26, 12.0f, force, false);
    if (!r)
        r = StopAtLink_4a3(v, v->m_autoPilot.m_nPreviousPathNodeInfo, &v->m_autoPilot.m_endingRouteNode, &v->m_autoPilot.field_24, 6.0f, force, true);
    return r == 1;
}

float GetATanOfXY(float x, float y); // 0x54cbd0
static inline CMatrixLink* GetMatrix_4a3(CPlaceable* e) {
    if (!e->m_matrix) {
        e->AllocateMatrix();
        e->m_placement.UpdateMatrix(e->m_matrix);
    }
    return e->m_matrix;
}
// heading of the matrix's up vector, degrees
// 0x4a3a00
float Func_4a3a00(CPlaceable* e) { return GetATanOfXY(GetMatrix_4a3(e)->up.x, GetMatrix_4a3(e)->up.y) * (180.0f / PI); } // the original constant (one float ulp below 180/pi)

// 1 when the heading is within (60, 150) or (240, 330), else 2
// 0x4a3a70
int Func_4a3a70(CPlaceable* e) {
    float h = Func_4a3a00(e);
    if (h > 60.0 && h < 150.0f || h > 240.0 && h < 330.0f)
        return 1;
    return 2;
}

// 0x4a3ae0
bool IsTrafficLight(int a0) {
    if (a0 != g_93fd7c && a0 != g_93fd80 && a0 != MI_TRAFFICLIGHTS_MIAMI && a0 != g_93fd88 && a0 != MI_TRAFFICLIGHTS_TWOVERTICAL && a0 != MI_TRAFFICLIGHTS_3 && a0 != MI_TRAFFICLIGHTS_4 && a0 != MI_TRAFFICLIGHTS_GAY && a0 != MI_TRAFFICLIGHTS_5) {
        return false;
    }
    return true;
}

extern float g_d0cffc;                                          // 0xd0cffc
unsigned char gLightR_91526c[4] = {0, 255, 255}; // 0x91526c by light state (green, amber, red)
unsigned char gLightG_915270[16] = {255, 128, 0, 0, 10, 215, 163, 57, 10, 215, 163, 60, 228, 56, 222, 65}; // 0x915270
unsigned char gLightB_b12598[4]; // 0xb12598
CVector* MultiplyMatrixWithVector(CVector* out, CMatrix* m, CVector* v); // 0x5b3320 m * v plus the position
void RegisterCorona(uintptr_t id, void* entity, unsigned char r, unsigned char g, unsigned char b, unsigned char a,
                    CVector* pos, float size, float farClip, unsigned char texture, char flare, char reflection,
                    char checkObstacles, char unk, float angle, char longDistance, float nearClip,
                    char fadeState, float fadeSpeed, char onlyFromBelow, char reflectionDelay); // 0x7310c0
void QueueMarker_750d70(float x, float y, float z, float rx, float ry, float rz, float ux, float uy, float uz,
                        float wx, float wy, float wz, unsigned char type, unsigned char b35, unsigned char b36,
                        unsigned char b37); // 0x750d70
bool StoreStaticShadow(uintptr_t id, unsigned char type, void* tex, CVector* pos, float fx, float fy, float sx, float sy,
                       short intensity, unsigned char r, unsigned char g, unsigned char b, float zDist, float scale,
                       float drawDist, char temporary, float upDist); // 0x74b1d0
void QueueQuad_7511e0(CVector p0, CVector p1, CVector p2, CVector p3, float u0, float v0, float u1, float v1, float u2,
                      float v2, float u3, float v3, unsigned char type, unsigned char r, unsigned char g,
                      unsigned char b, float maxDist); // 0x7511e0

static inline CVector V_4a4(float x, float y, float z) {
    CVector v;
    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}
// a traffic light object: coronas and markers for its light effects facing the camera, a point light
// and a shadow at their centre, and the pedestrian light quad of the pedestrian-light models
// (behavioural; the original keeps the ped light corners in function statics b125a0-b125d0)
// name from Android CTrafficLights::DisplayActualLight (up.z < 0.96 / damaged return, traffic light model set, car light state, coronas)
// 0x4a4050
void DisplayActualLight(CPlaceable* e) {
    unsigned char markerBase = 1;
    CEntity* ent = (CEntity*)e; // the traffic light object
    CMatrix* m = GetMatrix_4a3(e);
    if (m->at.z < 0.96f || (ent->m_flags & 0x200))
        return;
    int model = ent->m_modelIndex;
    if (model == MI_TRAFFICLIGHTS_3 || model == MI_TRAFFICLIGHTS_4 || model == MI_TRAFFICLIGHTS_5 || model == MI_TRAFFICLIGHTS_GAY || model == MI_TRAFFICLIGHTS_MIAMI)
        markerBase = 13;
    unsigned state = Func_4a3a70(e) == 1 ? (unsigned char)Func_4a3810() : (unsigned char)Func_4a3860();
    CBaseModelInfo* mi = gModelInfos[model];
    m = GetMatrix_4a3(e);
    float d = m->up.y * gCamera.m_cameraMatrix.up.y + gCamera.m_cameraMatrix.up.x * m->up.x + m->up.z * gCamera.m_cameraMatrix.up.z;
    bool facing = 0.0f < d;
    CVector sum;
    sum.x = sum.y = sum.z = 0.0f;
    int n = mi->m_n2dfxCount;
    for (int i = 0; i < n; i++) {
        C2dEffect* fx = mi->Get2dEffect(i);
        if (fx->type)
            continue;
        CVector lp;
        MultiplyMatrixWithVector(&lp, GetMatrix_4a3(e), &fx->pos);
        sum.x += lp.x;
        sum.y += lp.y;
        sum.z += lp.z;
        unsigned c = fx->u.light.r > 200 ? (fx->u.light.g > 100 ? 1 : 2) : 0;
        if ((0.0f < fx->pos.y) == facing || c != state)
            continue;
        float k = (float)(gCurColours.m_fSpriteBrightness / 10.0) * 0.7f;
        RegisterCorona((uintptr_t)e + i, 0, (unsigned char)(int)(gLightR_91526c[c] * k), (unsigned char)(int)(gLightG_915270[c] * k),
                       (unsigned char)(int)(gLightB_b12598[c] * k), 0xff, &lp, (float)((float)(gCurColours.m_fSpriteSize / 10.0) * 1.75), 50.0f, 0, 0,
                       1, 0, 0, 0.0f, 0, 1.5f, 0, 15.0f, 0, 0);
        CVector zero;
        zero.x = zero.y = zero.z = 0.0f;
        CMatrix* m1 = GetMatrix_4a3(e);
        CMatrix* m2 = GetMatrix_4a3(e);
        QueueMarker_750d70(lp.x, lp.y, lp.z, m2->at.x, m2->at.y, m2->at.z, m1->right.x, m1->right.y, m1->right.z, zero.x,
                           zero.y, zero.z, (unsigned char)(markerBase + state), 0, 0, 0);
    }
    if (n) {
        float inv = 1.0f / n;
        sum.x *= inv;
        sum.y *= inv;
        sum.z *= inv;
        if (state < 3) {
            if (g_d0cffc > 0.5f) {
                int b = gLightB_b12598[state] < 50 ? 50 : gLightB_b12598[state];
                int g = gLightG_915270[state] < 50 ? 50 : gLightG_915270[state];
                int r = gLightR_91526c[state] < 50 ? 50 : gLightR_91526c[state];
                CVector dir = CVector(0.0f, 0.0f, 0.0f);
                AddLight(0, sum, dir, 14.0f, (0.0015686275f * r),
                         (0.0015686275f * g), (0.0015686275f * b), 1, 1, 0);
            }
            if (g_d0cffc > 0.05f) {
                float k = (float)(gCurColours.m_fLightsOnGroundBrightness / 10.0);
                StoreStaticShadow((uintptr_t)e, 2, gShadowTextures[5], &sum, 8.0f, 0.0f, 0.0f, -8.0f, 0x80,
                                  (unsigned char)(int)(gLightR_91526c[state] * g_d0cffc * k * 0.125),
                                  (unsigned char)(int)(gLightG_915270[state] * g_d0cffc * k * 0.125),
                                  (unsigned char)(int)(gLightB_b12598[state] * g_d0cffc * k * 0.125), 12.0f, 1.0f,
                                  40.0f, 0, 0.0f);
            }
        }
    }
    CVector a, b;
    if (model == MI_TRAFFICLIGHTS_4 || model == MI_TRAFFICLIGHTS_GAY) {
        a = V_4a4(-0.141f, -0.157f, 1.607f);
        b = V_4a4(0.189f, -0.157f, 1.848f);
    } else if (model == MI_TRAFFICLIGHTS_5) {
        a = V_4a4(-0.044f, -0.261f, 1.561f);
        b = V_4a4(0.222f, -0.261f, 1.867f);
    } else if (model == g_93fd7c) {
        a = V_4a4(2.673f, 1.262f, -0.539f);
        b = V_4a4(2.673f, 0.713f, -0.127f);
    } else
        return;
    unsigned t = (gTimeMs >> 1) & 0x3fff;
    int ped = t < 12000 ? 2 : t >= 15384;
    float mx = (float)((b.x + a.x) * 0.5);
    float my = (float)((b.y + a.y) * 0.5);
    CVector p0, p1, p2, p3;
    CMatrix* mat = GetMatrix_4a3(e);
    if (ped == 2) {
        CVector v1 = V_4a4(mx, my, a.z), v2 = a, v3 = V_4a4(mx, my, b.z), v4 = V_4a4(a.x, a.y, b.z);
        MultiplyMatrixWithVector(&p3, mat, &v1);
        MultiplyMatrixWithVector(&p2, mat, &v2);
        MultiplyMatrixWithVector(&p1, mat, &v3);
        MultiplyMatrixWithVector(&p0, mat, &v4);
        QueueQuad_7511e0(p0, p1, p2, p3, 0.5f, 0.0f, 0.0f, 0.0f, 0.5f, 1.0f, 0.0f, 1.0f, 1, 0xff, 0, 0, 60.0f);
    } else {
        if (ped && !(gTimeMs & 0x100))
            return;
        CVector v1 = V_4a4(b.x, b.y, a.z), v2 = V_4a4(mx, my, a.z), v3 = b, v4 = V_4a4(mx, my, b.z);
        MultiplyMatrixWithVector(&p3, mat, &v1);
        MultiplyMatrixWithVector(&p2, mat, &v2);
        MultiplyMatrixWithVector(&p1, mat, &v3);
        MultiplyMatrixWithVector(&p0, mat, &v4);
        QueueQuad_7511e0(p0, p1, p2, p3, 1.0f, 0.0f, 0.5f, 0.0f, 1.0f, 1.0f, 0.5f, 1.0f, 1, 0xff, 0xff, 0xff, 60.0f);
    }
}

// 0x4a4b90
CListLink* CList::Func_4a4b90(CList* p0) { return p0->tail; }

// 0x4a4ba0
CList* CList::Func_4a4ba0(CList* p0) {
    head = p0->head;
    tail = p0->tail;
    count = p0->count;
    return this;
}

// 0x4a4be0
void CFx::Func_4a4be0(RwCamera_fx* a0, float a1) { gFxManager.Update(a0, a1); }

// 0x4a4c00
void CFx::Func_4a4c00(RwCamera_fx* camera, bool a1) { gFxManager.Render(camera, a1); }

// 0x4a4c10
void CFx::Func_4a4c10() {
    CVector zero;
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    prt_blood = gFxManager.CreateFxSystemByName("prt_blood", &zero, 0, true);
    prt_boatsplash = gFxManager.CreateFxSystemByName("prt_boatsplash", &zero, 0, true);
    prt_bubble = gFxManager.CreateFxSystemByName("prt_bubble", &zero, 0, true);
    prt_cardebris = gFxManager.CreateFxSystemByName("prt_cardebris", &zero, 0, true);
    prt_collisionsmoke = gFxManager.CreateFxSystemByName("prt_collisionsmoke", &zero, 0, true);
    prt_gunshell = gFxManager.CreateFxSystemByName("prt_gunshell", &zero, 0, true);
    prt_sand = gFxManager.CreateFxSystemByName("prt_sand", &zero, 0, true);
    prt_sand2 = gFxManager.CreateFxSystemByName("prt_sand2", &zero, 0, true);
    prt_smoke_huge = gFxManager.CreateFxSystemByName("prt_smoke_huge", &zero, 0, true);
    prt_smokeII_3_expand = gFxManager.CreateFxSystemByName("prt_smokeII_3_expand", &zero, 0, true);
    prt_spark = gFxManager.CreateFxSystemByName("prt_spark", &zero, 0, true);
    prt_spark_2 = gFxManager.CreateFxSystemByName("prt_spark_2", &zero, 0, true);
    prt_splash = gFxManager.CreateFxSystemByName("prt_splash", &zero, 0, true);
    prt_wake = gFxManager.CreateFxSystemByName("prt_wake", &zero, 0, true);
    prt_watersplash = gFxManager.CreateFxSystemByName("prt_watersplash", &zero, 0, true);
    prt_wheeldirt = gFxManager.CreateFxSystemByName("prt_wheeldirt", &zero, 0, true);
    prt_glass = gFxManager.CreateFxSystemByName("prt_glass", &zero, 0, true);
}

// name: Android Fx_c::ExitStaticSystems (same prt_ list)
// 0x4a4df0
void CFx::ExitStaticSystems() {
    gFxManager.DestroyFxSystem(prt_blood);
    gFxManager.DestroyFxSystem(prt_boatsplash);
    gFxManager.DestroyFxSystem(prt_bubble);
    gFxManager.DestroyFxSystem(prt_cardebris);
    gFxManager.DestroyFxSystem(prt_collisionsmoke);
    gFxManager.DestroyFxSystem(prt_gunshell);
    gFxManager.DestroyFxSystem(prt_sand);
    gFxManager.DestroyFxSystem(prt_sand2);
    gFxManager.DestroyFxSystem(prt_smoke_huge);
    gFxManager.DestroyFxSystem(prt_smokeII_3_expand);
    gFxManager.DestroyFxSystem(prt_spark);
    gFxManager.DestroyFxSystem(prt_spark_2);
    gFxManager.DestroyFxSystem(prt_splash);
    gFxManager.DestroyFxSystem(prt_wake);
    gFxManager.DestroyFxSystem(prt_watersplash);
    gFxManager.DestroyFxSystem(prt_wheeldirt);
    gFxManager.DestroyFxSystem(prt_glass);
}


// 0x4a4ef0
void CFx::Func_4a4ef0(RwMatrix* param_1, CVector* param_2, CVector* param_3) {
    float* pfVar1;
    float fVar2, fVar3, fVar4;
    param_1->flags |= 0x20003;
    param_1->at.z = 1.0f;
    param_1->up.y = 1.0f;
    param_1->right.x = 1.0f;
    pfVar1 = &param_1->up.x;
    *pfVar1 = 0.0f;
    param_1->right.z = 0.0f;
    param_1->right.y = 0.0f;
    param_1->at.y = 0.0f;
    param_1->at.x = 0.0f;
    param_1->up.z = 0.0f;
    param_1->pos.z = 0.0f;
    param_1->pos.y = 0.0f;
    param_1->pos.x = 0.0f;
    param_1->pos = *param_2;
    *pfVar1 = param_3->x;
    param_1->up.y = param_3->y;
    param_1->up.z = param_3->z;
    RwV3dNormalize(&param_1->up, &param_1->up);
    fVar2 = param_1->up.z * 0.0 - param_1->up.y * -1.0;
    param_1->right.x = fVar2;
    fVar3 = *pfVar1 * -1.0 - param_1->up.z * 0.0;
    param_1->right.y = fVar3;
    fVar4 = param_1->up.y * 0.0 - *pfVar1 * 0.0;
    param_1->right.z = fVar4;
    param_1->at.x = param_1->up.z * fVar3 - param_1->up.y * fVar4;
    param_1->at.y = fVar4 * *pfVar1 - param_1->up.z * fVar2;
    param_1->at.z = param_1->up.y * fVar2 - fVar3 * *pfVar1;
    RwMatrixUpdate(param_1);
}

// 0x4a4fe0
void CFx::Func_4a4fe0(int a0) { field_54 = a0; }

// 0x4a4ff0
int CFx::GetFxQuality() { return field_54; }

// the out-of-line copy of the entity node's constructor (only the CFxListItem base is built; 0x4b02c0)
// 0x4a5020 target: ??0FxEntitySystem@@QAE@XZ

// loads models\\effects.fxp, then creates the named particle systems

// 0x4a5030
bool CFx::Func_4a5030() {
    gFxManager.Init();
    gFxManager.LoadFxProject("models\\effects.fxp");
    gFxManager.SetWindData(&gWindDir, &gWind);
    Func_4a4c10();
    field_50 = 0;
    return true;
}

// name: Android Fx_c::Reset (DestroyAllFxSystems + InitStaticSystems)
// 0x4a5080
void CFx::Reset() {
    gFxManager.DestroyAllFxSystems();
    Func_4a4c10();
}

extern float gTimeStep;             // 0xc0fd50


// 0x4a53f0
// Particle burst at `pos` (prt_blood: name from the system the call goes to), only when the camera is within
// sqrt(g_8a4000) units. Per particle: four rand() % 10000 terms randomise the multipliers, three more the velocity.
void CFx::Func_4a53f0(CVector* pos, CVector* dir, int count, float speed) {
    CVector cam = gCamera.m_matrix ? gCamera.m_matrix->pos : (*gCamera.m_placement.GetPos());
    float dx = cam.x - pos->x;
    float dy = cam.y - pos->y;
    float dz = cam.z - pos->z;
    if (!(dx * dx + dy * dy + dz * dz <= 625.0f))
        return;
    CFxPrtMult mult(0.5f, 0.25f, 0.0f, 1.0f, 0.3f, 0.0f, 1.0f);
    for (int i = 0; i < count; i++) {
        mult.m_mult[0] = (float)((double)(rand() % 10000) * 0.00009999999747378752 * 0.12000000476837158 + 0.12999999523162842);
        mult.m_mult[1] = (float)((double)(rand() % 10000) * 0.00009999999747378752 * 0.030000008642673492 + 0.11999999731779099);
        mult.m_mult[2] = (float)((double)(rand() % 10000) * 0.00009999999747378752 * 0.030000001192092896 + 0.03999999910593033);
        mult.m_mult[4] = (float)((double)(rand() % 10000) * 0.00009999999747378752 * 0.30000001192092896 + 0.699999988079071);
        CVector vel;
        vel.x = (float)(dir->x * 4.0);
        vel.y = (float)(dir->y * 4.0);
        vel.z = (float)(4.0 * dir->z);
        vel.x = (float)((double)(rand() % 10000) * 0.00009999999747378752 * 4.0 - 2.0 + vel.x);
        vel.y = (float)((double)(rand() % 10000) * 0.00009999999747378752 * 4.0 - 2.0 + vel.y);
        vel.z = (float)((double)(rand() % 10000) * 0.00009999999747378752 * 4.0 - 2.0 + vel.z);
        gFx.prt_blood->AddParticle(pos, &vel, 0.0f, &mult, -1.0f, speed, 0.6f, false);
    }
}

// 0x4a5630
void CFx::AddSparks(CVector* position, CVector* direction, float speed, int count,
                           CVector movement, int, float spread, float life) {
    const CVector& camera = gCamera.m_matrix ? gCamera.m_matrix->pos : (*gCamera.m_placement.GetPos());
    // operator- / operator* are inlined here: the original does this arithmetic inline (no calls to 0x410240 / 0x410280)
    CVector relative;
    relative.x = camera.x - position->x;
    relative.y = camera.y - position->y;
    relative.z = camera.z - position->z;
    float distanceSq = relative.x * relative.x + relative.y * relative.y + relative.z * relative.z;
    if (distanceSq > 22500.0f || (distanceSq > 225.0 && (CTimer::m_FrameCounter & 1)))
        return;

    CFxPrtMult multipliers;
    multipliers.m_mult[5] = 0.0f;
    multipliers.m_life = (float)(life * (double)0.8f);
    CVector trail;
    trail.x = gTimeStep * movement.x;
    trail.y = gTimeStep * movement.y;
    trail.z = gTimeStep * movement.z;
    double width = spread - -spread;
    for (int i = 0; i < count; ++i) {
        float fraction = 1.0f - (float)i / count;
        CVector velocity = *direction;
        velocity.x += (float)(rand() / 32767.0 * width - spread);
        velocity.y += (float)(rand() / 32767.0 * width - spread);
        velocity.z += (float)(rand() / 32767.0 * width - spread);
        CVector scaled;
        scaled.x = speed * velocity.x;
        scaled.y = speed * velocity.y;
        scaled.z = speed * velocity.z;
        velocity = scaled;
        CVector origin;
        origin.x = position->x - fraction * trail.x;
        origin.y = position->y - fraction * trail.y;
        origin.z = position->z - fraction * trail.z;
        gFx.prt_spark_2->AddParticle(&origin, &velocity, (float)(fraction * (double)0.05f),
                                      &multipliers, -1.0f, 1.2f, 0.6f, false);
    }
}

// Draft constants for 0x4a58b0..0x4a5cc0 (names are the addresses, values not yet decoded).

// 0x4a58b0
void CFx::AddTyreBurst(CVector* pos, CVector* normal) {
    CVector cam = gCamera.m_matrix ? gCamera.m_matrix->pos : (*gCamera.m_placement.GetPos());
    CVector rel = cam - *pos;
    float distSq = rel.x * rel.x + rel.y * rel.y + rel.z * rel.z;
    if (!(distSq <= 625.0f))
        return;
    CFxPrtMult mult(1.0f, 1.0f, 1.0f, 0.4f, 0.12f, 0.0f, 0.1f);
    for (int i = 0; i < 4; i++)
        gFx.prt_smokeII_3_expand->AddParticle(pos, normal, (float)(i * 0.05000000074505806), &mult, -1.0f, 1.2f, 0.6f, false); // the normal is the velocity
}


// 0x4a59c0
// Impact effect by surface kind (0: none, 1: sparks and smoke, 2/4: sand puffs, 3: particle burst).
void CFx::AddBulletImpact(CVector* pos, CVector* normal, int surface, int n, float light) {
    CSurfaceEntry::BulletFx kind = gSurfaceInfos.GetBulletFx(surface);
    CVector cam = gCamera.m_matrix ? gCamera.m_matrix->pos : (*gCamera.m_placement.GetPos());
    CVector rel = cam - *pos;
    if (kind == CSurfaceEntry::BULLET_NONE)
        return;
    float distSq = rel.x * rel.x + rel.y * rel.y + rel.z * rel.z;
    if (!(distSq <= 22500.0f))
        return;
    if (kind == CSurfaceEntry::BULLET_SPARKS) {
        CVector zero = CVector(0.0f, 0.0f, 0.0f);
        AddSparks(pos, normal, 3.0f, n, zero, kind, 0.4f, 1.0f);
        CFxPrtMult mult(1.0f, 1.0f, 1.0f, 0.15f, 0.4f, 0.0f, 0.075f);
        int count = 2;
        if (n >= 8) {
            count = 1;
            mult.m_mult[3] = mult.m_mult[3] + mult.m_mult[3];
        }
        for (int i = 0; i < count; i++)
            gFx.prt_smokeII_3_expand->AddParticle(pos, normal, (float)(i * 0.05000000074505806 + 0.0), &mult, -1.0f, light, 0.6f, false); // the normal is the velocity
        return;
    }
    if (kind == CSurfaceEntry::BULLET_SAND || kind == CSurfaceEntry::BULLET_DUST) {
        CFxPrtMult mult(0.81f, 0.67f, 0.57f, 0.15f, 0.4f, 0.0f, 0.3f);
        if (kind == CSurfaceEntry::BULLET_DUST) {
            mult.m_mult[2] = 0.6f;
            mult.m_mult[1] = 0.6f;
            mult.m_mult[0] = 0.6f;
        }
        int count = 4;
        if (n >= 8) {
            count = 2;
            mult.m_mult[3] = mult.m_mult[3] + mult.m_mult[3];
        }
        for (int i = 0; i < count; i++) {
            CVector vel;
            vel.x = (float)(normal->x * 0.30000001192092896);
            vel.y = (float)(normal->y * 0.30000001192092896);
            vel.z = (float)(0.30000001192092896 * normal->z);
            gFx.prt_sand->AddParticle(pos, &vel, (float)(i * 0.05000000074505806 + 0.0), &mult, -1.0f, light, 0.6f, false);
        }
        return;
    }
    if (kind == CSurfaceEntry::BULLET_WOOD)
        Func_4a53f0(pos, normal, (int)(n * 0.5), 1.0f);
}


// 0x4a5cc0
// Two smoke particles at `pos` with velocity `vel` (the third argument is unused in the original), only when the
// camera is within sqrt(g_8a4000) units.
void CFx::Func_4a5cc0(CVector* pos, CVector* vel, int arg3) {
    CVector cam = gCamera.m_matrix ? gCamera.m_matrix->pos : (*gCamera.m_placement.GetPos());
    CVector rel = cam - *pos;
    float distSq = rel.x * rel.x + rel.y * rel.y + rel.z * rel.z;
    if (!(distSq <= 625.0f))
        return;
    CFxPrtMult mult(1.0f, 1.0f, 1.0f, 0.4f, 0.1f, 0.0f, 0.1f);
    gFx.prt_smokeII_3_expand->AddParticle(pos, vel, 0.0f, &mult, -1.0f, 1.2f, 0.6f, false);
    gFx.prt_smokeII_3_expand->AddParticle(pos, vel, 0.05f, &mult, -1.0f, 1.2f, 0.6f, false);
}

// Draft constants for 0x4a5de0..0x4a6200 (addresses as names, values not yet decoded).
int gParticleRingIndex; // 0xb125d4 (particle ring index, 0..3)

// name: Android Fx_c::AddDebris(CVector&, RwRGBA&, float, int)
// 0x4a5de0
// Debris burst in the colour `rgba` at `pos`, only when the camera is within sqrt(g_8a4000) units. The particle ring
// index gParticleRingIndex selects which of the debris system's four primitives (0x4b1c50) is switched on for this particle.
void CFx::AddDebris(CVector* pos, unsigned char* rgba, float size, int n) {
    CVector cam = gCamera.m_matrix ? gCamera.m_matrix->pos : (*gCamera.m_placement.GetPos());
    CVector rel = cam - *pos;
    if (!(rel.x * rel.x + rel.y * rel.y + rel.z * rel.z <= 625.0f))
        return;
    CFxPrtMult mult;
    mult.m_mult[0] = (float)(rgba[0] / 255.0);
    mult.m_mult[1] = (float)(rgba[1] / 255.0);
    mult.m_mult[2] = (float)(rgba[2] / 255.0);
    mult.m_mult[3] = (float)(rgba[3] / 255.0);
    mult.m_mult[4] = size;
    mult.m_mult[5] = (float)((double)(rand() % 10000) * 0.00009999999747378752 * 0.5 + 0.5);
    mult.m_life = 0.2f;
    for (; n > 0; n--) {
        float t;
        CVector vel;
        t = (float)((double)rand() / 32767.0);
        t = (float)(t * 0.5 - 0.25);
        vel.x = (float)(t * 20.0);
        t = (float)((double)rand() / 32767.0);
        t = (float)(t * 0.5 - 0.25);
        vel.y = (float)(t * 20.0);
        t = (float)((double)rand() / 32767.0);
        t = (float)(t * 0.14999999850988388 + 0.1f);
        vel.z = (float)(t * 20.0);
        gFx.prt_cardebris->EnablePrim(0, 0);
        gFx.prt_cardebris->EnablePrim(1, 0);
        gFx.prt_cardebris->EnablePrim(2, 0);
        gFx.prt_cardebris->EnablePrim(3, 0);
        gFx.prt_cardebris->EnablePrim(gParticleRingIndex, 1);
        gFx.prt_cardebris->AddParticle(pos, &vel, 0.0f, &mult, -1.0f, 1.2f, 0.6f, false);
        gParticleRingIndex = (gParticleRingIndex + 1) & 3;
    }
}

// 0x4a6020
// The same burst for the glass system (prt_glass) without the primitive switching; `color` is read as four bytes.
void CFx::Func_4a6020(CVector* pos, unsigned* color, float size, int n) {
    CVector cam = gCamera.m_matrix ? gCamera.m_matrix->pos : (*gCamera.m_placement.GetPos());
    CVector rel = cam - *pos;
    if (!(rel.x * rel.x + rel.y * rel.y + rel.z * rel.z <= 625.0f))
        return;
    unsigned char* rgba = (unsigned char*)color;
    CFxPrtMult mult;
    mult.m_mult[0] = (float)(rgba[0] / 255.0);
    mult.m_mult[1] = (float)(rgba[1] / 255.0);
    mult.m_mult[2] = (float)(rgba[2] / 255.0);
    mult.m_mult[3] = (float)(rgba[3] / 255.0);
    mult.m_mult[4] = size;
    mult.m_mult[5] = (float)((double)(rand() % 10000) * 0.00009999999747378752 * 0.5 + 0.5);
    mult.m_life = 0.2f;
    for (; n > 0; n--) {
        float t;
        CVector vel;
        t = (float)((double)rand() / 32767.0);
        t = (float)(t * 0.5 - 0.25);
        vel.x = (float)(t * 20.0);
        t = (float)((double)rand() / 32767.0);
        t = (float)(t * 0.5 - 0.25);
        vel.y = (float)(t * 20.0);
        t = (float)((double)rand() / 32767.0);
        t = (float)(t * 0.14999999850988388 + 0.1f);
        vel.z = (float)(t * 20.0);
        gFx.prt_glass->AddParticle(pos, &vel, 0.0f, &mult, -1.0f, 1.2f, 0.6f, false);
    }
}

// 0x4a6200
// Water splash at `point` for `vehicle`. Reconstructed from the Steam call/argument sequence;
// force is consumed as its low byte, and the original's random variation and particle count are retained.
void CFx::AddWater(CVehicle* vehicle, CVector point, int force, bool submerged, float brightness) {
    CVehicle* ent = vehicle;
    bool playerVehicle = FindPlayerVehicle(-1, false) != nullptr;
    CVector cam = gCamera.m_matrix ? gCamera.m_matrix->pos : (*gCamera.m_placement.GetPos());
    CVector rel; // cam - point, inline (the original has no call to 0x410240 here)
    rel.x = cam.x - point.x;
    rel.y = cam.y - point.y;
    rel.z = cam.z - point.z;
    float distSq = rel.x * rel.x + rel.y * rel.y + rel.z * rel.z;
    if (distSq > 625.0f)
        return;
    if (distSq <= 400.0) {
        if (distSq <= 64.0f && playerVehicle)
            goto near_camera;
        if ((vehicle->m_modelIndex + CTimer::m_FrameCounter) & 1)
            return;
    } else if ((vehicle->m_modelIndex + CTimer::m_FrameCounter) & 3) {
        return;
    }
near_camera:
    CVector vel = ent->m_vecMoveSpeed;
    float speed = sqrtf(vel.x * vel.x + vel.y * vel.y + vel.z * vel.z);
    if (!(fabsf(speed) > 0.01f || (unsigned char)force))
        return;
    // 0x4a6335: the emitter is built on the stack (ecx = ebp-0x80) with seven floats.
    CFxPrtMult emitter(1.0f, 1.0f, 1.0f, 0.05f, 0.0f, 1.0f, 0.0f);
    float speedScale;
    if ((unsigned char)force) {
        speedScale = 1.0f;
    } else {
        speedScale = speed * 2.0f;
        if (1.0f < speedScale)
            speedScale = 1.0f;
        else
            speedScale = vel.Magnitude() * 2.0f; // original call at 0x408600 supplies the magnitude
    }
    emitter.m_mult[3] = (float)((speedScale + 1.0f) * (submerged ? 0.20000000298023224 : 0.15000000596046448));
    emitter.m_life = 0.08f;
    emitter.m_mult[4] = (float)((speedScale + 1.0f) * 0.20000000298023224);
    float spread = (float)(10.0 * (speedScale + 1.0f));
    float random = (float)((double)rand() / 32767.0);
    float minScale = (float)(30.0 - spread);
    float maxScale = (float)(30.0 + spread);
    float velocityScale = (float)(minScale + (double)random * (maxScale - minScale));
    float stepX = vel.x * gTimeStep;
    float stepY = vel.y * gTimeStep;
    float stepZ = vel.z * gTimeStep;
    float distance = sqrtf(stepX * stepX + stepY * stepY + stepZ * stepZ);
    int count = (int)distance;
    if (count < 1)
        count = 1;
    for (int i = 0; i < count; ++i) {
        float fraction = (float)i / (float)count;
        CVector particleVelocity;
        particleVelocity.x = vel.x * velocityScale;
        particleVelocity.y = vel.y * velocityScale;
        particleVelocity.z = vel.z * velocityScale;
        CVector particlePosition;
        particlePosition.x = point.x - vel.x * fraction * gTimeStep;
        particlePosition.y = point.y - vel.y * fraction * gTimeStep;
        particlePosition.z = (float)(point.z - vel.z * fraction * gTimeStep + 0.25);
        float verticalRandom = (float)((double)rand() / 32767.0 + 1.0);
        particleVelocity.z = particleVelocity.z + verticalRandom * speedScale;
        gFx.prt_wheeldirt->AddParticle(&particlePosition, &particleVelocity, 0.0f, &emitter,
                                        -1.0f, brightness, 0.6f, false);
    }
}

// Constants of 0x4a6600..0x4a6b30 (values not yet named by evidence).
// 0x4b1a90 as the spray calls it: ecx = gFx.prt_wheeldirt, eight stack arguments (the 6-argument Func_4b1a90 above is another shape).

// Shared body of 0x4a6600 / 0x4a68a0 / 0x4a6b30: a splash-like spray of three particles at `point`,
// only for the player's vehicle (or the player's ped in it) and within 25 units of the camera.
// The three originals differ only in the first three 0x4b2990 arguments, passed in as p1..p3.
// Draft: the `slow` argument is unused by all three.
static __forceinline void VehicleWaterSpray_49f47b(CVehicle* vehicle, CVector point, float brightness,
                                     float p1, float p2, float p3) {
    if (vehicle->m_driver != FindPlayerPed(0) && vehicle->m_driver != FindPlayerPed(1))
        return;
    bool playerVehicle = FindPlayerVehicle(-1, false) != nullptr;
    CVector cam = gCamera.m_matrix ? gCamera.m_matrix->pos : (*gCamera.m_placement.GetPos());
    CVector rel; // cam - point, inline (the original has no call to 0x410240 here)
    rel.x = cam.x - point.x;
    rel.y = cam.y - point.y;
    rel.z = cam.z - point.z;
    float distSq = rel.x * rel.x + rel.y * rel.y + rel.z * rel.z;
    if (distSq > 625.0f)
        return;
    if (distSq <= 400.0) {
        if (!(distSq <= 64.0f && playerVehicle) && ((vehicle->m_modelIndex + CTimer::m_FrameCounter) & 1))
            return;
    } else if ((vehicle->m_modelIndex + CTimer::m_FrameCounter) & 3) {
        return;
    }
    // buf is the 0x28-byte emitter that 0x4b2990 fills; buf[4] (+0x10) and buf[7..9] (+0x1c, the velocity) are
    // written per particle, as the original does inside the same object.
    float buf[10];
    new (buf) CFxPrtMult(p1, p2, p3, 1.0f, 0.0f, 0.0f, 0.05f); // fills the emitter (the constructor at 4b2990)
    CVector* vel = (CVector*)&buf[7];
    for (int i = 0; i < 3; i++) {
        CVector pos = point;
        float r1 = (float)(rand() / 32767.0);
        buf[4] = (float)(r1 * 0.029999999329447746 + 0.029999999329447746);
        float t = (float)(vehicle->m_vecMoveSpeed.x * -1.5);
        float r2 = (float)(rand() / 32767.0);
        vel->x = t * r2;
        t = (float)(vehicle->m_vecMoveSpeed.y * -1.5);
        float r3 = (float)(rand() / 32767.0);
        vel->y = t * r3;
        float r4 = (float)(rand() / 32767.0);
        vel->z = (float)(r4 * 1.5 + 2.0);
        float r5 = (float)(rand() / 32767.0);
        pos.x += (float)(r5 * 0.4000000059604645 - 0.20000000298023224);
        float r6 = (float)(rand() / 32767.0);
        pos.y += (float)(r6 * 0.4000000059604645 - 0.20000000298023224);
        gFx.prt_wheeldirt->AddParticle(&pos, vel, 0.0f, (CFxPrtMult*)buf, -1.0f, brightness, 0.6f, false);
    }
}

// 0x4a6600
void CFx::AddWheelGrass(CVehicle* vehicle, CVector point, int slow, float brightness) {
    (void)slow;
    VehicleWaterSpray_49f47b(vehicle, point, brightness, 0.03f, 0.09f, 0.03f);
}

// 0x4a68a0
void CFx::AddWheelGravel(CVehicle* vehicle, CVector point, int slow, float brightness) {
    (void)slow;
    VehicleWaterSpray_49f47b(vehicle, point, brightness, 0.25f, 0.25f, 0.25f);
}

// 0x4a6b30
void CFx::AddWheelMud(CVehicle* vehicle, CVector point, bool slow, float brightness) {
    (void)slow;
    VehicleWaterSpray_49f47b(vehicle, point, brightness, 0.25f, 0.12f, 0.06f);
}


// 0x4a6dd0 and 0x4a71a0 have the same body; only the three colour multipliers and the life factor (0.1 / 0.05)
// differ. Not matching yet:
// the model index + frame counter sum, the operand order of absGas * speed and the second float store of the
// step length differ from the original (see the asm).
#define WHEEL_MIN(a, b) ((a) < (b) ? (a) : (b)) // evaluates Magnitude twice, as the original (one inline, one call)
static inline float WheelRandRange(float lo, float hi) {
    float r = (float)(rand() / 32767.0);
    return lo + (hi - lo) * r;
}

// 0x4a6dd0
void CFx::AddWheelSand(CVehicle* vehicle, CVector point, bool slow, float brightness) {
    CVehicle* playerVehicle = FindPlayerVehicle(-1, false);
    const CVector& camera = gCamera.m_matrix ? gCamera.m_matrix->pos : (*gCamera.m_placement.GetPos());
    CVector rel = camera - point;
    float distSq = rel.MagnitudeSqr();
    if (distSq <= 625.0f) {
        if (field_54 >= 1) {
            unsigned phase = vehicle->m_modelIndex + CTimer::m_FrameCounter;
            if (phase & 1)
                return;
            if (distSq > 64.0f || !playerVehicle) {
                if (phase & 3)
                    return;
            }
        } else if (field_54 == 0) {
            unsigned phase = vehicle->m_modelIndex + CTimer::m_FrameCounter;
            if (phase & 3)
                return;
            if (distSq > 64.0f || !playerVehicle) {
                if (phase & 7)
                    return;
            }
        }

        CFxPrtMult prt(0.81f, 0.67f, 0.57f, 0.5f, 1.0f, 0.0f, 0.0f);
        float absGas = fabs(vehicle->m_gasPedal);
        float scale;
        if (slow)
            scale = 1.0f;
        else
            scale = WHEEL_MIN(1.0f, vehicle->m_vecMoveSpeed.Magnitude() * 2.0f);

        prt.m_life = scale * 0.1f + 0.1f;
        prt.m_mult[4] = scale * 0.9f + 0.1f;

        float mult = 1.5f;
        if (vehicle->m_nVehicleSubType == 10) {
            mult = 2.0f;
            prt.m_mult[4] *= 0.25f;
        } else if (vehicle->m_nVehicleSubType == 9 || vehicle->m_nVehicleSubType == 2) {
            mult = 2.0f;
            prt.m_mult[4] *= 0.5f;
        } else {
            prt.m_mult[4] *= 0.7f;
        }

        CVector step;
        step.x = gTimeStep * vehicle->m_vecMoveSpeed.x;
        step.y = gTimeStep * vehicle->m_vecMoveSpeed.y;
        step.z = gTimeStep * vehicle->m_vecMoveSpeed.z;
        float length = step.Magnitude();
        int count = (int)(length * mult);
        int n;
        if (count < 1)
            n = 1;
        else
            n = count;
        for (int i = 0; i < n; i++) {
            CVector dir;
            dir.x = WheelRandRange(0.0f, vehicle->m_vecMoveSpeed.x * absGas * -40.0f);
            dir.y = WheelRandRange(0.0f, vehicle->m_vecMoveSpeed.y * absGas * -40.0f);
            dir.z = WheelRandRange(0.2f, scale + 0.8f);
            float frac = 1.0f - (float)i / (float)n;
            CVector back;
            back.x = frac * step.x;
            back.y = frac * step.y;
            back.z = frac * step.z;
            CVector pos;
            pos.x = point.x - back.x;
            pos.y = point.y - back.y;
            pos.z = point.z - back.z;
            gFx.prt_sand->AddParticle(&pos, &dir, 0.0f, &prt, -1.0f, brightness, 0.7f, false);
        }
    }
}

// 0x4a71a0
void CFx::AddWheelDust(CVehicle* vehicle, CVector point, bool slow, float brightness) {
    CVehicle* playerVehicle = FindPlayerVehicle(-1, false);
    const CVector& camera = gCamera.m_matrix ? gCamera.m_matrix->pos : (*gCamera.m_placement.GetPos());
    CVector rel = camera - point;
    float distSq = rel.MagnitudeSqr();
    if (distSq <= 625.0f) {
        if (field_54 >= 1) {
            unsigned phase = vehicle->m_modelIndex + CTimer::m_FrameCounter;
            if (phase & 1)
                return;
            if (distSq > 64.0f || !playerVehicle) {
                if (phase & 3)
                    return;
            }
        } else if (field_54 == 0) {
            unsigned phase = vehicle->m_modelIndex + CTimer::m_FrameCounter;
            if (phase & 3)
                return;
            if (distSq > 64.0f || !playerVehicle) {
                if (phase & 7)
                    return;
            }
        }

        CFxPrtMult prt(0.51f, 0.44f, 0.31f, 0.5f, 1.0f, 0.0f, 0.0f);
        float absGas = fabs(vehicle->m_gasPedal);
        float scale;
        if (slow)
            scale = 1.0f;
        else
            scale = WHEEL_MIN(1.0f, vehicle->m_vecMoveSpeed.Magnitude() * 2.0f);

        prt.m_life = scale * 0.05f + 0.1f;
        prt.m_mult[4] = scale * 0.9f + 0.1f;

        float mult = 1.5f;
        if (vehicle->m_nVehicleSubType == 10) {
            mult = 2.0f;
            prt.m_mult[4] *= 0.25f;
        } else if (vehicle->m_nVehicleSubType == 9 || vehicle->m_nVehicleSubType == 2) {
            mult = 2.0f;
            prt.m_mult[4] *= 0.5f;
        } else {
            prt.m_mult[4] *= 0.7f;
        }

        CVector step;
        step.x = gTimeStep * vehicle->m_vecMoveSpeed.x;
        step.y = gTimeStep * vehicle->m_vecMoveSpeed.y;
        step.z = gTimeStep * vehicle->m_vecMoveSpeed.z;
        float length = step.Magnitude();
        int count = (int)(length * mult);
        int n;
        if (count < 1)
            n = 1;
        else
            n = count;
        for (int i = 0; i < n; i++) {
            CVector dir;
            dir.x = WheelRandRange(0.0f, vehicle->m_vecMoveSpeed.x * absGas * -40.0f);
            dir.y = WheelRandRange(0.0f, vehicle->m_vecMoveSpeed.y * absGas * -40.0f);
            dir.z = WheelRandRange(0.2f, scale + 0.8f);
            float frac = 1.0f - (float)i / (float)n;
            CVector back;
            back.x = frac * step.x;
            back.y = frac * step.y;
            back.z = frac * step.z;
            CVector pos;
            pos.x = point.x - back.x;
            pos.y = point.y - back.y;
            pos.z = point.z - back.z;
            gFx.prt_sand->AddParticle(&pos, &dir, 0.0f, &prt, -1.0f, brightness, 0.7f, false);
        }
    }
}

// 0x4a7570
void CFx::Func_4a7570(CVector* param_1) {
    const CVector& camera = gCamera.m_matrix ? gCamera.m_matrix->pos : (*gCamera.m_placement.GetPos());
    CVector d = camera - *param_1;
    float d2 = d.MagnitudeSqr();
    if (!(d2 > 625.0f)) {
        CFxSystem* sys = gFxManager.CreateFxSystemByName("water_hydrant", param_1, 0, false);
        if (sys) sys->PlayAndKill();
    }
}

// 0x4a7600
void CFx::Func_4a7600(CPlaceable* param_1, CVector* param_2, CVector* param_3, char param_4) {
    const CVector& cam = gCamera.m_matrix ? gCamera.m_matrix->pos : (*gCamera.m_placement.GetPos());
    CVector rel = cam - *param_2;
    if (rel.x * rel.x + rel.y * rel.y + rel.z * rel.z > 625.0f) return;

    CPlaceable* entity = param_1;
    RwMatrix_fx* parent = nullptr; // 0x4b09e0 matrix when param_1 == 0, else the entity's child matrix
    CVector offset;
    bool ownMatrix = false;
    if (param_1 == 0) {
        parent = gFxManager.FxRwMatrixCreate();
        Func_4a4ef0(parent, param_2, param_3);
        offset.x = offset.y = offset.z = 0.0f;
        ownMatrix = true;
    } else {
        CMatrix* m = (CMatrix*)entity->m_matrix;
        CVector* base = m ? &m->pos : entity->m_placement.GetPos();
        CVector d = *param_2 - *base;
        if (m == nullptr) {
            // the asm: AllocateMatrix on the entity, then UpdateMatrix on its placement (+4) with the new matrix pointer (+0x14)
            CPlaceable* placeable = entity;
            placeable->AllocateMatrix();
            placeable->m_placement.UpdateMatrix(placeable->m_matrix);
        }
        CVector out;
        CVector* res = (&(out = Multiply3x3_VM(d, *((CMatrix*)entity->m_matrix))));
        offset = *res;
        RwObject* obj = ((CEntity*)entity)->m_rwObject; // +0x18
        if (obj == 0) return;
        parent = &obj->parent->modelling; // the object's frame (+4), its modelling matrix (+0x10)
    }

    if (parent) {
        CFxSystem* sys;
        if (param_4 && (sys = gFxManager.CreateFxSystemByName("gunflash", &offset, parent, false)) != nullptr) {
            if (param_1 == 0) sys->CopyParentMatrix();
            sys->PlayAndKill();
        }
        sys = gFxManager.CreateFxSystemByName("gunsmoke", &offset, parent, false);
        if (sys) {
            if (param_1 == 0) sys->CopyParentMatrix();
            sys->PlayAndKill();
        }
    }
    if (ownMatrix) gFxManager.FxRwMatrixDestroy(parent);
}

// 0x4a77c0
void CFx::AddTankFire(CVector* param_1, CVector* param_2) {
    const CVector& camera = gCamera.m_matrix ? gCamera.m_matrix->pos : (*gCamera.m_placement.GetPos());
    float d[3];
    d[0] = camera.x - param_1->x;
    d[1] = camera.y - param_1->y;
    d[2] = camera.z - param_1->z;
    if (d[0] * d[0] + d[1] * d[1] + d[2] * d[2] <= 625.0f) {
        RwMatrix_fx* m = gFxManager.FxRwMatrixCreate();
        Func_4a4ef0(m, param_1, param_2);
        d[0] = 0.0f;
        d[1] = 0.0f;
        d[2] = 0.0f;
        CFxSystem* sys = gFxManager.CreateFxSystemByName("tank_fire", (CVector*)d, m, false);
        if (sys) {
            sys->CopyParentMatrix();
            sys->PlayAndKill();
        }
        gFxManager.FxRwMatrixDestroy(m);
    }
}

// name: Android Fx_c::TriggerWaterSplash(CVector&) (water_splash_big)
// 0x4a7890
void CFx::TriggerWaterSplash(CVector* param_1) {
    const CVector& camera = gCamera.m_matrix ? gCamera.m_matrix->pos : (*gCamera.m_placement.GetPos());
    CVector d = camera - *param_1;
    float dist = d.MagnitudeSqr();
    if (!(dist > 625.0f)) {
        CFxSystem* sys = gFxManager.CreateFxSystemByName("water_splash_big", param_1, 0, false);
        if (sys) sys->PlayAndKill();
    }
}

// name: Android Fx_c::TriggerBulletSplash(CVector&) (water_splash)
// 0x4a7920
void CFx::TriggerBulletSplash(CVector* param_1) {
    const CVector& camera = gCamera.m_matrix ? gCamera.m_matrix->pos : (*gCamera.m_placement.GetPos());
    CVector d = camera - *param_1;
    float dist = d.MagnitudeSqr();
    if (!(dist > 625.0f)) {
        CFxSystem* sys = gFxManager.CreateFxSystemByName("water_splash", param_1, 0, false);
        if (sys) sys->PlayAndKill();
    }
}

// name: Android Fx_c::TriggerFootSplash(CVector&) (water_splsh_sml)
// 0x4a79b0
void CFx::TriggerFootSplash(CVector* param_1) {
    const CVector& camera = gCamera.m_matrix ? gCamera.m_matrix->pos : (*gCamera.m_placement.GetPos());
    CVector d = camera - *param_1;
    float dist = d.MagnitudeSqr();
    if (!(dist > 625.0f)) {
        CFxSystem* sys = gFxManager.CreateFxSystemByName("water_splsh_sml", param_1, 0, false);
        if (sys) sys->PlayAndKill();
    }
}

// 0x4a7a40
FxEntitySystem* FxEntitySystem::DeleteSelf(char flags) {
    this->~FxEntitySystem();
    if ((flags & 1)) {
        operator delete(this);
    }
    return this;
}

// a particle system for an entity (2d effect), kept in the entity list and played
// 0x4a7a70
void CFx::Func_4a7a70(CEntity* entity, const char* name, CVector* offset, RwMatrix_fx* rwMatrix) {
    CFxSystem* sys = gFxManager.CreateFxSystemByName(name, offset, rwMatrix, true);
    if (!sys)
        return;
    FxEntitySystem* node = new FxEntitySystem;
    node->m_System = sys;
    node->m_Entity = (void*)entity;
    m_entityFx.AddToFront((CListLink*)node);
    node->m_System->Play();
}

// kills and frees every particle system of that entity
// 0x4a7b10
void CFx::Func_4a7b10(CEntity* entity) {
    FxEntitySystem* next;
    for (FxEntitySystem* n = (FxEntitySystem*)m_entityFx.head; n; n = next) {
        next = (FxEntitySystem*)n->next;
        if (n->m_Entity == (void*)entity) {
            m_entityFx.Remove((CListLink*)n);
            n->m_System->Kill();
            delete n;
        }
    }
}

// name: Android Fx_c::Exit (ExitEntitySystems, ExitStaticSystems, g_fxMan.Exit)
// 0x4a7bb0
void CFx::Exit() {
    ExitEntitySystems();
    ExitStaticSystems();
    gFxManager.Func_4b1020();
}

// 0x4a7be0
float Func_4a7be0(float a0) { return sqrt(a0); }

typedef int (*RwRenderState_4a7)(int state, void* value);
// starts a batch of im3d triangles in the buffer at 0xcef2a8 with that texture raster
// 0x4a7cb0
void FxRenderBegin(void* old, int a1, int a2) {
    void* raster = old; // sic: the original passes the address of the argument for the read-back
    gFx.m_ltm = a1;
    gFx.m_numTris = 0;
    gFx.m_numVerts = 0;
    gFx.m_raster = raster;
    gFx.m_im3dFlags = a2;
    gFx.m_nextVert = gTempVerts;
    ((RwRenderState_4a7)gRwEngineInstance->dOpenDevice.fpRenderStateGet)(1, &old);
    if (old != raster)
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(1, raster);
}

// one vertex: position, colour 0xaarrggbb at +0x18 (uv at +0x1c, written by the caller below)
static void AddVertex_4a7(float x, float y, float z, int r, int g, int b, int a) {
    CIm3DVertex* v = gFx.m_nextVert;
    v->pos.x = x;
    v->pos.y = y;
    v->pos.z = z;
    v->color = ((a << 8 | r) << 8 | g) << 8 | b;
    gFx.m_nextVert++;
    gFx.m_numVerts++;
}

// adds a triangle to the batch; flushes it when the buffer is full
// 0x4a7d10
void FxRenderAddTri(float x0, float y0, float z0, float x1, float y1, float z1, float x2, float y2, float z2,
                    float u0, float v0, float u1, float v1, float u2, float v2,
                    int r0, int g0, int b0, int a0, int r1, int g1, int b1, int a1, int r2, int g2, int b2, int a2) {
    AddVertex_4a7(x0, y0, z0, r0, g0, b0, a0);
    AddVertex_4a7(x1, y1, z1, r1, g1, b1, a1);
    AddVertex_4a7(x2, y2, z2, r2, g2, b2, a2);
    if (gFx.m_raster) {
        CIm3DVertex* nv = gFx.m_nextVert;
        nv[-3].u = u0;
        nv[-3].v = v0;
        nv[-2].u = u1;
        nv[-2].v = v1;
        nv[-1].u = u2;
        nv[-1].v = v2;
    }
    gFx.m_numTris++;
    if (gFx.m_numVerts >= 0x7fd || gFx.m_numTris >= 0xfff) {
        if (RwIm3DTransform(gTempVerts, gFx.m_numTris * 3, (void*)(intptr_t)gFx.m_ltm, gFx.m_im3dFlags)) {
            RwIm3DRenderPrimitive(3);
            RwIm3DEnd();
        }
        gFx.m_numTris = 0;
        gFx.m_numVerts = 0;
        gFx.m_nextVert = gTempVerts;
    }
}

// 0x4a7ec0
void FxRenderEnd() {
    if (gFx.m_numTris) {
        if (RwIm3DTransform(gTempVerts, gFx.m_numTris + gFx.m_numTris * 2, (void*)(intptr_t)gFx.m_ltm, gFx.m_im3dFlags)) {
            RwIm3DRenderPrimitive(3);
            RwIm3DEnd();
        }
        gFx.m_numTris = 0;
        gFx.m_numVerts = 0;
        gFx.m_nextVert = gTempVerts;
        return;
    }
}

// in rotated into the frame whose up is dir (right = dir x a fixed skew vector, normalised)
// 0x4a7f20
void Func_4a7f20(CVector* out, CVector* in, CVector* dir) {
    CVector r;
    r.x = dir->y * 0.7071f - dir->z * 0.5657f;
    r.y = dir->z * 0.4243f - dir->x * 0.7071f;
    r.z = dir->x * 0.5657f - dir->y * 0.4243f;
    RwV3dNormalize(&r, &r);
    float ux = r.z * dir->y - r.y * dir->z;
    float uy = r.x * dir->z - r.z * dir->x;
    float uz = r.y * dir->x - r.x * dir->y;
    RwMatrix_fx* m = gFxManager.FxRwMatrixCreate();
    m->right.x = r.x;
    m->right.y = r.y;
    m->right.z = r.z;
    m->up.x = dir->x;
    m->up.y = dir->y;
    m->up.z = dir->z;
    m->at.x = ux;
    m->at.y = uy;
    m->at.z = uz;
    m->pos.x = 0.0f;
    m->pos.y = 0.0f;
    m->pos.z = 0.0f;
    RwMatrixUpdate(m);
    RwV3dTransformVectors(out, in, 1, m);
    gFxManager.FxRwMatrixDestroy(m);
}

extern float gSinTable[256]; // 0xc40ef0: sin(i * 2pi / 256)
// in rotated by angle (radians) around the unit axis, with the 256-entry sine table (cos = 64 entries on)
// 0x4a8030
void Func_4a8030(CVector* out, CVector* in, CVector* axis, float angle) {
    float t = angle * 256.0 / TWO_PI;
    float c = gSinTable[(int)(64.0 + t) & 0xff];
    float sn = gSinTable[(int)t & 0xff];
    float k = 1.0f - c;
    float x = axis->x, y = axis->y, z = axis->z;
    out->x = (c + k * x * x) * in->x + (k * x * y - sn * z) * in->y + (k * x * z + sn * y) * in->z;
    out->y = (sn * z + k * x * y) * in->x + (k * y * y + c) * in->y + (k * y * z - sn * x) * in->z;
    out->z = (k * x * z - sn * y) * in->x + (sn * x + k * y * z) * in->y + (k * z * z + c) * in->z;
}

// 0x4a81c0 target: ??_UCFxParticle@@SAPAXI@Z
void* CFxParticle::operator new[](size_t size) { return gFxManager.m_pool.GetMem(size, sizeof(void*)); }

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
float g_9151b0 = 0.0004f; // 0x9151b0
// 0x899840 target: ??__Eg_b0d054@@YAXXZ
float g_b0d054 = g_9151b0 * 10.0; // 0xb0d054
float g_9151e8 = 0.0004f; // 0x9151e8
// 0x899860 target: ??__Eg_b0d060@@YAXXZ
float g_b0d060 = g_9151e8 * 10.0; // 0xb0d060
float g_915238 = 0.0004f; // 0x915238
// 0x8998a0 target: ??__Eg_b1203c@@YAXXZ
float g_b1203c = g_915238 * 10.0; // 0xb1203c
float g_91524c = 0.0004f; // 0x91524c
// 0x8998d0 target: ??__Eg_b120d4@@YAXXZ
float g_b120d4 = g_91524c * 10.0; // 0xb120d4
float g_915264 = 0.0004f; // 0x915264
// 0x8998f0 target: ??__Eg_b12594@@YAXXZ
float g_b12594 = g_915264 * 10.0; // 0xb12594
float g_915280 = 0.0004f; // 0x915280
// 0x899910 target: ??__Eg_b1259c@@YAXXZ
float g_b1259c = g_915280 * 10.0; // 0xb1259c
float g_9152a8 = 0.0004f; // 0x9152a8
// 0x899930 target: ??__Eg_b125d8@@YAXXZ
float g_b125d8 = g_9152a8 * 10.0; // 0xb125d8
float g_915838 = 0.0004f; // 0x915838
// 0x8999f0 target: ??__Eg_b1270c@@YAXXZ
float g_b1270c = g_915838 * 10.0; // 0xb1270c

// the implicit ctor/dtor: only m_entityFx (+0x44, 0xb12624) has them
// 0x899950 target: ??__EgFx@@YAXXZ
// 0x89d330 target: ??__FgFx@@YAXXZ
CFx gFx; // 0xb125e0

// static initializer: 210 elements of 0x20, the inline ctor clears +0x1c and +0
// 0x899880 target: ??__EgSetPieces@@YAXXZ
CSetPiece gSetPieces[210]; // 0xb0d068 name: Android CSetPieces::aSetPieces


// 0x4a0a30
unsigned int Func_4a0a30(int param_1) {
    unsigned int local_1c[6];

    local_1c[0] = 0x15;
    local_1c[1] = 0x42;
    local_1c[2] = 0x50;
    local_1c[3] = 0x14f;
    local_1c[4] = 0x16;
    local_1c[5] = 0xf5;
    return local_1c[param_1];
}

// 0x4a2720 target: ?GetIndex@?$ObjectPool@UCStuntJump@@@@QAEHPAUCStuntJump@@@Z
template int ObjectPool<CStuntJump>::GetIndex(CStuntJump* p);

// name: Android CStuntJumpManager::ShutdownForRestart
// 0x4a2f00
void ShutdownStuntJumpsForRestart() {
    ((CStuntJumpPool*)gStuntJumpPool)->ResetFlags();
    gActiveStuntJump = 0;
    gStuntJumpHitReward = 0;
    gStuntJumpTimer = 0;
    gStuntJumpState = 0;
    gUSJCount = 0;
    gNumStuntJumpsCompleted = 0;
}

// 0x4a39a0
unsigned int Func_4a39a0(float param_1) {
    if ((((float)60.0 < param_1) && (param_1 < 1.5e+02f)) ||
        (((float)240.0 < param_1) && (param_1 < 3.3e+02f))) {
        return 1;
    }
    return 2;
}

CBaseModelInfo* GetModelInfoByName(const char* name, int* id); // 0x4cf9a0
int FindWeaponType(const char* name);         // 0x7772a0
unsigned int HashKeyUpper(unsigned char*); // 0x54d090
void SetModelIsDeletable(int);                    // 0x40a060

// 0x4a0910
void Func_4a0910(int param_1) {
    SetModelIsDeletable((param_1 + 25575));
    return;
}

// 0x4a0f50
void Func_4a0f50(int param_1, int param_2) {
    if (param_1 != -1) {
        if ((param_1 == 0x42) || (param_1 == 0x50)) {
            param_2 = param_2 * 10;
        }
        AddSignedStatDelta(param_1, ((float)param_2));
    }
    return;
}

// 0x4a1ef0
void Func_4a1ef0(int param_1, int param_2) {
    int iVar1;
    int local_1c[6];

    if (param_1 != -1) {
        local_1c[0] = 0x15;
        local_1c[1] = 0x42;
        local_1c[2] = 0x50;
        local_1c[3] = 0x14f;
        local_1c[4] = 0x16;
        local_1c[5] = 0xf5;
        iVar1 = local_1c[param_1];
        param_1 = param_2;
        if (iVar1 != -1) {
            if ((iVar1 == 0x42) || (iVar1 == 0x50)) {
                param_1 = param_2 * 10;
            }
            AddSignedStatDelta(iVar1, ((float)param_1));
        }
    }
    return;
}

// 0x4a3190
void Func_4a3190(RwObject* param_1, unsigned char param_2) {
    SetAtomicFlags((RpAtomic*)param_1, (unsigned short)param_2);
    return;
}


// 0x4a0c50
void Func_4a0c50(int param_1) {
    int iVar1;
    int iVar2;

    iVar1 = 0;
    if (0 < (int)gNumPriceModifiers) {
        do {
            if (param_1 == gPriceModifiers[iVar1][0]) break;
            iVar1 = iVar1 + 1;
        } while (iVar1 < (int)gNumPriceModifiers);
    }
    if ((iVar1 != gNumPriceModifiers) && (iVar2 = gNumPriceModifiers + -1, gNumPriceModifiers = iVar2, 0 < iVar2)) {
        gPriceModifiers[iVar1][0] = gPriceModifiers[iVar2][0];
        gPriceModifiers[iVar1][1] = gPriceModifiers[iVar2][1];
    }
    return;
}

// 0x4a3320
CVector* Func_4a3320(int param_1) { // CTagManager::GetTagPos
    CEntity* e = gTagDesc[param_1].Entity;
    if (e->m_matrix != 0)
        return &e->m_matrix->pos;
    return e->m_placement.GetPos();
}

// rect = {x0, y1, x1, y0} floats; counts the pre-render entities whose position is inside it
// and returns the percentage of those (value > 0xe4) among them
// 0x4a3530
int Func_4a3530(float* rect) {
    int inside = 0;
    int bright = 0;
    int i = gPreRenderCount;
    if (i != 0) {
        do {
            i--;
            tTagDesc* ent = &gTagDesc[i];
            CEntity* e = ent->Entity;
            CMatrixLink* m = e->m_matrix;
            float* p = m ? &m->pos.x : &e->m_placement.x;
            if (rect[0] <= p[0] && p[0] <= rect[2] && rect[3] <= p[1] && p[1] <= rect[1]) {
                inside++;
                if (ent->Alpha > 0xe4)
                    bright++;
            }
        } while (i != 0);
    }
    return (int)((double)bright / (double)inside * 100.0);
}

// 0x4a35e0
CEntity* Func_4a35e0(float* param_1) { // CTagManager::GetNearestTag
    CMatrixLink* iVar1;
    float fVar2;
    int iVar4;
    float fVar5;
    float* pfVar6;
    int iVar7;

    iVar4 = -1;
    fVar5 = FLT_MAX;
    iVar7 = gPreRenderCount;
    while (iVar7 != 0) {
        CEntity* tag = gTagDesc[iVar7 - 1].Entity;
        iVar1 = tag->m_matrix;
        iVar7 = iVar7 + -1;
        if (iVar1 == 0) {
            pfVar6 = &tag->m_placement.x;
        } else {
            pfVar6 = &iVar1->pos.x;
        }
        fVar2 = (*param_1 - *pfVar6) * (*param_1 - *pfVar6) +
                (param_1[1] - pfVar6[1]) * (param_1[1] - pfVar6[1]);
        if (fVar2 < fVar5) {
            iVar4 = iVar7;
            fVar5 = fVar2;
        }
    }
    return gTagDesc[iVar4].Entity;
}

// 0x4a4bc0
CFx* CFx::Func_4a4bc0() {
    // the out-of-line copy of the ctor (the static initializer of gFx inlines it); MSVC explicit constructor call
    // (no null check of placement new)
    m_entityFx.CList::CList();
    return this;
}

void Func_4a1ef0(int, int);            // 0x4a1ef0

// 0x4a1f60
void Func_4a1f60(int param_1, char param_2) {
    if (param_2 != '\0') {
        Func_4a1ef0(((int)(char)gShopItemStats_b0ed18[param_1][0]), ((int)(char)gShopItemStats_b0ed18[param_1][1]));
        Func_4a1ef0(((int)(char)gShopItemStats_b0ed18[param_1][2]), ((int)(char)gShopItemStats_b0ed18[param_1][3]));
        return;
    }
    Func_4a1ef0(((int)(char)gShopItemStats_b0ed18[param_1][0]), (-(int)(char)gShopItemStats_b0ed18[param_1][1]));
    Func_4a1ef0(((int)(char)gShopItemStats_b0ed18[param_1][2]), (-(int)(char)gShopItemStats_b0ed18[param_1][3]));
    return;
}

// 0x4a3460
void Func_4a3460(float* param_1, unsigned char param_2) { // CTagManager::SetAlphaInArea (rect: x0, y1, x1, y0)
    CEntity* tag;
    float* pfVar2;
    int iVar3;

    iVar3 = gPreRenderCount;
    while (iVar3 != 0) {
        tag = gTagDesc[iVar3 - 1].Entity;
        iVar3 = iVar3 + -1;
        if (tag->m_matrix == 0) {
            pfVar2 = &tag->m_placement.x;
        } else {
            pfVar2 = &tag->m_matrix->pos.x;
        }
        if ((((*param_1 <= *pfVar2) && (*pfVar2 <= param_1[2])) && (param_1[3] <= pfVar2[1])) &&
            (pfVar2[1] <= param_1[1])) {
            if (tag->m_rwObject != 0) {
                SetAtomicFlags((RpAtomic*)tag->m_rwObject, ((unsigned short)param_2));
            }
            gTagDesc[iVar3].Alpha = param_2;
        }
    }
    gNumTagged = 0;
    iVar3 = gPreRenderCount;
    while (iVar3 != 0) {
        iVar3 = iVar3 + -1;
        if (0xe4 < gTagDesc[iVar3].Alpha) {
            gNumTagged = gNumTagged + 1;
        }
    }
    return;
}

// 0x4a36e0
unsigned short Func_4a36e0(float param_1, float param_2, float param_3, float param_4, float param_5, float param_6, float param_7, float param_8) {
    float fVar1;
    unsigned short uVar2;

    fVar1 = ((param_6 - param_2) * (param_3 - param_1) - (param_5 - param_1) * (param_4 - param_2)) *
            ((param_8 - param_2) * (param_3 - param_1) - (param_7 - param_1) * (param_4 - param_2));
    uVar2 = (unsigned short)(0.0 < fVar1) << 8 | (unsigned short)(fVar1 != fVar1) << 10 | (unsigned short)(fVar1 == 0.0) << 0xe;
    if (0.0 >= fVar1) {
        fVar1 = ((param_7 - param_5) * (param_4 - param_6) - (param_3 - param_5) * (param_8 - param_6)) * ((param_2 - param_6) * (param_7 - param_5) - (param_1 - param_5) * (param_8 - param_6));
        uVar2 = (unsigned short)(fVar1 < 0.0) << 8 | (unsigned short)(fVar1 != fVar1) << 10 | (unsigned short)(fVar1 == 0.0) << 0xe;
        if (fVar1 < 0.0 || (fVar1 == 0.0) != 0) {
            return ((unsigned short)(((unsigned short)(unsigned char)((char)(uVar2 >> 8)) << 8) | (unsigned char)1));
        }
    }
    return uVar2;
}


// 0x4a3260
void Func_4a3260() {
    int iVar1;

    gNumTagged = 0;
    iVar1 = gPreRenderCount;
    while (iVar1 != 0) {
        iVar1 = iVar1 + -1;
        if (0xe4 < gTagDesc[iVar1].Alpha) {
            gNumTagged = gNumTagged + 1;
        }
    }
    return;
}

extern unsigned int gPriceSectionLoaded;  // 0xb12010
void SetModelIsDeletable(int);          // 0x40a060

// 0x4a0db0
void Func_4a0db0() {
    int iVar1;

    gString[0] = 0;
    const char* p = gShopSectionNames[gPriceSectionLoaded]; // local only to match the register
    iVar1 = CAnimManager::GetAnimationBlockIndex(p);
    if (iVar1 != -1) {
        SetModelIsDeletable((iVar1 + 25575));
    }
    gPriceSectionLoaded = 0;
    return;
}


// 0x4a0ca0
int Func_4a0ca0(int param_1) {
    int iVar1;
    ShopLayoutEntry* piVar2;

    iVar1 = 0;
    if (0 < g_b12014_4a2) {
        piVar2 = g_b0ff38_ent;
        do {
            if (piVar2->id == param_1) {
                return iVar1;
            }
            iVar1 = iVar1 + 1;
            piVar2 = piVar2 + 1;
        } while (iVar1 < g_b12014_4a2);
    }
    return -1;
}

static inline int FindShopItem_4a0(int key) {
    for (int i = 0; i < g_b12014_4a2; i++) {
        if (g_b0ff38_ent[i].id == key)
            return i;
    }
    return -1;
}

// 0x4a0d60
unsigned int Func_4a0d60(int param_1, int param_2) {
    int iVar1 = FindShopItem_4a0(param_1);
    unsigned int ret = 0;
    switch (param_2) {
        case 0:
            ret = g_b0ff38_ent[iVar1].field_8;
            break;
        case 1:
            ret = g_b0ff38_ent[iVar1].field_c;
            break;
    }
    return ret;
}

// 0x4a11d0
void Func_4a11d0() {
    memcpy(gPlayerInfos[(unsigned int)gPlayerIndex].m_ped->m_playerData->m_pPedClothesDesc->field_0,
           gSavedClothes.field_0, 0x78);
    g_b0eac1_4a2 = 0;
}

// 0x4a1dc0
void Func_4a1dc0(int param_1, unsigned int param_2) {
    int iVar1;
    int iVar2;
    ShopLayoutEntry* piVar3;

    iVar2 = gNumPriceModifiers;
    iVar1 = 0;
    if (0 < gNumPriceModifiers) {
        do {
            if (param_1 == gPriceModifiers[iVar1][0]) {
                gPriceModifiers[iVar1][1] = param_2;
                break;
            }
            iVar1 = iVar1 + 1;
        } while (iVar1 < gNumPriceModifiers);
    }
    if (iVar1 == iVar2) {
        gPriceModifiers[iVar2][0] = param_1;
        gPriceModifiers[iVar2][1] = param_2;
        gNumPriceModifiers = iVar2 + 1;
    }
    iVar2 = 0;
    if (0 < g_b12014_4a2) {
        piVar3 = g_b0ff38_ent;
        while (piVar3->id != param_1) {
            iVar2 = iVar2 + 1;
            piVar3 = piVar3 + 1;
            if (g_b12014_4a2 <= iVar2) {
                return;
            }
        }
        if (iVar2 != -1) {
            g_b0ff38_ent[iVar2].field_4 = param_2;
        }
    }
    return;
}

bool BloodOn(); // 0x54d750
void AddPermanentShadow(unsigned char type, void* tex, CVector* pos, float fx, float fy, float sx, float sy,
                               short intensity, unsigned char r, unsigned char g, unsigned char b, float zDist,
                               unsigned life, float scale); // 0x746680
unsigned char gBranchAddress_b0eae2; // 0xb0eae2
void* GetModelInfoByName(void*, int*);      // 0x4cf9a0
void Func_4a0c50(int);               // 0x4a0c50
void Func_4a1dc0(int, unsigned int); // 0x4a1dc0

// 0x4a1210
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void Func_4a1210() {
    unsigned char uVar1;
    CVehicle* pvVar2;
    unsigned short* puVar3;
    int iVar4;
    unsigned short* puVar5;
    int iVar6;
    unsigned char* puVar7;
    int local_8;

    pvVar2 = FindPlayerVehicle((-1), false);
    puVar3 = (unsigned short*)g_b0eac4;
    puVar5 = (unsigned short*)pvVar2->m_anUpgrades;
    do {
        *puVar3 = *puVar5;
        puVar3 = puVar3 + 1;
        puVar5 = puVar5 + 1;
    } while (puVar3 < (unsigned short*)(g_b0eac4 + 15)); // the original's bound is 0xb0eae2, the end of the 15 slots
    if (pvVar2->m_nVehicleType == 0) {
        puVar7 = (unsigned char*)g_b0eaa8;
        iVar6 = -2;
        local_8 = 0x19;
        do {
            switch (iVar6) {
                case 0:
                    iVar4 = ((CAutomobile*)pvVar2)->m_damageManager.GetWheelStatus(2);
                    *puVar7 = (char)iVar4;
                    break;
                default:
                    *puVar7 = 0;
                    break;
                case 2:
                    iVar4 = ((CAutomobile*)pvVar2)->m_damageManager.GetWheelStatus(3);
                    *puVar7 = (char)iVar4;
                    break;
                case 3:
                    iVar4 = ((CAutomobile*)pvVar2)->m_damageManager.GetWheelStatus(0);
                    *puVar7 = (char)iVar4;
                    break;
                case 5:
                    iVar4 = ((CAutomobile*)pvVar2)->m_damageManager.GetWheelStatus(1);
                    *puVar7 = (char)iVar4;
                    break;
                case 10:
                    uVar1 = (unsigned char)((CAutomobile*)pvVar2)->m_damageManager.GetPanelStatus(5);
                    *puVar7 = uVar1;
                    break;
                case 0xb:
                    uVar1 = (unsigned char)((CAutomobile*)pvVar2)->m_damageManager.GetPanelStatus(6);
                    *puVar7 = uVar1;
                    break;
                case 0xe:
                    iVar4 = ((CAutomobile*)pvVar2)->m_damageManager.GetDoorStatus(0);
                    *puVar7 = (char)iVar4;
                    break;
                case 0xf:
                    iVar4 = ((CAutomobile*)pvVar2)->m_damageManager.GetDoorStatus(1);
                    *puVar7 = (char)iVar4;
            }
            iVar6 = iVar6 + 1;
            puVar7 = puVar7 + 1;
            local_8 = local_8 + -1;
        } while (local_8 != 0);
    }
    return;
}

// 0x4a1e40
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void Func_4a1e40(const char* param_1, char* param_2) {
    int iVar1;
    int iVar2;
    int local_8;

    iVar2 = 0;
    do {
        iVar1 = _stricmp((const char*)param_2, gShopSectionNames[iVar2]);
        if (iVar1 == 0) {
            if (((iVar2 == 4) || (iVar2 == 6)) || (iVar2 == 5)) {
                iVar2 = (int)HashKeyUpper(param_1);
                Func_4a0c50(iVar2);
                return;
            }
            if (iVar2 == 9) {
                iVar2 = FindWeaponType(param_1);
                Func_4a0c50(iVar2);
                return;
            }
            if (iVar2 == 2) goto LAB_004a1eb8;
            break;
        }
        iVar2 = iVar2 + 1;
    } while (iVar2 < 0xb);
    local_8 = -1;
    GetModelInfoByName(param_1, (&local_8));
LAB_004a1eb8:
    Func_4a0c50(local_8);
    return;
}

// 0x4a25b0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void Func_4a25b0(const char* param_1, char* param_2, unsigned int param_3) {
    int iVar1;
    int iVar2;
    int local_8;

    iVar2 = 0;
    do {
        iVar1 = _stricmp((const char*)param_2, gShopSectionNames[iVar2]);
        if (iVar1 == 0) {
            if (((iVar2 == 4) || (iVar2 == 6)) || (iVar2 == 5)) {
                iVar2 = (int)HashKeyUpper(param_1);
                Func_4a1dc0(iVar2, param_3);
                return;
            }
            if (iVar2 == 9) {
                iVar2 = FindWeaponType(param_1);
                Func_4a1dc0(iVar2, param_3);
                return;
            }
            if (iVar2 == 2) goto LAB_004a262c;
            break;
        }
        iVar2 = iVar2 + 1;
    } while (iVar2 < 0xb);
    local_8 = -1;
    GetModelInfoByName(param_1, (&local_8));
LAB_004a262c:
    Func_4a1dc0(local_8, param_3);
    return;
}

// 0x4a2cf0
void CStuntJumpPool::ResetFlags() {
    for (int i = 0; i < size; i++) {
        flags[i].free = 1;
        flags[i].id = 0;
    }
}

// 0x4a2cb0 target: ??1CStuntJumpPool@@QAE@XZ
CStuntJumpPool::~CStuntJumpPool() { Flush(); }

// 0x4a50a0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CFx::AddBlood(CVector* pos, CVector* dir, int param_4, float param_5) {
    float* param_2 = &pos->x;
    float* param_3 = &dir->x;
    CFx* param_1 = this;
    double fVar1;
    bool bVar2;
    float* pfVar3;
    int iVar4;
    unsigned int uVar5;
    CVector local_14; // x/y/z: the three float slots of one vector (was local_14/local_10/local_c)
    CVector local_20;
    CFx* local_8;

    local_8 = param_1;
    bVar2 = BloodOn();
    if (!bVar2)
        return;
    {
        if (gCamera.m_matrix != 0) {
            pfVar3 = &gCamera.m_matrix->pos.x;
        } else {
            pfVar3 = &gCamera.m_placement.x;
        }
        local_20.x = *pfVar3 - *param_2;
        local_20.y = pfVar3[1] - param_2[1];
        local_20.z = pfVar3[2] - param_2[2];
        float distSq = local_20.z * local_20.z + local_20.y * local_20.y + local_20.x * local_20.x;
        if (distSq > 625.0f)
            return;
        {
            CFxPrtMult local_3c(0.5f, 0.0f, 0.0f, 1.0f, 0.8f, 0.0f, 0.8f);
            if (0 < param_4) {
                do {
                    local_3c.m_mult[4] = (float)((double)(rand() % 10000) * 9.999999747378752e-05 * 0.30000001192092896 +
                                                 0.699999988079071); // the size
                    local_20.x = (float)(*param_3 * 1.5);
                    local_20.y = (float)(param_3[1] * 1.5);
                    local_20.z = (float)(1.5 * param_3[2]);
                    fVar1 = (rand() % 10000) * 9.999999747378752e-05;
                    local_20.x = ((fVar1 + fVar1) - 1.0) + local_20.x;
                    fVar1 = (rand() % 10000) * 9.999999747378752e-05;
                    local_20.y = ((fVar1 + fVar1) - 1.0) + local_20.y;
                    fVar1 = (rand() % 10000) * 9.999999747378752e-05;
                    local_20.z = ((fVar1 + fVar1) - 1.0) + local_20.z;
                    gFx.prt_blood->AddParticle((CVector*)param_2, &local_20, 0.0f, &local_3c, (-1.0f), param_5, 0.6f, false);
                    param_4 = param_4 + -1;
                    param_1 = local_8;
                } while (param_4 != 0);
            }
            local_20.x = (float)(*param_3 * 0.5);
            local_20.y = (float)(param_3[1] * 0.5);
            local_20.z = (float)(0.5 * param_3[2]);
            local_14.x = *param_2 + local_20.x;
            local_14.y = param_2[1] + local_20.y;
            local_14.z = param_2[2] + local_20.z;
            local_14.x = ((float)(rand() % 10000) * 9.999999747378752e-05 * 0.20000000298023224 -
                          0.1f) +
                         local_14.x;
            iVar4 = rand() % 10000;
            param_1->field_50 = param_1->field_50 + 1;
            uVar5 = (unsigned int)param_1->field_50 & 7;
            local_14.y = ((float)iVar4 * 9.999999747378752e-05 * 0.20000000298023224 -
                          0.1f) +
                         local_14.y;
            local_14.z = local_14.z + 1.0;
            if (uVar5 == 5) {
                uVar5 = rand();
                AddPermanentShadow(1, gShadowTextures[8], &local_14, 0.1f, 0.0f, 0.0f, -0.1f, 0xff, 0xc8, 0, 0, 4.0f, (uVar5 & 0xfff) + 2000, 1.0f);
                return;
            }
            if (uVar5 == 2) {
                uVar5 = rand();
                AddPermanentShadow(1, gShadowTextures[8], &local_14, 0.2f, 0.0f, 0.0f, -0.2f, 0xff, 0xc8, 0, 0, 4.0f, (uVar5 & 0xfff) + 8000, 1.0f);
            }
        }
    }
    return;
}

void ShowGarageMessage(const char* key, short a, unsigned short time, short b); // 0x44aa80

// 0x4a3100
tTagDesc* Func_4a3100(CEntity* param_1) {
    int iVar1;

    iVar1 = gPreRenderCount;
    if (iVar1 != 0) {
        do {
            iVar1 = iVar1 + -1;
            if (gTagDesc[iVar1].Entity == param_1)
                return &gTagDesc[iVar1];
        } while (iVar1 != 0);
    }
    return (tTagDesc*)0x0;
}

// 0x4a3340
void Func_4a3340(CEntity* param_1, unsigned char param_2) { // CTagManager::SetAlpha
    bool justTagged = false;
    if (param_1->m_rwObject != (void*)0x0) {
        SetAtomicFlags((RpAtomic*)param_1->m_rwObject, (short)((unsigned short)param_2));
    }
    tTagDesc* tag = FindPreRender_4a31(param_1); // sic: null when the entity isn't listed
    if ((0xe4 < param_2) && (tag->Alpha < 0xe5)) {
        justTagged = true;
    }
    tag->Alpha = param_2;
    int numTags = gPreRenderCount;
    gNumTagged = 0;
    int i = numTags;
    while (i != 0) {
        i = i + -1;
        if (0xe4 < gTagDesc[i].Alpha) {
            gNumTagged = gNumTagged + 1;
        }
    }
    if (justTagged && (gCamera.m_WideScreenOn == '\0')) {
        if (gNumTagged == numTags) {
            ShowGarageMessage("TAG_ALL",(short)(-1), (unsigned short)5000, (short)(-1));
            return;
        }
        ShowGarageMessage("TAG_ONE",((short)gNumTagged), (unsigned short)5000, ((short)numTags));
    }
    return;
}

float AudioFloatAbs(float); // 0x4e1ac0

// 0x4a7bd0
float Func_4a7bd0(float arg0) {
    return fabs(arg0);
}

float g_91521c_tbl[7] = {1.0f, 1.0f, 1.0f, 1.2f, 0.0003125f, 0.02f, 27.777779f}; // 0x91521c
extern int gZonesCurrLevel;         // 0xc3099c

// 0x4a09a0
int Func_4a09a0(int key) {
    for (int i = 0; i < 0x230; i++) {
        if (gShopItemIds_b0f5d8[i] == key) return i;
    }
    return -1;
}

// 0x4a0cd0
int Func_4a0cd0(int key) {
    int i = 0;
    if (0 < g_b12014_4a2) {
        ShopLayoutEntry* p = g_b0ff38_ent;
        do {
            if (p->id == key) goto found;
            i++;
            p++;
        } while (i < g_b12014_4a2);
    }
    i = -1;
found:
    return (int)(g_b0ff38_ent[i].field_4 * g_91521c_tbl[gZonesCurrLevel]); // 0x853e30 is _ftol, not sqrt
}

// 0x4a0d20
unsigned char* Func_4a0d20(int key) {
    int i = 0;
    if (0 < g_b12014_4a2) {
        ShopLayoutEntry* p = g_b0ff38_ent;
        do {
            if (p->id == key) goto found;
            i++;
            p++;
        } while (i < g_b12014_4a2);
    }
    i = -1;
found:
    return g_b0ff38_ent[i].name; // the entry's 8-character name
}

// 0x4a0f10
bool Func_4a0f10(FILE* f, const char* a, const char* b) {
    if (FindShopSection_4a0df0(f, a)) {
        if (FindShopSection_4a0df0(f, b))
            return true;
    }
    return false;
}

// 0x4a1570
char Func_4a1570(int id) {
    int i;
    for (i = 0; i < 0x230; i++)
        if (gShopItemIds_b0f5d8[i] == id)
            goto found;
    i = -1; // sic: the original reads the flag byte at index -1 when the id is unknown
found:
    return gHasBought[i];
}

// name: Android CShopping::ShutdownForRestart (560 bought flags)
// 0x4a15d0
void ShutdownShoppingForRestart() {
    void* d = (void*)gShopSectionNames[gPriceSectionLoaded];
    gString[0] = 0;
    int r = CAnimManager::GetAnimationBlockIndex((const char*)d);
    if (r != -1)
        SetModelIsDeletable(r + 25575);
    gPriceSectionLoaded = 0;
    gNumPriceModifiers = 0;
    memset(gHasBought, 0, 0x230);
}

void SuspendCounter();                                // 0x57a7e0
void ResumeCounter();                                 // 0x57a810
void RequestModel(int id, int flags);          // 0x408b00
extern int gNumItemsInShop;                              // 0xb12038

// 0x4a1630
void Func_4a1630() {
    FILE* f = FileOpen("data\\shopping.dat", "r");
    FindShopSection_4a0df0(f, "prices");
    gNumBuyableItems = 0;
    for (const char* sec = NextShopSection_4a0e90(f); sec; sec = NextShopSection_4a0e90(f)) {
        int type = -1;
        for (int i = 0; i < 11; i++) {
            if (!_stricmp(sec, gShopSectionNames[i])) {
                type = i;
                break;
            }
        }
        for (char* l = LoadLine(f); l; l = LoadLine(f)) {
            if (*l == '#' || !*l)
                continue;
            if (l[0] == 'e' && l[1] == 'n' && l[2] == 'd')
                break;
            char* name = strtok(l, " \t,");
            int id = 0; // type 2 leaves it unset in the original
            if (type == 4 || type == 5 || type == 6)
                id = (int)HashKeyUpper(name);
            else if (type == 9)
                id = FindWeaponType(name);
            else if (type != 2) {
                id = -1;
                GetModelInfoByName(name, &id);
            }
            int n = gNumBuyableItems;
            gShopItemIds_b0f5d8[n] = id;
            gHasBought[n] = 0;
            strtok(0, " \t,");
            if (type >= 4 && type <= 6) {
                strtok(0, " \t,");
                strtok(0, " \t,");
            } else if (type == 9) {
                strtok(0, " \t,");
            }
            char* a = strtok(0, " \t,");
            char* b = strtok(0, " \t,");
            char* c = strtok(0, " \t,");
            char* d = strtok(0, " \t,");
            gShopItemStats_b0ed18[n][0] = (signed char)GetShopStatIndex_4a0a70(a);
            gShopItemStats_b0ed18[n][2] = (signed char)GetShopStatIndex_4a0a70(c);
            gShopItemStats_b0ed18[n][1] = (signed char)atoi(b);
            gShopItemStats_b0ed18[n][3] = (signed char)atoi(d);
            gNumBuyableItems = n + 1;
        }
    }
    FileClose(f);
}

// 0x4a1850
void Func_4a1850_lb8(const char* name) {
    int type = -1;
    for (int i = 0; i < 11; i++) {
        if (!_stricmp(name, gShopSectionNames[i])) {
            type = i;
            break;
        }
    }
    if (type == (int)gPriceSectionLoaded)
        return;
    if (gPriceSectionLoaded) {
        int r = CAnimManager::GetAnimationBlockIndex(gShopSectionNames[gPriceSectionLoaded]);
        if (r != -1)
            SetModelIsDeletable(r + 25575);
    }
    gPriceSectionLoaded = type;
    g_b12014_4a2 = 0;
    gNumItemsInShop = 0;
    SuspendCounter();
    FILE* f = FileOpen("data\\shopping.dat", "r");
    if (FindShopSection_4a0df0(f, "prices"))
        FindShopSection_4a0df0(f, name);
    for (char* l = LoadLine(f); l; l = LoadLine(f)) {
        if (*l == '#' || !*l)
            continue;
        if (l[0] == 'e' && l[1] == 'n' && l[2] == 'd')
            break;
        char* tok = strtok(l, " \t,");
        int key = ResolveNameToKey(tok, (int)gPriceSectionLoaded);
        int cnt = g_b12014_4a2;
        ShopLayoutEntry* row = &g_b0ff38_ent[cnt];
        row->id = key;
        strncpy((char*)row->name, strtok(0, " \t,"), 8);
        switch ((int)gPriceSectionLoaded) {
            case 4:
            case 5: {
                char* a = strtok(0, " \t,");
                char* b = strtok(0, " \t,");
                row->field_8 = (int)HashKeyUpper(a);
                row->field_c = atoi(b);
                break;
            }
            case 6: {
                char* a = strtok(0, " \t,");
                char* b = strtok(0, " \t,");
                row->field_8 = (a[0] == '-') ? -1 : atoi(a);
                row->field_c = (int)HashKeyUpper(b);
                break;
            }
            case 9:
                row->field_8 = atoi(strtok(0, " \t,"));
                break;
        }
        for (int i = 0; i < 4; i++)
            strtok(0, " \t,");
        row->field_4 = atoi(strtok(0, " \t,"));
        for (int i = 0; i < gNumPriceModifiers; i++)
            if (row->id == gPriceModifiers[i][0])
                row->field_4 = gPriceModifiers[i][1];
        g_b12014_4a2++;
    }
    FileClose(f);
    int r = CAnimManager::GetAnimationBlockIndex(gShopSectionNames[gPriceSectionLoaded]);
    if (r != -1) {
        RequestModel(r + 25575, 0x1a);
        LoadAllRequestedModels(true);
    }
    ResumeCounter();
}

// 0x4a3410
// the glass's alpha: the entity's RW object (if any) decides, else the pre-render list's byte
unsigned char Func_4a3410(CEntity* e) {
    if (e->m_rwObject)
        return (unsigned char)Func_766a40(e->m_rwObject);
    return FindPreRender_4a31(e)->Alpha; // sic: dereferences null when not found
}

// name: Android Fx_c::ExitEntitySystems
// 0x4a7b60
void CFx::ExitEntitySystems() {
    FxEntitySystem* next;
    for (FxEntitySystem* n = (FxEntitySystem*)m_entityFx.head; n; n = next) {
        next = (FxEntitySystem*)n->next;
        m_entityFx.Remove((CListLink*)n);
        gFxManager.DestroyFxSystem(n->m_System);
        n->~FxEntitySystem();
        operator delete(n);
    }
}

// 0x4a7c00
// sin of an angle in table units (256 steps per turn), truncated like the original fistp
float LookupSine(float x) {
    return gSinTable[(unsigned int)((double)x * 256.0 / 6.2831855f) & 0xff];
}

extern float gSinTable[256]; // 0xc40ef0: sin(i * 2pi / 256)

// 0x4a7c40
// Cosine of an angle in radians via the 256-entry sin table (index offset by a quarter turn).
float LookupCosine(float angle) {
    return gSinTable[(unsigned int)(angle * 256.0 / TWO_PI + 64.0) & 0xff];
}

// 0x8998c0 target: ??__EgSavedClothes@@YAXXZ
CClothes gSavedClothes; // 0xb12040

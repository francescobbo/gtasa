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
CVector* FindPlayerCoors(CVector* out, int player);
extern unsigned char gClockHours;
extern CIdList gAppropriateCars;
CZoneInfo* GetZoneInfo(float* pos, CZone** zone);
void RequestModel(int id, int flags);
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

extern unsigned char gGeneratorsForced;
extern unsigned char gCarGenProcessCounter;
extern CSpecialPlateHandler gSpecialPlateHandler;
extern CCarGenerator gCarGenerators[500];
extern int gNumCarGenerators;
extern unsigned gStaticGuard_cac900;
extern CVector gStaticOffs_cac8f4;
extern float gDoorMaxSpeed_6f5;
extern float gDoorOpenThreshold_6f5;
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
extern float gDamageGroupFactor[7];
extern float gBranchDraft_94a6f0;
extern float g_94a7c4;
extern float gTractionBase_Door;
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

float g_94a640 = 0.0004f; // 0x94a640
CHandlingMgr gHandlingMgr; // 0xcaca10

// index of `word` in a table of `count` fixed-width names (count if absent)
// 0x6f8470
int CHandlingMgr::FindHandlingNameIndex(const char* word, const char* names, int len, int count) {
    char buf[20];
    int i = 0;
    do {
        int n = strlen(names);
        strncpy(buf, names, n);
        if (strncmp(word, buf, n)) {
            names += len;
            i++;
        } else
            return i;
    } while (i < count);
    return count;
}

extern char gVehicleNames[2940]; // 0x94a7d0: 210 handling ids of 0xe chars ("LANDSTAL", ...)
// 0x6f84d0
tHandlingData::tHandlingData() {}


// index of the handling name (210 if not found)
// 0x6f8500
int CHandlingMgr::GetHandlingId(const char* name) {
    int i;
    for (i = 0; i < 210; i++)
        if (!strncmp(name, gVehicleNames + i * 0xe, 0xe))
            break;
    return i;
}

// 0x6f8540
void __stdcall Func_6f8540(tHandlingData* o) {
    o->m_transmissionData.m_EngineAcceleration = o->m_transmissionData.m_EngineAcceleration / gTractionBase_Door;
    o->m_transmissionData.m_MaxVelocity = o->m_transmissionData.m_MaxVelocity / g_94b358_6f3;
    o->m_fBrakeDeceleration = o->m_fBrakeDeceleration / gTractionBase_Door;
    float v = o->m_transmissionData.m_EngineAcceleration;
    if (o->m_transmissionData.m_nDriveType == '4') {
        v = v * (float)4.0;
    } else {
        v = v + v;
    }
    o->m_transmissionData.m_EngineAcceleration = v;
    o->m_fCollisionDamageMultiplier = (o->m_fMass * o->m_fCollisionDamageMultiplier) / (float)2000.0;
}

// derived car handling values
// name: Android cHandlingDataMgr::ConvertDataToGameUnits
// 0x6f85b0
void CHandlingMgr::ConvertDataToGameUnits(tHandlingData* p) {
    tHandlingData* car = p;
    int gears = car->m_nPercentSubmerged & 0xff; // sic: the name of the local is Ghidra's; +0x20 is the percent submerged
    float a = car->m_transmissionData.m_EngineAcceleration * 0.0004f;
    car->m_transmissionData.m_EngineAcceleration = a;
    float b = car->m_transmissionData.m_MaxVelocity * 0.00555556f;
    car->m_transmissionData.m_MaxVelocity = b;
    car->m_fBrakeDeceleration *= 0.0004f;
    car->m_fMassRecpr = 1.0f / car->m_fMass;
    car->m_fBuoyancyConstant = (float)(car->m_fMass * 0.008f * 100.0 / gears);
    car->m_fCollisionDamageMultiplier = (float)(car->m_fCollisionDamageMultiplier * 2000.0 / car->m_fMass);
    float v = b;
    while (v > 0.0f) {
        float next = (float)(v - 0.01);
        float limit = (float)(a * 0.16666666666666663);
        float drag = car->m_fDragMult;
        float r;
        if (0.01f > drag)
            r = (-next * (1.0f / (drag * next * next + 1.0f) - 1.0f));
        else
            r = (float)(next * next * (drag * 0.5 / 1000.0));
        v = next;
        if (!(r > limit))
            break;
    }
    float rev;
    int id = car->m_nVehicleId;
    if (id == 0x26) {
        car->m_transmissionData.m_MaxFlatVelocity = b;
        car->m_transmissionData.m_MaxReverseVelocity = -b;
    } else {
        if (car->m_nHandlingFlags & 0x1000000) {
            float t = (float)(b / 1.2000000476837158);
            car->m_transmissionData.m_MaxFlatVelocity = t;
            rev = (float)(t * -0.25);
        } else if (id >= 0xa2 && id <= 0xae) {
            car->m_transmissionData.m_MaxFlatVelocity = v;
            car->m_transmissionData.m_MaxVelocity = (float)(v * 1.2000000476837158);
            car->m_transmissionData.m_MaxReverseVelocity = -0.05f;
            goto done;
        } else {
            car->m_transmissionData.m_MaxFlatVelocity = v;
            car->m_transmissionData.m_MaxVelocity = (float)(v * 1.2000000476837158);
            rev = (float)(car->m_transmissionData.m_MaxFlatVelocity * -0.30000001192092896);
        }
        car->m_transmissionData.m_MaxReverseVelocity = -0.20000000298023224 < rev ? (float)-0.20000000298023224 : rev;
    }
done:
    car->m_transmissionData.m_EngineAcceleration = (float)(a * (car->m_transmissionData.m_nDriveType == '4' ? 0.25 : 0.5));
    car->m_transmissionData.InitGears();
}

// bike angles, degrees to radians (max lean, full anim lean, wheelie and stoppie angles as sines)
// 0x6f87e0
// inverse of 0x6f8860; only ret 4 + no ecx use is known, so the owner class is a guess (same unit and record)
void CHandlingMgr::Func_6f87e0(tBikeHandlingData* bike) {
    bike->m_fMaxLean = asin(bike->m_fMaxLean) * 180.0 / PI;
    bike->m_fFullAnimLean = 180.0 * bike->m_fFullAnimLean / PI;
    bike->m_fWheelieAng = asin(bike->m_fWheelieAng) * 180.0 / PI;
    bike->m_fStoppieAng = asin(bike->m_fStoppieAng) * 180.0 / PI;
}

// name: Android cHandlingDataMgr::ConvertBikeDataToGameUnits
// 0x6f8860
void CHandlingMgr::ConvertBikeDataToGameUnits(tBikeHandlingData* bike) {
    bike->m_fMaxLean = sinf((float)(bike->m_fMaxLean * PI / 180.0));
    bike->m_fFullAnimLean = (float)(bike->m_fFullAnimLean * PI / 180.0);
    bike->m_fWheelieAng = sinf((float)(bike->m_fWheelieAng * PI / 180.0));
    bike->m_fStoppieAng = sinf((float)(bike->m_fStoppieAng * PI / 180.0));
}

// flying handling entry for a vehicle id (0xba..0xd1), else the first entry
// name: Android cHandlingDataMgr::GetFlyingPointer(unsigned char)
// 0x6f88f0
tFlyingHandlingData* CHandlingMgr::GetFlyingPointer(unsigned char i) {
    if ((unsigned char)(i + 0x46) <= 0x17)
        return &m_aFlyingHandling[i - 186];
    return &m_aFlyingHandling[0];
}

// boat handling entry for a vehicle id (0xaf..0xba), else the first entry
// name: Android cHandlingDataMgr::GetBoatPointer
// 0x6f8920
tBoatHandlingData* CHandlingMgr::GetBoatPointer(int index) {
    unsigned char i = (unsigned char)index;
    if ((unsigned char)(i + 0x51) <= 0xb)
        return &m_aBoatHandling[i - 175];
    return &m_aBoatHandling[0];
}

// 0x6f8990
void CAutomobile::SetAircraftHeading(float angle) {
    CMatrix* m = m_matrix;
    // No locals: the repeated sinf / cosf are merged by the compiler (needed to match).
    m->right.x = sinf(angle);
    m->right.y = -cosf(angle);
    m->right.z = 0.0f;
    m->up.x = cosf(angle);
    m->up.y = sinf(angle);
    m->up.z = 0.0f;
    m->at.x = 0.0f;
    m->at.y = 0.0f;
    m->at.z = 1.0f;
}


// 0x6f89f0
bool Func_6f89f0(short a0) { return a0 == 19; }

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
// 0x89c730 target: ??__EgHandlingMgr@@YAXXZ

// Separate retail leaf entries return incoming ECX without accessing storage.
// The fastcall adapters preserve observed ABI; original class ownership is unestablished.
// 0x6f84e0
void* __fastcall Func_6f84e0(void* self) { return self; }

// 0x6f84f0
void* __fastcall Func_6f84f0(void* self) { return self; }

// 0x6f8a00
void* __fastcall Func_6f8a00(void* self) { return self; }

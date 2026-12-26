#include "Common.h"
#include "ColPoint.h"
#include "Maths.h"
#include <math.h>
#include "AnimManager.h"
#include "DataGlobals.h"
#include "StreamingInfo_407.h"
#include "PathNode.h"
#include "DamageMgr.h"
#include "IdList.h"
#include "Wanted.h"
#include "PedIntelligence.h"
#include "EventGroup.h"
#include "Camera.h"
#include "PathFind.h"
#include "PlayerInfo.h"
#include "PoolBase.h"
#include "Pools.h"
#include "PtrNode.h"
#include "PtrListDouble.h"
#include "Pool.h"
#include "Ped.h"
#include "Vehicle.h"
#include "EventScanner.h"
#include "Entity.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "Plane.h"
#include "Heli.h"
#include "MonsterTruck.h"
#include "QuadBike.h"
#include "Boat.h"
#include "Bike.h"
#include "Bmx.h"
#include "Trailer.h"
#include "Train.h"
#include "Automobile.h"
#include "events/EventClasses.h"
#include "BaseModelInfo.h"
#include "ColModel.h"
#include "VehicleModelInfo.h"
#include "Timer.h"
#include "ZoneInfo.h"
#include "PopCycleGroups.h"
#include "CarPathLink.h"
#include "DataGlobalsC.h"
#include "KeptCars.h"
#include "World.h"
#include "CarCtrl.h"
#include "ColStore.h"
#include "CollisionTests.h"
#include "FindPlayer.h"
#include "Garages.h"
#include "ModelInfoClasses.h"
#include "PedPopulation.h"
#include "Stats.h"
#include "Streaming.h"
#include "VisibilityPlugins.h"
// Ownership inferred from monotone data order; see build/global-ownership/batch02/plan.json.
// Ownership inferred from monotone .bss order between surrounding globals.
char g_9e0c01; // 0x9e0c01
unsigned gLastTimeAmbulanceCreated; // 0x9e0bf0
unsigned gLastTimeFireTruckCreated; // 0x9e0bf4
// names (gLastTimeLawEnforcerCreated, gCountDownToCarsAtStart, gCarsToKeep, gCarDensityMultiplier,
// gAllowEmergencyServicesToBeCreated): CCarCtrl statics / apCarsToKeep (same CCarCtrl::Init/ReInit stores)
int gLastTimeLawEnforcerCreated; // 0x9e0bf8
float gTimeNextMadDriverChaseCreated; // 0x9e0bfc a countdown in seconds
char gCountDownToCarsAtStart; // 0x9e0c00 frames until the initial burst of cars
char gCarIsBeingCreated; // 0x9e0c02
float gGameAccelerationConst_Cheats = 0.0004f; // 0x9141bc
CPathFind gPaths; // 0x9e6a90
CVehicle* gCarsToKeep[2]; // 0x9e0bc4

// Unit from 0x4224e0 (split from Models/AtomicModelInfoFlags.cpp; start: low objmap boundary (private refs 129 left / 6 right)): trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.

// Ownership inferred from .data order between 0x91419c and 0x9141ac.
float gGameAccelerationConst_CarCtrl = 0.0004f; // 0x91419c
// Unreferenced initialized storage between the surrounding globals in the original.
float g_9141a0 = 0.00555556f; // 0x9141a0
float gCarDensityMultiplier = 1.0f; // 0x9141a4
int gMaxNumberOfCarsInUse = 12; // 0x9141a8
int gCarCounts[7]; // 0x9e0bd4
char gAllowEmergencyServicesToBeCreated = 1; // 0x9141ac

int gSeqCount_9e0bb8; // 0x9e0bb8
int gSeqStart_9e0bb4; // 0x9e0bb4
char gSeqBackwards_9e0bb0; // 0x9e0bb0
float g_9142a8[6] = {0.10471976f, 0.05235988f, 0.0f, -0.34906587f, -0.69813174f, -1.0471976f}; // 0x9142a8
// Constants read by 0x424610 and 0x425080 (types as the asm reads them; float unless noted)
float g_9142d0 = 7.0f; // 0x9142d0
float g_9142cc = 0.5f; // 0x9142cc
float g_9142c8 = 30.0f; // 0x9142c8
float g_9142c4 = -1.0f; // 0x9142c4
float g_9142c0 = 0.23f; // 0x9142c0
float __CIatan2();                                                                          // 0x8547ea (x87 result)
unsigned gKeptCarTimes_4255[2]; // 0x9e0bbc (their start times: [0] at 0x9e0bbc, [1] at 0x9e0bc0)
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// 0.0004f * 10.0 (230 copies).
extern int gForcedCarModel;                                // 0xabbe10: a forced car model (-1 none)
bool IsThisCarBeingTargettedByAnyCrane(CVehicle* v);                 // 0x6f5300
// 0x899250 target: ??__EgGameAccelerationConstX10_CarCtrl@@YAXXZ
float gGameAccelerationConstX10_CarCtrl = gGameAccelerationConst_CarCtrl * 10.0; // 0x9e0bac

// 0x4224e0
void Func_4224e0() {
    gCarDensityMultiplier = 1.0f;
    for (int i = 0; i < 7; i++)
        gCarCounts[i] = 0;
    gLastTimeAmbulanceCreated = 0;
    gLastTimeFireTruckCreated = 0;
    int r = rand();
    gAllowEmergencyServicesToBeCreated = 1;
    g_9e0c01 = 0;
    gCountDownToCarsAtStart = 2;
    float t = (float)(r / 32767.0);
    gCarsToKeep[0] = 0;
    gCarsToKeep[1] = 0;
    gTimeNextMadDriverChaseCreated = (float)(t * 600.0 + 600.0);
    for (int i = 0; i < 11; i++)
        gGangCars[i].Clear();
    gAppropriateCars.Clear();
    gInappropriateCars.Clear();
    gSpecialCars.Clear();
}

// same stores and car-group clears
// 0x4225b0
void InitCarCtrl() {
    gCarDensityMultiplier = 1.0f;
    gCarCounts[0] = 0;
    gCarCounts[1] = 0;
    gCarCounts[2] = 0;
    gCarCounts[3] = 0;
    gCarCounts[4] = 0;
    gCarCounts[5] = 0;
    gCarCounts[6] = 0;
    gLastTimeLawEnforcerCreated = 0;
    gAllowEmergencyServicesToBeCreated = 1;
    gCountDownToCarsAtStart = 2;
    gCarsToKeep[0] = 0;
    gCarsToKeep[1] = 0;
    for (int i = 0; i < 11; i++)
        gGangCars[i].Clear();
    gAppropriateCars.Clear();
    gInappropriateCars.Clear();
    gSpecialCars.Clear();
}

// vehicle class ctors by model type (model info +0x3c); thiscall on the new memory
// a new vehicle of the model's vehicle type (+0x3c), or 0 when the pool is full (types 9 and 10 get flag
// 0x10 of +0x614, also through NULL then, sic)
// 0x422640
CVehicle* CreateVehicleForModel(int model, int createdBy) {
    CBike* v;
    switch (((CVehicleModelInfo*)gModelInfos[model])->m_nVehicleType) {
        case 5:
            return new CBoat(model, createdBy);
        case 6:
            return new CTrain(model, createdBy);
        case 9:
            v = new CBike(model, createdBy);
            v->m_bikeFlags |= 0x10;
            return v;
        case 10:
            v = new CBmx(model, createdBy);
            v->m_bikeFlags |= 0x10;
            return v;
        case 1:
            return new CMonsterTruck(model, createdBy);
        case 2:
            return new CQuadBike(model, createdBy);
        case 3:
            return new CHeli(model, createdBy);
        case 4:
            return new CPlane(model, createdBy);
        case 11:
            return new CTrailer(model, createdBy);
        default:
            return new CAutomobile(model, createdBy, true);
    }
}

// a random walk order over n items: start index and direction from rand()
// 0x422900
void InitRandomOrder(int n) {
    gSeqCount_9e0bb8 = n;
    gSeqStart_9e0bb4 = rand() % gSeqCount_9e0bb8;
    gSeqBackwards_9e0bb0 = (unsigned char)rand() >> 4 & 1;
}

// item i of that order
// 0x422930
int GetRandomOrderItem(int i) {
    if (gSeqBackwards_9e0bb0)
        return (i + gSeqStart_9e0bb4) % gSeqCount_9e0bb8;
    return (gSeqCount_9e0bb8 - i + gSeqStart_9e0bb4) % gSeqCount_9e0bb8;
}

// a random vehicle's occupants: the driver, then minPass..maxPass passengers (each extra one with chance
// 1/8; at most the seats +0x488; one when the model of 0x4cfb10 uses the "van" anim block); peds of types 14..23 may hold the object
// 0x422980
void SetUpCarOccupants(CVehicle* vehicle, int pedType, int minPass, int a, int b, int maxPass) {
    CVehicle* veh = vehicle; // typed view; callers pass char*
    veh->SetUpDriver(pedType, a, b);
    if ((unsigned)(pedType - 14) <= 9 && rand() < 0x3fff)
        veh->m_driver->CreateHeldObject(gModelId, 1);
    if (veh->m_nMaxPassengers < maxPass)
        maxPass = veh->m_nMaxPassengers;
    int n = minPass;
    if (minPass < maxPass) {
        double range = 1.0 - 0.0;
        for (int k = maxPass - minPass; k; k--) {
            float r = (float)(rand() / 32767.0);
            r = (float)(r * range + 0.0);
            n += r < 0.125f ? 1 : 0;
        }
        if (n >= maxPass)
            n = maxPass;
    } else
        n = maxPass;
    short model = veh->m_modelIndex;
    if (IsModelOfType(model)) {
        int key = CAnimManager::GetAnimationBlockIndex("van");
        if (gModelInfos[model]->GetAnimFileIndex() == key && n >= 1)
            n = 1;
    }
    for (int i = 0; i < n; i++) {
        CPed* p = veh->SetupPassenger(i, pedType, a, b);
        if (!p)
            continue;
        p->UpdateStatEnteringVehicle();
        if ((unsigned)(pedType - 14) <= 9 && rand() < 0x3fff)
            p->CreateHeldObject(gModelId, 1);
    }
}

// a random model of the car group that is not loaded yet (16 tries), else -1
// 0x422ae0
int ChooseCarModelFromGroup(int group) {
    for (int i = 0; i < 16; i++) {
        int n = gPedGroupCounts[group];
        float r = (rand() & 0xffff) * 3.0517578125e-05;
        int m = gCarGroupModels[group][(int)(n * r)];
        if (gStreamingInfo[m].loadState != 1)
            return m;
    }
    return -1;
}

// the path node of a packed id (low 16 bits: area, high 16: node); the original inlines this (no call)
static CPathNode* Node_4234(unsigned a) {
    return gPaths.m_pPathNodes[a & 0xffff] + (a >> 16);
}
// thiscall on the path node (node in ecx, buffer on the stack); returns a pointer to the node's position
// 0x423730
// draft: the two path-node ids of a vehicle at +0x390/+0x394 (0xffff = none); height-weighted blend of the
// two nodes by their distance from the vehicle's point (+0x14 entity, else +4); 0 when a node is unloaded
float FindGhostRoadHeight(CEntity* e) {
    CEntity* v = e;
    if (((CVehicle*)e)->m_autoPilot.m_currentAddress.m_wAreaId == 0xffff || ((CVehicle*)e)->m_autoPilot.m_startingRouteNode.m_wAreaId == 0xffff)
        return 0.0f;
    unsigned ia = ((CVehicle*)e)->m_autoPilot.m_currentAddress.Raw(); // (a vehicle: Physical.cpp calls it with this, casting to CVehicle next to it)
    unsigned ib = ((CVehicle*)e)->m_autoPilot.m_startingRouteNode.Raw();
    if (gPaths.m_pPathNodes[ia & 0xffff] == 0 || gPaths.m_pPathNodes[ib & 0xffff] == 0)
        return 0.0f;
    float ha = Node_4234(ia)->GetPos().z;
    float hb = Node_4234(ib)->GetPos().z;
    float* p = e->m_matrix ? &e->m_matrix->pos.x : &v->m_placement.x;
    CVector pa = Node_4234(ia)->GetPos();
    float dx = pa.x - p[0], dy = pa.y - p[1];
    float d1 = sqrtf(dx * dx + dy * dy);
    CVector pb = Node_4234(ib)->GetPos();
    dx = pb.x - p[0];
    dy = pb.y - p[1];
    float d2 = sqrtf(dx * dx + dy * dy);
    return (d2 * ha + d1 * hb) / (d1 + d2);
}

// 0x423a40
// draft: the clamped factor of a link's record (14-byte car path link); structure from the asm, the
// operands of the distance are not confirmed
float FindPercDependingOnDistToLink(CBmx* v, unsigned short link) {
    CCarPathLink* r = gPaths.m_pNaviNodes[link >> 10] + (link & 0x3ff);
    float x = (float)(r->x * 0.125), z = (float)(r->y * 0.125); // the header's y (+2) is the draft's z
    float d = sqrtf(x * x + z * z);
    if (d < 5.0f)
        return 0.5f;
    if (d >= 15.0)
        return 1.0f;
    return ((d - 5.0) * 0.5) / 10.0 + 0.5;
}

// 0x423b60
void FindIntersection2Lines(float a0, float a1, float a2, float a3, float a4, float a5, float a6, float a7, float* p8, float* p9) {
    *p8 = a2 * ((a2 * a7 - a3 * a6) != 0.0f ? (a7 * (a4 - a0) - a6 * (a5 - a1)) / (a2 * a7 - a3 * a6) : 0.0f) + a0;
    *p9 = a1 + a3 * ((a2 * a7 - a3 * a6) != 0.0f ? (a7 * (a4 - a0) - a6 * (a5 - a1)) / (a2 * a7 - a3 * a6) : 0.0f);
}

// 0x423bf0
// draft: turns the desired angle towards the lane point of a car path link (x, y offset by the link's
// lane widths in +8/+9 and +0xa/+0xb), keeping the result in one turn of the angle period
void ClipTargetOrientationToLink(CBmx* vehicle, unsigned short link, char dir, float* angle, float x, float y) {
    CPhysical* v = (CPhysical*)vehicle; // the caller (Entity/Vehicle/CarRoadLinks.cpp) still passes char*
    unsigned area = (link >> 10) & 0x3f;
    if (gPaths.m_pPathNodes[area] == 0)
        return;
    CCarPathLink* r = gPaths.m_pNaviNodes[area] + (link & 0x3ff);
    float fx = (float)r->dirX * 0.009999999776482582 * (float)dir;
    float fy = (float)r->dirY * 0.009999999776482582 * (float)dir;
    CMatrixLink* q = v->m_matrix;
    float* p = q ? &q->pos.x : &v->m_placement.x;
    GetATanOfXY(x - p[0], y - p[1]);
    unsigned char b = r->field_b;
    float lo, lc;
    if ((b & 7) == 0) {
        lc = (float)((b >> 3) & 7) * 0.5;
        lo = lc;
    } else if ((b & 0x38) == 0) {
        lc = (float)(b & 7) * 0.5;
        lo = lc;
    } else {
        unsigned char bo, bc;
        if (dir == 0) {
            bo = b >> 3;
            bc = b;
        } else {
            bo = b;
            bc = b >> 3;
        }
        lo = (float)(bc & 7);
        lc = (float)(bo & 7);
        lo = (float)r->field_a / 86.4000015258789 + lo;
    }
    lo -= 0.30000001192092896;
    lc -= 0.30000001192092896;
    float k = 5.400000095367432;
    q = v->m_matrix;
    p = q ? &q->pos.x : &v->m_placement.x;
    float a0 = GetATanOfXY((x + fy * lo * k) - p[0], (y - fx * lo * k) - p[1]);
    q = v->m_matrix;
    p = q ? &q->pos.x : &v->m_placement.x;
    float a1 = GetATanOfXY((x - lc * fy * k) - p[0], (y + k * lc * fx) - p[1]);
    float base = *angle;
    float d0 = a0 - base;
    float d1 = a1 - base;
    float period = 6.2831854820251465;
    while (3.1415927410125732 < d0) d0 -= period;
    while (d0 < -3.1415927410125732) d0 += period;
    while (3.1415927410125732 < d1) d1 -= period;
    while (d1 < -3.1415927410125732) d1 += period;
    if (0.0f <= d0 || 0.0f <= d1) {
        if (0.0f < d0 && 0.0f < d1)
            *angle = (d1 <= d0 ? d1 : d0) + base;
    } else if (d0 <= d1) {
        *angle = d1 + base;
    } else {
        *angle = d0 + base;
    }
    if (*angle < 0.0f) {
        float t = *angle;
        do t += period;
        while (t < 0.0f);
        *angle = t;
    }
    if (period < *angle) {
        float t = *angle;
        do t -= period;
        while (period < t);
        *angle = t;
    }
}

// 0x5b3380 CVector::Normalise on a vector held in three scalar locals
static inline void Norm3(float& x, float& y, float& z) {
    CVector v = CVector(x, y, z);
    v.Normalise();
    x = v.x;
    y = v.y;
    z = v.z;
}

// 0x423fc0
// draft: Ghidra's view of the object (raw offsets, +0x14 = matrix pointer, +0x44..+0x4c = velocity).
// out0 = 0 then reset, out1/out2 = the blend and the value the caller reads back, out3 = flag
void Func_423fc0(CPhysical* p1, unsigned* out0, float* out1, float* out2, char* out3) {
    *out0 = 0;
    *out3 = 0;
    CVector* spd = FindPlayerSpeed(-1);
    float vx = spd->x, vy = spd->y, vz = spd->z;
    CPlaceable* pe = (CPlaceable*)FindPlayerEntity(-1);
    if (pe->m_matrix == 0) {
        pe->AllocateMatrix();
        pe->m_placement.UpdateMatrix(pe->m_matrix);
    }
    float k = (float)0.1f;
    vx = pe->m_matrix->up.x * k + vx;
    vy = vy + pe->m_matrix->up.y * k;
    float ax = p1->m_matrix->right.x;
    float ay = p1->m_matrix->right.y;
    float az = 0.0f;
    Norm3(ax, ay, az);
    float bx = p1->m_matrix->up.x;
    float by = p1->m_matrix->up.y;
    float bz = 0.0f;
    Norm3(bx, by, bz);
    float* pp = &p1->m_matrix->pos.x;
    if (p1->m_matrix == 0)
        pp = &p1->m_placement.x;
    CVector playerPos;
    CVector* cp = FindPlayerCoors(&playerPos, -1);
    float dx = cp->x - pp[0];
    float dy = cp->y - pp[1];
    float dz = cp->z - pp[2];
    float den = az * (float)0.0 + ay * vy + ax * vx;
    if (den == 0.0f)
        den = 0.01f;
    float t = -(ay * dy + ax * dx + az * dz) / den;
    if (t >= 0.0f) {
        pp = &p1->m_matrix->pos.x;
        if (p1->m_matrix == 0)
            pp = &p1->m_placement.x;
        cp = FindPlayerCoors(&playerPos, -1);
        float fv = by * p1->m_vecMoveSpeed.y + bx * p1->m_vecMoveSpeed.x + bz * p1->m_vecMoveSpeed.z;
        t = ((cp->y - pp[1]) * by + (cp->x - pp[0]) * bx + (cp->z - pp[2]) * bz + t * (bz * (float)0.0 + bx * vx + by * vy)) - fv * t;
        if (t <= 0.0f) {
            if (fv <= 0.0f) {
                if (t * (float)0.1f < 0.949999988079071) {
                    *out1 = 0.949999988079071;
                    *out2 = 0.0f;
                    return;
                }
                *out1 = t * (float)0.1f;
                *out2 = 0.0f;
            } else {
                *out1 = 0.0f;
                t = -t * (float)0.1f;
                if (t > 1.0f)
                    t = 1.0f;
                *out2 = t;
                if (0.949999988079071 < t)
                    *out3 = 1;
            }
            return;
        }
        if (t * (float)0.1f <= 1.0f) {
            *out1 = t * (float)0.1f;
            *out2 = 0.0f;
            return;
        }
        *out1 = 1.0f;
        *out2 = 0.0f;
        return;
    }
    *out1 = 0.0f;
    *out2 = 0.0f;
}

// 0x4242d0
// draft: Ghidra's param_1 is the object (ecx-less cdecl here, p0 = +0x14 matrix, +0x44..+0x4c velocity).
// Probes a ray from the object's point to the player's coords; writes the hit distance and returns 1 on a hit.
// The x87 arguments of the trig calls are not modelled yet.
int Func_4242d0(CPhysical* p0, float p1, float p2, float* out) {
    CMatrixLink* m = p0->m_matrix;
    float* pp = m ? &m->pos.x : &p0->m_placement.x;
    float fk = (float)50.0;
    float px = pp[0] + p0->m_vecMoveSpeed.x * fk;
    float py = pp[1] + p0->m_vecMoveSpeed.y * fk;
    float pz = pp[2] + p0->m_vecMoveSpeed.z * fk;
    float from[3] = {px, py, pz};
    CVector dir = CVector(cos(p2), sin(p2), 0.0f);
    dir.Normalise();
    float sb = sin(p1);
    float len = (float)0.0 * sb;
    float cb = cos(p1);
    float v[3] = {cb * dir.x + len, cb * dir.y + len, cb * dir.z + sb};
    float scale = (float)200.0;
    float to[3] = {v[0] * scale + from[0], v[1] * scale + from[1], v[2] * scale + from[2]};
    CColPoint buf;
    CEntity* hit;
    char ok = ProcessLineOfSight((CVector*)from, (CVector*)to, &buf, &hit, 1, 0, 0, 0, 0, 0, 0, 1);
    if (ok != '\0') {
        *out = buf.point.z;
        return 1;
    }
    return 0;
}

// 0x424450
// draft: sweeps six probes (g_9142a8 offsets) from the object's point and returns the largest clearance
// as the x87 result (float here; the st0 return is not modelled yet)
float Func_424450(CPhysical* p1, float ang) {
    float best = 0.0f;
    int i = 0;
    float ox = cos(ang);
    float oy = sin(ang);
    do {
        float fk = (float)50.0;
        float probe = g_9142a8[i];
        float dx = p1->m_vecMoveSpeed.x * fk;
        float dy = p1->m_vecMoveSpeed.y * fk;
        float dz = p1->m_vecMoveSpeed.z * fk;
        CMatrixLink* m = p1->m_matrix;
        float* pp = m ? &m->pos.x : &p1->m_placement.x;
        float from[3] = {pp[0] + dx, pp[1] + dy, pp[2] + dz};
        CVector dir = CVector(ox, oy, 0.0f);
        dir.Normalise();
        float c = sin(probe);
        float s = (float)0.0 * c;
        float cs = cos(probe);
        float sc = (float)200.0;
        float to[3] = {(cs * dir.x + s) * sc + from[0], (cs * dir.y + s) * sc + from[1], (cs * dir.z + c) * sc + from[2]};
        CColPoint buf;
        CEntity* hit;
        char ok = ProcessLineOfSight((CVector*)from, (CVector*)to, &buf, &hit, 1, 0, 0, 0, 0, 0, 0, 1);
        if (ok != '\0') {
            if (i == 0)
                return 100000.0f;
            float r = buf.point.z;
            if (best <= r)
                best = r;
        }
        i++;
    } while (i < 6);
    return best;
}

// 0x424610
// draft: transcribed from Ghidra's pseudo-C with its goto labels kept; x87 values are floats here.
// 1 s terrain check, temp action +-2.0 rad, 15 degree probes
void FlyAIPlaneInCertainDirection(CVehicle* obj) {
    CPlane* v = (CPlane*)obj;
    float fVar1, fVar2, fVar3, fVar4, fVar5, fVar7, fVar9, fVar10, fVar15, local8, local10, local_c, p1;
    bool bVar8;
    int iVar14;
    int uVar13; // signed: the original halves it with cdq/sub/sar (0x424779)
    unsigned short f20 = v->m_randomSeed;
    if ((f20 + gTimeMs) % 1000 < (gPrevTimeInMs + f20) % 1000) {
        fVar15 = GetATanOfXY(v->m_matrix->up.x, v->m_matrix->up.y);
        char cVar6 = v->m_autoPilot.m_nTempAction;
        fVar1 = fVar15;
        local8 = fVar1;
        if (cVar6 != 0x10) {
            if (cVar6 == 0x11) local8 = fVar1 - 2.0;
            else {
                local8 = v->field_9b4;
                if (cVar6 == 0x12) local8 = 2.0 + fVar1;
            }
        }
        v->field_9ac = 500.0f;
        fVar7 = 3.1415927410125732;
        v->field_9b8 = v->field_9b4 + fVar7;
        fVar1 = fVar1 - local8;
        if (fVar7 < fVar1) {
            do { fVar1 = fVar1 - 6.2831854820251465; } while (fVar7 < fVar1);
        }
        for (; fVar1 < -3.1415927410125732; fVar1 = fVar1 + 6.2831854820251465) {}
        p1 = fVar1;
        if (fVar1 < 0.0f) p1 = -fVar1;
        if (0.5235988f <= p1) p1 = fVar1 * 1.5;
        else p1 = 0.0f;
        iVar14 = 0;
        do {
            uVar13 = 1;
            do {
                if ((uVar13 & 1) == 0) fVar1 = (float)(uVar13 / 2) * -0.2617993950843811;
                else fVar1 = (float)(uVar13 / 2) * 0.2617993950843811;
                bool inside = true; // the probe lies between the two bounds
                if (0.0f <= fVar1 || fVar1 <= p1) inside = (fVar1 > 0.0f && p1 > fVar1);
                bool take = (iVar14 == 0) ? inside : (iVar14 == 1 && !inside);
                if (take) {
                    float clear = Func_424450(v, fVar1);
                    if (clear < 150.0f) {
                        v->field_9b8 = fVar1 * 1.100000023841858 + v->field_9b4;
                        float t = clear + v->m_minAltitude;
                        if (t <= v->m_maxAltitude) t = v->m_maxAltitude;
                        v->field_9ac = t;
                        break;
                    }
                }
                uVar13 = uVar13 + 1;
            } while ((int)uVar13 < 0x14);
            iVar14 = iVar14 + 1;
        } while (iVar14 < 2);
    }
    fVar1 = 32.0f;
    if ((v->m_vehicleLowerFlagBytes[0] & 0x80) != 0) fVar1 = g_9142d0;
    fVar15 = GetATanOfXY(v->m_matrix->up.x, v->m_matrix->up.y);
    CMatrixLink* m = v->m_matrix;
    fVar7 = (m->up.x * v->m_vecMoveSpeed.x + m->up.y * v->m_vecMoveSpeed.y) * 60.0;
    if (v->m_fWheelsSuspensionCompression[0] < 1.0f || v->m_fWheelsSuspensionCompression[1] < 1.0f ||
        v->m_fWheelsSuspensionCompression[2] < 1.0f || v->m_fWheelsSuspensionCompression[3] < 1.0f) {
        v->m_nStartedFlyingTime = gTimeMs;
    }
    if ((gTimeMs - v->m_nStartedFlyingTime) < 0xfa1) {
        bVar8 = true;
        fVar2 = 0.4f;
        if (fVar7 < fVar1) fVar2 = 0.0f;
    } else {
        bVar8 = false;
        if (v->m_LandingGearAngle != 1.0f) v->SetGearUp();
        fVar2 = v->m_vecMoveSpeed.z;
        CVector* pp = m ? &m->pos : v->m_placement.GetPos();
        fVar9 = 100.0;
        fVar3 = pp->z;
        fVar4 = asin(v->m_matrix->up.z); // 0x8545b0 (_CIasin, name from use as pitch)
        fVar5 = v->field_9bc;
        fVar10 = 100.0 / gTimeStep;
        v->field_9bc = fVar4;
        p1 = (v->field_9ac - (fVar3 + fVar2 * fVar9)) / 30.0;
        if (0.4000000059604645 <= p1) p1 = 0.4f;
        if (p1 <= -0.4000000059604645) p1 = -0.4f;
        if (fVar7 < fVar1 && 0.25f <= p1) p1 = 0.25f;
        fVar2 = (p1 - (fVar10 * (fVar4 - fVar5) + fVar4)) * g_9142cc;
    }
    v->field_98c = fVar2;
    fVar4 = -1.0f;
    fVar9 = -3.1415927410125732;
    fVar3 = 6.2831854820251465;
    for (fVar2 = v->field_9b8 - fVar15; fVar2 < fVar9; fVar2 = fVar2 + fVar3) {}
    fVar5 = 3.1415927410125732;
    for (; fVar5 < fVar2; fVar2 = fVar2 - fVar3) {}
    if (bVar8) {
        p1 = -((v->m_planeCreationHeading - fVar15) * 10.0);
        if (1.0 < p1) p1 = 1.0f;
        if (p1 < (float)-1.0) p1 = -1.0f;
        v->m_fLeftRightSkid = p1;
        v->field_990 = 0.0f;
        goto LAB_00424e1a;
    }
    fVar4 = -fVar2 * 1.5;
    if (0.8999999761581421 < -fVar2 * 1.5) fVar4 = 0.9f;
    if (fVar4 < -0.8999999761581421) fVar4 = -0.9f;
    if ((v->m_vehicleLowerFlagBytes[0] & 0x80) == 0) {
    LAB_00424ba2:
        p1 = fVar4;
        if (fVar4 < 0.0f) p1 = -fVar4;
    } else {
        if (0.699999988079071 < fVar4) fVar4 = 0.7f;
        if (-0.699999988079071 <= fVar4) goto LAB_00424ba2;
        p1 = -(-0.7f);
        fVar4 = -0.7f;
    }
    if ((float)0.1f <= p1) {
        v->m_fLeftRightSkid = fVar4;
        p1 = -fVar4;
    } else {
        v->m_fLeftRightSkid = fVar4 * 4.0;
        p1 = 0.0f;
    }
    if (fVar7 < fVar1 * 1.2000000476837158) {
        local_c = 1.0f - (fVar1 * 1.2000000476837158 - fVar7) / (fVar1 * 0.5);
        if (local_c < (float)0.0) local_c = 0.0f;
        p1 = local_c * p1;
    }
    if (v->m_matrix == 0) {
        local10 = 0.0f;
    } else {
        // the roll angle: atan2(right.z, +-sqrt(right.x^2 + right.y^2)), the sign of at.z
        float rollLen = sqrt(v->m_matrix->right.x * v->m_matrix->right.x + v->m_matrix->right.y * v->m_matrix->right.y);
        if (v->m_matrix->at.z < 0.0f)
            rollLen = (float)(rollLen * -1.0);
        local10 = (float)atan2((double)v->m_matrix->right.z, (double)rollLen);
        fVar9 = -3.1415927410125732;
        fVar3 = 6.2831854820251465;
        fVar5 = 3.1415927410125732;
    }
    fVar1 = gTimeStep;
    if (gTimeStep < 1.0) fVar1 = 1.0f;
    for (p1 = p1 - (local10 + (local10 - v->field_99c) * (g_9142c8 / fVar1));
         fVar5 < p1; p1 = p1 - fVar3) {}
    for (; p1 < fVar9; p1 = p1 + fVar3) {}
    v->field_99c = local10;
    p1 = g_9142c4 * p1;
    v->field_990 = p1;
    if (1.0f <= p1) p1 = 1.0f;
    v->field_990 = p1;
    fVar4 = -1.0f;
    if (p1 <= -1.0f) p1 = -1.0f;
    v->field_990 = p1;
    fVar1 = v->field_98c;
    local10 = g_9142c0 * local10;
    if (local10 < 0.0f) local10 = -local10;
    local10 = local10 + v->field_98c;
    v->field_98c = local10;
    if (fVar1 < 0.0f) fVar1 = fVar1 * 0.5;
    if (fVar1 <= local10) v->field_98c = fVar1;
    else v->field_98c = local10;
LAB_00424e1a:
    if (1.0f <= v->field_98c) p1 = 1.0f;
    else p1 = v->field_98c;
    v->field_98c = p1;
    if (fVar4 < p1) fVar4 = p1;
    v->field_98c = fVar4;
    v->m_fAccelerationBreakStatus = v->field_998;
    if (v->m_autoPilot.m_nTempAction == 0x0f) {
        v->field_98c = 1.0f;
        if (fVar7 < 20.0f) {
            v->m_autoPilot.m_nTempAction = 0;
        }
    }
}

// 0x425020
void Func_425020(CHeli* p0) {
    p0->field_990 = -0.3f;
    p0->field_98c = !(p0->m_randomSeed & 1) ? -p0->field_a14 : p0->field_a14;
    if ((p0->m_randomSeed & 1)) {
        p0->field_994 = 1.0f;
    } else {
        p0->field_994 = -1.0f;
    }
    p0->m_fAccelerationBreakStatus = -0.5f;
}

// 0x425080
// draft: transcribed from Ghidra's pseudo-C; the probe result is read from buf+8 as in the asm.
// A heli's function (its caller 0x42c2f0 passes a CHeli*; the fields at +0x98c..+0x9b0 are CHeli's). The asm takes
// veh, a float, a CVector by value (ret 0 after 0x18 bytes pushed by the caller: cdecl) and an int; the draft
// below read only x and y of the vector and ignores the int.
void FlyAIHeliToTarget_FixedOrientation(CHeli* vehicle, float a2, CVector target, int a5) {
    (void)a5;
    CHeli* v = vehicle;
    float fVar2, fVar3, fVar4, fVar6, fVar7, fVar8, fVar9, fVar15, fVar5, p1, p2;
    float local_93f584, local_10, local_c, local_8, local_24, local_2c, local_28;
    CVector local_20, local_38;
    CColPoint buf;
    CEntity* hit;
    char cVar10;
    char* pfVar1;
    CVector* pfVar11;
    CVector* pfVar14;
    unsigned short f20 = v->m_randomSeed;
    if ((f20 + gTimeMs) % 500 < (gPrevTimeInMs + f20) % 500) {
        v->field_9ac = v->m_fMaxAltitude;
        float k = (float)50.0;
        CMatrixLink* m = v->m_matrix;
        pfVar11 = m ? &m->pos : v->m_placement.GetPos();
        p1 = pfVar11->y + v->m_vecMoveSpeed.y * k;
        local_20.z = pfVar11->z + k * v->m_vecMoveSpeed.z;
        local_20.x = pfVar11->x + v->m_vecMoveSpeed.x * k;
        local_20.y = p1;
        local_8 = local_20.z;
        float cosv = cos(a2);
        float sinv = sin(a2);
        local_93f584 = cosv;
        local_10 = sinv;
        local_c = -1.0f;
        Norm3(local_93f584, local_10, local_c);
        local_24 = 60.0;
        local_2c = local_93f584 * local_24;
        local_28 = local_10 * local_24;
        local_24 = local_24 * local_c;
        local_38.x = local_2c + local_20.x;
        local_38.y = local_28 + local_20.y;
        local_38.z = local_24 + local_20.z;
        cVar10 = ProcessLineOfSight(&local_20, &local_38, &buf, &hit, 1, 0, 0, 0, 0, 0, 0, 1);
        if (cVar10 != '\0') {
            float r = buf.point.z + v->m_fMinAltitude;
            if (r < v->field_9ac) r = v->field_9ac;
            v->field_9ac = r;
        }
    }
    fVar15 = GetATanOfXY(v->m_matrix->up.x, v->m_matrix->up.y);
    local_8 = fVar15;
    CMatrixLink* m = v->m_matrix;
    pfVar14 = m ? &m->pos : v->m_placement.GetPos();
    p1 = v->field_9ac - (v->m_vecMoveSpeed.z * 100.0 + pfVar14->z);
    v->m_fAccelerationBreakStatus = 0.0f;
    double dVar5 = 5.0;
    if (0.0f < p1) dVar5 = 10.0;
    v->m_fAccelerationBreakStatus = p1 / (float)dVar5 + (float)0.0;
    fVar3 = ((float)(rand() & 0xf) - 7.0) * 0.0020000000949949026 + v->m_fAccelerationBreakStatus;
    v->m_fAccelerationBreakStatus = fVar3;
    p1 = fVar3;
    if (1.0f <= fVar3) p1 = 1.0f;
    if (-0.30000001192092896 <= p1) {
        p1 = fVar3;
        if (1.0f <= fVar3) p1 = 1.0f;
    } else {
        p1 = -0.3f;
    }
    v->m_fAccelerationBreakStatus = p1;
    for (local_8 = a2 - local_8; 3.1415927410125732 < local_8; local_8 = local_8 - 6.2831854820251465) {}
    for (; local_8 < -3.1415927410125732; local_8 = local_8 + 6.2831854820251465) {}
    fVar3 = -0.5;
    local_8 = local_8 * fVar3;
    v->field_98c = local_8;
    p2 = local_8;
    if (1.0f <= local_8) p2 = 1.0f;
    fVar6 = -1.0f;
    if (-1.0 <= p2 && (fVar6 = 1.0f, local_8 < 1.0f)) fVar6 = local_8;
    CMatrixLink* pm = v->m_matrix;
    CVector* pn = pm ? &pm->pos : v->m_placement.GetPos();
    v->field_98c = fVar6;
    fVar6 = 5.0f;
    fVar2 = pm->right.z * v->m_vecMoveSpeed.z + v->m_vecMoveSpeed.x * pm->right.x + pm->right.y * v->m_vecMoveSpeed.y;
    fVar4 = pm->up.z * v->m_vecMoveSpeed.z + v->m_vecMoveSpeed.x * pm->up.x + pm->up.y * v->m_vecMoveSpeed.y;
    fVar8 = fVar2 * 80.0 + (target.y - pn->y) * pm->right.y + (target.x - pn->x) * pm->right.x + pm->right.z * 0.0f;
    fVar7 = pm->up.y * (target.y - pn->y) + pm->up.x * (target.x - pn->x) + pm->up.z * 0.0f + fVar4 * 80.0;
    p2 = fVar8;
    if (fVar8 < 0.0f) p2 = -fVar8;
    if (5.0f <= p2) fVar2 = fVar8 * -0.02;
    v->field_994 = fVar2;
    if (0.75f <= v->field_994) p2 = 0.75f;
    else p2 = v->field_994;
    fVar2 = -0.75f;
    if (-0.75 <= p2 && (fVar2 = 0.75f, v->field_994 < 0.75f)) fVar2 = v->field_994;
    v->field_994 = fVar2;
    p2 = fVar7;
    if (fVar7 < 0.0f) p2 = -fVar7;
    if (fVar6 <= p2) fVar4 = fVar7 * -0.015;
    v->field_990 = fVar4;
    if (0.5f <= v->field_990) p2 = 0.5f;
    else p2 = v->field_990;
    if (p2 < fVar3) {
        v->field_990 = -0.5f;
        return;
    }
    fVar3 = 0.5f;
    if (v->field_990 < 0.5f) fVar3 = v->field_990;
    v->field_990 = fVar3;
}

// 0x425750
bool Func_425750(CVehicle* p0, int* p1) {
    if ((p0->m_vehicleFlagBytes[0] & 1)) {
        *p1 = 2;
        return true;
    }
    if ((p0->m_vehicleFlagBytes[0] & 8)) {
        *p1 = 3;
        return true;
    }
    *p1 = 1;
    return true;
}

// 0x425900
bool IsModel454Or484(int model) {
    switch (model) {
        case 454:
        case 484:
            return true;
        default:
            return false;
    }
}

// 0x95ea0c, 0x95def4, 0x95eef8, 0x95df08, 0x95ea70, 0x95ea84, 0x95df1c: load states of the models below
// the police car model for the wanted level: 0x1ab (1 in 3) at 4 stars, 0x1ea at 5, 0x1b0 / 0x1b1 at 6
// when loaded, else a normal cop car
// 0x422b70
int ChoosePoliceCarModel(int noFifth) {
    if ((char)FindPlayerWanted(-1)->AreSwatRequired() && gStreamingInfo[427].loadState == 1 && gStreamingInfo[285].loadState == 1) {
        float r = (rand() & 0xffff) * 3.0517578125e-05;
        if ((int)(r * 3.0) == 2)
            return 0x1ab;
        return GetLoadedCopCar(noFifth);
    }
    if ((char)FindPlayerWanted(-1)->AreFbiRequired() && gStreamingInfo[490].loadState == 1 && gStreamingInfo[286].loadState == 1)
        return 0x1ea;
    if ((char)FindPlayerWanted(-1)->AreArmyRequired() && gStreamingInfo[432].loadState == 1 && gStreamingInfo[433].loadState == 1 && gStreamingInfo[287].loadState == 1)
        return (rand() < 0x3fff) + 432;
    return GetLoadedCopCar(noFifth);
}

// 0x422c70
void Func_422c70(int a0) { PickGangCar(a0); }

// the turn at node b on the way a -> b -> c: 0 (unknown), 1 straight (dot above 0.4), else 2 / 4 by the
// side (cross product), sharp set below -0.3
// 0x423410
char FindPathDirection(unsigned a, unsigned b, unsigned c, bool* sharp) {
    *sharp = false;
    if ((unsigned short)a == 0xffff || (unsigned short)b == 0xffff)
        return 0;
    if ((unsigned short)c == 0xffff || !gPaths.m_pPathNodes[(unsigned short)a] || !gPaths.m_pPathNodes[(unsigned short)b] || !gPaths.m_pPathNodes[(unsigned short)c])
        return 0;
    // Node_4234 written out: the original inlines it here (no call)
    CPathNode* nb = gPaths.m_pPathNodes[(unsigned short)b] + (b >> 16);
    CPathNode* na = gPaths.m_pPathNodes[(unsigned short)a] + (a >> 16);
    double t = nb->GetPos().x;
    float d1x = (float)(t - na->GetPos().x);
    t = nb->GetPos().y;
    float d1y = (float)(t - na->GetPos().y);
    CPathNode* nc = gPaths.m_pPathNodes[(unsigned short)c] + (c >> 16);
    t = nc->GetPos().x;
    float d2x = (float)(t - nb->GetPos().x);
    t = nc->GetPos().y;
    float d2y = (float)(t - nb->GetPos().y);
    float l = sqrt(d1x * d1x + d1y * d1y);
    if (l == 0.0f)
        return 0;
    d1x /= l;
    d1y /= l;
    l = sqrt(d2x * d2x + d2y * d2y);
    if (l == 0.0f)
        return 0;
    d2x /= l;
    d2y /= l;
    float cross = d1x * d2y - d1y * d2x;
    float dot = d2y * d1y + d1x * d2x;
    if (dot > 0.4000000059604645)
        return 1;
    if (dot < -0.3f)
        *sharp = true;
    return cross > 0.0f ? 4 : 2;
}

// 0x423650
void UpdateVehicleRoadCollision_423650(CVehicle* vehicle) {
    CVehicle* v = vehicle;
    if (!(vehicle->m_physicalFlags & 0x4000) || v->m_nCreatedBy != 2)
        return;
    int subtype = vehicle->m_nVehicleSubType;
    if (subtype == 3 || subtype == 4 || subtype == 5)
        return;
    unsigned status = vehicle->m_typeStatus >> 3;
    if (status != 3 && status != 12)
        return;
    // The original inlines CPlaceable::GetPosition (0x404b30) here: no call.
    CVector* position = vehicle->m_matrix ? &vehicle->m_matrix->pos : (CVector*)&vehicle->m_placement;
    if (status == 3) {
        if (!HasCollisionLoaded(&position->x, 0)) {
            vehicle->m_typeStatus = (vehicle->m_typeStatus & 7) | 0x60;
            if (subtype == 0) {
                CDamageManager* damage = &((CAutomobile*)v)->m_damageManager;
                for (int i = 0; i < 4; ++i)
                    damage->SetWheelStatus(i, 0);
            }
        }
    } else if (HasCollisionLoaded(&position->x, 0)) {
        vehicle->m_typeStatus = (vehicle->m_typeStatus & 7) | 0x18;
        CVehicle* road = vehicle;
        int type = vehicle->m_nVehicleType;
        if (type == 0)
            ((CAutomobile*)road)->AutomobileSetup();
        else if (type == 9)
            ((CBike*)road)->PlaceOnRoadProperly();
    }
}

static bool IntersectsSteeringSweep_422(const CVector& originX, const CVector& axisX,
                                        const CVector& originY, const CVector& axisY,
                                        const CVector* points) {
    for (int axis = 0; axis < 2; ++axis) {
        const CVector& origin = axis == 0 ? originX : originY;
        const CVector& direction = axis == 0 ? axisX : axisY;
        for (int i = 0; i < 4; ++i) {
            const CVector& a = points[i];
            const CVector& b = points[(i + 1) & 3];
            if (TestSegments2D(origin.x, origin.y, direction.x, direction.y,
                               a.x, a.y, b.x - a.x, b.y - a.y))
                return true;
        }
    }
    return false;
}

// 0x422c80
// same 13 arguments; sweeps the other car 100 frames, swaps when bSwapRound
bool TestForThisAngle(float heading, const CVector* originX, const CVector* axisX,
                                        const CVector* originY, const CVector* axisY, const CVector* obstacleOriginX, const CVector* obstacleAxisX,
                                        const CVector* obstacleOriginY, const CVector* obstacleAxisY, float vx, float vy, float speed,
                                        bool obstacleWider) {
    float projectedX = cosf(heading) * speed;
    float projectedY = sinf(heading) * speed;
    float deltaX = (float)((vx - projectedX) * 100.0);
    float deltaY = (float)((vy - projectedY) * 100.0);
    if (obstacleWider) {
        deltaX = -deltaX;
        deltaY = -deltaY;
        const CVector* savedOriginX = originX;
        const CVector* savedAxisX = axisX;
        const CVector* savedOriginY = originY;
        const CVector* savedAxisY = axisY;
        originX = obstacleOriginX;
        axisX = obstacleAxisX;
        originY = obstacleOriginY;
        axisY = obstacleAxisY;
        obstacleOriginX = savedOriginX;
        obstacleAxisX = savedAxisX;
        obstacleOriginY = savedOriginY;
        obstacleAxisY = savedAxisY;
    }
    CVector sweep[4];
    sweep[0] = *obstacleOriginX;
    sweep[1].x = obstacleOriginX->x + obstacleAxisX->x;
    sweep[1].y = obstacleOriginX->y + obstacleAxisX->y;
    sweep[2].x = sweep[0].x + deltaX;
    sweep[2].y = sweep[0].y + deltaY;
    sweep[3].x = sweep[1].x + deltaX;
    sweep[3].y = sweep[1].y + deltaY;
    if (IntersectsSteeringSweep_422(*originX, *axisX, *originY, *axisY, sweep))
        return true;
    sweep[0] = *obstacleOriginY;
    sweep[1].x = obstacleOriginY->x + obstacleAxisY->x;
    sweep[1].y = obstacleOriginY->y + obstacleAxisY->y;
    sweep[2].x = sweep[0].x + deltaX;
    sweep[2].y = sweep[0].y + deltaY;
    sweep[3].x = sweep[1].x + deltaX;
    sweep[3].y = sweep[1].y + deltaY;
    return IntersectsSteeringSweep_422(*originX, *axisX, *originY, *axisY, sweep);
}

// 0x4238e0
float FindSpeedMultiplier(float angle, float start, float end, float minimum) {
    while (angle < -PI)
        angle = (angle + TWO_PI);
    while (angle > PI)
        angle = (angle - TWO_PI);
    if (angle < 0.0f)
        angle = -angle;
    angle = (float)(angle - start < 0.0 ? 0.0 : angle - start);
    angle = (float)(1.0 - (angle / (end - start)) * (1.0 - minimum));
    if (minimum > angle)
        angle = minimum;
    return angle;
}

// the vehicle's route nodes (+0x3a4 / +0x3a6: area in the top 6 bits; +0x390 / +0x394: areas) are all
// in loaded areas; else flag 1 of +0x3dc is set and 1 returned
// 0x4239c0
bool CheckRouteNodesLoaded(CVehicle* vehicle) {
    CVehicle* v = vehicle; // typed view; the caller passes char*
    unsigned short a = v->m_autoPilot.m_nCurrentPathNodeInfo, b = v->m_autoPilot.m_nNextPathNodeInfo;
    if (a != 0xffff && gPaths.m_pPathNodes[a >> 10] && b != 0xffff && gPaths.m_pPathNodes[b >> 10] && (short)v->m_autoPilot.m_currentAddress.m_wAreaId != -1 && gPaths.m_pPathNodes[v->m_autoPilot.m_currentAddress.m_wAreaId] && (short)v->m_autoPilot.m_startingRouteNode.m_wAreaId != -1 && gPaths.m_pPathNodes[v->m_autoPilot.m_startingRouteNode.m_wAreaId])
        return 0;
    v->m_autoPilot.m_nMovementFlags |= 1;
    return 1;
}

// 0x424f00
void Func_424f00(CVehicle* a0) { FlyAIPlaneInCertainDirection((CVehicle*)((intptr_t)a0)); }

// 0x424fb0
void Func_424fb0(CPlane* p0) {
    p0->field_98c = -0.3f;
    if ((p0->m_randomSeed & 1)) {
        p0->m_fLeftRightSkid = 1.0f;
    } else {
        p0->m_fLeftRightSkid = -1.0f;
    }
    if ((p0->m_randomSeed & 1)) {
        p0->field_990 = 1.0f;
        p0->m_fAccelerationBreakStatus = -0.0f;
    } else {
        p0->field_990 = -1.0f;
        p0->m_fAccelerationBreakStatus = -0.0f;
    }
}

// 0x4255a0
void Func_4255a0(CVehicle* veh) {
    for (short i = 0; i < 2; ++i) {
        if ((intptr_t)veh == (intptr_t)gCarsToKeep[i]) {
            gKeptCarTimes_4255[i] = gTimeMs;
            return;
        }
    }
    for (short i = 0; i < 2; ++i) {
        if (!gCarsToKeep[i]) {
            gCarsToKeep[i] = veh;
            gKeptCarTimes_4255[i] = gTimeMs;
            return;
        }
    }
    unsigned oldest = ~0u;
    short slot = 0;
    for (short i = 0; i < 2; ++i) {
        if (gCarsToKeep[i] && gKeptCarTimes_4255[i] < oldest) {
            slot = i;
            oldest = gKeptCarTimes_4255[i];
        }
    }
    gCarsToKeep[slot] = veh;
    gKeptCarTimes_4255[slot] = gTimeMs;
}

// the vehicle is one of the two kept cars (0x9e0bc4)
// 0x425660
char IsKeptCar(CVehicle* v) {
    for (short i = 0; i < 2; i++)
        if ((intptr_t)gCarsToKeep[i] == (intptr_t)v)
            return 1;
    return 0;
}

// it is not any more
// 0x425690
void RemoveKeptCar(CEntity* v) {
    CVehicle** p = gCarsToKeep;
    for (int n = 2; n; n--, p++)
        if ((intptr_t)*p == (intptr_t)v)
            *p = 0;
}

// 0x4256c0
void Func_4256c0() {
    gCarsToKeep[0] = 0;
    gCarsToKeep[1] = 0;
}

// every 64 frames, with the player below 950 m, the two flags expire 3 minutes after they were set
// 0x4256d0
void Update_4256d0() {
    if ((CTimer::m_FrameCounter & 0x3f) != 0x13)
        return;
    CVector t;
    if (!(FindPlayerCoors(&t, -1)->z < 950.0))
        return;
    if (gCarsToKeep[0] && gTimeMs > gKeptCarTimes_4255[0] + 180000)
        gCarsToKeep[0] = 0;
    if (gCarsToKeep[1] && gTimeMs > gKeptCarTimes_4255[1] + 180000)
        gCarsToKeep[1] = 0;
}

// 0x425790
CVehicle* SlowVehicleAtPathNode(CVehicle* p0) {
    p0->m_typeStatus = p0->m_typeStatus & 7 | 24;
    p0->m_autoPilot.m_nTempAction = 0;
    p0->m_autoPilot.m_nTimeToStartMission = gTimeMs + 2000;
    p0->m_autoPilot.m_nTimeSwitchedToRealPhysics = gTimeMs;
    p0->m_restFrames = 0;
    return p0;
}

// the counters are gCarCounts[0..4] (0x9e0bd4, +4 each)
// counts per vehicle status (m_nCreatedBy: 1..4; m_vehicleFlagBytes[0] bit 0 a sub-count of status 1), added or (remove) taken
// off with a floor of 0
// 0x4257d0
void UpdateCarCount(CVehicle* v, char remove) {
    int t = v->m_nCreatedBy - 1;
    if (!remove) {
        switch (t) {
            case 0:
                if (v->m_vehicleFlagBytes[0] & 1)
                    gCarCounts[1]++;
                gCarCounts[0]++;
                return;
            case 1:
                if (v->m_vehicleFlagBytes[0] & 1) {
                    v->m_vehicleFlagBytes[0] &= 0xfe;
                    gCarCounts[1]--;
                }
                gCarCounts[2]++;
                return;
            case 2:
                gCarCounts[3]++;
                return;
            case 3:
                gCarCounts[4]++;
                return;
        }
        return;
    }
    switch (t) {
        case 0:
            if ((v->m_vehicleFlagBytes[0] & 1) && --gCarCounts[1] < 0)
                gCarCounts[1] = 0;
            if (--gCarCounts[0] < 0)
                gCarCounts[0] = 0;
            break;
        case 1:
            if (--gCarCounts[2] < 0)
                gCarCounts[2] = 0;
            break;
        case 2:
            if (--gCarCounts[3] < 0)
                gCarCounts[3] = 0;
            break;
        case 3:
            if (--gCarCounts[4] < 0)
                gCarCounts[4] = 0;
            break;
    }
}

// 0x4258f0
bool MapCouldMoveInThisArea(float x, float y) { return false; } // the callers push two floats and pop 8 (0x6e0377, 0x6e84e8, 0x70a0a1)

// a factor per value: -1 0.5, 0 0.65, 2 2.3, else 1
// 0x425920
float GetFactor(char v) {
    float result;
    if (v != -1) {
        if (v != 0) {
            if (v != 2)
                result = 1.0f;
            else
                result = 2.3f;
        } else {
            result = 0.65f;
        }
    } else {
        result = 0.5f;
    }
    return result;
}

// 0x4259a0
bool CPoolBase::IsFreeSlotAtIndex(int a0) { return m_byteMap[a0].free; }

// 0x4259e0
void CPlaceable::SetPosnV(CVector* v) {
    float x = v->x, y = v->y, z = v->z;
    if (m_matrix) {
        m_matrix->pos.x = x;
        m_matrix->pos.y = y;
        m_matrix->pos.z = z;
        return;
    }
    m_placement.x = x;
    m_placement.y = y;
    m_placement.z = z;
}

// 0x425a40
CColModel* Func_425a40(int a0) { return gModelInfos[a0]->m_pColModel; }

static float Rand01_426() { return (float)((rand() & 0xffff) * 3.0517578125e-05); }
static inline CPathNode* Node_425(CNodeAddress a) { return gPaths.m_pPathNodes[a.m_wAreaId] + a.m_wNodeId; }
static inline bool Same_425(CNodeAddress a, CNodeAddress b) { return a.m_wAreaId == b.m_wAreaId && a.m_wNodeId == b.m_wNodeId; }
static inline float Coord_425(short v) { return (float)(v * 0.125); }

// a car spawn point: from a node near pos (the car / ped node pairs, refreshed every 5 s or 10 m; 1 in 16
// the closest node with dist * 1.5) walk random unvisited links (at most 30 nodes, 230 m) until a link
// crosses the dist circle in view of the camera, or the range circle out of view, not too steep; then
// the point must lie ahead (dot with (dx, dy) above angle with flag, else at most angle)
// 0x425a60
char FindSpawnPoint(CVector pos, float dx, float dy, float angle, int flag, float dist, float range,
                           CVector* out, CNodeAddress* nodeA, CNodeAddress* nodeB, float* t, bool cars, int noClosest) {
    float total = 0.0f;
    static CNodeAddress nodeCarA; // 0x9e0c2c (guard flag 0x9e0c30 bit 1)
    static CNodeAddress nodeCarB; // 0x9e0c28
    static CNodeAddress nodePedA; // 0x9e0c24
    static CNodeAddress nodePedB; // 0x9e0c20
    static CVector lastPos; // 0x9e0c14 where they were found
    static unsigned lastTime; // 0x9e0c10 refresh time
    float ex = pos.x - lastPos.x, ey = pos.y - lastPos.y;
    if (sqrt(ex * ex + ey * ey) > 10.0f || gTimeMs > lastTime) {
        gPaths.FindNodePairClosestToCoors(pos, &nodeCarA, &nodeCarB, 1);
        gPaths.FindNodePairClosestToCoors(pos, &nodePedA, &nodePedB, 0);
        lastPos = pos;
        lastTime = gTimeMs + 5000;
        if (nodeCarA.m_wAreaId != 0xffff && gPaths.m_pPathNodes[nodeCarA.m_wAreaId]) {
            CPathNode* n = Node_425(nodeCarA);
            unsigned short nl = gPaths.m_pNaviLinks[(unsigned short)n->field_12][n->field_10];
            if (gPaths.m_pPathNodes[nl >> 10]) {
                CCarPathLink* navi = gPaths.m_pNaviNodes[nl >> 10] + (nl & 0x3ff);
                gPlayerNearBigRoad = 0;
                if ((navi->field_b & 7) >= 2 || (navi->field_b & 0x38) >= 0x10) {
                    float nx = (float)(navi->x * 0.125) - pos.x;
                    float ny = (float)(navi->y * 0.125) - pos.y;
                    if (sqrt(nx * nx + ny * ny) < 40.0f && n->f19_45 >= 2)
                        gPlayerNearBigRoad = 1;
                }
            }
        }
    }
    CNodeAddress cur;
    if ((rand() & 0xf) == 4 && !(char)noClosest) {
        cur = gPaths.FindNodeClosestToCoors(pos, 0, 50.0f, 0, 0, 0, 1, 1);
        dist = (float)(dist * 1.5);
    } else if (rand() & 3)
        cur = cars ? nodeCarA : nodePedA;
    else
        cur = cars ? nodeCarB : nodePedB;
    if (cur.m_wAreaId == 0xffff || !gPaths.m_pPathNodes[cur.m_wAreaId])
        return 0;
    CNodeAddress visited[30];
    for (int k = 29; k >= 0; k--)
        visited[k].m_wAreaId = 0xffff;
    visited[0] = cur;
    int count = 1;
    while (count < 30) {
        if (!(total < 230.0))
            return 0;
        if (!gPaths.m_pPathNodes[cur.m_wAreaId])
            return 0;
        CPathNode* cn = Node_425(cur);
        int n = cn->m_nNumLinks;
        gSeqCount_9e0bb8 = n;
        gSeqStart_9e0bb4 = rand() % gSeqCount_9e0bb8;
        gSeqBackwards_9e0bb0 = (unsigned char)rand() >> 4 & 1;
        CNodeAddress next;
        CPathNode* nn = 0;
        int i;
        for (i = 0; i < n; i++) {
            int li = cn->field_10 + (gSeqBackwards_9e0bb0 ? i + gSeqStart_9e0bb4 : gSeqStart_9e0bb4 + gSeqCount_9e0bb8 - i) % gSeqCount_9e0bb8;
            next.SetRaw(gPaths.m_pNodeLinks[cur.m_wAreaId][li].Raw());
            if (!gPaths.m_pPathNodes[next.m_wAreaId] || !gPaths.m_pPathNodes[gPaths.m_pNaviLinks[cur.m_wAreaId][li] >> 10])
                continue;
            nn = Node_425(next);
            bool seen = false;
            for (int k = 0; k < count; k++)
                if (Same_425(visited[k], next))
                    seen = true;
            if (!seen)
                break;
        }
        if (i >= n)
            return 0;
        float cx = Coord_425(cn->field_8), cy = Coord_425(cn->field_a);
        float dx1 = pos.x - cx, dy1 = pos.y - cy;
        float dCur = sqrt(dx1 * dx1 + dy1 * dy1);
        float nx = Coord_425(nn->field_8), ny = Coord_425(nn->field_a);
        float dx2 = pos.x - nx, dy2 = pos.y - ny;
        float dNext = sqrt(dx2 * dx2 + dy2 * dy2);
        bool found = false;
        if (!((nn->f18_5 || cn->f18_5) && cars)) {
            float a = dCur - dist, b = dNext - dist;
            if (a * b < 0.0f) { // the link crosses the dist circle: there in view of the camera
                a = fabs(a);
                b = fabs(b);
                CVector p;
                p.x = cx * b + nx * a;
                p.y = cy * b + ny * a;
                p.z = Coord_425(cn->field_c) * b + Coord_425(nn->field_c) * a;
                double sum = a + b;
                float inv = (float)(1.0 / (float)sum);
                out->x = p.x * inv;
                out->y = p.y * inv;
                out->z = p.z * inv;
                if (gCamera.IsSphereVisibleM(out, 5.0f, &gCamera.m_matInverse) || (gCamera.m_bMirrorActive && gCamera.IsSphereVisibleM(out, 5.0f, &gCamera.m_matMirrorInverse))) {
                    *t = (float)(a / sum);
                    found = true;
                }
            }
            if (!found) {
                a = dCur - range;
                b = dNext - range;
                if (a * b < 0.0f) { // or where it crosses the range circle, out of view
                    a = fabs(a);
                    b = fabs(b);
                    CVector p;
                    p.x = Coord_425(cn->field_8) * b + Coord_425(nn->field_8) * a;
                    p.y = Coord_425(cn->field_a) * b + Coord_425(nn->field_a) * a;
                    p.z = Coord_425(cn->field_c) * b + Coord_425(nn->field_c) * a;
                    double sum = a + b;
                    float inv = (float)(1.0 / (float)sum);
                    out->x = p.x * inv;
                    out->y = p.y * inv;
                    out->z = p.z * inv;
                    if (!gCamera.IsSphereVisible(out, 5.0f)) {
                        *t = (float)(a / sum);
                        found = true;
                    }
                }
            }
        }
        if (found) {
            float lx = Coord_425(cn->field_8) - Coord_425(nn->field_8), ly = Coord_425(cn->field_a) - Coord_425(nn->field_a);
            float dz = fabs(Coord_425(cn->field_c) - Coord_425(nn->field_c));
            if (!(dz > sqrt(lx * lx + ly * ly) * 0.5)) {
                if (rand() & 8) {
                    *nodeA = cur;
                    *nodeB = next;
                } else {
                    *nodeA = next;
                    *nodeB = cur;
                    *t = 1.0f - *t;
                }
                CPathNode* b = Node_425(*nodeB);
                if (b->f18_4 &&gPaths.Func_450bf0(b, Node_425(*nodeA)) && cars)
                    return 0;
                float vx = out->x - pos.x, vy = out->y - pos.y;
                float l = sqrt(vx * vx + vy * vy);
                float dot = vx / l * dx + vy / l * dy;
                if ((char)flag) {
                    if (!(angle < dot))
                        return 0;
                } else if (angle < dot)
                    return 0;
                CPathNode* a = Node_425(*nodeA);
                for (int k = 0; k < a->m_nNumLinks; k++)
                    if (gPaths.m_pNodeLinks[nodeA->m_wAreaId][a->field_10 + k].Raw() == nodeB->Raw())
                        break;
                // the original formats this whether or not the link was found (a leftover debug check)
                sprintf(gStatNameBuf, "tell Obbe it happened again %d/%d %d/%d", nodeA->m_wAreaId, nodeA->m_wNodeId,
                        nodeB->m_wAreaId, nodeB->m_wNodeId);
                return 1;
            }
        }
        float ax = Coord_425(nn->field_8) - Coord_425(cn->field_8), ay = Coord_425(nn->field_a) - Coord_425(cn->field_a);
        total += sqrt(ax * ax + ay * ay);
        visited[count++] = next;
        cur = next;
    }
    return 0;
}

// picks the model of the next random car by the type weights: a special one (0xc9c598, type 0x19), a gang
// car of a gang present in the zone (type 0xe + gang), a cop car (type 0xd) or a normal one (type 0); -1
// when nothing fits
// 0x4266d0
int ChooseCarModelToLoad(int* type) {
    int total = (int)(gPopCycleNumGangsCars + gPopCycleNumDealersCars + gPopCycleNumCopsCars + gPopCycleNumOtherCars);
    if (total <= 0)
        return -1;
    if (gCheatActive[74] && (int)(Rand01_426() * 100.0) != 0)
        return -1;
    float lo = 0.0f, hi = 1.0f;
    float f = (float)(rand() / 32767.0 * (hi - lo) + lo);
    float t = (float)total;
    if (!(gPopCycleNumDealersCars / t <= f) && !gCheatActive[43]) {
        *type = 0x19;
        int m = gCarGroupModels[28][0];
        if (gStreamingInfo[m].loadState != 1)
            return -1;
        return m;
    }
    if (f < (gPopCycleNumGangsCars + gPopCycleNumDealersCars) / t || gCheatActive[43]) {
        CZoneInfo* z = gCurrentZoneInfo;
        if (gDontCreateRandomGangMembers)
            return -1;
        int sum = 0;
        for (int i = 0; i < 10; i++)
            sum += z->GangStrength[i];
        if (!sum)
            return -1;
        int gang = 0;
        int r = (int)(Rand01_426() * sum);
        while ((int)z->GangStrength[gang] < r) {
            r -= z->GangStrength[gang];
            gang++;
        }
        if (gCheatActive[43])
            gang = (int)(Rand01_426() * 9.0);
        *type = gang + 14;
        if (PickGangCar(gang) < 0)
            return -1;
        for (int k = 0; k < 10; k++) {
            int i;
            do
                i = (int)(Rand01_426() * 23.0);
            while (gCarGroupModels[18 + gang][i] == 2000);
            if (gStreamingInfo[gCarGroupModels[18 + gang][i]].loadState == 1)
                return gCarGroupModels[18 + gang][i];
        }
        return -1;
    }
    if ((gPopCycleNumGangsCars + gPopCycleNumDealersCars + gPopCycleNumCopsCars) / t <= f) {
        *type = 0;
        if (gForcedCarModel != -1)
            return gForcedCarModel;
        return gAppropriateCars.ChooseModel(1, 0);
    }
    if (!GangWarFightingGoingOn() && !gDontCreateRandomCops) {
        *type = 0xd;
        return ChoosePoliceCarModel(0);
    }
    return -1;
}

static inline CVector* PosOf_4269(CPlaceable* e) { return e->m_matrix ? &e->m_matrix->pos : e->m_placement.GetPos(); }
// Inlining the getter keeps the first two deletion paths separate in MSVC.
static inline RwObject* GetRwObject_4269(CVehicle* v) { return v->m_rwObject; }

// removes a random car when it is too far from the player (45 m, or the lod distance when visible / in
// special camera modes, 70 with 0xbfcdd4 low; scaled by its size +0x4a6), upside down, stuck or long wrecked,
// unless it is in a garage
static inline float CarMax_4269(float a, float b) { return a > b ? a : b; }
#define CarAbs_4269(a) ((a) < 0 ? -(a) : (a))
// 0x426990
void RemoveDistantCar(CVehicle* v) {
    CVector player, temp;
    float size;
    float dx, dy, dist;
    if (v->m_nNumGettingIn > 0u) // unsigned compare: gives the original's ja
        return;
    if ((v->m_vehicleFlagBytes[3] & 8) && v->m_autoPilot.m_TargetEntity)
        return;
    if (!(v->m_vehicleFlagBytes[0] & 8) && v->CanBeDeleted() && !IsThisCarBeingTargettedByAnyCrane(v)) {
        if ((v->m_vehicleFlagBytes[2] & 4) && GetClumpPluginInt(GetRwObject_4269(v)) == 0) {
            WorldRemove((CEntity*)v);
            delete (CEntity*)v;
            return;
        }
        player = *FindPlayerCentreOfWorld(gPlayerIndex);
        dx = PosOf_4269(v)->x - player.x;
        dy = PosOf_4269(v)->y - player.y;
        dist = sqrtf(dx * dx + dy * dy);
        if (((CEntity*)v)->IsOnScreen() || gCamera.m_cams[gCamera.m_nActiveCam].m_bLookingLeft ||
            gCamera.m_cams[gCamera.m_nActiveCam].m_bLookingRight || gCamera.m_cams[gCamera.m_nActiveCam].m_bLookingBehind ||
            gCamera.GetLookDirection() == 0 || v->m_nCreatedBy == 3 || v->m_modelIndex == 0x1a0 ||
            v->m_modelIndex == 0x197 || (v->m_vehicleFlagBytes[0] & 1) || (v->m_vehicleFlagBytes[3] & 2) ||
            gTimeMs < v->m_nTimeTillWeNeedThisCar || (v->m_vehicleLowerFlagBytes[0] & 0x40))
            size = 170.0 * gCamera.GenerationDistMultiplier;
        else
            size = 45.0f;
        if (gCamera.m_cameraMatrix.up.z < (double)-0.9f)
            size = 70.0f;
        size *= CarMax_4269(v->m_nExtendedRemovalRange, 170.0) / 170.0;
        if (dist > size && v->m_autoPilot.m_nCarMission != 0x3b) {
            temp = *PosOf_4269(v);
            if (!IsPointInsideAnyGarage(&temp)) {
                if (IsKeptCar(v))
                    v->m_restFrames = 10;
                else if (((CEntity*)v)->IsOnScreen())
                    v->m_vehicleFlagBytes[2] |= 4;
                else {
                    WorldRemove((CEntity*)v);
                    delete (CEntity*)v;
                }
                return;
            }
        }
        if ((v->m_typeStatus >> 3) == 2) {
            if (CarAbs_4269(v->m_matrix->at.z) < 0.74f) {
                WorldRemove((CEntity*)v);
                delete (CEntity*)v;
                return;
            }
        }
        if ((v->m_typeStatus >> 3) == 3 || (v->m_typeStatus >> 3) == 5) {
            if (v->m_nVehicleSubType == 4 || v->m_nVehicleSubType == 3) {
                if ((unsigned char)(v->m_flags >> 4) & 1) {
                    WorldRemove((CEntity*)v);
                    delete (CEntity*)v;
                    return;
                }
            }
        }
    }
    if (v->m_nVehicleSubType != 3 && v->m_nVehicleSubType != 4) {
        if (v->m_autoPilot.m_nTempAction != 0xc &&
            ((v->m_typeStatus >> 3) == 2 ||
             ((v->m_typeStatus >> 3) == 3 &&
              (v->m_autoPilot.m_nCarDrivingStyle == 0 || v->m_autoPilot.m_nCarDrivingStyle == 4))) &&
            gTimeMs - v->m_autoPilot.m_nTimeSwitchedToRealPhysics > 5000 && !v->m_nTimeTillWeNeedThisCar &&
            gTimeMs > v->m_nTimeTillWeNeedThisCar && !((CEntity*)v)->IsOnScreen() &&
            (*PosOf_4269(v) - player).Magnitude2D() > 22.0f && !IsKeptCar(v) && !(v->m_vehicleFlagBytes[0] & 8) &&
            v->CanBeDeleted() && !ShouldCarStopForLight(v, 1) && !ShouldCarStopForBridge(v)) {
            temp = *PosOf_4269(v);
            if (!IsPointInsideAnyGarage(&temp)) {
                WorldRemove((CEntity*)v);
                delete (CEntity*)v;
                return;
            }
        }
    }
    if ((v->m_typeStatus >> 3) == 5 && v->m_nTimeWhenBlowedUp && gTimeMs > v->m_nTimeWhenBlowedUp + 60000 &&
        gTimeMs > v->m_nTimeTillWeNeedThisCar && !((CEntity*)v)->IsOnScreen()) {
        // the matrix pointer kept across the MagnitudeSqr call (edi): the original's compiler knew the callee
        CMatrix* m = v->m_matrix;
        if (!((*(m ? &m->pos : v->m_placement.GetPos()) - player).MagnitudeSqrCall() > 6.5f * 6.5f))
            return;
        temp = *(m ? &m->pos : v->m_placement.GetPos());
        if (!IsPointInsideAnyGarage(&temp)) {
            WorldRemove((CEntity*)v);
            delete (CEntity*)v;
            return;
        }
    }
}

// Match the repeated evaluations in the original braking and height tests.
// Parentheses around the last x make MSVC fold the road height test to fabs.
#define CAR_ABS(x) ((x) < 0.0f ? -(x) : x)
#define CAR_MAX(a, b) ((a) > (b) ? (a) : (b))
#define CAR_MIN(a, b) ((a) < (b) ? (a) : (b))

// Keep the model and scan code getters separate for MSVC's register allocation.
static inline CBaseModelInfo* Model_426(int id) { return gModelInfos[id]; }
static inline CColModel* Collision_426(CBaseModelInfo* mi) { return mi->m_pColModel; }
static inline unsigned short EntityScanCode_426(CEntity* e) { return e->m_ScanCode; }

// a car slows for the peds of one sector list in the box (x1, y1)-(x2, y2) in its way (same height,
// within its width), sets the speed cap and the brake / horn temp action, and warns peds it may run over
// 0x426e70
void SlowCarDownForPeds(CPtrListDouble* list, CVehicle* v, float x1, float y1, float x2, float y2,
                        float* speed, float cruise) {
    CVector d;
    float fwd, side;
    float width = Collision_426(Model_426(v->m_modelIndex))->m_vecMax.x;
    float fwdSpeed = DotProduct(v->m_matrix->up, v->m_vecMoveSpeed);
    float look = fwdSpeed * 50.0f * 4.0f;
    float warnDist = fabs(fwdSpeed) * 50.0f;
    bool warn = v == FindPlayerVehicle(-1, false) || v->GetBaseVehicleType() == 6 || v->GetBaseVehicleType() == 4 ||
                v->GetBaseVehicleType() == 3 || (v->m_autoPilot.m_nCarDrivingStyle && v->m_autoPilot.m_nCarDrivingStyle != 6) ||
                (v->m_typeStatus & 0xf8) == 0x18;
    CPtrNodeDouble* n = list->first;
    float length = Collision_426(Model_426(v->m_modelIndex))->m_vecMax.y;
    while (n) {
        CEntity* entity = (CEntity*)n->item;
        n = n->next;
        if (EntityScanCode_426(entity) == gScanCode || !entity->m_flagBits.bit0)
            continue;
        entity->m_ScanCode = gScanCode;
        CVector p = *(entity->m_matrix ? &entity->m_matrix->pos : entity->m_placement.GetPos());
        if (!(p.x > x1 && p.x < x2 && p.y > y1 && p.y < y2 && CAR_ABS(p.z - v->GetPosition()->z) < 6.0f))
            continue;
        float along = DistAlongLine2D(v->GetPosition()->x, v->GetPosition()->y, v->m_matrix->up.x, v->m_matrix->up.y, p.x, p.y);
        CVector f;
        float roadZ = v->GetPosition()->z + along * v->GetForward(&f)->z;
        if (!(CAR_ABS(p.z - roadZ) < 3.0f))
            continue;
        d = p - *v->GetPosition();
        fwd = DotProduct(d, v->GetMatrixRef().up);
        char ap = v->m_autoPilot.m_nCarDrivingStyle;
        if ((ap == 0 || ap == 4 || ap == 1 || ap == 6) &&
            (entity != (CEntity*)FindPlayerPed(-1) || gPlayerInfos[gPlayerIndex].m_pLastTargetVehicle != v) && fwd > length) {
            if (fwd - length < look) {
                side = fabs(DotProduct(v->GetMatrixRef().GetRight(), d));
                if (v->GetBaseVehicleType() == 9)
                    width *= 1.6f;
                if (side <= width + 0.5f && fwd - length < 13.0f) {
                    *speed = CAR_MIN(*speed, CAR_MAX(1.0f, CAR_MAX(0.0f, fwd - length - 1.0f) / 13.0f * cruise));
                    v->m_autoPilot.m_nCarCtrlFlags |= 2;
                    if (fwd - length < 4.0) {
                        v->m_autoPilot.m_nTempAction = 1;
                        v->m_autoPilot.m_nTempActionTime = gTimeMs + 4000;
                    }
                    if (fwd - length < 2.5) {
                        v->m_autoPilot.m_nTempAction = 0x18;
                        v->m_autoPilot.m_nTempActionTime = gTimeMs + 4000;
                    }
                }
            }
        }
        if ((entity->m_typeStatus & 7) != 3)
            continue;
        CPed* ped = (CPed*)entity;
        if (v == FindPlayerVehicle(-1, false) && v->m_hornTimer) {
            CVector* q = ped->m_matrix ? &ped->m_matrix->pos : ped->m_placement.GetPos();
            CVector* vp = v->GetPosition();
            if ((*q - *vp).MagnitudeSqr() < 49.0f) {
                CEventPotentialGetRunOver ev(v);
                ped->m_intelligence->AddEvent(&ev, false);
            }
        }
        if (!warn || fwdSpeed == 0.0f)
            continue;
        if ((fwd < 0.0f ? -1 : 1) != (fwdSpeed < 0.0f ? -1 : 1))
            continue;
        if (!(fabs(fwd) > length && fabs(fwdSpeed) > CVehiclePotentialCollisionScanner::ms_fMinAvoidSpeed && fabs(fwd) - length < warnDist))
            continue;
        side = fabs(DotProduct(v->GetMatrixRef().GetRight(), d));
        if (!(side <= width + 0.35f))
            continue;
        CEventPotentialGetRunOver ev(v);
        ped->m_intelligence->AddEvent(&ev, false);
        if (v->m_driver && v->m_driver->IsPlayer())
            ped->m_intelligence->IncrementAngerAtPlayer(2);
    }
}

#undef CAR_ABS
#undef CAR_MIN
#undef CAR_MAX

// 0x425970 target: ?GetRef@?$ObjectPool@UCVehiclePoolSlot@@@@QAEHPAUCVehiclePoolSlot@@@Z
template int ObjectPool<CVehiclePoolSlot>::GetRef(CVehiclePoolSlot*);

// 0x424ea0
void SetPlaneHeadingToDestination(CVehicle* param_1) {
    CPlane* plane = (CPlane*)param_1;
    plane->field_9b4 = GetATanOfXY(plane->m_autoPilot.m_vecDestinationCoors.x - PLACEABLE_POS(plane)->x, plane->m_autoPilot.m_vecDestinationCoors.y - PLACEABLE_POS(plane)->y);
    FlyAIPlaneInCertainDirection(plane);
}

// 0x424f10
void Func_424f10(CVehicle* param_1) {
    CPlane* plane = (CPlane*)(intptr_t)param_1; // the plane follow mission (the dispatcher passes an int)
    CEntity* iVar1;
    CMatrixLink* iVar2;
    CMatrixLink* iVar3;
    CVector* pfVar4;
    CVector* iVar5;
    CVector* pfVar6;
    CVector* iVar7;
    long double fVar8;

    iVar1 = plane->m_autoPilot.m_TargetEntity;
    iVar2 = iVar1->m_matrix;
    iVar5 = &iVar2->pos;
    if (iVar2 == 0) {
        iVar5 = iVar1->m_placement.GetPos();
    }
    iVar3 = plane->m_matrix;
    iVar7 = &iVar3->pos;
    if (iVar3 == 0) {
        iVar7 = plane->m_placement.GetPos();
    }
    if (iVar2 == 0) {
        pfVar6 = iVar1->m_placement.GetPos();
    } else {
        pfVar6 = &iVar2->pos;
    }
    pfVar4 = &iVar3->pos;
    if (iVar3 == 0) {
        pfVar4 = plane->m_placement.GetPos();
    }
    fVar8 = (long double)GetATanOfXY((pfVar6->x - pfVar4->x), (iVar5->y - iVar7->y));
    plane->field_9b4 = (float)fVar8;
    CMatrixLink* tm = plane->m_autoPilot.m_TargetEntity->m_matrix;
    CVector* tp;
    if (tm == 0) {
        tp = plane->m_autoPilot.m_TargetEntity->m_placement.GetPos();
    } else {
        tp = &tm->pos;
    }
    plane->m_maxAltitude = tp->z;
    FlyAIPlaneInCertainDirection(param_1);
    return;
}

// 0x423360
bool Func_423360(CEntity* e) {
    switch (e->m_modelIndex) {
        case 0x193:
        case 0x196:
        case 0x1af:
        case 0x1b5:
        case 0x1bb:
        case 0x1c7:
        case 0x202:
        case 0x203:
        case 0x20c:
            return true;
        default:
            return false;
    }
}

// Constant-return routines retained by retail; original owning type is unestablished.
// 0x4258e0
char Func_4258e0() { return 0; }


// Retail leaf entries return incoming ECX without accessing storage. The owning
// types are unestablished; fastcall adapters preserve the observed x86 ABI.
// 0x422970
void* __fastcall Func_422970(void* self) { return self; }

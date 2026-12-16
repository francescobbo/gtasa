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
float clamp_6f64d0(float v, float c) { return v < -c ? -c : (v > c ? c : v); } // helper of CPanel::ProcessPanel (DamageMgr.cpp calls it too)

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

float gTractionBase_Door = 0.0004f; // 0x94b354 (this unit's copy of a header constant, 0.0004 (header and original name unknown))
float g_94b358_6f3 = 0.00555556f; // 0x94b358

// 0x6f5ab0
bool CDoor::Process(CAutomobile* automobile, CVector* previousMove, CVector* previousTurn,
                    CVector* position) {
    CDoor* door = this;
    CAutomobile* vehicle = automobile;
    float openLimit = m_openAngle;
    float closedLimit = door->m_closedAngle;
    unsigned short flags = this->m_dirn;
    float& angle = door->m_angle;
    float& speed = this->m_angVel;
    char& axisState = m_doorState;
    unsigned char axis = door->m_axis;

    CVector movement;
    automobile->GetSpeedAtPoint(&movement, *position);
    CVector turning;
    turning = CrossProduct(*previousTurn, *position);
    // the original inlines the vector operators here (no call to 0x410200 / 0x410240)
    CVector sum = CVector(turning.x + previousMove->x, turning.y + previousMove->y, turning.z + previousMove->z);
    CVector delta = CVector(movement.x - sum.x, movement.y - sum.y, movement.z - sum.z);
    float step = gTimeStep;
    delta.z = (float)(delta.z + step * ((flags & 0x20) ? (double)0.0016f : (double)0.008f));
    CMatrix matrix(*automobile->m_matrix);
    CVector localDelta;
    localDelta = Multiply3x3_VM(delta, matrix);

    CVector direction = CVector(0.0f, 0.0f, 0.0f);
    switch (flags & 0xf) {
        case 0: direction.x = 1.0f; break;
        case 1: direction.y = 1.0f; break;
        case 2: direction.z = 1.0f; break;
        case 3: direction.x = -1.0f; break;
        case 4: direction.y = -1.0f; break;
        case 5: direction.z = -1.0f; break;
    }
    float sine = (float)sin((double)angle);
    float cosine = (float)cos((double)angle);
    float impulse = cosine;
    if (axis == 0) {
        float y = direction.y * cosine - direction.z * sine;
        direction.z = direction.z * cosine + direction.y * sine;
        direction.y = y;
        CVector torque;
        torque = CrossProduct(localDelta, direction);
        impulse = torque.x;
    } else if (axis == 2) {
        float x = direction.x * cosine - direction.y * sine;
        direction.y = direction.y * cosine + direction.x * sine;
        direction.x = x;
        CVector torque;
        torque = CrossProduct(localDelta, direction);
        impulse = torque.z;
    }
    int vehicleType = automobile->m_nVehicleType;
    if (!(flags & 0x40)) {
        if (fabsf(impulse) > 0.001f || fabsf(speed) > 0.001f)
            speed += impulse;
        if (vehicleType == 5)
            speed = (float)(speed * (double)0.98f);
        else if (automobile->m_modelIndex == 0x220) {
            speed = (float)(speed * (double)0.92f);
            speed = (float)(speed - angle * (double)0.01f * step);
        } else
            speed = (float)(speed * (double)0.97f);
    } else {
        bool reacts = !gCamera.m_WideScreenOn && (vehicleType != 0 || (char)vehicle->m_nNumContactWheels);
        speed = (float)(speed + impulse * (reacts ? (double)0.025f : 0.0));
        float damping = (float)pow((double)(reacts ? 0.98f : 0.95f), (double)step);
        speed *= damping;
        speed = (float)(speed - angle * (double)0.06f * step);
    }

    float maxSpeed = gDoorMaxSpeed_6f5;
    if (flags & 0x40)
        maxSpeed = 0.02f;
    else if (flags & 0x100)
        maxSpeed = 0.05f;
    // Retail's ordered compare leaves NaN angular speeds alone; negating `speed <= maxSpeed` would clamp them.
    if (speed > maxSpeed)
        speed = maxSpeed;
    else if (speed < -maxSpeed)
        speed = -maxSpeed;
    angle += speed;
    bool keepState = (flags & 0x80) != 0;
    if (!keepState)
        axisState = 0;
    bool rising = openLimit < closedLimit;
    bool shut = false;
    if (rising ? angle < openLimit : angle > openLimit) {
        angle = openLimit;
        speed = (float)(speed * (double)-0.8f);
        if (!keepState)
            axisState = 1;
    } else if (rising ? !(angle <= closedLimit) : !(closedLimit <= angle)) {
        angle = closedLimit;
        if ((flags & 0x10) && !keepState && fabsf(speed) > (double)0.1f) {
            speed = 0.0f;
            axisState = 4;
            shut = true;
        } else {
            speed = (float)(speed * ((flags & 0x20) ? (double)-0.9f : (double)-0.4f));
            if (!keepState)
                axisState = 2;
        }
    }
    return shut;
}

// 0x6f5ff0
bool CDoor::ProcessImpact(CAutomobile* automobile, CVector* previousMove, CVector* previousTurn,
                          CVector* position) {
    CDoor* door = this;
    CVector movement;
    automobile->GetSpeedAtPoint(&movement, *position);
    CVector turning;
    turning = CrossProduct(*previousTurn, *position);
    CVector delta = movement - (turning + *previousMove);
    CMatrix matrix(*automobile->m_matrix);

    unsigned directionFlag = m_dirn & 0xf;
    float impulse = delta.x;
    CVector direction;
    if (directionFlag <= 5) {
        switch (directionFlag % 3) {
            case 0: direction = automobile->m_matrix->right; break;
            case 1: direction = automobile->m_matrix->up; break;
            default: direction = automobile->m_matrix->at; break;
        }
        if (directionFlag >= 3) {
            direction = -1.0f * direction;
            impulse = direction.x; // sic: retail reuses the saved delta.x slot for this temporary.
        }
    }
    // sic: retail consumes the uninitialized direction stack slot for invalid m_dirn values.
    if (door->m_axis == 0 || door->m_axis == 2) {
        CVector torque;
        torque = CrossProduct(delta, direction);
        impulse = door->m_axis == 0 ? torque.x : torque.z;
    }

    float chance = (float)(rand() / 32767.0);
    float randomized = (float)(0.75 + chance * 0.75);
    float threshold = randomized * gDoorOpenThreshold_6f5;
    bool opened;
    if (m_openAngle < door->m_closedAngle)
        opened = impulse < -threshold;
    else
        opened = impulse > threshold;
    return opened;
}

// 0x6f6270
void CDoor::Open(float ratio) {
    m_prevAngle = m_angle;
    if (ratio < 1.0f) {
        m_angle = ratio * m_openAngle;
        if (m_angle == 0.0f)
            m_angVel = 0.0f;
    } else {
        m_angle = m_openAngle;
        if (!(m_dirn & 0x80))
            m_doorState = 1;
    }
}

// 0x6f62d0
float CDoor::GetAngleOpenRatio() {
    if (m_openAngle == 0.0f)
        return 0.0f;
    return m_angle / m_openAngle;
}

// 0x6f6300
bool CDoor::IsClosed() {
    return m_angle == m_closedAngle ? true : false;
}

// ---- Handling data set-up (called from the HANDLING.CFG reader 0x5daeb0). Layouts by offset.
// (Entity/Vehicle/VehicleRender.cpp)

// ---- floating (object at 0xc1c890 in its callers; placeholder), layouts by offset
bool GetWaterLevel(float x, float y, float z, float* level, bool waves, CVector* normal); // 0x725b30
// 0x6f6320
bool CDoor::IsFullyOpen() { return fabs(m_angle) >= fabs(m_openAngle) - 0.5 ? true : false; }

// 0x6f6360
bool CDoor::Func_6f6360() {
    float d = fabs(m_prevAngle - m_angle);
    // Keep retail's strict threshold and compare before storing the previous angle.
    return d > 0.002f ? (m_prevAngle = m_angle, true) : (m_prevAngle = m_angle, false);
}

// 0x6f63a0
float CDoor::Func_6f63a0() {
    float a = fabs(m_closedAngle);
    float b = fabs(m_openAngle);
    if (a > b) return m_openAngle;
    return m_closedAngle;
}

// 0x6f63d0
float CDoor::Func_6f63d0() {
    float a = fabs(m_closedAngle);
    float b = fabs(m_openAngle);
    if (a > b) return m_closedAngle;
    return m_openAngle;
}

// 0x6f6400
void CDoor::Func_6f6400(float ratio) {
    m_prevAngle = m_angle;
    // Retail's unordered compare selects the open angle here.
    float closed = fabs(m_closedAngle);
    float open = fabs(m_openAngle);
    float m = closed > open ? m_closedAngle : m_openAngle;
    if (ratio < 1.0f) {
        m_angle = m * ratio;
        return;
    }
    m_dirn = (m_dirn & 0xff) | 0x100; // sic: the high byte of m_dirn (pad_9) set to 1 when the ratio reaches 1
    m_angle = m;
}

// 0x6f6460
void CPanel::Func_6f6460() {
    field_0 = -1;
}

// 0x6f6470
void CPanel::InitialisePanel(unsigned short param_2, unsigned short param_3, float param_4) {
    this->field_4 = param_4; // the asm 0x6f6481 stores the float argument at +4 (the old +2 store was a misreading)
    this->field_0 = param_2;
    this->field_2 = param_3;
    rotation = CVector(0.0f, 0.0f, 0.0f);
    angularVelocity = CVector(0.0f, 0.0f, 0.0f);
}

// name: Android CBouncingPanel::ProcessPanel(CVehicle*, RwFrame*, CVector, CVector, float, float)
// 0x6f64d0
// shortcut: EH frame (ExceptionList) of the original not reproduced, draft only
void CPanel::ProcessPanel(CAutomobile* a2, struct RwFrame* a3, CVector va, CVector vv, float a8, float a9) {
    CPhysical* p2 = (CPhysical*)a2;
    float vin[3] = {vv.x, vv.y, vv.z};
    float local_2c[3], local_38[3], local_44[3];
    float r[4];
    float* pf;
    float f;

    CMatrix m(&a3->modelling, false);
    Multiply3x3_MV((CVector*)local_2c, p2->m_matrix, &m.pos);
    CVector at;
    at.x = local_2c[0];
    at.y = local_2c[1];
    at.z = local_2c[2];
    p2->GetSpeedAtPoint((CVector*)local_38, at);
    pf = &(*((CVector*)local_44) = CrossProduct(*((CVector*)vin), *((CVector*)local_2c))).x;
    r[0] = local_38[0] - (va.x + pf[0]);
    r[1] = local_38[1] - (pf[1] + va.y);
    r[2] = local_38[2] - (pf[2] + va.z);
    r[3] = r[2];
    pf = &(*((CVector*)local_44) = Multiply3x3_VM(*((CVector*)r), *p2->m_matrix)).x;
    r[0] = pf[0];
    r[1] = pf[1];
    r[2] = pf[2];

    short mode = this->field_2;
    float k = g_94a6c0;
    if (mode == 0) {
        this->angularVelocity.y += this->field_4 * clamp_6f64d0(r[2], k);
        this->angularVelocity.z += this->field_4 * clamp_6f64d0(r[1], k);
    } else if (mode == 1) {
        this->angularVelocity.x += clamp_6f64d0(r[2], k) * this->field_4;
        this->angularVelocity.z += clamp_6f64d0(r[1], k) * this->field_4;
    } else if (mode == 2) {
        this->angularVelocity.x += clamp_6f64d0(r[1], k) * this->field_4;
        this->angularVelocity.y += clamp_6f64d0(r[0], k) * this->field_4;
    }

    float s8 = a8;
    float s9 = a9;
    if (a8 <= -1.0f || a9 <= -1.0f) {
        float kk = (mode == 2) ? g_94a6c8 : g_94a6bc;
        float t = this->rotation.y * kk * gTimeStep;
        s8 = gTimeStep * kk * this->rotation.z;
        this->angularVelocity.x -= gTimeStep * kk * this->rotation.x;
        this->angularVelocity.y -= t;
        this->angularVelocity.z -= s8;
        f = (float)pow((double)((mode == 2) ? gPanelDampingMode2 : gPanelDamping), (double)gTimeStep); // the drag base by mode
    } else {
        float t1 = this->rotation.x * s8;
        float t2 = this->rotation.y * s8 * gTimeStep;
        s8 = gTimeStep * s8 * this->rotation.z;
        this->angularVelocity.x -= gTimeStep * t1;
        this->angularVelocity.y -= t2;
        this->angularVelocity.z -= s8;
        f = (float)pow((double)s9, (double)gTimeStep);
    }

    this->angularVelocity.x = f * this->angularVelocity.x;
    this->angularVelocity.y = this->angularVelocity.y * f;
    this->angularVelocity.z = f * this->angularVelocity.z;
    float t3 = this->angularVelocity.y * gTimeStep;
    float t4 = gTimeStep * this->angularVelocity.z;
    this->rotation.x += gTimeStep * this->angularVelocity.x;
    this->rotation.y += t3;
    this->rotation.z += t4;
    // the angles into the frame's matrix rows, by mode; written back to its RwMatrix (~m runs at the end)
    if (field_2 == 0) {
        m.right.y = rotation.z;
        m.right.z = rotation.y;
    } else if (field_2 == 1) {
        m.up.x = rotation.z;
        m.up.z = rotation.x;
    } else if (field_2 == 2) {
        m.at.y = rotation.x;
        m.at.x = rotation.y;
    }
    m.UpdateRW();
}

// 0x6f6a90
bool CDoor::Func_6f6a90() {
    float c = m_angle;
    float closed = fabs(m_closedAngle);
    float open = fabs(m_openAngle);
    // Retail selects the closed angle when the comparison is unordered.
    float m = closed > open ? m_openAngle : m_closedAngle;
    if (c == m)
        return true;
    return false;
}


// 0x6f6ae0
bool CDoor::Func_6f6ae0() {
    float angle = fabs(m_angle);
    float closed = fabs(m_closedAngle);
    float open = fabs(m_openAngle);
    float m = closed > open ? m_closedAngle : m_openAngle;
    // Retail compares against the double 0.5 at 0x8a1dd0.
    if (angle >= fabs(m) - 0.5)
        return true;
    return false;
}

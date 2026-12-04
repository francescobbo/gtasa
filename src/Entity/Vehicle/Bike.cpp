// Static initializers (and their globals) of unit 0x6eb39e, whose file is being split:
// temporary home, to be merged into the unit's file.
// Also the first game function of the unit written so far (CBike, by the callers' use).
#include "Vector.h"
#include "DraftArg.h"
#include "ColPoint.h"
#include "Bike.h"
#include "Ped.h"

#include "Pad.h"

#include "Matrix.h"
#include "ColModel.h"
#include "ColData.h"
#include "ColLine.h"
#include "VehicleModelInfo.h"
#include "Quaternion.h"
#include "rw_min.h"
#include <math.h>
#include <string.h>
#include "RwGlobals.h"
#include "BaseModelInfo.h"

class CEntity;
bool ProcessVerticalLine(CVector* pos, float zStop, void* colPoint, CEntity** hit, bool buildings, bool vehicles,
                         bool peds, bool objects, bool dummies, bool a9, int* a10); // 0x5807f0 vertical line test
CVector* CrossProduct_6ed(CVector* out, const CVector* a, const CVector* b);        // 0x5b3220
// the bike put on the ground: vertical line tests (5 above to 5 below) under its front (col max y) and
// rear (col min y) ends give the wheels' surfaces (+0x544 / +0x570), the touched entity (+0x48c, its
// +0x1c bits 30 / 31 copied) and heights; the matrix pitched to them, the position halfway plus the
// vtable's height above road (slot 53)
// 0x6edb00
void CBike::PlaceOnRoadProperly() {
    CBike* b = (CBike*)((char*)this);
    float front = *(float*)(GetColModel() + 0x10);
    float rear = -*(float*)(GetColModel() + 4);
    float* m = (*(float**)&this->m_matrix);
    CVector fwd = {m[4], m[5], m[6]};
    float* pos = m ? m + 12 : (float*)((char*)b + 4);
    float rx = pos[0] - fwd.x * rear, ry = pos[1] - fwd.y * rear;
    float fx = pos[0] + fwd.x * front, fy = pos[1] + fwd.y * front;
    char col[0x2c];
    CEntity* hit;
    CVector p;
    float fz, rz;
    p.x = fx;
    p.y = fy;
    p.z = pos[2] + 5.0f;
    if (ProcessVerticalLine(&p, pos[2] - 5.0f, col, &hit, 1, 0, 0, 0, 0, 0, 0)) {
        fz = *(float*)(col + 8);
        (*(int*)&this->pad_519[43]) = *(unsigned char*)(col + 0x25);
        this->field_48c = hit;
        unsigned hf = hit->m_flags;
        b->m_flags ^= (b->m_flags ^ hf) & 0x40000000;
        b->m_flags = (hf ^ b->m_flags) & 0x7fffffff ^ hf;
    } else {
        fz = pos[2];
    }
    p.x = rx;
    p.y = ry;
    p.z = pos[2] + 5.0f;
    if (ProcessVerticalLine(&p, pos[2] - 5.0f, col, &hit, 1, 0, 0, 0, 0, 0, 0)) {
        rz = *(float*)(col + 8);
        (*(int*)&this->pad_519[87]) = *(unsigned char*)(col + 0x25);
        this->field_48c = hit;
        unsigned hf = hit->m_flags;
        b->m_flags ^= (b->m_flags ^ hf) & 0x40000000;
        b->m_flags = (hf ^ b->m_flags) & 0x7fffffff ^ hf;
    } else {
        rz = pos[2];
    }
    double len = rear + front;
    float a = (float)atan((fz - rz) / len);
    float c = (float)cos(a);
    m[0] = (float)((fy - ry) / len);
    m[1] = (float)-((fx - rx) / len);
    m[2] = 0.0f;
    m[4] = -c * m[1];
    m[5] = c * m[0];
    m[6] = (float)sin(a);
    CVector t;
    CVector* at = CrossProduct_6ed(&t, (CVector*)m, (CVector*)(m + 4));
    m[8] = at->x;
    m[9] = at->y;
    m[10] = at->z;
    float nx = (float)((fx + rx) * 0.5), ny = (float)((fy + ry) * 0.5);
    float nz = (float)((fz + rz) * 0.5);
    typedef float(__thiscall * HeightAboveRoad)(char*);
    nz = (*(HeightAboveRoad*)(*(char**)(char*)b + 0xd4))((char*)b) + nz;
    float* mm = (*(float**)&this->m_matrix);
    if (mm) {
        mm[12] = nx;
        mm[13] = ny;
        mm[14] = nz;
    } else {
        this->m_placement.x = nx;
        this->m_placement.y = ny;
        this->m_placement.z = nz;
    }
}

// a seat-relative position on the bike in the world as if it stood upright: x along side =
// up x (0,0,1) (plus (col +0x14 - +0xc, i.e. box max z - max x, when positive) times at . side), y along up, z along
// side x up, all of seat - offset, then the bike's position (called from 0x674f20 with the
// entry-point offset and the seat position)
// 0x6ede90
CVector CBike::GetCorrectedWorldDoorPosition(CVector offset, CVector seat) {
    char* b = (char*)this;
    CMatrix* m = (*(CMatrix**)&this->m_matrix);
    CVector z;
    z.x = 0.0f;
    z.y = 0.0f;
    z.z = 1.0f;
    CVector side, upright;
    CrossProduct_6ed(&side, &m->up, &z);
    CrossProduct_6ed(&upright, &side, &((CMatrix*)(*(CMatrix**)&this->m_matrix))->up);
    m = (*(CMatrix**)&this->m_matrix);
    float k = m->at.y * side.y + m->at.x * side.x + m->at.z * side.z;
    CColModel* col = (CColModel*)(GetColModel());
    float h = 0.0f;
    if (col->m_vecMax.x < col->m_vecMax.z)
        h = col->m_vecMax.z - col->m_vecMax.x;
    CVector out;
    out.x = 0.0f;
    out.y = 0.0f;
    out.z = 0.0f;
    float t = seat.y - offset.y;
    m = (*(CMatrix**)&this->m_matrix);
    out.x = out.x + m->up.x * t;
    out.y = out.y + m->up.y * t;
    out.z = out.z + m->up.z * t;
    t = seat.x - offset.x + h * k;
    out.x = out.x + side.x * t;
    out.y = out.y + side.y * t;
    out.z = out.z + side.z * t;
    t = seat.z - offset.z;
    out.x = out.x + upright.x * t;
    out.y = out.y + upright.y * t;
    out.z = out.z + upright.z * t;
    m = (*(CMatrix**)&this->m_matrix);
    CVector* pos = m ? &m->pos : (CVector*)(b + 4);
    out.x += pos->x;
    out.y += pos->y;
    out.z += pos->z;
    return out;
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_94a570; // 0x94a570
// 0x89c5e0 target: ??__EgBikeGripScale@@YAXXZ
float gBikeGripScale = g_94a570 * 10.0; // 0xca8898

// 0x6ee0a0 constructs a bike in a vehicle-pool slot.
extern void* gCBikeVtbl_8bc76c[];     // 0x8bc76c
extern CBaseModelInfo* gModelInfos[]; // 0xb12818

extern RwGlobals* gRwEngineInstance; // 0xd23664
extern unsigned gBikeRenderTime_6ec; // 0xc0fd74

// 0x6eca70
void CBike::Render() {
    typedef int(__cdecl * RenderStateGet)(int, int*);
    typedef int(__cdecl * RenderStateSet)(int, int);
    int previous = 0;
    ((*(RenderStateGet*)&gRwEngineInstance->dOpenDevice.fpRenderStateGet))(0x1e, &previous);
    ((*(RenderStateSet*)&gRwEngineInstance->dOpenDevice.fpRenderStateSet))(0x1e, 1);
    char* bike = (char*)this;
    (*(unsigned int*)&this->m_nTimeTillWeNeedThisCar) = gBikeRenderTime_6ec + 3000;
    CBike* rendering = (CBike*)this;
    rendering->RenderWithDirt();
    if (bike[0x584] & 1) {
        rendering->CalculateLeanMatrix();
        rendering->RenderLights(0, (CMatrix*)(bike + 0x5cc), 1);
    }
    ((*(RenderStateSet*)&gRwEngineInstance->dOpenDevice.fpRenderStateSet))(0x1e, previous);
}

int ProcessColModels_417140(CMatrix* mA, char* cmA, CMatrix* mB, char* cmB, char* points,
                            char* linePoints, float* lineDists, bool split); // 0x417140
extern unsigned gBikeRiderCollisionInit_ca8890;                              // 0xca8890
extern char gBikeRiderCollisionPoints_ca8310[32][0x2c];                      // 0xca8310

// 0x6ecb00
int CBike::ProcessEntityCollision(int entityValue, int pointsValue) {
    CEntity* other = (CEntity*)entityValue;
    char* points = (char*)pointsValue;
    char* bike = (char*)this;
    unsigned otherType = other->m_typeStatus & 7;
    if ((m_typeStatus >> 3) != 2)
        bike[0x42b] |= 1;
    CColModel* col = (CColModel*)(GetColModel());
    char* data = (*(char**)&col->m_pColData);
    float* ratios = (float*)(bike + 0x710);
    float previous[4];
    memcpy(previous, ratios, sizeof previous);
    if (m_physicalFlags & 0x9000 || otherType == 3)
        data[6] = 0;
    if (!other->m_matrix) {
        other->AllocateMatrix();
        other->m_placement.UpdateMatrix(other->m_matrix);
    }
    char* otherCol = other->GetColModel();
    char* wheelPoints = bike + 0x660;
    int count = ProcessColModels_417140(m_matrix, ((char*)col), other->m_matrix, otherCol, points,
                                        wheelPoints, ratios, false);
    CPed* rider = this->m_driver;
    if (rider && bike[0x7b6]) {
        char* riderCol = rider->GetColModel();
        gBikeRiderCollisionInit_ca8890 |= 1;
        if (!(*(char**)(riderCol + 0x2c))[6]) {
            CMatrix riderMatrix;
            riderMatrix.Func_5b2440(m_matrix);
            char* model = ((char*)gModelInfos[m_modelIndex]);
            CVector* dummy = *(CVector**)(model + 0x5c);
            if (*(int*)(model + 0x3c) != 5)
                dummy += 4;
            CVector shift;
            Multiply3x3_MV(&shift, m_matrix, dummy);
            riderMatrix.pos = riderMatrix.pos + shift;
            if (!other->m_matrix) {
                other->AllocateMatrix();
                other->m_placement.UpdateMatrix(other->m_matrix);
            }
            int hits = ProcessColModels_417140(&riderMatrix, rider->GetColModel(), other->m_matrix,
                                               other->GetColModel(), &gBikeRiderCollisionPoints_ca8310[0][0], 0, 0, false);
            if (hits > 0 && bike[0x7b6] == 1)
                bike[0x7b6] = 0;
            else {
                for (int i = 0; i < hits && count < 31; ++i) {
                    char* hit = gBikeRiderCollisionPoints_ca8310[i];
                    if (hit[0x21]) {
                        ((CColPoint*)(points + count * 0x2c))->Assign((CColPoint*)hit);
                        ++count;
                    }
                }
            }
            riderMatrix.Func_5b1130();
        }
    }

    int wheelHits = 0;
    if (!data[6])
        data[6] = 4;
    else {
        for (int wheel = 0; wheel < 4; ++wheel) {
            if (!(ratios[wheel] < 1.0f && ratios[wheel] < previous[wheel]))
                continue;
            ++wheelHits;
            char* point = wheelPoints + wheel * 0x2c;
            bike[0x574 + wheel] = point[0x25];
            if (otherType == 2 || otherType == 4) {
                CEntity** contact = (CEntity**)(bike + 0x7c0 + wheel * 4);
                *contact = other;
                other->RegisterReference((void**)contact);
                *(CVector*)(bike + 0x7d0 + wheel * 0xc) = *(CVector*)point - *other->GetPosition();
                if (otherType == 2)
                    bike[0x574 + wheel] = ((char*)other)[0x574 + wheel];
            }
            bike[0xba] = point[0x23];
            if (otherType == 1) {
                this->field_48c = other;
                m_flags = (m_flags & ~0xc0000000) | (other->m_flags & 0xc0000000);
            }
        }
    }
    if (count > 0 || wheelHits > 0) {
        AddCollidedEntity(other);
        if (otherType != 1)
            ((CPhysical*)other)->AddCollidedEntity(this);
        if (count > 0 && (otherType == 1 || (otherType == 4 && (((CPhysical*)other)->m_physicalFlags & 4))))
            m_flags |= 0x1000;
    }
    return count;
}

extern char gHandling_caca24[][0xe0];          // 0xcaca24
extern char gBikeHandling_cb5964[][0x40];      // 0xcb5964
extern char gVehicleAnimGroups_bd4bac[][0x20]; // 0xbd4bac (group's bike animation ID)
extern unsigned gBikeFrameTime_c0fd74;         // 0xc0fd74
int BikeClumpNodes(void* clump, void* out);    // 0x4cf4a0
void* RwMalloc(unsigned size, int hint);       // 0x778660

struct BikeHandlingManager_6ee {
    void* FindBikeHandling(unsigned char id);
}; // 0x6f88f0
extern BikeHandlingManager_6ee gHandlingMgr; // 0xcaca10

struct BikeModelInfo_6ee {
    void ChooseColours(char*, char*, char*, char*, int);
}; // 0x4d2800
struct BikeAudio_6ee {
    void Initialise(void* vehicle);
}; // 0x503200
struct BikeAnimationInit_6ee {
    void Reset();
}; // 0x70a970

struct BikeCtor_6ee {
    void VehicleCtor(unsigned char createdBy); // 0x710170
    void VehicleSetModelIndex(int model);      // 0x710b50
    void SetUpSuspension();                    // 0x6e7210
};

#define BIKE_AT(type, offset) (*(type*)(bike + (offset)))

// 0x6ee0a0
CBike* CBike::Construct(int model, unsigned char createdBy) {
    ((BikeCtor_6ee*)this)->VehicleCtor(createdBy);
    char* bike = (char*)this;
    BIKE_AT(void**, 0) = gCBikeVtbl_8bc76c;
    (*(int*)&this->m_mLeanMatrixStorage[64]) = (*(int*)&this->m_mLeanMatrixStorage[68]) = 0;
    ((BikeAnimationInit_6ee*)(bike + 0x640))->Reset();
    char* modelInfo = ((char*)gModelInfos[model]);
    unsigned char handlingId = modelInfo[0x4a];
    if (*(int*)(modelInfo + 0x3c) == 9) {
        typedef int(__thiscall * GetGroup)(void*);
        int group = (*(GetGroup**)modelInfo)[14](modelInfo);
        int anim = *(int*)gVehicleAnimGroups_bd4bac[group];
        (*(int*)&this->pad_640) = anim >= 2 && anim <= 6 ? anim : 2;
    }
    this->m_fireTimer = 0.0f;
    this->m_nVehicleSubType = this->m_nVehicleType = 9;
    this->m_nBrakesOn = 0;
    (*(char*)&this->m_bikeFlags) = 0;
    ((BikeCtor_6ee*)this)->VehicleSetModelIndex(model);
    for (int i = 0; i < 10; ++i)
        BIKE_AT(void*, 0x5a0 + i * 4) = 0;
    BikeClumpNodes(this->m_rwObject, bike + 0x5a0);
    char* handling = gHandling_caca24[handlingId];
    (*(char**)&this->m_pHandlingData) = handling;
    (*(char**)&this->m_bikeHandling) = gBikeHandling_cb5964[handlingId];
    this->m_nHandlingFlags = *(unsigned*)(handling + 0xd0);
    this->m_pFlyingHandlingData = gHandlingMgr.FindBikeHandling(handlingId);
    (*(float*)&this->pad_740) = 20.0f;
    ((BikeModelInfo_6ee*)modelInfo)->ChooseColours(bike + 0x434, bike + 0x435, bike + 0x436, bike + 0x437, 1);
    this->m_fSwingArmLength = this->m_fForkYOffset = this->m_fForkZOffset = 0.0f;
    float steeringAngle = (float)(*(float*)(modelInfo + 0x58) * 3.1415927410125732 / 180.0);
    this->m_fSteerAngleTan = tanf(steeringAngle);
    (*(short*)&this->pad_7b4) = 0;
    this->m_mass = *(float*)(handling + 4);
    this->m_turnMass = *(float*)(handling + 0xc);
    this->m_centreOfMass = *(float*)(handling + 0x14);
    this->m_centreOfMassY = *(float*)(handling + 0x18);
    this->m_centreOfMassZ = 0.1f;
    float drag = *(float*)(handling + 0x10);
    this->m_airResistance = drag > 0.01f ? (float)(drag * 0.5 / 1000.0) : drag;
    this->m_elasticity = 0.05f;
    (*(float*)&this->m_buoyancyConstant) = *(float*)(handling + 0x24);
    (*(float*)&this->m_fireDamageEntity) = (*(float*)&this->m_pWhoInstalledBombOnMe) = 0.0f;
    (*(int*)&this->m_steerAngle) = (*(int*)&this->m_gasPedal) = (*(int*)&this->m_brakePedal) = 0;
    (*(int*)&this->m_GasPedalAudioRevs) = 0;
    this->m_burnout = 1.0f;
    this->m_fBrakingSlide = this->m_PrevSpeed = 0.0f;
    for (int i = 0; i < 2; ++i) {
        BIKE_AT(float, 0x750 + i * 4) = BIKE_AT(float, 0x758 + i * 4) = BIKE_AT(float, 0x744 + i * 4) = 0.0f;
        BIKE_AT(int, 0x80c + i * 4) = 0;
        BIKE_AT(char, 0x74c + i) = BIKE_AT(char, 0x74e + i) = BIKE_AT(char, 0x65c + i) = 0;
    }
    for (int i = 0; i < 4; ++i) {
        BIKE_AT(float, 0x710 + 4 * i) = BIKE_AT(float, 0x720 + 4 * i) = 1.0f;
        BIKE_AT(float, 0x730 + 4 * i) = 0.0f;
        BIKE_AT(void*, 0x7c0 + 4 * i) = 0;
        for (int axis = 0; axis < 3; ++axis)
            BIKE_AT(float, 0x7d0 + 12 * i + 4 * axis) = 0.0f;
    }
    (*(short*)&this->m_nNoOfContactWheels) = 0;
    (*(float*)&this->pad_790) = 0.0f;
    (*(char*)&this->m_previousRearWheelContact) = 0;
    this->m_gripScale = 1.0f;
    char* col = *(char**)(modelInfo + 0x14);
    char* colData = *(char**)(col + 0x2c);
    char*& lines = *(char**)(colData + 0x10);
    const float uninitialisedLine = 99999.9921875f;
    if (!lines) {
        colData[6] = 4;
        lines = (char*)RwMalloc(0x80, 0);
        *(float*)(lines + 0x28) = uninitialisedLine;
    }
    *(float*)(lines + 8) = uninitialisedLine;
    ((BikeCtor_6ee*)this)->SetUpSuspension();
    (*(short*)&this->m_autoPilot.m_nCarMission) = 0;
    this->m_autoPilot.m_nCarCtrlFlags &= 0xfb;
    (*(char*)&this->m_vehicleFlagBytes[1]) &= 0xf0;
    (*(unsigned int*)&this->m_autoPilot.m_nTimeToStartMission) = gBikeFrameTime_c0fd74;
    (*(char*)&this->m_typeStatus) = ((*(char*)&this->m_typeStatus) & 7) | 0x10;
    (*(char*)&this->m_nNumPassengers) = (*(char*)&this->m_bLeanMatrixCalculated) = 0;
    ((CMatrix*)(bike + 0x5cc))->Func_5b1e10((*(CMatrix**)&this->m_matrix));
    this->m_previousMoveSpeed.x = this->m_previousMoveSpeed.y = this->m_previousMoveSpeed.z = 0.0f;
    ((BikeAudio_6ee*)(bike + 0x138))->Initialise(this);
    return this;
}

#undef BIKE_AT

extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);
void UpdateSimpleBikeAI(CVehicle* vehicle); // 0x41ea40
void MoveSimpleBike(CVehicle* vehicle);     // 0x438c50
void DriveBikeAI(CVehicle* vehicle);        // 0x43a050
extern char g_9f50c0[16];                   // 0x9f50c0
extern float gTimeStep;                     // 0xc0fd50
struct BikeTransmission_6eb {
    void CalcGear(float speed, unsigned char& gear);
}; // 0x70a320
struct BikeVehicle_6eb {
    float WheelRotation(int type, CVector* forward, CVector* speed, float radius); // 0x70b200
};

// 0x6eb3b0
bool CBike::ProcessAI(int* flags) {
    CVehicle* vehicle = (CVehicle*)this;
    char* model = ((char*)gModelInfos[vehicle->m_modelIndex]);
    unsigned char& input = (*(unsigned char*)&this->m_nVehicleUpperFlags);
    unsigned char& bikeFlags = this->m_bikeFlags;
    float& gas = this->m_gasPedal;
    float& brake = this->m_brakePedal;
    int& hazardTimer = this->m_hornTimer;
    this->m_autoPilot.m_nCarCtrlFlags &= 0xfc;
    int recording = this->m_autoPilot.m_vehicleRecordingId;
    if (recording >= 0 && !g_9f50c0[recording]) {
        *flags += 2;
        return false;
    }
    unsigned status = m_typeStatus >> 3;
    switch (status) {
        case 0:
            gta_missing_at(0x6eb3b0, "bike player input");
            break;
        case 1:
            *flags += 2;
            break;
        case 2: {
            UpdateSimpleBikeAI(vehicle);
            vehicle->CPhysical::ProcessControl();
            MoveSimpleBike(vehicle);
            (*(char*)&this->m_previousRearWheelContact) = (*(char*)&this->m_rearWheelContact);
            (*(short*)&this->m_nNoOfContactWheels) = 0x202;
            BikeTransmission_6eb* transmission = (BikeTransmission_6eb*)(((char*)m_pHandlingData) + 0x2c);
            transmission->CalcGear((float)(this->m_autoPilot.m_speed / 50.0), this->m_currentGear);
            for (int i = 0; i < 2; ++i) {
                float step = gTimeStep;
                float radius = (float)(*(float*)(model + 0x40 + i * 4) * 0.5);
                float rotation = ((BikeVehicle_6eb*)this)->WheelRotation(0, &vehicle->m_matrix->up, &m_vecMoveSpeed, radius);
                m_wheelRotation[i] += rotation * step;
            }
            if (this->m_autoPilot.m_nCarCtrlFlags & 3)
                vehicle->PlayCarHorn();
            if (hazardTimer)
                --hazardTimer;
            this->m_vehicleFlagBytes[3] &= 0xde;
            bikeFlags &= 0x7f;
            break;
        }
        case 3:
        case 12:
            UpdateSimpleBikeAI(vehicle);
            DriveBikeAI(vehicle);
            if (this->m_autoPilot.m_nCarCtrlFlags & 3)
                vehicle->PlayCarHorn();
            *flags += 2;
            bikeFlags &= 0x7f;
            if (!(this->m_vehicleFlagBytes[2] & 8)) {
                bikeFlags &= 0xf7;
                break;
            }
            input |= 0x20;
            gas = 0.0f;
            brake = 1.0f;
            break;
        case 4: {
            brake = 0.0f;
            CVector& speed = m_vecMoveSpeed;
            if (speed.MagnitudeSqrInline() < 0.01f || (bikeFlags & 0x10))
                input |= 0x20;
            else
                input &= ~0x20;
            gas = 0.0f;
            hazardTimer = 0;
            bool immobile = (this->m_vehicleFlagBytes[2] & 8) != 0;
            if (((*(void**)&this->m_driver) || (*(void**)&this->m_passengers[0]) || immobile) && !(bikeFlags & 0x10))
                *flags += 2;
            bikeFlags &= 0x7f;
            (*(float*)&this->pad_650[4]) = (*(float*)&this->pad_650[8]) = 0.0f;
            if (immobile) {
                input |= 0x20;
                gas = 0.0f;
                brake = 1.0f;
            }
            break;
        }
        case 5:
            input |= 0x20;
            bikeFlags &= 0x7f;
            brake = 0.05f;
            hazardTimer = 0;
            this->m_steerAngle = gas = 0.0f;
            (*(float*)&this->pad_650[4]) = (*(float*)&this->pad_650[8]) = 0.0f;
            break;
        case 9:
            if (m_vecMoveSpeed.MagnitudeSqrInline() >= 0.01f) {
                input &= ~0x20;
                brake = 0.0f;
            } else {
                input |= 0x20;
                brake = 1.0f;
            }
            this->m_steerAngle = gas = 0.0f;
            hazardTimer = 0;
            *flags += 2;
            bikeFlags &= 0x7f;
            break;
    }
    return true;
}

// the rider's pad (0x550530, unit_5483f0.cpp): stick, pedal and button readers
CPad* GetPad(int i); // 0x550530
struct BikePlayer_6ec {
    void Func_6290b0();
}; // 0x6290b0
BikePlayer_6ec* FindPlayerPed(int player); // 0x560ee0
extern char g_bfc063;                      // 0xbfc063
extern char g_cb92d2;                      // 0xcb92d2
extern int gBikeMouseSteer_cb92d4;         // 0xcb92d4 2 while the mouse steers
extern float g_c007c4;                     // 0xc007c4 (mouse x)
extern float g_c007c8;                     // 0xc007c8 (mouse y)
extern float gBikeSteerSquared_ca8894;     // 0xca8894
extern int gGameLogicState;                // 0x9e2358
extern unsigned gTimeInMs_6ec;             // 0xc0fd74
extern float gBikeSpeedLimit_8bc5e0;       // 0x8bc5e0
extern double gBikeSpeedLimit_8bc5d8;      // 0x8bc5d8
extern double gBikeMouseScale_8bc5f0;      // 0x8bc5f0

#define PAD_SHORT(pad, offset) (*(short*)((char*)(pad) + (offset)))

// the player's pad into steering (+0x58c), lean (+0x650), gas / brake and handbrake
// 0x6ecef0
void CBike::ProcessControlInputs(int a0) {
    unsigned char padIndex = (unsigned char)a0;
    CVector& speed = m_vecMoveSpeed;
    unsigned char& input = (*(unsigned char*)&this->m_nVehicleUpperFlags);
    float& steer = (*(float*)&this->pad_580[12]);
    float& lean = (*(float*)&this->pad_650[0]);
    float& gas = this->m_gasPedal;
    float& brake = this->m_brakePedal;
    float forward = m_matrix->up.y * speed.y + m_matrix->up.x * speed.x + m_matrix->up.z * speed.z;
    if (GetPad(padIndex)->Func_550ae0())
        input |= 0x20;
    else
        input ^= (((GetPad(padIndex)->Func_550a50() != 0) << 5) ^ input) & 0x20;

    if (g_bfc063 && g_cb92d2) {
        GetPad(padIndex);
        bool mouse = true;
        if (g_c007c4 == 0.0f && (GetPad(padIndex), g_c007c8 == 0.0f)) {
            if (!(0.0f < fabsf(steer)) || gBikeMouseSteer_cb92d4 != 2 ||
                GetPad(padIndex)->Func_550550() || GetPad(padIndex)->Func_550590()) {
                if (!GetPad(padIndex)->Func_550550() && !GetPad(padIndex)->Func_550590() &&
                    gBikeMouseSteer_cb92d4 == 2)
                    goto clamp;
                mouse = false;
            }
        }
        if (mouse) {
            gBikeMouseSteer_cb92d4 = 2;
            if (!PAD_SHORT(GetPad(padIndex), 0x2c)) {
                GetPad(padIndex);
                steer = (float)(steer - g_c007c4 * gBikeMouseScale_8bc5f0);
                GetPad(padIndex);
                lean = (float)(lean - g_c007c8 * gBikeMouseScale_8bc5f0);
            }
            if (fabsf(steer) < 0.35f || PAD_SHORT(GetPad(padIndex), 0x2c))
                steer *= (float)pow((double)0.98f, (double)gTimeStep);
            if (fabsf(lean) < 0.35f || PAD_SHORT(GetPad(padIndex), 0x2c))
                lean *= (float)pow((double)0.98f, (double)gTimeStep);
            goto clamp;
        }
        gBikeMouseSteer_cb92d4 = 0;
    }
    {
        float step = gTimeStep;
        steer = (float)((-GetPad(padIndex)->Func_550550() / 128.0 - steer) * 0.2f * step + steer);
        step = gTimeStep;
        lean = (float)((-GetPad(padIndex)->Func_550590() / 128.0 - lean) * 0.2f * step + lean);
    }
clamp:
    if (steer <= -1.0f)
        steer = -1.0f;
    else if (steer >= 1.0f)
        steer = 1.0f;
    if (lean <= -1.0f)
        lean = -1.0f;
    else if (lean >= 1.0f)
        lean = 1.0f;

    float pedal = (float)((GetPad(padIndex)->GetAccelerate() - GetPad(padIndex)->GetBrake()) / 255.0);
    float absForward = forward < 0.0f ? -forward : forward;
    if (absForward < 0.01f) {
        if (GetPad(padIndex)->GetAccelerate() > 150.0 && GetPad(padIndex)->GetBrake() > 150.0 &&
            this->m_nVehicleSubType != 10) {
            gas = (float)(GetPad(padIndex)->GetAccelerate() / 255.0);
            brake = (float)(GetPad(padIndex)->GetBrake() / 255.0);
            this->m_nBrakesOn = 1;
        } else {
            gas = pedal;
            brake = 0.0f;
        }
    } else if (forward < 0.0f ? pedal >= 0.0f : pedal < 0.0f) {
        gas = 0.0f;
        brake = forward < 0.0f ? pedal : -pedal;
    } else {
        gas = pedal;
        brake = 0.0f;
    }

    gBikeSteerSquared_ca8894 = steer >= 0.0f ? steer * steer : -steer * steer;
    int recording = this->m_autoPilot.m_vehicleRecordingId;
    if (recording < 0 || g_9f50c0[recording])
        this->m_steerAngle = (float)(*(float*)(((char*)m_pHandlingData) + 0xa0) * 3.1415927410125732 /
                                     180.0 * gBikeSteerSquared_ca8894);
    if (this->m_vehicleFlagBytes[1] & 0x10) {
        if ((gTimeInMs_6ec & 0x3c00) < 0x3000)
            gas = 1.0f;
        if ((unsigned char)((gTimeInMs_6ec >> 10) + 6 & 0xf) < 0xc)
            brake = 0.0f;
        input &= ~0x20;
        if (gTimeInMs_6ec & 0x800)
            this->m_steerAngle = (float)(this->m_steerAngle + 0.08f);
        else
            this->m_steerAngle = (float)(this->m_steerAngle - 0.03f);
    }
    if (PAD_SHORT(GetPad(0), 0x10e) && gGameLogicState != 2) {
        input |= 0x20;
        brake = 1.0f;
        gas = 0.0f;
        FindPlayerPed(-1)->Func_6290b0();
        float magnitude = sqrtf(speed.MagnitudeSqrInline());
        if (magnitude > gBikeSpeedLimit_8bc5e0) {
            float scale = (float)(gBikeSpeedLimit_8bc5d8 / magnitude);
            speed.x = scale * speed.x;
            speed.y = speed.y * scale;
            speed.z = scale * speed.z;
        }
    }
}

#undef PAD_SHORT

class CTypedBulkCall_43bee0 {
public:
    void Call(float, float, float); // 0x43bee0
};
void TypedBulkCall_57c410(int*); // 0x57c410
void TypedBulkCall_57c480(int*); // 0x57c480

// 0x6ebac0
void CBike::Teleport(float x, float y, float z, char param_5) {
    // the draft moves the coordinates as raw dwords
    unsigned int param_2 = *(unsigned int*)&x;
    unsigned int param_3 = *(unsigned int*)&y;
    unsigned int param_4 = *(unsigned int*)&z;
    int param_1 = (intptr_t)this;
    TypedBulkCall_57c480((int*)((int*)param_1));
    if ((*(int*)&this->m_matrix) == 0) {
        (*(unsigned int*)&this->m_placement.x) = param_2;
        (*(unsigned int*)&this->m_placement.y) = param_3;
        (*(unsigned int*)&this->m_placement.z) = param_4;
    } else {
        *(unsigned int*)((*(int*)&this->m_matrix) + 0x30) = param_2;
        *(unsigned int*)((*(int*)&this->m_matrix) + 0x34) = param_3;
        *(unsigned int*)((*(int*)&this->m_matrix) + 0x38) = param_4;
    }
    if (param_5 != '\0') {
        ((CTypedBulkCall_43bee0*)(param_1))->Call(0.0f, 0.0f, 0.0f);
    }
    (*(unsigned int*)&this->m_moveSpeed[0]) = 0;
    (*(unsigned int*)&this->m_moveSpeed[1]) = 0;
    (*(unsigned int*)&this->m_moveSpeed[2]) = 0;
    (*(unsigned int*)&this->m_turnSpeed[0]) = 0;
    (*(unsigned int*)&this->m_turnSpeed[1]) = 0;
    (*(unsigned int*)&this->m_turnSpeed[2]) = 0;
    (*(unsigned int*)&this->m_wheelRotation[0]) = 0;
    (*(unsigned int*)&this->m_wheelRotation[1]) = 0;
    (*(unsigned int*)&this->m_wheelState[0]) = 0;
    (*(unsigned int*)&this->m_wheelState[1]) = 0;
    (*(unsigned int*)&this->m_suspensionCompression[0]) = 0x3f800000;
    (*(unsigned int*)&this->m_suspensionCompression[1]) = 0x3f800000;
    (*(unsigned int*)&this->m_suspensionCompression[2]) = 0x3f800000;
    (*(unsigned int*)&this->m_suspensionCompression[3]) = 0x3f800000;
    (*(unsigned int*)&this->m_contactTime[0]) = 0;
    (*(unsigned int*)&this->m_contactTime[1]) = 0;
    (*(unsigned int*)&this->m_contactTime[2]) = 0;
    (*(unsigned int*)&this->m_contactTime[3]) = 0;
    TypedBulkCall_57c410((int*)((int*)param_1));
    return;
}

void LayoutBulkCall_6e5ab0(void*, void*, void*, void*, int); // 0x6e5ab0

// Field offsets follow the original object layout.
class CLayoutBulkView_6eb39e {
public:
    void Func_6ee060(void* param_2, int unused0);
};

// 0x6ee060
void CLayoutBulkView_6eb39e::Func_6ee060(void* param_2, int unused0) {
    void* param_1 = (void*)this;
    if (((*(unsigned int*)((intptr_t)param_1 + 0x1c) & 0x20000) == 0) ||
        ((*(unsigned char*)((intptr_t)param_1 + 0x36) & 0xf8) == 0)) {
        LayoutBulkCall_6e5ab0((void*)(param_2), (void*)(param_1), (void*)((void*)((intptr_t)param_1 + 0x640)), (void*)(*(void**)((intptr_t)param_1 + 0x63c)), (int)(0));
    }
    return;
}

// Drafts (haiku workflow): raw-offset access through `this`, callee conventions not verified yet.
template <class T>
static inline T& At_6eb(void* base, int off) { return *(T*)((char*)base + off); }

extern double g_8a2558;                   // 0x8a2558
extern float g_8a2290;                    // 0x8a2290
extern float g_8a1dc8;                    // 0x8a1dc8
extern float g_94a558;                    // 0x94a558
extern char g_bfc448[];                   // 0xbfc448
void Func_766980(void* clump, int flags); // 0x766980
struct CCamShake_6eb {
    void CamShake(float strength, float x, float y, float z);
}; // 0x517080 (the camera object at 0xbfc448; ret 0x10)
void Func_4408d0(void* v, int a); // 0x4408d0
void Func_425790(void* v);        // 0x425790
struct CBikeAudio_6eb {
    void AddAudioEvent(int ev, float a);
}; // 0x501ec0 (the audio entity at +0x138; ret 8)
struct CEventKnockOff_6eb { // CEventKnockOffBike (0x4b7600) as raw storage
    void Ctor_4b7600(void* by, CVector* speed, CVector* dir, float a, float b, int weapon, int c, int d, int e,
                     int f, int g); // 0x4b7600 (ret 0x2c)
    void Dtor_4b7760();             // 0x4b7760
    char data[0x3c];
};
struct CEventGroup_6eb {
    void Add(void* ev, bool unused);
}; // 0x4b2b30 (ret 8)
float Func_854350();                                                                                // 0x854350
float Func_854480();                                                                                // 0x854480
float Func_8545b0();                                                                                // 0x8545b0
float RandomFloat(float lo, float hi);                                                              // 0x41cc40
void AddExplosion(int a, int b, int type, float x, float y, float z, int c, int d, float e, int f); // 0x769940
void Func_74b5d0(void* b, int a);                                                                   // 0x74b5d0 (unverified)

// thiscall helpers of other classes, called on the bike (this is passed in ecx)
struct CBikeCalls_6eb {
    void Func_70bd20();                                                           // 0x70bd20
    void Func_70c480(int a);                                                      // 0x70c480
    void Func_5539e0(float x, float y, float z);                                  // 0x5539e0 (ApplyMoveForce)
    void Func_553a40(float fx, float fy, float fz, float px, float py, float pz); // 0x553a40 (ApplyTurnForce)
};

// 0x6ed600
void CBike::BlowUpCar(int a0, int a1) {
    char* b = (char*)this;
    if ((At_6eb<unsigned char>(b, 0x42a) & 0x20) == 0) return;
    At_6eb<unsigned>(b, 0x40) |= 0x20000000;
    At_6eb<float>(b, 0x4c) += (float)g_8a2558;
    At_6eb<unsigned char>(b, 0x36) = (At_6eb<unsigned char>(b, 0x36) & 7) | 0x28;
    Func_766980(At_6eb<void*>(b, 0x18), 0x4000);
    int iVar3 = At_6eb<int>(b, 0x14);
    At_6eb<unsigned>(b, 0x4c0) = 0;
    At_6eb<unsigned short>(b, 0x4de) = 0;
    char* p = iVar3 != 0 ? (char*)(iVar3 + 0x30) : b + 4;
    ((CCamShake_6eb*)g_bfc448)->CamShake(g_8a2290, At_6eb<float>(p, 0), At_6eb<float>(p, 4), At_6eb<float>(p, 8));
    ((CBikeCalls_6eb*)this)->Func_70bd20();
    At_6eb<unsigned char>(b, 0x4a8) &= 0xe7;
    At_6eb<unsigned char>(b, 0x428) &= 0xaf;
    ((CBikeCalls_6eb*)this)->Func_70c480(0);
    p = At_6eb<int>(b, 0x14) != 0 ? (char*)(At_6eb<int>(b, 0x14) + 0x30) : b + 4;
    AddExplosion(a0, a1, 4, At_6eb<float>(p, 0), At_6eb<float>(p, 4), At_6eb<float>(p, 8), 0, 1, g_8a1dc8, a1);
    Func_4408d0(this, 0);
}

// 0x6ed710
// shortcut: the original's EH frame and its two local event objects (local_a0, local_64) are not modelled,
// and the speed test before the wheel impulse (__CIsqrt, 0x94a55c / 0x94a560) is not written yet
bool CBike::BurstTyre(int a0, int a1) {
    char* b = (char*)this;
    if ((At_6eb<unsigned char>(b, 0x42b) & 0x80) != 0 || (At_6eb<unsigned>(b, 0x40) & 0x20000000) != 0) return false;
    unsigned wheel = (unsigned char)a0;
    if (wheel == 0xd) wheel = 0;
    else if (wheel == 0xf) wheel = 1;
    bool result = false;
    if (At_6eb<char>(b, 0x65c + wheel) == 0) {
        At_6eb<char>(b, 0x65c + wheel) = 1;
        ((CBikeAudio_6eb*)(b + 0x138))->AddAudioEvent(0x5a, 0.0f);
        if ((At_6eb<unsigned char>(b, 0x36) & 0xf8) == 0x10) Func_425790(this);
        if (a1 != 0) {
            float* m = At_6eb<float*>(b, 0x14);
            float f = RandomFloat(-g_94a558, g_94a558);
            float fx = f * At_6eb<float>(b, 0x8c);
            ((CBikeCalls_6eb*)this)->Func_5539e0(fx * m[0], m[1] * fx, fx * m[2]);
            f = RandomFloat(-g_94a558, g_94a558);
            fx = f * At_6eb<float>(b, 0x90);
            ((CBikeCalls_6eb*)this)->Func_553a40(fx * m[0], m[1] * fx, fx * m[2], m[4], m[5], m[6]);
        }
        result = true;
    }
    if (At_6eb<int>(b, 0x460) != 0) {
        if (wheel == 0) {
            if (1.0f <= At_6eb<float>(b, 0x720) && 1.0f <= At_6eb<float>(b, 0x724)) return result;
        } else {
            if (1.0f <= At_6eb<float>(b, 0x728) && 1.0f <= At_6eb<float>(b, 0x72c)) return result;
        }
        // draft: the sqrt test and the wheel 0 / wheel 1 bodies below are the original's, not checked
        if (wheel == 0) {
            CEventKnockOff_6eb ev;
            ev.Ctor_4b7600(this, (CVector*)(b + 0x44), (CVector*)(b + 0xe0), 0.0f, 0.0f, 0x31, 0, 0, 0, 1, 0);
            ((CEventGroup_6eb*)(*(char**)(At_6eb<char*>(b, 0x460) + 0x47c) + 0x68))->Add(&ev, false);
            if (At_6eb<int>(b, 0x464) != 0) {
                CEventKnockOff_6eb ev2;
                ev2.Ctor_4b7600(this, (CVector*)(b + 0x44), (CVector*)(b + 0xe0), 0.0f, 0.0f, 0x31, 0, 0, 0, 0, 0);
                ((CEventGroup_6eb*)(*(char**)(At_6eb<char*>(b, 0x464) + 0x47c) + 0x68))->Add(&ev2, false);
                ev2.Dtor_4b7760();
            }
            ev.Dtor_4b7760();
            return result;
        }
        float* m = At_6eb<float*>(b, 0x14);
        float f = (g_94a558 + g_94a558) * At_6eb<float>(b, 0x90);
        ((CBikeCalls_6eb*)this)->Func_553a40(f * m[0], m[1] * f, f * m[2], m[4], m[5], m[6]);
    }
    return result;
}

extern double g_8a30c0; // 0x8a30c0 (lerp factor)
extern double g_8a1dd0; // 0x8a1dd0 (half)
extern float g_c0fd50;  // 0xc0fd50 (time step)
extern float g_94a574;  // 0x94a574
extern float g_8bc5d4;  // 0x8bc5d4
extern double g_8a1f60; // 0x8a1f60
extern double g_8a17c8; // 0x8a17c8
// thiscall members of CVehicle called on the bike (Vehicle.cpp has them under these class names)
struct CVehicleWheelEffects_718 {
    int Update(int surface, int damage, float contact, float speed, void* point, CVector* position, float,
               int wheel, int state, char* flags, int effects); // 0x718b30
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x12c];
    float field_12c; // +0x12c
    char pad_130[0x380];
    float field_4b0; // +0x4b0
};
struct CVehicleExhaust_718 {
    void Func_718490();
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x12c];
    float field_12c; // +0x12c
    char pad_130[0x254];
    char* field_384; // +0x384
    char pad_388[0x114];
    float field_49c; // +0x49c
    char pad_4a0[0xf4];
    int field_594; // +0x594
}; // 0x718490
struct CVehicle_70cb {
    void Func_70cc20();
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x18];
    void* field_18; // +0x18
    char pad_1c[0x368];
    char* field_384; // +0x384
    char pad_388[0x138];
    float field_4c0; // +0x4c0
    char pad_4c4[0xb4];
    CFxSystem* field_578; // +0x578
    char pad_57c[0x18];
    int field_594; // +0x594
}; // 0x70cc20
struct CVehicle_70bb {
    float Func_70b200(int type, CVector* a, CVector* b, float c);
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x14];
    char* field_14; // +0x14
    void* field_18; // +0x18
    char pad_1c[0x444];
    char* field_460; // +0x460
}; // 0x70b200
void RegisterCorona(unsigned id, void* entity, unsigned char r, unsigned char g, unsigned char b, unsigned char a,
                    CVector* pos, float size, float farClip, unsigned char texture, char flare, char reflection,
                    char checkObstacles, char unk, float angle, char longDistance, float nearClip,
                    char fadeState, float fadeSpeed, char onlyFromBelow, char reflectionDelay); // 0x7310c0
void AddLight(char type, float x, float y, float z, float dx, float dy, float dz, float range, float r, float g,
              float b, char fog, char shadows, void* entity); // 0x73f180
extern float g_c0f6e4;                                        // 0xc0f6e4 (the siren lights' brightness, / 10 * 255 below)
extern float g_8bc5e0;                                        // 0x8bc5e0 0.28
extern float g_8bc6b0;                                        // 0x8bc6b0 0.6
extern float g_8bc730;                                        // 0x8bc730 0.3
extern float g_8bc8f0;                                        // 0x8bc8f0 -0.28
extern float g_8a3120;                                        // 0x8a3120 30
extern float g_8bc6bc;                                        // 0x8bc6bc 1.5
extern float g_8a1bc4;                                        // 0x8a1bc4 40
extern float g_8bc6a0;                                        // 0x8bc6a0 10

// the bike before drawing: suspension heights, wheel effects (0x718b30), lean matrix, exhaust (0x718490),
// model 0x20b's siren coronas and light, lights and shadow, the wheel spins, then the frames: forks steered
// about the steering axis (a quaternion), rear forks / swing arm, wheels, mudguard and the chassis leaned
// 0x6ebbd0
void CBike::PreRender() {
    CVehicle::PreRender();
    CColModel* colModel = (CColModel*)GetColModel();
    CColData* colData = colModel->m_pColData;
    CColLine* lines = colData->m_pLines;
    if (m_vehicleFlagBytes[3] & 1) {
        DoBurstAndSoftGroundRatios();
        float a = 1.0f - m_springLength[0] / m_lineLength[0];
        float lo = m_suspensionCompression[0] <= m_suspensionCompression[1] ? m_suspensionCompression[0] : m_suspensionCompression[1];
        a = (lo - a) / (1.0f - a);
        float target = lines[0].start.z;
        if (a > 0.0f)
            target -= m_springLength[0] * a;
        m_aWheelSuspensionHeights[0] = (float)((target - m_aWheelSuspensionHeights[0]) * g_8a30c0 + m_aWheelSuspensionHeights[0]);
        a = 1.0f - m_springLength[2] / m_lineLength[2];
        lo = m_suspensionCompression[2] <= m_suspensionCompression[3] ? m_suspensionCompression[2] : m_suspensionCompression[3];
        a = (lo - a) / (1.0f - a);
        target = lines[2].start.z;
        if (a > 0.0f)
            target -= m_springLength[2] * a;
        m_aWheelSuspensionHeights[1] = (float)((target - m_aWheelSuspensionHeights[1]) * g_8a30c0 + m_aWheelSuspensionHeights[1]);
    }
    unsigned char status = m_typeStatus >> 3;
    if (status == 3 || status == 0 || status == 1 || status == 2) {
        bool rearState2 = m_wheelState[1] == 2;
        float speed = sqrtf(m_vecMoveSpeed.z * m_vecMoveSpeed.z + m_vecMoveSpeed.x * m_vecMoveSpeed.x +
                            m_vecMoveSpeed.y * m_vecMoveSpeed.y);
        for (int wheel = 0; wheel < 2; wheel++) {
            int line; // the wheel's suspension line used: the second when only the first is compressed
            if (wheel == 0)
                line = (m_previousCompression[0] >= 1.0f && m_previousCompression[1] < 1.0f) ? 1 : 0;
            else
                line = (m_previousCompression[3] >= 1.0f && m_previousCompression[2] < 1.0f) ? 2 : 3;
            int effects = (wheel == 0 && !rearState2) ? 4 : 0;
            CColModel* wheelCol = (CColModel*)GetColModel();
            float side = (float)(wheelCol->m_vecMin.z * g_8a1f60 * (float)sin(m_leanAngle));
            CVector pos = m_wheelColPoints[line].point;
            pos.x = side * m_matrix->right.x + pos.x;
            pos.y = m_matrix->right.y * side + pos.y;
            pos.z = side * m_matrix->right.z + pos.z;
            if (m_bWheelBloody[wheel])
                effects++;
            if (m_bMoreSkidMarks[wheel])
                effects += 2;
            float leanSide = m_leanAngle <= 0.0f ? 1.0f : g_8a1dc8;
            ((CVehicleWheelEffects_718*)this)->Update(m_wheelState[wheel], m_wheelStatus[wheel], m_previousCompression[line], speed, &m_wheelColPoints[line], &pos, leanSide, wheel, m_wheelSurface[wheel], (char*)&m_bWheelBloody[wheel], effects);
        }
    }
    m_bLeanMatrixCalculated = 0;
    CalculateLeanMatrix();
    float fwdSpeed = (m_matrix->up.y * m_vecMoveSpeed.y + m_vecMoveSpeed.x * m_matrix->up.x + m_matrix->up.z * m_vecMoveSpeed.z) / g_94a574;
    if ((m_vehicleFlagBytes[0] & 0x10) && !(m_pHandling->m_nModelFlags & 0x1000) && fwdSpeed < g_8bc5d4 && !(m_vehicleFlagBytes[3] & 0x40))
        ((CVehicleExhaust_718*)this)->Func_718490();
    ((CVehicle_70cb*)this)->Func_70cc20();
    if (m_modelIndex == 0x20b && (m_vehicleLowerFlagBytes[1] & 0x80) && (m_vehicleFlagBytes[0] & 0x10) && !(m_physicalFlags & 0x20000000)) {
        // the siren: a red and a blue corona alternating every 0x100 ms, and a light mixing both
        CVector blueAt, redAt;
        blueAt.x = g_8bc5e0;
        blueAt.y = g_8bc6b0;
        blueAt.z = g_8bc730;
        redAt.x = g_8bc8f0;
        redAt.y = g_8bc6b0;
        redAt.z = g_8bc730;
        unsigned t = gTimeInMs_6ec & 0x1ff;
        unsigned char red, blue = 0xff;
        unsigned char level = (unsigned char)(int)(g_c0f6e4 / g_8a17c8 * 255.0);
        if (t < 0x100) {
            red = (unsigned char)t;
            blue -= red;
            // the corona ids are the bike's address plus 0x15 / 0x16, as in the original
            RegisterCorona((unsigned)this + 0x15, this, level, 0, 0, 0xff, &redAt, g_8a2290, g_8a1bc4, 0, 0, 0, 0, 0, 0.0f,
                           0, g_8bc6bc, 0, g_8a3120, 0, 1);
        } else {
            red = (unsigned char)-(int)t;
            blue -= red;
            RegisterCorona((unsigned)this + 0x16, this, 0, 0, level, 0xff, &blueAt, g_8a2290, g_8a1bc4, 0, 0, 0, 0, 0, 0.0f,
                           0, g_8bc6bc, 0, g_8a3120, 0, 1);
        }
        const CVector& p = *GetPosition();
        float lx = (float)(m_matrix->at.x * g_8a1dd0) + (p.x + m_matrix->up.x);
        float ly = (float)(m_matrix->at.y * g_8a1dd0) + (m_matrix->up.y + p.y);
        float lz = (float)(m_matrix->at.z * g_8a1dd0) + (m_matrix->up.z + p.z);
        AddLight(0, lx, ly, lz, 0.0f, 0.0f, 0.0f, g_8bc6a0, (float)(red * 0.0009765625), 0.0f, (float)(blue * 0.0009765625),
                 0, 1, 0);
    }
    DoVehicleLights(&GetLeanMatrix(), 4);
    Func_74b5d0(this, 1);

    CMatrix mat;
    mat.m_attached = 0; // the original's local starts detached (our CMatrix() leaves these unset)
    mat.m_ownsAttached = 0;
    CVehicleModelInfo* mi = (CVehicleModelInfo*)((char*)gModelInfos[m_modelIndex]);
    // the wheels' spin: the front wheel rolls along the steered direction, the rear along the bike's
    CVector steerDir, steerLocal;
    steerLocal.x = -(float)sin(m_steerAngle);
    steerLocal.y = (float)cos(m_steerAngle);
    steerLocal.z = 0.0f;
    Multiply3x3_MV(&steerDir, m_matrix, &steerLocal);
    CVector rearDir = m_matrix->up;
    CVector at, wheelSpeed;
    if (m_contactTime[0] > 0.0f || m_contactTime[1] > 0.0f) {
        at.x = 0.0f;
        at.y = (float)((lines[1].start.y + lines[0].start.y) * g_8a1dd0);
        float lo = m_previousCompression[1] < m_previousCompression[0] || m_previousCompression[1] == m_previousCompression[0]
                       ? m_previousCompression[1]
                       : m_previousCompression[0];
        at.z = lines[0].start.z - m_springLength[0] * lo - (float)(mi->m_fWheelSizeFront * g_8a1dd0);
        wheelSpeed = *GetSpeedAtPoint(&wheelSpeed, at);
        float spin = ((CVehicle_70bb*)this)->Func_70b200(0, &steerDir, &wheelSpeed, (float)(mi->m_fWheelSizeFront * g_8a1dd0));
        m_wheelSpeed[0] = spin;
        m_wheelRotation[0] = spin * g_c0fd50 + m_wheelRotation[0];
    }
    if (m_contactTime[2] > 0.0f || m_contactTime[3] > 0.0f) {
        at.x = 0.0f;
        at.y = (float)((lines[3].start.y + lines[2].start.y) * g_8a1dd0);
        float lo = m_previousCompression[3] < m_previousCompression[2] || m_previousCompression[3] == m_previousCompression[2]
                       ? m_previousCompression[3]
                       : m_previousCompression[2];
        at.z = lines[2].start.z - m_springLength[2] * lo - (float)(mi->m_fWheelSizeFront * g_8a1dd0); // sic: the front size
        wheelSpeed = *GetSpeedAtPoint(&wheelSpeed, at);
        float spin = ((CVehicle_70bb*)this)->Func_70b200(m_wheelState[1], &rearDir, &wheelSpeed, (float)(mi->m_fWheelSizeRear * g_8a1dd0));
        m_wheelSpeed[1] = spin;
        m_wheelRotation[1] = spin * g_c0fd50 + m_wheelRotation[1];
    }

    CVector saved;
    if (m_aBikeNodes[2]) {
        // front forks: turned about the steering axis (the model's steer angle from vertical) by the bar angle
        mat.Attach(m_aBikeNodes[2]->modelling, false);
        saved = mat.pos;
        float rwSteer[16];
        CMatrix steer;
        steer.m_attached = rwSteer;
        steer.m_ownsAttached = 0;
        steer.SetUnity();
        steer.UpdateRW();
        float c = (float)cos(mi->m_fBikeSteerAngle * 3.1415927410125732 / 180.0);
        float s = (float)sin(mi->m_fBikeSteerAngle * 3.1415927410125732 / 180.0);
        CVector axis;
        axis.x = 0.0f;
        axis.y = s;
        axis.z = -c;
        axis.Normalise();
        CQuaternion q;
        q.Set(&axis, -m_leanInput);
        q.Get(rwSteer);
        steer.Func_5b1db0();
        mat.SetUnity();
        mat = mat * steer;
        mat.pos.x += saved.x;
        mat.pos.y += saved.y;
        mat.pos.z += saved.z;
        mat.UpdateRW();
        if (m_aBikeNodes[7]) {
            // handlebars: steered with the forks unless the bike is wrecked (status 4 / 5 are, sic, the steered ones)
            mat.Attach(m_aBikeNodes[7]->modelling, false);
            saved = mat.pos;
            unsigned char st = m_typeStatus >> 3;
            if (st == 4 || st == 5) {
                mat.SetUnity();
                mat = mat * steer;
                mat.pos.x += saved.x;
                mat.pos.y += saved.y;
                mat.pos.z += saved.z;
            } else {
                mat.SetTranslate(mat.pos.x, mat.pos.y, mat.pos.z);
            }
            mat.UpdateRW();
        }
    }
    if (m_aBikeNodes[3]) {
        // rear forks (swing arm): pitched by the rear suspension
        float angle = (float)(asin((m_aWheelSuspensionHeights[1] - m_aWheelOrigHeights[1]) / m_fSwingArmLength) * -1.0);
        mat.Attach(m_aBikeNodes[3]->modelling, false);
        saved = mat.pos;
        mat.SetRotateXYZ(angle, 0.0f, 0.0f);
        mat.pos.x += saved.x;
        mat.pos.y += saved.y;
        mat.pos.z += saved.z;
        mat.UpdateRW();
    }
    // front wheel: on the forks (the offsets along the steering axis), spinning; a burst tyre wobbles
    mat.Attach(m_aBikeNodes[4]->modelling, false);
    saved = mat.pos;
    saved.z = m_aWheelSuspensionHeights[0] - m_fForkZOffset;
    saved.y = (float)((lines[1].start.y + lines[0].start.y) * g_8a1dd0) - m_fForkYOffset - (m_aWheelSuspensionHeights[0] - m_aWheelOrigHeights[0]) * m_fSteerAngleTan;
    if (m_wheelStatus[0] == 1)
        mat.SetRotateXYZ(m_wheelRotation[0], 0.0f, (float)((float)sin(m_wheelRotation[0]) * 0.05000000074505806));
    else
        mat.SetRotateX(m_wheelRotation[0]);
    mat.pos.x += saved.x;
    mat.pos.y += saved.y;
    mat.pos.z += saved.z;
    mat.UpdateRW();
    // mudguard: where the front wheel is, not turned
    mat.Attach(m_aBikeNodes[6]->modelling, false);
    mat.pos = saved;
    mat.UpdateRW();
    // rear wheel: spinning; a burst tyre wobbles
    mat.Attach(m_aBikeNodes[5]->modelling, false);
    saved = mat.pos;
    if (m_wheelStatus[1] == 1)
        mat.SetRotateXYZ(m_wheelRotation[1], 0.0f, (float)((float)sin(m_wheelRotation[1]) * 0.07000000029802322));
    else
        mat.SetRotateX(m_wheelRotation[1]);
    mat.pos.x += saved.x;
    mat.pos.y += saved.y;
    mat.pos.z += saved.z;
    mat.UpdateRW();
    if (m_aBikeNodes[1]) {
        // chassis: leaned, lowered by the lean
        mat.Attach(m_aBikeNodes[1]->modelling, false);
        saved = mat.pos;
        float c = (float)cos(m_leanAngle);
        saved.z = (float)(colModel->m_vecMin.z * 0.8999999761581421) * (1.0f - c);
        mat.SetRotateX((float)(fabs(m_leanAngle) * -0.05000000074505806));
        mat.Func_5b14e0(m_leanAngle);
        mat.pos.x += saved.x;
        mat.pos.y += saved.y;
        mat.pos.z += saved.z;
        mat.UpdateRW();
    }
}

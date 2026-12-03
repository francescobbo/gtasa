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
#include <math.h>
#include <string.h>

class CEntity;
bool ProcessVerticalLine(CVector* pos, float zStop, void* colPoint, CEntity** hit, bool buildings, bool vehicles,
                     bool peds, bool objects, bool dummies, bool a9, int* a10); // 0x5807f0 vertical line test
CVector* CrossProduct_6ed(CVector* out, const CVector* a, const CVector* b); // 0x5b3220
// the bike put on the ground: vertical line tests (5 above to 5 below) under its front (col max y) and
// rear (col min y) ends give the wheels' surfaces (+0x544 / +0x570), the touched entity (+0x48c, its
// +0x1c bits 30 / 31 copied) and heights; the matrix pitched to them, the position halfway plus the
// vtable's height above road (slot 53)
// 0x6edb00
void CBike::PlaceOnRoadProperly() {
    char* b = (char*)this;
    float front = *(float*)(GetColModel() + 0x10);
    float rear = -*(float*)(GetColModel() + 4);
    float* m = *(float**)(b + 0x14);
    CVector fwd = {m[4], m[5], m[6]};
    float* pos = m ? m + 12 : (float*)(b + 4);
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
        (*(CEntity **)&this->pad_48c[0]) = hit;
        unsigned hf = *(unsigned*)((char*)hit + 0x1c);
        *(unsigned*)(b + 0x1c) ^= (*(unsigned*)(b + 0x1c) ^ hf) & 0x40000000;
        *(unsigned*)(b + 0x1c) = (hf ^ *(unsigned*)(b + 0x1c)) & 0x7fffffff ^ hf;
    } else {
        fz = pos[2];
    }
    p.x = rx;
    p.y = ry;
    p.z = pos[2] + 5.0f;
    if (ProcessVerticalLine(&p, pos[2] - 5.0f, col, &hit, 1, 0, 0, 0, 0, 0, 0)) {
        rz = *(float*)(col + 8);
        (*(int*)&this->pad_519[87]) = *(unsigned char*)(col + 0x25);
        (*(CEntity **)&this->pad_48c[0]) = hit;
        unsigned hf = *(unsigned*)((char*)hit + 0x1c);
        *(unsigned*)(b + 0x1c) ^= (*(unsigned*)(b + 0x1c) ^ hf) & 0x40000000;
        *(unsigned*)(b + 0x1c) = (hf ^ *(unsigned*)(b + 0x1c)) & 0x7fffffff ^ hf;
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
    nz = (*(HeightAboveRoad*)(*(char**)b + 0xd4))(b) + nz;
    float* mm = *(float**)(b + 0x14);
    if (mm) {
        mm[12] = nx;
        mm[13] = ny;
        mm[14] = nz;
    } else {
        *(float*)(b + 4) = nx;
        *(float*)(b + 8) = ny;
        *(float*)(b + 0xc) = nz;
    }
}

// a seat-relative position on the bike in the world as if it stood upright: x along side =
// up x (0,0,1) (plus (col +0x14 - +0xc, i.e. box max z - max x, when positive) times at . side), y along up, z along
// side x up, all of seat - offset, then the bike's position (called from 0x674f20 with the
// entry-point offset and the seat position)
// 0x6ede90
CVector CBike::GetCorrectedWorldDoorPosition(CVector offset, CVector seat) {
    char* b = (char*)this;
    CMatrix* m = *(CMatrix**)(b + 0x14);
    CVector z;
    z.x = 0.0f;
    z.y = 0.0f;
    z.z = 1.0f;
    CVector side, upright;
    CrossProduct_6ed(&side, &m->up, &z);
    CrossProduct_6ed(&upright, &side, &((CMatrix*)*(CMatrix**)(b + 0x14))->up);
    m = *(CMatrix**)(b + 0x14);
    float k = m->at.y * side.y + m->at.x * side.x + m->at.z * side.z;
    char* col = GetColModel();
    float h = 0.0f;
    if (*(float*)(col + 0xc) < *(float*)(col + 0x14))
        h = *(float*)(col + 0x14) - *(float*)(col + 0xc);
    CVector out;
    out.x = 0.0f;
    out.y = 0.0f;
    out.z = 0.0f;
    float t = seat.y - offset.y;
    m = *(CMatrix**)(b + 0x14);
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
    m = *(CMatrix**)(b + 0x14);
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
extern void* gCBikeVtbl_8bc76c[]; // 0x8bc76c
extern char* gModelInfos[]; // 0xb12818

extern char* gRwEngineInstance; // 0xd23664
extern unsigned gBikeRenderTime_6ec; // 0xc0fd74

// 0x6eca70
void CBike::Render() {
    typedef int (__cdecl *RenderStateGet)(int, int*);
    typedef int (__cdecl *RenderStateSet)(int, int);
    int previous = 0;
    (*(RenderStateGet*)(gRwEngineInstance + 0x24))(0x1e, &previous);
    (*(RenderStateSet*)(gRwEngineInstance + 0x20))(0x1e, 1);
    char* bike = (char*)this;
    (*(unsigned int*)&this->m_nTimeTillWeNeedThisCar) = gBikeRenderTime_6ec + 3000;
    CBike* rendering = (CBike*)this;
    rendering->RenderWithDirt();
    if (bike[0x584] & 1) {
        rendering->CalculateLeanMatrix();
        rendering->RenderLights(0, (CMatrix*)(bike + 0x5cc), 1);
    }
    (*(RenderStateSet*)(gRwEngineInstance + 0x20))(0x1e, previous);
}

int ProcessColModels_417140(CMatrix* mA, char* cmA, CMatrix* mB, char* cmB, char* points,
                           char* linePoints, float* lineDists, bool split); // 0x417140
extern unsigned gBikeRiderCollisionInit_ca8890; // 0xca8890
extern char gBikeRiderCollisionPoints_ca8310[32][0x2c]; // 0xca8310

// 0x6ecb00
int CBike::ProcessEntityCollision(int entityValue, int pointsValue) {
    CEntity* other = (CEntity*)entityValue;
    char* points = (char*)pointsValue;
    char* bike = (char*)this;
    unsigned otherType = other->m_typeStatus & 7;
    if ((m_typeStatus >> 3) != 2)
        bike[0x42b] |= 1;
    char* col = GetColModel();
    char* data = *(char**)(col + 0x2c);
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
    int count = ProcessColModels_417140(m_matrix, col, other->m_matrix, otherCol, points,
                                      wheelPoints, ratios, false);
    CPed* rider = this->m_driver;
    if (rider && bike[0x7b6]) {
        char* riderCol = rider->GetColModel();
        gBikeRiderCollisionInit_ca8890 |= 1;
        if (!(*(char**)(riderCol + 0x2c))[6]) {
            CMatrix riderMatrix;
            riderMatrix.Func_5b2440(m_matrix);
            char* model = gModelInfos[m_modelIndex];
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
                (*(CEntity **)&this->pad_48c[0]) = other;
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

extern char gHandling_caca24[][0xe0]; // 0xcaca24
extern char gBikeHandling_cb5964[][0x40]; // 0xcb5964
extern char gVehicleAnimGroups_bd4bac[][0x20]; // 0xbd4bac (group's bike animation ID)
extern unsigned gBikeFrameTime_c0fd74; // 0xc0fd74
int BikeClumpNodes(void* clump, void* out); // 0x4cf4a0
void* RwMalloc(unsigned size, int hint); // 0x778660

struct BikeHandlingManager_6ee { void* FindBikeHandling(unsigned char id); }; // 0x6f88f0
extern BikeHandlingManager_6ee gHandlingMgr; // 0xcaca10

struct BikeModelInfo_6ee { void ChooseColours(char*, char*, char*, char*, int); }; // 0x4d2800
struct BikeAudio_6ee { void Initialise(void* vehicle); }; // 0x503200
struct BikeAnimationInit_6ee { void Reset(); }; // 0x70a970

struct BikeCtor_6ee {
    BikeCtor_6ee* Construct(int model, unsigned char createdBy);
    void VehicleCtor(unsigned char createdBy); // 0x710170
    void VehicleSetModelIndex(int model); // 0x710b50
    void SetUpSuspension(); // 0x6e7210
};

#define BIKE_AT(type, offset) (*(type*)(bike + (offset)))

// 0x6ee0a0
BikeCtor_6ee* BikeCtor_6ee::Construct(int model, unsigned char createdBy) {
    VehicleCtor(createdBy);
    char* bike = (char*)this;
    BIKE_AT(void**, 0) = gCBikeVtbl_8bc76c;
    BIKE_AT(int, 0x60c) = BIKE_AT(int, 0x610) = 0;
    ((BikeAnimationInit_6ee*)(bike + 0x640))->Reset();
    char* modelInfo = gModelInfos[model];
    unsigned char handlingId = modelInfo[0x4a];
    if (*(int*)(modelInfo + 0x3c) == 9) {
        typedef int (__thiscall *GetGroup)(void*);
        int group = (*(GetGroup**)modelInfo)[14](modelInfo);
        int anim = *(int*)gVehicleAnimGroups_bd4bac[group];
        BIKE_AT(int, 0x640) = anim >= 2 && anim <= 6 ? anim : 2;
    }
    BIKE_AT(float, 0x7bc) = 0.0f;
    BIKE_AT(int, 0x594) = BIKE_AT(int, 0x590) = 9;
    BIKE_AT(short, 0x7a8) = 0;
    BIKE_AT(char, 0x614) = 0;
    VehicleSetModelIndex(model);
    for (int i = 0; i < 10; ++i)
        BIKE_AT(void*, 0x5a0 + i * 4) = 0;
    BikeClumpNodes(BIKE_AT(void*, 0x18), bike + 0x5a0);
    char* handling = gHandling_caca24[handlingId];
    BIKE_AT(char*, 0x384) = handling;
    BIKE_AT(char*, 0x63c) = gBikeHandling_cb5964[handlingId];
    BIKE_AT(unsigned, 0x38c) = *(unsigned*)(handling + 0xd0);
    BIKE_AT(void*, 0x388) = gHandlingMgr.FindBikeHandling(handlingId);
    BIKE_AT(float, 0x740) = 20.0f;
    ((BikeModelInfo_6ee*)modelInfo)->ChooseColours(bike + 0x434, bike + 0x435, bike + 0x436, bike + 0x437, 1);
    BIKE_AT(float, 0x798) = BIKE_AT(float, 0x79c) = BIKE_AT(float, 0x7a0) = 0.0f;
    float steeringAngle = (float)(*(float*)(modelInfo + 0x58) * 3.1415927410125732 / 180.0);
    BIKE_AT(float, 0x7a4) = tanf(steeringAngle);
    BIKE_AT(short, 0x7b4) = 0;
    BIKE_AT(float, 0x8c) = *(float*)(handling + 4);
    BIKE_AT(float, 0x90) = *(float*)(handling + 0xc);
    BIKE_AT(float, 0xa4) = *(float*)(handling + 0x14);
    BIKE_AT(float, 0xa8) = *(float*)(handling + 0x18);
    BIKE_AT(float, 0xac) = 0.1f;
    float drag = *(float*)(handling + 0x10);
    BIKE_AT(float, 0x98) = drag > 0.01f ? (float)(drag * 0.5 / 1000.0) : drag;
    BIKE_AT(float, 0x9c) = 0.05f;
    BIKE_AT(float, 0xa0) = *(float*)(handling + 0x24);
    BIKE_AT(float, 0x800) = BIKE_AT(float, 0x4cc) = 0.0f;
    BIKE_AT(void*, 0x494) = BIKE_AT(void*, 0x49c) = BIKE_AT(void*, 0x4a0) = 0;
    BIKE_AT(int, 0x808) = 0;
    BIKE_AT(float, 0x7ac) = 1.0f;
    BIKE_AT(float, 0x7b0) = BIKE_AT(float, 0x7b8) = 0.0f;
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
    BIKE_AT(short, 0x804) = 0;
    BIKE_AT(float, 0x790) = 0.0f;
    BIKE_AT(char, 0x806) = 0;
    BIKE_AT(float, 0x794) = 1.0f;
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
    SetUpSuspension();
    BIKE_AT(short, 0x3ba) = 0;
    BIKE_AT(char, 0x3db) &= 0xfb;
    BIKE_AT(char, 0x429) &= 0xf0;
    BIKE_AT(unsigned, 0x3ac) = gBikeFrameTime_c0fd74;
    BIKE_AT(char, 0x36) = (BIKE_AT(char, 0x36) & 7) | 0x10;
    BIKE_AT(char, 0x484) = BIKE_AT(char, 0x5c8) = 0;
    ((CMatrix*)(bike + 0x5cc))->Func_5b1e10(BIKE_AT(CMatrix*, 0x14));
    BIKE_AT(float, 0x630) = BIKE_AT(float, 0x634) = BIKE_AT(float, 0x638) = 0.0f;
    ((BikeAudio_6ee*)(bike + 0x138))->Initialise(this);
    return this;
}

#undef BIKE_AT

extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);
void UpdateSimpleBikeAI(CVehicle* vehicle); // 0x41ea40
void MoveSimpleBike(CVehicle* vehicle); // 0x438c50
void DriveBikeAI(CVehicle* vehicle); // 0x43a050
extern char g_9f50c0[16]; // 0x9f50c0
extern float gTimeStep; // 0xc0fd50
struct BikeTransmission_6eb { void CalcGear(float speed, unsigned char& gear); }; // 0x70a320
struct BikeVehicle_6eb {
    float WheelRotation(int type, CVector* forward, CVector* speed, float radius); // 0x70b200
};

#define BIKE_AT(type, offset) (*(type*)(bike + (offset)))

// 0x6eb3b0
bool CBike::ProcessAI(int* flags) {
    char* bike = (char*)this;
    CVehicle* vehicle = (CVehicle*)this;
    char* model = gModelInfos[vehicle->m_modelIndex];
    unsigned char& input = (*(unsigned char*)&this->m_nVehicleUpperFlags);
    unsigned char& bikeFlags = this->m_bikeFlags;
    float& gas = this->m_gasPedal;
    float& brake = this->m_brakePedal;
    int& hazardTimer = this->m_hornTimer;
    (*(unsigned char*)&this->pad_3cc[15]) &= 0xfc;
    int recording = (*(signed char*)&this->pad_3cc[88]);
    if (recording >= 0 && !g_9f50c0[recording]) {
        *flags += 2;
        return false;
    }
    unsigned status = BIKE_AT(unsigned char, 0x36) >> 3;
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
        BikeTransmission_6eb* transmission = (BikeTransmission_6eb*)(BIKE_AT(char*, 0x384) + 0x2c);
        transmission->CalcGear((float)(this->m_fAutoPilotCurrentSpeed / 50.0), this->m_currentGear);
        for (int i = 0; i < 2; ++i) {
            float step = gTimeStep;
            float radius = (float)(*(float*)(model + 0x40 + i * 4) * 0.5);
            float rotation = ((BikeVehicle_6eb*)this)->WheelRotation(
                0, &vehicle->m_matrix->up, &BIKE_AT(CVector, 0x44), radius);
            BIKE_AT(float, 0x750 + i * 4) += rotation * step;
        }
        if ((*(unsigned char*)&this->pad_3cc[15]) & 3)
            vehicle->PlayCarHorn();
        if (hazardTimer)
            --hazardTimer;
        BIKE_AT(unsigned char, 0x42b) &= 0xde;
        bikeFlags &= 0x7f;
        break;
    }
    case 3:
    case 12:
        UpdateSimpleBikeAI(vehicle);
        DriveBikeAI(vehicle);
        if ((*(unsigned char*)&this->pad_3cc[15]) & 3)
            vehicle->PlayCarHorn();
        *flags += 2;
        bikeFlags &= 0x7f;
        if (!(BIKE_AT(unsigned char, 0x42a) & 8)) {
            bikeFlags &= 0xf7;
            break;
        }
        input |= 0x20;
        gas = 0.0f;
        brake = 1.0f;
        break;
    case 4: {
        brake = 0.0f;
        CVector& speed = BIKE_AT(CVector, 0x44);
        if (speed.MagnitudeSqrInline() < 0.01f || (bikeFlags & 0x10))
            input |= 0x20;
        else
            input &= ~0x20;
        gas = 0.0f;
        hazardTimer = 0;
        bool immobile = (BIKE_AT(unsigned char, 0x42a) & 8) != 0;
        if (((*(void **)&this->m_driver) || (*(void **)&this->m_passengers[0]) || immobile) && !(bikeFlags & 0x10))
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
        if (BIKE_AT(CVector, 0x44).MagnitudeSqrInline() >= 0.01f) {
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
struct BikePlayer_6ec { void Func_6290b0(); }; // 0x6290b0
BikePlayer_6ec* FindPlayerPed(int player); // 0x560ee0
extern char g_bfc063;              // 0xbfc063
extern char g_cb92d2;              // 0xcb92d2
extern int gBikeMouseSteer_cb92d4;     // 0xcb92d4 2 while the mouse steers
extern float g_c007c4;             // 0xc007c4 (mouse x)
extern float g_c007c8;             // 0xc007c8 (mouse y)
extern float gBikeSteerSquared_ca8894; // 0xca8894
extern int gGameLogicState;        // 0x9e2358
extern unsigned gTimeInMs_6ec;         // 0xc0fd74
extern float gBikeSpeedLimit_8bc5e0;   // 0x8bc5e0
extern double gBikeSpeedLimit_8bc5d8;  // 0x8bc5d8
extern double gBikeMouseScale_8bc5f0;  // 0x8bc5f0

#define PAD_SHORT(pad, offset) (*(short*)((char*)(pad) + (offset)))

// the player's pad into steering (+0x58c), lean (+0x650), gas / brake and handbrake
// 0x6ecef0
void CBike::ProcessControlInputs(int a0) {
    char* bike = (char*)this;
    unsigned char padIndex = (unsigned char)a0;
    CVector& speed = BIKE_AT(CVector, 0x44);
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
    int recording = (*(signed char*)&this->pad_3cc[88]);
    if (recording < 0 || g_9f50c0[recording])
        this->m_steerAngle = (float)(*(float*)(BIKE_AT(char*, 0x384) + 0xa0) * 3.1415927410125732 /
                                        180.0 * gBikeSteerSquared_ca8894);
    if (BIKE_AT(unsigned char, 0x429) & 0x10) {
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
#undef BIKE_AT

class CTypedBulkCall_43bee0 {
public:
    void Call(float, float, float); // 0x43bee0
};
void TypedBulkCall_57c410(int *); // 0x57c410
void TypedBulkCall_57c480(int *); // 0x57c480

// Field offsets follow the original object layout.
class CTypedBulkView_6eb39e {
public:
    void Func_6ebac0(unsigned int param_2, unsigned int param_3, unsigned int param_4, char param_5);
};

// 0x6ebac0
void CTypedBulkView_6eb39e::Func_6ebac0(unsigned int param_2, unsigned int param_3, unsigned int param_4, char param_5) {
    int param_1 = (intptr_t)this;
    TypedBulkCall_57c480((int *)((int *)param_1));
    if (*(int *)(param_1 + 0x14) == 0) {
      *(unsigned int *)(param_1 + 4) = param_2;
      *(unsigned int *)(param_1 + 8) = param_3;
      *(unsigned int *)(param_1 + 0xc) = param_4;
    }
    else {
      *(unsigned int *)(*(int *)(param_1 + 0x14) + 0x30) = param_2;
      *(unsigned int *)(*(int *)(param_1 + 0x14) + 0x34) = param_3;
      *(unsigned int *)(*(int *)(param_1 + 0x14) + 0x38) = param_4;
    }
    if (param_5 != '\0') {
      ((CTypedBulkCall_43bee0*)(param_1))->Call(0.0f, 0.0f, 0.0f);
    }
    *(unsigned int *)(param_1 + 0x44) = 0;
    *(unsigned int *)(param_1 + 0x48) = 0;
    *(unsigned int *)(param_1 + 0x4c) = 0;
    *(unsigned int *)(param_1 + 0x50) = 0;
    *(unsigned int *)(param_1 + 0x54) = 0;
    *(unsigned int *)(param_1 + 0x58) = 0;
    *(unsigned int *)(param_1 + 0x750) = 0;
    *(unsigned int *)(param_1 + 0x754) = 0;
    *(unsigned int *)(param_1 + 0x80c) = 0;
    *(unsigned int *)(param_1 + 0x810) = 0;
    *(unsigned int *)(param_1 + 0x710) = 0x3f800000;
    *(unsigned int *)(param_1 + 0x714) = 0x3f800000;
    *(unsigned int *)(param_1 + 0x718) = 0x3f800000;
    *(unsigned int *)(param_1 + 0x71c) = 0x3f800000;
    *(unsigned int *)(param_1 + 0x730) = 0;
    *(unsigned int *)(param_1 + 0x734) = 0;
    *(unsigned int *)(param_1 + 0x738) = 0;
    *(unsigned int *)(param_1 + 0x73c) = 0;
    TypedBulkCall_57c410((int *)((int *)param_1));
    return;
}

void LayoutBulkCall_6e5ab0(void *, void *, void *, void *, int); // 0x6e5ab0

// Field offsets follow the original object layout.
class CLayoutBulkView_6eb39e {
public:
    void Func_6ee060(void *param_2, int unused0);
};

// 0x6ee060
void CLayoutBulkView_6eb39e::Func_6ee060(void *param_2, int unused0) {
    void *param_1 = (void *)this;
    if (((*(unsigned int *)((intptr_t)param_1 + 0x1c) & 0x20000) == 0) ||
       ((*(unsigned char *)((intptr_t)param_1 + 0x36) & 0xf8) == 0)) {
      LayoutBulkCall_6e5ab0((void *)(param_2), (void *)(param_1), (void *)((void *)((intptr_t)param_1 + 0x640)), (void *)(*(void **)((intptr_t)param_1 + 0x63c)), (int)(0));
    }
    return;
}

// Drafts (haiku workflow): raw-offset access through `this`, callee conventions not verified yet.
template <class T> static inline T& At_6eb(void* base, int off) { return *(T*)((char*)base + off); }

extern double g_8a2558;            // 0x8a2558
extern float g_8a2290;             // 0x8a2290
extern float g_8a1dc8;             // 0x8a1dc8
extern float g_94a558;             // 0x94a558
extern char g_bfc448[];            // 0xbfc448
void Func_766980(void* clump, int flags); // 0x766980
static inline void Func_517080(float vol, float x, float y, float z) { DRAFT_NO_THIS(0x517080); } // stub (0x517080): the draft passes fewer arguments than the callee takes
void Func_4408d0(void* v, int a);  // 0x4408d0
void Func_425790(void* v);         // 0x425790
static inline void AddAudioEvent(int ev, float a) { DRAFT_NO_THIS(0x501ec0); } // stub (0x501ec0): the draft passes fewer arguments than the callee takes
static inline void Func_7104f0() { DRAFT_NO_THIS(0x7104f0); } // stub (0x7104f0): the draft passes fewer arguments than the callee takes
static inline void Func_4b7600(void* a, void* b, void* c, int d, int e, int f, int g, int h, int i, int j, int k) { DRAFT_NO_THIS(0x4b7600); } // stub (0x4b7600): the draft passes fewer arguments than the callee takes
static inline void Func_4b2b30(void* obj, int a) { DRAFT_NO_THIS(0x4b2b30); } // stub (0x4b2b30): the draft passes fewer arguments than the callee takes
static inline void Func_4b7760() { DRAFT_NO_THIS(0x4b7760); } // stub (0x4b7760): the draft passes fewer arguments than the callee takes
float Func_854350();               // 0x854350
float Func_854480();               // 0x854480
float Func_8545b0();               // 0x8545b0
float RandomFloat(float lo, float hi); // 0x41cc40
void AddExplosion(int a, int b, int type, float x, float y, float z, int c, int d, float e, int f); // 0x769940
void Func_5b1e00(); // 0x5b1e00 (matrix stack pop)
void Func_5b1130(); // 0x5b1130
void Func_5b12d0(); // 0x5b12d0
void Func_5b2470(int a, int b); // 0x5b2470
void Func_70cc20_6eb(); // 0x70cc20
void Func_718490();  // 0x718490
void Func_74b5d0(void* b, int a); // 0x74b5d0 (unverified)
void Func_70b200();  // 0x70b200 (unverified signature)
void Func_553ca0();  // 0x553ca0 (unverified signature)

// thiscall helpers of other classes, called on the bike (this is passed in ecx)
struct CBikeCalls_6eb {
    void Func_70bd20();          // 0x70bd20
    void Func_70c480(int a);     // 0x70c480
    void Func_5539e0(float x, float y, float z); // 0x5539e0 (ApplyMoveForce)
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
    Func_517080(g_8a2290, At_6eb<float>(p, 0), At_6eb<float>(p, 4), At_6eb<float>(p, 8));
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
        AddAudioEvent(0x5a, 0);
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
            Func_4b7600(this, b + 0x44, b + 0xe0, 0, 0, 0x31, 0, 0, 0, 1, 0);
            Func_4b2b30(this, 0);
            if (At_6eb<int>(b, 0x464) != 0) {
                Func_4b7600(this, b + 0x44, b + 0xe0, 0, 0, 0x31, 0, 0, 0, 0, 0);
                Func_4b2b30(this, 0);
            }
            Func_4b7760();
            return result;
        }
        float* m = At_6eb<float*>(b, 0x14);
        float f = (g_94a558 + g_94a558) * At_6eb<float>(b, 0x90);
        ((CBikeCalls_6eb*)this)->Func_553a40(f * m[0], m[1] * f, f * m[2], m[4], m[5], m[6]);
    }
    return result;
}

extern double g_8a30c0;   // 0x8a30c0 (lerp factor)
extern double g_8a1dd0;   // 0x8a1dd0 (half)
extern float g_c0fd50;   // 0xc0fd50 (time step)
extern float g_94a574;   // 0x94a574
extern float g_8bc5d4;   // 0x8bc5d4
extern double g_8a1f60;   // 0x8a1f60
extern double g_8a17c8;   // 0x8a17c8
static inline void Func_718b30(int a, int b, int c, float d, void* e, void* f, float g, int h, int i, void* j, float k) { DRAFT_NO_THIS(0x718b30); } // stub (0x718b30): the draft passes fewer arguments than the callee takes
void Func_70cc20_6eb(); // 0x70cc20
static inline void Func_718490_6eb() { DRAFT_NO_THIS(0x718490); } // stub (0x718490): the draft passes fewer arguments than the callee takes

// 0x6ebbd0
// shortcut: draft of the first half of PreRender only. Not written yet: the speed-gated smoke block (0x7310c0 /
// 0x73f180), the matrix-stack section (0x5b1xxx-0x5b2xxx, rotors/wheels/lights) and the per-wheel tail.
void CBike::PreRender() {
    char* b = (char*)this;
    Func_7104f0();
    char* info = *(char**)(GetColModel() + 0x2c);
    if ((At_6eb<unsigned char>(b, 0x42b) & 1) != 0) {
        DoBurstAndSoftGroundRatios();
        float a = 1.0f - At_6eb<float>(b, 0x770) / At_6eb<float>(b, 0x780);
        float lo = At_6eb<float>(b, 0x710) <= At_6eb<float>(b, 0x714) ? At_6eb<float>(b, 0x710) : At_6eb<float>(b, 0x714);
        a = (lo - a) / (1.0f - a);
        float target = *(float*)(*(char**)(info + 0x10) + 8);
        if (a > 0.0f) target -= At_6eb<float>(b, 0x770) * a;
        At_6eb<int>(b, 0x760) = (int)(At_6eb<float>(b, 0x760) + (target - At_6eb<float>(b, 0x760)) * g_8a30c0);
        a = 1.0f - At_6eb<float>(b, 0x778) / At_6eb<float>(b, 0x788);
        lo = At_6eb<float>(b, 0x718) <= At_6eb<float>(b, 0x71c) ? At_6eb<float>(b, 0x718) : At_6eb<float>(b, 0x71c);
        a = (lo - a) / (1.0f - a);
        target = *(float*)(*(char**)(info + 0x10) + 0x48);
        if (a > 0.0f) target -= At_6eb<float>(b, 0x778) * a;
        At_6eb<int>(b, 0x764) = (int)((target - At_6eb<float>(b, 0x764)) * g_8a30c0 + At_6eb<float>(b, 0x764));
    }
    unsigned char bVar6 = At_6eb<unsigned char>(b, 0x36) >> 3;
    if (bVar6 == 3 || bVar6 == 0 || bVar6 == 1 || bVar6 == 2) {
        float speed = sqrtf(At_6eb<float>(b, 0x4c) * At_6eb<float>(b, 0x4c) + At_6eb<float>(b, 0x44) * At_6eb<float>(b, 0x44) +
                            At_6eb<float>(b, 0x48) * At_6eb<float>(b, 0x48));
        (void)speed;
        for (int wheel = 0; wheel < 2; ++wheel) {
            // per-wheel contact step: the surface flags and the 0x718b30 call are a draft, arguments not checked
            float fl = wheel == 0 ? At_6eb<float>(b, 0x720) : At_6eb<float>(b, 0x728);
            int idx = wheel == 0 ? 0 : 3;
            if (fl > 1.0f) idx = wheel == 0 ? 1 : 2;
            Func_718b30(idx, wheel, 0, speed, b, b, 0.0f, wheel, 0, b, 0.0f);
        }
    }
    At_6eb<unsigned char>(b, 0x5c8) = 0;
    CalculateLeanMatrix();
    Func_70cc20_6eb();
    if (At_6eb<float>(b, 0x794) > 0.0f && g_8bc5d4 > 0.0f) Func_718490_6eb(); // draft: condition not checked
    DoVehicleLights((CMatrix*)(b + 0x5cc), 4);
    Func_74b5d0(this, 1);
}

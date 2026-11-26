// Static initializers (and their globals) of unit 0x6eb39e, whose file is being split:
// temporary home, to be merged into the unit's file.
// Also the first game function of the unit written so far (CBike, by the callers' use).
#include "Vector.h"
#include "Placeable.h"
#include "Matrix.h"
#include <math.h>
#include <string.h>

class CEntity;
bool Func_5807f0_6ed(CVector* pos, float zStop, void* colPoint, CEntity** hit, bool buildings, bool vehicles,
                     bool peds, bool objects, bool dummies, bool a9, int* a10); // 0x5807f0 vertical line test
CVector* CrossProduct_6ed(CVector* out, const CVector* a, const CVector* b); // 0x5b3220
struct CBike_6ed {
    char* GetColModel(); // 0x545010 bounding box min +0, max +0xc
    void BikeSetup();
    CVector GetDoorPosition_6ede90(CVector offset, CVector seat); // 0x6ede90
};
// the bike put on the ground: vertical line tests (5 above to 5 below) under its front (col max y) and
// rear (col min y) ends give the wheels' surfaces (+0x544 / +0x570), the touched entity (+0x48c, its
// +0x1c bits 30 / 31 copied) and heights; the matrix pitched to them, the position halfway plus the
// vtable's height above road (slot 53)
// 0x6edb00
void CBike_6ed::BikeSetup() {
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
    if (Func_5807f0_6ed(&p, pos[2] - 5.0f, col, &hit, 1, 0, 0, 0, 0, 0, 0)) {
        fz = *(float*)(col + 8);
        *(int*)(b + 0x544) = *(unsigned char*)(col + 0x25);
        *(CEntity**)(b + 0x48c) = hit;
        unsigned hf = *(unsigned*)((char*)hit + 0x1c);
        *(unsigned*)(b + 0x1c) ^= (*(unsigned*)(b + 0x1c) ^ hf) & 0x40000000;
        *(unsigned*)(b + 0x1c) = (hf ^ *(unsigned*)(b + 0x1c)) & 0x7fffffff ^ hf;
    } else {
        fz = pos[2];
    }
    p.x = rx;
    p.y = ry;
    p.z = pos[2] + 5.0f;
    if (Func_5807f0_6ed(&p, pos[2] - 5.0f, col, &hit, 1, 0, 0, 0, 0, 0, 0)) {
        rz = *(float*)(col + 8);
        *(int*)(b + 0x570) = *(unsigned char*)(col + 0x25);
        *(CEntity**)(b + 0x48c) = hit;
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
CVector CBike_6ed::GetDoorPosition_6ede90(CVector offset, CVector seat) {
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
// 0x89c5e0 target: ??__Eg_ca8898@@YAXXZ
float g_ca8898 = g_94a570 * 10.0; // 0xca8898

// 0x6ee0a0 constructs a bike in a vehicle-pool slot.
extern void* gCBikeVtbl_8bc76c[]; // 0x8bc76c
extern char* gBikeModelInfos_b12818[]; // 0xb12818

extern char* gBikeRwEngine_6ec; // 0xd23664
extern unsigned gBikeRenderTime_6ec; // 0xc0fd74
struct CBikeRendering_6ec {
    void RenderWithDirt(); // 0x70ad10
    void UpdateLeanMatrix(); // 0x6e5920
    void RenderLights(int mode, CMatrix* matrix, char mask); // 0x71b1b0
};

// 0x6eca70
void CBike::Vfunc18() {
    typedef int (__cdecl *RenderStateGet)(int, int*);
    typedef int (__cdecl *RenderStateSet)(int, int);
    int previous = 0;
    (*(RenderStateGet*)(gBikeRwEngine_6ec + 0x24))(0x1e, &previous);
    (*(RenderStateSet*)(gBikeRwEngine_6ec + 0x20))(0x1e, 1);
    char* bike = (char*)this;
    *(unsigned*)(bike + 0x4d0) = gBikeRenderTime_6ec + 3000;
    CBikeRendering_6ec* rendering = (CBikeRendering_6ec*)this;
    rendering->RenderWithDirt();
    if (bike[0x584] & 1) {
        rendering->UpdateLeanMatrix();
        rendering->RenderLights(0, (CMatrix*)(bike + 0x5cc), 1);
    }
    (*(RenderStateSet*)(gBikeRwEngine_6ec + 0x20))(0x1e, previous);
}

int ProcessColModels_417140(CMatrix* mA, char* cmA, CMatrix* mB, char* cmB, char* points,
                           char* linePoints, float* lineDists, bool split); // 0x417140
extern unsigned gBikeRiderCollisionInit_ca8890; // 0xca8890
extern char gBikeRiderCollisionPoints_ca8310[32][0x2c]; // 0xca8310
struct CBikeCollisionPoint_6ec {
    void Assign(const CBikeCollisionPoint_6ec* source); // 0x41aa00
};

// 0x6ecb00
int CBike::Vfunc22(int entityValue, int pointsValue) {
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
    if (field_40 & 0x9000 || otherType == 3)
        data[6] = 0;
    if (!other->m_matrix) {
        other->AllocateMatrix();
        other->m_placement.UpdateMatrix(other->m_matrix);
    }
    char* otherCol = other->GetColModel();
    char* wheelPoints = bike + 0x660;
    int count = ProcessColModels_417140(m_matrix, col, other->m_matrix, otherCol, points,
                                      wheelPoints, ratios, false);
    CPed* rider = *(CPed**)(bike + 0x460);
    if (rider && bike[0x7b6]) {
        char* riderCol = rider->GetColModel();
        gBikeRiderCollisionInit_ca8890 |= 1;
        if (!(*(char**)(riderCol + 0x2c))[6]) {
            CMatrix riderMatrix;
            riderMatrix.Func_5b2440(m_matrix);
            char* model = gBikeModelInfos_b12818[m_modelIndex];
            CVector* dummy = *(CVector**)(model + 0x5c);
            if (*(int*)(model + 0x3c) != 5)
                dummy += 4;
            CVector shift;
            Func_5b3260(&shift, m_matrix, dummy);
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
                        ((CBikeCollisionPoint_6ec*)(points + count * 0x2c))->Assign((CBikeCollisionPoint_6ec*)hit);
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
                other->Func_568e60((void**)contact);
                *(CVector*)(bike + 0x7d0 + wheel * 0xc) = *(CVector*)point - *other->GetPosition();
                if (otherType == 2)
                    bike[0x574 + wheel] = ((char*)other)[0x574 + wheel];
            }
            bike[0xba] = point[0x23];
            if (otherType == 1) {
                *(CEntity**)(bike + 0x48c) = other;
                m_flags = (m_flags & ~0xc0000000) | (other->m_flags & 0xc0000000);
            }
        }
    }
    if (count > 0 || wheelHits > 0) {
        Func_5543a0(other);
        if (otherType != 1)
            ((CPhysical*)other)->Func_5543a0(this);
        if (count > 0 && (otherType == 1 || (otherType == 4 && (((CPhysical*)other)->field_40 & 4))))
            m_flags |= 0x1000;
    }
    return count;
}

extern char gHandling_caca24[][0xe0]; // 0xcaca24
extern char gBikeHandling_cb5964[][0x40]; // 0xcb5964
extern char gVehicleAnimGroups_bd4bac[][0x20]; // 0xbd4bac (group's bike animation ID)
extern unsigned gBikeFrameTime_c0fd74; // 0xc0fd74
int BikeClumpNodes_6ee(void* clump, void* out); // 0x4cf4a0
void* BikeAlloc_6ee(unsigned size, int hint); // 0x778660

struct BikeHandlingManager_6ee { void* FindBikeHandling(unsigned char id); }; // 0x6f88f0
extern BikeHandlingManager_6ee gBikeHandlingManager_caca10; // 0xcaca10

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
    char* modelInfo = gBikeModelInfos_b12818[model];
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
    BikeClumpNodes_6ee(BIKE_AT(void*, 0x18), bike + 0x5a0);
    char* handling = gHandling_caca24[handlingId];
    BIKE_AT(char*, 0x384) = handling;
    BIKE_AT(char*, 0x63c) = gBikeHandling_cb5964[handlingId];
    BIKE_AT(unsigned, 0x38c) = *(unsigned*)(handling + 0xd0);
    BIKE_AT(void*, 0x388) = gBikeHandlingManager_caca10.FindBikeHandling(handlingId);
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
        lines = (char*)BikeAlloc_6ee(0x80, 0);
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

void gta_missing_at(unsigned addr, const char* what);
void UpdateSimpleBikeAI_6eb(CVehicle* vehicle); // 0x41ea40
void MoveSimpleBike_6eb(CVehicle* vehicle); // 0x438c50
void DriveBikeAI_6eb(CVehicle* vehicle); // 0x43a050
extern char gBikeRecordUseAI_9f50c0[16]; // 0x9f50c0
extern float gBikeStep_c0fd50; // 0xc0fd50
struct BikeTransmission_6eb { void CalcGear(float speed, unsigned char& gear); }; // 0x70a320
struct BikeVehicle_6eb {
    float WheelRotation(int type, CVector* forward, CVector* speed, float radius); // 0x70b200
};

#define BIKE_AT(type, offset) (*(type*)(bike + (offset)))

// 0x6eb3b0
bool CBike::Vfunc66(int* flags) {
    char* bike = (char*)this;
    CVehicle* vehicle = (CVehicle*)this;
    char* model = gBikeModelInfos_b12818[vehicle->m_modelIndex];
    unsigned char& input = BIKE_AT(unsigned char, 0x428);
    unsigned char& bikeFlags = BIKE_AT(unsigned char, 0x614);
    float& gas = BIKE_AT(float, 0x49c);
    float& brake = BIKE_AT(float, 0x4a0);
    int& hazardTimer = BIKE_AT(int, 0x514);
    BIKE_AT(unsigned char, 0x3db) &= 0xfc;
    int recording = BIKE_AT(signed char, 0x424);
    if (recording >= 0 && !gBikeRecordUseAI_9f50c0[recording]) {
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
        UpdateSimpleBikeAI_6eb(vehicle);
        vehicle->CPhysical::Vfunc10();
        MoveSimpleBike_6eb(vehicle);
        BIKE_AT(char, 0x806) = BIKE_AT(char, 0x805);
        BIKE_AT(short, 0x804) = 0x202;
        BikeTransmission_6eb* transmission = (BikeTransmission_6eb*)(BIKE_AT(char*, 0x384) + 0x2c);
        transmission->CalcGear((float)(BIKE_AT(float, 0x3c8) / 50.0), BIKE_AT(unsigned char, 0x4b4));
        for (int i = 0; i < 2; ++i) {
            float step = gBikeStep_c0fd50;
            float radius = (float)(*(float*)(model + 0x40 + i * 4) * 0.5);
            float rotation = ((BikeVehicle_6eb*)this)->WheelRotation(
                0, &vehicle->m_matrix->up, &BIKE_AT(CVector, 0x44), radius);
            BIKE_AT(float, 0x750 + i * 4) += rotation * step;
        }
        if (BIKE_AT(unsigned char, 0x3db) & 3)
            vehicle->Vfunc54();
        if (hazardTimer)
            --hazardTimer;
        BIKE_AT(unsigned char, 0x42b) &= 0xde;
        bikeFlags &= 0x7f;
        break;
    }
    case 3:
    case 12:
        UpdateSimpleBikeAI_6eb(vehicle);
        DriveBikeAI_6eb(vehicle);
        if (BIKE_AT(unsigned char, 0x3db) & 3)
            vehicle->Vfunc54();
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
        if ((BIKE_AT(void*, 0x460) || BIKE_AT(void*, 0x464) || immobile) && !(bikeFlags & 0x10))
            *flags += 2;
        bikeFlags &= 0x7f;
        BIKE_AT(float, 0x654) = BIKE_AT(float, 0x658) = 0.0f;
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
        BIKE_AT(float, 0x494) = gas = 0.0f;
        BIKE_AT(float, 0x654) = BIKE_AT(float, 0x658) = 0.0f;
        break;
    case 9:
        if (BIKE_AT(CVector, 0x44).MagnitudeSqrInline() >= 0.01f) {
            input &= ~0x20;
            brake = 0.0f;
        } else {
            input |= 0x20;
            brake = 1.0f;
        }
        BIKE_AT(float, 0x494) = gas = 0.0f;
        hazardTimer = 0;
        *flags += 2;
        bikeFlags &= 0x7f;
        break;
    }
    return true;
}

// the rider's pad (0x550530, unit_5483f0.cpp): stick, pedal and button readers
struct BikePad_6ec {
    bool Func_550ae0();  // 0x550ae0
    short Func_550a50(); // 0x550a50 (the handbrake bit 0x20 of +0x428 follows it)
    short Func_550550(); // 0x550550 the steering stick
    short Func_550590(); // 0x550590 the lean stick
    short Func_550e10(); // 0x550e10 accelerate
    short Func_550a90(); // 0x550a90 brake
};
BikePad_6ec* GetPad_6ec(int i); // 0x550530
struct BikePlayer_6ec { void Func_6290b0(); }; // 0x6290b0
BikePlayer_6ec* FindPlayerPed_6ec(int player); // 0x560ee0
extern char g_bfc063_6ec;              // 0xbfc063
extern char g_cb92d2_6ec;              // 0xcb92d2
extern int gBikeMouseSteer_cb92d4;     // 0xcb92d4 2 while the mouse steers
extern float g_c007c4_6ec;             // 0xc007c4 (mouse x)
extern float g_c007c8_6ec;             // 0xc007c8 (mouse y)
extern float gBikeSteerSquared_ca8894; // 0xca8894
extern int gGameLogicState_6ec;        // 0x9e2358
extern unsigned gTimeInMs_6ec;         // 0xc0fd74
extern float gBikeSpeedLimit_8bc5e0;   // 0x8bc5e0
extern double gBikeSpeedLimit_8bc5d8;  // 0x8bc5d8
extern double gBikeMouseScale_8bc5f0;  // 0x8bc5f0

#define PAD_SHORT(pad, offset) (*(short*)((char*)(pad) + (offset)))

// the player's pad into steering (+0x58c), lean (+0x650), gas / brake and handbrake
// 0x6ecef0
void CBike::Vfunc24(int a0) {
    char* bike = (char*)this;
    unsigned char padIndex = (unsigned char)a0;
    CVector& speed = BIKE_AT(CVector, 0x44);
    unsigned char& input = BIKE_AT(unsigned char, 0x428);
    float& steer = BIKE_AT(float, 0x58c);
    float& lean = BIKE_AT(float, 0x650);
    float& gas = BIKE_AT(float, 0x49c);
    float& brake = BIKE_AT(float, 0x4a0);
    float forward = m_matrix->up.y * speed.y + m_matrix->up.x * speed.x + m_matrix->up.z * speed.z;
    if (GetPad_6ec(padIndex)->Func_550ae0())
        input |= 0x20;
    else
        input ^= (((GetPad_6ec(padIndex)->Func_550a50() != 0) << 5) ^ input) & 0x20;

    if (g_bfc063_6ec && g_cb92d2_6ec) {
        GetPad_6ec(padIndex);
        bool mouse = true;
        if (g_c007c4_6ec == 0.0f && (GetPad_6ec(padIndex), g_c007c8_6ec == 0.0f)) {
            if (!(0.0f < fabsf(steer)) || gBikeMouseSteer_cb92d4 != 2 ||
                GetPad_6ec(padIndex)->Func_550550() || GetPad_6ec(padIndex)->Func_550590()) {
                if (!GetPad_6ec(padIndex)->Func_550550() && !GetPad_6ec(padIndex)->Func_550590() &&
                    gBikeMouseSteer_cb92d4 == 2)
                    goto clamp;
                mouse = false;
            }
        }
        if (mouse) {
            gBikeMouseSteer_cb92d4 = 2;
            if (!PAD_SHORT(GetPad_6ec(padIndex), 0x2c)) {
                GetPad_6ec(padIndex);
                steer = (float)(steer - g_c007c4_6ec * gBikeMouseScale_8bc5f0);
                GetPad_6ec(padIndex);
                lean = (float)(lean - g_c007c8_6ec * gBikeMouseScale_8bc5f0);
            }
            if (fabsf(steer) < 0.35f || PAD_SHORT(GetPad_6ec(padIndex), 0x2c))
                steer *= (float)pow((double)0.98f, (double)gBikeStep_c0fd50);
            if (fabsf(lean) < 0.35f || PAD_SHORT(GetPad_6ec(padIndex), 0x2c))
                lean *= (float)pow((double)0.98f, (double)gBikeStep_c0fd50);
            goto clamp;
        }
        gBikeMouseSteer_cb92d4 = 0;
    }
    {
        float step = gBikeStep_c0fd50;
        steer = (float)((-GetPad_6ec(padIndex)->Func_550550() / 128.0 - steer) * 0.2f * step + steer);
        step = gBikeStep_c0fd50;
        lean = (float)((-GetPad_6ec(padIndex)->Func_550590() / 128.0 - lean) * 0.2f * step + lean);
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

    float pedal = (float)((GetPad_6ec(padIndex)->Func_550e10() - GetPad_6ec(padIndex)->Func_550a90()) / 255.0);
    float absForward = forward < 0.0f ? -forward : forward;
    if (absForward < 0.01f) {
        if (GetPad_6ec(padIndex)->Func_550e10() > 150.0 && GetPad_6ec(padIndex)->Func_550a90() > 150.0 &&
            BIKE_AT(int, 0x594) != 10) {
            gas = (float)(GetPad_6ec(padIndex)->Func_550e10() / 255.0);
            brake = (float)(GetPad_6ec(padIndex)->Func_550a90() / 255.0);
            BIKE_AT(short, 0x7a8) = 1;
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
    int recording = BIKE_AT(signed char, 0x424);
    if (recording < 0 || gBikeRecordUseAI_9f50c0[recording])
        BIKE_AT(float, 0x494) = (float)(*(float*)(BIKE_AT(char*, 0x384) + 0xa0) * 3.1415927410125732 /
                                        180.0 * gBikeSteerSquared_ca8894);
    if (BIKE_AT(unsigned char, 0x429) & 0x10) {
        if ((gTimeInMs_6ec & 0x3c00) < 0x3000)
            gas = 1.0f;
        if ((unsigned char)((gTimeInMs_6ec >> 10) + 6 & 0xf) < 0xc)
            brake = 0.0f;
        input &= ~0x20;
        if (gTimeInMs_6ec & 0x800)
            BIKE_AT(float, 0x494) = (float)(BIKE_AT(float, 0x494) + 0.08f);
        else
            BIKE_AT(float, 0x494) = (float)(BIKE_AT(float, 0x494) - 0.03f);
    }
    if (PAD_SHORT(GetPad_6ec(0), 0x10e) && gGameLogicState_6ec != 2) {
        input |= 0x20;
        brake = 1.0f;
        gas = 0.0f;
        FindPlayerPed_6ec(-1)->Func_6290b0();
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

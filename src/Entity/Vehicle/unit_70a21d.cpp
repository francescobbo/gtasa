#include "Vehicle.h"
#include "Transmission.h"
#include "Vector.h"
#include "VehMI.h"
#include "ColModel_41a.h"
#include <windows.h>
#include <mmsystem.h>
#include <ddraw.h>
#include <dsound.h>
#include <d3d9.h>
#include "Pool.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "RwGlobals.h"
#include "BaseModelInfo.h"

// Unit 0x70a21d-0x70ad60 (no RTTI; end: low objmap boundary): car transmission.

// Car transmission (handling +0x2c): 6 gears of 12 bytes {velocity, f4, f8}, gear count at
// +0x4a, max velocity at +0x58, value at +0x60. Gear speeds spread over the range.
struct CTransmission_70a230 {
    CTransmission_70a230(); // 0x70a220 (the real CTransmission has no ctor; kept as a placeholder)
};
class CUnk_70a21d { // placeholder: class unknown (row 0x70a21d)
public:
    int Func_70a910(short a0);
    bool Func_70a950();
    char pad_0[0x2fa];
    short field_2fa[1]; // +0x2fa
    char pad_2fc[0x6f0];
    float field_9ec; // +0x9ec (a CTrailer field, see Trailer.cpp; callers test subtype 0xb)
};

// 0x70a220
CTransmission_70a230::CTransmission_70a230() {}
extern float* gGearCur_cb9210;  // 0xcb9210
extern float* gGearPrev_cb920c; // 0xcb920c
#define TF(o) (*(float*)(self + (o)))
// 0x70a230
void CTransmission::InitGears() {
    char* self = (char*)this;
    memset(this, 0, 0x48);
    unsigned char n = (unsigned char)self[0x4a];
    float inv = 1.0f / (int)n;
    float t1 = 0.5f * inv * this->m_MaxVelocity;
    float t2 = this->m_MaxVelocity - t1;
    for (unsigned char i = 1; i <= n; i++) {
        float* g = (float*)(self + i * 12);
        float* prev = g - 3;
        gGearCur_cb9210 = g;
        gGearPrev_cb920c = prev;
        float v = (float)(int)i * inv * t2 + t1;
        g[0] = v;
        float d = v - prev[0];
        if (i < n) {
            g[5] = (float)(d * 0.41999998688697815 + prev[0]);
            g[1] = (float)(d * 0.666700005531311 + prev[0]);
        } else
            g[1] = this->m_MaxVelocity;
    }
    this->m_aGears[0].MaxVelocity = this->m_MaxReverseVelocity;
    this->m_aGears[0].ChangeUpVelocity = -0.01f;
    this->m_aGears[0].ChangeDownVelocity = this->m_MaxReverseVelocity;
    this->m_aGears[1].ChangeDownVelocity = -0.01f;
}

// the gear for `speed` (stored at +0x64): one up above the gear's +4 speed (at most the gear count),
// one down below its +8 speed (at least 0)
// 0x70a320
void CTransmission::CalcGear(float speed, unsigned char& gear) {
    char* self = (char*)this;
    this->m_Velocity = speed;
    float* g = (float*)(self + gear * 12);
    if (g[1] < speed) {
        int n = (unsigned char)self[0x4a];
        gear = gear + 1 <= n ? gear + 1 : n;
    } else if (g[2] > speed) {
        int d = gear - 1;
        gear = d < 0 ? 0 : d;
    }
}

extern float gDriveAcceleration_cb9214;    // 0xcb9214
extern float gDriveSpeedMultiplier_cb9218; // 0xcb9218
extern float gDriveSpeed_cb921c;           // 0xcb921c
extern float gDriveInAirProgress_94b9a8;   // 0x94b9a8
extern float gDriveDampingBlend_94b9ac;    // 0x94b9ac
extern float gDriveBoostSpeed_94b9b0;      // 0x94b9b0
extern float gDriveBoostPower_94b9b4;      // 0x94b9b4
extern float gDriveBoostShift_94b9b8;      // 0x94b9b8
extern float gDriveBoostDamping_94b9bc;    // 0x94b9bc
extern float gDriveSpeedLimitBand_94b9d4;  // 0x94b9d4
extern float gTimeStep;                    // 0xc0fd50

// 0x70a3d0
float CTransmission::CalcDriveAcceleration(float* gas, unsigned char* gear, float*, float* speed,
                                           float* shiftProgress, float* shiftDamping, unsigned char driveWheels, unsigned char driveMode) {
    char* self = (char*)this;
    gDriveSpeed_cb921c = *speed;
    while (this->m_MaxReverseVelocity <= gDriveSpeed_cb921c && gDriveSpeed_cb921c <= this->m_MaxVelocity) {
        this->m_Velocity = gDriveSpeed_cb921c;
        unsigned char current = *gear;
        float* range = (float*)(self + current * 0xc);
        if (gDriveSpeed_cb921c <= range[1]) {
            if (range[2] <= gDriveSpeed_cb921c || current == 0 || (current == 1 && *gas >= 0.0f))
                break;
            --current;
        } else if (current == 0) {
            if (*gas <= 0.0f)
                break;
            current = 1;
        } else
            ++current;
        *gear = current;
        shiftProgress = shiftDamping = 0;
        driveWheels = driveMode = 0;
    }
    if (!(this->m_MaxReverseVelocity <= gDriveSpeed_cb921c && gDriveSpeed_cb921c <= this->m_MaxVelocity))
        return 0.0f;

    unsigned char gearCount = (unsigned char)self[0x4a];
    float multiplier;
    if (gearCount == 1)
        multiplier = 1.0f;
    else if (*gear == 0)
        multiplier = 4.5f;
    else {
        float gearScale = (float)(1.0 - (*gear - 1.0) / (gearCount - 1.0));
        unsigned handlingFlags = this->m_handlingFlags;
        double base = handlingFlags & 1 ? 5.0 : (handlingFlags & 2 ? 4.0 : 3.0);
        multiplier = (float)(base * gearScale * gearScale + 1.0);
    }
    float power = driveMode == 2 ? gDriveBoostPower_94b9b4 : 1.0f;
    gDriveSpeedMultiplier_cb9218 = driveMode == 1 ? gDriveBoostSpeed_94b9b0 : 1.0f;
    float speedMultiplier = gDriveSpeedMultiplier_cb9218;
    gDriveAcceleration_cb9214 = (float)(gTimeStep *
                                        ((speedMultiplier * this->m_EngineAcceleration * power * multiplier) / 2.5) * *gas);

    if (shiftProgress && shiftDamping) {
        if (!driveWheels) {
            float progress = *shiftProgress + fabsf(*gas) * gDriveInAirProgress_94b9a8 *
                                                  gTimeStep / this->m_EngineInertia;
            *shiftProgress = progress > 1.0f ? 1.0f : progress;
            *shiftDamping = 0.1f;
        } else {
            float progress;
            float interval;
            if (*gear <= 1) {
                float step = (float)((this->m_MaxVelocity / gearCount) * 0.33329999446868896);
                progress = *gear == 0 ? step - gDriveSpeed_cb921c : step + gDriveSpeed_cb921c;
                interval = *gear == 0 ? step - this->m_aGears[0].ChangeDownVelocity : step + this->m_aGears[1].ChangeUpVelocity;
            } else {
                float* range = (float*)(self + *gear * 0xc);
                progress = gDriveSpeed_cb921c - range[2];
                interval = range[1] - range[2];
            }
            float change = progress / interval - *shiftProgress;
            if (driveMode == 1)
                change *= gDriveBoostShift_94b9b8;
            else if (driveMode == 2)
                change *= gDriveBoostDamping_94b9bc;
            float damping = 1.0f - this->m_EngineInertia * change;
            if (damping > 1.0f) damping = 1.0f;
            if (damping < 0.1f) damping = 0.1f;
            float blend = gDriveDampingBlend_94b9ac;
            damping = (float)(blend * *shiftDamping + damping * (1.0 - blend));
            gDriveAcceleration_cb9214 *= damping;
            *shiftDamping = damping;
            *shiftProgress = progress / interval;
        }
    }

    float gearSpeed = TF(*gear * 0xc);
    float limit = gearSpeed * speedMultiplier;
    float excess = 0.0f;
    if (gearSpeed < 0.0f && gDriveSpeed_cb921c < limit)
        excess = limit - gDriveSpeed_cb921c;
    else if (gearSpeed > 0.0f && gDriveSpeed_cb921c > limit)
        excess = gDriveSpeed_cb921c - limit;
    if (excess > 0.0f) {
        float reduction = excess / gDriveSpeedLimitBand_94b9d4;
        if (reduction > 1.0f)
            reduction = 1.0f;
        gDriveAcceleration_cb9214 = (float)((1.0 - reduction) * gDriveAcceleration_cb9214);
    }
    return gDriveAcceleration_cb9214;
}

struct CBikeAnimation_70a {
    void Destroy();
};
// 0x70a910
int CUnk_70a21d::Func_70a910(short a0) { return field_2fa[a0]; }

// 0x70a950
bool CUnk_70a21d::Func_70a950() {
    if (field_9ec == -1000.0) {
        return true;
    }
    return false;
}

// 0x70a990
void CBikeAnimation_70a::Destroy() {}

// 0x70ab00
void CVehicle::Func_70ab00(unsigned char a) { (*(int*)&this->pad_519[91]) = a * 0x1010101; }
// +0x574..+0x577 from the bytes at +0x544 and +0x570
// 0x70ab20
void CVehicle::Func_70ab20() {
    char* v = (char*)this;
    v[0x574] = v[0x544];
    v[0x575] = v[0x544];
    v[0x576] = v[0x570];
    v[0x577] = v[0x570];
}

extern float g_943ff0; // 0x943ff0
struct CVehicleLighting_70a {
    void UpdateFromWheels();
};

// 0x70ab50
void CVehicleLighting_70a::UpdateFromWheels() {
    CPhysical* vehicle = (CPhysical*)this;
    const unsigned char* wheels = (const unsigned char*)this + 0x574;
    float blend = g_943ff0;
    double total = 0.0;
    for (int i = 3; i >= 0; --i) {
        double low = (wheels[i] & 0xf) * 0.5 / 15.0;
        double high = (wheels[i] >> 4) * 0.5 / 15.0;
        total += low * (1.0 - blend) + high * blend;
    }
    vehicle->m_fContactSurfaceBrightness = (float)(total * 0.25);
}
#undef TF

extern RwGlobals* gRwEngineInstance;  // 0xd23664
extern CBaseModelInfo* gModelInfos[]; // 0xb12818
void RestoreVehicleMaterials(void*);  // 0x4d2780
struct CAutomobileRendering_70ac {
    void RestoreRemap(void* model); // 0x6d0b80
};
struct CVehicleRendering_70ac {
    void RestoreAfterRender();
    void RenderWithDirt();
};

// 0x70acd0
void CVehicleRendering_70ac::RestoreAfterRender() {
    typedef int(__cdecl * RenderStateSet)(int, int);
    ((*(RenderStateSet*)&gRwEngineInstance->dOpenDevice.fpRenderStateSet))(0x14, 2);
    CVehicle* vehicle = (CVehicle*)this;
    RestoreVehicleMaterials(vehicle->m_rwObject);
    if (vehicle->m_nVehicleType == 0)
        ((CAutomobileRendering_70ac*)vehicle)->RestoreRemap(((char*)gModelInfos[vehicle->m_modelIndex]));
}

void SetVehicleDirtLevel_5f1b40(void* model, int level); // 0x5f1b40

// 0x70ad10
void CVehicleRendering_70ac::RenderWithDirt() {
    CVehicle* vehicle = (CVehicle*)this;
    int level = (int)vehicle->m_fDirtLevel & 0xf;
    SetVehicleDirtLevel_5f1b40(((char*)gModelInfos[vehicle->m_modelIndex]), level);
    vehicle->CEntity::Render();
}

extern unsigned char gDraft_bc5b34; // 0xbc5b34
extern unsigned char gDraft_bc5b35; // 0xbc5b35

// 0x70a930
void Func_70a930(unsigned char* param_1, unsigned char* param_2) {
    *param_1 = gDraft_bc5b34;
    *param_2 = gDraft_bc5b35;
    return;
}

void BulkCall_766090(int); // 0x766090

// Field offsets follow the original object layout.
class CBulkCallView_70a21d {
public:
    void Func_70aa10(int param_2);
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x598];
    short field_598;        // +0x598
    short field_59a;        // +0x59a
    unsigned int field_59c; // +0x59c
};

// 0x70aa10
void CBulkCallView_70a21d::Func_70aa10(int param_2) {
    int param_1 = (intptr_t)this;
    if (param_2 != this->field_598) {
        if (param_2 == -1) {
            this->field_59c = 0;
            BulkCall_766090((int)((int)this->field_598));
            (*(unsigned short*)&this->field_598) = 0xffff;
        }
        this->field_59a = (short)param_2;
    }
    return;
}

// 0x70aa60
void CVehicle::Func_70aa60(int a) {
    char* self = (char*)this;
    if (a == -1) {
        short cur = (*(short*)&this->pad_598[0]);
        if ((short)-1 == cur)
            return;
        (*(unsigned int*)&this->pad_598[4]) = 0;
        BulkCall_766090(cur);
        (*(short*)&this->pad_598[0]) = -1;
        (*(short*)&this->pad_598[2]) = -1;
        return;
    }
    char* info = ((char*)gModelInfos[this->m_modelIndex]);
    int want = ((short*)info)[0x17d + (short)a];
    int cur = (*(short*)&this->pad_598[0]);
    if (want == cur)
        return;
    if (want == -1) {
        (*(unsigned int*)&this->pad_598[4]) = 0;
        BulkCall_766090(cur);
        (*(short*)&this->pad_598[0]) = (short)(this->m_modelIndex | want);
    }
    (*(short*)&this->pad_598[2]) = (short)want;
}

extern unsigned int gIndexedDraft_cb9470; // 0xcb9470

// 0x70a810
unsigned int Func_70a810(int param_1) {
    return *(unsigned int*)(&gIndexedDraft_cb9470 + param_1 * 0x94) >> 2 & 0xffffff01;
}

class CEhBulkCall_4fb500 {
public:
    void Call(); // 0x4fb500
};
class CEhBulkCall_4fefa0 {
public:
    void Call(); // 0x4fefa0
};
class CEhBulkCall_507550 {
public:
    void Call(); // 0x507550
};
extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);
extern void* gDraftVtable_8a3170[]; // 0x8a3170
extern void* gDraftVtable_8ad618[]; // 0x8ad618

// Field offsets follow the original object layout.
class CEhBulkView_70a21d {
public:
    void Func_70a840();
};

// 0x70a840
void CEhBulkView_70a21d::Func_70a840() {
    unsigned int* param_1 = (unsigned int*)this;
    try {
        *param_1 = (uintptr_t)gDraftVtable_8ad618;
        if ((char)param_1[0x29] != '\0') {
            ((CEhBulkCall_507550*)((intptr_t)param_1))->Call();
        }
        ((CEhBulkCall_4fefa0*)(param_1 + 0x61))->Call();
        *param_1 = (uintptr_t)gDraftVtable_8a3170;
        ((CEhBulkCall_4fb500*)((intptr_t)(param_1 + 2)))->Call();
        return;
    } catch (...) {
        gta_missing_at(0x898966, "unwritten exception cleanup for 0x70a840");
    }
}

// 0x70a8b0
int CVehicle::Func_70a8b0() {
    float v = this->m_fDirtLevel;
    long long r;
    unsigned int cw2;
    unsigned short cw;
    int outv;
    __asm {
        fld v
        fnstcw cw
        movzx eax, cw
        or eax, 0xc00
        mov cw2, eax
        fldcw cw2
        fistp r
        mov eax, dword ptr r
        and eax, 0xf
        mov outv, eax
        fldcw cw
    }
    return outv;
}

extern char gColModelSlots_cb9338[]; // 0xcb9338
// 0x70a9a0
void Func_70a9a0() {
    for (char* p = gColModelSlots_cb9338; (intptr_t)p < (intptr_t)(gColModelSlots_cb9338 + 0xc0); p += 0x30) {
        if (*(int*)(p + 0x2c) != 0)
            ((CColModel_41a*)p)->RemoveCollisionVolumes();
    }
}

// 0x70a9c0
int CVehicle::GetRemapIndex() {
    short* self = (short*)this;
    CVehMI* m = (CVehMI*)((char*)gModelInfos[self[0x11]]);
    int n = m->Func_4d2990();
    int i = 0;
    if (n > 0) {
        do {
            if (((short*)m)[0x17d + i] == self[0x2cc])
                return i;
            i++;
            n = m->Func_4d2990();
        } while (i < n);
    }
    return -1;
}

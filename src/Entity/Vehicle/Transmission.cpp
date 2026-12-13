// Boundary: unproven: objmap low confidence (run 0x70a21d-0x70ad60 has no RTTI row); the class is proven by the
// CTransmission:: mangled names of these functions. Car transmission (handling +0x2c).
#include "Vehicle.h"
#include "Trailer.h"
#include "Transmission.h"
#include "Vector.h"
#include "VehicleModelInfo.h"
#include "ColModel.h"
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
#include "AESound.h"
#include "DataGlobalsC.h"
#include "VehicleAnimGroup.h"
#include "DataGlobals.h"
#include "RideAnimData.h"

// Car transmission (handling +0x2c): 6 gears of 12 bytes {velocity, f4, f8}, gear count at
// +0x4a, max velocity at +0x58, value at +0x60. Gear speeds spread over the range.

// 0x70a220
CTransmission::CTransmission() {}
float* gGearCur_cb9210; // 0xcb9210
float* gGearPrev_cb920c; // 0xcb920c
// 0x70a230
void CTransmission::InitGears() {
    memset(this, 0, 0x48);
    unsigned char n = m_nNumberOfGears;
    float inv = 1.0f / (int)n;
    float t1 = 0.5f * inv * this->m_MaxVelocity;
    float t2 = this->m_MaxVelocity - t1;
    for (unsigned char i = 1; i <= n; i++) {
        float* g = &m_aGears[i].MaxVelocity;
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
    this->m_Velocity = speed;
    tTransmissionGear* g = &m_aGears[gear];
    if (g->ChangeUpVelocity < speed) {
        int n = m_nNumberOfGears;
        // clamp written through a copy, condition n < up: this gives the original's ecx/eax split and jge
        int up = gear + 1;
        if (n < up)
            up = n;
        gear = up;
    } else if (g->ChangeDownVelocity > speed) {
        // the expression is repeated instead of going through a local: only this keeps the original's
        // 32-bit sets/dec/and mask (a local lets the compiler narrow it to cl)
        gear = gear - 1 < 0 ? 0 : gear - 1;
    }
}

float gDriveAcceleration_cb9214; // 0xcb9214
float gDriveSpeedMultiplier_cb9218; // 0xcb9218
float gDriveSpeed_cb921c; // 0xcb921c
float gDriveInAirProgress_94b9a8 = 0.1f; // 0x94b9a8
float gDriveDampingBlend_94b9ac = 0.85f; // 0x94b9ac
float gDriveBoostSpeed_94b9b0 = 1.2f; // 0x94b9b0
float gDriveBoostPower_94b9b4 = 2.0f; // 0x94b9b4
float gDriveBoostShift_94b9b8 = 0.75f; // 0x94b9b8
float gDriveBoostDamping_94b9bc = 0.5f; // 0x94b9bc
float gDriveSpeedLimitBand_94b9d4 = 0.05f; // 0x94b9d4
extern float gTimeStep;                    // 0xc0fd50

// 0x70a3d0
float CTransmission::CalcDriveAcceleration(float* gas, unsigned char* gear, float*, float* speed,
                                           float* shiftProgress, float* shiftDamping, unsigned char driveWheels, unsigned char driveMode) {
    gDriveSpeed_cb921c = *speed;
    while (this->m_MaxReverseVelocity <= gDriveSpeed_cb921c && gDriveSpeed_cb921c <= this->m_MaxVelocity) {
        this->m_Velocity = gDriveSpeed_cb921c;
        unsigned char current = *gear;
        float* range = &m_aGears[current].MaxVelocity;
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

    unsigned char gearCount = m_nNumberOfGears;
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
                float* range = &m_aGears[*gear].MaxVelocity;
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

    float gearSpeed = m_aGears[*gear].MaxVelocity;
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

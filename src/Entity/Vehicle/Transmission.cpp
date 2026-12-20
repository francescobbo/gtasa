// The constructor at 0x70a220 follows the return from CTrain::ProcessControl at 0x70a21f.
// CTransmission car transmission (handling +0x2c). The end boundary is unproven.
#include "Transmission.h"
#include "DataGlobals.h"
#include "Vehicle.h"
#ifdef GTA_PORT
#include <math.h>
#include "Timer.h" // PortK()
#endif

// Car transmission (handling +0x2c): 6 gears of 12 bytes {velocity, f4, f8}, gear count at
// +0x4a, max velocity at +0x58, value at +0x60. Gear speeds spread over the range.

// the original reads 0.5f from a writable global (read here, never written)
float g_94b9d0 = 0.5f; // 0x94b9d0

float TRANSMISSION_FREE_ACCELERATION = 0.1f; // 0x94b9a8 (Transmission .data order)
float TRANSMISSION_SMOOTHER_FRAC = 0.85f; // 0x94b9ac
float TRANSMISSION_AI_CHEAT_MULT = 1.2f; // 0x94b9b0
float TRANSMISSION_NITROS_MULT = 2.0f; // 0x94b9b4
float TRANSMISSION_AI_CHEAT_INERTIA_MULT = 0.75f; // 0x94b9b8
float TRANSMISSION_NITROS_INERTIA_MULT = 0.5f; // 0x94b9bc
float gDriveSpeedLimitBand = 0.05f; // 0x94b9d4 (name from use)

// 0x70a220
CTransmission::CTransmission() {}
// 0x70a230
void CTransmission::InitGears() {
    static tTransmissionGear* pGearRatio0; // 0xcb9210
    static tTransmissionGear* pGearRatio1; // 0xcb920c
    memset(this, 0, 0x48);
    unsigned char n = m_nNumberOfGears;
    float inv = 1.0f / (int)n;
    float t1 = g_94b9d0 * inv * this->m_MaxVelocity;
    float t2 = this->m_MaxVelocity - t1;
    for (unsigned char i = 1; i <= n; i++) {
        float* g = &m_aGears[i].MaxVelocity;
        float* prev = g - 3;
        pGearRatio0 = (tTransmissionGear*)g;
        pGearRatio1 = (tTransmissionGear*)prev;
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

// 0x70a3d0
float CTransmission::CalcDriveAcceleration(float* gas, unsigned char* gear, float*, float* speed,
                                           float* shiftProgress, float* shiftDamping, unsigned char driveWheels, unsigned char driveMode) {
    static float fAcceleration; // 0xcb9214 fAcceleration in cTransmission::CalculateDriveAcceleration
    static float fCheat; // 0xcb9218 fCheat in cTransmission::CalculateDriveAcceleration
    static float fVelocity; // 0xcb921c fVelocity in cTransmission::CalculateDriveAcceleration
    fVelocity = *speed;
    while (this->m_MaxReverseVelocity <= fVelocity && fVelocity <= this->m_MaxVelocity) {
        this->m_Velocity = fVelocity;
        unsigned char current = *gear;
        float* range = &m_aGears[current].MaxVelocity;
        if (fVelocity <= range[1]) {
            if (range[2] <= fVelocity || current == 0 || (current == 1 && *gas >= 0.0f))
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
    if (!(this->m_MaxReverseVelocity <= fVelocity && fVelocity <= this->m_MaxVelocity))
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
    float power = driveMode == 2 ? TRANSMISSION_NITROS_MULT : 1.0f;
    fCheat = driveMode == 1 ? TRANSMISSION_AI_CHEAT_MULT : 1.0f;
    float speedMultiplier = fCheat;
    fAcceleration = (float)(gTimeStep *
                                        ((speedMultiplier * this->m_EngineAcceleration * power * multiplier) / 2.5) * *gas);

    if (shiftProgress && shiftDamping) {
        if (!driveWheels) {
            float progress = *shiftProgress + fabsf(*gas) * TRANSMISSION_FREE_ACCELERATION *
                                                  gTimeStep / this->m_EngineInertia;
            *shiftProgress = progress > 1.0f ? 1.0f : progress;
            *shiftDamping = 0.1f;
        } else {
            float progress;
            float interval;
            if (*gear <= 1) {
                float step = (float)((this->m_MaxVelocity / gearCount) * 0.33329999446868896);
                progress = *gear == 0 ? step - fVelocity : step + fVelocity;
                interval = *gear == 0 ? step - this->m_aGears[0].ChangeDownVelocity : step + this->m_aGears[1].ChangeUpVelocity;
            } else {
                float* range = &m_aGears[*gear].MaxVelocity;
                progress = fVelocity - range[2];
                interval = range[1] - range[2];
            }
            float change = progress / interval - *shiftProgress;
#ifdef GTA_PORT
            // Port: the change of the in-gear speed fraction is since the last frame, smaller at a smaller step, and
            // the 0.85 smoother below runs per frame (docs/fps V23): use the change of a 30 fps frame and raise the
            // smoother to the frame's scale.
            float portK = PortK();
            if (portK != 1.0f)
                change /= portK;
#endif
            if (driveMode == 1)
                change *= TRANSMISSION_AI_CHEAT_INERTIA_MULT;
            else if (driveMode == 2)
                change *= TRANSMISSION_NITROS_INERTIA_MULT;
            float damping = 1.0f - this->m_EngineInertia * change;
            if (damping > 1.0f) damping = 1.0f;
            if (damping < 0.1f) damping = 0.1f;
            float blend = TRANSMISSION_SMOOTHER_FRAC;
#ifdef GTA_PORT
            if (portK != 1.0f)
                blend = powf(blend, portK);
#endif
            damping = (float)(blend * *shiftDamping + damping * (1.0 - blend));
            fAcceleration *= damping;
            *shiftDamping = damping;
            *shiftProgress = progress / interval;
        }
    }

    float gearSpeed = m_aGears[*gear].MaxVelocity;
    float limit = gearSpeed * speedMultiplier;
    float excess = 0.0f;
    if (gearSpeed < 0.0f && fVelocity < limit)
        excess = limit - fVelocity;
    else if (gearSpeed > 0.0f && fVelocity > limit)
        excess = fVelocity - limit;
    if (excess > 0.0f) {
        float reduction = excess / gDriveSpeedLimitBand;
        if (reduction > 1.0f)
            reduction = 1.0f;
        fAcceleration = (float)((1.0 - reduction) * fAcceleration);
    }
    return fAcceleration;
}

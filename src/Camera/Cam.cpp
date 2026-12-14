#define DIRECTINPUT_VERSION 0x0800
#include "Common.h"
#include "ColourSet_577.h"
#include "ColPoint.h"
#include "Maths.h"
#include "tasks/TaskSimpleClasses.h"
#include "AEAudioPlatform.h"
#include "AEAudioData.h"
#include "DataGlobals.h"
#include "RdataConsts.h"
#include "IkMgr.h"
#include "tasks/TaskComplexClasses.h"
#include <stdio.h>
#include "PedIntelligence.h"
#include "RwCamera.h"
#include "Cam.h"
#include "Sprite2d.h"
#include "IdleCam.h"
#include "PedModelInfo.h"
#include "ColModel.h"
#include "Text.h"
#include "AudioEngine.h"
#include "Task.h"
#include "Pad.h"
#include "CCamAimRecord.h"
#include "KeyboardState.h"
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <new>
#include <windows.h>
#include <dinput.h>
#include "Matrix.h"
#include "Ped.h"
#include "Vehicle.h"
#include "RwGlobals.h"
#include "BaseModelInfo.h"
#include "StaticObjects.h"
#include "Camera.h"
#include "CCamSettings.h"
#include "ControllerCameraDrafts.h"
#include "RecordBuffer.h"
#include "PlayerInfo.h"
#include "Weapon.h"
#include "Clothes.h"
#include "Bike.h"
#include "Automobile.h"
#include "Directory.h"
#include "DirEntry.h"
#include "Wanted.h"
#include "ColSphere.h"
#include "ColData.h"
#include "Garage.h"
#include "CullZone.h"
#include "TaskManager.h"
#include "PlayerPed.h"
#include "ControllerConfig.h"
#include "MouseState.h"
#include "Timer.h"
#include "Zone.h"
#include "InterestingEvents.h"
#include "Im3DVertex.h"
#include "DataGlobalsC.h"
#include "AEAudioGameState.h"
#include "Pools.h"
#include "World.h"
#include "PsGlobal.h"
#include "rw_api.h"
#include "MenuMgr.h"
#include "Vector.h"
#include "HandlingMgr.h"
#include "BugstarInterface.h"
#include "BugstarMessage.h"
#include "VehicleModelInfo.h"
#include "AccidentManager.h"

// Boundary: CCam and CIdleCam functions of Cam.cpp (0x515c40-0x516ee0): a separate object from the 0x516f00 run (the original calls CIdleCam::Func_516700 from the 0x51b090 run, not inlined: keep them in separate TUs).
extern char g_bfc063;  // 0xbfc063
extern float gTimeStep;            // 0xc0fd50: frame time step (50 = 1 s)
float GetATanOfXY(float x, float y); // 0x54cbd0
extern float gTimeStep;  // 0xc0fd50
extern float gProbeGroundZ; // 0xbfd3a0 ground z (hit z, or the bbox bottom of a small hit model), >= 0
extern CCamShakeEntry_94 gCamTable_bfc0c0_5235[6];                  // 0xbfc0c0: six CCamShakeEntry_94 entries (see 0x51a240; the static initializer's count)
float Func_516610(float x, int n);   // 0x516610 x rounded at n decimals
void Func_5166b0(CVector* v, int n); // 0x5166b0 the same on a vector
float GetATanOfXY(float x, float y);                      // 0x54cbd0
float GetATanOfXY(float x, float y);                           // 0x54cbd0
void Func_516050(float target, float* cur, float* speed, float accel, float damp, bool isAngle); // 0x516050
float GetATanOfXY(float x, float y);                   // 0x54cbd0
extern float gShakeAngle; // 0xbfc06c shake angle (degrees)
extern float gNearClip;  // 0xccef2c
// the action names (GXT strings of 0x28 bytes from +0x22d, index (offset - 0x22d) / 0x28)
float GetATanOfXY(float, float); // 0x54cbd0
float Func_516610(float, int);  // 0x516610
float GetATanOfXY(float x, float y); // 0x54cbd0 (the angle of (x, y))

// 0x515c40
void Func_515c40(float a0) { gNearClip = a0; }

// 0x515c50
void Func_515c50(float a0) { gFarClip = a0; }

// 0x515c80
float Func_515c80(float x, float* intPart) {
    double i;
    double r = modf(x, &i);
    *intPart = (float)i;
    return (float)r;
}

// 0x515cb0
float Func_515cb0(float x) { return tan(x); }

// 0x515cd0
float Func_515cd0(float x) { return tan(x); }

// 0x515cf0
float Func_515cf0(float x) { return asin(x); }

// 0x515ed0
void CCam::Func_515ed0(int a0, char a1) {
    m_fRoll = a0;
    field_14 = a1;
}

// 0x515ef0
void CCam::Func_515ef0(char a0) { m_deltas.pos.field_z_b0 = a0; }

// 0x515f90
int Func_515f90(int a0) {
    if (a0 != g_93fda0 && a0 != g_93fda4 && a0 != g_93fda8 && a0 != g_93fe84 && a0 != g_93fe9c && a0 != g_93fdb0 && a0 != g_93fdb4 && a0 != g_93fea8 && a0 != g_93fd84 && a0 != g_93fd8c && a0 != g_93fd90 && a0 != g_93fd94 && a0 != g_93fd9c && a0 != g_93fd98) {
        return 0;
    }
    return 1;
}

// moves *cur towards target with the speed *speed, which itself approaches (target - *cur) * accel
// at rate damp; angles (isAngle) take the short way round; steps capped at 10
// 0x516050
void Func_516050(float target, float* cur, float* speed, float accel, float damp, bool isAngle) {
    float delta = target - *cur;
    if (isAngle) {
        while (delta >= PI)
            delta -= 2 * PI;
        while (delta < -PI)
            delta += 2 * PI;
    }
    float targetSpeed = delta * accel;
    float d = targetSpeed - *speed;
    if (0.0f > d)
        *speed -= fabs(d) * damp * gTimeStep;
    else
        *speed += fabs(d) * damp * gTimeStep;
    if (targetSpeed < 0.0f) {
        if (*speed < targetSpeed)
            *speed = targetSpeed;
    } else if (targetSpeed > 0.0f) {
        if (*speed > targetSpeed)
            *speed = targetSpeed;
    }
    float step = gTimeStep;
    if (step > 10.0)
        step = 10.0f;
    *cur += *speed * step;
}

// *a back into [-pi, pi)
// 0x516190
void Func_516190(float* a) {
    while (*a >= PI)
        *a -= 2 * PI;
    while (*a < -PI)
        *a += 2 * PI;
}

// the angle +0xbc back into [-pi, pi]
// 0x516200
void CCam::Func_516200() {
    if (m_fHorizontalAngle > PI)
        m_fHorizontalAngle -= 2 * PI;
    else if (m_fHorizontalAngle < -PI)
        m_fHorizontalAngle += 2 * PI;
}

// 0x516250
bool CCam::Func_516250(float* out) {
    if (m_pCamTargetEntity) {
        // +0x4a of the vehicle model info: its handling index
        CBaseModelInfo* mi = gModelInfos[m_pCamTargetEntity->m_modelIndex];
        int hi = (short)((CVehicleModelInfo*)mi)->m_nHandlingId; // the vehicle model's handling index (+0x4a, read signed)
        tBoatHandlingData* h = gHandlingMgr.GetBoatPointer(hi);
        if (h) {
            *out = h->m_fLookLRBehindCamHeight;
            return true;
        }
    }
    return false;
}

// up (+0x1b4) = z, front (+0x190) normalised (nudged off the vertical), up re-derived from
// front x (front x z)
// 0x516290
void CCam::GetVectorsReadyForRW() {
    CVector& up = this->m_vecUp;
    CVector& front = this->m_vecFront;
    up.x = 0.0f;
    up.y = 0.0f;
    up.z = 1.0f;
    front.Normalise();
    if (front.x == 0.0f && front.y == 0.0f) {
        front.x = 0.0001f;
        front.y = 0.0001f;
    }
    CVector tmp;
    CVector right = (tmp = CrossProduct(front, up));
    right.Normalise();
    up = (tmp = CrossProduct(right, front));
}

// a ped target's current weapon's +0x14 byte
// 0x516350
char CCam::Func_516350() {
    CEntity* t = m_pCamTargetEntity;
    if (t && t->m_type == 3) {
        CPed* ped = (CPed*)t;
        return ped->m_weapons[ped->m_currentWeaponSlot].field_14b;
    }
    return false;
}

// per-frame deltas against the previous call (function statics, latched on first use and reset on a
// cut, camera +0x2a): position +0x124, target +0x130, up +0x13c, fov +0x74, heading +0x44, elev +0x40
// 0x516380
void CCam::KeepTrackOfTheSpeed(CVector* pos, CVector* target, CVector* up, float* elev, float* heading, float* fov) {
    static CVector prevPos = *pos;
    static CVector prevTarget = *target;
    static CVector prevUp = *up;
    static float prevHeading = *heading;
    static float prevElev = *elev;
    static float prevFov = *fov;
    if (gCamera.m_bJust_Switched) {
        prevPos = *pos;
        prevTarget = *target;
        prevUp = *up;
    }
    m_deltas.pos.x = pos->x - prevPos.x;
    m_deltas.pos.y = pos->y - prevPos.y;
    m_deltas.pos.z = pos->z - prevPos.z; // sic: the float shares +0x12c with field_12c_b0 (Func_515ef0); the original does both
    m_deltas.target.x = target->x - prevTarget.x;
    m_deltas.target.y = target->y - prevTarget.y;
    m_deltas.target.z = target->z - prevTarget.z;
    m_deltas.up.x = up->x - prevUp.x;
    m_deltas.up.y = up->y - prevUp.y;
    m_deltas.up.z = up->z - prevUp.z;
    m_fFovSpeedOverOneFrame = *fov - prevFov;
    m_fBetaSpeedOverOneFrame = *heading - prevHeading;
    Func_516190(&m_fBetaSpeedOverOneFrame);
    m_fAlphaSpeedOverOneFrame = *elev - prevElev;
    Func_516190(&m_fAlphaSpeedOverOneFrame);
    prevPos = *pos;
    prevTarget = *target;
    prevUp = *up;
    prevHeading = *heading;
    prevElev = *elev;
    prevFov = *fov;
}

// x rounded at n decimals (half away from zero at digit n + 1)
// 0x516610
float Func_516610(float x, int n) {
    float v = x * (float)pow(10.0, (double)(n + 1));
    if (0.0f <= v)
        v += 5.0;
    else
        v -= 5.0;
    v /= 10.0;
    double ip;
    modf(v, &ip);
    float r = (float)ip;
    return r / (float)pow(10.0, (double)n);
}

// 0x5166b0
void Func_5166b0(CVector* p0, int a1) {
    p0->x = Func_516610(p0->x, a1);
    p0->y = Func_516610(p0->y, a1);
    p0->z = Func_516610(p0->z, a1);
}

// Resets the object; with a set, stamps pad 0's +0x120 with 0xc0fd74.
// 0x516700
void CIdleCam::Func_516700(bool a) {
    this->m_Target = 0;
    this->m_PositionToSlerpFrom.x = 0.0f;
    this->m_PositionToSlerpFrom.y = 0.0f;
    this->m_PositionToSlerpFrom.z = 0.0f;
    this->m_TimeSlerpStarted = -1.0f;
    this->field_2c = -1.0f;
    this->m_LastIdlePos.x = 0.0f;
    this->m_TimeLastTargetSelected = -1.0f;
    this->m_ZoomFrom = -1.0f;
    this->m_LastIdlePos.y = 0.0f;
    this->m_ZoomTo = -1.0f;
    this->m_TimeZoomStarted = -1.0f;
    this->m_LastIdlePos.z = 0.0f;
    this->m_TimeTargetEntityWasLastVisible = -1.0f;
    this->m_ZoomState = 0x3;
    this->field_54 = 0;
    this->m_CurFOV = 70.0f;
    this->field_78 = 0;
    this->m_bHasZoomedIn = 0;
    this->m_TimeLastZoomIn = -1.0f;
    this->field_24 = 1.0f;
    if (a)
        CPad::GetPad(0)->LastTimeTouched = gTimeMs;
}

// +0x94 counts the ms since pad 0's +0x120 stamp last changed (latched in +0x90)
// 0x5167b0
void CIdleCam::UpdateIdleTicker() {
    if (this->m_LastTimePadTouched == CPad::GetPad(0)->LastTimeTouched) {
        this->m_IdleTickerFrames += (unsigned int)(gTimeStep / 50.0 * 1000.0);
    } else {
        this->m_LastTimePadTouched = CPad::GetPad(0)->LastTimeTouched;
        this->m_IdleTickerFrames = 0;
    }
}

// 0x516850
void CIdleCam::Func_516850(CEntity* target) {
    float now = (float)gTimeMs;
    CEntity* old = m_Target;
    if (old) {
        this->m_PositionToSlerpFrom = this->m_LastIdlePos;
    } else {
        CCam* cam = this->m_Cam;
        float x = cam->m_vecSource.x + cam->m_vecFront.x;
        float y = cam->m_vecSource.y + cam->m_vecFront.y;
        float z = cam->m_vecSource.z + cam->m_vecFront.z;
        this->m_PositionToSlerpFrom.x = x;
        this->m_PositionToSlerpFrom.y = y;
        this->m_PositionToSlerpFrom.z = z;
    }
    if (target) {
        if (old)
            old->CleanUpOldReference(&m_Target);
        m_Target = target;
        target->RegisterReference(&m_Target);
    } else if (old) {
        old->CleanUpOldReference(&m_Target);
        m_Target = 0;
    }
    this->m_TimeSlerpStarted = now;
    this->field_54 = 0;
    this->m_TimeLastTargetSelected = now;
    this->m_bHasZoomedIn = 0;
}

// 0x516920
void __stdcall Func_516920(CVector* v, float* elevation, float* heading) {
    *heading = GetATanOfXY(v->x, v->y) + PI;
    float xy = v->y * v->y + v->x * v->x;
    *elevation = GetATanOfXY(v->z, sqrt(xy));
}

// the camera's per-model vehicle settings: 5 entries at +0xcf4 (model, three floats; filled once,
// +0xd44) and the current one +0xd48..+0xd50 for model +0xd54
// 0x516990
void CCamera::InitCameraVehicleTweaks() {
    this->field_d48 = 1.0f;
    this->field_d4c = 1.0f;
    this->field_d54 = -1;
    this->field_d50 = 0.0f;
    if (this->m_bCameraVehicleTweaksInitialized)
        return;
    for (int i = 0; i < 5; i++) {
        field_cf4[i].ModelID = -1;
        field_cf4[i].Dist = 1.0f;
        field_cf4[i].Alt = 1.0f;
        field_cf4[i].Angle = 0.0f;
    }
    this->field_cf4[0].ModelID = 0x1f5;
    this->field_cf4[0].Dist = 1.0f;
    this->field_cf4[0].Alt = 1.0f;
    this->field_cf4[0].Angle = 0.178997f;
    this->m_bCameraVehicleTweaksInitialized = 1;
}

// selects the entry for the vehicle's model (+0x22) when it changed
// 0x516a80
void CCamera::ApplyVehicleCameraTweaks(CEntity* veh) {
    if (veh->m_modelIndex == this->field_d54)
        return;
    InitCameraVehicleTweaks();
    for (int i = 0; i < 5; i++) {
        CamTweak* e = &field_cf4[i];
        if (e->ModelID >= 0 && e->ModelID == veh->m_modelIndex) {
            this->field_d48 = e->Dist;
            this->field_d54 = e->ModelID;
            this->field_d4c = e->Alt;
            this->field_d50 = e->Angle;
            return;
        }
    }
}

// behind a vehicle target: the heading eased towards the target's (its move direction when moving), the
// source pulled along on the circle of the current distance
// 0x516af0
bool CCam::RotCamIfInFrontCar(CVector* pos, float heading) {
    CEntity* t = m_pCamTargetEntity;
    if (t->m_type != 2)
        return false;
    if (!t->m_matrix) {
        t->AllocateMatrix();
        t->m_placement.UpdateMatrix(t->m_matrix);
    }
    CPhysical* ph = (CPhysical*)t;
    CMatrix* m = t->m_matrix;
    bool forward = false;
    float fwd = ph->m_vecMoveSpeed.y * m->up.y + m->up.x * ph->m_vecMoveSpeed.x + ph->m_vecMoveSpeed.z * m->up.z;
    if (fwd > (double)0.1f)
        forward = true;
    float sx = ph->m_vecMoveSpeed.x, sy = ph->m_vecMoveSpeed.y;
    float sp = sy * sy + sx * sx + 0.0f * 0.0f;
    if (sp > (double)0.0036f)
        heading = (atan2(-sx, sy) - HALF_PI);
    float dx = m_vecSource.x - pos->x, dy = m_vecSource.y - pos->y;
    float dist = sqrt(dy * dy + dx * dx);
    float* h = &m_fHorizontalAngle;
    float diff = heading - *h;
    while (diff > PI)
        diff = (diff - TWO_PI);
    while (diff < -PI)
        diff = (diff + TWO_PI);
    if (fabs(diff) > 0.34906578f && forward && !gCamera.m_bTransitionState)
        m_bFixingBeta = 1;
    char look;
    if (CPad::GetPad(0)->GetLookBehindForCar() || CPad::GetPad(0)->GetLookBehindForPed() || CPad::GetPad(0)->GetLookLeft() || CPad::GetPad(0)->GetLookRight() || m_nDirectionWasLooking == 3) {
        look = gCamera.m_bCamDirectlyBehind;
    } else {
        look = 1;
        gCamera.m_bCamDirectlyBehind = 1;
    }
    char back = gCamera.m_bCamDirectlyInFront;
    if (!m_bFixingBeta && !gCamera.m_bUseTransitionBeta && !look && !back)
        return false;
    bool active = false;
    if ((look == 1 || back == 1 || gCamera.m_bUseTransitionBeta == 1) && &gCamera.m_cams[gCamera.m_nActiveCam] == this)
        active = true;
    if (m_bFixingBeta || active) {
        Func_516050(heading, h, &m_fBetaSpeed, 0.1f, 0.003f, 1);
        if (gCamera.m_bCamDirectlyBehind == 1 && &gCamera.m_cams[gCamera.m_nActiveCam] == this)
            *h = heading;
        if (gCamera.m_bCamDirectlyInFront == 1 && &gCamera.m_cams[gCamera.m_nActiveCam] == this)
            *h = (heading + PI);
        if (gCamera.m_bUseTransitionBeta && &gCamera.m_cams[gCamera.m_nActiveCam] == this)
            *h = m_fTransitionBeta;
        float ox = -cos(*h) * dist;
        float oy = -sin(*h) * dist;
        m_vecSource.x = pos->x - ox;
        m_vecSource.y = pos->y - oy;
        diff = heading - *h;
        while (diff > PI)
            diff = (diff - TWO_PI);
        while (diff < -PI)
            diff = (diff + TWO_PI);
        if (fabs(diff) < (PI * 2.0f / 180.0f))
            m_bFixingBeta = 0;
    }
    gCamera.m_bCamDirectlyBehind = 0;
    return true;
}

// 0x516ee0
bool CCam::Using3rdPersonMouseCam() {
    if (g_bfc063 && m_nMode == 4) {
        return true;
    }
    return false;
}

// Small out-of-line accessors recovered from retail; original owning type is unestablished.
extern float gFov; // 0x94cc04
// 0x515c60
float Func_515c60() { return gFov; }

extern float gAspectRatio; // 0xccef30 name: Android CDraw::ms_fAspectRatio (0x734240 = CalculateAspectRatio)
// 0x515c70
float Func_515c70() { return gAspectRatio; }

extern float gLodDistScale; // 0x940130 name: Android CRenderer::ms_lodDistScale (1.2f; the menu's draw distance, scales the camera's LOD multiplier)
// 0x515f10
float Func_515f10() { return gLodDistScale; }

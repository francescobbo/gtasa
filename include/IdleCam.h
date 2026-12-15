#pragma once
#include "Vector.h"
#include <string.h>

class CEntity;
class CCam;

// The idle camera, the global object at 0x93f2d0 (TheCamera.m_IdleCam). Name and field names from gta-reversed
// CIdleCam (size 0x9c); offsets match every access in Camera.cpp.
// Matching: the global initializer copies each vector through the same stack
// temporary. Keep the bitwise copy so real CVector constructors do not fold those
// writes into static data and lose 0x89a900's existing match.
inline CVector IdleCamVector(float x, float y, float z) {
    float components[3] = {x, y, z};
    CVector v;
    memcpy(&v, components, sizeof v);
    return v;
}

class CIdleCam {
public:
    // An aggregate with a brace initializer (gIdleCam): .data holds the constant members, the static initializer
    // 0x89a900 writes only the two vectors (one reused temporary); the empty dtor is its atexit 0x89d630.
    ~CIdleCam() {}
    void VectorToAnglesRotXRotZ(CVector* v, float* elevation, float* heading); // 0x516920
    CIdleCam* InitAndReturnSelf();           // 0x5247c0 Init(), returns this: ctor-shaped but not the ctor the global uses, unreferenced
    __declspec(noinline) void Init();  // 0x51b090 the defaults, then Reset(false) (name from gta-reversed)
    void ProcessTarget();              // 0x524900 keeps or picks the target: the interesting event's entity, else the player (name from gta-reversed)
    void Reset(bool a);        // 0x516700 Reset(resetControls)
    void SetTarget(CEntity* target); // 0x516850 SetTarget
    void UpdateIdleTicker();                // 0x5167b0 ProcessIdleCamTicker
    void FinaliseIdleCamera(float x, float y, float z);                     // 0x51b130 (writes m_Cam +0x190/+0x198) (gta-reversed, by behaviour)
    void GetLookAtPositionOnTarget(CEntity* entity, CVector* out);               // 0x51b4e0 (thiscall, ecx unused; entity position -> out) (gta-reversed, by behaviour)
    unsigned short IsTargetValid(CEntity* entity);                         // 0x5247d0 (gta-reversed, by behaviour)
    double ProcessSlerp(float* o1, float* o2);                       // 0x524aa0 (gta-reversed, by behaviour)
    void ProcessFOVZoom(float t);                                      // 0x524cf0 (gta-reversed, by behaviour)
    void Run();                                             // 0x52aa20 (ecx = 0x93f2d0 at 0x530765)
    bool Process();                                             // 0x5306d0 resets (0x516700), stamps +0x2c, restarts with the player (0x516850); true if it ran

    CEntity* m_Target; // +0x0 (referenced)
    CVector m_PositionToSlerpFrom; // +0x4 gta-reversed name (by use: SetTarget stores the camera position here, Reset zeroes it)
    float m_TimeSlerpStarted; // +0x10 gta-reversed name (by use: SetTarget stores now, Reset stores -1)
    float m_SlerpDuration; // +0x14 (Init 0x51b090 sets 2000)
    CVector m_LastIdlePos; // +0x18 gta-reversed name (by use: SetTarget copies it to m_PositionToSlerpFrom as int bits)
    // Idle timings, LOS counters and zoom flags follow Android Core/Camera.cpp CIdleCam.
    float m_SlerpTime; // +0x24 written by 0x52aa20 (the result of 0x524aa0)
    float m_TimeControlsIdleForIdleToKickIn; // +0x28 (Init: 90000)
    float m_TimeIdleCamStarted; // +0x2c the time stamp 0x52aa20 subtracts from the time (also 0x5306d0)
    unsigned m_LastFrameProcessed; // +0x30 a frame counter stamp (0x5306d0 compares it with CTimer::m_FrameCounter - 1, then stores CTimer::m_FrameCounter)
    float m_TimeLastTargetSelected; // +0x34 (0x524900 subtracts it from the game time)
    float m_TimeMinimumToLookAtSomething; // +0x38 (Init: 5000)
    float m_TimeTargetEntityWasLastVisible; // +0x3c gta-reversed name (by use: Reset stores -1)
    float m_TimeToConsiderNonVisibleEntityAsOccluded; // +0x40 (Init: 3000)
    float m_DistTooClose;     // +0x44 (Init: 4)
    float m_DistStartFOVZoom; // +0x48 (Init: 15)
    float m_DistTooFar;       // +0x4c (Init: 80)
    int m_TargetLOSFramesToReject; // +0x50 compared with the counter below (0x5247d0); Init: 14 (gta-reversed m_TargetLOSFramestoReject)
    int m_TargetLOSCounter; // +0x54 a counter (0x5247d0, 0x524cf0)
    int m_ZoomState; // +0x58 (0x524900 compares it with 3; gta-reversed ZoomState)
    float m_ZoomFrom;        // +0x5c gta-reversed name (by use: Reset stores -1)
    float m_ZoomTo;          // +0x60 gta-reversed name (by use: Reset stores -1)
    float m_TimeZoomStarted; // +0x64 gta-reversed name (by use: Reset stores -1)
    float m_ZoomNearest;  // +0x68 (Init: m_DistStartFOVZoom)
    float m_ZoomFarthest; // +0x6c (Init: 70)
    float m_CurFOV; // +0x70
    float m_DurationFOVZoom; // +0x74 (Init: 1000)
    unsigned char m_bForceAZoomOut; // +0x78 set by 0x5306d0, 0x524cf0, cleared by 0x524cf0
    bool m_bHasZoomedIn; // +0x79 gta-reversed name (by use: Reset clears it with the short at +0x78, SetTarget clears it)
    char pad_7a[0x2];    // +0x7a
    float m_TimeBeforeNewZoomIn; // +0x7c (Init: 12000)
    float m_TimeLastZoomIn; // +0x80 (gta-reversed m_TimeLastZoomIn, same offset; Reset 0x516700 stores -1)
    float m_IncreaseMinimumTimeFactorForZoomedIn; // +0x84 (Init: 2; 0x524900 divides the elapsed time by it)
    float m_DegreeShakeIdleCam; // +0x88 (Init: 1)
    float m_ShakeBuildUpTime; // +0x8c a duration: 0x52aa20 divides the elapsed time by it (gta-reversed m_ShakeBuildUpTime; Init copies +0x40)
    int m_LastTimePadTouched; // +0x90
    int m_IdleTickerFrames;   // +0x94
    CCam* m_Cam;              // +0x98
};
typedef char CIdleCam_size_check[sizeof(CIdleCam) == 0x9c || sizeof(void*) != 4 ? 1 : -1];

extern CIdleCam gIdleCam; // 0x93f2d0

#pragma once

class CEntity;
class CCam;

// The idle camera, the global object at 0x93f2d0 (TheCamera.m_IdleCam). Name and field names from gta-reversed
// CIdleCam (size 0x9c); offsets match every access in unit_5154c2.cpp.
class CIdleCam {
public:
    CIdleCam();                        // 0x5247c0 (gta-reversed CIdleCam::CIdleCam: Init)
    __declspec(noinline) void Init();  // 0x51b090 the defaults, then Reset(false) (name from gta-reversed)
    void ProcessTarget();              // 0x524900 keeps or picks the target: the interesting event's entity, else the player (name from gta-reversed)
    void Func_516700(bool a);        // 0x516700 Reset(resetControls)
    void Func_516850(CEntity* target); // 0x516850 SetTarget
    void Func_5167b0();                // 0x5167b0 ProcessIdleCamTicker
    void Func_51b130(float x, float y, float z);                     // 0x51b130 (writes m_Cam +0x190/+0x198)
    void Func_51b4e0(int entity, unsigned int* out);                // 0x51b4e0 (thiscall, ecx unused; entity position -> out)
    unsigned short Func_5247d0(int entity);                         // 0x5247d0
    double Func_524aa0(float* o1, float* o2);                       // 0x524aa0
    void Func_524cf0(float t);                                      // 0x524cf0
    void Func_52aa20();                                             // 0x52aa20 (ecx = 0x93f2d0 at 0x530765)
    bool Func_5306d0();                                             // 0x5306d0 resets (0x516700), stamps +0x2c, restarts with the player (0x516850); true if it ran

    CEntity* m_Target; // +0x0 (referenced)
    char pad_4[0x14 - 4];
    float m_SlerpDuration; // +0x14 (Init 0x51b090 sets 2000)
    char pad_18[0x24 - 0x18];
    float field_24; // +0x24 written by 0x52aa20 (the result of 0x524aa0)
    float m_TimeControlsIdleForIdleToKickIn; // +0x28 (Init: 90000)
    float field_2c; // +0x2c the time stamp 0x52aa20 subtracts from the time (also 0x5306d0)
    char pad_30[0x34 - 0x30];
    float m_TimeLastTargetSelected; // +0x34 (0x524900 subtracts it from the game time)
    float m_TimeMinimumToLookAtSomething; // +0x38 (Init: 5000)
    char pad_3c[4];
    float m_TimeToConsiderNonVisibleEntityAsOccluded; // +0x40 (Init: 3000)
    float m_DistTooClose;     // +0x44 (Init: 4)
    float m_DistStartFOVZoom; // +0x48 (Init: 15)
    float m_DistTooFar;       // +0x4c (Init: 80)
    int field_50; // +0x50 compared with the counter below (0x5247d0); Init: 14 (gta-reversed m_TargetLOSFramestoReject)
    int field_54; // +0x54 a counter (0x5247d0, 0x524cf0)
    int m_ZoomState; // +0x58 (0x524900 compares it with 3; gta-reversed ZoomState)
    char pad_5c[0x68 - 0x5c];
    float m_ZoomNearest;  // +0x68 (Init: m_DistStartFOVZoom)
    float m_ZoomFarthest; // +0x6c (Init: 70)
    float m_CurFOV; // +0x70
    float m_DurationFOVZoom; // +0x74 (Init: 1000)
    unsigned char field_78; // +0x78 set by 0x5306d0, 0x524cf0, cleared by 0x524cf0
    char pad_79[0x7c - 0x79];
    float m_TimeBeforeNewZoomIn; // +0x7c (Init: 12000)
    char pad_80[4];
    float m_IncreaseMinimumTimeFactorForZoomedIn; // +0x84 (Init: 2; 0x524900 divides the elapsed time by it)
    float m_DegreeShakeIdleCam; // +0x88 (Init: 1)
    float field_8c; // +0x8c a duration: 0x52aa20 divides the elapsed time by it (gta-reversed m_ShakeBuildUpTime; Init copies +0x40)
    int m_LastTimePadTouched; // +0x90
    int m_IdleTickerFrames;   // +0x94
    CCam* m_Cam;              // +0x98
};
typedef char CIdleCam_size_check[sizeof(CIdleCam) == 0x9c || sizeof(void*) != 4 ? 1 : -1];

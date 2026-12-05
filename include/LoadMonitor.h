#pragma once
// CLoadMonitor: the object at 0xbffc28. Name and field roles from gta-reversed's CLoadMonitor
// (LoadMonitor.cpp), matched by behaviour: the same four load types, peak levels 15/20/10/50 set by the
// ctor (0x54d100), BeginFrame/StartTimer/EndTimer/EndFrame doing the same work as 0x54d1a0/0x54d1c0/
// 0x54d1e0/0x54d210. The size is not proved (the original's graph fields after +0x11c are untouched by
// the code written so far), so there is no size check.
class CLoadMonitor {
public:
    CLoadMonitor(); // 0x54d100
    ~CLoadMonitor() {}
    __declspec(noinline) void BeginFrame(); // 0x54d1a0
    void StartTimer(int i);                 // 0x54d1c0
    void EndTimer(int i);                   // 0x54d1e0
    __declspec(noinline) void EndFrame();   // 0x54d210 per-second averages and the load level +0x14
    int m_bInFrame;                         // +0x0
    int m_bUseLoadMonitor;                  // +0x4
    int m_bForceProcLevel;                  // +0x8 forces the load level (+0x14 = +0x18)
    int m_DisplayType;                      // +0xc
    int m_VarConsoleDisplayType;            // +0x10
    int m_eProcLevel;                       // +0x14 (0..2)
    int m_eProcLevelToForce;                // +0x18
    unsigned char m_bEnableAmbientCrime;    // +0x1c
    char pad_1d[3];
    int m_LastTime;                        // +0x20
    int m_NumFramesThisSec;                // +0x24
    int m_FPS;                             // +0x28
    int m_iStartTimes[4];                  // +0x2c
    int m_iCyclesThisFrame[4];             // +0x3c
    int m_iMaxCycles[4];                   // +0x4c
    float m_fSmoothedValues[4];            // +0x5c
    float m_fPeakLevels[4];                // +0x6c
    float m_fNormalizedPeakRangeValues[4]; // +0x7c
    float m_fAveragedCyclesThisSecond[4];  // +0x8c
    int m_iCyclesHistory[4][8];            // +0x9c
};
extern CLoadMonitor g_bffc28; // 0xbffc28

#pragma once

class CEntity;
class CCam;

// The idle camera, the global object at 0x93f2d0 (TheCamera.m_IdleCam). Name and field names from gta-reversed
// CIdleCam (size 0x9c); offsets match every access in unit_5154c2.cpp.
class CIdleCam {
public:
    void Func_516700(bool a);          // 0x516700 Reset(resetControls)
    void Func_516850(CEntity* target); // 0x516850 SetTarget
    void Func_5167b0();                // 0x5167b0 ProcessIdleCamTicker

    CEntity* m_Target;                 // +0x0 (referenced)
    char pad_4[0x70 - 4];
    float m_CurFOV;                    // +0x70
    char pad_74[0x90 - 0x74];
    int m_LastTimePadTouched;          // +0x90
    int m_IdleTickerFrames;            // +0x94
    CCam* m_Cam;                       // +0x98
};
typedef char CIdleCam_size_check[sizeof(CIdleCam) == 0x9c || sizeof(void*) != 4 ? 1 : -1];

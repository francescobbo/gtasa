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
    void Func_51b130(float x, float y, float z);                     // 0x51b130 (writes m_Cam +0x190/+0x198)
    void Func_51b4e0(int entity, unsigned int* out);                // 0x51b4e0 (thiscall, ecx unused; entity position -> out)
    unsigned short Func_5247d0(int entity);                         // 0x5247d0
    double Func_524aa0(float* o1, float* o2);                       // 0x524aa0
    void Func_524cf0(float t);                                      // 0x524cf0
    void Func_52aa20();                                             // 0x52aa20 (ecx = 0x93f2d0 at 0x530765)
    bool Func_5306d0();                                             // 0x5306d0 resets (0x516700), stamps +0x2c, restarts with the player (0x516850); true if it ran

    CEntity* m_Target; // +0x0 (referenced)
    char pad_4[0x24 - 4];
    float field_24; // +0x24 written by 0x52aa20 (the result of 0x524aa0)
    char pad_28[4];
    float field_2c; // +0x2c the time stamp 0x52aa20 subtracts from the time (also 0x5306d0)
    char pad_30[0x50 - 0x30];
    int field_50; // +0x50 compared with the counter below (0x5247d0)
    int field_54; // +0x54 a counter (0x5247d0, 0x524cf0)
    char pad_58[0x70 - 0x58];
    float m_CurFOV; // +0x70
    char pad_74[4];
    unsigned char field_78; // +0x78 set by 0x5306d0, 0x524cf0, cleared by 0x524cf0
    char pad_79[0x8c - 0x79];
    float field_8c; // +0x8c a duration: 0x52aa20 divides the elapsed time by it
    int m_LastTimePadTouched; // +0x90
    int m_IdleTickerFrames;   // +0x94
    CCam* m_Cam;              // +0x98
};
typedef char CIdleCam_size_check[sizeof(CIdleCam) == 0x9c || sizeof(void*) != 4 ? 1 : -1];

#pragma once
class CAutomobile;
// CDamageManager inferred from damage behaviour/reference names. v3.0 reset/getters and
// the 0x18-byte save/load copy prove the fields below; the leading word remains unnamed.
class CDamageManager {
public:
    // Method names below: correlated by behaviour.
    CDamageManager* Func_6cde90();            // 0x6cde90 the ctor body (Reset(); the float at +0x0 = 0.5f; returns this). A method, not a ctor: CAutomobile's inlined member init must stay as it is
    void Reset();                                // 0x6f53d0
    int GetLightStatus(int lamp);                   // 0x6f5420 2-bit field of m_nLightsStatus
    unsigned GetPanelStatus(int part);              // 0x6f5470 4-bit field of m_nPanelsStatus
    void SetWheelStatus(int wheel, char status); // 0x6f5490
    void SetDoorStatus_Component(int door, int state);       // 0x6f54e0 door ids 8..11 -> m_aDoorsStatus[2..5]
    int GetDoorStatus(int door);                   // 0x6f5530 door 0..5, else 4
    int GetDoorStatus_Component(int door);                   // 0x6f5550 door ids 8..11, else 4
    void SetEngineStatus(int state);                 // 0x6f55a0 m_nEngineStatus, capped at 250
    bool ProgressWheelDamage(unsigned char wheel);       // 0x6f5750 wheel status + 1 unless it is 2
    unsigned int ApplyDamage(CAutomobile* vehicle, int component, float damage, float mult); // 0x6f57d0 (vehicle = the CAutomobile address)
    int GetWheelStatus(int wheel);               // 0x6f54b0, zero-extends the byte at +5+wheel
    void FuckCarCompletely(bool skip);           // 0x6f5910
    unsigned int ProgressDoorDamage(unsigned char door, CAutomobile* vehicle); // 0x6f5620 door status step; vehicle = the CAutomobile address
    unsigned int ProgressPanelDamage(char panel);        // 0x6f56d0 panel status step
    bool ProgressAeroplaneDamage(char light);                // 0x6f5780 light status step
    static unsigned int GetCarNodeIndexFromPanel(unsigned int panel); // 0x6f59e0 (cdecl)
    static unsigned int GetCarNodeIndexFromDoor(unsigned int door);   // 0x6f5a40 (cdecl)
    void SetDoorStatus(int door, char status);   // 0x6f54c0 sets m_aDoorsStatus[door] (door <= 5 only)
    int GetEngineStatus();                           // 0x6f55c0 engine state (m_nEngineStatus)
    void SetLightStatus(char param_2, int param_3); // 0x6f53f0: 2-bit field of m_nLightsStatus
    void SetPanelStatus(char param_2, int param_3); // 0x6f5440: 4-bit field of m_nPanelsStatus
    void SetAeroplaneCompStatus(char param_2, int param_3); // 0x6f55d0: 2-bit field at +0x14 (index - 0xc)
    unsigned int GetAeroplaneCompStatus(char param_2);      // 0x6f5600
    float m_fWheelDamageEffect;                  // +0x0 float, 0.5f in the CAutomobile ctor (0x6def80), scales wheel traction in Automobile.cpp
    unsigned char m_nEngineStatus;               // +0x4
    unsigned char m_anWheelsStatus[4];           // +0x5
    unsigned char m_aDoorsStatus[6];             // +0x9
    char pad_f;
    unsigned m_nLightsStatus; // +0x10
    unsigned m_nPanelsStatus; // +0x14
};
typedef char CDamageManager_size_check[sizeof(CDamageManager) == 0x18 || sizeof(void*) != 4 ? 1 : -1];
typedef CDamageManager CDamageMgr; // legacy shared spelling

// declared for the units that call them (tools/declhome.py --move)
bool __stdcall Func_6f5330(int a0, unsigned int* a1, char* a2);
extern float gDamageGroupFactor[7];
extern float gDoorMaxSpeed_6f5;
extern float gDoorOpenThreshold_6f5;
extern float gPanelDamping;
extern float gPanelDampingMode2;
extern float g_94a6bc;
extern float g_94a6c0;
extern float g_94a6c8;

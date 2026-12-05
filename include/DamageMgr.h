#pragma once
// CDamageManager inferred from damage behaviour/reference names. v3.0 reset/getters and
// the 0x18-byte save/load copy prove the fields below; the leading word remains unnamed.
class CDamageManager {
public:
    CDamageManager* Func_6cde90();               // 0x6cde90 the ctor body (Reset(); the float at +0x0 = 0.5f; returns this). A method, not a ctor: CAutomobile's inlined member init must stay as it is
    void Reset();                                // 0x6f53d0
    int Func_6f5420(int lamp);                   // 0x6f5420 2-bit field of m_nLightsStatus
    unsigned Func_6f5470(int part);              // 0x6f5470 4-bit field of m_nPanelsStatus
    void SetWheelStatus(int wheel, char status); // 0x6f5490 (same address: SetWheelStatus_6f5490 in Unk_unit_6cfae0.h)
    void Func_6f54e0(int door, int state);       // 0x6f54e0 door ids 8..11 -> m_aDoorsStatus[2..5]
    int Func_6f5530(int door);                   // 0x6f5530 door 0..5, else 4
    int Func_6f5550(int door);                   // 0x6f5550 door ids 8..11, else 4
    void Func_6f55a0(int state);                 // 0x6f55a0 m_nEngineStatus, capped at 250
    bool Func_6f5750(unsigned char wheel);       // 0x6f5750 wheel status + 1 unless it is 2
    unsigned int Func_6f57d0(void* vehicle, int component, float damage, float mult); // 0x6f57d0 (defined as CBranchBulkView_6f3e47::Func_6f57d0; ecx = this)
    int GetWheelStatus(int wheel);               // 0x6f54b0, zero-extends the byte at +5+wheel
    void Func_6f5910(bool skip);                 // 0x6f5910 (same address: FuckCarCompletely_6f5910 in Unk_unit_6cfae0.h)
    void Func_6f54c0(int door, char status);   // 0x6f54c0 sets m_aDoorsStatus[door] (door <= 5 only)
    int Func_6f55c0();                           // 0x6f55c0 engine state (m_nEngineStatus)
    void Func_6f53f0(char param_2, int param_3); // 0x6f53f0: 2-bit field of m_nLightsStatus
    void Func_6f5440(char param_2, int param_3); // 0x6f5440: 4-bit field of m_nPanelsStatus
    void Func_6f55d0(char param_2, int param_3); // 0x6f55d0: 2-bit field at +0x14 (index - 0xc)
    unsigned int Func_6f5600(char param_2);      // 0x6f5600
    char pad_0[4];                               // +0x0 a float (0.5f from the ctor 0x6cde90); kept as char[4]: Automobile.cpp reaches it as pad_0
    unsigned char m_nEngineStatus;               // +0x4
    unsigned char m_anWheelsStatus[4];           // +0x5
    unsigned char m_aDoorsStatus[6];             // +0x9
    char pad_f;
    unsigned m_nLightsStatus; // +0x10
    unsigned m_nPanelsStatus; // +0x14
};
typedef char CDamageManager_size_check[sizeof(CDamageManager) == 0x18 || sizeof(void*) != 4 ? 1 : -1];
typedef CDamageManager CDamageMgr; // legacy shared spelling

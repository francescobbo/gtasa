#pragma once
// CDamageManager inferred from damage behaviour/reference names. v3.0 reset/getters and
// the 0x18-byte save/load copy prove the fields below; the leading word remains unnamed.
class CDamageManager {
public:
    int GetWheelStatus(int wheel);               // 0x6f54b0, zero-extends the byte at +5+wheel
    void Func_6f53f0(char param_2, int param_3); // 0x6f53f0: 2-bit field of m_nLightsStatus
    void Func_6f5440(char param_2, int param_3); // 0x6f5440: 4-bit field of m_nPanelsStatus
    void Func_6f55d0(char param_2, int param_3); // 0x6f55d0: 2-bit field at +0x14 (index - 0xc)
    unsigned int Func_6f5600(char param_2);      // 0x6f5600
    char pad_0[4];
    unsigned char m_nEngineStatus;     // +0x4
    unsigned char m_anWheelsStatus[4]; // +0x5
    unsigned char m_aDoorsStatus[6];   // +0x9
    char pad_f;
    unsigned m_nLightsStatus; // +0x10
    unsigned m_nPanelsStatus; // +0x14
};
typedef char CDamageManager_size_check[sizeof(CDamageManager) == 0x18 || sizeof(void*) != 4 ? 1 : -1];
typedef CDamageManager CDamageMgr; // legacy shared spelling

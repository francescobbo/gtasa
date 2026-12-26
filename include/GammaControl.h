#pragma once
// The brightness setting through the D3D device's gamma ramp: the object at 0xd1dc80 (0x10 bytes; the next
// global, the pad array, starts at 0xd1dc90). Class name inferred from behaviour (no RTTI).
class CGammaControl {
public:
    void Init();                                  // 0x77b020
    void SetBrightness(float brightness, bool force); // 0x77b0b0
    int m_enabled;       // +0x0: the device reports full-screen gamma or gamma calibration
    float field_4;       // +0x4: 0.5f stored by Init and WinMain, never read (no name: no evidence)
    float m_applied;     // +0x8: applied value
    float m_requested;   // +0xc: requested value
};
typedef char CGammaControl_size_check[sizeof(CGammaControl) == 0x10 || sizeof(void*) != 4 ? 1 : -1];

extern CGammaControl gGammaControl; // 0xd1dc80

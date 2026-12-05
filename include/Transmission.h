#pragma once
// Names follow the reference transmission; layout is corroborated by v3.0 InitGears/CalcGear
// and the vehicle-audio consumers. The one constructor (0x70a220) is empty: it exists in the original, so
// the handling containers call it (0x6f84d0, 0x6f8950).
struct tTransmissionGear {
    float MaxVelocity;        // +0x0
    float ChangeUpVelocity;   // +0x4
    float ChangeDownVelocity; // +0x8
};
typedef char tTransmissionGear_size_check[sizeof(tTransmissionGear) == 0xc || sizeof(void*) != 4 ? 1 : -1];
class CTransmission {
public:
    CTransmission(); // 0x70a220 (empty)
    tTransmissionGear m_aGears[6]; // +0x0, reverse then forward gears
    unsigned char m_nDriveType;     // +0x48 F/R/4
    unsigned char m_nEngineType;    // +0x49 P/D/E
    unsigned char m_nNumberOfGears; // +0x4a
    char pad_4b;
    unsigned m_handlingFlags;                        // +0x4c
    float m_EngineAcceleration;                      // +0x50
    float m_EngineInertia;                           // +0x54
    float m_MaxVelocity;                             // +0x58
    float m_MaxFlatVelocity;                         // +0x5c
    float m_MaxReverseVelocity;                      // +0x60
    float m_Velocity;                                // +0x64
    void InitGears();                                // 0x70a230
    void CalcGear(float speed, unsigned char& gear); // 0x70a320
    float CalcDriveAcceleration(float* gas, unsigned char* gear, float* gearTimer, float* speed,
                                float* shiftProgress, float* shiftDamping, unsigned char driveWheels,
                                unsigned char driveMode); // 0x70a3d0
};
typedef char CTransmission_size_check[sizeof(CTransmission) == 0x68 || sizeof(void*) != 4 ? 1 : -1];

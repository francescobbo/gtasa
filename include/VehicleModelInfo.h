#pragma once
#include "Vector.h"
// the model's dummy positions etc. (gta-reversed CVehicleStructure; only what code here uses)
struct CVehicleStructure {
    CVector m_avDummyPos[8]; // +0x0 (7: engine)
};
// CVehicleModelInfo: shared class of the units' copies CVehicleModelInfo_431, CVehicleModelInfo_70b (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CVehicleModelInfo {
public:
    int Func_548ae0(int i);                                                              // 0x548ae0 &m_pVehicleStruct->m_avDummyPos[i] (returned as an int)
    void SetColours(unsigned char a, unsigned char b, unsigned char c, unsigned char d); // 0x4d27b0 (from Object.cpp)
    char pad_0[0x3c];                                                                    // CClumpModelInfo, plate, game name
    int m_nVehicleType;                                                                  // +0x3c gta-reversed eVehicleType (paired by offset: wheel sizes follow at +0x40); 6 / 8 tested by SetClumpModelInfo 0x767fb0
    float m_fWheelSizeFront;                                                             // +0x40 gta-reversed
    float m_fWheelSizeRear;                                                              // +0x44 gta-reversed
    char pad_48[0x4a - 0x48];
    unsigned short m_nHandlingId; // +0x4a gta-reversed (paired by offset: +0x4c m_nNumDoors, +0x4d m_nVehicleClass); scripts read its low byte
    char pad_4c[1];
    signed char m_nVehicleClass; // +0x4d gta-reversed eVehicleClass (read as a signed char)
    char pad_4e[0x58 - 0x4e];
    float m_fBikeSteerAngle;                    // +0x58 gta-reversed (999.99 until set, VehicleModelInfo.cpp Init)
    struct CVehicleStructure* m_pVehicleStruct; // +0x5c gta-reversed
    char pad_60[0x2d0 - 0x60];
    unsigned char m_nNumColorVariations; // +0x2d0 gta-reversed (after field_60[464], m_apDirtMaterials[32] and the four 8-byte colour tables)
};

#pragma once
#include "Vector.h"
// the model's dummy positions etc. (gta-reversed CVehicleStructure; only what code here uses)
struct CVehicleStructure {
    CVector m_avDummyPos[8]; // +0x0 (7: engine)
    char pad_60[0x310 - 0x60];
    int field_310; // +0x310 flag word: bit N tested by CVehicleModelInfo::Func_6ce0f0 (asm 0x6ce0f0)
};
// CVehicleModelInfo: shared class of the units' copies CVehicleModelInfo_431, CVehicleModelInfo_70b (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CVehicleModelInfo {
public:
    int Func_548ae0(int i);                                                              // 0x548ae0 &m_pVehicleStruct->m_avDummyPos[i] (returned as an int)
    void SetColours(unsigned char a, unsigned char b, unsigned char c, unsigned char d); // 0x4d27b0 (from Object.cpp)
    char Func_6ce0f0(int a0);                                                            // 0x6ce0f0 bit a0 of m_pVehicleStruct->field_310 (from unit_6ce0a7.cpp)
    void Func_4d2040(int i, CVector* out, bool local);                                   // 0x4d2040 the position of wheel i (the model's, or the world's)
    float Func_6ce0b0(bool front);                                                     // 0x6ce0b0 front ? m_fWheelSizeFront : m_fWheelSizeRear (from unit_6ce0a7.cpp)
    char* Func_4d2c60(); // 0x4d2c60 the 8-char plate text at +0x28, 0 when empty (from Vehicle.cpp)
    void Func_422310(); // 0x422310 field_50 = min(field_50 + 1, 120) (src/unit_4221c6.cpp)
    void Func_5cdbe0(int v);                                                             // 0x5cdbe0 sets m_nVehicleType (src/Collision/ColAccel.cpp; the setters here match this class's offsets and widths)
    void Func_5cdbf0(short wheelModel, float front, float rear);                         // 0x5cdbf0 sets m_fWheelSizeFront, field_48, m_fWheelSizeRear
    void Func_5cdc30(short v);                                                           // 0x5cdc30 sets m_nHandlingId
    void Func_5cdc40(char v);                                                            // 0x5cdc40 sets m_nVehicleClass
    void Func_5cdc50(short v);                                                           // 0x5cdc50 sets field_52
    void Func_5cdc60(char v);                                                            // 0x5cdc60 sets field_4e
    void Func_5cdc70(int v);                                                             // 0x5cdc70 sets field_54
    void Func_5cdc80(int i, short v);                                                    // 0x5cdc80 sets field_2d6[i]
    void Func_5cdca0(char v);                                                            // 0x5cdca0 sets field_4f
    void Func_4075b0(int a0, int a1);                                                    // 0x4075b0 int view of +0x3c: (&m_nVehicleType)[a0] = a1 (Streaming.cpp)
    bool IsBitSet_407560(int bit);                                                       // 0x407560 bit of field_4e (signed byte at +0x4e, Streaming.cpp)
    void Func_5d7420(float v);                                                           // 0x5d7420 sets field_228 (src/unit_5d7270.cpp)
    void* Func_5f1800(int i);                                                            // 0x5f1800 m_apDirtMaterials[i] (src/unit_5ead60.cpp)
    char pad_0[0x3c];                                                                    // CClumpModelInfo, plate, game name
    int m_nVehicleType;                                                                  // +0x3c gta-reversed eVehicleType (paired by offset: wheel sizes follow at +0x40); 6 / 8 tested by SetClumpModelInfo 0x767fb0
    float m_fWheelSizeFront;                                                             // +0x40 gta-reversed
    float m_fWheelSizeRear;                                                              // +0x44 gta-reversed
    short field_48; // +0x48 set by 0x5cdbf0 together with the wheel sizes (gta-reversed: wheel model index)
    unsigned short m_nHandlingId; // +0x4a gta-reversed (paired by offset: +0x4c m_nNumDoors, +0x4d m_nVehicleClass); scripts read its low byte
    char pad_4c[1];
    signed char m_nVehicleClass; // +0x4d gta-reversed eVehicleClass (read as a signed char)
    char field_4e; // +0x4e set by 0x5cdc60
    char field_4f; // +0x4f set by 0x5cdca0
    char field_50; // +0x50 incremented, capped at 120, by 0x422310 (asm 0x422310)
    char pad_51[1];
    short field_52; // +0x52 set by 0x5cdc50
    int field_54;   // +0x54 set by 0x5cdc70
    float m_fBikeSteerAngle;                    // +0x58 gta-reversed (999.99 until set, VehicleModelInfo.cpp Init)
    struct CVehicleStructure* m_pVehicleStruct; // +0x5c gta-reversed
    char pad_60[0x228 - 0x60];
    float field_228; // +0x228 set by 0x5d7420
    char pad_22c[4];
    void* m_apDirtMaterials[32]; // +0x230 (SetVehicleDirtLevel 0x5f1b40 walks 32 of them; 0x5f1800 reads one)
    char pad_2b0[0x2d0 - 0x2b0];
    unsigned char m_nNumColorVariations; // +0x2d0 gta-reversed (after field_60[464], m_apDirtMaterials[32] and the four 8-byte colour tables)
    char pad_2d1[5];
    short field_2d6[1]; // +0x2d6 element set by 0x5cdc80 (index and count open)
};

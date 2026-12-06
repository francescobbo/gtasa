#pragma once
#include "Matrix.h"
class CVehicle;
// A vehicle as saved (0x68 bytes; CVehicle save / load 0x5f0470 / 0x5ee3e0). Name from gta-reversed CVehicleSaveStructure (same size, same Construct/Extract pair by behaviour).
class CVehicleSaveStructure {
public:
    CVehicleSaveStructure() {
        m_matrix.m_attached = 0;
        m_matrix.m_ownsAttached = 0;
    } // (inlined CMatrix init)
    ~CVehicleSaveStructure();    // 0x5ee3d0 (jmp ~CMatrix)
    void Construct(CVehicle* v); // 0x5eddd0 from the vehicle
    void Extract(CVehicle* v);   // 0x5ede60 into the vehicle
    CMatrix m_matrix;            // +0x0
    char pad_48;
    unsigned char m_nPrimaryColor; // +0x49 vehicle +0x434 (gta-reversed, by use)
    unsigned char m_nSecondaryColor; // +0x4a vehicle +0x435 (gta-reversed, by use)
    unsigned char m_nTertiaryColor; // +0x4b vehicle +0x436 (gta-reversed, by use)
    unsigned char m_nQuaternaryColor; // +0x4c vehicle +0x437 (gta-reversed, by use)
    char pad_4d;
    short m_nAlarmState;         // +0x4e vehicle +0x45c (gta-reversed, by use)
    unsigned char m_nMaxPassengers; // +0x50 vehicle +0x488 (gta-reversed, by use)
    char pad_51[3];
    float field_54; // +0x54 vehicle +0x494 (m_steerAngle, a float)
    float field_58; // +0x58 vehicle +0x49c (m_gasPedal, a float: Construct and Extract copy it as one)
    float field_5c; // +0x5c vehicle +0x4a0 (m_brakePedal)
    int m_nVehicleUpperFlags; // +0x60 vehicle +0x428 (gta-reversed, by use)
    int m_nVehicleLowerFlags; // +0x64 vehicle +0x42c (gta-reversed, by use)
};
typedef char CVehicleSaveStructure_size_check[sizeof(CVehicleSaveStructure) == 0x68 || sizeof(void*) != 4 ? 1 : -1];

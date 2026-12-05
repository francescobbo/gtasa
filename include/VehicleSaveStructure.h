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
    unsigned char field_49; // +0x49 vehicle +0x434
    unsigned char field_4a; // +0x4a vehicle +0x435
    unsigned char field_4b; // +0x4b vehicle +0x436
    unsigned char field_4c; // +0x4c vehicle +0x437
    char pad_4d;
    short field_4e;         // +0x4e vehicle +0x45c
    unsigned char field_50; // +0x50 vehicle +0x488
    char pad_51[3];
    int field_54; // +0x54 vehicle +0x494
    int field_58; // +0x58 vehicle +0x49c
    int field_5c; // +0x5c vehicle +0x4a0
    int field_60; // +0x60 vehicle +0x428
    int field_64; // +0x64 vehicle +0x42c
};
typedef char CVehicleSaveStructure_size_check[sizeof(CVehicleSaveStructure) == 0x68 || sizeof(void*) != 4 ? 1 : -1];

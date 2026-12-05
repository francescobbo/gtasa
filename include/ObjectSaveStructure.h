#pragma once
#include "CompressedMatrix.h"
class CObject;
// An object as saved (0x30 bytes; 0x5ee310 / 0x5ee350). Name from gta-reversed CObjectSaveStructure (same size, same Construct/Extract pair by behaviour).
class CObjectSaveStructure {
public:
    void Construct(CObject* o); // 0x5edc00 from the object
    void Extract(CObject* o);   // 0x5edcd0 into the object
    CCompressedMatrix m_matrix; // +0x0
    char pad_14[4];
    unsigned char field_18; // +0x18 object +0x13d
    char pad_19;
    unsigned short field_1a; // +0x1a object +0x13e
    int field_1c;            // +0x1c object +0x150
    unsigned field_20;       // +0x20 entity flags (+0x1c)
    unsigned char field_24;  // +0x24 0
    char pad_25[3];
    unsigned field_28;      // +0x28 object flags (+0x140)
    unsigned char field_2c; // +0x2c object +0x13c
    unsigned char field_2d; // +0x2d object +0x144
    unsigned char field_2e; // +0x2e object +0x145
    unsigned char field_2f; // +0x2f physical flags 0x4, 0x2000, 0x40000, 0x80000, 0x100000, 0x200000, 0x800000 as bits 0..6
};
typedef char CObjectSaveStructure_size_check[sizeof(CObjectSaveStructure) == 0x30 || sizeof(void*) != 4 ? 1 : -1];

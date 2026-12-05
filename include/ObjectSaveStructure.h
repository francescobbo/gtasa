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
    unsigned char m_nBonusValue; // +0x18 object +0x13d (gta-reversed, by use)
    char pad_19;
    unsigned short m_nCostValue; // +0x1a object +0x13e (gta-reversed, by use)
    int m_nRemovalTime;            // +0x1c object +0x150 (gta-reversed, by use)
    unsigned m_nEntityFlags;       // +0x20 entity flags (+0x1c) (gta-reversed, by use)
    unsigned char field_24;  // +0x24 0
    char pad_25[3];
    unsigned m_nObjectFlags;      // +0x28 object flags (+0x140) (gta-reversed, by use)
    unsigned char m_nObjectType; // +0x2c object +0x13c (gta-reversed, by use)
    unsigned char m_nColDamageEffect; // +0x2d object +0x144 (gta-reversed, by use)
    unsigned char m_nSpecialColResponseCase; // +0x2e object +0x145 (gta-reversed, by use)
    unsigned char m_nPhysicalFlags; // +0x2f physical flags 0x4, 0x2000, 0x40000, 0x80000, 0x100000, 0x200000, 0x800000 as bits 0..6 (gta-reversed, by use)
};
typedef char CObjectSaveStructure_size_check[sizeof(CObjectSaveStructure) == 0x30 || sizeof(void*) != 4 ? 1 : -1];

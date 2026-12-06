#pragma once
#include "Vector.h"
class CVehicle;
// A stored car of a garage (the 0x40-byte records at 0x9e2668, 4 per garage type): written by StoreCar (0x44c810),
// read by RestoreCar (0x44ad30). The record layout is proven by the two methods and agrees with gta-reversed's
// CStoredCar (names from gta-reversed, paired by offset).
struct CStoredCar {
    CVehicle* RestoreCar(); // 0x44ad30
    void StoreCar(CEntity* v); // 0x44c810 (the vehicle, by its address)
    CVector m_vPosn;                 // +0x0
    unsigned m_nHandlingFlags;       // +0xc
    unsigned short m_nStoredCarFlags; // +0x10 16-bit flags word (the byte at +0x11 is its high half)
    unsigned short m_wModelIndex;     // +0x12
    short m_awCarMods[15];            // +0x14
    unsigned char m_nPrimaryColor;    // +0x32
    unsigned char m_nSecondaryColor;  // +0x33
    unsigned char m_nTertiaryColor;   // +0x34
    unsigned char m_nQuaternaryColor; // +0x35
    unsigned char m_nRadioStation;    // +0x36
    unsigned char m_anCompsToUse[2];  // +0x37
    unsigned char m_nBombType;        // +0x39
    unsigned char m_nPaintJob;        // +0x3a
    unsigned char m_nNitroBoosts;     // +0x3b
    char m_nPackedForwardX;           // +0x3c signed (forward * 100; RestoreCar reads it as signed char; a plain char keeps StoreCar's ftol call)
    char m_nPackedForwardY;           // +0x3d
    char m_nPackedForwardZ;           // +0x3e
    unsigned char pad_3f;
};
typedef char CStoredCar_size_check[sizeof(CStoredCar) == 0x40 || sizeof(void*) != 4 ? 1 : -1];

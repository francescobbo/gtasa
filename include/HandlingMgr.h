#pragma once
#include "HandlingData.h"
#include <string.h>
// CHandlingMgr: shared class of the units' copies CHandlingMgr_5d1, CHandlingMgr_6df, CHandlingMgr_6f8, CHandlingMgr_6f8470 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CHandlingMgr {
public:
    CHandlingMgr() { memset(this, 0, sizeof(*this)); } // inlined into the static initializer 0x89c730: the records' CTransmission constructors first, then this
    bool HasFrontWheelDrive(unsigned char id);                                // 0x6cde50 drive type != 'R' (name: gta-reversed cHandlingDataMgr, same test)
    bool HasRearWheelDrive(unsigned char id);                                 // 0x6cde70 drive type != 'F' (name: gta-reversed cHandlingDataMgr, same test)
    int GetHandlingId(const char* name);                                    // 0x6f8500  (from FileLoader.cpp)
    tHandlingData* Func_449ea0(unsigned char id);                             // 0x449ea0 &m_aVehicleHandling[id]
    tFlyingHandlingData* GetFlyingPointer(unsigned char id);                       // 0x6f88f0 flying row of vehicle id 0xba..0xd1, else the first (name: Android cHandlingDataMgr::GetFlyingPointer)
    tBoatHandlingData* GetBoatPointer(int index);                                // 0x6f8920 boat row of vehicle id 0xaf..0xba, else the first (gta-reversed GetBoatPointer)
    int FindHandlingNameIndex(const char* word, const char* names, int len, int count); // 0x6f8470: index of word  (from GameStartup.cpp)
    void ConvertDataToGameUnits(tHandlingData* car);                                              // 0x6f85b0  (from GameStartup.cpp)
    void Func_6f87e0(tBikeHandlingData* bike);                                // 0x6f87e0 (inverse of 0x6f8860; owner class is a guess: no ecx use)
    void ConvertBikeDataToGameUnits(tBikeHandlingData* bike);                                // 0x6f8860  (from GameStartup.cpp)
    tBikeHandlingData* Func_6e3e90(unsigned char a0);                         // 0x6e3e90 bike row of vehicle id a0 (162..174): &m_aBikeHandling[a0 - 162]
    void LoadHandlingData();                                                       // 0x5daeb0 loads DATA\HANDLING.CFG
    void Initialise();                                                       // 0x5dca70 LoadHandlingData, then sets the five floats
    // names: Android cHandlingDataMgr (same order; m_fWheelFriction is read where Android reads it, Vehicle.cpp brakes)
    float m_fCoefficientOfRestitution; // +0x0 (0x5dca70 sets 0.1)
    float m_fWheelFriction;            // +0x4 (0.9)
    float m_aResistanceTable[3];       // +0x8 air, water, rolling (Android RT_AIR, RT_WATER, RT_ROLLING; 1.0, 0.8, 0.98)
    tHandlingData m_aVehicleHandling[210];                                    // +0x14 0xe0-byte records; drive type at record +0x74 (0x2c + CTransmission +0x48)
    // The three tables below are indexed by vehicle id with a bias (the loader 0x5daeb0 and 0x6e3e90 / 0x6f88f0 / 0x6f8920 compute
    // this + bias + id * stride): bikes ids 162.., flying ids 186.., boats ids 175.. Counts and member order: gta-reversed cHandlingDataMgr
    // (whole manager 0xc624 bytes: the end of the boat table).
    tBikeHandlingData m_aBikeHandling[13];                                    // +0xb7d4 0x40 each ('!' lines)
    tFlyingHandlingData m_aFlyingHandling[24];                                // +0xbb14 0x58 each ('$' lines)
    tBoatHandlingData m_aBoatHandling[12];                                    // +0xc354 0x3c each ('%' lines)
};
typedef char CHandlingMgr_size_check[sizeof(CHandlingMgr) == 0xc624 || sizeof(void*) != 4 ? 1 : -1];
extern CHandlingMgr gHandlingMgr; // 0xcaca10
extern float gGameAccelerationConst_Buoyancy; // 0x94a640 (0.0004f; defined in HandlingMgr.cpp; Buoyancy.cpp scales it by 10)

#pragma once
#include "HandlingData.h"
// CHandlingMgr: shared class of the units' copies CHandlingMgr_5d1, CHandlingMgr_6df, CHandlingMgr_6f8, CHandlingMgr_6f8470 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CHandlingMgr {
public:
    bool HasFrontWheelDrive(unsigned char id);                                // 0x6cde50 drive type != 'R' (name: gta-reversed cHandlingDataMgr, same test)
    bool HasRearWheelDrive(unsigned char id);                                 // 0x6cde70 drive type != 'F' (name: gta-reversed cHandlingDataMgr, same test)
    short GetHandlingId(const char* name);                                    // 0x6f8500  (from unit_5cddb0.cpp)
    tHandlingData* Func_449ea0(unsigned char id);                             // 0x449ea0 &m_aVehicleHandling[id]
    void* Func_6f88f0(unsigned char id);                                      // 0x6f88f0  (from Automobile.cpp)
    void* Func_6f8920(int index);                                             // 0x6f8920 flying handling  (from Automobile.cpp)
    int Func_6f8470(const char* word, const char* names, int len, int count); // 0x6f8470: index of word  (from unit_5d7270.cpp)
    void Func_6f85b0(tHandlingData* car);                                              // 0x6f85b0  (from unit_5d7270.cpp)
    void Func_6f87e0(void* boat);                                             // 0x6f87e0 (inverse of 0x6f8860; owner class is a guess: no ecx use)
    void Func_6f8860(void* boat);                                             // 0x6f8860  (from unit_5d7270.cpp)
    void* Func_6e3e90(unsigned char a0);                                      // 0x6e3e90 boat record a0: this + 0x8f54 + 0x40 * a0 (the loader's boat stride, unit_5d7270.cpp:2086)
    void Func_5daeb0();                                                       // 0x5daeb0 loads DATA\HANDLING.CFG
    void Func_5dca70();                                                       // 0x5dca70 Func_5daeb0, then sets field_0
    float field_0[5];                                                         // +0x0 (5 floats in gta-reversed; set to 0.1, 0.9, 1.0, 0.8, 0.98 by 0x5dca70)
    tHandlingData m_aVehicleHandling[210];                                    // +0x14 0xe0-byte records; drive type at record +0x74 (0x2c + CTransmission +0x48)
};
extern CHandlingMgr gHandlingMgr; // 0xcaca10

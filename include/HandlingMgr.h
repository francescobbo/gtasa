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
    void* Func_6f88f0(unsigned char id);                                      // 0x6f88f0  (from Automobile.cpp)
    void* Func_6f8920(int index);                                             // 0x6f8920 flying handling  (from Automobile.cpp)
    int Func_6f8470(const char* word, const char* names, int len, int count); // 0x6f8470: index of word  (from unit_5d7270.cpp)
    void Func_6f85b0(void* car);                                              // 0x6f85b0  (from unit_5d7270.cpp)
    void Func_6f8860(void* boat);                                             // 0x6f8860  (from unit_5d7270.cpp)
    char pad_0[0x14];                                                         // +0x0 (5 floats in gta-reversed, not used here)
    tHandlingData m_aVehicleHandling[210];                                    // +0x14 0xe0-byte records; drive type at record +0x74 (0x2c + CTransmission +0x48)
};

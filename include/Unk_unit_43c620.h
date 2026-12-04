#pragma once
#include "Vector.h"

struct CVehicleSpawn_43c {
    void* Ctor_6fd7a0(int model, int createdBy);                            // 0x6fd7a0
    void* Ctor_7032e0(int model, int createdBy);                            // 0x7032e0
    void* Ctor_6f8a10(int model, unsigned int createdBy);                   // 0x6f8a10
    void* Ctor_6fdb00(int model, int createdBy);                            // 0x6fdb00
    void* Ctor_6f3a90(int model, int createdBy);                            // 0x6f3a90
    void* Ctor_6def80(int model, int createdBy, bool setupSuspensionLines); // 0x6def80
    void* Ctor_6ee0a0(int model, unsigned char createdBy);                  // 0x6ee0a0
    void* Ctor_6ee540(int model, unsigned char createdBy);                  // 0x6ee540
    void* Ctor_7054c0(int model, int createdBy);                            // 0x7054c0
    void SetPosn(const CVector* pos);                                       // 0x4259e0
    void SetOrientation(float x, float y, float z);                         // 0x43bee0
    void PlaceOnRoadProperly_6edb00();                                      // 0x6edb00
    void PlaceOnRoadProperly_6ddb50();                                      // 0x6ddb50
};

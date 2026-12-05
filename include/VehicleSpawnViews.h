#pragma once
#include "Vector.h"

struct CVehicleSpawn_43c {
    void SetPosn(const CVector* pos);                                       // 0x4259e0
    void SetOrientation(float x, float y, float z);                         // 0x43bee0
    void PlaceOnRoadProperly();                                      // 0x6edb00
    void AutomobileSetup();                                      // 0x6ddb50
};

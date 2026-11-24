// Unit around 0x4b8c80: CEventInWater (RTTI .?AVCEventInWater@@, vtable 0x8a4fcc)
#include "Event.h"

class CEventInWater : public CEvent {
public:
    CEventInWater(float f);
    float field_c; // +0xc, ctor argument
};

// 0x4b8c80
CEventInWater::CEventInWater(float f) : field_c(f) {}

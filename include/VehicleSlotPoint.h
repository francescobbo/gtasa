#pragma once
// name inferred: a class whose only known method is 0x6c4140 (proposed file name: VehicleSlotPoint.h) (no caller, no vtable reference): a point
// beside a vehicle by an int side/slot at +0x4 (0..2 one end of the bounding box, 3..5 the other).
class CPed;
class CEntity;
struct CVector;
class CVehicleSlotPoint {
public:
    void ComputeEntitySeekPos(CPed* ped, CEntity* veh, CVector* out); // 0x6c4140
    char pad_0[4];
    int field_4; // +0x4
};

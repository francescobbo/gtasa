#pragma once
// CModelInfoSlot: shared class of the units' copies CModelInfoSlot_4cea20, CModelInfoSlot_5ce (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CModelInfoSlot {
public:
    void SetColModel(void* col, bool owns);          // 0x4cebb0  (from unit_5cddb0.cpp)
    void Add2dEffect(void* fx);                      // 0x4ced30  (from unit_5cddb0.cpp)
    void SetupVehicleUpgradeFlags(const char* name); // 0x4ce530  (from unit_5cddb0.cpp)
    void SetTexDictionary(const char* name);         // 0x4ceb30  (from unit_5cddb0.cpp)
};

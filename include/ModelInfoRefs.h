#pragma once
// CModelInfoRefs: shared class of the units' copies CModelInfoRefs_4d3, CModelInfoRefs_5fb, CModelInfoRefs_5ff (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CModelInfoRefs {
public:
    void AddRef();     // 0x4ceb90  (from VehicleModelInfo.cpp)
    void RemoveRef();  // 0x4ceba0  (from VehicleModelInfo.cpp)
};

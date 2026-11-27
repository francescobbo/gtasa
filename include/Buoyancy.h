#pragma once
// CBuoyancy: shared class of the units' copies CBuoyancy_5fd, CBuoyancy_6d6 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CEntity;
struct CVector;
class CBuoyancy {
public:
    bool Func_6f8240(CEntity* e, float f, CVector* point, CVector* force); // 0x6f8240 (from Object.cpp)
};

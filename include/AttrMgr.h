#pragma once
class CEntity;
// CAttrMgr: shared class of the units' copies CAttrMgr_61c, CAttrMgr_631, CAttrMgr_654, CAttrMgr_654a, CAttrMgr_65b (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CAttrMgr {
public:
    bool HasSpace(char* fx, CEntity* e); // 0x607dd0  (from unit_61bb76.cpp)
    bool Func_607e90(char* fx, CEntity* e); // 0x607e90  (from unit_62d160.cpp)
};

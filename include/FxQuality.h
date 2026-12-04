#pragma once
struct CVector;
// CFxQuality: shared class of the units' copies CFxQuality_58d120, CFxQuality_5f5, CFxQuality_5f6, CFxQuality_5f7, CFxQuality_6029, CFxQuality_758, CFxQuality_75a (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CFxQuality {
public:
    int GetFxQuality();                                            // 0x4a4ff0  (from unit_586ad0.cpp)
    void AddBlood(CVector* pos, CVector* dir, int n, float light); // 0x4a50a0  (from Ped.cpp)
};

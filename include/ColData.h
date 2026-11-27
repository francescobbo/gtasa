#pragma once
struct CVector;
// CColData: shared class of the units' copies CColData_41a600, CColData_547, CColData_548, CColData_5f8, CColData_60d, CColData_747, CColData_749 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CColData {
public:
    int GetLineCount(); // 0x552e30
    void RemoveVolumes(); // 0x419dc0  (from unit_419b40.cpp)
    void GetVertex(CVector* out, int i); // 0x41a380  (from unit_5f1820.cpp)
};

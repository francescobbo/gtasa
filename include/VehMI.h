#pragma once
struct CVector;
// CVehMI: shared class of the units' copies CVehMI_6e2, CVehMI_6f4, CVehMI_lb6, CVehMI_lb7 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CVehMI {
public:
    void Func_4d2040(int i, CVector* out, bool local); // 0x4d2040 a wheel position  (from Automobile.cpp)
    float Func_6ce0b0(bool front);                     // 0x6ce0b0 the front / rear wheel size  (from Automobile.cpp)
    void SetPlateText(const char* t);                  // 0x4d2c70  (from unit_6f3e47.cpp)
    int Func_4d2990();                                 // 0x4d2990  (from unit_49ccaf.cpp)
};

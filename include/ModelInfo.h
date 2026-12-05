#pragma once
// CModelInfo: shared class of the units' copies CModelInfo_403, CModelInfo_44b, CModelInfo_44d, CModelInfo_46e2, CModelInfo_49f, CModelInfo_4a31, CModelInfo_4b3, CModelInfo_4ceea0, CModelInfo_523, CModelInfo_5423, CModelInfo_548, CModelInfo_5cb, CModelInfo_5cd5, CModelInfo_5cf8, CModelInfo_6f4, CModelInfo_751 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CModelInfo {
public:
    void ChooseVehicleColour(char* c1, char* c2, char* c3, char* c4, int a); // 0x4d2800  (from unit_44a000.cpp)
    char* Get2dEffect(int i);                                                // 0x4cec80  (from unit_4b3370.cpp)
    void Func_4ceb80();                                                      // 0x4ceb80  (from unit_4ce300.cpp)
    void DeleteCollision();                                                  // 0x4cec50  (from unit_4ce300.cpp)
    void Func_4d13b0(void* rwObject);                                        // 0x4d13b0  (from unit_516ff4.cpp)
    void SetColModel(void* col, bool owns);                                  // 0x4cebb0  (from unit_5483f0.cpp)
    void Func_422310();                                                      // 0x422310  (from unit_427520.cpp)
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0xd];
    unsigned char num2dEffects; // +0xd count of 2d effects (CModelInfoFx_4a4 in unit_49f47b.cpp: the lights loop)
    char pad_e[6];
    float* field_14; // +0x14
    char pad_18[0x1c];
    char* field_34; // +0x34
};

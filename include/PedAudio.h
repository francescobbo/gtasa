#pragma once
// CPedAudio: shared class of the units' copies CPedAudio_601, CPedAudio_605, CPedAudio_770 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CPedAudio {
public:
    void Func_4ed9e0(int e, float a, float b, int c, int d, int f, int g); // 0x4ed9e0  (from Ped.cpp)
    void Func_4edce0(); // 0x4edce0  (from Ped.cpp)
    void Func_4f1c70(int ev); // 0x4f1c70  (from unit_768cb0.cpp)
};

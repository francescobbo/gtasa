#pragma once
// CHandlingMgr: shared class of the units' copies CHandlingMgr_5d1, CHandlingMgr_6df, CHandlingMgr_6f8, CHandlingMgr_6f8470 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CHandlingMgr {
public:
    short GetHandlingId(const char* name);                                    // 0x6f8500  (from unit_5cddb0.cpp)
    void* Func_6f88f0(unsigned char id);                                      // 0x6f88f0  (from Automobile.cpp)
    void* Func_6f8920(int index);                                             // 0x6f8920 flying handling  (from Automobile.cpp)
    int Func_6f8470(const char* word, const char* names, int len, int count); // 0x6f8470: index of word  (from unit_5d7270.cpp)
    void Func_6f85b0(void* car);                                              // 0x6f85b0  (from unit_5d7270.cpp)
    void Func_6f8860(void* boat);                                             // 0x6f8860  (from unit_5d7270.cpp)
};

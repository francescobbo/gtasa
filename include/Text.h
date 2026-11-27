#pragma once
// CText: shared class of the units' copies CText_43b, CText_43e, CText_43f, CText_445, CText_44a6, CText_44d, CText_45b, CText_460, CText_46c, CText_46e2, CText_492, CText_4a2, CText_4f5, CText_53d, CText_56f, CText_57a, CText_593ec0, CText_5cc, CText_636f30, CText_661, CText_a19, CText_b3, CText_c7, CText_d10, CText_f, CText_la (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CText {
public:
    char* Get(const char* key); // 0x6cda20  (from unit_439140.cpp)
    void  LoadMissionText(const char* name); // 0x6cd5a0  (from unit_47a1b1.cpp)
    void CopyMissionTextName(char* out); // 0x6cd580  (from unit_586ad0.cpp)
    void Func_6cdba0(bool keepSecond); // 0x6cdba0  (from unit_586ad0.cpp)
    void Func_6cd8f0(bool keepSecond); // 0x6cd8f0  (from unit_778f60.cpp)
};

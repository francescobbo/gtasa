#pragma once
struct CVector;
// CCam: shared class of the units' copies CCam_5187, CCam_52a, CCam_530, CCam_534, CCam_5397, CCam_5ca, CCam_626, CCam_75d, CCam_768 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CCam {
public:
    void Func_516290(); // 0x516290  (from unit_516ff4.cpp)
    void Func_52aac0(CVector* t, float h, float a, float s); // 0x52aac0  (from unit_516ff4.cpp)
    void Func_516380(CVector* pos, CVector* target, CVector* up, float* elev, float* heading, float* fov); // 0x516380  (from unit_516ff4.cpp)
    bool Func_516ee0(); // 0x516ee0  (from unit_516ff4.cpp)
    void Func_51b570(CVector* t, float h, float a, float s); // 0x51b570  (from unit_516ff4.cpp)
    void Func_51be80(CVector* t, float h, float a, float s); // 0x51be80  (from unit_516ff4.cpp)
    void Func_51c3f0(CVector* t, float h, float a, float s); // 0x51c3f0  (from unit_516ff4.cpp)
    void Func_51d100(CVector* t, float h, float a, float s); // 0x51d100  (from unit_516ff4.cpp)
    void Func_51e840(CVector* t, float h, float a, float s, bool f); // 0x51e840  (from unit_516ff4.cpp)
    void Func_51ee50(CVector* t, float h, float a, float s); // 0x51ee50  (from unit_516ff4.cpp)
    void Func_51f890(); // 0x51f890  (from unit_516ff4.cpp)
    void Func_5202c0(); // 0x5202c0  (from unit_516ff4.cpp)
    void Func_520960(); // 0x520960  (from unit_516ff4.cpp)
    void Func_524550(CVector* t, float h, float a, float s); // 0x524550  (from unit_516ff4.cpp)
    void Func_525070(CVector* t, float h, float a, float s); // 0x525070  (from unit_516ff4.cpp)
    void Func_525760(); // 0x525760  (from unit_516ff4.cpp)
    void Func_526710(); // 0x526710  (from unit_516ff4.cpp)
    void Func_526c90(); // 0x526c90  (from unit_516ff4.cpp)
    void Func_527df0(int a); // 0x527df0  (from unit_516ff4.cpp)
    void Func_528820(int a); // 0x528820  (from unit_516ff4.cpp)
    void Func_528f70(int a); // 0x528f70  (from unit_516ff4.cpp)
    void Func_5298b0(int a); // 0x5298b0  (from unit_516ff4.cpp)
    void Func_529e00(int a); // 0x529e00  (from unit_516ff4.cpp)
    void Func_52a2b0(int a); // 0x52a2b0  (from unit_516ff4.cpp)
    void Func_52a750(int a); // 0x52a750  (from unit_516ff4.cpp)
    void Func_52dde0(); // 0x52dde0  (from unit_516ff4.cpp)
    void Func_52e610(int a); // 0x52e610  (from unit_516ff4.cpp)
    void Func_52ed00(CVector* t, float h, float a, float s); // 0x52ed00  (from unit_516ff4.cpp)
    void Func_530790(CVector* t, float h, float a, float s, bool f); // 0x530790  (from unit_516ff4.cpp)
    void Func_5321c0(CVector* t, float h, float a, float s, bool f); // 0x5321c0  (from unit_516ff4.cpp)
    void Func_533d20(); // 0x533d20  (from unit_516ff4.cpp)
    void Func_534e40(); // 0x534e40  (from unit_516ff4.cpp)
    void Func_5ca180(CVector* t, float h, float a, float s); // 0x5ca180  (from unit_516ff4.cpp)
    void GetForward(CVector* out); // 0x41dbf0  (from unit_7587d0.cpp)
    bool Func_517580(); // 0x517580  (from unit_7587d0.cpp)
    bool IsSphereVisible(CVector* c, float r); // 0x421f00  (from unit_768cb0.cpp)
};

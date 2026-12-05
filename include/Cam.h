#pragma once
#include "Vector.h"
struct CVector;
class CEntity;
struct CVecArg_51ff;
// CCam: shared class of the units' copies CCam_5187, CCam_52a, CCam_530, CCam_534, CCam_5397, CCam_5ca, CCam_626, CCam_75d, CCam_768 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CCam {
public:
    void Func_516290();                                                                                                                                                                                                                                         // 0x516290  (from unit_516ff4.cpp)
    void Func_52aac0(CVector* t, float h, float a, float s);                                                                                                                                                                                                    // 0x52aac0  (from unit_516ff4.cpp)
    void Func_516380(CVector* pos, CVector* target, CVector* up, float* elev, float* heading, float* fov);                                                                                                                                                      // 0x516380  (from unit_516ff4.cpp)
    bool Func_516ee0();                                                                                                                                                                                                                                         // 0x516ee0  (from unit_516ff4.cpp)
    void Func_515ed0(int a0, char a1);                                                                                                                                                                                                                          // 0x515ed0
    void Func_515ef0(char a0);                                                                                                                                                                                                                                  // 0x515ef0
    void Func_516200();                                                                                                                                                                                                                                         // 0x516200
    void Func_51b570(CVector* t, float h, float a, float s);                                                                                                                                                                                                    // 0x51b570  (from unit_516ff4.cpp)
    void Func_51be80(CVector* t, float h, float a, float s);                                                                                                                                                                                                    // 0x51be80  (from unit_516ff4.cpp)
    void Func_51c3f0(float* t, float h, float a, float s);                                                                                                                                                                                                      // 0x51c3f0  (from unit_516ff4.cpp)
    void Func_51d100(CVector* t, float h, float a, float s);                                                                                                                                                                                                    // 0x51d100  (from unit_516ff4.cpp)
    void Func_51e840(CVector* t, float h, float a, float s, char f);                                                                                                                                                                                            // 0x51e840  (from unit_516ff4.cpp)
    unsigned int Func_51ee50(CVector* t, float h, float a, float s);                                                                                                                                                                                            // 0x51ee50  (from unit_516ff4.cpp)
    void Func_51f890();                                                                                                                                                                                                                                         // 0x51f890  (from unit_516ff4.cpp)
    void Func_5202c0();                                                                                                                                                                                                                                         // 0x5202c0  (from unit_516ff4.cpp)
    void Func_520960();                                                                                                                                                                                                                                         // 0x520960  (from unit_516ff4.cpp)
    void Func_524550(CVector* t, float h, float a, float s);                                                                                                                                                                                                    // 0x524550  (from unit_516ff4.cpp)
    void Func_525070(CVector* t, float h, float a, float s);                                                                                                                                                                                                    // 0x525070  (from unit_516ff4.cpp)
    bool Func_525760();                                                                                                                                                                                                                                         // 0x525760  (from unit_516ff4.cpp)
    unsigned int Func_522d20(int param_1, int param_2, float* param_3, float* param_4);                // 0x522d20 (called by 0x525760 with ecx = this)
    unsigned int Func_522f90(unsigned int param_1, int param_2, float* param_3, float* param_4);       // 0x522f90
    unsigned int Func_523100(unsigned int param_1, unsigned int param_2, float* param_3, float* param_4); // 0x523100
    void Func_526710();                                                                                                                                                                                                                                         // 0x526710  (from unit_516ff4.cpp)
    void Func_526c90();                                                                                                                                                                                                                                         // 0x526c90  (from unit_516ff4.cpp)
    unsigned int Func_527df0(int a);                                                                                                                                                                                                                            // 0x527df0  (from unit_516ff4.cpp)
    unsigned int Func_528820(int a);                                                                                                                                                                                                                            // 0x528820  (from unit_516ff4.cpp)
    unsigned int Func_528f70(int a);                                                                                                                                                                                                                            // 0x528f70  (from unit_516ff4.cpp)
    unsigned int Func_5298b0(int a);                                                                                                                                                                                                                            // 0x5298b0  (from unit_516ff4.cpp)
    unsigned short Func_529e00(int a);                                                                                                                                                                                                                          // 0x529e00  (from unit_516ff4.cpp)
    unsigned short Func_52a2b0(int a);                                                                                                                                                                                                                          // 0x52a2b0  (from unit_516ff4.cpp)
    unsigned short Func_52a750(int a);                                                                                                                                                                                                                          // 0x52a750  (from unit_516ff4.cpp)
    unsigned int Func_52dde0();                                                                                                                                                                                                                                 // 0x52dde0  (from unit_516ff4.cpp)
    unsigned char Func_52e610(char a);                                                                                                                                                                                                                          // 0x52e610  (from unit_516ff4.cpp)
    void Func_52ed00(CVector* t, float h, float a, float s);                                                                                                                                                                                                    // 0x52ed00  (from unit_516ff4.cpp)
    void Func_530790(CVector* t, float h, float a, float s, bool f);                                                                                                                                                                                            // 0x530790  (from unit_516ff4.cpp)
    void Func_5321c0(CVector* t, float h, float a, float s, bool f);                                                                                                                                                                                            // 0x5321c0  (from unit_516ff4.cpp)
    void Func_533d20();                                                                                                                                                                                                                                         // 0x533d20  (from unit_516ff4.cpp)
    void Func_534e40();                                                                                                                                                                                                                                         // 0x534e40  (from unit_516ff4.cpp)
    void Func_5ca180(CVector* t, float h, float a, float s);                                                                                                                                                                                                    // 0x5ca180  (from unit_516ff4.cpp)
    void GetForward(CVector* out);                                                                                                                                                                                                                              // 0x41dbf0  (from unit_7587d0.cpp)
    bool Func_517580();                                                                                                                                                                                                                                         // 0x517580  (from unit_7587d0.cpp)
    bool IsSphereVisible(CVector* c, float r);                                                                                                                                                                                                                  // 0x421f00  (from unit_768cb0.cpp)
    CVector* GetRight(CVector* out);                                                                                                                                                                                                                            // 0x41db90  (from unit_5105d8.cpp)
    void Func_51ad00(CVector* p0, int a1); // 0x51ad00 (this unused; neighbours of CCam::GetUp 0x51adb0): out = (0, 0, 0)
    void Func_51ad90(CVector* p0);          // 0x51ad90 (this unused): out = (0, 0, 1)
    bool Func_516350();                                                                                                                                                                                                                                         // 0x516350  (from unit_516ff4.cpp)
    CVector* GetUp(CVector* out);                                                                                                                                                                                                                               // 0x51adb0  (from unit_7296c0.cpp)
    unsigned char Func_51fca0(float param_2, char param_3);                                                                                                                                                                                                     // 0x51fca0  (CCam body calls; was Draft_51fca0 in CUnk_unit_516ff4)
    void Func_51a6c0(float* param_2, float* param_3, float param_4, float param_5, float param_6, float param_7);                                                                                                                                               // 0x51a6c0  (CCam body calls; was Draft_51a6c0 in CUnk_unit_516ff4)
    void Func_524170(int* param_2, int* param_3, unsigned int* param_4, unsigned int* param_5, unsigned int* param_6, float* param_7, float* param_8, unsigned int* param_9, float* param_10, unsigned int* param_11, float* param_12, unsigned int* param_13); // 0x524170  (CCam body calls; was Draft_524170 in CUnk_unit_516ff4)
    unsigned int Func_524430(int param_1, float* param_2, float* param_3, unsigned int param_4, char param_5);                                                                                                                                                  // 0x524430  (CCam body calls; was Draft_524430 in CUnk_unit_516ff4)
    void Func_520050(float param_1, float* param_2, float* param_3, float* param_4);                                                                                                                                                                            // 0x520050  (CCam body calls; was Draft_520050 in CUnk_unit_516ff4)
    bool Func_51ffa0(CVecArg_51ff pos);                                                                                                                                                                                                                         // 0x51ffa0  (CCam body calls; was Draft_51ffa0 in CUnk_unit_516ff4)
    // src/unit_5154c2.cpp (one of the camera's three CCams, 0x238 bytes, at CCamera +0x174)
    bool Func_516250(float* out);                  // 0x516250 the target's flying handling's +0x20 (false: none)
    bool Func_516af0(CVector* pos, float heading); // 0x516af0 eases the heading (+0xbc) behind a vehicle target
    // fields by offset, only what the functions above touch
    char pad_0[4];
    union {
        struct {
            char field_4; // +0x4 set when the target turned away, cleared once the heading caught up (0x516af0)
            char pad_5[0x14 - 0x5];
            char field_14; // +0x14 set by Func_515ed0 (its 2nd argument)
            char pad_15[0x28 - 0x15];
        };
        struct {
            char pad_4a[8];
            unsigned short m_nMode; // +0xc gta-reversed (paired by offset: the 12 flag bytes come first); scripts 0xa25 read it
        };
    };
    int field_28; // +0x28 the mode
    char pad_2c[0x30 - 0x2c];
    int field_30; // +0x30 set by Func_515ed0 (its 1st argument)
    char pad_34[0x40 - 0x34];
    float field_40; // +0x40 elevation delta (Func_516380)
    float field_44; // +0x44 heading delta, wrapped into [-pi, pi) by Func_516190 (Func_516380)
    char pad_48[0x74 - 0x48];
    float field_74; // +0x74 fov delta (Func_516380)
    char pad_78[0x9c - 0x78];
    float field_9c; // +0x9c a heading
    union {
        char pad_a0[0xbc - 0xa0];
        struct {
            char pad_a0a[0xac - 0xa0];
            float m_fVerticalAngle; // +0xac gta-reversed (paired by offset; field_bc is its m_fHorizontalAngle)
        };
    };
    float field_bc; // +0xbc the heading
    float field_c0; // +0xc0 its speed
    char pad_c4[0x124 - 0xc4];
    float field_124; // +0x124 position delta x (Func_516380)
    float field_128; // +0x128 position delta y (Func_516380)
    // +0x12c: the bit below (Func_515ef0) and the float z position delta of Func_516380 share these bytes (sic: a conflict, see unit_5154c2.cpp)
    unsigned char field_12c_b0 : 1; // +0x12c
    unsigned char : 7;
    char pad_12d[0x130 - 0x12d];
    float field_130; // +0x130 target delta x (Func_516380)
    float field_134; // +0x134 target delta y
    float field_138; // +0x138 target delta z
    float field_13c; // +0x13c up delta x
    float field_140; // +0x140 up delta y
    float field_144; // +0x144 up delta z
    char pad_148[0x190 - 0x148];
    CVector field_190; // +0x190 front (Func_516290)
    float field_19c;   // +0x19c source x
    float field_1a0;   // +0x1a0 source y
    char pad_1a4[0x1b4 - 0x1a4];
    CVector field_1b4; // +0x1b4 up (Func_516290)
    char pad_1c0[0x21c - 0x1c0];
    class CEntity* m_target; // +0x21c the target entity
    char pad_220[0x238 - 0x220];
};
typedef char CCam_size_check[sizeof(CCam) == 0x238 || sizeof(void*) != 4 ? 1 : -1];

// Unit row 0x56061a-0x5b3620 (no RTTI; boundaries not determined): performance-counter timing.
#include <windows.h>
#include "Placeable.h"
#include "Pool.h"
extern int g_c0bef0[]; // 0xc0bef0
extern int g_943410[]; // 0x943410
extern int g_c0c048[]; // 0xc0c048
extern float g_c0c5a8[]; // 0xc0c5a8
extern short g_c004d8; // 0xc004d8
extern short g_c00748; // 0xc00748
extern char g_c007b9; // 0xc007b9
extern char g_c007cd; // 0xc007cd
extern char g_c007bb; // 0xc007bb
extern char g_c007cf; // 0xc007cf
extern char g_c007bc; // 0xc007bc
extern char g_c007d0; // 0xc007d0
extern char g_c007bd; // 0xc007bd
extern char g_c007d1; // 0xc007d1
extern char g_c007be; // 0xc007be
extern char g_c007d2; // 0xc007d2
extern int g_c3559c; // 0xc3559c
class CUnk_56061a;
extern CUnk_56061a* g_c0189c; // 0xc0189c
extern CUnk_56061a* g_c018a0; // 0xc018a0
extern CUnk_56061a* g_c019b0; // 0xc019b0
extern int g_c50f88[]; // 0xc50f88
extern int g_ca3c54[]; // 0xca3c54
extern float g_93f8ac; // 0x93f8ac
extern float g_c0f6a0; // 0xc0f6a0
extern float g_c0f6a4; // 0xc0f6a4
extern float g_c0f6a8; // 0xc0f6a8
extern float g_c0f6b8; // 0xc0f6b8
extern float g_c0f6bc; // 0xc0f6bc
extern float g_c0f6c0; // 0xc0f6c0
extern char g_c100b4; // 0xc100b4
extern char g_c100b5; // 0xc100b5
extern char g_c100b6; // 0xc100b6
extern char g_c100ba; // 0xc100ba
extern char g_c100bb; // 0xc100bb
void Func_405f90(); // 0x405f90
extern unsigned short g_bfd4c4; // 0xbfd4c4
extern unsigned char g_bfd4c6; // 0xbfd4c6
extern unsigned char g_bfd4c7; // 0xbfd4c7
void Func_762b10(); // 0x762b10
void Func_762be0(); // 0x762be0
void Func_768040(); // 0x768040
class CUnk_6cb669;
extern CUnk_6cb669 g_949960; // 0x949960
class CUnk_4437ab;
extern CUnk_4437ab g_c0fd80; // 0xc0fd80
extern CUnk_56061a g_c0fed8; // 0xc0fed8
extern CUnk_56061a g_c0fee0; // 0xc0fee0
extern float g_c0f6ac; // 0xc0f6ac
extern float g_c0f6b0; // 0xc0f6b0
extern float g_c0f6b4; // 0xc0f6b4
extern int g_c0fd24; // 0xc0fd24
extern char g_c0fd38; // 0xc0fd38
extern char g_c0fd3a; // 0xc0fd3a
extern float g_940130; // 0x940130
extern int g_c35588; // 0xc35588
extern float g_c0d054; // 0xc0d054
extern int g_c0f694; // 0xc0f694
extern int g_940880; // 0x940880
extern int g_940884; // 0x940884
extern char g_c0fee4; // 0xc0fee4
extern float g_c100ac; // 0xc100ac
extern int g_c100b0; // 0xc100b0
extern char g_c100b7; // 0xc100b7
extern char g_c100b8; // 0xc100b8
extern char g_c100b9; // 0xc100b9
extern float g_c3550c; // 0xc3550c
extern float g_c35514; // 0xc35514
extern char g_c35de8; // 0xc35de8
extern char g_c35ee8; // 0xc35ee8
extern int g_c0fd5c; // 0xc0fd5c
extern int g_c0fd60; // 0xc0fd60
extern int g_c0fd64; // 0xc0fd64
extern int g_c0fd68; // 0xc0fd68
extern int g_c0fd6c; // 0xc0fd6c
extern int g_c0fd70; // 0xc0fd70
extern int g_c0fd74; // 0xc0fd74
extern int g_c09ad8; // 0xc09ad8
extern char g_c09e05; // 0xc09e05
extern char g_c0a12d; // 0xc0a12d
extern char g_c0a455; // 0xc0a455
extern char g_c0a77d; // 0xc0a77d
extern char g_c0aaa5; // 0xc0aaa5
extern char g_c0adcd; // 0xc0adcd
extern char g_c0b0f5; // 0xc0b0f5
extern char g_c0b41d; // 0xc0b41d

// The pointer at 0xc0fd20 is called like QueryPerformanceCounter's 64-bit result (edx:eax).
extern __int64 (*g_pfnReadCounter)();  // 0xc0fd20
extern __int64 g_counterAtSuspend;     // 0xc0fd28
extern __int64 g_counterSuspended;     // 0xc0fd30, total counter ticks spent suspended
extern bool    g_counterSuspendEnabled; // 0xc0fd38
extern unsigned g_counterSuspendDepth;  // 0xc0fd3c

class CUnk_56061a { // placeholder: class unknown (row 0x56061a)
public:
    void Func_561580(int a0);
    bool Func_567bf0(int a0, int a1, int a2);
    bool Func_567c00(int a0, int a1, int a2);
    int Func_5aa800();
    void Func_586990(char a0);
    void Func_590b50();
    void Func_5adfc0(char a0);
    void Func_5adfd0(char a0);
    void Func_5adfe0(char a0);
    void Func_590b30(int a0);
    void Func_5b13d0(float a0, float a1, float a2);
    void Func_567d20(); // 0x567d20
    void Func_567da0(); // 0x567da0
    void Func_568750(); // 0x568750
    int Func_576d40(int a0);
    int Func_577070(int a0);
    int Func_577090(int a0);
    int Func_576dd0(int a0);
    int Func_576df0(int a0);
    int Func_576e10(int a0);
    int Func_576e30(int a0);
    int Func_576e50(int a0);
    int Func_576e70(int a0);
    int Func_576e90(int a0);
    int Func_576eb0(int a0);
    int Func_576ef0(int a0);
    int Func_576f10(int a0);
    int Func_576f30(int a0);
    int Func_576f50(int a0);
    int Func_576f70(int a0);
    int Func_576f90(int a0);
    int Func_576fb0(int a0);
    int Func_576fd0(int a0);
    int Func_576ff0(int a0);
    int Func_577010(int a0);
    int Func_577030(int a0);
    int Func_577050(int a0);
    int Func_5770d0(int a0);
    int Func_5770f0(int a0);
    int Func_577110(int a0);
    int Func_577130(int a0);
    int Func_577150(int a0);
    int Func_577170(int a0);
    int Func_577190(int a0);
    int Func_5771b0(int a0);
    int Func_5771d0(int a0);
    int Func_5771f0(int a0);
    int Func_577210(int a0);
    int Func_577230(int a0);
    int Func_577250(int a0);
    int Func_577270(int a0);
    int Func_5772b0(int a0);
    int Func_5772d0(int a0);
    int Func_585a00();
    void Func_57ac30(); // 0x57ac30
    void Func_57ad50(); // 0x57ad50
    int Func_57b160(int, int, int, int, int); // 0x57b160
    int Func_57b520(int a0, int a1, int a2, int a3);
    void Func_5b2470(int, int); // 0x5b2470
    CUnk_56061a* Func_5b2770(int a0, int a1);
    void Func_57b490(); // 0x57b490
    void Func_57b510();
    bool Func_587940();
    char Func_561250();
    char Func_561260();
    char Func_560780();
    int Func_57b0a0();
    int Func_57b0c0();
    int Func_57b0e0();
    bool Func_590320(int a0, int a1, int a2, int a3);
    bool Func_564930(int a0);
    bool Func_564970(int a0);
    bool Func_5649e0(int a0);
    bool Func_564a50(int a0);
    bool Func_564b60(int a0);
    bool Func_564bd0(int a0);
    bool Func_564c40(int a0);
    bool Func_564cb0(int a0);
    bool Func_568290(int a0);
    void Func_5649c0(int a0, char a1);
    void Func_564a30(int a0, char a1);
    void Func_564aa0(int a0, char a1);
    void Func_564af0(int a0, char a1);
    void Func_564b40(int a0, char a1);
    void Func_564bb0(int a0, char a1);
    void Func_564c20(int a0, char a1);
    void Func_564c90(int a0, char a1);
    void Func_564d00(int a0, char a1);
    void Func_568300(int a0, char a1);
    char pad_0[0x1];
    char field_1; // +0x1
    char pad_2[0x2];
    PoolFlags* field_4; // +0x4
    int field_8; // +0x8
    char pad_c[0x4];
    short field_10; // +0x10
    short field_12; // +0x12
    short field_14; // +0x14
    short field_16; // +0x16
    short field_18; // +0x18
    short field_1a; // +0x1a
    char pad_1c[0x2];
    char field_1e; // +0x1e
    char pad_1f[0xd];
    int field_2c; // +0x2c
    float field_30; // +0x30
    float field_34; // +0x34
    float field_38; // +0x38
    char pad_3c[0x4];
    int field_40; // +0x40
    char pad_44[0x40];
    char field_84; // +0x84
    char field_85; // +0x85
    char pad_86[0xe];
    int field_94[1]; // +0x94
    int field_98[1]; // +0x98
    char pad_9c[0x14];
    int field_b0; // +0xb0
    char pad_b4[0x4];
    int field_b8; // +0xb8
    int field_bc; // +0xbc
    char pad_c0[0x1c];
    char field_dc; // +0xdc
    char field_dd; // +0xdd
    char pad_de[0x1a0a];
    int field_1ae8; // +0x1ae8
    char pad_1aec[0x28];
    int field_1b14; // +0x1b14
    char pad_1b18[0x2c38];
    char field_4750; // +0x4750
    char field_4751; // +0x4751
    char field_4752; // +0x4752
};

class CUnk_56061a_2 { // placeholder: class unknown (row 0x56061a)
public:
    void Func_5b1300();
    void Func_5b12d0();
    void Func_5b1320(float a0);
    void Func_5b1350(float a0, float a1, float a2);
    void Func_5b1390(float a0, float a1, float a2);
    CUnk_56061a_2* Func_5b1180(CUnk_56061a_2* p0);
    CUnk_56061a_2* Func_568a90(float a0, float a1, float a2, float a3);
    CUnk_56061a_2* Func_587900(CUnk_56061a_2* p0, CUnk_56061a_2* p1, CUnk_56061a_2* p2, CUnk_56061a_2* p3);
    void Func_56c140();
    void Func_5b31c0(CUnk_56061a_2* p0, CUnk_56061a_2* p1);
    void Func_5b3160(CUnk_56061a_2* p0, CUnk_56061a_2* p1);
    CUnk_56061a_2* Func_5b1250(CUnk_56061a_2* p0);
    float field_0; // +0x0
    float field_4; // +0x4
    float field_8; // +0x8
    float field_c; // +0xc
    float field_10; // +0x10
    float field_14; // +0x14
    float field_18; // +0x18
    unsigned int field_1c; // +0x1c
    float field_20; // +0x20
    float field_24; // +0x24
    float field_28; // +0x28
    char pad_2c[0x4];
    float field_30; // +0x30
    float field_34; // +0x34
    float field_38; // +0x38
    char pad_3c[0x4];
    unsigned int field_40; // +0x40
    char pad_44[0x20];
    float field_64; // +0x64
    float field_68; // +0x68
    float field_6c; // +0x6c
    char pad_70[0x2a4];
    CUnk_56061a_2* field_314; // +0x314
    CUnk_56061a_2* field_318; // +0x318
    char pad_31c[0xa];
    char field_326; // +0x326
};

class CUnk_56061a_3 { // placeholder: class unknown (row 0x56061a)
public:
    void Func_560710(CUnk_56061a_3* p0, int a1);
    CUnk_56061a_3* Func_568320(CUnk_56061a_3* p0, int a1);
    int Func_5aa7c0(int a0);
    int field_0; // +0x0
    int field_4; // +0x4
    int field_8; // +0x8
    int field_c; // +0xc
    int field_10; // +0x10
    int field_14; // +0x14
    int field_18; // +0x18
    int field_1c; // +0x1c
    int field_20; // +0x20
    int field_24; // +0x24
    char pad_28[0x10];
    int field_38[1]; // +0x38
    char pad_3c[0x1c];
    int field_58; // +0x58
};

class CUnk_4437ab { // placeholder: class unknown
public:
    void Func_4504d0(); // 0x4504d0
};

class CUnk_56061a_4 { // placeholder: class unknown (row 0x56061a)
public:
    unsigned char Func_567ce0(int a0);
    unsigned char Func_567d00(int a0);
    unsigned char Func_5682b0(int a0);
    float Func_5772f0(CUnk_56061a_4* p0);
    void Func_564990(int a0, char a1);
    void Func_564a00(int a0, char a1);
    void Func_564a70(int a0, char a1);
    void Func_564ac0(int a0, char a1);
    void Func_564b10(int a0, char a1);
    void Func_564b80(int a0, char a1);
    void Func_564bf0(int a0, char a1);
    void Func_564c60(int a0, char a1);
    void Func_564cd0(int a0, char a1);
    void Func_5682d0(int a0, char a1);
    float field_0[1]; // +0x0
    unsigned char* field_4; // +0x4
    char pad_8[0x18];
    unsigned char field_20; // +0x20
    char pad_21[0x2];
    unsigned char field_23; // +0x23
    char pad_24[0x70];
    int field_94[1]; // +0x94
};

class CUnk_6cb669 { // placeholder: class unknown
public:
    int Func_6cda20(int*); // 0x6cda20
};

// QueryPerformanceCounter, returned as a 64-bit value.
// 0x560710
void CUnk_56061a_3::Func_560710(CUnk_56061a_3* p0, int a1) { field_14 = p0->field_0; field_18 = p0->field_4; field_1c = p0->field_8; field_58 = a1; }

// 0x560780
char CUnk_56061a::Func_560780() {
    if (field_b0) {
        return 1;
    }
    return field_dd != 0;
}

// 0x561250
char CUnk_56061a::Func_561250() { return field_dc == 1; }

// 0x561260
char CUnk_56061a::Func_561260() { return field_dc == 2; }

// 0x561580
void CUnk_56061a::Func_561580(int a0) {}

// 0x564930
bool CUnk_56061a::Func_564930(int a0) { return field_4[a0].free; }

// 0x564970
bool CUnk_56061a::Func_564970(int a0) { return field_4[a0].free; }

// 0x564990
void CUnk_56061a_4::Func_564990(int a0, char a1) {
    if (a1) {
        field_4[a0] |= 128;
        return;
    }
    field_4[a0] &= 127;
}

// 0x5649c0
void CUnk_56061a::Func_5649c0(int a0, char a1) { field_4[a0].id = a1; }

// 0x5649e0
bool CUnk_56061a::Func_5649e0(int a0) { return field_4[a0].free; }

// 0x564a00
void CUnk_56061a_4::Func_564a00(int a0, char a1) {
    if (a1) {
        field_4[a0] |= 128;
        return;
    }
    field_4[a0] &= 127;
}

// 0x564a30
void CUnk_56061a::Func_564a30(int a0, char a1) { field_4[a0].id = a1; }

// 0x564a50
bool CUnk_56061a::Func_564a50(int a0) { return field_4[a0].free; }

// 0x564a70
void CUnk_56061a_4::Func_564a70(int a0, char a1) {
    if (a1) {
        field_4[a0] |= 128;
        return;
    }
    field_4[a0] &= 127;
}

// 0x564aa0
void CUnk_56061a::Func_564aa0(int a0, char a1) { field_4[a0].id = a1; }

// 0x564ac0
void CUnk_56061a_4::Func_564ac0(int a0, char a1) {
    if (a1) {
        field_4[a0] |= 128;
        return;
    }
    field_4[a0] &= 127;
}

// 0x564af0
void CUnk_56061a::Func_564af0(int a0, char a1) { field_4[a0].id = a1; }

// 0x564b10
void CUnk_56061a_4::Func_564b10(int a0, char a1) {
    if (a1) {
        field_4[a0] |= 128;
        return;
    }
    field_4[a0] &= 127;
}

// 0x564b40
void CUnk_56061a::Func_564b40(int a0, char a1) { field_4[a0].id = a1; }

// 0x564b60
bool CUnk_56061a::Func_564b60(int a0) { return field_4[a0].free; }

// 0x564b80
void CUnk_56061a_4::Func_564b80(int a0, char a1) {
    if (a1) {
        field_4[a0] |= 128;
        return;
    }
    field_4[a0] &= 127;
}

// 0x564bb0
void CUnk_56061a::Func_564bb0(int a0, char a1) { field_4[a0].id = a1; }

// 0x564bd0
bool CUnk_56061a::Func_564bd0(int a0) { return field_4[a0].free; }

// 0x564bf0
void CUnk_56061a_4::Func_564bf0(int a0, char a1) {
    if (a1) {
        field_4[a0] |= 128;
        return;
    }
    field_4[a0] &= 127;
}

// 0x564c20
void CUnk_56061a::Func_564c20(int a0, char a1) { field_4[a0].id = a1; }

// 0x564c40
bool CUnk_56061a::Func_564c40(int a0) { return field_4[a0].free; }

// 0x564c60
void CUnk_56061a_4::Func_564c60(int a0, char a1) {
    if (a1) {
        field_4[a0] |= 128;
        return;
    }
    field_4[a0] &= 127;
}

// 0x564c90
void CUnk_56061a::Func_564c90(int a0, char a1) { field_4[a0].id = a1; }

// 0x564cb0
bool CUnk_56061a::Func_564cb0(int a0) { return field_4[a0].free; }

// 0x564cd0
void CUnk_56061a_4::Func_564cd0(int a0, char a1) {
    if (a1) {
        field_4[a0] |= 128;
        return;
    }
    field_4[a0] &= 127;
}

// 0x564d00
void CUnk_56061a::Func_564d00(int a0, char a1) { field_4[a0].id = a1; }

// 0x567bf0
bool CUnk_56061a::Func_567bf0(int a0, int a1, int a2) { return false; }

// 0x567c00
bool CUnk_56061a::Func_567c00(int a0, int a1, int a2) { return false; }

// 0x567ce0
unsigned char CUnk_56061a_4::Func_567ce0(int a0) { return field_4[a0] & 127; }

// 0x567d00
unsigned char CUnk_56061a_4::Func_567d00(int a0) { return field_4[a0] & 127; }

// 0x567e30
void Func_567e30() { g_c0189c->Func_567d20(); }

// 0x567e70
void Func_567e70() { g_c018a0->Func_567da0(); }

// 0x568290
bool CUnk_56061a::Func_568290(int a0) { return field_4[a0].free; }

// 0x5682b0
unsigned char CUnk_56061a_4::Func_5682b0(int a0) { return field_4[a0] & 127; }

// 0x5682d0
void CUnk_56061a_4::Func_5682d0(int a0, char a1) {
    if (a1) {
        field_4[a0] |= 128;
        return;
    }
    field_4[a0] &= 127;
}

// 0x568300
void CUnk_56061a::Func_568300(int a0, char a1) { field_4[a0].id = a1; }

// 0x568320
CUnk_56061a_3* CUnk_56061a_3::Func_568320(CUnk_56061a_3* p0, int a1) {
    field_0 = p0->field_0;
    field_4 = p0->field_4;
    field_8 = p0->field_8;
    field_c = p0->field_c;
    field_10 = 0;
    field_24 = a1;
    field_14 = 0;
    field_18 = 0;
    field_1c = 0;
    field_20 = 0;
    return this;
}

// 0x568860
void Func_568860() { g_c019b0->Func_568750(); }

// 0x568a90
CUnk_56061a_2* CUnk_56061a_2::Func_568a90(float a0, float a1, float a2, float a3) { field_0 = a0; field_4 = a1; field_8 = a2; field_c = a3; return this; }

// 0x569110
float Func_569110(float a0, float a1) { return a0 * a1; }

// 0x5691f0
void Func_5691f0() {}

// 0x569200
void Func_569200() {}

// 0x569250
void Func_569250() { Func_762b10(); Func_762be0(); Func_768040(); }

// 0x56bed0
void Func_56bed0() {
    g_c09e05 = 0;
    g_c0a12d = 0;
    g_c0a455 = 0;
    g_c0a77d = 0;
    g_c0aaa5 = 0;
    g_c0adcd = 0;
    g_c0b0f5 = 0;
    g_c0b41d = 0;
    g_c09ad8 = 0;
}

// 0x56c140
void CUnk_56061a_2::Func_56c140() {
    if (field_318) {
        field_318->field_40 &= 0xfdffffff;
        field_318->field_40 &= 0x7fffffff;
        field_318 = 0;
    }
    field_314->field_1c |= 1;
    field_326 = 60;
}

// 0x56f530
char Func_56f530(short a0) { return (unsigned)a0 < 82; }

// 0x56f540
float Func_56f540(unsigned short a0) {
    if (a0 < 82) {
        return g_c0c5a8[a0];
    }
    return g_c0c048[a0];
}

// 0x56f580
void Func_56f580(unsigned char a0) {
    if (g_c0bef0[a0] != -1) {
        g_c0bef0[a0] = g_c0bef0[a0] + 1;
    }
}

// 0x56f5a0
void Func_56f5a0(unsigned char a0) { g_c0bef0[a0] = -1; }

// 0x56f620
int Func_56f620() { return 0xc0c080; }

// 0x56fd40
bool Func_56fd40(short a0) {
    if (a0 != 65 && a0 != 66 && a0 != 67 && a0 != 21 && a0 != 22 && a0 != 23 && a0 != 24 && a0 != 25 && a0 != 69 && a0 != 70 && a0 != 71 && a0 != 72 && a0 != 73 && a0 != 74 && a0 != 75 && a0 != 76 && a0 != 77 && a0 != 78 && a0 != 79 && a0 != 80 && a0 != 164 && a0 != 165 && a0 != 160 && a0 != 223 && a0 != 225 && a0 != 229 && a0 != 233 && a0 != 241 && a0 != 242 && a0 != 243 && a0 != 244 && a0 != 230) {
        return false;
    }
    return true;
}

// 0x576d40
int CUnk_56061a::Func_576d40(int a0) { return field_94[a0 + a0 * 2] & 7; }

// 0x576dd0
int CUnk_56061a::Func_576dd0(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 3 & 3; }

// 0x576df0
int CUnk_56061a::Func_576df0(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 5 & 7; }

// 0x576e10
int CUnk_56061a::Func_576e10(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 8 & 7; }

// 0x576e30
int CUnk_56061a::Func_576e30(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 11 & 1; }

// 0x576e50
int CUnk_56061a::Func_576e50(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 12 & 1; }

// 0x576e70
int CUnk_56061a::Func_576e70(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 13 & 1; }

// 0x576e90
int CUnk_56061a::Func_576e90(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 14 & 1; }

// 0x576eb0
int CUnk_56061a::Func_576eb0(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 15 & 1; }

// 0x576ef0
int CUnk_56061a::Func_576ef0(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 17 & 1; }

// 0x576f10
int CUnk_56061a::Func_576f10(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 18 & 1; }

// 0x576f30
int CUnk_56061a::Func_576f30(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 19 & 1; }

// 0x576f50
int CUnk_56061a::Func_576f50(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 20 & 1; }

// 0x576f70
int CUnk_56061a::Func_576f70(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 21 & 1; }

// 0x576f90
int CUnk_56061a::Func_576f90(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 22 & 1; }

// 0x576fb0
int CUnk_56061a::Func_576fb0(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 23 & 3; }

// 0x576fd0
int CUnk_56061a::Func_576fd0(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 25 & 3; }

// 0x576ff0
int CUnk_56061a::Func_576ff0(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 27 & 1; }

// 0x577010
int CUnk_56061a::Func_577010(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 28 & 1; }

// 0x577030
int CUnk_56061a::Func_577030(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 29 & 1; }

// 0x577050
int CUnk_56061a::Func_577050(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 30 & 1; }

// 0x577070
int CUnk_56061a::Func_577070(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 31; }

// 0x577090
int CUnk_56061a::Func_577090(int a0) { return field_98[a0 + a0 * 2] & 1; }

// 0x5770d0
int CUnk_56061a::Func_5770d0(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 2 & 1; }

// 0x5770f0
int CUnk_56061a::Func_5770f0(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 3 & 1; }

// 0x577110
int CUnk_56061a::Func_577110(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 4 & 1; }

// 0x577130
int CUnk_56061a::Func_577130(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 5 & 1; }

// 0x577150
int CUnk_56061a::Func_577150(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 6 & 1; }

// 0x577170
int CUnk_56061a::Func_577170(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 7 & 1; }

// 0x577190
int CUnk_56061a::Func_577190(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 8 & 1; }

// 0x5771b0
int CUnk_56061a::Func_5771b0(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 9 & 1; }

// 0x5771d0
int CUnk_56061a::Func_5771d0(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 10 & 1; }

// 0x5771f0
int CUnk_56061a::Func_5771f0(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 11 & 1; }

// 0x577210
int CUnk_56061a::Func_577210(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 12 & 1; }

// 0x577230
int CUnk_56061a::Func_577230(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 13 & 1; }

// 0x577250
int CUnk_56061a::Func_577250(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 14 & 1; }

// 0x577270
int CUnk_56061a::Func_577270(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 15 & 1; }

// 0x5772b0
int CUnk_56061a::Func_5772b0(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 17 & 1; }

// 0x5772d0
int CUnk_56061a::Func_5772d0(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 18 & 1; }

// 0x5772f0
float CUnk_56061a_4::Func_5772f0(CUnk_56061a_4* p0) {
    return field_0[(field_94[p0->field_20 + p0->field_20 * 2] & 7) + ((field_94[p0->field_23 + p0->field_23 * 2] & 7) + (field_94[p0->field_23 + p0->field_23 * 2] & 7) * 2) * 2];
}

// 0x577be0
float Func_577be0(float a0) { return a0; }

// 0x577c00
float Func_577c00() { return g_bfd4c6 + ((g_bfd4c7 << 4) - g_bfd4c7) * 4 + g_bfd4c4 / 60.0; }

// 0x578940
void Func_578940(char a0) {
    g_c0f694 = 0;
    if (!a0) {
        g_c0d054 = 0.0f;
    }
}

// 0x578c70
void Func_578c70() {}

// 0x578c80
void Func_578c80() { g_c0f694 = 0; g_c0d054 = 0.0f; }

// 0x578d80
float Func_578d80() { return g_c0f6a0 * g_93f8ac; }

// 0x578da0
float Func_578da0() { return g_c0f6a4 * g_93f8ac; }

// 0x578dc0
float Func_578dc0() { return g_c0f6a8 * g_93f8ac; }

// 0x578de0
float Func_578de0() { return g_c0f6ac; }

// 0x578df0
float Func_578df0() { return g_c0f6b0; }

// 0x578e00
float Func_578e00() { return g_c0f6b4; }

// 0x578e10
float Func_578e10() { return g_c0f6b8 * g_93f8ac; }

// 0x578e30
float Func_578e30() { return g_c0f6bc * g_93f8ac; }

// 0x578e50
float Func_578e50() { return g_c0f6c0 * g_93f8ac; }

// 0x57a570
__int64 GetPerformanceCounter() {
    LARGE_INTEGER li;
    QueryPerformanceCounter(&li);
    return li.QuadPart;
}

// Nested suspend: the outermost call records the counter (names from behaviour).
// 0x57a690
void Func_57a690() { g_c0fd38 = 0; }

// 0x57a7e0
void SuspendCounter() {
    if (g_counterSuspendEnabled && ++g_counterSuspendDepth <= 1)
        g_counterAtSuspend = g_pfnReadCounter();
}

// Matching resume: the outermost one adds the suspended ticks to g_counterSuspended.
// 0x57a810
void ResumeCounter() {
    if (g_counterSuspendEnabled && --g_counterSuspendDepth == 0)
        g_counterSuspended += g_pfnReadCounter() - g_counterAtSuspend;
}

// QueryPerformanceCounter minus the suspended ticks (low 32 bits).
// 0x57a840
int Func_57a840() { return g_c0fd24; }

// 0x57a890
DWORD GetPerformanceCounterUnsuspended() {
    LARGE_INTEGER li;
    QueryPerformanceCounter(&li);
    return li.LowPart - (DWORD)g_counterSuspended;
}

// 0x57a8b0
void Func_57a8b0() {
    g_c0fd60 = g_c0fd74;
    g_c0fd64 = g_c0fd74;
    g_c0fd68 = g_c0fd74;
    g_c0fd6c = g_c0fd74;
    g_c0fd38 = 0;
    g_c0fd5c = g_c0fd70;
}

// 0x57a900
void Func_57a900() { g_c0fd3a = 1; }

// 0x57a910
void Func_57a910() { g_c0fd3a = 0; }

// 0x57adb0
void Func_57adb0() { g_c0fed8.Func_57ac30(); g_c0fd80.Func_4504d0(); g_c0fee0.Func_57ad50(); }

// 0x57add0
void Func_57add0() { g_940880 = 6; g_940884 = 9200; g_c0fee4 = 0; }

// 0x57b0a0
int CUnk_56061a::Func_57b0a0() {
    if (field_2c != 4 && !(field_1e & 8)) {
        return 0;
    }
    return 1;
}

// 0x57b0c0
int CUnk_56061a::Func_57b0c0() {
    if (field_2c != 5 && !(field_1e & 16)) {
        return 0;
    }
    return 1;
}

// 0x57b0e0
int CUnk_56061a::Func_57b0e0() {
    if (field_2c != 6 && !(field_1e & 32)) {
        return 0;
    }
    return 1;
}

// 0x57b510
void CUnk_56061a::Func_57b510() { Func_57b490(); }

// 0x57b520
int CUnk_56061a::Func_57b520(int a0, int a1, int a2, int a3) { return Func_57b160(a0, a2, a1, 0, a3); }

// 0x57c310
int Func_57c310(int a0) { return g_c50f88[a0]; }

// 0x57c3b0
void Func_57c3b0() { g_c100ac = 0.0f; g_c100b9 = 0; g_c100b8 = 0; g_c100b7 = 0; g_c100b0 = 0; }

// 0x57c3d0
void Func_57c3d0() {
    g_c100ac = 0.0f;
    g_c100bb = 0;
    g_c100ba = 0;
    g_c100b9 = 0;
    g_c100b8 = 0;
    g_c100b7 = 0;
    g_c100b6 = 0;
    g_c100b5 = 0;
    g_c100b4 = 0;
    g_c100b0 = 0;
    Func_405f90();
}

// 0x585a00
int CUnk_56061a::Func_585a00() { return g_949960.Func_6cda20(&field_8); }

// 0x585b90
bool Func_585b90(CUnk_56061a* p0, CUnk_56061a* p1) {
    if (p0->field_10 >= p1->field_10 && p0->field_16 <= p1->field_16 && p0->field_12 >= p1->field_12 && p0->field_18 <= p1->field_18 && p0->field_14 >= p1->field_14 && p0->field_1a <= p1->field_1a) {
        return true;
    }
    return false;
}

// 0x586120
int Func_586120(unsigned short a0) { return (a0 << 5) + 0xc2eb10; }

// 0x586780
void Func_586780() {}

// 0x586990
void CUnk_56061a::Func_586990(char a0) { field_1 = a0; }

// 0x5869a0
bool Func_5869a0() {
    if (g_c00748 && !g_c004d8) {
        return true;
    }
    return false;
}

// 0x586a90
bool Func_586a90() {
    if (g_c007b9 && !g_c007cd) {
        return true;
    }
    return false;
}

// 0x586ab0
void Func_586ab0(float a0) { g_940130 = a0; }

// 0x586ac0
int Func_586ac0(int a0) { return g_ca3c54[a0]; }

// 0x587900
CUnk_56061a_2* CUnk_56061a_2::Func_587900(CUnk_56061a_2* p0, CUnk_56061a_2* p1, CUnk_56061a_2* p2, CUnk_56061a_2* p3) {
    p0->field_0 = field_6c - field_64;
    p1->field_0 = field_6c + field_64;
    p2->field_0 = field_68 - field_64;
    p3->field_0 = field_68 + field_64;
    return p2;
}

// 0x587940
bool CUnk_56061a::Func_587940() {
    if (field_85 != field_84) {
        field_85 = field_84;
        return true;
    }
    return false;
}

// 0x590230
bool Func_590230() {
    if (g_c007bb && !g_c007cf) {
        return true;
    }
    return false;
}

// 0x590250
bool Func_590250() {
    if (g_c007bc && !g_c007d0) {
        return true;
    }
    return false;
}

// 0x590270
bool Func_590270() {
    if (g_c007bd && !g_c007d1) {
        return true;
    }
    return false;
}

// 0x590290
bool Func_590290() {
    if (g_c007be && !g_c007d2) {
        return true;
    }
    return false;
}

// 0x590320
bool CUnk_56061a::Func_590320(int a0, int a1, int a2, int a3) {
    if (field_b8 > a0 && field_b8 < a1 && field_bc > a2 && field_bc < a3) {
        return true;
    }
    return false;
}

// 0x590b30
void CUnk_56061a::Func_590b30(int a0) { field_1b14 = a0; field_1ae8 = 300; }

// 0x590b50
void CUnk_56061a::Func_590b50() { field_1b14 = 0; field_1ae8 = 300; }

// 0x594c10
char Func_594c10() { return g_c3559c != 0; }

// 0x595080
void Func_595080(int a0) { g_c35588 = a0; }

// 0x5951b0
void Func_5951b0() { g_c35514 = 0.0f; g_c35ee8 = 0; g_c3550c = 0.0f; g_c35de8 = 0; }

// 0x59cbe0
void Func_59cbe0() {}

// 0x5a6520
int Func_5a6520() { return 1; }

// 0x5aa7c0
int CUnk_56061a_3::Func_5aa7c0(int a0) { return field_38[a0]; }

// 0x5aa800
int CUnk_56061a::Func_5aa800() { return field_8; }

// 0x5adfc0
void CUnk_56061a::Func_5adfc0(char a0) { field_4750 = a0; }

// 0x5adfd0
void CUnk_56061a::Func_5adfd0(char a0) { field_4751 = a0; }

// 0x5adfe0
void CUnk_56061a::Func_5adfe0(char a0) { field_4752 = a0; }

// 0x5b1180
CUnk_56061a_2* CUnk_56061a_2::Func_5b1180(CUnk_56061a_2* p0) {
    field_0 = p0->field_0;
    field_4 = p0->field_4;
    field_8 = p0->field_8;
    field_10 = p0->field_10;
    field_14 = p0->field_14;
    field_18 = p0->field_18;
    field_20 = p0->field_20;
    field_24 = p0->field_24;
    field_28 = p0->field_28;
    field_30 = p0->field_30;
    field_34 = p0->field_34;
    field_38 = p0->field_38;
    return p0;
}

// 0x5b1250
CUnk_56061a_2* CUnk_56061a_2::Func_5b1250(CUnk_56061a_2* p0) {
    field_0 = field_0 + p0->field_0;
    field_10 = field_10 + p0->field_10;
    field_20 = field_20 + p0->field_20;
    field_4 = field_4 + p0->field_4;
    field_14 = field_14 + p0->field_14;
    field_24 = field_24 + p0->field_24;
    field_8 = field_8 + p0->field_8;
    field_18 = field_18 + p0->field_18;
    field_28 = field_28 + p0->field_28;
    field_30 = field_30 + p0->field_30;
    field_34 = field_34 + p0->field_34;
    field_38 = field_38 + p0->field_38;
    return this;
}

// 0x5b12d0
void CUnk_56061a_2::Func_5b12d0() {
    field_0 = 1.0f;
    field_4 = 0.0f;
    field_8 = 0.0f;
    field_10 = 0.0f;
    field_18 = 0.0f;
    field_20 = 0.0f;
    field_24 = 0.0f;
    field_30 = 0.0f;
    field_34 = 0.0f;
    field_38 = 0.0f;
    field_14 = 1.0f;
    field_28 = 1.0f;
}

// 0x5b1300
void CUnk_56061a_2::Func_5b1300() {
    field_0 = 1.0f;
    field_4 = 0.0f;
    field_8 = 0.0f;
    field_10 = 0.0f;
    field_18 = 0.0f;
    field_20 = 0.0f;
    field_24 = 0.0f;
    field_14 = 1.0f;
    field_28 = 1.0f;
}

// 0x5b1320
void CUnk_56061a_2::Func_5b1320(float a0) {
    field_0 = a0;
    field_4 = 0.0f;
    field_8 = 0.0f;
    field_10 = 0.0f;
    field_18 = 0.0f;
    field_20 = 0.0f;
    field_24 = 0.0f;
    field_30 = 0.0f;
    field_34 = 0.0f;
    field_38 = 0.0f;
    field_14 = a0;
    field_28 = a0;
}

// 0x5b1350
void CUnk_56061a_2::Func_5b1350(float a0, float a1, float a2) {
    field_0 = a0;
    field_4 = 0.0f;
    field_8 = 0.0f;
    field_10 = 0.0f;
    field_14 = a1;
    field_18 = 0.0f;
    field_20 = 0.0f;
    field_24 = 0.0f;
    field_28 = a2;
    field_30 = 0.0f;
    field_34 = 0.0f;
    field_38 = 0.0f;
}

// 0x5b1390
void CUnk_56061a_2::Func_5b1390(float a0, float a1, float a2) {
    field_0 = 1.0f;
    field_4 = 0.0f;
    field_8 = 0.0f;
    field_10 = 0.0f;
    field_18 = 0.0f;
    field_20 = 0.0f;
    field_24 = 0.0f;
    field_14 = 1.0f;
    field_28 = 1.0f;
    field_30 = a0;
    field_34 = a1;
    field_38 = a2;
}

// 0x5b13d0
void CUnk_56061a::Func_5b13d0(float a0, float a1, float a2) { field_30 = a0; field_34 = a1; field_38 = a2; }

// 0x5b2770
CUnk_56061a* CUnk_56061a::Func_5b2770(int a0, int a1) { field_40 = 0; Func_5b2470(a0, a1); return this; }

// 0x5b3160
void CUnk_56061a_2::Func_5b3160(CUnk_56061a_2* p0, CUnk_56061a_2* p1) {
    field_0 = p0->field_0 * p1->field_0 + p0->field_30 + p0->field_10 * p1->field_4 + p0->field_20 * p1->field_8;
    field_4 = p0->field_4 * p1->field_0 + p0->field_34 + p0->field_14 * p1->field_4 + p0->field_24 * p1->field_8;
    field_8 = p0->field_8 * p1->field_0 + p0->field_38 + p0->field_18 * p1->field_4 + p0->field_28 * p1->field_8;
}

// 0x5b31c0
void CUnk_56061a_2::Func_5b31c0(CUnk_56061a_2* p0, CUnk_56061a_2* p1) {
    field_0 = p0->field_10 * p1->field_4 + p0->field_0 * p1->field_0 + p0->field_20 * p1->field_8;
    field_4 = p0->field_4 * p1->field_0 + p0->field_14 * p1->field_4 + p0->field_24 * p1->field_8;
    field_8 = p0->field_8 * p1->field_0 + p0->field_18 * p1->field_4 + p0->field_28 * p1->field_8;
}

// 0x5b3260
CUnk_56061a_2* Func_5b3260(CUnk_56061a_2* p0, CUnk_56061a_2* p1, CUnk_56061a_2* p2) {
    p0->field_0 = p2->field_4 * p1->field_10 + p2->field_0 * p1->field_0 + p2->field_8 * p1->field_20;
    p0->field_4 = p2->field_0 * p1->field_4 + p2->field_4 * p1->field_14 + p2->field_8 * p1->field_24;
    p0->field_8 = p2->field_0 * p1->field_8 + p2->field_4 * p1->field_18 + p2->field_8 * p1->field_28;
    return p0;
}

// 0x5b32c0
CUnk_56061a_2* Func_5b32c0(CUnk_56061a_2* p0, CUnk_56061a_2* p1, CUnk_56061a_2* p2) {
    p0->field_0 = p1->field_4 * p2->field_4 + p2->field_0 * p1->field_0 + p1->field_8 * p2->field_8;
    p0->field_4 = p1->field_0 * p2->field_10 + p1->field_4 * p2->field_14 + p1->field_8 * p2->field_18;
    p0->field_8 = p1->field_0 * p2->field_20 + p1->field_4 * p2->field_24 + p1->field_8 * p2->field_28;
    return p0;
}

// 0x5b3320
CUnk_56061a_2* Func_5b3320(CUnk_56061a_2* p0, CUnk_56061a_2* p1, CUnk_56061a_2* p2) {
    p0->field_0 = p2->field_4 * p1->field_10 + p2->field_0 * p1->field_0 + p2->field_8 * p1->field_20 + p1->field_30;
    p0->field_4 = p2->field_0 * p1->field_4 + p2->field_4 * p1->field_14 + p2->field_8 * p1->field_24 + p1->field_34;
    p0->field_8 = p2->field_0 * p1->field_8 + p2->field_4 * p1->field_18 + p2->field_8 * p1->field_28 + p1->field_38;
    return p0;
}

// 0x5b34b0
int Func_5b34b0(unsigned char a0) { return g_943410[a0]; }

#include "Vector.h"
#include <windows.h>
#include "Placeable.h"
#include "Pool.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "Unk_56061a.h"

// Unit 0x57abf0-0x57c2e0 (split from unit_56061a.cpp; start: low objmap boundary, behaviour agrees): wanted level.
class CUnk_56061a;
class CUnk_4437ab;
extern CUnk_4437ab g_c0fd80; // 0xc0fd80
extern CUnk_56061a g_c0fed8; // 0xc0fed8
extern CUnk_56061a g_c0fee0; // 0xc0fee0
extern int g_940880; // 0x940880
extern int g_940884; // 0x940884
extern char g_c0fee4; // 0xc0fee4

class CUnk_4437ab { // placeholder: class unknown
public:
    void Func_4504d0(); // 0x4504d0
};

extern int   g_c0fed8_57a; // 0xc0fed8
extern short g_c0fedc_57a; // 0xc0fedc
extern int   g_c0fee0_57a; // 0xc0fee0
struct CObj_c0fd80 {
    void Func_450350(); // 0x450350
};
extern CObj_c0fd80 gObj_c0fd80; // 0xc0fd80
// 0x57abf0
void Func_57abf0() {
    g_c0fed8_57a = 0;
    g_c0fedc_57a = 0;
    gObj_c0fd80.Func_450350();
    g_c0fee0_57a = 0;
}

// 0x57adb0
void Func_57adb0() { g_c0fed8.Func_57ac30(); g_c0fd80.Func_4504d0(); g_c0fee0.Func_57ad50(); }

// 0x57add0
void Func_57add0() { g_940880 = 6; g_940884 = 9200; g_c0fee4 = 0; }

extern int gMaxWantedLevel_940880;   // 0x940880
extern int gMaxChaos_940884;         // 0x940884
// 0x57afc0
void SetMaxWantedLevel_57afc0(int level) {
    static const int chaos[7] = {0, 0x73, 0x16d, 0x36b, 0x708, 0xdac, 0x1af4};
    if ((unsigned)level <= 6) {
        gMaxWantedLevel_940880 = level;
        gMaxChaos_940884 = chaos[level];
    }
}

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

// wanted-state reset (the object 0x564830 creates, 0x29c): counters, 16 records of 0x1c, flags
// behavioural
// 0x57b490
void CUnk_56061a::Func_57b490() {
    char* b = (char*)this;
    b[0x1e] &= 0xc0;
    *(float*)(b + 0x14) = 1.0f;
    for (int o = 0; o <= 0x10; o += 4)
        *(int*)(b + o) = 0;
    *(short*)(b + 0x18) = 0;
    b[0x28] = 0;
    b[0x298] = 0;
    *(int*)(b + 0x2c) = 0;
    *(int*)(b + 0x30) = 0;
    *(int*)(b + 0x1a) = 0;
    for (int o = 0x1f4; o <= 0x218; o += 4)
        *(int*)(b + o) = 0;
    for (int i = 0; i < 16; i++)
        *(int*)(b + 0x34 + i * 0x1c) = 0;
}

// 0x57b510
void CUnk_56061a::Func_57b510() { Func_57b490(); }

// 0x57b520
int CUnk_56061a::Func_57b520(int a0, int a1, int a2, int a3) { return Func_57b160(a0, a2, a1, 0, a3); }

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_940878; // 0x940878
// 0x89ae00 target: ??__Eg_c0fed4@@YAXXZ
float g_c0fed4 = g_940878 * 10.0; // 0xc0fed4

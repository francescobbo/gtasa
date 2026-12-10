#pragma once
// Objects that are not identified: each has only a few out-of-line functions (plain setters and copies) that nothing
// in the exe calls, so there is no caller, vtable or RTTI to name the class. Each is defined here once; the name is a
// description of what the functions do plus the address of the unit that holds them. Layouts: what those functions touch.

// Collision/ColStore.cpp
// What is left of the old view: four out-of-line copies of inline accessors whose class is not proved (none has
// a caller, a vtable slot or a RTTI owner): 0x41cd40, 0x4219c0, 0x421fe0, 0x422030. The layout is from them only.
class CBulkView_41b0e0 {
public:
    unsigned int Func_41cd40(int param_2);
    void Func_422030(unsigned short param_2);
    void Func_4219c0(unsigned int param_2, unsigned int param_3);
    void Func_421fe0(unsigned int param_2, unsigned int param_3);
    unsigned int field_0; // +0x0 (written by Func_4219c0 and Func_421fe0)
    unsigned int field_4; // +0x4
    unsigned char field_8; // +0x8
    char pad_9[0x5];
    unsigned short field_e; // +0xe
};

// Scripts/ScriptBrainsAndTaskHelpers.cpp
class CBulkView_46f3a0 {
public:
    void Func_470250(char* param_2);
};

// Scripts/ScriptBrainsAndTaskHelpers.cpp
// Func_46f460 only: the owner of its int fields +0x10 / +0x14 is not identified (no caller in the repo).
// Func_470200 moved to CMatrix (include/Matrix.h, pos at +0x30).
// name inferred: only a setter of the int pair at +0x10 / +0x14 (0x46f460), no caller
class CIntPairRecord_46f3a0 {
public:
    void Func_46f460(int a0, int a1);
    char pad_0[0x10];
    int field_10; // +0x10
    int field_14; // +0x14
};

// Scripts/ScriptBrainsAndTaskHelpers.cpp
// name inferred: dead object of plain setters (4 floats at +0, +0x10 / +0x31 chars, +0x20 float, +0x44 int, bit flags), no caller
class CParamRecord_46f3a0 {
public:
    void Func_46f490(char a0);
    void Func_46f570(char a0);
    void Func_470180(int a0);
    void Func_470190(float a0);
    CParamRecord_46f3a0* Func_4701e0(float a0, float a1, float a2, float a3);
    void Func_46fe50(char a0);
    void Func_470160(char a0);
    float field_0; // +0x0
    float field_4; // +0x4
    float field_8; // +0x8
    float field_c; // +0xc
    char field_10; // +0x10
    char pad_11[0xf];
    float field_20; // +0x20
    unsigned char : 3;
    unsigned char field_24_b3 : 1; // +0x24
    unsigned char : 4;
    char pad_25[0xc];
    char field_31; // +0x31
    char pad_32[0x12];
    int field_44; // +0x44
    unsigned char : 3;
    unsigned char field_48_b3 : 1; // +0x48
    unsigned char : 4;
};

// Tasks/TaskTypes/TaskComplexFollowLeaderInFormation.cpp
// name inferred: dead object: three ints at +4..+0xc copied to +0x28..+0x30 by 0x6c4c90
class CVec3Record_6c30d0 {
public:
    void Func_6c4c90(CVec3Record_6c30d0* p0);
    char pad_0[0x4];
    int field_4; // +0x4
    int field_8; // +0x8
    int field_c; // +0xc
    char pad_10[0x18];
    int field_28; // +0x28
    int field_2c; // +0x2c
    int field_30; // +0x30
};

// src/platform/DebugOverlay.cpp
// name inferred: dead object: a char setter at +0x3c (0x778580) and an int setter at +0x44 (0x778590)
class CByteIntSetters_778130 {
public:
    void Func_778580(char a0);
    void Func_778590(int a0);
    char pad_0[0x3c];
    char field_3c; // +0x3c
    char pad_3d[0x7];
    int field_44; // +0x44
};

// Entity/PedFieldSetters.cpp
class CPedFieldSetters { // name inferred: 0x498620 sets the player data (+0x480) byte +0x84 (m_bPlayerSprintDisabled in PlayerPedData.h) of a ped; setters of +0x30 and +0xcc
public:
    void Func_498690(int a0);
    void Func_498680(float a0);
    char Func_498620(char a0);
    char pad_0[0x30];
    int field_30; // +0x30
    char pad_34[0x50];
    char field_84; // +0x84
    char pad_85[0x47];
    float field_cc; // +0xcc
    char pad_d0[0x3b0];
    CPedFieldSetters* field_480; // +0x480
};

// src/Fx/FxPrtMult.cpp
// name inferred: dead object: 0x4b2a00 sets the char at +0x8; it sits in the CFxSystem (0x4b2620) code
class CFxByteSetter_4b261b {
public:
    void Func_4b2a00(char a0);
    char pad_0[0x8];
    char field_8; // +0x8
};

// Events/CEventHandler.cpp
// name inferred: only a mask test of the ushort at +0xa (0x4c14a0), no caller
class CSeekEntityFlagTest_4c12b0 {
public:
    char Func_4c14a0(int a0);
    char pad_0[0xa];
    unsigned short field_a; // +0xa
};

// Events/CEventHandler.cpp
// name inferred: these two setters (0x4c14e0, 0x4c1510) write fields +0xd / +0x10 / +0x14 / +0x18 of an object that is NOT proved to be the
// CEventHandler (EventHandler.h: its +0x10..+0x18 are history members, which these never touch by name); kept as their own view
class CEventHandlerSetters_4c12b0 {
public:
    void Func_4c14e0(float a0);
    void Func_4c1510(int a0, int a1, char a2);
    char pad_0[0xd];
    char field_d; // +0xd
    char pad_e[0x2];
    int field_10;   // +0x10
    int field_14;   // +0x14
    float field_18; // +0x18
};

// src/Entity/Ped/GangInfo.cpp
// name inferred: dead object with a flag word at +0x1c (set / test), an int at +8 and a float at +0xc
class CFlagParamBlock_5fa438 {
public:
    void Func_5fa820(int a0);
    void Func_5fa890(float a0);
    bool Func_5fa870(int a0);
    float Func_5fa880(); // 0x5fa880 returns the float at +0xc
    char pad_0[0x8];
    int field_8;   // +0x8
    float field_c; // +0xc
    char pad_10[0xc];
    int field_1c; // +0x1c
};

// src/Entity/Ped/GangInfo.cpp
// name inferred: dead object of float / int / flag setters (a 2d vector add at +0, floats +8 / +0x14 / +0x18, flags +0x1c); not the weapon info (0x7771e0 returns a CWeaponInfo)
class CParamBlock_5fa438 {
public:
    void Func_5fa730(float a0);
    void Func_5fa740(float a0);
    void Func_5fa830(int a0);
    void Func_5fa8b0(float a0);
    void Func_5fa8c0(float a0);
    unsigned int Func_5fa850(unsigned int a0);
    unsigned int Func_5fa860(unsigned int a0);
    CParamBlock_5fa438* Func_5fa710(CParamBlock_5fa438* p0);
    float field_0; // +0x0
    float field_4; // +0x4
    float field_8; // +0x8
    int field_c;   // +0xc
    char pad_10[0x4];
    float field_14;        // +0x14
    float field_18;        // +0x18
    unsigned int field_1c; // +0x1c
    char pad_20[0x14];
    int field_34; // +0x34
};

// Tasks/TaskTypes/Vec3CopyHelper.cpp
// name inferred: dead object: three dwords at +0 copied to +0x24 by 0x67f8a0
class CVec3Copy_67f891 {
public:
    void Func_67f8a0(CVec3Copy_67f891* p0);
    int field_0; // +0x0
    int field_4; // +0x4
    int field_8; // +0x8
    char pad_c[0x18];
    int field_24; // +0x24
    int field_28; // +0x28
    int field_2c; // +0x2c
};

// src/Path/PatrolRoute.cpp
// name inferred: dead object: a count capped at 8 (+0) and a position at +8 that 0x690b80 sets only on change
class CPositionRecord_690941 {
public:
    void Func_690f80(int a0);
    void Func_690b80(float a0, float a1, float a2, char a3);
    int field_0; // +0x0
    char pad_4[0x4];
    float field_8;  // +0x8
    float field_c;  // +0xc
    float field_10; // +0x10
};

// src/Path/PatrolRoute.cpp
// Owner unknown (the placeholder is kept for these three; see the report): 0x690950, 0x690b30, 0x690b50
// name inferred: dead object: a float pair copied by 0x690950, an int at +8, a 4-bit field at +0x1c
class CPairRecord_690941 {
public:
    char Func_690b40();
    void Func_690b30(int a0);
    CPairRecord_690941* Func_690950(CPairRecord_690941* p0);
    void Func_690b50(char a0);
    float field_0; // +0x0
    float field_4; // +0x4
    int field_8;   // +0x8
    char pad_c[0x10];
    unsigned char field_1c_b0 : 4; // +0x1c
    unsigned char : 4;
};

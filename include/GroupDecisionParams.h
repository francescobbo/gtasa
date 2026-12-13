#pragma once
// left: 4 unreferenced setters (0x61aa60, 0x61aa90, 0x61abc0, 0x61ac90), owner unknown; 0x61ae00 is CDecisionMakers::Func_61ae00
// name inferred: four setters with no caller; the unit (0x617381-0x61aec0) is ped group / decision-maker code, no other evidence
class CGroupDecisionParams {
public:
    void Func_61aa60(int a0);
    bool Func_61aa70(); // advances +0, wrapping after +4; returns whether the old value was zero
    void Func_61aa90(int a0);
    int Func_61ab70() const; // 0x61ab70 returns +4
    int Func_61abd0() const; // 0x61abd0 returns +0x10
    void Func_61abc0(int a0);
    void ResetWithFlags(char a0, char a1, char a2);
    int field_0;   // +0x0
    int field_4;   // +0x4
    short field_8; // +0x8
    char pad_a[0x2];
    char field_c; // +0xc
    char field_d; // +0xd
    char field_e; // +0xe
    char pad_f[0x1];
    int field_10; // +0x10
};

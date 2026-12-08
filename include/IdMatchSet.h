#pragma once
// name inferred: two matchers over 4 ids (src/Entity/Ped/PedIK.cpp row 0x617381-0x61aec0); its methods are
// unreferenced inline copies. Proposed file name: IdMatchSet.h

// 4 values, 4 more, and a flag (all match when clear)
class CIdMatchSet {
public:
    bool Func_61aaa0(int a); // 0x61aaa0 a is one of the 4 values (or the flag is clear)
    bool Func_61aad0(int a); // 0x61aad0 an entry with value -2 and second value a (or the flag is clear)
    int field_0[4];          // +0x0
    int field_10[4];         // +0x10
    char field_20;           // +0x20
};

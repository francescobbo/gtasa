#pragma once
// The octree of the colour quantiser (0x5c0000 and the callers in unit_5bb5d7.cpp). RTTI: COctTree
// (vtable 0x8b20ac, the 0x28-byte node in the pool at 0xc4ed38; ctor 0x5bfb00) and COctTreeBase
// (vtable 0x8b20b8, derived: the root object at 0xc4ece4, ctor 0x5c0300). One declaration serves both
// here: a node is viewed as a COctTreeBase and never touches +0x28 / +0x2c.
class COctTreeBase {
public:
    COctTreeBase();                                                         // 0x5c0300
    int Func_5bfd30();                                                      // 0x5bfd30
    int Func_5bfb40();                                                      // 0x5bfb40 the number of children (the shorts at +0xa that are >= 0)
    void Func_5c0280();                                                     // 0x5c0280
    bool Func_5c0350(unsigned char a0, unsigned char a1, unsigned char a2); // 0x5c0350 (slot 0 of the node's vtable, 0x8b20ac)
    void Func_5bfe60(unsigned char* a0);                                    // 0x5bfe60 (slot 1 of the node's vtable)
    int Func_5c0000(int a0);                                                // 0x5c0000
    int Func_5bff90(unsigned char a0, unsigned char a1, unsigned char a2);  // 0x5bff90
    bool Func_5c04e0(int a0, int a1, int a2);                               // 0x5c04e0
    void Func_5c05c0(int a0);                                               // 0x5c05c0
    virtual bool InsertTree(int a0, int a1, int a2);                        // 0x5c04a0
    virtual void FillPalette(int a0);                                       // 0x5c0020 (returns nothing: ret 4 after a call, eax not set)
    int field_4;                                                            // +0x4
    unsigned char field_8;                                                  // +0x8
    char pad_9;
    short field_a[8]; // +0xa (-1)
    int field_1c;     // +0x1c
    int field_20;     // +0x20
    int field_24;     // +0x24
    int field_28;     // +0x28
    int field_2c;     // +0x2c
};

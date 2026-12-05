#pragma once
// The pool at 0xcba5c8 (CEntryPool_71e). 128 entries of 0x34 bytes at +0x0, free list at +0x1a00, used list at
// +0x1a0c, count at +0x1a18 (layout and the rest of the class: the full definition in Vehicle.cpp, which
// still keeps its own copy). Only the methods the units call are declared here.
struct CEntryPool_71e {
    bool Init();                // 0x71e6d0 puts all 128 entries on the free list
    int Func_71e840(int count); // 0x71e840 frees up to count entries
    void Update(float t);       // 0x71f760
    void Func_71e710();         // 0x71e710 (defined in Vehicle.cpp as a __fastcall function on the pool)
};
extern CEntryPool_71e g_cba5c8; // 0xcba5c8

#pragma once
// The object at 0x91c21c (an ambience / mission sound manager; no RTTI, placeholder name). Its methods are
// defined in src/unit_4d9422.cpp (as CUnk_4d9422); the scripted sound events (0x4f86d0) call them.
class CUnk_91c21c {
public:
    void Func_4e0f30(int ev);    // 0x4e0f30 stores ev at +0xc
    void ResetAndInit_4e0f40();  // 0x4e0f40
};
extern CUnk_91c21c gUnk_91c21c; // 0x91c21c

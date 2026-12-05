#pragma once
// CUpsideDownCarCheck: shared class of the units' copies CUpsideDownCarCheck_46a, CUpsideDownCarCheck_46a7 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CUpsideDownCarCheck {
public:
    static bool __stdcall IsCarUpsideDown(char* vehicle); // 0x468750 (stdcall: the original never reads ecx)
    void Add(int handle);                                 // 0x4687f0
    void Remove(int handle);                              // 0x468830
    char HasBeenUpsideDown(int handle);                   // 0x468860
    void UpdateTimers();                                  // 0x46a690

    char b[0x30]; // Six (handle, elapsed milliseconds) pairs.
};
extern CUpsideDownCarCheck gScrB; // 0xac029c

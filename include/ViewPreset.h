#pragma once
// A camera view preset read from the "views.txt" file (0x637990 loads them, 0x637750 frees them): a linked
// list at 0xca3de8 of 0x24-byte records, counted at 0xca3dec. Name from the file name and the "View%d" default names.
struct CViewPreset {
    // seven floats, copied in order from the file's line by 0x637c00:
    float values[7];    // +0x0 values[0..2] position, [3] (+0xc) a rotation about the first axis (negated when applied),
                        // [4] (+0x10) a rotation about the second axis, [5] (+0x14) near clip plane, [6] (+0x18) far clip plane
    char* name;         // +0x1c (RwMalloc'ed)
    CViewPreset* next;  // +0x20
};
typedef char CViewPreset_size_check[sizeof(CViewPreset) == 0x24 || sizeof(void*) != 4 ? 1 : -1];

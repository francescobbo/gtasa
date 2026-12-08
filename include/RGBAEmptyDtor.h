#pragma once
#include "RGBA.h"

// A colour object whose class has an empty destructor (the global gets an atexit of a `ret`, e.g. 0x89d720 for
// gFogCol 0xc0f69c, 0x89dab0 for 0xc90990), which the shared CRGBA does not declare: a derived class gives the same
// code (unidiomatic, only to match). Name descriptive: the real class of these globals is unknown.
struct CRGBAGlobal : CRGBA {
    CRGBAGlobal(unsigned char r, unsigned char g, unsigned char b, unsigned char a) : CRGBA(r, g, b, a) {}
    ~CRGBAGlobal() {}
};

// A colour object with a default constructor (no code, 0x468200) and an out-of-line destructor (0x43f6b0, `ret`):
// the legend colours gBlipLegendColours (Radar.cpp) and the menu's local array. Its destructor is out of line, so each
// array gets the destructor loop of the original.
struct CRGBAOutOfLine : CRGBA {
    CRGBAOutOfLine() {}
    ~CRGBAOutOfLine(); // 0x43f6b0
};

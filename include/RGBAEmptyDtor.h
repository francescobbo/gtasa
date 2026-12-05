#pragma once
#include "RGBA.h"

// A colour object whose class has an empty destructor (the global gets an atexit of a `ret`, e.g. 0x89d720 for
// gFogCol 0xc0f69c, 0x89dab0 for 0xc90990), which the shared CRGBA does not declare: a derived class gives the same
// code (unidiomatic, only to match). Name descriptive: the real class of these globals is unknown.
struct CRGBAEmptyDtor : CRGBA {
    CRGBAEmptyDtor(unsigned char r, unsigned char g, unsigned char b, unsigned char a) : CRGBA(r, g, b, a) {}
    ~CRGBAEmptyDtor() {}
};

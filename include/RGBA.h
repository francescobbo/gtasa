#pragma once
// CRGBA: shared class of the units' copies CRGBA_46d, CRGBA_4f5, CRGBA_521, CRGBA_54e, CRGBA_5eb, CRGBA_5f9, CRGBA_74d, CRGBA_c0f69c, CRGBA_c90990 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CRGBA {
public:
    unsigned char r, g, b, a; // +0x0 .. +0x3 (unit_5ebb90.cpp: JPEG decoder fills a pixel, a = 0xff)
};
typedef char CRGBA_size_check[sizeof(CRGBA) == 4 ? 1 : -1];

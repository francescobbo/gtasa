#pragma once
#include "RGBAEmptyDtor.h"
// CHudColours: shared class of the units' copies CHudColours_43f, CHudColours_44a6, CHudColours_4f5, CHudColours_5a1, CHudColours_736, CHudColours_74d, CHudColours_904, CHudColours_c3633c (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CHudColours {
public:
    CHudColours();
    __declspec(noinline) CRGBA* GetRGBA(CRGBA* out, unsigned char i);                // 0x59c7a0  (from Darkel.cpp)
    unsigned GetIntColour(unsigned char i);                                    // 0x59c6c0  (from Radar.cpp)
    __declspec(noinline) CRGBA* GetRGB(CRGBA* out, unsigned char i, unsigned char a); // 0x59c7d0  (from Font.cpp)
    CRGBA* Func_59c690(unsigned char a0, char a1, char a2, char a3, char a4); // 0x59c690 sets entry a0 (r, g, b, a), returns it
    CRGBAOutOfLine m_colours[15]; // +0x0 the 15 colours as 0xAABBGGRR (static initializer 0x89b1a0)
};
typedef char CHudColours_size_check[sizeof(CHudColours) == 0x3c ? 1 : -1];
extern CHudColours gHudColours; // 0xc3633c

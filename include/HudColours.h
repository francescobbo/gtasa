#pragma once
struct CRGBA_72f340;
// CHudColours: shared class of the units' copies CHudColours_43f, CHudColours_44a6, CHudColours_4f5, CHudColours_5a1, CHudColours_736, CHudColours_74d, CHudColours_904, CHudColours_c3633c (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CHudColours {
public:
    CRGBA_72f340* GetRGBA(CRGBA_72f340* out, unsigned char i);                 // 0x59c7a0  (from Darkel.cpp)
    unsigned GetIntColour(unsigned char i);                                    // 0x59c6c0  (from Radar.cpp)
    CRGBA_72f340* GetRGB(CRGBA_72f340* out, unsigned char i, unsigned char a); // 0x59c7d0  (from unit_734240.cpp)
};

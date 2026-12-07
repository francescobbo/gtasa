#pragma once
// Declarations of unit_74c880.cpp's functions that other units call.
struct CVector;

// a marker of type at pos with a third of the alpha (rotateRate is not read: every caller passes it, ret leaves 11 args)
void PlaceMarkerSet(intptr_t id, unsigned short type, CVector* pos, float size, unsigned char r, unsigned char g,
                    unsigned char b, unsigned char a, unsigned short pulse, float pulseFrac, short rotateRate); // 0x752240

#pragma once
// Declarations of the GXT string and font functions (Font.cpp, GxtString.cpp) that other units call.
#include "RGBA.h"

// names from the Android build's CFont (eFontAlignment / eFontStyle)
enum { FO_CENTRE = 0, FO_FONT_STYLE_STANDARD = 1 };

void GxtStrcpy(const char* src, char* dst); // 0x735c40
char* CopyGxtString(char* dst, const char* src); // 0x735cb0 GXT string copy
void FontSetScale(float x, float y);                // 0x736c00
void FontSetColor(CRGBA c);                         // 0x736ca0
void FontSetFontStyle(unsigned char a);                  // 0x736d30
void FontSetCentreSize(float a);                    // 0x736d80
void FontSetDropColor(CRGBA c);                     // 0x736db0
void FontSetEdge(unsigned char edge);               // 0x736e60
void FontSetProportional(unsigned char a);                  // 0x736e80
void FontSetBackground(unsigned char a, unsigned char b); // 0x736e90
void FontSetOrientation(unsigned char a);                  // 0x736ef0
void PrintString(float x, float y, const char* s);  // 0x738180
void FontRender();                                 // 0x737b80 jmp thunk to RenderFontBuffer

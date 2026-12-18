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
void StrUpper(char* key); // 0x735d70 (a-z upper-cased in place)
// names from Android CFont (SetScale for the language, SetSlant, SetWrapx, SetRightJustifyWrap, SetAlphaFade, SetDropShadowPosition, SetBackgroundColor, SetJustify, GetNumberLines, GetStringWidth, PrintStringFromBottom)
void FontSetScaleForLanguage(float x, float y);    // 0x736c20 the scale, x narrowed (* 0.8) for languages 1..4
void FontSetSlant(float angle);                    // 0x736c90
void FontSetWrapx(float x);                        // 0x736d70
void FontSetRightJustifyWrap(float wrap);          // 0x736d90
void FontSetAlphaFade(float alpha);                // 0x736da0
void FontSetDropShadowPosition(unsigned char amount); // 0x736e40
void FontSetBackgroundColor(CRGBA color);          // 0x736eb0
void FontSetJustify(unsigned char justify);        // 0x736ee0
float FontGetStringWidth(const char* s, bool includeSpaces, bool usingScriptValues); // 0x737a70
short FontGetNumberLines(float x, float y, const char* s); // 0x738050
void FontPrintStringFromBottom(float x, float y, const char* s); // 0x738290

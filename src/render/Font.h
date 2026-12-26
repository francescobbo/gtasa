#pragma once
// Declarations of the GXT string and font functions (Font.cpp, GxtString.cpp) that other units call.
#include "RGBA.h"

// names (eFontAlignment / eFontStyle)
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
// names (SetScale for the language, SetSlant, SetWrapx, SetRightJustifyWrap, SetAlphaFade, SetDropShadowPosition, SetBackgroundColor, SetJustify, GetNumberLines, GetStringWidth, PrintStringFromBottom)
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

// declared for the units that call them (tools/declhome.py --move)
struct CStaticLifetimeAnchor;
float FontCharWidth(unsigned char c);
void FontGetTextRect(CRect* r, float x, float y, const char* s); // 0x7380b0 the text's screen rect
unsigned char FontMapChar(unsigned char c, char mode);
void FreeFontSprites_54b(bool buttonsOnly);             // 0x7360e0
void Func_735da0(unsigned char* s);
const char* Func_736660(const char* s);
void Func_736c70(float a, float b);       // 0x736c70
unsigned char Func_736f30(unsigned char c);
void Func_738080(float x, float y, const char* s);
float GlyphWidth_735dd0(unsigned char c);
int GxtCharStrlen(const char* s);                          // 0x735ce0
char* GxtStrcat(char* dst, const char* s);             // 0x735c70
void InitFontPerFrame();                    // 0x737110
bool LoadFontValues();                    // 0x735e20
const char* ParseToken_736690(const char* s, unsigned char* color, char isShadow, char* letter);
void PrintChar_736170(float x, float y, unsigned char c);
void PrintStringPart_737440(float x, float y, const char* start, const char* end, float spacing);
int ProcessString_737b90(char draw, float x0, float y, const char* s); // 0x737b90
void RenderFontBuffer();               // 0x737150: render the text buffer
float ScriptTextCharWidth(unsigned char c);
unsigned char ToGameChar(unsigned char c);                                                    // 0x736be0
void UpperGxtStr(char* dst);                                               // 0x736ab0
extern unsigned short gCharRemap_94cf70[0x80];
extern float gGameAccelerationConst_PlaneTrail;

// declared for the units that call them (tools/declhome.py --move)
extern CStaticLifetimeAnchor gStatic_89cae0;
extern CStaticLifetimeAnchor gStatic_89caf0;

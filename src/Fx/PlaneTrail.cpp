#include "Entity.h"
#include "FontDetails.h"
#include "ColourSet_577.h"
#include "rw_min.h"
#include "DataGlobals.h"
#include "Placeable.h"
#include "HudColours.h"
#include "Vector.h"
#include "PlaneTrail.h"
#include <windows.h>
#include <mmsystem.h>
#include <ddraw.h>
#include <dsound.h>
#include <d3d9.h>
#include "Pool.h"
#include "TheScriptsData.h"
#include "FontRun.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "RGBA.h"
#include "Sprite2d.h"
#include "Matrix.h"
#include "Object.h"
#include "Escalator.h"
#include "Camera.h"
#include "ObjectPoolSlot.h"
#include "RwGlobals.h"
#include "BaseModelInfo.h"
#include "FallingGlassPane.h"
#include "Timer.h"
#include "MenuMgr.h"
#include "Im3DVertex.h"
#include "DataGlobalsC.h"
#include "AEAudioGameState.h"
#include "Pools.h"
#include "ColModel.h"
#include "Font.h"
// Boundary: unproven: objmap low confidence (run 0x734240-0x738350). The font and GXT string code (GxtStrcpy is inlined into UpperGxtStr, so they stay together).

FILE* FileOpen(const char* name, const char* mode);
int FileClose(FILE* f);
void SetWorkDir(const char* dir);
char* LoadLine(FILE* f);
extern float gAspectRatio;
extern unsigned char gClockHours;
void UpdateCoronaCoors_731010(uintptr_t id, CVector* pos, float farClip, float angle);
extern float gRain;
extern float gWeatherA;
extern float gWeatherB;
void WorldRemove(class CEntity* e);
void RenderPlaneTrails();
extern char gDeletingObjects;
void ClearSomething_73eab0();
extern float gTimeStep;
void WorldAdd(CEntity* e);
void FlushSpriteBuffer_756b20();
void FlushSpriteBatch();
unsigned char FontMapChar(unsigned char c, char mode);
float FontCharWidth(unsigned char c);
float Func_737a70(const char* s, bool full, bool scriptText);
void PrintStringPart_737440(float x, float y, const char* start, const char* end, float spacing);
void RenderFontBuffer();
extern int gScreenH;
int FindTxdSlot(const char* name);
void RemoveTxdSlot(int slot);
extern unsigned char gFontNewLine;
extern unsigned char gFontToken;
extern char* gFontBufferPtr;
void Func_753b70();
extern unsigned short gScriptTextIndex;
int GxtStrlen(const char* s);
void ExpandKeyTokens(char* s);
extern char gStatNameBuf[356];
int ProcessString_737b90(char draw, float x0, float y, const char* s);
void ShutdownEscalators();

float Func_734240();
void Func_7342d0();
void Func_7346d0();
void RenderPlaneTrails();
void ClearPlaneTrails_734540();
void Func_734ac0();
void Func_734b80();
void ShutdownEscalators();
void ShutdownMovingThings();
void InitObjGroups();
void Func_735bc0();
void GxtStrcpy(const char* src, char* dst);
char* GxtStrcat_735c70(char* dst, const char* s);
char* CopyGxtStringAtOffset(char* dst, const char* src, int offset);
unsigned char* CopyUppercaseGxtString(unsigned char* dst, const unsigned char* src);
void Func_735da0(unsigned char* s);
int GxtStrlen_735ce0(const char* s);
void StrUpper(char* s);
float GlyphWidth_735dd0(unsigned char c);
bool LoadFontValues();
void PrintChar_736170(float x, float y, unsigned char c);
const char* Func_736660(const char* s);
const char* ParseToken_736690(const char* s, unsigned char* color, char isShadow, char* letter);
void UpperGxtStr(char* s);
unsigned char FontMapChar(unsigned char c, char mode);
unsigned char ToGameChar(unsigned char c);
void FreeFontSprites_54b(bool buttonsOnly);
void FontSetScale(float x, float y);
void Func_736c20(float x, float y);
void Func_736c70(float a, float b);
void Func_736c90(float a);
void FontSetColor(CRGBA c);
void FontSetFontStyle(unsigned char a);
void Font_736d70(float a);
void FontSetCentreSize(float a);
void Font_736d90(float a);
void Func_736da0(float a);
void FontSetDropColor(CRGBA c);
void Func_736e40(unsigned char a);
void FontSetEdge(unsigned char edge);
void FontSetProportional(unsigned char a);
void FontSetBackground(unsigned char a, unsigned char b);
void Func_736eb0(CRGBA c);
void FontSetJustify(unsigned char a);
void FontSetOrientation(unsigned char a);
unsigned char Func_736f30(unsigned char c);
float ScriptTextCharWidth(unsigned char c);
float FontCharWidth(unsigned char c);
void InitFontPerFrame();
void RenderFontBuffer();
void PrintStringPart_737440(float x, float y, const char* start, const char* end, float spacing);
float Func_737a70(const char* s, bool full, bool scriptText);
void FontRender();
int ProcessString_737b90(char draw, float x0, float y, const char* s);
short GetNumberLines_738050(float x, float y, const char* s);
void Func_738080(float x, float y, const char* s);
void GetTextRect_7380b0(CRect* r, float x, float y, const char* s);
void PrintString(float x, float y, const char* s);
void PrintStringFromBottom_738290(float x, float y, const char* s);

extern unsigned short gCharRemap_94cf70[0x80];
extern bool gFontsLoaded;
extern float g_94cf64;
extern CStaticLifetimeAnchor gStatic_89cae0;
extern CStaticLifetimeAnchor gStatic_89caf0;
extern CSprite2d gFontSprites[2];
extern CSprite2d gButtonSprites[15];

// Ownership inferred from monotone .bss order between surrounding globals.
bool gFontsLoaded; // 0xcd1c56
CPlaneTrail gPlaneTrails_cd1950[3]; // 0xcd1950
CFontRun gFontRenderState; // 0xcd2078 name: Android CFont::RenderState
unsigned short gModelId_93fefc = 65535; // 0x93fefc
unsigned short gModelId_93ff00 = 65535; // 0x93ff00
char gFontBuffer[0x200]; // 0xcd1c58 (name: Android font.cpp fontBuffer): up to the next global (0xcd1e58); the queue flushes when a string would pass +0x1cc, so a header (0x30) plus string can reach +0x1fc
CFontDetails gFontDetails; // 0xcd2038
unsigned char gFontProps[2][0xd2]; // 0xcd1e58
CEscalator gEscalators[32]; // 0xccef50 name: Android CEscalators::aArray
short gLineIndices_94cf18[38] = {0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13, 14, 14, 15, 15, 16, -10486, 14755, -10486, 15523, 14564, 16862}; // 0x94cf18 (0 1 1 2 2 3 ...)
char gDeletingObjects; // 0xccef44
char* gFontBufferPtr; // 0xcd1c50
unsigned char gFontToken; // 0xcd1c54 icon of the current token
unsigned char gFontNewLine; // 0xcd1c55
float g_ccef48 = g_94cf64 * 10.0; // 0xccef48

// 0x734240
float Func_734240() {
    // Force the separate x87 store and reload used by the original.
    if (gMenu.m_bWidescreenOn) {
        gAspectRatio = 1.6161615f;
        return static_cast<const volatile float&>(gAspectRatio);
    }
    if (gCamera.m_WideScreenOn) {
        gAspectRatio = 1.1363636f;
        return static_cast<const volatile float&>(gAspectRatio);
    }
    gAspectRatio = 1.2121211f;
    return static_cast<const volatile float&>(gAspectRatio);
}

// 0x734290
CEscalator::CEscalator() {
    matrix.m_attached = 0;
    matrix.m_ownsAttached = 0;
    created = 0;
    for (int i = 0; i < 42; i++)
        objects[i] = 0;
}

// 0x7342b0
CEscalator::~CEscalator() {}

// 0x7342d0
void Func_7342d0() {}
// the trail as a line strip of its recent points, fading over 30 s; points older than that cleared
// 0x734350
void CPlaneTrail::Render(float brightness) {
    int n = 0;
    int a = (int)(brightness * 110.0);
    if (!a)
        return;
    CIm3DVertex* v = gTempVerts;
    for (int i = 0; i < 16; i++) {
        unsigned age = gTimeMs - time[i];
        if (age > 30000) {
            time[i] = 0;
            continue;
        }
        if (!time[i])
            continue;
        double f = (30000.0 - age) / 10000.0;
        if (f > 1.0)
            f = 1.0;
        n++;
        v->color = (int)(f * a) << 24 | 0xffffff;
        v->pos = pos[i];
        v++;
    }
    if (n > 1) {
        RwRenderStateSet(0xc, 1);
        RwRenderStateSet(10, 5);
        RwRenderStateSet(0xb, 6);
        RwRenderStateSet(1, 0);
        if (RwIm3DTransform(gTempVerts, n, 0, 0x18)) {
            RwIm3DRenderIndexedPrimitive(1, gLineIndices_94cf18, n * 2 - 2);
            RwIm3DEnd();
        }
    }
}

// 0x7344b0
void CPlaneTrail::Add(CVector p) {
    bool shifted = false;
    if (time[0] && gTimeMs - time[0] > 2000) {
        shifted = true;
        for (int i = 15; i > 0; i--) {
            pos[i] = pos[i - 1];
            time[i] = time[i - 1];
        }
    }
    pos[0] = p;
    if (shifted || time[0] == 0)
        time[0] = gTimeMs;
}

extern unsigned char gClockHours;                                                     // 0xbfd4c7
void UpdateCoronaCoors_731010(uintptr_t id, CVector* pos, float farClip, float angle); // 0x731010
void RegisterCorona(uintptr_t id, void* entity, unsigned char r, unsigned char g, unsigned char b, unsigned char a,
                    CVector* pos, float size, float farClip, unsigned char texture, char flare, char reflection,
                    char checkObstacles, char unk, float angle, char longDistance, float nearClip,
                    char fadeState, float fadeSpeed, char onlyFromBelow, char reflectionDelay); // 0x7310c0
// the plane trails' time points cleared (0 = unused)
// 0x734540
void ClearPlaneTrails_734540() {
    for (int r = 0; r < 3; r++)
        for (int k = 0; k < 16; k++)
            gPlaneTrails_cd1950[r].time[k] = 0;
}

void WorldRemove(class CEntity* e);    // 0x57c480
// the three plane trails, as bright as the weather and the sky colour allow
// 0x734590
void RenderPlaneTrails() {
    float b = 1.0f - gWeatherB;
    float f2 = 1.0f - gWeatherA;
    if (b < f2)
        f2 = b;
    float f3 = 1.0f - gRain;
    if (!(f2 < f3))
        f2 = f3;
    unsigned short m = gCurColours_c0f6a0.m_nSkyBottomRed > gCurColours_c0f6a0.m_nSkyBottomGreen ? gCurColours_c0f6a0.m_nSkyBottomRed : gCurColours_c0f6a0.m_nSkyBottomGreen;
    if (m > gCurColours_c0f6a0.m_nSkyBottomBlue)
        m = gCurColours_c0f6a0.m_nSkyBottomRed > gCurColours_c0f6a0.m_nSkyBottomGreen ? gCurColours_c0f6a0.m_nSkyBottomRed : gCurColours_c0f6a0.m_nSkyBottomGreen;
    else
        m = gCurColours_c0f6a0.m_nSkyBottomBlue;
    float s = (float)(m * 0.00390625);
    if (!(s > f2))
        f2 = s;
    if (!(f2 > 0.0001f))
        return;
    for (int i = 0; i < 3; i++)
        gPlaneTrails_cd1950[i].Render(f2);
}

// 0x7346a0
void Func_7346a0(CVector p, int trail) {
    gPlaneTrails_cd1950[trail].Add(p);
}

// three lights circling in the sky (positions from the time), with trails; at night their coronas
// blink (registered every 0x200 ms phase, else only moved)
// 0x7346d0
void Func_7346d0() {
    unsigned t = gTimeMs;
    unsigned char h;
    CVector p;
    {
        float a = (float)(t & 0x1ffff) * 4.793690095539205e-05;
        p = CVector((float)(sinf(a) * 2590.0), (float)(cosf(a) * 2200.0), 550.0f);
        gPlaneTrails_cd1950[0].Add(p);
        h = gClockHours;
        if (h > 22 || h < 7) {
            if (t & 0x200)
                RegisterCorona(0x65, 0, 0xff, 0, 0, 0xff, &p, 5.0f, 2000.0f, 1, 0, 0, 0, 0, 0.0f, 0, 1.5f, 0, 15.0f, 0, 0);
            else
                UpdateCoronaCoors_731010(0x65, &p, 2000.0f, 0.0f);
            h = gClockHours;
            t = gTimeMs;
        }
    }
    {
        float a = (float)(t & 0x1ffff) * 4.793690095539205e-05;
        p = CVector((float)(sinf(a) * 2000.0), (float)(cosf(a) * -2600.0), 500.0f);
        gPlaneTrails_cd1950[1].Add(p);
        if (h > 21 || h < 7) {
            if ((t + 350) & 0x200)
                RegisterCorona(0x66, 0, 0xff, 0xff, 0x80, 0xff, &p, 5.0f, 2000.0f, 1, 0, 0, 0, 0, 0.0f, 0, 1.5f, 0, 15.0f, 0, 0);
            else
                UpdateCoronaCoors_731010(0x66, &p, 2000.0f, 0.0f);
            t = gTimeMs;
            h = gClockHours;
        }
    }
    {
        float a = (float)(t & 0x1ffff) * 4.793690095539205e-05;
        p = CVector((float)(cosf(a) * 2100.0), (float)(sinf(a) * 1300.0), 600.0f);
        gPlaneTrails_cd1950[2].Add(p);
        if (h > 20 || h < 6) {
            if ((t + 200) & 0x200)
                RegisterCorona(0x67, 0, 0xff, 0xff, 0xff, 0xff, &p, 5.0f, 2000.0f, 1, 0, 0, 0, 0, 0.0f, 0, 1.5f, 0, 15.0f, 0, 0);
            else
                UpdateCoronaCoors_731010(0x67, &p, 2000.0f, 0.0f);
        }
    }
}

extern float gRain;         // 0xd0d074
extern float gWeatherA;        // 0xd0d050
extern float gWeatherB;        // 0xd0d054
// 0x734ac0
void Func_734ac0() {}

// 0x734b00
void CEscalator::SwitchOff() {
    if (!created)
        return;
    for (int i = 0; i < count[0] + count[1] + count[2]; i++) {
        CObject** o = &objects[i];
        if (*o) {
            WorldRemove(*o);
            gDeletingObjects = 1;
            if (*o)
                delete (CEntity*)*o;
            gDeletingObjects = 0;
            *o = 0;
        }
    }
    created = 0;
}

void RenderPlaneTrails(); // 0x734590
// 0x734b80
void Func_734b80() { RenderPlaneTrails(); }

extern char gDeletingObjects;       // 0xccef44 (set while deleting)
void WorldRemove(class CEntity* e);          // 0x57c480
// 0x89ca90 target: ??__Eg_ccef48@@YAXXZ

// deactivates the record(s) this entity owns (+0xa4), deleting their objects
// 0x734b90
void CEntity::Func_734b90() {
    for (int i = 0; i < 32; i++) {
        CEscalator* r = &gEscalators[i];
        if (!r->active || r->id != this)
            continue;
        r->SwitchOff();
        r->active = 0;
    }
}

// name: Android CEscalators::Shutdown (SwitchOff inlined)
// 0x734c30
void ShutdownEscalators() {
    for (int i = 0; i < 32; ++i) {
        gEscalators[i].SwitchOff();
        gEscalators[i].active = 0;
    }
}

// 0x89cab0 target: ??__EgEscalators@@YAXXZ
// 0x89dfa0 target: ??__FgEscalators@@YAXXZ

// Separate retail leaf entries return incoming ECX without accessing storage.
// The fastcall adapters preserve observed ABI; original class ownership is unestablished.
// 0x7342c0
void* __fastcall Func_7342c0(void* self) { return self; }

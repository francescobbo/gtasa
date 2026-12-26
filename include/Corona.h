#pragma once
#include "Vector.h"
// A registered corona (0x3c bytes, 64 at 0xccdfd8).
struct CRegisteredCorona {
    CVector pos;              // +0x0
    uintptr_t id;             // +0xc an identity key: an object address plus a slot
    void* texture;            // +0x10
    float size;               // +0x14
    float angle;              // +0x18
    float farClip;            // +0x1c
    float nearClip;           // +0x20
    float groundDist;         // +0x24 height above the ground (flags36 bit 2: known)
    float fadeSpeed;          // +0x28
    unsigned char r, g, b, a; // +0x2c
    unsigned char fadeAlpha;  // +0x30
    char registered;          // +0x31
    char flare;               // +0x32
    char reflection;          // +0x33
    unsigned char flags34;    // +0x34 bit 0 obstacle check, bit 1 new
    char justCreated;         // +0x35
    unsigned char flags36;    // +0x36 bit 0 long distance, 1 only from below, 3 reflection delay, 4 attached
    char pad_37;
    class CEntity* entity; // +0x38
    __declspec(noinline) void Update();
};
typedef char CRegisteredCorona_size_check[sizeof(CRegisteredCorona) == 0x3c || sizeof(void*) != 4 ? 1 : -1];

// One lens flare entry of the headlight / sun flare tables (name from behaviour).
struct CLensFlareDef {
    float pos;
    float size;
    short r, g, b, intensity;
    short tex;
    short pad;
}; // 0x14, tex 0 ends

// The corona manager's state.
class CCoronas {
public:
    enum { MAX_NUM_CORONAS = 64 };
    static float SunScreenX;                  // 0xccdfc0
    static float SunScreenY;                  // 0xccdfc4
    static bool SunBlockedByClouds;           // 0xccdfc8
    static int bChangeBrightnessImmediately;  // 0xccdfcc
    static int NumCoronas;                    // 0xccdfd0
    static CRegisteredCorona aCoronas[MAX_NUM_CORONAS]; // 0xccdfd8
};
void RegisterCorona(uintptr_t id, void* entity, unsigned char r, unsigned char g, unsigned char b,
                    unsigned char alpha, CVector* pos, float size, float farClip, unsigned char texture, char flare, char reflection,
                    char checkObstacles, char unk, float angle, char longDistance, float nearClip,
                    char fadeState, float fadeSpeed, char onlyFromBelow, char reflectionDelay); // 0x7310c0

// declared for the units that call them (tools/declhome.py --move)
struct CStaticLifetimeAnchor;
extern RwTexture* gPlateCharset;     // 0xcceee4
extern RwTexture* gPlateBacks[3]; // 0xcceee8
extern void* gPlateCharsetPixels; // 0xccef00
void DoSunAndMoon();                          // 0x731140
float FadeVectorLocation(float x, float y, float unused, float r);
float GetDayNightBalance();
float GetSunSizeDiv10();
void InitCoronas();                             // 0x72f420
void RegisterCoronaWithTexture(uintptr_t id, CVehicle* entity, unsigned char r, unsigned char g, unsigned char b, unsigned char a,
                           CVector* pos, float size, float farClip, void* texture, char flare, char reflection,
                           char checkObstacles, char unk, float angle, char longDistance, float nearClip,
                           char fadeState, float fadeSpeed, char onlyFromBelow, char reflectionDelay);                     // 0x730ca0
void RenderCoronaReflections();                     // 0x730110
void RenderCoronas();
void RenderSunReflection();
void ShutdownCoronas();                        // 0x72f4a0
void UpdateCoronaCoors(uintptr_t id, CVector* pos, float farClip, float angle); // 0x731010
void UpdateCoronas();                          // 0x72f7f0
extern char gCoronaSpriteMaskNames[10][0x1a];
extern char gCoronaSpriteNames[10][0x1a];
extern float gGameAccelerationConstX10_Corona;
extern float gGameAccelerationConstX10_CoronaB;
extern float gGameAccelerationConst_Corona;
extern CLensFlareDef gHeadLightsFlareDef[27];
extern CLensFlareDef gSunFlareDef[27];
extern void* gRoadSignFontPixels;          // 0xccef10: its raster, locked for reading
extern RwTexture* gRoadSignFont;           // 0xccef0c: "roadsignfont" texture (particle txd)

// declared for the units that call them (tools/declhome.py --move)
struct CStaticLifetimeAnchor;
extern CStaticLifetimeAnchor gStatic_89ca50;
extern CStaticLifetimeAnchor gStatic_89ca60;

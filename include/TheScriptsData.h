#pragma once
// Data records of the script engine (CTheScripts): their layouts and member names are from gta-reversed's
// CTheScripts.h (tUsedObject, tScriptSphere, tScriptText, tScriptRectangle), paired by offset and size with the
// accesses in TheScripts.cpp. Only the 32-bit layout is claimed (size checks skip 64-bit).
#include "Vector.h"
#include "Checkpoint.h"

struct tUsedObject { // 0xabc4e0: models the mission script requested by name
    char szModelName[24];
    int nModelIndex; // +0x18
};
typedef char tUsedObject_size_check[sizeof(tUsedObject) == 0x1c || sizeof(void*) != 4 ? 1 : -1];

struct tScriptSphere { // 0xb08bc0 [16]
    bool m_bUsed;      // +0x0
    char m_f1;         // +0x1
    short m_nUniqueId; // +0x2 the reference counter of the script handle
    unsigned m_nId;    // +0x4
    CVector m_vCoords; // +0x8
    float m_fRadius;   // +0x14
};
typedef char tScriptSphere_size_check[sizeof(tScriptSphere) == 0x18 || sizeof(void*) != 4 ? 1 : -1];

struct tScriptText {                  // 0xb08d40 [..]: the script's text lines; CTheScripts::NumberOfIntroTextLinesThisFrame (0xabc4d8) is the next one
    float Scale[2];                   // +0x0 x, y
    unsigned char Color[4];           // +0x8 r, g, b, a
    bool Justify;                     // +0xc
    bool IsCentered;                  // +0xd
    bool HasBg;                       // +0xe
    bool HasBgTextOnly;               // +0xf
    float WrapX;                      // +0x10
    float CentreSize;                 // +0x14
    unsigned char BgColor[4];         // +0x18
    bool IsProportional;              // +0x1c
    unsigned char DropShadowColor[4]; // +0x1d
    signed char DropShadow;           // +0x21
    signed char TextEdge;             // +0x22
    bool IsDrawBeforeFade;            // +0x23
    bool HasRightJustify;             // +0x24
    int FontStyle;                    // +0x28
    float Pos[2];                     // +0x2c x, y
    char GXTKey[8];                   // +0x34
    int NumberToInsert1;              // +0x3c
    int NumberToInsert2;              // +0x40
};
typedef char tScriptText_size_check[sizeof(tScriptText) == 0x44 || sizeof(void*) != 4 ? 1 : -1];

struct tScriptRectangle {                 // 0xb0a6c0 [..]: drawn script rectangles / sprites; the next one is at 0xabc4cc
    int m_nType;                          // +0x0 1 title and message, 2 text, 3 mono-colour rect, 4 textured rect
    bool m_bDrawBeforeFade;               // +0x4
    char field_5;                         // +0x5
    short m_nTextureId;                   // +0x6
    float cornerA[2];                     // +0x8 x, y
    float cornerB[2];                     // +0x10 x, y
    float m_nAngle;                       // +0x18
    unsigned char m_nTransparentColor[4]; // +0x1c r, g, b, a
    char gxt1[8];                         // +0x20
    short field_28;                       // +0x28
    char gxt2[8];                         // +0x2a
    short field_32;                       // +0x32
    int m_Alignment;                      // +0x34
    unsigned m_nTextboxStyle;             // +0x38
};
typedef char tScriptRectangle_size_check[sizeof(tScriptRectangle) == 0x3c || sizeof(void*) != 4 ? 1 : -1];

// the script thing tables (script handle = index | reference << 16; GetScriptThingIndex 0x488d00 / GetScriptThingHandle 0x488ad0),
// one per thing type of gta-reversed's eScriptThingType: 0 sphere, 1 effect system, 2 search light, 3 checkpoint, 4 sequence task, 5 fire
struct tScriptEffectSystem { // 0xabbaa0 [..]
    bool m_bUsed;            // +0x0
    short m_nId;             // +0x2 the reference counter of the script handle
    void* m_pFxSystem;       // +0x4 (FxSystem_c*)
};
typedef char tScriptEffectSystem_size_check[sizeof(tScriptEffectSystem) == 0x8 || sizeof(void*) != 4 ? 1 : -1];
extern tScriptEffectSystem gScriptFx[0x20]; // 0xabbaa0

struct tScriptSearchlight { // 0xb0c6c0 [..]: only the in-use flag and the reference counter are declared (gta-reversed has the rest)
    bool m_bUsed;           // +0x0
    char pad_1[3];
    short m_nId; // +0x4
    char pad_6[0x7c - 6];
};
typedef char tScriptSearchlight_size_check[sizeof(tScriptSearchlight) == 0x7c || sizeof(void*) != 4 ? 1 : -1];

struct tScriptCheckpoint {     // 0xabba00 [..]
    bool m_bUsed;              // +0x0
    char m_field_1;            // +0x1
    short m_nId;               // +0x2
    CCheckpoint* m_Checkpoint; // +0x4
};
typedef char tScriptCheckpoint_size_check[sizeof(tScriptCheckpoint) == 0x8 || sizeof(void*) != 4 ? 1 : -1];
extern tScriptCheckpoint gScrN[0x14]; // 0xabba00

struct tScriptSequence { // 0xabb8f8 [..]
    bool m_bUsed;        // +0x0
    char pad_1;
    short m_nId; // +0x2
};
typedef char tScriptSequence_size_check[sizeof(tScriptSequence) == 0x4 || sizeof(void*) != 4 ? 1 : -1];

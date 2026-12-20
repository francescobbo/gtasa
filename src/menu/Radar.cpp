#include "Common.h"
#include "FrontendRect.h"
#include "Maths.h"
#include "Pad.h"
#include "MouseState.h"
#include "RGBAEmptyDtor.h"
#include "Text.h"
#include "Pickups.h"
#include "TheScriptsData.h"
#include "DataGlobals.h"
#include "Vector.h"
#include "RadarPoint.h"
#include "RadarTrace.h"
#include "RadarBlipTextureName.h"
#include "ColModel.h"
#include "Pickup.h"
#include "HudColours.h"
#include "PlayerInfo.h"
#include "Sprite2d.h"
#include <windows.h>
#include "Ped.h"
#include "PlayerPed.h"
#include "Vehicle.h"
#include "Pool.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "Im2DVertex.h"
#include "RGBA.h"
#include "BaseModelInfo.h"
#include "ColModel.h"
#include "StaticObjects.h"
#include "RwGlobals.h"
#include "Vector2D.h"
#include "Camera.h"
#include "EntryExit.h"
#include "Timer.h"
#include "Zone.h"
#include "ZoneInfo.h"
#include "TxdPool.h"
#include "DataGlobalsC.h"
#include "AEAudioGameState.h"
#include "Pools.h"
#include "PlayerPed.h"
#include "MarkerQueue.h"
#include "MenuMgr.h"
#include "GameLogic.h"
#include "TheScripts.h"
tRadarTrace gRadarTraces[175]; // 0xc36858 name: Android CRadar::ms_RadarTrace
int gRadarTxds[12*12]; // 0xc365f8

// Unit 0x59f8b0-0x5a6240 (split from FindPlayer.cpp; start: low objmap boundary, behaviour agrees): radar.
extern unsigned char gPlayerIndex; // 0xc100bc: current player index
extern unsigned char gPlayerIndex; // 0xc100bc

// radar blips (175 of 0x28 at 0xc36858; names ours): +0 colour, +4 entity handle, +8 position,
// +0x14 generation (ushort), +0x18 scale, +0x1c short, +0x20, +0x24 byte, +0x25 flags (bit 1 in use,
// bit 2 short range), +0x26 display (bits 0-1) and type (bits 2-5)

void Func_5a2c80();                           // 0x5a2c80
float* Func_5610d0(float* out, int player);   // 0x5610d0: player position
void WorldToRadar(float* radar, float* world); // 0x5a06c0: world -> radar
float LimitRadarPoint(float* v);                  // 0x5a0420
extern char gHideAllFrontEndMapBlips; // 0xabbe21
extern char gRadarShowBlipOnAllLevels; // 0xabbe22
extern char gRadarZoomValue; // 0xabbe23
extern char gPlayerIsOffTheMap; // 0xabbe24
extern char gRiotIntensity; // 0xabbe25
extern char gPlayerHasMetDebbieHarry; // 0xabbe26

// 0x943158: radar blip texture and mask names (64 entries; mask is "" in all of them)
RadarBlipTextureName gRadarBlipNames_943158[64] = {
    {"", ""},
    {"", ""},
    {"radar_centre", ""},
    {"arrow", ""},
    {"radar_north", ""},
    {"radar_airYard", ""},
    {"radar_ammugun", ""},
    {"radar_barbers", ""},
    {"radar_BIGSMOKE", ""},
    {"radar_boatyard", ""},
    {"radar_burgerShot", ""},
    {"radar_bulldozer", ""},
    {"radar_CATALINAPINK", ""},
    {"radar_CESARVIAPANDO", ""},
    {"radar_chicken", ""},
    {"radar_CJ", ""},
    {"radar_CRASH1", ""},
    {"radar_diner", ""},
    {"radar_emmetGun", ""},
    {"radar_enemyAttack", ""},
    {"radar_fire", ""},
    {"radar_girlfriend", ""},
    {"radar_hostpitaL", ""},
    {"radar_LocoSyndicate", ""},
    {"radar_MADDOG", ""},
    {"radar_mafiaCasino", ""},
    {"radar_MCSTRAP", ""},
    {"radar_modGarage", ""},
    {"radar_OGLOC", ""},
    {"radar_pizza", ""},
    {"radar_police", ""},
    {"radar_propertyG", ""},
    {"radar_propertyR", ""},
    {"radar_race", ""},
    {"radar_RYDER", ""},
    {"radar_saveGame", ""},
    {"radar_school", ""},
    {"radar_qmark", ""},
    {"radar_SWEET", ""},
    {"radar_tattoo", ""},
    {"radar_THETRUTH", ""},
    {"radar_waypoint", ""},
    {"radar_TorenoRanch", ""},
    {"radar_triads", ""},
    {"radar_triadsCasino", ""},
    {"radar_tshirt", ""},
    {"radar_WOOZIE", ""},
    {"radar_ZERO", ""},
    {"radar_dateDisco", ""},
    {"radar_dateDrink", ""},
    {"radar_dateFood", ""},
    {"radar_truck", ""},
    {"radar_cash", ""},
    {"radar_flag", ""},
    {"radar_gym", ""},
    {"radar_impound", ""},
    {"radar_light", ""},
    {"radar_runway", ""},
    {"radar_gangB", ""},
    {"radar_gangP", ""},
    {"radar_gangY", ""},
    {"radar_gangN", ""},
    {"radar_gangG", ""},
    {"radar_spray", ""},
};
extern CSprite2d gRadarSprites[64];               // 0xc383b8: radar sprites
int FindTxdSlot(const char* name);                   // 0x765ea0
void PushCurrentTxd();                               // 0x765cd0
void SetCurrentTxd(int slot);                        // 0x766020
void PopCurrentTxd();                                // 0x765ce0

extern int gScreenH;                                          // 0xca3db4
void Func_5a04b0(float* x, float* y);                         // 0x5a04b0
static void RadarRenderState(int state, uintptr_t value);     // render state via ((char*)gRwEngineInstance) (+0x20)
void StreamingRemoveModel(int id);       // 0x408cd0
void RequestModel(int id, int flags);  // 0x408b00
extern char gIplLoadingDisabled; // 0x95c796
void PlaceMarkerCone(intptr_t id, CVector* pos, float size, unsigned char r, unsigned char g, unsigned char b,
                     unsigned char a, unsigned short pulse, float pulseFrac, short rot, char e); // 0x753480
void Func_5a0810();                            // 0x5a0810
CVector* FindPlayerSpeed(int player);          // 0x560d60
float gRadarCentreX; // 0xc383b0 radar centre x
float gRadarCentreY; // 0xc383b4 radar centre y
void Func_5a3cd0();                            // 0x5a3cd0
float gRadarRange; // 0xc36494
unsigned char gAirstripLocation; // 0xc36480 name: Android CRadar::airstrip_location (uint8)
int gAirstripBlip; // 0xc36484 name: Android CRadar::airstrip_blip
extern float gRadarRange;            // 0xc36494
extern int gScreenH;                                                                              // 0xca3db4
void Func_5a55a0();                                                                               // 0x5a55a0
void RadarToScreen(float* screen, float* radar);                                                    // 0x5a0620: radar -> screen
void Func_5a04b0(float* x, float* y);                                                             // 0x5a04b0
void Func_5a32f0(int sprite, float x, float y, unsigned char alpha);                              // 0x5a32f0
void DrawEntityBlip(int blip, char pass);                                                            // 0x5a44b0: entity blip
void Func_5a4220(int blip, char pass);                                                            // 0x5a4220: coordinate blip
char Func_5a0d20(int sprite, char layer);                                                         // 0x5a0d20
void Func_5a1bf0(float x, float y);                                                               // 0x5a1bf0
void Func_5a1ac0(CSprite2d* s, float x, float y, float angle, int w, int h, CRGBA c); // 0x5a1ac0
float Func_561100(int player);                                                                    // 0x561100: heading
float gRadarTransformCos; // 0xc36488 radar rotation cos (name: Android Radar.cpp gTransformCos; 1 when north-up, 0x5a0829)
float gRadarTransformSin; // 0xc3648c radar rotation sin (name: Android Radar.cpp gTransformSin; 0 when north-up)
float gRadarAngle; // 0xc36490 radar angle
extern CIm2DVertex gSpriteVerts[8];                                            // 0xd0bac0
extern float gSpriteNearZ;                                                     // 0xd0bab8
int Im2DRenderPrimitive(int type, void* verts, int count);                     // 0x761d00
void SetSpriteMaskVertices_757430(int count, const float* positions, float z); // 0x757430
void SetTexturedSpriteVertices_757010(int count, const float* positions, const float* uv,
                                      CRGBA color); // 0x757010
void* GetFirstTexture(void* dictionary);                   // 0x7617b0
float gRadarTileLeft_5a1 = 1000000.0f; // 0x94336c
float gRadarTileTop_5a1 = -1000000.0f; // 0x943370
float gRadarTileRight_5a1 = -1000000.0f; // 0x943374
float gRadarTileBottom_5a1 = 1000000.0f; // 0x943378
void SetSpriteVertices(const CRect& rect, const CRGBA& bl, const CRGBA& br,
                       const CRGBA& tl, const CRGBA& tr); // 0x756b70
extern CZone gNavigationZoneArray[380]; // 0xc309a0
bool IsZoneInfoListed(CZoneInfo* info); // 0x446e80
float gRadarTerritoryBounds_5a3[4]; // 0xc384c4
unsigned gRadarTerritoryBoundsInit_5a3; // 0xc384d4
short gRadarLegendSprites_5a3[175]; // 0xc36498
unsigned short gRadarLegendCount_5a3; // 0xc36838
bool GetCurrentZoneLockedOrUnlocked(float x, float y); // 0x585a70
extern const char gDbgScriptAreas;                                                     // 0x8a3648
void ShowRadarMarker(CVector position, unsigned color, float scale); // 0x5a16b0
void DrawQuad_758150(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4,
                     const CRGBA& c); // 0x758150
char gMapPlayerBlink_94337c = 1; // 0x94337c the player marker shown (blinks: 500 ms on, 200 ms off)
unsigned gMapPlayerBlinkTime_c384c0; // 0xc384c0
extern CRGBAOutOfLine gBlipLegendColours[6]; // 0xc36840: legend colours of the blip markers (by -legend id)
extern CText gText;                              // 0x949960
void PrintString(float x, float y, const char* text); // 0x738180
unsigned char gRadarLegendPhase; // 0xc384b8
unsigned gRadarLegendPhaseTime; // 0xc384bc
float gRadarRunways_5a5[4][4] = {1750.0f, -2494.0f, 180.0f, 1000.0f, -1373.0f, 120.0f, 315.0f, 1500.0f, 1478.0f, 1461.0f, 90.0f, 1200.0f, 175.0f, 2502.0f, 180.0f, 1000.0f}; // 0x943118 x, y, heading (degrees), approach length
char gRunwayApproachHidden_5a4; // 0xc384d8
unsigned gRunwayApproachLast_5a4; // 0xc384dc
short gRunwayApproachMark_5a4; // 0xc384e0 (function static)
short gRunwayApproachDist_5a4; // 0xc384e4 (function static)
unsigned gRunwayApproachInit_5a4; // 0xc384e8 the two statics' guard bits
int GetActualScriptThingIndex(int handle, unsigned char type);                                           // 0x488d00
void DrawRadarCircle_757890(float* centre, float radius, const CRGBA& color, int segments); // 0x757890
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; the header is Android's handlingMgr.h: static const GAME_ACCELERATION_CONST).
float gGameAccelerationConst_Radar1 = 0.0004f; // 0x94310c
// 0x89b2b0 target: ??__EgGameAccelerationConstX10_Radar1@@YAXXZ
float gGameAccelerationConstX10_Radar1 = gGameAccelerationConst_Radar1 * 10.0; // 0xc3647c
float gGameAccelerationConst_Radar2 = 0.0004f; // 0x943364
// 0x89b2d0 target: ??__EgGameAccelerationConstX10_Radar2@@YAXXZ
float gGameAccelerationConstX10_Radar2 = gGameAccelerationConst_Radar2 * 10.0; // 0xc3683c
float gGameAccelerationConst_Radar3 = 0.0004f; // 0x94338c
// 0x89b430 target: ??__EgGameAccelerationConstX10_Radar3@@YAXXZ
float gGameAccelerationConstX10_Radar3 = gGameAccelerationConst_Radar3 * 10.0; // 0xc3c770
float gGameAccelerationConst_Radar4 = 0.0004f; // 0x9433a0
// 0x89b450 target: ??__EgGameAccelerationConstX10_Radar4@@YAXXZ
float gGameAccelerationConstX10_Radar4 = gGameAccelerationConst_Radar4 * 10.0; // 0xc3c774
float gGameAccelerationConst_Radar5 = 0.0004f; // 0x9433b4
// 0x89b470 target: ??__EgGameAccelerationConstX10_Radar5@@YAXXZ
float gGameAccelerationConstX10_Radar5 = gGameAccelerationConst_Radar5 * 10.0; // 0xc3c778
float gGameAccelerationConst_Radar6 = 0.0004f; // 0x9433c8
// 0x89b490 target: ??__EgGameAccelerationConstX10_Radar6@@YAXXZ
float gGameAccelerationConstX10_Radar6 = gGameAccelerationConst_Radar6 * 10.0; // 0xc3c77c
// 0x89b2f0 target: ??__EgBlipLegendColours@@YAXXZ
// 0x89d890 target: ??__FgBlipLegendColours@@YAXXZ
CRGBAOutOfLine gBlipLegendColours[6]; // 0xc36840
// 0x89b320 target: ??__EgRadarSprites@@YAXXZ
// 0x89d8b0 target: ??__FgRadarSprites@@YAXXZ
CSprite2d gRadarSprites[64]; // 0xc383b8
extern float gRadarTransformCos;  // 0xc36488
extern float gRadarTransformSin;  // 0xc3648c
extern float gRadarRange;  // 0xc36494
extern float gRadarCentreX;  // 0xc383b0
extern float gRadarCentreY;  // 0xc383b4

// the radar blip sprites from the "hud" dictionary
// 0x59f8b0
void LoadRadarTextures() {
    PushCurrentTxd();
    SetCurrentTxd(FindTxdSlot("hud"));
    for (int i = 0; i < 64; i++)
        gRadarSprites[i].SetTexture(gRadarBlipNames_943158[i].name);
    PopCurrentTxd();
}

// a blip handle (generation << 16 | index) to its index, -1 when stale or free
// 0x59f940
int GetActualBlipArrayIndex(int handle) {
    if (handle == -1)
        return -1;
    int i = handle & 0xffff;
    if ((short)((unsigned)handle >> 16) != (short)gRadarTraces[i].m_nCounter || !(gRadarTraces[i].m_flags & 2))
        return -1;
    return i;
}

// a coordinate blip in the first free slot; its handle, -1 when all are used
// 0x5a07b0
void Func_5a07b0(CVector2D* p0, CVector2D* p1, int a2, int a3) {
    p0->x = p1->x - (a2 * 500 - 3000.0);
    p0->y = -(p1->y - ((12 - a3) * 500 - 3000.0));
    p0->x = p0->x * 0.0020000000949949026;
    p0->y = 0.0020000000949949026 * p0->y;
}

// 0x5a09f0
int SetCoordBlip(unsigned char type, CVector pos, int unused, int display, const char* name) { // name: the callers push the script name (or a code), never read
    unsigned i = 0;
    if (gRadarTraces[0].m_flags & 2) {
        do {
            if (i * 0x28 >= 7000)
                return -1;
            i++;
        } while (gRadarTraces[i].m_flags & 2);
        if (i >= 175)
            return -1;
    }
    tRadarTrace& b = gRadarTraces[i];
    b.m_fSphereRadius = 1.0f;
    b.m_flags = b.m_flags & 0xf3 | 3;
    b.m_vPosition = pos;
    b.m_flags &= 0xf;
    b.m_nBlipSize = 1;
    b.m_type = (type & 0xf) * 4 | b.m_type & 0xc0 | display & 3;
    unsigned short gen = b.m_nCounter;
    b.m_nEntityHandle = 0;
    b.m_nBlipSprite = 0;
    b.m_entryExit = 0;
    b.m_nColour = 8;
    if (gen < 0xfffe)
        gen++;
    else
        gen = 1;
    b.m_nCounter = gen;
    return gen << 16 | i;
}

// the same, marked short range (sic: with a stale handle it marks index -1)
// 0x5a0af0
int SetShortRangeCoordBlip(unsigned char type, CVector pos, int unused, int display, intptr_t a5) {
    int h = SetCoordBlip(type, pos, unused, display, (const char*)a5);
    if (h == -1)
        return -1;
    gRadarTraces[GetActualBlipArrayIndex(h)].m_flags |= 4;
    return h;
}

// an entity blip (type, entity handle) in the first free slot, colour 7 for types 1 / 2 else 1;
// its handle, -1 when all are used
// 0x5a0b70
int SetEntityBlip(int type, int entity, int unused, int display, const char* unusedName) {
    unsigned i = 0;
    if (gRadarTraces[0].m_flags & 2) {
        do {
            if (i * 0x28 >= 7000)
                return -1;
            i++;
        } while (gRadarTraces[i].m_flags & 2);
        if (i >= 175)
            return -1;
    }
    tRadarTrace& b = gRadarTraces[i];
    b.m_type ^= (b.m_type ^ (char)(type << 2)) & 0x3c;
    char t = b.m_type;
    b.m_nColour = type == 2 || type == 1 ? 7 : 1;
    b.m_fSphereRadius = 1.0f;
    b.m_flags = b.m_flags & 0xf3 | 3;
    b.m_nEntityHandle = entity;
    b.m_flags &= 0xf;
    b.m_nBlipSize = 1;
    b.m_nBlipSprite = 0;
    b.m_type = (t ^ (char)display) & 3 ^ t;
    b.m_entryExit = 0;
    unsigned short gen = b.m_nCounter;
    if (gen < 0xfffe)
        gen++;
    else
        gen = 1;
    b.m_nCounter = gen;
    return gen << 16 | i;
}

// blip scale (+0x1c; 1 while 0xc33991 is set)
// 0x5a0ea0
void ChangeBlipScale(int handle, int scale) {
    int i = GetActualBlipArrayIndex(handle);
    if (gMenu.m_bDrawingMap)
        scale = 1;
    if (i != -1)
        gRadarTraces[i].m_nBlipSize = (short)scale;
}

// 0x5a0f00
void ChangeBlipDisplay(int handle, int display) {
    int i = GetActualBlipArrayIndex(handle);
    if (i != -1)
        gRadarTraces[i].m_type ^= (gRadarTraces[i].m_type ^ display) & 3;
}

// 0x5a0f50
void SetBlipSprite(int handle, int v) {
    int i = GetActualBlipArrayIndex(handle);
    if (i != -1)
        gRadarTraces[i].m_nBlipSprite = v;
}

// blip flag +0x25 bit 3
// 0x5a10a0
void Func_5a10a0(int handle, char on) {
    int i = GetActualBlipArrayIndex(handle);
    if (i != -1)
        gRadarTraces[i].m_flags ^= (gRadarTraces[i].m_flags ^ on << 3) & 8;
}

// draft: a two-rect square marker (black outline, then the coloured fill) around (x, y) at radius z
// 0x5a1130
void Func_5a1130(float x, float y, int z, int r, int g, int b, int a) {
    if (gMenu.m_bDrawingMap) {
        x = (float)(gScreenW / 640.0) * x;
        y = (float)(gScreenH / 448.0) * y;
        Func_5a04b0(&x, &y);
    }
    RadarRenderState(1, 0);
    float fz = (float)z;
    if (z < 0)
        fz += 4294967300.0f;
    // rects are {left, bottom, right, top}
    float outline[4] = {x - fz - 1.0f, fz + y + 1.0f, fz + x + 1.0f, y - fz - 1.0f};
    float fill[4] = {x - fz, fz + y, fz + x, y - fz};
    DrawRect(*(const CRect*)outline, CRGBA(0, 0, 0, a));
    DrawRect(*(const CRect*)fill, CRGBA(r, g, b, a));
}

// a blip colour (0..8) as a HUD colour, the bright / friendly variant when set; other colours as given
// 0x5a19e0
unsigned GetRadarTraceColour_5a19e0(int colour, char bright, char friendly) {
    switch (colour) {
        // The original has a call site for each bright / dim pair.
        case 0:
        case 5:
            if (bright)
                return gHudColours.GetIntColour(0);
            return gHudColours.GetIntColour(9);
        case 1:
            if (bright)
                return gHudColours.GetIntColour(1);
            return gHudColours.GetIntColour(10);
        case 2:
        case 6:
            if (bright)
                return gHudColours.GetIntColour(3);
            return gHudColours.GetIntColour(13);
        case 3:
            if (bright)
                return gHudColours.GetIntColour(4);
            return gHudColours.GetIntColour(8);
        case 4:
            if (bright)
                return gHudColours.GetIntColour(11);
            return gHudColours.GetIntColour(6);
        case 7:
            if (friendly)
                return gHudColours.GetIntColour(13);
            return gHudColours.GetIntColour(0);
        case 8: return gHudColours.GetIntColour(11);
    }
    return colour; // the original returns eax, still the colour
}

static inline bool ClipRadarTileCoords(int& x, int& y) {
    bool offMap = false;
    if (x < 0) {
        x = 0;
        offMap = true;
    } else if (x > 11) {
        x = 11;
        offMap = true;
    }
    if (y < 0) {
        y = 0;
        offMap = true;
    } else if (y > 11) {
        y = 11;
        offMap = true;
    }
    return offMap;
}
// 0x5a1e20
void RequestRadarSection(int x, int y) {
    if (!ClipRadarTileCoords(x, y)) {
        int n = x + y * 12;
        if (gRadarTxds[n] != -1)
            RequestModel(gRadarTxds[n] + 20000, 10);
    }
}

// 0x5a1e70
void RemoveRadarSection(int x, int y) {
    if (x >= 0 && x < 12 && y >= 0 && y < 12) {
        int n = x + y * 12;
        if (gRadarTxds[n] != -1)
            StreamingRemoveModel(gRadarTxds[n] + 20000);
    }
}

// radar textures: the 3x3 sections around (x, y) requested, the others removed
// 0x5a1f10
void StreamRadarSections_5a1f10(int x, int y) {
    for (int i = 0; i < 12; i++)
        for (int j = 0; j < 12; j++) {
            int id = gRadarTxds[i + j * 12];
            if (i < x - 1 || x + 1 < i || j < y - 1 || y + 1 < j) {
                if (id != -1)
                    StreamingRemoveModel(id + 20000);
            } else if (id != -1)
                RequestModel(id + 20000, 10);
        }
}
// 0x5a1ff0
bool Func_5a1ff0(CVector2D* p0) {
    if (!(p0->x < -1.0f)) {
        if (!(p0->x > 1.0f)) {
            if (!(p0->y < -1.0f)) {
                if (!(p0->y > 1.0f)) {
                    return true;
                }
                return false;
            } else {
                return false;
            }
        }
    }
    return false;
}

// 0x5a2b80
void RadarStreamAround(float* pos) {
    float x = (float)((pos[0] + 3000.0) / 500.0);
    float y = ceil((float)(11.0 - (3000.0 + pos[1]) / 500.0));
    int iy = (int)y;
    if (!gIplLoadingDisabled)
        StreamRadarSections_5a1f10((int)floor(x), iy);
}

// map page: centres the map on the player
// 0x5a2e50
void Func_5a2e50() {
    if (!FindPlayerPed(-1))
        return;
    gMenu.m_bDrawingMap = 1;
    Func_5a2c80();
    float pos[3];
    Func_5610d0(pos, 0);
    if (gHideAllFrontEndMapBlips || gPlayerIsOffTheMap)
        pos[0] = pos[1] = 0.0f;
    float w[2] = {pos[0], pos[1]};
    float r[2];
    WorldToRadar(r, w);
    LimitRadarPoint(r);
    gMenu.m_vMousePosX = pos[0];
    gMenu.m_bDrawingMap = 0;
    gMenu.m_vMousePosY = pos[1];
    gMenu.m_vMapOriginX = (float)(320.0 - gMenu.m_fMapZoom * r[0]);
    gMenu.m_vMapOriginY = (float)(gMenu.m_fMapZoom * r[1] + 224.0);
}

static CVector* EntPos_5a2(CEntity* e) {
    return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
}
// the 3d markers of the in-use blips shown in the world (display 1 / 3): above vehicles (by their col
// height), peds (their vehicle when in one), objects and pickups; coordinate blips (type 5, unless 0x469de0)
// as red marker sets, outside or (+0x20) inside interiors
// 0x5a2f10
void DrawBlipMarkers() {
    for (unsigned i = 0; i < 175; i++) {
        tRadarTrace* b = &gRadarTraces[i];
        unsigned char fl = b->m_flags;
        if (!(fl & 2))
            continue;
        unsigned c = GetRadarTraceColour_5a19e0(b->m_nColour, fl & 1, fl >> 3 & 1);
        unsigned char d = b->m_type;
        bool shown = (d & 3) == 3 || (d & 3) == 1;
        int id = b->m_nCounter << 16 | i;
        CVector pos;
        float size;
        switch (d >> 2 & 0xf) {
            case 1: {
                CEntity* v = ((CEntity*)gVehiclePool->GetAtRef(b->m_nEntityHandle));
                if (!shown)
                    continue;
                float h = v->GetColModel()->m_vecMax.z;
                CVector* p = EntPos_5a2(v);
                pos.x = p->x;
                pos.y = p->y;
                pos.z = (float)(h * (v->m_modelIndex == 0x229 ? 0.6000000238418579 : 1.2000000476837158) + 2.0 + p->z);
                size = 2.0f;
                break;
            }
            case 2: {
                CPed* p = gPedPool->GetAtRef(b->m_nEntityHandle);
                if (p && (p->m_nPedFlags & 0x100))
                    p = (CPed*)p->m_pVehicle;
                if (!shown)
                    continue;
                CVector* q = EntPos_5a2((CEntity*)p);
                pos.x = q->x;
                pos.y = q->y;
                pos.z = (float)(q->z + 2.700000047683716);
                size = 1.2f;
                break;
            }
            case 3:
            case 7: {
                if (!shown)
                    continue;
                pos.x = pos.y = pos.z = 0.0f;
                float h;
                if ((d & 0x3c) == 0xc) {
                    CCutsceneObject* o = gObjectPool->GetAtRef(b->m_nEntityHandle);
                    h = gModelInfos[o->m_modelIndex]->m_pColModel->m_vecMax.z;
                    pos = *EntPos_5a2((CEntity*)o);
                } else {
                    h = 2.0f;
                    int k = CPickups::GetActualPickupIndex(b->m_nEntityHandle);
                    if (k >= 0) {
                        pos = gPickups[k].GetPosn();
                    }
                }
                if (!gCurrArea && !FindPlayerPed(-1)->m_areaCode)
                    h = (float)(h + 1.0 + 0.800000011920929);
                else
                    h = (float)(0.800000011920929 + h + 0.800000011920929);
                pos.z = h + pos.z;
                size = 0.8f;
                break;
            }
            case 5: {
                if (CTheScripts::IsPlayerOnAMission() || !shown || !FindPlayerPed(-1))
                    continue;
                bool inside = FindPlayerPed(-1)->m_areaCode != 0;
                if (b->m_entryExit ? inside : !inside)
                    PlaceMarkerSet(id, 1, &b->m_vPosition, 2.0f, 0xff, 0, 0, 0xe4, 0x800, 0.2f, 0);
                continue;
            }
            default:
                continue;
        }
        PlaceMarkerCone(id, &pos, size, (unsigned char)(c >> 24), (unsigned char)(c >> 16), (unsigned char)(c >> 8),
                        0xff, 0x400, 0.2f, 5, 1);
    }
}

// the radar range (planes by height: 340..350 over 60..180 m; other vehicles by speed: 180..350; on foot
// or with player flag 0x560780: 180, or 180 - 0xabbe23) and centre (the player, or in two-player mode a player or their midpoint),
// then (outside, not in an interior, frame mode not 1) 0x5a3cd0
// 0x5a3fb0
void DrawRadarMap() {
    Func_5a0810();
    float r;
    if (!FindPlayerVehicle(-1, false) || gPlayerInfos[gPlayerIndex].IsPlayerInRemoteMode()) {
        r = gRadarZoomValue ? (float)(180 - gRadarZoomValue) : 180.0f;
    } else if (FindPlayerVehicle(-1, false) && FindPlayerVehicle(-1, false)->m_nVehicleSubType == 4 &&
               FindPlayerVehicle(-1, false)->m_modelIndex != 0x21b) {
        CVehicle* v = FindPlayerVehicle(-1, false);
        CVector* p = v->m_matrix ? &v->m_matrix->pos : v->m_placement.GetPos();
        float z = (float)(p->z / 200.0);
        if (z < 0.3f)
            r = 340.0f;
        else if (z < 0.8999999761581421)
            r = (float)((z - 0.30000001192092896) * 10.0 / 0.5999999642372131 + 340.0);
        else
            r = 350.0f;
    } else {
        CVector* s = FindPlayerSpeed(-1);
        float m = s->x * s->x + s->y * s->y + s->z * s->z;
        m = sqrt(m);
        if (m < 0.3f)
            r = 180.0f;
        else if (m < 0.8999999761581421)
            r = (float)((m - 0.30000001192092896) * 170.0 / 0.5999999642372131 + 180.0);
        else
            r = 350.0f;
    }
    gRadarRange = r;
    CVector t;
    if (!CGameLogic::IsCoopGameGoingOn()) {
        Func_5610d0(&t.x, 0);
        gRadarCentreX = t.x;
        gRadarCentreY = t.y;
    } else if (g2PlayerPedInFocus == 0) {
        CVector* q = (CVector*)Func_5610d0(&t.x, 0);
        gRadarCentreX = q->x;
        gRadarCentreY = q->y;
    } else if (g2PlayerPedInFocus == 1) {
        CVector* q = (CVector*)Func_5610d0(&t.x, 1);
        gRadarCentreX = q->x;
        gRadarCentreY = q->y;
    } else {
        CVector u;
        CVector* a = (CVector*)Func_5610d0(&t.x, 1);
        CVector* b = (CVector*)Func_5610d0(&u.x, 0);
        float sx = a->x + b->x, sy = a->y + b->y;
        gRadarCentreX = (float)(sx * 0.5);
        gRadarCentreY = (float)(0.5 * sy);
    }
    if (!gCurrArea && !FindPlayerPed(-1)->m_areaCode && gMenu.field_24 != 1)
        Func_5a3cd0();
}

// blips of a type and entity handle reset (scale 1, defaults, display and type cleared)
// 0x5a52d0
void ClearBlip(unsigned type, int entity) {
    for (int i = 0; i < 175; i++) {
        tRadarTrace* b = &gRadarTraces[i];
        if ((((unsigned char)b->m_type >> 2 & 0xf) == type) && b->m_nEntityHandle == entity) {
            b->m_fSphereRadius = 1.0f;
            b->m_nBlipSize = 1;
            b->m_entryExit = 0;
            b->m_nBlipSprite = 0;
            b->m_flags = 1;
            b->m_type &= 0xc0;
        }
    }
}

// a blip removed: reset to defaults, its flags to 1 (no longer in use)
// 0x5a5520
void ClearBlipByHandle(int handle) {
    int i = GetActualBlipArrayIndex(handle);
    if (i == -1 || i < 0 || i >= 175)
        return;
    gRadarTraces[i].m_fSphereRadius = 1.0f;
    gRadarTraces[i].m_type &= 0xc0;
    gRadarTraces[i].m_nBlipSize = 1;
    gRadarTraces[i].m_entryExit = 0;
    gRadarTraces[i].m_nBlipSprite = 0;
    gRadarTraces[i].m_flags = 1;
}

// ClearActualBlip in the Android radar code. The bounds check survives inlining here.
static void ClearActualBlip(int i) {
    if (i < 0 || i >= 175)
        return;
    gRadarTraces[i].m_fSphereRadius = 1.0f;
    gRadarTraces[i].m_nBlipSize = 1;
    gRadarTraces[i].m_entryExit = 0;
    gRadarTraces[i].m_type &= 0xc0;
    gRadarTraces[i].m_nBlipSprite = 0;
    gRadarTraces[i].m_flags = 1;
}

// radar init: blips cleared, the radar tile dictionaries ("radarNN")
// 0x5a5800
void InitRadar() {
    gAirstripBlip = 0;
    gAirstripLocation = 0;
    for (int i = 0; i < 0xaf; i++) {
        ClearActualBlip(i);
        gRadarTraces[i].m_nCounter = 1;
    }
    gRadarRange = 350.0f;
    char name[16];
    for (int i = 0; i < 0x90; i++) {
        sprintf(name, "radar%02d", i);
        gRadarTxds[i] = FindTxdSlot(name);
    }
}

static void RadarRenderState(int state, uintptr_t value) {
    RwRenderStateSet(state, value);
}

// 0x5a0420
float LimitRadarPoint(float* v) {
    // The original has a sqrt call on each side of the map test (no clamp on the map page).
    if (gMenu.m_bDrawingMap)
        return sqrtf(v[0] * v[0] + v[1] * v[1]);
    float length = sqrtf(v[0] * v[0] + v[1] * v[1]);
    if (length > 1.0) {
        float inverse = (float)(1.0 / length);
        v[0] *= inverse;
        v[1] *= inverse;
    }
    return length;
}

// 0x5a0620
void RadarToScreen(float* screen, float* radar) {
    if (gMenu.m_bDrawingMap) {
        screen[0] = radar[0] * gMenu.m_fMapZoom + gMenu.m_vMapOriginX;
        screen[1] = gMenu.m_vMapOriginY - radar[1] * gMenu.m_fMapZoom;
        return;
    }
    double sx = gScreenW / 640.0;
    double sy = gScreenH / 448.0;
    double width = sx * 94.0;
    double height = sy * 76.0;
    screen[0] = (float)(radar[0] * width * 0.5 + sx * 50.0 + width * 0.5);
    screen[1] = (float)(height * 0.5 + (gScreenH - sy * 104.0) - height * radar[1] * 0.5);
}

// 0x5a06c0
void WorldToRadar(float* radar, float* world) {
    float c = gRadarTransformCos;
    float s = gRadarTransformSin;
    float k = (float)(1.0 / gRadarRange);
    float dx = (world[0] - gRadarCentreX) * k;
    float dy = (world[1] - gRadarCentreY) * k;
    radar[0] = dy * gRadarTransformSin + dx * gRadarTransformCos;
    radar[1] = c * dy - s * dx;
}


// CPlaceable::GetPosition (0x404b30) and GetMatrix (0x410120) as the original inlines them
static inline CVector* PlaceablePos(CPlaceable* p) {
    return p->m_matrix ? &p->m_matrix->pos : (CVector*)&p->m_placement;
}
static inline CMatrixLink* PlaceableMatrix(CPlaceable* p) {
    if (!p->m_matrix) {
        p->AllocateMatrix();
        p->m_placement.UpdateMatrix(p->m_matrix);
    }
    return p->m_matrix;
}

// 0x5a0810
void Func_5a0810() {
    if (gMenu.m_bDrawingMap) {
        gRadarTransformSin = 0.0f;
        gRadarTransformCos = 1.0f;
        return;
    }
    int state = gCamera.GetLookDirection();
    float angle;
    if (state == 3) {
        CMatrix* matrix = gCamera.m_matrix;
        angle = matrix ? atan2f(-matrix->up.x, matrix->up.y) : gCamera.m_placement.heading;
        gRadarAngle = angle;
        // The original repeats the sin/cos pair in this branch (its own return path).
        gRadarTransformSin = sinf(angle);
        gRadarTransformCos = cosf(angle);
        return;
    } else {
        CCam& active = gCamera.m_cams[gCamera.m_nActiveCam];
        CEntity* target = active.m_pCamTargetEntity;
        CVector direction;
        if (active.GetMode() == 0x10) {
            direction = PlaceableMatrix(target)->up;
            direction.Normalise();
        } else {
            CVector* pos = PlaceablePos(target);
            direction.x = pos->x - active.m_vecSourceBeforeLookBehind.x; // +0x1a8
            direction.y = pos->y - active.m_vecSourceBeforeLookBehind.y;
            direction.z = pos->z - active.m_vecSourceBeforeLookBehind.z;
        }
        if (!gCamera.GetLookDirection()) {
            direction = PlaceableMatrix(target)->up;
            direction.Normalise();
        }
        angle = atan2f(-direction.x, direction.y);
    }
    gRadarTransformSin = sinf(angle);
    gRadarTransformCos = cosf(angle);
    gRadarAngle = angle;
}

// 0x5a1d60
void UpdateRadarTileBounds_5a1d60(int x, int y) {
    gRadarTileLeft_5a1 = (float)((x - 7) * 500);
    gRadarTileRight_5a1 = (float)((x - 4) * 500);
    gRadarTileBottom_5a1 = (float)((4 - y) * 500);
    gRadarTileTop_5a1 = (float)((7 - y) * 500);
}

// 0x5a2040
void RadarTileCorners_5a2040(int x, int y, RadarPoint* out) {
    int west = (x - 6) * 500;
    int south = (5 - y) * 500;
    out[0].x = (float)west;
    x = south;
    out[0].y = (float)x;
    out[2].x = out[1].x = (float)(west + 500);
    out[1].y = out[0].y;
    x += 500;
    out[3].y = out[2].y = (float)x;
    out[3].x = out[0].x;
}

// Clip the rotated tile against the radar's square, retaining winding for the triangle fan.
// 0x5a2330
int ClipRadarTile_5a2330(RadarPoint* out, const RadarPoint* tile) {
    RadarPoint buffers[2][8];
    memcpy(buffers[0], tile, sizeof(RadarPoint) * 4);
    int count = 4;
    for (int edge = 0; edge < 4 && count; ++edge) {
        RadarPoint* input = buffers[edge & 1];
        RadarPoint* clipped = buffers[1 - (edge & 1)];
        bool horizontal = edge < 2;
        float limit = edge & 1 ? 1.0f : -1.0f;
        RadarPoint previous = input[count - 1];
        float previousSide = limit * (horizontal ? previous.x : previous.y);
        int nextCount = 0;
        for (int i = 0; i < count; ++i) {
            RadarPoint current = input[i];
            float currentSide = limit * (horizontal ? current.x : current.y);
            if ((previousSide < 1.0f && currentSide > 1.0f) || (previousSide > 1.0f && currentSide < 1.0f)) {
                float fraction = (1.0f - previousSide) / (currentSide - previousSide);
                RadarPoint crossing = {previous.x + fraction * (current.x - previous.x),
                                       previous.y + fraction * (current.y - previous.y)};
                if (horizontal)
                    crossing.x = limit;
                else
                    crossing.y = limit;
                clipped[nextCount++] = crossing;
            }
            if (currentSide <= 1.0f)
                clipped[nextCount++] = current;
            previous = current;
            previousSide = currentSide;
        }
        count = nextCount;
    }
    for (int k = 0; k < count; k++) // inline copy, as the original (memcpy would call the CRT)
        out[k] = buffers[0][k];
    return count;
}

// draft: the radar square (rect {left, bottom, right, top}, world units) drawn as a clipped
// textured polygon; the rect is only tested against the tile bounds when clip is 0
// 0x5a2660
void Func_5a2660(float* rect, const CRGBA& color, char clip) { // the original takes the colour by reference (callers push the temporary's address)
    if (!clip && !(rect[0] <= gRadarTileRight_5a1 && gRadarTileLeft_5a1 <= rect[2] &&
                   rect[3] <= gRadarTileTop_5a1 && gRadarTileBottom_5a1 <= rect[1]))
        return;
    const float inv = 1.0f / gRadarRange;
    const float cx = gRadarCentreX, cy = gRadarCentreY;
    // corners (xmin, ymax), (xmax, ymax), (xmax, ymin), (xmin, ymin), rotated into radar space
    const float corner[4][2] = {{rect[0], rect[3]}, {rect[2], rect[3]}, {rect[2], rect[1]}, {rect[0], rect[1]}};
    RadarPoint tile[4];
    for (int k = 0; k < 4; k++) {
        float dx = (corner[k][0] - cx) * inv;
        float dy = (corner[k][1] - cy) * inv;
        tile[k].x = gRadarTransformSin * dy + gRadarTransformCos * dx;
        tile[k].y = gRadarTransformCos * dy - gRadarTransformSin * dx;
    }
    RadarPoint clipped[8];
    int n = ClipRadarTile_5a2330(clipped, tile);
    if (n == 0)
        return;
    float world[8][2], scr[8][2], uv[8][2];
    for (int k = 0; k < n; k++) {
        world[k][0] = (gRadarTransformCos * clipped[k].x - gRadarTransformSin * clipped[k].y) * gRadarRange + cx;
        world[k][1] = gRadarRange * (gRadarTransformCos * clipped[k].y + clipped[k].x * gRadarTransformSin) + cy;
        RadarToScreen(scr[k], &clipped[k].x);
        uv[k][0] = world[k][0];
        uv[k][1] = world[k][1];
        if (gMenu.m_bDrawingMap) {
            scr[k][0] *= (float)(gScreenW / 640.0);
            uv[k][0] *= (float)(gScreenW / 640.0);
            scr[k][1] *= (float)(gScreenH / 448.0);
            uv[k][1] *= (float)(gScreenH / 448.0);
        }
    }
    RadarRenderState(0xc, 1);
    RadarRenderState(1, 0);
    SetTexturedSpriteVertices_757010(n, (float*)scr, (float*)uv, color);
    if (n > 2)
        Im2DRenderPrimitive(5, gSpriteVerts, n);
}

// 0x5a29a0
void DrawRadarMask_5a29a0() {
    RadarPoint corners[4] = {{-1, 1}, {1, 1}, {1, -1}, {-1, -1}};
    RadarPoint screen[8];
    RadarRenderState(1, 0);
    RadarRenderState(10, 5);
    RadarRenderState(11, 6);
    RadarRenderState(14, 0);
    RadarRenderState(9, 2);
    RadarRenderState(7, 1);
    RadarRenderState(6, 0);
    RadarRenderState(8, 1);
    RadarRenderState(12, 1);
    RadarRenderState(29, 8);
    for (int i = 0; i < 4; ++i)
        RadarToScreen(&screen[i].x, &corners[i].x);
    SetSpriteMaskVertices_757430(4, &screen[0].x, gRwEngineInstance->dOpenDevice.zBufferFar);
    Im2DRenderPrimitive(5, gSpriteVerts, 4);
    for (int i = 0; i < 4; ++i) {
        RadarToScreen(&screen[0].x, &corners[i].x);
        for (int j = 0; j < 7; ++j) {
            float angle = (float)(j * (double)HALF_PI / 6.0);
            RadarPoint point = {cosf(angle) * corners[i].x, sinf(angle) * corners[i].y};
            RadarToScreen(&screen[j + 1].x, &point.x);
        }
        SetSpriteMaskVertices_757430(8, &screen[0].x, gSpriteNearZ);
        Im2DRenderPrimitive(5, gSpriteVerts, 8);
    }
    RadarRenderState(29, 5);
}

// 0x5a3950
void DrawRadarMapTile(int x, int y, CRect rect) {
    if (x < 0 || x >= 12 || y < 0 || y >= 12)
        return;
    const int slot = gRadarTxds[x + 12 * y];
    if (slot == -1)
        return;
    CTxdDef* txd = gTxdPool->GetAt(slot);
    if (!txd || !txd->txd)
        return;
    void** texture = (void**)GetFirstTexture(txd->txd);
    if (!texture)
        return;
    RadarRenderState(1, (uintptr_t)*texture);
    const CRGBA white(255, 255, 255, 255);
    SetSpriteVertices(rect, white, white, white, white);
    Im2DRenderPrimitive(5, gSpriteVerts, 4);
}

// 0x5a3570
void DrawRadarTile_5a3570(int x, int y) {
    RadarPoint world[4];
    RadarTileCorners_5a2040(x, y, world);
    bool ocean = x < 0 || x >= 12 || y < 0 || y >= 12;
    void** texture = 0;
    if (!ocean && !gPlayerIsOffTheMap) {
        int slot = gRadarTxds[x + 12 * y];
        if (slot == -1)
            return;
        CTxdDef* txd = gTxdPool->GetAt(slot);
        if (!txd || !txd->txd)
            return;
        texture = (void**)GetFirstTexture(txd->txd);
        if (!texture)
            return;
    }
    RadarPoint tile[4];
    for (int i = 0; i < 4; ++i)
        WorldToRadar(&tile[i].x, &world[i].x);
    RadarPoint clipped[8];
    int count = ClipRadarTile_5a2330(clipped, tile);
    if (!count)
        return;
    RadarPoint screen[8], uv[8];
    float west = (float)(x * 500 - 3000);
    float north = (float)((12 - y) * 500 - 3000);
    for (int i = 0; i < count; ++i) {
        float wx = (gRadarTransformCos * clipped[i].x - gRadarTransformSin * clipped[i].y) * gRadarRange + gRadarCentreX;
        float wy = (gRadarTransformCos * clipped[i].y + gRadarTransformSin * clipped[i].x) * gRadarRange + gRadarCentreY;
        uv[i].x = (float)((wx - west) * (double)0.002f);
        uv[i].y = (float)((north - wy) * (double)0.002f);
        RadarToScreen(&screen[i].x, &clipped[i].x);
    }
    RadarRenderState(1, texture ? (uintptr_t)*texture : 0);
    unsigned char shade = gPlayerIsOffTheMap ? 204 : 255;
    CRGBA color = ocean ? CRGBA(111, 137, 170, 255) : CRGBA(shade, shade, shade, 255);
    SetTexturedSpriteVertices_757010(count, &screen[0].x, &uv[0].x, color);
    if (count > 2)
        Im2DRenderPrimitive(5, gSpriteVerts, count);
}

static __forceinline unsigned char TerritoryPulse(unsigned time, unsigned char alpha) {
    return (unsigned char)(int)((sinf((float)(time & 0x3ff) * 0.006135923322290182) * 0.5 + 0.5) * alpha);
}

// 0x5a3a80
void DrawRadarTerritories(int arg) {
    if (!(gRadarTerritoryBoundsInit_5a3 & 1)) {
        gRadarTerritoryBoundsInit_5a3 |= 1;
        gRadarTerritoryBounds_5a3[0] = 1000000.0f;
        gRadarTerritoryBounds_5a3[3] = 1000000.0f;
        gRadarTerritoryBounds_5a3[1] = -1000000.0f;
        gRadarTerritoryBounds_5a3[2] = -1000000.0f;
    }
    if (gGangWarsActive && gMenu.m_ShowGangAreaBlips) {
        for (int i = 0; i < gTotalNumberOfNavigationZones; i++) {
            const CZone& zone = gNavigationZoneArray[i];
            unsigned short index = zone.m_ZoneInfoIndex;
            if (!index)
                continue;
            CZoneInfo& info = gZoneInfos[index];
            if (!(info.m_popFlags & 0x60) || !IsZoneInfoListed(&info))
                continue;
            gRadarTerritoryBounds_5a3[0] = (float)zone.x1;
            gRadarTerritoryBounds_5a3[2] = (float)zone.x2;
            gRadarTerritoryBounds_5a3[1] = (float)zone.y2;
            gRadarTerritoryBounds_5a3[3] = (float)zone.y1;
            switch ((info.m_popFlags >> 5) & 3) {
            case 1:
                Func_5a2660(gRadarTerritoryBounds_5a3, CRGBA(info.ZoneColor[0], info.ZoneColor[1], info.ZoneColor[2], info.ZoneColor[3]), arg);
                break;
            case 2: { // the zone's alpha pulses with a sine of the (1024-tick) clock
                unsigned char alpha = !gMenu.m_bDrawingMap ? TerritoryPulse(gTimeMs, info.ZoneColor[3])
                                                           : TerritoryPulse(gTime2, info.ZoneColor[3]);
                Func_5a2660(gRadarTerritoryBounds_5a3, CRGBA(info.ZoneColor[0], info.ZoneColor[1], info.ZoneColor[2], alpha), arg);
                break;
            }
            }
        }
    }
}

// 0x5a3cd0
void Func_5a3cd0() {
    DrawRadarMask_5a29a0();
    int x = (int)floor((gRadarCentreX + 3000.0f) / 500.0f);
    int y = (int)ceil(11.0f - (gRadarCentreY + 3000.0f) / 500.0f);
    UpdateRadarTileBounds_5a1d60(x, y);
    StreamRadarSections_5a1f10(x, y);
    RadarRenderState(14, 0);
    RadarRenderState(10, 5);
    RadarRenderState(11, 6);
    RadarRenderState(9, 2);
    RadarRenderState(7, 1);
    RadarRenderState(6, 1);
    RadarRenderState(8, 0);
    RadarRenderState(12, 0);
    RadarRenderState(2, 3);
    RadarRenderState(5, 0);
    // The original unrolls the 3x3 loop: nine calls, dy outer, dx inner.
    DrawRadarTile_5a3570(x - 1, y - 1);
    DrawRadarTile_5a3570(x, y - 1);
    DrawRadarTile_5a3570(x + 1, y - 1);
    DrawRadarTile_5a3570(x - 1, y);
    DrawRadarTile_5a3570(x, y);
    DrawRadarTile_5a3570(x + 1, y);
    DrawRadarTile_5a3570(x - 1, y + 1);
    DrawRadarTile_5a3570(x, y + 1);
    DrawRadarTile_5a3570(x + 1, y + 1);
    DrawRadarTerritories(0);
    if (FindPlayerVehicle(-1, false) && FindPlayerVehicle(-1, false)->m_nVehicleSubType == 4 &&
        FindPlayerVehicle(-1, false)->m_modelIndex != 0x21b) {
        // a green band across the radar at the aircraft's pitch (the radar rotation is zeroed meanwhile)
        CVector position;
        Func_5610d0(&position.x, 0);
        float savedSin = gRadarTransformSin;
        float savedCos = gRadarTransformCos;
        gRadarTransformSin = sinf(PI);
        gRadarTransformCos = cosf(PI);
        float pitch = atan2f(-FindPlayerVehicle(-1, false)->m_matrix->up.z, FindPlayerVehicle(-1, false)->m_matrix->at.z);
        float band[4];
        band[0] = (float)(position.x - 1000.0);
        band[1] = (float)(position.y + 2000.0);
        band[2] = (float)(position.x + 1000.0);
        band[3] = (position.y - (float)(pitch * 180.0 / PI * 2));
        Func_5a2660(band, CRGBA(20, 175, 20, 200), 0);
        gRadarTransformSin = savedSin;
        gRadarTransformCos = savedCos;
    }
    RadarRenderState(6, 0);
}

// 0x5a1ac0
void Func_5a1ac0(CSprite2d* sprite, float x, float y, float angle, int w, int h, CRGBA color) {
    if (gMenu.m_bDrawingMap) {
        x = (float)(gScreenW / 640.0 * x);
        y = (float)(gScreenH / 448.0 * y);
        Func_5a04b0(&x, &y);
    }
    angle = (float)(angle - (double)QUARTER_PI);
    RadarPoint points[4];
    for (int i = 0; i < 4; ++i) {
        float theta = (float)(i * (double)HALF_PI + angle);
        points[i].x = x + (float)(unsigned)w * sinf(theta);
        points[i].y = y + (float)(unsigned)h * cosf(theta);
    }
    sprite->Func_7580c0(points[3].x, points[3].y, points[2].x, points[2].y, points[0].x, points[0].y, points[1].x, points[1].y, color);
}

static bool RadarSpriteAllowedInside(int sprite) {
    return (unsigned)sprite <= 4 || sprite == 0x19 || sprite == 0x24 || sprite == 0x29 || sprite == 0x2c || sprite == 0x34;
}

static int RadarSpriteLayer(int sprite) {
    switch (sprite) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            return 0;
        case 5:
        case 6:
        case 7:
        case 9:
        case 10:
        case 11:
        case 14:
        case 17:
        case 22:
        case 27:
        case 29:
        case 30:
        case 33:
        case 35:
        case 36:
        case 39:
        case 45:
        case 48:
        case 49:
        case 50:
        case 51:
        case 52:
        case 53:
        case 54:
        case 55:
        case 63:
            return 1;
        case 8:
        case 12:
        case 13:
        case 15:
        case 16:
        case 18:
        case 21:
        case 23:
        case 24:
        case 25:
        case 26:
        case 28:
        case 34:
        case 37:
        case 38:
        case 40:
        case 42:
        case 43:
        case 44:
        case 46:
        case 47:
        case 58:
        case 59:
        case 60:
        case 61:
        case 62:
            return 3;
    }
    return 2;
}

// 0x5a0d20
char Func_5a0d20(int sprite, char layer) {
    if (gCurrArea || FindPlayerPed(-1)->m_areaCode)
        return RadarSpriteAllowedInside(sprite);
    int spriteLayer = RadarSpriteLayer(sprite);
    return !spriteLayer || spriteLayer == layer || (layer < 0 && (spriteLayer == 1 ? gMenu.m_ShowLocationsBlips != 0 : spriteLayer == 3 ? gMenu.m_ShowContactsBlips != 0 : gMenu.m_ShowOtherBlips != 0));
}

// 0x5a32f0
void Func_5a32f0(int sprite, float x, float y, unsigned char alpha) {
    if (gMenu.m_bDrawingMap) {
        x = (float)(gScreenW / 640.0 * x);
        y = (float)(gScreenH / 448.0 * y);
        Func_5a04b0(&x, &y);
    }
    if (gCurrArea || FindPlayerPed(-1)->m_areaCode) {
        if (!RadarSpriteAllowedInside(sprite))
            return;
    } else {
        int layer = RadarSpriteLayer(sprite);
        if (layer && !(layer == 1 ? gMenu.m_ShowLocationsBlips != 0 : layer == 3 ? gMenu.m_ShowContactsBlips != 0 : gMenu.m_ShowOtherBlips != 0))
            return;
    }
    float w = (float)(unsigned)(int)(gScreenW / 640.0 * 8.0);
    float h = (float)(unsigned)(int)(gScreenH / 448.0 * 8.0);
    CRect rect;
    rect.left = x - w;
    rect.right = x + w;
    rect.top = y - h;
    rect.bottom = y + h;
    gRadarSprites[sprite].DrawTexturedRect(rect, CRGBA(255, 255, 255, alpha));
    if (!gMenu.m_bDrawingMap)
        return;
    short legendId = (signed char)sprite;
    for (int i = 0; i < 175; ++i)
        if (gRadarLegendSprites_5a3[i] == legendId)
            return;
    gRadarLegendSprites_5a3[gRadarLegendCount_5a3++] = legendId;
}

// 0x5a0cc0
bool RadarBlipZoneVisible_5a0cc0(int index) {
    if (gMenu.m_bDrawingMap && (gRadarTraces[index].m_flags & 4) && gZonesRevealed < 80 &&
        !GetCurrentZoneLockedOrUnlocked(gRadarTraces[index].m_vPosition.x, gRadarTraces[index].m_vPosition.y))
        return false;
    return true;
}

// map page: a screen point clamped to the map (half size 0xc3399c when zoomed (0xc339b0), else 140) around its
// centre (0xc339a0, 0xc339a4)
// 0x5a04b0
void Func_5a04b0(float* x, float* y) {
    short half = gMenu.field_78 ? (short)(int)gMenu.m_fMapZoom : 140;
    int k = half;
    double v = ((gMenu.m_vMapOriginX - k) * (gScreenW / 640.0));
    if (*x < v)
        *x = (float)v;
    v = ((gMenu.m_vMapOriginX + k) * (gScreenW / 640.0));
    if (*x > v)
        *x = (float)v;
    v = ((gMenu.m_vMapOriginY - k) * (gScreenH / 448.0));
    if (*y < v)
        *y = (float)v;
    v = ((gMenu.m_vMapOriginY + k) * (gScreenH / 448.0));
    if (*y > v)
        *y = (float)v;
}

// 0x5a0580
unsigned char RadarBlipAlpha_5a0580(float distance) {
    if (gMenu.m_bDrawingMap)
        return 255;
    float blipT = distance / 6.0 * 255.0;
    float alpha = (float)(unsigned)(255 - (int)blipT);
    if (alpha < 70.0)
        alpha = 70.0f;
    return (unsigned char)(int)alpha;
}

// a blip's height marker at (x, y) (map page: 640x448 coordinates): a black outline (size + 1..3) under
// the coloured shape (size .. size + 1): height 0 a triangle pointing down (the blip below the player),
// 1 pointing up (above), 2 a square (level)
// 0x5a1240
void DrawRadarHeightMarker_5a1240(float x, float y, int size, unsigned char r, unsigned char g,
                                  unsigned char b, unsigned char a, char height) {
    if (gMenu.m_bDrawingMap) {
        x = (float)(gScreenW / 640.0 * x);
        y = (float)(gScreenH / 448.0 * y);
        Func_5a04b0(&x, &y);
    }
    RadarRenderState(1, 0);
    switch ((unsigned char)height) {
        case 0: {
            float s3 = (float)(unsigned)(size + 3);
            float top = (float)(y - s3 * (gScreenH / 448.0));
            float bottom = (float)((float)(unsigned)(size + 2) * (gScreenH / 448.0) + y);
            double d = gScreenW / 640.0 * s3;
            DrawQuad_758150((float)(d + x), bottom, (float)(x - d), bottom, x, top, x, top, CRGBA(0, 0, 0, a));
            float s1 = (float)(unsigned)(size + 1);
            float h = (float)(s1 * (gScreenH / 448.0));
            top = y - h;
            bottom = y + h;
            d = gScreenW / 640.0 * s1;
            DrawQuad_758150((float)(d + x), bottom, (float)(x - d), bottom, x, top, x, top, CRGBA(r, g, b, a));
            break;
        }
        case 1: {
            float top = (float)(y - (float)(unsigned)(size + 2) * (gScreenH / 448.0));
            float s3 = (float)(unsigned)(size + 3);
            double d = s3 * (gScreenW / 640.0);
            float bottom = (float)(y + s3 * (gScreenH / 448.0));
            DrawQuad_758150(x, bottom, x, bottom, (float)(x + d), top, (float)(x - d), top, CRGBA(0, 0, 0, a));
            float s1 = (float)(unsigned)(size + 1);
            float h = (float)(s1 * (gScreenH / 448.0));
            top = y - h;
            d = gScreenW / 640.0 * s1;
            bottom = y + h;
            DrawQuad_758150(x, bottom, x, bottom, (float)(x + d), top, (float)(x - d), top, CRGBA(r, g, b, a));
            break;
        }
        case 2: {
            float s1 = (float)(unsigned)(size + 1);
            CRect rc;
            float w = (float)(s1 * (gScreenW / 640.0));
            float h = (float)(gScreenH / 448.0 * s1);
            rc.left = x - w;
            rc.top = y - h;
            rc.right = x + w;
            rc.bottom = h + y;
            DrawRect(rc, CRGBA(0, 0, 0, a));
            float s0 = (float)(unsigned)size;
            CRect inner;
            w = (float)(s0 * (gScreenW / 640.0));
            h = (float)(gScreenH / 448.0 * s0);
            inner.left = x - w;
            inner.top = y - h;
            inner.right = x + w;
            inner.bottom = h + y;
            DrawRect(inner, CRGBA(r, g, b, a));
            break;
        }
    }
}

// 0x59f980
void DrawRadarLegendEntry(int x, int y, int sprite) {
    // Steam looks up the legend text before drawing the icon. Only listed sprites have a label.
    const char* label; // sic: no default in Steam, an unlisted sprite leaves this uninitialized
    switch (sprite) {
    case 3: label = gText.Get("LG_01"); break;
    case 5: label = gText.Get("LG_02"); break;
    case 6: label = gText.Get("LG_03"); break;
    case 7: label = gText.Get("LG_04"); break;
    case 8: label = gText.Get("LG_05"); break;
    case 9: label = gText.Get("LG_06"); break;
    case 10: label = gText.Get("LG_07"); break;
    case 12: label = gText.Get("LG_09"); break;
    case 13: label = gText.Get("LG_10"); break;
    case 14: label = gText.Get("LG_11"); break;
    case 15: label = gText.Get("LG_12"); break;
    case 16: label = gText.Get("LG_13"); break;
    case 18: label = gText.Get("LG_15"); break;
    case 19: label = gText.Get("LG_16"); break;
    case 20: label = gText.Get("LG_17"); break;
    case 21: label = gText.Get("LG_18"); break;
    case 22: label = gText.Get("LG_19"); break;
    case 23: label = gText.Get("LG_20"); break;
    case 24: label = gText.Get("LG_21"); break;
    case 25: label = gText.Get("LG_22"); break;
    case 26: label = gText.Get("LG_23"); break;
    case 27: label = gText.Get("LG_24"); break;
    case 28: label = gText.Get("LG_25"); break;
    case 29: label = gText.Get("LG_26"); break;
    case 30: label = gText.Get("LG_27"); break;
    case 31: label = gText.Get("LG_28"); break;
    case 32: label = gText.Get("LG_29"); break;
    case 33: label = gText.Get("LG_30"); break;
    case 34: label = gText.Get("LG_31"); break;
    case 35: label = gText.Get("LG_32"); break;
    case 36: label = gText.Get("LG_33"); break;
    case 63: label = gText.Get("LG_34"); break;
    case 38: label = gText.Get("LG_35"); break;
    case 39: label = gText.Get("LG_36"); break;
    case 40: label = gText.Get("LG_37"); break;
    case 42: label = gText.Get("LG_39"); break;
    case 43: label = gText.Get("LG_40"); break;
    case 44: label = gText.Get("LG_41"); break;
    case 45: label = gText.Get("LG_42"); break;
    case 46: label = gText.Get("LG_43"); break;
    case 47: label = gText.Get("LG_44"); break;
    case 48: label = gText.Get("LG_45"); break;
    case 49: label = gText.Get("LG_46"); break;
    case 50: label = gText.Get("LG_47"); break;
    case 51: label = gText.Get("LG_48"); break;
    case 52: label = gText.Get("LG_51"); break;
    case 53: label = gText.Get("LG_52"); break;
    case 54: label = gText.Get("LG_53"); break;
    case 55: label = gText.Get("LG_57"); break;
    case 58: label = gText.Get("LG_58"); break;
    case 59: label = gText.Get("LG_59"); break;
    case 60: label = gText.Get("LG_60"); break;
    case 61: label = gText.Get("LG_61"); break;
    case 62: label = gText.Get("LG_62"); break;
    case 37: label = gText.Get("LG_63"); break;
    case 41: label = gText.Get("LG_64"); break;
    case 11: label = gText.Get("LG_66"); break;
    case 17: label = gText.Get("LG_67"); break;
    case 57: label = gText.Get("LG_65"); break;
    case -1: label = gText.Get("LG_49"); break;
    case -2: label = gText.Get("LG_50"); break;
    case -3: label = gText.Get("LG_54"); break;
    case -4: label = gText.Get("LG_55"); break;
    case -5: label = gText.Get("LG_56"); break;
    }
    PrintString((float)x + gScreenW / 640.0 * 20.0, (float)y + gScreenH / 448.0 * 3.0, label);
    if (sprite >= 0) {
        gRadarSprites[sprite].DrawTexturedRect(
            FrontendRect(x, y, (float)x + gScreenW / 640.0 * 16.0, (float)y + gScreenW / 640.0 * 16.0), CRGBA(255, 255, 255, 255));
    } else {
        // Android CRadar::DrawLegend cycles between two arrows and a square.
        CRGBA color = gBlipLegendColours[-sprite];
        if (gTime2 - gRadarLegendPhaseTime > 600) {
            gRadarLegendPhaseTime = gTime2;
            if (gRadarLegendPhase == 2)
                gRadarLegendPhase = 0;
            else
                ++gRadarLegendPhase;
        }
        x += (gScreenW / 640.0 * 8.0);
        y += (gScreenH / 448.0 * 8.0);
        switch (gRadarLegendPhase) {
        case 0:
            DrawQuad_758150((float)x + (gScreenW / 640.0 * 7.0), (float)y + (gScreenH / 448.0 * 6.0),
                            (float)x - (gScreenW / 640.0 * 7.0), (float)y + (gScreenH / 448.0 * 6.0),
                            x, (float)y - (gScreenH / 448.0 * 7.0), x, (float)y - (gScreenH / 448.0 * 7.0), CRGBA(0, 0, 0, 255));
            DrawQuad_758150((float)x + (gScreenW / 640.0 * 5.0), (float)y + (gScreenH / 448.0 * 5.0),
                            (float)x - (gScreenW / 640.0 * 5.0), (float)y + (gScreenH / 448.0 * 5.0),
                            x, (float)y - (gScreenH / 448.0 * 5.0), x, (float)y - (gScreenH / 448.0 * 5.0), color);
            break;
        case 1:
            DrawQuad_758150(x, (float)y + (gScreenH / 448.0 * 7.0), x, (float)y + (gScreenH / 448.0 * 7.0),
                            (float)x + (gScreenW / 640.0 * 7.0), (float)y - (gScreenH / 448.0 * 6.0),
                            (float)x - (gScreenW / 640.0 * 7.0), (float)y - (gScreenH / 448.0 * 6.0), CRGBA(0, 0, 0, 255));
            DrawQuad_758150(x, (float)y + (gScreenH / 448.0 * 5.0), x, (float)y + (gScreenH / 448.0 * 5.0),
                            (float)x + (gScreenW / 640.0 * 5.0), (float)y - (gScreenH / 448.0 * 5.0),
                            (float)x - (gScreenW / 640.0 * 5.0), (float)y - (gScreenH / 448.0 * 5.0), color);
            break;
        case 2:
            DrawRect(FrontendRect((float)x - gScreenW / 640.0 * 5.0, (float)y - gScreenH / 448.0 * 5.0,
                                (float)x + gScreenW / 640.0 * 5.0, (float)y + gScreenH / 448.0 * 5.0), CRGBA(0, 0, 0, 255));
            DrawRect(FrontendRect((float)x - gScreenW / 640.0 * 4.0, (float)y - gScreenH / 448.0 * 4.0,
                                (float)x + gScreenW / 640.0 * 4.0, (float)y + gScreenH / 448.0 * 4.0), color);
            break;
        }
    }
}

static inline void CopyRGBA_5a2c80(CRGBAOutOfLine& dst, const CRGBA& src) {
    dst.r = src.r;
    dst.g = src.g;
    dst.b = src.b;
    dst.a = src.a;
}

// 0x5a2c80
void Func_5a2c80() {
    Func_5a0810();
    gRadarCentreY = gRadarCentreX = 0.0f;
    gRadarRange = 2990.0f;
    for (int i = 0; i < 175; ++i)
        gRadarLegendSprites_5a3[i] = 0;
    gRadarLegendCount_5a3 = 0;
    CRGBAOutOfLine* p = gBlipLegendColours;
    int n = 6;
    do {
        CopyRGBA_5a2c80(*p++, CRGBA(0, 0, 0, 0));
    } while (--n);
}

// map page: a legend entry (the sprite id, or for blip markers the negative id: -4 / -3 vehicle or ped
// (by the friendly bit), -2 object, -1 coordinate, -5 others, with its colour stored)
// 0x5a2d10
void AddRadarLegendMarker_5a2d10(char marker, int index) {
    if (!gMenu.m_bDrawingMap)
        return;
    signed char id = (signed char)index;
    if (marker) {
        switch ((unsigned char)gRadarTraces[index].m_type >> 2 & 0xf) {
            case 1:
            case 2: id = ((unsigned char)gRadarTraces[index].m_flags >> 3 & 1) | 0xfc; break;
            case 4: id |= 0xff; break;
            case 3: id = -2; break;
            default: id = -5; break;
        }
    }
    short legend = id;
    bool found = false;
    short* entry = gRadarLegendSprites_5a3;
    int remaining = 175;
    do {
        if (legend == *entry)
            found = true;
        entry++;
    } while (--remaining);
    if (found)
        return;
    gRadarLegendSprites_5a3[gRadarLegendCount_5a3++] = legend;
    if (!marker)
        return;
    unsigned char flags = gRadarTraces[index].m_flags;
    unsigned color = GetRadarTraceColour_5a19e0(gRadarTraces[index].m_nColour, flags & 1, flags >> 3 & 1);
    CRGBA c((unsigned char)(color >> 24), (unsigned char)(color >> 16), (unsigned char)(color >> 8), 0xff);
    static_cast<CRGBA&>(gBlipLegendColours[-id]) = c;
}

// 0x5a4220
void Func_5a4220(int index, char pass) {
    tRadarTrace* blip = &gRadarTraces[index];
    if ((blip->m_type & 0x3c) == 0x14 && CTheScripts::IsPlayerOnAMission())
        return;
    unsigned flags = (unsigned char)blip->m_flags;
    unsigned color = (flags >> 6) ? gHudColours.GetIntColour((flags >> 6) == 1 ? 13 : 0)
                                  : GetRadarTraceColour_5a19e0(blip->m_nColour, flags & 1, 0);
    CVector position = blip->m_vPosition;
    int display = blip->m_type & 3;
    if ((display == 3 || display == 1) && gDbgScriptAreas) {
        float& scale = blip->m_fSphereRadius;
        ShowRadarMarker(position, color, scale);
        scale = (float)(scale - (double)0.1f);
        if (scale < 1.0f)
            scale = 5.0f;
    }
    int sprite = (signed char)blip->m_nBlipSprite;
    if ((pass != 0) != (sprite != 0) || (display != 2 && display != 3))
        return;
    CEntryExit* entry = blip->m_entryExit;
    if (entry)
        entry->Func_441440(&position);
    RadarPoint radar, screen;
    WorldToRadar(&radar.x, &position.x);
    float length = LimitRadarPoint(&radar.x);
    unsigned char alpha = RadarBlipAlpha_5a0580(length);
    if (gRadarZoomValue)
        length = 255.0f;
    if (!(flags & 0x20))
        alpha = (unsigned char)color;
    RadarToScreen(&screen.x, &radar.x);
    if (sprite) {
        if ((!(flags & 4) || length <= 1.0f || gMenu.m_bDrawingMap) && RadarBlipZoneVisible_5a0cc0(index))
            Func_5a32f0(sprite, screen.x, screen.y, 255);
        return;
    }
    CVector player;
    Func_5610d0(&player.x, 0);
    int height = player.z < position.z - 2.0 ? 0 : player.z <= position.z + 4.0 ? 2
                                                                                : 1;
    if (!gMenu.m_bDrawingMap || gMenu.m_ShowMissionBlips) {
        DrawRadarHeightMarker_5a1240(screen.x, screen.y, blip->m_nBlipSize,
                                     (unsigned char)(color >> 24), (unsigned char)(color >> 16),
                                     (unsigned char)(color >> 8), alpha, height);
        AddRadarLegendMarker_5a2d10(1, index);
    }
}

// map page: the player's marker (sprite 3, blinking) at (x, y) pointing with the player's heading, and
// sprite 3 in the legend (added every call)
// 0x5a1bf0
void Func_5a1bf0(float x, float y) {
    if (gMapPlayerBlink_94337c) {
        if ((gTime2 - gMapPlayerBlinkTime_c384c0) > 500) {
            gMapPlayerBlinkTime_c384c0 = gTime2;
            gMapPlayerBlink_94337c = 0;
            goto legend;
        }
    } else {
        if ((gTime2 - gMapPlayerBlinkTime_c384c0) <= 200)
            goto legend;
        gMapPlayerBlinkTime_c384c0 = gTime2;
        gMapPlayerBlink_94337c = 1;
    }
    {
        float angle = (Func_561100(0) + PI);
        CRGBA white(0xff, 0xff, 0xff, 0xff);
        float a = (angle + HALF_PI);
        int h = (int)(gScreenH / 448.0 * 25.0);
        int w = (int)(gScreenW / 640.0 * 25.0);
        double py = y;
        float sy = (float)(py - sinf(a) * 17.0);
        float sx = (float)(cosf(a) * 17.0 + x);
        Func_5a1ac0(&gRadarSprites[3], sx, sy, angle, w, h, white);
    }
legend:
    gRadarLegendSprites_5a3[gRadarLegendCount_5a3++] = 3;
}

// an entity / pickup / script-thing / runway blip: its position (vehicle, ped or its vehicle, object,
// script thing, pickup; the runway approach marker walks towards the runway), the 3d marker, then on the
// radar: the sprite (pass 1), or (pass 0) an arrow (0xabbe23 with the player on foot), a circle (script
// things), the runway markers (sprites 56, 57) or the height marker
// name: Android CRadar::DrawEntityBlip
// 0x5a44b0
void DrawEntityBlip(int index, char pass) {
    tRadarTrace* blip = &gRadarTraces[index];
    CEntity* entity = 0;
    tScriptSearchlight* thing = 0;
    char runway = 0;
    CVector position;
    RadarPoint radar, screen;
    float runwayDistance;
    unsigned char r = gAirstripLocation;
    switch ((unsigned char)blip->m_type >> 2 & 0xf) {
        case 1:
            entity = (CEntity*)gVehiclePool->GetAtRef(blip->m_nEntityHandle);
            goto entity_position;
        case 2: {
            CPed* ped = gPedPool->GetAtRef(blip->m_nEntityHandle);
            if (!ped)
                return;
            entity = (CEntity*)ped;
            if (ped->m_nPedFlags & 0x100)
                entity = (CEntity*)ped->m_pVehicle;
            goto entity_position;
        }
        case 3:
            entity = (CEntity*)gObjectPool->GetAtRef(blip->m_nEntityHandle);
        entity_position:
            if (!entity)
                return;
            position = *EntPos_5a2(entity);
            if ((entity->m_typeStatus & 7) == 3 && ((char*)((CPed*)entity)->m_pEnex))
                ((CEntryExit*)((CPed*)entity)->m_pEnex)->Func_441440(&position);
            break;
        case 6: {
            int i = GetActualScriptThingIndex(blip->m_nEntityHandle, 2);
            if (i < 0)
                return;
            thing = &ScriptSearchLightArray[i];
            if (!thing)
                return;
            position = thing->m_Target;
            break;
        }
        case 7: {
            int i = CPickups::GetActualPickupIndex(blip->m_nEntityHandle);
            if (i < 0)
                return;
            CPickup* pickup = &gPickups[i];
            if (!pickup)
                return;
            position.x = (float)(pickup->m_vecPos.x * 0.125);
            position.y = (float)(pickup->m_vecPos.y * 0.125);
            position.z = (float)(pickup->m_vecPos.z * 0.125);
            break;
        }
        case 8: {
            runway = 1;
            CVector* a = PlaceablePos((CEntity*)FindPlayerVehicle(-1, false));
            CVector* b = PlaceablePos((CEntity*)FindPlayerVehicle(-1, false));
            CVector* c = PlaceablePos((CEntity*)FindPlayerVehicle(-1, false));
            CVector* d = PlaceablePos((CEntity*)FindPlayerVehicle(-1, false));
            float* rw = gRadarRunways_5a5[r];
            runwayDistance = sqrtf((rw[1] - d->y) * (rw[1] - c->y) + (rw[0] - a->x) * (rw[0] - b->x));
            if (!(runwayDistance < 500.0)) {
                gRunwayApproachHidden_5a4 = 0;
                break; // sic: the position stays unset (the original's stack garbage)
            }
            if (!(gRunwayApproachInit_5a4 & 1)) {
                gRunwayApproachInit_5a4 |= 1;
                gRunwayApproachDist_5a4 = (short)(int)-rw[3];
            }
            short dist = gRunwayApproachDist_5a4;
            if (!(gRunwayApproachInit_5a4 & 2)) {
                gRunwayApproachInit_5a4 |= 2;
                gRunwayApproachMark_5a4 = (short)(int)-rw[3];
            }
            position = blip->m_vPosition;
            RadarPoint world = {position.x, position.y};
            WorldToRadar(&radar.x, &world.x);
            float angle = (float)(rw[2] * PI / 180.0);
            double step = dist;
            position.x = (float)(cosf(angle) * step + position.x);
            double y = position.y;
            position.y = (float)(y - sinf(angle) * step);
            RadarPoint moved = {position.x, position.y};
            WorldToRadar(&radar.x, &moved.x);
            float length = sqrtf(radar.x * radar.x + radar.y * radar.y);
            if (length < 0.8999999761581421 && (gTime2 - gRunwayApproachLast_5a4) <= 3) {
                LimitRadarPoint(&radar.x);
                break;
            }
            dist += 100;
            gRunwayApproachDist_5a4 = dist;
            if (rw[3] < dist) {
                dist = (short)(int)-rw[3];
                gRunwayApproachDist_5a4 = dist;
            }
            if (gRunwayApproachMark_5a4 == dist)
                gRunwayApproachHidden_5a4 = 0;
            if (0.8999999761581421 > length) {
                gRunwayApproachMark_5a4 = dist;
                gRunwayApproachHidden_5a4 = 1;
            }
            gRunwayApproachLast_5a4 = gTime2;
            LimitRadarPoint(&radar.x);
            break;
        }
        default:
            return;
    }
    unsigned char flags = blip->m_flags;
    unsigned color = GetRadarTraceColour_5a19e0(blip->m_nColour, flags & 1, flags >> 3 & 1);
    if (((blip->m_type & 3) == 3 || (blip->m_type & 3) == 1) && gDbgScriptAreas) {
        float& scale = blip->m_fSphereRadius;
        ShowRadarMarker(position, color, scale);
        scale = (float)(scale - (double)0.1f);
        if (scale < 1.0f)
            scale = 5.0f;
    }
    CEntryExit* entry = blip->m_entryExit;
    if (entry)
        entry->Func_441440(&position);
    if ((blip->m_type & 3) != 3 && (blip->m_type & 3) != 2)
        return;
    RadarPoint world = {position.x, position.y};
    WorldToRadar(&radar.x, &world.x);
    float length = LimitRadarPoint(&radar.x);
    RadarToScreen(&screen.x, &radar.x);
    if ((blip->m_flags & 4) && length > 1.0f && !gMenu.m_bDrawingMap)
        return;
    int type = (unsigned char)blip->m_type >> 2 & 0xf;
    if (gRadarZoomValue && !FindPlayerVehicle(-1, false) && type != 3 && type != 7) {
        if (pass)
            return;
        if (!(blip->m_flags & 0x10) &&((CVector2D*)&radar)->Magnitude() > 1.0f)
            return;
        float heading = 0.0f;
        if (entity)
            heading = entity->GetHeading();
        if (gMenu.m_bDrawingMap && !gMenu.m_ShowMissionBlips)
            return;
        float z = position.z;
        CVector player;
        Func_5610d0(&player.x, 0);
        int height;
        if (z - 2.0 > player.z) {
            if (!gRadarShowBlipOnAllLevels)
                return;
            height = 0;
        } else if (z + 4.0 < player.z) {
            if (!gRadarShowBlipOnAllLevels)
                return;
            height = 1;
        } else {
            // The original repeats the sprite call in each camera-mode branch.
            if (gCamera.m_cams[gCamera.m_nActiveCam].GetMode() == 1) {
                CRGBA c((unsigned char)(color >> 24), (unsigned char)(color >> 16), (unsigned char)(color >> 8), 0xff);
                Func_5a1ac0(&gRadarSprites[2], screen.x, screen.y, (heading + PI), (int)(gScreenW / 640.0 * 8.0),
                            (int)(gScreenH / 448.0 * 8.0), c);
            } else {
                CRGBA c((unsigned char)(color >> 24), (unsigned char)(color >> 16), (unsigned char)(color >> 8), 0xff);
                Func_5a1ac0(&gRadarSprites[2], screen.x, screen.y, (heading - (gRadarAngle + PI)),
                            (int)(gScreenW / 640.0 * 8.0), (int)(gScreenH / 448.0 * 8.0), c);
            }
            return;
        }
        DrawRadarHeightMarker_5a1240(screen.x, screen.y, blip->m_nBlipSize, (unsigned char)(color >> 24),
                                     (unsigned char)(color >> 16), (unsigned char)(color >> 8),
                                     (unsigned char)color, height);
        return;
    }
    if (pass) {
        if (blip->m_nBlipSprite && RadarBlipZoneVisible_5a0cc0(index))
            Func_5a32f0((unsigned short)(signed char)blip->m_nBlipSprite, screen.x, screen.y, 255);
        return;
    }
    if (blip->m_nBlipSprite)
        return;
    if (gMenu.m_bDrawingMap && !gMenu.m_ShowMissionBlips)
        return;
    if (thing) {
        if (sqrtf(radar.x * radar.x + radar.y * radar.y) <= 0.8999999761581421) {
            if (gMenu.m_bDrawingMap)
                return;
            float radius = (float)(gScreenW / 640.0 * 94.0 / gRadarRange * thing->m_fTargetRadius *
                                   0.6000000238418579);
            RadarPoint centre = screen;
            DrawRadarCircle_757890(&centre.x, radius, CRGBA(0, 0, 0, 0x96), 15);
            centre = screen;
            DrawRadarCircle_757890(&centre.x, (float)(radius - gScreenW / 640.0),
                                   CRGBA(0xdc, 0xdc, 0xdc, 200), 15);
        }
        return; // the legend below is for height markers only
    }
    if (runway) {
        if (!gMenu.m_bDrawingMap && ((CVector2D*)&radar)->Magnitude() < 0.8999999761581421 && runwayDistance < 500.0)
            Func_5a1ac0(&gRadarSprites[56], screen.x, screen.y, 0.0f, (int)(gScreenW / 640.0 * 8.0),
                        (int)(gScreenH / 448.0 * 8.0), CRGBA(0xff, 0xff, 0xff, 0xff));
        position = blip->m_vPosition;
        RadarPoint at ={position.x, position.y};
        WorldToRadar(&radar.x, &at.x);
        LimitRadarPoint(&radar.x);
        RadarToScreen(&screen.x, &radar.x);
        unsigned char rr = gAirstripLocation;
        if (gMenu.m_bDrawingMap) {
            float heading = gRadarRunways_5a5[rr][2];
            if (rr != 1)
                heading = (float)(heading - 90.0);
            Func_5a1ac0(&gRadarSprites[57], screen.x, screen.y, (float)(heading * PI / 180.0),
                        (int)(gScreenW / 640.0 * 16.0), (int)(gScreenH / 448.0 * 16.0),
                        CRGBA(0xff, 0xff, 0xff, 0xff));
            if (!gMenu.m_bDrawingMap)
                return;
            bool found = false;
            for (int i = 0; i < 175; i++)
                if (gRadarLegendSprites_5a3[i] == 0x39)
                    found = true;
            if (!found)
                gRadarLegendSprites_5a3[gRadarLegendCount_5a3++] = 0x39;
        } else {
            if (gRunwayApproachHidden_5a4)
                return;
            Func_5a1ac0(&gRadarSprites[57], screen.x, screen.y,
                        (float)(-gRadarAngle - (gRadarRunways_5a5[rr][2] - 90.0) * PI / 180.0),
                        (int)(gScreenW / 640.0 * 16.0), (int)(gScreenH / 448.0 * 16.0),
                        CRGBA(0xff, 0xff, 0xff, 0xff));
        }
        return;
    }
    float z = position.z;
    CVector player;
    Func_5610d0(&player.x, 0);
    char height = z - 2.0 > player.z ? 0 : z + 4.0 < player.z ? 1
                                                              : 2;
    DrawRadarHeightMarker_5a1240(screen.x, screen.y, blip->m_nBlipSize, (unsigned char)(color >> 24),
                                 (unsigned char)(color >> 16), (unsigned char)(color >> 8), (unsigned char)color,
                                 height);
    if (gMenu.m_bDrawingMap)
        AddRadarLegendMarker_5a2d10(1, index);
}


// 0x5a55a0
void Func_5a55a0() {
    if (!FindPlayerVehicle(-1, false) || FindPlayerVehicle(-1, false)->m_nVehicleSubType != 4 ||
        FindPlayerVehicle(-1, false)->m_modelIndex == 0x21b) {
        if (gAirstripBlip) {
            ClearBlipByHandle(gAirstripBlip);
            gAirstripBlip = 0;
        }
        return;
    }
    if (CTimer::m_FrameCounter & 4) {
        float distances[4];
        for (int i = 0; i < 4; ++i) {
            // The original takes four GetPosition results per runway (FindPlayerVehicle is called for each).
            // The expression is the one the asm computes (the same as the runway block of DrawEntityBlip),
            // not the dx*dx + dy*dy the earlier source had.
            float* rw = gRadarRunways_5a5[i];
            CVector* a = PlaceablePos((CEntity*)FindPlayerVehicle(-1, false));
            CVector* b = PlaceablePos((CEntity*)FindPlayerVehicle(-1, false));
            CVector* c = PlaceablePos((CEntity*)FindPlayerVehicle(-1, false));
            CVector* d = PlaceablePos((CEntity*)FindPlayerVehicle(-1, false));
            distances[i] = sqrtf((rw[1] - d->y) * (rw[1] - c->y) + (rw[0] - b->x) * (rw[0] - a->x));
        }
        int runway = 3;
        for (int i = 0; i < 3; ++i) {
            if (distances[i] < distances[(i + 1) % 3] && distances[i] < distances[(i + 2) % 3] &&
                distances[i] < distances[3]) {
                runway = i;
                break;
            }
        }
        if (gAirstripLocation != runway && gAirstripBlip) {
            ClearBlipByHandle(gAirstripBlip);
            gAirstripLocation = runway;
            gAirstripBlip = 0;
        }
    }
    if (!gAirstripBlip) {
        CVector position = CVector(gRadarRunways_5a5[gAirstripLocation][0], gRadarRunways_5a5[gAirstripLocation][1], 0.0f);
        gAirstripBlip = SetCoordBlip(8, position, 0, 2, "CODEAIR"); // 0x8b1b40
    }
}

// the radar blips: the north sprite (4) or, on the map page, the cursor cross lines; the blips in two
// passes of three layers (by sprite, inside or outside), the waypoints (sprite 0x29) last in each pass;
// then the player's position (map page) or each player's arrow (not in a plane, the 0x21b one excepted)
// name: Android CRadar::DrawBlips
// 0x5a59f0
void DrawBlips() {
    float fh = (float)gScreenH;
    double ky = fh / 448.0 * 60.0;
    int y0 = (int)ky, y1 = (int)(fh - ky);
    float fw = (float)gScreenW;
    double kx = fw / 640.0 * 60.0;
    int x0 = (int)kx, x1 = (int)(fw - kx);
    Func_5a55a0();
    RwRenderStateSet(8, 0);
    RwRenderStateSet(6, 0);
    RwRenderStateSet(0xc, 1);
    RwRenderStateSet(10, 5);
    RwRenderStateSet(0xb, 6);
    RwRenderStateSet(0xe, 0);
    float zero[2] = {0.0f, 0.0f};
    float scr[2];
    RadarToScreen(scr, zero);
    float v[2];
    if (!gMenu.m_bDrawingMap) {
        float n[2];
        float d = (float)(gRadarRange * 1.4142135381698608);
        n[0] = (float)(gRadarCentreX + 0.0);
        n[1] = d + gRadarCentreY;
        WorldToRadar(v, n);
        LimitRadarPoint(v);
        RadarToScreen(scr, v);
        Func_5a32f0(4, scr[0], scr[1], 0xff);
    } else if (gMenu.field_78) {
        CPad::GetPad(0);
        if (!gMouseCur.lmb && y0 < gMenu.m_nMousePosY && gMenu.m_nMousePosY < y1 && x0 < gMenu.m_nMousePosX && gMenu.m_nMousePosX < x1 ||
            !gMenu.m_DisplayTheMouse) {
            float c[2] = {gMenu.m_vMousePosX, gMenu.m_vMousePosY};
            WorldToRadar(v, c);
            LimitRadarPoint(v);
            RadarToScreen(scr, v);
            Func_5a04b0(&scr[0], &scr[1]);
            CRect r;
            unsigned tmp[2]; // Get fills them (the original's temporaries)
            CRGBA* col = (CRGBA*)&tmp[0];
            float x = (float)(gScreenW / 640.0 * scr[0]);
            r.left = x - 1.0f;
            r.top = 0.0f;
            r.right = x + 1.0f;
            r.bottom = (float)gScreenH;
            DrawRect(r, *gHudColours.GetRGBA(col, 6));
            CRect r2;
            r2.left = 0.0f;
            float y = (float)(gScreenH / 448.0 * scr[1]);
            r2.top = y - 1.0f;
            r2.right = (float)gScreenW;
            r2.bottom = y + 1.0f;
            DrawRect(r2, *gHudColours.GetRGBA(col + 1, 6));
        }
    }
    char pass = 1;
    do {
        for (unsigned char layer = 1; layer <= 3; layer++) {
            for (int i = 0; i < 175; i++) {
                tRadarTrace* b = &gRadarTraces[i];
                if (!(b->m_flags & 2))
                    continue;
                switch (b->m_type >> 2 & 0xf) {
                    case 4:
                    case 5:
                        if (b->m_nBlipSprite != 0x29 && Func_5a0d20(b->m_nBlipSprite, layer))
                            Func_5a4220(i, pass);
                        break;
                    case 1:
                    case 2:
                    case 3:
                    case 7: {
                        int s = b->m_nBlipSprite;
                        if (!gCurrArea && !FindPlayerPed(-1)->m_areaCode) {
                            switch (s) {
                                case 0:
                                case 1:
                                case 2:
                                case 3:
                                case 4:
                                    break;
                                case 5:
                                case 6:
                                case 7:
                                case 9:
                                case 10:
                                case 11:
                                case 14:
                                case 17:
                                case 22:
                                case 27:
                                case 29:
                                case 30:
                                case 33:
                                case 35:
                                case 36:
                                case 39:
                                case 45:
                                case 48:
                                case 49:
                                case 50:
                                case 51:
                                case 52:
                                case 53:
                                case 54:
                                case 55:
                                case 63:
                                    if (!(gMenu.m_ShowLocationsBlips && (signed char)layer < 0) && layer != 1)
                                        continue;
                                    break;
                                case 8:
                                case 12:
                                case 13:
                                case 15:
                                case 16:
                                case 18:
                                case 21:
                                case 23:
                                case 24:
                                case 25:
                                case 26:
                                case 28:
                                case 34:
                                case 37:
                                case 38:
                                case 40:
                                case 42:
                                case 43:
                                case 44:
                                case 46:
                                case 47:
                                case 58:
                                case 59:
                                case 60:
                                case 61:
                                case 62:
                                    if (!(gMenu.m_ShowContactsBlips && (signed char)layer < 0) && layer != 3)
                                        continue;
                                    break;
                                default: // 19, 20, 31, 32, 41, 56, 57 and above 63
                                    if (!(gMenu.m_ShowOtherBlips && (signed char)layer < 0) && layer != 2)
                                        continue;
                                    break;
                            }
                        } else {
                            switch (s) {
                                case 0:
                                case 1:
                                case 2:
                                case 3:
                                case 4:
                                case 25:
                                case 36:
                                case 41:
                                case 44:
                                case 52:
                                    break;
                                default:
                                    continue;
                            }
                        }
                        DrawEntityBlip(i, pass);
                        break;
                    }
                    case 6:
                    case 8:
                        if (layer == 3 && (!gPlayerIsOffTheMap || !gMenu.m_bDrawingMap))
                            DrawEntityBlip(i, pass);
                        break;
                }
            }
        }
        // the waypoints (the original runs the same sprite switch on 0x29: drawn inside and outside)
        for (int i = 0; i < 175; i++) {
            tRadarTrace* b = &gRadarTraces[i];
            if ((b->m_flags & 2) && (unsigned char)((b->m_type >> 2 & 0xf) - 4) <= 1 && b->m_nBlipSprite == 0x29) {
                if (!gCurrArea)
                    FindPlayerPed(-1);
                Func_5a4220(i, pass);
            }
        }
        pass = !pass;
    } while (!pass);
    float p[3];
    if (gMenu.m_bDrawingMap) {
        Func_5610d0(p, 0);
        // WorldToScreen, written out where the original has it inline
        float v[2];
        WorldToRadar(v, p);
        LimitRadarPoint(v);
        RadarToScreen(scr, v);
        Func_5a1bf0(scr[0], scr[1]);
        if (gMenu.m_bDrawingMap)
            return;
    }
    for (int i = 0; i < 2; i++) {
        if (!FindPlayerPed(i))
            continue;
        if (FindPlayerVehicle(i, false) && FindPlayerVehicle(i, false)->m_nVehicleSubType == 4 &&
            FindPlayerVehicle(i, false)->m_modelIndex != 0x21b)
            continue;
        Func_5610d0(p, 0); // player 0 for both (as the original)
        float v[2];
        WorldToRadar(v, p);
        LimitRadarPoint(v);
        RadarToScreen(scr, v);
        float h = Func_561100(i);
        CRGBA c = gPlayerInfos[i].m_ped->IsHidden()
                             ? CRGBA(0x32, 0x32, 0x50, 0xff)
                             : CRGBA(0xff, 0xff, 0xff, 0xff);
        int sz = (int)(gScreenW / 640.0 * 8.0);
        float a = gCamera.m_cams[gCamera.m_nActiveCam].GetMode() == 1 ? (h + PI)
                                                             : (h - (gRadarAngle + PI));
        Func_5a1ac0(&gRadarSprites[2], scr[0], scr[1], a, sz, sz, c);
    }
}

// 0x468200 target: ??0CRGBAOutOfLine@@QAE@XZ

// 0x5a0740
void Func_5a0740(float* param_1, float* param_2) {
    float fVar1;
    float fVar2;

    fVar2 = gRadarTransformSin;
    fVar1 = gRadarTransformCos;
    *param_1 = gRadarTransformCos * *param_2 - gRadarTransformSin * param_2[1];
    param_1[1] = fVar1 * param_2[1] + *param_2 * fVar2;
    fVar2 = gRadarRange;
    *param_1 = gRadarRange * *param_1;
    fVar1 = param_1[1];
    param_1[1] = fVar1 * fVar2;
    *param_1 = *param_1 + gRadarCentreX;
    param_1[1] = fVar1 * fVar2 + gRadarCentreY;
    return;
}

// 0x5a1dd0
unsigned char Func_5a1dd0(int* param_1, int* param_2) {
    unsigned char uVar1;

    uVar1 = 0;
    if (*param_1 < 0) {
        *param_1 = 0;
    } else {
        if (*param_1 <= 0xb) goto LAB_005a1df3;
        *param_1 = 0xb;
    }
    uVar1 = 1;
LAB_005a1df3:
    if (*param_2 < 0) {
        *param_2 = 0;
        return 1;
    }
    if (0xb < *param_2) {
        *param_2 = 0xb;
        uVar1 = 1;
    }
    return uVar1;
}

// 0x5a20c0
unsigned int Func_5a20c0(float* param_1, float* param_2, float* param_3) {
    float fVar1;
    float fVar2;
    float fVar3;
    float fVar4;
    unsigned int uVar5;
    float local_c;

    fVar4 = -1.0f;
    local_c = 1.0;
    fVar3 = (float)-1.0;
    fVar1 = fVar3 - *param_2;
    uVar5 = 0xffffffff;
    if (fVar1 * (fVar3 - *param_3) < (float)0.0) {
        fVar1 = fVar1 / (fVar1 - (fVar3 - *param_3));
        fVar2 = param_2[1] + fVar1 * (param_3[1] - param_2[1]);
        if (((-1.0f <= fVar2) && (fVar2 < 1.0 != (fVar2 == 1.0))) &&
            (fVar1 < 1.0 != (fVar1 == 1.0))) {
            uVar5 = 3;
            *param_1 = -1.0f;
            param_1[1] = fVar2;
            local_c = fVar1;
        }
    }
    fVar1 = *param_2 - 1.0;
    if (fVar1 * (*param_3 - 1.0) < (float)0.0) {
        fVar1 = fVar1 / (fVar1 - (*param_3 - 1.0));
        fVar2 = param_2[1] + fVar1 * (param_3[1] - param_2[1]);
        if (((fVar4 <= fVar2) && (fVar2 < 1.0 != (fVar2 == 1.0))) && (fVar1 <= local_c)) {
            uVar5 = 1;
            *param_1 = 1.0;
            param_1[1] = fVar2;
            local_c = fVar1;
        }
    }
    fVar1 = fVar3 - param_2[1];
    if (fVar1 * (fVar3 - param_3[1]) < 0.0) {
        fVar1 = fVar1 / (fVar1 - (fVar3 - param_3[1]));
        fVar3 = *param_2 + fVar1 * (*param_3 - *param_2);
        if (((fVar4 <= fVar3) && (fVar3 < 1.0 != (fVar3 == 1.0))) && (fVar1 <= local_c)) {
            *param_1 = fVar3;
            uVar5 = 0;
            param_1[1] = fVar4;
            local_c = fVar1;
        }
    }
    fVar1 = param_2[1] - 1.0;
    if (fVar1 * (param_3[1] - 1.0) < 0.0) {
        fVar1 = fVar1 / (fVar1 - (param_3[1] - 1.0));
        fVar3 = *param_2 + fVar1 * (*param_3 - *param_2);
        if (fVar3 < fVar4) {
            return uVar5;
        }
        if ((fVar3 < 1.0 != (fVar3 == 1.0)) && (fVar1 <= local_c)) {
            *param_1 = fVar3;
            param_1[1] = 1.0;
            return 2;
        }
    }
    return uVar5;
}

// 0x59f900
unsigned int Func_59f900(unsigned int param_1) {
    if (gRadarTraces[param_1].m_nCounter < 0xfffe) {
        gRadarTraces[param_1].m_nCounter++;
    } else {
        gRadarTraces[param_1].m_nCounter = 1;
    }
    return ((unsigned int)gRadarTraces[param_1].m_nCounter << 16) | param_1;
}

// 0x5a5280
void Func_5a5280(unsigned int param_1) {
    if (param_1 <= 0xae) {
        gRadarTraces[param_1].m_fSphereRadius = 1.0f;
        gRadarTraces[param_1].m_nBlipSize = 1;
        gRadarTraces[param_1].m_entryExit = 0;
        gRadarTraces[param_1].m_type &= 0xc0;
        gRadarTraces[param_1].m_nBlipSprite = 0;
        gRadarTraces[param_1].m_flags = 1;
    }
}




// name: Android CRadar::RemoveRadarSections (12 x 12 tiles)
// 0x5a1eb0
void RemoveRadarSections() {
    int* piVar1;
    unsigned int uVar2;
    int* piVar3;
    unsigned int local_8;

    piVar1 = gRadarTxds;
    local_8 = 0;
    do {
        uVar2 = 0;
        piVar3 = piVar1;
        do {
            if (((local_8 <= 0x2c) && (uVar2 <= 0xb)) && (*piVar3 != -1)) {
                StreamingRemoveModel((*piVar3 + 20000));
            }
            uVar2 = uVar2 + 1;
            // Each column advances by 12 int entries in the flattened 12x12 tile table.
            piVar3 += 12;
        } while ((int)uVar2 < 0xc);
        local_8 = local_8 + 4;
        piVar1 = piVar1 + 1;
    } while ((intptr_t)piVar1 < (intptr_t)(gRadarTxds + 12));
    return;
}

// 0x5a0c80
// Blip record guard (generation at +0x14, in-use bit 2 of +0x25) is inferred from the asm; the caller's meaning is unknown.
void ChangeBlipColour(unsigned handle, int colour) {
    int i = GetActualBlipArrayIndex(handle);
    if (i != -1)
        gRadarTraces[i].m_nColour = colour;
}

// 0x5a0e40
void Func_5a0e40(unsigned handle, int on) {
    int i = GetActualBlipArrayIndex(handle);
    if (i != -1) {
        if (on == 1) gRadarTraces[i].m_flags &= ~1;
        else gRadarTraces[i].m_flags |= 1;
    }
}

// 0x5a0f90
void Func_5a0f90(unsigned handle, char v) {
    int i = GetActualBlipArrayIndex(handle);
    if (i != -1)
        gRadarTraces[i].m_flags ^= (unsigned char)((v << 4) ^ gRadarTraces[i].m_flags) & 0x10;
}

// 0x5a0fe0
// Blip flag bit 5 (+0x25) is toggled to the low bit of the argument; owner of the flag is unknown.
void Func_5a0fe0(unsigned handle, char v) {
    int i = GetActualBlipArrayIndex(handle);
    if (i != -1)
        gRadarTraces[i].m_flags ^= (unsigned char)((v << 5) ^ gRadarTraces[i].m_flags) & 0x20;
}

// 0x5a1030
// Two-bit field at +0x25 (bits 6-7) set from the argument when it is 0..2 and the record's type field (+0x26, bits 2-5) is 4.
void SetCoordBlipAppearance(unsigned handle, char v) {
    int i = GetActualBlipArrayIndex(handle);
    if (i != -1 && ((gRadarTraces[i].m_type >> 2) & 0xf) == 4) {
        unsigned char c = (unsigned char)v;
        if (c <= 2)
            gRadarTraces[i].m_flags = (gRadarTraces[i].m_flags & 0x3f) | (unsigned char)(c << 6);
    }
}

// 0x5a10f0
// Same guard as the neighbours; stores a 32-bit value at +0x20 of the record.
void SetBlipEntryExit(int handle, CEntryExit* value) { // name from gta-reversed (CRadar::SetBlipEntryExit: m_pEntryExit at +0x20)
    int i = GetActualBlipArrayIndex(handle);
    if (i != -1)
        gRadarTraces[i].m_entryExit = value;
}

// name: Android CRadar::Shutdown (sprites, then RemoveRadarSections inlined)
// 0x5a2c00
// Frees the 64 radar sprites, then removes the streamed model of every radar tile slot
// (-1 = empty). Loop shape kept close to the original's pointer walk.

void ShutdownRadar() {
    for (int i = 0; i < 64; i++) gRadarSprites[i].DeleteTexture();
    int* piVar1 = gRadarTxds;
    unsigned local = 0;
    do {
        unsigned y = 0;
        int* piVar4 = piVar1;
        do {
            if (local <= 0x2c && y <= 11 && *piVar4 != -1)
                StreamingRemoveModel(*piVar4 + 20000);
            y++;
            piVar4 += 12;
        } while ((int)y < 12);
        local += 4;
        piVar1++;
    } while ((intptr_t)piVar1 < (intptr_t)(gRadarTxds + 12));
}

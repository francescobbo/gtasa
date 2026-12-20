// Boundary: unproven: objmap low confidence; the large frontend and HUD draw routines of 0x5966f0-0x59c690 (no class name in the code)

#include "Draw.h"
#include "Common.h"
#include "Maths.h"
#include "Vector.h"
#include "Darkel.h"
#include "DataGlobals.h"
#include "PedIntelligence.h"
#include "GroupMembers.h"
#include "Membership.h"
#include "PedGroup.h"
#include "FxQuality.h"
#include "AudioEngine.h"
#include "Text.h"
#include "AEAudioPlatform.h"
#include "Camera.h"
#include "AEUserTracks.h"
#include "Weapon.h"
#include "Pad.h"
#include "MenuPageEntry.h"
#include <windows.h>
#include "Ped.h"
#include "Pool.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "PS2Keyboard.h"
#include "PlaceName.h"
#include "StaticObjects.h"
#include "RGBAEmptyDtor.h"
#include "RwGlobals.h"
#include "RwCamera.h"
#include "PcSave.h"
#include "BaseModelInfo.h"
#include "Vector2D.h"
#include <time.h>
#include "HudColours.h"
#include "FxManager.h"
#include "Timer.h"
#include "Zone.h"
#include "TxdPool.h"
#include "MenuMgr.h"
#include "ZoneInfo.h"
#include "DataGlobalsC.h"
#include "AEAudioGameState.h"
#include "Sprite2d.h"
#include "MouseState.h"
#include "TheScriptsData.h"
#include "RGBA.h"
#include "PsGlobal.h"
#include "PlayerInfo.h"
#include "ControllerConfig.h"
#include "Rect.h"
#include "GammaControl.h"
#include "KeyboardState.h"
#include "OnscreenTimer.h"
#include "PlayerPed.h"
#include "tasks/TaskSimpleClasses.h"
#include "Vehicle.h"
#include "Wanted.h"
#include "MenuPanel.h"
#include "SpriteDraw.h"
#include "rw_api.h"
#include "Stats.h"
#include "Font.h"
#include "GameLogic.h"
#include "HudMessages.h"
#include "TxdStore.h"
#include "RwHelpers.h"
#include "TextFunctions.h"
#include "Streaming.h"
#include "HudDraw.h"
#include "Radar.h"
#include "Hash.h"


unsigned short gCounterFlashFrames[4]; // 0xc354bc name by behaviour: per-counter flash frame count (to 50)
float gBigMessageInUse[7]; // 0xc3550c name: Android BigMessageInUse (hud.cpp)
const char* gVehicleNameToPrint; // 0xc35574 name: Android CHud::m_pVehicleNameToPrint
char gBigMessage[7][0x80]; // 0xc35de8 (name: Android CHud::m_BigMessage;7 text slots of 0x80; slot 5 is also copied to 0xc35a68 + 5 * 0x80)
const char* gHudZoneNameNext; // 0xc362fc

unsigned char gPlayerIndex; // 0xc100bc current player index
unsigned char gClockShownLastFrame; // 0xc354ba name by behaviour: the clock was shown (a new one starts the flash)
unsigned gBreathBarDueTime; // 0xc3552c (last time the breath bar was due)
// names 0xc35534-0xc35570: Android CHud::m_Weapon* / m_Wanted* / m_DisplayScore* / m_EnergyLost* (same state/fade/timer/last use)
int gWeaponState; // 0xc35534 name: Android CHud::m_WeaponState
int gWeaponFadeTimer; // 0xc35538 name: Android CHud::m_WeaponFadeTimer
int gWeaponTimer; // 0xc3553c name: Android CHud::m_WeaponTimer
int gLastWeapon; // 0xc35540 name: Android CHud::m_LastWeapon
int gWantedState; // 0xc35544 name: Android CHud::m_WantedState
int gWantedFadeTimer; // 0xc35548 name: Android CHud::m_WantedFadeTimer
int gWantedTimer; // 0xc3554c name: Android CHud::m_WantedTimer
int gLastWanted; // 0xc35550 name: Android CHud::m_LastWanted
int gDisplayScoreState; // 0xc35554 name: Android CHud::m_DisplayScoreState
int gDisplayScoreFadeTimer; // 0xc35558 name: Android CHud::m_DisplayScoreFadeTimer
int gDisplayScoreTimer; // 0xc3555c name: Android CHud::m_DisplayScoreTimer
int gLastDisplayScore; // 0xc35560 name: Android CHud::m_LastDisplayScore
int gEnergyLostState; // 0xc35564 name: Android CHud::m_EnergyLostState
int gEnergyLostFadeTimer; // 0xc35568 name: Android CHud::m_EnergyLostFadeTimer
int gEnergyLostTimer; // 0xc3556c name: Android CHud::m_EnergyLostTimer
int gLastTimeEnergyLost; // 0xc35570 name: Android CHud::m_LastTimeEnergyLost
int gVehNameState; // 0xc35578
int gVehNameFade; // 0xc3557c
int gVehNameTime; // 0xc35580
const char* gLastVehicleName; // 0xc35584 name: Android CHud::m_pLastVehicleName
int gHelpFade; // 0xc355a0
int gHelpTime; // 0xc355a4
int gZoneState; // 0xc35a58 name: Android CHud::m_ZoneState
int gZoneNameTimer; // 0xc35a60 name: Android CHud::m_ZoneNameTimer
const char* gLastZoneName; // 0xc362f8 last one; name: Android CHud::m_pLastZoneName
float gHelpBoxWidth = 200.0f; // 0x9409e8 name by behaviour: the help box width (reset to 200)
float gHelpYOff = 150.0f; // 0x9409ec
float gOddJob2OffTimer; // 0xc354c8 name: Android OddJob2OffTimer (hud.cpp)
float gOddJob2XOffset; // 0xc354cc name: Android OddJob2XOffset (hud.cpp)
short gClockFlashFrames; // 0xc354b8 name by behaviour: clock flash frame count (to 50)
short gOddJob2Timer; // 0xc354d0 name: Android OddJob2Timer (hud.cpp)
short gOddJob2On; // 0xc36304 name: Android OddJob2On (hud.cpp)
#define SW gScreenW
#define SH gScreenH
const char* CHud::m_pZoneName; // 0xc35a64 name: Android CHud::m_pZoneName (the zone name being shown)
int CHud::m_ZoneFadeTimer; // 0xc35a5c name: Android CHud::m_ZoneFadeTimer (fade 0..1000)
char gDisplayHud; // 0xabbe20 name: Android CTheScripts::bDisplayHud
float gBigMessageX0; // 0xc354f0 (slide position)
float gBigMessageAlpha0; // 0xc354d4 (alpha)
float gBigMessageAlpha2; // 0xc354dc (text alpha)
float gBigMessageX1; // 0xc354f4 (slide position)
float gBigMessageAlpha1; // 0xc354d8 (alpha)
char gStarsShown; // 0xc36338
char CHud::bDrawingVitalStats; // 0xc36302 name: Android CHud::bDrawingVitalStats (the vital stats window replaces the radar)
char gSubtitleDrawnInCutscene; // 0xc36324 (the subtitle was drawn in a cutscene)
int gDrawCrossHair; // 0xabbe14 (crosshair forced: 2 the textured one); name: Android CTheScripts::bDrawCrossHair
extern "C" void __movsb(unsigned char*, const unsigned char*, size_t);

static CVector* PlaceablePosPtr(CPlaceable* e) {
    return e->m_matrix ? &e->m_matrix->pos : e->m_placement.GetPos();
}
#define PLAYER_VEHICLE (FindPlayerVehicle(-1, false))
static __forceinline void SetBigMessageFont(float sx, float sy, float wrap, unsigned char style, unsigned char colour) {
    FontSetBackground(0, 0);
    FontSetJustify(0);
    FontSetScaleForLanguage((float)(SW / 640.0 * sx), (float)(SH / 448.0 * sy));
    FontSetOrientation(0);
    FontSetProportional(1);
    FontSetCentreSize((float)(SW / 640.0 * wrap));
    FontSetFontStyle(style);
    FontSetEdge(2);
    CRGBA c(0, 0, 0, 0xff);
    FontSetDropColor(c);
    FontSetColor(*gHudColours.GetRGBA(&c, colour));
}
#define SetRectEdges(rc, l, t, r, b) (rc.left = (l), rc.top = (t), rc.right = (r), rc.bottom = (b))
#define ACTIVE_CAM_MODE (gCamera.m_cams[gCamera.m_nActiveCam].GetMode())
static inline int PlayerWeaponType(CPlayerPed* p) {
    CPed* ped = (CPed*)p;
    return ped->m_weapons[ped->m_currentWeaponSlot].type;
}
#define PLAYER_WEAPON_TYPE(p) PlayerWeaponType(p)
#define HUD_FADE_RESET(state, fade, time) \
    switch (state) {                     \
        case 0: fade = 0;                \
        case 1:                          \
        case 3: time = 5; state = 2;     \
    }
#define HUD_FADE_STEP(state, fade, time, ALPHA1, ALPHA)     \
    if (state != 0 && state != 5) {                        \
        switch (state) {                                   \
            case 1:                                        \
                ALPHA1;                                    \
                fade = 1000;                               \
                if (time > 10000.0f) {                     \
                    state = 3;                             \
                    fade = 3000;                           \
                }                                          \
                break;                                     \
            case 2:                                        \
                fade += GetTimeElapsedInMilliseconds();            \
                if (1000.0 < fade) {                       \
                    fade = 1000;                           \
                    state = 1;                             \
                }                                          \
                ALPHA;                                     \
                break;                                     \
            case 3:                                        \
                fade -= GetTimeElapsedInMilliseconds();            \
                if (fade < 0.0f) {                         \
                    fade = 0;                              \
                    state = 0;                             \
                }                                          \
                ALPHA;                                     \
                break;                                     \
        }                                                  \
        time += (int)(__int64)(gTimeStep / 50.0 * 1000.0); \
    }
#define HUD_FADE_CLAMP(alpha) \
    if (0.0f > alpha)        \
        alpha = 0.0f;        \
    if (alpha > 255.0)       \
        alpha = 255.0f;

// name: Android CHud::DrawRadar (entry/exit state check, radar flash)
// 0x5966f0
void DrawRadar() {
    if (gEntryExitState == 1 || gEntryExitState == 2 || gMenu.field_24 == 2 || (gFlashItem == 8 && !(CTimer::m_FrameCounter & 8)))
        return;
    RwRenderStateSet(9, 2);
    RwRenderStateSet(7, 1);
    DrawRadarMap();
    if (gMenu.field_24 != 1) {
        float fh; // Share the slot across both blocks, but reload the height after calls.
        if (PLAYER_VEHICLE && PLAYER_VEHICLE->m_nVehicleSubType == 4 && PLAYER_VEHICLE->m_modelIndex != 0x21b) {
            // For MSVC's stack layout, update the base angle through a reference.
            // A field keeps the corner angle separate from the loop index.
            struct RadarAngle {
                float radians;
                float& Value() { return radians; }
            };
            CMatrix& m1 = PLAYER_VEHICLE->GetMatrixRef();
            CMatrix& m2 = PLAYER_VEHICLE->GetMatrixRef();
            float t = atan2(-m2.right.z, m1.at.z);
            RadarAngle ang;
            ang.Value() = (float)-(double)t;
            ang.Value() -= QUARTER_PI;
            double w = gScreenW / 640.0;
            double rx = w * 94.0 - w * 18.0;
            double cx = w * 50.0 + w * 94.0 * 0.5;
            fh = (float)gScreenH;
            double h = fh / 448.0;
            double ry = h * 76.0 - h * 18.0;
            double cy = fh - h * 104.0 + h * 76.0 * 0.5;
            CVector2D verts[4];
            for (int i = 0; i < 4; i++) {
                RadarAngle a = { i * HALF_PI + ang.radians };
                float s = (float)sin((double)a.radians);
                float k = (float)cos((double)a.radians);
                verts[i].x = (float)((s + k * 0.0f) * rx + cx);
                verts[i].y = (float)((k - s * 0.0f) * ry + cy);
            }
            gFistSprite[4].Func_7580c0(verts[1].x, verts[1].y, verts[0].x, verts[0].y,
                                       verts[2].x, verts[2].y, verts[3].x, verts[3].y,
                                       CRGBA(0xff, 0xff, 0xff, 0xff));
        }
        if (PLAYER_VEHICLE && (PLAYER_VEHICLE->m_nVehicleSubType == 4 || PLAYER_VEHICLE->m_nVehicleSubType == 3) &&
                PLAYER_VEHICLE->m_modelIndex != 0x21b ||
            FindPlayerPed(-1)->GetActiveWeapon().type == 0x2e) {
            double w = gScreenW / 640.0;
            {
                CRect r;
                r.left = (float)(w * 50.0 - w * 20.0);
                r.top = (float)(gScreenH - (gScreenH / 448.0) * 104.0);
                r.right = (float)(w * 50.0 - w * 10.0);
                r.bottom = (float)(gScreenH - (gScreenH / 448.0) * 104.0 + (gScreenH / 448.0) * 76.0);
                DrawRect(r, CRGBA(10, 10, 10, 100));
            }
            float z;
            if (PLAYER_VEHICLE)
                z = PlaceablePosPtr(PLAYER_VEHICLE)->z;
            else
                z = PlaceablePosPtr(FindPlayerPed(-1))->z;
            float bar;
            if (z > 200.0)
                bar = (float)(z / 950.0 * (gScreenH / 448.0 * 76.0));
            else
                bar = (float)(z / 200.0 * (gScreenH / 448.0 * 76.0));
            RwRenderStateSet(1, 0);
            fh = (float)gScreenH;
            // The rectangle uses the full height. Keep the float round trips for the two x87 clamps.
            double height = fh / 448.0 * 76.0;
            float first = (float)height;
            float b1 = first < bar ? first : bar;
            float second = (float)height;
            float b2 = bar > second ? second : bar;
            double h2 = fh / 448.0;

            double w2 = gScreenW / 640.0;
            {
                CRect r;
                r.left = (float)(w2 * 50.0 - w2 * 25.0);
                r.top = (float)(fh - h2 * 104.0 + height - b2);
                r.right = (float)(w2 * 50.0 - 5.0);
                r.bottom = (float)(fh - h2 * 104.0 + height - b1 + 2.0);
                DrawRect(r, CRGBA(200, 200, 200, 200));
            }
        }
        // Mirrored quarters. Each draw reads the screen dimensions again.
#define RADAR_X(v) (gScreenW / 640.0 * (v))
#define RADAR_Y(v) (gScreenH / 448.0 * (v))
        {
            CRect r;
            r.left = (float)(RADAR_X(50.0) - RADAR_X(4.0));
            r.top = (float)((gScreenH - RADAR_Y(104.0)) - RADAR_Y(4.0));
            r.right = (float)(RADAR_X(50.0) + RADAR_X(94.0) * 0.5);
            r.bottom = (float)((gScreenH - RADAR_Y(104.0)) + RADAR_Y(76.0) * 0.5);
            gFistSprite[3].DrawTexturedRect(r, CRGBA(0, 0, 0, 0xff));
        }
        {
            CRect r;
            r.left = (float)(RADAR_X(50.0) + RADAR_X(4.0) + RADAR_X(94.0));
            r.top = (float)((gScreenH - RADAR_Y(104.0)) - RADAR_Y(4.0));
            r.right = (float)(RADAR_X(50.0) + RADAR_X(94.0) * 0.5);
            r.bottom = (float)((gScreenH - RADAR_Y(104.0)) + RADAR_Y(76.0) * 0.5);
            gFistSprite[3].DrawTexturedRect(r, CRGBA(0, 0, 0, 0xff));
        }
        {
            CRect r;
            r.left = (float)(RADAR_X(50.0) - RADAR_X(4.0));
            r.top = (float)(RADAR_Y(4.0) + (gScreenH - RADAR_Y(104.0)) + RADAR_Y(76.0));
            r.right = (float)(RADAR_X(50.0) + RADAR_X(94.0) * 0.5);
            r.bottom = (float)((gScreenH - RADAR_Y(104.0)) + RADAR_Y(76.0) * 0.5);
            gFistSprite[3].DrawTexturedRect(r, CRGBA(0, 0, 0, 0xff));
        }
        {
            CRect r;
            r.left = (float)(RADAR_X(50.0) + RADAR_X(4.0) + RADAR_X(94.0));
            r.top = (float)(RADAR_Y(4.0) + (gScreenH - RADAR_Y(104.0)) + RADAR_Y(76.0));
            r.right = (float)(RADAR_X(50.0) + RADAR_X(94.0) * 0.5);
            r.bottom = (float)((gScreenH - RADAR_Y(104.0)) + RADAR_Y(76.0) * 0.5);
            gFistSprite[3].DrawTexturedRect(r, CRGBA(0, 0, 0, 0xff));
        }
    }
#undef RADAR_Y
#undef RADAR_X
    DrawBlips();
}
#undef PLAYER_VEHICLE

// zone name on the HUD: fades in, holds 3 s, fades out (or into the next name)

// 0x596e00
void DrawAreaName() {
    if (!gHudZoneNameNext)
        return;
    if (gHudZoneNameNext != gLastZoneName) {
        switch (gZoneState) {
            case 0:
                if ((!gPlayerIsOffTheMap && gDisplayHud) || gEntryExitState == 1 || gEntryExitState == 2) {
                    gZoneState = 2;
                    gZoneNameTimer = 0;
                    CHud::m_ZoneFadeTimer = 0;
                    CHud::m_pZoneName = gHudZoneNameNext;
                    if (gVehNameState == 1 || gVehNameState == 2)
                        gVehNameState = 3;
                }
                break;
            case 1:
            case 2:
            case 3:
                gZoneState = 4;
                // fall through
            case 4:
                gZoneNameTimer = 0;
        }
        gLastZoneName = gHudZoneNameNext;
    }
    const char* next = gLastZoneName;
    float alpha = 255.0f;
    if (!gZoneState)
        return;
    switch (gZoneState) {
        case 1:
            CHud::m_ZoneFadeTimer = 1000;
            if ((float)gZoneNameTimer > 3000.0f) {
                gZoneState = 3;
                CHud::m_ZoneFadeTimer = 1000;
            }
            goto draw;
        case 2:
            if (!gCamera.GetFading() && gCamera.GetScreenFadeStatus() != 2)
                CHud::m_ZoneFadeTimer += GetTimeElapsedInMilliseconds();
            if ((double)CHud::m_ZoneFadeTimer > 1000.0) {
                CHud::m_ZoneFadeTimer = 1000;
                gZoneState = 1;
            }
            if (gCamera.GetScreenFadeStatus() == 2) {
                gZoneState = 3;
                CHud::m_ZoneFadeTimer = 1000;
                goto draw;
            }
            break;
        case 3:
            if (!gCamera.GetFading() && gCamera.GetScreenFadeStatus() != 2)
                CHud::m_ZoneFadeTimer -= GetTimeElapsedInMilliseconds();
            if ((float)CHud::m_ZoneFadeTimer < 0.0f) {
                CHud::m_ZoneFadeTimer = 0;
                gZoneState = 0;
            }
            if (gCamera.GetScreenFadeStatus() == 2) {
                CHud::m_ZoneFadeTimer = 1000;
                goto draw;
            }
            break;
        case 4:
            CHud::m_ZoneFadeTimer -= GetTimeElapsedInMilliseconds();
            if ((float)CHud::m_ZoneFadeTimer < 0.0f) {
                CHud::m_ZoneFadeTimer = 0;
                gZoneState = 2;
                CHud::m_pZoneName = next;
            }
            break;
        default:
            goto draw;
    }
    alpha = (float)CHud::m_ZoneFadeTimer / (float)1000.0 * (float)255.0;
draw:
    if (gHudMessage[0] || gBigMessageInUse[1] != 0.0f || gBigMessageInUse[2] != 0.0f) {
        gZoneState = 3;
        return;
    }
    gZoneNameTimer += GetTimeElapsedInMilliseconds();
    FontSetProportional(1);
    FontSetBackground(0, 0);
    FontSetScaleForLanguage((float)SW / (float)640.0 * (float)1.2, (float)gScreenH / (float)448.0 * (float)1.9);
    FontSetEdge(2);
    FontSetOrientation(2);
    FontSetRightJustifyWrap((float)SW / (float)640.0 * (float)180.0);
    int a = (int)alpha;
    FontSetDropColor(CRGBA(0, 0, 0, (unsigned char)a));
    FontSetFontStyle(0);
    CRGBA c;
    if (!gGangWarsActive || !gCurrentZoneInfo || !gCurrentZoneInfo->ZoneColor[0] || !gCurrentZoneInfo->ZoneColor[1] || !gCurrentZoneInfo->ZoneColor[2])
        c = *gHudColours.GetRGB(&c, 3, (unsigned char)a);
    else
        c = CRGBA(gCurrentZoneInfo->ZoneColor[0], gCurrentZoneInfo->ZoneColor[1], gCurrentZoneInfo->ZoneColor[2], (unsigned char)a);
    FontSetColor(c);
    float ky = (float)gScreenH / (float)448.0;
    FontPrintStringFromBottom((float)SW - (float)SW / (float)640.0 * (float)32.0,
                                 ky * (float)76.0 + ((float)gScreenH - ky * (float)104.0), CHud::m_pZoneName);
    FontSetSlant(0.0f);
}

// the vehicle name on the HUD (bottom right): fades in, holds 3 s, fades out (or into the next name)

// 0x597240
void DrawVehicleName() {
    const char* req = gHudVehicleName;
    if (!req) {
        gVehNameState = 0;
        gVehNameTime = 0;
        gVehNameFade = 0;
        gLastVehicleName = 0;
        return;
    }
    if (req != gLastVehicleName) {
        if (gVehNameState) {
            if ((unsigned)(gVehNameState - 1) <= 3) {
                gVehNameState = 4;
                gVehNameTime = 0;
            }
        } else {
            gVehNameState = 2;
            gVehNameTime = 0;
            gVehNameFade = 0;
            gVehicleNameToPrint = req;
            if (gZoneState == 1 || gZoneState == 2)
                gZoneState = 3;
        }
        gLastVehicleName = req;
    }
    if (!gVehNameState)
        return;
    float alpha;
    switch (gVehNameState) {
        case 1:
            if ((float)gVehNameTime > 3000.0f) {
                gVehNameState = 3;
                gVehNameFade = 1000;
            }
            alpha = 255.0f;
            break;
        case 2:
            gVehNameFade += GetTimeElapsedInMilliseconds();
            if (1000.0 < (float)gVehNameFade) {
                gVehNameFade = 1000;
                gVehNameState = 1;
            }
            alpha = (float)(gVehNameFade / 1000.0 * 255.0);
            break;
        case 3:
            gVehNameFade -= GetTimeElapsedInMilliseconds();
            if (gVehNameFade < 0) {
                gVehNameState = 0;
                gVehNameFade = 0;
            }
            alpha = (float)(gVehNameFade / 1000.0 * 255.0);
            break;
        case 4:
            gVehNameFade -= GetTimeElapsedInMilliseconds();
            if (gVehNameFade < 0) {
                gVehNameTime = 0;
                gVehNameState = 2;
                gVehicleNameToPrint = gLastVehicleName;
                gVehNameFade = 0;
            }
            alpha = (float)(gVehNameFade / 1000.0 * 255.0);
            break;
        default:
            alpha = 255.0f;
            break;
    }
    if (gHudMessage[0])
        return;
    gVehNameTime += (int)(__int64)(gTimeStep / 50.0 * 1000.0);
    FontSetProportional(1);
    FontSetBackground(0, 0);
    FontSetScaleForLanguage((float)(SW / 640.0), (float)(gScreenH / 448.0 * 1.5));
    FontSetOrientation(2);
    FontSetRightJustifyWrap(0.0f);
    FontSetFontStyle(2);
    FontSetEdge(2);
    unsigned char a = (unsigned char)(int)alpha;
    CRGBA c;
    FontSetColor(*gHudColours.GetRGB(&c, 1, a));
    FontSetDropColor(CRGBA(0, 0, 0, a));
    if (gDisplayHud)
        PrintString((float)(SW - SW / 640.0 * 32.0), (float)(gScreenH - gScreenH / 448.0 * 104.0),
                    gVehicleNameToPrint);
    FontSetSlant(0.0f);
}

// the on-screen timer and counters (0xc0fd80), right aligned under the money; flashing for 50 frames when they
// start (or a counter flashes); a counter of type 1 is a bar

// 0x597560
void DrawMissionTimers() {
    COnscreenTimer* t = &gOnscreenTimer;
    if (gBigMessage[4][0] && !gHudForceDisplayWithCounters)
        return;
    if (gMsg[0])
        return;
    double h448 = gScreenH / 448.0;
    unsigned char pl = gPlayerIndex;
    float timerY = GetYPosBasedOnHealth(1, GetYPosBasedOnHealth(pl, (float)(h448 * 148.0), 12), 12);
    float counterY = GetYPosBasedOnHealth(1, GetYPosBasedOnHealth(pl, (float)(h448 * 20.0 + h448 * 148.0), 12), 12);
    if (gPlayerInfos[1].m_ped) {
        timerY = (float)(timerY + h448 * 72.0);
        counterY = (float)(counterY + h448 * 72.0);
    }
    FontSetProportional(1);
    FontSetBackground(0, 0);
    FontSetScale((float)(SW / 640.0 * 0.5), (float)(gScreenH / 448.0));
    FontSetOrientation(2);
    FontSetRightJustifyWrap(0.0f);
    FontSetFontStyle(2);
    FontSetWrapx((float)(SW / 640.0 * 640.0));
    FontSetEdge(2);
    FontSetDropColor(CRGBA(0, 0, 0, 0xff));
    char shown = t->m_Clock.m_bEnabled;
    if (gPlayerInfos[1].m_ped && !shown)
        gClockShownLastFrame = 0;
    for (int i = 0; i < 4; i++)
        if (!t->m_aCounters[i].m_bEnabled)
            gCounterOnLastFrame[i] = 0;
    if (t->m_bDisplay != 1)
        return;
    unsigned short buf[0x80];
    if (shown == 1) {
        if (!gClockShownLastFrame)
            gClockFlashFrames = 1;
        gClockShownLastFrame = 1;
        if (gClockFlashFrames) {
            gClockFlashFrames++;
            if (gClockFlashFrames > 50)
                gClockFlashFrames = 0;
        }
        CRGBA c;
        FontSetColor(*gHudColours.GetRGBA(&c, 4));
        if ((CTimer::m_FrameCounter & 4) || !gClockFlashFrames) {
            GxtStrcpy(t->m_Clock.m_szDisplayedText, (char*)buf);
            PrintString((float)(SW - SW / 640.0 * 32.0), timerY, (const char*)buf);
            if (t->m_Clock.m_szDescriptionTextKey[0])
                PrintString((float)(SW - SW / 640.0 * 32.0 - SW / 640.0 * 90.0), timerY, gText.Get(t->m_Clock.m_szDescriptionTextKey));
        }
    } else {
        counterY = GetYPosBasedOnHealth(pl, (float)(h448 * 148.0), 12);
        if (!((float)gPlayerInfos[1].m_nMaxHealth >= 101.0))
            counterY = (float)(counterY - h448 * 12.0);
        if (gPlayerInfos[1].m_ped)
            counterY = (float)(counterY + h448 * 72.0);
    }
    for (int i = 0; i < 4; i++) {
        COnscreenCounterEntry* c = &t->m_aCounters[i];
        if (c->m_bEnabled != 1)
            continue;
        if (!gCounterOnLastFrame[i] && c->m_bFlashWhenFirstDisplayed == 1)
            gCounterFlashFrames[i] = 1;
        gCounterOnLastFrame[i] = 1;
        if (gCounterFlashFrames[i]) {
            gCounterFlashFrames[i]++;
            if (gCounterFlashFrames[i] > 50)
                gCounterFlashFrames[i] = 0;
        }
        if (!(CTimer::m_FrameCounter & 4) && gCounterFlashFrames[i])
            continue;
        CRGBA col;
        FontSetColor(*gHudColours.GetRGBA(&col, c->m_nColourId));
        double hh = gScreenH / 448.0;
        float y = (float)(hh * (20.0 * hh * i) + counterY);
        if ((short)c->m_nType != 1) {
            GxtStrcpy(c->m_szDisplayedText, (char*)buf);
            PrintString((float)(SW - SW / 640.0 * 32.0), y, (const char*)buf);
        } else {
            short v = (short)atoi(c->m_szDisplayedText);
            CRGBA bg(0, 0, 0, 0);
            CRGBA fg;
            gHudColours.GetRGBA(&fg, c->m_nColourId);
            double ww = (float)SW / 640.0;
            DrawBarChart((float)(SW - ww * 32.0 - ww * 61.0), (float)(hh * 6.0 + y), (unsigned short)(int)(ww * 61.0),
                             (unsigned char)(int)(hh * 9.0), (float)(v / 100.0 * 100.0), 0, 0, 1, fg, bg);
        }
        if (c->m_szDescriptionTextKey[0])
            PrintString((float)(SW - SW / 640.0 * 32.0 - SW / 640.0 * 90.0), y, gText.Get(c->m_szDescriptionTextKey));
    }
}

// the help box (top left): a new text fades in (with the help sound), shows (lines + 3) s (3 s when quick;
// kept while permanent), fades out or into the next; with a stat id the stat name, a +/- bar and the text

// name: Android CHud::DrawHelpText (same slot in CHud::Draw order)
// 0x597b40
void DrawHelpText() {
    if (!gHelpMessage[0]) {
        gHelpState = 0;
        goto empty;
    }
    float kx = (float)(SW / 640.0);
    if (!GxtStrncmp(gHelpMessage, gLastHelpMessage, 0x190)) {
        switch (gHelpState) {
            case 0:
                gHelpState = 2;
                gHelpTime = 0;
                gHelpFade = 0;
                GxtStrncpy(gHelpMessageToPrint, gHelpMessage, 0x190);
                FontSetOrientation(1);
                FontSetJustify(0);
                FontSetWrapx((float)(SW / 640.0 * 34.0 + SW / 640.0 * 200.0 - SW / 640.0 * 4.0));
                FontSetFontStyle(1);
                FontSetBackground(1, 1);
                FontSetDropShadowPosition(0);
                gHelpLines = (float)(FontGetNumberLines((float)(SW / 640.0 * 34.0),
                                                           (float)(gScreenH / 448.0 * 28.0),
                                                           gHelpMessageToPrint) +
                                     3);
                FontSetWrapx((float)SW);
                AudioEngine.ReportFrontendAudioEvent(0x20, 0.0f, 1.0f);
                break;
            case 1:
            case 2:
            case 3:
            case 4:
                gHelpTime = 5;
                gHelpState = 4;
                break;
        }
        GxtStrncpy(gLastHelpMessage, gHelpMessage, 0x190);
    }
    float alpha = 200.0f;
    if (!gHelpState)
        return;
    switch (gHelpState) {
        case 1:
            alpha = 200.0f;
            gHelpFade = 600;
            if (!gHelpMessagePermanent) {
                float t = (float)gHelpTime;
                if (gHelpLines * 1000.0 < t || (gHelpMessageQuick && t > 3000.0f)) {
                    gHelpState = 3;
                    gHelpFade = 600;
                }
            }
            break;
        case 2:
            if (gCamera.m_WideScreenOn)
                break;
            gHelpFade += GetTimeElapsedInMilliseconds() * 2;
            if ((float)gHelpFade > 0.0f) {
                gHelpState = 1;
                gHelpFade = 0;
            }
            alpha = (float)((float)gHelpFade / 1000.0 * 200.0);
            break;
        case 3:
            gHelpFade -= GetTimeElapsedInMilliseconds() * 2;
            if ((float)gHelpFade < 0.0f || gCamera.m_WideScreenOn) {
                gHelpState = 0;
                gHelpFade = 0;
            }
            alpha = (float)((float)gHelpFade / 1000.0 * 200.0);
            break;
        case 4:
            gHelpFade -= GetTimeElapsedInMilliseconds() * 2;
            if ((float)gHelpFade < 0.0f) {
                GxtStrncpy(gHelpMessageToPrint, gLastHelpMessage, 0x190);
                gHelpFade = 0;
                gHelpState = 2;
            }
            alpha = (float)((float)gHelpFade / 1000.0 * 200.0);
            break;
    }
    if (gCutsceneRunning)
        return;
    gHelpTime += (int)(__int64)(gTimeStep / 50.0 * 1000.0);
    FontSetAlphaFade(alpha);
    FontSetProportional(1);
    FontSetScaleForLanguage((float)(SW / 640.0 * 0.5199999809265137), (float)(gScreenH / 448.0 * 1.100000023841858));
    unsigned short stat = (unsigned short)gHelpMessageStatId;
    CRGBA c;
    if (!stat) {
        if (gBigMessage[0][0] || gBigMessage[4][0] || gMsg[0])
            goto done;
        FontSetOrientation(1);
        FontSetJustify(0);
        if (gHelpBoxWidth * kx == 200.0 * kx)
            FontSetWrapx((float)(kx * 34.0 + 200.0 * kx - kx * 4.0));
        else
            FontSetWrapx((float)((gHelpBoxWidth - 4.0) * kx + kx * 34.0));
        FontSetFontStyle(1);
        FontSetBackground(1, 1);
        FontSetDropShadowPosition(0);
        FontSetBackgroundColor(CRGBA(0, 0, 0, (unsigned char)(int)alpha));
        FontSetColor(*gHudColours.GetRGBA(&c, 4));
        unsigned char off = 0;
        if (gCamera.m_WideScreenOn && !gMenu.m_bWidescreenOn)
            off = 0x38;
        double kh = gScreenH / 448.0;
        PrintString((float)(SW / 640.0 * 34.0),
                    (float)(((float)(off + 150) - gHelpYOff) * 0.6000000238418579 * kh + kh * 28.0),
                    gHelpMessageToPrint);
        FontSetWrapx((float)SW);
    } else {
        if (gCamera.m_WideScreenOn)
            goto done;
        if (stat < 10)
            sprintf(gStatNameBuf, "STAT00%d", stat);
        else if (stat < 100)
            sprintf(gStatNameBuf, "STAT0%d", stat);
        else
            sprintf(gStatNameBuf, "STAT%d", stat);
        FontSetOrientation(1);
        FontSetJustify(0);
        FontSetWrapx((float)SW);
        FontSetFontStyle(1);
        FontSetBackground(1, 1);
        FontSetDropShadowPosition(0);
        unsigned char a = (unsigned char)(int)alpha;
        FontSetBackgroundColor(CRGBA(0, 0, 0, a));
        FontSetColor(*gHudColours.GetRGBA(&c, 4));
        double k = SW / 640.0;
        float tw = FontGetStringWidth(gText.Get(gStatNameBuf), 1, 0);
        float barX = (float)(tw + k * 34.0 + k * 10.0);
        FontSetWrapx((float)(k * 75.0 + barX));
        double kh = gScreenH / 448.0;
        PrintString((float)(SW / 640.0 * 34.0), (float)((150.0 - gHelpYOff) * 0.6000000238418579 * kh + kh * 28.0),
                    gText.Get(gStatNameBuf));
        GxtStrcpy("+", gGxtBuf);
        float v;
        if ((unsigned short)gHelpMessageStatId != 0x150)
            v = GetStatValue((unsigned short)gHelpMessageStatId);
        else {
            int g = FindPlayerPed(-1)->m_playerData->m_nPlayerGroup;
            v = (float)gPedGroups[g].membership.CountFollowers();
        }
        float maxv = (float)(unsigned short)gHelpMessageStatMax;
        float r = (float)(gHelpMessageStatValue / maxv * 100.0);
        if (!(r > 3.0f))
            r = 3.0f;
        float p = (float)(v / maxv * 100.0);
        if (!(p > 2.0f))
            p = 2.0f;
        CRGBA bg, fg;
        bg = *gHudColours.GetRGB(&bg, gHelpMessageToPrint[0] == gGxtBuf[0] ? 1 : 0, a);
        fg = *gHudColours.GetRGB(&fg, 4, a);
        kh = gScreenH / 448.0;
        DrawBarChart(barX, (float)((155.0 - gHelpYOff) * 0.6000000238418579 + kh * 28.0),
                         (unsigned short)(int)(SW / 640.0 * 62.0), (unsigned char)(int)(kh * 12.0), p, (signed char)(int)r,
                         0, 0, fg, bg);
        PrintString((float)(SW / 640.0 * 65.0 + barX),
                    (float)((150.0 - gHelpYOff) * 0.6000000238418579 * kh + kh * 28.0), gHelpMessageToPrint);
        FontSetWrapx((float)SW);
    }
done:
    FontSetAlphaFade(255.0f);
    return;
empty:
    return;
}
// the script's text lines (0x60 of 0x44 bytes at 0xb08d40, CTheScripts' intro texts) of this pass (before /
// after the fade): scale +0, colour +8, justify +0xc, centre +0xd, background +0xe, wrap +0x10, centre size
// +0x14, background colour +0x18, proportional +0x1c, drop colour +0x1d, shadow +0x21, edge +0x22, pass +0x23,
// right +0x24, font +0x28, x / y (640x448) +0x2c, key +0x34, numbers +0x3c / +0x40

// 0x5985a0
void DrawScriptText(int beforeFade) {
    DrawScriptSprites((char)beforeFade);
    tScriptText* p = &IntroTextLines[0];
    for (int n = 0x60; n != 0; n--, p++) {
        tScriptText* l = p;
        if (!l->GXTKey[0] || (char)l->IsDrawBeforeFade != (char)beforeFade)
            continue;
        FontSetScale((float)(l->Scale[0] * (gScreenW / 640.0)), (float)(gScreenH / 448.0 * l->Scale[1] * 0.5));
        FontSetColor(*(CRGBA*)l->Color);
        FontSetJustify(l->Justify);
        FontSetOrientation(l->HasRightJustify ? 2 : l->IsCentered ? 0
                                                           : 1);
        FontSetWrapx((float)(gScreenW / 640.0 * l->WrapX));
        FontSetCentreSize((float)(gScreenW / 640.0 * l->CentreSize));
        FontSetBackground(l->HasBg, 0);
        FontSetBackgroundColor(*(CRGBA*)l->BgColor);
        FontSetProportional(l->IsProportional);
        FontSetDropColor(*(CRGBA*)l->DropShadowColor);
        if (l->TextEdge)
            FontSetEdge(l->TextEdge);
        else
            FontSetDropShadowPosition(l->DropShadow);
        FontSetFontStyle(l->FontStyle);
        const char* t = gText.Get(l->GXTKey);
        char buf[0x190];
        InsertNumbers(t, l->NumberToInsert1, l->NumberToInsert2, -1, -1, -1, -1, buf);
        ExpandKeyTokens(buf);
        float y = (float)(gScreenH - (448.0 - l->Pos[1]) * (gScreenH / 448.0));
        float x = (float)(gScreenW - (640.0 - l->Pos[0]) * (gScreenW / 640.0));
        PrintString(x, y, buf);
        FontSetEdge(0);
    }
}

// the subtitle (0xc36168): grey on black-shadowed font 1, centred; in cutscenes (0xbfc485) wide near the
// bottom, else above the radar row (narrower with 0xc36302) or at the script-set position; a subtitle shown
// in a cutscene is cleared once it ends

// 0x598790
void DrawSubtitles() {
    if (!gHudMessage[0])
        return;
    if (gBigMessage[2][0] && !(char)CGameLogic::IsCoopGameGoingOn())
        return;
    if (gVehNameState)
        gVehNameState = 3;
    if (gZoneState)
        gZoneState = 3;
    FontSetBackground(0, 0);
    FontSetBackgroundColor(CRGBA(0, 0, 0, 0x80));
    FontSetOrientation(0);
    FontSetProportional(1);
    FontSetDropShadowPosition(0);
    FontSetFontStyle(1);
    FontSetColor(CRGBA(0xe1, 0xe1, 0xe1, 0xff));
    FontSetDropShadowPosition(2);
    FontSetDropColor(CRGBA(0, 0, 0, 0xff));
    float x, y;
    if (gCamera.m_WideScreenOn) {
        gSubtitleDrawnInCutscene = 1;
        if (!gMenu.m_bShowSubtitles && gCutsceneRunning)
            goto done; // the original shares the last FontSetDropShadowPosition(0) call with the normal path
        FontSetCentreSize((float)gScreenW - (float)gScreenW / 640.0 * 60.0);
        FontSetScale((float)gScreenW / 640.0 * (float)0.44999998807907104, (float)gScreenH / 448.0 * (float)0.8999999761581421);
        y = (float)gScreenH - (float)gScreenH / 448.0 * (float)80.0;
        x = (float)(gScreenW / 2);
    } else {
        if (gSubtitleDrawnInCutscene)
            gHudMessage[0] = 0;
        gSubtitleDrawnInCutscene = 0;
        FontSetScaleForLanguage((float)gScreenW / 640.0 * (float)0.44999998807907104, (float)gScreenH / 448.0 * (float)0.8999999761581421);
        float ky = (float)gScreenH / 448.0;
        float kx = (float)gScreenW / 640.0;
        if (gUseMessageFormatting) {
            FontSetCentreSize((float)gMessageWidth * kx);
            y = (float)gScreenH - (float)105.0 * ky - (ky + ky);
            x = (float)gMessageCentre * kx;
        } else {
            float left = kx * (float)140.0 + (float)8.0 * kx;
            float span = (float)gScreenW - kx * (float)20.0 - (float)8.0 * kx - left;
            y = (float)gScreenH - ky * (float)105.0 - (ky + ky);
            if (!CHud::bDrawingVitalStats) {
                FontSetCentreSize(span);
                x = span * (float)0.5 + left;
            } else {
                FontSetScaleForLanguage(kx * (float)0.44999998807907104 * (float)0.800000011920929, ky * (float)0.8999999761581421);
                FontSetCentreSize(span * (float)0.800000011920929);
                x = kx * (float)40.0 + span * (float)0.5 + left;
            }
        }
    }
    PrintString(x, y, gHudMessage);
done:
    FontSetDropShadowPosition(0);
}

// the slot 0 text (0xc35de8) at the screen centre (10 of 448 above the middle; 25 lower with a slot 2 / 4
// text, 15 higher when it takes several lines): placed on its first frame, then it slides / fades in,
// holds 120 frames and fades out

// 0x598c10
void DrawSuccessFailedMessage() {
    static float y = (float)(gScreenH / 2) - (float)gScreenH / 448.0 * 10.0; // 0xc36328 (guard bit 0 at 0xc3632c)
    if (!gBigMessage[0][0]) {
        gBigMessageInUse[0] = 0.0f;
        return;
    }
    float k = (float)(gScreenH / 448.0);
    if (gBigMessageInUse[0] == 0.0f) {
        gBigMessageX0 = -60.0f;
        gBigMessageInUse[0] = 1.0f;
        gBigMessageAlpha0 = 0.0f;
        if (gBigMessage[3][0] || gBigMessage[5][0])
            y = (float)((float)(gScreenH / 2) - k * 10.0 + k * 25.0);
        else if (gBigMessage[2][0])
            y = (float)((float)(gScreenH / 2) - k * 10.0);
        else if (FontGetNumberLines((float)(SW / 2), (float)((float)(gScreenH / 2) - k * 10.0), gBigMessage[0]) > 1)
            y = (float)((float)(gScreenH / 2) - k * 10.0 - k * 15.0);
        else
            y = (float)((float)(gScreenH / 2) - k * 10.0);
        return;
    }
    FontSetBackground(0, 0);
    FontSetScale((float)(SW / 640.0 * 1.3), (float)(gScreenH / 448.0 * 1.8));
    FontSetProportional(1);
    FontSetJustify(0);
    FontSetOrientation(0);
    FontSetCentreSize((float)(SW / 640.0 * 590.0));
    FontSetFontStyle(3);
    FontSetEdge(2);
    FontSetDropColor(CRGBA(0, 0, 0, (unsigned char)(int)gBigMessageAlpha0));
    CRGBA c;
    FontSetColor(*gHudColours.GetRGB(&c, 6, (unsigned char)(int)gBigMessageAlpha0));
    int w = SW;
    if ((float)(w - 20) > gBigMessageX0) {
        float d = (float)((float)(unsigned)(int)(gTimeStep / 50.0 * 1000.0) * 0.30000001192092896);
        gBigMessageX0 = gBigMessageX0 + d;
        gBigMessageAlpha0 = d + gBigMessageAlpha0;
        if (gBigMessageAlpha0 > 255.0)
            gBigMessageAlpha0 = 255.0f;
    } else {
        gBigMessageInUse[0] = gTimeStep + gBigMessageInUse[0];
        if (!(gBigMessageInUse[0] < 120.0)) {
            gBigMessageInUse[0] = 120.0f;
            gBigMessageAlpha0 = (float)(gBigMessageAlpha0 - (float)GetTimeElapsedInMilliseconds() * 0.30000001192092896);
        }
        if (!(0.0f < gBigMessageAlpha0)) {
            gBigMessageAlpha0 = 0.0f;
            gBigMessage[0][0] = 0;
        }
    }
    PrintString((float)(w / 2), y, gBigMessage[0]);
}

// the slot 2 text (0xc35ee8) fading in at the screen centre, 30 (of 448) above the middle

// 0x599020
void DrawBustedWastedMessage() {
    if (gBigMessage[2][0]) {
        static float y = (float)(gScreenH / 2) - (float)gScreenH / 448.0 * 30.0; // 0xc36330 (guard bit 0 at 0xc36334)
        if (gBigMessageInUse[2] == 0.0f) {
            gBigMessageInUse[2] = 1.0f;
            gBigMessageAlpha2 = 0.0f;
            if (gVehNameState)
                gVehNameState = 0;
            if (gZoneState)
                gZoneState = 0;
            // the original computes y twice here (gBigMessage picks which copy); the copies are identical
            if (gBigMessage[0][0]) {
                y = (float)(gScreenH / 2) - (float)gScreenH / 448.0 * 30.0;
                return;
            }
            y = (float)(gScreenH / 2) - (float)gScreenH / 448.0 * 30.0;
            return;
        }
        gBigMessageAlpha2 += (float)(unsigned)(gTimeStep / 50.0 * 1000.0) * (double)0.4f;
        if (gBigMessageAlpha2 > 255.0)
            gBigMessageAlpha2 = 255.0f;
        FontSetBackground(0, 0);
        FontSetScale((float)(SW / 640.0 * 2.1f), (float)(gScreenH / 448.0 * 2.1f));
        FontSetProportional(1);
        FontSetJustify(0);
        FontSetOrientation(0);
        FontSetFontStyle(0);
        FontSetEdge(3);
        FontSetDropColor(CRGBA(0, 0, 0, (unsigned char)gBigMessageAlpha2));
        {
            unsigned int c; // GetRGB fills the four colour bytes
            FontSetColor(*gHudColours.GetRGB((CRGBA*)&c, 4, (unsigned char)gBigMessageAlpha2));
        }
        FontPrintStringFromBottom((float)(SW / 2), y, gBigMessage[2]);
        return;
    }
    gBigMessageInUse[2] = 0.0f;
}

// big messages (the per-style texts at 0xc35e68): style 3 in the pass a == 0xabb8f6 (unless style 0 shows),
// then in the after-fade pass styles 5 and 2, and style 4 once its timer 0xc354c8 has run out, sliding
// through the states 0xc36304 (offset 0xc354cc)

// 0x5992a0
void DrawOddJobMessage(int beforeFade) {
    char before = (char)beforeFade;
    if (before == gDrawOddJobTitleBeforeFade && !gBigMessage[1][0] && gBigMessage[4][0]) {
        SetBigMessageFont(0.6f, 1.35f, 350.0f, 2, 6);
        FontPrintStringFromBottom((float)(SW / 2), (float)(SH / 448.0 * 140.0), gBigMessage[4]);
    }
    if (!before)
        return;
    if (gBigMessage[6][0]) {
        SetBigMessageFont(1.0f, 1.8f, 500.0f, 3, 3);
        PrintString((float)(SW / 2), (float)(SH / 448.0 * 60.0), gBigMessage[6]);
    }
    if (gBigMessage[3][0]) {
        SetBigMessageFont(0.6f, 1.35f, 500.0f, 2, 6);
        PrintString((float)(SW / 2), (float)(SH / 448.0 * 155.0), gBigMessage[3]);
    }
    if (gOddJob2OffTimer > 0.0f)
        gOddJob2OffTimer = gOddJob2OffTimer - (float)(unsigned)(int)(gTimeStep / 50.0 * 1000.0);
    if (!gBigMessage[5][0] || gOddJob2OffTimer > 0.0f)
        return;
    switch (gOddJob2On) {
        case 0:
            gOddJob2XOffset = 380.0f;
            gOddJob2On = 1;
            break;
        case 1:
            if (gOddJob2XOffset > 2.0f) {
                float d = (float)(gOddJob2XOffset / 6.0);
                if (40.0f < d)
                    d = 40.0f;
                gOddJob2XOffset = gOddJob2XOffset - d;
            } else {
                gOddJob2On = 2;
                gOddJob2Timer = 0;
            }
            break;
        case 2:
            gOddJob2Timer += (short)GetTimeElapsedInMilliseconds();
            if (gOddJob2Timer > 1500)
                gOddJob2On = 3;
            break;
        case 3: {
            float d = (float)(gOddJob2XOffset / 5.0);
            if (!(d >= 30.0))
                d = 30.0f;
            gOddJob2XOffset = gOddJob2XOffset - d;
            if (-380.0f > gOddJob2XOffset) {
                gOddJob2OffTimer = 5000.0f;
                gOddJob2On = 0;
            }
            break;
        }
    }
    if (gBigMessage[1][0])
        return;
    FontSetBackground(0, 0);
    FontSetScaleForLanguage((float)(SW / 640.0 * 0.6000000238418579), (float)(SH / 448.0 * 1.350000023841858));
    FontSetOrientation(0);
    FontSetProportional(1);
    FontSetCentreSize((float)(SW / 640.0 * 500.0));
    FontSetFontStyle(2);
    FontSetEdge(2);
    CRGBA c(0, 0, 0, 0xff);
    FontSetDropColor(c);
    FontSetColor(*gHudColours.GetRGBA(&c, 4));
    PrintString((float)(SW / 2), (float)(SH / 448.0 * 217.0), gBigMessage[5]);
}

// the text at 0xc35e68, bottom right: on its first frame the help box is cleared; it slides in from -60,
// shows 120 frames (0xc35510 counts the time step), then fades by the frame time and ends

// 0x5998d0
void DrawMissionTitle() {
    if (gBigMessage[1][0]) {
        if (gBigMessageInUse[1] == 0.0f) {
            gBigMessageX1 = -60.0f;
            gZoneState = 0;
            gBigMessageInUse[1] = 1.0f;
            CHud::m_ZoneFadeTimer = 0;
            SetHelpMessage(0, 1, 0, 0);
            return;
        }
        FontSetBackground(0, 0);
        FontSetProportional(1);
        FontSetRightJustifyWrap(0.0f);
        FontSetOrientation(2);
        FontSetFontStyle(3);
        FontSetScaleForLanguage((float)(SW / 640.0 * 0.949999988079071), (float)(gScreenH / 448.0 * 1.2999999523162842));
        if (gBigMessageX1 < (float)(SW - 20)) {
            gBigMessageX1 = (float)((float)(unsigned)(gTimeStep / 50.0 * 1000.0) * 0.30000001192092896 + gBigMessageX1);
            gBigMessageAlpha1 = 255.0f;
        } else {
            gBigMessageInUse[1] = gTimeStep + gBigMessageInUse[1];
            if (gBigMessageInUse[1] >= 120.0) {
                gBigMessageInUse[1] = 120.0f;
                gBigMessageAlpha1 = (gBigMessageAlpha1 - (float)GetTimeElapsedInMilliseconds());
            }
            if (gBigMessageAlpha1 <= 0.0f) {
                gBigMessageAlpha1 = 0.0f;
                gBigMessage[1][0] = 0;
                gBigMessageInUse[1] = 0.0f;
            }
        }
        FontSetEdge(2);
        FontSetDropColor(CRGBA(0, 0, 0, (unsigned char)gBigMessageAlpha1));
        {
            unsigned int c; // uninitialised out-param of GetRGB (sic: no ctor in the original)
            FontSetColor(*gHudColours.GetRGB((CRGBA*)&c, 6, (unsigned char)gBigMessageAlpha1));
        }
        FontPrintStringFromBottom((float)(SW - SW / 640.0 * 20.0),
                                     (float)(gScreenH - gScreenH / 448.0 * 115.0), gBigMessage[1]);
        FontSetEdge(0);
    } else {
        gBigMessageInUse[1] = 0.0f;
    }
}

// HUD-layer draw (skipped while 0xc0fd3a is set)

// 0x599b80
void DrawAfterFade() {
    RwRenderStateSet(9, 1);
    RwRenderStateSet(2, 3);
    RwRenderStateSet(0xc, 0);
    if (gUserPause || gReplayMode == 1 || gTakePhoto)
        return;
    if ((!FindPlayerVehicle(-1, false) || (FindPlayerVehicle(-1, false)->m_nVehicleSubType != 4 &&
                                     FindPlayerVehicle(-1, false)->m_nVehicleSubType != 3)) &&
        !gCutsceneProcessing && !gMenu.InOptionsMenu && !gCamera.m_WideScreenOn && !gHudDontDisplayAreaName)
        DrawAreaName();
    if (!gBigMessage[0][0])
        DrawScriptText(0);
    if (!gDrawSubtitlesBeforeFade)
        DrawSubtitles();
    DrawMissionTitle();
    DrawOddJobMessage(0);
}

// the weapon icon (top right): the weapon model's "ICON" texture, or the fist sprite (with the given alpha)

// 0x599ee0
void DrawWeaponIcon(CPed* ped, int x, int y, float alpha) {
    RwRenderStateSet(9, 2);
    int model = GetWeaponInfo(ped->m_weapons[ped->m_currentWeaponSlot].type, 1)->model;
    if (model > 0) {
        CBaseModelInfo* mi = gModelInfos[model];
        int txd = mi->m_nTxdIndex;
        CTxdDef* slot = gTxdPool->flags[txd].free ? 0 : &gTxdPool->objects[txd];
        void* dict = slot->txd;
        if (dict) {
            char** tex = (char**)FindTextureByKey(dict, AppendKey(mi->m_nKey, "ICON"));
            if (tex) {
                RwRenderStateSet(6, 0);
                RwRenderStateSet(1, (intptr_t)*tex);
                float z = CDraw::GetNearClipZ();
                float h = SH / 448.0 * 58.0 * 0.5;
                float w = SW / 640.0 * 47.0 * 0.5;
                DrawSprite(w + x, h + y, z + 1.0f, w, h, 0xff, 0xff, 0xff, 0xff, 1.0f / (z + 1.0f), 0xff, 0, 0);
                RwRenderStateSet(8, 0);
            }
        }
    } else {
        CRect rc;
        float fx = x, fy = y;
        rc.left = fx;
        rc.top = fy;
        rc.right = SW / 640.0 * 47.0 + fx;
        rc.bottom = SH / 448.0 * 58.0 + fy;
        gFistSprite[0].DrawTexturedRect(rc, CRGBA(0xff, 0xff, 0xff, (unsigned char)alpha));
    }
}

// the wanted stars (top right): the 6 stars fade in when the level changes, hold 10 s and fade out; a star of
// the level flashes during the 2 s after the last crime; stars above it flash in the "chaos" colour (up to
// +0x30) or show as a faint outline

// name: Android CWidgetPlayerInfo::DrawWanted
// 0x59a0f0
void DrawWanted() {
    int level = FindPlayerWanted(-1)->m_WantedLevel;
    int chaos = FindPlayerWanted(-1)->m_WantedLevelBeforeParole;
    float alpha = 255.0f;
    int time = gWantedTimer, fade = gWantedFadeTimer, state = gWantedState;
    bool changed = gLastWanted != level;
    if (changed) {
        if (state == 0)
            fade = 0;
        if (state == 0 || state == 1 || state == 3) {
            time = 5;
            state = 2;
        }
    }
    if (state != 0 && state != 5) {
        switch (state) {
            case 1:
                alpha = 255.0f;
                fade = 1000;
                if ((float)time > 10000.0f) {
                    state = 3;
                    fade = 3000;
                }
                break;
            case 2:
                fade += GetTimeElapsedInMilliseconds();
                if (1000.0 < (float)fade) {
                    fade = 1000;
                    state = 1;
                }
                alpha = (float)(fade / 1000.0 * 255.0);
                break;
            case 3:
                fade -= GetTimeElapsedInMilliseconds();
                if (!((float)fade >= 0.0f)) {
                    fade = 0;
                    state = 0;
                }
                alpha = (float)(fade / 1000.0 * 255.0);
                break;
        }
        time += (int)(__int64)(gTimeStep / 50.0 * 1000.0);
    }
    gWantedState = state;
    gWantedTimer = time;
    gWantedFadeTimer = fade;
    if (!(0.0f <= alpha))
        alpha = 0.0f;
    if (!(alpha <= 255.0))
        alpha = 255.0f;
    if (changed) {
        gLastWanted = level;
        gStarsShown = 0;
    } else {
        gStarsShown = 1;
    }
    if (!state)
        return;
    double w640 = SW / 640.0, h448 = SH / 448.0;
    FontSetBackground(0, 0);
    FontSetScale((float)(w640 * 0.6050000190734863), (float)(h448 * 1.2100000381469727));
    FontSetOrientation(2);
    FontSetProportional(1);
    FontSetFontStyle(0);
    unsigned short star[2] = {0x5d, 0};
    unsigned short buf[10];
    GxtStrcpy((const char*)star, (char*)buf);
    float x = (float)(SW - w640 * 29.0);
    if (!(level > 0 && gStarsShown) && chaos <= 0)
        return;
    unsigned char a = (unsigned char)(int)alpha;
    for (int i = 0; i < 6; i++) {
        FontSetEdge(1);
        FontSetDropColor(CRGBA(0, 0, 0, a));
        FontSetScale((float)(SW / 640.0 * 0.6050000190734863), (float)(SH / 448.0 * 1.2100000381469727));
        if (i < level) {
            if (gTimeMs > FindPlayerWanted(-1)->m_LastTimeWantedLevelChanged + 2000 || (CTimer::m_FrameCounter & 4)) {
                CRGBA c;
                FontSetColor(*gHudColours.GetRGB(&c, 6, a));
                double hh = SH / 448.0;
                float y = (float)(114.0 * hh);
                if (!((float)gPlayerInfos[gPlayerIndex].m_nMaxHealth >= 101.0))
                    y = (float)(y - hh * 12.0);
                PrintString(x, y, (const char*)buf);
            }
        } else if (i < chaos && (CTimer::m_FrameCounter & 4)) {
            const unsigned char* gold = (const unsigned char*)&gHudColours.m_colours[6];
            FontSetColor(CRGBA((unsigned char)(int)(gold[0] * 0.800000011920929),
                               (unsigned char)(int)(gold[1] * 0.800000011920929),
                               (unsigned char)(int)(gold[2] * 0.800000011920929), a));
            PrintString(x, GetYPosBasedOnHealth(gPlayerIndex, (float)(SH / 448.0 * 114.0), 12), (const char*)buf);
        } else {
            FontSetEdge(0);
            FontSetColor(CRGBA(0, 0, 0, (unsigned char)(int)(alpha * 0.699999988079071)));
            FontSetScale((float)(SW / 640.0 * 0.6050000190734863 * 1.2000000476837158),
                         (float)(SH / 448.0 * 1.2100000381469727 * 1.2000000476837158));
            double hh = SH / 448.0;
            float y = (float)(GetYPosBasedOnHealth(gPlayerIndex, (float)(hh * 114.0), 12) - (hh + hh));
            PrintString(x, y, (const char*)buf);
        }
        x = (float)(x - SW / 640.0 * 18.0);
    }
    FontSetEdge(0);
}

// the crosshair: the sniper scope (4 mirrored quarters of sprite 0xc36310 around the scope centre), the
// weapon model's "CROSSHAIR" texture or the default one at the screen centre, or the plain 4-quarter ring

// name: Android CHud::DrawCrossHairs (first part drawn by CHud::Draw)
// 0x59a7f0
void DrawCrossHairs() {
    CPlayerPed* ped = gPlayerInfos[gPlayerIndex].m_ped;
    short mode = ACTIVE_CAM_MODE;
    bool show = false;
    bool scope = false;
    if (mode == 7 || mode == 0x10 || mode == 8 || mode == 0x33 || mode == 0x22 || mode == 0x2d || mode == 0x2e) {
        if (mode == 0x10 && FindPlayerVehicle(-1, false) &&
            (FindPlayerVehicle(-1, false)->m_modelIndex == 0x208 ||
             FindPlayerVehicle(-1, false)->m_modelIndex == 0x1a9))
            show = true;
        if (ACTIVE_CAM_MODE != 0x10 && ped && !ped->m_weapons[ped->m_currentWeaponSlot].IsTypeMelee())
            show = true;
    }
    mode = ACTIVE_CAM_MODE;
    if (mode == 0x2a || mode == 0x28 || mode == 0x34 || mode == 0x27)
        scope = true;
    if (!ped->m_pTargetedObject && (ped->m_playerData->m_nPlayerFlags & 8) &&
        (!ped->m_intelligence->GetTaskUseGun() ||
         !((CTaskSimpleUseGun*)ped->m_intelligence->GetTaskUseGun())->field_e)) {
        short m = ACTIVE_CAM_MODE;
        if ((m == 0x35 || m == 0x37 || m == 0x41) && ped->m_pedState != 0x3b && ped->m_pedState != 0x39) {
            int w = PLAYER_WEAPON_TYPE(ped);
            if ((w >= 0x16 && w <= 0x1f) || w == 0x20 || w == 0x21 || w == 0x26 || w == 0x25) {
                if (m == 0x35 && gCamera.m_bTransitionState)
                    scope = false;
                else
                    scope = true;
            }
        }
    }
    if (!show && !scope && !gDrawCrossHair)
        return;
    RwRenderStateSet(9, 2);
    RwRenderStateSet(8, 0);
    if (scope && (ACTIVE_CAM_MODE == 0x35 || ACTIVE_CAM_MODE == 0x37 || ACTIVE_CAM_MODE == 0x41)) {
        CRect rc;
        float x = SW * CCamera::m_f3rdPersonCHairMultX;
        // Bind before y for MSVC's x87 reload order. Read the scale only after both coordinates.
        float scale;
        float& f = scale;
        float y = SH * CCamera::m_f3rdPersonCHairMultY;
        f = ((CPed*)ped)->GetCrosshairScale();
        if (f == 0.2f) {
            SetRectEdges(rc, x - 1.0f, y - 1.0f, x + 1.0f, y + 1.0f);
            DrawRect(rc, CRGBA(0xff, 0xff, 0xff, 0xff));
        }
        // The half-size uses a rounded float, while the subtraction keeps the full product.
        double width = SW / 640.0 * 64.0 * f;
        float w = (float)width;
        double height = SH / 448.0 * 64.0 * f;
        float h = (float)height;
        float l = x + w * 0.5 - width;
        float t = y + h * 0.5 - height;
        SetRectEdges(rc, l, t, l + w * 0.5, t + h * 0.5);
        gFistSprite[1].DrawTexturedRect(rc, CRGBA(0xff, 0xff, 0xff, 0xff));
        SetRectEdges(rc, l + w, t, l + w * 0.5, t + h * 0.5);
        gFistSprite[1].DrawTexturedRect(rc, CRGBA(0xff, 0xff, 0xff, 0xff));
        SetRectEdges(rc, l, t + h, l + w * 0.5, t + h * 0.5);
        gFistSprite[1].DrawTexturedRect(rc, CRGBA(0xff, 0xff, 0xff, 0xff));
        SetRectEdges(rc, l + w, t + h, l + w * 0.5, t + h * 0.5);
        gFistSprite[1].DrawTexturedRect(rc, CRGBA(0xff, 0xff, 0xff, 0xff));
    } else if (gDrawCrossHair == 2 || (ACTIVE_CAM_MODE != 0x22 && ACTIVE_CAM_MODE != 0x2a && ACTIVE_CAM_MODE != 0x29 &&
                                 ACTIVE_CAM_MODE != 0x2d)) {
        RwRenderStateSet(9, 2);
        float w, h, ox, oy;
        char** tex;
        if (PLAYER_WEAPON_TYPE(FindPlayerPed(-1)) == 0x2b || PLAYER_WEAPON_TYPE(FindPlayerPed(-1)) == 0x22 || gDrawCrossHair == 2) {
            // A reference keeps 0x2b immediate in both comparisons and leaves ESI for ped.
            const int& type = PLAYER_WEAPON_TYPE(FindPlayerPed(-1));
            if (type == 0x2b || gDrawCrossHair == 2) {
                w = SW / 640.0 * 256.0;
                h = SH / 448.0 * 192.0;
            } else {
                w = SW / 640.0 * 210.0;
                h = SH / 448.0 * 210.0;
            }
            ox = oy = 0.0f;
            int model = GetWeaponInfo(PLAYER_WEAPON_TYPE(ped), 1)->model;
            if (model <= 0)
                goto done;
            CBaseModelInfo* mi = gModelInfos[model];
            int txd = mi->m_nTxdIndex;
            CTxdDef* slot = gTxdPool->flags[txd].free ? 0 : &gTxdPool->objects[txd];
            void* dict = slot->txd;
            if (!dict)
                goto done;
            unsigned key = mi->m_nKey;
            tex = (char**)FindTextureByKey(dict, AppendKey(key, "CROSSHAIR"));
        } else {
            if (ACTIVE_CAM_MODE != 8 && ACTIVE_CAM_MODE != 0x10 && ACTIVE_CAM_MODE != 0x28 && ACTIVE_CAM_MODE != 0x33 &&
                ACTIVE_CAM_MODE != 0x34)
                goto done;
            w = SW / 640.0 * 24.0;
            h = SH / 448.0 * 24.0;
            ox = SW / 640.0 * 20.0;
            oy = SH / 448.0 * 20.0;
            tex = (char**)gFistSprite[2].m_pTexture; // the default crosshair texture: gFistSprite[2]'s slot (+0x8)
        }
        if (tex) {
            RwRenderStateSet(6, 0);
            RwRenderStateSet(2, 3);
            RwRenderStateSet(1, (intptr_t)*tex);
            float z = CDraw::GetNearClipZ();
            DrawSprite(SW / 2 - w * 0.5f - ox, SH / 2 - h * 0.5f - oy, z + 1.0, w * 0.5f, h * 0.5f, 0xff, 0xff, 0xff, 0xff,
                           0.01f, 0xff, 0, 0);
            DrawSprite(SW / 2 + w * 0.5f + ox, SH / 2 - h * 0.5f - oy, z + 1.0, w * 0.5f, h * 0.5f, 0xff, 0xff, 0xff, 0xff,
                           0.01f, 0xff, 1, 0);
            DrawSprite(SW / 2 - w * 0.5f - ox, SH / 2 + h * 0.5f + oy, z + 1.0, w * 0.5f, h * 0.5f, 0xff, 0xff, 0xff, 0xff,
                           0.01f, 0xff, 0, 1);
            DrawSprite(SW / 2 + w * 0.5f + ox, SH / 2 + h * 0.5f + oy, z + 1.0, w * 0.5f, h * 0.5f, 0xff, 0xff, 0xff, 0xff,
                           0.01f, 0xff, 1, 1);
            RwRenderStateSet(8, 0);
        }
    } else {
        CRect rc;
        float w = SW / 640.0 * 64.0;
        float h = SH / 448.0 * 64.0;
        float l = SW / 2 - SW / 640.0 * 64.0 * 0.5;
        float t = SH / 2 - SH / 448.0 * 64.0 * 0.5;
        SetRectEdges(rc, l, t, l + w * 0.5, t + h * 0.5);
        gFistSprite[1].DrawTexturedRect(rc, CRGBA(0xff, 0xff, 0xff, 0xff));
        SetRectEdges(rc, l + w, t, l + w * 0.5, t + h * 0.5);
        gFistSprite[1].DrawTexturedRect(rc, CRGBA(0xff, 0xff, 0xff, 0xff));
        SetRectEdges(rc, l, t + h, l + w * 0.5, t + h * 0.5);
        gFistSprite[1].DrawTexturedRect(rc, CRGBA(0xff, 0xff, 0xff, 0xff));
        SetRectEdges(rc, l + w, t + h, l + w * 0.5, t + h * 0.5);
        gFistSprite[1].DrawTexturedRect(rc, CRGBA(0xff, 0xff, 0xff, 0xff));
    }
done:
    RwRenderStateSet(10, 5);
    RwRenderStateSet(11, 6);
    RwRenderStateSet(8, 1);
}

// fade records (state 0 hidden, 1 shown, 2 fading in, 3 fading out, 5 off; fade 0-1000; shown time)
// a HUD element's fade: changed values restart the fade-in, shown ones fade out after 10 s
// the player info: the clock, the health/armour/breath bars, the money and the weapon icon/ammo (for both
// players), each faded in when its value changes

// name: Android CWidgetPlayerInfo (Draw: clock, bars, money, weapon)
// 0x59b2f0
void DrawPlayerInfo() {
    unsigned short gxt[100];
    char str[200];
    CPlayerPed* ped = gPlayerInfos[gPlayerIndex].m_ped;
    if (gHudDrawClock == 1) {
        FontSetBackground(0, 0);
        FontSetScale(SW / 640.0 * 0.550000011920929, SH / 448.0 * 1.100000023841858);
        FontSetProportional(0);
        FontSetFontStyle(3);
        FontSetOrientation(2);
        FontSetRightJustifyWrap(0.0f);
        FontSetEdge(2);
        FontSetDropColor(CRGBA(0, 0, 0, 0xff));
        sprintf(str, "%02d:%02d", gClockHours, gClockMinutes);
        GxtStrcpy(str, (char*)gxt);
        CRGBA c;
        FontSetColor(*gHudColours.GetRGBA(&c, 4));
        PrintString(SW - SW / 640.0 * 32.0, SH / 448.0 * 22.0, (const char*)gxt);
        FontSetEdge(0);
    }

    int id = gPlayerIndex;
    int state = gEnergyLostState, fade = gEnergyLostFadeTimer, time = gEnergyLostTimer;
    int health = gPlayerInfos[id].m_nLastTimeEnergyLost;
    if (health != gLastTimeEnergyLost) {
        HUD_FADE_RESET(state, fade, time)
        HUD_FADE_STEP(state, fade, time, (void)0, (void)0)
        gLastTimeEnergyLost = health;
    } else {
        HUD_FADE_STEP(state, fade, time, (void)0, (void)0)
    }
    gEnergyLostFadeTimer = fade;
    gEnergyLostTimer = time;
    gEnergyLostState = state;
    if (state) {
        DrawHealthBar(id, (int)(SW - SW / 640.0 * 141.0), (int)GetYPosBasedOnHealth(gPlayerIndex, SH / 448.0 * 77.0, 10));
        if (gPlayerInfos[1].m_ped)
            DrawHealthBar(1, (int)(SW - SW / 640.0 * 141.0),
                              (int)GetYPosBasedOnHealth(1, GetYPosBasedOnHealth(gPlayerIndex, SH / 448.0 * 194.0, 12), 12));
        unsigned char p = gPlayerIndex;
        DrawArmourBar(p, (int)(SW - SW / 640.0 * 94.0), (int)GetYPosBasedOnHealth(p, SH / 448.0 * 48.0, 3));
        if (gPlayerInfos[1].m_ped)
            DrawArmourBar(1, (int)(SW - SW / 640.0 * 94.0),
                              (int)GetYPosBasedOnHealth(1, GetYPosBasedOnHealth(gPlayerIndex, SH / 448.0 * 164.0, 12), 12));
        bool breath = false, breath2 = false;
        CVehicle* v;
        if (ped->m_intelligence->GetTaskSwim() ||
            ((ped->m_nPedFlags & 0x100) && (v = ped->m_pVehicle) && (v->m_physicalFlags & 0x100) &&
             (v->m_vehicleFlagBytes[3] & 0x40)) ||
            (GetStatModifier(8) > ped->m_playerData->m_fBreath &&
             gBreathBarDueTime + 500 > gTimeMs)) {
            breath = true;
            gBreathBarDueTime = gTimeMs;
        }
        if (gPlayerInfos[1].m_ped &&
            (gPlayerInfos[1].m_ped->m_intelligence->GetTaskSwim() ||
             ((gPlayerInfos[1].m_ped->m_nPedFlags & 0x100) && (v = gPlayerInfos[1].m_ped->m_pVehicle) &&
              (v->m_physicalFlags & 0x100) && (v->m_vehicleFlagBytes[3] & 0x40)) ||
             GetStatModifier(8) > gPlayerInfos[1].m_ped->m_playerData->m_fBreath)) {
            breath2 = true;
            gBreathBarDueTime = gTimeMs;
        }
        if (breath) {
            unsigned char p = gPlayerIndex;
            DrawBreathBar(p, (int)(SW - SW / 640.0 * 94.0), (int)GetYPosBasedOnHealth(p, SH / 448.0 * 62.0, 6));
        }
        if (breath2 && gPlayerInfos[1].m_ped)
            DrawBreathBar(1, (int)(SW - SW / 640.0 * 94.0),
                              (int)GetYPosBasedOnHealth(1, GetYPosBasedOnHealth(gPlayerIndex, SH / 448.0 * 179.0, 12), 12));
    }

    float alpha = 255.0f;
    int money = gPlayerInfos[gPlayerIndex].m_nDisplayMoney;
    state = gDisplayScoreState, fade = gDisplayScoreFadeTimer, time = gDisplayScoreTimer;
    if (gLastDisplayScore != money) {
        HUD_FADE_RESET(state, fade, time)
        HUD_FADE_STEP(state, fade, time, alpha = 255.0f, alpha = fade / 1000.0 * 255.0)
        gDisplayScoreState = state;
        gDisplayScoreTimer = time;
        gDisplayScoreFadeTimer = fade;
        HUD_FADE_CLAMP(alpha)
        gLastDisplayScore = money;
    } else {
        HUD_FADE_STEP(state, fade, time, alpha = 255.0f, alpha = fade / 1000.0 * 255.0)
        gDisplayScoreState = state;
        gDisplayScoreTimer = time;
        gDisplayScoreFadeTimer = fade;
        HUD_FADE_CLAMP(alpha)
    }
    if (state) {
        unsigned char a;
        CRGBA c;
        if (money >= 0) {
            a = (unsigned char)alpha;
            FontSetColor(*gHudColours.GetRGB(&c, 1, a));
            int m = gPlayerInfos[gPlayerIndex].m_nDisplayMoney;
            sprintf(str, "$%08d", m < 0 ? -m : m);
        } else {
            a = (unsigned char)alpha;
            FontSetColor(*gHudColours.GetRGB(&c, 0, a));
            int m = gPlayerInfos[gPlayerIndex].m_nDisplayMoney;
            sprintf(str, "-$%07d", m < 0 ? -m : m);
        }
        GxtStrcpy(str, (char*)gxt);
        FontSetProportional(0);
        FontSetBackground(0, 0);
        FontSetScale(SW / 640.0 * 0.550000011920929, SH / 448.0 * 1.100000023841858);
        FontSetOrientation(2);
        FontSetRightJustifyWrap(0.0f);
        FontSetFontStyle(3);
        FontSetDropShadowPosition(0);
        FontSetEdge(2);
        FontSetDropColor(CRGBA(0, 0, 0, a));
        PrintString(SW - SW / 640.0 * 32.0, GetYPosBasedOnHealth(gPlayerIndex, SH / 448.0 * 89.0, 12),
                    (const char*)gxt);
        FontSetEdge(0);
    }

    alpha = 255.0f;
    state = gWeaponState, fade = gWeaponFadeTimer, time = gWeaponTimer;
    if (gLastWeapon != PLAYER_WEAPON_TYPE(ped)) {
        HUD_FADE_RESET(state, fade, time)
        HUD_FADE_STEP(state, fade, time, alpha = 255.0f, alpha = fade / 1000.0 * 255.0)
        gWeaponState = state;
        gWeaponTimer = time;
        gWeaponFadeTimer = fade;
        HUD_FADE_CLAMP(alpha)
        gLastWeapon = PLAYER_WEAPON_TYPE(ped);
    } else {
        HUD_FADE_STEP(state, fade, time, alpha = 255.0f, alpha = fade / 1000.0 * 255.0)
        gWeaponState = state;
        gWeaponTimer = time;
        gWeaponFadeTimer = fade;
        HUD_FADE_CLAMP(alpha)
    }
    float a = alpha;
    if (state) {
        float sw = (float)SW;
        DrawWeaponIcon(ped, (int)(sw - (sw / 640.0 * 32.0 + sw / 5.765999794006348)), (int)(SH / 448.0 * 20.0), a);
        if (CPlayerPed* p2 = gPlayerInfos[1].m_ped)
            DrawWeaponIcon(p2, (int)(SW - (SW / 640.0 * 32.0 + 111.0)),
                               (int)GetYPosBasedOnHealth(gPlayerIndex, SH / 448.0 * 138.0, 12), a);
        sw = (float)SW;
        DrawWeaponAmmo(ped, (int)(sw - (sw / 640.0 * 32.0 + sw / 5.765999794006348) + sw / 640.0 * 47.0 * 0.5),
                           (int)(SH / 448.0 * 20.0 + SH / 448.0 * 43.0), a);
        if (CPlayerPed* p2 = gPlayerInfos[1].m_ped) {
            sw = (float)SW;
            DrawWeaponAmmo(p2,
                               (int)(sw - (sw / 640.0 * 32.0 + sw / 5.765999794006348) + sw / 640.0 * 47.0 * 0.5),
                               (int)GetYPosBasedOnHealth(gPlayerIndex, SH / 448.0 * 138.0 + SH / 448.0 * 43.0, 12), a);
        }
    }
}
#undef HUD_FADE_RESET
#undef HUD_FADE_STEP
#undef HUD_FADE_CLAMP

// the HUD draw (behavioural): render states, then the HUD parts unless a cutscene / menu flag is set

// 0x59c440
void DrawHud() {
    static char gDisplayedHelperTextForTripSkip; // 0xc36339
    if (gReplayMode == 1 || gTakePhoto || gMenu.m_bActivateMenuNextFrame || gbCineyCamProcessedOnFrame == CTimer::m_FrameCounter)
        return;
    RwRenderStateSet(9, 1);
    RwRenderStateSet(0xc, 0);
    RwRenderStateSet(0xe, 0);
    RwRenderStateSet(10, 5);
    RwRenderStateSet(0xb, 6);
    RwRenderStateSet(0xc, 1);
    RwRenderStateSet(9, 2);
    RwRenderStateSet(2, 3);
    RwRenderStateSet(1, 0);
    RwRenderStateSet(7, 1);
    RwRenderStateSet(0x1d, 5);
    RwRenderStateSet(0x1e, 0);
    if (!gCamera.m_WideScreenOn) {
        DrawCrossHairs();
        if (gMenu.m_bHudOn && gDisplayHud) {
            DrawPlayerInfo();
            DrawWanted();
        }
        if (!gHudDontDisplayVehicleName)
            DrawVehicleName();
        DrawMissionTimers();
    }
    if (!gHudDontDisplayRadar && !gCamera.m_WideScreenOn) {
        if (CPad::GetPad(0)->GetDisplayVitalStats(FindPlayerPed(-1)) &&!FindPlayerVehicle(-1, false)) {
            CHud::bDrawingVitalStats = 1;
            DrawVitalStats();
        } else {
            CHud::bDrawingVitalStats = 0;
            DrawRadar();
        }
        if (SkipCanBeActivated() && !CHud::bDrawingVitalStats) {
            DrawFecTskBox();
            if (!gDisplayedHelperTextForTripSkip) {
                SetHelpMessage(gText.Get("SKIP_1"), 1, 0, 0);
                gDisplayedHelperTextForTripSkip = 1;
            }
        } else
            gDisplayedHelperTextForTripSkip = 0;
    }
    if ((char)gWantsToDraw3dMarkers == 1 && !gCamera.m_WideScreenOn)
        DrawBlipMarkers();
    if (gUserPause)
        return;
    if (!gBigMessage[0][0]) {
        if (gNumMenusInUse)
            MenuSystemProcess(-99);
        DrawScriptText(1);
    }
    if (gDrawSubtitlesBeforeFade)
        DrawSubtitles();
    DrawHelpText();
    DrawOddJobMessage(1);
    DrawSuccessFailedMessage();
    DrawBustedWastedMessage();
}

// colour i as 0xRRGGBBFF (the original sums three alpha-ored parts, so b gains 2: kept)

// 0x599c70
float DrawFadeState(DRAW_FADE_STATE flag, int change) {
    int shown, state, timer;
    float alpha = 255.0f;
    switch (flag) {
        case 0:
            shown = gWantedTimer;
            state = gWantedState;
            timer = gWantedFadeTimer;
            break;
        case 1:
            shown = gEnergyLostTimer;
            state = gEnergyLostState;
            timer = gEnergyLostFadeTimer;
            break;
        case 2:
            shown = gDisplayScoreTimer;
            state = gDisplayScoreState;
            timer = gDisplayScoreFadeTimer;
            break;
        case 3:
            shown = gWeaponTimer;
            state = gWeaponState;
            timer = gWeaponFadeTimer;
            break;
    }
    if (change && (state == 0 || state == 1 || state == 3)) {
        if (state == 0)
            timer = 0;
        state = 2;
        shown = 5;
    } else if (state == 0 || state == 5) {
        goto store;
    }
    if (state == 1) {
        timer = 1000;
        if ((float)shown > 10000.0f) {
            state = 3;
            timer = 3000;
        }
    } else if (state == 2) {
        timer += GetTimeElapsedInMilliseconds();
        if ((float)timer >= 1000.0) {
            timer = 1000;
            state = 1;
        }
        alpha = (float)(timer / 1000.0 * 255.0);
    } else if (state == 3) {
        timer -= GetTimeElapsedInMilliseconds();
        if ((float)timer <= 0.0f) {
            timer = 0;
            state = 0;
        }
        alpha = (float)(timer / 1000.0 * 255.0);
    }
    shown += (int)(gTimeStep / 50.0 * 1000.0);
store:
    switch (flag) {
        case 0:
            gWantedState = state;
            gWantedFadeTimer = timer;
            gWantedTimer = shown;
            break;
        case 1:
            gEnergyLostState = state;
            gEnergyLostFadeTimer = timer;
            gEnergyLostTimer = shown;
            break;
        case 2:
            gDisplayScoreState = state;
            gDisplayScoreFadeTimer = timer;
            gDisplayScoreTimer = shown;
            break;
        case 3:
            gWeaponState = state;
            gWeaponFadeTimer = timer;
            gWeaponTimer = shown;
            break;
    }
    if (alpha < 0.0f)
        alpha = 0.0f;
    if (alpha > 255.0)
        return 255.0f;
    return alpha;
}

// seconds since the loading screen started (raw: since the clock's zero)

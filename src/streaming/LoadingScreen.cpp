// Boundary: unproven: objmap low; LoadingScreen and the splash and CLinkList<CPed*> helpers at 0x54e230-0x54f140
#include "Draw.h"
#include "Common.h"
#include "ShadowLights.h"
#include "ColourSet_577.h"
#include "RwFileFunctions.h"
#include "CColFileHeader.h"
#include "ColPoint.h"
#include "Maths.h"
#include "Rect.h"
#include "Pickups.h"
#include "Darkel.h"
#include "TheScriptsData.h"
#include "Sprite2d.h"
#include "DataGlobals.h"
#include "RdataConsts.h"
#include "AudioZones.h"
#include "RealTimeShadowManager.h"
#include "App.h"
#include "Text.h"
#include "Pad.h"
#include "AudioEngine.h"
#include "TaskManager.h"
#include "PedIntelligence.h"
#include "AudioEngine.h"
#include "Camera.h"
#include "Ped.h"
#include "Physical.h"
#include "Vehicle.h"
#include "PlayerPed.h"
#include "Automobile.h"
#include <new>
#include "Task.h"
#include "RGBA.h"
#include "PathFind.h"
#include "FxManager.h"
#include "BreakManager.h"
#include "InteriorMgr.h"
#include "ProcObjMan.h"
#include "WaterCreatureManager.h"
#include "Object.h"
#include "ColModel.h"
#include "ColData.h"
#include "Vector2D.h"
#include "Fire.h"
#include "VehicleModelInfo.h"
#include "EntryInfoNode.h"
#include "EntryInfoList.h"
#include "FireMgr.h"
#include "Vector.h"
#include "World.h"
#include "Fx.h"
#include "RpAtomic.h"
#include "ColData.h"
#include "DamageMgr.h"
#include "PedIntelligence.h"
#include "TaskManager.h"
#include "Pad.h"
#include "Cam.h"
#include "PtrVec.h"
#include "LoadMonitor.h"
#include <math.h>
#include <string.h>
#include <direct.h>
#include <stdio.h>
#include <ctype.h>
#include <windows.h>
#include <d3d9.h>
#include <dinput.h>
#include "RwGlobals.h"
#include "BaseModelInfo.h"
#include "StaticObjects.h"
#include "RwCamera.h"
#include "Timer.h"
#include "Zone.h"
#include "TimeInfo.h"
#include "IkMgr.h"
#include "MenuMgr.h"
#include "InterestingEvents.h"
#include "Im3DVertex.h"
#include "DataGlobalsC.h"
#include "OnscreenTimer.h"
#include "AEAudioGameState.h"
#include "List.h"
#include "Pools.h"
#include "PlayerInfo.h"
#include "PsGlobal.h"
#include "KeyboardState.h"
#include "MouseState.h"
#include "FileObjectInstance.h"
#include "ColPool.h"
#include "ControllerState.h"
#include "ControllerConfig.h"
#include "IKBone.h"
#include <vector>
#include "PtrListDouble.h"
#include "ControllerCameraDrafts.h"
#include "rw_api.h"
#include "TextFunctions.h"
#include "RwHelpers.h"
#include "Game.h"
extern char gClearColours[8];
#include "Credits.h"
extern char gJustLoadedDontFadeInYet; // 0xca3c74
extern char gStillToFadeOut; // 0xca3c75
extern unsigned g_ca3c78_54e; // 0xca3c78
unsigned g_946378_54e = 1750; // 0x946378 1750
short gDeadCode_bfff20; // 0xbfff20
extern CRealTimeShadowManager gRealTimeShadows; // 0xcdb260
class CEntity;
class CPed;
DWORD TimerRead();                                       // 0x57a890
unsigned TimerFreq();                                    // 0x57a840
void Func_766fe0(RwCamera* cam);                           // 0x766fe0
int RsCameraBeginUpdate(RwCamera* cam);                    // 0x6372a0
void Sprite2dInitPerFrame();                                           // 0x756aa0
void Func_541b70();                                                    // 0x541b70
void Func_761290();                                                    // 0x761290
void ShowFrame(RwCamera* cam);                                           // 0x637290
extern int gScreenH;                                                   // 0xca3db4
void Func_7612a0();         // 0x7612a0
void StreamingEnableTimer(); // 0x57a920
void SetRecipNearClip();          // 0x7569a0
void Sprite2dInitPerFrame(); // 0x756aa0
void InitFontPerFrame();          // 0x737110
void UpdatePads();          // 0x552d70
extern CAudioEngine AudioEngine;               // 0x93c998
int RsCameraBeginUpdate(RwCamera* cam);                    // 0x6372a0: begin frame
void Func_7612a0();                                    // 0x7612a0
void Func_7782d0();                                    // 0x7782d0
void Func_54e9a0();                                    // 0x54e9a0
void Func_599b80();                                    // 0x599b80
void FontRender();                                     // 0x737b80
void Func_541b70();                                    // 0x541b70
void Func_761290();                                    // 0x761290
void ShowFrame(RwCamera* cam);                           // 0x637290: show raster
extern int gQuitFlag;                                   // 0xca3dbc
extern int gScreenH;                                             // 0xca3db4
extern CAudioEngine AudioEngine;                          // 0x93c998
void SetLoadingText_59cb00(const char* title, const char* text); // 0x59cb00
void LoadingScreenStep();                                        // 0x59d660
bool Func_54db10(unsigned short r, unsigned short g, unsigned short b, unsigned short r2, unsigned short g2, unsigned short b2, short a); // 0x54db10 begin the frame
void DrawMirror();                                                                                                                        // 0x7527d0
void Func_54e2b0();                                                                                                                       // 0x54e2b0
void RenderPedWeapons();                                                                                                                  // 0x7676a0
extern char gCutsceneRunning;               // 0xbd6f3d
extern float gTimeStep; // 0xc0fd50
extern float gTimeStep;        // 0xc0fd50
extern char gCutsceneRunning;            // 0xbd6f3d
extern int gScreenH;             // 0xca3db4
extern char gRenderingMirror;            // 0xce9504


bool InitialiseOnceBeforeRW();                                       // 0x54b8c0
void FinalShutdown();                                       // 0x54b990
int AttachPlugins();                                      // 0x54dbf0
void Terminate3D();                                       // 0x54dc90
void Idle(void* arg);                              // 0x54ecc0
int Initialise3D(HWND arg);                               // 0x5dca20
struct RwRect;
void CameraSize(RwCamera* cam, RwRect* rect, float viewWindow, float aspect); // 0x763d50
int InstallInputHandlers();                               // 0x7780e0 (Entity/Vehicle/VehicleRender.cpp)
int RsInitialize();                                        // 0x637460 (Entity/Ped/PlayerPedControl.cpp): settings defaults



// 0x54e240
void LoadingScreen(const char* title, const char* text, const char*) {
    if (title)
        SetLoadingText_59cb00(title, text);
    LoadingScreenStep();
}

void Func_73f080();                                 // 0x73f080
void Func_734b80();                                 // 0x734b80
void RenderSky();                                   // 0x72bc60
void Func_5f1890();                                 // 0x5f1890
void Func_569a80();                                 // 0x569a80
void RenderCoronaReflections();                     // 0x730110
void Func_569b30();                                 // 0x569b30
void Func_569250();                                 // 0x569250
void RenderWater();                                 // 0x728ae0
void Func_569210();                                 // 0x569210
void UpdateStaticShadows();                         // 0x7476d0
void RenderStaticShadows();                         // 0x747b60
void RenderStoredShadows();                         // 0x74a120
void Func_5f7860();                                 // 0x5f7860
void RenderCloudBottoms();                          // 0x72d710
void RenderRainStreaks();                           // 0x75d610
void RenderSunReflection();                         // 0x7305b0
bool RenderStencilShadows();                        // 0x75a140
extern int gMirrorsOn;                              // 0xce9500
char gRenderingMirror; // 0xce9504
float gSmallestZUnit = 5.9604645e-8f; // 0x93fd70
float gDegreeShadowZBufferFix = 2.0f; // 0x93fd74
// the 3d scene: the world, then (with the near plane pulled in) the effects drawn close up
// 0x54e2b0
void Func_54e2b0() {
    Func_73f080();
    // bl = gUnderWaterness > 0.0f: the original's compare is `test ah,5`, which is the > 0.0f spelling
    bool underWater = gUnderWaterness > 0.0f;
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, 0);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 0);
    if (!gMirrorsOn) {
        Func_734b80();
        RenderSky();
    }
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
    RwRenderStateSet(rwRENDERSTATESHADEMODE, rwSHADEMODEGOURAUD);
    Func_5f1890();
    Func_569a80();
    RenderCoronaReflections();
    Func_569b30();
    gBreakMan.Render(0);
    Func_569250();
    if (!underWater) {
        RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLNONE);
        RenderWater();
        RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLBACK);
    }
    Func_569210();
    if (!gRenderingMirror) {
        float k = gSmallestZUnit * gDegreeShadowZBufferFix; // load order: the original loads 0x93fd74 (2.0) first
        float n = gRwCamera->nearPlane;
        float v = gCamera.m_cams[gCamera.m_nActiveCam].m_vecFront.z;
        // `v > 0.0f ? 0.0f : -v` in the same local: the jne / `fstp st(0)` fall-through is this spelling (a
        // `v <= 0` ternary gives jp with the arms swapped), it sends NaN down the negate arm as the original
        // does, and reusing v (not a second temp) is what puts it in the original's -4 slot
        v = v > 0.0f ? 0.0f : -v;
        float f = gRwCamera->farPlane;
        float d = (f - n) * (float)((0.25 * k - k) * v + k); // rounded to float before + n (0x54e422)
        RwCameraEndUpdate(gRwCamera);
        RwCameraSetNearClipPlane(gRwCamera, d + n);
        RwCameraBeginUpdate(gRwCamera);
        UpdateStaticShadows();
        RenderStaticShadows();
        RenderStoredShadows();
        RwCameraEndUpdate(gRwCamera);
        RwCameraSetNearClipPlane(gRwCamera, n);
        RwCameraBeginUpdate(gRwCamera);
    }
    gBreakMan.Render(1);
    Func_5f7860();
    RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLNONE);
    if (!gMirrorsOn) {
        RenderCloudBottoms();
        RenderRainStreaks();
        RenderSunReflection();
    }
    if (underWater) {
        RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLNONE);
        RenderWater();
        RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLBACK);
    }
    RenderStencilShadows();
}

void RenderBirds();            // 0x72ab60
void RenderSkidmarks();        // 0x74c9f0
void Func_56cdc0();            // 0x56cdc0
void Func_73a930();            // 0x73a930
void Func_7342d0();            // 0x7342d0
void Func_768070();            // 0x768070
void RenderCoronas();          // 0x72f8b0
void Func_75bf50();            // 0x75bf50
void RenderWaterFog();         // 0x721e00
void RenderLowFog();           // 0x72ef20
void RenderVolumetricClouds(); // 0x72e600
void Func_6f8f40();            // 0x6f8f40
void Func_6fc590();            // 0x6fc590
void Func_499910();            // 0x499910
void Func_6f8ff0();            // 0x6f8ff0
void RenderWeaponEffects();    // 0x776040
void Func_7531a0();            // 0x7531a0
void Func_45e5a0();            // 0x45e5a0
void RenderFogEffect(); // 0x73f370
void Func_569dd0();            // 0x569dd0
void RenderPostEffects();      // 0x743b00
const char* gSplashTextureNames[4] = {0, "splash1", "splash2", "splash3"}; // 0x93fd60 the splash texture names by index
// 0x54e230
const char* Func_54e230(int index) { return gSplashTextureNames[index]; }

// the effects drawn after the scene
// 0x54e510
void Func_54e510() {
    RenderBirds();
    RenderSkidmarks();
    Func_56cdc0();
    Func_73a930();
    Func_7342d0();
    Func_768070();
    RenderCoronas();
    gFx.Func_4a4c00((RwCamera_fx*)gCamera.m_pRwCamera, false);
    Func_75bf50();
    RenderWaterFog();
    RenderLowFog();
    RenderVolumetricClouds();
    if (gNumberOfSearchLights || NumberOfScriptSearchLights) {
        Func_6f8f40();
        Func_6fc590();
        Func_499910();
        Func_6f8ff0();
    }
    RenderWeaponEffects();
    if (gReplayMode != 1 && !(*(short*)&CPad::GetPad(0)->DisablePlayerControls))
        FindPlayerPed(-1)->RenderAimedAtPedMarker();
    Func_7531a0();
    Func_45e5a0();
    RenderFogEffect();
    Func_569dd0();
    RenderPostEffects();
}

void DisplayReplayText();                    // 0x460870
void Func_62d150();                          // 0x62d150
extern int gScreenH;                         // 0xca3db4
void Func_59c440();                          // 0x59c440
void RenderScreenEffects();                  // 0x74d9f0
void PrintGarageMessages();               // 0x44a660
void FontRender();                        // 0x737b80
// the 2d pass: render states, then the bars of the sniper / camera scope modes, the hud and menus
// 0x54e5d0
void Func_54e5d0() {
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 0);
    RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLNONE);
    DisplayReplayText();
    Func_62d150();
    CPickups::RenderPickUpText();
    if (gCamera.m_WideScreenOn && !gMenu.m_bWidescreenOn)
        gCamera.DrawBorders();
    CPlayerPed* ped = FindPlayerPed(-1);
    int weapon; // sic: no ped means the original reads an uninitialised local here
    if (ped)
        weapon = ped->m_weapons[ped->m_currentWeaponSlot].type;
    short mode = gCamera.m_cams[gCamera.m_nActiveCam].GetMode();
    bool scope = false;
    if (mode == 7 || mode == 0x27 || mode == 8 || mode == 0x28 || mode == 0x2e || mode == 0x2d)
        scope = true;
    if ((weapon == 0x22 || weapon == 0x13) && scope) {
        CRGBA black(0, 0, 0, 0xff);
        CRect r;
        r.left = 0.0f;
        r.top = 0.0f;
        r.right = (float)gScreenW;
        if (weapon == 0x13) {
            r.bottom = (float)((float)(gScreenH / 2) - (float)gScreenH / 448.0 * 180.0);
            DrawRect(r, black);
            r.left = 0.0f;
            r.top = (float)((float)gScreenH / 448.0 * 170.0 + (float)(gScreenH / 2));
        } else {
            r.bottom = (float)((float)(gScreenH / 2) - (float)gScreenH / 448.0 * 210.0);
            DrawRect(r, black);
            r.left = 0.0f;
            r.top = (float)((float)gScreenH / 448.0 * 210.0 + (float)(gScreenH / 2));
        }
        r.right = (float)gScreenW;
        r.bottom = (float)gScreenH;
        DrawRect(r, black);
        r.left = 0.0f;
        r.top = 0.0f;
        r.right = (float)((float)(gScreenW / 2) - (float)gScreenW / 640.0 * 210.0);
        r.bottom = (float)gScreenH;
        DrawRect(r, black);
        r.right = (float)gScreenW;
        r.left = (float)((float)gScreenW / 640.0 * 210.0 + (float)(gScreenW / 2));
        r.top = 0.0f;
        r.bottom = (float)gScreenH;
        DrawRect(r, black);
    }
    AudioEngine.DisplayRadioStationName();
    Func_59c440();
    RenderScreenEffects();
    gOnscreenTimer.ProcessForDisplay();
    Func_6cc9a0(1);
    CDarkel::DrawMessages();
    PrintGarageMessages();
    FontRender();
}

// state 8 of WinMain: initialise the game
// name: Android InitialiseGame (CGame::Initialise("DATA\\GTA.DAT"), AudioEngine.Restart)
// 0x54e920
void InitialiseGame() {
    gDeadCode_bfff20 = 0x61;
    CGame::Initialise("DATA\\GTA.DAT");
    AudioEngine.Restart();
    if (gMenu.WantsToLoad)
        gMenu.m_bStartGameLoading = 1;
}

// timed camera fade, then the full-screen fade rectangle
// 0x54e9a0
void Func_54e9a0() {
    if (gUserPause || gCodePause)
        return;
    if (gJustLoadedDontFadeInYet == 1) {
        g_ca3c78_54e = gTimeMs;
        gJustLoadedDontFadeInYet = 0;
    }
    if (gStillToFadeOut == 1) {
        if (gTimeMs - g_ca3c78_54e > g_946378_54e) {
            gStillToFadeOut = 0;
            gCamera.Fade(3.0f, 1);
            gCamera.ProcessFade();
            gCamera.ProcessMusicFade();
        } else {
            gCamera.SetFadeColour(0, 0, 0);
            gCamera.Fade(0.0f, 0);
            gCamera.ProcessFade();
        }
    }
    if (!CDraw::FadeValue)
        return;
    int a = CDraw::FadeValue;
    CRGBA c;
    if (gCamera.m_bFadeTargetIsSplashScreen) {
        c.r = c.g = c.b = c.a = 0;
    } else if (!a) {
        c.r = c.g = c.b = c.a = 0;
    } else {
        c.r = (unsigned char)(((unsigned char)CDraw::FadeRed * a) / a);
        c.g = (unsigned char)(((unsigned char)CDraw::FadeGreen * a) / a);
        c.b = (unsigned char)(((unsigned char)CDraw::FadeBlue * a) / a);
        c.a = (unsigned char)(a < 0 ? 0 : a); // a is never negative; the original's compare is kept for its shape
    }
    CRect r;
    r.left = -5.0f;
    r.right = (float)(gScreenW + 5);
    r.bottom = -5.0f;
    r.top = (float)(gScreenH + 5);
    DrawRect(r, c);
}

// Front-end frame (dispatcher event 0x1b): update the menu, then draw it.
// name: Android FrontendIdle
// 0x54eaf0
void FrontendIdle() {
    CDraw::CalculateAspectRatio();
    StreamingEnableTimer();
    SetRecipNearClip();
    Sprite2dInitPerFrame();
    InitFontPerFrame();
    UpdatePads();
    if (gMenu.m_bActivateMenuNextFrame)
        gMenu.InOptionsMenu = 1;
    gMenu.ProcessMenu();
    if (gQuitFlag)
        return;
    AudioEngine.Service();
    float a = CDraw::GetFOV() * (PI / 360.0f);
    float t = tan(a);
    CameraSize(gRwCamera, 0, t, CDraw::GetAspectRatio());
    Func_766fe0(gRwCamera);
    RwCameraClear(gRwCamera, (RwRGBA *)gClearColours, 2);
    if (!RsCameraBeginUpdate(gRwCamera))
        return;
    Func_7612a0();
    if (gMenu.InOptionsMenu)
        gMenu.DrawFrontEnd();
    Func_7782d0();
    Func_54e9a0();
    Func_599b80();
    Func_6cc9a0(0);
    FontRender();
    if (CCredits::bCreditsGoing && !gMenu.InOptionsMenu)
        CCredits::RenderCredits();
    FontRender();
    Func_541b70();
    Func_761290();
    RwCameraEndUpdate(gRwCamera);
    ShowFrame(gRwCamera);
}

unsigned gLastFrameTime; // 0xbfff48 last frame time
unsigned gMinFrameTime = 10; // 0x93fd78 minimum frame time
#ifdef GTA_PORT
int PortFrameRate(); // port/posix/game/debugstart.cpp
#endif
extern int gNumPointLights;           // 0xcda008
void ProcessGameStep();                   // 0x54bc50
void RsMouseSetPos(CVector2D* v);          // 0x6372f0
void Func_56b890();                      // 0x56b890 (the game-world update)
void Func_569980();                      // 0x569980
void Func_57c620();                      // 0x57c620
void RenderMirror();                     // 0x7538c0

// 0x54e960 target: ?InsertAfter@?$CLinkNode@PAVCPed@@@@QAEXPAU1@@Z
template void CLinkNode<CPed*>::InsertAfter(CLinkNode<CPed*>*);

// 0x54ec30 target: ?Remove@?$CLinkList@PAVCPed@@@@QAEXPAU?$CLinkNode@PAVCPed@@@@@Z
template void CLinkList<CPed*>::Remove(CLinkNode<CPed*>*);

// every used link back to the free list (after the free head)
// 0x54ec70 target: ?RemoveAll@?$CLinkList@PAVCPed@@@@QAEXXZ
template void CLinkList<CPed*>::RemoveAll();
void Func_54e510();                       // 0x54e510
void Func_54e5d0();                       // 0x54e5d0
// Game frame (dispatcher event 0x1a): frame limiter, timers and updates; with arg, the world update
// and render (or the menu frame while the front end or a save load is up), then the 2d layers.
// 0x54ecc0
void Idle(void* arg) {
    TimerRead();
    TimerFreq();
#ifdef GTA_PORT
    // the original's 10 ms minimum caps the game at 100 fps: follow the port's frame rate when it is higher
    unsigned minFrameTime = 1000 / PortFrameRate();
    if (minFrameTime > gMinFrameTime)
        minFrameTime = gMinFrameTime;
    while (TimerRead() / TimerFreq() - gLastFrameTime < minFrameTime);
#else
    while (TimerRead() / TimerFreq() - gLastFrameTime < gMinFrameTime);
#endif
    gLastFrameTime = TimerRead() / TimerFreq();
    StreamingEnableTimer();
#ifdef GTA_PORT
    // sic in the original: gLastFrameTime is measured from the counter base that StreamingEnableTimer has just
    // reset, so the next frame's check compares two bases and waits until 43 ms on every other frame (26 fps at
    // a 30 fps limit). Measured from the new base, the 10 ms minimum counts from this frame's start.
    gLastFrameTime = TimerRead() / TimerFreq();
#endif
    Sprite2dInitPerFrame();
    InitFontPerFrame();
    gNumPointLights = 0;
    ProcessGameStep();
    AudioEngine.Service();
    SetLightsFromTimeCycle(gWorld);
    if (!arg)
        return;
    if (!gMenu.WantsToLoad && !gMenu.m_bStartGameLoading) {
        bool menuFrame = true;
        if (!gMenu.InOptionsMenu) {
            if (gCamera.GetScreenFadeStatus() != 2) {
                CVector2D v;
                v.x = gScreenW * 0.5f;
                v.y = (float)(0.5 * gScreenH);
                RsMouseSetPos(&v);
                Func_56b890();
                Func_569980();
                Func_57c620();
                gRealTimeShadows.Update();
                RenderMirror();
                bool ok;
                if (gLightningFlash) {
                    gCurColours.m_nSkyBottomRed = 0xff;
                    gCurColours.m_nSkyBottomGreen = 0xff;
                    gCurColours.m_nSkyBottomBlue = 0xff;
                    ok = Func_54db10(0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff);
                } else
                    ok = Func_54db10(gCurColours.m_nSkyTopRed, gCurColours.m_nSkyTopGreen, gCurColours.m_nSkyTopBlue, gCurColours.m_nSkyBottomRed,
                                     gCurColours.m_nSkyBottomGreen, gCurColours.m_nSkyBottomBlue, 0xff);
                if (!ok)
                    return;
                Func_7612a0();
                RwCameraSetFarClipPlane(gRwCamera, gCurColours.m_fFarClip);
                gRwCamera->fogPlane = gCurColours.m_fFogStart;
                DrawMirror();
                Func_54e2b0();
                RenderPedWeapons();
                gWeaponPedsForPC.RemoveAll();
                Func_54e510();
                if ((gCamera.m_nBlurAlpha == 0 || gCamera.m_nBlurAlpha == 2) && gCamera.m_fScreenReductionPercentage > 0.0f)
                    gCamera.SetMotionBlurAlpha(150);
                gCamera.RenderMotionBlur();
                Func_54e5d0();
                menuFrame = false;
            } else if (gMenu.WantsToLoad || gMenu.m_bStartGameLoading)
                menuFrame = false;
        }
        if (menuFrame) {
            CDraw::CalculateAspectRatio();
            float t = tan((CDraw::GetFOV() * (PI / 360.0f))); // half-angle rounded to float (0x54eef8)
            CameraSize(gRwCamera, 0, t, CDraw::GetAspectRatio());
            Func_766fe0(gRwCamera);
            RwCameraClear(gRwCamera, (RwRGBA *)gClearColours, 2);
            if (!RsCameraBeginUpdate(gRwCamera))
                return;
        }
    }
    if (gMenu.InOptionsMenu)
        gMenu.DrawFrontEnd();
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(1, 0); // render state 1 = 0
    Func_54e9a0();
    Func_599b80();
    Func_6cc9a0(0);
    FontRender();
    if (CCredits::bCreditsGoing) {
        if (!gMenu.InOptionsMenu)
            CCredits::RenderCredits();
        if (CCredits::bCreditsGoing && !gMenu.InOptionsMenu)
            CCredits::RenderCredits();
    }
    if (!gMenu.WantsToLoad && !gMenu.m_bStartGameLoading) {
        Func_541b70();
        Func_761290();
        RwCameraEndUpdate(gRwCamera);
        ShowFrame(gRwCamera);
    }
}

// Game-side event handler, called first by the dispatcher 0x637a10; returns 2 for events it leaves.
// 0x54f000
int AppEventHandler(int msg, void* arg) {
    switch (msg) {
        case 0x18:
            InitialiseOnceBeforeRW();
            return RsInitialize() != 0;
        case 0x00:
            // tan of half the angle; 4:3 aspect
            CameraSize(gRwCamera, (RwRect*)arg, tanf(CDraw::GetFOV() * (PI / 360.0f)), 4.0f / 3.0f);
        case 0x26:
            return 1;
        case 0x15: return Initialise3D((HWND)arg) != 0;
        case 0x16: Terminate3D(); return 1;
        case 0x19: FinalShutdown(); return 1;
        case 0x09: return AttachPlugins() != 0;
        case 0x04: InstallInputHandlers(); return 1;
        case 0x1a: Idle(arg); return 1;
        case 0x1b: FrontendIdle(); return 1;
    }
    return 2;
}

// 0x54f140
void Func_54f140() {}

// Boundary: unproven: objmap low; game flag bytes gNastyGame..a and their getters, sky colour setters, state helpers at 0x54c250-0x54d8f0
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
#include "GameFlags.h"
float gGameAccelerationConst_GameFlags1 = 0.0004f; // 0x93f80c
class CEntity;
class CPed;
void Func_7646e0(int n);                                 // 0x7646e0
void Func_764920(int n);                                 // 0x764920
int RsCameraBeginUpdate(RwCamera* cam);                    // 0x6372a0
void DefinedState();         // 0x7612a0
void Sprite2dInitPerFrame(); // 0x756aa0
extern CAudioEngine AudioEngine;               // 0x93c998
int RsCameraBeginUpdate(RwCamera* cam);                    // 0x6372a0: begin frame
void DefinedState();                                    // 0x7612a0
void FontRender();                                     // 0x737b80
void Func_541b70();                                    // 0x541b70
void Func_761290();                                    // 0x761290
void ShowFrame(RwCamera* cam);                           // 0x637290: show raster
extern int gScreenH;                                             // 0xca3db4
extern CAudioEngine AudioEngine;                          // 0x93c998
extern int gScreenH;                         // 0xca3db4
void FontRender();                        // 0x737b80
extern char gCutsceneRunning;               // 0xbd6f3d
extern float gTimeStep; // 0xc0fd50
extern float gTimeStep;        // 0xc0fd50
extern char gCutsceneRunning;            // 0xbd6f3d
extern int gScreenH;             // 0xca3db4


struct RwRect;



// Three flags set together by 0x54d6a0..0x54d700 (0x77a670 picks one from the system languages:
// German -> 0x54d700, French -> 0x54d6e0).
// names: Android CLocalisation::nastyGame / germanGame / frenchGame (same setters)
char gNastyGame; // 0xbffed8
char gGermanGame; // 0xbffed9
char gFrenchGame; // 0xbffeda
void Sprite2dInitPerFrame();                                           // 0x756aa0
void Func_541b70();                                                    // 0x541b70
void Func_761290();                                                    // 0x761290
void ShowFrame(RwCamera* cam);                                           // 0x637290
extern int gScreenH;                                                   // 0xca3db4
// 0x89aaf0 target: ??__EgGameAccelerationConstX10_GameFlags1@@YAXXZ
float gGameAccelerationConstX10_GameFlags1 = gGameAccelerationConst_GameFlags1 * 10.0; // 0xbfed38
float gGameAccelerationConst_GameFlags2 = 0.0004f; // 0x93f824
// 0x89ab10 target: ??__EgGameAccelerationConstX10_GameFlags2@@YAXXZ
float gGameAccelerationConstX10_GameFlags2 = gGameAccelerationConst_GameFlags2 * 10.0; // 0xbff248
float gGameAccelerationConst_GameFlags3 = 0.0004f; // 0x93f8a4
// 0x89ab60 target: ??__EgGameAccelerationConstX10_GameFlags3@@YAXXZ
float gGameAccelerationConstX10_GameFlags3 = gGameAccelerationConst_GameFlags3 * 10.0; // 0xbffbf8
float gGameAccelerationConst_GameFlags4 = 0.0004f; // 0x93fccc
// 0x89ab80 target: ??__EgGameAccelerationConstX10_GameFlags4@@YAXXZ
float gGameAccelerationConstX10_GameFlags4 = gGameAccelerationConst_GameFlags4 * 10.0; // 0xbffc20
float gGameAccelerationConst_GameFlags5 = 0.0004f; // 0x93fd50
// 0x89abc0 target: ??__EgGameAccelerationConstX10_GameFlags5@@YAXXZ
float gGameAccelerationConstX10_GameFlags5 = gGameAccelerationConst_GameFlags5 * 10.0; // 0xbfff3c
float gGameAccelerationConst_GameFlags6 = 0.0004f; // 0x940024
// 0x89ac00 target: ??__EgGameAccelerationConstX10_GameFlags6@@YAXXZ
float gGameAccelerationConstX10_GameFlags6 = gGameAccelerationConst_GameFlags6 * 10.0; // 0xc007e0

// 0x54c250
bool Func_54c250() { return gCurrArea == 0; }

// 0x54c260
bool CanSeeWaterFromCurrArea() {
    return gCurrArea == 0 || gCurrArea == 5;
}

// 0x54c2f0
void Func_54c2f0(int unused, bool flush) {
    if (FindPlayerPed(0) && flush) {
        Func_7646e0(100);
        Func_764920(200);
    }
}

// 0x54c670
void Func_54c670(int) {
    Func_7646e0(100);
    Func_764920(200);
}

// 0x54d6a0
void Func_54d6a0() {
    gNastyGame = 1;
    gGermanGame = 0;
    gFrenchGame = 0;
}

// 0x54d6c0
void SetNormalGame() {
    gNastyGame = 1;
    gFrenchGame = 0;
    gGermanGame = 0;
}

// 0x54d6e0
void SetFrenchGame() {
    gFrenchGame = 1;
    gGermanGame = 0;
    gNastyGame = 1;
}

// 0x54d700
void Func_54d700() {
    gGermanGame = 1;
    gFrenchGame = 0;
    gNastyGame = 0;
}

// 0x54d720
bool GermanGame() { return gGermanGame ? true : false; }


// 0x54d740
bool IsMetric() { return gMenu.m_PrefsLanguage ? true : false; }

// 0x54d750
bool BloodOn() { return true; }

// 0x54d790
bool CLocalisation::KickingWhenDown() { return true; }

// 0x54d7a0
bool GetIsOnScreenComplex() { return gNastyGame ? true : false; }

// 0x54d7b0
bool CLocalisation::KnockDownPeds() { return gNastyGame ? true : false; }

// 0x54d7c0
char Func_54d7c0() { return (char)(gNastyGame ? true : false); }

// 0x54d7d0
bool Func_54d7d0() { return gNastyGame ? true : false; }

// 0x54d7e0
bool Func_54d7e0() { return gNastyGame ? true : false; }

// 0x54d7f0
bool CLocalisation::PedsOnFire() { return gNastyGame ? true : false; }

// begins a frame cleared to (r, g, b) and, with alpha, covered by a rectangle of (r2, g2, b2, a)
// 0x54d8d0
void Func_54d8d0(unsigned short red) { gCurColours.m_nSkyBottomRed = red; }

// 0x54d8e0
void Func_54d8e0(unsigned short green) { gCurColours.m_nSkyBottomGreen = green; }

// 0x54d8f0
void Func_54d8f0(unsigned short blue) { gCurColours.m_nSkyBottomBlue = blue; }

// the object is not identifiable: its dtor is empty

// Small out-of-line accessors recovered from retail; original owning type is unestablished.
// 0x54d8b0
float Func_54d8b0() { return gCurColours.m_fFarClip; }

// 0x54d8c0
float Func_54d8c0() { return gCurColours.m_fFogStart; }


// Constant-return routines retained by retail; original owning type is unestablished.
// 0x54d760
char Func_54d760() { return 1; }

// 0x54d780
char Func_54d780() { return 1; }

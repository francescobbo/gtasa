// Boundary: unproven: objmap low; angle and quadratic helpers at 0x54ca40-0x54ce50 plus 0x54c9d0 and 0x54ced0 (neighbours by address)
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
class CEntity;
class CPed;
extern float g_ccef24;                                   // 0xccef24
float Func_734240();                                   // 0x734240
extern float g_ccef30;                                 // 0xccef30
int RsCameraBeginUpdate(RwCamera* cam);                    // 0x6372a0
void Sprite2dInitPerFrame();                                           // 0x756aa0
void Func_541b70();                                                    // 0x541b70
void Func_761290();                                                    // 0x761290
void ShowFrame(RwCamera* cam);                                           // 0x637290
extern int gScreenH;                                                   // 0xca3db4
void Func_7612a0();         // 0x7612a0
float Func_734240();         // 0x734240
void Sprite2dInitPerFrame(); // 0x756aa0
extern CAudioEngine AudioEngine;               // 0x93c998
int RsCameraBeginUpdate(RwCamera* cam);                    // 0x6372a0: begin frame
void Func_7612a0();                                    // 0x7612a0
void FontRender();                                     // 0x737b80
void Func_541b70();                                    // 0x541b70
void Func_761290();                                    // 0x761290
void ShowFrame(RwCamera* cam);                           // 0x637290: show raster
extern float g_ccef30;                                 // 0xccef30: aspect ratio
extern int gScreenH;                                             // 0xca3db4
extern CAudioEngine AudioEngine;                          // 0x93c998
extern int gScreenH;                         // 0xca3db4
void FontRender();                        // 0x737b80
extern char g_bd6f3d;               // 0xbd6f3d
extern float gTimeStep; // 0xc0fd50
extern float gTimeStep;        // 0xc0fd50
extern char g_bd6f3d;            // 0xbd6f3d
extern int gScreenH;             // 0xca3db4
extern float g_ccef24;           // 0xccef24


struct RwRect;



// x clamped to [-25, 25], then wrapped into [-pi, pi)
// 0x54ca40
float LimitAngle(float x) {
    if (x < -25.0)
        x = -25.0f;
    if (x > 25.0)
        x = 25.0f;
    while (x >= PI)
        x -= 2 * PI;
    while (x < -PI)
        x += 2 * PI;
    return x;
}

// the angle (0..2pi) of the direction (x, y)
// the heading from (x1, y1) to (x2, y2) (re3: CGeneral::GetRadianAngleBetweenPoints)
// 0x54cae0
float GetRadianAngleBetweenPoints_54cae0(float x1, float y1, float x2, float y2) {
    float x = x2 - x1;
    float y = y2 - y1;
    if (y == 0.0f)
        y = 0.0001f;
    if (x > 0.0f) {
        if (y > 0.0f)
            return (float)(HALF_PI + (HALF_PI - atanf(x / y)));
        return (float)(HALF_PI - (atanf(x / y) + HALF_PI));
    }
    if (y > 0.0f)
        return (float)(-HALF_PI - (atanf(x / y) + HALF_PI));
    return (float)((HALF_PI - atanf(x / y)) - HALF_PI);
}

// 0x54cbd0
float GetATanOfXY(float x, float y) {
    if (x == 0.0f && y == 0.0f)
        return 0.0f;

    // The original uses double constants rounded to float precision.
    const double halfPi = HALF_PI;
    const double pi = PI;
    const double threeHalfPi = (PI * 3.0f / 2.0f);
    const double twoPi = TWO_PI;

    float ax = x < 0.0f ? -x : x;
    float ay = y < 0.0f ? -y : y;
    if (ax < ay) {
        if (y > 0.0f) {
            if (x > 0.0f)
                return (float)(halfPi - atanf(x / y));
            return (float)(halfPi + atanf(-x / y));
        }
        if (x > 0.0f)
            return (float)(threeHalfPi + atanf(x / -y));
        return (float)(threeHalfPi - atanf(x / y));
    }
    if (y > 0.0f) {
        if (x > 0.0f)
            return atanf(y / x);
        return (float)(pi - atanf(y / -x));
    }
    if (x > 0.0f)
        return (float)(twoPi - atanf(-y / x));
    return (float)(pi + atanf(y / x));
}

// optional gta3.ini in the game folder: two scale factors
// the node heading (0..7, 45 degree steps from north) of the direction (x, y) (re3:
// CGeneral::GetNodeHeadingFromVector)
// 0x54cd90
unsigned char GetNodeHeadingFromVector(float x, float y) {
    float a = GetRadianAngleBetweenPoints_54cae0(x, y, 0.0f, 0.0f);
    if (a < 0.0f)
        a = (float)(a + TWO_PI);
    a = (float)(TWO_PI - a + (PI / 8.0f));
    if (a >= TWO_PI)
        a = (float)(a - TWO_PI);
    return (unsigned char)(short)floor((float)(a / TWO_PI * 8.0));
}

// the real roots of a x^2 + b x + c (false if none)
// 0x54ce50
bool SolveQuadratic(float a, float b, float c, float* x1, float* x2) {
    float d = (float)(b * b - a * 4.0 * c);
    if (d < 0.0f)
        return false;
    float s = sqrtf(d);
    *x2 = (float)((s - b) * 0.5 / a);
    *x1 = (float)(0.5 * (-b - s) / a);
    return true;
}

// 0x54c9d0
float Func_54c9d0(float param_1) {
    while (param_1 >= 1.8e+02f)
        param_1 -= 360.0;
    if (param_1 < -1.8e+02f) {
        do
            param_1 += 360.0;
        while (param_1 < -1.8e+02f);
    }
    return param_1;
}
// 0x54ced0
float Draft_54ced0(float x1, float y1, float x2, float y2) {
    return (float)(GetRadianAngleBetweenPoints_54cae0(x1, y1, x2, y2) * 57.2957763671875);
}

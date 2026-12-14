// Boundary: unproven: the Draft_ functions at 0x54f150-0x54f6a0 (CPlaceable-area helpers; address neighbours, no class proof)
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
char gDraft_bfff50[128]; // 0xbfff50
char gDraft_bfffd0[128]; // 0xbfffd0
class CEntity;
class CPed;
extern float gLODDistance;                                   // 0xccef24
float Func_734240();                                   // 0x734240
extern float gAspectRatio;                                 // 0xccef30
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
extern float gAspectRatio;                                 // 0xccef30: aspect ratio
extern int gScreenH;                                             // 0xca3db4
extern CAudioEngine AudioEngine;                          // 0x93c998
extern int gScreenH;                         // 0xca3db4
void FontRender();                        // 0x737b80
extern char gCutsceneRunning;               // 0xbd6f3d
extern float gTimeStep; // 0xc0fd50
extern float gTimeStep;        // 0xc0fd50
extern char gCutsceneRunning;            // 0xbd6f3d
extern int gScreenH;             // 0xca3db4
extern float gLODDistance;           // 0xccef24
void Func_541b60(const char* str);         // 0x541b60


struct RwRect;



// 0x54f150
void Draft_54f150(int param_1, char* param_2) {
    bool neg = param_1 < 0;
    if (neg) {
        *param_2 = '-';
        param_1 = -param_1;
    }
    short digits = 1;
    short s = (short)param_1;
    while (s > 9) {
        s = (short)(s / 10);
        digits++;
    }
    short offset = neg ? 1 : 0;
    if (digits > 0) {
        char* p = param_2 + offset + digits - 1;
        int v = param_1;
        for (int i = digits; i != 0; i--) {
            *p-- = (char)(v % 10) + '0';
            v /= 10;
        }
    }
    param_2[offset + digits] = '\0';
}

// 0x54f200
void Draft_54f200(int param_1) {
    Draft_54f150(param_1, gDraft_bfffd0);
    Func_541b60(gDraft_bfffd0);
}

// 0x54f220
void Draft_54f220(int param_1, int param_2) {
    Draft_54f150(param_1, gDraft_bfffd0);
    strcat(gDraft_bfffd0, "  ");
    Draft_54f150(param_2, gDraft_bfff50);
    strcat(gDraft_bfffd0, gDraft_bfff50);
    Func_541b60(gDraft_bfffd0);
}

// 0x54f2b0
void Draft_54f2b0(int param_1, int param_2, int param_3) {
    Draft_54f150(param_1, gDraft_bfffd0);
    strcat(gDraft_bfffd0, "  ");
    Draft_54f150(param_2, gDraft_bfff50);
    strcat(gDraft_bfffd0, gDraft_bfff50);
    strcat(gDraft_bfffd0, "  ");
    Draft_54f150(param_3, gDraft_bfff50);
    strcat(gDraft_bfffd0, gDraft_bfff50);
    Func_541b60(gDraft_bfffd0);
}

// 0x54f3a0
void Draft_54f3a0(int param_1, int param_2, int param_3, int param_4) {
    Draft_54f150(param_1, gDraft_bfffd0);
    strcat(gDraft_bfffd0, "  ");
    Draft_54f150(param_2, gDraft_bfff50);
    strcat(gDraft_bfffd0, gDraft_bfff50);
    strcat(gDraft_bfffd0, "  ");
    Draft_54f150(param_3, gDraft_bfff50);
    strcat(gDraft_bfffd0, gDraft_bfff50);
    strcat(gDraft_bfffd0, "  ");
    Draft_54f150(param_4, gDraft_bfff50);
    strcat(gDraft_bfffd0, gDraft_bfff50);
    Func_541b60(gDraft_bfffd0);
}

// 0x54f4f0
void Draft_54f4f0(int param_1, int param_2, int param_3, int param_4, int param_5) {
    Draft_54f150(param_1, gDraft_bfffd0);
    strcat(gDraft_bfffd0, "  ");
    Draft_54f150(param_2, gDraft_bfff50);
    strcat(gDraft_bfffd0, gDraft_bfff50);
    strcat(gDraft_bfffd0, "  ");
    Draft_54f150(param_3, gDraft_bfff50);
    strcat(gDraft_bfffd0, gDraft_bfff50);
    strcat(gDraft_bfffd0, "  ");
    Draft_54f150(param_4, gDraft_bfff50);
    strcat(gDraft_bfffd0, gDraft_bfff50);
    strcat(gDraft_bfffd0, "  ");
    Draft_54f150(param_5, gDraft_bfff50);
    strcat(gDraft_bfffd0, gDraft_bfff50);
    Func_541b60(gDraft_bfffd0);
}

// 0x54f6a0
void Draft_54f6a0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6) {
    Draft_54f150(param_1, gDraft_bfffd0);
    strcat(gDraft_bfffd0, "  ");
    Draft_54f150(param_2, gDraft_bfff50);
    strcat(gDraft_bfffd0, gDraft_bfff50);
    strcat(gDraft_bfffd0, "  ");
    Draft_54f150(param_3, gDraft_bfff50);
    strcat(gDraft_bfffd0, gDraft_bfff50);
    strcat(gDraft_bfffd0, "  ");
    Draft_54f150(param_4, gDraft_bfff50);
    strcat(gDraft_bfffd0, gDraft_bfff50);
    strcat(gDraft_bfffd0, "  ");
    Draft_54f150(param_5, gDraft_bfff50);
    strcat(gDraft_bfffd0, gDraft_bfff50);
    strcat(gDraft_bfffd0, "  ");
    Draft_54f150(param_6, gDraft_bfff50);
    strcat(gDraft_bfffd0, gDraft_bfff50);
    Func_541b60(gDraft_bfffd0);
}

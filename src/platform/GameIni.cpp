// Boundary: unproven: objmap low; the gta3.ini reader (Func_54cf20) and its two scale globals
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
#include "FileIO.h"
#include "CarCtrl.h"
#include "Crime.h"
#include "Font.h"
#include "PedPopulation.h"
#include "SaveFiles.h"
#include "Stats.h"
#include "GameIni.h"
class CEntity;
class CPed;


struct RwRect;



float g_93f8b4_54c = 1.0f; // 0x93f8b4
float g_93f8b8_54c = 1.0f; // 0x93f8b8
// 0x54cf20
void Func_54cf20() {
    SetWorkDir("");
    FILE* f = FileOpen("gta3.ini", "r");
    if (f) {
        FileReadLine(f, gStatNameBuf, 200);
        sscanf(gStatNameBuf, "%f", &g_93f8b4_54c);
        if (0.5 > g_93f8b4_54c) g_93f8b4_54c = 0.5f;
        if (3.0 < g_93f8b4_54c) g_93f8b4_54c = 3.0f;
        FileReadLine(f, gStatNameBuf, 200);
        sscanf(gStatNameBuf, "%f", &g_93f8b8_54c);
        if (0.5 > g_93f8b8_54c) g_93f8b8_54c = 0.5f;
        if (3.0 < g_93f8b8_54c) g_93f8b8_54c = 3.0f;
        FileClose(f);
    }
    gMaxNumberOfPedsInUse = 0x19;
    gMaxNumberOfCarsInUse = 0xc;
}

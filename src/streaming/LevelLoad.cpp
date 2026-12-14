// Boundary: unproven: objmap high at 0x5483f0; col buffer loader and object instance loader (0x5483f0-0x548620, 0x548620-0x548680)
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


struct RwRect;


extern CColPool* gColPool;                 // 0x9e055c
unsigned HashKeyUpper(const char* s);                                            // 0x54d090
CBaseModelInfo* GetModelInfoInRange(const char* name, int minId, int maxId);         // 0x4cfa80
bool SetProcObjFlag(CBaseModelInfo* mi);                                                       // 0x5f7390

// a streamed .col (after the first time): each entry reloads the col model of its model (found by
// id, else by name within the slot's id range)
// 0x5483f0
bool LoadColFromBuffer_5483f0(const char* buf, int size, unsigned char slot) {
    CBaseModelInfo* mi = 0;
    while (size > 8) {
        const int* h = (const int*)buf;
        int len = h[1];
        size -= 8;
        int ver;
        switch (h[0]) {
            case 0x4c4c4f43: ver = 0; break;
            case 0x324c4f43: ver = 1; break;
            case 0x334c4f43: ver = 2; break;
            case 0x344c4f43: ver = 3; break;
            default: return true;
        }
        char name[0x18];
        memcpy(name, buf + 8, 0x16);
        unsigned id = ((const CColFileHeader*)buf)->id;
        const char* body = buf + 0x20;
        mi = id < 20000 ? gModelInfos[id] : 0;
        if (!mi || mi->m_nKey != HashKeyUpper(name)) {
            int minId = gColPool->flags[slot].free ? 0 : gColPool->objects[slot].minId;
            int maxId = gColPool->flags[slot].free ? 0 : gColPool->objects[slot].maxId;
            mi = GetModelInfoInRange(name, minId, maxId);
        }
        if (mi && ((mi->m_nFlags >> 7) & 1)) {
            CColModel* col = mi->m_pColModel;
            if (!col) {
                col = new CColModel;
                mi->SetColModel(col, true);
            }
            switch (ver) {
                case 0: LoadCollisionModel(body, col, name); break;
                case 1: LoadCollisionModelVer2(body, len - 0x18, col, name); break;
                case 2: LoadCollisionModelVer3(body, len - 0x18, col, name); break;
                case 3: LoadCollisionModelVer4(body, len - 0x18, col, name); break;
            }
            col->m_colSlot = (char)slot;
            if (mi->GetModelType() == 1)
                SetProcObjFlag(mi);
        }
        buf += len + 8;
        size -= len;
    }
    return true;
}

CEntity* CreateEntityForInstance(CFileObjectInstance* inst, const char* name); // 0x548020
// inst line: "id model area x y z qx qy qz qw lod"
// 0x548620
CEntity* LoadObjectInstance(const char* l) {
    CFileObjectInstance inst;
    char name[24];
    sscanf(l, "%d %s %d %f %f %f %f %f %f %f %d", &inst.model, name, &inst.flags, &inst.pos[0], &inst.pos[1],
           &inst.pos[2], &inst.rot[0], &inst.rot[1], &inst.rot[2], &inst.rot[3], &inst.lod);
    return CreateEntityForInstance(&inst, name);
}

// Current directory with a trailing backslash.

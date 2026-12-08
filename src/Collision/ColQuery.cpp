// Boundary: unproven: objmap low; collision-model queries (0x54bfe0 CColTriangle, Draft_54ba50, Draft_54c010) at the end of the unit
// floating range; this unit takes the low end). Evidence: 0x54b9e0 calls 0x54e240 (LoadingScreen, 0x54c4d0-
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
#include "FileIO.h"
#include "GameFlags.h"
#include "TextFunctions.h"
#include "RwHelpers.h"
extern unsigned int gDraft_bffbb4; // 0xbffbb4 (defined in GameStep.cpp)
void Func_469dd0();                                                  // 0x469dd0
void ProcessScripts();                                               // 0x46ef30
void Sprite2dInitPerFrame();   // 0x756aa0
void ProcessScripts();                          // 0x46ef30
extern char g_bd6f3d;                           // 0xbd6f3d
extern float gTimeStep;                      // 0xc0fd50
void* RwMemoryMove(void* a0); // 0x778760
extern CRealTimeShadowManager gRealTimeShadows; // 0xcdb260
class CEntity;
extern float g_ccef24;                                   // 0xccef24
void Draft_54ba50();                                     // 0x54ba50
void* RwMemoryMove(void* a0);                            // 0x778760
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
extern char g_bd6f3d;            // 0xbd6f3d
extern int gScreenH;             // 0xca3db4
extern float g_ccef24;           // 0xccef24
void ClearSkidmarks();                     // 0x74c940
void Func_407fb0(char a0);                                                                                                                                                   // 0x407fb0
void Func_4225b0();                        // 0x4225b0
void Func_43f6f0();                        // 0x43f6f0
void Func_446780();                        // 0x446780
void Func_45dbd0();                        // 0x45dbd0
void Func_464ef0();                        // 0x464ef0
char Func_53ae90(int a0);                                                                                                                                                    // 0x53ae90
void Func_56bed0();                        // 0x56bed0
void Func_57a5b0();                        // 0x57a5b0
void Func_57abf0();                        // 0x57abf0
void Func_57add0();                        // 0x57add0
void Func_5948e0();                        // 0x5948e0
void Func_59f350();                        // 0x59f350
void Func_5d8f70(int);                                                                                                                                                       // 0x5d8f70
void Func_5d95f0();                        // 0x5d95f0
int Func_5fa680();                                                                                                                                                           // 0x5fa680
void Func_5fac50();                        // 0x5fac50
void Func_624350();                        // 0x624350
void Func_638000();                        // 0x638000
void Func_6cc7e0();                        // 0x6cc7e0
void Func_6f45e0();                        // 0x6f45e0
void Func_6f52c0();                        // 0x6f52c0
int Func_6f8e10();                                                                                                                                                           // 0x6f8e10
void Func_734230(float f);                                                                                                                                                   // 0x734230
void Func_740290();                        // 0x740290
void Func_75cad0();                        // 0x75cad0
void Func_76d610();                        // 0x76d610
void InitAtStartOfGame();                        // 0x443e60
void InitCheckpoints();                    // 0x752ff0
void InitGarages();                        // 0x44bb60
void InitLights();                         // 0x738350
void InitObjGroups();                      // 0x735310
void InitPopulation();                     // 0x62e7d0
void InitRadar();                          // 0x5a5800
void InitRoadBlocks();                     // 0x465b10
void InitScriptSounds();                   // 0x75b090
void InitScripts();                        // 0x46dbb0
void InitStats();                          // 0x572b60
void InitTrains();                         // 0x7077a0
void ReleasePedSlots();             // 0x40c220
extern char g_bffc14;            // 0xbffc14
extern char g_bffc15;            // 0xbffc15
extern char g_c100bb; // 0xc100bb

// ---- one record's frame (0x54a290). Record (0x28): field_0 +0 (1 active, 2 script, 8, 0x10), position
// +4, entity on fire +0x10 (a reference), creator +0x14, end time +0x18, strength +0x1c (grows
// towards 3), generations +0x20 (signed byte), visibility radius +0x21, fx system +0x24
extern float gTimeStep;        // 0xc0fd50
static CVector* EntityPos_54a2(CPlaceable* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }

// 0x54bfe0
bool Func_54bfe0(CColTriangle** param_1) {
    void* iVar1;
    CColTriangle* v = *param_1;

    if (v != 0) {
        gDraft_bffbb4 = gDraft_bffbb4 + 1;
        iVar1 = RwMemoryMove(v);
        if (iVar1 != *param_1) {
            *param_1 = (CColTriangle*)iVar1;
            return true;
        }
    }
    return false;
}

// 0x54ba50
void Draft_54ba50() {
    gCamera.Func_5d99d0();
    InitAtStartOfGame();
    Func_446780();
    Func_57add0();
    gCamera.Func_5d99d0();
    gCamera.SetRwCamera(gRwCamera);
    ClearSkidmarks();
    Func_75cad0();
    Func_638000();
    Func_57abf0();
    Func_6cc7e0();
    Func_464ef0();
    Func_740290();
    g_c100bb = 0;
    Func_5948e0();
    InitRadar();
    Func_4225b0();
    gPaths.Func_451fa0();
    Func_5d8f70(0);
    Func_5d95f0();
    Func_734230(120.0f);
    g_ccef24 = 500.0f;
    gCurrArea = 0;
    Func_5fac50();
    Func_76d610();
    InitPopulation();
    CPlayerInfo* p = gPlayerInfos;
    for (int n = 2; n != 0; n--) {
        p->Clear();
        p++;
    }
    gPlayerIndex = 0;
    InitLights();
    g_bffc15 = 0;
    g_bffc14 = 0;
    InitScripts();
    Func_59f350();
    Func_5fa680();
    Func_57a5b0();
    Func_53ae90(1000);
    Func_6f45e0();
    Func_6f8e10();
    InitObjGroups();
    Func_43f6f0();
    InitStats();
    InitGarages();
    InitRoadBlocks();
    Func_407fb0(0);
    InitCheckpoints();
    Func_56bed0();
    InitScriptSounds();
    Func_624350();
    Func_45dbd0();
    gFireManager.Init();
    g_interiorMan.Init();
    g_c44d20.Init();
    g_waterCreatureMan.Init();
    gRealTimeShadows.Init();
    ReleasePedSlots();
    AudioEngine.ResetStatistics();
    if (gMenu.field_60 == 0) {
        Func_6f52c0();
        Func_469dd0();
        ProcessScripts();
        gCamera.Func_5397c0();
        InitTrains();
    }
    CPad::GetPad(0)->Clear(1, 1);
    CPad::GetPad(1)->Clear(1, 1);
}

// 0x54c010
bool Draft_54c010(CColModel* param_1, char param_2) {
    CColData* p = param_1->m_pColData;
    if (p == 0)
        return 0;
    if ((param_1->m_flags & 2) == 0) {
        if (p->m_pSpheres != 0) {
            gDraft_bffbb4++;
            void* n = RwMemoryMove(p->m_pSpheres);
            if (n != p->m_pSpheres) {
                p->m_pSpheres = (CColSphere*)n;
                if (param_2)
                    return 1;
            }
        }
        if (p->field_10 != 0) {
            gDraft_bffbb4++;
            void* n = RwMemoryMove(p->field_10);
            if (n != p->field_10) {
                p->field_10 = (char*)n;
                if (param_2)
                    return 1;
            }
        }
        if (p->m_pBoxes != 0) {
            gDraft_bffbb4++;
            void* n = RwMemoryMove(p->m_pBoxes);
            if (n != p->m_pBoxes) {
                p->m_pBoxes = (CColBox*)n;
                if (param_2)
                    return 1;
            }
        }
        if (p->m_pVertices != 0) {
            gDraft_bffbb4++;
            void* n = RwMemoryMove(p->m_pVertices);
            if (n != p->m_pVertices) {
                p->m_pVertices = n;
                if (param_2)
                    return 1;
            }
        }
        if (Func_54bfe0(&p->m_pTriangles) && param_2)
            return 1;
    } else {
        CColData* n = (CColData*)RwMemoryMove(p);
        if (n != p) {
            param_1->m_pColData = n;
            intptr_t diff = (intptr_t)n - (intptr_t)p;
            if (n->m_pSpheres != 0) n->m_pSpheres = (CColSphere*)((intptr_t)n->m_pSpheres + diff);
            if (n->m_pBoxes != 0) n->m_pBoxes = (CColBox*)((intptr_t)n->m_pBoxes + diff);
            if (n->field_10 != 0) n->field_10 += diff; // char*: byte offsets, as the int add was
            if (n->m_pVertices != 0) n->m_pVertices = (char*)n->m_pVertices + diff;
            if (n->m_pTriangles != 0) n->m_pTriangles = (CColTriangle*)((intptr_t)n->m_pTriangles + diff);
            if (n->m_pTrianglePlanes != 0) {
                CLinkNode<CColData*>* link = n->GetLinkPtr();
                link->data = n;
            }
            p = n;
            if (param_2)
                return 1;
        }
    }
    if (p->m_pTrianglePlanes != 0) {
        gDraft_bffbb4++;
        void* n = RwMemoryMove(p->m_pTrianglePlanes);
        if (n != p->m_pTrianglePlanes) {
            p->m_pTrianglePlanes = n;
            if (param_2)
                return 1;
        }
    }
    return 0;
}

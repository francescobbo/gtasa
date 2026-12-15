// Boundary: unproven: objmap low at 0x54c190..0x54c4d0; game shutdown and new game (0x54b9e0), one game step (0x54bc50) and the helpers between them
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
#include "Game.h"
class CEntity;
bool InitialiseOnceBeforeRW();                                       // 0x54b8c0
void FinalShutdown();                                       // 0x54b990
extern float gLODDistance;                                   // 0xccef24
void Func_7646e0(int n);                                 // 0x7646e0
void Func_764920(int n);                                 // 0x764920
DWORD TimerRead();                                       // 0x57a890
unsigned TimerFreq();                                    // 0x57a840
void Func_54b8e0();                                      // 0x54b8e0
void* RwMemoryMove(void* a0);                            // 0x778760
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
void SetRecipNearClip();          // 0x7569a0
void Sprite2dInitPerFrame(); // 0x756aa0
void InitFontPerFrame();          // 0x737110
void UpdatePads();          // 0x552d70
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
void ProcessGameStep();                   // 0x54bc50
extern char gCutsceneRunning;               // 0xbd6f3d
extern float gTimeStep; // 0xc0fd50
extern char gCutsceneRunning;            // 0xbd6f3d
extern int gScreenH;             // 0xca3db4
extern float gLODDistance;           // 0xccef24
void Func_548680();                        // 0x548680
void Func_406c40(int channels); // 0x406c40 (Core/Rect.cpp): file/stream setup
void Func_552b60();             // 0x552b60
void Func_7785f0();             // 0x7785f0 (empty)

// ---- one record's frame (0x54a290). Record (0x28): field_0 +0 (1 active, 2 script, 8, 0x10), position
// +4, entity on fire +0x10 (a reference), creator +0x14, end time +0x18, strength +0x1c (grows
// towards 3), generations +0x20 (signed byte), visibility radius +0x21, fx system +0x24
extern float gTimeStep;        // 0xc0fd50
static CVector* EntityPos_54a2(CPlaceable* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }

// 0x54b850
void Func_54b850(float value) { gLODDistance = value; }

// name: Android CGame::InitialiseOnceBeforeRW
// 0x54b8c0
bool InitialiseOnceBeforeRW() {
    Func_7785f0();
    Func_548680();
    Func_406c40(5);
    Func_552b60();
    return true;
}

void FreeLoadingSprites_54b(int unused);                // 0x59c820
void FreeHudSprites_54b();                              // 0x5948b0
void FreeFontSprites_54b(bool buttonsOnly);             // 0x7360e0
void Func_73e840();                                     // 0x73e840
void Func_761270();                                     // 0x761270
RpWorld* RemoveWorldLights_54b(RpWorld* world);               // 0x7625a0
void FreeRenderBuffers_54b();                           // 0x767620
void DestroyCameraAndRasters(RwCamera* camera);                         // 0x763e50
void FreeD3dPools_54b();                                // 0x764b60
void Func_740260();                                     // 0x740260
extern RwMatrix* gTmpMatrixA;                              // 0xbffbf0
extern RwMatrix* gTmpMatrixB;                              // 0xbffbf4

// 0x54b8e0
void Func_54b8e0() {
    RwMatrixDestroy(gTmpMatrixA);
    RwMatrixDestroy(gTmpMatrixB);
    FreeLoadingSprites_54b(0);
    FreeHudSprites_54b();
    FreeFontSprites_54b(false);
    for (int i = 0; i < 2; ++i)
        gPlayerInfos[i].DestroyTexture();
    Func_73e840();
    Func_761270();
    RemoveWorldLights_54b(gWorld);
    FreeRenderBuffers_54b();
    RpWorldRemoveCamera(gWorld, gRwCamera);
    RpWorldDestroy(gWorld);
    DestroyCameraAndRasters(gRwCamera);
    gWorld = 0;
    gRwCamera = 0;
    FreeD3dPools_54b();
    Func_740260();
}

void FreeSharedCollision();                 // 0x41c650
void FreeTextureDictionaryPool();           // 0x766640
void FreePedStats();                        // 0x6251f0
extern CText gText;                         // 0x949960
void CloseStreamChannels();                 // 0x4063f0

// name: Android CGame::FinalShutdown
// 0x54b990
void FinalShutdown() {
    gPaths.UnloadAll();
    FreeSharedCollision();
    FreeTextureDictionaryPool();
    FreePedStats();
    gText.Unload(false);
    CloseStreamChannels();
}



// Sets 0xc3396b unless 0xc33a1d or 0xc33994 (called from the window procedure).
// name: behaviour: WM_SETFOCUS handler, opens the menu on the next frame
// 0x54b9c0
void ActivateMenuOnFocus() {
    if (!gMenu.m_MainMenu && !gMenu.InOptionsMenu)
        gMenu.m_bActivateMenuNextFrame = 1;
}

void Func_7646e0(int n);                                             // 0x7646e0
void Func_764920(int n);                                             // 0x764920
void startCache();                                                  // 0x5cd7d0
void LoadLevel(const char* dat);                              // 0x5d3d30: IDE / IPL / ... list file
void EndColAccelCache();                                             // 0x5cd110
bool InitStencilShadowObjects();                                                  // 0x7587d0
void LoadingScreen(const char* title, const char* text, const char*); // 0x54e240
void StartTestScript();                                                  // 0x469dd0
void ProcessScripts();                                               // 0x46ef30
// new game: loads the level list (DEFAULT.DAT, then dat) and starts the scripts
// name: Android CGame::Initialise(pDatFile)
// 0x54b9e0
bool CGame::Initialise(const char* dat) {
    Init1(dat);
    startCache();
    LoadLevel("DATA\\DEFAULT.DAT");
    LoadLevel(dat);
    EndColAccelCache();
    Init2(dat);
    InitStencilShadowObjects();
    LoadingScreen("Loading the Game", "Start script", 0);
    StartTestScript();
    ProcessScripts();
    gCamera.Process();
    Init3(dat);
    return true;
}

// ---- game process (placeholders for the subsystems it updates, by address)
DWORD TimerRead();      // 0x57a890
unsigned TimerFreq(); // 0x57a840
void UpdatePads();            // 0x552d70
void SetRecipNearClip();            // 0x7569a0
void Sprite2dInitPerFrame();   // 0x756aa0
void InitFontPerFrame();            // 0x737110
void Update();                 // 0x40f870
void Func_4dfe90();            // 0x4dfe90
extern char gCutsceneProcessing;          // 0xbd6f3e
void Func_586900();            // 0x586900
void Func_6391f0();            // 0x6391f0
extern int gNumWindModifiers;                            // 0xd0d108
void DoCheats();                                // 0x43bf50
void Func_53b020();                             // 0x53b020
void UpdateWeather();                      // 0x75df20
void ProcessScripts();                          // 0x46ef30
void Func_410780();                             // 0x410780
void Func_705b80();                             // 0x705b80
void UpdateHelis();                             // 0x6fc2b0
void UpdateSkidmarks();                             // 0x74c970
void UpdatePieces();                             // 0x738ba0
void Func_57b460();                             // 0x57b460
void UpdateFireGridCell();                             // 0x549960
void Func_4a0890();                             // 0x4a0890
void Func_6345c0(char generate);                // 0x6345c0
void Func_76d670();                             // 0x76d670
extern char gCutsceneRunning;                           // 0xbd6f3d
void Process_6f5240();                          // 0x6f5240
void Func_6f52e0();                             // 0x6f52e0
void Func_72b400();                             // 0x72b400
void Func_735bc0();                             // 0x735bc0
void Func_75c8c0();                             // 0x75c8c0
void Func_57adb0();                             // 0x57adb0
void UpdateReplay();                             // 0x464da0
void Func_581770();                             // 0x581770
char gSkipProcessThisFrame; // 0xc0fd7d name: Android CTimer::bSkipProcessThisFrame
void Update_4256d0();                           // 0x4256d0
void UpdateGarages_450010();                      // 0x450010
void UpdateEntryExits();                             // 0x443960
void Func_4a2820();                             // 0x4a2820
void UpdateBirds();                             // 0x72a630
void Func_753180();                             // 0x753180
void ProcessRecords_56f490();                      // 0x56f490
void UpdateRainEffects();                             // 0x743ac0
void Func_57a530();                             // 0x57a530
void Func_62e5a0();                             // 0x62e5a0
char Func_460aa0();                          // 0x460aa0
void Func_7609e0();                          // 0x7609e0
void UpdateGameLogic();                          // 0x445920
void UpdateGangWars();                          // 0x449510
void UpdateRecords();                          // 0x43ec60
void UpdatePedToPlayerConversations();                          // 0x43d720
void Func_41cad0();                          // 0x41cad0
void Func_731140();                          // 0x731140
void UpdateCoronas();                          // 0x72f7f0
void UpdatePermanentShadows();                          // 0x74c2a0
bool UpdatePlantMgr(CVector* pos);              // 0x5f8f00
void Func_5f3b40();                          // 0x5f3b40
extern float gTc[16];                          // 0xc0d1a8
extern float gShadowFrontY[16];                   // 0xc0d168
bool SetNormalisedDir(CVector* v);           // 0x759800
bool UpdateStencilShadows(CVector* pos);     // 0x75ad60
void GenerateRandomCars();                   // 0x4366a0
void GenerateRoadBlocks();                          // 0x467280
void RemoveDistantCars();                          // 0x42eb80
void RemoveCarsIfThePoolGetsFull();                          // 0x4344a0
extern float gTimeStep;                      // 0xc0fd50
void UpdateWater();                          // 0x725bc0
static CVector* CameraPos_54b() {
    return gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
}
static unsigned Ms_54b() { return TimerRead() / TimerFreq(); }
// One game step: input, the front end, then (unless paused) every world system in a fixed order;
// the streaming update gets 1 when the earlier work took under 4 ms
// 0x54bc50
void ProcessGameStep() {
    UpdatePads();
    g_bffc28.BeginFrame();
    unsigned t0 = Ms_54b();
    Update();
    unsigned dt = Ms_54b() - t0;
    Func_4dfe90();
    if (!gCutsceneProcessing && !gCodePause)
        gMenu.ProcessMenu();
    Func_586900();
    Func_6391f0();
    CVector* cp = CameraPos_54b();
    CAudioZones::Update(false, *cp);
    gNumWindModifiers = 0;
    if (!gUserPause && !gCodePause) {
        SetRecipNearClip();
        Sprite2dInitPerFrame();
        InitFontPerFrame();
        DoCheats();
        Func_53b020();
        UpdateWeather();
        ProcessScripts();
        Func_410780();
        gPaths.UpdateStreaming(0);
        Func_705b80();
        UpdateHelis();
        CDarkel::Update();
        UpdateSkidmarks();
        UpdatePieces();
        Func_57b460();
        UpdateFireGridCell();
        Func_4a0890();
        gFireManager.Update();
        if (dt < 4) {
            unsigned t1 = Ms_54b();
            Func_6345c0(1);
            dt = Ms_54b() - t1;
        } else
            Func_6345c0(0);
        Func_76d670();
        if (!gCutsceneRunning)
            Process_6f5240();
        if (gReplayMode != 1)
            Func_6f52e0();
        Func_72b400();
        Func_735bc0();
        Func_75c8c0();
        Func_57adb0();
        UpdateReplay();
        Func_581770();
        g_bffc28.EndFrame();
        if (!gSkipProcessThisFrame) {
            CPickups::Update();
            Update_4256d0();
            UpdateGarages_450010();
            UpdateEntryExits();
            Func_4a2820();
            UpdateBirds();
            Func_753180();
            ProcessRecords_56f490();
        }
        UpdateRainEffects();
        Func_57a530();
        Func_62e5a0();
        if (gInterestingEvents.m_scanFlags & 1)
            gInterestingEvents.ScanForNearbyEntities();
        if (Func_460aa0())
            gCamera.Process();
        else
            gCamera.ProcessFade();
        Func_7609e0();
        if (gReplayMode != 1) {
            UpdateGameLogic();
            UpdateGangWars();
        }
        UpdateRecords();
        UpdatePedToPlayerConversations();
        Func_41cad0();
        Func_731140();
        UpdateCoronas();
        UpdatePermanentShadows();
        UpdatePlantMgr(CameraPos_54b());
        Func_5f3b40();
        CVector v;
        v.x = (float)(gTc[gTimeCycleIndex] * 2.0);
        v.y = (float)(2.0 * gShadowFrontY[gTimeCycleIndex]);
        v.z = -1.5f;
        SetNormalisedDir(&v);
        UpdateStencilShadows(CameraPos_54b());
        if (gReplayMode != 1) {
            if (dt < 4)
                GenerateRandomCars();
            GenerateRoadBlocks();
            RemoveDistantCars();
            RemoveCarsIfThePoolGetsFull();
        }
        gFx.Func_4a4be0((RwCamera_fx*)gCamera.m_pRwCamera, (float)(gTimeStep / 50.0));
        gBreakMan.Update(gTimeStep);
        g_interiorMan.Update();
        gProcObjMan.Func_5ba320();
        g_waterCreatureMan.Update((float)(gTimeStep / 50.0));
    }
    UpdateWater();
}

unsigned int gDraft_bffbb4; // 0xbffbb4
void* RwMemoryMove(void* a0); // 0x778760

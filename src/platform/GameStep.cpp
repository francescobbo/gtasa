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
#include "AnimBlendAggregate.h"
#include "CarCtrl.h"
#include "CarRoadLinks.h"
#include "CdStream.h"
#include "Cheats.h"
#include "Clock.h"
#include "ColAccel.h"
#include "CollisionTests.h"
#include "Crime.h"
#include "EntryExitManager.h"
#include "Font.h"
#include "Garages.h"
#include "Glass.h"
#include "HudMessages.h"
#include "LoadingScreen.h"
#include "MarkerQueue.h"
#include "MemoryMgr.h"
#include "PathSteering.h"
#include "PedPopulation.h"
#include "PedTypes.h"
#include "PostEffects.h"
#include "Replay.h"
#include "SaveFiles.h"
#include "Stats.h"
#include "Streaming.h"
#include "TheZones.h"
#include "TimeCycle.h"
#include "Timer.h"
#include "Train.h"
#include "TxdStore.h"
#include "VisibilityPlugins.h"
#include "Wanted.h"
#include "WaterLevel.h"
#include "WeaponProjectiles.h"
#include "Weather.h"
#include "AutoPilot.h"
#include "Birds.h"
#include "BuildingPipeline.h"
#include "CFx.h"
#include "CarGeneration.h"
#include "CarGenerator.h"
#include "ColTrianglePlane.h"
#include "Conversations.h"
#include "Corona.h"
#include "CustomPipelines.h"
#include "D3DResourceSystem.h"
#include "DebugOverlay.h"
#include "FileLoader.h"
#include "GameLogic.h"
#include "GameStep.h"
#include "GangWars.h"
#include "ModelInfoClasses.h"
#include "ObjGroups.h"
#include "PedSlots.h"
#include "Physical.h"
#include "PlayerSkin.h"
#include "PoliceHelis.h"
#include "RoadBlocks.h"
#include "ScriptManager.h"
#include "Skidmarks.h"
#include "Sprite2dTexture.h"
#include "StaticShadows.h"
class CEntity;
DWORD TimerRead();                                       // 0x57a890

// ---- one record's frame (0x54a290). Record (0x28): field_0 +0 (1 active, 2 script, 8, 0x10), position
// +4, entity on fire +0x10 (a reference), creator +0x14, end time +0x18, strength +0x1c (grows
// towards 3), generations +0x20 (signed byte), visibility radius +0x21, fx system +0x24
RpWorld* RemoveWorldLights_54b(RpWorld* world);               // 0x7625a0
// ---- game process (placeholders for the subsystems it updates, by address)
DWORD TimerRead();      // 0x57a890
bool CTimer::bSkipProcessThisFrame; // 0xc0fd7d
unsigned int gDraft_bffbb4; // 0xbffbb4

static CVector* EntityPos_54a2(CPlaceable* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }

// 0x54b8c0
bool InitialiseOnceBeforeRW() {
    Func_7785f0();
    Func_548680();
    CdStreamInit(5);
    Func_552b60();
    return true;
}

// 0x54b8e0
void Func_54b8e0() {
    RwMatrixDestroy(gTmpMatrixA);
    RwMatrixDestroy(gTmpMatrixB);
    FreeLoadingSprites_54b(0);
    ShutdownHud();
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

// new game: loads the level list (DEFAULT.DAT, then dat) and starts the scripts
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
        UpdateTrains();
        UpdateHelis();
        CDarkel::Update();
        UpdateSkidmarks();
        UpdatePieces();
        Func_57b460();
        UpdateFireGridCell();
        UpdateSetPieces();
        gFireManager.Update();
        if (dt < 4) {
            unsigned t1 = Ms_54b();
            UpdatePopulation(1);
            dt = Ms_54b() - t1;
        } else
            UpdatePopulation(0);
        Func_76d670();
        if (!gCutsceneRunning)
            Process_6f5240();
        if (gReplayMode != 1)
            Func_6f52e0();
        Func_72b400();
        Func_735bc0();
        WaterCannonsUpdate();
        Func_57adb0();
        UpdateReplay();
        Func_581770();
        g_bffc28.EndFrame();
        if (!CTimer::bSkipProcessThisFrame) {
            CPickups::Update();
            Update_4256d0();
            UpdateGarages_450010();
            UpdateEntryExits();
            UpdateStuntJumps();
            UpdateBirds();
            Func_753180();
            ProcessRecords_56f490();
        }
        UpdateRainEffects();
        Func_57a530();
        UpdatePopCycle();
        if (gInterestingEvents.m_scanFlags & 1)
            gInterestingEvents.ScanForNearbyEntities();
        if (Func_460aa0())
            gCamera.Process();
        else
            gCamera.ProcessFade();
        UpdateCullZones();
        if (gReplayMode != 1) {
            UpdateGameLogic();
            UpdateGangWars();
        }
        UpdateRecords();
        UpdatePedToPlayerConversations();
        Func_41cad0();
        DoSunAndMoon();
        UpdateCoronas();
        UpdatePermanentShadows();
        UpdatePlantMgr(CameraPos_54b());
        Func_5f3b40();
        CVector v;
        v.x = (float)(gShadowFrontX[gTimeCycleIndex] * 2.0);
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
        gFx.Update((RwCamera_fx*)gCamera.m_pRwCamera, (float)(gTimeStep / 50.0));
        gBreakMan.Update(gTimeStep);
        g_interiorMan.Update();
        gProcObjMan.Func_5ba320();
        g_waterCreatureMan.Update((float)(gTimeStep / 50.0));
    }
    PreRenderWater();
}

// Boundary: unproven: objmap low; CPtrIter/CPtrVec helpers and the functions between them at 0x54c190-0x54c9d0 (neighbours by address)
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
extern char gForceVehicleLightsOff; // 0xcb92e8
extern CRealTimeShadowManager gRealTimeShadows; // 0xcdb260
class CEntity;
class CPed;
void ResetGameLogicState(char keep);                                                                                                                                         // 0x4441f0
bool GenericLoad(bool* versionMismatch);                                                                                                                                     // 0x5ed1d0
void SetD3DResourcePooling(char on);                                                                                                                                                   // 0x764d40
int FindTxdSlot(const char* name);                                                                                                                                           // 0x765ea0
void RemoveTxdSlot(int slot);                                                                                                                                                // 0x766310
int MotionBlurClose();                                                                                                                                                           // 0x73b7d0
bool RestoreForStartLoad();                                                                                                                                                          // 0x636de0
void ShutDownVehicleRecording();                                                                                                                                                          // 0x45dcc0
extern float gLODDistance;                                   // 0xccef24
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
void StreamingEnableTimer(); // 0x57a920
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
extern char gCutsceneRunning;            // 0xbd6f3d
extern int gGameTxdSlot;             // 0xbffbb8
extern int gCurrLevel;             // 0xbffbdc
extern unsigned char gMissionPackGame;   // 0xbffbe0
extern std::vector<CTask*> gAttractorTasks; // 0xc9671c (the attractor code's task list, Entity/Ped/PedAttractor.cpp)
extern int gDeadPedWalkingTimer;             // 0xc97e80
extern int gScreenH;             // 0xca3db4
extern CColModel gStrikeColModel; // 0xca505c the fight's col model (Tasks/TaskTypes/TaskComplexKillPedSubTasks.cpp)
extern CColData gStrikeColData;   // 0xca508c its data
extern float gLODDistance;           // 0xccef24
extern CPtrListDouble gList; // 0xca3e04
void ReInitialiseHud();                        // 0x5948e0
void InitialiseTimer();                        // 0x57a5b0
void InitTrains();                         // 0x7077a0
void FinishReplayPlayback();                        // 0x463900
void EmptyReplayBuffer();                        // 0x4634c0
void ShutdownMovingThings();                        // 0x734fa0
void UndoBuildingSwaps();                        // 0x486710
void RestoreScriptObjects();               // 0x486750
void ShutdownRopes();                        // 0x56d0b0
void ClearWorldForRestart();                        // 0x57d5d0
void ShutdownTimer();                        // 0x57a690
void ReInitStreaming();     // 0x40f760
void RemoveRadarSections();                        // 0x5a1eb0
void InitSetPieces();                        // 0x49f480
void InitConversations();                        // 0x43cd50
void ClearPedToPlayerConversations();                        // 0x43d0e0
void ShutdownPedType();                        // 0x6254e0
void ShutdownSpecialFX();                        // 0x74f780
void ResetZonesRevealed();                        // 0x585a50
void ShutdownEntryExitManagerForRestart();     // 0x443870
void ShutdownShoppingForRestart();                        // 0x4a15d0
void ShutdownTagsForRestart();                        // 0x4a30a0
void ShutdownStuntJumpsForRestart();                        // 0x4a2f00
void RemoveBigBuildings();  // 0x409750
void InitTimeCycleForRestart();                        // 0x578c80
void InitWeaponEffects();                  // 0x775da0
void InitPlaneGenerationAndRemoval();                        // 0x6ffb30
void InitRadioStationPositionList();                        // 0x636c50
void ProcessWindowMessages();                        // 0x77aa40
void StreamingDisableTimer();              // 0x57a8b0
void LoadCollisionAroundCamera();   // 0x410790
void ReleaseAllStencilShadowObjects();            // 0x75a0a0
void ShutdownPlantMgr();                        // 0x5f76c0
void ShutdownGrassRenderer();                        // 0x5f6750
void ShutdownTrains();                        // 0x705b50
void ShutdownBirds();                        // 0x72a5d0
void InitialiseGarageAudio();              // 0x44a090
void ShutdownStuntJumps();                        // 0x4a3000
void ShutdownWeapons();                        // 0x76d640
void ShutdownRenderer();                        // 0x569200
void ShutdownWorld();                        // 0x57d250
void ShutdownEntryExitManager();          // 0x4437b0
void ShutdownModelInfos();          // 0x4d05e0
void ShutdownAnimManager();         // 0x4de2f0
void ReleaseCutsceneAnimTable();           // 0x4dfff0
void DeleteVehicleColourTextures();                        // 0x4d2a50
void ShutdownEnvironmentMaps();                        // 0x4d2ab0
void ShutdownRadar();                        // 0x5a2c00
void ShutdownStreaming();           // 0x408850
void FreeUnreferencedTxdSlots();                   // 0x7666a0
void ShutdownCollision();           // 0x414960
void ShutdownWaterLevel();                        // 0x720110
void ShutdownClouds();                        // 0x72b3b0
void ShutdownShadows();                        // 0x7465f0
void ShutdownCoronas();                        // 0x72f4a0
void ShutdownSkidmarks();                  // 0x74c920
void ShutdownWeaponEffects();              // 0x775eb0
void ShutdownTimeCycle();                        // 0x578c70
void CleanUpPedGroupsForShutDown();              // 0x617520
void CleanUpTaskSequencesForShutdown();                   // 0x6551a0
void FlushInformGroupEvents();                        // 0x4b3c00
void FlushInformFriendsEvents();                        // 0x4b3a70
void ShutDownPools();               // 0x567600
void ShutdownCarFXRenderer();                        // 0x5f1850
void ShutdownBuildingRenderer();                        // 0x5f39b0
void ShutdownLightTexture();                        // 0x4d1690
void ShutdownVehicle();                        // 0x70a9a0
void ShutdownCarPlateMgr();                        // 0x7324c0
void ShutdownRoadsignMgr();                        // 0x732f00
void ShutdownClimb();                        // 0x6a5970
void ReleaseScriptTxd();                        // 0x46ab90
void SyncAllChannels();                    // 0x406730
void ReleasePooledD3DResources();                        // 0x764c70


struct RwRect;



// 0x54c280
CPtrIter* CPtrIter::Func_54c280(char* a0, int a1) {
    ptr = a0;
    return this;
}

// 0x54c2b0
int* Func_54c2b0(int* p0, int* p1, int* a2) {
    int n = p1 - p0;
    memmove(a2, p0, n * sizeof(int));
    return a2 + n;
}

// 0x54c330
CPtrIter* CPtrIter::Func_54c330(char* a0, int a1) {
    ptr = a0;
    return this;
}

// 0x54c340
bool CPtrIter::Func_54c340(CPtrIter* p0) { return ptr == p0->ptr; }

// 0x54c360
int* Func_54c360(int* p0, int* p1, int* a2) {
    int n = p1 - p0;
    memmove(a2, p0, n * sizeof(int));
    return a2 + n;
}

// 0x54c690
CPtrIter* CPtrVec::Func_54c690(CPtrIter* p0) {
    p0->ptr = (char*)first;
    return p0;
}

// 0x54c6a0
CPtrIter* CPtrVec::Func_54c6a0(CPtrIter* p0) {
    p0->ptr = (char*)last;
    return p0;
}

// 0x54c6b0
CPtrIter* CPtrIter::Func_54c6b0(CPtrIter* p0, char* a1) {
    p0->ptr = a1;
    return p0;
}

// 0x54c6d0
bool CPtrIter::Func_54c6d0(CPtrIter* p0) { return ptr != p0->ptr; }
// 0x54c2a0
// returns a local that is never written: the original reads an uninitialised stack byte (sic)
unsigned char Func_54c2a0() {
    unsigned char local_5;
    return local_5;
}

// 0x54c190
RpGeometry* Func_54c190(RpGeometry* param_1) {
    RpGeometry* iVar1 = (RpGeometry*)RwMemoryMove(param_1);
    if (iVar1 != param_1) {
        intptr_t diff = (intptr_t)iVar1 - (intptr_t)param_1;
        if (iVar1->triangles != 0) {
            iVar1->triangles = (char*)iVar1->triangles + diff;
        }
        if (iVar1->preLitLum != 0) {
            iVar1->preLitLum = (char*)iVar1->preLitLum + diff;
        }
        if (iVar1->texCoords[0] != 0) {
            iVar1->texCoords[0] = (char*)iVar1->texCoords[0] + diff;
        }
        if (iVar1->texCoords[1] != 0) {
            iVar1->texCoords[1] = (char*)iVar1->texCoords[1] + diff;
        }
        iVar1->morphTarget->parentGeom = iVar1;
        return iVar1;
    }
    return 0;
}

// 0x54c6f0
void CPtrVec::EraseRange(void** param_2, void* param_3, void* param_4) {
    void* result = param_3;
    int _Size;

    if (result != param_4) {
        _Size = (int)(((char*)last - (char*)param_4) >> 2) * 4;
        result = memmove(result, param_4, _Size);
        last = (char*)result + _Size;
    }
    *param_2 = result;
}

// 0x54c750
void CPtrVec::Func_54c750() {
    std::vector<void*>* values = (std::vector<void*>*)this;
    values->erase(values->begin(), values->end());
}

extern float gTimeStep;        // 0xc0fd50

// 0x54c1f0
bool Draft_54c1f0(CEntity* param_1, char param_2) {
    CBaseModelInfo* mi = gModelInfos[param_1->m_modelIndex];
    CAtomicModelInfo* res = mi->AsAtomicModelInfoPtr();
    if (res == 0)
        return false;
    RpAtomic* rw = (RpAtomic*)param_1->m_rwObject;
    if (res->m_nRefCount <= 1) {
        RpAtomic* geom = (RpAtomic*)res->m_pRwObject;
        RpGeometry* moved = Func_54c190(geom->geometry);
        if (moved != 0) {
            if (rw->geometry == geom->geometry)
                rw->geometry = moved;
            geom->geometry = moved;
            if (param_2)
                return true;
        }
    }
    return false;
}


// 0x54c3a0
void CGame::ShutDownForRestart() {
    SetD3DResourcePooling(0);
    ShutDownVehicleRecording();
    FinishReplayPlayback();
    EmptyReplayBuffer();
    ShutdownMovingThings();
    CPlayerInfo* p = gPlayerInfos;
    int i = 2;
    do {
        p->Clear();
        p++;
    } while (--i != 0);
    memset(gZonesVisited, 0, 100);
    UndoBuildingSwaps();
    RestoreScriptObjects();
    g_interiorMan.Exit();
    gProcObjMan.Exit();
    g_waterCreatureMan.Exit();
    ShutdownRopes();
    ClearWorldForRestart();
    ResetGameLogicState(0);
    ShutdownTimer();
    ReInitStreaming();
    RemoveRadarSections();
    gMenu.UnloadTextures();
    InitSetPieces();
    InitConversations();
    ClearPedToPlayerConversations();
    ShutdownPedType();
    ShutdownSpecialFX();
    gFireManager.Shutdown();
    gFx.Reset();
    gBreakMan.ResetAll();
    gBonePool.Reset();
    gIkMgr.Reset();
    gRealTimeShadows.Shutdown();
    ResetZonesRevealed();
    ShutdownEntryExitManagerForRestart();
    ShutdownShoppingForRestart();
    ShutdownTagsForRestart();
    ShutdownStuntJumpsForRestart();
    FindPlayerPed(0);
    gForceVehicleLightsOff = 0;
}

// 0x54c4d0
void CGame::InitialiseWhenRestarting() {
    bool flag;
    CRGBA col(0xff, 0xff, 0xff, 0xff);
    InitialiseTimer();
    gDeadPedWalkingTimer = 0;
    if (gMenu.WantsToLoad != 0) {
        gMenu.ShowMessage("FELD_WR", 1, 0);
        gMenu.ShowMessage("FELD_WR", 1, 0);
        if (gMenu.WantsToLoad != 0) {
            RestoreForStartLoad();
            RemoveBigBuildings();
        }
    }
    CGame::ReInitGameObjectVariables();
    InitTimeCycleForRestart();
    InitWeaponEffects();
    InitPlaneGenerationAndRemoval();
    if (gMenu.WantsToLoad != 0) {
        gMenu.WantsToLoad = 0;
        InitRadioStationPositionList();
        if (GenericLoad(&flag)) {
            InitTrains();
        } else {
            for (int i = 0; i < 0x32; i++) {
                ProcessWindowMessages();
                if (flag)
                    gMenu.ShowMessage("FES_LOC", 1, 0);
                else
                    gMenu.ShowMessage("FED_LFL", 1, 0);
            }
            gMissionPackGame = 0;
            gCamera.RestoreWithJumpCut(0, 0, 0);
            CGame::ShutDownForRestart();
            StreamingDisableTimer();
            InitialiseTimer();
            gMenu.WantsToLoad = 0;
            CGame::ReInitGameObjectVariables();
            gCurrLevel = 0;
            LoadCollisionAroundCamera();
        }
    }
    StreamingEnableTimer();
    AudioEngine.ResetSoundEffects();
    AudioEngine.Restart();
    AudioEngine.SetMusicMasterVolume(gMenu.m_nRadioVolume);
    AudioEngine.SetEffectsMasterVolume(gMenu.m_nSfxVolume);
    AudioEngine.SetBassEnhanceOnOff(gMenu.m_bRadioEq);
    AudioEngine.SetRadioAutoRetuneOnOff(gMenu.m_bRadioAutoSelect);
    AudioEngine.InitialiseRadioStationID((unsigned char)gMenu.m_nRadioStation);
    SetD3DResourcePooling(1);
}

// 0x54c780
// Out-of-line clear path for the attractor-task vector.
void Func_54c780() {
    gAttractorTasks.erase(gAttractorTasks.begin(), gAttractorTasks.end());
}

// 0x54c7c0
bool CGame::Shutdown() {
    gBreakMan.Exit();
    g_interiorMan.Exit();
    gProcObjMan.Exit();
    g_waterCreatureMan.Exit();
    SetD3DResourcePooling(0);
    ReleaseAllStencilShadowObjects();
    ShutdownPlantMgr();
    ShutdownGrassRenderer();
    ShutdownRopes();
    ShutDownVehicleRecording();
    FinishReplayPlayback();
    EmptyReplayBuffer();
    ShutdownTrains();
    ShutdownBirds();
    ShutdownSpecialFX();
    InitialiseGarageAudio();
    ShutdownStuntJumps();
    ShutdownMovingThings();
    ShutdownWeapons();
    ShutdownPedType();
    for (CPlayerInfo* pi = gPlayerInfos; (intptr_t)pi < (intptr_t)(gPlayerInfos + 2); pi++) {
        if (pi->m_ped != 0) {
            WorldRemove((CEntity*)pi->m_ped);
            if (pi->m_ped != 0)
                delete pi->m_ped; // vtable slot 0, flag 1
            pi->m_ped = 0;
        }
        pi->Clear();
    }
    ShutdownRenderer();
    ShutdownWorld();
    ShutdownEntryExitManager();
    gFx.Exit();
    gBonePool.Exit();
    gIkMgr.Exit();
    gRealTimeShadows.Shutdown();
    ShutdownModelInfos();
    ShutdownAnimManager();
    ReleaseCutsceneAnimTable();
    DeleteVehicleColourTextures();
    ShutdownEnvironmentMaps();
    ShutdownRadar();
    ShutdownStreaming();
    FreeUnreferencedTxdSlots();
    ShutdownCollision();
    ShutdownWaterLevel();
    ShutdownClouds();
    ShutdownShadows();
    ShutdownCoronas();
    ShutdownSkidmarks();
    ShutdownWeaponEffects();
    ShutdownTimeCycle();
    gList.Flush();
    CleanUpPedGroupsForShutDown();
    CleanUpTaskSequencesForShutdown();
    FlushInformGroupEvents();
    FlushInformFriendsEvents();
    ShutDownPools();
    ShutdownCarFXRenderer();
    ShutdownBuildingRenderer();
    ShutdownLightTexture();
    ShutdownVehicle();
    ShutdownCarFXRenderer();
    ShutdownCarPlateMgr();
    ShutdownRoadsignMgr();
    ReInitialiseHud();
    RemoveTxdSlot(gGameTxdSlot);
    RemoveTxdSlot(FindTxdSlot("particle"));
    gStrikeColData.m_pSpheres = 0;
    gStrikeColModel.m_pColData = 0;
    ShutdownClimb();
    // inlined std::vector<CTask*>::erase(begin, end): memmove of the (empty) tail, then end = begin + count
    gAttractorTasks.erase(gAttractorTasks.begin(), gAttractorTasks.end());
    ReleaseScriptTxd();
    MotionBlurClose();
    SyncAllChannels();
    ReleasePooledD3DResources();
    return 1;
}

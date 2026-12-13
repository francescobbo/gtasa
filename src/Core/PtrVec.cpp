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
extern char g_cb92e8; // 0xcb92e8
extern CRealTimeShadowManager gRealTimeShadows; // 0xcdb260
class CEntity;
class CPed;
void ResetGameLogicState(char keep);                                                                                                                                         // 0x4441f0
bool Func_5ed1d0(bool* versionMismatch);                                                                                                                                     // 0x5ed1d0
void Func_764d40(char on);                                                                                                                                                   // 0x764d40
int FindTxdSlot(const char* name);                                                                                                                                           // 0x765ea0
void RemoveTxdSlot(int slot);                                                                                                                                                // 0x766310
int Func_73b7d0();                                                                                                                                                           // 0x73b7d0
bool Func_636de0();                                                                                                                                                          // 0x636de0
void Func_45dcc0();                                                                                                                                                          // 0x45dcc0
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
void StreamingEnableTimer(); // 0x57a920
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
extern int g_bffbb8;             // 0xbffbb8
extern int g_bffbdc;             // 0xbffbdc
extern unsigned char g_bffbe0;   // 0xbffbe0
extern std::vector<CTask*> gAttractorTasks; // 0xc9671c (the attractor code's task list, Entity/Ped/PedAttractor.cpp)
extern int g_c97e80;             // 0xc97e80
extern int gScreenH;             // 0xca3db4
extern CColModel gColModel_ca505c; // 0xca505c the fight's col model (Tasks/TaskTypes/TaskComplexKillPedSubTasks.cpp)
extern CColData gColData_ca508c;   // 0xca508c its data
extern float g_ccef24;           // 0xccef24
extern CPtrListDouble gList; // 0xca3e04
void Func_5948e0();                        // 0x5948e0
void Func_57a5b0();                        // 0x57a5b0
void InitTrains();                         // 0x7077a0
void Func_463900();                        // 0x463900
void Func_4634c0();                        // 0x4634c0
void Func_734fa0();                        // 0x734fa0
void UndoBuildingSwaps();                        // 0x486710
void RestoreScriptObjects();               // 0x486750
void Func_56d0b0();                        // 0x56d0b0
void Func_57d5d0();                        // 0x57d5d0
void Func_57a690();                        // 0x57a690
void RemoveAllStreamedModels_40f760();     // 0x40f760
void Func_5a1eb0();                        // 0x5a1eb0
void Func_49f480();                        // 0x49f480
void InitConversations();                        // 0x43cd50
void Func_43d0e0();                        // 0x43d0e0
void Func_6254e0();                        // 0x6254e0
void Func_74f780();                        // 0x74f780
void Func_585a50();                        // 0x585a50
void ShutdownEntryExitsLevel_443870();     // 0x443870
void Func_4a15d0();                        // 0x4a15d0
void Func_4a30a0();                        // 0x4a30a0
void Func_4a2f00();                        // 0x4a2f00
void RemoveUnusedBuildingModels_409750();  // 0x409750
void Func_578c80();                        // 0x578c80
void InitWeaponEffects();                  // 0x775da0
void Func_6ffb30();                        // 0x6ffb30
void Func_636c50();                        // 0x636c50
void Func_77aa40();                        // 0x77aa40
void StreamingDisableTimer();              // 0x57a8b0
void LoadCollisionAroundCamera();   // 0x410790
void ReleaseAllRecs_75a0a0();            // 0x75a0a0
void Func_5f76c0();                        // 0x5f76c0
void Func_5f6750();                        // 0x5f6750
void Func_705b50();                        // 0x705b50
void Func_72a5d0();                        // 0x72a5d0
void InitialiseGarageAudio();              // 0x44a090
void ShutdownStuntJumps();                        // 0x4a3000
void ShutdownWeapons();                        // 0x76d640
void Func_569200();                        // 0x569200
void Func_57d250();                        // 0x57d250
void ShutdownEntryExits_4437b0();          // 0x4437b0
void ShutdownModelInfos_4d05e0();          // 0x4d05e0
void ShutdownAnimManager_4de2f0();         // 0x4de2f0
void ReleaseCutsceneAnimTable();           // 0x4dfff0
void Func_4d2a50();                        // 0x4d2a50
void Func_4d2ab0();                        // 0x4d2ab0
void Func_5a2c00();                        // 0x5a2c00
void ShutdownStreaming_408850();           // 0x408850
void FreeUnreferencedTxdSlots();                   // 0x7666a0
void ShutdownCollision_414960();           // 0x414960
void Func_720110();                        // 0x720110
void Func_72b3b0();                        // 0x72b3b0
void ShutdownShadows();                        // 0x7465f0
void Func_72f4a0();                        // 0x72f4a0
void ShutdownSkidmarks();                  // 0x74c920
void ShutdownWeaponEffects();              // 0x775eb0
void Func_578c70();                        // 0x578c70
void FlushAllGroups_617520();              // 0x617520
void DraftCall_6551a0();                   // 0x6551a0
void Func_4b3c00();                        // 0x4b3c00
void Func_4b3a70();                        // 0x4b3a70
void ShutdownPools_567600();               // 0x567600
void Func_5f1850();                        // 0x5f1850
void Func_5f39b0();                        // 0x5f39b0
void Func_4d1690();                        // 0x4d1690
void Func_70a9a0();                        // 0x70a9a0
void Func_7324c0();                        // 0x7324c0
void Func_732f00();                        // 0x732f00
void Func_6a5970();                        // 0x6a5970
void ReleaseScriptTxd();                        // 0x46ab90
void SyncAllChannels();                    // 0x406730
void Func_764c70();                        // 0x764c70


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
void Draft_54c3a0() {
    Func_764d40(0);
    Func_45dcc0();
    Func_463900();
    Func_4634c0();
    Func_734fa0();
    CPlayerInfo* p = gPlayerInfos;
    int i = 2;
    do {
        p->Clear();
        p++;
    } while (--i != 0);
    memset(g_c30938_586, 0, 100);
    UndoBuildingSwaps();
    RestoreScriptObjects();
    g_interiorMan.Exit();
    g_c44d20.Func_5bb340();
    g_waterCreatureMan.Exit();
    Func_56d0b0();
    Func_57d5d0();
    ResetGameLogicState(0);
    Func_57a690();
    RemoveAllStreamedModels_40f760();
    Func_5a1eb0();
    gMenu.Func_5882f0();
    Func_49f480();
    InitConversations();
    Func_43d0e0();
    Func_6254e0();
    Func_74f780();
    gFireManager.Shutdown();
    gFx.Func_4a5080();
    gBreakMgr_5b5110.Func_5b55e0();
    gBonePool.Func_635040();
    gIkMgr.Func_635ea0();
    gRealTimeShadows.Shutdown();
    Func_585a50();
    ShutdownEntryExitsLevel_443870();
    Func_4a15d0();
    Func_4a30a0();
    Func_4a2f00();
    FindPlayerPed(0);
    g_cb92e8 = 0;
}

// 0x54c4d0
void Draft_54c4d0() {
    bool flag;
    CRGBA col(0xff, 0xff, 0xff, 0xff);
    Func_57a5b0();
    g_c97e80 = 0;
    if (gMenu.field_60 != 0) {
        gMenu.ShowMessage("FELD_WR", 1, 0);
        gMenu.ShowMessage("FELD_WR", 1, 0);
        if (gMenu.field_60 != 0) {
            Func_636de0();
            RemoveUnusedBuildingModels_409750();
        }
    }
    Draft_54ba50();
    Func_578c80();
    InitWeaponEffects();
    Func_6ffb30();
    if (gMenu.field_60 != 0) {
        gMenu.field_60 = 0;
        Func_636c50();
        if (Func_5ed1d0(&flag)) {
            InitTrains();
        } else {
            for (int i = 0; i < 0x32; i++) {
                Func_77aa40();
                if (flag)
                    gMenu.ShowMessage("FES_LOC", 1, 0);
                else
                    gMenu.ShowMessage("FED_LFL", 1, 0);
            }
            g_bffbe0 = 0;
            gCamera.RestoreWithJumpCut(0, 0, 0);
            Draft_54c3a0();
            StreamingDisableTimer();
            Func_57a5b0();
            gMenu.field_60 = 0;
            Draft_54ba50();
            g_bffbdc = 0;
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
    Func_764d40(1);
}

// 0x54c780
// Out-of-line clear path for the attractor-task vector.
void Func_54c780() {
    gAttractorTasks.erase(gAttractorTasks.begin(), gAttractorTasks.end());
}

// 0x54c7c0
bool Draft_54c7c0() {
    gBreakMgr_5b5110.Func_5b5120();
    g_interiorMan.Exit();
    g_c44d20.Func_5bb340();
    g_waterCreatureMan.Exit();
    Func_764d40(0);
    ReleaseAllRecs_75a0a0();
    Func_5f76c0();
    Func_5f6750();
    Func_56d0b0();
    Func_45dcc0();
    Func_463900();
    Func_4634c0();
    Func_705b50();
    Func_72a5d0();
    Func_74f780();
    InitialiseGarageAudio();
    ShutdownStuntJumps();
    Func_734fa0();
    ShutdownWeapons();
    Func_6254e0();
    for (CPlayerInfo* pi = gPlayerInfos; (intptr_t)pi < (intptr_t)(gPlayerInfos + 2); pi++) {
        if (pi->m_ped != 0) {
            WorldRemove((CEntity*)pi->m_ped);
            if (pi->m_ped != 0)
                delete pi->m_ped; // vtable slot 0, flag 1
            pi->m_ped = 0;
        }
        pi->Clear();
    }
    Func_569200();
    Func_57d250();
    ShutdownEntryExits_4437b0();
    gFx.Func_4a7bb0();
    gBonePool.Func_635030();
    gIkMgr.Func_635e30();
    gRealTimeShadows.Shutdown();
    ShutdownModelInfos_4d05e0();
    ShutdownAnimManager_4de2f0();
    ReleaseCutsceneAnimTable();
    Func_4d2a50();
    Func_4d2ab0();
    Func_5a2c00();
    ShutdownStreaming_408850();
    FreeUnreferencedTxdSlots();
    ShutdownCollision_414960();
    Func_720110();
    Func_72b3b0();
    ShutdownShadows();
    Func_72f4a0();
    ShutdownSkidmarks();
    ShutdownWeaponEffects();
    Func_578c70();
    gList.Flush();
    FlushAllGroups_617520();
    DraftCall_6551a0();
    Func_4b3c00();
    Func_4b3a70();
    ShutdownPools_567600();
    Func_5f1850();
    Func_5f39b0();
    Func_4d1690();
    Func_70a9a0();
    Func_5f1850();
    Func_7324c0();
    Func_732f00();
    Func_5948e0();
    RemoveTxdSlot(g_bffbb8);
    RemoveTxdSlot(FindTxdSlot("particle"));
    gColData_ca508c.m_pSpheres = 0;
    gColModel_ca505c.m_pColData = 0;
    Func_6a5970();
    // inlined std::vector<CTask*>::erase(begin, end): memmove of the (empty) tail, then end = begin + count
    gAttractorTasks.erase(gAttractorTasks.begin(), gAttractorTasks.end());
    ReleaseScriptTxd();
    Func_73b7d0();
    SyncAllChannels();
    Func_764c70();
    return 1;
}

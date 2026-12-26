// Boundary: unproven: objmap low confidence; split by CMissionCleanup functions (mangled names), split from the script range.
#include "TheScripts.h"
#include "PlayerInfo.h"
#include "Common.h"
#include "Pad.h"
#include "LoadMonitor.h"
#include "ScriptParam.h"
#include "RunningScript.h"
#include "Matrix.h"
#include "UpsideDownCarCheck.h"
#include "StuckCarCheck.h"
#include "StaticObjects.h"
#include "PedGroupMembers.h"
#include "PedGroup.h"
#include "StreamedScripts.h"
#include "Camera.h"
#include "FireMgr.h"
#include "Vehicle.h"
#include "Automobile.h"
#include "Bike.h"
#include "Physical.h"
#include "Ped.h"
#include <math.h>
#include <string.h>
#include "tasks/TaskSimpleClasses.h"
#include "Vector.h"
#include "BaseModelInfo.h"
#include "ColModel.h"
#include "Object.h"
#include "Timer.h"
#include "TxdPool.h"
#include "MenuMgr.h"
#include "PathFind.h"
#include "DataGlobalsC.h"
#include "Pools.h"
#include "DecisionMakers.h"
#include "MissionCleanup.h"
#include "RGBA.h"
#include "Rect.h"
#include "Sprite2d.h"
#include "TheScriptsData.h"
#include "OnscreenTimer.h"
#include "Pickups.h"
#include "Brains.h"
#include "DataGlobals.h"
#include "StreamingInfo_407.h"
#include "PedIntelligence.h"
#include "BuildingSwaps.h"
#include "PatrolRoute.h"
#include "ScrObj.h"
#include "Text.h"
#include "AudioEngine.h"
#include "EventGroup.h"
#include "FireMgr.h"
#include "AEAudioPlatform.h"
#include "Fx.h"
#include "CivilianPed.h"
#include "EmergencyPed.h"
#include "CopPed.h"
#include "events/EventClasses.h"
#include "Task.h"
#include "HudMessages.h"
#include "PedRelations.h"
#include "tasks/TaskComplexClasses.h"
#include <stdio.h>
#include <stdlib.h>
#include <new>
#include "PlayerPed.h"
#include "Wanted.h"
#include "Zone.h"
#include "PopulationCounts.h"
#include "AEAudioGameState.h"
#include "PedScriptedTaskRecord.h"
#include "ScriptModelList.h"
#include "PlacedSlotParams.h"
#include "CByteField_e.h"
#include "WaitingForBrain.h" // gWaitingEntities (0xabf020): entity, short brain index
#include "GameLogic.h"
#include "RoadBlocks.h"
#include "AnimBlendAggregate.h"
#include "CEvent.h"
#include "CarCtrl.h"
#include "CarRoadLinks.h"
#include "Chain.h"
#include "Clock.h"
#include "ColStore.h"
#include "ColourSet.h"
#include "ControllerCameraDrafts.h"
#include "Decision.h"
#include "EntryExitManager.h"
#include "FileIO.h"
#include "GangWars.h"
#include "Garages.h"
#include "HudDraw.h"
#include "IplStore.h"
#include "LoadingScreen.h"
#include "MarkerRecords.h"
#include "MenuPages.h"
#include "PathSteering.h"
#include "PedIK.h"
#include "PedIntelligenceProcess.h"
#include "PedPopulation.h"
#include "PedTypes.h"
#include "PlayerPedControl.h"
#include "PostEffects.h"
#include "Restart.h"
#include "RunningScriptCommands1400.h"
#include "SaveGame.h"
#include "ScriptBrainsAndTaskHelpers.h"
#include "ScriptEffects.h"
#include "ScriptManager.h"
#include "ScriptSearchLightTests.h"
#include "ScriptSearchLights.h"
#include "Stats.h"
#include "Streaming.h"
#include "TaskComplexSequenceSlots.h"
#include "TaskComplexUseMobilePhone.h"
#include "TaskSimpleSetCharIgnoreWeaponRangeFlag.h"
#include "TextFunctions.h"
#include "TheZones.h"
#include "Train.h"
#include "TxdStore.h"
#include "Weather.h"
#include "World.h"
// 0x468550-0x46ad39: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.





// ---- decision makers singleton (0xc97e78, see 0x5dcab0)





// 0x46ad39-0x46f3a0: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.

#define B_(a) (*(char*)(a))

// script engine state is a large set of globals; they are addressed by original address here
// (each is an extern array starting at the given address)
extern int gMissionLocals[0x400];                              // 0xac02d0
extern int gMissionLocals[0x400];                              // 0xac02d0
extern CRunningScript* gActiveScripts;                         // 0xb02d98
extern CRunningScript* gIdleScripts;                           // 0xac02cc
typedef char CSequence_46ad_size_check[sizeof(CTaskComplexSequence) == 0x40 || sizeof(void*) != 4 ? 1 : -1];

typedef CVector CVec_46e2;
CVehicle* CreateCar(int model, CVec_46e2 pos, bool missionCleanup);                        // 0x434170
void HighlightImportantArea(intptr_t id, float x1, float y1, float x2, float y2, float z); // 0x48b370
// commands 100-199; written lazily: a command not written yet stops at its original case label
class CBoat;

// mission cleanup (0x4b entries of type, handle): the game state a mission may have changed reset
// (fade back in, wanted / traffic / camera / hud / pad / player state), then every registered
// entity released by type, and the ped-type relationships 24..31 cleared
void SwitchAmbientPlanes(bool on);                                     // 0x701af0
// ProcessCommandsNtoN+99 member functions, one per hundred opcodes (data at 0x914bb0)
typedef char (CRunningScript::*CommandFn_46e)(int command);

// commands 200-299; written lazily: a command not written yet stops at its original case label
CStuckCarCheck gStuckCars;  // 0xb08408
unsigned char g_9435be = 1; // 0x9435be
// names (gMessageWidth/Centre, gUseMessageFormatting, gEnableCraneRelease, gDraw*BeforeFade, gStoreVehicle*):
// CTheScripts statics. Proof: the setting script
// commands (SET_MESSAGE_FORMATTING 0x912, ENABLE_CRANE_CONTROLS 0x898, DRAW_*_BEFORE_FADE 0xa2c/0xa2d,
// ALLOW_FIXED_CAMERA_COLLISION 0x9ec) and CTheScripts::Init's stores
unsigned short gMessageWidth;    // 0xabc4d0 unsigned: 0x5989a1 loads it with movzx
unsigned short gMessageCentre;   // 0xabc4d4 unsigned: 0x5989de loads it with movzx
char gAllowScriptedFixedCameraCollision;              // 0xbfc061
int gForcedCarModel;        // 0xabbe10
char gEnableCraneRelease;              // 0xabb9fb
char gUseMessageFormatting;              // 0xabbe37
char gDrawOddJobTitleBeforeFade;              // 0xabb8f6
char gDrawSubtitlesBeforeFade;              // 0xabb8eb
char gHideAllFrontEndMapBlips; // 0xabbe21 (the six statics sit in reverse declaration order)
char gRadarShowBlipOnAllLevels; // 0xabbe22 (the six statics sit in reverse declaration order)
char gRadarZoomValue; // 0xabbe23 (the six statics sit in reverse declaration order)
char gPlayerIsOffTheMap; // 0xabbe24 (the six statics sit in reverse declaration order)
char gRiotIntensity; // 0xabbe25 (the six statics sit in reverse declaration order)
char gPlayerHasMetDebbieHarry; // 0xabbe26 (the six statics sit in reverse declaration order)
char gStoreVehicleWasRandom; // 0xabbe36
int gStoreVehicleIndex;  // 0xabbe44

static CVector* EntityPos_46a(CEntity* e) {
    return e->m_matrix ? &e->m_matrix->pos : e->m_placement.GetPos();
}
template <class P>
static CPhysical* PoolAt_46a3(P* p, int h) {
    int i = h >> 8;
    if ((char)((unsigned char*)p->flags)[i] != (char)h)
        return 0;
    return (CPhysical*)&p->objects[i];
}
// 0xc967ac (+ group * 0x2d4): gPedGroups (PedGroup.h)

// 0x468620
void Func_468620(char a0) { gEntryExitsDisabled = a0; }

// 0x468680
tScriptText::~tScriptText() {}

// 0x4686a0
tScriptRectangle::~tScriptRectangle() {}

// first free entry
// 0x468700
void CMissionCleanup::Add(int handle, char type) {
    unsigned short i = 0;
    Entry* entry = e;
    for (; i < 0x4b; i++, entry++)
        if (!entry->type) {
            entry->handle = handle;
            entry->type = type;
            count++;
            return;
        }
}
// mission entities (0x4b slots {type, handle}) frozen until the collision / IPL around them is in:
// then flag 0x40000 is cleared and they become dynamic again
// 0x46a3a0
void CMissionCleanup::CheckCollisionLoaded() {
    Entry* p = e;
    for (int k = 0x4b; k != 0; k--, p++) {
        unsigned char type = p->type;
        int h = p->handle;
        CPhysical* e;
        if (type == 0)
            continue;
        switch (type) {
            case 1:
                e = PoolAt_46a3(gVehiclePool, h);
                break;
            case 2:
                e = PoolAt_46a3(gPedPool, h);
                break;
            case 3:
                e = PoolAt_46a3(gObjectPool, h);
                break;
            default:
                continue;
        }
        CPhysical* ent = e;
        if (!e || !(ent->m_flags & 0x40000))
            continue;
        if (!HasCollisionLoaded(&EntityPos_46a(ent)->x, ent->m_areaCode) || !HasIplLoaded(&EntityPos_46a(ent)->x, ent->m_areaCode))
            continue;
        ent->m_flags &= 0xfffbffff;
        if (!ent->IsStaticOrWaitingForCollision())
            ent->AddToMovingList();
        if (type == 1) {
            int vt = ((CVehicle*)ent)->m_nVehicleType;
            if (vt == 0 || vt == 0xb)
                ((CAutomobile*)ent)->AutomobileSetup();
            else if (vt == 9)
                ((CBike*)ent)->PlaceOnRoadProperly();
        }
    }
}

// removes the entry (handle, type); a live entity loses its mission flag 0x40000 and goes back on the
// moving list unless 0x468240 says no
// 0x46a570
void CMissionCleanup::Remove(int handle, char type) {
    Entry* p = e;
    for (int n = 0x4b; n; n--, p++) {
        if (p->type != type || p->handle != handle)
            continue;
        CPhysical* ent = (CPhysical*)0;
        int k = handle >> 8;
        if (type == 1) {
            if ((char)gVehiclePool->GetFlagsByte(k) == (char)handle)
                ent = (CPhysical*)&gVehiclePool->objects[k];
        } else if (type == 2) {
            if ((char)gPedPool->GetFlagsByte(k) == (char)handle)
                ent = (CPhysical*)&gPedPool->objects[k];
        } else if (type == 3) {
            if ((char)gObjectPool->GetFlagsByte(k) == (char)handle)
                ent = (CPhysical*)&gObjectPool->objects[k];
        }
        if (type && ent && (ent->m_flags & 0x40000)) {
            ent->m_flags &= ~0x40000u;
            if (!ent->IsStaticOrWaitingForCollision())
                ent->AddToMovingList();
        }
        p->handle = 0;
        p->type = 0;
        count--;
    }
}
// 0xabb8f8: the sequence table is ScriptSequenceTaskArray (TheScriptsData.h)
// 0x46d390
void CMissionCleanup::Process() {
    // zero: a zero-initialised local the original keeps in ebx for all its zero stores and args
    struct {
        int v;
    } zero = {};
    if (gFadeInAfterMission) {
        char s = gPlayerInfos[0].m_nPlayerState;
        gFadeInAfterMission = zero.v;
        if (s != 2 && s != 1) {
            gCamera.Fade(0.5f, 1);
            CPad::GetPad(zero.v)->DisablePlayerControls &= 0xffdf;
        }
    }
    DisableRandomTrains(zero.v);
    ReleaseMissionTrains();
    SwitchAmbientPlanes(1);
    gPedDensityMultiplier = 1.0f;
    gCarDensityMultiplier = 1.0f;
    if (gGangWarsTrainingMission) {
        gGangWarsTrainingMission = zero.v;
        Func_585ee0(gGangWarsActive == 0);
    }
    gAllRandomPedsThisType = -1;
    gCanTriggerGangWarWhenOnAMission = zero.v;
    ClearSpecificZonesToTriggerGangWar();
    gDontCreateRandomGangMembers = zero.v;
    gOnlyCreateRandomGangMembers = zero.v;
    gDontCreateRandomCops = zero.v;
    gNoResprays = zero.v;
    Func_44bb30(1);
    gMilitaryZonesDisabled = zero.v;
    FindPlayerWanted(-1)->m_Multiplier = 1.0f;
    CPickups::RemoveMissionPickUps();
    CRoadBlocks::ClearScriptRoadBlocks();
    DisableCopBikes(zero.v);
    g_bffc28.m_bEnableAmbientCrime = 1;
    g_c41b12_p2 = zero.v;
    g_9435be = 1;
    gPaths.ReleaseRequestedNodes();
    gPaths.UnMarkAllRoadNodesAsDontWander();
    gPaths.TidyUpNodeSwitchesAfterMission();
    Func_45e7a0();
    gCamera.SetWideScreenOff();
    // the original stores these as two dwords (0x46d4c9)
    gCamera.m_nModeForTwoPlayersSeparateCars = 0x32;
    gCamera.m_nModeForTwoPlayersSameCarShootingAllowed = 0x31;
    gCamera.m_nModeForTwoPlayersSameCarShootingNotAllowed = 3;
    gCamera.m_nModeForTwoPlayersNotBothInCar = 0x30;
    gCamera.m_bDisableFirstPersonInCar = 0;
    gCamera.m_bCinemaCamera = 0;
    gCamera.InitialiseScriptableComponents();
    gCamera.ResetDuckingSystem(0);
    gCurDistForCam = 1.0f;
    gAllowScriptedFixedCameraCollision = 0;
    gScriptCoopGameGoingOn = 0;
    gDrawCrossHair = 0;
    gVideoCam = 0;
    gLiftCam = 0;
    ScriptResetForEffects();
    gEntryExitsDisabled = 0;
    if (!gCurrArea)
        Func_578940(0);
    for (unsigned short i = 0; i < 4; i++)
        AudioEngine.ClearMissionAudio(i);
    ReleaseWeather();
    gFireManager.m_nMaxGenerationsAllowed = 99999;
    for (int i = 0; i < 10; i++)
        SetSpecialCharDeletable(i);
    ClearAllSuppressedCarModels();
    gForcedCarModel = -1;
    gIplLoadingDisabled = 0;
    gFlashItem = -1;
    gHudDontDisplayRadar = 0;
    gHudDontDisplayVehicleName = 0;
    gHudDontDisplayAreaName = 0;
    gHudForceDisplayWithCounters = 0;
    gMenu.m_bMenuAccessWidescreen = 0;
    gRadarZoomValue = 0;
    gRadarShowBlipOnAllLevels = 0;
    gHideAllFrontEndMapBlips = 0;
    Func_74ec70(0);
    CTheScripts::fCameraHeadingWhenPlayerIsAttached = 0.0f;
    CTheScripts::fCameraHeadingStepWhenPlayerIsAttached = 0.0f;
    gMessageWidth = 0;
    gDisplayHud = 1;
    gChainUp = 1;
    gChainDown = 1;
    gEnableCraneRelease = 1;
    gOnscreenTimer.m_bPaused = 0;
    gUseMessageFormatting = 0;
    gMessageCentre = 0;
    gDrawOddJobTitleBeforeFade = 1;
    gDrawSubtitlesBeforeFade = 1;
    int grp = gPlayerInfos[0].m_ped->m_playerData->m_nPlayerGroup;
    gPedGroups[grp].intel.SetDefaultTaskAllocatorType(1);
    gPedGroups[grp].intel.Func_612d90(-1);
    gPedGroups[grp].membership.m_separationRange = 120.0f; // 0xc967ac = gPedGroups[grp] + 0x2c (membership +0x24)
    gPlayerInfos[0].m_ped->m_playerData->m_nPlayerFlags &= ~0x100u;
    ((CPed*)gPlayerInfos[0].m_ped)->ForceGroupToAlwaysFollow(0);
    ((CPed*)gPlayerInfos[0].m_ped)->ForceGroupToNeverFollow(0);
    ((CPed*)gPlayerInfos[0].m_ped)->MakePlayerGroupReappear();
    gPlayerInfos[0].m_ped->m_playerData->m_nScriptLimitToGangSize = 0x63;
    gPlayerInfos[0].m_ped->m_fireDmgMult = 1.0f;
    // the original stores these as one word (0x46d6b5)
    gPlayerInfos[0].m_PlayerData.m_nFadeDrunkenness = 1;
    gPlayerInfos[0].m_PlayerData.m_nDrugLevel = 0;
    ((CPed*)gPlayerInfos[0].m_ped)->EnableSpeech();
    ((CPed*)gPlayerInfos[0].m_ped)->EnableAllSpeech();
    CPad::GetPad(0)->SetDrunkInputDelay(0);
    CPad::GetPad(0)->bApplyBrakes = false;
    CPad::GetPad(0)->bDisablePlayerEnterCar = false;
    CPad::GetPad(0)->bDisablePlayerDuck = false;
    CPad::GetPad(0)->bDisablePlayerFireWeapon = false;
    CPad::GetPad(0)->bDisablePlayerFireWeaponWithL1 = false;
    CPad::GetPad(0)->bDisablePlayerCycleWeapon = false;
    CPad::GetPad(0)->bDisablePlayerJump = false;
    CPad::GetPad(0)->bDisablePlayerDisplayVitalStats = false;
    gPlayerInfos[0].m_bCanDoDriveBy = 1;
    CTask* t = gPlayerInfos[0].m_ped->m_intelligence->GetTaskManager()->FindTaskByTypeInSlot(3, 0x640);
    if (t) {
        if (t->GetTaskType() == 0x640)
            ((CTaskComplexUseMobilePhone*)t)->Stop((CPed*)gPlayerInfos[0].m_ped);
    }
    CVehicle::bDisableRemoteDetonation = 0;
    CVehicle::bDisableRemoteDetonationOnContact = 0;
    ResetGameLogicState(1);
    char s2 = CGameLogic::GameState;
    if (s2 != 2 && s2 != 1 && FindPlayerPed(-1)->m_pedState != 0x37 && FindPlayerPed(-1)->m_pedState != 0x36)
        Func_465150();
    gRiotIntensity = 0;
    gFireManager.ClearAllScriptFireFlags();
    gStoreVehicleIndex = -1;
    gStoreVehicleWasRandom = 1;
    for (int i = 0; i < 6; i++) {
        gScrB.m_aUpsideDownCars[i].m_nHandle = -1;
        gScrB.m_aUpsideDownCars[i].m_nTime = 0;
    }
    for (int i = 0; i < 16; i++) {
        tStuckCar* r = &gStuckCars.m_aStuckCars[i];
        r->m_CarHandle = -1;
        r->m_LastPos.x = -5000.0f;
        r->m_LastPos.y = -5000.0f;
        r->m_LastPos.z = -5000.0f;
        r->m_LastChecked = -1;
        r->m_StuckRadius = 0.0f;
        r->m_CheckTime = zero.v;
        r->m_CarStuck = zero.v;
        r->m_WarpCar = zero.v;
        r->m_WarpIfStuck = zero.v;
        r->m_WarpIfFlipped = zero.v;
        r->m_WarpIfInWater = zero.v;
        r->m_NumberOfNodesToCheck = zero.v;
    }
    gShowUpdateStats = 1;
    CVehicle::ms_forceVehicleLightsOff = 0;
    gHearingRangeOverride = -1.0f;
    gHelpBoxWidth = 200.0f;
    if (!gFlag) {
        if (!gPlayerInfos[gPlayerIndex].m_pRemoteVehicle)
            gCamera.Restore();
        CPlayerPedData* pd = gPlayerInfos[0].m_ped->m_playerData;
        (pd ? *(char**)pd : 0)[0x1e] &= 0xfe;
        pd = gPlayerInfos[0].m_ped->m_playerData;
        (pd ? *(char**)pd : 0)[0x1e] &= 0xfb;
        gPlayerInfos[0].MakePlayerSafe(0, 10000.0f);
        SetHelpMessage(0, 1, 0, 0);
    }
    for (int n = 0; n < 0x4b; n++) {
        Entry* en = &e[n];
        if (!en->type)
            continue;
        int i;
        switch (en->type) {
            case 1: {
                CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(en->handle);
                if (v)
                    CleanUpThisVehicle(v);
                break;
            }
            case 2: {
                CPed* p = gPedPool->GetAtRef(en->handle);
                if (p)
                    CleanUpThisPed(p);
                break;
            }
            case 3: {
                CCutsceneObject* o = gObjectPool->GetAtRef(en->handle);
                if (o)
                    ReleaseMissionObject((CObject*)o);
                break;
            }
            case 4: // script fx: killed and freed
                i = GetActualScriptThingIndex(en->handle, 1);
                if (i >= 0 && gScriptFx[i].m_pFxSystem) {
                    ((CFxSystem*)gScriptFx[i].m_pFxSystem)->Kill();
                    CTheScripts::RemoveScriptEffectSystem(en->handle);
                }
                break;
            case 5: // group
                i = GetActualScriptThingIndex(en->handle, 8);
                if (i >= 0)
                    RemoveGroup(i);
                break;
            case 7:
                i = GetActualScriptThingIndex(en->handle, 6);
                if (i >= 0)
                    g_cc6090[i] = 0;
                break;
            case 8: // task sequence: freed now unless in use (then on completion)
                i = GetActualScriptThingIndex(en->handle, 4);
                if (i >= 0) {
                    CTaskComplexSequence* sq = gSequences + i;
                    if (!sq->m_RefCnt) {
                        sq->m_bFlushTasks = 0;
                        sq->ClearTasks();
                    } else {
                        sq->m_bFlushTasks = 1;
                    }
                    gSequenceInUse[i] = 0;
                    ScriptSequenceTaskArray[i].m_bUsed = 0;
                }
                break;
            case 9: // decision maker
                i = GetActualScriptThingIndex(en->handle, 7);
                if (i >= 0)
                    RemoveDecisionMaker(i);
                break;
            case 11:
                if (GetActualScriptThingIndex(en->handle, 2) >= 0)
                    RemoveScriptSearchLight(en->handle);
                break;
            case 12:
                if (GetActualScriptThingIndex(en->handle, 3) >= 0)
                    RemoveScriptCheckpoint(en->handle);
                break;
            case 13:
                ReleaseScriptTxd();
                break;
        }
        Remove(en->handle, en->type);
    }
    for (int k = 0; k < 24; k++)
        for (int t2 = 0x18; t2 <= 0x1f; t2++)
            for (int j = 0; j < 5; j++)
                Func_6253b0(j, k, GetPedTypeBit(t2));
    for (int t2 = 0x18; t2 <= 0x1f; t2++)
        for (int j = 0; j < 5; j++)
            Func_6253e0(j, t2);
}

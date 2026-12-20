// Boundary: unproven: objmap low confidence; split by script-system free functions by address (0x468620-0x46f3a0): StartNewScript, ProcessScripts, InitScripts, script readers, etc.
#include "TheScripts.h"
#include "Common.h"
#include "ColPoint.h"
#include "PedIntelligence.h"
#include "DataGlobals.h"
#include "StreamingInfo_407.h"
// 0x466292-0x468550: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include <math.h>
#include "PathNode.h"
#include <string.h>
#include <stdlib.h>
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include "Pool.h"
#include "Matrix.h"
#include "Wanted.h"
#include "FireMgr.h"
#include "rw_min.h"
#include "World.h"
#include "Object.h"
#include "Automobile.h"
#include "Camera.h"
#include "DecisionMakers.h"
#include "BaseModelInfo.h"
#include "ColModel.h"
#include "Timer.h"
#include "PointRoute.h"
#include "PatrolRoute.h"
#include "FlagByteTable.h"
#include "CameraCutFlags.h"
#include "QueuedRoadBlock.h"
#include "NodeAddress.h"
#include "RGBA.h"
#include "PathFind.h"
#include "PlayerInfo.h"
#include "Pad.h"
#include "ScriptParam.h"
#include "RunningScript.h"
#include "UpsideDownCarCheck.h"
#include "StuckCarCheck.h"
#include "StaticObjects.h"
#include "PedGroupMembers.h"
#include "PedGroup.h"
#include "StreamedScripts.h"
#include "Vehicle.h"
#include "Bike.h"
#include "Physical.h"
#include "Ped.h"
#include "Vector.h"
#include "TxdPool.h"
#include "MenuMgr.h"
#include "DataGlobalsC.h"
#include "Pools.h"
#include "MissionCleanup.h"
#include "Rect.h"
#include "Sprite2d.h"
#include "TheScriptsData.h"
#include "Pickups.h"
#include "Brains.h"
#include "BuildingSwaps.h"
#include "ScrObj.h"
#include "Text.h"
#include "AudioEngine.h"
#include "EventGroup.h"
#include "AEAudioPlatform.h"
#include "Fx.h"
#include "CivilianPed.h"
#include "EmergencyPed.h"
#include "CopPed.h"
#include "events/EventClasses.h"
#include "Task.h"
#include <stdio.h>
#include <new>
#include "PlayerPed.h"
#include "Zone.h"
#include "PopulationCounts.h"
#include "AEAudioGameState.h"
#include "PedScriptedTaskRecord.h"
#include "ScriptModelList.h"
#include "PlacedSlotParams.h"
#include "CByteField_e.h"
#include "WaitingForBrain.h"                                          // gWaitingEntities (0xabf020): entity, short brain index
#include "RoadBlocks.h"
#include "AnimBlendAggregate.h"
#include "CarCtrl.h"
#include "CarRoadLinks.h"
#include "Clock.h"
#include "ColStore.h"
#include "ControllerCameraDrafts.h"
#include "EntryExitManager.h"
#include "FileIO.h"
#include "FindPlayer.h"
#include "Garages.h"
#include "HudDraw.h"
#include "IplStore.h"
#include "PathSteering.h"
#include "PedPopulation.h"
#include "PedTypes.h"
#include "Plane.h"
#include "PostEffects.h"
#include "SaveGame.h"
#include "ScriptBrainsAndTaskHelpers.h"
#include "ScriptEffects.h"
#include "Stats.h"
#include "Streaming.h"
#include "TextFunctions.h"
#include "TheZones.h"
#include "Train.h"
#include "TxdStore.h"
#include "VisibilityPlugins.h"
#include "Weather.h"
#include "CEvent.h"
#include "Chain.h"
#include "ColourSet.h"
#include "Decision.h"
#include "GameLogic.h"
#include "GangWars.h"
#include "LoadingScreen.h"
#include "MarkerRecords.h"
#include "MenuPages.h"
#include "PedIK.h"
#include "PedIntelligenceProcess.h"
#include "PlayerPedControl.h"
#include "Restart.h"
#include "RunningScriptCommands1400.h"
#include "ScriptManager.h"
#include "ScriptSearchLightTests.h"
#include "ScriptSearchLights.h"
#include "TaskComplexSequenceSlots.h"
#include "TaskComplexUseMobilePhone.h"
#include "TaskComplexWanderCop.h"
#include "TaskSimpleSetCharIgnoreWeaponRangeFlag.h"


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
// ProcessCommandsNtoN+99 member functions, one per hundred opcodes (data at 0x914bb0)
typedef char (CRunningScript::*CommandFn_46e)(int command);

// commands 200-299; written lazily: a command not written yet stops at its original case label
CRunningScript* gActiveScripts;       // 0xb02d98
CRunningScript* gIdleScripts;         // 0xac02cc
float CTheScripts::fCameraHeadingWhenPlayerIsAttached; // 0xabbe1c
float CTheScripts::fCameraHeadingStepWhenPlayerIsAttached; // 0xabbe18
CRunningScript gScriptsArray[0x60]; // 0xb02da0 0x60 running scripts of 0xe0
tBuildingSwap gBuildingSwapArray[25];       // 0xabc3a0 building swaps: building, model, old model
int gLastRandomPedId;                  // 0xabf014 set to -1 with gLastMissionPassedTime by 0x46dcc0 (0xabf010 is gUsedObjects[394].nModelIndex)
int gOnAMissionFlag;                  // 0xabf01c a script-space offset (Scripts/RunningScript.cpp), saved by 0x5ef7b0
char gFadeInAfterMission;       // 0xabb8f7
char gFailCurrentMission;                  // 0xabbe29
int gScriptPickupCycleIndex;                   // 0xabbe2c
char gMiscAbbe3a;               // 0xabbe3a
short gScriptsUpdated; // 0xabc16c

template <class T>
static void SetColour_46d(T* p, const CRGBA& c) {
    p[0] = c.r;
    p[1] = c.g;
    p[2] = c.b;
    p[3] = c.a;
}
// the intro text line's defaults (InitScripts 0x46dbb0, ProcessScripts 0x46ef30)
__forceinline static void ResetIntroText_46d(tScriptText* e, float wrapX, float centreSize, bool screenWidth = false) {
    e->Scale[0] = 0.48f;
    e->Scale[1] = 1.12f;
    SetColour_46d(e->Color, CRGBA(0xe1, 0xe1, 0xe1, 0xff));
    if (screenWidth)
        wrapX = centreSize = (float)gScreenW;
    e->WrapX = wrapX;
    e->CentreSize = centreSize;
    e->HasRightJustify = 0;
    e->Justify = 0;
    e->IsCentered = 0;
    e->HasBg = 0;
    e->HasBgTextOnly = 0;
    SetColour_46d(e->BgColor, CRGBA(0x80, 0x80, 0x80, 0x80));
    e->IsProportional = 1;
    SetColour_46d(e->DropShadowColor, CRGBA(0, 0, 0, 0xff));
    e->DropShadow = 2;
    e->TextEdge = 0;
    e->Pos[0] = 0.0f;
    e->IsDrawBeforeFade = 0;
    e->Pos[1] = 0.0f;
    e->FontStyle = 1;
    memset(e->GXTKey, 0, 8);
    e->NumberToInsert1 = -1;
    e->NumberToInsert2 = -1;
}

// 0x468320
int ReadScriptInt(char** cursor) {
    int value = *(int*)*cursor;
    *cursor += 4;
    return value;
}

// 0x468340
unsigned short ReadScriptWord(char** cursor) {
    unsigned short value = *(unsigned short*)*cursor;
    *cursor += 2;
    return value;
}

// 0x468360
short ReadScriptShort(char** cursor) {
    short value = *(short*)*cursor;
    *cursor += 2;
    return value;
}

// 0x468380
char ReadScriptByte(char** cursor) {
    char value = **cursor;
    ++*cursor;
    return value;
}

// InitScripts and both script starters see the definition of Init in this unit.
// 0x469860
void CRunningScript::Init() {
    memcpy(name, "noname", 7);
    base = 0;
    prev = 0;
    next = 0;
    ip = 0;
    for (int i = 0; i < 8; i++)
        stack[i] = 0;
    wakeTime = 0;
    *(int*)&active = 0; // active, condResult, missionCleanup, external
    field_c8 = 0;
    brainType = 0xff;
    sp = 0;
    for (int i = 0; i < 32; i++)
        locals[i] = 0;
    timers[0] = 0;
    timers[1] = 0;
    *(int*)&andOrState = 0x1000000; // andOrState, notFlag, deathArrestCheck
    wastedOrBusted = 0;
    skipTarget = 0;
    isMission = 0;
}

// script draw commands (0x80 of 0x3c at 0xb0a6c0, see TheScriptsData.h) of one fade pass
// 0x469980
void DrawScriptSprites(char pass) {
    tScriptRectangle* d = IntroRectangles;
    for (int n = 0x80; n; n--, d++) {
        if (d->m_bDrawBeforeFade != pass)
            continue;
        switch (d->m_nType) {
            case 1:
                gMenu.Func_58cbc0(d->cornerA[0], d->cornerA[1], d->cornerB[0], d->gxt1, d->gxt2, (char)d->m_Alignment);
                break;
            case 2: {
                CRect r = {d->cornerA[0], d->cornerB[1], d->cornerB[0], d->cornerA[1]};
                gMenu.DrawWindow_587b40(&r, d->gxt1, 0, CRGBA(0, 0, 0, 0xbe), (char)d->m_nTextboxStyle, true);
                break;
            }
            case 3: {
                CRect r = {d->cornerA[0], d->cornerB[1], d->cornerB[0], d->cornerA[1]};
                DrawRect(r, *(CRGBA*)d->m_nTransparentColor);
                break;
            }
            case 4: {
                CRect r = {d->cornerA[0], d->cornerB[1], d->cornerB[0], d->cornerA[1]};
                gScriptSprites[d->m_nTextureId].DrawTexturedRect(r, *(CRGBA*)d->m_nTransparentColor);
                break;
            }
            case 5: {
                float cx = (d->cornerB[0] + d->cornerA[0]) * 0.5, cy = (d->cornerB[1] + d->cornerA[1]) * 0.5;
                float hw = cx - d->cornerA[0], hh = cy - d->cornerA[1];
                float c = cos(d->m_nAngle), s = sin(d->m_nAngle);
                float a = hh * c, b = hw * s, e = c * hw, f = s * hh, g = -hw * s, h = -hw * c;
                gScriptSprites[d->m_nTextureId].Func_7580c0(cx + f + h, (g - a) + cy, f + e + cx, (b - a) + cy, (h - f) + cx,
                                                            g + a + cy, cx + (e - f), cy + b + a, *(CRGBA*)d->m_nTransparentColor);
                break;
            }
        }
    }
}

// 0x469c40
void MissionCleanupInit() {
    for (int i = 0; i < 0x400; i++)
        gMissionLocals[i] = 0;
}

// takes an idle script, starts it at ip and puts it on the active list
// 0x469cb0
CRunningScript* StartNewScript_469cb0(char* ip) {
    CRunningScript* s = gIdleScripts;
    CRunningScript*& next = s->next;
    CRunningScript*& prev = s->prev;
    if (prev)
        prev->next = next;
    else
        gIdleScripts = next;
    if (next)
        next->prev = prev;
    s->Init();
    s->ip = ip;
    next = gActiveScripts;
    prev = 0;
    if (gActiveScripts)
        gActiveScripts->prev = s;
    gActiveScripts = s;
    s->active = 1;
    return s;
}

// 0x469d10
CRunningScript* StartNewScriptAtIndex_469d10(char* ip, unsigned short index) {
    CRunningScript* target = &gScriptsArray[(unsigned int)index];
    CRunningScript* s = gIdleScripts;
    if (s) {
        do {
            if (s == target)
                break;
            s = s->next;
        } while (s);
    }
    if (!s)
        return s;
    CRunningScript*& next = s->next;
    CRunningScript*& prev = s->prev;
    if (prev)
        prev->next = next;
    else
        gIdleScripts = next;
    if (next)
        next->prev = prev;
    s->Init();
    s->ip = ip;
    next = gActiveScripts;
    prev = 0;
    if (gActiveScripts)
        gActiveScripts->prev = s;
    gActiveScripts = s;
    s->active = 1;
    return s;
}

// 0x469da0
int GetRunningScriptIndex(CRunningScript* script) {
    return script - gScriptsArray;
}

// 0x469dd0
void StartTestScript() { StartNewScript_469cb0(gScriptSpace); }

// gOnMissionFlag is used as a byte offset into the table at 0xac12d0
// 0x469de0
bool CTheScripts::IsPlayerOnAMission() {
    if (gOnAMissionFlag && *(int*)(gScriptSpace + gOnAMissionFlag) == 1) {
        return true;
    }
    return false;
}

// 0x46a070
bool FindChunk(void* stream, const char* name) { return true; }
// the mission's pending fade-in (0xabb8f7): a 0.5 s fade in unless player 0's state is 1 or 2, and pad bit 5
// of +0x10e cleared
// 0x46a080
void Func_46a080() {
    if (!gFadeInAfterMission)
        return;
    char s = gPlayerInfos[0].m_nPlayerState;
    gFadeInAfterMission = 0;
    if (s == 2 || s == 1)
        return;
    gCamera.Fade(0.5f, 1);
    CPad::GetPad(0)->DisablePlayerControls &= 0xffdf;
}

// 0x46a0d0 target: ?GetAtRef@?$ObjectPool@VCCutsceneObject@@@@QAEPAVCCutsceneObject@@H@Z
template CCutsceneObject* ObjectPool<CCutsceneObject>::GetAtRef(int);

// 0x46a100 target: ?GetRef@?$ObjectPool@VCCutsceneObject@@@@QAEHPAVCCutsceneObject@@@Z
template int ObjectPool<CCutsceneObject>::GetRef(CCutsceneObject*);
// the 0x80 script sprites deleted and the "script" txd removed when loaded
// 0x46ab90
void ReleaseScriptTxd() {
    CSprite2d* sp = gScriptSprites;
    int n = 0x80;
    do {
        sp->DeleteTexture();
        sp++;
    } while (--n != 0);
    int s = FindTxdSlot("script");
    if (s == -1)
        return;
    CTxdDef* e = gTxdPool->flags[s].free ? 0 : &gTxdPool->objects[s];
    if (e->txd)
        RemoveTxd(s);
}

// the decision makers, created on first use
// 0x46d320
CDecisionMakers* GetDecisionMakers() {
    if (!gDecisionMakers)
        gDecisionMakers = new CDecisionMakers;
    return gDecisionMakers;
}

// CTheScripts::Init: the script space and running scripts reset, main.scm (or the mission pack's
// SCR.SCM) loaded, and the script-driven subsystems cleared
// 0x46dbb0
void InitScripts() {
    memset(gScriptSpace, 0, 0x41ac8);
    for (int i = 0; i < 0x400; i++)
        gMissionLocals[i] = 0;
    CRunningScript* prev = 0;
    gActiveScripts = 0;
    for (int i = 0; i < 0x60; ++i) {
        gScriptsArray[i].Init();
        gScriptsArray[i].next = prev;
        gScriptsArray[i].prev = 0;
        if (prev)
            prev->prev = &gScriptsArray[i];
        prev = &gScriptsArray[i];
    }
    gIdleScripts = prev;
    MissionCleanUp.count = 0;
    for (unsigned short i = 0; i < 0x4b; i++) {
        MissionCleanUp.e[i].type = 0;
        MissionCleanUp.e[i].handle = 0;
    }
    for (unsigned short i = 0; i < 6; i++) {
        gScrB.m_aUpsideDownCars[i].m_nHandle = -1;
        gScrB.m_aUpsideDownCars[i].m_nTime = 0;
    }
    for (unsigned short i = 0; i < 0x10; i++) {
        gStuckCars.m_aStuckCars[i].m_CarHandle = -1;
        gStuckCars.m_aStuckCars[i].m_LastPos = CVector(-5000.0f, -5000.0f, -5000.0f);
        gStuckCars.m_aStuckCars[i].m_StuckRadius = 0.0f;
        gStuckCars.m_aStuckCars[i].m_LastChecked = -1;
        gStuckCars.m_aStuckCars[i].m_CheckTime = 0;
        gStuckCars.m_aStuckCars[i].m_CarStuck = 0;
        gStuckCars.m_aStuckCars[i].m_WarpCar = 0;
        gStuckCars.m_aStuckCars[i].m_WarpIfStuck = 0;
        gStuckCars.m_aStuckCars[i].m_WarpIfFlipped = 0;
        gStuckCars.m_aStuckCars[i].m_WarpIfInWater = 0;
        gStuckCars.m_aStuckCars[i].m_NumberOfNodesToCheck = 0;
    }
    gBrains.ResetScriptBrains();
    gScriptModels.Init();
    for (int i = 0; i < 0x96; i++) {
        gWaitingEntities[i].entity = 0;
        gWaitingEntities[i].brain = -1;
    }
    if (gMissionPackGame) {
        int n = 0;
        do {
            if (!gMenu.CheckMissionPackValidMenu())
                goto done_pack;
            SetUserFilesWorkDir();
            sprintf(gStatNameBuf, "MPACK//MPACK%d//SCR.SCM", gMissionPackGame);
            FILE* f = FileOpen(gStatNameBuf, "rb");
            if ((intptr_t)f > 0) {
                n = FileRead(f, gScriptSpace, 200000);
                FileClose(f);
            }
        } while (n < 1);
        gText.Load(0);
    done_pack:
        SetWorkDir("");
        if (gMissionPackGame)
            goto loaded;
    }
    {
        SetWorkDir("data\\script");
        FILE* f = FileOpen("main.scm", "rb");
        FileRead(f, gScriptSpace, 200000);
        FileClose(f);
    }
loaded:
    SetWorkDir(""); // sic, repeated after a successful mission pack load
    gStoreVehicleIndex = -1;
    gStoreVehicleWasRandom = 1;
    gOnAMissionFlag = 0;
    gLastMissionPassedTime = 0xffffffff;
    gLastRandomPedId = -1;
    for (int i = 0; i < 395; i++) {
        memset(gUsedObjects[i].szModelName, 0, sizeof gUsedObjects[i].szModelName);
        gUsedObjects[i].nModelIndex = 0;
    }
    gNumUsedObjects = 0; // 0xabc4dc
    ReadUsedObjects();
    ResolveUsedObjects();
    for (int i = 0; i < 200; i++)
        gMissionOffsets[i] = 0;
    gMissionActive = 0;
    gUsingAMultiScriptFile = 1;
    gMainScriptSize = 0;
    gLargestMissionScriptSize = 0;
    gNumberOfMissionScripts = 0;
    gNumExclusive = 0;
    gLargestNumberOfMissionScriptLocalVariables = 0;
    ReadMissionInfo();
    if (!gMissionPackGame)
        gStreamedScripts.ReadStreamedScriptData(); // 0x475f50: the sizes and script-file index of each registered streamed script
    gForcedCarModel = -1;
    CTheScripts::fCameraHeadingWhenPlayerIsAttached = 0.0f;
    gFailCurrentMission = 0;
    CTheScripts::fCameraHeadingStepWhenPlayerIsAttached = 0.0f;
    gScriptPickupCycleIndex = 0;
    gFlag = 0;
    gDisplayNonMiniGameHelpMessages = 1;
    gPlayerHasMetDebbieHarry = 0;
    gRiotIntensity = 0;
    gPlayerIsOffTheMap = 0;
    gRadarZoomValue = 0;
    gRadarShowBlipOnAllLevels = 0;
    gHideAllFrontEndMapBlips = 0;
    gDisplayHud = 1;
    gChainUp = 1;
    gChainDown = 1;
    gEnableCraneRelease = 1;
    gDrawCrossHair = 0;
    gAllowScriptedFixedCameraCollision = 0;
    gHelpFlag = 1;
    gFadeInAfterMission = 0;
    gDrawOddJobTitleBeforeFade = 1;
    gDrawSubtitlesBeforeFade = 1;
    for (int i = 0; i < 16; i++) {
        gScriptSpheres[i].m_bUsed = 0;
        gScriptSpheres[i].m_nUniqueId = 1;
        gScriptSpheres[i].m_nId = 0;
        gScriptSpheres[i].m_vCoords = CVector(0, 0, 0);
        gScriptSpheres[i].m_fRadius = 0.0f;
    }
    for (int i = 0; i < 96; i++) {
        ResetIntroText_46d(&IntroTextLines[i], 0.0f, 0.0f, true);
    }
    gScriptTextIndex = 0; // 0xabc4d8
    gMiscAbbe3a = 0;
    gUseMessageFormatting = 0;
    gMessageCentre = 0; // 0xabc4d4
    gMessageWidth = 0; // 0xabc4d0
    for (int i = 0; i < 128; i++) {
        IntroRectangles[i].cornerA[0] = 0.0f;
        IntroRectangles[i].cornerA[1] = 0.0f;
        IntroRectangles[i].cornerB[0] = 0.0f;
        IntroRectangles[i].cornerB[1] = 0.0f;
        IntroRectangles[i].m_nAngle = 0.0f;
        IntroRectangles[i].m_nType = 0;
        IntroRectangles[i].m_bDrawBeforeFade = 0;
        IntroRectangles[i].m_nTextureId = -1;
        SetColour_46d(IntroRectangles[i].m_nTransparentColor, CRGBA(0xff, 0xff, 0xff, 0xff));
        IntroRectangles[i].gxt1[0] = 0;
        IntroRectangles[i].m_nTextboxStyle = 3;
    }
    gScriptRectIndex = 0; // 0xabc4cc
    for (unsigned short i = 0; i < 0x80; i++)
        gScriptSprites[i].DeleteTexture();
    int slot = FindTxdSlot("script");
    if (slot != -1) {
        CTxdDef* d = gTxdPool->flags[slot].free ? 0 : &gTxdPool->objects[slot];
        if (d->txd)
            RemoveTxd(slot);
    }
    for (int k = 0; k < 25; k++) {
        gBuildingSwapArray[k].m_pBuilding = 0;
        gBuildingSwapArray[k].m_nNewModelIndex = -1;
        gBuildingSwapArray[k].m_nOldModelIndex = -1;
    }
    for (int i = 0; i < 20; i++)
        gObjects[i] = 0;
    ClearAllSuppressedCarModels();
    ClearAllVehicleModelsBlockedByScript();
    InitScriptPairs();
    InitScriptRecords();
    for (int i = 0; i < 0x100 / 8; i++) {
        gScriptFx[i].m_bUsed = 0;
        gScriptFx[i].m_nId = 1;
        gScriptFx[i].m_pFxSystem = 0;
    }
    for (int i = 0; i < 8; i++) {
        tScriptSearchlight& e = ScriptSearchLightArray[i];
        e.m_bUsed = 0;
        e.m_bClipIfColliding = 0;
        e.m_bEnableShadow = 1;
        e.m_nCurrentState = 0;
        e.m_nId = 1;
        e.m_Origin.Set(0, 0, 0);
        e.m_Target.Set(0, 0, 0);
        e.m_fTargetRadius = 0.0f;
        e.m_fBaseRadius = 0.0f;
        e.m_PathCoord1.Set(0, 0, 0);
        e.m_PathCoord2.Set(0, 0, 0);
        e.m_fPathSpeed = 0.0f;
        e.m_AttachedEntity = 0;
        e.m_FollowingEntity = 0;
        e.m_Tower = 0;
        e.m_Housing = 0;
        e.m_Bulb = 0;
    }
    NumberOfScriptSearchLights = 0;
    for (int i = 0; i < 0xa0 / 8; i++) {
        gScrN[i].m_bUsed = 0;
        gScrN[i].m_nId = 1;
        gScrN[i].m_Checkpoint = 0;
    }
    gNumberOfScriptCheckpoints = 0;
    for (int i = 0; i < 0x100 / 4; i++) {
        ScriptSequenceTaskArray[i].m_bUsed = 0;
        ScriptSequenceTaskArray[i].m_nId = 1;
    }
    InitScriptEffects();
    InitTaskSequences();
    InitScriptMarkers();
    Func_4ba430();
    Func_4ba560();
    if (!gDecisionMakers)
        gDecisionMakers = new CDecisionMakers;
}

// CTheScripts::Process: per-frame script lists, intro texts / sprites reset, every active script run
// with its timers advanced, then script brains of peds
// 0x46ef30
void ProcessScripts() {
    if (gReplayMode == 1)
        return;
    gCommandsExecuted = 0;
    gScriptsUpdated = 0;
#ifdef GTA_PORT
    // Port: the script timers (TIMERA/B, each script's local timers) dropped the fraction of a ms every frame, up to
    // 13% slow above 30 fps (docs/fps S4). Above 30 fps the fraction is carried to the next frame, as Timer.cpp
    // does for gTimeMs; at 30 fps or slower the original truncation.
    static double s_scriptMsCarry;
    int ms;
    if (PortK() == 1.0f) {
        s_scriptMsCarry = 0.0;
        ms = (int)(unsigned)(gTimeStepNonClipped / 50.0 * 1000.0);
    } else {
        double msWithCarry = gTimeStepNonClipped / 50.0 * 1000.0 + s_scriptMsCarry;
        ms = (int)(unsigned)msWithCarry;
        s_scriptMsCarry = msWithCarry - (double)ms;
    }
#else
    int ms = (int)(unsigned)(gTimeStepNonClipped / 50.0 * 1000.0);
#endif
    gScrB.UpdateTimers();
    gStuckCars.Process();
    MissionCleanUp.CheckCollisionLoaded();
    DrawScriptSpheres();
    ProcessAllSearchLights();
    ProcessWaitingForScriptBrain();
    if (gFailCurrentMission)
        gFailCurrentMission--;
    if (gMiscAbbe3a) {
        for (tScriptText* e = IntroTextLines; e < IntroTextLines + 96; e++) {
            ResetIntroText_46d(e, 182.0f, 640.0f);
        }
        gScriptTextIndex = 0; // 0xabc4d8
        for (tScriptRectangle* e = IntroRectangles; e < IntroRectangles + 128; e++) {
            e->m_nType = 0;
            e->m_bDrawBeforeFade = 0;
        }
        gScriptRectIndex = 0; // 0xabc4cc
        if (gMiscAbbe3a == 1)
            gMiscAbbe3a = 0;
    }
    gMissionLocals[32] += ms;
    gMissionLocals[33] += ms;
    CRunningScript* s = gActiveScripts;
    LoadingScreenStep();
    while (s) {
        gScriptsUpdated++;
        CRunningScript* next = s->next;
        s->timers[0] += ms;
        s->timers[1] += ms;
        s->Process();
        s = next;
        if (!s || !s->active)
            break;
    }
    LoadingScreenStep();
    ObjectPool<CPed>* peds = gPedPool;
    for (int i = peds->size; i;) {
        i--;
        CPed* p = ((CPed*)(peds->objects + i));
        if (!(peds->GetFlagsByte(i) & 0x80) && p && p->m_createdBy == 2)
            p->m_intelligence->RecordEventForScript(0, 0);
    }
}

// Constant-return routines retained by retail; original owning type is unestablished.
// 0x46a060
char Func_46a060() { return 1; }


// Retail leaf entries return incoming ECX without accessing storage. The owning
// types are unestablished; fastcall adapters preserve the observed x86 ABI.
// 0x468650
void* __fastcall Func_468650(void* self) { return self; }

// 0x468660
void* __fastcall Func_468660(void* self) { return self; }

// 0x4686b0
void* __fastcall Func_4686b0(void* self) { return self; }

// 0x46a370
void* __fastcall Func_46a370(void* self) { return self; }

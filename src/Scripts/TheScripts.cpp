#include "MissionSegmentHeader.h"
#include "ScriptParam.h"
#include "SetPiece.h"
#include "LoadMonitor.h"
#include "HandlingData.h"
#include "Maths.h"
#include "tasks/TaskComplexClasses.h"
#include "ControllerCameraDrafts.h"
#include "DataGlobals.h"
#include "StreamingInfo_407.h"
#include "AudioZones.h"
#include "CarGenerator.h"
#include "SpecialPlateHandler.h"
#include "RGBA.h"
#include "Cam.h"
#include "PlayerPed.h"
#include "MenuMgr.h"
#include "MissionCleanup.h"
#include "GroupMembers.h"
#include "DecisionMakers.h"
#include "World.h"
#include "VecMag.h"
#include "HudColours.h"
#include "Pools.h"
#include "BuildingSwaps.h"
#include "CarCounts.h"
#include "StreamedScripts.h"
#include "Wanted.h"
#include "PathFind.h"
#include "PathNode.h"
#include "PlayerInfo.h"
#include "PedIntelligence.h"
#include "SurfaceInfos.h"
#include "Vehicle.h"
#include "TaskManager.h"
#include "Text.h"
#include "AudioEngine.h"
#include "EventGroup.h"
#include "Task.h"
#include "events/EventClasses.h"
#include "Automobile.h"
#include "Plane.h"
#include "Heli.h"
#include "Garage.h"
#include "PedGroup.h"
#include "ZoneInfo.h"
#include "Boat.h"
#include "ColData.h"
#include "Pickups.h"
#include "Darkel.h"
#include "Train.h"
#include "AnimBlendAssoc.h"
#include "EntryExit.h"
#include "Fire.h"
#include "VehicleModelInfo.h"
#include "PedModelInfo.h"
#include "Bike.h"
#include "MonsterTruck.h"
#include "QuadBike.h"
#include "Bmx.h"
#include "Trailer.h"
#include "Camera.h"
#include "Vector2D.h"
#include "StuckCarCheck.h"
#include "UpsideDownCarCheck.h"
#include "CivilianPed.h"
#include "EmergencyPed.h"
#include "CopPed.h"
#include "Brains.h"
#include "Weapon.h"
#include "Pad.h"
#include "Common.h"
#include "Object.h"
#include "PedAttractorManager.h"
#include "AnimManager.h"
#include "Fx.h"
#include "FxManager.h"
#include "IdList.h"
#include "FxQuality.h"
#include "DamageMgr.h"
#include "DamageCalc.h"
#include "tasks/TaskSimpleClasses.h"
#include "Entity.h"
#include "FireMgr.h"
#include "TheScriptsData.h"
#include "Clothes.h"
#include <stdio.h>
#include <new>
#include <string.h>
// 0x47a1b1-0x4936b0: trivial functions
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "RunningScript.h"
#include <math.h>
#include "ColModel.h"
#include "ColPoint.h"
#include "BaseModelInfo.h"
#include "Ped.h"
#include "Entity.h"
#include "StaticObjects.h"
#include "RwGlobals.h"
#include "Timer.h"
#include "Zone.h"
#include "PopulationCounts.h"
#include "DataGlobalsC.h"
#include "HandlingMgr.h"
#include "AEAudioGameState.h"
#include "PedScriptedTaskRecord.h"
#include "OnscreenTimer.h"
#include "ScriptModelList.h"
#include "Sprite2d.h"
#include "IdVector.h"
#include "IntTriple.h"
#include "Shadows.h"
#include "CollisionTests.h"
#include "TextFunctions.h"
#include "ModelInfoClasses.h"
#include "Stats.h"
#include "WeaponProjectiles.h"
#include "EntryExitManager.h"
#include "ShadowLights.h"
#include "MarkerQueue.h"
#include "PedPopulation.h"
#include "AEPedSpeechAudioEntity.h"
#include "rw_api.h"
#include "MouseState.h"
#include "TagManager.h"
#include "RoadBlocks.h"
#include "TheScripts.h"
#include "Credits.h"
#include "GangWars.h"
#include "AEAudioPlatform.h"
#include "AEPedSpeechAudioEntity.h"
#include "AnimBlendAggregate.h"
#include "CarCtrl.h"
#include "CarEnterExit.h"
#include "CarRoadLinks.h"
#include "Cheats.h"
#include "Clock.h"
#include "ColStore.h"
#include "Conversations.h"
#include "Corona.h"
#include "FileIO.h"
#include "FindPlayer.h"
#include "Font.h"
#include "GameFlags.h"
#include "Garages.h"
#include "Hash.h"
#include "HudDraw.h"
#include "HudMessages.h"
#include "LicensePlates.h"
#include "MenuRows.h"
#include "Object.h"
#include "PedObstacleRouting.h"
#include "PostEffects.h"
#include "Radar.h"
#include "SaveGame.h"
#include "ScriptBrainsAndTaskHelpers.h"
#include "ScriptFieldAccessors.h"
#include "Shopping.h"
#include "Streaming.h"
#include "TheScripts.h"
#include "TheZones.h"
#include "Timer.h"
#include "TxdStore.h"
#include "VisibilityPlugins.h"
#include "WaterLevel.h"
#include "Weather.h"
#include "World.h"
#include "C3dMarker.h"
#include "CEvent.h"
#include "CTaskSimpleNone.h"
#include "Chain.h"
#include "ColourSet.h"
#include "Cutscene.h"
#include "EntityScanner.h"
#include "GameLogic.h"
#include "GangInfo.h"
#include "LoadingScreen.h"
#include "MarkerRecords.h"
#include "MenuPages.h"
#include "PackedPosAngles.h"
#include "RenderList.h"
#include "Restart.h"
#include "RunningScriptCommands1400.h"
#include "ScriptManager.h"
#include "StaticShadows.h"
#include "TaskSimpleSetCharIgnoreWeaponRangeFlag.h"
#include "TheScripts.h"
#include "unit_48bfc0.h"
unsigned short g_c97e3c[20]; // 0xc97e3c
int gScrPairs[32]; // 0xcc6010
tScriptParam gScriptParams[32]; // 0xabb610
tScriptSequence ScriptSequenceTaskArray[0x40]; // 0xabb8f8
CScriptModelList gScriptModels; // 0xabff18
COnscreenTimer gOnscreenTimer; // 0xc0fd80
ObjectPool<CPed>* gPedPool; // 0xc018a8
ObjectPool<CVehiclePoolSlot>* gVehiclePool; // 0xc018ac
ObjectPool<CCutsceneObject>* gObjectPool; // 0xc018b4
unsigned short gGroupIds_c96758[8]; // 0xc96758


CStreamedScripts gStreamedScripts; // 0xabf4d0
tUsedObject gUsedObjects[395]; // 0xabc4e0
void SetBlipEntryExit(int blip, CEntryExit* ee);                                                           // 0x5a10f0
void RpClumpForAllAtomics(void* c, void* cb, void* data);                    // 0x77e360
char gDisplayNonMiniGameHelpMessages; // 0xabbe27
extern CRunningScript* gActiveScripts; // 0xb02d98
extern CRunningScript* gIdleScripts;   // 0xac02cc
// commands 2200-2299 part 2 (suffix _2b)
CPedAttractorManager* GetPedAttractorManager();                                                              // 0x608cd0
unsigned short gScriptRectIndex; // 0xabc4cc
// case 0x941 writes byte +1 of ScriptSearchLightArray[i] (0xb0c6c1 + i * 0x7c): tScriptSearchlight::m_bClipIfColliding
char gFlag; // 0xabbe28
char gHelpFlag; // 0xabb9fa
float CVehicle::ms_fRailTrackResistance = 0.003f; // 0x94b9ec (Vehicle .data order)
float g_94b9f0_a45 = 0.003f; // 0x94b9f0
int g_b0caac = 0;               // 0xb0caac (counter, incremented by 0xa50)
// ---- commands 0x9c4.. (part 1 of 2): declarations (placeholder names, address-resolved)
// commands 2548-2599 (part 2); suffix _x1 = this block's declarations
// pools and callees of commands 300-699 (placeholder names unless the codebase names them)
// declarations for the commands written from the full linear decode (suffix _la)
__declspec(noinline) bool IsVehicleStopped(CVehicle* veh);                     // 0x48b730
unsigned short gScriptTextIndex; // 0xabc4d8
CUpsideDownCarCheck gScrB; // 0xac029c
// pools and callees of commands 700-999 (placeholder names unless the codebase names them)
// declarations of commands 0x2c0..0x31e (worker 700_0)
void HighlightImportantArea(intptr_t id, float x1, float y1, float x2, float y2, float z); // 0x48b370
tScriptSphere gScriptSpheres[16]; // 0xb08bc0
// commands 801-877 (some): callees by address
// script things by type: 0 0xb08bc0 (0x18 each), 1 0xabbaa0 (8), 2 0xb0c6c0 (0x7c), 3 0xabba00 (8),
// 4 0xabb8f8 (4), 5 0xbff250 (0x28), 6 0xcc6010 / 0xcc6090, 7 decision makers, 8 0xc96758 / 0xc96768;
// a handle is index | reference << 16
// callees and globals of commands 0x384..0x3dc of ProcessCommands900To999 (placeholders named by address)
int AddScriptSphere(intptr_t id, CVector coords, float radius);                                      // 0x488ea0 script sphere
float gTimeStepMin; // 0xc0fd48
// SCM header (main.scm at 0xac12d0): each segment starts with a jump whose target is at +3; segment
// data at target + 8 (the first jump's target is the dword at 0xac12d3)
unsigned short gNumUsedObjects; // 0xabc4dc
short gNumExclusive; // 0xabbe34
int gMissionOffsets[200]; // 0xabbe48
int gColPointsGuard_b0d040; // 0xb0d040 init guard of the function static below
CColPoint gColPoints_b0cac0[32]; // 0xb0cac0 static col points (32 x 0x2c; peek: the next object the original refers to is 0xb0d040 = 0xb0cac0 + 32 * 0x2c)
void HighlightImportantArea(intptr_t id, float x1, float y1, float x2, float y2, float z); // 0x48b370
void HighlightImportantAngledArea(intptr_t id, float x1, float y1, float x2, float y2, float x3, float y3, float x4,
                                       float y4, float z);                                                       // 0x48b440
// callees of commands 1000-1399 (fork D)
extern CRunningScript* gActiveScripts;                      // 0xb02d98
extern CRunningScript* gIdleScripts;                        // 0xac02cc
int SetShortRangeCoordBlip(unsigned char type, CVector pos, int colour, int display, intptr_t scriptName); // 0x5a0af0 a radar blip at pos (handle)
// callees of commands 1100-1199 (fork 1100_0)
int SetShortRangeCoordBlip(unsigned char type, CVector pos, int colour, int display, intptr_t scriptName); // 0x5a0af0 a radar blip at pos (handle)
CVector gVec_94b37c = CVector(0.0f, 4.8f, -1.3f); // 0x94b37c
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies).
float gGameAccelerationConst_TheScripts1 = 0.0004f; // 0x914b48
// 0x8995e0 target: ??__EgGameAccelerationConstX10_TheScripts1@@YAXXZ
float gGameAccelerationConstX10_TheScripts1 = gGameAccelerationConst_TheScripts1 * 10.0; // 0xabb608
float gGameAccelerationConst_TheScripts2 = 0.0004f; // 0x914b60
// 0x899600 target: ??__EgGameAccelerationConstX10_TheScripts2@@YAXXZ
float gGameAccelerationConstX10_TheScripts2 = gGameAccelerationConst_TheScripts2 * 10.0; // 0xb081a0
float gGameAccelerationConst_TheScripts3 = 0.0004f; // 0x914d8c
// 0x8996e0 target: ??__EgGameAccelerationConstX10_TheScripts3@@YAXXZ
float gGameAccelerationConstX10_TheScripts3 = gGameAccelerationConst_TheScripts3 * 10.0; // 0xb0caa0
float gGameAccelerationConst_TheScripts4 = 0.0004f; // 0x914da0
// 0x899700 target: ??__EgGameAccelerationConstX10_TheScripts4@@YAXXZ
float gGameAccelerationConstX10_TheScripts4 = gGameAccelerationConst_TheScripts4 * 10.0; // 0xb0caa4
float gGameAccelerationConst_TheScripts5 = 0.0004f; // 0x914dec
// 0x899720 target: ??__EgGameAccelerationConstX10_TheScripts5@@YAXXZ
float gGameAccelerationConstX10_TheScripts5 = gGameAccelerationConst_TheScripts5 * 10.0; // 0xb0caa8
float gGameAccelerationConst_TheScripts6 = 0.0004f; // 0x914e00
// 0x899740 target: ??__EgGameAccelerationConstX10_TheScripts6@@YAXXZ
float gGameAccelerationConstX10_TheScripts6 = gGameAccelerationConst_TheScripts6 * 10.0; // 0xb0cab0
float gGameAccelerationConst_TheScripts7 = 0.0004f; // 0x914e14
// 0x899760 target: ??__EgGameAccelerationConstX10_TheScripts7@@YAXXZ
float gGameAccelerationConstX10_TheScripts7 = gGameAccelerationConst_TheScripts7 * 10.0; // 0xb0cab4
float gGameAccelerationConst_TheScripts8 = 0.0004f; // 0x914e28
// 0x899780 target: ??__EgGameAccelerationConstX10_TheScripts8@@YAXXZ
float gGameAccelerationConstX10_TheScripts8 = gGameAccelerationConst_TheScripts8 * 10.0; // 0xb0cab8
float gGameAccelerationConst_TheScripts9 = 0.0004f; // 0x914e3c
// 0x8997a0 target: ??__EgGameAccelerationConstX10_TheScripts9@@YAXXZ
float gGameAccelerationConstX10_TheScripts9 = gGameAccelerationConst_TheScripts9 * 10.0; // 0xb0cabc
float gGameAccelerationConst_TheScripts10 = 0.0004f; // 0x914e54
// 0x8997c0 target: ??__EgGameAccelerationConstX10_TheScripts10@@YAXXZ
float gGameAccelerationConstX10_TheScripts10 = gGameAccelerationConst_TheScripts10 * 10.0; // 0xb0d044
float gGameAccelerationConst_TheScripts11 = 0.0004f; // 0x914e68
// 0x8997e0 target: ??__EgGameAccelerationConstX10_TheScripts11@@YAXXZ
float gGameAccelerationConstX10_TheScripts11 = gGameAccelerationConst_TheScripts11 * 10.0; // 0xb0d048
float gGameAccelerationConst_TheScripts12 = 0.0004f; // 0x914e7c
// 0x899800 target: ??__EgGameAccelerationConstX10_TheScripts12@@YAXXZ
float gGameAccelerationConstX10_TheScripts12 = gGameAccelerationConst_TheScripts12 * 10.0; // 0xb0d04c
float gGameAccelerationConst_TheScripts13 = 0.0004f; // 0x915074
// 0x899820 target: ??__EgGameAccelerationConstX10_TheScripts13@@YAXXZ
float gGameAccelerationConstX10_TheScripts13 = gGameAccelerationConst_TheScripts13 * 10.0; // 0xb0d050
// 0x899650 target: ??__EIntroTextLines@@YAXXZ
// 0x89d2f0 target: ??__FIntroTextLines@@YAXXZ
tScriptText IntroTextLines[96]; // 0xb08d40
// 0x899680 target: ??__EIntroRectangles@@YAXXZ
// 0x89d310 target: ??__FIntroRectangles@@YAXXZ
tScriptRectangle IntroRectangles[128]; // 0xb0a6c0
// 0x8996b0 target: ??__EgScriptSprites@@YAXXZ
// 0x89d2d0 target: ??__FgScriptSprites@@YAXXZ
CSprite2d gScriptSprites[128]; // 0xb0c4c0
// static initializer: 75 elements of 8 bytes, the inline ctor clears both fields
// 0x899620 target: ??__EMissionCleanUp@@YAXXZ
CMissionCleanup MissionCleanUp; // 0xb081a8
// Small out-of-line accessors recovered from retail; original owning type is unestablished.

// 0x47a1c0
char CRunningScript::ProcessCommands2200To2299(int command) {
    char label[16];
    switch (command) {
        case 0x898: // flags 0xabb9ff / 0xabb9fe / 0xabb9fb = params != 0
            CollectParameters(3);
            gChainUp = gScriptParams[0].iParam != 0;
            gChainDown = gScriptParams[1].iParam != 0;
            gEnableCraneRelease = gScriptParams[2].iParam != 0;
            return 0;
        case 0x899: // commands that do nothing (one shared body in the original, case label 0x47a234)
        case 0x89a:
        case 0x89d:
        case 0x8a1:
        case 0x8aa:
        case 0x8ae:
        case 0x8b0:
        case 0x8cc:
        case 0x8cd:
        case 0x8ce:
        case 0x8cf:
        case 0x8d5:
            return 0;
        case 0x89b: // condition: 0x43d6d0 (ped, 0)
            CollectParameters(1);
            UpdateCompareFlag(PedIsInPositionForConversation(gPedPool->GetAtRef(gScriptParams[0].iParam), 0));
            return 0;
        case 0x89c: // 0x43d030 (ped, param 1 != 0)
            CollectParameters(2);
            if (gScriptParams[1].iParam) // two call sites in the original, one per flag value
                EnableConversation(gPedPool->GetAtRef(gScriptParams[0].iParam), 1);
            else
                EnableConversation(gPedPool->GetAtRef(gScriptParams[0].iParam), 0);
            return 0;
        case 0x89e: { // nearest ped (x, y, z, radius) that scripts may take over -> its handle or -1; marked as mission ped
            CollectParameters(4);
            float px = gScriptParams[0].fParam, py = gScriptParams[1].fParam, pz = gScriptParams[2].fParam;
            float radius = gScriptParams[3].fParam;
            ObjectPool<CPed>* pool = gPedPool;
            int best = 9999; // sic: kept as an int, set to (int)distance
            int found = -1;
            for (int i = pool->size; i != 0;) {
                --i;
                if (pool->IsFreeAt(i))
                    continue;
                CPed* ped = ((CPed*)(&pool->objects[i]));
                if (ped->m_createdBy != 1 || (ped->m_flags & 0x800) || (ped->m_nSecondPedFlags & 8))
                    continue;
                if (Func_469e00(ped))
                    continue;
                if (!(*(char*)&((CPedModelInfo*)gModelInfos[ped->m_modelIndex])->m_nPedFlags & 1))
                    continue;
                if (FindPedGroupOf(ped))
                    continue;
                CEntity* e = (CEntity*)ped;
                CVector* q = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
                CVector d;
                d.x = q->x - px;
                d.y = q->y - py;
                d.z = q->z - pz;
                float dist = (&d)->Magnitude();
                if (!(radius > dist) || !(best > dist))
                    continue;
                found = (i << 8) + pool->GetFlagsByte(i);
                best = (int)dist;
            }
            if (found >= 0) {
                pool->GetAtRef(found)->SetCharCreatedBy(2);
                gPedTypeCounts[0]++;
                if (missionCleanup)
                    MissionCleanUp.Add(found, 2);
            }
            gScriptParams[0].iParam = found;
            StoreParameters(1);
            return 0;
        }
        case 0x89f: // ped (handle) +0x598
            CollectParameters(1);
            gScriptParams[0].iParam = gPedPool->GetAtRef(gScriptParams[0].iParam)->m_pedType;
            StoreParameters(1);
            return 0;
        case 0x8a0: { // ped (handle, -1: none; or a position (x, y, z) in params 3..5) uses an attractor effect near it
            CollectParameters(6);
            int pedH = gScriptParams[0].iParam;
            float radius = gScriptParams[1].fParam;
            int model = gScriptParams[2].iParam;
            float fx3 = gScriptParams[3].fParam, fy3 = gScriptParams[4].fParam, fz3 = gScriptParams[5].fParam;
            char name[8];
            ReadTextLabel(name, 8);
            CPed* ped;
            CVector pos;
            if (pedH == -1) {
                ped = 0;
                pos.x = fx3;
                pos.y = fy3;
                pos.z = fz3;
            } else {
                ped = gPedPool->GetAtRef(pedH);
                CEntity* e = (CEntity*)ped;
                CVector* q = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
                pos.x = q->x;
                pos.y = q->y;
                pos.z = q->z;
            }
            void* ignoreFx = 0;
            if (ped)
                ignoreFx = ped->GetIntelligence()->GetEffectInUse(); // 0x61dcb0
            if (model == 0)
                model = -1;
            else if (model < 0)
                model = gUsedObjects[-model].nModelIndex;
            void* fx = 0;
            CEntity* ent = 0;
            Func_61c5c0(&pos, radius, model, 5, name, 1, ignoreFx, &fx, &ent);
            if (!fx) {
                UpdateCompareFlag(0);
                return 0;
            }
            if (brainType != 0xff) {
                // a brain script: stop this script and make the ped use the effect through an event
                RemoveFromList(&gActiveScripts);
                AddToList(&gIdleScripts);
                Shutdown();
                CEventAttractor ev((C2dEffect*)fx, ent, true);
                (&ev)->field_e = 0xe9;
                ped->GetIntelligence()->GetEventGroup()->Add(&ev, true);
                ped->GetIntelligence()->SetEffectInUse((char*)fx); // 0x61dcc0
                return 1;
            }
            CTaskComplexUseEffect* t = new CTaskComplexUseEffect((C2dEffectAttractor*)fx, ent);
            GivePedScriptedTask(pedH, ((void*)t), command);
            UpdateCompareFlag(1);
            return 0;
        }
        case 0x8a2: { // vehicle (handle): byte +0x3ba = 0x3f unless 0x39 / 0x3a; float +0x9b0 = param 2
            CollectParameters(3);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            float f = gScriptParams[2].fParam;
            if (v->m_autoPilot.m_nCarMission != 0x39 && v->m_autoPilot.m_nCarMission != 0x3a)
                v->m_autoPilot.m_nCarMission = 0x3f;
            ((CPlane*)v)->m_minAltitude = f; // PLANE_ATTACK_PLAYER_USING_DOG_FIGHT; unguarded
            return 0;
        }
        case 0x8a3: // byte 0x9e2633 = param != 0
            CollectParameters(1);
            gCanTriggerGangWarWhenOnAMission = gScriptParams[0].iParam != 0;
            return 0;
        case 0x8a4: // vehicle (handle) 0x6cef60 (float param 1)
            CollectParameters(2);
            ((CAutomobile*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->UpdateMovingCollision(gScriptParams[1].fParam);
            return 0;
        case 0x8a5: { // vehicle (handle) byte +0x42d bit 4 = param 1 != 0
            CollectParameters(2);
            unsigned char* b = &((CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->m_vehicleLowerFlagBytes[1];
            if (gScriptParams[1].iParam)
                *b |= 0x10;
            else
                *b &= 0xef;
            return 0;
        }
        case 0x8a6: { // OpenDoor requires both the door and its model node.
            CollectParameters(3);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            int door = gScriptParams[1].iParam;
            int node = CDamageManager::GetCarNodeIndexFromDoor(door);
            if (!v->IsDoorMissing(door) && ((CAutomobile*)v)->m_aCarNodes[node])
                v->OpenDoor(0, node, door, gScriptParams[2].fParam, 1);
            return 0;
        }
        case 0x8a7: { // IsDoorFullyOpenU32 takes the node index for the requested door.
            CollectParameters(2);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            UpdateCompareFlag(v->IsDoorFullyOpenU32(CDamageManager::GetCarNodeIndexFromDoor(gScriptParams[1].iParam)));
            return 0;
        }
        case 0x8a8: // 0x74ec70 (param != 0)
            CollectParameters(1);
            if (gScriptParams[0].iParam) // two call sites in the original, one per flag value
                Func_74ec70(1);
            else
                Func_74ec70(0);
            return 0;
        case 0x8a9: // streamed script (id) requested (streaming flags 4)
            CollectParameters(1);
            gScriptParams[0].iParam = gStreamedScripts.Find((short)gScriptParams[0].iParam);
            RequestStreamedScript(gScriptParams[0].iParam, 4);
            return 0;
        case 0x8ab: // has streamed script (id) loaded
            CollectParameters(1);
            gScriptParams[0].iParam = gStreamedScripts.Find((short)gScriptParams[0].iParam);
            UpdateCompareFlag(gStreamingInfo[gScriptParams[0].iParam + 26230].loadState == 1);
            return 0;
        case 0x8ac: // byte 0x9e2631 = param != 0
            CollectParameters(1);
            gGangWarsTrainingMission = gScriptParams[0].iParam != 0;
            return 0;
        case 0x8ad: { // ped (handle): the entry exit nearest (x, y) within r is its attractor (+0x2f, +0x78c); a player: also 0x440e00 and a 0x578940 / 0x5788f0 call
            CollectParameters(4);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            float xy[2] = {gScriptParams[1].fParam, gScriptParams[2].fParam};
            CEntryExit* ee = Func_4419a0(FindNearestEntryExit(xy, gScriptParams[3].fParam, -1));
            CEntryExit* link = ee;
            if (ee->m_link) {
                link = ee->m_link;
                link->m_link = ee;
            }
            ped->m_areaCode = link->field_32;
            ped->m_pEnex = (void*)(link->field_32 ? ee : 0);
            if (ped->IsPlayer()) {
                gEntryExitStackPosn = 0;
                Func_440e00(ee);
                unsigned char b = link->m_SkyColor;
                if (b == 0)
                    Func_578940(0);
                else
                    Func_5788f0(b - 1, 0);
            }
            return 0;
        }
        case 0x8af: // ped (handle) +0x544 = (float)param 1
            CollectParameters(2);
            gPedPool->GetAtRef(gScriptParams[0].iParam)->m_fMaxHealth = (float)gScriptParams[1].iParam;
            return 0;
        case 0x8b1: // 0x7402c0 (param != 0)
            CollectParameters(1);
            if (gScriptParams[0].iParam) // two call sites in the original, one per flag value
                Func_7402c0(1);
            else
                Func_7402c0(0);
            return 0;
        case 0x8b2: // 0x7402e0 (param != 0)
            CollectParameters(1);
            if (gScriptParams[0].iParam) // two call sites in the original, one per flag value
                Func_7402e0(1);
            else
                Func_7402e0(0);
            return 0;
        case 0x8b3: { // zone (label): global 0x9147a8 = its zone info index
            char name[8];
            ReadTextLabel(name, 8);
            g_9147a8 = (unsigned short)gNavigationZoneArray[(short)GetNavZoneIndexByName(name, 2)].m_ZoneInfoIndex;
            return 0;
        }
        case 0x8b4:
        case 0x8b5:
        case 0x8b6:
        case 0x8b7:
        case 0x8b8:
        case 0x8b9: // is bit (param 2) of param 1 set
            CollectParameters(2);
            UpdateCompareFlag((gScriptParams[0].iParam & 1 << gScriptParams[1].iParam) != 0);
            return 0;
        case 0x8ba:
        case 0x8bb:
        case 0x8bc: { // set bit (param) of global variable
            int* v = GetPointerToScriptVariable(2);
            CollectParameters(1);
            *v |= 1 << gScriptParams[0].iParam;
            return 0;
        }
        case 0x8bd:
        case 0x8be:
        case 0x8bf: { // set bit (param) of local variable
            int* v = GetPointerToScriptVariable(1);
            CollectParameters(1);
            *v |= 1 << gScriptParams[0].iParam;
            return 0;
        }
        case 0x8c0:
        case 0x8c1:
        case 0x8c2: { // clear bit (param) of global variable
            int* v = GetPointerToScriptVariable(2);
            CollectParameters(1);
            *v &= ~(1 << gScriptParams[0].iParam);
            return 0;
        }
        case 0x8c3:
        case 0x8c4:
        case 0x8c5: { // clear bit (param) of local variable
            int* v = GetPointerToScriptVariable(1);
            CollectParameters(1);
            *v &= ~(1 << gScriptParams[0].iParam);
            return 0;
        }
        case 0x8c6: { // ped (handle) +0x474 bits 27-28 = param 1
            CollectParameters(2);
            unsigned* f = &gPedPool->GetAtRef(gScriptParams[0].iParam)->m_nThirdPedFlags;
            *f ^= (*f ^ gScriptParams[1].iParam << 27) & 0x18000000;
            return 0;
        }
        case 0x8c7: { // set ped (handle) coordinates (x, y, z), keeping its vehicle mode (0, 1)
            CollectParameters(4);
            SetCharCoordinates(gPedPool->GetAtRef(gScriptParams[0].iParam),
                               gScriptParams[1].fParam, gScriptParams[2].fParam, gScriptParams[3].fParam, 0, 1);
            return 0;
        }
        case 0x8c8: // 0x4a1dc0 (two params)
            CollectParameters(2);
            AddShopPriceModifier(gScriptParams[0].iParam, gScriptParams[1].iParam);
            return 0;
        case 0x8c9: // 0x4a0c50 (param)
            CollectParameters(1);
            RemoveShopPriceModifier(gScriptParams[0].iParam);
            return 0;
        case 0x8ca: // 0x585a10
            ResetZonePopulation();
            return 0;
        case 0x8cb: { // Set bit 5 at +0x42a before BlowUpCarCutSceneNoExtras.
            CollectParameters(4);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            v->m_vehicleFlagBytes[2] |= 0x20;
            v->BlowUpCarCutSceneNoExtras(gScriptParams[1].iParam == 0, gScriptParams[2].iParam == 0, 0, gScriptParams[3].iParam != 0);
            return 0;
        }
        case 0x8d0: // condition: skip pressed (0x4dfea0)
            UpdateCompareFlag(IsSkipPressed());
            return 0;
        case 0x8d1: { // 0xc51090 (x, y, z) -> params 0..2 (raw bits), StoreParameters(3)
            gScriptParams[0].fParam = g_c51090_la.x;
            gScriptParams[1].fParam = g_c51090_la.y;
            gScriptParams[2].fParam = g_c51090_la.z;
            StoreParameters(3);
            return 0;
        }
        case 0x8d2: // object (handle) +0x15c = param 1 (float)
            CollectParameters(2);
            (*(int*)&((CObject*)gObjectPool->GetAtRef(gScriptParams[0].iParam))->m_scale) = gScriptParams[1].iParam;
            return 0;
        case 0x8d3: // -> dword 0xc98fdc
            gScriptParams[0].iParam = gPopCycleCurrentZoneType;
            StoreParameters(1);
            return 0;
        case 0x8d4: { // a menu (title label, "DUMMY" none; x, y, width scaled from 640x448; 4 more) -> its id
            char label[8];
            ReadTextLabel(label, 8);
            char title[0x10];
            title[0] = 0;
            if (_stricmp(label, "DUMMY"))
                strcpy(title, label);
            CollectParameters(7);
            float sx = (float)(gScreenW / 640.0);
            float x = gScriptParams[0].fParam * sx;
            float w = sx * gScriptParams[2].fParam;
            float y = (float)(gScreenH / 448.0 * gScriptParams[1].fParam);
            gScriptParams[0].iParam = (unsigned char)CreateMenuPanel(0, title, x, y, w, gScriptParams[3].iParam, gScriptParams[4].iParam,
                                                          gScriptParams[5].iParam, gScriptParams[6].iParam);
            StoreParameters(1);
            return 0;
        }
        case 0x8d6: // 0x59f110 (three bytes)
            CollectParameters(3);
            Func_59f110_8d6((unsigned char)gScriptParams[0].iParam, (unsigned char)gScriptParams[1].iParam, (unsigned char)gScriptParams[2].iParam);
            return 0;
        case 0x8d7: // -> 0x59d7f0 (param)
            CollectParameters(1);
            gScriptParams[0].iParam = CheckForSelected(gScriptParams[0].iParam);
            StoreParameters(1);
            return 0;
        case 0x8d8: // -> 0x59d7c0 (param)
            CollectParameters(1);
            gScriptParams[0].iParam = CheckForAccept(gScriptParams[0].iParam);
            StoreParameters(1);
            return 0;
        case 0x8d9: // 0x59ebd0 (three bytes)
            CollectParameters(3);
            ActivateOneItem((unsigned char)gScriptParams[0].iParam, (unsigned char)gScriptParams[1].iParam, (unsigned char)gScriptParams[2].iParam);
            return 0;
        case 0x8da: // 0x59d750 (param)
            CollectParameters(1);
            SwitchOffMenu((unsigned char)gScriptParams[0].iParam);
            return 0;
        case 0x8db: { // menu (param 0) column (param 1): header label and 11 row labels ("DUMMY" = empty)
            CollectParameters(2);
            int menu = gScriptParams[0].iParam, col = gScriptParams[1].iParam;
            char lab[8];
            char head[0x10];
            head[0] = 0;
            ReadTextLabel(lab, 8);
            if (_stricmp(lab, "DUMMY"))
                strcpy(head, lab);
            char head2[0x10];
            head2[0] = 0;
            ReadTextLabel(lab, 8);
            if (_stricmp(lab, "DUMMY"))
                strcpy(head2, lab);
            char rows[11][10];
            for (int i = 0; i < 11; i++)
                rows[i][0] = 0;
            for (int i = 0; i < 11; i++) {
                ReadTextLabel(lab, 8);
                if (_stricmp(lab, "DUMMY"))
                    strcpy(rows[i], lab);
            }
            InsertMenu(menu, col, head, head2, rows[0], rows[1], rows[2], rows[3], rows[4], rows[5], rows[6], rows[7],
                        rows[8], rows[9], rows[10]);
            return 0;
        }
        case 0x8dc: { // blip (param 0) 0x5a10f0 with the entry exit nearest (x, y) within r
            CollectParameters(4);
            int blip = gScriptParams[0].iParam;
            float xy[2] = {gScriptParams[1].fParam, gScriptParams[2].fParam};
            SetBlipEntryExit(blip,Func_4419a0(FindNearestEntryExit(xy, gScriptParams[3].fParam, 0)));
            return 0;
        }
        case 0x8dd: // byte 0x9146a0 = param != 0
            CollectParameters(1);
            gByte = gScriptParams[0].iParam != 0;
            return 0;
        case 0x8de: // byte 0x9146a1 = param != 0
            CollectParameters(1);
            gPenaltyForArrestApplies = gScriptParams[0].iParam != 0;
            return 0;
        case 0x8df: // position (x, y, z) 0xabadb4 and floats 0xabac08 / 0xabac04
            CollectParameters(5);
            gPos.x = gScriptParams[0].fParam;
            gPos.y = gScriptParams[1].fParam;
            gPos.z = gScriptParams[2].fParam;
            gFloat = gScriptParams[3].fParam;
            gExtraHospitalRestartHeading = gScriptParams[4].fParam;
            return 0;
        case 0x8e0: // position (x, y, z) 0xabadc0 and floats 0xabac00 / 0xababfc
            CollectParameters(5);
            gExtraPoliceStationRestartCoors.x = gScriptParams[0].fParam;
            gExtraPoliceStationRestartCoors.y = gScriptParams[1].fParam;
            gExtraPoliceStationRestartCoors.z = gScriptParams[2].fParam;
            gExtraPoliceStationRestartRadius = gScriptParams[3].fParam;
            gExtraPoliceStationRestartHeading = gScriptParams[4].fParam;
            return 0;
        case 0x8e1: // -> 0xb1258c
            gScriptParams[0].iParam = CTagManager::ms_numTagged;
            StoreParameters(1);
            return 0;
        case 0x8e2: // -> (int)(0x9e263c * 100)
            gScriptParams[0].iParam = (int)(CGangWars::TerritoryUnderControlPercentage * 100.0);
            StoreParameters(1);
            return 0;
        case 0x8e3: // 0x48db10 (command)
        case 0x8e4: // same code (table label 0x47b2a3)
            ObjectInAngledAreaCheckCommand(command);
            return 0;
        case 0x8e5: { // nearest ped (x, y, z, radius) outside a group, not flagged +0x474 bit 23 -> its handle or -1; marked as mission ped
            CollectParameters(4);
            float px = gScriptParams[0].fParam, py = gScriptParams[1].fParam, pz = gScriptParams[2].fParam;
            float radius = gScriptParams[3].fParam;
            ObjectPool<CPed>* pool = gPedPool;
            int best = 9999; // sic: kept as an int, set to (int)distance
            int found = -1;
            for (int i = pool->size; i != 0;) {
                --i;
                if (pool->IsFreeAt(i))
                    continue;
                CPed* ped = ((CPed*)(&pool->objects[i]));
                if (ped->m_createdBy != 1 || (ped->m_flags & 0x800) || (ped->m_nSecondPedFlags & 8))
                    continue;
                if (Func_469e00(ped))
                    continue;
                if (FindPedGroupOf(ped))
                    continue;
                if (ped->m_nThirdPedFlags & 0x800000)
                    continue;
                CEntity* e = (CEntity*)ped;
                CVector* q = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
                CVector d;
                d.x = q->x - px;
                d.y = q->y - py;
                d.z = q->z - pz;
                float dist = (&d)->Magnitude();
                if (!(radius > dist) || !(best > dist))
                    continue;
                found = (i << 8) + pool->GetFlagsByte(i);
                best = (int)dist;
            }
            if (found >= 0) {
                pool->GetAtRef(found)->SetCharCreatedBy(2);
                gPedTypeCounts[0]++;
                if (missionCleanup)
                    MissionCleanUp.Add(found, 2);
            }
            gScriptParams[0].iParam = found;
            StoreParameters(1);
            return 0;
        }
        case 0x8e6: { // vehicle (handle): param 1 ? 0x6ff9d0 : 0x6ffa10
            CollectParameters(2);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam)
                ((CPlane*)v)->SetGearUp();
            else
                ((CPlane*)v)->SetGearDown();
            return 0;
        }
        case 0x8e7: // byte 0x9e2212 = param != 0
            CollectParameters(1);
            gEntryExitsDisabled = gScriptParams[0].iParam != 0;
            return 0;
        case 0x8e8: { // model (or used object) anim file (name)
            CollectParameters(1);
            int model = gScriptParams[0].iParam;
            char name[8];
            ReadTextLabel(name, 8);
            if (model < 0)
                model = gUsedObjects[-model].nModelIndex;
            SetModelAnimFile(model, name);
            AddModelAnim(model, name);
            return 0;
        }
        case 0x8e9: { // object (handle): +0x140 bit 13 = param 1 != 0
            CollectParameters(2);
            unsigned* f = &((CObject*)gObjectPool->GetAtRef(gScriptParams[0].iParam))->m_objectFlags;
            if (gScriptParams[1].iParam)
                *f |= 0x2000;
            else
                *f &= ~0x2000u;
            return 0;
        }
        case 0x8ea: // byte 0xc9d00a = param == 0
            CollectParameters(1);
            gDontCreateRandomGangMembers = gScriptParams[0].iParam == 0;
            return 0;
        case 0x8eb: { // sparks at (x, y, z), direction (params 3..5, normalised, its length is the force), count param 6
            CollectParameters(7);
            CVector pos = CVector(gScriptParams[0].fParam, gScriptParams[1].fParam, gScriptParams[2].fParam);
            CVector dir = CVector(gScriptParams[3].fParam, gScriptParams[4].fParam, gScriptParams[5].fParam);
            CVector across = CVector(0.0f, 0.0f, 0.0f);
            float force = dir.NormaliseAndMag();
            gFx.AddSparks(&pos, &dir, force, gScriptParams[6].iParam, across, 1, 0.4f, 1.0f);
            return 0;
        }
        case 0x8ec: // vehicle (handle) model info +0x4d
            CollectParameters(1);
            gScriptParams[0].iParam = ((CVehicleModelInfo*)gModelInfos[((CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->m_modelIndex])->m_nVehicleClass;
            StoreParameters(1);
            return 0;
        case 0x8ed: { // ped (handle), if any: 0x43cef0
            CollectParameters(1);
            CPed* p = gPedPool->GetAtRef(gScriptParams[0].iParam);
            if (p)
                ClearConversationsForPed(p);
            return 0;
        }
        case 0x8ee:
        case 0x8ef: { // menu (param 0) item (column 1, row 2) = label with one / two numbers (0x59ee00)
            CollectParameters(3);
            int menu = gScriptParams[0].iParam, col = gScriptParams[1].iParam, row = gScriptParams[2].iParam;
            char lab[8];
            ReadTextLabel(lab, 8);
            char t[0x40];
            strcpy(t, lab);
            if (command == 0x8ee) {
                CollectParameters(1);
                Func_59ee00(menu, col, row, t, gScriptParams[0].iParam, -1);
            } else {
                CollectParameters(2);
                Func_59ee00(menu, col, row, t, gScriptParams[0].iParam, gScriptParams[1].iParam);
            }
            return 0;
        }
        case 0x8f0: { // 0x4dff40 (two labels)
            char a[8], b[8];
            ReadTextLabel(a, 8);
            ReadTextLabel(b, 8);
            AddCutsceneAnimNamePair(a, b);
            return 0;
        }
        case 0x8f1: { // name of the smallest zone at (x, y, z) into a text label variable
            CollectParameters(3);
            float pos[3] = {gScriptParams[0].fParam, gScriptParams[1].fParam, gScriptParams[2].fParam};
            CZone* z = FindSmallestZone(pos, 1);
            strncpy((char*)GetPointerToScriptVariable(2), z->name, 8);
            return 0;
        }
        case 0x8f2: { // vehicle (handle) byte +0x42d bit 6 = param 1 != 0
            CollectParameters(2);
            unsigned char* b = &((CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->m_vehicleLowerFlagBytes[1];
            if (gScriptParams[1].iParam)
                *b |= 0x40;
            else
                *b &= 0xbf;
            return 0;
        }
        case 0x8f3: { // vehicle (handle) byte +0x428 bit 7 = param 1 != 0
            CollectParameters(2);
            unsigned char* b = &((CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->m_vehicleFlagBytes[0];
            if (gScriptParams[1].iParam)
                *b |= 0x80;
            else
                *b &= 0x7f;
            return 0;
        }
        case 0x8f4: { // player's record +0x43 = param; then followers of the player's group beyond (count - record +0x43) removed
            CollectParameters(1);
            ((CPed*)FindPlayerPed(-1))->m_playerData->m_nScriptLimitToGangSize = (char)gScriptParams[0].iParam;
            int idx = ((CPed*)FindPlayerPed(-1))->m_playerData->m_nPlayerGroup;
            CPlayerPedData* rec = ((CPed*)FindPlayerPed(-1))->m_playerData;
            CPedGroupMembership* g = &gPedGroups[idx].membership;
            int n = g->CountFollowers() - rec->m_nScriptLimitToGangSize;
            if (n > 0)
                g->RemoveFollowers_616ce0(n);
            return 0;
        }
        case 0x8f5: // 0x6270d0 on the current player ped
            FindPlayerPed(-1)->MakePlayerGroupDisappear();
            return 0;
        case 0x8f6: // 0x627140 on the current player ped
            ((CPed*)FindPlayerPed(-1))->MakePlayerGroupReappear();
            return 0;
        case 0x8f7: { // player (param 0) clothes item (param 1) -> texture key, model key
            CollectParameters(2);
            int k = gScriptParams[1].iParam;
            int i = Func_5bbd20(k);
            CClothes* cl = gPlayerInfos[gScriptParams[0].iParam].m_PlayerData.m_pPedClothesDesc;
            gScriptParams[0].iParam = cl->field_0[k + 10]; // the texture keys follow the 10 model keys
            gScriptParams[1].iParam = cl->field_0[i];
            StoreParameters(2);
            return 0;
        }
        case 0x8f8: // byte 0x940296 = param != 0
            CollectParameters(1);
            gShowUpdateStats = gScriptParams[0].iParam != 0;
            return 0;
        case 0x8f9: { // text label (16) variable == text label
            char* v = (char*)GetPointerToScriptVariable(2);
            ReadTextLabel(label, 0x10);
            UpdateCompareFlag(strncmp(v, label, 0x10) == 0);
            return 0;
        }
        case 0x8fa: { // text label (16) variable == text label
            char* v = (char*)GetPointerToScriptVariable(1);
            ReadTextLabel(label, 0x10);
            UpdateCompareFlag(strncmp(v, label, 0x10) == 0);
            return 0;
        }
        case 0x8fb: // 0x5a1030 (param 0, param 1 as a byte)
            CollectParameters(2);
            SetCoordBlipAppearance(gScriptParams[0].iParam, (char)gScriptParams[1].iParam);
            return 0;
        default:
            return -1; // every other command: the original's out-of-range tail
    }
}

// 0x47bbc0
char CRunningScript::ProcessCommands2300To2399(int command) {
    char sharedFlag;
    switch (command) {
        case 0x92e: { // water level at (param 0, param 1): with waves if param 2 else without; 0x8a2478 if none -> level
            CollectParameters(3);
            float x = gScriptParams[0].fParam;
            float y = gScriptParams[1].fParam;
            float level;
            bool found;
            if (gScriptParams[2].iParam)
                found = GetWaterLevel(x, y, 0.0f, &level, true, 0);
            else
                found = GetWaterLevelNoWaves(x, y, 0.0f, &level, 0, 0);
            if (!found)
                level = -1000.0f;
            gScriptParams[0].fParam = level;
            StoreParameters(1);
            return 0;
        }
        case 0x931: // byte 0xbfd135 = param != 0
            CollectParameters(1);
            gCamera.m_bBlockZoom = gScriptParams[0].iParam != 0;
            return 0;
        case 0x933: // camera 0x47a150
            UpdateCompareFlag(gCamera.VectorMoveRunning());
            return 0;
        case 0x934: // camera 0x47a110
            UpdateCompareFlag(gCamera.VectorTrackRunning());
            return 0;
        case 0x937: { // script rectangle record added (x, y, width, height scaled from 640x448; label ("DUMMY" none); param 0 again)
            CollectParameters(4);
            float x = gScriptParams[0].fParam;
            float y = gScriptParams[1].fParam;
            float w = gScriptParams[2].fParam;
            float h = gScriptParams[3].fParam;
            char label[8];
            ReadTextLabel(label, 8);
            char title[0x10];
            title[0] = 0;
            if (_stricmp(label, "DUMMY"))
                strcpy(title, label);
            CollectParameters(1);
            tScriptRectangle* r = &IntroRectangles[gScriptRectIndex];
            r->m_nType = 2;
            r->m_nTextureId = -1;
            r->cornerA[0] = (float)(x * (gScreenW / 640.0));
            r->cornerA[1] = (float)(y * (gScreenH / 448.0));
            r->cornerB[0] = (float)(w * (gScreenW / 640.0));
            r->cornerB[1] = (float)(h * (gScreenH / 448.0));
            r->m_nAngle = 0.0f;
            CRGBA col(0, 0, 0, 0xbe);
            r = &IntroRectangles[gScriptRectIndex];
            r->m_nTransparentColor[0] = col.r;
            r->m_nTransparentColor[1] = col.g;
            r->m_nTransparentColor[2] = col.b;
            r->m_nTransparentColor[3] = col.a;
            strcpy(r->gxt1, title);
            r->gxt2[0] = 0;
            gScriptRectIndex++;
            r->m_Alignment = 1;
            r->m_nTextboxStyle = gScriptParams[0].iParam;
            return 0;
        }
        case 0x939: { // vehicle (handle) 0x55e370 attach object (handle) at offset (3 floats), rotation (3 floats, degrees)
            CollectParameters(8);
            CPhysical* veh = (CPhysical*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            CPhysical* obj = (CPhysical*)gObjectPool->GetAtRef(gScriptParams[1].iParam);
            float* p = &gScriptParams[0].fParam;
            veh->AttachToEntity(obj, p[2], p[3], p[4], (float)(p[5] * PI / 180.0),
                                (float)(p[6] * PI / 180.0), (float)(p[7] * PI / 180.0));
            return 0;
        }
        case 0x93b: { // ped (handle) flags +0x478 bit 0 = param 1 != 0
            CollectParameters(2);
            unsigned* f = &gPedPool->GetAtRef(gScriptParams[0].iParam)->m_nFourthPedFlags;
            *f = (*f & ~1u) | (gScriptParams[1].iParam != 0);
            return 0;
        }
        case 0x93e: // two parameters, nothing done
            CollectParameters(2);
            return 0;
        case 0x940: { // group (handle) used flag = param 1 != 0
            CollectParameters(2);
            unsigned i = GetActualScriptThingIndex(gScriptParams[0].iParam, 8);
            if (i > 7)
                return 0;
            gPedGroups[i].m_bMembersEnterLeadersVehicle = gScriptParams[1].iParam != 0;
            return 0;
        }
        case 0x941: { // record (handle, type 2) byte +1 = param 1 != 0
            CollectParameters(2);
            int i = GetActualScriptThingIndex(gScriptParams[0].iParam, 2);
            if (i < 0)
                return 0;
            ScriptSearchLightArray[i].m_bClipIfColliding = gScriptParams[1].iParam != 0;
            return 0;
        }
        case 0x944: // camera 0x5185a0 (ped (handle))
            CollectParameters(1);
            gCamera.SetCameraDirectlyInFrontForFollowPed_ForAPed_CamOnAString(gPedPool->GetAtRef(gScriptParams[0].iParam));
            return 0;
        case 0x946: { // ped (handle) flags +0x478 bit 2 = param 1 != 0
            CollectParameters(2);
            unsigned* f = &gPedPool->GetAtRef(gScriptParams[0].iParam)->m_nFourthPedFlags;
            *f = (*f & ~4u) | (gScriptParams[1].iParam != 0) << 2;
            return 0;
        }
        case 0x948: { // 0x769940 at (x, y, z), type param 3, time 0, 1, float param 4, 0 (no victim, no creator)
            CollectParameters(5);
            CVector pos;
            pos.x = gScriptParams[0].fParam;
            pos.y = gScriptParams[1].fParam;
            pos.z = gScriptParams[2].fParam;
            AddExplosion(0, 0, gScriptParams[3].iParam, pos, 0, 1, gScriptParams[4].fParam, 0);
            return 0;
        }
        case 0x94c: { // ped (handle) -> 4 floats (position and heading in radians from its +0x78c, else zeros)
            CollectParameters(1);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            float v[4] = {0.0f, 0.0f, 0.0f, 0.0f};
            CEntryExit* o = (CEntryExit*)ped->m_pEnex;
            if (o) {
                if (o->m_link) {
                    v[0] = o->m_ExitPos[0];
                    v[1] = o->m_ExitPos[1];
                    v[2] = o->m_ExitPos[2];
                    v[3] = (float)(o->m_ExitAngle * PI / 180.0);
                } else
                    o->Func_440a50((CVector*)v);
                gScriptParams[0].fParam = v[0];
                gScriptParams[1].fParam = v[1];
                gScriptParams[2].fParam = v[2];
                gScriptParams[3].fParam = v[3];
            }
            StoreParameters(4);
            return 0;
        }
        case 0x950: { // 0x445170 at (x, y, z), heading param 3 (flag 0, no vehicle)
            CollectParameters(4);
            CVector pos;
            pos.x = gScriptParams[0].fParam;
            pos.y = gScriptParams[1].fParam;
            pos.z = gScriptParams[2].fParam;
            SetUpSkip(pos, gScriptParams[3].fParam, 0, 0, 0);
            return 0;
        }
        case 0x951: // 0x4441f0 (0)
            ResetGameLogicState(0);
            return 0;
        case 0x957: { // vehicle (handle) byte +0x42e bit 2 = param 1 != 0
            CollectParameters(2);
            unsigned char* b = &((CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->m_vehicleLowerFlagBytes[2];
            *b = (*b & ~4) | (gScriptParams[1].iParam != 0) << 2;
            return 0;
        }
        case 0x95c: { // smoke particle (position, velocity; r, g, b, a, size, life) added to 0xb12600
            CollectParameters(12);
            float* p = &gScriptParams[0].fParam;
            CVector pos, vel;
            pos.x = p[0];
            pos.y = p[1];
            pos.z = p[2];
            vel.x = p[3];
            vel.y = p[4];
            vel.z = p[5];
            CFxPrtMult mult(p[6], p[7], p[8], p[9], p[10], 1.0f, p[11]);
            gFx.prt_smoke_huge->AddParticle(&pos, &vel, 0.0f, &mult, -1.0f, 1.2f, 0.6f, false);
            return 0;
        }
        case 0x95e: { // vehicle (handle): door (param 1) ratio (int param 3) when not negative, status param 2
            CollectParameters(4);
            CAutomobile* veh = (CAutomobile*)gVehiclePool->GetAtRef(gScriptParams[0].iParam); // sic: unguarded, the doors are CAutomobile's
            int idx = gScriptParams[1].iParam;
            int status = gScriptParams[2].iParam;
            float ratio = (float)gScriptParams[3].iParam;
            if (idx < 6) {
                if (!(ratio < 0.0f))
                    veh->m_doors[idx].Open(ratio);
                veh->m_damageManager.SetDoorStatus(idx, status);
                veh->SetDoorDamage(idx, 0);
                return 0;
            }
            if (!(ratio < 0.0f))
                veh->m_swingingChassis.Open(ratio);
            veh->m_swingingChassis.m_doorState = (char)status;
            return 0;
        }
        case 0x95f: { // vehicle (handle), door (param 1) -> float (+0x5c4 + 0x18 * door, door >= 6: +0x718)
            CollectParameters(2);
            CAutomobile* veh = (CAutomobile*)gVehiclePool->GetAtRef(gScriptParams[0].iParam); // sic: unguarded, the doors are CAutomobile's
            int idx = gScriptParams[1].iParam;
            if (idx < 6) {
                gScriptParams[0].fParam = veh->m_doors[idx].m_angle;
                StoreParameters(1);
                return 0;
            }
            gScriptParams[0].fParam = veh->m_swingingChassis.m_angle;
            StoreParameters(1);
            return 0;
        }
        case 0x8ff: { // object (handle) +0x148 == param 1 (0x38 / 0x39: 0x4402a0 of both)
            CollectParameters(2);
            CObject* o = (CObject*)gObjectPool->GetAtRef(gScriptParams[0].iParam);
            char r = 0;
            if (o) {
                int v = gScriptParams[1].iParam;
                if (v == 0x38 || v == 0x39) {
                    if (CDarkel::CheckDamagedWeaponType(o->m_lastDamageType, v))
                        r = 1;
                } else if (o->m_lastDamageType == v)
                    r = 1;
            }
            UpdateCompareFlag(r);
            return 0;
        }
        case 0x900: { // object (handle) byte +0x148 = -1
            CollectParameters(1);
            CObject* o = (CObject*)gObjectPool->GetAtRef(gScriptParams[0].iParam);
            if (o)
                o->m_lastDamageType = (char)0xff;
            return 0;
        }
        case 0x905: { // object (handle): param 1 ? 0x5b6470 : stop it (flags +0x40 bits 2, 3 cleared, speed +0x50 zero, SetIsStatic(1))
            CollectParameters(2);
            CObject* o = (CObject*)gObjectPool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam) {
                o->LockDoor();
                return 0;
            }
            o->m_physicalFlags &= 0xfffffff3;
            o->m_vecTurnSpeed.x = 0.0f;
            o->m_vecTurnSpeed.y = 0.0f;
            o->m_vecTurnSpeed.z = 0.0f;
            o->SetIsStatic(1);
            return 0;
        }
        case 0x906: // object (handle) float +0x8c = param 1
            CollectParameters(2);
            ((CObject*)gObjectPool->GetAtRef(gScriptParams[0].iParam))->m_mass = gScriptParams[1].fParam;
            return 0;
        case 0x907: // object (handle) -> float +0x8c
            CollectParameters(1);
            gScriptParams[0].fParam = ((CObject*)gObjectPool->GetAtRef(gScriptParams[0].iParam))->m_mass;
            StoreParameters(1);
            return 0;
        case 0x908: // object (handle) float +0x90 = param 1
            CollectParameters(2);
            ((CObject*)gObjectPool->GetAtRef(gScriptParams[0].iParam))->m_turnMass = gScriptParams[1].fParam;
            return 0;
        case 0x909: // object (handle) -> float +0x90 (m_turnMass)
            CollectParameters(1);
            gScriptParams[0].fParam = ((CObject*)gObjectPool->GetAtRef(gScriptParams[0].iParam))->m_turnMass;
            StoreParameters(1);
            return 0;
        case 0x910: // streamed script (id) -> index; flag cleared by 0x40d3c0 (not 0x4758c0 as 0x90f), no store
            CollectParameters(1);
            gScriptParams[0].iParam = gStreamedScripts.Find((short)gScriptParams[0].iParam);
            RemoveScript(gScriptParams[0].iParam);
            return 0;
        case 0x90c: { // gang war zone: navigation zone (name) added (0x446f20)
            char name[8];
            ReadTextLabel(name, 8);
            AddGangWarZone((short)GetNavZoneIndexByName(name, 2));
            return 0;
        }
        case 0x90d: // gang war zones cleared
            ClearSpecificZonesToTriggerGangWar();
            return 0;
        case 0x912: // subtitle position: flag 0xabbe37 = param 0 != 0, word 0xabc4d4 = param 1, word 0xabc4d0 = param 2
            CollectParameters(3);
            gMessageCentre = (short)gScriptParams[1].iParam;
            gUseMessageFormatting = gScriptParams[0].iParam != 0;
            gMessageWidth = (short)gScriptParams[2].iParam;
            return 0;
        case 0x915: // 0x75cdc0
            SetWeatherToAppropriateTypeNow();
            return 0;
        case 0x916: { // object (handle) flags +0x140 bit 18 = param 1 != 0
            CollectParameters(2);
            unsigned* f = &((CObject*)gObjectPool->GetAtRef(gScriptParams[0].iParam))->m_objectFlags;
            if (gScriptParams[1].iParam)
                *f |= 0x40000;
            else
                *f &= 0xfffbffff;
            return 0;
        }
        case 0x917: { // 0x514630 (name, param != 0)
            char name[8];
            ReadTextLabel(name, 8);
            CollectParameters(1);
            CAudioZones::SwitchAudioZone(name, gScriptParams[0].iParam != 0);
            return 0;
        }
        case 0x918: // vehicle (handle) 0x41cc90 (param 1 != 0)
            CollectParameters(2);
            ((CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->SetEngineOn(gScriptParams[1].iParam != 0);
            return 0;
        case 0x919: { // vehicle (handle) byte +0x428 bit 6 = param 1 != 0
            CollectParameters(2);
            unsigned char* b = &((CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->m_vehicleFlagBytes[0];
            *b = (*b & ~0x40) | (gScriptParams[1].iParam != 0) << 6;
            return 0;
        }
        case 0x91c: { // nearest attractor effect (x, y, z, radius, model or used object, name) -> its ped's handle or -1
            CollectParameters(5);
            CVector pos;
            pos.x = gScriptParams[0].fParam;
            pos.y = gScriptParams[1].fParam;
            pos.z = gScriptParams[2].fParam;
            float radius = gScriptParams[3].fParam;
            int model = gScriptParams[4].iParam;
            char name[8];
            ReadTextLabel(name, 8);
            if (model == 0)
                model = -1;
            else if (model < 0)
                model = gUsedObjects[-model].nModelIndex;
            void* fx = 0;
            CEntity* ent = 0;
            Func_61c5c0(&pos, radius, model, 5, name, 0, 0, &fx, &ent);
            gScriptParams[0].iParam = -1;
            if (fx) {
                CPed* p = GetPedAttractorManager()->GetPedUsingEffect((C2dEffectAttractor*)fx, ent);
                if (p) {
                    gScriptParams[0].iParam = gPedPool->GetRef(p);
                }
            }
            StoreParameters(1);
            return 0;
        }
        case 0x91d: { // box (two corners, sorted per axis) passed to 0x456a60 of 0x9e6a90 (0, 1, 1)
            CollectParameters(6);
            float* p = &gScriptParams[0].fParam;
            float lo[3], hi[3];
            for (int i = 0; i < 3; i++) {
                lo[i] = p[i];
                hi[i] = p[i + 3];
                if (hi[i] < lo[i]) {
                    float t = lo[i];
                    lo[i] = hi[i];
                    hi[i] = t;
                }
            }
            gPaths.SwitchRoadsInArea(lo[0], hi[0], lo[1], hi[1], lo[2], hi[2], 0, 1, 1);
            return 0;
        }
        case 0x91f: // vehicle (handle) -> float +0x9cc
            CollectParameters(1);
            gScriptParams[0].fParam = ((CPlane*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->m_LandingGearAngle; // GET_PLANE_UNDERCARRIAGE_POSITION; unguarded
            StoreParameters(1);
            return 0;
        case 0x922: // camera 0x519ab0 (float, float, (float)int, param 3 != 0)
            CollectParameters(4);
            gCamera.LerpFOV(gScriptParams[0].fParam, gScriptParams[1].fParam, (float)gScriptParams[2].iParam,
                                    gScriptParams[3].iParam != 0);
            return 0;
        case 0x923: // 0x701af0 (param != 0)
            CollectParameters(1);
            SwitchAmbientPlanes(gScriptParams[0].iParam != 0);
            return 0;
        case 0x924: // 0x740310 (param 0 != 0, param 1)
            CollectParameters(2);
            ScriptDarknessFilterSwitch(gScriptParams[0].iParam != 0, gScriptParams[1].iParam);
            return 0;
        case 0x8fc: // commands that do nothing (the table's shared label)
            return 0;
        case 0x8fd: // one parameter: flag 0x740300 = param != 0
            CollectParameters(1);
            Func_740300(gScriptParams[0].iParam != 0);
            return 0;
        case 0x92b: { // group (param 0) follower (param 1) -> ped handle or -1
            CollectParameters(2);
            int g = GetActualScriptThingIndex(gScriptParams[0].iParam, 8);
            CPed* p = gPedGroups[g].membership.GetMember(gScriptParams[1].iParam);
            int h = -1;
            if (p) {
                h = gPedPool->GetRef(p);
            }
            gScriptParams[0].iParam = h;
            StoreParameters(1);
            return 0;
        }
        case 0x945: // player (param) byte +0x150
            CollectParameters(1);
            gScriptParams[0].iParam = gPlayerInfos[gScriptParams[0].iParam].m_nMaxArmour;
            StoreParameters(1);
            return 0;
        case 0x95d: // condition: ped (handle) +0x478 bit 3
            CollectParameters(1);
            UpdateCompareFlag(gPedPool->GetAtRef(gScriptParams[0].iParam)->m_nFourthPedFlags >> 3 & 1);
            return 0;
        case 0x95b: // condition: object (handle) 0x468240 false
            CollectParameters(1);
            UpdateCompareFlag(!((CEntity*)gObjectPool->GetAtRef(gScriptParams[0].iParam))->IsStaticOrWaitingForCollision());
            return 0;
        case 0x901: // pad (param 0) +0x11e = param 1 ? 0 : 1
            CollectParameters(2);
            if (gScriptParams[1].iParam)
                CPad::GetPad(gScriptParams[0].iParam)->bDisablePlayerJump = 0;
            else
                CPad::GetPad(gScriptParams[0].iParam)->bDisablePlayerJump = 1;
            return 0;
        case 0x947: // ped (handle) says phrase (param 1) -> the result
            CollectParameters(2);
            gScriptParams[0].iParam = (short)gPedPool->GetAtRef(gScriptParams[0].iParam)
                                   ->Say((short)gScriptParams[1].iParam, 0, 1.0f, 0, 0, 0);
            StoreParameters(1);
            return 0;
        case 0x93d: // flag 0xbfd138 = param != 0
            CollectParameters(1);
            gCamera.m_bCinemaCamera = gScriptParams[0].iParam != 0;
            return 0;
        case 0x942: // condition: 0x4a1570 (param)
            CollectParameters(1);
            UpdateCompareFlag((unsigned char)HasShopItemBeenBought(gScriptParams[0].iParam));
            return 0;
        case 0x91a: // a variable parameter, unused
            GetPointerToScriptVariable(2);
            return 0;
        case 0x94a: // 0x459ae0 (param 0, param 1 as a word)
            CollectParameters(2);
            CPickups::UpdateMoneyPerDay(gScriptParams[0].iParam, (unsigned short)gScriptParams[1].iParam);
            return 0;
        case 0x90e: // 0x59f150 (two bytes)
            CollectParameters(2);
            SetActiveMenuItem((unsigned char)gScriptParams[0].iParam, (unsigned char)gScriptParams[1].iParam);
            return 0;
        case 0x904: { // hud colour (param) -> r, g, b, a
            CollectParameters(1);
            unsigned c;
            gHudColours.GetRGBA((CRGBA*)(&c), (unsigned char)gScriptParams[0].iParam);
            gScriptParams[0].iParam = c & 0xff;
            gScriptParams[1].iParam = c >> 8 & 0xff;
            gScriptParams[2].iParam = c >> 16 & 0xff;
            gScriptParams[3].iParam = c >> 24;
            StoreParameters(4);
            return 0;
        }
        case 0x94d: // ped (handle) 0x60bc70; the original shares 0x8fe's UpdateCompareFlag tail (jmp 0x47bc1f)
            CollectParameters(1);
            sharedFlag = gPedPool->GetAtRef(gScriptParams[0].iParam)->IsSpeaking();
            goto setSharedFlag;
        case 0x8fe: // 0x594c10
            sharedFlag = IsHelpMessageActive();
        setSharedFlag:
            UpdateCompareFlag(sharedFlag);
            return 0;
        case 0x90f: // streamed script (id) flag cleared (0x4758c0)
            CollectParameters(1);
            gScriptParams[0].iParam = gStreamedScripts.Find((short)gScriptParams[0].iParam);
            ClearStreamedScriptFlag(gScriptParams[0].iParam);
            return 0;
        case 0x913: { // start streamed script (id) with parameters
            CollectParameters(1);
            gScriptParams[0].iParam = gStreamedScripts.Find((short)gScriptParams[0].iParam);
            ReadParametersForNewScript(gStreamedScripts.StartNewStreamedScript(gScriptParams[0].iParam));
            return 0;
        }
        case 0x914: // (1 ignored)
            CollectParameters(1);
            return 0;
        case 0x91e: { // box (two corners, sorted per axis) passed to 0x456ce0 of 0x9e6a90
            CollectParameters(6);
            float* p = &gScriptParams[0].fParam;
            float lo[3], hi[3];
            for (int i = 0; i < 3; i++) {
                lo[i] = p[i];
                hi[i] = p[i + 3];
                if (hi[i] < lo[i]) {
                    float t = lo[i];
                    lo[i] = hi[i];
                    hi[i] = t;
                }
            }
            gPaths.Func_456ce0(lo[0], hi[0], lo[1], hi[1], lo[2], hi[2], 0, 1);
            return 0;
        }
        case 0x920:
        case 0x936: { // camera (0x5199e0 / 0x519960): to (x2, y2, z2) from (x1, y1, z1) in ms, smooth
            CollectParameters(8);
            CVector a, b;
            b.x = gScriptParams[0].fParam;
            b.y = gScriptParams[1].fParam;
            b.z = gScriptParams[2].fParam;
            a.x = gScriptParams[3].fParam;
            a.y = gScriptParams[4].fParam;
            a.z = gScriptParams[5].fParam;
            if (command == 0x920)
                gCamera.VectorTrackLinear(&a, &b, (float)gScriptParams[6].iParam, gScriptParams[7].iParam != 0);
            else
                gCamera.VectorMoveLinear(&a, &b, (float)gScriptParams[6].iParam, gScriptParams[7].iParam != 0);
            return 0;
        }
        case 0x925: // camera 0x519b00
            gCamera.InitialiseScriptableComponents();
            return 0;
        case 0x926: // streamed script (id) -> its users count (+4 of the entry)
            CollectParameters(1);
            gScriptParams[0].iParam = gStreamedScripts.entries[gStreamedScripts.Find((short)gScriptParams[0].iParam)].m_NumberOfUsers;
            StoreParameters(1);
            return 0;
        case 0x928: // streamed script (id) brain for ped model (param 2), priority (param 3)
            CollectParameters(3);
            gScriptParams[0].iParam = gStreamedScripts.Find((short)gScriptParams[0].iParam);
            gBrains.AddNewScriptBrain((short)gScriptParams[0].iParam, (short)gScriptParams[1].iParam, (short)gScriptParams[2].iParam, 0, -1, -1.0f);
            return 0;
        case 0x929: { // streamed script (id) brain for object model (or used object), priority, radius, type
            CollectParameters(5);
            gScriptParams[0].iParam = gStreamedScripts.Find((short)gScriptParams[0].iParam);
            int model = gScriptParams[1].iParam;
            if (model < 0)
                model = gUsedObjects[-model].nModelIndex;
            gBrains.AddNewScriptBrain((short)gScriptParams[0].iParam, (short)model, (short)gScriptParams[2].iParam, 1, (char)gScriptParams[4].iParam,
                                          gScriptParams[3].fParam);
            return 0;
        }
        case 0x92f: // byte 0xbfd137 = param != 0
            CollectParameters(1);
            gCamera.m_bCameraPersistTrack = gScriptParams[0].iParam != 0;
            return 0;
        case 0x930: // byte 0xbfd136 = param != 0
            CollectParameters(1);
            gCamera.m_bCameraPersistPosition = gScriptParams[0].iParam != 0;
            return 0;
        case 0x93a: { // garage (name) flag bit 7 at +0x4e
            char name[8];
            ReadTextLabel(name, 8);
            CollectParameters(1);
            int g = FindGarageIndex(name);
            if (g < 0)
                return 0;
            CGarage* f = &gGarages[g];
            f->m_nFlags = (char)(gScriptParams[0].iParam != 0) << 7 | f->m_nFlags & 0x7f;
            return 0;
        }
        case 0x949: // audio 0x5134b0 (slot - 1, ped)
            CollectParameters(2);
            AudioEngine.AttachMissionAudioToPed((unsigned char)(gScriptParams[0].iParam - 1), gPedPool->GetAtRef(gScriptParams[1].iParam));
            return 0;
        case 0x94b: { // ped (handle) name (+0x78c) -> text label variable ("" when none)
            CollectParameters(1);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            char* v = (char*)GetPointerToScriptVariable(2);
            if (((char*)ped->m_pEnex))
                strcpy(v, ((char*)ped->m_pEnex));
            else
                *v = 0;
            return 0;
        }
        case 0x94e: // ped (handle) 0x60bc80 (param 2)
            CollectParameters(2);
            gPedPool->GetAtRef(gScriptParams[0].iParam)->DisableSpeech((unsigned short)gScriptParams[1].iParam);
            return 0;
        case 0x94f: // ped (handle) 0x60bc90
            CollectParameters(1);
            gPedPool->GetAtRef(gScriptParams[0].iParam)->EnableSpeech();
            return 0;
        case 0x952: // audio 0x514250 (track)
            CollectParameters(1);
            AudioEngine.PreloadBeatTrack((unsigned short)gScriptParams[0].iParam);
            return 0;
        case 0x953: // -> audio 0x513310
            gScriptParams[0].iParam = AudioEngine.GetBeatTrackStatus();
            StoreParameters(1);
            return 0;
        case 0x954: // audio 0x513320 (0)
            AudioEngine.PlayPreloadedBeatTrack(0);
            return 0;
        case 0x955: // audio 0x513340
            AudioEngine.StopBeatTrack();
            return 0;
        case 0x956: // -> 0x5701b0 (low dword)
            gScriptParams[0].iParam = Func_5701b0();
            StoreParameters(1);
            return 0;
        case 0x958:
        case 0x959:
        case 0x95a: { // collectable pickup at (x, y, z) (three kinds), counts a stat -> handle
            CollectParameters(3);
            float x = gScriptParams[0].fParam, y = gScriptParams[1].fParam, z = gScriptParams[2].fParam;
            unsigned short model;
            unsigned char type = 3;
            if (command == 0x958) {
                model = gModelId_93fe60;
                type = 0x14;
                IncrementStat(0xe8, 1.0f);
            } else if (command == 0x959) {
                model = g_93ffe0;
                IncrementStat(0xf2, 1.0f);
            } else {
                model = gModel_93ffdc;
                IncrementStat(0xf4, 1.0f);
            }
            if (z <= -100.0)
                z = FindGroundZFor2DCoord(x, y) + 0.5;
            CVector pickupPos = CVector(x, y, z);
            gScriptParams[0].iParam = CPickups::GenerateNewOne(pickupPos, model, type, 0, 0, false, 0);
            StoreParameters(1);
            return 0;
        }
        case 0x902: // commands that do nothing (one shared body in the original, case label 0x47bbe7)
        case 0x903:
        case 0x90a:
        case 0x90b:
        case 0x911:
        case 0x91b:
        case 0x921:
        case 0x927:
        case 0x92a:
        case 0x92c:
        case 0x92d:
        case 0x932:
        case 0x935:
        case 0x938:
        case 0x93c:
        case 0x93f:
        case 0x943:
            return 0;
        default:
            return -1; // every other command: the original's out-of-range tail
    }
}

// 0x47d870
char CRunningScript::ProcessCommands2400To2499(int command) {
    switch (command) {
        case 0x960: // pad (param 0) +0x11f = param 1 ? 0 : 1
            CollectParameters(2);
            CPad::GetPad(gScriptParams[0].iParam)->bDisablePlayerDisplayVitalStats = gScriptParams[1].iParam ? 0 : 1;
            return 0;
        case 0x961:
        case 0x9a7:
        case 0x9b6: { // ped (handle) +0x478 bit 4 / 10 / 11 = param 1
            CollectParameters(2);
            int bit = command == 0x961 ? 4 : command == 0x9a7 ? 10
                                                              : 11;
            unsigned* f = &gPedPool->GetAtRef(gScriptParams[0].iParam)->m_nFourthPedFlags;
            *f ^= ((gScriptParams[1].iParam != 0) << bit ^ *f) & 1u << bit;
            return 0;
        }
        case 0x962: // commands that do nothing (one shared body in the original, case label 0x47d8fc)
        case 0x963:
        case 0x979:
        case 0x97e:
        case 0x97f:
        case 0x98f:
        case 0x990:
        case 0x993:
        case 0x999:
        case 0x9a5:
        case 0x9b1:
            return 0;
        case 0x964: { // a menu (title label, "DUMMY" none; x, y, width scaled from 640x448; 4 more) -> its id
            char label[8];
            ReadTextLabel(label, 8);
            char title[0x10];
            title[0] = 0;
            if (_stricmp(label, "DUMMY"))
                strcpy(title, label);
            CollectParameters(7);
            double sx = gScreenW / 640.0;
            float x = (float)(gScriptParams[0].fParam * sx);
            float w = (float)(gScriptParams[2].fParam * sx);
            float y = (float)(gScreenH / 448.0 * gScriptParams[1].fParam);
            gScriptParams[0].iParam = (unsigned char)CreateMenuPanel(1, title, x, y, w, gScriptParams[3].iParam, gScriptParams[4].iParam,
                                                          gScriptParams[5].iParam, gScriptParams[6].iParam);
            StoreParameters(1);
            return 0;
        }
        case 0x965: // condition: ped (handle) intelligence 0x61d410 non-null
            CollectParameters(1);
            UpdateCompareFlag(gPedPool->GetAtRef(gScriptParams[0].iParam)->m_intelligence->GetTaskSwim() != 0);
            return 0;
        case 0x966: { // ped (handle): intelligence 0x61d410 record +0xa -> value
            CollectParameters(1);
            CPed* p = gPedPool->GetAtRef(gScriptParams[0].iParam);
            gScriptParams[0].iParam = ((CTaskSimpleSwim*)p->m_intelligence->GetTaskSwim())->m_nSwimState;
            StoreParameters(1);
            return 0;
        }
        case 0x967: { // ped (handle): secondary task 3 -> 0x6bf420 (7, param 1, -1, 0)
            CollectParameters(2);
            CPed* p = gPedPool->GetAtRef(gScriptParams[0].iParam);
            ((CTaskComplexFacial*)p->GetIntelligence()->GetTaskManager()->GetTaskSecondary(3))->SetRequest(7, gScriptParams[1].iParam, -1, 0);
            return 0;
        }
        case 0x968: { // ped (handle): secondary task 3 -> 0x6bf440
            CollectParameters(1);
            CPed* p = gPedPool->GetAtRef(gScriptParams[0].iParam);
            ((CTaskComplexFacial*)p->GetIntelligence()->GetTaskManager()->GetTaskSecondary(3))->StopAll();
            return 0;
        }
        case 0x969: // condition: vehicle (handle) +0x429 bit 2
            CollectParameters(1);
            UpdateCompareFlag(((CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->m_vehicleFlagBytes[1] >> 2 & 1);
            return 0;
        case 0x96a: // 0x6f9120 (param != 0)
            CollectParameters(1);
            SwitchPoliceHelis(gScriptParams[0].iParam != 0);
            return 0;
        case 0x96b: // 0x4a1210
            StoreShopVehicleMods();
            return 0;
        case 0x96c: // 0x4a1350
            RestoreShopVehicleMods();
            return 0;
        case 0x96d: { // vehicle (handle) node / component (by kind, param 1) via 0x70d7f0 / 0x70dc60 -> id or -1
            CollectParameters(2);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            int r = -1;
            switch (gScriptParams[1].iParam) {
                case 0: r = v->GetUpgrade(0); break;
                case 1:
                    r = v->GetUpgrade(1);
                    if (r == -1) r = v->GetUpgrade(2);
                    break;
                case 2: r = v->GetUpgrade(6); break;
                case 3:
                    r = v->GetUpgrade(8);
                    if (r == -1) r = v->GetUpgrade(9);
                    break;
                case 4: r = v->GetUpgrade(0xa); break;
                case 5: r = v->GetUpgrade(0xb); break;
                case 6: r = v->GetUpgrade(0xc); break;
                case 7: r = v->GetUpgrade(0xe); break;
                case 8: r = v->GetUpgrade(0xf); break;
                case 9: r = v->GetUpgrade(0x10); break;
                case 10: r = v->GetUpgrade(0x11); break;
                case 12: r = v->GetReplacementUpgrade(2); break;
                case 13: r = v->GetReplacementUpgrade(0x13); break;
                case 14: r = v->GetReplacementUpgrade(0xc); break;
                case 15: r = v->GetReplacementUpgrade(0xd); break;
                case 16: r = v->GetReplacementUpgrade(0x14); break;
            }
            gScriptParams[0].iParam = r;
            StoreParameters(1);
            return 0;
        }
        case 0x96e: { // condition: vehicle (handle) model info +0x4a record bit 25 of 0xcacaf4
            CollectParameters(1);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            unsigned char k = *(unsigned char*)&((CVehicleModelInfo*)gModelInfos[v->m_modelIndex])->m_nHandlingId;
            UpdateCompareFlag(gHandlingMgr.m_aVehicleHandling[k].m_nHandlingFlags >> 25 & 1);
            return 0;
        }
        case 0x96f: { // condition: vehicle (handle) model info +0x4a record bit 26 of 0xcacaf4
            CollectParameters(1);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            unsigned char k = *(unsigned char*)&((CVehicleModelInfo*)gModelInfos[v->m_modelIndex])->m_nHandlingId;
            UpdateCompareFlag(gHandlingMgr.m_aVehicleHandling[k].m_nHandlingFlags >> 26 & 1);
            return 0;
        }
        case 0x970: // 0x443e90
            Func_443e90();
            return 0;
        case 0x971: // 0x721d50
            SyncWater();
            return 0;
        case 0x972: { // set ped (handle) coordinates (x, y, z) (1, 0)
            CollectParameters(4);
            SetCharCoordinates(gPedPool->GetAtRef(gScriptParams[0].iParam),
                               gScriptParams[1].fParam, gScriptParams[2].fParam, gScriptParams[3].fParam, 1, 0);
            return 0;
        }
        case 0x973: // condition: script thing (type 5) index of param <= 0x3b
            CollectParameters(1);
            UpdateCompareFlag((unsigned)GetActualScriptThingIndex(gScriptParams[0].iParam, 5) <= 0x3b);
            return 0;
        case 0x974: // 0x4457c0
            ResetStuffUponResurrection();
            return 0;
        case 0x975: { // condition: vehicle (handle) 0x70c4c0, or model 0x1a0 / 0x197 / 0x220
            CollectParameters(1);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            bool r = false;
            if (v->IsLawEnforcementVehicle())
                r = true;
            else {
                int m = v->m_modelIndex;
                if (m == 0x1a0 || m == 0x197 || m == 0x220)
                    r = true;
            }
            UpdateCompareFlag(r);
            return 0;
        }
        case 0x976: { // script thing (type 1, handle): its effect is destroyed (0xb12650, 0x498980), cleanup entry type 4 removed
            CollectParameters(1);
            int h = gScriptParams[0].iParam;
            int i = GetActualScriptThingIndex(h, 1);
            if (i < 0)
                return 0;
            CFxSystem* fx = (CFxSystem*)gScriptFx[i].m_pFxSystem;
            if (!fx)
                return 0;
            gFxManager.DestroyFxSystem(fx);
            CTheScripts::RemoveScriptEffectSystem(h);
            if (this->missionCleanup)
                MissionCleanUp.Remove(h, 4);
            return 0;
        }
        case 0x977: { // condition: object (handle) within its brain activation range of the current player
            CollectParameters(1);
            CObject* o = (CObject*)gObjectPool->GetAtRef(gScriptParams[0].iParam);
            bool r = false;
            if (gPlayerInfos[gPlayerIndex].m_ped && o) {
                CVector pos = *FindPlayerCentreOfWorld(gPlayerIndex);
                if (gBrains.IsObjectWithinBrainActivationRange(o, &pos))
                    r = true;
            }
            UpdateCompareFlag(r);
            return 0;
        }
        case 0x978: { // decision maker (type 7) copied from one (or -1) -> handle, kept when the variable already holds a live one
            CollectParameters(1);
            int from = -1;
            if (gScriptParams[0].iParam != -1)
                from = GetActualScriptThingIndex(gScriptParams[0].iParam, 7);
            int old = PeekIntParam();
            if (GetActualScriptThingIndex(old, 7) != -1) {
                gScriptParams[0].iParam = old;
            } else {
                int h = GetDecisionMakers()->Func_623650(from, 0, missionCleanup);
                gScriptParams[0].iParam = GetScriptThingHandle_488ad0(h, 7);
                if (missionCleanup) {
                    MissionCleanUp.Add(gScriptParams[0].iParam, 9);
                    gScriptModels.Add(gScriptParams[0].iParam, 3, this);
                }
            }
            StoreParameters(1);
            return 0;
        }
        case 0x97a: { // audio 0x5134e0 (sound param 3 at x, y, z)
            CollectParameters(4);
            float pos[3] = {gScriptParams[0].fParam, gScriptParams[1].fParam, gScriptParams[2].fParam};
            AudioEngine.ReportMissionAudioEventAtPosition((unsigned short)gScriptParams[3].iParam, pos);
            return 0;
        }
        case 0x97b: // audio 0x5134f0 (sound param 1, object handle param 0)
            CollectParameters(2);
            AudioEngine.ReportMissionAudioEventAtObject((unsigned short)gScriptParams[1].iParam, gObjectPool->GetAtRef(gScriptParams[0].iParam));
            return 0;
        case 0x97c: // audio 0x5134c0 (slot param 0 - 1, object handle param 1)
            CollectParameters(2);
            AudioEngine.AttachMissionAudioToPhysical((unsigned char)(gScriptParams[0].iParam - 1), gObjectPool->GetAtRef(gScriptParams[1].iParam));
            return 0;
        case 0x97d: // vehicle (handle) model info byte +0x2d0
            CollectParameters(1);
            gScriptParams[0].iParam = ((CVehicleModelInfo*)gModelInfos[((CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->m_modelIndex])->m_nNumColorVariations;
            StoreParameters(1);
            return 0;
        case 0x980: // 0xbff250 puts out the records within radius (x, y, z, r)
            CollectParameters(4);
            gFireManager.ExtinguishPoint(gScriptParams[0].fParam, gScriptParams[1].fParam, gScriptParams[2].fParam, gScriptParams[3].fParam);
            return 0;
        case 0x981: // condition: vehicle (handle) +0x5b9 bit 0
            CollectParameters(1);
            UpdateCompareFlag(((CTrain*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->field_5b9 & 1); // HAS_TRAIN_DERAILED
            return 0;
        case 0x982: { // ped (handle) +0x478 bit 7 = param 1
            CollectParameters(2);
            unsigned* f = &gPedPool->GetAtRef(gScriptParams[0].iParam)->m_nFourthPedFlags;
            *f ^= (gScriptParams[1].iParam << 7 ^ *f) & 0x80;
            return 0;
        }
        case 0x983: // flag 0xc9d00b = (param == 0)
            CollectParameters(1);
            gOnlyCreateRandomGangMembers = gScriptParams[0].iParam == 0;
            return 0;
        case 0x984: // object (handle) model index
            CollectParameters(1);
            gScriptParams[0].iParam = ((CObject*)gObjectPool->GetAtRef(gScriptParams[0].iParam))->m_modelIndex;
            StoreParameters(1);
            return 0;
        case 0x985: { // nearest entity (of a model, param 4; negative = used object) within r of (x, y, z) -> ped (handle) +0x128 (if param 5 is 0)
            CollectParameters(7);
            CVector p;
            p.x = gScriptParams[0].fParam;
            p.y = gScriptParams[1].fParam;
            p.z = gScriptParams[2].fParam;
            if (p.z <= -100.0)
                p.z = FindGroundZFor2DCoord(p.x, p.y);
            float r = gScriptParams[3].fParam;
            CEntity* best = 0;
            float bestDist = r + r;
            int model = gScriptParams[4].iParam;
            if (model < 0)
                model = gUsedObjects[-model].nModelIndex;
            short count;
            CEntity* found[16];
            Func_57def0(model, &p, r, true, &count, 16, found, true, false, false, true, true);
            for (unsigned short i = 0; (short)i < count; i++) {
                CEntity* e = found[i];
                CVector* q = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
                CVector d;
                d.x = q->x - p.x;
                d.y = q->y - p.y;
                d.z = q->z - p.z;
                float dist = d.Magnitude();
                if (bestDist > dist) {
                    bestDist = dist;
                    best = e;
                }
            }
            CPed* ped = gPedPool->GetAtRef(gScriptParams[6].iParam);
            if (best)
                ped->m_ignoredCollisionEntity = gScriptParams[5].iParam == 0 ? best : 0;
            return 0;
        }
        case 0x986: // 0xbff250 0x5495e0
            gFireManager.ClearAllScriptFireFlags();
            return 0;
        case 0x987: { // vehicle (handle) towed / attached vehicle (+0x420) -> handle or -1
            CollectParameters(1);
            CEntity* t = (CEntity*)((CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->m_autoPilot.m_ObstructingEntity;
            int h = -1;
            if (t && (t->m_typeStatus & 7) == 2) {
                h = gVehiclePool->GetRef((CVehiclePoolSlot*)t);
            }
            gScriptParams[0].iParam = h;
            StoreParameters(1);
            return 0;
        }
        case 0x988: // vehicle (handle) 0x70a9c0
            CollectParameters(1);
            gScriptParams[0].iParam = ((CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->GetRemapIndex();
            StoreParameters(1);
            return 0;
        case 0x989: // float 0x9409e8 = (float)param
            CollectParameters(1);
            gHelpBoxWidth = (float)gScriptParams[0].iParam;
            return 0;
        case 0x98a: // float 0x9158a4 = param
            CollectParameters(1);
            gHearingRangeOverride = gScriptParams[0].fParam;
            return 0;
        case 0x98b: // label dst = a + b when the two lengths sum to < 0x10 (asm 0x47e41c)
        case 0x98c: { // the same for short labels: the sum must be < 8
            char* a = (char*)GetPointerToScriptVariable(2);
            char* b = (char*)GetPointerToScriptVariable(2);
            int total = (int)(strlen(a) + strlen(b));
            if (total < (command == 0x98b ? 0x10 : 8)) {
                char* dst = (char*)GetPointerToScriptVariable(2);
                strcpy(dst, a);
                strcat(dst, b);
            }
            return 0;
        }
        case 0x98d: // vehicle (handle) 0x6cfd20 -> float
            CollectParameters(1);
            gScriptParams[0].fParam = ((CAutomobile*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->GetMovingCollisionOffset();
            StoreParameters(1);
            return 0;
        case 0x98e: { // 0x4419d0 (label, param 0, param 1 != 0)
            char name[8];
            ReadTextLabel(name, 8);
            CollectParameters(2);
            SetEntryExitFlagByName(name, gScriptParams[0].iParam, gScriptParams[1].iParam != 0);
            return 0;
        }
        case 0x991: // audio 0x513390 (param)
            CollectParameters(1);
            AudioEngine.PauseBeatTrack((unsigned char)gScriptParams[0].iParam);
            return 0;
        case 0x992: // pad (param 0) +0x11d = param 1 ? 0 : 1
            CollectParameters(2);
            CPad::GetPad(gScriptParams[0].iParam)->bDisablePlayerCycleWeapon = gScriptParams[1].iParam ? 0 : 1;
            return 0;
        case 0x994: // 0x9e6a90 0x454080 (x, y, z)
            CollectParameters(3);
            gPaths.MarkRoadNodeAsDontWander(gScriptParams[0].iParam, gScriptParams[1].iParam, gScriptParams[2].iParam); // the stack words are the float bits
            return 0;
        case 0x995: // 0x9e6a90 0x450d00
            gPaths.UnMarkAllRoadNodesAsDontWander();
            return 0;
        case 0x996: { // script thing (type 3, handle): 0x74eda0 (its object +4, param 1)
            CollectParameters(2);
            float f = gScriptParams[1].fParam;
            int i = GetActualScriptThingIndex(gScriptParams[0].iParam, 3);
            if (i < 0)
                return 0;
            CCheckpoint* o = gScrN[i].m_Checkpoint;
            if (!o)
                return 0;
            Func_74eda0(o->m_ID, f);
            return 0;
        }
        case 0x997: // set total respect points (stat 0xe4)
            CollectParameters(1);
            SetStatValue(0xe4, (float)gScriptParams[0].iParam);
            return 0;
        case 0x998: // stat 0xe0 += (float)param
            CollectParameters(1);
            IncrementStat(0xe0, (float)gScriptParams[0].iParam);
            return 0;
        case 0x99a: { // vehicle (handle): +0x1c bit 0 and +0x40 bit 1 = param 1
            CollectParameters(2);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam) {
                v->m_flags |= 1;
                v->m_physicalFlags |= 2;
            } else {
                v->m_flags &= ~1u;
                v->m_physicalFlags &= ~2u;
            }
            return 0;
        }
        case 0x99b: // vehicle (handle) -> Func_45ea40 (vehicle pool slot)
            CollectParameters(1);
            Func_45ea40(gVehiclePool->GetAtRef(gScriptParams[0].iParam));
            return 0;
        case 0x99c: // camera 0x519a60 (param 1, param 0, param 2)
            CollectParameters(3);
            gCamera.AddShakeSimple(gScriptParams[1].fParam, gScriptParams[0].iParam, gScriptParams[2].fParam);
            return 0;
        case 0x99d: // condition: byte 0xcdb1e6
            UpdateCompareFlag(gNightVision);
            return 0;
        case 0x99e: // flag 0xc9d00c = (param == 0)
            CollectParameters(1);
            gDontCreateRandomCops = gScriptParams[0].iParam == 0;
            return 0;
        case 0x99f: { // ped (handle, -1: the open sequence) +0x478 bit 9 = param 1 (byte)
            CollectParameters(2);
            if (gScriptParams[0].iParam != -1) {
                unsigned* f = &gPedPool->GetAtRef(gScriptParams[0].iParam)->m_nFourthPedFlags;
                *f ^= ((unsigned char)gScriptParams[1].iParam << 9 ^ *f) & 0x200;
            } else {
                CTask* t = new CTaskSimpleSetCharIgnoreWeaponRangeFlag((char)gScriptParams[1].iParam);
                GivePedScriptedTask(-1, t, command);
            }
            return 0;
        }
        case 0x9a0: // (helper 0x470360)
            Func_470360(command);
            return 0;
        case 0x9a1: { // ped (handle): secondary task 0 of type 0x133 gets 0x6c16e0 (ped, param 1 != 0) and is aborted
            CollectParameters(2);
            CPed* p = gPedPool->GetAtRef(gScriptParams[0].iParam);
            char flag = gScriptParams[1].iParam != 0;
            CTaskManager* tm = p->GetIntelligence()->GetTaskManager();
            if (!tm->GetTaskSecondary(0))
                return 0;
            CTask* t = tm->GetTaskSecondary(0);
            if (t->GetTaskType() != 0x133)
                return 0;
            t = tm->GetTaskSecondary(0);
            ((CTaskSimpleHoldEntity*)t)->DropEntity(p, flag != 0);
            t->MakeAbortable(p, 1, 0);
            return 0;
        }
        case 0x9a2: { // object (handle) no longer needed, its atomics through 0x4cf2e0, +0x140 |= 0x400000
            CollectParameters(1);
            CObject* o = (CObject*)gObjectPool->GetAtRef(gScriptParams[0].iParam);
            ReleaseMissionObject(o);
            if (o) {
                if (o->m_rwObject)
                    RpClumpForAllAtomics(o->m_rwObject, (void*)Fn_lit, (void*)RenderCutsceneAtomic);
                o->m_objectFlags |= 0x400000;
                if (missionCleanup)
                    MissionCleanUp.Remove(gScriptParams[0].iParam, 3);
            }
            return 0;
        }
        case 0x9a3: // 0xabbe14 = (param != 0)
            CollectParameters(1);
            gDrawCrossHair = gScriptParams[0].iParam != 0;
            return 0;
        case 0x9a4: { // 0x43ce10 (three labels, three params)
            char a[8], b[8], c[8];
            ReadTextLabel(a, 8);
            ReadTextLabel(b, 8);
            ReadTextLabel(c, 8);
            CollectParameters(3);
            SetUpConversationNode(a, b, c, gScriptParams[0].iParam, gScriptParams[1].iParam, gScriptParams[2].iParam);
            return 0;
        }
        case 0x9a6: // flag 0xabbe22 = (param != 0)
            CollectParameters(1);
            gRadarShowBlipOnAllLevels = gScriptParams[0].iParam != 0;
            return 0;
        case 0x9a8: { // condition: ped (handle) +0x46c bit 15 and +0x754 == 2
            CollectParameters(1);
            CPed* p = gPedPool->GetAtRef(gScriptParams[0].iParam);
            bool r = false;
            if (p && (p->m_nPedFlags & 0x8000) && p->m_nBodypartToRemove == 2)
                r = true;
            UpdateCompareFlag(r);
            return 0;
        }
        case 0x9a9: { // -> key hash of a 15-character text label
            char s[0x10];
            ReadTextLabel(s, 0xf);
            gScriptParams[0].iParam = HashKeyUpper(s);
            StoreParameters(1);
            return 0;
        }
        case 0x9aa: { // 0x43ce10 (label, 0, 0, param, 0, 0)
            char a[8];
            ReadTextLabel(a, 8);
            CollectParameters(1);
            SetUpConversationNode(a, 0, 0, gScriptParams[0].iParam, 0, 0);
            return 0;
        }
        case 0x9ab: { // vehicle (handle): its ped 0x70cbb0, if any, gets 0x60bd00 (param 1, 0, 1.0, 0, 0, 0)
            CollectParameters(2);
            CPed* p = ((CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->PickRandomPassenger();
            if (p)
                p->Say((short)gScriptParams[1].iParam, 0, 1.0f, 0, 0, 0);
            return 0;
        }
        case 0x9ac: // flag 0xabbe21 = (param != 0)
            CollectParameters(1);
            gHideAllFrontEndMapBlips = gScriptParams[0].iParam != 0;
            return 0;
        case 0x9ad: // 0xbfc4fc = param unless 4
            CollectParameters(1);
            if (gScriptParams[0].iParam != 4)
                gCamera.m_nCarZoom = gScriptParams[0].iParam;
            return 0;
        case 0x9ae: // condition: ped (handle) in a vehicle (+0x46c bit 8) whose +0x590 is 6
            CollectParameters(1);
            {
                CPed* p = gPedPool->GetAtRef(gScriptParams[0].iParam);
                bool r = false;
                if ((p->m_nPedFlags & 0x100) && p->m_pVehicle->m_nVehicleType == 6)
                    r = true;
                UpdateCompareFlag(r);
            }
            return 0;
        case 0x9af: { // 0x445170 at (x, y, z), heading param 3 (flag 1, no vehicle)
            CollectParameters(4);
            CVector pos;
            pos.x = gScriptParams[0].fParam;
            pos.y = gScriptParams[1].fParam;
            pos.z = gScriptParams[2].fParam;
            SetUpSkip(pos, gScriptParams[3].fParam, 1, 0, 0);
            return 0;
        }
        case 0x9b0: { // vehicle (handle) +0x42e bit 5 = param 1 != 0
            CollectParameters(2);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            v->m_vehicleLowerFlagBytes[2] ^= ((gScriptParams[1].iParam != 0) << 5 ^ v->m_vehicleLowerFlagBytes[2]) & 0x20;
            return 0;
        }
        case 0x9b2: { // choose a car model (param != 0: filtered) -> model, its model info +0x4d (or -1)
            CollectParameters(1);
            gScriptParams[0].iParam = gAppropriateCars.ChooseModel(0, gScriptParams[0].iParam != 0);
            if (gScriptParams[0].iParam == -1)
                gScriptParams[1].iParam = -1;
            else
                gScriptParams[1].iParam = ((CVehicleModelInfo*)gModelInfos[gScriptParams[0].iParam])->m_nVehicleClass;
            StoreParameters(2);
            return 0;
        }
        case 0x9b3: // vehicle (handle) +0x4f8
            CollectParameters(1);
            gScriptParams[0].iParam = ((CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->m_nDoorLock;
            StoreParameters(1);
            return 0;
        case 0x9b4: { // flag bits (param 4) of the entry exit nearest (x, y) within r, set when param 5
            CollectParameters(5);
            float xy[2] = {gScriptParams[0].fParam, gScriptParams[1].fParam};
            int i = FindNearestEntryExit(xy, gScriptParams[2].fParam, -1);
            SetEntryExitFlag(i, (unsigned short)gScriptParams[3].iParam, gScriptParams[4].iParam != 0);
            return 0;
        }
        case 0x9b5: { // ped (handle) +0x478 bit 12 = param 1 != 0
            CollectParameters(2);
            unsigned* f = &gPedPool->GetAtRef(gScriptParams[0].iParam)->m_nFourthPedFlags;
            *f ^= ((gScriptParams[1].iParam != 0) << 12 ^ *f) & 0x1000;
            return 0;
        }
        case 0x9b7: { // zone (label) info +0xf bit 7 = param
            char name[8];
            ReadTextLabel(name, 8);
            CollectParameters(1);
            short z = (short)GetNavZoneIndexByName(name, 2);
            if (z < 0)
                return 0;
            CZoneInfo* info = &gZoneInfos[(unsigned short)gNavigationZoneArray[z].m_ZoneInfoIndex];
            info->m_popFlags = (char)(gScriptParams[0].iParam << 7) | info->m_popFlags & 0x7f;
            return 0;
        }
        case 0x9b8: { // blood 0x4a50a0 at (x, y, z) direction (x, y, z), n param 6, light = ped (param 7) +0x12c
            CollectParameters(8);
            float pos[3] = {gScriptParams[0].fParam, gScriptParams[1].fParam, gScriptParams[2].fParam};
            float dir[3] = {gScriptParams[3].fParam, gScriptParams[4].fParam, gScriptParams[5].fParam};
            CPed* p = gPedPool->GetAtRef(gScriptParams[7].iParam);
            gFx.AddBlood((CVector*)pos, (CVector*)dir, gScriptParams[6].iParam, p->m_fContactSurfaceBrightness);
            return 0;
        }
        case 0x9b9: // flag 0xc354d2 = (param == 0)
            CollectParameters(1);
            gHudDontDisplayVehicleName = gScriptParams[0].iParam == 0;
            return 0;
        case 0x9ba: // flag 0xc354bb = (param == 0)
            CollectParameters(1);
            gHudDontDisplayAreaName = gScriptParams[0].iParam == 0;
            return 0;
        case 0x9bb: { // condition: door status (param 1) via 0x6f5530 on vehicle (handle) +0x5a0 non-zero
            CollectParameters(2);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            UpdateCompareFlag(((CAutomobile*)v)->m_damageManager.GetDoorStatus(gScriptParams[1].iParam) != 0);
            return 0;
        }
        case 0x9bc: { // set ped (handle) coordinates (x, y, z) (0, 0)
            CollectParameters(4);
            SetCharCoordinates(gPedPool->GetAtRef(gScriptParams[0].iParam),
                               gScriptParams[1].fParam, gScriptParams[2].fParam, gScriptParams[3].fParam, 0, 0);
            return 0;
        }
        case 0x9bd: // this script +0xc8 and 0xabbe28 = param, 0xabbe27 = !param
            CollectParameters(1);
            if (gScriptParams[0].iParam) {
                this->field_c8 = 1;
                gFlag = 1;
                gDisplayNonMiniGameHelpMessages = 0;
            } else {
                this->field_c8 = 0;
                gFlag = 0;
                gDisplayNonMiniGameHelpMessages = 1;
            }
            return 0;
        case 0x9be: // condition: flag 0xabbe28
            UpdateCompareFlag(gFlag);
            return 0;
        case 0x9bf: // 0xabbe10 = param
            CollectParameters(1);
            gForcedCarModel = gScriptParams[0].iParam;
            return 0;
        case 0x9c0: { // vehicle (type 1 or 2, model param 5 or any if negative, deletable) whose position passes 0x47d5a0 (line (x1, y1)-(x2, y2), width param 4) -> handle or -1; last index first
            CollectParameters(6);
            float x1 = gScriptParams[0].fParam;
            float y1 = gScriptParams[1].fParam;
            float x2 = gScriptParams[2].fParam;
            float y2 = gScriptParams[3].fParam;
            float width = gScriptParams[4].fParam;
            int model = gScriptParams[5].iParam;
            int found = -1;
            for (int i = gVehiclePool->size; i && found == -1;) {
                i--;
                CVehicle* v = (CVehicle*)gVehiclePool->GetAt(i);
                if (!v)
                    continue;
                int type = v->GetVehicleAppearance();
                if (type != 1 && type != 2)
                    continue;
                if (v->m_modelIndex != model && model >= 0)
                    continue;
                if (!v->CanBeDeleted())
                    continue;
                CVector* q = v->m_matrix ? &v->m_matrix->pos : (CVector*)&v->m_placement;
                if (Func_47d5a0(q, x1, y1, x2, y2, width)) {
                    ObjectPool<CVehiclePoolSlot>* pool = gVehiclePool;
                    found = pool->GetRef((CVehiclePoolSlot*)v);
                }
            }
            gScriptParams[0].iParam = found;
            StoreParameters(1);
            return 0;
        }
        case 0x9c1: // byte 0xabb9fa = param
            CollectParameters(1);
            gHelpFlag = (char)gScriptParams[0].iParam;
            return 0;
        case 0x9c2: // CDarkel::FailKillFrenzy()
            CDarkel::FailKillFrenzy();
            return 0;
        case 0x9c3: { // condition: any vehicle (0x70c4c0, not model 0x1ae) inside the box (x1, y1, z1)-(x2, y2, z2), corners in any order
            CollectParameters(6);
            float x1 = gScriptParams[0].fParam, y1 = gScriptParams[1].fParam, z1 = gScriptParams[2].fParam;
            float x2 = gScriptParams[3].fParam, y2 = gScriptParams[4].fParam, z2 = gScriptParams[5].fParam;
            float t;
            if (x2 < x1) {
                t = x1;
                x1 = x2;
                x2 = t;
            }
            if (y2 < y1) {
                t = y1;
                y1 = y2;
                y2 = t;
            }
            if (z2 < z1) {
                t = z1;
                z1 = z2;
                z2 = t;
            }
            bool r = false;
            int n = gVehiclePool->size;
            for (int i = 0; i < n; i++) {
                CVehicle* v = (CVehicle*)gVehiclePool->GetAt(i);
                if (!v || !v->IsLawEnforcementVehicle() || v->m_modelIndex == 0x1ae)
                    continue;
                CVector* q = v->m_matrix ? &v->m_matrix->pos : (CVector*)&v->m_placement;
                if (x1 <= q->x && q->x <= x2 && y1 <= q->y && q->y <= y2 && z1 <= q->z && q->z <= z2)
                    r = true;
            }
            UpdateCompareFlag(r);
            return 0;
        }
        default:
            return -1; // every other command: the original's out-of-range tail
    }
}

// 0x47f3b0
void CIdVector::Func_47f3b0(int a0, float a1, float a2, float a3) {
    field_4 = a1;
    field_0 = a0;
    field_8 = a2;
    field_c = a3;
}

// 0x47f3e0
void CColPoint::Func_47f3e0(float a0) { normal.x = a0; }

// 0x47f400
void CCarGenerator::Func_47f400(char a0) { m_nFlags = (m_nFlags & ~8) | ((a0 & 1) << 3); }

// 0x47f420
CCarGenerator* Func_47f420(unsigned short a0) { return &gCarGenerators[a0]; }

// 0x47f440
void Func_47f440(int a0, const char* a1) { gSpecialPlateHandler.Add(a0, a1); }

// 0x47f460
int Func_47f460(int a0) {
    gCheatActive[a0] = 0;
    return a0;
}

// 0x47f470
char CRunningScript::ProcessCommands2600To2699(int command) {
    bool result;
    char key[10];
    CVector pos;
    switch (command) {
        case 0xa28: { // ped (handle): its active simple task of type 0x518, if any, gets +0x10 = param 1 (float)
            CollectParameters(2);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            float f = gScriptParams[1].fParam;
            if (ped && ped->m_intelligence->GetTaskSwim())
                ((CTaskSimpleSwim*)ped->m_intelligence->GetTaskSwim())->field_10 = f;
            return 0;
        }
        case 0xa29: { // condition: player (param 0) ped has an active simple task of type 0xfe
            CollectParameters(1);
            result = ((CPed*)gPlayerInfos[gScriptParams[0].iParam].m_ped)->m_intelligence->GetTaskClimb() != 0;
            UpdateCompareFlag(result);
            return 0;
        }
        case 0xa2a: { // condition: (0x594c10 set) the text of a key equals the one at 0xc355a8 after key-token expansion
            ReadTextLabel(key, 8);
            char* t = gText.Get(key);
            result = false;
            if (IsHelpMessageActive()) {
                char buf[0x190];
                GxtStrncpy(buf, t, 0x190);
                ExpandKeyTokens(buf);
                result = GxtStrncmp(buf, gHelpMessageToPrint, GxtStrlen(buf));
            }
            UpdateCompareFlag(result);
            return 0;
        }
        case 0xa2b: // condition: byte 0xc33983
            UpdateCompareFlag((unsigned char)gMenu.m_bWidescreenOn);
            return 0;
        case 0xa2c: // byte 0xabb8eb = param
            CollectParameters(1);
            gDrawSubtitlesBeforeFade = (char)gScriptParams[0].iParam;
            return 0;
        case 0xa2d: // byte 0xabb8f6 = param
            CollectParameters(1);
            gDrawOddJobTitleBeforeFade = (char)gScriptParams[0].iParam;
            return 0;
        case 0xa2e: { // ped (param 0) task: follow a node route to (p1..p3), move state p4, time p5 (-1: default, -2: none), p6
            CollectParameters(7);
            int ped = gScriptParams[0].iParam;
            CVector target;
            target.x = gScriptParams[1].fParam;
            target.y = gScriptParams[2].fParam;
            target.z = gScriptParams[3].fParam;
            int moveState = gScriptParams[4].iParam;
            int time = gScriptParams[5].iParam;
            float r = gScriptParams[6].fParam;
            if (time == -1)
                time = g_8bae24;
            else if (time == -2)
                time = -1;
            CTask* t = new CTaskComplexFollowNodeRoute(moveState, &target, r, 3.0f, 2.0f, 1, time, 1);
            GivePedScriptedTask(ped, t, command);
            return 0;
        }
        case 0xa2f: // 0xabbe14 = param ? 2 : 0
            CollectParameters(1);
            gDrawCrossHair = gScriptParams[0].iParam ? 2 : 0;
            return 0;
        case 0xa30: { // vehicle (handle) vtable slot 50 (+0xc8), then +0x4c0 = 1000
            CollectParameters(1);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            v->Fix(); // vtable slot 50
            v->m_fHealth = 1000.0f;
            return 0;
        }
        case 0xa31: // player ped (param 0) 0x6298c0(param 1 != 0)
            CollectParameters(2);
            ((CPed*)FindPlayerPed(gScriptParams[0].iParam))->ForceGroupToNeverFollow(gScriptParams[1].iParam != 0);
            return 0;
        case 0xa32: { // condition: ped (handle) +0xfc entity is a vehicle (type 2)
            CollectParameters(1);
            CEntity* e = gPedPool->GetAtRef(gScriptParams[0].iParam)->m_attachedTo;
            result = false;
            if (e && (e->m_typeStatus & 7) == 2)
                result = true;
            UpdateCompareFlag(result);
            return 0;
        }
        case 0xa33: { // ped (handle) +0xfc entity if a vehicle -> handle, else -1
            CollectParameters(1);
            CEntity* e = gPedPool->GetAtRef(gScriptParams[0].iParam)->m_attachedTo;
            int h = -1;
            if (e && (e->m_typeStatus & 7) == 2) {
                h = gVehiclePool->GetRef((CVehiclePoolSlot*)e);
            }
            gScriptParams[0].iParam = h;
            StoreParameters(1);
            return 0;
        }
        case 0xa34:
            return 0;
        case 0xa35: { // vehicle (param 4) 0x445170 at position (x, y, z), heading param 3 (flag 0, arg 1)
            CollectParameters(5);
            pos.x = gScriptParams[0].fParam;
            pos.y = gScriptParams[1].fParam;
            pos.z = gScriptParams[2].fParam;
            SetUpSkip(pos, gScriptParams[3].fParam, 0, gVehiclePool->GetAtRef(gScriptParams[4].iParam),1);
            return 0;
        }
        case 0xa36: // condition: 0x444340()
            result = IsSkipWaitingForScriptToFadeIn();
            UpdateCompareFlag(result);
            return 0;
        case 0xa37: // byte 0xcb92e8 = param
            CollectParameters(1);
            CVehicle::ms_forceVehicleLightsOff = (char)gScriptParams[0].iParam;
            return 0;
        case 0xa38:
            return 0;
        case 0xa39: // result: 0xbfc4fc
            gScriptParams[0].iParam = gCamera.m_nCarZoom;
            StoreParameters(1);
            return 0;
        case 0xa3a: { // condition: player (param 0) +0xa0 == param 1 (negative: the first field of record -param 1 at 0xabc4f8)
            CollectParameters(2);
            CPlayerInfo* pl = &gPlayerInfos[gScriptParams[0].iParam];
            int v = gScriptParams[1].iParam;
            if (v < 0)
                v = gUsedObjects[-v].nModelIndex;
            result = false;
            if (pl->m_PlayerData.m_nModelIndexOfLastBuildingShot == v)
                result = true;
            UpdateCompareFlag(result);
            return 0;
        }
        case 0xa3b: // player (param 0) +0xa0 = -1
            CollectParameters(1);
            gPlayerInfos[gScriptParams[0].iParam].m_PlayerData.m_nModelIndexOfLastBuildingShot = -1;
            return 0;
        case 0xa3c: { // 0x43ce10 (label, 0, 0, negated param, 0, 0)
            char label[8];
            ReadTextLabel(label, 8);
            CollectParameters(1);
            SetUpConversationNode(label, 0, 0, -gScriptParams[0].iParam, 0, 0);
            return 0;
        }
        case 0xa3d: // param: 0x43a770(0x5a), else byte 0x9e0cb2 = 0
            CollectParameters(1);
            if (gScriptParams[0].iParam)
                ToggleCheat(0x5a);
            else
                gCheatActive[90] = 0;
            return 0;
        case 0xa3e: { // the first ped (pool scanned downwards) inside the box centre (p0..p2), half-size (p3..p5), as a handle or -1
            CollectParameters(6);
            pos.x = gScriptParams[0].fParam;
            pos.y = gScriptParams[1].fParam;
            pos.z = gScriptParams[2].fParam;
            CVector low = pos;
            CVector high(gScriptParams[3].fParam, gScriptParams[4].fParam, gScriptParams[5].fParam);
            low -= high;
            high += pos;
            int found = -1;
            int i = gPedPool->size;
            while (i--) {
                if (gPedPool->IsFreeAt(i))
                    continue;
                CPed* ped = ((CPed*)(&gPedPool->objects[i]));
                if (!ped || ped->m_createdBy != 1 || (ped->m_flags & 0x800) || (ped->m_nSecondPedFlags & 8))
                    continue;
                if (Func_469e00(ped) || (ped->m_nPedFlags & 0x100) || FindPedGroupOf(ped))
                    continue;
                CMatrixLink* m = ped->m_matrix;
                CVector* p = m ? &m->pos : (CVector*)&ped->m_placement;
                pos = *p;
                if (pos.x >= low.x && pos.x <= high.x &&
                    pos.y >= low.y && pos.y <= high.y &&
                    pos.z >= low.z && pos.z <= high.z) {
                    found = gPedPool->GetRef(ped);
                    break;
                }
            }
            gScriptParams[0].iParam = found;
            StoreParameters(1);
            return 0;
        }
        case 0xa3f: // byte 0x9e2306 = param != 0
            CollectParameters(1);
            gScriptCoopGameGoingOn = gScriptParams[0].iParam != 0;
            return 0;
        case 0xa40: { // 0x74d390 (x, y, z, param 3) -> result
            CollectParameters(4);
            pos.x = gScriptParams[0].fParam;
            pos.y = gScriptParams[1].fParam;
            pos.z = gScriptParams[2].fParam;
            int color = gScriptParams[3].iParam;
            gScriptParams[0].iParam = AddDiamond(pos.x, pos.y, pos.z, color);
            StoreParameters(1);
            return 0;
        }
        case 0xa41: // 0x74d450 (param)
            CollectParameters(1);
            RemoveDiamond(gScriptParams[0].iParam);
            return 0;
        case 0xa42:
            return 0;
        case 0xa43: // 0x68a630
            CTaskComplexProstituteSolicit::GetRidOfPlayerProstitute();
            return 0;
        case 0xa44: // flag 0xabbe27 = param != 0
            CollectParameters(1);
            gDisplayNonMiniGameHelpMessages = gScriptParams[0].iParam != 0;
            return 0;
        case 0xa45: { // float 0x94b9ec = param > 0 ? param * 0x94b9f0 : 0x94b9f0
            CollectParameters(1);
            float f = gScriptParams[0].fParam;
            if (f > 0.0f)
                CVehicle::ms_fRailTrackResistance = f * g_94b9f0_a45;
            else
                CVehicle::ms_fRailTrackResistance = g_94b9f0_a45;
            return 0;
        }
        case 0xa46: // 0xb08648 object's 0x46f970(param 0 as a byte, param 1 != 0)
            CollectParameters(2);
            if (gScriptParams[1].iParam)
                gBrains.SwitchAllObjectBrainsWithThisID((unsigned char)gScriptParams[0].iParam, 1);
            else
                gBrains.SwitchAllObjectBrainsWithThisID((unsigned char)gScriptParams[0].iParam, 0);
            return 0;
        case 0xa47: // 0x43d3e0(1)
            DoneSettingUpConversation(1);
            return 0;
        case 0xa48: // flag 0xc3396c = param != 0
            CollectParameters(1);
            gMenu.m_bMenuAccessWidescreen = gScriptParams[0].iParam != 0;
            return 0;
        case 0xa49: // condition: always false (label 0x47fdaa, shared with 0xa4d, 0xa4e)
            UpdateCompareFlag(false);
            return 0;
        case 0xa4a: // results: the floats 0xc007c4 and 0xc007c8 (after two reads of pad 0, sic)
            CPad::GetPad(0);
            gScriptParams[0].fParam = gMouseCur.x;
            CPad::GetPad(0);
            gScriptParams[1].fParam = gMouseCur.y;
            StoreParameters(2);
            return 0;
        case 0xa4b: // condition: byte 0xc33a04
            result = true;
            if (!gMenu.m_ControlMethod)
                result = false;
            UpdateCompareFlag(result);
            return 0;
        case 0xa4c: // condition: byte 0xc33931 != 0
            result = false;
            if (gMouseSettings.invert[1] != 0)
                result = true;
            UpdateCompareFlag(result);
            return 0;
        case 0xa4d:
            UpdateCompareFlag(false);
            return 0;
        case 0xa4e:
            UpdateCompareFlag(false);
            return 0;
        case 0xa4f:
            return 0;
        case 0xa50: // counter 0xb0caac++
            ++g_b0caac;
            return 0;
    }
    return -1;
}

// 0x47fef0
char CRunningScript::ProcessCommands2500To2599(int command) {
    unsigned char result;
    CVector pos;
    CVehicle* va = 0; // 2587 clears its first vehicle before dispatch.
    switch (command) {
        case 0x9c4: { // vehicle +0x42e bit 6 = param 1 bit 0
            CollectParameters(2);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            v->m_vehicleLowerFlagBytes[2] ^= (v->m_vehicleLowerFlagBytes[2] ^ (char)(gScriptParams[1].iParam << 6)) & 0x40;
            return 0;
        }
        case 0x9c5: { // condition: the ped attractor manager's 0x607fa0 (ped)
            CollectParameters(1);
            CPed* p = gPedPool->GetAtRef(gScriptParams[0].iParam);
            result = GetPedAttractorManager()->IsPedRegisteredWithAnyEffect(p);
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x9c6: // commands that do nothing (one shared body in the original, case label 0x47ff63)
        case 0x9d3:
        case 0x9dc:
        case 0x9ea:
        case 0x9f3:
        case 0x9f9:
        case 0xa00:
        case 0xa04:
        case 0xa05:
        case 0xa0d:
            return 0;
        case 0x9c7: { // ped (param 0): DeleteRwObject (slot 8), m_modelIndex = -1, SetModelIndex(param 1) (slot 5); m_animGroup kept
            CollectParameters(2);
            CPed* p = gPlayerInfos[gScriptParams[0].iParam].m_ped;
            int model = gScriptParams[1].iParam;
            int animGroup = p->m_animGroup;
            p->DeleteRwObject();
            p->m_modelIndex = -1;
            p->SetModelIndex(model);
            p->m_animGroup = animGroup;
            return 0;
        }
        case 0x9c8: // condition: flag 0xc3397c
            UpdateCompareFlag(gMenu.m_bShowSubtitles);
            return 0;
        case 0x9c9: { // ped set out of vehicle (the ped's door), moved to its own position
            CollectParameters(2);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            CVehicle* veh = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[1].iParam);
            CVector pos;
            const CVector* p = PLACEABLE_POS(ped);
            // Stage all three words before the stores to match MSVC's vector copy order.
            unsigned xyz[3];
            memcpy(xyz, p, sizeof(xyz));
            memcpy(&pos.x, &xyz[0], sizeof(xyz[0]));
            memcpy(&pos.y, &xyz[1], sizeof(xyz[1]));
            memcpy(&pos.z, &xyz[2], sizeof(xyz[2]));
            int door = ComputeTargetDoorToExit(veh, ped);
            CTaskSimpleCarSetPedOut t(veh, door, false);
            t.ProcessPed(ped);
            ((CPlaceable*)ped)->SetPosnV(&pos);
            return 0;
        }
        case 0x9ca: { // object (handle) flag bits 18, 19, 23, 20, 21 of +0x40 from params 1..5
            CollectParameters(6);
            CObject* o = (CObject*)gObjectPool->GetAtRef(gScriptParams[0].iParam);
            o->m_physicalFlags = (o->m_physicalFlags & ~0x40000u) | ((unsigned)gScriptParams[1].iParam << 18 & 0x40000);
            o->m_physicalFlags = (o->m_physicalFlags & ~0x80000u) | ((unsigned)gScriptParams[2].iParam << 19 & 0x80000);
            o->m_physicalFlags = (o->m_physicalFlags & ~0x800000u) | ((unsigned)gScriptParams[3].iParam << 23 & 0x800000);
            o->m_physicalFlags = (o->m_physicalFlags & ~0x100000u) | ((unsigned)gScriptParams[4].iParam << 20 & 0x100000);
            o->m_physicalFlags = (o->m_physicalFlags & ~0x200000u) | ((unsigned)gScriptParams[5].iParam << 21 & 0x200000);
            return 0;
        }
        case 0x9cb: { // condition: vehicle 0x554450 (other vehicle)
            CollectParameters(2);
            CVehicle* a = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            CVehicle* b = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[1].iParam);
            result = a->HasCollidedWith((CEntity*)b);
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x9cc: { // condition: object (handle) model is model (param 1; negative: a used object)
            CollectParameters(2);
            CObject* o = (CObject*)gObjectPool->GetAtRef(gScriptParams[0].iParam);
            int m = gScriptParams[1].iParam;
            if (m < 0)
                m = gUsedObjects[-m].nModelIndex;
            UpdateCompareFlag(o->m_modelIndex == m);
            return 0;
        }
        case 0x9cf: { // vehicle +0x5b9 bit 1 = param 1 != 0
            CollectParameters(2);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            unsigned char flag = (gScriptParams[1].iParam != 0) << 1;
            ((CTrain*)v)->field_5b9 ^= (flag ^ ((CTrain*)v)->field_5b9) & 2;
            return 0;
        }
        case 0x9d0: { // condition: vehicle type 9 with +0x804 == 4, or type 0 with +0x960 == 4
            CollectParameters(1);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            result = false;
            if (v->m_nVehicleType == 9 && ((CBike*)v)->m_nNoOfContactWheels == 4)
                result = true;
            if (v->m_nVehicleType == 0 && ((CAutomobile*)v)->m_nNumContactWheels == 4)
                result = true;
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x9d1: // condition: pickup (handle) still exists
            CollectParameters(1);
            result = CPickups::GetActualPickupIndex(gScriptParams[0].iParam) != -1;
            UpdateCompareFlag(result);
            return 0;
        case 0x9d2: // flag 0xbffc44 = (param != 0) (original case 0x48032f)
            CollectParameters(1);
            g_bffc28.m_bEnableAmbientCrime = gScriptParams[0].iParam != 0;
            return 0;
        case 0x9d4: // player's wanted 0x57b6c0
            FindPlayerWanted(-1)->ClearWantedLevelAndGoOnParole();
            return 0;
        case 0x9d5: { // ped (handle) says phrase (param 1) with flags (params 2..4) -> the result
            CollectParameters(5);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            gScriptParams[0].iParam = (short)ped->Say((short)gScriptParams[1].iParam, 0, 1.0f, (char)gScriptParams[2].iParam,
                                         (char)gScriptParams[3].iParam, (char)gScriptParams[4].iParam);
            StoreParameters(1);
            return 0;
        }
        case 0x9d6: { // ped (handle) 0x60bcd0 (params 1..4)
            CollectParameters(5);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            ped->SayScript(gScriptParams[1].iParam, (unsigned char)gScriptParams[2].iParam, (unsigned char)gScriptParams[3].iParam,
                           (unsigned char)gScriptParams[4].iParam);
            return 0;
        }
        case 0x9d7: // player (index) ped's +0x480 record +0x86 = param 1 != 0
            CollectParameters(2);
            gPlayerInfos[gScriptParams[0].iParam].m_ped->m_playerData->m_bForceInteriorLighting = gScriptParams[1].iParam != 0;
            return 0;
        case 0x9d8: // takes one parameter, does nothing
            CollectParameters(1);
            return 0;
        case 0x9d9: // clear the vehicle target of the current player ped (no parameters)
            ClearVehicleTarget((CEntity*)FindPlayerPed(-1));
            return 0;
        case 0x9da: { // condition: a type 8 pickup within 0.5 of (x, y, z)
            CollectParameters(3);
            pos.x = gScriptParams[0].fParam;
            pos.y = gScriptParams[1].fParam;
            pos.z = gScriptParams[2].fParam;
            result = false;
            for (unsigned i = 0; i < 620 && !result; ++i) {
                if (gPickups[i].m_nPickupType == 8) {
                    CVector d;
                    d = gPickups[i].GetPosn() - pos;
                    if (d.Magnitude() < 0.5f)
                        result = true;
                }
            }
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x9db: // 0x59f0e0 (two bytes, a width scaled from 640)
            CollectParameters(3);
            Func_59f0e0_9db((unsigned char)gScriptParams[0].iParam, (unsigned char)gScriptParams[1].iParam,
                            (unsigned short)(int)(gScreenW / 640.0 * (unsigned short)gScriptParams[2].iParam));
            return 0;
        case 0x9dd: { // remove followers of the player's group beyond (count - record +0x43 - param) (original: when > 0)
            CollectParameters(1);
            int idx = ((CPed*)FindPlayerPed(-1))->m_playerData->m_nPlayerGroup;
            CPlayerPedData* rec = ((CPed*)FindPlayerPed(-1))->m_playerData;
            int n = gPedGroups[idx].membership.CountFollowers() - rec->m_nScriptLimitToGangSize - gScriptParams[0].iParam;
            if (n > 0)
                gPedGroups[idx].membership.RemoveFollowers_616ce0(n);
            return 0;
        }
        case 0x9de: { // condition: ped has task 0x2bd or 0x2bc, and not task 0x320
            CollectParameters(1);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            result = false;
            if (ped->GetIntelligence()->GetTaskManager()->FindActiveTaskByType(0x2bd) ||
                ped->GetIntelligence()->GetTaskManager()->FindActiveTaskByType(0x2bc)) {
                if (!ped->GetIntelligence()->GetTaskManager()->FindActiveTaskByType(0x320))
                    result = true;
            }
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x9e0: { // vehicle (param 4) 0x445170 at position (x, y, z), heading param 3
            CollectParameters(5);
            pos.x = gScriptParams[0].fParam;
            pos.y = gScriptParams[1].fParam;
            pos.z = gScriptParams[2].fParam;
            SetUpSkip(pos, gScriptParams[3].fParam, 0, gVehiclePool->GetAtRef(gScriptParams[4].iParam),0);
            return 0;
        }
        case 0x9e1: // model (param) info +0x4a record of 0xcacafc (0xe0 each)
            CollectParameters(1);
            gScriptParams[0].iParam = gHandlingMgr.m_aVehicleHandling[*(unsigned char*)&((CVehicleModelInfo*)gModelInfos[gScriptParams[0].iParam])->m_nHandlingId].m_nMonetaryValue;
            StoreParameters(1);
            return 0;
        case 0x9e2: { // create car generator with a number plate (12 params, plate label '_' -> ' '); stores its index
            CollectParameters(12);
            float x = gScriptParams[0].fParam, y = gScriptParams[1].fParam, z = gScriptParams[2].fParam;
            if (z > -100.0)
                z += 0.014999999664723873;
            int g = AddCarGenerator(x, y, z, gScriptParams[3].fParam, gScriptParams[4].iParam, (short)gScriptParams[5].iParam,
                                      (short)gScriptParams[6].iParam, (unsigned char)gScriptParams[7].iParam, (unsigned char)gScriptParams[8].iParam,
                                      (unsigned char)gScriptParams[9].iParam, (unsigned short)gScriptParams[10].iParam,
                                      (unsigned short)gScriptParams[11].iParam, 0, 1);
            char plate[10];
            ReadTextLabel(plate, 9);
            for (int i = 0; i < 8; i++)
                if (plate[i] == '_' || plate[i] == 0)
                    plate[i] = ' ';
            plate[8] = 0;
            gSpecialPlateHandler.Add(g, plate);
            gScriptParams[0].iParam = g;
            StoreParameters(1);
            return 0;
        }
        case 0x9e3: // condition: vehicle +0x5b8 bit 6
            CollectParameters(1);
            UpdateCompareFlag((unsigned char)((CTrain*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->field_5b8 >> 6 & 1); // FIND_TRAIN_DIRECTION
            return 0;
        case 0x9e4: // flag 0x9435be = (param == 0)
            CollectParameters(1);
            g_9435be = gScriptParams[0].iParam == 0;
            return 0;
        case 0x9e5: { // light at (x, y, z), colour (r, g, b) 0-255, radius param 6
            CollectParameters(7);
            pos.x = gScriptParams[0].fParam;
            pos.y = gScriptParams[1].fParam;
            pos.z = gScriptParams[2].fParam;
            AddLight(0, pos, CVector(0.0f, 0.0f, 0.0f), gScriptParams[6].fParam, (float)((double)gScriptParams[3].iParam / 255.0),
                         (float)((double)gScriptParams[4].iParam / 255.0), (float)((double)gScriptParams[5].iParam / 255.0), 0, 1, 0);
            return 0;
        }
        case 0x9e6: // 0x441cc0 (param != 0)
            CollectParameters(1);
            EnableBurglaryHouses(gScriptParams[0].iParam != 0);
            return 0;
        case 0x9e7: // condition: pad (param) +0x10e bit 5 clear
            CollectParameters(1);
            result = ~((*(unsigned char*)&CPad::GetPad(gScriptParams[0].iParam)->DisablePlayerControls) >> 5) & 1;
            UpdateCompareFlag(result);
            return 0;
        case 0x9e8: // ped (handle) byte +0x2f
            CollectParameters(1);
            gScriptParams[0].iParam = gPedPool->GetAtRef(gScriptParams[0].iParam)->m_areaCode;
            StoreParameters(1);
            return 0;
        case 0x9e9: // vehicle 0x6d1c20 (1)
            CollectParameters(1);
            ((CAutomobile*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->NitrousControl(1);
            return 0;
        case 0x9eb: { // player (index): param 1 set = goggles task (if +0x4fc is set and no primary task +0x10), else 0x6023d0
            CollectParameters(2);
            CPed* ped = (CPed*)gPlayerInfos[gScriptParams[0].iParam].m_ped;
            if (gScriptParams[1].iParam) {
                if (ped->m_pGogglesObject && !ped->GetIntelligence()->m_TaskMgr.primary[3]) {
                    CTask* task = new CTaskComplexUseGoggles();
                    ped->GetIntelligence()->GetTaskManager()->SetTask(task, 3, 0);
                    CPlayerPedData* rec = ped->m_playerData;
                    if (rec)
                        rec->m_bDontAllowWeaponChange = 1;
                }
            } else {
                ped->TakeOffGoggles();
            }
            return 0;
        }
        case 0x9ec: // flag 0xbfc061 = (param != 0)
            CollectParameters(1);
            gAllowScriptedFixedCameraCollision = gScriptParams[0].iParam != 0;
            return 0;
        case 0x9ed: { // condition: ped 0x5fd2b0 (other ped, 0)
            CollectParameters(2);
            CPed* a = gPedPool->GetAtRef(gScriptParams[0].iParam);
            CPed* b = gPedPool->GetAtRef(gScriptParams[1].iParam);
            result = a->OurPedCanSeeThisEntity((CEntity*)b, false);
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x9ee: // byte 0xc354d3 = param
            CollectParameters(1);
            gHudForceDisplayWithCounters = (char)gScriptParams[0].iParam;
            return 0;
        case 0x9ef: // 0xbfd17c = param 0, 0xbfd180..88 = params 1..3 (floats)
            CollectParameters(4);
            gCamera.m_VehicleTweaks[4].m_ModelId = gScriptParams[0].iParam;
            gCamera.m_VehicleTweaks[4].m_LenMod = gScriptParams[1].fParam;
            gCamera.m_VehicleTweaks[4].m_TargetZMod = gScriptParams[2].fParam;
            gCamera.m_VehicleTweaks[4].m_PitchMod = gScriptParams[3].fParam;
            return 0;
        case 0x9f0: // reset: 0xbfd17c = -1, 0xbfd180..88 = 1, 1, 0
            gCamera.m_VehicleTweaks[4].m_ModelId = -1;
            gCamera.m_VehicleTweaks[4].m_LenMod = 1.0f;
            gCamera.m_VehicleTweaks[4].m_TargetZMod = 1.0f;
            gCamera.m_VehicleTweaks[4].m_PitchMod = 0.0f;
            return 0;
        case 0x9f1: // audio 0x513520 (sound param 1, ped handle param 0)
            CollectParameters(2);
            AudioEngine.ReportMissionAudioEventAtPed((unsigned short)gScriptParams[1].iParam, gPedPool->GetAtRef(gScriptParams[0].iParam));
            return 0;
        case 0x9f2: { // condition: decision maker (handle, type 7) index < 20 with its slot used
            CollectParameters(1);
            result = false;
            unsigned i = GetActualScriptThingIndex(gScriptParams[0].iParam, 7);
            if (i <= 0x13) {
                GetDecisionMakers();
                if (g_c97e64[i])
                    result = true;
            }
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x9f4: // ped (handle) +0x478 bit 15 = param 1 != 0
            CollectParameters(2);
            {
                CPed* p = gPedPool->GetAtRef(gScriptParams[0].iParam);
                unsigned flag = (gScriptParams[1].iParam != 0) << 15;
                p->m_nFourthPedFlags ^= (flag ^ p->m_nFourthPedFlags) & 0x8000;
            }
            return 0;
        case 0x9f5: // param ? 0x4eed40 : 0x4eed50
            CollectParameters(1);
            if (gScriptParams[0].iParam)
                DisableAllPedSpeech();
            else
                EnableAllPedSpeech();
            return 0;
        case 0x9f6: // ped (handle) +0x478 bit 17 = param 1 != 0
            CollectParameters(2);
            {
                CPed* p = gPedPool->GetAtRef(gScriptParams[0].iParam);
                unsigned flag = (gScriptParams[1].iParam != 0) << 17;
                p->m_nFourthPedFlags ^= (flag ^ p->m_nFourthPedFlags) & 0x20000;
            }
            return 0;
        case 0x9f7: { // audio 0x513550 (word param 1, vehicle (handle))
            CollectParameters(2);
            CVehicle* veh = gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            AudioEngine.ReportMissionAudioEventAtVehicle((unsigned short)gScriptParams[1].iParam, veh);
            return 0;
        }
        case 0x9f8: // 0x4456e0 (1)
            Func_4456e0(1);
            return 0;
        case 0x9fa: // condition: pad 0 +0x117 == 1
            result = CPad::GetPad(0)->JustOutOfFrontEnd == 1;
            UpdateCompareFlag(result);
            return 0;
        case 0x9fb: // get current language
            gScriptParams[0].iParam = gMenu.m_PrefsLanguage;
            StoreParameters(1);
            return 0;
        case 0x9fc: { // condition: virtual call +0x34 (arg 0) of the object (handle)
            CollectParameters(1);
            CObject* o = (CObject*)gObjectPool->GetAtRef(gScriptParams[0].iParam);
            result = o->TestCollision(0);
            UpdateCompareFlag(result); // vtable slot 13
            return 0;
        }
        case 0x9fd: { // param 0 = (int)length 0x737a70 of the text label's text
            char label[10];
            ReadTextLabel(label, 8);
            char* text = gText.Get(label);
            gScriptParams[0].iParam = (int)FontGetStringWidth(text, true, true);
            StoreParameters(1);
            return 0;
        }
        case 0x9fe: { // vehicle (handle) kind 0 with handling flag 0x20000: +0x86c = 0
            CollectParameters(1);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            if ((v->m_nHandlingFlags & 0x20000) && v->m_nVehicleType == 0)
                ((CAutomobile*)v)->m_wMiscComponentAngle = 0; // type 0 = automobile
            return 0;
        }
        case 0x9ff: { // 0x465120 (3 floats)
            CollectParameters(3);
            float* f = &gScriptParams[0].fParam;
            pos.x = f[0];
            pos.y = f[1];
            pos.z = f[2];
            Func_465120(pos);
            return 0;
        }
        case 0xa01: { // condition: 0x4cfb10 (param)
            CollectParameters(1);
            result = false;
            if (IsModelOfType(gScriptParams[0].iParam))
                result = true;
            UpdateCompareFlag(result);
            return 0;
        }
        case 0xa02: { // the search light GetActualScriptThingIndex(handle, 2): m_bEnableShadow (0xb0c6c2) = param 1
            CollectParameters(2);
            int i = GetActualScriptThingIndex(gScriptParams[0].iParam, 2);
            if (i >= 0)
                ScriptSearchLightArray[i].m_bEnableShadow = (unsigned char)gScriptParams[1].iParam;
            return 0;
        }
        case 0xa03: // condition: 0x446950
            result = false;
            if ((char)GangWarFightingGoingOn())
                result = true;
            UpdateCompareFlag(result);
            return 0;
        case 0xa06: // condition: 0x7075a0 (vehicle)
            CollectParameters(1);
            result = IsNextStationAllowed((CTrain*)gVehiclePool->GetAtRef(gScriptParams[0].iParam));
            UpdateCompareFlag(result);
            return 0;
        case 0xa07: // vehicle (handle) 0x707630
            CollectParameters(1);
            SkipToNextAllowedStation((CTrain*)gVehiclePool->GetAtRef(gScriptParams[0].iParam));
            return 0;
        case 0xa08: { // param 0 = (int)length 0x737a70 of the text label's text with param 0 inserted (0x6cb9c0)
            char label[10];
            char buf[256];
            ReadTextLabel(label, 8);
            char* text = gText.Get(label);
            CollectParameters(1);
            InsertNumbers(text, gScriptParams[0].iParam, -1, -1, -1, -1, -1, buf);
            gScriptParams[0].iParam = (int)FontGetStringWidth(buf, true, true);
            StoreParameters(1);
            return 0;
        }
        case 0xa09: { // ped (handle): param 1 ? 0x60bca0(0) : 0x60bcb0
            CollectParameters(2);
            CPed* p = gPedPool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam) {
                if (p)
                    p->DisableAllSpeech(0);
            } else if (p) {
                p->EnableAllSpeech();
            }
            return 0;
        }
        case 0xa0a: { // object (handle) +0x140 bit 24 = param 1
            CollectParameters(2);
            CObject* o = (CObject*)gObjectPool->GetAtRef(gScriptParams[0].iParam);
            unsigned flag = (unsigned)gScriptParams[1].iParam << 24;
            o->m_objectFlags ^= (o->m_objectFlags ^ flag) & 0x1000000;
            return 0;
        }
        case 0xa0b: { // load scene at (x, y, z) facing heading (degrees), with the streaming timer disabled
            CollectParameters(4);
            pos.x = gScriptParams[0].fParam;
            pos.y = gScriptParams[1].fParam;
            pos.z = gScriptParams[2].fParam;
            float h = gScriptParams[3].fParam;
            StreamingDisableTimer();
            h = (float)(h * PI / 180.0);
            RequestObjectsInDirection(&pos, h, 0x20);
            StreamingLoadScene(&pos.x);
            StreamingEnableTimer();
            return 0;
        }
        case 0xa0c: // condition: player (index) ped intelligence 0x61d4b0 non-null
            CollectParameters(1);
            result = gPlayerInfos[gScriptParams[0].iParam].m_ped->m_intelligence->GetTaskJetPack() != 0;
            UpdateCompareFlag(result);
            return 0;
        case 0xa0e: // 0x6cc760 (param - 1)
            CollectParameters(1);
            Func_6cc760(gScriptParams[0].iParam - 1);
            return 0;
        case 0xa0f: // condition: menu 0x587940
            result = gMenu.Func_587940();
            UpdateCompareFlag(result);
            return 0;
        case 0xa10: // increment stat (param 0) by param 1 (int)
            CollectParameters(2);
            IncrementStat((unsigned short)gScriptParams[0].iParam, (float)gScriptParams[1].iParam);
            return 0;
        case 0xa11: { // vehicle (handle) +0x436 = param 1, +0x437 = param 2 (bytes)
            CollectParameters(3);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            v->m_nTertiaryColor = (unsigned char)gScriptParams[1].iParam;
            v->m_nQuaternaryColor = (unsigned char)gScriptParams[2].iParam;
            return 0;
        }
        case 0xa12: { // params 0, 1 = vehicle (handle) bytes +0x436, +0x437
            CollectParameters(1);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            gScriptParams[0].iParam = v->m_nTertiaryColor;
            gScriptParams[1].iParam = v->m_nQuaternaryColor;
            StoreParameters(2);
            return 0;
        }
        case 0xa13: // population around the player (0x633fc0)
            CreatePopulationAround();
            return 0;
        case 0xa14: // byte 0x9e3a75 = param != 0; 0x44bb30(!it)
            CollectParameters(1);
            gNoResprays = gScriptParams[0].iParam != 0;
            Func_44bb30(!gNoResprays);
            return 0;
        case 0xa15: { // condition: vehicle +0x42f bit 0 (cleared by the test)
            CollectParameters(1);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            char c = v->m_vehicleLowerFlagBytes[3];
            result = false;
            if (c & 1) {
                c &= 0xfe;
                result = true;
                v->m_vehicleLowerFlagBytes[3] = c;
            }
            UpdateCompareFlag(result);
            return 0;
        }
        case 0xa16: { // audio 0x5134d0 (byte param 0 - 1, vehicle (param 1))
            CollectParameters(2);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[1].iParam);
            AudioEngine.AttachMissionAudioToObject((unsigned char)(gScriptParams[0].iParam - 1), v);
            return 0;
        }
        case 0xa17: { // car generator (index) +0xd bit 3 = param 1 != 0
            CollectParameters(2);
            CCarGenerator* g = Func_47f420((unsigned short)gScriptParams[0].iParam);
            g->Func_47f400(gScriptParams[1].iParam != 0);
            return 0;
        }
        case 0xa18: { // 0x43ce10 (three labels, three negated params)
            char a[8], b[8], c[8];
            ReadTextLabel(a, 8);
            ReadTextLabel(b, 8);
            ReadTextLabel(c, 8);
            CollectParameters(3);
            SetUpConversationNode(a, b, c, -gScriptParams[0].iParam, -gScriptParams[1].iParam, -gScriptParams[2].iParam);
            return 0;
        }
        case 0xa19: { // 0x594c80 (text of a key, 1)
            char key[8];
            ReadTextLabel(key, 8);
            char* text = gText.Get(key);
            SetZoneName(text, 1);
            return 0;
        }
        case 0xa1a: // named-anim task as a secondary task (0x475930)
            PlayAnimScriptCommand(command);
            return 0;
        case 0xa1b: { // condition: 0x554450 between the vehicles of two peds (sic: with a ped as this/argument when one is not in a vehicle)
            CollectParameters(2);
            CPed* a = gPedPool->GetAtRef(gScriptParams[0].iParam);
            CPed* b = gPedPool->GetAtRef(gScriptParams[1].iParam);
            CVehicle* vb = 0;
            result = false;
            if (a->m_nPedFlags & 0x100)
                va = a->m_pVehicle;
            if (b->m_nPedFlags & 0x100)
                vb = b->m_pVehicle;
            if (va && vb) {
                if (va->HasCollidedWith(vb) || vb->HasCollidedWith(va))
                    result = true;
            } else if (va) {
                if (b->HasCollidedWith(va))
                    result = true;
            } else if (vb) {
                if (a->HasCollidedWith(vb))
                    result = true;
            } else if (a->HasCollidedWith(b)) {
                result = true;
            }
            UpdateCompareFlag(result);
            return 0;
        }
        case 0xa1c: { // vehicle (handle) +0x138: param 1 ? 0x5015d0 : 0x5015c0
            CollectParameters(2);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam)
                v->GetVehicleAudio().EnableHelicoptor();
            else
                v->GetVehicleAudio().DisableHelicoptor();
            return 0;
        }
        case 0xa1d: { // ped (param 0) task: signal at ped (param 1)
            CollectParameters(2);
            int ped = gScriptParams[0].iParam;
            CPed* other = gPedPool->GetAtRef(gScriptParams[1].iParam);
            CTask* t = new CTaskComplexSignalAtPed(other, -1, 0);
            GivePedScriptedTask(ped, t, command);
            return 0;
        }
        case 0xa1e: // 0xd16229 = 1, flag 0xcdb1fe = param != 0
            CollectParameters(1);
            gTakePhoto = 1;
            gPhotoFlag = gScriptParams[0].iParam != 0;
            return 0;
        case 0xa1f: // increment stat (param 0) by param 1 (float)
            CollectParameters(2);
            IncrementStat((unsigned short)gScriptParams[0].iParam, gScriptParams[1].fParam);
            return 0;
        case 0xa20: // player (param 0) ped 0x629740 (param 1 != 0)
            CollectParameters(2);
            ((CPed*)FindPlayerPed(gScriptParams[0].iParam))->ForceGroupToAlwaysFollow(gScriptParams[1].iParam != 0);
            return 0;
        case 0xa21: { // vehicle (handle) +0x42f bit 1 = param 1 (bit 0)
            CollectParameters(2);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            unsigned char flag = (unsigned)gScriptParams[1].iParam << 1;
            v->m_vehicleLowerFlagBytes[3] ^= (flag ^ v->m_vehicleLowerFlagBytes[3]) & 2;
            return 0;
        }
        case 0xa22: { // vehicle (param 1) byte +0x434 (param 2 == 1) or +0x435 = 0x59f330 (param 0, param 3)
            CollectParameters(4);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[1].iParam);
            unsigned char r = Func_59f330_a22((unsigned char)gScriptParams[0].iParam, (unsigned char)gScriptParams[3].iParam);
            if (gScriptParams[2].iParam == 1)
                v->m_nPrimaryColor = r;
            else
                v->m_nSecondaryColor = r;
            return 0;
        }
        case 0xa23: // 0x59eca0 (three bytes)
            CollectParameters(3);
            Func_59eca0((unsigned char)gScriptParams[0].iParam, (unsigned char)gScriptParams[1].iParam, (unsigned char)gScriptParams[2].iParam);
            return 0;
        case 0xa24: // byte 0xd13785 = param != 0
            CollectParameters(1);
            gMilitaryZonesDisabled = gScriptParams[0].iParam != 0;
            return 0;
        case 0xa25: { // active camera record: floats +0xac, +0xbc = params; then 0x530790 / 0x5321c0 at the player's position
            CollectParameters(2);
            float* f = &gScriptParams[0].fParam;
            gCamera.m_cams[gCamera.m_nActiveCam].m_fVerticalAngle = f[0];
            gCamera.m_cams[gCamera.m_nActiveCam].m_fHorizontalAngle = f[1];
            if (gCamera.m_cams[gCamera.m_nActiveCam].GetMode() == 4) {
                CPed* p = (CPed*)FindPlayerPed(-1);
                CVector* pos = p->m_matrix ? &p->m_matrix->pos : (CVector*)&p->m_placement;
                gCamera.m_cams[gCamera.m_nActiveCam].Process_FollowPed_SA(pos, 0.0f, 0.0f, 0.0f, true);
            } else if (FindPlayerVehicle(-1, false)) {
                if (gCamera.m_cams[gCamera.m_nActiveCam].GetMode() == 0x12 || gCamera.m_cams[gCamera.m_nActiveCam].GetMode() == 0x16 || gCamera.m_cams[gCamera.m_nActiveCam].GetMode() == 3) {
                    CVehicle* p = FindPlayerVehicle(-1, false);
                    CVector* pos = p->m_matrix ? &p->m_matrix->pos : (CVector*)&p->m_placement;
                    gCamera.m_cams[gCamera.m_nActiveCam].Process_FollowCar_SA(pos, 0.0f, 0.0f, 0.0f, true);
                }
            }
            return 0;
        }
        case 0xa26: // audio 0x514110 (0x56f630)
            AudioEngine.RetuneRadio(Func_56f630());
            return 0;
        case 0xa27: // ped (handle) +0x478 bit 19 = param 1 != 0
            CollectParameters(2);
            {
                CPed* p = gPedPool->GetAtRef(gScriptParams[0].iParam);
                unsigned flag = (gScriptParams[1].iParam != 0) << 19;
                p->m_nFourthPedFlags ^= (flag ^ p->m_nFourthPedFlags) & 0x80000;
            }
            return 0;
        default:
            return -1; // every other command: the original's out-of-range tail
    }
}

static inline CVector* EntityPos_b3(CPhysical* e) {                                           // matrix position or the placement's
    CPlaceable* p = (CPlaceable*)e;
    return p->m_matrix ? &p->m_matrix->pos : (CVector*)&p->m_placement;
}
static inline float GroundZ_b3(float x, float y, float z) { return z <= -100.0 ? FindGroundZFor2DCoord(x, y) : z; }
// 0x481870
void CCarGenerator::SwitchOnWithCount(unsigned short newCount) {
    SwitchOn();
    count = newCount;
}

// Only for the duration of a call. Keep the temporary in the full expression.
static inline CVector* VectorArg(CVector&& v) { return &v; }

// 0x481890
char CRunningScript::ProcessCommands300To399(int command) {
    bool result;
    float x, y, z, angle;
    CVector pos;
    char label[10];
    switch (command) {
        case 0x137: // condition: vehicle (handle) model == param 1
            CollectParameters(2);
            if (((CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->m_modelIndex == gScriptParams[1].iParam)
                result = true;
            else
                result = false;
            UpdateCompareFlag(result);
            return 0;
        case 0x14b: { // create car generator (x, y, z, angle, model, colours, force, alarm, lock, delays) -> index
            CollectParameters(12);
            x = gScriptParams[0].fParam;
            y = gScriptParams[1].fParam;
            z = gScriptParams[2].fParam;
            if (z > -100.0)
                z = (float)(z + 0.014999999664723873);
            gScriptParams[0].iParam = AddCarGenerator(x, y, z, gScriptParams[3].fParam, gScriptParams[4].iParam,
                                                  (unsigned short)gScriptParams[5].iParam, (unsigned short)gScriptParams[6].iParam,
                                                  (unsigned char)gScriptParams[7].iParam, (unsigned char)gScriptParams[8].iParam,
                                                  (unsigned char)gScriptParams[9].iParam, (unsigned short)gScriptParams[10].iParam,
                                                  (unsigned short)gScriptParams[11].iParam, 0, 1);
            StoreParameters(1);
            return 0;
        }
        case 0x14c: { // switch car generator (index, count: 0 off, > 100 unlimited)
            CollectParameters(2);
            CCarGenerator* g = &gCarGenerators[(unsigned short)gScriptParams[0].iParam];
            if (gScriptParams[1].iParam == 0) {
                g->Func_6f40a0();
                return 0;
            }
            if (gScriptParams[1].iParam > 100) {
                g->SwitchOn();
                return 0;
            }
            unsigned short cnt = (unsigned short)gScriptParams[1].iParam;
            g->SwitchOn();
            g->count = cnt;
            return 0;
        }
        case 0x14e: { // on-screen timer (variable, direction param) without a label via 0xc0fd80 0x4505c0
            unsigned short var = GetIndexOfGlobalVariable();
            CollectParameters(1);
            if (gScriptParams[0].iParam != 0) { // two calls in the original (no merged argument)
                gOnscreenTimer.AddClock(var, 0, 1);
                return 0;
            }
            gOnscreenTimer.AddClock(var, 0, 0);
            return 0;
        }
        case 0x14f: // 0xc0fd80 0x4506e0 (timer variable)
            gOnscreenTimer.ClearClock(GetIndexOfGlobalVariable());
            return 0;
        case 0x151: { // 0xc0fd80 0x450700 (counter variable)
            unsigned short var = GetIndexOfGlobalVariable();
            gOnscreenTimer.ClearCounter(var);
            return 0;
        }
        case 0x154: { // condition: char (or its car) at the position of the nav zone with that name (ped, label)
            CollectParameters(1);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            ReadTextLabel(label, 8);
            CZoneName name;
            name.words[0] = 0;
            name.words[1] = 0;
            strcpy(name.text, label); // sic: Steam copies through the terminator without checking the eight-byte limit
            ped->IsPlayer(); // result unused, as in the original
            if ((ped->m_nPedFlags & 0x100) && ped->m_pVehicle)
                pos = *PLACEABLE_POS(ped->m_pVehicle);
            else
                pos = *PLACEABLE_POS(ped);
            result = Func_586790(&pos, name, 0) != 0;
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x158: { // camera 0x518f70 on a vehicle (handle, mode, param 2)
            CollectParameters(3);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            if (v)
                gCamera.TakeControl((CPhysical*)v, (unsigned short)gScriptParams[1].iParam, (unsigned short)gScriptParams[2].iParam, 1);
            return 0;
        }
        case 0x159: { // camera 0x518f70 on a char (handle; the player: entity 0), mode, param 2
            CollectParameters(3);
            CPed* p = gPedPool->GetAtRef(gScriptParams[0].iParam);
            if (p) {
                if (p->IsPlayer())
                    gCamera.TakeControl(0, (unsigned short)gScriptParams[1].iParam, (unsigned short)gScriptParams[2].iParam, 1);
                else
                    gCamera.TakeControl((CPhysical*)p, (unsigned short)gScriptParams[1].iParam, (unsigned short)gScriptParams[2].iParam, 1);
            }
            return 0;
        }
        case 0x15a: // restore camera
            gCamera.Restore();
            return 0;
        case 0x15b: // pad (param 0) shake (duration, frequency)
            CollectParameters(3);
            CPad::GetPad(gScriptParams[0].iParam)->StartShake((unsigned short)gScriptParams[1].iParam, (unsigned char)gScriptParams[2].iParam, 0);
            return 0;
        case 0x15d: // 0xc0fd58 = float param
            CollectParameters(1);
            gTimeScale = gScriptParams[0].fParam;
            return 0;
        case 0x15f: { // set fixed camera position (pos, rotation)
            CollectParameters(6);
            gCamera.SetCamPositionForFixedMode(
                VectorArg(CVector(gScriptParams[0].fParam, gScriptParams[1].fParam, gScriptParams[2].fParam)),
                VectorArg(CVector(gScriptParams[3].fParam, gScriptParams[4].fParam, gScriptParams[5].fParam)));
            return 0;
        }
        case 0x160: { // point camera at point (x, y, z, mode)
            CollectParameters(4);
            x = gScriptParams[0].fParam;
            y = gScriptParams[1].fParam;
            z = gScriptParams[2].fParam;
            if (z <= -100.0)
                z = FindGroundZFor2DCoord(x, y);
            gCamera.TakeControlNoEntity(VectorArg(CVector(x, y, z)), (short)gScriptParams[3].iParam, 1);
            return 0;
        }
        case 0x161: // blip for a char (handle, colour, display) -> blip
            CollectParameters(3);
            GetActualBlipArrayIndex(PeekIntParam());
            gScriptParams[0].iParam = SetEntityBlip(1, gScriptParams[0].iParam, gScriptParams[1].iParam, gScriptParams[2].iParam, name);
            StoreParameters(1);
            return 0;
        case 0x162: // commands that do nothing (one shared body in the original, case label 0x4818ed)
        case 0x166:
        case 0x181:
        case 0x189:
            return 0;
        case 0x164: // remove blip
            CollectParameters(1);
            ClearBlipByHandle(gScriptParams[0].iParam);
            return 0;
        case 0x165: // 0x5a0c80 (param 0, param 1)
            CollectParameters(2);
            ChangeBlipColour(gScriptParams[0].iParam, gScriptParams[1].iParam);
            return 0;
        case 0x167: { // blip at (x, y, z; z <= -100 = ground) (colour, display) -> blip
            CollectParameters(5);
            x = gScriptParams[0].fParam;
            y = gScriptParams[1].fParam;
            z = gScriptParams[2].fParam;
            if (z <= -100.0)
                z = FindGroundZFor2DCoord(x, y);
            GetActualBlipArrayIndex(PeekIntParam());
            gScriptParams[0].iParam = SetCoordBlip(4, CVector(x, y, z), gScriptParams[3].iParam, gScriptParams[4].iParam, name);
            StoreParameters(1);
            return 0;
        }
        case 0x168: // 0x5a0ea0 (blip, scale)
            CollectParameters(2);
            ChangeBlipScale(gScriptParams[0].iParam, gScriptParams[1].iParam);
            return 0;
        case 0x169: // set fading colour (r, g, b)
            CollectParameters(3);
            gCamera.SetFadeColour((char)gScriptParams[0].iParam, (char)gScriptParams[1].iParam, (char)gScriptParams[2].iParam);
            return 0;
        case 0x16a: // do fade (ms, in / out)
            CollectParameters(2);
            gCamera.Fade((float)(gScriptParams[0].iParam / 1000.0), (short)gScriptParams[1].iParam);
            if (gScriptParams[1].iParam == 1) {
                if (missionCleanup)
                    gFadeInAfterMission = 0;
            } else if (missionCleanup) {
                gFadeInAfterMission = 1;
            }
            return 0;
        case 0x16b: // is fading
            result = gCamera.GetFading() != 0;
            UpdateCompareFlag(result);
            return 0;
        case 0x16c: { // add restart point (x, y, z, heading, area): list A
            CollectParameters(5);
            x = gScriptParams[0].fParam;
            y = gScriptParams[1].fParam;
            z = gScriptParams[2].fParam;
            angle = gScriptParams[3].fParam;
            int area = gScriptParams[4].iParam;
            if (z <= -100.0)
                z = FindGroundZFor2DCoord(x, y);
            AddToListA(VectorArg(CVector(x, y, z)), angle, area);
            return 0;
        }
        case 0x16d: { // add restart point (x, y, z, heading, area): list B
            CollectParameters(5);
            x = gScriptParams[0].fParam;
            y = gScriptParams[1].fParam;
            z = gScriptParams[2].fParam;
            angle = gScriptParams[3].fParam;
            int area = gScriptParams[4].iParam;
            if (z <= -100.0)
                z = FindGroundZFor2DCoord(x, y);
            AddToListB(VectorArg(CVector(x, y, z)), angle, area);
            return 0;
        }
        case 0x16e: { // influence position (x, y, z; z <= -100 = ground; radius)
            CollectParameters(4);
            x = gScriptParams[0].fParam;
            y = gScriptParams[1].fParam;
            z = gScriptParams[2].fParam;
            float radius = gScriptParams[3].fParam;
            if (z <= -100.0)
                z = FindGroundZFor2DCoord(x, y);
            SetInfluencePosition(VectorArg(CVector(x, y, z)), radius);
            return 0;
        }
        case 0x16f: { // shadow (kind, x, y, z, angle, size, intensity, r, g, b)
            CollectParameters(10);
            pos.x = gScriptParams[1].fParam;
            pos.y = gScriptParams[2].fParam;
            pos.z = gScriptParams[3].fParam;
            float c, s;
            if (gScriptParams[4].fParam == 0.0f) {
                c = gScriptParams[5].fParam;
                s = 0.0f;
            } else {
                c = cosf(gScriptParams[4].fParam) * gScriptParams[5].fParam;
                s = sinf(gScriptParams[4].fParam) * gScriptParams[5].fParam;
            }
            StoreShadowToBeRenderedKind((unsigned char)gScriptParams[0].iParam, &pos, -s, c, c, s, (short)gScriptParams[6].iParam,
                        (unsigned char)gScriptParams[7].iParam, (unsigned char)gScriptParams[8].iParam, (unsigned char)gScriptParams[9].iParam);
            return 0;
        }
        case 0x172: { // heading of a char (or its car) in degrees -> float
            CollectParameters(1);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            float d;
            if ((ped->m_nPedFlags & 0x100) && ped->m_pVehicle)
                d = (float)(ped->m_pVehicle->GetHeading() * 180.0 / PI);
            else
                d = (float)(ped->GetHeading() * 180.0 / PI);
            if (d < 0.0f)
                d += 360.0;
            if (d > 360.0f)
                d -= 360.0;
            memcpy(gScriptParams, &d, sizeof(d));
            StoreParameters(1);
            return 0;
        }
        case 0x173: { // set char heading (ped, degrees)
            CollectParameters(2);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            float a = gScriptParams[1].fParam;
            if (a < 0.0f)
                a += 360.0;
            if (a > 360.0f)
                a -= 360.0;
            if (!(ped->m_nPedFlags & 0x100) || !ped->m_pVehicle) {
                float r = (float)(a * PI / 180.0);
                ped->m_fCurrentRotation = r;
                ped->m_fAimingRotation = r;
                ped->SetHeading(r);
                ped->UpdateRW();
            }
            return 0;
        }
        case 0x174: { // get car heading -> degrees
            CollectParameters(1);
            float d = (float)(((CPlaceable*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->GetHeading() * 180.0 / PI);
            if (d < 0.0f)
                d += 360.0;
            if (d > 360.0f)
                d -= 360.0;
            memcpy(gScriptParams, &d, sizeof(d));
            StoreParameters(1);
            return 0;
        }
        case 0x175: { // set car heading (car, degrees)
            CollectParameters(2);
            CVehicle* veh = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            float d = gScriptParams[1].fParam;
            if (d < 0.0f)
                d += 360.0;
            if (d > 360.0f)
                d -= 360.0;
            ((CPlaceable*)veh)->SetHeading((float)(d * PI / 180.0));
            ((CEntity*)veh)->UpdateRW();
            return 0;
        }
        case 0x176: { // get object heading -> degrees
            CollectParameters(1);
            float d = (float)(((CPlaceable*)gObjectPool->GetAtRef(gScriptParams[0].iParam))->GetHeading() * 180.0 / PI);
            if (d < 0.0f)
                d += 360.0;
            if (d > 360.0f)
                d -= 360.0;
            memcpy(gScriptParams, &d, sizeof(d));
            StoreParameters(1);
            return 0;
        }
        case 0x177: { // set object heading (object, degrees), taken out of the world meanwhile
            CollectParameters(2);
            CObject* obj = (CObject*)gObjectPool->GetAtRef(gScriptParams[0].iParam);
            WorldRemove((CEntity*)obj);
            float d = gScriptParams[1].fParam;
            if (d < 0.0f)
                d += 360.0;
            if (d > 360.0f)
                d -= 360.0;
            ((CPlaceable*)obj)->SetHeading((float)(d * PI / 180.0));
            ((CEntity*)obj)->UpdateRW();
            ((CEntity*)obj)->UpdateRwFrame();
            WorldAdd((CEntity*)obj);
            return 0;
        }
        case 0x179: { // condition: char (or its car) has collided with object (ped, object)
            CollectParameters(2);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            CObject* obj = (CObject*)gObjectPool->GetAtRef(gScriptParams[1].iParam);
            result = false;
            if ((ped->m_nPedFlags & 0x100) && ped->m_pVehicle) {
                if (ped->m_pVehicle->HasCollidedWith(obj))
                    result = true;
            } else if (ped->HasCollidedWith(obj)) {
                result = true;
            }
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x17b: // 0x5fb360 on a char (ped, a, b)
            CollectParameters(3);
            gPedPool->GetAtRef(gScriptParams[0].iParam)->SetAmmo(gScriptParams[1].iParam, gScriptParams[2].iParam);
            return 0;
        case 0x180: // set on-mission flag variable (a global variable's offset, read inline)
            ip++;
            {
                unsigned short offset = *(unsigned short*)ip;
                ip += 2;
                gOnAMissionFlag = offset;
            }
            return 0;
        case 0x184: // condition: char (handle) health (+0x540) > param 1
            CollectParameters(2);
            if (gPedPool->GetAtRef(gScriptParams[0].iParam)->m_fHealth > gScriptParams[1].iParam)
                result = true;
            else
                result = false;
            UpdateCompareFlag(result);
            return 0;
        case 0x185: // condition: float at +0x4c0 of the car > param
            CollectParameters(2);
            if ((double)((CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->m_fHealth > (double)gScriptParams[1].iParam)
                result = true;
            else
                result = false;
            UpdateCompareFlag(result);
            return 0;
        case 0x186: { // blip for a car
            CollectParameters(1);
            GetActualBlipArrayIndex(PeekIntParam());
            int b = SetEntityBlip(1, gScriptParams[0].iParam, 0, 3, name);
            ChangeBlipScale(b, 3);
            gScriptParams[0].iParam = b;
            StoreParameters(1);
            return 0;
        }
        case 0x187: { // blip for a ped
            CollectParameters(1);
            GetActualBlipArrayIndex(PeekIntParam());
            int b = SetEntityBlip(2, gScriptParams[0].iParam, 1, 3, name);
            ChangeBlipScale(b, 3);
            gScriptParams[0].iParam = b;
            StoreParameters(1);
            return 0;
        }
        case 0x188: { // blip for a script object
            CollectParameters(1);
            GetActualBlipArrayIndex(PeekIntParam());
            int b = SetEntityBlip(3, gScriptParams[0].iParam, 6, 3, name);
            ChangeBlipScale(b, 3);
            gScriptParams[0].iParam = b;
            StoreParameters(1);
            return 0;
        }
        case 0x18a: { // checkpoint blip at (x, y, z; z <= -100 = ground) -> blip, scale 3
            CollectParameters(3);
            x = gScriptParams[0].fParam;
            y = gScriptParams[1].fParam;
            z = gScriptParams[2].fParam;
            if (z <= -100.0)
                z = FindGroundZFor2DCoord(x, y);
            GetActualBlipArrayIndex(PeekIntParam());
            int blip = SetCoordBlip(4, CVector(x, y, z), 5, 3, name);
            ChangeBlipScale(blip, 3);
            gScriptParams[0].iParam = blip;
            StoreParameters(1);
            return 0;
        }
        case 0x18b: // radar entry (handle) display mode
            CollectParameters(2);
            ChangeBlipDisplay(gScriptParams[0].iParam, gScriptParams[1].iParam);
            return 0;
        case 0x18c: { // sound (param 3) at (x, y, z) via 0x93c998 0x5134e0
            CollectParameters(4);
            float pos[3] = {gScriptParams[0].fParam, gScriptParams[1].fParam, gScriptParams[2].fParam};
            AudioEngine.ReportMissionAudioEventAtPosition((unsigned short)gScriptParams[3].iParam, pos);
            return 0;
        }
        case 0x18d: // 4 parameters read, the first stored back unchanged
            CollectParameters(4);
            StoreParameters(1);
            return 0;
        case 0x18e: // one parameter read, nothing else
            CollectParameters(1);
            return 0;
        case 0x18f: { // car (handle) has been upside down -> condition
            CollectParameters(1);
            char flag = 0;
            if (gScrB.HasBeenUpsideDown(gScriptParams[0].iParam))
                flag = 1;
            UpdateCompareFlag(flag);
            return 0;
        }
        default:
            return -1; // every other command: the original's out-of-range tail
    }
}

// 0x4829e0
char CRunningScript::ProcessCommands400To499(int command) {
    char label[10];
    bool result;
    float t;
    float x1, y1, z1, x2, y2, z2;
    switch (command) {
        case 0x190: // 0x4687f0 of 0xac029c (param)
            CollectParameters(1);
            gScrB.Add(gScriptParams[0].iParam);
            return 0;
        case 0x191: // 0x468830 of 0xac029c (param): forget the car
            CollectParameters(1);
            gScrB.Remove(gScriptParams[0].iParam);
            return 0;
        case 0x1a1:
        case 0x1a2:
        case 0x1a3:
        case 0x1a4:
        case 0x1a5:
            CharInAreaCheckCommand(command);
            return 0;
        case 0x1a6:
        case 0x1a7:
        case 0x1a8:
        case 0x1a9:
        case 0x1aa:
            CharInAreaCheckCommand(command);
            return 0;
        case 0x1ab:
            CarInAreaCheckCommand(command);
            return 0;
        case 0x1ac:
            CarInAreaCheckCommand(command);
            return 0;
        case 0x1ad: // LOCATE_CAR_* 2D / 3D (one shared body in the original, case label 0x482ab7)
        case 0x1ae:
            LocateCarCommand(command);
            return 0;
        case 0x1af:
        case 0x1b0:
            LocateCarCommand(command);
            return 0;
        case 0x1b2: { // give char weapon (ped, type, ammo)
            CollectParameters(3);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            int slot = ped->GiveWeapon(gScriptParams[1].iParam, gScriptParams[2].iParam, 1);
            if (ped->IsPlayer()) {
                ped->m_playerData->m_nChosenWeapon = (char)slot;
                return 0;
            }
            ped->SetCurrentWeaponSlot(slot);
            if ((ped->m_nPedFlags & 0x100) && ped->m_pVehicle) {
                int type = ped->m_weapons[ped->m_currentWeaponSlot].type;
                CWeaponInfo* wi = GetWeaponInfo(type, 1);
                ped->RemoveWeaponModel(wi->model);
            }
            return 0;
        }
        case 0x1b4: { // set player control (player, on): makes the player safe when off
            CollectParameters(2);
            CPlayerInfo* player = &gPlayerInfos[gScriptParams[0].iParam];
            if (gScriptParams[1].iParam)
                player->MakePlayerSafe(false, 10.0f);
            else
                player->MakePlayerSafe(true, 10.0f);
            return 0;
        }
        case 0x1b5: // 0x75cb40 (ushort)
            CollectParameters(1);
            ForceWeather((unsigned short)gScriptParams[0].iParam);
            return 0;
        case 0x1b6: // force weather now
            CollectParameters(1);
            ForceWeatherNow((short)(unsigned short)gScriptParams[0].iParam);
            return 0;
        case 0x1b7: // release weather
            ReleaseWeather();
            return 0;
        case 0x1b9: { // set current char weapon (ped, type; 0 unarmed)
            CollectParameters(2);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            // the current weapon set to slot (inline here: the original inlines it; players: their chosen weapon)
            if (gScriptParams[1].iParam == 0) {
                if (ped->IsPlayer())
                    ped->m_playerData->m_nChosenWeapon = 0;
                else
                    ped->SetCurrentWeaponSlot(0);
                return 0;
            }
            for (unsigned i = 0; i < 13; i++)
                if (ped->m_weapons[i].type == gScriptParams[1].iParam) {
                    if (ped->IsPlayer())
                        ped->m_playerData->m_nChosenWeapon = (char)i;
                    else
                        ped->SetCurrentWeaponSlot(i);
                }
            return 0;
        }
        case 0x1bb: { // get object coordinates
            CollectParameters(1);
            CVector* v = EntityPos_b3((CPhysical*)gObjectPool->GetAtRef(gScriptParams[0].iParam));
            tScriptParam pos[3];
            memcpy(pos, v, sizeof(pos));
            gScriptParams[0] = pos[0];
            gScriptParams[1] = pos[1];
            gScriptParams[2] = pos[2];
            StoreParameters(3);
            return 0;
        }
        case 0x1bc: { // set object coordinates (object, x, y, z)
            CollectParameters(4);
            CEntity* obj = (CEntity*)gObjectPool->GetAtRef(gScriptParams[0].iParam);
            float x = gScriptParams[1].fParam, y = gScriptParams[2].fParam, z = gScriptParams[3].fParam;
            if (z <= -100.0)
                z = FindGroundZFor2DCoord(x, y);
            obj->Teleport(CVector(x, y, z), 0);
            CVector pos(x, y, z);
            ClearSpaceForMissionEntity(&pos, obj);
            return 0;
        }
        case 0x1bd: // get game timer
            gScriptParams[0].iParam = gTimeMs;
            StoreParameters(1);
            return 0;
        case 0x1c0: // store wanted level (player)
            CollectParameters(1);
            gScriptParams[0].iParam = gPlayerInfos[gScriptParams[0].iParam].m_ped->GetWantedLevel();
            StoreParameters(1);
            return 0;
        case 0x1c1: { // condition: vehicle (handle) 0x48b730 (stopped)
            CollectParameters(1);
            CVehicle* veh = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            // Keep the flag clear after the pool lookup, as in the original.
            static_cast<volatile bool&>(result) = false;
            if (IsVehicleStopped(veh))
                result = true;
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x1c2: // mark char as no longer needed
            CollectParameters(1);
            CleanUpThisPed(gPedPool->GetAtRef(gScriptParams[0].iParam));
            if (missionCleanup)
                MissionCleanUp.Remove(gScriptParams[0].iParam, 2);
            return 0;
        case 0x1c3: // mark car as no longer needed
            CollectParameters(1);
            CleanUpThisVehicle((CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam));
            if (missionCleanup)
                MissionCleanUp.Remove(gScriptParams[0].iParam, 1);
            return 0;
        case 0x1c4: // mark object as no longer needed
            CollectParameters(1);
            ReleaseMissionObject((CObject*)gObjectPool->GetAtRef(gScriptParams[0].iParam));
            if (missionCleanup)
                MissionCleanUp.Remove(gScriptParams[0].iParam, 3);
            return 0;
        case 0x1c5: // don't remove char (out of the mission cleanup)
            CollectParameters(1);
            MissionCleanUp.Remove(gScriptParams[0].iParam, 2);
            return 0;
        case 0x1c7: // don't remove object
            CollectParameters(1);
            MissionCleanUp.Remove(gScriptParams[0].iParam, 3);
            return 0;
        case 0x1c8: { // create char as passenger (car, ped type, model, seat; < 0 any) -> ped handle
            CollectParameters(4);
            CVehicle* veh = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            GetCorrectPedModelIndexForEmergencyServiceType(gScriptParams[1].iParam, &gScriptParams[2].iParam);
            CPed* ped;
            if (gScriptParams[1].iParam == 6)
                ped = new CCopPed(gScriptParams[2].iParam);
            else if (gScriptParams[1].iParam == 0x12 || gScriptParams[1].iParam == 0x13)
                ped = new CEmergencyPed(gScriptParams[1].iParam, gScriptParams[2].iParam);
            else
                ped = new CCivilianPed(gScriptParams[1].iParam, gScriptParams[2].iParam);
            ped->SetCharCreatedBy(2);
            ped->m_nPedFlags &= 0x7fffffff;
            if (veh->m_vehicleFlagBytes[1] & 2)
                ped->m_nPedFlags &= 0xffffdfff;
            int seat = 0;
            if (gScriptParams[3].iParam >= 0)
                seat = ComputeTargetDoorToEnterAsPassenger(veh, gScriptParams[3].iParam);
            {
                CTaskSimpleCarSetPedInAsPassenger t(veh, seat, 0);
                t.m_WarpingInToCar = 1;
                t.ProcessPed(ped);
            }
            gPedTypeCounts[0]++;
            WorldAdd((CEntity*)ped);
            gScriptParams[0].iParam = gPedPool->GetRef(ped);
            StoreParameters(1);
            if (missionCleanup)
                MissionCleanUp.Add(gScriptParams[0].iParam, 2);
            return 0;
        }
        case 0x1e3: { // big message with a number (text, number param 0, time param 1, style param 2 - 1)
            ReadTextLabel(label, 8);
            char* t = gText.Get(label);
            CollectParameters(3);
            Func_6cc080(t, gScriptParams[1].iParam, (unsigned short)(gScriptParams[2].iParam - 1), gScriptParams[0].iParam, -1, -1, -1, -1, -1);
            return 0;
        }
        case 0x1e4: { // print with number now (text label, number, time, flag)
            ReadTextLabel(label, 8);
            char* text = gText.Get(label);
            CollectParameters(3);
            Func_6cbe50(text, gScriptParams[1].iParam, (unsigned short)gScriptParams[2].iParam, gScriptParams[0].iParam, -1, -1, -1, -1, -1,
                           gHelpFlag != 0);
            gHelpFlag = 1;
            return 0;
        }
        case 0x1e5: { // timed message with a number (text, number param 0, time param 1, style param 2)
            ReadTextLabel(label, 8);
            char* t = gText.Get(label);
            CollectParameters(3);
            Func_6cbfa0(t, gScriptParams[1].iParam, (unsigned short)gScriptParams[2].iParam, gScriptParams[0].iParam, -1, -1, -1, -1, -1,
                        gHelpFlag != 0);
            gHelpFlag = 1;
            return 0;
        }
        case 0x1e7: { // box (two corners, sorted per axis) passed to 0x456a60 of 0x9e6a90 (0, 1, 0)
            CollectParameters(6);
            x1 = gScriptParams[0].fParam;
            y1 = gScriptParams[1].fParam;
            z1 = gScriptParams[2].fParam;
            x2 = gScriptParams[3].fParam;
            y2 = gScriptParams[4].fParam;
            z2 = gScriptParams[5].fParam;
            if (x1 > x2) {
                t = x1;
                x1 = x2;
                x2 = t;
            }
            if (y1 > y2) {
                t = y1;
                y1 = y2;
                y2 = t;
            }
            if (z1 > z2) {
                t = z1;
                z1 = z2;
                z2 = t;
            }
            gPaths.SwitchRoadsInArea(x1, x2, y1, y2, z1, z2, 0, 1, 0);
            return 0;
        }
        case 0x1e8: { // switch roads back to original in box (x1, y1, z1, x2, y2, z2)
            CollectParameters(6);
            x1 = gScriptParams[0].fParam;
            y1 = gScriptParams[1].fParam;
            z1 = gScriptParams[2].fParam;
            x2 = gScriptParams[3].fParam;
            y2 = gScriptParams[4].fParam;
            z2 = gScriptParams[5].fParam;
            if (x1 > x2) {
                t = x1;
                x1 = x2;
                x2 = t;
            }
            if (y1 > y2) {
                t = y1;
                y1 = y2;
                y2 = t;
            }
            if (z1 > z2) {
                t = z1;
                z1 = z2;
                z2 = t;
            }
            gPaths.SwitchRoadsInArea(x1, x2, y1, y2, z1, z2, 1, 1, 0);
            return 0;
        }
        case 0x1e9: { // vehicle (handle) -> byte +0x484
            CollectParameters(1);
            CVehicle* veh = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            gScriptParams[0].iParam = veh->m_nNumPassengers;
            StoreParameters(1);
            return 0;
        }
        case 0x1ea: // vehicle (handle) max passengers (+0x488)
            CollectParameters(1);
            gScriptParams[0].iParam = ((CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->m_nMaxPassengers;
            StoreParameters(1);
            return 0;
        case 0x1eb: // set car density multiplier
            CollectParameters(1);
            gCarDensityMultiplier = gScriptParams[0].fParam;
            return 0;
        case 0x1ec: { // vehicle (handle), flag: shift the +0x384 block's floats into +0x8c/+0x90/+0xa0
            CollectParameters(2);
            CVehicle* veh = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            if (veh) {
                tHandlingData* src = veh->m_pHandling;
                if (gScriptParams[1].iParam) {
                    veh->m_physicalFlags |= 1;
                    veh->m_mass = (float)(src->m_fMass * 3.0);
                    veh->m_turnMass = (float)(src->m_fTurnMass * 5.0);
                    veh->m_buoyancyConstant = src->m_fBuoyancyConstant + src->m_fBuoyancyConstant;
                } else {
                    veh->m_physicalFlags &= ~1u;
                    veh->m_mass = src->m_fMass;
                    veh->m_turnMass = src->m_fTurnMass;
                    veh->m_buoyancyConstant = src->m_fBuoyancyConstant;
                }
            }
            return 0;
        }
        case 0x1f0: // set max wanted level
            CollectParameters(1);
            SetMaxWantedLevel(gScriptParams[0].iParam);
            return 0;
        case 0x1f3: { // is car in air proper: no contact with a building or vehicle
            CollectParameters(1);
            CVehicle* veh = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            result = true;
            unsigned char n = veh->m_numCollidedEntities;
            if (n) {
                for (unsigned i = 0; i < n; ++i) {
                    CEntity* e = veh->m_collidedEntities[i];
                    if (e && ((e->m_typeStatus & 7) == 1 || (e->m_typeStatus & 7) == 2))
                        result = false;
                }
            }
            UpdateCompareFlag(result);
            return 0;
        }
        default:
            return -1; // every other command: the original's out-of-range tail
    }
}

// 0x483720
char CColPoint::Func_483720() { return surfaceB; }

// 0x483740
void Func_483740(CVector* p0) {
    g_c51090_la = *p0;
}

// 0x483770
char CRunningScript::ProcessCommands500To599(int command) {
    bool result;
    CVector up;
    char label[10], garage[10], modelName[15], groupName[16];
    float x, y, z;
    float x1, y1, z1, x2, y2, z2, t;
    switch (command) {
        case 0x1f4: // vehicle upside down (matrix at.z <= 0.3)
            CollectParameters(1);
            up = ((CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->m_matrix->at;
            if (up.z <= 0.3f)
                result = true;
            else
                result = false;
            UpdateCompareFlag(result);
            return 0;
        case 0x1f5: { // get player char (player) -> ped handle
            CollectParameters(1);
            gScriptParams[0].iParam = gPedPool->GetRef((CPed*)gPlayerInfos[gScriptParams[0].iParam].m_ped);
            StoreParameters(1);
            return 0;
        }
        case 0x1f6: // clear byte 0xababfb
            Func_465110();
            return 0;
        case 0x1f7: { // player (index) ped +0x480 -> entity flag +0x1e bit 0 on (then 0x57fea0) / off
            CollectParameters(2);
            CPlayerInfo* player = &gPlayerInfos[gScriptParams[0].iParam];
            CPed* ped = player->m_ped;
            // The different access paths keep MSVC from reloading the ped in each arm.
            CPlayerPedData* data = ped->m_playerData;
            if (gScriptParams[1].iParam) {
                (data ? ped->m_playerData->m_pWanted : 0)->m_Flags |= 1; // sic: null dereference without player data
                Func_57fea0();
            } else {
                (player->m_ped->m_playerData ? player->m_ped->m_playerData->m_pWanted : 0)->m_Flags &= 0xfe; // sic
            }
            return 0;
        }
        case 0x1f9: { // 0x48393e: CDarkel::StartFrenzy(p0, p1, p2, p3, text, p4, p5, p6, p7 != 0, 0); text is 0 for "DUMMY"
            ReadTextLabel(label, 8);
            char* text;
            if (!_stricmp(label, "DUMMY"))
                text = 0;
            else
                text = gText.Get(label);
            CollectParameters(8);
            CDarkel::StartFrenzy(gScriptParams[0].iParam, gScriptParams[1].iParam, (unsigned short)gScriptParams[2].iParam,
                                 gScriptParams[3].iParam, text, gScriptParams[4].iParam, gScriptParams[5].iParam,
                                 gScriptParams[6].iParam, gScriptParams[7].iParam != 0, 0);
            return 0;
        }
        case 0x1fa: // 0x4839db: store CDarkel::ReadStatus() (unsigned short) into param 0
            gScriptParams[0].iParam = (unsigned short)CDarkel::ReadStatus();
            StoreParameters(1);
            return 0;
        case 0x1fb: // sqrt
            CollectParameters(1);
            gScriptParams[0].fParam = sqrt(gScriptParams[0].fParam);
            StoreParameters(1);
            return 0;
        case 0x202: // LocateCharCarCommand: one shared body in the original (case label 0x483a45)
        case 0x203:
        case 0x204:
        case 0x205:
        case 0x206:
        case 0x207:
            LocateCharCarCommand(command);
            return 0;
        case 0x208: // generate random float in range (lo, hi)
            CollectParameters(2);
            gScriptParams[0].fParam = RandomFloat(gScriptParams[0].fParam, gScriptParams[1].fParam);
            StoreParameters(1);
            return 0;
        case 0x209: // generate random int in range (lo, hi)
            CollectParameters(2);
            gScriptParams[0].iParam = RandomRange(gScriptParams[0].iParam, gScriptParams[1].iParam);
            StoreParameters(1);
            return 0;
        case 0x20a: { // vehicle (handle) +0x4f8 = param 1 (when it exists)
            CollectParameters(2);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            if (v)
                v->m_nDoorLock = gScriptParams[1].iParam;
            return 0;
        }
        case 0x20b: { // vehicle (handle): virtual +0xa4 (0, 0)
            CollectParameters(1);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            v->BlowUpCar(0, false); // CVehicle slot 41 (0x705770)
            return 0;
        }
        case 0x20c: { // 0x769940 at (x, y, z), type param 3, time 0, 1, float 0x8a1dc8, 0 (no victim, no creator)
            CollectParameters(4);
            CVector pos;
            pos.x = gScriptParams[0].fParam;
            pos.y = gScriptParams[1].fParam;
            pos.z = gScriptParams[2].fParam;
            AddExplosion(0, 0, gScriptParams[3].iParam, pos, 0, 1, -1.0f, 0);
            return 0;
        }
        case 0x20d: { // car up vector z >= 0 (as the original tests it)
            CollectParameters(1);
            up = ((CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->m_matrix->at;
            if (up.z >= 0.0f)
                result = true;
            else
                result = false;
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x213: { // create pickup (model, type, x, y, z); a negative model is a used object; stores its handle
            CollectParameters(5);
            int model = gScriptParams[0].iParam;
            if (model < 0)
                model = gUsedObjects[-model].nModelIndex;
            x = gScriptParams[2].fParam;
            y = gScriptParams[3].fParam;
            z = gScriptParams[4].fParam;
            if (z <= -100.0)
                z = FindGroundZFor2DCoord(x, y) + 0.5;
            CPickups::GetActualPickupIndex(PeekIntParam());
            gScriptParams[0].iParam = CPickups::GenerateNewOne(CVector(x, y, z), model, (unsigned char)gScriptParams[1].iParam, 0, 0, false, 0);
            StoreParameters(1);
            return 0;
        }
        case 0x214: // has pickup been collected
            CollectParameters(1);
            result = CPickups::IsPickUpPickedUp(gScriptParams[0].iParam) != 0;
            UpdateCompareFlag(result);
            return 0;
        case 0x215: // remove pickup
            CollectParameters(1);
            CPickups::RemovePickUp(gScriptParams[0].iParam);
            return 0;
        case 0x216: { // vehicle (handle) 0x6d14b0 (param 1 != 0)
            CollectParameters(2);
            {
                CAutomobile* taxi = (CAutomobile*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
                if (gScriptParams[1].iParam != 0)
                    taxi->SetTaxiLight(true);
                else
                    taxi->SetTaxiLight(false);
            }
            return 0;
        }
        case 0x217: { // 0x483d25: Func_6ccd40(gText.Get(key), p0, p1 - 1)
            ReadTextLabel(label, 8);
            char* text = gText.Get(label);
            CollectParameters(2);
            Func_6ccd40(text, gScriptParams[0].iParam, (unsigned short)(gScriptParams[1].iParam - 1));
            return 0;
        }
        case 0x21b: { // garage (name) 0x44ab30 with a vehicle (handle; none when negative)
            ReadTextLabel(garage, 8);
            short g = FindGarageIndex(garage);
            CollectParameters(1);
            if (g >= 0) {
                if (gScriptParams[0].iParam < 0)
                    Func_44ab30(g, 0);
                else
                    Func_44ab30(g, gVehiclePool->GetAtRef(gScriptParams[0].iParam));
            }
            return 0;
        }
        case 0x21c: // all three jump to the zero return at 0x483803
        case 0x231:
        case 0x250:
            return 0;
        case 0x221: // pad (param 0) +0x118 = param 1 != 0
            CollectParameters(2);
            if (gScriptParams[1].iParam != 0)
                CPad::GetPad(gScriptParams[0].iParam)->bApplyBrakes = 1;
            else
                CPad::GetPad(gScriptParams[0].iParam)->bApplyBrakes = 0;
            return 0;
        case 0x223: { // set char health (ped, health; 0 kills)
            CollectParameters(2);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam == 0) {
                CTaskComplexDie* t = new CTaskComplexDie(0, 0, 0xf, 4.0f, 0.0f, 0, 0, 0, 0);
                CEventScriptCommand ev(3, (CTask*)t, false);
                ped->GetIntelligence()->GetEventGroup()->Add((CEvent*)(&ev), false);
                return 0;
            }
            if (ped->IsPlayer()) {
                int h = gPlayerInfos[Func_57d1a0(ped)].m_nMaxHealth;
                if (h >= gScriptParams[1].iParam)
                    h = gScriptParams[1].iParam;
                ped->m_fHealth = (float)h;
                return 0;
            }
            ped->m_fHealth = (float)gScriptParams[1].iParam;
            if (ped->m_fMaxHealth == 100.0)
                ped->m_fMaxHealth = (float)gScriptParams[1].iParam;
            return 0;
        }
        case 0x224: { // vehicle (handle) health = param 1
            CollectParameters(2);
            float h = (float)gScriptParams[1].iParam;
            ((CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->m_fHealth = h;
            return 0;
        }
        case 0x226: // char (handle) health (+0x540) as int
            CollectParameters(1);
            gScriptParams[0].iParam = (int)gPedPool->GetAtRef(gScriptParams[0].iParam)->m_fHealth;
            StoreParameters(1);
            return 0;
        case 0x227: // vehicle (handle) health (+0x4c0) as int
            CollectParameters(1);
            gScriptParams[0].iParam = (int)((CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->m_fHealth;
            StoreParameters(1);
            return 0;
        case 0x229: { // vehicle (handle) colours +0x434 / +0x435
            CollectParameters(3);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            v->m_nPrimaryColor = (char)gScriptParams[1].iParam;
            v->m_nSecondaryColor = (char)gScriptParams[2].iParam;
            return 0;
        }
        case 0x22a: { // box (x1, y1, z1, x2, y2, z2) sorted per axis to 0x456ce0 of 0x9e6a90 (0, 0)
            CollectParameters(6);
            x1 = gScriptParams[0].fParam;
            y1 = gScriptParams[1].fParam;
            z1 = gScriptParams[2].fParam;
            x2 = gScriptParams[3].fParam;
            y2 = gScriptParams[4].fParam;
            z2 = gScriptParams[5].fParam;
            if (x1 > x2) {
                t = x1;
                x1 = x2;
                x2 = t;
            }
            if (y1 > y2) {
                t = y1;
                y1 = y2;
                y2 = t;
            }
            if (z1 > z2) {
                t = z1;
                z1 = z2;
                z2 = t;
            }
            gPaths.Func_456ce0(x1, x2, y1, y2, z1, z2, 0, 0);
            return 0;
        }
        case 0x22b: { // switch ped roads back to original in box (x1, y1, z1, x2, y2, z2)
            CollectParameters(6);
            x1 = gScriptParams[0].fParam;
            y1 = gScriptParams[1].fParam;
            z1 = gScriptParams[2].fParam;
            x2 = gScriptParams[3].fParam;
            y2 = gScriptParams[4].fParam;
            z2 = gScriptParams[5].fParam;
            if (x1 > x2) {
                t = x1;
                x1 = x2;
                x2 = t;
            }
            if (y1 > y2) {
                t = y1;
                y1 = y2;
                y2 = t;
            }
            if (z1 > z2) {
                t = z1;
                z1 = z2;
                z2 = t;
            }
            gPaths.Func_456ce0(x1, x2, y1, y2, z1, z2, 1, 0);
            return 0;
        }
        case 0x235: // 0x48417f: three parameters, nothing done
            CollectParameters(3);
            return 0;
        case 0x236: // 0x48418d: two parameters, nothing done
            CollectParameters(2);
            return 0;
        case 0x237: // (u16, 3 ints) to 0x5fa550 (gang weapons / models)
            CollectParameters(4);
            SetGangWeapons((short)gScriptParams[0].iParam, gScriptParams[1].iParam, gScriptParams[2].iParam, gScriptParams[3].iParam);
            return 0;
        case 0x23b: { // condition: char (handle) has collided with object (handle), unless it is in a car (flag +0x46c bit 8, +0x58c set)
            CollectParameters(2);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            CObject* obj = (CObject*)gObjectPool->GetAtRef(gScriptParams[1].iParam);
            result = false;
            if ((ped->m_nPedFlags & 0x100) && ped->m_pVehicle)
                result = false;
            else if (ped->HasCollidedWith(obj))
                result = true;
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x23c: { // load special character (slot, name, lower-cased)
            CollectParameters(1);
            gScriptParams[0].iParam--;
            ReadTextLabel(modelName, 8);
            for (unsigned char i = 0; i < 8; i++)
                if ((unsigned char)modelName[i] >= 'A' && (unsigned char)modelName[i] <= 'Z')
                    modelName[i] += 0x20;
            RequestSpecialChar(gScriptParams[0].iParam, modelName, 0xc);
            gScriptModels.Add(gScriptParams[0].iParam + 290, 2, this);
            return 0;
        }
        case 0x23d: // has special character loaded (slot)
            CollectParameters(1);
            gScriptParams[0].iParam--;
            result = false;
            if (IsSpecialModelLoaded(gScriptParams[0].iParam) != 0)
                result = true;
            UpdateCompareFlag(result);
            return 0;
        case 0x241: { // condition: 0x560780 of a player's info (index)
            CollectParameters(1);
            result = false;
            if (gPlayerInfos[gScriptParams[0].iParam].IsPlayerInRemoteMode())
                result = true;
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x244: // 0xc51090 = (x, y, z)
            CollectParameters(3);
            g_c51090_la = CVector(gScriptParams[0].fParam, gScriptParams[1].fParam, gScriptParams[2].fParam);
            return 0;
        case 0x245: { // char (handle) anim group (+0x4d4) by name (the group count when not found)
            CollectParameters(1);
            CPed* p = gPedPool->GetAtRef(gScriptParams[0].iParam);
            ReadTextLabel(groupName, 16);
            unsigned short i = 0;
            bool found = false;
            while (i < gNumAnimAssocDefinitions && !found) {
                if (!_stricmp(groupName, CAnimManager::GetAnimGroupName(i)))
                    found = true;
                else
                    i++;
            }
            p->m_animGroup = i;
            return 0;
        }
        case 0x247: { // request model
            CollectParameters(1);
            int m = gScriptParams[0].iParam;
            if (m < 0)
                m = gUsedObjects[-m].nModelIndex;
            RequestModel(m, 0xc);
            gScriptModels.Add(m, 2, this);
            return 0;
        }
        case 0x248: { // has model loaded
            CollectParameters(1);
            int m = gScriptParams[0].iParam;
            if (m < 0)
                m = gUsedObjects[-m].nModelIndex;
            result = false;
            if (gStreamingInfo[m].loadState == 1)
                result = true;
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x249: { // mark model as no longer needed
            CollectParameters(1);
            int m = gScriptParams[0].iParam;
            if (m < 0)
                m = gUsedObjects[-m].nModelIndex;
            if (gScriptModels.Remove(m, 2, this))
                ClearModelFlag4(m);
            return 0;
        }
        case 0x24f: { // corona at (x, y, z) (size, texture, flare, r, g, b), id from the position
            CollectParameters(9);
            x = gScriptParams[0].fParam;
            y = gScriptParams[1].fParam;
            z = gScriptParams[2].fParam;
            if (z <= -100.0)
                z = FindGroundZFor2DCoord(x, y);
            CVector pos = CVector(x, y, z);
            unsigned id = (unsigned)(((double)x - (-3000.0)) + (double)(unsigned)(((double)y - (-3000.0)) * 12001.0));
            RegisterCorona(id + (uintptr_t)this->ip + (uintptr_t)this, 0, (unsigned char)gScriptParams[6].iParam,
                           (unsigned char)gScriptParams[7].iParam, (unsigned char)gScriptParams[8].iParam, 0xff, &pos,
                           gScriptParams[3].fParam, 450.0f, (unsigned char)gScriptParams[4].iParam,
                           (unsigned char)gScriptParams[5].iParam, 1, 0, 0, 0.0f, 0, 1.5f, 0, 15.0f, 0, 0);
            return 0;
        }
        case 0x253: // 0x53b130
            StoreClock();
            return 0;
        case 0x254: // 0x53b180
            Func_53b180();
            return 0;
        case 0x256: // is player playing (player)
            CollectParameters(1);
            result = false;
            if (gPlayerInfos[gScriptParams[0].iParam].m_nPlayerState == 0)
                result = true;
            UpdateCompareFlag(result);
            return 0;
        default:
            return -1; // every other command: the original's out-of-range tail
    }
}

static inline void ClearMissionSpace(const CVector& pos, CEntity* entity) {
    ClearSpaceForMissionEntity(&pos, entity);
}

// 0x484790
char CRunningScript::ProcessCommands600To699(int command) {
    int blip;
    bool result;
    float x, y, z;
    char garage[10];
    switch (command) {
        case 0x293: // return 0 (store 0 as the result)
            gScriptParams[0].iParam = 0;
            StoreParameters(1);
            return 0;
        case 0x294: { // vehicle flag 0x868 bit 1: clear if param1 else set
            CollectParameters(2);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam)
                ((CAutomobile*)v)->m_autoFlags &= 0xfd; // unguarded in the original: the field is CAutomobile's
            else
                ((CAutomobile*)v)->m_autoFlags |= 0x02;
            return 0;
        }
        case 0x296: // unload special character (slot)
            CollectParameters(1);
            gScriptParams[0].iParam--;
            if (gScriptModels.Remove(gScriptParams[0].iParam + 290, 2, this))
                SetSpecialCharDeletable(gScriptParams[0].iParam);
            return 0;
        case 0x297: // 0x43ff50 (param)
            CollectParameters(1);
            CDarkel::ResetModelsKilledByPlayer(gScriptParams[0].iParam);
            return 0;
        case 0x298: // CDarkel::QueryModelsKilledByPlayer(p1, p0) table lookup -> result
            CollectParameters(2);
            gScriptParams[0].iParam = CDarkel::QueryModelsKilledByPlayer(gScriptParams[1].iParam, gScriptParams[0].iParam);
            StoreParameters(1);
            return 0;
        case 0x299: { // garage (label) 0x44abc0 (nothing for a missing garage)
            ReadTextLabel(garage, 8);
            int g = FindGarageIndex(garage);
            if (g >= 0)
                ClearGarageFlag2(g);
            return 0;
        }
        case 0x29b: { // create object no offset (model, x, y, z) -> object handle
            CollectParameters(4);
            int model = gScriptParams[0].iParam;
            if (model < 0)
                model = gUsedObjects[-model].nModelIndex;
            CBaseModelInfo* mi = gModelInfos[model];
            mi->m_nAlpha = (char)0xff;
            CObject* obj = CreateObject(model, false);
            if (external || brainType != 0xff)
                obj->m_objectType = 6;
            else
                obj->m_objectType = 2;
            x = gScriptParams[1].fParam;
            y = gScriptParams[2].fParam;
            z = gScriptParams[3].fParam;
            if (z <= -100.0f)
                z = FindGroundZFor2DCoord(x, y);
            obj->SetPosn(x, y, z);
            obj->SetOrientation(0.0f, 0.0f, 0.0f);
            obj->UpdateRW();
            obj->UpdateRwFrame();
            if (mi->AsLodAtomicModelInfoPtr())
                obj->MarkAsLodEntity();
            ClearMissionSpace(CVector(x, y, z), obj);
            WorldAdd(obj);
            gScriptParams[0].iParam = gObjectPool->GetRef((CCutsceneObject*)obj);
            StoreParameters(1);
            if (missionCleanup)
                MissionCleanUp.Add(gScriptParams[0].iParam, 3);
            return 0;
        }
        case 0x2a0: { // condition: char (handle) stopped (0x48b640)
            CollectParameters(1);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            result = 0;
            if (IsPedStopped(ped))
                result = true;
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x2a3: // widescreen (on / off)
            CollectParameters(1);
            if (gScriptParams[0].iParam)
                gCamera.SetWideScreenOn();
            else
                gCamera.SetWideScreenOff();
            return 0;
        case 0x2a4: // the original's no-op entry (case label 0x4847cb)
        case 0x2a5:
            return 0;
        case 0x2a7: { // sprite blip for contact point (x, y, z, sprite) -> blip
            CollectParameters(4);
            x = gScriptParams[0].fParam;
            y = gScriptParams[1].fParam;
            z = gScriptParams[2].fParam;
            if (z <= -100.0f)
                z = FindGroundZFor2DCoord(x, y);
            blip = PeekIntParam();
            GetActualBlipArrayIndex(blip);
            blip = SetCoordBlip(5, CVector(x, y, z), 2, 3, name);
            SetBlipSprite(blip, gScriptParams[3].iParam);
            gScriptParams[0].iParam = blip;
            StoreParameters(1);
            return 0;
        }
        case 0x2a8: { // sprite blip for coordinates (x, y, z, sprite) -> blip
            CollectParameters(4);
            x = gScriptParams[0].fParam;
            y = gScriptParams[1].fParam;
            z = gScriptParams[2].fParam;
            if (z <= -100.0)
                z = FindGroundZFor2DCoord(x, y);
            blip = PeekIntParam();
            GetActualBlipArrayIndex(blip);
            blip = SetCoordBlip(4, CVector(x, y, z), 5, 3, name);
            SetBlipSprite(blip, gScriptParams[3].iParam);
            gScriptParams[0].iParam = blip;
            StoreParameters(1);
            return 0;
        }
        case 0x2a9: { // set char only damaged by player (ped, on): flag 0x400000 at +0x40
            CollectParameters(2);
            CPed* entity = gPedPool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam)
                entity->m_physicalFlags |= 0x400000;
            else
                entity->m_physicalFlags &= 0xffbfffff;
            return 0;
        }
        case 0x2aa: { // vehicle (handle) +0x40 bit 22 = param 1
            CollectParameters(2);
            CVehicle* entity = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam)
                entity->m_physicalFlags |= 0x400000;
            else
                entity->m_physicalFlags &= 0xffbfffff;
            return 0;
        }
        case 0x2ab: { // set char proofs (ped, bullet, fire, explosion, collision, melee): flags at +0x40
            CollectParameters(6);
            CPed* entity = gPedPool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam)
                entity->m_physicalFlags |= 0x40000;
            else
                entity->m_physicalFlags &= ~0x40000;
            if (gScriptParams[2].iParam)
                entity->m_physicalFlags |= 0x80000;
            else
                entity->m_physicalFlags &= ~0x80000;
            if (gScriptParams[3].iParam)
                entity->m_physicalFlags |= 0x800000;
            else
                entity->m_physicalFlags &= ~0x800000;
            if (gScriptParams[4].iParam)
                entity->m_physicalFlags |= 0x100000;
            else
                entity->m_physicalFlags &= ~0x100000;
            if (gScriptParams[5].iParam)
                entity->m_physicalFlags |= 0x200000;
            else
                entity->m_physicalFlags &= ~0x200000;
            return 0;
        }
        case 0x2ac: { // set car proofs (vehicle, bullet, fire, explosion, collision, melee): flags at +0x40
            CollectParameters(6);
            CVehicle* entity = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam)
                entity->m_physicalFlags |= 0x40000;
            else
                entity->m_physicalFlags &= ~0x40000;
            if (gScriptParams[2].iParam)
                entity->m_physicalFlags |= 0x80000;
            else
                entity->m_physicalFlags &= ~0x80000;
            if (gScriptParams[3].iParam)
                entity->m_physicalFlags |= 0x800000;
            else
                entity->m_physicalFlags &= ~0x800000;
            if (gScriptParams[4].iParam)
                entity->m_physicalFlags |= 0x100000;
            else
                entity->m_physicalFlags &= ~0x100000;
            if (gScriptParams[5].iParam)
                entity->m_physicalFlags |= 0x200000;
            else
                entity->m_physicalFlags &= ~0x200000;
            return 0;
        }
        case 0x2b9: { // garage by name: flag 2 set
            ReadTextLabel(garage, 8);
            int g = FindGarageIndex(garage);
            if (g >= 0)
                SetGarageFlag2(g);
            return 0;
        }
        default:
            return -1; // every other command: the original's out-of-range tail
    }
}

static inline CVector* EntityPos_c7(CEntity* e) {                                                              // matrix position or the placement's
    CPlaceable* p = (CPlaceable*)e;
    return p->m_matrix ? &p->m_matrix->pos : (CVector*)&p->m_placement;
}
static inline int ModelParam_c7(int m) { return m < 0 ? gUsedObjects[-m].nModelIndex : m; }
// 0x484e70
char CRunningScript::ProcessCommands700To799(int command) {
    float a, b, len;
    bool result;
    CNodeAddress node;
    float x, y, z, t;
    char garage[10], label[10], key[10];
    bool foundGround;
    float level = 0.0f;
    char file[15], mission[10];
    CVector carCentre, pedCentre, objectCentre, playerPos, pos;
    switch (command) {
        case 0x2bf: { // car (handle) +0x40 flag 0x100, or model 0x21b with +0x7d4 below 1 on a surface with flag bit 0
            CollectParameters(1);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            result = false;
            if (v) {
                if (v->m_physicalFlags & 0x100)
                    result = true;
                else if (v->m_modelIndex == 0x21b && ((CAutomobile*)v)->m_fWheelsSuspensionCompression[0] < 1.0f && // model 0x21b: a car
                         gSurfaceInfos.IsShallowWater(((CAutomobile*)v)->m_wheelColPoint[0].surfaceB))
                    result = true;
            }
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x2c0: { // closest car node to (x, y, z) -> its coords; compare flag = found
            CollectParameters(3);
            x = gScriptParams[0].fParam;
            y = gScriptParams[1].fParam;
            z = gScriptParams[2].fParam;
            if (z <= -100.0)
                z = FindGroundZFor2DCoord(x, y);
            node = gPaths.FindNodeClosestToCoors(CVector(x, y, z), 1, 999999.875f, true, false, false, false, false);
            if (node.m_wAreaId == 0xffff) {
                t = 0.0f;
                memcpy(&gScriptParams[0], &t, sizeof(t));
                memcpy(&gScriptParams[1], &t, sizeof(t));
                memcpy(&gScriptParams[2], &t, sizeof(t));
                result = false;
            } else {
                CPathNode* n = gPaths.m_pPathNodes[node.m_wAreaId] + node.m_wNodeId;
                CVector p = n->GetPos();
                memcpy(gScriptParams, &p, sizeof(CVector));
                result = true;
            }
            StoreParameters(3);
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x2c1: { // closest node (type 0) to (x, y, z) -> its coords; compare flag = found
            CollectParameters(3);
            x = gScriptParams[0].fParam;
            y = gScriptParams[1].fParam;
            z = gScriptParams[2].fParam;
            if (z <= -100.0)
                z = FindGroundZFor2DCoord(x, y);
            node = gPaths.FindNodeClosestToCoors(CVector(x, y, z), 0, 999999.875f, false, true, false, false, false);
            CVector v;
            bool ok;
            gPaths.NodeCoors_454110(&v, node.Raw(), &ok);
            if (ok) {
                memcpy(gScriptParams, &v, sizeof(CVector));
                result = true;
            } else {
                t = 0.0f;
                memcpy(&gScriptParams[0], &t, sizeof(t));
                memcpy(&gScriptParams[1], &t, sizeof(t));
                memcpy(&gScriptParams[2], &t, sizeof(t));
                result = false;
            }
            StoreParameters(3);
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x2c2: { // vehicle (handle) drives to (x, y, z): path search, mission 0xd / 0xc, flags
            CollectParameters(4);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            x = gScriptParams[1].fParam;
            y = gScriptParams[2].fParam;
            z = gScriptParams[3].fParam;
            if (z <= -100.0)
                z = FindGroundZFor2DCoord(x, y);
            z += ((CEntity*)v)->GetDistanceFromCentreOfMassToBase();
            if (JoinCarWithRoadSystemGotoCoors((CEntity*)v, VectorArg(CVector(x, y, z)), 0, 0)) {
                if (v->m_autoPilot.m_nCarMission != 0x39 && v->m_autoPilot.m_nCarMission != 0x3a)
                    v->m_autoPilot.m_nCarMission = 0xd;
            } else if (v->m_autoPilot.m_nCarMission != 0x39 && v->m_autoPilot.m_nCarMission != 0x3a) {
                v->m_autoPilot.m_nCarMission = 0xc;
            }
            v->m_typeStatus = (v->m_typeStatus & 7) | 0x18;
            v->SetEngineOn(1);
            unsigned char s = v->m_autoPilot.m_nCruiseSpeed;
            v->m_autoPilot.m_nCruiseSpeed = s > 1 ? s : 1;
            v->m_autoPilot.m_nTimeToStartMission = gTimeMs;
            return 0;
        }
        case 0x2ca: { // condition: vehicle (handle) bounding sphere visible to the camera
            CollectParameters(1);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            float r = gModelInfos[v->m_modelIndex]->m_pColModel->m_boundSphere.m_radius;
            result = false;
            if (gCamera.IsSphereVisible(v->GetBoundCentre(&carCentre), r))
                result = true;
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x2cb: { // condition: char (handle) bounding sphere visible to the camera
            CollectParameters(1);
            CPed* p = gPedPool->GetAtRef(gScriptParams[0].iParam);
            float r = gModelInfos[p->m_modelIndex]->m_pColModel->m_boundSphere.m_radius;
            result = false;
            if (gCamera.IsSphereVisible(p->GetBoundCentre(&pedCentre), r))
                result = true;
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x2cc: { // condition: object (handle) bounding sphere visible to the camera
            CollectParameters(1);
            CObject* o = (CObject*)gObjectPool->GetAtRef(gScriptParams[0].iParam);
            float r = gModelInfos[o->m_modelIndex]->m_pColModel->m_boundSphere.m_radius;
            result = false;
            if (gCamera.IsSphereVisible(o->GetBoundCentre(&objectCentre), r))
                result = true;
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x2ce: { // ground z below (x, y, z)
            CollectParameters(3);
            x = gScriptParams[0].fParam;
            y = gScriptParams[1].fParam;
            z = gScriptParams[2].fParam;
            gScriptParams[0].fParam = GroundZ(x, y, z, &foundGround, 0);
            StoreParameters(1);
            return 0;
        }
        case 0x2cf: { // start script fire at (x, y, z) (propagation, size) -> its handle
            CollectParameters(5);
            x = gScriptParams[0].fParam;
            y = gScriptParams[1].fParam;
            z = gScriptParams[2].fParam;
            if (z <= -100.0)
                z = FindGroundZFor2DCoord(x, y);
            gScriptParams[0].iParam = gFireManager.StartScriptFire(VectorArg(CVector(x, y, z)), 0, 0.8f, 1, (unsigned char)gScriptParams[3].iParam, gScriptParams[4].iParam);
            StoreParameters(1);
            return 0;
        }
        case 0x2d0: { // condition: script fire (handle) is out
            CollectParameters(1);
            unsigned i = GetActualScriptThingIndex(gScriptParams[0].iParam, 5);
            result = false;
            if (i <= 0x3b && gFireManager.IsScriptFireExtinguished((short)i))
                result = true;
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x2d1: { // remove script fire (handle)
            CollectParameters(1);
            unsigned i = GetActualScriptThingIndex(gScriptParams[0].iParam, 5);
            if (i <= 0x3b)
                gFireManager.ClearMarkedFire((short)i);
            return 0;
        }
        case 0x2d3: { // vehicle (handle) goes to (x, y, z) (mission 0xe, destination stored at +0x3ec)
            CollectParameters(4);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            x = gScriptParams[1].fParam;
            y = gScriptParams[2].fParam;
            z = gScriptParams[3].fParam;
            if (z <= -100.0)
                GetWaterLevel(x, y, z, &level, true, 0);
            z = level;
            unsigned char m = v->m_autoPilot.m_nCarMission;
            if (m != 0x39 && m != 0x3a)
                v->m_autoPilot.m_nCarMission = 0xe;
            v->m_autoPilot.m_vecDestinationCoors.x = x;
            v->m_autoPilot.m_vecDestinationCoors.y = y;
            v->m_typeStatus = (v->m_typeStatus & 7) | 0x18;
            v->m_autoPilot.m_vecDestinationCoors.z = z;
            v->SetEngineOn(1);
            unsigned char s = v->m_autoPilot.m_nCruiseSpeed;
            v->m_autoPilot.m_nCruiseSpeed = s > 1 ? s : 1;
            v->m_autoPilot.m_nTimeToStartMission = gTimeMs;
            return 0;
        }
        case 0x2d4: { // vehicle (handle): stop (mission 0 unless 0x39 / 0x3a)
            CollectParameters(1);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            unsigned char m = v->m_autoPilot.m_nCarMission;
            if (m != 0x39 && m != 0x3a)
                v->m_autoPilot.m_nCarMission = 0;
            v->m_typeStatus = (v->m_typeStatus & 7) | 0x18;
            v->m_vehicleFlagBytes[0] &= 0xef;
            v->m_autoPilot.m_nCruiseSpeed = 0;
            return 0;
        }
        case 0x2d6: { // condition: char (handle) in the 2d area (x1, y1, x2, y2), marker when param 5
            CollectParameters(6);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            result = false;
            if (ped->m_pedFlagBytes[2] & 1) {
                if (((CEntity*)ped)->IsWithinArea(gScriptParams[1].fParam, gScriptParams[2].fParam, gScriptParams[3].fParam, gScriptParams[4].fParam))
                    result = true;
            }
            UpdateCompareFlag(result);
            if (gScriptParams[5].iParam)
                HighlightImportantArea((intptr_t)this + (intptr_t)ip, gScriptParams[1].fParam, gScriptParams[2].fParam,
                                           gScriptParams[3].fParam, gScriptParams[4].fParam, -100.0f);
            if (gDbgScriptAreas)
                DrawDebugSquare(gScriptParams[1].fParam, gScriptParams[2].fParam, gScriptParams[3].fParam,
                                    gScriptParams[4].fParam);
            return 0;
        }
        case 0x2d8: { // char (handle) current weapon is (type); 0x38 also when the slot's 0x76dcb0 holds
            CollectParameters(2);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            result = false;
            if (gScriptParams[1].iParam == 0x38 && ped->m_weapons[ped->m_currentWeaponSlot].IsTypeMelee())
                result = true;
            else if (ped->m_weapons[ped->m_currentWeaponSlot].type == gScriptParams[1].iParam)
                result = true;
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x2db: // vehicle (handle) byte +0x3d0 = (int)param 1
            CollectParameters(2);
            ((CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->m_autoPilot.m_nCruiseSpeed = (char)(int)gScriptParams[1].fParam;
            return 0;
        case 0x2dd: { // a ped in the zone (label) near the player's height, outdoors: taken over -> handle or -1
            ReadTextLabel(label, 8);
            CZoneName name;
            name.words[0] = 0;
            name.words[1] = 0;
            strcpy(name.text, label); // sic: same unchecked zone copy as command 340
            CollectParameters(3);
            int i = gPedPool->size;
            int found = -1;
            float plz = FindPlayerCoors(&playerPos, -1)->z;
            while (i-- && found == -1) {
                if (gPedPool->IsFreeAt(i))
                    continue;
                CPed* ped = ((CPed*)(&gPedPool->objects[i]));
                if (!ped)
                    continue;
                int handle = gPedPool->GetRef(ped);
                if (handle == gLastRandomPedId)
                    continue;
                if (ped->m_createdBy != 1 || (ped->m_flags & 0x800) || (ped->m_nSecondPedFlags & 8))
                    continue;
                if (Func_469e00(ped))
                    continue;
                if (ped->m_pVehicle || (ped->m_nPedFlags & 0x100)) // ped pool: stride 0x7c4
                    continue;
                // Copy through a local to match the EAX load before the three script flags.
                int pedType;
                memcpy(&pedType, &ped->m_pedType, sizeof(pedType));
                if (!Func_48edb0(pedType, gScriptParams[0].iParam, gScriptParams[1].iParam, gScriptParams[2].iParam))
                    continue;
                if (FindPedGroupOf(ped))
                    continue;
                pos = *PLACEABLE_POS(ped);
                float pedZ = pos.z;
                if (Func_586790(&pos, name, 0) && pedZ >= plz - 5.0 && pedZ <= plz + 5.0) {
                    bool covered = false;
                    FindRoofZFor3DCoord(pos.x, pos.y, pos.z, &covered);
                    if (!covered) {
                        found = gPedPool->GetRef(ped);
                        gLastRandomPedId = found;
                        ped->SetCharCreatedBy(2);
                        gPedTypeCounts[0]++;
                        if (missionCleanup)
                            MissionCleanUp.Add(found, 2);
                    }
                }
            }
            gScriptParams[0].iParam = found;
            StoreParameters(1);
            return 0;
        }
        case 0x2e0: { // char (handle) flag +0x46e bit 0
            CollectParameters(1);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            result = false;
            if ((ped->m_pedFlagBytes[2] & 1) != 0)
                result = true;
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x2e1: { // pickup (type 8, or 0x13 when param 4) at (x, y, z) with ammo param 3; stores its handle
            CollectParameters(5);
            x = gScriptParams[0].fParam;
            y = gScriptParams[1].fParam;
            z = gScriptParams[2].fParam;
            if (z <= -100.0)
                z = (float)(FindGroundZFor2DCoord(x, y) + 0.5);
            CPickups::GetActualPickupIndex(PeekIntParam()); // result unused, as in the original
            CVector pickupPos = CVector(x, y, z);
            if (gScriptParams[4].iParam)
                gScriptParams[0].iParam = CPickups::GenerateNewOne(pickupPos, g_93fe24, 0x13,
                                                     gScriptParams[3].iParam, 0, false, 0);
            else
                gScriptParams[0].iParam = CPickups::GenerateNewOne(pickupPos, g_93fe24, 8,
                                                     gScriptParams[3].iParam, 0, false, 0);
            StoreParameters(1);
            return 0;
        }
        case 0x2e2: // char (handle) byte +0x71a
            CollectParameters(2);
            gPedPool->GetAtRef(gScriptParams[0].iParam)->m_nWeaponAccuracy = (char)gScriptParams[1].iParam;
            return 0;
        case 0x2e3: { // vehicle (handle) speed (|+0x44| * 50)
            CollectParameters(1);
            CVector* s = &((CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->m_vecMoveSpeed;
            gScriptParams[0].fParam = (float)(s->Magnitude() * 50.0);
            StoreParameters(1);
            return 0;
        }
        case 0x2e4: { // load cutscene (name)
            ReadTextLabel(file, 8);
            LoadCutscene(file);
            return 0;
        }
        case 0x2e5: // commands that do nothing (one shared body in the original, case label 0x484f0d)
        case 0x2e6:
        case 0x2f3:
        case 0x319:
            return 0;
        case 0x2e7: // 0x5cc460 (cutscene)
            Func_5cc460();
            return 0;
        case 0x2e8: // cutscene time in ms
            gScriptParams[0].iParam = Func_5cb440();
            StoreParameters(1);
            return 0;
        case 0x2e9: // 0x5cb480 (cutscene)
            result = HasCutsceneFinished() != 0;
            UpdateCompareFlag(result);
            return 0;
        case 0x2ea: // 0x4e0060 (cutscene)
            DeleteCutsceneData();
            return 0;
        case 0x2eb: // camera 0x518230 (restore jumpcut)
            gCamera.RestoreWithJumpCut();
            return 0;
        case 0x2ec: { // 0x485c38: collects 3 parameters, nothing else, compare flag untouched
            CollectParameters(3);
            return 0;
        }
        case 0x2ed: { // 0x485c4a: gPlayerInfos[gPlayerIndex].m_nTotalNumCollectables = param 0 (player info +0xc4)
            CollectParameters(1);
            gPlayerInfos[gPlayerIndex].m_nTotalNumCollectables = gScriptParams[0].iParam;
            return 0;
        }
        case 0x2ee: { // condition: box (x1, y1, z1, x2, y2, z2; sorted per axis) 0x76cae0; debug box
            CollectParameters(6);
            float x1 = gScriptParams[0].fParam, y1 = gScriptParams[1].fParam, z1 = gScriptParams[2].fParam;
            float x2 = gScriptParams[3].fParam, y2 = gScriptParams[4].fParam, z2 = gScriptParams[5].fParam;
            if (x1 > x2) {
                t = x1;
                x1 = x2;
                x2 = t;
            }
            if (y1 > y2) {
                t = y1;
                y1 = y2;
                y2 = t;
            }
            if (z1 > z2) {
                t = z1;
                z1 = z2;
                z2 = t;
            }
            result = false;
            if (Func_76cae0(x1, x2, y1, y2, z1, z2, 0))
                result = true;
            UpdateCompareFlag(result);
            if (gDbgScriptAreas)
                Func_48bfc0(x1, y1, z1, x2, y2, z2);
            return 0;
        }
        case 0x2f2: // condition: char (handle) model == param 1
            CollectParameters(2);
            result = false;
            if (gPedPool->GetAtRef(gScriptParams[0].iParam)->m_modelIndex == gScriptParams[1].iParam)
                result = true;
            UpdateCompareFlag(result);
            return 0;
        case 0x2f6: {
            CollectParameters(1);
            float a = (float)(gScriptParams[0].fParam * PI / 180.0);
            gScriptParams[0].fParam = sin(a);
            StoreParameters(1);
            return 0;
        }
        case 0x2f7: {
            CollectParameters(1);
            float a = (float)(gScriptParams[0].fParam * PI / 180.0);
            gScriptParams[0].fParam = cos(a);
            StoreParameters(1);
            return 0;
        }
        case 0x2f8: {
            CollectParameters(1);
            CMatrix* m = ((CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->m_matrix;
            a = m->up.x;
            b = m->up.y;
            float s = a * a + b * b;
            len = sqrt(s);
            gScriptParams[0].fParam = (a / len);
            StoreParameters(1);
            return 0;
        }
        case 0x2f9: {
            CollectParameters(1);
            CMatrix* m = ((CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->m_matrix;
            a = m->up.x;
            b = m->up.y;
            float s = a * a + b * b;
            len = sqrt(s);
            gScriptParams[0].fParam = (b / len);
            StoreParameters(1);
            return 0;
        }
        case 0x2fa: { // change garage type (name, type)
            ReadTextLabel(garage, 8);
            short g = FindGarageIndex(garage);
            CollectParameters(1);
            if (g >= 0)
                SetGarageType(g, (unsigned char)gScriptParams[0].iParam, 0);
            return 0;
        }
        case 0x2fd: { // timed message with two numbers (text, numbers params 0 / 1, time param 2, style param 3)
            ReadTextLabel(key, 8);
            char* t = gText.Get(key);
            CollectParameters(4);
            Func_6cbfa0(t, gScriptParams[2].iParam, (unsigned short)gScriptParams[3].iParam, gScriptParams[0].iParam, gScriptParams[1].iParam, -1, -1,
                        -1, -1, gHelpFlag != 0);
            gHelpFlag = 1;
            return 0;
        }
        case 0x2ff: { // print big with 3 numbers
            ReadTextLabel(key, 8);
            char* text = gText.Get(key);
            CollectParameters(5);
            Func_6cbe50(text, gScriptParams[3].iParam, (unsigned short)gScriptParams[4].iParam,
                        gScriptParams[0].iParam, gScriptParams[1].iParam, gScriptParams[2].iParam,
                        -1, -1, -1, gHelpFlag != 0);
            gHelpFlag = 1;
            return 0;
        }
        case 0x302: { // print big with 4 numbers
            ReadTextLabel(key, 8);
            char* text = gText.Get(key);
            CollectParameters(6);
            Func_6cbe50(text, gScriptParams[4].iParam, (unsigned short)gScriptParams[5].iParam,
                        gScriptParams[0].iParam, gScriptParams[1].iParam, gScriptParams[2].iParam,
                        gScriptParams[3].iParam, -1, -1, gHelpFlag != 0);
            gHelpFlag = 1;
            return 0;
        }
        case 0x303: { // print big with 4 numbers (key, n1..n4, time, style)
            ReadTextLabel(key, 8);
            char* text = gText.Get(key);
            CollectParameters(6);
            Func_6cbfa0(text, gScriptParams[4].iParam, (unsigned short)gScriptParams[5].iParam, gScriptParams[0].iParam, gScriptParams[1].iParam,
                        gScriptParams[2].iParam, gScriptParams[3].iParam, -1, -1, gHelpFlag != 0);
            gHelpFlag = 1;
            return 0;
        }
        case 0x308: { // print big with 6 numbers
            ReadTextLabel(key, 8);
            char* text = gText.Get(key);
            CollectParameters(8);
            Func_6cbe50(text, gScriptParams[6].iParam, (unsigned short)gScriptParams[7].iParam,
                        gScriptParams[0].iParam, gScriptParams[1].iParam, gScriptParams[2].iParam,
                        gScriptParams[3].iParam, gScriptParams[4].iParam, gScriptParams[5].iParam, gHelpFlag != 0);
            gHelpFlag = 1;
            return 0;
        }
        case 0x30c: // increment stat 0 by (int)
            CollectParameters(1);
            IncrementStat(0, (float)gScriptParams[0].iParam);
            return 0;
        case 0x30d: // set progress total (stat 1)
            CollectParameters(1);
            SetStatValue(1, (float)gScriptParams[0].iParam);
            return 0;
        case 0x317: // increment stat 0x92 by 1
            IncrementStat(0x92, 1.0f);
            return 0;
        case 0x318: { // mission name label (8 chars) copied to 0xc0bc28; stats 0x93 + 1, 0xb1 + stat 0xb0, 0xb0 = 0
            ReadTextLabel(mission, 8);
            gText.Get(mission);
            strncpy(gStatsC, mission, 8);
            IncrementStat(0x93, 1.0f);
            IncrementStat(0xb1, GetStatValue(0xb0));
            SetStatValue(0xb0, 0.0f);
            gLastMissionPassedTime = gTimeMs;
            return 0;
        }
        case 0x31a: // 0xbff250 0x549560
            gFireManager.RemoveAllScriptFires();
            return 0;
        case 0x31d: { // condition: char (handle) current weapon (+0x760) is param 1 (0x38 / 0x39: 0x4402a0)
            CollectParameters(2);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            result = false;
            if (ped) {
                int w = gScriptParams[1].iParam;
                if (w == 0x38 || w == 0x39) {
                    if (CDarkel::CheckDamagedWeaponType(ped->m_nLastWeaponDamage, w))
                        result = true;
                } else if (ped->m_nLastWeaponDamage == w)
                    result = true;
            }
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x31e: { // condition: vehicle (handle) weapon (+0x508) is param 1 (0x38 / 0x39: 0x4402a0)
            CollectParameters(2);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            result = false;
            if (v) {
                int w = gScriptParams[1].iParam;
                if (w == 0x38 || w == 0x39) {
                    if (CDarkel::CheckDamagedWeaponType(v->m_nLastWeaponDamageType, w))
                        result = true;
                } else if (v->m_nLastWeaponDamageType == w)
                    result = true;
            }
            UpdateCompareFlag(result);
            return 0;
        }
        default:
            return -1; // every other command: the original's out-of-range tail
    }
}

// 0x4864e0
void CPed::SetTargetReference(CEntity* target) {
    if (m_pTargetedObject)
        m_pTargetedObject->CleanUpOldReference(&m_pTargetedObject);
    m_pTargetedObject = target;
    if (target)
        target->RegisterReference(&m_pTargetedObject);
}

// 0x486520
void CPed::SetBit21(unsigned char a0) { bStayInSamePlace = a0; }

// script handle of a thing (type 8: ped group, index | generation << 16)
// 0x486550
int GetScriptHandle(unsigned index, char type) {
    int h = -1;
    if (type == 8)
        h = gGroupIds_c96758[index] << 16 | index;
    return h;
}

// a sphere by byte offset (the original walks the table by offset; an index loop makes the compiler walk a pointer)
static inline tScriptSphere* SphereAt_486570(unsigned off) { return &gScriptSpheres[off / 0x18]; }
// script spheres: a red marker set at each active one
// 0x486570
void DrawScriptSpheres() {
    for (unsigned off = 0; off < 16 * 0x18; off += 0x18) {
        if (SphereAt_486570(off)->m_bUsed)
            PlaceMarkerSet(SphereAt_486570(off)->m_nId, 1, &SphereAt_486570(off)->m_vCoords,
                           SphereAt_486570(off)->m_fRadius, 0xff, 0, 0, 0xe4, 0x800, 0.1f, 0);
    }
}

// adds (or with remove, takes out) an object (+0x2e clear) in the list
// 0x486690
void UpdateObjectList_486690(CEntity* obj, char remove) {
    bool found = false;
    unsigned short i = 0;
    if (obj->m_IplIndex)
        return;
    do {
        if (found)
            break;
        if (gObjects[i] == obj)
            found = true;
        else
            i++;
    } while (i < 20);
    if (found) {
        if (remove)
            gObjects[i] = 0;
        return;
    }
    if (remove)
        return;
    i = 0;
    do {
        if (found)
            break;
        if (!gObjects[i])
            found = true;
        else
            i++;
    } while (i < 20);
    if (found)
        gObjects[i] = obj;
}

// 0x486750
void RestoreScriptObjects() {
    CEntity** entry = gObjects;
    for (int i = 0; i < 20; ++i, ++entry) {
        if (*entry) {
            (*entry)->m_flags |= 0x80;
            (*entry)->m_flags |= 1;
            *entry = 0;
        }
    }
}

// 0x4867a0
char CRunningScript::ProcessCommands800To899(int command) {
    CMatrix mat; // function scope: its dtor (0x5b1130) runs at both exits
    CPhysical* fireEnt;
    switch (command) {
        case 0x321: { // damage a ped (handle) with a 1000-damage weapon-0x22 event
            CollectParameters(1);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            CDamageCalc calc(0, 1000.0f, 0x22, 9, false);
            CEventDamage ev(0, gTimeMs, 0x22, 9, 0, false, (ped->m_nPedFlags >> 8) & 1);
            if (ev.AffectsPed(ped))
                calc.ComputeDamageResponse((CEntity*)ped, &ev.response, true);
            else
                ev.response.field_a = 1;
            ped->GetIntelligence()->GetEventGroup()->Add(&ev, false);
            return 0;
        }
        case 0x323: { // vehicle flag +0x5ac bit 2 (vehicle, on)
            CollectParameters(2);
            CVehicle* veh = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam)
                ((CBoat*)veh)->m_nBoatFlags |= 4; // ANCHOR_BOAT: the original does not check the type
            else
                ((CBoat*)veh)->m_nBoatFlags &= 0xfb;
            return 0;
        }
        case 0x325: // start a script fire on a vehicle -> fire handle (its tail is shared with 0x326)
            CollectParameters(1);
            fireEnt = (CPhysical*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            goto script_fire;
        case 0x326: // start a script fire on a ped -> fire handle
            CollectParameters(1);
            fireEnt = (CPhysical*)gPedPool->GetAtRef(gScriptParams[0].iParam);
        script_fire: {
            CEntity* e = (CEntity*)fireEnt;
            CVector* cur = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
            float pos[3] = {cur->x, cur->y, cur->z};
            gScriptParams[0].iParam = gFireManager.StartScriptFire((CVector*)pos, fireEnt, 0.8f, 1, 0, 1);
            StoreParameters(1);
            return 0;
        }
        case 0x327: { // delete the last vehicle in the pool inside an area (x1, y1, x2, y2) with a model (-1 any) -> handle
            CollectParameters(5);
            int found = -1;
            int n = gVehiclePool->size;
            while (n > 0 && found == -1) {
                n--;
                if (gVehiclePool->IsFreeAt(n))
                    continue;
                CVehicle* veh = &gVehiclePool->objects[n];
                if (!veh)
                    continue;
                if (veh->GetVehicleAppearance() != 1 && veh->GetVehicleAppearance() != 2)
                    continue;
                if (veh->m_vehicleFlagBytes[0] & 1)
                    continue;
                int model = veh->m_modelIndex;
                if (model != gScriptParams[4].iParam && gScriptParams[4].iParam >= 0)
                    continue;
                if (!veh->CanBeDeleted())
                    continue;
                if (!((CEntity*)veh)->IsWithinArea(gScriptParams[0].fParam, gScriptParams[1].fParam, gScriptParams[2].fParam, gScriptParams[3].fParam))
                    continue;
                found = gVehiclePool->GetRef((CVehiclePoolSlot*)veh);
                veh->SetVehicleCreatedBy(2);
                if (missionCleanup)
                    MissionCleanUp.Add(found, 1);
            }
            gScriptParams[0].iParam = found;
            StoreParameters(1);
            return 0;
        }
        case 0x329:
        case 0x32c:
        case 0x37e:
        case 0x383:
            return 0;
        case 0x32a: { // camera call by the active camera's mode word (param 0)
            CollectParameters(1);
            unsigned short mode = gCamera.m_cams[gCamera.m_nActiveCam].m_nMode;
            if (mode == 4)
                gCamera.SetZoomValueFollowPedScript((unsigned short)gScriptParams[0].iParam);
            else if (mode == 0x12)
                gCamera.SetZoomValueCamStringScript((unsigned short)gScriptParams[0].iParam);
            return 0;
        }
        case 0x32b: { // create pickup with ammo (model, type, ammo, x, y, z) -> handle
            CollectParameters(6);
            int model = ModelParam_c7(gScriptParams[0].iParam);
            float x = gScriptParams[3].fParam, y = gScriptParams[4].fParam, z = gScriptParams[5].fParam;
            if (z <= -100.0)
                z = FindGroundZFor2DCoord(x, y) + 0.5;
            CPickups::GetActualPickupIndex(PeekIntParam());
            CVector pickupPos = CVector(x, y, z);
            gScriptParams[0].iParam = CPickups::GenerateNewOne(pickupPos, (short)model, (unsigned char)gScriptParams[1].iParam, gScriptParams[2].iParam, 0, false, 0);
            StoreParameters(1);
            return 0;
        }
        case 0x330: // player (index) info +0x14c flag
            CollectParameters(2);
            gPlayerInfos[gScriptParams[0].iParam].m_bDoesNotGetTired = gScriptParams[1].iParam != 0;
            return 0;
        // 0x329, 0x32c, 0x37e, 0x383: no code of their own, the label is the return-0 exit (0x4868b5), 0 parameters
        case 0x331: // 0x486c4a player (index) info +0x14d flag (m_bFastReload)
            CollectParameters(2);
            gPlayerInfos[gScriptParams[0].iParam].m_bFastReload = gScriptParams[1].iParam != 0;
            return 0;
        case 0x332: { // ped flag 0x40000 (ped, on)
            CollectParameters(2);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam)
                ped->m_nPedFlags |= 0x40000;
            else
                ped->m_nPedFlags &= 0xfffbffff;
            return 0;
        }
        case 0x335: // global byte 0x9e3a76 = param != 0
            CollectParameters(1);
            gRespraysAreFree = gScriptParams[0].iParam != 0;
            return 0;
        case 0x337: { // ped (handle) +0x1c bit 7 = param 1 (for the player also 0x93ea10)
            CollectParameters(2);
            CPed* p = gPedPool->GetAtRef(gScriptParams[0].iParam);
            if (p == (CPed*)FindPlayerPed(-1))
                gPlayerPedVisible = gScriptParams[1].iParam != 0;
            if (gScriptParams[1].iParam)
                p->m_flags |= 0x80;
            else
                p->m_flags &= ~0x80u;
            return 0;
        }
        case 0x338: { // vehicle flag +0x1c bit 7 (vehicle, on)
            CollectParameters(2);
            CVehicle* veh = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam)
                veh->m_flags |= 0x80;
            else
                veh->m_flags &= 0xffffff7f;
            return 0;
        }
        case 0x339: { // condition: any entity in the box (x1, y1, z1, x2, y2, z2, buildings, vehicles, peds, objects, dummies)
            CollectParameters(11);
            float* f = &gScriptParams[0].fParam;
            float x1 = f[0], y1 = f[1], z1 = f[2], x2 = f[3], y2 = f[4], z2 = f[5];
            if (x2 < x1) {
                float t = x1;
                x1 = x2;
                x2 = t;
            }
            if (y2 < y1) {
                float t = y1;
                y1 = y2;
                y2 = t;
            }
            if (z2 < z1) {
                float t = z1;
                z1 = z2;
                z2 = t;
            }
            CVector mx, mn;
            mx.x = x2;
            mx.y = y2;
            mx.z = z2;
            mn.x = x1;
            mn.y = y1;
            mn.z = z1;
            short count;
            FindObjectsIntersectingCube(&mn, &mx, &count, 2, 0, gScriptParams[6].iParam != 0, gScriptParams[7].iParam != 0, gScriptParams[8].iParam != 0, gScriptParams[9].iParam != 0, gScriptParams[10].iParam != 0);
            UpdateCompareFlag(count > 0);
            return 0;
        }
        case 0x33e: { // display text (x, y, key): fills the current line and moves to the next
            CollectParameters(2);
            char key[8];
            ReadTextLabel(key, 8);
            gText.Get(key);
            tScriptText* t = &IntroTextLines[gScriptTextIndex];
            t->Pos[0] = gScriptParams[0].fParam;
            t->Pos[1] = gScriptParams[1].fParam;
            strncpy(t->GXTKey, key, 8);
            t = &IntroTextLines[gScriptTextIndex];
            t->NumberToInsert1 = -1;
            t->NumberToInsert2 = -1;
            gScriptTextIndex++;
            return 0;
        }
        case 0x33f: { // text scale (x, y)
            CollectParameters(2);
            tScriptText* t = &IntroTextLines[gScriptTextIndex];
            t->Scale[0] = gScriptParams[0].fParam;
            t->Scale[1] = gScriptParams[1].fParam;
            return 0;
        }
        case 0x340: { // text colour (r, g, b, a)
            CollectParameters(4);
            tScriptText* t = &IntroTextLines[gScriptTextIndex];
            CRGBA c((unsigned char)gScriptParams[0].iParam, (unsigned char)gScriptParams[1].iParam,
                    (unsigned char)gScriptParams[2].iParam, (unsigned char)gScriptParams[3].iParam); // 0x72f340: the original builds a colour temporary
            t->Color[0] = c.r;
            t->Color[1] = c.g;
            t->Color[2] = c.b;
            t->Color[3] = c.a;
            return 0;
        }
        case 0x341: { // text flag +0xc
            CollectParameters(1);
            IntroTextLines[gScriptTextIndex].Justify = gScriptParams[0].iParam != 0;
            return 0;
        }
        case 0x342: { // text flag +0xd
            CollectParameters(1);
            IntroTextLines[gScriptTextIndex].IsCentered = gScriptParams[0].iParam != 0;
            return 0;
        }
        case 0x343: // text float +0x10
            CollectParameters(1);
            IntroTextLines[gScriptTextIndex].WrapX = gScriptParams[0].fParam;
            return 0;
        case 0x344: // 0x4870a5 text float +0x14 (CentreSize)
            CollectParameters(1);
            IntroTextLines[gScriptTextIndex].CentreSize = gScriptParams[0].fParam;
            return 0;
        case 0x345: { // text flag +0xe
            CollectParameters(1);
            IntroTextLines[gScriptTextIndex].HasBg = gScriptParams[0].iParam != 0;
            return 0;
        }
        case 0x348: { // text flag +0x1c
            CollectParameters(1);
            IntroTextLines[gScriptTextIndex].IsProportional = gScriptParams[0].iParam != 0;
            return 0;
        }
        case 0x349: // text int +0x28 (style)
            CollectParameters(1);
            IntroTextLines[gScriptTextIndex].FontStyle = gScriptParams[0].iParam;
            return 0;
        case 0x34d: { // rotate object (object, target heading, step, collision check): true once at the target
            CollectParameters(4);
            CEntity* obj = (CEntity*)gObjectPool->GetAtRef(gScriptParams[0].iParam);
            float h = (float)(obj->GetHeading() * 180.0 / PI);
            if (h < 0.0f)
                h = (float)(h + 360.0);
            float target = gScriptParams[1].fParam, step = gScriptParams[2].fParam;
#ifdef GTA_PORT
            // Port: the step was degrees per call, called per frame by SCM loops (docs/fps S3); scaled before
            // the cw/ccw clamp so the end heading stays exact.
            step *= PortK();
#endif
            bool result = false;
            if (target == h) {
                UpdateCompareFlag(1);
                return 0;
            }
            float cw = target - h;
            if (cw < 0.0f)
                cw = (float)(cw + 360.0);
            float ccw = h - target;
            if (ccw < 0.0f)
                ccw = (float)(ccw + 360.0);
            float nh;
            if (cw < ccw)
                nh = step > cw ? target : h + step;
            else
                nh = step > ccw ? target : h - step;
            if (gScriptParams[3].iParam) {
                // the model's box turned to the new heading at the object's position: anything in it = blocked (true)
                mat.SetRotateZ((float)(nh * PI / 180.0));
                CVector origin = *EntityPos_c7(obj);
                mat.AddTranslation(origin);
                CColModel* col = gModelInfos[obj->m_modelIndex]->m_pColModel; // the bounding box: min xyz, max xyz
                CVector c[4] = {CVector(col->m_vecMin.x, col->m_vecMin.y, col->m_vecMin.z), CVector(col->m_vecMax.x, col->m_vecMin.y, col->m_vecMax.z), CVector(col->m_vecMax.x, col->m_vecMax.y, col->m_vecMin.z), CVector(col->m_vecMin.x, col->m_vecMax.y, col->m_vecMax.z)};
                CVector t0, t1, t2, t3;
                c[0] = *MultiplyMatrixWithVector(&t0, &mat, &c[0]);
                c[2] = *MultiplyMatrixWithVector(&t1, &mat, &c[2]);
                c[1] = *MultiplyMatrixWithVector(&t2, &mat, &c[1]);
                c[3] = *MultiplyMatrixWithVector(&t3, &mat, &c[3]);
                float minX = c[0].x, maxX = c[0].x, minY = c[0].y, maxY = c[0].y;
                for (int i = 1; i < 4; i++) {
                    if (c[i].x < minX)
                        minX = c[i].x;
                    if (c[i].x > maxX)
                        maxX = c[i].x;
                    if (c[i].y < minY)
                        minY = c[i].y;
                    if (c[i].y > maxY)
                        maxY = c[i].y;
                }
                short count;
                Func_582350(&col->m_vecMin.x, &mat, &origin, minX, minY, maxX, maxY, &count, 2, 0, false, true, true, false, false); // vehicles and peds
                if (count > 0) {
                    result = true;
                    goto done_34d;
                }
            }
            obj->SetHeading((float)(nh * PI / 180.0));
            obj->UpdateRW();
            obj->UpdateRwFrame();
            if (nh == target)
                result = true;
        done_34d:
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x34e: { // condition: slide object (handle) towards (x, y, z) by up to (dx, dy, dz) per axis; true when
                      // there (or blocked: param 7, collision test, not written yet)
            CollectParameters(8);
            CObject* o = (CObject*)gObjectPool->GetAtRef(gScriptParams[0].iParam);
            CVector* cur = o->m_matrix ? &o->m_matrix->pos : (CVector*)&o->m_placement;
            float* f = &gScriptParams[0].fParam;
            float cx = cur->x, cy = cur->y, cz = cur->z;
            float tx = f[1], ty = f[2], tz = f[3];
#ifdef GTA_PORT
            // Port: the per-axis steps were distances per call, called per frame by SCM loops (docs/fps S2);
            // scaled before the clamp so the end point stays exact.
            {
                float k = PortK();
                f[4] *= k;
                f[5] *= k;
                f[6] *= k;
            }
#endif
            bool result = false;
            if (tx == cx && ty == cy && tz == cz) {
                result = true;
                goto done_34e;
            }
            float nx = tx, ny = ty, nz = tz;
            float d = cx - tx;
            if (d < 0.0f) {
                if (-d > f[4])
                    nx = f[4] + cx;
            } else if (d > f[4]) {
                nx = cx - f[4];
            }
            d = cy - ty;
            if (d < 0.0f) {
                if (f[5] < -d)
                    ny = f[5] + cy;
            } else if (f[5] < d) {
                ny = cy - f[5];
            }
            d = cz - tz;
            if (d < 0.0f) {
                if (f[6] < -d)
                    nz = f[6] + cz;
            } else if (f[6] < d) {
                nz = cz - f[6];
            }
            if (gScriptParams[7].iParam) {
                // the model's box at the new position (the object's matrix, the translation replaced): a vehicle or ped in it = blocked (true)
                mat = *o->m_matrix; // 0x5b1e10
                mat.pos.x = nx;
                mat.pos.y = ny;
                mat.pos.z = nz;
                CVector origin = CVector(nx, ny, nz);
                CColModel* col = gModelInfos[o->m_modelIndex]->m_pColModel; // the bounding box: min xyz, max xyz
                CVector c[4] = {CVector(col->m_vecMin.x, col->m_vecMin.y, col->m_vecMin.z), CVector(col->m_vecMax.x, col->m_vecMin.y, col->m_vecMax.z), CVector(col->m_vecMax.x, col->m_vecMax.y, col->m_vecMin.z), CVector(col->m_vecMin.x, col->m_vecMax.y, col->m_vecMax.z)};
                CVector t0, t1, t2, t3;
                c[0] = *MultiplyMatrixWithVector(&t0, &mat, &c[0]);
                c[2] = *MultiplyMatrixWithVector(&t1, &mat, &c[2]);
                c[1] = *MultiplyMatrixWithVector(&t2, &mat, &c[1]);
                c[3] = *MultiplyMatrixWithVector(&t3, &mat, &c[3]);
                float minX = c[0].x, maxX = c[0].x, minY = c[0].y, maxY = c[0].y;
                for (int i = 1; i < 4; i++) {
                    if (c[i].x < minX)
                        minX = c[i].x;
                    if (c[i].x > maxX)
                        maxX = c[i].x;
                    if (c[i].y < minY)
                        minY = c[i].y;
                    if (c[i].y > maxY)
                        maxY = c[i].y;
                }
                short count;
                Func_582350(&col->m_vecMin.x, &mat, &origin, minX, minY, maxX, maxY, &count, 2, 0, false, true, true, false, false);
                if (count > 0) {
                    result = true;
                    goto done_34e;
                }
            }
            {
                CVector np(nx, ny, nz);
                o->Teleport(np, 0); // vtable slot 14
            }
            result = tx == nx && ty == ny && tz == nz;
        done_34e:
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x34f: { // char (handle) created by script (+0x484 2): released to random (left in its car as is)
            CollectParameters(1);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            if (ped && ped->m_createdBy == 2) {
                if ((ped->m_nPedFlags & 0x100) && ped->m_pVehicle) {
                    RemoveThisPed(ped);
                } else {
                    ped->SetCharCreatedBy(1);
                    CPedGroup* grp = FindPedGroupOf(ped);
                    if (grp && grp->membership.IsFollower(ped))
                        grp->membership.RemoveMemberPed(ped);
                    gPedTypeCounts[0]--;
                    ped->m_nSecondPedFlags |= 8;
                    RemoveReferencesToDeletedObject((CEntity*)ped);
                }
            }
            if (missionCleanup)
                MissionCleanUp.Remove(gScriptParams[0].iParam, 2);
            return 0;
        }
        case 0x350: { // char (handle) flag 0x200000 (+0x46c) on / off
            CollectParameters(2);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam)
                ped->m_nPedFlags |= 0x200000;
            else
                ped->m_nPedFlags &= ~0x200000u;
            return 0;
        }
        case 0x356: { // condition: explosion of a type in the box (type, x1, y1, z1, x2, y2, z2)
            CollectParameters(7);
            float* f = &gScriptParams[0].fParam;
            float x1 = f[1], y1 = f[2], z1 = f[3], x2 = f[4], y2 = f[5], z2 = f[6];
            if (x2 < x1) {
                float t = x1;
                x1 = x2;
                x2 = t;
            }
            if (y2 < y1) {
                float t = y1;
                y1 = y2;
                y2 = t;
            }
            if (z2 < z1) {
                float t = z1;
                z1 = z2;
                z2 = t;
            }
            UpdateCompareFlag(ExplosionInBox_769710(gScriptParams[0].iParam, x1, x2, y1, y2, z1, z2));
            return 0;
        }
        case 0x35c: { // attach an object (handle) to a vehicle (handle) at an offset
            CollectParameters(5);
            CObject* obj = (CObject*)gObjectPool->GetAtRef(gScriptParams[0].iParam);
            CVehicle* veh = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[1].iParam);
            CVector off;
            off.x = gScriptParams[2].fParam;
            off.y = gScriptParams[3].fParam;
            off.z = gScriptParams[4].fParam;
            CPhysical::PlaceAttached((CPhysical*)veh, (CPhysical*)obj, off);
            return 0;
        }
        case 0x35d: { // object (handle) flag bit 9 on/off; off also drops the player's reference to it
            CollectParameters(2);
            CObject* obj = (CObject*)gObjectPool->GetAtRef(gScriptParams[0].iParam);
            CPlayerPed* player = gPlayerInfos[gPlayerIndex].m_ped;
            if (gScriptParams[1].iParam) {
                obj->SetObjectTargettable(1);
                return 0;
            }
            obj->SetObjectTargettable(0);
            CEntity** slot = (CEntity**)&player->m_pTargetedObject;
            if ((CEntity*)obj == *slot) {
                if (*slot)
                    (*slot)->CleanUpOldReference(slot);
                *slot = 0;
            }
            return 0;
        }
        case 0x35f: { // add to a ped's field +0x548 (ped, amount): a player is capped by its stat, others by 100; never below 0
            CollectParameters(2);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            float* v = &ped->m_fArmour;
            *v = (float)gScriptParams[1].iParam + *v;
            if (ped->IsPlayer()) {
                float max = (float)gPlayerInfos[Func_57d1a0(ped)].m_nMaxArmour;
                *v = max > *v ? *v : max;
            } else {
                *v = *v > 100.0 ? 100.0f : *v;
            }
            *v = 0.0f > *v ? 0.0f : *v;
            return 0;
        }
        case 0x360: { // garage (name): set state 3 (0x44ac40)
            char name[8];
            ReadTextLabel(name, 8);
            short i = FindGarageIndex(name);
            if (i >= 0)
                gGarages[i].OpenThisGarage();
            return 0;
        }
        case 0x361: { // garage (name): 0x44ac60
            char name[8];
            ReadTextLabel(name, 8);
            short g = FindGarageIndex(name);
            if (g >= 0)
                gGarages[g].CloseThisGarage();
            return 0;
        }
        case 0x362: { // warp char from car to (x, y, z)
            CollectParameters(4);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            float x = gScriptParams[1].fParam, y = gScriptParams[2].fParam, z = gScriptParams[3].fParam;
            if (z <= -100.0)
                z = FindGroundZFor2DCoord(x, y);
            ped->m_intelligence->FlushImmediately(true);
            z += ped->GetDistanceFromCentreOfMassToBase();
            CVector p;
            p.x = x;
            p.y = y;
            p.z = z;
            ped->Teleport(p, 0); // teleport (pos by value, 0)
            CVector q = p;
            ClearSpaceForMissionEntity(&q, ped);
            return 0;
        }
        case 0x363: { // object of a model nearest (x, y, z) within r: visible on / off (param 6)
            CollectParameters(6);
            CVector p;
            p.x = gScriptParams[0].fParam;
            p.y = gScriptParams[1].fParam;
            p.z = gScriptParams[2].fParam;
            if (p.z <= -100.0)
                p.z = FindGroundZFor2DCoord(p.x, p.y);
            float r = gScriptParams[3].fParam;
            float best = r + r;
            CEntity* nearest = 0;
            int model = ModelParam_c7(gScriptParams[4].iParam);
            short n;
            CEntity* found[16];
            CVector q = p;
            Func_57def0(model, &q, r, true, &n, 16, found, true, false, false, true, true);
            if (n == 0) {
                CVector q2 = p;
                Func_57e170(model, &q2, r, true, &n, 16, found);
            }
            for (unsigned short i = 0; i < n; i++) {
                CEntity* e = found[i];
                CVector d = *EntityPos_c7(e);
                d.x -= p.x;
                d.y -= p.y;
                d.z -= p.z;
                float dist = d.Magnitude();
                if (best > dist) {
                    best = dist;
                    nearest = e;
                }
            }
            if (!nearest)
                return 0;
            if (gScriptParams[5].iParam) {
                nearest->m_flags |= 0x81;
                UpdateObjectList_486690(nearest, 1);
            } else {
                nearest->m_flags &= ~0x81u;
                UpdateObjectList_486690(nearest, 0);
            }
            return 0;
        }
        case 0x364: { // condition: char (handle) 0x5fd2b0 (char param 1, 1)
            CollectParameters(2);
            CPed* a = gPedPool->GetAtRef(gScriptParams[0].iParam);
            CPed* b = gPedPool->GetAtRef(gScriptParams[1].iParam);
            UpdateCompareFlag(a->OurPedCanSeeThisEntity(b, true));
            return 0;
        }
        case 0x366: // condition: object (handle) 0x46f220
            CollectParameters(1);
            UpdateCompareFlag(((CEntity*)gObjectPool->GetAtRef(gScriptParams[0].iParam))->Func_46f220() != 0);
            return 0;
        case 0x36a: { // ped (handle) is set in as driver of a vehicle (handle)
            CollectParameters(2);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            CVehicle* veh = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[1].iParam);
            ped->GetIntelligence()->FlushImmediately(false);
            CTaskSimpleCarSetPedInAsDriver t(veh, 0);
            t.m_bWarpingInToCar = 1;
            t.ProcessPed(ped);
            return 0;
        }
        case 0x36d: { // timed message with two numbers (text, numbers params 0-1, time param 2, style param 3 - 1)
            char key[8];
            ReadTextLabel(key, 8);
            char* t = gText.Get(key);
            CollectParameters(4);
            Func_6cc080(t, gScriptParams[2].iParam, (unsigned short)(gScriptParams[3].iParam - 1), gScriptParams[0].iParam, gScriptParams[1].iParam, -1, -1, -1, -1);
            return 0;
        }
        case 0x373: // camera directly behind the player
            gCamera.SetCameraDirectlyBehindForFollowPed();
            return 0;
        case 0x376: { // create a random civilian (x, y, z) -> handle, standing still
            CollectParameters(3);
            int model = command;
            int type = 6;
            for (unsigned short n = 0; type != 5 && n < 5;) {
                model = ChooseCivilianModel(0, 0, -1, -1, -1, 0, 0, 0, 0);
                if (gModelInfos[model]->m_pRwObject)
                    type = ((CPedModelInfo*)gModelInfos[model])->m_nPedType;
                n++;
                if (type == 4)
                    break;
            }
            if (!gModelInfos[model]->m_pRwObject) {
                type = ((CPedModelInfo*)gModelInfos[7])->m_nPedType;
                model = 7;
            }
            CEntity* ped = new CCivilianPed(type, model);
            CTask* t = new CTaskSimpleStandStill(999999, true, false, 8.0f);
            ((CPed*)ped)->GetIntelligence()->GetTaskManager()->SetTask(t, 4, 0);
            ((CPed*)ped)->SetCharCreatedBy(2);
            ((CPed*)ped)->m_nPedFlags &= 0x7fffffff;
            CVector pos;
            pos.x = gScriptParams[0].fParam;
            pos.y = gScriptParams[1].fParam;
            pos.z = (gScriptParams[2].fParam <= -100.0 ? FindGroundZFor2DCoord(pos.x, pos.y) : gScriptParams[2].fParam) + 1.0f;
            ((CPed*)ped)->SetPosnV(&pos);
            ((CPed*)ped)->SetOrientation(0.0f, 0.0f, 0.0f);
            ClearSpaceForMissionEntity(&pos, ped);
            if (missionCleanup)
                ped->m_flags |= 0x40000;
            WorldAdd(ped);
            gPedTypeCounts[0]++; // the mission ped count
            gScriptParams[0].iParam = gPedPool->GetRef((CPed*)ped);
            StoreParameters(1);
            if (missionCleanup)
                MissionCleanUp.Add(gScriptParams[0].iParam, 2);
            return 0;
        }
        case 0x381: { // object move speed (object, x, y, z per second / 50)
            CollectParameters(4);
            CPhysical* obj = (CPhysical*)gObjectPool->GetAtRef(gScriptParams[0].iParam);
            obj->SetMoveSpeed((float)(gScriptParams[1].fParam / 50.0), (float)(gScriptParams[2].fParam / 50.0),
                              (float)(gScriptParams[3].fParam / 50.0));
            return 0;
        }
        // script text lines (0x44 each at 0xb08d40; gScriptTextIndex is the next one)
        case 0x382: { // object (handle) flag bit 0 (+0x1c) on / off
            CollectParameters(2);
            CObject* obj = (CObject*)gObjectPool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam)
                obj->m_flags |= 1;
            else
                obj->m_flags &= ~1u;
            return 0;
        }
        default:
            return -1; // every other command: the original's out-of-range tail
    }
}

// the reference counter of a script thing (and its in-use test)
static unsigned short* ScrRef_488(int i, unsigned char type) {
    switch (type) {
        case 0: return &gScriptSpheres[i].m_nUniqueId;
        case 1: return &gScriptFx[i].m_nId;
        case 2: return (&ScriptSearchLightArray[i].m_nId);
        case 3: return &gScrN[i].m_nId;
        case 4: return (&ScriptSequenceTaskArray[i].m_nId);
        case 5: return &gFireManager.records[i].ScriptReferenceIndex;
        case 6: return (unsigned short*)gScrPairs + i;
        case 7: GetDecisionMakers(); return &g_c97e3c[i];
        case 8: return &gGroupIds_c96758[i];
    }
    return 0;
}
// the reference of a script thing bumped (1..0xfffe) as a handle with index
static __forceinline int BumpScriptRef_488(unsigned short* r, int index) {
    *r = *r < 0xfffe ? *r + 1 : 1;
    return *r << 16 | index;
}
// a new handle for thing index of type: its reference bumped (1..0xfffe); type 4 marked in use
// 0x488ad0
int GetScriptThingHandle_488ad0(int index, unsigned char type) {
    switch (type) {
        case 0: return BumpScriptRef_488(&gScriptSpheres[index].m_nUniqueId, index);
        case 1: return BumpScriptRef_488(&gScriptFx[index].m_nId, index);
        case 2: return BumpScriptRef_488((&ScriptSearchLightArray[index].m_nId), index);
        case 3: return BumpScriptRef_488(&gScrN[index].m_nId, index);
        case 4: {
            int h = BumpScriptRef_488((&ScriptSequenceTaskArray[index].m_nId), index);
            ScriptSequenceTaskArray[index].m_bUsed = 1;
            return h;
        }
        case 5: return BumpScriptRef_488(&gFireManager.records[index].ScriptReferenceIndex, index);
        case 6: return BumpScriptRef_488((unsigned short*)gScrPairs + index, index);
        case 7: {
            // asm 0x488c56..0x488c8e: GetDecisionMakers is called four times (before the test,
            // on each side of it, and after the bump); order kept
            GetDecisionMakers();
            unsigned short* r = &g_c97e3c[index];
            if (*r < 0xfffe) {
                GetDecisionMakers();
                ++*r;
            } else {
                GetDecisionMakers();
                *r = 1;
            }
            GetDecisionMakers();
            return *r << 16 | index;
        }
        case 8: return BumpScriptRef_488(&gGroupIds_c96758[index], index);
    }
    return -1;
}

// the index of a script thing handle of type, -1 when stale or not in use
// 0x488d00
int GetActualScriptThingIndex(int handle, unsigned char type) {
    if (handle == -1)
        return -1;
    int i = handle & 0xffff;
    unsigned ref = (unsigned)handle >> 16;
    // the reference check and the in-use check of each type, in one switch (as the original)
    switch (type) {
        case 0:
            if (ref == gScriptSpheres[i].m_nUniqueId && gScriptSpheres[i].m_bUsed != 0)
                return i;
            return -1;
        case 1:
            if (ref == gScriptFx[i].m_nId && gScriptFx[i].m_bUsed != 0)
                return i;
            return -1;
        case 2:
            if (ref == ScriptSearchLightArray[i].m_nId && ScriptSearchLightArray[i].m_bUsed != 0)
                return i;
            return -1;
        case 3:
            if (ref == gScrN[i].m_nId && gScrN[i].m_bUsed != 0)
                return i;
            return -1;
        case 4:
            if (ref == ScriptSequenceTaskArray[i].m_nId && ScriptSequenceTaskArray[i].m_bUsed != 0)
                return i;
            return -1;
        case 5:
            if (ref == gFireManager.records[i].ScriptReferenceIndex && (gFireManager.records[i].m_flags & 2) != 0)
                return i;
            return -1;
        case 6:
            if (ref == *((unsigned short*)gScrPairs + i) && g_cc6090[i] != 0)
                return i;
            return -1;
        case 7:
            GetDecisionMakers();
            if (ref == g_c97e3c[i]) {
                GetDecisionMakers();
                if (g_c97e64[i] != 0)
                    return i;
            }
            return -1;
        case 8:
            if (ref == gGroupIds_c96758[i] && gPedGroupActive[i] != 0)
                return i;
            return -1;
        default:
            return -1;
    }
}

// 0x488f10
void RemoveScriptSphere(int handle) {
    int index = GetActualScriptThingIndex(handle, 0);
    if (index != -1) {
        gScriptSpheres[index].m_bUsed = false;
        gScriptSpheres[index].m_nId = 0;
    }
}

// the position of an entity: its matrix's (+0x30) or its placement's (+4)
static inline float* EntityPos_900(CEntity* e) {
    CPlaceable* p = (CPlaceable*)e;
    CMatrixLink* m = p->m_matrix;
    return m ? &m->pos.x : &p->m_placement.x;
}

// 0x488f60
char CRunningScript::ProcessCommands900To999(int command) {
    switch (command) {
        case 0x384: { // print big (text, text, time, style): the second text is the string inserted into the first
            char label[8];
            ReadTextLabel(label, 8);
            char* text = gText.Get(label);
            ReadTextLabel(label, 8);
            char* str = gText.Get(label);
            CollectParameters(2);
            ShowBigMessage(text, gScriptParams[0].iParam, (short)gScriptParams[1].iParam, str, gHelpFlag != 0);
            gHelpFlag = 1;
            return 0;
        }
        case 0x38a: { // is something in the box (centre x, y, z, half sizes x, y, z): 0x5825a0 finds up to 2
            CollectParameters(6);
            float x = gScriptParams[0].fParam, y = gScriptParams[1].fParam, z = gScriptParams[2].fParam;
            float rx = gScriptParams[3].fParam, ry = gScriptParams[4].fParam, rz = gScriptParams[5].fParam;
            float lx = x - rx, hx = x + rx;
            float ly = y - ry, hy = y + ry;
            float lz = z - rz, hz = z + rz;
            if (hx < lx) {
                float t = lx;
                lx = hx;
                hx = t;
            }
            if (hy < ly) {
                float t = ly;
                ly = hy;
                hy = t;
            }
            if (hz < lz) {
                float t = lz;
                lz = hz;
                hz = t;
            }
            CVector hi = CVector(hx, hy, hz);
            CVector lo = CVector(lx, ly, lz);
            short count;
            Func_5825a0(&lo, &hi, &count, 2, 0, true, true, true);
            UpdateCompareFlag(count > 0);
            return 0;
        }
        case 0x38c: { // object speed += (x, y, z) / 50
            CollectParameters(4);
            CObject* o = (CObject*)gObjectPool->GetAtRef(gScriptParams[0].iParam);
            float* vel = &o->m_vecMoveSpeed.x;
            vel[0] += gScriptParams[1].fParam / 50.0;
            vel[1] += gScriptParams[2].fParam / 50.0;
            vel[2] += gScriptParams[3].fParam / 50.0;
            return 0;
        }
        case 0x396: // byte 0xc0fed1 = param
            CollectParameters(1);
            gOnscreenTimer.m_bPaused = gScriptParams[0].iParam != 0;
            return 0;
        case 0x397: { // vehicle byte +0x42d bit 7 (param)
            CollectParameters(2);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam)
                v->m_vehicleLowerFlagBytes[1] |= 0x80;
            else
                v->m_vehicleLowerFlagBytes[1] &= 0x7f;
            return 0;
        }
        case 0x39c: { // vehicle flag (param): +0x868 bit 2 for the type 0, +0x614 bit 2 for the type 9
            CollectParameters(2);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            int type = v->m_nVehicleType;
            if (type == 0) {
                if (gScriptParams[1].iParam)
                    ((CAutomobile*)v)->m_autoFlags |= 4;
                else
                    ((CAutomobile*)v)->m_autoFlags &= 0xfb;
            } else if (type == 9) {
                if (gScriptParams[1].iParam)
                    ((CBike*)v)->m_bikeFlags |= 4;
                else
                    ((CBike*)v)->m_bikeFlags &= 0xfb;
            }
            return 0;
        }
        case 0x39f: { // vehicle heading faces (x, y): atan2 of its offset + pi/2, wrapped once
            CollectParameters(3);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            float* p = EntityPos_900((CEntity*)v);
            float dx = p[0] - gScriptParams[1].fParam;
            float dy = p[1] - gScriptParams[2].fParam;
            float h = GetATanOfXY(dx, dy) + HALF_PI;
            if (h > TWO_PI)
                h -= TWO_PI;
            ((CPlaceable*)v)->SetHeading(h);
            return 0;
        }
        case 0x3a1: { // red marker (x, y, z, size) drawn this frame, id from the script position
            CollectParameters(4);
            float x = gScriptParams[0].fParam, y = gScriptParams[1].fParam, z = gScriptParams[2].fParam;
            if (z <= -100.0)
                z = FindGroundZFor2DCoord(x, y);
            float pos[3] = {x, y, z};
            PlaceMarkerSet((intptr_t)this + (intptr_t)ip, 1, (CVector*)pos, gScriptParams[3].fParam, 0xff, 0, 0, 0xe4, 0x800, 0.1f, 0);
            return 0;
        }
        case 0x3a2: { // vehicle byte +0x36 bits 3.. = param (a vehicle of kind 2 slows down at its path node first)
            CollectParameters(2);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            if ((v->m_typeStatus & 0xf8) == 0x10 && gScriptParams[1].iParam != 2)
                SlowVehicleAtPathNode(v);
            v->m_typeStatus = (char)(((unsigned char)gScriptParams[1].iParam << 3) | (v->m_typeStatus & 7));
            return 0;
        }
        case 0x3aa: // takes 3 parameters, does nothing
            CollectParameters(3);
            return 0;
        case 0x3ab: { // vehicle byte +0x429 bit 7 (param)
            CollectParameters(2);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam)
                v->m_vehicleFlagBytes[1] |= 0x80;
            else
                v->m_vehicleFlagBytes[1] &= 0x7f;
            return 0;
        }
        case 0x3af: // byte 0x95c796 = (param == 0)
            CollectParameters(1);
            gIplLoadingDisabled = gScriptParams[0].iParam == 0;
            return 0;
        case 0x3b1: { // garage (name) record byte +0x4d is zero
            char gname[8];
            ReadTextLabel(gname, 8);
            short g = FindGarageIndex(gname);
            char r = 0;
            if (g >= 0 && IsField4dZero(g))
                r = 1;
            UpdateCompareFlag(r);
            return 0;
        }
        case 0x3b6: { // nearest building model (x, y, z, radius, from, to) changed; a negative model is an entry of the used-objects table
            CollectParameters(6);
            float x = gScriptParams[0].fParam, y = gScriptParams[1].fParam, z = gScriptParams[2].fParam;
            if (z <= -100.0)
                z = FindGroundZFor2DCoord(x, y);
            float radius = gScriptParams[3].fParam;
            CEntity* best = 0;
            int from = gScriptParams[4].iParam;
            float bestDist = radius + radius;
            if (from < 0)
                from = gUsedObjects[-from].nModelIndex;
            int to = gScriptParams[5].iParam;
            if (to < 0)
                to = gUsedObjects[-to].nModelIndex;
            CVector pos = CVector(x, y, z);
            CEntity* found[16];
            short count;
            Func_57def0(from, &pos, radius, true, &count, 0x10, found, true, false, false, false, false);
            if (count > 0) {
                for (unsigned short i = 0; i < count; i++) {
                    float* ep = EntityPos_900(found[i]);
                    CVector d = CVector(ep[0] - x, ep[1] - y, ep[2] - z);
                    float dist = d.Magnitude();
                    if (bestDist > dist) {
                        bestDist = dist;
                        best = found[i];
                    }
                }
                if (best) {
                    best->ReplaceModelIndex((short)to);
                    AddToBuildingSwapArray(best, from, to);
                }
            }
            return 0;
        }
        case 0x3b7: // byte 0xc100b5 = (param == 0)
            CollectParameters(1);
            gProcessCutsceneOnly = gScriptParams[0].iParam == 0;
            return 0;
        case 0x3ba: { // vehicles inside the box (two corners, sorted per axis) removed
            CollectParameters(6);
            float lx = gScriptParams[0].fParam, ly = gScriptParams[1].fParam, lz = gScriptParams[2].fParam;
            float hx = gScriptParams[3].fParam, hy = gScriptParams[4].fParam, hz = gScriptParams[5].fParam;
            if (hx < lx) {
                float t = lx;
                lx = hx;
                hx = t;
            }
            if (hy < ly) {
                float t = ly;
                ly = hy;
                hy = t;
            }
            if (hz < lz) {
                float t = lz;
                lz = hz;
                hz = t;
            }
            RemoveVehiclesInBox(lx, ly, lz, hx, hy, hz);
            return 0;
        }
        case 0x3bc: { // script sphere (x, y, z, radius): handle out (the old handle of the variable is only looked up)
            CollectParameters(4);
            float x = gScriptParams[0].fParam, y = gScriptParams[1].fParam, z = gScriptParams[2].fParam;
            if (z <= -100.0)
                z = FindGroundZFor2DCoord(x, y);
            float radius = gScriptParams[3].fParam;
            GetActualScriptThingIndex(PeekIntParam(), 0);
            CVector coords;
            coords.x = x;
            coords.y = y;
            coords.z = z;
            gScriptParams[0].iParam = AddScriptSphere((intptr_t)this + (intptr_t)ip, coords, radius);
            StoreParameters(1);
            return 0;
        }
        case 0x3bd: // remove script sphere (handle)
            CollectParameters(1);
            RemoveScriptSphere(gScriptParams[0].iParam);
            return 0;
        case 0x3c5: { // random car at (x, y, z) facing heading (degrees), unless 0x2d cars exist
            CollectParameters(4);
            if (gCarCounts[0] >= 0x2d) // count of cars, 0x2d at most for a script car
                return 0;
            int model = gAppropriateCars.ChooseModel(0, 1);
            if (model == -1)
                return 0;
            CEntity* v;
            switch (((CVehicleModelInfo*)gModelInfos[model])->m_nVehicleType - 1) {
                case 0:
                    v = (CEntity*)new CMonsterTruck(model, 1);
                    break;
                case 1:
                    v = (CEntity*)new CQuadBike(model, 1);
                    break;
                case 2:
                    v = (CEntity*)new CHeli(model, 1);
                    break;
                case 3:
                    v = (CEntity*)new CPlane(model, 1);
                    break;
                case 8: // sic: a failed allocation is used (+0x614 of null), as in the original
                    v = (CEntity*)new CBike(model, 1);
                    ((CBike*)v)->m_bikeFlags |= 0x10;
                    break;
                case 9:
                    v = (CEntity*)new CBmx(model, 1);
                    ((CBike*)v)->m_bikeFlags |= 0x10;
                    break;
                case 10:
                    v = (CEntity*)new CTrailer(model, 1);
                    break;
                default:
                    v = (CEntity*)new CAutomobile(model, 1, true);
                    break;
            }
            float x = gScriptParams[0].fParam, y = gScriptParams[1].fParam, z = gScriptParams[2].fParam;
            float h = ((CVehicle*)v)->GetHeightAboveRoad();
            CVector pos;
            pos.x = x;
            pos.y = y;
            pos.z = h + z;
            ((CPlaceable*)v)->SetPosnV(&pos);
            ((CPlaceable*)v)->SetHeading((float)(gScriptParams[3].fParam * PI / 180.0));
            ClearSpaceForMissionEntity(&pos, v);
            ((CVehicle*)v)->m_vehicleFlagBytes[0] &= 0xf7;
            ((CVehicle*)v)->m_vehicleFlagBytes[3] |= 2;
            v->m_typeStatus = (char)((v->m_typeStatus & 7) | 0x20);
            JoinCarWithRoadSystem((CVehicle*)v);
            if (((CVehicle*)v)->m_autoPilot.m_nCarMission != 0x39 && ((CVehicle*)v)->m_autoPilot.m_nCarMission != 0x3a)
                ((CVehicle*)v)->m_autoPilot.m_nCarMission = 0;
            ((CVehicle*)v)->m_vehicleFlagBytes[0] &= 0xef;
            ((CVehicle*)v)->m_autoPilot.m_speed = 9.0f;
            (*(char*)&((CVehicle*)v)->m_autoPilot.m_nTempAction) = 0;
            (*(char*)&((CVehicle*)v)->m_autoPilot.m_nCarDrivingStyle) = 0;
            ((CVehicle*)v)->m_autoPilot.m_nCruiseSpeed = 9;
            *(short*)&((CVehicle*)v)->m_autoPilot.m_nCurrentLane = 0; // +0x3b7: current + next lane (v is a vehicle: m_autoPilot used above)
            WorldAdd(v);
            return 0;
        }
        case 0x3c9: { // vehicle byte +0x42a bit 0
            CollectParameters(1);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            UpdateCompareFlag((v->m_vehicleFlagBytes[2] & 1) != 0);
            return 0;
        }
        case 0x3d3: { // nearest path node of (x, y, z): its position and heading in params 0..3, compare flag = found
            CollectParameters(3);
            float x = gScriptParams[0].fParam, y = gScriptParams[1].fParam, z = gScriptParams[2].fParam;
            if (z <= -100.0)
                z = FindGroundZFor2DCoord(x, y);
            CPathFind* path = &gPaths;
            CVector pos = CVector(x, y, z);
            int node = path->FindNodeClosestToCoors(pos, 0, 999999.9f, false, true, false, false, false).Raw();
            CVector np;
            bool ok;
            path->NodeCoors_454110(&np, node, &ok);
            char flag;
            if (ok) {
                gScriptParams[2].fParam = np.z;
                gScriptParams[0].fParam = np.x;
                gScriptParams[1].fParam = np.y;
                gScriptParams[3].fParam = gPaths.NodeHeading(node);
                flag = 1;
            } else {
                float zero = 0.0f;
                gScriptParams[0].iParam = *(int*)&zero;
                gScriptParams[1].iParam = *(int*)&zero;
                gScriptParams[2].iParam = *(int*)&zero;
                gScriptParams[3].iParam = *(int*)&zero;
                flag = 0;
            }
            StoreParameters(4);
            UpdateCompareFlag(flag);
            return 0;
        }
        case 0x3d6: { // clear big message (key)
            char key[8];
            ReadTextLabel(key, 8);
            RemoveBigMessage(gText.Get(key));
            return 0;
        }
        case 0x3dc: { // blip for a pickup (handle): the handle is only looked up, the blip (colour 6, display 3) out
            CollectParameters(1);
            CPickups::GetActualPickupIndex(gScriptParams[0].iParam);
            GetActualBlipArrayIndex(PeekIntParam());
            int blip = SetEntityBlip(7, gScriptParams[0].iParam, 6, 3, name);
            ChangeBlipScale(blip, 3);
            gScriptParams[0].iParam = blip;
            StoreParameters(1);
            return 0;
        }
        case 0x3cb: { // load scene (x, y, z)
            CollectParameters(3);
            float p[3] = {gScriptParams[0].fParam, gScriptParams[1].fParam, gScriptParams[2].fParam};
            StreamingDisableTimer();
            float q[3] = {p[0], p[1], p[2]};
            StreamingLoadScene(q);
            StreamingEnableTimer();
            return 0;
        }
        case 0x3a4: { // script name (lower case)
            char n[8];
            ReadTextLabel(n, 8);
            for (int k = 0; k < 8; k++)
                if (n[k] >= 'A' && n[k] <= 'Z')
                    n[k] += 0x20;
            strncpy(name, n, 8);
            return 0;
        }
        case 0x392: { // object dynamic (object, on): in / out of the moving list unless flag 4 (static) says it already is
            CollectParameters(2);
            CPhysical* obj = (CPhysical*)gObjectPool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam) {
                if (obj->m_flags & 4) {
                    obj->SetIsStatic(0);
                    obj->AddToMovingList();
                }
            } else if (!(obj->m_flags & 4)) {
                obj->SetIsStatic(1);
                obj->RemoveFromMovingList();
            }
            return 0;
        }
        case 0x3b0: { // garage (name) door state 1 or 4
            char name[8];
            ReadTextLabel(name, 8);
            short g = FindGarageIndex(name);
            char r = 0;
            if (g >= 0 && IsGarageDoorState1Or4(g))
                r = 1;
            UpdateCompareFlag(r);
            return 0;
        }
        case 0x3e5: { // print help (key); also to the brief once a help was shown before
            char key[8];
            ReadTextLabel(key, 8);
            char* text = gText.Get(key);
            if (gDisplayNonMiniGameHelpMessages || field_c8 || !gFlag) {
                SetHelpMessage(text, 0, false, false);
                if (gHelpFlag)
                    AddToBrief(text, -1, -1, -1, -1, -1, -1, 0);
            }
            gHelpFlag = 1;
            return 0;
        }
        case 0x3e6: // clear help
            SetHelpMessage(0, 1, false, false);
            return 0;
        case 0x3d5: { // clear this print (key)
            char key[8];
            ReadTextLabel(key, 8);
            Func_6cc460(gText.Get(key));
            return 0;
        }
        case 0x395: { // clear area (x, y, z, radius, flag)
            CollectParameters(5);
            CVector p;
            p.x = gScriptParams[0].fParam;
            p.y = gScriptParams[1].fParam;
            p.z = gScriptParams[2].fParam;
            if (p.z <= -100.0)
                p.z = FindGroundZFor2DCoord(p.x, p.y);
            CVector q = p;
            ClearArea(&q, gScriptParams[3].fParam, (unsigned char)gScriptParams[4].iParam != 0);
            return 0;
        }
        case 0x3e0:
        case 0x3e4: // current script text line: flag +0x23 / +0x24 (param)
            CollectParameters(1);
            (command == 0x3e0 ? IntroTextLines[gScriptTextIndex].IsDrawBeforeFade : IntroTextLines[gScriptTextIndex].HasRightJustify) = gScriptParams[0].iParam != 0;
            return 0;
        case 0x3c0: { // vehicle handle of the char's car (no save; garbage handle when not in one, as the original)
            CollectParameters(1);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            CVehicle* v = ((ped->m_nPedFlags & 0x100) ? ped->m_pVehicle : 0);
            gScriptParams[0].iParam = gVehiclePool->GetRef((CVehiclePoolSlot*)v);
            StoreParameters(1);
            return 0;
        }
        case 0x3d8: { // player ped (not in a car): stopped (move / turn speed 0), 0xc33997 set
            if (!FindPlayerPed(-1))
                return 0;
            if (((CPed*)FindPlayerPed(-1))->m_nPedFlags & 0x100)
                return 0;
            gMenu.field_5f = 1;
            CPed* p = (CPed*)FindPlayerPed(-1);
            p->m_vecMoveSpeed.x = 0.0f;
            p->m_vecMoveSpeed.y = 0.0f;
            p->m_vecMoveSpeed.z = 0.0f;
            p = (CPed*)FindPlayerPed(-1);
            p->m_vecTurnSpeed.x = 0.0f;
            p->m_vecTurnSpeed.y = 0.0f;
            p->m_vecTurnSpeed.z = 0.0f;
            return 0;
        }
        case 0x3d9: // neither 0xc33994 nor 0xc33997 set
            UpdateCompareFlag(!gMenu.InOptionsMenu && !gMenu.field_5f);
            return 0;
        case 0x394: // audio track 1 / 2 (+10), then 0x513320(1)
            CollectParameters(1);
            if (gScriptParams[0].iParam == 1 || gScriptParams[0].iParam == 2) {
                AudioEngine.PreloadBeatTrack(gScriptParams[0].iParam + 10);
                AudioEngine.PlayPreloadedBeatTrack(1);
            }
            return 0;
        case 0x38f: { // load sprite (slot, name) from the "script" txd
            CollectParameters(1);
            char n[16];
            ReadTextLabel(n, 0xf);
            for (int k = 0; k < 0xf; k++)
                if (n[k] >= 'A' && n[k] <= 'Z')
                    n[k] += 0x20;
            int slot = FindTxdSlot("script");
            PushCurrentTxd();
            SetCurrentTxd(slot);
            // the sprite index is 1-based: 0xb0c4bc + 4 * index.
            gScriptSprites[gScriptParams[0].iParam - 1].SetTexture(n);
            PopCurrentTxd();
            return 0;
        }
        case 0x390: { // load texture dictionary (name) into the "script" txd slot
            char n[8];
            ReadTextLabel(n, 8);
            char path[0x100];
            strcpy(path, "models\\txd\\");
            strncpy(path + 11, n, 8);
            strcat(path, ".txd");
            int slot = FindTxdSlot("script");
            if (slot == -1)
                slot = AddTxdSlot("script");
            LoadTxd(slot, path);
            AddTxdRef(slot);
            if (missionCleanup)
                MissionCleanUp.Add(1, 0xd);
            return 0;
        }
        case 0x391: // remove texture dictionary
            ReleaseScriptTxd();
            if (missionCleanup)
                MissionCleanUp.Remove(1, 0xd);
            return 0;
        case 0x3cf: // audio slot (1-based) load (id)
            CollectParameters(2);
            AudioEngine.PreloadMissionAudio((unsigned char)(gScriptParams[0].iParam - 1), gScriptParams[1].iParam);
            return 0;
        case 0x3d0: // audio slot (1-based) state is 1
            CollectParameters(1);
            UpdateCompareFlag(AudioEngine.GetMissionAudioLoadingStatus((unsigned char)(gScriptParams[0].iParam - 1)) == 1);
            return 0;
        case 0x38d: { // draw sprite (slot, centre x, y, w, h, r, g, b, a) in 640x448 units
            CollectParameters(9);
            float x = gScriptParams[1].fParam, y = gScriptParams[2].fParam;
            tScriptRectangle* e = &IntroRectangles[gScriptRectIndex];
            e->m_nType = 4;
            e->m_nTextureId = (short)(gScriptParams[0].iParam - 1);
            float w2 = (float)(gScriptParams[3].fParam * 0.5), h2 = (float)(gScriptParams[4].fParam * 0.5);
            double sx = gScreenW / 640.0, sy = gScreenH / 448.0;
            float t = x - w2;
            e->cornerA[0] = (float)(t * sx);
            t = y - h2;
            e->cornerA[1] = (float)(t * sy);
            t = x + w2;
            e->cornerB[0] = (float)(t * sx);
            t = y + h2;
            e->cornerB[1] = (float)(t * sy);
            e->m_nAngle = 0.0f;
            // the original builds the colour with the CRGBA ctor (0x72f340) and copies its four bytes
            CRGBA col((unsigned char)gScriptParams[5].iParam, (unsigned char)gScriptParams[6].iParam,
                      (unsigned char)gScriptParams[7].iParam, (unsigned char)gScriptParams[8].iParam);
            e->m_nTransparentColor[0] = col.r;
            e->m_nTransparentColor[1] = col.g;
            e->m_nTransparentColor[2] = col.b;
            e->m_nTransparentColor[3] = col.a;
            e->gxt1[0] = 0;
            gScriptRectIndex++;
            return 0;
        }
        case 0x38e: { // draw rectangle (centre x, y, w, h, r, g, b, a) in 640x448 units
            CollectParameters(8);
            float x = gScriptParams[0].fParam, y = gScriptParams[1].fParam;
            tScriptRectangle* e = &IntroRectangles[gScriptRectIndex];
            e->m_nType = 3;
            e->m_nTextureId = -1;
            float w2 = (float)(gScriptParams[2].fParam * 0.5), h2 = (float)(gScriptParams[3].fParam * 0.5);
            double sx = gScreenW / 640.0, sy = gScreenH / 448.0;
            float t = x - w2;
            e->cornerA[0] = (float)(t * sx);
            t = y - h2;
            e->cornerA[1] = (float)(t * sy);
            t = x + w2;
            e->cornerB[0] = (float)(t * sx);
            t = y + h2;
            e->cornerB[1] = (float)(t * sy);
            e->m_nAngle = 0.0f;
            CRGBA col((unsigned char)gScriptParams[4].iParam, (unsigned char)gScriptParams[5].iParam,
                      (unsigned char)gScriptParams[6].iParam, (unsigned char)gScriptParams[7].iParam);
            e->m_nTransparentColor[0] = col.r;
            e->m_nTransparentColor[1] = col.g;
            e->m_nTransparentColor[2] = col.b;
            e->m_nTransparentColor[3] = col.a;
            e->gxt1[0] = 0;
            gScriptRectIndex++;
            return 0;
        }
        case 0x38b: // load all requested models (counter suspended)
            SuspendCounter();
            LoadAllRequestedModels(false);
            ResumeCounter();
            return 0;
        case 0x3bf: { // player (index) ped +0x480 -> entity flag +0x1e bit 2 on (then 0x57fea0) / off
            CollectParameters(2);
            CPlayerPedData* q = gPlayerInfos[gScriptParams[0].iParam].m_ped->m_playerData;
            CWanted* e = q->m_pWanted;
            // the original has one call per arm, so the flag write and the call sit in both arms
            if (gScriptParams[1].iParam) {
                if (e) {
                    e->m_Flags |= 4;
                    Func_57fea0();
                } else {
                    ((CWanted*)0)->m_Flags |= 4; // sic: the original dereferences null here
                    Func_57fea0();
                }
            } else {
                if (e)
                    e->m_Flags &= 0xfb;
                else
                    ((CWanted*)0)->m_Flags &= 0xfb; // sic: the original dereferences null here
            }
            return 0;
        }
        case 0x3d1: // audio slot (1-based) 0x513450
            CollectParameters(1);
            AudioEngine.PlayLoadedMissionAudio((unsigned char)(gScriptParams[0].iParam - 1));
            return 0;
        case 0x3d2: // audio slot (1-based) 0x513460
            CollectParameters(1);
            UpdateCompareFlag(AudioEngine.IsMissionAudioSampleFinished((unsigned char)(gScriptParams[0].iParam - 1)));
            return 0;
        case 0x3ca: // object (handle) exists
            CollectParameters(1);
            UpdateCompareFlag(gObjectPool->GetAtRef(gScriptParams[0].iParam) != 0);
            return 0;
        case 0x3e7: // flash hud object
            CollectParameters(1);
            gFlashItem = (short)gScriptParams[0].iParam;
            return 0;
        case 0x3de: // population density multiplier
            CollectParameters(1);
            gPedDensityMultiplier = gScriptParams[0].fParam;
            return 0;
        case 0x3a7:
        case 0x3a8: // (one parameter, ignored)
            CollectParameters(1);
            return 0;
        case 0x393: { // char (handle) anim (label) speed (+0x24) = param
            CollectParameters(1);
            CPed* p = gPedPool->GetAtRef(gScriptParams[0].iParam);
            char name[0x18];
            ReadTextLabel(name, 0x18);
            CAnimBlendAssociation* a = (CAnimBlendAssociation*)GetAnimAssociation_4e0780(p->m_rwObject, name);
            CollectParameters(1);
            if (a)
                a->speed = gScriptParams[0].fParam;
            return 0;
        }
        case 0x3d7: { // audio 0x5134a0 (slot param 0 - 1, at x, y, z)
            CollectParameters(4);
            float pos[3] = {gScriptParams[1].fParam, gScriptParams[2].fParam, gScriptParams[3].fParam};
            AudioEngine.SetMissionAudioPosition((unsigned char)(gScriptParams[0].iParam - 1), pos);
            return 0;
        }
        case 0x3ad: // 0x746350 (param != 0); two call sites in the original, one per flag value
            CollectParameters(1);
            if (gScriptParams[0].iParam)
                Func_746350(1);
            else
                Func_746350(0);
            return 0;
        case 0x3a3: // condition: char (handle) +0x598 entity: 0x43cc30 false
            CollectParameters(1);
            UpdateCompareFlag(!IsPedTypeFemale(gPedPool->GetAtRef(gScriptParams[0].iParam)->m_pedType));
            return 0;
        case 0x39e: { // char (handle) +0x46c bit 29 = param 1
            CollectParameters(2);
            unsigned* f = &gPedPool->GetAtRef(gScriptParams[0].iParam)->m_nPedFlags;
            if (gScriptParams[1].iParam)
                *f |= 0x20000000;
            else
                *f &= 0xdfffffff;
            return 0;
        }
        case 0x3c4: { // on-screen counter (variable, type param, label) via 0xc0fd80 0x450610
            unsigned short var = GetIndexOfGlobalVariable();
            CollectParameters(1);
            char label[8];
            ReadTextLabel(label, 8);
            gText.Get(label); // result unused, as in the original
            gOnscreenTimer.AddCounter(var, (unsigned short)gScriptParams[0].iParam, label, 0);
            return 0;
        }
        case 0x3c7: // player wanted +0x14 = param (float)
            CollectParameters(1);
            FindPlayerWanted(-1)->m_Multiplier = gScriptParams[0].fParam;
            return 0;
        case 0x3c8: // camera 0x5184c0
            gCamera.SetCameraDirectlyInFrontForFollowPed_CamOnAString();
            return 0;
        case 0x3cc: // 0xb08408 0x46aad0 (param 0, param 1, param 2, 0 x 5)
            CollectParameters(3);
            gStuckCars.AddCarToCheck(gScriptParams[0].iParam, gScriptParams[1].fParam, gScriptParams[2].iParam, 0, 0, 0, 0, 0);
            return 0;
        case 0x3cd: // 0xb08408 0x468a80 (param)
            CollectParameters(1);
            gStuckCars.RemoveCarFromCheck(gScriptParams[0].iParam);
            return 0;
        case 0x3ce: // condition: 0xb08408 0x468af0 (param)
            CollectParameters(1);
            UpdateCompareFlag(gStuckCars.HasCarBeenStuckForAWhile(gScriptParams[0].iParam));
            return 0;
        case 0x3c3: { // on-screen timer (variable, direction param, label) via 0xc0fd80 0x4505c0
            unsigned short var = GetIndexOfGlobalVariable();
            CollectParameters(1);
            bool down = gScriptParams[0].iParam != 0;
            char label[8];
            ReadTextLabel(label, 8);
            gText.Get(label); // result unused, as in the original
            gOnscreenTimer.AddClock(var, label, down);
            return 0;
        }
        case 0x3e3: // the current script rect's +4 flag = param
            CollectParameters(1);
            IntroRectangles[gScriptRectIndex].m_bDrawBeforeFade = gScriptParams[0].iParam != 0;
            return 0;
        case 0x3a9: // commands that do nothing (one shared body in the original, case label 0x489013)
        case 0x3d4:
        case 0x3da:
        case 0x3df:
        case 0x3e1:
            return 0;
        default:
            return -1; // every other command: the original's out-of-range tail
    }
}

// condition result: NOT flag applied; andOrState 1..8 = AND of the next n conditions, 21..28 = OR
// 0x48af00
void CRunningScript::UpdateCompareFlag(char flag) {
    if (notFlag)
        flag = !flag;
    unsigned short st = andOrState;
    if (st == 0) {
        condResult = flag;
        return;
    }
    // Keep the original lower- and upper-bound comparisons separate.
    if (st >= 1) {
        __assume(st <= 0xffff);
        if (st <= 8) {
            condResult &= flag;
            if (st == 1) {
                andOrState = 0;
                return;
            }
            goto decrement;
        }
    }
    if (st >= 0x15) {
        __assume(st <= 0xffff);
        if (st <= 0x1c) {
            condResult |= flag;
            if (st == 0x15) {
                andOrState = 0;
                return;
            }
            goto decrement;
        }
    }
    return;

decrement:
    andOrState = st - 1;
}

// mission script with the wasted / busted check: on player death or arrest the gosub stack unwinds
// to its first return address and $ONMISSION is cleared
// 0x48af80
void CRunningScript::DoDeathArrestCheck() {
    if (!deathArrestCheck || !gOnAMissionFlag || *(int*)(gScriptSpace + gOnAMissionFlag) != 1)
        return;
    CPlayerInfo* p = &gPlayerInfos[gPlayerIndex];
    if (!p->IsWasted() && !gPlayerInfos[gPlayerIndex].IsBusted())
        return;
    while (sp > 1)
        sp--;
    sp--;
    ip = stack[sp];
    ClearScriptTimers();
    *(int*)(gScriptSpace + gOnAMissionFlag) = 0;
    wastedOrBusted = 1;
    wakeTime = 0;
}

// the state of a pad's button (0..19: the words at +0..+0x26 of the pad's new state), 0 otherwise
// 0x48b040
short CRunningScript::GetPadState(unsigned short pad, unsigned short button) {
    CPad* s = CPad::GetPad(pad);
    switch (button) {
        case 0: return s->NewState.LeftStickX;
        case 1: return s->NewState.LeftStickY;
        case 2: return s->NewState.RightStickX;
        case 3: return s->NewState.RightStickY;
        case 4: return s->NewState.LeftShoulder1;
        case 5: return s->NewState.LeftShoulder2;
        case 6: return s->NewState.RightShoulder1;
        case 7: return s->NewState.RightShoulder2;
        case 8: return s->NewState.DPadUp;
        case 9: return s->NewState.DPadDown;
        case 10: return s->NewState.DPadLeft;
        case 11: return s->NewState.DPadRight;
        case 12: return s->NewState.Start;
        case 13: return s->NewState.Select;
        case 14: return s->NewState.ButtonSquare;
        case 15: return s->NewState.ButtonTriangle;
        case 16: return s->NewState.ButtonCross;
        case 17: return s->NewState.ButtonCircle;
        case 18: return s->NewState.ShockButtonL;
        case 19: return s->NewState.ShockButtonR;
    }
    return 0;
}

// 0x48b350
void ScriptDebugLine3D(float x1, float y1, float z1, float x2, float y2, float z2, unsigned color1, unsigned color2) {}

// the area (x1, y1)-(x2, y2) at z (<= -100: 2 m above the ground at its centre) highlighted by marker id
// 0x48b370
void HighlightImportantArea(intptr_t id, float x1, float y1, float x2, float y2, float z) {
    // the original keeps min/max in the parameter slots: x2 = maxX, x1 = maxY, y1 = minY
    float minX, minY;
    if (x2 < x1) {
        minX = x2;
        x2 = x1;
    } else minX = x1;
    if (y2 < y1) {
        minY = y2;
        x1 = y1;
    } else {
        minY = y1;
        x1 = y2;
    }
    y1 = minY;
    CVector c;
    c.x = (x2 + minX) * 0.5;
    c.y = (x1 + y1) * 0.5;
    c.z = z <= -100.0 ? FindGroundZFor2DCoord(c.x, c.y) + 2.0 : z;
    RenderIndicatorShadow(id, 2, 0, &c, x2 - c.x, 0.0f, 0.0f, c.y - x1, 0);
}

// a ped (or the vehicle it is in) standing still
// 0x48b640
bool IsPedStopped(CPed* ped_) {
    CPed* ped = ped_;
    if ((ped->m_nPedFlags & 0x100) && ped->m_pVehicle) {
        if (ped->m_pVehicle->m_movedDistance <= gTimeStep * 0.009999999776482582)
            return true;
        return false;
    }
    if (ped->IsPlayer()) {
        if (GetAssociation(ped->m_rwObject,6) || GetAssociation(ped->m_rwObject,7) ||
            GetAssociation(ped->m_rwObject,0x74) || GetAssociation(ped->m_rwObject,0x76))
            return false;
    }
    if (ped->m_nMoveState < 4 && !(ped->m_nPedFlags & 0x600) && ((*(char*)&ped->m_nPedFlags) & 1) && // sic: byte read (0x48b640 matches)
        ped->m_fAnimMovingShiftLocalX == 0.0f && ped->m_fAnimMovingShiftLocalY == 0.0f)
        return true;
    return false;
}

// a vehicle is stopped: its speed (+0xd4) at most 0.01 of the (smaller of the two) time steps
// 0x48b730
bool IsVehicleStopped(CVehicle* veh) {
    float s = ((CPhysical*)veh)->m_movedDistance;
    *(float*)&veh = gTimeStep < gTimeStepMin ? gTimeStep : gTimeStepMin; // sic: x87 unordered comparison selects the second operand
    if (s <= *(float*)&veh * 0.009999999776482582)
        return true;
    return false;
}

// a script ped deleted: the car it drives handed to the traffic (or it leaves the one it rides in)
// 0x48b780
void RemoveThisPed(CPed* ped_) {
    CPed* ped = ped_;
    if (!ped)
        return;
    bool mission = ped->m_createdBy == 2;
    CVehicle* v;
    if ((ped->m_nPedFlags & 0x100) && (v = ped->m_pVehicle)) {
        if (v->m_driver == ped) {
            v->RemoveDriver(0);
            CVehicle* w = ped->m_pVehicle;
            w->m_typeStatus = w->m_typeStatus & 7 | 0x20;
            if (ped->m_pVehicle->m_nDoorLock == 5)
                ped->m_pVehicle->m_nDoorLock = 1;
            if (ped->m_pedType == 6 && ped->m_pVehicle->IsLawEnforcementVehicle())
                ped->m_pVehicle->ChangeLawEnforcerState(0);
        } else {
            v->RemovePassenger(ped_);
        }
    }
    RemoveReferencesToDeletedObject((CEntity*)ped);
    delete ped; // vtable slot 0 (deleting destructor), as the original
    if (mission)
        gPedTypeCounts[0]--;
}

static int TaskType_g1(CTask* t) { return t->GetTaskType(); } // vtable slot 4
// a script ped (created by 2) handed back to the population: random-created again, its car (if it drives)
// left to the traffic, out of its group, then a wander task (after leaving the car) unless one is running
// 0x48b840
void CleanUpThisPed(CPed* ped_) {
    CPed* ped = ped_;
    bool wander = true;
    if (!ped || ped->m_createdBy != 2)
        return;
    ped->SetCharCreatedBy(1);
    if (ped->m_nFourthPedFlags & 0x10) {
        gPedTypeCounts[0]--;
        return;
    }
    CVehicle* v;
    if ((ped->m_nPedFlags & 0x100) && (v = ped->m_pVehicle) && ped == v->m_driver) {
        wander = false;
        int st = v->m_nVehicleSubType;
        if (st == 3) { // a helicopter
            if (v->m_autoPilot.m_nCarMission != 0x39 && v->m_autoPilot.m_nCarMission != 0x3a)
                v->m_autoPilot.m_nCarMission = 0x14;
            struct {
                float x, y, z;
            } tgt = {10000.0f, -10000.0f, 1000.0f};
            *(decltype(tgt)*)&v->m_autoPilot.m_vecDestinationCoors = tgt;
            ((CHeli*)v)->m_fMinAltitude = 1000.0f;
            ((CHeli*)v)->m_fMaxAltitude = 1000.0f;
        } else if (st == 4) { // a plane
            if (v->m_autoPilot.m_nCarMission != 0x39 && v->m_autoPilot.m_nCarMission != 0x3a)
                v->m_autoPilot.m_nCarMission = 0x16;
            struct {
                float x, y, z;
            } tgt = {10000.0f, 10000.0f, 1000.0f};
            *(decltype(tgt)*)&v->m_autoPilot.m_vecDestinationCoors = tgt;
            ((CPlane*)v)->m_minAltitude = 1000.0f;
            ((CPlane*)v)->m_maxAltitude = 1000.0f;
        } else if (v->m_nVehicleType == 0 || v->m_nVehicleType == 9) {
            JoinCarWithRoadSystem(v);
            v = ped->m_pVehicle;
            if (v->m_autoPilot.m_nCarMission != 0x39 && v->m_autoPilot.m_nCarMission != 0x3a)
                v->m_autoPilot.m_nCarMission = 1;
        }
    }
    ped->m_nPedFlags &= 0xffdfffff;
    CPedGroup* g = FindPedGroupOf(ped_);
    if (g && g->membership.IsFollower(ped))
        g->membership.RemoveMemberPed(ped);
    if (wander) {
        // the ((char*)ped)'s intelligence is re-read for each use (the original does not keep it in a register)
        if ((ped->m_nPedFlags & 0x100) && ped->m_pVehicle) {
            CEventScriptCommand* e = (CEventScriptCommand*)ped->GetIntelligence()->GetEventGroup()->GetEventOfType(0x20);
            if (e && e->m_task && TaskType_g1(e->m_task) == 0xf4)
                goto done;
            CTask* t = ped->GetIntelligence()->m_TaskMgr.primary[3];
            if (t && TaskType_g1(t) == 0xf4)
                goto done;
            CTaskComplexSequence* seq = new CTaskComplexSequence();
            CTask* leave = new CTaskComplexLeaveAnyCar(0, true, false);
            CTask* w = GetWanderTaskByPedType(ped_);
            seq->AddTask(leave);
            seq->AddTask(w);
            CEventScriptCommand ev(3, seq, false);
            ped->GetIntelligence()->GetEventGroup()->Add((CEvent*)(&ev), false);
        } else {
            CEventScriptCommand* e = (CEventScriptCommand*)ped->GetIntelligence()->GetEventGroup()->GetEventOfType(0x20);
            if (e && e->m_task && TaskType_g1(e->m_task) == 0x390)
                goto done;
            CTask* t = ped->GetIntelligence()->m_TaskMgr.primary[3];
            if (t && TaskType_g1(t) == 0x390)
                goto done;
            CTask* w = GetWanderTaskByPedType(ped_);
            CEventScriptCommand ev(3, w, false);
            ped->GetIntelligence()->GetEventGroup()->Add((CEvent*)(&ev), false);
        }
    }
done:
    gPedTypeCounts[0]--;
}

// a script vehicle (created by 2) handed back to the traffic
// 0x48bba0
void CleanUpThisVehicle(CVehicle* v) {
    if (!v || v->m_nCreatedBy != 2)
        return;
    v->m_vehicleFlagBytes[0] &= 0xf7;
    v->m_physicalFlags &= 0xffffdffb;
    RemoveKeptCar((CEntity*)v);
    StopPlaybackOfVehicle(v);
    v->SetVehicleCreatedBy(1);
}

// a mission object (created by 2 or 6) is handed back to the world as a temp object (created by 3, removed
// after 20000 s)
// 0x48bbe0
void ReleaseMissionObject(CObject* o_) {
    CObject* o = o_;
    if (!o || (o->m_objectType != 2 && o->m_objectType != 6))
        return;
    o->m_objectType = 3;
    o->m_removalTime = gTimeMs + 20000000;
    o->m_objectFlags &= 0xffffff7f;
    o->m_vehicleModelIndex = -1;
    gNumTempObjects++;
}

// the used-objects segment: names of the script's object models
// 0x48bc30
void ReadUsedObjects() {
    char* p = gScriptSpace + ScmJumpTarget(0) + 8;
    unsigned short n = *(unsigned short*)p;
    p += 4;
    gNumUsedObjects = n;
    for (unsigned short i = 0; i < n; i++) {
        for (int k = 0; k < 0x18; k++)
            gUsedObjects[i].szModelName[k] = *p++;
        gUsedObjects[i].nModelIndex = 0;
    }
}
// their model ids
// 0x48bc80
void ResolveUsedObjects() {
    for (unsigned short i = 1; i < gNumUsedObjects; i++) {
        gUsedObjects[i].nModelIndex = -1;
        GetModelInfoByName(gUsedObjects[i].szModelName, &gUsedObjects[i].nModelIndex);
    }
}
// the mission segment (second jump): sizes and mission offsets
// 0x48bcd0
void ReadMissionInfo() {
    CMissionSegmentHeader* h = (CMissionSegmentHeader*)(gScriptSpace + ScmJumpTarget(ScmJumpTarget(0)) + 8);
    unsigned short ex = h->numExclusive;
    gMainScriptSize = h->mainScriptSize;
    gLargestMissionScriptSize = h->largestMission;
    short nm = h->numMissions;
    gNumExclusive = ex;
    gLargestNumberOfMissionScriptLocalVariables = h->largestExclusive;
    int* offsets = h->missionOffsets;
    gNumberOfMissionScripts = nm;
    for (unsigned short i = 0; i < nm; i++) {
        gMissionOffsets[i] = *offsets++;
    }
}

// a debug square (x1, y1)-(x2, y2): its corners found on the ground; the drawing is compiled out
// 0x48bd40
void DrawDebugSquare(float x1, float y1, float x2, float y2) {
    CColPoint cp;
    CEntity* hit;
    CVector c1, c2, c3, c4;
    c1.x = x1;
    c1.y = y1;
    c1.z = -1000.0f;
    ProcessVerticalLine(&c1, 1000.0f, &cp, &hit, true, false, false, false, true, false, 0);
    c1.z = cp.point.z + 2.0;
    c2.x = x2;
    c2.y = y1;
    c2.z = -1000.0f;
    ProcessVerticalLine(&c2, 1000.0f, &cp, &hit, true, false, false, false, true, false, 0);
    c2.z = cp.point.z + 2.0;
    c3.x = x2;
    c3.y = y2;
    c3.z = -1000.0f;
    ProcessVerticalLine(&c3, 1000.0f, &cp, &hit, true, false, false, false, true, false, 0);
    c3.z = cp.point.z + 2.0;
    c4.x = x1;
    c4.y = y2;
    c4.z = -1000.0f;
    ProcessVerticalLine(&c4, 1000.0f, &cp, &hit, true, false, false, false, true, false, 0);
}

static inline CVector* PosOf_48b(CEntity* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }
// the entity is moved to pos for the test: every deletable vehicle (with its driver and passengers) and
// deletable non-player ped (within the entity's bounding radius) that collides with it is removed; then
// the entity goes back
// 0x48bfe0
void ClearSpaceForMissionEntity(const CVector* pos, CEntity* e) {
    if (!(gColPointsGuard_b0d040 & 1))
        gColPointsGuard_b0d040 |= 1;
    float r = gModelInfos[e->m_modelIndex]->m_pColModel->m_boundSphere.m_radius;
    short n = 0;
    CEntity* found[16];
    FindObjectsInRange((CVector*)pos, r, false, &n, 16, found, false, true, true, false, false);
    if (n <= 0)
        return;
    for (unsigned short i = 0; i < n; i++) {
        CEntity* o = found[i];
        if (o != e && (o->m_typeStatus & 7) == 3 && (((CPed*)o)->m_nPedFlags & 0x100))
            found[i] = 0;
    }
    CVector old = *PosOf_48b(e);
    if (e->m_matrix)
        e->m_matrix->pos = *pos;
    else {
        e->m_placement.x = pos->x;
        e->m_placement.y = pos->y;
        e->m_placement.z = pos->z;
    }
    for (unsigned short i = 0; i < n; i++) {
        CEntity* o = found[i];
        if (o == e || !o)
            continue;
        CColModel* cm = e->GetColModel();
        CColData* data = cm->m_pColData;
        if (!data)
            continue;
        float lines = (float)data->m_nNoOfLines;
        if (data->m_nNoOfLines > 0)
            data->m_nNoOfLines = 0;
        // GetMatrix (0x410120) inlined, as in the original: allocate the matrix on first use, then copy the placement into it
        if (!o->m_matrix) {
            o->AllocateMatrix();
            o->m_placement.UpdateMatrix((CMatrix*)o->m_matrix);
        }
        if (!e->m_matrix) {
            e->AllocateMatrix();
            e->m_placement.UpdateMatrix((CMatrix*)e->m_matrix);
        }
        CMatrix* mo = (CMatrix*)o->m_matrix;
        CMatrix* me = (CMatrix*)e->m_matrix;
        int hits = ProcessColModels(me, cm, mo, o->GetColModel(), gColPoints_b0cac0, 0, 0, 0);
        if (lines > 0.0f)
            data->m_nNoOfLines = (char)(int)lines;
        if (hits <= 0)
            continue;
        CEntity* b = o;
        int type = o->m_typeStatus & 7;
        if (type == 2) {
            CVehicle* bv = (CVehicle*)o;
            if ((bv->m_vehicleFlagBytes[0] & 8) ||!((CVehicle*)o)->CanBeDeleted())
                continue;
            CPed** driver = &bv->m_driver;
            if (*driver) {
                RemovePedFromWorld(*driver);
                if (*driver)
                    o->CleanUpOldReference((CEntity**)driver);
                *driver = 0;
            }
            for (int k = 0; k < bv->m_nMaxPassengers; k++) {
                CPed* p = bv->m_passengers[k];
                if (p) {
                    ((CVehicle*)o)->RemovePassenger(p);
                    RemovePedFromWorld(p);
                }
            }
            RemoveKeptCar(b);
            WorldRemove(o);
            delete o;
        } else if (type == 3 && !((CPed*)o)->IsPlayer() && ((CPed*)o)->CanBeRemoved())
            RemovePedFromWorld(b);
    }
    if (e->m_matrix) {
        e->m_matrix->pos = old;
        return;
    }
    e->m_placement.x = old.x;
    e->m_placement.y = old.y;
    e->m_placement.z = old.z;
}

// LOCATE_CHAR_[ANY_MEANS|ON_FOOT|IN_CAR] 2D (0xec..0xf1) / 3D (0xfe..0x103), the stopped variants
// 0xef..0xf1 / 0x101..0x103: the char (or its vehicle) within the box; optional area highlight
// 0x48c2f0
void CRunningScript::LocateCharCommand(int command) {
    bool stoppedFail = false;
    bool is3d = command >= 0xfe && command <= 0x103;
    CollectParameters(is3d ? 8 : 6);
    // inline ObjectPool::GetAtRef on gPedPool (objects at +0, flag bytes at +4, stride 0x7c4)
    int handle = gScriptParams[0].iParam;
    ObjectPool<CPed>* pool = gPedPool;
    CPed* ped = pool->GetAtRef(handle);
    CVector* p;
    CVehicle* v;
    if ((ped->m_nPedFlags & 0x100) && (v = ped->m_pVehicle) != 0)
        p = v->m_matrix ? &v->m_matrix->pos : (CVector*)&v->m_placement;
    else
        p = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    float px = p->x, py = p->y, pz = p->z;
    char result = 0;
    switch (command) {
        case 0xef:
        case 0xf0:
        case 0xf1:
        case 0x101:
        case 0x102:
        case 0x103:
            if (!IsPedStopped(ped)) {
                result = 0;
                stoppedFail = true;
            }
            break;
    }
    float* f = &gScriptParams[0].fParam;
    float x = f[1], y = f[2], z, rx, ry, rz, marker;
    if (is3d) {
        z = f[3];
        rx = f[4];
        ry = f[5];
        rz = f[6];
        marker = f[7];
    } else {
        rx = f[3];
        ry = f[4];
        marker = f[5];
    }
    if (!stoppedFail) {
        result = 0;
        bool in = x - rx < px && !(rx + x < px) && y - ry < py && !(ry + y < py);
        if (in && is3d)
            in = z - rz < pz && !(rz + z < pz);
        if (in) {
            bool inCar = (ped->m_nPedFlags & 0x100) != 0;
            switch (command) {
                case 0xed:
                case 0xf0:
                case 0xff:
                case 0x102:
                    if (!inCar)
                        result = 1;
                    break;
                case 0xec:
                case 0xef:
                case 0xfe:
                case 0x101:
                    result = 1;
                    break;
                case 0xee:
                case 0xf1:
                case 0x100:
                case 0x103:
                    if (inCar)
                        result = 1;
                    break;
            }
        }
    }
    UpdateCompareFlag(result);
    if (marker != 0.0f)
        HighlightImportantArea((intptr_t)this + (intptr_t)ip, x - rx, y - ry, x + rx, y + ry, is3d ? z : -100.0f);
    if (gDbgScriptAreas && !is3d)
        DrawDebugSquare(x - rx, y - ry, x + rx, y + ry);
}

// LOCATE_CHAR_[ANY_MEANS|ON_FOOT|IN_CAR]_OBJECT 2D (0x471..0x473) / 3D (0x474..0x476): the char (or its
// vehicle) within the box around the object; optional area highlight
// 0x48cd30
void CRunningScript::LocateCharObjectCommand(int command) {
    bool is3d = command >= 0x474 && command <= 0x476;
    CollectParameters(is3d ? 6 : 5);
    float* f = &gScriptParams[0].fParam;
    float rx = f[2], ry = f[3];
    CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
    int h = gScriptParams[1].iParam;
    CObject* obj = (CObject*)gObjectPool->GetAtRef(h);
    bool inCar = (ped->m_nPedFlags >> 8 & 1) != 0;
    CVector* p;
    CVehicle* v;
    if (inCar && (v = ped->m_pVehicle) != 0)
        p = v->m_matrix ? &v->m_matrix->pos : (CVector*)&v->m_placement;
    else
        p = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    CVector* o = obj->m_matrix ? &obj->m_matrix->pos : (CVector*)&obj->m_placement;
    float ox = o->x, oy = o->y, oz = o->z;
    float rz = 0.0f, marker = f[4];
    if (is3d) {
        rz = f[4];
        marker = f[5];
    }
    char result = 0;
    bool in = !(p->x < ox - rx) && !(ox + rx < p->x) && oy - ry < p->y && !(oy + ry < p->y);
    if (in && is3d)
        in = oz - rz < p->z && !(oz + rz < p->z);
    if (in) {
        switch (command) {
            case 0x472:
            case 0x475:
                if (!inCar)
                    result = 1;
                break;
            case 0x471:
            case 0x474:
                result = 1;
                break;
            case 0x473:
            case 0x476:
                if (inCar)
                    result = 1;
                break;
        }
    }
    UpdateCompareFlag(result);
    if (marker != 0.0f)
        HighlightImportantArea((intptr_t)this + (intptr_t)ip, ox - rx, oy - ry, ox + rx, oy + ry, is3d ? oz : -100.0f);
    if (gDbgScriptAreas && !is3d)
        DrawDebugSquare(ox - rx, oy - ry, ox + rx, oy + ry);
}

// LOCATE_CAR 2D (0x1ad, 0x1ae stopped) / 3D (0x1af, 0x1b0 stopped): the car within the box around
// (x, y[, z]); optional area highlight
// 0x48d070
void CRunningScript::LocateCarCommand(int command) {
    bool is3d;
    int n;
    if (command < 0x1af || command > 0x1b0) {
        is3d = false;
        n = 6;
    } else {
        is3d = true;
        n = 8;
    }
    CollectParameters(n);
    CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
    bool stoppedFail = false;
    if (command == 0x1ae || command == 0x1b0) { // the original inlines IsVehicleStopped (negated)
        float speed = v->m_movedDistance;
        float m = gTimeStepMin < gTimeStep ? gTimeStepMin : gTimeStep;
        stoppedFail = speed > m * 0.009999999776482582;
    }
    float* f = &gScriptParams[0].fParam;
    float x = f[1], y = f[2], z = 0.0f, rx, ry, rz = 0.0f;
    int marker;
    if (is3d) {
        z = f[3];
        rx = f[4];
        ry = f[5];
        rz = f[6];
        marker = gScriptParams[7].iParam;
    } else {
        rx = f[3];
        ry = f[4];
        marker = gScriptParams[5].iParam;
    }
    char result = 0;
    if (!stoppedFail) {
        CVector* p = v->m_matrix ? &v->m_matrix->pos : (CVector*)&v->m_placement;
        bool in = !(p->x < x - rx) && !(x + rx < p->x) && !(p->y < y - ry) && !(y + ry < p->y);
        if (in && is3d)
            in = !(p->z < z - rz) && !(z + rz < p->z);
        result = in;
    }
    UpdateCompareFlag(result);
    if (marker != 0.0f)
        HighlightImportantArea((intptr_t)this + (intptr_t)ip, x - rx, y - ry, x + rx, y + ry, is3d ? z : -100.0f);
    if (gDbgScriptAreas && !is3d)
        DrawDebugSquare(x - rx, y - ry, x + rx, y + ry);
}

// IS_CHAR_[ANY_MEANS|ON_FOOT|IN_CAR]_IN_ANGLED_AREA 2D (0x5f6..0x5f8, stopped 0x5f9..0x5fb) / 3D (0x5fc..0x5fe,
// stopped 0x5ff..0x601): the char (or its vehicle) within the rectangle from (x1, y1) to (x2, y2) of that
// width to the side; optional area highlight
// 0x48d610
void CRunningScript::CharInAngledAreaCheckCommand(int command) {
    bool skip = false;
    bool is3d;
    if (command < 0x5fc || command > 0x601) {
        is3d = false;
        CollectParameters(7);
    } else {
        is3d = true;
        CollectParameters(9);
    }
    CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
    char result = 0;
    switch (command) {
        case 0x5f9:
        case 0x5fa:
        case 0x5fb:
        case 0x5ff:
        case 0x600:
        case 0x601:
            if (!IsPedStopped(ped))
                skip = true;
            break;
    }
    float* f = &gScriptParams[0].fParam;
    float x1 = f[1], y1 = f[2], x2, y2, z1 = 0.0f, z2 = 0.0f, w;
    float marker;
    if (is3d) {
        z1 = f[3];
        x2 = f[4];
        y2 = f[5];
        z2 = f[6];
        if (z2 < z1) {
            float t = z1;
            z1 = z2;
            z2 = t;
        }
        w = f[7];
        marker = f[8];
    } else {
        x2 = f[3];
        y2 = f[4];
        w = f[5];
        marker = f[6];
    }
    float tau = TWO_PI;
    float a = (GetRadianAngleBetweenPoints(x1, y1, x2, y2) + HALF_PI);
    while (a < 0.0f)
        a = a + tau;
    while (tau < a)
        a = a - tau;
    float sw = sin(a) * w;
    float cw = -cos(a) * w;
    float x3 = sw + x2, y3 = y2 + cw;
    float x4 = x1 + sw, y4 = y1 + cw;
    CVector2D v1;
    v1.x = x2 - x1;
    v1.y = y2 - y1;
    CVector2D v2;
    v2.x = x4 - x1;
    v2.y = y4 - y1;
    float len1 = sqrt(v1.x * v1.x + v1.y * v1.y);
    float len2 = sqrt(v2.x * v2.x + v2.y * v2.y);
    if (!skip) {
        bool inCar = (ped->m_nPedFlags >> 8 & 1) != 0;
        CVehicle* v = ped->m_pVehicle;
        CEntity* e = inCar && v ? (CEntity*)v : (CEntity*)ped;
        CVector* p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
        float dx = p->x - x1, dy = p->y - y1;
        v1.Normalise();
        float d1 = dy * v1.y + dx * v1.x;
        if (d1 >= 0.0f && d1 <= len1) {
            v2.Normalise();
            float d2 = dy * v2.y + dx * v2.x;
            if (d2 >= 0.0f && d2 <= len2 && (!is3d || (z1 <= p->z && p->z <= z2))) {
                switch (command) {
                    case 0x5f6:
                    case 0x5f9:
                    case 0x5fc:
                    case 0x5ff:
                        result = 1;
                        break;
                    case 0x5f7:
                    case 0x5fa:
                    case 0x5fd:
                    case 0x600:
                        if (!inCar)
                            result = 1;
                        break;
                    case 0x5f8:
                    case 0x5fb:
                    case 0x5fe:
                    case 0x601:
                        if (inCar)
                            result = 1;
                        break;
                }
            }
        }
    }
    UpdateCompareFlag(result);
    if (marker != 0.0f)
        HighlightImportantAngledArea((intptr_t)this + (intptr_t)ip, x1, y1, x2, y2, x3, y3, x4, y4,
                                          is3d ? (z2 + z1) * 0.5f : -100.0f);
    if (gDbgScriptAreas && !is3d)
        Func_48be80(x1, y1, x2, y2, x3, y3, x4, y4);
}

static void Normalise2D_48df(float* v) {         // inlined CVector2D::Normalise
    float l2 = v[0] * v[0] + v[1] * v[1];
    if (l2 > 0.0f) {
        float s = 1.0f / sqrtf(l2);
        v[0] *= s;
        v[1] *= s;
    } else {
        v[0] = 1.0f;
    }
}
// IS_PROJECTILE_IN_ANGLED_AREA 2D (0x72d) / 3D (0x72e): one of the 100 projectiles within the rectangle from
// (x1, y1) to (x2, y2) of that width to the side; optional area highlight
// 0x48df60
void CRunningScript::Func_48df60(int command) {
    bool is3d = false;
    if (command == 0x72e) {
        is3d = true;
        CollectParameters(8);
    } else {
        CollectParameters(6);
    }
    float* f = &gScriptParams[0].fParam;
    float x1 = f[0], y1 = f[1], x2, y2, z1 = 0.0f, z2 = 0.0f, w;
    int marker;
    if (is3d) {
        z1 = f[2];
        x2 = f[3];
        y2 = f[4];
        z2 = f[5];
        if (z2 < z1) {
            float t = z1;
            z1 = z2;
            z2 = t;
        }
        w = f[6];
        marker = gScriptParams[7].iParam;
    } else {
        x2 = f[2];
        y2 = f[3];
        w = f[4];
        marker = gScriptParams[5].iParam;
    }
    float a = (GetRadianAngleBetweenPoints(x1, y1, x2, y2) + HALF_PI);
    while (a < 0.0f)
        a = (a + TWO_PI);
    while (a > TWO_PI)
        a = (a - TWO_PI);
    double sw = sin(a) * w;
    float cw = -cos(a) * w;
    float x3 = (float)(sw + x2), y3 = y2 + cw;
    float x4 = (float)(x1 + sw), y4 = y1 + cw;
    float v1[2] = {x2 - x1, y2 - y1};
    float v2[2] = {x4 - x1, y4 - y1};
    float len1 = sqrtf(v1[0] * v1[0] + v1[1] * v1[1]);
    float len2 = sqrtf(v2[0] * v2[0] + v2[1] * v2[1]);
    char result = 0;
    for (unsigned short i = 0; i < 100 && !result; i++) {
        CVector p;
        if (!GetProjectilePos_48df(i, &p))
            continue;
        float dx = p.x - x1, dy = p.y - y1;
        Normalise2D_48df(v1);
        float d1 = dy * v1[1] + dx * v1[0];
        if (d1 < 0.0f || len1 < d1)
            continue;
        Normalise2D_48df(v2);
        float d2 = dy * v2[1] + dx * v2[0];
        if (d2 < 0.0f || len2 < d2)
            continue;
        if (is3d && (z1 > p.z || z2 < p.z))
            continue;
        result = 1;
    }
    UpdateCompareFlag(result);
    if (marker)
        HighlightImportantAngledArea((intptr_t)this + (intptr_t)ip, x1, y1, x2, y2, x3, y3, x4, y4,
                                          is3d ? (float)((z2 + z1) * 0.5) : -100.0f);
    if (gDbgScriptAreas && !is3d)
        Func_48be80(x1, y1, x2, y2, x3, y3, x4, y4);
}

// LOCATE_CHAR_[ANY_MEANS|ON_FOOT|IN_CAR]_CAR 2D (0x202..0x204) / 3D (0x205..0x207): the char (or its
// vehicle) within the box around the car; optional area highlight
// 0x48c9f0
void CRunningScript::LocateCharCarCommand(int command) {
    bool is3d = command >= 0x205 && command <= 0x207;
    CollectParameters(is3d ? 6 : 5);
    float* f = &gScriptParams[0].fParam;
    float rx = f[2], ry = f[3];
    CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
    CVehicle* car = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[1].iParam);
    bool inCar = (ped->m_nPedFlags >> 8 & 1) != 0;
    CVector* p;
    CVehicle* v;
    if (inCar && (v = ped->m_pVehicle) != 0)
        p = v->m_matrix ? &v->m_matrix->pos : (CVector*)&v->m_placement;
    else
        p = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    CVector* o = car->m_matrix ? &car->m_matrix->pos : (CVector*)&car->m_placement;
    float ox = o->x, oy = o->y, oz = o->z;
    float rz = 0.0f, marker = f[4];
    if (is3d) {
        rz = f[4];
        marker = f[5];
    }
    char result = 0;
    bool in = !(p->x < ox - rx) && !(ox + rx < p->x) && !(p->y < oy - ry) && !(oy + ry < p->y);
    if (in && is3d)
        in = !(p->z < oz - rz) && !(oz + rz < p->z);
    if (in) {
        switch (command) {
            case 0x203:
            case 0x206:
                if (!inCar)
                    result = 1;
                break;
            case 0x202:
            case 0x205:
                result = 1;
                break;
            case 0x204:
            case 0x207:
                if (inCar)
                    result = 1;
                break;
        }
    }
    UpdateCompareFlag(result);
    if (marker != 0.0f)
        HighlightImportantArea((intptr_t)this + (intptr_t)ip, ox - rx, oy - ry, ox + rx, oy + ry, is3d ? oz : -100.0f);
    if (gDbgScriptAreas && !is3d)
        DrawDebugSquare(ox - rx, oy - ry, ox + rx, oy + ry);
}

// 0x48ecd0
void CColPoint::Func_48ecd0(char a0) { field_24[1] = a0; }

// 0x48ed40
bool CRunningScript::Func_48ed40(int a0, int a1, int a2, int a3, int a4, int a5) {
    switch (a0) {
        case 280:
        case 281:
        case 282:
        case 284:
            if (a1) {
                return true;
            }
            break;
        case 285:
            if (a2) {
                return true;
            }
            break;
        case 286:
            if (a3) {
                return true;
            }
            break;
        case 287:
            if (a4) {
                return true;
            }
            break;
        case 283:
        default:
            break;
    }
    return false;
}

// 0x48ee20
char CRunningScript::ProcessCommands1000To1099(int command) {
    bool result;
    CVector off, delta, c;
    CPlayerInfo* player;
    CPad* pad;
    float t;
    switch (command) {
        case 0x3e8:
        case 0x3ea: // do nothing (same block as the other no-op commands)
            return 0;
        case 0x3eb: // clear the script timers
            ClearScriptTimers();
            return 0;
        case 0x3ed: { // vehicle flag +0x868 bit 8 = param (vehicle, on)
            CollectParameters(2);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam)
                ((CAutomobile*)v)->m_autoFlags |= 8; // unguarded in the original: the field is CAutomobile's
            else
                ((CAutomobile*)v)->m_autoFlags &= 0xf7;
            return 0;
        }
        case 0x3ee: // (player ped 0x626110) (player)
            CollectParameters(1);
            player = &gPlayerInfos[gScriptParams[0].iParam];
            result = player->m_ped->CanPlayerStartMission() != 0;
            UpdateCompareFlag(result);
            return 0;
        case 0x3ef: // player (index): pad +0x10e bit 7 set, 0x561590 (1, 10000), 0xbd6f3e = 1
            CollectParameters(1);
            player = &gPlayerInfos[gScriptParams[0].iParam];
            pad = CPad::GetPad(gScriptParams[0].iParam);
            pad->DisablePlayerControls |= 0x80;
            player->MakePlayerSafe(1, 10000.0f);
            gCutsceneProcessing = 1;
            return 0;
        case 0x3f0: // (flag at 0xabbe3a: 1 off, 2 on)
            CollectParameters(1);
            gMiscAbbe3a = (gScriptParams[0].iParam != 0) + 1;
            return 0;
        case 0x3f3: { // vehicle (handle) colours +0x434 / +0x435
            CollectParameters(1);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            gScriptParams[0].iParam = v->m_nPrimaryColor;
            gScriptParams[1].iParam = v->m_nSecondaryColor;
            StoreParameters(2);
            return 0;
        }
        case 0x3f4: // param ? 0x57fb50 (1) : 0x57fb50 (0) and 0x57fba0 around the player (radius 4000)
            CollectParameters(1);
            if (gScriptParams[0].iParam) {
                Func_57fb50(1);
            } else {
                Func_57fb50(0);
                CVector* p = FindPlayerCoors(&c, -1);
                Func_57fba0(*p, 4000.0f);
            }
            return 0;
        case 0x3f5: { // vehicle flag +0x42a bit 0x20 (on) / 0x70c5b0 first, then cleared (off)
            CollectParameters(2);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam) {
                v->m_vehicleFlagBytes[2] |= 0x20;
            } else {
                v->ExtinguishCarFire();
                v->m_vehicleFlagBytes[2] &= 0xdf;
            }
            return 0;
        }
        case 0x3fd: // pad (index) 0x550470 (param)
            CollectParameters(2);
            CPad::GetPad(gScriptParams[0].iParam)->SetDrunkInputDelay(gScriptParams[1].iParam);
            return 0;
        case 0x3fe: { // (ped flag 0x20000 at +0x470, short +0x756 = param) (ped, value)
            CollectParameters(2);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            ped->m_nMoneyCount = (short)gScriptParams[1].iParam;
            ped->m_nSecondPedFlags |= 0x20000;
            return 0;
        }
        case 0x400: { // get offset from object in world coords (object, dx, dy, dz) -> x, y, z
            CollectParameters(4);
            CPlaceable* obj = (CPlaceable*)gObjectPool->GetAtRef(gScriptParams[0].iParam);
            delta = CVector(gScriptParams[1].fParam, gScriptParams[2].fParam, gScriptParams[3].fParam);
            CMatrix* mat = obj->m_matrix;
            off = Multiply3x3(*mat, delta);
            off += *PLACEABLE_POS(obj);
            memcpy(gScriptParams, &off, sizeof(off));
            StoreParameters(3);
            return 0;
        }
        case 0x407: { // get offset from vehicle in world coords (vehicle, dx, dy, dz) -> x, y, z
            CollectParameters(4);
            CPlaceable* veh = (CPlaceable*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            delta = CVector(gScriptParams[1].fParam, gScriptParams[2].fParam, gScriptParams[3].fParam);
            CMatrix* mat = veh->m_matrix;
            off = Multiply3x3(*mat, delta);
            off += *PLACEABLE_POS(veh);
            memcpy(gScriptParams, &off, sizeof(off));
            StoreParameters(3);
            return 0;
        }
        case 0x409: // commands that do nothing (one shared body in the original, case label 0x48ee5f)
        case 0x40b:
        case 0x416:
        case 0x42f:
        case 0x43e:
        case 0x43f:
        case 0x440:
            return 0;
        case 0x40c: // 0x54d720 (language / censored byte)
            result = false;
            if (GermanGame() != 0)
                result = true;
            UpdateCompareFlag(result);
            return 0;
        case 0x40d: // (audio 0x513490 with param - 1)
            CollectParameters(1);
            AudioEngine.ClearMissionAudio((unsigned char)(gScriptParams[0].iParam - 1));
            return 0;
        case 0x414: // player (index) record byte +0x152 = param != 0
            CollectParameters(2);
            player = &gPlayerInfos[gScriptParams[0].iParam];
            if (gScriptParams[1].iParam)
                player->m_bFreeHealthCare = true;
            else
                player->m_bFreeHealthCare = false;
            return 0;
        case 0x417: { // load and launch mission (index; exclusive missions as 0xffff - n)
            CollectParameters(1);
            if (gNumExclusive > 0) {
                if (gScriptParams[0].iParam <= 0xfffc)
                    return 0;
                gScriptParams[0].iParam = 0xffff - gScriptParams[0].iParam;
            }
            SuspendCounter();
            int off = gMissionOffsets[gScriptParams[0].iParam];
            SetDir("\\");
            if (gMissionPackGame) {
                int read = 0;
                do {
                    if (!gMenu.CheckMissionPackValidMenu())
                        break;
                    SetUserFilesWorkDir();
                    sprintf(gStatNameBuf, "MPACK//MPACK%d//SCR.SCM", gMissionPackGame);
                    FILE* f = FileOpen(gStatNameBuf, "rb");
                    if ((intptr_t)f > 0) {
                        FileSeek(f, off, 0);
                        read = FileRead(f, (gScriptSpace + 200000), 0x10d88);
                        FileClose(f);
                        if (read >= 1) {
                            MissionCleanupInit();
                            CRunningScript* ns = StartNewScript_469cb0((char*)(gScriptSpace + 200000));
                            ns->missionCleanup = 1;
                            ns->isMission = 1;
                            ns->base = (gScriptSpace + 200000);
                            gMissionActive = 1;
                            ResetGameLogicState(0);
                        }
                    }
                } while (read < 1);
            }
            SetWorkDir("");
            if (!gMissionPackGame) {
                FILE* f = FileOpen("data\\script\\main.scm", "rb");
                FileSeek(f, off, 0);
                FileRead(f, (gScriptSpace + 200000), 0x10d88);
                FileClose(f);
                MissionCleanupInit();
                CRunningScript* ns = StartNewScript_469cb0((char*)(gScriptSpace + 200000));
                ns->missionCleanup = 1;
                ns->isMission = 1;
                ns->base = (gScriptSpace + 200000);
                gMissionActive = 1;
                ResetGameLogicState(0);
            }
            ResumeCounter();
            return 0;
        }
        case 0x418: { // object flag +0x1c bit 0x4000 = param (object, on)
            CollectParameters(2);
            CObject* o = (CObject*)gObjectPool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam)
                o->m_flags |= 0x4000;
            else
                o->m_flags &= 0xffffbfff;
            return 0;
        }
        case 0x41a: { // char (handle) ammo (+0xc of the slot) of the weapon type param 1 (0 when none)
            CollectParameters(2);
            CPed* p = gPedPool->GetAtRef(gScriptParams[0].iParam);
            int t = gScriptParams[1].iParam;
            gScriptParams[0].iParam = 0;
            for (int i = 0; i < 13; i++)
                if (p->m_weapons[i].type == t)
                    gScriptParams[0].iParam = p->m_weapons[i].total;
            StoreParameters(1);
            return 0;
        }
        case 0x41d: // (camera 0x518720 with a float)
            CollectParameters(1);
            gCamera.SetNearClipScript(gScriptParams[0].fParam);
            return 0;
        case 0x41e: // audio 0x514110 (param + 1; 11 counts as 12; -1: nothing)
            CollectParameters(1);
            if (gScriptParams[0].iParam != -1) {
                if (gScriptParams[0].iParam == 0xb)
                    gScriptParams[0].iParam = 0xc;
                AudioEngine.RetuneRadio((char)(gScriptParams[0].iParam + 1));
            }
            return 0;
        case 0x423: { // vehicle float: +0x8a0 when +0x590 is 0, else +0x794 (vehicle, value)
            CollectParameters(2);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            float f = gScriptParams[1].fParam;
            if (v->m_nVehicleType == 0)
                ((CAutomobile*)v)->m_fCarTraction = f; // type 0 = automobile
            else
                ((CBike*)v)->m_gripScale = f; // the original only tests type 0 (automobile); the field is CBike's
            return 0;
        }
        case 0x424: // (language byte 0xc339bc != 0)
            if (IsMetric())
                UpdateCompareFlag(true);
            else
                UpdateCompareFlag(false);
            return 0;
        case 0x425: // V = metres to feet (float, / 0.3)
            CollectParameters(1);
            gScriptParams[0].fParam = (float)(gScriptParams[0].fParam / 0.30000001192092896);
            StoreParameters(1);
            return 0;
        case 0x428: { // vehicle flag +0x3db bit 4 = param (vehicle, on)
            CollectParameters(2);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam)
                v->m_autoPilot.m_nCarCtrlFlags |= 4;
            else
                v->m_autoPilot.m_nCarCtrlFlags &= 0xfb;
            return 0;
        }
        case 0x42b: { // 0x57fa60 on the box (x1,y1,z1,x2,y2,z2), each axis ordered low, high
            CollectParameters(6);
            float a0 = gScriptParams[0].fParam, a1 = gScriptParams[1].fParam, a2 = gScriptParams[2].fParam;
            float b0 = gScriptParams[3].fParam, b1 = gScriptParams[4].fParam, b2 = gScriptParams[5].fParam;
            if (a0 > b0) {
                t = a0;
                a0 = b0;
                b0 = t;
            }
            if (a1 > b1) {
                t = a1;
                a1 = b1;
                b1 = t;
            }
            if (a2 > b2) {
                t = a2;
                a2 = b2;
                b2 = t;
            }
            Func_57fa60(a0, a1, a2, b0, b1, b2);
            return 0;
        }
        case 0x42c: // set total number of missions (stat 0x94)
            CollectParameters(1);
            SetStatValue(0x94, (float)gScriptParams[0].iParam);
            return 0;
        case 0x42d: // V = metres to feet (int, / 0.3)
            CollectParameters(1);
            gScriptParams[0].iParam = (int)(gScriptParams[0].iParam / 0.30000001192092896);
            StoreParameters(1);
            return 0;
        case 0x42e: // 0x570940 (param 0, param 1)
            CollectParameters(2);
            Func_570940(gScriptParams[0].iParam, gScriptParams[1].iParam);
            return 0;
        case 0x430: { // warp char into car as passenger (ped, vehicle, seat; seat < 0: any)
            CollectParameters(3);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            CVehicle* veh = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[1].iParam);
            int seat = 0;
            if (gScriptParams[2].iParam >= 0)
                seat = ComputeTargetDoorToEnterAsPassenger(veh,gScriptParams[2].iParam);
            ped->GetIntelligence()->FlushImmediately(false);
            CTaskSimpleCarSetPedInAsPassenger task(veh, seat, 0);
            task.m_WarpingInToCar = 1;
            task.ProcessPed(ped);
            return 0;
        }
        case 0x431: { // condition: vehicle (handle) passenger seat (param 1) exists and is free
            CollectParameters(2);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            int s = gScriptParams[1].iParam;
            result = false;
            if (s < v->m_nMaxPassengers && !v->m_passengers[s])
                result = true;
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x432: { // vehicle (handle) passenger in seat (param 1) -> ped handle
            CollectParameters(2);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            gScriptParams[0].iParam = gPedPool->GetRef(v->m_passengers[gScriptParams[1].iParam]);
            StoreParameters(1);
            return 0;
        }
        case 0x433: { // ped flag 0x400 at +0x470 = param (ped, on)
            CollectParameters(2);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam)
                ped->m_nSecondPedFlags |= 0x400;
            else
                ped->m_nSecondPedFlags &= 0xfffffbff;
            return 0;
        }
        case 0x434:
            Func_7321e0();
            return 0;
        case 0x435:
            Func_7321d0();
            return 0;
        case 0x436: // byte 0xcceee0 == 0
            result = false;
            if (CCredits::bCreditsGoing == 0)
                result = true;
            UpdateCompareFlag(result);
            return 0;
        case 0x43c: // 0xbfc46d = (param == 0)
            CollectParameters(1);
            gCamera.m_bIgnoreFadingStuffForMusic = gScriptParams[0].iParam == 0;
            return 0;
        case 0x441: // vehicle (handle) model
            CollectParameters(1);
            gScriptParams[0].iParam = ((CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->m_modelIndex;
            StoreParameters(1);
            return 0;
        case 0x445: // any of the cheats 0x9e0c74 / 0x9e0c7a / 0x9e0c7b on
            result = false;
            if (gCheatActive[28] || gCheatActive[34] || gCheatActive[35])
                result = true;
            UpdateCompareFlag(result);
            return 0;
        case 0x446: { // (ped flag 0x1000 at +0x470 cleared when on) (ped, on)
            CollectParameters(2);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam)
                ped->m_nSecondPedFlags &= ~0x1000u;
            else
                ped->m_nSecondPedFlags |= 0x1000;
            return 0;
        }
        case 0x448: { // ped (handle) in the vehicle (+0x58c) and its simplest task is type 0x2c5 or 0x3fe
            CollectParameters(2);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            result = false;
            if ((ped->m_nPedFlags & 0x100) && ped->m_pVehicle == gVehiclePool->GetAtRef(gScriptParams[1].iParam)) {
                CTask* t = ped->GetIntelligence()->GetTaskManager()->GetSimplestActiveTask();
                if (t && (t->GetTaskType() == 0x2c5 || t->GetTaskType() == 0x3fe))
                    result = true;
            }
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x449: { // ped (handle) in a vehicle and its simplest task is type 0x2c5 or 0x3fe
            CollectParameters(1);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            result = false;
            if (ped->m_nPedFlags & 0x100) {
                CTask* t = ped->GetIntelligence()->GetTaskManager()->GetSimplestActiveTask();
                if (t && (t->GetTaskType() == 0x2c5 || t->GetTaskType() == 0x3fe))
                    result = true;
            }
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x44b: { // char on foot (ped): not in a vehicle, no task 0x2bc / 0x2bd
            CollectParameters(1);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            result = true;
            if ((ped->m_nPedFlags & 0x100) || ped->GetIntelligence()->GetTaskManager()->FindActiveTaskByType(0x2bc) || ped->GetIntelligence()->GetTaskManager()->FindActiveTaskByType(0x2bd))
                result = false;
            UpdateCompareFlag(result);
            return 0;
        }
        default:
            return -1; // every other command: the original's out-of-range tail
    }
}

// Keep the returned position alive for the subtraction and read it through
// the return pointer, as in command 1164.
static inline CVector PickupOffset(const CVector& p, float x, float y, float z) {
    return CVector(p.x - x, p.y - y, p.z - z);
}

// 0x48fc90
char CRunningScript::ProcessCommands1100To1199(int command) {
    char name[50];
    char label[10];
    bool result;
    float x, y, z;
    CVector vec;
    CPlayerInfo* info;
    switch (command) {
        case 0x44d: // commands that do nothing (one shared body in the original, case label 0x48fcbb)
        case 0x450:
        case 0x451:
        case 0x45d:
        case 0x469:
        case 0x481:
        case 0x482:
        case 0x493:
        case 0x49c:
        case 0x49e:
        case 0x49f:
        case 0x4a1:
            return 0;
        case 0x453: { // set object rotation (object, x, y, z degrees)
            CollectParameters(4);
            CEntity* obj = (CEntity*)gObjectPool->GetAtRef(gScriptParams[0].iParam);
            WorldRemove(obj);
            float z = (float)(gScriptParams[3].fParam * PI / 180.0);
            float y = (float)(gScriptParams[2].fParam * PI / 180.0);
            float x = (float)(gScriptParams[1].fParam * PI / 180.0);
            obj->SetOrientation(x, y, z);
            obj->UpdateRW();
            obj->UpdateRwFrame();
            WorldAdd(obj);
            return 0;
        }
        case 0x454: // camera 2's source (0xbfcbc8)
            memcpy(gScriptParams, &gCamera.m_cams[2].m_vecSource, sizeof(CVector));
            StoreParameters(3);
            return 0;
        case 0x457: { // is player targeting this ped (player, ped)
            CollectParameters(2);
            info = &gPlayerInfos[gScriptParams[0].iParam];
            CPed* ped = gPedPool->GetAtRef(gScriptParams[1].iParam);
            CPlayerPed* player = info->m_ped;
            CEntity* target = player->m_pTargetedObject;
            result = false;
            if (target && target->m_type == 3 && target == ped)
                result = true;
            if (gUseMouse3rdPerson && player->GetPad()->GetTarget()) {
                CPlayerPed* currentPlayer = info->m_ped;
                CPed* alternateTarget = (CPed*)currentPlayer->m_p3rdPersonMouseTarget;
                if (alternateTarget && alternateTarget == ped)
                    result = true;
            }
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x458: { // is player targeting this object (player, object)
            CollectParameters(2);
            info = &gPlayerInfos[gScriptParams[0].iParam];
            result = false;
            if (info->m_ped->m_pTargetedObject && info->m_ped->m_pTargetedObject->m_type == 4 &&
                info->m_ped->m_pTargetedObject == gObjectPool->GetAtRef(gScriptParams[1].iParam))
                result = true;
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x459: { // terminate all scripts with this name (lowercased)
            ReadTextLabel(name, 8);
            for (unsigned char i = 0; i < 8; i++)
                if ((unsigned char)name[i] >= 'A' && (unsigned char)name[i] <= 'Z')
                    name[i] += 0x20;
            CRunningScript* s = gActiveScripts;
            while (s) {
                CRunningScript* next = s->next;
                if (!strcmp(s->name, name)) {
                    s->RemoveFromList(&gActiveScripts);
                    s->AddToList(&gIdleScripts);
                    s->Shutdown();
                }
                s = next;
            }
            return 0;
        }
        case 0x45a: { // the next script text line: at (x, y), label, number param; +0x40 = -1
            CollectParameters(2);
            ReadTextLabel(label, 8);
            gText.Get(label); // result unused, as in the original
            IntroTextLines[gScriptTextIndex].Pos[0] = gScriptParams[0].fParam;
            IntroTextLines[gScriptTextIndex].Pos[1] = gScriptParams[1].fParam;
            CollectParameters(1);
            strncpy(IntroTextLines[gScriptTextIndex].GXTKey, label, 8);
            IntroTextLines[gScriptTextIndex].NumberToInsert1 = gScriptParams[0].iParam;
            IntroTextLines[gScriptTextIndex].NumberToInsert2 = -1;
            gScriptTextIndex++;
            return 0;
        }
        case 0x45b: { // text slot (label, x, y; then two more values): label + coordinates + the two raw values
            CollectParameters(2);
            ReadTextLabel(label, 8);
            gText.Get(label);
            IntroTextLines[gScriptTextIndex].Pos[0] = gScriptParams[0].fParam;
            IntroTextLines[gScriptTextIndex].Pos[1] = gScriptParams[1].fParam;
            CollectParameters(2);
            strncpy(IntroTextLines[gScriptTextIndex].GXTKey, label, 8);
            IntroTextLines[gScriptTextIndex].NumberToInsert1 = gScriptParams[0].iParam;
            IntroTextLines[gScriptTextIndex].NumberToInsert2 = gScriptParams[1].iParam;
            gScriptTextIndex++;
            return 0;
        }
        case 0x45c: // gFailCurrentMission = 2 (no parameters)
            gFailCurrentMission = 2;
            return 0;
        case 0x460: // camera 0x5187b0 (param 0, 100 - param 0, param 1)
            CollectParameters(2);
            {
                float a = gScriptParams[0].fParam;
                gCamera.SetParametersForScriptInterpolation(a, (float)(100.0 - a), gScriptParams[1].iParam);
            }
            return 0;
        case 0x463: // camera 2's source plus its front (0xbfcbc8, 0xbfcbbc)
            gScriptParams[0].fParam = gCamera.m_cams[2].m_vecSource.x + gCamera.m_cams[2].m_vecFront.x;
            gScriptParams[1].fParam = gCamera.m_cams[2].m_vecSource.y + gCamera.m_cams[2].m_vecFront.y;
            gScriptParams[2].fParam = gCamera.m_cams[2].m_vecSource.z + gCamera.m_cams[2].m_vecFront.z;
            StoreParameters(3);
            return 0;
        case 0x464: { // ped 0x6040f0 (vehicle param 1, position params 2-4, param 5 as short, param 6 degrees to radians, param 7)
            CollectParameters(8);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            CVehicle* veh = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[1].iParam);
            x = gScriptParams[2].fParam;
            y = gScriptParams[3].fParam;
            z = gScriptParams[4].fParam;
            float rad = (float)(gScriptParams[6].fParam * 3.1415927410125732 / 180.0);
            ped->AttachPedToEntity((CEntity*)veh, CVector(x, y, z), (unsigned short)gScriptParams[5].iParam, rad, gScriptParams[7].iParam);
            return 0;
        }
        case 0x465: { // char (handle) 0x604310 when it exists and +0xfc is set
            CollectParameters(1);
            CPed* p = gPedPool->GetAtRef(gScriptParams[0].iParam);
            if (p && p->m_attachedTo)
                p->DetachFromEntity();
            return 0;
        }
        case 0x466: { // vehicle (handle) +0x3db bit 3 = param 1 != 0
            CollectParameters(2);
            CVehicle* veh = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam)
                veh->m_autoPilot.m_nCarCtrlFlags |= 8;
            else
                veh->m_autoPilot.m_nCarCtrlFlags &= ~8;
            return 0;
        }
        case 0x467: { // char (handle) +0x760 = 0xff (when it exists)
            CollectParameters(1);
            CPed* p = gPedPool->GetAtRef(gScriptParams[0].iParam);
            if (p)
                p->m_nLastWeaponDamage = (char)0xff;
            return 0;
        }
        case 0x468: { // vehicle (handle) +0x508 = 0xff
            CollectParameters(1);
            CVehicle* veh = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            if (veh)
                veh->m_nLastWeaponDamageType = (char)0xff;
            return 0;
        }
        case 0x46c: { // vehicle (handle) -> handle of the ped at +0x460 (-1 for none)
            CollectParameters(1);
            CPed* ped = (CPed*)(*(char**)&((CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->m_driver);
            if (ped) {
                gScriptParams[0].iParam = gPedPool->GetRef(ped);
            } else
                gScriptParams[0].iParam = -1;
            StoreParameters(1);
            return 0;
        }
        case 0x46d: { // ped (handle) -> follower count of its group when it leads one, else 0
            CollectParameters(1);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            char count = 0;
            CPedGroup* g = FindPedGroupOf(ped);
            if (g) {
                CPedGroupMembership* m = &g->membership;
                if ((char)m->IsLeader(ped))
                    count = (char)m->CountFollowers();
            }
            gScriptParams[0].iParam = (unsigned char)count;
            StoreParameters(1);
            return 0;
        }
        case 0x46e: { // 0x45f0a0 (x, y, z (the ground z at x, y when z <= 0x8a2528), degrees to radians, model short)
            CollectParameters(6);
            x = gScriptParams[1].fParam;
            y = gScriptParams[2].fParam;
            z = gScriptParams[3].fParam;
            if (z <= -100.0)
                z = FindGroundZFor2DCoord(x, y);
            Func_45f0a0(x, y, z, (float)(gScriptParams[4].fParam * 3.1415927410125732 / 180.0), (short)gScriptParams[5].iParam);
            return 0;
        }
        case 0x470: { // char (handle) current weapon type
            CollectParameters(1);
            CPed* p = gPedPool->GetAtRef(gScriptParams[0].iParam);
            gScriptParams[0].iParam = p->m_weapons[p->m_currentWeaponSlot].type;
            StoreParameters(1);
            return 0;
        }
        case 0x471: // LocateCharObjectCommand: one shared body in the original (case label 0x490489)
        case 0x472:
        case 0x473:
        case 0x474:
        case 0x475:
        case 0x476:
            LocateCharObjectCommand(command);
            return 0;
        case 0x477: { // vehicle (handle) +0x3bb = param 1, +0x3bc = now + param 2
            CollectParameters(3);
            CVehicle* veh = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            veh->m_autoPilot.m_nTempAction = (unsigned char)gScriptParams[1].iParam;
            veh->m_autoPilot.m_nTempActionTime = gScriptParams[2].iParam + gTimeMs;
            return 0;
        }
        case 0x47a: { // check vehicle appearance
            CollectParameters(1);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            result = false;
            if ((ped->m_nPedFlags & 0x100) && ped->m_pVehicle && ped->m_pVehicle->GetVehicleAppearance() == 2)
                result = true;
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x480: { // does a member of the ped's group (dead) pass 0x60da60 (ped)
            CollectParameters(2);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            result = false;
            CPed** members = (CPed**)ped->m_intelligence->m_pedScanner.m_apEntities;
            for (unsigned i = 0; i < 0x10; i++) {
                CPed* m = members[i];
                if (m && !m->IsAlive() && CanPedTargetPed(((CEntity*)ped), m, 1)) {
                    result = true;
                    break;
                }
            }
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x484: { // player (index) +0xb0 (a vehicle) -> its handle (-1 for none)
            CollectParameters(1);
            info = &gPlayerInfos[gScriptParams[0].iParam];
            if (info->m_pRemoteVehicle) {
                gScriptParams[0].iParam = gVehiclePool->GetRef((CVehiclePoolSlot*)info->m_pRemoteVehicle);
            } else
                gScriptParams[0].iParam = -1;
            StoreParameters(1);
            return 0;
        }
        case 0x485: // UpdateCompareFlag(1) (no parameters)
            UpdateCompareFlag(1);
            return 0;
        case 0x488: // model (param 0) is loaded: gModelInfos[param] != 0
            CollectParameters(1);
            if (gModelInfos[gScriptParams[0].iParam])
                result = true;
            else
                result = false;
            UpdateCompareFlag(result);
            return 0;
        case 0x489: { // (ped 0x60bc80(0) when on, else 0x60bc90) (ped, on)
            CollectParameters(2);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam) {
                if (ped)
                    ped->DisableSpeech(0);
            } else if (ped)
                ped->EnableSpeech();
            return 0;
        }
        case 0x48a: // 0xcb92d0 = (param == 0)
            CollectParameters(1);
            CVehicle::bDisableRemoteDetonation = gScriptParams[0].iParam == 0;
            return 0;
        case 0x48b: { // vehicle (handle) +0x45e = param 1
            CollectParameters(2);
            ((CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->m_nForcedRandomRouteSeed = (short)gScriptParams[1].iParam;
            return 0;
        }
        case 0x48c: { // is any pickup within the range (x, y, z) of 0x8a1e20
            CollectParameters(3);
            x = gScriptParams[0].fParam;
            y = gScriptParams[1].fParam;
            z = gScriptParams[2].fParam;
            bool found = false;
            result = false;
            for (unsigned i = 0; i < 0x4d80 / 0x20; i++) {
                if (found)
                    break;
                CPickup* pk = &gPickups[i];
                if (pk->m_nPickupType) {
                    vec = PickupOffset(pk->GetPosn(), x, y, z);
                    if (vec.Magnitude() < 0.5f)
                        found = true;
                }
            }
            if (found)
                result = true;
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x48f: // remove all char weapons (ped)
            CollectParameters(1);
            gPedPool->GetAtRef(gScriptParams[0].iParam)->RemoveAllWeapons();
            return 0;
        case 0x491: { // char has got weapon (ped, type): any of the 13 weapon slots
            CollectParameters(2);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            result = false;
            for (unsigned i = 0; i < 13; i++)
                if (ped->m_weapons[i].type == gScriptParams[1].iParam) {
                    result = true;
                    break;
                }
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x494: { // get joystick (pad) -> the 4 shorts at the pad record (the last negated)
            CollectParameters(1);
            CPad* s = CPad::GetPad(gScriptParams[0].iParam);
            gScriptParams[0].iParam = s->NewState.LeftStickX;
            gScriptParams[1].iParam = s->NewState.LeftStickY;
            gScriptParams[2].iParam = (short)s->NewState.RightStickX;
            gScriptParams[3].iParam = -(short)s->NewState.RightStickY;
            StoreParameters(4);
            return 0;
        }
        case 0x495: { // vehicle (handle): +0x490, or +0x590 == 0 and status >= 0xe1, or +0x4c0 < 0x8a3940
            CollectParameters(1);
            CVehicle* veh = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            result = false;
            if (veh->m_pFire)
                result = true;
            if (veh->m_nVehicleType == 0 && (unsigned)((CAutomobile*)veh)->m_damageManager.GetEngineStatus() >= 0xe1)
                result = true;
            if (veh->m_fHealth < 250.0)
                result = true;
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x496: { // vehicle (handle): wheel (param 1; 4 = any) status == 1: a bike (+0x590 == 9) has two bytes (+0x65c), any other the damage manager's (+0x5a0)
            CollectParameters(2);
            CVehicle* veh = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            result = false;
            int n = gScriptParams[1].iParam;
            if (veh->m_nVehicleType == 9) { // a bike: its front / rear wheel status bytes (the original tests the type this way round: 0x49092e)
                CBike* bike = (CBike*)veh;
                if (n == 4) {
                    if (bike->m_wheelStatus[0] == 1)
                        result = true;
                    if (bike->m_wheelStatus[1] == 1)
                        result = true;
                } else {
                    // Match the shared store for the two remapped indices.
                    // Other indices jump directly to the lookup at 0x490989.
                    if (n == 2)
                        n = 0;
                    else if (n == 3)
                        n = 1;
                    else
                        goto checkWheel;
                    gScriptParams[1].iParam = n;
                checkWheel:
                    if (bike->m_wheelStatus[n] == 1)
                        result = true;
                }
            } else {
                if (n == 4) {
                    for (unsigned i = 0; i < 4; i++)
                        if (((CAutomobile*)veh)->m_damageManager.GetWheelStatus(i) == 1)
                            result = true;
                } else if (((CAutomobile*)veh)->m_damageManager.GetWheelStatus(n) == 1)
                    result = true;
            }
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x4a2: { // vehicle (handle) 0x6cff90 (params 1-5)
            CollectParameters(6);
            CAutomobile* veh = (CAutomobile*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            x = gScriptParams[1].fParam;
            y = gScriptParams[2].fParam;
            z = gScriptParams[3].fParam;
            veh->TellHeliToGoToCoors(x, y, z,
                             gScriptParams[4].fParam, gScriptParams[5].fParam);
            return 0;
        }
        case 0x4a3: { // V == N (int)
            int* v = GetPointerToScriptVariable(2);
            CollectParameters(1);
            UpdateCompareFlag(*v == gScriptParams[0].iParam);
            return 0;
        }
        case 0x4a4: { // V == N (int, local)
            int* v = GetPointerToScriptVariable(1);
            CollectParameters(1);
            UpdateCompareFlag(*v == gScriptParams[0].iParam);
            return 0;
        }
        case 0x4a5: { // ped (handle) -> 0x45d980 (3 floats)
            CollectParameters(1);
            gPedPool->GetAtRef(gScriptParams[0].iParam)->CreateDeadPedPickupCoors(&x, &y, &z);
            memcpy(&gScriptParams[0], &x, sizeof(float));
            memcpy(&gScriptParams[1], &y, sizeof(float));
            memcpy(&gScriptParams[2], &z, sizeof(float));
            StoreParameters(3);
            return 0;
        }
        case 0x4a6: { // pickup type 0x10 (model 0x93fe68) at (x, y, z) with params 3 / 4; stores its handle
            CollectParameters(5);
            x = gScriptParams[0].fParam;
            y = gScriptParams[1].fParam;
            z = gScriptParams[2].fParam;
            if (z <= -100.0)
                z = (float)(FindGroundZFor2DCoord(x, y) + 0.5);
            CPickups::GetActualPickupIndex(PeekIntParam()); // result unused, as in the original
            CVector pickupPos = CVector(x, y, z);
            gScriptParams[0].iParam = CPickups::GenerateNewOne(pickupPos, gPickupModel_93fe68, 0x10, gScriptParams[3].iParam,
                                                    gScriptParams[4].iParam, false, 0);
            StoreParameters(1);
            return 0;
        }
        case 0x4a7: { // check vehicle appearance
            CollectParameters(1);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            result = false;
            if ((ped->m_nPedFlags & 0x100) && ped->m_pVehicle->GetVehicleAppearance() == 4)
                result = true;
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x4a9: { // check vehicle appearance
            CollectParameters(1);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            result = false;
            if ((ped->m_nPedFlags & 0x100) && ped->m_pVehicle->GetVehicleAppearance() == 3)
                result = true;
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x4ab: { // check vehicle appearance
            CollectParameters(1);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            result = false;
            if ((ped->m_nPedFlags & 0x100) && ped->m_pVehicle->GetVehicleAppearance() == 5)
                result = true;
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x4ad: { // (ped exists with flag 0x100 at +0x40) (ped)
            CollectParameters(1);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            result = false;
            if (ped && (ped->m_physicalFlags & 0x100))
                result = true;
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x4ae: { // V = N (int)
            int* v = GetPointerToScriptVariable(2);
            CollectParameters(1);
            *v = gScriptParams[0].iParam;
            return 0;
        }
        case 0x4af: { // V = N (int, local)
            int* v = GetPointerToScriptVariable(1);
            CollectParameters(1);
            *v = gScriptParams[0].iParam;
            return 0;
        }
        default:
            return -1; // every other command: the original's out-of-range tail
    }
}

// 0x490ea0
void CPhysical::SetBit28(unsigned char a0) { m_physicalFlagBit28 = a0; }

// an anim block's streaming entry released (0x40a130)
// 0x490ed0
void Func_490ed0(int block) { ClearModelFlag4(block + 25575); }

// 0x490ef0
char CRunningScript::ProcessCommands1200To1299(int command) {
    int* variable;
    // MSVC reuses the X coordinate slot for the comparison result.
    union { bool result; tScriptParam coor; };
    char anim[16];
    char label[10];
    CNodeAddress node1, node2;
    float outf;
    CVector point, offset;
    float y, z;
    unsigned int node;
    switch (command) {
        case 0x4b0: { // 0x490f42 global V > N (int)
            variable = GetPointerToScriptVariable(2);
            CollectParameters(1);
            UpdateCompareFlag(*variable > gScriptParams[0].iParam);
            return 0;
        }
        case 0x4b1: { // 0x490f81 local V > N (int)
            variable = GetPointerToScriptVariable(1);
            CollectParameters(1);
            UpdateCompareFlag(*variable > gScriptParams[0].iParam);
            return 0;
        }
        case 0x4b2: { // 0x490fc0 global V < N (int); N is collected first
            CollectParameters(1);
            variable = GetPointerToScriptVariable(2);
            UpdateCompareFlag(gScriptParams[0].iParam > *variable);
            return 0;
        }
        case 0x4b3: { // 0x490ffd local V < N (int); N is collected first
            CollectParameters(1);
            variable = GetPointerToScriptVariable(1);
            UpdateCompareFlag(gScriptParams[0].iParam > *variable);
            return 0;
        }
        case 0x4b4: { // 0x49100a global V >= N (int)
            variable = GetPointerToScriptVariable(2);
            CollectParameters(1);
            UpdateCompareFlag(*variable >= gScriptParams[0].iParam);
            return 0;
        }
        case 0x4b5: { // V >= N (int, local)
            variable = GetPointerToScriptVariable(1);
            CollectParameters(1);
            UpdateCompareFlag(*variable >= gScriptParams[0].iParam);
            return 0;
        }
        case 0x4b6: { // 0x49104c global V <= N (int); N is collected first
            CollectParameters(1);
            variable = GetPointerToScriptVariable(2);
            UpdateCompareFlag(gScriptParams[0].iParam >= *variable);
            return 0;
        }
        case 0x4b7: { // 0x49106e local V <= N (int); N is collected first
            CollectParameters(1);
            variable = GetPointerToScriptVariable(1);
            UpdateCompareFlag(gScriptParams[0].iParam >= *variable);
            return 0;
        }
        case 0x4b8: { // char (handle) weapon in slot (param 1): type, ammo (+0xc), model of the type
            CollectParameters(2);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            int slot = gScriptParams[1].iParam;
            gScriptParams[0].iParam = ped->m_weapons[slot - 1].type;
            gScriptParams[1].iParam = ped->m_weapons[slot - 1].total;
            gScriptParams[2].iParam = CPickups::ModelForWeapon(gScriptParams[0].iParam);
            StoreParameters(3);
            return 0;
        }
        case 0x4b9: { // (x, y, z, f1, f2): 0x453a60 looks up two path nodes near the point; results: node 1 coords, node 2 coords, a float (7 values); compare flag = found
            CollectParameters(5);
            gPaths.Func_453a60(CVector(gScriptParams[0].fParam, gScriptParams[1].fParam, gScriptParams[2].fParam),
                               0, &node1, &node2, &outf, gScriptParams[3].fParam, gScriptParams[4].fParam, 1, 1, 0);
            // Keep both failure paths so MSVC folds the seven stores in the original order.
            if (node1.m_wAreaId != 0xffff) {
                CVector v = gPaths.FindNodeCoorsForScript(node1.Raw(), 0);
                memcpy(gScriptParams, &v, sizeof(v));
                bool ok;
                v = gPaths.FindNodeCoorsForScript(node2.Raw(), &ok);
                if (ok) {
                    memcpy(gScriptParams + 3, &v, sizeof(v));
                    memcpy(gScriptParams + 6, &outf, sizeof(outf));
                    result = true;
                } else {
                    coor.fParam = 0.0f;
                    for (int j = 0; j < 7; ++j)
                        gScriptParams[j] = coor;
                    result = false;
                }
            } else {
                coor.fParam = 0.0f;
                for (int j = 0; j < 7; ++j)
                    gScriptParams[j] = coor;
                result = false;
            }
            StoreParameters(7);
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x4ba: { // set vehicle speed along its matrix +0x10 axis (vehicle, speed / 60); some handlings also get a value at +0x84c
            CollectParameters(2);
            CVehicle* veh = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            float f = (float)(gScriptParams[1].fParam / 60.0);
            CMatrix* m = veh->m_matrix;
            veh->m_vecMoveSpeed = f * m->up;
            if ((veh->m_pHandling->m_nModelFlags & 0x2000000) && veh->m_nVehicleType == 0)
                ((CAutomobile*)veh)->m_wheelSpeed[1] = 0.22f; // type 0 = automobile
            return 0;
        }
        case 0x4bb: // set area visible (area): current area, rw objects outside it deleted
            CollectParameters(1);
            gCurrArea = gScriptParams[0].iParam;
            DeleteRwObjectsNotInArea(gScriptParams[0].iParam);
            return 0;
        case 0x4bc: // commands that do nothing (one shared body in the original, case label 0x490f6c)
        case 0x4be:
        case 0x4bf:
        case 0x4c7:
        case 0x4f5:
        case 0x507:
        case 0x50b:
            return 0;
        case 0x4bd: { // vehicle flag +0x42b bit 3 (vehicle, on)
            CollectParameters(2);
            CVehicle* veh = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam)
                veh->m_vehicleFlagBytes[3] |= 8;
            else
                veh->m_vehicleFlagBytes[3] &= 0xf7;
            return 0;
        }
        case 0x4c0: { // 0x4657f0 (point a, point b, flag)
            CollectParameters(7);
            CRoadBlocks::RegisterScriptRoadBlock(CVector(gScriptParams[0].fParam, gScriptParams[1].fParam, gScriptParams[2].fParam),
                CVector(gScriptParams[3].fParam, gScriptParams[4].fParam, gScriptParams[5].fParam), gScriptParams[6].iParam != 0);
            return 0;
        }
        case 0x4c1:
            CRoadBlocks::ClearScriptRoadBlocks();
            return 0;
        case 0x4c4: { // ped-relative offset (ped, x, y, z) -> world position
            CollectParameters(4);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            offset = CVector(gScriptParams[1].fParam, gScriptParams[2].fParam, gScriptParams[3].fParam);
            CMatrix* mat = ped->m_matrix;
            point = Multiply3x3(*mat, offset);
            point += *EntityPos_b3((CPhysical*)ped);
            memcpy(gScriptParams, &point, sizeof(point));
            StoreParameters(3);
            return 0;
        }
        case 0x4c5: { // ped flag +0x470 bit 18: compare flag = it was set; cleared
            CollectParameters(1);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            result = false;
            if (ped) {
                unsigned flags = ped->m_nSecondPedFlags;
                if (flags & 0x40000) {
                    flags &= ~0x40000u;
                    result = true;
                    ped->m_nSecondPedFlags = flags;
                }
            }
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x4c8: { // char in vehicle of kind 5 or 3 (ped)
            CollectParameters(1);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            result = false;
            if (ped->m_nPedFlags & 0x100) {
                if (ped->m_pVehicle->GetVehicleAppearance() == 5 || ped->m_pVehicle->GetVehicleAppearance() == 3)
                    result = true;
            }
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x4ce: { // add short range sprite blip for coord (x, y, z, sprite) -> blip
            CollectParameters(4);
            coor.fParam = gScriptParams[0].fParam;
            y = gScriptParams[1].fParam;
            z = gScriptParams[2].fParam;
            if (z <= -100.0)
                z = FindGroundZFor2DCoord(coor.fParam, y);
            GetActualBlipArrayIndex(PeekIntParam());
            int blip = SetShortRangeCoordBlip(4, CVector(coor.fParam, y, z), 5, 3, (intptr_t)name);
            SetBlipSprite(blip, gScriptParams[3].iParam);
            gScriptParams[0].iParam = blip;
            StoreParameters(1);
            return 0;
        }
        case 0x4d0: { // 0x6d0050 of a vehicle with a heading (vehicle, degrees): + 90 degrees, in radians wrapped into [0, 2 pi]
            CollectParameters(2);
            CAutomobile* veh = (CAutomobile*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            float a = (float)(gScriptParams[1].fParam + 90.0);
            outf = (float)((double)a * PI / 180.0);
            while (outf < 0.0)
                outf += TWO_PI;
            while (outf > TWO_PI)
                outf -= TWO_PI;
            veh->SetHeliOrientation(outf);
            return 0;
        }
        case 0x4d1: { // 0x491642 vehicle (handle): clear heli orientation (0x6d0060)
            CollectParameters(1);
            CAutomobile* veh = (CAutomobile*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            veh->ClearHeliOrientation();
            return 0;
        }
        case 0x4d2: { // 0x6d0070 of a vehicle with 5 floats
            CollectParameters(6);
            CAutomobile* veh = (CAutomobile*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            float* f = &gScriptParams[0].fParam;
            veh->TellPlaneToGoToCoors(f[1], f[2], f[3], f[4], f[5]);
            return 0;
        }
        case 0x4d3: { // closest car node to (x, y, z) (nth = param - 1) -> its coords; compare flag = found
            CollectParameters(4);
            coor.fParam = gScriptParams[0].fParam;
            y = gScriptParams[1].fParam;
            z = gScriptParams[2].fParam;
            if (z <= -100.0)
                z = FindGroundZFor2DCoord(coor.fParam, y);
            bool ok;
            unsigned int address = *gPaths.Func_4533f0(&node, CVector(coor.fParam, y, z), 0, 999999.875f, 0, 1, gScriptParams[3].iParam - 1, 0, 0, 0);
            CVector v = gPaths.FindNodeCoorsForScript(address, &ok);
            if (ok) {
                memcpy(gScriptParams, &v, sizeof(v));
                result = true;
            } else {
                tScriptParam zero;
                zero.fParam = 0.0f;
                gScriptParams[1] = zero;
                gScriptParams[2] = zero;
                gScriptParams[0] = zero;
                result = false;
            }
            StoreParameters(3);
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x4d5: { // corona at (x, y, z) (size, texture, flare, r, g, b)
            CollectParameters(9);
            coor.fParam = gScriptParams[0].fParam;
            y = gScriptParams[1].fParam;
            z = gScriptParams[2].fParam;
            if (z <= -100.0)
                z = FindGroundZFor2DCoord(coor.fParam, y);
            RegisterCorona((uintptr_t)this + (uintptr_t)this->ip, 0, (unsigned char)gScriptParams[6].iParam,
                           (unsigned char)gScriptParams[7].iParam, (unsigned char)gScriptParams[8].iParam, 0xff, VectorArg(CVector(coor.fParam, y, z)),
                           gScriptParams[3].fParam, 150.0f, (unsigned char)gScriptParams[4].iParam,
                           (unsigned char)gScriptParams[5].iParam, 1, 0, 0, 0.0f, 0, 0.2f, 0, 15.0f, 0, 0);
            return 0;
        }
        case 0x4d6: // byte 0xcb92d1 = (param == 0)
            CollectParameters(1);
            CVehicle::bDisableRemoteDetonationOnContact = gScriptParams[0].iParam == 0;
            return 0;
        case 0x4d7: { // char (handle) +0x40 bit 13 = param 1
            CollectParameters(2);
            CPed* entity = gPedPool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam)
                entity->m_physicalFlags |= 0x2000;
            else
                entity->m_physicalFlags &= 0xffffdfff;
            return 0;
        }
        case 0x4d8: { // char (handle) +0x470 bit 20 = param 1
            CollectParameters(2);
            CPed* entity = gPedPool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam)
                entity->m_nSecondPedFlags |= 0x100000;
            else
                entity->m_nSecondPedFlags &= 0xffefffff;
            return 0;
        }
        case 0x4d9: { // object (handle) +0x40 bit 28 = param 1
            CollectParameters(2);
            CObject* entity = ((CObject*)gObjectPool->GetAtRef(gScriptParams[0].iParam));
            if (gScriptParams[1].iParam)
                entity->m_physicalFlags |= 0x10000000;
            else
                entity->m_physicalFlags &= ~0x10000000u;
            return 0;
        }
        case 0x4da: // condition: object (handle) has collided (count +0xb9)
            CollectParameters(1);
            result = false;
            if (((CObject*)gObjectPool->GetAtRef(gScriptParams[0].iParam))->m_numCollidedEntities > 0)
                result = true;
            UpdateCompareFlag(result);
            return 0;
        case 0x4db: // 0x5617d0 of the current player's info
            gPlayerInfos[gPlayerIndex].BlowUpRCBuggy(0);
            return 0;
        case 0x4dd: // char (handle) +0x548 as int
            CollectParameters(1);
            gScriptParams[0].iParam = (int)gPedPool->GetAtRef(gScriptParams[0].iParam)->m_fArmour;
            StoreParameters(1);
            return 0;
        case 0x4df: { // vehicle flag +0x42b bit 4 (vehicle, on)
            CollectParameters(2);
            CVehicle* veh = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam)
                veh->m_vehicleFlagBytes[3] |= 0x10;
            else
                veh->m_vehicleFlagBytes[3] &= 0xef;
            return 0;
        }
        case 0x4e0: // vehicle (handle) +0x3dd = param 1
            CollectParameters(2);
            ((CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->m_autoPilot.m_nStraightLineDistance = (char)gScriptParams[1].iParam;
            return 0;
        case 0x4e1: // 0x6de070 of a vehicle
            CollectParameters(1);
            ((CAutomobile*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->PopBoot();
            return 0;
        case 0x4e2: // takes two parameters and does nothing
            CollectParameters(2);
            return 0;
        case 0x4e3: // 0x4eed60 (param 1 as short, param 2, -1, -1, -1)
            CollectParameters(3);
            SetCJMood((unsigned short)gScriptParams[1].iParam, gScriptParams[2].iParam, -1, -1, -1);
            return 0;
        case 0x4e4: { // request collision at (x, y)
            CollectParameters(2);
            RequestCollision(&VectorArg(CVector(gScriptParams[0].fParam, gScriptParams[1].fParam, 0.0f))->x, gCurrArea);
            return 0;
        }
        case 0x4e5: // LocateObjectCommand: one shared body in the original (case label 0x491b29)
        case 0x4e6:
            LocateObjectCommand(command);
            return 0;
        case 0x4e7: { // condition: object (handle) exists and has +0x40 bit 8
            CollectParameters(1);
            CObject* obj = (CObject*)gObjectPool->GetAtRef(gScriptParams[0].iParam);
            result = false;
            if (obj && (obj->m_physicalFlags & 0x100))
                result = true;
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x4e9: // 0x491b6e: object-in-area check (command), as the 0x4e5 path passes the command
            ObjectInAreaCheckCommand(command);
            return 0;
        case 0x4ea:
            ObjectInAreaCheckCommand(command);
            return 0;
        case 0x4eb: { // ped (handle) gets a script task (0xc, param 1)
            CollectParameters(2);
            CTask* t = new CTaskSimpleDuckToggle(gScriptParams[1].iParam);
            GivePedScriptedTask(gScriptParams[0].iParam, t, command);
            return 0;
        }
        case 0x4ed: { // request animation (block name)
            ReadTextLabel(anim, 0x10);
            int b = CAnimManager::GetAnimationBlockIndex(anim);
            RequestAnim(b, 4);
            gScriptModels.Add(b, 1, this);
            return 0;
        }
        case 0x4ee: { // condition: animation block (anim) loaded
            ReadTextLabel(anim, 16);
            CAnimBlock* block = CAnimManager::GetAnimationBlock(anim);
            result = false;
            if (block->isLoaded == 1)
                result = true;
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x4ef: { // remove animation (block name)
            ReadTextLabel(anim, 0x10);
            int b = CAnimManager::GetAnimationBlockIndex(anim);
            if (b != -1 && gScriptModels.Remove(b, 1, this))
                Func_490ed0(b);
            return 0;
        }
        case 0x4f0: { // condition: ped (handle) +0x1c bit 18
            CollectParameters(1);
            result = false;
            if (gPedPool->GetAtRef(gScriptParams[0].iParam)->m_flags & 0x40000)
                result = true;
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x4f1: { // condition: vehicle (handle) +0x1c bit 18
            CollectParameters(1);
            result = false;
            if (((CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->m_flags & 0x40000)
                result = true;
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x4f4: { // ped (param 0) 0x6040f0 (object param 1, position params 2-4, param 5 as short, param 6 degrees to radians, param 7)
            CollectParameters(8);
            CVector p = CVector(gScriptParams[2].fParam, gScriptParams[3].fParam, gScriptParams[4].fParam);
            float rad = (float)(gScriptParams[6].fParam * 3.1415927410125732 / 180.0);
            CObject* obj = (CObject*)gObjectPool->GetAtRef(gScriptParams[1].iParam);
            gPedPool->GetAtRef(gScriptParams[0].iParam)
                ->AttachPedToEntity((CEntity*)obj, p, (unsigned short)gScriptParams[5].iParam, rad, gScriptParams[7].iParam);
            return 0;
        }
        case 0x4f7: { // on-screen counter with text (variable, type, label, slot param - 1)
            unsigned short var = GetIndexOfGlobalVariable();
            CollectParameters(2);
            ReadTextLabel(label, 8);
            gText.Get(label); // result unused, as in the original
            gOnscreenTimer.AddCounter(var, (unsigned short)gScriptParams[0].iParam, label, gScriptParams[1].iParam - 1);
            return 0;
        }
        case 0x4f8: { // (set piece type, two corners, two spawn/target pairs)
            CollectParameters(13);
            AddSetPiece((unsigned char)gScriptParams[0].iParam,
                CSetPiecePoint(gScriptParams[1].fParam, gScriptParams[2].fParam),
                CSetPiecePoint(gScriptParams[3].fParam, gScriptParams[4].fParam),
                CSetPiecePoint(gScriptParams[5].fParam, gScriptParams[6].fParam),
                CSetPiecePoint(gScriptParams[7].fParam, gScriptParams[8].fParam),
                CSetPiecePoint(gScriptParams[9].fParam, gScriptParams[10].fParam),
                CSetPiecePoint(gScriptParams[11].fParam, gScriptParams[12].fParam));
            return 0;
        }
        case 0x4f9: // 0x5788f0 (param 0 - 1, param 1)
            CollectParameters(2);
            if (gScriptParams[1].iParam)
                Func_5788f0(gScriptParams[0].iParam - 1, true);
            else
                Func_5788f0(gScriptParams[0].iParam - 1, false);
            return 0;
        case 0x4fa: // 0x578940 (param != 0)
            CollectParameters(1);
            if (gScriptParams[0].iParam)
                Func_578940(true);
            else
                Func_578940(false);
            return 0;
        case 0x4fc: { // (player): the 6 dwords at player info +0x118, then cleared
            CollectParameters(1);
            CPlayerInfo* info = &gPlayerInfos[gScriptParams[0].iParam];
            // Three time/distance pairs, copied as raw words.
            memcpy(gScriptParams, &info->m_nBestCarTwoWheelsTimeMs, 6 * sizeof(tScriptParam));
            StoreParameters(6);
            info->m_nBestCarTwoWheelsTimeMs = 0;
            info->m_fBestCarTwoWheelsDistM = 0;
            info->m_nBestBikeWheelieTimeMs = 0;
            info->m_fBestBikeWheelieDistM = 0;
            info->m_nBestBikeStoppieTimeMs = 0;
            info->m_fBestBikeStoppieDistM = 0;
            return 0;
        }
        case 0x4fe: { // vehicle (handle): virtual +0xb0 (param 1 as byte, 1); for a vehicle with +0x590 == 9 param 1 2 / 3 become 0 / 1
            CollectParameters(2);
            CVehicle* veh = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            if (veh->m_nVehicleType == 9) {
                if (gScriptParams[1].iParam == 2)
                    gScriptParams[1].iParam = 0;
                else if (gScriptParams[1].iParam == 3)
                    gScriptParams[1].iParam = 1;
                veh->BurstTyre((unsigned char)gScriptParams[1].iParam, 1);
            } else {
                veh->BurstTyre((unsigned char)gScriptParams[1].iParam, 1);
            } // CVehicle slot 44 (0x6f1110)
            return 0;
        }
        case 0x500: { // (player, slot): the hash at player info +8 -> +0x28 + 4 * slot == hash of the label
            CollectParameters(2);
            int h = gPlayerInfos[gScriptParams[0].iParam].m_PlayerData.m_pPedClothesDesc->field_0[10 + gScriptParams[1].iParam];
            char key[16];
            ReadTextLabel(key, 0x10);
            result = h == (int)HashKeyUpper(key);
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x501: { // player (index) +0x153 = param 1 != 0
            CollectParameters(2);
            CPlayerInfo* info = &gPlayerInfos[gScriptParams[0].iParam];
            if (gScriptParams[1].iParam)
                info->m_bCanDoDriveBy = true;
            else
                info->m_bCanDoDriveBy = false;
            return 0;
        }
        case 0x503: { // creates a ped (type, model, x, y, z) at the point with a stand-still task; returns its handle
            CollectParameters(5);
            CVector pos(gScriptParams[2].fParam, gScriptParams[3].fParam, gScriptParams[4].fParam);
            int pedType = gScriptParams[0].iParam;
            int model = gScriptParams[1].iParam;
            intptr_t arg = Func_56f430(&pos);
            CPed* ped = AddPed(pedType, model, &pos, true);
            CTask* t = new CTaskComplexUseSwatRope(arg);
            ped->GetIntelligence()->GetTaskManager()->SetTask(t, 3, 0);
            int slot = GetScriptedTaskSlot();
            ms_scriptedTasks[slot].SetTask((CEntity*)ped, command, t);
            ped->SetCharCreatedBy(2);
            ped->m_nPedFlags &= 0x7fffffff;
            CTask* s = new CTaskSimpleStandStill(999999, true, false, 8.0f);
            ped->GetIntelligence()->GetTaskManager()->SetTask(s, 4, 0);
            // sic: Steam passes the unset offset at [ebp-0x6c], not the rope position.
            ClearSpaceForMissionEntity(&offset, (CEntity*)ped);
            if (missionCleanup)
                ped->m_flags |= 0x40000;
            gPedTypeCounts[0]++;
            gScriptParams[0].iParam = gPedPool->GetRef(ped);
            StoreParameters(1);
            if (missionCleanup)
                MissionCleanUp.Add(gScriptParams[0].iParam, 2);
            return 0;
        }
        case 0x506: // 0x916448 / 0x916449 = params 1 / 2 (param 0 unused)
            CollectParameters(3);
            g_916448 = (char)gScriptParams[1].iParam;
            g_916449 = (char)gScriptParams[2].iParam;
            return 0;
        case 0x508: // vehicle (handle) 0x6d2270
            CollectParameters(1);
            ((CAutomobile*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->CloseAllDoors();
            return 0;
        case 0x509: { // get distance between coords 2d (x1, y1, x2, y2) -> distance
            CVector2D first, other;
            CollectParameters(4);
            first.x = gScriptParams[0].fParam;
            first.y = gScriptParams[1].fParam;
            other.x = gScriptParams[2].fParam;
            other.y = gScriptParams[3].fParam;
            // The inline call lets the result reuse the first vector's stack slot.
            struct Diff {
                static float Distance(float x, float y) {
                    CVector2D d(x, y);
                    return d.Magnitude();
                }
            };
            CVector2D delta(first.x - other.x, first.y - other.y);
            gScriptParams[0].fParam = Diff::Distance(delta.x, delta.y);
            StoreParameters(1);
            return 0;
        }
        case 0x50a: { // distance between two 3d points
            CollectParameters(6);
            CVector d;
            d = CVector(gScriptParams[0].fParam, gScriptParams[1].fParam, gScriptParams[2].fParam)
                - CVector(gScriptParams[3].fParam, gScriptParams[4].fParam, gScriptParams[5].fParam);
            gScriptParams[0].fParam = d.Magnitude();
            StoreParameters(1);
            return 0;
        }
        case 0x50e: // object (handle) +0x128 = vehicle (handle param 1)
            CollectParameters(2);
            {
                CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[1].iParam);
                ((CObject*)gObjectPool->GetAtRef(gScriptParams[0].iParam))->m_ignoredCollisionEntity = (CEntity*)v;
            }
            return 0;
        case 0x50f: // returns 0x940880
            gScriptParams[0].iParam = gMaximumWantedLevel;
            StoreParameters(1);
            return 0;
        case 0x512: { // print help forever (text label); also added to the brief once help was shown before
            ReadTextLabel(label, 8);
            char* text = gText.Get(label);
            if (gDisplayNonMiniGameHelpMessages || field_c8 || !gFlag) {
                SetHelpMessage(text, 0, 1, 0);
                if (gHelpFlag)
                    AddToBrief(text, -1, -1, -1, -1, -1, -1, 0);
            }
            gHelpFlag = 1;
            return 0;
        }
        case 0x513: { // text (label, as 0x6cda20) shown by 0x594f60 (param 0, 0, 1) when 0xabbe27 or this script +0xc8 or not 0xabbe28
            ReadTextLabel(label, 8);
            const char* text = gText.Get(label);
            CollectParameters(1);
            if (gDisplayNonMiniGameHelpMessages || field_c8 || !gFlag)
                SetHelpMessageWithNumber(text,gScriptParams[0].iParam, 0, 1);
            return 0;
        }
        default:
            return -1; // every other command: the original's out-of-range tail
    }
}

// 0x4925d0
char CRunningScript::ProcessCommands1300To1399(int command) {
    CVector2D d;
    bool result;
    float x, y, z;
    char label[10];
    CVector pos;
    switch (command) {
        case 0x515: // commands that do nothing (one shared body in the original, case label 0x4925fa)
        case 0x521:
        case 0x522:
        case 0x523:
        case 0x524:
        case 0x525:
        case 0x540:
        case 0x545:
        case 0x548:
        case 0x54b:
        case 0x54d:
        case 0x551:
        case 0x552:
        case 0x556:
        case 0x557:
        case 0x55b:
        case 0x569:
            return 0;
        case 0x517: { // pickup at (x, y, z) with a text label, type 0x11, model 0x93fe70; stores its handle
            CollectParameters(3);
            x = gScriptParams[0].fParam;
            y = gScriptParams[1].fParam;
            z = gScriptParams[2].fParam;
            if (z <= -100.0)
                z = FindGroundZFor2DCoord(x, y) + 0.5;
            ReadTextLabel(label, 8);
            gText.Get(label);
            CPickups::GetActualPickupIndex(PeekIntParam());
            CVector pickupPos = CVector(x, y, z);
            gScriptParams[0].iParam = CPickups::GenerateNewOne(pickupPos, gModelId_93fe70, 0x11, 0, 0, false, label);
            StoreParameters(1);
            return 0;
        }
        case 0x518: { // as 0x517 with type 0x12, model 0x93fe74 and an amount (param 4)
            CollectParameters(4);
            x = gScriptParams[0].fParam;
            y = gScriptParams[1].fParam;
            z = gScriptParams[2].fParam;
            if (z <= -100.0)
                z = FindGroundZFor2DCoord(x, y) + 0.5;
            ReadTextLabel(label, 8);
            gText.Get(label);
            CPickups::GetActualPickupIndex(PeekIntParam());
            CVector pickupPos = CVector(x, y, z);
            gScriptParams[0].iParam = CPickups::GenerateNewOne(pickupPos, gPickupModel, 0x12, gScriptParams[3].iParam, 0, false, label);
            StoreParameters(1);
            return 0;
        }
        case 0x519: { // vehicle (handle) frozen (param 1: flags 0x200c set, physics step 0x5542f0, speeds 0) or not
            CollectParameters(2);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam) {
                v->m_physicalFlags |= 0x200c;
                ((CPhysical*)v)->SkipPhysics();
                v->m_vecMoveSpeed = CVector(0, 0, 0);
                v->m_vecTurnSpeed = CVector(0, 0, 0); // the six floats +0x44..+0x58
            } else {
                v->m_physicalFlags &= 0xffffdff3;
            }
            return 0;
        }
        case 0x51a: { // (ped, ped): ped 1's entity +0x764 is ped 2 or ped 2's vehicle
            CollectParameters(2);
            CPed* a = gPedPool->GetAtRef(gScriptParams[0].iParam);
            CPed* b = gPedPool->GetAtRef(gScriptParams[1].iParam);
            result = false;
            CPed* e;
            if (a && (e = a->m_pLastEntityDamage) != 0) {
                if (e == b)
                    result = true;
                if ((b->m_nPedFlags & 0x100) && (CEntity*)e == (CEntity*)b->m_pVehicle)
                    result = true;
            }
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x51b: { // (ped, vehicle): ped's +0x764 entity is the vehicle
            CollectParameters(2);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            result = false;
            if (ped) {
                CPed* e = ped->m_pLastEntityDamage;
                if (e && (CEntity*)e == (CEntity*)gVehiclePool->GetAtRef(gScriptParams[1].iParam))
                    result = true;
            }
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x51c: { // (vehicle, ped or -1): vehicle's +0x50c entity is the ped / its vehicle; with -1: its (+0x36 & 7) == 3
            CollectParameters(2);
            CVehicle* veh = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            int h = gScriptParams[1].iParam;
            CPed* ped;
            if (gScriptParams[1].iParam != -1)
                ped = gPedPool->GetAtRef(gScriptParams[1].iParam); // ped is read only when h != -1 (the original keeps the opcode word here)
            result = false;
            if (veh) {
                CEntity* e = veh->m_pLastDamageEntity;
                if (e) {
                    if (h != -1) {
                        if (e == (CEntity*)ped)
                            result = true;
                        if ((ped->m_nPedFlags & 0x100) && e == (CEntity*)ped->m_pVehicle)
                            result = true;
                    } else if ((e->m_typeStatus & 7) == 3)
                        result = true;
                }
            }
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x51d: { // (vehicle, vehicle or -1): vehicle's +0x50c entity is the other vehicle; with -1: its (+0x36 & 7) == 2
            CollectParameters(2);
            CVehicle* veh = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            CVehicle* other;
            if (gScriptParams[1].iParam != -1)
                other = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[1].iParam); // other is read only when the param is not -1
            result = false;
            if (veh) {
                CEntity* e = veh->m_pLastDamageEntity;
                if (e) {
                    if (gScriptParams[1].iParam != -1) {
                        if (e == (CEntity*)other)
                            result = true;
                    } else if ((e->m_typeStatus & 7) == 2)
                        result = true;
                }
            }
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x51e: // current radio station (0x93c998 0x5131c0) - 1
            gScriptParams[0].iParam = AudioEngine.GetCurrentRadioStationID() - 1;
            StoreParameters(1);
            return 0;
        case 0x526: { // (ped, on): flag 0x800000 at +0x470
            CollectParameters(2);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam)
                ped->m_nSecondPedFlags |= 0x800000;
            else
                ped->m_nSecondPedFlags &= ~0x800000u;
            return 0;
        }
        case 0x52c: { // (player, value): player byte +0x44 = value, +0x45 = 0; 0x73b830 when value is 0
            CollectParameters(2);
            CPlayerInfo* pl = &gPlayerInfos[gScriptParams[0].iParam];
            pl->m_PlayerData.m_nDrunkenness = (char)gScriptParams[1].iParam;
            pl->m_PlayerData.m_nFadeDrunkenness = 0;
            if ((char)gScriptParams[1].iParam == 0)
                Func_73b830();
            return 0;
        }
        case 0x53e: { // (x1, y1, x2, y2, model or -1): handle of the last vehicle in the pool inside the box (flags +0x42a |= 2), or -1
            CollectParameters(5);
            int h = -1;
            int i = gVehiclePool->size;
            while (i-- && h == -1) {
                if (gVehiclePool->IsFreeAt(i))
                    continue;
                CVehicle* v = &gVehiclePool->objects[i];
                if (!v)
                    continue;
                if (v->GetVehicleAppearance() != 1 && v->GetVehicleAppearance() != 2)
                    continue;
                int model = v->m_modelIndex;
                if (model != gScriptParams[4].iParam && gScriptParams[4].iParam >= 0)
                    continue;
                if (!v->CanBeDeleted())
                    continue;
                if (!v->IsWithinArea(gScriptParams[0].fParam, gScriptParams[1].fParam, gScriptParams[2].fParam, gScriptParams[3].fParam))
                    continue;
                h = gVehiclePool->GetRef((CVehiclePoolSlot*)v);
                v->m_vehicleFlagBytes[2] |= 2;
            }
            gScriptParams[0].iParam = h;
            StoreParameters(1);
            return 0;
        }
        case 0x53f: { // (vehicle, on): bit 0x80 of +0x42b cleared when on
            CollectParameters(2);
            CVehicle* veh = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam)
                veh->m_vehicleFlagBytes[3] &= 0x7f;
            else
                veh->m_vehicleFlagBytes[3] |= 0x80;
            return 0;
        }
        case 0x541: { // (vehicle): at most every 150 ms an area effect (weapon 0x26) in front of it, audio event 0x95
            CollectParameters(1);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            if (gTimeMs > v->m_nGunFiringTime + 150) {
                // The original constructs the local but has no destructor call or EH frame.
                union { void* align; unsigned char data[sizeof(CWeapon)]; } storage;
                new (storage.data) CWeapon(0x26, 0x1388);
                CWeapon& w = *(CWeapon*)storage.data;
                CVector a = gVec_94b37c;
                CVector t;
                CMatrix* mat = v->m_matrix;
                a = *MultiplyMatrixWithVector(&t, mat, &a) + v->m_vecMoveSpeed * gTimeStep;
                w.FireInstantHit((CEntity*)v, &a, &a, 0, 0, 0, 0, 1);
                d.x = 0.0f;
                d.y = 0.1f;
                w.FireAreaEffect(v, &a, &d, 0.025f);
                AudioEngine.ReportWeaponEvent(0x95, 0x26, (CEntity*)v);
                v->m_nGunFiringTime = gTimeMs;
            }
            return 0;
        }
        case 0x547: { // (ped, vehicle): ped (or the vehicle it is in) has collided with the vehicle
            CollectParameters(2);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            CVehicle* veh = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[1].iParam);
            result = false;
            if (ped->m_nPedFlags & 0x100) {
                if (ped->m_pVehicle->HasCollidedWith(veh))
                    result = true;
            } else if (ped->HasCollidedWith(veh)) {
                result = true;
            }
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x54a: { // (ped, on): flag 0x4000000 at +0x470
            CollectParameters(2);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam)
                ped->m_nSecondPedFlags |= 0x4000000;
            else
                ped->m_nSecondPedFlags &= ~0x4000000u;
            return 0;
        }
        case 0x54c: { // load mission text (table name)
            ReadTextLabel(label, 8);
            gText.LoadMissionText(label);
            return 0;
        }
        case 0x54e: { // char (handle) +0x764 = 0 (when it exists)
            CollectParameters(1);
            CPed* p = gPedPool->GetAtRef(gScriptParams[0].iParam);
            if (p)
                p->m_pLastEntityDamage = (CPed*)(intptr_t)0;
            return 0;
        }
        case 0x54f: { // vehicle (handle) +0x50c = 0 (when it exists)
            CollectParameters(1);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            if (v)
                v->m_pLastDamageEntity = 0;
            return 0;
        }
        case 0x550: { // keep object in memory (object, on): flags 0x2004 at +0x40
            CollectParameters(2);
            CObject* obj = (CObject*)gObjectPool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam)
                obj->m_physicalFlags |= 0x2004;
            else
                obj->m_physicalFlags &= ~0x2004u;
            return 0;
        }
        case 0x555: // char (handle) 0x602690 (param 1)
            CollectParameters(2);
            gPedPool->GetAtRef(gScriptParams[0].iParam)->RemoveWeapon(gScriptParams[1].iParam);
            return 0;
        case 0x55d: { // (player, on): byte +0x14e
            CollectParameters(2);
            CPlayerInfo* pl = &gPlayerInfos[gScriptParams[0].iParam];
            if (gScriptParams[1].iParam)
                pl->m_bFireProof = true;
            else
                pl->m_bFireProof = false;
            return 0;
        }
        case 0x55e: { // (player, add): byte +0x14f += add; the player ped's float +0x540 = that byte
            CollectParameters(2);
            CPlayerInfo* pl = &gPlayerInfos[gScriptParams[0].iParam];
            pl->m_nMaxHealth += (char)gScriptParams[1].iParam;
            ((CPed*)pl->m_ped)->m_fHealth = (float)pl->m_nMaxHealth;
            return 0;
        }
        case 0x55f: { // (player, add): byte +0x150 += add; the player ped's float +0x548 = that byte
            CollectParameters(2);
            CPlayerInfo* pl = &gPlayerInfos[gScriptParams[0].iParam];
            pl->m_nMaxArmour += (char)gScriptParams[1].iParam;
            ((CPed*)pl->m_ped)->m_fArmour = (float)pl->m_nMaxArmour;
            return 0;
        }
        case 0x560: { // create random char as driver (vehicle) -> ped handle
            CollectParameters(1);
            CVehicle* veh = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            CPed* ped = AddPedInCar(veh, 1, -1, 0, 0, 0);
            ped->SetCharCreatedBy(2);
            ped->GetIntelligence()->GetTaskManager()->SetTask((CTask*)0, 3, 0);
            ped->m_nPedFlags &= 0x7fffffff;
            gPedTypeCounts[0]++;
            gScriptParams[0].iParam = gPedPool->GetRef(ped);
            StoreParameters(1);
            if (missionCleanup)
                MissionCleanUp.Add(gScriptParams[0].iParam, 2);
            return 0;
        }
        case 0x561: { // create random char as driver (vehicle, param 2) -> ped handle (0x560 without the task)
            CollectParameters(2);
            CVehicle* veh = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            CPed* ped = AddPedInCar(veh, 0, -1, gScriptParams[1].iParam, 0, 0);
            ped->SetCharCreatedBy(2);
            ped->m_nPedFlags &= 0x7fffffff;
            gPedTypeCounts[0]++;
            gScriptParams[0].iParam = gPedPool->GetRef(ped);
            StoreParameters(1);
            if (missionCleanup)
                MissionCleanUp.Add(gScriptParams[0].iParam, 2);
            return 0;
        }
        case 0x563: { // (player, ammo): give the player ped weapon 0x1c ammo (or add to the current one's task)
            CollectParameters(2);
            CPlayerInfo* pl = &gPlayerInfos[gScriptParams[0].iParam];
            CPed* ped = (CPed*)pl->m_ped;
            if (ped->m_nPedFlags & 0x100) {
                int w = ped->m_weapons[4].type; // an int (weapon type), not a pointer
                if (w) {
                    if (ped->m_weapons[4].total < gScriptParams[1].iParam)
                        ped->SetAmmo(w, gScriptParams[1].iParam);
                } else {
                    ped->GiveWeapon(0x1c, gScriptParams[1].iParam, 1);
                    ped = (CPed*)pl->m_ped;
                    if (ped->m_nSavedWeapon == 0x37)
                        ped->m_nSavedWeapon = ped->m_weapons[(int)(signed char)ped->m_currentWeaponSlot].type;
                    ((CPed*)pl->m_ped)->SetCurrentWeapon(0x1c);
                }
            }
            return 0;
        }
        case 0x564: { // (vehicle): byte +0x3ba = 0x3a unless it is 0x39 or 0x3a
            CollectParameters(1);
            CVehicle* veh = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            CAutoPilot* pilot = &veh->m_autoPilot;
            if (pilot->m_nCarMission != 0x39 && pilot->m_nCarMission != 0x3a)
                pilot->m_nCarMission = 0x3a;
            return 0;
        }
        case 0x565: { // (x, y, z, type): explosion
            CollectParameters(4);
            CVector pos;
            pos.x = gScriptParams[0].fParam;
            pos.y = gScriptParams[1].fParam;
            pos.z = gScriptParams[2].fParam;
            AddExplosion(0, 0, gScriptParams[3].iParam, pos, 0, 0, -1.0f, 0);
            return 0;
        }
        case 0x566: // link object to interior (object, area byte +0x2f)
            CollectParameters(2);
            ((CObject*)gObjectPool->GetAtRef(gScriptParams[0].iParam))->m_areaCode = (char)gScriptParams[1].iParam;
            return 0;
        case 0x568: { // (ped flag 0x10000000 at +0x470) (ped, on)
            CollectParameters(2);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam)
                ped->m_nSecondPedFlags |= 0x10000000;
            else
                ped->m_nSecondPedFlags &= ~0x10000000u;
            return 0;
        }
        case 0x56a: // (byte 0xbd6f40 set)
            result = false;
            if (gCutsceneWasSkipped != 0)
                result = true;
            UpdateCompareFlag(result);
            return 0;
        case 0x56c: { // char in a vehicle passing 0x70c4c0, not model 430 (ped)
            CollectParameters(1);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            result = false;
            if ((ped->m_nPedFlags & 0x100) && ped->m_pVehicle && ped->m_pVehicle->IsLawEnforcementVehicle() && ped->m_pVehicle->m_modelIndex != 0x1ae)
                result = true;
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x56d: // does char exist (ped)
            CollectParameters(1);
            result = false;
            if (gPedPool->GetAtRef(gScriptParams[0].iParam) != 0)
                result = true;
            UpdateCompareFlag(result);
            return 0;
        case 0x56e: // condition: vehicle (handle) exists
            CollectParameters(1);
            result = false;
            if (gVehiclePool->GetAtRef(gScriptParams[0].iParam) != 0)
                result = true;
            UpdateCompareFlag(result);
            return 0;
        case 0x570: { // radar entry 0x5a0af0 at (x, y, z) (5, 2, 3, this script's name), then 0x5a0f50 with param 4; stores the handle
            CollectParameters(4);
            x = gScriptParams[0].fParam;
            y = gScriptParams[1].fParam;
            z = gScriptParams[2].fParam;
            if (z <= -100.0)
                z = FindGroundZFor2DCoord(x, y);
            GetActualBlipArrayIndex(PeekIntParam());
            pos = CVector(x, y, z);
            int blip = SetShortRangeCoordBlip(5, pos, 2, 3, (intptr_t)name);
            SetBlipSprite(blip, gScriptParams[3].iParam);
            gScriptParams[0].iParam = blip;
            StoreParameters(1);
            return 0;
        }
        case 0x572: // (on): cheat 0x5b when on, else byte 0x9e0cb3 = 0
            CollectParameters(1);
            if (gScriptParams[0].iParam != 0)
                ToggleCheat(0x5b);
            else
                gCheatActive[91] = 0;
            return 0;
        case 0x574: { // (vehicle, on): flags +0x40 0x2004; when on and this+0xc6: re-add to the world with +0x1c |= 0x40000
            CollectParameters(2);
            CVehicle* veh = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam) {
                veh->m_physicalFlags |= 0x2004;
                if (missionCleanup) {
                    WorldRemove(veh);
                    veh->m_flags |= 0x40000;
                    WorldAdd((CEntity*)veh);
                }
            } else {
                veh->m_physicalFlags &= ~0x2004u;
                veh->m_restFrames = 0;
            }
            return 0;
        }
        case 0x575: { // (ped, on): flag 0x2000 at +0x40; when on and this+0xc6: re-add to the world with +0x1c |= 0x40000
            CollectParameters(2);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam) {
                ped->m_physicalFlags |= 0x2000;
                if (missionCleanup) {
                    WorldRemove(ped);
                    ped->m_flags |= 0x40000;
                    WorldAdd((CEntity*)ped);
                }
            } else
                ped->m_physicalFlags &= ~0x2000u;
            return 0;
        }
        default:
            return -1; // every other command: the original's out-of-range tail
    }
}

// 0x493610
float Func_493610(float a0) { return acos(a0); }

// 0x493630
float Func_493630(float a0) { return acos(a0); }

// 0x4936a0
int CTaskSimpleRunAnim::GetTaskType() {
    return (unsigned short)m_nTaskType;
}

// 0x468670
tScriptText::tScriptText() {}
// 0x468690
tScriptRectangle::tScriptRectangle() {}
// 0x756970
CSprite2d::CSprite2d() { m_pTexture = 0; }


// 0x48be80
void Func_48be80(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4) {
    CColPoint out;
    CEntity* hit;
    CVector p1;
    CVector p2;
    CVector p3;
    CVector p4;

    p1.x = x1;
    p1.y = y1;
    p1.z = -1000.0f;
    ProcessVerticalLine(&p1, 1000.0f, &out, &hit, true, false, false, false, true, false, nullptr);
    p1.z = out.point.z + 2.0;

    p2.x = x2;
    p2.y = y2;
    p2.z = -1000.0f;
    ProcessVerticalLine(&p2, 1000.0f, &out, &hit, true, false, false, false, true, false, nullptr);
    p2.z = out.point.z + 2.0;

    p3.x = x3;
    p3.y = y3;
    p3.z = -1000.0f;
    ProcessVerticalLine(&p3, 1000.0f, &out, &hit, true, false, false, false, true, false, nullptr);
    p3.z = out.point.z + 2.0;

    p4.x = x4;
    p4.y = y4;
    p4.z = -1000.0f;
    ProcessVerticalLine(&p4, 1000.0f, &out, &hit, true, false, false, false, true, false, nullptr);
}


// 0x4865d0
void AddToBuildingSwapArray(CEntity* param_1, unsigned int param_2, int param_3) {
    bool bVar1;
    unsigned int uVar2;
    unsigned short uVar3;

    if (((CEntity*)(intptr_t)param_1)->m_IplIndex == '\0') {
        uVar3 = 0;
        bVar1 = false;
        do {
            if (bVar1) goto LAB_00486607;
            if (gBuildingSwapArray[uVar3].m_pBuilding == param_1) {
                bVar1 = true;
            } else {
                uVar3 = uVar3 + 1;
            }
        } while (uVar3 < 0x19);
        if (bVar1) {
        LAB_00486607:
            uVar2 = (unsigned int)uVar3;
            if (param_3 == gBuildingSwapArray[uVar2].m_nOldModelIndex) {
                gBuildingSwapArray[uVar2].m_pBuilding = 0;
                gBuildingSwapArray[uVar2].m_nOldModelIndex = 0xffffffff;
                gBuildingSwapArray[uVar2].m_nNewModelIndex = 0xffffffff;
                return;
            }
        } else {
            uVar3 = 0;
            do {
                if (bVar1) goto LAB_00486663;
                if (gBuildingSwapArray[uVar3].m_pBuilding == 0) {
                    bVar1 = true;
                } else {
                    uVar3 = uVar3 + 1;
                }
            } while (uVar3 < 0x19);
            if (!bVar1) {
                return;
            }
        LAB_00486663:
            uVar2 = (unsigned int)uVar3;
            gBuildingSwapArray[uVar2].m_pBuilding = param_1;
            gBuildingSwapArray[uVar2].m_nOldModelIndex = param_2;
        }
        gBuildingSwapArray[uVar2].m_nNewModelIndex = param_3;
    }
    return;
}

// 0x48b440
void HighlightImportantAngledArea(intptr_t param_1, float param_2, float param_3, float param_4, float param_5, float param_6, float param_7, float param_8, float param_9, float param_10) {
    float fVar1;
    float fVar2;
    float fVar3;
    float fVar4;
    long double fVar5;
    CVector local_18;
    float local_c;
    float local_8;

    double k = 0.5;
    fVar3 = (param_4 + param_2) * k;
    fVar1 = (param_5 + param_3) * k;
    fVar4 = (param_6 + param_4) * k;
    fVar2 = (param_7 + param_5) * k;
    param_5 = fVar3;
    local_8 = fVar4;
    if ((fVar3 <= fVar4) && (local_8 = fVar3, fVar3 < fVar4)) {
        param_5 = fVar4;
    }
    param_4 = fVar1;
    local_c = fVar2;
    if ((fVar1 <= fVar2) && (local_c = fVar1, fVar1 < fVar2)) {
        param_4 = fVar2;
    }
    fVar3 = (param_8 + param_6) * k;
    fVar1 = (param_9 + param_7) * k;
    fVar4 = fVar3;
    if ((local_8 <= fVar3) && (fVar4 = local_8, param_5 < fVar3)) {
        param_5 = fVar3;
    }
    local_8 = fVar4;
    fVar3 = fVar1;
    if ((local_c <= fVar1) && (fVar3 = local_c, param_4 < fVar1)) {
        param_4 = fVar1;
    }
    local_c = fVar3;
    fVar3 = (param_2 + param_8) * k;
    fVar1 = (param_9 + param_3) * k;
    fVar4 = fVar3;
    if ((local_8 <= fVar3) && (fVar4 = local_8, param_5 < fVar3)) {
        param_5 = fVar3;
    }
    local_8 = fVar4;
    fVar3 = fVar1;
    if ((local_c <= fVar1) && (fVar3 = local_c, param_4 < fVar1)) {
        param_4 = fVar1;
    }
    local_c = fVar3;
    local_18.x = (param_5 + local_8) * k;
    local_18.y = (param_4 + local_c) * k;
    fVar5 = (long double)param_10;
    if (fVar5 < (long double)-100.0 != (fVar5 == (long double)-100.0)) {
        fVar5 = (long double)FindGroundZFor2DCoord(local_18.x, local_18.y);
    }
    local_18.z = (float)fVar5;
    RenderIndicatorShadow(param_1, 2, 0, &local_18, (param_5 - local_18.x), (float)0.0, (float)0.0, (local_18.y - param_4), 0);
    return;
}

// 0x486710
void UndoBuildingSwaps() {
    tBuildingSwap* puVar1;
    int iVar2;

    puVar1 = gBuildingSwapArray;
    iVar2 = 0x19;
    do {
        if (puVar1->m_pBuilding != 0) {
            puVar1->m_pBuilding->ReplaceModelIndex(puVar1->m_nOldModelIndex);
            puVar1->m_pBuilding = 0;
            puVar1->m_nNewModelIndex = 0xffffffff;
            puVar1->m_nOldModelIndex = 0xffffffff;
        }
        puVar1 = puVar1 + 1;
        iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
    return;
}


// 0x47d5a0
bool Func_47d5a0(CVector* pos, float x1, float y1, float x2, float y2, float width) {
    float a = (GetRadianAngleBetweenPoints(x1, y1, x2, y2) + HALF_PI);
    while (a < 0.0f)
        a = (a + TWO_PI);
    while (a > TWO_PI)
        a = (a - TWO_PI);
    double sw = sin(a) * width;
    double cw = -cos(a) * width;
    float x4 = x1 + sw;
    float y4 = y1 + cw;
    CVector2D v1;
    v1.x = x2 - x1;
    v1.y = y2 - y1;
    CVector2D v2;
    v2.x = x4 - x1;
    v2.y = y4 - y1;
    double len1Sq = v1.x * v1.x + v1.y * v1.y;
    float len1 = sqrt(len1Sq);
    float len2 = sqrtf(v2.x * v2.x + v2.y * v2.y);
    if (len1Sq > 0.0f) {
        float inv = 1.0f / sqrtf(len1Sq);
        v1.x *= inv;
        v1.y *= inv;
    } else {
        v1.x = 1.0f;
    }
    bool inside = false;
    float dx = pos->x - x1;
    float dy = pos->y - y1;
    float proj1 = dy * v1.y + dx * v1.x;
    if (proj1 >= 0.0f && proj1 <= len1) {
        v2.Normalise();
        float proj2 = dx * v2.x + dy * v2.y;
        if (proj2 >= 0.0f && proj2 <= len2)
            inside = true;
    }
    if (gDbgScriptAreas)
        Func_48be80(x1, y1, x2, y2, x2 + sw, y2 + cw, x4, y4);
    return inside;
}

// 0x47d7f0
bool Func_47d7f0(CVector* pos, float x1, float y1, float z1, float x2, float y2, float z2, float width) {
    if (z1 > z2) {
        float t = z1;
        z1 = z2;
        z2 = t;
    }
    if (pos->z >= z1 && pos->z <= z2)
        return Func_47d5a0(pos, x1, y1, x2, y2, width);
    return false;
}

// 0x488ea0
int AddScriptSphere(intptr_t id, CVector coords, float radius) {
    int i = 0;
    // sic: 0x488eb7 advances before testing. A full table reads and writes index 16.
    if (gScriptSpheres[0].m_bUsed != 0) {
        unsigned off = 0;
        do {
            if (off >= 0x180)
                break;
            off += 0x18;
            i++;
        } while (SphereAt_486570(off)->m_bUsed != 0);
    }
    // the CVector copy is three integer moves in the original (the coords are an argument passed by value)
    gScriptSpheres[i].m_nId = id + i;
    gScriptSpheres[i].m_fRadius = radius;
    gScriptSpheres[i].m_bUsed = 1;
    gScriptSpheres[i].m_vCoords = coords;
    return GetScriptThingHandle_488ad0(i, 0);
}

// 0x48b160
void ScriptDebugCircle2D(float x, float y, float rx, float ry, unsigned int color) {
    // the engine pointer is re-read before every call (the callee may change it)
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(8, (void*)(intptr_t)1);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(6, (void*)(intptr_t)0);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(12, (void*)(intptr_t)1);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(10, (void*)(intptr_t)5);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(11, (void*)(intptr_t)6);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(9, (void*)(intptr_t)2);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(1, (void*)(intptr_t)0);

    short highlight = (short)((gTimeMs >> 6) & 0xf); // short: the original sign-extends it with movsx (0x48b1e1)
    int c = (int)color;
    int r = (c >> 24) & 0xff;
    int g = (c >> 16) & 0xff;
    int b = (c >> 8) & 0xff;
    int a = (unsigned char)color;

    unsigned int verts[14];
    for (int i = 0; i < 16; i++) {
        float a0 = (float)((double)i * (PI / 8));
        float a1 = (float)((double)(i + 1) * (PI / 8));
        *(float*)&verts[0] = sin(a0) * rx + x;
        *(float*)&verts[1] = cos(a0) * ry + y;
        *(float*)&verts[7] = sin(a1) * rx + x;
        *(float*)&verts[8] = cos(a1) * ry + y;
        unsigned int col;
        if (i == highlight) {
            col = ((((((a * 3) >> 2) << 8) | ((r * 3) >> 2)) << 8 | ((g * 3) >> 2)) << 8) | ((b * 3) >> 2);
        } else {
            col = ((((a << 8) | r) << 8 | g) << 8) | b;
        }
        verts[4] = col;
        verts[11] = col;
        RwIm2DRenderLine((RwIm2DVertex*)verts, 2, 0, 1);
    }

    gRwEngineInstance->dOpenDevice.fpRenderStateSet(12, (void*)(intptr_t)0);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(6, (void*)(intptr_t)1);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(8, (void*)(intptr_t)1);
}

// 0x48c680
void CRunningScript::LocateCharCharCommand(int command) {
    bool is3d = (command >= 0x104 && command <= 0x106);
    CollectParameters(is3d ? 6 : 5);
    CPed* ped1 = gPedPool->GetAtRef(gScriptParams[0].iParam);
    CPed* ped2 = gPedPool->GetAtRef(gScriptParams[1].iParam);
    bool inCar = (ped1->m_nPedFlags >> 8 & 1) != 0;
    CEntity* e1 = inCar && ped1->m_pVehicle ? (CEntity*)ped1->m_pVehicle : (CEntity*)ped1;
    CVector* p1 = e1->m_matrix ? &e1->m_matrix->pos : (CVector*)&e1->m_placement;
    bool inCar2 = (ped2->m_nPedFlags & 0x100) != 0;
    CEntity* e2 = inCar2 && ped2->m_pVehicle ? (CEntity*)ped2->m_pVehicle : (CEntity*)ped2;
    CVector* p2 = e2->m_matrix ? &e2->m_matrix->pos : (CVector*)&e2->m_placement;

    float rx = gScriptParams[2].fParam;
    float ry = gScriptParams[3].fParam;
    float rz = is3d ? gScriptParams[4].fParam : 0.0f;
    float marker = is3d ? gScriptParams[5].fParam : gScriptParams[4].fParam;

    char result = 0;
    bool inRange = (p1->x >= p2->x - rx && p1->x <= p2->x + rx &&
                    p1->y >= p2->y - ry && p1->y <= p2->y + ry &&
                    (!is3d || (p1->z >= p2->z - rz && p1->z <= p2->z + rz)));
    if (inRange) {
        switch (command) {
            case 0xf2:
            case 0x104:
                result = 1;
                break;
            case 0xf3:
            case 0x105:
                if (!inCar)
                    result = 1;
                break;
            case 0xf4:
            case 0x106:
                if (inCar)
                    result = 1;
                break;
        }
    }
    UpdateCompareFlag(result);
    if (marker != 0.0f)
        HighlightImportantArea((intptr_t)this + (intptr_t)ip, p2->x - rx, p2->y - ry, p2->x + rx, p2->y + ry,
                                      is3d ? p2->z : -100.0f);
    if (gDbgScriptAreas && !is3d)
        DrawDebugSquare(p2->x - rx, p2->y - ry, p2->x + rx, p2->y + ry);
}

// 0x48d370
void CRunningScript::LocateObjectCommand(int command) {
    bool is3d = (command == 0x4e6);
    CollectParameters(is3d ? 8 : 6);
    CObject* obj = (CObject*)gObjectPool->GetAtRef(gScriptParams[0].iParam);
    float x = gScriptParams[1].fParam;
    float y = gScriptParams[2].fParam;
    float z = 0.0f, rx, ry, rz = 0.0f, marker;
    if (is3d) {
        z = gScriptParams[3].fParam;
        rx = gScriptParams[4].fParam;
        ry = gScriptParams[5].fParam;
        rz = gScriptParams[6].fParam;
        marker = gScriptParams[7].fParam;
    } else {
        rx = gScriptParams[3].fParam;
        ry = gScriptParams[4].fParam;
        marker = gScriptParams[5].fParam;
    }
    CVector* p = obj->m_matrix ? &obj->m_matrix->pos : (CVector*)&obj->m_placement;
    char result = 0;
    if (p->x >= x - rx && p->x <= x + rx && p->y >= y - ry && p->y <= y + ry &&
        (!is3d || (p->z >= z - rz && p->z <= z + rz))) {
        result = 1;
    }
    UpdateCompareFlag(result);
    if (marker != 0.0f)
        HighlightImportantArea((intptr_t)this + (intptr_t)ip, x - rx, y - ry, x + rx, y + ry, is3d ? z : -100.0f);
    if (gDbgScriptAreas && !is3d)
        DrawDebugSquare(x - rx, y - ry, x + rx, y + ry);
}

// 0x48db10
void CRunningScript::ObjectInAngledAreaCheckCommand(int command) {
    bool is3d;
    if (command != 0x8e4) {
        is3d = false;
        CollectParameters(7);
    } else {
        is3d = true;
        CollectParameters(9);
    }
    CObject* obj = (CObject*)gObjectPool->GetAtRef(gScriptParams[0].iParam);
    float x1 = gScriptParams[1].fParam;
    float y1 = gScriptParams[2].fParam;
    float z1 = 0.0f, x2, y2, z2 = 0.0f, width, marker;
    if (is3d) {
        z1 = gScriptParams[3].fParam;
        x2 = gScriptParams[4].fParam;
        y2 = gScriptParams[5].fParam;
        z2 = gScriptParams[6].fParam;
        width = gScriptParams[7].fParam;
        marker = gScriptParams[8].fParam;
        if (z2 < z1) {
            float t = z1;
            z1 = z2;
            z2 = t;
        }
    } else {
        x2 = gScriptParams[3].fParam;
        y2 = gScriptParams[4].fParam;
        width = gScriptParams[5].fParam;
        marker = gScriptParams[6].fParam;
    }
    float a = (GetRadianAngleBetweenPoints(x1, y1, x2, y2) + HALF_PI);
    while (a < 0.0f)
        a = (a + TWO_PI);
    while (a > TWO_PI)
        a = (a - TWO_PI);
    float sw = sin(a) * width;
    float cw = -cos(a) * width;
    float x3 = x2 + sw, y3 = y2 + cw;
    float x4 = x1 + sw, y4 = y1 + cw;
    CVector2D v1;
    v1.x = x2 - x1;
    v1.y = y2 - y1;
    CVector2D v2;
    v2.x = x4 - x1;
    v2.y = y4 - y1;
    float len1Sq = v1.x * v1.x + v1.y * v1.y;
    float len1 = sqrtf(len1Sq);
    float len2 = sqrtf(v2.x * v2.x + v2.y * v2.y);
    CVector* p = obj->m_matrix ? &obj->m_matrix->pos : (CVector*)&obj->m_placement;
    if (len1Sq > 0.0f) {
        float inv = 1.0f / sqrtf(len1Sq);
        v1.x *= inv;
        v1.y *= inv;
    } else {
        v1.x = 1.0f;
    }
    char result = 0;
    float dx = p->x - x1;
    float dy = p->y - y1;
    float proj1 = dx * v1.x + dy * v1.y;
    if (proj1 >= 0.0f && proj1 <= len1) {
        v2.Normalise();
        float proj2 = dx * v2.x + dy * v2.y;
        if (proj2 >= 0.0f && proj2 <= len2 && (!is3d || (p->z >= z1 && p->z <= z2)))
            result = 1;
    }
    UpdateCompareFlag(result);
    if (marker != 0.0f)
        HighlightImportantAngledArea((intptr_t)this + (intptr_t)ip, x1, y1, x2, y2, x3, y3, x4, y4,
                                          is3d ? (z1 + z2) * 0.5f : -100.0f);
    if (gDbgScriptAreas && !is3d)
        Func_48be80(x1, y1, x2, y2, x3, y3, x4, y4);
}

// 0x48e400
void CRunningScript::CharInAreaCheckCommand(int command) {
    bool stoppedFail = false;
    bool is3d;
    if (command == 0xa4 || (command > 0x1a5 && command < 0x1ab)) {
        is3d = true;
        CollectParameters(8);
    } else {
        is3d = false;
        CollectParameters(6);
    }
    // inline ObjectPool::GetAtRef on gPedPool (objects at +0, flag bytes at +4, stride 0x7c4)
    int handle = gScriptParams[0].iParam;
    ObjectPool<CPed>* pool = gPedPool;
    CPed* ped = pool->GetAtRef(handle);
    bool inCar = (ped->m_nPedFlags & 0x100) != 0;
    CEntity* e = (CEntity*)ped;
    if (inCar && ped->m_pVehicle)
        e = (CEntity*)ped->m_pVehicle;
    CVector* p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;

    switch (command) {
        case 0x1a3:
        case 0x1a4:
        case 0x1a5:
        case 0x1a8:
        case 0x1a9:
        case 0x1aa:
            if (!IsPedStopped(ped))
                stoppedFail = true;
            break;
    }

    float x1 = gScriptParams[1].fParam;
    float y1 = gScriptParams[2].fParam;
    float z1 = 0.0f, x2, y2, z2 = 0.0f, marker;
    if (is3d) {
        z1 = gScriptParams[3].fParam;
        x2 = gScriptParams[4].fParam;
        y2 = gScriptParams[5].fParam;
        z2 = gScriptParams[6].fParam;
        marker = gScriptParams[7].fParam;
        if (z2 < z1) {
            float t = z1;
            z1 = z2;
            z2 = t;
        }
    } else {
        x2 = gScriptParams[3].fParam;
        y2 = gScriptParams[4].fParam;
        marker = gScriptParams[5].fParam;
    }
    if (x2 < x1) {
        float t = x1;
        x1 = x2;
        x2 = t;
    }
    if (y2 < y1) {
        float t = y1;
        y1 = y2;
        y2 = t;
    }

    char result = 0;
    if (!stoppedFail && p->x >= x1 && p->x <= x2 && p->y >= y1 && p->y <= y2 &&
        (!is3d || (p->z >= z1 && p->z <= z2))) {
        switch (command) {
            case 0xa3:
            case 0xa4:
            case 0x1a3:
            case 0x1a8:
                result = 1;
                break;
            case 0x1a1:
            case 0x1a4:
            case 0x1a6:
            case 0x1a9:
                if (!inCar)
                    result = 1;
                break;
            case 0x1a2:
            case 0x1a5:
            case 0x1a7:
            case 0x1aa:
                if (inCar)
                    result = 1;
                break;
        }
    }
    UpdateCompareFlag(result);
    if (marker != 0.0f)
        HighlightImportantArea((intptr_t)this + (intptr_t)ip, x1, y1, x2, y2, is3d ? (z1 + z2) * 0.5f : -100.0f);
    if (gDbgScriptAreas && !is3d)
        DrawDebugSquare(x1, y1, x2, y2);
}

// 0x48e790
void CRunningScript::CarInAreaCheckCommand(int command) {
    bool is3d = (command == 0xb1 || command == 0x1ac);
    CollectParameters(is3d ? 8 : 6);
    CVehicle* veh = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
    bool stoppedFail = (command == 0x1ab || command == 0x1ac) && !IsVehicleStopped(veh);

    float x1 = gScriptParams[1].fParam;
    float y1 = gScriptParams[2].fParam;
    float z1 = 0.0f, x2, y2, z2 = 0.0f, marker;
    if (is3d) {
        z1 = gScriptParams[3].fParam;
        x2 = gScriptParams[4].fParam;
        y2 = gScriptParams[5].fParam;
        z2 = gScriptParams[6].fParam;
        marker = gScriptParams[7].fParam;
        if (z2 < z1) {
            float t = z1;
            z1 = z2;
            z2 = t;
        }
    } else {
        x2 = gScriptParams[3].fParam;
        y2 = gScriptParams[4].fParam;
        marker = gScriptParams[5].fParam;
    }
    if (x2 < x1) {
        float t = x1;
        x1 = x2;
        x2 = t;
    }
    if (y2 < y1) {
        float t = y1;
        y1 = y2;
        y2 = t;
    }

    char result = 0;
    if (!stoppedFail) {
        CVector* p = veh->m_matrix ? &veh->m_matrix->pos : (CVector*)&veh->m_placement;
        if (p->x >= x1 && p->x <= x2 && p->y >= y1 && p->y <= y2 &&
            (!is3d || (p->z >= z1 && p->z <= z2))) {
            result = 1;
        }
    }
    UpdateCompareFlag(result);
    if (marker != 0.0f)
        HighlightImportantArea((intptr_t)this + (intptr_t)ip, x1, y1, x2, y2, is3d ? (z1 + z2) * 0.5f : -100.0f);
    if (gDbgScriptAreas && !is3d)
        DrawDebugSquare(x1, y1, x2, y2);
}

// 0x48ea50
void CRunningScript::ObjectInAreaCheckCommand(int command) {
    bool is3d = (command == 0x4ea);
    CollectParameters(is3d ? 8 : 6);
    CObject* obj = (CObject*)gObjectPool->GetAtRef(gScriptParams[0].iParam);

    float x1 = gScriptParams[1].fParam;
    float y1 = gScriptParams[2].fParam;
    float z1 = 0.0f, x2, y2, z2 = 0.0f, marker;
    if (is3d) {
        z1 = gScriptParams[3].fParam;
        x2 = gScriptParams[4].fParam;
        y2 = gScriptParams[5].fParam;
        z2 = gScriptParams[6].fParam;
        marker = gScriptParams[7].fParam;
        if (z2 < z1) {
            float t = z1;
            z1 = z2;
            z2 = t;
        }
    } else {
        x2 = gScriptParams[3].fParam;
        y2 = gScriptParams[4].fParam;
        marker = gScriptParams[5].fParam;
    }
    if (x2 < x1) {
        float t = x1;
        x1 = x2;
        x2 = t;
    }
    if (y2 < y1) {
        float t = y1;
        y1 = y2;
        y2 = t;
    }

    CVector* p = obj->m_matrix ? &obj->m_matrix->pos : (CVector*)&obj->m_placement;
    char result = 0;
    if (p->x >= x1 && p->x <= x2 && p->y >= y1 && p->y <= y2 &&
        (!is3d || (p->z >= z1 && p->z <= z2))) {
        result = 1;
    }
    UpdateCompareFlag(result);
    if (marker != 0.0f)
        HighlightImportantArea((intptr_t)this + (intptr_t)ip, x1, y1, x2, y2, is3d ? (z1 + z2) * 0.5f : -100.0f);
    if (gDbgScriptAreas && !is3d)
        DrawDebugSquare(x1, y1, x2, y2);
}

// 0x48edb0
bool CRunningScript::Func_48edb0(int type, int a, int b, int c) {
    switch (type) {
        case 4:
        case 5:
            if (a != 0)
                return true;
            break;
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            if (b != 0)
                return true;
            break;
        case 0x14:
        case 0x16:
            if (c != 0)
                return true;
            break;
    }
    return false;
}

// 0x48aed0
float Func_48aed0() { return gTimeStepMin; }

// 0x48ed10
unsigned Func_48ed10() { return 0x10; }

// 0x493650
unsigned Func_493650() { return 0x7fffffff; }

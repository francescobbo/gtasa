#include "Camera.h" // gCamera, 0xbfc448
#include "ScriptParam.h"
#include "Maths.h"
#include "RunningScript.h"
#include "VehicleModelInfo.h"
#include "Pools.h"
#include "PedGroup.h"
#include "Vehicle.h"
#include <string.h>
#include <new>
#include "Ped.h"
#include "PlayerPed.h"
#include "PlayerPedData.h"
#include "Automobile.h"
#include "Task.h"
#include "FireMgr.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexSeekEntity.h"
#include "BaseModelInfo.h"
#include "StuckCarCheck.h"
#include "UpgradeLinks.h"
#include "MissionCleanup.h"
#include "IkMgr.h"
#include "PathFind.h"
#include "Timer.h"
#include "tasks/TaskComplexClasses.h"
#include "DataGlobalsC.h"
#include "FixedPointCoordSet.h"
#include "PlayerInfo.h"
#include "TheScriptsData.h"
#include "World.h"
#include "CarCtrl.h"
#include "CarRoadLinks.h"
#include "Radar.h"
#include "SaveGame.h"
#include "Streaming.h"
#include "TheScripts.h"
#include "Train.h"
#include "WeaponProjectiles.h"
#include "CFx.h"
#include "Cutscene.h"
#include "Decision.h"
#include "GameLogic.h"
#include "PedIntelligenceProcess.h"
#include "Pickups.h"
#include "RunningScriptCommands1400.h"
#include "ScriptSearchLightTests.h"
#include "ScriptSearchLights.h"
#include "ScriptRoute.h"
class CTrain;
// 0x49ccaf-0x49f280: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.

// --- commands 1701-1731, part 1 (task / script-thing commands) ---
char g_9e2365 = 0;                                             // 0x9e2365

static int ScriptModel_lb7(int m) { return m < 0 ? gUsedObjects[-m].nModelIndex : m; }
// --- commands 1700-1799, part 2 ---
static float PF_1700(int i) { return gScriptParams[i].fParam; }
// 0x49ccb0
char CRunningScript::ProcessCommands1700To1799(int command) {
    switch (command) {
        case 0x6a4:
        case 0x6a6:
        case 0x6c6:
        case 0x6cb:
        case 0x6ce:
        case 0x6f4:
        case 0x6f6:
        case 0x6f7:
        case 0x6f9:
        case 0x6fb:
        case 0x6fe:
        case 0x700:
            return 0;
        case 0x6a5: { // task 0x4987d0 (ped, value)
            CollectParameters(2);
            int ped = gScriptParams[0].iParam;
            CTaskComplexDiveFromAttachedEntityAndGetUp* t = new CTaskComplexDiveFromAttachedEntityAndGetUp(gScriptParams[1].iParam);
            GivePedScriptedTask(ped, ((void*)t), command);
            return 0;
        }
        case 0x6a7: { // ped (handle) 0x6042b0 on vehicle (handle): offset (3 floats), heading, 2 angles in degrees, weapon
            CollectParameters(9);
            CVector off = CVector(gScriptParams[2].fParam, gScriptParams[3].fParam, gScriptParams[4].fParam);
            float extra = (float)(gScriptParams[7].fParam * PI / 180.0);
            float angle = (float)(gScriptParams[6].fParam * PI / 180.0);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            ped->AttachPedToBike((CEntity*)gVehiclePool->GetAtRef(gScriptParams[1].iParam), off, (unsigned short)gScriptParams[5].iParam, angle, extra, gScriptParams[8].iParam);
            return 0;
        }
        case 0x6a8: { // task seek entity, radius/angle variant (ped, target ped, time, radius, angle in degrees)
            CollectParameters(5);
            float radius = gScriptParams[3].fParam;
            int ped = gScriptParams[0].iParam;
            int time = gScriptParams[2].iParam;
            float angle = (float)(gScriptParams[4].fParam * PI / 180.0);
            CPed* target = gPedPool->GetAtRef(gScriptParams[1].iParam);
            CTaskComplexSeekEntity<CEntitySeekPosCalculatorRadiusAngleOffset>* t = new CTaskComplexSeekEntity<CEntitySeekPosCalculatorRadiusAngleOffset>((CEntity*)target, time < 0 ? 50000 : time, 1000, 1.0f, 2.0f, 2.0f, true, true);
            // unchecked, as in the original
            t->calc.radius = radius;
            t->calc.angle = angle;
            t->moveState = g_945740;
            g_945740 = 6;
            GivePedScriptedTask(ped, t, command);
            return 0;
        }
        case 0x6a9: { // look at coord (ped or -1: the open sequence; x, y, z, time: -1 = 20000, -2 = 999999)
            CollectParameters(5);
            int ped = gScriptParams[0].iParam;
            float x = gScriptParams[1].fParam, y = gScriptParams[2].fParam, z = gScriptParams[3].fParam;
            int time = gScriptParams[4].iParam;
            if (time == -1)
                time = 20000;
            else if (time == -2)
                time = 999999;
            CVector pos = CVector(x, y, z);
            if (ped != -1) {
                CPed* p = gPedPool->GetAtRef(ped);
                gIkMgr.LookAt("COMMAND_TASK_LOOK_AT_COORD", p, 0, time, -1, &pos, 0, 0.25f, 500, 6, 1);
            } else {
                CTaskSimpleTriggerLookAt* t = new CTaskSimpleTriggerLookAt(0, time, -1, pos, 1, 0.25f, 1000, 3);
                gSequences[gOpenSequence].AddTask(t);
            }
            return 0;
        }
        case 0x6aa: // (param ignored) compare flag false
            CollectParameters(1);
            UpdateCompareFlag(0);
            return 0;
        case 0x6ab: { // ped (handle): param != 0: weapon saved and unarmed; else restored (and in a vehicle: 0x602760(0))
            CollectParameters(2);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam != 0) {
                ped->SaveWeaponAndSelectUnarmed();
                return 0;
            }
            ped->RestoreSavedWeaponSlot();
            if (ped->m_nPedFlags & 0x100)
                ped->RemoveWeaponWhenEnteringVehicle(0);
            return 0;
        }
        case 0x6ac: { // speed of ped (handle), or of its vehicle, times 50 (name from behaviour: 0x408600 is a vector's length)
            CollectParameters(1);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            CPhysical* e = (CPhysical*)ped;
            if ((ped->m_nPedFlags & 0x100) && ped->m_pVehicle)
                e = (CPhysical*)ped->m_pVehicle;
            float m = e->m_vecMoveSpeed.Magnitude();
            gScriptParams[0].fParam = (float)(m * 50.0);
            StoreParameters(1);
            return 0;
        }
        case 0x6ad: { // group (handle) 0x612d90 (ped group (handle) of type 7, or -1)
            CollectParameters(2);
            unsigned i = GetActualScriptThingIndex(gScriptParams[0].iParam, 8);
            if (i <= 7) {
                int h = gScriptParams[1].iParam;
                int r = -1;
                if (h != -1)
                    r = GetActualScriptThingIndex(h, 7);
                gPedGroups[i].intel.Func_612d90(r);
            }
            return 0;
        }
        case 0x6ae: { // script thing (type 7) from a name (param 0 = name index) -> handle, with mission cleanup
            CollectParameters(1);
            char buf[0x1c0];
            Func_61cba0(gScriptParams[0].iParam, buf);
            GetActualScriptThingIndex(PeekIntParam(), 7); // result unused, as in the original
            int i = Func_6243d0(buf, 1, missionCleanup);
            gScriptParams[0].iParam = GetScriptThingHandle_488ad0(i, 7);
            StoreParameters(1);
            if (missionCleanup)
                MissionCleanUp.Add(gScriptParams[0].iParam, 9);
            return 0;
        }
        case 0x6af: // player (index) ped's intelligence (+0x480) byte +0x84 = param 1 != 0
            CollectParameters(2);
            gPlayerInfos[gScriptParams[0].iParam].m_ped->m_playerData->m_bPlayerSprintDisabled = gScriptParams[1].iParam != 0;
            return 0;
        case 0x6b0: { // task 0x653540 (ped, time; -1: 0x8b89c8)
            CollectParameters(2);
            int ped = gScriptParams[0].iParam;
            int time = gScriptParams[1].iParam;
            void* t = new CTaskComplexSitDownThenIdleThenStandUp(time == -1 ? CTaskComplexSitDownThenIdleThenStandUp::ms_iDuration : time, false, false);
            GivePedScriptedTask(ped, t, command);
            return 0;
        }
        case 0x6b1: { // script thing 0x4989b0 at a position (x, y, z, 5 floats) -> handle
            CollectParameters(8);
            GetActualScriptThingIndex(PeekIntParam(), 2); // result unused, as in the original
            CVector pos = CVector(gScriptParams[0].fParam, gScriptParams[1].fParam, gScriptParams[2].fParam);
            gScriptParams[0].iParam = AddScriptSearchLight(pos, 0, gScriptParams[3].fParam, gScriptParams[4].fParam, gScriptParams[5].fParam, gScriptParams[6].fParam, gScriptParams[7].fParam);
            if (missionCleanup)
                MissionCleanUp.Add(gScriptParams[0].iParam, 0xb);
            StoreParameters(1);
            return 0;
        }
        case 0x6b2: // type 2 script thing (handle) reset (0x498b20)
            CollectParameters(1);
            if (GetActualScriptThingIndex(gScriptParams[0].iParam, 2) >= 0) {
                RemoveScriptSearchLight(gScriptParams[0].iParam);
                if (missionCleanup)
                    MissionCleanUp.Remove(gScriptParams[0].iParam, 0xb);
            }
            return 0;
        case 0x6b3: // condition: type 2 script thing (handle) exists
            CollectParameters(1);
            UpdateCompareFlag(GetActualScriptThingIndex(gScriptParams[0].iParam, 2) >= 0);
            return 0;
        case 0x6b4: // type 2 script thing (handle) 0x498d60 (7 floats)
            CollectParameters(8);
            MoveSearchLightBetweenTwoPoints(gScriptParams[0].iParam, gScriptParams[1].fParam, gScriptParams[2].fParam, gScriptParams[3].fParam, gScriptParams[4].fParam, gScriptParams[5].fParam, gScriptParams[6].fParam, gScriptParams[7].fParam);
            return 0;
        case 0x6b5: // type 2 script thing (handle) 0x498ea0 (4 floats)
            CollectParameters(5);
            MoveSearchLightToPointAndStop(gScriptParams[0].iParam, gScriptParams[1].fParam, gScriptParams[2].fParam, gScriptParams[3].fParam, gScriptParams[4].fParam);
            return 0;
        case 0x6b6: // type 2 script thing (handle) 0x498e40 (ped (handle), float)
            CollectParameters(3);
            MoveSearchLightToEntity(gScriptParams[0].iParam, gPedPool->GetAtRef(gScriptParams[1].iParam), gScriptParams[2].fParam);
            return 0;
        case 0x6b7: { // condition: 0x4993c0 (script thing (handle), ped (handle))
            CollectParameters(2);
            char r = 0;
            if (IsPedWithinSearchLight(gScriptParams[0].iParam, gPedPool->GetAtRef(gScriptParams[1].iParam)))
                r = 1;
            UpdateCompareFlag(r);
            return 0;
        }
        case 0x6b9: // has cutscene finished... (cutscene state 0xbd6f38 == 2)
            UpdateCompareFlag(gCutsceneState == 2);
            return 0;
        case 0x6ba: { // task turn to face coord (ped, x, y, z)
            CollectParameters(4);
            CVector v = CVector(gScriptParams[1].fParam, gScriptParams[2].fParam, gScriptParams[3].fParam);
            CTaskComplexTurnToFaceEntityOrCoord* t = new CTaskComplexTurnToFaceEntityOrCoord(&v, 0.5f, 0.2f);
            GivePedScriptedTask(gScriptParams[0].iParam, t, command);
            return 0;
        }
        case 0x6bb: { // task drive along the point route 0xca64a0 (ped, vehicle or -1, speed)
            CollectParameters(3);
            int ped = gScriptParams[0].iParam;
            CVehicle* veh = 0;
            if (gScriptParams[1].iParam >= 0)
                veh = gVehiclePool->GetAtRef(gScriptParams[1].iParam);
            float speed = gScriptParams[2].fParam;
            CTaskComplexDrivePointRoute* t = new CTaskComplexDrivePointRoute(veh, reinterpret_cast<CPointRoute*>(&gRoute_ca64a0_s0), speed, 2, -1, -1.0f, 0);
            GivePedScriptedTask(ped, t, command);
            return 0;
        }
        case 0x6bc: { // 0x770fe0 (point 1 (3 floats), point 2 (3 floats), value)
            CollectParameters(7);
            CVector a = CVector(gScriptParams[0].fParam, gScriptParams[1].fParam, gScriptParams[2].fParam);
            CVector b = CVector(gScriptParams[3].fParam, gScriptParams[4].fParam, gScriptParams[5].fParam);
            FireOneInstantHitRound(&a, &b, gScriptParams[6].iParam);
            return 0;
        }
        case 0x6bd: { // condition: line of sight clear (point 1, point 2, 5 flags)
            CollectParameters(11);
            CVector a = CVector(gScriptParams[0].fParam, gScriptParams[1].fParam, gScriptParams[2].fParam);
            CVector b = CVector(gScriptParams[3].fParam, gScriptParams[4].fParam, gScriptParams[5].fParam);
            char r = IsLineOfSightClear(&a, &b, gScriptParams[6].iParam != 0, gScriptParams[7].iParam != 0, gScriptParams[8].iParam != 0, gScriptParams[9].iParam != 0, gScriptParams[10].iParam != 0, false, false);
            UpdateCompareFlag(r);
            return 0;
        }
        case 0x6be: // vehicle (handle) 0x6d3e80 -> value
            CollectParameters(1);
            gScriptParams[0].fParam = ((CAutomobile*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->GetCarRoll();
            StoreParameters(1);
            return 0;
        case 0x6bf: // type 2 script thing (handle) 0x498e40 at a vehicle (handle) (float)
            CollectParameters(3);
            MoveSearchLightToEntity(gScriptParams[0].iParam, (CPed*)gVehiclePool->GetAtRef(gScriptParams[1].iParam), gScriptParams[2].fParam);
            return 0;
        case 0x6c0: { // condition: 0x4993c0 (script thing (handle), vehicle (handle), passed as an entity)
            CollectParameters(2);
            char r = 0;
            if (IsPedWithinSearchLight(gScriptParams[0].iParam, (CPed*)gVehiclePool->GetAtRef(gScriptParams[1].iParam)))
                r = 1;
            UpdateCompareFlag(r);
            return 0;
        }
        case 0x6c1: { // script thing 0x4989b0 at a position on a vehicle (handle) (x, y, z, 5 floats) -> handle
            CollectParameters(9);
            GetActualScriptThingIndex(PeekIntParam(), 2); // result unused, as in the original
            CVehicle* veh = gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            CVector pos = CVector(gScriptParams[1].fParam, gScriptParams[2].fParam, gScriptParams[3].fParam);
            gScriptParams[0].iParam = AddScriptSearchLight(pos, veh, gScriptParams[4].fParam, gScriptParams[5].fParam, gScriptParams[6].fParam, gScriptParams[7].fParam, gScriptParams[8].fParam);
            if (missionCleanup)
                MissionCleanUp.Add(gScriptParams[0].iParam, 0xb);
            StoreParameters(1);
            return 0;
        }
        case 0x6c2: { // task go to point aiming (ped, x, y, z, move state, radius, radius2, target ped or < 0, aim x, y, z)
            CollectParameters(11);
            int ped = gScriptParams[0].iParam;
            CPed* target = 0;
            if (gScriptParams[7].iParam >= 0)
                target = gPedPool->GetAtRef(gScriptParams[7].iParam);
            CVector p = CVector(gScriptParams[1].fParam, gScriptParams[2].fParam, gScriptParams[3].fParam);
            CVector aim = CVector(gScriptParams[8].fParam, gScriptParams[9].fParam, gScriptParams[10].fParam);
            CTaskComplexGoToPointAiming* t = new CTaskComplexGoToPointAiming(gScriptParams[4].iParam, &p, (CEntity*)target, aim, gScriptParams[5].fParam, gScriptParams[6].fParam);
            GivePedScriptedTask(ped, t, command);
            return 0;
        }
        case 0x6c3: { // fire near a position (x, y, z, radius) -> fire
            CollectParameters(4);
            CVector pos = CVector(gScriptParams[0].fParam, gScriptParams[1].fParam, gScriptParams[2].fParam);
            gScriptParams[0].iParam = (intptr_t)gFireManager.GetNumFiresInRange(&pos, gScriptParams[3].fParam);
            StoreParameters(1);
            return 0;
        }
        case 0x6c4: { // blip for a type 2 script thing (handle) (colour 6, display 3, this script's name) -> blip
            CollectParameters(1);
            GetActualScriptThingIndex(gScriptParams[0].iParam, 2); // result unused, as in the original
            GetActualBlipArrayIndex(PeekIntParam());              // result unused, as in the original
            int blip = SetEntityBlip(6, gScriptParams[0].iParam, 0, 3, name);
            ChangeBlipScale(blip, 3);
            gScriptParams[0].iParam = blip;
            StoreParameters(1);
            return 0;
        }
        case 0x6c5: // vehicle (handle) 0x45eb10
            CollectParameters(1);
            Func_45eb10(gVehiclePool->GetAtRef(gScriptParams[0].iParam));
            return 0;
        case 0x6c7: { // task car set temp action (ped, vehicle or -1, action, time)
            CollectParameters(4);
            int ped = gScriptParams[0].iParam;
            CVehicle* veh = 0;
            if (gScriptParams[1].iParam != -1)
                veh = gVehiclePool->GetAtRef(gScriptParams[1].iParam);
            int action = gScriptParams[2].iParam;
            int time = gScriptParams[3].iParam;
            CTaskSimpleCarSetTempAction* t = new CTaskSimpleCarSetTempAction(veh, action, time);
            GivePedScriptedTask(ped, t, command);
            return 0;
        }
        case 0x6c8: // flag 0xbffc14 = parameter != 0
            CollectParameters(1);
            gbLARiots = gScriptParams[0].iParam != 0;
            return 0;
        case 0x6c9: { // ped (handle) out of its group unless it leads it, the group processed
            CollectParameters(1);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            CPedGroup* g = FindPedGroupOf(ped);
            if (g && !g->membership.IsLeader(ped)) {
                g->membership.RemoveMemberPed(ped);
                g->Process();
            }
            return 0;
        }
        case 0x6ca: { // 0x498f00 (type 2 script thing (handle), object, object, object (handles), x, y, z)
            CollectParameters(7);
            CVector pos = CVector(PF_1700(4), PF_1700(5), PF_1700(6));
            CCutsceneObject* o3 = gObjectPool->GetAtRef(gScriptParams[3].iParam);
            CCutsceneObject* o2 = gObjectPool->GetAtRef(gScriptParams[2].iParam);
            CCutsceneObject* o1 = gObjectPool->GetAtRef(gScriptParams[1].iParam);
            AttachSearchlightToSearchlightObject(gScriptParams[0].iParam, (CCutsceneObject*)((intptr_t)o1), (CCutsceneObject*)((intptr_t)o2), (CCutsceneObject*)((intptr_t)o3), pos.x, pos.y, pos.z);
            return 0;
        }
        case 0x6cf: // (one parameter, no effect on PC)
            CollectParameters(1);
            return 0;
        case 0x6d0: // flag 0x9141ac = param != 0
            CollectParameters(1);
            gAllowEmergencyServicesToBeCreated = gScriptParams[0].iParam != 0;
            return 0;
        case 0x6d1: { // V (16-byte string) = text label
            char* v = (char*)GetPointerToScriptVariable(2);
            char buf[16];
            ReadTextLabel(buf, 0x10);
            strncpy(v, buf, 16);
            return 0;
        }
        case 0x6d2: { // long string var = label (16 chars)
            int* v = GetPointerToScriptVariable(1);
            char s[0x10];
            ReadTextLabel(s, 0x10);
            strncpy((char*)v, s, 0x10);
            return 0;
        }
        case 0x6d5: { // type 3 script thing 0x498fb0 (7 floats, 8 arguments with the first parameter last) -> handle
            CollectParameters(8);
            GetActualScriptThingIndex(PeekIntParam(), 3); // result unused, as in the original
            gScriptParams[0].iParam = Func_498fb0(gScriptParams[1].fParam, gScriptParams[2].fParam, gScriptParams[3].fParam, gScriptParams[4].fParam, gScriptParams[5].fParam, gScriptParams[6].fParam, gScriptParams[7].fParam, gScriptParams[0].iParam);
            if (missionCleanup)
                MissionCleanUp.Add(gScriptParams[0].iParam, 0xc);
            StoreParameters(1);
            return 0;
        }
        case 0x6d6: // type 3 script thing (handle) freed
            CollectParameters(1);
            if (GetActualScriptThingIndex(gScriptParams[0].iParam, 3) >= 0) {
                RemoveScriptCheckpoint(gScriptParams[0].iParam);
                if (missionCleanup)
                    MissionCleanUp.Remove(gScriptParams[0].iParam, 0xc);
            }
            return 0;
        case 0x6d7: // (0x706060 with !param)
            CollectParameters(1);
            // two call sites in the original (one per branch, shared tail)
            if (gScriptParams[0].iParam)
                DisableRandomTrains(0);
            else
                DisableRandomTrains(1);
            return 0;
        case 0x6d8: { // create mission train (config, x, y, z, direction) -> vehicle handle
            CollectParameters(5);
            CVector p = CVector(gScriptParams[1].fParam, gScriptParams[2].fParam, gScriptParams[3].fParam);
            CVehiclePoolSlot* train;
            CreateMissionTrain(p, gScriptParams[4].iParam != 0, gScriptParams[0].iParam, (CTrain**)&train, 0, -1, -1, true);
            int i = train - gVehiclePool->objects;
            gScriptParams[0].iParam = (i << 8) + gVehiclePool->GetFlagsByte(i);
            StoreParameters(1);
            return 0;
        }
        case 0x6d9: // (0x706ce0)
            RemoveMissionTrains();
            return 0;
        case 0x6da:
            ReleaseMissionTrains();
            return 0;
        case 0x6db:
            RemoveAllTrains();
            return 0;
        case 0x6dc: // set train speed (vehicle, speed)
            CollectParameters(2);
            SetTrainSpeed((CTrain*)gVehiclePool->GetAtRef(gScriptParams[0].iParam), gScriptParams[1].fParam);
            return 0;
        case 0x6dd: // (train byte +0x3d0 from a float) (vehicle, value)
            CollectParameters(2);
            SetTrainCruiseSpeed(gVehiclePool->GetAtRef(gScriptParams[0].iParam), gScriptParams[1].fParam);
            return 0;
        case 0x6de: { // vehicle (handle) -> handle of the last carriage of its +0x5d4 chain
            CollectParameters(1);
            CVehiclePoolSlot* veh = gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            CTrain* last = FindCaboose((CTrain*)veh);
            int i = (CVehiclePoolSlot*)last - gVehiclePool->objects;
            gScriptParams[0].iParam = (i << 8) + gVehiclePool->GetFlagsByte(i);
            StoreParameters(1);
            return 0;
        }
        case 0x6df: // 0x626020 (handle)
            CollectParameters(1);
            Func_626020(gScriptParams[0].iParam);
            return 0;
        case 0x6e0: // camera: start cooperative cam mode (0x518a10)
            CollectParameters(1);
            gCamera.StartCooperativeCamMode();
            return 0;
        case 0x6e1: { // task car drive mission (ped, vehicle or < 0, target vehicle or < 0, mission, speed, style)
            CollectParameters(6);
            int ped = gScriptParams[0].iParam;
            CVehicle* veh = 0;
            if (gScriptParams[1].iParam >= 0)
                veh = gVehiclePool->GetAtRef(gScriptParams[1].iParam);
            CVehicle* target = 0;
            if (gScriptParams[2].iParam >= 0)
                target = gVehiclePool->GetAtRef(gScriptParams[2].iParam);
            float speed = PF_1700(4);
            int mission = gScriptParams[3].iParam;
            int style = gScriptParams[5].iParam;
            CTaskComplexCarDriveMission* t = new CTaskComplexCarDriveMission(veh, target, mission, style, speed);
            GivePedScriptedTask(ped, t, command);
            return 0;
        }
        case 0x6e2: { // task 0x46fc70 (ped, target (object pool handle), time, radius)
            CollectParameters(4);
            int ped = gScriptParams[0].iParam;
            CCutsceneObject* other = gObjectPool->GetAtRef(gScriptParams[1].iParam);
            int time = gScriptParams[2].iParam;
            float r = PF_1700(3);
            void* t = new CTaskComplexSeekEntity<CEntitySeekPosCalculatorStandard>((CEntity*)other, time, 1000, r, 2.0f, 2.0f, true, true);
            GivePedScriptedTask(ped, t, command);
            return 0;
        }
        case 0x6e3: { // task run anim (ped, flag): flag set 0x3b else 0x39 (group 0)
            CollectParameters(2);
            int ped = gScriptParams[0].iParam;
            CTaskSimpleRunAnim* t;
            if (gScriptParams[1].iParam != 0)
                t = new CTaskSimpleRunAnim(0, 0x3b, 4.0f, 0);
            else
                t = new CTaskSimpleRunAnim(0, 0x39, 4.0f, 0);
            GivePedScriptedTask(ped, t, command);
            return 0;
        }
        case 0x6e4: { // task arrest ped (ped, target ped)
            CollectParameters(2);
            CPed* target = gPedPool->GetAtRef(gScriptParams[1].iParam);
            int ped = gScriptParams[0].iParam;
            CTaskComplexArrestPed* t = new CTaskComplexArrestPed(target);
            GivePedScriptedTask(ped, t, command);
            return 0;
        }
        case 0x6e5: // vehicle (handle) model upgrade slot (param 1) -> model
            CollectParameters(2);
            gScriptParams[0].iParam = ((CVehicleModelInfo*)gModelInfos[gVehiclePool->GetAtRef(gScriptParams[0].iParam)->m_modelIndex])->m_anUpgrades[gScriptParams[1].iParam];
            StoreParameters(1);
            return 0;
        case 0x6e6: { // vehicle model -> index of its class (from the model info's type bits +0x12), unchanged when none
            CollectParameters(1);
            int m = ScriptModel_lb7(gScriptParams[0].iParam);
            unsigned short f = gModelInfos[m]->m_nFlags;
            int t = (f >> 10) & 0x1f;
            int r = -1;
            if (f & 0x100) {
                switch (t - 1) {
                    case 0: r = 0xb; break;
                    case 1: r = 0xc; break;
                    case 11: r = 0xe; break;
                    case 12: r = 0xf; break;
                    case 18: r = 0xd; break;
                    case 19:
                    case 20:
                    case 21: r = 0x10; break;
                }
            } else {
                switch (t) {
                    case 0: r = 0; break;
                    case 1:
                    case 2: r = 1; break;
                    case 6: r = 2; break;
                    case 8:
                    case 9: r = 3; break;
                    case 10: r = 4; break;
                    case 11: r = 5; break;
                    case 12: r = 6; break;
                    case 14: r = 7; break;
                    case 15: r = 8; break;
                    case 16: r = 9; break;
                    case 17: r = 0xa; break;
                }
            }
            if (r >= 0)
                gScriptParams[0].iParam = r;
            StoreParameters(1);
            return 0;
        }
        case 0x6e7: { // vehicle (handle) 0x71d740 (model; < 0: script model), its eax result stored
            CollectParameters(2);
            CVehiclePoolSlot* veh = gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            gScriptParams[0].iParam = ((CVehicle*)veh)->AddVehicleUpgrade(ScriptModel_lb7(gScriptParams[1].iParam));
            StoreParameters(1);
            return 0;
        }
        case 0x6e8: // vehicle (handle) 0x719ba0 (model; < 0: script model)
            CollectParameters(2);
            ((CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->RemoveVehicleUpgrade(ScriptModel_lb7(gScriptParams[1].iParam));
            return 0;
        case 0x6e9: // request vehicle mod (model)
            CollectParameters(1);
            RequestVehicleUpgrade(ScriptModel_lb7(gScriptParams[0].iParam), 0xc);
            return 0;
        case 0x6ea: // condition: vehicle mod loaded (model)
            CollectParameters(1);
            UpdateCompareFlag(HasVehicleUpgradeLoaded(ScriptModel_lb7(gScriptParams[0].iParam)));
            return 0;
        case 0x6eb: { // mark vehicle mod as no longer needed (model and its linked one)
            CollectParameters(1);
            int m = ScriptModel_lb7(gScriptParams[0].iParam);
            ClearModelFlag4(m);
            int l = gUpgradeLinks.FindOtherUpgrade(m);
            if (l != -1)
                ClearModelFlag4(l);
            return 0;
        }
        case 0x6ec: // vehicle (handle) model info 0x4d2990 -> value
            CollectParameters(1);
            gScriptParams[0].iParam = ((CVehicleModelInfo*)gModelInfos[gVehiclePool->GetAtRef(gScriptParams[0].iParam)->m_modelIndex])->GetNumRemaps();
            StoreParameters(1);
            return 0;
        case 0x6ed: // vehicle (handle) 0x70aa60 (param 1)
            CollectParameters(2);
            ((CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->SetRemap(gScriptParams[1].iParam);
            return 0;
        case 0x6ee:
        case 0x6ef: { // condition: ped (handle) member / leader of group (handle)
            CollectParameters(2);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            unsigned i = GetActualScriptThingIndex(gScriptParams[1].iParam, 8);
            char r = 0;
            if (i <= 7) {
                CPedGroup* g = &gPedGroups[i];
                if (command == 0x6ee)
                    r = gPedGroupActive[i] && g->membership.IsMember(ped);
                else
                    r = g->membership.IsLeader(ped) != 0;
            }
            UpdateCompareFlag(r);
            return 0;
        }
        case 0x6f0: { // ped group (handle): float at +0x24 (0xc967ac) = param 1
            CollectParameters(2);
            unsigned i = GetActualScriptThingIndex(gScriptParams[0].iParam, 8);
            if (i <= 7)
                gPedGroups[i].membership.m_separationRange = PF_1700(1);
            return 0;
        }
        case 0x6f1: // float gTwoPlayerMaxDistance = param 0, flag gLimitPlayerDistance = 1
            CollectParameters(1);
            gTwoPlayerMaxDistance = gScriptParams[0].fParam;
            gLimitPlayerDistance = 1;
            return 0;
        case 0x6f2: // flag gLimitPlayerDistance = 0
            gLimitPlayerDistance = 0;
            return 0;
        case 0x6f3: // flag g_9e2365 = param == 0
            CollectParameters(1);
            g_9e2365 = gScriptParams[0].iParam == 0;
            return 0;
        case 0x6f5: { // fire (handle) position (x, y, z; zeros when the index is out of range)
            CollectParameters(1);
            unsigned i = GetActualScriptThingIndex(gScriptParams[0].iParam, 5);
            if (i <= 0x3b) {
                CVector* v = gFireManager.GetFirePosition((short)i);
                CVector p = *v;
                gScriptParams[0].fParam = p.x;
                gScriptParams[1].fParam = p.y;
                gScriptParams[2].fParam = p.z;
            } else {
                gScriptParams[0].iParam = 0;
                gScriptParams[1].iParam = 0;
                gScriptParams[2].iParam = 0;
            }
            StoreParameters(3);
            return 0;
        }
        case 0x6f8: { // closest path node to (x, y, z; z <= -100: the ground there), nth = param 3 - 1 -> position, heading; condition: found
            CollectParameters(4);
            float x = PF_1700(0), y = PF_1700(1), z = PF_1700(2);
            if (z <= -100.0)
                z = FindGroundZFor2DCoord(x, y);
            CVector pos = CVector(x, y, z);
            unsigned nodeBuf;
            int node = *gPaths.Func_4533f0(&nodeBuf, pos, 0, 999999.875f, 0, 1, gScriptParams[3].iParam - 1, 0, 0, 0);
            CVector c;
            bool ok;
            gPaths.NodeCoors_454110(&c, node, &ok);
            char found;
            if (ok) {
                gScriptParams[0].fParam = c.x;
                gScriptParams[1].fParam = c.y;
                gScriptParams[2].fParam = c.z;
                gScriptParams[3].fParam = gPaths.NodeHeading(node);
                found = 1;
            } else {
                gScriptParams[0].iParam = 0;
                gScriptParams[1].iParam = 0;
                gScriptParams[2].iParam = 0;
                gScriptParams[3].iParam = 0;
                found = 0;
            }
            StoreParameters(4);
            UpdateCompareFlag(found);
            return 0;
        }
        case 0x6fa: // flag g_9e2366 = param != 0
            CollectParameters(1);
            g_9e2366_562 = gScriptParams[0].iParam != 0;
            return 0;
        case 0x6fc: // condition: 0xb08408 0x468b60 (param)
            CollectParameters(1);
            UpdateCompareFlag(gStuckCars.IsCarInStuckCarArray(gScriptParams[0].iParam));
            return 0;
        case 0x6fd: { // 0x45de70 (vehicle (handle), float)
            CollectParameters(2);
            float v = PF_1700(1);
            Func_45de70(gVehiclePool->GetAtRef(gScriptParams[0].iParam), v);
            return 0;
        }
        case 0x6ff: { // condition: another ped within a radius of ped (handle) (param 1)
            CollectParameters(2);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            const CVector* pp = ped->m_matrix ? &ped->m_matrix->pos : ped->m_placement.GetPos();
            float r = PF_1700(1);
            float r2 = r * r;
            CVector p = CVector(pp->x, pp->y, pp->z);
            char found = 0;
            int n = gPedPool->size;
            if (n != 0) {
                do {
                    n--;
                    if (found)
                        break;
                    CPed* o = gPedPool->GetAt(n);
                    if (o && o != ped) {
                        CMatrixLink* om = o->m_matrix;
                        const float* op = om ? &om->pos.x : &o->m_placement.x;
                        CVector d = CVector(op[0] - p.x, op[1] - p.y, op[2] - p.z);
                        if (r2 > d.MagnitudeSqr())
                            found = 1;
                    }
                } while (n != 0);
            }
            UpdateCompareFlag(found);
            return 0;
        }
        case 0x701: // skip cutscene end
            skipTarget = 0;
            return 0;
        case 0x702: { // 0x4a3530 over a rect (x1, y1, x2, y2: ordered) -> value
            CollectParameters(4);
            float a = PF_1700(0), b = PF_1700(1), c = PF_1700(2), d = PF_1700(3);
            if (c < a) {
                float t = a;
                a = c;
                c = t;
            }
            if (d < b) {
                float t = b;
                b = d;
                d = t;
            }
            float rect[4] = {a, d, c, b};
            gScriptParams[0].iParam = GetPercentageTaggedInArea(rect);
            StoreParameters(1);
            return 0;
        }
        case 0x703: { // 0x4a3460 over a rect (x1, y1, x2, y2: ordered), flag: 0xff else 0
            CollectParameters(5);
            float a = PF_1700(0), b = PF_1700(1), c = PF_1700(2), d = PF_1700(3);
            if (c < a) {
                float t = a;
                a = c;
                c = t;
            }
            if (d < b) {
                float t = b;
                b = d;
                d = t;
            }
            float rect[4] = {a, d, c, b};
            if (gScriptParams[4].iParam != 0)
                SetTagAlphaInArea(rect, 0xff);
            else
                SetTagAlphaInArea(rect, 0);
            return 0;
        }
        case 0x704: { // vehicle (handle) placed at (x, y, z; z <= -100: the ground there) + its height above the road
            CollectParameters(4);
            CVehicle* veh = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            float x = PF_1700(1), y = PF_1700(2), z = PF_1700(3);
            if (z <= -100.0)
                z = FindGroundZFor2DCoord(x, y);
            z = veh->GetDistanceFromCentreOfMassToBase() + z;
            CVector pos = CVector(x, y, z);
            char ok = JoinCarWithRoadSystemGotoCoors((CEntity*)veh, &pos, 0, 0);
            unsigned char s = (char)veh->m_autoPilot.m_nCarMission;
            if (ok) {
                if (s != 0x39 && s != 0x3a)
                    veh->m_autoPilot.m_nCarMission = 9;
            } else {
                if (s != 0x39 && s != 0x3a)
                    veh->m_autoPilot.m_nCarMission = 0x21;
            }
            veh->m_typeStatus = ((char)veh->m_typeStatus & 7) | 0x18;
            veh->SetEngineOn(1);
            unsigned char c = (char)veh->m_autoPilot.m_nCruiseSpeed;
            if (c <= 1)
                c = 1;
            veh->m_autoPilot.m_nCruiseSpeed = c;
            veh->m_autoPilot.m_nTimeToStartMission = gTimeMs;
            return 0;
        }
        case 0x705: // start the recorded path param 1 on vehicle (handle) (0x45ef80)
            CollectParameters(2);
            StartPlaybackRecordedCar(gVehiclePool->GetAtRef(gScriptParams[0].iParam), gScriptParams[1].iParam, 1, 0);
            return 0;
        case 0x706: // vehicle (handle) 0x45e380 (float)
            CollectParameters(2);
            Func_45e380(gVehiclePool->GetAtRef(gScriptParams[0].iParam), gScriptParams[1].fParam);
            return 0;
        case 0x707: // skip cutscene start: skip target (label)
            CollectParameters(1);
            skipTarget = gScriptParams[0].iParam;
            return 0;
    }
    return -1;
}

// 0x49efd0
void CFixedPointCoordSet::Func_49efd0(float a0, float a1) {
    field_4 = (int)(a0 * 4.0);
    field_6 = (int)(4.0 * a1);
}

// 0x49f000
void CFixedPointCoordSet::Func_49f000(float a0, float a1) {
    field_8 = (int)(a0 * 4.0);
    field_a = (int)(4.0 * a1);
}

// 0x49f030
void CFixedPointCoordSet::Func_49f030(float a0, float a1) {
    field_c = (int)(a0 * 4.0);
    field_e = (int)(4.0 * a1);
}

// 0x49f060
void CFixedPointCoordSet::Func_49f060(float a0, float a1) {
    field_10 = (int)(a0 * 4.0);
    field_12 = (int)(4.0 * a1);
}

// 0x49f090
void CFixedPointCoordSet::Func_49f090(float a0, float a1) {
    field_14 = (int)(a0 * 4.0);
    field_16 = (int)(4.0 * a1);
}

// 0x49f0c0
void CFixedPointCoordSet::Func_49f0c0(float a0, float a1) {
    field_18 = (int)(a0 * 4.0);
    field_1a = (int)(4.0 * a1);
}

// 0x49f0f0
float CFixedPointCoordSet::Func_49f0f0() { return field_4 * 0.25; }

// 0x49f110
float CFixedPointCoordSet::Func_49f110() { return field_6 * 0.25; }

// 0x49f130
float CFixedPointCoordSet::Func_49f130() { return field_8 * 0.25; }

// 0x49f150
float CFixedPointCoordSet::Func_49f150() { return field_a * 0.25; }

// 0x49f170
float CFixedPointCoordSet::Func_49f170() { return field_c * 0.25; }

// 0x49f190
float CFixedPointCoordSet::Func_49f190() { return field_e * 0.25; }

// 0x49f1b0
float CFixedPointCoordSet::Func_49f1b0() { return field_10 * 0.25; }

// 0x49f1d0
float CFixedPointCoordSet::Func_49f1d0() { return field_12 * 0.25; }

// 0x49f1f0
float CFixedPointCoordSet::Func_49f1f0() { return field_14 * 0.25; }

// 0x49f210
float CFixedPointCoordSet::Func_49f210() { return field_16 * 0.25; }

// 0x49f230
float CFixedPointCoordSet::Func_49f230() { return field_18 * 0.25; }

// 0x49f250
float CFixedPointCoordSet::Func_49f250() { return field_1a * 0.25; }

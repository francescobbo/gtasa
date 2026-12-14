#include <intrin.h>
#include "ScriptParam.h"
#include "Maths.h"
#include "Object.h"
#include "RdataConsts.h"
#include "tasks/TaskSimpleClasses.h"
#include <new>
#include "Matrix.h"
#include "PlayerInfo.h"
#include "RunningScript.h"
#include "PedGroup.h"
#include "Pools.h"
#include "MissionCleanup.h"
#include "AnimAssoc.h"
#include "PedIntelligence.h"
#include "Ped.h"
#include "Vehicle.h"
#include "Task.h"
#include "tasks/TaskComplexClasses.h"
#include "IkMgr.h"
#include "events/EventClasses.h"
#include "EventGroup.h"
#include "tasks/TaskComplexSeekEntity.h"
#include "PointRoute.h"
#include "PathFind.h"
#include "CivilianPed.h"
#include "EmergencyPed.h"
#include "CopPed.h"
#include "TaskManager.h"
#include "FxManager.h"
#include <string.h>
#include <math.h>
#include "Vector.h"
#include "Timer.h"
#include "PopulationCounts.h"
#include "tasks/TaskComplexClasses.h"
#include "DataGlobalsC.h"
#include "AEAudioGameState.h"
#include "PtrListDouble.h"
#include "EventEditableResponse.h"
#include "PedScriptedTaskRecord.h"
#include "ShadowLights.h"
#include "Stats.h"
#include <stdlib.h>
#include "OnscreenTimer.h"
#include "TheScriptsData.h"
#include "Scripted2dEffects.h"
#include "UnidentifiedObjects.h"
#include "PedAttractorManager.h"
extern char gHideAllFrontEndMapBlips; // 0xabbe21
extern char gRadarShowBlipOnAllLevels; // 0xabbe22
extern char gRadarZoomValue; // 0xabbe23
extern char gPlayerIsOffTheMap; // 0xabbe24
extern char gRiotIntensity; // 0xabbe25
extern char gPlayerHasMetDebbieHarry; // 0xabbe26
extern int gPedTypeCounts[21]; // 0xc9bf78
// Boundary: one dispatcher function per file (the object boundary is unproven; the head globals are shared by the extern lines).
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.


float FindGroundZFor2DCoord(float x, float y);              // 0x5829f0
float Func_56f8c0();                                        // 0x56f8c0
extern const int gStandStillTime;                    // 0x8b89c4
void WorldRemove(class CEntity* e);                                  // 0x57c480
void WorldAdd(class CEntity* e);                                     // 0x57c410
void IncrementStat_572cd0(unsigned short stat, float v);    // 0x572cd0
float Func_56f540(unsigned short a0);                       // 0x56f540
void SetStatValue(unsigned short stat, float v);            // 0x570900
// the original calls CTaskComplexGoToPointAndStandStillTimed's inline ctor out of line here (0x691db0):
// no inlining in this dispatcher keeps that copy emitted
#pragma inline_depth(1)
// commands 1400-1499; written lazily: a command not written yet stops at its original case label
void Func_570a10(unsigned short a, int b);                        // 0x570a10
bool Func_586790(CVector* pos, CZoneName name, int type); // 0x586790
void SetClumpPluginInt(void* obj, int v);                         // 0x767200
extern float gTimeStep;                                                                                              // 0xc0fd50
CVector* Multiply3x3_MV(CVector* out, CMatrix* m, CVector* v); // 0x5b3260 rotation only
extern const int g_8ba794;                   // 0x8ba794
int ComputeTargetDoorToEnterAsPassenger(CVehicle* veh, int i); // 0x6758b0 the door of passenger i
CPointRoute gRoute_ca64a0_s0; // 0xca64a0

extern const int gGoToTime_8bae04 = 20000;                  // 0x8bae04
short gShuffle_abbba0_lb[0x138]; // 0xabbba0
short gShuffleNext_abb9fc_lb; // 0xabb9fc
extern const int gTime_8b9664_lb = 20000; // 0x8b9664
int g_945740 = 6; // 0x945740
int gOpenSequence = -1; // 0x946bb8
extern const int g_8b9668 = 10000;    // 0x8b9668
extern const unsigned short g_8bbd8c = 20000; // 0x8bbd8c
// 0x4943c0
char CRunningScript::ProcessCommands1400To1499(int command) {
    static const unsigned kCases_4943c0[100] = {
        // original case label of commands 1400.. (default 0x496570)
        0x496570,
        0x496570,
        0x496570,
        0x4943fc,
        0x496570,
        0x4943fc,
        0x494411,
        0x4943fc,
        0x496570,
        0x49443c,
        0x494468,
        0x494499,
        0x496570,
        0x4943fc,
        0x496570,
        0x49453d,
        0x4945db,
        0x496570,
        0x4945f9,
        0x496570,
        0x4946e9,
        0x4943fc,
        0x4943fc,
        0x496570,
        0x496570,
        0x4943fc,
        0x4943fc,
        0x496570,
        0x494712,
        0x494753,
        0x4947b4,
        0x4947d9,
        0x496570,
        0x496570,
        0x494820,
        0x4943fc,
        0x49483c,
        0x494897,
        0x4949a2,
        0x494a01,
        0x494a62,
        0x494a91,
        0x494b8d,
        0x494c85,
        0x494cd1,
        0x494d84,
        0x494e94,
        0x494f15,
        0x495183,
        0x4951af,
        0x4951df,
        0x496570,
        0x496570,
        0x49520f,
        0x495256,
        0x496570,
        0x49529d,
        0x4943fc,
        0x4943fc,
        0x4943fc,
        0x496570,
        0x4943fc,
        0x4955a6,
        0x4943fc,
        0x4943fc,
        0x4955c1,
        0x495611,
        0x4956b8,
        0x495715,
        0x49576e,
        0x4957aa,
        0x495810,
        0x495907,
        0x4959e5,
        0x495a81,
        0x495af0,
        0x495b5e,
        0x495bb0,
        0x4943fc,
        0x495c67,
        0x495cd5,
        0x495d2f,
        0x495d81,
        0x495e7f,
        0x4943fc,
        0x495f29,
        0x4943fc,
        0x495fa6,
        0x4943fc,
        0x49602e,
        0x496143,
        0x4961c2,
        0x4962d7,
        0x4943fc,
        0x49633e,
        0x49634d,
        0x496382,
        0x4963f0,
        0x496481,
        0x4964fa,
    };
    switch (command) {
        case 0x5bb: { // task 0x6a3e40 (ped, a, b)
            CollectParameters(3);
            int ped = gScriptParams[0].iParam, a = gScriptParams[1].iParam, b = gScriptParams[2].iParam;
            CTaskComplexFallAndGetUp* t = new CTaskComplexFallAndGetUp(a, b);
            GivePedScriptedTask(ped, ((void*)t), command);
            return 0;
        }
        case 0x5bc: { // task jump (ped, flag): +0x10 = flag != 0, stored unchecked as in the original
            CollectParameters(2);
            int ped = gScriptParams[0].iParam, flag = gScriptParams[1].iParam;
            CTaskComplexJump* t = new CTaskComplexJump(0);
            t->m_UsePlayerLaunchForce = flag != 0; // sic: no null check
            GivePedScriptedTask(ped, t, command);
            return 0;
        }
        case 0x5bd: { // task tired (ped, time)
            CollectParameters(2);
            int ped = gScriptParams[0].iParam, time = gScriptParams[1].iParam;
            CTaskSimpleTired* t = new CTaskSimpleTired(time);
            GivePedScriptedTask(ped, ((void*)t), command);
            return 0;
        }
        case 0x5bf: { // task look at ped (ped or -1: the open sequence, target ped, time; -1 20 s, -2 forever); separate bodies as in the original
            CollectParameters(3);
            int ped = gScriptParams[0].iParam, time = gScriptParams[2].iParam;
            if (time == -1)
                time = 20000;
            else if (time == -2)
                time = -1;
            CPed* target = gPedPool->GetAtRef(gScriptParams[1].iParam);
            if (ped != -1) {
                gIkMgr.LookAt("COMMAND_TASK_LOOK_AT", gPedPool->GetAtRef(ped), (CEntity*)target, time, 5, 0, false, 0.25f, 500, 6, 1);
                return 0;
            }
            CVector zero = CVector(0.0f, 0.0f, 0.0f);
            CTaskSimpleTriggerLookAt* t = new CTaskSimpleTriggerLookAt((CEntity*)target, time, 5, zero, 1, 0.25f, 1000, 3);
            gSequences[gOpenSequence].AddTask((CTask*)t);
            return 0;
        }
        case 0x5c0: { // task look at vehicle (-2: 0x7fffffff, how -1)
            CollectParameters(3);
            int ped = gScriptParams[0].iParam, time = gScriptParams[2].iParam;
            if (time == -1)
                time = 20000;
            else if (time == -2)
                time = 0x7fffffff;
            CEntity* target = (CEntity*)gVehiclePool->GetAtRef(gScriptParams[1].iParam);
            if (ped != -1) {
                gIkMgr.LookAt("COMMAND_TASK_LOOK_AT_VEHICLE", gPedPool->GetAtRef(ped), target, time, -1, 0, false, 0.25f, 500, 6, 1);
                return 0;
            }
            CVector zero = CVector(0.0f, 0.0f, 0.0f);
            CTaskSimpleTriggerLookAt* t = new CTaskSimpleTriggerLookAt(target, time, -1, zero, 1, 0.25f, 1000, 3);
            gSequences[gOpenSequence].AddTask((CTask*)t);
            return 0;
        }
        case 0x5c1: { // task 0x493c40 (time -1) as the ped's secondary task slot 2 (ped or -1: via 0x6bf460 into the open sequence)
            CollectParameters(2);
            int ped = gScriptParams[0].iParam;
            CTaskSimple* task = new CTaskSimpleSay(gScriptParams[1].iParam, -1);
            if (ped != -1) {
                CPed* p = gPedPool->GetAtRef(ped);
                p->m_intelligence->GetTaskManager()->SetTaskSecondary((CTask*)task, 2);
                return 0;
            }
            CTaskSimpleAffectSecondaryBehaviour* t = new CTaskSimpleAffectSecondaryBehaviour(1, 2, (CTask*)task);
            gSequences[gOpenSequence].AddTask((CTask*)t);
            return 0;
        }
        case 0x5c2: { // task 0x6bed10 (ShakeFist) as the ped's secondary task slot 4 (ped or -1: via 0x6bf460 into the open sequence); separate case body: the original repeats the code
            CollectParameters(1);
            int ped = gScriptParams[0].iParam;
            CTaskSimple* task = new CTaskSimpleShakeFist();
            if (ped != -1) {
                CPed* p = gPedPool->GetAtRef(ped);
                p->m_intelligence->GetTaskManager()->SetTaskSecondary((CTask*)task, 4);
                return 0;
            }
            CTaskSimpleAffectSecondaryBehaviour* t = new CTaskSimpleAffectSecondaryBehaviour(1, 4, (CTask*)task);
            gSequences[gOpenSequence].AddTask((CTask*)t);
            return 0;
        }
        case 0x5c5: { // task duck (ped, time; -1 0x8bbd8c, -2 0)
            CollectParameters(2);
            int ped = gScriptParams[0].iParam, time = gScriptParams[1].iParam;
            CTask* t;
            if (time == -2)
                t = new CTaskSimpleDuck(0, 0, -1);
            else if (time == -1)
                t = new CTaskSimpleDuck(0, g_8bbd8c, -1);
            else
                t = new CTaskSimpleDuck(0, time, -1);
            GivePedScriptedTask(ped, t, command);
            return 0;
        }
        case 0x5c7: { // task run anim UseAtm (ped), its vtable set; separate bodies as in the original
            CollectParameters(1);
            int ped = gScriptParams[0].iParam;
            CTaskSimpleUseAtm* t = new CTaskSimpleUseAtm();
            GivePedScriptedTask(ped, ((void*)t), command);
            return 0;
        }
        case 0x5c8: { // ScratchHead
            CollectParameters(1);
            int ped = gScriptParams[0].iParam;
            CTaskSimpleScratchHead* t = new CTaskSimpleScratchHead();
            GivePedScriptedTask(ped, ((void*)t), command);
            return 0;
        }
        case 0x5ca: { // task enter car as passenger timed (ped, vehicle, time; -2 -1, -1 0x8b9668, door index or -1); +0x1c from 0x945740, then 6
            CollectParameters(4);
            int ped = gScriptParams[0].iParam, time = gScriptParams[2].iParam;
            CVehiclePoolSlot* veh = gVehiclePool->GetAtRef(gScriptParams[1].iParam);
            int door = 0;
            if (gScriptParams[3].iParam != -1)
                door = ComputeTargetDoorToEnterAsPassenger((CVehicle*)veh, gScriptParams[3].iParam);
            CTaskComplexEnterCarAsPassengerTimed* t;
            if (time == -2)
                t = new CTaskComplexEnterCarAsPassengerTimed((CVehicle*)veh, door, -1, true);
            else if (time == -1)
                t = new CTaskComplexEnterCarAsPassengerTimed((CVehicle*)veh, door, g_8b9668, true);
            else
                t = new CTaskComplexEnterCarAsPassengerTimed((CVehicle*)veh, door, time, true);
            t->m_MoveState = g_945740; // sic: no null check
            g_945740 = 6;
            GivePedScriptedTask(ped, t, command);
            return 0;
        }
        case 0x5cf: { // task leave car and flee (ped, vehicle, x, y, z)
            CollectParameters(5);
            int ped = gScriptParams[0].iParam;
            CVehiclePoolSlot* veh = gVehiclePool->GetAtRef(gScriptParams[1].iParam);
            CVector pos = CVector(gScriptParams[2].fParam, gScriptParams[3].fParam, gScriptParams[4].fParam);
            CTaskComplexLeaveCarAndFlee* t = new CTaskComplexLeaveCarAndFlee((CVehicle *)veh, &pos, 0, 0, 0);
            GivePedScriptedTask(ped, ((void*)t), command);
            return 0;
        }
        case 0x5da: { // task flee point (ped, x, y, z, radius, time)
            CollectParameters(6);
            int ped = gScriptParams[0].iParam, time = gScriptParams[5].iParam;
            CVector pos = CVector(gScriptParams[1].fParam, gScriptParams[2].fParam, gScriptParams[3].fParam);
            float r = gScriptParams[4].fParam;
            CTaskComplexFleePoint* t = new CTaskComplexFleePoint(&pos, true, r, time);
            GivePedScriptedTask(ped, ((void*)t), command);
            return 0;
        }
        case 0x5db: { // task 0x683500 (ped, entity ped, float from int, c)
            CollectParameters(4);
            int ped = gScriptParams[0].iParam, c = gScriptParams[3].iParam;
            float b = (float)gScriptParams[2].iParam;
            CPed* e = gPedPool->GetAtRef(gScriptParams[1].iParam);
            CTaskComplexFleeEntity* t = new CTaskComplexFleeEntity((CEntity*)e, true, b, c, g_8ba794, 1.0f);
            GivePedScriptedTask(ped, ((void*)t), command);
            return 0;
        }
        case 0x582: // Func_570a10(param 0, param 1)
            CollectParameters(2);
            Func_570a10(gScriptParams[0].iParam, gScriptParams[1].iParam);
            return 0;
        case 0x583: { // player (index) is inside the area named by the label (type 2)
            CollectParameters(1);
            char name[8];
            ReadTextLabel(name, 8);
            CZoneName key = {{0}};
            int n = 0;
            char c;
            do {
                c = name[n];
                key.text[n] = c;
                n++;
            } while (c);
            CVector tmp;
            CVector pos = *gPlayerInfos[gScriptParams[0].iParam].GetPos(&tmp);
            UpdateCompareFlag(Func_586790(&pos, key, 2) ? 1 : 0);
            return 0;
        }
        case 0x588: { // ped (handle) frozen / unfrozen, as 0x587 does for a vehicle
            CollectParameters(2);
            CPed* v = gPedPool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam) {
                v->m_physicalFlags &= ~0x4000u;
                if (missionCleanup) {
                    WorldRemove(v);
                    v->m_flags |= 0x40000;
                    WorldAdd(v);
                }
            } else {
                v->m_physicalFlags |= 0x4000;
                unsigned f = v->m_flags;
                if (f & 0x40000) {
                    v->m_flags = f & ~0x40000u;
                    if (!v->IsStaticOrWaitingForCollision())
                        v->AddToMovingList();
                }
            }
            return 0;
        }
        case 0x58a: { // light (radius 5, colour 1 / 0.8 / 0) at (x1, y1, z1) and an effect from there towards (x2, y2, z2)
            CollectParameters(6);
            float* f = &gScriptParams[0].fParam;
            CVector pos = CVector(f[0], f[1], f[2]);
            CVector q = CVector(f[3], f[4], f[5]);
            CVector dir = CVector(f[3] - f[0], f[4] - f[1], f[5] - f[2]);
            dir.Normalise();
            q.x = q.y = q.z = 0.0f; // the original reuses q as the (zero) light direction
            AddLight(0, pos, q, 5.0f, 1.0f, 0.8f, 0.0f, 0, 0, 0);
            gFx.Func_4a7600(0, &pos, &dir, 1);
            return 0;
        }
        case 0x594: { // vehicle (handle) clump plugin int = param 1
            CollectParameters(2);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            SetClumpPluginInt(v->m_rwObject, gScriptParams[1].iParam);
            return 0;
        }
        case 0x597: { // ped (handle) flag +0x46c bit 26
            CollectParameters(1);
            CPed* p = gPedPool->GetAtRef(gScriptParams[0].iParam);
            UpdateCompareFlag((char)((p->m_nPedFlags >> 26) & 1));
            return 0;
        }
        case 0x59c: { // 0xc0fd80 .Func_450740(the next global variable's offset, param 0 != 0)
            unsigned short var = GetIndexOfGlobalVariable();
            CollectParameters(1);
            if (gScriptParams[0].iParam)
                gOnscreenTimer.SetCounterFlashWhenFirstDisplayed(var, 1);
            else
                gOnscreenTimer.SetCounterFlashWhenFirstDisplayed(var, 0);
            return 0;
        }
        case 0x59d: { // build the shuffled list 0xabbba0: 52 passes, each 'param 0' random picks from a shrinking pool
            CollectParameters(1);
            __stosd((DWORD*)gShuffle_abbba0_lb, 0, sizeof(gShuffle_abbba0_lb) / 4); // rep stosd, as the original (memset would call the CRT)
            short pool[0x138];
            for (int i = 0; i < 0x138; i++)
                pool[i] = (short)i;
            short remaining = (short)(gScriptParams[0].iParam * 0x34);
            for (int pass = 1; pass < 0x35; pass++) {
                for (int j = 0; j < gScriptParams[0].iParam; j++) {
                    int lim = remaining;
                    remaining--;
                    float r = (float)((rand() & 0xffff) * (1.0 / 32768));
                    short idx = (short)(int)(r * lim);
                    gShuffle_abbba0_lb[pool[idx]] = (short)pass;
                    for (int k = idx; k < lim; k++)
                        pool[k] = k > 0x136 ? 0 : pool[k + 1];
                }
            }
            gShuffleNext_abb9fc_lb = 0;
            return 0;
        }
        case 0x5a1: { // object (handle): turn speed += (x, y, z) / 50 rotated by its matrix
            CollectParameters(4);
            CObject* o = (CObject*)gObjectPool->GetAtRef(gScriptParams[0].iParam);
            float* f = &gScriptParams[0].fParam;
            CVector cur = o->m_vecTurnSpeed;
            CVector v = CVector((float)(f[1] / 50.0), (float)(f[2] / 50.0), (float)(f[3] / 50.0));
            CVector r;
            CVector* res = Multiply3x3_MV(&r, o->m_matrix, &v);
            cur.x = cur.x + res->x;
            cur.y = cur.y + res->y;
            cur.z = cur.z + res->z;
            if (o->m_flagBits.bit2) {
                o->SetIsStatic(0);
                o->AddToMovingList();
            }
            o->m_vecTurnSpeed = cur;
            return 0;
        }
        case 0x5a2: { // object (handle): (x, y, z) * time step rotated by its matrix, applied by 0x45f520 / 50
            CollectParameters(4);
            CObject* o = (CObject*)gObjectPool->GetAtRef(gScriptParams[0].iParam);
            float* f = &gScriptParams[0].fParam;
            float ts = gTimeStep;
            CVector v = CVector(ts * f[1], ts * f[2], ts * f[3]);
            CVector r;
            v = *Multiply3x3_MV(&r, o->m_matrix, &v);
            if (o->m_flagBits.bit2) {
                o->SetIsStatic(0);
                o->AddToMovingList();
            }
            o->SetTurnSpeed((float)(v.x / 50.0), (float)(v.y / 50.0), (float)(v.z / 50.0));
            return 0;
        }
        case 0x5a3: { // object (handle) is static or waiting for collision
            CollectParameters(1);
            char r = 0;
            if (((CObject*)gObjectPool->GetAtRef(gScriptParams[0].iParam))->IsStaticOrWaitingForCollision())
                r = 1;
            UpdateCompareFlag(r);
            return 0;
        }
        case 0x5a7: { // object (handle): speed += (x, y, z) * time step * 0.02 in the frame of its speed direction
            CollectParameters(4);
            CObject* o = (CObject*)gObjectPool->GetAtRef(gScriptParams[0].iParam);
            float* f = &gScriptParams[0].fParam;
            float ts = gTimeStep;
            CVector v = CVector(f[1], f[2], f[3]);
            v.x = ts * v.x;
            v.y = ts * v.y;
            v.z = ts * v.z;
            v.x = (float)(v.x * 0.02f);
            v.y = (float)(v.y * 0.02f);
            v.z = (float)(v.z * 0.02f);
            if (!o->m_flagBits.bit2) {
                CVector dir = o->m_vecMoveSpeed;
                dir.Normalise();
                CVector dirCopy = dir;
                if (dir.z != 1.0f) {
                    CVector up = CVector(0.0f, 0.0f, 1.0f);
                    CVector t1, t2;
                    CVector right = (t1 = CrossProduct(dir, up));
                    right.Normalise();
                    CVector up2 = (t2 = CrossProduct(right, dirCopy));
                    up2.Normalise();
                    CVector sp = o->m_vecMoveSpeed;
                    float ax = v.x * right.x, ay = v.x * right.y, az = v.x * right.z;
                    sp.x = ax + sp.x;
                    sp.y = sp.y + ay;
                    sp.z = sp.z + az;
                    float bx = v.y * dirCopy.x, by = v.y * dirCopy.y, bz = v.y * dirCopy.z;
                    sp.x = bx + sp.x;
                    sp.y = sp.y + by;
                    sp.z = sp.z + bz;
                    float cx = v.z * up2.x, cy = v.z * up2.y, cz = v.z * up2.z;
                    sp.x = cx + sp.x;
                    sp.y = sp.y + cy;
                    sp.z = sp.z + cz;
                    if (o->m_flagBits.bit2) {
                        o->SetIsStatic(0);
                        o->AddToMovingList();
                    }
                    o->m_vecMoveSpeed = sp;
                }
            }
            return 0;
        }
        case 0x5a8: { // object (handle) speed magnitude * 50
            CollectParameters(1);
            CCutsceneObject* o = gObjectPool->GetAtRef(gScriptParams[0].iParam);
            gScriptParams[0].fParam = (float)(o->m_vecMoveSpeed.Magnitude() * 50.0);
            StoreParameters(1);
            return 0;
        }
        case 0x5b0: { // intersection of the lines through (x1, y1)-(x2, y2) and (x3, y3)-(x4, y4), when within both segments' boxes (+0.01)
            CollectParameters(8);
            float* f = &gScriptParams[0].fParam;
            float A = f[0], B = f[1], C = f[2], D = f[3], E = f[4], F = f[5], G = f[6], H = f[7];
            char ok = 1;
            double d1 = (double)A - C;
            float dx1 = d1 == 0.0 ? 1e-6f : (float)d1;
            double d2 = (double)E - G;
            float dx2 = d2 == 0.0 ? 1e-6f : (float)d2;
            double dy1 = (double)B - D;
            float m1 = (float)(dy1 / dx1);
            float m2 = (float)(((double)F - H) / dx2);
            float k1 = (float)(B - (double)A * m1);
            float k2 = (float)(F - (double)E * m2);
            float n1 = -m1, n2 = -m2;
            float den = (float)((double)n1 - n2);
            float num = (float)((double)n1 * k2 - (double)n2 * k1);
            float X = -1000000.0f, Y = -1000000.0f;
            if (den == 0.0f) {
                ok = 0;
            } else {
                X = d1 == 0.0 ? A : (float)((double)(float)((double)k1 - k2) / den);
                Y = dy1 == 0.0 ? B : (num / den);
                float xlo1 = A < C ? A : C, xhi1 = A < C ? C : A;
                float ylo1 = B < D ? B : D, yhi1 = B < D ? D : B;
                float xlo2 = E < G ? E : G, xhi2 = E < G ? G : E;
                float ylo2 = F < H ? F : H, yhi2 = F < H ? H : F;
                if (!((float)(xlo1 - 0.01) <= X) || !((float)(xhi1 + 0.01) >= X) || !((float)(xlo2 - 0.01) <= X) ||
                    !((float)(xhi2 + 0.01) >= X) || !((float)(ylo1 - 0.01) <= Y) || !((float)(yhi1 + 0.01) >= Y) ||
                    !((float)(ylo2 - 0.01) <= Y) || !((float)(yhi2 + 0.01) >= Y))
                    ok = 0;
            }
            if (!ok)
                X = Y = -1000000.0f;
            UpdateCompareFlag(ok);
            gScriptParams[0].fParam = X;
            gScriptParams[1].fParam = Y;
            StoreParameters(2);
            return 0;
        }
        case 0x57e: // flag 0xabbe24 = param != 0
            CollectParameters(1);
            gPlayerIsOffTheMap = gScriptParams[0].iParam != 0;
            return 0;
        case 0x581: // flag 0xc35528 = param == 0
            CollectParameters(1);
            gHudDontDisplayRadar = gScriptParams[0].iParam == 0;
            return 0;
        case 0x5a4: { // angle (degrees) between the 2d vectors (x1, y1) and (x2, y2)
            CollectParameters(4);
            float x1 = gScriptParams[0].fParam, y1 = gScriptParams[1].fParam;
            float x2 = gScriptParams[2].fParam, y2 = gScriptParams[3].fParam;
            float dot = x1 * x2 + y1 * y2;
            float la = (float)sqrt((double)(x1 * x1 + y1 * y1)); // double sqrt (0x853d40), as the original
            float lb = (float)sqrt((double)(x2 * x2 + y2 * y2));
            float a = acos(dot / (lb * la));
            gScriptParams[0].fParam = (float)(a * 180.0 / PI);
            StoreParameters(1);
            return 0;
        }
        case 0x5b6: // 128 bytes of inline data skipped
            ip += 0x80;
            return 0;
        case 0x587: { // vehicle (handle) frozen / unfrozen: +0x40 bit 14, +0x1c bit 18, re-added to the world
            CollectParameters(2);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam) {
                v->m_physicalFlags &= ~0x4000u;
                if (missionCleanup) {
                    WorldRemove(v);
                    v->m_flags |= 0x40000;
                    WorldAdd(v);
                }
            } else {
                v->m_physicalFlags |= 0x4000;
                unsigned f = v->m_flags;
                if (f & 0x40000) {
                    v->m_flags = f & ~0x40000u;
                    if (!v->IsStaticOrWaitingForCollision())
                        v->AddToMovingList();
                }
            }
            return 0;
        }
        case 0x595: // stats: +1 to 0x93, stat 0xb0 added to 0xb1 and cleared, time to 0xabf018
            IncrementStat_572cd0(0x93, 1.0f);
            IncrementStat_572cd0(0xb1, Func_56f540(0xb0));
            SetStatValue(0xb0, 0.0f);
            gLastMissionPassedTime = gTimeMs;
            return 0;
        case 0x59a: // 0x494820: UpdateCompareFlag(0), return 0
            UpdateCompareFlag(0);
            return 0;
        case 0x5a0: // 0x494a62: UpdateCompareFlag(flag byte 0xbfc49e != 0), return 0
            UpdateCompareFlag(gCamera.WorldViewerBeingUsed != 0);
            return 0;
        case 0x59e: { // next value of the shuffled list 0xabbba0 (wrapping)
            short i = gShuffleNext_abb9fc_lb;
            if (!gShuffle_abbba0_lb[i])
                i = 0;
            gScriptParams[0].iParam = gShuffle_abbba0_lb[i];
            i++;
            gShuffleNext_abb9fc_lb = i == 0x138 ? 0 : i;
            StoreParameters(1);
            return 0;
        }
        case 0x59f: { // object (handle) speed * 50 -> x, y, z
            CollectParameters(1);
            float* s = &gObjectPool->GetAtRef(gScriptParams[0].iParam)->m_vecMoveSpeed.x;
            gScriptParams[0].fParam = (float)(s[0] * 50.0);
            gScriptParams[1].fParam = (float)(s[1] * 50.0);
            gScriptParams[2].fParam = (float)(s[2] * 50.0);
            StoreParameters(3);
            return 0;
        }
        case 0x5a6: { // object (handle) turn speed in its own frame * 50 -> x, y, z
            CollectParameters(1);
            CObject* o = (CObject*)gObjectPool->GetAtRef(gScriptParams[0].iParam);
            CVector t = o->m_vecTurnSpeed, r;
            t = (r = Multiply3x3_VM(t, *o->m_matrix));
            gScriptParams[0].fParam = (float)(t.x * 50.0);
            gScriptParams[1].fParam = (float)(t.y * 50.0);
            gScriptParams[2].fParam = (float)(t.z * 50.0);
            StoreParameters(3);
            return 0;
        }
        case 0x5b9: { // task pause (ped, time)
            CollectParameters(2);
            int ped = gScriptParams[0].iParam;
            CTaskSimplePause* t = new CTaskSimplePause(gScriptParams[1].iParam);
            GivePedScriptedTask(ped, t, command);
            return 0;
        }
        case 0x5be: { // task die (ped)
            CollectParameters(1);
            int ped = gScriptParams[0].iParam;
            CTaskComplexDie* t = new CTaskComplexDie(0, 0, 0xf, 4.0f, 0.0f, 0, 0, 0, 0);
            GivePedScriptedTask(ped, t, command);
            return 0;
        }
        case 0x5c3: { // task run anim 0x19c / 0x8f (ped), its vtable set to 0x8a3968
            CollectParameters(1);
            int ped = gScriptParams[0].iParam;
            CTaskSimpleCower* t = new CTaskSimpleCower();
            GivePedScriptedTask(ped, ((void*)t), command);
            return 0;
        }
        case 0x5c4: { // task 0x494270 HandsUp (ped, time; -1 20 s, -2 forever); separate bodies as in the original
            CollectParameters(2);
            int ped = gScriptParams[0].iParam, time = gScriptParams[1].iParam;
            if (time == -1)
                time = 20000;
            else if (time == -2)
                time = 0x7fffffff;
            CTaskSimpleHandsUp* t = new CTaskSimpleHandsUp(time);
            GivePedScriptedTask(ped, ((void*)t), command);
            return 0;
        }
        case 0x5c9: { // task 0x4938d0 LookAbout
            CollectParameters(2);
            int ped = gScriptParams[0].iParam, time = gScriptParams[1].iParam;
            if (time == -1)
                time = 20000;
            else if (time == -2)
                time = 0x7fffffff;
            CTaskSimpleLookAbout* t = new CTaskSimpleLookAbout(time);
            GivePedScriptedTask(ped, ((void*)t), command);
            return 0;
        }
        case 0x5cb: { // task 0x65e5f0 (ped, vehicle, time; -2 -1, -1 0x8b9664); +0x14 from 0x945740, then 6
            CollectParameters(3);
            int ped = gScriptParams[0].iParam, time = gScriptParams[2].iParam;
            CVehiclePoolSlot* veh = gVehiclePool->GetAtRef(gScriptParams[1].iParam);
            if (time == -2) {
                CTaskComplexEnterCarAsDriverTimed* t = new CTaskComplexEnterCarAsDriverTimed((CVehicle*)veh, -1);
                t->m_moveState = g_945740; // unchecked, as in the original
                g_945740 = 6;
                GivePedScriptedTask(ped, ((void*)t), command);
            } else if (time == -1) {
                CTaskComplexEnterCarAsDriverTimed* t = new CTaskComplexEnterCarAsDriverTimed((CVehicle*)veh, gTime_8b9664_lb);
                t->m_moveState = g_945740; // unchecked, as in the original
                g_945740 = 6;
                GivePedScriptedTask(ped, ((void*)t), command);
            } else {
                CTaskComplexEnterCarAsDriverTimed* t = new CTaskComplexEnterCarAsDriverTimed((CVehicle*)veh, time);
                t->m_moveState = g_945740; // unchecked, as in the original
                g_945740 = 6;
                GivePedScriptedTask(ped, ((void*)t), command);
            }
            return 0;
        }
        case 0x5d2: { // task car drive wander (ped, vehicle or -1, speed, style)
            CollectParameters(4);
            int ped = gScriptParams[0].iParam;
            CVehiclePoolSlot* veh = gScriptParams[1].iParam >= 0 ? gVehiclePool->GetAtRef(gScriptParams[1].iParam) : 0;
            CTaskComplexCarDriveWander* t = new CTaskComplexCarDriveWander((CVehicle *)veh, gScriptParams[3].iParam, gScriptParams[2].fParam);
            GivePedScriptedTask(ped, ((void*)t), command);
            return 0;
        }
        case 0x5d4: { // task achieve heading (ped, degrees)
            CollectParameters(2);
            int ped = gScriptParams[0].iParam;
            float h = (float)(gScriptParams[1].fParam * PI / 180.0);
            CTaskSimpleAchieveHeading* t = new CTaskSimpleAchieveHeading(h, 0.5f, 0.2f);
            GivePedScriptedTask(ped, ((void*)t), command);
            return 0;
        }
        case 0x5d6: // flush route
            gRoute_ca64a0_s0.count = 0;
            return 0;
        case 0x5d7: { // extend route (x, y, z)
            CollectParameters(3);
            float p[3] = {gScriptParams[0].fParam, gScriptParams[1].fParam, gScriptParams[2].fParam};
            gRoute_ca64a0_s0.Add_4939e0((CVector*)p);
            return 0;
        }
        case 0x5d8: { // task follow point route (ped, move state, mode)
            CollectParameters(3);
            int ped = gScriptParams[0].iParam;
            CTaskComplexFollowPointRoute* t = new CTaskComplexFollowPointRoute(gScriptParams[1].iParam, &gRoute_ca64a0_s0, gScriptParams[2].iParam, 0.5f, 5.0f, 0, 1, 1);
            GivePedScriptedTask(ped, ((void*)t), command);
            return 0;
        }
        case 0x5d9: { // task 0x46fc70 (ped, target ped, time; -2 -1, -1 50 s, radius)
            CollectParameters(4);
            int ped = gScriptParams[0].iParam, time = gScriptParams[2].iParam;
            float r = gScriptParams[3].fParam;
            CPed* other = gPedPool->GetAtRef(gScriptParams[1].iParam);
            if (time == -2)
                time = -1;
            else if (time == -1)
                time = 50000;
            void* t = new CTaskComplexSeekEntity<CEntitySeekPosCalculatorStandard>((CEntity*)other, time, 1000, r, 2.0f, 2.0f, true, true);
            GivePedScriptedTask(ped, t, command);
            return 0;
        }
        case 0x5cd: { // task leave car immediately (ped, vehicle)
            CollectParameters(2);
            int ped = gScriptParams[0].iParam;
            CVehiclePoolSlot* veh = gVehiclePool->GetAtRef(gScriptParams[1].iParam);
            CTaskComplexLeaveCar* t = new CTaskComplexLeaveCar((CVehicle*)veh, 0, 0, 1, 0);
            GivePedScriptedTask(ped, ((void*)t), command);
            return 0;
        }
        case 0x58c: // get float stat 0x56f8c0 -> float
            gScriptParams[0].fParam = Func_56f8c0();
            StoreParameters(1);
            return 0;
        case 0x596: // (condition, always false)
            CollectParameters(1);
            UpdateCompareFlag(0);
            return 0;
        case 0x5a5: { // do the two boxes (centre x, y, size x, y) overlap
            CollectParameters(8);
            float* f = &gScriptParams[0].fParam;
            float hx1 = f[2] * 0.5f, hy1 = f[3] * 0.5f, hx2 = f[6] * 0.5f, hy2 = f[7] * 0.5f;
            char r = 1;
            if (!(f[5] - hy2 <= f[1] + hy1))
                r = 0;
            if (f[5] + hy2 < f[1] - hy1)
                r = 0;
            if (!(f[4] - hx2 <= f[0] + hx1))
                r = 0;
            if (f[4] + hx2 < f[0] - hx1)
                r = 0;
            UpdateCompareFlag(r);
            return 0;
        }
        case 0x5a9: { // string var = label (8 chars); separate bodies as in the original
            char* v = (char*)GetPointerToScriptVariable(2);
            char label[8];
            ReadTextLabel(label, 8);
            strncpy(v, label, 8);
            return 0;
        }
        case 0x5aa: {
            char* v = (char*)GetPointerToScriptVariable(1);
            char label[8];
            ReadTextLabel(label, 8);
            strncpy(v, label, 8);
            return 0;
        }
        case 0x5ad: { // string var == label (8 chars)
            char* v = (char*)GetPointerToScriptVariable(2);
            char label[8];
            ReadTextLabel(label, 8);
            UpdateCompareFlag(strncmp(v, label, 8) == 0);
            return 0;
        }
        case 0x5ae: {
            char* v = (char*)GetPointerToScriptVariable(1);
            char label[8];
            ReadTextLabel(label, 8);
            UpdateCompareFlag(strncmp(v, label, 8) == 0);
            return 0;
        }
        case 0x5ba: { // task stand still (ped, time; -1 default, -2 forever)
            CollectParameters(2);
            int ped = gScriptParams[0].iParam, time = gScriptParams[1].iParam;
            CTaskSimpleStandStill* t;
            if (time == -1)
                t = new CTaskSimpleStandStill(gStandStillTime, false, false, 8.0f);
            else if (time == -2)
                t = new CTaskSimpleStandStill(999999, true, false, 8.0f);
            else
                t = new CTaskSimpleStandStill(time, false, false, 8.0f);
            GivePedScriptedTask(ped, ((void*)t), command);
            return 0;
        }
        case 0x5d1: { // task car drive to coord (ped, vehicle or -1, x, y, z, speed, a, model 0: -1 / 1: 0x19f, c)
            CollectParameters(9);
            int ped = gScriptParams[0].iParam;
            CVehiclePoolSlot* veh = gScriptParams[1].iParam >= 0 ? gVehiclePool->GetAtRef(gScriptParams[1].iParam) : 0;
            float pos[3] = {gScriptParams[2].fParam, gScriptParams[3].fParam, gScriptParams[4].fParam};
            if (pos[2] <= -100.0)
                pos[2] = FindGroundZFor2DCoord(pos[0], pos[1]);
            int model = gScriptParams[7].iParam;
            if (model == 0)
                model = -1;
            else if (model == 1)
                model = 0x19f;
            CTaskComplexDriveToPoint* t = new CTaskComplexDriveToPoint((CVehicle*)veh, (CVector*)pos, gScriptParams[5].fParam, gScriptParams[6].iParam, model, -1.0f, gScriptParams[8].iParam);
            GivePedScriptedTask(ped, ((void*)t), command);
            return 0;
        }
        case 0x5d3: { // task go straight to coord (ped, x, y, z, move state, time; -2 and stand still, -1 default)
            CollectParameters(6);
            int ped = gScriptParams[0].iParam, ms = gScriptParams[4].iParam, time = gScriptParams[5].iParam;
            float pos[3] = {gScriptParams[1].fParam, gScriptParams[2].fParam, gScriptParams[3].fParam};
            float r = 0.5f, r2 = 2.0f;
            void* t;
            if (time == -2) {
                t = new CTaskComplexGoToPointAndStandStill(ms, (CVector*)pos, r, r2, 0, 1);
            } else if (time == -1) {
                t = new CTaskComplexGoToPointAndStandStillTimed(ms, (CVector*)pos, r, r2, gGoToTime_8bae04);
            } else {
                t = new CTaskComplexGoToPointAndStandStillTimed(ms, (CVector*)pos, r, r2, time);
            }
            GivePedScriptedTask(ped, t, command);
            return 0;
        }
    }
    unsigned label = kCases_4943c0[command - 1400];
    if (label == 0x4943fc) // commands that do nothing
        return 0;
    return -1; // the table's remaining label is the default (-1) one: checked against the asm
}

void SetStatValue(unsigned short stat, float v);              // 0x570900
void StartPlaybackRecordedCar(CVehicle* veh, int path, int a, int b); // 0x45ef80
bool IsPlaybackGoingOnForCar(CVehicle* veh);                         // 0x45dd80
float GetATanOfXY(float x, float y);                              // 0x54cbd0
int GetActualScriptThingIndex(int handle, unsigned char type);          // 0x488d00
extern unsigned short gScriptTextIndex;                           // 0xabc4d8
void DecrementStat(unsigned short stat, float v);                            // 0x570810
void Func_572f40(unsigned short stat, float v);                   // 0x572f40
void RemoveAllFollowers(int group);                               // 0x617470
void RemoveGroup(int group);                                      // 0x617430
void* GetAnimAssociation_4e0780(RwObject* clump, const char* name);   // 0x4e0780 the clump's anim association of that name
int GetScriptThingHandle_488ad0(int index, unsigned char type);          // 0x488ad0
int FindFreeSequence(char missionCleanup);                        // 0x655200
extern int gOpenSequence;                                         // 0x946bb8
int GetScriptedTaskStatus(CPed* ped, int a1);                                 // 0x625070
int RandomRange(int lo, int hi);                                  // 0x407320
void DecrementStat(unsigned short stat, float v);                            // 0x570810
// commands 1500-1599; written lazily: a command not written yet stops at its original case label
#pragma inline_depth()

// --- commands 0x5dc.. 0x638 (batch 1500_0): script thing, group and task helpers; placeholder names by address ---
extern const int g_8ba7a8;                 // 0x8ba7a8
extern float g_9484d4;               // 0x9484d4
extern const int g_8bae24; // 0x8bae24
float g_94882c_15 = 0.5f; // 0x94882c
void StopPlaybackOfVehicle(CVehicle* v); // 0x45e9c0
void Func_45def0(CVehiclePoolSlot* param_1);          // 0x45def0
void Func_45df80(CVehiclePoolSlot* param_1);          // 0x45df80
extern CPtrListDouble gListMovingEntityPtrs;                     // 0xc100cc
void Func_61cb80(int index, char* out);                    // 0x61cb80 sprintf of a decision maker name
int Func_6243d0(const char* name, unsigned char type, bool group);                 // 0x6243d0 -> index
int Func_729fb0(float radius);                             // 0x729fb0 a free script effect slot (-1 when none)
extern int gScrIds[0x40];                      // 0xcc5f10
void Func_607180(C2dEffectAttractor* fx, CEntity* e, CPed* ped, float f);   // 0x607180
void ClearSpaceForMissionEntity_48bfe0(const CVector* pos, CEntity* e); // 0x48bfe0

#include "ScriptParam.h"
#include "Maths.h"
#include "Object.h"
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
// Boundary: one dispatcher function per file (the object boundary is unproven; the head globals are shared by the extern lines).
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.


float FindGroundZFor2DCoord(float x, float y);              // 0x5829f0
float GetPercentageProgress();                                        // 0x56f8c0
extern const int gStandStillTime;                    // 0x8b89c4
void WorldRemove(class CEntity* e);                                  // 0x57c480
void WorldAdd(class CEntity* e);                                     // 0x57c410
void IncrementStat(unsigned short stat, float v);    // 0x572cd0
float GetStatValue(unsigned short a0);                       // 0x56f540
void SetStatValue(unsigned short stat, float v);            // 0x570900
// the original calls CTaskComplexGoToPointAndStandStillTimed's inline ctor out of line here (0x691db0):
// no inlining in this dispatcher keeps that copy emitted
#pragma inline_depth()
void Func_570a10(unsigned short a, int b);                        // 0x570a10
bool Func_586790(CVector* pos, CZoneName name, int type); // 0x586790
void SetClumpPluginInt(void* obj, int v);                         // 0x767200
extern float gTimeStep;                                                                                              // 0xc0fd50
CVector* Multiply3x3_MV(CVector* out, CMatrix* m, CVector* v); // 0x5b3260 rotation only
extern const int gFleeEntityPosCheckPeriod;                   // 0x8ba794
int ComputeTargetDoorToEnterAsPassenger(CVehicle* veh, int i); // 0x6758b0 the door of passenger i

char gSequenceInUse[0x40]; // 0xca50c0





extern int gOpenSequence;


// declarations used by the dispatcher (from the 1400-1499 dispatcher region of the same object)
extern float g_94882c_15; // 0x94882c (defined in RunningScriptCommands1400.cpp)
// declarations from the 1400-1499 dispatcher region of the original object (used by the 1500 dispatcher)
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
extern const int gSmartFleeEntityPosCheckPeriod;                 // 0x8ba7a8
extern float gSmartFleeEntityPosChangeThreshold;               // 0x9484d4
extern const int g_8bae24;   // 0x8bae24
void StopPlaybackOfVehicle(CVehicle* v); // 0x45e9c0
void Func_45def0(CVehiclePoolSlot* param_1);          // 0x45def0
void Func_45df80(CVehiclePoolSlot* param_1);          // 0x45df80
extern CPtrListDouble gListMovingEntityPtrs;                     // 0xc100cc
void Func_61cb80(int index, char* out);                    // 0x61cb80 sprintf of a decision maker name
int Func_6243d0(const char* name, unsigned char type, bool group);                 // 0x6243d0 -> index
int Func_729fb0(float radius);                             // 0x729fb0 a free script effect slot (-1 when none)
extern int gScrIds[0x40];                      // 0xcc5f10
void Func_607180(C2dEffectAttractor* fx, CEntity* e, CPed* ped, float f);   // 0x607180
void ClearSpaceForMissionEntity(const CVector* pos, CEntity* e); // 0x48bfe0

// Copy the individual channels as in CRGBA::CopyChannels. A word copy
// changes the loads and stores in command 1549.
static inline void CopyScriptColor(CRGBA& c, const CRGBA& src) {
    c.r = src.r;
    c.g = src.g;
    c.b = src.b;
    c.a = src.a;
}

// 0x496710
char CRunningScript::ProcessCommands1500To1599(int command) {
    char name[0x18];
    CVector position;
    bool result;
    float temp;
    switch (command) {
        case 0x5dc: { // task smart flee point (ped, x, y, z, radius, time)
            CollectParameters(6);
            int ped = gScriptParams[0].iParam;
            CVector pos(gScriptParams[1].fParam, gScriptParams[2].fParam, gScriptParams[3].fParam);
            float radius = gScriptParams[4].fParam;
            int time = gScriptParams[5].iParam;
            CTaskComplexSmartFleePoint* t = new CTaskComplexSmartFleePoint(&pos, true, radius, time);
            GivePedScriptedTask(ped, t, command);
            return 0;
        }
        case 0x5dd: { // task smart flee entity (ped, target ped, radius (int), time)
            CollectParameters(4);
            int ped = gScriptParams[0].iParam;
            int handle = gScriptParams[1].iParam;
            float radius = (float)gScriptParams[2].iParam;
            int time = gScriptParams[3].iParam;
            CPed* target = gPedPool->GetAtRef(handle);
            CTaskComplexSmartFleeEntity* t = new CTaskComplexSmartFleeEntity(target, true, radius, time, gSmartFleeEntityPosCheckPeriod, gSmartFleeEntityPosChangeThreshold);
            GivePedScriptedTask(ped, t, command);
            return 0;
        }
        case 0x5de: { // task wander standard (ped)
            CollectParameters(1);
            int ped = gScriptParams[0].iParam;
            CTaskComplexWanderStandard* t = new CTaskComplexWanderStandard(4, (char)RandomRange(0, 8), 1);
            GivePedScriptedTask(ped, ((void*)t), command);
            return 0;
        }
        case 0x5df:
        case 0x5e0:
        case 0x5e1:
            return 0;
        case 0x5e2: { // task kill char on foot
            CollectParameters(2);
            int ped = gScriptParams[0].iParam;
            CPed* target = gPedPool->GetAtRef(gScriptParams[1].iParam);
            CTaskComplexKillPedOnFoot* t = new CTaskComplexKillPedOnFoot(target, -1, 0, 0, 0, 1);
            GivePedScriptedTask(ped, t, command);
            return 0;
        }
        case 0x5e3:
        case 0x5e4:
        case 0x5e5:
        case 0x5e6:
        case 0x5e7:
        case 0x5e8:
            return 0;
        case 0x5e9: // two parameters, ignored
            CollectParameters(2);
            return 0;
        case 0x5ea:
            return 0;
        case 0x5eb: // start playback recorded car (vehicle, path)
            CollectParameters(2);
            StartPlaybackRecordedCar(gVehiclePool->GetAtRef(gScriptParams[0].iParam), gScriptParams[1].iParam, 0, 0);
            return 0;
        case 0x5ec: { // stop the recorded playback of a car (when it exists)
            CollectParameters(1);
            CVehicle* veh = gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            if (veh)
                StopPlaybackOfVehicle(veh);
            return 0;
        }
        case 0x5ed: // (0x45def0) car (handle)
            CollectParameters(1);
            Func_45def0(gVehiclePool->GetAtRef(gScriptParams[0].iParam));
            return 0;
        case 0x5ee: // (0x45df80) car (handle)
            CollectParameters(1);
            Func_45df80(gVehiclePool->GetAtRef(gScriptParams[0].iParam));
            return 0;
        case 0x5ef:
        case 0x5f0:
            return 0;
        case 0x5f1: { // car (handle) follows car; kind 0x1d unless 0x39 / 0x3a
            CollectParameters(2);
            CVehicle* a = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            CVehiclePoolSlot* b = gVehiclePool->GetAtRef(gScriptParams[1].iParam);
            a->m_autoPilot.m_TargetEntity = (CVehicle*)b;
            ((CEntity*)b)->RegisterReference((CEntity**)&a->m_autoPilot.m_TargetEntity);
            char kind = (char)a->m_autoPilot.m_nCarMission;
            if (kind != 0x39 && kind != 0x3a)
                a->m_autoPilot.m_nCarMission = 0x1d;
            return 0;
        }
        case 0x5f2: { // car (handle) follows car; kind 0x1e unless 0x39 / 0x3a
            CollectParameters(2);
            CVehicle* a = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            CVehiclePoolSlot* b = gVehiclePool->GetAtRef(gScriptParams[1].iParam);
            a->m_autoPilot.m_TargetEntity = (CVehicle*)b;
            ((CEntity*)b)->RegisterReference((CEntity**)&a->m_autoPilot.m_TargetEntity);
            char kind = (char)a->m_autoPilot.m_nCarMission;
            if (kind != 0x39 && kind != 0x3a)
                a->m_autoPilot.m_nCarMission = 0x1e;
            return 0;
        }
        case 0x5f3: { // 0x496b01: car (handle) follows car, as 0x5f1; kind 0x1f unless 0x39 / 0x3a
            CollectParameters(2);
            CVehicle* a = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            CVehiclePoolSlot* b = gVehiclePool->GetAtRef(gScriptParams[1].iParam);
            a->m_autoPilot.m_TargetEntity = (CVehicle*)b;
            ((CEntity*)b)->RegisterReference((CEntity**)&a->m_autoPilot.m_TargetEntity);
            char kind = (char)a->m_autoPilot.m_nCarMission;
            if (kind != 0x39 && kind != 0x3a)
                a->m_autoPilot.m_nCarMission = 0x1f;
            return 0;
        }
        case 0x5f4: { // 0x496b65: car (handle) follows car, as 0x5f1; kind 0x20 unless 0x39 / 0x3a
            CollectParameters(2);
            CVehicle* a = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            CVehiclePoolSlot* b = gVehiclePool->GetAtRef(gScriptParams[1].iParam);
            a->m_autoPilot.m_TargetEntity = (CVehicle*)b;
            ((CEntity*)b)->RegisterReference((CEntity**)&a->m_autoPilot.m_TargetEntity);
            char kind = (char)a->m_autoPilot.m_nCarMission;
            if (kind != 0x39 && kind != 0x3a)
                a->m_autoPilot.m_nCarMission = 0x20;
            return 0;
        }
        case 0x5f5: { // task follow node route (ped, x, y, z, move state, time; -1 default, -2 none)
            CollectParameters(6);
            int ped = gScriptParams[0].iParam;
            float pos[3] = {gScriptParams[1].fParam, gScriptParams[2].fParam, gScriptParams[3].fParam};
            int ms = gScriptParams[4].iParam;
            int time = gScriptParams[5].iParam;
            if (time == -1)
                time = g_8bae24;
            else if (time == -2)
                time = -1;
            CTaskComplexFollowNodeRoute* t = new CTaskComplexFollowNodeRoute(ms, (CVector*)pos, 0.5f, 3.0f, 2.0f, 1, time, 1);
            GivePedScriptedTask(ped, t, command);
            return 0;
        }
        case 0x5f6:
        case 0x5f7:
        case 0x5f8:
        case 0x5f9:
        case 0x5fa:
        case 0x5fb: // (0x48d610)
        case 0x5fc:
        case 0x5fd:
        case 0x5fe:
        case 0x5ff:
        case 0x600:
        case 0x601:
            CharInAngledAreaCheckCommand(command);
            return 0;
        case 0x602: { // is char in taxi (vehicle model 0x1a4 or 0x1b6)
            CollectParameters(1);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            char r = 0;
            if ((ped->m_nPedFlags & 0x100) && ped->m_pVehicle) {
                short m = ped->m_pVehicle->m_modelIndex;
                if (m == 0x1a4 || m == 0x1b6)
                    r = 1;
            }
            UpdateCompareFlag(r);
            return 0;
        }
        case 0x603: { // task go to point any means (ped, x, y, z, move state, car (handle, negative: none))
            CollectParameters(6);
            int ped = gScriptParams[0].iParam;
            float pos[3] = {gScriptParams[1].fParam, gScriptParams[2].fParam, gScriptParams[3].fParam};
            int ms = gScriptParams[4].iParam;
            CVehiclePoolSlot* veh = 0;
            if (gScriptParams[5].iParam >= 0)
                veh = gVehiclePool->GetAtRef(gScriptParams[5].iParam);
            CTaskComplexGoToPointAnyMeans* t = new CTaskComplexGoToPointAnyMeans(ms, (CVector*)pos, veh, g_94882c_15, -1);
            GivePedScriptedTask(ped, t, command);
            return 0;
        }
        case 0x604: { // get heading from vector 2d (x, y) -> degrees 0..360
            CollectParameters(2);
            float a = (float)(GetATanOfXY(gScriptParams[0].fParam, gScriptParams[1].fParam) * 180.0 / PI);
            a = (float)(a - 90.0);
            while (a < 0.0f)
                a = (float)(a + 360.0);
            memcpy(gScriptParams, &a, sizeof(a));
            StoreParameters(1);
            return 0;
        }
        case 0x605: // task play anim
            PlayAnimScriptCommand(command);
            return 0;
        case 0x606: { // path nodes: a rectangle (x1, y1, x2, y2), each pair sorted, to 0x454930
            CollectParameters(4);
            float x0 = gScriptParams[0].fParam, y0 = gScriptParams[1].fParam;
            float x1 = gScriptParams[2].fParam, y1 = gScriptParams[3].fParam;
            if (x0 > x1) {
                temp = x0;
                x0 = x1;
                x1 = temp;
            }
            if (y0 > y1) {
                temp = y0;
                y0 = y1;
                y1 = temp;
            }
            gPaths.MakeRequestForNodesToBeLoaded(x0, x1, y0, y1);
            return 0;
        }
        case 0x607: // (0x451680)
            gPaths.ReleaseRequestedNodes();
            return 0;
        case 0x608:
        case 0x609:
            return 0;
        case 0x60a: { // create a decision maker from a name (index) -> handle
            CollectParameters(1);
            char dmName[256];
            int index = gScriptParams[0].iParam;
            Func_61cb80(index, dmName);
            int handle = PeekIntParam();
            GetActualScriptThingIndex(handle, 7); // result unused, as in the original
            int i = Func_6243d0(dmName, 0, (unsigned char)missionCleanup);
            gScriptParams[0].iParam = GetScriptThingHandle_488ad0(i, 7);
            StoreParameters(1);
            if (missionCleanup)
                MissionCleanUp.Add(gScriptParams[0].iParam, 9);
            return 0;
        }
        case 0x60b: { // set char decision maker (ped, decision maker or -1)
            CollectParameters(2);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            int dm = -1;
            if (gScriptParams[1].iParam != -1)
                dm = GetActualScriptThingIndex(gScriptParams[1].iParam, 7);
            ped->m_intelligence->SetPedDecisionMakerType(dm);
            return 0;
        }
        case 0x60c:
            return 0;
        case 0x60d: { // text draw edge (size, r, g, b, a) of the next text draw
            CollectParameters(5);
            CRGBA c;
            CopyScriptColor(c, CRGBA((unsigned char)gScriptParams[1].iParam, (unsigned char)gScriptParams[2].iParam,
                    (unsigned char)gScriptParams[3].iParam, (unsigned char)gScriptParams[4].iParam));
            // Store blue before green for the original instruction order.
            IntroTextLines[gScriptTextIndex].DropShadowColor[0] = (char)c.r;
            IntroTextLines[gScriptTextIndex].DropShadowColor[2] = (char)c.b;
            IntroTextLines[gScriptTextIndex].DropShadowColor[1] = (char)c.g;
            IntroTextLines[gScriptTextIndex].DropShadowColor[3] = (char)c.a;
            IntroTextLines[gScriptTextIndex].DropShadow = (char)gScriptParams[0].iParam;
            return 0;
        }
        case 0x60e: { // is playback going on for car
            CollectParameters(1);
            CVehicle* car = gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            result = false;
            if (IsPlaybackGoingOnForCar(car))
                result = true;
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x60f: { // ped (handle, -1: every mission ped): seeing and hearing range
            CollectParameters(2);
            int h = gScriptParams[0].iParam;
            float r = gScriptParams[1].fParam;
            if (h != -1) {
                CPed* ped = gPedPool->GetAtRef(h);
                ped->m_intelligence->SetSeeingRange(r);
                ped->m_intelligence->SetHearingRange(r);
                return 0;
            }
            for (CPtrNodeDouble* n = gListMovingEntityPtrs.first; n;) {
                CPed* e = (CPed*)n->item;
                n = n->next;
                if ((e->m_typeStatus & 7) == 3 && e->m_createdBy == 2) {
                    e->m_intelligence->SetSeeingRange(r);
                    e->m_intelligence->SetHearingRange(r);
                }
            }
            return 0;
        }
        case 0x610:
            return 0;
        case 0x611: { // condition: ped (handle) has the named anim playing
            CollectParameters(1);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            ReadTextLabel(name, 0x18);
            result = false;
            if (GetAnimAssociation_4e0780(ped->m_rwObject, name))
                result = true;
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x612: { // toggle bit 0 of the named animation
            CollectParameters(1);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            ReadTextLabel(name, 0x18);
            CAnimBlendAssociation* a = (CAnimBlendAssociation*)GetAnimAssociation_4e0780(ped->m_rwObject, name);
            CollectParameters(1);
            if (a) {
                if (gScriptParams[0].iParam)
                    a->flags |= 1;
                else
                    a->flags &= 0xfffe;
            }
            return 0;
        }
        case 0x613: { // ped (handle) named anim time (current time / total), 0 when not playing
            CollectParameters(1);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            ReadTextLabel(name, 0x18);
            CAnimBlendAssociation* a = (CAnimBlendAssociation*)GetAnimAssociation_4e0780(ped->m_rwObject, name);
            temp = 0.0f;
            if (a)
                temp = a->currentTime / a->hier->totalTime;
            memcpy(gScriptParams, &temp, sizeof(temp));
            StoreParameters(1);
            return 0;
        }
        case 0x614: { // set the named animation's current time
            CollectParameters(1);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            ReadTextLabel(name, 0x18);
            CAnimBlendAssociation* a = (CAnimBlendAssociation*)GetAnimAssociation_4e0780(ped->m_rwObject, name);
            CollectParameters(1);
            if (a)
                a->SetCurrentTime(a->hier->totalTime * gScriptParams[0].fParam);
            return 0;
        }
        case 0x615: { // open sequence task -> handle (-1 when none free)
            int handle = PeekIntParam();
            GetActualScriptThingIndex(handle, 4); // result unused, as in the original
            unsigned i = FindFreeSequence(missionCleanup);
            if (i <= 0x3f) {
                gSequenceInUse[i] = 1;
                gSequences[i].ClearTasks();
                gOpenSequence = i;
                gScriptParams[0].iParam = GetScriptThingHandle_488ad0(i, 4);
                if (missionCleanup)
                    MissionCleanUp.Add(gScriptParams[0].iParam, 8);
                StoreParameters(1);
            } else {
                gScriptParams[0].iParam = -1;
                StoreParameters(1);
            }
            return 0;
        }
        case 0x616: { // close sequence task (handle)
            CollectParameters(1);
            unsigned i = GetActualScriptThingIndex(gScriptParams[0].iParam, 4);
            if (i <= 0x3f) {
                gSequenceInUse[i] = 0;
                gOpenSequence = -1;
            }
            return 0;
        }
        case 0x617:
            return 0;
        case 0x618: { // perform sequence task (ped, sequence handle)
            CollectParameters(2);
            int ped = gScriptParams[0].iParam;
            unsigned i = GetActualScriptThingIndex(gScriptParams[1].iParam, 4);
            if (i <= 0x3f) {
                CTaskComplexUseSequence* t = new CTaskComplexUseSequence(i);
                GivePedScriptedTask(ped, ((void*)t), command);
            }
            return 0;
        }
        case 0x619: { // ped (handle) flag bit 0 of +0x1c
            CollectParameters(2);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam)
                ped->m_flags |= 1;
            else
                ped->m_flags &= ~1u;
            return 0;
        }
        case 0x61a: { // ped (handle) named anim total time (ms), 0 when not playing
            CollectParameters(1);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            ReadTextLabel(name, 0x18);
            CAnimBlendAssociation* a = (CAnimBlendAssociation*)GetAnimAssociation_4e0780(ped->m_rwObject, name);
            temp = 0.0f;
            if (a)
                temp = (float)(a->hier->totalTime * 1000.0);
            memcpy(gScriptParams, &temp, sizeof(temp));
            StoreParameters(1);
            return 0;
        }
        case 0x61b: { // clear sequence task (handle): freed now unless in use (then on completion)
            CollectParameters(1);
            int h = gScriptParams[0].iParam;
            unsigned i = GetActualScriptThingIndex(h, 4);
            if (i <= 0x3f) {
                CTaskComplexSequence* s = &gSequences[i];
                gSequenceInUse[i] = 0;
                if (!s->m_RefCnt) {
                    s->m_bFlushTasks = 0;
                    s->ClearTasks();
                } else {
                    s->m_bFlushTasks = 1;
                }
                ScriptSequenceTaskArray[i].m_bUsed = 0;
            }
            if (missionCleanup)
                MissionCleanUp.Remove(h, 8);
            return 0;
        }
        case 0x61c:
            return 0;
        case 0x61d: { // script effect (x, y, z, angle, angle, sequence) -> handle (-1 when none free)
            CollectParameters(6);
            int handle = PeekIntParam();
            GetActualScriptThingIndex(handle, 6); // result unused, as in the original
            unsigned fx = Func_729fb0(-1.0f);
            unsigned seq = GetActualScriptThingIndex(gScriptParams[5].iParam, 4);
            if (fx <= 0x3f && seq <= 0x3f) {
                CVector pos(gScriptParams[0].fParam, gScriptParams[1].fParam, gScriptParams[2].fParam);
                float a = (float)(gScriptParams[3].fParam * 3.1415927410125732 / 180.0);
                CVector d1;
                d1.x = -sinf(a);
                d1.y = cosf(a);
                d1.z = 0.0f;
                d1.Normalise();
                a = (float)(gScriptParams[4].fParam * 3.1415927410125732 / 180.0);
                CVector d2;
                d2.x = -sinf(a);
                d2.y = cosf(a);
                d2.z = 0.0f;
                d2.Normalise();
                char* r = ((char(*)[0x40])&gScriptAttractors)[fx];
                gScrIds[fx] = seq;
                memcpy(r, &pos, sizeof(pos));
                r[0xc] = 3;
                memcpy(r + 0x10, &d1, sizeof(d1));
                memcpy(r + 0x1c, &d1, sizeof(d1));
                memcpy(r + 0x28, &d2, sizeof(d2));
                r[0x34] = 7;
                gScriptParams[0].iParam = GetScriptThingHandle_488ad0(fx, 6);
                if (missionCleanup)
                    MissionCleanUp.Add(gScriptParams[0].iParam, 7);
                StoreParameters(1);
            } else {
                gScriptParams[0].iParam = -1;
                StoreParameters(1);
            }
            return 0;
        }
        case 0x61e: { // free type 6 script thing (handle); out of the mission cleanup
            CollectParameters(1);
            int h = gScriptParams[0].iParam;
            unsigned i = GetActualScriptThingIndex(h, 6);
            if (i <= 0x3f)
                g_cc6090[i] = 0;
            if (missionCleanup)
                MissionCleanUp.Remove(h, 7);
            return 0;
        }
        case 0x61f:
        case 0x620:
            return 0;
        case 0x621: { // create a char at a script effect (ped type, model, effect, task kind) -> handle (-1: no effect)
            CollectParameters(4);
            unsigned fx = GetActualScriptThingIndex(gScriptParams[2].iParam, 6);
            if (fx > 0x3f) {
                gScriptParams[0].iParam = -1;
                StoreParameters(1);
                return 0;
            }
            GetCorrectPedModelIndexForEmergencyServiceType(gScriptParams[0].iParam, &gScriptParams[1].iParam);
            CPed* ped;
            if (gScriptParams[0].iParam == 6) {
                ped = new CCopPed(gScriptParams[1].iParam);
            } else if (gScriptParams[0].iParam == 0x12 || gScriptParams[0].iParam == 0x13) {
                ped = new CEmergencyPed(gScriptParams[0].iParam, gScriptParams[1].iParam);
            } else {
                ped = new CCivilianPed(gScriptParams[0].iParam, gScriptParams[1].iParam);
            }
            ped->SetCharCreatedBy(2);
            ped->m_nPedFlags &= 0x7fffffff;
            char* fxRec = ((char(*)[0x40])&gScriptAttractors)[fx];
            Func_607180((C2dEffectAttractor*)fxRec, 0, ped, 0.01f);
            position = *(ped->m_matrix ? &ped->m_matrix->pos : ped->m_placement.GetPos());
            ClearSpaceForMissionEntity(&position, ped);
            if (missionCleanup)
                ped->m_flags |= 0x40000;
            WorldAdd(ped);
            // The explicit standard wander case has its own allocation in the jump table.
            switch (gScriptParams[3].iParam) {
                case 0x5de:
                    ped->m_intelligence->GetTaskManager()->SetTask(new CTaskComplexWanderStandard(4, (char)RandomRange(0, 8), 1), 4, 0);
                    break;
                case 0x5df: // no primary task
                    break;
                case 0x5e0:
                    ped->m_intelligence->GetTaskManager()->SetTask(new CTaskComplexWanderCriminal(4, (char)RandomRange(0, 8), 1), 4, 0);
                    break;
                case 0x5ba:
                    ped->m_intelligence->GetTaskManager()->SetTask(new CTaskSimpleStandStill(0, true, false, 8.0f), 4, 0);
                    break;
                default:
                    ped->m_intelligence->GetTaskManager()->SetTask(new CTaskComplexWanderStandard(4, (char)RandomRange(0, 8), 1), 4, 0);
                    break;
            }
            {
                CTaskComplexUseEffect* u = new CTaskComplexUseEffect((C2dEffectAttractor*)fxRec, 0);
                CEventScriptCommand ev(3, (CTask*)u, false);
                CEvent* e = ped->GetIntelligence()->GetEventGroup()->Add((CEvent*)&ev, false);
                int slot = GetScriptedTaskSlot();
                ms_scriptedTasks[slot].SetEvent((CEntity*)ped, command, e);
                gPedTypeCounts[0]++;
                gScriptParams[0].iParam = gPedPool->GetRef(ped);
                if (missionCleanup)
                    MissionCleanUp.Add(gScriptParams[0].iParam, 2);
            }
            StoreParameters(1);
            return 0;
        }
        case 0x622: { // task leave car (ped, vehicle)
            CollectParameters(2);
            int ped = gScriptParams[0].iParam;
            CVehiclePoolSlot* veh = gVehiclePool->GetAtRef(gScriptParams[1].iParam);
            CTaskComplexLeaveCar* t = new CTaskComplexLeaveCar((CVehicle*)veh, 0, 0, 0, 0);
            GivePedScriptedTask(ped, ((void*)t), command);
            return 0;
        }
        case 0x623: // increment int stat
            CollectParameters(2);
            IncrementStat((unsigned short)gScriptParams[0].iParam, (float)gScriptParams[1].iParam);
            DisplayStatUpdate(1, gScriptParams[0].iParam, (float)gScriptParams[1].iParam);
            return 0;
        case 0x624: // increment int stat (stat, value) with the HUD message
            CollectParameters(2);
            IncrementStat((unsigned short)gScriptParams[0].iParam, gScriptParams[1].fParam);
            DisplayStatUpdate(1, gScriptParams[0].iParam, gScriptParams[1].fParam);
            return 0;
        case 0x625: // decrement int stat
            CollectParameters(2);
            DecrementStat((unsigned short)gScriptParams[0].iParam, (float)gScriptParams[1].iParam);
            DisplayStatUpdate(0, gScriptParams[0].iParam, (float)gScriptParams[1].iParam);
            return 0;
        case 0x626: // decrement stat (stat, value) with the HUD message
            CollectParameters(2);
            DecrementStat((unsigned short)gScriptParams[0].iParam, gScriptParams[1].fParam);
            DisplayStatUpdate(0, gScriptParams[0].iParam, gScriptParams[1].fParam);
            return 0;
        case 0x627: // stat (0x572f40) by int
            CollectParameters(2);
            Func_572f40((unsigned short)gScriptParams[0].iParam, (float)gScriptParams[1].iParam);
            DisplayStatUpdate(1, gScriptParams[0].iParam, (float)gScriptParams[1].iParam);
            return 0;
        case 0x628: // stat (0x572f40) by float
            CollectParameters(2);
            Func_572f40((unsigned short)gScriptParams[0].iParam, gScriptParams[1].fParam);
            DisplayStatUpdate(1, gScriptParams[0].iParam, gScriptParams[1].fParam);
            return 0;
        case 0x629: // set int stat
            CollectParameters(2);
            SetStatValue((unsigned short)gScriptParams[0].iParam, (float)gScriptParams[1].iParam);
            DisplayStatUpdate(1, gScriptParams[0].iParam, (float)gScriptParams[1].iParam);
            return 0;
        case 0x62a: // set float stat
            CollectParameters(2);
            SetStatValue((unsigned short)gScriptParams[0].iParam, gScriptParams[1].fParam);
            DisplayStatUpdate(1, gScriptParams[0].iParam, gScriptParams[1].fParam);
            return 0;
        case 0x62b:
        case 0x62c:
        case 0x62d:
            return 0;
        case 0x62e: { // ped (handle) 0x625070 (param 1) -> value, 7 when -1
            CollectParameters(2);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            int task = gScriptParams[1].iParam;
            gScriptParams[0].iParam = GetScriptedTaskStatus(ped, task);
            if (gScriptParams[0].iParam == -1)
                gScriptParams[0].iParam = 7;
            StoreParameters(1);
            return 0;
        }
        case 0x62f: { // create a ped group (default task allocator type) -> handle
            CollectParameters(1);
            int type = gScriptParams[0].iParam;
            int handle = PeekIntParam();
            GetActualScriptThingIndex(handle, 8); // result unused, as in the original
            int g = AddPedGroup();
            gPedGroups[g].intel.SetDefaultTaskAllocatorType(type);
            gPedGroups[g].field_2d0 = 1;
            gScriptParams[0].iParam = GetScriptThingHandle_488ad0(g, 8);
            StoreParameters(1);
            if (missionCleanup)
                MissionCleanUp.Add(gScriptParams[0].iParam, 5);
            return 0;
        }
        case 0x630: { // ped (handle) leads a group (handle): it joins as its leader
            CollectParameters(2);
            unsigned g = GetActualScriptThingIndex(gScriptParams[0].iParam, 8);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[1].iParam);
            if (g <= 7) {
                if (!ped->IsPlayer()) {
                    CTaskComplexBeInGroup* t = new CTaskComplexBeInGroup(g, 1);
                    CEventScriptCommand ev(3, (CTask*)t, false);
                    ped->GetIntelligence()->GetEventGroup()->Add((CEvent*)&ev, false);
                }
                gPedGroups[g].membership.SetLeader(ped);
                gPedGroups[g].Process();
            }
            return 0;
        }
        case 0x631: { // ped (handle) joins a group (handle); the leader's car gets it as a passenger when it has a free seat
            CollectParameters(2);
            unsigned g = GetActualScriptThingIndex(gScriptParams[0].iParam, 8);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[1].iParam);
            if (g <= 7) {
                CTaskComplexBeInGroup* t = new CTaskComplexBeInGroup(g, 0);
                CEventScriptCommand ev(3, (CTask*)t, false);
                ped->GetIntelligence()->GetEventGroup()->Add((CEvent*)&ev, false);
                if (gPedGroups[g].membership.CountFollowers() >= 7) {
                    CPed* current = gPedGroups[g].membership.GetLeader();
                    if (current && gPedGroups[g].membership.GetLeader()->IsPlayer())
                        gPedGroups[g].membership.RemoveFollowers_616ce0(1);
                }
                gPedGroups[g].membership.AddFollower(ped);
                gPedGroups[g].Process();
                CPed* leader = gPedGroups[g].membership.GetLeader();
                if (leader) {
                    CVehicle* veh = 0;
                    if (leader->m_nPedFlags & 0x100)
                        veh = leader->m_pVehicle;
                    if (!veh) {
                        CTask* tk = leader->m_intelligence->FindTaskInAnySlot(0x2bd);
                        if (tk)
                            veh = ((CTaskComplexEnterCar*)tk)->m_Car;
                    }
                    if (veh) {
                        int seats = veh->m_nMaxPassengers;
                        for (int s = 0; s < seats; ++s) {
                            if (veh->m_passengers[s])
                                continue;
                            CEventLeaderEnteredCarAsDriver ev2(veh);
                            ev2.ComputeResponseTaskTypeForGroup(&gPedGroups[g]);
                            switch (ev2.field_e) {
                                case 0x5e8: {
                                    CTaskComplexEnterCarAsPassenger enter(veh, 0, true);
                                    gPedGroups[g].intel.SetScriptCommandTask(ped, &enter);
                                    if (!(ped->m_nThirdPedFlags & 0x2000000)) {
                                        ped->m_nThirdPedFlags |= 0x2000000;
                                        CTaskComplexSequence seq;
                                        CTaskSimpleCarDrive* d = new CTaskSimpleCarDrive(veh, 0, 1);
                                        seq.AddTask((CTask*)d);
                                        CTask* def = gPedGroups[g].intel.GetDefaultTask(ped);
                                        if (def)
                                            seq.AddTask(def->Clone());
                                        gPedGroups[g].intel.SetDefaultTask(ped, &seq);
                                    }
                                    break;
                                }
                                case 0x5e9: {
                                    CEventLeaderEnteredCarAsDriver* e = new CEventLeaderEnteredCarAsDriver(veh);
                                    CEventGroupEvent ge(leader, (CEvent*)e);
                                    gPedGroups[g].intel.AddEvent((CEvent*)&ge);
                                    break;
                                }
                            }
                            break;
                        }
                    }
                }
            }
            return 0;
        }
        case 0x632: { // remove group
            CollectParameters(1);
            int h = gScriptParams[0].iParam;
            int g = GetActualScriptThingIndex(h, 8);
            if ((unsigned)g <= 7) {
                if (gPedGroupActive[g]) {
                    CPed* current = gPedGroups[g].membership.GetLeader();
                    if (current && gPedGroups[g].membership.GetLeader()->IsPlayer()) {
                        RemoveAllFollowers(g);
                        return 0;
                    }
                }
                RemoveGroup(g);
            }
            if (missionCleanup)
                MissionCleanUp.Remove(h, 5);
            return 0;
        }
        case 0x633: { // task leave any car (ped)
            CollectParameters(1);
            int ped = gScriptParams[0].iParam;
            CTaskComplexLeaveAnyCar* t = new CTaskComplexLeaveAnyCar(0, 1, 0);
            GivePedScriptedTask(ped, t, command);
            return 0;
        }
        case 0x634: { // task kill char on foot
            CollectParameters(5);
            int ped = gScriptParams[0].iParam;
            CPed* target = gPedPool->GetAtRef(gScriptParams[1].iParam);
            CTaskComplexKillPedOnFoot* t = new CTaskComplexKillPedOnFoot(target, -1, gScriptParams[2].iParam, gScriptParams[3].iParam, gScriptParams[4].iParam, 1);
            GivePedScriptedTask(ped, t, command);
            return 0;
        }
        case 0x635: { // task gun control (ped, target ped, time)
            CollectParameters(3);
            int ped = gScriptParams[0].iParam;
            CPed* target = gPedPool->GetAtRef(gScriptParams[1].iParam);
            CTaskSimpleGunControl* t = new CTaskSimpleGunControl((CEntity*)target, (CVector*)0, (CVector*)0, (unsigned char)0, (short)1, gScriptParams[2].iParam);
            GivePedScriptedTask(ped, ((void*)t), command);
            return 0;
        }
        case 0x636: // 0x49827a: nine parameters, ignored
            CollectParameters(9);
            return 0;
        case 0x637: { // task go to point shooting (ped, x, y, z, move state, radius, radius, target ped)
            CollectParameters(8);
            int ped = gScriptParams[0].iParam;
            float r1 = gScriptParams[5].fParam, r2 = gScriptParams[6].fParam;
            CPed* target = gPedPool->GetAtRef(gScriptParams[7].iParam);
            position.x = gScriptParams[1].fParam;
            position.y = gScriptParams[2].fParam;
            position.z = gScriptParams[3].fParam;
            CTaskComplexGoToPointShooting* t = new CTaskComplexGoToPointShooting(gScriptParams[4].iParam, &position, target, CVector(0.0f, 0.0f, 0.0f), r1, r2);
            GivePedScriptedTask(ped, t, command);
            return 0;
        }
        case 0x638: { // task stay in same place (ped (handle, -1: the open sequence), on)
            CollectParameters(2);
            int h = gScriptParams[0].iParam;
            if (h != -1) {
                CPed* ped = gPedPool->GetAtRef(h);
                CTaskSimpleSetStayInSamePlace task(gScriptParams[1].iParam != 0);
                task.ProcessPed(ped);
                return 0;
            }
            CTaskSimpleSetStayInSamePlace* t = new CTaskSimpleSetStayInSamePlace(gScriptParams[1].iParam != 0);
            gSequences[gOpenSequence].AddTask((CTask*)t);
            return 0;
        }
        case 0x639: { // task turn char to face char (ped, target)
            CollectParameters(2);
            int ped = gScriptParams[0].iParam;
            CPed* target = gPedPool->GetAtRef(gScriptParams[1].iParam);
            CTaskComplexTurnToFaceEntityOrCoord* t = new CTaskComplexTurnToFaceEntityOrCoord((CEntity*)target, 0.5f, 0.2f);
            GivePedScriptedTask(ped, t, command);
            return 0;
        }
    }
    return -1;
}

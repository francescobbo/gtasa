#include "ScriptParam.h"
#include "Checkpoint.h"
#include "ColModel.h"
#include "Maths.h"
#include "Pad.h"
#include "Darkel.h"
#include "Object.h"
#include "DataGlobals.h"
#include "RdataConsts.h"
#include "Vehicle.h"
#include "Automobile.h"
#include "Plane.h"
#include "Physical.h"
#include "RunningScript.h"
#include "Pools.h"
#include "Clothes.h"
#include "PlayerInfo.h"
#include "TheScriptsData.h"
#include "DecisionMakers.h"
#include "StreamedScripts.h"
#include "MissionCleanup.h"
#include "AnimAssoc.h"
#include "Fx.h"
#include "FireMgr.h"
#include "Ped.h"
#include "PlayerPed.h"
#include "Vector.h"
#include "PedGroup.h"
#include "RGBA.h"
#include "Box.h"
#include "EventGroup.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "PatrolRoute.h"
#include "Vector2D.h"
#include "EntryExit.h"
#include <string.h>
#include <stdlib.h>
// Script commands 2000-2099 (CRunningScript::ProcessCommands2000To2099 at 0x477b70). Boundary: the dispatcher is one
// function; the object boundary is unproven.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include <math.h>
#include "BaseModelInfo.h"
#include "Brains.h"
#include "Camera.h"
#include "CameraFieldAccessors.h"
#include "InteriorMgr.h"
#include "events/EventClasses.h"
#include "TaskManager.h"
#include "Text.h"
#include "PedIntelligence.h"
#include <new>
#include "tasks/TaskComplexClasses.h"
#include "PathFind.h"
#include "OnscreenTimer.h"
#include "ScriptModelList.h"
#include "DataGlobalsC.h"
#include "ZoneInfo.h"
#include "ScriptConnectLodsObject.h"
#include "Task.h"
#include "World.h"
#include "events/EventGlobalGroup.h"
#include "TheZones.h"
// the first record (type byte +2, model +0xc, chance in percent +0xe) of the entity's type and model wins a
// percent roll and starts (0x4724f0); peds with flags 0x800000 / 0x1000000 of +0x474 (objects with 0x300000
// of +0x140) are skipped
// Script commands 2000-2099 (CRunningScript::ProcessCommands2000To2099 at 0x477b70).
// Boundary: the dispatcher is one function; the object boundary is unproven.
extern unsigned short gModel; // 0x93fff8 (defined in StreamedScripts.cpp)

extern CStreamedScripts gStreamedScripts;    // 0xabf4d0
extern int g_c3099c;                         // 0xc3099c
int GetNavZoneIndexByName(const char* name, int type); // 0x586840 zone index by name
unsigned HashKeyUpper(const char* s);        // 0x54d090
void Func_4a15a0(int id);                    // 0x4a15a0
void Func_4a0db0();                          // 0x4a0db0
void Func_53b1c0(int param_1);               // 0x53b1c0
void Func_45e6d0(int param_1);               // 0x45e6d0 (unit_458e20.cpp)
extern unsigned char gClockMonth;            // 0xbfd4c9
extern unsigned char gClockDay;              // 0xbfd4c8
int GetActualScriptThingIndex(int handle, unsigned char type);        // 0x488d00
void* GetAnimAssociation_4e0780(RwObject* clump, const char* name); // 0x4e0780 the clump's anim association of that name
bool Func_4e0670(RwObject* clump);                                  // 0x4e0670
void WorldRemove(class CEntity* e);                                  // 0x57c480
void WorldAdd(class CEntity* e);                                     // 0x57c410
static CCutsceneObject* ObjAtHandle_836(int h) {
    return gObjectPool->GetAtRef(h);
}
void Func_578940(char a0); // 0x578940
// commands 2100-2199; written lazily: a command not written yet stops at its original case label
struct CZone* FindSmallestZone(float* pos, char skipFlagged);                                                   // 0x585d70
bool Draft_431b00(int modelIndex, CVector pos);                                                                // 0x431b00
void StartPlaybackRecordedCar(CVehicle* veh, int path, int a, int b);                                             // 0x45ef80
int FindNearestEntryExit(const float* pos, float r, int area);                                             // 0x441ff0
CEntryExit* Func_4419a0(int a0);                                                                                      // 0x4419a0
void FindObjectsInRange_57dc80(CVector*, float, bool, short*, short, CEntity**, bool, bool, bool, bool, bool); // 0x57dc80
extern float g_abbe1c;                                                                                    // 0xabbe1c
extern float g_abbe18;                                                                                    // 0xabbe18
void CreateBirds_72a1f0(CVector p, CVector target, int n, int type, bool checkLine);                           // 0x72a1f0
void Func_449450(unsigned char param_1);                                                                             // 0x449450
int Func_446930();                                                                                             // 0x446930
int SetEntityBlip(int type, int entity, int unused, int display, const char* unusedName);                     // 0x5a0b70
void ChangeBlipScale(int handle, int scale);                                                                  // 0x5a0ea0
int GetActualBlipArrayIndex(int handle);                                                                                   // 0x59f940 blip index of a handle, -1 when stale
void SetCarCoordinates(CVehicle* veh, float x, float y, float z, int a5, char a6);                                     // 0x4367a0
float FindGroundZFor2DCoord(float x, float y);                                                                 // 0x5829f0
static inline float PF_s0(int i) { return gScriptParams[i].fParam; }
extern int gOpenSequence; // 0x946bb8 (defined in StreamedScripts.cpp)
// declarations of the 2100-2199 region of the original object (used by the 2000 dispatcher)
extern unsigned char gClockDayOfWeek;                       // 0xbfd4c3
void Func_5a10a0(int handle, char on);                      // 0x5a10a0
int GetActualScriptThingIndex(int handle, unsigned char type);    // 0x488d00
int GetScriptThingHandle_488ad0(int index, unsigned char type);    // 0x488ad0
CDecisionMakers* GetDecisionMakers();                       // 0x46d320
void SetEntryExitFlag4000ByName(const char* name, char on); // 0x4425a0
int Func_4a2f50(CBox* a, CBox* b, CVector* c, int d); // 0x4a2f50
extern unsigned short gScriptTextIndex;               // 0xabc4d8 (current script text line)
extern float gHydraulics_6ce[4][10]; // 0xcb9230 (Entity/Vehicle/AutomobileHydraulics.cpp; +0x18..+0x24: the four values of script 0x7f5)
extern int gChainControl;                                                    // 0xc09ad8
extern char g_94bd45;                                                        // 0x94bd45
extern char g_abbe20;                                                        // 0xabbe20
int CGameLogic_IsCoopGameGoingOn();                                                           // 0x444000
CVector* Multiply3x3_MV(CVector* out, void* m, CVector* v);                  // 0x5b3260 rotation only
float FindGroundZFor2DCoord(float x, float y);                               // 0x5829f0
void MarkPlaybackArea(CVector pos, float radius, CPhysical* vehicle, bool onlyVehicles); // 0x706960 (Train.cpp)
void ClearSpaceForMissionEntity_48bfe0(const CVector* pos, CEntity* e);     // 0x48bfe0
extern float gTimeStep;                                                      // 0xc0fd50
float GroundZ(float x, float y, float z, bool* found, CEntity** hit); // 0x582a50
bool HasModelCdSize(int model);                              // 0x407a10 (Streaming.cpp)
void Func_746ac0(float x0, float x1, float y0, float y1); // 0x746ac0 (cdecl, sorted box)
unsigned int Func_625390(int a, int b);                      // 0x625390
int GetPedTypeBit(int pedType);                             // 0x6251d0 the ped type's bit
void Func_74ed20(int id, CVector* p);                        // 0x74ed20
void Func_41d800(CVehicle* a, CVehicle* b, float f);         // 0x41d800
extern CText gText;         // 0x949960
extern float g_9408b8[6]; // 0x9408b8 a box: maximum x, y, z, then minimum x, y, z (owner: World.cpp, by the .data order)
bool IsBoatModel(int id);  // 0x4cfad0 (Models/ModelInfoClasses.cpp)
bool IsVehicleClass4_4cfbd0(int id);  // 0x4cfbd0 (bike model)
bool IsVehicleClass3_4cfb90(int id);  // 0x4cfb90 (heli model)
extern CPatrolRoute gScriptPatrolRoute; // 0xca6508
void SetObjectLod(int a, int b); // defined in StreamedScripts.cpp
void AddObjectPair_4761a0(CObject* a, CObject* b); // defined in StreamedScripts.cpp
static int VehHandle_478(CVehicle* v) {
    int i = (int)((CVehiclePoolSlot*)v - gVehiclePool->objects);
    return (i << 8) + gVehiclePool->GetFlagsByte(i);
}
// 0x477b70
char CRunningScript::ProcessCommands2000To2099(int command) {
    static const unsigned kCases_477b70[100] = {
        // original case label of commands 2000.. (default 0x479c0c)
        0x477bac,
        0x477bc1,
        0x477bc1,
        0x477bd6,
        0x477bc1,
        0x477c3a,
        0x477db9,
        0x477df4,
        0x479c0c,
        0x479c0c,
        0x477e3d,
        0x477f27,
        0x477bc1,
        0x47800c,
        0x478048,
        0x4780a5,
        0x478147,
        0x47817c,
        0x477bc1,
        0x477bc1,
        0x478250,
        0x4782d4,
        0x478368,
        0x4783fd,
        0x4784cd,
        0x477bc1,
        0x477bc1,
        0x477bc1,
        0x477bc1,
        0x477bc1,
        0x478521,
        0x47857c,
        0x4785b1,
        0x4786f9,
        0x478753,
        0x4787ad,
        0x477bc1,
        0x47881f,
        0x4788b9,
        0x47891d,
        0x478980,
        0x4789c4,
        0x4789d3,
        0x4789e9,
        0x478a2e,
        0x478b22,
        0x478b58,
        0x478bf4,
        0x478c3d,
        0x478c5e,
        0x479c0c,
        0x478c76,
        0x478cbe,
        0x477bc1,
        0x478f06,
        0x477bc1,
        0x477bc1,
        0x477bc1,
        0x478f23,
        0x478f7b,
        0x477bc1,
        0x477bc1,
        0x478f90,
        0x477bc1,
        0x478fbd,
        0x47909d,
        0x47914a,
        0x477bc1,
        0x479157,
        0x479310,
        0x4794ce,
        0x479510,
        0x47958a,
        0x479611,
        0x479683,
        0x477bc1,
        0x4796af,
        0x479739,
        0x47977c,
        0x4797af,
        0x4797e3,
        0x477bc1,
        0x479817,
        0x47984b,
        0x477bc1,
        0x47996d,
        0x4799be,
        0x4799dc,
        0x479a26,
        0x479a40,
        0x479aee,
        0x479c0c,
        0x479c0c,
        0x479c0c,
        0x479c0c,
        0x479c0c,
        0x479b35,
        0x479bad,
        0x477bc1,
        0x479bbb,
    };
    switch (command) {
        case 0x7ff: { // vehicle (handle): param 1 set -> 0x71d740 else 0x719ba0, with the model at 0x93fff8
            CollectParameters(2);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam)
                v->Func_71d740(gModel);
            else
                v->Func_719ba0(gModel);
            return 0;
        }
        case 0x801: // the active camera's int at +0xb4
            memcpy(&gScriptParams[0].iParam, &gCamera.m_cams[gCamera.m_nActiveCam].m_fFOV, sizeof(int)); // the fov bits
            StoreParameters(1);
            return 0;
        case 0x804: { // ped (handle) task: go to a point and stand still, then slide to it playing a named anim
            CollectParameters(6);
            CVector pos = CVector(PF_s0(1), PF_s0(2), PF_s0(3));
            int ped = gScriptParams[0].iParam;
            float heading = (float)(PF_s0(4) * PI / 180.0);
            float speed = PF_s0(5);
            if (speed < 0.0f)
                speed = 0.1f;
            char anim[0x18];
            ReadTextLabel(anim, 0x18);
            char block[0x10];
            ReadTextLabel(block, 0x10);
            CollectParameters(6);
            float blend = PF_s0(0);
            int time = gScriptParams[5].iParam;
            int flags = 0x10;
            if (gScriptParams[1].iParam || time > 0)
                flags = 0x12;
            if (gScriptParams[2].iParam)
                flags |= 0x40;
            if (gScriptParams[3].iParam)
                flags |= 0x80;
            if (gScriptParams[4].iParam == 0)
                flags |= 8;
            bool seq = gOpenSequence >= 0;
            CTaskComplexSequence* s = new CTaskComplexSequence();
            s->AddTask(new CTaskComplexGoToPointAndStandStill(4, &pos, 0.5f, 2.0f, 0, 0));
            s->AddTask(new CTaskSimpleSlideToCoord(&pos, heading, speed, anim, block, flags, blend, seq, time > 0 ? time : -1));
            GivePedScriptedTask(ped, s, command);
            return 0;
        }
        case 0x810: { // 3d box (x0, y0, z0, x1, y1, z1) sorted per axis -> 0x455060; its vector is returned
            CollectParameters(6);
            float x0 = PF_s0(0), y0 = PF_s0(1), z0 = PF_s0(2), x1 = PF_s0(3), y1 = PF_s0(4), z1 = PF_s0(5);
            if (x1 < x0) {
                float t = x0;
                x0 = x1;
                x1 = t;
            }
            if (y1 < y0) {
                float t = y0;
                y0 = y1;
                y1 = t;
            }
            if (z1 < z0) {
                float t = z0;
                z0 = z1;
                z1 = t;
            }
            CVector out;
            CVector r = *gPaths.Func_455060(&out, x0, x1, y0, y1, z0, z1);
            gScriptParams[0].fParam = r.x;
            gScriptParams[1].fParam = r.y;
            gScriptParams[2].fParam = r.z;
            StoreParameters(3);
            return 0;
        }
        case 0x816: // ped (handle) flag 0x400000 of +0x46c = param 1
            CollectParameters(2);
            if (gScriptParams[1].iParam)
                (gPedPool->GetAtRef(gScriptParams[0].iParam))->m_nPedFlags |= 0x400000;
            else
                (gPedPool->GetAtRef(gScriptParams[0].iParam))->m_nPedFlags &= 0xffbfffff;
            return 0;
        case 0x817: { // ped (handle) task: follow the patrol route 0xca6508 (move state, mode)
            CollectParameters(3);
            int ped = gScriptParams[0].iParam;
            CTask* t = new CTaskComplexFollowPatrolRoute(gScriptParams[1].iParam, &gScriptPatrolRoute, gScriptParams[2].iParam, 0.5f, 5.0f);
            GivePedScriptedTask(ped, t, command);
            return 0;
        }
        case 0x81e: { // condition: model is a boat (0x4cfad0)
            CollectParameters(1);
            bool r = false;
            if (IsBoatModel(gScriptParams[0].iParam))
                r = true;
            UpdateCompareFlag(r);
            return 0;
        }
        case 0x81f: { // condition: model is a bike (0x4cfbd0)
            CollectParameters(1);
            bool r = false;
            if (IsVehicleClass4_4cfbd0(gScriptParams[0].iParam))
                r = true;
            UpdateCompareFlag(r);
            return 0;
        }
        case 0x820: { // condition: model is a heli (0x4cfb90)
            CollectParameters(1);
            bool r = false;
            if (IsVehicleClass3_4cfb90(gScriptParams[0].iParam))
                r = true;
            UpdateCompareFlag(r);
            return 0;
        }
        case 0x822: // byte 0xbfc48d = !param 0 (and 0xbfc4fc = 2 when it is set)
            CollectParameters(1);
            if (gScriptParams[0].iParam) {
                gCamera.field_45 = 0;
            } else {
                gCamera.field_45 = 1;
                gCamera.m_nCarZoom = 2;
            }
            return 0;
        case 0x823: { // two peds (handles), a float and an int: each gets a partner greet task aimed at the other
            CollectParameters(4);
            CPed* a = (gPedPool->GetAtRef(gScriptParams[0].iParam));
            CPed* b = (gPedPool->GetAtRef(gScriptParams[1].iParam));
            float f = PF_s0(2);
            CVector zero = CVector(0.0f, 0.0f, 0.0f);
            CTask* t = new CTaskComplexPartnerGreet("COMMAND_TASK_GREET_PARTNER", b, true, f, gScriptParams[3].iParam, zero);
            GivePedScriptedTask(gScriptParams[0].iParam, t, command);
            t = new CTaskComplexPartnerGreet("COMMAND_TASK_GREET_PARTNER", a, false, f, gScriptParams[3].iParam, zero);
            GivePedScriptedTask(gScriptParams[1].iParam, t, command);
            return 0;
        }
        case 0x825: { // vehicle (handle): by its type (+0x594) 3: float +0x84c = 0.22, 4: float +0x9c4 = 0.18
            CollectParameters(1);
            CVehicle* v = (CVehicle*)(gVehiclePool->GetAtRef(gScriptParams[0].iParam));
            int type = v->m_nVehicleSubType;
            if (type == 3)
                ((CAutomobile*)v)->m_wheelSpeed[1] = 0.22f; // CHeli rotor speed (gta-reversed m_fHeliRotorSpeed)
            else if (type == 4)
                ((CPlane*)v)->m_fPropSpeed = 0.18f;
            return 0;
        }
        case 0x828: // int 0xbffbb0 = param 0
            CollectParameters(1);
            gFireManager.field_960 = gScriptParams[0].iParam;
            return 0;
        case 0x82a: // pad (param 0) byte +0x11a = !param 1
            CollectParameters(2);
            if (gScriptParams[1].iParam)
                CPad::GetPad(gScriptParams[0].iParam)->m_bDisablePlayerDuck = false;
            else
                CPad::GetPad(gScriptParams[0].iParam)->m_bDisablePlayerDuck = true;
            return 0;
        case 0x830: // six floats stored at 0x9408b8: params 3..5, then params 0..2
            CollectParameters(6);
            g_9408b8[0] = PF_s0(3);
            g_9408b8[1] = PF_s0(4);
            g_9408b8[2] = PF_s0(5);
            g_9408b8[3] = PF_s0(0);
            g_9408b8[4] = PF_s0(1);
            g_9408b8[5] = PF_s0(2);
            return 0;
        case 0x833: { // condition: object (handle) has flag 0x1000 of +0x140 (cleared by this)
            CollectParameters(1);
            CObject* o = (CObject*)(gObjectPool->GetAtRef(gScriptParams[0].iParam));
            bool r = false;
            if (o) {
                unsigned f = o->m_objectFlags;
                if (f & 0x1000) {
                    r = true;
                    o->m_objectFlags = f & 0xffffefff;
                }
            }
            UpdateCompareFlag(r);
            return 0;
        }
        case 0x7da: { // vehicle (handle): turn speed += (x, y, z) / 50 rotated by its matrix
            CollectParameters(4);
            CVehicle* v = (CVehicle*)(gVehiclePool->GetAtRef(gScriptParams[0].iParam));
            float* ts = &v->m_vecTurnSpeed.x;
            CVector old = CVector(ts[0], ts[1], ts[2]);
            CVector in = CVector((float)(PF_s0(1) / 50.0), (float)(PF_s0(2) / 50.0), (float)(PF_s0(3) / 50.0));
            CVector t;
            CVector* r = Multiply3x3_MV(&t, v->m_matrix, &in);
            old.x += r->x;
            old.y += r->y;
            old.z += r->z;
            if (v->m_flagBits.bit2) {
                v->SetIsStatic(0); // the virtual at slot 4 (0x10), CEntity::SetIsStatic (0x403e20)
                ((CPhysical*)v)->AddToMovingList();
            }
            ts[0] = old.x;
            ts[1] = old.y;
            ts[2] = old.z;
            return 0;
        }
        case 0x7db: { // vehicle (handle): (x, y, z) * time step rotated by its matrix, applied by 0x45f520 / 50
            CollectParameters(4);
            CVehicle* v = (CVehicle*)(gVehiclePool->GetAtRef(gScriptParams[0].iParam));
            CVector in = CVector(gTimeStep * PF_s0(1), gTimeStep * PF_s0(2), gTimeStep * PF_s0(3));
            CVector t;
            CVector* r = Multiply3x3_MV(&t, v->m_matrix, &in);
            CVector p = *r;
            if (v->m_flagBits.bit2) {
                v->SetIsStatic(0); // the virtual at slot 4 (0x10), CEntity::SetIsStatic (0x403e20)
                ((CPhysical*)v)->AddToMovingList();
            }
            ((CPhysical*)v)->SetTurnSpeed((float)(p.x / 50.0), (float)(p.y / 50.0), (float)(p.z / 50.0));
            return 0;
        }
        case 0x7dd: // ped (handle) byte +0x719 = param 1
            CollectParameters(2);
            (gPedPool->GetAtRef(gScriptParams[0].iParam))->m_nWeaponShootingRate = (char)gScriptParams[1].iParam;
            return 0;
        case 0x7de: { // condition: 0x407a10 of a model (negative: a used object)
            CollectParameters(1);
            int m = gScriptParams[0].iParam;
            if (m < 0)
                m = gUsedObjects[-m].nModelIndex;
            bool r = false;
            if (HasModelCdSize(m))
                r = true;
            UpdateCompareFlag(r);
            return 0;
        }
        case 0x7df: { // 2d box x0, y0, x1, y1 sorted per axis -> 0x746ac0 (min x, max x, min y, max y)
            CollectParameters(4);
            float a = PF_s0(0), b = PF_s0(1), c = PF_s0(2), d = PF_s0(3);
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
            Func_746ac0(a, c, b, d);
            return 0;
        }
        case 0x7e1: { // ped (handle, -1: the open sequence) task: its swim task's position (0x61d410) set, else a new 0x6b5690 task
            CollectParameters(4);
            CVector pos = CVector(PF_s0(1), PF_s0(2), PF_s0(3));
            int handle = gScriptParams[0].iParam;
            if (handle != -1) {
                CPed* ped = (gPedPool->GetAtRef(handle));
                if (ped) {
                    CPedIntelligence* intel = ped->m_intelligence;
                    if (intel->GetTaskSwim()) {
                        CTaskSimpleSwim* tp = (CTaskSimpleSwim*)(ped->m_intelligence)->GetTaskSwim();
                        tp->field_14 = pos.x;
                        tp->field_18 = pos.y;
                        tp->field_1c = pos.z;
                        return 0;
                    }
                }
            }
            CTask* t = new CTaskSimpleSwim(&pos, 0);
            GivePedScriptedTask(handle, t, command);
            return 0;
        }
        case 0x7e7: { // ped (handle) task: drive to a point route in a vehicle (handle, -1 none) (params 2.. 5)
            CollectParameters(6);
            int ped = gScriptParams[0].iParam;
            CVehicle* veh = 0;
            if (gScriptParams[1].iParam >= 0)
                veh = gVehiclePool->GetAtRef(gScriptParams[1].iParam);
            float speed = PF_s0(2);
            int p3 = gScriptParams[3].iParam;
            int mode = gScriptParams[4].iParam;
            if (mode == 0)
                mode = -1;
            else if (mode == 1)
                mode = 0x19f;
            int p5 = gScriptParams[5].iParam;
            CTask* t = new CTaskComplexDrivePointRoute(veh, &gRoute_ca64a0_s0, speed, p3, mode, -1.0f, p5);
            GivePedScriptedTask(ped, t, command);
            return 0;
        }
        case 0x7e8: { // condition: 0x625390 (params 0, 1) and the bit of ped type (param 2)
            CollectParameters(3);
            unsigned a = Func_625390(gScriptParams[0].iParam, gScriptParams[1].iParam);
            int b = GetPedTypeBit(gScriptParams[2].iParam);
            UpdateCompareFlag((a & b) != 0);
            return 0;
        }
        case 0x7ee: { // vehicle (handle) bit 0 of byte +0x42d = param 1
            CollectParameters(2);
            CVehicle* v = (CVehicle*)(gVehiclePool->GetAtRef(gScriptParams[0].iParam));
            if (gScriptParams[1].iParam)
                v->m_vehicleLowerFlagBytes[1] |= 1;
            else
                v->m_vehicleLowerFlagBytes[1] &= 0xfe;
            return 0;
        }
        case 0x7ef: { // (x, y, z) -> 0x585c80
            CollectParameters(3);
            CVector pos = CVector(PF_s0(0), PF_s0(1), PF_s0(2));
            gScriptParams[0].iParam = GetLevelFromPosition_585c80(&pos.x);
            StoreParameters(1);
            return 0;
        }
        case 0x7f0: { // condition: an object of model (negative: a used object) with bit 0x400 of +0x140 within a
                      // radius of (x, y, z; ground when z <= -100)
            CollectParameters(5);
            CVector pos = CVector(PF_s0(0), PF_s0(1), PF_s0(2));
            if (pos.z <= -100.0)
                pos.z = FindGroundZFor2DCoord(pos.x, pos.y);
            float radius = PF_s0(3);
            int model = gScriptParams[4].iParam;
            if (model < 0)
                model = gUsedObjects[-model].nModelIndex;
            bool found = false;
            int n = gObjectPool->size;
            while (n && !found) {
                CCutsceneObject* o = gObjectPool->GetAt(--n);
                if (o && (o->m_objectFlags & 0x400) && o->m_modelIndex == model) {
                    CMatrixLink* m = o->m_matrix;
                    float* op = m ? &m->pos.x : &o->m_placement.x;
                    CVector d = CVector(pos.x - op[0], pos.y - op[1], pos.z - op[2]);
                    if (!(radius < d.Magnitude()))
                        found = true;
                }
            }
            UpdateCompareFlag(found);
            return 0;
        }
        case 0x7f1:   // condition: player (index) ped flagged 0x100 in a vehicle of kind 2 with +0x104 of its record non-zero
        case 0x7f2: { // same with +0x10c
            CollectParameters(1);
            CPlayerInfo* rec = &gPlayerInfos[gScriptParams[0].iParam];
            CPlayerPed* ped = rec->m_ped;
            bool r = false;
            if (ped->m_nPedFlags & 0x100) {
                if ((ped->m_pVehicle)->Func_70b040() == 2 &&
                    (command == 0x7f1 ? rec->field_104 : rec->field_10c) > 0)
                    r = true;
            }
            UpdateCompareFlag(r);
            return 0;
        }
        case 0x7f3: { // script thing (handle, type 3) -> its object's +4 and a position, 0x74ed20
            CollectParameters(4);
            CVector pos = CVector(PF_s0(1), PF_s0(2), PF_s0(3));
            int i = GetActualScriptThingIndex(gScriptParams[0].iParam, 3);
            if (i < 0)
                return 0;
            CCheckpoint* o = gScrN[i].m_Checkpoint; // 0xabba04: the +4 field of gScrN (tScriptCheckpoint, 0xabba00)
            if (!o)
                return 0;
            Func_74ed20(o->m_ID, &pos);
            return 0;
        }
        case 0x7f8: { // vehicle (handle) vehicle (handle) float: 0x41d800
            CollectParameters(3);
            float f = PF_s0(2);
            CVehicle* b = (CVehicle*)(gVehiclePool->GetAtRef(gScriptParams[1].iParam));
            CVehicle* a = (CVehicle*)(gVehiclePool->GetAtRef(gScriptParams[0].iParam));
            Func_41d800(a, b, f);
            return 0;
        }
        case 0x7fc: { // script text line: (x float, y), a text key (8) copied, then number (float) rounded and
                      // its fraction scaled by 10^digits
            CollectParameters(2);
            char key[8];
            ReadTextLabel(key, 8);
            gText.Get(key);
            tScriptText* line = &IntroTextLines[gScriptTextIndex];
            line->Pos[0] = gScriptParams[0].fParam;
            line->Pos[1] = gScriptParams[1].fParam;
            CollectParameters(2);
            float f = PF_s0(0);
            int whole = (int)f;
            float pw = (float)pow(10.0, (double)(float)gScriptParams[1].iParam);
            unsigned short idx = gScriptTextIndex;
            strncpy(line->GXTKey, key, 8);
            line->NumberToInsert1 = whole;
            float frac = f - whole;
            line->NumberToInsert2 = (int)(frac * pw);
            gScriptTextIndex = idx + 1;
            return 0;
        }
        case 0x7fe: { // ped (handle) byte +0x72d = param 1 (reset +0x72e when changed), then +0x72e from param 2 (1: clear,
                      // 2..5: set bit 0..3, 6: all four)
            CollectParameters(3);
            CPed* p = (gPedPool->GetAtRef(gScriptParams[0].iParam));
            if ((unsigned char)p->m_nFightingStyle != gScriptParams[1].iParam) {
                p->m_nFightingStyle = (char)gScriptParams[1].iParam;
                p->m_nAllowedAttackMoves = 0;
            }
            switch (gScriptParams[2].iParam) {
                case 1: p->m_nAllowedAttackMoves = 0; break;
                case 2: p->m_nAllowedAttackMoves |= 1; break;
                case 3: p->m_nAllowedAttackMoves |= 2; break;
                case 4: p->m_nAllowedAttackMoves |= 4; break;
                case 5: p->m_nAllowedAttackMoves |= 8; break;
                case 6: p->m_nAllowedAttackMoves |= 0xf; break;
            }
            return 0;
        }
        case 0x7d5: { // vehicle (handle): impulse (params 1..3) at offset (4..6) from its centre of mass, scaled by
                      // 1 / (1 / mass + |r x dir|^2 / turn mass)
            CollectParameters(7);
            CVehicle* v = (CVehicle*)(gVehiclePool->GetAtRef(gScriptParams[0].iParam));
            CVector f = CVector(gScriptParams[1].fParam, gScriptParams[2].fParam, gScriptParams[3].fParam);
            CVector off = CVector(gScriptParams[4].fParam, gScriptParams[5].fParam, gScriptParams[6].fParam);
            CVector t;
            CVector* c = Multiply3x3_MV(&t, v->m_matrix, &v->m_vecCentreOfMass);
            off.x += c->x;
            off.y = c->y + off.y;
            off.z = c->z + off.z;
            CVector dir = f;
            dir.Normalise();
            CVector t2;
            c = Multiply3x3_MV(&t2, v->m_matrix, &v->m_vecCentreOfMass);
            CVector r = CVector(off.x - c->x, off.y - c->y, off.z - c->z);
            CVector cr;
            float m = (cr = CrossProduct(r, dir)).MagnitudeSqr() / v->m_turnMass;
            float k = 1.0f / (m + 1.0f / v->m_mass);
            CVector imp = CVector(k * f.x, k * f.y, k * f.z);
            ((CPhysical*)v)->ApplyForce(imp, off, true);
            return 0;
        }
        case 0x815: { // object (handle) moved towards (x, y, z; ground when z <= -100) at a speed reaching it this
                      // step (each component within -1..1), then placed there with the space cleared
            CollectParameters(4);
            CObject* o = (CObject*)(gObjectPool->GetAtRef(gScriptParams[0].iParam));
            CVector p = CVector(gScriptParams[1].fParam, gScriptParams[2].fParam, gScriptParams[3].fParam);
            if (p.z <= -100.0)
                p.z = FindGroundZFor2DCoord(p.x, p.y);
            CVector* cur = o->m_matrix ? &o->m_matrix->pos : o->m_placement.GetPos();
            CVector d = CVector(p.x - cur->x, p.y - cur->y, p.z - cur->z);
            CVector s = d / gTimeStep;
            float* sp = &o->m_vecMoveSpeed.x;
            sp[0] = s.x;
            sp[1] = s.y;
            sp[2] = s.z;
            for (int i = 0; i < 3; i++) {
                if (sp[i] < -1.0f)
                    sp[i] = -1.0f;
                if (1.0f < sp[i])
                    sp[i] = 1.0f;
            }
            MarkPlaybackArea(p, 25.0f, (CPhysical*)o, 0);
            o->Teleport(p, 0); // the virtual at slot 14 (0x38), CObject::Teleport (0x5b88f0)
            ClearSpaceForMissionEntity_48bfe0(&p, (CEntity*)o);
            return 0;
        }
        case 0x7e6: { // new group decision maker (type 7) copied from one (or -1) -> handle; cleanup registers it
            CollectParameters(1);
            int from = -1;
            if (gScriptParams[0].iParam != -1)
                from = GetActualScriptThingIndex(gScriptParams[0].iParam, 7);
            GetActualScriptThingIndex(PeekIntParam(), 7); // result unused, as in the original
            int h = GetDecisionMakers()->Func_623650(from, 1, missionCleanup);
            gScriptParams[0].iParam = GetScriptThingHandle_488ad0(h, 7);
            StoreParameters(1);
            if (missionCleanup)
                MissionCleanUp.Add(gScriptParams[0].iParam, 9);
            return 0;
        }
        case 0x829: { // ped (param) task: looped named anim (anim, block, blend, flag: 0xd0 else 0x10)
            CollectParameters(1);
            int ped = gScriptParams[0].iParam;
            char anim[0x18];
            ReadTextLabel(anim, 0x18);
            char block[0x10];
            ReadTextLabel(block, 0x10);
            CollectParameters(2);
            float blend = gScriptParams[0].fParam;
            int flags = gScriptParams[1].iParam ? 0xd0 : 0x10;
            CTask* t = new CTaskSimpleDie(anim, block, flags, blend, 1.0f);
            GivePedScriptedTask(ped, t, command);
            return 0;
        }
        case 0x818: { // condition: ped (handle) flagged 0x200, or (not 1, flagged 0x10 / bit 31 of +0x470) doing task 0xcf
            CollectParameters(1);
            CPed* p = (gPedPool->GetAtRef(gScriptParams[0].iParam));
            bool r = false;
            if (p->m_nPedFlags & 0x200) {
                r = true;
            } else if (!(p->m_nPedFlags & 1)) {
                int f = (int)p->m_nSecondPedFlags;
                if ((f & 0x10) || f < 0) {
                    CTaskManager* tm = p->m_intelligence->GetTaskManager();
                    if (tm->GetSimplestActiveTask()) {
                        CTask* t = tm->GetSimplestActiveTask();
                        if (t->GetTaskType() == 0xcf)
                            r = true;
                    }
                }
            }
            UpdateCompareFlag(r);
            return 0;
        }
        case 0x7f6: { // group (handle) -> has a leader, follower count (0, 0 when invalid)
            CollectParameters(1);
            unsigned i = GetActualScriptThingIndex(gScriptParams[0].iParam, 8);
            if (i <= 7) {
                CPedGroupMembership* m = &gPedGroups[i].membership; // the original calls with ecx = the group's address (0x4788e4)
                gScriptParams[0].iParam = m->GetLeader() != 0;
                gScriptParams[1].iParam = m->CountFollowers();
            } else {
                gScriptParams[0].iParam = 0;
                gScriptParams[1].iParam = 0;
            }
            StoreParameters(2);
            return 0;
        }
        case 0x819: { // ped (handle) height above the ground under it
            CollectParameters(1);
            CPed* p = (gPedPool->GetAtRef(gScriptParams[0].iParam));
            CVector* pos = p->m_matrix ? &p->m_matrix->pos : p->m_placement.GetPos();
            float x = pos->x, y = pos->y, z = pos->z;
            float g = GroundZ(x, y, z, 0, 0);
            gScriptParams[0].fParam = z - g;
            StoreParameters(1);
            return 0;
        }
        case 0x7fd: // condition: group (handle, type 8) index valid (< 8)
            CollectParameters(1);
            UpdateCompareFlag((unsigned)GetActualScriptThingIndex(gScriptParams[0].iParam, 8) <= 7);
            return 0;
        case 0x81d: { // vehicle (handle): param 1 ? (+0x42d |= 2, +0x428 &= ~0x10) : +0x42d &= ~2
            CollectParameters(2);
            CVehicle* v = (CVehicle*)(gVehiclePool->GetAtRef(gScriptParams[0].iParam));
            if (gScriptParams[1].iParam) {
                v->m_vehicleLowerFlagBytes[1] |= 2;
                v->m_vehicleFlagBytes[0] &= 0xef;
            } else {
                v->m_vehicleLowerFlagBytes[1] &= 0xfd;
            }
            return 0;
        }
        case 0x7f9: // 0xc09ad8 = 4
            gChainControl = 4;
            return 0;
        case 0x7fa: // 0xc09ad8 = 3, 0x94bd45 off
            gChainControl = 3;
            g_94bd45 = 0;
            return 0;
        case 0x806: // -> 0x43ff90 (param)
            CollectParameters(1);
            gScriptParams[0].iParam = CDarkel::FindTotalPedsKilledByPlayer(gScriptParams[0].iParam);
            StoreParameters(1);
            return 0;
        case 0x826: // flag 0xabbe20 = param != 0
            CollectParameters(1);
            g_abbe20 = gScriptParams[0].iParam != 0;
            return 0;
        case 0x800: // condition: 0x444000
            UpdateCompareFlag((char)CGameLogic_IsCoopGameGoingOn() != 0);
            return 0;
        case 0x81a: // ped (handle) byte +0x72c = param 1
            CollectParameters(2);
            (gPedPool->GetAtRef(gScriptParams[0].iParam))->m_nWeaponSkill = (char)gScriptParams[1].iParam;
            return 0;
        case 0x80e: // ped (handle) intelligence byte +0xd1
            CollectParameters(1);
            gScriptParams[0].iParam = (unsigned char)((gPedPool->GetAtRef(gScriptParams[0].iParam))->m_intelligence)->m_nEventId;
            StoreParameters(1);
            return 0;
        case 0x7e4: { // model (negative: a used object) bounding box -> min x, y, z, max x, y, z
            CollectParameters(1);
            int m = gScriptParams[0].iParam;
            if (m < 0)
                m = gUsedObjects[-m].nModelIndex;
            CColModel* cm = gModelInfos[m]->m_pColModel;
            gScriptParams[0].fParam = cm->m_vecMin.x;
            gScriptParams[1].fParam = cm->m_vecMin.y;
            gScriptParams[2].fParam = cm->m_vecMin.z;
            gScriptParams[3].fParam = cm->m_vecMax.x;
            gScriptParams[4].fParam = cm->m_vecMax.y;
            gScriptParams[5].fParam = cm->m_vecMax.z;
            StoreParameters(6);
            return 0;
        }
        case 0x812: // named-anim task (0x475930)
            PlayAnimScriptCommand(command);
            return 0;
        case 0x803: { // condition: vehicle (handle) kind (+0x594) 0 with handling flag 0x20000 (+0x38c)
            CollectParameters(1);
            CVehicle* v = (CVehicle*)(gVehiclePool->GetAtRef(gScriptParams[0].iParam));
            UpdateCompareFlag(v->m_nVehicleSubType == 0 && (v->m_nHandlingFlags & 0x20000));
            return 0;
        }
        case 0x80a: { // object (handle) 2d effect (param 1) position -> x, y, z
            CollectParameters(2);
            CObject* o = (CObject*)(gObjectPool->GetAtRef(gScriptParams[0].iParam));
            CVector t;
            CVector* r = ((CEntity*)o)->Get2dEffectPosById(&t, gScriptParams[1].iParam);
            gScriptParams[0].fParam = r->x;
            gScriptParams[1].fParam = r->y;
            gScriptParams[2].fParam = r->z;
            StoreParameters(3);
            return 0;
        }
        case 0x811: { // ped (handle): the vehicle it is in or entering / leaving (tasks 0x2bd, 0x2bc) -> handle or -1
            CollectParameters(1);
            CPed* p = (gPedPool->GetAtRef(gScriptParams[0].iParam));
            CVehicle* v = 0;
            if (p->m_nPedFlags & 0x100) {
                v = p->m_pVehicle;
            } else {
                CTaskManager* tm = p->m_intelligence->GetTaskManager();
                CTask* t = tm->FindActiveTaskByType(0x2bd);
                if (!t)
                    t = tm->FindActiveTaskByType(0x2bc);
                if (t)
                    v = ((CTaskComplexEnterCar*)t)->m_Car; // 0x2bd / 0x2bc are enter-car tasks; m_Car at +0xc (as Entity/Ped/PedIntelligenceCore.cpp)
            }
            gScriptParams[0].iParam = v ? VehHandle_478(v) : -1;
            StoreParameters(1);
            return 0;
        }
        case 0x81c: { // current script text line: colour (params 1..4), byte +5 = param 0
            CollectParameters(5);
            CRGBA k((unsigned char)gScriptParams[1].iParam, (unsigned char)gScriptParams[2].iParam,
                     (unsigned char)gScriptParams[3].iParam, (unsigned char)gScriptParams[4].iParam);
            tScriptText* l = &IntroTextLines[gScriptTextIndex];
            l->DropShadowColor[0] = k.r;
            l->DropShadowColor[2] = k.b;
            l->DropShadowColor[1] = k.g;
            l->DropShadowColor[3] = k.a;
            l->TextEdge = (signed char)gScriptParams[0].iParam;
            return 0;
        }
        case 0x7f5: { // vehicle (handle) values 1..4 into its 0xcb9248 record (+0x48b index; 0x719630 first if unset)
            CollectParameters(5);
            CVehicle* v = (CVehicle*)(gVehiclePool->GetAtRef(gScriptParams[0].iParam));
            if (v->m_vehicleSpecialColIndex < 0)
                v->GetSpecialColModel();
            signed char i = v->m_vehicleSpecialColIndex;
            if (i <= -1)
                return 0;
            gHydraulics_6ce[i][6] = gScriptParams[1].fParam;
            gHydraulics_6ce[v->m_vehicleSpecialColIndex][7] = gScriptParams[2].fParam;
            gHydraulics_6ce[v->m_vehicleSpecialColIndex][8] = gScriptParams[3].fParam;
            gHydraulics_6ce[v->m_vehicleSpecialColIndex][9] = gScriptParams[4].fParam;
            return 0;
        }
        case 0x7d0: // -> byte 0xbfd4c3
            gScriptParams[0].iParam = gClockDayOfWeek;
            StoreParameters(1);
            return 0;
        case 0x7d3: { // streamed script (id) registered by name for brain type 3
            CollectParameters(1);
            gScriptParams[0].iParam = (short)gStreamedScripts.Find((short)gScriptParams[0].iParam);
            char name[8];
            ReadTextLabel(name, 8);
            gBrains.AddNewStreamedScriptBrainForCodeUse((short)gScriptParams[0].iParam, name, 3);
            return 0;
        }
        case 0x7d6: { // V == V (int)
            int* v = GetPointerToScriptVariable(1);
            int* w = GetPointerToScriptVariable(2);
            UpdateCompareFlag(*w == *v);
            return 0;
        }
        case 0x7e0: // radar entry (handle) flag 8
            CollectParameters(2);
            Func_5a10a0(gScriptParams[0].iParam, (char)gScriptParams[1].iParam);
            return 0;
        case 0x7e5: { // new decision maker (type 7) copied from one (or -1) -> handle; mission cleanup registers it
            CollectParameters(1);
            int from = -1;
            if (gScriptParams[0].iParam != -1)
                from = GetActualScriptThingIndex(gScriptParams[0].iParam, 7);
            GetActualScriptThingIndex(PeekIntParam(), 7); // result unused, as in the original
            int h = (GetDecisionMakers())->Func_623650(from, 0, missionCleanup);
            gScriptParams[0].iParam = GetScriptThingHandle_488ad0(h, 7);
            StoreParameters(1);
            if (missionCleanup)
                MissionCleanUp.Add(gScriptParams[0].iParam, 9);
            return 0;
        }
        case 0x7f7: { // object (handle): swap the +0x144 / +0x145 bytes one way (param 2 on) or the other
            CollectParameters(2);
            CObject* o = (CObject*)(gObjectPool->GetAtRef(gScriptParams[0].iParam));
            if (gScriptParams[1].iParam) {
                if ((char)o->m_nSpecialColResponseCase) {
                    o->m_damageEffect = (unsigned char)o->m_nSpecialColResponseCase;
                    o->m_nSpecialColResponseCase = 0;
                }
            } else if ((char)o->m_damageEffect) {
                o->m_nSpecialColResponseCase = (unsigned char)o->m_damageEffect;
                o->m_damageEffect = 0;
            }
            return 0;
        }
        case 0x7fb: { // entry exits named (name): flag 0x4000 set / cleared
            char name[8];
            ReadTextLabel(name, 8);
            CollectParameters(1);
            if (gScriptParams[0].iParam)
                SetEntryExitFlag4000ByName(name, 1);
            else
                SetEntryExitFlag4000ByName(name, 0);
            return 0;
        }
        case 0x814: { // two boxes (centre, half size) and a point plus a value added to the 0xb120b8 pool
            CollectParameters(0x10);
            float* p = &gScriptParams[0].fParam;
            CBox a, b;
            CVector c;
            float* af = &a.min.x; // min.xyz then max.xyz
            float* bf = &b.min.x;
            float* cf = &c.x;
            for (int i = 0; i < 3; i++) {
                af[i] = p[i] - p[i + 3];
                af[i + 3] = p[i] + p[i + 3];
                bf[i] = p[i + 6] - p[i + 9];
                bf[i + 3] = p[i + 6] + p[i + 9];
                cf[i] = p[i + 12];
            }
            Func_4a2f50(&a, &b, &c, gScriptParams[15].iParam);
            return 0;
        }
        case 0x827: { // object b (handle) becomes the lod of object a
            CollectParameters(2);
            CObject* a = (CObject*)(gObjectPool->GetAtRef(gScriptParams[0].iParam));
            CObject* b = (CObject*)(gObjectPool->GetAtRef(gScriptParams[1].iParam));
            SetObjectLod(gScriptParams[0].iParam, gScriptParams[1].iParam);
            AddObjectPair_4761a0(a, b);
            return 0;
        }
        case 0x7d7: { // V == V (float): both script variables read as floats, equal (unordered: false)
            float* v = (float*)GetPointerToScriptVariable(1);
            float* w = (float*)GetPointerToScriptVariable(2);
            UpdateCompareFlag(*v == *w);
            return 0;
        }
        case 0x80b: { // text label (16) read into a local and dropped
            char name[0x10];
            ReadTextLabel(name, 0x10);
            return 0;
        }
        case 0x831: // condition: always false
            UpdateCompareFlag(0);
            return 0;
    }
    unsigned label = kCases_477b70[command - 2000];
    if (label == 0x477bc1) // commands that do nothing
        return 0;
    return -1; // the table's remaining label is the default (-1) one: checked against the asm
}

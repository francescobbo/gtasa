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
extern int gOpenSequence; // 0x946bb8 (the sequence being built, -1 none)
// Script commands 2100-2199 (CRunningScript::ProcessCommands2100To2199 at 0x4762c0). Boundary: the dispatcher is one
// function; the object boundary is unproven (neighbours by address: StreamedScripts.cpp, RunningScriptCommands2000.cpp).
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
// the first record (type byte +2, model +0xc, chance in percent +0xe) of the entity's type and model wins a
// percent roll and starts (0x4724f0); peds with flags 0x800000 / 0x1000000 of +0x474 (objects with 0x300000
// of +0x140) are skipped
// Script commands 2100-2199 (CRunningScript::ProcessCommands2100To2199 at 0x4762c0).
// Boundary: the dispatcher is one function; the object boundary is unproven (neighbours by address:
// the 2000-2099 dispatcher in RunningScriptCommands2000.cpp, the streamed script code in StreamedScripts.cpp).
extern short g_abb8f4;     // 0xabb8f4 (defined in StreamedScripts.cpp)
extern char gSwitchFlag;   // 0xabb8ea (defined in StreamedScripts.cpp)
extern int gSwitchDefault; // 0xabb8ec (defined in StreamedScripts.cpp)
extern int gSwitchValue;   // 0xabb8f0 (defined in StreamedScripts.cpp)

static CCutsceneObject* ObjAtHandle_836(int h) {
    return gObjectPool->GetAtRef(h);
}
extern CStreamedScripts gStreamedScripts;                           // 0xabf4d0
extern int g_c3099c;                                                // 0xc3099c
int GetNavZoneIndexByName(const char* name, int type);              // 0x586840 zone index by name
unsigned HashKeyUpper(const char* s);                               // 0x54d090
void Func_4a15a0(int id);                                           // 0x4a15a0
void Func_4a0db0();                                                 // 0x4a0db0
void Func_53b1c0(int param_1);                                      // 0x53b1c0
void Func_45e6d0(int param_1);                                      // 0x45e6d0 (unit_458e20.cpp)
extern unsigned char gClockMonth;                                   // 0xbfd4c9
extern unsigned char gClockDay;                                     // 0xbfd4c8
int GetActualScriptThingIndex(int handle, unsigned char type);      // 0x488d00
void* GetAnimAssociation_4e0780(RwObject* clump, const char* name); // 0x4e0780 the clump's anim association of that name
bool Func_4e0670(RwObject* clump);                                  // 0x4e0670
void WorldRemove(class CEntity* e);                                 // 0x57c480
void WorldAdd(class CEntity* e);                                    // 0x57c410
void Func_578940(char a0);                                          // 0x578940
// commands 2100-2199; written lazily: a command not written yet stops at its original case label
struct CZone* FindSmallestZone(float* pos, char skipFlagged);                                                  // 0x585d70
bool Draft_431b00(int modelIndex, CVector pos);                                                                // 0x431b00
void StartPlaybackRecordedCar(CVehicle* veh, int path, int a, int b);                                          // 0x45ef80
int FindNearestEntryExit(const float* pos, float r, int area);                                                 // 0x441ff0
CEntryExit* Func_4419a0(int a0);                                                                               // 0x4419a0
void FindObjectsInRange_57dc80(CVector*, float, bool, short*, short, CEntity**, bool, bool, bool, bool, bool); // 0x57dc80
extern float g_abbe1c;                                                                                         // 0xabbe1c
extern float g_abbe18;                                                                                         // 0xabbe18
void CreateBirds_72a1f0(CVector p, CVector target, int n, int type, bool checkLine);                           // 0x72a1f0
void Func_449450(unsigned char param_1);                                                                       // 0x449450
int Func_446930();                                                                                             // 0x446930
int SetEntityBlip(int type, int entity, int unused, int display, const char* unusedName);                      // 0x5a0b70
void ChangeBlipScale(int handle, int scale);                                                                   // 0x5a0ea0
int GetActualBlipArrayIndex(int handle);                                                                       // 0x59f940 blip index of a handle, -1 when stale
void SetCarCoordinates(CVehicle* veh, float x, float y, float z, int a5, char a6);                             // 0x4367a0
float FindGroundZFor2DCoord(float x, float y);                                                                 // 0x5829f0
void AddPair_475b80(int a, int b);                                                                             // 0x475b80 defined in StreamedScripts.cpp
void GetSwitchTarget_475bb0(int* out);                                                                         // 0x475bb0 defined in StreamedScripts.cpp
// 0x4762c0
char CRunningScript::ProcessCommands2100To2199(int command) {
    static const unsigned kCases_4762c0[100] = {
        // original case label of commands 2100.. (default 0x4779c4)
        0x4762fc,
        0x476346,
        0x47637d,
        0x4763e8,
        0x476331,
        0x47646a,
        0x4764e4,
        0x476331,
        0x476563,
        0x4765d6,
        0x476637,
        0x4766c6,
        0x476714,
        0x47674b,
        0x476785,
        0x4767b6,
        0x476827,
        0x476869,
        0x4768b6,
        0x4768fc,
        0x476331,
        0x476331,
        0x476331,
        0x476331,
        0x476331,
        0x47693b,
        0x476968,
        0x476331,
        0x4769a2,
        0x4769fc,
        0x476b0d,
        0x476b47,
        0x4779c4,
        0x476b71,
        0x476be4,
        0x476331,
        0x476c24,
        0x476c5c,
        0x476ca9,
        0x476d12,
        0x476331,
        0x476331,
        0x476db7,
        0x476331,
        0x476de8,
        0x476e41,
        0x476331,
        0x476331,
        0x476e6e,
        0x4779c4,
        0x476ef2,
        0x477078,
        0x47709a,
        0x47709a,
        0x476331,
        0x47709a,
        0x47709a,
        0x476331,
        0x476331,
        0x476331,
        0x476331,
        0x4770a4,
        0x4770a4,
        0x4771ab,
        0x4771c6,
        0x477229,
        0x477262,
        0x476331,
        0x4772ef,
        0x477319,
        0x477347,
        0x477365,
        0x4773de,
        0x4773e8,
        0x477435,
        0x477475,
        0x476331,
        0x4774b5,
        0x476331,
        0x4774fa,
        0x477551,
        0x476331,
        0x476331,
        0x4775a0,
        0x4775ea,
        0x477635,
        0x4776bd,
        0x4776c8,
        0x477738,
        0x477782,
        0x4778fa,
        0x476331,
        0x477909,
        0x476331,
        0x476331,
        0x477930,
        0x476331,
        0x476331,
        0x476331,
        0x47797e,
    };
    switch (command) {
        case 0x867: // condition: interior manager 0x5ae1f0(param 0)
            CollectParameters(1);
            UpdateCompareFlag(g_interiorMan.IsGroupActive(gScriptParams[0].iParam));
            return 0;
        case 0x868: // no effect: consumes one global variable operand (0x469630), asm 0x47709a
        case 0x869:
        case 0x86b:
        case 0x86c:
            GetIndexOfGlobalVariable();
            return 0;
        case 0x875: // object (handle) flag +0x40 bit 22 = param 1
            CollectParameters(2);
            if (gScriptParams[1].iParam)
                ObjAtHandle_836(gScriptParams[0].iParam)->m_physicalFlags |= 0x400000;
            else
                ObjAtHandle_836(gScriptParams[0].iParam)->m_physicalFlags &= 0xffbfffff;
            return 0;
        case 0x876: // birds from (params 0..2) to (params 3..5), count param 6, type param 7 (ints as floats)
            CollectParameters(8);
            {
                CVector a, b;
                a.x = (float)gScriptParams[0].iParam;
                a.y = (float)gScriptParams[1].iParam;
                a.z = (float)gScriptParams[2].iParam;
                b.x = (float)gScriptParams[3].iParam;
                b.y = (float)gScriptParams[4].iParam;
                b.z = (float)gScriptParams[5].iParam;
                CreateBirds_72a1f0(a, b, gScriptParams[6].iParam, gScriptParams[7].iParam, false);
            }
            return 0;
        case 0x879: // 0x449450(param 0 != 0)
            CollectParameters(1);
            if (gScriptParams[0].iParam)
                Func_449450(1);
            else
                Func_449450(0);
            return 0;
        case 0x87a: // condition: 0x446930() != 0
            UpdateCompareFlag((char)Func_446930() != 0);
            return 0;
        case 0x87d: { // ped group (handle): intel.field_29c (group +0x2cc, the original's row +0x2c4) = ped group index of param 1 (-1: none)
            CollectParameters(2);
            unsigned g = GetActualScriptThingIndex(gScriptParams[0].iParam, 8);
            if (g <= 7) {
                int v = -1;
                if (gScriptParams[1].iParam != -1)
                    v = GetActualScriptThingIndex(gScriptParams[1].iParam, 4);
                gPedGroups[g].intel.field_29c = v;
            }
            return 0;
        }
        case 0x87e: // ped (handle) flag +0x474 bit 9 = !param 1
            CollectParameters(2);
            if (gScriptParams[1].iParam)
                (gPedPool->GetAtRef(gScriptParams[0].iParam))->field_474 &= 0xfffffdff;
            else
                (gPedPool->GetAtRef(gScriptParams[0].iParam))->field_474 |= 0x200;
            return 0;
        case 0x87f: // ped (handle) flag +0x474 bit 14 = param 1
            CollectParameters(2);
            if (gScriptParams[1].iParam)
                (gPedPool->GetAtRef(gScriptParams[0].iParam))->field_474 |= 0x4000;
            else
                (gPedPool->GetAtRef(gScriptParams[0].iParam))->field_474 &= 0xffffbfff;
            return 0;
        case 0x887: { // ped (handle): short +0x778 = param 1, float +0x77c = param 2 in radians
            CollectParameters(3);
            CPed* ped = (gPedPool->GetAtRef(gScriptParams[0].iParam));
            float f = gScriptParams[2].fParam;
            ped->m_attachType = (short)gScriptParams[1].iParam;
            ped->m_attachHeadingRange = (float)(f * 3.1415927410125732 / 180.0);
            return 0;
        }
        case 0x888: { // add a blip (type 2, named like the script) to param 0; its index -> param
            CollectParameters(1);
            GetActualBlipArrayIndex(PeekIntParam());
            int blip = SetEntityBlip(2, gScriptParams[0].iParam, 1, 3, name);
            ChangeBlipScale(blip, 3);
            gScriptParams[0].iParam = blip;
            StoreParameters(1);
            return 0;
        }
        case 0x88a:
            PlayAnimScriptCommand(command);
            return 0;
        case 0x88b: { // vehicle (handle) float +0x98 = (+0x10 of its +0x384, in radians when above 0x8a1efc) * param 1
            CollectParameters(2);
            CVehicle* veh = (CVehicle*)(gVehiclePool->GetAtRef(gScriptParams[0].iParam));
            float s = gScriptParams[1].fParam;
            float* h = veh->m_handlingData;
            if (!h)
                return 0;
            float g = h[4];
            if (0.01f < g)
                veh->m_airResistance = (float)(g * 0.5 / 1000.0);
            else
                veh->m_airResistance = g;
            veh->m_airResistance = veh->m_airResistance * s;
            return 0;
        }
        case 0x88c: { // vehicle (handle) to (x, y, z) via 0x4367a0
            CollectParameters(4);
            SetCarCoordinates((CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam), gScriptParams[1].fParam, gScriptParams[2].fParam,
                              gScriptParams[3].fParam, 0, 0);
            return 0;
        }
        case 0x88d: { // the nearest (buildings/objects/dummies of model param 4, within radius param 3 of (x, y, z)): flag +0x1c bit 0 = param 5
            CollectParameters(6);
            CVector v;
            v.x = gScriptParams[0].fParam;
            v.y = gScriptParams[1].fParam;
            v.z = gScriptParams[2].fParam;
            if (v.z <= -100.0)
                v.z = FindGroundZFor2DCoord(v.x, v.y);
            float r = gScriptParams[3].fParam;
            float best = r + r;
            int model = gScriptParams[4].iParam;
            if (model < 0)
                model = gUsedObjects[-model].nModelIndex;
            short count;
            CEntity* list[0x10];
            Func_57def0(model, &v, r, true, &count, 0x10, list, true, false, false, true, true);
            CEntity* nearest = 0;
            for (short i = 0; i < count; i++) {
                CEntity* e = (list[i]);
                CVector* p = e->m_matrix ? &e->m_matrix->pos : e->m_placement.GetPos();
                CVector d;
                d.x = p->x - v.x;
                d.y = p->y - v.y;
                d.z = p->z - v.z;
                float dist = d.Magnitude();
                if (best > dist) {
                    best = dist;
                    nearest = e;
                }
            }
            if (!nearest)
                return 0;
            if (gScriptParams[5].iParam)
                nearest->m_flags |= 1;
            else
                nearest->m_flags &= 0xfffffffe;
            return 0;
        }
        case 0x890: { // 0xc0fd80 .Func_450770(the next global variable's offset, param 0)
            unsigned short var = GetIndexOfGlobalVariable();
            CollectParameters(1);
            gOnscreenTimer.SetClockBeepCountdownSecs(var, gScriptParams[0].iParam);
            return 0;
        }
        case 0x893: { // vehicle a, b (handles): virtual +0xf4 of a (b, 1), when both exist
            CollectParameters(2);
            CVehicle* a = (CVehicle*)(gVehiclePool->GetAtRef(gScriptParams[0].iParam));
            CVehicle* b = (CVehicle*)(gVehiclePool->GetAtRef(gScriptParams[1].iParam));
            if (a && b)
                a->SetTowLink((CAutomobile*)b, 1); // the virtual at slot 61 (0xf4), CVehicle::SetTowLink (as in Conversations.cpp)
            return 0;
        }
        case 0x897: { // condition: vehicle (handle) 0x554450(object (handle))
            CollectParameters(2);
            CVehicle* v = (CVehicle*)(gVehiclePool->GetAtRef(gScriptParams[0].iParam));
            CCutsceneObject* o = ObjAtHandle_836(gScriptParams[1].iParam);
            UpdateCompareFlag(v && v->HasCollidedWith((CEntity*)o));
            return 0;
        }
        case 0x834: // the active cam: DoCamBump(param 0, param 1) (floats)
            CollectParameters(2);
            gCamera.m_cams[gCamera.m_nActiveCam].DoCamBump(gScriptParams[0].fParam, gScriptParams[1].fParam);
            return 0;
        case 0x83f: { // vehicle (handle) matrix word +0x28 -> param
            CollectParameters(1);
            CMatrixLink* m = (gVehiclePool->GetAtRef(gScriptParams[0].iParam))->m_matrix;
            gScriptParams[0].fParam = m->at.z; // +0x28: the matrix's at.z, copied as its bits
            StoreParameters(1);
            return 0;
        }
        case 0x841: // vehicle (handle) byte +0x513 = param 1
            CollectParameters(2);
            gVehiclePool->GetAtRef(gScriptParams[0].iParam)->m_nVehicleWeaponInUse = (unsigned char)gScriptParams[1].iParam;
            return 0;
        case 0x843: { // the 8-char label of the smallest zone at (x, y, z) -> text label variable
            CollectParameters(3);
            CVector v;
            v.x = gScriptParams[0].fParam;
            v.y = gScriptParams[1].fParam;
            v.z = gScriptParams[2].fParam;
            CZone* z = FindSmallestZone(&v.x, 1);
            strncpy((char*)GetPointerToScriptVariable(2), z->label, 8); // 0x854880 is strncpy (libcmt_hits)
            return 0;
        }
        case 0x84d: // interior manager byte +0x4752 = param != 0
            CollectParameters(1);
            if (gScriptParams[0].iParam)
                g_interiorMan.ActivatePeds(1);
            else
                g_interiorMan.ActivatePeds(0);
            return 0;
        case 0x84e: // vehicle (handle) flag +0x42d bit 2 = param 1
            CollectParameters(2);
            if (gScriptParams[1].iParam)
                gVehiclePool->GetAtRef(gScriptParams[0].iParam)->m_vehicleLowerFlagBytes[1] |= 4;
            else
                gVehiclePool->GetAtRef(gScriptParams[0].iParam)->m_vehicleLowerFlagBytes[1] &= 0xfb;
            return 0;
        case 0x851: { // ped (handle) takes damage (param 1), armour first when param 2; dead at 0 health (die task as a script command event)
            CollectParameters(3);
            CPed* ped = (gPedPool->GetAtRef(gScriptParams[0].iParam));
            float f = (float)gScriptParams[1].iParam;
            if (gScriptParams[2].iParam) {
                float armour = ped->m_fArmour;
                if (armour >= f) {
                    ped->m_fArmour = armour - f;
                    f = 0.0f;
                } else {
                    f = f - armour;
                    ped->m_fArmour = 0.0f;
                }
            }
            float h = ped->m_fHealth - f;
            ped->m_fHealth = h;
            if (h > 0.0f)
                return 0;
            ped->m_fHealth = 0.0f;
            CTaskComplexDie* t = new CTaskComplexDie(0, 0, 0xf, 4.0f, 0.0f, 0, 0, 0, 0);
            CEventScriptCommand ev(3, (CTask*)t, false);
            ped->m_intelligence->GetEventGroup()->Add((CEvent*)(&ev), false);
            return 0;
        }
        case 0x852: // vehicle (handle) CAutomobile::m_autoFlags (+0x868) bit 4 = param 1; sic: no type check, on a bike or boat
                    // this writes another byte at +0x868
            CollectParameters(2);
            if (gScriptParams[1].iParam)
                ((CAutomobile*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->m_autoFlags |= 0x10;
            else
                ((CAutomobile*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->m_autoFlags &= 0xef;
            return 0;
        case 0x853: // vehicle (handle) byte +0x3df = param 1
            CollectParameters(2);
            gVehiclePool->GetAtRef(gScriptParams[0].iParam)->m_autoPilot.m_ucHeliTargetDist2 = (unsigned char)gScriptParams[1].iParam;
            return 0;
        case 0x855: { // the global event group's response level for ped (handle, -1: any) at (x, y, z) -> param
            CollectParameters(4);
            CPed* ped = gScriptParams[0].iParam == -1 ? 0 : gPedPool->GetAtRef(gScriptParams[0].iParam);
            CVector v;
            v.x = gScriptParams[1].fParam;
            v.y = gScriptParams[2].fParam;
            v.z = gScriptParams[3].fParam;
            gScriptParams[0].fParam = GetEventGlobalGroup()->Func_4b3030(ped, &v);
            StoreParameters(1);
            return 0;
        }
        case 0x856: // ped (handle) flag +0x46c bit 24 = !param 1
            CollectParameters(2);
            if (gScriptParams[1].iParam)
                (gPedPool->GetAtRef(gScriptParams[0].iParam))->m_nPedFlags &= 0xfeffffff;
            else
                (gPedPool->GetAtRef(gScriptParams[0].iParam))->m_nPedFlags |= 0x1000000;
            return 0;
        case 0x858: // 0xabbe1c, 0xabbe18 = param 1, param 2 in radians
            CollectParameters(3);
            g_abbe1c = (float)(gScriptParams[1].fParam * PI / 180.0);
            g_abbe18 = (float)(PI * gScriptParams[2].fParam / 180.0);
            return 0;
        case 0x85a: { // condition: 0x431b00(param 0, x, y, z)
            CollectParameters(4);
            bool r = false;
            CVector pos = {gScriptParams[1].fParam, gScriptParams[2].fParam, gScriptParams[3].fParam};
            if (Draft_431b00(gScriptParams[0].iParam, pos))
                r = true;
            UpdateCompareFlag(r);
            return 0;
        }
        case 0x85b: { // task "set kinda stay in same place" (param 1) for ped (handle; -1: added to the open sequence)
            CollectParameters(2);
            if (gScriptParams[0].iParam == -1) {
                CTaskSimpleSetKindaStayInSamePlace* t = new CTaskSimpleSetKindaStayInSamePlace(gScriptParams[1].iParam != 0);
                gSequences[gOpenSequence].AddTask(t);
                return 0;
            }
            CPed* ped = (gPedPool->GetAtRef(gScriptParams[0].iParam));
            CTaskSimpleSetKindaStayInSamePlace t(gScriptParams[1].iParam != 0);
            t.CTaskSimpleSetKindaStayInSamePlace::ProcessPed(ped);
            return 0;
        }
        case 0x85e: // vehicle (handle): start the recorded path param 1 (0x45ef80)
            CollectParameters(2);
            StartPlaybackRecordedCar(gVehiclePool->GetAtRef(gScriptParams[0].iParam), gScriptParams[1].iParam, 0, 1);
            return 0;
        case 0x861: // condition: 0xabbe18 == 0
            CollectParameters(1);
            UpdateCompareFlag(g_abbe18 == 0.0f);
            return 0;
        case 0x864: { // the nearest entry/exit within radius of (x, y): its flag 0x100 (+0x30) and its pair's = param 3
            CollectParameters(4);
            float pos[2];
            pos[0] = gScriptParams[0].fParam;
            pos[1] = gScriptParams[1].fParam;
            CEntryExit* e = Func_4419a0(FindNearestEntryExit(pos, gScriptParams[2].fParam, -1));
            CEntryExit* o;
            if (gScriptParams[3].iParam) {
                e->m_Flags |= 0x100;
                o = e->m_link;
                if (o)
                    o->m_Flags |= 0x100;
            } else {
                e->m_Flags &= 0xfeff;
                o = e->m_link;
                if (o)
                    o->m_Flags &= 0xfeff;
            }
            return 0;
        }
        case 0x866: { // the handle of the nearest object (type 4, flag 0x2000 at +0x140) within radius of (x, y, z), else -1
            CollectParameters(4);
            CVector c;
            c.x = gScriptParams[0].fParam;
            c.y = gScriptParams[1].fParam;
            c.z = gScriptParams[2].fParam;
            float r = gScriptParams[3].fParam;
            CEntity* found = 0;
            float best = r + r;
            short count;
            CEntity* buf[16];
            FindObjectsInRange_57dc80(&c, r, true, &count, 0x10, buf, false, false, false, true, false);
            for (unsigned i = 0; i < (unsigned)count; i++) {
                CEntity* o = buf[i];
                if (((char)o->m_typeStatus & 7) != 4 || !(((CObject*)o)->m_objectFlags & 0x2000))
                    continue;
                CVector* p = o->m_matrix ? &o->m_matrix->pos : (CVector*)&o->m_placement;
                CVector d;
                d.x = p->x - c.x;
                d.y = p->y - c.y;
                d.z = p->z - c.z;
                float m = d.Magnitude();
                if (best > m) {
                    best = m;
                    found = o;
                }
            }
            if (found) {
                int idx = (int)((CCutsceneObject*)found - gObjectPool->objects);
                gScriptParams[0].iParam = gObjectPool->GetFlagsByte(idx) + idx * 0x100;
            } else {
                gScriptParams[0].iParam = -1;
            }
            StoreParameters(1);
            return 0;
        }
        case 0x889: { // ped (handle) position: its vehicle's when in one, else bone 1 (updated)
            CollectParameters(1);
            CPed* p = (gPedPool->GetAtRef(gScriptParams[0].iParam));
            CVector pos;
            CVehicle* v = (((p->m_pVehicle)));
            if ((p->m_nPedFlags & 0x100) && v)
                pos = *(v->m_matrix ? &v->m_matrix->pos : (CVector*)&v->m_placement);
            else
                p->GetBonePosition_600510(&pos, 1, false);
            gScriptParams[0].fParam = pos.x;
            gScriptParams[1].fParam = pos.y;
            gScriptParams[2].fParam = pos.z;
            StoreParameters(3);
            return 0;
        }
        case 0x83e: { // ped (handle) orientation (degrees x, y, z), re-added to the world
            CollectParameters(4);
            CPed* p = (gPedPool->GetAtRef(gScriptParams[0].iParam));
            WorldRemove(p);
            float z = (float)(gScriptParams[3].fParam * PI / 180.0);
            float y = (float)(gScriptParams[2].fParam * PI / 180.0);
            float x = (float)(gScriptParams[1].fParam * PI / 180.0);
            ((CEntity*)p)->SetOrientation(x, y, z);
            WorldAdd(p);
            return 0;
        }
        case 0x83c: // ped (handle) move speed = (x, y, z) / 50
            CollectParameters(4);
            ((CPhysical*)gPedPool->GetAtRef(gScriptParams[0].iParam))
                ->SetMoveSpeed((float)(gScriptParams[1].fParam / 50.0), (float)(gScriptParams[2].fParam / 50.0),
                               (float)(gScriptParams[3].fParam / 50.0));
            return 0;
        case 0x839: { // object (handle) clump anim (name) progress: current time / total (0 without it)
            CollectParameters(1);
            CCutsceneObject* o = ObjAtHandle_836(gScriptParams[0].iParam);
            char name[0x18];
            ReadTextLabel(name, 0x18);
            CAnimBlendAssociation* a = (CAnimBlendAssociation*)GetAnimAssociation_4e0780(o->m_rwObject, name);
            float f = 0.0f;
            if (a)
                f = a->currentTime / a->hier->totalTime;
            gScriptParams[0].fParam = f;
            StoreParameters(1);
            return 0;
        }
        case 0x83a: { // object (handle) clump anim (name) set to progress (param) of its total time
            CollectParameters(1);
            CCutsceneObject* o = ObjAtHandle_836(gScriptParams[0].iParam);
            char name[0x18];
            ReadTextLabel(name, 0x18);
            CAnimBlendAssociation* a = (CAnimBlendAssociation*)((char*)GetAnimAssociation_4e0780(o->m_rwObject, name));
            CollectParameters(1);
            if (a)
                (a)->SetCurrentTime(a->hier->totalTime * gScriptParams[0].fParam);
            return 0;
        }
        case 0x837: { // condition: object (handle) clump (rw type 2, 0x4e0670) plays anim (name)
            CollectParameters(1);
            CCutsceneObject* o = ObjAtHandle_836(gScriptParams[0].iParam);
            char name[0x18];
            ReadTextLabel(name, 0x18);
            RwObject* c = o->m_rwObject;
            bool r = false;
            if (c && (char)c->type == 2 && Func_4e0670(c) && GetAnimAssociation_4e0780(o->m_rwObject, name))
                r = true;
            UpdateCompareFlag(r);
            return 0;
        }
        case 0x836: { // object (handle) clump anim (24-char name) speed (+0x24) = param
            CollectParameters(1);
            int h = gScriptParams[0].iParam;
            CCutsceneObject* o = gObjectPool->GetFlagsByte(h >> 8) == (unsigned char)h ? &gObjectPool->objects[h >> 8] : 0;
            char name[0x18];
            ReadTextLabel(name, 0x18);
            CAnimBlendAssociation* a = (CAnimBlendAssociation*)GetAnimAssociation_4e0780(o->m_rwObject, name);
            CollectParameters(1);
            if (a)
                a->speed = gScriptParams[0].fParam;
            return 0;
        }
        case 0x835: // -> clock day, month
            gScriptParams[0].iParam = gClockDay;
            gScriptParams[1].iParam = gClockMonth;
            StoreParameters(2);
            return 0;
        case 0x840: // vehicle (handle) byte +0x2f = param 1
            CollectParameters(2);
            gVehiclePool->GetAtRef(gScriptParams[0].iParam)->m_areaCode = (unsigned char)gScriptParams[1].iParam;
            return 0;
        case 0x844: // condition: text label variable is empty
            UpdateCompareFlag(strcmp((char*)GetPointerToScriptVariable(2), "") == 0);
            return 0;
        case 0x881: // pad (param 0) +0x11b = param 1 ? 0 : 1
            CollectParameters(2);
            if (gScriptParams[1].iParam)
                CPad::GetPad(gScriptParams[0].iParam)->m_bDisablePlayerFireWeapon = false;
            else
                CPad::GetPad(gScriptParams[0].iParam)->m_bDisablePlayerFireWeapon = true;
            return 0;
        case 0x850: { // ped (param 0) task: follow the footsteps of ped (param 1)
            CollectParameters(2);
            CPed* other = (gPedPool->GetAtRef(gScriptParams[1].iParam));
            GivePedScriptedTask(gScriptParams[0].iParam, new CTaskComplexFollowPedFootsteps(other), command);
            return 0;
        }
        case 0x859: { // ped (param 0) task: walk alongside ped (param 1)
            CollectParameters(2);
            CPed* other = (gPedPool->GetAtRef(gScriptParams[1].iParam));
            GivePedScriptedTask(gScriptParams[0].iParam, new CTaskComplexWalkAlongsidePed(other, 50.0f), command);
            return 0;
        }
        case 0x883: { // script fx (param 0) attached to ped (param 1) bone (param 2)
            CollectParameters(3);
            CPed* p = (gPedPool->GetAtRef(gScriptParams[1].iParam));
            int i = GetActualScriptThingIndex(gScriptParams[0].iParam, 1);
            if (i >= 0 && gScriptFx[i].m_pFxSystem)
                ((CFxSystem*)gScriptFx[i].m_pFxSystem)->Func_4b1a50(p, gScriptParams[2].iParam);
            return 0;
        }
        case 0x83d: { // ped (handle) move speed * 50 -> x, y, z
            CollectParameters(1);
            float* s = &(gPedPool->GetAtRef(gScriptParams[0].iParam))->m_moveSpeed[0];
            gScriptParams[0].fParam = (float)(s[0] * 50.0);
            gScriptParams[1].fParam = (float)(s[1] * 50.0);
            gScriptParams[2].fParam = (float)(s[2] * 50.0);
            StoreParameters(3);
            return 0;
        }
        case 0x87c: // 0x4a0db0
            Func_4a0db0();
            return 0;
        case 0x88e: // 0x53b1c0(1)
            Func_53b1c0(1);
            return 0;
        case 0x873: // 0x45e6d0 (param)
            CollectParameters(1);
            Func_45e6d0(gScriptParams[0].iParam);
            return 0;
        case 0x878: // vehicle (handle) +0x4b0 = param 1 (float)
            CollectParameters(2);
            ((CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->m_fDirtLevel = gScriptParams[1].fParam;
            return 0;
        case 0x860: { // ped (handle) byte +0x2f = param 1; 0 also clears +0x78c and, for the player, 0x9e22a0 + 0x578940(0)
            CollectParameters(2);
            CPed* p = (gPedPool->GetAtRef(gScriptParams[0].iParam));
            p->m_areaCode = (unsigned char)gScriptParams[1].iParam;
            if (gScriptParams[1].iParam)
                return 0;
            p->field_78c = (void*)(intptr_t)(0);
            if (p->IsPlayer()) {
                g_9e22a0 = 0;
                Func_578940(0);
            }
            return 0;
        }
        case 0x871:
        case 0x872: { // switch start (value, cases, has default, default label, 7 pairs) / continued (9 pairs)
            unsigned char n;
            if (command == 0x871) {
                CollectParameters(4);
                gSwitchValue = gScriptParams[0].iParam;
                g_abb8f4 = (unsigned short)(gScriptParams[1].iParam * 2);
                gSwitchFlag = gScriptParams[2].iParam != 0;
                gSwitchDefault = gScriptParams[3].iParam;
                n = 0xe;
            } else {
                n = 0x12;
            }
            CollectParameters(n);
            if (g_abb8f4 > n) {
                for (unsigned i = 0; i < n; i += 2)
                    AddPair_475b80(gScriptParams[i].iParam, gScriptParams[i + 1].iParam);
                g_abb8f4 -= n;
                if (g_abb8f4 != 0)
                    return 0;
            } else {
                for (unsigned i = 0; i < g_abb8f4; i += 2)
                    AddPair_475b80(gScriptParams[i].iParam, gScriptParams[i + 1].iParam);
                g_abb8f4 = 0;
            }
            int target;
            GetSwitchTarget_475bb0(&target);
            UpdatePC(target);
            return 0;
        }
        case 0x842: // (1 ignored) -> the current level
            CollectParameters(1);
            gScriptParams[0].iParam = g_c3099c;
            StoreParameters(1);
            return 0;
        case 0x845: // condition: local text label (kind 1) == "" (strcmp), asm 0x476869
            UpdateCompareFlag(strcmp((char*)GetPointerToScriptVariable(1), "") == 0);
            return 0;
        case 0x847: // same compare, asm 0x4768fc
            UpdateCompareFlag(strcmp((char*)GetPointerToScriptVariable(1), "") == 0);
            return 0;
        case 0x846: // is text label variable empty
            UpdateCompareFlag(strcmp((char*)GetPointerToScriptVariable(2), "") == 0);
            return 0;
        case 0x874: { // zone (name) info: low nibble of its first byte = param
            char name[8];
            ReadTextLabel(name, 8);
            CollectParameters(1);
            short i = (short)GetNavZoneIndexByName(name, 2);
            if (i < 0)
                return 0;
            unsigned char* z = &gZoneInfos[(unsigned short)gNavigZones_c309a0[i].m_ZoneInfoIndex].PopRaces;
            *z ^= (*z ^ (char)gScriptParams[0].iParam) & 0xf;
            return 0;
        }
        case 0x87b: { // player (index) clothes: texture, model, body part; the item marked as owned
            CollectParameters(1);
            CPlayerInfo* player = &gPlayerInfos[gScriptParams[0].iParam];
            char tex[16], model[16];
            ReadTextLabel(tex, 0x10);
            ReadTextLabel(model, 0x10);
            CollectParameters(1);
            (player->m_PlayerData.m_pPedClothesDesc)->Func_5bbef0(tex, model, gScriptParams[0].iParam);
            Func_4a15a0(HashKeyUpper(tex));
            return 0;
        }
        case 0x884: { // streamed script (id) registered by name for brain type 5
            CollectParameters(1);
            gScriptParams[0].iParam = (short)gStreamedScripts.Find((short)gScriptParams[0].iParam);
            char name[8];
            ReadTextLabel(name, 8);
            gBrains.AddNewStreamedScriptBrainForCodeUse((short)gScriptParams[0].iParam, name, 5);
            return 0;
        }
    }
    unsigned label = kCases_4762c0[command - 2100];
    if (label == 0x476331) // commands that do nothing
        return 0;
    return -1; // the table's remaining label is the default (-1) one: checked against the asm
}

extern unsigned char gClockDayOfWeek;                           // 0xbfd4c3
void Func_5a10a0(int handle, char on);                          // 0x5a10a0
int GetActualScriptThingIndex(int handle, unsigned char type);  // 0x488d00
int GetScriptThingHandle_488ad0(int index, unsigned char type); // 0x488ad0
CDecisionMakers* GetDecisionMakers();                           // 0x46d320
void SetEntryExitFlag4000ByName(const char* name, char on);     // 0x4425a0
int Func_4a2f50(CBox* a, CBox* b, CVector* c, int d);           // 0x4a2f50
extern unsigned short gScriptTextIndex;                         // 0xabc4d8 (current script text line)
extern float gHydraulics_6ce[4][10];                            // 0xcb9230 (Entity/Vehicle/AutomobileHydraulics.cpp; +0x18..+0x24: the four values of script 0x7f5)
class CEntity;
extern int gChainControl;                                                                // 0xc09ad8
extern char g_94bd45;                                                                    // 0x94bd45
extern char g_abbe20;                                                                    // 0xabbe20
int CGameLogic_IsCoopGameGoingOn();                                                      // 0x444000
CVector* Multiply3x3_MV(CVector* out, void* m, CVector* v);                              // 0x5b3260 rotation only
CVector* CrossProduct(CVector* out, const CVector* a, const CVector* b);                 // 0x5b3220
float FindGroundZFor2DCoord(float x, float y);                                           // 0x5829f0
void MarkPlaybackArea(CVector pos, float radius, CPhysical* vehicle, bool onlyVehicles); // 0x706960 (Train.cpp)
void ClearSpaceForMissionEntity_48bfe0(const CVector* pos, CEntity* e);                  // 0x48bfe0
extern float gTimeStep;                                                                  // 0xc0fd50
float GroundZ(float x, float y, float z, bool* found, CEntity** hit);                    // 0x582a50
static int VehHandle_478(CVehicle* v) {
    int i = (int)((CVehiclePoolSlot*)v - gVehiclePool->objects);
    return (i << 8) + gVehiclePool->GetFlagsByte(i);
}
// ---- commands 2010..2046 (part 1) ----
static inline float PF_s0(int i) { return gScriptParams[i].fParam; }
bool HasModelCdSize(int model);                           // 0x407a10 (Streaming.cpp)
void Func_746ac0(float x0, float x1, float y0, float y1); // 0x746ac0 (cdecl, sorted box)
unsigned int Func_625390(int a, int b);                   // 0x625390
int GetPedTypeBit(int pedType);                           // 0x6251d0 the ped type's bit
void Func_74ed20(int id, CVector* p);                     // 0x74ed20
void Func_41d800(CVehicle* a, CVehicle* b, float f);      // 0x41d800
extern CText gText;                                       // 0x949960
// ---- commands 2047..2099 (part 2) ----
extern float g_9408b8[6];               // 0x9408b8 a box: maximum x, y, z, then minimum x, y, z (owner: World.cpp, by the .data order)
bool IsBoatModel(int id);               // 0x4cfad0 (Models/ModelInfoClasses.cpp)
bool IsVehicleClass4_4cfbd0(int id);    // 0x4cfbd0 (bike model)
bool IsVehicleClass3_4cfb90(int id);    // 0x4cfb90 (heli model)
extern CPatrolRoute gScriptPatrolRoute; // 0xca6508
// commands 2000-2099; written lazily: a command not written yet stops at its original case label

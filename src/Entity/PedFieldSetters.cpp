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
extern char g_abbe21[6]; // 0xabbe21
extern int gPedTypeCounts_c9bf78[21]; // 0xc9bf78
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
CVector* Multiply3x3_VM(CVector* out, CVector* v, void* m); // 0x5b32c0 transposed rotation
// the original calls CTaskComplexGoToPointAndStandStillTimed's inline ctor out of line here (0x691db0):
// no inlining in this dispatcher keeps that copy emitted
#pragma inline_depth()
// commands 1400-1499; written lazily: a command not written yet stops at its original case label
void Func_570a10(unsigned short a, int b);                        // 0x570a10
bool Func_586790(CVector* pos, CZoneName name, int type); // 0x586790
void SetClumpPluginInt(void* obj, int v);                         // 0x767200
extern float gTimeStep;                                                                                              // 0xc0fd50
CVector* Multiply3x3_MV(CVector* out, CMatrix* m, CVector* v); // 0x5b3260 rotation only
extern const int g_8ba794;                   // 0x8ba794
int Func_6758b0(CVehicle* veh, int i); // 0x6758b0 the door of passenger i
extern unsigned char g_bfc49e; // 0xbfc49e (flag byte, no name yet)










// 0x498620
char CPedFieldSetters::Func_498620(char a0) {
    field_480->field_84 = a0 != 0;
    return a0 != 0;
}

// 0x498680
void CPedFieldSetters::Func_498680(float a0) { field_cc = a0; }

// 0x498690
void CPedFieldSetters::Func_498690(int a0) { field_30 = a0; }

// the list is in use; the first free entry takes the ped type param_2 (model -2 = by ped type)
// 0x498640
void tUserList::Func_498640(unsigned int param_2) {
    tUserList* param_1 = this;
    bool bVar1;
    int iVar2;

    iVar2 = 0;
    param_1->m_bUseList = 1;
    bVar1 = false;
    do {
        if (bVar1) {
            return;
        }
        if (param_1->m_UserTypes[iVar2] == -1) {
            param_1->m_UserTypes[iVar2] = 0xfffffffe;
            param_1->m_UserTypesByPedType[iVar2] = param_2;
            bVar1 = true;
        }
        iVar2 = iVar2 + 1;
    } while (iVar2 < 4);
    return;
}

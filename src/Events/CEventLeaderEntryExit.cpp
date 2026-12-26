// Boundary: unproven: objmap low confidence; split by CEventLeaderEntryExit object (RTTI class row, objmap low confidence) with the CEvent and CTaskSimpleUninterruptable one-liners at its start.
#define CEVENTLEADERENTRYEXIT_CTOR_OUT_OF_LINE // 0x440b90 is the out-of-line constructor (the header inlines it elsewhere)
#include "Common.h"
#include "Maths.h"
#include "Matrix.h"
#include "DataGlobals.h"
#include "QuadTreeNode.h"
#include "EntryExit.h"
#include "Rect.h"
#include <math.h>
#include <string.h>
#include <stdlib.h>
// 0x440b90-0x4437ab: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "events/EventClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include "Pool.h"
#include <new>
#include "Zone.h"
#include "DataGlobalsC.h"
#include "EntryExitManager.h"
#include "HudDraw.h"
#include "PedPopulation.h"
#include "Streaming.h"
#include "RenderList.h"


struct PoolSlot_4422e0;





// 0x440b90
CEventLeaderEntryExit::CEventLeaderEntryExit(CPed* ped) : CEventAreaCodes(ped) {}

// the deleting destructor of the inline ~CEventLeaderEntryExit (its own unit in the original: this file has the ctor)
// 0x440c70 target: ??_GCEventLeaderEntryExit@@UAEPAXI@Z


// 0x440bb0
bool CEvent::HasEditableResponse() { return false; }

// 0x440bc0
CEntity* CEvent::GetSourceEntity() { return 0; }

// 0x440be0
int CEventLeaderEntryExit::GetEventType() { return 77; }

// 0x440bf0
int CEventLeaderEntryExit::GetLifeTime() { return 0; }

// 0x440c60
bool CEventLeaderEntryExit::CanBeInterruptedBySameEvent() { return true; }

// 0x440ca0
int CEventAreaCodes::GetEventPriority() { return 55; }

// 0x440cc0
CTaskSimpleUninterruptable::CTaskSimpleUninterruptable() {}

// CTaskSimple's inline virtuals (Task.h), emitted here
// 0x440ce0 target: ?GetSubTask@CTaskSimple@@UAEPAVCTask@@XZ
// 0x440cf0 target: ?IsSimple@CTaskSimple@@UAE_NXZ
// 0x440d00 target: ?SetPedPosition@CTaskSimple@@UAE_NPAX@Z

// 0x440d20
CTask* CTaskSimpleUninterruptable::Clone() { return new CTaskSimpleUninterruptable(); }

// 0x440d70
int CTaskSimpleUninterruptable::GetTaskType() { return 201; }

// 0x440d80
bool CTaskSimpleUninterruptable::MakeAbortable(CPed*, int priority, CEvent*) {
    // The original writes the comparison into AL without clearing the upper bytes.
    char abort = priority == 2;
    return *(bool*)&abort;
}

// 0x440d90
bool CTaskSimpleUninterruptable::ProcessPed(CPed* p) { return false; }

// 0x440da0 target: ??_GCTaskSimpleUninterruptable@@UAEPAXI@Z

// 0x440dd0
// A thiscall member of an unidentified class: this + index * 8, the address of an 8-byte element; no caller
void* __fastcall Func_440dd0(char (*self)[8], int, int a0) { return self[a0]; }

// 0x440df0
char WeAreInInteriorTransition() { return gEntryExitState != 0; }

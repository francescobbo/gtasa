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
// Script-side accessors and small helpers at 0x4756e0-0x475930 (CBrains::CheckIfNewEntityNeedsScript, CPed::SetBit22,
// CCameraFieldAccessors, CStreamedScripts::Func_475840, ClearStreamedScriptFlag). Boundary: unproven: the address run
// is the start of the object that continues in StreamedScripts.cpp; split by address.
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
// 0x4756e0
void CBrains::CheckIfNewEntityNeedsScript(CEntity* e, char type, int) { // the third argument is passed but not read
    unsigned char i = 0;
    bool started = false;
    if (!type) {
        unsigned flags = ((CPed*)e)->m_nThirdPedFlags;
        if (flags & 0x800000)
            return;
        if (flags & 0x1000000)
            return;
    } else if (((CObject*)e)->m_objectFlags & 0x300000)
        return;
    for (; i < 0x46; i++) {
        if (started)
            return;
        tScriptForBrains* r = &m_aScriptForBrains[i];
        if (r->m_TypeOfBrain != type || r->m_PedModelOrPedGeneratorIndex != e->m_modelIndex)
            continue;
        float f = (rand() & 0xffff) * 3.0517578125e-05;
        if ((int)(f * 100.0) < (unsigned short)r->m_PercentageChance) {
            started = true;
            StartOrRequestNewStreamedScriptBrain(i, e, type, 1);
        }
    }
}

// 0x4757b0
float Func_4757b0(float a0, float a1) { return pow(a0, a1); }

// name from behaviour: an out-of-line pow(a, b); 0x4757b0 is an identical copy
// 0x4757d0
float PowOutOfLine(float a0, float a1) { return pow(a0, a1); }

// 0x4757f0
void CCameraFieldAccessors::Func_4757f0(CCameraFieldAccessors* p0) {
    field_50 = p0->field_0;
    field_54 = p0->field_4;
    field_58 = p0->field_8;
}

// 0x475840
char* CStreamedScripts::Func_475840(int a0) { return entries[a0].m_StreamedScriptMemory; }

// 0x475850
void CPed::SetBit22(unsigned char a0) { bKindaStayInSamePlace = a0; }

void ClearModelFlag4(int id); // 0x40a130
// 0x475880
void CCameraFieldAccessors::Func_475880(int a0) { field_29c = a0; }

// 0x475890
int CCameraFieldAccessors::Func_475890() { return field_c; }

// 0x4758c0
void ClearStreamedScriptFlag(int script) { ClearModelFlag4(script + 26230); }

// 0x4758e0
CCameraFieldAccessors* CCameraFieldAccessors::InitSixFields(int a0, int a1, int a2, int a3, int a4, int a5) {
    field_0 = a0;
    field_4 = a1;
    field_c = a3;
    field_8 = a2;
    field_10 = a4;
    field_14 = a5;
    return this;
}

// 0x475910
void CCameraFieldAccessors::Func_475910(CCameraFieldAccessors* p0) {
    field_14 = p0->field_0;
    field_18 = p0->field_4;
    field_1c = p0->field_8;
}

extern int gOpenSequence;     // 0x946bb8 (the sequence being built, -1 none)
// the named-anim task commands (0x605, 0x812, 0x88a, 0xa1a): ped, anim, block, then blend, loop, lock x,
// lock y, lock final frame, time (0x88a: two more flags); 0xa1a wraps it as a secondary task (slot 4)

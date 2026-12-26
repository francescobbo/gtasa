#include <string.h>
// 0x479eb0-0x47a1b1: trivial virtual overrides
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Task.h"
#include "AnimManager.h"
#include "tasks/TaskSimpleClasses.h"
#include "Camera.h"
#include "BaseModelInfo.h"
#include "Timer.h"
#include "ModelAnimEntry.h"
#include "GangWars.h"
#include "TheScripts.h"
#include "TaskSimpleSetCharIgnoreWeaponRangeFlag.h"
CModelAnimEntry gScriptAttachedAnimGroups[8]; // 0xabc1c0
// Small out-of-line accessors recovered from retail; original owning type is unestablished.

// 0x479eb0
CTaskSimpleSetCharIgnoreWeaponRangeFlag::CTaskSimpleSetCharIgnoreWeaponRangeFlag(char a0) { field_8 = a0; }

// 0x479ed0
CTask* CTaskSimpleSetCharIgnoreWeaponRangeFlag::Clone() { return new CTaskSimpleSetCharIgnoreWeaponRangeFlag(field_8); }

// 0x479f30
int CTaskSimpleSetCharIgnoreWeaponRangeFlag::GetTaskType() { return 1033; }

// 0x479f40
bool CTaskSimpleSetCharIgnoreWeaponRangeFlag::MakeAbortable(CPed* a, int b, CEvent* c) { return false; }

// 0x479fb0
int CTheScripts::InitialiseSpecialAnimGroup(unsigned short a0) {
    gScriptAttachedAnimGroups[a0].model = -1;
    gScriptAttachedAnimGroups[a0].name[0] = 0;
    return a0 + a0 * 4 + (a0 + a0 * 4) + (a0 + a0 * 4 + (a0 + a0 * 4));
}

// 0x479fe0
void InitScriptRecords() {
    // a narrow counter: an int one makes MSVC unroll the loop into 16 absolute stores
    for (unsigned short i = 0; i < 8; ++i) {
        gScriptAttachedAnimGroups[i].model = -1;
        gScriptAttachedAnimGroups[i].name[0] = 0;
    }
}

// remembers (model, anim file name) unless already there
// 0x47a000
void AddModelAnim(int model, const char* name) {
    int i = 0;
    int fr = -1;
    for (; i < 8; i++) {
        if (gScriptAttachedAnimGroups[i].model == model) {
            if (!strcmp(gScriptAttachedAnimGroups[i].name, name))
                return;
        } else if (gScriptAttachedAnimGroups[i].model == -1)
            fr = i;
    }
    if (fr != -1) {
        gScriptAttachedAnimGroups[fr].model = model;
        strcpy(gScriptAttachedAnimGroups[fr].name, name);
    }
}

// gives the model another anim file; false when it already uses that block
// 0x47a0a0
bool SetModelAnimFile(int model, const char* name) {
    CBaseModelInfo* mi = gModelInfos[model];
    int previous = mi->GetAnimFileIndex();
    int requested = CAnimManager::GetAnimationBlockIndex(name);
    if (previous == requested)
        return false;
    mi->SetAnimFile(name);
    mi->ConvertAnimFileIndex();
    return true;
}

// 0x47a0f0
void SwapScriptFloats(float* left, float* right) {
    float value = *left;
    *left = *right;
    *right = value;
}

// 0x47a110
int CCamera::VectorTrackRunning() {
    if ((float)gTimeMs <= m_fTrackLinearEndTime) {
        return 1;
    }
    return 0;
}

// 0x47a150
int CCamera::VectorMoveRunning() {
    if ((float)gTimeMs <= m_fMoveLinearEndTime) {
        return 1;
    }
    return 0;
}

// 0x47a190 target: ??_GCTaskSimpleSetCharIgnoreWeaponRangeFlag@@UAEPAXI@Z

// 0x479f80
float CGangWars::GetTerritoryUnderControlPercentage() { return CGangWars::TerritoryUnderControlPercentage; }

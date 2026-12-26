// Boundary: unproven: objmap low confidence (one object 0x61aec0-0x624ec0 per objmap); address run, named by dominant class
#define CEVENT_DTOR_OUT_OF_LINE // the original calls the CEvent dtor (0x4b3770) from these
#define CEVENTESCALATOR_CTOR_INLINE // the original inlines the CEventEscalator ctor into Clone
#define CEVENT_CTOR_OUT_OF_LINE // the original calls the CEvent ctor (0x4b3720) in CEventEscalator::Clone
#include "Ped.h"
#include "PedGroup.h"
#include "PedObstacleRouting.h"
#include "DamageCalc.h"
#include "AttractorScanner.h"
#include "EntityScanner.h"
#include "IkMgr.h"
#include "Fx.h"
#include "PedAttractorManager.h"
#include "TaskManager.h"
#include "EventGroup.h"
#include "Event.h"
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <string.h>
#include "PedIntelligence.h"
#include "tasks/TaskSimpleClasses.h"
#include "PedGroup.h"
#include "events/EventClasses.h"
#include "Task.h"
#include "Timer.h"
#include "tasks/TaskTimer.h"
#include "DecisionMakers.h"
#include "Pool.h"
#include "tasks/TaskComplexClasses.h"
#include "Pool.h"
#include "InterestingEvents.h"
#include "DecisionChoice.h"
#include "Camera.h"
#include "World.h"
#include "DataGlobalsC.h"
#include "Decision.h"
#include "PedIntelligenceProcess.h"
const char* gPedDecisionFiles_945728[5] = {"m_empty.ped", "m_norm.ped", "m_tough.ped", "m_weak.ped", "m_steal.ped"}; // 0x945728
const char* gGroupDecisionFiles_94573c[1] = {"MISSION.grp"}; // 0x94573c
// 0x61bb76-0x622500: trivial functions
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.


// ---- decisions (see the loaders at 0x623cd0, 0x5dcab0)
unsigned char gDecisionMakerTypes[20]; // 0xc97e28 type of each maker

// the scanner's 16 entities and its closest one released
// 0x61c7d0
void CTaskTimerData::Start(int a0) {
    start = gTimeMs;
    length = a0;
    set = 1;
}


// 0x61c830
void CDecision::Reset() {
    for (int i = 0; i < 6; i++) {
        types[i] = -1;
        memset(probs[i], 0, sizeof(probs[i]));
        memset(flags[i], 0, sizeof(flags[i]));
    }
}


// 0x61c860
void CDecision::FromArrays(const int* tasks, const float* p, const int* f, const float* unused) {
    for (int i = 0; i < 6; i++) {
        types[i] = tasks[i];
        for (int j = 0; j < 4; j++)
            probs[i][j] = (unsigned char)(int)*p++;
        flags[i][0] = f[0] != 0;
        flags[i][1] = f[1] != 0;
        f += 2;
    }
}

// the response into the first unused slot (type -1, no weights, no flags)

// 0x61c8f0
void CDecision::Func_61c8f0(int task, const float* p, const int* f) {
    for (int i = 0; i < 6; i++) {
        if (types[i] != -1)
            continue;
        int j;
        for (j = 0; j < 4; j++)
            if (probs[i][j] > 0)
                goto next;
        int k;
        for (k = 0; k < 2; k++)
            if (flags[i][k])
                break;
        if (k < 2)
            goto next;
        if (i == -1)
            return;
        types[i] = task;
        for (j = 0; j < 4; j++)
            probs[i][j] = (unsigned char)(int)p[j];
        flags[i][0] = f[0] != 0;
        flags[i][1] = f[1] != 0;
        return;
    next:;
    }
}


// 0x61c9a0
void CDecision::Set(const CDecision* src) {
    for (int i = 0; i < 6; i++) {
        types[i] = src->types[i];
        for (int j = 0; j < 4; j++)
            probs[i][j] = src->probs[i][j];
        flags[i][0] = src->flags[i][0];
        flags[i][1] = src->flags[i][1];
    }
}

// the preferred type if listed, else one picked at random by the cumulative probabilities;
// 200 / -1 when none

// 0x61caa0
void CDecisionChoice::Choose(int preferred, short* type, int* index) {
    *type = 200;
    *index = -1;
    if (preferred != -1) {
        for (int i = 0; i < count; i++)
            if (preferred == types[i]) {
                *type = (short)types[i];
                *index = i;
                break;
            }
    }
    if (200 != *type)
        return;
    float r = (float)(rand() / 32767.0);
    float lo = 0.0f;
    float hi = 1.0f;
    r = (hi - lo) * r + lo;
    for (int i = 0; i < count; i++)
        if (cum[i] >= r) {
            *type = (short)types[i];
            *index = i;
            return;
        }
}


// 0x61cb60
void CDecisionMakers::Func_61cb60() { LoadEventMap(eventMap, "PedEvent.txt"); }

// ---- 0x61cbc0
// the intelligence's health/anger tracker (+0x174): events when the ped's health (or a mission
// ped's vehicle health) or the anger level crosses a threshold since the last call

// 0x61cb80
void Func_61cb80(int index, char* out) { sprintf(out, gPedDecisionFiles_945728[index]); }


// 0x61cba0
void Func_61cba0(int index, char* out) { sprintf(out, gGroupDecisionFiles_94573c[index]); }


// 0x61ca30
void CDecisionChoice::Func_61ca30(const int* src, const unsigned char* weights, int param_4) {
    float* pfAcc;
    float* pfVar4;
    int iVar5;

    iVar5 = 0;
    // the original keeps the running sum in the param_4 slot (sic: dead after the count store)
    pfAcc = (float*)&param_4;
    *pfAcc = 0.0f;
    count = param_4;
    if (0 < param_4) {
        do {
            types[iVar5] = src[iVar5];
            *pfAcc = (float)weights[iVar5] + *pfAcc;
            iVar5 = iVar5 + 1;
            cum[iVar5 - 1] = *pfAcc;
        } while (iVar5 < count);
    }
    iVar5 = 0;
    if (0 < count) {
        pfVar4 = cum;
        do {
            iVar5 = iVar5 + 1;
            *pfVar4 = *pfVar4 * (1.0f / *pfAcc);
            pfVar4 = pfVar4 + 1;
        } while (iVar5 < count);
    }
    return;
}


// 0x61c7f0
bool __stdcall Func_61c7f0(CPed* ped) {
    bool r = true;
    if (ped->m_createdBy != 2 && (ped->m_nPedFlags & 0x100))
        r = false;
    return r;
}

// CDecision::Reset is in this file: the original inlines it into ClearEventResponse (same object), so the caller moved here.
// 0x6209c0
void CDecisionMakers::ClearEventResponse(int index, int event) {
    makers[index].decisions[eventMap[event]].Reset();
}

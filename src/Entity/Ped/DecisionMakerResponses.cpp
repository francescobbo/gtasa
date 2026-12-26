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
#include <math.h>
#include <string.h>
#include "PedIntelligence.h"
#include "tasks/TaskSimpleClasses.h"
#include "PedGroup.h"
#include "events/EventClasses.h"
#include "Task.h"
#include "DecisionMakers.h"
#include "Pool.h"
#include "tasks/TaskComplexClasses.h"
#include "Pool.h"
#include "InterestingEvents.h"
#include "DataGlobalsC.h"
#include "Pools.h"
#include "DecisionChoice.h"
#include "Camera.h"
#include "World.h"
#include "Decision.h"
#include "PedIntelligenceProcess.h"
// Declarations the other pieces of the old Entity/Ped/PedIntelligenceCore.cpp had at file level.
unsigned char g_c97e64[20]; // 0xc97e64
// 0x61bb76-0x622500: trivial functions
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.


// the scanner's 16 entities and its closest one released
// 0x6205d0
CDecision::CDecision() {
    for (int i = 0; i < 6; i++) {
        types[i] = -1;
        memset(probs[i], 0, sizeof(probs[i]));
        memset(flags[i], 0, sizeof(flags[i]));
    }
}

// whether the ped's decision maker (-1: the ped default, -2: default 2) has a response for
// any of the events
// a response picked from the decision: the listed ones (not -1, not ex1..ex3, flag set, weight in
// column > 0) weighted by their column byte; the choice always gets 6 entries (the unused ones
// type 200 weight 0), out2 -1

// name by behaviour: CDecision::MakeDecision
// 0x620600
void CDecision::MakeDecision(int column, char inVehicle, int ex1, int ex2, int ex3, int preferred, short* type, short* out2) {
    CDecisionChoice choice;
    unsigned char w[6];
    int cand[6];
    unsigned char indices[6]; // Original candidate indices, unused after filtering. Keeps the loop counter live for matching.
    for (int k = 0; k < 6; k++) {
        choice.types[k] = 200;
    }
    for (int k = 0; k < 6; k++)
        choice.cum[k] = 0.0f;
    for (int k = 0; k < 6; k++) {
        cand[k] = 200;
        w[k] = 0;
    }
    int n = 0;
    int veh = inVehicle != 0;
    for (int i = 0; i < 6; i++) {
        unsigned char b = probs[i][column];
        if (b && types[i] != -1 && types[i] != ex1 && types[i] != ex2 && types[i] != ex3 && flags[i][veh]) {
            cand[n] = types[i];
            w[n] = b;
            indices[n] = (unsigned char)i;
            n++;
        }
    }
    *type = 200;
    if (n > 0) {
        choice.count = 6;
        float total = 0.0f;
        for (int k = 0; k < choice.count; k++) {
            choice.types[k] = cand[k];
            total = (float)w[k] + total;
            choice.cum[k] = total;
        }
        for (int k = 0; k < choice.count; k++)
            choice.cum[k] = choice.cum[k] * (1.0f / total);
        int index;
        choice.Choose(preferred, type, &index);
    }
    *out2 = -1;
}


// 0x6207d0
bool CDecisionMakers::HasResponse(CPed* ped, int* events, int n) {
    int dm = ped->m_intelligence->m_nDecisionMakerType;
    bool found = false;
    int i = 0;
    while (i < n && !found) {
        int d = eventMap[events[i]];
        i++;
        found = false;
        CDecision* dec;
        if (dm == -2)
            dec = &default2.decisions[d];
        else if (dm == -1)
            dec = ped->m_createdBy == 2 ? &default1.decisions[d] : &default0.decisions[d];
        else
            dec = &makers[dm].decisions[d];
        for (int k = 0; k < 6; k++)
            if (dec->types[k] != 200) {
                found = true;
                break;
            }
    }
    return found;
}


// 0x6208d0
void CDecisionMakers::Remove(int i) {
    if (g_c97e64[i]) {
        if (!gDecisionMakerTypes[i]) {
            ObjectPool<CPed>* pool = gPedPool;
            for (int k = pool->size; k--;) {
                if (pool->flags[k].free)
                    continue;
                CPed* ped = ((CPed*)(&pool->objects[k]));
                if (!ped)
                    continue;
                CPedIntelligence* intel = ped->m_intelligence;
                if (intel->m_nDecisionMakerType == i)
                    intel->SetPedDecisionMakerType((signed char)ped->m_pedStats->m_nDefaultDecisionMaker);
            }
            g_c97e64[i] = 0;
            gDecisionMakerTypes[i] = 0;
            field_0--;
            return;
        }
        for (int k = 0; k < 8; k++) {
            CPedGroupIntelligence* g = &gPedGroups[k].intel;
            if (gPedGroupActive[k] && i == g->m_iDecisionMaker)
                g->Func_612d90(-1);
        }
        g_c97e64[i] = 0;
        gDecisionMakerTypes[i] = 0;
        field_0--;
    }
}

// CPedIntelligence: tasks, events, scanners and the +0x18c sub-object reset

// a response added to the maker's decision for the event

// 0x620a10
void CDecisionMakers::Func_620a10(int index, int event, int task, float* p, int* f) {
    makers[index].decisions[eventMap[event]].Func_61c8f0(task, p, f);
}

// the ped's last collision (+0xd8 impulse, +0xdc entity, +0xe0 normal, +0xec point, +0xf8 piece)
// turned into collision / damage events, then a player's rumble with a sound event

// 0x620740
void CDecisionChoice::Func_620740() {
    unsigned char* pbVar1;
    float* pfVar3;
    int iVar4;
    unsigned int local_28[6];
    unsigned char local_10[8];
    float local_8;

    local_8 = 0.0;
    local_8 = 0.0;
    local_10[4] = 0;
    local_10[5] = 0;
    local_28[0] = 200;
    local_28[1] = 200;
    local_28[2] = 200;
    local_28[3] = 200;
    local_28[4] = 200;
    local_28[5] = 200;
    iVar4 = 0;
    local_10[0] = 1;
    local_10[1] = 0;
    local_10[2] = 0;
    local_10[3] = 0;
    count = 6;
    do {
        types[iVar4] = local_28[iVar4];
        pbVar1 = local_10 + iVar4;
        local_8 = (float)*pbVar1 + local_8;
        cum[iVar4] = local_8;
        ++iVar4;
    } while (iVar4 < count);
    iVar4 = 0;
    if (0 < count) {
        pfVar3 = cum;
        do {
            iVar4 = iVar4 + 1;
            *pfVar3 = *pfVar3 * (1.0 / local_8);
            pfVar3 = pfVar3 + 1;
        } while (iVar4 < count);
    }
    return;
}

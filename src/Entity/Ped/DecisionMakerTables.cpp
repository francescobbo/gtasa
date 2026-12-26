// Boundary: unproven: objmap low confidence (0x624f50 run is one object; 0x622500-0x623985 is a unit-row range); address run, named by dominant class
#include <math.h>
#include "DataGlobals.h"
#include "DecisionMakers.h"
#include "PedGroup.h"
#include "TaskManager.h"
#include "EventGroup.h"
#include "Ped.h"
#include "Task.h"
#include "PedIntelligence.h"
#include "events/EventClasses.h"
#include "EventEditableResponse.h"
#include "tasks/TaskSimpleClasses.h"
#include "AttractorScanner.h"
#include "EventScanner.h"
#include "PedIntelligence.h"
#include "DataGlobalsC.h"
// 0x622500-0x623985: trivial functions
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.

#include "PedSlots.h"
#include "AEAudioUtility.h"
#include "PedObstacleRouting.h"
#include "Decision.h"
#include "PedScanners.h"
// Declarations the other pieces of the old Entity/Ped/PotentialCollisionScanner.cpp had at file level.


static inline CVector* GetPosition_4701d0(CPlaceable* p) { return p->m_matrix ? &p->m_matrix->pos : (CVector*)&p->m_placement; } // as 0x4701d0 (a thiscall), inlined
// Name by behaviour: CDecisionMakerTypes::MakeDecision(CPed*, ...) (our class: CDecisionMakers)
// 0x6233e0
void CDecisionMakers::MakeDecision(CPed* ped, int type, int rel, bool inVehicle, int t0, int t1, int t2, int t3, int a, short* out1, short* out2) {
    int dm;
    if ((char)a)
        dm = ped->m_intelligence->m_nDecisionMakerTypeInGroup;
    else
        dm = ped->m_intelligence->m_nDecisionMakerType;
    int d = eventMap[type];
    *out1 = 200;
    *out2 = -1;
    if (dm == -2)
        default2.decisions[d].MakeDecision(rel, inVehicle, t0, t1, t2, t3, out1, out2);
    else if (dm == -1) {
        if (ped->m_createdBy == 2)
            default1.decisions[d].MakeDecision(rel, inVehicle, t0, t1, t2, t3, out1, out2);
        else
            default0.decisions[d].MakeDecision(rel, inVehicle, t0, t1, t2, t3, out1, out2);
    } else
        makers[dm].decisions[d].MakeDecision(rel, inVehicle, t0, t1, t2, t3, out1, out2);
}

// a group's response to an event type: from its decision maker (group +0x2c8), else the fifth
// default (+0x2d0 == 1) or the fourth

// Name by behaviour: CDecisionMakerTypes::MakeDecision(CPedGroup*, ...) (an overload: distinct name here)
// 0x6234f0
short CDecisionMakers::MakeGroupDecision(void* group, int type, int rel, bool inVehicle, int t0, int t1, int t2, int t3) {
    int d = eventMap[type];
    CPedGroup* g = (CPedGroup*)group;
    int dm = g->intel.m_iDecisionMaker;
    short out1 = 200;
    short out2;
    if (dm == -1) {
        if (g->field_2d0 == 1)
            default4.decisions[d].MakeDecision(rel, inVehicle, t0, t1, t2, t3, &out1, &out2);
        else
            default3.decisions[d].MakeDecision(rel, inVehicle, t0, t1, t2, t3, &out1, &out2);
        return out1;
    }
    makers[dm].decisions[d].MakeDecision(rel, inVehicle, t0, t1, t2, t3, &out1, &out2);
    return out1;
}

// the object scanner's construction (CObjectScanner vtable 0x8b7ab0)

// 0x6235b0
int CDecisionMakers::Add(const CDecision* src, unsigned char type, unsigned char group) {
    unsigned short first = group ? 15 : 0, last = group ? 20 : 15;
    for (int i = first; i < last; i++) {
        if (g_c97e64[i])
            continue;
        g_c97e64[i] = 1;
        gDecisionMakerTypes[i] = type;
        for (int k = 0; k < 41; k++)
            makers[i].decisions[k].Set(&src[k]);
        field_0++;
        return i;
    }
    return -1;
}


// 0x623650
int CDecisionMakers::Func_623650(int a0, int a1, int a2) {
    if (a0 == -1) {
        if (!a1) {
            return Add(default1.decisions, 0, a2);
        }
        return Add(default4.decisions, a1, a2);
    } else {
        return Add(makers[a0].decisions, a1, a2);
    }
}

// ---- CPedIntelligence ctor (its scanners are members, their ctors inline)
// behavioural (the original also sets up an EH frame for the sub-objects)

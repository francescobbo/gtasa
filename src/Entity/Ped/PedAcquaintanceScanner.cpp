#define CEVENT_BADLYLIT_CTOR_FORCEINLINE // 0x623150 inlines the BadlyLit event ctor, as in the original
// Boundary: unproven: objmap low confidence (0x624f50 run is one object; 0x622500-0x623985 is a unit-row range); address run, named by dominant class
#include <math.h>
#include "DataGlobals.h"
#include <new>
#include "DecisionMakers.h"
#include "Object.h"
#include "PedGroup.h"
#include "EventHandler.h"
#include "TaskManager.h"
#include "EventGroup.h"
#include "Ped.h"
#include "Task.h"
#include "PedIntelligence.h"
#include "events/EventClasses.h"
#include "events/AcquaintancePedHateBadlyLitInline.h"
#include "EventEditableResponse.h"
#include "tasks/TaskSimpleClasses.h"
#include "BaseModelInfo.h"
#include "ColModel.h"
#include "AttractorScanner.h"
#include "ColSphere.h"
#include "EventScanner.h"
#include "PedIntelligence.h"
#include "Timer.h"
#include "Sector.h"
#include "Scripted2dEffects.h"
#include "DataGlobalsC.h"
// 0x622500-0x623985: trivial functions
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.

#include "PedSlots.h"
#include "AEAudioPlatform.h"
#include "AEAudioUtility.h"
#include "PedObstacleRouting.h"
#include "Decision.h"
#include "PedScanners.h"
// Declarations the other pieces of the old Entity/Ped/PotentialCollisionScanner.cpp had at file level.

// ---- decision makers: add (see 0x5dcab0)

static inline CVector* GetPosition_4701d0(CPlaceable* p) { return p->m_matrix ? &p->m_matrix->pos : (CVector*)&p->m_placement; } // as 0x4701d0 (a thiscall), inlined
// 0x623150
bool CPedAcquaintanceScanner::Func_623150(CPed* ped, int type, CPed* other) {
    bool added = false;
    switch (type) {
        case 0: {
            CEventAcquaintancePedRespect ev(other);
            added = ped->m_intelligence->AddEvent(&ev, 0) != 0;
            break;
        }
        case 1: {
            CEventAcquaintancePedLike ev(other);
            added = ped->m_intelligence->AddEvent(&ev, 0) != 0;
            break;
        }
        case 2: {
            if (other->m_pedType != 6)
                break;
            CEventSeenCop ev(other);
            added = ped->m_intelligence->AddEvent(&ev, 0) != 0;
            break;
        }
        case 3: {
            CEventAcquaintancePedDislike ev(other);
            added = ped->m_intelligence->AddEvent(&ev, 0) != 0;
            break;
        }
        case 4: {
            float f = ped->m_intelligence->CanSeeEntityWithLights(other, 0);
            if (f > 0.0f) {
                if (gCheatActive[15] || (IsPlayerInSpecialArea() && Func_620010(ped, other))) {
                    CEventAcquaintancePedHate ev(other);
                    CPedGroup* g = FindPedGroupOf(ped);
                    if (g) {
                        ev.field_e = 0x5de;
                        added = g->intel.AddEvent(&ev);
                    } else {
                        ev.field_e = 1000;
                        added = ped->m_intelligence->GetEventGroup()->Add(&ev, 0) != 0;
                    }
                } else {
                    CEventAcquaintancePedHate ev(other);
                    added = ped->m_intelligence->AddEvent(&ev, 0) != 0;
                }
            } else if (f < 0.0f) {
                CVector pos(0.0f, 0.0f, 0.0f);
                CEventAcquaintancePedHateBadlyLit ev(other, -1, &pos);
                added = ped->m_intelligence->AddEvent(&ev, 0) != 0;
            }
            break;
        }
        default:
            added = false;
            break;
    }
    return added;
}

// a ped's response to an event type: from its decision maker (intelligence +0xb4, or +0xb8 when
// a is set): -2 the third default, -1 the mission (createdBy 2) or random-ped default

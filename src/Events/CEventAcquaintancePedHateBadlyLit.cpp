// Boundary: unproven (objmap low confidence for 0x4b3370-0x4c0b10): split by class, CEventAcquaintancePedHateBadlyLit.

#include "Common.h"
#include "Pad.h"
#include <math.h>
#include "DataGlobals.h"
#include "ColSphere.h"
#include "DecisionMakers.h"
#include "EventHandler.h"
#include "EventGroup.h"
#include "Ped.h"
#include "IkMgr.h"
#include "Vehicle.h"
#include "C2dEffect.h"
#include "Object.h"
#include <stdlib.h>
#include "Event.h"
#include "EventIntSlot.h"
#include "EventEditableResponse.h"
#include "Pool.h"
#include "events/EventClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "Task.h"
#include "Matrix.h"
#include "Weapon.h"
#include "tasks/TaskSimpleClasses.h"
#include "PedIntelligence.h"
#include "Vector2D.h"
#include "DelayedEvent.h"
#include "MeleeCombo.h"
#include "DamageCalc.h"
#include "PedGroup.h"
#include "Placeable.h"
#include "PlayerInfo.h"
#include "PlayerPed.h"
#include "Bike.h"
#include "Automobile.h"
#include "Wanted.h"
#include "Timer.h"
#include "BaseModelInfo.h"
#include "ColModel.h"
#include "World.h"
#include "AnimBlendAggregate.h"
#include "PedObstacleRouting.h"
#include "PedPopulation.h"
#include "Weather.h"
extern char gCheatActive[0x5c]; // 0x9e0c58
extern ObjectPool<CEventPoolSlot>* g_eventPool; // 0xc018c4
extern float gAcquaintanceScannerThresholdDotProduct; // 0xc97e7c (a facing threshold)
extern float gGunShotWhizzedByThresholdDist; // 0x9158ac
float LimitAngle(float);                                                                // 0x54ca40
// placeholders for the ped / task-manager calls the events make (names from behaviour where noted)
int RandomRange(int lo, int hi);                                // 0x407320 random int in [lo, hi)
extern const int gStaticCounterStuckCount;                                      // 0x8b764c
#define INTEL(p) (((CPed*)(p))->GetIntelligence())
#define TASKMGR(p) (&INTEL(p)->m_TaskMgr)
#define ALIVE(p) (((CPed*)(p))->IsAlive())
extern float gRain;     // 0xd0d074
void FlushInformFriendsEvents();        // 0x4b3a70
void FlushInformGroupEvents();        // 0x4b3c00

void FlushInformFriendsEvents();
void FlushInformGroupEvents();

// 0x4b7310
bool CEventAcquaintancePedHateBadlyLit::AffectsPed(void* p) {
    CPed* ped = (CPed*)p;
    if (!m_AcquaintancePed || ped->m_pFire || !ped->IsAlive() || !m_AcquaintancePed->IsAlive() || PedsInSameGroup(ped, m_AcquaintancePed))
        return false;
    CEvent* cur = ped->GetIntelligence()->GetEventHandler()->history.GetCurrentEvent();
    if (cur && cur->GetEventType() == 0x3f && cur->GetSourceEntity() == GetSourceEntity()) {
        CEventAcquaintancePedHateBadlyLit* e = (CEventAcquaintancePedHateBadlyLit*)cur;
        if (m_startTimeInMs - e->m_startTimeInMs < 2000)
            return false;
        float dz = m_point.z - e->m_point.z;
        float dy = m_point.y - e->m_point.y;
        float dx = m_point.x - e->m_point.x;
        if (dz * dz + dy * dy + dx * dx < 1.0f)
            return false;
        return true;
    }
    return true;
}

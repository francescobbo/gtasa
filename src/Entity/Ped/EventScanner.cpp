// Boundary: unproven: objmap low confidence (one object 0x61aec0-0x624ec0 per objmap); address run, named by dominant class
#define CEVENT_DTOR_OUT_OF_LINE // the original calls the CEvent dtor (0x4b3770) from these
#define CEVENTESCALATOR_CTOR_INLINE // the original inlines the CEventEscalator ctor into Clone
#define CEVENT_CTOR_OUT_OF_LINE // the original calls the CEvent ctor (0x4b3720) in CEventEscalator::Clone
#include "Ped.h"
#include <float.h>
#include "ColPoint.h"
#include "Maths.h"
#include "PedGroup.h"
#include "Clothes.h"
#include "Common.h"
#include <new>
#include "AnimBlendAggregate.h"
#include "PedObstacleRouting.h"
#include "DamageCalc.h"
#include "AttractorScanner.h"
#include "EntityScanner.h"
#include "Vehicle.h"
#include "Object.h"
#include "IkMgr.h"
#include "Fx.h"
#include "PedAttractorManager.h"
#include "EventHandler.h"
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
#include "FireMgr.h"
#include "events/EventClasses.h"
#include "Task.h"
#include "Timer.h"
#include "DecisionMakers.h"
#include "RwCamera.h"
#include "Pool.h"
#include "Bike.h"
#include "tasks/TaskComplexClasses.h"
#include "BaseModelInfo.h"
#include "ColModel.h"
#include "Pool.h"
#include "InterestingEvents.h"
#include "LoadMonitor.h"
#include "Sector.h"
#include "Scripted2dEffects.h"
#include "AnimBlock.h"
#include "DataGlobalsC.h"
#include "Pools.h"
#include "DecisionChoice.h"
#include "Camera.h"
#include "Cam.h"
#include "rw_api.h"
#include "World.h"
#include "events/EventGlobalGroup.h"
#include "PedIntelligenceProcess.h"
// 0x61bb76-0x622500: trivial functions
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.


// the next free CPedIntelligence slot (0x294), marked used with a new generation
// a stuck counter (+0x274) while the simplest task (types 900 / 926 with mode 4, 6 or 7) moves
// the ped less than 0.25 per check; +0x278 counts checks since the last position (+0x27c)
// how well lit the other ped (a player) is for this ped: 0.3 (the cap) when its light is above
// 0.3, else its light squared less a share for the distance (/30); when that is not positive, the
// same again (squared, /50) negated, or 0 (sic: the values are what 0x621a80 computes)
float g_945744_621 = 0.3f; // 0x945744 0.3
float g_945748_621 = 30.0f; // 0x945748 30
float g_94574c_621 = 50.0f; // 0x94574c 50

// the scanner's 16 entities and its closest one released
// 0x6217d0
CEventScanner::CEventScanner() {
    m_vehiclePotentialCollisionScanner.m_timer.start = 0;
    m_vehiclePotentialCollisionScanner.m_timer.length = 0;
    m_vehiclePotentialCollisionScanner.m_timer.set = 0;
    m_vehiclePotentialCollisionScanner.m_timer.reset = 0;
    m_objectPotentialCollisionScanner.m_timer.start = 0;
    m_objectPotentialCollisionScanner.m_timer.length = 0;
    m_objectPotentialCollisionScanner.m_timer.set = 0;
    m_objectPotentialCollisionScanner.m_timer.reset = 0;
    m_attractorScanner.m_bActive = 1;
    m_attractorScanner.m_timer.start = 0;
    m_attractorScanner.m_timer.length = 0;
    m_attractorScanner.m_timer.set = 0;
    m_attractorScanner.m_timer.reset = 0;
    m_attractorScanner.m_pEffectInUse = 0;
    m_attractorScanner.field_14 = 0;
    m_attractorScanner.Init();
    m_pedAcquaintanceScanner.m_timer.start = 0;
    m_pedAcquaintanceScanner.m_timer.length = 0;
    m_pedAcquaintanceScanner.m_timer.set = 0;
    m_pedAcquaintanceScanner.m_timer.reset = 0;
    m_pedAcquaintanceScanner.m_bScanAllowedScriptPed = 1;
    m_pedAcquaintanceScanner.m_bScanAllowedInVehicle = 0;
    m_pedAcquaintanceScanner.m_bScanAllowedScriptedTask = 0;
    m_sexyPedScanner.m_timer.start = 0;
    m_sexyPedScanner.m_timer.length = 0;
    m_sexyPedScanner.m_timer.set = 0;
    m_sexyPedScanner.m_timer.reset = 0;
    m_nearbyFireScanner.m_timer.start = 0;
    m_nearbyFireScanner.m_timer.length = 0;
    m_nearbyFireScanner.m_timer.set = 0;
    m_nearbyFireScanner.m_timer.reset = 0;
    int now = gTimeMs;
    float r = (float)(rand() & 0xffff) * (float)(1.0 / 32768.0);
    m_nNextScanTime = now + (int)(unsigned)(r * 3000.0);
}

// a == 0: the timer at +0x4 restarted (when set) and the attractors of the intelligence's 16
// scanned objects (+0xe0) looked at (0x61fc70)

// 0x6218b0
void CEventScanner::ScanForEventsNow(CPed* ped, int a) {
    CPedIntelligence* intel = ped->m_intelligence;
    if (a)
        return;
    CVehiclePotentialCollisionScanner* t = &m_vehiclePotentialCollisionScanner;
    if (t->m_timer.set) {
        t->m_timer.start = gTimeMs;
        t->m_timer.length = 0xffffffff;
        t->m_timer.set = true;
    }
    t->ScanForVehiclePotentialCollisionEvents(ped, &intel->m_vehicleScanner.m_apEntities[0], 16);
}

// 0x621900
bool CPedIntelligence::Func_621900(CEntity* param_2) {
    float fVar1;
    CPed* iVar2;
    CMatrixLink* iVar3;
    float fVar4;
    float fVar5;
    float fVar6;
    CVector* pfVar7;
    CVector* pfVar8;

    if (param_2->m_matrix == 0) {
        pfVar7 = (CVector*)&param_2->m_placement;
    } else {
        pfVar7 = &param_2->m_matrix->pos;
    }
    iVar2 = m_pPed;
    if (iVar2->m_matrix == 0) {
        pfVar8 = (CVector*)&iVar2->m_placement;
    } else {
        pfVar8 = &iVar2->m_matrix->pos;
    }
    fVar4 = pfVar7->x - pfVar8->x;
    fVar5 = pfVar7->y - pfVar8->y;
    fVar6 = pfVar7->z - pfVar8->z;
    fVar1 = gModelInfos[param_2->m_modelIndex]->m_pColModel->m_boundSphere.m_radius;
    fVar4 = (fVar4 * fVar4 + fVar5 * fVar5 + fVar6 * fVar6) - fVar1 * fVar1;
    fVar1 = m_fSeeingRange * m_fSeeingRange;
    if (fVar1 < fVar4) {
        return false; // the asm (0x6219b4) clears al; the draft returned the x87 status word with the pointer's high half
    }
    iVar3 = iVar2->m_matrix;
    fVar1 = gModelInfos[param_2->m_modelIndex]->m_pColModel->m_boundSphere.m_radius;
    if (iVar3 == 0) {
        pfVar8 = (CVector*)&iVar2->m_placement;
    } else {
        pfVar8 = &iVar3->pos;
    }
    if (0.0f <
        iVar3->up.z * ((fVar1 * iVar3->up.z + pfVar7->z) - pfVar8->z) +
            iVar3->up.x * ((fVar1 * iVar3->up.x + pfVar7->x) - pfVar8->x) +
            iVar3->up.y * ((pfVar7->y + iVar3->up.y * fVar1) - pfVar8->y)) {
        return 1;
    }
    return 0;
}

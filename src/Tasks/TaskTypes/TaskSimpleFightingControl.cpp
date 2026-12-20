// 0x63d6f0-0x63d997: trivial virtual overrides.
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Task.h"
#include "Entity.h"
#include "tasks/TaskSimpleClasses.h"
#include "Ped.h"
#include "PedStats.h"
#include "PedIntelligence.h"
#include "events/EventClasses.h"
#include "General.h"
#include <stdlib.h>
#include "Vector.h"
#include "Timer.h"
#include "MeleeCombo.h"
#include "Streaming.h"


// 0x63d6f0
CTaskSimpleFightingControl::CTaskSimpleFightingControl(CEntity* target, float a, float b) {
    field_a = 0;
    field_8 = 0;
    m_target = target;
    if (target) {
        target->RegisterReference(&m_target);
    }
    m_angleRad = a;
    field_1c = 0;
    m_maxAttackRange = b;
    field_20 = 0;
    field_18 = 1.0f;
}

// 0x63d770
int CTaskSimpleFightingControl::GetTaskType() { return 1019; }

// 0x63d780
CTaskSimpleFightingControl::~CTaskSimpleFightingControl() {
    if (m_target) {
        m_target->CleanUpOldReference(&m_target);
        return;
    }
}

// the object's position: its matrix's pos (+0x30) when it has one at +0x14, else its own pos at +4
static float* PosPtr_63d7e0(CEntity* e) {
    CMatrixLink* m = e->m_matrix;
    return m ? &m->pos.x : &e->m_placement.x;
}


// 0x63d7e0
bool CTaskSimpleFightingControl::MakeAbortable(CPed* a, int b, CEvent* c) {
    if (b == 0)
        return false;
    if (b == 2)
        return true;
    if (b == 1 && c) {
        if (c->GetEventPriority() < 0x16)
            return false;
        if (c->GetEventType() == 2)
            return false;
        if (c->GetEventType() == 3)
            return false;
        if (c->GetEventType() == 4)
            return false;
        // Keep separate collision cases so MSVC can merge their common tails.
        if (c->GetEventType() == 1) {
            CEntity* target = m_target;
            if (!target)
                return true;
            const CVector& normal = ((CEventVehicleCollision*)c)->m_impactNormal;
            CVector d;
            float* s = PosPtr_63d7e0((CEntity*)a);
            float* t = PosPtr_63d7e0(target);
            d.x = t[0] - s[0];
            d.y = t[1] - s[1];
            d.z = t[2] - s[2];
            d.Normalise();
            float dot = DotProduct(normal, d);
            if (-dot < 0.707f)
                return false;
        } else if (c->GetEventType() == 5) {
            CEntity* target = m_target;
            if (!target)
                return true;
            const CVector& normal = ((CEventObjectCollision*)c)->m_impactNormal;
            CVector d;
            float* s = PosPtr_63d7e0((CEntity*)a);
            float* t = PosPtr_63d7e0(target);
            d.x = t[0] - s[0];
            d.y = t[1] - s[1];
            d.z = t[2] - s[2];
            d.Normalise();
            float dot = DotProduct(normal, d);
            if (-dot < 0.707f)
                return false;
        } else if (c->GetEventType() == 6) {
            CEntity* target = m_target;
            if (!target)
                return true;
            const CVector& normal = *(const CVector*)((CEventBuildingCollision*)c)->m_impactNormal;
            CVector d;
            float* s = PosPtr_63d7e0((CEntity*)a);
            float* t = PosPtr_63d7e0(target);
            d.x = t[0] - s[0];
            d.y = t[1] - s[1];
            d.z = t[2] - s[2];
            d.Normalise();
            float dot = DotProduct(normal, d);
            if (-dot < 0.707f)
                return false;
        }
    }
    if (a->GetIntelligence()->GetTaskFighting())
        return a->GetIntelligence()->GetTaskSecondaryAttack()->MakeAbortable(a, b, c);
    return true;
}

// 0x64b320
bool CTaskSimpleFightingControl::ProcessPed(CPed* p) {
    CPed* ped = p;
    if (!m_target)
        return true;
    int move = 0;
    if (field_8)
        return true;
    float skill = (float)(unsigned char)ped->m_nWeaponShootingRate;
    if (ped->m_createdBy != 2 && ped->m_pedType != 6 && (unsigned char)ped->m_nWeaponShootingRate == 0x28)
        skill = (float)ped->m_pedStats->m_flags;
    ped->GiveWeaponAtStartOfFight();
    CTaskManager* tm = &ped->m_intelligence->m_TaskMgr;
    if (!tm->GetTaskSecondary(0)) {
        tm->SetTaskSecondary(new CTaskSimpleFight(m_target, 0, 60000), 0);
        field_1c = 0;
    } else if (tm->GetTaskSecondary(0)->GetTaskType() != 0x3f8) {
        tm->GetTaskSecondary(0)->MakeAbortable(ped, 1, 0);
        return false;
    } else if ((unsigned)field_1c <= gTimeMs) {
        field_1c = 0;
        move = 0xb;
        if (ped->m_nFightingStyle != 4) {
            if (ped->m_weapons[ped->m_currentWeaponSlot].type == 0)
                move = 0xc;
        }
#ifdef GTA_PORT
    // Port: the guard chance was rolled once per frame (docs/fps T3); the threshold scales with the frame
    // (exact at <= 30 fps, no extra rand()).
    } else if (m_target->m_type == 3 && field_20 == 0 && RandomFloat(0.0f, 100.0f) < (float)(2.0f * skill / 40.0) * PortK()) {
#else
    } else if (m_target->m_type == 3 && field_20 == 0 && RandomFloat(0.0f, 100.0f) < (float)(2.0f * skill / 40.0)) {
#endif
        field_20 = RandomRange(500, 2000);
        move = 2;
    } else if (field_20) {
        unsigned dt = GetTimeElapsedInMilliseconds();
        if ((unsigned)field_20 > dt)
            field_20 -= dt;
        else
            field_20 = 0;
        move = 2;
    }
    CTaskSimpleFight* fight = (CTaskSimpleFight*)tm->GetTaskSecondary(0);
    int combo = fight->m_nComboSet - 4;
    if (combo < 0)
        combo = 0;
    m_maxAttackRange = *(float*)&((int(*)[0x22])&gMeleeCombos)[combo][1];
    if (field_1c == 0) {
        field_1c = 2000;
        float t = (float)((float)rand() / 32767.0 + 0.25) / (float)((field_18 * skill / 40.0) * (double)0.7f + (double)0.3f);
        field_1c = (int)(t * (float)(unsigned)field_1c) + gTimeMs;
    }
    if (fight->m_nComboSet <= 1) {
        short m = CalcMoveCommand(ped);
        if (m > -1)
            move = m;
    }
    fight->ControlFight(m_target, move);
    return false;
}

// deleting dtor: annotated here because this unit emits the class's vtable
// 0x644db0 target: ??_GCTaskSimpleFightingControl@@UAEPAXI@Z

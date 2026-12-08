// Boundary: objmap high: one object at 0x6c5ce0-0x6c7ea0 (no floating functions). The four CTaskComplex classes
// (InvestigateDeadPed, ReactToGunAimedAt, WaitForBackup, ExtinguishFires; RTTI names) share the address run 0x6c5ce0-0x6c7ba2;
// named after the first class of the run. Slot names are placeholders (see the base headers).
#include "Task.h"
#include "RdataConsts.h"
#include "tasks/TaskComplexClasses.h"
#include "Ped.h"
#include "IkMgr.h"
#include "FireMgr.h"
#include "Weapon.h"
#include <stdlib.h>
#include "tasks/TaskSimpleClasses.h"
#include "Timer.h"

// 0x6c5d60
int CTaskComplexInvestigateDeadPed::GetTaskType() { return 600; }

// 0x6c5d70
CTaskComplexInvestigateDeadPed::~CTaskComplexInvestigateDeadPed() {
    if (m_deadPed) {
        m_deadPed->CleanUpOldReference((CEntity**)&m_deadPed);
        return;
    }
}

// 0x6c6150
int CTaskComplexReactToGunAimedAt::GetTaskType() { return 601; }

// 0x6c6160
CTaskComplexReactToGunAimedAt::~CTaskComplexReactToGunAimedAt() {
    if (m_aimedBy) {
        m_aimedBy->CleanUpOldReference((CEntity**)&m_aimedBy);
        return;
    }
}

// 0x6c6240
int CTaskComplexWaitForBackup::GetTaskType() { return 602; }

// 0x6c6250
CTaskComplexWaitForBackup::~CTaskComplexWaitForBackup() {
    if (m_aggressor) {
        m_aggressor->CleanUpOldReference(&m_aggressor);
    }
    if (m_backup) {
        m_backup->CleanUpOldReference((CEntity**)&m_backup);
        return;
    }
}

// 0x6c62c0
CTask* CTaskComplexWaitForBackup::ControlSubTask(CPed* p) { return m_pSubTask; }

// 0x6c64f0
CTaskComplexExtinguishFires::CTaskComplexExtinguishFires() { m_fireToExt = nullptr; }

// 0x6c6510
int CTaskComplexExtinguishFires::GetTaskType() { return 604; }

// 0x6c67d0
CTask* CTaskComplexExtinguishFires::Clone() { return new CTaskComplexExtinguishFires(); }

// 0x6c6840 target: ??_GCTaskComplexInvestigateDeadPed@@UAEPAXI@Z

// 0x6c6da0 target: ??_GCTaskComplexReactToGunAimedAt@@UAEPAXI@Z

// 0x6c71f0 target: ??_GCTaskComplexWaitForBackup@@UAEPAXI@Z

// 0x6c7570 target: ??_GCTaskComplexExtinguishFires@@UAEPAXI@Z

// ---- bulk: the remaining functions of the row ----
extern float g_9484d0;                                                            // 0x9484d0 60.0
extern float g_9484d4;                                                            // 0x9484d4 1.0
extern const int g_8ba7a4;                                                              // 0x8ba7a4 1000000
extern const int g_8ba7a8;                                                              // 0x8ba7a8 1000
int RandomRange(int lo, int hi);                                                  // 0x407320
float GetRadianAngleBetweenPoints_54cae0(float x1, float y1, float x2, float y2); // 0x54cae0
float LimitAngle(float a);                                                        // 0x54ca40
unsigned char GetNodeHeadingFromVector(float dx, float dy);                                    // 0x54cd90 a direction (0..7) for a vector
CFire* __stdcall Func_6c6530(CPed* ped);                                          // 0x6c6530

static inline CVector* Pos_6c5ce0(CEntity* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }

// 0x6c5ce0
CTaskComplexInvestigateDeadPed::CTaskComplexInvestigateDeadPed(CPed* ped) {
    m_deadPed = ped;
    field_10.start = 0;
    field_10.length = 0;
    field_10.set = false;
    field_10.reset = false;
    m_targetPos.x = 0.0f;
    m_targetPos.y = 0.0f;
    m_targetPos.z = 0.0f;
    m_targetHeading = 0.0f;
    m_pedInitalPos.x = 0.0f;
    m_pedInitalPos.y = 0.0f;
    m_pedInitalPos.z = 0.0f;
    m_lookDurMs = 0;
    if (m_deadPed)
        m_deadPed->RegisterReference((CEntity**)&m_deadPed);
}

// 0x6c5dd0
void CTaskComplexInvestigateDeadPed::GetPointBesideDeadPed(CPed* ped, CVector* out) {
    CVector* d = Pos_6c5ce0((CEntity*)m_deadPed);
    CVector* p = Pos_6c5ce0(ped);
    CVector dir;
    dir.x = p->x - d->x;
    dir.y = p->y - d->y;
    dir.z = 0.0f;
    dir.Normalise();
    float f = 2.0;
    d = Pos_6c5ce0((CEntity*)m_deadPed);
    out->x = d->x + dir.x * f;
    out->y = d->y + dir.y * f;
    out->z = d->z + f * dir.z;
}

// 0x6c5ea0
CTask* CTaskComplexInvestigateDeadPed::CreateSubTask(int type, CPed* ped) {
    if (type < 903) {
        if (type == 902)
            return new CTaskSimpleAchieveHeading(m_targetHeading, 0.5f, 0.2f);
        if (type == 203) {
            CTask* t = new CTaskSimpleStandStill(1000, false, false, 8.0f);
            gIkMgr.Func_636750("TaskInvDeadPed", ped, (CEntity*)m_deadPed, 1000, 5, 0, 0, 0.25f, 500, 3, 0);
            return t;
        }
        if (type == 400)
            return new CTaskSimpleRunAnim(ped->m_animGroup, 4, 4.0f, 0);
        if (type != 900)
            return 0;
        return new CTaskSimpleGoToPoint(4, &m_pedInitalPos, 0.5f, false, false);
    }
    if (type == 903) {
        GetPointBesideDeadPed(ped, &m_targetPos);
        return new CTaskComplexGoToPointAndStandStill(6, &m_targetPos, 0.5f, 2.0f, 0, 0);
    }
    if (type != 1210)
        return 0;
    return new CTaskComplexSignalAtPed(m_deadPed, -1, false);
}

// 0x6c60f0
CTaskComplexReactToGunAimedAt::CTaskComplexReactToGunAimedAt(CPed* ped) {
    m_aimedBy = ped;
    field_10.start = 0;
    field_10.length = 0;
    field_10.set = false;
    field_10.reset = false;
    if (m_aimedBy)
        m_aimedBy->RegisterReference((CEntity**)&m_aimedBy);
}

// 0x6c61c0
CTaskComplexWaitForBackup::CTaskComplexWaitForBackup(CEntity* a, CPed* b, float r) {
    m_waitDistance = r;
    m_aggressor = a;
    m_backup = b;
    m_timer.start = 0;
    m_timer.length = 0;
    m_timer.set = false;
    m_timer.reset = false;
    if (m_aggressor)
        m_aggressor->RegisterReference(&m_aggressor);
    if (m_backup)
        m_backup->RegisterReference((CEntity**)&m_backup);
}

// 0x6c62d0
CTask* CTaskComplexWaitForBackup::CreateSubTask(int type, CPed* ped) {
    // Pause first: the original's EH state 0 (the copy inlined in Vfunc9 keeps only that `new`)
    if (type == 202) {
        int time = 0;
        if (ped->m_pVehicle && (ped->m_nPedFlags & 0x100))
            time = RandomRange(1000, 2000);
        return new CTaskSimplePause(time);
    }
    if (type < 903) {
        if (type == 902) {
            CVector* p = Pos_6c5ce0(ped);
            CVector* b = Pos_6c5ce0(m_aggressor);
            float h = LimitAngle(GetRadianAngleBetweenPoints_54cae0(b->x - p->x, b->y - p->y, 0.0f, 0.0f));
            ped->m_fAimingRotation = h;
            return new CTaskSimpleAchieveHeading(h, 0.5f, 0.2f);
        }
        if (type == 704)
            return new CTaskComplexLeaveCar(ped->m_pVehicle, 0, 0, 1, 0);
    } else if (type == 1020) {
        return new CTaskSimpleGunControl(m_aggressor, (CVector*)0, (CVector*)0, (unsigned char)1, (short)100, 2000);
    }
    return 0;
}

// 0x6c6530
CFire* __stdcall Func_6c6530(CPed* ped) {
    CFire* fire = gFireManager.Func_548eb0(Pos_6c5ce0(ped), false, false);
    if (fire) {
        CVector* p = Pos_6c5ce0(ped);
        float dx = p->x - fire->pos.x;
        float dy = p->y - fire->pos.y;
        float dz = p->z - fire->pos.z;
        if (20.0f * 20.0f < dz * dz + dy * dy + dx * dx)
            return 0;
    }
    return fire;
}

// 0x6c65d0
CTask* CTaskComplexInvestigateDeadPed::Clone() { return new CTaskComplexInvestigateDeadPed(m_deadPed); }

// 0x6c6680
CTask* CTaskComplexReactToGunAimedAt::Clone() { return new CTaskComplexReactToGunAimedAt(m_aimedBy); }

// 0x6c6710
CTask* CTaskComplexWaitForBackup::Clone() { return new CTaskComplexWaitForBackup(m_aggressor, m_backup, m_waitDistance); }

// 0x6c68b0
CTask* CTaskComplexInvestigateDeadPed::CreateNextSubTask(CPed* p) {
    CPed* ped = p;
    int type = m_pSubTask->GetTaskType();
    if (type < 903) {
        if (type == 902) {
            gIkMgr.Func_636750("TaskInvDeadPed", ped, (CEntity*)m_deadPed, m_lookDurMs, 5, 0, 0, 0.25f, 500, 3, 0);
            return new CTaskComplexSignalAtPed(m_deadPed, -1, false);
        }
        if (type == 203) {
            GetPointBesideDeadPed(ped, &m_targetPos);
            return new CTaskComplexGoToPointAndStandStill(6, &m_targetPos, 0.5f, 2.0f, 0, 0);
        }
        if (type == 400)
            return new CTaskSimpleGoToPoint(4, &m_pedInitalPos, 0.5f, false, false);
        return 0;
    }
    if (type == 903) {
        CVector* pp = Pos_6c5ce0(ped);
        CVector* d = Pos_6c5ce0((CEntity*)m_deadPed);
        m_targetHeading = GetRadianAngleBetweenPoints_54cae0(d->x, d->y, pp->x, pp->y);
        return new CTaskSimpleAchieveHeading(m_targetHeading, 0.5f, 0.2f);
    }
    if (type != 1210)
        return 0;
    return new CTaskSimpleRunAnim(ped->m_animGroup, 4, 4.0f, 0);
}

// 0x6c6b60
CTask* CTaskComplexInvestigateDeadPed::CreateFirstSubTask(CPed* p) {
    CPed* ped = p;
    m_pedInitalPos = *Pos_6c5ce0(ped);
    m_lookDurMs = 5000 - (int)((float)(rand() & 0xffff) * 0.000030517578125 * -2000.0);
    CTask* t = new CTaskSimpleStandStill(1000, false, false, 8.0f);
    gIkMgr.Func_636750("TaskInvDeadPed", ped, (CEntity*)m_deadPed, 1000, 5, 0, 0, 0.25f, 500, 3, 0);
    return t;
}

// 0x6c6c50
CTask* CTaskComplexInvestigateDeadPed::ControlSubTask(CPed* p) {
    CPed* ped = p;
    if (!m_deadPed)
        return 0;
    if (m_pSubTask->GetTaskType() == 903) {
        if (field_10.set) {
            if (field_10.reset) {
                field_10.start = gTimeMs;
                field_10.reset = false;
            }
            if (field_10.length + field_10.start <= (unsigned)gTimeMs)
                return 0;
        }
        CVector old = m_targetPos;
        CVector np;
        GetPointBesideDeadPed(ped, &np);
        float dx = np.x - old.x;
        float dy = np.y - old.y;
        float dz = np.z - old.z;
        if (1.0f < dz * dz + dx * dx + dy * dy) {
            m_targetPos = np;
            ((CTaskComplexGoToPointAndStandStill*)m_pSubTask)->SetTarget(&m_targetPos, 0.5f, 2.0f, 0);
            return m_pSubTask;
        }
    } else if (m_pSubTask->GetTaskType() == 400) {
        ped->Say(0xb5, 0, 1.0f, 0, 0, 0);
    }
    return m_pSubTask;
}

// 0x6c6e10
CTask* CTaskComplexReactToGunAimedAt::CreateSubTask(int type, CPed* ped) {
    // Pause first: the original's EH state 0 (the copy inlined in Vfunc9 keeps only that `new`)
    if (type == 202) {
        int time = 0;
        if (ped->m_pVehicle && (ped->m_nPedFlags & 0x100))
            time = RandomRange(1000, 2000);
        return new CTaskSimplePause(time);
    }
    if (type < 903) {
        if (type == 902) {
            CVector* p = Pos_6c5ce0(ped);
            CVector* a = Pos_6c5ce0((CEntity*)m_aimedBy);
            float h = LimitAngle(GetRadianAngleBetweenPoints_54cae0(a->x - p->x, a->y - p->y, 0.0f, 0.0f));
            ped->m_fAimingRotation = h;
            return new CTaskSimpleAchieveHeading(h, 0.5f, 0.2f);
        }
        if (type < 414) {
            if (type == 413)
                return new CTaskSimpleHandsUp(RandomRange(3000, 5000));
            if (type == 412)
                return new CTaskSimpleCower();
        } else if (type == 704) {
            return new CTaskComplexLeaveCar(ped->m_pVehicle, 0, 0, 1, 0);
        }
    } else if (type == 911) {
        return new CTaskComplexSmartFleeEntity(m_aimedBy, false, g_9484d0, g_8ba7a4, g_8ba7a8, g_9484d4);
    } else if (type == 912) {
        CVector* p = Pos_6c5ce0(ped);
        CVector* a = Pos_6c5ce0((CEntity*)m_aimedBy);
        unsigned char dir = GetNodeHeadingFromVector(p->x - a->x, p->y - a->y);
        CTask* t = new CTaskComplexWanderStandard(4, dir, 1);
        field_10.start = gTimeMs;
        field_10.length = 10000;
        field_10.set = true;
        return t;
    }
    return 0;
}

// 0x6c7270
CTask* CTaskComplexWaitForBackup::CreateNextSubTask(CPed* p) {
    CPed* ped = p;
    int type = m_pSubTask->GetTaskType();
    if (type < 903) {
        if (type == 902) {
            CWeapon* w = &ped->m_weapons[ped->m_currentWeaponSlot];
            if (GetWeaponInfo_7771e0(w->type, 1)->fireType == 1)
                return new CTaskSimpleGunControl(m_aggressor, (CVector*)0, (CVector*)0, (unsigned char)1, (short)100, 2000);
        } else {
            if (type == 202) {
                if (ped->m_pVehicle && (ped->m_nPedFlags & 0x100))
                    return new CTaskComplexLeaveCar(ped->m_pVehicle, 0, 0, 1, 0);
                return CreateSubTask(902, ped);
            }
            if (type == 704)
                return CreateSubTask(902, ped);
        }
    } else if (type == 1020 && m_backup && m_backup->IsAlive() && !m_timer.IsOutOfTime()) {
        CVector* b = Pos_6c5ce0((CEntity*)m_backup);
        CVector* pp = Pos_6c5ce0(ped);
        float dx = pp->x - b->x;
        float dy = pp->y - b->y;
        if (m_waitDistance * m_waitDistance <= dx * dx + dy * dy + 0.0f * 0.0f)
            return CreateSubTask(902, ped);
    }
    return 0;
}

// 0x6c74d0
CTask* CTaskComplexWaitForBackup::CreateFirstSubTask(CPed* p) {
    CPed* ped = p;
    m_timer.start = gTimeMs;
    m_timer.length = 20000;
    m_timer.set = true;
    return CreateSubTask(202, ped); // inlined: the other cases' EH states stay with null actions
}

// 0x6c75a0
CTask* CTaskComplexExtinguishFires::CreateNextSubTask(CPed* p) {
    CPed* ped = p;
    int type = m_pSubTask->GetTaskType();
    if (type != 203) {
        if (type == 903) {
            CFire* fire = Func_6c6530(ped);
            if (m_fireToExt == fire) {
                CWeapon* w = &ped->m_weapons[ped->m_currentWeaponSlot];
                if (w && w->type == 42) // the extinguisher
                    return new CTaskSimpleGunControl(0, &fire->pos, (CVector*)0, (unsigned char)5, (short)1, -1);
                return new CTaskSimpleStandStill(2000, false, false, 8.0f);
            }
            return CreateFirstSubTask(ped);
        }
        if (type != 1020)
            return 0;
    }
    CFire* fire = Func_6c6530(ped);
    if (fire == m_fireToExt) {
        fire->Func_549220();
        m_fireToExt = nullptr;
    }
    return CreateFirstSubTask(ped);
}

// 0x6c7710
CTask* CTaskComplexExtinguishFires::CreateFirstSubTask(CPed* p) {
    CFire* fire = Func_6c6530(p);
    if (!fire) {
        m_fireToExt = nullptr;
        return 0;
    }
    m_fireToExt = fire;
    return new CTaskComplexGoToPointAndStandStill(6, &fire->pos, 1.5f, 2.0f, 0, 0);
}

// 0x6c77b0
CTask* CTaskComplexExtinguishFires::ControlSubTask(CPed* p) {
    CPed* ped = p;
    if (m_pSubTask->GetTaskType() != 1020) {
        if (m_pSubTask->GetTaskType() == 903) {
            CFire* fire = Func_6c6530(ped);
            if (!fire)
                return 0;
            if (m_fireToExt != fire) {
                m_fireToExt = fire;
                ((CTaskComplexGoToPointAndStandStill*)m_pSubTask)->SetTarget(&fire->pos, 1.5f, 2.0f, 0);
            }
        }
        return m_pSubTask;
    }
    if (Func_6c6530(ped) != m_fireToExt && m_pSubTask->MakeAbortable(ped, 1, 0))
        return CreateFirstSubTask(ped);
    return m_pSubTask;
}

// 0x6c7860
CTask* CTaskComplexReactToGunAimedAt::CreateNextSubTask(CPed* p) {
    CPed* ped = p;
    int type = m_pSubTask->GetTaskType();
    if (type < 705) {
        if (type == 704)
            return CreateSubTask(902, ped);
        if (type == 202) {
            if (!ped->m_pVehicle || !(ped->m_nPedFlags & 0x100))
                return CreateSubTask(902, ped);
            return new CTaskComplexLeaveCar(ped->m_pVehicle, 0, 0, 1, 0);
        }
        if (type != 412) {
            if (type != 413)
                return 0;
            return CreateSubTask(912, ped);
        }
        ped->Say(0x73, 0, 1.0f, 0, 0, 0);
        return new CTaskComplexSmartFleeEntity(m_aimedBy, false, g_9484d0, g_8ba7a4, g_8ba7a8, g_9484d4);
    }
    if (type != 902) {
        if (type != 911 && type != 912)
            return 0;
        return 0;
    }
    if (ped->m_pedStats->m_flags & 0x80) // pedstats flag: cowers
        return new CTaskSimpleCower();
    ped->Say(0x72, 0, 1.0f, 0, 0, 0);
    return new CTaskSimpleHandsUp(RandomRange(3000, 5000));
}

// 0x6c7aa0
CTask* CTaskComplexReactToGunAimedAt::CreateFirstSubTask(CPed* p) {
    return CreateSubTask(202, p); // inlined: the other cases' EH states stay with null actions
}

// 0x6c7b30
CTask* CTaskComplexReactToGunAimedAt::ControlSubTask(CPed* p) {
    if (!m_aimedBy)
        return 0;
    CTask* sub = m_pSubTask;
    if (sub->GetTaskType() == 912 && field_10.set) {
        if (field_10.reset) {
            field_10.start = gTimeMs;
            field_10.reset = false;
        }
        if (field_10.length + field_10.start <= (unsigned)gTimeMs && m_pSubTask->MakeAbortable(p, 1, 0))
            sub = 0;
    }
    return sub;
}

// Unit 0x6643e8-0x665280: CreateFirstSubTask / CreateSubTask slots of the timed / waiting enter-car
// tasks, the boat and steal-car tasks. Class names from RTTI; slot names are placeholders.
#include "Task.h"
#include "Ped.h"
#include "Vehicle.h"
#include "PedIntelligence.h"
#include "PedGroup.h"
#include "Matrix.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include <stdlib.h>
#include "BaseModelInfo.h"

extern unsigned gTimeMs_664;                                                      // 0xc0fd74
extern CBaseModelInfo* gModelInfos[];                                             // 0xb12818 (+0x14 the col model, its +0x24 the bounding radius)
bool NearestObjectOutlinePointToPed(CEntity* ped, CEntity* entity, CVector* out); // 0x60f9f0
int Func_6758b0(CVehicle* veh, int i);                                            // 0x6758b0 the door of passenger i

// the timer started when there is a time limit; the enter task gets +0x14 as its +0x24
// 0x664460
void* CTaskComplexEnterCarAsDriverTimed::CreateFirstSubTask(void* p) {
    if (field_10 >= 0) {
        field_18.start = gTimeMs_664;
        field_18.length = field_10;
        field_18.set = true;
    }
    CTaskComplexEnterCarAsDriver* t = new CTaskComplexEnterCarAsDriver(field_c);
    t->field_24 = field_14; // sic: no null check
    return t;
}

// 0x664560
void* CTaskComplexEnterCarAsPassengerTimed::CreateFirstSubTask(void* p) {
    if (!field_c)
        return 0;
    if (field_10 >= 0) {
        field_20.start = gTimeMs_664;
        field_20.length = field_10;
        field_20.set = true;
    }
    CTaskComplexEnterCarAsPassenger* t = new CTaskComplexEnterCarAsPassenger(field_c, field_14, field_18);
    t->field_24 = field_1c; // sic: no null check
    return t;
}

// the ped says 0x23 (waiting for the player +0x10) or 0x28 (for its group's player leader) once
// the leader is entering a car (task 0x327); a go-to-point subtask (0x387) follows the vehicle
// 0x664690
void* CTaskComplexEnterCarAsPassengerWait::ControlSubTask(void* p) {
    CPed* ped = (CPed*)p;
    if (!field_20) {
        if (field_10 && ((CPed*)field_10)->IsPlayer()) {
            if (ped->GetIntelligence()->GetTaskManager()->FindTaskByType(0x327)) {
                field_20 = true;
                ped->Say(0x23, 0, 1.0f, 0, 0, 0);
            }
        } else if (!field_20 && !field_10) {
            CPedGroup* g = FindPedGroupOf(ped);
            if (g) {
                CPed* leader = g->membership.GetLeader();
                if (leader && leader->IsPlayer() && ped->GetIntelligence()->GetTaskManager()->FindTaskByType(0x327)) {
                    field_20 = true;
                    ped->Say(0x28, 0, 1.0f, 0, 0, 0);
                }
            }
        }
    }
    if (field_c && m_pSubTask->GetTaskType() == 0x387) {
        CVector pt;
        bool hit = NearestObjectOutlinePointToPed((CEntity*)ped, (CEntity*)field_c, &pt);
        CTaskComplexGoToPointAndStandStill* go = (CTaskComplexGoToPointAndStandStill*)m_pSubTask;
        CVector* tgt = (CVector*)((char*)go + 0x10); // its target
        float dx = pt.x - tgt->x;
        float dy = pt.y - tgt->y;
        float dz = pt.z - tgt->z;
        float d = dy * dy + dx * dx + dz * dz;
        if (hit) {
            if (d > 0.025)
                go->SetTarget(&pt, 1.5f, 2.0f, 0);
        } else if (d > 0.025) {
            CEntity* veh = (CEntity*)field_c;
            float r = *(float*)((*(char**)&gModelInfos[veh->m_modelIndex]->m_pColModel) + 0x24) + 1.5;
            CVector* pos = veh->m_matrix ? (CVector*)((char*)veh->m_matrix + 0x30) : (CVector*)&veh->m_placement;
            go->SetTarget(pos, r, 2.0f, 0);
        }
    }
    return m_pSubTask;
}

// 0x664860
CTask* CTaskComplexEnterCarAsPassengerWait::CreateSubTask(int type, CPed* ped) {
    switch (type) {
        case 0x2cf:
            return new CTaskSimpleCarDriveTimed(field_c, 0);
        case 0x2c8: {
            CTaskComplexEnterCarAsPassengerTimed* t;
            if (field_18)
                t = new CTaskComplexEnterCarAsPassengerTimed(field_c, Func_6758b0((CVehicle*)field_c, 0), -1, true);
            else
                t = new CTaskComplexEnterCarAsPassengerTimed(field_c, 0, -1, true);
            t->field_1c = field_1c; // sic: no null check
            return t;
        }
        case 0xf4: {
            CTaskComplexSequence* seq = new CTaskComplexSequence();
            seq->AddTask(new CTaskComplexTurnToFaceEntityOrCoord((CEntity*)field_c, 0.5f, 0.2f));
            seq->AddTask(new CTaskSimpleStandStill(1000, false, false, 8.0f));
            return seq;
        }
        case 0x341:
            return new CTaskSimpleWaitUntilPedIsInCar(field_10);
        case 0x387: {
            CVector pt;
            if (NearestObjectOutlinePointToPed((CEntity*)ped, (CEntity*)field_c, &pt))
                return new CTaskComplexGoToPointAndStandStill(field_1c, &pt, 1.5f, 2.0f, 0, 0);
            CEntity* veh = (CEntity*)field_c;
            float r = *(float*)((*(char**)&gModelInfos[veh->m_modelIndex]->m_pColModel) + 0x24) + 1.5;
            CVector* pos = veh->m_matrix ? (CVector*)((char*)veh->m_matrix + 0x30) : (CVector*)&veh->m_placement;
            return new CTaskComplexGoToPointAndStandStill(field_1c, pos, r, 2.0f, 0, 0);
        }
        case 0x516:
            return 0;
    }
    return 0;
}

// 0x664c00
CTask* CTaskComplexLeaveCarAsPassengerWait::CreateSubTask(int type, CPed* ped) {
    switch (type) {
        case 0x2c5:
            return new CTaskSimpleCarDrive((CVehicle*)field_c, 0, 0);
        case 0x2c0:
            Func_65ed60(ped);
            return new CTaskComplexLeaveCar((CVehicle*)field_c, 0, 0, 1, 0);
        case 0x384: {
            // a random point beside the vehicle: 1..2 along its up row (either side), 1..2 along its right row
            CEntity* veh = (CEntity*)field_c;
            CMatrix* m = (CMatrix*)veh->m_matrix; // sic: no null check
            CVector up = m->up;
            CVector right = m->right;
            float f = (float)rand() / 32767.0 + 1.0;
            float s = (1.0f - 0.0f) * ((float)rand() / 32767.0) + 0.0f;
            f *= s > 0.5f ? 1.0f : -1.0f;
            float g = (float)rand() / 32767.0 + 1.0;
            veh = (CEntity*)field_c;
            up.x *= f;
            up.y *= f;
            up.z *= f;
            right.x *= g;
            right.y *= g;
            right.z *= g;
            CVector pt;
            pt.x = right.x + up.x;
            pt.y = right.y + up.y;
            pt.z = right.z + up.z;
            CVector* pos = veh->m_matrix ? (CVector*)((char*)veh->m_matrix + 0x30) : (CVector*)&veh->m_placement;
            pt.x += pos->x;
            pt.y += pos->y;
            pt.z += pos->z;
            return new CTaskSimpleGoToPoint(4, &pt, 1.5f, false, false);
        }
        case 0x516:
            return 0;
    }
    return 0;
}

// the steering wheel reached (+0x1c of the 0x33e subtask): onto the seat (0x33f), then set in as
// driver (0x32c), then done
// 0x664ed0
void* CTaskComplexEnterBoatAsDriver::CreateNextSubTask(void* p) {
    switch (m_pSubTask->GetTaskType()) {
        case 0x32c:
            return 0;
        case 0x33e:
            if (((CTaskComplexGoToBoatSteeringWheel*)m_pSubTask)->field_1c)
                return CreateSubTask(0x33f);
            return 0;
        case 0x33f:
            return CreateSubTask(0x32c);
    }
    return 0;
}

// only for the boat the ped is in (+0x584) or about to use (+0x568)
// 0x664fb0
void* CTaskComplexEnterBoatAsDriver::CreateFirstSubTask(void* p) {
    CPed* ped = (CPed*)p;
    if (((intptr_t)ped->field_584) == (intptr_t)field_c || ((intptr_t)ped->field_568) == (intptr_t)field_c)
        return CreateSubTask(0x33e);
    return 0;
}

// 0x6650b0
CTask* CTaskComplexStealCar::CreateSubTask(int type, CPed* ped) {
    switch (type) {
        case 0x2bd: {
            if (field_1c)
                field_1c->CleanUpOldReference((CEntity**)&field_1c);
            CVehicle* veh = field_c;
            if (veh && veh->m_driver) {
                field_1c = veh->m_driver;
                field_1c->RegisterReference((CEntity**)&field_1c);
            }
            return new CTaskComplexEnterCarAsDriver(field_c);
        }
        case 0xca:
            return new CTaskSimplePause(0);
        case 0x2d6:
            return new CTaskComplexCarDriveMissionFleeScene((intptr_t)field_c);
        case 0x33b:
            return new CTaskSimpleSetPedAsAutoDriver(field_c);
        case 0x516:
            if (ped && !(ped->field_46c & 0x100))
                ped->m_flags |= 1;
            return 0;
    }
    return 0;
}

// units.txt row 0x66668a-0x667c00 (car drive task helpers). Placeholder names.
#include "Task.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "Ped.h"
#include "Vehicle.h"
#include <new>
#include <stdlib.h>
#include <math.h>
#include "PedIntelligence.h"
#include "tasks/TaskPlaceholders.h"
#include "Matrix.h"
#include "BaseModelInfo.h"

// in-car idle helpers of CTaskSimpleCarDrive (0x666ea0..0x6675d0)
struct CDoorsView_667 {
    int Func_6f5550(int door); // 0x6f5550 (vehicle +0x5a0)
};
int Func_675820(void* veh, CPed* ped);                                                  // 0x675820 the ped's door
bool Func_675530(void* veh, int door);                                                  // 0x675530
void* RwFrameRotate_81ffd0(void* frame, const CVector* axis, float angle, int combine); // 0x81ffd0 rotates a frame
float RandomFloat(float lo, float hi);                                                  // 0x41cc40
int RandomRange(int lo, int hi);                                                        // 0x407320
CPed* FindPlayerPed(int player);                                                        // 0x560ee0
extern unsigned gTimeMs;                                                                // 0xc0fd74
extern float g_d0d074;                                                                  // 0xd0d074
extern CBaseModelInfo* gModelInfos_667[];                                               // 0xb12818
extern char g_cb9470[];                                                                 // 0xcb9470 0x94-byte records, +0 flags
extern CPlaceable gCamera;                                                              // 0xbfc448 (its position)
extern const CVector g_8b9c00_667;                                                      // 0x8b9c00 (0, 0, 1)
extern const CVector g_8b9c0c_667;                                                      // 0x8b9c0c (1, 0, 0)
extern const CVector g_8b9c18_667;                                                      // 0x8b9c18 (0, 0, 1)

// shortcut: placement stand-ins for ctors of classes still abstract in the task headers
struct CEnterCarInit_667 {
    void* Func_65da60(CReferenced* veh, bool driver, bool a, bool b, bool c); // 0x65da60 CTaskComplexEnterCar
};
struct CGoToInit_667 {
    void* Func_66e5a0(CVector* pos, int a); // 0x66e5a0 (0x34)
};
extern char gVtbl_CTaskComplexEnterCarAsDriver_8b9acc[];    // 0x8b9acc
extern char gVtbl_CTaskComplexEnterCarAsPassenger_8b9b00[]; // 0x8b9b00
extern char gVtbl_CTaskComplexEnterAnyCarAsDriver[];        // 0x8b9a2c
CTask* GetWanderTaskByPedType(CPed* ped);                   // 0x69ece0
struct CTaskComplexInit_667 {
    void Func_639a30(); // 0x639a30 CTaskComplex ctor
};

struct CAnimGroups_666 {
    int Func_71e250(int id); // 0x71e250
    char record[0x94];
};
extern CAnimGroups_666 gVehicleAnimGroups[]; // 0xcb9468
typedef void (*AnimCb_666)(void*, void*);    // the build's name resolver needs the callback type named
struct CAnimAssoc_666 {
    void SetFinishCallback(AnimCb_666 cb, void* data); // 0x4d8e10
};
CAnimAssoc_666* AddAnim(void* clump, int group, int id); // 0x4ddc10 adds an anim
void Func_660030(void* assoc, void* data);               // 0x660030
// 0x666e40
void CTaskSimpleCarDrive::Func_666e40(CPed* ped) {
    CVehicle* veh = (CVehicle*)((char*)ped->field_58c);
    int group = gVehicleAnimGroups[*(unsigned char*)((*(char**)&veh->m_pHandlingData) + 0xde)].Func_71e250(0x182);
    CAnimAssoc_666* a = AddAnim(ped->m_rwObject, group, 0x182);
    field_c = (intptr_t)a;
    a->SetFinishCallback(Func_660030, this);
}

// the period of the idle anims: taken from another occupant's drive task, else a new one of
// 60..120 per minute
// 0x666ea0
void CTaskSimpleCarDrive::Func_666ea0(CPed* ped) {
    int start = -1;
    int period;
    CPed* d = ped->field_58c->m_driver;
    if (d && d != ped) {
        CTaskSimpleCarDrive* t = (CTaskSimpleCarDrive*)((CTaskManager*)((char*)d->m_intelligence + 4))->FindActiveTaskByType(0x2c5);
        if (t) {
            start = t->field_20;
            period = t->field_28;
        }
    }
    if (start == -1) {
        for (int i = 0x464; i < 0x470; i += 4) {
            CPed* o = *(CPed**)((char*)ped->field_58c + i);
            if (o && o != ped) {
                CTaskSimpleCarDrive* t = (CTaskSimpleCarDrive*)((CTaskManager*)((char*)o->m_intelligence + 4))->FindActiveTaskByType(0x2c5);
                if (t) {
                    period = t->field_28;
                    start = t->field_20;
                }
                if (start != -1)
                    break;
            }
        }
    }
    if (start != -1) {
        field_28 = period;
        field_20 = start;
        int t = (int)(gTimeMs - start);
        field_2c = (float)(t % period) / period;
        field_30 = t / period % 2;
        return;
    }
    field_20 = gTimeMs;
    float r = (float)(rand() & 0xffff) * 3.0517578125e-05;
    field_28 = (int)(1.0 / ((60 - (int)(r * -60.0)) / 60.0) * 1000.0);
    field_2c = 0.0f;
}

// the head turn: now and then (0.4%) started for 3..8 degrees about one or both axes, eased in
// and out by 0.05 a frame; applied to the head bone within 8 m of the camera
// 0x666fe0
void CTaskSimpleCarDrive::Func_666fe0(CPed* ped, bool a, float distSq) {
    float target = 0.0f;
    if (a) {
        if (!(field_5c & 1)) {
            if (field_44 == 0.0f) {
                float r = (float)(rand() & 0xffff) * 3.0517578125e-05;
                if ((int)(r * 1000.0) > 995) {
                    if (field_20 == -1) {
                        Func_666ea0(ped);
                        field_34 = field_20;
                    } else
                        field_34 = gTimeMs;
                    field_38 = RandomRange(1, 3);
                    field_40 = RandomFloat(3.0f, 8.0f);
                    field_44 = 0.0f;
                    field_3c = 0.0f;
                    target = 0.0f;
                } else
                    a = false;
            } else
                a = false;
        } else {
            target = (float)sin(field_2c * (double)3.1415927f);
            if (gTimeMs - field_34 > 5000) {
                float r = (float)(rand() & 0xffff) * 3.0517578125e-05;
                if ((int)(r * 1000.0) > 995)
                    a = false;
            }
        }
    }
    field_5c = (field_5c & ~1) | (a & 1);
    float x;
    if (field_5c & 1) {
        if (1.0f > field_44)
            field_44 = (float)(field_44 + (double)0.05f);
        if (1.0f < field_44)
            field_44 = 1.0f;
        x = (target - field_3c) * field_44;
    } else {
        if (0.0f < field_44)
            field_44 = (float)(field_44 - (double)0.05f);
        if (0.0f > field_44)
            field_44 = 0.0f;
        x = (target - field_3c) * (1.0f - field_44);
    }
    field_3c += x;
    if (64.0f > distSq && 0.0f < field_3c) {
        float ang = field_40 * field_3c;
        void* frame = *(void**)(((char*)ped->field_488[2]) + 0x10); // +0x490 the head bone
        if (field_38 >= 1)
            RwFrameRotate_81ffd0(frame, &g_8b9c0c_667, field_30 ? -ang : ang, 1);
        RwFrameRotate_81ffd0(frame, &g_8b9c00_667, field_38 == 2 ? ang : -ang, 1);
        ped->field_470 |= 0x4000;
    }
}

// the in-car idle anim (0xa2, 0xa3 on the passenger side): now and then (0.4%) blended in when the
// seat height suits it, its bone turned by the phase within 8 m of the camera, blended out after
// 5 s (0.4%); in rain the windows are wound up and no anim plays
// 0x667220
void CTaskSimpleCarDrive::Func_667220(CPed* ped, bool a, float distSq) {
    if (ped->IsPlayer())
        return;
    char* v = (char*)ped->field_58c;
    if (0.0f < g_d0d074) {
        ((CVehicle*)v)->Func_70d240(10);
        ((CVehicle*)ped->field_58c)->Func_70d240(8);
        ((CVehicle*)ped->field_58c)->Func_70d240(11);
        ((CVehicle*)ped->field_58c)->Func_70d240(9);
        a = false;
    } else if (*(CPed**)(v + 0x460) == ped)
        ((CVehicle*)v)->Func_70d210(10);
    else if (*(CPed**)(v + 0x464) == ped)
        ((CVehicle*)v)->Func_70d210(8);
    else if (*(CPed**)(v + 0x468) == ped)
        ((CVehicle*)v)->Func_70d210(11);
    else if (*(CPed**)(v + 0x46c) == ped)
        ((CVehicle*)v)->Func_70d210(9);
    int anim = 0xa2;
    v = (char*)ped->field_58c;
    if (*(CPed**)(v + 0x464) == ped || *(CPed**)(v + 0x46c) == ped)
        anim = 0xa3;
    CAnimBlendAssociation* assoc = Func_4e07c0(ped->m_rwObject, anim);
    if (!a) {
        if (assoc)
            assoc->blendDelta = -4.0f;
        field_5c &= ~2;
        return;
    }
    if (!(field_5c & 2)) {
        float r = (float)(rand() & 0xffff) * 3.0517578125e-05;
        if ((int)(r * 1000.0) <= 995)
            return;
        char* veh = (char*)field_8;
        bool ok = true;
        if (*(int*)(veh + 0x594) == 0) {
            int door = Func_675820(veh, ped);
            if (((CDoorsView_667*)((char*)field_8 + 0x5a0))->Func_6f5550(door) || Func_675530(field_8, door) || !((CVehicle*)field_8)->Func_70ff60(ped))
                ok = false;
            veh = (char*)field_8;
            char* seats = *(char**)(((char*)gModelInfos_667[*(short*)(veh + 0x22)]) + 0x5c);
            CVector seat = *(CVector*)(seats + 0x78);
            if (seat.x == 0.0f && seat.y == 0.0f && seat.z == 0.0f)
                return;
            CVector other = *(CVector*)(seats + 0x30);
            float h = seat.z - other.z;
            if (veh[0x429] & 8)
                return;
            char* rec = g_cb9470 + *(unsigned char*)(*(char**)(veh + 0x384) + 0xde) * 0x94;
            if ((*(unsigned*)rec >> 3) & 1) {
                if (h < 0.4 || h > 0.44)
                    return;
            } else {
                if (h < 0.39f || h > 0.46)
                    return;
            }
            if (!ok)
                return;
        }
        Func_4de870(ped->m_rwObject, 0, anim, 4.0f);
        if (field_20 == -1) {
            Func_666ea0(ped);
            field_5c |= 2;
            field_48 = field_20;
        } else {
            field_5c |= 2;
            field_48 = gTimeMs;
        }
        return;
    }
    if (!assoc) {
        field_5c &= ~2;
        return;
    }
    if (64.0f > distSq) {
        float ang = 0.0f;
        if (!(0.75f > field_2c))
            ang = (float)((field_2c - 0.75) * 45.0);
        char* bone = anim == 0xa2 ? ((char*)ped->field_488[5]) : ((char*)ped->field_488[6]); // +0x49c / +0x4a0
        RwFrameRotate_81ffd0(*(void**)(bone + 0x10), &g_8b9c18_667, -ang, 1);
        ped->field_470 |= 0x4000;
    }
    if (gTimeMs - field_48 > 5000 && RandomRange(0, 1000) > 995) {
        assoc->blendDelta = -4.0f;
        field_5c &= ~2;
    }
}

// the idle anims and head turn of a random (not mission) driver of an automobile, unless the
// player drives it, the ped is a cop or has a 0x338 task
// 0x6675d0
void CTaskSimpleCarDrive::Func_6675d0(CPed* ped, bool a) {
    CPed* player = FindPlayerPed(0);
    if (ped->field_58c->m_driver == player)
        return;
    if (ped->m_pedType == 6)
        return;
    if (((CTaskManager*)((char*)ped->m_intelligence + 4))->FindActiveTaskByType(0x338))
        return;
    CVehicle* v = (CVehicle*)((char*)ped->field_58c);
    if (v->m_nVehicleType != 0 || v->m_nVehicleSubType == 2 || ped->m_createdBy == 2)
        return;
    if (field_20 != -1)
        Func_660110();
    CVector* cam = gCamera.m_matrix ? &gCamera.m_matrix->pos : (CVector*)&gCamera.m_placement;
    CVector* pos = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    CVector d;
    d.x = pos->x - cam->x;
    d.y = pos->y - cam->y;
    d.z = pos->z - cam->z;
    float distSq = d.MagnitudeSqr();
    Func_666fe0(ped, a, distSq);
    Func_667220(ped, a, distSq);
    if (field_20 != -1 && !(field_5c & 3))
        field_20 = -1;
}

// 0x667710
CTask* CTaskComplexCarDrive::Func_667710(int type, CPed* ped) {
    CReferenced* veh = this->field_c;
    switch (type) {
        case 0x2bc: {
            void* m = CTask::operator new(0x50);
            if (!m)
                return 0;
            ((CEnterCarInit_667*)m)->Func_65da60(veh, 0, 0, 0, 0);
            *(void**)m = gVtbl_CTaskComplexEnterCarAsPassenger_8b9b00;
            *(int*)((char*)m + 0x1c) = 0;
            return (CTask*)m;
        }
        case 0x2bd: {
            void* m = CTask::operator new(0x50);
            if (!m)
                return 0;
            ((CEnterCarInit_667*)m)->Func_65da60(veh, 1, 0, 0, 0);
            *(void**)m = gVtbl_CTaskComplexEnterCarAsDriver_8b9acc;
            return (CTask*)m;
        }
        case 0x2c5: {
            SetUpCar();
            void* m = CTask::operator new(0x60);
            if (!m)
                return 0;
            return ::new (m) CTaskSimpleCarDrive(this->field_c, 0, 0);
        }
        case 0x2ca: {
            void* m = CTask::operator new(0x14);
            if (!m)
                return 0;
            return ::new (m) CTaskComplexLeaveAnyCar(0, 1, 0);
        }
        case 0x2cd: {
            void* m = CTask::operator new(0xc);
            if (!m)
                return 0;
            ((CTaskComplexInit_667*)m)->Func_639a30();
            *(void**)m = gVtbl_CTaskComplexEnterAnyCarAsDriver;
            return (CTask*)m;
        }
        case 0x60d: {
            void* m = CTask::operator new(0x34);
            if (!m)
                return 0;
            CVector* p = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
            return (CTask*)((CGoToInit_667*)m)->Func_66e5a0(p, this->field_14);
        }
        case 0x65d:
            return GetWanderTaskByPedType(ped);
    }
    return 0;
}
extern CBaseModelInfo* gModelInfos_667a[]; // 0xb12818
// 0x667a90
bool CTaskComplexDriveToPoint::Func_667a90(void* p, CEntity** list, int count) {
    CPed* ped = (CPed*)p;
    char* q = (char*)this;
    CEntity* veh = (CEntity*)ped->field_58c;
    if (!veh)
        return false;
    float myR = *(float*)((*(char**)&gModelInfos_667a[veh->m_modelIndex]->m_pColModel) + 0x24);
    CVector* vp = veh->m_matrix ? &veh->m_matrix->pos : (CVector*)&veh->m_placement;
    float x = vp->x - this->field_24.x;
    float y = vp->y - this->field_24.y;
    float z = vp->z - this->field_24.z;
    float myD2 = y * y + x * x + z * z;
    for (int i = 0; i < count; i++) {
        CEntity* e = list[i];
        if (!e || e == veh)
            continue;
        CVector* ep = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
        float ex = ep->x - this->field_24.x;
        float ey = ep->y - this->field_24.y;
        float ez = ep->z - this->field_24.z;
        float r = *(float*)((*(char**)&gModelInfos_667a[e->m_modelIndex]->m_pColModel) + 0x24);
        float e2 = ey * ey + ex * ex + ez * ez;
        float r2 = r * r;
        if (r2 > e2) {
            float s = r + myR;
            if (s * s * 1.5 > myD2)
                return true;
        }
    }
    return false;
}

// 0x6679d0
void* CTaskComplexCarDriveWander::CreateSubTaskCannotGetInCar(void* ped) { return GetWanderTaskByPedType((CPed*)ped); }

bool Func_469de0(); // 0x469de0

#pragma inline_depth(0)
// emits the out-of-line copy of CTaskComplexLeaveBoat's ctor, so its vtable and deleting dtor for 0x666690 exist here
void* EmitLeaveBoatCtor_666(void* p, CReferenced* veh) { return ::new (p) CTaskComplexLeaveBoat(veh, 0); }
#pragma inline_depth()

// 0x666690 target: ??_GCTaskComplexLeaveBoat@@UAEPAXI@Z

// 0x666700
void* CTaskComplexLeaveBoat::CreateFirstSubTask(void* p) { return new CTaskSimpleCarSetPedOut(field_c, 0, true); }

// ped state 0x36 (dying in the car), then CTaskComplexLeaveCar's first subtask
// 0x666770
void* CTaskComplexLeaveCarAndDie::CreateFirstSubTask(void* p) {
    ((CPed*)p)->m_pedState = 0x36;
    return CTaskComplexLeaveCar::CreateFirstSubTask(p);
}

// out of the car (0xc8 / 0x2c0 done): a wander task in primary slot 4 unless one (0x390) is there
// 0x666800
void* CTaskComplexLeaveCarAndWander::CreateNextSubTask(void* p) {
    int type = m_pSubTask->GetTaskType();
    if (type == 0xc8 || type == 0x2c0) {
        CPed* ped = (CPed*)p;
        CPedIntelligence* intel = ped->GetIntelligence();
        CTask* t = intel->m_taskManager.primary[4]; // the task manager's primary task 4
        if (!t || t->GetTaskType() != 0x390) {
            intel = ped->GetIntelligence();
            intel->GetTaskManager()->SetTask(GetWanderTaskByPedType(ped), 4, 0);
        }
        return 0;
    }
    return 0;
}

// 0x666870
void* CTaskComplexLeaveCarAndWander::CreateFirstSubTask(void* p) {
    if (((CPed*)p)->field_46c & 0x100)
        return new CTaskComplexLeaveCar((intptr_t)field_c, field_10, field_14, field_18, 0);
    return new CTaskSimpleNone();
}

// out of a boat (+0x590 5): first a go-to-point (6) to beside it (its up row times -2 bounding radii)
// 0x6669a0
void* CTaskComplexLeaveCarAndFlee::CreateNextSubTask(void* p) {
    CPed* ped = (CPed*)p;
    switch (m_pSubTask->GetTaskType()) {
        case 0x38e:
            ped->GetIntelligence()->GetTaskManager()->SetTask(GetWanderTaskByPedType(ped), 4, 0);
            return 0;
        case 0x384:
            return CreateSubTask(0x38e);
        case 0x2c0: {
            CEntity* veh = (CEntity*)ped->field_58c;
            if (!veh || ((CVehicle*)veh)->m_nVehicleType != 5)
                return CreateSubTask(0x38e);
            CVector up = ((CMatrix*)veh->m_matrix)->up; // sic: no null check
            veh = (CEntity*)ped->field_58c;
            float r = *(float*)((*(char**)&gModelInfos_667[veh->m_modelIndex]->m_pColModel) + 0x24);
            r *= -2.0;
            up.x *= r;
            up.y *= r;
            up.z *= r;
            CVector* pos = veh->m_matrix ? (CVector*)((char*)veh->m_matrix + 0x30) : (CVector*)&veh->m_placement;
            field_14.x = pos->x + up.x;
            field_14.y = pos->y + up.y;
            field_14.z = pos->z + up.z;
            return new CTaskSimpleGoToPoint(6, &field_14, 0.5f, false, false);
        }
    }
    return 0;
}

extern float g_9484cc; // 0x9484cc
extern int g_8ba79c;   // 0x8ba79c
// The original inlines a copy of CreateSubTask (0x65f8a0) with the constant 0x2c0 here: its table has
// 4 states, only the first `new` live (the other cases' states keep a null action). Shape of the copy
// from 0x65f8a0 (same 4 news, LeaveCar first); the 0x38e path still calls the out-of-line one.
static CTask* CreateSubTask_666b40(CTaskComplexLeaveCarAndFlee* t, int type) {
    switch (type) {
        case 0x2c0:
            return new CTaskComplexLeaveCar((intptr_t)t->field_c, t->field_10, t->field_20, t->field_24, 1);
        case 0x384:
            return new CTaskSimpleGoToPoint(6, &t->field_14, 0.5f, false, false);
        case 0x38e:
            if (t->field_24) {
                CEntity* veh = (CEntity*)t->field_c;
                CVector* pos = veh->m_matrix ? (CVector*)((char*)veh->m_matrix + 0x30) : (CVector*)&veh->m_placement;
                return new CTaskComplexSmartFleePoint(pos, false, g_9484cc, g_8ba79c);
            }
            return new CTaskComplexSmartFleePoint(&t->field_14, false, g_9484cc, g_8ba79c);
    }
    return 0;
}

// 0x666b40
void* CTaskComplexLeaveCarAndFlee::CreateFirstSubTask(void* p) {
    if (((CPed*)p)->field_46c & 0x100)
        return CreateSubTask_666b40(this, 0x2c0);
    return CreateSubTask(0x38e);
}

// 0x666c50
CTask* CTaskComplexScreamInCarThenLeave::CreateSubTask(int type, CPed* ped) {
    switch (type) {
        case 0x2c2: {
            CEntity* veh;
            if (Func_469de0() || (rand() & 0x3ff) > 0x200) {
                veh = (CEntity*)field_c;
                CVector* pos = veh->m_matrix ? (CVector*)((char*)veh->m_matrix + 0x30) : (CVector*)&veh->m_placement;
                return new CTaskComplexLeaveCarAndFlee((CReferenced*)veh, pos, 0, 0, false);
            }
            veh = (CEntity*)field_c;
            CVector* pos = veh->m_matrix ? (CVector*)((char*)veh->m_matrix + 0x30) : (CVector*)&veh->m_placement;
            return new CTaskComplexLeaveCarAndFlee((CReferenced*)veh, pos, 0, 0, true);
        }
        case 0x2c5:
            field_14.start = gTimeMs;
            field_14.length = 5000;
            field_14.set = true;
            return new CTaskSimpleCarDrive(field_c, 0, 0);
        case 0x516:
            ped->GetIntelligence()->GetTaskManager()->SetTask(GetWanderTaskByPedType(ped), 4, 0);
            return 0;
    }
    return 0;
}

// 0x667990
void* CTaskComplexCarDrive::CreateSubTaskCannotGetInCar(void* ped) { return 0; }

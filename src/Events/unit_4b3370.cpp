#include <math.h>
#include "PedGroupIntel.h"
#include "DecisionMakers.h"
#include "EventHandler.h"
#include "ModelInfo.h"
#include "EventGroup.h"
#include "Ped.h"
#include "Vehicle.h"
#include <stdlib.h>
// CEvent unit (units.txt row 0x4b3370-0x4b9905): the AI event classes (RTTI names).
// Trivial virtual overrides, ctors and dtors; slot names are placeholders (see include/Event.h).
#include "Event.h"
#include "EventEditableResponse.h"
#include "Referenced.h"
#include "Pool.h"
#include "events/EventClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "events/EventHandler_4cd.h"
#include "Task.h"
#include "Matrix.h"
// placeholders for the ped / task-manager calls the events make (names from behaviour where noted)
extern CModelInfo* gModelInfos_4b3[20000]; // 0xb12818
int Func_4b36b0();                         // 0x4b36b0
struct CTaskMgr_4b3 {                      // intelligence + 0x4
    CTask* GetActiveTask();                // 0x6ad8d0
    CTask* FindActiveTaskByType(int t);    // 0x6ad8f0
    CTask* Func_6adb90();                  // 0x6adb90
};
struct CIntel_4b3 { // ped + 0x47c
    char pad_0[4];
    CTaskMgr_4b3 taskMgr; // +0x4
    char pad_5[0x70 - 5];
    int field_70; // +0x70 (read as int, GetEventPriority)
    char pad_74[0x272 - 0x74];
    short field_272;              // +0x272
    int field_274;                // +0x274 compared with g_8b764c
    CTask* Func_61d280(int type); // 0x61d280
    bool Func_61e020(void* ped);  // 0x61e020
    bool Func_61dfb0(void* ped);  // 0x61dfb0
    bool Func_61cfb0(CVector* p); // 0x61cfb0
};
struct CMembership_4b3 {         // ped group + 0x8
    bool IsMember(void* ped);    // 0x612120
    void* Func_6120b0();         // 0x6120b0 (the leader)
    bool Func_6120d0(void* ped); // 0x6120d0
    void* GetMember(int i);      // 0x6120c0 follower i
};
struct CPedGroup_4b3 {
    char pad_0[8];
    CMembership_4b3 membership; // +0x8
    char pad_9[0x2d4 - 9];
};
extern CPedGroup_4b3 gPedGroups_4b3[8]; // 0xc96780
struct CEntity_4b3 {
    CMatrix* GetMatrix();   // 0x410120
    CVector* GetPosition(); // 0x404b30
};
struct CObj_ca21e0 {
    bool Func_635f30(void* ped);                                                                                              // 0x635f30
    void* Func_635f70(void* ped);                                                                                             // 0x635f70
    void Func_636750(const char* name, void* ped, int a, int time, int b, CVector* pos, int c, float r, int d, int e, int f); // 0x636750
};
extern CObj_ca21e0 gObj_ca21e0_4b3;                             // 0xca21e0
void* FindPedGroupOf(void* ped);                                // 0x6139f0
bool PedsInSameGroup(void* a, void* b);                         // 0x613ac0
char* FindPlayerPed(int i);                                     // 0x560ee0
char* FindPlayerWanted(int i);                                  // 0x560f00
float DotProduct_4b3(CVector* a, CVector* b);                   // 0x410150
bool Func_6399d0(CTask* t);                                     // 0x6399d0
bool Func_60dae0(void* ped);                                    // 0x60dae0
bool Func_62eac0(int model, void* pos);                         // 0x62eac0
int RandomRange(int lo, int hi);                                // 0x407320 random int in [lo, hi)
CVector* Func_5b3320_4b3(CVector* out, CMatrix* m, CVector* v); // 0x5b3320
extern const int g_8b764c;                                      // 0x8b764c
#define INTEL(p) ((CIntel_4b3*)((CPed*)(p))->m_intelligence)
#define TASKMGR(p) (&INTEL(p)->taskMgr)
#define ALIVE(p) (((CPed*)(p))->IsAlive())
extern float g_d0d074;     // 0xd0d074
char Func_4c5610(CEvent*); // 0x4c5610
class CUnk_4ba135;
extern CUnk_4ba135* g_c018c4; // 0xc018c4
void Func_4b3a70();           // 0x4b3a70
void Func_4b3c00();           // 0x4b3c00

extern int g_c0fd74; // 0xc0fd74, copied into CEventDeath by its one-argument ctor

// Placeholder for objects the events own: the dtors only show a virtual-dtor call (`delete p`).
class COwned {
public:
    virtual ~COwned();
};

class CUnk_4ba135 { // placeholder: class unknown (row 0x4ba135)
public:
    void Func_4c0e60(int a0);
    void Func_4c1060(int a0, int a1, float a2, float a3);
    void* Func_4bd340(); // 0x4bd340: pool New (slot address)
    bool Func_4ba140(int a0);
    void Func_4ba1b0(int a0, char a1);
    int field_0;        // +0x0
    PoolFlags* field_4; // +0x4
    char pad_8[0x20];
    int field_28;   // +0x28
    int field_2c;   // +0x2c
    float field_30; // +0x30
    float field_34; // +0x34
};

class CUnk_4b3370 { // placeholder: class unknown (row 0x4b3370)
public:
    CUnk_4b3370* Func_4b4bf0(int a0, float a1, int a2, int a3, char a4);
    float Func_4b3420();
    bool Func_4b5430(CUnk_4b3370* p0);
    int field_0;   // +0x0
    float field_4; // +0x4
    int field_8;   // +0x8
    int field_c;   // +0xc
    char field_10; // +0x10
    char pad_11[0x3];
    int field_14; // +0x14
    char pad_18[0x4];
    int field_1c; // +0x1c
    char pad_20[0x18];
    float field_38; // +0x38
    float field_3c; // +0x3c
};

class CUnk_4b3370_2 { // placeholder: class unknown (row 0x4b3370)
public:
    bool Func_4b3c90();
    int Func_4b33e0();
    char pad_0[0xc];
    char field_c; // +0xc
    char pad_d[0x1];
    short field_e; // +0xe
    char pad_10[0x30];
    char field_40; // +0x40
};

class CUnk_4ba135_2 { // placeholder: class unknown (row 0x4ba135)
public:
    unsigned char Func_4ba160(int a0);
    void Func_4ba180(int a0, char a1);
    char pad_0[0x4];
    unsigned char* field_4; // +0x4
};

// 0x4b3370
bool CEvent::TakesPriorityOver(CEvent* p0) {
    int r0 = p0->GetEventPriority();
    return GetEventPriority() >= r0;
}

// 0x4b33e0
int CUnk_4b3370_2::Func_4b33e0() {
    if (field_40 && field_c) {
        return 1;
    }
    return 0;
}

// 0x4b3420
float CUnk_4b3370::Func_4b3420() { return field_3c + field_38; }

// 0x4b36b0
int Func_4b36b0() {
    if (0.20000000298023224 <= g_d0d074) {
        return 1;
    }
    return 0;
}

// 0x4b3720 target: ??0CEvent@@QAE@XZ

// 0x4b3740
bool CEvent::AffectsPed(void* p0) { return true; }

// 0x4b3750
bool CEvent::AffectsPedGroup(void* p0) { return true; }

// 0x4b3760
bool CEvent::CanBeInterruptedBySameEvent() { return false; }

// 0x4b3770 target: ??1CEvent@@UAE@XZ

// 0x4b3780
int CEvent::IsValid(void* p) {
    if (!field_8 && field_4 > GetLifeTime())
        return 0;
    return 1;
}

struct CEventDel_4b3 {
    virtual void DeletingDtor(unsigned flags);
};
extern char gPedEvents_b12728[8][0xc];      // 0xb12728
extern char gVehicleEvents_b12788[8][0x10]; // 0xb12788
extern unsigned gPedEventTime_4b3;          // 0xc0fd74

// 0x4b3980
bool QueueAcquaintanceEvent_4b3980(CReferenced* ped, CEvent* event) {
    int firstFree = -1;
    for (int i = 0; i < 8; ++i) {
        char* slot = gPedEvents_b12728[i];
        CEvent* pending = *(CEvent**)(slot + 4);
        if (*(CReferenced**)slot == ped) {
            int pendingType = pending->GetEventType();
            if (event->GetEventType() == pendingType)
                return false;
        } else if (firstFree == -1 && !pending) {
            firstFree = i;
        }
    }
    if (firstFree == -1)
        return false;
    float delayDraw = (float)((rand() & 0xffff) * 0.000030517578125);
    char* slot = gPedEvents_b12728[firstFree];
    *(CReferenced**)slot = ped;
    if (ped)
        ped->AddReference((CReferenced**)slot);
    *(CEvent**)(slot + 4) = event;
    *(unsigned*)(slot + 8) = gPedEventTime_4b3 + 300 + (int)(delayDraw * 500.0);
    return true;
}
// scripted ped events (8 of 0xc at 0xb12728: ped, event, id): references dropped, events deleted
// 0x4b3a70
void Func_4b3a70() {
    for (int i = 0; i < 8; i++) {
        void** ped = (void**)gPedEvents_b12728[i];
        if (*ped) {
            ((CEntity*)*ped)->CleanUpOldReference(ped);
            *ped = 0;
        }
        CEventDel_4b3** ev = (CEventDel_4b3**)(gPedEvents_b12728[i] + 4);
        if (*ev)
            (*ev)->DeletingDtor(1);
        *ev = 0;
        *(int*)(gPedEvents_b12728[i] + 8) = -1;
    }
}

// scripted ped events whose time (+8) has come: added to the ped's event group (intelligence +0x47c,
// group +0x68), then the slot is cleared; slots without a ped just drop their event
// 0x4b3ac0
void Func_4b3ac0() {
    for (int i = 0; i < 8; i++) {
        void** ped = (void**)gPedEvents_b12728[i];
        CEventDel_4b3** ev = (CEventDel_4b3**)(gPedEvents_b12728[i] + 4);
        unsigned* time = (unsigned*)(gPedEvents_b12728[i] + 8);
        if (*ped) {
            if (*time >= (unsigned)g_c0fd74)
                continue;
            ((CEventGroup*)(*(char**)((char*)*ped + 0x47c) + 0x68))->Add((CEvent*)(*ev), 0);
            if (*ped) {
                ((CEntity*)*ped)->CleanUpOldReference(ped);
                *ped = 0;
            }
        }
        if (*ev) {
            (*ev)->DeletingDtor(1);
            *ev = 0;
        }
        *time = -1;
    }
}

// scripted vehicle events (8 of 0x10 at 0xb12788: vehicle, -, event, id)
// 0x4b3c00
void Func_4b3c00() {
    for (int i = 0; i < 8; i++) {
        void** veh = (void**)gVehicleEvents_b12788[i];
        if (*veh) {
            ((CEntity*)*veh)->CleanUpOldReference(veh);
            *veh = 0;
        }
        CEventDel_4b3** ev = (CEventDel_4b3**)(gVehicleEvents_b12788[i] + 8);
        if (*ev)
            (*ev)->DeletingDtor(1);
        *ev = 0;
        *(int*)(gVehicleEvents_b12788[i] + 0xc) = -1;
    }
}

// 0x4b3c50
CEventEditableResponse::CEventEditableResponse() : field_c(true), field_e(200), field_10(-1) {}

// 0x4b3c80 target: ??1CEventEditableResponse@@UAE@XZ

// if the ped is in a vehicle (flag 0x100 at +0x46c, vehicle +0x58c), accepts it (Vfunc13) and this
// event may be passed on (+0xc): a copy (+0xe = 200, +0xc clear) goes to the event group of the
// vehicle's driver (+0x460) and of each passenger (+0x464, count byte +0x488) other than the ped
// 0x4b3ca0
bool CEventEditableResponse::Func_4b3ca0(void* ped) {
    if ((*(unsigned*)((char*)ped + 0x46c) & 0x100) && DoInformVehicleOccupants(ped) && field_c) {
        char* veh = *(char**)((char*)ped + 0x58c);
        char* leader = *(char**)(veh + 0x460);
        if (leader && leader != ped) {
            CEventEditableResponse* e = (CEventEditableResponse*)Clone();
            e->field_e = 200;
            e->field_c = false;
            ((CEventGroup*)(*(char**)(leader + 0x47c) + 0x68))->Add(e, 0);
            delete e;
        }
        for (int i = 0; i < *(unsigned char*)(veh + 0x488); i++) {
            char* m = ((char**)(veh + 0x464))[i];
            if (m && m != ped) {
                CEventEditableResponse* e = (CEventEditableResponse*)Clone();
                e->field_e = 200;
                e->field_c = false;
                ((CEventGroup*)(*(char**)(m + 0x47c) + 0x68))->Add(e, 0);
                delete e;
            }
        }
    }
    return true;
}

// 0x4b3c90
bool CUnk_4b3370_2::Func_4b3c90() { return 200 != field_e; }

struct CIKChains_4b3 {
    void LookAt(const char* name, void* ped, void* target, int time, int bone, CVector* pos, int c, float r,
                int d, int e, int f); // 0x636750
};
extern CIKChains_4b3 gIKChains_ca21e0_4b3;     // 0xca21e0
extern const char gEventEditableName_8a4610[]; // 0x8a4610 (the look-at's debug name)
// the ped looks at the event's source entity for 2 s (at its head, bone 5, when that is a ped)
// 0x4b3db0
void CEventEditableResponse::Func_4b3db0(void* ped) {
    char* src = (char*)GetSourceEntity();
    if (!src)
        return;
    gIKChains_ca21e0_4b3.LookAt(gEventEditableName_8a4610, ped, src, 2000, (src[0x36] & 7) == 3 ? 5 : -1, 0, 1,
                                0.25f, 500, 3, 0);
}

// 0x4b3ec0
int CEventGunShot::GetEventType() { return 15; }

// 0x4b3ed0
int CEventGunShot::GetLifeTime() { return 0; }

// 0x4b3ee0
void* CEventGunShot::GetSourceEntity() { return field_14; }

// 0x4b3f20
bool CEventGunShot::CanBeInterruptedBySameEvent() { return true; }

// 0x4b3f30
int CEventGunShot::GetEventPriority() { return 35; }

// 0x4b3f40
CEventGunShot::~CEventGunShot() {
    if (field_14) field_14->RemoveReference(&field_14);
}

// 0x4b4060
void CEventGunShot::ReportCriminalEvent(void* p) {}

// 0x4b4120
int CEventVehicleCollision::GetEventType() { return 1; }

// 0x4b4130
int CEventVehicleCollision::GetLifeTime() { return 0; }

// 0x4b4140
int CEventVehicleCollision::GetEventPriority() { return 58; }

// 0x4b4150
CEventVehicleCollision::~CEventVehicleCollision() {
    if (field_14) field_14->RemoveReference(&field_14);
}

// 0x4b41b0
bool CEventVehicleCollision::TakesPriorityOver(CEvent* other) { return true; }

// 0x4b4270
int CEventPedCollisionWithPed::GetEventType() { return 2; }

// 0x4b4280
int CEventPedCollisionWithPed::GetLifeTime() { return 0; }

// 0x4b4290
int CEventPedCollisionWithPed::GetEventPriority() { return 60; }

// 0x4b42a0
CEventPedCollisionWithPed::~CEventPedCollisionWithPed() {
    if (field_14) field_14->RemoveReference(&field_14);
}

// 0x4b4300
bool CEventPedCollisionWithPed::TakesPriorityOver(CEvent* p0) {
    if (Func_4c5610(p0)) {
        return true;
    }
    int r0 = p0->GetEventPriority();
    return GetEventPriority() >= r0;
}

// 0x4b41c0
CEventPedCollisionWithPed::CEventPedCollisionWithPed(short a, float b, CReferenced* ped, CVector* v1, CVector* v2, short c, short d)
    : field_c(a), field_10(b), field_14(ped), field_18(*v1), field_24(*v2), field_30(c), field_32(d) {
    if (field_14)
        field_14->AddReference(&field_14);
}

// 0x4b4340
bool CEventPedCollisionWithPed::AffectsPed(void* ped) {
    if (!ALIVE(ped) || *(int*)((char*)ped + 0xfc) || !field_14)
        return false;
    if ((*(unsigned*)((char*)ped + 0x46c) & 0x100) || (((CPed*)field_14)->field_46c & 0x100))
        return false;
    if (INTEL(field_14)->field_274 > g_8b764c)
        return false;
    if (INTEL(ped)->Func_61e020(field_14))
        return false;
    if (field_30 < 4) {
        void* g = FindPedGroupOf(field_14);
        if (!g || !((CMembership_4b3*)((char*)g + 8))->Func_6120d0(field_14))
            return false;
    }
    if (!(DotProduct_4b3(&field_18, (CVector*)((char*)*(CMatrix**)((char*)ped + 0x14) + 0x10)) <= -0.5f))
        return false;
    CTask* mine = TASKMGR(ped)->FindActiveTaskByType(0x4b2);
    if (!mine)
        mine = TASKMGR(ped)->FindActiveTaskByType(0x4b3);
    if (mine) {
        CTask* other = TASKMGR(field_14)->FindActiveTaskByType(0x4b2);
        if (!other)
            other = TASKMGR(field_14)->FindActiveTaskByType(0x4b3);
        if (other && other->GetTaskType() == mine->GetTaskType())
            return false;
    }
    if (TASKMGR(ped)->GetActiveTask() && TASKMGR(ped)->GetActiveTask()->GetTaskType() == 0x395 && ((CTaskComplexAvoidOtherPedWhileWandering*)TASKMGR(ped)->GetActiveTask())->field_c == field_14)
        return false;
    CTask* t = TASKMGR(ped)->FindActiveTaskByType(0x3e8);
    if (t && ((CTaskComplexKillPedOnFoot*)t)->field_10 == field_14 && TASKMGR(ped)->FindActiveTaskByType(0x3fb))
        return false;
    return true;
}

// 0x4b4500
CEventObjectCollision::CEventObjectCollision(unsigned short piece, float impulse, CReferenced* object,
                                             CVector* normal, CVector* point, int mode)
    : field_c(piece), field_e((short)mode), field_10(impulse), field_14(object), field_18(*normal), field_24(*point) {
    if (field_14)
        field_14->AddReference(&field_14);
}

// 0x4b45a0
int CEventObjectCollision::GetEventType() { return 5; }

// 0x4b45b0
int CEventObjectCollision::GetLifeTime() { return 0; }

// 0x4b45c0
int CEventObjectCollision::GetEventPriority() { return 57; }

// 0x4b45d0
CEventObjectCollision::~CEventObjectCollision() {
    if (field_14) field_14->RemoveReference(&field_14);
}

// 0x4b4630
bool CEventObjectCollision::AffectsPed(void* p) {
    CPed* ped = (CPed*)p;
    if ((((void*)ped->m_attachedTo)))
        return false;
    if (!field_14)
        return false;
    if (((unsigned char*)field_14)[0x40] & 0x20)
        return false;
    return !ped->IsPlayer() && ped->IsAlive();
}

// 0x4b4680
bool CEventObjectCollision::IsHeadOnFor(void* ped) {
    CVector normal = field_18;
    CVector* forward = (CVector*)(*(char**)((char*)ped + 0x14) + 0x10);
    normal.z = 0.0f;
    normal.Normalise();
    float dot = normal.y * forward->y + normal.x * forward->x + normal.z * forward->z;
    return -dot > (double)0.9397f;
}

// 0x4b46f0
bool CEventObjectCollision::TakesPriorityOver(CEvent* other) { return true; }

// 0x4b7570
bool CEventVehicleThreat::AffectsPed(void* ped) {
    // Keep the original explicit normalization of the predicate.
    return ALIVE(ped) ? true : false;
}

// 0x4b8760
bool CEventHealthLow::AffectsPed(void* ped) {
    // Keep the original explicit normalization of the predicate.
    return ALIVE(ped) ? true : false;
}

// 0x4b8780
bool CEventHealthReallyLow::AffectsPed(void* ped) {
    // Keep the original explicit normalization of the predicate.
    return ALIVE(ped) ? true : false;
}

// 0x4b87a0
bool CEventLowAngerAtPlayer::AffectsPed(void* ped) {
    // Keep the original explicit normalization of the predicate.
    return ALIVE(ped) ? true : false;
}

// 0x4b87c0
bool CEventHighAngerAtPlayer::AffectsPed(void* ped) {
    // Keep the original explicit normalization of the predicate.
    return ALIVE(ped) ? true : false;
}

// 0x4b95e0
void* CEventGotKnockedOverByCar::GetSourceEntity() {
    return field_14 ? ((CVehicle*)field_14)->m_driver : 0;
}

// 0x4bf830
CEvent* CEventObjectCollision::Clone() {
    return new CEventObjectCollision(field_c, field_10, field_14, &field_18, &field_24, field_e);
}

// 0x4b47a0
int CEventBuildingCollision::GetEventType() { return 6; }

// 0x4b47b0
int CEventBuildingCollision::GetLifeTime() { return 0; }

// 0x4b47c0
bool CEventBuildingCollision::CanBeInterruptedBySameEvent() { return true; }

// 0x4b47d0
int CEventBuildingCollision::GetEventPriority() { return 59; }

// 0x4b47e0
CEventBuildingCollision::~CEventBuildingCollision() {
    if (field_14) field_14->RemoveReference(&field_14);
}

// 0x4b4700
CEventBuildingCollision::CEventBuildingCollision(short piece, float impulse, CReferenced* building, float* a, float* b,
                                                 short mode) {
    field_c = piece;
    field_e = mode;
    field_10 = impulse;
    field_14 = building;
    for (int k = 0; k < 3; k++)
        field_18[k] = a[k];
    for (int k = 0; k < 3; k++)
        field_24[k] = b[k];
    if (field_14)
        field_14->AddReference(&field_14);
}

// 0x4b4840
bool CEventBuildingCollision::TakesPriorityOver(CEvent* other) {
    int type = other->GetEventType();
    return type != GetEventType();
}

extern float g_8b7608;                              // 0x8b7608
extern double gBuildingCollisionFacingLimit_8a4798; // 0x8a4798

// 0x4b4870
bool CEventBuildingCollision::AffectsPed(void* p) {
    CPed* ped = (CPed*)p;
    char* bytes = (char*)p;
    if (ped->IsPlayer() || !ped->IsAlive() || field_e == 1)
        return false;
    if (!(field_18[2] <= g_8b7608) &&
        !(((CEntity*)field_14)->m_flags & 0x400000))
        return false;
    if (*(void**)(bytes + 0xfc))
        return false;
    CVector normal = {field_18[0], field_18[1], 0.0f};
    normal.Normalise();
    const CVector& forward = (*(CMatrix**)(bytes + 0x14))->up;
    float facing = forward.x * normal.x + forward.y * normal.y + forward.z * normal.z;
    if (facing > gBuildingCollisionFacingLimit_8a4798)
        return false;
    char* intelligence = *(char**)(bytes + 0x47c);
    CEventHandler_4cd* handler = (CEventHandler_4cd*)(intelligence + 0x34);
    CEvent* event = handler->history.temp ? handler->history.temp : handler->history.current;
    if (handler->GetCurrentEventType() == 6 &&
        ((CEventBuildingCollision*)event)->field_14 == field_14 && facing > -0.5f)
        return false;
    if (handler->GetCurrentEventType() == 0x3c &&
        ((CEventBuildingCollision*)event)->field_14 == field_14 && facing > -0.5f)
        return false;
    if (((CIntel_4b3*)intelligence)->taskMgr.FindActiveTaskByType(0x10b))
        return false;
    return handler->GetCurrentEventType() != 0x1f;
}

// 0x4b49d0
bool CEventBuildingCollision::IsHeadOnFor(void* ped) {
    CVector* forward = (CVector*)(*(char**)((char*)ped + 0x14) + 0x10);
    CVector normal = *(CVector*)field_18;
    normal.z = 0.0f;
    normal.Normalise();
    float dot = forward->y * normal.y + forward->x * normal.x + forward->z * normal.z;
    if (-dot > (double)0.866f)
        return true;
    return false;
}

// 0x4bf8b0
CEvent* CEventBuildingCollision::Clone() {
    return new CEventBuildingCollision(field_c, field_10,
                                       field_14, field_18, field_24, field_e);
}
typedef char CEventBuildingCollision_size_check[sizeof(CEventBuildingCollision) == 0x30 || sizeof(void*) != 4 ? 1 : -1];

// 0x4b4a40
CEventDraggedOutCar::CEventDraggedOutCar(CReferenced* veh, CReferenced* ped, bool driver)
    : field_14(ped), field_18(veh), field_1c(driver) {
    if (field_18)
        field_18->AddReference(&field_18);
    if (field_14)
        field_14->AddReference(&field_14);
}

// 0x4b4ad0
int CEventDraggedOutCar::GetEventType() { return 7; }

// 0x4b4ae0
int CEventDraggedOutCar::GetLifeTime() { return 0; }

// 0x4b4af0
void* CEventDraggedOutCar::GetSourceEntity() { return field_14; }

// 0x4b4b00
float CEventDraggedOutCar::GetLocalSoundLevel() { return 100.0f; }

// 0x4b4b10
int CEventDraggedOutCar::GetEventPriority() { return 40; }

// 0x4b4b20
CEventDraggedOutCar::~CEventDraggedOutCar() {
    if (field_18) field_18->RemoveReference(&field_18);
    if (field_14) field_14->RemoveReference(&field_14);
}

// 0x4b4bf0
CUnk_4b3370* CUnk_4b3370::Func_4b4bf0(int a0, float a1, int a2, int a3, char a4) {
    field_4 = a1;
    field_0 = a0;
    field_8 = a3;
    field_c = a2;
    field_10 = a4;
    return this;
}

// 0x4b4c20
void Func_4b4c20() {}

// 0x4b5140
int CEventDamage::GetEventType() { return 9; }

// 0x4b5150
int CEventDamage::GetLifeTime() { return 0; }

// 0x4b5160
float CEventDamage::GetLocalSoundLevel() { return 55.0f; }

// 0x4b5170
bool CEventDamage::CanBeInterruptedBySameEvent() { return true; }

// 0x4b5180
int CEventDamage::GetEventPriority() { return 65; }

// 0x4b5190
CEventDamage::~CEventDamage() {
    if (field_14) field_14->RemoveReference(&field_14);
}

// 0x4b5430
bool CUnk_4b3370::Func_4b5430(CUnk_4b3370* p0) {
    if (field_14 == p0->field_14 && field_1c == p0->field_1c) {
        return true;
    }
    return false;
}

// 0x4b5620 target: ??0CEventDeath@@QAE@_N@Z
CEventDeath::CEventDeath(bool b) : field_c(b), field_10(g_c0fd74) {}

// 0x4b5650
int CEventDeath::GetEventType() { return 10; }

// 0x4b5660
int CEventDeath::GetLifeTime() { return 0; }

// 0x4b5670
int CEventDeath::GetEventPriority() { return 73; }

// 0x4b5680 target: ??0CEventDeath@@QAE@_NH@Z
CEventDeath::CEventDeath(bool b, int n) : field_c(b), field_10(n) {}

// 0x4b56b0
bool CEventDeath::AffectsPed(void* p) { return true; }

// 0x4b56c0
CEventDeath::~CEventDeath() {}

// 0x4b5750
int CEventDeadPed::GetEventType() { return 11; }

// 0x4b5760
int CEventDeadPed::GetLifeTime() { return 0; }

// 0x4b5770
void* CEventDeadPed::GetSourceEntity() { return field_14; }

// 0x4b5780
float CEventDeadPed::GetLocalSoundLevel() { return 60.0f; }

// 0x4b5790
int CEventDeadPed::GetEventPriority() { return 15; }

// 0x4b57a0
CEventDeadPed::~CEventDeadPed() {
    if (field_14) field_14->RemoveReference(&field_14);
}

// 0x4b5800
CEventGroupEvent::CEventGroupEvent(CReferenced* ped, COwned* ev) : field_c(ped), field_10(ev) {
    if (field_c)
        field_c->AddReference(&field_c);
}

// 0x4b5860
int CEventGroupEvent::GetEventType() { return 47; }

// 0x4b5870
int CEventGroupEvent::GetLifeTime() { return 0; }

// 0x4b5880
float CEventGroupEvent::GetLocalSoundLevel() { return 100.0f; }

// 0x4b5890
int CEventGroupEvent::GetEventPriority() { return 41; }

// 0x4b58a0
CEventGroupEvent::~CEventGroupEvent() {
    if (field_c) field_c->RemoveReference(&field_c);
    delete field_10;
}

// 0x4b5900
bool CEventGroupEvent::AffectsPed(void* p) { return false; }

// 0x4b5910
bool CEventGroupEvent::AffectsPedGroup(void* group) {
    return ((CMembership_4b3*)((char*)group + 8))->IsMember(field_c) != 0;
}

static __forceinline bool IsPreferredGroupEvent_4b59(int type) {
    return type == 0x36 || type == 0x37 || type == 0x39 || type == 0x47 ||
           type == 0x4c || type == 7 || type == 0x4d;
}

// 0x4b5930
bool CEventGroupEvent::Func_4b5930(CEvent* other) {
    CEvent* mine = (CEvent*)field_10;
    CEvent* theirs = (CEvent*)((CEventGroupEvent*)other)->field_10;
    bool minePreferred = IsPreferredGroupEvent_4b59(mine->GetEventType());
    bool theirsPreferred = IsPreferredGroupEvent_4b59(theirs->GetEventType());
    if (minePreferred)
        return true;
    if (theirsPreferred)
        return false;
    return ((CEvent*)field_10)->TakesPriorityOver((CEvent*)((CEventGroupEvent*)other)->field_10);
}

// 0x4b59d0
CEventPotentialGetRunOver::CEventPotentialGetRunOver(CVehicle* vehicle)
    : field_14((CReferenced*)vehicle) {
    if (field_14)
        field_14->AddReference(&field_14);
}

// 0x4b5a40
int CEventPotentialGetRunOver::GetEventType() { return 12; }

// 0x4b5a50
int CEventPotentialGetRunOver::GetLifeTime() { return 0; }

// 0x4b5a60
void* CEventPotentialGetRunOver::GetSourceEntity() {
    return field_14 ? ((CVehicle*)field_14)->m_driver : 0;
}

// 0x4b5a80
float CEventPotentialGetRunOver::GetLocalSoundLevel() { return 100.0f; }

// 0x4b5a90
int CEventPotentialGetRunOver::GetEventPriority() { return 51; }

// 0x4b5aa0
CEventPotentialGetRunOver::~CEventPotentialGetRunOver() {
    if (field_14) field_14->RemoveReference(&field_14);
}

// 0x4b5b00
bool CEventPotentialGetRunOver::AffectsPed(void* ped) {
    if (!ALIVE(ped))
        return false;
    if (*(void**)((char*)ped + 0xfc))
        return false;
    if (*(unsigned*)((char*)ped + 0x46c) & 0x100)
        return false;
    if (!field_14)
        return false;
    // The ternary keeps MSVC from clearing ECX before the comparison.
    return ((CVehicle*)field_14)->m_nVehicleType == 5 ? false : true;
}

// 0x4b5b50
CEventPotentialWalkIntoVehicle::CEventPotentialWalkIntoVehicle(CReferenced* veh, int mode) {
    field_14 = veh;
    field_18 = mode;
    if (field_14)
        field_14->AddReference(&field_14);
}

// 0x4b5bd0
int CEventPotentialWalkIntoVehicle::GetEventType() { return 56; }

// 0x4b5be0
int CEventPotentialWalkIntoVehicle::GetLifeTime() { return 0; }

// 0x4b5bf0
int CEventPotentialWalkIntoVehicle::GetEventPriority() { return 29; }

// 0x4b5c00
CEventPotentialWalkIntoVehicle::~CEventPotentialWalkIntoVehicle() {
    if (field_14) field_14->RemoveReference(&field_14);
}

// 0x4b5e00
bool CEventPotentialWalkIntoVehicle::TakesPriorityOver(CEvent* other) { return true; }

// 0x4b5e10
CEventPotentialWalkIntoObject::CEventPotentialWalkIntoObject(CReferenced* object, int state)
    : field_14(object), moveState(state) {
    if (field_14)
        field_14->AddReference(&field_14);
}

// 0x4b5e90
int CEventPotentialWalkIntoObject::GetEventType() { return 44; }

// 0x4b5ea0
int CEventPotentialWalkIntoObject::GetLifeTime() { return 0; }

// 0x4b5eb0
int CEventPotentialWalkIntoObject::GetEventPriority() { return 27; }

// 0x4b5ec0
CEventPotentialWalkIntoObject::~CEventPotentialWalkIntoObject() {
    if (field_14) field_14->RemoveReference(&field_14);
}

// 0x4b5f20
bool CEventPotentialWalkIntoObject::TakesPriorityOver(CEvent* other) { return true; }

// 0x4b5f30
CEventPotentialWalkIntoPed::CEventPotentialWalkIntoPed(CReferenced* ped, CVector* pos, int moveState)
    : field_14(*pos), field_20(ped), field_24(moveState) {
    field_20->AddReference(&field_20);
}

// 0x4b5fb0
int CEventPotentialWalkIntoPed::GetEventType() { return 13; }

// 0x4b5fc0
int CEventPotentialWalkIntoPed::GetLifeTime() { return 0; }

// 0x4b5fd0
void* CEventPotentialWalkIntoPed::GetSourceEntity() { return field_20; }

// 0x4b5fe0
int CEventPotentialWalkIntoPed::GetEventPriority() { return 28; }

// 0x4b5ff0
CEventPotentialWalkIntoPed::~CEventPotentialWalkIntoPed() {
    if (field_20) field_20->RemoveReference(&field_20);
}

// 0x4b6050
bool CEventPotentialWalkIntoPed::AffectsPed(void* ped) {
    if (!ALIVE(ped) || !field_20 || field_24 == 1)
        return false;
    CTask* mine = TASKMGR(ped)->FindActiveTaskByType(0x4b2);
    if (!mine)
        mine = TASKMGR(ped)->FindActiveTaskByType(0x4bf);
    if (!mine)
        mine = TASKMGR(ped)->FindActiveTaskByType(0x4b3);
    if (mine) {
        CTask* other = TASKMGR(field_20)->FindActiveTaskByType(0x4b2);
        if (!other)
            other = TASKMGR(field_20)->FindActiveTaskByType(0x4bf);
        if (!other)
            other = TASKMGR(field_20)->FindActiveTaskByType(0x4b3);
        if (other && other->GetTaskType() == mine->GetTaskType())
            return false;
    }
    CTask* t = TASKMGR(ped)->FindActiveTaskByType(0x3a8);
    if (t && (CReferenced*)((CTaskComplexFollowPedFootsteps*)t)->field_c == field_20)
        return false;
    t = INTEL(ped)->Func_61d280(0x3e8);
    if (t && ((CTaskComplexKillPedOnFoot*)t)->field_10 == field_20)
        return false;
    t = TASKMGR(ped)->Func_6adb90();
    if (t && Func_6399d0(t))
        return true;
    return false;
}

// 0x4b61a0
bool CEventPotentialWalkIntoPed::TakesPriorityOver(CEvent* p0) {
    if (Func_4c5610(p0)) {
        return true;
    }
    int r0 = p0->GetEventPriority();
    return GetEventPriority() >= r0;
}

// 0x4b61e0
CEventVehicleHitAndRun::CEventVehicleHitAndRun(CReferenced* ped, CReferenced* vehicle)
    : field_c(ped), field_10(vehicle) {
    field_10->AddReference(&field_10);
    field_c->AddReference(&field_c);
}

// 0x4b6250
int CEventVehicleHitAndRun::GetEventType() { return 14; }

// 0x4b6260
int CEventVehicleHitAndRun::GetLifeTime() { return 0; }

// 0x4b6290
float CEventVehicleHitAndRun::GetLocalSoundLevel() { return 100.0f; }

// 0x4b62a0
int CEventVehicleHitAndRun::GetEventPriority() { return 14; }

// 0x4b62b0
CEventVehicleHitAndRun::~CEventVehicleHitAndRun() {
    if (field_10) field_10->RemoveReference(&field_10);
    if (field_c) field_c->RemoveReference(&field_c);
}

// 0x4b6320
CEventPedEnteredMyVehicle::CEventPedEnteredMyVehicle(CReferenced* ped, CReferenced* veh, int seat)
    : field_14(ped), field_18(veh), field_1c(seat) {
    field_14->AddReference(&field_14); // sic: no null checks
    field_18->AddReference(&field_18);
}

// 0x4b63a0
int CEventPedEnteredMyVehicle::GetEventType() { return 17; }

// 0x4b63b0
int CEventPedEnteredMyVehicle::GetLifeTime() { return 0; }

// 0x4b63c0
void* CEventPedEnteredMyVehicle::GetSourceEntity() { return field_14; }

// 0x4b63d0
float CEventPedEnteredMyVehicle::GetLocalSoundLevel() { return 60.0f; }

// 0x4b63e0
int CEventPedEnteredMyVehicle::GetEventPriority() { return 39; }

// 0x4b63f0
CEventPedEnteredMyVehicle::~CEventPedEnteredMyVehicle() {
    if (field_14) field_14->RemoveReference(&field_14);
    if (field_18) field_18->RemoveReference(&field_18);
}

// 0x4b64b0
CEventRevived::CEventRevived() {}

// 0x4b64d0
int CEventRevived::GetEventType() { return 18; }

// 0x4b64e0
int CEventRevived::GetLifeTime() { return 0; }

// 0x4b64f0
int CEventRevived::GetEventPriority() { return 74; }

// 0x4b6500
CEventRevived::~CEventRevived() {}

// 0x4b65a0
int CEventChatPartner::GetEventType() { return 19; }

// 0x4b65b0
int CEventChatPartner::GetLifeTime() { return 0; }

// 0x4b65c0
int CEventChatPartner::GetEventPriority() { return 5; }

// 0x4b65d0
CEventChatPartner::~CEventChatPartner() {
    if (field_10) field_10->RemoveReference(&field_10);
}

// 0x4b6630
bool CEventChatPartner::AffectsPed(void* ped) {
    if (static_cast<CPed*>(ped)->IsAlive() && field_10)
        return true;
    return false;
}

// 0x4b6660
CEventSexyPed::CEventSexyPed(CReferenced* ped) : field_14(ped) {
    if (field_14)
        field_14->AddReference(&field_14);
}

// 0x4b66d0
int CEventSexyPed::GetEventType() { return 20; }

// 0x4b66e0
int CEventSexyPed::GetLifeTime() { return 0; }

// 0x4b66f0
void* CEventSexyPed::GetSourceEntity() { return field_14; }

// 0x4b6700
int CEventSexyPed::GetEventPriority() { return 4; }

// 0x4b6710
CEventSexyPed::~CEventSexyPed() {
    if (field_14) field_14->RemoveReference(&field_14);
}

static CTask* FindMatchingPedTask_4b67(void* ped) {
    CTask* t = INTEL(ped)->taskMgr.FindActiveTaskByType(0x4b2);
    if (!t)
        t = INTEL(ped)->taskMgr.FindActiveTaskByType(0x4bf);
    if (!t)
        t = INTEL(ped)->taskMgr.FindActiveTaskByType(0x4b3);
    return t;
}

// 0x4b6770
bool CEventSexyPed::AffectsPed(void* ped) {
    if (!((CPed*)ped)->IsAlive() || !field_14 || !((CPed*)field_14)->IsAlive())
        return false;
    if (gObj_ca21e0_4b3.Func_635f30(ped) && gObj_ca21e0_4b3.Func_635f70(ped) == field_14)
        return false;
    CTask* pedTask = FindMatchingPedTask_4b67(ped);
    if (!pedTask)
        return true;
    CTask* otherTask = FindMatchingPedTask_4b67(field_14);
    if (!otherTask)
        return true;
    int type = otherTask->GetTaskType();
    return pedTask->GetTaskType() != type;
}

// 0x4b68e0
int CEventSexyVehicle::GetEventType() { return 21; }

// 0x4b68f0
int CEventSexyVehicle::GetLifeTime() { return 0; }

// 0x4b6900
int CEventSexyVehicle::GetEventPriority() { return 3; }

// 0x4b6910
CEventSexyVehicle::~CEventSexyVehicle() {
    if (field_c) field_c->RemoveReference(&field_c);
}

// 0x4b69a0
CEventPedToChase::CEventPedToChase(CReferenced* ped) : field_c(ped) {
    if (field_c)
        field_c->AddReference(&field_c);
}

// 0x4b6a00
int CEventPedToChase::GetEventType() { return 25; }

// 0x4b6a10
int CEventPedToChase::GetLifeTime() { return 0; }

// 0x4b6a20
int CEventPedToChase::GetEventPriority() { return 1; }

// 0x4b6a30
CEventPedToChase::~CEventPedToChase() {
    if (field_c) field_c->RemoveReference(&field_c);
}

// 0x4b6a90
bool CEventPedToChase::AffectsPed(void* ped) {
    // Keep the original explicit normalization of the predicate.
    return ALIVE(ped) ? true : false;
}

// 0x4b6ab0
CEventPedToFlee::CEventPedToFlee(CReferenced* ped) : field_c(ped) {
    if (field_c)
        field_c->AddReference(&field_c);
}

// 0x4b6b10
int CEventPedToFlee::GetEventType() { return 26; }

// 0x4b6b20
int CEventPedToFlee::GetLifeTime() { return 0; }

// 0x4b6b30
int CEventPedToFlee::GetEventPriority() { return 2; }

// 0x4b6b40
CEventPedToFlee::~CEventPedToFlee() {
    if (field_c) field_c->RemoveReference(&field_c);
}

// 0x4b6ba0
bool CEventPedToFlee::AffectsPed(void* ped) {
    // Keep the original explicit normalization of the predicate.
    return ALIVE(ped) ? true : false;
}

// 0x4b6540
CEventChatPartner::CEventChatPartner(bool leader, CReferenced* partner) : field_10(partner) {
    pad_c[0] = leader; // +0xc
    if (field_10)
        field_10->AddReference(&field_10);
}

// 0x4b6bc0
CEventAttractor::CEventAttractor(char* effect, CReferenced* entity, bool b)
    : field_14(effect), field_18(entity), field_1c(b) {
    if (field_18)
        field_18->AddReference(&field_18);
}

// 0x4b6c40
int CEventAttractor::GetEventType() { return 27; }

// 0x4b6c50
int CEventAttractor::GetLifeTime() { return 0; }

// 0x4b6c60
int CEventAttractor::GetEventPriority() { return 0; }

// 0x4b6c70
CEventAttractor::~CEventAttractor() {
    if (field_18) field_18->RemoveReference(&field_18);
}

// is the 2d effect one of the model's (model id at entity +0x22) effects of type 3?
// 0x4b6cd0
bool Func_4b6cd0(CReferenced* entity, char* effect) {
    CModelInfo* mi = (CModelInfo*)((char*)gModelInfos_4b3[((CEntity*)entity)->m_modelIndex]);
    for (int i = 0; i < (*(unsigned char*)&mi->pad_0[13]); i++) {
        char* e = ((CModelInfo*)((char*)mi))->Get2dEffect(i);
        if (effect[0xc] == 3 && effect == e)
            return true;
    }
    return false;
}

// 0x4b6d20
bool CEventAttractor::AffectsPed(void* ped) {
    if (!ALIVE(ped))
        return false;
    if (GetEventType() == 27 && !field_18)
        return false;
    if (GetEventType() == 27 && !Func_4b6cd0(field_18, field_14))
        return false;
    if (INTEL(ped)->Func_61d280(0x4bf))
        return false;
    if (*(int*)((char*)ped + 0x598) == 6 && GetEventType() == 27) {
        if (*(int*)(FindPlayerWanted(-1) + 0x2c))
            return false;
        if (field_14[0x34] != 5 || !Func_62eac0(*(short*)((char*)ped + 0x22), field_14 + 0x38))
            return false;
    }
    CIntel_4b3* in = INTEL(ped); // a local: `lea ecx,[ecx+0x4]` for the task manager, not `add`
    CTask* t = in->taskMgr.GetActiveTask();
    if (t && !field_1c && t->GetTaskType() == 0xe9)
        return false;
    if (field_14[0x34] == 4 && !(char)Func_4b36b0()) // (char): the original tests al only
        return false;
    if (field_1c)
        return true;
    if (RandomRange(0, 100) >= *(unsigned char*)(field_14 + 0x35))
        return false;
    if (RandomRange(0, 100) >= *(unsigned char*)(field_14 + 0x36))
        return true;
    if (!gObj_ca21e0_4b3.Func_635f30(ped)) {
        int time = RandomRange(2000, 4000);
        CVector pos;
        Func_5b3320_4b3(&pos, ((CEntity_4b3*)field_18)->GetMatrix(), (CVector*)field_14);
        gObj_ca21e0_4b3.Func_636750("CEventAttractor", ped, 0, time, -1, &pos, 0, 0.25f, 500, 3, 0);
    }
    return false;
}

// 0x4b6f40
int CEventVehicleToSteal::GetEventType() { return 28; }

// 0x4b6f50
int CEventVehicleToSteal::GetLifeTime() { return 0; }

// 0x4b6f60
int CEventVehicleToSteal::GetEventPriority() { return 7; }

// 0x4b6f70
CEventVehicleToSteal::~CEventVehicleToSteal() {
    if (field_c) field_c->RemoveReference(&field_c);
}

// 0x4b7090
CEventAcquaintancePed::CEventAcquaintancePed(CReferenced* ped) : field_14(ped) {
    if (field_14)
        field_14->AddReference(&field_14);
}

// 0x4b7100
CEventAcquaintancePed::~CEventAcquaintancePed() {
    if (field_14) field_14->RemoveReference(&field_14);
}

// 0x4b7160
bool CEventAcquaintancePed::TakesPriorityOver(CEvent* other) {
    int otherType = other->GetEventType();
    if (otherType != GetEventType()) {
        int otherPriority = other->GetEventPriority();
        return otherPriority <= GetEventPriority();
    }
    bool mineIsPlayer = field_14 && ((CPed*)field_14)->IsPlayer();
    CReferenced* otherPed = ((CEventAcquaintancePed*)other)->field_14;
    bool theirsIsPlayer = otherPed && ((CPed*)otherPed)->IsPlayer();
    return mineIsPlayer && !theirsIsPlayer;
}

// 0x4b71e0
bool CEventAcquaintancePed::AffectsPedGroup(void* group) {
    if (!field_14)
        return false;
    CMembership_4b3* m = (CMembership_4b3*)((char*)group + 8);
    if (m->IsMember(field_14))
        return false;
    if ((GetEventType() == 0x27 || GetEventType() == 0x26) && field_14 == *(CReferenced**)group)
        return false;
    if (GetEventType() == 0x27 || GetEventType() == 0x26) {
        if (m->Func_6120b0() && ((CPed*)m->Func_6120b0())->IsPlayer())
            return false;
        int idx = *(int*)(*(char**)(FindPlayerPed(-1) + 0x480) + 0x38);
        if (gPedGroups_4b3[idx].membership.IsMember(field_14))
            return false;
    }
    return true;
}

// 0x4b72b0
bool CEventAcquaintancePed::AffectsPed(void* ped) {
    if (!field_14)
        return false;
    if (*(int*)((char*)ped + 0x730) || !ALIVE(ped) || !ALIVE(field_14))
        return false;
    return !PedsInSameGroup(ped, field_14);
}

// 0x4b7410
bool CEventSeenCop::AffectsPed(void* ped) {
    if (!field_14)
        return false;
    if (*(int*)((char*)ped + 0x730))
        return false;
    if (!ALIVE(ped))
        return false;
    if (!ALIVE(field_14))
        return false;
    // The ternary keeps MSVC from clearing ECX before the final test.
    return PedsInSameGroup(ped, field_14) ? false : true;
}

// 0x4b74e0
int CEventVehicleThreat::GetEventType() { return 30; }

// 0x4b74f0
int CEventVehicleThreat::GetLifeTime() { return 0; }

// 0x4b7500
int CEventVehicleThreat::GetEventPriority() { return 19; }

// 0x4b7510
CEventVehicleThreat::~CEventVehicleThreat() {
    if (field_14) field_14->RemoveReference(&field_14);
}

// 0x4b75c0
int CEventKnockOffBike::GetEventType() { return 8; }

// 0x4b75d0
int CEventKnockOffBike::GetLifeTime() { return 0; }

// 0x4b75e0
float CEventKnockOffBike::GetLocalSoundLevel() { return 60.0f; }

// 0x4b75f0
int CEventKnockOffBike::GetEventPriority() { return 70; }

// 0x4b7600 target: ??0CEventKnockOffBike@@QAE@PAVCReferenced@@PAUCVector@@1MMEEH0_N2@Z
CEventKnockOffBike::CEventKnockOffBike(CReferenced* bike, CVector* a, CVector* b, float f24, float f28,
                                       unsigned char c36, unsigned char c34, int i2c, CReferenced* ped, bool bit0,
                                       bool bit1) {
    field_c = *a;
    field_18 = *b;
    field_24 = f24;
    field_28 = f28;
    field_2c = i2c;
    field_30 = ped;
    field_34 = c34;
    field_35_b1 = bit1;
    field_35_b0 = bit0;
    field_36 = c36;
    field_37 = 0;
    field_38 = bike;
    if (field_38)
        field_38->AddReference(&field_38);
    if (field_30)
        field_30->AddReference(&field_30);
}

// 0x4b7760
CEventKnockOffBike::~CEventKnockOffBike() {
    if (field_38) field_38->RemoveReference(&field_38);
    if (field_30) field_30->RemoveReference(&field_30);
}

// 0x4b77d0
bool CEventKnockOffBike::AffectsPed(void* p) {
    CPed* ped = (CPed*)p;
    if (!ped->IsAlive())
        return false;

    CVehicle* bike = (CVehicle*)field_38;
    if (bike && bike->m_status == 12)
        return false;
    if ((ped->field_474 & 0x18000000) == 0x08000000 && !field_35_b1)
        return false;

    if (!bike)
        return false;

    CPed* driver = bike->m_driver;
    CPed** passengers = (CPed**)((char*)bike + 0x464);
    if (driver != ped && passengers[0] != ped && passengers[1] != ped && passengers[2] != ped)
        return false;
    if (driver == ped)
        field_35_b0 = true;
    return true;
}

// 0x4b7f50
bool CEventKnockOffBike::IsCriminalEvent() { return true; }

// 0x4b7fd0
int CEventGunAimedAt::GetEventType() { return 31; }

// 0x4b7fe0
int CEventGunAimedAt::GetLifeTime() { return 0; }

// 0x4b7ff0
void* CEventGunAimedAt::GetSourceEntity() { return field_14; }

// 0x4b8000
int CEventGunAimedAt::GetEventPriority() { return 50; }

// 0x4b8010
CEventGunAimedAt::~CEventGunAimedAt() {
    if (field_14) field_14->RemoveReference(&field_14);
}

// 0x4b82d0
CEventScriptCommand::CEventScriptCommand(int a, CTask* task, bool b) : field_c(a), field_10((COwned*)task), field_14(b) {}

// 0x4b8300
int CEventScriptCommand::GetEventType() { return 32; }

// 0x4b8310
int CEventScriptCommand::GetLifeTime() { return 0; }

// 0x4b8370
CTask* CEventScriptCommand::CloneScriptTask() {
    CTask* t = 0;
    if (field_10)
        t = ((CTask*)field_10)->Clone();
    return t;
}

struct CScriptCommandPed_4b8 {
    int IsAlive(); // 0x5fbea0
};

// 0x4b8390
int CEventScriptCommand::IsValid(void* ped) {
    if (ped)
        return static_cast<CScriptCommandPed_4b8*>(ped)->IsAlive();
    if (!field_8 && field_4 > GetLifeTime())
        return 0;
    return 1;
}

// 0x4b83d0
bool CEventScriptCommand::AffectsPed(void* ped) {
    return ALIVE(ped) || field_14;
}

// 0x4b8400
int CEventScriptCommand::GetEventPriority() {
    if (field_14)
        return 75;
    if (field_10) {
        CTask* t = (CTask*)field_10;
        if (t->GetTaskType() == 0x191 && (*((unsigned char*)t + 0xc) & 2))
            return 71;
        if (t->GetTaskType() == 0xd4 || t->GetTaskType() == 0x518 || t->GetTaskType() == 0x640 || t->GetTaskType() == 0xd9)
            return 71;
    }
    return 53;
}

// 0x4b8320
CEventScriptCommand::~CEventScriptCommand() { delete field_10; }

// 0x4b8490
bool CEventScriptCommand::TakesPriorityOver(CEvent* other) {
    if (field_14 && other->GetEventType() == 10)
        return true;
    if (field_14 && other->GetEventType() == 9)
        return true;
    int otherPriority = other->GetEventPriority();
    return GetEventPriority() >= otherPriority;
}

// 0x4b84f0
bool CEventInAir::AffectsPed(void* ped) {
    CTask* t = TASKMGR(ped)->GetActiveTask();
    if (t && (t->GetTaskType() == 0x6c || t->GetTaskType() == 0x201 || t->GetTaskType() == 0xf0))
        return false;
    t = TASKMGR(ped)->Func_6adb90();
    if (t && t->GetTaskType() == 0xcf)
        return false;
    if (*(int*)((char*)ped + 0xdc) || !(*(unsigned char*)((char*)ped + 0x1c) & 1) || *(int*)((char*)ped + 0xfc))
        return false;
    if (!Func_60dae0(ped))
        return false;
    return ALIVE(ped);
}

// 0x4b85a0
CEventInAir::CEventInAir() {}

// 0x4b85c0
int CEventInAir::GetEventType() { return 33; }

// 0x4b85d0
int CEventInAir::GetLifeTime() { return 0; }

// 0x4b85e0
int CEventInAir::GetEventPriority() { return 61; }

// 0x4b85f0
CEventInAir::~CEventInAir() {}

// 0x4b8660
int CEventVehicleDied::GetEventType() { return 35; }

// 0x4b8670
int CEventVehicleDied::GetLifeTime() { return 0; }

// 0x4b8680
int CEventVehicleDied::GetEventPriority() { return 72; }

// 0x4b8690
CEventVehicleDied::~CEventVehicleDied() {
    if (field_c) field_c->RemoveReference(&field_c);
}

// 0x4b87e0
bool CEventLeaderEnteredCarAsDriver::TakesPriorityOver(CEvent* other) { return true; }

// 0x4b8870
bool CEventLeaderExitedCarAsDriver::TakesPriorityOver(CEvent* other) { return true; }

// 0x4b8940
bool CEventLeaderQuitEnteringCarAsDriver::TakesPriorityOver(CEvent* other) { return true; }

// 0x4b89d0
CEventVehicleOnFire::CEventVehicleOnFire(CVehicle* vehicle) : field_14((CReferenced*)vehicle) {
    if (field_14)
        field_14->AddReference(&field_14);
}

// 0x4b8a40
int CEventVehicleOnFire::GetEventType() { return 79; }

// 0x4b8a50
int CEventVehicleOnFire::GetLifeTime() { return 0; }

// 0x4b8a60
float CEventVehicleOnFire::GetLocalSoundLevel() { return 60.0f; }

// 0x4b8a70
int CEventVehicleOnFire::GetEventPriority() { return 54; }

// 0x4b8a80
CEventVehicleOnFire::~CEventVehicleOnFire() {
    if (field_14) field_14->RemoveReference(&field_14);
}

// 0x4b8ba0
CEventHitByWaterCannon::CEventHitByWaterCannon(const Vec3& a, const Vec3& b) : field_c(a), field_18(b) {}

// 0x4c05a0
CEvent* CEventHitByWaterCannon::Clone() { return new CEventHitByWaterCannon(field_c, field_18); }

// 0x4b8be0
int CEventHitByWaterCannon::GetEventType() { return 64; }

// 0x4b8bf0
int CEventHitByWaterCannon::GetLifeTime() { return 0; }

// 0x4b8c00
float CEventHitByWaterCannon::GetLocalSoundLevel() { return 55.0f; }

// 0x4b8c10
int CEventHitByWaterCannon::GetEventPriority() { return 64; }

// 0x4b8c20
CEventHitByWaterCannon::~CEventHitByWaterCannon() {}

// 0x4b8c80
CEventInWater::CEventInWater(float f) : field_c(f) {}

// 0x4b8ca0
int CEventInWater::GetEventType() { return 66; }

// 0x4b8cb0
int CEventInWater::GetLifeTime() { return 0; }

// 0x4b8cc0
int CEventInWater::GetEventPriority() { return 62; }

// 0x4b8cd0
CEventInWater::~CEventInWater() {}

// 0x4c05f0
CEvent* CEventInWater::Clone() { return new CEventInWater(field_c); }

// 0x4b8d40
bool CEventInWater::TakesPriorityOver(CEvent* p0) {
    if (p0->GetEventType() != 8) {
        if (p0->GetEventType() != 9) {
            int r0 = p0->GetEventType();
            if (r0 == 93 && field_c > 1.0f) {
                return true;
            }
            int r1 = p0->GetEventPriority();
            return GetEventPriority() >= r1;
        }
    }
    return true;
}

// 0x4b8db0
CEventStuckInAir::CEventStuckInAir(CPed* ped) : field_c((CReferenced*)ped) {
    if (field_c)
        field_c->AddReference(&field_c);
}

// 0x4b8e10
int CEventStuckInAir::GetEventType() { return 93; }

// 0x4b8e20
int CEventStuckInAir::GetLifeTime() { return 0; }

// 0x4b8e30
bool CEventStuckInAir::CanBeInterruptedBySameEvent() { return true; }

// 0x4b8e40
CEventStuckInAir::~CEventStuckInAir() {
    if (field_c) field_c->RemoveReference(&field_c);
}

// 0x4b8ea0
bool CEventStuckInAir::AffectsPed(void* ped) {
    if (((unsigned char*)ped)[0x46c] & 1)
        return false;
    // The ternary keeps the zero as an immediate in the original comparison.
    return INTEL(ped)->field_272 == 0 ? false : true;
}

// 0x4b8ed0
bool CEventStuckInAir::TakesPriorityOver(CEvent* other) {
    if (other->GetEventPriority() < 74 && other->GetEventType() != 93)
        return true;
    int priority = other->GetEventPriority();
    return GetEventPriority() >= priority;
}

// 0x4b8f20
int CEventStuckInAir::GetEventPriority() {
    struct IntelligenceView {
        char pad_0[0x34];
        CEventHandler_4cd handler;
    };
    if (field_c) {
        IntelligenceView* intel = (IntelligenceView*)INTEL(field_c);
        if (intel->handler.GetCurrentEventType() != 93 && INTEL(field_c)->field_70 > 1)
            return 75;
    }
    return 63;
}

// 0x4b9060
CEventCopCarBeingStolen::CEventCopCarBeingStolen(CReferenced* ped, CReferenced* vehicle)
    : field_c(ped), field_10(vehicle) {
    if (field_c)
        field_c->AddReference(&field_c);
    if (field_10)
        field_10->AddReference(&field_10);
}

// 0x4b90e0
int CEventCopCarBeingStolen::GetEventType() { return 16; }

// 0x4b90f0
int CEventCopCarBeingStolen::GetLifeTime() { return 0; }

// 0x4b9100
int CEventCopCarBeingStolen::GetEventPriority() { return 38; }

// 0x4b9110
CEventCopCarBeingStolen::~CEventCopCarBeingStolen() {
    if (field_c) field_c->RemoveReference(&field_c);
    if (field_10) field_10->RemoveReference(&field_10);
}

// 0x4b9180
bool CEventCopCarBeingStolen::AffectsPed(void* ped) {
    if (!field_c || !field_10 || !((CPed*)field_c)->IsAlive() ||
        !((CPed*)ped)->IsAlive())
        return false;
    char* p = (char*)ped;
    return *(int*)(p + 0x598) == 6 && *(CReferenced**)(p + 0x58c) == field_10 &&
           (*(unsigned*)(p + 0x46c) & 0x100) != 0;
}

// 0x4b9280
int CEventVehicleDamage::GetLifeTime() { return 0; }

// 0x4b9290
float CEventVehicleDamage::GetLocalSoundLevel() { return 55.0f; }

// 0x4b92a0
int CEventVehicleDamage::GetEventPriority() { return 49; }

// 0x4b92b0
CEventVehicleDamage::~CEventVehicleDamage() {
    if (field_14) field_14->RemoveReference(&field_14);
    if (field_18) field_18->RemoveReference(&field_18);
}

// 0x4b9440
int CEventSpecial::GetEventType() { return 42; }

// 0x4b9450
int CEventSpecial::GetLifeTime() { return 0; }

// 0x4b9460
bool CEventSpecial::AffectsPed(void* p) { return true; }

// 0x4c0750
CEvent* CEventSpecial::CloneEditable() { return new CEventSpecial; }

// 0x4b9470
int CEventSpecial::GetEventPriority() { return 52; }

// 0x4b9500
int CEventGotKnockedOverByCar::GetEventType() { return 43; }

// 0x4b9510
int CEventGotKnockedOverByCar::GetLifeTime() { return 0; }

// 0x4b9520
float CEventGotKnockedOverByCar::GetLocalSoundLevel() { return 55.0f; }

// 0x4b9530
int CEventGotKnockedOverByCar::GetEventPriority() { return 37; }

// 0x4b9540
CEventGotKnockedOverByCar::~CEventGotKnockedOverByCar() {
    if (field_14) field_14->RemoveReference(&field_14);
}

// 0x4b9660
int CEventCarUpsideDown::GetEventType() { return 45; }

// 0x4b9670
int CEventCarUpsideDown::GetLifeTime() { return 0; }

// 0x4b9680
int CEventCarUpsideDown::GetEventPriority() { return 18; }

// 0x4b9690
CEventCarUpsideDown::~CEventCarUpsideDown() {
    if (field_c) field_c->AddReference(&field_c);
} // sic: adds a reference instead of removing it

// 0x4b9770
CEventPotentialWalkIntoFire::CEventPotentialWalkIntoFire(const Vec3& v, float f, int n) : field_14(v), field_20(f), field_28(n) {
    if (f < 1.0f) field_24 = 0.7f;
    else if (f < 2.0f) field_24 = 1.0f;
    else field_24 = 1.5f;
    field_24 += 0.35f;
}

// 0x4b9800
int CEventPotentialWalkIntoFire::GetEventType() { return 46; }

// 0x4b9810
int CEventPotentialWalkIntoFire::GetLifeTime() { return 0; }

// 0x4b9820
int CEventPotentialWalkIntoFire::GetEventPriority() { return 31; }

// 0x4b9830
CEventPotentialWalkIntoFire::~CEventPotentialWalkIntoFire() {}

// 0x4b9840
CEventFireNearby::CEventFireNearby(const Vec3& v) : field_14(v) {}

// 0x4b9880
int CEventFireNearby::GetEventType() { return 59; }

// 0x4b9890
int CEventFireNearby::GetLifeTime() { return 0; }

// 0x4b98a0
int CEventFireNearby::GetEventPriority() { return 17; }

// 0x4b98b0
CEventFireNearby::~CEventFireNearby() {}

// 0x4b9900
bool CEventFireNearby::TakesPriorityOver(CEvent* other) { return true; }

// Scalar deleting dtors. The exe has them after this row (0x4bd420-0x4bf690, row unit_4ba135),
// but they come from the vtables this file emits (ctors and dtors here), so they are matched here.
// 0x4ba140
bool CUnk_4ba135::Func_4ba140(int a0) { return field_4[a0].free; }

// 0x4ba160
unsigned char CUnk_4ba135_2::Func_4ba160(int a0) { return field_4[a0] & 127; }

// 0x4ba180
void CUnk_4ba135_2::Func_4ba180(int a0, char a1) {
    if (a1) {
        field_4[a0] |= 128;
        return;
    }
    field_4[a0] &= 127;
}

// 0x4ba1b0
void CUnk_4ba135::Func_4ba1b0(int a0, char a1) { field_4[a0].id = a1; }

// sound level heard at pos: Vfunc12 minus 10 log10(d^2) and d / 100 for the distance d (at least
// 1, 1000 if unknown) to the event's position (type 62) or source entity; 0 if from another entity
// 0x4ba280
float CEventEditableResponse::Func_4ba280(void* entity, CVector* pos) {
    if (entity && GetSourceEntity() != entity)
        return 0.0f;
    if (GetLocalSoundLevel() == 0.0f)
        return 0.0f;
    float dist = 1000.0f;
    if (GetEventType() == 62) {
        CVector* p = &((CEventSoundQuiet*)this)->field_20;
        CVector d = {pos->x - p->x, pos->y - p->y, pos->z - p->z};
        dist = sqrtf(d.y * d.y + d.x * d.x + d.z * d.z);
        if (!(1.0f <= dist))
            dist = 1.0f;
    } else if (GetSourceEntity()) {
        char* e = (char*)GetSourceEntity();
        CMatrix* m = *(CMatrix**)(e + 0x14);
        CVector* p = m ? &m->pos : (CVector*)(e + 4);
        CVector d = {pos->x - p->x, pos->y - p->y, pos->z - p->z};
        dist = sqrtf(d.y * d.y + d.x * d.x + d.z * d.z);
        if (!(1.0f <= dist))
            dist = 1.0f;
    }
    double dd = dist;
    float level = GetLocalSoundLevel();
    return level - log10f((float)(dd * dd)) * 10.0 - dist / 100.0;
}

// 0x4ba430
void Func_4ba430() { Func_4b3a70(); }

// 0x4ba560
void Func_4ba560() { Func_4b3c00(); }

struct CPedAcquaintances_4ba {
    int GetAcquaintances(int kind); // 0x625320
};
int GetPedTypeBit(int type); // 0x6251d0

// 0x4ba6b0
bool CEventEditableResponse::Func_4ba6b0(void* ped) {
    if (!field_c)
        return false;
    CIntel_4b3* intelligence = (CIntel_4b3*)((char*)INTEL(ped));
    float radius = (*(float*)&intelligence->pad_74[84]);
    int limit = (*(int*)&intelligence->pad_74[80]);
    if (limit == 0)
        return false;
    int acquaintances = ((CPedAcquaintances_4ba*)((char*)ped + 0x4e0))->GetAcquaintances(0);
    char** nearbyPeds = (char**)((char*)INTEL(ped) + 0x130);
    int queued = 0;
    for (int i = 0; i < 16 && queued < limit; ++i) {
        char* other = nearbyPeds[i];
        if (!other)
            continue;
        int type = *(int*)((char*)ped + 0x598);
        int otherType = *(int*)(other + 0x598);
        if (type == 6) {
            if (otherType != 6)
                continue;
            char* playerData = *(char**)(FindPlayerPed(0) + 0x480);
            char* wanted = playerData ? *(char**)playerData : 0;
            if (*(int*)(wanted + 0x2c))
                continue;
        } else if (((CPed*)ped)->IsPlayer()) {
            int otherAcquaintances = ((CPedAcquaintances_4ba*)(other + 0x4e0))->GetAcquaintances(0);
            if (!(GetPedTypeBit(*(int*)((char*)ped + 0x598)) & otherAcquaintances))
                continue;
        } else if (!(GetPedTypeBit(*(int*)(other + 0x598)) & acquaintances)) {
            continue;
        }
        CMatrix* matrix = *(CMatrix**)(other + 0x14);
        const CVector& position = matrix ? matrix->pos : *(CVector*)(other + 4);
        const CVector& origin = *((CEntity_4b3*)ped)->GetPosition();
        float dx = origin.x - position.x;
        float dy = origin.y - position.y;
        float dz = origin.z - position.z;
        float distanceSquared = dx * dx + dy * dy + dz * dz;
        float radiusSquared = radius * radius;
        if (!(distanceSquared < radiusSquared))
            continue;
        CEventEditableResponse* copy = (CEventEditableResponse*)Clone();
        copy->field_e = 200;
        copy->field_c = false;
        if (QueueAcquaintanceEvent_4b3980((CReferenced*)other, copy))
            ++queued;
        else
            delete copy;
    }
    return queued != 0;
}

template struct ObjectPool<CEventPoolSlot>;
int GetPedGroupIndex(void* g);  // 0x613a50
extern char gPedGroupActive[8]; // 0xc96768
// group events whose time (+0xc) has come: a copy of each goes, wrapped in a CEventGroupEvent for
// the ped, to its active group's intelligence (+0x30); then the slot is cleared
// 0x4ba570
void Func_4ba570() {
    for (int i = 0; i < 8; i++) {
        CReferenced** ped = (CReferenced**)gVehicleEvents_b12788[i];
        CEvent** ev = (CEvent**)(gVehicleEvents_b12788[i] + 8);
        unsigned* time = (unsigned*)(gVehicleEvents_b12788[i] + 0xc);
        if (*ped) {
            if (*time >= (unsigned)g_c0fd74)
                continue;
            char* g = (char*)FindPedGroupOf(*ped);
            if (g) {
                int idx = GetPedGroupIndex(g);
                if (idx >= 0 && gPedGroupActive[idx]) {
                    CEventGroupEvent ge(*ped, (COwned*)(*ev)->Clone());
                    ((CPedGroupIntel*)(g + 0x30))->AddEvent(&ge);
                }
            }
            if (*ped) {
                (*ped)->RemoveReference(ped);
                *ped = 0;
            }
        }
        if (*ev) {
            delete *ev;
            *ev = 0;
        }
        *time = -1;
    }
}

extern char* gModelInfos_4ba[]; // 0xb12818
// true for a building flagged 0x400000 at +0x1c, or one whose model's bounding box (col model +0x14)
// is low (under 2) and narrow (under 6) in x or y, or narrow in both
// 0x4bacc0
bool Func_4bacc0(void* building) {
    if (*(unsigned*)((char*)building + 0x1c) & 0x400000)
        return true;
    CVector bmin, bmax;
    CVector size;
    {
        CVector* bb = *(CVector**)(gModelInfos_4ba[*(short*)((char*)building + 0x22)] + 0x14);
        bmin = bb[0];
        bmax = bb[1];
    }
    size.x = bmax.x - bmin.x;
    size.y = bmax.y - bmin.y;
    size.z = bmax.z - bmin.z;
    bool r = false;
    float sx = fabsf(size.x);
    float sy = fabsf(size.y);
    if (size.z < 2.0f && (sx < 6.0f || sy < 6.0f))
        r = true;
    else if (sx < 6.0f && sy < 6.0f)
        r = true;
    return r;
}

// Draft helpers for 0x4bb140, 0x4bb600, 0x4bbb40. Thiscall receivers are passed as the first argument
// (ecx is not modelled). Raw globals and offsets are kept as the asm uses them.
template <class T>
static inline T& At_4bb(void* base, int off) { return *(T*)((char*)base + off); }
struct CVirt_4bb { // vtable slots only (never constructed here)
    virtual void s0();
    virtual int s1();
    virtual void s2();
    virtual void s3();
    virtual int s4();
    virtual void s5();
    virtual bool s6(void* a, int b, void* c);
};
#include "PedIntelligence.h"
#include "tasks/TaskSimpleClasses.h"
#include "Vector2D.h"
// Thiscall wrappers: the drafts pass the receiver first; these forward it as `this` (ecx).
static inline char Func_5fbea0_4bb(void* ped) { return ((CPed*)ped)->IsAlive(); }                                        // 0x5fbea0
static inline void* Func_6ad8f0_4bb(void* mgr, int type) { return ((CUnk_6ac4b8_2*)mgr)->FindTaskByType(type); }         // 0x6ad8f0
static inline void* Func_6ad8d0_4bb(void* mgr) { return (void*)((CUnk_6ac4b8_2*)mgr)->Func_6ad8d0(); }                   // 0x6ad8d0
static inline void* Func_6adb90_4bb(void* mgr) { return ((CUnk_6ac4b8_2*)mgr)->Func_6adb90(); }                          // 0x6adb90
unsigned int* Func_7771e0_4bb(int type, char b);                                                                         // 0x7771e0
static inline bool Func_5fb9a0_4bb(void* ped) { return ((CPed*)ped)->IsPlayer(); }                                       // 0x5fb9a0
static inline bool Func_5557b0_4bb(void* ped, int type, bool* out) { return ((CPhysical*)ped)->Func_5557b0(type, out); } // 0x5557b0
static inline void* Func_61d4b0_4bb(void* intel) { return ((CUnk_61bb76*)intel)->GetTaskJetPack(); }                     // 0x61d4b0
// 0x61d2d0 / 0x61d310 take the ped's intelligence (ped +0x47c)
static inline void* Func_61d2d0_4bb(void* ped) { return ((CPed*)ped)->GetIntelligence()->Func_61d2d0(); }
static inline void* Func_61d310_4bb(void* ped) { return ((CPed*)ped)->GetIntelligence()->Func_61d310(); }
// 0x4c1cf0 on the ped's event handler (intelligence +0x38)
static inline void* Func_4c1cf0_4bb(void* ped) { return ((CEventHandler*)((char*)((CPed*)ped)->m_intelligence + 0x38))->Func_4c1cf0(); }
static inline bool Func_4b3510_4bb(void* task) { return ((CTaskSimpleFight*)task)->Func_4b3510(); }                                          // 0x4b3510
static inline int Func_4b34f0_4bb(void* task) { return ((CTaskSimpleFight*)task)->GetComboAnimGroup(); }                                     // 0x4b34f0
static inline bool Func_4b3540_4bb(void* task) { return ((CTaskSimpleFight*)task)->Func_4b3540() != 0; }                                     // 0x4b3540
static inline void Func_600510_4bb(void* ped, float* out, int n, char b) { ((CPed*)ped)->GetBonePosition_600510((CVector*)out, n, b != 0); } // 0x600510
static inline void Func_5b3380_4bb(float* v) { ((CVector*)v)->Normalise(); }                                                                 // 0x5b3380
// 0x5539e0 ApplyMoveForce after a 2D push direction from `by` towards/away from `p` (0x451f20 normalises it)
static void PushAway_4bb(char* p, char* by, float k) {
    float* pb = At_4bb<char*>(by, 0x14) ? (float*)(At_4bb<char*>(by, 0x14) + 0x30) : (float*)(by + 4);
    float* pp = At_4bb<char*>(p, 0x14) ? (float*)(At_4bb<char*>(p, 0x14) + 0x30) : (float*)(p + 4);
    CVector2D d;
    d.x = pb[0] - pp[0];
    d.y = pb[1] - pp[1];
    d.Normalise();
    At_4bb<unsigned>(p, 0x46c) &= 0xfffffffcu;
    CVector f;
    f.x = k * d.x;
    f.y = k * d.y;
    f.z = *(float*)0x008a4560;
    ((CPhysical*)p)->ApplyMoveForce(f);
}
static inline float Func_621a80_4bb(void* intel, void* other, int a) { return ((CUnk_61bb76*)intel)->Func_621a80((CEntity*)other, a); } // 0x621a80
float BranchBulkCall_570260(int);                                                                                                       // 0x570260
void* FirstAssocWithFlag(void* clump, int flags);                                                                                       // 0x4e09a0
int RandomRange(int lo, int hi);                                                                                                        // 0x407320
bool PedsInSameGroup(void* a, void* b);                                                                                                 // 0x613ac0
float DotProduct_4b3(CVector* a, CVector* b);                                                                                           // 0x410150
static inline char* TaskMgrOf_4bb(char* ped) { return *(char**)(ped + 0x47c) + 4; }

// 0x4bb140
bool CEventDamage::AffectsPed(void* p) {
    char* ev = (char*)this;
    char* ped = (char*)p;
    char* player;
    char* by;
    char* r;
    float d[3];
    float dot;
    unsigned char cl;
    if (ev[0x42] != 0 && ev[0x43] == 0)
        return true;
    if (!Func_5fbea0_4bb(ped))
        return false;
    player = (char*)FindPlayerPed(-1);
    if (ped == player && (*(unsigned char*)(*(char**)(player + 0x480) + 0x34) & 0x10) == 0)
        return false;
    if (At_4bb<int>(ev, 0x1c) == 0x35 && (At_4bb<unsigned>(ped, 0x470) & 0x100000) == 0)
        return false;
    player = (char*)FindPlayerPed(-1);
    if (ped == player) {
        by = At_4bb<char*>(ev, 0x14);
        if (by && (by[0x36] & 7) == 3 && At_4bb<int>(by, 0x598) == 8 && At_4bb<int>(ev, 0x1c) >= 0x10) {
            r = (char*)Func_6ad8f0_4bb(TaskMgrOf_4bb(by), 1000);
            if (!r || At_4bb<void*>(r, 0x10) != (void*)ped)
                return false;
        }
    }
    player = (char*)FindPlayerPed(-1);
    if (ped == player && *(unsigned char*)(0x00c1021e + (unsigned)*(unsigned char*)0x00c100bc * 400) != 0) {
        int t = At_4bb<int>(ev, 0x1c);
        if (t == 0x12 || t == 0x25)
            return false;
    }
    if (At_4bb<unsigned>(ped, 0x40) & 0x400000) {
        if ((char*)GetSourceEntity() != (char*)FindPlayerPed(-1) && At_4bb<int>(ev, 0x1c) != 0x35 &&
            At_4bb<int>(ev, 0x1c) != 0x33 && 0.0f < At_4bb<float>(ped, 0x540))
            return false;
    }
    if (At_4bb<unsigned char>(ped, 0x478) & 1) {
        unsigned int* rowp = Func_7771e0_4bb(At_4bb<int>(ev, 0x1c), 1);
        if (*rowp == 1) {
            int s = At_4bb<int>(ev, 0x20);
            if (s == 3 || s == 4)
                return false;
        }
    }
    cl = At_4bb<unsigned char>(ev, 0xc);
    if (cl != 0)
        goto L_3d8;
    if (At_4bb<int>(ev, 0x1c) == 0x17) {
        by = At_4bb<char*>(ev, 0x14);
        if (!by || (by[0x36] & 7) != 3)
            return false;
        if ((At_4bb<unsigned char>(ev, 0x25) & 8) == 0)
            return false;
        if ((At_4bb<unsigned>(ped, 0x46c) & 0x100) == 0)
            return false;
    }
    by = At_4bb<char*>(ev, 0x14);
    if (!by || (by[0x36] & 7) != 3)
        goto L_3d8;
    if (!Func_6ad8d0_4bb(TaskMgrOf_4bb(by)))
        goto L_3d8;
    {
        CVirt_4bb* t2 = (CVirt_4bb*)Func_6ad8d0_4bb(TaskMgrOf_4bb(by));
        if (t2->s4() == 0x403) {
            float* pf6 = At_4bb<char*>(ped, 0x14) ? (float*)(At_4bb<char*>(ped, 0x14) + 0x30) : (float*)(ped + 4);
            float* pf5 = At_4bb<char*>(by, 0x14) ? (float*)(At_4bb<char*>(by, 0x14) + 0x30) : (float*)(by + 4);
            d[0] = pf5[0] - pf6[0];
            d[1] = pf5[1] - pf6[1];
            d[2] = pf5[2] - pf6[2];
            Func_5b3380_4bb(d);
            float f = Func_621a80_4bb(At_4bb<void*>(ped, 0x47c), by, 0);
            if (f <= *(float*)0x008a1d68)
                return false;
            dot = DotProduct_4b3((CVector*)(At_4bb<char*>(ped, 0x14) + 0x10), (CVector*)d);
            if (dot < *(float*)0x00c97e7c)
                return false;
        }
    }
    // fall through to the common tail
L_3d8:
    by = At_4bb<char*>(ev, 0x14);
    if (!by || (by[0x36] & 7) != 3 || Func_5fb9a0_4bb(by)) {
        // L_415 is reached on any of the above
    } else if (PedsInSameGroup(ped, by) && At_4bb<int>(ev, 0x1c) != 0x33) {
        return false;
    }
    {
        int t = At_4bb<int>(ev, 0x1c);
        bool bl = Func_5557b0_4bb(ped, t, nullptr);
        if (t == 0x36) {
            if ((At_4bb<unsigned>(ped, 0x40) & 0x100000) || At_4bb<int>(ped, 0xfc) != 0) {
                bl = false;
            } else if (0.0f < At_4bb<float>(ped, 0x540) && Func_61d4b0_4bb(At_4bb<void*>(ped, 0x47c))) {
                bl = false;
            }
        }
        return bl;
    }
}

// 0x4bb600
void CEventDamage::Func_4bb600(CPed* ped, int a) {
    char* ev = (char*)this;
    char* p = (char*)ped;
    char flag = (char)a;
    float vec[3] = {0.0f, 0.0f, 0.0f};
    float local_8 = 0.0f;
    char* iv7 = 0;
    unsigned char cc;
    int t;
    CVirt_4bb* vt;
    At_4bb<unsigned>(ev, 0x30) = *(unsigned*)0x008a24b8;
    At_4bb<unsigned>(ev, 0x34) = 0x3f800000u;
    At_4bb<int>(ev, 0x28) = 0;
    At_4bb<int>(ev, 0x2c) = 0xf;
    if (At_4bb<unsigned>(p, 0x46c) & 0x100)
        goto set_bf;
    if (flag && Func_6ad8d0_4bb(TaskMgrOf_4bb(p))) {
        vt = (CVirt_4bb*)Func_6ad8d0_4bb(TaskMgrOf_4bb(p));
        if (!vt->s6(p, 1, ev))
            goto set_bf;
    }
    t = At_4bb<int>(ev, 0x1c);
    if (t == 0x35 || ((At_4bb<unsigned>(p, 0x40) & 0x100) && (At_4bb<unsigned char>(p, 0x46c) & 1) == 0)) {
        At_4bb<int>(ev, 0x2c) = 0x8c;
        return;
    }
    if (At_4bb<char*>(ev, 0x14) && (At_4bb<char*>(ev, 0x14)[0x36] & 7) == 3)
        iv7 = (char*)Func_61d2d0_4bb(At_4bb<void*>(ev, 0x14));
    Func_600510_4bb(p, vec, 5, 0);
    {
        float* pp = At_4bb<char*>(p, 0x14) ? (float*)(At_4bb<char*>(p, 0x14) + 0x30) : (float*)(p + 4);
        if (vec[2] < pp[2] - *(double*)0x008a1fc0 && Func_6adb90_4bb(TaskMgrOf_4bb(p))) {
            CVirt_4bb* tk = (CVirt_4bb*)Func_6adb90_4bb(TaskMgrOf_4bb(p));
            if (tk->s4() == 0xcf || tk->s4() == 0xcd) {
                At_4bb<unsigned char>(ev, 0x25) |= 2;
                At_4bb<int>(ev, 0x2c) = (FirstAssocWithFlag(At_4bb<void*>(p, 0x18), 0x800) ? 3 : 0) + 0x24;
                return;
            }
        }
    }
    cc = At_4bb<unsigned char>(ev, 0x24);
    if (cc == 0 && iv7 && Func_4b3510_4bb(iv7) && At_4bb<signed char>(iv7, 0x24) > 3 &&
        At_4bb<signed char>(iv7, 0x25) < 3) {
        At_4bb<int>(ev, 0x28) = Func_4b34f0_4bb(iv7);
        At_4bb<unsigned>(ev, 0x30) = *(unsigned*)0x008a1f5c;
        local_8 = 1.0f;
        At_4bb<int>(ev, 0x2c) = (int)At_4bb<signed char>(iv7, 0x25) + 0xdb;
        goto switch_13;
    }
    switch (At_4bb<int>(ev, 0x1c)) {
        case 0:
        case 1:
        case 3:
        case 9:
        case 0x2e:
            local_8 = *(float*)0x008a1e20;
            /* fall through */
        case 4:
        case 0xb:
        case 0xc:
        case 0xd:
        case 0xe:
        case 0xf:
        case_4:
            if (At_4bb<char>(ev, 0x41) == 0) {
                switch (cc) {
                    case 0: At_4bb<int>(ev, 0x2c) = 0x18; break;
                    case 1: At_4bb<int>(ev, 0x2c) = 0x19; break;
                    case 2: At_4bb<int>(ev, 0x2c) = 0x1a; break;
                    case 3: At_4bb<int>(ev, 0x2c) = 0x1b; break;
                    default: break;
                }
            } else {
                At_4bb<int>(ev, 0x2c) = 0x13;
                local_8 = 0.0f;
            }
            {
                char* in = At_4bb<char*>(ev, 0x14);
                if (in && (in[0x36] & 7) == 3 && At_4bb<char*>(in, 0x480)) {
                    char* intel = At_4bb<char*>(in, 0x480);
                    if ((intel[0x34] & 2) == 0)
                        local_8 = BranchBulkCall_570260(4) * local_8;
                    else
                        local_8 = (float)(local_8 * *(double*)0x008a1f28);
                }
            }
            break;
        case 2:
        case 5:
        case 6:
        case 7:
        case 8:
        case 10:
            local_8 = *(float*)0x008a2000;
            goto case_4;
        case 0x10:
        case 0x23:
        case 0x24:
        case 0x27:
        case 0x33:
            if (cc <= 3)
                At_4bb<int>(ev, 0x2c) = 0x18 + cc;
            else
                At_4bb<int>(ev, 0x2c) = 0xf;
            break;
        case 0x11:
        case 0x12:
        case 0x25:
        case 0x29:
        case 0x2a:
            At_4bb<int>(ev, 0x2c) = 0xf;
            break;
        case 0x16:
        case 0x17:
        case 0x1c:
        case 0x1d:
        case 0x20:
        case 0x21:
        case 0x22:
        case 0x34:
            goto case_16;
        case 0x18:
            local_8 = 1.0f;
            goto case_16;
        case 0x19:
        case 0x1a:
        case 0x1b:
        case 0x26:
            local_8 = *(float*)0x008a1f38;
            goto case_16;
        case 0x1e:
        case 0x1f:
            local_8 = *(float*)0x008a1e20;
        case_16:
            if (At_4bb<char>(ev, 0x41) == 0) {
                if (local_8 <= 0.0f)
                    At_4bb<int>(ev, 0x2c) = 0xf;
                else if (cc <= 3)
                    At_4bb<int>(ev, 0x2c) = 0x18 + cc;
                else
                    At_4bb<int>(ev, 0x2c) = 0xf;
            } else {
                local_8 = 0.0f;
                At_4bb<int>(ev, 0x2c) = 0xf;
            }
            break;
        case 0x31:
        case 0x32:
            if (cc == 0)
                At_4bb<int>(ev, 0x2c) = At_4bb<int>(ev, 0x20) == 5 ? 0x16 : (At_4bb<int>(ev, 0x20) != 6 ? 0x1a : 0x17);
            else if (cc == 1)
                At_4bb<int>(ev, 0x2c) = 0x19;
            else if (cc == 2)
                At_4bb<int>(ev, 0x2c) = At_4bb<int>(ev, 0x20) == 5 ? 0x16 : (At_4bb<int>(ev, 0x20) != 6) + 0x17;
            else if (cc == 3)
                At_4bb<int>(ev, 0x2c) = 0x1b;
            break;
        case 0x35:
            At_4bb<int>(ev, 0x2c) = 0x8c;
            break;
        case 0x36:
            At_4bb<int>(ev, 0x2c) = 0x11;
            break;
        default:
            break;
    }
switch_13:
    if (*(unsigned char*)0x009e0c9b != 0) {
        t = At_4bb<int>(ev, 0x1c);
        if (t == 0 || t == 1 || t == 0x2e)
            local_8 = (float)(local_8 * *(double*)0x008a1d50);
    }
    if (0.0f < local_8 && At_4bb<char*>(ev, 0x14)) {
        PushAway_4bb(p, At_4bb<char*>(ev, 0x14), (float)(local_8 * *(double*)0x008a53b8));
    }
    return;
set_bf:
    At_4bb<int>(ev, 0x2c) = 0xbf;
}

// 0x4bbb40
void CEventDamage::Func_4bbb40(CPed* ped, int a) {
    char* ev = (char*)this;
    char* p = (char*)ped;
    char flag = (char)a;
    float fVal = 0.0f;
    float strength = 0.0f;
    float mult = 1.0f;
    float dx = 0.0f, dy = 0.0f;
    char* c = 0;
    char* tk18 = 0;
    char* intel = 0;
    char* piVar5 = 0;
    bool local7 = false;
    bool hi6;
    bool bVar14 = false;
    bool X;
    int t = At_4bb<int>(ev, 0x1c);
    int hi534 = At_4bb<int>(p, 0x534);
    int iVar6 = 0;
    int iVar9 = 0;
    unsigned char bVar13;
    unsigned char cc;
    float vec[3] = {0.0f, 0.0f, 0.0f};
    (void)flag;

    if ((At_4bb<unsigned>(p, 0x46c) & 0x100) && At_4bb<int>(p, 0x58c) != 0) {
        unsigned* row = Func_7771e0_4bb(t, 1);
        if ((*row == 0 && t != 0 && t != 1 && t != 0x2e) || *(short*)((char*)row + 0x22) > 0x32)
            At_4bb<unsigned char>(ev, 0x25) |= 2;
        At_4bb<int>(ev, 0x2c) = 0xbf;
        return;
    }
    hi6 = (t == 0x18 || t == 0x19 || t == 0x1a || t == 0x1b || t == 0x21);
    if (At_4bb<unsigned char>(p, 0x478) & 4)
        hi6 = false;
    if (At_4bb<char*>(ev, 0x14) && (At_4bb<char*>(ev, 0x14)[0x36] & 7) == 3) {
        c = (char*)Func_61d2d0_4bb(At_4bb<void*>(ev, 0x14));
        if (!c)
            tk18 = (char*)Func_61d310_4bb(At_4bb<void*>(ev, 0x14));
        intel = At_4bb<char*>(At_4bb<char*>(ev, 0x14), 0x480);
        if (intel) {
            if ((intel[0x34] & 2) == 0)
                mult = (float)(BranchBulkCall_570260(4) * *(double*)0x008a1dd0 + *(double*)0x008a1dd0);
            else
                mult = *(float*)0x008a1f38;
        }
    }
    cc = At_4bb<unsigned char>(ev, 0x24);
    Func_600510_4bb(p, vec, 5, 0);
    char* piv = (char*)Func_6adb90_4bb(TaskMgrOf_4bb(p));
    {
        float* pp = At_4bb<char*>(p, 0x14) ? (float*)(At_4bb<char*>(p, 0x14) + 0x30) : (float*)(p + 4);
        bool cond = pp[2] <= vec[2] || Func_5fb9a0_4bb(p) || piv == 0 ||
                    (((CVirt_4bb*)piv)->s4() != 0xcf && ((CVirt_4bb*)piv)->s4() != 0xcd);
        if (cond) {
            if (At_4bb<int>(ev, 0x20) == 3) {
                bVar14 = false;
                if (tk18 == 0 || tk18[0x10] != 5) {
                    if (hi6 && !Func_5fb9a0_4bb(p))
                        bVar14 = true;
                } else {
                    bVar14 = cc != 0;
                    if (Func_5fb9a0_4bb(p))
                        bVar14 = false;
                }
                if ((At_4bb<unsigned char>(p, 0x478) & 4) == 0 && (At_4bb<unsigned>(p, 0x46c) & 0x4000000) == 0 &&
                    At_4bb<int>(p, 0xfc) == 0 && bVar14 && At_4bb<char*>(ev, 0x14) != 0) {
                    strength = *(float*)0x008a4560;
                } else if (t > 8 || *(double*)0x008a1d60 <= At_4bb<float>(p, 0x540)) {
                    if ((t != 0x36 || At_4bb<char*>(ev, 0x14) == 0 || (At_4bb<char*>(ev, 0x14)[0x36] & 7) != 4) &&
                        ((c == 0 || c[0x25] != 4) || Func_5fb9a0_4bb(p) || hi534 < 5))
                        goto L_bdcd;
                } else {
                    strength = (float)(mult * *(double*)0x008a1f28);
                }
                At_4bb<unsigned char>(ev, 0x25) |= 2;
            }
        } else {
            At_4bb<unsigned char>(ev, 0x25) |= 2;
            At_4bb<int>(ev, 0x2c) = (FirstAssocWithFlag(At_4bb<void*>(p, 0x18), 0x800) ? 3 : 0) + 0x24;
        }
    }
L_bdcd:
    bVar13 = At_4bb<unsigned char>(ev, 0x25);
    local7 = false;
    {
        unsigned short tabv = 0;
        if (c) {
            int x = (int)At_4bb<signed char>(c, 0x24) - 4;
            int idx = x < 0 ? 0 : x;
            tabv = *(unsigned short*)(0x00ca498c + idx * 0x44);
        }
        if ((bVar13 & 2) && (cc != 0 || c == 0 ||
                             ((tabv & (0x10u << (c[0x25] & 0x1f))) == 0 && !Func_4b3540_4bb(c)))) {
            local7 = true;
            goto L_c28d;
        }
    }
    bVar13 &= 0xfd;
    At_4bb<unsigned char>(ev, 0x25) = bVar13;
    if (cc == 0) {
        if (c && At_4bb<signed char>(c, 0x24) > 3 && At_4bb<signed char>(c, 0x25) < 3) {
            At_4bb<int>(ev, 0x28) = Func_4b34f0_4bb(c);
            At_4bb<unsigned>(ev, 0x30) = *(unsigned*)0x008a1f5c;
            At_4bb<int>(ev, 0x2c) = (int)At_4bb<signed char>(c, 0x25) + 0xdb;
            if (Func_4b3510_4bb(c))
                At_4bb<unsigned char>(ev, 0x25) = bVar13 | 2;
            goto L_c28d;
        }
        if (tk18 && tk18[0x10] == 5) {
            At_4bb<unsigned>(ev, 0x30) = *(unsigned*)0x008a1f5c;
            At_4bb<unsigned>(ev, 0x28) = *(unsigned*)0x00ca4908;
            At_4bb<int>(ev, 0x2c) = 0xdc;
            goto L_c28d;
        }
    }
    X = t < 0x16 || t > 0x21 || (hi6 && !Func_5fb9a0_4bb(p)) ||
        ((!Func_5fb9a0_4bb(p) || hi6) && hi534 < 2 && (At_4bb<unsigned>(p, 0x46c) & 0x4000000) == 0 &&
         (At_4bb<unsigned char>(p, 0x478) & 4) == 0);
    cc = At_4bb<unsigned char>(ev, 0x24);
    if (X) {
        if (Func_5fb9a0_4bb(p) && t > 0x15) {
            intel = At_4bb<char*>(p, 0x480);
            if (*(unsigned*)0x00c0fd74 <= *(unsigned*)(intel + 0x28) || At_4bb<int>(p, 0x530) == 0x32)
                goto L_c087;
            *(unsigned*)(intel + 0x28) = (unsigned)(__int64)(*(unsigned*)0x00c0fd74 + *(double*)0x008a3050);
        }
        iVar6 = t;
        if (iVar6 < 0x16 || iVar6 > 0x2f) {
            At_4bb<int>(ev, 0x2c) = cc + 0x20;
            if (cc == 0) {
                fVal = At_4bb<float>(ev, 0x3c) + At_4bb<float>(ev, 0x38);
                if (*(float*)0x008a1f7c < fVal) {
                    At_4bb<int>(ev, 0x2c) = 0x25;
                    goto L_c28d;
                }
            }
            if (cc == 2 && iVar6 < 0x10)
                At_4bb<int>(ev, 0x2c) = 0x28;
        } else {
            iVar6 = -1;
            piVar5 = (char*)Func_4c1cf0_4bb(p);
            if (piVar5 && ((CVirt_4bb*)piVar5)->s1() == 9)
                iVar6 = At_4bb<int>(piVar5, 0x2c);
            iVar9 = At_4bb<int>(ev, 0x20);
            if (iVar9 == 5) {
                At_4bb<int>(ev, 0x2c) = cc == 2 ? 0xab : (cc == 1 ? 0xad : 0xac);
                while (At_4bb<int>(ev, 0x2c) == iVar6) {
                    float r = (float)((rand() & 0xffff) * *(double*)0x008a1cf8);
                    At_4bb<int>(ev, 0x2c) = 0xab - (int)(r * *(double*)0x008a53c0);
                }
            } else if (iVar9 == 6) {
                At_4bb<int>(ev, 0x2c) = cc == 2 ? 0xae : (cc == 3 ? 0xb0 : 0xaf);
                while (At_4bb<int>(ev, 0x2c) == iVar6)
                    At_4bb<int>(ev, 0x2c) = RandomRange(0, 3) + 0xae;
            } else if (iVar9 == 7) {
                At_4bb<int>(ev, 0x2c) = cc == 2 ? 0xb1 : (cc == 1 ? 0xb3 : 0xb2);
                while (At_4bb<int>(ev, 0x2c) == iVar6)
                    At_4bb<int>(ev, 0x2c) = RandomRange(0, 3) + 0xb1;
            } else if (iVar9 == 8) {
                At_4bb<int>(ev, 0x2c) = cc == 2 ? 0xb4 : (cc == 3 ? 0xb6 : 0xb5);
                while (At_4bb<int>(ev, 0x2c) == iVar6)
                    At_4bb<int>(ev, 0x2c) = RandomRange(0, 3) + 0xb4;
            } else if (iVar9 == 3 || iVar9 == 4) {
                if (cc == 0) At_4bb<int>(ev, 0x2c) = 0xb8;
                else if (cc == 1) At_4bb<int>(ev, 0x2c) = 0xb9;
                else if (cc == 2) At_4bb<int>(ev, 0x2c) = 0xb7;
                else if (cc == 3) At_4bb<int>(ev, 0x2c) = 0xba;
                while (At_4bb<int>(ev, 0x2c) == iVar6)
                    At_4bb<int>(ev, 0x2c) = RandomRange(0, 4) + 0xb7;
            } else {
                At_4bb<int>(ev, 0x2c) = cc + 0x20;
            }
        }
    } else {
        At_4bb<unsigned>(ev, 0x30) = *(unsigned*)0x008a251c;
        At_4bb<int>(ev, 0x28) = 0;
        At_4bb<int>(ev, 0x2c) = cc + 0x1c;
        if (!Func_5fb9a0_4bb(p))
            goto L_c28d;
        intel = At_4bb<char*>(p, 0x480);
        if (*(unsigned*)0x00c0fd74 > *(unsigned*)(intel + 0x28) && At_4bb<int>(p, 0x530) != 0x32) {
            double k = (t == 0x1f) ? *(double*)0x008a3050 : *(double*)0x008a53c8;
            *(unsigned*)(intel + 0x28) = (unsigned)(__int64)(*(unsigned*)0x00c0fd74 + k);
            goto L_c28d;
        }
    L_c087:
        At_4bb<int>(ev, 0x2c) = 0xbf;
    }
L_c28d:
    if (flag && Func_6ad8d0_4bb(TaskMgrOf_4bb(p))) {
        CVirt_4bb* vt = (CVirt_4bb*)Func_6ad8d0_4bb(TaskMgrOf_4bb(p));
        if (!vt->s6(p, 1, ev)) {
            At_4bb<unsigned char>(ev, 0x25) &= 0xfd;
            At_4bb<int>(ev, 0x28) = 0;
            At_4bb<int>(ev, 0x2c) = 0xc0;
        }
    }
    if ((At_4bb<unsigned char>(ev, 0x25) & 2) && local7) {
        At_4bb<int>(ev, 0x2c) = cc + 0x18;
        if (0.0f < strength) {
            PushAway_4bb(p, At_4bb<char*>(ev, 0x14), -strength);
        }
    }
}

// Helpers for the 0x4bc3b0 / 0x4bc750 / 0x4bce00 drafts. PosOf: an object's position is its
// entity's matrix at +0x30 when the object has an entity at +0x14, else the object itself at +4.
static float* PosOf_4bc(void* o) {
    void* e = At_4bb<void*>(o, 0x14);
    return e ? (float*)((char*)e + 0x30) : (float*)((char*)o + 4);
}
static char CallVt34_4bc(void* obj) { // (*(code**)(*obj + 0x34))(0)
    typedef char(__thiscall * F)(void*, int);
    return ((F)((void**)*(void**)obj)[13])(obj, 0);
}
float Func_54ca40_4bc(float x);                                                                       // 0x54ca40
bool Func_583820_4bc(CVector* a, CVector* b, bool c, bool d, bool e, bool f, bool g, bool h, bool i); // 0x583820 IsLineOfSightClear

// 0x4bc3b0
bool CEventDeadPed::AffectsPed(void* ped) {
    char* dead = (char*)field_14;
    if (!dead || dead == ped)
        return false;
    if (!Func_5fbea0_4bb(ped))
        return false;
    if (gObj_ca21e0_4b3.Func_635f30(ped) && gObj_ca21e0_4b3.Func_635f70(ped) == dead)
        return false;
    if (At_4bb<unsigned>(dead, 0x40) & 0x100)
        return false;
    float* pp = PosOf_4bc(ped);
    float* dp = PosOf_4bc(dead);
    float d[3] = {dp[0] - pp[0], dp[1] - pp[1], dp[2] - pp[2]};
    float dist2 = d[2] * d[2] + d[1] * d[1] + d[0] * d[0];
    if (!(At_4bb<unsigned>(dead, 0x474) & 0x100))
        return dist2 < (float)*(double*)0x008a4060;
    // dead's flagged case: the ped's entity must face the dead one, then the distance band
    float dot = DotProduct_4b3((CVector*)(At_4bb<char*>(ped, 0x14) + 0x10), (CVector*)d);
    if (dot >= *(float*)0x008a1d68 && (float)*(double*)0x008a3258 >= dist2)
        return dist2 < (float)*(double*)0x008a4060;
    return false;
}

// 0x4bc4e0
bool CEventPotentialWalkIntoObject::AffectsPed(void* ped) {
    CReferenced* object = (CReferenced*)((char*)field_14);
    if (((CPed*)ped)->IsPlayer() || !((CPed*)ped)->IsAlive() || !((char*)object) ||
        moveState == 1 || *(void**)((char*)ped + 0xfc) || (*(void**)&object->pad_11[235]) == ped ||
        (((char*)object)[0x40] & 0x20))
        return false;
    float* bounds = gModelInfos_4b3[(*(short*)&object->pad_11[17])]->field_14;
    if (!(0.01 <= bounds[3] - bounds[0] && 0.01 <= bounds[4] - bounds[1] &&
          0.01 <= bounds[5] - bounds[2]))
        return false;
    CTask* task = INTEL(ped)->taskMgr.GetActiveTask();
    if (!task)
        return true;
    char* taskData = (char*)task;
    if (task->GetTaskType() == 0x3ab && (CReferenced*)((CTaskComplexAvoidEntity*)task)->field_c == field_14)
        return false;
    return task->GetTaskType() != 0x1fe || (CReferenced*)((CTaskComplexWalkRoundObject*)task)->field_1c != field_14;
}

// 0x4bc5e0 target: ??0CEventKnockOffBike@@QAE@ABV0@@Z
CEventKnockOffBike::CEventKnockOffBike(const CEventKnockOffBike& e) {
    field_38 = e.field_38;
    field_c = e.field_c;
    field_18 = e.field_18;
    field_24 = e.field_24;
    field_28 = e.field_28;
    field_36 = e.field_36;
    field_34 = e.field_34;
    field_2c = e.field_2c;
    field_30 = e.field_30;
    field_35_b0 = e.field_35_b0;
    field_37 = e.field_37;
    if (field_38)
        field_38->AddReference(&field_38);
    if (field_30)
        field_30->AddReference(&field_30);
}

// 0x4bc750
bool CEventKnockOffBike::Func_4bc750(CPed* ped) {
    char* p = (char*)ped;
    char* bike = (char*)field_38;
    if (At_4bb<int>(bike, 0x590) == 9) {
        At_4bb<float>(bike, 0x648) = 0.0f;
        At_4bb<char>(bike, 0x5c8) = 0;
        ped->SetPositionInVehicle();
    }
    // the bike's heading (atan2(-forward.x, forward.y), else the placement's), turned round when upside down
    float h;
    float* bm = At_4bb<float*>(bike, 0x14);
    float bh = bm ? (float)atan2(-bm[4], bm[5]) : At_4bb<float>(bike, 0x10);
    if (0.0f <= bm[10])
        h = bh;
    else
        h = Func_54ca40_4bc((float)(bh + *(double*)0x008a1fa8));
    At_4bb<float>(p, 0x55c) = h;
    At_4bb<float>(p, 0x558) = At_4bb<float>(p, 0x55c);
    if (At_4bb<void*>(p, 0x14))
        At_4bb<CMatrix*>(p, 0x14)->SetRotateZOnly(At_4bb<float>(p, 0x558));
    else
        At_4bb<float>(p, 0x10) = At_4bb<float>(p, 0x558);

    if (At_4bb<int>(bike, 0x590) == 9 && !field_35_b0) {
        float* pm = At_4bb<float*>(p, 0x14);
        float* bm2 = At_4bb<float*>(bike, 0x14);
        float k = (float)((1.0f - fabsf(bm2[5] * pm[5] + bm2[4] * pm[4] + bm2[6] * pm[6])) * *(double*)0x008a1f60);
        CVector off;
        off.x = pm[4] * k;
        off.y = pm[5] * k;
        off.z = k * pm[6];
        float* pos = PosOf_4bc(p);
        CVector s;
        s.x = pos[0] - off.x;
        s.y = pos[1] - off.y;
        s.z = pos[2] - off.z;
        ped->SetPosnV(&s);
    }
    bool result = true;
    bool b = !(0.0f < At_4bb<float>(p, 0x540) && field_30 == 0);
    *(void**)0x00c100b0 = bike; // the bike while this runs
    At_4bb<void*>(p, 0x128) = bike;
    float* pedPos = PosOf_4bc(p);
    CVector cur;
    cur.x = pedPos[0];
    cur.y = pedPos[1];
    cur.z = pedPos[2];

    if (!CallVt34_4bc(p) &&
        Func_583820_4bc((CVector*)PosOf_4bc(bike), (CVector*)PosOf_4bc(p), true, false, false, true, false, false, false)) {
        if (field_36 == '1') {
            At_4bb<float*>(p, 0x14)[14] = (float)(At_4bb<float*>(p, 0x14)[14] + *(double*)0x008a1dd0);
            if (CallVt34_4bc(p) ||
                !Func_583820_4bc((CVector*)PosOf_4bc(bike), (CVector*)PosOf_4bc(p), true, false, false, true, false, false, false))
                ped->SetPosnV(&cur);
        }
        goto done;
    }
    At_4bb<float*>(p, 0x14)[14] = (float)(At_4bb<float*>(p, 0x14)[14] + *(double*)0x008a23c8);
    if (CallVt34_4bc(p) ||
        !Func_583820_4bc((CVector*)PosOf_4bc(bike), (CVector*)PosOf_4bc(p), true, false, false, true, false, false, false)) {
        float* pm = At_4bb<float*>(p, 0x14);
        if (pm) {
            pm[12] = cur.x;
            pm[13] = cur.y;
            pm[14] = cur.z;
        } else {
            At_4bb<float>(p, 4) = cur.x;
            At_4bb<float>(p, 8) = cur.y;
            At_4bb<float>(p, 0xc) = cur.z;
        }
        At_4bb<float*>(p, 0x14)[14] = (float)(At_4bb<float*>(p, 0x14)[14] - *(double*)0x008a23c8);
        if (CallVt34_4bc(p) ||
            !Func_583820_4bc((CVector*)PosOf_4bc(bike), (CVector*)PosOf_4bc(p), true, false, false, true, false, false, false)) {
            result = ped->PlaceClearOfVehicle((int)(signed char)field_37, (CVehicle*)bike, b);
            if (!result) {
                *(void**)0x00c100b0 = nullptr;
                return false;
            }
        }
    }
    At_4bb<void*>(p, 0x128) = bike;
done:
    At_4bb<unsigned>(p, 0x470) |= 0x80000000u;
    if (At_4bb<void*>(p, 0x568)) {
        At_4bb<CEntity*>(p, 0x568)->CleanUpOldReference(&At_4bb<void*>(p, 0x568));
        At_4bb<void*>(p, 0x568) = nullptr;
    }
    At_4bb<unsigned>(p, 0x46c) &= 0xfffffffcu;
    *(void**)0x00c100b0 = nullptr;
    return result;
}

// 0x4bce00
// Free __fastcall (ecx = self, edx unused): CEventGunShotWhizzedBy's Vfunc5 is not declared in
// EventClasses.h yet.
bool __fastcall Func_4bce00(void* self, int /*edx*/, void* ped) {
    if (Func_5fb9a0_4bb(ped) || !Func_5fbea0_4bb(ped))
        return false;
    float fx = At_4bb<float>(self, 0x24) - At_4bb<float>(self, 0x18);
    float fy = At_4bb<float>(self, 0x28) - At_4bb<float>(self, 0x1c);
    float fz1 = At_4bb<float>(self, 0x2c);
    float fz2 = At_4bb<float>(self, 0x20);
    Func_5b3380_4bb((float*)self); // receiver is ecx at the call site: not modelled here
    float* pp = PosOf_4bc(ped);
    float dot = fy * (pp[1] - At_4bb<float>(self, 0x1c)) +
                fx * (pp[0] - At_4bb<float>(self, 0x18)) +
                (fz1 - fz2) * (pp[2] - At_4bb<float>(self, 0x20));
    if (!(dot > 0.0f))
        return false;
    float sx = pp[0] - (At_4bb<float>(self, 0x18) + dot * fx);
    float sy = pp[1] - (At_4bb<float>(self, 0x1c) + fy * dot);
    double r = *(double*)0x009158ac;
    return !(r * r <= (double)(sx * sx + sy * sy + 0.0f));
}

// 0x4bcf60
bool CEventSoundQuiet::AffectsPed(void* ped) {
    if (((CPed*)ped)->IsPlayer() || !ALIVE(ped) || !GetSourceEntity())
        return false;
    CMatrix* m = *(CMatrix**)((char*)ped + 0x14);
    float level = Func_4ba280(0, m ? &m->pos : (CVector*)((char*)ped + 4));
    if (level < 30.0)
        return false;
    CEventSoundQuiet* cur = (CEventSoundQuiet*)((CEventHandler*)((char*)INTEL(ped) + 0x38))->Func_4c1cf0();
    if (cur && cur->GetEventType() == 62 && cur->GetSourceEntity() == GetSourceEntity()) {
        CVector d = {field_20.x - cur->field_20.x, field_20.y - cur->field_20.y, field_20.z - cur->field_20.z};
        if (field_1c - cur->field_1c >= 2000 && !(d.MagnitudeSqr() <= 1.0f))
            return true;
        m = *(CMatrix**)((char*)ped + 0x14);
        double l = level;
        if (l - cur->Func_4ba280(0, m ? &m->pos : (CVector*)((char*)ped + 4)) < 3.0)
            return false;
    }
    return true;
}

// 0x4bd340 target: ?New@?$ObjectPool@UCEventPoolSlot@@@@QAEPAUCEventPoolSlot@@XZ
// 0x4bd3a0 target: ?Delete@?$ObjectPool@UCEventPoolSlot@@@@QAEXPAUCEventPoolSlot@@@Z

// 0x4bf690
CEvent* CEventGunShot::CloneEditable() { return new CEventGunShot(field_14, field_18, field_24, field_30); }

// 0x4bf9a0
CEvent* CEventDeath::Clone() { return new CEventDeath(field_c, field_10); }

// 0x4bf9e0
// sic: the original copies field_18 as a raw byte into the bool parameter (no normalising to 0/1)
CEvent* CEventDeadPed::CloneEditable() { return new CEventDeadPed(field_14, *(bool*)&field_18, field_1c); }

// 0x4c08a0
CEvent* CEventPotentialWalkIntoFire::CloneEditable() { return new CEventPotentialWalkIntoFire(field_14, field_20, field_28); }

// 0x4c0820
CEvent* CEventCarUpsideDown::Clone() { return new CEventCarUpsideDown(field_c); }

// 0x4c08d0
CEvent* CEventFireNearby::CloneEditable() { return new CEventFireNearby(field_14); }

// 0x4c0790
CEvent* CEventGotKnockedOverByCar::CloneEditable() { return new CEventGotKnockedOverByCar(field_14); }

// 0x4c0920
CEvent* CEventGunShotWhizzedBy::CloneEditable() { return new CEventGunShotWhizzedBy(field_14, field_18, field_24, field_30); }

// 0x4c0a00
CEvent* CEventSeenPanickedPed::CloneEditable() { return new CEventSeenPanickedPed(field_14); }

// 0x4bd3d0
void* EventNew(int /*size*/) { return g_c018c4->Func_4bd340(); } // event operator new (pool)

// event operator delete (the slot back to the pool), out of line
// 0x4bd3e0
void Func_4bd3e0(void* p) { g_eventPool->Delete((CEventPoolSlot*)p); }

// 0x4bd420 target: ??_GCEventEditableResponse@@UAEPAXI@Z

CDecisionMakers* GetDecisionMakers();  // 0x46d320 (creates the 0xf1c0-byte object at 0xc97e78 on first use)
int Func_4c0da0(CEvent* e, void* ped); // 0x4c0da0
#define IN_VEHICLE(p) ((*(unsigned*)((char*)(p) + 0x46c) >> 8) & 1)
// 0x4bd470
void CEventEditableResponse::Func_4bd470(void* ped, int a) {
    if (field_e != 200)
        return;
    int type = GetEventType();
    int rel = Func_4c0da0(this, ped);
    bool inVehicle = IN_VEHICLE(ped);
    GetDecisionMakers()->Func_6233e0(ped, type, rel, inVehicle, 0x6a4, 0x4b0, 0x12c, -1, a, &field_e, &field_10);
}

// 0x4bd550
bool CEventEditableResponse::Func_4bd550(void* ped, int b) {
    int type = GetEventType();
    int rel = Func_4c0da0(this, ped);
    bool inVehicle = IN_VEHICLE(ped);
    short r1, r2;
    GetDecisionMakers()->Func_6233e0(ped, type, rel, inVehicle, -1, -1, -1, b, 0, &r1, &r2);
    return b == r1;
}

// 0x4bd620
void CEventEditableResponse::Func_4bd620(void* group) {
    if (field_e != 200)
        return;
    int type = GetEventType();
    CMembership_4b3* m = (CMembership_4b3*)((char*)group + 8);
    void* p = m->Func_6120b0();
    if (p && ((CPed*)p)->IsPlayer())
        p = 0;
    for (int i = 0; !p && i < 7; i++)
        p = m->GetMember(i);
    if (p) {
        int rel = Func_4c0da0(this, p);
        field_e = GetDecisionMakers()->Func_6234f0(group, type, rel, IN_VEHICLE(p), 0x4b0, 0x6a4, 0x12c, -1);
    } else
        field_e = 200;
    if (field_e == 200 && m->Func_6120b0() && ((CPed*)m->Func_6120b0())->IsPlayer()) {
        p = m->Func_6120b0();
        int rel = Func_4c0da0(this, p);
        field_e = GetDecisionMakers()->Func_6234f0(group, type, rel, IN_VEHICLE(p), 0x4b0, 0x6a4, 0x12c, -1);
    }
}

// 0x4bd760 target: ??_GCEventGunShot@@UAEPAXI@Z

// 0x4bd800 target: ??_GCEventVehicleCollision@@UAEPAXI@Z

// 0x4bd8a0 target: ??_GCEventPedCollisionWithPed@@UAEPAXI@Z

// 0x4bd940 target: ??_GCEventObjectCollision@@UAEPAXI@Z

// 0x4bd9e0 target: ??_GCEventBuildingCollision@@UAEPAXI@Z

// 0x4bda80 target: ??_GCEventDraggedOutCar@@UAEPAXI@Z

// 0x4bdd70 target: ??_GCEventDamage@@UAEPAXI@Z

// 0x4bdeb0 target: ??_GCEventDeath@@UAEPAXI@Z

// 0x4bdf00 target: ??_GCEventDeadPed@@UAEPAXI@Z

// 0x4bdfa0 target: ??_GCEventGroupEvent@@UAEPAXI@Z

// 0x4be050 target: ??_GCEventPotentialGetRunOver@@UAEPAXI@Z

// 0x4be0f0 target: ??_GCEventPotentialWalkIntoVehicle@@UAEPAXI@Z

// 0x4be190 target: ??_GCEventPotentialWalkIntoObject@@UAEPAXI@Z

// 0x4be230 target: ??_GCEventPotentialWalkIntoPed@@UAEPAXI@Z

// 0x4be2d0 target: ??_GCEventVehicleHitAndRun@@UAEPAXI@Z

// 0x4be380 target: ??_GCEventPedEnteredMyVehicle@@UAEPAXI@Z

// 0x4be430 target: ??_GCEventRevived@@UAEPAXI@Z

// 0x4be480 target: ??_GCEventChatPartner@@UAEPAXI@Z

// 0x4be520 target: ??_GCEventSexyPed@@UAEPAXI@Z

// 0x4be5c0 target: ??_GCEventSexyVehicle@@UAEPAXI@Z

// 0x4be660 target: ??_GCEventPedToChase@@UAEPAXI@Z

// 0x4be700 target: ??_GCEventPedToFlee@@UAEPAXI@Z

// 0x4be7a0 target: ??_GCEventAttractor@@UAEPAXI@Z

// 0x4be840 target: ??_GCEventVehicleToSteal@@UAEPAXI@Z

// 0x4be8e0 target: ??_GCEventAcquaintancePed@@UAEPAXI@Z

// 0x4be980 target: ??_GCEventVehicleThreat@@UAEPAXI@Z

// 0x4bea20 target: ??_GCEventKnockOffBike@@UAEPAXI@Z

// 0x4bead0 target: ??_GCEventGunAimedAt@@UAEPAXI@Z

// 0x4beb70 target: ??_GCEventScriptCommand@@UAEPAXI@Z

// 0x4bec10
CEvent* CEventScriptCommand::Clone() { return new CEventScriptCommand(field_c, CloneScriptTask(), field_14); }

// 0x4bec60 target: ??_GCEventInAir@@UAEPAXI@Z

// 0x4becb0 target: ??_GCEventVehicleDied@@UAEPAXI@Z

// 0x4bed50 target: ??_GCEventVehicleOnFire@@UAEPAXI@Z

// 0x4bedf0 target: ??_GCEventHitByWaterCannon@@UAEPAXI@Z

// 0x4bee40 target: ??_GCEventInWater@@UAEPAXI@Z

// 0x4bee90 target: ??_GCEventStuckInAir@@UAEPAXI@Z

// 0x4bef30 target: ??_GCEventCopCarBeingStolen@@UAEPAXI@Z

// 0x4befe0 target: ??_GCEventVehicleDamage@@UAEPAXI@Z

// 0x4bf090 target: ??_GCEventSpecial@@UAEPAXI@Z

// 0x4bf0e0 target: ??_GCEventGotKnockedOverByCar@@UAEPAXI@Z

// 0x4bf180 target: ??_GCEventCarUpsideDown@@UAEPAXI@Z

// 0x4bf220 target: ??_GCEventPotentialWalkIntoFire@@UAEPAXI@Z

// Sphere as the original lays it out on the stack (0x14 bytes); Set and IntersectLine are its methods (units 0x41aa80, 0x41add0).
struct CSphere_4b3 {
    CVector c; // +0x0
    float r;   // +0xc
    char f10, f11, f12;
    void Set(float radius, const Vec3& center, unsigned char a, unsigned char b, unsigned char d); // 0x41aa80
    bool IntersectLine(const CVector* a, const CVector* b, CVector* in, CVector* out);             // 0x41add0
};

// 0x4bf270
bool CEventPotentialWalkIntoFire::AffectsPed(void* p) {
    if (!((CPed*)p)->IsAlive())
        return false;
    if (field_28 == 1)
        return false;
    CTask* t = TASKMGR((CPed*)p)->Func_6adb90();
    if (!t || !Func_6399d0(t))
        return false;
    CSphere_4b3 sphere;
    sphere.Set(field_24, field_14, 0, 0, 0xff);
    CVector* from = ((CPed*)p)->m_matrix ? &((CPed*)p)->m_matrix->pos : (CVector*)&((CPed*)p)->m_placement;
    CVector in, out;
    return sphere.IntersectLine(from, (CVector*)((char*)t + 0xc), &in, &out);
}

// 0x4bf320 target: ??_GCEventFireNearby@@UAEPAXI@Z

// 0x4bf7b0
CEvent* CEventPedCollisionWithPed::Clone() {
    return new CEventPedCollisionWithPed(field_c, field_10, field_14, &field_18, &field_24, field_30, field_32);
}

// 0x4bfa70
CEvent* CEventGroupEvent::Clone() {
    return new CEventGroupEvent(field_c, reinterpret_cast<COwned*>(reinterpret_cast<CEvent*>(field_10)->Clone()));
}

// 0x4bfb00
CEvent* CEventPotentialGetRunOver::CloneEditable() {
    return new CEventPotentialGetRunOver((CVehicle*)field_14);
}

// 0x4bfb90
CEvent* CEventPotentialWalkIntoVehicle::CloneEditable() { return new CEventPotentialWalkIntoVehicle(field_14, field_18); }

// 0x4bfc30
CEvent* CEventPotentialWalkIntoObject::CloneEditable() {
    return new CEventPotentialWalkIntoObject(field_14, moveState);
}

// 0x4bfcd0
CEvent* CEventPotentialWalkIntoPed::CloneEditable() { return new CEventPotentialWalkIntoPed(field_20, &field_14, field_24); }

// 0x4bfd70
CEvent* CEventVehicleHitAndRun::Clone() { return new CEventVehicleHitAndRun(field_c, field_10); }

// 0x4bfe00
CEvent* CEventPedEnteredMyVehicle::CloneEditable() { return new CEventPedEnteredMyVehicle(field_14, field_18, field_1c); }

// 0x4bfea0
CEvent* CEventRevived::Clone() { return new CEventRevived; }

// 0x4bfed0
CEvent* CEventChatPartner::Clone() { return new CEventChatPartner(pad_c[0], field_10); }

// 0x4c0510
CEvent* CEventVehicleOnFire::CloneEditable() {
    return new CEventVehicleOnFire((CVehicle*)field_14);
}

// 0x4c06b0
CEvent* CEventCopCarBeingStolen::Clone() {
    return new CEventCopCarBeingStolen(field_c, field_10);
}

// 0x4bff60
CEvent* CEventSexyPed::CloneEditable() { return new CEventSexyPed(field_14); }

// 0x4c0070
CEvent* CEventPedToChase::Clone() { return new CEventPedToChase(field_c); }

// 0x4c00f0
CEvent* CEventPedToFlee::Clone() { return new CEventPedToFlee(field_c); }

// 0x4c0170
CEvent* CEventAttractor::CloneEditable() { return new CEventAttractor(field_14, field_18, field_1c); }

// 0x4c0460
CEvent* CEventInAir::Clone() { return new CEventInAir; }

// 0x4c0630
CEvent* CEventStuckInAir::Clone() { return new CEventStuckInAir((CPed*)field_c); }

// 0x4c0bb0 target: ??_GCEvent@@UAEPAXI@Z

// queues the event (with the ped and its group) in the first free slot of 0xb12788 unless one for
// the ped already holds an event of its type; acquaintance events (types 36, 37) get the group's
// response first and, for a ped outside the player's group whose target is in a vehicle and that
// has a response, a delay of 5 s
// 0x4c0c00
bool Func_4c0c00(void* ped, void* group, CEventEditableResponse* ev) {
    int slot = -1;
    for (int i = 0; i < 8; i++) {
        char* e = gVehicleEvents_b12788[i];
        if (*(void**)e == ped) {
            if ((*(CEvent**)(e + 8))->GetEventType() == ev->GetEventType())
                return false;
        } else if (slot == -1 && !*(CEvent**)(e + 8))
            slot = i;
    }
    if (slot == -1)
        return false;
    int delay = 0;
    if (ev->GetEventType() == 36 || ev->GetEventType() == 37) {
        ev->Func_4bd620(group);
        int idx = *(int*)(*(char**)(FindPlayerPed(-1) + 0x480) + 0x38);
        if (!gPedGroups_4b3[idx].membership.IsMember(ped) && *((unsigned char*)ped + 0x484) != 2 && (((CPed*)((CEventAcquaintancePed*)ev)->field_14)->field_46c & 0x100)) {
            delay = 5000;
            if (ev->field_e == 200)
                delay = 0;
        } else
            delay = 0;
    }
    char* e = gVehicleEvents_b12788[slot];
    *(void**)e = ped;
    if (ped)
        ((CReferenced*)ped)->AddReference((CReferenced**)e);
    *(CEvent**)(e + 8) = ev;
    *(int*)(e + 0xc) = g_c0fd74 + delay;
    *(void**)(e + 4) = group;
    return true;
}

// 0x4c0d40
bool CEventEditableResponse::Func_4c0d40(void* ped) {
    void* g = FindPedGroupOf(ped);
    if (!g)
        return false;
    CEventEditableResponse* e = (CEventEditableResponse*)Clone();
    e->field_e = 200;
    e->field_c = false;
    if (!Func_4c0c00(ped, g, e))
        delete e;
    return true;
}

// how the ped relates to the event's source ped (entity type 3): 3 / 2 by the intelligence checks
// 0x61e020 / 0x61dfb0, 1 for the player, else 0
// 0x4c0da0
int Func_4c0da0(CEvent* e, void* ped) {
    char* src = (char*)e->GetSourceEntity();
    if (!src || (src[0x36] & 7) != 3)
        return 0;
    CIntel_4b3* intel = INTEL(ped);
    if (intel->Func_61e020(src))
        return 3;
    if (intel->Func_61dfb0(src))
        return 2;
    if (((CPed*)src)->IsPlayer())
        return 1;
    return 0;
}

// 0x4c0e60
void CUnk_4ba135::Func_4c0e60(int a0) { field_0 = a0; }

// 0x4c1060
void CUnk_4ba135::Func_4c1060(int a0, int a1, float a2, float a3) {
    field_30 = a2;
    field_28 = a0;
    field_34 = a3;
    field_2c = a1;
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_9158bc; // 0x9158bc
// 0x899a50 target: ??__Eg_b12720@@YAXXZ
float g_b12720 = g_9158bc * 10.0; // 0xb12720
extern float g_915f00;            // 0x915f00
// 0x899ad0 target: ??__Eg_b12808@@YAXXZ
float g_b12808 = g_915f00 * 10.0; // 0xb12808

#include "StaticObjects.h"
// 0x4b3850
CStatic_4b3850::CStatic_4b3850() {
    field_0 = 0;
    field_4 = 0;
    field_8 = -1;
}
// 0x899a70 target: ??__Eg_b12728@@YAXXZ
// 0x89d3b0 target: ??__Fg_b12728@@YAXXZ
CStatic_4b3850 g_b12728[8]; // 0xb12728
// 0x4b3b40
CStatic_4b3b40::CStatic_4b3b40() {
    field_0 = 0;
    field_8 = 0;
    field_c = -1;
}
// 0x899aa0 target: ??__Eg_b12788@@YAXXZ
// 0x89d3d0 target: ??__Fg_b12788@@YAXXZ
CStatic_4b3b40 g_b12788[8]; // 0xb12788

struct CStaticEntityRef_4ba {
    void Clear(void** ref);
}; // 0x568cf0
typedef void*(__thiscall* EventDeletingDestructor_4ba)(void*, unsigned);

// 0x4ba3f0
CStatic_4b3850::~CStatic_4b3850() {
    if (field_0) {
        ((CStaticEntityRef_4ba*)field_0)->Clear((void**)&field_0);
        field_0 = 0;
    }
    if (field_4) {
        EventDeletingDestructor_4ba destroy = (*(EventDeletingDestructor_4ba**)field_4)[0];
        destroy((void*)field_4, 1);
        field_4 = 0;
    }
    field_8 = -1;
}

// 0x4ba440
CStatic_4b3b40::~CStatic_4b3b40() {
    if (field_0) {
        ((CStaticEntityRef_4ba*)field_0)->Clear((void**)&field_0);
        field_0 = 0;
    }
    if (field_8) {
        EventDeletingDestructor_4ba destroy = (*(EventDeletingDestructor_4ba**)field_8)[0];
        destroy((void*)field_8, 1);
        field_8 = 0;
    }
    field_c = -1;
}

// ---- bulk pass 2 (functions in address order) ----
#include "PedIntelligence.h"
#include "MeleeCombo.h"
#include "tasks/TaskSimpleClasses.h"

// 0x4b34f0
int CTaskSimpleFight::GetComboAnimGroup() {
    int i = field_24 - 4;
    return gMeleeCombos[i < 0 ? 0 : i].animGroup;
}

// 0x4b3510
bool CTaskSimpleFight::Func_4b3510() {
    int i = field_24 - 4;
    return (gMeleeCombos[i < 0 ? 0 : i].flags & (0x10 << field_25)) != 0;
}

// 0x4b3540
int CTaskSimpleFight::Func_4b3540() {
    if (field_25 <= 2) {
        int i = field_24 - 4;
        if ((0x1000 << field_25) & gMeleeCombos[i < 0 ? 0 : i].flags)
            return 1;
    }
    return 0;
}

// 0x4b35f0
float CUnk_61bb76::Func_4b35f0() { return field_bc > field_c0 ? field_bc : field_c0; }

// the rise in dB when level b is added to level a (name from behaviour)
// 0x4b37b0
float Func_4b37b0(float a, float b) {
    if (b == 0.0f)
        return b;
    if (a == 0.0f)
        return b;
    a = (float)pow(10.0f, a * 0.1f);
    b = (float)pow(10.0f, b * 0.1f);
    b = (b + a) / a;
    b = (float)log10(b);
    return b * 10.0;
}

// 0x4b3870
void CStatic_4b3850::Flush() {
    if (field_0) {
        ((CEntity*)field_0)->CleanUpOldReference((void**)&field_0);
        field_0 = 0;
    }
    if (field_4) {
        delete (CEvent*)field_4;
        field_4 = 0;
    }
    field_8 = -1;
}

// 0x4b38b0
void CStatic_4b3850::Set(CPed* ped, CEvent* e, int delay) {
    field_0 = (intptr_t)ped;
    if (ped)
        ped->RegisterReference((void**)&field_0);
    field_4 = (intptr_t)e;
    field_8 = g_c0fd74 + delay;
}

// 0x4b38e0
void CStatic_4b3850::Process() {
    if (!field_0) {
        if (field_4) {
            delete (CEvent*)field_4;
            field_4 = 0;
        }
        field_8 = -1;
        return;
    }
    if ((unsigned)field_8 >= (unsigned)g_c0fd74)
        return;
    ((CPed*)field_0)->GetIntelligence()->GetEventGroup()->Add((CEvent*)field_4, false);
    Flush();
}

// 0x4b3b60
void CStatic_4b3b40::Flush() {
    if (field_0) {
        ((CEntity*)field_0)->CleanUpOldReference((void**)&field_0);
        field_0 = 0;
    }
    if (field_8) {
        delete (CEvent*)field_8;
        field_8 = 0;
    }
    field_c = -1;
}

// 0x4b3ba0
void CStatic_4b3b40::Set(CPed* ped, int a, CEvent* e, int delay) {
    field_0 = (intptr_t)ped;
    if (ped)
        ped->RegisterReference((void**)&field_0);
    field_4 = a;
    field_8 = (intptr_t)e;
    field_c = g_c0fd74 + delay;
}

// 0x4b3e20
CEventGunShot::CEventGunShot(CReferenced* e, CVector a, CVector b, bool c) {
    field_18 = a;
    field_24 = b;
    field_14 = e;
    field_30 = c;
    if (e)
        field_14->AddReference(&field_14);
}

// 0x4b3ef0
float CEventGunShot::GetLocalSoundLevel() {
    if (field_30)
        return 0.0f;
    return 160.0f;
}

// 0x4b3fa0
bool CEventGunShot::TakesPriorityOver(CEvent* other) {
    if (other->GetEventType() != GetEventType())
        return GetEventPriority() >= other->GetEventPriority();
    CEntity* mine = (CEntity*)field_14;
    bool mineIsPlayer = mine && mine->m_type == 3 ? ((CPed*)mine)->IsPlayer() : false;
    CEntity* theirs = (CEntity*)((CEventGunShot*)other)->field_14;
    bool theirsIsPlayer = theirs && theirs->m_type == 3 ? ((CPed*)theirs)->IsPlayer() : false;
    if (mineIsPlayer)
        return !theirsIsPlayer;
    return false;
}

// 0x4b4040
bool CEventGunShot::IsCriminalEvent() {
    CEntity* e = (CEntity*)field_14;
    if (e && e->m_type == 3 && ((CPed*)e)->IsPlayer())
        return true;
    return false;
}

// 0x4b4070
CEventVehicleCollision::CEventVehicleCollision(short piece, float impulse, CReferenced* e, const CVector& normal, const CVector& point, char a, short b) {
    field_10 = impulse;
    field_c = piece;
    field_e = b;
    field_14 = e;
    field_18 = normal;
    field_24 = point;
    field_30 = a;
    field_31 = 0;
    if (e)
        field_14->AddReference(&field_14);
}

#include "DamageCalc.h"
#include "PedGroup.h"
#include "PlayerInfo.h"
extern float g_9158a8;             // 0x9158a8
int Func_61e110(CPed* a, CPed* b); // 0x61e110 either respects / likes the other
bool Func_54d7e0();                // 0x54d7e0 (the flag at 0xbffed8)
extern char g_9e0c95;              // 0x9e0c95 (a cheat: the player takes no damage from most weapons)
extern char g_9e0c9b;              // 0x9e0c9b (a cheat: weapons 0, 1, 0x2e do the ped's whole health)

// 0x4b4c30
void CDamageCalc::Func_4b4c30(CPed* ped, CDamageResponse* resp) {
    bool unchanged = field_4 == g_9158a8;
    if (ped->IsPlayer())
        field_4 = field_4 * 0.33;
    else
        field_4 = *(float*)(ped->m_pedStats + 0x2c) * field_4;
    CEntity* src = field_0;
    if (src && src->m_type == 3 && ((CPed*)src)->IsPlayer()) {
        if (!PedsInSameGroup(ped, (CPed*)field_0))
            return;
        if (field_c == 0x33 || field_c == 0x25)
            return;
        if (unchanged)
            return;
    } else {
        if (ped && ped->IsPlayer()) {
            if (!field_0)
                return;
            if (field_0->m_type == 3 && Func_61e110(ped, (CPed*)field_0))
                goto scale;
        }
        if (!field_0)
            return;
        if (field_0->m_type != 3)
            return;
        if (ped->m_createdBy != 2)
            return;
        if (!PedsInSameGroup(ped, (CPed*)field_0))
            return;
        if (field_c == 0x33 || field_c == 0x25)
            return;
    }
scale:
    float f = field_4 * 0.1;
    if (f > 12.5)
        f = 12.5f;
    field_4 = f;
}

// 0x4b4d60
void CDamageCalc::Func_4b4d60(CPed* ped, CDamageResponse* resp) {
    if (ped->field_548 != 0.0f && field_c != 0x35 && field_c != 0x36) {
        if ((CPed*)FindPlayerPed(-1) == ped)
            gPlayerInfos[gPlayerIndex].field_e8 = g_c0fd74;
        if (field_4 <= ped->field_548) {
            resp->field_4 = field_4;
            ped->field_548 -= field_4;
            field_4 = 0.0f;
            return;
        }
        field_4 -= ped->field_548;
        resp->field_4 = ped->field_548;
        ped->field_548 = 0.0f;
    }
}

// 0x4b4e20
bool CDamageCalc::Func_4b4e20(CPed* ped, CDamageResponse* resp) {
    bool result = false;
    if (ped->field_470 & 0x1000)
        return false;
    switch (field_c) {
        case 8: {
            CEntity* src = field_0;
            if (!src || src->m_type != 3 || !((CPed*)src)->IsPlayer())
                return result;
            CPed* p = (CPed*)field_0;
            if (!p->GetIntelligence()->Func_61d2d0())
                return result;
            if (((CTaskSimpleFight*)p->GetIntelligence()->Func_61d2d0())->field_24 != 11)
                return result;
            if (((CTaskSimpleFight*)p->GetIntelligence()->Func_61d2d0())->field_25 == 2 && (rand() & 1))
                break;
            if (rand() & 7)
                return result;
            return true;
        }
        case 0x10:
        case 0x23:
        case 0x24:
        case 0x27:
        case 0x33:
            if (!Func_54d7e0())
                return result;
            if (ped->IsPlayer())
                return result;
            if (ped->field_46c & 0x100)
                return result;
            if (ped->field_540 >= field_4 + 1.0)
                return result;
            break;
        case 0x16:
        case 0x17:
        case 0x18:
        case 0x19:
        case 0x1a:
        case 0x1b:
        case 0x1c:
        case 0x1d:
        case 0x1e:
        case 0x1f:
        case 0x20:
        case 0x21:
        case 0x22:
        case 0x26:
        case 0x34: {
            int chance;
            if (ped->IsPlayer() || (ped->field_470 & 0x1000))
                chance = 1;
            else if (field_c == 0x22 || field_c == 0x21)
                chance = 0;
            else
                chance = rand() & 7;
            if (!((ped->field_46c & 0x100) && ped->field_58c && !ped->IsPlayer() && !(ped->field_470 & 0x1000))) {
                if (!ped->IsPlayer() && field_0 && field_0->m_type == 3 && ((CPed*)field_0)->IsPlayer()) {
                    CPlayerPedData* data = ((CPed*)field_0)->m_playerData;
                    if ((*(int*)&data->m_nTargetBone) == 5 || (((char*)data)[0x34] & 8))
                        goto headshot;
                }
                if (chance)
                    return result;
            }
        headshot:
            if (field_8 != 9)
                return result;
            return true;
        }
        default:
            return result;
    }
    result = true;
    return result;
}

// 0x4b5030
bool CDamageCalc::Func_4b5030(CPed* ped) {
    if (ped->IsPlayer())
        return false;
    if (field_c == 4 || field_c == 8 || field_c == 9)
        return true;
    return false;
}

// 0x4bada0
void CDamageCalc::Func_4bada0(CPed* ped, CDamageResponse* resp, bool speech) {
    if (ped->IsPlayer() && g_9e0c95 && field_c < 0x2f)
        return;
    float oldHealth = ped->field_540;
    resp->field_9 = Func_4b4e20(ped, resp);
    if (g_9e0c9b && (field_c == 0 || field_c == 1 || field_c == 0x2e))
        field_4 = ped->field_540;
    if (resp->field_9)
        goto killed;
    if (field_c == 0x36 && field_10) {
        resp->field_8 = 0;
        float h = ped->field_540 - field_4;
        if (h < 5.0)
            h = 5.0;
        ped->field_540 = h;
        resp->field_0 = oldHealth - h;
        if (!speech)
            return;
    } else {
        if (ped->field_540 - field_4 < 1.0)
            goto killed;
        resp->field_8 = 0;
        resp->field_0 = field_4;
        float h = ped->field_540 - field_4;
        ped->field_540 = h;
        if (!speech)
            return;
        if (field_c == 0x35) {
            ped->Say(0x165, 0, 1.0f, 0, 0, 0);
            return;
        }
        if (5.0f <= field_4 || h <= 10.0f) {
            ped->Say(0x158, 0, 1.0f, 0, 0, 0);
            return;
        }
    }
    ped->Say(0x159, 0, 1.0f, 0, 0, 0);
    return;
killed:
    resp->field_8 = 1;
    resp->field_0 = ped->field_540;
    ped->field_540 = 0.0f;
}

#include "PlayerPed.h"
char* FindPlayerVehicle_560da0(int player, bool remote); // 0x560da0

// 0x4bdb30
void CDamageCalc::Func_4bdb30(CEntity* target, int* response, bool speech) {
    CDamageResponse* resp = (CDamageResponse*)response;
    if (resp->field_a)
        return;
    CPed* ped = (CPed*)target;
    resp->field_0 = 0.0f;
    resp->field_4 = 0.0f;
    *(int*)&resp->field_8 = 0x1010000; // +0x8, +0x9, +0xa clear, +0xb set
    Func_4b4c30(ped, resp);
    Func_4b4d60(ped, resp);
    Func_4bada0(ped, resp, speech);
    if (field_0) {
        CEntity* src = field_0;
        if (src == (CEntity*)FindPlayerPed(-1) || (src = field_0, src == (CEntity*)FindPlayerVehicle_560da0(-1, false))) {
            if (src != target && resp->field_0 + resp->field_4 > 3.0)
                gPlayerInfos[gPlayerIndex].field_140++;
        }
    }
    if (target == (CEntity*)FindPlayerPed(-1))
        ((CPed*)FindPlayerPed(-1))->Func_626ca0(false);
    if (ped->IsPlayer() && field_0 && field_0->m_type == 3) {
        CEventDamage ev((CReferenced*)field_0, 0, field_c, field_8, 0, false, (ped->field_46c >> 8) & 1);
        ((CPlayerPed*)ped)->Func_626d70(&ev);
    }
    if (resp->field_0 + resp->field_4 > 0.0) {
        if (!ped->IsPlayer() && (field_c == 4 || field_c == 8 || field_c == 9))
            ped->field_72f = (char)200;
        if (target == (CEntity*)FindPlayerPed(-1))
            gPlayerInfos[gPlayerIndex].field_e4 = g_c0fd74;
        ped->field_760 = (char)field_c;
        if (field_0) {
            ped->field_764 = (CPed*)(intptr_t)((intptr_t)field_0);
            field_0->RegisterReference((void**)&ped->field_764);
            ped->field_768 = g_c0fd74;
            CEntity* src = field_0;
            if (src->m_type == 3 && ((CPed*)src)->IsPlayer()) {
                int idx = (((CPed*)FindPlayerPed(-1))->m_playerData)->m_nPlayerGroup; // the player's group
                gPedGroups_4b3[idx].membership.IsMember(ped);
            }
        }
    }
}

static CDamageResponse* DamageResponse(CEventDamage* e) { return (CDamageResponse*)e->response; }

// 0x4b5070 target: ??0CEventDamage@@QAE@PAVCReferenced@@IHHE_N1@Z
CEventDamage::CEventDamage(CReferenced* by, unsigned time, int weapon, int piece, unsigned char dir, bool a, bool b) {
    field_30 = 8.0f;
    field_18 = time;
    field_34 = 1.0f;
    field_14 = by;
    field_20 = piece;
    field_1c = weapon;
    field_24 = dir;
    field_25_b0 = a;
    field_25_b1 = 0;
    field_25_b2 = 0;
    field_25_b3 = b;
    field_25_b4 = 0;
    field_28 = 0;
    field_2c = 0xbf;
    response[2] = 0;
    ((float*)response)[0] = 0.0f;
    ((float*)response)[1] = 0.0f;
    if (field_14)
        field_14->AddReference(&field_14);
    field_25_b3 = 1; // sic: overrides b
}

// 0x4b51f0
void CEventDamage::From(const CEventDamage& other) {
    field_14 = other.field_14;
    if (field_14)
        field_14->AddReference(&field_14);
    field_18 = other.field_18;
    field_1c = other.field_1c;
    field_20 = other.field_20;
    field_24 = other.field_24;
    field_25_b0 = other.field_25_b0;
    response[0] = other.response[0];
    response[1] = other.response[1];
    response[2] = other.response[2];
    field_28 = other.field_28;
    field_2c = other.field_2c;
    field_30 = other.field_30;
    field_34 = other.field_34;
    field_25_b2 = other.field_25_b2;
    field_25_b1 = other.field_25_b1;
    field_25_b3 = other.field_25_b3;
    field_25_b4 = other.field_25_b4;
}

// 0x4b52a0
void* CEventDamage::GetSourceEntity() {
    CEntity* e = (CEntity*)field_14;
    if (e && e->m_type == 2 && ((CVehicle*)e)->m_driver)
        return ((CVehicle*)e)->m_driver;
    return e;
}

// 0x4b52c0
bool CEventDamage::IsCriminalEvent() {
    CEntity* e = (CEntity*)field_14;
    if (e) {
        if (e->m_type == 3 && ((CPed*)e)->IsPlayer())
            return true;
        if (((CEntity*)field_14)->m_type == 2 && (char*)((CVehicle*)field_14)->m_driver == FindPlayerPed(-1))
            return true;
    }
    return false;
}

// 0x4b5310
bool CEventDamage::DoInformVehicleOccupants(void* p) {
    if (!GetSourceEntity())
        return false;
    return field_1c != 0x35;
}

// 0x4b5330
bool CEventDamage::TakesPriorityOver(CEvent* other) {
    if ((other->GetEventType() == 0x42 && DamageResponse(this)->field_8 && field_c) || (other->GetEventType() == 0x3a && DamageResponse(this)->field_8 && field_c) || (other->GetEventType() == 8 && DamageResponse(this)->field_8 && field_c))
        return true;
    CEntity* e = (CEntity*)field_14;
    if (e && e->m_type == 3 && ((CPed*)e)->IsPlayer() && other->GetEventType() == 9) {
        if (other->GetSourceEntity() != field_14)
            return true;
        if (Func_4b33e0())
            return true;
        return CEvent::TakesPriorityOver(other);
    }
    if (other->GetEventType() == 9 && GetSourceEntity() != other->GetSourceEntity())
        return true;
    return GetEventPriority() >= other->GetEventPriority();
}

// 0x4b5460
void CEventDamage::Func_4b5460(int* out) {
    *out = 0;
    switch (field_1c) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 0xb:
        case 0xc:
        case 0xd:
        case 0xe:
        case 0xf:
        case 0x2e:
            if (DamageResponse(this)->field_9)
                *out = 2;
            break;
        case 0x10:
        case 0x23:
        case 0x24:
        case 0x33:
            if (DamageResponse(this)->field_9) {
                int choices[5];
                choices[0] = 3;
                choices[1] = 8;
                choices[2] = 2;
                choices[3] = 4;
                choices[4] = 7;
                *out = choices[RandomRange(0, 5)];
            }
            break;
        case 0x18:
        case 0x19:
        case 0x1a:
        case 0x1b:
        case 0x1e:
        case 0x1f:
        case 0x21:
        case 0x22:
        case 0x26:
            if (DamageResponse(this)->field_9) {
                switch (field_20) {
                    case 5: *out = 3; break;
                    case 6: *out = 4; break;
                    case 7: *out = 7; break;
                    case 8: *out = 8; break;
                    case 9: *out = 2; break;
                }
            }
            break;
    }
}

// 0x4b5590
void CEventDamage::Func_4b5590(int* out) {
    *out = 0;
    switch (field_1c) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 0xb:
        case 0xc:
        case 0xd:
        case 0xe:
        case 0xf:
        case 0x2e:
            if (DamageResponse(this)->field_9)
                *out = 1;
            break;
        case 0x16:
        case 0x17:
        case 0x18:
        case 0x19:
        case 0x1a:
        case 0x1b:
        case 0x1c:
        case 0x1d:
        case 0x1e:
        case 0x1f:
        case 0x20:
        case 0x21:
        case 0x22:
        case 0x26:
        case 0x34:
            if (DamageResponse(this)->field_9 && field_20 == 9)
                *out = 1;
            break;
    }
}

// 0x4baf60 target: ??0CEventDamage@@QAE@ABV0@@Z
CEventDamage::CEventDamage(const CEventDamage& other) {
    response[0] = 0;
    response[1] = 0;
    response[2] = 0;
    From(other);
}

// 0x4bde10
CEvent* CEventDamage::CloneEditable() {
    CEventDamage* e = new CEventDamage(*this);
    e->field_2c = field_2c;
    e->field_25_b4 = field_25_b4;
    return e;
}

// 0x4b56d0
CEventDeadPed::CEventDeadPed(CReferenced* ped, bool b, unsigned time) {
    field_14 = ped;
    field_18 = b;
    field_1c = time;
    if (ped)
        field_14->AddReference(&field_14);
}

#include "tasks/TaskComplexClasses.h"
bool NearestObjectOutlinePointToPed(CEntity* ped, CEntity* entity, CVector* out); // 0x60f9f0
int FindObjectOutlineSide(const CVector* point, CEntity* entity);                 // 0x60f970

// 0x4b5c60
bool CEventPotentialWalkIntoVehicle::AffectsPed(void* p) {
    CPed* ped = (CPed*)p;
    CTaskComplexEnterCar* enter = (CTaskComplexEnterCar*)ped->GetIntelligence()->GetTaskManager()->FindTaskByType(701);
    CTask* simple = ped->GetIntelligence()->GetTaskManager()->Func_6adb90();
    if (ped->IsPlayer() && !enter && !Func_6399d0(simple))
        return false;
    if (!ped->IsAlive())
        return false;
    if (ped->field_46c & 0x100)
        return false;
    if (field_18 == 1)
        return false;
    CTaskComplexWalkRoundCar* walk = (CTaskComplexWalkRoundCar*)ped->GetIntelligence()->GetTaskManager()->FindTaskByType(508);
    if (walk) {
        CVehicle* car = (CVehicle*)walk->field_1c;
        CVehicle* veh = (CVehicle*)field_14;
        if (car == veh)
            return false;
        if (!veh->m_pVehicleBeingTowed || veh->m_pVehicleBeingTowed != car) {
            if (!veh->m_pTowingVehicle)
                return false;
            if (veh->m_pTowingVehicle != car)
                return false;
        }
        walk->SetCar((CReferenced*)veh, (signed char)(walk->field_d << 2) >> 4);
        return false;
    }
    if (ped->m_attachedTo)
        return false;
    if (!field_14)
        return false;
    int kind = ((CVehicle*)field_14)->m_nVehicleSubType;
    if (kind == -1 || kind == 7 || kind == 8)
        return false;
    bool haveTarget = false;
    CVector target;
    if (simple->GetTaskType() == 900) {
        target = ((CTaskSimpleGoToPoint*)simple)->field_c;
        haveTarget = true;
    }
    if (enter) {
        if (field_14 == enter->field_c && ((CVehicle*)field_14)->m_nVehicleSubType == 4)
            return false;
        target = enter->Func_65db50();
    } else if (!haveTarget) {
        return true;
    }
    CVector pos;
    NearestObjectOutlinePointToPed(ped, (CEntity*)field_14, &pos);
    if (FindObjectOutlineSide(&pos, (CEntity*)field_14) == FindObjectOutlineSide(&target, (CEntity*)field_14))
        return false;
    return true;
}

// 0x4b6270
bool CEventVehicleHitAndRun::AffectsPed(void* p) { return ((CPed*)p)->IsAlive(); }

// 0x4b6460
bool CEventPedEnteredMyVehicle::AffectsPed(void* p) {
    CPed* ped = (CPed*)p;
    if (ped->IsAlive() && ped->field_58c && (ped->field_46c & 0x100) && ((intptr_t)ped->field_58c) == (intptr_t)field_18)
        return field_14 != 0;
    return false;
}

// 0x4b6510
bool CEventRevived::AffectsPed(void* p) {
    CPed* ped = (CPed*)p;
    if (ped->m_createdBy == 2)
        return false;
    return !ped->IsAlive();
}

#include "Pad.h"
bool Func_469de0();  // 0x469de0
CPad* GetPad(int i); // 0x550530

// 0x4b6880
CEventSexyVehicle::CEventSexyVehicle(CVehicle* v) {
    field_c = (CReferenced*)v;
    if (v)
        field_c->AddReference(&field_c);
}

// 0x4b6970
bool CEventSexyVehicle::AffectsPed(void* p) {
    if (((CPed*)p)->IsAlive() && field_c)
        return true;
    return false;
}

// 0x4b6ee0
CEventVehicleToSteal::CEventVehicleToSteal(CVehicle* v) {
    field_c = (CReferenced*)v;
    if (v)
        field_c->AddReference(&field_c);
}

// 0x4b6fd0
bool CEventVehicleToSteal::AffectsPed(void* p) {
    CPed* ped = (CPed*)p;
    if (!ped->IsAlive() || !field_c)
        return false;
    CTaskComplexEnterCar* t = (CTaskComplexEnterCar*)((CPed*)FindPlayerPed(-1))->GetIntelligence()->GetTaskManager()->FindTaskByTypeInSlot(3, 701);
    if (t && t->field_c)
        return false;
    if ((intptr_t)field_c == ((intptr_t)((CPed*)FindPlayerPed(-1))->field_58c)) {
        if (Func_469de0())
            return false;
        if (GetPad(0)->field_10e & 0x20)
            return false;
    }
    if ((ped->m_pedType == 0x14 && ((intptr_t)ped->field_58c) != (intptr_t)field_c) || (ped->m_pedType == 6 && (intptr_t)field_c == ((intptr_t)ped->field_58c)))
        return true;
    return false;
}

// 0x4b7310
bool CEventAcquaintancePedHateBadlyLit::AffectsPed(void* p) {
    CPed* ped = (CPed*)p;
    if (!field_14 || ped->field_730 || !ped->IsAlive() || !((CPed*)field_14)->IsAlive() || PedsInSameGroup(ped, field_14))
        return false;
    CEvent* cur = ped->GetIntelligence()->GetEventHistory()->GetCurrentEvent();
    if (cur && cur->GetEventType() == 0x3f && cur->GetSourceEntity() == GetSourceEntity()) {
        CEventAcquaintancePedHateBadlyLit* e = (CEventAcquaintancePedHateBadlyLit*)cur;
        if (field_18 - e->field_18 < 2000)
            return false;
        float dz = field_1c.z - e->field_1c.z;
        float dy = field_1c.y - e->field_1c.y;
        float dx = field_1c.x - e->field_1c.x;
        if (dz * dz + dy * dy + dx * dx < 1.0f)
            return false;
        return true;
    }
    return true;
}

// 0x4b7470
CEventVehicleThreat::CEventVehicleThreat(CReferenced* veh) {
    field_14 = veh;
    if (veh)
        field_14->AddReference(&field_14);
}

// 0x4b7590 target: ??0CEventKnockOffBike@@QAE@XZ
CEventKnockOffBike::CEventKnockOffBike() {
    field_35_b0 = 0;
    field_24 = 0.0f;
    field_28 = 0.0f;
    field_2c = 0;
    field_30 = 0;
    field_34 = 0;
    field_36 = 0;
    field_37 = 0;
    field_38 = 0;
}

// 0x4b76d0
void CEventKnockOffBike::Func_4b76d0(const CEventKnockOffBike* e) {
    field_38 = e->field_38;
    field_c = e->field_c;
    field_18 = e->field_18;
    field_24 = e->field_24;
    field_28 = e->field_28;
    field_36 = e->field_36;
    field_34 = e->field_34;
    field_2c = e->field_2c;
    field_30 = e->field_30;
    field_35_b0 = e->field_35_b0;
    field_37 = e->field_37;
    if (field_38)
        field_38->AddReference(&field_38);
    if (field_30)
        field_30->AddReference(&field_30);
}

void Func_675dc0(CPed* ped); // 0x675dc0

// 0x4b7850
void CEventKnockOffBike::Func_4b7850(CPed* ped) {
    CVehicle* veh = (CVehicle*)field_38;
    field_37 = 10;
    if (veh->m_driver == ped)
        field_37 = 10;
    else if (veh->m_nVehicleType == 9 || veh->m_passengers[0] != ped) {
        if (veh->m_nVehicleType == 9 || veh->m_passengers[1] == ped)
            field_37 = 11;
        else if (veh->m_passengers[2] == ped)
            field_37 = 9;
    } else
        field_37 = 8;
    CTaskSimpleCarSetPedOut task(field_38, field_37, true);
    task.field_13 = 1;
    task.field_10 = 0;
    task.ProcessPed(ped);
    Func_675dc0(ped);
}

// 0x4bc6b0
CEventKnockOffBike* CEventKnockOffBike::Set_4bc6b0(const CEventKnockOffBike* e) {
    field_38 = e->field_38;
    field_c = e->field_c;
    field_18 = e->field_18;
    field_24 = e->field_24;
    field_28 = e->field_28;
    field_36 = e->field_36;
    field_34 = e->field_34;
    field_2c = e->field_2c;
    field_30 = e->field_30;
    field_35_b0 = e->field_35_b0;
    field_37 = e->field_37;
    if (field_38)
        field_38->AddReference(&field_38);
    if (field_30)
        field_30->AddReference(&field_30);
    return this;
}

#include "Bike.h"
#include "Automobile.h"
float RandomFloat(float lo, float hi); // 0x41cc40

// the knocked-off ped pushed by the vehicle's right (a) and at (b) axes
static void PushOffVehicle(CPed* ped, CVehicle* veh, double right, double at) {
    CMatrixLink* m = veh->m_matrix;
    CVector f;
    f.x = (float)(m->right.x * right) + (float)(m->at.x * at);
    f.y = (float)(m->right.y * right) + (float)(m->at.y * at);
    f.z = (float)(m->right.z * right) + (float)(m->at.z * at);
    ped->ApplyMoveForce(f);
}

// 0x4b7910
int CEventKnockOffBike::Func_4b7910(CPed* ped) {
    CVehicle* veh = (CVehicle*)field_38;
    float massRatio = ped->m_mass / veh->m_mass;
    int anim = 0xf;
    bool keepFlag = false;
    if (veh->m_nVehicleType == 9)
        keepFlag = ((CBike*)veh)->m_nNoOfContactWheels != 0;
    else if (veh->m_nVehicleType == 0)
        keepFlag = ((CAutomobile*)veh)->m_nNumContactWheels != 0;
    switch ((signed char)field_36) {
        case 0:
        case 0x37:
            ped->m_moveSpeed[0] = field_c.x;
            ped->m_moveSpeed[1] = field_c.y;
            ped->m_moveSpeed[2] = field_c.z;
            ped->m_ignoredCollisionEntity = (CEntity*)(intptr_t)((intptr_t)field_38);
            return 0xbf;
        case 0x31: {
            ped->m_moveSpeed[0] = field_c.x;
            float scale = -0.3f;
            ped->m_moveSpeed[1] = field_c.y;
            ped->m_moveSpeed[2] = field_c.z;
            if (((CVehicle*)field_38)->m_nVehicleSubType == 10)
                scale = -0.2f;
            float f = scale * massRatio * field_24;
            ped->ApplyMoveForceXYZ(f * field_18.x, field_18.y * f, 0.0f);
            float hi = ((CVehicle*)field_38)->m_nVehicleSubType == 10 ? 6.0f : 5.0f;
            ped->m_moveSpeed[2] = (float)(RandomFloat(3.0f, hi) / 70.0 + ped->m_moveSpeed[2]);
            ped->m_ignoredCollisionEntity = (CEntity*)(intptr_t)((intptr_t)field_38);
            switch ((signed char)field_34) {
                case 0: anim = 0x1a; break;
                case 1: anim = 0x17; break;
                case 2: anim = 0x18; break;
                case 3: anim = 0x16; break;
            }
            ped->field_470 |= 0x80000000;
            ped->IsPlayer(); // sic: result unused
            return anim;
        }
        case 0x35: {
            anim = 0x78;
            float x = (float)(veh->m_moveSpeed[0] * 0.2);
            float y = (float)(veh->m_moveSpeed[1] * 0.2);
            ped->m_moveSpeed[0] = x;
            ped->m_moveSpeed[1] = y;
            ped->m_moveSpeed[2] = 0.0f;
            ped->m_ignoredCollisionEntity = (CEntity*)(intptr_t)((intptr_t)field_38);
            return anim;
        }
        case 0x36: {
            ped->m_moveSpeed[0] = field_c.x;
            ped->m_moveSpeed[1] = field_c.y;
            ped->m_moveSpeed[2] = field_c.z;
            double f = massRatio * -0.3 * field_24;
            float z = RandomFloat(3.0f, 5.0f);
            ped->ApplyMoveForceXYZ((float)(f * field_18.x), (float)(field_18.y * f), z);
            ped->m_ignoredCollisionEntity = (CEntity*)(intptr_t)((intptr_t)field_38);
            switch ((signed char)field_34) {
                case 0: anim = 0x1a; break;
                case 1: anim = 0x17; break;
                case 2: anim = 0x6a; break;
                case 3: anim = 0x16; break;
            }
            if (!keepFlag)
                ped->field_470 |= 0x80000000;
            return anim;
        }
        default: {
            float* s = veh->m_moveSpeed;
            switch ((signed char)field_34) {
                case 0:
                    anim = 0x6a;
                    if (s[1] * s[1] + s[0] * s[0] + s[2] * s[2] < 0.09f)
                        PushOffVehicle(ped, (CVehicle*)field_38, -6.0, 5.0);
                    ped->m_ignoredCollisionEntity = (CEntity*)(intptr_t)((intptr_t)field_38);
                    return anim;
                case 1:
                case 2:
                    if (s[1] * s[1] + s[0] * s[0] + s[2] * s[2] <= 0.09f) {
                        ped->m_moveSpeed[0] = s[0];
                        ped->m_moveSpeed[1] = s[1];
                        ped->m_moveSpeed[2] = s[2];
                        anim = 0x16;
                        PushOffVehicle(ped, (CVehicle*)field_38, 8.0, 4.0);
                    } else {
                        anim = 0x19;
                        ped->m_moveSpeed[0] = (float)(s[0] * 0.3f);
                        ped->m_moveSpeed[1] = (float)(s[1] * 0.3f);
                        ped->m_moveSpeed[2] = (float)(s[2] * 0.3f);
                        PushOffVehicle(ped, (CVehicle*)field_38, 6.0, 5.0);
                    }
                    return anim;
                case 3:
                    if (s[1] * s[1] + s[0] * s[0] + s[2] * s[2] <= 0.09f) {
                        ped->m_moveSpeed[0] = s[0];
                        ped->m_moveSpeed[1] = s[1];
                        ped->m_moveSpeed[2] = s[2];
                        anim = 0x17;
                        PushOffVehicle(ped, (CVehicle*)field_38, -8.0, 4.0);
                    } else {
                        anim = 0x1b;
                        ped->m_moveSpeed[0] = (float)(s[0] * 0.3f);
                        ped->m_moveSpeed[1] = (float)(s[1] * 0.3f);
                        ped->m_moveSpeed[2] = (float)(s[2] * 0.3f);
                        PushOffVehicle(ped, (CVehicle*)field_38, -6.0, 5.0);
                    }
                    break;
            }
            break;
        }
    }
    return anim;
}

// 0x4b7f60
CEventGunAimedAt::CEventGunAimedAt(CReferenced* ped) {
    field_14 = ped;
    if (ped)
        field_14->AddReference(&field_14);
}

// 0x4b8070
bool CEventGunAimedAt::TakesPriorityOver(CEvent* other) {
    if (field_14 && ((CPed*)field_14)->IsPlayer()) {
        if (other->GetSourceEntity() == field_14)
            return GetEventPriority() >= other->GetEventPriority();
        int t = other->GetEventType();
        if (t != 9 && t != 0x24 && t != 0x27)
            return CEvent::TakesPriorityOver(other);
        return true;
    }
    return GetEventPriority() >= other->GetEventPriority();
}

// 0x4b8110
void CEventGunAimedAt::Func_4b8110(CVehicle* veh, CReferenced* ped) {
    for (int i = 0; i < veh->m_nMaxPassengers; i++) {
        if (veh->m_passengers[i]) {
            CEventGunAimedAt e(ped);
            veh->m_passengers[i]->GetIntelligence()->GetEventGroup()->Add(&e, false);
        }
    }
    if (veh->m_driver) {
        CEventGunAimedAt e(ped);
        veh->m_driver->GetIntelligence()->GetEventGroup()->Add(&e, false);
    }
}

// 0x4b8280
bool CEventGunAimedAt::IsCriminalEvent() {
    if (field_14 && ((CPed*)field_14)->IsPlayer())
        return true;
    return false;
}

bool Func_625400(int pedType); // 0x625400

// 0x4b82a0
void CEventGunAimedAt::ReportCriminalEvent(void* p) {
    if (IsCriminalEvent())
        Func_625400(((CPed*)p)->m_pedType);
}

// 0x4b8600
CEventVehicleDied::CEventVehicleDied(CReferenced* veh) {
    field_c = veh;
    field_10 = false;
    field_c->AddReference(&field_c);
}

// 0x4b86f0
bool CEventVehicleDied::AffectsPed(void* p) {
    CPed* ped = (CPed*)p;
    if (!ped->IsAlive())
        return false;
    if (!field_10) {
        CTask* t = ped->GetIntelligence()->GetTaskManager()->FindTaskByType(0x2c0);
        field_10 = t != 0;
        if (!t && !(ped->field_46c & 0x100))
            return false;
    }
    if (field_c)
        return ((intptr_t)ped->field_58c) == (intptr_t)field_c;
    return false;
}

// 0x4b87f0
bool CEventLeaderEnteredCarAsDriver::AffectsPedGroup(void* g) {
    CPedGroup* group = (CPedGroup*)g;
    if (!field_14 || !group->field_4)
        return false;
    for (int i = 0; i < 7; i++) {
        CPed* p = group->membership.GetMember(i);
        if (p) {
            if (!(p->field_46c & 0x100) || ((intptr_t)p->field_58c) != (intptr_t)field_14)
                return true;
            if (p->GetIntelligence()->GetTaskManager()->FindTaskByType(0x2c0))
                return true;
        }
    }
    return false;
}

// 0x4b8880
bool CEventLeaderExitedCarAsDriver::AffectsPedGroup(void* g) {
    CPedGroup* group = (CPedGroup*)g;
    for (int i = 0; i < 7; i++) {
        CPed* p = group->membership.GetMember(i);
        if (p) {
            if (p->field_58c && (p->field_46c & 0x100) && ((intptr_t)p->field_58c) == ((intptr_t)group->membership.GetLeader()->field_58c))
                return true;
            if (p->GetIntelligence()->Func_61d280(700))
                return true;
            if (p->GetIntelligence()->Func_61d280(0x2ce))
                return true;
        }
    }
    return false;
}

// 0x4b8910
bool CEventLeaderQuitEnteringCarAsDriver::AffectsPedGroup(void* g) {
    CEventGroupEvent* e = (CEventGroupEvent*)((CPedGroup*)g)->intel.field_4;
    if (e && ((CEvent*)e->field_10)->GetEventType() == 0x36)
        return true;
    return false;
}

// 0x4b8950
bool CEventOnFire::AffectsPed(void* p) {
    CPed* ped = (CPed*)p;
    if (!ped->field_730 || (ped->m_physicalFlags & 0x80000))
        return false;
    CTask* t = (CTask*)ped->GetIntelligence()->GetTaskManager()->Func_6ad8d0();
    if (t && t->GetTaskType() == 0xfa)
        return false;
    t = (CTask*)ped->GetIntelligence()->GetTaskManager()->GetTaskSecondary(4);
    if (t && t->GetTaskType() == 0xff)
        return false;
    return ped->IsAlive();
}

// 0x4b8ae0
bool CEventVehicleOnFire::Func_4b8ae0(CPed* ped) {
    if (ped->IsPlayer() || !ped->IsAlive() || ped->m_attachedTo || field_e == 1)
        return false;
    if (ped->GetIntelligence()->GetEventHandler()->GetCurrentEventType() == 6 && ((CEventVehicleOnFire*)ped->GetIntelligence()->GetEventHistory()->GetCurrentEvent())->field_14 == field_14)
        return false;
    if (ped->GetIntelligence()->GetEventHandler()->GetCurrentEventType() == 6 && ((CEventVehicleOnFire*)ped->GetIntelligence()->GetEventHistory()->GetCurrentEvent())->field_14 == field_14)
        return false;
    CTask* t = (CTask*)ped->GetIntelligence()->GetTaskManager()->Func_6ad8d0();
    if (t && t->GetTaskType() == 0x259)
        return false;
    return true;
}

// 0x4b8c30
bool CEventHitByWaterCannon::AffectsPed(void* p) {
    CPed* ped = (CPed*)p;
    if (!ped->IsAlive())
        return false;
    CTask* t = (CTask*)ped->GetIntelligence()->GetTaskManager()->Func_6ad8d0();
    if (t && t->GetTaskType() == 0xd0)
        return false;
    return true;
}

// 0x4b8ce0
bool CEventInWater::AffectsPed(void* p) {
    CPed* ped = (CPed*)p;
    CTask* t = (CTask*)ped->GetIntelligence()->GetTaskManager()->Func_6ad8d0();
    if (!ped->IsPlayer() && t && t->GetTaskType() == 0x10c)
        return false;
    return ped->IsAlive();
}

// 0x4b8f60
int CEventInteriorUseInfo::IsValid(void* p) {
    if (p)
        return ((CPed*)p)->IsAlive();
    if (!field_8 && GetLifeTime() < field_4)
        return 0;
    return 1;
}

// 0x4b8fa0
int CEvent::Func_4b8fa0(void* p) {
    if (p)
        return ((CPed*)p)->IsAlive();
    if (!field_8 && GetLifeTime() < field_4)
        return 0;
    return 1;
}

// 0x4b8fe0
int CEventLeanOnVehicle::IsValid(void* p) {
    if (p)
        return ((CPed*)p)->IsAlive();
    if (!field_8 && GetLifeTime() < field_4)
        return 0;
    return 1;
}

// 0x4b9020
int CEventPassObject::IsValid(void* p) {
    if (p)
        return ((CPed*)p)->IsAlive();
    if (!field_8 && GetLifeTime() < field_4)
        return 0;
    return 1;
}

// 0x4b91f0
CEventVehicleDamage::CEventVehicleDamage(CReferenced* veh, CReferenced* by, int weapon) {
    field_18 = by;
    field_14 = veh;
    field_1c = weapon;
    if (veh)
        field_14->AddReference(&field_14);
    if (field_18)
        field_18->AddReference(&field_18);
}

// 0x4b9320
bool CEventVehicleDamage::AffectsPed(void* p) {
    CPed* ped = (CPed*)p;
    if (!ped->IsAlive() || !field_18)
        return false;
    if ((ped->field_46c & 0x100) && ped->field_58c) {
        CVehicle* v = (CVehicle*)ped->field_58c;
        if (v->Func_70bc60(ped) && ((CVehicle*)ped->field_58c)->m_driver)
            return false;
    }
    if (field_14 && ((intptr_t)ped->field_58c) == (intptr_t)field_14)
        return true;
    return false;
}

// 0x4b93a0
void* CEventVehicleDamage::GetSourceEntity() {
    CEntity* e = (CEntity*)field_18;
    if (e && e->m_type == 2 && ((CVehicle*)e)->m_driver)
        return ((CVehicle*)e)->m_driver;
    return e;
}

// 0x4b93c0
bool CEventVehicleDamage::IsCriminalEvent() {
    CEntity* e = (CEntity*)field_18;
    if (e) {
        if (e->m_type == 3 && ((CPed*)e)->IsPlayer())
            return true;
        if (((CEntity*)field_18)->m_type == 2 && (char*)((CVehicle*)field_18)->m_driver == FindPlayerPed(-1))
            return true;
    }
    return false;
}

// 0x4b9490
CEventGotKnockedOverByCar::CEventGotKnockedOverByCar(CReferenced* veh) {
    field_14 = veh;
    if (veh)
        field_14->AddReference(&field_14);
}

// 0x4b95a0
bool CEventGotKnockedOverByCar::AffectsPed(void* p) {
    CPed* ped = (CPed*)p;
    if (!field_14)
        return false;
    if (ped->IsPlayer())
        return false;
    return ped->IsAlive();
}

// 0x4b9600
CEventCarUpsideDown::CEventCarUpsideDown(CReferenced* veh) {
    field_c = veh;
    if (veh)
        field_c->AddReference(&field_c);
}

// 0x4b96f0
bool CEventCarUpsideDown::AffectsPed(void* p) {
    CPed* ped = (CPed*)p;
    if (!ped->IsPlayer() && (ped->field_478 & 0x20000) && (ped->field_46c & 0x100) && (ped->m_createdBy != 2 || (ped->field_58c && ((CVehicle*)ped->field_58c)->m_nVehicleType != 5))) {
        int type = ((CVehicle*)ped->field_58c)->m_nVehicleType;
        if (type != 9 && type != 2)
            return ped->IsAlive();
    }
    return false;
}

// 0x4b98c0
bool CEventFireNearby::AffectsPed(void* p) {
    CPed* ped = (CPed*)p;
    if (ped->GetIntelligence()->GetTaskManager()->FindTaskByType(0x25c))
        return false;
    return ped->IsAlive();
}

// 0x4ba1d0
bool CEventVehicleHitAndRun::IsCriminalEvent() {
    CPed* driver = ((CVehicle*)field_10)->m_driver;
    if (driver && driver->IsPlayer())
        return true;
    return false;
}

#include "Wanted.h"

// 0x4ba200
void CEventVehicleHitAndRun::ReportCriminalEvent(void* p) {
    if (!IsCriminalEvent())
        return;
    CVehicle* veh = (CVehicle*)field_10;
    CVector* pos = veh->m_matrix ? &veh->m_matrix->pos : (CVector*)&veh->m_placement;
    int crime = ((CPed*)field_c)->m_pedType == 6 ? 0xb : 10;
    ((CWanted*)FindPlayerWanted(-1))->Func_57b520(crime, pos, veh->m_driver, false);
}

// 0x4ba480
void CStatic_4b3b40::Process() {
    if (field_0) {
        if ((unsigned)field_c >= (unsigned)g_c0fd74)
            return;
        CPedGroup* group = FindPedGroupOf((CPed*)field_0);
        if (group) {
            int i = GetPedGroupIndex(group);
            if (i >= 0 && gPedGroupActive[i]) {
                CEventGroupEvent e((CReferenced*)field_0, (COwned*)((CEvent*)field_8)->Clone());
                group->intel.AddEvent(&e);
            }
        }
        if (field_0) {
            ((CEntity*)field_0)->CleanUpOldReference((void**)&field_0);
            field_0 = 0;
        }
    }
    if (field_8) {
        delete (CEvent*)field_8;
        field_8 = 0;
    }
    field_c = -1;
}

extern float g_9158a4; // 0x9158a4 a hearing range override (-1)
bool GetIsLineOfSightClear_72f(CVector* a, CVector* b, bool buildings, bool vehicles, bool peds, bool objects,
                               bool dummies, void* ignore, bool camIgnore); // 0x583820

static inline CVector* EntityPos(CEntity* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }

// 0x4ba880
bool CEventGunShot::AffectsPed(void* p) {
    CPed* ped = (CPed*)p;
    CEntity* src = (CEntity*)field_14;
    if (!src)
        return false;
    if (src->m_type == 3 && PedsInSameGroup(ped, (CPed*)src))
        return false;
    if ((ped->field_46c & 0x100) && ped->field_58c && ((CVehicle*)ped->field_58c)->Func_70bc60(ped) && ((CVehicle*)ped->field_58c)->m_driver)
        return false;
    if (ped->m_pedType == 6 && (int)((CWanted*)FindPlayerWanted(-1))->field_2c > 0) {
        if (((CWanted*)FindPlayerWanted(-1))->Func_57b430(ped) || ((CWanted*)FindPlayerWanted(-1))->Func_57c1b0(ped)) {
            if ((char*)field_14 != FindPlayerPed(-1))
                return false;
        }
    }
    if (!ped->IsAlive() || (CReferenced*)ped == field_14 || ped->IsPlayer())
        return false;
    CVector* a = EntityPos((CEntity*)field_14);
    CVector* b = EntityPos(ped);
    CVector d;
    d.x = b->x - a->x;
    d.y = b->y - a->y;
    d.z = b->z - a->z;
    float dist2 = d.y * d.y + d.x * d.x + d.z * d.z;
    float range;
    if (g_9158a4 > 0.0f && ped->m_createdBy == 2)
        range = g_9158a4;
    else if (ped->m_createdBy == 2)
        range = ped->GetIntelligence()->Func_4b35f0();
    else
        range = 45.0f;
    if (dist2 > range * range)
        return false;
    if (!field_30)
        return true;
    CVector* pp = EntityPos(ped);
    CVector v;
    v.x = field_18.x - pp->x;
    v.y = field_18.y - pp->y;
    v.z = field_18.z - pp->z;
    if (DotProduct(ped->m_matrix->up, v) > 0.0f) {
        if (GetIsLineOfSightClear_72f(&field_18, EntityPos(ped), true, true, true, true, true, false, false))
            return true;
    }
    return false;
}

// 0x4bafd0 target: ??4CEventDamage@@QAEAAV0@ABV0@@Z
CEventDamage& CEventDamage::operator=(const CEventDamage& other) {
    From(other);
    return *this;
}

int FindAttachedEntitySide_67e(CPed* ped, CPhysical* entity);                     // 0x60fa40
void GetObjectOutlinePlanes(float z, CEntity* e, CVector* normals, float* dists); // 0x60f550 box side planes

// 0x4baab0
bool CEventVehicleCollision::AffectsPed(void* p) {
    CPed* ped = (CPed*)p;
    if (!ped->IsAlive())
        return false;
    if (field_e)
        return true;
    if (!field_14)
        return false;
    if (ped->field_46c & 0x100)
        return false;
    if (((CVehicle*)field_14)->m_nVehicleType == 5)
        return false;
    if (-DotProduct(field_18, ped->m_matrix->up) < 0.35f)
        return false;
    CTask* simple = ped->GetIntelligence()->GetTaskManager()->Func_6adb90();
    if (simple && Func_6399d0(simple)) {
        CVector* target = &((CTaskSimpleGoToPoint*)simple)->field_c;
        if (FindAttachedEntitySide_67e(ped, (CPhysical*)field_14) == FindObjectOutlineSide(target, (CEntity*)field_14)) {
            CVehicle* veh = (CVehicle*)field_14;
            if (!veh->m_pTowingVehicle && !veh->m_pVehicleBeingTowed)
                return false;
            CVector normals[4];
            float dists[4];
            GetObjectOutlinePlanes(EntityPos(ped)->z, veh, normals, dists);
            int targetInside = 0;
            int pedInside = 0;
            for (int i = 0; i < 4; i++) {
                if (DotProduct(*target, normals[i]) + dists[i] < 0.0)
                    targetInside++;
                if (DotProduct(*ped->GetPosition(), normals[i]) + dists[i] < 0.0)
                    pedInside++;
            }
            if (targetInside != 4 && pedInside != 4)
                return false;
        }
    }
    CTask* t = (CTask*)ped->GetIntelligence()->GetTaskManager()->Func_6ad8d0();
    if (t) {
        if (t->GetTaskType() == 508) {
            CTaskComplexWalkRoundCar* walk = (CTaskComplexWalkRoundCar*)t;
            CVehicle* car = (CVehicle*)walk->field_1c;
            CVehicle* veh = (CVehicle*)field_14;
            if (car == veh)
                return false;
            if ((veh->m_pVehicleBeingTowed && veh->m_pVehicleBeingTowed == car) || (veh->m_pTowingVehicle && veh->m_pTowingVehicle == car))
                walk->SetCar((CReferenced*)veh, (signed char)(walk->field_d << 2) >> 4);
        } else if (t->GetTaskType() == 0x1f9 && ((CTaskComplexEnterCar*)t)->field_c == field_14) {
            return false;
        }
    }
    return true;
}

// 0x4baff0
void CEventDamage::ReportCriminalEvent(void* p) {
    CPed* ped = (CPed*)p;
    if (!IsCriminalEvent() || !field_14)
        return;
    bool police = Func_625400(ped->m_pedType);
    int crime;
    CVector* pos;
    if (field_1c < 10) {
        pos = EntityPos((CEntity*)field_14);
        crime = ped->m_pedType == 6 ? 3 : 2;
    } else if (field_1c <= 0x29) {
        pos = EntityPos((CEntity*)field_14);
        crime = ped->m_pedType == 6 ? 5 : 4;
    } else {
        if (field_1c != 0x31 && field_1c != 0x32)
            return;
        pos = EntityPos((CEntity*)field_14);
        crime = ped->m_pedType == 6 ? 0xb : 10;
    }
    ((CWanted*)FindPlayerWanted(-1))->Func_57b520(crime, pos, ped, police);
}

extern float g_c97e7c; // 0xc97e7c (a facing threshold)

// 0x4bb470
bool CEventDamage::AffectsPedGroup(void* g) {
    if (field_1c == 0x17)
        return false;
    CEntity* src = (CEntity*)field_14;
    if (!src || src->m_type != 3)
        return true;
    if (!((CPed*)field_14)->GetIntelligence()->GetTaskManager()->Func_6ad8d0())
        return true;
    if (((CTask*)((CPed*)field_14)->GetIntelligence()->GetTaskManager()->Func_6ad8d0())->GetTaskType() != 0x403)
        return true;
    bool result = false;
    CPedGroupMembership* m = &((CPedGroup*)g)->membership;
    for (int i = 0; i < 8; i++) {
        CPed* p = m->GetMember(i);
        if (!p)
            continue;
        CVector* mp = EntityPos(p);
        CVector* sp = EntityPos((CEntity*)field_14);
        CVector dir;
        dir.x = sp->x - mp->x;
        dir.y = sp->y - mp->y;
        dir.z = sp->z - mp->z;
        dir.Normalise();
        if (p->GetIntelligence()->Func_621a80((CEntity*)field_14, false) > 0.0f) {
            CVector& up = p->m_matrix->up;
            float dot = up.y * dir.y + up.x * dir.x + up.z * dir.z;
            if (dot > g_c97e7c)
                return true;
        }
    }
    return result;
}

// 0x4bb5c0
void CEventDamage::Func_4bb5c0(CPed* ped) {
    int anim;
    Func_4b5460(&anim);
    if (anim)
        ped->Func_60be60(anim, field_24);
}

// class of this unknown (+0x14 flag); the ped it is given is checked with IsAlive first
struct CUnk_4b4b90_4b3 {
    char pad_0[0x14];
    int field_14;                // +0x14
    bool Func_4b4b90(void* ped); // 0x4b4b90
};
// 0x4b4b90
bool CUnk_4b4b90_4b3::Func_4b4b90(void* ped) {
    if (!((CPed*)ped)->IsAlive())
        return false;
    return field_14 == 0 ? false : true;
}

// 0x4b4bc0
bool __stdcall Func_4b4bc0(CPedGroup_4b3* group) {
    void* leader = group->membership.Func_6120b0();
    return leader == FindPlayerPed(-1);
}

// 0x4bcb40
void CEventKnockOffBike::ReportCriminalEvent(void* p) {
    CPed* ped = (CPed*)p;
    if (!IsCriminalEvent())
        return;
    if (ped->m_pedType != 6 || !field_30)
        return;
    if (!((CPed*)field_30)->IsPlayer())
        return;
    CVector* pos;
    if (ped->m_matrix)
        pos = &ped->m_matrix->pos;
    else
        pos = (CVector*)&ped->m_placement; // x, y, z lead the transform
    ((CWanted*)FindPlayerWanted(-1))->Func_57b520(5, pos, ped, false);
}

extern const float g_8a1ff0; // 0x8a1ff0

void ReportCrime(int type, CEntity* victim, CPed* by); // 0x541920
extern const double g_8a2228;                          // 0x8a2228

// 0x4bcba0
bool CEventGunAimedAt::AffectsPed(void* p) {
    CPed* ped = (CPed*)p;
    if (!ped->IsPlayer() && !(INTEL(ped)->taskMgr.GetActiveTask() && INTEL(ped)->taskMgr.GetActiveTask()->GetTaskType() == 0x259) && field_14) {
        CEntity* e = (CEntity*)field_14;
        CVector* pos = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
        if (INTEL(ped)->Func_61cfb0(pos) && ped->IsAlive() && !PedsInSameGroup(ped, field_14)) {
            if (ped->field_46c & 0x100) {
                if (ped->field_58c && ((CVehicle*)ped->field_58c)->Func_70bc60(ped) && ((CVehicle*)ped->field_58c)->m_driver)
                    return false;
            }
            if (ped->m_pedType == 6)
                ReportCrime(0x16, ped, (CPed*)FindPlayerPed(-1));
            return true;
        }
    }
    return false;
}

// 0x4bcc90
bool CEventVehicleOnFire::AffectsPed(void* p) {
    if (!field_14)
        return false;
    CPed* ped = (CPed*)p;
    CVehicle* veh = (CVehicle*)ped->field_58c;
    if (veh && (ped->field_46c & 0x100) && (void*)veh != (void*)field_14)
        return false;
    if (ped->IsPlayer() || !ped->IsAlive())
        return false;
    void* grp = FindPedGroupOf(ped);
    if (!grp || ((CPedGroup_4b3*)grp)->membership.Func_6120d0(ped)) {
        if (ped->field_46c & 0x100)
            return true;
    } else if (ped->field_46c & 0x100) {
        return false;
    }
    CEntity* a = (CEntity*)field_14;
    CVector* pa = a->m_matrix ? &a->m_matrix->pos : (CVector*)&a->m_placement;
    CVector* pb = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    CVector d;
    d.x = pb->x - pa->x;
    d.y = pb->y - pa->y;
    d.z = pb->z - pa->z;
    float d2 = d.x * d.x + d.y * d.y + d.z * d.z;
    if (d2 > g_8a2228)
        return false;
    return true;
}

// 0x4bcd90
void CEventVehicleDamage::ReportCriminalEvent(void* p) {
    CPed* ped = (CPed*)p;
    if (!IsCriminalEvent() || !field_18)
        return;
    bool police = Func_625400(ped->m_pedType);
    if (ped->m_pedType != 6)
        return;
    CEntity* e = (CEntity*)field_18;
    CVector* pos = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
    ((CWanted*)FindPlayerWanted(-1))->Func_57b520(8, pos, ped, police);
}

// 0x4bd090
bool CEventEditableResponse::Func_4bd090(void* p) {
    CPed* ped = (CPed*)p;
    if (ped->IsPlayer())
        return false;
    if (!ped->IsAlive())
        return false;
    if (!GetSourceEntity())
        return false;
    CVector* pos = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    if (Func_4ba280(0, pos) < g_8a1ff0)
        return false;
    return true;
}

// 0x4bd100
bool CEventDanger::Func_4bd100(void* p) {
    CPed* ped = (CPed*)p;
    if (ped->IsPlayer() || !field_14 || (void*)field_14 == ped)
        return false;
    CEvent* cur = ((CEventHandler*)((char*)INTEL(field_14) + 0x38))->Func_4c1cf0();
    if (!cur || !cur->GetSourceEntity())
        return false;
    CMatrix* m1 = *(CMatrix**)&((CEntity*)field_14)->m_matrix;
    CVector* a = m1 ? &m1->pos : (CVector*)((char*)field_14 + 4);
    CMatrix* m2 = (*(CMatrix**)&ped->m_matrix);
    CVector* b = m2 ? &m2->pos : (CVector*)((char*)ped + 4);
    float dx = b->x - a->x, dy = b->y - a->y, dz = b->z - a->z;
    float d2 = dz * dz + dy * dy + dx * dx;
    return d2 < g_8a2228;
}

// 0x4bd1e0
bool CEventDanger::Func_4bd1e0(void* p) {
    CPed* ped = (CPed*)p;
    if (!field_14 || (intptr_t)field_14 == ((intptr_t)ped->field_58c))
        return false;
    CMatrix* m1 = *(CMatrix**)&((CEntity*)field_14)->m_matrix;
    CVector* a = m1 ? &m1->pos : (CVector*)((char*)field_14 + 4);
    CMatrix* m2 = (*(CMatrix**)&ped->m_matrix);
    CVector* b = m2 ? &m2->pos : (CVector*)((char*)ped + 4);
    float dx = b->x - a->x, dy = b->y - a->y;
    float d2 = dy * dy + dx * dx + 0.0f;
    float r2 = field_18 * field_18;
    if (r2 >= d2)
        return ped->IsAlive();
    return false;
}

// 0x4bd280
bool CEventDanger::Func_4bd280(void* group) {
    if (!GetSourceEntity())
        return false;
    CEntity* e = (CEntity*)GetSourceEntity();
    if ((*((unsigned char*)e + 0x36) & 7) != 3)
        return false;
    void* leader = ((CMembership_4b3*)((char*)group + 8))->Func_6120b0();
    if (!leader)
        return false;
    CMatrix* m1 = *(CMatrix**)&((CEntity*)field_14)->m_matrix;
    CVector* a = m1 ? &m1->pos : (CVector*)((char*)field_14 + 4);
    CMatrix* m2 = *(CMatrix**)((char*)leader + 0x14);
    CVector* b = m2 ? &m2->pos : (CVector*)((char*)leader + 4);
    float dx = b->x - a->x, dy = b->y - a->y;
    float d2 = dy * dy + dx * dx + 0.0f;
    float r2 = field_18 * field_18;
    return r2 >= d2;
}

// 0x4bf730
CEvent* CEventVehicleCollision::Clone() { return new CEventVehicleCollision(field_c, field_10, field_14, field_18, field_24, field_30, 0); }

// 0x4bf930
CEvent* CEventDraggedOutCar::CloneEditable() { return new CEventDraggedOutCar(field_18, field_14, field_1c); }

// 0x4bfff0
CEvent* CEventSexyVehicle::Clone() { return new CEventSexyVehicle((CVehicle*)field_c); }

// 0x4c0220
CEvent* CEventVehicleToSteal::Clone() { return new CEventVehicleToSteal((CVehicle*)field_c); }

// 0x4c02a0
CEvent* CEventVehicleThreat::CloneEditable() { return new CEventVehicleThreat(field_14); }

// 0x4c0330
CEvent* CEventKnockOffBike::Clone() {
    return new CEventKnockOffBike(field_38, &field_c, &field_18, field_24, field_28, field_36, field_34, field_2c,
                                  field_30, field_35_b0, field_35_b1);
}

// 0x4c03d0
CEvent* CEventGunAimedAt::CloneEditable() { return new CEventGunAimedAt(field_14); }

// 0x4c0490
CEvent* CEventVehicleDied::Clone() { return new CEventVehicleDied(field_c); }

// 0x4c0a90
CEvent* CEventAreaCodes::Clone() { return new CEventAreaCodes(field_c); }

// 0x4c0b10
CEvent* CEventDanger::CloneEditable() { return new CEventDanger(field_14, field_18); }

// ??_G copies of dtors whose class lives in another unit: the dtor is redefined `inline` (COMDAT, no
// link clash with the real out-of-line one) so this TU emits the vtable and the deleting dtor with the body inlined.
inline CEventGunShotWhizzedBy::CEventGunShotWhizzedBy(CReferenced* e, const CVector& a, const CVector& b, bool c)
    : CEventGunShot(e, a, b, c) {}
inline CEventSeenPanickedPed::CEventSeenPanickedPed(CReferenced* ped) : field_14(ped) {
    if (field_14)
        field_14->AddReference(&field_14);
}
inline CEventAreaCodes::CEventAreaCodes(CPed* ped) : field_c(ped) {
    if (field_c)
        field_c->RegisterReference((void**)&field_c);
}
inline CEventPlayerCommandToGroup::CEventPlayerCommandToGroup(int cmd, CReferenced* target) : field_14(cmd), field_18(target) {
    if (field_18)
        field_18->AddReference(&field_18);
}
inline CEventDanger::CEventDanger(CReferenced* entity, float f) : field_14(entity) {
    if (field_14)
        field_14->AddReference(&field_14);
    field_18 = f;
}
inline CEventGunShotWhizzedBy::~CEventGunShotWhizzedBy() {}
inline CEventSeenPanickedPed::~CEventSeenPanickedPed() {
    if (field_14)
        field_14->RemoveReference(&field_14);
}
inline CEventAreaCodes::~CEventAreaCodes() {
    if (field_c)
        field_c->CleanUpOldReference((void**)&field_c);
}
inline CEventPlayerCommandToGroup::~CEventPlayerCommandToGroup() {
    if (field_18)
        field_18->RemoveReference(&field_18);
}
inline CEventDanger::~CEventDanger() {
    if (field_14)
        field_14->RemoveReference(&field_14);
}

// 0x4bf370 target: ??_GCEventGunShotWhizzedBy@@UAEPAXI@Z
// 0x4bf410 target: ??_GCEventSeenPanickedPed@@UAEPAXI@Z
// 0x4bf4b0 target: ??_GCEventAreaCodes@@UAEPAXI@Z
// 0x4bf550 target: ??_GCEventPlayerCommandToGroup@@UAEPAXI@Z
// 0x4bf5f0 target: ??_GCEventDanger@@UAEPAXI@Z
// references the inline ctor so the vtable and ??_G are emitted
CEvent* Emit_CEventPlayerCommandToGroup(CReferenced* target) { return new CEventPlayerCommandToGroupGather(target); }

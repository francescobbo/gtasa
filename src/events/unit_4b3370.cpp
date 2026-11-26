#include <math.h>
#include <stdlib.h>
// CEvent unit (units.txt row 0x4b3370-0x4b9905): the AI event classes (RTTI names).
// Trivial virtual overrides, ctors and dtors; slot names are placeholders (see include/Event.h).
#include "Event.h"
#include "EventEditableResponse.h"
#include "Referenced.h"
#include "Pool.h"
#include "events/EventClasses.h"
#include "events/EventHandler_4cd.h"
#include "Task.h"
#include "Matrix.h"
// placeholders for the ped / task-manager calls the events make (names from behaviour where noted)
struct CModelInfo_4b3 {
    char* Get2dEffect(int i); // 0x4cec80
};
extern CModelInfo_4b3* gModelInfos_4b3[20000]; // 0xb12818
int Func_4b36b0(); // 0x4b36b0
struct CPed_4b3 {
    bool Func_5fbea0(); // 0x5fbea0 (checked before a ped reacts: alive?)
    bool Func_5fb9a0(); // 0x5fb9a0
};
struct CTaskMgr_4b3 { // intelligence + 0x4
    CTask* GetActiveTask();              // 0x6ad8d0
    CTask* FindActiveTaskByType(int t);  // 0x6ad8f0
    CTask* Func_6adb90();                // 0x6adb90
};
struct CIntel_4b3 { // ped + 0x47c
    char pad_0[4];
    CTaskMgr_4b3 taskMgr; // +0x4
    CTask* Func_61d280(int type); // 0x61d280
    bool Func_61e020(void* ped);  // 0x61e020
    bool Func_61dfb0(void* ped);  // 0x61dfb0
};
struct CMembership_4b3 { // ped group + 0x8
    bool IsMember(void* ped); // 0x612120
    void* Func_6120b0();      // 0x6120b0 (the leader)
    bool Func_6120d0(void* ped); // 0x6120d0
    void* Func_6120c0(int i);    // 0x6120c0 follower i
};
struct CPedGroup_4b3 {
    char pad_0[8];
    CMembership_4b3 membership; // +0x8
    char pad_9[0x2d4 - 9];
};
extern CPedGroup_4b3 gPedGroups_4b3[8]; // 0xc96780
struct CEntity_4b3 {
    CMatrix* GetMatrix(); // 0x410120
    CVector* GetPosition(); // 0x404b30
};
struct CObj_ca21e0 {
    bool Func_635f30(void* ped); // 0x635f30
    void* Func_635f70(void* ped); // 0x635f70
    void Func_636750(const char* name, void* ped, int a, int time, int b, CVector* pos, int c, float r, int d, int e, int f); // 0x636750
};
extern CObj_ca21e0 gObj_ca21e0_4b3; // 0xca21e0
void* FindPedGroupOf_4b3(void* ped);          // 0x6139f0
bool PedsInSameGroup_4b3(void* a, void* b);   // 0x613ac0
char* FindPlayerPed_4b3(int i);               // 0x560ee0
char* FindPlayerWanted_4b3(int i);            // 0x560f00
float DotProduct_4b3(CVector* a, CVector* b); // 0x410150
bool Func_6399d0(CTask* t);                   // 0x6399d0
bool Func_60dae0(void* ped);                  // 0x60dae0
bool Func_62eac0(int model, void* pos);       // 0x62eac0
int Func_407320(int lo, int hi);              // 0x407320 random int in [lo, hi)
CVector* Func_5b3320_4b3(CVector* out, CMatrix* m, CVector* v); // 0x5b3320
extern const int g_8b764c; // 0x8b764c
#define INTEL(p) ((CIntel_4b3*)*(char**)((char*)(p) + 0x47c))
#define TASKMGR(p) (&INTEL(p)->taskMgr)
#define ALIVE(p) (((CPed_4b3*)(p))->Func_5fbea0())
extern float g_d0d074; // 0xd0d074
char Func_4c5610(CEvent*); // 0x4c5610
class CUnk_4ba135;
extern CUnk_4ba135* g_c018c4; // 0xc018c4
void Func_4b3a70(); // 0x4b3a70
void Func_4b3c00(); // 0x4b3c00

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
    int field_0; // +0x0
    PoolFlags* field_4; // +0x4
    char pad_8[0x20];
    int field_28; // +0x28
    int field_2c; // +0x2c
    float field_30; // +0x30
    float field_34; // +0x34
};

class CUnk_4b3370 { // placeholder: class unknown (row 0x4b3370)
public:
    CUnk_4b3370* Func_4b4bf0(int a0, float a1, int a2, int a3, char a4);
    float Func_4b3420();
    bool Func_4b5430(CUnk_4b3370* p0);
    int field_0; // +0x0
    float field_4; // +0x4
    int field_8; // +0x8
    int field_c; // +0xc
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
bool CEvent::TakesPriorityOver(CEvent* p0) { int r0 = p0->GetEventPriority(); return GetEventPriority() >= r0; }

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
bool CEvent::Vfunc5(void* p0) { return true; }

// 0x4b3750
bool CEvent::Vfunc6(void* p0) { return true; }

// 0x4b3760
bool CEvent::Vfunc15() { return false; }

// 0x4b3770 target: ??1CEvent@@UAE@XZ

// 0x4b3780
int CEvent::Vfunc14(void* p) {
    if (!field_8 && field_4 > Vfunc3())
        return 0;
    return 1;
}

struct CEntityRefs_4b3 {
    void CleanUpOldReference(void** ptr); // 0x568cf0
};
struct CEventDel_4b3 {
    virtual void DeletingDtor(unsigned flags);
};
extern char gPedEvents_b12728[8][0xc];      // 0xb12728
extern char gVehicleEvents_b12788[8][0x10]; // 0xb12788
extern unsigned gPedEventTime_4b3; // 0xc0fd74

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
            ((CEntityRefs_4b3*)*ped)->CleanUpOldReference(ped);
            *ped = 0;
        }
        CEventDel_4b3** ev = (CEventDel_4b3**)(gPedEvents_b12728[i] + 4);
        if (*ev)
            (*ev)->DeletingDtor(1);
        *ev = 0;
        *(int*)(gPedEvents_b12728[i] + 8) = -1;
    }
}

struct CEventGroup_4b3 {
    void Add(void* ev, int b); // 0x4b2b30
};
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
            ((CEventGroup_4b3*)(*(char**)((char*)*ped + 0x47c) + 0x68))->Add(*ev, 0);
            if (*ped) {
                ((CEntityRefs_4b3*)*ped)->CleanUpOldReference(ped);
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
            ((CEntityRefs_4b3*)*veh)->CleanUpOldReference(veh);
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
    if ((*(unsigned*)((char*)ped + 0x46c) & 0x100) && Vfunc13(ped) && field_c) {
        char* veh = *(char**)((char*)ped + 0x58c);
        char* leader = *(char**)(veh + 0x460);
        if (leader && leader != ped) {
            CEventEditableResponse* e = (CEventEditableResponse*)Clone();
            e->field_e = 200;
            e->field_c = false;
            ((CEventGroup_4b3*)(*(char**)(leader + 0x47c) + 0x68))->Add(e, 0);
            delete e;
        }
        for (int i = 0; i < *(unsigned char*)(veh + 0x488); i++) {
            char* m = ((char**)(veh + 0x464))[i];
            if (m && m != ped) {
                CEventEditableResponse* e = (CEventEditableResponse*)Clone();
                e->field_e = 200;
                e->field_c = false;
                ((CEventGroup_4b3*)(*(char**)(m + 0x47c) + 0x68))->Add(e, 0);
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
extern CIKChains_4b3 gIKChains_ca21e0_4b3; // 0xca21e0
extern const char gEventEditableName_8a4610[]; // 0x8a4610 (the look-at's debug name)
// the ped looks at the event's source entity for 2 s (at its head, bone 5, when that is a ped)
// 0x4b3db0
void CEventEditableResponse::Func_4b3db0(void* ped) {
    char* src = (char*)Vfunc10();
    if (!src)
        return;
    gIKChains_ca21e0_4b3.LookAt(gEventEditableName_8a4610, ped, src, 2000, (src[0x36] & 7) == 3 ? 5 : -1, 0, 1,
                                0.25f, 500, 3, 0);
}

// 0x4b3ec0
int CEventGunShot::GetEventType() { return 15; }

// 0x4b3ed0
int CEventGunShot::Vfunc3() { return 0; }

// 0x4b3ee0
void* CEventGunShot::Vfunc10() { return field_14; }

// 0x4b3f20
bool CEventGunShot::Vfunc15() { return true; }

// 0x4b3f30
int CEventGunShot::GetEventPriority() { return 35; }

// 0x4b3f40
CEventGunShot::~CEventGunShot() { if (field_14) field_14->RemoveReference(&field_14); }

// 0x4b4060
void CEventGunShot::Vfunc8(void* p) {}

// 0x4b4120
int CEventVehicleCollision::GetEventType() { return 1; }

// 0x4b4130
int CEventVehicleCollision::Vfunc3() { return 0; }

// 0x4b4140
int CEventVehicleCollision::GetEventPriority() { return 58; }

// 0x4b4150
CEventVehicleCollision::~CEventVehicleCollision() { if (field_14) field_14->RemoveReference(&field_14); }

// 0x4b41b0
bool CEventVehicleCollision::TakesPriorityOver(CEvent* other) { return true; }

// 0x4b4270
int CEventPedCollisionWithPed::GetEventType() { return 2; }

// 0x4b4280
int CEventPedCollisionWithPed::Vfunc3() { return 0; }

// 0x4b4290
int CEventPedCollisionWithPed::GetEventPriority() { return 60; }

// 0x4b42a0
CEventPedCollisionWithPed::~CEventPedCollisionWithPed() { if (field_14) field_14->RemoveReference(&field_14); }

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
bool CEventPedCollisionWithPed::Vfunc5(void* ped) {
    if (!ALIVE(ped) || *(int*)((char*)ped + 0xfc) || !field_14)
        return false;
    if ((*(unsigned*)((char*)ped + 0x46c) & 0x100) || (*(unsigned*)((char*)field_14 + 0x46c) & 0x100))
        return false;
    if (*(int*)((char*)INTEL(field_14) + 0x274) > g_8b764c)
        return false;
    if (INTEL(ped)->Func_61e020(field_14))
        return false;
    if (field_30 < 4) {
        void* g = FindPedGroupOf_4b3(field_14);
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
    if (TASKMGR(ped)->GetActiveTask() && TASKMGR(ped)->GetActiveTask()->GetTaskType() == 0x395
        && *(void**)((char*)TASKMGR(ped)->GetActiveTask() + 0xc) == field_14)
        return false;
    CTask* t = TASKMGR(ped)->FindActiveTaskByType(0x3e8);
    if (t && *(void**)((char*)t + 0x10) == field_14 && TASKMGR(ped)->FindActiveTaskByType(0x3fb))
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
int CEventObjectCollision::Vfunc3() { return 0; }

// 0x4b45c0
int CEventObjectCollision::GetEventPriority() { return 57; }

// 0x4b45d0
CEventObjectCollision::~CEventObjectCollision() { if (field_14) field_14->RemoveReference(&field_14); }

// 0x4b4630
bool CEventObjectCollision::Vfunc5(void* p) {
    CPed_4b3* ped = (CPed_4b3*)p;
    if (*(void**)((char*)ped + 0xfc))
        return false;
    if (!field_14)
        return false;
    if (((unsigned char*)field_14)[0x40] & 0x20)
        return false;
    return !ped->Func_5fb9a0() && ped->Func_5fbea0();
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
bool CEventVehicleThreat::Vfunc5(void* ped) {
    // Keep the original explicit normalization of the predicate.
    return ALIVE(ped) ? true : false;
}

// 0x4b8760
bool CEventHealthLow::Vfunc5(void* ped) {
    // Keep the original explicit normalization of the predicate.
    return ALIVE(ped) ? true : false;
}

// 0x4b8780
bool CEventHealthReallyLow::Vfunc5(void* ped) {
    // Keep the original explicit normalization of the predicate.
    return ALIVE(ped) ? true : false;
}

// 0x4b87a0
bool CEventLowAngerAtPlayer::Vfunc5(void* ped) {
    // Keep the original explicit normalization of the predicate.
    return ALIVE(ped) ? true : false;
}

// 0x4b87c0
bool CEventHighAngerAtPlayer::Vfunc5(void* ped) {
    // Keep the original explicit normalization of the predicate.
    return ALIVE(ped) ? true : false;
}

// 0x4b95e0
void* CEventGotKnockedOverByCar::Vfunc10() {
    return field_14 ? *(void**)((char*)field_14 + 0x460) : 0;
}

// 0x4bf830
CEvent* CEventObjectCollision::Clone() {
    return new CEventObjectCollision(field_c, field_10, field_14, &field_18, &field_24, field_e);
}

// 0x4b47a0
int CEventBuildingCollision::GetEventType() { return 6; }

// 0x4b47b0
int CEventBuildingCollision::Vfunc3() { return 0; }

// 0x4b47c0
bool CEventBuildingCollision::Vfunc15() { return true; }

// 0x4b47d0
int CEventBuildingCollision::GetEventPriority() { return 59; }

// 0x4b47e0
CEventBuildingCollision::~CEventBuildingCollision() { if (field_14) field_14->RemoveReference(&field_14); }

// 0x4b4700
CEventBuildingCollision::CEventBuildingCollision(short piece, float impulse, CReferenced* building, float* a, float* b,
                                                 short mode) {
    *(short*)(pad_c + 0) = piece;
    *(short*)(pad_c + 2) = mode;
    *(float*)(pad_c + 4) = impulse;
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

extern float gBuildingCollisionNormalLimit_8b7608; // 0x8b7608
extern double gBuildingCollisionFacingLimit_8a4798; // 0x8a4798

// 0x4b4870
bool CEventBuildingCollision::Vfunc5(void* p) {
    CPed_4b3* ped = (CPed_4b3*)p;
    char* bytes = (char*)p;
    if (ped->Func_5fb9a0() || !ped->Func_5fbea0() || *(short*)(pad_c + 2) == 1)
        return false;
    if (!(field_18[2] <= gBuildingCollisionNormalLimit_8b7608) &&
        !(*(unsigned*)((char*)field_14 + 0x1c) & 0x400000))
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
    return new CEventBuildingCollision(*(short*)pad_c, *(float*)(pad_c + 4),
                                       field_14, field_18, field_24, *(short*)(pad_c + 2));
}
typedef char CEventBuildingCollision_size_check[sizeof(CEventBuildingCollision) == 0x30 ? 1 : -1];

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
int CEventDraggedOutCar::Vfunc3() { return 0; }

// 0x4b4af0
void* CEventDraggedOutCar::Vfunc10() { return field_14; }

// 0x4b4b00
float CEventDraggedOutCar::Vfunc12() { return 100.0f; }

// 0x4b4b10
int CEventDraggedOutCar::GetEventPriority() { return 40; }

// 0x4b4b20
CEventDraggedOutCar::~CEventDraggedOutCar() { if (field_18) field_18->RemoveReference(&field_18); if (field_14) field_14->RemoveReference(&field_14); }

// 0x4b4bf0
CUnk_4b3370* CUnk_4b3370::Func_4b4bf0(int a0, float a1, int a2, int a3, char a4) { field_4 = a1; field_0 = a0; field_8 = a3; field_c = a2; field_10 = a4; return this; }

// 0x4b4c20
void Func_4b4c20() {}

// 0x4b5140
int CEventDamage::GetEventType() { return 9; }

// 0x4b5150
int CEventDamage::Vfunc3() { return 0; }

// 0x4b5160
float CEventDamage::Vfunc12() { return 55.0f; }

// 0x4b5170
bool CEventDamage::Vfunc15() { return true; }

// 0x4b5180
int CEventDamage::GetEventPriority() { return 65; }

// 0x4b5190
CEventDamage::~CEventDamage() { if (field_14) field_14->RemoveReference(&field_14); }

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
int CEventDeath::Vfunc3() { return 0; }

// 0x4b5670
int CEventDeath::GetEventPriority() { return 73; }

// 0x4b5680 target: ??0CEventDeath@@QAE@_NH@Z
CEventDeath::CEventDeath(bool b, int n) : field_c(b), field_10(n) {}

// 0x4b56b0
bool CEventDeath::Vfunc5(void* p) { return true; }

// 0x4b56c0
CEventDeath::~CEventDeath() {}

// 0x4b5750
int CEventDeadPed::GetEventType() { return 11; }

// 0x4b5760
int CEventDeadPed::Vfunc3() { return 0; }

// 0x4b5770
void* CEventDeadPed::Vfunc10() { return field_14; }

// 0x4b5780
float CEventDeadPed::Vfunc12() { return 60.0f; }

// 0x4b5790
int CEventDeadPed::GetEventPriority() { return 15; }

// 0x4b57a0
CEventDeadPed::~CEventDeadPed() { if (field_14) field_14->RemoveReference(&field_14); }

// 0x4b5800
CEventGroupEvent::CEventGroupEvent(CReferenced* ped, COwned* ev) : field_c(ped), field_10(ev) {
    if (field_c)
        field_c->AddReference(&field_c);
}

// 0x4b5860
int CEventGroupEvent::GetEventType() { return 47; }

// 0x4b5870
int CEventGroupEvent::Vfunc3() { return 0; }

// 0x4b5880
float CEventGroupEvent::Vfunc12() { return 100.0f; }

// 0x4b5890
int CEventGroupEvent::GetEventPriority() { return 41; }

// 0x4b58a0
CEventGroupEvent::~CEventGroupEvent() { if (field_c) field_c->RemoveReference(&field_c); delete field_10; }

// 0x4b5900
bool CEventGroupEvent::Vfunc5(void* p) { return false; }

// 0x4b5910
bool CEventGroupEvent::Vfunc6(void* group) {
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
int CEventPotentialGetRunOver::Vfunc3() { return 0; }

// 0x4b5a60
void* CEventPotentialGetRunOver::Vfunc10() {
    return field_14 ? *(void**)((char*)field_14 + 0x460) : 0;
}

// 0x4b5a80
float CEventPotentialGetRunOver::Vfunc12() { return 100.0f; }

// 0x4b5a90
int CEventPotentialGetRunOver::GetEventPriority() { return 51; }

// 0x4b5aa0
CEventPotentialGetRunOver::~CEventPotentialGetRunOver() { if (field_14) field_14->RemoveReference(&field_14); }

// 0x4b5b00
bool CEventPotentialGetRunOver::Vfunc5(void* ped) {
    if (!ALIVE(ped))
        return false;
    if (*(void**)((char*)ped + 0xfc))
        return false;
    if (*(unsigned*)((char*)ped + 0x46c) & 0x100)
        return false;
    if (!field_14)
        return false;
    // The ternary keeps MSVC from clearing ECX before the comparison.
    return *(int*)((char*)field_14 + 0x590) == 5 ? false : true;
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
int CEventPotentialWalkIntoVehicle::Vfunc3() { return 0; }

// 0x4b5bf0
int CEventPotentialWalkIntoVehicle::GetEventPriority() { return 29; }

// 0x4b5c00
CEventPotentialWalkIntoVehicle::~CEventPotentialWalkIntoVehicle() { if (field_14) field_14->RemoveReference(&field_14); }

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
int CEventPotentialWalkIntoObject::Vfunc3() { return 0; }

// 0x4b5eb0
int CEventPotentialWalkIntoObject::GetEventPriority() { return 27; }

// 0x4b5ec0
CEventPotentialWalkIntoObject::~CEventPotentialWalkIntoObject() { if (field_14) field_14->RemoveReference(&field_14); }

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
int CEventPotentialWalkIntoPed::Vfunc3() { return 0; }

// 0x4b5fd0
void* CEventPotentialWalkIntoPed::Vfunc10() { return field_20; }

// 0x4b5fe0
int CEventPotentialWalkIntoPed::GetEventPriority() { return 28; }

// 0x4b5ff0
CEventPotentialWalkIntoPed::~CEventPotentialWalkIntoPed() { if (field_20) field_20->RemoveReference(&field_20); }

// 0x4b6050
bool CEventPotentialWalkIntoPed::Vfunc5(void* ped) {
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
    if (t && *(CReferenced**)((char*)t + 0xc) == field_20)
        return false;
    t = INTEL(ped)->Func_61d280(0x3e8);
    if (t && *(CReferenced**)((char*)t + 0x10) == field_20)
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

// 0x4b6250
int CEventVehicleHitAndRun::GetEventType() { return 14; }

// 0x4b6260
int CEventVehicleHitAndRun::Vfunc3() { return 0; }

// 0x4b6290
float CEventVehicleHitAndRun::Vfunc12() { return 100.0f; }

// 0x4b62a0
int CEventVehicleHitAndRun::GetEventPriority() { return 14; }

// 0x4b62b0
CEventVehicleHitAndRun::~CEventVehicleHitAndRun() { if (field_10) field_10->RemoveReference(&field_10); if (field_c) field_c->RemoveReference(&field_c); }

// 0x4b6320
CEventPedEnteredMyVehicle::CEventPedEnteredMyVehicle(CReferenced* ped, CReferenced* veh, int seat)
    : field_14(ped), field_18(veh), field_1c(seat) {
    field_14->AddReference(&field_14); // sic: no null checks
    field_18->AddReference(&field_18);
}

// 0x4b63a0
int CEventPedEnteredMyVehicle::GetEventType() { return 17; }

// 0x4b63b0
int CEventPedEnteredMyVehicle::Vfunc3() { return 0; }

// 0x4b63c0
void* CEventPedEnteredMyVehicle::Vfunc10() { return field_14; }

// 0x4b63d0
float CEventPedEnteredMyVehicle::Vfunc12() { return 60.0f; }

// 0x4b63e0
int CEventPedEnteredMyVehicle::GetEventPriority() { return 39; }

// 0x4b63f0
CEventPedEnteredMyVehicle::~CEventPedEnteredMyVehicle() { if (field_14) field_14->RemoveReference(&field_14); if (field_18) field_18->RemoveReference(&field_18); }

// 0x4b64b0
CEventRevived::CEventRevived() {}

// 0x4b64d0
int CEventRevived::GetEventType() { return 18; }

// 0x4b64e0
int CEventRevived::Vfunc3() { return 0; }

// 0x4b64f0
int CEventRevived::GetEventPriority() { return 74; }

// 0x4b6500
CEventRevived::~CEventRevived() {}

// 0x4b65a0
int CEventChatPartner::GetEventType() { return 19; }

// 0x4b65b0
int CEventChatPartner::Vfunc3() { return 0; }

// 0x4b65c0
int CEventChatPartner::GetEventPriority() { return 5; }

// 0x4b65d0
CEventChatPartner::~CEventChatPartner() { if (field_10) field_10->RemoveReference(&field_10); }

// 0x4b6630
bool CEventChatPartner::Vfunc5(void* ped) {
    if (static_cast<CPed_4b3*>(ped)->Func_5fbea0() && field_10)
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
int CEventSexyPed::Vfunc3() { return 0; }

// 0x4b66f0
void* CEventSexyPed::Vfunc10() { return field_14; }

// 0x4b6700
int CEventSexyPed::GetEventPriority() { return 4; }

// 0x4b6710
CEventSexyPed::~CEventSexyPed() { if (field_14) field_14->RemoveReference(&field_14); }

static CTask* FindMatchingPedTask_4b67(void* ped) {
    CTask* t = INTEL(ped)->taskMgr.FindActiveTaskByType(0x4b2);
    if (!t)
        t = INTEL(ped)->taskMgr.FindActiveTaskByType(0x4bf);
    if (!t)
        t = INTEL(ped)->taskMgr.FindActiveTaskByType(0x4b3);
    return t;
}

// 0x4b6770
bool CEventSexyPed::Vfunc5(void* ped) {
    if (!((CPed_4b3*)ped)->Func_5fbea0() || !field_14 || !((CPed_4b3*)field_14)->Func_5fbea0())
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
int CEventSexyVehicle::Vfunc3() { return 0; }

// 0x4b6900
int CEventSexyVehicle::GetEventPriority() { return 3; }

// 0x4b6910
CEventSexyVehicle::~CEventSexyVehicle() { if (field_c) field_c->RemoveReference(&field_c); }

// 0x4b69a0
CEventPedToChase::CEventPedToChase(CReferenced* ped) : field_c(ped) {
    if (field_c)
        field_c->AddReference(&field_c);
}

// 0x4b6a00
int CEventPedToChase::GetEventType() { return 25; }

// 0x4b6a10
int CEventPedToChase::Vfunc3() { return 0; }

// 0x4b6a20
int CEventPedToChase::GetEventPriority() { return 1; }

// 0x4b6a30
CEventPedToChase::~CEventPedToChase() { if (field_c) field_c->RemoveReference(&field_c); }

// 0x4b6a90
bool CEventPedToChase::Vfunc5(void* ped) {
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
int CEventPedToFlee::Vfunc3() { return 0; }

// 0x4b6b30
int CEventPedToFlee::GetEventPriority() { return 2; }

// 0x4b6b40
CEventPedToFlee::~CEventPedToFlee() { if (field_c) field_c->RemoveReference(&field_c); }

// 0x4b6ba0
bool CEventPedToFlee::Vfunc5(void* ped) {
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
int CEventAttractor::Vfunc3() { return 0; }

// 0x4b6c60
int CEventAttractor::GetEventPriority() { return 0; }

// 0x4b6c70
CEventAttractor::~CEventAttractor() { if (field_18) field_18->RemoveReference(&field_18); }

// is the 2d effect one of the model's (model id at entity +0x22) effects of type 3?
// 0x4b6cd0
bool Func_4b6cd0(CReferenced* entity, char* effect) {
    char* mi = (char*)gModelInfos_4b3[*(short*)((char*)entity + 0x22)];
    for (int i = 0; i < *(unsigned char*)(mi + 0xd); i++) {
        char* e = ((CModelInfo_4b3*)mi)->Get2dEffect(i);
        if (effect[0xc] == 3 && effect == e)
            return true;
    }
    return false;
}

// 0x4b6d20
bool CEventAttractor::Vfunc5(void* ped) {
    if (!ALIVE(ped))
        return false;
    if (GetEventType() == 27 && !field_18)
        return false;
    if (GetEventType() == 27 && !Func_4b6cd0(field_18, field_14))
        return false;
    if (INTEL(ped)->Func_61d280(0x4bf))
        return false;
    if (*(int*)((char*)ped + 0x598) == 6 && GetEventType() == 27) {
        if (*(int*)(FindPlayerWanted_4b3(-1) + 0x2c))
            return false;
        if (field_14[0x34] != 5 || !Func_62eac0(*(short*)((char*)ped + 0x22), field_14 + 0x38))
            return false;
    }
    CTask* t = TASKMGR(ped)->GetActiveTask();
    if (t && !field_1c && t->GetTaskType() == 0xe9)
        return false;
    if (field_14[0x34] == 4 && !(char)Func_4b36b0()) // (char): the original tests al only
        return false;
    if (field_1c)
        return true;
    if (Func_407320(0, 100) >= *(unsigned char*)(field_14 + 0x35))
        return false;
    if (Func_407320(0, 100) >= *(unsigned char*)(field_14 + 0x36))
        return true;
    if (!gObj_ca21e0_4b3.Func_635f30(ped)) {
        int time = Func_407320(2000, 4000);
        CVector pos;
        Func_5b3320_4b3(&pos, ((CEntity_4b3*)field_18)->GetMatrix(), (CVector*)field_14);
        gObj_ca21e0_4b3.Func_636750("CEventAttractor", ped, 0, time, -1, &pos, 0, 0.25f, 500, 3, 0);
    }
    return false;
}

// 0x4b6f40
int CEventVehicleToSteal::GetEventType() { return 28; }

// 0x4b6f50
int CEventVehicleToSteal::Vfunc3() { return 0; }

// 0x4b6f60
int CEventVehicleToSteal::GetEventPriority() { return 7; }

// 0x4b6f70
CEventVehicleToSteal::~CEventVehicleToSteal() { if (field_c) field_c->RemoveReference(&field_c); }

// 0x4b7090
CEventAcquaintancePed::CEventAcquaintancePed(CReferenced* ped) : field_14(ped) {
    if (field_14)
        field_14->AddReference(&field_14);
}

// 0x4b7100
CEventAcquaintancePed::~CEventAcquaintancePed() { if (field_14) field_14->RemoveReference(&field_14); }

// 0x4b7160
bool CEventAcquaintancePed::TakesPriorityOver(CEvent* other) {
    int otherType = other->GetEventType();
    if (otherType != GetEventType()) {
        int otherPriority = other->GetEventPriority();
        return otherPriority <= GetEventPriority();
    }
    bool mineIsPlayer = field_14 && ((CPed_4b3*)field_14)->Func_5fb9a0();
    CReferenced* otherPed = ((CEventAcquaintancePed*)other)->field_14;
    bool theirsIsPlayer = otherPed && ((CPed_4b3*)otherPed)->Func_5fb9a0();
    return mineIsPlayer && !theirsIsPlayer;
}

// 0x4b71e0
bool CEventAcquaintancePed::Vfunc6(void* group) {
    if (!field_14)
        return false;
    CMembership_4b3* m = (CMembership_4b3*)((char*)group + 8);
    if (m->IsMember(field_14))
        return false;
    if ((GetEventType() == 0x27 || GetEventType() == 0x26) && field_14 == *(CReferenced**)group)
        return false;
    if (GetEventType() == 0x27 || GetEventType() == 0x26) {
        if (m->Func_6120b0() && ((CPed_4b3*)m->Func_6120b0())->Func_5fb9a0())
            return false;
        int idx = *(int*)(*(char**)(FindPlayerPed_4b3(-1) + 0x480) + 0x38);
        if (gPedGroups_4b3[idx].membership.IsMember(field_14))
            return false;
    }
    return true;
}

// 0x4b72b0
bool CEventAcquaintancePed::Vfunc5(void* ped) {
    if (!field_14)
        return false;
    if (*(int*)((char*)ped + 0x730) || !ALIVE(ped) || !ALIVE(field_14))
        return false;
    return !PedsInSameGroup_4b3(ped, field_14);
}

// 0x4b7410
bool CEventSeenCop::Vfunc5(void* ped) {
    if (!field_14)
        return false;
    if (*(int*)((char*)ped + 0x730))
        return false;
    if (!ALIVE(ped))
        return false;
    if (!ALIVE(field_14))
        return false;
    // The ternary keeps MSVC from clearing ECX before the final test.
    return PedsInSameGroup_4b3(ped, field_14) ? false : true;
}

// 0x4b74e0
int CEventVehicleThreat::GetEventType() { return 30; }

// 0x4b74f0
int CEventVehicleThreat::Vfunc3() { return 0; }

// 0x4b7500
int CEventVehicleThreat::GetEventPriority() { return 19; }

// 0x4b7510
CEventVehicleThreat::~CEventVehicleThreat() { if (field_14) field_14->RemoveReference(&field_14); }

// 0x4b75c0
int CEventKnockOffBike::GetEventType() { return 8; }

// 0x4b75d0
int CEventKnockOffBike::Vfunc3() { return 0; }

// 0x4b75e0
float CEventKnockOffBike::Vfunc12() { return 60.0f; }

// 0x4b75f0
int CEventKnockOffBike::GetEventPriority() { return 70; }

// 0x4b7600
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
CEventKnockOffBike::~CEventKnockOffBike() { if (field_38) field_38->RemoveReference(&field_38); if (field_30) field_30->RemoveReference(&field_30); }

// 0x4b7f50
bool CEventKnockOffBike::Vfunc7() { return true; }

// 0x4b7fd0
int CEventGunAimedAt::GetEventType() { return 31; }

// 0x4b7fe0
int CEventGunAimedAt::Vfunc3() { return 0; }

// 0x4b7ff0
void* CEventGunAimedAt::Vfunc10() { return field_14; }

// 0x4b8000
int CEventGunAimedAt::GetEventPriority() { return 50; }

// 0x4b8010
CEventGunAimedAt::~CEventGunAimedAt() { if (field_14) field_14->RemoveReference(&field_14); }

// 0x4b82d0
CEventScriptCommand::CEventScriptCommand(int a, CTask* task, bool b) : field_c(a), field_10((COwned*)task), field_14(b) {}

// 0x4b8300
int CEventScriptCommand::GetEventType() { return 32; }

// 0x4b8310
int CEventScriptCommand::Vfunc3() { return 0; }

// 0x4b8370
CTask* CEventScriptCommand::Vfunc16() {
    CTask* t = 0;
    if (field_10)
        t = ((CTask*)field_10)->Clone();
    return t;
}

struct CScriptCommandPed_4b8 {
    int Func_5fbea0(); // 0x5fbea0
};

// 0x4b8390
int CEventScriptCommand::Vfunc14(void* ped) {
    if (ped)
        return static_cast<CScriptCommandPed_4b8*>(ped)->Func_5fbea0();
    if (!field_8 && field_4 > Vfunc3())
        return 0;
    return 1;
}

// 0x4b83d0
bool CEventScriptCommand::Vfunc5(void* ped) {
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
        if (t->GetTaskType() == 0xd4 || t->GetTaskType() == 0x518 || t->GetTaskType() == 0x640
            || t->GetTaskType() == 0xd9)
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
bool CEventInAir::Vfunc5(void* ped) {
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
int CEventInAir::Vfunc3() { return 0; }

// 0x4b85e0
int CEventInAir::GetEventPriority() { return 61; }

// 0x4b85f0
CEventInAir::~CEventInAir() {}

// 0x4b8660
int CEventVehicleDied::GetEventType() { return 35; }

// 0x4b8670
int CEventVehicleDied::Vfunc3() { return 0; }

// 0x4b8680
int CEventVehicleDied::GetEventPriority() { return 72; }

// 0x4b8690
CEventVehicleDied::~CEventVehicleDied() { if (field_c) field_c->RemoveReference(&field_c); }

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
int CEventVehicleOnFire::Vfunc3() { return 0; }

// 0x4b8a60
float CEventVehicleOnFire::Vfunc12() { return 60.0f; }

// 0x4b8a70
int CEventVehicleOnFire::GetEventPriority() { return 54; }

// 0x4b8a80
CEventVehicleOnFire::~CEventVehicleOnFire() { if (field_14) field_14->RemoveReference(&field_14); }

// 0x4b8ba0
CEventHitByWaterCannon::CEventHitByWaterCannon(const Vec3& a, const Vec3& b) : field_c(a), field_18(b) {}

// 0x4b8be0
int CEventHitByWaterCannon::GetEventType() { return 64; }

// 0x4b8bf0
int CEventHitByWaterCannon::Vfunc3() { return 0; }

// 0x4b8c00
float CEventHitByWaterCannon::Vfunc12() { return 55.0f; }

// 0x4b8c10
int CEventHitByWaterCannon::GetEventPriority() { return 64; }

// 0x4b8c20
CEventHitByWaterCannon::~CEventHitByWaterCannon() {}

// 0x4b8c80
CEventInWater::CEventInWater(float f) : field_c(f) {}

// 0x4b8ca0
int CEventInWater::GetEventType() { return 66; }

// 0x4b8cb0
int CEventInWater::Vfunc3() { return 0; }

// 0x4b8cc0
int CEventInWater::GetEventPriority() { return 62; }

// 0x4b8cd0
CEventInWater::~CEventInWater() {}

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
int CEventStuckInAir::Vfunc3() { return 0; }

// 0x4b8e30
bool CEventStuckInAir::Vfunc15() { return true; }

// 0x4b8e40
CEventStuckInAir::~CEventStuckInAir() { if (field_c) field_c->RemoveReference(&field_c); }

// 0x4b8ea0
bool CEventStuckInAir::Vfunc5(void* ped) {
    if (((unsigned char*)ped)[0x46c] & 1)
        return false;
    // The ternary keeps the zero as an immediate in the original comparison.
    return *(short*)((char*)INTEL(ped) + 0x272) == 0 ? false : true;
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
        if (intel->handler.GetCurrentEventType() != 93 && *(int*)((char*)INTEL(field_c) + 0x70) > 1)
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
int CEventCopCarBeingStolen::Vfunc3() { return 0; }

// 0x4b9100
int CEventCopCarBeingStolen::GetEventPriority() { return 38; }

// 0x4b9110
CEventCopCarBeingStolen::~CEventCopCarBeingStolen() { if (field_c) field_c->RemoveReference(&field_c); if (field_10) field_10->RemoveReference(&field_10); }

// 0x4b9180
bool CEventCopCarBeingStolen::Vfunc5(void* ped) {
    if (!field_c || !field_10 || !((CPed_4b3*)field_c)->Func_5fbea0() ||
        !((CPed_4b3*)ped)->Func_5fbea0())
        return false;
    char* p = (char*)ped;
    return *(int*)(p + 0x598) == 6 && *(CReferenced**)(p + 0x58c) == field_10 &&
           (*(unsigned*)(p + 0x46c) & 0x100) != 0;
}

// 0x4b9280
int CEventVehicleDamage::Vfunc3() { return 0; }

// 0x4b9290
float CEventVehicleDamage::Vfunc12() { return 55.0f; }

// 0x4b92a0
int CEventVehicleDamage::GetEventPriority() { return 49; }

// 0x4b92b0
CEventVehicleDamage::~CEventVehicleDamage() { if (field_14) field_14->RemoveReference(&field_14); if (field_18) field_18->RemoveReference(&field_18); }

// 0x4b9440
int CEventSpecial::GetEventType() { return 42; }

// 0x4b9450
int CEventSpecial::Vfunc3() { return 0; }

// 0x4b9460
bool CEventSpecial::Vfunc5(void* p) { return true; }

// 0x4b9470
int CEventSpecial::GetEventPriority() { return 52; }

// 0x4b9500
int CEventGotKnockedOverByCar::GetEventType() { return 43; }

// 0x4b9510
int CEventGotKnockedOverByCar::Vfunc3() { return 0; }

// 0x4b9520
float CEventGotKnockedOverByCar::Vfunc12() { return 55.0f; }

// 0x4b9530
int CEventGotKnockedOverByCar::GetEventPriority() { return 37; }

// 0x4b9540
CEventGotKnockedOverByCar::~CEventGotKnockedOverByCar() { if (field_14) field_14->RemoveReference(&field_14); }

// 0x4b9660
int CEventCarUpsideDown::GetEventType() { return 45; }

// 0x4b9670
int CEventCarUpsideDown::Vfunc3() { return 0; }

// 0x4b9680
int CEventCarUpsideDown::GetEventPriority() { return 18; }

// 0x4b9690
CEventCarUpsideDown::~CEventCarUpsideDown() { if (field_c) field_c->AddReference(&field_c); } // sic: adds a reference instead of removing it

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
int CEventPotentialWalkIntoFire::Vfunc3() { return 0; }

// 0x4b9820
int CEventPotentialWalkIntoFire::GetEventPriority() { return 31; }

// 0x4b9830
CEventPotentialWalkIntoFire::~CEventPotentialWalkIntoFire() {}

// 0x4b9840
CEventFireNearby::CEventFireNearby(const Vec3& v) : field_14(v) {}

// 0x4b9880
int CEventFireNearby::GetEventType() { return 59; }

// 0x4b9890
int CEventFireNearby::Vfunc3() { return 0; }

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
    if (entity && Vfunc10() != entity)
        return 0.0f;
    if (Vfunc12() == 0.0f)
        return 0.0f;
    float dist = 1000.0f;
    if (GetEventType() == 62) {
        CVector* p = &((CEventSoundQuiet*)this)->field_20;
        CVector d = { pos->x - p->x, pos->y - p->y, pos->z - p->z };
        dist = sqrtf(d.y * d.y + d.x * d.x + d.z * d.z);
        if (!(1.0f <= dist))
            dist = 1.0f;
    } else if (Vfunc10()) {
        char* e = (char*)Vfunc10();
        CMatrix* m = *(CMatrix**)(e + 0x14);
        CVector* p = m ? &m->pos : (CVector*)(e + 4);
        CVector d = { pos->x - p->x, pos->y - p->y, pos->z - p->z };
        dist = sqrtf(d.y * d.y + d.x * d.x + d.z * d.z);
        if (!(1.0f <= dist))
            dist = 1.0f;
    }
    double dd = dist;
    float level = Vfunc12();
    return level - log10f((float)(dd * dd)) * 10.0 - dist / 100.0;
}

// 0x4ba430
void Func_4ba430() { Func_4b3a70(); }

// 0x4ba560
void Func_4ba560() { Func_4b3c00(); }

struct CPedAcquaintances_4ba {
    int GetAcquaintances(int kind); // 0x625320
};
int GetEventPedTypeBit_4ba(int type); // 0x6251d0

// 0x4ba6b0
bool CEventEditableResponse::Func_4ba6b0(void* ped) {
    if (!field_c)
        return false;
    char* intelligence = (char*)INTEL(ped);
    float radius = *(float*)(intelligence + 0xc8);
    int limit = *(int*)(intelligence + 0xc4);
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
            char* playerData = *(char**)(FindPlayerPed_4b3(0) + 0x480);
            char* wanted = playerData ? *(char**)playerData : 0;
            if (*(int*)(wanted + 0x2c))
                continue;
        } else if (((CPed_4b3*)ped)->Func_5fb9a0()) {
            int otherAcquaintances = ((CPedAcquaintances_4ba*)(other + 0x4e0))->GetAcquaintances(0);
            if (!(GetEventPedTypeBit_4ba(*(int*)((char*)ped + 0x598)) & otherAcquaintances))
                continue;
        } else if (!(GetEventPedTypeBit_4ba(*(int*)(other + 0x598)) & acquaintances)) {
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
struct CEventHandler_4b3 { CEvent* Func_4c1cf0(); }; // 0x4c1cf0 (intelligence + 0x38)
struct CPedGroupIntel_4b3 { int AddEvent(CEvent* e); }; // 0x612ef0
int GetPedGroupIndex_4b3(void* g); // 0x613a50
extern char gPedGroupActive_4b3[8]; // 0xc96768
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
            char* g = (char*)FindPedGroupOf_4b3(*ped);
            if (g) {
                int idx = GetPedGroupIndex_4b3(g);
                if (idx >= 0 && gPedGroupActive_4b3[idx]) {
                    CEventGroupEvent ge(*ped, (COwned*)(*ev)->Clone());
                    ((CPedGroupIntel_4b3*)(g + 0x30))->AddEvent(&ge);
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
    struct CBox_4ba { CVector min, max; };
    CVector size;
    CBox_4ba box = **(CBox_4ba**)(gModelInfos_4ba[*(short*)((char*)building + 0x22)] + 0x14);
    size.x = box.max.x - box.min.x;
    size.y = box.max.y - box.min.y;
    size.z = box.max.z - box.min.z;
    bool r = false;
    float sx = fabsf(size.x);
    float sy = fabsf(size.y);
    if (size.z < 2.0f && (sx < 6.0f || sy < 6.0f))
        r = true;
    else if (sx < 6.0f && sy < 6.0f)
        r = true;
    return r;
}

// 0x4bc4e0
bool CEventPotentialWalkIntoObject::Vfunc5(void* ped) {
    char* object = (char*)field_14;
    if (((CPed_4b3*)ped)->Func_5fb9a0() || !((CPed_4b3*)ped)->Func_5fbea0() || !object ||
        moveState == 1 || *(void**)((char*)ped + 0xfc) || *(void**)(object + 0xfc) == ped ||
        (object[0x40] & 0x20))
        return false;
    float* bounds = *(float**)((char*)gModelInfos_4b3[*(short*)(object + 0x22)] + 0x14);
    if (!(0.01 <= bounds[3] - bounds[0] && 0.01 <= bounds[4] - bounds[1] &&
          0.01 <= bounds[5] - bounds[2]))
        return false;
    CTask* task = INTEL(ped)->taskMgr.GetActiveTask();
    if (!task)
        return true;
    char* taskData = (char*)task;
    if (task->GetTaskType() == 0x3ab && *(CReferenced**)(taskData + 0xc) == field_14)
        return false;
    return task->GetTaskType() != 0x1fe || *(CReferenced**)(taskData + 0x1c) != field_14;
}

// 0x4bcf60
bool CEventSoundQuiet::Vfunc5(void* ped) {
    if (((CPed_4b3*)ped)->Func_5fb9a0() || !ALIVE(ped) || !Vfunc10())
        return false;
    CMatrix* m = *(CMatrix**)((char*)ped + 0x14);
    float level = Func_4ba280(0, m ? &m->pos : (CVector*)((char*)ped + 4));
    if (level < 30.0)
        return false;
    CEventSoundQuiet* cur = (CEventSoundQuiet*)((CEventHandler_4b3*)((char*)INTEL(ped) + 0x38))->Func_4c1cf0();
    if (cur && cur->GetEventType() == 62 && cur->Vfunc10() == Vfunc10()) {
        CVector d = { field_20.x - cur->field_20.x, field_20.y - cur->field_20.y, field_20.z - cur->field_20.z };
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

// 0x4bd3d0
void* Func_4bd3d0(int /*size*/) { return g_c018c4->Func_4bd340(); } // event operator new (pool)

// event operator delete (the slot back to the pool), out of line
// 0x4bd3e0
void Func_4bd3e0(void* p) { g_eventPool->Delete((CEventPoolSlot*)p); }

// 0x4bd420 target: ??_GCEventEditableResponse@@UAEPAXI@Z

struct CDecisionMakers_4b3 {
    void Func_6233e0(void* ped, int type, int rel, bool inVehicle, int t0, int t1, int t2, int t3, int a, short* out1, short* out2); // 0x6233e0
    short Func_6234f0(void* group, int type, int rel, bool inVehicle, int t0, int t1, int t2, int t3); // 0x6234f0
};
CDecisionMakers_4b3* GetDecisionMakers_4b3(); // 0x46d320 (creates the 0xf1c0-byte object at 0xc97e78 on first use)
int Func_4c0da0(CEvent* e, void* ped); // 0x4c0da0
#define IN_VEHICLE(p) ((*(unsigned*)((char*)(p) + 0x46c) >> 8) & 1)
// 0x4bd470
void CEventEditableResponse::Func_4bd470(void* ped, int a) {
    if (field_e != 200)
        return;
    int type = GetEventType();
    int rel = Func_4c0da0(this, ped);
    bool inVehicle = IN_VEHICLE(ped);
    GetDecisionMakers_4b3()->Func_6233e0(ped, type, rel, inVehicle, 0x6a4, 0x4b0, 0x12c, -1, a, &field_e, &field_10);
}

// 0x4bd550
bool CEventEditableResponse::Func_4bd550(void* ped, int b) {
    int type = GetEventType();
    int rel = Func_4c0da0(this, ped);
    bool inVehicle = IN_VEHICLE(ped);
    short r1, r2;
    GetDecisionMakers_4b3()->Func_6233e0(ped, type, rel, inVehicle, -1, -1, -1, b, 0, &r1, &r2);
    return b == r1;
}

// 0x4bd620
void CEventEditableResponse::Func_4bd620(void* group) {
    if (field_e != 200)
        return;
    int type = GetEventType();
    CMembership_4b3* m = (CMembership_4b3*)((char*)group + 8);
    void* p = m->Func_6120b0();
    if (p && ((CPed_4b3*)p)->Func_5fb9a0())
        p = 0;
    for (int i = 0; !p && i < 7; i++)
        p = m->Func_6120c0(i);
    if (p) {
        int rel = Func_4c0da0(this, p);
        field_e = GetDecisionMakers_4b3()->Func_6234f0(group, type, rel, IN_VEHICLE(p), 0x4b0, 0x6a4, 0x12c, -1);
    } else
        field_e = 200;
    if (field_e == 200 && m->Func_6120b0() && ((CPed_4b3*)m->Func_6120b0())->Func_5fb9a0()) {
        p = m->Func_6120b0();
        int rel = Func_4c0da0(this, p);
        field_e = GetDecisionMakers_4b3()->Func_6234f0(group, type, rel, IN_VEHICLE(p), 0x4b0, 0x6a4, 0x12c, -1);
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
CEvent* CEventScriptCommand::Clone() { return new CEventScriptCommand(field_c, Vfunc16(), field_14); }

// 0x4bec60 target: ??_GCEventInAir@@UAEPAXI@Z

// 0x4becb0 target: ??_GCEventVehicleDied@@UAEPAXI@Z

// 0x4bed50 target: ??_GCEventVehicleOnFire@@UAEPAXI@Z

// 0x4bedf0 target: ??_GCEventHitByWaterCannon@@UAEPAXI@Z

// 0x4bee40 target: ??_GCEventInWater@@UAEPAXI@Z

// 0x4bee90 target: ??_GCEventStuckInAir@@UAEPAXI@Z

// 0x4bef30 target: ??_GCEventCopCarBeingStolen@@UAEPAXI@Z

// 0x4befe0 target: ??_GCEventVehicleDamage@@UAEPAXI@Z

// 0x4bf0e0 target: ??_GCEventGotKnockedOverByCar@@UAEPAXI@Z

// 0x4bf180 target: ??_GCEventCarUpsideDown@@UAEPAXI@Z

// 0x4bf220 target: ??_GCEventPotentialWalkIntoFire@@UAEPAXI@Z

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

// 0x4bfc30
CEvent* CEventPotentialWalkIntoObject::CloneEditable() {
    return new CEventPotentialWalkIntoObject(field_14, moveState);
}

// 0x4bfcd0
CEvent* CEventPotentialWalkIntoPed::CloneEditable() { return new CEventPotentialWalkIntoPed(field_20, &field_14, field_24); }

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
        int idx = *(int*)(*(char**)(FindPlayerPed_4b3(-1) + 0x480) + 0x38);
        if (!gPedGroups_4b3[idx].membership.IsMember(ped) && *((unsigned char*)ped + 0x484) != 2
            && (*(unsigned*)(*(char**)((char*)ev + 0x14) + 0x46c) & 0x100)) {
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
    void* g = FindPedGroupOf_4b3(ped);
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
    char* src = (char*)e->Vfunc10();
    if (!src || (src[0x36] & 7) != 3)
        return 0;
    CIntel_4b3* intel = INTEL(ped);
    if (intel->Func_61e020(src))
        return 3;
    if (intel->Func_61dfb0(src))
        return 2;
    if (((CPed_4b3*)src)->Func_5fb9a0())
        return 1;
    return 0;
}

// 0x4c0e60
void CUnk_4ba135::Func_4c0e60(int a0) { field_0 = a0; }

// 0x4c1060
void CUnk_4ba135::Func_4c1060(int a0, int a1, float a2, float a3) { field_30 = a2; field_28 = a0; field_34 = a3; field_2c = a1; }

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_9158bc; // 0x9158bc
// 0x899a50 target: ??__Eg_b12720@@YAXXZ
float g_b12720 = g_9158bc * 10.0; // 0xb12720
extern float g_915f00; // 0x915f00
// 0x899ad0 target: ??__Eg_b12808@@YAXXZ
float g_b12808 = g_915f00 * 10.0; // 0xb12808

#include "StaticObjects.h"
// 0x4b3850
CStatic_4b3850::CStatic_4b3850() { field_0 = 0; field_4 = 0; field_8 = -1; }
// 0x899a70 target: ??__Eg_b12728@@YAXXZ
// 0x89d3b0 target: ??__Fg_b12728@@YAXXZ
CStatic_4b3850 g_b12728[8]; // 0xb12728
// 0x4b3b40
CStatic_4b3b40::CStatic_4b3b40() { field_0 = 0; field_8 = 0; field_c = -1; }
// 0x899aa0 target: ??__Eg_b12788@@YAXXZ
// 0x89d3d0 target: ??__Fg_b12788@@YAXXZ
CStatic_4b3b40 g_b12788[8]; // 0xb12788

struct CStaticEntityRef_4ba { void Clear(void** ref); }; // 0x568cf0
typedef void* (__thiscall *EventDeletingDestructor_4ba)(void*, unsigned);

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

// units.txt row 0x661d07-0x664120: CTaskComplexEnterCar's subtask factory (and, later, its other
// big slots). Class names from RTTI; slot names are placeholders (see the base headers).
// Bring-up code (behavioural, by raw offsets).
#include "Task.h"
#include <stdlib.h>
#include <math.h>
#include "tasks/TaskComplexClasses.h"
#include "Placeable.h"
#include "tasks/TaskSimpleClasses.h"
#include "PedIntelligence.h"
#include "PedGroup.h"
#include "events/EventClasses.h"

char* FindPlayerPed_661(int player); // 0x560ee0
struct CPlayerInfo_661 { void Func_560750(CVehicle* v); }; // 0x560750 (unwritten) sets the +0xd8 vehicle reference
extern char gPlayerInfos_661[][400]; // 0xc100d0
extern unsigned char gPlayerIndex_661; // 0xc100bc
void Func_66ca90_661(CPed* ped, CVehicle* veh, int door); // 0x66ca90
struct CDoors_661 { // vehicle +0x5a0 (unit_6f3e47.cpp CUnk_6f53d0)
    int Func_6f5550(int door);            // 0x6f5550
    void Func_6f54e0(int door, int state); // 0x6f54e0
};
extern char gJackHelpShown_661; // 0xc98f99 the "JCK_HLP" help was shown
struct CText_661 { char* Get(const char* key); }; // 0x6cda20
extern CText_661 gText_661; // 0x949960
void SetHelpMessage_661(const char* text, char quick, bool permanent, bool addToBrief); // 0x594cb0
struct CEventGroup_661 { CEvent* Add(CEvent* e, bool flag); }; // 0x4b2b30
CEventGroup_661* GetGlobalEventGroup_661(); // 0x4b31c0

// for src/tasks/unit_661d07.cpp (needs Placeable.h for CVehicle::Func_70d1d0)
struct CDriveTarget_661d { void Func_676340(); }; // 0x676340 (empty)
// the vehicle reference dropped (its +0x485 count down by +0x28, then 0x70d1d0(+0x44)), the +0x38
// object deleted
// 0x661d60
CTaskComplexEnterCar::~CTaskComplexEnterCar() {
    if (field_c)
        field_c->RemoveReference(&field_c);
    CDriveTarget_661d* t = (CDriveTarget_661d*)field_38;
    if (t) {
        t->Func_676340();
        ::operator delete(t);
    }
    if (field_c) {
        *((char*)field_c + 0x485) -= (char)field_28;
        ((CVehicle*)field_c)->Func_70d1d0(field_44);
    }
}

// 0x668350 target: ??_GCTaskComplexEnterCar@@UAEPAXI@Z

// the subtask of the given type for the current step (+0x14 door, +0x38 seat / anim index, +0x2c the
// door position, flags +0x10 bit 0 as driver, 1 / 2 ...); 0x516 (done): the leftovers of an
// abandoned entry are undone (cop car stolen / leader quit events, the vehicle's +0x3d0 from +0x48)
// 0x661df0
CTask* CTaskComplexEnterCar::CreateSubTask(int type, CPed* ped) {
    char* t = (char*)this;
    CTask* sub = 0;
    switch (type) {
    case 0xd0: { // fall out of the doorway
        if (field_14 == 10 || field_14 == 0xb)
            sub = new CTaskComplexFallAndGetUp(0x1b, 0, 2000);
        else
            sub = new CTaskComplexFallAndGetUp(0x19, 0, 2000);
        if ((CPed*)FindPlayerPed_661(-1) == ped)
            ((CPlayerInfo_661*)gPlayerInfos_661[gPlayerIndex_661])->Func_560750((CVehicle*)field_c);
        if (ped && !(ped->field_46c & 0x100))
            ped->m_flags |= 1;
        if (field_c)
            Func_66ca90_661(ped, (CVehicle*)field_c, field_14);
        char* veh = (char*)field_c;
        if (!veh)
            break;
        veh[0x485] -= (char)field_28;
        field_28 = 0;
        ((CVehicle*)field_c)->Func_70d1d0(field_44);
        field_44 = 0;
        if (((CVehicle*)field_c)->Vfunc37(field_14) || *(int*)((char*)field_c + 0x590) != 0)
            break;
        CDoors_661* doors = (CDoors_661*)((char*)field_c + 0x5a0);
        int state = doors->Func_6f5550(field_14);
        if (state && ((CDoors_661*)((char*)field_c + 0x5a0))->Func_6f5550(field_14) != 2)
            break;
        doors = (CDoors_661*)((char*)field_c + 0x5a0);
        doors->Func_6f54e0(field_14, doors->Func_6f5550(field_14) + 1);
        break;
    }
    case 0xcb:
        sub = new CTaskSimpleStandStill(0, false, false, 8.0f);
        break;
    case 0xc8:
        sub = new CTaskSimpleNone;
        break;
    case 0x2c0:
        sub = new CTaskComplexLeaveCar(ped->field_58c, 0, 0, 1, 0);
        break;
    case 0x2cf:
        sub = new CTaskSimpleCarDriveTimed(field_c, -1);
        break;
    case 0x320:
        sub = new CTaskComplexGoToCarDoorAndStandStill((int)field_c, field_24, flag_10_0, field_1c, 0.5f, 4.0f,
                                                       50.0f, 30000);
        break;
    case 0x32a:
        sub = new CTaskSimpleCarWaitForDoorNotToBeInUse(field_c, field_14, field_18);
        break;
    case 0x321:
        sub = new CTaskSimpleCarAlign(field_c, (CVector*)(t + 0x2c), field_14, field_38);
        break;
    case 0x322:
        sub = new CTaskSimpleCarOpenDoorFromOutside(field_c, field_14, field_38, flag_10_1);
        break;
    case 0x323:
        sub = new CTaskSimpleCarOpenLockedDoorFromOutside(field_c, field_14, field_38);
        break;
    case 0x324:
        sub = new CTaskSimplePickUpBike(field_c, field_14, field_38);
        break;
    case 0x334:
        if (ped && ped->IsPlayer() && !gJackHelpShown_661) {
            gJackHelpShown_661 = 1;
            SetHelpMessage_661(gText_661.Get("JCK_HLP"), 0, 0, 0);
        }
        sub = new CTaskSimpleCarSlowDragPedOut(field_c, field_14, field_38, flag_10_2);
        break;
    case 0x327:
        sub = new CTaskSimpleCarGetIn(field_c, field_14, field_38);
        break;
    case 0x325:
        sub = new CTaskSimpleCarCloseDoorFromInside(field_c, field_14, (CUnk_6749a5*)field_38);
        break;
    case 0x328:
        sub = new CTaskSimpleCarShuffle(field_c, field_14, field_38);
        break;
    case 0x32c:
        sub = new CTaskSimpleCarSetPedInAsDriver(field_c, field_38);
        break;
    case 0x32b:
        sub = new CTaskSimpleCarSetPedInAsPassenger(field_c, field_14, field_38);
        break;
    case 0x330:
        sub = new CTaskSimpleCarSetPedOut(field_c, field_14, true);
        break;
    case 0x2cb:
        sub = new CTaskComplexEnterBoatAsDriver(field_c);
        break;
    case 0x33d: {
        CVector side = (*(CMatrix**)((char*)field_c + 0x14))->right;
        if ((unsigned)(field_14 - 10) <= 1) {
            side.x = (float)(side.x * -1.0);
            side.y = (float)(side.y * -1.0);
            side.z = (float)(side.z * -1.0);
        }
        sub = new CTaskSimpleWaitUntilPedIsOutCar((CReferenced*)field_40, &side);
        break;
    }
    case 0x326:
        sub = new CTaskSimpleCarCloseDoorFromOutside(field_c, field_14, (CUnk_6749a5*)field_38);
        break;
    case 0x516: {
        if (!ped)
            break;
        if (!(ped->field_46c & 0x100) && !(ped->m_flags & 1)) {
            ped->m_flags |= 1;
            if (field_c && field_14)
                Func_66ca90_661(ped, (CVehicle*)field_c, field_14);
        }
        if (ped->IsPlayer() && field_c && ((CVehicle*)field_c)->Func_70c4c0() && flag_10_0 && !flag_10_1
            && !flag_10_2 && field_44) {
            CEventCopCarBeingStolen ev((CReferenced*)ped, field_c);
            GetGlobalEventGroup_661()->Add(&ev, 0);
        }
        if (!(ped->field_46c & 0x100) && flag_10_0 && !flag_10_1 && !flag_10_2) {
            CPedGroup* g = FindPedGroupOf(ped);
            if (g && g->membership.Func_6120d0(ped)) {
                CEventGroupEvent ge((CReferenced*)ped, (COwned*)new CEventLeaderQuitEnteringCarAsDriver);
                g->intel.AddEvent(&ge);
            }
        }
        if (ped->IsPlayer() && !(ped->field_46c & 0x100) && field_c && *(int*)((char*)field_c + 0x460)
            && !flag_10_1) {
            if (0.0f <= field_48)
                *((char*)field_c + 0x3d0) = (char)(int)field_48;
        } else if (!ped->IsPlayer() && (ped->field_46c & 0x100) && field_c && 0.0f <= field_48)
            *((char*)field_c + 0x3d0) = (char)(int)field_48;
        break;
    }
    }
    return sub;
}

// ---- 0x662780 CTaskComplexEnterCar::Vfunc8 (CreateNextSubTask), for src/tasks/unit_661d07.cpp ----
// (needs "Task.h", "tasks/TaskComplexClasses.h", "Placeable.h", "PedIntelligence.h", "PedGroup.h",
// "events/EventClasses.h")
bool Func_6755e0_6627(void* veh);                      // 0x6755e0
int Func_675600_6627(void* ped);                       // 0x675600
char* Func_560ee0_6627(int player);                    // 0x560ee0 the player's ped
struct CPlayerInfo_6627 { void Func_560750(CEntity* e); }; // 0x560750 sets the +0xd8 reference
extern char gPlayerInfos_6627[][0x190];                // 0xc100d0
extern unsigned char gPlayerIndex_6627;                // 0xc100bc
bool Func_6753b0_6627(void* veh, int doorA, int doorB); // 0x6753b0 either door marked in use
bool Func_6754b0_6627(CVehicle* veh, int door);        // 0x6754b0
bool Func_675590_6627(CVehicle* veh, int door);        // 0x675590
bool Func_675530_6627(void* veh, int door);            // 0x675530 the door is usable
bool Func_675680_6627(void* veh, int door, CPed* ped); // 0x675680 the seat behind the door is taken (ped unused)
CPed* Func_675780_6627(void* veh, int door);           // 0x675780 the ped in that seat
int Func_675820_6627(CVehicle* veh, CPed* ped);        // 0x675820 the ped's seat
int Func_675900_6627(CVehicle* veh, int door);         // 0x675900 seat index for the door
void Func_675c90_6627(void* veh, void* exclude, CPed* ped); // 0x675c90 tells the passengers
bool PedsInSameGroup_6627(void* a, void* b);           // 0x613ac0
struct CPlayerPed_6627 { void Func_627780(); };        // 0x627780
struct CVehicleDriver_6627 { bool Func_70bcd0(void* ped); }; // 0x70bcd0 ped is the driver
struct CDamage_6627 {
    int Func_6f5550(int door);             // 0x6f5550 door state
    void Func_6f54e0(int door, int state); // 0x6f54e0
};
struct CPad_6627 {
    short Func_550e10(); // 0x550e10 accelerate
    short Func_550a90(); // 0x550a90 brake
};
extern CPad_6627 gPad_6627; // 0xc007e8 pad 0
extern int g_9e2358_6627;   // 0x9e2358
struct CEventGroup_6627 { CEvent* Add(CEvent* e, bool flag); }; // 0x4b2b30

static inline CUnk_61bb76* Intel_6627(void* ped) { return (CUnk_61bb76*)((CPed*)ped)->m_intelligence; }
static inline CEventGroup_6627* Events_6627(void* ped) {
    return (CEventGroup_6627*)((char*)((CPed*)ped)->m_intelligence + 0x68);
}

// next subtask after the finished one (field_8): quitting (+0x3c) ends through 0x516 / 0x330; else
// 0x320 (at the door) -> 0x32a (door in use, wait) or the door marked in use and 0x321 (bikes and
// quads: Vfunc11); 0x322 / 0x324 (open door) -> too fast (0xd0 / 0x516), the occupant dragged out
// (0x334), 0x326 / 0x327; 0x327 -> 0x325 (door usable) / 0x328 / 0x32c / 0x32b; 0x325 -> 0x328 /
// 0x32c / 0x32b; 0x334 -> 0x33d / 0x327; 0x331 -> 0x32c; 0x323 -> 0xcb; 0x328 -> 0x32c; the rest 0x516
// 0x662780
void* CTaskComplexEnterCar::Vfunc8(void* p) {
    CPed* ped = (CPed*)p;
    char* veh;
    if (field_3c) {
        int type = field_8->GetTaskType();
        switch (type) {
        case 0xc8: case 0xcb: case 0xd0: case 0x2c0: case 0x2cb: case 0x2cf:
        case 0x320: case 0x321: case 0x322: case 0x323: case 0x324: case 0x325: case 0x326: case 0x327:
        case 0x328: case 0x32a: case 0x330: case 0x331: case 0x334: case 0x33d:
            return CreateSubTask(0x516, ped);
        case 0x32b: case 0x32c:
            return CreateSubTask(0x330, ped);
        }
        return 0;
    }
    if (!field_c || !Func_6755e0_6627(field_c))
        return CreateSubTask(0x516, ped);
    int type = field_8->GetTaskType();
    switch (type) {
    case 0xc8:
    case 0xcb:
        return CreateSubTask(0x516, ped);
    case 0xd0:
        if ((CPed*)Func_560ee0_6627(-1) == ped)
            ((CPlayerInfo_6627*)gPlayerInfos_6627[gPlayerIndex_6627])->Func_560750(0);
        if (flag_10_3) {
            CreateSubTask(0x516, ped); // sic: dropped
            return Vfunc9(ped);
        }
        return CreateSubTask(0x516, ped);
    case 0x2c0:
        if (ped->field_46c & 0x100)
            return CreateSubTask(0x516, ped);
        if (flag_10_0 && *(int*)((char*)field_c + 0x590) == 5)
            return CreateSubTask(0x2cb, ped);
        return CreateSubTask(0x320, ped);
    case 0x2cb: case 0x2cf: case 0x326: case 0x32b: case 0x32c: case 0x33d:
        return CreateSubTask(0x516, ped);
    case 0x320: {
        char* st = (char*)field_8;
        if (!st[0x49])
            return CreateSubTask(0x516, ped);
        field_14 = *(int*)(st + 0x34);
        *(CVector*)((char*)this + 0x2c) = *(CVector*)(st + 0x38);
        field_18 = Func_65e410();
        if (Func_6753b0_6627(field_c, field_14, field_18)) {
            if (ped->IsPlayer()) {
                *(float*)(*(char**)((char*)ped + 0x480) + 0x14) = 0.0f;
                ped->Func_5faca0(1);
                ((CPlayerPed_6627*)ped)->Func_627780();
            } else {
                ped->Func_5faca0(1);
                ped->Vfunc23();
            }
            return CreateSubTask(0x32a, ped);
        }
        if (!Func_6754b0_6627((CVehicle*)field_c, field_14) && !Func_675590_6627((CVehicle*)field_c, field_14))
            return CreateSubTask(0x516, ped);
        Func_65e430(ped);
        Func_65e4a0(ped);
        Func_65e510(ped);
        Func_65e550(ped);
        veh = (char*)field_c;
        if (*(int*)(veh + 0x590) == 9 || *(int*)(veh + 0x594) == 2)
            return Vfunc11(ped);
        return CreateSubTask(0x321, ped);
    }
    case 0x321:
        return Vfunc11(ped);
    case 0x32a:
        if (!Func_6754b0_6627((CVehicle*)field_c, field_14) && !Func_675590_6627((CVehicle*)field_c, field_14))
            return 0;
        Func_65e430(ped);
        Func_65e4a0(ped);
        Func_65e510(ped);
        Func_65e550(ped);
        veh = (char*)field_c;
        if (*(int*)(veh + 0x590) == 9 || *(int*)(veh + 0x594) == 2)
            return Vfunc11(ped);
        return CreateSubTask(0x321, ped);
    case 0x323:
        if (field_c && 0.0f <= field_48)
            ((char*)field_c)[0x3d0] = (char)(int)field_48;
        return CreateSubTask(0xcb, ped);
    case 0x331:
        Func_675c90_6627(field_c, (void*)field_40, ped);
        return CreateSubTask(0x32c, ped);
    case 0x322:
    case 0x324: {
        float speed = ((CVector*)((char*)field_c + 0x44))->Magnitude2D();
        bool tooFast;
        if (!ped->IsPlayer() && 0.1f < speed)
            tooFast = true;
        else
            tooFast = ped->IsPlayer() && 0.2f < ((CVector*)((char*)field_c + 0x44))->Magnitude2D();
        if (tooFast) {
            *(unsigned*)((char*)ped + 0x1c) |= 1;
            if (!ped->IsPlayer())
                return CreateSubTask(0xd0, ped);
            return CreateSubTask(0x516, ped);
        }
        if (flag_10_1) {
            flag_10_1 = 0;
            return CreateSubTask(0x516, ped);
        }
        if (!flag_10_2 && !Func_675680_6627(field_c, field_14, ped))
            return CreateSubTask(0x327, ped);
        CPed** occupant = (CPed**)&field_40;
        *occupant = Func_675780_6627(field_c, field_14);
        if (*occupant)
            ((CReferenced*)*occupant)->AddReference((CReferenced**)occupant);
        if (!flag_10_2) {
            CPed* o = *occupant;
            if (!o || PedsInSameGroup_6627(o, ped) || (o->field_46c & 0x20000000)) {
                if (*occupant && flag_10_0 && ((CVehicleDriver_6627*)field_c)->Func_70bcd0(*occupant)) {
                    if (Func_675530_6627(field_c, field_14))
                        return CreateSubTask(0x326, ped);
                    return CreateSubTask(0x516, ped);
                }
                if (*occupant && !flag_10_0) {
                    char* v = (char*)field_c;
                    int i = Func_675900_6627((CVehicle*)v, field_14);
                    if (*occupant == ((CPed**)(v + 0x464))[i]) {
                        if (Func_675530_6627(v, field_14))
                            return CreateSubTask(0x326, ped);
                        return CreateSubTask(0x516, ped);
                    }
                }
                return CreateSubTask(0x327, ped);
            }
        }
        // 0x662e93: drag the occupant out
        if (*occupant && (*occupant)->IsPlayer() && g_9e2358_6627 == 2) {
            CTask* t = CreateSubTask(0x516, ped);
            CPedGroup* g = FindPedGroupOf(*occupant);
            if (g && g->membership.Func_6120d0(*occupant)) {
                CEvent* e = new CEventLeaderQuitEnteringCarAsDriver;
                CEventGroupEvent ge((CReferenced*)*occupant, (COwned*)e);
                g->intel.AddEvent(&ge);
            }
            return t;
        }
        if (*occupant) {
            CTask* t = CreateSubTask(0x334, ped);
            CTask* st = new CTaskComplexCarSlowBeDraggedOutAndStandUp(field_c, field_14);
            Intel_6627(*occupant)->Func_61d1c0(st, true);
            char* v = (char*)field_c;
            CEventDraggedOutCar ev(field_c, (CReferenced*)ped, *(CPed**)(v + 0x460) == *occupant);
            Events_6627(*occupant)->Add(&ev, 1);
            if (*(CPed**)((char*)field_c + 0x460) == *occupant) {
                CPedGroup* g = FindPedGroupOf(*occupant);
                if (g && g->membership.Func_6120d0(*occupant)) {
                    CEvent* e = new CEventLeaderExitedCarAsDriver;
                    CEventGroupEvent ge((CReferenced*)*occupant, (COwned*)e);
                    g->intel.AddEvent(&ge);
                }
            }
            return t;
        }
        if (flag_10_2) {
            char* v = (char*)field_c;
            if (*(int*)(v + 0x590) == 0) {
                CDamage_6627* dm = (CDamage_6627*)(v + 0x5a0);
                int s = dm->Func_6f5550(field_14);
                if (s == 0 || ((CDamage_6627*)((char*)field_c + 0x5a0))->Func_6f5550(field_14) == 2)
                    ((CDamage_6627*)((char*)field_c + 0x5a0))->Func_6f54e0(
                        field_14, ((CDamage_6627*)((char*)field_c + 0x5a0))->Func_6f5550(field_14) + 1);
            }
            return CreateSubTask(0x516, ped);
        }
        return CreateSubTask(0x327, ped);
    }
    case 0x334:
        if (flag_10_2) {
            flag_10_2 = 0;
            if (!field_40)
                return CreateSubTask(0x516, ped);
            return CreateSubTask(0x33d, ped);
        }
        return CreateSubTask(0x327, ped);
    case 0x327: {
        Func_675c90_6627(field_c, (void*)field_40, ped);
        bool pushed = false;
        veh = (char*)field_c;
        if (flag_10_0 && ped->IsPlayer() && *(int*)(veh + 0x590) == 0 && *(int*)(veh + 0x594) != 4
            && *(int*)(veh + 0x594) != 3
            && (!((double)gPad_6627.Func_550e10() < 255.0) || !((double)gPad_6627.Func_550a90() < 255.0))) {
            CDamage_6627* dm = (CDamage_6627*)((char*)field_c + 0x5a0);
            if ((dm->Func_6f5550(field_14) == 0
                 || ((CDamage_6627*)((char*)field_c + 0x5a0))->Func_6f5550(field_14) == 2)
                && Func_675530_6627(field_c, field_14))
                ((CDamage_6627*)((char*)field_c + 0x5a0))->Func_6f54e0(
                    field_14, ((CDamage_6627*)((char*)field_c + 0x5a0))->Func_6f5550(field_14) + 1);
            pushed = true;
        }
        if (Func_675530_6627(field_c, field_14) && !pushed)
            return CreateSubTask(0x325, ped);
        if (!flag_10_0)
            return CreateSubTask(0x32b, ped);
        veh = (char*)field_c;
        if (field_14 != 8 || *(int*)(veh + 0x590) != 0
            || ((*(unsigned*)(*(char**)(veh + 0x384) + 0xcc) >> 9) & 1))
            return CreateSubTask(0x32c, ped);
        CPed* driver = *(CPed**)(veh + 0x460);
        if (driver) {
            CEventDraggedOutCar ev(field_c, (CReferenced*)ped, true);
            Events_6627(*(CPed**)((char*)field_c + 0x460))->Add(&ev, 1);
            CTask* t;
            CPed* d = *(CPed**)((char*)field_c + 0x460);
            if (d->Func_5fbea0())
                t = new CTaskComplexLeaveCarAndDie((int)field_c, Func_675820_6627((CVehicle*)field_c, d), 0);
            else
                t = new CTaskComplexLeaveCar((int)field_c, Func_675820_6627((CVehicle*)field_c, d), 0, 0, 1);
            Intel_6627(*(CPed**)((char*)field_c + 0x460))->Func_61d1c0(t, true);
        }
        return CreateSubTask(0x328, ped);
    }
    case 0x325:
        if (!field_c || !Func_6755e0_6627(field_c) || !Func_675600_6627(ped))
            return CreateSubTask(0x516, ped);
        if (flag_10_0 && field_14 == 8) {
            veh = (char*)field_c;
            if (*(int*)(veh + 0x460)) {
                CEventDraggedOutCar ev(field_c, (CReferenced*)ped, true);
                Events_6627(*(CPed**)((char*)field_c + 0x460))->Add(&ev, 1);
                CTask* t;
                CPed* d = *(CPed**)((char*)field_c + 0x460);
                if (d->Func_5fbea0() && 0.0f < (*(CPed**)((char*)field_c + 0x460))->field_540)
                    t = new CTaskComplexLeaveCar((int)field_c,
                                                 Func_675820_6627((CVehicle*)field_c, *(CPed**)((char*)field_c + 0x460)),
                                                 0, 0, 1);
                else
                    t = new CTaskComplexLeaveCarAndDie((int)field_c,
                                                       Func_675820_6627((CVehicle*)field_c, *(CPed**)((char*)field_c + 0x460)),
                                                       0);
                Intel_6627(*(CPed**)((char*)field_c + 0x460))->Func_61d1c0(t, true);
            }
            if ((*(unsigned*)(*(char**)((char*)field_c + 0x384) + 0xcc) >> 9) & 1)
                return CreateSubTask(0x32c, ped);
            return CreateSubTask(0x328, ped);
        }
        if (flag_10_0)
            return CreateSubTask(0x32c, ped);
        return CreateSubTask(0x32b, ped);
    case 0x328:
        return CreateSubTask(0x32c, ped);
    }
    return 0;
}

// for src/tasks/unit_661d07.cpp (headers as src/tasks/unit_667c00.cpp; also <stdlib.h>)
bool Func_6754f0_6637(void* veh, int door);              // 0x6754f0 the door is free
char Func_675570_6637(void* veh, int door, CPed* ped);  // 0x675570
bool Func_675620_6637(void* veh, int door, CPed* ped);  // 0x675620 (always false)
bool Func_675680_6637(void* veh, int door, CPed* ped);  // 0x675680 the door's seat is taken
CPed* Func_675780_6637(void* veh, int door);            // 0x675780 the ped in the door's seat
int Func_675900_6637(CVehicle* veh, int door);          // 0x675900 seat index or -1
bool Func_675530_6637(void* veh, int door);             // 0x675530 the door is usable
bool PedsInSameGroup_6637(void* a, void* b);            // 0x613ac0
struct CVehicleDriver_6637 { bool Func_70bcd0(CPed* ped); }; // 0x70bcd0 ped is the driver
extern int g_9e2358_6637; // 0x9e2358 game logic state (2: two players)
struct CIKChains_6637 {
    void Func_636750(const char* name, CPed* ped, CPed* other, int time, int a5, int a6, int a7, float a8,
                     int a9, int a10, char force); // 0x636750 look at
};
extern CIKChains_6637 g_ca21e0_6637; // 0xca21e0
struct CEventGroup_6637 { CEvent* Add(CEvent* e, bool flag); }; // 0x4b2b30
// the leader of the group of ped (entering as driver) tells it: quit (leaderQuit) or exited
static void TellGroup_6637(CPed* ped, bool leaderQuit) {
    CPedGroup* g = FindPedGroupOf(ped);
    if (g && g->membership.Func_6120d0(ped)) {
        CEvent* e = leaderQuit ? (CEvent*)new CEventLeaderQuitEnteringCarAsDriver : (CEvent*)new CEventLeaderExitedCarAsDriver;
        CEventGroupEvent ge((CReferenced*)ped, (COwned*)e);
        g->intel.AddEvent(&ge);
    }
}
// occupants glance at the ped (look-at "TaskEnterCar", 2..4 s for friends, else 6..10 s)
static void LookAt_6637(CPed* occupant, CPed* ped) {
    int base, r;
    if (((CUnk_61bb76*)ped->m_intelligence)->Func_61dfb0(occupant) || PedsInSameGroup_6637(ped, occupant)) {
        r = (int)((float)((rand() & 0xffff) * 3.0517578125e-05) * -1000.0);
        base = 2000;
    } else {
        r = (int)((float)((rand() & 0xffff) * 3.0517578125e-05) * -2000.0);
        base = 6000;
    }
    g_ca21e0_6637.Func_636750("TaskEnterCar", occupant, ped, base - r, 5, 0, 0, 0.5f, 0x15e, 3, 0);
}
// the subtask after reaching the door: a moving vehicle (0.1 / 0.2 for players) ends it (0x516 /
// 0xd0); flag 2: open the door (0x322 / 0x323) while it is free; cars: open, or with the seat
// taken drag the occupant out (0x334, CTaskComplexCarSlowBeDraggedOutAndStandUp for the occupant,
// CEventDraggedOutCar) unless friendly (0x326 / 0x327 shuffle cases); bikes: an occupied bike is
// jacked (0x327 from behind (door 0x12) / 0x334, CTaskSimpleBikeJacked for the rider and passenger),
// a free one lying on its side is picked up (0x324), else get on (0x327; +0x614 bit 3 when upright
// but abandoned). Unless +0x429 bit 1, the occupants then look at the ped.
// 0x663770
void* CTaskComplexEnterCar::Vfunc11(void* p) {
    CPed* ped = (CPed*)p;
    char* veh;
    CTask* res = 0;
    CPed*& occupant = *(CPed**)((char*)this + 0x40);
    {
        float* ms = (float*)((char*)field_c + 0x44);
        if ((!ped->IsPlayer() && 0.1f < (float)sqrt(ms[0] * ms[0] + ms[1] * ms[1]))
            || (ped->IsPlayer() && 0.2f < (float)sqrt(ms[0] * ms[0] + ms[1] * ms[1]))) {
            *(unsigned*)((char*)ped + 0x1c) |= 1;
            res = CreateSubTask(ped->IsPlayer() ? 0x516 : 0xd0, ped);
            goto tail;
        }
    }
    if (flag_10_1) {
        if (Func_6754f0_6637(field_c, field_14))
            res = CreateSubTask(Func_675570_6637(field_c, field_14, ped) ? 0x322 : 0x323, ped);
        else {
            flag_10_1 = 0;
            res = CreateSubTask(0x516, ped);
        }
        goto tail;
    }
    if (!flag_10_2 && Func_675620_6637(field_c, field_14, ped))
        goto tail;
    veh = (char*)field_c;
    if (*(int*)(veh + 0x590) != 9 && *(int*)(veh + 0x594) != 2) {
        // cars
        if (Func_6754f0_6637(veh, field_14)) {
            if (!Func_675570_6637(field_c, field_14, ped))
                res = CreateSubTask(0x323, ped);
            else if (!flag_10_1 && !flag_10_2
                     && *(unsigned char*)(*(char**)((char*)field_c + 0x384) + 0xde) + 0x58 == 0x6b && field_14 == 10
                     && !*(int*)((char*)field_c + 0x460))
                res = CreateSubTask(0x327, ped);
            else
                res = CreateSubTask(0x322, ped);
            goto tail;
        }
        if (!Func_675680_6637(field_c, field_14, ped)) {
            res = CreateSubTask(flag_10_2 ? 0x516 : 0x327, ped);
            goto tail;
        }
        occupant = Func_675780_6637(field_c, field_14);
        if (occupant)
            ((CEntity*)occupant)->Func_568e60((void**)&occupant);
        if (occupant && occupant->IsPlayer() && g_9e2358_6637 == 2) {
            res = CreateSubTask(0x516, ped);
            TellGroup_6637(occupant, true);
            goto tail;
        }
        if (!flag_10_2) {
            if (!occupant || PedsInSameGroup_6637(occupant, ped) || (occupant->field_46c & 0x20000000)) {
                if (occupant && flag_10_0 && ((CVehicleDriver_6637*)field_c)->Func_70bcd0(occupant)) {
                    res = CreateSubTask(Func_675530_6637(field_c, field_14) ? 0x326 : 0x516, ped);
                    goto tail;
                }
                if (!occupant || flag_10_0) {
                    res = CreateSubTask(0x327, ped);
                    goto tail;
                }
                veh = (char*)field_c;
                int seat = Func_675900_6637((CVehicle*)veh, field_14);
                if (occupant != *(CPed**)(veh + seat * 4 + 0x464)) {
                    res = CreateSubTask(0x327, ped);
                    goto tail;
                }
                res = CreateSubTask(Func_675530_6637(veh, field_14) ? 0x326 : 0x516, ped);
                goto tail;
            }
        } else if (!occupant) {
            res = CreateSubTask(0x516, ped);
            goto tail;
        }
        // drag the occupant out
        res = CreateSubTask(0x334, ped);
        {
            CTask* t = new CTaskComplexCarSlowBeDraggedOutAndStandUp(field_c, field_14);
            ((CUnk_61bb76*)occupant->m_intelligence)->Func_61d1c0(t, true);
            CEventDraggedOutCar ev(field_c, (CReferenced*)ped, *(CPed**)((char*)field_c + 0x460) == occupant);
            ((CEventGroup_6637*)((char*)occupant->m_intelligence + 0x68))->Add(&ev, true);
            if (*(CPed**)((char*)field_c + 0x460) == occupant)
                TellGroup_6637(occupant, false);
        }
        goto tail;
    }
    // bikes and quads
    if (Func_675680_6637(veh, field_14, ped)) {
        occupant = Func_675780_6637(field_c, field_14);
        if (occupant)
            ((CEntity*)occupant)->Func_568e60((void**)&occupant);
        if (occupant && occupant->IsPlayer() && g_9e2358_6637 == 2) {
            res = CreateSubTask(0x516, ped);
            TellGroup_6637(occupant, true);
            return res; // sic: no look-at here
        }
        res = CreateSubTask(!flag_10_2 && field_14 == 0x12 ? 0x327 : 0x334, ped);
        int door = field_14 == 0x12 && !*(int*)((char*)field_c + 0x464) ? 11 : 10;
        CTask* t = new CTaskSimpleBikeJacked(field_c, door, field_20, (CReferenced*)ped, true);
        ((CUnk_61bb76*)occupant->m_intelligence)->Func_61d1c0(t, true);
        veh = (char*)field_c;
        if (occupant == *(CPed**)(veh + 0x460) && *(int*)(veh + 0x464)) {
            CTask* t2 = new CTaskSimpleBikeJacked(field_c, 11, field_20 + 0xc8, (CReferenced*)ped, false);
            ((CUnk_61bb76*)(*(CPed**)((char*)field_c + 0x464))->m_intelligence)->Func_61d1c0(t2, true);
            if (*(CPed**)((char*)field_c + 0x460) == occupant)
                TellGroup_6637(occupant, false);
        }
        goto tail;
    }
    if (flag_10_2) {
        res = CreateSubTask(0x516, ped);
        goto tail;
    }
    veh = (char*)field_c;
    if ((*(unsigned char*)(veh + 0x36) & 0xf8) == 0x20 && *(int*)(veh + 0x590) == 9) {
        CMatrix* m = *(CMatrix**)(veh + 0x14);
        if (m->right.z < 0.5f && -0.5f < m->right.z && 0.0f < m->at.z) {
            res = CreateSubTask(0x327, ped);
            *((unsigned char*)field_c + 0x614) |= 8;
        } else
            res = CreateSubTask(0x324, ped);
        goto tail;
    }
    res = CreateSubTask(0x327, ped);
tail:
    veh = (char*)field_c;
    if (!(*(unsigned char*)(veh + 0x429) & 2)) {
        for (int off = 0x464; off < 0x484; off += 4)
            if (*(CPed**)((char*)field_c + off))
                LookAt_6637(*(CPed**)((char*)field_c + off), ped);
        if (*(CPed**)((char*)field_c + 0x460))
            LookAt_6637(*(CPed**)((char*)field_c + 0x460), ped);
    }
    return res;
}

// Boundary: unproven: objmap low confidence; simple bike AI (UpdateSimpleBikeAI, 556 lines) with its vehicle/placeable helpers.

#include "Common.h"
#include <stdlib.h>
#include "Maths.h"
#include "ColDef.h"
#include "ColPool.h"
#include "ColTrianglePlane.h"
#include "CompressedVector.h"
#include "DataGlobals.h"
#include "RdataConsts.h"
#include "Matrix.h"
#include "Placeable.h"
#include "TrainNode.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "Ped.h"
#include "PlayerPed.h"
#include "Wanted.h"
#include <new>
#include "PedIntelligence.h"
#include "AutoPilot.h"
#include "MenuMgr.h"
#include "CarPathLink.h"
#include "QuadTreeNode.h"
#include "Vehicle.h"
#include "EventGroup.h"
#include "Camera.h"
#include "Entity.h"
#include "Timer.h"
#include "Vector.h"
#include "Vector2D.h"
#include "PathNode.h"
#include <math.h>
#include <windows.h>
#include <string.h>
#include <stdio.h>
#include "Pool.h"
#include "StreamingInfo_407.h"
float g_8a1f30 = 50.0f; // 0x8a1f30 (the original's 50.0f return operand)
#include "ColModel.h"
#include "Task.h"
#include "events/EventClasses.h"
#include "BaseModelInfo.h"
#include "VehicleModelInfo.h"
#include "Zone.h"
#include "MissionCleanup.h"
#include "DataGlobalsC.h"
#include "Pools.h"
#include "PathFind.h"
#include "UnidentifiedObjects.h"
#include "ControllerCameraDrafts.h"
unsigned char Func_760870(); // 0x760870
void JoinCarWithRoadSystem(CVehicle* v);
void Func_41d610_41e(CVehicle* v); // 0x41d610

// ABS as a macro, not fabs(): the original keeps the value on the x87 stack and emits
// `fldz; fcom st(1); fxch st(1); test ah,0x41; jne; fchs` (0x41ddf5, 0x41de1e), where the
// <math.h> float overload rounds through a float temp first.
#define ABS_41e(x) ((x) < 0.0f ? -(x) : (x))
static CVector* Pos_41e(CEntity* e);
static int WantedLevel_41e();
static float PlayerDist2D_41e(CVehicle* v);
static float Dist2D_41e(const CVector* a, const CVector* b);
static float SpeedMag_41e(CVehicle* e);
static void StopCar_41e(CVehicle* v);

extern float gFarClip; // 0xccef28 : y range of the view
extern float gNearClip; // 0xccef2c : y range of the view
bool ColAccelIsCached(); // 0x5cd100

// resolved from the original unit (declarations of names used by this file)
float RandomFloat(float lo, float hi);

// 0x41cd40
unsigned int CBulkView_41b0e0::Func_41cd40(int param_2) {
    return (&field_0)[param_2]; // an array of dwords from +0 (class not identified)
}

// Field offsets follow the original object layout.
// 0x41cd50
void CPedIntelligence::Func_41cd50(CTask* param_2, int param_3) {
    m_TaskMgr.SetTask(param_2, 3, param_3);
    return;
}

// 0x41cd70
void CPedIntelligence::Func_41cd70(CTask* param_2, int param_3) {
    m_TaskMgr.SetTask(param_2, 4, param_3);
    return;
}

// Field offsets follow the original object layout.
// 0x41cda0
void CPedIntelligence::Func_41cda0(CEvent* param_2, bool param_3) {
    GetEventGroup()->Add(param_2, param_3);
    return;
}

// 0x41cd90
CTask* CTaskComplexSequence::Func_41cd90() {
    return tasks[0];
}

// 0x41cdb0
void CTaskComplexSequence::Func_41cdb0() {
    *((unsigned char*)&m_RepeatMode) |= 2;
}

float Func_634b00(float a0, float a1); // 0x634b00

// 0x41cdd0
// true when one of the 8 task slots at +0x10 (non-null) reports id from its vtable slot 4
char CTaskComplexSequence::HasTaskOfType(int id) {
    bool found = false;
    for (int i = 0; i < 8; ++i) {
        if (tasks[i] && id == tasks[i]->GetTaskType()) {
            found = true;
            break;
        }
    }
    return found;
}

// 0x41ce10
long double Func_41ce10(CVehicle* param_1) {
    CVehicle* cv = (CVehicle*)(intptr_t)param_1;
    return (long double)cv->m_autoPilot.m_nStraightLineDistance;
}

// 0x41ce30
long double Func_41ce30(CVehicle* param_1) {
    CVehicle* cv = (CVehicle*)(intptr_t)param_1;
    if ((cv->m_vehicleFlagBytes[0] & 1) != 0) {
        return g_8a1f30;
    }
    float distance = (float)cv->m_autoPilot.m_nStraightLineDistance + (float)5.0;
    return distance;
}

// 0x41ce70
void Func_41ce70(CVehicle* param_1) {
    CVehicle* cv = (CVehicle*)(intptr_t)param_1;
    char cVar1;
    CWanted* w;

    if ((cv->m_vehicleFlagBytes[0] & 1) != 0) {
        w = FindPlayerWanted((int)0xffffffff);
        if ((w->m_Flags & 4) == 0) {
            if ((cv->m_vehicleFlagBytes[0] & 1) == 0) {
                return;
            }
            CPlayerPed* ped = FindPlayerPed(-1);
            if (ped->m_playerData == (CPlayerPedData*)0x0) {
                w = 0;
            } else {
                w = ped->m_playerData->m_pWanted;
            }
            if (((w->m_WantedLevel != 0) &&
                 (w = FindPlayerWanted((int)0xffffffff), (w->m_Flags & 7) == 0)) &&
                (cVar1 = Func_760870(), cVar1 == '\0')) {
                return;
            }
        }
        JoinCarWithRoadSystem(param_1);
        cv->m_vehicleLowerFlagBytes[1] = cv->m_vehicleLowerFlagBytes[1] & 0x7f;
        *(unsigned short*)&cv->m_autoPilot.m_nCarDrivingStyle = 0x100; // sic: the original makes one 16-bit store over m_nCarDrivingStyle (0) and m_nCarMission (1)
        cVar1 = Func_760870();
        if (cVar1 != '\0') {
            cv->m_autoPilot.m_nCarMission = 0;
        }
    }
    return;
}

// 0x41cf00
void Func_41cf00_436(CVehicle* v) {
    CVehicle* cv = v;
    cv->m_autoPilot.m_nTimeToStartMission = gTimeMs;
}
void JoinCarWithRoadSystem(CVehicle* v);// 0x4314d0
float Func_429a70_41e(CVehicle* v);       // 0x429a70 the vehicle's steer limit
float GetFactor(char v);              // 0x425920
CVehicle* SlowVehicleAtPathNode(CVehicle* p0); // 0x425790 (CarCtrl.cpp)
char Func_4a38e0(CVehicle* v);            // 0x4a38e0
unsigned char Func_760870();          // 0x760870
bool Func_760880();                   // 0x760880
float GetATanOfXY(float x, float y);  // 0x54cbd0
static CVector* Pos_41e(CEntity* e) {
    CEntity* en = e;
    return en->m_matrix ? &en->m_matrix->pos : en->m_placement.GetPos();
}
// the player's wanted level (through ped +0x480; reads address 0x2c without one, sic)
static int WantedLevel_41e() {
    return ((CPed*)FindPlayerPed(-1))->GetWantedLevel(); // the original calls 0x41cd20 here
}
static float PlayerDist2D_41e(CVehicle* v) {
    CVector t;
    CVector* p = Pos_41e((CEntity*)v);
    float dy = FindPlayerCoors_560ce0(&t, -1)->y - p->y;
    float dx = FindPlayerCoors_560ce0(&t, -1)->x - p->x;
    return sqrt(dx * dx + dy * dy);
}
static float Dist2D_41e(const CVector* a, const CVector* b) {
    float dy = a->y - b->y, dx = a->x - b->x;
    return sqrt(dy * dy + dx * dx);
}
static float SpeedMag_41e(CVehicle* e) { return ((CPhysical*)e)->m_vecMoveSpeed.Magnitude(); }
// stops the car: cruise speed 0, mission 0; the siren flag (+0x42d bit 7) goes below wanted level 2
static void StopCar_41e(CVehicle* v) {
    Func_41d610_41e(v);
    CVehicle* cv = v;
    cv->m_autoPilot.m_nCruiseSpeed = 0;
    cv->m_autoPilot.m_nCarMission = 0;
    if (WantedLevel_41e() < 2)
        cv->m_vehicleLowerFlagBytes[1] &= 0x7f;
}

// ---- drafts for 0x41cf20, 0x41d350, 0x41d4b0 (SEH frames and temp-object ctors not reproduced) ----
int RandomRange(int lo, int hi);      // 0x407320

// 0x41cf20
void Func_41cf20_41b(CVehicle* v, bool flag) {
    CVehicle* veh = v;
    if (veh->m_vehicleFlagBytes[2] & 0x40)
        return;
    veh->m_vehicleFlagBytes[2] |= 0x40;
    switch (veh->m_modelIndex) {
        case 0x1ab:
        case 0x1ea:
            (void*)veh->SetUpDriver(-1, 0, 0);
            veh->SetupPassenger(0, -1, 0, 0);
            veh->SetupPassenger(1, -1, 0, 0);
            veh->SetupPassenger(2, -1, 0, 0);
            return;
        case 0x1ae:
            if (WantedLevel_41e() > 1) {
                CPed* driver = veh->SetUpDriver(-1, 0, 0);
                CTaskSimpleCarSetPedOut out(v, 10, true);
                out.ProcessPed(driver);
                CVector offset;
                offset.x = 0.0f;
                offset.y = 3.0f;
                offset.z = 2.0f;
                driver->Func_6040f0((CEntity*)v, offset, 0, 6.2831855f, 0x16);
                driver->m_nPedFlags |= 0x200000;
                CTask* kill = new CTaskComplexKillPedFromBoat((CPed*)FindPlayerPed(-1));
                (&driver->m_intelligence->m_TaskMgr)->SetTask(kill, 3, 0);
            }
            /* fall through */
        case 0x1b0:
        case 0x20b:
            (void*)veh->SetUpDriver(-1, 0, 0);
            return;
        case 0x1b1:
        case 0x254:
        case 0x255:
        case 0x256:
        case 0x257: {
            CPed* driver = veh->SetUpDriver(-1, 0, 0);
            CPlayerPedData* w = FindPlayerPed(-1)->m_playerData;
            if ((w ? w->m_pWanted : 0)->m_WantedLevel > 1) {
                CPed* pass = veh->SetupPassenger(0, -1, 0, 0);
                if (WantedLevel_41e() > 2) {
                    if (RandomFloat(0.0f, 1.0f) < 0.25f)
                        driver->SetPendingWeapon(0x19, 1000);
                    else if (RandomFloat(0.0f, 1.0f) < 0.25f)
                        pass->SetPendingWeapon(0x19, 1000);
                }
                driver->m_intelligence->ClearTasks(true, true);
                CTask* t = new CTaskComplexCopInCar(v, pass, FindPlayerPed(-1), 1);
                (&driver->m_intelligence->m_TaskMgr)->SetTask(t, 3, 1); // sic: the driver gets the passenger's task
                pass->m_intelligence->ClearTasks(true, true);
                t = new CTaskComplexCopInCar(v, driver, FindPlayerPed(-1), 0);
                (&pass->m_intelligence->m_TaskMgr)->SetTask(t, 3, 1);
                return;
            }
            if (flag || RandomRange(0, 100) < 50)
                veh->SetupPassenger(0, -1, 0, 0);
            return;
        }
    }
}

// 0x41d350
void Func_41d350_41b(CAutomobile* v) {
    CVehicle* veh = (CVehicle*)v;
    CPed* a = veh->SetUpDriver(-1, 0, 0);
    CPed* b = veh->SetupPassenger(1, -1, 0, 0);
    // (SEH frame not reproduced)
    (&a->m_intelligence->m_TaskMgr)->SetTask(new CTaskSimpleCarDrive((CVehicle*)v, 0, 0), 4, 0);
    (&a->m_intelligence->m_TaskMgr)->SetTask(new CTaskComplexMedicTreatInjuredPed((CVehicle*)v, b, 1), 3, 0);
    (&b->m_intelligence->m_TaskMgr)->SetTask(new CTaskSimpleCarDrive((CVehicle*)v, 0, 0), 4, 0);
    (&b->m_intelligence->m_TaskMgr)->SetTask(new CTaskComplexMedicTreatInjuredPed((CVehicle*)v, a, 0), 3, 0);
}

// 0x41d4b0
void Func_41d4b0_41b(CAutomobile* v) {
    CVehicle* veh = (CVehicle*)v;
    CPed* a = veh->SetUpDriver(-1, 0, 0);
    CPed* b = veh->SetupPassenger(0, -1, 0, 0);
    (&a->m_intelligence->m_TaskMgr)->SetTask(new CTaskSimpleCarDrive((CVehicle*)v, 0, 0), 4, 0);
    (&a->m_intelligence->m_TaskMgr)->SetTask(new CTaskComplexDriveFireTruck((CVehicle*)v, b, 1), 3, 0);
    (&b->m_intelligence->m_TaskMgr)->SetTask(new CTaskSimpleCarDrive((CVehicle*)v, 0, 0), 4, 0);
    (&b->m_intelligence->m_TaskMgr)->SetTask(new CTaskComplexDriveFireTruck((CVehicle*)v, a, 0), 3, 0);
}

// 0x41d610
void Func_41d610_41e(CVehicle* v) {
    CVehicle* cv = v;
    CPed* ped = cv->m_driver;
    if (ped) {
        CPedIntelligence* mgr = cv->m_driver->m_intelligence;
        CTask* t = mgr->Func_61d280(0x452);
        if (t) {
            ((CTaskComplexCopInCar*)t)->field_30_b1 = 1; // 0x452 is CTaskComplexCopInCar; +0x30 bit 1 (0x2)
        } else {
            CTaskComplexLeaveCar* task = new CTaskComplexLeaveCar(v, 0, 0, 1, 0);
            (&mgr->m_TaskMgr)->SetTask((CTask*)task, 3, 0);
        }
    }
    unsigned count = cv->m_nMaxPassengers;
    for (unsigned i = 0; i < count; i++) {
        CPed* slot = cv->m_passengers[i];
        if (!slot)
            continue;
        CPedIntelligence* mgr = cv->m_passengers[i]->m_intelligence;
        CTask* t = mgr->Func_61d280(0x452);
        if (t) {
            ((CTaskComplexCopInCar*)t)->field_30_b1 = 1; // 0x452 is CTaskComplexCopInCar; +0x30 bit 1 (0x2)
        } else {
            CTaskComplexLeaveCar* task = new CTaskComplexLeaveCar(v, 0, 0, 1, 0);
            (&mgr->m_TaskMgr)->SetTask((CTask*)task, 3, 0);
            rand();
        }
    }
}

// 0x41d740
// stores ref at +0x41c and registers it with the referenced object; sets +0x428 bit 0x10 from +0x42d bit 2;
// +0x3d0 is clamped to at least 6
void Func_41d740(CVehicle* cv, CVehicle* ref) {
    cv->m_autoPilot.m_TargetEntity = ref;
    ref->RegisterReference((CEntity**)&cv->m_autoPilot.m_TargetEntity);
    JoinCarWithRoadSystem(cv);
    cv->m_autoPilot.m_nCarMission = 0xf;
    if (!(cv->m_vehicleLowerFlagBytes[1] & 2))
        cv->m_vehicleFlagBytes[0] |= 0x10;
    else
        cv->m_vehicleFlagBytes[0] &= 0xef;
    unsigned char b = cv->m_autoPilot.m_nCruiseSpeed;
    cv->m_autoPilot.m_nCruiseSpeed = b > 6 ? b : 6;
}

// 0x41d7a0
// same as Func_41d740 but sets +0x3ba to 0x11
void Func_41d7a0(CVehicle* cv, CVehicle* ref) {
    cv->m_autoPilot.m_TargetEntity = ref;
    ref->RegisterReference((CEntity**)&cv->m_autoPilot.m_TargetEntity);
    JoinCarWithRoadSystem(cv);
    cv->m_autoPilot.m_nCarMission = 0x11;
    if (!(cv->m_vehicleLowerFlagBytes[1] & 2))
        cv->m_vehicleFlagBytes[0] |= 0x10;
    else
        cv->m_vehicleFlagBytes[0] &= 0xef;
    unsigned char b = cv->m_autoPilot.m_nCruiseSpeed;
    cv->m_autoPilot.m_nCruiseSpeed = b > 6 ? b : 6;
}

// 0x41d800
// same as Func_41d7a0 with +0x3ba = 0x34, plus a float stored truncated to a byte at +0x3de
void Func_41d800(CVehicle* cv, CVehicle* ref, float f) {
    cv->m_autoPilot.m_TargetEntity = ref;
    ref->RegisterReference((CEntity**)&cv->m_autoPilot.m_TargetEntity);
    JoinCarWithRoadSystem(cv);
    cv->m_autoPilot.m_nCarMission = 0x34;
    if (!(cv->m_vehicleLowerFlagBytes[1] & 2))
        cv->m_vehicleFlagBytes[0] |= 0x10;
    else
        cv->m_vehicleFlagBytes[0] &= 0xef;
    unsigned char b = cv->m_autoPilot.m_nCruiseSpeed;
    cv->m_autoPilot.m_nCruiseSpeed = b > 6 ? b : 6;
    cv->m_autoPilot.m_ucCarFollowDist = (unsigned char)(int)f;
}

// the wanted level bucket (0..4) from the player's wanted level, with a police-vehicle check
// 0x41d880
unsigned char Func_41d880() {
    unsigned level = (unsigned)FindPlayerWanted(-1)->m_WantedLevel;
    if (level > 6) return 4;
    switch (level) {
        case 2:
            return (unsigned char)(((signed char)(rand() & 3) < 3) * 2 + 2);
        case 3:
            return (unsigned char)(((signed char)(rand() & 3) < 2) * 2 + 2);
        case 4:
        case 5:
        case 6:
            return (unsigned char)(((signed char)(rand() & 3) < 1) * 2 + 2);
        case 0:
        case 1:
        default:
            return 4;
    }
}

// 0x41d8f0
unsigned char Func_41d8f0() {
    return 0x2b;
}

// a vehicle-dependent mask plus 0x40 (0xd5 for wanted 2..6, 0xc4 otherwise)
// 0x41d900
unsigned char FindPoliceBoatMissionForWantedLevel() {
    switch (FindPlayerWanted(-1)->m_WantedLevel) {
    case 2: case 3: case 4: case 5: case 6:
        return FindPlayerVehicle(-1, false) ? (unsigned char)21 : (unsigned char)64;
    default:
        return FindPlayerVehicle(-1, false) ? (unsigned char)4 : (unsigned char)64;
    }
}

// 0x41d940
// picks a value by the player's wanted mode (FindPlayerWanted(-1) +0x2c): 0 = RandomFloat(12, 16), 1 and 2 = 25
// and 34, 3..6 = the vehicle's (+0x384) float at +0x88 times a constant. Every float case is truncated to int
// by the _ftol2 helper (0x853e30), which the original tail-jumps to, so the result is in eax.
int Func_41d940(CVehicle* veh) {
    switch (FindPlayerWanted(-1)->m_WantedLevel) {
        case 0:
            return (int)RandomFloat(12.0f, 16.0f);
        case 1:
            return 0x19;
        case 2:
            return 0x22;
        case 3:
            return (int)((double)veh->m_pHandling->m_transmissionData.m_MaxFlatVelocity * 60.0 * 0.8999999761581421);
        case 4:
            return (int)((double)veh->m_pHandling->m_transmissionData.m_MaxFlatVelocity * 60.0 * 1.2000000476837158);
        case 5:
            return (int)((double)veh->m_pHandling->m_transmissionData.m_MaxFlatVelocity * 60.0 * 1.25);
        case 6:
            return (int)((double)veh->m_pHandling->m_transmissionData.m_MaxFlatVelocity * 60.0 * 1.2999999523162842);
        default:
            return 0;
    }
}

// 0x41da40
void Func_41da40(CVehicle* param_1) {
    CVehicle* cv = (CVehicle*)(intptr_t)param_1;
    CWanted* pvVar1;

    pvVar1 = FindPlayerWanted((-1));
    switch (pvVar1->m_WantedLevel) {
        case 0:
            cv->m_autoPilot.m_nCruiseSpeed = 8;
            return;
        case 1:
            cv->m_autoPilot.m_nCruiseSpeed = 10;
            return;
        case 2:
            cv->m_autoPilot.m_nCruiseSpeed = 0xf;
            return;
        case 3:
            cv->m_autoPilot.m_nCruiseSpeed = 0x14;
            return;
        case 4:
            cv->m_autoPilot.m_nCruiseSpeed = 0x19;
            return;
        case 5:
            cv->m_autoPilot.m_nCruiseSpeed = 0x1e;
            return;
        case 6:
            cv->m_autoPilot.m_nCruiseSpeed = 0x28;
    }
    return;
}

// 0x41dae0 target: ?GetAt@?$ObjectPool@UCVehiclePoolSlot@@@@QAEPAUCVehiclePoolSlot@@H@Z
template CVehiclePoolSlot* ObjectPool<CVehiclePoolSlot>::GetAt(int);

// the right vector (cos, sin, 0) of the placement heading (name inferred from GetForward)
// 0x41db10
CVector* CSimpleTransform::GetRight(CVector* out) {
    out->x = cos(this->heading);
    out->y = sin(this->heading);
    out->z = 0.0f;
    return out;
}

// 0x41db50
// out = { -sin(heading), cos(heading), 0 }; returns out
CVector* CSimpleTransform::GetForward(CVector* out) {
    out->x = -sinf(heading);
    out->y = cosf(heading);
    out->z = 0.0f;
    return out;
}

// the matrix's right vector, or (cos, sin, 0) of the placement's heading
// 0x41db90
CVector CPlaceable::GetRight() {
    if (m_matrix)
        return m_matrix->right;
    CVector r;
    r.x = cos(m_placement.heading);
    r.y = sin(m_placement.heading);
    r.z = 0.0f;
    return r;
}

// ---- the per-frame car AI of 0x41ea40 (callees and fields by offset; names are placeholders) ----
class CVehicle;
extern float gTimeStep;                                    // 0xc0fd50
extern char gUseCarAI[16];                                    // 0x9f50c0 per car recording slot: AI stays on while set
extern char g_c98fcc;                                      // 0xc98fcc
CVector* FindPlayerCoors_560ce0(CVector* out, int player); // 0x560ce0
CVector* FindPlayerSpeed(int player);                      // 0x560d60
CPhysical* Func_560df0_41e(int player);                         // 0x560df0
long double Func_41ce30(CVehicle* param_1); // 0x41ce30
void Func_41ce70(CVehicle* param_1); // 0x41ce70
void Func_41d610_41e(CVehicle* v);                             // 0x41d610
void Func_41e360_41e(CVehicle* v);                             // 0x41e360
void Func_41da40(CVehicle* param_1); // 0x41da40
int Func_41d940(CVehicle* v);                                  // 0x41d940
unsigned char FindPoliceBoatMissionForWantedLevel();                               // 0x41d900
unsigned char Func_41d880();                               // 0x41d880
char Func_41dc50_41e(CPhysical* e, CVehicle* v);                    // 0x41dc50
char Func_4317b0_41e(CEntity* v, CVector* pos, int a, int b); // 0x4317b0

// the matrix's forward (up row) or (-sin, cos, 0) of the placement heading
// The original returns CVector by value: `if (m_matrix) return m_matrix->up; return CVector(-sin(h), cos(h), 0.0f);`
// is a byte MATCH here. The out-pointer form stays because the by-value call in ProcessPlayerWeapon (0x6b2610, MATCH)
// then differs in one x87 operand order (99.9%); change both together.
// 0x41dbf0
CVector* CPlaceable::GetForward(CVector* out) {
    CPlaceable* p = this;
    if (p->m_matrix) {
        CMatrix* m = p->m_matrix;
        *out = m->up;
        return out;
    }
    out->x = -sin(p->m_placement.heading);
    out->y = cos(p->m_placement.heading);
    out->z = 0.0f;
    return out;
}

// 0x41dc50
char Func_41dc50_41e(CPhysical* e, CVehicle* v) {
    CMatrix* me = (CMatrix*)e->m_matrix;
    CMatrix* mv = (CMatrix*)v->m_matrix;
    const CVector* pe = me ? &me->pos : e->m_placement.GetPos();
    const CVector* pv = mv ? &mv->pos : v->m_placement.GetPos();
    CVector d = CVector(pe->x - pv->x, pe->y - pv->y, pe->z - pv->z);
    d.Normalise();
    CVector fwd;
    if (me) {
        fwd.x = me->up.x;
        fwd.y = me->up.y;
        fwd.z = me->up.z;
    } else {
        float h = e->m_placement.heading;
        fwd.x = -sin(h);
        fwd.y = cos(h);
        fwd.z = 0.0f;
    }
    float dot = fwd.x * d.x + fwd.y * d.y + fwd.z * d.z;
    if (dot > -0.8f)
        return 0;
    CVector fv;
    ((CPlaceable*)v)->GetForward(&fv);
    float dot2 = fv.x * d.x + fv.y * d.y + fv.z * d.z;
    return dot2 >= 0.8f; // 0x8a1f68 / 0x8a1f60
}

// Update the destination-assignment mission and return the horizontal distance to the target.
// The original writes the distance out at two return sites (0x41dd88 for the four missions that
// only measure, and after the setup), and inlines its position getter once per factor, so each
// coordinate is evaluated twice. Missions 0x2f/0x30 are explicit labels merged into the default:
// that is the sparse switch (byte table 0x41def4 = 0,0,1,1,0,0 over 0x2d..0x32, two targets).
#define DIST_41dd60(vehicle, target)                                                                          \
    sqrtf((Pos_41e(vehicle)->y - target->y) * (Pos_41e(vehicle)->y - target->y) +                               \
          (Pos_41e(vehicle)->x - target->x) * (Pos_41e(vehicle)->x - target->x))
// 0x41dd60
float Func_41dd60(CEntity* vehicle, CVector* target, int style, int setCruiseSpeed) {
    CVehicle* v = (CVehicle*)vehicle;
    signed char mission = v->m_autoPilot.m_nCarMission;
    switch (mission) {
        case 0x2d:
        case 0x2e:
        case 0x31:
        case 0x32:
            return DIST_41dd60(vehicle, target);
        case 0x2f:
        case 0x30:
        default:
            if ((mission == 8 || mission == 9) && !(5.0 < ABS_41e(target->x - v->m_autoPilot.m_vecDestinationCoors.x)) && !(5.0 < ABS_41e(target->y - v->m_autoPilot.m_vecDestinationCoors.y)))
                break;
            v->m_autoPilot.m_nCarDrivingStyle = (char)style;
            v->m_autoPilot.m_nTempAction = 0;
            if ((unsigned char)setCruiseSpeed)
                v->m_autoPilot.m_nCruiseSpeed = 20;
            v->m_autoPilot.m_nTimeToStartMission = gTimeMs;
            if ((v->m_typeStatus & 0xf8) != 0x60)
                v->m_typeStatus = v->m_typeStatus & 7 | 0x18;
            v->m_autoPilot.m_nCarMission = 8 + (Func_4317b0_41e(vehicle, target, 0, 0) != 0);
            break;
    }
    return DIST_41dd60(vehicle, target);
}

// 0x41df00
float Func_41df00(CEntity* veh, CVector* target, int style, int setCruise) {
    CEntity* v = veh;
    CVehicle* cv = (CVehicle*)v;
    bool inside = cv->m_autoPilot.m_nCarMission == 9 && fabs(target->x - cv->m_autoPilot.m_vecDestinationCoors.x) <= 5.0f && fabs(target->y - cv->m_autoPilot.m_vecDestinationCoors.y) <= 5.0f;
    if (!inside) {
        if (cv->m_autoPilot.m_nCarMission != 9) {
            cv->m_autoPilot.m_nCarDrivingStyle = (char)style;
            cv->m_autoPilot.m_nTempAction = 0;
            if (setCruise)
                cv->m_autoPilot.m_nCruiseSpeed = 0x14;
            cv->m_autoPilot.m_nTimeToStartMission = gTimeMs;
            if ((cv->m_typeStatus & 0xf8) != 0x60)
                cv->m_typeStatus = (char)((cv->m_typeStatus & 7) | 0x18);
        }
        cv->m_autoPilot.m_vecDestinationCoors.x = target->x;
        cv->m_autoPilot.m_vecDestinationCoors.y = target->y;
        cv->m_autoPilot.m_vecDestinationCoors.z = target->z;
        if (cv->m_autoPilot.m_nCarMission != 9)
            cv->m_autoPilot.m_nCarMission = 9;
    }
    CMatrix* matrix = (CMatrix*)v->m_matrix;
    const CVector* position = matrix ? &matrix->pos : v->m_placement.GetPos();
    float x = position->x - target->x;
    float y = position->y - target->y;
    return sqrtf(x * x + y * y);
}

// 0x41e040
// Target-point update (kept while both axes stay within 0x8a1f70, for mission 0x0c/0x0d), else a new
// mission. Returns the 2D distance from the vehicle's position to the target.
float Func_41e040(CEntity* veh, CVector* target, int style, int a3) {
    CEntity* v = veh;
    CVehicle* cv = (CVehicle*)v;
    if (cv->m_autoPilot.m_nCarMission == 0x0c || cv->m_autoPilot.m_nCarMission == 0x0d) {
        if (fabsf(target->x - cv->m_autoPilot.m_vecDestinationCoors.x) > (float)2.0 || fabsf(target->y - cv->m_autoPilot.m_vecDestinationCoors.y) > (float)2.0) {
            cv->m_autoPilot.m_vecDestinationCoors.x = target->x;
            cv->m_autoPilot.m_vecDestinationCoors.y = target->y;
            cv->m_autoPilot.m_vecDestinationCoors.z = target->z;
        }
    } else {
        cv->m_autoPilot.m_nCarDrivingStyle = (char)style;
        cv->m_autoPilot.m_nTempAction = 0;
        if ((char)a3 != 0)
            cv->m_autoPilot.m_nCruiseSpeed = 0x14;
        cv->m_autoPilot.m_nTimeToStartMission = gTimeMs;
        if ((cv->m_typeStatus & 0xf8) != 0x60)
            cv->m_typeStatus = (cv->m_typeStatus & 7) | 0x18;
        cv->m_autoPilot.m_nCarMission = (char)((Func_4317b0_41e(v, target, 0, 0) != 0) + 0x0c);
    }
    CVector* p = Pos_41e(v);
    float dx = p->x - target->x;
    float dy = p->y - target->y;
    return sqrtf(dx * dx + dy * dy);
}

// 0x41e180
// Same as 0x41e040 for missions 0x21 and 0x09; any other mission takes the target and sets mission 0x21.
float Func_41e180(CEntity* veh, CVector* target, int style, int a3) {
    CEntity* v = veh;
    CVehicle* cv = (CVehicle*)v;
    if (cv->m_autoPilot.m_nCarMission == 0x21 || cv->m_autoPilot.m_nCarMission == 0x09) {
        if (fabsf(target->x - cv->m_autoPilot.m_vecDestinationCoors.x) > (float)2.0 || fabsf(target->y - cv->m_autoPilot.m_vecDestinationCoors.y) > (float)2.0) {
            cv->m_autoPilot.m_vecDestinationCoors.x = target->x;
            cv->m_autoPilot.m_vecDestinationCoors.y = target->y;
            cv->m_autoPilot.m_vecDestinationCoors.z = target->z;
        }
    } else {
        cv->m_autoPilot.m_nCarDrivingStyle = (char)style;
        cv->m_autoPilot.m_nTempAction = 0;
        if ((char)a3 != 0)
            cv->m_autoPilot.m_nCruiseSpeed = 0x14;
        cv->m_autoPilot.m_nTimeToStartMission = gTimeMs;
        if ((cv->m_typeStatus & 0xf8) != 0x60)
            cv->m_typeStatus = (cv->m_typeStatus & 7) | 0x18;
        cv->m_autoPilot.m_vecDestinationCoors.x = target->x;
        cv->m_autoPilot.m_vecDestinationCoors.y = target->y;
        cv->m_autoPilot.m_vecDestinationCoors.z = target->z;
        cv->m_autoPilot.m_nCarMission = 0x21;
        Func_4317b0_41e(v, target, 0, 0);
    }
    CVector* p = Pos_41e(v);
    float dx = p->x - target->x;
    float dy = p->y - target->y;
    return sqrtf(dx * dx + dy * dy);
}

// 0x41e2d0
float Func_41e2d0(CVehicle* v, CVector* p) {
    Func_41dd60((CEntity*)v, p, 0, 1);
    CVehicle* e = v;
    e->m_vehicleLowerFlagBytes[0] |= 4;
    e->m_autoPilot.m_nCruiseSpeed = 10;
    return sqrt((Pos_41e((CEntity*)e)->x - p->x) * (Pos_41e((CEntity*)e)->x - p->x) + (Pos_41e((CEntity*)e)->y - p->y) * (Pos_41e((CEntity*)e)->y - p->y));
}

// 0x41e360
// Sets the vehicle's +0x3d0 (cruise speed) from the distance to the player for missions 1 and 2, then
// clamps it to 10 when the player is moving slowly and close. Field meanings not yet known.
void Func_41e360_41e(CVehicle* v) {
    CVehicle* cv = v;
    CVector tmp;
    CVector* q;
    int mode = FindPlayerWanted(-1)->m_WantedLevel;
    if (mode == 2) {
        CVector* p = Pos_41e((CEntity*)v);
        q = FindPlayerCoors_560ce0(&tmp, -1);
        float dx = p->x - q->x, dy = p->y - q->y, dz = p->z - q->z;
        float d = sqrtf(dz * dz + dx * dx + dy * dy);
        if (FindPlayerVehicle(-1, false) == 0) {
            if (d < 20.0f) {
                cv->m_autoPilot.m_nCruiseSpeed = 5;
                goto tail;
            }
            if (d < 40.0f) {
                cv->m_autoPilot.m_nCruiseSpeed = 0x12;
                goto tail;
            }
        } else {
            if (d < 10.0f) {
                cv->m_autoPilot.m_nCruiseSpeed = 0x1b;
                goto tail;
            }
            if (d < 20.0f) {
                cv->m_autoPilot.m_nCruiseSpeed = 0x1e;
                goto tail;
            }
        }
        cv->m_autoPilot.m_nCruiseSpeed = 0x22;
    } else if (mode == 1) {
        CVector* p = Pos_41e((CEntity*)v);
        q = FindPlayerCoors_560ce0(&tmp, -1);
        float dx = p->x - q->x, dy = p->y - q->y, dz = p->z - q->z;
        float d = sqrtf(dz * dz + dx * dx + dy * dy);
        if (FindPlayerVehicle(-1, false) == 0) {
            if (d < 20.0f) {
                cv->m_autoPilot.m_nCruiseSpeed = 5;
                goto tail;
            }
            if (d < 40.0f) {
                cv->m_autoPilot.m_nCruiseSpeed = 0xd;
                goto tail;
            }
        } else {
            if (d < 10.0f) {
                cv->m_autoPilot.m_nCruiseSpeed = 0xf;
                goto tail;
            }
            if (d < 20.0f) {
                cv->m_autoPilot.m_nCruiseSpeed = 0x16;
                goto tail;
            }
        }
        cv->m_autoPilot.m_nCruiseSpeed = 0x19;
    }
tail:
    if (FindPlayerVehicle(-1, false) == 0) {
        float* sp = &FindPlayerPed(-1)->m_vecMoveSpeed.x;
        float speed = sqrtf(sp[0] * sp[0] + sp[1] * sp[1] + sp[2] * sp[2]);
        if (speed < 0.07f) {
            CVector* p = Pos_41e((CEntity*)v);
            q = FindPlayerCoors_560ce0(&tmp, -1);
            float dx = q->x - p->x, dy = q->y - p->y, dz = q->z - p->z;
            if (sqrtf(dz * dz + dx * dx + dy * dy) < (float)30.0) {
                unsigned char b = cv->m_autoPilot.m_nCruiseSpeed;
                if (b > 9)
                    b = 10;
                cv->m_autoPilot.m_nCruiseSpeed = (char)b;
            }
        }
    }
}

// 0x41e650
// Scans the vehicle pool for cars close to v that are beside or behind it on its path (only while v moves)
// and sets their temp action (+0x3bb) and its end time (+0x3bc). Field meanings not yet known; draft.
void Func_41e650(CVehicle* veh) {
    CVehicle* v = veh;
    float speed = sqrtf(veh->m_vecMoveSpeed.x * veh->m_vecMoveSpeed.x + veh->m_vecMoveSpeed.y * veh->m_vecMoveSpeed.y);
    if (speed < (float)0.1f) return;
    float dirX = veh->m_vecMoveSpeed.x / speed;
    float dirY = veh->m_vecMoveSpeed.y / speed;
    unsigned now = gTimeMs;
    for (int i = gVehiclePool->size - 1; i >= 0; i--) {
        CVehicle* o = &gVehiclePool->objects[i];
        if ((gVehiclePool->GetFlagsByte(i) & 0x80) || o == 0) continue;
        int type = o->m_nVehicleType;
        if (type != 0 && type != 9) continue;
        unsigned char kind = o->m_typeStatus >> 3;
        if (kind != 2 && kind != 3) continue;
        if (o->m_nCreatedBy != 1 || (o->m_vehicleFlagBytes[0] & 1)) continue;
        CPed* drv = o->m_driver;
        if (drv && drv->m_createdBy != 1) continue;
        if (o == v || (o->m_vehicleFlagBytes[0] & 6) || (o->m_vehicleLowerFlagBytes[2] & 8)) continue;
        if (((CVehicleModelInfo*)gModelInfos[o->m_modelIndex])->m_nVehicleClass == 5) continue;

        // v's position is GetPosition (0x404b30), called at each use as in the original (5 calls); o's is inlined
        CVector* op = Pos_41e((CEntity*)o);
        float dz = v->GetPosition()->z - op->z;               // 0x41e78a
        if (dz < 0.0f)
            dz = v->GetPosition()->z - op->z;                 // 0x41e7c8
        else
            dz = -(v->GetPosition()->z - op->z);              // 0x41e7af
        if (dz >= (float)5.0) continue;
        float dx = op->x - v->GetPosition()->x;               // 0x41e7f1
        float dy = op->y - v->GetPosition()->y;               // 0x41e810
        float dist = sqrtf(dx * dx + dy * dy);
        if (!(dist < speed * (float)45.0 + (float)40.0)) continue;
        float oSpeed = sqrtf(o->m_vecMoveSpeed.x * o->m_vecMoveSpeed.x + o->m_vecMoveSpeed.y * o->m_vecMoveSpeed.y);
        if (!((float)0.05000000074505806 < oSpeed)) continue;

        float along = (dirY * dy + dirX * dx) / dist;
        float ovx = o->m_vecMoveSpeed.x, ovy = o->m_vecMoveSpeed.y;
        char act = o->m_autoPilot.m_nTempAction;
        // ahead of v's motion: the other car is moving toward v
        bool closing = dx * ovx + ovy * dy < (float)0.0;
        if (along <= (float)0.800000011920929) {
            if (closing && act != 1 && act != 0x18) {
                o->m_autoPilot.m_nTempAction = 1;
                o->m_autoPilot.m_nTempActionTime = now + 2000;
            }
        } else {
            CMatrix* om = o->m_matrix;
            float fwd = om->up.x * dirX + om->up.y * dirY;
            if (fwd > 0.7f || fwd < (float)-0.8999999761581421) {
                if (act != 0x14 && act != 0x15) {
                    if (dx * dirY - dy * dirX <= (float)0.0)
                        act = 0x15;
                    else
                        act = 0x14;
                    if (fwd < 0.0f)
                        act = (act == 0x14) + 0x14;
                    if (act == 0x15)
                        act = 1;
                    o->m_autoPilot.m_nTempAction = act;
                    o->m_autoPilot.m_nTempActionTime = now + 0x9c4;
                }
                if (kind != 0xc)
                    o->m_typeStatus = (char)((o->m_typeStatus & 7) | 0x18);
            } else if (closing && act != 1 && act != 0x18) {
                o->m_autoPilot.m_nTempAction = 1;
                o->m_autoPilot.m_nTempActionTime = now + 4000;
            }
        }
    }
}

// Vehicle fields: +0x20 random seed, +0x22 model, +0x36 status << 3, +0x3c (a time), +0x44 move speed,
// +0x3ac / +0x3b0 times (last moving), +0x3b9 driving style, +0x3ba mission, +0x3bb temp action, +0x3bc its
// end time, +0x3c0 / +0x3c4 stuck time / count, +0x3d0 cruise speed, +0x3d1, +0x3d4 speed factor, +0x3dd
// target distance, +0x3ec target coords, +0x41c target entity, +0x424 car recording slot, +0x428 bit 0,
// +0x42c bit 2, +0x42d bit 7, +0x42e bit 3, +0x460 driver, +0x494 steer angle, +0x4a4, +0x4dc stopped
// counter, +0x514, +0x594 (3: no AI)
// 0x41ea40
void UpdateSimpleBikeAI(CVehicle* veh) {
    CVehicle* v = veh;
    if (veh->m_autoPilot.m_vehicleRecordingId >= 0 && !gUseCarAI[veh->m_autoPilot.m_vehicleRecordingId])
        return;
    if (veh->m_nVehicleSubType == 3)
        return;
    if (veh->m_autoPilot.m_nCarMission == 0x3b && (WantedLevel_41e() < 3 || !FindPlayerVehicle(-1, false))) {
        veh->m_autoPilot.m_nCarMission = 0x16;
        veh->m_autoPilot.m_vecDestinationCoors.x = -6000.0f;
        veh->m_autoPilot.m_vecDestinationCoors.y = 10000.0f;
        veh->m_autoPilot.m_vecDestinationCoors.z = 500.0f;
    }
    if (veh->m_vehicleFlagBytes[0] & 1) {
        char m = veh->m_autoPilot.m_nCarMission;
        if (m == 4 || m == 2 || m == 5 || m == 3 || m == 0x2b || m == 0x2c || m == 0x36 || m == 0x37)
            veh->m_autoPilot.m_nCruiseSpeed = Func_41d940(v);
    }
    CVector t;
    float d;
    CVehicle* pv;
    switch (veh->m_typeStatus >> 3) {
        case 2:
        case 3:
        case 12:
            switch (veh->m_autoPilot.m_nCarMission) {
                case 2:
                case 4:
                    d = PlayerDist2D_41e(v);
                    if (!((float)veh->m_autoPilot.m_nStraightLineDistance > d)) {
                        if (!Func_41dc50_41e(Func_560df0_41e(-1), v) || !(40.0f > d))
                            goto think;
                    }
                    veh->m_autoPilot.m_nCarMission = veh->m_autoPilot.m_nCarMission == 2 ? 3 : 5;
                    goto siren;
                case 3:
                case 5: {
                    bool five = veh->m_autoPilot.m_nCarMission == 5;
                    double slow = five ? 0.04f : 0.05f;
                    d = PlayerDist2D_41e(v);
                    if ((float)Func_41ce30(v) < d) {
                        if (!Func_4317b0_41e((CEntity*)v, FindPlayerCoors_560ce0(&t, -1), 1, 0)) {
                            veh->m_autoPilot.m_nCarMission = five ? 4 : 2;
                            veh->m_hornTimer = 0;
                            veh->m_vehicleLowerFlagBytes[1] &= 0x7f;
                        }
                    } else {
                        if (!five && FindPlayerVehicle(-1, false) && v->HasCollidedWith((CEntity*)FindPlayerVehicle(-1, false)) && veh->m_autoPilot.m_nTempAction != 7 && veh->m_autoPilot.m_nTempAction != 8) {
                            float sp = SpeedMag_41e(FindPlayerVehicle(-1, false));
                            veh->m_autoPilot.m_nTempAction = 3;
                            veh->m_autoPilot.m_nTempActionTime = sp < 0.05f ? gTimeMs + 800 : gTimeMs + 50;
                        }
                        if (FindPlayerVehicle(-1, false) && SpeedMag_41e(FindPlayerVehicle(-1, false)) < slow)
                            veh->m_nCopsInCarTimer = (unsigned short)(int)(veh->m_nCopsInCarTimer + gTimeStep * 16.666666f);
                        else
                            veh->m_nCopsInCarTimer = 0;
                        pv = FindPlayerVehicle(-1, false);
                        if (!pv || FindPlayerVehicle(-1, false)->IsUpsideDown() || (SpeedMag_41e(FindPlayerVehicle(-1, false)) < slow && veh->m_nCopsInCarTimer > 2500)) {
                            if (!(veh->m_vehicleFlagBytes[0] & 1))
                                goto common;
                            if ((veh->m_modelIndex != 0x1b0 || veh->m_randomSeed > 10000) && d < 10.0f)
                                StopCar_41e(v);
                        }
                    }
                    if (!(veh->m_vehicleFlagBytes[0] & 1))
                        goto common;
                    Func_41e360_41e(v);
                    Func_41ce70(v);
                    break;
                }
                case 8:
                    if (Dist2D_41e(&v->m_autoPilot.m_vecDestinationCoors, Pos_41e((CEntity*)v)) < (float)veh->m_autoPilot.m_nStraightLineDistance)
                        veh->m_autoPilot.m_nCarMission = 9;
                    break;
                case 9:
                case 0xd: {
                    bool nine = veh->m_autoPilot.m_nCarMission == 9;
                    d = Dist2D_41e(&v->m_autoPilot.m_vecDestinationCoors, Pos_41e((CEntity*)v));
                    if (d < (nine ? 3.0f : 1.0f)) {
                        veh->m_autoPilot.m_nCarMission = 0;
                        veh->m_autoPilot.m_nTempAction = 0;
                        if (!nine && (veh->m_vehicleLowerFlagBytes[0] & 4)) {
                            Func_41d610_41e(v);
                            veh->m_vehicleLowerFlagBytes[0] &= 0xfb;
                        }
                    } else if ((float)veh->m_autoPilot.m_nStraightLineDistance + 5.0 < d && (gFrameCounter & 7) == 0) {
                        veh->m_autoPilot.m_nTempAction = 0;
                        veh->m_autoPilot.m_nCarMission = (Func_4317b0_41e((CEntity*)v, &v->m_autoPilot.m_vecDestinationCoors, 1, 0) != 0) + (nine ? 8 : 0xc);
                    }
                    break;
                }
                case 10:
                case 0x1b:
                case 0x1c:
                    break;
                case 0xc:
                    if (Dist2D_41e(&v->m_autoPilot.m_vecDestinationCoors, Pos_41e((CEntity*)v)) < (float)veh->m_autoPilot.m_nStraightLineDistance)
                        veh->m_autoPilot.m_nCarMission = 0xd;
                    break;
                // near (mission + 1) / far (mission - 1) pairs on the target entity
                case 0xf:
                case 0x11:
                case 0x34:
                case 0x36:
                case 0x3d: {
                    CEntity* e = veh->m_autoPilot.m_TargetEntity;
                    if (!e)
                        goto clear;
                    if (Dist2D_41e(Pos_41e(e), Pos_41e((CEntity*)v)) < (float)veh->m_autoPilot.m_nStraightLineDistance) {
                        char m = veh->m_autoPilot.m_nCarMission;
                        veh->m_autoPilot.m_nCarMission = m == 0x3d ? 0x3c : m + 1;
                        if (m == 0x11 && v->UsesSiren())
                            veh->m_vehicleLowerFlagBytes[1] |= 0x80;
                    }
                    break;
                }
                case 0x10: {
                    if (!veh->m_autoPilot.m_TargetEntity) {
                        veh->m_autoPilot.m_nCarMission = 1;
                        break;
                    }
                    if (veh->m_autoPilot.m_TargetEntity == FindPlayerVehicle(-1, false))
                        Func_41ce70(v);
                    CEntity* e = veh->m_autoPilot.m_TargetEntity;
                    if (Dist2D_41e(Pos_41e(e), Pos_41e((CEntity*)v)) > (float)Func_41ce30(v)) {
                        veh->m_autoPilot.m_nCarMission = 0xf;
                        JoinCarWithRoadSystem(v);
                    } else if (v->HasCollidedWith(e) && SpeedMag_41e(v) < 0.04f) {
                        veh->m_autoPilot.m_nTempAction = 3;
                        veh->m_autoPilot.m_nTempActionTime = gTimeMs + 800;
                    }
                    break;
                }
                case 0x12:
                case 0x35:
                case 0x37:
                case 0x3c: {
                    CEntity* e = veh->m_autoPilot.m_TargetEntity;
                    if (!e)
                        goto clear;
                    if ((float)Func_41ce30(v) < Dist2D_41e(Pos_41e(e), Pos_41e((CEntity*)v))) {
                        char m = veh->m_autoPilot.m_nCarMission;
                        if (m == 0x12) {
                            veh->m_vehicleLowerFlagBytes[1] &= 0x7f;
                            veh->m_autoPilot.m_nCarMission = 0x11;
                            veh->m_hornTimer = 0;
                        } else
                            veh->m_autoPilot.m_nCarMission = m == 0x3c ? 0x3d : m - 1;
                        JoinCarWithRoadSystem(v);
                    }
                    break;
                }
                case 0x15:
                    if (!(veh->m_vehicleFlagBytes[0] & 1))
                        goto common;
                    if (!FindPlayerVehicle(-1, false))
                        veh->m_autoPilot.m_nCarMission = 0x40;
                    Func_41da40(v);
                    Func_41ce70(v);
                    break;
                case 0x18:
                    if (Dist2D_41e(&v->m_autoPilot.m_vecDestinationCoors, Pos_41e((CEntity*)v)) < 1.5f)
                        veh->m_autoPilot.m_nCarMission = 0x19;
                    Func_41ce70(v);
                    break;
                case 0x19:
                    d = PlayerDist2D_41e(v);
                    if (d < 13.0) {
                        Func_41d610_41e(v);
                        veh->m_autoPilot.m_nCruiseSpeed = 0;
                        veh->m_autoPilot.m_nCarMission = 0xb;
                    }
                    if (d <= 70.0f && !((char)FindPlayerWanted(-1)->m_Flags & 4)) {
                        if (!(veh->m_vehicleFlagBytes[0] & 1))
                            goto common;
                        if (WantedLevel_41e() != 0 && !((char)FindPlayerWanted(-1)->m_Flags & 7) && !Func_760870())
                            break;
                    }
                    Func_41d610_41e(v);
                    veh->m_autoPilot.m_nCruiseSpeed = 0;
                    veh->m_autoPilot.m_nCarMission = 0xb;
                    break;
                case 0x1a: {
                    CVector* p = Pos_41e((CEntity*)v);
                    float dx = FindPlayerCoors_560ce0(&t, -1)->x - p->x;
                    float dy = FindPlayerCoors_560ce0(&t, -1)->y - Pos_41e((CEntity*)v)->y;
                    float l = sqrt(dy * dy + dx * dx);
                    if (l < 0.001f)
                        l = 0.001f;
                    if (!FindPlayerVehicle(-1, false) || 0.05f < dx / l * FindPlayerSpeed(-1)->x + FindPlayerSpeed(-1)->y * (dy / l))
                        veh->m_autoPilot.m_nCarMission = 5;
                    Func_41ce70(v);
                    break;
                }
                case 0x1d:
                case 0x1e:
                case 0x1f:
                case 0x20:
                    if (veh->m_autoPilot.m_nStraightLineDistance < 0xf0) {
                        d = PlayerDist2D_41e(v);
                        if ((float)Func_41ce30(v) < d && !Func_4317b0_41e((CEntity*)v, FindPlayerCoors_560ce0(&t, -1), 1, 0))
                            veh->m_autoPilot.m_nCarMission += 0x24;
                    }
                    break;
                case 0x2b:
                    d = PlayerDist2D_41e(v);
                    if (!(d < (float)veh->m_autoPilot.m_nStraightLineDistance))
                        goto think;
                    veh->m_autoPilot.m_nCarMission = 0x2c;
                    goto siren;
                case 0x2c:
                    d = PlayerDist2D_41e(v);
                    if ((float)Func_41ce30(v) < d) {
                        if (!Func_4317b0_41e((CEntity*)v, FindPlayerCoors_560ce0(&t, -1), 1, 0)) {
                            veh->m_vehicleLowerFlagBytes[1] &= 0x7f;
                            veh->m_autoPilot.m_nCarMission = 0x2b;
                            veh->m_hornTimer = 0;
                        }
                    } else {
                        if (FindPlayerVehicle(-1, false) && SpeedMag_41e(FindPlayerVehicle(-1, false)) < 0.05f)
                            veh->m_nCopsInCarTimer += (unsigned short)Func_41cbe0();
                        else
                            veh->m_nCopsInCarTimer = 0;
                        float lim = veh->m_modelIndex == 0x20b ? 20000.0f : 2500.0f;
                        if (!FindPlayerVehicle(-1, false) || FindPlayerVehicle(-1, false)->IsUpsideDown() || lim < (float)veh->m_nCopsInCarTimer) {
                            if ((veh->m_vehicleFlagBytes[0] & 1) && d < 10.0f) {
                                StopCar_41e(v);
                                goto done2c;
                            }
                        }
                        CPed* drv = veh->m_driver;
                        if (veh->m_modelIndex == 0x20b && drv) {
                            CTask* task = drv->m_intelligence->m_TaskMgr.primary[3];
                            if (!task || task->GetTaskType() != 0xf4 || (!((CTaskComplexSequence*)task)->HasTaskOfType(0x2bd) && !((CTaskComplexSequence*)task)->HasTaskOfType(0x3fe))) {
                                CTaskComplexSequence* seq = new CTaskComplexSequence();
                                seq->AddTask(new CTaskComplexEnterCarAsDriver(v));
                                seq->AddTask(new CTaskSimpleGangDriveBy((CEntity*)FindPlayerPed(-1), 0, 50.0f, 0x32, 8, 0));
                                CEventScriptCommand ev(3, (CTask*)seq, false);
                                veh->m_driver->GetIntelligence()->GetEventGroup()->Add(&ev, false);
                                veh->m_driver->SetCurrentWeapon(0x16);
                            }
                        }
                    }
                done2c:
                    if (veh->m_vehicleFlagBytes[0] & 1)
                        Func_41e360_41e(v);
                    Func_41ce70(v);
                    break;
                case 0x40:
                    if (!(veh->m_vehicleFlagBytes[0] & 1))
                        goto common;
                    if (FindPlayerVehicle(-1, false))
                        veh->m_autoPilot.m_nCarMission = 0x15;
                    veh->m_autoPilot.m_nCruiseSpeed = 10;
                    Func_41ce70(v);
                    break;
                case 0x41:
                case 0x42:
                case 0x43:
                case 0x44:
                    d = PlayerDist2D_41e(v);
                    if (d < (float)veh->m_autoPilot.m_nStraightLineDistance)
                        veh->m_autoPilot.m_nCarMission -= 0x24;
                    break;
                default: {
                    if (!(veh->m_vehicleFlagBytes[0] & 1))
                        goto common;
                    if (WantedLevel_41e() <= 0 || Func_760870())
                        break;
                    CVector* p = Pos_41e((CEntity*)v);
                    float a = FindPlayerCoors_560ce0(&t, -1)->x - p->x;
                    if (!(a >= 0.0))
                        a = -a;
                    if (a <= 10.0) {
                        p = Pos_41e((CEntity*)v);
                        a = FindPlayerCoors_560ce0(&t, -1)->y - p->y;
                        if (!(a >= 0.0))
                            a = -a;
                        if (a <= 10.0) {
                            if (veh->m_autoPilot.m_nCarMission == 1) {
                                if ((veh->m_typeStatus & 0xf8) != 0x60)
                                    veh->m_typeStatus = (veh->m_typeStatus & 7) | 0x18;
                                StopCar_41e(v);
                            }
                            break;
                        }
                    }
                    veh->m_autoPilot.m_nCruiseSpeed = Func_41d940(v);
                    if ((veh->m_typeStatus & 0xf8) != 0x60)
                        veh->m_typeStatus = (veh->m_typeStatus & 7) | 0x18;
                    unsigned char m;
                    if (v->Func_70b040() == 4)
                        m = FindPoliceBoatMissionForWantedLevel();
                    else if (v->Func_70b040() == 2) {
                        veh->m_autoPilot.m_nCarMission = 0x2b;
                        veh->m_autoPilot.m_nTempAction = 0;
                        veh->m_autoPilot.m_nCarDrivingStyle = 2;
                        break;
                    } else
                        m = Func_41d880();
                    veh->m_autoPilot.m_nCarMission = m;
                    veh->m_autoPilot.m_nTempAction = 0;
                    veh->m_autoPilot.m_nCarDrivingStyle = 2;
                    break;
                }
                siren:
                    if (v->UsesSiren())
                        veh->m_vehicleLowerFlagBytes[1] |= 0x80;
                think:
                    Func_41ce70(v);
                    break;
            }
            break;
        case 4:
        case 5:
            veh->m_autoPilot.m_nCruiseSpeed = 0;
        clear:
            veh->m_autoPilot.m_nCarMission = 0;
            break;
    }
    if ((veh->m_vehicleFlagBytes[0] & 1) && WantedLevel_41e() > 0 && Func_760880()) {
        Func_41d610_41e(v);
        veh->m_autoPilot.m_nCruiseSpeed = 0;
        veh->m_autoPilot.m_nCarMission = 0;
    }
common:
    {
        float sp2 = veh->m_vecMoveSpeed.x * veh->m_vecMoveSpeed.x + veh->m_vecMoveSpeed.y * veh->m_vecMoveSpeed.y;
        if (sp2 > 0.0025000002f) {
            veh->m_autoPilot.m_nTimeSwitchedToRealPhysics = gTimeMs;
            veh->m_autoPilot.m_nTimeToStartMission = gTimeMs;
        }
        char m = veh->m_autoPilot.m_nCarMission;
        // stuck: a reversing / turning temp action, more often when stuck again within 10 s
        if (!veh->m_autoPilot.m_nTempAction && m && m != 0xb && m != 6 && veh->m_autoPilot.m_nCruiseSpeed && m != 0x1b && m != 0x1c && m != 0x1d && m != 0x1e && m != 0x1f && m != 0x20 && m != 0x35) {
            if (gTimeMs - veh->m_lastCollisionTime > 500)
                veh->m_autoPilot.m_nTimeToStartMission = gTimeMs;
            if (sp2 < 0.000144f) {
                char style = veh->m_autoPilot.m_nCarDrivingStyle;
                int lim = 1000;
                if (style == 0 || style == 4)
                    lim = ((veh->m_randomSeed & 0xf) + 0x28) * 500;
                if ((int)(gTimeMs - veh->m_autoPilot.m_nTimeToStartMission) > lim) {
                    if (gTimeMs < veh->m_autoPilot.m_LastUpdateTimeMs + 10000)
                        veh->m_autoPilot.m_ucTempActionMode = (veh->m_autoPilot.m_ucTempActionMode + 1) % 4;
                    else
                        veh->m_autoPilot.m_ucTempActionMode = 0;
                    veh->m_autoPilot.m_LastUpdateTimeMs = gTimeMs;
                    if (m == 1 && veh->m_nCreatedBy != 2 && !(veh->m_vehicleLowerFlagBytes[2] & 8)) {
                        veh->m_autoPilot.m_nTempActionTime = gTimeMs + 700;
                        veh->m_autoPilot.m_nTempAction = 3;
                    } else
                        switch (veh->m_autoPilot.m_ucTempActionMode) {
                            case 0:
                                veh->m_autoPilot.m_nTempAction = 3;
                                veh->m_autoPilot.m_nTempActionTime = gTimeMs + 1500;
                                break;
                            case 1:
                                veh->m_autoPilot.m_nTempActionTime = gTimeMs + 4000;
                                veh->m_autoPilot.m_nTempAction = 3;
                                break;
                            case 2:
                                veh->m_autoPilot.m_nTempActionTime = gTimeMs + 2500;
                                veh->m_autoPilot.m_nTempAction = 0xd;
                                break;
                            case 3:
                                veh->m_autoPilot.m_nTempAction = 0xe;
                                veh->m_autoPilot.m_nTempActionTime = gTimeMs + 2500;
                                break;
                        }
                    veh->m_autoPilot.m_nTimeToStartMission = gTimeMs;
                    if (veh->m_nCreatedBy == 1 && (style == 0 || style == 1 || style == 4 || style == 6))
                        veh->m_autoPilot.m_nCarDrivingStyle = 2;
                    if ((veh->m_typeStatus & 0xf8) == 0x10)
                        veh->m_typeStatus = (veh->m_typeStatus & 7) | 0x18;
                    v->PlayCarHorn();
                }
            }
        }
    }
    if (!(veh->m_randomSeed & 7) && gTimeMs - veh->m_autoPilot.m_nTimeSwitchedToRealPhysics > 30000 && gPrevTimeInMs - veh->m_autoPilot.m_nTimeSwitchedToRealPhysics <= 30000 && veh->m_autoPilot.m_nCarMission == 1 && !Func_4a38e0(v)) {
        SlowVehicleAtPathNode(v);
        veh->m_autoPilot.m_nCarDrivingStyle = 2;
        veh->m_autoPilot.m_nTempAction = 3;
        veh->m_autoPilot.m_nTempActionTime = gTimeMs + 400;
    }
    if ((veh->m_vehicleFlagBytes[0] & 1) && (veh->m_autoPilot.m_nCarMission == 2 || veh->m_autoPilot.m_nCarMission == 3) && FindPlayerVehicle(-1, false) && FindPlayerVehicle(-1, false)->Func_70b040() == 2)
        veh->m_autoPilot.m_nCarMission = 4;
    if (-0.7f > veh->m_matrix->at.z) {
        veh->m_autoPilot.m_nTempAction = 1;
        veh->m_autoPilot.m_nTempActionTime = gTimeMs + 1000;
    }
    // chasing the player: overtaking moves while the player is faster
    if ((!veh->m_autoPilot.m_nTempAction || veh->m_autoPilot.m_nTempAction == 0x17)) {
        switch (veh->m_autoPilot.m_nCarMission) {
            case 2:
            case 3:
            case 4:
            case 5:
            case 0x2b:
            case 0x2c: {
                if (!FindPlayerVehicle(-1, false))
                    break;
                CMatrix* pm = (*(CMatrix **)&FindPlayerVehicle(-1, false)->m_matrix);
                CVector pf = pm->up;
                pf.z = 0.0f;
                pf.Normalise();
                CVector vf;
                v->GetForward(&vf);
                vf.z = 0.0f;
                vf.Normalise();
                CMatrix* vm = veh->m_matrix;
                if (FindPlayerSpeed(-1)->Magnitude() > SpeedMag_41e(v) && FindPlayerSpeed(-1)->Magnitude() > 0.1f && (*(CMatrix **)&FindPlayerVehicle(-1, false)->m_matrix)->up.y * vm->up.y + vm->up.x * pm->up.x > 0.0) {
                    CVector* p = Pos_41e((CEntity*)v);
                    double px = p->x;
                    float dx = (float)(px - FindPlayerCoors_560ce0(&t, -1)->x);
                    double py = Pos_41e((CEntity*)v)->y;
                    float dy = (float)(py - FindPlayerCoors_560ce0(&t, -1)->y);
                    float sx = FindPlayerSpeed(-1)->x;
                    float sy = FindPlayerSpeed(-1)->y;
                    double dot = dx * sx + dy * sy;
                    double half = sqrt(dx * dx + dy * dy) * 0.5;
                    if ((float)sqrt((double)sx * sx + (double)sy * sy) * half < dot) {
                        CVector* q = Pos_41e((CEntity*)v);
                        CVector* c = FindPlayerCoors_560ce0(&t, -1);
                        CVector diff;
                        diff.x = c->x - q->x;
                        diff.y = c->y - q->y;
                        diff.z = c->z - q->z;
                        if (diff.Magnitude() > 12.0f) {
                            veh->m_autoPilot.m_nTempAction = 1;
                            veh->m_autoPilot.m_nTempActionTime = gTimeMs + 250;
                        }
                        q = Pos_41e((CEntity*)v);
                        c = FindPlayerCoors_560ce0(&t, -1);
                        diff.x = c->x - q->x;
                        diff.y = c->y - q->y;
                        diff.z = c->z - q->z;
                        if (diff.Magnitude() < 20.0f && vf.x * pf.x + pf.y * vf.y + vf.z * pf.z > 0.8f && FindPlayerSpeed(-1)->Magnitude() > 0.6f && FindPlayerSpeed(-1)->Magnitude() - 0.2f > SpeedMag_41e(v)) {
                            veh->m_autoPilot.m_nTempAction = 0x17;
                            veh->m_autoPilot.m_nTempActionTime = gTimeMs + 250;
                            CVector* s = FindPlayerSpeed(-1);
                            float ox = s->x * 120.0, oy = 120.0 * s->y;
                            c = FindPlayerCoors_560ce0(&t, -1);
                            float tx = ox + c->x, ty = c->y + oy;
                            q = Pos_41e((CEntity*)v);
                            double a = GetATanOfXY(tx - q->x, ty - q->y);
                            float ang = (float)(a - GetATanOfXY(vm->up.x, veh->m_matrix->up.y));
                            while (ang < -PI)
                                ang = (ang + TWO_PI);
                            while (ang > PI)
                                ang = (ang - TWO_PI);
                            float lim = Func_429a70_41e(v);
                            if (ang < -lim)
                                ang = -lim;
                            if (ang > lim)
                                ang = lim;
                            veh->m_steerAngle = ang;
                        }
                    }
                }
                if (vf.x * pf.x + pf.y * vf.y + vf.z * pf.z < -0.8f && FindPlayerSpeed(-1)->Magnitude() > 0.3f) {
                    CVector* q = Pos_41e((CEntity*)v);
                    CVector* c = FindPlayerCoors_560ce0(&t, -1);
                    CVector diff;
                    diff.x = c->x - q->x;
                    diff.y = c->y - q->y;
                    diff.z = c->z - q->z;
                    if (diff.Magnitude() < 45.0f) {
                        q = Pos_41e((CEntity*)v);
                        c = FindPlayerCoors_560ce0(&t, -1);
                        diff.x = c->x - q->x;
                        diff.y = c->y - q->y;
                        diff.z = c->z - q->z;
                        float side = DotProduct(diff, ((CPlaceable*)v)->GetRight());
                        if (SpeedMag_41e(v) > 0.5f) {
                            if (fabs(side) < 15.0)
                                veh->m_autoPilot.m_nTempAction = side >= 0.0f ? 5 : 4;
                            veh->m_autoPilot.m_nTempActionTime = gTimeMs + 2000;
                        }
                    }
                }
                break;
            }
        }
    }
    if ((veh->m_vehicleLowerFlagBytes[1] & 0x80) && (unsigned char)(veh->m_randomSeed ^ rand()) == 0xad)
        veh->m_hornTimer = 0x2d;
    float target = 1.0f;
    if (veh->m_autoPilot.m_nCarMission == 1)
        target = GetFactor((unsigned char)veh->m_autoPilot.field_41);
    float step = gTimeStep * 0.01f;
    float diff = veh->m_autoPilot.m_SpeedMult - target;
    if (diff < 0.0f)
        diff = -diff;
    if (step <= diff)
        target = veh->m_autoPilot.m_SpeedMult <= target ? step + veh->m_autoPilot.m_SpeedMult : veh->m_autoPilot.m_SpeedMult - step;
    veh->m_autoPilot.m_SpeedMult = target;
    // braking for (or in) aircraft and boats: the player's vehicle kind against ours
    if ((veh->m_vehicleFlagBytes[0] & 1) && WantedLevel_41e() > 0) {
        bool air = false, boat = false;
        if (FindPlayerVehicle(-1, false)) {
            if (FindPlayerVehicle(-1, false)->Func_70b040() == 1 || FindPlayerVehicle(-1, false)->Func_70b040() == 2)
                air = true;
            boat = FindPlayerVehicle(-1, false)->Func_70b040() == 4;
        } else if (FindPlayerPed(-1)->m_intelligence->GetTaskSwim())
            boat = true;
        else
            air = true;
        if (air) {
            if (v->Func_70b040() == 4) {
                veh->m_autoPilot.m_nTempAction = 1;
                veh->m_autoPilot.m_nTempActionTime = gTimeMs + 1000;
            }
        } else if (boat) {
            if (v->Func_70b040() == 1 || v->Func_70b040() == 2) {
                veh->m_autoPilot.m_nTempAction = 1;
                veh->m_autoPilot.m_nTempActionTime = gTimeMs + 1000;
            }
        }
    }
    // every 16 frames, random cars while wanted: cruise speed 10 less one per nearby cop / gang ped
    if ((gFrameCounter & 0xf) == 0xe && (veh->m_vehicleFlagBytes[0] & 1) && ((veh->m_typeStatus >> 3) == 2 || (veh->m_typeStatus >> 3) == 3) && veh->m_autoPilot.m_nCarMission == 1 && veh->m_nVehicleSubType == 0 && g_c98fcc) {
        int n = 0;
        for (int i = gPedPool->size; i;) {
            i--;
            if (gPedPool->GetFlagsByte(i) & 0x80)
                continue;
            CPed* p = ((CPed*)(&gPedPool->objects[i]));
            if (!p)
                continue;
            int type = p->m_pedType;
            if (type < 7 || type > 0x11)
                continue;
            CVector* pp = Pos_41e((CEntity*)p);
            CVector* vp = ((CPlaceable*)v)->GetPosition();
            CVector dd;
            dd.x = vp->x - pp->x;
            dd.y = vp->y - pp->y;
            dd.z = vp->z - pp->z;
            if (dd.Magnitude() < 10.0f)
                n++;
        }
        int c = 10 - n;
        if (c < 1)
            c = 1;
        veh->m_autoPilot.m_nCruiseSpeed = c;
    }
}

// 0x4218a0
float Func_4218a0(float x) { return asinf(x); } // calls __CIasin (0x8545b0)

// 0x4218c0
float Func_4218c0(float x) { return atanf(x); }

// 0x4218e0
float Func_4218e0(float arg0, float arg1) {
    // atan2 inline: the original calls the CRT atan2 directly here (0x634b00 is the same code as a separate function)
    return atan2(arg0, arg1);
}

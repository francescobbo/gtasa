// units.txt row 0x6882d0-0x68861a: CTaskGangHassleVehicle (its slots 8, 9 and 10 at 0x6884c0, 0x68dea0 and
// 0x68c370; the deleting dtor at 0x68c340). Class names from RTTI; slot names are placeholders.
#include "Task.h"
#include "Referenced.h"
#include "Ped.h"
#include "Vehicle.h"
#include "tasks/TaskComplexClasses.h"
#include <new>
#include "BaseModelInfo.h"

// 0x6882d0
CTaskGangHassleVehicle::CTaskGangHassleVehicle(CReferenced* veh, int unused, char a, float r1, float r2) {
    field_38 = 0;
    field_3c = 0;
    field_40 = 0;
    field_41 = 0;
    field_1c = r1;
    field_20 = r2;
    field_10 = veh;
    field_14 = -1;
    field_18 = a;
    field_30 = 0;
    field_34 = 0;
    if (veh)
        veh->AddReference(&field_10);
}

// 0x688360
int CTaskGangHassleVehicle::GetTaskType() { return 1205; }

struct CVehicleSeat_688 { void Func_70dd60(int seat, bool taken); }; // 0x70dd60 bit `seat` of +0x51b set (else toggled)
extern const char g_8baa88_688[];             // 0x8baa88 "gangs"
int GetAnimBlockIndex(const char* name);  // 0x4ddac0
void RemoveAnimBlockRef(int i);           // 0x4de160
// 0x688370
CTaskGangHassleVehicle::~CTaskGangHassleVehicle() {
    if (field_10) {
        if (field_14 > -1)
            ((CVehicleSeat_688*)field_10)->Func_70dd60(field_14, false);
        if (field_10)
            field_10->RemoveReference(&field_10);
    }
    if (field_34)
        field_34->RemoveReference(&field_34);
    if (field_30) {
        RemoveAnimBlockRef(GetAnimBlockIndex(g_8baa88_688));
        field_30 = 0;
    }
}

// 0x688410
CTask* CTaskGangHassleVehicle::Clone() { return new CTaskGangHassleVehicle(field_10, 0, field_18, field_1c, field_20); }

extern float g_9484d4; // 0x9484d4 1.0
extern int g_8ba7a4;   // 0x8ba7a4 (999999)
extern int g_8ba7a8;   // 0x8ba7a8 (1000)
struct CTrackEntityInit_688 { CTrackEntityInit_688(CReferenced* e, CVector off, char a, int b, float r1, float r2, char c); }; // 0x687b20 CTaskComplexTrackEntity (0x58)
// slot 8: none while fleeing (0x38f) or without the vehicle; the vehicle's health (+0x4c0) under 250:
// flee it; else track it at +0x24 unless already at 0x4bc / 0x39d
// 0x6884c0
void* CTaskGangHassleVehicle::CreateNextSubTask(void* p) {
    if (!field_10)
        return 0;
    if (m_pSubTask && m_pSubTask->GetTaskType() == 0x38f)
        return 0;
    if (((CVehicle*)field_10)->m_fHealth < 250.0)
        return new CTaskComplexSmartFleeEntity(field_10, 0, 30.0f, g_8ba7a4, g_8ba7a8, g_9484d4);
    if (m_pSubTask && m_pSubTask->GetTaskType() == 0x4bc || m_pSubTask && m_pSubTask->GetTaskType() == 0x39d)
        return 0;
    void* m = CTask::operator new(0x58);
    return m ? (void*)::new (m) CTrackEntityInit_688(field_10, field_24, 1, -1, 10.0f, 40.0f, 1) : 0;
}

struct CVehicleSeatFree_688 { int Func_70dd10(); };        // 0x70dd10 a free seat (-1: none)
extern CBaseModelInfo* gModelInfos[];                             // 0xb12818
int RandomRange(int lo, int hi);                        // 0x407320
extern unsigned gTimeMs;                               // 0xc0fd74 game time (ms)
struct CLeaveCarInit_688 { CLeaveCarInit_688(void* veh, int a, int b, char c, char d); }; // 0x65f0d0 CTaskComplexLeaveCar (0x34)
// slot 9: notes the driver (+0x460); only for vehicles at most 4 x 8 (the col model's box), with a free
// seat (taken); a timer of 150-250 s; a leave car first when in one, else slot 8
// 0x68dea0
void* CTaskGangHassleVehicle::CreateFirstSubTask(void* p) {
    CPed* ped = (CPed*)p;
    if (!field_10)
        return 0;
    field_34 = (CReferenced*)((CVehicle*)field_10)->m_driver;
    if (field_34)
        field_34->AddReference(&field_34);
    char* col = (*(char **)&gModelInfos[((CEntity*)field_10)->m_modelIndex]->m_pColModel);
    CVector bmin = *(CVector*)col;
    CVector bmax = *(CVector*)(col + 0xc);
    if (bmax.x - bmin.x > 4.0)
        return 0;
    if (bmax.y - bmin.y > 8.0)
        return 0;
    field_14 = ((CVehicleSeatFree_688*)field_10)->Func_70dd10();
    if (field_14 == -1)
        return 0;
    ((CVehicleSeat_688*)field_10)->Func_70dd60(field_14, true);
    Func_68cdc0();
    field_31 = 0;
    ((CPed*)ped)->ReleaseHeldEntity(1);
    unsigned now = gTimeMs;
    int t = RandomRange(150000, 250000);
    field_38 = now;
    field_3c = t;
    field_40 = 1;
    if ((ped->field_46c & 0x100) && ped->field_58c) {
        void* m = CTask::operator new(0x34);
        return m ? (void*)::new (m) CLeaveCarInit_688((void*)ped->field_58c, 0, 0, 1, 0) : 0;
    }
    return CreateNextSubTask(ped);
}

// (in unit_688710's range; emitted here with the vtable)
// 0x68c340 target: ??_GCTaskGangHassleVehicle@@UAEPAXI@Z

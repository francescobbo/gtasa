// Boundary: unproven: dominant class CMoveTargetData (2 functions); also CPointRoute::CopyFrom and a vehicle anim-group helper, kept whole.
// 0x65d753-0x65d940: trivial functions
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "tasks/TaskComplexClasses.h"
#include "VehicleAnimGroup.h"
#include "PointRoute.h"
#include "MoveTargetData.h"


// the anim of a vehicle anim group
// 0x65d7f0
int CVehicleAnimGroupData::GetAnimGroup(int group, int animation) { return gVehicleAnimGroups[group].GetDoorAnimIndex(animation); }

// 0x65d810
unsigned char UsesTruckDriveAnims(int group) { return gVehicleAnimGroups[group].useTruckDriveAnims != 0; }

// 0x65d830
void CMoveTargetData::DeadCode_65d830(int a0) { field_24 = a0; }

// 0x65d870
void CPointRoute::CopyFrom_65d870(const CPointRoute& source) {
    count = source.count;
    for (int i = 0; i < count; ++i)
        points[i] = source.points[i];
}

// 0x65d8b0
int CMoveTargetData::DeadCode_65d8b0() const { return field_34; }

// 0x65d8c0
void CMoveTargetData::DeadCode_65d8c0(int a0) { field_34 = a0; }

// 0x65d8d0
void CMoveTargetData::DeadCode_65d8d0(CMoveTargetData* p0) {
    field_38 = p0->field_0;
    field_3c = p0->field_4;
    field_40 = p0->field_8;
}

// 0x65d900
unsigned char CMoveTargetData::DeadCode_65d900() const { return field_49; }

// 0x65d910
void CMoveTargetData::DeadCode_65d910() { field_48 = 1; }

// 0x65d920
void CMoveTargetData::DeadCode_65d920() { field_12 = 1; }

// 0x65d930
unsigned char CMoveTargetData::DeadCode_65d930() const { return field_1c; }

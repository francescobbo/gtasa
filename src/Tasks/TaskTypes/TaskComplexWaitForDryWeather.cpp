// 0x654b70-0x654c76: trivial virtual overrides
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Task.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include "Weather.h"


// 0x654b70
CTaskComplexWaitForDryWeather::CTaskComplexWaitForDryWeather() {}

// 0x654b90
int CTaskComplexWaitForDryWeather::GetTaskType() { return 236; }

// 0x654bb0
CTask* CTaskComplexWaitForDryWeather::CreateNextSubTask(CPed* p) {
    if (!(gRain >= 0.20000000298023224)) return 0;
    return CreateFirstSubTask(p);
}


// CTaskSimpleStandStill's ctor: the original's body (0x651550, Tasks/TaskTypes/TaskSimpleDie.cpp) is inlined here (no call); our
// split units can't share a TU, so it is inline in this one (as in Tasks/TaskTypes/TaskComplexUseMobilePhone.cpp)
inline CTaskSimpleStandStill::CTaskSimpleStandStill(int time, bool looped, bool idle, float blend)
    : field_8(time), field_18(looped), ends_with_idle_anim(idle), blend_delta(blend) {}

// 0x654be0
CTask* CTaskComplexWaitForDryWeather::CreateFirstSubTask(CPed* p) {
    return new CTaskSimpleStandStill(1000, false, false, 8.0f);
}

// 0x654c70
CTask* CTaskComplexWaitForDryWeather::ControlSubTask(CPed* p) { return m_pSubTask; }

// 0x65b9a0 target: ??_GCTaskComplexWaitForDryWeather@@UAEPAXI@Z

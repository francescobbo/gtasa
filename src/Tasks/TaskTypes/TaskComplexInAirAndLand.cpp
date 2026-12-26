// 0x6a43e5-0x6a4440: trivial virtual overrides.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "Task.h"
#include "tasks/TaskComplexClasses.h"

// 0x6a43f0
CTaskComplexInAirAndLand::CTaskComplexInAirAndLand(char a0, char a1) {
    m_bUsingJumpGlide = a0;
    m_bUsingFallGlide = a1;
    m_bInvalidClimb = 0;
}

// 0x6a4420
int CTaskComplexInAirAndLand::GetTaskType() { return 240; }

// 0x4936b0-0x4943b1: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "events/EventClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexClasses.h"
#include <new>
#include "PointRoute.h"
#include "Vehicle.h"
#include "Ped.h"
#include "PedIntelligence.h"
#include "PedGroup.h"
#include "TaskManager.h"
#include "Timer.h"
#include "tasks/TaskIntFieldSetters.h"
// CTaskIntFieldSetters (include/tasks/TaskIntFieldSetters.h): the two setters of the ints at +0x14 / +0x1c.
// 0x493c40 target: ??0CTaskSimpleSay@@QAE@HH@Z

// Ghidra missed the destructor immediately after the ctor. Emit the inline
// destructor separately (the deleting destructor also contains its body).
#pragma inline_depth(0)
// 0x493c70 target: ??1CTaskSimpleSay@@UAE@XZ
void gta_emit_CTaskSimpleSay_dtor(CTaskSimpleSay* task) { task->CTaskSimpleSay::~CTaskSimpleSay(); }
#pragma inline_depth()

// 0x493c80
CTask* CTaskSimpleSay::Clone() { return new CTaskSimpleSay(m_GlobalSpeechContext, m_Duration); }

// 0x493d10
int CTaskSimpleSay::GetTaskType() { return 301; }

// 0x493d20
bool CTaskSimpleSay::MakeAbortable(CPed* a, int b, CEvent* c) { return true; }

// 0x493d30
bool CTaskSimpleSay::ProcessPed(CPed* p) {
    CPed* ped = p;
    if (!m_Timer.set) {
        m_Timer.start = gTimeMs;
        m_Timer.length = m_Duration;
        m_Timer.set = true;
    }
    ped->Say((short)m_GlobalSpeechContext, 0, 1.0f, 0, 0, 0);
    if (!m_Timer.set)
        return false;
    if (m_Timer.reset) {
        m_Timer.start = gTimeMs;
        m_Timer.reset = false;
    }
    return m_Timer.start + m_Timer.length <= gTimeMs;
}

// 0x493da0 target: ??_GCTaskSimpleSay@@UAEPAXI@Z

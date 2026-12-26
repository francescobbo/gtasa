// 0x654ea0-0x654f33: trivial virtual overrides
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Task.h"
#include "tasks/TaskSimpleClasses.h"
#include "Timer.h"

// 0x654ec0
int CTaskSimpleWaitForPizza::GetTaskType() { return 239; }

// 0x654ed0
bool CTaskSimpleWaitForPizza::MakeAbortable(CPed* a, int b, CEvent* c) { return true; }

#pragma inline_depth(0)
// emits the out-of-line copy of CTaskSimpleWaitForPizza::CTaskSimpleWaitForPizza for 0x654ea0
CTask* Emit_CTaskSimpleWaitForPizza_ctor() {
    return new CTaskSimpleWaitForPizza();
}
#pragma inline_depth()

// 0x654ea0 target: ??0CTaskSimpleWaitForPizza@@QAE@XZ

// starts a 2000 ms wait on the first call; timer.reset restarts it; done when the time is up
// 0x654ef0
bool CTaskSimpleWaitForPizza::ProcessPed(CPed* ped) {
    bool r = false;
    if (!timer.set) {
        timer.Set(gTimeMs, 2000);
    }
    if (timer.set) {
        if (timer.reset) {
            timer.start = gTimeMs;
            timer.reset = r;
        }
        r = (unsigned)(timer.length + timer.start) <= gTimeMs;
    }
    return r;
}

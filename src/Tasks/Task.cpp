// CTask unit (units.txt row 0x6399c0-0x639d37): out-of-line parts of the task bases
// (include/Task.h) and the task pool (0xc018c0, 0x80-byte slots).
#include "Task.h"
ObjectPool<CTaskPoolSlot>* g_taskPool; // 0xc018c0

// 0x6399c0
CTask::~CTask() {}

// Type check on two GetTaskType constants; what 900/926 mean is unknown.
// 0x6399d0
bool CTask::IsGoToTask(CTask* t) {
    if (t->GetTaskType() == 900 || t->GetTaskType() == 926) return true;
    return false;
}

// 0x639a10
CTaskSimple::CTaskSimple() {}

// 0x639a20
CTaskSimple::~CTaskSimple() {}

// 0x639a30
CTaskComplex::CTaskComplex() : m_pSubTask(0) {}

// 0x639a50
CTaskComplex::~CTaskComplex() {
    delete m_pSubTask;
    m_pSubTask = 0;
}

// 0x639ab0
void CTaskComplex::SetSubTask(CTask* t) {
    if (m_pSubTask != t) {
        delete m_pSubTask;
        m_pSubTask = t;
        if (t) t->m_Parent = this;
    }
}

// The pool members are all emitted in this unit, in declaration order: an explicit instantiation.
template struct ObjectPool<CTaskPoolSlot>;
// 0x639ae0 target: ?GetSize@?$ObjectPool@UCTaskPoolSlot@@@@QAEHXZ
// 0x639af0 target: ?GetAt@?$ObjectPool@UCTaskPoolSlot@@@@QAEPAUCTaskPoolSlot@@H@Z
// 0x639b10 target: ?GetId@?$ObjectPool@UCTaskPoolSlot@@@@QAEHH@Z

// Whether p is a live slot of the task pool (behaviour; name ours).
// 0x639b30
bool IsInTaskPool(CTask* p) {
    for (int i = g_taskPool->size; i;) {
        i--;
        CTaskPoolSlot* s = g_taskPool->GetAt(i);
        if (s && s == (void*)p) return true;
    }
    return false;
}

// 0x639b80 target: ?New@?$ObjectPool@UCTaskPoolSlot@@@@QAEPAUCTaskPoolSlot@@XZ
// 0x639be0 target: ?Delete@?$ObjectPool@UCTaskPoolSlot@@@@QAEXPAUCTaskPoolSlot@@@Z

// 0x639c00 target: ??2CTask@@SAPAXI@Z
void* CTask::operator new(size_t size) { return g_taskPool->New(); }

// 0x639c10 target: ??3CTask@@SAXPAX@Z
void CTask::operator delete(void* p) { g_taskPool->Delete((CTaskPoolSlot*)p); }

// 0x639c40 target: ??_GCTaskSimple@@UAEPAXI@Z
// 0x639c80 target: ??_GCTaskComplex@@UAEPAXI@Z
// 0x639d00 target: ??_GCTask@@UAEPAXI@Z

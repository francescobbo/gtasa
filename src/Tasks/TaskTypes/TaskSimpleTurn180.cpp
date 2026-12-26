// 0x653f40-0x653fdc: trivial virtual overrides
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Task.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskPlaceholders.h"

// 0x653f40
CTaskSimpleTurn180::CTaskSimpleTurn180() {
    field_8 = 0;
    field_c = 0;
}

// 0x653f60
int CTaskSimpleTurn180::GetTaskType() { return 228; }

// 0x653f70
bool CTaskSimpleTurn180::MakeAbortable(CPed* a, int b, CEvent* c) { return false; }

// 0x653f80
CTaskSimpleTurn180::~CTaskSimpleTurn180() {
    if (field_c) {
        field_c->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
    }
}

// deleting dtor: annotated here because this unit emits the class's vtable
// 0x65ae90 target: ??_GCTaskSimpleTurn180@@UAEPAXI@Z

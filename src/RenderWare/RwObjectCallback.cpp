// Boundary: unproven: one function (0x6f0fa0) between the CBmx and CVehicle units; named by content (an RwObject callback that keeps the object it is given).
#include "rw_min.h"

// 0x6f0fa0
// RwObjectCallBack: the data is the RwObject** the caller keeps the object in; returns the object it was given.
RwObject* Func_6f0fa0(RwObject* param_1, void* param_2) {
    if ((param_1->flags & 4) != 0) {
        *(RwObject**)param_2 = param_1;
    }
    return param_1;
}

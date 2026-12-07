// Unit 0x6f0f6c–0x6f0fc0: reconstructed game code.
#include "rw_min.h"

// 0x6f0fa0
// RwObjectCallBack: the data is the RwObject** the caller keeps the object in; returns the object it was given.
RwObject* Func_6f0fa0(RwObject* param_1, void* param_2) {
    if ((param_1->flags & 4) != 0) {
        *(RwObject**)param_2 = param_1;
    }
    return param_1;
}

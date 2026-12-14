#pragma once
#include <new>

// Inlined pool destructor at 0x406060 and 0x4437b0. Keep the saved pointer
// across both frees. Calling Flush() here changes MSVC's register allocation.
template <class P> static void DestroyPool(P*& slot) {
    P* pool = slot;
    if (slot) {
        if (slot->size > 0) {
            if (slot->ownsArrays) {
                operator delete[](slot->objects);
                operator delete[](pool->flags);
            }
            pool->objects = 0;
            pool->flags = 0;
            pool->size = 0;
            pool->firstFree = 0;
        }
        operator delete(pool);
    }
    slot = 0;
}

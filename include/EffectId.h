#pragma once
#include <stdint.h>

// Coronas, shadows and ropes use an owner's address plus a slot as a numeric lookup key.
// The slot distinguishes multiple effects on one owner and is independent of its layout.
inline uintptr_t MakeEffectId(const void* owner, uintptr_t slot) {
    return (uintptr_t)owner + slot;
}

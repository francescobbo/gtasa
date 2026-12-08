#pragma once
// MSVC's <intrin.h>: only the intrinsics src/ uses (clang's own intrin.h is Windows-only).
#include <stddef.h>
static inline void __stosd(unsigned int* dst, unsigned int value, size_t count) {
    for (size_t i = 0; i < count; i++)
        dst[i] = value; // rep stosd
}

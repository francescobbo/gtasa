#pragma once

// Read-only view of CTaskSimpleAnim::field_c (+0xc). Names and bit positions
// follow Android TaskAnims.h. Signed one-bit fields compared with zero make
// MSVC emit the original AND then SHR and pass 0 or 1 to the constructors.
struct AnimCloneFlags {
    signed char : 1;
    signed char dontInterrupt : 1;
    signed char holdLastFrame : 1;
    signed char : 1;
    signed char runInSequence : 1;
    signed char offsetAtEnd : 1;
};
typedef char AnimCloneFlags_size_check[sizeof(AnimCloneFlags) == 1 ? 1 : -1];

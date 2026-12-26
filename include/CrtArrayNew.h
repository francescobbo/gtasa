#pragma once
#include <stddef.h>
// One owner of the call to 0x8535ae (the CRT's `operator new`, ??2) for `new T[n]`.
// Units that include <new> (Pool.h does) compile a plain `new T[n]` to ??_U (0x852ef2); the original's
// units for these arrays call ??2 (0x8535ae) directly. A class-scoped operator new[] binds the call; it is
// declared once here and the arrays' element types derive from it (empty base: no size change, the
// element types carry size checks). Not a class of the original: a source-level device that only exists to match.
struct CrtArrayNew {
    // inline: the call binds to the CRT's operator new (0x8535ae) itself
    static void* operator new[](size_t size) { return ::operator new(size); }
};

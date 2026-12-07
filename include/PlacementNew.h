#pragma once
// Placement new without <new>: <new> also declares operator delete[], and with that declaration in scope MSVC
// compiles `delete[]` and the vector deleting dtors to ??_V (0x8533b5); without it to the scalar ??3 (0x8534bd).
// Units whose original calls ??3 there include this instead of <new>. Same guard as <new>, so both may meet.
#include <stddef.h>
#ifndef __PLACEMENT_NEW_INLINE
#define __PLACEMENT_NEW_INLINE
inline void* __cdecl operator new(size_t, void* p) { return p; }
inline void __cdecl operator delete(void*, void*) {}
#endif

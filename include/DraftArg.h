#pragma once
// One 4-byte stack slot of a call from Ghidra draft code to a function the draft only knows by
// address. It replaces the old variadic `DraftCall_X(...)` declarations, which were cdecl (the caller
// popped the arguments again after a callee that pops its own) and widened floats to doubles.
// Integers and pointers keep their bits (what the variadic call pushed); floats stay floats.
struct DArg {
    int v;
    DArg(int x) : v(x) {}
    DArg(unsigned int x) : v((int)x) {}
    DArg(long x) : v((int)x) {}
    DArg(unsigned long x) : v((int)x) {}
    DArg(float f) { union { float f; int i; } u; u.f = f; v = u.i; }
    DArg(double d) { union { float f; int i; } u; u.f = (float)d; v = u.i; }
    template <class T> DArg(T* p) : v((intptr_t)p) {}
};
typedef char DArg_size_check[sizeof(DArg) == 4 || sizeof(void*) != 4 ? 1 : -1];

// `this` of a draft call whose object the draft lost (see docs/runtime-bugs.md): stops our exe there.
extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);
#define DRAFT_NO_THIS(addr) (gta_missing_at(addr, "draft call: object (ecx) not recovered"), 0)
#define DRAFT_LOST_ARG(addr) (gta_missing_at(addr, "draft call: argument not recovered"), 0)

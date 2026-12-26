#include "unit_48bfc0.h"
// The debug box call in command 750 survives even though its target is empty.
// 0x48bfc0
void Func_48bfc0(float, float, float, float, float, float) {} // cdecl, the caller pops the six floats

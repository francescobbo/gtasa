#pragma once
// Read-only floating-point constants of .rdata: one declaration per address, shared by every unit.
// Type = operand size of the x87 instructions that read it (QWORD: double, DWORD: float).
extern float g_94d078[5][6]; // 0x94d078 (five light shapes, three 2d corners each; Glass.cpp gLightShapes_94d078)
// .rdata operands of the vehicle code (Vehicle.cpp)
extern const char g_8b1f44[]; // 0x8b1f44 (a string in .rdata: passed as const char*)

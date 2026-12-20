#pragma once

// Defined in ScriptFieldAccessors.cpp
float PowOutOfLine(float a0, float a1); // 0x4757d0 (pow wrapper, ScriptFieldAccessors.cpp)

// declared for the units that call them (tools/declhome.py --move)
void ClearStreamedScriptFlag(int script);             // 0x4758c0

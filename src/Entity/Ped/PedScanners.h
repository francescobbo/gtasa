#pragma once

// declared for the units that call them (tools/declhome.py --move)
bool Func_620010(CPed* ped, CPed* other);                               // 0x620010
CPed* GetAttractorPed(char* fx);  // 0x61fac0 (returns the ped using a scripted attractor)
extern float gStealthKillRange; // 0x94575c max distance of a stealth kill (2.5), defined in PedScanners.cpp

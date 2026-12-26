#pragma once

// declared for the units that call them (tools/declhome.py --move)
void Func_499910();            // 0x499910
char IsEntityWithinAnySearchLight(CPlaceable* ped, int* out);                                                     // 0x499420
bool IsPedWithinSearchLight(unsigned int param_1, CPed* param_2);                                                // 0x4993c0
void ProcessAllSearchLights();                   // 0x4994b0

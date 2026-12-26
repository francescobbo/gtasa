#pragma once

// declared for the units that call them (tools/declhome.py --move)
void ClearScriptedBrainByPed(CEntity* ped); // 0x657da0
void ClearScriptedBrainByTask(CTask*); // 0x657d30
CTask* GetScriptedBrainTask(void* ped);                                          // 0x657d00 (Tasks/TaskTypes/TaskComplexUseMobilePhone.cpp)
CTask* SetScriptedBrainTask(CPed* ped, void* task); // 0x657c60

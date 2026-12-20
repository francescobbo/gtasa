#pragma once

// Defined in ScriptBrainsAndTaskHelpers.cpp
class CEntity;
void RemoveFromWaitingForBrain(CEntity* p, short brain); // 0x46fc20
bool HasCarModelBeenSuppressed(int v); // 0x46f830
bool HasVehicleModelBeenBlockedByScript(int v); // 0x46f900

// declared for the units that call them (tools/declhome.py --move)
extern int gVehicleModelsBlockedByScript[0x14];                                        // 0xabc260
void AddToWaitingForBrain(CEntity* e, short brain); // 0x46fbc0
int ClearAllSuppressedCarModels();                                  // 0x46f730
int ClearAllVehicleModelsBlockedByScript();                                 // 0x46f860
int Func_46fd30(const CVector* a, const CVector* b); // 0x46fd30 (vectors equal)
void RequestStreamedScript(int index, int flags);                                                  // 0x46f4b0 streamed script requested

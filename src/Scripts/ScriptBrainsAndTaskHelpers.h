#pragma once

// Defined in ScriptBrainsAndTaskHelpers.cpp
class CEntity;
void RemoveFromWaitingForBrain(CEntity* p, short brain); // 0x46fc20
bool HasCarModelBeenSuppressed(int v); // 0x46f830
bool HasVehicleModelBeenBlockedByScript(int v); // 0x46f900

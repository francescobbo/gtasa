#pragma once

// Defined in Replay.cpp
class CPed;
void TakeRemoteControlledCarFromPlayer(unsigned char a0); // 0x45f3e0 (Replay.cpp)
void RecordPedDeleted(CPed* p); // 0x463450
void RecordVehicleDeleted(CVehicle* v); // 0x4633e0

#pragma once
// Free functions that find the player's objects.
// Behaviour: index < 0 means the current player. Forward declarations only: cheap to include.
class CPlayerPed;
class CVehicle;
class CWanted;

CVehicle* FindPlayerVehicle(int player, bool includeRemote); // 0x560da0 0 when the player is on foot
CPlayerPed* FindPlayerPed(int player);                       // 0x560ee0
CWanted* FindPlayerWanted(int player);                       // 0x560f00

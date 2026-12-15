#pragma once

// Cull-zone attribute used by vehicle and physical movement.
bool DoExtraAirResistanceForPlayer(); // 0x7608f0

struct CCullZone;
bool CamCloseInForPlayer(); // 0x760840
bool CamStairsForPlayer(); // 0x760850
CCullZone* FindZoneWithStairsAttributeForPlayer(); // 0x760500 the cull zone (flag 2) the player is in, or 0

#pragma once
// Declarations of Radar.cpp's free functions that other units call.

void ClearBlip(unsigned type, int entity); // 0x5a52d0 blips of a type and entity handle reset
void RadarStreamAround(float* pos); // 0x5a2b80
void DrawBlipMarkers(); // 0x5a2f10 (Android CRadar::Draw3dMarkers)
void DrawRadarMap(); // 0x5a3fb0
void DrawBlips(); // 0x5a59f0

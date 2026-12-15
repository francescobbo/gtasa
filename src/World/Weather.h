#pragma once
// Declarations of Weather.cpp's functions that other units call.

// every grid cell covered by the convex hull of n points (x, y pairs), row by row, passed to cb(x, y)
void ScanPolygon(float* pts, int n, void (*cb)(int, int)); // 0x75f180
void ForceWeatherNow(short t);                             // 0x75cb50 forces weather type t now (forced, old and new)

extern float gCamWaterDepth; // 0xd0d080 camera depth under water

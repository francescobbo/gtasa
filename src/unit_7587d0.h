#pragma once
// Declarations of unit_7587d0.cpp's functions that other units call.

// every grid cell covered by the convex hull of n points (x, y pairs), row by row, passed to cb(x, y)
void ScanPolygon(float* pts, int n, void (*cb)(int, int)); // 0x75f180
struct CCullZone;
CCullZone* Func_760500();                                  // 0x760500 the cull zone (flag 2) the player is in, or 0
void ForceWeatherNow(short t);                             // 0x75cb50 forces weather type t now (forced, old and new)

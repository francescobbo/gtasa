#pragma once
// Angle constants. The game's code uses float pi (0x40490fdb) and exact fractions of it; the forms below fold to
// the same bits as the literals they replaced (checked with tools/floatlit.py and the full build).
#define PI 3.14159265358979323846f
#define TWO_PI (PI * 2.0f)
#define HALF_PI (PI / 2.0f)
#define QUARTER_PI (PI / 4.0f)
#ifndef M_PI
#define M_PI 3.14159265358979323846 // double pi, where the code has the double
#endif

float Min(float a, float b); // 0x404350 (returns the smaller)
float Max(float a, float b); // 0x421950 (returns the larger)

// Defined in Maths.cpp
float LimitAngle(float a); // 0x54ca40
float GetRadianAngleBetweenPoints(float x1, float y1, float x2, float y2); // 0x54cae0
float GetATanOfXY(float x, float y); // 0x54cbd0 (a heading from x / y)

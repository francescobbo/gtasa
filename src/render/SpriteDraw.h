#pragma once
// Declarations of SpriteDraw.cpp's functions (sprites) that other units call.

// a screen sprite (half sizes w, h) at camera depth z, optionally mirrored in u / v, clipped to the
// screen with its texture coordinates adjusted
void DrawSprite(float x, float y, float z, float w, float h, unsigned char r, unsigned char g, unsigned char b,
                short intensity, float recipz, unsigned char a, char flipU, char flipV); // 0x753be0

// Defined in SpriteDraw.cpp
extern int gNumTempVerts; // 0xced22c (record count)
extern int gNumTempIndices; // 0xced2a0 (index count)

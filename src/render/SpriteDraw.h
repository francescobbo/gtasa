#pragma once
// Declarations of SpriteDraw.cpp's functions (sprites) that other units call.

// a screen sprite (half sizes w, h) at camera depth z, optionally mirrored in u / v, clipped to the
// screen with its texture coordinates adjusted
void DrawSprite(float x, float y, float z, float w, float h, unsigned char r, unsigned char g, unsigned char b,
                short intensity, float recipz, unsigned char a, char flipU, char flipV); // 0x753be0

// Defined in SpriteDraw.cpp
extern int gNumTempVerts; // 0xced22c (record count)
extern int gNumTempIndices; // 0xced2a0 (index count)

__declspec(noinline) void FlushSpriteBatch(); // 0x753ae0
void InitSpriteBuffer(); // 0x753b70 (Android CSprite::InitSpriteBuffer)
float CalcHorizonCoors(); // 0x755250
struct CVector;
bool CalcScreenCoors(CVector* in, CVector* out, float* w, float* h, bool checkFar, bool checkNear); // 0x7539f0
void DrawSpriteRotated(float x, float y, float z, float w, float h, unsigned char r, unsigned char g,
                       unsigned char b, short intensity, float recipz, float angle, unsigned char a); // 0x754260
void RenderBufferedOneXLUSprite(float x, float y, float z, float w, float h, unsigned char r, unsigned char g, unsigned char b,
                                short intensity, float rhw, unsigned char a); // 0x755310
void RenderBufferedOneXLUSprite2D(float x, float y, float w, float h, unsigned char* rgba, short intensity,
                                  unsigned char a); // 0x7564f0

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
void InitSpriteBuffer(); // 0x753b70
float CalcHorizonCoors(); // 0x755250
struct CVector;
bool CalcScreenCoors(CVector* in, CVector* out, float* w, float* h, bool checkFar, bool checkNear); // 0x7539f0
void DrawSpriteRotated(float x, float y, float z, float w, float h, unsigned char r, unsigned char g,
                       unsigned char b, short intensity, float recipz, float angle, unsigned char a); // 0x754260
void RenderBufferedOneXLUSprite(float x, float y, float z, float w, float h, unsigned char r, unsigned char g, unsigned char b,
                                short intensity, float rhw, unsigned char a); // 0x755310
void RenderBufferedOneXLUSprite2D(float x, float y, float w, float h, unsigned char* rgba, short intensity,
                                  unsigned char a); // 0x7564f0
// declared for the units that call them (tools/declhome.py --move)
struct CIm2DVertex;
void DrawTriangle(float x0, float y0, float x1, float y1, float x2, float y2, float z, unsigned char r,
                      unsigned char g, unsigned char b, short intensity, float recipz, unsigned char a); // 0x7540f0
void RenderBufferedOneXLUSprite_Rotate_Dimension(float x, float y, float z, float w, float h, unsigned char r, unsigned char g, unsigned char b,
                   short intensity, float rhw, float angle, unsigned char a);                       // 0x755b00
void RenderOneXLUSprite_Rotate_Aspect(float x, float y, float z, float w, float h, unsigned char r, unsigned char g, unsigned char b, short a, float rhw, float rot, unsigned char a2); // 0x7557e0
// declared for the units that call them (tools/declhome.py --move)
extern CIm2DVertex gQuadVerts[1536];                                      // 0xd012a8 1536 entries (see SpriteDraw.cpp) (0x741220: pairs top left, bottom right)

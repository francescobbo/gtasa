#pragma once

// declared for the units that call them (tools/declhome.py --move)
extern void* gCloudMaskedTex;                                                                       // 0xcca0ac
void AddQuad_72b4a0(float x0, float y0, float z0, float x1, float y1, float z1, float x2, float y2, float z2, float x3, float y3, float z3, unsigned char r1, unsigned char g1, unsigned char b1, unsigned char r2, unsigned char g2, unsigned char b2);
void Func_72b400();                             // 0x72b400
void RenderBirds();            // 0x72ab60
void ShutdownBirds();                        // 0x72a5d0
void ShutdownClouds();                        // 0x72b3b0
void UpdateBirds();                             // 0x72a630
extern int gBirdIndices_94bf70[30];
extern CVector gBirdKilledPos_cca078;
extern float gBirdU_94bf30[8];
extern float gBirdV_94bf10[8];
extern float gBirdWingY_94bf50[8];

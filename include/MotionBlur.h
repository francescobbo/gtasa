#pragma once

struct RwCamera;

int MotionBlurOpen(RwCamera* cam); // 0x73b7c0
void MotionBlurRender(void* rwCam, int a, int b, int c, int d, int e, int f); // 0x73b7b0
int MotionBlurClose(); // 0x73b7d0
extern float gShakeStrength; // 0xcd4240: shake strength

#pragma once

// CDraw projection and fade state. Names follow Android Renderer/Draw.h.
extern float gFov; // 0x94cc04: field of view (degrees)
extern float gFarClip; // 0xccef28
extern float gNearClip; // 0xccef2c
extern float gAspectRatio; // 0xccef30
extern char gFadeRed; // 0xccef34
extern char gFadeGreen; // 0xccef35
extern char gFadeBlue; // 0xccef36
extern unsigned char gFadeValue; // 0xccef37
void SetFOV(float f); // 0x734230

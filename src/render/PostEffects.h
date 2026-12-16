#pragma once

// Defined in PostEffects.cpp
class CPed;
void NightVisionSetLights(); // 0x7404a0
void InfraredPedColour(CPed* ped); // 0x7404e0 LOD distance), the entity render (wrapped by / 0x7405d0 when 0x742760), the weapon (0x5fb5d0
void InfraredSetLights(); // 0x7405d0
bool PickupSpecialCoronaZone(); // 0x742760

// Defined in PostEffects.cpp (the render-state save/restore around a screen quad; shared by the 2D effects)
void SaveRenderStates(); // 0x73fe40
void SetRenderStates(); // 0x73ff00
void RestoreRenderStates(); // 0x73ffa0
void DrawQuad(float x, float y, float w, float h, unsigned char r, unsigned char g, unsigned char b, unsigned char a, void* raster); // 0x740070
extern float gUnderWaterLevel; // 0x94d274 (PostEffects.cpp: the camera height below which the view counts as under water)

#pragma once
// Declarations of app_light.cpp's functions that other units call.

void Func_762880(void* unused); // 0x762880 the six point lights off (the caller at 0x73f080 passes the world; not read)

// declared for the units that call them (tools/declhome.py --move)
extern float gTcAmbBase[3]; // 0xc0d048
void AddDirectionalLight(void* world, float dx, float dy, float dz, float r, float g, float b); // 0x7626b0
void Func_762650(void* world, float a);                                           // 0x762650
void Func_762a80(float brightness);
void Func_762ae0();
void Func_762b10();                  // 0x762b10
void Func_762b20();                                                               // 0x762b20
void Func_762be0();                  // 0x762be0
void Func_762d30();           // 0x762d30 lights to the infrared colour
void Func_762db0();           // 0x762db0 lights back
void Func_762de0();
void Func_762e20();
void SetAmbientColour(const float* rgba);                                            // 0x762c00
void SetDirectionalColour(const float* rgba); // 0x762c20
void SetLightsWithScale(float a);                                                 // 0x762c40

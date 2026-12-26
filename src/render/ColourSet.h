#pragma once

// declared for the units that call them (tools/declhome.py --move)
struct CRGBAGlobal;
extern short gOldWeather_c0fd18; // 0xc0fd18
extern short gNewWeather_c0fd1c; // 0xc0fd1c
void Func_5788f0(int v, char instant);                         // 0x5788f0
void Func_578940(char a0);                                  // 0x578940
extern float gGameAccelerationConst_ColourSet1;
extern float gGameAccelerationConst_ColourSet2;
extern float gGameAccelerationConst_ColourSet3;
extern float gGameAccelerationConst_ColourSet4;
extern float gGameAccelerationConst_ColourSet5;
extern float gGameAccelerationConst_ColourSet6;

// declared for the units that call them (tools/declhome.py --move)
struct CRGBAGlobal;
extern CRGBAGlobal gFogCol; // 0xc0f69c (Stats.cpp)

#pragma once

// Defined in TimeCycle.cpp
float GetAmbientRed_Obj(); // 0x578de0
float GetAmbientGreen_Obj(); // 0x578df0
float GetAmbientBlue_Obj(); // 0x578e00
float GetAmbientRed_BeforeBrightness(); // 0x578e10
float GetAmbientGreen_BeforeBrightness(); // 0x578e30
float GetAmbientBlue_BeforeBrightness(); // 0x578e50

// declared for the units that call them (tools/declhome.py --move)
struct CColourSet;
extern float gExtraColourInter;               // 0xc0d054
extern int gFogReduction; // 0xc0d060
extern int gExtraColourOn;                 // 0xc0f694
void AddTimeCycleBox(const float* box, short farClip, int extraColour, float strength, float falloff,
                     float lodDistMult); // 0x578960
float Func_578d80();                                                                      // 0x578d80
float Func_578da0();                                                                      // 0x578da0
float Func_578dc0();                                                                      // 0x578dc0
float Func_57a4c0(CVector pos); // 0x57a4c0 (TimeCycle.cpp; the callers copy a CVector)
void Func_57a530();                             // 0x57a530
void InitTimeCycleForRestart();                        // 0x578c80
void ShutdownTimeCycle();                        // 0x578c70

// declared for the units that call them (tools/declhome.py --move)
void CalcColoursForPoint(CVector p, CColourSet* out); // 0x578e80

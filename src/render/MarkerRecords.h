#pragma once

// declared for the units that call them (tools/declhome.py --move)
extern int gNumActiveMarkers; // 0xce94bc
extern int gNumShinyTexts; // 0xce94dc
extern int gNumBrightLights; // 0xce94e0
extern float gMarkerPhase; // 0xce94e4 (gMarkerPhase)
extern char g_ce94e8;                         // 0xce94e8
extern char gLiftCam;                       // 0xce94ea
extern char gSnapShotActive; // 0xce94eb
extern void* gFinishFlagTex;                                                       // 0xce94f4
void CreateMirrorRasters_74f480();                       // 0x74f480
void Func_74ebb0();
void Func_74ec70(char a0);                                  // 0x74ec70
void Func_74eda0(int a, float b); // 0x74eda0
void Func_74f3a0(int id, short type); // 0x74f3a0
void Func_74f530(CMatrix* m, float px, float py, float pz, float qx, float qy, float qz); // 0x74f530
void Func_74f7e0(int weaponType);
void InitMarkerRecs_74ec80();
RpClump* MakeMarkerClump_751(const char* model);
void RenderDiamonds_74f600();
void ShutdownSpecialFX();                        // 0x74f780
void UpdateMovingMarkers_74ee20();
extern float gMarkerAmbient_ced20c[4];
extern float gMarkerDirectional_ced1fc[4];
extern int g_ce94b8_74e;

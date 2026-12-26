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

// declared for the units that call them (tools/declhome.py --move)
struct CSpeedFxStep;
extern float g_94d1e0;  // 0x94d1e0
extern float g_94d1ec[4];            // 0x94d1ec
extern int g_94d224;  // 0x94d224
extern float g_94d290;    // 0x94d290
extern float gPfxPedMax;  // 0x94d294
extern float g_94d298;    // 0x94d298
extern char gPfxFade; // 0xcdb1ea
extern char gCCTV; // 0xcdb1eb
extern char g_cdb1f6;     // 0xcdb1f6
extern char gPhotoFlag;                                                  // 0xcdb1fe
extern char g_cdb1ff;  // 0xcdb1ff
void ApplyVideoMode();                     // 0x743af0: apply the video mode
void Func_73fcc0(float f);
float Func_73fd10(float a0);
float Func_73fd30(float a0);
void Func_73fdf0(float a0);
void* Func_73fe10(int a, int b, int w, int h);
void Func_740140(float a0, float a1, float a2, float a3, float a4, float a5, float a6, float a7);
void Func_740190(float u0, float v0, float u1, float v1, float u2, float v2, float u3, float v3);
void Func_740260();                                     // 0x740260
void Func_7402c0(char on);                 // 0x7402c0
void Func_7402e0(char on);                 // 0x7402e0
void Func_740300(char a0);                           // 0x740300
void Func_740360(char a0);
void Func_7405f0();             // 0x7405f0
void Func_740610();
void Func_7421d0(unsigned char a);
void Func_742710();             // 0x742710
void Func_742740();             // 0x742740
void Func_742790(RwRaster* raster, unsigned c);
void Func_7428d0(unsigned c1, unsigned c2);
float Func_742fb0(float x, int n);
void Func_742fd0();
void Func_743490();
void Func_743a50();                                                     // 0x743a50
void Grain_742a50(int a, char refill);
void HeatHazeFX(float intensity, bool mask);
void InfraredVision_7432b0(unsigned c, unsigned c2);
float IntPow(float x, int n);      // 0x73fd80
void NightVision_740370(int unused);
void Radiosity(unsigned limit, int filterPasses, int renderPasses, int alpha);
void RenderPostEffects();      // 0x743b00
void ScanLines_742220();
void ScriptDarknessFilterSwitch(char fade, int alpha);              // 0x740310
void ScriptResetForEffects();                        // 0x740290
void SetupBackBufferVertex();                                          // 0x7437b0
void SpeedFx_742390(float speed);
void UpdateRainEffects();                             // 0x743ac0
void Wobble_742c40(unsigned col, float amp, float step, int unused, float speed, float freq);
extern char gAlphaMaskMode_cdb1e9_740;
extern char gColourFilterOn_94d237;
extern int gD_94d218;
extern int gD_cdb1f0;
extern int gGrainAlpha_94d1c4;
extern char gHeatHaze1_94d1b9;
extern char gHeatHaze2_94d1ba;
extern float gHeatHazeAmount_cdb1f8_pfx;
extern char gHeatHazeForce_cdb1f5;
extern float gInfraredBlur_94d1e8;
extern unsigned gInfraredCol1_94d1fc;
extern unsigned gInfraredCol2_94d200;
extern int gInfraredGrain_94d1e4;
extern int gNightVisionGrain_94d1d8;
extern int gNightVisionPasses_94d1dc;
extern float gPfxCol1Scale_94d288;
extern float gPfxCol2Scale_94d28c;
extern char gPfxDisabled_cdb1fd;
extern char gPfxSpeedRing_cdb1f4;
extern short gQuadIndices_94d29c[6];
extern int gQualityMode;
extern int gQualityModeMade;
extern int gRadArg2_94d238;
extern int gRadArg3_94d23c;
extern int gRadArg4_94d244;
extern char gRadFilterAdd_94d234_741;
extern unsigned gRadLimitA_94d240;
extern unsigned gRadLimit_94d228;
extern char gRadOpaque_cdb1f7_741;
extern int gRadUOff_94d248_741;
extern char gRadUseScreen_94d235_741;
extern char gRadUseTc_cdb1fc;
extern int gRadVOff_94d24c_741;
extern int gRandom3Max;
extern int gRandom3Min;
extern unsigned gScanlineCol_94d22c;
extern int gShadowGradientFrom_94d360;
extern int gShadowGradientTo_94d364;
extern unsigned char gSpeedFxAlpha_94d230_7423;
extern float gSpeedFxAngle_cdb20c;
extern float gSpeedFxRadius_cdb214;
extern float gUnderWaterA_94d264;
extern float gUnderWaterB_94d268;
extern unsigned gUnderWaterCol_94d26c;
extern float gUnderWaterFadeDist_94d270;
extern char gUnderWaterFade_94d236;
extern int gUnderWaterN_94d258;
extern float gUnderWaterXScale_94d25c;
extern float gUnderWaterYScale_94d260;

// declared for the units that call them (tools/declhome.py --move)
extern CSpeedFxStep gSpeedFxTable_94d2b8_7423[7];

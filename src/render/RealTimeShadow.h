#pragma once

// declared for the units that call them (tools/declhome.py --move)
extern float gNightVisionSwitchOnFXCount; // 0xcdb21c
extern int g_cdb220;       // 0xcdb220
extern int g_cdb224;       // 0xcdb224
extern int g_cdb228;       // 0xcdb228
extern int g_cdb22c;       // 0xcdb22c
extern int g_cdb230;  // 0xcdb230
extern int gRadW;          // 0xcdb234
extern int gRadH;          // 0xcdb238
extern int gNoiseSeedCount_cdb23c; // 0xcdb23c
extern char gPhotoSave_cdb240; // 0xcdb240
extern char gPhotoPending_cdb241; // 0xcdb241
extern float gUnderWaterTime_cdb244; // 0xcdb244
extern int gRainGrainLevel_cdb248; // 0xcdb248
extern float gPfxPedValue_cdb24c; // 0xcdb24c
extern unsigned gPfxInit_cdb250; // 0xcdb250 (bit 0: 0xcdb24c set)
int Func_7450d0(float x0, float y0, float x1, float y1, float z, float rhw, float o); // 0x7450d0
void InitRtShadowRange_89cda0();
RpAtomic* RenderAtomicWithDefaultCallback(RpAtomic* atomic, void* data);
extern float gGameAccelerationConstX10_RealTimeShadow1;
extern float gGameAccelerationConstX10_RealTimeShadow2;
extern float gGameAccelerationConstX10_RealTimeShadow3;
extern float gGameAccelerationConstX10_RealTimeShadow4;
extern float gGameAccelerationConstX10_RealTimeShadow;
extern float gGameAccelerationConst_RealTimeShadow1;
extern float gGameAccelerationConst_RealTimeShadow2;
extern float gGameAccelerationConst_RealTimeShadow3;
extern float gGameAccelerationConst_RealTimeShadow4;

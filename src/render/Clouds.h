#pragma once

// declared for the units that call them (tools/declhome.py --move)
extern unsigned gCloudRot_cca09c; // 0xcca09c
extern float gCloudShift; // 0xcca0a0
extern char gCloudData_ccb778[0x15e]; // 0xccb778
extern float gCloudScroll_ccd9a8[3]; // 0xccd9a8
void ClearCloud_72b8e0(int i);
int FindFreeCloud_72b8b0();
float GetCloudFarClip_72b920();
void InitCloudGeometry_72b600();
void InitCloudState_72b960();
void InitClouds();                              // 0x72bbe0
void RenderCloudBottoms();
void RenderLowFog();
void RenderSky();                                   // 0x72bc60
void RenderSkyBackdrop();   // 0x72c930
void RenderVolumetricClouds();
void UpdateFogBalls_72eda0();
extern int gCloudAlpha_ccb318[0xb4];
extern float gCloudAmount_94c000;
extern float gCloudBotX_94c498[30];
extern float gCloudBotY_94c420[30];
extern float gCloudGeometry_ccb5ec[99];
extern float gCloudHeightFade_ccdf90;
extern CVector gCloudPos_cca238[0xb4];
extern float gCloudRange_cca088;
extern float gCloudScroll_ccdf74;
extern CVector gCloudSize_ccaaa8[0xb4];
extern int gCloudState_ccdf5c[6];
extern float gCloudTable_94c2c0[80];
extern float gCloudWindScale_94c004;
extern char gCloudsFadeHigh_94bfee;
extern float gFogBallAlpha_ccceb8[0x15e];
extern float gFogBallMaxAlpha_ccd430[0x15e];
extern CVector gFogBallPos_ccb8d8[0x15e];
extern float gFogBallSize_ccc940[0x15e];
extern float gFogBallSpeed_ccd9b4[0x15e];
extern CVector gLastCamPos_ccdf84;
extern CVector gLastPlayerPos_ccdf78;
extern short gLineIndices_94c418[2];
extern float gLowCloudAngle_cca094;
extern float gLowCloudX_94c008[12];
extern float gLowCloudY_94c038[12];
extern float gLowCloudZ_94c068[12];
extern float gLowFogFade_94c400;
extern void* gMoonTex_cca0a4;
extern float gMoonZOffset_94c41c;
extern int gNumClouds_cca08c;
extern unsigned char gRainbowB_94bff8[6];
extern unsigned char gRainbowG_94bff0[6];
extern unsigned char gRainbowR_94bfe8[6];
extern float gStarSize_94c29c[9];
extern float gStarX_94c12c[9];
extern float gStarZ_94c1e4[9];

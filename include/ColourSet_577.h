#pragma once
// Time cycle colour set (name ours; 0x577c50 ctor, 0x578010 interpolation, current set at 0xc0f6a0).
// one hour x weather entry of the time cycle tables (fields named by offset; 0x577c50 fills it)
struct CColourSet {
    float m_fAmbientRed;                                                                             // +0x00 table 0xc0f5d8 (gta-reversed, by use)
    float m_fAmbientGreen;                                                                             // +0x04 table 0xc0f520 (gta-reversed, by use)
    float m_fAmbientBlue;                                                                             // +0x08 table 0xc0f468 (gta-reversed, by use)
    float m_fAmbientRed_Obj;                                                                             // +0x0c table 0xc0f3b0 (gta-reversed, by use)
    float m_fAmbientGreen_Obj;                                                                            // +0x10 table 0xc0f2f8 (gta-reversed, by use)
    float m_fAmbientBlue_Obj;                                                                            // +0x14 table 0xc0f240 (gta-reversed, by use)
    float field_18[3];                                                                         // +0x18 (not set by the ctor)
    union { struct { unsigned short field_24;                                                                   // +0x24 table 0xc0f188
    unsigned short m_nSkyTopGreen; }; int field_24_32; }; // the int store of +0x24 (both shorts) in the time cycle defaults                                                                   // +0x26 table 0xc0f0d0 (gta-reversed, by use)
    union { struct { unsigned short field_28;                                                                   // +0x28 table 0xc0f018
    unsigned short m_nSkyBottomRed; }; int field_28_32; };                                                                   // +0x2a table 0xc0ef60 (gta-reversed, by use)
    union { struct { unsigned short field_2c;                                                                   // +0x2c table 0xc0eea8
    unsigned short m_nSkyBottomBlue; }; int field_2c_32; };                                                                   // +0x2e table 0xc0edf0 (gta-reversed, by use)
    unsigned short m_nSunCoreRed;                                                                   // +0x30 table 0xc0ed38 (gta-reversed, by use)
    unsigned short m_nSunCoreGreen;                                                                   // +0x32 table 0xc0ec80 (gta-reversed, by use)
    unsigned short m_nSunCoreBlue;                                                                   // +0x34 table 0xc0ebc8 (gta-reversed, by use)
    unsigned short m_nSunCoronaRed;                                                                   // +0x36 table 0xc0eb10 (gta-reversed, by use)
    unsigned short m_nSunCoronaGreen;                                                                   // +0x38 table 0xc0ea58 (gta-reversed, by use)
    unsigned short m_nSunCoronaBlue;                                                                   // +0x3a table 0xc0e9a0 (gta-reversed, by use)
    float m_fSunSize;                                                                            // +0x3c table 0xc0e8e8 (gta-reversed, by use)
    float m_fSpriteSize;                                                                            // +0x40 table 0xc0e830 (gta-reversed, by use)
    float m_fSpriteBrightness;                                                                            // +0x44 table 0xc0e778 (gta-reversed, by use)
    union { struct { short field_48;                                                                            // +0x48 table 0xc0e6c0
    short m_nLightShadowStrength; }; int field_48_32; };                                                                            // +0x4a table 0xc0e608 (gta-reversed, by use)
    short m_nPoleShadowStrength;                                                                            // +0x4c table 0xc0e550 (gta-reversed, by use)
    short field_4e;                                                                            // +0x4e
    float m_fFarClip;                                                                            // +0x50 table 0xc0e3e0 (gta-reversed, by use)
    float m_fFogStart;                                                                            // +0x54 table 0xc0e270 (gta-reversed, by use)
    float m_fLightsOnGroundBrightness;                                                                            // +0x58 table 0xc0e1b8 (gta-reversed, by use)
    unsigned short m_nLowCloudsRed;                                                                   // +0x5c table 0xc0e100 (gta-reversed, by use)
    unsigned short m_nLowCloudsGreen;                                                                   // +0x5e table 0xc0e048 (gta-reversed, by use)
    unsigned short m_nLowCloudsBlue;                                                                   // +0x60 table 0xc0df90 (gta-reversed, by use)
    unsigned short m_nFluffyCloudsBottomRed;                                                                   // +0x62 table 0xc0ded8 (gta-reversed, by use)
    unsigned short m_nFluffyCloudsBottomGreen;                                                                   // +0x64 table 0xc0de20 (gta-reversed, by use)
    unsigned short m_nFluffyCloudsBottomBlue;                                                                   // +0x66 table 0xc0dd68 (gta-reversed, by use)
    float m_fWaterRed;                                                                            // +0x68 table 0xc0dcb0 (gta-reversed, by use)
    float m_fWaterGreen;                                                                            // +0x6c table 0xc0dbf8 (gta-reversed, by use)
    float m_fWaterBlue;                                                                            // +0x70 table 0xc0db40 (gta-reversed, by use)
    float m_fWaterAlpha;                                                                            // +0x74 table 0xc0da88 (gta-reversed, by use)
    float m_fPostFx1Red;                                                                            // +0x78 table 0xc0d9d0 (gta-reversed, by use)
    float m_fPostFx1Green;                                                                            // +0x7c table 0xc0d918 (gta-reversed, by use)
    float m_fPostFx1Blue;                                                                            // +0x80 table 0xc0d860 (gta-reversed, by use)
    float m_fPostFx1Alpha;                                                                            // +0x84 table 0xc0d7a8 (gta-reversed, by use)
    float m_fPostFx2Red;                                                                            // +0x88 table 0xc0d6f0 (gta-reversed, by use)
    float m_fPostFx2Green;                                                                            // +0x8c table 0xc0d638 (gta-reversed, by use)
    float m_fPostFx2Blue;                                                                            // +0x90 table 0xc0d580 (gta-reversed, by use)
    float m_fPostFx2Alpha;                                                                            // +0x94 table 0xc0d4c8 (gta-reversed, by use)
    float m_fCloudAlpha;                                                                            // +0x98 table 0xc0d410 (gta-reversed, by use)
    int m_nHighLightMinIntensity;                                                                              // +0x9c table 0xc0d358 (gta-reversed, by use)
    unsigned short m_nWaterFogAlpha;                                                                   // +0xa0 table 0xc0d2a0 (gta-reversed, by use)
    short field_a2;                                                                            // +0xa2
    float m_fIllumination;                                                                            // +0xa4 table 0xc0d1e8 (gta-reversed, by use)
    float m_fLodDistMult;                                                                            // +0xa8 1.0 (gta-reversed, by use)
    CColourSet(int hour, int weather);                                                     // 0x577c50
    void Interpolate(CColourSet* a, CColourSet* b, float fa, float fb, bool skipSome); // 0x578010
};
typedef char CColourSet_size_check[sizeof(CColourSet) == 0xac || sizeof(void*) != 4 ? 1 : -1];

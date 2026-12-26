#pragma once

// declared for the units that call them (tools/declhome.py --move)
bool CopyRoadSignGlyphs_7338b0(const char* text, int count, const RwRaster* font, RwRaster* raster);
RpMaterial* Func_732f80(RpMaterial* material, void* texture);
RpAtomic* Func_732fc0(RpAtomic* atomic, unsigned char alpha);
RpAtomic* Func_733a80(RpAtomic* atomic, const char* text, int count);
RpAtomic* Func_7340b0(float w, float h, unsigned short a, void* l0, void* l1, void* l2, void* l3, unsigned short b, unsigned char c); // 0x7340b0 (an atomic)
RpAtomic* MakeRoadSignAtomic_733ac0(float width, float height, int count, const char* a, const char* b, const char* c, const char* d, int characters, unsigned char colour);
RwTexture* MakeRoadSignTexture_7339c0(const char* text, int count);                  // 0x7339c0
void* RenderRoadSign_734130(RpAtomic* fx, CVector* cam); // 0x734130 (2d effect type 7)
RpMaterial* SetRoadSignAlpha_732fa0(RpMaterial* material, void* alpha);                      // 0x732fa0
void ShutdownRoadsignMgr();                        // 0x732f00
extern float gGameAccelerationConst_ScriptEffects;

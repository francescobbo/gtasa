#pragma once
RwTexture* CreatePlateTexture(const char* text, char type); // 0x732c10
bool ReplaceClumpPlates(RwObject* clump, void* material, unsigned char type); // 0x732d20

// declared for the units that call them (tools/declhome.py --move)
void Func_7321d0();                                                           // 0x7321d0
void Func_7321e0();                                                           // 0x7321e0
bool Func_732970(const char* name, unsigned* out);
bool GeneratePlateText(char* s, int len);
bool InitPlateTextures();                       // 0x732200
bool InitRoadSignFont();                          // 0x732ea0
bool RenderPlateText_732b00(const char* text, RwRaster* charset, RwRaster* raster);
RpAtomic* ReplacePlateAtomicCB_732d00(RpAtomic* atomic, void*);
RpMaterial* ReplacePlateMaterialCB_732c90(RpMaterial* mat, void* geometry);
void* SetPlateBack_732bd0(void* mat, unsigned char type);
void* SetPlateTexture_732d60(void* mat, const char* text, unsigned char type);
void* SetupClumpPlates(void* clump, const char* text, unsigned char type);
RpAtomic* SetupPlateAtomicCB_732e30(RpAtomic* atomic, void* text);
RpMaterial* SetupPlateMaterialCB_732db0(RpMaterial* rpm, void* text);
void ShutdownCarPlateMgr();                        // 0x7324c0
extern void* gPlateMaterial_ccef04;
extern unsigned char gPlateType_ccef08;
extern void* gRoadSignFontPalette;

#pragma once
// Declarations of Radar.cpp's free functions that other units call.

void ClearBlip(unsigned type, int entity); // 0x5a52d0 blips of a type and entity handle reset
void RadarStreamAround(float* pos); // 0x5a2b80
void DrawBlipMarkers(); // 0x5a2f10 (Android CRadar::Draw3dMarkers)
void DrawRadarMap(); // 0x5a3fb0
void DrawBlips(); // 0x5a59f0

// declared for the units that call them (tools/declhome.py --move)
class CEntryExit;
class CRGBA;
class CSprite2d;
struct CRGBAOutOfLine;
struct CRect;
struct CVector;
extern float gRadarTransformCos;  // 0xc36488
extern float gRadarTransformSin;  // 0xc3648c
extern float gRadarRange;            // 0xc36494
extern short gRadarLegendSprites_5a3[175];           // 0xc36498
extern unsigned short gRadarLegendCount_5a3;         // 0xc36838
extern float gRadarCentreX;  // 0xc383b0
extern float gRadarCentreY;  // 0xc383b4
void ChangeBlipColour(unsigned handle, int colour);                       // 0x5a0c80
void ChangeBlipDisplay(int handle, int display); // 0x5a0f00
void ChangeBlipScale(int blip, int scale);                                                                                                    // 0x5a0ea0
void ClearBlipByHandle(int blip);                                                              // 0x5a5520 remove blip
void DrawEntityBlip(int blip, char pass);                                                            // 0x5a44b0: entity blip
void DrawRadarLegendEntry(int x, int y, int sprite); // 0x59f980
void DrawRadarMapTile(int x, int y, CRect rect);     // 0x5a3950
void DrawRadarTerritories(int map);           // 0x5a3a80
void Func_5a04b0(float* x, float* y);                         // 0x5a04b0
void Func_5a0810();                            // 0x5a0810
char Func_5a0d20(int sprite, char layer);                                                         // 0x5a0d20
void Func_5a0f90(unsigned handle, char v);                                                       // 0x5a0f90
void Func_5a10a0(int handle, char on);                            // 0x5a10a0
void Func_5a1bf0(float x, float y);                                                               // 0x5a1bf0
void Func_5a2c80();                                  // 0x5a2c80
void Func_5a2e50();                    // 0x5a2e50
void Func_5a32f0(int sprite, float x, float y, unsigned char alpha);                              // 0x5a32f0
void Func_5a3cd0();                            // 0x5a3cd0
void Func_5a4220(int blip, char pass);                                                            // 0x5a4220: coordinate blip
void Func_5a55a0();                                                                               // 0x5a55a0
int GetActualBlipArrayIndex(int handle);                                                                                                              // 0x59f940 blip index of a handle, -1 when stale
void InitRadar();                          // 0x5a5800
float LimitRadarPoint(float* radar);                     // 0x5a0420
void LoadRadarTextures();                       // 0x59f8b0
void RadarToScreen(float* screen, float* radar);       // 0x5a0620
void RemoveRadarSection(int x, int y);     // 0x5a1e70: remove radar tile
void RemoveRadarSections();                        // 0x5a1eb0
void RequestRadarSection(int x, int y);     // 0x5a1e20: request radar tile
void SetBlipSprite(int handle, int sprite);                                               // 0x5a0f50
int SetCoordBlip(unsigned char type, CVector pos, int unused, int display, const char* name); // 0x5a09f0 (name: the script's)
void SetCoordBlipAppearance(unsigned handle, char v); // 0x5a1030
int SetEntityBlip(int type, int handle, int colour, int display, const char* name);                                                         // 0x5a0b70 blip for an entity
void ShutdownRadar();                        // 0x5a2c00
void WorldToRadar(float* radar, float* world);        // 0x5a06c0

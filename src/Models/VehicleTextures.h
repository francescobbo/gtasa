#pragma once

// declared for the units that call them (tools/declhome.py --move)
extern RwTexture* gVehicleLightsTexture;                  // 0xbc5dc8
extern RwTexture* gVehicleLightsOnTexture;                // 0xbc5dcc
void ShutdownLightTexture();                        // 0x4d1690
void StopVehicleTextures();                                                       // 0x4d17f0
void UseVehicleTextures();                                                        // 0x4d17d0

// Boundary: unproven: three helpers with no class (0x5b5f10 model-id test, 0x5b5f70 texture global, 0x5b5f80 nibble blend). Neighbours are HandObject.cpp (0x5b5b20) and CObject (0x5b5ff0), other units. Named by content.
#include "DataGlobals.h"
#include "RwTexture.h"
#include "CustomPipelines.h"
#include "VehicleModelInfo.h"
// 0x5b5ec1-0x5b5ff0: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.


// 0x5b5f10
bool Func_5b5f10(int a0) {
    if (a0 != g_93ff88 && a0 != g_93ff84 && a0 != g_93ffc8 && a0 != g_93ffa4) {
        return false;
    }
    return true;
}

// 0x5b5f70
void Func_5b5f70(RwTexture* a0) { gCurrentVehicleTexture = a0; }

// the high nibble's share of scale, blended by gfLaRiotsLightMult against the low nibble's (both out of 15)
// 0x5b5f80
float BlendLightingNibbles(unsigned char packed, float scale) {
    float f = gfLaRiotsLightMult;
    float lo = (scale * (packed & 0xf)) / 15.0;
    float hi = (scale * (packed >> 4)) / 15.0;
    return f * hi + (1.0f - f) * lo;
}

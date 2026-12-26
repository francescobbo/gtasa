#pragma once

// Defined in RwSkinLights.cpp
struct RpAtomic;
RpAtomic* AtomicRemoveAnimFromSkin(RpAtomic* a, void* d); // 0x762330

// declared for the units that call them (tools/declhome.py --move)
extern float gLightMult; // 0x94c614 (screen flare strength)
void CalcClumpBoundingSphere_761e80(RwObject* clump, float* sphere, char useLtm); // 0x761e80 (RwHelpers.cpp)

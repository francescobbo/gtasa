#pragma once
// Declarations of the free functions of ShadowLights.cpp that other units call.
#include "Vector.h"
class CVehicle;

void AddLight(char type, CVector pos, CVector dir, float range, float r, float g, float b, char fog, char shadows,
              CVehicle* entity); // 0x73f180 (the callers copy CVectors into the argument block)

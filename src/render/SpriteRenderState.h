#pragma once
// The raster-state helper of Sprite2d.cpp, shared with DrawRect.cpp (DrawRect moved out with its callee 0x757690).
#include "RwGlobals.h"
static void SetRenderState(int s, unsigned v) { gRwEngineInstance->dOpenDevice.fpRenderStateSet(s, (void*)(intptr_t)(v)); }

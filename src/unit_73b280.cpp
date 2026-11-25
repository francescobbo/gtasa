#include "Placeable.h"
#include "Vector.h"
#include <windows.h>
#include <mmsystem.h>
#include <ddraw.h>
#include <dsound.h>
#include <d3d9.h>
#include "Pool.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>

// Unit 0x73b280-0x73be00 (split from platform/unit_70a21d.cpp; start: high objmap boundary).
// Returns 1 (called with the main RenderWare camera by 0x518880).
// 0x73b7c0
int Func_73b7c0(void* cam) { return 1; }

extern float g_c0fd58_73b; // 0xc0fd58
extern float g_cd4240_73b; // 0xcd4240
// 0x73b830
void Func_73b830() {
    g_c0fd58_73b = 1.0f;
    g_cd4240_73b = 0.0f;
}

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

// Unit 0x70ad60-0x71fe90 (split from platform/unit_70a21d.cpp; start: low objmap boundary): material / atomic alpha
// callbacks and more (mostly unwritten).
// 0x70cae0
char* SetMaterialAlphaCB_70cae0(char* mat, void* alpha) {
    mat[7] = (char)(int)alpha;
    return mat;
}
void RpGeometryForAllMaterials_70c(void* geo, char* (*cb)(char*, void*), void* data); // 0x780f80
// every material of the atomic to alpha (geometry flag 0x40: modulate material colour)
// 0x70caf0
void SetAtomicAlpha_70caf0(char* atomic, int alpha) {
    char* geo = *(char**)(atomic + 0x18);
    *(unsigned*)(geo + 8) |= 0x40;
    RpGeometryForAllMaterials_70c(geo, SetMaterialAlphaCB_70cae0, (void*)alpha);
}

// Boundary: unproven: objmap low confidence (0x404190-0x4045f0 floating); split by class: CVector / CVector2D / Min.

#include "Entity.h"
#include "Vector.h"
#include <math.h>
#include <windows.h>
#include <string.h>
#include <stdio.h>
#include "Pool.h"
#include "Rect.h"
#include "Vector2D.h"
#include "StreamingInfo_407.h"
#include "QuadTreeNode.h"

// Unit 0x404350-0x4045f0 (no RTTI; end: low objmap boundary). The CRect methods (0x4041c0-0x4042e0) moved to src/Core/Rect.cpp.
// 0x404350
float Min(float a, float b) {
    if (a < b)
        return a;
    return b;
}

// The original's empty default ctor of a CVector local (0x6d2ee6, three in a row).
// 0x404370 target: ??0CVector@@QAE@XZ

// 0x404390
CVector2D::CVector2D(const CVector2D& v) {
    x = v.x;
    y = v.y;
}

void RequestModel_408b00(int id, int flags);         // 0x408b00
void StreamingRemoveModel(int id);                     // 0x408cd0

// Retail leaf entries return incoming ECX without accessing storage. The owning
// types are unestablished; fastcall adapters preserve the observed x86 ABI.
// 0x404380
void* __fastcall Func_404380(void* self) { return self; }

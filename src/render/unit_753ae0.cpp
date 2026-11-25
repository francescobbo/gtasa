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
#include "Unk_70a21d.h"

// Unit 0x753ae0-0x756aa0 (split from platform/unit_70a21d.cpp; start: low objmap boundary, behaviour agrees): sprites.
extern char* gRwEngineInstance; // 0xd23664: RenderWare engine instance (function table)
void* Func_828300(const char* name, const char* mask); // 0x828300 (RenderWare): texture read
int Func_761d10(int prim, void* verts, int nv, void* idx, int ni); // 0x761d10

void  Func_828060(void* tex); // 0x828060 (RenderWare): texture destroy
void* Func_828300(const char* name, const char* mask); // 0x828300 (RenderWare): texture read
struct CSprite_7569b0 {
    void Func_7569b0(const char* name);
    void Delete();  // 0x756980
    void* texture; // +0x0
};

extern float g_ced228; // 0xced228
extern float g_ced224; // 0xced224
extern int gBatchCount_d0baa8;  // 0xd0baa8
extern int gBatchFlag_d0baac;   // 0xd0baac
extern CIm2DVertex gQuadVerts_d012a8[]; // 0xd012a8
extern unsigned short gQuadIdx_ced2a8[];   // 0xced2a8
int Func_761d10(int prim, void* verts, int nv, void* idx, int ni); // 0x761d10

// 0x753ae0
void FlushSpriteBatch_753ae0() {
    if (gBatchCount_d0baa8 <= 0)
        return;
    if (gBatchFlag_d0baac) {
        (*(int (**)(int, int))(gRwEngineInstance + 0x20))(6, 0);
        Func_761d10(3, gQuadVerts_d012a8, gBatchCount_d0baa8 * 4, gQuadIdx_ced2a8, gBatchCount_d0baa8 * 6);
        (*(int (**)(int, int))(gRwEngineInstance + 0x20))(6, 1);
        gBatchCount_d0baa8 = 0;
        return;
    }
    Func_761d10(3, gQuadVerts_d012a8, gBatchCount_d0baa8 * 4, gQuadIdx_ced2a8, gBatchCount_d0baa8 * 6);
    gBatchCount_d0baa8 = 0;
}

// near / far screen z from the RenderWare engine (+0x18, +0x1c)
// 0x753b70 target: ?Func_753b70@@YAXXZ
__declspec(noinline) void Func_753b70() { // the original jumps here from 0x737110
    g_ced228 = *(float*)(gRwEngineInstance + 0x18);
    g_ced224 = *(float*)(gRwEngineInstance + 0x1c);
}

void RwTextureDestroy_828060(void* tex); // 0x828060 (RenderWare)
// 0x756980
void CSprite_7569b0::Delete() {
    if (texture) {
        RwTextureDestroy_828060(texture);
        texture = 0;
    }
}

// 0x7569a0
void Func_7569a0() {}

// Sprite texture by name (no mask), destroying the previous one.
// 0x7569b0
void CSprite_7569b0::Func_7569b0(const char* name) {
    if (texture) {
        Func_828060(texture);
        texture = 0;
    }
    if (name)
        texture = Func_828300(name, 0);
}

struct CSprite_7569f0 {
    void Func_7569f0(const char* name, const char* mask);
    void* SetAddressing(int mode);
    void* texture; // +0x0
};

// Sprite texture by name and mask from the current texture dictionary (both needed).
// 0x7569f0
void CSprite_7569f0::Func_7569f0(const char* name, const char* mask) {
    if (name && mask)
        texture = Func_828300(name, mask);
}

// texture address mode (u and v) in bits 8..15 of the RwTexture's filter/addressing word (+0x50)
// 0x756a60
void* CSprite_7569f0::SetAddressing(int mode) {
    if (!texture)
        return 0;
    unsigned m = mode & 0xf;
    unsigned* f = (unsigned*)((char*)texture + 0x50);
    *f = (((m << 4) | m) << 8) | (*f & 0xffff00ff);
    return texture;
}

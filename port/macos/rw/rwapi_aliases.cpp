// macOS port: the RW functions as the game's units declare them besides rw_api.h (void* for an object, int for an
// enum, CVector for RwV3d ...). On x86 every declaration reached the same address; in a C++ link each parameter list
// is its own symbol, so each one forwards to the SDK prototype (rwapi.cpp). The list follows the linker: when main
// gives a unit rw_api.h's declaration, its line here goes (an unused one is harmless).
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include "rw_api.h"

RwUInt32 RwStreamRead(void* a0, void* a1, int a2) { return RwStreamRead((RwStream*)a0, (void*)a1, (RwUInt32)a2); }
RpClump* RpClumpRender(void* a0) { return RpClumpRender((RpClump*)a0); }
void* RwFrameGetLTM(void* a0) { return RwFrameGetLTM((RwFrame*)a0); }  // rw_min.h
RwMatrix* RwMatrixScale(void* a0, CVector const* a1, int a2) { return RwMatrixScale((RwMatrix*)a0, (const RwV3d*)a1, (RwOpCombineType)a2); }
RwStream* RwStreamWrite(void* a0, void const* a1, int a2) { return RwStreamWrite((RwStream*)a0, (const void*)a1, (RwUInt32)a2); }
RwBool RpClumpDestroy(void* a0) { return RpClumpDestroy((RpClump*)a0); }
RwMatrix* RwMatrixRotate(void* a0, CVector const* a1, float a2, int a3) { return RwMatrixRotate((RwMatrix*)a0, (const RwV3d*)a1, (RwReal)a2, (RwOpCombineType)a3); }
void* RwIm3DTransform(void* a0, unsigned int a1, void* a2, unsigned int a3) { return RwIm3DTransform((RwIm3DVertex*)a0, (RwUInt32)a1, (RwMatrix*)a2, (RwUInt32)a3); }
RwBool RwMatrixDestroy(void* a0) { return RwMatrixDestroy((RwMatrix*)a0); }
RwMatrix* RwMatrixMultiply(RwMatrix* a0, RwMatrix* a1, RwMatrix* a2) { return RwMatrixMultiply((RwMatrix*)a0, (const RwMatrix*)a1, (const RwMatrix*)a2); }
RwMatrix* RwMatrixMultiply(void* a0, RwMatrix* a1, void* a2) { return RwMatrixMultiply((RwMatrix*)a0, (const RwMatrix*)a1, (const RwMatrix*)a2); }
RwBool RwTextureDestroy(void* a0) { return RwTextureDestroy((RwTexture*)a0); }
RwInt32 RpHAnimIDGetIndex(void* a0, int a1) { return RpHAnimIDGetIndex((RpHAnimHierarchy*)a0, (RwInt32)a1); }
RwV3d* RwV3dTransformPoint(CVector* a0, CVector* a1, RwMatrix* a2) { return RwV3dTransformPoint((RwV3d*)a0, (const RwV3d*)a1, (const RwMatrix*)a2); }
RpClump* RpClumpForAllAtomics(void* a0, RpAtomicCallBack a1, void* a2) { return RpClumpForAllAtomics((RpClump*)a0, (RpAtomicCallBack)a1, (void*)a2); }
RpClump* RpClumpForAllAtomics(void* a0, void* a1, void* a2) { return RpClumpForAllAtomics((RpClump*)a0, (RpAtomicCallBack)a1, (void*)a2); }
RwFrame* RwFrameForAllObjects(void* a0, void* a1, void* a2) { return RwFrameForAllObjects((RwFrame*)a0, (RwObjectCallBack)a1, (void*)a2); }
RwFrame* RwFrameUpdateObjects(void* a0) { return RwFrameUpdateObjects((RwFrame*)a0); }
RwV3d* RwV3dTransformPoints(CVector* a0, CVector const* a1, int a2, RwMatrix* a3) { return RwV3dTransformPoints((RwV3d*)a0, (const RwV3d*)a1, (RwInt32)a2, (const RwMatrix*)a3); }
RwV3d* RwV3dTransformPoints(CVector* a0, CVector const* a1, int a2, void const* a3) { return RwV3dTransformPoints((RwV3d*)a0, (const RwV3d*)a1, (RwInt32)a2, (const RwMatrix*)a3); }
RwV3d* RwV3dTransformPoints(CVector* a0, void const* a1, int a2, void const* a3) { return RwV3dTransformPoints((RwV3d*)a0, (const RwV3d*)a1, (RwInt32)a2, (const RwMatrix*)a3); }
RwV3d* RwV3dTransformPoints(float* a0, float const* a1, int a2, void* a3) { return RwV3dTransformPoints((RwV3d*)a0, (const RwV3d*)a1, (RwInt32)a2, (const RwMatrix*)a3); }
RwV3d* RwV3dTransformVector(CVector* a0, CVector* a1, RwMatrix* a2) { return RwV3dTransformVector((RwV3d*)a0, (const RwV3d*)a1, (const RwMatrix*)a2); }
RpSkin* RpSkinGeometryGetSkin(void* a0) { return RpSkinGeometryGetSkin((RpGeometry*)a0); }
RwBool RwIm3DRenderPrimitive(int a0) { return RwIm3DRenderPrimitive((RwPrimitiveType)a0); }
RwBool RtQuatConvertFromMatrix(RtQuat* a0, void const* a1) { return RtQuatConvertFromMatrix((RtQuat*)a0, (const RwMatrix*)a1); }
void* RtQuatConvertFromMatrix(void* a0, void const* a1) { return (void*)(intptr_t)RtQuatConvertFromMatrix((RtQuat*)a0, (const RwMatrix*)a1); }  // rw_min.h
RwCamera* RwCameraSetNearClipPlane(void* a0, float a1) { return RwCameraSetNearClipPlane((RwCamera*)a0, (RwReal)a1); }
RwBool RwIm3DRenderIndexedPrimitive(int a0, void* a1, int a2) { return RwIm3DRenderIndexedPrimitive((RwPrimitiveType)a0, (RwImVertexIndex*)a1, (RwInt32)a2); }
RwMatrix* RpHAnimHierarchyGetMatrixArray(void* a0) { return RpHAnimHierarchyGetMatrixArray((RpHAnimHierarchy*)a0); }

// MemoryMgr.cpp defines RwMalloc / RwMallocAlign (game code, 0x778660 / 0x778710) with int parameters
void* RwMalloc(size_t size, int hint);                 // 0x778660
void* RwMallocAlign(int size, int align, int hint);    // 0x778710
void* RwMalloc(size_t size, RwUInt32 hint) { return RwMalloc(size, (int)hint); }
void* RwMalloc(int size, int hint) { return RwMalloc((size_t)size, hint); }
void* RwMalloc(unsigned int size, int hint) { return RwMalloc((size_t)size, hint); }
void* RwMallocAlign(RwUInt32 size, RwUInt32 align, RwUInt32 hint) { return RwMallocAlign((int)size, (int)align, (int)hint); }

// include/ControllerCameraDrafts.h declares these two without parameters (`(...)`). On arm64 a variadic call passes
// every argument on the stack, 8 bytes each, and C++17 has no va_start without a named parameter: each one is a
// trampoline that loads the SDK's parameters from the stack into x0-x3 and branches to the SDK function.
extern "C" RwV3d* port_RwV3dTransformPoints(RwV3d* out, const RwV3d* in, RwInt32 n, const RwMatrix* m) {
    return RwV3dTransformPoints(out, in, n, m);
}
extern "C" RwMatrix* port_RwMatrixScale(RwMatrix* m, const RwV3d* scale, int op) {
    return RwMatrixScale(m, scale, (RwOpCombineType)op);
}
#if defined(__aarch64__) && defined(__APPLE__)
asm(".text\n"
    ".globl __Z20RwV3dTransformPointsz\n"
    ".p2align 2\n"
    "__Z20RwV3dTransformPointsz:\n"
    "    ldp x0, x1, [sp]\n"
    "    ldp x2, x3, [sp, #16]\n"
    "    b _port_RwV3dTransformPoints\n"
    ".globl __Z13RwMatrixScalez\n"
    ".p2align 2\n"
    "__Z13RwMatrixScalez:\n"
    "    ldp x0, x1, [sp]\n"
    "    ldr x2, [sp, #16]\n"
    "    b _port_RwMatrixScale\n");
#endif

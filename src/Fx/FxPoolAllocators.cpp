// Fx particle pool allocators: 33 wrappers of gFxManager.m_pool.GetMem, 0x4ab100-0x4ab4e0 (one per
// allocation site; each is a separate function, so the object boundary is not known). Boundary: unproven, theme name.
#include "Vector.h"
#include "Fx.h"

// 0x4ab100
void* Func_4ab100(int a0) { return gFxManager.m_pool.GetMem(a0, sizeof(void*)); }

// 0x4ab120
void* Func_4ab120(int a0) { return gFxManager.m_pool.GetMem(a0, sizeof(void*)); }

// 0x4ab140
void* Func_4ab140(int a0) { return gFxManager.m_pool.GetMem(a0, sizeof(void*)); }

// 0x4ab160
void* Func_4ab160(int a0) { return gFxManager.m_pool.GetMem(a0, sizeof(void*)); }

// 0x4ab180
void* Func_4ab180(int a0) { return gFxManager.m_pool.GetMem(a0, sizeof(void*)); }

// 0x4ab1a0
void* Func_4ab1a0(int a0) { return gFxManager.m_pool.GetMem(a0, sizeof(void*)); }

// 0x4ab1c0
void* Func_4ab1c0(int a0) { return gFxManager.m_pool.GetMem(a0, sizeof(void*)); }

// 0x4ab1e0
void* Func_4ab1e0(int a0) { return gFxManager.m_pool.GetMem(a0, sizeof(void*)); }

// 0x4ab200
void* Func_4ab200(int a0) { return gFxManager.m_pool.GetMem(a0, sizeof(void*)); }

// 0x4ab220
void* Func_4ab220(int a0) { return gFxManager.m_pool.GetMem(a0, sizeof(void*)); }

// 0x4ab240
void* Func_4ab240(int a0) { return gFxManager.m_pool.GetMem(a0, sizeof(void*)); }

// 0x4ab260
void* Func_4ab260(int a0) { return gFxManager.m_pool.GetMem(a0, sizeof(void*)); }

// 0x4ab280
void* Func_4ab280(int a0) { return gFxManager.m_pool.GetMem(a0, sizeof(void*)); }

// 0x4ab2a0
void* Func_4ab2a0(int a0) { return gFxManager.m_pool.GetMem(a0, sizeof(void*)); }

// 0x4ab2c0
void* Func_4ab2c0(int a0) { return gFxManager.m_pool.GetMem(a0, sizeof(void*)); }

// 0x4ab2e0
void* Func_4ab2e0(int a0) { return gFxManager.m_pool.GetMem(a0, sizeof(void*)); }

// 0x4ab300
void* Func_4ab300(int a0) { return gFxManager.m_pool.GetMem(a0, sizeof(void*)); }

// 0x4ab320
void* Func_4ab320(int a0) { return gFxManager.m_pool.GetMem(a0, sizeof(void*)); }

// 0x4ab340
void* Func_4ab340(int a0) { return gFxManager.m_pool.GetMem(a0, sizeof(void*)); }

// 0x4ab360
void* Func_4ab360(int a0) { return gFxManager.m_pool.GetMem(a0, sizeof(void*)); }

// 0x4ab380
void* Func_4ab380(int a0) { return gFxManager.m_pool.GetMem(a0, sizeof(void*)); }

// 0x4ab3a0
void* Func_4ab3a0(int a0) { return gFxManager.m_pool.GetMem(a0, sizeof(void*)); }

// 0x4ab3c0
void* Func_4ab3c0(int a0) { return gFxManager.m_pool.GetMem(a0, sizeof(void*)); }

// 0x4ab3e0
void* Func_4ab3e0(int a0) { return gFxManager.m_pool.GetMem(a0, sizeof(void*)); }

// 0x4ab400
void* Func_4ab400(int a0) { return gFxManager.m_pool.GetMem(a0, sizeof(void*)); }

// 0x4ab420
void* Func_4ab420(int a0) { return gFxManager.m_pool.GetMem(a0, sizeof(void*)); }

// 0x4ab440
void* Func_4ab440(int a0) { return gFxManager.m_pool.GetMem(a0, sizeof(void*)); }

// 0x4ab460
void* Func_4ab460(int a0) { return gFxManager.m_pool.GetMem(a0, sizeof(void*)); }

// 0x4ab480
void* Func_4ab480(int a0) { return gFxManager.m_pool.GetMem(a0, sizeof(void*)); }

// 0x4ab4a0
void* Func_4ab4a0(int a0) { return gFxManager.m_pool.GetMem(a0, sizeof(void*)); }

// 0x4ab4c0
void* Func_4ab4c0(int a0) { return gFxManager.m_pool.GetMem(a0, sizeof(void*)); }

// 0x4ab4e0
void* Func_4ab4e0(int a0) { return gFxManager.m_pool.GetMem(a0, sizeof(void*)); }

// the point of segment a-b closest to p (t clamped to [0, 1])

#pragma once
// the effects memory pool (CFxMemoryPool; the global at 0xb126fc is the effects manager's m_pool, +0xac of 0xb12650).
// Own header: Fx.h (the manager) and FxInfo.h (the blueprint classes' operator new) both need the complete type.

// the effects memory: one block, bump allocated, shrunk to what was used after loading
struct CFxMemoryPool {
    CFxMemoryPool();                   // 0x4b1260 (nothing to do)
    ~CFxMemoryPool();                  // 0x4b1270 (nothing to do; the manager's destructor calls it)
    void Reset();                      // 0x4b12d0
    bool Init();                       // 0x4b1280 (1 MB)
    void* GetMem(int size, int align); // 0x4b12e0
    void Optimise();                   // 0x4b1310
    char* m_data;                      // +0x0
    int m_size;                        // +0x4
    int m_used;                        // +0x8
    void Exit();  // 0x4b12c0 frees m_data (name from gta-reversed FxMemoryPool_c::Exit)
};

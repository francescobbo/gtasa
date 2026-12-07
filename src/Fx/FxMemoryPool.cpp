#include <string.h>
#include "Fx.h"
#include "FxManager.h"
extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);
// CFxMemoryPool (0x4b1260-0x4b1330): an object file of its own (gta-reversed: FxMemoryPool.cpp). The effects manager
// calls Init, Reset and Exit and never inlines them.


// 0x4b1260
CFxMemoryPool::CFxMemoryPool() {}

// 0x4b1270
CFxMemoryPool::~CFxMemoryPool() {}

void* RwMalloc(int size, int hint);               // 0x778660
void* RwRealloc(void* mem, size_t newSize, unsigned int hint); // 0x778690
// 0x4b1280 target: ?Init@CFxMemoryPool@@QAE_NXZ
bool CFxMemoryPool::Init() {
    m_size = 0x100000;
    m_used = 0;
    m_data = (char*)RwMalloc(0x100000, 0);
    if (!m_data)
        return false;
    memset(m_data, 0, m_size);
    return true;
}

// 0x4b12d0 target: ?Reset@CFxMemoryPool@@QAEXXZ
void CFxMemoryPool::Reset() { m_used = 0; }

// name from gta-reversed FxMemoryPool_c::Exit
// 0x4b12c0
// Partial reconstruction: the free call (0x778680) is unwritten.
void CFxMemoryPool::Exit() {
    if ((void*)m_data != (void*)0x0) {
        (gta_missing_at(0x4b12c7, "unwritten call"));
    }
}

// 0x4b12e0
void* CFxMemoryPool::GetMem(int size, int align) {
    int rem = (unsigned)m_used % (unsigned)align;
    if (rem > 0)
        m_used = m_used - rem + align;
    int at = m_used;
    m_used = at + size;
    return m_data + at;
}

// 0x4b1310
void CFxMemoryPool::Optimise() {
    m_data = (char*)RwRealloc(m_data, m_used, 0);
    m_size = m_used;
}


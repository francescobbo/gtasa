// RenderWare-backed allocation callbacks; the owning library is not established.
#include <string.h>
void RwFree(int);                 // 0x778680
int RwRealloc_fx1(int, int, int); // 0x778690

void* RwMalloc(int size, int hint);                   // 0x778660
void* MemCalloc(unsigned n, unsigned size, int hint); // 0x7786b0

// a cleared block (a library's malloc hook)
// 0x50dfa0
void* AudioRwMallocZeroed(unsigned size) {
    void* p = RwMalloc(size, 0);
    if (p)
        memset(p, 0, size);
    return p;
}

// 0x50dfd0
void AudioRwFree(int a0) { RwFree(a0); }

// 0x50e020
int AudioRwRealloc(int a0, int a1) { return RwRealloc_fx1(a0, a1, 0); }

// calloc through the rw allocator, cleared again
// 0x50dfe0
void* AudioRwCallocZeroed(unsigned n, unsigned size) {
    void* p = MemCalloc(n, size, 0);
    if (p)
        memset(p, 0, n * size);
    return p;
}

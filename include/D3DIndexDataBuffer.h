#pragma once
#include <windows.h>
#include <d3d9.h>
// D3DIndexDataBuffer: a free list of released D3D index buffers of one size class (buffer i of the table holds those
// of up to (i + 1) * 100 indices, the 17th the bigger ones). Name and field names from gta-reversed's
// D3DIndexDataBuffer (RenderWare/), checked by behaviour: 0x764270 stores format and max count, allocates
// the array; 0x7642c0 releases every buffer (vtable slot 2) and empties the list; 0x764360 takes the smallest
// buffer of at least n indices out; 0x7644b0 sums GetDesc().Size (vtable slot 13). The table is at 0xd13e58
// (stride 0x18), see D3DResourceSystem.cpp.
class D3DIndexDataBuffer {
public:
    void Setup(D3DFORMAT format, int maxNumIndices, unsigned capacity);  // 0x764270 (the table's init inlines it)
    void Clear();                                                       // 0x7642c0
    void Destroy();                                                     // 0x7642f0
    IDirect3DIndexBuffer9* Pop(int numIndices);                         // 0x764360
    bool Push(IDirect3DIndexBuffer9* indexBuffer);                      // 0x7643f0 (counts the push first)
    void Resize(int newCapacity);                                       // 0x764420
    int GetTotalDataSize();                                             // 0x7644b0
    bool PushWithoutIncreasingCounter(IDirect3DIndexBuffer9* indexBuffer); // 0x764d80

    D3DFORMAT m_Format;                    // +0x0 (0x65 = D3DFMT_INDEX16)
    int m_MaxNumIndices;                   // +0x4 (only set, never read)
    int m_Capacity;                        // +0x8
    int m_NumIndexBuffersCounter;          // +0xc (increased by every push, decreased by the take: not the real count)
    int m_NumIndexBuffers;                 // +0x10
    IDirect3DIndexBuffer9** m_IndexBuffers; // +0x14
};
typedef char D3DIndexDataBuffer_size_check[sizeof(D3DIndexDataBuffer) == 0x18 || sizeof(void*) != 4 ? 1 : -1];

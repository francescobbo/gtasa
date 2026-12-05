#pragma once
#include <windows.h>
#include <d3d9.h>
// D3DTextureBuffer: a free list of released D3D textures of one format and size (the first one of the 17 holds
// those of any format and size). Name and field names from gta-reversed's D3DTextureBuffer (RenderWare/), checked
// by behaviour: 0x763f40 sets format/width/levels/capacity, allocates the array and zeroes both counts;
// 0x763f90 releases every texture (vtable slot 2) and empties the list; 0x764030 takes the one matching
// (format, width, height, levels) out. The table of 17 is at 0xd13c78 (stride 0x1c), see D3DResourceSystem.cpp.
class D3DTextureBuffer {
public:
    void Setup(D3DFORMAT format, int width, int levels, int capacity);                       // 0x763f40
    void Clear();                                                                            // 0x763f90
    void Destroy();                                                                          // 0x763fc0
    __declspec(noinline) IDirect3DTexture9* Pop(D3DFORMAT format, int width, int height, int levels); // 0x764030
    bool Push(IDirect3DTexture9* texture);                                                   // 0x7640c0 (counts the push first)
    void Resize(int newCapacity);                                                            // 0x7640f0
    int GetTotalDataSize();                                                                  // 0x764180
    bool PushWithoutIncreasingCounter(IDirect3DTexture9* texture);                           // 0x764d50

    D3DFORMAT m_Format;               // +0x0
    int m_Width;                      // +0x4
    int m_Levels;                     // +0x8 (0 = full chain, 1 = one level, -1 = any)
    int m_Capacity;                   // +0xc
    int m_NumTexturesCounter;         // +0x10 (increased by every push, decreased by the take: not the real count)
    int m_NumTextures;                // +0x14
    IDirect3DTexture9** m_Textures;   // +0x18
};
typedef char D3DTextureBuffer_size_check[sizeof(D3DTextureBuffer) == 0x1c || sizeof(void*) != 4 ? 1 : -1];

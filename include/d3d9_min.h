#pragma once
// Minimal Direct3D 9 declarations (the DirectX SDK is not in the toolchain): the vertex declaration element.
struct D3DVERTEXELEMENT9 {
    unsigned short Stream;
    unsigned short Offset;
    unsigned char Type;
    unsigned char Method;
    unsigned char Usage;
    unsigned char UsageIndex;
};
// The two COM interfaces the vertex callbacks call (CustomPipelines.cpp). Slots and signatures as in the SDK's
// d3d9.h (msvc/winsdk/Include/d3d9.h): IUnknown 0-2, then the interface's own methods. Only Lock, Unlock and
// GetDeclaration are called; the rest keep the slots in place. HRESULT is written as int (no windows.h here).
struct IDirect3DVertexDeclaration9 {
    virtual int __stdcall QueryInterface(void* riid, void** ppvObj) = 0;                  // 0
    virtual unsigned __stdcall AddRef() = 0;                                              // 1
    virtual unsigned __stdcall Release() = 0;                                             // 2
    virtual int __stdcall GetDevice(void** ppDevice) = 0;                                 // 3
    virtual int __stdcall GetDeclaration(D3DVERTEXELEMENT9* pElement, unsigned* pNumElements) = 0; // 4
};
struct IDirect3DVertexBuffer9 {
    virtual int __stdcall QueryInterface(void* riid, void** ppvObj) = 0;                  // 0
    virtual unsigned __stdcall AddRef() = 0;                                              // 1
    virtual unsigned __stdcall Release() = 0;                                             // 2
    virtual int __stdcall GetDevice(void** ppDevice) = 0;                                 // 3
    virtual int __stdcall SetPrivateData(const void* refguid, const void* pData, unsigned sizeOfData, unsigned flags) = 0; // 4
    virtual int __stdcall GetPrivateData(const void* refguid, void* pData, unsigned* pSizeOfData) = 0; // 5
    virtual int __stdcall FreePrivateData(const void* refguid) = 0;                       // 6
    virtual unsigned __stdcall SetPriority(unsigned priorityNew) = 0;                     // 7
    virtual unsigned __stdcall GetPriority() = 0;                                         // 8
    virtual void __stdcall PreLoad() = 0;                                                 // 9
    virtual int __stdcall GetType() = 0;                                                  // 10 D3DRESOURCETYPE
    virtual int __stdcall Lock(unsigned offsetToLock, unsigned sizeToLock, unsigned char** ppbData, unsigned flags) = 0; // 11 (SDK: void**; the callbacks pass a byte pointer, RwUInt8*)
    virtual int __stdcall Unlock() = 0;                                                   // 12
    virtual int __stdcall GetDesc(void* pDesc) = 0;                                       // 13 D3DVERTEXBUFFER_DESC*
};

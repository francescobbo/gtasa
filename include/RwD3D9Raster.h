#pragma once
// RenderWare D3D9 driver structures used by the raster / native texture code (src/Models/unit_4d3c7e.cpp).
#include <unknwn.h>
#include <windows.h>
#include <d3d9.h>
#include "CRasterPalette.h"

class CRwPluginData { // name inferred: 0x4d5de0 stores its 2nd argument at +0 and returns 1 like a RenderWare plugin constructor callback (object, offset)
public:
    void Func_4d7f20(short a0);
    void Func_4d7f30(short a0);
    int field_0; // +0x0
    char pad_4[0x2];
    short field_6; // +0x6
    short field_8; // +0x8
};

class CRwPluginDataCopy { // name inferred: 0x4d5e00 copies four fields between two objects and returns 1 like a plugin copy callback (dst, src)
public:
    int field_0;  // +0x0
    int field_4;  // +0x4
    int field_8;  // +0x8
    int field_c;  // +0xc
    int field_10; // +0x10
    int field_14; // +0x14
    int field_18; // +0x18
    char pad_1c[0x4];
    char field_20; // +0x20
    char pad_21[0x2];
    char field_23; // +0x23
};

struct CRaster {             // RenderWare raster (0x34 bytes as used here)
    CRaster* parent;         // +0x0
    void* pixels;            // +0x4
    void* palette;           // +0x8
    int width;               // +0xc
    int height;              // +0x10
    int depth;               // +0x14
    int stride;              // +0x18
    short offX, offY;        // +0x1c
    unsigned char type;      // +0x20: 0 normal, 1 z buffer, 2 camera, 3, 4 texture, 5 camera texture
    unsigned char flags;     // +0x21: 0x80 = don't allocate
    unsigned char privFlags; // +0x22
    unsigned char format;    // +0x23: format bits >> 8
    void* origPixels;        // +0x24
    int origWidth;           // +0x28
    int origHeight;          // +0x2c
};
struct CRasterExt {                   // plugin data at gRasterExtOffset (0x4d3e60)
    void* texture;                    // +0x0: IDirect3DTexture9 / cube / surface
    CRasterPalette* palette;          // +0x4: 0x404-byte palette block, id at +0x400 (CRasterPalette.h)
    unsigned char alpha;              // +0x8
    unsigned char cube;               // +0x9: low nibble
    unsigned char autoMip;            // +0xa: low nibble
    unsigned char lockedLevel;        // +0xb: mip level while locked (0xff = none)
    IDirect3DSurface9* lockedSurface; // +0xc
    D3DLOCKED_RECT lockedRect;        // +0x10
    D3DFORMAT d3dFormat;              // +0x18
    void* field_1c;                   // +0x1c: COM object (released by the plugin destructor)
    HWND field_20;                    // +0x20: camera raster window (hDeviceWindow of its additional swap chain)
};
struct CFormatInfo {
    D3DFORMAT fmt;
    unsigned char depth, alpha, pad[2];
};
struct CListNode {
    CRaster* raster;
    CListNode* next;
};

struct RwRect {
    int x, y, w, h;
};
struct CNativeTexHeader1 {
    int platform;
    unsigned filterAddressing;
    char name[32];
    char mask[32];
}; // 0x48
struct CNativeTexHeader2 { // 0x10
    unsigned rasterFormat;
    D3DFORMAT d3dFormat;
    unsigned short width, height;
    unsigned char depth, numLevels, rasterType, flags; // flags: 1 alpha, 2 cube, 4 auto mipmap, 8 compressed
};

struct RwRaster;
struct RwTexture {
    RwRaster* raster;           // +0x0 (RW SDK: the texture's raster; Func_743490 reads it)
    unsigned char field_4[0xc];  // +0x4 not read yet
    unsigned char field_10;      // +0x10 byte, set to 0x40 by Func_5d0bb0 (unit_5cddb0.cpp)
    unsigned char field_11[0x3f]; // +0x11 not read yet
    unsigned filterAddressing; // +0x50
    int refCount;               // +0x54 (0x70b0a0 takes a reference to the plate texture)
};

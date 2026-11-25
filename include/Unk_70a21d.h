#pragma once
// Shared by the units split from platform/unit_70a21d.cpp.
#include "Rgba_72f340.h"

// ---- Rockstar's RenderWare plugins (ids 0x253f2xx). The register calls are RenderWare 3.6 library
// code: (size, id, ctor, dtor, copy) like Rp*RegisterPlugin, (id, read, write, getSize) like
// Rp*RegisterPluginStream; which object type each one is for is not established.
typedef void* (*PluginCB)(void* obj, int offset, int size);
struct CIm2DVertex { float x, y, z, rhw; unsigned color; float u, v; };
struct CFontSprite_737150 {
    void SetRenderState();                                         // 0x757660
    void Draw(const CRect& rc, const CRGBA_72f340& c);      // 0x757ee0
    void* texture;
};

// Boundary: unproven (objmap low confidence). Named by content: most functions use the D3D9 / RwRaster tracking
// (shutdown at 0x4d5620 and 0x4d6240). The unit also holds a few CWeaponModelInfo, CAnimBlendAssocGroup and
// RpAnimBlend-area functions, kept together (one address run; splitting broke no evidence but no proof either).
// 0x4d3c7e-0x4d8050: trivial functions.
#include <ctype.h>
#include <string.h>
#include <unknwn.h>
#include <windows.h>
#include <d3d9.h>
#include "RwGlobals.h"
#include "StaticObjects.h"
#include "BaseModelInfo.h"
#include "CWeaponModelInfo.h"
#include "AnimBlendHierarchy.h"
#include "AnimBlendAssocGroup.h"
#include "RwD3D9Raster.h"
#include "rw_api.h"
#include "RpAtomic.h"
#include "CQuadVertex.h"
#include "RwResEntry.h"
#include "ModelInfoClasses.h"
#include "RwHelpers.h"
#include "VisibilityPlugins.h"
#include "RasterTracking.h"

enum { kRasterStreamChunkBytes = 1024 };
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.

// ---- merged from the exe bring-up (build/exe/pending) ----
extern IDirect3DSurface9* gBackBuffer; // 0xd23770

// RenderWare engine plugin call (0x82f900 is called like RwEngineRegisterPlugin(size, id, ctor,
// dtor, copy); RW 3.6 is statically linked, see binary-facts). RW's own function at 0x82a7a0 is a
// `jmp` to 0x4d3e60, so the game replaces it.

int gRasterExtOffset; // 0xbc60f0 plugin data offset
// One 4-byte entry of the table at 0xbc5ef0 (name follows behaviour). 0x4d3e60 fills .flags by raster format
// index; the display code reads the bytes by D3DFORMAT: [0] alpha, [1] depth, [2..3] the raster format word.
union CRasterFormatEntry {
    unsigned flags;
    unsigned char b[4];
    struct {
        unsigned char alpha;
        unsigned char depth;
        unsigned short format;
    } display;
};
CRasterFormatEntry gFormatEntries[0x80]; // 0xbc5ef0

// D3D9 raster creation: RenderWare 3.6's D3D9 driver code (raster layout, RW memory hints 0x30411,
// RwEngineInstance function table) compiled into the game (RW's own copy is redirected here, see
// 0x82a7a0 -> 0x4d3e60). Names follow behaviour; RenderWare field names would be from memory.
// The original passes the raster / extension in edi/esi/ebx to its static helpers; here they are
// ordinary arguments.

// Raster format table, indexed by (rasterFlags >> 8) & 0xf: D3D format, bit depth, alpha. Entries 0..10 only; the
// original's index range ends there (the bytes from 0x8a6270 on belong to the anim vtables).
extern const CFormatInfo gFormatTable[11] = { // 0x8a6218 (.rdata: const)
    {D3DFMT_UNKNOWN, 0, 0, {0, 0}},
    {D3DFMT_A1R5G5B5, 16, 1, {0, 0}},
    {D3DFMT_R5G6B5, 16, 0, {0, 0}},
    {D3DFMT_A4R4G4B4, 16, 1, {0, 0}},
    {D3DFMT_L8, 8, 0, {0, 0}},
    {D3DFMT_A8R8G8B8, 32, 1, {0, 0}},
    {D3DFMT_X8R8G8B8, 32, 0, {0, 0}},
    {D3DFMT_D16, 16, 0, {0, 0}},
    {D3DFMT_D24X8, 32, 0, {0, 0}},
    {D3DFMT_D32, 32, 0, {0, 0}},
    {D3DFMT_X1R5G5B5, 16, 0, {0, 0}},
};
extern IDirect3D9* gD3D; // 0xd23760
extern UINT gAdapter; // 0xd23764
extern D3DDEVTYPE gDeviceType;       // 0x959d68 (value 1 in the exe, D3DDEVTYPE_HAL)
extern D3DFORMAT gAdapterFormat; // 0xd283b0
extern int gDisplayDepth; // 0xd283b4
extern int gZBufferDepth; // 0xd283bc
extern DWORD gCaps2; // 0xd283cc
extern unsigned char gTextureCapsByte; // 0xd283fc
extern IDirect3DDevice9* gDevice; // 0xd23768
extern HWND gDeviceWindow; // 0xd2375c
extern void* gDefaultDepthSurface; // 0xd2376c
RwFreeList* gRasterNodeList; // 0xbc6110 free list of CListNode
static CListNode* gRasterList; // 0xbc610c (file-static: 0x4d5560 loads the head before the raster store)
RwFreeList* gPaletteFreeList; // 0xbc6108
unsigned gFreeIdCount; // 0xbc60f8
unsigned gFreeIdCapacity; // 0xbc60fc
unsigned gNextPaletteId; // 0xbc6100
unsigned short* gFreeIds; // 0xbc6104

void Func_8335c0(int* width, int* height, unsigned typeAndFormat);                // 0x8335c0: RW D3D9 driver internal, no SDK name: rounds a raster's width/height for its type and format
HRESULT CreatePooledTexture(int w, int h, int levels, D3DFORMAT fmt, void** out); // 0x764610 (Entity/Vehicle/VehicleRender.cpp)

#define RWALLOC(list) (gRwEngineInstance->memoryAlloc(list, 0x30411))

void SetAtomicAlpha(void* atomic, int alpha);                             // 0x70caf0
HRESULT CreateIndexBuffer_764880(int n, int unused, IDirect3DIndexBuffer9** out); // 0x764880 (D3DResourceSystem.cpp)
void ReleaseIndexBuffer(IDirect3DIndexBuffer9* ib);               // 0x764fd0 (D3DResourceSystem.cpp)
// ---- raster-to-raster copies (the game's replacements called from RenderWare through 0x82bcbd).
// The original passes the source raster / rect in esi / ebx (0x4d4780) and in ecx/edx/eax
// (0x4d4ee0); here they are static functions with ordinary arguments.
RwRaster* gDestRaster_bc60f4; // 0xbc60f4 the destination raster (camera or texture)
extern DWORD gStretchRectCaps; // 0xd284b4 StretchRect filter caps
CQuadVertex gQuadVerts_bc5e80[4]; // 0xbc5e80 x, y, z, rhw, colour, u, v
void SetRenderTarget_82a760(int i, void* surface);             // 0x82a760: RW D3D9 driver internal, no SDK name: device SetRenderTarget(index, surface), cached at 0xd23bd0
void SetDepthStencil_82a730(void* surface);                    // 0x82a730: RW D3D9 driver internal, no SDK name: device SetDepthStencilSurface, cached at 0xd23bcc
int BeginScene_82cb50();                                       // 0x82cb50: RW D3D9 driver internal, no SDK name: TestCooperativeLevel, then the device-lost / Reset handling
void GetSamplerState_832060(int state, void* v);                // 0x832060: RW D3D9 driver internal, no SDK name: the RW render-state get (states 1..30)
void SetSamplerState_832c70(int state, int v);                 // 0x832c70: RW D3D9 driver internal, no SDK name: the RW render-state set
void SetAlpha(int on);                                         // 0x8328f0: RW D3D9 driver internal, no SDK name: the cached alpha-blend enable render state
void SetSrcBlend_832480(int v);                                // 0x832480: RW D3D9 driver internal, no SDK name: the cached source blend render state
void SetDestBlend_8324d0(int v);                               // 0x8324d0: RW D3D9 driver internal, no SDK name: the cached destination blend render state
void DrawPrimitiveUP_830350(int type, void* verts, int count); // 0x830350: RW D3D9 driver internal, no SDK name: Im2D-style DrawPrimitiveUP, switch on the primitive type
int RwD3D9SetTexture_832520(void* raster, unsigned stage);     // 0x832520: RW D3D9 driver internal, no SDK name: binds a raster's texture to a stage through the raster plugin (0xbc60f0)
extern D3DPRESENT_PARAMETERS gPresentParams; // 0xd28500
extern UINT gRasterRefWidth; // 0xd283a4 reference width for camera rasters
extern UINT gRasterRefHeight; // 0xd283a8 reference height
void* RwD3D9GetStoredTexture_8326a0(unsigned stage);       // 0x8326a0: RW D3D9 driver internal, no SDK name: the texture stored for a stage (0xd26048 + 24 * stage)
int RwD3D9SetTexture_832520(void* raster, unsigned stage); // 0x832520: RW D3D9 driver internal, no SDK name: binds a raster's texture to a stage through the raster plugin (0xbc60f0)
void ReleasePooledTexture_764df0(IDirect3DTexture9* t);    // 0x764df0 (D3DResourceSystem.cpp)
// ---- Native texture read (D3D9 platform id 9), like RenderWare's D3D9 driver.
extern DWORD gCubeTextureCaps; // 0xd28404 & 0x30000 = mipmapped cube textures
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies).
float gGameAccelerationConst_RasterTracking = 0.0004f; // 0x9177b8
// 0x899d20 target: ??__EgGameAccelerationConstX10_RasterTracking@@YAXXZ
float gGameAccelerationConstX10_RasterTracking = gGameAccelerationConst_RasterTracking * 10.0; // 0xbc5e7c
void ConvertColourFromRGBA_8338c0(void* out, void* rgba, unsigned format); // 0x8338c0: RW D3D9 driver internal, no SDK name: RGBA to a pixel of the raster format
void ConvertColourToRGBA_833670(void* out, void* in, unsigned format);     // 0x833670: RW D3D9 driver internal, no SDK name: a pixel of the raster format to RGBA
void RwImageSetFromRaster_4d7(void* image, RwRaster* r, int a); // 0x833ac0: RW D3D9 driver internal (the raster-to-image path of RwImageSetFromRaster), no SDK name
void RwRasterSetFromImage_4d7(RwRaster* r, void* image, int a); // 0x834a30: RW D3D9 driver internal (the image-to-raster path of RwRasterSetFromImage), no SDK name

// CWeaponModelInfo init: clump init, then no weapon info (+0x24)
// 0x4d3c80
void CWeaponModelInfo::Init() {
    CClumpModelInfo::Init(); // 0x4cee70: the base's Init, called directly
    m_weaponInfo = 0;
}

// weapon SetClump: weapon render callback; the gun flash starts invisible
// 0x4d3ca0
void CWeaponModelInfo::SetClump(RpClump* clumpArg) {
    void* clump = clumpArg;
    CClumpModelInfo::SetClump(clumpArg); // 0x4cefb0
    RpClumpForAllAtomics((RpClump *)clump, Fn_lit, (void *)((intptr_t)RenderWeaponCB));
    void* f = GetFrameFromName(clump, "gunflash");
    if (!f)
        return;
    char* a = (char*)GetFirstObject(f);
    if (!a)
        return;
    SetAtomicAlpha(a, 0);
    a[2] = 0;
    RpMaterial* material = ((RpAtomic*)a)->geometry->matList.materials[0];
    material->surfaceProps.ambient = 16.0f;
}

// a 16-bit index buffer for n indices (from the pool)
// 0x4d3d10
int Func_4d3d10(int n, void** out) { return CreateIndexBuffer_764880(n, 0x65, (IDirect3DIndexBuffer9**)out) >= 0; }

// resource entry destroy callback (instanced mesh): the owner (geometry, or an atomic's geometry)
// told unless locked, then the index buffer, +0x4c and the two vertex streams (+0x28, 0x10 each:
// buffer, offset, stride, managed +0xa, dynamic +0xb) released. The argument is the RW entry itself
// (the header is at +0x18), so the RW base fields (owner at +0xc) are read from it.
// 0x4d3d30
void Func_4d3d30(RwResEntry* res) {
    RwObject* owner = res->owner;
    if (owner && owner->type != 0xff) {
        for (unsigned i = 0; i < 2; i++) {
            if (!res->header.vertexStream[i].managed) {
                RpGeometry* geom = (RpGeometry*)owner;
                if (owner->type != 8) {
                    if (owner->type != 1)
                        break;
                    geom = ((RpAtomic*)owner)->geometry;
                }
                _rpD3D9RemoveDynamicGeometry(geom);
                break;
            }
        }
    }
    if (res->header.indexBuffer) {
        ReleaseIndexBuffer((IDirect3DIndexBuffer9*)res->header.indexBuffer);
        res->header.indexBuffer = 0;
    }
    if (res->header.vertexDeclaration) {
        RwD3D9DeleteVertexDeclaration(res->header.vertexDeclaration);
        res->header.vertexDeclaration = 0;
    }
    for (int i = 0; i < 2; i++) {
        RxD3D9VertexStream* s = &res->header.vertexStream[i];
        if (s->vertexBuffer) {
            if (!s->managed) {
                if (!s->offset && !s->field_f)
                    RwD3D9DynamicVertexBufferDestroy(s->vertexBuffer);
            } else
                RwD3D9DestroyVertexBuffer(s->stride, res->header.totalNumVertex * s->stride, s->vertexBuffer, s->offset);
            s->vertexBuffer = 0;
        }
        s->offset = 0;
        s->stride = 0;
        s->geometryFlags = 0;
        s->managed = 0;
        s->field_f = 0;
    }
}

// Plugin constructor: clears the COM pointer at +0x1c of the plugin data.
// 0x4d3e00
void* Func_4d3e00(void* obj, int, int) {
    RWPLUGINOFFSET(CRasterExt, obj, gRasterExtOffset)->field_1c = 0;
    return obj;
}

// Plugin destructor: releases it.
// 0x4d3e20
void* Func_4d3e20(void* obj, int, int) {
    CRasterExt* ext = RWPLUGINOFFSET(CRasterExt, obj, gRasterExtOffset);
    if (ext->field_1c) {
        ext->field_1c->Release();
        ext->field_1c = 0;
    }
    return obj;
}

// Registers the plugin (0x24 bytes, id 0x40c) and fills the table at 0xbc5ef0.
// 0x4d3e60
int Func_4d3e60() {
    gRasterExtOffset = RwRasterRegisterPlugin(0x24, 0x40c, Func_4d3e00, Func_4d3e20, 0);
    if (gRasterExtOffset < 0)
        return 0;
    memset(gFormatEntries, 0, 0x200);
    gFormatEntries[0x14].flags = 0x1800;
    gFormatEntries[0x15].flags = 0x5002001;
    gFormatEntries[0x16].flags = 0x6002000;
    gFormatEntries[0x17].flags = 0x2001000;
    gFormatEntries[0x18].flags = 0xa001000;
    gFormatEntries[0x19].flags = 0x1001001;
    gFormatEntries[0x1a].flags = 0x3001001;
    gFormatEntries[0x1b].flags = 0x800;
    gFormatEntries[0x1c].flags = 0x801;
    gFormatEntries[0x1d].flags = 0x1001;
    gFormatEntries[0x1e].flags = 0x1000;
    gFormatEntries[0x1f].flags = 0x2001;
    gFormatEntries[0x20].flags = 0x2001;
    gFormatEntries[0x21].flags = 0x2000;
    gFormatEntries[0x22].flags = 0x2000;
    gFormatEntries[0x23].flags = 0x2001;
    gFormatEntries[0x24].flags = 0x4001;
    gFormatEntries[0x28].flags = 0x1001;
    gFormatEntries[0x29].flags = 0x20000800;
    gFormatEntries[0x32].flags = 0x4000800;
    gFormatEntries[0x33].flags = 0x1001;
    gFormatEntries[0x34].flags = 0x801;
    gFormatEntries[0x3c].flags = 0x1000;
    gFormatEntries[0x3d].flags = 0x1000;
    gFormatEntries[0x3e].flags = 0x2000;
    gFormatEntries[0x3f].flags = 0x2000;
    gFormatEntries[0x40].flags = 0x2000;
    gFormatEntries[0x43].flags = 0x2001;
    gFormatEntries[0x46].flags = 0x7001000;
    gFormatEntries[0x47].flags = 0x9002000;
    gFormatEntries[0x49].flags = 0x7001000;
    gFormatEntries[0x4b].flags = 0x9002000;
    gFormatEntries[0x4d].flags = 0x9002000;
    gFormatEntries[0x4f].flags = 0x9002000;
    gFormatEntries[0x50].flags = 0x7001000;
    gFormatEntries[0x52].flags = 0x9002000;
    gFormatEntries[0x53].flags = 0x9002000;
    gFormatEntries[0x51].flags = 0x1000;
    gFormatEntries[0x6e].flags = 0x4000;
    gFormatEntries[0x6f].flags = 0x1000;
    gFormatEntries[0x70].flags = 0x2000;
    gFormatEntries[0x71].flags = 0x4001;
    gFormatEntries[0x72].flags = 0x2000;
    gFormatEntries[0x73].flags = 0x4000;
    gFormatEntries[0x74].flags = 0x8001;
    gFormatEntries[0x75].flags = 0x1000;
    return 1;
}

// Raster lock (RenderWare standard function: out pixels, raster, flags with the mip level in bits
// 8..15; 1 = write, 2 = read). Textures lock their surface level (or cube face); camera rasters go
// through a system-memory copy (GetRenderTargetData when reading). Sets pixels, stride and the
// level's size, remembering the full size.
// 0x4d41b0
int RasterLock(void** out, RwRaster* r, unsigned flags) {
    if (r->pixels)
        return 0;
    CRasterExt* ext = RWPLUGINOFFSET(CRasterExt, r, gRasterExtOffset);
    RwRaster* top = r;
    do
        top = top->parent;
    while (top != top->parent);
    unsigned char level = (unsigned char)(flags >> 8);
    int write = flags & 1;
    DWORD lockFlags = write ? D3DLOCK_NOSYSLOCK : D3DLOCK_NO_DIRTY_UPDATE | D3DLOCK_NOSYSLOCK | D3DLOCK_READONLY;
    CRasterExt* topExt = RWPLUGINOFFSET(CRasterExt, top, gRasterExtOffset);
    RECT rc;
    HRESULT hr;
    switch (r->type & 7) {
        case 0:
        case 4:
            if (topExt->cube & 0xf)
                hr = ((IDirect3DCubeTexture9*)topExt->texture)->GetCubeMapSurface((D3DCUBEMAP_FACES)(topExt->cube >> 4), level, &ext->lockedSurface);
            else
                hr = ((IDirect3DTexture9*)topExt->texture)->GetSurfaceLevel(level, &ext->lockedSurface);
            if (FAILED(hr))
                return 0;
            if (top == r)
                hr = ext->lockedSurface->LockRect(&ext->lockedRect, NULL, lockFlags);
            else {
                rc.left = r->offX;
                rc.top = r->offY;
                rc.right = r->offX + r->width;
                rc.bottom = r->offY + r->height;
                hr = ext->lockedSurface->LockRect(&ext->lockedRect, &rc, lockFlags);
            }
            if (FAILED(hr))
                return 0;
            if (flags & 2)
                r->privFlags |= 2;
            if (write)
                r->privFlags |= 4;
            break;
        case 2:
        case 5: {
            IDirect3DSurface9* surf;
            if ((r->type & 7) == 5) {
                if (topExt->cube & 0xf)
                    hr = ((IDirect3DCubeTexture9*)topExt->texture)->GetCubeMapSurface((D3DCUBEMAP_FACES)(topExt->cube >> 4), level, &surf);
                else
                    hr = ((IDirect3DTexture9*)topExt->texture)->GetSurfaceLevel(level, &surf);
                if (FAILED(hr))
                    return 0;
            } else
                surf = topExt->field_1c ? (IDirect3DSurface9*)topExt->texture : gBackBuffer;
            D3DSURFACE_DESC d;
            surf->GetDesc(&d);
            hr = gDevice->CreateOffscreenPlainSurface(d.Width, d.Height, d.Format, D3DPOOL_SYSTEMMEM, &ext->lockedSurface, NULL);
            if (SUCCEEDED(hr)) {
                if (flags & 2)
                    gDevice->GetRenderTargetData(surf, ext->lockedSurface);
                if (top == r)
                    hr = ext->lockedSurface->LockRect(&ext->lockedRect, NULL, lockFlags);
                else {
                    rc.left = r->offX;
                    rc.top = r->offY;
                    rc.right = r->offX + r->width;
                    rc.bottom = r->offY + r->height;
                    hr = ext->lockedSurface->LockRect(&ext->lockedRect, &rc, lockFlags);
                }
                if (SUCCEEDED(hr)) {
                    if (flags & 2)
                        r->privFlags |= 2;
                    if (write)
                        r->privFlags |= 4;
                } else
                    ext->lockedSurface->Release();
            }
            if ((r->type & 7) == 5)
                surf->Release();
            if (FAILED(hr))
                return 0;
            break;
        }
        default:
            return 0;
    }
    r->pixels = ext->lockedRect.pBits;
    r->origWidth = r->width;
    r->origHeight = r->height;
    r->width >>= level;
    r->height >>= level;
    if (!r->width)
        r->width = 1;
    if (!r->height)
        r->height = 1;
    r->stride = ext->lockedRect.Pitch;
    ext->lockedLevel = level;
    *out = r->pixels;
    return 1;
}


static RwRaster* TopRaster(RwRaster* r) {
    do
        r = r->parent;
    while (r != r->parent);
    return r;
}

// Raster unlock: textures unlock their surface (regenerating mipmaps after writing level 0 when the
// raster has the auto-mipmap format bit but no hardware auto mipmaps); camera rasters copy a
// written system-memory surface back (UpdateSurface).
// 0x4d4480
int RasterUnlock(void* unused, RwRaster* r, int flags) {
    if (!r->pixels)
        return 0;
    CRasterExt* ext = RWPLUGINOFFSET(CRasterExt, r, gRasterExtOffset);
    switch (r->type & 7) {
        case 0:
        case 4:
            ext->lockedSurface->UnlockRect();
            ext->lockedSurface->Release();
            r->width = r->origWidth;
            r->height = r->origHeight;
            r->stride = 0;
            r->pixels = 0;
            if ((r->privFlags & 4) && (r->format & 0x10) && ext->lockedLevel == 0 && !(ext->autoMip & 0xf)) {
                r->privFlags &= 0xf9;
                ext->lockedLevel = 0xff;
                RwTextureRasterGenerateMipmaps(TopRaster(r), 0);
                return 1;
            }
            r->privFlags &= 0xf9;
            return 1;
        case 2:
        case 5: {
            r->width = r->origWidth;
            r->height = r->origHeight;
            r->stride = 0;
            r->pixels = 0;
            ext->lockedSurface->UnlockRect();
            if (!(r->privFlags & 4)) {
                ext->lockedSurface->Release();
                r->privFlags &= 0xf9;
                return 1;
            }
            RwRaster* top = TopRaster(r);
            CRasterExt* topExt = RWPLUGINOFFSET(CRasterExt, top, gRasterExtOffset);
            IDirect3DSurface9* surf;
            HRESULT hr = S_OK;
            if ((r->type & 7) == 5) {
                if (topExt->cube & 0xf)
                    hr = ((IDirect3DCubeTexture9*)topExt->texture)->GetCubeMapSurface((D3DCUBEMAP_FACES)(topExt->cube >> 4), ext->lockedLevel, &surf);
                else
                    hr = ((IDirect3DTexture9*)topExt->texture)->GetSurfaceLevel(ext->lockedLevel, &surf);
            } else
                surf = topExt->field_1c ? (IDirect3DSurface9*)topExt->texture : gBackBuffer;
            if (SUCCEEDED(hr)) {
                if (top == r)
                    gDevice->UpdateSurface(ext->lockedSurface, NULL, surf, NULL);
                else {
                    RECT rc = {r->offX, r->offY, r->offX + r->width, r->offY + r->height};
                    POINT pt = {r->offX, r->offY};
                    gDevice->UpdateSurface(ext->lockedSurface, &rc, surf, &pt);
                }
                if ((r->type & 7) == 5)
                    surf->Release();
            }
            ext->lockedSurface->Release();
            r->privFlags &= 0xf9;
            if ((r->type & 7) == 5 && (r->format & 0x10) && ext->lockedLevel == 0) {
                ext->lockedLevel = 0xff;
                RwTextureRasterGenerateMipmaps(top, 0);
            }
            return 1;
        }
    }
    return 0;
}

static __forceinline IDirect3DSurface9* RasterSurface_4d4(RwRaster* top) { // the original has this inline (no call)
    CRasterExt* ext = RWPLUGINOFFSET(CRasterExt, top, gRasterExtOffset);
    IDirect3DSurface9* s;
    if (top->type == 2)
        return ext->field_1c ? (IDirect3DSurface9*)ext->texture : gBackBuffer;
    if (!(ext->cube & 0xf))
        ((IDirect3DTexture9*)ext->texture)->GetSurfaceLevel(0, &s);
    else
        ((IDirect3DCubeTexture9*)ext->texture)->GetCubeMapSurface((D3DCUBEMAP_FACES)(ext->cube >> 4), 0, &s);
    return s;
}
static RwRaster* TopRaster_4d4(RwRaster* r) {
    while (r->parent != r)
        r = r->parent;
    return r;
}
static void SetVertex_4d4(int i, float x, float y, float u, float v) {
    CQuadVertex* p = &gQuadVerts_bc5e80[i];
    p->x = x;
    p->y = y;
    p->z = 0.0f;
    p->rhw = 1.0f;
    p->colour = 0xffffffff;
    p->u = u;
    p->v = v;
}
// draws the source raster as a textured quad into the destination (the rect's size with scaled,
// else the source's), or StretchRect's it when the destination isn't a camera raster
// 0x4d4780
static void RasterRenderQuad_4d4780(RwRaster* src, RwRect* rect, int scaled, int alpha) {
    int target = 0;
    RwRaster* top = TopRaster_4d4(src);
    CRasterExt* ext = RWPLUGINOFFSET(CRasterExt, top, gRasterExtOffset);
    if (gDestRaster_bc60f4->type == 2 || !(target = RwD3D9SetRenderTarget(0, gDestRaster_bc60f4)))
        SetRenderTarget_82a760(0, gBackBuffer);
    SetDepthStencil_82a730(0);
    D3DVIEWPORT9 vp;
    vp.X = gDestRaster_bc60f4->offX;
    vp.Y = gDestRaster_bc60f4->offY;
    vp.Width = gDestRaster_bc60f4->width;
    vp.Height = gDestRaster_bc60f4->height;
    vp.MinZ = 0.0f;
    vp.MaxZ = 1.0f;
    gDevice->SetViewport(&vp);
    if (BeginScene_82cb50()) {
        int x1, y1;
        if (scaled) {
            x1 = rect->x + rect->w;
            y1 = rect->h + rect->y;
        } else {
            x1 = rect->x + src->width;
            y1 = rect->y + src->height;
        }
        float pw = (float)top->width, ph = (float)top->height;
        SetVertex_4d4(0, (float)rect->x, (float)rect->y, src->offX / (float)top->width, src->offY / (float)top->height);
        SetVertex_4d4(1, (float)rect->x, (float)y1, src->offX / (float)top->width, (src->offY + src->height) / (float)top->height);
        SetVertex_4d4(2, (float)x1, (float)rect->y, (src->offX + src->width) / (float)top->width, src->offY / (float)top->height);
        SetVertex_4d4(3, (float)x1, (float)y1, (src->offX + src->width) / (float)top->width, (src->offY + src->height) / (float)top->height);
        (void)pw;
        (void)ph;
        int s10, s11, s12, s14, s9, s3, s4, r7, r22;
        void* s1; // state 1 is the current texture raster
        GetSamplerState_832060(10, &s10);
        GetSamplerState_832060(0xb, &s11);
        GetSamplerState_832060(0xc, &s12);
        GetSamplerState_832060(0xe, &s14);
        GetSamplerState_832060(9, &s9);
        GetSamplerState_832060(3, &s3);
        GetSamplerState_832060(4, &s4);
        GetSamplerState_832060(1, &s1);
        RwD3D9GetRenderState(7, &r7);
        RwD3D9GetRenderState(0x16, &r22);
        RwD3D9SetTexture_832520(top, 0);
        if (!alpha || !ext->alpha)
            SetAlpha(0);
        else {
            SetAlpha(1);
            SetSrcBlend_832480(5);
            SetDestBlend_8324d0(6);
        }
        SetSamplerState_832c70(0xe, 0);
        SetSamplerState_832c70(9, (scaled != 0) + 1);
        SetSamplerState_832c70(2, 3);
        RwD3D9SetRenderState(7, 0);
        RwD3D9SetRenderState(0x16, 1);
        DrawPrimitiveUP_830350(4, gQuadVerts_bc5e80, 4);
        RwD3D9SetRenderState(7, r7);
        RwD3D9SetRenderState(0x16, r22);
        SetSamplerState_832c70(10, s10);
        SetSamplerState_832c70(0xb, s11);
        SetSamplerState_832c70(0xc, s12);
        SetSamplerState_832c70(0xe, s14);
        SetSamplerState_832c70(9, s9);
        RwD3D9SetTexture_832520(s1, 0);
        SetSamplerState_832c70(3, s3);
        SetSamplerState_832c70(4, s4);
    }
    if (gDestRaster_bc60f4->type == 2)
        return;
    if (!target) {
        IDirect3DSurface9* surf;
        IUnknown* tex = (IUnknown*)ext->texture;
        if (!(ext->cube & 0xf))
            ((IDirect3DTexture9*)tex)->GetSurfaceLevel(0, &surf);
        else
            ((IDirect3DCubeTexture9*)tex)->GetCubeMapSurface((D3DCUBEMAP_FACES)(ext->cube >> 4), 0, &surf);
        RECT d = {gDestRaster_bc60f4->offX, gDestRaster_bc60f4->offY,
                  gDestRaster_bc60f4->width + gDestRaster_bc60f4->offX, gDestRaster_bc60f4->height + gDestRaster_bc60f4->offY};
        RECT s = {src->offX, src->offY, src->width + src->offX, src->height + src->offY};
        D3DTEXTUREFILTERTYPE f = D3DTEXF_NONE;
        if (!scaled) {
            if (gStretchRectCaps & 0x1000100)
                f = D3DTEXF_POINT;
        } else if (gStretchRectCaps & 0x2000200)
            f = D3DTEXF_LINEAR;
        gDevice->StretchRect(gBackBuffer, &d, surf, &s, f);
        surf->Release();
        return;
    }
    SetRenderTarget_82a760(0, gBackBuffer);
    SetDepthStencil_82a730(gDefaultDepthSurface);
}

// copies the source raster to the destination 0xbc60f4 with the D3D device: StretchRect between
// render targets (types 2 / 5), else UpdateSurface / UpdateTexture
// 0x4d4c50
static bool RasterCopy_4d4c50(RwRaster* src, RwRect* rect, int scaled) {
    RwRaster* st = TopRaster_4d4(src);
    IDirect3DSurface9* ss = RasterSurface_4d4(st);
    RwRaster* dt = TopRaster_4d4(gDestRaster_bc60f4);
    IDirect3DSurface9* ds = RasterSurface_4d4(dt);
    RECT sr = {src->offX, src->offY, src->width + src->offX, src->height + src->offY};
    RECT dr;
    dr.left = gDestRaster_bc60f4->offX + rect->x;
    dr.top = gDestRaster_bc60f4->offY + rect->y;
    if (!scaled) {
        dr.right = src->width + dr.left;
        dr.bottom = src->height + dr.top;
    } else {
        dr.right = rect->w + dr.left;
        dr.bottom = rect->h + dr.top;
    }
    HRESULT hr;
    POINT pt = {sr.left, sr.top};
    if (dt->type == 2 || dt->type == 5) {
        if (st->type == 2 || st->type == 5) {
            D3DTEXTUREFILTERTYPE f = D3DTEXF_NONE;
            if (!scaled) {
                if (gStretchRectCaps & 0x1000100)
                    f = D3DTEXF_POINT;
            } else if (gStretchRectCaps & 0x2000200)
                f = D3DTEXF_LINEAR;
            hr = gDevice->StretchRect(ss, &sr, ds, &dr, f);
        } else {
            pt.x = sr.left;
            pt.y = sr.top;
            hr = gDevice->UpdateSurface(ss, &sr, ds, &pt);
        }
    } else if (st->type == 2 || st->type == 5)
        hr = gDevice->UpdateTexture((IDirect3DBaseTexture9*)ss, (IDirect3DBaseTexture9*)ds);
    else {
        pt.x = sr.left;
        pt.y = sr.top;
        hr = gDevice->UpdateSurface(ss, &sr, ds, &pt);
    }
    if (dt->type != 2)
        ds->Release();
    if (st->type != 2)
        ss->Release();
    return hr >= 0;
}

// raster render: by destination type (0, 4: copy for source types 0, 2, 4, 5; 2, 5: quad for
// source types 0, 4, 5, copy for 2) - source type 1 fails, 3 is a no-op
// 0x4d4ee0
static int RasterRender_4d4ee0(int scaled, RwRaster* src, RwRect* rect, int alpha) {
    int result = 1;
    if (!src)
        return 0;
    switch (gDestRaster_bc60f4->type) {
        case 0:
        case 4:
            switch (src->type) {
                case 0:
                case 2:
                case 4:
                case 5:
                    result = RasterCopy_4d4c50(src, rect, scaled);
                    break;
                case 1:
                    return 0;
            }
            return result;
        case 2:
        case 5:
            switch (src->type) {
                case 0:
                case 4:
                case 5:
                    RasterRenderQuad_4d4780(src, rect, scaled, alpha);
                    return result;
                case 1:
                    return 0;
                case 2:
                    result = RasterCopy_4d4c50(src, rect, scaled);
                    break;
            }
            return result;
    }
    return 0;
}

// 0x4d4fa0
int RasterRender_4d4fa0(RwRaster* src, RwRect* rect) { return RasterRender_4d4ee0(0, src, rect, 1); }

// 0x4d4fc0
int RasterRenderFast_4d4fc0(RwRaster* src, RwRect* rect) { return RasterRender_4d4ee0(0, src, rect, 0); }

// 0x4d4fe0
int RasterRenderScaled_4d4fe0(RwRaster* src, RwRect* rect) { return RasterRender_4d4ee0(1, src, rect, 1); }

// 0x4d5540
int Func_4d5540(int a0, RwRaster* a1) {
    gDestRaster_bc60f4 = a1;
    return 1;
}

// Keeps the raster in the list of rasters (re-created on device reset).
// 0x4d5560
void AddRasterToList(RwRaster* r) {
    CListNode* n = (CListNode*)RWALLOC(gRasterNodeList);
    CListNode* first = gRasterList;
    n->raster = r;
    n->next = first;
    gRasterList = n;
}

// Drops the raster from the list. Static: the original passes the raster in esi (compiler-chosen register).
// 0x4d55a0
static void RemoveRasterFromList(RwRaster* r) {
    CListNode* prev = 0;
    CListNode* n = gRasterList;
    while (n) {
        if (n->raster == r)
            break;
        prev = n;
        n = n->next;
    }
    if (n) {
        if (prev)
            prev->next = n->next;
        else if (gRasterList == n)
            gRasterList = n->next;
        gRwEngineInstance->memoryFree(gRasterNodeList, n);
    }
}

// Creates the free list of the raster list nodes; non-zero when it exists. Ghidra has no function start here.
// 0x4d55f0
int CreateRasterNodeList_4d55f0() {
    gRasterNodeList = RwFreeListCreate(8, 127, 4, 0x30411);
    return gRasterNodeList != 0;
}

// Device lost: releases the D3D resources of the listed top-level rasters that live in
// D3DPOOL_DEFAULT (depth textures, camera textures, z buffers other than the device's own, and
// camera rasters' +0x1c object).

// 0x4d5620
void FreeRasterList_4d5620() {
    while (gRasterList) {
        CListNode* next = gRasterList->next;
        gRwEngineInstance->memoryFree(gRasterNodeList, gRasterList);
        gRasterList = next;
    }
    if (gRasterNodeList) {
        RwFreeListDestroy(gRasterNodeList);
        gRasterNodeList = 0;
    }
}

// 0x4d5680
void ReleaseDefaultPoolRasters() {
    for (CListNode* n = gRasterList; n;) {
        RwRaster* r = n->raster;
        CRasterExt* ext = RWPLUGINOFFSET(CRasterExt, r, gRasterExtOffset);
        CListNode* next = n->next;
        if (r->parent == r) {
            switch (r->type) {
                case 0:
                case 4:
                    if (ext->texture && ext->d3dFormat >= 0x46 && ext->d3dFormat <= 0x50) {
                        ((IUnknown*)ext->texture)->Release();
                        ext->texture = 0;
                    }
                    break;
                case 5:
                    if (ext->texture) {
                        ((IUnknown*)ext->texture)->Release();
                        ext->texture = 0;
                    }
                    break;
                case 1:
                    if (ext->texture && ext->texture != gDefaultDepthSurface) {
                        ((IUnknown*)ext->texture)->Release();
                        ext->texture = 0;
                    }
                    break;
                case 2:
                    if (ext->field_1c)
                        ext->field_1c->Release();
                    break;
            }
        }
        n = next;
    }
}

// Returns a palette id to the free stack (grown by 0x200).
// 0x4d5770
void FreePaletteId(unsigned short id) {
    if (gFreeIdCount >= gFreeIdCapacity) {
        gFreeIdCapacity += 0x200;
        if (!gFreeIds)
            gFreeIds = (unsigned short*)gRwEngineInstance->memoryFuncs.rwmalloc(gFreeIdCapacity * 2, 0x1030411);
        else
            gFreeIds = (unsigned short*)gRwEngineInstance->memoryFuncs.rwrealloc(gFreeIds, gFreeIdCapacity * 2, 0x1030411);
    }
    gFreeIds[gFreeIdCount++] = id;
}

static void SetAutoMip(CRasterExt* ext) { ext->autoMip = (ext->autoMip & 0xf1) | 1; }

// Texture / normal raster: managed texture (palettised: P8 with a palette block), cube texture, or
// a depth texture.
// 0x4d5800
int CreateTextureRaster(RwRaster* r, CRasterExt* ext) {
    unsigned fmt = r->format << 8;
    if (!(fmt & 0x6000))
        ext->d3dFormat = gFormatTable[(fmt >> 8) & 0xf].fmt;
    else {
        if ((fmt & 0xf00) != 0x600 && (fmt & 0xf00) != 0x500)
            return 0;
        if (!gPaletteFreeList)
            gPaletteFreeList = RwFreeListCreate(0x404, 0x40, 4, 0x30411);
        ext->palette = (CRasterPalette*)RWALLOC(gPaletteFreeList);
        if (ext->palette) {
            unsigned id;
            if (gFreeIdCount)
                id = gFreeIds[--gFreeIdCount];
            else
                id = gNextPaletteId++;
            ext->palette->id = id;
        }
        ext->d3dFormat = D3DFMT_P8;
    }
    ext->alpha = gFormatTable[(fmt >> 8) & 0xf].alpha;
    Func_8335c0(&r->width, &r->height, r->type | fmt);
    int levels = !(fmt >> 15) & 1;
    HRESULT hr;
    if (ext->cube & 0xf)
        hr = gDevice->CreateCubeTexture(r->width, levels, (ext->autoMip & 0xf) ? D3DUSAGE_AUTOGENMIPMAP : 0,
                                        ext->d3dFormat, D3DPOOL_MANAGED, (IDirect3DCubeTexture9**)&ext->texture, NULL);
    else if (ext->d3dFormat >= 0x46 && ext->d3dFormat <= 0x50) {
        hr = gDevice->CreateTexture(r->width, r->height, 1, D3DUSAGE_DEPTHSTENCIL, ext->d3dFormat, D3DPOOL_DEFAULT,
                                    (IDirect3DTexture9**)&ext->texture, NULL);
        if (SUCCEEDED(hr))
            AddRasterToList(r);
    } else
        hr = CreatePooledTexture(r->width, r->height, levels, ext->d3dFormat, &ext->texture);
    if (FAILED(hr)) {
        if (ext->d3dFormat == D3DFMT_P8 && ext->palette) {
            FreePaletteId((unsigned short)ext->palette->id);
            gRwEngineInstance->memoryFree(gPaletteFreeList, ext->palette);
            ext->palette = 0;
        }
        return 0;
    }
    if (ext->palette)
        AddRasterToList(r);
    return 1;
}

// Camera texture: render-target texture (retried in the display format).
// 0x4d5a10
int CreateCameraTextureRaster(RwRaster* r, CRasterExt* ext) {
    unsigned fmt = r->format << 8;
    if (fmt & 0x6000)
        return 0;
    ext->d3dFormat = gFormatTable[(fmt >> 8) & 0xf].fmt;
    ext->alpha = gFormatTable[(fmt >> 8) & 0xf].alpha;
    Func_8335c0(&r->width, &r->height, r->type | fmt);
    gDevice->EvictManagedResources();
    int levels = !(fmt >> 15) & 1;
    DWORD mip = (ext->autoMip & 0xf) ? D3DUSAGE_AUTOGENMIPMAP : 0;
    HRESULT hr;
    if (ext->cube & 0xf)
        hr = gDevice->CreateCubeTexture(r->width, levels, mip | D3DUSAGE_RENDERTARGET, ext->d3dFormat, D3DPOOL_DEFAULT,
                                        (IDirect3DCubeTexture9**)&ext->texture, NULL);
    else
        hr = gDevice->CreateTexture(r->width, r->height, levels, mip | D3DUSAGE_RENDERTARGET, ext->d3dFormat,
                                    D3DPOOL_DEFAULT, (IDirect3DTexture9**)&ext->texture, NULL);
    if (hr == D3DERR_OUTOFVIDEOMEMORY)
        return 0;
    if (SUCCEEDED(hr))
        return 1;
    if (ext->cube & 0xf) // sic: the retry drops D3DUSAGE_RENDERTARGET
        hr = gDevice->CreateCubeTexture(r->width, levels, mip, gPresentParams.BackBufferFormat, D3DPOOL_DEFAULT,
                                        (IDirect3DCubeTexture9**)&ext->texture, NULL);
    else
        hr = gDevice->CreateTexture(r->width, r->height, levels, mip, gPresentParams.BackBufferFormat, D3DPOOL_DEFAULT,
                                    (IDirect3DTexture9**)&ext->texture, NULL);
    if (FAILED(hr))
        return 0;
    r->format = gFormatEntries[gPresentParams.BackBufferFormat].b[3];
    r->depth = gDisplayDepth;
    return 1;
}

// Raster destroy: unbinds it, then frees its D3D resources by type (sub-rasters own nothing).
// 0x4d5b90
int DestroyRaster_4d5b90(void* unused, RwRaster* r) {
    CRasterExt* ext = RWPLUGINOFFSET(CRasterExt, r, gRasterExtOffset);
    for (unsigned i = 0; i < 8; i++)
        if (RwD3D9GetStoredTexture_8326a0(i) == r)
            RwD3D9SetTexture_832520(0, i);
    if (r->parent != r) {
        if (r->type == 2)
            RemoveRasterFromList(r);
        return 1;
    }
    switch (r->type) {
        case 0:
        case 4:
            if (r->flags & 0x80)
                return 1;
            if (ext->palette) {
                RemoveRasterFromList(r);
                FreePaletteId((unsigned short)ext->palette->id);
                gRwEngineInstance->memoryFree(gPaletteFreeList, ext->palette);
                ext->palette = 0;
            } else if (ext->d3dFormat >= 0x46 && ext->d3dFormat <= 0x50)
                RemoveRasterFromList(r);
            if (r->type == 4) {
                if (ext->texture)
                    ReleasePooledTexture_764df0((IDirect3DTexture9*)ext->texture);
                return 1;
            }
            break;
        case 1:
            if (r->flags & 0x80)
                return 1;
            RemoveRasterFromList(r);
            if (ext->texture == gDefaultDepthSurface)
                return 1;
            break;
        case 2:
            RemoveRasterFromList(r);
            return 1;
        case 5:
            if (r->flags & 0x80)
                return 1;
            RemoveRasterFromList(r);
            break;
        default:
            return 0;
    }
    if (ext->texture)
        ((IUnknown*)ext->texture)->Release();
    return 1;
}

// 0x4d5de0
int Func_4d5de0(CRwPluginData* p0, int a1) {
    p0->field_0 = a1;
    return 1;
}

// 0x4d5e00
int Func_4d5e00(CRwPluginDataCopy* p0, CRwPluginDataCopy* p1) {
    p0->field_18 = p1->field_18;
    p0->field_14 = p1->field_14;
    p0->field_20 = p1->field_20;
    p0->field_23 = p1->field_23;
    p0->field_4 = 0;
    return 1;
}

// Depth-stencil surface format usable with the adapter format.
// 0x4d5e30
int CheckDepthSurfaceFormat(D3DFORMAT f) {
    D3DFORMAT adapter = gAdapterFormat;
    HRESULT hr = gD3D->CheckDeviceFormat(gAdapter, gDeviceType, adapter, D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_SURFACE, f);
    if (SUCCEEDED(hr))
        hr = gD3D->CheckDepthStencilMatch(gAdapter, gDeviceType, adapter, adapter, f);
    return SUCCEEDED(hr);
}

// 0x4d5e90
int CheckTextureFormat(D3DFORMAT f) {
    D3DFORMAT adapter = gAdapterFormat;
    HRESULT result = gD3D->CheckDeviceFormat(gAdapter, gDeviceType, adapter, 0, D3DRTYPE_TEXTURE, f);
    return SUCCEEDED(result);
}

// 0x4d5ed0
int CheckRenderTargetFormat(D3DFORMAT f) {
    HRESULT hr = gD3D->CheckDeviceFormat(gAdapter, gDeviceType, gAdapterFormat, D3DUSAGE_RENDERTARGET, D3DRTYPE_TEXTURE, f);
    if (SUCCEEDED(hr))
        hr = gD3D->CheckDepthStencilMatch(gAdapter, gDeviceType, gAdapterFormat, f, gPresentParams.AutoDepthStencilFormat);
    return SUCCEEDED(hr);
}

// 0x4d5f40
int CheckDepthTextureFormat(D3DFORMAT f) {
    D3DFORMAT adapter = gAdapterFormat;
    HRESULT hr = gD3D->CheckDeviceFormat(gAdapter, gDeviceType, adapter, D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_TEXTURE, f);
    if (SUCCEEDED(hr))
        hr = gD3D->CheckDepthStencilMatch(gAdapter, gDeviceType, adapter, adapter, f);
    return SUCCEEDED(hr);
}

// 0x4d6050
int CheckAutoMipFormat(D3DFORMAT f) {
    if (gCaps2 & D3DCAPS2_CANAUTOGENMIPMAP) {
        D3DFORMAT adapter = gAdapterFormat;
        return gD3D->CheckDeviceFormat(gAdapter, gDeviceType, adapter, D3DUSAGE_AUTOGENMIPMAP, D3DRTYPE_TEXTURE, f) == D3D_OK;
    }
    return 0;
}

// 0x4d60a0
int CheckAutoMipRenderTargetFormat(D3DFORMAT f) {
    if (gCaps2 & D3DCAPS2_CANAUTOGENMIPMAP) {
        D3DFORMAT adapter = gAdapterFormat;
        return gD3D->CheckDeviceFormat(gAdapter, gDeviceType, adapter, D3DUSAGE_AUTOGENMIPMAP | D3DUSAGE_RENDERTARGET,
                                   D3DRTYPE_TEXTURE, f) == D3D_OK;
    }
    return 0;
}

// 0x4d60f0
int CheckAutoMipCubeFormat(D3DFORMAT f) {
    if (gCaps2 & D3DCAPS2_CANAUTOGENMIPMAP) {
        D3DFORMAT adapter = gAdapterFormat;
        return gD3D->CheckDeviceFormat(gAdapter, gDeviceType, adapter, D3DUSAGE_AUTOGENMIPMAP, D3DRTYPE_CUBETEXTURE, f) == D3D_OK;
    }
    return 0;
}

// 0x4d6220
void Func_4d6220() { gRasterNodeList = RwFreeListCreate(8, 127, 4, 0x30411); }

// Picks the raster format and depth for the type (default formats when none is asked for); 0 if
// the device can't do it.
// 0x4d6240
void FreeRasterTracking_4d6240() {
    FreeRasterList_4d5620();
    gFreeIdCount = 0;
    gFreeIdCapacity = 0;
    gNextPaletteId = 0;
    if (gFreeIds) {
        gRwEngineInstance->memoryFuncs.rwfree(gFreeIds);
        gFreeIds = 0;
    }
    if (gPaletteFreeList) {
        RwFreeListDestroy(gPaletteFreeList);
        gPaletteFreeList = 0;
    }
}

// 0x4d66b0
int SelectRasterFormat(RwRaster* r, unsigned flags) {
    unsigned fmt = flags & 0xff00;
    r->type = flags & 7;
    r->flags = flags & 0xf8;
    switch (r->type) {
        case 0:
        case 4: {
            unsigned sel = fmt & 0xf00;
            if (!sel) {
                if (fmt & 0x2000) {
                    if (!CheckTextureFormat(D3DFMT_P8))
                        return 0;
                    fmt |= (gTextureCapsByte & 0x80) ? 0x500 : 0x600;
                    r->depth = 8;
                } else if (gDisplayDepth > 16 && CheckTextureFormat(D3DFMT_A8R8G8B8)) {
                    fmt |= 0x500;
                    r->depth = 32;
                } else if (CheckTextureFormat(D3DFMT_A4R4G4B4)) {
                    fmt |= 0x300;
                    r->depth = 16;
                } else {
                    fmt |= 0x100;
                    r->depth = 16;
                }
            } else {
                if (fmt & 0x4000)
                    return 0;
                if (fmt & 0x2000) {
                    if (!CheckTextureFormat(D3DFMT_P8))
                        return 0;
                    if (sel != 0x600 && !(sel == 0x500 && (gTextureCapsByte & 0x80)))
                        return 0;
                    r->depth = 8;
                } else {
                    const CFormatInfo* fi = &gFormatTable[(fmt >> 8) & 0xf];
                    if ((unsigned)(fi->fmt - 0x46) <= 0xa) {
                        if (!CheckDepthTextureFormat(fi->fmt))
                            return 0;
                    } else if (!CheckTextureFormat(fi->fmt))
                        return 0;
                    r->depth = fi->depth;
                }
            }
            if (!(fmt & 0x2000) && (flags & 0x9000) == 0x9000 && CheckAutoMipFormat(gFormatTable[(fmt >> 8) & 0xf].fmt))
                SetAutoMip(RWPLUGINOFFSET(CRasterExt, r, gRasterExtOffset));
            r->format = (unsigned char)(fmt >> 8);
            return 1;
        }
        case 5:
            if (!(fmt & 0xf00)) {
                if (gDisplayDepth != 16 && CheckRenderTargetFormat(D3DFMT_X8R8G8B8)) {
                    fmt |= 0x600;
                    r->depth = 32;
                } else {
                    fmt |= 0x200;
                    r->depth = 16;
                }
            } else {
                const CFormatInfo* fi = &gFormatTable[(fmt >> 8) & 0xf];
                int depth = fi->depth;
                if (!CheckRenderTargetFormat(fi->fmt))
                    return 0;
                r->depth = depth;
            }
            if ((flags & 0x9000) == 0x9000 && CheckAutoMipRenderTargetFormat(gFormatTable[(fmt >> 8) & 0xf].fmt))
                SetAutoMip(RWPLUGINOFFSET(CRasterExt, r, gRasterExtOffset));
            r->format = (unsigned char)(fmt >> 8);
            return 1;
        case 2: {
            unsigned disp = gFormatEntries[gPresentParams.BackBufferFormat].display.format;
            if (!(fmt & 0xf00))
                fmt = disp;
            else if (disp != fmt)
                return 0;
            r->depth = gDisplayDepth;
            r->format = (unsigned char)(fmt >> 8);
            return 1;
        }
        case 1: {
            unsigned sel = fmt & 0xf00;
            if (!sel) {
                if (gZBufferDepth == 16) {
                    fmt = 0x700;
                    r->depth = 16;
                } else if (gZBufferDepth == 32) {
                    fmt = 0x900;
                    r->depth = 32;
                }
            } else if (sel == 0x700 && gZBufferDepth == 16)
                r->depth = 16;
            else if (sel == 0x900 && gZBufferDepth == 32)
                r->depth = 32;
            else
                return 0;
            r->format = (unsigned char)(fmt >> 8);
            return 1;
        }
    }
    return 0;
}

// After a device reset: re-creates what 0x4d5680 released (depth textures, camera textures with a
// display-format fallback, z buffers, extra swap chains), re-sets palettes and rescales camera
// rasters to the new back buffer. 0 if anything failed.
// 0x4d6a60
int RestoreDefaultPoolRasters() {
    int ok = 1;
    HRESULT hr = 0;
    for (CListNode* n = gRasterList; n;) {
        RwRaster* r = n->raster;
        CRasterExt* ext = RWPLUGINOFFSET(CRasterExt, r, gRasterExtOffset);
        CListNode* next = n->next;
        if (r->parent != r) {
            n = next;
            continue;
        }
        unsigned fmt = r->format << 8;
        unsigned char* info = gFormatEntries[gPresentParams.BackBufferFormat].b;
        switch (r->type) {
            case 0:
            case 4:
                if (!(fmt & 0x6000)) {
                    if (ext->d3dFormat >= 0x46 && ext->d3dFormat <= 0x50)
                        hr = gDevice->CreateTexture(r->width, r->height, 1, D3DUSAGE_DEPTHSTENCIL, ext->d3dFormat, D3DPOOL_DEFAULT,
                                                    (IDirect3DTexture9**)&ext->texture, NULL);
                } else if (ext->palette)
                    hr = gDevice->SetPaletteEntries(ext->palette->id, ext->palette->entries);
                break;
            case 5: {
                if (ext->texture)
                    break;
                int levels = !(fmt >> 15) & 1;
                DWORD mip = (ext->autoMip & 0xf) ? D3DUSAGE_AUTOGENMIPMAP : 0;
                if (ext->cube & 0xf)
                    hr = gDevice->CreateCubeTexture(r->width, levels, mip | D3DUSAGE_RENDERTARGET, ext->d3dFormat, D3DPOOL_DEFAULT,
                                                    (IDirect3DCubeTexture9**)&ext->texture, NULL);
                else
                    hr = gDevice->CreateTexture(r->width, r->height, levels, mip | D3DUSAGE_RENDERTARGET, ext->d3dFormat,
                                                D3DPOOL_DEFAULT, (IDirect3DTexture9**)&ext->texture, NULL);
                if (SUCCEEDED(hr)) {
                    n = next;
                    continue;
                }
                if (hr == D3DERR_OUTOFVIDEOMEMORY)
                    break;
                if (ext->cube & 0xf)
                    hr = gDevice->CreateCubeTexture(r->width, levels, mip, gPresentParams.BackBufferFormat, D3DPOOL_DEFAULT,
                                                    (IDirect3DCubeTexture9**)&ext->texture, NULL);
                else
                    hr = gDevice->CreateTexture(r->width, r->height, levels, mip, gPresentParams.BackBufferFormat, D3DPOOL_DEFAULT,
                                                (IDirect3DTexture9**)&ext->texture, NULL);
                r->format = info[3];
                r->depth = info[1];
                ext->d3dFormat = gPresentParams.BackBufferFormat;
                ext->alpha = info[0];
                break;
            }
            case 1:
                if (!ext->texture) {
                    if (gZBufferDepth == 16)
                        ext->d3dFormat = CheckDepthSurfaceFormat(D3DFMT_D15S1) ? D3DFMT_D15S1 : D3DFMT_D16;
                    else if (gZBufferDepth == 32) {
                        if (CheckDepthSurfaceFormat(D3DFMT_D24S8))
                            ext->d3dFormat = D3DFMT_D24S8;
                        else if (CheckDepthSurfaceFormat(D3DFMT_D24X4S4))
                            ext->d3dFormat = D3DFMT_D24X4S4;
                        else
                            ext->d3dFormat = CheckDepthSurfaceFormat(D3DFMT_D32) ? D3DFMT_D32 : D3DFMT_D24X8;
                    }
                    int h = r->height >= 1 ? r->height : 1;
                    int w = r->width >= 1 ? r->width : 1;
                    hr = gDevice->CreateDepthStencilSurface(w, h, ext->d3dFormat, gPresentParams.MultiSampleType, gPresentParams.MultiSampleQuality, FALSE,
                                                            (IDirect3DSurface9**)&ext->texture, NULL);
                } else {
                    RECT rc;
                    GetClientRect(gDeviceWindow, &rc);
                    r->width = rc.right;
                    r->height = rc.bottom;
                    ext->texture = gDefaultDepthSurface;
                    ext->d3dFormat = gPresentParams.AutoDepthStencilFormat;
                }
                break;
            case 2:
                if (ext->field_1c) {
                    D3DPRESENT_PARAMETERS pp = gPresentParams;
                    HWND wnd = ext->field_20;
                    pp.hDeviceWindow = wnd;
                    RECT rc;
                    GetClientRect(wnd, &rc);
                    pp.BackBufferWidth = rc.right == 0; // 0 = the window's size
                    pp.BackBufferHeight = rc.bottom == 0;
                    ext->field_1c = 0;
                    pp.EnableAutoDepthStencil = FALSE;
                    hr = gDevice->CreateAdditionalSwapChain(&pp, (IDirect3DSwapChain9**)&ext->field_1c);
                    if (hr == D3D_OK) {
                        hr = ((IDirect3DSwapChain9*)ext->field_1c)->GetBackBuffer(0, D3DBACKBUFFER_TYPE_MONO, (IDirect3DSurface9**)&ext->texture);
                        ((IUnknown*)ext->texture)->Release();
                        ext->d3dFormat = pp.BackBufferFormat;
                    }
                } else {
                    if (gRasterRefWidth && (UINT)r->width != gPresentParams.BackBufferWidth)
                        r->width = (UINT)r->width * gPresentParams.BackBufferWidth / gRasterRefWidth;
                    if (gRasterRefHeight && (UINT)r->height != gPresentParams.BackBufferHeight)
                        r->height = (UINT)r->height * gPresentParams.BackBufferHeight / gRasterRefHeight;
                    r->depth = info[1];
                    r->format = info[3];
                    ext->d3dFormat = gPresentParams.BackBufferFormat;
                    ext->alpha = info[0];
                }
                break;
        }
        if (hr < 0)
            ok = 0;
        n = next;
    }
    return ok;
}

// Z buffer: the device's own depth surface when the size is the window's, else a new one
// (D15S1/D16 for 16 bit, D24S8/D24X4S4/D32/D24X8 for 32 bit).
// 0x4d6e80
int CreateZBufferRaster(RwRaster* r, CRasterExt* ext) {
    if (gZBufferDepth == 16) {
        if (SUCCEEDED(gD3D->CheckDeviceFormat(gAdapter, gDeviceType, gAdapterFormat, D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_SURFACE, D3DFMT_D15S1)) && SUCCEEDED(gD3D->CheckDepthStencilMatch(gAdapter, gDeviceType, gAdapterFormat, gAdapterFormat, D3DFMT_D15S1)))
            ext->d3dFormat = D3DFMT_D15S1;
        else
            ext->d3dFormat = D3DFMT_D16;
    } else if (gZBufferDepth == 32) {
        if (CheckDepthSurfaceFormat(D3DFMT_D24S8))
            ext->d3dFormat = D3DFMT_D24S8;
        else if (CheckDepthSurfaceFormat(D3DFMT_D24X4S4))
            ext->d3dFormat = D3DFMT_D24X4S4;
        else
            ext->d3dFormat = CheckDepthSurfaceFormat(D3DFMT_D32) ? D3DFMT_D32 : D3DFMT_D24X8;
    }
    ext->alpha = 0;
    RECT rc;
    GetClientRect(gDeviceWindow, &rc);
    if (rc.right == r->width && rc.bottom == r->height) {
        ext->texture = gDefaultDepthSurface;
        return 1;
    }
    gDevice->EvictManagedResources();
    HRESULT hr = gDevice->CreateDepthStencilSurface(r->width, r->height, ext->d3dFormat, gPresentParams.MultiSampleType, gPresentParams.MultiSampleQuality,
                                                    FALSE, (IDirect3DSurface9**)&ext->texture, NULL);
    if (hr == D3DERR_OUTOFVIDEOMEMORY)
        return 0;
    return SUCCEEDED(hr);
}

// Raster create (RenderWare standard-function signature: unused, raster, flags).
// 0x4d6fd0
int RasterCreate(void* unused, RwRaster* r, unsigned flags) {
    CRasterExt* ext = RWPLUGINOFFSET(CRasterExt, r, gRasterExtOffset);
    r->type = flags & 7;
    r->pixels = 0;
    r->palette = 0;
    r->flags = flags & 0xf8;
    ext->texture = 0;
    ext->palette = 0;
    ext->alpha = 0;
    ext->cube = 0;
    ext->autoMip = 0;
    ext->lockedLevel = 0xff;
    ext->lockedSurface = 0;
    ext->d3dFormat = (D3DFORMAT)0;
    if (!SelectRasterFormat(r, flags))
        return 0;
    if (!r->width || !r->height) {
        r->flags = 0x80;
        r->stride = 0;
        if (!r->depth)
            r->depth = 16;
        if (r->type == 2)
            AddRasterToList(r);
        return 1;
    }
    switch (r->type) {
        case 0:
        case 4:
            if (!(r->flags & 0x80) && !CreateTextureRaster(r, ext))
                return 0;
            return 1;
        case 5:
            if (r->flags & 0x80)
                return 1;
            if (!CreateCameraTextureRaster(r, ext))
                return 0;
            break;
        case 1:
            if (r->flags & 0x80)
                return 1;
            if (!CreateZBufferRaster(r, ext))
                return 0;
            break;
        case 2: {
            RECT rc;
            GetClientRect(gDeviceWindow, &rc);
            if (!(r->flags & 0x80) && (rc.right < r->width || rc.bottom < r->height))
                return 0;
            switch (gPresentParams.BackBufferFormat) {
                case D3DFMT_A8R8G8B8:
                case D3DFMT_X8R8G8B8:
                case D3DFMT_A2R10G10B10: r->depth = 32; break;
                case D3DFMT_R5G6B5:
                case D3DFMT_X1R5G5B5:
                case D3DFMT_A1R5G5B5: r->depth = 16; break;
                default: r->depth = 0; break;
            }
            r->flags = 0x80;
            r->stride = 0;
            r->pixels = 0;
            r->origWidth = r->width;
            r->origHeight = r->height;
            ext->d3dFormat = gPresentParams.BackBufferFormat;
            break;
        }
        default:
            return 1;
    }
    AddRasterToList(r);
    return 1;
}

// Reads one native texture: headers, raster (compressed / cube / plain / by D3D format), palette,
// every face and level, then the texture with its filter mode and names. 0 on any mismatch.
// 0x4d7960
int NativeTextureRead(void* stream, RwTexture** out, int length) {
    unsigned size, version;
    CNativeTexHeader1 h1;
    CNativeTexHeader2 h2;
    RwRaster* r;
    CRasterExt* ext;
    unsigned levels;
    if (!RwStreamFindChunk((RwStream *)stream, 1, &size, &version) || version - 0x34000 > 0x2003)
        return 0;
    if (RwStreamRead((RwStream *)stream, &h1, 0x48) != 0x48 || h1.platform != 9)
        return 0;
    if (RwStreamRead((RwStream *)stream, &h2, 0x10) != 0x10)
        return 0;
    if (h2.flags & 8) {
        D3DFORMAT f = h2.d3dFormat;
        if (!CheckTextureFormat(f))
            return 0;
        r = RwRasterCreate(h2.width, h2.height, h2.depth, h2.rasterType | 0x80 | h2.rasterFormat);
        if (!r)
            return 0;
        ext = RWPLUGINOFFSET(CRasterExt, r, gRasterExtOffset);
        levels = (r->format & 0x80) ? h2.numLevels : 1;
        if (h2.flags & 2) {
            if (!(gCubeTextureCaps & 0x30000) && levels > 1)
                goto fail;
            ext->cube = (ext->cube & 0xf1) | 1;
            if ((h2.rasterFormat & 0x9000) == 0x9000 && CheckAutoMipCubeFormat(f))
                SetAutoMip(ext);
            if (FAILED(gDevice->CreateCubeTexture(r->width, levels, (ext->autoMip & 0xf) ? D3DUSAGE_AUTOGENMIPMAP : 0, f,
                                                  D3DPOOL_MANAGED, (IDirect3DCubeTexture9**)&ext->texture, NULL)))
                goto fail;
            r->flags &= 0x7f;
            ext->alpha = h2.flags & 1;
            ext->cube = (ext->cube & 0xf1) | 1;
        } else {
            if ((h2.rasterFormat & 0x9000) == 0x9000 && CheckAutoMipFormat(f))
                SetAutoMip(ext);
            if (FAILED(CreatePooledTexture(r->width, r->height, levels, f, &ext->texture)))
                goto fail;
            r->flags &= 0x7f;
            ext->alpha = h2.flags & 1;
        }
        ext->autoMip = (ext->autoMip & 0xf) | 0x10; // compressed
        ext->d3dFormat = f;
    } else if (h2.flags & 2) {
        r = RwRasterCreate(h2.width, h2.height, h2.depth, h2.rasterType | 0x80 | h2.rasterFormat);
        if (!r)
            return 0;
        ext = RWPLUGINOFFSET(CRasterExt, r, gRasterExtOffset);
        levels = (r->format & 0x80) ? h2.numLevels : 1;
        if (!(gCubeTextureCaps & 0x30000) && levels > 1)
            goto fail;
        ext->cube = (ext->cube & 0xf1) | 1;
        if ((h2.rasterFormat & 0x9000) == 0x9000 && CheckAutoMipCubeFormat(h2.d3dFormat))
            SetAutoMip(ext);
        if (FAILED(gDevice->CreateCubeTexture(r->width, levels, (ext->autoMip & 0xf) ? D3DUSAGE_AUTOGENMIPMAP : 0,
                                              h2.d3dFormat, D3DPOOL_MANAGED, (IDirect3DCubeTexture9**)&ext->texture, NULL)))
            goto fail;
        r->flags &= 0x7f;
        ext->alpha = h2.flags & 1;
    } else if (h2.rasterFormat & ~0x9000u) {
        r = RwRasterCreate(h2.width, h2.height, h2.depth, h2.rasterType | h2.rasterFormat);
        if (!r)
            return 0;
        ext = RWPLUGINOFFSET(CRasterExt, r, gRasterExtOffset);
        ext->autoMip &= 0xf;
    } else {
        r = Func_4d71b0(h2.width, h2.height, h2.d3dFormat, h2.rasterType | (h2.rasterFormat & 0x9000));
        if (!r)
            return 0;
        ext = RWPLUGINOFFSET(CRasterExt, r, gRasterExtOffset);
    }
    if ((h2.flags & 4) && !(ext->autoMip & 0xf))
        goto fail;
    if (h2.rasterFormat != (unsigned)(r->format << 8) || h2.d3dFormat != ext->d3dFormat || h2.width != r->width || h2.height != r->height)
        goto fail;
    if (h2.rasterFormat & 0x4000 || h2.rasterFormat & 0x2000) {
        unsigned n = (h2.rasterFormat & 0x4000) ? 0x80 : 0x400;
        void* pal = RwRasterLockPalette(r, 1);
        unsigned got = RwStreamRead((RwStream *)stream, pal, n);
        RwRasterUnlockPalette(r);
        if (got != n) {
            RwRasterDestroy(r);
            return 0;
        }
    }
    {
        unsigned char autoMipBit = r->format & 0x10;
        r->format &= ~autoMipBit;
        int faces = (ext->cube & 0xf) ? 6 : 1;
        levels = (ext->autoMip & 0xf) ? 1 : h2.numLevels;
        unsigned char cubeLow = ext->cube & 0xf;
        ext->cube = cubeLow;
        do {
            for (unsigned i = 0; i < levels; i++) {
                void* pixels = RwRasterLock(r, i, 1);
                unsigned n;
                if (RwStreamRead((RwStream *)stream, &n, 4) != 4 || RwStreamRead((RwStream *)stream, pixels, n) != n) {
                    RwRasterUnlock(r);
                    RwRasterDestroy(r);
                    return 0;
                }
                RwRasterUnlock(r);
            }
            if (ext->cube & 0xf)
                ext->cube = (((ext->cube & 0xf0) + 0x10) & 0xf0) | (ext->cube & 0xf); // next face
        } while (--faces);
        r->format |= autoMipBit;
    }
    {
        RwTexture* tex = RwTextureCreate(r);
        if (!tex)
            goto fail;
        tex->filterAddressing = (tex->filterAddressing & 0xffff0000) | (h1.filterAddressing & 0xffff);
        RwTextureSetName(tex, h1.name);
        RwTextureSetMaskName(tex, h1.mask);
        *out = tex;
        return 1;
    }
fail:
    RwRasterDestroy(r);
    return 0;
}

// 0x4d7f20
void CRwPluginData::Func_4d7f20(short a0) { field_6 = a0; }

// 0x4d7f30
void CRwPluginData::Func_4d7f30(short a0) { field_8 = a0; }

// The 0x14-byte element ctor of the vector new in 0x4df660 (element stride 0x14, dtor 0x4d8330): the
// CAnimBlendAssocGroup (include/AnimBlendAssocGroup.h; was CStatic_4d7f70 of StaticObjects.h).
// 0x4d7f70 target: ??0CAnimBlendAssocGroup@@QAE@XZ
__declspec(noinline) CAnimBlendAssocGroup::CAnimBlendAssocGroup() {
    block = 0;
    assocs = 0;
    numAssocs = 0;
    idOffset = 0;
    groupId = -1;
}

// 0x4d8030
CBaseModelInfo* Func_4d8030(const char* name) {
    g_b26098 = 0;
    return GetModelInfoByName(name, 0);
}

// ---- bulk pass (slice 3): more of the D3D9 raster driver
// 0x4d4090
int GetRasterAlpha_4d4090(RwRaster* r) { return RWPLUGINOFFSET(CRasterExt, r, gRasterExtOffset)->alpha; }

// the alpha flag of a texture's raster (+0x0), 0 without one
// 0x4d40b0
int GetTextureAlpha_4d40b0(RwRaster** texture) {
    if (*texture)
        return RWPLUGINOFFSET(CRasterExt, *texture, gRasterExtOffset)->alpha;
    return 0;
}

// 0x4d40d0
void ClearRasterAlpha_4d40d0(RwRaster* r) { RWPLUGINOFFSET(CRasterExt, r, gRasterExtOffset)->alpha = 0; }

// a managed cube texture for the raster (mipmapped only with the device's cube mipmap caps)
// 0x4d40f0
int CreateCubeTexture_4d40f0(RwRaster* r, D3DFORMAT fmt, int levels) {
    CRasterExt* ext = RWPLUGINOFFSET(CRasterExt, r, gRasterExtOffset);
    ext->cube = (ext->cube & 0xf1) | 1;
    ext->d3dFormat = fmt;
    int mipLevels;
    if (gCubeTextureCaps & 0x30000)
        mipLevels = levels;
    else
        mipLevels = 1;
    if (FAILED(gDevice->CreateCubeTexture(r->width, mipLevels, 0, fmt, D3DPOOL_MANAGED, (IDirect3DCubeTexture9**)&ext->texture, NULL)))
        return 0;
    r->flags &= 0x7f;
    return 1;
}

// the cube face being accessed (high nibble of +0x9)
// 0x4d4160
void SetCubeFace_4d4160(RwRaster* r, unsigned char face) {
    CRasterExt* ext = RWPLUGINOFFSET(CRasterExt, r, gRasterExtOffset);
    ext->cube = (ext->cube & 0xf) | (face << 4);
}

// 0x4d4190
int IsCubeRaster_4d4190(RwRaster* r) { return RWPLUGINOFFSET(CRasterExt, r, gRasterExtOffset)->cube & 0xf; }

// Palette lock (RenderWare standard function): textures only; 1 in flags = for writing.
// 0x4d46d0
int PaletteLock_4d46d0(void** out, RwRaster* r, int flags) {
    switch (r->type & 7) {
        case 0:
        case 4:
        case 5:
            break;
        default:
            return 0;
    }
    void* pal = RWPLUGINOFFSET(CRasterExt, r, gRasterExtOffset)->palette;
    r->palette = pal;
    if (flags & 1)
        r->privFlags |= 0x18;
    else
        r->privFlags |= 8;
    *out = pal;
    return 1;
}

// Palette unlock: a written palette goes to the device (its id at +0x400).
// 0x4d4720
int PaletteUnlock_4d4720(void* unused, RwRaster* r, int flags) {
    switch (r->type & 7) {
        case 0:
        case 4:
        case 5:
            break;
        default:
            return 0;
    }
    if (r->privFlags & 0x10) {
        CRasterPalette* pal = RWPLUGINOFFSET(CRasterExt, r, gRasterExtOffset)->palette;
        gDevice->SetPaletteEntries(pal->id, pal->entries);
    }
    r->privFlags &= 0xe7;
    r->palette = 0;
    return 1;
}

// Clears the rect of the destination raster (0xbc60f4) to colour: z buffers and cameras through the
// device's Clear, default-pool textures with ColorFill, others by writing the locked pixels (8-bit
// ones with the nearest palette entry). The original takes the rect in esi.
// 0x4d5000
static int RasterClearRect_4d5000(RwRect* rect, unsigned colour) {
    RwRaster* r = gDestRaster_bc60f4;
    D3DRECT dr;
    switch (r->type) {
        case 1: {
            RwRaster* top = r;
            do
                top = top->parent;
            while (top != top->parent);
            SetDepthStencil_82a730(RWPLUGINOFFSET(CRasterExt, top, gRasterExtOffset)->texture);
            dr.x1 = gDestRaster_bc60f4->offX + rect->x;
            dr.y1 = gDestRaster_bc60f4->offY + rect->y;
            dr.x2 = rect->w + dr.x1;
            dr.y2 = rect->h + dr.y1;
            gDevice->Clear(1, &dr, D3DCLEAR_ZBUFFER, 0, 1.0f, 0);
            SetDepthStencil_82a730(gDefaultDepthSurface);
            return 1;
        }
        case 2: {
            D3DCOLOR c;
            if (r->depth == 32)
                c = colour;
            else {
                unsigned char rgba[4];
                ConvertColourFromRGBA_8338c0(rgba, &colour, r->format << 8);
                ConvertColourToRGBA_833670(&c, rgba, 0x500);
            }
            SetRenderTarget_82a760(0, gBackBuffer);
            SetDepthStencil_82a730(gDefaultDepthSurface);
            dr.x1 = gDestRaster_bc60f4->offX + rect->x;
            dr.y1 = gDestRaster_bc60f4->offY + rect->y;
            dr.x2 = rect->w + dr.x1;
            dr.y2 = rect->h + dr.y1;
            gDevice->Clear(1, &dr, D3DCLEAR_TARGET, c, 1.0f, 0);
            return 1;
        }
        case 5: {
            D3DCOLOR c;
            if (r->depth == 32)
                c = colour;
            else {
                unsigned char rgba[4];
                ConvertColourFromRGBA_8338c0(rgba, &colour, r->format << 8);
                ConvertColourToRGBA_833670(&c, rgba, 0x500);
            }
            RwRaster* top = r;
            do
                top = top->parent;
            while (top != top->parent);
            CRasterExt* ext = RWPLUGINOFFSET(CRasterExt, top, gRasterExtOffset);
            IDirect3DSurface9* s;
            if (ext->cube & 0xf)
                ((IDirect3DCubeTexture9*)ext->texture)->GetCubeMapSurface((D3DCUBEMAP_FACES)(ext->cube >> 4), 0, &s);
            else
                ((IDirect3DTexture9*)ext->texture)->GetSurfaceLevel(0, &s);
            RECT rc;
            rc.left = gDestRaster_bc60f4->offX + rect->x;
            rc.right = rect->w + rc.left;
            rc.top = gDestRaster_bc60f4->offY + rect->y;
            rc.bottom = rect->h + rc.top;
            gDevice->ColorFill(s, &rc, c);
            s->Release();
            return 1;
        }
        case 0:
        case 4:
            break;
        default:
            return 0;
    }
    CRasterExt* ext = RWPLUGINOFFSET(CRasterExt, r->parent, gRasterExtOffset);
    D3DSURFACE_DESC desc;
    ((IDirect3DTexture9*)ext->texture)->GetLevelDesc(0, &desc);
    if (desc.Pool == D3DPOOL_DEFAULT) {
        unsigned char rgba[4];
        D3DCOLOR c;
        ConvertColourFromRGBA_8338c0(rgba, &colour, gDestRaster_bc60f4->format << 8);
        ConvertColourToRGBA_833670(&c, rgba, 0x500);
        IDirect3DSurface9* s;
        if (ext->cube & 0xf)
            ((IDirect3DCubeTexture9*)ext->texture)->GetCubeMapSurface((D3DCUBEMAP_FACES)(ext->cube >> 4), 0, &s);
        else
            ((IDirect3DTexture9*)ext->texture)->GetSurfaceLevel(0, &s);
        RECT rc;
        rc.left = gDestRaster_bc60f4->offX + rect->x;
        rc.right = rect->w + rc.left;
        rc.top = gDestRaster_bc60f4->offY + rect->y;
        rc.bottom = rect->h + rc.top;
        gDevice->ColorFill(s, &rc, c);
        s->Release();
        return 1;
    }
    bool done = false;
    char* pixels;
    if (!RasterLock((void**)&pixels, gDestRaster_bc60f4, 1))
        return 0;
    r = gDestRaster_bc60f4;
    if (r->depth == 32) {
        for (int y = 0; y < rect->h; y++) {
            char* row = pixels + (rect->y + y) * r->stride;
            unsigned* p = (unsigned*)row + rect->x; // rect->x * 4 bytes: sizeof(unsigned)
            for (int x = 0; x < rect->w; x++)
                *p++ = colour;
        }
        done = true;
    } else if (r->depth == 16) {
        for (int y = 0; y < rect->h; y++) {
            char* row = pixels + (rect->y + y) * r->stride;
            unsigned short* p = (unsigned short*)row + rect->x; // rect->x * 2 bytes: sizeof(unsigned short)
            for (int x = 0; x < rect->w; x++)
                *p++ = (unsigned short)colour;
        }
        done = true;
    } else if (r->depth == 8) {
        RwRaster* top = r;
        do
            top = top->parent;
        while (top != top->parent);
        PALETTEENTRY* pal = RWPLUGINOFFSET(CRasterExt, top, gRasterExtOffset)->palette->entries;
        unsigned cr = colour & 0xff, cg = (colour >> 8) & 0xff;
        unsigned char best = 0;
        unsigned bestDist = 0xffffffff;
        for (unsigned i = 0; i < 0x100; i++, pal++) {
            int db = pal->peBlue - ((colour >> 16) & 0xff);
            int da = pal->peFlags - (colour >> 24);
            unsigned d = da * da + db * db + (pal->peGreen - cg) * (pal->peGreen - cg) + (pal->peRed - cr) * (pal->peRed - cr);
            if (d < bestDist) {
                best = (unsigned char)i;
                bestDist = d;
                if (!d)
                    break;
            }
        }
        for (int y = 0; y < rect->h; y++) {
            unsigned char* p = (unsigned char*)pixels + (rect->y + y) * gDestRaster_bc60f4->stride + rect->x;
            for (int x = 0; x < rect->w; x++)
                *p++ = best;
        }
        r = gDestRaster_bc60f4;
        done = true;
    }
    RasterUnlock(pixels, r, 1);
    return done ? 1 : 0;
}

// Raster clear rect (RenderWare standard function: unused, rect, colour)
// 0x4d54e0
int RasterClearRect_4d54e0(void* unused, RwRect* rect, unsigned colour) { return RasterClearRect_4d5000(rect, colour); }

// Raster clear: the whole destination raster
// 0x4d5500
int RasterClear_4d5500(void* unused, void* unused2, unsigned colour) {
    RwRect rect;
    rect.x = 0;
    rect.y = 0;
    rect.w = gDestRaster_bc60f4->width;
    rect.h = gDestRaster_bc60f4->height;
    return RasterClearRect_4d5000(&rect, colour);
}

// the number of mip levels (RenderWare standard function): the texture's, else log2 of the larger
// side + 1 when there is none yet; 1 for other raster types
// 0x4d5d50
int RasterGetNumLevels_4d5d50(int* out, RwRaster* r) {
    while (r != r->parent)
        r = r->parent;
    switch (r->type) {
        case 0:
        case 4:
        case 5:
            break;
        default:
            *out = 1;
            return 1;
    }
    IDirect3DBaseTexture9* t = (IDirect3DBaseTexture9*)RWPLUGINOFFSET(CRasterExt, r, gRasterExtOffset)->texture;
    if (!t) {
        int n = 0;
        unsigned s = (unsigned)r->width;
        if (s <= (unsigned)r->height)
            s = r->height;
        for (; s; s >>= 1)
            n++;
        *out = n;
        return 1;
    }
    *out = t->GetLevelCount();
    return 1;
}

// 0x4d5fa0
int CheckCubeTextureFormat_4d5fa0(D3DFORMAT f) {
    D3DFORMAT adapter = gAdapterFormat;
    HRESULT result = gD3D->CheckDeviceFormat(gAdapter, gDeviceType, adapter, 0, D3DRTYPE_CUBETEXTURE, f);
    return SUCCEEDED(result);
}

// 0x4d5fe0
int CheckCubeRenderTargetFormat_4d5fe0(D3DFORMAT f) {
    D3DFORMAT adapter = gAdapterFormat;
    HRESULT hr = gD3D->CheckDeviceFormat(gAdapter, gDeviceType, adapter, D3DUSAGE_RENDERTARGET, D3DRTYPE_CUBETEXTURE, f);
    if (SUCCEEDED(hr))
        hr = gD3D->CheckDepthStencilMatch(gAdapter, gDeviceType, adapter, f, gPresentParams.AutoDepthStencilFormat);
    return SUCCEEDED(hr);
}

// 0x4d6140
int CheckAutoMipCubeRenderTargetFormat_4d6140(D3DFORMAT f) {
    if (gCaps2 & D3DCAPS2_CANAUTOGENMIPMAP) {
        D3DFORMAT adapter = gAdapterFormat;
        return gD3D->CheckDeviceFormat(gAdapter, gDeviceType, adapter, D3DUSAGE_AUTOGENMIPMAP | D3DUSAGE_RENDERTARGET,
                                   D3DRTYPE_CUBETEXTURE, f) == D3D_OK;
    }
    return 0;
}

// whether the format works for the raster type (textures, cube or not; camera textures as render
// targets). The original takes type / cube / format in ecx / eax / edx.
// 0x4d6190
static int CheckFormatForType_4d6190(unsigned type, int cube, D3DFORMAT f) {
    int ok = 0;
    switch (type & 7) {
        case 0:
        case 4:
            if (cube)
                ok = CheckCubeTextureFormat_4d5fa0(f);
            else
                ok = CheckTextureFormat(f);
            break;
        case 5:
            if (cube)
                ok = CheckCubeRenderTargetFormat_4d5fe0(f);
            else
                ok = CheckRenderTargetFormat(f);
            break;
    }
    return ok;
}

// The raster format (bits 8..15) to use for a type and the asked format: defaults by display depth,
// palettised / 32-bit / 16-bit fallbacks the device supports.
// 0x4d62a0
unsigned SelectFormat_4d62a0(int type, unsigned flags) {
    unsigned f = flags & 0xff00;
    switch (type) {
        case 0:
        case 4:
            if (!(f & 0xf00)) {
                if (f & 0x2000) {
                    if (!CheckTextureFormat(D3DFMT_P8))
                        f = flags & 0xdf00;
                    else if (gTextureCapsByte & 0x80)
                        f |= 0x500;
                    else
                        f |= 0x600;
                    if (f & 0x2000)
                        return f;
                }
                if (CheckTextureFormat(D3DFMT_A8R8G8B8))
                    return f | 0x500;
                goto try4444;
            }
            if (f & 0x4000)
                f = (flags & 0xbf00) | 0x2000;
            if (!(f & 0x2000)) {
                switch (f & 0xf00) {
                    case 0x500:
                        if (CheckTextureFormat(D3DFMT_A8R8G8B8))
                            return f;
                        goto not8888;
                    case 0x600:
                        if (CheckTextureFormat(D3DFMT_X8R8G8B8))
                            return f;
                        break;
                    case 0x300:
                        if (CheckTextureFormat(D3DFMT_A4R4G4B4))
                            return f;
                        f &= ~0x200u;
                        return f | 0x100;
                    case 0x400:
                        if (CheckTextureFormat((D3DFORMAT)0x32))
                            return f;
                        f &= ~0x400u;
                        if (CheckTextureFormat(D3DFMT_X8R8G8B8))
                            return f | 0x16; // sic: 0x16 is the D3D format, not a raster format
                        return f | 0x200;
                    default:
                        return f;
                }
            } else {
                if (CheckTextureFormat(D3DFMT_P8)) {
                    if ((f & 0xf00) != 0x500)
                        return f;
                    if (gTextureCapsByte & 0x80)
                        return f;
                }
                unsigned g = f & ~0x2000u;
                if ((f & 0xf00) != 0x600) {
                    f = g;
                    if (gDisplayDepth > 16 && CheckTextureFormat(D3DFMT_A8R8G8B8))
                        return g | 0x500;
                    goto not8888;
                }
                f = g;
                if (gDisplayDepth > 16 && CheckTextureFormat(D3DFMT_X8R8G8B8))
                    return g | 0x600;
            }
            f &= ~0x400u;
            return f | 0x200;
        not8888:
            f &= ~0x500u;
        try4444:
            if (CheckTextureFormat(D3DFMT_A4R4G4B4))
                return f | 0x300;
            return f | 0x100;
        case 1:
            if (!(flags & 0xf00)) {
                if (gZBufferDepth == 16)
                    return 0x700;
                if (gZBufferDepth == 32)
                    f = 0x900;
            }
            break;
        case 2:
            if (!(flags & 0xf00))
                return gFormatEntries[gPresentParams.BackBufferFormat].display.format;
            break;
        case 5: {
            unsigned sel = flags & 0xf00;
            if (!sel) {
                if (gZBufferDepth != 16 && CheckRenderTargetFormat(D3DFMT_X8R8G8B8))
                    return f | 0x600;
                f &= ~0x400u;
                return f | 0x200;
            }
            if (gZBufferDepth == 16) {
                if (gFormatTable[(f >> 8) & 0xf].depth == 32) {
                    if (sel == 0x500)
                        f = (flags & 0xfb00) | 0x300;
                    else if (sel == 0x600)
                        f = (flags & 0xfb00) | 0x200;
                    else
                        f = 0x200;
                }
                if ((f & 0xf00) == 0x300 && !CheckRenderTargetFormat(D3DFMT_A4R4G4B4))
                    f = (f & ~0x200u) | 0x100;
                if ((f & 0xf00) != 0x100)
                    return f;
                if (CheckRenderTargetFormat(D3DFMT_A1R5G5B5))
                    return f;
                return (f & ~0x100u) | 0x200;
            }
            if (gFormatTable[(f >> 8) & 0xf].depth == 16) {
                if (sel == 0x300)
                    f = (flags & 0xfd00) | 0x500;
                else if (sel == 0x100)
                    f |= 0x500;
                else if (sel == 0x200)
                    f |= 0x600;
                else
                    f = 0x600;
            }
            if ((f & 0xf00) != 0x500)
                return f;
            if (CheckRenderTargetFormat(D3DFMT_A8R8G8B8))
                return f;
            return (f & ~0x100u) | 0x600;
        }
    }
    return f;
}

// type, flags, format (by SelectFormat_4d62a0) and depth of a new raster
// 0x4d6660
int SetRasterFormat_4d6660(RwRaster* r, unsigned flags) {
    r->type = flags & 7;
    r->flags = flags & 0xf8;
    unsigned f = SelectFormat_4d62a0(r->type, flags);
    r->format = (unsigned char)(f >> 8);
    r->depth = gFormatTable[(f >> 8) & 0xf].depth;
    return 1;
}

// a raster with a texture of the D3D format (render target, depth texture or managed texture)
// 0x4d71b0
RwRaster* Func_4d71b0(int w, int h, D3DFORMAT fmt, unsigned flags) {
    unsigned fl = flags;
    if ((flags & 7) == 0 || (flags & 7) == 1)
        fl = flags & 0xffff6fff;
    RwRaster* r = RwRasterCreate(w, h, 0, fl | 0x80);
    if (!r)
        return 0;
    CRasterExt* ext = RWPLUGINOFFSET(CRasterExt, r, gRasterExtOffset);
    if ((fl & 0x9000) == 0x9000 && CheckAutoMipFormat(fmt))
        SetAutoMip(ext);
    DWORD usage = (ext->autoMip & 0xf) ? D3DUSAGE_AUTOGENMIPMAP : 0;
    D3DPOOL pool;
    if ((fl & 5) == 5) {
        pool = D3DPOOL_DEFAULT;
        if (!CheckRenderTargetFormat(fmt))
            goto fail;
        usage |= D3DUSAGE_RENDERTARGET;
    } else if (fmt < 0x46 || fmt > 0x50) {
        pool = D3DPOOL_MANAGED;
        if (FAILED(gD3D->CheckDeviceFormat(gAdapter, gDeviceType, gAdapterFormat, 0, D3DRTYPE_TEXTURE, fmt)))
            goto fail;
    } else {
        pool = D3DPOOL_DEFAULT;
        if (!CheckDepthTextureFormat(fmt))
            goto fail;
        usage |= D3DUSAGE_DEPTHSTENCIL;
    }
    if (SUCCEEDED(gDevice->CreateTexture(r->width, r->height, ~(fl >> 15) & 1, usage, fmt, pool,
                                         (IDirect3DTexture9**)&ext->texture, NULL))) {
        if (pool == D3DPOOL_DEFAULT)
            AddRasterToList(r);
        r->flags &= 0x7f;
        r->format &= 0xf0;
        ext->d3dFormat = fmt;
        if (fmt > D3DFMT_DXT1 - 1 && fmt < D3DFMT_DXT5 + 1) {
            ext->autoMip = (ext->autoMip & 0xf) | 0x10;
            if (fmt == D3DFMT_DXT1) {
                ext->alpha = 0;
                r->format |= 2;
                r->depth = 16;
                return r;
            }
            ext->alpha = 1;
            r->format |= 3;
            r->depth = 16;
            return r;
        }
        ext->autoMip &= 0xf;
        if ((unsigned)fmt < 0x80) {
            ext->alpha = gFormatEntries[fmt].b[0];
            r->depth = gFormatEntries[fmt].b[1];
            r->format |= gFormatEntries[fmt].b[3];
        }
        return r;
    }
fail:
    RwRasterDestroy(r);
    return 0;
}

// Re-creates the raster as a mipmapped texture in a format the device supports, keeping its pixels
// (through a 32-bit image).
// 0x4d73b0
void ConvertToMipmapped_4d73b0(RwRaster* r) {
    void* image = RwImageCreate(r->width, r->height, 32);
    if (!image)
        return;
    CRasterExt* ext = RWPLUGINOFFSET(CRasterExt, r, gRasterExtOffset);
    RwImageAllocatePixels((RwImage *)image);
    RwImageSetFromRaster_4d7(image, r->parent, 0);
    unsigned f;
    if (ext->alpha) {
        if (gDisplayDepth > 16 && CheckFormatForType_4d6190(r->type, ext->cube & 0xf, D3DFMT_A8R8G8B8))
            f = 0x500;
        else
            f = CheckFormatForType_4d6190(r->type, ext->cube & 0xf, D3DFMT_A4R4G4B4) ? 0x300 : 0x100;
    } else if (gDisplayDepth > 16)
        f = CheckFormatForType_4d6190(r->type, ext->cube & 0xf, D3DFMT_X8R8G8B8) ? 0x600 : 0x200;
    else
        f = 0x200;
    DestroyRaster_4d5b90(0, r);
    RasterCreate(0, r, (r->type & 7) | f | 0x9000);
    RwRasterSetFromImage_4d7(r, image, 0);
    RwImageDestroy((RwImage *)image);
}

// The stream size of a native texture (RenderWare plugin size callback): headers, palette, every
// level of every face. 0x54 without a raster.
// 0x4d74c0
int NativeTextureGetSize_4d74c0(unsigned* out, RwRaster** texture) {
    RwRaster* r = *texture;
    if (!r) {
        *out = 0x54;
        return 1;
    }
    unsigned size = 0x64;
    if (r->format & 0x40)
        size = 0xe4;
    else if (r->format & 0x20)
        size = 0x464;
    CRasterExt* ext = RWPLUGINOFFSET(CRasterExt, r, gRasterExtOffset);
    D3DSURFACE_DESC desc;
    D3DLOCKED_RECT lr;
    int level;
    if (!(ext->cube & 0xf)) {
        IDirect3DTexture9* t = (IDirect3DTexture9*)ext->texture;
        if (ext->autoMip & 0xf)
            level = 1;
        else if (!(level = t->GetLevelCount()))
            goto done;
        do {
            level--;
            t->GetLevelDesc(level, &desc);
            t->LockRect(level, &lr, NULL, D3DLOCK_NOSYSLOCK | D3DLOCK_READONLY);
            t->UnlockRect(level);
            unsigned rows = desc.Height;
            if (ext->autoMip & 0xf0)
                rows >>= 2;
            size += 4 + rows * lr.Pitch;
        } while (level);
    done:
        *out = size;
        return 1;
    }
    IDirect3DCubeTexture9* c = (IDirect3DCubeTexture9*)ext->texture;
    int face = 0;
    if (ext->autoMip & 0xf)
        level = 1;
    else if (!(level = c->GetLevelCount()))
        goto doneCube;
    do {
        level--;
        c->GetLevelDesc(level, &desc);
        c->LockRect(D3DCUBEMAP_FACE_POSITIVE_X, level, &lr, NULL, D3DLOCK_NOSYSLOCK | D3DLOCK_READONLY);
        c->UnlockRect(D3DCUBEMAP_FACE_POSITIVE_X, level);
        unsigned rows = desc.Height;
        if (ext->autoMip & 0xf0)
            rows >>= 2;
        face += 4 + rows * lr.Pitch;
    } while (level);
doneCube:
    *out = size + face * 6;
    return 1;
}

// Writes one native texture (the reverse of NativeTextureRead 0x4d7960): headers with the texture's
// filter mode and names (+0x10, +0x30), palette, then every level of every face.
// 0x4d7650
int NativeTextureWrite_4d7650(void* stream, RwRaster** texture) {
    int size;
    NativeTextureGetSize_4d74c0((unsigned*)&size, texture);
    size -= 0xc;
    if (!_rwStreamWriteVersionedChunkHeader((RwStream *)stream, 1, size, 0x36003, 0xffff))
        return 0;
    CNativeTexHeader1 h1;
    unsigned fa = ((RwTexture*)texture)->filterAddressing;
    h1.filterAddressing = ((((fa >> 12) & 0xf) << 4 | ((fa >> 8) & 0xf)) << 8) | (fa & 0xff);
    h1.platform = 9;
    memcpy(h1.name, ((RwTexture*)texture)->name, 32);
    memcpy(h1.mask, ((RwTexture*)texture)->mask, 32);
    if (!RwStreamWrite((RwStream *)stream, &h1, 0x48))
        return 0;
    RwRaster* r = *texture;
    CNativeTexHeader2 h2;
    h2.width = (unsigned short)r->width;
    size -= 0x48;
    h2.height = (unsigned short)r->height;
    h2.rasterFormat = r->format << 8;
    h2.depth = (unsigned char)r->depth;
    CRasterExt* ext = RWPLUGINOFFSET(CRasterExt, r, gRasterExtOffset);
    RwRaster* raster = r;
    h2.numLevels = RwRasterGetNumLevels(r);
    h2.rasterType = r->type;
    h2.flags = ext->alpha != 0;
    if (ext->cube & 0xf)
        h2.flags |= 2;
    if (ext->autoMip & 0xf)
        h2.flags |= 4;
    if (ext->autoMip & 0xf0)
        h2.flags |= 8;
    h2.d3dFormat = ext->d3dFormat;
    if (!RwStreamWrite((RwStream *)stream, &h2, 0x10))
        return 0;
    size -= 0x10;
    if (h2.rasterFormat & 0x4000) {
        if (!RwStreamWrite((RwStream *)stream, RwRasterLockPalette(r, 2), 0x80))
            return 0;
        RwRasterUnlockPalette(r);
        size -= 0x80;
    } else if (h2.rasterFormat & 0x2000) {
        if (!RwStreamWrite((RwStream *)stream, RwRasterLockPalette(r, 2), 0x400))
            return 0;
        RwRasterUnlockPalette(r);
        size -= 0x400;
    }
    unsigned char cubeLow = ext->cube & 0xf;
    int faces = cubeLow ? 6 : 1;
    ext->cube = cubeLow;
    do {
        int level = 0;
        if (h2.numLevels) {
            do {
                char* pixels = (char*)RwRasterLock(r, level, 2);
                if (!pixels)
                    return 0;
                D3DSURFACE_DESC desc;
                if (ext->cube & 0xf)
                    ((IDirect3DCubeTexture9*)ext->texture)->GetLevelDesc(level, &desc);
                else
                    ((IDirect3DTexture9*)ext->texture)->GetLevelDesc(level, &desc);
                unsigned n;
                if (ext->autoMip & 0xf0)
                    n = (desc.Height >> 2) * r->stride;
                else
                    n = r->stride * desc.Height;
                if (!RwStreamWrite((RwStream *)stream, &n, 4))
                    return 0;
                size -= 4;
                for (unsigned k = n / kRasterStreamChunkBytes; k; k--) {
                    if (!RwStreamWrite((RwStream *)stream, pixels, kRasterStreamChunkBytes))
                        return 0;
                    n -= kRasterStreamChunkBytes;
                    size -= kRasterStreamChunkBytes;
                    pixels += kRasterStreamChunkBytes;
                }
                if (n) {
                    if (!RwStreamWrite((RwStream *)stream, pixels, n))
                        return 0;
                    size -= n;
                }
                RwRasterUnlock(raster);
                r = raster;
            } while (!(ext->autoMip & 0xf) && ++level < h2.numLevels);
        }
        if (ext->cube & 0xf)
            ext->cube = ((ext->cube & 0xf0) + 0x10) | (ext->cube & 0xf); // next face
    } while (--faces);
    return 1;
}

// 0x4d7f40
char* GetTableEntry_4d7f40(int i) { return ((char(*)[0x18])&gAnimations)[i]; }

// case-insensitive name compare where any digit matches any digit
// 0x4d7f90
int NamesMatch_4d7f90(const unsigned char* a, const unsigned char* b) {
    for (;;) {
        unsigned char ca = *a;
        if (!ca && !*b)
            return 1;
        unsigned char cb = *b;
        if (islower(ca))
            ca -= 0x20;
        if (islower(cb))
            cb -= 0x20;
        if (!isdigit(ca) && ca) {
            if (ca != cb)
                return 0;
        } else if (!isdigit(cb) && cb) {
            if (ca != cb)
                return 0;
        }
        if (ca)
            a++;
        if (cb)
            b++;
    }
}

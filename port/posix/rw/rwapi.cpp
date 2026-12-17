// macOS port: the RenderWare 3.6 C API the game calls (include/rw_api.h), on librw (port/posix/README.md, phase 4 step 3).
//
// The game's RW object types are librw objects (rw/port_*.h), so most functions are one call to the librw method.
// What librw does not have is written here: RW 3.6 streams over librw streams, the engine instance (RwGlobals with the
// device's render-state and Im2D/Im3D functions, string and memory functions, free lists), the port's plugins.
// Prototypes: the SDK's, as rw_api.h declares them. The per-unit declarations of the same functions under other
// parameter types are in rwapi_aliases.cpp.
#include <typeinfo>
#ifdef __APPLE__
#include <malloc/malloc.h>
#else
#include <malloc.h>
#define malloc_size malloc_usable_size
#endif
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <array>
#include <algorithm>
#include <vector>
#include <utility>

#include "rw_api.h"
#include "RpAtomic.h"
#include "RpGeometry.h"
#include "RpMaterial.h"
#include "RpLight.h"
#include "RpHAnimHierarchy.h"
#include "RtAnimAnimation.h"
#include "RwTexture.h"
#include "RwRaster.h"
#include "RwImage.h"
#include "RwTexDictionary.h"
#include "RwStream.h"
#include "RwFileFunctions.h"
#include "IKBone.h"
#include "RwVideoMode.h"
#include <windows.h>
#include <d3d9.h>
#ifdef RW_GL3
#include "../d3d/d3d_device.h"
#endif
#include "../port/posix/platform/platform.h"
#ifdef RW_GL3
#include "src/gl/rwgl3.h"  // EngineOpenParams (SDL3)
#endif

// RW SDK structs rw_api.h only forward-declares (rwplcore.h, rpworld.h)
RWP_SAME_LAYOUT(RwSphere, rw::Sphere);  // rw_api.h
struct RwStreamCustom {  // rwplcore.h
    RwBool (*sfnclose)(void* data);
    RwUInt32 (*sfnread)(void* data, void* buffer, RwUInt32 length);
    RwBool (*sfnwrite)(void* data, const void* buffer, RwUInt32 length);
    RwBool (*sfnskip)(void* data, RwUInt32 offset);
    void* data;
};
// Streaming.cpp keeps its memory stream in a char[36] (RW 3.6's sizeof(RwStream))
static_assert(sizeof(RwStream) <= 36, "the port's RwStream must fit the game's RwStream storage");

static rw::Matrix* M(const RwMatrix* m) { return (rw::Matrix*)m; }
static rw::V3d* V(const RwV3d* v) { return (rw::V3d*)v; }

// ---- port plugins: the fields of RW 3.6 objects librw does not have (rwport_base.h) ----
extern "C" int32_t gPortAtomicExtOffset = -1;
extern "C" int32_t gPortMaterialExtOffset = -1;
struct PortRasterExt {
    int32_t lockedLevel;  // RwRasterUnlock has no level argument (RW keeps it in the raster's private flags)
    int32_t lockMode;
    uint8_t* shadow;      // the locked pixels in the D3D9 layout (RwRasterLock), or NULL
    uint8_t* lockedPixels;  // librw's locked pixels behind the shadow
    int32_t lockedStride;   // librw's stride, restored before its unlock
};
static int32_t gPortRasterExtOffset = -1;
static PortRasterExt& RasterExt(RwRaster* r) { return *(PortRasterExt*)((uint8_t*)r + gPortRasterExtOffset); }

static void* ZeroCtor(void* object, int32_t offset, int32_t size) {
    memset((uint8_t*)object + offset, 0, size);
    return object;
}
static void* CopyCtor(void* dst, void* src, int32_t offset, int32_t size) {
    memcpy((uint8_t*)dst + offset, (uint8_t*)src + offset, size);
    return dst;
}
enum : uint32_t { kPortPluginVendor = 0x00fffe00 };  // plugin ids outside RW's and Rockstar's
void PortRegisterPipelinePlugins(uint32_t vendor);  // rw_pipeline.cpp: resource entries, D3D9 usage, lights
void PortPipelineDeviceOpen();
static void RegisterPortPlugins() {
    gPortAtomicExtOffset = rw::Atomic::registerPlugin(sizeof(PortAtomicExt), kPortPluginVendor | 1, ZeroCtor, nil, CopyCtor);
    gPortMaterialExtOffset = rw::Material::registerPlugin(sizeof(PortMaterialExt), kPortPluginVendor | 2, ZeroCtor, nil, CopyCtor);
    gPortRasterExtOffset = rw::Raster::registerPlugin(sizeof(PortRasterExt), kPortPluginVendor | 3, ZeroCtor, nil, nil);
    PortRegisterPipelinePlugins(kPortPluginVendor);  // ids | 4, 5, 6
}

// ---- engine instance (RwGlobals.h) ----
static RwGlobals gPortRwGlobals;

// RW 3.6 render states (rw_api.h RwRenderState) on librw's. Values with the same meaning have the same numbers in
// both (blend, cull, filter, address, stencil), except the alpha test function and the fog colour.
// The same state also goes to the port's D3D9 device as RW's D3D9 driver sets it (rw_internals.cpp), which keeps
// what Get returns.
int PortD3D9RenderStateSet(int state, void* param);  // rw_internals.cpp
int PortD3D9RenderStateGet(int state, void* out);
void PortD3D9RenderStateOpen();
void PortD3D9ResetCaches();
static RwBool PortRenderStateSet(int state, void* param) {
    if (state < 0 || state >= 32) return 0;
    uint32_t v = (uint32_t)(uintptr_t)param;
    switch (state) {
    case rwRENDERSTATETEXTURERASTER: rw::SetRenderStatePtr(rw::TEXTURERASTER, param); break;
    case rwRENDERSTATETEXTUREADDRESS: rw::SetRenderState(rw::TEXTUREADDRESS, v); break;
    case rwRENDERSTATETEXTUREADDRESSU: rw::SetRenderState(rw::TEXTUREADDRESSU, v); break;
    case rwRENDERSTATETEXTUREADDRESSV: rw::SetRenderState(rw::TEXTUREADDRESSV, v); break;
    case rwRENDERSTATETEXTUREFILTER: rw::SetRenderState(rw::TEXTUREFILTER, v); break;
    case rwRENDERSTATEVERTEXALPHAENABLE: rw::SetRenderState(rw::VERTEXALPHA, v); break;
    case rwRENDERSTATESRCBLEND: rw::SetRenderState(rw::SRCBLEND, v); break;
    case rwRENDERSTATEDESTBLEND: rw::SetRenderState(rw::DESTBLEND, v); break;
    case rwRENDERSTATEZTESTENABLE: rw::SetRenderState(rw::ZTESTENABLE, v); break;
    case rwRENDERSTATEZWRITEENABLE: rw::SetRenderState(rw::ZWRITEENABLE, v); break;
    case rwRENDERSTATEFOGENABLE: rw::SetRenderState(rw::FOGENABLE, v); break;
    case rwRENDERSTATEFOGCOLOR: {  // RW: 0xAARRGGBB (RWRGBALONG); librw: an RGBA in memory order
        rw::RGBA c = {(uint8_t)(v >> 16), (uint8_t)(v >> 8), (uint8_t)v, (uint8_t)(v >> 24)};
        uint32_t packed;
        memcpy(&packed, &c, 4);
        rw::SetRenderState(rw::FOGCOLOR, packed);
        break;
    }
    case rwRENDERSTATECULLMODE: rw::SetRenderState(rw::CULLMODE, v); break;
    case rwRENDERSTATESTENCILENABLE: rw::SetRenderState(rw::STENCILENABLE, v); break;
    case rwRENDERSTATESTENCILFAIL: rw::SetRenderState(rw::STENCILFAIL, v); break;
    case rwRENDERSTATESTENCILZFAIL: rw::SetRenderState(rw::STENCILZFAIL, v); break;
    case rwRENDERSTATESTENCILPASS: rw::SetRenderState(rw::STENCILPASS, v); break;
    case rwRENDERSTATESTENCILFUNCTION: rw::SetRenderState(rw::STENCILFUNCTION, v); break;
    case rwRENDERSTATESTENCILFUNCTIONREF: rw::SetRenderState(rw::STENCILFUNCTIONREF, v); break;
    case rwRENDERSTATESTENCILFUNCTIONMASK: rw::SetRenderState(rw::STENCILFUNCTIONMASK, v); break;
    case rwRENDERSTATESTENCILFUNCTIONWRITEMASK: rw::SetRenderState(rw::STENCILFUNCTIONWRITEMASK, v); break;
    case rwRENDERSTATEALPHATESTFUNCTION:
        // librw has three functions; RW's GREATER and GREATEREQUAL both become GREATEREQUAL (one step of the
        // reference value apart), LESS and LESSEQUAL become LESS, the rest ALWAYS
        switch (v) {
        case rwALPHATESTFUNCTIONGREATER:
        case rwALPHATESTFUNCTIONGREATEREQUAL: rw::SetRenderState(rw::ALPHATESTFUNC, rw::ALPHAGREATEREQUAL); break;
        case rwALPHATESTFUNCTIONLESS:
        case rwALPHATESTFUNCTIONLESSEQUAL: rw::SetRenderState(rw::ALPHATESTFUNC, rw::ALPHALESS); break;
        default: rw::SetRenderState(rw::ALPHATESTFUNC, rw::ALPHAALWAYS); break;
        }
        break;
    case rwRENDERSTATEALPHATESTFUNCTIONREF: rw::SetRenderState(rw::ALPHATESTREF, v); break;
    default: break;  // TEXTUREPERSPECTIVE, SHADEMODE, BORDERCOLOR, FOGTYPE, FOGDENSITY: no librw state
    }
    return PortD3D9RenderStateSet(state, param);
}
static RwBool PortRenderStateGet(int state, void* out) { return PortD3D9RenderStateGet(state, out); }

// Im2D/Im3D: the game's vertices have the D3D9 driver's layout (RwIm2DVertex 28 bytes, RwIm3DVertex 36), the same
// sizes as librw GL3's; the colour is a D3DCOLOR (B,G,R,A in memory) where GL3 wants R,G,B,A: phase 4 step 4.
static RwBool Im2DRenderLine(void* v, RwInt32 n, RwInt32 a, RwInt32 b) { rw::im2d::RenderLine(v, n, a, b); return 1; }
static RwBool Im2DRenderTriangle(void* v, RwInt32 n, RwInt32 a, RwInt32 b, RwInt32 c) {
    rw::im2d::RenderTriangle(v, n, a, b, c);
    return 1;
}
static RwBool Im2DRenderPrimitive(RwInt32 type, void* v, RwInt32 n) {
    rw::im2d::RenderPrimitive((rw::PrimitiveType)type, v, n);
    return 1;
}
static RwBool Im2DRenderIndexedPrimitive(RwInt32 type, void* v, RwInt32 n, void* idx, RwInt32 ni) {
    rw::im2d::RenderIndexedPrimitive((rw::PrimitiveType)type, v, n, idx, ni);
    return 1;
}
static RwBool Im3DRenderLine(RwInt32 a, RwInt32 b) { rw::im3d::RenderLine(a, b); return 1; }
static RwBool Im3DRenderTriangle(RwInt32 a, RwInt32 b, RwInt32 c) { rw::im3d::RenderTriangle(a, b, c); return 1; }
static RwBool Im3DRenderPrimitive(RwInt32 type) { rw::im3d::RenderPrimitive((rw::PrimitiveType)type); return 1; }
static RwBool Im3DRenderIndexedPrimitive(RwInt32 type, void* idx, RwInt32 ni) {
    rw::im3d::RenderIndexedPrimitive((rw::PrimitiveType)type, idx, ni);
    return 1;
}

// stdFunc: the driver's standard functions (rwSTANDARD... indices of rwplcore.h). The game calls 26 itself.
static RwBool StdNativeTextureRead(void* stream, void* textureOut, RwInt32 size) {  // rwSTANDARDNATIVETEXTUREREAD
    (void)size;
    rw::Texture* t = rw::Texture::streamReadNative(((RwStream*)stream)->impl);
    *(RwTexture**)textureOut = (RwTexture*)t;
    return t != nil;
}
static RwBool StdUnimplemented(void*, void*, RwInt32) { GTA_PORT_TODO("RW driver standard function other than 26"); }

// string functions: the C library (RwChar = char)
static char* StrRchr(const char* s, int c) { return (char*)strrchr(s, c); }
static char* StrChr(const char* s, int c) { return (char*)strchr(s, c); }
static char* StrStr(const char* s, const char* f) { return (char*)strstr(s, f); }
static char* StrUpr(char* s) { for (char* p = s; *p; p++) *p = (char)toupper((unsigned char)*p); return s; }
static char* StrLwr(char* s) { for (char* p = s; *p; p++) *p = (char)tolower((unsigned char)*p); return s; }

// memory functions and free lists
static void* MemMalloc(size_t size, RwUInt32) { return malloc(size); }
static void* MemRealloc(void* p, size_t size, RwUInt32) { return realloc(p, size); }
static void* MemCalloc(size_t n, size_t size, RwUInt32) { return calloc(n, size); }
struct RwFreeList {  // the port's: every entry is its own allocation
    RwInt32 entrySize;
    RwInt32 alignment;
};
static void* FreeListAlloc(RwFreeList* fl, RwUInt32) {
    void* p = nullptr;
    if (posix_memalign(&p, fl->alignment < (RwInt32)sizeof(void*) ? sizeof(void*) : fl->alignment, fl->entrySize)) return nullptr;
    return p;
}
static RwFreeList* FreeListFree(RwFreeList* list, void* data) {
    free(data);
    return list;
}
RwFreeList* RwFreeListCreate(RwInt32 entrySize, RwInt32 entriesPerBlock, RwInt32 alignment, RwUInt32 hint) {
    (void)entriesPerBlock;
    (void)hint;
    RwFreeList* fl = (RwFreeList*)malloc(sizeof(RwFreeList));
    fl->entrySize = entrySize;
    fl->alignment = alignment;
    return fl;
}
RwBool RwFreeListDestroy(RwFreeList* freelist) {
    free(freelist);  // the entries are not tracked: RW asserts in debug builds that none are left
    return 1;
}

static void FillGlobals() {
    RwGlobals& g = gPortRwGlobals;
    g.dOpenDevice.gammaCorrection = 1.0f;
    g.dOpenDevice.fpRenderStateSet = PortRenderStateSet;
    g.dOpenDevice.fpRenderStateGet = PortRenderStateGet;
    g.dOpenDevice.fpIm2DRenderLine = Im2DRenderLine;
    g.dOpenDevice.fpIm2DRenderTriangle = Im2DRenderTriangle;
    g.dOpenDevice.fpIm2DRenderPrimitive = Im2DRenderPrimitive;
    g.dOpenDevice.fpIm2DRenderIndexedPrimitive = Im2DRenderIndexedPrimitive;
    g.dOpenDevice.fpIm3DRenderLine = Im3DRenderLine;
    g.dOpenDevice.fpIm3DRenderTriangle = Im3DRenderTriangle;
    g.dOpenDevice.fpIm3DRenderPrimitive = Im3DRenderPrimitive;
    g.dOpenDevice.fpIm3DRenderIndexedPrimitive = Im3DRenderIndexedPrimitive;
    for (RwStandardFunc& f : g.stdFunc) f = StdUnimplemented;
    g.stdFunc[26] = StdNativeTextureRead;
    g.stringFuncs.vecSprintf = sprintf;
    g.stringFuncs.vecVsprintf = vsprintf;
    g.stringFuncs.vecStrcpy = strcpy;
    g.stringFuncs.vecStrncpy = strncpy;
    g.stringFuncs.vecStrcat = strcat;
    g.stringFuncs.vecStrncat = strncat;
    g.stringFuncs.vecStrrchr = StrRchr;
    g.stringFuncs.vecStrchr = StrChr;
    g.stringFuncs.vecStrstr = StrStr;
    g.stringFuncs.vecStrcmp = strcmp;
    g.stringFuncs.vecStrncmp = strncmp;
    g.stringFuncs.vecStricmp = strcasecmp;
    g.stringFuncs.vecStrlen = strlen;
    g.stringFuncs.vecStrupr = StrUpr;
    g.stringFuncs.vecStrlwr = StrLwr;
    g.stringFuncs.vecStrtok = strtok;
    g.stringFuncs.vecSscanf = sscanf;
    g.memoryFuncs.rwmalloc = MemMalloc;
    g.memoryFuncs.rwfree = free;
    g.memoryFuncs.rwrealloc = MemRealloc;
    g.memoryFuncs.rwcalloc = MemCalloc;
    g.memoryAlloc = FreeListAlloc;
    g.memoryFree = FreeListFree;
}

// ---- engine (rwcore.h, rpworld.h ...: the start-up the game's RsRwInitialize does) ----
RwBool RwEngineInit(const RwMemoryFunctions* memFuncs, RwUInt32 initFlags, RwUInt32 resArenaSize) {
    (void)memFuncs;  // librw has its own allocator hooks; the game passes none
    (void)initFlags;
    FillGlobals();
    gPortRwGlobals.resArenaInitSize = resArenaSize;
    gRwEngineInstance = &gPortRwGlobals;
    if (!rw::Engine::init()) return 0;
    RegisterPortPlugins();
    return 1;
}
// the RW plugins the game attaches between RwEngineInit and RwEngineOpen
RwBool RpWorldPluginAttach() {
    rw::registerMeshPlugin();
    rw::registerNativeDataPlugin();
    rw::registerAtomicRightsPlugin();
    rw::registerMaterialRightsPlugin();
    return 1;
}
RwBool RpSkinPluginAttach() { rw::registerSkinPlugin(); return 1; }
RwBool RpHAnimPluginAttach() { rw::registerHAnimPlugin(); return 1; }
void PortRegisterMatFXView();  // rwapi_plugins.cpp: RW's MatFX material data for the game's direct reads
RwBool RpMatFXPluginAttach() {
    rw::registerMatFXPlugin();
    PortRegisterMatFXView();
    return 1;
}
RwBool RpUVAnimPluginAttach() { rw::registerUVAnimPlugin(); return 1; }
#ifdef RW_GL3
static SDL_Window** gPortWindowSlot;  // where librw puts the window it makes at RwEngineStart
#endif
extern IDirect3DDevice9* gDevice;     // 0xd23768: RW's D3D9 device (README.md, "Rendering": the port's on GL)
RwBool RwEngineOpen(RwEngineOpenParams* params) {
#ifdef RW_GL3
    // librw makes the SDL window and its GL context at RwEngineStart, into the game's window (platform/window.cpp)
    port::Window* w = params ? port::WindowFrom((HWND)params->displayID) : nullptr;
    static void* sNoWindow;
    static rw::EngineOpenParams op;
    op.window = (SDL_Window**)(w ? &w->sdl : &sNoWindow);
    gPortWindowSlot = op.window;
    op.fullscreen = 0;
    op.width = w ? w->width : 640;
    op.height = w ? w->height : 480;
    op.windowtitle = w ? w->title.c_str() : "GTA: San Andreas";
    return rw::Engine::open(&op) ? 1 : 0;
#else
    (void)params;  // NULL backend: no window
    return rw::Engine::open(nil) ? 1 : 0;
#endif
}
static void PortModeSize(int* w, int* h);  // the video modes, below
extern "C" void PortApplyFullscreenPreference();  // below
RwBool RwEngineStart() {
#ifdef RW_GL3
    // Antialiasing is fixed at start: the window's GL context is multisampled (GTA_MSAA=2/4/8). The game's own menu
    // setting (RwD3D9ChangeMultiSamplingLevels) does not change it: that needs a multisampled back buffer the port resolves.
    if (const char* msaa = getenv("GTA_MSAA")) rw::Engine::setMultiSamplingLevels((uint32_t)atoi(msaa));
#endif
    if (!rw::Engine::start()) return 0;
    // the TXDs hold D3D9 rasters: a native read gives the running driver's raster in RW (librw: GTA.md)
    rw::Texture::convertNativeOnRead = rw::platform != rw::PLATFORM_NULL && rw::platform != rw::PLATFORM_D3D9;
    gPortRwGlobals.dOpenDevice.zBufferNear = rw::im2d::GetNearZ();
    gPortRwGlobals.dOpenDevice.zBufferFar = rw::im2d::GetFarZ();
#ifdef RW_GL3
    // RW's D3D9 driver creates its device at engine start; the port's draws on librw's GL context
    if (gPortWindowSlot && *gPortWindowSlot) {
        int w = 0, h = 0;
        PortModeSize(&w, &h);
        if (w) SDL_SetWindowSize(*gPortWindowSlot, w, h);
        PortApplyFullscreenPreference();  // the window exists now: the saved choice, or fullscreen
        SDL_SyncWindow(*gPortWindowSlot);
        SDL_GetWindowSizeInPixels(*gPortWindowSlot, &w, &h);
        gDevice = port::d3d::CreateDevice(*gPortWindowSlot, w, h);
    }
#endif
    PortD3D9RenderStateOpen();  // RW's driver sets its default states when it opens (0x831310)
    PortPipelineDeviceOpen();   // and its light state (0x78a5e0)
    return 1;
}
RwBool RwEngineStop() {
#ifdef RW_GL3
    if (port::d3d::Device* d = port::d3d::TheDevice()) d->Release();
    gDevice = nullptr;
#endif
    rw::Engine::stop();
    return 1;
}
RwBool RwEngineClose() { rw::Engine::close(); return 1; }
RwBool RwEngineTerm() {
    rw::Engine::term();
    gRwEngineInstance = nullptr;
    return 1;
}

// ---- streams ----
// rwSTREAMFILE: a FILE* from RwOsGetFileInterface()->fopen
class PortStdioStream : public rw::Stream {
public:
    FILE* f;
    explicit PortStdioStream(FILE* file) : f(file) {}
    void close() override {}  // the caller's file: RwStreamClose leaves it open, as RW does
    uint32_t write8(const void* d, uint32_t n) override { return (uint32_t)fwrite(d, 1, n, f); }
    uint32_t read8(void* d, uint32_t n) override { return (uint32_t)fread(d, 1, n, f); }
    void seek(int32_t off, int32_t whence) override { fseek(f, off, whence); }
    uint32_t tell() override { return (uint32_t)ftell(f); }
    bool eof() override { return feof(f) != 0; }
};
// rwSTREAMCUSTOM: the caller's callbacks
class PortCustomStream : public rw::Stream {
public:
    RwStreamCustom cb;
    uint32_t pos = 0;
    explicit PortCustomStream(const RwStreamCustom* c) : cb(*c) {}
    void close() override { if (cb.sfnclose) cb.sfnclose(cb.data); }
    uint32_t write8(const void* d, uint32_t n) override {
        if (!cb.sfnwrite(cb.data, d, n)) return 0;
        pos += n;
        return n;
    }
    uint32_t read8(void* d, uint32_t n) override {
        uint32_t r = cb.sfnread(cb.data, d, n);
        pos += r;
        return r;
    }
    void seek(int32_t off, int32_t whence) override {
        if (whence != 1 || off < 0) GTA_PORT_TODO("custom RwStream: only forward skips");
        cb.sfnskip(cb.data, (RwUInt32)off);
        pos += off;
    }
    uint32_t tell() override { return pos; }
    bool eof() override { return false; }
};

RwStream* _rwStreamInitialize(RwStream* stream, RwBool rwOwned, RwStreamType type, RwStreamAccessType accessType, const void* pData) {
    rw::Stream* impl = nullptr;
    switch (type) {
    case rwSTREAMFILENAME: {
        const char* mode = accessType == rwSTREAMREAD ? "rb" : accessType == rwSTREAMWRITE ? "wb" : "ab";
        rw::StreamFile* f = new rw::StreamFile;
        if (!f->open(port::Path((const char*)pData).c_str(), mode)) {
            delete f;
            return nullptr;
        }
        impl = f;
        break;
    }
    case rwSTREAMMEMORY: {
        const RwMemory* m = (const RwMemory*)pData;
        rw::StreamMemory* s = new rw::StreamMemory;
        // read: the block; write/append: the block is the buffer, its length the capacity
        s->open((uint8_t*)m->start, accessType == rwSTREAMWRITE ? 0 : m->length, m->length);
        if (accessType == rwSTREAMAPPEND) s->seek((int32_t)m->length, 0);
        impl = s;
        break;
    }
    case rwSTREAMFILE: impl = new PortStdioStream((FILE*)pData); break;
    case rwSTREAMCUSTOM: impl = new PortCustomStream((const RwStreamCustom*)pData); break;
    default: return nullptr;
    }
    stream->type = type;
    stream->accessType = accessType;
    stream->impl = impl;
    stream->rwOwned = rwOwned;
    return stream;
}
RwStream* RwStreamOpen(RwStreamType type, RwStreamAccessType accessType, const void* pData) {
    RwStream* s = (RwStream*)malloc(sizeof(RwStream));
    if (!_rwStreamInitialize(s, 1, type, accessType, pData)) {
        free(s);
        return nullptr;
    }
    return s;
}
RwBool RwStreamClose(RwStream* stream, void* pData) {
    // Already closed: the streaming code's one memory stream (0x95c4a4) is initialised and closed again by a
    // load nested in another (ConvertBufferToObject_40d890), so the outer close finds it closed. RW's close of
    // a stream it does not own touches nothing, so this is harmless there.
    if (!stream->impl) {
        static bool logged;
        if (!logged) fprintf(stderr, "[port] RwStreamClose: stream %p was already closed (a nested load)\n", (void*)stream);
        logged = true;
        return 1;
    }
    if (stream->type == rwSTREAMMEMORY && stream->accessType != rwSTREAMREAD && pData) {
        rw::StreamMemory* s = (rw::StreamMemory*)stream->impl;
        RwMemory* m = (RwMemory*)pData;  // RW hands back the block and the length written
        m->start = s->data;
        m->length = s->length;
    }
    stream->impl->close();
    delete stream->impl;
    stream->impl = nullptr;
    if (stream->rwOwned) free(stream);
    return 1;
}
RwUInt32 RwStreamRead(RwStream* stream, void* buffer, RwUInt32 length) { return stream->impl->read8(buffer, length); }
RwStream* RwStreamWrite(RwStream* stream, const void* buffer, RwUInt32 length) {
    return stream->impl->write8(buffer, length) == length ? stream : nullptr;
}
RwStream* RwStreamSkip(RwStream* stream, RwUInt32 offset) {
    stream->impl->seek((int32_t)offset, 1);
    return stream;
}
RwBool RwStreamFindChunk(RwStream* stream, RwUInt32 type, RwUInt32* lengthOut, RwUInt32* versionOut) {
    return rw::findChunk(stream->impl, type, lengthOut, versionOut) ? 1 : 0;
}
RwStream* RwStreamReadChunkHeaderInfo(RwStream* stream, RwChunkHeaderInfo* info) {
    rw::ChunkHeaderInfo h;
    if (!rw::readChunkHeaderInfo(stream->impl, &h)) return nullptr;
    info->type = (int)h.type;
    info->length = (int)h.length;
    info->version = (int)h.version;
    info->buildNum = (int)h.build;
    info->isComplex = 0;  // RW sets it for container chunks; the game does not read it
    return stream;
}
RwStream* _rwStreamWriteVersionedChunkHeader(RwStream* stream, RwInt32 type, RwInt32 size, RwUInt32 version, RwUInt32 buildNum) {
    uint32_t h[3] = {(uint32_t)type, (uint32_t)size, rw::libraryIDPack((int)version, (int)buildNum)};
    return stream->impl->write32(h, sizeof(h)) == sizeof(h) ? stream : nullptr;
}

// RwOsGetFileInterface: the C library, Windows paths mapped (platform.h)
static void* FileExist(const char* name) {
    FILE* f = fopen(port::Path(name).c_str(), "rb");
    if (f) fclose(f);
    return f ? (void*)1 : nullptr;
}
static void* FileOpen(const char* path, const char* mode) { return fopen(port::Path(path).c_str(), mode); }
static void FileClose(void* f) { fclose((FILE*)f); }
static unsigned FileRead(void* b, unsigned s, unsigned n, void* f) { return (unsigned)fread(b, s, n, (FILE*)f); }
static unsigned FileWrite(const void* b, unsigned s, unsigned n, void* f) { return (unsigned)fwrite(b, s, n, (FILE*)f); }
static int FileGets(char* b, int n, void* f) { return fgets(b, n, (FILE*)f) != nullptr; }
static int FilePuts(const char* b, void* f) { return fputs(b, (FILE*)f); }
static int FileEof(void* f) { return feof((FILE*)f); }
static int FileSeek(void* f, int off, int whence) { return fseek((FILE*)f, off, whence); }
static int FileFlush(void* f) { return fflush((FILE*)f); }
static int FileTell(void* f) { return (int)ftell((FILE*)f); }
static RwFileFunctions gPortFileFunctions = {FileExist, FileOpen,  FileClose, FileRead,  FileWrite, FileGets,
                                             FilePuts,  FileEof,   FileSeek,  FileFlush, FileTell};
RwFileFunctions* RwOsGetFileInterface(void) { return &gPortFileFunctions; }

// ---- vectors, matrices ----
RwReal RwV3dLength(const RwV3d* in) { return rw::length(*V(in)); }
RwReal RwV3dNormalize(RwV3d* out, const RwV3d* in) {
    RwReal len = RwV3dLength(in);
    if (len > 0.0f) *V(out) = rw::scale(*V(in), 1.0f / len);
    else *out = *in;
    return len;
}
RwV3d* RwV3dTransformPoint(RwV3d* out, const RwV3d* in, const RwMatrix* m) {
    rw::V3d::transformPoints(V(out), V(in), 1, M(m));
    return out;
}
RwV3d* RwV3dTransformPoints(RwV3d* out, const RwV3d* in, RwInt32 n, const RwMatrix* m) {
    rw::V3d::transformPoints(V(out), V(in), n, M(m));
    return out;
}
RwV3d* RwV3dTransformVector(RwV3d* out, const RwV3d* in, const RwMatrix* m) {
    rw::V3d::transformVectors(V(out), V(in), 1, M(m));
    return out;
}
RwV3d* RwV3dTransformVectors(RwV3d* out, const RwV3d* in, RwInt32 n, const RwMatrix* m) {
    rw::V3d::transformVectors(V(out), V(in), n, M(m));
    return out;
}
RwMatrix* RwMatrixCreate(void) { return (RwMatrix*)rw::Matrix::create(); }
RwBool RwMatrixDestroy(RwMatrix* m) { M(m)->destroy(); return 1; }
RwMatrix* RwMatrixUpdate(RwMatrix* m) { M(m)->update(); return m; }
RwMatrix* RwMatrixMultiply(RwMatrix* out, const RwMatrix* a, const RwMatrix* b) {
    rw::Matrix::mult(M(out), M(a), M(b));
    return out;
}
RwMatrix* RwMatrixInvert(RwMatrix* out, const RwMatrix* in) {
    rw::Matrix::invert(M(out), M(in));
    return out;
}
RwMatrix* RwMatrixRotate(RwMatrix* m, const RwV3d* axis, RwReal angle, RwOpCombineType op) {
    M(m)->rotate(V(axis), angle, (rw::CombineOp)op);  // degrees in both
    return m;
}
RwMatrix* RwMatrixScale(RwMatrix* m, const RwV3d* scale, RwOpCombineType op) {
    M(m)->scale(V(scale), (rw::CombineOp)op);
    return m;
}
RwMatrix* RwMatrixTranslate(RwMatrix* m, const RwV3d* t, RwOpCombineType op) {
    M(m)->translate(V(t), (rw::CombineOp)op);
    return m;
}
RwMatrix* RwMatrixTransform(RwMatrix* m, const RwMatrix* t, RwOpCombineType op) {
    M(m)->transform(M(t), (rw::CombineOp)op);
    return m;
}

// ---- frames ----
static rw::Frame* F(RwFrame* f) { return (rw::Frame*)f; }
RwFrame* RwFrameCreate(void) { return (RwFrame*)rw::Frame::create(); }
RwBool RwFrameDestroy(RwFrame* f) { F(f)->destroy(); return 1; }
// RW 3.6 (0x8247c0) leaves each source frame's root (+0xa0) pointing at its clone: the clump merge of
// LoadClumpFromStream (0x547320) puts the atomics on frame->root. librw's cloneHierarchy purges those links.
RwFrame* RwFrameCloneHierarchy(RwFrame* root) { return (RwFrame*)F(root)->cloneAndLink(); }
RwFrame* RwFrameUpdateObjects(RwFrame* f) { F(f)->updateObjects(); return f; }
RwMatrix* RwFrameGetLTM(RwFrame* f) { return (RwMatrix*)F(f)->getLTM(); }
RwFrame* RwFrameAddChild(RwFrame* parent, RwFrame* child) { F(parent)->addChild(F(child)); return parent; }
RwFrame* RwFrameRemoveChild(RwFrame* child) { F(child)->removeChild(); return child; }
RwFrame* RwFrameForAllChildren(RwFrame* f, RwFrameCallBack cb, void* data) {
    F(f)->forAllChildren((rw::Frame::Callback)cb, data);
    return f;
}
RwFrame* RwFrameForAllObjects(RwFrame* f, RwObjectCallBack cb, void* data) {
    FORLIST(lnk, F(f)->objectList)
        if (!cb((RwObject*)rw::ObjectWithFrame::fromFrame(lnk), data)) break;
    return f;
}
RwFrame* RwFrameTranslate(RwFrame* f, const RwV3d* v, RwOpCombineType op) {
    F(f)->translate(V(v), (rw::CombineOp)op);
    return f;
}
RwFrame* RwFrameRotate(RwFrame* f, const RwV3d* axis, RwReal angle, RwOpCombineType op) {
    F(f)->rotate(V(axis), angle, (rw::CombineOp)op);
    return f;
}
RwFrame* RwFrameTransform(RwFrame* f, const RwMatrix* m, RwOpCombineType op) {
    F(f)->transform(M(m), (rw::CombineOp)op);
    return f;
}
RwFrame* RwFrameSetIdentity(RwFrame* f) {
    F(f)->matrix.setIdentity();
    F(f)->updateObjects();
    return f;
}
RwFrame* RwFrameOrthoNormalize(RwFrame* f) {
    // librw has none. Keeps `at`, rebuilds `right` and `up` from it (not RW's exact arithmetic).
    rw::Matrix& m = F(f)->matrix;
    rw::V3d at = rw::normalize(m.at);
    rw::V3d right = rw::normalize(rw::cross(m.up, at));
    m.up = rw::cross(at, right);
    m.right = right;
    m.at = at;
    m.update();
    F(f)->updateObjects();
    return f;
}
void _rwObjectHasFrameSetFrame(void* object, RwFrame* f) { ((rw::ObjectWithFrame*)object)->setFrame(F(f)); }

// ---- cameras ----
static rw::Camera* C(RwCamera* c) { return (rw::Camera*)c; }
RwCamera* RwCameraCreate(void) { return (RwCamera*)rw::Camera::create(); }
RwCamera* RwCameraBeginUpdate(RwCamera* c) {
    C(c)->beginUpdate();
#ifdef RW_GL3
    port::d3d::OnCameraBeginUpdate(C(c));  // RW's D3D9 driver: view, projection, viewport
#endif
    gRwEngineInstance->curCamera = c;
    gRwEngineInstance->curWorld = C(c)->world;  // RpWorld's camera begin-update
    gRwEngineInstance->renderFrame++;
    return c;
}
RwCamera* RwCameraEndUpdate(RwCamera* c) {
    C(c)->endUpdate();
    gRwEngineInstance->curCamera = nullptr;
    return c;
}
RwCamera* RwCameraSetNearClipPlane(RwCamera* c, RwReal z) { C(c)->setNearPlane(z); return c; }
RwCamera* RwCameraSetFarClipPlane(RwCamera* c, RwReal z) { C(c)->setFarPlane(z); return c; }
RwCamera* RwCameraClear(RwCamera* c, RwRGBA* colour, RwInt32 mode) {
    C(c)->clear((rw::RGBA*)colour, (uint32_t)mode);
    return c;
}
RwCamera* RwCameraSetProjection(RwCamera* c, RwCameraProjection p) { C(c)->setProjection(p); return c; }
RwCamera* RwCameraSetViewWindow(RwCamera* c, const RwV2d* w) { C(c)->setViewWindow((const rw::V2d*)w); return c; }

// ---- immediate mode ----
// RwIm2DRenderLine: the game's (src/RenderWare/RwHelpers.cpp, 0x761d30), through fpIm2DRenderLine above
void* RwIm3DTransform(RwIm3DVertex* v, RwUInt32 n, RwMatrix* ltm, RwUInt32 flags) {
    rw::im3d::Transform(v, (int32_t)n, M(ltm), flags);  // rwIM3D_* flags have librw's values
    return v;
}
RwBool RwIm3DEnd(void) { rw::im3d::End(); return 1; }
RwBool RwIm3DRenderIndexedPrimitive(RwPrimitiveType type, RwImVertexIndex* idx, RwInt32 n) {
    return Im3DRenderIndexedPrimitive(type, idx, n);
}
RwBool RwIm3DRenderPrimitive(RwPrimitiveType type) { return Im3DRenderPrimitive(type); }
RwBool RwIm3DRenderLine(RwInt32 a, RwInt32 b) { return Im3DRenderLine(a, b); }

// ---- textures, dictionaries ----
static rw::Texture* T(RwTexture* t) { return (rw::Texture*)t; }
static rw::TexDictionary* D(const RwTexDictionary* d) { return (rw::TexDictionary*)d; }
RwTextureCallBackFind RwTextureGetFindCallBack(void) { return (RwTextureCallBackFind)rw::Texture::findCB; }
RwTexture* RwTextureCreate(RwRaster* r) { return (RwTexture*)rw::Texture::create((rw::Raster*)r); }
RwBool RwTextureDestroy(RwTexture* t) { T(t)->destroy(); return 1; }  // reference counted in both
RwTexture* RwTextureSetRaster(RwTexture* t, RwRaster* r) { T(t)->raster = (rw::Raster*)r; return t; }
RwTexture* RwTextureSetName(RwTexture* t, const RwChar* name) {
    strncpy(T(t)->name, name, sizeof(T(t)->name) - 1);
    T(t)->name[sizeof(T(t)->name) - 1] = 0;
    return t;
}
RwTexture* RwTextureRead(const RwChar* name, const RwChar* mask) { return (RwTexture*)rw::Texture::read(name, mask); }
RwTexDictionary* RwTexDictionaryCreate(void) { return (RwTexDictionary*)rw::TexDictionary::create(); }
RwBool RwTexDictionaryDestroy(RwTexDictionary* d) { D(d)->destroy(); return 1; }
RwTexture* RwTexDictionaryAddTexture(RwTexDictionary* d, RwTexture* t) { D(d)->add(T(t)); return t; }
RwTexture* RwTexDictionaryRemoveTexture(RwTexture* t) {
    if (T(t)->dict) T(t)->dict->remove(T(t));
    return t;
}
RwTexture* RwTexDictionaryFindNamedTexture(RwTexDictionary* d, const RwChar* name) {
    if (getenv("GTA_MATFXCHECK") && !malloc_size(d)) {  // debug: a dictionary that is not a live heap block
        fprintf(stderr, "[port] TXD %p is not a heap block (current %p), finding %s\n", (void*)d,
                (void*)rw::TexDictionary::getCurrent(), name);
        abort();
    }
    return (RwTexture*)D(d)->find(name);
}
RwTexDictionary* RwTexDictionarySetCurrent(RwTexDictionary* d) {
    rw::TexDictionary::setCurrent(D(d));
    return d;
}
RwTexDictionary* RwTexDictionaryGetCurrent(void) { return (RwTexDictionary*)rw::TexDictionary::getCurrent(); }
const RwTexDictionary* RwTexDictionaryForAllTextures(const RwTexDictionary* d, RwTextureCallBack cb, void* data) {
    FORLIST(lnk, D(d)->textures)  // FORLIST keeps the next link: the callback may remove the texture
        if (!cb((RwTexture*)rw::Texture::fromDict(lnk), data)) break;
    return d;
}

// ---- rasters, images ----
static rw::Raster* R(RwRaster* r) { return (rw::Raster*)r; }
static rw::Image* I(RwImage* i) { return (rw::Image*)i; }
RwRaster* RwRasterCreate(RwInt32 w, RwInt32 h, RwInt32 depth, RwInt32 flags) {
    return (RwRaster*)rw::Raster::create(w, h, depth, flags);  // type | format: RW's bits in both
}
// RW's D3D9 driver locks an 8888 / 888 raster as D3DFMT_A8R8G8B8 / X8R8G8B8: 4 bytes a pixel, B G R A in memory
// (0x5f1950 steps 4 bytes a pixel through the vehicle grunge texture). librw's GL3 rasters hold R G B (A), 3 bytes a
// pixel for 888, bottom row first: the game gets a copy in the D3D9 layout (rows top first), written back at the unlock when the lock can write.
static bool PortD3DLayoutLock(rw::Raster* ras) {
    if (rw::platform != rw::PLATFORM_GL3) return false;
    if (ras->type != rw::Raster::NORMAL && ras->type != rw::Raster::TEXTURE && ras->type != rw::Raster::CAMERATEXTURE) return false;
    int f = ras->format & 0xf00;
    return f == rw::Raster::C8888 || f == rw::Raster::C888;
}
RwUInt8* RwRasterLock(RwRaster* r, RwUInt8 level, RwInt32 mode) {
    PortRasterExt& e = RasterExt(r);
    e.lockedLevel = level;
    e.lockMode = mode;
    e.shadow = nullptr;
    rw::Raster* ras = R(r);
    uint8_t* px = ras->lock(level, mode);  // rwRASTERLOCK* have librw's values
    if (!px || !PortD3DLayoutLock(ras) || ras->width <= 0) return px;
    int bpp = ras->stride / ras->width;
    if (bpp != 3 && bpp != 4) return px;
    int w = ras->width, h = ras->height;
    uint8_t* d3d = (uint8_t*)malloc((size_t)w * h * 4);
    for (int y = 0; y < h; y++) {
        const uint8_t* s = px + (size_t)(h - 1 - y) * ras->stride;  // librw's GL rows run bottom to top, D3D's top to bottom
        uint8_t* o = d3d + (size_t)y * w * 4;
        for (int x = 0; x < w; x++, s += bpp, o += 4) {
            o[0] = s[2];
            o[1] = s[1];
            o[2] = s[0];
            o[3] = bpp == 4 ? s[3] : 0xff;
        }
    }
    e.shadow = d3d;
    e.lockedPixels = px;
    e.lockedStride = ras->stride;
    ras->stride = w * 4;
    ras->pixels = d3d;
    return d3d;
}
RwRaster* RwRasterUnlock(RwRaster* r) {
    PortRasterExt& e = RasterExt(r);
    rw::Raster* ras = R(r);
    if (e.shadow) {
        int w = ras->width, h = ras->height, bpp = e.lockedStride / w;
        if (e.lockMode & rw::Raster::LOCKWRITE)
            for (int y = 0; y < h; y++) {
                const uint8_t* s = e.shadow + (size_t)y * w * 4;
                uint8_t* o = e.lockedPixels + (size_t)(h - 1 - y) * e.lockedStride;
                for (int x = 0; x < w; x++, s += 4, o += bpp) {
                    o[0] = s[2];
                    o[1] = s[1];
                    o[2] = s[0];
                    if (bpp == 4) o[3] = s[3];
                }
            }
        ras->stride = e.lockedStride;
        ras->pixels = e.lockedPixels;
        free(e.shadow);
        e.shadow = nullptr;
    }
    ras->unlock(e.lockedLevel);
    return r;
}
RwUInt8* RwRasterLockPalette(RwRaster* r, RwInt32 mode) { return R(r)->lockPalette(mode); }
RwRaster* RwRasterUnlockPalette(RwRaster* r) { R(r)->unlockPalette(); return r; }
RwRaster* RwRasterPushContext(RwRaster* r) { return (RwRaster*)rw::Raster::pushContext(R(r)); }
RwRaster* RwRasterPopContext(void) { return (RwRaster*)rw::Raster::popContext(); }
RwInt32 RwRasterGetNumLevels(RwRaster* r) { return R(r)->getNumLevels(); }
RwRaster* RwRasterRenderFast(RwRaster* r, RwInt32 x, RwInt32 y) { return R(r)->renderFast(x, y) ? r : nullptr; }
RwRaster* RwRasterSetFromImage(RwRaster* r, RwImage* i) { return (RwRaster*)R(r)->setFromImage(I(i)); }
RwImage* RwImageCreate(RwInt32 w, RwInt32 h, RwInt32 depth) { return (RwImage*)rw::Image::create(w, h, depth); }
RwBool RwImageDestroy(RwImage* i) { I(i)->destroy(); return 1; }
RwImage* RwImageAllocatePixels(RwImage* i) { I(i)->allocate(); return i; }
RwImage* RwImageSetFromRaster(RwImage* i, RwRaster* r) {
    // RW fills the caller's image; librw makes a new one: copy when the shapes agree
    rw::Image* t = R(r)->toImage();
    if (!t) return nullptr;
    rw::Image* d = I(i);
    if (t->width != d->width || t->height != d->height || t->depth != d->depth)
        GTA_PORT_TODO("RwImageSetFromRaster into an image of another shape or depth");
    for (int y = 0; y < d->height; y++) memcpy(d->pixels + y * d->stride, t->pixels + y * t->stride, (size_t)d->width * d->bpp);
    if (d->palette && t->palette) memcpy(d->palette, t->palette, (size_t)(1 << d->depth) * 4);
    t->destroy();
    return i;
}
RwImage* RwImageFindRasterFormat(RwImage* i, RwInt32 type, RwInt32* w, RwInt32* h, RwInt32* depth, RwInt32* format) {
    return rw::Raster::imageFindRasterFormat(I(i), type, w, h, depth, format) ? i : nullptr;
}

// ---- atomics, clumps (rpworld.h) ----
static rw::Atomic* A(const RpAtomic* a) { return (rw::Atomic*)a; }
static rw::Clump* K(RpClump* c) { return (rw::Clump*)c; }
static rw::Geometry* G(const RpGeometry* g) { return (rw::Geometry*)g; }
RpAtomic* RpAtomicCreate(void) { return (RpAtomic*)rw::Atomic::create(); }
RwBool RpAtomicDestroy(RpAtomic* a) { A(a)->destroy(); return 1; }
RpAtomic* RpAtomicClone(RpAtomic* a) { return (RpAtomic*)A(a)->clone(); }
RpAtomic* RpAtomicSetFrame(RpAtomic* a, RwFrame* f) { A(a)->setFrame(F(f)); return a; }
RpAtomic* RpAtomicSetGeometry(RpAtomic* a, RpGeometry* g, RwUInt32 flags) { A(a)->setGeometry(G(g), flags); return a; }
RpAtomic* RpAtomicResyncSphere(RpAtomic* a) {
    // 0x77d9e0 interpolates the sphere between the interpolator's two morph targets; librw atomics have one
    rw::Geometry* g = A(a)->geometry;
    if (g) A(a)->boundingSphere = g->morphTargets[0].boundingSphere;
    return a;
}
RpClump* RpClumpCreate(void) { return (RpClump*)rw::Clump::create(); }
RwBool RpClumpDestroy(RpClump* c) { K(c)->destroy(); return 1; }
RpClump* RpClumpClone(RpClump* c) { return (RpClump*)K(c)->clone(); }
RpClump* RpClumpAddAtomic(RpClump* c, RpAtomic* a) { K(c)->addAtomic(A(a)); return c; }
RpClump* RpClumpRemoveAtomic(RpClump* c, RpAtomic* a) { K(c)->removeAtomic(A(a)); return c; }
RwInt32 RpClumpGetNumAtomics(RpClump* c) { return K(c)->countAtomics(); }
RpClump* RpClumpRender(RpClump* c) { K(c)->render(); return c; }
RpClump* RpClumpForAllAtomics(RpClump* c, RpAtomicCallBack cb, void* data) {
    FORLIST(lnk, K(c)->atomics)  // the next link is kept: the callback may remove or destroy the atomic
        if (!cb((RpAtomic*)rw::Atomic::fromClump(lnk), data)) break;
    return c;
}
RpClump* RpClumpStreamRead(RwStream* s) { return (RpClump*)rw::Clump::streamRead(s->impl); }
RpWorld* RpWorldAddCamera(RpWorld* w, RwCamera* c) { ((rw::World*)w)->addCamera(C(c)); return w; }

// ---- geometry, materials, lights ----
static rw::Material* T2(const RpMaterial* m) { return (rw::Material*)m; }
RpGeometry* RpGeometryCreate(RwInt32 numVert, RwInt32 numTriangles, RwUInt32 format) {
    return (RpGeometry*)rw::Geometry::create(numVert, numTriangles, format);  // rpGEOMETRY* flags: RW's bits
}
RwBool RpGeometryDestroy(RpGeometry* g) { G(g)->destroy(); return 1; }
RpGeometry* RpGeometryLock(RpGeometry* g, RwInt32 mode) { G(g)->lock(mode); return g; }
RpGeometry* RpGeometryUnlock(RpGeometry* g) { G(g)->unlock(); return g; }
RpGeometry* RpGeometryForAllMaterials(RpGeometry* g, RpMaterialCallBack cb, void* data) {
    rw::MaterialList& ml = G(g)->matList;
    for (int32_t i = 0; i < ml.numMaterials; i++) {
        if (getenv("GTA_MATFXCHECK") && !malloc_size(ml.materials[i])) {
            fprintf(stderr, "[port] MATLIST bad material %d/%d %p in geometry %p (list %p space %d)\n", i, ml.numMaterials,
                    (void*)ml.materials[i], (void*)g, (void*)ml.materials, ml.space);
            abort();
        }
        if (!cb((RpMaterial*)ml.materials[i], data)) break;
    }
    return g;
}
const RpGeometry* RpGeometryTriangleSetVertexIndices(const RpGeometry* g, RpTriangle* t, RwUInt16 a, RwUInt16 b, RwUInt16 c) {
    rw::Triangle* tri = (rw::Triangle*)t;
    tri->v[0] = a;
    tri->v[1] = b;
    tri->v[2] = c;
    return g;
}
RpGeometry* RpGeometryTriangleSetMaterial(RpGeometry* g, RpTriangle* t, RpMaterial* m) {
    rw::MaterialList& ml = G(g)->matList;
    int32_t idx = -1;
    for (int32_t i = 0; i < ml.numMaterials; i++)
        if (ml.materials[i] == T2(m)) idx = i;
    if (idx < 0) idx = ml.appendMaterial(T2(m));
    if (idx < 0) return nullptr;
    ((rw::Triangle*)t)->matId = (uint16_t)idx;
    return g;
}
RpMaterial* RpGeometryTriangleGetMaterial(const RpGeometry* g, const RpTriangle* t) {
    const rw::MaterialList& ml = ((const rw::Geometry*)g)->matList;
    uint16_t idx = ((const rw::Triangle*)t)->matId;
    return idx < ml.numMaterials ? (RpMaterial*)ml.materials[idx] : nullptr;
}

// ---- plugins (rwplcore.h): the game's plugins on librw's plugin lists. The object callbacks have librw's
// shape. The stream callbacks take an RwStream (port_RwStream.h): librw calls a thunk with its rw::Stream, and
// the thunk wraps it. librw passes no context, so each registration takes one thunk of a fixed pool. ----
namespace {
struct StreamCallbacks {
    RwPluginDataChunkReadCallBack read;
    RwPluginDataChunkWriteCallBack write;
    RwPluginDataChunkGetSizeCallBack getSize;
};
const int kMaxStreamPlugins = 32;
StreamCallbacks gStreamPlugins[kMaxStreamPlugins];
int gNumStreamPlugins;
RwStream WrapStream(rw::Stream* s) {
    RwStream w = {};
    w.type = rwSTREAMCUSTOM;  // RwStreamRead & co. only use impl
    w.impl = s;
    return w;
}
template <int N> rw::Stream* ReadThunk(rw::Stream* s, int32_t len, void* object, int32_t offset, int32_t size) {
    RwStream w = WrapStream(s);
    return gStreamPlugins[N].read(&w, len, object, offset, size) ? s : nullptr;
}
template <int N> rw::Stream* WriteThunk(rw::Stream* s, int32_t len, void* object, int32_t offset, int32_t size) {
    RwStream w = WrapStream(s);
    return gStreamPlugins[N].write(&w, len, object, offset, size) ? s : nullptr;
}
template <int N> int32_t GetSizeThunk(void* object, int32_t offset, int32_t size) {
    return gStreamPlugins[N].getSize(object, offset, size);
}
struct Thunks {
    rw::StreamRead read;
    rw::StreamWrite write;
    rw::StreamGetSize getSize;
};
template <int... N> constexpr std::array<Thunks, sizeof...(N)> MakeThunks(std::integer_sequence<int, N...>) {
    return {{{ReadThunk<N>, WriteThunk<N>, GetSizeThunk<N>}...}};
}
constexpr std::array<Thunks, kMaxStreamPlugins> kThunks = MakeThunks(std::make_integer_sequence<int, kMaxStreamPlugins>());
template <class T>
RwInt32 RegisterStream(RwUInt32 id, RwPluginDataChunkReadCallBack read, RwPluginDataChunkWriteCallBack write,
                       RwPluginDataChunkGetSizeCallBack getSize) {
    if (gNumStreamPlugins == kMaxStreamPlugins) {
        GTA_PORT_TODO("rw: more than 32 stream plugins (rwapi.cpp kMaxStreamPlugins)");
        return -1;
    }
    int n = gNumStreamPlugins++;
    gStreamPlugins[n] = {read, write, getSize};
    const Thunks& t = kThunks[n];
    return T::registerPluginStream(id, read ? t.read : nullptr, write ? t.write : nullptr, getSize ? t.getSize : nullptr);
}
template <class T>
RwInt32 RegisterObject(RwInt32 size, RwUInt32 id, RwPluginObjectConstructor ctor, RwPluginObjectDestructor dtor,
                       RwPluginObjectCopy copy) {
    RwInt32 off = T::registerPlugin(size, id, (rw::Constructor)ctor, (rw::Destructor)dtor, (rw::CopyConstructor)copy);
    if (getenv("GTA_PLUGINLOG"))
        fprintf(stderr, "[port] plugin %s id 0x%x size %d -> offset %d (object %d bytes)\n", typeid(T).name(), id, size,
                off, T::s_plglist.size);
    return off;
}
}  // namespace
RwInt32 RpAtomicRegisterPlugin(RwInt32 size, RwUInt32 id, RwPluginObjectConstructor c, RwPluginObjectDestructor d, RwPluginObjectCopy cp) {
    return RegisterObject<rw::Atomic>(size, id, c, d, cp);
}
RwInt32 RpClumpRegisterPlugin(RwInt32 size, RwUInt32 id, RwPluginObjectConstructor c, RwPluginObjectDestructor d, RwPluginObjectCopy cp) {
    return RegisterObject<rw::Clump>(size, id, c, d, cp);
}
RwInt32 RpGeometryRegisterPlugin(RwInt32 size, RwUInt32 id, RwPluginObjectConstructor c, RwPluginObjectDestructor d, RwPluginObjectCopy cp) {
    return RegisterObject<rw::Geometry>(size, id, c, d, cp);
}
RwInt32 RpMaterialRegisterPlugin(RwInt32 size, RwUInt32 id, RwPluginObjectConstructor c, RwPluginObjectDestructor d, RwPluginObjectCopy cp) {
    return RegisterObject<rw::Material>(size, id, c, d, cp);
}
RwInt32 RwFrameRegisterPlugin(RwInt32 size, RwUInt32 id, RwPluginObjectConstructor c, RwPluginObjectDestructor d, RwPluginObjectCopy cp) {
    return RegisterObject<rw::Frame>(size, id, c, d, cp);
}
RwInt32 RwTexDictionaryRegisterPlugin(RwInt32 size, RwUInt32 id, RwPluginObjectConstructor c, RwPluginObjectDestructor d, RwPluginObjectCopy cp) {
    return RegisterObject<rw::TexDictionary>(size, id, c, d, cp);
}
RwInt32 RpAtomicRegisterPluginStream(RwUInt32 id, RwPluginDataChunkReadCallBack r, RwPluginDataChunkWriteCallBack w, RwPluginDataChunkGetSizeCallBack g) {
    return RegisterStream<rw::Atomic>(id, r, w, g);
}
RwInt32 RpClumpRegisterPluginStream(RwUInt32 id, RwPluginDataChunkReadCallBack r, RwPluginDataChunkWriteCallBack w, RwPluginDataChunkGetSizeCallBack g) {
    return RegisterStream<rw::Clump>(id, r, w, g);
}
RwInt32 RpGeometryRegisterPluginStream(RwUInt32 id, RwPluginDataChunkReadCallBack r, RwPluginDataChunkWriteCallBack w, RwPluginDataChunkGetSizeCallBack g) {
    return RegisterStream<rw::Geometry>(id, r, w, g);
}
RwInt32 RpMaterialRegisterPluginStream(RwUInt32 id, RwPluginDataChunkReadCallBack r, RwPluginDataChunkWriteCallBack w, RwPluginDataChunkGetSizeCallBack g) {
    return RegisterStream<rw::Material>(id, r, w, g);
}
RwInt32 RwFrameRegisterPluginStream(RwUInt32 id, RwPluginDataChunkReadCallBack r, RwPluginDataChunkWriteCallBack w, RwPluginDataChunkGetSizeCallBack g) {
    return RegisterStream<rw::Frame>(id, r, w, g);
}

const RpMorphTarget* RpMorphTargetCalcBoundingSphere(const RpMorphTarget* mt, RwSphere* sphere) {
    rw::Sphere s = ((const rw::MorphTarget*)mt)->calculateBoundingSphere();
    memcpy(sphere, &s, sizeof(s));
    return mt;
}
RpMaterial* RpMaterialCreate(void) { return (RpMaterial*)rw::Material::create(); }
RwBool RpMaterialDestroy(RpMaterial* m) { T2(m)->destroy(); return 1; }
RpMaterial* RpMaterialSetTexture(RpMaterial* m, RwTexture* t) { T2(m)->setTexture(T(t)); return m; }
RpMaterialList* _rpMaterialListDeinitialize(RpMaterialList* ml) { ((rw::MaterialList*)ml)->deinit(); return ml; }
RwInt32 _rpMaterialListAppendMaterial(RpMaterialList* ml, RpMaterial* m) { return ((rw::MaterialList*)ml)->appendMaterial(T2(m)); }
RpMatFXMaterialFlags RpMatFXMaterialGetEffects(const RpMaterial* m) {
    if (getenv("GTA_MATFXCHECK")) {  // debug: a material whose MatFX pointer is not a heap pointer
        uintptr_t fx = *(const uintptr_t*)((const uint8_t*)m + rw::matFXGlobals.materialOffset);
        if (fx && ((fx & 7) || fx >> 47)) {
            fprintf(stderr, "[port] MATFX bad pointer %p in material %p (offset %d):", (void*)fx, (const void*)m,
                    rw::matFXGlobals.materialOffset);
            for (int i = 0; i < (int)rw::Material::s_plglist.size; i += 8)
                fprintf(stderr, "%s%016llx", i % 32 ? " " : "\n  ", *(const unsigned long long*)((const uint8_t*)m + i));
            fprintf(stderr, "\n");
            abort();
        }
    }
    return (RpMatFXMaterialFlags)rw::MatFX::getEffects(T2(m));
}
RpLight* RpLightCreate(RwInt32 type) { return (RpLight*)rw::Light::create(type); }  // rpLIGHT* values: librw's
RpLight* RpLightSetColor(RpLight* l, const RwRGBAReal* c) { ((rw::Light*)l)->setColor(c->red, c->green, c->blue); return l; }

// ---- hierarchical animation, skin ----
static rw::HAnimHierarchy* H(RpHAnimHierarchy* h) { return (rw::HAnimHierarchy*)h; }
RwMatrix* RpHAnimHierarchyGetMatrixArray(RpHAnimHierarchy* h) { return (RwMatrix*)H(h)->matrices; }
RpHAnimHierarchy* RpHAnimFrameGetHierarchy(RwFrame* f) { return (RpHAnimHierarchy*)rw::HAnimData::get(F(f))->hierarchy; }
RwInt32 RpHAnimIDGetIndex(RpHAnimHierarchy* h, RwInt32 id) { return H(h)->getIndex(id); }
RwBool RpHAnimHierarchyUpdateMatrices(RpHAnimHierarchy* h) { H(h)->updateMatrices(); return 1; }
RpAtomic* RpSkinAtomicSetHAnimHierarchy(RpAtomic* a, RpHAnimHierarchy* h) { rw::Skin::setHierarchy(A(a), H(h)); return a; }
RpHAnimHierarchy* RpSkinAtomicGetHAnimHierarchy(const RpAtomic* a) { return (RpHAnimHierarchy*)rw::Skin::getHierarchy(A(a)); }
RpSkin* RpSkinGeometryGetSkin(RpGeometry* g) { return (RpSkin*)rw::Skin::get(G(g)); }
RwUInt32 RpSkinGetNumBones(RpSkin* s) { return (RwUInt32)((rw::Skin*)s)->numBones; }
RwMatrixWeights* RpSkinGetVertexBoneWeights(RpSkin* s) { return (RwMatrixWeights*)((rw::Skin*)s)->weights; }  // 4 floats a vertex in both
const RwMatrix* RpSkinGetSkinToBoneMatrices(RpSkin* s) { return (const RwMatrix*)((rw::Skin*)s)->inverseMatrices; }  // RwMatrix layout, read raw from the file

// ---- animation, dictionaries, images (toolkits) ----
RtAnimAnimation* RtAnimAnimationCreate(RwInt32 typeID, RwInt32 numFrames, RwInt32 flags, RwReal duration) {
    rw::AnimInterpolatorInfo* info = rw::AnimInterpolatorInfo::find(typeID);
    if (!info) GTA_PORT_TODO("RtAnimAnimationCreate: interpolation scheme not registered with librw");
    return (RtAnimAnimation*)rw::Animation::create(info, numFrames, flags, duration);
}
RwBool RtAnimAnimationDestroy(RtAnimAnimation* a) { ((rw::Animation*)a)->destroy(); return 1; }
RwBool RtAnimInterpolatorSetCurrentAnim(RtAnimInterpolator* i, RtAnimAnimation* a) {
    return ((rw::AnimInterpolator*)i)->setCurrentAnim((rw::Animation*)a) ? 1 : 0;
}
RwImage* RtBMPImageRead(const RwChar* name) { return (RwImage*)rw::readBMP(port::Path(name).c_str()); }
// RtDict: the game's only schema is the UV animation dictionary's (librw's UVAnimDictionary)
RtDictSchema* RtDictSchemaSetCurrentDict(RtDictSchema* schema, RtDict* dict) {
    rw::currentUVAnimDictionary = (rw::UVAnimDictionary*)dict;
    return schema;
}
RwBool RtDictDestroy(RtDict* dict) { ((rw::UVAnimDictionary*)dict)->destroy(); return 1; }
RtDict* RtDictSchemaStreamReadDict(RtDictSchema* schema, RwStream* s) {
    (void)schema;
    return (RtDict*)rw::UVAnimDictionary::streamRead(s->impl);
}

// ---- quaternions (rtquat.h; RtQuat = imaginary x, y, z, real w) ----
RwBool RtQuatConvertFromMatrix(RtQuat* q, const RwMatrix* mp) {
    const rw::Matrix* m = M(mp);
    // rows right, up, at of a row-vector matrix: the rotation's trace and the largest diagonal element
    float trace = m->right.x + m->up.y + m->at.z;
    if (trace > 0.0f) {
        float s = sqrtf(trace + 1.0f) * 2.0f;
        q->w = 0.25f * s;
        q->x = (m->up.z - m->at.y) / s;
        q->y = (m->at.x - m->right.z) / s;
        q->z = (m->right.y - m->up.x) / s;
    } else if (m->right.x > m->up.y && m->right.x > m->at.z) {
        float s = sqrtf(1.0f + m->right.x - m->up.y - m->at.z) * 2.0f;
        q->w = (m->up.z - m->at.y) / s;
        q->x = 0.25f * s;
        q->y = (m->up.x + m->right.y) / s;
        q->z = (m->at.x + m->right.z) / s;
    } else if (m->up.y > m->at.z) {
        float s = sqrtf(1.0f + m->up.y - m->right.x - m->at.z) * 2.0f;
        q->w = (m->at.x - m->right.z) / s;
        q->x = (m->up.x + m->right.y) / s;
        q->y = 0.25f * s;
        q->z = (m->at.y + m->up.z) / s;
    } else {
        float s = sqrtf(1.0f + m->at.z - m->right.x - m->up.y) * 2.0f;
        q->w = (m->right.y - m->up.x) / s;
        q->x = (m->at.x + m->right.z) / s;
        q->y = (m->at.y + m->up.z) / s;
        q->z = 0.25f * s;
    }
    return 1;
}
void RtQuatSetupSlerpCache(RtQuat* from, RtQuat* to, RtQuatSlerpCache* c) {
    float cosom = from->x * to->x + from->y * to->y + from->z * to->z + from->w * to->w;
    c->from = *from;
    c->to = *to;
    if (cosom < 0.0f) {  // the short way round
        cosom = -cosom;
        c->to.x = -to->x;
        c->to.y = -to->y;
        c->to.z = -to->z;
        c->to.w = -to->w;
    }
    if (cosom > 1.0f) cosom = 1.0f;
    c->omega = acosf(cosom);
    c->nearlyZeroOm = cosom >= 0.99999f;  // 0x820a30: the original's threshold (0x8b1f28)
    if (!c->nearlyZeroOm) {  // both quaternions are scaled by 1 / sin(omega): the slerp (0x634b20 and the like) only
                             // weights them by sin(omega * t)
        float inv = 1.0f / sinf(c->omega);
        c->from.x *= inv; c->from.y *= inv; c->from.z *= inv; c->from.w *= inv;
        c->to.x *= inv; c->to.y *= inv; c->to.z *= inv; c->to.w *= inv;
    }
}
RwV3d* RtQuatTransformVectors(RwV3d* out, const RwV3d* in, const RwInt32 n, const RtQuat* q) {
    // v' = v + 2w (u x v) + 2 u x (u x v), u the imaginary part
    for (RwInt32 i = 0; i < n; i++) {
        rw::V3d u = {q->x, q->y, q->z};
        rw::V3d v = *V(&in[i]);
        rw::V3d t = rw::scale(rw::cross(u, v), 2.0f);
        *V(&out[i]) = rw::add(rw::add(v, rw::scale(t, q->w)), rw::cross(u, t));
    }
    return out;
}

// ---- engine: subsystems and video modes (rwcore.h). librw's VideoMode has width, height, depth, flags; RW's adds
// the refresh rate and the raster format, which the window's modes do not have (0). ----
RwInt32 RwEngineGetNumSubSystems() { return rw::Engine::getNumSubSystems(); }
RwInt32 RwEngineGetCurrentSubSystem() { return rw::Engine::getCurrentSubSystem(); }
RwBool RwEngineSetSubSystem(RwInt32 i) { return rw::Engine::setSubSystem(i); }
RwSubSystemInfo* RwEngineGetSubSystemInfo(RwSubSystemInfo* info, RwInt32 i) {
    rw::SubSystemInfo s;
    if (!rw::Engine::getSubSystemInfo(&s, i)) return nullptr;
    memcpy(info->name, s.name, sizeof info->name);
    return info;
}
// The modes the game sees: 0 is the desktop (librw's mode 0, a window), then the classic sizes that fit on the
// display at 32 bits with rwVIDEOMODEEXCLUSIVE, as RW's D3D9 driver lists a PC's modes. The game wants one
// (0x77a220: 800x600x32 exclusive on a first run); a Mac display lists only its own (Retina) sizes. On the Mac an
// "exclusive" mode is a window of that size (librw stays on its windowed mode 0); RwEngineStart sizes it.
namespace {
struct PortVideoMode {
    int width, height, depth, flags;
};
std::vector<PortVideoMode> gPortModes;
int gPortMode;
const std::vector<PortVideoMode>& PortModes() {
    if (!gPortModes.empty()) return gPortModes;
    rw::VideoMode m;
    int dw = 1920, dh = 1080, depth = 32;
    if (rw::Engine::getNumVideoModes() > 0 && rw::Engine::getVideoModeInfo(&m, 0)) {
        dw = m.width;
        dh = m.height;
        depth = m.depth;
    }
    gPortModes.push_back({dw, dh, depth, 0});
    static const int kSizes[][2] = {{640, 480},   {800, 600},   {1024, 768},  {1280, 720},  {1280, 960},
                                    {1280, 1024}, {1366, 768},  {1600, 900},  {1600, 1200}, {1920, 1080},
                                    {1920, 1200}, {2560, 1440}};
    // the sizes the display itself offers (SDL), and its own size; the fixed list above only if SDL gives none
    std::vector<std::pair<int, int>> sizes;
    sizes.push_back({dw, dh});
#ifdef RW_GL3
    if (SDL_WasInit(SDL_INIT_VIDEO)) {
        int n = 0;
        SDL_DisplayMode** dm = SDL_GetFullscreenDisplayModes(SDL_GetPrimaryDisplay(), &n);
        for (int i = 0; dm && i < n; i++) sizes.push_back({dm[i]->w, dm[i]->h});
        SDL_free(dm);
    }
#endif
    if (sizes.size() == 1)
        for (auto& z : kSizes) sizes.push_back({z[0], z[1]});
    std::sort(sizes.begin(), sizes.end());
    sizes.erase(std::unique(sizes.begin(), sizes.end()), sizes.end());
    for (auto& z : sizes)
        if (z.first >= 640 && z.second >= 480 && z.first <= dw && z.second <= dh)
            gPortModes.push_back({z.first, z.second, 32, 1});
    return gPortModes;
}
}  // namespace
RwInt32 RwEngineGetNumVideoModes() { return (RwInt32)PortModes().size(); }
RwInt32 RwEngineGetCurrentVideoMode() { return gPortMode; }
RwBool RwEngineSetVideoMode(RwInt32 i) {
    if (i < 0 || i >= (RwInt32)PortModes().size()) return 0;
    if (!rw::Engine::setVideoMode(0)) return 0;
    gPortMode = i;
    return 1;
}
RwVideoMode* RwEngineGetVideoModeInfo(RwVideoMode* info, RwInt32 i) {
    if (i < 0 || i >= (RwInt32)PortModes().size()) return nullptr;
    const PortVideoMode& m = PortModes()[(size_t)i];
    info->width = m.width;
    info->height = m.height;
    info->depth = m.depth;
    info->flags = m.flags;  // rwVIDEOMODEEXCLUSIVE 1
    info->refRate = 0;
    info->format = 0;
    return info;
}
// The window's pixel size changed (a video mode, Cmd+Enter fullscreen, the window's own controls): the device's
// back buffer follows, then the game gets WM_SIZE. Windows sends WM_SIZE inside SetWindowPos, before the mode
// change returns; the game resizes its camera there (window procedure 0x77c230 -> event 0 via 0x637a10) and right
// after the mode change sizes its screen-copy raster from the camera (0x7437b0). SDL's resize sends nothing:
// without this the camera and the post effects keep the old size (a second, smaller picture over the new one).
namespace port { HWND InputMainWindow(); }  // platform/input.cpp
static void PortDemoteExclusiveMode();  // below
extern "C" int PortWindowResized() {  // 1 if a size the game already had changed
#ifdef RW_GL3
    if (!gPortWindowSlot || !*gPortWindowSlot) return 0;
    int pw = 0, ph = 0;
    SDL_GetWindowSizeInPixels(*gPortWindowSlot, &pw, &ph);
    static int sLastW, sLastH;
    if (pw <= 0 || ph <= 0 || (pw == sLastW && ph == sLastH)) return 0;
    PortDemoteExclusiveMode();  // before the caller asks for the current mode
    bool first = !sLastW;  // the window's first size (start-up): nothing to resize yet
    sLastW = pw;
    sLastH = ph;
    if (gDevice) {
        D3DPRESENT_PARAMETERS pp = {};
        pp.BackBufferWidth = (UINT)pw;
        pp.BackBufferHeight = (UINT)ph;
        gDevice->Reset(&pp);
        PortD3D9ResetCaches();  // the driver's caches still hold the states the reset dropped
        // D3D9's Reset puts every state back to the D3D default (diffuse material source = the vertex colour, ...);
        // RW's driver sets its own defaults again after a reset. Without this, lit prelit meshes ignore their material
        // colour's alpha (the graffiti tags all drew as sprayed)
        PortD3D9RenderStateOpen();
    }
    if (HWND hw = port::InputMainWindow())
        SendMessageA(hw, WM_SIZE, 0 /* SIZE_RESTORED */, (LPARAM)((DWORD)(WORD)pw | (DWORD)(WORD)ph << 16));
    return first ? 0 : 1;
#else
    return 0;
#endif
}

// Cmd/Alt+Enter (platform/input.cpp): fullscreen on the desktop's resolution. While fullscreen the current mode is
// the desktop mode 0 (not exclusive): an exclusive mode makes the game size its camera to the mode's size where it
// passes no rectangle (CameraSize 0x763d50), a second picture at the old size. Leaving restores the mode.
static int sWindowedMode = -1;  // the mode the window goes back to when it leaves fullscreen
static void PortSetFullscreenWindow(bool on) {
#ifdef RW_GL3
    if (!gPortWindowSlot || !*gPortWindowSlot) return;
    if (on == !!(SDL_GetWindowFlags(*gPortWindowSlot) & SDL_WINDOW_FULLSCREEN)) return;
    if (on) {
        sWindowedMode = gPortMode;
        gPortMode = 0;
    } else if (sWindowedMode >= 0) {
        gPortMode = sWindowedMode;
    }
    if (!on) SDL_SetWindowFullscreenMode(*gPortWindowSlot, nullptr);  // the display goes back to the desktop's mode
    SDL_SetWindowFullscreen(*gPortWindowSlot, on);
#endif
}

// Whether the window starts fullscreen is kept apart from gta_sa.set (its layout is the game's): one line
// "fullscreen=0|1" in gta_sa_port.set next to it. Without the file: fullscreen.
static std::string PortPrefPath() {
    const char* home = getenv("HOME");
    return std::string(home ? home : ".") + "/Documents/GTA San Andreas User Files/gta_sa_port.set";
}
static bool PortReadFullscreenPref() {
    bool on = true;
    if (FILE* f = fopen(PortPrefPath().c_str(), "r")) {
        char line[64];
        while (fgets(line, sizeof line, f))
            if (!strncmp(line, "fullscreen=", 11)) on = atoi(line + 11) != 0;
        fclose(f);
    }
    return on;
}
static void PortWriteFullscreenPref(bool on) {
    if (FILE* f = fopen(PortPrefPath().c_str(), "w")) {
        fprintf(f, "fullscreen=%d\n", on ? 1 : 0);
        fclose(f);
    }
}
extern "C" bool PortIsFullscreen();

extern "C" void PortToggleFullscreen() {
    bool on = !PortIsFullscreen();
    PortSetFullscreenWindow(on);
    PortWriteFullscreenPref(on);
}

// Called once the video mode is set (Win32Platform.cpp): the saved choice, or fullscreen. Not in autokeys runs.
extern "C" void PortApplyFullscreenPreference() {
    if (getenv("GTA_AUTOKEYS")) return;
    PortSetFullscreenWindow(PortReadFullscreenPref());
}

// The Fullscreen option of the display menu shows this.
extern "C" bool PortIsFullscreen() {
#ifdef RW_GL3
    return gPortWindowSlot && *gPortWindowSlot && (SDL_GetWindowFlags(*gPortWindowSlot) & SDL_WINDOW_FULLSCREEN);
#else
    return false;
#endif
}

// An exclusive mode is only reported while the window really has its size: the game sizes its camera to an exclusive
// mode's size where it passes no rectangle (CameraSize 0x763d50), so a window that a tiling window manager keeps at
// another size gets a camera, post-effect copy and screen globals of the mode's size over the window's frame buffer
// (a second, translucent picture). Otherwise the desktop mode 0 is reported, as PortToggleFullscreen does.
static void PortDemoteExclusiveMode() {
#ifdef RW_GL3
    if (!gPortWindowSlot || !*gPortWindowSlot) return;
    const PortVideoMode& m = PortModes()[(size_t)gPortMode];
    int pw = 0, ph = 0;
    SDL_GetWindowSizeInPixels(*gPortWindowSlot, &pw, &ph);
    if (m.flags && pw > 0 && ph > 0 && (pw != m.width || ph != m.height)) gPortMode = 0;
#endif
}

// 0x82ce90 (RwD3D9ChangeVideoMode): a mode out of range or the current one changes nothing (returns 1). Otherwise
// the window takes the mode's size (the desktop mode: the size it was opened with; a fullscreen window leaves
// fullscreen first) and PortWindowResized follows. Returns 1, as the original does.
RwBool PortChangeVideoMode(RwInt32 mode) {
    if (mode < 0 || mode >= (RwInt32)PortModes().size()) return 1;
    if (mode == gPortMode) {
        PortDemoteExclusiveMode();
        return 1;
    }
#ifdef RW_GL3
    // A fullscreen window stays so. The mode the game started in (it asks again after the intro movies) is the
    // desktop's size: nothing changes. Another mode, chosen in the menu, switches the display to that size when the
    // display offers it (the desktop's own size: back to the desktop mode); the window goes back to it when it
    // leaves fullscreen.
    if (gPortWindowSlot && *gPortWindowSlot && (SDL_GetWindowFlags(*gPortWindowSlot) & SDL_WINDOW_FULLSCREEN)) {
        if (mode == sWindowedMode) return 1;
        const PortVideoMode& m = PortModes()[(size_t)mode];
        const PortVideoMode& desktop = PortModes()[0];
        const SDL_DisplayMode* found = nullptr;
        int n = 0;
        SDL_DisplayMode** dm = SDL_GetFullscreenDisplayModes(SDL_GetPrimaryDisplay(), &n);  // the highest refresh rate first
        for (int i = 0; dm && i < n && !found; i++)
            if (dm[i]->w == m.width && dm[i]->h == m.height) found = dm[i];
        bool native = m.width == desktop.width && m.height == desktop.height;
        if (m.flags && (found || native)) {
            SDL_SetWindowFullscreenMode(*gPortWindowSlot, native ? nullptr : found);
            SDL_SyncWindow(*gPortWindowSlot);
            sWindowedMode = mode;
            gPortMode = native ? 0 : mode;
            SDL_free(dm);
            return 1;
        }
        SDL_free(dm);
    }
#endif
    gPortMode = mode;
#ifdef RW_GL3
    if (gPortWindowSlot && *gPortWindowSlot) {
        const PortVideoMode& m = PortModes()[(size_t)mode];
        static int sDesktopW, sDesktopH;
        if (!sDesktopW) SDL_GetWindowSize(*gPortWindowSlot, &sDesktopW, &sDesktopH);
        int w = m.flags ? m.width : sDesktopW, h = m.flags ? m.height : sDesktopH;
        SDL_SetWindowFullscreen(*gPortWindowSlot, false);
        SDL_SetWindowSize(*gPortWindowSlot, w, h);
        SDL_SyncWindow(*gPortWindowSlot);
        PortDemoteExclusiveMode();
        PortWindowResized();
    }
#endif
    return 1;
}

// the window size of the chosen mode (RwEngineStart); 0 for the desktop mode
static void PortModeSize(int* w, int* h) {
    const PortVideoMode& m = PortModes()[(size_t)gPortMode];
    *w = m.flags ? m.width : 0;
    *h = m.flags ? m.height : 0;
}

// ---- worlds, lights, cameras, frames (rpworld.h, rwcore.h) ----
static rw::World* W(RpWorld* w) { return (rw::World*)w; }
RpWorld* RpWorldCreate(RwBBox* box) { return (RpWorld*)rw::World::create((rw::BBox*)box); }
RwBool RpWorldDestroy(RpWorld* w) {
    W(w)->destroy();
    return 1;
}
RpWorld* RpWorldAddLight(RpWorld* w, RpLight* l) {
    W(w)->addLight((rw::Light*)l);
    return w;
}
RpWorld* RpWorldRemoveLight(RpWorld* w, RpLight* l) {
    W(w)->removeLight((rw::Light*)l);
    return w;
}
RpWorld* RpWorldRemoveCamera(RpWorld* w, RwCamera* c) {
    W(w)->removeCamera(C(c));
    return w;
}
RwBool RpLightDestroy(RpLight* l) {
    ((rw::Light*)l)->destroy();
    return 1;
}
RpLight* RpLightSetRadius(RpLight* l, RwReal radius) {
    ((rw::Light*)l)->radius = radius;
    return l;
}
RwBool RwCameraDestroy(RwCamera* c) {
    C(c)->destroy();
    return 1;
}
// rwSPHEREOUTSIDE/BOUNDARY/INSIDE are librw's SPHEREOUTSIDE/BOUNDARY/INSIDE (0, 1, 2)
RwFrustumTestResult RwCameraFrustumTestSphere(const RwCamera* c, const RwSphere* s) {
    return (RwFrustumTestResult)((const rw::Camera*)c)->frustumTestSphere((const rw::Sphere*)s);
}
RwFrame* RwFrameScale(RwFrame* f, const RwV3d* v, RwOpCombineType combine) {
    F(f)->scale(V(v), (rw::CombineOp)combine);
    return f;
}

// ---- streams of clumps, geometries, frame lists, texture dictionaries ----
RpClump* RpClumpStreamWrite(RpClump* c, RwStream* s) { return ((rw::Clump*)c)->streamWrite(s->impl) ? c : nullptr; }
RpGeometry* RpGeometryStreamRead(RwStream* s) { return (RpGeometry*)rw::Geometry::streamRead(s->impl); }
const RwTexDictionary* RwTexDictionaryStreamWrite(const RwTexDictionary* d, RwStream* s) {
    ((rw::TexDictionary*)d)->streamWrite(s->impl);
    return d;
}
// rwFrameList is {frames, numFrames}, librw's FrameList_ {numFrames, frames}
rwFrameList* _rwFrameListStreamRead(RwStream* s, rwFrameList* fl) {
    rw::FrameList_ l;
    if (!l.streamRead(s->impl)) return nullptr;
    fl->frames = (RwFrame**)l.frames;
    fl->numFrames = l.numFrames;
    return fl;
}
rwFrameList* _rwFrameListDeinitialize(rwFrameList* fl) {  // frees the array; the frames stay
    rwFree(fl->frames);
    fl->frames = nullptr;
    fl->numFrames = 0;
    return fl;
}

// ---- atomics, materials ----
RwBool RpAtomicInstance(RpAtomic* a) {
    A(a)->instance();
    return 1;
}
// the atomic's bounding sphere from its geometry's morph target; RW interpolates between two targets
void _rpAtomicResyncInterpolatedSphere(RpAtomic* a) {
    rw::Atomic* at = A(a);
    if (at->geometry->numMorphTargets != 1) GTA_PORT_TODO("rw: morph target interpolation of the bounding sphere");
    at->boundingSphere = at->geometry->morphTargets[0].boundingSphere;
    at->object.object.privateFlags |= rw::Atomic::WORLDBOUNDDIRTY;
}
RwInt32 _rpMaterialListFindMaterialIndex(const RpMaterialList* ml, const RpMaterial* m) {
    return ((rw::MaterialList*)ml)->findIndex(T2(m));
}

// ---- textures and images ----
RwBool RwTextureSetMipmapping(RwBool on) {
    rw::Texture::setMipmapping(on);
    return 1;
}
RwBool RwTextureSetAutoMipmapping(RwBool on) {
    rw::Texture::setAutoMipmapping(on);
    return 1;
}
RwBool RwTextureSetFindCallBack(RwTextureCallBackFind cb) {
    rw::Texture::findCB = (rw::Texture * (*)(const char*)) cb;
    return 1;
}
RwBool RwTextureSetReadCallBack(RwTextureCallBackRead cb) {
    rw::Texture::readCB = (rw::Texture * (*)(const char*, const char*)) cb;
    return 1;
}
RwTexture* RwTextureSetMaskName(RwTexture* t, const RwChar* mask) {
    strncpy(T(t)->mask, mask, sizeof T(t)->mask - 1);
    T(t)->mask[sizeof T(t)->mask - 1] = '\0';
    return t;
}
// RW builds the mip levels of a raster from an image; librw's GL3 rasters build them when the level 0 is set
RwBool RwTextureRasterGenerateMipmaps(RwRaster* r, RwImage* i) {
    if (!(R(r)->format & rw::Raster::AUTOMIPMAP)) GTA_PORT_TODO("rw: mip levels from an image into a raster without AUTOMIPMAP");
    (void)i;
    return 1;
}
const RwChar* RwImageSetPath(const RwChar* path) {
    rw::Image::setSearchPath(path);
    return path;
}
RwImage* RwImageMakeMask(RwImage* i) {
    I(i)->makeMask();
    return i;
}
int PortRGBAToPixel(void* out, const void* rgba, unsigned format);  // rw_internals.cpp (0x833670)
// the RGBA as a pixel of a raster format (the driver's conversion); 0 for a format without colour channels
RwUInt32 RwRGBAToPixel(RwRGBA* c, RwInt32 format) {
    RwUInt32 p = 0;
    PortRGBAToPixel(&p, c, (unsigned)format);
    return p;
}
RwImage* RtBMPImageWrite(RwImage* i, const RwChar* name) {
    rw::writeBMP(I(i), port::Path(name).c_str());
    return i;
}
RwImage* RtPNGImageWrite(RwImage* i, const RwChar* name) {
    rw::writePNG(I(i), port::Path(name).c_str());
    return i;
}

// 0x77d9b0: an atomic's default render callback (RW's AtomicDefaultRenderCallBack: the atomic's pipeline)
RpAtomic* AtomicDefaultRenderCallBack(RpAtomic* a) {
    rw::Atomic::defaultRenderCB(A(a));
    return a;
}
// 0x956690: the UV animation dictionary schema (rpuvanim.h). The RtDict functions above take librw's
// UVAnimDictionary whatever schema they get; the game only passes this one's address.
extern "C" char port_rpUVAnimDictSchema[0x40] __asm__(PORT_ASM_NAME("_rpUVAnimDictSchema"));
char port_rpUVAnimDictSchema[0x40];
// src/Core/Matrix.cpp declares RwMatrixDestroy with C linkage (extern "C" int RwMatrixDestroy(void*))
extern "C" int port_RwMatrixDestroy_C(void* m) __asm__(PORT_ASM_NAME("RwMatrixDestroy"));
int port_RwMatrixDestroy_C(void* m) { return RwMatrixDestroy((RwMatrix*)m); }

// ---- the PlayStation face buttons for the help texts ----
// The PC game keeps the PS2 font code for ~x~ ~o~ ~q~ ~t~ (button sprites 5..8) but not their art: PCBTNS.TXD holds only
// the four arrows. These are drawn here, as round buttons with the symbol in the PlayStation colours.
// which: 0 cross, 1 circle, 2 square, 3 triangle. Returns an RwTexture* (64x64, linear, clamped).
namespace {
float SegDist(float px, float py, float ax, float ay, float bx, float by) {
    float dx = bx - ax, dy = by - ay;
    float t = ((px - ax) * dx + (py - ay) * dy) / (dx * dx + dy * dy);
    t = t < 0 ? 0 : (t > 1 ? 1 : t);
    float cx = ax + t * dx - px, cy = ay + t * dy - py;
    return sqrtf(cx * cx + cy * cy);
}
float Cover(float d) {  // 1 inside (d <= -0.5), 0 outside (d >= 0.5), anti-aliased between
    float c = 0.5f - d;
    return c < 0 ? 0 : (c > 1 ? 1 : c);
}
}  // namespace
extern "C" void* PortMakeButtonIcon(int which) {
    static const unsigned char kColor[4][3] = {{0x7c, 0xa8, 0xe8}, {0xe8, 0x5c, 0x64}, {0xe8, 0x9c, 0xc8}, {0x3c, 0xd0, 0xa0}};
    const int N = 64;
    RwRaster* ras = RwRasterCreate(N, N, 32, 0x0504);  // rwRASTERTYPETEXTURE | rwRASTERFORMAT8888
    if (!ras) return nullptr;
    unsigned char* px = RwRasterLock(ras, 0, 1);  // rwRASTERLOCKWRITE; B G R A in memory
    if (!px) return nullptr;
    const float c = (N - 1) / 2.0f, th = 5.5f;
    for (int y = 0; y < N; y++)
        for (int x = 0; x < N; x++) {
            float fx = (float)x - c, fy = (float)y - c;
            float r = sqrtf(fx * fx + fy * fy);
            float disc = Cover(r - 30.0f), rim = Cover(r - 30.0f) - Cover(r - 27.0f);
            float d;  // distance to the symbol's centre line
            switch (which) {
                case 0: d = fminf(SegDist(fx, fy, -13, -13, 13, 13), SegDist(fx, fy, -13, 13, 13, -13)); break;
                case 1: d = fabsf(r - 14.0f); break;
                case 2: d = fminf(fminf(SegDist(fx, fy, -13, -13, 13, -13), SegDist(fx, fy, 13, -13, 13, 13)),
                                  fminf(SegDist(fx, fy, 13, 13, -13, 13), SegDist(fx, fy, -13, 13, -13, -13))); break;
                // the apex is at +y: the first row of the texture is the bottom of the quad here (the game draws the raster flipped)
                default: d = fminf(fminf(SegDist(fx, fy, 0, 15, 15, -11), SegDist(fx, fy, 15, -11, -15, -11)),
                                   SegDist(fx, fy, -15, -11, 0, 15)); break;
            }
            float sym = Cover(d - th / 2);
            // dark disc, light rim, coloured symbol on top
            float col[3] = {0x30, 0x30, 0x34};
            for (int k = 0; k < 3; k++) {
                col[k] = col[k] * (1 - rim) + 0xc0 * rim;
                col[k] = col[k] * (1 - sym) + kColor[which][k] * sym;
            }
            unsigned char* o = px + ((size_t)(N - 1 - y) * N + x) * 4;  // the lock is top-down now: keep this icon's old orientation
            o[0] = (unsigned char)col[2];
            o[1] = (unsigned char)col[1];
            o[2] = (unsigned char)col[0];
            o[3] = (unsigned char)(disc * 255.0f);
        }
    RwRasterUnlock(ras);
    RwTexture* tex = RwTextureCreate(ras);
    if (!tex) return nullptr;
    rw::Texture* t = (rw::Texture*)tex;
    t->setFilter(rw::Texture::LINEAR);
    t->setAddressU(rw::Texture::CLAMP);
    t->setAddressV(rw::Texture::CLAMP);
    return tex;
}

#pragma once
// The port's IDirect3DDevice9 on OpenGL 3.3 (core profile), in librw's GL context (README.md, "Rendering").
// The game's own pipelines (src/render/CustomPipelines.cpp) and RW's D3D9 driver functions (rw/rw_internals.cpp)
// draw through it as they did through Direct3D 9: fixed function only (port/posix/d3d/ffshader.cpp emulates the
// D3D9 fixed-function pipeline; the device reports no shader support, so no D3D9 shader is created).
//
// Conventions: D3D9 semantics are kept on the interface (row-vector matrices, D3DCOLOR = BGRA bytes, top-left
// pixel origin, depth 0..1); the conversion to GL happens at draw time. Resources keep a CPU copy that Lock
// returns, and upload what changed when a draw uses them. The device sets every GL state it needs before each
// draw and calls rw::gl3::invalidateGlState() after it, so librw's GL state cache stays right.
#include <windows.h>
#include <d3d9.h>
#include <stdint.h>
#include <vector>
#include "ffshader.h"

namespace rw { struct Raster; struct Camera; }

namespace port {
namespace d3d {

class Device;

// COM boilerplate: reference count, no interfaces to query. As in D3D9, what the device binds (textures, streams,
// indices, declarations) it holds by an internal reference: Release() returns the public count alone, and the
// object lives until both are 0. RW relies on it: its vertex declaration cache (0x82f460) drops an entry when
// Release() returns 0, while the device may still have the declaration set.
struct ComBase {
    ULONG refs = 1;
    ULONG bound = 0;
    virtual ~ComBase() {}
};
template <class I>
struct Com : I, ComBase {
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID, void** out) override { if (out) *out = nullptr; return E_NOINTERFACE; }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs; }
    ULONG STDMETHODCALLTYPE Release() override { ULONG r = --refs; if (r == 0 && bound == 0) delete this; return r; }
    virtual ~Com() {}
};
// the device's internal reference
inline void ComBind(IUnknown* p) { if (p) dynamic_cast<ComBase*>(p)->bound++; }
inline void ComUnbind(IUnknown* p) {
    if (!p) return;
    ComBase* c = dynamic_cast<ComBase*>(p);
    if (--c->bound == 0 && c->refs == 0) delete c;
}

// IDirect3DResource9 methods shared by every resource
template <class I, D3DRESOURCETYPE TYPE>
struct Resource : Com<I> {
    Device* device;
    DWORD priority = 0;
    explicit Resource(Device* d) : device(d) {}
    HRESULT STDMETHODCALLTYPE GetDevice(IDirect3DDevice9** out) override;
    HRESULT STDMETHODCALLTYPE SetPrivateData(REFGUID, const void*, DWORD, DWORD) override { return D3D_OK; }
    HRESULT STDMETHODCALLTYPE GetPrivateData(REFGUID, void*, DWORD*) override { return D3DERR_NOTFOUND; }
    HRESULT STDMETHODCALLTYPE FreePrivateData(REFGUID) override { return D3D_OK; }
    DWORD STDMETHODCALLTYPE SetPriority(DWORD p) override { DWORD o = priority; priority = p; return o; }
    DWORD STDMETHODCALLTYPE GetPriority() override { return priority; }
    void STDMETHODCALLTYPE PreLoad() override {}
    D3DRESOURCETYPE STDMETHODCALLTYPE GetType() override { return TYPE; }
};

// ---- buffers ----
struct Buffer {
    std::vector<uint8_t> data;
    unsigned gl = 0;          // GL buffer, created at the first upload
    size_t glSize = 0;
    size_t dirtyLo = 0, dirtyHi = 0;  // byte range changed since the last upload
    DWORD usage = 0;
    D3DPOOL pool = D3DPOOL_DEFAULT;
    void lock(UINT offset, UINT size, void** out, DWORD flags);
    void upload(unsigned target);  // binds the buffer to target and uploads the dirty range
    void release();
};

struct VertexBuffer : Resource<IDirect3DVertexBuffer9, D3DRTYPE_VERTEXBUFFER> {
    Buffer buf;
    DWORD fvf;
    VertexBuffer(Device* d, UINT len, DWORD usage, DWORD fvf, D3DPOOL pool);
    ~VertexBuffer();
    HRESULT STDMETHODCALLTYPE Lock(UINT offset, UINT size, void** data, DWORD flags) override;
    HRESULT STDMETHODCALLTYPE Unlock() override { return D3D_OK; }
    HRESULT STDMETHODCALLTYPE GetDesc(D3DVERTEXBUFFER_DESC* desc) override;
};

struct IndexBuffer : Resource<IDirect3DIndexBuffer9, D3DRTYPE_INDEXBUFFER> {
    Buffer buf;
    D3DFORMAT format;
    IndexBuffer(Device* d, UINT len, DWORD usage, D3DFORMAT fmt, D3DPOOL pool);
    ~IndexBuffer();
    HRESULT STDMETHODCALLTYPE Lock(UINT offset, UINT size, void** data, DWORD flags) override;
    HRESULT STDMETHODCALLTYPE Unlock() override { return D3D_OK; }
    HRESULT STDMETHODCALLTYPE GetDesc(D3DINDEXBUFFER_DESC* desc) override;
};

struct VertexDeclaration : Com<IDirect3DVertexDeclaration9> {
    Device* device;
    std::vector<D3DVERTEXELEMENT9> elements;  // without the D3DDECL_END terminator
    VertexDeclaration(Device* d, const D3DVERTEXELEMENT9* e);
    HRESULT STDMETHODCALLTYPE GetDevice(IDirect3DDevice9** out) override;
    HRESULT STDMETHODCALLTYPE GetDeclaration(D3DVERTEXELEMENT9* out, UINT* count) override;
};

// ---- textures and surfaces ----
// How a D3DFORMAT is stored in GL. The CPU copy keeps the D3D layout; P8/A8P8 expand through the palette.
struct FormatInfo {
    D3DFORMAT d3d;
    int bytesPerPixel;   // 0 for block-compressed
    int blockBytes;      // DXT: bytes per 4x4 block
    unsigned internalFormat, format, type;
    int swizzle[4];      // GL_TEXTURE_SWIZZLE_RGBA; 0 = identity
    bool depth;
};
const FormatInfo* LookupFormat(D3DFORMAT f);

struct Level {
    UINT width, height, pitch;
    std::vector<uint8_t> bits;
    bool dirty = false;
};

struct Surface;

// Storage of a 2D or cube texture: faces x levels, the GL texture and its upload state.
struct TextureStore {
    Device* device = nullptr;
    D3DFORMAT format = D3DFMT_UNKNOWN;
    const FormatInfo* info = nullptr;
    DWORD usage = 0;
    D3DPOOL pool = D3DPOOL_DEFAULT;
    bool cube = false;
    UINT levelCount = 0;
    std::vector<Level> levels;        // face * levelCount + level
    std::vector<Surface*> surfaces;   // lazily created, same index
    unsigned gl = 0;
    UINT paletteIndex = ~0u;          // palette the P8 data was expanded with, and its version
    unsigned paletteVersion = 0;
    DWORD lod = 0;
    D3DTEXTUREFILTERTYPE autoGenFilter = D3DTEXF_LINEAR;
    bool anyDirty = false;
    void init(Device* d, UINT w, UINT h, UINT levels, DWORD usage, D3DFORMAT fmt, D3DPOOL pool, bool cube);
    void destroy();
    unsigned target() const;
    unsigned bind();                  // uploads dirty levels, returns the GL texture
    Level& level(UINT face, UINT l) { return levels[face * levelCount + l]; }
    HRESULT lockRect(UINT face, UINT l, D3DLOCKED_RECT* out, const RECT* rect, DWORD flags);
    HRESULT unlockRect(UINT face, UINT l);
    HRESULT getSurface(UINT face, UINT l, IDirect3DSurface9** out, IUnknown* container);
    void getDesc(UINT l, D3DSURFACE_DESC* d) const;
};

struct Texture : Resource<IDirect3DTexture9, D3DRTYPE_TEXTURE> {
    TextureStore store;
    Texture(Device* d, UINT w, UINT h, UINT levels, DWORD usage, D3DFORMAT fmt, D3DPOOL pool);
    ~Texture();
    DWORD STDMETHODCALLTYPE SetLOD(DWORD lod) override { DWORD o = store.lod; store.lod = lod; return o; }
    DWORD STDMETHODCALLTYPE GetLOD() override { return store.lod; }
    DWORD STDMETHODCALLTYPE GetLevelCount() override { return store.levelCount; }
    HRESULT STDMETHODCALLTYPE SetAutoGenFilterType(D3DTEXTUREFILTERTYPE t) override { store.autoGenFilter = t; return D3D_OK; }
    D3DTEXTUREFILTERTYPE STDMETHODCALLTYPE GetAutoGenFilterType() override { return store.autoGenFilter; }
    void STDMETHODCALLTYPE GenerateMipSubLevels() override;
    HRESULT STDMETHODCALLTYPE GetLevelDesc(UINT l, D3DSURFACE_DESC* d) override;
    HRESULT STDMETHODCALLTYPE GetSurfaceLevel(UINT l, IDirect3DSurface9** out) override;
    HRESULT STDMETHODCALLTYPE LockRect(UINT l, D3DLOCKED_RECT* out, const RECT* rect, DWORD flags) override;
    HRESULT STDMETHODCALLTYPE UnlockRect(UINT l) override;
    HRESULT STDMETHODCALLTYPE AddDirtyRect(const RECT*) override { return D3D_OK; }
};

struct CubeTexture : Resource<IDirect3DCubeTexture9, D3DRTYPE_CUBETEXTURE> {
    TextureStore store;
    CubeTexture(Device* d, UINT edge, UINT levels, DWORD usage, D3DFORMAT fmt, D3DPOOL pool);
    ~CubeTexture();
    DWORD STDMETHODCALLTYPE SetLOD(DWORD lod) override { DWORD o = store.lod; store.lod = lod; return o; }
    DWORD STDMETHODCALLTYPE GetLOD() override { return store.lod; }
    DWORD STDMETHODCALLTYPE GetLevelCount() override { return store.levelCount; }
    HRESULT STDMETHODCALLTYPE SetAutoGenFilterType(D3DTEXTUREFILTERTYPE t) override { store.autoGenFilter = t; return D3D_OK; }
    D3DTEXTUREFILTERTYPE STDMETHODCALLTYPE GetAutoGenFilterType() override { return store.autoGenFilter; }
    void STDMETHODCALLTYPE GenerateMipSubLevels() override;
    HRESULT STDMETHODCALLTYPE GetLevelDesc(UINT l, D3DSURFACE_DESC* d) override;
    HRESULT STDMETHODCALLTYPE GetCubeMapSurface(D3DCUBEMAP_FACES f, UINT l, IDirect3DSurface9** out) override;
    HRESULT STDMETHODCALLTYPE LockRect(D3DCUBEMAP_FACES f, UINT l, D3DLOCKED_RECT* out, const RECT* rect, DWORD flags) override;
    HRESULT STDMETHODCALLTYPE UnlockRect(D3DCUBEMAP_FACES f, UINT l) override;
    HRESULT STDMETHODCALLTYPE AddDirtyRect(D3DCUBEMAP_FACES, const RECT*) override { return D3D_OK; }
};

// A surface is a texture level, a render target / depth-stencil renderbuffer, a system-memory plain surface or
// the back buffer (whatever framebuffer librw has bound: the window, or a librw camera raster's FBO).
struct Surface : Resource<IDirect3DSurface9, D3DRTYPE_SURFACE> {
    enum Kind { TEXTURE_LEVEL, RENDERBUFFER, PLAIN, BACKBUFFER } kind;
    D3DFORMAT format = D3DFMT_UNKNOWN;
    DWORD usage = 0;
    D3DPOOL pool = D3DPOOL_DEFAULT;
    UINT width = 0, height = 0;
    TextureStore* store = nullptr;  // TEXTURE_LEVEL
    IUnknown* container = nullptr;  // the texture (not referenced: a level lives as long as its texture)
    UINT face = 0, level = 0;
    unsigned renderbuffer = 0;      // RENDERBUFFER
    Level plain;                    // PLAIN
    Surface(Device* d, Kind k) : Resource(d), kind(k) {}
    ~Surface();
    ULONG STDMETHODCALLTYPE AddRef() override;
    ULONG STDMETHODCALLTYPE Release() override;
    HRESULT STDMETHODCALLTYPE GetContainer(REFIID, void** out) override;
    HRESULT STDMETHODCALLTYPE GetDesc(D3DSURFACE_DESC* d) override;
    HRESULT STDMETHODCALLTYPE LockRect(D3DLOCKED_RECT* out, const RECT* rect, DWORD flags) override;
    HRESULT STDMETHODCALLTYPE UnlockRect() override;
    HRESULT STDMETHODCALLTYPE GetDC(HDC*) override;
    HRESULT STDMETHODCALLTYPE ReleaseDC(HDC) override;
    Level* cpuLevel();              // the CPU copy behind LockRect, or null
};

// ---- the device ----
enum { MAX_STAGES = 4, MAX_SAMPLERS = 8, MAX_STREAMS = 4, MAX_LIGHTS = 8, NUM_RS = 256, NUM_TSS = 33, NUM_SS = 14 };

struct StageTexture {
    IDirect3DBaseTexture9* texture = nullptr;  // referenced
    TextureStore* store = nullptr;
    unsigned glTexture = 0;    // a texture from outside (a librw raster); then cube is false
    bool cube = false;
};

class Device : public Com<IDirect3DDevice9> {
public:
    Device(void* sdlWindow, int width, int height);
    ~Device();

    // port extensions (rw/rw_internals.cpp): a librw raster's GL texture as a stage's texture
    void SetRasterTexture(DWORD stage, rw::Raster* raster);
    // port extension (rw/rwapi.cpp, RwCameraBeginUpdate): librw bound a camera's frame buffer. As RW's D3D9
    // driver does, the viewport becomes the camera's; height is the frame buffer's, for D3D's top-left origin.
    void CameraBegan(int x, int y, int w, int h, int targetHeight);
    const PALETTEENTRY* Palette(UINT n, unsigned* version) const;
    UINT CurrentPalette() const { return currentPalette; }

#define M(ret, name, args) ret STDMETHODCALLTYPE name args override;
    M(HRESULT, TestCooperativeLevel, ())
    M(UINT, GetAvailableTextureMem, ())
    M(HRESULT, EvictManagedResources, ())
    M(HRESULT, GetDirect3D, (IDirect3D9** out))
    M(HRESULT, GetDeviceCaps, (D3DCAPS9* caps))
    M(HRESULT, GetDisplayMode, (UINT sc, D3DDISPLAYMODE* mode))
    M(HRESULT, GetCreationParameters, (D3DDEVICE_CREATION_PARAMETERS* p))
    M(HRESULT, SetCursorProperties, (UINT x, UINT y, IDirect3DSurface9* bmp))
    M(void, SetCursorPosition, (int x, int y, DWORD flags))
    M(BOOL, ShowCursor, (BOOL show))
    M(HRESULT, CreateAdditionalSwapChain, (D3DPRESENT_PARAMETERS* pp, IDirect3DSwapChain9** sc))
    M(HRESULT, GetSwapChain, (UINT i, IDirect3DSwapChain9** sc))
    M(UINT, GetNumberOfSwapChains, ())
    M(HRESULT, Reset, (D3DPRESENT_PARAMETERS* pp))
    M(HRESULT, Present, (const RECT* src, const RECT* dst, HWND wnd, const RGNDATA* dirty))
    M(HRESULT, GetBackBuffer, (UINT sc, UINT i, D3DBACKBUFFER_TYPE type, IDirect3DSurface9** out))
    M(HRESULT, GetRasterStatus, (UINT sc, D3DRASTER_STATUS* st))
    M(HRESULT, SetDialogBoxMode, (BOOL enable))
    M(void, SetGammaRamp, (UINT sc, DWORD flags, const D3DGAMMARAMP* ramp))
    M(void, GetGammaRamp, (UINT sc, D3DGAMMARAMP* ramp))
    M(HRESULT, CreateTexture, (UINT w, UINT h, UINT levels, DWORD usage, D3DFORMAT fmt, D3DPOOL pool, IDirect3DTexture9** out, HANDLE* share))
    M(HRESULT, CreateVolumeTexture, (UINT w, UINT h, UINT d, UINT levels, DWORD usage, D3DFORMAT fmt, D3DPOOL pool, IDirect3DVolumeTexture9** out, HANDLE* share))
    M(HRESULT, CreateCubeTexture, (UINT edge, UINT levels, DWORD usage, D3DFORMAT fmt, D3DPOOL pool, IDirect3DCubeTexture9** out, HANDLE* share))
    M(HRESULT, CreateVertexBuffer, (UINT len, DWORD usage, DWORD fvf, D3DPOOL pool, IDirect3DVertexBuffer9** out, HANDLE* share))
    M(HRESULT, CreateIndexBuffer, (UINT len, DWORD usage, D3DFORMAT fmt, D3DPOOL pool, IDirect3DIndexBuffer9** out, HANDLE* share))
    M(HRESULT, CreateRenderTarget, (UINT w, UINT h, D3DFORMAT fmt, D3DMULTISAMPLE_TYPE ms, DWORD q, BOOL lockable, IDirect3DSurface9** out, HANDLE* share))
    M(HRESULT, CreateDepthStencilSurface, (UINT w, UINT h, D3DFORMAT fmt, D3DMULTISAMPLE_TYPE ms, DWORD q, BOOL discard, IDirect3DSurface9** out, HANDLE* share))
    M(HRESULT, UpdateSurface, (IDirect3DSurface9* src, const RECT* srcRect, IDirect3DSurface9* dst, const POINT* dstPoint))
    M(HRESULT, UpdateTexture, (IDirect3DBaseTexture9* src, IDirect3DBaseTexture9* dst))
    M(HRESULT, GetRenderTargetData, (IDirect3DSurface9* rt, IDirect3DSurface9* dst))
    M(HRESULT, GetFrontBufferData, (UINT sc, IDirect3DSurface9* dst))
    M(HRESULT, StretchRect, (IDirect3DSurface9* src, const RECT* srcRect, IDirect3DSurface9* dst, const RECT* dstRect, D3DTEXTUREFILTERTYPE filter))
    M(HRESULT, ColorFill, (IDirect3DSurface9* surf, const RECT* rect, D3DCOLOR color))
    M(HRESULT, CreateOffscreenPlainSurface, (UINT w, UINT h, D3DFORMAT fmt, D3DPOOL pool, IDirect3DSurface9** out, HANDLE* share))
    M(HRESULT, SetRenderTarget, (DWORD i, IDirect3DSurface9* rt))
    M(HRESULT, GetRenderTarget, (DWORD i, IDirect3DSurface9** rt))
    M(HRESULT, SetDepthStencilSurface, (IDirect3DSurface9* ds))
    M(HRESULT, GetDepthStencilSurface, (IDirect3DSurface9** ds))
    M(HRESULT, BeginScene, ())
    M(HRESULT, EndScene, ())
    M(HRESULT, Clear, (DWORD count, const D3DRECT* rects, DWORD flags, D3DCOLOR color, float z, DWORD stencil))
    M(HRESULT, SetTransform, (D3DTRANSFORMSTATETYPE s, const D3DMATRIX* m))
    M(HRESULT, GetTransform, (D3DTRANSFORMSTATETYPE s, D3DMATRIX* m))
    M(HRESULT, MultiplyTransform, (D3DTRANSFORMSTATETYPE s, const D3DMATRIX* m))
    M(HRESULT, SetViewport, (const D3DVIEWPORT9* vp))
    M(HRESULT, GetViewport, (D3DVIEWPORT9* vp))
    M(HRESULT, SetMaterial, (const D3DMATERIAL9* m))
    M(HRESULT, GetMaterial, (D3DMATERIAL9* m))
    M(HRESULT, SetLight, (DWORD i, const D3DLIGHT9* l))
    M(HRESULT, GetLight, (DWORD i, D3DLIGHT9* l))
    M(HRESULT, LightEnable, (DWORD i, BOOL enable))
    M(HRESULT, GetLightEnable, (DWORD i, BOOL* enable))
    M(HRESULT, SetClipPlane, (DWORD i, const float* plane))
    M(HRESULT, GetClipPlane, (DWORD i, float* plane))
    M(HRESULT, SetRenderState, (D3DRENDERSTATETYPE s, DWORD v))
    M(HRESULT, GetRenderState, (D3DRENDERSTATETYPE s, DWORD* v))
    M(HRESULT, CreateStateBlock, (D3DSTATEBLOCKTYPE t, IDirect3DStateBlock9** out))
    M(HRESULT, BeginStateBlock, ())
    M(HRESULT, EndStateBlock, (IDirect3DStateBlock9** out))
    M(HRESULT, SetClipStatus, (const D3DCLIPSTATUS9* st))
    M(HRESULT, GetClipStatus, (D3DCLIPSTATUS9* st))
    M(HRESULT, GetTexture, (DWORD stage, IDirect3DBaseTexture9** out))
    M(HRESULT, SetTexture, (DWORD stage, IDirect3DBaseTexture9* tex))
    M(HRESULT, GetTextureStageState, (DWORD stage, D3DTEXTURESTAGESTATETYPE t, DWORD* v))
    M(HRESULT, SetTextureStageState, (DWORD stage, D3DTEXTURESTAGESTATETYPE t, DWORD v))
    M(HRESULT, GetSamplerState, (DWORD s, D3DSAMPLERSTATETYPE t, DWORD* v))
    M(HRESULT, SetSamplerState, (DWORD s, D3DSAMPLERSTATETYPE t, DWORD v))
    M(HRESULT, ValidateDevice, (DWORD* passes))
    M(HRESULT, SetPaletteEntries, (UINT pal, const PALETTEENTRY* entries))
    M(HRESULT, GetPaletteEntries, (UINT pal, PALETTEENTRY* entries))
    M(HRESULT, SetCurrentTexturePalette, (UINT pal))
    M(HRESULT, GetCurrentTexturePalette, (UINT* pal))
    M(HRESULT, SetScissorRect, (const RECT* r))
    M(HRESULT, GetScissorRect, (RECT* r))
    M(HRESULT, SetSoftwareVertexProcessing, (BOOL sw))
    M(BOOL, GetSoftwareVertexProcessing, ())
    M(HRESULT, SetNPatchMode, (float segs))
    M(float, GetNPatchMode, ())
    M(HRESULT, DrawPrimitive, (D3DPRIMITIVETYPE type, UINT start, UINT count))
    M(HRESULT, DrawIndexedPrimitive, (D3DPRIMITIVETYPE type, INT base, UINT minIndex, UINT numVertices, UINT startIndex, UINT count))
    M(HRESULT, DrawPrimitiveUP, (D3DPRIMITIVETYPE type, UINT count, const void* data, UINT stride))
    M(HRESULT, DrawIndexedPrimitiveUP, (D3DPRIMITIVETYPE type, UINT minIndex, UINT numVertices, UINT count, const void* indices, D3DFORMAT fmt, const void* data, UINT stride))
    M(HRESULT, ProcessVertices, (UINT src, UINT dst, UINT count, IDirect3DVertexBuffer9* buf, IDirect3DVertexDeclaration9* decl, DWORD flags))
    M(HRESULT, CreateVertexDeclaration, (const D3DVERTEXELEMENT9* e, IDirect3DVertexDeclaration9** out))
    M(HRESULT, SetVertexDeclaration, (IDirect3DVertexDeclaration9* decl))
    M(HRESULT, GetVertexDeclaration, (IDirect3DVertexDeclaration9** out))
    M(HRESULT, SetFVF, (DWORD fvf))
    M(HRESULT, GetFVF, (DWORD* fvf))
    M(HRESULT, CreateVertexShader, (const DWORD* code, IDirect3DVertexShader9** out))
    M(HRESULT, SetVertexShader, (IDirect3DVertexShader9* s))
    M(HRESULT, GetVertexShader, (IDirect3DVertexShader9** s))
    M(HRESULT, SetVertexShaderConstantF, (UINT r, const float* d, UINT n))
    M(HRESULT, GetVertexShaderConstantF, (UINT r, float* d, UINT n))
    M(HRESULT, SetVertexShaderConstantI, (UINT r, const int* d, UINT n))
    M(HRESULT, GetVertexShaderConstantI, (UINT r, int* d, UINT n))
    M(HRESULT, SetVertexShaderConstantB, (UINT r, const BOOL* d, UINT n))
    M(HRESULT, GetVertexShaderConstantB, (UINT r, BOOL* d, UINT n))
    M(HRESULT, SetStreamSource, (UINT i, IDirect3DVertexBuffer9* buf, UINT offset, UINT stride))
    M(HRESULT, GetStreamSource, (UINT i, IDirect3DVertexBuffer9** buf, UINT* offset, UINT* stride))
    M(HRESULT, SetStreamSourceFreq, (UINT i, UINT div))
    M(HRESULT, GetStreamSourceFreq, (UINT i, UINT* div))
    M(HRESULT, SetIndices, (IDirect3DIndexBuffer9* ib))
    M(HRESULT, GetIndices, (IDirect3DIndexBuffer9** ib))
    M(HRESULT, CreatePixelShader, (const DWORD* code, IDirect3DPixelShader9** out))
    M(HRESULT, SetPixelShader, (IDirect3DPixelShader9* s))
    M(HRESULT, GetPixelShader, (IDirect3DPixelShader9** s))
    M(HRESULT, SetPixelShaderConstantF, (UINT r, const float* d, UINT n))
    M(HRESULT, GetPixelShaderConstantF, (UINT r, float* d, UINT n))
    M(HRESULT, SetPixelShaderConstantI, (UINT r, const int* d, UINT n))
    M(HRESULT, GetPixelShaderConstantI, (UINT r, int* d, UINT n))
    M(HRESULT, SetPixelShaderConstantB, (UINT r, const BOOL* d, UINT n))
    M(HRESULT, GetPixelShaderConstantB, (UINT r, BOOL* d, UINT n))
    M(HRESULT, DrawRectPatch, (UINT h, const float* segs, const D3DRECTPATCH_INFO* info))
    M(HRESULT, DrawTriPatch, (UINT h, const float* segs, const D3DTRIPATCH_INFO* info))
    M(HRESULT, DeletePatch, (UINT h))
    M(HRESULT, CreateQuery, (D3DQUERYTYPE t, IDirect3DQuery9** out))
#undef M

    // ---- state (public: the fixed-function shader reads it) ----
    DWORD rs[NUM_RS];
    DWORD tss[MAX_SAMPLERS][NUM_TSS];
    DWORD ss[MAX_SAMPLERS][NUM_SS];
    D3DMATRIX world, view, proj, texMatrix[MAX_STAGES];
    D3DMATERIAL9 material;
    D3DLIGHT9 lights[MAX_LIGHTS];
    bool lightOn[MAX_LIGHTS];
    D3DVIEWPORT9 viewport;
    RECT scissor;
    StageTexture stages[MAX_SAMPLERS];
    struct Stream { VertexBuffer* vb = nullptr; UINT offset = 0, stride = 0; } streams[MAX_STREAMS];
    IndexBuffer* indices = nullptr;
    VertexDeclaration* decl = nullptr;
    DWORD fvf = 0;
    Surface* backBuffer = nullptr;
    Surface* renderTarget = nullptr;  // referenced; backBuffer = librw's framebuffer
    Surface* depthStencil = nullptr;  // referenced; null with the back buffer = librw's depth buffer
    void* window;
    int width, height;

    // GL objects
    unsigned vao = 0, fbo = 0, upVB = 0, upIB = 0;
    unsigned samplers[MAX_SAMPLERS] = {};
    struct FFShader* ff = nullptr;

private:
    struct PaletteSlot { PALETTEENTRY e[256]; unsigned version = 0; };
    std::vector<PaletteSlot> palettes;
    UINT currentPalette = 0;
    int backBufferHeight;            // of librw's current frame buffer (CameraBegan), for the back buffer
    FFInputs inputs;
    D3DGAMMARAMP gamma;
    float clipPlanes[6][4];
    BOOL softwareVP = FALSE;
    unsigned fboRead = 0;
    int librwVAO = 0;                // librw's vertex array, back after each draw
    int librwFramebuffer = 0;        // bound by librw when a draw went to a render target of ours
    void ResetState();
    void FullViewport();
    int TargetHeight(Surface* s) const;
    bool Flipped(Surface* s) const { return s && s != backBuffer; }
    void BindSurface(unsigned framebufferTarget, unsigned fbo, Surface* s, Surface* depth);
    bool BindTarget(bool* flipY);
    void SetupDraw();
    void FinishDraw();
    bool BindVertexFormat(unsigned upBuffer, UINT upStride);
};

Device* CreateDevice(void* sdlWindow, int width, int height);
Device* TheDevice();
void OnCameraBeginUpdate(rw::Camera* cam);  // librw_glue.cpp

int PrimitiveVertexCount(D3DPRIMITIVETYPE type, UINT count);
std::vector<D3DVERTEXELEMENT9> DeclFromFVF(DWORD fvf);

} // namespace d3d
} // namespace port

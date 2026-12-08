// D3D9 resources of the port's device (d3d_device.h): buffers, vertex declarations, textures, surfaces.
// Each keeps the CPU copy that Lock returns; the GL object is filled when a draw uses it.
#include "d3d_device.h"
#include "d3d9consts.h"
#include "src/gl/glad/glad.h"
#include <string.h>
#include <algorithm>

namespace port {
namespace d3d {

template <class I, D3DRESOURCETYPE T>
HRESULT STDMETHODCALLTYPE Resource<I, T>::GetDevice(IDirect3DDevice9** out) {
    if (!out) return D3DERR_INVALIDCALL;
    device->AddRef();
    *out = device;
    return D3D_OK;
}

// ---------------------------------------------------------------- buffers

void Buffer::lock(UINT offset, UINT size, void** out, DWORD) {
    if (size == 0) size = (UINT)data.size() - offset;  // D3D: 0 locks to the end
    if (dirtyHi == dirtyLo) { dirtyLo = offset; dirtyHi = offset + size; }
    else { dirtyLo = std::min<size_t>(dirtyLo, offset); dirtyHi = std::max<size_t>(dirtyHi, offset + size); }
    *out = data.data() + offset;
}

void Buffer::upload(unsigned target) {
    if (!gl) glGenBuffers(1, &gl);
    glBindBuffer(target, gl);
    if (glSize != data.size()) {
        glBufferData(target, data.size(), data.data(), (usage & D3DUSAGE_DYNAMIC) ? GL_DYNAMIC_DRAW : GL_STATIC_DRAW);
        glSize = data.size();
    } else if (dirtyHi > dirtyLo) {
        glBufferSubData(target, dirtyLo, dirtyHi - dirtyLo, data.data() + dirtyLo);
    }
    dirtyLo = dirtyHi = 0;
}

void Buffer::release() {
    if (gl) glDeleteBuffers(1, &gl);
    gl = 0;
}

VertexBuffer::VertexBuffer(Device* d, UINT len, DWORD usage, DWORD fvf_, D3DPOOL pool) : Resource(d), fvf(fvf_) {
    buf.data.resize(len);
    buf.usage = usage;
    buf.pool = pool;
}
VertexBuffer::~VertexBuffer() { buf.release(); }
HRESULT STDMETHODCALLTYPE VertexBuffer::Lock(UINT offset, UINT size, void** data, DWORD flags) {
    if (!data || offset > buf.data.size() || offset + size > buf.data.size()) return D3DERR_INVALIDCALL;
    buf.lock(offset, size, data, flags);
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE VertexBuffer::GetDesc(D3DVERTEXBUFFER_DESC* d) {
    d->Format = D3DFMT_VERTEXDATA; d->Type = D3DRTYPE_VERTEXBUFFER; d->Usage = buf.usage; d->Pool = buf.pool;
    d->Size = (UINT)buf.data.size(); d->FVF = fvf;
    return D3D_OK;
}

IndexBuffer::IndexBuffer(Device* d, UINT len, DWORD usage, D3DFORMAT fmt, D3DPOOL pool) : Resource(d), format(fmt) {
    buf.data.resize(len);
    buf.usage = usage;
    buf.pool = pool;
}
IndexBuffer::~IndexBuffer() { buf.release(); }
HRESULT STDMETHODCALLTYPE IndexBuffer::Lock(UINT offset, UINT size, void** data, DWORD flags) {
    if (!data || offset > buf.data.size() || offset + size > buf.data.size()) return D3DERR_INVALIDCALL;
    buf.lock(offset, size, data, flags);
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE IndexBuffer::GetDesc(D3DINDEXBUFFER_DESC* d) {
    d->Format = format; d->Type = D3DRTYPE_INDEXBUFFER; d->Usage = buf.usage; d->Pool = buf.pool;
    d->Size = (UINT)buf.data.size();
    return D3D_OK;
}

// ---------------------------------------------------------------- vertex declarations

VertexDeclaration::VertexDeclaration(Device* d, const D3DVERTEXELEMENT9* e) : device(d) {
    for (; e->Stream != 0xFF; e++) elements.push_back(*e);  // D3DDECL_END(): Stream 0xFF
}
HRESULT STDMETHODCALLTYPE VertexDeclaration::GetDevice(IDirect3DDevice9** out) {
    device->AddRef();
    *out = device;
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE VertexDeclaration::GetDeclaration(D3DVERTEXELEMENT9* out, UINT* count) {
    if (!count) return D3DERR_INVALIDCALL;
    UINT n = (UINT)elements.size() + 1;
    if (out) {
        std::copy(elements.begin(), elements.end(), out);
        out[n - 1] = D3DVERTEXELEMENT9{0xFF, 0, D3DDECLTYPE_UNUSED, 0, 0, 0};
    }
    *count = n;
    return D3D_OK;
}

// Declaration elements of a fixed-function vertex format (the SDK's D3DFVF_* layout, in its order)
std::vector<D3DVERTEXELEMENT9> DeclFromFVF(DWORD fvf) {
    std::vector<D3DVERTEXELEMENT9> e;
    WORD off = 0;
    auto add = [&](BYTE type, BYTE usage, BYTE index, WORD size) {
        e.push_back(D3DVERTEXELEMENT9{0, off, type, D3DDECLMETHOD_DEFAULT, usage, index});
        off += size;
    };
    int blend = 0;
    switch (fvf & D3DFVF_POSITION_MASK) {
    case D3DFVF_XYZ: add(D3DDECLTYPE_FLOAT3, D3DDECLUSAGE_POSITION, 0, 12); break;
    case D3DFVF_XYZRHW: add(D3DDECLTYPE_FLOAT4, D3DDECLUSAGE_POSITIONT, 0, 16); break;
    case D3DFVF_XYZW: add(D3DDECLTYPE_FLOAT4, D3DDECLUSAGE_POSITION, 0, 16); break;
    case D3DFVF_XYZB1: blend = 1; break;
    case D3DFVF_XYZB2: blend = 2; break;
    case D3DFVF_XYZB3: blend = 3; break;
    case D3DFVF_XYZB4: blend = 4; break;
    case D3DFVF_XYZB5: blend = 5; break;
    }
    if (blend) {
        add(D3DDECLTYPE_FLOAT3, D3DDECLUSAGE_POSITION, 0, 12);
        bool lastIsIndices = (fvf & (D3DFVF_LASTBETA_UBYTE4 | D3DFVF_LASTBETA_D3DCOLOR)) != 0;
        int weights = lastIsIndices ? blend - 1 : blend;
        if (weights > 0) add((BYTE)(D3DDECLTYPE_FLOAT1 + weights - 1), D3DDECLUSAGE_BLENDWEIGHT, 0, (WORD)(4 * weights));
        if (lastIsIndices)
            add((fvf & D3DFVF_LASTBETA_D3DCOLOR) ? D3DDECLTYPE_D3DCOLOR : D3DDECLTYPE_UBYTE4, D3DDECLUSAGE_BLENDINDICES, 0, 4);
    }
    if (fvf & D3DFVF_NORMAL) add(D3DDECLTYPE_FLOAT3, D3DDECLUSAGE_NORMAL, 0, 12);
    if (fvf & D3DFVF_PSIZE) add(D3DDECLTYPE_FLOAT1, D3DDECLUSAGE_PSIZE, 0, 4);
    if (fvf & D3DFVF_DIFFUSE) add(D3DDECLTYPE_D3DCOLOR, D3DDECLUSAGE_COLOR, 0, 4);
    if (fvf & D3DFVF_SPECULAR) add(D3DDECLTYPE_D3DCOLOR, D3DDECLUSAGE_COLOR, 1, 4);
    int tex = (fvf & D3DFVF_TEXCOUNT_MASK) >> D3DFVF_TEXCOUNT_SHIFT;
    for (int i = 0; i < tex; i++) {
        // D3DFVF_TEXCOORDSIZEn: 2 bits per set, 0 = 2 floats, 1 = 3, 2 = 4, 3 = 1
        static const BYTE types[4] = {D3DDECLTYPE_FLOAT2, D3DDECLTYPE_FLOAT3, D3DDECLTYPE_FLOAT4, D3DDECLTYPE_FLOAT1};
        static const WORD sizes[4] = {8, 12, 16, 4};
        int f = (fvf >> (16 + i * 2)) & 3;
        add(types[f], D3DDECLUSAGE_TEXCOORD, (BYTE)i, sizes[f]);
    }
    return e;
}

// ---------------------------------------------------------------- formats

#define SW(r, g, b, a) {r, g, b, a}
static const FormatInfo kFormats[] = {
    // d3d                bpp blk internal                         format          type                              swizzle
    {D3DFMT_A8R8G8B8,     4, 0, GL_RGBA8,                          GL_BGRA,        GL_UNSIGNED_BYTE,                 SW(0, 0, 0, 0), false},
    {D3DFMT_X8R8G8B8,     4, 0, GL_RGBA8,                          GL_BGRA,        GL_UNSIGNED_BYTE,                 SW(GL_RED, GL_GREEN, GL_BLUE, GL_ONE), false},
    {D3DFMT_R5G6B5,       2, 0, GL_RGB565,                         GL_RGB,         GL_UNSIGNED_SHORT_5_6_5,          SW(0, 0, 0, 0), false},
    {D3DFMT_A1R5G5B5,     2, 0, GL_RGB5_A1,                        GL_BGRA,        GL_UNSIGNED_SHORT_1_5_5_5_REV,    SW(0, 0, 0, 0), false},
    {D3DFMT_X1R5G5B5,     2, 0, GL_RGB5_A1,                        GL_BGRA,        GL_UNSIGNED_SHORT_1_5_5_5_REV,    SW(GL_RED, GL_GREEN, GL_BLUE, GL_ONE), false},
    {D3DFMT_A4R4G4B4,     2, 0, GL_RGBA4,                          GL_BGRA,        GL_UNSIGNED_SHORT_4_4_4_4_REV,    SW(0, 0, 0, 0), false},
    {D3DFMT_X4R4G4B4,     2, 0, GL_RGBA4,                          GL_BGRA,        GL_UNSIGNED_SHORT_4_4_4_4_REV,    SW(GL_RED, GL_GREEN, GL_BLUE, GL_ONE), false},
    {D3DFMT_A8,           1, 0, GL_R8,                             GL_RED,         GL_UNSIGNED_BYTE,                 SW(GL_ZERO, GL_ZERO, GL_ZERO, GL_RED), false},
    {D3DFMT_L8,           1, 0, GL_R8,                             GL_RED,         GL_UNSIGNED_BYTE,                 SW(GL_RED, GL_RED, GL_RED, GL_ONE), false},
    {D3DFMT_A8L8,         2, 0, GL_RG8,                            GL_RG,          GL_UNSIGNED_BYTE,                 SW(GL_RED, GL_RED, GL_RED, GL_GREEN), false},
    // P8 / A8P8: the CPU copy holds indices; the GL texture holds RGBA through the current palette
    {D3DFMT_P8,           1, 0, GL_RGBA8,                          GL_RGBA,        GL_UNSIGNED_BYTE,                 SW(0, 0, 0, 0), false},
    {D3DFMT_A8P8,         2, 0, GL_RGBA8,                          GL_RGBA,        GL_UNSIGNED_BYTE,                 SW(0, 0, 0, 0), false},
    {D3DFMT_DXT1,         0, 8, GL_COMPRESSED_RGBA_S3TC_DXT1_EXT,  0,              0,                                SW(0, 0, 0, 0), false},
    {D3DFMT_DXT2,         0, 16, GL_COMPRESSED_RGBA_S3TC_DXT3_EXT, 0,              0,                                SW(0, 0, 0, 0), false},
    {D3DFMT_DXT3,         0, 16, GL_COMPRESSED_RGBA_S3TC_DXT3_EXT, 0,              0,                                SW(0, 0, 0, 0), false},
    {D3DFMT_DXT4,         0, 16, GL_COMPRESSED_RGBA_S3TC_DXT5_EXT, 0,              0,                                SW(0, 0, 0, 0), false},
    {D3DFMT_DXT5,         0, 16, GL_COMPRESSED_RGBA_S3TC_DXT5_EXT, 0,              0,                                SW(0, 0, 0, 0), false},
    {D3DFMT_D16,          2, 0, GL_DEPTH_COMPONENT16,              GL_DEPTH_COMPONENT, GL_UNSIGNED_SHORT,            SW(0, 0, 0, 0), true},
    {D3DFMT_D24X8,        4, 0, GL_DEPTH24_STENCIL8,               GL_DEPTH_STENCIL, GL_UNSIGNED_INT_24_8,           SW(0, 0, 0, 0), true},
    {D3DFMT_D24S8,        4, 0, GL_DEPTH24_STENCIL8,               GL_DEPTH_STENCIL, GL_UNSIGNED_INT_24_8,           SW(0, 0, 0, 0), true},
    {D3DFMT_D32,          4, 0, GL_DEPTH24_STENCIL8,               GL_DEPTH_STENCIL, GL_UNSIGNED_INT_24_8,           SW(0, 0, 0, 0), true},
};
#undef SW

const FormatInfo* LookupFormat(D3DFORMAT f) {
    for (const FormatInfo& i : kFormats)
        if (i.d3d == f) return &i;
    return nullptr;
}

static UINT RowBytes(const FormatInfo* fi, UINT w) {
    return fi->blockBytes ? std::max(1u, (w + 3) / 4) * fi->blockBytes : w * fi->bytesPerPixel;
}
static UINT Rows(const FormatInfo* fi, UINT h) { return fi->blockBytes ? std::max(1u, (h + 3) / 4) : h; }

// ---------------------------------------------------------------- textures

void TextureStore::init(Device* d, UINT w, UINT h, UINT nlevels, DWORD usage_, D3DFORMAT fmt, D3DPOOL pool_, bool cube_) {
    device = d; format = fmt; info = LookupFormat(fmt); usage = usage_; pool = pool_; cube = cube_;
    UINT full = 1;
    for (UINT m = std::max(w, h); m > 1; m >>= 1) full++;
    levelCount = (nlevels == 0 || nlevels > full) ? full : nlevels;
    if (usage & D3DUSAGE_AUTOGENMIPMAP) levelCount = (nlevels == 1) ? 1 : full;  // one visible level, GL makes the rest
    UINT faces = cube ? 6 : 1;
    levels.resize(faces * levelCount);
    surfaces.assign(faces * levelCount, nullptr);
    for (UINT f = 0; f < faces; f++)
        for (UINT l = 0; l < levelCount; l++) {
            Level& lv = level(f, l);
            lv.width = std::max(1u, w >> l);
            lv.height = std::max(1u, h >> l);
            lv.pitch = info ? RowBytes(info, lv.width) : lv.width * 4;
            // render targets and depth textures live on the GPU only
            if (!(usage & (D3DUSAGE_RENDERTARGET | D3DUSAGE_DEPTHSTENCIL)))
                lv.bits.assign((size_t)lv.pitch * (info ? Rows(info, lv.height) : lv.height), 0);
        }
    if (!info) GTA_PORT_TODO("d3d: texture format without a GL mapping");
    if (usage & (D3DUSAGE_RENDERTARGET | D3DUSAGE_DEPTHSTENCIL)) {
        // allocate now: a render target is drawn to before anything uploads it
        for (Level& lv : levels) lv.dirty = true;
        anyDirty = true;
        bind();
    }
}

void TextureStore::destroy() {
    for (Surface*& s : surfaces) {
        if (s) { s->store = nullptr; s->container = nullptr; }
        s = nullptr;
    }
    if (gl) glDeleteTextures(1, &gl);
    gl = 0;
}

unsigned TextureStore::target() const { return cube ? GL_TEXTURE_CUBE_MAP : GL_TEXTURE_2D; }

// Expands P8 / A8P8 indices to RGBA through a palette (PALETTEENTRY: red, green, blue, flags = alpha in D3D9)
static void ExpandPalette(const Level& lv, D3DFORMAT fmt, const PALETTEENTRY* pal, std::vector<uint8_t>& out) {
    out.resize((size_t)lv.width * lv.height * 4);
    for (UINT y = 0; y < lv.height; y++)
        for (UINT x = 0; x < lv.width; x++) {
            const uint8_t* src = lv.bits.data() + y * lv.pitch + x * (fmt == D3DFMT_A8P8 ? 2 : 1);
            const PALETTEENTRY& p = pal[src[0]];
            uint8_t* dst = out.data() + ((size_t)y * lv.width + x) * 4;
            dst[0] = p.peRed; dst[1] = p.peGreen; dst[2] = p.peBlue;
            dst[3] = fmt == D3DFMT_A8P8 ? src[1] : p.peFlags;
        }
}

unsigned TextureStore::bind() {
    if (!info) return 0;
    GLenum tgt = target();
    bool fresh = gl == 0;
    if (fresh) {
        glGenTextures(1, &gl);
        glBindTexture(tgt, gl);
        glTexParameteri(tgt, GL_TEXTURE_BASE_LEVEL, 0);
        glTexParameteri(tgt, GL_TEXTURE_MAX_LEVEL, (usage & D3DUSAGE_AUTOGENMIPMAP) ? 1000 : (GLint)levelCount - 1);
        if (info->swizzle[0]) {
            GLint sw[4] = {info->swizzle[0], info->swizzle[1], info->swizzle[2], info->swizzle[3]};
            glTexParameteriv(tgt, GL_TEXTURE_SWIZZLE_RGBA, sw);
        }
    } else {
        glBindTexture(tgt, gl);
    }
    bool paletted = format == D3DFMT_P8 || format == D3DFMT_A8P8;
    unsigned palVersion = 0;
    const PALETTEENTRY* pal = paletted ? device->Palette(device->CurrentPalette(), &palVersion) : nullptr;
    if (paletted && (paletteIndex != device->CurrentPalette() || paletteVersion != palVersion)) {
        for (Level& lv : levels) lv.dirty = true;
        anyDirty = true;
        paletteIndex = device->CurrentPalette();
        paletteVersion = palVersion;
    }
    if (!anyDirty) return gl;
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    std::vector<uint8_t> expanded;
    UINT faces = cube ? 6 : 1;
    for (UINT f = 0; f < faces; f++)
        for (UINT l = 0; l < levelCount; l++) {
            Level& lv = level(f, l);
            if (!lv.dirty) continue;
            lv.dirty = false;
            GLenum t = cube ? GL_TEXTURE_CUBE_MAP_POSITIVE_X + f : GL_TEXTURE_2D;  // D3D face order = GL's
            const void* px = lv.bits.empty() ? nullptr : lv.bits.data();
            if (paletted && px) {
                ExpandPalette(lv, format, pal, expanded);
                px = expanded.data();
            }
            if (info->blockBytes) {
                if (px)
                    glCompressedTexImage2D(t, l, info->internalFormat, lv.width, lv.height, 0,
                                           (GLsizei)lv.bits.size(), px);
            } else {
                glTexImage2D(t, l, info->internalFormat, lv.width, lv.height, 0, info->format, info->type, px);
            }
        }
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    if (usage & D3DUSAGE_AUTOGENMIPMAP) glGenerateMipmap(tgt);
    anyDirty = false;
    return gl;
}

HRESULT TextureStore::lockRect(UINT face, UINT l, D3DLOCKED_RECT* out, const RECT* rect, DWORD flags) {
    if (l >= levelCount || !out) return D3DERR_INVALIDCALL;
    Level& lv = level(face, l);
    if (lv.bits.empty()) {
        GTA_PORT_TODO("d3d: LockRect of a render target texture (read back from GL)");
        return D3DERR_INVALIDCALL;
    }
    size_t off = 0;
    if (rect) {
        UINT x = rect->left, y = rect->top;
        if (info && info->blockBytes) { x /= 4; y /= 4; off = (size_t)y * lv.pitch + x * info->blockBytes; }
        else off = (size_t)y * lv.pitch + x * (info ? info->bytesPerPixel : 4);
    }
    out->Pitch = lv.pitch;
    out->pBits = lv.bits.data() + off;
    if (!(flags & D3DLOCK_READONLY)) { lv.dirty = true; anyDirty = true; }
    return D3D_OK;
}

HRESULT TextureStore::unlockRect(UINT face, UINT l) {
    if (l >= levelCount) return D3DERR_INVALIDCALL;
    return D3D_OK;
}

HRESULT TextureStore::getSurface(UINT face, UINT l, IDirect3DSurface9** out, IUnknown* container) {
    if (l >= levelCount || !out) return D3DERR_INVALIDCALL;
    Surface*& s = surfaces[face * levelCount + l];
    if (!s) {
        s = new Surface(device, Surface::TEXTURE_LEVEL);
        s->refs = 0;  // owned by the texture; AddRef below gives the caller its reference
        s->store = this; s->container = container; s->face = face; s->level = l;
        s->format = format; s->usage = usage; s->pool = pool;
        s->width = level(face, l).width; s->height = level(face, l).height;
    }
    s->AddRef();
    *out = s;
    return D3D_OK;
}

void TextureStore::getDesc(UINT l, D3DSURFACE_DESC* d) const {
    const Level& lv = levels[l];
    memset(d, 0, sizeof(*d));
    d->Format = format; d->Type = D3DRTYPE_SURFACE; d->Usage = usage; d->Pool = pool;
    d->Width = lv.width; d->Height = lv.height;
}

Texture::Texture(Device* d, UINT w, UINT h, UINT levels, DWORD usage, D3DFORMAT fmt, D3DPOOL pool) : Resource(d) {
    store.init(d, w, h, levels, usage, fmt, pool, false);
}
Texture::~Texture() { store.destroy(); }
void STDMETHODCALLTYPE Texture::GenerateMipSubLevels() { if (store.gl) { glBindTexture(GL_TEXTURE_2D, store.bind()); glGenerateMipmap(GL_TEXTURE_2D); } }
HRESULT STDMETHODCALLTYPE Texture::GetLevelDesc(UINT l, D3DSURFACE_DESC* d) {
    if (l >= store.levelCount) return D3DERR_INVALIDCALL;
    store.getDesc(l, d);
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Texture::GetSurfaceLevel(UINT l, IDirect3DSurface9** out) { return store.getSurface(0, l, out, this); }
HRESULT STDMETHODCALLTYPE Texture::LockRect(UINT l, D3DLOCKED_RECT* out, const RECT* rect, DWORD flags) { return store.lockRect(0, l, out, rect, flags); }
HRESULT STDMETHODCALLTYPE Texture::UnlockRect(UINT l) { return store.unlockRect(0, l); }

CubeTexture::CubeTexture(Device* d, UINT edge, UINT levels, DWORD usage, D3DFORMAT fmt, D3DPOOL pool) : Resource(d) {
    store.init(d, edge, edge, levels, usage, fmt, pool, true);
}
CubeTexture::~CubeTexture() { store.destroy(); }
void STDMETHODCALLTYPE CubeTexture::GenerateMipSubLevels() { if (store.gl) { glBindTexture(GL_TEXTURE_CUBE_MAP, store.bind()); glGenerateMipmap(GL_TEXTURE_CUBE_MAP); } }
HRESULT STDMETHODCALLTYPE CubeTexture::GetLevelDesc(UINT l, D3DSURFACE_DESC* d) {
    if (l >= store.levelCount) return D3DERR_INVALIDCALL;
    store.getDesc(l, d);
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE CubeTexture::GetCubeMapSurface(D3DCUBEMAP_FACES f, UINT l, IDirect3DSurface9** out) { return store.getSurface(f, l, out, this); }
HRESULT STDMETHODCALLTYPE CubeTexture::LockRect(D3DCUBEMAP_FACES f, UINT l, D3DLOCKED_RECT* out, const RECT* rect, DWORD flags) { return store.lockRect(f, l, out, rect, flags); }
HRESULT STDMETHODCALLTYPE CubeTexture::UnlockRect(D3DCUBEMAP_FACES f, UINT l) { return store.unlockRect(f, l); }

// ---------------------------------------------------------------- surfaces

Surface::~Surface() {
    if (renderbuffer) glDeleteRenderbuffers(1, &renderbuffer);
}

// A texture level counts its references on the texture (D3D9: a level keeps its container alive)
ULONG STDMETHODCALLTYPE Surface::AddRef() {
    if (kind == TEXTURE_LEVEL && container) { refs++; return container->AddRef(); }
    return ++refs;
}
ULONG STDMETHODCALLTYPE Surface::Release() {
    if (kind == TEXTURE_LEVEL && container) { refs--; return container->Release(); }
    if (kind == TEXTURE_LEVEL) { if (--refs == 0) delete this; return refs; }  // texture already gone
    ULONG r = --refs;
    if (r == 0) delete this;
    return r;
}

HRESULT STDMETHODCALLTYPE Surface::GetContainer(REFIID, void** out) {
    if (!out) return D3DERR_INVALIDCALL;
    if (container) { container->AddRef(); *out = container; return D3D_OK; }
    device->AddRef();
    *out = device;
    return D3D_OK;
}

HRESULT STDMETHODCALLTYPE Surface::GetDesc(D3DSURFACE_DESC* d) {
    memset(d, 0, sizeof(*d));
    d->Format = format; d->Type = D3DRTYPE_SURFACE; d->Usage = usage; d->Pool = pool;
    d->Width = width; d->Height = height;
    return D3D_OK;
}

Level* Surface::cpuLevel() {
    if (kind == PLAIN) return &plain;
    if (kind == TEXTURE_LEVEL && store) {
        Level& lv = store->level(face, level);
        return lv.bits.empty() ? nullptr : &lv;
    }
    return nullptr;
}

HRESULT STDMETHODCALLTYPE Surface::LockRect(D3DLOCKED_RECT* out, const RECT* rect, DWORD flags) {
    if (kind == TEXTURE_LEVEL && store) return store->lockRect(face, level, out, rect, flags);
    if (kind == PLAIN) {
        const FormatInfo* fi = LookupFormat(format);
        size_t off = rect ? (size_t)rect->top * plain.pitch + rect->left * (fi ? fi->bytesPerPixel : 4) : 0;
        out->Pitch = plain.pitch;
        out->pBits = plain.bits.data() + off;
        return D3D_OK;
    }
    GTA_PORT_TODO("d3d: LockRect of a render target / back buffer surface");
    return D3DERR_INVALIDCALL;
}

HRESULT STDMETHODCALLTYPE Surface::UnlockRect() { return D3D_OK; }
HRESULT STDMETHODCALLTYPE Surface::GetDC(HDC*) { GTA_PORT_TODO("d3d: IDirect3DSurface9::GetDC"); return D3DERR_INVALIDCALL; }
HRESULT STDMETHODCALLTYPE Surface::ReleaseDC(HDC) { return D3DERR_INVALIDCALL; }

template struct Resource<IDirect3DVertexBuffer9, D3DRTYPE_VERTEXBUFFER>;
template struct Resource<IDirect3DIndexBuffer9, D3DRTYPE_INDEXBUFFER>;
template struct Resource<IDirect3DTexture9, D3DRTYPE_TEXTURE>;
template struct Resource<IDirect3DCubeTexture9, D3DRTYPE_CUBETEXTURE>;
template struct Resource<IDirect3DSurface9, D3DRTYPE_SURFACE>;

} // namespace d3d
} // namespace port

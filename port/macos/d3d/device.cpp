// The port's IDirect3DDevice9 on GL 3.3 (d3d_device.h): state, render targets, clears, draws.
#include "d3d_device.h"
#include "d3d9consts.h"
#include "ffshader.h"
#include "src/gl/glad/glad.h"
#include <SDL3/SDL.h>
#include <stdio.h>
#include <string.h>
#include <algorithm>
#include <set>
#include <string>

namespace rw { namespace gl3 { void invalidateGlState(void); } }

namespace port {
namespace d3d {

static Device* gTheDevice;
Device* TheDevice() { return gTheDevice; }

// State the device does not emulate: one line per kind, the game goes on (a stop would hide the next one)
static void Unemulated(const char* what) {
    static std::set<std::string> seen;
    if (seen.insert(what).second) fprintf(stderr, "[port] d3d: not emulated: %s\n", what);
}

static float AsFloat(DWORD v) { float f; memcpy(&f, &v, 4); return f; }
static DWORD FloatBits(float f) { DWORD v; memcpy(&v, &f, 4); return v; }
static const D3DMATRIX kIdentity = {{{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}}};

Device* CreateDevice(void* sdlWindow, int width, int height) {
    if (!gTheDevice) gTheDevice = new Device(sdlWindow, width, height);
    return gTheDevice;
}

Device::Device(void* w, int wd, int ht) : window(w), width(wd), height(ht), backBufferHeight(ht) {
    glGenVertexArrays(1, &vao);
    glGenFramebuffers(1, &fbo);
    glGenFramebuffers(1, &fboRead);
    glGenBuffers(1, &upVB);
    glGenBuffers(1, &upIB);
    glGenSamplers(MAX_SAMPLERS, samplers);
    ff = CreateFFShader();
    backBuffer = new Surface(this, Surface::BACKBUFFER);
    backBuffer->format = D3DFMT_X8R8G8B8;
    backBuffer->usage = D3DUSAGE_RENDERTARGET;
    backBuffer->width = wd;
    backBuffer->height = ht;
    for (int i = 0; i < 256; i++) gamma.red[i] = gamma.green[i] = gamma.blue[i] = (WORD)(i * 257);
    renderTarget = backBuffer;
    backBuffer->AddRef();
    ResetState();
    rw::gl3::invalidateGlState();
}

Device::~Device() {
    ResetState();
    if (renderTarget) renderTarget->Release();
    if (depthStencil) depthStencil->Release();
    backBuffer->Release();
    DestroyFFShader(ff);
    glDeleteSamplers(MAX_SAMPLERS, samplers);
    glDeleteBuffers(1, &upVB);
    glDeleteBuffers(1, &upIB);
    glDeleteFramebuffers(1, &fbo);
    glDeleteFramebuffers(1, &fboRead);
    glDeleteVertexArrays(1, &vao);
    if (gTheDevice == this) gTheDevice = nullptr;
}

// The D3D9 device defaults (SDK documentation of each state)
void Device::ResetState() {
    memset(rs, 0, sizeof rs);
    rs[D3DRS_ZENABLE] = D3DZB_TRUE;
    rs[D3DRS_FILLMODE] = D3DFILL_SOLID;
    rs[D3DRS_SHADEMODE] = D3DSHADE_GOURAUD;
    rs[D3DRS_ZWRITEENABLE] = TRUE;
    rs[D3DRS_LASTPIXEL] = TRUE;
    rs[D3DRS_SRCBLEND] = D3DBLEND_ONE;
    rs[D3DRS_DESTBLEND] = D3DBLEND_ZERO;
    rs[D3DRS_CULLMODE] = D3DCULL_CCW;
    rs[D3DRS_ZFUNC] = D3DCMP_LESSEQUAL;
    rs[D3DRS_ALPHAFUNC] = D3DCMP_ALWAYS;
    rs[D3DRS_FOGEND] = FloatBits(1.0f);
    rs[D3DRS_FOGDENSITY] = FloatBits(1.0f);
    rs[D3DRS_STENCILFAIL] = rs[D3DRS_STENCILZFAIL] = rs[D3DRS_STENCILPASS] = D3DSTENCILOP_KEEP;
    rs[D3DRS_STENCILFUNC] = D3DCMP_ALWAYS;
    rs[D3DRS_STENCILMASK] = rs[D3DRS_STENCILWRITEMASK] = 0xFFFFFFFF;
    rs[D3DRS_TEXTUREFACTOR] = 0xFFFFFFFF;
    rs[D3DRS_CLIPPING] = TRUE;
    rs[D3DRS_LIGHTING] = TRUE;
    rs[D3DRS_COLORVERTEX] = TRUE;
    rs[D3DRS_LOCALVIEWER] = TRUE;
    rs[D3DRS_DIFFUSEMATERIALSOURCE] = D3DMCS_COLOR1;
    rs[D3DRS_SPECULARMATERIALSOURCE] = D3DMCS_COLOR2;
    rs[D3DRS_AMBIENTMATERIALSOURCE] = D3DMCS_MATERIAL;
    rs[D3DRS_EMISSIVEMATERIALSOURCE] = D3DMCS_MATERIAL;
    rs[D3DRS_POINTSIZE] = FloatBits(1.0f);
    rs[D3DRS_POINTSIZE_MAX] = FloatBits(64.0f);
    rs[D3DRS_POINTSCALE_A] = FloatBits(1.0f);
    rs[D3DRS_MULTISAMPLEANTIALIAS] = TRUE;
    rs[D3DRS_MULTISAMPLEMASK] = 0xFFFFFFFF;
    rs[D3DRS_COLORWRITEENABLE] = rs[D3DRS_COLORWRITEENABLE1] = rs[D3DRS_COLORWRITEENABLE2] = rs[D3DRS_COLORWRITEENABLE3] = 0xF;
    rs[D3DRS_BLENDOP] = rs[D3DRS_BLENDOPALPHA] = D3DBLENDOP_ADD;
    rs[D3DRS_CCW_STENCILFAIL] = rs[D3DRS_CCW_STENCILZFAIL] = rs[D3DRS_CCW_STENCILPASS] = D3DSTENCILOP_KEEP;
    rs[D3DRS_CCW_STENCILFUNC] = D3DCMP_ALWAYS;
    rs[D3DRS_BLENDFACTOR] = 0xFFFFFFFF;
    rs[D3DRS_SRCBLENDALPHA] = D3DBLEND_ONE;
    rs[D3DRS_DESTBLENDALPHA] = D3DBLEND_ZERO;
    memset(tss, 0, sizeof tss);
    for (DWORD s = 0; s < MAX_SAMPLERS; s++) {
        DWORD* t = tss[s];
        t[D3DTSS_COLOROP] = s == 0 ? D3DTOP_MODULATE : D3DTOP_DISABLE;
        t[D3DTSS_COLORARG1] = D3DTA_TEXTURE;
        t[D3DTSS_COLORARG2] = D3DTA_CURRENT;
        t[D3DTSS_ALPHAOP] = s == 0 ? D3DTOP_SELECTARG1 : D3DTOP_DISABLE;
        t[D3DTSS_ALPHAARG1] = D3DTA_TEXTURE;
        t[D3DTSS_ALPHAARG2] = D3DTA_CURRENT;
        t[D3DTSS_TEXCOORDINDEX] = s;
        t[D3DTSS_COLORARG0] = t[D3DTSS_ALPHAARG0] = t[D3DTSS_RESULTARG] = D3DTA_CURRENT;
        DWORD* p = ss[s];
        memset(ss[s], 0, sizeof ss[s]);
        p[D3DSAMP_ADDRESSU] = p[D3DSAMP_ADDRESSV] = p[D3DSAMP_ADDRESSW] = D3DTADDRESS_WRAP;
        p[D3DSAMP_MAGFILTER] = p[D3DSAMP_MINFILTER] = D3DTEXF_POINT;
        p[D3DSAMP_MIPFILTER] = D3DTEXF_NONE;
        p[D3DSAMP_MAXANISOTROPY] = 1;
        SetTexture(s, nullptr);
    }
    world = view = proj = kIdentity;
    for (D3DMATRIX& m : texMatrix) m = kIdentity;
    memset(&material, 0, sizeof material);
    memset(lights, 0, sizeof lights);
    memset(lightOn, 0, sizeof lightOn);
    memset(clipPlanes, 0, sizeof clipPlanes);
    for (UINT i = 0; i < MAX_STREAMS; i++) SetStreamSource(i, nullptr, 0, 0);
    SetIndices(nullptr);
    SetVertexDeclaration(nullptr);
    fvf = 0;
    FullViewport();
}

void Device::FullViewport() {
    Surface* t = renderTarget ? renderTarget : backBuffer;
    viewport = D3DVIEWPORT9{0, 0, t->width, t->height, 0.0f, 1.0f};
    scissor = RECT{0, 0, (LONG)t->width, (LONG)t->height};
}

void Device::CameraBegan(int x, int y, int w, int h, int targetHeight) {
    backBufferHeight = targetHeight;
    backBuffer->width = x + w;
    backBuffer->height = targetHeight;
    if (renderTarget == backBuffer) viewport = D3DVIEWPORT9{(DWORD)x, (DWORD)y, (DWORD)w, (DWORD)h, 0.0f, 1.0f};
}

int Device::TargetHeight(Surface* s) const { return s == backBuffer ? backBufferHeight : (int)s->height; }

// ---------------------------------------------------------------- GL mapping tables

static GLenum Cmp(DWORD f) {
    switch (f) {
    case D3DCMP_NEVER: return GL_NEVER;
    case D3DCMP_LESS: return GL_LESS;
    case D3DCMP_EQUAL: return GL_EQUAL;
    case D3DCMP_LESSEQUAL: return GL_LEQUAL;
    case D3DCMP_GREATER: return GL_GREATER;
    case D3DCMP_NOTEQUAL: return GL_NOTEQUAL;
    case D3DCMP_GREATEREQUAL: return GL_GEQUAL;
    }
    return GL_ALWAYS;
}

static GLenum Blend(DWORD b) {
    switch (b) {
    case D3DBLEND_ZERO: return GL_ZERO;
    case D3DBLEND_ONE: return GL_ONE;
    case D3DBLEND_SRCCOLOR: return GL_SRC_COLOR;
    case D3DBLEND_INVSRCCOLOR: return GL_ONE_MINUS_SRC_COLOR;
    case D3DBLEND_SRCALPHA: return GL_SRC_ALPHA;
    case D3DBLEND_INVSRCALPHA: return GL_ONE_MINUS_SRC_ALPHA;
    case D3DBLEND_DESTALPHA: return GL_DST_ALPHA;
    case D3DBLEND_INVDESTALPHA: return GL_ONE_MINUS_DST_ALPHA;
    case D3DBLEND_DESTCOLOR: return GL_DST_COLOR;
    case D3DBLEND_INVDESTCOLOR: return GL_ONE_MINUS_DST_COLOR;
    case D3DBLEND_SRCALPHASAT: return GL_SRC_ALPHA_SATURATE;
    case D3DBLEND_BLENDFACTOR: return GL_CONSTANT_COLOR;
    case D3DBLEND_INVBLENDFACTOR: return GL_ONE_MINUS_CONSTANT_COLOR;
    }
    return GL_ONE;
}

static GLenum BlendOp(DWORD o) {
    switch (o) {
    case D3DBLENDOP_SUBTRACT: return GL_FUNC_SUBTRACT;
    case D3DBLENDOP_REVSUBTRACT: return GL_FUNC_REVERSE_SUBTRACT;
    case D3DBLENDOP_MIN: return GL_MIN;
    case D3DBLENDOP_MAX: return GL_MAX;
    }
    return GL_FUNC_ADD;
}

static GLenum StencilOp(DWORD o) {
    switch (o) {
    case D3DSTENCILOP_ZERO: return GL_ZERO;
    case D3DSTENCILOP_REPLACE: return GL_REPLACE;
    case D3DSTENCILOP_INCRSAT: return GL_INCR;
    case D3DSTENCILOP_DECRSAT: return GL_DECR;
    case D3DSTENCILOP_INVERT: return GL_INVERT;
    case D3DSTENCILOP_INCR: return GL_INCR_WRAP;
    case D3DSTENCILOP_DECR: return GL_DECR_WRAP;
    }
    return GL_KEEP;
}

static GLenum Address(DWORD a) {
    switch (a) {
    case D3DTADDRESS_MIRROR: return GL_MIRRORED_REPEAT;
    case D3DTADDRESS_CLAMP: return GL_CLAMP_TO_EDGE;
    case D3DTADDRESS_BORDER: return GL_CLAMP_TO_BORDER;
    case D3DTADDRESS_MIRRORONCE: return GL_MIRRORED_REPEAT;
    }
    return GL_REPEAT;
}

static GLenum PrimMode(D3DPRIMITIVETYPE t) {
    switch (t) {
    case D3DPT_POINTLIST: return GL_POINTS;
    case D3DPT_LINELIST: return GL_LINES;
    case D3DPT_LINESTRIP: return GL_LINE_STRIP;
    case D3DPT_TRIANGLESTRIP: return GL_TRIANGLE_STRIP;
    case D3DPT_TRIANGLEFAN: return GL_TRIANGLE_FAN;
    }
    return GL_TRIANGLES;
}

int PrimitiveVertexCount(D3DPRIMITIVETYPE t, UINT n) {
    switch (t) {
    case D3DPT_POINTLIST: return n;
    case D3DPT_LINELIST: return n * 2;
    case D3DPT_LINESTRIP: return n + 1;
    case D3DPT_TRIANGLELIST: return n * 3;
    case D3DPT_TRIANGLESTRIP:
    case D3DPT_TRIANGLEFAN: return n + 2;
    }
    return 0;
}

// ---------------------------------------------------------------- render targets

// Attaches a surface (and a depth surface) to an FBO of the device. The back buffer is librw's frame buffer.
void Device::BindSurface(unsigned target, unsigned f, Surface* s, Surface* depth) {
    glBindFramebuffer(target, f);
    if (s->kind == Surface::TEXTURE_LEVEL && s->store) {
        GLenum t = s->store->cube ? GL_TEXTURE_CUBE_MAP_POSITIVE_X + s->face : GL_TEXTURE_2D;
        glFramebufferTexture2D(target, GL_COLOR_ATTACHMENT0, t, s->store->bind(), s->level);
    } else if (s->kind == Surface::RENDERBUFFER) {
        glFramebufferRenderbuffer(target, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, s->renderbuffer);
    }
    if (depth && depth->kind == Surface::RENDERBUFFER)
        glFramebufferRenderbuffer(target, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, depth->renderbuffer);
    else if (depth && depth->kind == Surface::TEXTURE_LEVEL && depth->store)
        glFramebufferTexture2D(target, GL_DEPTH_STENCIL_ATTACHMENT, GL_TEXTURE_2D, depth->store->bind(), depth->level);
    else
        glFramebufferRenderbuffer(target, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, 0);
}

// Binds the current render target; flipY: one of the device's own (stored top row first, as D3D9 does)
bool Device::BindTarget(bool* flipY) {
    *flipY = Flipped(renderTarget);
    if (renderTarget == backBuffer) {
        if (depthStencil) Unemulated("a depth-stencil surface of the device with the back buffer");
        return true;  // librw's frame buffer, already bound by its camera
    }
    glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING, &librwFramebuffer);  // FinishDraw goes back to it
    BindSurface(GL_FRAMEBUFFER, fbo, renderTarget, depthStencil);
    return glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE;
}

// Every GL state the D3D9 state stands for, set before each draw (librw changes them in between)
void Device::SetupDraw() {
    bool flip;
    BindTarget(&flip);
    inputs.flipY = flip;
    int th = TargetHeight(renderTarget);
    const D3DVIEWPORT9& v = viewport;
    glViewport(v.X, flip ? v.Y : th - (int)(v.Y + v.Height), v.Width, v.Height);
    glDepthRange(v.MinZ, v.MaxZ);
    if (rs[D3DRS_SCISSORTESTENABLE]) {
        glEnable(GL_SCISSOR_TEST);
        const RECT& r = scissor;
        glScissor(r.left, flip ? r.top : th - r.bottom, r.right - r.left, r.bottom - r.top);
    } else {
        glDisable(GL_SCISSOR_TEST);
    }

    (rs[D3DRS_ZENABLE] ? glEnable : glDisable)(GL_DEPTH_TEST);
    glDepthFunc(Cmp(rs[D3DRS_ZFUNC]));
    glDepthMask(rs[D3DRS_ZWRITEENABLE] ? GL_TRUE : GL_FALSE);

    if (rs[D3DRS_ALPHABLENDENABLE]) {
        glEnable(GL_BLEND);
        DWORD src = rs[D3DRS_SRCBLEND], dst = rs[D3DRS_DESTBLEND];
        if (src == D3DBLEND_BOTHSRCALPHA) { src = D3DBLEND_SRCALPHA; dst = D3DBLEND_INVSRCALPHA; }
        if (src == D3DBLEND_BOTHINVSRCALPHA) { src = D3DBLEND_INVSRCALPHA; dst = D3DBLEND_SRCALPHA; }
        if (rs[D3DRS_SEPARATEALPHABLENDENABLE])
            glBlendFuncSeparate(Blend(src), Blend(dst), Blend(rs[D3DRS_SRCBLENDALPHA]), Blend(rs[D3DRS_DESTBLENDALPHA]));
        else
            glBlendFunc(Blend(src), Blend(dst));
        glBlendEquationSeparate(BlendOp(rs[D3DRS_BLENDOP]),
                                BlendOp(rs[D3DRS_SEPARATEALPHABLENDENABLE] ? rs[D3DRS_BLENDOPALPHA] : rs[D3DRS_BLENDOP]));
        DWORD bf = rs[D3DRS_BLENDFACTOR];
        glBlendColor(((bf >> 16) & 0xff) / 255.0f, ((bf >> 8) & 0xff) / 255.0f, (bf & 0xff) / 255.0f, (bf >> 24) / 255.0f);
    } else {
        glDisable(GL_BLEND);
    }

    // D3D culls by screen-space winding with y down; GL's window y goes up unless we draw flipped
    DWORD cull = rs[D3DRS_CULLMODE];
    if (cull == D3DCULL_NONE) {
        glDisable(GL_CULL_FACE);
    } else {
        glEnable(GL_CULL_FACE);
        glFrontFace(GL_CCW);
        bool d3dCCWisGLCCW = !flip;  // both name the winding as seen on screen; drawing flipped mirrors it
        bool cullCCW = cull == D3DCULL_CCW;
        glCullFace(cullCCW == d3dCCWisGLCCW ? GL_FRONT : GL_BACK);
    }

    if (rs[D3DRS_STENCILENABLE]) {
        if (rs[D3DRS_TWOSIDEDSTENCILMODE]) Unemulated("D3DRS_TWOSIDEDSTENCILMODE");
        glEnable(GL_STENCIL_TEST);
        glStencilFunc(Cmp(rs[D3DRS_STENCILFUNC]), rs[D3DRS_STENCILREF], rs[D3DRS_STENCILMASK]);
        glStencilOp(StencilOp(rs[D3DRS_STENCILFAIL]), StencilOp(rs[D3DRS_STENCILZFAIL]), StencilOp(rs[D3DRS_STENCILPASS]));
        glStencilMask(rs[D3DRS_STENCILWRITEMASK]);
    } else {
        glDisable(GL_STENCIL_TEST);
    }

    DWORD cw = rs[D3DRS_COLORWRITEENABLE];
    glColorMask((cw & D3DCOLORWRITEENABLE_RED) != 0, (cw & D3DCOLORWRITEENABLE_GREEN) != 0,
                (cw & D3DCOLORWRITEENABLE_BLUE) != 0, (cw & D3DCOLORWRITEENABLE_ALPHA) != 0);
    glPolygonMode(GL_FRONT_AND_BACK, rs[D3DRS_FILLMODE] == D3DFILL_POINT ? GL_POINT
                                     : rs[D3DRS_FILLMODE] == D3DFILL_WIREFRAME ? GL_LINE : GL_FILL);
    float slope = AsFloat(rs[D3DRS_SLOPESCALEDEPTHBIAS]), bias = AsFloat(rs[D3DRS_DEPTHBIAS]);
    if (slope != 0.0f || bias != 0.0f) {
        glEnable(GL_POLYGON_OFFSET_FILL);
        glPolygonOffset(slope, bias * 16777216.0f);  // D3D: depth units; GL: steps of a 24-bit depth buffer
    } else {
        glDisable(GL_POLYGON_OFFSET_FILL);
    }
    if (rs[D3DRS_CLIPPLANEENABLE]) Unemulated("user clip planes (D3DRS_CLIPPLANEENABLE)");
    if (rs[D3DRS_VERTEXBLEND]) Unemulated("vertex blending (D3DRS_VERTEXBLEND)");

    // textures: stage s 2D on unit s, cube on unit 4 + s, each with a sampler object from the sampler states
    for (int s = 0; s < MAX_STAGES; s++) {
        StageTexture& st = stages[s];
        unsigned tex = st.store ? st.store->bind() : st.glTexture;
        bool cube = st.store && st.store->cube;
        // 3: a librw raster, stored bottom row first (librw's GL3 rasterFromImage and flipDXT); D3D's v = 0 is
        // the top row, so the shader samples it at 1 - v (the same texels, with any addressing mode)
        inputs.texKind[s] = tex ? (cube ? 2 : st.store ? 1 : 3) : 0;
        glActiveTexture(GL_TEXTURE0 + s);
        glBindTexture(GL_TEXTURE_2D, tex && !cube ? tex : 0);
        glActiveTexture(GL_TEXTURE0 + 4 + s);
        glBindTexture(GL_TEXTURE_CUBE_MAP, tex && cube ? tex : 0);
        GLuint smp = samplers[s];
        const DWORD* p = ss[s];
        glSamplerParameteri(smp, GL_TEXTURE_WRAP_S, Address(p[D3DSAMP_ADDRESSU]));
        glSamplerParameteri(smp, GL_TEXTURE_WRAP_T, Address(p[D3DSAMP_ADDRESSV]));
        glSamplerParameteri(smp, GL_TEXTURE_WRAP_R, Address(p[D3DSAMP_ADDRESSW]));
        bool minLinear = p[D3DSAMP_MINFILTER] != D3DTEXF_POINT && p[D3DSAMP_MINFILTER] != D3DTEXF_NONE;
        GLenum minf;
        switch (p[D3DSAMP_MIPFILTER]) {
        case D3DTEXF_POINT: minf = minLinear ? GL_LINEAR_MIPMAP_NEAREST : GL_NEAREST_MIPMAP_NEAREST; break;
        case D3DTEXF_LINEAR: minf = minLinear ? GL_LINEAR_MIPMAP_LINEAR : GL_NEAREST_MIPMAP_LINEAR; break;
        default: minf = minLinear ? GL_LINEAR : GL_NEAREST;
        }
        glSamplerParameteri(smp, GL_TEXTURE_MIN_FILTER, minf);
        glSamplerParameteri(smp, GL_TEXTURE_MAG_FILTER, p[D3DSAMP_MAGFILTER] == D3DTEXF_POINT ? GL_NEAREST : GL_LINEAR);
        glSamplerParameterf(smp, GL_TEXTURE_MAX_ANISOTROPY_EXT,
                            p[D3DSAMP_MINFILTER] == D3DTEXF_ANISOTROPIC ? (float)std::max<DWORD>(1, p[D3DSAMP_MAXANISOTROPY]) : 1.0f);
        DWORD bc = p[D3DSAMP_BORDERCOLOR];
        float border[4] = {((bc >> 16) & 0xff) / 255.0f, ((bc >> 8) & 0xff) / 255.0f, (bc & 0xff) / 255.0f, (bc >> 24) / 255.0f};
        glSamplerParameterfv(smp, GL_TEXTURE_BORDER_COLOR, border);
        glSamplerParameterf(smp, GL_TEXTURE_LOD_BIAS, AsFloat(p[D3DSAMP_MIPMAPLODBIAS]));
        glSamplerParameterf(smp, GL_TEXTURE_MIN_LOD, (float)p[D3DSAMP_MAXMIPLEVEL]);  // D3D: the largest level used
        glBindSampler(s, smp);
        glBindSampler(4 + s, smp);
    }
    ApplyFFShader(ff, this, inputs);
}

// Back to the GL state librw assumes and does not cache; librw's cache is re-read on its next draw
void Device::FinishDraw() {
    for (int i = 0; i < 2 * MAX_STAGES; i++) glBindSampler(i, 0);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glDisable(GL_POLYGON_OFFSET_FILL);
    glDisable(GL_SCISSOR_TEST);
    glBlendEquation(GL_FUNC_ADD);
    glDepthRange(0.0, 1.0);
    glStencilMask(0xFF);
    glFrontFace(GL_CCW);
    glBindVertexArray(librwVAO);
    if (renderTarget != backBuffer) glBindFramebuffer(GL_FRAMEBUFFER, librwFramebuffer);
    rw::gl3::invalidateGlState();
}

// ---------------------------------------------------------------- vertex input

struct AttribFormat { GLint size; GLenum type; GLboolean normalized; int components; };
static bool DeclType(BYTE t, AttribFormat* f) {
    switch (t) {
    case D3DDECLTYPE_FLOAT1: *f = {1, GL_FLOAT, GL_FALSE, 1}; return true;
    case D3DDECLTYPE_FLOAT2: *f = {2, GL_FLOAT, GL_FALSE, 2}; return true;
    case D3DDECLTYPE_FLOAT3: *f = {3, GL_FLOAT, GL_FALSE, 3}; return true;
    case D3DDECLTYPE_FLOAT4: *f = {4, GL_FLOAT, GL_FALSE, 4}; return true;
    case D3DDECLTYPE_D3DCOLOR: *f = {GL_BGRA, GL_UNSIGNED_BYTE, GL_TRUE, 4}; return true;  // bytes B, G, R, A
    case D3DDECLTYPE_UBYTE4: *f = {4, GL_UNSIGNED_BYTE, GL_FALSE, 4}; return true;
    case D3DDECLTYPE_SHORT2: *f = {2, GL_SHORT, GL_FALSE, 2}; return true;
    case D3DDECLTYPE_SHORT4: *f = {4, GL_SHORT, GL_FALSE, 4}; return true;
    case D3DDECLTYPE_UBYTE4N: *f = {4, GL_UNSIGNED_BYTE, GL_TRUE, 4}; return true;
    case D3DDECLTYPE_SHORT2N: *f = {2, GL_SHORT, GL_TRUE, 2}; return true;
    case D3DDECLTYPE_SHORT4N: *f = {4, GL_SHORT, GL_TRUE, 4}; return true;
    case D3DDECLTYPE_USHORT2N: *f = {2, GL_UNSIGNED_SHORT, GL_TRUE, 2}; return true;
    case D3DDECLTYPE_USHORT4N: *f = {4, GL_UNSIGNED_SHORT, GL_TRUE, 4}; return true;
    case D3DDECLTYPE_UDEC3: *f = {4, GL_UNSIGNED_INT_2_10_10_10_REV, GL_FALSE, 3}; return true;
    case D3DDECLTYPE_DEC3N: *f = {4, GL_INT_2_10_10_10_REV, GL_TRUE, 3}; return true;
    case D3DDECLTYPE_FLOAT16_2: *f = {2, GL_HALF_FLOAT, GL_FALSE, 2}; return true;
    case D3DDECLTYPE_FLOAT16_4: *f = {4, GL_HALF_FLOAT, GL_FALSE, 4}; return true;
    }
    return false;
}

// Points the attributes of the fixed-function shader at the streams. upBuffer/upStride: a Draw*UP call's data
// stands for stream 0. Returns false if there is nothing to draw with.
bool Device::BindVertexFormat(unsigned upBuffer, UINT upStride) {
    std::vector<D3DVERTEXELEMENT9> fromFVF;
    const std::vector<D3DVERTEXELEMENT9>* el;
    if (decl) el = &decl->elements;
    else { fromFVF = DeclFromFVF(fvf); el = &fromFVF; }
    glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &librwVAO);  // librw (no RW_GL_USE_VAOS) draws on the one it bound
    glBindVertexArray(vao);
    for (int i = 0; i < 8; i++) glDisableVertexAttribArray(i);
    inputs.rhw = inputs.hasNormal = inputs.hasColor0 = inputs.hasColor1 = false;
    for (int i = 0; i < 4; i++) inputs.texInSize[i] = 2;
    bool havePos = false;
    for (const D3DVERTEXELEMENT9& e : *el) {
        int loc = -1;
        switch (e.Usage) {
        case D3DDECLUSAGE_POSITION: if (e.UsageIndex == 0) loc = 0; break;
        case D3DDECLUSAGE_POSITIONT: if (e.UsageIndex == 0) { loc = 0; inputs.rhw = true; } break;
        case D3DDECLUSAGE_NORMAL: if (e.UsageIndex == 0) { loc = 1; inputs.hasNormal = true; } break;
        case D3DDECLUSAGE_COLOR:
            if (e.UsageIndex == 0) { loc = 2; inputs.hasColor0 = true; }
            else if (e.UsageIndex == 1) { loc = 3; inputs.hasColor1 = true; }
            break;
        case D3DDECLUSAGE_TEXCOORD: if (e.UsageIndex < 4) loc = 4 + e.UsageIndex; break;
        case D3DDECLUSAGE_BLENDWEIGHT: case D3DDECLUSAGE_BLENDINDICES: break;  // only with D3DRS_VERTEXBLEND
        default: Unemulated("a vertex element usage (tangent, binormal, point size, fog, ...)");
        }
        if (loc < 0) continue;
        AttribFormat f;
        if (!DeclType(e.Type, &f)) continue;
        if (e.Usage == D3DDECLUSAGE_TEXCOORD) inputs.texInSize[e.UsageIndex] = f.components;
        UINT stride, offset;
        if (upBuffer) {
            if (e.Stream != 0) continue;
            glBindBuffer(GL_ARRAY_BUFFER, upBuffer);
            stride = upStride;
            offset = 0;
        } else {
            if (e.Stream >= MAX_STREAMS || !streams[e.Stream].vb) continue;
            Stream& s = streams[e.Stream];
            s.vb->buf.upload(GL_ARRAY_BUFFER);
            stride = s.stride;
            offset = s.offset;
        }
        glEnableVertexAttribArray(loc);
        glVertexAttribPointer(loc, f.size, f.type, f.normalized, stride, (const void*)(uintptr_t)(offset + e.Offset));
        if (loc == 0) havePos = true;
    }
    return havePos;
}

// ---------------------------------------------------------------- draws

HRESULT STDMETHODCALLTYPE Device::DrawPrimitive(D3DPRIMITIVETYPE type, UINT start, UINT count) {
    int n = PrimitiveVertexCount(type, count);
    if (n <= 0) return D3DERR_INVALIDCALL;
    if (BindVertexFormat(0, 0)) {
        SetupDraw();
        glDrawArrays(PrimMode(type), start, n);
    }
    FinishDraw();
    return D3D_OK;
}

HRESULT STDMETHODCALLTYPE Device::DrawIndexedPrimitive(D3DPRIMITIVETYPE type, INT base, UINT, UINT, UINT startIndex, UINT count) {
    int n = PrimitiveVertexCount(type, count);
    if (n <= 0 || !indices) return D3DERR_INVALIDCALL;
    if (BindVertexFormat(0, 0)) {
        indices->buf.upload(GL_ELEMENT_ARRAY_BUFFER);  // the VAO keeps this binding
        SetupDraw();
        bool i32 = indices->format == D3DFMT_INDEX32;
        glDrawElementsBaseVertex(PrimMode(type), n, i32 ? GL_UNSIGNED_INT : GL_UNSIGNED_SHORT,
                                 (const void*)(uintptr_t)(startIndex * (i32 ? 4 : 2)), base);
    }
    FinishDraw();
    return D3D_OK;
}

// D3D9: after a Draw*UP call stream 0 and the index buffer are unset
HRESULT STDMETHODCALLTYPE Device::DrawPrimitiveUP(D3DPRIMITIVETYPE type, UINT count, const void* data, UINT stride) {
    int n = PrimitiveVertexCount(type, count);
    if (n <= 0 || !data) return D3DERR_INVALIDCALL;
    glBindBuffer(GL_ARRAY_BUFFER, upVB);
    glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)n * stride, data, GL_STREAM_DRAW);
    if (BindVertexFormat(upVB, stride)) {
        SetupDraw();
        glDrawArrays(PrimMode(type), 0, n);
    }
    FinishDraw();
    SetStreamSource(0, nullptr, 0, 0);
    SetIndices(nullptr);
    return D3D_OK;
}

HRESULT STDMETHODCALLTYPE Device::DrawIndexedPrimitiveUP(D3DPRIMITIVETYPE type, UINT minIndex, UINT numVertices, UINT count,
                                                         const void* idx, D3DFORMAT fmt, const void* data, UINT stride) {
    int n = PrimitiveVertexCount(type, count);
    if (n <= 0 || !data || !idx) return D3DERR_INVALIDCALL;
    glBindBuffer(GL_ARRAY_BUFFER, upVB);
    glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)(minIndex + numVertices) * stride, data, GL_STREAM_DRAW);
    if (BindVertexFormat(upVB, stride)) {
        bool i32 = fmt == D3DFMT_INDEX32;
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, upIB);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, (GLsizeiptr)n * (i32 ? 4 : 2), idx, GL_STREAM_DRAW);
        SetupDraw();
        glDrawElements(PrimMode(type), n, i32 ? GL_UNSIGNED_INT : GL_UNSIGNED_SHORT, nullptr);
    }
    FinishDraw();
    SetStreamSource(0, nullptr, 0, 0);
    SetIndices(nullptr);
    return D3D_OK;
}

HRESULT STDMETHODCALLTYPE Device::Clear(DWORD count, const D3DRECT* rects, DWORD flags, D3DCOLOR color, float z, DWORD stencil) {
    bool flip;
    BindTarget(&flip);
    int th = TargetHeight(renderTarget);
    GLbitfield bits = 0;
    if (flags & D3DCLEAR_TARGET) {
        bits |= GL_COLOR_BUFFER_BIT;
        glClearColor(((color >> 16) & 0xff) / 255.0f, ((color >> 8) & 0xff) / 255.0f, (color & 0xff) / 255.0f, (color >> 24) / 255.0f);
        glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    }
    if (flags & D3DCLEAR_ZBUFFER) { bits |= GL_DEPTH_BUFFER_BIT; glClearDepth(z); glDepthMask(GL_TRUE); }
    if (flags & D3DCLEAR_STENCIL) { bits |= GL_STENCIL_BUFFER_BIT; glClearStencil(stencil); glStencilMask(0xFF); }
    // D3D9 clears the viewport (and the scissor rect if enabled), or the rects within it
    glEnable(GL_SCISSOR_TEST);
    auto clearRect = [&](LONG l, LONG t, LONG r, LONG b) {
        l = std::max<LONG>(l, viewport.X); t = std::max<LONG>(t, viewport.Y);
        r = std::min<LONG>(r, viewport.X + viewport.Width); b = std::min<LONG>(b, viewport.Y + viewport.Height);
        if (rs[D3DRS_SCISSORTESTENABLE]) {
            l = std::max(l, scissor.left); t = std::max(t, scissor.top);
            r = std::min(r, scissor.right); b = std::min(b, scissor.bottom);
        }
        if (r <= l || b <= t) return;
        glScissor(l, flip ? t : th - b, r - l, b - t);
        glClear(bits);
    };
    if (count && rects)
        for (DWORD i = 0; i < count; i++) clearRect(rects[i].x1, rects[i].y1, rects[i].x2, rects[i].y2);
    else
        clearRect(viewport.X, viewport.Y, viewport.X + viewport.Width, viewport.Y + viewport.Height);
    FinishDraw();
    return D3D_OK;
}

// ---------------------------------------------------------------- state

HRESULT STDMETHODCALLTYPE Device::SetRenderState(D3DRENDERSTATETYPE s, DWORD v) {
    if (s >= NUM_RS) return D3DERR_INVALIDCALL;
    rs[s] = v;
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Device::GetRenderState(D3DRENDERSTATETYPE s, DWORD* v) {
    if (s >= NUM_RS || !v) return D3DERR_INVALIDCALL;
    *v = rs[s];
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Device::SetTextureStageState(DWORD st, D3DTEXTURESTAGESTATETYPE t, DWORD v) {
    if (st >= MAX_SAMPLERS || t >= NUM_TSS) return D3DERR_INVALIDCALL;
    tss[st][t] = v;
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Device::GetTextureStageState(DWORD st, D3DTEXTURESTAGESTATETYPE t, DWORD* v) {
    if (st >= MAX_SAMPLERS || t >= NUM_TSS || !v) return D3DERR_INVALIDCALL;
    *v = tss[st][t];
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Device::SetSamplerState(DWORD s, D3DSAMPLERSTATETYPE t, DWORD v) {
    if (s >= MAX_SAMPLERS || t >= NUM_SS) return s >= MAX_SAMPLERS ? D3D_OK : D3DERR_INVALIDCALL;  // vertex/displacement samplers
    ss[s][t] = v;
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Device::GetSamplerState(DWORD s, D3DSAMPLERSTATETYPE t, DWORD* v) {
    if (s >= MAX_SAMPLERS || t >= NUM_SS || !v) return D3DERR_INVALIDCALL;
    *v = ss[s][t];
    return D3D_OK;
}

HRESULT STDMETHODCALLTYPE Device::SetTransform(D3DTRANSFORMSTATETYPE s, const D3DMATRIX* m) {
    if (!m) return D3DERR_INVALIDCALL;
    if (s == D3DTS_WORLD) world = *m;
    else if (s == D3DTS_VIEW) view = *m;
    else if (s == D3DTS_PROJECTION) proj = *m;
    else if (s >= D3DTS_TEXTURE0 && s < D3DTS_TEXTURE0 + MAX_STAGES) texMatrix[s - D3DTS_TEXTURE0] = *m;
    else if (s > D3DTS_WORLD && s < D3DTS_WORLD + 256) Unemulated("world matrices 1-255 (vertex blending)");
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Device::GetTransform(D3DTRANSFORMSTATETYPE s, D3DMATRIX* m) {
    if (!m) return D3DERR_INVALIDCALL;
    if (s == D3DTS_WORLD) *m = world;
    else if (s == D3DTS_VIEW) *m = view;
    else if (s == D3DTS_PROJECTION) *m = proj;
    else if (s >= D3DTS_TEXTURE0 && s < D3DTS_TEXTURE0 + MAX_STAGES) *m = texMatrix[s - D3DTS_TEXTURE0];
    else *m = kIdentity;
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Device::MultiplyTransform(D3DTRANSFORMSTATETYPE s, const D3DMATRIX* m) {
    D3DMATRIX cur, r;
    GetTransform(s, &cur);
    for (int i = 0; i < 4; i++)  // D3D9: the given matrix times the current one
        for (int j = 0; j < 4; j++)
            r.m[i][j] = m->m[i][0] * cur.m[0][j] + m->m[i][1] * cur.m[1][j] + m->m[i][2] * cur.m[2][j] + m->m[i][3] * cur.m[3][j];
    return SetTransform(s, &r);
}

HRESULT STDMETHODCALLTYPE Device::SetViewport(const D3DVIEWPORT9* vp) { if (!vp) return D3DERR_INVALIDCALL; viewport = *vp; return D3D_OK; }
HRESULT STDMETHODCALLTYPE Device::GetViewport(D3DVIEWPORT9* vp) { if (!vp) return D3DERR_INVALIDCALL; *vp = viewport; return D3D_OK; }
HRESULT STDMETHODCALLTYPE Device::SetMaterial(const D3DMATERIAL9* m) { if (!m) return D3DERR_INVALIDCALL; material = *m; return D3D_OK; }
HRESULT STDMETHODCALLTYPE Device::GetMaterial(D3DMATERIAL9* m) { if (!m) return D3DERR_INVALIDCALL; *m = material; return D3D_OK; }
HRESULT STDMETHODCALLTYPE Device::SetLight(DWORD i, const D3DLIGHT9* l) {
    if (!l) return D3DERR_INVALIDCALL;
    if (i >= MAX_LIGHTS) { Unemulated("lights past the 8th"); return D3D_OK; }
    lights[i] = *l;
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Device::GetLight(DWORD i, D3DLIGHT9* l) {
    if (i >= MAX_LIGHTS || !l) return D3DERR_INVALIDCALL;
    *l = lights[i];
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Device::LightEnable(DWORD i, BOOL on) {
    if (i >= MAX_LIGHTS) { if (on) Unemulated("lights past the 8th"); return D3D_OK; }
    lightOn[i] = on != FALSE;
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Device::GetLightEnable(DWORD i, BOOL* on) {
    if (i >= MAX_LIGHTS || !on) return D3DERR_INVALIDCALL;
    *on = lightOn[i];
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Device::SetClipPlane(DWORD i, const float* p) {
    if (i >= 6 || !p) return D3DERR_INVALIDCALL;
    memcpy(clipPlanes[i], p, sizeof clipPlanes[i]);
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Device::GetClipPlane(DWORD i, float* p) {
    if (i >= 6 || !p) return D3DERR_INVALIDCALL;
    memcpy(p, clipPlanes[i], sizeof clipPlanes[i]);
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Device::SetScissorRect(const RECT* r) { if (!r) return D3DERR_INVALIDCALL; scissor = *r; return D3D_OK; }
HRESULT STDMETHODCALLTYPE Device::GetScissorRect(RECT* r) { if (!r) return D3DERR_INVALIDCALL; *r = scissor; return D3D_OK; }

HRESULT STDMETHODCALLTYPE Device::SetTexture(DWORD stage, IDirect3DBaseTexture9* tex) {
    if (stage >= MAX_SAMPLERS) return D3D_OK;  // vertex texture samplers
    StageTexture& st = stages[stage];
    ComBind(tex);
    ComUnbind(st.texture);
    st = StageTexture();
    st.texture = tex;
    if (tex) {
        if (tex->GetType() == D3DRTYPE_TEXTURE) st.store = &static_cast<Texture*>(tex)->store;
        else if (tex->GetType() == D3DRTYPE_CUBETEXTURE) st.store = &static_cast<CubeTexture*>(tex)->store;
        else Unemulated("volume textures");
        st.cube = st.store && st.store->cube;
    }
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Device::GetTexture(DWORD stage, IDirect3DBaseTexture9** out) {
    if (stage >= MAX_SAMPLERS || !out) return D3DERR_INVALIDCALL;
    *out = stages[stage].texture;
    if (*out) (*out)->AddRef();
    return D3D_OK;
}

HRESULT STDMETHODCALLTYPE Device::SetStreamSource(UINT i, IDirect3DVertexBuffer9* buf, UINT offset, UINT stride) {
    if (i >= MAX_STREAMS) return D3DERR_INVALIDCALL;
    ComBind(buf);
    ComUnbind(streams[i].vb);
    streams[i].vb = static_cast<VertexBuffer*>(buf);
    streams[i].offset = offset;
    streams[i].stride = stride;
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Device::GetStreamSource(UINT i, IDirect3DVertexBuffer9** buf, UINT* offset, UINT* stride) {
    if (i >= MAX_STREAMS || !buf || !offset || !stride) return D3DERR_INVALIDCALL;
    *buf = streams[i].vb;
    if (*buf) (*buf)->AddRef();
    *offset = streams[i].offset;
    *stride = streams[i].stride;
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Device::SetStreamSourceFreq(UINT, UINT div) { if (div != 1) Unemulated("instancing (SetStreamSourceFreq)"); return D3D_OK; }
HRESULT STDMETHODCALLTYPE Device::GetStreamSourceFreq(UINT, UINT* div) { if (div) *div = 1; return D3D_OK; }
HRESULT STDMETHODCALLTYPE Device::SetIndices(IDirect3DIndexBuffer9* ib) {
    ComBind(ib);
    ComUnbind(indices);
    indices = static_cast<IndexBuffer*>(ib);
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Device::GetIndices(IDirect3DIndexBuffer9** ib) {
    if (!ib) return D3DERR_INVALIDCALL;
    *ib = indices;
    if (indices) indices->AddRef();
    return D3D_OK;
}

HRESULT STDMETHODCALLTYPE Device::CreateVertexDeclaration(const D3DVERTEXELEMENT9* e, IDirect3DVertexDeclaration9** out) {
    if (!e || !out) return D3DERR_INVALIDCALL;
    *out = new VertexDeclaration(this, e);
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Device::SetVertexDeclaration(IDirect3DVertexDeclaration9* d) {
    ComBind(d);
    ComUnbind(decl);
    decl = static_cast<VertexDeclaration*>(d);
    if (d) fvf = 0;
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Device::GetVertexDeclaration(IDirect3DVertexDeclaration9** out) {
    if (!out) return D3DERR_INVALIDCALL;
    *out = decl;
    if (decl) decl->AddRef();
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Device::SetFVF(DWORD f) {
    SetVertexDeclaration(nullptr);  // D3D9: an FVF replaces the declaration
    fvf = f;
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Device::GetFVF(DWORD* f) { if (!f) return D3DERR_INVALIDCALL; *f = fvf; return D3D_OK; }

// ---------------------------------------------------------------- palettes

HRESULT STDMETHODCALLTYPE Device::SetPaletteEntries(UINT n, const PALETTEENTRY* e) {
    if (!e || n > 0xffff) return D3DERR_INVALIDCALL;
    if (n >= palettes.size()) palettes.resize(n + 1);
    memcpy(palettes[n].e, e, sizeof palettes[n].e);
    palettes[n].version++;
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Device::GetPaletteEntries(UINT n, PALETTEENTRY* e) {
    if (!e || n >= palettes.size()) return D3DERR_INVALIDCALL;
    memcpy(e, palettes[n].e, sizeof palettes[n].e);
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Device::SetCurrentTexturePalette(UINT n) { currentPalette = n; return D3D_OK; }
HRESULT STDMETHODCALLTYPE Device::GetCurrentTexturePalette(UINT* n) { if (!n) return D3DERR_INVALIDCALL; *n = currentPalette; return D3D_OK; }
const PALETTEENTRY* Device::Palette(UINT n, unsigned* version) const {
    static PaletteSlot none;
    const PaletteSlot& p = n < palettes.size() ? palettes[n] : none;
    *version = p.version;
    return p.e;
}

// ---------------------------------------------------------------- resources

HRESULT STDMETHODCALLTYPE Device::CreateTexture(UINT w, UINT h, UINT levels, DWORD usage, D3DFORMAT fmt, D3DPOOL pool,
                                                IDirect3DTexture9** out, HANDLE*) {
    if (!out || !w || !h) return D3DERR_INVALIDCALL;
    if (!LookupFormat(fmt)) return D3DERR_INVALIDCALL;
    *out = new Texture(this, w, h, levels, usage, fmt, pool);
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Device::CreateCubeTexture(UINT edge, UINT levels, DWORD usage, D3DFORMAT fmt, D3DPOOL pool,
                                                    IDirect3DCubeTexture9** out, HANDLE*) {
    if (!out || !edge || !LookupFormat(fmt)) return D3DERR_INVALIDCALL;
    *out = new CubeTexture(this, edge, levels, usage, fmt, pool);
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Device::CreateVolumeTexture(UINT, UINT, UINT, UINT, DWORD, D3DFORMAT, D3DPOOL, IDirect3DVolumeTexture9**, HANDLE*) {
    Unemulated("volume textures");
    return D3DERR_NOTAVAILABLE;
}
HRESULT STDMETHODCALLTYPE Device::CreateVertexBuffer(UINT len, DWORD usage, DWORD f, D3DPOOL pool, IDirect3DVertexBuffer9** out, HANDLE*) {
    if (!out || !len) return D3DERR_INVALIDCALL;
    *out = new VertexBuffer(this, len, usage, f, pool);
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Device::CreateIndexBuffer(UINT len, DWORD usage, D3DFORMAT fmt, D3DPOOL pool, IDirect3DIndexBuffer9** out, HANDLE*) {
    if (!out || !len) return D3DERR_INVALIDCALL;
    *out = new IndexBuffer(this, len, usage, fmt, pool);
    return D3D_OK;
}
static Surface* NewRenderbuffer(Device* d, UINT w, UINT h, D3DFORMAT fmt, DWORD usage) {
    const FormatInfo* fi = LookupFormat(fmt);
    if (!fi) return nullptr;
    Surface* s = new Surface(d, Surface::RENDERBUFFER);
    s->format = fmt; s->usage = usage; s->width = w; s->height = h;
    glGenRenderbuffers(1, &s->renderbuffer);
    glBindRenderbuffer(GL_RENDERBUFFER, s->renderbuffer);
    glRenderbufferStorage(GL_RENDERBUFFER, fi->internalFormat, w, h);
    glBindRenderbuffer(GL_RENDERBUFFER, 0);
    return s;
}
HRESULT STDMETHODCALLTYPE Device::CreateRenderTarget(UINT w, UINT h, D3DFORMAT fmt, D3DMULTISAMPLE_TYPE, DWORD, BOOL,
                                                     IDirect3DSurface9** out, HANDLE*) {
    if (!out) return D3DERR_INVALIDCALL;
    *out = NewRenderbuffer(this, w, h, fmt, D3DUSAGE_RENDERTARGET);
    return *out ? D3D_OK : D3DERR_INVALIDCALL;
}
HRESULT STDMETHODCALLTYPE Device::CreateDepthStencilSurface(UINT w, UINT h, D3DFORMAT fmt, D3DMULTISAMPLE_TYPE, DWORD, BOOL,
                                                            IDirect3DSurface9** out, HANDLE*) {
    if (!out) return D3DERR_INVALIDCALL;
    *out = NewRenderbuffer(this, w, h, fmt, D3DUSAGE_DEPTHSTENCIL);
    return *out ? D3D_OK : D3DERR_INVALIDCALL;
}
HRESULT STDMETHODCALLTYPE Device::CreateOffscreenPlainSurface(UINT w, UINT h, D3DFORMAT fmt, D3DPOOL pool, IDirect3DSurface9** out, HANDLE*) {
    const FormatInfo* fi = LookupFormat(fmt);
    if (!out || !fi || fi->blockBytes) return D3DERR_INVALIDCALL;
    Surface* s = new Surface(this, Surface::PLAIN);
    s->format = fmt; s->pool = pool; s->width = w; s->height = h;
    s->plain.width = w; s->plain.height = h; s->plain.pitch = w * fi->bytesPerPixel;
    s->plain.bits.assign((size_t)s->plain.pitch * h, 0);
    *out = s;
    return D3D_OK;
}

// CPU copy between surfaces of the same format (D3D9 UpdateSurface: system memory -> default pool)
HRESULT STDMETHODCALLTYPE Device::UpdateSurface(IDirect3DSurface9* src, const RECT* srcRect, IDirect3DSurface9* dst, const POINT* at) {
    Surface* s = static_cast<Surface*>(src);
    Surface* d = static_cast<Surface*>(dst);
    Level* sl = s ? s->cpuLevel() : nullptr;
    Level* dl = d ? d->cpuLevel() : nullptr;
    const FormatInfo* fi = s ? LookupFormat(s->format) : nullptr;
    if (!sl || !dl || !fi || s->format != d->format) {
        Unemulated("UpdateSurface between these surfaces");
        return D3DERR_INVALIDCALL;
    }
    RECT r = srcRect ? *srcRect : RECT{0, 0, (LONG)sl->width, (LONG)sl->height};
    LONG x = at ? at->x : 0, y = at ? at->y : 0;
    int bw = fi->blockBytes ? 4 : 1, bpp = fi->blockBytes ? fi->blockBytes : fi->bytesPerPixel;
    for (LONG row = r.top; row < r.bottom; row += bw)
        memcpy(dl->bits.data() + (size_t)((y + row - r.top) / bw) * dl->pitch + (x / bw) * bpp,
               sl->bits.data() + (size_t)(row / bw) * sl->pitch + (r.left / bw) * bpp, (size_t)((r.right - r.left + bw - 1) / bw) * bpp);
    dl->dirty = true;
    if (d->store) d->store->anyDirty = true;
    return D3D_OK;
}

HRESULT STDMETHODCALLTYPE Device::UpdateTexture(IDirect3DBaseTexture9* src, IDirect3DBaseTexture9* dst) {
    if (!src || !dst || src->GetType() != dst->GetType()) return D3DERR_INVALIDCALL;
    TextureStore* s = src->GetType() == D3DRTYPE_TEXTURE ? &static_cast<Texture*>(src)->store : &static_cast<CubeTexture*>(src)->store;
    TextureStore* d = dst->GetType() == D3DRTYPE_TEXTURE ? &static_cast<Texture*>(dst)->store : &static_cast<CubeTexture*>(dst)->store;
    if (s->format != d->format || s->levels.size() != d->levels.size()) {
        Unemulated("UpdateTexture between different textures");
        return D3DERR_INVALIDCALL;
    }
    for (size_t i = 0; i < s->levels.size(); i++)
        if (!s->levels[i].bits.empty() && s->levels[i].bits.size() == d->levels[i].bits.size()) {
            d->levels[i].bits = s->levels[i].bits;
            d->levels[i].dirty = true;
        }
    d->anyDirty = true;
    return D3D_OK;
}

// GL rect of a D3D rect (top-left origin) on a surface: y0 is the rect's top edge
static void GLRect(Device* dev, Surface* s, bool flipped, int targetHeight, const RECT* r, GLint out[4]) {
    LONG l = r ? r->left : 0, t = r ? r->top : 0, rr = r ? r->right : (LONG)s->width, b = r ? r->bottom : targetHeight;
    out[0] = l; out[2] = rr;
    if (flipped) { out[1] = t; out[3] = b; }
    else { out[1] = targetHeight - t; out[3] = targetHeight - b; }
}

HRESULT STDMETHODCALLTYPE Device::StretchRect(IDirect3DSurface9* src, const RECT* srcRect, IDirect3DSurface9* dst,
                                              const RECT* dstRect, D3DTEXTUREFILTERTYPE filter) {
    Surface* s = static_cast<Surface*>(src);
    Surface* d = static_cast<Surface*>(dst);
    if (!s || !d) return D3DERR_INVALIDCALL;
    GLint current = 0;
    glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING, &current);  // librw's frame buffer = the back buffer
    if (s == backBuffer) glBindFramebuffer(GL_READ_FRAMEBUFFER, current);
    else BindSurface(GL_READ_FRAMEBUFFER, fboRead, s, nullptr);
    if (d == backBuffer) glBindFramebuffer(GL_DRAW_FRAMEBUFFER, current);
    else BindSurface(GL_DRAW_FRAMEBUFFER, fbo, d, nullptr);
    GLint sr[4], dr[4];
    GLRect(this, s, Flipped(s), TargetHeight(s), srcRect, sr);
    GLRect(this, d, Flipped(d), TargetHeight(d), dstRect, dr);
    glBlitFramebuffer(sr[0], sr[1], sr[2], sr[3], dr[0], dr[1], dr[2], dr[3], GL_COLOR_BUFFER_BIT,
                      filter == D3DTEXF_POINT || filter == D3DTEXF_NONE ? GL_NEAREST : GL_LINEAR);
    glBindFramebuffer(GL_FRAMEBUFFER, current);
    rw::gl3::invalidateGlState();
    return D3D_OK;
}

HRESULT STDMETHODCALLTYPE Device::ColorFill(IDirect3DSurface9* surf, const RECT* rect, D3DCOLOR color) {
    Surface* s = static_cast<Surface*>(surf);
    if (!s) return D3DERR_INVALIDCALL;
    if (Level* l = s->cpuLevel()) {
        const FormatInfo* fi = LookupFormat(s->format);
        if (!fi || fi->bytesPerPixel != 4) { Unemulated("ColorFill of a non-32-bit surface"); return D3DERR_INVALIDCALL; }
        RECT r = rect ? *rect : RECT{0, 0, (LONG)l->width, (LONG)l->height};
        for (LONG y = r.top; y < r.bottom; y++)
            for (LONG x = r.left; x < r.right; x++) memcpy(l->bits.data() + y * l->pitch + x * 4, &color, 4);
        l->dirty = true;
        if (s->store) s->store->anyDirty = true;
        return D3D_OK;
    }
    Surface* saved = renderTarget;
    D3DVIEWPORT9 savedVp = viewport;
    renderTarget = s;
    viewport = D3DVIEWPORT9{0, 0, s->width, s->height, 0.0f, 1.0f};
    DWORD scissorOn = rs[D3DRS_SCISSORTESTENABLE];
    rs[D3DRS_SCISSORTESTENABLE] = FALSE;
    D3DRECT r = rect ? D3DRECT{rect->left, rect->top, rect->right, rect->bottom} : D3DRECT{0, 0, (LONG)s->width, (LONG)s->height};
    Clear(1, &r, D3DCLEAR_TARGET, color, 1.0f, 0);
    rs[D3DRS_SCISSORTESTENABLE] = scissorOn;
    renderTarget = saved;
    viewport = savedVp;
    return D3D_OK;
}

// Render target -> system memory surface (D3D9 GetRenderTargetData), as 32-bit BGRA rows from the top
HRESULT STDMETHODCALLTYPE Device::GetRenderTargetData(IDirect3DSurface9* rt, IDirect3DSurface9* dst) {
    Surface* s = static_cast<Surface*>(rt);
    Surface* d = static_cast<Surface*>(dst);
    Level* dl = d ? d->cpuLevel() : nullptr;
    const FormatInfo* fi = d ? LookupFormat(d->format) : nullptr;
    if (!s || !dl || !fi || fi->bytesPerPixel != 4) return D3DERR_INVALIDCALL;
    GLint current = 0;
    glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING, &current);
    if (s == backBuffer) glBindFramebuffer(GL_READ_FRAMEBUFFER, current);
    else BindSurface(GL_READ_FRAMEBUFFER, fboRead, s, nullptr);
    UINT w = std::min(dl->width, s->width), h = std::min<UINT>(dl->height, TargetHeight(s));
    bool flipped = Flipped(s);
    int th = TargetHeight(s);
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    for (UINT y = 0; y < h; y++)
        glReadPixels(0, flipped ? y : th - 1 - y, w, 1, GL_BGRA, GL_UNSIGNED_BYTE, dl->bits.data() + (size_t)y * dl->pitch);
    glPixelStorei(GL_PACK_ALIGNMENT, 4);
    glBindFramebuffer(GL_FRAMEBUFFER, current);
    rw::gl3::invalidateGlState();
    return D3D_OK;
}

HRESULT STDMETHODCALLTYPE Device::SetRenderTarget(DWORD i, IDirect3DSurface9* rt) {
    if (i != 0) { if (rt) Unemulated("multiple render targets"); return D3D_OK; }
    if (!rt) return D3DERR_INVALIDCALL;
    rt->AddRef();
    if (renderTarget) renderTarget->Release();
    renderTarget = static_cast<Surface*>(rt);
    FullViewport();  // D3D9: the viewport and scissor rect become the whole target
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Device::GetRenderTarget(DWORD i, IDirect3DSurface9** out) {
    if (!out) return D3DERR_INVALIDCALL;
    *out = i == 0 ? renderTarget : nullptr;
    if (!*out) return D3DERR_NOTFOUND;
    (*out)->AddRef();
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Device::SetDepthStencilSurface(IDirect3DSurface9* ds) {
    if (ds) ds->AddRef();
    if (depthStencil) depthStencil->Release();
    depthStencil = static_cast<Surface*>(ds);
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Device::GetDepthStencilSurface(IDirect3DSurface9** out) {
    if (!out) return D3DERR_INVALIDCALL;
    *out = depthStencil;
    if (!depthStencil) return D3DERR_NOTFOUND;
    depthStencil->AddRef();
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Device::GetBackBuffer(UINT, UINT i, D3DBACKBUFFER_TYPE, IDirect3DSurface9** out) {
    if (!out || i != 0) return D3DERR_INVALIDCALL;
    backBuffer->AddRef();
    *out = backBuffer;
    return D3D_OK;
}

// ---------------------------------------------------------------- device

HRESULT STDMETHODCALLTYPE Device::TestCooperativeLevel() { return D3D_OK; }
UINT STDMETHODCALLTYPE Device::GetAvailableTextureMem() { return 1024u << 20; }
HRESULT STDMETHODCALLTYPE Device::EvictManagedResources() { return D3D_OK; }
HRESULT STDMETHODCALLTYPE Device::GetDirect3D(IDirect3D9**) { Unemulated("GetDirect3D"); return D3DERR_INVALIDCALL; }

// What the GL device can do, in D3D9 terms. No vertex or pixel shaders: the game and RW then stay on their
// fixed-function paths (e.g. RW MatFX creates its ps_1_1 shaders only if PixelShaderVersion >= 1.1, 0x84a800).
HRESULT STDMETHODCALLTYPE Device::GetDeviceCaps(D3DCAPS9* c) {
    if (!c) return D3DERR_INVALIDCALL;
    memset(c, 0, sizeof *c);
    c->DeviceType = D3DDEVTYPE_HAL;
    c->Caps2 = D3DCAPS2_CANAUTOGENMIPMAP | D3DCAPS2_FULLSCREENGAMMA | D3DCAPS2_DYNAMICTEXTURES;
    c->PresentationIntervals = D3DPRESENT_INTERVAL_ONE | D3DPRESENT_INTERVAL_IMMEDIATE;
    c->DevCaps = D3DDEVCAPS_HWTRANSFORMANDLIGHT | D3DDEVCAPS_DRAWPRIMITIVES2EX | D3DDEVCAPS_HWRASTERIZATION;
    c->PrimitiveMiscCaps = D3DPMISCCAPS_CULLNONE | D3DPMISCCAPS_CULLCW | D3DPMISCCAPS_CULLCCW |
                           D3DPMISCCAPS_COLORWRITEENABLE | D3DPMISCCAPS_BLENDOP | D3DPMISCCAPS_TSSARGTEMP |
                           D3DPMISCCAPS_SEPARATEALPHABLEND;
    c->RasterCaps = D3DPRASTERCAPS_ZTEST | D3DPRASTERCAPS_FOGVERTEX | D3DPRASTERCAPS_FOGTABLE | D3DPRASTERCAPS_FOGRANGE |
                    D3DPRASTERCAPS_WFOG | D3DPRASTERCAPS_ANISOTROPY | D3DPRASTERCAPS_MIPMAPLODBIAS |
                    D3DPRASTERCAPS_SCISSORTEST | D3DPRASTERCAPS_SLOPESCALEDEPTHBIAS | D3DPRASTERCAPS_DEPTHBIAS;
    c->ZCmpCaps = c->AlphaCmpCaps = 0xFF;
    c->SrcBlendCaps = c->DestBlendCaps = 0x3FFF;
    c->ShadeCaps = D3DPSHADECAPS_COLORGOURAUDRGB | D3DPSHADECAPS_SPECULARGOURAUDRGB | D3DPSHADECAPS_ALPHAGOURAUDBLEND |
                   D3DPSHADECAPS_FOGGOURAUD;
    c->TextureCaps = D3DPTEXTURECAPS_PERSPECTIVE | D3DPTEXTURECAPS_ALPHA | D3DPTEXTURECAPS_ALPHAPALETTE |
                     D3DPTEXTURECAPS_PROJECTED | D3DPTEXTURECAPS_CUBEMAP | D3DPTEXTURECAPS_MIPMAP |
                     D3DPTEXTURECAPS_MIPCUBEMAP;
    c->TextureFilterCaps = c->CubeTextureFilterCaps = D3DPTFILTERCAPS_MINFPOINT | D3DPTFILTERCAPS_MINFLINEAR |
        D3DPTFILTERCAPS_MINFANISOTROPIC | D3DPTFILTERCAPS_MIPFPOINT | D3DPTFILTERCAPS_MIPFLINEAR |
        D3DPTFILTERCAPS_MAGFPOINT | D3DPTFILTERCAPS_MAGFLINEAR;
    c->TextureAddressCaps = D3DPTADDRESSCAPS_WRAP | D3DPTADDRESSCAPS_MIRROR | D3DPTADDRESSCAPS_CLAMP |
                            D3DPTADDRESSCAPS_BORDER | D3DPTADDRESSCAPS_INDEPENDENTUV | D3DPTADDRESSCAPS_MIRRORONCE;
    c->LineCaps = D3DLINECAPS_TEXTURE | D3DLINECAPS_ZTEST | D3DLINECAPS_BLEND | D3DLINECAPS_ALPHACMP | D3DLINECAPS_FOG;
    c->MaxTextureWidth = c->MaxTextureHeight = 8192;
    c->MaxTextureRepeat = 8192;
    c->MaxTextureAspectRatio = 8192;
    c->MaxAnisotropy = 16;
    c->MaxVertexW = 1e10f;
    c->GuardBandLeft = c->GuardBandTop = -8192.0f;
    c->GuardBandRight = c->GuardBandBottom = 8192.0f;
    c->StencilCaps = 0x1FF;
    c->FVFCaps = 8;  // D3DFVFCAPS_TEXCOORDCOUNTMASK: 8 texture coordinate sets
    c->TextureOpCaps = 0x03FFFFFF & ~(D3DTEXOPCAPS_BUMPENVMAP | D3DTEXOPCAPS_BUMPENVMAPLUMINANCE | D3DTEXOPCAPS_PREMODULATE);
    c->MaxTextureBlendStages = c->MaxSimultaneousTextures = MAX_STAGES;
    c->VertexProcessingCaps = D3DVTXPCAPS_TEXGEN | D3DVTXPCAPS_MATERIALSOURCE7 | D3DVTXPCAPS_DIRECTIONALLIGHTS |
                              D3DVTXPCAPS_POSITIONALLIGHTS | D3DVTXPCAPS_LOCALVIEWER;
    c->MaxActiveLights = MAX_LIGHTS;
    c->MaxPointSize = 1.0f;
    c->MaxPrimitiveCount = 0xFFFFFF;
    c->MaxVertexIndex = 0xFFFFFF;
    c->MaxStreams = MAX_STREAMS;
    c->MaxStreamStride = 255;
    c->NumberOfAdaptersInGroup = 1;
    c->DeclTypes = D3DDTCAPS_UBYTE4 | D3DDTCAPS_UBYTE4N | D3DDTCAPS_SHORT2N | D3DDTCAPS_SHORT4N | D3DDTCAPS_USHORT2N |
                   D3DDTCAPS_USHORT4N | D3DDTCAPS_UDEC3 | D3DDTCAPS_DEC3N | D3DDTCAPS_FLOAT16_2 | D3DDTCAPS_FLOAT16_4;
    c->NumSimultaneousRTs = 1;
    c->StretchRectFilterCaps = D3DPTFILTERCAPS_MINFPOINT | D3DPTFILTERCAPS_MINFLINEAR | D3DPTFILTERCAPS_MAGFPOINT |
                               D3DPTFILTERCAPS_MAGFLINEAR;
    return D3D_OK;
}

HRESULT STDMETHODCALLTYPE Device::GetDisplayMode(UINT, D3DDISPLAYMODE* m) {
    if (!m) return D3DERR_INVALIDCALL;
    m->Width = width; m->Height = height; m->RefreshRate = 60; m->Format = D3DFMT_X8R8G8B8;
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Device::GetCreationParameters(D3DDEVICE_CREATION_PARAMETERS* p) {
    if (!p) return D3DERR_INVALIDCALL;
    p->AdapterOrdinal = 0; p->DeviceType = D3DDEVTYPE_HAL; p->hFocusWindow = nullptr;
    p->BehaviorFlags = D3DCREATE_HARDWARE_VERTEXPROCESSING;
    return D3D_OK;
}

// D3D9 Reset: new back buffer size, every state back to its default
HRESULT STDMETHODCALLTYPE Device::Reset(D3DPRESENT_PARAMETERS* pp) {
    if (pp && pp->BackBufferWidth && pp->BackBufferHeight) {
        width = pp->BackBufferWidth;
        height = backBufferHeight = pp->BackBufferHeight;
        backBuffer->width = width;
        backBuffer->height = height;
    }
    SetRenderTarget(0, backBuffer);
    SetDepthStencilSurface(nullptr);
    ResetState();
    return D3D_OK;
}

HRESULT STDMETHODCALLTYPE Device::Present(const RECT*, const RECT*, HWND, const RGNDATA*) {
    SDL_GL_SwapWindow((SDL_Window*)window);
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Device::BeginScene() { return D3D_OK; }
HRESULT STDMETHODCALLTYPE Device::EndScene() { return D3D_OK; }

void STDMETHODCALLTYPE Device::SetGammaRamp(UINT, DWORD, const D3DGAMMARAMP* r) {
    if (!r) return;
    gamma = *r;
    Unemulated("gamma ramps (SetGammaRamp: stored, not applied)");
}
void STDMETHODCALLTYPE Device::GetGammaRamp(UINT, D3DGAMMARAMP* r) { if (r) *r = gamma; }

HRESULT STDMETHODCALLTYPE Device::ValidateDevice(DWORD* passes) { if (passes) *passes = 1; return D3D_OK; }
HRESULT STDMETHODCALLTYPE Device::SetSoftwareVertexProcessing(BOOL sw) { softwareVP = sw; return D3D_OK; }
BOOL STDMETHODCALLTYPE Device::GetSoftwareVertexProcessing() { return softwareVP; }
HRESULT STDMETHODCALLTYPE Device::SetNPatchMode(float segs) { if (segs > 0.0f) Unemulated("N-patches"); return D3D_OK; }
float STDMETHODCALLTYPE Device::GetNPatchMode() { return 0.0f; }

// ---- shaders: the caps report none ----
HRESULT STDMETHODCALLTYPE Device::CreateVertexShader(const DWORD*, IDirect3DVertexShader9**) {
    GTA_PORT_TODO("d3d: CreateVertexShader (the device reports no shader support; a shader the game needs gets rewritten in GLSL)");
    return D3DERR_INVALIDCALL;
}
HRESULT STDMETHODCALLTYPE Device::CreatePixelShader(const DWORD*, IDirect3DPixelShader9**) {
    GTA_PORT_TODO("d3d: CreatePixelShader (the device reports no shader support; a shader the game needs gets rewritten in GLSL)");
    return D3DERR_INVALIDCALL;
}
HRESULT STDMETHODCALLTYPE Device::SetVertexShader(IDirect3DVertexShader9* s) { if (s) GTA_PORT_TODO("d3d: a vertex shader"); return D3D_OK; }
HRESULT STDMETHODCALLTYPE Device::GetVertexShader(IDirect3DVertexShader9** s) { if (s) *s = nullptr; return D3D_OK; }
HRESULT STDMETHODCALLTYPE Device::SetPixelShader(IDirect3DPixelShader9* s) { if (s) GTA_PORT_TODO("d3d: a pixel shader"); return D3D_OK; }
HRESULT STDMETHODCALLTYPE Device::GetPixelShader(IDirect3DPixelShader9** s) { if (s) *s = nullptr; return D3D_OK; }
HRESULT STDMETHODCALLTYPE Device::SetVertexShaderConstantF(UINT, const float*, UINT) { return D3D_OK; }
HRESULT STDMETHODCALLTYPE Device::GetVertexShaderConstantF(UINT, float*, UINT) { return D3DERR_INVALIDCALL; }
HRESULT STDMETHODCALLTYPE Device::SetVertexShaderConstantI(UINT, const int*, UINT) { return D3D_OK; }
HRESULT STDMETHODCALLTYPE Device::GetVertexShaderConstantI(UINT, int*, UINT) { return D3DERR_INVALIDCALL; }
HRESULT STDMETHODCALLTYPE Device::SetVertexShaderConstantB(UINT, const BOOL*, UINT) { return D3D_OK; }
HRESULT STDMETHODCALLTYPE Device::GetVertexShaderConstantB(UINT, BOOL*, UINT) { return D3DERR_INVALIDCALL; }
HRESULT STDMETHODCALLTYPE Device::SetPixelShaderConstantF(UINT, const float*, UINT) { return D3D_OK; }
HRESULT STDMETHODCALLTYPE Device::GetPixelShaderConstantF(UINT, float*, UINT) { return D3DERR_INVALIDCALL; }
HRESULT STDMETHODCALLTYPE Device::SetPixelShaderConstantI(UINT, const int*, UINT) { return D3D_OK; }
HRESULT STDMETHODCALLTYPE Device::GetPixelShaderConstantI(UINT, int*, UINT) { return D3DERR_INVALIDCALL; }
HRESULT STDMETHODCALLTYPE Device::SetPixelShaderConstantB(UINT, const BOOL*, UINT) { return D3D_OK; }
HRESULT STDMETHODCALLTYPE Device::GetPixelShaderConstantB(UINT, BOOL*, UINT) { return D3DERR_INVALIDCALL; }

// ---- not used by the game or RW's D3D9 driver as far as the tree shows: stop if that changes ----
#define NOT_USED(what) GTA_PORT_TODO("d3d: " what); return D3DERR_INVALIDCALL;
HRESULT STDMETHODCALLTYPE Device::SetCursorProperties(UINT, UINT, IDirect3DSurface9*) { NOT_USED("SetCursorProperties") }
void STDMETHODCALLTYPE Device::SetCursorPosition(int, int, DWORD) {}
BOOL STDMETHODCALLTYPE Device::ShowCursor(BOOL) { return FALSE; }
HRESULT STDMETHODCALLTYPE Device::CreateAdditionalSwapChain(D3DPRESENT_PARAMETERS*, IDirect3DSwapChain9**) { NOT_USED("CreateAdditionalSwapChain") }
HRESULT STDMETHODCALLTYPE Device::GetSwapChain(UINT, IDirect3DSwapChain9**) { NOT_USED("GetSwapChain") }
UINT STDMETHODCALLTYPE Device::GetNumberOfSwapChains() { return 1; }
HRESULT STDMETHODCALLTYPE Device::GetRasterStatus(UINT, D3DRASTER_STATUS* st) { if (st) { st->InVBlank = FALSE; st->ScanLine = 0; } return D3D_OK; }
HRESULT STDMETHODCALLTYPE Device::SetDialogBoxMode(BOOL) { return D3D_OK; }
HRESULT STDMETHODCALLTYPE Device::GetFrontBufferData(UINT, IDirect3DSurface9*) { NOT_USED("GetFrontBufferData") }
HRESULT STDMETHODCALLTYPE Device::CreateStateBlock(D3DSTATEBLOCKTYPE, IDirect3DStateBlock9**) { NOT_USED("CreateStateBlock") }
HRESULT STDMETHODCALLTYPE Device::BeginStateBlock() { NOT_USED("BeginStateBlock") }
HRESULT STDMETHODCALLTYPE Device::EndStateBlock(IDirect3DStateBlock9**) { NOT_USED("EndStateBlock") }
HRESULT STDMETHODCALLTYPE Device::SetClipStatus(const D3DCLIPSTATUS9*) { return D3D_OK; }
HRESULT STDMETHODCALLTYPE Device::GetClipStatus(D3DCLIPSTATUS9* st) { if (st) st->ClipUnion = st->ClipIntersection = 0; return D3D_OK; }
HRESULT STDMETHODCALLTYPE Device::ProcessVertices(UINT, UINT, UINT, IDirect3DVertexBuffer9*, IDirect3DVertexDeclaration9*, DWORD) { NOT_USED("ProcessVertices") }
HRESULT STDMETHODCALLTYPE Device::DrawRectPatch(UINT, const float*, const D3DRECTPATCH_INFO*) { NOT_USED("DrawRectPatch") }
HRESULT STDMETHODCALLTYPE Device::DrawTriPatch(UINT, const float*, const D3DTRIPATCH_INFO*) { NOT_USED("DrawTriPatch") }
HRESULT STDMETHODCALLTYPE Device::DeletePatch(UINT) { NOT_USED("DeletePatch") }
HRESULT STDMETHODCALLTYPE Device::CreateQuery(D3DQUERYTYPE, IDirect3DQuery9** out) {
    if (!out) return D3D_OK;  // D3D9: a null out asks whether the query type is supported; none is
    return D3DERR_NOTAVAILABLE;
}
#undef NOT_USED

} // namespace d3d
} // namespace port

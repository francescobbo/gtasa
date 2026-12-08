// Test of the port's RenderWare (port/posix/rw/) through the game's own declarations (include/rw_api.h, the RW
// types, the window calls), as the game will drive it. Run from the game folder:
//   ninja -C build/macos/cmake gta_rw_test && (cd ~/Projects/gta-sa && <build>/gta_rw_test)
// NULL backend: API checks. GL3 backend (-DGTA_LIBRW_GL3=ON): also opens the window, draws wheels.DFF with
// wheels.txd for a few frames and writes the last one to rw_test.png (or the path given as argument 1).
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <vector>

#include <windows.h>
#include "rw_api.h"
#include "RpAtomic.h"
#include "RpGeometry.h"
#include "RwRaster.h"
#include "RGBA.h"
#include "FxManager.h"
#include "RwStream.h"
#include "IKBone.h"

// what the game's units define and this test stands in for
RwGlobals* gRwEngineInstance;                                // src/Fx/ScriptEffects.cpp
void* RwMalloc(size_t size, RwUInt32) { return malloc(size); }   // src/MemoryMgr.cpp
void* RwMallocAlign(RwUInt32 size, RwUInt32, RwUInt32) { return malloc(size); }
// src/Fx/ScriptEffects.cpp (0x72f340): the static initialisers of the linked pipeline unit call it
CRGBA::CRGBA(unsigned char r_, unsigned char g_, unsigned char b_, unsigned char a_) {
    r = r_;
    g = g_;
    b = b_;
    a = a_;
}

// the start-up the game's RsRwInitialize does (port/posix/rw/rwapi.cpp)
RwBool RwEngineInit(const RwMemoryFunctions*, RwUInt32, RwUInt32);
RwBool RwEngineOpen(RwEngineOpenParams*);
RwBool RwEngineStart();
RwBool RpWorldPluginAttach();
RwBool RpSkinPluginAttach();
RwBool RpHAnimPluginAttach();
RwBool RpMatFXPluginAttach();
RwBool RpUVAnimPluginAttach();
// RwCameraShowRaster, RwD3D9GetCurrentD3DDevice (resets RW's device caches) and the RxPipeline API: rw_api.h
// the game's render pipelines (src/render/CustomPipelines.cpp, linked into the test)
int Func_5f39c0();                               // 0x5f39c0: the extra vertex colours plugin
int Func_5f1880();                               // 0x5f1880: the env map / specular plugins
int Func_5f3990();                               // 0x5f3990: the building and vertex colour pipelines
int Func_5f1840();                               // 0x5f1840: the vehicle pipeline
void Func_5f1890();                              // 0x5f1890: the vehicle pipeline's light from gDirLight
RpClump* SetVehicleAtomicRender(RpClump* clump);  // 0x5f18d0
RpAtomic* SetBuildingPipeline_5f3910(RpAtomic* atomic);  // 0x5f3910: the building pipeline
void SetupBuildingAtomic(RpAtomic* atomic);              // 0x5f39d0: vertex colour pipeline with night colours
int IsBuildingAtomic(RpAtomic* atomic);                  // 0x5f3a10
int GetPipelineId(RpAtomic* atomic);                     // 0x763d10
void Func_5f3a60();                                      // 0x5f3a60: the day/night balance from the clock
void SetupClumpAtomicPipelines_5f2dc0(RpClump* clump, int force);  // 0x5f2dc0: night/day blend into prelit
RwRGBA* GetExtraColours_5f2940(RpGeometry* geo);         // 0x5f2940: the night colours
RpAtomic* SetVcolPipeline_5f2c90(RpAtomic* atomic);      // 0x5f2c90
// src/ calls these three under a second name (a matching device); on the port nothing collapses them yet
RwRGBA* GetExtraColours_5f2940_alias(RpGeometry* geo) { return GetExtraColours_5f2940(geo); }
RpAtomic* SetVcolPipeline_5f2c90_alias(RpAtomic* atomic) { return SetVcolPipeline_5f2c90(atomic); }
RpAtomic* SetBuildingPipeline_5f3910_alias(RpAtomic* atomic) { return SetBuildingPipeline_5f3910(atomic); }
int IsMatFxAtomic(RpAtomic* atomic);              // 0x5f1910: on the vehicle pipeline
RpLight* gAmbientLight;                          // 0xd13c40 (src/ defines it in a unit the test does not link)
RpLight* gDirLight;                              // 0xd13c44
int Func_763ca0();  // 0x763ca0: the pipeline-id plugin (src/RenderWare/D3DResourceSystem.cpp)
int Func_7675a0();  // 0x7675a0: the visibility plugins (src/render/VisibilityPlugins.cpp)
int CFx::GetFxQuality() { return field_54; }  // src/Fx/CFx.cpp (183 more symbols to link); gFx is zero here
extern int __cdecl RwV3dTransformPoints(...);     // as include/ControllerCameraDrafts.h declares them
extern int __cdecl RwMatrixScale(...);

static int bad = 0;
#define CHECK(c)                                                       \
    do {                                                               \
        if (!(c)) {                                                    \
            printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #c);        \
            bad++;                                                     \
        }                                                              \
    } while (0)

static RpAtomic* CountCB(RpAtomic* a, void* d) {
    ++*(int*)d;
    return a;
}

static RpClump* LoadClump(const char* path) {
    RwStream* s = RwStreamOpen(rwSTREAMFILENAME, rwSTREAMREAD, path);
    if (!s) return nullptr;
    RpClump* c = RwStreamFindChunk(s, 0x10, nullptr, nullptr) ? RpClumpStreamRead(s) : nullptr;  // rwID_CLUMP
    RwStreamClose(s, nullptr);
    return c;
}

// A model from an IMG archive (VER2: "VER2", count, then 32-byte entries {offset, streaming size, archive
// size in 2 KB sectors, name[24]}), read through a memory stream as the game's streaming does
static RpClump* LoadClumpFromImg(const char* img, const char* name) {
    FILE* f = fopen(img, "rb");
    if (!f) return nullptr;
    char magic[4];
    uint32_t n = 0;
    RpClump* c = nullptr;
    if (fread(magic, 4, 1, f) == 1 && !memcmp(magic, "VER2", 4) && fread(&n, 4, 1, f) == 1) {
        for (uint32_t i = 0; i < n && !c; i++) {
            struct { uint32_t offset; uint16_t streamSize, archiveSize; char name[24]; } e;
            if (fread(&e, sizeof e, 1, f) != 1) break;
            if (strncasecmp(e.name, name, sizeof e.name)) continue;
            uint32_t size = (e.streamSize ? e.streamSize : e.archiveSize) * 2048u;
            std::vector<unsigned char> buf(size);
            fseek(f, (long)e.offset * 2048, SEEK_SET);
            if (fread(buf.data(), size, 1, f) != 1) break;
            RwMemory mem = {buf.data(), size};
            RwStream* s = RwStreamOpen(rwSTREAMMEMORY, rwSTREAMREAD, &mem);
            c = RwStreamFindChunk(s, 0x10, nullptr, nullptr) ? RpClumpStreamRead(s) : nullptr;  // rwID_CLUMP
            RwStreamClose(s, nullptr);
        }
    }
    fclose(f);
    return c;
}

static void ApiChecks(RpClump* clump, bool roundTrip) {
    CHECK(gRwEngineInstance && gRwEngineInstance->stringFuncs.vecStrlen("abc") == 3);
    // render states read back what was set (the fog colour converted both ways, an unmapped state)
    unsigned v = 0;
    RwRenderStateSet(rwRENDERSTATEFOGCOLOR, 0x80112233u);
    RwRenderStateGet(rwRENDERSTATEFOGCOLOR, &v);
    CHECK(v == 0x80112233u);
    RwRenderStateSet(rwRENDERSTATESHADEMODE, 2);
    RwRenderStateGet(rwRENDERSTATESHADEMODE, &v);
    CHECK(v == 2);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    RwRenderStateGet(rwRENDERSTATEDESTBLEND, &v);
    CHECK(v == rwBLENDINVSRCALPHA);
    // the clump, then a round trip through a memory stream (as 0x5bb5d7 does with the streaming buffer)
    int n = 0;
    RpClumpForAllAtomics(clump, CountCB, &n);
    CHECK(n == 20 && RpClumpGetNumAtomics(clump) == 20);
    // not with the game's plugins: the extra colours write (0x5f2820) reads the night colours without a null
    // check, as the original (the game never writes a geometry), and the wheels have none
    if (roundTrip) {
        static unsigned char buf[1 << 20];
        RwMemory mem = {buf, sizeof(buf)};
        RwStream* s = RwStreamOpen(rwSTREAMMEMORY, rwSTREAMAPPEND, &mem);
        s->memoryPosition = 0;
        CHECK(((rw::Clump*)clump)->streamWrite(s->impl));
        RwStreamClose(s, &mem);
        CHECK(mem.start == buf);
        s = RwStreamOpen(rwSTREAMMEMORY, rwSTREAMREAD, &mem);
        RpClump* c2 = RwStreamFindChunk(s, 0x10, nullptr, nullptr) ? RpClumpStreamRead(s) : nullptr;
        RwStreamClose(s, nullptr);
        CHECK(c2 && RpClumpGetNumAtomics(c2) == 20);
        if (c2) RpClumpDestroy(c2);
    }
    // frames and matrices, the variadic declarations
    RwFrame* f = RwFrameCreate();
    CVector axis = {0, 0, 1}, t = {1, 2, 3};
    RwFrameRotate(f, &axis, 90.0f, rwCOMBINEREPLACE);
    RwFrameTranslate(f, &t, rwCOMBINEPOSTCONCAT);
    RwMatrix* ltm = RwFrameGetLTM(f);
    CVector in[2] = {{1, 0, 0}, {0, 1, 0}}, out[2], out2[2];
    RwV3dTransformPoints(out, in, 2, ltm);
    CHECK(fabsf(out[0].x - 1) < 1e-5f && fabsf(out[0].y - 3) < 1e-5f && fabsf(out[1].x) < 1e-5f);
    CVector sc = {2, 2, 2};
    RwMatrix* m = RwMatrixCreate();
    *m = *ltm;
    RwMatrixScale(m, &sc, rwCOMBINEPOSTCONCAT);
    RwV3dTransformPoints(out2, in, 2, m);
    CHECK(fabsf(out2[0].y - 6) < 1e-5f);
    RwMatrixDestroy(m);
    // a quaternion made from the matrix rotates like the matrix
    RtQuat q;
    RtQuatConvertFromMatrix(&q, ltm);
    RtQuatTransformVectors(out2, in, 2, &q);
    RwV3dTransformVectors(out, in, 2, ltm);
    CHECK(fabsf(out2[0].x - out[0].x) < 1e-5f && fabsf(out2[0].y - out[0].y) < 1e-5f && fabsf(out2[1].x - out[1].x) < 1e-5f);
    RwFrameDestroy(f);
}

#include <windows.h>
#include <d3d9.h>
// the game's globals the RW layer uses (rw_internals.cpp); without the game's units the test defines them
IDirect3DDevice9* gDevice;  // src/render/RasterTracking.cpp (0xd23768); set by RwEngineStart (stays null on RW_NULL)
struct RwResEntry;
// src/render/RasterTracking.cpp: RW's D3D9 pipeline (rw_pipeline.cpp) takes index buffers from the game's pool
// (0x4d3d10) and frees an entry's buffers through the game's destroy notify (0x4d3d30)
bool Func_4d3d10(int n, void** out) {
    return gDevice && gDevice->CreateIndexBuffer(n * 2, D3DUSAGE_WRITEONLY, D3DFMT_INDEX16, D3DPOOL_MANAGED,
                                                 (IDirect3DIndexBuffer9**)out, nullptr) == D3D_OK;
}
void Func_4d3d30(RwResEntry*) {}  // the test frees nothing before it exits

#ifdef RW_GL3
#include "../d3d/d3d9consts.h"

static DWORD Pixel(IDirect3DSurface9* s, int x, int y) {  // A8R8G8B8 of a system-memory surface
    D3DLOCKED_RECT lr;
    if (s->LockRect(&lr, nullptr, D3DLOCK_READONLY) != D3D_OK) return 0xDEADBEEF;
    DWORD v = *(DWORD*)((char*)lr.pBits + y * lr.Pitch + x * 4);
    s->UnlockRect();
    return v;
}
static bool Near(DWORD c, DWORD want) {  // RGB within a few steps
    for (int sh = 0; sh < 24; sh += 8)
        if (abs((int)((c >> sh) & 0xff) - (int)((want >> sh) & 0xff)) > 6) return false;
    return true;
}
#define CHECK_PIXEL(surf, x, y, want)                                                                       \
    do {                                                                                                     \
        DWORD c_ = Pixel(surf, x, y);                                                                        \
        if (!Near(c_, want)) { printf("FAIL %s:%d pixel (%d,%d) = %06x, want %06x\n", __FILE__, __LINE__,   \
                                      x, y, (unsigned)(c_ & 0xffffff), (unsigned)(want & 0xffffff)); bad++; } \
    } while (0)

struct ScreenVertex { float x, y, z, rhw; DWORD color; float u, v; };
static void ScreenQuad(IDirect3DDevice9* d, float x0, float y0, float x1, float y1, DWORD color) {
    ScreenVertex q[4] = {{x0 - 0.5f, y0 - 0.5f, 0, 1, color, 0, 0}, {x1 - 0.5f, y0 - 0.5f, 0, 1, color, 1, 0},
                         {x0 - 0.5f, y1 - 0.5f, 0, 1, color, 0, 1}, {x1 - 0.5f, y1 - 0.5f, 0, 1, color, 1, 1}};
    d->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1);
    d->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, q, sizeof(ScreenVertex));
}

// Draws through the D3D9 device as the game's pipelines do, inside the camera update (view and projection come
// from RwCameraBeginUpdate), and checks the pixels: lighting, culling, depth, textures, a render target.
struct D3DTest {
    IDirect3DVertexBuffer9* vb = nullptr;
    IDirect3DIndexBuffer9* ib = nullptr;
    IDirect3DTexture9* checker = nullptr;
    IDirect3DTexture9* rt = nullptr;
    IDirect3DSurface9* rtSurf = nullptr;
    IDirect3DSurface9* rtCopy = nullptr;
    bool ok = false;
    // the camera: at = view direction, screenRight = -right (RW's right vector points to the screen's left)
    void Init(IDirect3DDevice9* d, const RwMatrix& cam) {
        CHECK(d);
        if (!d) return;
        CVector at = cam.at, up = cam.up, sr = {-cam.right.x, -cam.right.y, -cam.right.z};
        auto P = [&](float a, float r, float u) {
            return CVector{cam.pos.x + at.x * a + sr.x * r + up.x * u, cam.pos.y + at.y * a + sr.y * r + up.y * u,
                           cam.pos.z + at.z * a + sr.z * r + up.z * u};
        };
        // two triangles 3 units ahead, facing the camera: clockwise on screen (drawn, D3DCULL_CCW keeps it)
        // at the centre, counter-clockwise (culled) to the left
        struct V { CVector p, n; } v[6];
        CVector n = {-at.x, -at.y, -at.z};
        float s = 0.5f, c = 0.25f;
        v[0] = {P(3, -s, s), n}; v[1] = {P(3, s, s), n}; v[2] = {P(3, 0, -s), n};
        v[3] = {P(3, -0.8f - c, c), n}; v[4] = {P(3, -0.8f, -c), n}; v[5] = {P(3, -0.8f + c, c), n};
        CHECK(d->CreateVertexBuffer(sizeof v, D3DUSAGE_WRITEONLY, D3DFVF_XYZ | D3DFVF_NORMAL, D3DPOOL_MANAGED, &vb, nullptr) == D3D_OK);
        void* p;
        CHECK(vb->Lock(0, 0, &p, 0) == D3D_OK);
        memcpy(p, v, sizeof v);
        vb->Unlock();
        WORD idx[6] = {0, 1, 2, 3, 4, 5};
        CHECK(d->CreateIndexBuffer(sizeof idx, D3DUSAGE_WRITEONLY, D3DFMT_INDEX16, D3DPOOL_MANAGED, &ib, nullptr) == D3D_OK);
        CHECK(ib->Lock(0, 0, &p, 0) == D3D_OK);
        memcpy(p, idx, sizeof idx);
        ib->Unlock();
        // 2x2 checker: red, green / blue, white
        CHECK(d->CreateTexture(2, 2, 1, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, &checker, nullptr) == D3D_OK);
        D3DLOCKED_RECT lr;
        CHECK(checker->LockRect(0, &lr, nullptr, 0) == D3D_OK);
        DWORD* row0 = (DWORD*)lr.pBits;
        DWORD* row1 = (DWORD*)((char*)lr.pBits + lr.Pitch);
        row0[0] = 0xFFFF0000; row0[1] = 0xFF00FF00; row1[0] = 0xFF0000FF; row1[1] = 0xFFFFFFFF;
        checker->UnlockRect(0);
        CHECK(d->CreateTexture(64, 64, 1, D3DUSAGE_RENDERTARGET, D3DFMT_X8R8G8B8, D3DPOOL_DEFAULT, &rt, nullptr) == D3D_OK);
        CHECK(rt->GetSurfaceLevel(0, &rtSurf) == D3D_OK);
        CHECK(d->CreateOffscreenPlainSurface(64, 64, D3DFMT_A8R8G8B8, D3DPOOL_SYSTEMMEM, &rtCopy, nullptr) == D3D_OK);
        ok = vb && ib && checker && rtSurf && rtCopy;
    }
    void Draw(IDirect3DDevice9* d, bool check) {
        if (!ok) return;
        // the 3D triangles: lit by a directional light along the view direction, material colour only
        D3DMATRIX id = {{{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}}};
        d->SetTransform(D3DTS_WORLD, &id);
        d->SetRenderState(D3DRS_ZENABLE, TRUE);
        d->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
        d->SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW);
        d->SetRenderState(D3DRS_LIGHTING, TRUE);
        d->SetRenderState(D3DRS_AMBIENT, 0);
        d->SetRenderState(D3DRS_COLORVERTEX, FALSE);
        D3DLIGHT9 l = {};
        l.Type = D3DLIGHT_DIRECTIONAL;
        l.Diffuse = {1, 1, 1, 1};
        l.Direction = {lightDir.x, lightDir.y, lightDir.z};
        d->SetLight(0, &l);
        d->LightEnable(0, TRUE);
        D3DMATERIAL9 mat = {};
        mat.Diffuse = {1.0f, 0.5f, 0.0f, 1.0f};
        d->SetMaterial(&mat);
        d->SetTexture(0, nullptr);
        d->SetFVF(D3DFVF_XYZ | D3DFVF_NORMAL);
        d->SetStreamSource(0, vb, 0, 24);
        d->SetIndices(ib);
        d->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 0, 3, 0, 1);
        mat.Diffuse = {0.0f, 1.0f, 0.0f, 1.0f};
        d->SetMaterial(&mat);
        d->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 3, 3, 3, 1);
        // screen-space quads: the checker (point sampled) top left
        d->SetRenderState(D3DRS_LIGHTING, FALSE);
        d->SetRenderState(D3DRS_ZENABLE, FALSE);
        d->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
        // texture times vertex colour (RW's driver leaves stage 0 at SELECTARG2 DIFFUSE when it opens, 0x831310)
        d->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
        d->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        d->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        d->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
        d->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        d->SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_POINT);
        d->SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_POINT);
        d->SetTexture(0, checker);
        ScreenQuad(d, 0, 0, 100, 100, 0xFFFFFFFF);
        // a render target: blue, a yellow quad in its top-left quarter; then shown top right on the screen
        IDirect3DSurface9* bb = nullptr;
        d->GetRenderTarget(0, &bb);
        d->SetRenderTarget(0, rtSurf);
        d->Clear(0, nullptr, D3DCLEAR_TARGET, 0xFF0000FF, 1.0f, 0);
        d->SetTexture(0, nullptr);
        ScreenQuad(d, 0, 0, 32, 32, 0xFFFFFF00);
        d->SetRenderTarget(0, bb);
        if (check) {
            CHECK(d->GetRenderTargetData(rtSurf, rtCopy) == D3D_OK);
            CHECK_PIXEL(rtCopy, 8, 8, 0xFFFFFF00);
            CHECK_PIXEL(rtCopy, 48, 48, 0xFF0000FF);
        }
        D3DSURFACE_DESC bd;
        bb->GetDesc(&bd);
        d->SetTexture(0, rt);
        ScreenQuad(d, (float)bd.Width - 100, 0, (float)bd.Width, 100, 0xFFFFFFFF);
        bb->Release();
    }
    void Check(IDirect3DDevice9* d, int w, int h) {
        if (!ok) return;
        IDirect3DSurface9 *bb = nullptr, *copy = nullptr;
        d->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &bb);
        CHECK(d->CreateOffscreenPlainSurface(w, h, D3DFMT_A8R8G8B8, D3DPOOL_SYSTEMMEM, &copy, nullptr) == D3D_OK);
        CHECK(d->GetRenderTargetData(bb, copy) == D3D_OK);
        CHECK_PIXEL(copy, 25, 25, 0xFFFF0000);  // checker texels
        CHECK_PIXEL(copy, 75, 25, 0xFF00FF00);
        CHECK_PIXEL(copy, 25, 75, 0xFF0000FF);
        CHECK_PIXEL(copy, 75, 75, 0xFFFFFFFF);
        CHECK_PIXEL(copy, w - 88, 12, 0xFFFFFF00);  // render target, top-left quarter yellow
        CHECK_PIXEL(copy, w - 12, 88, 0xFF0000FF);
        // the lit triangle at the centre (its centroid: a sixth of its height above the centre)
        int cx = w / 2, cy = h / 2 - (int)(0.5f / 3 / (3 * 0.5f) * (w / 2));
        CHECK_PIXEL(copy, cx, cy, 0xFFFF8000);
        // the counter-clockwise one is culled: no green there
        int gx = w / 2 - (int)(0.8f / (3 * 0.5f) * (w / 2)), gy = h / 2 - (int)(0.25f / 3 / (3 * 0.5f) * (w / 2));
        DWORD g = Pixel(copy, gx, gy);
        CHECK(!Near(g, 0xFF00FF00));
        // the wheels on the row through the centre, left and right of the triangle: drawn, not background
        int wheel = 0;
        for (int x = 0; x < w; x++)
            if ((x < w * 5 / 16 || x > w * 11 / 16) && !Near(Pixel(copy, x, h / 2), 0xFF283C5A)) wheel++;
        CHECK(wheel > w / 5);
        copy->Release();
        bb->Release();
    }
    CVector lightDir;
};

// The model drawn the way the game draws: a camera with a frame buffer and Z buffer, begin/clear/render/end/show.
static void Render(RpClump* clump, HWND wnd, const char* shot, const char* which) {
    RECT rc;
    GetClientRect(wnd, &rc);
    RwCamera* cam = RwCameraCreate();
    RwFrame* cf = RwFrameCreate();
    _rwObjectHasFrameSetFrame(cam, cf);
    ((rw::Camera*)cam)->frameBuffer = (rw::Raster*)RwRasterCreate(rc.right, rc.bottom, 0, 2);  // rwRASTERTYPECAMERA
    ((rw::Camera*)cam)->zBuffer = (rw::Raster*)RwRasterCreate(rc.right, rc.bottom, 0, 1);      // rwRASTERTYPEZBUFFER
    RwCameraSetNearClipPlane(cam, 0.05f);
    RwCameraSetFarClipPlane(cam, 500.0f);
    RwV2d vw = {0.5f, 0.5f * rc.bottom / rc.right};
    RwCameraSetViewWindow(cam, &vw);
    // lights belong to a world in RW (rpworld.h): the game's own world comes with the game code, librw's here
    rw::World* world = rw::World::create();
    world->addCamera((rw::Camera*)cam);
    RpLight* amb = RpLightCreate(rpLIGHTAMBIENT);
    RwRGBAReal grey = {0.6f, 0.6f, 0.6f, 1.0f};
    RpLightSetColor(amb, &grey);
    world->addLight((rw::Light*)amb);
    RpLight* dir = RpLightCreate(rpLIGHTDIRECTIONAL);
    RwRGBAReal white = {1.0f, 1.0f, 1.0f, 1.0f};
    RpLightSetColor(dir, &white);
    RwFrame* lf = RwFrameCreate();
    CVector lx = {1, 0, 0};
    RwFrameRotate(lf, &lx, 135.0f, rwCOMBINEREPLACE);
    _rwObjectHasFrameSetFrame(dir, lf);
    world->addLight((rw::Light*)dir);
    gAmbientLight = amb;
    gDirLight = dir;
    bool building = !strcmp(which, "building") || !strcmp(which, "vcol");
    // the wheels stand in a row along y: look at the row from +x, a little above, framing all of them
    float ymin = 1e9f, ymax = -1e9f, zc = 0;
    int n = 0;
    FORLIST(lnk, ((rw::Clump*)clump)->atomics) {
        RwMatrix* ltm = RwFrameGetLTM(((RpAtomic*)rw::Atomic::fromClump(lnk))->parent);
        if (ltm->pos.y < ymin) ymin = ltm->pos.y;
        if (ltm->pos.y > ymax) ymax = ltm->pos.y;
        zc += ltm->pos.z;
        n++;
    }
    zc /= n;
    float dist = (ymax - ymin + 1.5f) / (2 * vw.x) * 0.6f;
    RwMatrix& cm = cf->modelling;  // the game's field name for the frame's matrix
    cm.at = {-0.97f, 0, -0.24f};    // view direction
    cm.up = {-0.24f, 0, 0.97f};
    cm.right = {0, -1, 0};          // RW matrices are right-handed: right = up x at (the screen's left)
    cm.pos = {dist, (ymin + ymax) / 2, zc + dist * 0.25f};
    if (building) {  // one atomic: look at its bounding sphere from a corner above
        RpAtomic* a = (RpAtomic*)rw::Atomic::fromClump(((rw::Clump*)clump)->atomics.link.next);
        rw::Sphere* sph = ((rw::Atomic*)a)->getWorldBoundingSphere();
        CVector at = {-1, -0.7f, -0.5f}, up0 = {0, 0, 1};
        at.Normalise();
        CVector right, up;
        CrossProduct(&right, &up0, &at);  // right = up x at
        right.Normalise();
        CrossProduct(&up, &at, &right);
        float d = sph->radius / vw.x * 1.1f;
        cm.at = at;
        cm.up = up;
        cm.right = right;
        cm.pos = {sph->center.x - at.x * d, sph->center.y - at.y * d, sph->center.z - at.z * d};
    }
    RwMatrixUpdate(&cm);
    RwFrameUpdateObjects(cf);
    // the pipeline RW_TEST_PIPELINE names (main)
    if (!strcmp(which, "vehicle")) {
        SetVehicleAtomicRender(clump);
        Func_5f1890();
        FORLIST(lnk, ((rw::Clump*)clump)->atomics) CHECK(IsMatFxAtomic((RpAtomic*)rw::Atomic::fromClump(lnk)));
    } else if (building) {
        FORLIST(lnk, ((rw::Clump*)clump)->atomics) {
            RpAtomic* a = (RpAtomic*)rw::Atomic::fromClump(lnk);
            if (!strcmp(which, "building")) {
                SetBuildingPipeline_5f3910(a);
                CHECK(GetPipelineId(a) == 0x53f2009c);
            } else {
                CHECK(GetExtraColours_5f2940(a->geometry) != nullptr);  // the night colours were read
                SetupBuildingAtomic(a);
                CHECK(GetPipelineId(a) == 0x53f20098 && IsBuildingAtomic(a));
            }
        }
        Func_5f3a60();                               // the balance (the clock is 0:00 here: night)
        SetupClumpAtomicPipelines_5f2dc0(clump, 1);  // night/day blend into the prelit colours (vcol only)
    } else if (!strcmp(which, "rw")) {
        RxPipeline* pipe = RxPipelineCreate();
        RxNodeDefinition* def = RxNodeDefinitionGetD3D9AtomicAllInOne();
        CHECK(pipe && RxLockedPipeUnlock(RxLockedPipeAddFragment(RxPipelineLock(pipe), nullptr, def, nullptr)) &&
              RxPipelineFindNodeByName(pipe, def->name, nullptr, nullptr));
        FORLIST(lnk, ((rw::Clump*)clump)->atomics) ((RpAtomic*)rw::Atomic::fromClump(lnk))->pipeline = pipe;
    }
    D3DTest d3d;
    d3d.Init(gDevice, cm);
    d3d.lightDir = cm.at;
    for (int frame = 0; frame < 120; frame++) {
        if (frame % 10 == 0) {  // the window's close button ends the test
            MSG msg;
            if (PeekMessageA(&msg, nullptr, 0, 0, PM_REMOVE) && msg.message == WM_QUIT) break;
        }
        RwRGBA bg = {40, 60, 90, 255};
        RwCameraClear(cam, &bg, rwCAMERACLEARIMAGE | rwCAMERACLEARZ);
        RwCameraBeginUpdate(cam);
        RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
        RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
        RpClumpRender(clump);
        if (!building && !getenv("RW_TEST_NO_D3D")) {  // RW_TEST_NO_D3D=1: librw's drawing only
            d3d.Draw(gDevice, frame == 119);
            if (frame == 119) d3d.Check(gDevice, rc.right, rc.bottom);
            RwD3D9GetCurrentD3DDevice();  // the test set the device's transforms itself: RW's caches start again
        }
        RwCameraEndUpdate(cam);
        if (frame == 119 && shot) {  // the back buffer before it is shown: RGB, bottom row first
            RwRaster* fb = (RwRaster*)((rw::Camera*)cam)->frameBuffer;
            RwUInt8* px = RwRasterLock(fb, 0, 2);  // rwRASTERLOCKREAD
            int w = fb->width, h = fb->height;
            rw::Image* img = rw::Image::create(w, h, 24);
            img->allocate();
            for (int y = 0; y < h; y++) memcpy(img->pixels + y * img->stride, px + (h - 1 - y) * fb->stride, (size_t)w * 3);
            if (building) {  // the model covers a good part of the frame, in more than one colour
                int drawn = 0, colours = 0;
                unsigned first = 0;
                for (int y = 0; y < h; y++)
                    for (int x = 0; x < w; x++) {
                        const RwUInt8* p = px + y * fb->stride + x * 3;
                        unsigned c = p[0] | p[1] << 8 | p[2] << 16;
                        if (abs(p[0] - 40) + abs(p[1] - 60) + abs(p[2] - 90) < 6) continue;
                        if (!drawn++) first = c;
                        else if (c != first) colours++;
                    }
                printf("building: %d pixels drawn, %d not the first's colour\n", drawn, colours);
                CHECK(drawn > w * h / 10 && colours > drawn / 4);
            }
            RwRasterUnlock(fb);
            rw::writePNG(img, shot);
            img->destroy();
            printf("wrote %s (%dx%d)\n", shot, w, h);
        }
        CHECK(RwCameraShowRaster(cam, wnd, 1));
    }
}
#endif

int main(int argc, char** argv) {
    WNDCLASSA wc = {};
    wc.lpszClassName = "Grand theft auto San Andreas";
    RegisterClassA(&wc);
    HWND wnd = CreateWindowExA(0, wc.lpszClassName, "GTA: San Andreas (rw_test)", 0, 0, 0, 800, 600, nullptr, nullptr, nullptr, nullptr);
    CHECK(RwEngineInit(nullptr, 0, 0));
    CHECK(RpWorldPluginAttach() && RpSkinPluginAttach() && RpHAnimPluginAttach() && RpMatFXPluginAttach() && RpUVAnimPluginAttach());
    // RW_TEST_PIPELINE: rw (default: RW's all-in-one node with its default callbacks, rw_pipeline.cpp), vehicle
    // (the game's vehicle pipeline, src/render/CustomPipelines.cpp, with the game's plugins) or librw (librw's own).
    const char* pipeline = getenv("RW_TEST_PIPELINE") ? getenv("RW_TEST_PIPELINE") : "rw";
    bool game = !strcmp(pipeline, "vehicle") || !strcmp(pipeline, "building") || !strcmp(pipeline, "vcol");
    if (game) CHECK(Func_7675a0() && Func_763ca0() && Func_5f39c0() && Func_5f1880());  // the game's own plugins, after RW's
    RwEngineOpenParams p = {wnd};
    CHECK(RwEngineOpen(&p) && RwEngineStart());
#ifdef RW_GL3
    if (game) CHECK(Func_5f3990() && Func_5f1840());  // the game's pipelines (need the device's caps)
#endif
    ShowWindow(wnd, SW_SHOW);

    RwStream* s = RwStreamOpen(rwSTREAMFILENAME, rwSTREAMREAD, "models\\generic\\wheels.txd");
    CHECK(s);
    if (s) {
        RwTexDictionary* txd = nullptr;
        if (RwStreamFindChunk(s, 0x16, nullptr, nullptr))  // rwID_TEXDICTIONARY
            txd = (RwTexDictionary*)rw::TexDictionary::streamRead(s->impl);
        RwStreamClose(s, nullptr);
        CHECK(txd);
        if (txd) RwTexDictionarySetCurrent(txd);
    }
    // the wheels, or for the building pipelines a building from the game's archive (one atomic, prelit, with
    // night colours)
    bool buildingModel = game && strcmp(pipeline, "vehicle");
    RpClump* clump = buildingModel ? LoadClumpFromImg("models/gta3.img", "sw_trailer03.dff")
                                                          : LoadClump("models\\generic\\wheels.DFF");
    CHECK(clump);
    if (clump && !buildingModel) ApiChecks(clump, !game);  // the API checks know the wheels
#ifdef RW_GL3
    if (clump) Render(clump, wnd, argc > 1 ? argv[1] : "rw_test.png", pipeline);
#else
    (void)argc;
    (void)argv;
#endif
    printf("rw_test: %d failures\n", bad);
    return bad != 0;
}

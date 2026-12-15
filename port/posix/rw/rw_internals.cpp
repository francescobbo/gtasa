// macOS port: RenderWare functions the game calls under placeholder names (main has no SDK name for them yet),
// on librw and on the port's D3D9 device (port/posix/d3d/). Each one keeps the declaration the game's unit uses;
// the comment gives the asm evidence for what it is. When main names one, its definition moves to rwapi.cpp under
// the SDK name. README.md, "Rendering", layer 2: RW's D3D9 driver on the device.
//
// RW's driver keeps D3D render and texture-stage states in caches with dirty lists (0xd24d10 / 0xd23c38) and
// sends them before each draw (0x830a50). The port sends each state at once: the device keeps its own copy, so
// a Get returns the same value and a draw sees the same states. The other caches (streams, declarations,
// transforms, lights, material) are kept as the original keeps them.
#include <windows.h>
#include <d3d9.h>
#include <string.h>
#include <list>
#include <vector>
#include <stdio.h>
#include <stdlib.h>
#ifdef RW_GL3
#include <SDL3/SDL.h>
#endif
#include "rw_api.h"
#include "RwGlobals.h"
#include "RwCamera.h"
#include "RwRaster.h"
#include "RwTexture.h"
#include "../d3d/d3d9consts.h"
#ifdef RW_GL3
#include "../d3d/d3d_device.h"
#include "src/gl/rwgl3.h"
#endif

extern IDirect3DDevice9* gDevice;  // 0xd23768: RW's D3D9 device (src/render/RasterTracking.cpp)
extern float gAmbient_959d58[3];   // 0x959d58: the ambient light colour (src/render/CustomPipelines.cpp)
struct CRaster;                    // include/RwD3D9Raster.h: on the port a librw raster

// ---- RW render states on the device (0x832c70 Set, 0x832060 Get, 0x831310 defaults) ----

// Per texture stage, 24 bytes from 0xd26048 in the original: raster, address U/V, filter, border, anisotropy
struct StageCache {
    void* raster;
    int addressU, addressV, filter, border, anisotropy;
};
static StageCache gStage[8];
static int gZWrite, gZTest;                              // 0xd26000, 0xd26004
static int gStencil[8];                                  // 0xd26008..0xd26024: enable, fail, zfail, pass, function, ref, mask, writemask
static int gVertexAlpha, gTextureAlpha;                  // 0xd26028, 0xd2602c
static int gCull;                                        // 0xd26030
static int gFogEnable, gFogType;                         // 0xd26034, 0xd26038
static float gFogDensity;                                // 0xd2603c
static unsigned gFogColor;                               // 0xd26040
static int gShadeMode;                                   // 0xd26044
static int gSrcBlend, gDestBlend;                        // 0xd26108, 0xd2610c
static int gAlphaFunc, gAlphaTestOn;                     // 0xd26110, 0xd26114 (on = function is not ALWAYS)

// RW value -> D3D value tables (all identities in the exe except these two)
static const DWORD kFogType[4] = {0, D3DFOG_LINEAR, D3DFOG_EXP, D3DFOG_EXP2};  // 0x8d06fc
static const DWORD kFilter[8][2] = {                                            // 0x8d0750: min/mag, mip
    {D3DTEXF_NONE, D3DTEXF_NONE},    {D3DTEXF_POINT, D3DTEXF_NONE},   {D3DTEXF_LINEAR, D3DTEXF_NONE},
    {D3DTEXF_POINT, D3DTEXF_POINT},  {D3DTEXF_LINEAR, D3DTEXF_POINT}, {D3DTEXF_POINT, D3DTEXF_LINEAR},
    {D3DTEXF_LINEAR, D3DTEXF_LINEAR}, {D3DTEXF_ANISOTROPIC, D3DTEXF_LINEAR}};

static void RS(DWORD state, DWORD value) { if (gDevice) gDevice->SetRenderState(state, value); }
static void SS(DWORD stage, DWORD type, DWORD value) { if (gDevice) gDevice->SetSamplerState(stage, type, value); }
static DWORD RasterCaps();

// 0x8328f0: vertex alpha. Without a texture with alpha, blending and the alpha test follow it.
static int SetVertexAlpha(int on) {
    gVertexAlpha = on;
    if (!gTextureAlpha) {
        RS(D3DRS_ALPHABLENDENABLE, on);
        RS(D3DRS_ALPHATESTENABLE, on ? gAlphaTestOn : 0);
    }
    return 1;
}

void SetAlpha(int on) { SetVertexAlpha(on); }  // 0x8328f0 under the game's name
RwBool Func_8329e0() { return gVertexAlpha; }   // 0x8329e0: the vertex alpha state (rw_api.h: no SDK name)

// 0x832520 (first half): a texture with alpha turns blending on as vertex alpha does
static void SetTextureAlpha(int on) {
    if (gTextureAlpha == on) return;
    gTextureAlpha = on;
    if (gVertexAlpha) return;
    RS(D3DRS_ALPHABLENDENABLE, on);
    RS(D3DRS_ALPHATESTENABLE, on ? gAlphaTestOn : 0);
}

static void SetFilter(int stage, int f) {
    if (f < 0 || f > 7) return;
    gStage[stage].filter = f;
    SS(stage, D3DSAMP_MINFILTER, kFilter[f][0]);
    SS(stage, D3DSAMP_MAGFILTER, kFilter[f][0]);
    SS(stage, D3DSAMP_MIPFILTER, kFilter[f][1]);
}

int RwD3D9SetTexture_832520(void* raster, unsigned stage);
int PortTextureMaxAnisotropy(RwTexture* t);  // rwapi_plugins.cpp: -1 without the anisotropy plugin

// The fog modes for a fog type (0x832c70 case 16): table fog when the device has it, else vertex fog; a linear
// fog runs from the current camera's fog plane to its far plane
static void ApplyFogType(int type) {
    DWORD caps = RasterCaps();
    DWORD mode = (type >= 0 && type < 4) ? kFogType[type] : 0;
    if ((caps & D3DPRASTERCAPS_FOGTABLE) && (caps & D3DPRASTERCAPS_WFOG)) {
        RS(D3DRS_FOGTABLEMODE, mode);
        RS(D3DRS_FOGVERTEXMODE, D3DFOG_NONE);
    } else {
        RS(D3DRS_FOGTABLEMODE, D3DFOG_NONE);
        RS(D3DRS_FOGVERTEXMODE, mode);
    }
    gFogType = type;
    rw::Camera* cam = rw::engine ? rw::engine->currentCamera : nullptr;
    if (type == rwFOGTYPELINEAR && cam) {
        float start = cam->fogPlane, end = cam->farPlane;
        DWORD s, e;
        memcpy(&s, &start, 4);
        memcpy(&e, &end, 4);
        RS(D3DRS_FOGSTART, s);
        RS(D3DRS_FOGEND, e);
    }
}

// The D3D side of RwRenderStateSet (rwapi.cpp sends librw its states first). Returns RW's result.
int PortD3D9RenderStateSet(int state, void* param) {
    DWORD v = (DWORD)(uintptr_t)param;
    switch (state) {
    case rwRENDERSTATETEXTURERASTER: return RwD3D9SetTexture_832520(param, 0);
    case rwRENDERSTATETEXTUREADDRESS:
        gStage[0].addressU = gStage[0].addressV = v;
        SS(0, D3DSAMP_ADDRESSU, v);
        SS(0, D3DSAMP_ADDRESSV, v);
        return 1;
    case rwRENDERSTATETEXTUREADDRESSU: gStage[0].addressU = v; SS(0, D3DSAMP_ADDRESSU, v); return 1;
    case rwRENDERSTATETEXTUREADDRESSV: gStage[0].addressV = v; SS(0, D3DSAMP_ADDRESSV, v); return 1;
    case rwRENDERSTATETEXTUREPERSPECTIVE: return 1;
    case rwRENDERSTATEZTESTENABLE:  // 0x8333c0
        gZTest = v;
        RS(D3DRS_ZENABLE, gZTest || gZWrite);
        RS(D3DRS_ZFUNC, v ? D3DCMP_LESSEQUAL : D3DCMP_ALWAYS);
        return 1;
    case rwRENDERSTATEZWRITEENABLE:  // 0x8332c0
        gZWrite = v;
        RS(D3DRS_ZENABLE, gZTest || gZWrite);
        RS(D3DRS_ZWRITEENABLE, v);
        return 1;
    case rwRENDERSTATESHADEMODE: gShadeMode = v; RS(D3DRS_SHADEMODE, v); return 1;  // 0x8334c0
    case rwRENDERSTATETEXTUREFILTER:  // 0x8323d0
        SetFilter(0, v);
        if (gStage[0].anisotropy > 1) {
            gStage[0].anisotropy = 1;
            SS(0, D3DSAMP_MAXANISOTROPY, 1);
        }
        return 1;
    case rwRENDERSTATESRCBLEND: gSrcBlend = v; RS(D3DRS_SRCBLEND, v); return 1;     // 0x832480
    case rwRENDERSTATEDESTBLEND: gDestBlend = v; RS(D3DRS_DESTBLEND, v); return 1;  // 0x8324d0
    case rwRENDERSTATEVERTEXALPHAENABLE: return SetVertexAlpha(v);
    case rwRENDERSTATEBORDERCOLOR: gStage[0].border = v; SS(0, D3DSAMP_BORDERCOLOR, v); return 1;  // 0x833510
    case rwRENDERSTATEFOGENABLE:
        gFogEnable = v;
        if (RasterCaps() & (D3DPRASTERCAPS_FOGVERTEX | D3DPRASTERCAPS_FOGTABLE)) RS(D3DRS_FOGENABLE, v);
        return 1;
    case rwRENDERSTATEFOGCOLOR: gFogColor = v; RS(D3DRS_FOGCOLOR, v); return 1;  // both 0xAARRGGBB
    case rwRENDERSTATEFOGTYPE: ApplyFogType(v); return 1;
    case rwRENDERSTATEFOGDENSITY: {  // the parameter points at the float (0x832ed0)
        float d = *(const float*)param;
        if (d != gFogDensity) {
            DWORD bits;
            memcpy(&bits, &d, 4);
            RS(D3DRS_FOGDENSITY, bits);
            gFogDensity = d;
        }
        return 1;
    }
    case rwRENDERSTATECULLMODE: gCull = v; RS(D3DRS_CULLMODE, v); return 1;  // 0x833550; RW and D3D values alike
    case rwRENDERSTATESTENCILENABLE: gStencil[0] = v; RS(D3DRS_STENCILENABLE, v); return 1;
    case rwRENDERSTATESTENCILFAIL:
    case rwRENDERSTATESTENCILZFAIL:
    case rwRENDERSTATESTENCILPASS:
    case rwRENDERSTATESTENCILFUNCTION:
    case rwRENDERSTATESTENCILFUNCTIONREF:
    case rwRENDERSTATESTENCILFUNCTIONMASK:
    case rwRENDERSTATESTENCILFUNCTIONWRITEMASK:  // 0x832a40..0x832c20: D3DRS 53..59 in RW's order
        gStencil[state - rwRENDERSTATESTENCILENABLE] = v;
        RS(D3DRS_STENCILFAIL + (state - rwRENDERSTATESTENCILFAIL), v);
        return 1;
    case rwRENDERSTATEALPHATESTFUNCTION:  // 0x8331bd
        if ((int)v != gAlphaFunc) {
            gAlphaFunc = v;
            gAlphaTestOn = v != rwALPHATESTFUNCTIONALWAYS;
            if (gDevice) {
                DWORD blend = 0;
                gDevice->GetRenderState(D3DRS_ALPHABLENDENABLE, &blend);
                if (blend) RS(D3DRS_ALPHATESTENABLE, gAlphaTestOn);
            }
            RS(D3DRS_ALPHAFUNC, v);
        }
        return 1;
    case rwRENDERSTATEALPHATESTFUNCTIONREF: RS(D3DRS_ALPHAREF, v); return 1;  // 0x83322e
    default: return 0;
    }
}

// 0x832060: RwRenderStateGet from the caches above
int PortD3D9RenderStateGet(int state, void* out) {
    int* o = (int*)out;
    switch (state) {
    case rwRENDERSTATETEXTURERASTER: *(void**)out = gStage[0].raster; return 1;
    case rwRENDERSTATETEXTUREADDRESS:
        if (gStage[0].addressU == gStage[0].addressV) { *o = gStage[0].addressU; return 1; }
        *o = 0;
        return 0;
    case rwRENDERSTATETEXTUREADDRESSU: *o = gStage[0].addressU; return 1;
    case rwRENDERSTATETEXTUREADDRESSV: *o = gStage[0].addressV; return 1;
    case rwRENDERSTATETEXTUREPERSPECTIVE: *o = 1; return 1;
    case rwRENDERSTATEZTESTENABLE: *o = gZTest; return 1;
    case rwRENDERSTATESHADEMODE: *o = gShadeMode; return 1;
    case rwRENDERSTATEZWRITEENABLE: *o = gZWrite; return 1;
    case rwRENDERSTATETEXTUREFILTER: *o = gStage[0].filter; return 1;
    case rwRENDERSTATESRCBLEND: *o = gSrcBlend; return 1;
    case rwRENDERSTATEDESTBLEND: *o = gDestBlend; return 1;
    case rwRENDERSTATEVERTEXALPHAENABLE: *o = gVertexAlpha; return 1;
    case rwRENDERSTATEBORDERCOLOR: *o = gStage[0].border; return 1;
    case rwRENDERSTATEFOGENABLE: *o = gFogEnable; return 1;
    case rwRENDERSTATEFOGCOLOR: *o = (int)gFogColor; return 1;
    case rwRENDERSTATEFOGTYPE: *o = gFogType; return 1;
    case rwRENDERSTATEFOGDENSITY: *(float*)out = gFogDensity; return 1;
    case rwRENDERSTATECULLMODE: *o = gCull; return 1;
    case rwRENDERSTATESTENCILENABLE:
    case rwRENDERSTATESTENCILFAIL:
    case rwRENDERSTATESTENCILZFAIL:
    case rwRENDERSTATESTENCILPASS:
    case rwRENDERSTATESTENCILFUNCTION:
    case rwRENDERSTATESTENCILFUNCTIONREF:
    case rwRENDERSTATESTENCILFUNCTIONMASK:
    case rwRENDERSTATESTENCILFUNCTIONWRITEMASK: *o = gStencil[state - rwRENDERSTATESTENCILENABLE]; return 1;
    case rwRENDERSTATEALPHATESTFUNCTION: *o = gAlphaFunc; return 1;
    case rwRENDERSTATEALPHATESTFUNCTIONREF: {
        DWORD ref = 0;
        if (gDevice) gDevice->GetRenderState(D3DRS_ALPHAREF, &ref);
        *o = ref;
        return 1;
    }
    default: return 0;
    }
}


// 0x831310: the states RW's driver sets when the device opens
void PortD3D9RenderStateOpen() {
    memset(gStage, 0, sizeof gStage);
    gFogEnable = 0;
    gFogType = rwFOGTYPELINEAR;
    gFogDensity = 1.0f;
    gFogColor = 0;
    RS(D3DRS_FOGENABLE, 0);
    ApplyFogType(rwFOGTYPELINEAR);
    RS(D3DRS_FOGCOLOR, 0);
    gShadeMode = D3DSHADE_GOURAUD;
    RS(D3DRS_SHADEMODE, D3DSHADE_GOURAUD);
    RS(D3DRS_ZFUNC, D3DCMP_LESSEQUAL);
    RS(D3DRS_ZWRITEENABLE, 1);
    RS(D3DRS_ZENABLE, 1);
    gZWrite = gZTest = 1;
    RS(D3DRS_STENCILENABLE, 0);
    RS(D3DRS_STENCILFAIL, D3DSTENCILOP_KEEP);
    RS(D3DRS_STENCILZFAIL, D3DSTENCILOP_KEEP);
    RS(D3DRS_STENCILPASS, D3DSTENCILOP_KEEP);
    RS(D3DRS_STENCILFUNC, D3DCMP_ALWAYS);
    RS(D3DRS_STENCILREF, 0);
    RS(D3DRS_STENCILMASK, 0xffffffff);
    RS(D3DRS_STENCILWRITEMASK, 0xffffffff);
    int stencil[8] = {0, 1, 1, 1, 8, 0, -1, -1};
    memcpy(gStencil, stencil, sizeof gStencil);
    D3DCAPS9 caps;
    memset(&caps, 0, sizeof caps);
    if (gDevice) gDevice->GetDeviceCaps(&caps);
    for (int s = 0; s < 8; s++) {
        if (gDevice) gDevice->SetTexture(s, nullptr);
        int f = (caps.TextureFilterCaps & D3DPTFILTERCAPS_MINFLINEAR) ? rwFILTERLINEAR : rwFILTERNEAREST;
        SetFilter(s, f);
        gStage[s].addressU = gStage[s].addressV = rwTEXTUREADDRESSWRAP;
        SS(s, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
        SS(s, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);
        gStage[s].border = (int)0xff000000;
        SS(s, D3DSAMP_BORDERCOLOR, 0xff000000);
        gStage[s].anisotropy = 1;
        SS(s, D3DSAMP_MAXANISOTROPY, 1);
        if (s) {
            RwD3D9SetTextureStageState(s, D3DTSS_COLOROP, D3DTOP_DISABLE);
            RwD3D9SetTextureStageState(s, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
        }
    }
    RS(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
    RS(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
    gSrcBlend = rwBLENDSRCALPHA;
    gDestBlend = rwBLENDINVSRCALPHA;
    RS(D3DRS_ALPHAFUNC, D3DCMP_GREATER);
    gAlphaFunc = rwALPHATESTFUNCTIONGREATER;
    gAlphaTestOn = 1;
    RS(D3DRS_ALPHAREF, 0);
    RS(D3DRS_ALPHABLENDENABLE, 0);
    RS(D3DRS_ALPHATESTENABLE, 0);
    RS(D3DRS_LIGHTING, 0);
    gVertexAlpha = gTextureAlpha = 0;
    RS(D3DRS_CULLMODE, D3DCULL_CW);
    gCull = rwCULLMODECULLBACK;
    RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
    RwD3D9SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
    RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    RS(D3DRS_DIFFUSEMATERIALSOURCE, D3DMCS_MATERIAL);
    RS(D3DRS_SPECULARMATERIALSOURCE, D3DMCS_MATERIAL);
    RS(D3DRS_AMBIENTMATERIALSOURCE, D3DMCS_MATERIAL);
    RS(D3DRS_DITHERENABLE, caps.RasterCaps & D3DPRASTERCAPS_DITHER);
    RS(D3DRS_SPECULARENABLE, 0);
    RS(D3DRS_LOCALVIEWER, 0);
    RS(D3DRS_AMBIENT, 0xffffffff);
    RS(D3DRS_NORMALIZENORMALS, 0);
}

// ---- the driver functions the game calls ----

// 0x82e5a0 resets these caches (it is the game's way to get the device: every call resets them)
struct StreamCache { void* vb; unsigned offset, stride; };
static StreamCache gStreams[4] = {{(void*)-1, 0, 0}, {(void*)-1, 0, 0}, {(void*)-1, 0, 0}, {(void*)-1, 0, 0}};
static void* gDeclCache = (void*)-1;      // 0x959d84
static void* gVertexShaderCache = (void*)-1;  // 0x959d88
static void* gPixelShaderCache = (void*)-1;   // 0x959d8c
static void* gIndicesCache = (void*)-1;   // 0x959d90
static void* gRenderTargets[4];           // 0xd23bd0
static void* gDepthStencil;               // 0xd23bcc
static D3DMATRIX* gTransforms[260];       // 0xd237b0: last matrix per D3DTRANSFORMSTATETYPE, from a freelist
static int gWorldIsIdentity;              // 0xd237a8
struct LightSlot { D3DLIGHT9 light; int enabled; };  // 0x6c bytes
static std::vector<LightSlot> gLights;    // 0xd23bc8, count 0xd23bc4
static void (*gRestoreCallback)();        // 0xd23bf0
static int gField_d23784;                 // 0xd23784 (set by 0x82e580, no reader in the port)
static int gInScene;                      // 0xd23794

static const D3DMATRIX kIdentity = {{{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}}};  // 0x8d05a0

// 0x82e5a0: resets the render target, shader, declaration, index and stream caches, frees the transform cache
// and the light array, and returns the device. The game calls it as its device getter.
void* RwD3D9GetCurrentD3DDevice() {
    for (void*& rt : gRenderTargets) rt = nullptr;
    gDepthStencil = nullptr;
    gDeclCache = (void*)-1;
    gVertexShaderCache = gPixelShaderCache = (void*)-1;
    gIndicesCache = (void*)-1;
    for (StreamCache& s : gStreams) s = {(void*)-1, 0, 0};
    gWorldIsIdentity = 0;
    for (D3DMATRIX*& m : gTransforms) { delete m; m = nullptr; }
    gLights.clear();
    return gDevice;
}

// 0x82e580: stores a flag no port code reads
void RwD3D9SetStencilClear(RwUInt32 a) { gField_d23784 = a; }

// 0x82f570: the device caps RW read at open (0xd283c0)
const void* RwD3D9GetCaps() {
    static D3DCAPS9 caps;
    static bool have;
    if (!have && gDevice) { gDevice->GetDeviceCaps(&caps); have = true; }
    return &caps;
}
static DWORD RasterCaps() { return ((const D3DCAPS9*)RwD3D9GetCaps())->RasterCaps; }

// 0x82f670 / 0x82f680: the callback BeginScene runs after it resets a lost device
void _rwD3D9DeviceSetRestoreCallback(rwD3D9DeviceRestoreCallBack cb) { gRestoreCallback = cb; }
rwD3D9DeviceRestoreCallBack _rwD3D9DeviceGetRestoreCallback() { return gRestoreCallback; }

// 0x82e480: does the adapter take a DXT1..DXT5 texture (IDirect3D9::CheckDeviceFormat for each)? The device's
// format table decodes all five (port/posix/d3d/resources.cpp).
RwBool RwD3D9DeviceSupportsDXTTexture() { return 1; }

// 0x82cb50: begins a scene once per frame. The original first resets a lost device (D3DERR_DEVICENOTRESET):
// the port's device is never lost.
int BeginScene_82cb50() {
    if (!gDevice) return 0;
    if (gInScene) return gInScene;
    if (gDevice->BeginScene() < 0) return gInScene;
    gInScene = 1;
    return 1;
}

// 0x82cd30..0x82d2e0: multisampling. The device has no multisampled back buffer: the maximum level is 1
// (0x959d6c's initial value), so a request is clamped to 1 and nothing is reset.
static unsigned gMaxMultisample = 1, gMultisample = 1, gMultisampleQuality = 1;  // 0x959d6c, 0x959d70, 0x959d78
static int gRefreshRate;                                                         // 0x959d7c
RwUInt32 RwD3D9EngineGetMaxMultiSamplingLevels() { return gMaxMultisample; }
void RwD3D9EngineSetMultiSamplingLevels(RwUInt32 a) {
    unsigned level = (unsigned)a > gMaxMultisample ? gMaxMultisample : (unsigned)a;
    gMultisample = level < 2 ? 1 : level;
    gMultisampleQuality = 1;
}
RwBool RwD3D9ChangeMultiSamplingLevels(RwUInt32 i) {
    if (!gDevice || gMultisample == (unsigned)i) return 1;
    RwD3D9EngineSetMultiSamplingLevels(i);
    return 1;
}
// 0x82cdd0: the refresh rate for full screen, matched against the adapter's modes. The window has one mode.
void RwD3D9EngineSetRefreshRate(RwUInt32 refRate) { gRefreshRate = refRate; }
// 0x82ce90: a video mode change resets the device with the new mode's size and format. Video modes are the
// window's (README, phase 5); without a device it changes nothing and returns 1, as the original.
RwBool PortChangeVideoMode(RwInt32 mode);  // rwapi.cpp, with the port's video modes
RwBool RwD3D9ChangeVideoMode(RwInt32 mode) { return gDevice ? PortChangeVideoMode(mode) : 1; }

// 0x82a730: cached SetDepthStencilSurface
void SetDepthStencil_82a730(void* surface) {
    if (gDepthStencil == surface) return;
    gDepthStencil = surface;
    if (gDevice) gDevice->SetDepthStencilSurface((IDirect3DSurface9*)surface);
}

// 0x82a760: cached SetRenderTarget
void SetRenderTarget_82a760(int i, void* surface) {
    if (i < 0 || i > 3 || gRenderTargets[i] == surface) return;
    gRenderTargets[i] = surface;
    if (gDevice) gDevice->SetRenderTarget(i, (IDirect3DSurface9*)surface);
}

// 0x82e6e0: a raster's level 0 (a cube raster's face) as render target i; returns 0 on failure. A librw raster
// has no D3D surface: the device takes one only through its own textures.
RwBool RwD3D9SetRenderTarget(RwUInt32 i, RwRaster* r) {
    if (r) {
        GTA_PORT_TODO("rw: a librw raster as D3D render target (0x82e6e0)");
        return 0;
    }
    SetRenderTarget_82a760(i, nullptr);
    return 1;
}

// 0x82e7c0: cached SetVertexDeclaration (a failure leaves the cache invalid; also invalidates the FVF cache)
void _rwD3D9SetVertexDeclaration(void* decl) {
    if (gDeclCache == decl) return;
    gDeclCache = (void*)-1;
    if (gDevice && gDevice->SetVertexDeclaration((IDirect3DVertexDeclaration9*)decl) >= 0) gDeclCache = decl;
}

// 0x82e800 / 0x82e840: cached SetVertexShader / SetPixelShader
void _rwD3D9SetVertexShader(void* shader) {
    if (gVertexShaderCache == shader) return;
    gVertexShaderCache = (void*)-1;
    if (gDevice && gDevice->SetVertexShader((IDirect3DVertexShader9*)shader) >= 0) gVertexShaderCache = shader;
}
void _rwD3D9SetPixelShader(void* shader) {
    if (gPixelShaderCache == shader) return;
    gPixelShaderCache = (void*)-1;
    if (gDevice && gDevice->SetPixelShader((IDirect3DPixelShader9*)shader) >= 0) gPixelShaderCache = shader;
}

// 0x82e880: cached SetStreamSource
static void SetStream(int i, void* vb, unsigned offset, unsigned stride) {
    StreamCache& c = gStreams[i];
    if (c.vb == vb && c.offset == offset && c.stride == stride) return;
    c = {vb, offset, stride};
    if (gDevice) gDevice->SetStreamSource(i, (IDirect3DVertexBuffer9*)vb, offset, stride);
}

// 0x82e8e0: the two streams of a resource entry header, 16 bytes each {vb, offset, stride, ...}; with
// useOffsets 0 the offset is 0. A stream without a buffer is unset once.
struct StreamDesc { void* vb; unsigned offset, stride, pad; };
void _rwD3D9SetStreams(const RxD3D9VertexStream* streams, RwBool useOffsets) {
    StreamDesc* s = (StreamDesc*)streams;
    for (int i = 0; i < 2; i++) {
        if (s[i].vb) {
            SetStream(i, s[i].vb, useOffsets ? s[i].offset : 0, s[i].stride);
        } else if (gStreams[i].vb) {
            gStreams[i] = {nullptr, 0, 0};
            if (gDevice) gDevice->SetStreamSource(i, nullptr, 0, 0);
        }
    }
}

// 0x82ea10: cached SetIndices
void _rwD3D9SetIndices(void* indices) {
    if (gIndicesCache == indices) return;
    gIndicesCache = indices;
    if (gDevice) gDevice->SetIndices((IDirect3DIndexBuffer9*)indices);
}

// 0x82eb70 / 0x82ebb0: flush the state caches (0x830a50: the port sends states at once), then draw
void _rwD3D9DrawIndexedPrimitive(RwUInt32 type, RwInt32 baseVertex, RwUInt32 minIndex, RwUInt32 numVertices, RwUInt32 startIndex, RwUInt32 primCount) {
    if (gDevice) gDevice->DrawIndexedPrimitive(type, baseVertex, minIndex, numVertices, startIndex, primCount);
}
void _rwD3D9DrawPrimitive(RwUInt32 type, RwUInt32 startVertex, RwUInt32 primCount) {
    if (gDevice) gDevice->DrawPrimitive(type, startVertex, primCount);
}

// 0x82ebe0: cached SetTransform (a null matrix is the identity); remembers whether the world is the identity
RwBool RwD3D9SetTransform(RwUInt32 state, const void* matrix) {
    if (state >= 260) return 0;
    const D3DMATRIX* m = matrix ? (const D3DMATRIX*)matrix : &kIdentity;
    D3DMATRIX*& c = gTransforms[state];
    if (c && memcmp(c, m, sizeof *m) == 0) return 1;
    if (!c) c = new D3DMATRIX;
    *c = *m;
    HRESULT hr = gDevice ? gDevice->SetTransform(state, m) : 0;
    if (state == D3DTS_WORLD) gWorldIsIdentity = matrix ? 0 : 1;
    return hr >= 0;
}

// 0x82ed70: RwD3D9SetTransformWorld. An RwMatrix (rows right, up, at, pos with the flags in the right row's w) as
// a D3D matrix; a null or identity-flagged (rwMATRIXINTERNALIDENTITY) matrix sets the identity.
RwBool RwD3D9SetTransformWorld(const RwMatrix* matrix) {
    const float* m = (const float*)matrix;
    if (!m || (((const uint32_t*)m)[3] & 0x20000)) {
        RwD3D9SetTransform(D3DTS_WORLD, nullptr);
        return 1;
    }
    D3DMATRIX d = {{{m[0], m[1], m[2], 0}, {m[4], m[5], m[6], 0}, {m[8], m[9], m[10], 0}, {m[12], m[13], m[14], 1}}};
    RwD3D9SetTransform(D3DTS_WORLD, &d);
    return 1;
}

// 0x82eeb0: cached SetLight; the array grows to index + 1, new slots disabled. 0x82f100 compares two lights:
// the port compares the bytes (a difference it would ignore only costs a SetLight).
RwBool RwD3D9SetLight(RwInt32 index, const void* light) {
    if (index < 0) return 0;
    if ((size_t)index < gLights.size() && memcmp(&gLights[index].light, light, sizeof(D3DLIGHT9)) == 0) return 1;
    if ((size_t)index >= gLights.size()) gLights.resize(index + 1, LightSlot{});
    memcpy(&gLights[index].light, light, sizeof(D3DLIGHT9));
    if (gDevice) gDevice->SetLight(index, (const D3DLIGHT9*)light);
    return 1;
}

// 0x82f0b0: cached LightEnable, only for lights set before
RwBool RwD3D9EnableLight(RwInt32 index, RwBool enable) {
    if (index < 0 || (size_t)index >= gLights.size()) return 0;
    if (gLights[index].enabled == enable) return 1;
    gLights[index].enabled = enable;
    if (gDevice) gDevice->LightEnable(index, enable);
    return 1;
}

// 0x82f280 / 0x82f460: vertex declarations shared by element list (0xd237a0: {decl, count, elements}). A hit
// adds a reference; the last Release leaves the entry, which a later request fills again.
struct DeclEntry { IDirect3DVertexDeclaration9* decl; std::vector<D3DVERTEXELEMENT9> elems; };
static std::vector<DeclEntry> gDecls;
RwBool RwD3D9CreateVertexDeclaration(const void* elements, void** outDecl) {
    const D3DVERTEXELEMENT9* elems = (const D3DVERTEXELEMENT9*)elements;
    IDirect3DVertexDeclaration9** out = (IDirect3DVertexDeclaration9**)outDecl;
    size_t n = 0;
    while (elems[n].Stream != 0xff) n++;
    n++;  // with D3DDECL_END
    for (DeclEntry& e : gDecls) {
        if (e.elems.size() != n || memcmp(e.elems.data(), elems, n * sizeof *elems) != 0) continue;
        if (e.decl) e.decl->AddRef();
        else if (gDevice) gDevice->CreateVertexDeclaration(elems, &e.decl);
        *out = e.decl;
        return *out != nullptr;
    }
    *out = nullptr;
    if (!gDevice || gDevice->CreateVertexDeclaration(elems, out) < 0) {
        *out = nullptr;
        return 0;
    }
    gDecls.push_back({*out, std::vector<D3DVERTEXELEMENT9>(elems, elems + n)});
    return *out != nullptr;
}
void RwD3D9DeleteVertexDeclaration(void* p) {
    for (DeclEntry& e : gDecls) {
        if (e.decl != p) continue;
        if (e.decl->Release() == 0) e.decl = nullptr;
        return;
    }
}

// 0x829d40 / 0x829ee0: static vertex buffers shared per stride. Each stride has a list of free ranges; a
// request takes the first range large enough, or a new managed buffer of max(128 KB rounded to the stride, size).
struct FreeRange { unsigned offset, size; IDirect3DVertexBuffer9* vb; };
struct StrideEntry { int stride; std::list<FreeRange> free; std::vector<IDirect3DVertexBuffer9*> buffers; };
static std::list<StrideEntry> gStrides;  // 0xd236bc
static const unsigned kDefaultVBSize = 0x20000;  // 0x959d54
static StrideEntry* FindStride(int stride) {
    for (StrideEntry& e : gStrides)
        if (e.stride == stride) return &e;
    return nullptr;
}
RwBool RwD3D9CreateVertexBuffer(RwUInt32 stride, RwUInt32 size, void** outVb, RwUInt32* outOffset) {
    StrideEntry* e = FindStride(stride);
    if (!e) {
        gStrides.push_front(StrideEntry{stride, {}, {}});
        e = &gStrides.front();
    }
    auto it = e->free.begin();
    while (it != e->free.end() && it->size < (unsigned)size) ++it;
    if (it == e->free.end()) {
        unsigned len = (kDefaultVBSize + stride - 1) / stride * stride;
        if ((unsigned)size >= len) len = size;
        IDirect3DVertexBuffer9* vb = nullptr;
        if (!gDevice || gDevice->CreateVertexBuffer(len, D3DUSAGE_WRITEONLY, 0, D3DPOOL_MANAGED, &vb, nullptr) != 0)
            return 0;
        e->buffers.push_back(vb);
        e->free.push_front(FreeRange{0, len, vb});
        it = e->free.begin();
    }
    *outVb = (void*)it->vb;
    *outOffset = it->offset;
    it->offset += size;
    it->size -= size;
    if (it->size == 0) e->free.erase(it);
    return 1;
}
void RwD3D9DestroyVertexBuffer(RwUInt32 stride, RwUInt32 size, void* vb, RwUInt32 offset) {
    StrideEntry* e = FindStride(stride);
    if (!e) return;
    auto adjacent = [&](const FreeRange& r, unsigned off, unsigned len) {
        return r.vb == vb && (r.offset + r.size == off || off + len == r.offset);
    };
    auto it = e->free.begin();
    while (it != e->free.end() && !adjacent(*it, offset, size)) ++it;
    if (it == e->free.end()) {
        e->free.push_front(FreeRange{offset, (unsigned)size, (IDirect3DVertexBuffer9*)vb});
        return;
    }
    if (offset + size == it->offset) it->offset = offset;
    it->size += size;
    // the grown range may now touch another one: that one takes it over
    for (auto o = e->free.begin(); o != e->free.end(); ++o) {
        if (o == it || !adjacent(*o, it->offset, it->size)) continue;
        if (it->offset + it->size == o->offset) o->offset = it->offset;
        o->size += it->size;
        e->free.erase(it);
        return;
    }
}

// 0x82a240 / 0x82a320: dynamic vertex buffers (D3DUSAGE_DYNAMIC | WRITEONLY), a list from 0xd236cc of
// {size, inUse, buffer, owner's pointer, next}. 0x82a240 hands out an unused one of the exact size, else
// recreates the largest unused one at that size, else adds one; 0x82a320 marks one unused.
struct DynamicVB {
    unsigned size;
    int inUse;
    IDirect3DVertexBuffer9* vb;
    IDirect3DVertexBuffer9** owner;
    DynamicVB* next;
};
static DynamicVB* gDynamicVBs;  // 0xd236cc
RwBool RwD3D9DynamicVertexBufferCreate(RwUInt32 size, void** vertexBuffer) {
    IDirect3DVertexBuffer9** out = (IDirect3DVertexBuffer9**)vertexBuffer;
    DynamicVB* reuse = nullptr;
    for (DynamicVB* e = gDynamicVBs; e; e = e->next) {
        if (e->inUse) continue;
        if (e->size == size) {
            e->inUse = 1;
            *out = e->vb;
            e->owner = out;
            return 1;
        }
        if (!reuse || reuse->size < e->size) reuse = e;
    }
    if (reuse) {
        reuse->vb->Release();
        reuse->vb = nullptr;
    } else {
        reuse = new DynamicVB();
        reuse->next = gDynamicVBs;
        gDynamicVBs = reuse;
    }
    // system memory without hardware T&L (0xd283dc: DevCaps)
    D3DPOOL pool = (((const D3DCAPS9*)RwD3D9GetCaps())->DevCaps & D3DDEVCAPS_HWTRANSFORMANDLIGHT) ? D3DPOOL_DEFAULT : D3DPOOL_SYSTEMMEM;
    if (!gDevice || gDevice->CreateVertexBuffer(size, D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY, 0, pool, out, nullptr) != D3D_OK)
        return 0;
    reuse->size = size;
    reuse->inUse = 1;
    reuse->owner = out;
    reuse->vb = *out;
    return 1;
}
void RwD3D9DynamicVertexBufferDestroy(void* vb) {
    for (DynamicVB* e = gDynamicVBs; e; e = e->next) {
        if (e->vb == vb) {
            e->inUse = 0;
            e->owner = nullptr;
            return;
        }
    }
}

// 0x830b20 / 0x830b70: RW's D3D render-state cache (the device keeps it, see the top of the file)
void RwD3D9SetRenderState(RwUInt32 state, RwUInt32 value) { RS(state, value); }
void RwD3D9GetRenderState(RwUInt32 state, void* value) {
    DWORD v = 0;
    if (gDevice) gDevice->GetRenderState(state, &v);
    *(DWORD*)value = v;
}

// 0x830b90: RW's texture-stage-state cache
void RwD3D9SetTextureStageState(RwUInt32 stage, RwUInt32 type, RwUInt32 value) {
    if (gDevice) gDevice->SetTextureStageState(stage, type, value);
}

// 0x830c80: cached SetMaterial; it also invalidates 0x830d20's cache
static D3DMATERIAL9 gMaterialCache;  // 0xd24638
static int gSurfFlagsCache;          // 0xd26134
RwBool RwD3D9SetMaterial(const void* material) {
    if (memcmp(&gMaterialCache, material, sizeof gMaterialCache) == 0) return 1;
    memcpy(&gMaterialCache, material, sizeof gMaterialCache);
    gSurfFlagsCache = 0;
    if (gDevice) gDevice->SetMaterial(&gMaterialCache);
    return 1;
}

// 0x830d20: the D3D material and lighting states for an RW material: surface properties {ambient, specular,
// diffuse}, colour (RwRGBA) and geometry flags (rpGEOMETRYPRELIT 0x8, rpGEOMETRYMODULATEMATERIALCOLOR 0x40).
// Cached on all inputs and the ambient light colour.
static float gSurfAmbient = -1, gSurfDiffuse = -1, gAmbCache[3] = {-1, -1, -1};  // 0xd26140, 0xd2613c, 0xd26118
static unsigned gSurfColor;                                                       // 0xd26138
static D3DMATERIAL9 gMaterial;                                                    // 0x959e78
RwBool RwD3D9SetSurfaceProperties(const RwSurfaceProperties* surfaceProps, const RwRGBA* colour, RwUInt32 flags) {
    const float* sp = (const float*)surfaceProps;
    const unsigned char* c = (const unsigned char*)colour;
    unsigned col;
    memcpy(&col, c, 4);
    flags &= 0x48;
    if (gSurfDiffuse == sp[2] && gSurfAmbient == sp[0] && gSurfColor == col && gSurfFlagsCache == flags &&
        memcmp(gAmbCache, gAmbient_959d58, sizeof gAmbCache) == 0)
        return 1;
    gSurfDiffuse = sp[2];
    gSurfAmbient = sp[0];
    gSurfColor = col;
    memcpy(gAmbCache, gAmbient_959d58, sizeof gAmbCache);
    gSurfFlagsCache = flags;
    const float k = 1.0f / 255.0f;  // 0x8c0a08
    if ((flags & 0x40) && col != 0xffffffff) {
        float d = sp[2] * k, a = sp[0] * k;
        gMaterial.Diffuse = {c[0] * d, c[1] * d, c[2] * d, c[3] * k};
        if (flags & 0x8) {  // prelit: the vertex colour times the material colour is the ambient term
            RS(D3DRS_AMBIENT, (DWORD)c[3] << 24 | (DWORD)c[0] << 16 | (DWORD)c[1] << 8 | c[2]);
            RS(D3DRS_COLORVERTEX, 1);
            RS(D3DRS_AMBIENTMATERIALSOURCE, D3DMCS_COLOR1);
            RS(D3DRS_EMISSIVEMATERIALSOURCE, D3DMCS_MATERIAL);
            gMaterial.Ambient.r = gMaterial.Ambient.g = gMaterial.Ambient.b = 0;
            gMaterial.Emissive.r = c[0] * gAmbient_959d58[0] * a;
            gMaterial.Emissive.g = c[1] * gAmbient_959d58[1] * a;
            gMaterial.Emissive.b = c[2] * gAmbient_959d58[2] * a;
        } else {
            RS(D3DRS_AMBIENT, 0xffffffff);
            RS(D3DRS_COLORVERTEX, 0);
            RS(D3DRS_AMBIENTMATERIALSOURCE, D3DMCS_MATERIAL);
            RS(D3DRS_EMISSIVEMATERIALSOURCE, D3DMCS_MATERIAL);
            gMaterial.Ambient.r = c[0] * gAmbient_959d58[0] * a;
            gMaterial.Ambient.g = c[1] * gAmbient_959d58[1] * a;
            gMaterial.Ambient.b = c[2] * gAmbient_959d58[2] * a;
            gMaterial.Emissive.r = gMaterial.Emissive.g = gMaterial.Emissive.b = 0;
        }
    } else {
        gMaterial.Diffuse = {sp[2], sp[2], sp[2], 1.0f};
        RS(D3DRS_AMBIENT, 0xffffffff);
        RS(D3DRS_AMBIENTMATERIALSOURCE, D3DMCS_MATERIAL);
        if (flags & 0x8) {  // prelit: the vertex colour is the emissive term
            RS(D3DRS_COLORVERTEX, 1);
            RS(D3DRS_EMISSIVEMATERIALSOURCE, D3DMCS_COLOR1);
        } else {
            RS(D3DRS_COLORVERTEX, 0);
            RS(D3DRS_EMISSIVEMATERIALSOURCE, D3DMCS_MATERIAL);
            gMaterial.Emissive.r = gMaterial.Emissive.g = gMaterial.Emissive.b = 0;
        }
        if (sp[0] != 1.0f) {
            gMaterial.Ambient.r = gAmbient_959d58[0] * sp[0];
            gMaterial.Ambient.g = gAmbient_959d58[1] * sp[0];
            gMaterial.Ambient.b = gAmbient_959d58[2] * sp[0];
        } else {
            gMaterial.Ambient.r = gAmbient_959d58[0];
            gMaterial.Ambient.g = gAmbient_959d58[1];
            gMaterial.Ambient.b = gAmbient_959d58[2];
        }
    }
    gMaterialCache = gMaterial;
    if (!gDevice) return 1;
    return gDevice->SetMaterial(&gMaterial) >= 0;
}

// 0x832060 / 0x832c70 / 0x832480 / 0x8324d0: RW's render-state Get/Set and its blend helpers (misnamed in src:
// the state numbers are RW's, src/render/RasterTracking.cpp:520)
void GetSamplerState_832060(int state, void* v) { RwRenderStateGet(state, v); }
void SetSamplerState_832c70(int state, int v) { RwRenderStateSet(state, v); }
void SetSrcBlend_832480(int v) { RwRenderStateSet(rwRENDERSTATESRCBLEND, v); }
void SetDestBlend_8324d0(int v) { RwRenderStateSet(rwRENDERSTATEDESTBLEND, v); }

// 0x832520: RwD3D9SetTexture. A raster with alpha on stage 0 turns blending on (see SetTextureAlpha); the
// stage's raster is cached. The port binds the librw raster's GL texture; librw expands palettes, so there is
// no SetCurrentTexturePalette.
int RwD3D9SetTexture_832520(void* raster, unsigned stage) {
    if (stage >= 8) return 0;
    rw::Raster* r = (rw::Raster*)raster;
    if (stage == 0) {
        bool alpha = false;
#ifdef RW_GL3
        using namespace rw::gl3;
        if (r) alpha = GETGL3RASTEREXT(r)->hasAlpha;
#endif
        SetTextureAlpha(alpha);
    }
    if (gStage[stage].raster == raster) return 1;
    gStage[stage].raster = raster;
#ifdef RW_GL3
    if (gDevice) ((port::d3d::Device*)gDevice)->SetRasterTexture(stage, r);
#else
    (void)r;
#endif
    return 1;
}

// 0x8326a0
void* RwD3D9GetStoredTexture_8326a0(unsigned stage) { return stage < 8 ? gStage[stage].raster : nullptr; }

// 0x8326c0: a texture's addressing and filter on a stage's samplers, then its raster. The anisotropy plugin
// (0xd26128) is not registered on the port.
RwBool RwD3D9SetTexture(RwTexture* tex, RwUInt32 stage) {
    if (stage >= 8) return 0;
    if (!tex) {
        if (stage == 0) SetTextureAlpha(0);
        if (gStage[stage].raster) {
            gStage[stage].raster = nullptr;
            if (gDevice) gDevice->SetTexture(stage, nullptr);
        }
        return 1;
    }
    rw::Texture* t = tex;
    int u = t->getAddressU(), v = t->getAddressV(), f = t->getFilter();
    if (gStage[stage].addressU != u) { gStage[stage].addressU = u; SS(stage, D3DSAMP_ADDRESSU, u); }
    if (gStage[stage].addressV != v) { gStage[stage].addressV = v; SS(stage, D3DSAMP_ADDRESSV, v); }
    // 0x832765: the anisotropy plugin's byte; above 1 the filter becomes anisotropic (7)
    int an = PortTextureMaxAnisotropy(tex);
    if (an >= 0) {
        if (gStage[stage].anisotropy != an) {
            gStage[stage].anisotropy = an;
            SS(stage, D3DSAMP_MAXANISOTROPY, (DWORD)an);
        }
        if (an > 1) f = 7;
    }
    if (gStage[stage].filter != f) SetFilter(stage, f);
    RwD3D9SetTexture_832520(t->raster, stage);
    return 1;
}

// 0x830350: RW's Im2D primitive (rwD3D9Im2DRenderPrimitive): copies the RwIm2DVertex (28 bytes) into a dynamic
// vertex buffer, moved by the camera frame buffer's offset in its parent, and draws it with the Im2D states
// (0x830060).
static IDirect3DVertexBuffer9* gIm2DVB;  // 0xd23c28
static unsigned gIm2DBase;               // 0xd23c24
static IDirect3DVertexDeclaration9* gIm2DDecl;  // 0xd23c34
static const unsigned kIm2DMaxVerts = 0x2492;
void DrawPrimitiveUP_830350(int type, void* verts, int count) {
    if (!gDevice || count <= 0) return;
    static const DWORD kPrim[6] = {0, D3DPT_LINELIST, D3DPT_LINESTRIP, D3DPT_TRIANGLELIST, D3DPT_TRIANGLESTRIP,
                                   D3DPT_TRIANGLEFAN};  // 0x8d0688
    int prims;
    switch (type) {
    case rwPRIMTYPELINELIST: prims = count / 2; break;
    case rwPRIMTYPEPOLYLINE: prims = count - 1; break;
    case rwPRIMTYPETRILIST: prims = count / 3; break;
    case rwPRIMTYPETRISTRIP:
    case rwPRIMTYPETRIFAN: prims = count - 2; break;
    default: prims = 0; type = 0; break;
    }
    if (!gIm2DVB && gDevice->CreateVertexBuffer(kIm2DMaxVerts * 28, D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY, 0,
                                                D3DPOOL_DEFAULT, &gIm2DVB, nullptr) < 0)
        return;
    void* dst = nullptr;
    if (gIm2DBase + count > kIm2DMaxVerts) {
        gIm2DBase = 0;
        gIm2DVB->Lock(0, count * 28, &dst, D3DLOCK_DISCARD | D3DLOCK_NOSYSLOCK);
    } else {
        gIm2DVB->Lock(gIm2DBase * 28, count * 28, &dst, D3DLOCK_NOOVERWRITE | D3DLOCK_NOSYSLOCK);
    }
    if (!dst) return;
    rw::Camera* cam = rw::engine ? rw::engine->currentCamera : nullptr;
    rw::Raster* fb = cam ? cam->frameBuffer : nullptr;  // without a camera the original asks 0x82f6b0
    int ox = fb ? fb->offsetX : 0, oy = fb ? fb->offsetY : 0;
    memcpy(dst, verts, count * 28);
    if (ox || oy) {
        for (int i = 0; i < count; i++) {
            float* p = (float*)((char*)dst + i * 28);
            p[0] += (float)ox;
            p[1] += (float)oy;
        }
    }
    gIm2DVB->Unlock();
    // 0x830060: the Im2D states
    if (!gIm2DDecl) {
        static const D3DVERTEXELEMENT9 elems[] = {
            {0, 0, D3DDECLTYPE_FLOAT4, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITIONT, 0},
            {0, 16, D3DDECLTYPE_D3DCOLOR, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_COLOR, 0},
            {0, 20, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
            {0xff, 0, D3DDECLTYPE_UNUSED, 0, 0, 0}};
        gDevice->CreateVertexDeclaration(elems, &gIm2DDecl);
    }
    _rwD3D9SetVertexDeclaration(gIm2DDecl);
    _rwD3D9SetVertexShader(0);
    _rwD3D9SetPixelShader(0);
    RS(D3DRS_CLIPPING, 0);
    RS(D3DRS_LIGHTING, 0);
    if (!RwD3D9GetStoredTexture_8326a0(0)) {
        RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
        RwD3D9SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
        RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    } else {
        RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
        RwD3D9SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        RwD3D9SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
        RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    }
    SetStream(0, gIm2DVB, 0, 28);
    gDevice->DrawPrimitive(kPrim[type], gIm2DBase, prims);
    gIm2DBase += count;
}

// 0x82f870: RwRasterDestroy (removes the raster's plugin data, then frees it)
RwBool RwRasterDestroy(RwRaster* r) {
    ((rw::Raster*)(void*)r)->destroy();
    return 1;
}

// 0x82f900: RwRasterRegisterPlugin (0x83ccd0 with the raster plugin registry 0x959e58)
RwInt32 RwRasterRegisterPlugin(RwInt32 size, RwUInt32 id, RwPluginObjectConstructor ctor, RwPluginObjectDestructor dtor, RwPluginObjectCopy copy) {
    return rw::Raster::registerPlugin(size, id, (rw::Constructor)ctor, (rw::Destructor)dtor,
                                      (rw::CopyConstructor)copy);
}

// 0x822b80: RwCameraShowRaster(camera, device, flags): calls 0x82f9f0 (RwRasterShowRaster) with the camera's
// frame buffer (+0x60), the window and the flags, returns the camera or NULL. Declared in platform/Win32Platform.cpp.
// The scene BeginScene_82cb50 began ends here (RW's driver ends it before it presents).
#ifdef RW_GL3
// Port: GTA_SHOT=s1,s2,... writes the frame presented s seconds after the first present to
// $GTA_SHOT_DIR/shot_<s>.png (default: the working folder), to see a run without the screen.
static void PortFrameShot() {
    static std::vector<int> times;
    static size_t next;
    static Uint64 t0;
    if (!t0) {
        t0 = SDL_GetTicks();
        if (const char* e = getenv("GTA_SHOT"))
            for (const char* p = e; *p;) {
                times.push_back(atoi(p));
                while (*p && *p != ',') p++;
                if (*p) p++;
            }
    }
    if (next >= times.size() || SDL_GetTicks() - t0 < (Uint64)times[next] * 1000) return;
    int t = times[next++];
    SDL_Window* win = SDL_GL_GetCurrentWindow();
    int w = 0, h = 0;
    if (!win || !SDL_GetWindowSizeInPixels(win, &w, &h) || w <= 0 || h <= 0) return;
    GLint readFb = 0;
    glGetIntegerv(GL_READ_FRAMEBUFFER_BINDING, &readFb);
    glBindFramebuffer(GL_READ_FRAMEBUFFER, 0);
    std::vector<unsigned char> px((size_t)w * h * 3);
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    glReadPixels(0, 0, w, h, GL_RGB, GL_UNSIGNED_BYTE, px.data());
    glBindFramebuffer(GL_READ_FRAMEBUFFER, readFb);
    rw::Image* img = rw::Image::create(w, h, 24);
    img->allocate();
    for (int y = 0; y < h; y++) memcpy(img->pixels + y * img->stride, px.data() + (size_t)(h - 1 - y) * w * 3, (size_t)w * 3);
    const char* dir = getenv("GTA_SHOT_DIR");
    char path[1024];
    snprintf(path, sizeof path, "%s/shot_%d.png", dir ? dir : ".", t);
    rw::writePNG(img, path);
    img->destroy();
    fprintf(stderr, "[port] SHOT %s (%dx%d)\n", path, w, h);
}
#endif

RwCamera* RwCameraShowRaster(RwCamera* cam, void* wnd, RwUInt32 vsync) {
    (void)wnd;  // librw presents to the window it was opened on
    if (gInScene && gDevice) gDevice->EndScene();
    gInScene = 0;
#ifdef RW_GL3
    PortFrameShot();
    // Port: GTA_FPSLOG=1 prints the presented frame rate every 5 s.
    static int fpsLog = getenv("GTA_FPSLOG") ? 1 : 0;
    if (fpsLog) {
        static Uint64 tStart;
        static int n;
        Uint64 now = SDL_GetTicksNS();
        if (!tStart) tStart = now;
        n++;
        if (now - tStart >= 5000000000ull) {
            fprintf(stderr, "[port] fps %.1f\n", n * 1e9 / (double)(now - tStart));
            tStart = now;
            n = 0;
        }
    }
#endif
    // Port: GTA_NOVSYNC=1 presents without waiting (with the screen locked or the window hidden, SDL's swap waits a
    // timeout for a vsync that does not come, every frame)
    static const bool noVsync = getenv("GTA_NOVSYNC") && *getenv("GTA_NOVSYNC") == '1';
    if (noVsync) vsync = 0;
    ((rw::Camera*)cam)->showRaster(vsync ? rw::Raster::FLIPWAITVSYNCH : 0);  // rwRASTERFLIPWAITVSYNC = 1 = librw's
    return cam;
}

// ---- the D3D9 driver's raster helpers that the game's raster code (src/render/RasterTracking.cpp) calls ----

// 0x8335c0: a raster's size for its type and format (D3DCAPS9): at most MaxTextureWidth x MaxTextureHeight; a
// power of two each when the device needs one (a texture without mip levels can keep its size under
// NONPOW2CONDITIONAL); square (the smaller side) when the device needs that.
static int FloorPow2(int v) {
    int n = -1;
    while (v) { n++; v >>= 1; }
    return (int)(1u << (n & 31));  // sic: 0 becomes 1 << 31, as the x86 shift by -1
}
void Func_8335c0(int* width, int* height, unsigned typeAndFormat) {
    const D3DCAPS9* caps = (const D3DCAPS9*)RwD3D9GetCaps();
    if (*width > (int)caps->MaxTextureWidth) *width = (int)caps->MaxTextureWidth;
    if (*height > (int)caps->MaxTextureHeight) *height = (int)caps->MaxTextureHeight;
    DWORD tc = caps->TextureCaps;
    bool pow2;
    if ((typeAndFormat & 7) && (typeAndFormat & 0x8000))  // a raster of a texture type with mip levels
        pow2 = (tc & D3DPTEXTURECAPS_POW2) != 0;
    else
        pow2 = (tc & D3DPTEXTURECAPS_POW2) && !(tc & D3DPTEXTURECAPS_NONPOW2CONDITIONAL);
    if (pow2) {
        *width = FloorPow2(*width);
        *height = FloorPow2(*height);
    }
    if (tc & D3DPTEXTURECAPS_SQUAREONLY) {
        if (*width < *height) *height = *width;
        else *width = *height;
    }
}

// 0x833670: RGBA (4 bytes) to a pixel of the raster format (format & 0xf00; 0 is 8888). 0 for a format
// without colour channels (RW sets an error).
int PortRGBAToPixel(void* out, const void* rgba, unsigned format) {
    const unsigned char* c = (const unsigned char*)rgba;
    unsigned r = c[0], g = c[1], b = c[2], a = c[3], p;
    switch (format & 0xf00) {
    case 0x000:
    case 0x500: p = a << 24 | r << 16 | g << 8 | b; break;                                    // 8888
    case 0x100: p = ((a & 0x80) << 8) | (r & 0xf8) << 7 | (g & 0xf8) << 2 | b >> 3; break;    // 1555
    case 0x200: p = (r & 0xf8) << 8 | (g & 0xfc) << 3 | b >> 3; break;                        // 565
    case 0x300: p = (a & 0xf0) << 8 | (r & 0xf0) << 4 | (g & 0xf0) | b >> 4; break;           // 4444
    case 0x400: p = (unsigned)((int)(r * 30 + g * 59 + b * 11) / 100) * a / 255; break;       // LUM8 times alpha
    case 0x600: p = 0xffu << 24 | r << 16 | g << 8 | b; break;                                // 888
    case 0xa00: p = (r & 0xf8) << 7 | (g & 0xf8) << 2 | b >> 3; break;                        // 555
    default: return 0;
    }
    memcpy(out, &p, 4);
    return 1;
}
// src's name for 0x833670 (it says "to RGBA"; the function makes a pixel from RGBA)
void ConvertColourToRGBA_833670(void* out, void* in, unsigned format) { PortRGBAToPixel(out, in, format); }

// 0x8338c0: a pixel of the raster format to RGBA (4 bytes). A palette format (0x2000) copies the 4 bytes.
void ConvertColourFromRGBA_8338c0(void* out, void* in, unsigned format) {
    unsigned char* o = (unsigned char*)out;
    unsigned p;
    memcpy(&p, in, 4);
    if (format & 0x2000) {
        memcpy(out, &p, 4);
        return;
    }
    switch (format & 0xf00) {
    case 0x100: o[3] = (p & 0x8000) ? 0xff : 0; o[0] = (p >> 7) & 0xf8; o[1] = (p >> 2) & 0xf8; o[2] = (unsigned char)(p << 3); break;
    case 0x200: o[3] = 0xff; o[0] = (p >> 8) & 0xf8; o[1] = (p >> 3) & 0xfc; o[2] = (unsigned char)(p << 3); break;
    case 0x300:
        o[3] = (p & 0xf000) == 0xf000 ? 0xff : (p >> 8) & 0xf0;
        o[0] = (p >> 4) & 0xf0; o[1] = p & 0xf0; o[2] = (unsigned char)(p << 4);
        break;
    case 0x400: o[3] = 0xff; o[0] = o[1] = o[2] = (unsigned char)p; break;
    case 0x500: o[3] = (unsigned char)(p >> 24); o[0] = (unsigned char)(p >> 16); o[1] = (unsigned char)(p >> 8); o[2] = (unsigned char)p; break;
    case 0x600: o[3] = 0xff; o[0] = (unsigned char)(p >> 16); o[1] = (unsigned char)(p >> 8); o[2] = (unsigned char)p; break;
    case 0xa00: o[3] = 0xff; o[0] = (p >> 7) & 0xf8; o[1] = (p >> 2) & 0xf8; o[2] = (unsigned char)(p << 3); break;
    default: break;  // RW sets an error and returns 0
    }
}

// 0x833ac0, 0x834a30: the driver's image-from-raster and raster-from-image standard functions. librw's rasters
// do both in RwImageSetFromRaster and RwRasterSetFromImage. The int is the standard function's unused argument.
void RwImageSetFromRaster_4d7(void* image, RwRaster* r, int) { RwImageSetFromRaster((RwImage*)image, r); }
void RwRasterSetFromImage_4d7(RwRaster* r, void* image, int) { RwRasterSetFromImage(r, (RwImage*)image); }

// 0x7814a0: one more reference to the geometry (RW's 16-bit refCount at +0xe; librw's refCount)
void Func_7814a0_5bd(void* geom) { ((rw::Geometry*)geom)->refCount++; }

// Port only: after Device::Reset (a window size change) the device holds D3D's defaults again (no lights, a zero
// material, identity transforms, the emissive source = the material, ...), but the caches above still hold what was
// sent before, so an unchanged value is never sent again. Inside an interior the ambient colour and the lights do not
// change from frame to frame: every prelit mesh hit the surface-property cache and drew black. Every cache misses
// once after this.
void PortD3D9ResetCaches() {
    RwD3D9GetCurrentD3DDevice();  // render targets, shaders, declaration, indices, streams, transforms, lights
    memset(&gMaterialCache, 0xff, sizeof gMaterialCache);  // no material the game sends has these bytes
    gSurfFlagsCache = -1;
    gSurfAmbient = gSurfDiffuse = -1;
    gAmbCache[0] = gAmbCache[1] = gAmbCache[2] = -1;
}

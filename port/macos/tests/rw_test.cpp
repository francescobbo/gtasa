// Test of the port's RenderWare (port/macos/rw/) through the game's own declarations (include/rw_api.h, the RW
// types, the window calls), as the game will drive it. Run from the game folder:
//   ninja -C build/macos/cmake gta_rw_test && (cd ~/Projects/gta-sa && <build>/gta_rw_test)
// NULL backend: API checks. GL3 backend (-DGTA_LIBRW_GL3=ON): also opens the window, draws wheels.DFF with
// wheels.txd for a few frames and writes the last one to rw_test.png (or the path given as argument 1).
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <windows.h>
#include "rw_api.h"
#include "RpAtomic.h"
#include "RpGeometry.h"
#include "RwRaster.h"
#include "RwStream.h"
#include "IKBone.h"

// what the game's units define and this test stands in for
RwGlobals* gRwEngineInstance;                                // src/unit_7296c0.cpp
void* RwMalloc(size_t size, int) { return malloc(size); }   // src/MemoryMgr.cpp
void* RwMallocAlign(int size, int, int) { return malloc(size); }

// the start-up the game's RsRwInitialize does (port/macos/rw/rwapi.cpp)
struct RwEngineOpenParams {
    void* displayID;
};
RwBool RwEngineInit(const RwMemoryFunctions*, RwUInt32, RwUInt32);
RwBool RwEngineOpen(RwEngineOpenParams*);
RwBool RwEngineStart();
RwBool RpWorldPluginAttach();
RwBool RpSkinPluginAttach();
RwBool RpHAnimPluginAttach();
RwBool RpMatFXPluginAttach();
RwBool RpUVAnimPluginAttach();
int Func_822b80(void* cam, HWND wnd, int vsync);  // 0x822b80 RwCameraShowRaster, as platform/unit_778f60.cpp declares it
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

static void ApiChecks(RpClump* clump) {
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

#ifdef RW_GL3
// The model drawn the way the game draws: a camera with a frame buffer and Z buffer, begin/clear/render/end/show.
static void Render(RpClump* clump, HWND wnd, const char* shot) {
    RECT rc;
    GetClientRect(wnd, &rc);
    RwCamera* cam = RwCameraCreate();
    RwFrame* cf = RwFrameCreate();
    RwObjectSetFrame(cam, cf);
    ((rw::Camera*)cam)->frameBuffer = (rw::Raster*)RwRasterCreate(rc.right, rc.bottom, 0, 2);  // rwRASTERTYPECAMERA
    ((rw::Camera*)cam)->zBuffer = (rw::Raster*)RwRasterCreate(rc.right, rc.bottom, 0, 1);      // rwRASTERTYPEZBUFFER
    RwCameraSetNearClipPlane(cam, 0.05f);
    RwCameraSetFarClipPlane(cam, 100.0f);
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
    RwObjectSetFrame(dir, lf);
    world->addLight((rw::Light*)dir);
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
    cm.right = {0, 1, 0};
    cm.pos = {dist, (ymin + ymax) / 2, zc + dist * 0.25f};
    RwMatrixUpdate(&cm);
    RwFrameUpdateObjects(cf);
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
        RwCameraEndUpdate(cam);
        if (frame == 119 && shot) {  // the back buffer before it is shown: RGB, bottom row first
            RwRaster* fb = (RwRaster*)((rw::Camera*)cam)->frameBuffer;
            RwUInt8* px = RwRasterLock(fb, 0, 2);  // rwRASTERLOCKREAD
            int w = fb->width, h = fb->height;
            rw::Image* img = rw::Image::create(w, h, 24);
            img->allocate();
            for (int y = 0; y < h; y++) memcpy(img->pixels + y * img->stride, px + (h - 1 - y) * fb->stride, (size_t)w * 3);
            RwRasterUnlock(fb);
            rw::writePNG(img, shot);
            img->destroy();
            printf("wrote %s (%dx%d)\n", shot, w, h);
        }
        CHECK(Func_822b80(cam, wnd, 1));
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
    RwEngineOpenParams p = {wnd};
    CHECK(RwEngineOpen(&p) && RwEngineStart());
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
    RpClump* clump = LoadClump("models\\generic\\wheels.DFF");
    CHECK(clump);
    if (clump) ApiChecks(clump);
#ifdef RW_GL3
    if (clump) Render(clump, wnd, argc > 1 ? argv[1] : "rw_test.png");
#else
    (void)argc;
    (void)argv;
#endif
    printf("rw_test: %d failures\n", bad);
    return bad != 0;
}

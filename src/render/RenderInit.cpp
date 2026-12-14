// Boundary: unproven: objmap low; RenderWare start-up and cleared frame (BeginClearedFrame, AttachPlugins, the RwCamera helpers) at 0x54d8f0-0x54dcd0
#include "Common.h"
#include "ShadowLights.h"
#include "ColourSet_577.h"
#include "RwFileFunctions.h"
#include "CColFileHeader.h"
#include "ColPoint.h"
#include "Maths.h"
#include "Rect.h"
#include "Pickups.h"
#include "Darkel.h"
#include "TheScriptsData.h"
#include "Sprite2d.h"
#include "DataGlobals.h"
#include "RdataConsts.h"
#include "AudioZones.h"
#include "RealTimeShadowManager.h"
#include "App.h"
#include "Text.h"
#include "Pad.h"
#include "AudioEngine.h"
#include "TaskManager.h"
#include "PedIntelligence.h"
#include "AudioEngine.h"
#include "Camera.h"
#include "Ped.h"
#include "Physical.h"
#include "Vehicle.h"
#include "PlayerPed.h"
#include "Automobile.h"
#include <new>
#include "Task.h"
#include "RGBA.h"
#include "PathFind.h"
#include "FxManager.h"
#include "BreakManager.h"
#include "InteriorMgr.h"
#include "ProcObjMan.h"
#include "WaterCreatureManager.h"
#include "Object.h"
#include "ColModel.h"
#include "ColData.h"
#include "Vector2D.h"
#include "Fire.h"
#include "VehicleModelInfo.h"
#include "EntryInfoNode.h"
#include "EntryInfoList.h"
#include "FireMgr.h"
#include "Vector.h"
#include "World.h"
#include "Fx.h"
#include "RpAtomic.h"
#include "ColData.h"
#include "DamageMgr.h"
#include "PedIntelligence.h"
#include "TaskManager.h"
#include "Pad.h"
#include "Cam.h"
#include "PtrVec.h"
#include "LoadMonitor.h"
#include <math.h>
#include <string.h>
#include <direct.h>
#include <stdio.h>
#include <ctype.h>
#include <windows.h>
#include <d3d9.h>
#include <dinput.h>
#include "RwGlobals.h"
#include "BaseModelInfo.h"
#include "StaticObjects.h"
#include "RwCamera.h"
#include "Timer.h"
#include "Zone.h"
#include "TimeInfo.h"
#include "IkMgr.h"
#include "MenuMgr.h"
#include "InterestingEvents.h"
#include "Im3DVertex.h"
#include "DataGlobalsC.h"
#include "OnscreenTimer.h"
#include "AEAudioGameState.h"
#include "List.h"
#include "Pools.h"
#include "PlayerInfo.h"
#include "PsGlobal.h"
#include "KeyboardState.h"
#include "MouseState.h"
#include "FileObjectInstance.h"
#include "ColPool.h"
#include "ControllerState.h"
#include "ControllerConfig.h"
#include "IKBone.h"
#include <vector>
#include "PtrListDouble.h"
#include "ControllerCameraDrafts.h"
#include "rw_api.h"
#include "TextFunctions.h"
#include "RwHelpers.h"
char gClearColours[8]; // 0xbfff40 the clear colour, then a second colour at +4
bool gGammaSaved; // 0xd1dc29
D3DGAMMARAMP gSavedGamma; // 0xd19028
float gDraft_93fd5c = 2.0f; // 0x93fd5c
float gDraft_93fd58 = 5.9604645e-8f; // 0x93fd58
float gDraft_bfff24; // 0xbfff24
class CEntity;
class CPed;
extern float gLODDistance;                                   // 0xccef24
void Func_54b8e0();                                      // 0x54b8e0
void RsRwTerminate();              // 0x637440
void Sprite2dInitPerFrame();                                           // 0x756aa0
void Func_541b70();                                                    // 0x541b70
void Func_761290();                                                    // 0x761290
void ShowFrame(RwCamera* cam);                                           // 0x637290
void Func_757730(float* rect, void* c0, void* c1, void* c2, void* c3); // 0x757730: draw a filled rect
extern int gScreenH;                                                   // 0xca3db4
void RenderSky();                                   // 0x72bc60
void Func_569a80();                                 // 0x569a80
void RenderCoronaReflections();                     // 0x730110
void Func_569b30();                                 // 0x569b30
void RenderWater();                                 // 0x728ae0
void UpdateStaticShadows();                         // 0x7476d0
void RenderStaticShadows();                         // 0x747b60
void RenderStoredShadows();                         // 0x74a120
void RenderBirds();            // 0x72ab60
void RenderSkidmarks();        // 0x74c9f0
void Func_56cdc0();            // 0x56cdc0
void Func_73a930();            // 0x73a930
void Func_7342d0();            // 0x7342d0
void Func_75bf50();            // 0x75bf50
void Func_6f8f40();            // 0x6f8f40
void Func_6fc590();            // 0x6fc590
void Func_499910();            // 0x499910
void Func_6f8ff0();            // 0x6f8ff0
void RenderWeaponEffects();    // 0x776040
void Func_7531a0();            // 0x7531a0
void Func_45e5a0();            // 0x45e5a0
void RenderFogEffect_73f370(); // 0x73f370
extern int gScreenH;                         // 0xca3db4
void FontRender();                        // 0x737b80
bool Func_54db10(unsigned short r, unsigned short g, unsigned short b, unsigned short r2, unsigned short g2, unsigned short b2, short a); // 0x54db10 begin the frame
extern char gCutsceneRunning;               // 0xbd6f3d
extern float gTimeStep; // 0xc0fd50
extern float gTimeStep;        // 0xc0fd50
extern char gCutsceneRunning;            // 0xbd6f3d
extern int gScreenH;             // 0xca3db4
extern float gLODDistance;           // 0xccef24
extern char gRenderingMirror;            // 0xce9504
RwImage* RsGrabScreen(RwCamera* camera);     // 0x637980
float Func_755250();                       // 0x755250
void RenderPlaneTrails();           // 0x734590
void Func_734b80();                 // 0x734b80 (the plane trails pass: calls RenderPlaneTrails)


int AttachPlugins();                                      // 0x54dbf0
void Terminate3D();                                       // 0x54dc90
struct RwRect;
void CameraSize(RwCamera* cam, RwRect* rect, float viewWindow, float aspect); // 0x763d50



float gFov = 45.0f; // 0x94cc04 , an angle in degrees (times pi/360, then tan)
// name: Android Terminate3D (ShutdownRenderWare + RsRwTerminate)
// 0x54dc90
void Terminate3D() {
    Func_54b8e0();
    if (gGammaSaved) {
        IDirect3DDevice9* device = (IDirect3DDevice9*)RwD3D9GetCurrentD3DDevice();
        if (device)
            device->SetGammaRamp(0, D3DSGR_CALIBRATE, &gSavedGamma);
        gGammaSaved = false;
    }
    RsRwTerminate();
}

// Plugin attach calls (event 9, RenderWare RwEngineInit..Open time). RenderWare 3.6 functions
// (library code): 0x784590, 0x7fb030, 0x8014b0, 0x7f8e00, 0x8452d0, 0x800150, 0x77d760.
int Func_763b80();  // 0x763b80
int Func_7675a0();  // 0x7675a0
int RpAnimBlendPluginAttach(); // 0x4e0310
bool Func_765c70(); // 0x765c70
int Func_5f39c0();  // 0x5f39c0
int Func_5f1880();  // 0x5f1880
int Func_5b3be0();  // 0x5b3be0
bool Func_419d00(); // 0x419d00
bool Func_72a160(); // 0x72a160
int Func_763ca0();  // 0x763ca0

void Func_736da0(float a);                             // 0x736da0
float Func_734240();                                   // 0x734240
extern float gAspectRatio;                                 // 0xccef30
void Func_766fe0(RwCamera* cam);                           // 0x766fe0
int RsCameraBeginUpdate(RwCamera* cam);                    // 0x6372a0
// 0x54da10
bool BeginClearedFrame(char r, char g, char b, char r2, char g2, char b2, short a) {
    Func_734240();
    Func_736da0(255.0f);
    unsigned char clear[4] = {(unsigned char)r, (unsigned char)g, (unsigned char)b, (unsigned char)a};
    unsigned char fill[4] = {(unsigned char)r2, (unsigned char)g2, (unsigned char)b2, (unsigned char)a};
    float aspect = gAspectRatio;
    float t = (gFov * (PI / 360.0f));
    CameraSize(gRwCamera, 0, tan(t), aspect);
    Func_766fe0(gRwCamera);
    RwCameraClear(gRwCamera, (RwRGBA *)clear, 2);
    if (!RsCameraBeginUpdate(gRwCamera))
        return false;
    Sprite2dInitPerFrame();
    if (a) {
        float rect[4];
        rect[0] = 0.0f;
        rect[3] = 0.0f;
        rect[2] = (float)gScreenW;
        rect[1] = (float)gScreenH;
        Func_757730(rect, fill, fill, clear, clear);
    }
    return true;
}

void Func_7612a0();         // 0x7612a0
void RenderSkyBackdrop();   // 0x72c930
// begins the 3d frame (the colours are unused): view window from the fov, cleared to 0xbfff40
// 0x54db10
bool Func_54db10(unsigned short, unsigned short, unsigned short, unsigned short, unsigned short, unsigned short, short) {
    float t = (gFov * (PI / 360.0f));
    Func_734240();
    CameraSize(gRwCamera, 0, tan(t), gAspectRatio);
    Func_766fe0(gRwCamera);
    RwCameraClear(gRwCamera, (RwRGBA *)gClearColours, 6);
    if (!RsCameraBeginUpdate(gRwCamera))
        return false;
    Func_7612a0();
    gCamera.m_mViewMatrix.Func_5b1db0();
    RenderSkyBackdrop();
    return true;
}

// 0x54dbc0
void Func_54dbc0() {
    Func_541b70();
    Func_761290();
    RwCameraEndUpdate(gRwCamera);
    ShowFrame(gRwCamera);
}

// 0x54dbf0
int AttachPlugins() {
    if (!RpWorldPluginAttach())
        return 0;
    if (!RpSkinPluginAttach())
        return 0;
    if (!RtAnimInitialize())
        return 0;
    if (!RpHAnimPluginAttach())
        return 0;
    if (!Func_763b80())
        return 0;
    if (!Func_7675a0())
        return 0;
    if (!RpAnimBlendPluginAttach())
        return 0;
    if (!Func_765c70())
        return 0;
    if (!RpMatFXPluginAttach())
        return 0;
    if (!RpUVAnimPluginAttach())
        return 0;
    if (!Func_5f39c0())
        return 0;
    if (!Func_5f1880())
        return 0;
    RpAnisotPluginAttach();
    if (!Func_5b3be0())
        return 0;
    if (!Func_419d00())
        return 0;
    if (!Func_72a160())
        return 0;
    return Func_763ca0() != 0;
}

float Func_734240();         // 0x734240
void Sprite2dInitPerFrame(); // 0x756aa0
extern CAudioEngine AudioEngine;               // 0x93c998
void Func_766fe0(RwCamera* cam);                           // 0x766fe0
int RsCameraBeginUpdate(RwCamera* cam);                    // 0x6372a0: begin frame
void Func_7612a0();                                    // 0x7612a0
void FontRender();                                     // 0x737b80
void Func_541b70();                                    // 0x541b70
void Func_761290();                                    // 0x761290
void ShowFrame(RwCamera* cam);                           // 0x637290: show raster
extern float gAspectRatio;                                 // 0xccef30: aspect ratio

extern int gScreenH;                                             // 0xca3db4
extern CAudioEngine AudioEngine;                          // 0x93c998
// loading screen: texts (when given) and one step
// 0x54d990
// Keep the full-EAX 0/1 result; the native null-image path returns 0.
int Draft_54d990(RwCamera* param_1, const char* param_2) {
    char buf[256];
    RwImage* txd = RsGrabScreen(param_1);
    int ok = 1;
    if (txd != 0) {
        strcpy(buf, param_2);
        if (RtBMPImageWrite(txd, buf) == 0)
            ok = 0;
        RwImageDestroy(txd);
        return ok;
    }
    return 0;
}

// 0x54dcd0
RwCamera* Draft_54dcd0(RwCamera* param_1, int param_2, int param_3) {
    RwCamera* prevCam = gRwCamera;
    gRwCamera = param_1;
    Func_734240();
    RpWorldAddCamera(gWorld, gRwCamera);
    Func_766fe0(gRwCamera);
    RwCameraClear(gRwCamera, (RwRGBA *)gClearColours, 6);
    RsCameraBeginUpdate(gRwCamera);
    gDraft_bfff24 = Func_755250();
    float rect[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    gClearColours[3] = 0xff;
    gClearColours[7] = 0xff;
    if (0.0f <= gDraft_bfff24) {
        if (gDraft_bfff24 <= (float)gScreenH) {
            rect[1] = gDraft_bfff24 + (float)4.0;
            rect[2] = (float)gScreenW;
            if (param_3 == 1) {
                if (rect[2] <= rect[1])
                    rect[1] = rect[2];
                rect[3] = (float)-gScreenH;
            } else if (rect[2] <= rect[1]) {
                rect[1] = rect[2];
            }
            gClearColours[6] = (unsigned char)gCurColours_c0f6a0.m_nSkyBottomBlue;
            gClearColours[5] = (unsigned char)gCurColours_c0f6a0.m_nSkyBottomGreen;
            gClearColours[4] = (unsigned char)gCurColours_c0f6a0.m_nSkyBottomRed;
            gClearColours[2] = (unsigned char)gCurColours_c0f6a0.m_nSkyTopBlue;
            gClearColours[1] = (unsigned char)gCurColours_c0f6a0.m_nSkyTopGreen;
            gClearColours[0] = (unsigned char)gCurColours_c0f6a0.m_nSkyTopRed;
            Func_757730(rect, (gClearColours + 4), (gClearColours + 4), gClearColours, gClearColours);
            gClearColours[0] = (unsigned char)gCurColours_c0f6a0.m_nSkyBottomRed;
            gClearColours[1] = (unsigned char)gCurColours_c0f6a0.m_nSkyBottomGreen;
            gClearColours[2] = (unsigned char)gCurColours_c0f6a0.m_nSkyBottomBlue;
            gClearColours[4] = (unsigned char)gCurColours_c0f6a0.m_nSkyBottomRed;
            gClearColours[5] = (unsigned char)gCurColours_c0f6a0.m_nSkyBottomGreen;
            gClearColours[6] = (unsigned char)gCurColours_c0f6a0.m_nSkyBottomBlue;
        } else {
            gClearColours[0] = (unsigned char)gCurColours_c0f6a0.m_nSkyTopRed;
            gClearColours[1] = (unsigned char)gCurColours_c0f6a0.m_nSkyTopGreen;
            rect[2] = (float)gScreenW;
            gClearColours[2] = (unsigned char)gCurColours_c0f6a0.m_nSkyTopBlue;
            rect[1] = gDraft_bfff24;
            gClearColours[4] = (unsigned char)gCurColours_c0f6a0.m_nSkyBottomRed;
            gClearColours[5] = (unsigned char)gCurColours_c0f6a0.m_nSkyBottomGreen;
            gClearColours[6] = (unsigned char)gCurColours_c0f6a0.m_nSkyBottomBlue;
            Func_757730(rect, (gClearColours + 4), (gClearColours + 4), gClearColours, gClearColours);
        }
    } else {
        rect[2] = (float)gScreenW;
        gClearColours[2] = (unsigned char)gCurColours_c0f6a0.m_nSkyBottomBlue;
        rect[1] = (float)gScreenH;
        gClearColours[6] = (unsigned char)gCurColours_c0f6a0.m_nSkyBottomBlue;
        gClearColours[0] = (unsigned char)gCurColours_c0f6a0.m_nSkyBottomRed;
        gClearColours[1] = (unsigned char)gCurColours_c0f6a0.m_nSkyBottomGreen;
        gClearColours[4] = (unsigned char)gCurColours_c0f6a0.m_nSkyBottomRed;
        gClearColours[5] = (unsigned char)gCurColours_c0f6a0.m_nSkyBottomGreen;
        Func_757730(rect, (gClearColours + 4), (gClearColours + 4), gClearColours, gClearColours);
    }
    Func_7612a0();
    RwCameraSetFarClipPlane(gRwCamera, gCurColours_c0f6a0.m_fFarClip);
    gRwCamera->fogPlane = gCurColours_c0f6a0.m_fFogStart;
    Func_734b80();
    RenderSky();
    Func_569a80();
    RenderCoronaReflections();
    Func_7612a0();
    RwCameraSetFarClipPlane(gRwCamera, gCurColours_c0f6a0.m_fFarClip);
    gRwCamera->fogPlane = gCurColours_c0f6a0.m_fFogStart;
    RwRenderStateSetFunction setRenderState = gRwEngineInstance->dOpenDevice.fpRenderStateSet;
    setRenderState(0xe, (void*)1);
    setRenderState(0x10, (void*)1);
    setRenderState(0xf, (void*)(intptr_t)((((unsigned int)gCurColours_c0f6a0.m_nSkyBottomRed | 0xffffff00u) << 8 | (unsigned int)gCurColours_c0f6a0.m_nSkyBottomGreen) << 8 | (unsigned int)gCurColours_c0f6a0.m_nSkyBottomBlue));
    Func_569b30();
    Func_7612a0();
    RenderWater();
    float f2 = gDraft_93fd5c * gDraft_93fd58;
    float nearClip = gRwCamera->nearPlane;
    float farClip = gRwCamera->farPlane;
    float f1 = 0.0f;
    float camVal = gCamera.m_cams[gCamera.m_nActiveCam].m_vecFront.z;
    if (camVal <= 0.0f)
        f1 = -camVal;
    f1 = (farClip - nearClip) * (((float)0.25 * f2 - f2) * f1 + f2);
    RwCameraSetNearClipPlane(gRwCamera, nearClip + f1);
    RwCameraSetFarClipPlane(gRwCamera, farClip + f1);
    UpdateStaticShadows();
    if (gRenderingMirror == 0) {
        RenderStaticShadows();
        if (gRenderingMirror == 0)
            RenderStoredShadows();
    }
    RwCameraSetNearClipPlane(gRwCamera, nearClip);
    RwCameraSetFarClipPlane(gRwCamera, farClip);
    RenderBirds();
    Func_73a930();
    Func_75bf50();
    Func_7531a0();
    Func_56cdc0();
    Func_45e5a0();
    if (gNumberOfSearchLights != 0 || NumberOfScriptSearchLights != 0) {
        Func_6f8f40();
        Func_6fc590();
        Func_499910();
        Func_6f8ff0();
    }
    RenderSkidmarks();
    RenderWeaponEffects();
    RenderFogEffect_73f370();
    Func_7342d0();
    gFx.Func_4a4c00((RwCamera_fx*)gCamera.m_pRwCamera, 0);
    RwCameraEndUpdate(gRwCamera);
    RpWorldRemoveCamera(gWorld, gRwCamera);
    gRwCamera = (RwCamera*)(intptr_t)prevCam;
    return param_1;
}

#include "Draw.h"
#include "Camera.h"
#include "MenuMgr.h"

float CDraw::ms_fNearClipZ; // 0xccef2c
float CDraw::ms_fFarClipZ; // 0xccef28
float CDraw::ms_fLODDistance; // 0xccef24
float CDraw::ms_fFOV = 45.0f; // 0x94cc04
float CDraw::ms_fAspectRatio; // 0xccef30
unsigned char CDraw::FadeRed; // 0xccef34
unsigned char CDraw::FadeGreen; // 0xccef35
unsigned char CDraw::FadeBlue; // 0xccef36
unsigned char CDraw::FadeValue; // 0xccef37

// Steam takes just the field of view in degrees.
// 0x734230
void CDraw::SetFOV(float f) { ms_fFOV = f; }

// 0x734240
float CDraw::CalculateAspectRatio() {
#ifdef GTA_PORT
    // The port's window can have any shape and the view window follows it (CameraSize's windowed branch: the
    // port has no exclusive modes). The aim ray, the crosshair and the camera use this ratio: it must be the
    // view's own, or shots leave off the crosshair (above it with the 4:3 ratio in a 16:10 window). The menu's
    // widescreen option and the cutscene ratio have no effect here. The size is the last frame's (CameraSize).
    extern int gScreenW, gScreenH;
    if (gScreenW > 0 && gScreenH > 0) {
        ms_fAspectRatio = (float)gScreenW / (float)gScreenH;
        return ms_fAspectRatio;
    }
#endif
    // Force the separate x87 store and reload used by the original.
    if (gMenu.m_bWidescreenOn) {
        ms_fAspectRatio = 1.6161615f;
        return static_cast<const volatile float&>(ms_fAspectRatio);
    }
    if (gCamera.m_WideScreenOn) {
        ms_fAspectRatio = 1.1363636f;
        return static_cast<const volatile float&>(ms_fAspectRatio);
    }
    ms_fAspectRatio = 1.2121211f;
    return static_cast<const volatile float&>(ms_fAspectRatio);
}

#pragma once
// RwVideoMode (RenderWare 3.6 rwplcore.h: one video mode of the device; the SDK's member names).
// The list the 0x827500 / 0x827530 pair reads (RwEngineGetVideoModeInfo). flags & 1: fullscreen (exclusive).
// The six ints are the layout of the earlier view CVideoMode_763d50 (Camera_763d50.h); width/height/flags are read by CameraSize and IsVideoModeExclusive.
struct RwVideoMode {
    int width;   // +0x0
    int height;  // +0x4
    int depth;   // +0x8
    int flags;   // +0xc RwVideoModeFlag
    int refRate; // +0x10 approximate refresh rate
    int format;  // +0x14 RwRasterFormat
};

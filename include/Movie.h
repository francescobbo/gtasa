#pragma once
// The movie player's DirectShow objects (Windows SDK 7.1 interfaces), created in 0x77b5d0, released in 0x77a8c0
// (Win32Platform.cpp), used by PlatformHelpers.cpp, Win32Platform.cpp and WinMain.cpp.
#include <windows.h>
#include <strmif.h>  // IGraphBuilder, IMediaSeeking
#include <control.h> // IMediaControl, IMediaEventEx, IVideoWindow

extern IGraphBuilder* gMovie_d1dc34; // 0xd1dc34: CLSID_FilterGraph's IGraphBuilder
extern struct IMediaControl* gMediaControl;   // 0xd1dc38
extern IMediaEventEx* gMovie_d1dc3c; // 0xd1dc3c
extern IVideoWindow* gMovie_d1dc40;  // 0xd1dc40
// 0xd1dc44: the IID at 0x8d2ffc is 36b73880-c2c8-11cf-8b46-00805f6cef60 = IID_IMediaSeeking; only Released.
extern IMediaSeeking* gMovie_d1dc44; // 0xd1dc44

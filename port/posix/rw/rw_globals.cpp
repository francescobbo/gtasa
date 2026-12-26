// RenderWare's own variables that the game reads. The Windows exe links them from the RenderWare objects that
// tools/extract_libs.py takes from the original exe; src/ only declares them. The port has librw instead of those
// objects, so it defines them here.
#include <windows.h>
#include <d3d9.h>
#include "rw_api.h"
#include "RwGlobals.h"

RwGlobals* gRwEngineInstance;                // 0xd23664
int gMatFxMaterialPluginOffset;              // 0xd266ac

// Lighting of RW's D3D9 pipelines
float gAmbient_959d58[3];                    // 0x959d58
float g_959d64_5f = 1.0f;                    // 0x959d64

// The D3D9 device
D3DDEVTYPE gDeviceType = D3DDEVTYPE_HAL;     // 0x959d68
HWND gDeviceWindow;                          // 0xd2375c
IDirect3D9* gD3D;                            // 0xd23760
UINT gAdapter;                               // 0xd23764
IDirect3DDevice9* gDevice;                   // 0xd23768
void* gDefaultDepthSurface;                  // 0xd2376c
IDirect3DSurface9* gBackBuffer;              // 0xd23770
UINT gRasterRefWidth;                        // 0xd283a4
UINT gRasterRefHeight;                       // 0xd283a8
D3DFORMAT gAdapterFormat;                    // 0xd283b0
int gDisplayDepth;                           // 0xd283b4
int gZBufferDepth;                           // 0xd283bc
D3DPRESENT_PARAMETERS gPresentParams;        // 0xd28500

// Members of RW's D3DCAPS9 (0xd283c0), by the names of src/render/RasterTracking.cpp
DWORD gCaps2;                                // 0xd283cc
unsigned char gTextureCapsByte;              // 0xd283fc
DWORD gCubeTextureCaps;                      // 0xd28404
DWORD gStretchRectCaps;                      // 0xd284b4

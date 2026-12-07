// macOS port: RenderWare functions the game calls under placeholder names (main has no SDK name for them yet),
// on librw. Each one keeps the declaration the game's unit uses; the comment gives the asm evidence for what it
// is. When main names one, its definition moves to rwapi.cpp under the SDK name.
#include <windows.h>
#include "rw_api.h"
#include "RwCamera.h"
#include "RwRaster.h"

// 0x822b80: RwCameraShowRaster(camera, device, flags): calls 0x82f9f0 (RwRasterShowRaster) with the camera's
// frame buffer (+0x60), the window and the flags, returns the camera or NULL. Declared in platform/unit_778f60.cpp.
int Func_822b80(void* cam, HWND wnd, int vsync) {
    (void)wnd;  // librw presents to the window it was opened on
    ((rw::Camera*)cam)->showRaster(vsync ? rw::Raster::FLIPWAITVSYNCH : 0);  // rwRASTERFLIPWAITVSYNC = 1 = librw's
    return cam != nullptr;
}

// Where the D3D9 device meets librw: a librw raster as a stage texture, and RW's camera begin update.
// Only librw's core and GL3 headers (its d3d/ headers clash with the compat d3d9.h).
#include "d3d_device.h"
#include "d3d9consts.h"
#include "src/rwbase.h"
#include "src/rwerror.h"
#include "src/rwplg.h"
#include "src/rwrender.h"
#include "src/rwengine.h"
#include "src/rwpipeline.h"
#include "src/rwobjects.h"
#include "src/gl/rwgl3.h"
#include <string.h>

namespace port {
namespace d3d {

// A librw raster's GL texture on a stage (the stage holds no D3D texture object then)
void Device::SetRasterTexture(DWORD stage, rw::Raster* raster) {
    if (stage >= MAX_SAMPLERS) return;
    SetTexture(stage, nullptr);
    if (!raster) return;
    using namespace rw::gl3;
    Gl3Raster* nat = GETGL3RASTEREXT(raster);
    stages[stage].glTexture = nat->texid;
}

// RW's D3D9 driver sets the device's view and projection transforms and its viewport when a camera begins an
// update. The matrices as librw's D3D9 backend computes them (src/d3d/d3ddevice.cpp, beginUpdate): D3D's
// left-handed view space and 0..1 depth. The viewport is the camera's frame buffer, a subraster of its parent.
void OnCameraBeginUpdate(rw::Camera* cam) {
    Device* dev = TheDevice();
    if (!dev || !cam) return;
    rw::Matrix inv;
    rw::Matrix::invert(&inv, cam->getFrame()->getLTM());
    D3DMATRIX view = {{{-inv.right.x, inv.right.y, inv.right.z, 0.0f},
                       {-inv.up.x, inv.up.y, inv.up.z, 0.0f},
                       {-inv.at.x, inv.at.y, inv.at.z, 0.0f},
                       {-inv.pos.x, inv.pos.y, inv.pos.z, 1.0f}}};
    float invwx = 1.0f / cam->viewWindow.x, invwy = 1.0f / cam->viewWindow.y;
    float invz = 1.0f / (cam->farPlane - cam->nearPlane);
    D3DMATRIX proj;
    memset(&proj, 0, sizeof proj);
    proj.m[0][0] = invwx;
    proj.m[1][1] = invwy;
    proj.m[2][0] = cam->viewOffset.x * invwx;
    proj.m[2][1] = cam->viewOffset.y * invwy;
    proj.m[3][0] = -proj.m[2][0];
    proj.m[3][1] = -proj.m[2][1];
    if (cam->projection == rw::Camera::PERSPECTIVE) {
        proj.m[2][2] = cam->farPlane * invz;
        proj.m[2][3] = 1.0f;
    } else {
        proj.m[2][2] = invz;
        proj.m[3][3] = 1.0f;
    }
    proj.m[3][2] = -cam->nearPlane * proj.m[2][2];
    dev->SetTransform(D3DTS_VIEW, &view);
    dev->SetTransform(D3DTS_PROJECTION, &proj);

    rw::Raster* fb = cam->frameBuffer;
    if (!fb) return;
    rw::Raster* top = fb->parent ? fb->parent : fb;
    int targetHeight = top->height;
    if (top->type == rw::Raster::CAMERA) {  // the window (librw's getFramebufferRect does the same)
        int w = 0, h = 0;
        SDL_GetWindowSizeInPixels((SDL_Window*)dev->window, &w, &h);
        targetHeight = h;
        if (fb == top) { dev->CameraBegan(0, 0, w, h, h); return; }
    }
    dev->CameraBegan(fb->offsetX, fb->offsetY, fb->width, fb->height, targetHeight);
}

} // namespace d3d
} // namespace port

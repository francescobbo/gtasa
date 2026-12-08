// Compile-time checks: the RW value types the game declares in headers without a port swap have librw's layout,
// so their pointers pass between the game and librw unchanged. Part of the gta_game target (port only).
#include "RwCamera.h"
#include "RwD3D9Raster.h"
#include "RpGeometry.h"
#include "RpTriangle.h"
#include "IKBone.h"
#include "../port/posix/rw/rwport_base.h"

RWP_SAME_LAYOUT(RpTriangle, rw::Triangle);
RWP_SAME_OFFSET(RpTriangle, field_6, rw::Triangle, matId);
RWP_SAME_LAYOUT(RwRect, rw::Rect);
RWP_SAME_OFFSET(RwRect, h, rw::Rect, h);
RWP_SAME_LAYOUT(RtQuat, rw::Quat);
RWP_SAME_OFFSET(RtQuat, w, rw::Quat, w);
RWP_SAME_LAYOUT(RpMaterialList, rw::MaterialList);

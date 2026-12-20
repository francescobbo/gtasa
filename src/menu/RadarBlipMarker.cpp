// Boundary: unproven: radar marker helper (name from its parameters: position, colour, scale). The original calls 0x5a16b0 from 0x5a4220 and 0x5a44b0; it is a separate object from Radar.cpp (found by inlining trial).
#include "Common.h"

#include "Camera.h"
#include "TheScripts.h"


// 0x5a16b0
void ShowRadarMarker(CVector position, unsigned color, float scale) {
    CVector outer, inner;

    outer = position + (scale * 1.4f) * gCamera.m_cameraMatrix.at;
    inner = position + (scale * 0.5f) * gCamera.m_cameraMatrix.at;
    ScriptDebugLine3D(outer.x, outer.y, outer.z, inner.x, inner.y, inner.z, color, color);

    outer = position - (scale * 1.4f) * gCamera.m_cameraMatrix.at;
    inner = position - (scale * 0.5f) * gCamera.m_cameraMatrix.at;
    ScriptDebugLine3D(outer.x, outer.y, outer.z, inner.x, inner.y, inner.z, color, color);

    outer = position + (scale * 1.4f) * gCamera.m_cameraMatrix.right;
    inner = position + (scale * 0.5f) * gCamera.m_cameraMatrix.right;
    ScriptDebugLine3D(outer.x, outer.y, outer.z, inner.x, inner.y, inner.z, color, color);

    outer = position - (scale * 1.4f) * gCamera.m_cameraMatrix.right;
    inner = position - (scale * 0.5f) * gCamera.m_cameraMatrix.right;
    ScriptDebugLine3D(outer.x, outer.y, outer.z, inner.x, inner.y, inner.z, color, color);
}

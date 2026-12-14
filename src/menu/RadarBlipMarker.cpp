// Boundary: unproven: radar marker helper (name from its parameters: position, colour, scale). The original calls 0x5a16b0 from 0x5a4220 and 0x5a44b0; it is a separate object from Radar.cpp (found by inlining trial).
#include "Common.h"

#include "Camera.h"

void ScriptDebugLine3D(float x1, float y1, float z1, float x2, float y2, float z2, unsigned color1, unsigned color2); // 0x48b350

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

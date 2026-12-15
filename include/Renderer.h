#pragma once

// Android Core/Renderer.h. The menu controls the LOD distance scale.
class CRenderer {
    static float ms_lodDistScale; // 0x940130

public:
    static float GetLodDistanceScale() { return ms_lodDistScale; }
    static void SetLodDistanceScale(float scale) { ms_lodDistScale = scale; }
};

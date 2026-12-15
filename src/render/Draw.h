#pragma once

// Projection and fade state from Android Renderer/Draw.h.
class CDraw {
protected:
    static float ms_fNearClipZ; // 0xccef2c
    static float ms_fFarClipZ; // 0xccef28
    static float ms_fLODDistance; // 0xccef24
    static float ms_fFOV; // 0x94cc04
    static float ms_fAspectRatio; // 0xccef30

public:
    static unsigned char FadeRed; // 0xccef34
    static unsigned char FadeGreen; // 0xccef35
    static unsigned char FadeBlue; // 0xccef36
    static unsigned char FadeValue; // 0xccef37

    static void SetNearClipZ(float z) { ms_fNearClipZ = z; }
    static void SetFarClipZ(float z) { ms_fFarClipZ = z; }
    static float GetNearClipZ() { return ms_fNearClipZ; }
    static float GetFarClipZ() { return ms_fFarClipZ; }
    static float GetFOV() { return ms_fFOV; }
    static float GetAspectRatio() { return ms_fAspectRatio; }
    static void SetLODDistance(float distance) { ms_fLODDistance = distance; }
    static void SetFOV(float f); // 0x734230
    static float CalculateAspectRatio(); // 0x734240
};

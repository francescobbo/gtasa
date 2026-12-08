#pragma once
// The D3D9 fixed-function pipeline in GLSL (ffshader.cpp).
namespace port {
namespace d3d {

class Device;

#define FF_UNIFORMS(X) \
    X(uRHW) X(uViewport) X(uDepthRange) X(uFlipY) X(uWorldView) X(uProj) X(uNormalMat) \
    X(uHasNormal) X(uHasColor0) X(uHasColor1) X(uLighting) X(uNormalize) X(uSpecularOn) X(uLocalViewer) \
    X(uColorVertex) X(uGlobalAmbient) X(uMatDiffuse) X(uMatAmbient) X(uMatSpecular) X(uMatEmissive) \
    X(uMatPower) X(uMatSource) X(uNumLights) X(uLightType) X(uLightDiffuse) X(uLightSpecular) \
    X(uLightAmbient) X(uLightPos) X(uLightDir) X(uLightAtt) X(uLightSpot) X(uTexIndex) X(uTexInSize) \
    X(uTexXform) X(uTexMatrix) X(uTexKind) X(uTexProj) X(uColorOp) X(uAlphaOp) X(uResultArg) X(uColorArg) \
    X(uAlphaArg) X(uTFactor) X(uStageConst) X(uAlphaFunc) X(uAlphaRef) X(uFogMode) X(uFogOn) X(uFogParams) \
    X(uFogColor) X(uSpecularAdd)

struct FFShader {
    unsigned program = 0;
#define FF_DECL(n) int n = -1;
    FF_UNIFORMS(FF_DECL)
#undef FF_DECL
};

// What the current vertex format and textures provide
struct FFInputs {
    bool rhw = false, hasNormal = false, hasColor0 = false, hasColor1 = false, flipY = false;
    int texInSize[4] = {2, 2, 2, 2};  // components of texture coordinate set i
    int texKind[4] = {0, 0, 0, 0};    // per stage: 0 none, 1 2D, 2 cube, 3 2D bottom row first
};

FFShader* CreateFFShader();
void DestroyFFShader(FFShader* f);
void ApplyFFShader(FFShader* f, Device* dev, const FFInputs& in);

} // namespace d3d
} // namespace port

// The Direct3D 9 fixed-function pipeline as one GLSL 3.30 program, set up from the device's state per draw.
// Formulas: the D3D9 documentation's ("Mathematics of Lighting", "Texture Blending", "Fog Formulas",
// "Texture Coordinate Processing"). Constants are the SDK's (d3d9consts.h), passed to GLSL as #defines.
// Not emulated (GTA_PORT_TODO where state asks for it): vertex blending, user clip planes, point sprites,
// bump mapping ops, D3DTSS_TCI_SPHEREMAP.
#include "d3d_device.h"
#include "d3d9consts.h"
#include "ffshader.h"
#include "src/gl/glad/glad.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <string>

namespace port {
namespace d3d {

static const char* kVertex = R"GLSL(
layout(location = 0) in vec4 aPos;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec4 aColor0;
layout(location = 3) in vec4 aColor1;
layout(location = 4) in vec4 aTex0;
layout(location = 5) in vec4 aTex1;
layout(location = 6) in vec4 aTex2;
layout(location = 7) in vec4 aTex3;

uniform bool uRHW;           // D3DDECLUSAGE_POSITIONT / D3DFVF_XYZRHW: screen-space vertices
uniform vec4 uViewport;      // D3DVIEWPORT9 X, Y, Width, Height
uniform vec2 uDepthRange;    // D3DVIEWPORT9 MinZ, MaxZ
uniform float uFlipY;        // -1: drawing into a render target of the device (stored top row first)
uniform mat4 uWorldView;     // D3D row-vector matrices, uploaded as they are: M * v here is v * M in D3D
uniform mat4 uProj;
uniform mat3 uNormalMat;     // inverse transpose of world * view
uniform bool uHasNormal, uHasColor0, uHasColor1;
uniform bool uLighting, uNormalize, uSpecularOn, uLocalViewer, uColorVertex;
uniform vec4 uGlobalAmbient;
uniform vec4 uMatDiffuse, uMatAmbient, uMatSpecular, uMatEmissive;
uniform float uMatPower;
uniform ivec4 uMatSource;    // D3DMCS_* of diffuse, ambient, specular, emissive
uniform int uNumLights;
uniform int uLightType[8];
uniform vec4 uLightDiffuse[8], uLightSpecular[8], uLightAmbient[8];
uniform vec3 uLightPos[8], uLightDir[8];  // view space
uniform vec4 uLightAtt[8];   // Attenuation0, 1, 2, Range
uniform vec3 uLightSpot[8];  // cos(Theta / 2), cos(Phi / 2), Falloff
uniform int uTexIndex[4];    // D3DTSS_TEXCOORDINDEX
uniform int uTexInSize[4];   // components of each vertex texture coordinate set
uniform int uTexXform[4];    // D3DTSS_TEXTURETRANSFORMFLAGS without D3DTTFF_PROJECTED
uniform mat4 uTexMatrix[4];

out vec4 vColor0, vColor1;
out vec4 vTex[4];
out float vFogDepth;

vec4 materialColor(int src, vec4 mat) {
    if (uColorVertex) {
        if (src == D3DMCS_COLOR1 && uHasColor0) return aColor0;
        if (src == D3DMCS_COLOR2 && uHasColor1) return aColor1;
    }
    return mat;
}

vec4 texInput(int i) {
    vec4 t = i == 0 ? aTex0 : i == 1 ? aTex1 : i == 2 ? aTex2 : aTex3;
    int n = uTexInSize[i];
    // D3D: a set with fewer than 4 components gets a 1 after its last one, then zeros
    if (n == 1) return vec4(t.x, 1.0, 0.0, 0.0);
    if (n == 2) return vec4(t.xy, 1.0, 0.0);
    if (n == 3) return vec4(t.xyz, 1.0);
    return t;
}

void main() {
    vec3 P = vec3(0.0), N = vec3(0.0, 0.0, 1.0);
    if (uRHW) {
        float w = aPos.w != 0.0 ? 1.0 / aPos.w : 1.0;
        // D3D9 pixel centres are on integer coordinates, GL's on .5
        vec2 ndc = vec2(((aPos.x + 0.5) - uViewport.x) / uViewport.z * 2.0 - 1.0,
                        1.0 - ((aPos.y + 0.5) - uViewport.y) / uViewport.w * 2.0);
        float range = uDepthRange.y - uDepthRange.x;
        float z = range != 0.0 ? (aPos.z - uDepthRange.x) / range : aPos.z;
        gl_Position = vec4(ndc.x, ndc.y * uFlipY, z * 2.0 - 1.0, 1.0) * w;
        vFogDepth = w;
    } else {
        vec4 eye = uWorldView * vec4(aPos.xyz, 1.0);
        P = eye.xyz;
        vec4 clip = uProj * eye;
        gl_Position = vec4(clip.x, clip.y * uFlipY, clip.z * 2.0 - clip.w, clip.w);  // D3D depth 0..1 -> GL -1..1
        vFogDepth = P.z;
        if (uHasNormal) {
            N = uNormalMat * aNormal;
            if (uNormalize) N = normalize(N);
        }
    }

    if (uLighting && !uRHW) {
        vec4 cd = materialColor(uMatSource.x, uMatDiffuse);
        vec4 ca = materialColor(uMatSource.y, uMatAmbient);
        vec4 cs = materialColor(uMatSource.z, uMatSpecular);
        vec4 ce = materialColor(uMatSource.w, uMatEmissive);
        vec3 amb = uGlobalAmbient.rgb, dif = vec3(0.0), spe = vec3(0.0);
        vec3 V = uLocalViewer ? normalize(-P) : vec3(0.0, 0.0, -1.0);
        for (int i = 0; i < uNumLights; i++) {
            vec3 L;
            float att = 1.0, spot = 1.0;
            if (uLightType[i] == D3DLIGHT_DIRECTIONAL) {
                L = -uLightDir[i];
            } else {
                vec3 d = uLightPos[i] - P;
                float dist = length(d);
                if (dist > uLightAtt[i].w) continue;
                L = d / dist;
                att = 1.0 / (uLightAtt[i].x + uLightAtt[i].y * dist + uLightAtt[i].z * dist * dist);
                if (uLightType[i] == D3DLIGHT_SPOT) {
                    float rho = dot(-L, uLightDir[i]);
                    if (rho <= uLightSpot[i].y) spot = 0.0;
                    else if (rho < uLightSpot[i].x)
                        spot = pow((rho - uLightSpot[i].y) / (uLightSpot[i].x - uLightSpot[i].y), uLightSpot[i].z);
                }
            }
            float k = att * spot;
            amb += uLightAmbient[i].rgb * k;
            float ndl = max(dot(N, L), 0.0);
            dif += uLightDiffuse[i].rgb * ndl * k;
            if (uSpecularOn && ndl > 0.0)
                spe += uLightSpecular[i].rgb * pow(max(dot(N, normalize(L + V)), 0.0), uMatPower) * k;
        }
        vColor0 = vec4(clamp(ca.rgb * amb + cd.rgb * dif + ce.rgb, 0.0, 1.0), cd.a);
        vColor1 = vec4(clamp(cs.rgb * spe, 0.0, 1.0), cs.a);
    } else {
        vColor0 = uHasColor0 ? aColor0 : vec4(1.0);
        vColor1 = uHasColor1 ? aColor1 : vec4(0.0);
    }

    for (int s = 0; s < 4; s++) {
        int gen = uTexIndex[s] & 0xffff0000, idx = uTexIndex[s] & 0xffff;
        vec4 t;
        if (gen == D3DTSS_TCI_CAMERASPACENORMAL) t = vec4(N, 1.0);
        else if (gen == D3DTSS_TCI_CAMERASPACEPOSITION) t = vec4(P, 1.0);
        else if (gen == D3DTSS_TCI_CAMERASPACEREFLECTIONVECTOR) t = vec4(reflect(normalize(P), N), 1.0);
        else t = texInput(idx & 3);
        if (uTexXform[s] != D3DTTFF_DISABLE) t = uTexMatrix[s] * t;
        vTex[s] = t;
    }
}
)GLSL";

static const char* kFragment = R"GLSL(
in vec4 vColor0, vColor1;
in vec4 vTex[4];
in float vFogDepth;

uniform sampler2D uTex2D0, uTex2D1, uTex2D2, uTex2D3;
uniform samplerCube uTexCube0, uTexCube1, uTexCube2, uTexCube3;
uniform int uTexKind[4];     // 0 none, 1 2D, 2 cube, 3 2D stored bottom row first (a librw raster)
uniform int uTexProj[4];     // D3DTTFF_PROJECTED: divide by this component (1-based), else 0
uniform int uColorOp[4], uAlphaOp[4], uResultArg[4];
uniform ivec3 uColorArg[4], uAlphaArg[4];   // ARG1, ARG2, ARG0
uniform vec4 uTFactor;
uniform vec4 uStageConst[4];
uniform int uAlphaFunc;
uniform float uAlphaRef;
uniform int uFogMode;        // D3DFOG_*; 0 with uFogOn = the factor from the specular alpha
uniform bool uFogOn;
uniform vec3 uFogParams;     // start, end, density
uniform vec4 uFogColor;
uniform bool uSpecularAdd;

out vec4 fragColor;

vec4 texCoord(int s) {
    vec4 t = vTex[s];
    int p = uTexProj[s];
    if (p > 0) t /= (p == 1 ? t.x : p == 2 ? t.y : p == 3 ? t.z : t.w);
    return t;
}

vec4 sampleStage(int s) {
    int k = uTexKind[s];
    if (k == 0) return vec4(1.0);
    vec4 t = texCoord(s);
    if (k == 3) { t.y = 1.0 - t.y; k = 1; }
    if (s == 0) return k == 1 ? texture(uTex2D0, t.xy) : texture(uTexCube0, t.xyz);
    if (s == 1) return k == 1 ? texture(uTex2D1, t.xy) : texture(uTexCube1, t.xyz);
    if (s == 2) return k == 1 ? texture(uTex2D2, t.xy) : texture(uTexCube2, t.xyz);
    return k == 1 ? texture(uTex2D3, t.xy) : texture(uTexCube3, t.xyz);
}

vec4 arg(int a, int s, vec4 cur, vec4 tex, vec4 temp) {
    int k = a & D3DTA_SELECTMASK;
    vec4 r = k == D3DTA_DIFFUSE ? vColor0 : k == D3DTA_CURRENT ? cur : k == D3DTA_TEXTURE ? tex :
             k == D3DTA_TFACTOR ? uTFactor : k == D3DTA_SPECULAR ? vColor1 : k == D3DTA_TEMP ? temp : uStageConst[s];
    if ((a & D3DTA_COMPLEMENT) != 0) r = vec4(1.0) - r;
    if ((a & D3DTA_ALPHAREPLICATE) != 0) r = vec4(r.a);
    return r;
}

vec4 combine(int op, vec4 a1, vec4 a2, vec4 a0, vec4 cur, vec4 tex) {
    switch (op) {
    case D3DTOP_SELECTARG1: return a1;
    case D3DTOP_SELECTARG2: return a2;
    case D3DTOP_MODULATE: return a1 * a2;
    case D3DTOP_MODULATE2X: return a1 * a2 * 2.0;
    case D3DTOP_MODULATE4X: return a1 * a2 * 4.0;
    case D3DTOP_ADD: return a1 + a2;
    case D3DTOP_ADDSIGNED: return a1 + a2 - 0.5;
    case D3DTOP_ADDSIGNED2X: return (a1 + a2 - 0.5) * 2.0;
    case D3DTOP_SUBTRACT: return a1 - a2;
    case D3DTOP_ADDSMOOTH: return a1 + a2 - a1 * a2;
    case D3DTOP_BLENDDIFFUSEALPHA: return mix(a2, a1, vColor0.a);
    case D3DTOP_BLENDTEXTUREALPHA: return mix(a2, a1, tex.a);
    case D3DTOP_BLENDFACTORALPHA: return mix(a2, a1, uTFactor.a);
    case D3DTOP_BLENDTEXTUREALPHAPM: return a1 + a2 * (1.0 - tex.a);
    case D3DTOP_BLENDCURRENTALPHA: return mix(a2, a1, cur.a);
    case D3DTOP_MODULATEALPHA_ADDCOLOR: return a1 + a1.a * a2;
    case D3DTOP_MODULATECOLOR_ADDALPHA: return a1 * a2 + a1.a;
    case D3DTOP_MODULATEINVALPHA_ADDCOLOR: return (1.0 - a1.a) * a2 + a1;
    case D3DTOP_MODULATEINVCOLOR_ADDALPHA: return (1.0 - a1) * a2 + a1.a;
    case D3DTOP_DOTPRODUCT3: return vec4(clamp(4.0 * dot(a1.rgb - 0.5, a2.rgb - 0.5), 0.0, 1.0));
    case D3DTOP_MULTIPLYADD: return a0 + a1 * a2;
    case D3DTOP_LERP: return a0 * a1 + (1.0 - a0) * a2;
    }
    return a1;  // D3DTOP_PREMODULATE, bump mapping: not emulated
}

bool alphaPass(float a) {
    float v = floor(a * 255.0 + 0.5), r = uAlphaRef;
    switch (uAlphaFunc) {
    case D3DCMP_NEVER: return false;
    case D3DCMP_LESS: return v < r;
    case D3DCMP_EQUAL: return v == r;
    case D3DCMP_LESSEQUAL: return v <= r;
    case D3DCMP_GREATER: return v > r;
    case D3DCMP_NOTEQUAL: return v != r;
    case D3DCMP_GREATEREQUAL: return v >= r;
    }
    return true;
}

void main() {
    vec4 cur = vColor0, temp = vec4(0.0);
    for (int s = 0; s < 4; s++) {
        int cop = uColorOp[s];
        if (cop == D3DTOP_DISABLE) break;
        vec4 tex = sampleStage(s);
        vec4 c = combine(cop, arg(uColorArg[s].x, s, cur, tex, temp), arg(uColorArg[s].y, s, cur, tex, temp),
                         arg(uColorArg[s].z, s, cur, tex, temp), cur, tex);
        vec4 a = cur;
        if (cop == D3DTOP_DOTPRODUCT3) a = c;  // D3D: the dot product goes to alpha too
        else if (uAlphaOp[s] != D3DTOP_DISABLE)
            a = combine(uAlphaOp[s], arg(uAlphaArg[s].x, s, cur, tex, temp), arg(uAlphaArg[s].y, s, cur, tex, temp),
                        arg(uAlphaArg[s].z, s, cur, tex, temp), cur, tex);
        vec4 r = clamp(vec4(c.rgb, a.a), 0.0, 1.0);
        if (uResultArg[s] == D3DTA_TEMP) temp = r; else cur = r;
    }
    if (uSpecularAdd) cur.rgb = clamp(cur.rgb + vColor1.rgb, 0.0, 1.0);
    if (!alphaPass(cur.a)) discard;
    if (uFogOn) {
        float d = abs(vFogDepth), f;
        if (uFogMode == D3DFOG_LINEAR) f = (uFogParams.y - d) / (uFogParams.y - uFogParams.x);
        else if (uFogMode == D3DFOG_EXP) f = exp(-uFogParams.z * d);
        else if (uFogMode == D3DFOG_EXP2) f = exp(-(uFogParams.z * d) * (uFogParams.z * d));
        else f = vColor1.a;
        cur.rgb = mix(uFogColor.rgb, cur.rgb, clamp(f, 0.0, 1.0));
    }
    fragColor = cur;
}
)GLSL";

static std::string Prelude() {
    std::string s = "#version 330 core\n";
    char b[96];
#define D(n) snprintf(b, sizeof b, "#define " #n " %d\n", (int)(n)), s += b;
    D(D3DMCS_COLOR1) D(D3DMCS_COLOR2) D(D3DLIGHT_DIRECTIONAL) D(D3DLIGHT_SPOT)
    D(D3DTSS_TCI_CAMERASPACENORMAL) D(D3DTSS_TCI_CAMERASPACEPOSITION) D(D3DTSS_TCI_CAMERASPACEREFLECTIONVECTOR)
    D(D3DTTFF_DISABLE)
    D(D3DTA_SELECTMASK) D(D3DTA_DIFFUSE) D(D3DTA_CURRENT) D(D3DTA_TEXTURE) D(D3DTA_TFACTOR) D(D3DTA_SPECULAR)
    D(D3DTA_TEMP) D(D3DTA_COMPLEMENT) D(D3DTA_ALPHAREPLICATE)
    D(D3DTOP_DISABLE) D(D3DTOP_SELECTARG1) D(D3DTOP_SELECTARG2) D(D3DTOP_MODULATE) D(D3DTOP_MODULATE2X)
    D(D3DTOP_MODULATE4X) D(D3DTOP_ADD) D(D3DTOP_ADDSIGNED) D(D3DTOP_ADDSIGNED2X) D(D3DTOP_SUBTRACT) D(D3DTOP_ADDSMOOTH)
    D(D3DTOP_BLENDDIFFUSEALPHA) D(D3DTOP_BLENDTEXTUREALPHA) D(D3DTOP_BLENDFACTORALPHA) D(D3DTOP_BLENDTEXTUREALPHAPM)
    D(D3DTOP_BLENDCURRENTALPHA) D(D3DTOP_MODULATEALPHA_ADDCOLOR) D(D3DTOP_MODULATECOLOR_ADDALPHA)
    D(D3DTOP_MODULATEINVALPHA_ADDCOLOR) D(D3DTOP_MODULATEINVCOLOR_ADDALPHA) D(D3DTOP_DOTPRODUCT3)
    D(D3DTOP_MULTIPLYADD) D(D3DTOP_LERP)
    D(D3DCMP_NEVER) D(D3DCMP_LESS) D(D3DCMP_EQUAL) D(D3DCMP_LESSEQUAL) D(D3DCMP_GREATER) D(D3DCMP_NOTEQUAL)
    D(D3DCMP_GREATEREQUAL)
    D(D3DFOG_LINEAR) D(D3DFOG_EXP) D(D3DFOG_EXP2)
#undef D
    return s;
}

static GLuint Compile(GLenum type, const std::string& src) {
    GLuint sh = glCreateShader(type);
    const char* p = src.c_str();
    glShaderSource(sh, 1, &p, nullptr);
    glCompileShader(sh);
    GLint ok = 0;
    glGetShaderiv(sh, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[4096];
        glGetShaderInfoLog(sh, sizeof log, nullptr, log);
        fprintf(stderr, "d3d: fixed-function %s shader: %s\n", type == GL_VERTEX_SHADER ? "vertex" : "fragment", log);
    }
    return sh;
}

FFShader* CreateFFShader() {
    FFShader* f = new FFShader();
    std::string pre = Prelude();
    GLuint vs = Compile(GL_VERTEX_SHADER, pre + kVertex), fs = Compile(GL_FRAGMENT_SHADER, pre + kFragment);
    f->program = glCreateProgram();
    glAttachShader(f->program, vs);
    glAttachShader(f->program, fs);
    glLinkProgram(f->program);
    GLint ok = 0;
    glGetProgramiv(f->program, GL_LINK_STATUS, &ok);
    if (!ok) {
        char log[4096];
        glGetProgramInfoLog(f->program, sizeof log, nullptr, log);
        fprintf(stderr, "d3d: fixed-function program: %s\n", log);
    }
    glDeleteShader(vs);
    glDeleteShader(fs);
#define U(n) f->n = glGetUniformLocation(f->program, #n);
    FF_UNIFORMS(U)
#undef U
    glUseProgram(f->program);
    const char* samplers[8] = {"uTex2D0", "uTex2D1", "uTex2D2", "uTex2D3", "uTexCube0", "uTexCube1", "uTexCube2", "uTexCube3"};
    for (int i = 0; i < 8; i++) glUniform1i(glGetUniformLocation(f->program, samplers[i]), i);
    return f;
}

void DestroyFFShader(FFShader* f) {
    if (!f) return;
    glDeleteProgram(f->program);
    delete f;
}

// ---- D3D matrix helpers (row vectors: v' = v * M) ----
static D3DMATRIX Mul(const D3DMATRIX& a, const D3DMATRIX& b) {
    D3DMATRIX r;
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            r.m[i][j] = a.m[i][0] * b.m[0][j] + a.m[i][1] * b.m[1][j] + a.m[i][2] * b.m[2][j] + a.m[i][3] * b.m[3][j];
    return r;
}
static void XformPoint(const D3DMATRIX& m, const D3DVECTOR& v, float out[3]) {
    for (int j = 0; j < 3; j++) out[j] = v.x * m.m[0][j] + v.y * m.m[1][j] + v.z * m.m[2][j] + m.m[3][j];
}
static void XformDir(const D3DMATRIX& m, const D3DVECTOR& v, float out[3]) {
    for (int j = 0; j < 3; j++) out[j] = v.x * m.m[0][j] + v.y * m.m[1][j] + v.z * m.m[2][j];
    float l = sqrtf(out[0] * out[0] + out[1] * out[1] + out[2] * out[2]);
    if (l > 0) for (int j = 0; j < 3; j++) out[j] /= l;
}
// Inverse transpose of the upper 3x3, laid out so that GLSL's M * n is n * that in D3D's convention
static void NormalMatrix(const D3DMATRIX& m, float out[9]) {
    const float a = m.m[0][0], b = m.m[0][1], c = m.m[0][2], d = m.m[1][0], e = m.m[1][1], f = m.m[1][2],
                g = m.m[2][0], h = m.m[2][1], i = m.m[2][2];
    float A = e * i - f * h, B = -(d * i - f * g), C = d * h - e * g;
    float det = a * A + b * B + c * C;
    float inv = det != 0 ? 1.0f / det : 0.0f;
    // cofactor matrix / det = inverse transpose; row-major rows become GL columns
    float cof[3][3] = {{A, B, C}, {-(b * i - c * h), a * i - c * g, -(a * h - b * g)}, {b * f - c * e, -(a * f - c * d), a * e - b * d}};
    for (int r = 0; r < 3; r++)
        for (int k = 0; k < 3; k++) out[r * 3 + k] = cof[r][k] * inv;
}
static void Color(DWORD c, float out[4]) {  // D3DCOLOR (ARGB) -> RGBA
    out[0] = ((c >> 16) & 0xff) / 255.0f; out[1] = ((c >> 8) & 0xff) / 255.0f;
    out[2] = (c & 0xff) / 255.0f; out[3] = (c >> 24) / 255.0f;
}
static float AsFloat(DWORD v) { float f; memcpy(&f, &v, 4); return f; }

void ApplyFFShader(FFShader* f, Device* dev, const FFInputs& in) {
    glUseProgram(f->program);
    const DWORD* rs = dev->rs;
    glUniform1i(f->uRHW, in.rhw);
    glUniform4f(f->uViewport, (float)dev->viewport.X, (float)dev->viewport.Y, (float)dev->viewport.Width, (float)dev->viewport.Height);
    glUniform2f(f->uDepthRange, dev->viewport.MinZ, dev->viewport.MaxZ);
    glUniform1f(f->uFlipY, in.flipY ? -1.0f : 1.0f);
    D3DMATRIX wv = Mul(dev->world, dev->view);
    glUniformMatrix4fv(f->uWorldView, 1, GL_FALSE, &wv.m[0][0]);
    glUniformMatrix4fv(f->uProj, 1, GL_FALSE, &dev->proj.m[0][0]);
    float nm[9];
    NormalMatrix(wv, nm);
    glUniformMatrix3fv(f->uNormalMat, 1, GL_FALSE, nm);
    glUniform1i(f->uHasNormal, in.hasNormal);
    glUniform1i(f->uHasColor0, in.hasColor0);
    glUniform1i(f->uHasColor1, in.hasColor1);
    glUniform1i(f->uLighting, rs[D3DRS_LIGHTING] != 0);
    glUniform1i(f->uNormalize, rs[D3DRS_NORMALIZENORMALS] != 0);
    glUniform1i(f->uSpecularOn, rs[D3DRS_SPECULARENABLE] != 0);
    glUniform1i(f->uLocalViewer, rs[D3DRS_LOCALVIEWER] != 0);
    glUniform1i(f->uColorVertex, rs[D3DRS_COLORVERTEX] != 0);
    float c[4];
    Color(rs[D3DRS_AMBIENT], c);
    glUniform4fv(f->uGlobalAmbient, 1, c);
    const D3DMATERIAL9& m = dev->material;
    glUniform4fv(f->uMatDiffuse, 1, &m.Diffuse.r);
    glUniform4fv(f->uMatAmbient, 1, &m.Ambient.r);
    glUniform4fv(f->uMatSpecular, 1, &m.Specular.r);
    glUniform4fv(f->uMatEmissive, 1, &m.Emissive.r);
    glUniform1f(f->uMatPower, m.Power);
    glUniform4i(f->uMatSource, rs[D3DRS_DIFFUSEMATERIALSOURCE], rs[D3DRS_AMBIENTMATERIALSOURCE],
                rs[D3DRS_SPECULARMATERIALSOURCE], rs[D3DRS_EMISSIVEMATERIALSOURCE]);
    int n = 0;
    GLint type[MAX_LIGHTS];
    float ld[MAX_LIGHTS][4], ls[MAX_LIGHTS][4], la[MAX_LIGHTS][4], lp[MAX_LIGHTS][3], ldir[MAX_LIGHTS][3], att[MAX_LIGHTS][4], spot[MAX_LIGHTS][3];
    if (rs[D3DRS_LIGHTING])
        for (int i = 0; i < MAX_LIGHTS; i++) {
            if (!dev->lightOn[i]) continue;
            const D3DLIGHT9& l = dev->lights[i];
            type[n] = l.Type;
            memcpy(ld[n], &l.Diffuse, 16); memcpy(ls[n], &l.Specular, 16); memcpy(la[n], &l.Ambient, 16);
            XformPoint(dev->view, l.Position, lp[n]);
            XformDir(dev->view, l.Direction, ldir[n]);
            att[n][0] = l.Attenuation0; att[n][1] = l.Attenuation1; att[n][2] = l.Attenuation2; att[n][3] = l.Range;
            spot[n][0] = cosf(l.Theta * 0.5f); spot[n][1] = cosf(l.Phi * 0.5f); spot[n][2] = l.Falloff;
            n++;
        }
    glUniform1i(f->uNumLights, n);
    if (n) {
        glUniform1iv(f->uLightType, n, type);
        glUniform4fv(f->uLightDiffuse, n, &ld[0][0]);
        glUniform4fv(f->uLightSpecular, n, &ls[0][0]);
        glUniform4fv(f->uLightAmbient, n, &la[0][0]);
        glUniform3fv(f->uLightPos, n, &lp[0][0]);
        glUniform3fv(f->uLightDir, n, &ldir[0][0]);
        glUniform4fv(f->uLightAtt, n, &att[0][0]);
        glUniform3fv(f->uLightSpot, n, &spot[0][0]);
    }

    GLint texIndex[4], texXform[4], texProj[4], kind[4], cop[4], aop[4], res[4], carg[4][3], aarg[4][3];
    float konst[4][4];
    for (int s = 0; s < MAX_STAGES; s++) {
        const DWORD* t = dev->tss[s];
        texIndex[s] = (GLint)t[D3DTSS_TEXCOORDINDEX];
        DWORD ttf = t[D3DTSS_TEXTURETRANSFORMFLAGS];
        texXform[s] = (GLint)(ttf & ~D3DTTFF_PROJECTED);
        texProj[s] = (ttf & D3DTTFF_PROJECTED) ? (GLint)(ttf & ~D3DTTFF_PROJECTED) : 0;
        kind[s] = in.texKind[s];
        cop[s] = (GLint)t[D3DTSS_COLOROP]; aop[s] = (GLint)t[D3DTSS_ALPHAOP]; res[s] = (GLint)t[D3DTSS_RESULTARG];
        carg[s][0] = t[D3DTSS_COLORARG1]; carg[s][1] = t[D3DTSS_COLORARG2]; carg[s][2] = t[D3DTSS_COLORARG0];
        aarg[s][0] = t[D3DTSS_ALPHAARG1]; aarg[s][1] = t[D3DTSS_ALPHAARG2]; aarg[s][2] = t[D3DTSS_ALPHAARG0];
        Color(t[D3DTSS_CONSTANT], konst[s]);
    }
    glUniform1iv(f->uTexIndex, 4, texIndex);
    glUniform1iv(f->uTexInSize, 4, in.texInSize);
    glUniform1iv(f->uTexXform, 4, texXform);
    glUniformMatrix4fv(f->uTexMatrix, 4, GL_FALSE, &dev->texMatrix[0].m[0][0]);
    glUniform1iv(f->uTexKind, 4, kind);
    glUniform1iv(f->uTexProj, 4, texProj);
    glUniform1iv(f->uColorOp, 4, cop);
    glUniform1iv(f->uAlphaOp, 4, aop);
    glUniform1iv(f->uResultArg, 4, res);
    glUniform3iv(f->uColorArg, 4, &carg[0][0]);
    glUniform3iv(f->uAlphaArg, 4, &aarg[0][0]);
    glUniform4fv(f->uStageConst, 4, &konst[0][0]);
    Color(rs[D3DRS_TEXTUREFACTOR], c);
    glUniform4fv(f->uTFactor, 1, c);
    glUniform1i(f->uAlphaFunc, rs[D3DRS_ALPHATESTENABLE] ? (GLint)rs[D3DRS_ALPHAFUNC] : D3DCMP_ALWAYS);
    glUniform1f(f->uAlphaRef, (float)(rs[D3DRS_ALPHAREF] & 0xff));
    // D3D: table (pixel) fog if FOGTABLEMODE is set, else vertex fog; neither = the factor in the specular alpha
    DWORD fogMode = rs[D3DRS_FOGTABLEMODE] != D3DFOG_NONE ? rs[D3DRS_FOGTABLEMODE] : rs[D3DRS_FOGVERTEXMODE];
    glUniform1i(f->uFogOn, rs[D3DRS_FOGENABLE] != 0);
    glUniform1i(f->uFogMode, (GLint)fogMode);
    glUniform3f(f->uFogParams, AsFloat(rs[D3DRS_FOGSTART]), AsFloat(rs[D3DRS_FOGEND]), AsFloat(rs[D3DRS_FOGDENSITY]));
    Color(rs[D3DRS_FOGCOLOR], c);
    glUniform4fv(f->uFogColor, 1, c);
    glUniform1i(f->uSpecularAdd, rs[D3DRS_SPECULARENABLE] != 0);
}

} // namespace d3d
} // namespace port

// The game's RenderWare plugin API (rpskin.h, rphanim.h, rtanim.h, rpmatfx.h, rpuvanim.h, rpanisot.h, rtquat.h) on
// librw's plugins. Prototypes: include/rw_api.h.
#include <math.h>
#include <string.h>

#include <vector>

#include <windows.h>
#include <d3d9.h>

#include "rw_api.h"
#include "RpAtomic.h"
#include "RpGeometry.h"
#include "RpMaterial.h"
#include "RpHAnimHierarchy.h"
#include "RtAnimAnimation.h"
#include "RtAnimInterpolatorInfo.h"
#include "RwTexture.h"
#include "RwStream.h"
#include "IKBone.h"  // RtQuat
#include "rwport_base.h"

static rw::Atomic* A(RpAtomic* a) { return (rw::Atomic*)a; }
static rw::Geometry* G(RpGeometry* g) { return (rw::Geometry*)g; }
static rw::Material* M(const RpMaterial* m) { return (rw::Material*)m; }
static rw::HAnimHierarchy* H(RpHAnimHierarchy* h) { return (rw::HAnimHierarchy*)h; }

// ---- anisotropy (rpanisot.h): one byte in each texture, the maximum anisotropy RwD3D9SetTexture sets for it ----
static int32_t gAnisotOffset = -1;  // 0xd26128
static void* AnisotCtor(void* tex, int32_t offset, int32_t) {
    *((int8_t*)tex + offset) = 1;
    return tex;
}
static void* AnisotCopy(void* dst, void* src, int32_t offset, int32_t) {
    *((int8_t*)dst + offset) = *((int8_t*)src + offset);
    return dst;
}
RwBool RpAnisotPluginAttach() {
    gAnisotOffset = rw::Texture::registerPlugin(1, 0x0116 /* rwID_ANISOTPLUGIN */, AnisotCtor, nullptr, AnisotCopy);
    return gAnisotOffset >= 0;
}
// the device's limit (D3DCAPS9.MaxAnisotropy); 1 without a device
RwInt8 RpAnisotGetMaxSupportedMaxAnisotropy() {
    const D3DCAPS9* caps = (const D3DCAPS9*)RwD3D9GetCaps();
    int n = caps && caps->MaxAnisotropy ? (int)caps->MaxAnisotropy : 1;
    return (RwInt8)(n > 127 ? 127 : n);
}
RwTexture* RpAnisotTextureSetMaxAnisotropy(RwTexture* t, RwInt8 v) {
    if (gAnisotOffset >= 0) *((int8_t*)t + gAnisotOffset) = v;
    return t;
}
RwInt8 RpAnisotTextureGetMaxAnisotropy(RwTexture* t) { return gAnisotOffset >= 0 ? *((int8_t*)t + gAnisotOffset) : 1; }
// for RwD3D9SetTexture (rw_internals.cpp): the texture's value, or -1 without the plugin
int PortTextureMaxAnisotropy(RwTexture* t) { return gAnisotOffset > 0 ? (unsigned char)*((int8_t*)t + gAnisotOffset) : -1; }

// ---- MatFX (rpmatfx.h): the effect values are librw's (rpMATFXEFFECTENVMAP 2 ...) ----
// The game reads RW's material data directly: *(RwTexture***)(material + 0xd266ac's offset) is RW's
// rpMatFXMaterialData, whose second pointer is effect 0's environment map texture (0x5f2xxx, 0x5f3620, 0x5f5d90:
// `[1]` after RpMatFXMaterialGetEffects == rpMATFXEFFECTENVMAP). librw's MatFX has another layout, so the offset
// the game gets is a port plugin's: a pointer to its own next two fields, RW's order (frame, texture), copied from
// librw's MatFX after a stream read and by the setters below.
extern int gMatFxMaterialPluginOffset;  // 0xd266ac: RW's MatFX material plugin offset (src/render/CustomPipelines.cpp)
namespace {
struct PortMatFXView {
    void* self;  // -> frame
    rw::Frame* frame;
    rw::Texture* texture;
};
int32_t gMatFXViewOffset = -1;
PortMatFXView& MatFXView(rw::Material* m) { return *(PortMatFXView*)((uint8_t*)m + gMatFXViewOffset); }
void* MatFXViewCtor(void* o, int32_t off, int32_t) {
    PortMatFXView& v = *(PortMatFXView*)((uint8_t*)o + off);
    v.self = &v.frame;
    v.frame = nullptr;
    v.texture = nullptr;
    return o;
}
void* MatFXViewCopy(void* dst, void* src, int32_t off, int32_t) {
    PortMatFXView& d = *(PortMatFXView*)((uint8_t*)dst + off);
    const PortMatFXView& s = *(const PortMatFXView*)((uint8_t*)src + off);
    d.self = &d.frame;
    d.frame = s.frame;
    d.texture = s.texture;
    return dst;
}
void MatFXViewRefresh(rw::Material* m) {
    if (gMatFXViewOffset < 0 || !m) return;
    PortMatFXView& v = MatFXView(m);
    rw::MatFX* fx = rw::MatFX::get(m);
    int i = fx ? fx->getEffectIndex(rw::MatFX::ENVMAP) : -1;
    v.frame = i >= 0 ? fx->fx[i].env.frame : nullptr;
    v.texture = i >= 0 ? fx->fx[i].env.tex : nullptr;
}
void MatFXViewAfterRead(void* o, int32_t, int32_t) { MatFXViewRefresh((rw::Material*)o); }
}  // namespace
// RpMatFXPluginAttach (rwapi.cpp) calls this after librw's MatFX plugin
void PortRegisterMatFXView() {
    if (gMatFXViewOffset >= 0) return;
    const uint32_t id = 0x00fffe00 | 0x20;  // a port plugin id (rwapi.cpp kPortPluginVendor)
    gMatFXViewOffset = rw::Material::registerPlugin(sizeof(PortMatFXView), id, MatFXViewCtor, nil, MatFXViewCopy);
    rw::Material::setStreamAlwaysCallback(id, MatFXViewAfterRead);
    gMatFxMaterialPluginOffset = gMatFXViewOffset;
}
RpMaterial* RpMatFXMaterialSetEffects(RpMaterial* m, RpMatFXMaterialFlags flags) {
    rw::MatFX::setEffects(M(m), (uint32_t)flags);
    MatFXViewRefresh(M(m));
    return m;
}
RpMaterial* RpMatFXMaterialSetEnvMapCoefficient(RpMaterial* m, RwReal coef) {
    rw::MatFX* fx = rw::MatFX::get(M(m));
    if (fx) fx->setEnvCoefficient(coef);
    return m;
}
RpMaterial* RpMatFXMaterialSetEnvMapFrame(RpMaterial* m, RwFrame* f) {
    rw::MatFX* fx = rw::MatFX::get(M(m));
    if (fx) fx->setEnvFrame((rw::Frame*)f);
    MatFXViewRefresh(M(m));
    return m;
}
RwBool RpMatFXAtomicQueryEffects(RpAtomic* a) { return rw::MatFX::getEffects(A(a)); }

// ---- UV animation (rpuvanim.h) ----
RwBool RpMaterialUVAnimExists(const RpMaterial* m) { return rw::UVAnim::exists(M(m)); }
RpMaterial* RpMaterialUVAnimAddAnimTime(RpMaterial* m, RwReal dt) {
    rw::UVAnim::addTime(M(m), dt);
    return (RpMaterial*)m;
}
RpMaterial* RpMaterialUVAnimApplyUpdate(RpMaterial* m) {
    rw::UVAnim::applyUpdate(M(m));
    return m;
}

// ---- skin (rpskin.h). RW's arrays: 4 weights (floats) and 4 bone indices (bytes) a vertex, the inverse bone
// matrices as RwMatrix (16 floats); librw keeps the same three arrays. ----
RpSkin* RpSkinCreate(RwUInt32 numVertices, RwUInt32 numBones, RwMatrixWeights* weights, RwUInt32* indices,
                     RwMatrix* inverseMatrices) {
    rw::Skin* s = rwNewT(rw::Skin, 1, rw::MEMDUR_EVENT | rw::ID_SKIN);
    s->init((int32_t)numBones, (int32_t)numBones, (int32_t)numVertices);
    memcpy(s->weights, weights, numVertices * 16);
    memcpy(s->indices, indices, numVertices * 4);
    memcpy(s->inverseMatrices, inverseMatrices, numBones * 64);
    s->findNumWeights((int32_t)numVertices);
    s->findUsedBones((int32_t)numVertices);
    return (RpSkin*)s;
}
RpGeometry* RpSkinGeometrySetSkin(RpGeometry* g, RpSkin* s) {
    rw::Skin::set(G(g), (rw::Skin*)s);
    return g;
}
// librw has one skin pipeline a platform: the type (generic, MatFX, toon) does not pick another
RpAtomic* RpSkinAtomicSetType(RpAtomic* a, RpSkinType type) {
    rw::Skin::setPipeline(A(a), (int32_t)type);
    return a;
}
const RwUInt32* RpSkinGetVertexBoneIndices(RpSkin* s) { return (const RwUInt32*)((rw::Skin*)s)->indices; }

// ---- HAnim (rphanim.h) ----
RwBool RpHAnimFrameSetHierarchy(RwFrame* f, RpHAnimHierarchy* h) {
    rw::HAnimData::get((rw::Frame*)f)->hierarchy = H(h);
    return 1;
}
// a hierarchy with the other's nodes (ids, flags), its own matrices and interpolator
RpHAnimHierarchy* RpHAnimHierarchyCreateFromHierarchy(RpHAnimHierarchy* parent, RpHAnimHierarchyFlag flags,
                                                       RwInt32 maxKeyFrameSize) {
    rw::HAnimHierarchy* p = H(parent);
    std::vector<int32_t> nodeFlags(p->numNodes), ids(p->numNodes);
    for (int32_t i = 0; i < p->numNodes; i++) {
        nodeFlags[i] = p->nodeInfo[i].flags;
        ids[i] = p->nodeInfo[i].id;
    }
    rw::HAnimHierarchy* h = rw::HAnimHierarchy::create(p->numNodes, nodeFlags.data(), ids.data(), (int32_t)flags,
                                                       maxKeyFrameSize);
    if (!h) return nullptr;
    h->parentFrame = p->parentFrame;
    h->parentHierarchy = p;
    for (int32_t i = 0; i < p->numNodes; i++) h->nodeInfo[i].frame = p->nodeInfo[i].frame;
    return (RpHAnimHierarchy*)h;
}
// the standard key frames: interpolated {key frame 1, key frame 2, q, t}, animation {prev, time, q, t}
static rw::HAnimInterpFrame* IF(void* p) { return (rw::HAnimInterpFrame*)p; }
static rw::HAnimKeyFrame* KF(void* p) { return (rw::HAnimKeyFrame*)p; }
void RpHAnimKeyFrameBlend(void* out, void* in1, void* in2, RwReal alpha) {
    IF(out)->q = rw::slerp(IF(in1)->q, IF(in2)->q, alpha);
    IF(out)->t = rw::lerp(IF(in1)->t, IF(in2)->t, alpha);
}
void RpHAnimKeyFrameAdd(void* out, void* in1, void* in2) {
    IF(out)->q = rw::mult(IF(in1)->q, IF(in2)->q);
    IF(out)->t = rw::add(IF(in1)->t, IF(in2)->t);
}
// frame = start^-1 * frame (rotation), frame - start (translation)
void RpHAnimKeyFrameMulRecip(void* frame, void* start) {
    KF(frame)->q = rw::mult(rw::inv(KF(start)->q), KF(frame)->q);
    KF(frame)->t = rw::sub(KF(frame)->t, KF(start)->t);
}
// the stream form (rphanim's): time, q, t, then the previous frame as a byte offset in 0x24-byte file frames
RtAnimAnimation* RpHAnimKeyFrameStreamRead(RwStream* s, RtAnimAnimation* anim) {
    rw::Animation* a = (rw::Animation*)anim;
    rw::HAnimKeyFrame* f = (rw::HAnimKeyFrame*)a->keyframes;
    for (int32_t i = 0; i < a->numFrames; i++) {
        f[i].time = s->impl->readF32();
        s->impl->read32(&f[i].q, 16);
        s->impl->read32(&f[i].t, 12);
        f[i].prev = &f[s->impl->readI32() / 0x24];
    }
    return anim;
}
RwBool RpHAnimKeyFrameStreamWrite(const RtAnimAnimation* anim, RwStream* s) {
    const rw::Animation* a = (const rw::Animation*)anim;
    rw::HAnimKeyFrame* f = (rw::HAnimKeyFrame*)a->keyframes;
    for (int32_t i = 0; i < a->numFrames; i++) {
        s->impl->writeF32(f[i].time);
        s->impl->write32(&f[i].q, 16);
        s->impl->write32(&f[i].t, 12);
        s->impl->writeI32((int32_t)(f[i].prev - f) * 0x24);
    }
    return 1;
}
RwInt32 RpHAnimKeyFrameStreamGetSize(const RtAnimAnimation* anim) {
    return ((const rw::Animation*)anim)->numFrames * 0x24;
}

// ---- RtAnim (rtanim.h): librw's animation system. A scheme's stream callbacks take RW's types: librw calls a
// thunk with its own, one thunk a scheme from a fixed pool. ----
RwBool RtAnimInitialize() { return 1; }  // librw's animations need no global state
namespace {
const int kMaxSchemes = 8;
RtAnimInterpolatorInfo gSchemes[kMaxSchemes];
int gNumSchemes;
RwStream Wrap(rw::Stream* s) {
    RwStream w = {};
    w.type = rwSTREAMCUSTOM;
    w.impl = s;
    return w;
}
template <int N> void ReadThunk(rw::Stream* s, rw::Animation* a) {
    RwStream w = Wrap(s);
    gSchemes[N].keyFrameStreamReadCB(&w, (RtAnimAnimation*)a);
}
template <int N> void WriteThunk(rw::Stream* s, rw::Animation* a) {
    RwStream w = Wrap(s);
    gSchemes[N].keyFrameStreamWriteCB((const RtAnimAnimation*)a, &w);
}
template <int N> uint32_t SizeThunk(rw::Animation* a) { return (uint32_t)gSchemes[N].keyFrameStreamGetSizeCB((const RtAnimAnimation*)a); }
struct SchemeThunks {
    void (*read)(rw::Stream*, rw::Animation*);
    void (*write)(rw::Stream*, rw::Animation*);
    uint32_t (*size)(rw::Animation*);
};
const SchemeThunks kSchemeThunks[kMaxSchemes] = {
    {ReadThunk<0>, WriteThunk<0>, SizeThunk<0>}, {ReadThunk<1>, WriteThunk<1>, SizeThunk<1>},
    {ReadThunk<2>, WriteThunk<2>, SizeThunk<2>}, {ReadThunk<3>, WriteThunk<3>, SizeThunk<3>},
    {ReadThunk<4>, WriteThunk<4>, SizeThunk<4>}, {ReadThunk<5>, WriteThunk<5>, SizeThunk<5>},
    {ReadThunk<6>, WriteThunk<6>, SizeThunk<6>}, {ReadThunk<7>, WriteThunk<7>, SizeThunk<7>}};
}  // namespace
// The key frame sizes are the caller's: a scheme whose frames hold pointers must size them by type on 64-bit.
RwBool RtAnimRegisterInterpolationScheme(RtAnimInterpolatorInfo* info) {
    if (gNumSchemes == kMaxSchemes) {
        GTA_PORT_TODO("rw: more than 8 animation schemes (rwapi_plugins.cpp kMaxSchemes)");
        return 0;
    }
    int n = gNumSchemes++;
    gSchemes[n] = *info;
    rw::AnimInterpolatorInfo* r = rwNewT(rw::AnimInterpolatorInfo, 1, rw::MEMDUR_GLOBAL);
    r->id = info->typeID;
    r->interpKeyFrameSize = info->interpKeyFrameSize;
    r->animKeyFrameSize = info->animKeyFrameSize;
    r->customDataSize = info->customDataSize;
    r->applyCB = info->keyFrameApplyCB;
    r->blendCB = info->keyFrameBlendCB;
    r->interpCB = info->keyFrameInterpolateCB;
    r->addCB = info->keyFrameAddCB;
    r->mulRecipCB = info->keyFrameMulRecipCB;
    r->streamRead = info->keyFrameStreamReadCB ? kSchemeThunks[n].read : nullptr;
    r->streamWrite = info->keyFrameStreamWriteCB ? kSchemeThunks[n].write : nullptr;
    r->streamGetSize = info->keyFrameStreamGetSizeCB ? kSchemeThunks[n].size : nullptr;
    rw::AnimInterpolatorInfo::registerInterp(r);
    return 1;
}

// ---- quaternions (rtquat.h): RtQuat is {x, y, z, w} as librw's Quat ----
// The rotation of `angle` degrees about `axis`, combined with the quaternion: replace, before (q * r) or after
// (r * q).
RtQuat* RtQuatRotate(RtQuat* q, const RwV3d* axis, RwReal angle, RwOpCombineType combine) {
    rw::Quat r = rw::Quat::rotation(angle * (float)M_PI / 180.0f, *(const rw::V3d*)axis);
    rw::Quat* cur = (rw::Quat*)q;
    switch (combine) {
    case rwCOMBINEREPLACE: *cur = r; break;
    case rwCOMBINEPRECONCAT: *cur = rw::mult(*cur, r); break;
    case rwCOMBINEPOSTCONCAT: *cur = rw::mult(r, *cur); break;
    }
    return q;
}

// Boundary: unproven (objmap low confidence). Class run 0x4d89a0-0x4d9350: CAnimBlendAssociation (16 of 20 in the second half; 3 of 9 in the first), with CAnimBlendSequence (0x4d8a20) and CAnimBlendHierarchy (0x4d8aa0) functions inline. Named by dominant class.
// 0x4d8050-0x4d9422: trivial functions.
#include "BaseModelInfo.h"
#include "AnimStaticAssoc.h"
#include "AnimBlendHierarchy.h"
#include "AnimBlendAssoc.h"
#include "AnimBlendNode.h"
#include "AnimBlendClumpData.h"
#include "AnimManager.h"
#include "AnimBlendAssocGroup.h"
#include "RpAtomic.h"
#include "rw_api.h"
#include "AnimBlendAggregate.h"
#include "Hash.h"
#include "ModelInfoClasses.h"
#include "RwHelpers.h"
#include "RwSkinLights.h"
#include "AnimBlendAssociation.h"

// ---- static associations and association groups (exe bring-up). Static association (0x14,
// vtable 0x8a6278): node count +4, anim id +6, group +8, flags +0xa, nodes +0xc (sequence per
// clump frame), hierarchy +0x10. Group (0x14): block +0, associations +4, count +8, first anim id
// +0xc, group id +0x10. Clump anim data (plugin 0xbd6f4c, 0x14): frame count +8, frames +0x10
// (0x18 each: flags +0, position +4, frame / key +0x10, node id +0x14).



// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.


// clears the hash and the sequence pointer of an animation hierarchy (CAnimBlendHierarchy, +0x0 and +0x4)
// 0x4d89a0
CAnimBlendHierarchy* Func_4d89a0(CAnimBlendHierarchy* p0) {
    p0->hash = 0;
    p0->seqs = 0;
    return p0;
}


// unlinks a {next, prev} list link
// 0x4d89c0
void UnlinkAnimLink_4d89c0(void** link) {
    if (link[1])
        *(void**)link[1] = link[0];
    if (link[0])
        ((void**)link[0])[1] = link[1];
    link[0] = 0;
    link[1] = 0;
}


// 0x4d89f0
void CAnimBlendAssociation::Func_4d89f0(CAnimBlendNode* n) { nodes = n; }


// 0x4d8a10
void CAnimBlendAssociation::Func_4d8a10(CAnimBlendHierarchy* h) { hier = h; }


// 0x4d8a20
char CAnimBlendSequence::Func_4d8a20(int a0) { return (a0 & flags) != 0; }


// 0x4d8aa0
CAnimBlendSequence* CAnimBlendHierarchy::Func_4d8aa0(int a0) { return seqs + a0; }


// 0x4d8ad0
char CAnimBlendAssociation::Func_4d8ad0(int mask) { return (mask & flags) != 0; }

// 0x4d8b10 target: ??0CAnimBlendStaticAssociation@@QAE@XZ
CAnimBlendStaticAssociation::CAnimBlendStaticAssociation() {
    animId = -1;
    groupId = -1;
    flags = 0;
    nodes = 0;
    hier = 0;
}


// 0x4d8b40
void CAnimBlendStaticAssociation::AllocateNodes(int n) {
    nodes = (CAnimBlendSequence**)RwMalloc(n * sizeof(CAnimBlendSequence*), 0);
    for (int i = 0; i < n; i++)
        nodes[i] = 0;
}


// 0x4d8be0
void CAnimBlendAssociation::AllocateAnimBlendNodeArray(int n) {
    nodes = (CAnimBlendNode*)RwMallocAlign(((n * sizeof(CAnimBlendNode) - 1u >> 6) + 1) * 0x40, 0x40, 0);
    for (int i = 0; i < n; i++)
        nodes[i].Init();
}


// 0x4d8c40
void CAnimBlendAssociation::ReferenceAnimBlock() {
    if (Func_4d8ad0(0x4000))
        return;
    CAnimManager::AddAnimBlockRef(hier->block);
    flags |= 0x4000;
}


// current time, wrapped (looped) or clamped to the length; every node finds its key frame
// 0x4d8c70
void CAnimBlendAssociation::SetCurrentTime(float t) {
    currentTime = t;
    if (hier->totalTime <= t) {
        if (flags & 2) {
            while (hier->totalTime <= currentTime)
                currentTime -= hier->totalTime;
        } else
            currentTime = hier->totalTime;
    }
    CAnimManager::UncompressAnimation(hier);
    if (hier->field_b) {
        for (int i = 0; i < numNodes; i++)
            if (nodes[i].seq)
                nodes[i].SetupKeyFrameCompressed();
    } else {
        for (int i = 0; i < numNodes; i++)
            if (nodes[i].seq)
                nodes[i].FindKeyFrame(currentTime);
    }
}


// the same relative time as other
// 0x4d8d40
void CAnimBlendAssociation::SyncAnimation(CAnimBlendAssociation* other) {
    float t = other->currentTime / other->hier->totalTime;
    t = t * hier->totalTime;
    SetCurrentTime(t);
}


// 0x4d8d70
CAnimBlendNode* CAnimBlendAssociation::GetNode(int i) { return &nodes[i]; }


// 0x4d8d90
void CAnimBlendAssociation::Start(float t) {
    flags |= 1;
    SetCurrentTime(t);
}


// 0x4d8db0
void CAnimBlendAssociation::SetBlendTo(float target, float rate) { blendDelta = (target - blendAmount) * rate; }


// 0x4d8dd0
void CAnimBlendAssociation::SetBlend(float amount, float delta) {
    blendAmount = amount;
    blendDelta = delta;
}


// 0x4d8df0
void CAnimBlendAssociation::SetDeleteCallback(void (*cb)(CAnimBlendAssociation*, void*), CTaskSimple* data) {
    callback = 2;
    callbackFn = cb;
    callbackData = (void*)data;
}


// 0x4d8e10
void CAnimBlendAssociation::SetFinishCallback(void (*cb)(CAnimBlendAssociation*, void*), CTaskSimple* data) {
    callback = 1;
    callbackFn = cb;
    callbackData = (void*)data;
}

// 0x4d8e30
CAnimBlendStaticAssociation::~CAnimBlendStaticAssociation() {
    if (nodes)
        RwFree(nodes);
}

// one node per clump frame: the sequence animating it (by bone tag or name)
// 0x4d8e50
void CAnimBlendStaticAssociation::Init(RwObject* clump, CAnimBlendHierarchy* h) {
    if (!clump) {
        hier = h;
        return;
    }
    CAnimBlendClumpData* data = *RWPLUGINOFFSET(CAnimBlendClumpData*, clump, gPluginAnim);
    int n = (short)data->numFrames;
    numNodes = (short)n;
    nodes = (CAnimBlendSequence**)RwMalloc(n * sizeof(CAnimBlendSequence*), 0);
    for (int i = 0; i < n; i++)
        nodes[i] = 0;
    hier = h;
    for (int i = 0; i < h->numSeqs; i++) {
        CAnimBlendSequence* s = &h->seqs[i];
        CAnimBlendFrameData* f = (s->flags >> 4 & 1) ? FindFrameFromBoneId(clump, (short)s->hash)
                                                     : FindFrameFromNameKey(clump, s->hash);
        if (f && s->numFrames > 0)
            nodes[f - data->frames] = s;
    }
}


// ~CAnimBlendAssociation: nodes freed, unlinked from the clump's list, block reference dropped
// (the deleting destructor 0x4d92c0 is generated)
// 0x4d8f40
CAnimBlendAssociation::~CAnimBlendAssociation() {
    if (nodes)
        RwFreeAlign(nodes);
    // unlink through a pointer to the link: with the
    // stores written as this->link[..] the flags load below moves above them
    void** l = link;
    if (l[1])
        *(void**)l[1] = l[0];
    if (l[0])
        ((void**)l[0])[1] = l[1];
    l[0] = 0;
    l[1] = 0;
    // flag 0x4000 through a shifted copy: the original shifts the word (shr ax,0xe; test al,1)
    unsigned short f = flags;
    unsigned char b = f >> 14;
    if (b & 1)
        CAnimManager::RemoveAnimBlockRef(hier->block);
}


// 0x4d8fa0 target: ?Init@CAnimBlendAssociation@@QAEXPAURwObject@@PAVCAnimBlendHierarchy@@@Z
void CAnimBlendAssociation::Init(RwObject* clump, CAnimBlendHierarchy* h) {
    CAnimBlendClumpData* data = *RWPLUGINOFFSET(CAnimBlendClumpData*, clump, gPluginAnim);
    int count = (short)data->numFrames;
    numNodes = (short)count;
    nodes = (CAnimBlendNode*)RwMallocAlign(((count * sizeof(CAnimBlendNode) - 1u >> 6) + 1) * 0x40, 0x40, 0);
    for (int i = 0; i < count; ++i)
        nodes[i].Init();
    for (int i = 0; i < numNodes; ++i)
        nodes[i].assoc = this;
    hier = h;
    for (int i = 0; i < h->numSeqs; ++i) {
        CAnimBlendSequence* seq = &h->seqs[i];
        CAnimBlendFrameData* frame = seq->flags & 0x10 ? FindFrameFromBoneId(clump, (short)seq->hash) : FindFrameFromNameKey(clump, seq->hash);
        if (frame && seq->numFrames > 0)
            nodes[frame - data->frames].seq = seq;
    }
}


// copies another association's anim, flags, ids and nodes (the nodes then point here)
// 0x4d90c0 target: ?Init@CAnimBlendAssociation@@QAEXAAV1@@Z
void CAnimBlendAssociation::Init(CAnimBlendAssociation& o) {
    hier = o.hier;
    numNodes = o.numNodes;
    int n = numNodes;
    flags = o.flags;
    animId = o.animId;
    groupId = o.groupId;
    nodes = (CAnimBlendNode*)RwMallocAlign(((n * sizeof(CAnimBlendNode) - 1u >> 6) + 1) * 0x40, 0x40, 0);
    for (int i = 0; i < n; i++)
        nodes[i].Init();
    for (int i = 0; i < numNodes; i++) {
        nodes[i] = o.nodes[i];
        nodes[i].assoc = this;
    }
}


// the scalar deleting destructor of CAnimBlendStaticAssociation (nothing in the exe calls it and the vtable
// slot is the vector one below, so the compiler would not emit it: written out)
// 0x4d9240
CAnimBlendStaticAssociation* CAnimBlendStaticAssociation::Func_4d9240(unsigned f) {
    this->CAnimBlendStaticAssociation::~CAnimBlendStaticAssociation();
    if (f & 1)
        operator delete(this);
    return this;
}

// 0x4d9280 target: ??0CAnimBlendStaticAssociation@@QAE@PAURwObject@@PAVCAnimBlendHierarchy@@@Z
CAnimBlendStaticAssociation::CAnimBlendStaticAssociation(RwObject* clump, CAnimBlendHierarchy* h) {
    animId = -1;
    groupId = -1;
    flags = 0;
    nodes = 0;
    Init(clump, h);
}

// 0x4d92c0 target: ??_GCAnimBlendAssociation@@UAEPAXI@Z

// CAnimBlendStaticAssociation(clump, hierarchy)


// 0x4d92f0 target: ??0CAnimBlendAssociation@@QAE@PAURwObject@@PAVCAnimBlendHierarchy@@@Z
CAnimBlendAssociation::CAnimBlendAssociation(RwObject* clump, CAnimBlendHierarchy* h)
    : groupId(-1), nodes(0), blendAmount(1.0f), blendDelta(0.0f), currentTime(0.0f), speed(1.0f), timeStep(0.0f),
      animId(-1), flags(0), callback(0) {
    // the link is cleared through a pointer: direct
    // member stores get scheduled before the vtable store
    void** l = link;
    l[0] = 0;
    l[1] = 0;
    Init(clump, h);
}


// CAnimBlendAssociation(CAnimBlendAssociation&): a copy that references the anim block
// 0x4d9350 target: ??0CAnimBlendAssociation@@QAE@AAV0@@Z
CAnimBlendAssociation::CAnimBlendAssociation(CAnimBlendAssociation& o)
    : nodes(0), blendAmount(1.0f), blendDelta(0.0f), currentTime(0.0f), speed(1.0f), timeStep(0.0f), callback(0) {
    void** l = link; // cleared through a pointer: see 0x4d92f0
    l[0] = 0;
    l[1] = 0;
    Init(o);
    ReferenceAnimBlock();
}

#pragma once
// CAnimBlendAssociation (RTTI, vtable 0x8a6280): one playing animation of a clump, 0x3c bytes (the
// 0x4d92f0 / 0x4d93c0 constructors allocate sizeof(CAnimBlendAssociation) and match). Field names are the
// ones the matched code in unit_4d9422.cpp uses, paired by offset with gta-reversed AnimBlendAssociation.h.
// Replaces the copies CAnimBlendAssoc_4da (unit_4d9422.cpp), CUnk_4d8050_775 (unit_768cb0.cpp) and CAnimAssoc.
struct CAnimBlendNode_4da;
struct CAnimHier_4da;
struct CStaticAssoc_4da;
class CAnimBlendAssociation {
public:
    void* vtbl;                                        // +0x0
    void* link[2];                                     // +0x4: next, prev (the clump's association list)
    short numNodes, groupId;                           // +0xc, +0xe
    CAnimBlendNode_4da* nodes;                         // +0x10
    CAnimHier_4da* hier;                               // +0x14
    float blendAmount, blendDelta;                     // +0x18, +0x1c
    float currentTime, speed, timeStep;                // +0x20, +0x24, +0x28
    short animId;                                      // +0x2c
    unsigned short flags;                              // +0x2e
    int callback;                                      // +0x30 callback type: 1 on finish, 2 on delete
    void (*callbackFn)(CAnimBlendAssociation*, void*); // +0x34
    void* callbackData;                                // +0x38

    CAnimBlendAssociation* Construct(CStaticAssoc_4da& s);                         // 0x4d93c0
    bool UpdateTime(float ts, float ratio);                                        // 0x4dba30
    bool UpdateBlend(float ts);                                                    // 0x4dbb00
    void SetDeleteCallback(void (*cb)(CAnimBlendAssociation*, void*), void* data); // 0x4d8df0
    void SetFinishCallback(void (*cb)(CAnimBlendAssociation*, void*), void* data); // 0x4d8e10
    void Func_4d8e10(void* cb, int data);                                          // 0x4d8e10 (callers' untyped view)
    void Init(CStaticAssoc_4da& s);
    void Start(float t);                          // 0x4d8d90
    void SyncAnimation(CAnimBlendAssociation* o); // 0x4d8d40
    void SetCurrentTime(float t);                 // 0x4d8c70
};
typedef char CAnimBlendAssociation_size_check[sizeof(CAnimBlendAssociation) == 0x3c || sizeof(void*) != 4 ? 1 : -1];

#pragma once
// CAnimBlendAssociation (RTTI, vtable 0x8a6280, one slot: the deleting destructor 0x4d92c0): one playing
// animation of a clump, 0x3c bytes. Field names are the ones the matched code uses, paired by offset with
// gta-reversed AnimBlendAssociation.h; method names from gta-reversed where the behaviour agrees.
// Replaces the copies CAnimBlendAssoc_4da (Animation/AnimBlendAggregate.cpp), CAnimBlendAssoc_4d8 (Animation/AnimBlendAssociation.cpp), the
// per-unit copy that WeaponProjectiles.cpp used to hold, CAnimAssoc, CAnimAssoc_4db, CVirtDel_4db, CAnimAssocDel_4e0
// and CWalkAssoc_687670 (the views that only existed to call the virtual destructor).
#include "AnimBlendNode.h"
#include "AnimBlendHierarchy.h"
#include <stddef.h>
#include <stdint.h>
class CAnimBlendStaticAssociation;
class CTaskSimple;
struct RwObject;
class CAnimBlendAssociation {
public:
    float GetBlendAmount() const { return blendAmount; }
    float GetTimeStep() const { return timeStep; }
    float GetAnimTime() { return currentTime; } // Android GetCurrentTime conflicts with the Win32 macro

    CAnimBlendAssociation(RwObject* clump, CAnimBlendHierarchy* h);        // 0x4d92f0
    CAnimBlendAssociation(CAnimBlendAssociation& o);         // 0x4d9350
    explicit CAnimBlendAssociation(CAnimBlendStaticAssociation& s); // 0x4d93c0
    virtual ~CAnimBlendAssociation();                        // 0x4d8f40 (deleting: 0x4d92c0)

    void* link[2];                                     // +0x4: next, prev (the clump's association list)
    short numNodes, groupId;                           // +0xc, +0xe
    CAnimBlendNode* nodes;                             // +0x10
    CAnimBlendHierarchy* hier;                                   // +0x14
    float blendAmount, blendDelta;                     // +0x18, +0x1c
    float currentTime, speed, timeStep;                // +0x20, +0x24, +0x28
    short animId;                                      // +0x2c
    unsigned short flags;                              // +0x2e
    int callback;                                      // +0x30 callback type: 1 on finish, 2 on delete
    void (*callbackFn)(CAnimBlendAssociation*, void*); // +0x34
    void* callbackData;                                // +0x38

    // the association that embeds the list node `l` (the lists of a clump hold the links, not the associations)
    static CAnimBlendAssociation* FromLink(void* l) { return (CAnimBlendAssociation*)((intptr_t)l - (intptr_t)offsetof(CAnimBlendAssociation, link)); }

    bool UpdateTime(float ts, float ratio);                                        // 0x4dba30
    bool UpdateBlend(float ts);                                                    // 0x4dbb00
    void UpdateTimeStep(float timeStep, float timeScale);                          // 0x4db9f0
    void SetDeleteCallback(void (*cb)(CAnimBlendAssociation*, void*), CTaskSimple* data); // 0x4d8df0
    void SetFinishCallback(void (*cb)(CAnimBlendAssociation*, void*), CTaskSimple* data); // 0x4d8e10
    void Init(RwObject* clump, CAnimBlendHierarchy* h);                                          // 0x4d8fa0
    void Init(CAnimBlendAssociation& o);                                           // 0x4d90c0
    void Init(CAnimBlendStaticAssociation& s);                                     // 0x4d9190
    void AllocateAnimBlendNodeArray(int n);                                        // 0x4d8be0
    void ReferenceAnimBlock();                                                     // 0x4d8c40
    void Start(float t);                                                           // 0x4d8d90
    void SyncAnimation(CAnimBlendAssociation* o);                                  // 0x4d8d40
    void SetCurrentTime(float t);                                                  // 0x4d8c70
    void SetBlendAmount(float amount);                                             // 0x4c14e0 blendAmount = amount (name from the Android source: AnimBlendAssociation.h; class by the float at +0x18 and the neighbours 0x4c14a0 / 0x4c1510, not by a caller)
    void SetBlendTo(float target, float rate);                                     // 0x4d8db0 blendDelta = (target - blendAmount) * rate
    void SetBlend(float amount, float delta);                                      // 0x4d8dd0
    CAnimBlendNode* GetNode(int i);                                                // 0x4d8d70
    void Func_4d89f0(CAnimBlendNode* n);                                           // 0x4d89f0 nodes = n
    void Func_4d8a10(CAnimBlendHierarchy* h);                                                // 0x4d8a10 hier = h
    char Func_4d8ad0(int mask);                                                    // 0x4d8ad0 flags test
    unsigned short Func_458120(unsigned short a0);                                 // 0x458120 flags |= a0 (returns a0)
    void Func_458130(unsigned short a0);                                           // 0x458130 flags &= ~a0
    float Func_458140();                                                           // 0x458140 blendAmount
    void Func_458150(float a0);                                                    // 0x458150 blendDelta = a0
    void Func_45f5d0(float a0);                                                    // 0x45f5d0 blendAmount = a0
    void Func_45f5e0(float a0);                                                    // 0x45f5e0 speed = a0
    float Func_45f5f0();                                                           // 0x45f5f0 speed
    float Func_45f600();                                                           // 0x45f600 currentTime
    int Func_45f610();                                                           // 0x45f610 animId
    int Func_45f620();                                                           // 0x45f620 groupId
    void Func_45f630();                                                            // 0x45f630 callback = 0
    void Func_4dd8b0(CAnimBlendNode* a0);                                                      // 0x4dd8b0 stores a0 at +0x10 (nodes; no caller)
    void Func_4dd9b0(short a0);                                                    // 0x4dd9b0 flags = a0 (no caller)
};
typedef char CAnimBlendAssociation_size_check[sizeof(CAnimBlendAssociation) == 0x3c || sizeof(void*) != 4 ? 1 : -1];

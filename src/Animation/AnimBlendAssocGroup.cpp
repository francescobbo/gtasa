// Boundary: unproven (objmap low confidence). Class run 0x4d8050-0x4d8850: CAnimBlendAssocGroup (11 of 11) plus the CAnimBlendStaticAssociation deleting dtor at 0x4d8050. Named by dominant class.
// 0x4d8050-0x4d9422: trivial functions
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
#ifdef GTA_PORT
#include <stdio.h>
#endif

// ---- static associations and association groups (exe bring-up). Static association (0x14,
// vtable 0x8a6278): node count +4, anim id +6, group +8, flags +0xa, nodes +0xc (sequence per
// clump frame), hierarchy +0x10. Group (0x14): block +0, associations +4, count +8, first anim id
// +0xc, group id +0x10. Clump anim data (plugin 0xbd6f4c, 0x14): frame count +8, frames +0x10
// (0x18 each: flags +0, position +4, frame / key +0x10, node id +0x14).


void InitFromModel_4d8(CAnimBlendStaticAssociation* a, CBaseModelInfo* mi, CAnimBlendHierarchy* h);
// the association of anim h for a temporary instance of model mi
static void InitFromModel_4d8(CAnimBlendStaticAssociation* a, CBaseModelInfo* mi, CAnimBlendHierarchy* h) {
    RwObject* clump = mi->CreateInstance();
    InitClumpAnimData(clump);
    a->Init(clump, h);
    RpAtomic* at = (RpAtomic*)GetFirstAtomic(((void*)clump));
    if (at && RpSkinGeometryGetSkin(at->geometry))
        RpClumpForAllAtomics((RpClump *)clump, AtomicRemoveAnimFromSkin, 0);
    RpClumpDestroy((RpClump *)clump);
}


// the vector deleting destructor of CAnimBlendStaticAssociation (generated)
// 0x4d8050 target: ??_ECAnimBlendStaticAssociation@@UAEPAXI@Z

// the deleting destructor of CAnimBlendAssociation (generated; its only vtable slot)


// ---- bulk pass (slice 3)
// associations without nodes yet get them for the clump
// 0x4d80b0
void CAnimBlendAssocGroup::InitMissingNodes(RwObject* clump) {
    for (int i = 0; i < numAssocs; i++)
        if (!assocs[i].nodes)
            assocs[i].Init(clump, assocs[i].hier);
}


// 0x4d80f0
void CAnimBlendAssocGroup::DestroyAssociations() {
    if (!assocs)
        return;
    delete[] assocs;
    assocs = 0;
    numAssocs = 0;
}

// the static association whose anim has name's key
// 0x4d8140 target: ?GetAnimation@CAnimBlendAssocGroup@@QAEPAVCAnimBlendStaticAssociation@@PBD@Z
CAnimBlendStaticAssociation* CAnimBlendAssocGroup::GetAnimation(const char* name) {
    unsigned h = HashKeyUpper(name);
    for (int i = 0; i < numAssocs; i++)
        if (assocs[i].hier->hash == h)
            return &assocs[i];
    return 0;
}


// ---- animation associations (exe bring-up). CAnimBlendAssociation (RTTI, vtable 0x8a6280, 0x3c):
// list link +4/+8, node count +0xc, group +0xe, nodes +0x10 (0x18 each), hierarchy +0x14, blend
// amount +0x18, blend delta +0x1c, current time +0x20, speed +0x24, time step +0x28, anim id +0x2c,
// flags +0x2e (1 playing, 2 looped, 0x20 movement, 0x4000 block referenced), callback +0x30.
// Node (0x18): theta +0, 1/sin theta +4, frame +8, previous frame +0xa, time left +0xc,
// sequence +0x10, association +0x14.

// 0x4d8190 target: ?GetAnimation@CAnimBlendAssocGroup@@QAEPAVCAnimBlendStaticAssociation@@H@Z
CAnimBlendStaticAssociation* CAnimBlendAssocGroup::GetAnimation(int id) { return &assocs[id - idOffset]; }


// a new association for the named anim (uncompressed first), 0 if none
// 0x4d81b0
CAnimBlendAssociation* CAnimBlendAssocGroup::CopyAnimationByName(const char* name) {
    CAnimBlendStaticAssociation* s = GetAnimation(name);
    if (s) {
        CAnimBlendHierarchy* hierarchy = s->hier;
        CAnimManager::UncompressAnimation(hierarchy);
        return new CAnimBlendAssociation(*s);
    }
    return 0;
}


// a new association for the group's anim id (0 if none); the anim is uncompressed first
// behavioural (the original has an EH frame for the new)
// 0x4d8260
CAnimBlendAssociation* CAnimBlendAssocGroup::CopyAnimation(int id) {
    CAnimBlendStaticAssociation* s = &assocs[id - idOffset];
    if (!s)
        return 0;
    CAnimBlendHierarchy* hierarchy = s->hier;
#ifdef GTA_PORT
    if (hierarchy < gAnimations || hierarchy >= gAnimations + 2500) { // diagnostic: a bad association (crash seen in the drive-by mission)
        fprintf(stderr, "[port] CopyAnimation: bad hierarchy %p: group %d id %d idOffset %d numAssocs %d assocs %p s %p anim id/group in assoc %d/%d numNodes %d\n",
                (void*)hierarchy, groupId, id, idOffset, numAssocs, (void*)assocs, (void*)s, s->animId, s->groupId, s->numNodes);
        fflush(stderr);
    }
#endif
    CAnimManager::UncompressAnimation(hierarchy);
    return new CAnimBlendAssociation(*s);
}


// the anim id of the named anim, -1 if none
// 0x4d82e0
int CAnimBlendAssocGroup::GetAnimationId(const char* name) {
    CAnimBlendStaticAssociation* s = GetAnimation(name);
    if (s)
        return s->animId;
    return -1;
}


// associations for every anim of the block, each on the model keyed by the anim's name
// 0x4d8380
void CAnimBlendAssocGroup::CreateAssociations_4d8380(const char* blockName) {
    DestroyAssociations();
    block = CAnimManager::GetAnimationBlock(blockName);
    int n = block->numAnims;
    assocs = new CAnimBlendStaticAssociation[n];
    numAssocs = 0;
    for (int i = 0; i < block->numAnims; i++) {
        CAnimBlendHierarchy* h = &gAnimations[block->firstAnimIdx + i];
        CBaseModelInfo* mi = GetModelInfoByKey(h->hash, 0);
        if (mi) {
            RwObject* clump = mi->CreateInstance();
            InitClumpAnimData(clump);
            assocs[i].Init(clump, h);
            RpAtomic* at = (RpAtomic*)GetFirstAtomic((void*)clump);
            bool hasSkin = at ? RpSkinGeometryGetSkin(at->geometry) != 0 : false;
            if (hasSkin)
                RpClumpForAllAtomics((RpClump*)clump, AtomicRemoveAnimFromSkin, 0);
            RpClumpDestroy((RpClump*)clump);
            assocs[i].animId = (short)(idOffset + i);
            assocs[i].groupId = (short)groupId;
        }
        numAssocs++;
    }
    numAssocs = block->numAnims;
}


// associations for the block's anims named in anims (stride apart), each on the model named at
// the same index of models (without models: 0x4d8380)
// 0x4d8520
void CAnimBlendAssocGroup::CreateAssociations_4d8520(const char* blockName, const char* anims, const char* models, int stride) {
    if (!models) {
        CreateAssociations_4d8380(blockName);
        return;
    }
    if (assocs)
        DestroyAssociations();
    block = CAnimManager::GetAnimationBlock(blockName);
    assocs = new CAnimBlendStaticAssociation[block->numAnims];
    numAssocs = 0;
    for (int i = 0; i < block->numAnims; i++) {
        CAnimBlendHierarchy* h = &gAnimations[block->firstAnimIdx + i];
        int found = -1;
        const char* name = anims;
        for (int j = 0; j < block->numAnims; j++, name += stride)
            if (HashKeyUpper(name) == h->hash)
                found = j;
        if (found == -1)
            continue;
        g_b26098 = 0;
        CBaseModelInfo* mi = GetModelInfoByName(models + found * stride, 0);
        if (!mi)
            continue;
        InitFromModel_4d8(&assocs[numAssocs], mi, h);
        assocs[numAssocs].animId = (short)(idOffset + i);
        assocs[numAssocs].groupId = (short)groupId;
        numAssocs++;
    }
}

// 0x4d8720
void CAnimBlendAssocGroup::Func_4d8720(const char* blockName, RwObject* clump) {
    if (assocs) {
        delete[] assocs;
        assocs = 0;
        numAssocs = 0;
    }
    block = CAnimManager::GetAnimationBlock(blockName);
    assocs = new CAnimBlendStaticAssociation[block->numAnims];
    numAssocs = 0;
    for (int i = 0; i < block->numAnims; i++) {
        assocs[i].Init(clump, &gAnimations[block->firstAnimIdx + i]);
        assocs[i].animId = (short)(idOffset + i);
        assocs[i].groupId = (short)groupId;
        numAssocs++;
    }
    numAssocs = block->numAnims;
}


// associations for the named anims of a block (empty names: unused slots)
// 0x4d8850
void CAnimBlendAssocGroup::CreateAssociations(const char* blockName, RwObject* clump, char** names, int n) {
    if (assocs) {
        delete[] assocs;
        assocs = 0;
        numAssocs = 0;
    }
    block = CAnimManager::GetAnimationBlock(blockName);
    assocs = new CAnimBlendStaticAssociation[n];
    numAssocs = 0;
    for (int i = 0; i < n; i++) {
        short id;
        if (*names[i]) {
            CAnimBlendHierarchy* h = CAnimManager::GetAnimation(names[i], block);
            assocs[i].Init(clump, h);
            id = (short)(idOffset + i);
        } else
            id = -1;
        assocs[i].animId = id;
        assocs[i].groupId = (short)groupId;
        numAssocs++;
    }
    numAssocs = n;
}

// Boundary: unproven: the original calls 0x4ddca0 from 0x4de870 (CAnimManager::BlendAnimation); it is a separate object from AnimBlendAggregate.cpp (found by inlining trial). The static CAnimManager functions of this file (AnimManager.h) are named by gta-reversed.
#include "AnimManager.h"
#include "AnimBlendAssoc.h"
#include "AnimBlendAssocGroup.h"
#include "AnimBlendHierarchy.h"
#include "rw_min.h"

// the animation plugin's offset in a clump (defined in AnimBlendAggregate.cpp)
extern int gPluginAnim; // 0xbd6f4c

// like 0x4ddc10, synced to the given association (if movement)
// 0x4ddca0
CAnimBlendAssociation* CAnimManager::AddAnimationAndSync(RwObject* clump_, CAnimBlendAssociation* sync, int group, int id) {
    RwObject* clump = clump_;
    CAnimBlendAssociation* a = gAnimAssocGroups[group].CopyAnimation(id);
    void** list = *RWPLUGINOFFSET(void**, clump, gPluginAnim);
    bool isMove = (a->flags >> 5) & 1;
    if (isMove && sync) {
        a->SyncAnimation(sync);
        a->flags |= 1;
    } else
        a->Start(0.0f);
    void** link = a->link;
    if (*list)
        ((void**)*list)[1] = link;
    link[0] = *list;
    link[1] = list;
    *list = link;
    return a;
}

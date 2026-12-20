// 0x4dbc50 preserves the plugin data across a call to 0x4e0670 in another unit.
#include "AnimBlendAssoc.h"
#include "rw_api.h"
#include "AnimBlendAggregate.h"

// the clump's first anim association (its list link is at +0x4), 0 without
// 0x4dbc50
void* GetAnimHierarchy(void* clump) {
    char** data = *RWPLUGINOFFSET(char**, clump, gPluginAnim);
    if (!(unsigned char)Func_4e0670((RwObject*)clump))
        return 0;
    if (*data)
        return CAnimBlendAssociation::FromLink(*data);
    return 0;
}

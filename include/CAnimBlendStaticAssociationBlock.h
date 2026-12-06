#pragma once
#include "AnimStaticAssoc.h"
// The block CAnimBlendAssocGroup::CreateAssociations allocates: the association count (+0), then the
// associations (0x14 each, from +0x4). Only the count and the start of the array are declared; the
// array holds as many associations as the count says.
struct CAnimBlendStaticAssociationBlock {
    int count;                              // +0x0
    CAnimBlendStaticAssociation assocs[1];  // +0x4
};
typedef char CAnimBlendStaticAssociationBlock_size_check[sizeof(CAnimBlendStaticAssociationBlock) == 0x18 || sizeof(void*) != 4 ? 1 : -1];

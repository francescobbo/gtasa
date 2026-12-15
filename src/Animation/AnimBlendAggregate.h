#pragma once
// Declarations of Animation/AnimBlendAggregate.cpp's free functions that other units call.
class CAnimBlendAssociation;

void SetClumpBlendDelta(void* clump, int flags, float delta); // 0x4e06f0
CAnimBlendAssociation* FirstAssocWithFlag(void* clump, int flags);                  // 0x4e09a0 the clump's first association with any of the flags
CAnimBlendAssociation* GetNextAnim(CAnimBlendAssociation* p0);                      // 0x4e09e0
CAnimBlendAssociation* NextAssocWithFlag(CAnimBlendAssociation* assoc, int flags);  // 0x4e0a00
void LoadAnimFile(void* st, bool compress, const char* uncompressed);               // 0x4dea80

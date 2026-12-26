#pragma once
// AnimSequenceChunk: the ANIM chunk of one sequence in an ANP3 / anim-file block (0x2c bytes; LoadAnimFile reads
// it with size 0x2c). Layout from the matched reads in Animation/AnimBlendAggregate.cpp: the name is a C string at +0, the frame
// count at +0x1c, the bone tag at +0x28. The bytes in between are not used by any matched code yet.
struct AnimSequenceChunk {
    char field_0[0x1c];  // +0x0 bone name (C string, passed to CAnimBlendSequence::SetName)
    int numFrames;       // +0x1c
    char field_20[8];    // +0x20 not read yet
    int boneTag;         // +0x28
};
typedef char AnimSequenceChunk_size_check[sizeof(AnimSequenceChunk) == 0x2c || sizeof(void*) != 4 ? 1 : -1];

#pragma once
// AnimFileChunkHeader: the 8-byte header of a chunk of an anim file (Animation/AnimBlendAggregate.cpp LoadAnimFile): a four-character
// tag ("ANP2", "ANP3", "KRTS", ...), then the size of the chunk data. On-disk layout: integers only.
struct AnimFileChunkHeader {
    char tag[4];   // +0x0
    unsigned size; // +0x4
};
typedef char AnimFileChunkHeader_size_check[sizeof(AnimFileChunkHeader) == 8 ? 1 : -1];

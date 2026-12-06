#pragma once
// RenderWare RwMatrixWeights (RW SDK, gta-reversed rpskin.h): up to four matrix weights per skin vertex, as four
// floats (w0..w3, in that order). RpSkinGetVertexBoneWeights (0x7fc000) returns an array of them, one per vertex.
struct RwMatrixWeights {
    float w[4]; // +0x0 w0, w1, w2, w3
};
typedef char RwMatrixWeights_size_check[sizeof(RwMatrixWeights) == 0x10 || sizeof(void*) != 4 ? 1 : -1];

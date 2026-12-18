#pragma once
#include "Vector.h"
// The two per-frame draw queues of the marker code (MarkerQueue.cpp). Names from their behaviour (no RTTI, no string):
// small markers (arrow / disc) and additive textured quads are queued during the frame and drawn once.

// up to 32 small markers queued per frame (0x38 each at 0xce9920; the count is 0xce94e0)
struct CQueuedMarker {
    CVector pos;        // +0x0
    CVector right;      // +0xc
    CVector up;         // +0x18
    CVector unused;     // +0x24
    float dist;         // +0x30 camera distance / fov scale
    unsigned char type; // +0x34 1..3 arrow, 0xd..0xf disc (green, orange, red)
    unsigned char b35, b36, b37;
};
typedef char CQueuedMarker_size_check[sizeof(CQueuedMarker) == 0x38 || sizeof(void*) != 4 ? 1 : -1];
extern CQueuedMarker gQueuedMarkers_ce9920[32]; // 0xce9920

// queued textured quads (0x58 each at 0xcea020; the count is 0xce94dc), additive
struct CQueuedQuad {
    CVector p[4];          // +0x0
    float uv[4][2];        // +0x30
    float dist;            // +0x50 from the camera to p[0]
    unsigned char type;    // +0x54 1: drawn with the texture at 0xcdb314
    unsigned char r, g, b; // +0x55
};
typedef char CQueuedQuad_size_check[sizeof(CQueuedQuad) == 0x58 || sizeof(void*) != 4 ? 1 : -1];
extern CQueuedQuad gQueuedQuads_cea020[32]; // 0xcea020 (queue limit n >= 32 in QueueQuad_7511e0; gap to 0xceab20 = 32 * 0x58)
void QueueMarker_750d70(float x, float y, float z, float rx, float ry, float rz, float ux, float uy, float uz,
                        float wx, float wy, float wz, unsigned char type, unsigned char b35, unsigned char b36,
                        unsigned char b37); // 0x750d70 (render/MarkerQueue.cpp)
void QueueQuad_7511e0(CVector p0, CVector p1, CVector p2, CVector p3, float u0, float v0, float u1, float v1, float u2,
                      float v2, float u3, float v3, unsigned char type, unsigned char r, unsigned char g,
                      unsigned char b, float maxDist); // 0x7511e0 (render/MarkerQueue.cpp)

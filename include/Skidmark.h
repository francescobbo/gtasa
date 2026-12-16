#pragma once
#include "Vector.h"
// CSkidmark: one skidmark strip record (0x158 bytes, 32 at 0xce6890), as 0x74c880-0x74cf20 use it. The name is
// gta-reversed's (CSkidmarks::m_aSkidmarks); the members are ours from what the unit does.
struct CSkidmark {
    CVector pos[16];     // +0x0
    float sideX[16];     // +0xc0
    float sideY[16];     // +0x100
    uintptr_t key;       // +0x140 identity key: vehicle address plus wheel index
    unsigned lastSample; // +0x144
    unsigned fadeStart;  // +0x148
    unsigned fadeEnd;    // +0x14c
    int type;            // +0x150 colour 0..3
    short count;         // +0x154
    unsigned char state; // +0x156 1 active, 2 fading, 0 free
    bool updated;        // +0x157 set by this frame's skids
};
typedef char CSkidmark_size_check[sizeof(CSkidmark) == 0x158 || sizeof(void*) != 4 ? 1 : -1];
extern CSkidmark gSkidmarks[32]; // 0xce6890
void RegisterWheelSkidmark(uintptr_t key, CVector* point, float dirX, float dirY, int state, char* flags,
                               float size); // 0x74cd20

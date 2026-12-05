#pragma once
#include "Vector.h"
#include "RGBA.h"
// CCheckpoint (names from gta-reversed Checkpoint.h, paired by offset and behaviour). 32 of them at 0xcebf20
// (gCheckPtArray; the exe's counterpart of gta-reversed's CCheckpoints::m_aCheckPtArray).
// Types: 0 tube, 1 end tube, 2 empty tube, 3 torus, 4 torus no fade, 5 torus rotating, 6 torus through, 7 torus
// up/down, 8 torus down, 0x101 = free.
class CCheckpoint {
public:
    short m_Type;          // +0x0 eCheckpointType (signed: 0x74f3a0 compares it with a short argument as words)
    bool m_IsUsed;         // +0x2
    bool m_RotFlag;        // +0x3 (0x74ee20 uses it as the direction of the bobbing)
    int m_ID;              // +0x4 the id the scripts pass (0x74eda0 finds the checkpoint by it)
    CRGBA m_Colour;        // +0x8
    short m_PulsePeriod;   // +0xc
    short m_RotateRate;    // +0xe
    CVector m_Pos;         // +0x10
    CVector m_Fwd;         // +0x1c pointing direction
    float m_PulseFraction; // +0x28
    float m_Size;          // +0x2c
    float m_DistToCam2D;   // +0x30 distance to the player when placed
    float m_MultiSize;     // +0x34 (0x74ee20: the bobbing offset of types 5-8)
    void Render();         // 0x7522c0
};
typedef char CCheckpoint_size_check[sizeof(CCheckpoint) == 0x38 || sizeof(void*) != 4 ? 1 : -1];
extern CCheckpoint gCheckPtArray[32]; // 0xcebf20

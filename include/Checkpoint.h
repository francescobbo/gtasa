#pragma once
// CCheckpoint (gta-reversed Checkpoint.h; names paired by offset). Only the leading fields code here reads; the size is open
// (the checkpoint pool at 0xc7f158 is not reconstructed).
class CCheckpoint {
public:
    unsigned short m_Type; // +0x0 eCheckpointType
    bool m_IsUsed;         // +0x2
    bool m_RotFlag;        // +0x3
    int m_ID;              // +0x4 the id the scripts pass (0x74eda0 finds the checkpoint by it)
};

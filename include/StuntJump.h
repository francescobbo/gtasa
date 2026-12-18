#pragma once
// A unique stunt jump: a 0x44-byte slot of the pool at 0xb120b8 (256 slots; filled by 0x4a2f50, run by 0x4a2820; the
// "USJ" texts). Names from gta-reversed (CStuntJump, CStuntJumpManager): start and landing box, camera position, reward,
// done / found flags. The boxes are CBox (no constructor: the pool's slots are never constructed).
#include "Box.h"
#include "Pool.h"

struct CStuntJump {
    CBox start;       // +0x0 start box
    CBox end;         // +0x18 landing box
    CVector camera;   // +0x30 camera position
    int reward;       // +0x3c
    bool done;        // +0x40
    bool found;       // +0x41
};
typedef char CStuntJump_size_check[sizeof(CStuntJump) == 0x44 || sizeof(void*) != 4 ? 1 : -1];

// The pool object as 0x4a2c50 builds it (the second argument, the pool's name, is not used).
struct CStuntJumpPool : ObjectPool<CStuntJump> {
    CStuntJumpPool(unsigned count, int unused); // 0x4a2c50
    ~CStuntJumpPool();                          // 0x4a2cb0 (frees the arrays like Flush)
    void ResetFlags();                         // 0x4a2cf0 marks every slot free, ID zero (name inferred)
};

// Android CStuntJumpManager: the data (the code is free functions in Fx/CFx.cpp: InitStuntJumps, AddStuntJump,
// UpdateStuntJumps, SetStuntJumpsActive, ShutdownStuntJumps, ShutdownStuntJumpsForRestart)
class CStuntJumpManager {
public:
    static ObjectPool<CStuntJump>* mp_poolStuntJumps; // 0xb120b8
    static CStuntJump* mp_Active;                     // 0xb120bc the jump in progress
    static char m_bActive;                            // 0xb120c0
    static bool m_bHitReward;                         // 0xb120c1
    static int m_iTimer;                              // 0xb120c4
    static int m_jumpState;                           // 0xb120c8 (JUMP_INACTIVE, JUMP_JUMPING, JUMP_LANDED)
    static int m_iNumJumps;                           // 0xb120cc the number of jumps added (the "USJ" count)
    static int m_iNumCompleted;              // 0xb120d0
};

// Boundary: unproven: CPlayerInfo load from the save stream (0x28-byte record, size-prefixed). The original calls 0x5ef770 from 0x5ed1d0; it is a separate object from SaveGame.cpp (found by inlining trial).

#include "Common.h"
#include "PlayerInfo.h"
#include "PlayerInfoSaveStructure.h"

bool Func_5ecd30(void* data, int size); // 0x5ecd30 (SaveGame.cpp)

// 0x5ef770
bool CPlayerInfo::Func_5ef770() {
    CPlayerInfoSaveStructure s;
    int size;
    Func_5ecd30(&size, 4);
    Func_5ecd30(&s, 0x28);
    s.Extract(this);
    return true;
}

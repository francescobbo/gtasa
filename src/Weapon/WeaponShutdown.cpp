// 0x76d640 calls all three empty shutdown routines even in this build.
// Keeping their bodies out of sight preserves the calls. Name from both reference trees.
#include "Common.h"
#include "ColModel.h"
#include "ProjectileInfo.h"

extern CColModel gColModel_d16230; // 0xd16230
void Func_768d70(); // 0x768d70
void Func_769660(); // 0x769660
void Func_76ced0(); // 0x76ced0
void Func_7771d0(); // 0x7771d0

// 0x76d640
void ShutdownWeapons() {
    Func_7771d0();
    Func_76ced0();
    Func_769660();
    Func_76add0();
    Func_768d70();
    gColModel_d16230.RemoveCollisionVolumes();
}

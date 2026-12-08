// Boundary: unproven: clears the fx systems of the 32 projectile records (gFxRecords_d14c20). The original calls 0x76add0 from 0x76d640 (in WeaponProjectiles.cpp); it is a separate object from WeaponProjectiles.cpp (found by inlining trial).

#include "Common.h"
#include "ProjectileInfo.h"
#include "Fx.h"
#include "FxManager.h"

extern CFxManager gFxManager; // 0xb12650

// 0x76add0
void Func_76add0() {
    for (int i = 0; i < 32; i++) {
        CProjectileInfo* r = &gFxRecords_d14c20[i];
        if (r->fx) {
            gFxManager.DestroyFxSystem((CFxSystem*)r->fx);
            r->fx = 0;
        }
    }
}

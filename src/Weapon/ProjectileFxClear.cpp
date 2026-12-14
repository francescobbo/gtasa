// Boundary: unproven: clears the fx systems of the 32 projectile records (gProjectileInfo). The original calls 0x76add0 from 0x76d640 (in WeaponShutdown.cpp); it is a separate object from WeaponProjectiles.cpp (found by inlining trial).

#include "Common.h"
#include "ProjectileInfo.h"
#include "Fx.h"
#include "FxManager.h"

extern CFxManager gFxManager; // 0xb12650

// name: Android CProjectileInfo::Shutdown
// 0x76add0
void ShutdownProjectileInfo() {
    for (int i = 0; i < 32; i++) {
        CProjectileInfo* r = &gProjectileInfo[i];
        if (r->fx) {
            gFxManager.DestroyFxSystem((CFxSystem*)r->fx);
            r->fx = 0;
        }
    }
}

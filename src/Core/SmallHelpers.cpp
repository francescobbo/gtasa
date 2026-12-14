#include "BaseModelInfo.h"
#include "Entity.h"
#include "RpAtomic.h"
// Boundary: unproven: five one-line helpers from the 0x5420c3 run (render pipeline wrappers, the time step,
// the creating-damaged flag, a model flag test). Their own objects are not known; grouped by address run.
void SetupAtomicPipeline(RpAtomic* atomic, int a);              // 0x5f2cd0
void SetupClumpAtomicPipelines_5f2dc0(RpClump* clump, int pipeline); // 0x5f2dc0
extern float gTimeStepNonClipped;                                  // 0xc0fd4c
extern char gCreatingDamaged;                                   // 0xb12810

// 0x5420d0
void Func_5420d0(RpAtomic* a0, int a1) { SetupAtomicPipeline(a0, a1); } // both arguments passed on (tail jump)

// 0x5420e0
void Func_5420e0(RpClump* clump, int pipeline) { SetupClumpAtomicPipelines_5f2dc0(clump, pipeline); }

// 0x5421e0
float Func_5421e0() { return gTimeStepNonClipped / 50.0; }

// 0x542390
void Func_542390(char a0) { gCreatingDamaged = a0; }

// 0x5423a0
char Func_5423a0(CEntity* p0) { return (gModelInfos[p0->m_modelIndex]->m_nFlags & 30720) == 10240; }

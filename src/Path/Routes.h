#pragma once

// declared for the units that call them (tools/declhome.py --move)
extern ObjectPool<CPointRoute>* gPointRoutePool;                   // 0xc018c8
extern ObjectPool<CPatrolRoute>* gPatrolRoutePool;                  // 0xc018cc
extern ObjectPool<CNodeRoute>* gNodeRoutePool;                    // 0xc018d0
unsigned GetRealFrameMilliseconds();                                         // 0x468270

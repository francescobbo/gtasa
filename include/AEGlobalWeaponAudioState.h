#pragma once
#include "Vector.h"

extern CVector gWaterfallPosition3;  // 0xbf0990
extern CVector gWaterfallPosition2;  // 0xbf099c
extern CVector gWaterfallPosition1;  // 0xbf09a8
extern CVector gFogHornPosition2;  // 0xbf09b4
extern CVector gFogHornPosition;  // 0xbf09c0
extern float gFogHornFreq2;  // 0x91e774
extern float gFogHornRollOff;  // 0x91e79c
extern float gFogHornFreq;  // 0x91e7a0
extern float gFogHornVolume;  // 0x91e7a4
extern float gFogHornRadiusSqr;  // 0x91e7a8
extern float gWaterfallAntiphaseFreq; // 0x91e788
extern float gWaterfallRollOff; // 0x91e78c
extern float gWaterfallFreq; // 0x91e790
extern float gWaterfallVolume; // 0x91e794
extern float gWaterfallRadiusSqr; // 0x91e798

struct CAESound;
extern CAESound* gGateSound;      // 0xbf0978
extern CAESound* gPlaneSounds[3]; // 0xbf096c

extern unsigned gAmbienceLastTime; // 0xbf09cc

extern unsigned gAmbienceStaticInitFlags; // 0xbf09d0

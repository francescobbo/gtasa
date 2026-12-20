#pragma once
#include "DataGlobals.h"
#include "tAudioZoneReverb.h"
// Shared binary data used by audio. Recovered definitions live in their owner units.
// Legacy read-only views with unproved extents/ownership remain imports; do not invent array bounds.
#include <windows.h>

class CAETwinLoopSoundEntity;
class CText;

extern const GUID gGuidAllObjects;             // 0x8a278c
extern const GUID gIID_IDirectSound3DListener; // 0x8a279c
extern const GUID gIID_IDirectSound3DBuffer;   // 0x8a27ac
extern const GUID gIID_IKsPropertySet;         // 0x8a27fc
extern const GUID gIID_IDirectSoundFXParamEq;  // 0x8a286c
extern const GUID gGuidStandardParamEq;        // 0x8a295c
extern const GUID gGuidNull;                   // 0x8a29ec
extern const GUID gEaxContextPropertySet;      // 0x8a8af4
extern const GUID gEaxFxSlot0PropertySet;      // 0x8a8b04
extern const GUID gEaxSourcePropertySet;       // 0x8a8b44
extern const GUID gShellLinkClass_8d484c;      // 0x8d484c
extern float gGameAccelerationConst_AEAudioHardware1;      // 0x91c214
extern int gEaxEnvironments[48];               // 0x91c258 (48 ints: peek, the next object the original refers to starts at 0x91c318; no bound in the code)
extern float gDirectionalMikeFrontLimit;       // 0x91c338
extern float gDirectionalMikeRearLimit;        // 0x91c33c
extern float gDirectionalMikeMaxAttenuation;   // 0x91c340
extern float gListenerMaxForwardOffset;        // 0x91c344
extern float gListenerMinPlayerDistance;       // 0x91c348
extern float gListenerRearOffset;              // 0x91c34c
extern float gAudioDistanceAttenuationTable[1280]; // 0x91c350
extern tAudioZoneReverb gAudioZoneReverbTable[68]; // 0x91d750 (68 rows: the float 0.0003125 at 0x91d970 is the next data)
extern float gGameAccelerationConst_AEAudioHardware2;     // 0x91d97c
extern float gGameAccelerationConst_AECollisionAudioEntity1;    // 0x91da0c
struct tCollisionSurfaceSound {
    int FirstSound;  // +0x0
    int LastSound;   // +0x4
    int MaxPlayTime; // +0x8
    int Hardness;    // +0xc
};
typedef char tCollisionSurfaceSound_size_check[sizeof(tCollisionSurfaceSound) == 0x10 || sizeof(void*) != 4 ? 1 : -1];
extern tCollisionSurfaceSound gCollisionSurfaceSounds[195]; // 0x91da18 (195 rows: the float 0.0003125 at 0x91e648 is the next data)
extern float gGameAccelerationConst_AECollisionAudioEntity2;        // 0x91e654
extern unsigned short gCutsceneTracks_91e65c[20];          // 0x91e65c
extern float gGameAccelerationConst_AECollisionAudioEntity3;         // 0x91e684
extern int gCutsceneTrackPrevPlayTime;                                     // 0x91e6c0
extern float gExplosionSpeeds_91e734[3];                 // 0x91e734
extern float gFireSpeeds_91e740[5];                      // 0x91e740
extern float gfRocketFrequencyVariations[3];                          // 0x91e754
extern float gGameAccelerationConst_AEGlobalWeaponAudioEntity;                                   // 0x91e76c
extern unsigned gSecondFogHornDelay;                            // 0x91e778
extern float gFogHornVolumeDec;                                  // 0x91e77c
extern unsigned gFogHornFullVolumeLength;                            // 0x91e780
extern unsigned gFogHornLength;                            // 0x91e784
extern float gGameAccelerationConst_AEPedAudioEntity;                                   // 0x91e7b8
extern float g_91e7c0;                                   // 0x91e7c0
extern float g_91e7c4;                                   // 0x91e7c4
extern float gJetPackSound1SpeedStart;                   // 0x91e7c8
extern float gJetPackSound1SpeedEnd;                     // 0x91e7cc
extern float g_91e7d0;                                   // 0x91e7d0
extern float g_91e7d4;                                   // 0x91e7d4
extern float gJetPackSound0SpeedStart;                   // 0x91e7d8
extern float gJetPackSound0SpeedEnd;                     // 0x91e7dc
extern float g_91e7e0;                                   // 0x91e7e0
extern float g_91e7e4;                                   // 0x91e7e4
extern float g_91e7e8;                                   // 0x91e7e8
extern float g_91e7ec;                                   // 0x91e7ec
extern float g_91e7f0;                                   // 0x91e7f0
extern float g_91e7f4;                                   // 0x91e7f4
extern float g_91e7f8;                                   // 0x91e7f8
extern float g_91e7fc;                                   // 0x91e7fc
extern float g_91e800;                                   // 0x91e800
extern float g_91e804;                                   // 0x91e804
extern float g_91e808;                                   // 0x91e808
extern float g_91e80c;                                   // 0x91e80c
extern float g_91e810;                                   // 0x91e810
extern float gWindRushVehicleSpeedMin;                  // 0x91e828
extern float gWindRushVehicleSpeedMax;                  // 0x91e82c
extern float gWindRushOnFootSpeedMin;                   // 0x91e838
extern float gWindRushOnFootSpeedMax;                   // 0x91e83c
extern float gUnusedPedAudioRange1Start;                // 0x91e84c
extern float gUnusedPedAudioRange1End;                  // 0x91e850
extern float gUnusedPedAudioRange2Start;                // 0x91e85c
extern float gUnusedPedAudioRange2End;                  // 0x91e860
extern float gWindRushOnFootSpeedThreshold;             // 0x91e86c
extern float gGameAccelerationConst_AEPedSpeechAudioEntity1;                     // 0x91e884
extern char gVoicesGen_91e890[209][0x14];                   // 0x91e890
extern short gGfdBanks_91f8e4[18];                         // 0x91f8e4
extern float gGameAccelerationConst_AEPedSpeechAudioEntity2;                     // 0x938318
extern float gGameAccelerationConst_AERadioTrackManager1;                                   // 0x938dd8
extern float gGameAccelerationConst_AERadioTrackManager2;                                   // 0x93b9d0
extern float gSlowMotionFrequencyScale;                  // 0x93bd68
extern float gWaterCannon_93c5cc[9];                     // 0x93c5cc
extern float g_93c614[2];                                // 0x93c614
extern float gGameAccelerationConst_AEWeaponAudioEntity1;                                   // 0x93c628
extern char gAmbOn_93c64c;                               // 0x93c64c
extern float gAmbSpeed_93c650;                           // 0x93c650
extern float gAmbFlip_93c658;                            // 0x93c658
extern float gAmbTableLow_93c65c[6];                     // 0x93c65c
extern float gAmbTableHigh_93c674[6];                    // 0x93c674
extern float g_93c68c[3];                                // 0x93c68c
extern float gRainAudioVolume;                           // 0x93c698
extern short g_93c69c;                                   // 0x93c69c
extern float gGameAccelerationConst_AEWeaponAudioEntity2;                                   // 0x93c6ac
extern CAETwinLoopSoundEntity gRainSoundL;                  // 0x93c6b8
extern CAETwinLoopSoundEntity gRainSoundR;                  // 0x93c760
extern float gGameAccelerationConst_AEWeaponAudioEntity3;                                   // 0x93c98c
extern unsigned char gDaysInMonth[12];                   // 0x93f66c
extern CText gText;                                      // 0x949960

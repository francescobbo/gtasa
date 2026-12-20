#pragma once
// Shared owned audio data; initial values and extents are reconstructed from Steam v3.0.
class CAEPoliceScannerAudioEntity;
struct CAESound;
union tScannerReportBuffer {
    short IDs[10];
    int Pairs[5];
};

extern short gScannerRand_9383a8[4];          // 0x9383a8
extern short gScannerCrime_9383b0[23];        // 0x9383b0
extern int gScannerZoneLabels_9383e0[194][2]; // 0x9383e0
extern short gScannerZoneSfx_9389f0[194];     // 0x9389f0
extern char gScannerZoneDir_938b78[194];      // 0x938b78
extern short gScannerVehSfx_938c40[46];       // 0x938c40
extern char gScannerVehColoured_938c9c[46];   // 0x938c9c
extern short gScannerColourSfx_938cd0[127];   // 0x938cd0
extern float gScannerVolumeOffset;                        // 0xbf1304
extern char gScannerStopping;                         // 0xbf1308
extern char gScannerDisabled;                         // 0xbf1309
extern CAESound* gScannerSound;                    // 0xbf130c
extern short gScannerSectionPlaying;                        // 0xbf1310
extern unsigned gScannerAbortPlaybackTime;                     // 0xbf1314
extern unsigned gScannerPlaybackStartTime;                     // 0xbf1318
extern short* gScannerCurrentReport;          // 0xbf131c
// the 12 bytes at 0xbf1320: state[0..4] per sound slot (shorts); words[] is the same memory as two ints
union tScannerSlotStates {
    short state[6];
    int words[3];
};
extern tScannerSlotStates gScannerSlotStateWords; // 0xbf1320
extern tScannerReportBuffer gScannerReportTail; // 0xbf132c
extern tScannerReportBuffer gScannerReportIntro; // 0xbf1340
extern CAEPoliceScannerAudioEntity* gScannerPSControlling; // 0xbf1354
extern short gScannerPlaybackState;                        // 0xbf1358
extern unsigned gNextNewScannerDialogueTime;                     // 0xbf135c
extern float gScannerClickVolumeOffset;                        // 0xbf1360
extern float gHdrConst0004_Scanner;                        // 0x938380
extern unsigned gScannerDialogueIntervalMs;                     // 0x938388
extern unsigned gScannerLoadDelayMs;                     // 0x93838c
extern unsigned gScannerLoadTimeoutMs;                     // 0x938390
extern short gScannerNextSoundOverlapMs;                        // 0x938394
extern float gScannerStopFadeStepDb;                        // 0x938398
extern unsigned gScannerSpeechDelayMs;                     // 0x93839c
extern float gScannerNoiseVolumeOffset;                        // 0x9383a0
extern float gScannerOutsideVehicleVolumeOffset;                        // 0x9383a4

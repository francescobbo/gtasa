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
extern char g_bf1308;                         // 0xbf1308
extern char gScannerDisabled;                         // 0xbf1309
extern CAESound* g_bf130c;                    // 0xbf130c
extern short g_bf1310;                        // 0xbf1310
extern unsigned g_bf1314;                     // 0xbf1314
extern unsigned g_bf1318;                     // 0xbf1318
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
extern float g_bf1360;                        // 0xbf1360
extern float g_938380;                        // 0x938380
extern unsigned g_938388;                     // 0x938388
extern unsigned g_93838c;                     // 0x93838c
extern unsigned g_938390;                     // 0x938390
extern short g_938394;                        // 0x938394
extern float g_938398;                        // 0x938398
extern unsigned g_93839c;                     // 0x93839c
extern float g_9383a0;                        // 0x9383a0
extern float g_9383a4;                        // 0x9383a4
